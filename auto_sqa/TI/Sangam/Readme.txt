Readme File

TEST NAME: Sangam

Program Name : 7300DP213.eva

LTX Apps engineer: Jeff Thacker
Location: /vobs/auto_sqa/TI/Sangam
Size of Program:    740 MByte
Tester types:       VX500, VX4 (with dpro4 module)

NOTE:

1. Can only be run on R12.0.0 and further releases.
2. Program has been modified to run on the simulator by Jeff Thacker.
3. Sangam can only be run on a VX500 & VX4 tester / simulator with dpro4 module in it.
4. It needs a to set an environment variable to run on VX500 simulator
   that is setenv EV_USEPTS 1

Runs on Simulator:       Yes
Runs on Tester:          Yes
Needs Special simulator: Yes (dpro4 module should be present)
Needs tpfusion:          Yes (Can be run using launcher also)
Are Directories clean:   Yes
Are Patterns Compiled:   Yes
Has Read me file:        Yes
Are test methods GCC compliant ? There are NO test methods in this application

TEST TYPE: TI DSP Customer Application

TEST EXECUTION METHOD: Manual

RELEASE: PMOS
 

PERSON: Jeff Thacker
 

TEST FILE LOCATION: /user/sjbuilds17/talwar_builds/dallas_apps/Sangam/Sangam_sqa_sim
 

TEST APPLICATION: 7300DP213.eva

TEST DESCRIPTION:
Testing Sangam application.
Note:  When taking TTM data, clear out the STDFV4 datalog entry in the datalog setup.
 

TESTER HARDWARE REQUIRED:

TEST PRECONDITION:


TEST PROCEDURE:
Place the device in the socket
If the app bins to opens, you have probably misplaced the device.
The best way to ensure that the device is placed propperly is to make sure that 
all 4 edges of the device are equidistant from the socket edges.

             TIOperatorName       1
                    TIFELot       1
                TISMS370Lot       1234567
                      TIUTT       1
            TIDeviceProgram       7300DP213
               TIWorkCenter       1
            TISMSDeviceName       1
                      TILot       EngineeringLot 
                  TIFabSite       DM4FAB
              TIHandlerType       HandTest
                 TITestSite       TS_EBT
                 TITestArea       FT
           TITestAreaString       FT
               TIScreenType       OTHER_SCREEN
               TIDeviceType       FT_DUAL_KNS_PG2
                 TITestTemp       Temp_25_Degrees_C
                 TITestType       FT
            TITestTempValue       25



TEST OUTPUT:  Bin 1
 
