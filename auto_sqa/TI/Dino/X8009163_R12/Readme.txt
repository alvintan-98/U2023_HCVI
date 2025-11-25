TEST NAME: Dino
Program Name: X8009163.eva
Apps engineer : 

Size of Program :~ 37509KByte

Tester types: DNT,VX500. Doed not run on VX4 because pattern compilation fails for VX4.

Runs on Simulator :yes
Runs on Tester :yes
Needs Special simulator :no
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

# Enter operator name (1-8 alphnums) -->  $USER
#               Enter the diffusion lot number -->  1234567
#           Enter SMS370 lot number (7 digits) -->  1234567
# Enter UTT (enter 0 for probe or unknown UTT) -->  1
#                            Enter Work Center -->  2445
#      Enter SMS Device Name from SMS traveler -->  X8009163
#                   Select the value for TILot -->  4: Engineering
#               Select the value for TIFabSite -->  4: DM4FAB
#           Select the value for TIHandlerType -->  3: HandTest
#              Select the value for TITestSite -->  3: TS_EBT
#              Select the value for TITestArea -->  9: FT
#            Select the value for TIScreenType -->  7: OTHER_SCREEN
#            Select the value for TIDeviceType -->  1: PDT_Tri_Site_AdapterBoard
#              Select the value for TITestTemp -->  5: Temp_25_Degrees_C
#              Select the value for TITestType -->  5: FT
#
  	


 

TEST OUTPUT:
  

TEST POSTCONDITION:
 
