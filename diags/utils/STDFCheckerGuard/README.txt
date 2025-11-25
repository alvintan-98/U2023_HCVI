Version: 0.94

Run STDFCheckerGuard from the command line. Takes 2 parameters (the first one is mandatory):
   1. the STDF file name (.std or .std_open) or the full directory path name where all the (.std or .std_open) files are.
   2. GuardBand value (default is 1.0)
Here is an example to examin one file with guardband of 90%:
   >STDFCheckerGuard /user/dcv_char/ca-sqa-dmdx1-d4/20230714_U1909-SQA20230712/vis16_cal_Slot11_SN1038016_2023-07-17_10.51.32.std 0.9
or examining a directory full of .std files  with guardband of 90%:
   >STDFCheckerGuard /opt/ltx_nic/checker_dlog/ 0.9

The STDFCheckerGuard will look at all the records and if there is any measurement that is outside of the new guardBand limit, it will display it. 
The display will show the testID, Slot, Pin, Original Limits(LL/HL), Limits GuardBanded(LLG/HLG), Measurement(MS) and TestName . 
The display will also show '-F-' at the begining of the log if it fails the Original limits. Here is an example:
      ID           | S   | P     | LL         | LLG       | MS            | HLG            | HL          | Test Name
      17000492    46   110          -1.8         -1.62       6.08627         6.085             6.5       GX1 Calibration/PreDrive High Cal (HV)/Measurement of seg 61:point 1
-F-     207001    18    46          0.42         0.428  -0.000317788         0.572            0.58       PMVI Verify/Fullload test point load, chan 24-47/Current measurement

To skip test Names, set the following env var to point to a file that contains the list of testNames to skip:   
   >setenv STDFCheckerGuard_FILE_TestNamesToSkip /user/dcvtools/STDFCheckerGuard/TestNamesToSkip.txt
To skip test IDs, set the following env var to point to a file that contains the list of testId's to skip:   
   >setenv STDFCheckerGuard_FILE_TestIDsToSkip /user/dcvtools/STDFCheckerGuard/TestIDsToSkip.txt
To limit the number of datalogs to print per std file, set the following env var:   
   >setenv STDFCheckerGuard_MAX_LOG_PER_SLOT 20


Vobs location: /vobs/diags/utils/STDFCheckerGuard/
Destination: /opt/ltx/releases/asawaya_U1909_SPR_191654_Jan18/updates/257900/inhouse/x86_64_linux_3.10.0/bin/STDFCheckerGuard

When copying it as a standalone, need to also copy the relative dependent libraries in /lib64/. 
Here are the libraries dependencies:
/user/dcvtools  % ls STDFCheckerGuard/*
STDFCheckerGuard/TestIDsToSkip.txt  STDFCheckerGuard/TestNamesToSkip.txt

STDFCheckerGuard/bin:
STDFCheckerGuard

STDFCheckerGuard/lib64:
libboost_filesystem-unison.so.1.62.0  libboost_iostreams-unison.so.1.62.0  libboost_system-unison.so.1.62.0  libCosmLib.so  libltxcstdf.so  libsys.so
