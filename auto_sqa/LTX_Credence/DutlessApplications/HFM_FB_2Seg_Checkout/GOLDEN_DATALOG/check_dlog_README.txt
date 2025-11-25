Golden Datalog Files

====================================================================
Test Program Design in tc.tp

- For functions with tst_name and evX8Exec as input arguments:
  add begin_datalog_file_02(tst_name, evX8Exec) at start of test.

- For functions with tst_name and not evX8Exec as input argument:
  add begin_datalog_file_01(tst_name) at start of test.

- Add end_datalog_file() at end of test

  These steps will add text to the datalog file to support the test file creation.
  e.g. 
    BEGIN DATALOG FILE dlog_Check_Cadence_API_evX1.txt
    <test results> 
    END DATALOG FILE

====================================================================
Test program Execution:

- Set datalog On, run the test program and verify all sites pass.
- In dataviewer: save as /tmp/datalog.txt
- > cd GOLDEN_DATALOG
- > check_dlog
- Verify ouput: "Test Passed"

The check_dlog command will do the following:

  1. Parse any optional command line arguments (see below)
  2. Delete old named datalog files in the /tmp directory
  3. Open /tmp/datalog.txt and create new named files in the /tmp directory
  4. diff the named files in /tmp with the corresponding files in GOLDEN_DATALOG directory.
  5. Report test results.

====================================================================
Test program Execution: Developer only
-- Set datalog On, run the test program and verify all sites pass.
-- dataviewer: save as /tmp/datalog.txt
-- cd GOLDEN_DATALOG
-- > check_dlog -creategoldenfiles [-debug]

This command will do the following after the named files have been created:

  1. Backup the existing gold files into a time-stamped directory
  2. Create new gold files that are copies of the ones just created in /tmp directory

  This will force the test to pass since there will be no file differences.
  It is up to the developer to verify that the new gold files are correct.
  For new files, manual verication is required.
  For existing files diff the files with those in the time stamped backup directory.
  If new files were added to the test case then the TestIDs may have changed but
  the other content should remain the same.
  The developer is responsible for updating the controlled golden files using cleartool.
  Note, the developer must have file write permission in the GOLDEN_DATALOG directory
  to run this command.

====================================================================
check_dlog command line arguments

-help
-debug
-creategoldenfiles

====================================================================
To compile check_dlog.cxx
- > g++ -g -ansi -pedantic-errors -Wall check_dlog.cxx -o check_dlog
