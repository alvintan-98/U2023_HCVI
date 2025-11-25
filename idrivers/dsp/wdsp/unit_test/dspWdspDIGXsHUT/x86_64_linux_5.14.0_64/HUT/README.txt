List each HUT and AUT in this directory separately in this file:

HUT's
-----
1. dspWdspDIGXsHUT.ut

   Purpose: Test DSP properties (not APIs) that are dependent on PAx or DMDx WDSP DIG
   Owner:   Tom Lamson
   Created: 04/19/2019

   History:
   Date:      Name     Description of change
   ================================================
   03/12/2021 tmiller Updated README to add DMDx as supported tester type
   04/19/2019 tlamson Created

   Supported Tester: Xseries
   Supported Tester Models: PAx

   Supported Tester: DiamondX
   Supported Tester Models: DMDx

   Required HW: 1 WDSP on any slot
   Required Load Board: None

   API's Tested: None

   Limitations: The tests are focused on the WDSP instrument without any
   dependence on the other RF elements, e.g. RedDragon

   Notes: To optimize the SQA HUT testing time, properties that are not
     required to test on hardware are tested in the EUT (e.g. dspWdspDIGXsEUTLIB.cpp)

   Instructions: run dspWdspDIGXsHUT.ut on tester
     There could be up to two error messages like the following:
     Warning: WDSP:WDSP_PR_WAVEFORM_DATA::Read: captured count [some number] is not equal to expected count 100000000
     It is ok if there are two or fewer messages like that. It is not ok if there are more than two messages like that.
     All tests must pass.

   Debug support:
   'setenv WDSP_DIG_DEBUG' enables output of basic debug messages
   'setenv WDSP_DIG_DEBUG level' enables output of more detailed debug messages.

   Set OperatorVariable UtpAverageMod2_ExtendedFirmwareValidation to TRUE 
   to measure an extended set of UTP-Averaged Read-Back scenarios.
   - Note this validation is designed to run on a tester only.

2. dspWdspDIGXsTransferTimeHUT.ut

   Purpose: Test DSP transfer times that are dependent on PAx or DMDx WDSP DIG
   Owner:   Jim Panopulos
   Created: 03/11/2020

   History:
   Date:      Name     Description of change
   ================================================
   03/12/2021 tmiller Updated README to add DMDx as supported tester type
   03/11/2020 jpanopul Created

   Supported Tester: Xseries
   Supported Tester Models: PAx

   Supported Tester: DiamondX
   Supported Tester Models: DMDx

   Required HW: 1 WDSP on any slot
   Required Load Board: None

   API's Tested: None

   Limitations: The tests are focused on the WDSP instrument without any
   dependence on the other RF elements, e.g. RedDragon

   Notes: To optimize the SQA HUT testing time, properties that are not
     required to test on hardware are tested in the EUT (e.g. dspWdspDIGXsEUTLIB.cpp)

   Instructions: run dspWdspDIGXsTransferTimeHUT.ut on tester
     There should be no error messages. All tests must pass.

   Debug support:
   'setenv WDSP_DIG_DEBUG' enables output of basic debug messages
   'setenv WDSP_DIG_DEBUG level' enables output of more detailed debug messages.

3. dspWdsp2DIGXsHUT.ut

   Purpose: Test DSP properties (not APIs) that are dependent on PAx or DMDx WDSP DIG
   Owner:   Glenn Schuman
   Created: 10/10/2020

   History:
   Date:      Name     Description of change
   ================================================
   03/12/2021 tmiller Updated README to add DMDx as supported tester type
   10/10/2020 gschuman Created

   Supported Tester: Xseries
   Supported Tester Models: PAx

   Supported Tester: DiamondX
   Supported Tester Models: DMDx

   Required HW: 2 WDSP on any slot
   Required Load Board: None

   API's Tested: None

   Limitations: The tests are focused on the WDSP instrument without any
   dependence on the other RF elements, e.g. RedDragon

   Notes: To optimize the SQA HUT testing time, properties that are not
     required to test on hardware are tested in the EUT (e.g. dspWdspDIGXsEUTLIB.cpp)

   Instructions: run dspWdsp2DIGXsHUT.ut on tester
     There could be up to two error messages per WDSP slot like the following:
     Warning: WDSP:WDSP_PR_WAVEFORM_DATA::Read: captured count [some number] is not equal to expected count 100000000
     It is ok if there are two or fewer messages per WDSP slot like that. It is not ok if there are more than two messages per WDSP slot like that.
     All tests must pass.

   Debug support:
   'setenv WDSP_DIG_DEBUG' enables output of basic debug messages
   'setenv WDSP_DIG_DEBUG level' enables output of more detailed debug messages.

   Set OperatorVariable UtpAverageMod2_ExtendedFirmwareValidation to TRUE 
   to measure an extended set of UTP-Averaged Read-Back scenarios.
   - Note this validation is designed to run on a tester only.

4. dspWdsp2DIGXsTransferTimeHUT.ut

   Purpose: Test DSP transfer times that are dependent on PAx or DMDx WDSP DIG
   Owner:   Glenn Schuman
   Created: 10/10/2020

   History:
   Date:      Name     Description of change
   ================================================
   03/12/2021 tmiller Updated README to add DMDx as supported tester type
   10/10/2020 gschuman Created

   Supported Tester: Xseries
   Supported Tester Models: PAx

   Supported Tester: DiamondX
   Supported Tester Models: DMDx

   Required HW: 2 WDSP on any slot
   Required Load Board: None

   API's Tested: None

   Limitations: The tests are focused on the WDSP instrument without any
   dependence on the other RF elements, e.g. RedDragon

   Notes: To optimize the SQA HUT testing time, properties that are not
     required to test on hardware are tested in the EUT (e.g. dspWdspDIGXsEUTLIB.cpp)

   Instructions: run dspWdsp2DIGXsTransferTimeHUT.ut on tester
     There should be no error messages. All tests must pass.

   Debug support:
   'setenv WDSP_DIG_DEBUG' enables output of basic debug messages
   'setenv WDSP_DIG_DEBUG level' enables output of more detailed debug messages.

AUT's
-----
None

