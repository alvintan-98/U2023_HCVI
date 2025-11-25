// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: May 10, 2010
// File: RF32CheckTestIDRegistry.h
// Description: RF32 DCV source file
// 

#ifndef RF32CHECKTESTIDREGISTRY_H
#define RF32CHECKTESTIDREGISTRY_H

#include <diagRegistryClass.hxx>

static   DiagRegistry localRegistry[] =
{
    
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    // Title                                                                                         First     Last+1
    // ------------------------------------------                                                   --------  --------
    
    { "RF32CheckSetup",                                                                              10000000,   10100000 },

    { "RF32CheckModuleController_BoardIdentification",                                               10100000,   20000000 },
    { "RF32CheckModuleController_SCBBus_DataBus",                                                    10200000,   20000000 },
    { "RF32CheckModuleController_SCBBus_AddressBus",                                                 10300000,   20000000 },
    { "RF32CheckModuleController_FPGAtoCPLD_DataBoundary",                                           10400000,   20000000 },
    { "RF32CheckModuleController_FPGAtoCPLD_CrossCoupling",                                          10500000,   20000000 },
    { "RF32CheckModuleController_PowerSupplyMonitors",                                               10600000,   20000000 },
    { "RF32CheckModuleController_BoardTemperatureMonitor",                                           10700000,   20000000 },
    { "RF32CheckModuleController_RelayCount",                                                        10800000,   20000000 },

    { "RF32CheckGenerators_ReferenceMode",                                                           20100000,   30000000 },
    { "RF32CheckGenerators_SelfTestMode",                                                            20200000,   30000000 },

    { "RF32CheckAwgtoGenerator_RFReferenceSignal",                                                   30100000,   40000000 },
    { "RF32CheckAwgtoGenerator_IModulation",                                                         30200000,   40000000 },
    { "RF32CheckAwgtoGenerator_QModulation",                                                         30300000,   40000000 },
    { "RF32CheckAwgtoGenerator_QuadratureModulation",                                                30400000,   40000000 },

    { "RF32CheckPortModule_CPLD",                                                                    41000000,   50000000 },
    { "RF32CheckPortModule_VoltageMonitor",                                                          42000000,   50000000 },
    { "RF32CheckPortModule_InputCircuit",                                                            43000000,   50000000 },
    { "RF32CheckPortModule_ReceiveCircuit",                                                          44000000,   50000000 },
    { "RF32CheckPortModule_IF_RF_Circuit",                                                           45000000,   50000000 },
    { "RF32CheckPortModule_LO",                                                                      46000000,   50000000 },
    { "RF32CheckPortModule_NoiseSource",                                                             47000000,   50000000 },
    { "RF32CheckPortModule_Isolation",                                                               48000000,   50000000 },

    { "RF32Check_DUTIO",                                                                             49000000,   50000000 },

    { "RF32CheckDistributionModule_CPLD_Revision",                                                   50100000,   60000000 },
    { "RF32CheckDistributionModule_PowerSupplyMonitors",                                             50200000,   60000000 },
    { "RF32CheckDistributionModule_TemperatureMonitors",                                             50300000,   60000000 },
    { "RF32CheckDistributionModule_OutputGainPath_Continuity",                                       50400000,   60000000 },
    { "RF32CheckDistributionModule_OutputGainPath_SwitchesIsolation",                                50500000,   60000000 },
    { "RF32CheckDistributionModule_OutputBypassPath_Continuity",                                     50600000,   60000000 },
    { "RF32CheckDistributionModule_OutputBypassPath_SwitchesIsolation",                              50700000,   60000000 }, 
    { "RF32CheckDistributionModule_InputDSA",                                                        50800000,   60000000 },
    { "RF32CheckDistributionModule_OutputDSA",                                                       50900000,   60000000 },
    { "RF32CheckDistributionModule_OutputGainPath_OutputSwitchTerminated",                           51000000,   60000000 },
    { "RF32CheckDistributionModule_J5toDetector1",                                                   51100000,   60000000 },
    { "RF32CheckDistributionModule_J5toJ6",                                                          51200000,   60000000 },
    { "RF32CheckDistributionModule_J5toJ7",                                                          51300000,   60000000 },
    { "RF32CheckDistributionModule_J5toJ8",                                                          51400000,   60000000 },
    { "RF32CheckDistributionModule_J8toDetector2",                                                   51500000,   60000000 },

    { "RF32CheckRF32AutoLoadBoard",                                                                  60100000,   70000000 },
    { "RF32CheckRF32AutoLoadBoard_MemoryStick",                                                      60200000,   70000000 },
    { "RF32CheckRF32AutoLoadBoard_CharacterizationData",                                             60300000,   70000000 },
    { "RF32CheckRF32AutoLoadBoard_ExternalSource",                                                   60400000,   70000000 },
    { "RF32CheckRF32AutoLoadBoard_PortSwitches",                                                     60500000,   70000000 },
    { "RF32CheckRF32AutoLoadBoard_TransferSwitches",                                                 60600000,   70000000 },
    { "RF32CheckRF32AutoLoadBoard_LeftRightInterconnect",                                            60700000,   70000000 },
    { "RF32CheckRF32AutoLoadBoard_VectorStandards",                                                  60800000,   70000000 },
    { "RF32CheckRF32AutoLoadBoard_Noise",                                                            60900000,   70000000 },

    { "RF32CheckGeneratorToDistributionModule_J5",                                                   71000000,   80000000 },
    { "RF32CheckGeneratorToDistributionModule_J8",                                                   72000000,   80000000 },

    { "RF32CheckDistributionModuleToPortModule_J7",                                                  81000000,   90000000 },
    { "RF32CheckDistributionModuleToPortModule_J8",                                                  82000000,   90000000 },
    { "RF32CheckDistributionModuleToPortModule_J5",                                                  83000000,   90000000 },

    { "RF32CheckIFToDigitizer_PortModule1",                                                          91000000,  100000000 },
    { "RF32CheckIFToDigitizer_PortModule2",                                                          92000000,  100000000 },
    { "RF32CheckIFToDigitizer_PortModule3",                                                          93000000,  100000000 },
    { "RF32CheckIFToDigitizer_PortModule4",                                                          94000000,  100000000 },


	{ "DIGHBCheckFpgaRev",                                                                          110000000,  120000000 },
	{ "DIGHBCheckTemperature",                                                                      120000000,  130000000 },
	{ "DIGHBCheckPowerMonitors",                                                                    130000000,  140000000 },
	{ "DIGHBCheckRegisters",                                                                        140000000,  150000000 },
    { "DIGHBCheckMemory",                                                                           150000000,  160000000 },
    { "DIGHBCheckAdc",                                                                              160000000,  170000000 },
    { "DIGHBCheckSamples",                                                                          170000000,  180000000 },
    { "DIGHBCheckFilters",                                                                          180000000,  190000000 },
    { "DIGHBCheckSyncBus",                                                                          190000000,  200000000 },
    { "DIGHBCheckRelayCount",                                                                       220000000,  230000000 },

    { "RF32CalModulationAwg",                                                                       200000000,  210000000 },
    { "RF32CheckConnectionsAwg",                                                                    210000000,  220000000 },

    { "RF32CheckRelays",                                                                            220000000,  222000000 },

    { "RF32CheckCleanup",                                                                           230000000,  235000000 },
        
    ///////////////////////////////////////////////////////////////////////////////////////
    { "", 0, 0 } // Array terminator
};


#endif // RF32CHECKTESTIDREGISTRY_H

