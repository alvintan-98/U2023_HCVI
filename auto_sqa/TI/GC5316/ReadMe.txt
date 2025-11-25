TEST NAME: GC5316
Program Name: X8025705C.eva
Apps engineer : 
Location : /net/lucky1/bakshi_build/cust_apps/GC5316_saveas_R11.1.4.2
Size of Program :~ 421 MByte
Tester types: DNT,VX500,VX4
Runs on Simulator :
Runs on Tester :
Needs Special simulator :
Needs tpfusion :yes

TEST TYPE:
CustomerApp
 
TEST EXECUTION METHOD:
Manual

RELEASE:
PMOS

PERSON:
-None
 
TEST FILE LOCATION:
/net/tx-420r/vol1/SQA/SQA_APPS/GC5316
 
TEST APPLICATION:
X8025705C.eva
 
TEST DESCRIPTION:
Testing the GC5316 application.

TESTER HARDWARE REQUIRED:
DSCM required

TEST PRECONDITION:
Removed device from socket before loading.

TEST PROCEDURE:
Use tpfusion to load.
  		TIOperatorName       1
                    TIFELot       1234567
                TISMS370Lot       1234567
                      TIUTT       1
            TIDeviceProgram       X8025705C
               TIWorkCenter       2445
            TISMSDeviceName       X8025705C
                      TILot       EngineeringLot
                  TIFabSite       DM4FAB
              TIHandlerType       HandTest
                 TITestSite       TS_EBT
                 TITestArea       FT
                 TICardType       UNKNOWNCARD
               TIDeviceType       ECT_FT_ZED
                 TITestTemp       Temp_25_Degrees_C
                 TITestType       FT
            TITestTempValue       25


 

TEST OUTPUT:
  

TEST POSTCONDITION:
 
