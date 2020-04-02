#! /usr/bin/env python3

import argparse
import pathlib
import shutil
import subprocess
import os


def _build_impl(src_dir: pathlib.Path, output_dir: pathlib.Path, is_release: bool):
    if is_release:
        build_dir = src_dir.joinpath('build-release')
        build_type = 'Release'
    else:
        build_dir = src_dir.joinpath('build-debug')
        build_type = 'Debug'

    if build_dir.exists():
        RuntimeError('Diretorio ' + str(build_dir) + ' já existe')
    build_dir.mkdir()

    arch = os.environ['VSCMD_ARG_TGT_ARCH']
    if arch == 'x86':
        os.environ['CFLAGS'] = '-m32'
        os.environ['CXXFLAGS'] = '-m32'
    elif arch == 'x64':
        os.environ['CFLAGS'] = '-m64'
        os.environ['CXXFLAGS'] = '-m64'
    else:
        raise RuntimeError('Invalid target architecture: ' + arch)

    os.environ['PATH'] = os.environ['PATH'] + ';' + os.environ['SG_DIR']

    subprocess.run(args=['cmake', '-G', 'NMake Makefiles', '-DCMAKE_VERBOSE_MAKEFILE:BOOL=ON',
                         '-DCMAKE_VERBOSE_MAKEFILE:BOOL=ON', '-DCMAKE_INSTALL_PREFIX:PATH=.',
                         '-DBUILD_SHARED_LIBS=true', '-DCMAKE_C_COMPILER=clang-cl',
                         '-DCMAKE_CXX_COMPILER=clang-cl', '-DCMAKE_BUILD_TYPE=' + build_type, '../'],
                   check=True, cwd=str(build_dir))

    subprocess.run(args=['nmake', '/f', 'MakeFile'], check=True, cwd=str(build_dir))

    subprocess.run(args=['cmake', '-DCMAKE_INSTALL_PREFIX=' + str(output_dir), '-P', 'cmake_install.cmake'],
                   check=True, cwd=str(build_dir))


def _cmd_build(args):
    _build_impl(args.src_dir, args.output_dir, args.release)


def main():
    parser = argparse.ArgumentParser()

    parser.add_argument('--src-dir', dest='src_dir', type=pathlib.Path, required=True)
    parser.add_argument('--output-dir', dest='output_dir', type=pathlib.Path, required=True)
    parser.add_argument('--release', dest='release', action='store_true')
    parser.set_defaults(func=_cmd_build)

    args = parser.parse_args()
    args.func(args)


if __name__ == '__main__':
    main()
