This directory contains a test case for validating Scan Patterns
load and execution for testers which contain FX1 and/or FX2 cards.

Version History

Version number       Eva name                      Comments

Version 1      WMK   ScanValidation_090717.eva     Original Test case created by Bill Kordes.

Version 1.1    GLT    ScanValidation_20100610.eva  Updated to add a test for a case which caused
                                                   the pattern load to crash/hang(SPR 129474). This
                                                   version will cause a hang/crash if you use the
                                                   Scan_FX2_MixedChanMode_S2_FVLB2PinMap adapterboard
                                                   on a build before R15.4.X.xx20100609.
