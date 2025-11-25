Test Case: AWT CHECKOUT

Valid Releases: => R15.7.0

Purpose: To insure the proper operation of the AWT WAVE read/write/modify 
methods in enVision.

Original Test Case Developer: Gagik Hakobyan

Required Hardware:
    -- No specific requirements
    -- No loadboard is required
    -- Can also be run in Simulation
	
Setup Procedure:
    1) Set a Clearcase view
    2) Change directory to /vobs/auto_sqa/LTX_Credence/SyntaxTests/AWT_TEST_CASE/
    3) Copy the entire AWT_TEST_CASE folder to a local drive where you can set
       permissions (e.g. /u/[user_name]/AWT_TEST_CASE)
    4) Change directory to the local drive and change write permissions to all
	 
Test Procedure:
    1) set_os to the Release build under test
    2) Important Step: Change directory to where you copied the AWT_TEST_CASE 
       folder (in above Setup Procedure)
    3) Launch Optool
    4) Load test_awt_wave.eva
    5) Press Start
    6) The "success" message should be printed out to the Dataviewer screen 80 times
    7) Make sure there are no errors printed out either to the Dataviewer or ErrorTool

Passing Criteria:
    If all the above steps are performed and no errors are witnessed, this test may 
    be marked as passing in the SQA spreadsheet.

Notes:
    a) There is a gold results file in the directory, this can be viewed if you 
       are unsure about something you are seeing in the Dataviewer.
    b) This is a Cadence based test, and does not report a Pass/Fail result to 
       the BinTool or create a summary indicating the test passed. The test is graded 
       on its success by matching the correct number of "success" statements, or 
       diffing your results to the gold file.

	   
--------------------------------------------------------------
Readme file updated 2013-05-16, Joshua E. Burley, SQA 
