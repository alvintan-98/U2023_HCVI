File: /vobs/cx_test_programs/Maintenance/QfviChecker/README.txt

File Description:  
	Describes the content in the Qfvi Checker directory

Directory Content:
	Directory contains soft links to Qtmu Checker test files in test_method directory.
	Soft links are used to preserve the version history,
	and allow branch-to-branch merges,

    Note: Some of the soft links end in ".cpp"
	but actually point to ".cxx" files at the other end.

	Once the UOP, UOD, UOX, and UTL directories are aligned,
	new elements will eventually be created here.
	The original history will remain in the old clearcase locations:
	  /vobs/src/diags/x_series/qfvi/test_method

	The following 6 tests are not finished, that's why simbolic links are not created in this folder:
	  /vobs/src/diags/x_series/qfvi/test_method/CalRelayDVMTest.cxx
	  /vobs/src/diags/x_series/qfvi/test_method/CalResRelayTest.cxx
	  /vobs/src/diags/x_series/qfvi/test_method/ForceCurrentMeasCurrentCalR.cxx
	  /vobs/src/diags/x_series/qfvi/test_method/ForceCurrentMeasCurrentOVI.cxx
	  /vobs/src/diags/x_series/qfvi/test_method/IClampChanToChan.cxx
	  /vobs/src/diags/x_series/qfvi/test_method/SanityTest.cxx
	Anyway everything ready to use them. Create link when ready and uncomment their call in QfviChecker.cpp
