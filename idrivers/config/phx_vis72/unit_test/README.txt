
EUT's
-----
1. configVIS72EUT.ut

   Purpose: Test all VI APIs on VIS72, including defaults
   Owner:   Niek Colijn
   Created: 03/14/2013

   History:
   Date:    Name     Description of change
   ================================================
   03/14/13 ado      Created
   08/25/14 nco      Updated SUT, test caldata structure
   03/03/15 vkurkchi Replace ExecuteSetupObject with UnitTestSetupObjects
   25/03/15 ado      Added findEeprom function to configPMVIxs
                     Fixed test names VIS72 -> PMVIx

   Supported Testers: Phoenix

    Tests:
    - configPMVIxsDisplay
    - configPMVIxs
    - configPMVIxUnNumberedResources
    - configPMVIxNumberedResources

SUT's
-----
2. configVIS72SUT.ut
    
    Tests:
    - FieldOnlyCalTest
    - FactoryAndFieldCalTest
    - NoCalWithExistingCalFileTest


HUT's
-----
None


AUT's
-----
None


