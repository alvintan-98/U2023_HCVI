
EUT's
-----
1. configVIS72HUT.ut

   Purpose: Test MP1 config driver functionality
   Owner:   Ben White
   Created: date unknown.

   History:
   Date:      Name     Description of change
   ================================================
   2018-05-23 ado      Added README file and RSRC_MSK test.

   Supported Testers: DMDx
                      Note:  the .una can be modified to run on DxV;
                      you must change "SDUCBIT" to "SDU3CBIT".
   Hardware Required:  One SDU board, one MP1 board in any slot
   Loadboard Required:  None


HUT's
-----
configMP1HUT.ut
    Tests:
    configMP1sDisplay
    configMP1s
    configMP1UnNumberedResources
    configMP1NumberedResources
    configMP1CustomResources
    checkRuntimeTagSpeed
    rsrcMask

