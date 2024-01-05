import argparse
import pathlib
import subprocess
import sys
import tempfile
import filecmp
import shutil
import fnmatch
import collections
import os
from typing import Optional, Tuple, Iterable, Generator, Set, NamedTuple
import time

_DirEntry = NamedTuple('_DirEntry', [
    ('relative_path', str),
    ('left_base', pathlib.Path),
    ('left_entry', Optional[pathlib.Path]),
    ('right_base', pathlib.Path),
    ('right_entry', Optional[pathlib.Path])
])


def _list_dirs(dir1: pathlib.Path, dir2: pathlib.Path, exclude: Iterable[str], allow_non_existing: Set[str]) -> Generator[_DirEntry, None, None]:
    def _fnmatch_list(f: str, patterns: Iterable[str]) -> bool:
        for p in patterns:
            if fnmatch.fnmatch(f, p):
                return True

        return False

    def _get_entries(b: pathlib.Path, d: pathlib.Path) -> Generator[Tuple[pathlib.Path, str], None, None]:
        for f in d.glob('*'):
            r = str(f.relative_to(b))

            if _fnmatch_list(r, exclude):
                continue

            yield f, r

    dirs_queue = collections.deque([(dir1, dir2)])

    while len(dirs_queue) > 0:
        left_dir, right_dir = dirs_queue.popleft()

        left_entries = {relative_entry: left_entry for left_entry, relative_entry in _get_entries(dir1, left_dir)}
        right_entries = {relative_entry: right_entry for right_entry, relative_entry in _get_entries(dir2, right_dir)}

        for relative_entry, left_entry in left_entries.items():
            if relative_entry in right_entries:
                right_entry = right_entries.pop(relative_entry)
            else:
                if not _fnmatch_list(relative_entry, allow_non_existing):
                    raise RuntimeError('The entry {0} was found on {1} but not on {2}'.format(relative_entry,
                                                                                              str(dir1),
                                                                                              str(dir2)))

                right_entry = None

            if left_entry.is_dir():
                if right_entry is None:
                    dirs_queue.append((left_entry, dir2.joinpath(relative_entry)))
                else:
                    dirs_queue.append((left_entry, right_entry))

            yield _DirEntry(relative_entry, dir1, left_entry, dir2, right_entry)

        for relative_entry, right_entry in right_entries.items():
            if relative_entry not in left_entries:
                if not _fnmatch_list(relative_entry, allow_non_existing):
                    raise RuntimeError('The entry {0} was found on {1} but not on {2}'.format(relative_entry,
                                                                                              str(dir2),
                                                                                              str(dir1)))

                if right_entry.is_dir():
                    dirs_queue.append((dir1.joinpath(relative_entry), right_entry))

                yield _DirEntry(relative_entry, dir2, None, dir1, right_entry)
            else:
                raise RuntimeError('BUG FOUND: right_entry found on left_entries')


def _merge_directories(output: pathlib.Path, dir1: pathlib.Path, dir2: pathlib.Path, exclude: Set[str],
                       allow_non_existing: Set[str]) -> None:
    print('Copying files to {0}...'.format(str(output)), flush=True)

    for entry in _list_dirs(dir1, dir2, exclude, allow_non_existing):
        if entry.left_entry is None and entry.right_entry is None:
            raise RuntimeError('BUG FOUND: both entry.left_entry and entry.right_entry are None')

        #
        # Faz com que 'entry_a' nunca seja None para deixar o código abaixo mais simples
        #
        if entry.left_entry is None:
            entry_a = entry.right_entry
            entry_b = entry.left_entry
        else:
            entry_a = entry.left_entry
            entry_b = entry.right_entry

        output_path = output.joinpath(entry.relative_path)

        if entry_b is None:
            if entry_a.is_file():
                print('--> Copying "{0}" to "{1}"...'.format(str(entry_a), str(output_path)), flush=True)
                shutil.copy2(str(entry_a), str(output_path))
            elif entry_a.is_dir():
                output_path.mkdir()
            else:
                raise RuntimeError('The entry {0} is of an unknown type'.format(str(entry_a)))
        else:
            if entry_b.is_file() and entry_a.is_file():
                if not filecmp.cmp(str(entry_b), str(entry_a), shallow=False):
                    raise RuntimeError('The contents of "{0}" differs from the contents of "{1}"'.format(
                        str(entry_b),
                        str(entry_a)
                    ))

                print('--> Copying "{0}" to "{1}"...'.format(str(entry_a), str(output_path)), flush=True)
                shutil.copy2(str(entry_a), str(output_path))
            elif entry_b.is_dir() and entry_a.is_dir():
                output_path.mkdir()
            else:
                raise RuntimeError('The entries "{0}" and "{1}" are not of the same type or are of an unknown '
                                   'type'.format(str(entry_b), str(entry_a)))


