#pragma once
/*************************************************************************\
* (c) Copyright 2019-2019, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
// Author: Dennis Lia
// Description: REDDRAGON DCV source file

static   DiagRegistry localRegistry[] =
{
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    // Title                                                                                  First       Last+1
    // ------------------------------------------                                           ---------   ---------

    { "REDDRAGONCheckSetup",                                                                 10000000,   10100000 },

    { "REDDRAGONCheckModuleControllerMonitors",                                              10100000,   20000000 },
    { "REDDRAGONCheckMuxMonitors",                                                           10200000,   20000000 },
    { "REDDRAGONCheckPortMonitors",                                                          10300000,   20000000 },
    { "REDDRAGONCheckAutoCalExtGen",                                                         10400000,   20000000 },

    { "REDDRAGONCheckModuleController_BoardIdentification",                                  20100000,   30000000 },
    { "REDDRAGONCheckModuleController_SCBBus_DataBus",                                       20200000,   30000000 },
    { "REDDRAGONCheckModuleController_SCBBus_AddressBus",                                    20300000,   30000000 },
    { "REDDRAGONCheckModuleController_FPGAtoCPLD_DataBoundary",                              20400000,   30000000 },
    { "REDDRAGONCheckModuleController_FPGAtoCPLD_CrossCoupling",                             20500000,   30000000 },
    { "REDDRAGONCheckModuleController_PowerSupplyMonitors",                                  20600000,   30000000 },
    { "REDDRAGONCheckModuleController_BoardTemperatureMonitor",                              20700000,   30000000 },

    { "REDDRAGONCheckAwgtoGenerator_RFReferenceSignal",                                      30100000,   40000000 },
    { "REDDRAGONCheckAwgtoGenerator_IModulation",                                            30200000,   40000000 },
    { "REDDRAGONCheckAwgtoGenerator_QModulation",                                            30300000,   40000000 },
    { "REDDRAGONCheckAwgtoGenerator_QuadratureModulation",                                   30400000,   40000000 },

    { "REDDRAGONCheckPortModule_CPLD",                                                       41000000,   50000000 },
    { "REDDRAGONCheckPortModule_VoltageMonitor",                                             42000000,   50000000 },
    { "REDDRAGONCheckPortModule_LO",                                                         46000000,   50000000 },
    { "REDDRAGONCheckPortModule_NoiseSource",                                                47000000,   50000000 },

    { "REDDRAGONCheck_DUTIO",                                                                49000000,   50000000 },

    { "REDDRAGONCheckMuxModule_CPLD_Revision",                                               50100000,   60000000 },
    { "REDDRAGONCheckMuxModule_PowerSupplyMonitors",                                         50200000,   60000000 },
    { "REDDRAGONCheckMuxModule_TemperatureMonitors",                                         50300000,   60000000 },
    { "REDDRAGONCheckMuxModule_OutputGainPath_Continuity",                                   50400000,   60000000 },
    { "REDDRAGONCheckMuxModule_OutputGainPath_SwitchesIsolation",                            50500000,   60000000 },
    { "REDDRAGONCheckMuxModule_OutputBypassPath_Continuity",                                 50600000,   60000000 },
    { "REDDRAGONCheckMuxModule_OutputBypassPath_SwitchesIsolation",                          50700000,   60000000 },
    { "REDDRAGONCheckMuxModule_InputDSA",                                                    50800000,   60000000 },
    { "REDDRAGONCheckMuxModule_OutputDSA",                                                   50900000,   51000000 },
    { "REDDRAGONCheckMuxModule_OutputGainPath_OutputSwitchTerminated",                       51000000,   52000000 },
    { "REDDRAGONCheckMuxModule_J6toDetector1",                                               52000000,   53000000 },
    { "REDDRAGONCheckMuxModule_J6toJ7",                                                      53000000,   54000000 },
    { "REDDRAGONCheckMuxModule_J6toJ8",                                                      54000000,   55000000 },
    { "REDDRAGONCheckMuxModule_J8toDetector2",                                               55000000,   56000000 },

    { "REDDRAGONCheckREDDRAGONAutoLoadBoard",                                                60100000,   70000000 },
    { "REDDRAGONCheckREDDRAGONAutoLoadBoard_MemoryStick",                                    60200000,   70000000 },
    { "REDDRAGONCheckREDDRAGONAutoLoadBoard_CharacterizationData",                           60300000,   70000000 },
    { "REDDRAGONCheckREDDRAGONAutoLoadBoard_ExternalSource",                                 60400000,   70000000 },
    { "REDDRAGONCheckREDDRAGONAutoLoadBoard_PortSwitches",                                   60500000,   70000000 },
    { "REDDRAGONCheckREDDRAGONAutoLoadBoard_TransferSwitches",                               60600000,   70000000 },
    { "REDDRAGONCheckREDDRAGONAutoLoadBoard_LeftRightInterconnect",                          60700000,   70000000 },
    { "REDDRAGONCheckREDDRAGONAutoLoadBoard_VectorStandards",                                60800000,   70000000 },
    { "REDDRAGONCheckREDDRAGONAutoLoadBoard_Noise",                                          60900000,   70000000 },

    { "REDDRAGONCheckGeneratorToMux",                                                        71000000,   80000000 },

    { "REDDRAGONCheckMuxToPortModule",                                                       81000000,   90000000 },

    { "DIGHBCheckFpgaRev",                                                                  110000000,  120000000 },
    { "DIGHBCheckTemperature",                                                              120000000,  130000000 },
    { "DIGHBCheckPowerMonitors",                                                            130000000,  140000000 },
    { "DIGHBCheckRegisters",                                                                140000000,  150000000 },
    { "DIGHBCheckMemory",                                                                   150000000,  160000000 },
    { "DIGHBCheckAdc",                                                                      160000000,  170000000 },
    { "DIGHBCheckSamples",                                                                  170000000,  180000000 },
    { "DIGHBCheckFilters",                                                                  180000000,  190000000 },
    { "DIGHBCheckSyncBus",                                                                  190000000,  200000000 },

    { "REDDRAGONCalModulationAwg",                                                          200000000,  210000000 },
    { "REDDRAGONCheckConnectionsAWG",                                                       210000000,  220000000 },
    { "REDDRAGONCheckConnectionsAWGKS",                                                     220000000,  230000000 },

    { "AWGKSCheckTriggers",                                                                 300001000,  300002000 },
    { "REDDRAGONCheckAwgkstoGenerator",                                                     300500000,  340000000 },
    { "REDDRAGONCheckAwgkstoGenerator_RFReferenceSignal",                                   301000000,  340000000 },
    { "REDDRAGONCheckAwgkstoGenerator_IModulation",                                         302000000,  340000000 },
    { "REDDRAGONCheckAwgkstoGenerator_QModulation",                                         303000000,  340000000 },
    { "REDDRAGONCheckAwgkstoGenerator_QuadratureModulation",                                304000000,  340000000 },

    { "REDDRAGONCheckPortModule_InputCircuit",                                              310000000,  320000000 },
    { "REDDRAGONCheckPortModule_ReceiveCircuit",                                            320000000,  330000000 },
    { "REDDRAGONCheckPortModule_RF_VectorDSA",                                              330000000,  340000000 },
    { "REDDRAGONCheckPortModule_RF_Amplifier_LNA1",                                         340000000,  350000000 },
    { "REDDRAGONCheckPortModule_RF_DutDSA",                                                 350000000,  360000000 },
    { "REDDRAGONCheckPortModule_RF_Amplifier_LNA2",                                         360000000,  370000000 },
    { "REDDRAGONCheckPortModule_RF_Discriminator",                                          370000000,  380000000 },

    { "REDDRAGONCheckPortModule_IF_Diplexer",                                               380000000,  390000000 },
    { "REDDRAGONCheckPortModule_IF_DSA7",                                                   390000000,  400000000 },
    { "REDDRAGONCheckPortModule_IF_Filter",                                                 400000000,  410000000 },
    { "REDDRAGONCheckPortModule_Isolation",                                                 430000000,  440000000 },

    { "REDDRAGONCheckMSB_DSA",                                                              410000000,  420000000 },
    { "REDDRAGONCheckMSB_Filter",                                                           420000000,  430000000 },
    { "REDDRAGONCheckPortModuleNoiseReceive",                                               430000000,  440000000 },
    { "REDDRAGONCheckPortModuleNoiseSource",                                                440000000,  450000000 },
    { "REDDRAGONCheckPXISwitch",                                                            450000000,  460000000 },


    { "REDDRAGONCheckCleanup",                                                              230000000,  235000000 },

    ///////////////////////////////////////////////////////////////////////////////////////
    { "", 0, 0 } // Array terminator
};
