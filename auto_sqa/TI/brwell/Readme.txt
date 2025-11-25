TEST NAME: brwell
Program Name: F47F68XC02.eva
Apps engineer : 
Location : /vobs/auto_sqa/TI/brwell
Size of Program :~ 114 MByte
Tester types: VX500
Runs on Simulator : yes
Runs on Tester :
Needs Special simulator :no
Needs tpfusion :no

TEST TYPE:
CustomerApp
 
TEST EXECUTION METHOD:
autosqa

RELEASE:
R12.1.2/PMOS

PERSON:
TI application/Mahesh Dua
 
TEST FILE LOCATION:
/vobs/auto_sqa/TI/brwell
 
TEST APPLICATION:
F47F68XC02.eva
 
TEST DESCRIPTION: This is a scanautogen test program.
There were 2 SPR from TI after the R12.1.0 release SPR 96132 &  SPR 95954. 
SPR 95954 could be reproduced on a solaris 7 node, but not on SOlaris 8 node.
SPR 96132 could be reproduced on Solaris 8 node without tpfusion. 
Therefore we chose the test program specified in SPR 96132 to be added into autosqa to load without tpfusion. 
This particular test progarm was giving some errors/warning (due to test program issue) & also did not run the whole test flow(test program issue). 
Therefore the original test program has been modified so that it can load without errors & run the whole flow. the new version has evtc crash in R12.1.0 , but not in R12.1.2 , as the bug has been fixed in SPR 95954.



