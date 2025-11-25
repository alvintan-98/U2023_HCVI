// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: Aug 16, 2016
// File: RAVENCheckTestIDRegistry.h
// Description: RAVEN DCV source file
//

#pragma once

static   DiagRegistry localRegistry[] =
{

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    // Title                                                                                  First     Last+1
    // ------------------------------------------                                             -------  --------

    { "RAVENCheckSetup",                                                                       10000000,   10100000 },

    { "RAVENCheckModuleControllerMonitors",                                                    10100000,   20000000 },
    { "RAVENCheckMuxMonitors",                                                                 10200000,   20000000 },
    { "RAVENCheckPortMonitors",                                                                10300000,   20000000 },

    { "RAVENCheckModuleController_BoardIdentification",                                        20100000,   30000000 },
    { "RAVENCheckModuleController_SCBBus_DataBus",                                             20200000,   30000000 },
    { "RAVENCheckModuleController_SCBBus_AddressBus",                                          20300000,   30000000 },
    { "RAVENCheckModuleController_FPGAtoCPLD_DataBoundary",                                    20400000,   30000000 },
    { "RAVENCheckModuleController_FPGAtoCPLD_CrossCoupling",                                   20500000,   30000000 },
    { "RAVENCheckModuleController_PowerSupplyMonitors",                                        20600000,   30000000 },
    { "RAVENCheckModuleController_BoardTemperatureMonitor",                                    20700000,   30000000 },

    { "RAVENCheckGenerators_ReferenceMode",                                                    30500000,   30000000 },
    { "RAVENCheckGenerators_SelfTestMode",                                                     30600000,   30000000 },

    { "RAVENCheckAwgtoGenerator_RFReferenceSignal",                                            30100000,   40000000 },
    { "RAVENCheckAwgtoGenerator_IModulation",                                                  30200000,   40000000 },
    { "RAVENCheckAwgtoGenerator_QModulation",                                                  30300000,   40000000 },
    { "RAVENCheckAwgtoGenerator_QuadratureModulation",                                         30400000,   40000000 },

    { "RAVENCheckPortModuleRcv",                                                               44000000,   50000000 },
    { "RAVENCheckPortModuleIF",                                                                45000000,   50000000 },

    { "RAVENCheckPortModule_CPLD",                                                             41000000,   50000000 },
    { "RAVENCheckPortModule_VoltageMonitor",                                                   42000000,   50000000 },
    { "RAVENCheckPortModule_InputCircuit",                                                     43000000,   50000000 },
    { "RAVENCheckPortModule_LO",                                                               46000000,   50000000 },
    { "RAVENCheckPortModule_NoiseSource",                                                      47000000,   50000000 },

    { "RAVENCheckSrcMuxModule",                                                                48000000,   50000000 },

    { "RAVENCheck_DUTIO",                                                                      49000000,   50000000 },

    { "RAVENCheckLOMuxModule_CPLD_Revision",                                                   50100000,   60000000 },
    { "RAVENCheckLOMuxModule_PowerSupplyMonitors",                                             50200000,   60000000 },
    { "RAVENCheckLOMuxModule_TemperatureMonitors",                                             50300000,   60000000 },
    { "RAVENCheckLOMuxModule_OutputGainPath_Continuity",                                       50400000,   60000000 },
    { "RAVENCheckLOMuxModule_OutputGainPath_SwitchesIsolation",                                50500000,   60000000 },
    { "RAVENCheckLOMuxModule_OutputBypassPath_Continuity",                                     50600000,   60000000 },
    { "RAVENCheckLOMuxModule_OutputBypassPath_SwitchesIsolation",                              50700000,   60000000 },
    { "RAVENCheckLOMuxModule_InputDSA",                                                        50800000,   60000000 },
    { "RAVENCheckLOMuxModule_OutputDSA",                                                       50900000,   60000000 },
    { "RAVENCheckLOMuxModule_OutputGainPath_OutputSwitchTerminated",                           51000000,   60000000 },
    { "RAVENCheckLOMuxModule_J5toDetector1",                                                   51100000,   60000000 },
    { "RAVENCheckLOMuxModule_J5toJ6",                                                          51200000,   60000000 },
    { "RAVENCheckLOMuxModule_J5toJ7",                                                          51300000,   60000000 },
    { "RAVENCheckLOMuxModule_J5toJ8",                                                          51400000,   60000000 },
    { "RAVENCheckLOMuxModule_J8toDetector2",                                                   51500000,   60000000 },

    { "RAVENCheckAutoLoadBoard",                                                               60100000,   70000000 },
    { "RAVENCheckAutoLoadBoard_MemoryStick",                                                   60200000,   70000000 },
    { "RAVENCheckAutoLoadBoard_CharacterizationData",                                          60300000,   70000000 },
    { "RAVENCheckAutoLoadBoard_ExternalSource",                                                60400000,   70000000 },
    { "RAVENCheckAutoLoadBoard_PortSwitches",                                                  60500000,   70000000 },
    { "RAVENCheckAutoLoadBoard_TransferSwitches",                                              60600000,   70000000 },
    { "RAVENCheckAutoLoadBoard_LeftRightInterconnect",                                         60700000,   70000000 },
    { "RAVENCheckAutoLoadBoard_VectorStandards",                                               60800000,   70000000 },
    { "RAVENCheckAutoLoadBoard_Noise",                                                         60900000,   70000000 },

    { "RAVENCheckGeneratorToMux",                                                              71000000,   80000000 },

    { "RAVENCheckMuxToPortModule",                                                             81000000,   90000000 },

    { "RAVENCheckIFToDigitizer_PortModule1",                                                   91000000,  100000000 },
    { "RAVENCheckIFToDigitizer_PortModule2",                                                   92000000,  100000000 },
    { "RAVENCheckIFToDigitizer_PortModule3",                                                   93000000,  100000000 },
    { "RAVENCheckIFToDigitizer_PortModule4",                                                   94000000,  100000000 },

    { "DIGHBCheckFpgaRev",                                                                    110000000,  120000000 },
    { "DIGHBCheckTemperature",                                                                120000000,  130000000 },
    { "DIGHBCheckPowerMonitors",                                                              130000000,  140000000 },
    { "DIGHBCheckRegisters",                                                                  140000000,  150000000 },
    { "DIGHBCheckMemory",                                                                     150000000,  160000000 },
    { "DIGHBCheckAdc",                                                                        160000000,  170000000 },
    { "DIGHBCheckSamples",                                                                    170000000,  180000000 },
    { "DIGHBCheckFilters",                                                                    180000000,  190000000 },
    { "DIGHBCheckSyncBus",                                                                    190000000,  200000000 },

    { "RAVENCheckCleanup",                                                                    200000000,  205000000 },

    ///////////////////////////////////////////////////////////////////////////////////////
    { "", 0, 0 } // Array terminator
}; 



