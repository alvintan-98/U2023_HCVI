Since turn on debugDump for TaskDescTest cause temp large file to create
during nightly build, we decided to turn off this feature and whenever there
is a problem, if you want to turn on this feature for viewing, then do it by
setenv DUMP_TASKDESC 1 prior to running the TaskDescTest.ut
