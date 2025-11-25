// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: Sep 12, 2016
// File: RFCheckTestIDRegistry.h
// Description: RF DCV source file
//

#pragma once

static   DiagRegistry localRegistry[] =
{

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    // Title                                                                                         First     Last+1
    // ------------------------------------------                                                   --------  --------

    { "RFCheckSetup",                                                                              10000000,   10100000 },

    { "RFCheckModuleController_BoardIdentification",                                               10100000,   20000000 },
    { "RFCheckModuleController_SCBBus_DataBus",                                                    10200000,   20000000 },
    { "RFCheckModuleController_SCBBus_AddressBus",                                                 10300000,   20000000 },
    { "RFCheckModuleController_FPGAtoCPLD_DataBoundary",                                           10400000,   20000000 },
    { "RFCheckModuleController_FPGAtoCPLD_CrossCoupling",                                          10500000,   20000000 },
    { "RFCheckModuleController_PowerSupplyMonitors",                                               10600000,   20000000 },
    { "RFCheckModuleController_BoardTemperatureMonitor",                                           10700000,   20000000 },

    { "RFCheckGenerators_ReferenceMode",                                                           20100000,   30000000 },
    { "RFCheckGenerators_SelfTestMode",                                                            20200000,   30000000 },

    { "RFCheckAwgtoGenerator_RFReferenceSignal",                                                   30100000,   40000000 },
    { "RFCheckAwgtoGenerator_IModulation",                                                         30200000,   40000000 },
    { "RFCheckAwgtoGenerator_QModulation",                                                         30300000,   40000000 },
    { "RFCheckAwgtoGenerator_QuadratureModulation",                                                30400000,   40000000 },

    { "RFCheckPortModule_CPLD",                                                                    41000000,   50000000 },
    { "RFCheckPortModule_VoltageMonitor",                                                          42000000,   50000000 },
    { "RFCheckPortModule_InputCircuit",                                                            43000000,   50000000 },
    { "RFCheckPortModule_ReceiveCircuit",                                                          44000000,   50000000 },
    { "RFCheckPortModule_IF_RF_Circuit",                                                           45000000,   50000000 },
    { "RFCheckPortModule_LO",                                                                      46000000,   50000000 },
    { "RFCheckPortModule_NoiseSource",                                                             47000000,   50000000 },
    { "RFCheckPortModule_Isolation",                                                               48000000,   50000000 },

    { "RFCheck_DUTIO",                                                                             49000000,   50000000 },

    { "RFCheckLOMuxModule_CPLD_Revision",                                                          50100000,   60000000 },
    { "RFCheckLOMuxModule_PowerSupplyMonitors",                                                    50200000,   60000000 },
    { "RFCheckLOMuxModule_TemperatureMonitors",                                                    50300000,   60000000 },
    { "RFCheckLOMuxModule_OutputGainPath_Continuity",                                              50400000,   60000000 },
    { "RFCheckLOMuxModule_OutputGainPath_SwitchesIsolation",                                       50500000,   60000000 },
    { "RFCheckLOMuxModule_OutputBypassPath_Continuity",                                            50600000,   60000000 },
    { "RFCheckLOMuxModule_OutputBypassPath_SwitchesIsolation",                                     50700000,   60000000 },
    { "RFCheckLOMuxModule_InputDSA",                                                               50800000,   60000000 },
    { "RFCheckLOMuxModule_OutputDSA",                                                              50900000,   60000000 },
    { "RFCheckLOMuxModule_OutputGainPath_OutputSwitchTerminated",                                  51000000,   60000000 },
    { "RFCheckLOMuxModule_J5toDetector1",                                                          51100000,   60000000 },
    { "RFCheckLOMuxModule_J5toJ6",                                                                 51200000,   60000000 },
    { "RFCheckLOMuxModule_J5toJ7",                                                                 51300000,   60000000 },
    { "RFCheckLOMuxModule_J5toJ8",                                                                 51400000,   60000000 },
    { "RFCheckLOMuxModule_J8toDetector2",                                                          51500000,   60000000 },

    { "RFCheckRFAutoLoadBoard",                                                                    60100000,   70000000 },
    { "RFCheckRFAutoLoadBoard_MemoryStick",                                                        60200000,   70000000 },
    { "RFCheckRFAutoLoadBoard_CharacterizationData",                                               60300000,   70000000 },
    { "RFCheckRFAutoLoadBoard_ExternalSource",                                                     60400000,   70000000 },
    { "RFCheckRFAutoLoadBoard_PortSwitches",                                                       60500000,   70000000 },
    { "RFCheckRFAutoLoadBoard_TransferSwitches",                                                   60600000,   70000000 },
    { "RFCheckRFAutoLoadBoard_LeftRightInterconnect",                                              60700000,   70000000 },
    { "RFCheckRFAutoLoadBoard_VectorStandards",                                                    60800000,   70000000 },
    { "RFCheckRFAutoLoadBoard_Noise",                                                              60900000,   70000000 },

    { "RFCheckGeneratorToMux",                                                                     71000000,   80000000 },

    { "RFCheckMuxToPortModule",                                                                    81000000,   90000000 },

    { "RFCheckIFToDigitizer_PortModule1",                                                          91000000,  100000000 },
    { "RFCheckIFToDigitizer_PortModule2",                                                          92000000,  100000000 },
    { "RFCheckIFToDigitizer_PortModule3",                                                          93000000,  100000000 },
    { "RFCheckIFToDigitizer_PortModule4",                                                          94000000,  100000000 },

    { "RFDIGHBCheckFpgaRev",                                                                       110000000,  120000000 },
    { "RFDIGHBCheckTemperature",                                                                   120000000,  130000000 },
    { "RFDIGHBCheckPowerMonitors",                                                                 130000000,  140000000 },
    { "RFDIGHBCheckRegisters",                                                                     140000000,  150000000 },
    { "RFDIGHBCheckMemory",                                                                        150000000,  160000000 },
    { "RFDIGHBCheckAdc",                                                                           160000000,  170000000 },
    { "RFDIGHBCheckSamples",                                                                       170000000,  180000000 },
    { "RFDIGHBCheckFilters",                                                                       180000000,  190000000 },
    { "RFDIGHBCheckSyncBus",                                                                       190000000,  200000000 },

    { "RFCheckCleanup",                                                                            200000000,  205000000 },

    ///////////////////////////////////////////////////////////////////////////////////////
    { "", 0, 0 } // Array terminator
}; 



