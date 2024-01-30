add_test( ArchiveWriterTest.WriteZipFile /home/gustavos/work/projetos/dev/deepbase/build/install-root/bin/autotest_deep_archived [==[--gtest_filter=ArchiveWriterTest.WriteZipFile]==] --gtest_also_run_disabled_tests)
set_tests_properties( ArchiveWriterTest.WriteZipFile PROPERTIES WORKING_DIRECTORY /home/gustavos/work/projetos/dev/deepbase/build/tests/auto/archive SKIP_REGULAR_EXPRESSION [==[\[  SKIPPED \]]==])
set( executable.autotest_deep_archive_TESTS ArchiveWriterTest.WriteZipFile)