def _msi_build(source_directory: pathlib.Path, install_directory: pathlib.Path, architecture: str,
                     disable_tests: bool, build_jobs: Optional[int]) -> bool:

    # TODO: Está fixo enquanto não temos um "gerenciador de pacotes instalados"
    if architecture == 'amd64':
        openssl_path = pathlib.Path('C:\\Program Files\\SG Sistemas\\openssl')
    elif architecture == 'x86':
        openssl_path = pathlib.Path('C:\\Program Files (x86)\\SG Sistemas\\openssl')
    else:
        raise RuntimeError('Unknown architecture: ' + architecture)

    with tempfile.TemporaryDirectory() as tmp_dir:
        debug_build_directory = pathlib.Path(tmp_dir).joinpath('build-debug')
        release_build_directory = pathlib.Path(tmp_dir).joinpath('build-release')
        debug_install_directory = pathlib.Path(tmp_dir).joinpath('install-debug')
        release_install_directory = pathlib.Path(tmp_dir).joinpath('install-release')

        cmake_environment = os.environ.copy()
        cmake_environment['CC'] = 'clang-cl.exe'
        cmake_environment['CXX'] = 'clang-cl.exe'

        if architecture == 'x86':
            cmake_environment['CFLAGS'] = '-m32'
            cmake_environment['CXXFLAGS'] = '-m32'
        elif architecture == 'amd64':
            cmake_environment['CFLAGS'] = '-m64'
            cmake_environment['CXXFLAGS'] = '-m64'
        else:
            raise RuntimeError('Unknown architecture: ' + architecture)

        nmake_additional_arguments = []

        #
        # O NMake não suporta este argumento. Utilizar o JOM?
        #
        # if build_jobs is not None:
        #     nmake_additional_arguments.append('-j')
        #     nmake_additional_arguments.append(str(build_jobs))

        for build_type, build_dir, install_dir in [('RelWithDebInfo', release_build_directory, release_install_directory),
                                                   ('Debug', debug_build_directory, debug_install_directory)]:
            build_dir.mkdir()
            install_dir.mkdir()
            subprocess.run(args=['cmake',
                                '-G', 'NMake Makefiles',
                                '-DCMAKE_BUILD_TYPE=' + build_type,
                                '-DCMAKE_INSTALL_PREFIX:PATH=.',
                                '-DCMAKE_VERBOSE_MAKEFILE=ON',
                                '-DOPENSSL_ROOT_DIR=' + str(openssl_path),
                                str(source_directory)],
                        check=True,
                        cwd=str(build_dir),
                        env=cmake_environment,
                        stdout=sys.stdout,
                        stderr=sys.stderr)
            print("subprocess run 1")

            subprocess.run(args=['nmake'] + nmake_additional_arguments,
                           check=True,
                           cwd=str(build_dir),
                           env=cmake_environment,
                           stdout=sys.stdout,
                           stderr=sys.stderr)
            print("subprocess run 2")

            subprocess.run(args=['cmake', '-DCMAKE_INSTALL_PREFIX=' + str(install_dir), '-P', 'cmake_install.cmake'],
                           check=True,
                           cwd=str(build_dir),
                           env=cmake_environment,
                           stdout=sys.stdout,
                           stderr=sys.stderr)
            print("subprocess run 3")

        _merge_directories(install_directory, release_install_directory, debug_install_directory,
                           exclude=set(),
                           allow_non_existing={'bin/*', 'lib/*', 'cmake/deep-core-targets-*.cmake',
                                               'cmake/deep-cryptography-targets-*.cmake', 'cmake/deep-cryptography-xml-targets-*.cmake',
                                               'cmake/deep-launcher-targets-*.cmake', 'cmake/deep-launcher-curl-targets-*.cmake',
                                               'cmake/deep-launcher-libxml2-targets-*.cmake', 'cmake/deep-launcher-openssl-targets-*.cmake',
                                               'cmake/deep-xml-targets-*.cmake'})

        print('Done.', flush=True)

    return True


def _main() -> None:
    parser = argparse.ArgumentParser()
    parser.add_argument('--architecture', required=True, choices=['x86', 'amd64'])
    parser.add_argument('--dont-test', required=False, dest='disable_tests', action='store_true')
    parser.add_argument('--jobs', required=False, type=int)
    parser.add_argument('--source-directory', required=True, type=lambda v: pathlib.Path(v).absolute())
    parser.add_argument('--install-directory', required=True, type=lambda v: pathlib.Path(v).absolute())

    parsed_args = parser.parse_args()

    if not _msi_build(parsed_args.source_directory,
                            parsed_args.install_directory,
                            parsed_args.architecture,
                            parsed_args.disable_tests,
                            parsed_args.jobs):
        raise RuntimeError('Build failed!')


if __name__ == '__main__':
    _main()
