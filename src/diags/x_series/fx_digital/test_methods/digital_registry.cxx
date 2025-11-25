//******************************************************************************
//
//  Module : digital_registry.cxx
//  Purpose: Set up the diag registry pointer (aka Dlog pointer) for FX1
//  digital cal, verify, or checker.
//
//  Created:  2008-04-03   B. White
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "digital_registry.hxx"
#include "include/etic/EVe_TestPins.hxx"
#include "include/etic/EVe_VoltagePs.hxx"
#include "include/etic/EVe_WriteFloat.hxx"
#include "include/gpib.hxx"
#include "include/etic/EVe_VXControl.hxx"
#include "include/hp34401a.hxx"
#include "include/etic/EVe_WriteInt.hxx"
#include "include/etic/EVe_VoltageAdc.hxx"
#include "include/etic/EVe_VoltageCalibrator.hxx"
#include "include/etic/EVe_VoltagePmu.hxx"
#include "include/hp3458a.hxx"
#include "include/etic/BaseEtic.hxx"
#include "include/etic/EVe_TestPinType.hxx"
#include "digital_registry.mid"

#include "SetDcvDlog.h"

DiagRegistry localRegistry[]
= {
//////////////////////////////////////////////////////////////////////////
// Description                                         First  Last+1
// ------------------------------------------          -----  ------

// Digital_ck
   // Tmbdfx has 4 chans per slot plus chan 0 (= no channel) = 640 spacing
   { "digital_ck:TmbdFx IdTest",                                                   1000000000, 1000001000 },
   { "digital_ck:TmbdFx EEPROM Test",                                              1000001000, 1000002000 },
   { "digital_ck:TmbdFx Temperature Test",                                         1000002000, 1000003000 },
   { "digital_ck:TmbdFx DataBus Test",                                             1000003000, 1000004000 },
   { "digital_ck:TmbdFx Register Test",                                            1000004000, 1000008000 },
   // These tests use one chan per slot = 128 spacing
   { "digital_ck:Pec ID Test",                                                     1000008000, 1000009000 },
   { "digital_ck:Pec EEPPROM Test",                                                1000009000, 1000010000 },
   { "digital_ck:Pec PEIC Temp Test",                                              1000010000, 1000011000 },
   { "digital_ck:Pec DataBus Test",                                                1000011000, 1000012000 },
   { "digital_ck:Pec PATGEN PLL Test",                                             1000012000, 1000013000 },
   // 4 chans per slot, plus chan 0 (= no channel) = 640 spacing
   { "digital_ck:TMBDFX_Registers",                                                1000013000, 1000014000 },
   { "digital_ck:FACFX_Registers",                                                 1000014000, 1000024000 },
   { "digital_ck:PECFX_Registers",                                                 1000024000, 1000034000 },
   { "digital_ck:PECHS_Registers",                                                 1000034000, 1000044000 },
   { "digital_ck:PECFXHV_Registers",                                               1000044000, 1000054000 },
   { "digital_ck:PECHD_Registers",                                                 1000054000, 1000064000 },
   { "digital_ck:Cpm_Data_Memory_Diag",                                            1000064000, 1000074000 },
   { "digital_ck:Cpm_APGX_Rec_Memory_Diag",                                        1000074000, 1000084000 },
   { "digital_ck:APG_Instr_Memory_Diag",                                           1000084000, 1000094000 },
   { "digital_ck:Cpm_Instr_Data_Memory_Diag_4",                                    1000094000, 1000104000 },
   { "digital_ck:Cpm_Instr_Data_Memory_Diag_16",                                   1000104000, 1000114000 },
   { "digital_ck:Cpm_PTSA_Data_Memory_Diag_16",                                    1000114000, 1000124000 },
   { "digital_ck:Cpm_Instr_Memory_Diag_4",                                         1000124000, 1000134000 },
   { "digital_ck:Cpm_Instr_Memory_Diag_16",                                        1000134000, 1000144000 },
   { "digital_ck:Cpm_Instr_Memory_Diag_4_T",                                       1000144000, 1000154000 },
   { "digital_ck:Cpm_Instr_Memory_Diag_16_T",                                      1000154000, 1000164000 },
   { "digital_ck:Cpm_Instr_Memory_Diag_4_V",                                       1000164000, 1000174000 },
   { "digital_ck:Cpm_Instr_Memory_Diag_16_V",                                      1000174000, 1000184000 },
   { "digital_ck:Dpm_Control_Memory_Diag",                                         1000184000, 1000194000 },
   { "digital_ck:Return_Address_Stack_Memory_Diag_4",                              1000194000, 1000204000 },
   { "digital_ck:Return_Address_Stack_Memory_Diag_16",                             1000204000, 1000214000 },
   { "digital_ck:Sync_Clock_Period_Memory_Diag",                                   1000214000, 1000224000 },
   { "digital_ck:Data_Log_Memory_Diag_0",                                          1000224000, 1000234000 },
   { "digital_ck:Data_Log_Memory_Diag_1",                                          1000234000, 1000244000 },
   { "digital_ck:Data_Log_Memory_Diag_2",                                          1000244000, 1000254000 },
   { "digital_ck:Data_Log_Memory_Diag_3",                                          1000254000, 1000264000 },
   { "digital_ck:Timing_Gen_Event_Code_Memory_Diag_12",                            1000264000, 1000274000 },
   { "digital_ck:Timing_Gen_Event_Code_Memory_Diag_12_D",                          1000274000, 1000284000 },
   { "digital_ck:Timing_Gen_Event_Code_Memory_Diag_12_DCT_A",                      1000284000, 1000294000 },
   { "digital_ck:Timing_Gen_Event_Code_Memory_Diag_12_DCT_B",                      1000294000, 1000304000 },
   { "digital_ck:Timing_Gen_Event_Code_Memory_Diag_12_DCT_C",                      1000304000, 1000314000 },
   { "digital_ck:Timing_Gen_Event_Code_Memory_Diag_12_DCT_D",                      1000314000, 1000324000 },
   { "digital_ck:Timing_Gen_Event_Code_Memory_Diag_12_R",                          1000324000, 1000334000 },
   { "digital_ck:Timing_Gen_Event_Code_Memory_Diag_12_RCT_A",                      1000334000, 1000344000 },
   { "digital_ck:Timing_Gen_Event_Code_Memory_Diag_12_RCT_B",                      1000344000, 1000354000 },
   { "digital_ck:Timing_Gen_Event_Code_Memory_Diag_12_RCT_C",                      1000354000, 1000364000 },
   { "digital_ck:Timing_Gen_Event_Code_Memory_Diag_12_RCT_D",                      1000364000, 1000374000 },
   { "digital_ck:Timing_Gen_Event_Code_Memory_Diag_34",                            1000374000, 1000384000 },
   { "digital_ck:Timing_Gen_Event_Code_Memory_Diag_34_D",                          1000384000, 1000394000 },
   { "digital_ck:Timing_Gen_Event_Code_Memory_Diag_34_DCT_A",                      1000394000, 1000404000 },
   { "digital_ck:Timing_Gen_Event_Code_Memory_Diag_34_DCT_B",                      1000404000, 1000414000 },
   { "digital_ck:Timing_Gen_Event_Code_Memory_Diag_34_DCT_C",                      1000414000, 1000424000 },
   { "digital_ck:Timing_Gen_Event_Code_Memory_Diag_34_DCT_D",                      1000424000, 1000434000 },
   { "digital_ck:Timing_Gen_Event_Code_Memory_Diag_34_R",                          1000434000, 1000444000 },
   { "digital_ck:Timing_Gen_Event_Code_Memory_Diag_34_RCT_A",                      1000444000, 1000454000 },
   { "digital_ck:Timing_Gen_Event_Code_Memory_Diag_34_RCT_B",                      1000454000, 1000464000 },
   { "digital_ck:Timing_Gen_Event_Code_Memory_Diag_34_RCT_C",                      1000464000, 1000474000 },
   { "digital_ck:Timing_Gen_Event_Code_Memory_Diag_34_RCT_D",                      1000474000, 1000484000 },
   { "digital_ck:Timing_Gen_Period_Memory_Diag_16",                                1000484000, 1000494000 },
   { "digital_ck:Timing_Gen_Period_Memory_Diag_4",                                 1000494000, 1000504000 },
   { "digital_ck:Timing_Generator_Memory_Diag_1_DCT_A",                            1000504000, 1000514000 },
   { "digital_ck:Timing_Generator_Memory_Diag_1_DCT_B",                            1000514000, 1000524000 },
   { "digital_ck:Timing_Generator_Memory_Diag_1_DCT_C",                            1000524000, 1000534000 },
   { "digital_ck:Timing_Generator_Memory_Diag_1_DCT_D",                            1000534000, 1000544000 },
   { "digital_ck:Timing_Generator_Memory_Diag_1_RCT_A",                            1000544000, 1000554000 },
   { "digital_ck:Timing_Generator_Memory_Diag_1_RCT_B",                            1000554000, 1000564000 },
   { "digital_ck:Timing_Generator_Memory_Diag_1_RCT_C",                            1000564000, 1000574000 },
   { "digital_ck:Timing_Generator_Memory_Diag_1_RCT_D",                            1000574000, 1000584000 },
   { "digital_ck:Timing_Generator_Memory_Diag_2_DCT_A",                            1000584000, 1000594000 },
   { "digital_ck:Timing_Generator_Memory_Diag_2_DCT_B",                            1000594000, 1000604000 },
   { "digital_ck:Timing_Generator_Memory_Diag_2_DCT_C",                            1000604000, 1000614000 },
   { "digital_ck:Timing_Generator_Memory_Diag_2_DCT_D",                            1000614000, 1000624000 },
   { "digital_ck:Timing_Generator_Memory_Diag_2_RCT_A",                            1000624000, 1000634000 },
   { "digital_ck:Timing_Generator_Memory_Diag_2_RCT_B",                            1000634000, 1000644000 },
   { "digital_ck:Timing_Generator_Memory_Diag_2_RCT_C",                            1000644000, 1000654000 },
   { "digital_ck:Timing_Generator_Memory_Diag_2_RCT_D",                            1000654000, 1000664000 },
   { "digital_ck:Timing_Generator_Memory_Diag_3_DCT_A",                            1000664000, 1000674000 },
   { "digital_ck:Timing_Generator_Memory_Diag_3_DCT_B",                            1000674000, 1000684000 },
   { "digital_ck:Timing_Generator_Memory_Diag_3_DCT_C",                            1000684000, 1000694000 },
   { "digital_ck:Timing_Generator_Memory_Diag_3_DCT_D",                            1000694000, 1000704000 },
   { "digital_ck:Timing_Generator_Memory_Diag_3_RCT_A",                            1000704000, 1000714000 },
   { "digital_ck:Timing_Generator_Memory_Diag_3_RCT_B",                            1000714000, 1000724000 },
   { "digital_ck:Timing_Generator_Memory_Diag_3_RCT_C",                            1000724000, 1000734000 },
   { "digital_ck:Timing_Generator_Memory_Diag_3_RCT_D",                            1000734000, 1000744000 },
   { "digital_ck:Timing_Generator_Memory_Diag_4_DCT_A",                            1000744000, 1000754000 },
   { "digital_ck:Timing_Generator_Memory_Diag_4_DCT_B",                            1000754000, 1000764000 },
   { "digital_ck:Timing_Generator_Memory_Diag_4_DCT_C",                            1000764000, 1000774000 },
   { "digital_ck:Timing_Generator_Memory_Diag_4_DCT_D",                            1000774000, 1000784000 },
   { "digital_ck:Timing_Generator_Memory_Diag_4_RCT_A",                            1000784000, 1000794000 },
   { "digital_ck:Timing_Generator_Memory_Diag_4_RCT_B",                            1000794000, 1000804000 },
   { "digital_ck:Timing_Generator_Memory_Diag_4_RCT_C",                            1000804000, 1000814000 },
   { "digital_ck:Timing_Generator_Memory_Diag_4_RCT_D",                            1000814000, 1000824000 },
   { "digital_ck:Timing_Generator_Memory_Diag_1",                                  1000824000, 1000834000 },
   { "digital_ck:Timing_Generator_Memory_Diag_1_D",                                1000834000, 1000844000 },
   { "digital_ck:Timing_Generator_Memory_Diag_1_R",                                1000844000, 1000854000 },
   { "digital_ck:Timing_Generator_Memory_Diag_2",                                  1000854000, 1000864000 },
   { "digital_ck:Timing_Generator_Memory_Diag_2_D",                                1000864000, 1000874000 },
   { "digital_ck:Timing_Generator_Memory_Diag_2_R",                                1000874000, 1000884000 },
   { "digital_ck:Timing_Generator_Memory_Diag_3",                                  1000884000, 1000894000 },
   { "digital_ck:Timing_Generator_Memory_Diag_3_D",                                1000894000, 1000904000 },
   { "digital_ck:Timing_Generator_Memory_Diag_3_R",                                1000904000, 1000914000 },
   { "digital_ck:Timing_Generator_Memory_Diag_4",                                  1000914000, 1000924000 },
   { "digital_ck:Timing_Generator_Memory_Diag_4_D",                                1000924000, 1000934000 },
   { "digital_ck:Timing_Generator_Memory_Diag_4_R",                                1000934000, 1000944000 },
   { "digital_ck:Dpm_Record_Memory_MC_Diag_1",                                     1000944000, 1000954000 },
   { "digital_ck:Dpm_Vector_Self_Test",                                            1000954000, 1000964000 },
   { "digital_ck:Dpm_Pattern_Memory_MC_Diag_1",                                    1000964000, 1000974000 },
   { "digital_ck:Dpm_Repeat_Count_Memory_MC_Diag_0",                               1000974000, 1000984000 },
   { "digital_ck:Dpm_Repeat_Count_Memory_MC_Diag_1",                               1000984000, 1000994000 },
   { "digital_ck:Dpm_PTSA_Data_Memory_MC_Diag_1",                                  1000994000, 1001004000 },
   { "digital_ck:Dpm_Control_Memory_MC_Diag",                                      1001004000, 1001014000 },
   { "digital_ck:Reg_Capt_Data_Memory_Diag_16",                                    1001014000, 1001024000 },
   { "digital_ck:LS_Functional_Test",                                              1001024000, 1001034000 },
   { "digital_ck:CpmDrive",                                                        1001034000, 1001044000 },
   { "digital_ck:DpmDrive",                                                        1001044000, 1001054000 },
   { "digital_ck:CheckC0",                                                         1001054000, 1001064000 },
   { "digital_ck:CheckFormats",                                                    1001064000, 1001074000 },
   { "digital_ck:CheckMatch",                                                      1001074000, 1001084000 },
   { "digital_ck:CheckTSets",                                                      1001084000, 1001094000 },
   { "digital_ck:CheckRegCaptMem",                                                 1001094000, 1001104000 },
   { "digital_ck:CheckRegCapt",                                                    1001104000, 1001114000 },
   { "digital_ck:CheckRegSend",                                                    1001114000, 1001124000 },
   { "digital_ck:CheckRegSendTrig",                                                1001124000, 1001134000 },
   { "digital_ck:CheckSyncBus",                                                    1001134000, 1001144000 },
   { "digital_ck:CheckSlaveSyncBus",                                               1001144000, 1001154000 },
   { "digital_ck:Cpm200nsSVMPatternLog_Test",                                      1001154000, 1001164000 },
   { "digital_ck:Cpm200nsDVMPatternLog_Test",                                      1001164000, 1001174000 },
   { "digital_ck:Dpm200nsSVMPatternLog_Test",                                      1001174000, 1001184000 },
   { "digital_ck:Dpm200nsDVMPatternLog_Test",                                      1001184000, 1001194000 },
   { "digital_ck:CpmES200nsSVMResponseLog_Test",                                   1001194000, 1001204000 },
   { "digital_ck:CpmWS200nsSVMResponseLog_Test",                                   1001204000, 1001214000 },
   { "digital_ck:CpmES200nsDVMResponseLog_Test",                                   1001214000, 1001224000 },
   { "digital_ck:CpmWS200nsDVMResponseLog_Test",                                   1001224000, 1001234000 },
   { "digital_ck:DpmSVMBistLog_200nS_Test",                                        1001234000, 1001244000 },
   { "digital_ck:DpmDVMBistLog_200nS_Test",                                        1001244000, 1001254000 },
   { "digital_ck:CPM_SVM_FailOnAddr_200nS_Tests",                                  1001254000, 1001264000 },
   { "digital_ck:CPM_SVM_FailOnCount_200nS_Tests",                                 1001264000, 1001274000 },
   { "digital_ck:CPM_SVM_FailOnAddrPlusCount_200nS_Tests",                         1001274000, 1001284000 },
   { "digital_ck:CPM_DVM_FailOnAddr_200nS_Tests",                                  1001284000, 1001294000 },
   { "digital_ck:CPM_DVM_FailOnCount_200nS_Tests",                                 1001294000, 1001304000 },
   { "digital_ck:CPM_DVM_FailOnAddrPlusCount_200nS_Tests",                         1001304000, 1001314000 },
   { "digital_ck:DPM_SVM_Serial_Scan_200nS_Tests",                                 1001314000, 1001324000 },
   { "digital_ck:DPMOS_SVM_Serial_Scan_200nS_Tests",                               1001324000, 1001334000 },
   { "digital_ck:DPMOS_SVM_NA_Serial_Scan_200nS_Tests",                            1001334000, 1001344000 },
   { "digital_ck:SVMWaveformCaptureTriggerOnCount_200nS_Test",                     1001344000, 1001354000 },
   { "digital_ck:SVMWaveformCaptureTriggerOnAddress_200nS_Test",                   1001354000, 1001364000 },
   { "digital_ck:CpmOverLay_200ns_Tests",                                          1001364000, 1001374000 },
   { "digital_ck:HwStoredState_200ns_Tests",                                       1001374000, 1001384000 },
   { "digital_ck:SeqMatch_200nS_Tests",                                            1001384000, 1001394000 },
   { "digital_ck:SeqMatch_Mask_200nS_Test",                                        1001394000, 1001404000 },
   { "digital_ck:SeqMatch_WalkOneLower_200nS_Test",                                1001404000, 1001414000 },
   { "digital_ck:SeqMatch_WalkOneUpper_200nS_Test",                                1001414000, 1001424000 },
   { "digital_ck:SeqMatch_DVM_200nS_Tests",                                        1001424000, 1001434000 },
   { "digital_ck:SeqMatch_DVM_Mask_200nS_Test",                                    1001434000, 1001444000 },
   { "digital_ck:SeqMatch_WalkOneLower_DVM_200nS_Test",                            1001444000, 1001454000 },
   { "digital_ck:SeqMatch_WalkOneUpper_DVM_200nS_Test",                            1001454000, 1001464000 },
   { "digital_ck:DpmLoop_DigSend_200ns",                                           1001464000, 1001474000 },
   { "digital_ck:DpmLoop_LLA_200ns",                                               1001474000, 1001484000 },
   { "digital_ck:DpmLoop_FX2_DigSend_200ns",                                       1001484000, 1001494000 },
   { "digital_ck:DpmLoop_FX2_LLA_200ns",                                           1001494000, 1001504000 },
   { "digital_ck:ScopeTrigger_Test",                                               1001504000, 1001514000 },
   { "digital_ck:LDA_Test",                                                        1001514000, 1001524000 },
   { "digital_ck:LDA_Pat_Test",                                                    1001524000, 1001534000 },
   { "digital_ck:DPMO_SVM_Test",                                                   1001534000, 1001544000 },
   { "digital_ck:DPMO_DVM_Test",                                                   1001544000, 1001554000 },
   { "digital_ck:APG_SVM_ModeIndXYZ_40ns_Tests",                                   1001554000, 1001564000 },
   { "digital_ck:APG_SVM_ModeDep_AddressX_ADV_40ns_Tests",                         1001564000, 1001574000 },
   { "digital_ck:APG_SVM_ModeDep_AddressY_ADV_40ns_Tests",                         1001574000, 1001584000 },
   { "digital_ck:APG_SVM_ModeDep_AddressZ_ADV_40ns_Tests",                         1001584000, 1001594000 },
   { "digital_ck:APG_SVM_ModeDep_AddressX_INC_DEC_40ns_Tests",                     1001604000, 1001614000 },
   { "digital_ck:APG_SVM_ModeDep_AddressY_INC_DEC_40ns_Tests",                     1001614000, 1001624000 },
   { "digital_ck:APG_SVM_ModeDep_AddressZ_INC_DEC_40ns_Tests",                     1001624000, 1001634000 },
   { "digital_ck:APG_DVM_ModeIndXYZ_40ns_Tests",                                   1001634000, 1001644000 },
   { "digital_ck:APG_DVM_ModeDep_AddressX_ADV_40ns_Tests",                         1001644000, 1001654000 },
   { "digital_ck:APG_DVM_ModeDep_AddressY_ADV_40ns_Tests",                         1001654000, 1001664000 },
   { "digital_ck:APG_DVM_ModeDep_AddressZ_ADV_40ns_Tests",                         1001664000, 1001674000 },
   { "digital_ck:APG_DVM_ModeDep_AddressX_INC_DEC_40ns_Tests",                     1001674000, 1001684000 },
   { "digital_ck:APG_DVM_ModeDep_AddressY_INC_DEC_40ns_Tests",                     1001684000, 1001694000 },
   { "digital_ck:APG_DVM_ModeDep_AddressZ_INC_DEC_40ns_Tests",                     1001694000, 1001704000 },
   { "digital_ck:APG_SVM_ModeDep_Data_40ns_Tests",                                 1001704000, 1001714000 },
   { "digital_ck:APG_DVM_ModeDep_Data_40ns_Tests",                                 1001714000, 1001724000 },
   { "digital_ck:DualVectorMode",                                                  1001724000, 1001734000 },
   { "digital_ck:MuxMode",                                                         1001734000, 1001744000 },
   { "digital_ck:VariableBase",                                                    1001744000, 1001754000 },
   { "digital_ck:PatSeq_SVM_CPMOnly_Tests",                                        1001754000, 1001764000 },
   { "digital_ck:PatSeq_SVM_DPMOnly_Tests",                                        1001764000, 1001774000 },
   { "digital_ck:PatSeq_SVM_CPM_DPM_KAL_Tests",                                    1001774000, 1001784000 },
   { "digital_ck:PatSeq_SVM_PatLabel_Tests",                                       1001784000, 1001794000 },
   { "digital_ck:PatSeq_DVM_CPMOnly_Tests",                                        1001794000, 1001804000 },
   { "digital_ck:PatSeq_DVM_DPMOnly_Tests",                                        1001804000, 1001814000 },
   { "digital_ck:PatSeq_DVM_PatLabel_Tests",                                       1001814000, 1001824000 },
   { "digital_ck:EMR_Even_TG3_Tests",                                              1001824000, 1001834000 },
   { "digital_ck:EMR_Odd_TG3_Tests",                                               1001834000, 1001844000 },
   { "digital_ck:EMR_Even_TG4_Tests",                                              1001844000, 1001854000 },
   { "digital_ck:EMR_Odd_TG4_Tests",                                               1001854000, 1001864000 },
   { "digital_ck:Cpm_DCn_Tests",                                                   1001864000, 1001874000 },
   { "digital_ck:CPM_CJMP_Tests",                                                  1001874000, 1001884000 },
   { "digital_ck:CPM_RPT_Tests",                                                   1001884000, 1001894000 },
   { "digital_ck:Reload_Counter_Tests",                                            1001904000, 1001914000 },
   { "digital_ck:JSR_Test",                                                        1001914000, 1001924000 },
   { "digital_ck:JSRStack_Test",                                                   1001924000, 1001934000 },
   { "digital_ck:Stop_On_Fail_Test",                                               1001934000, 1001944000 },
   { "digital_ck:Load_LoopCounter1_Test",                                          1001944000, 1001954000 },
   { "digital_ck:Load_LoopCounter2_Test",                                          1001954000, 1001964000 },
   { "digital_ck:Load_LoopCounter3_Test",                                          1001964000, 1001974000 },
   { "digital_ck:Load_LoopCounter4_Test",                                          1001974000, 1001984000 },
   { "digital_ck:Basic_LC_Test",                                                   1001984000, 1001994000 },
   { "digital_ck:CPM_JMP_Tests",                                                   1001994000, 1002004000 },
   { "digital_ck:TCITests",                                                        1002004000, 1002014000 },
   { "digital_ck:Cpm_JSRI_Tests",                                                  1002014000, 1002024000 },
   { "digital_ck:CONT_Mode_Test",                                                  1002024000, 1002034000 },
   { "digital_ck:Dpm_Repeat_10ns_Tests",                                           1002034000, 1002044000 },
   { "digital_ck:Dpm_Repeat_11ns_Tests",                                           1002044000, 1002054000 },
   { "digital_ck:Dpm_Repeat_20ns_Tests",                                           1002054000, 1002064000 },
   { "digital_ck:Dpm_Repeat_40ns_Tests",                                           1002064000, 1002071400 },
   { "digital_ck:Dpm_Repeat_200ns_Tests",                                          1002071400, 1002081400 },
   { "digital_ck:Dpm_Repeat_400ns_Tests",                                          1002081400, 1002094000 },
   { "digital_ck:Cpm_Calling_Dpm_40ns_Tests",                                      1002094000, 1002104000 },
   { "digital_ck:Cpm_Calling_Dpm_16ns_Tests",                                      1002104000, 1002114000 },
   { "digital_ck:Cpm_Calling_Dpm_11ns_Tests",                                      1002114000, 1002124000 },
   { "digital_ck:Cpm_Calling_Dpm_10ns_Tests",                                      1002124000, 1002134000 },
   { "digital_ck:PeriodSwitching_Tests",                                           1002134000, 1002144000 },
   { "digital_ck:Tmp_LsSyncbus_Test",                                              1002144000, 1002154000 },
   { "digital_ck:TmuPath_Test",                                                    1002154000, 1002164000 },
   { "digital_ck:FreqCounter_Channel_A_Tests",                                     1002164000, 1002174000 },
   { "digital_ck:FreqCounter_Channel_B_Tests",                                     1002174000, 1002184000 },
   { "digital_ck:FreqCounter_Channel_C_Tests",                                     1002184000, 1002194000 },
   { "digital_ck:FreqCounter_Channel_D_Tests",                                     1002194000, 1002204000 },
   { "digital_ck:FreqCounter_MemClk_Tests",                                        1002204000, 1002214000 },
   { "digital_ck:FreqCounter_RefClk_Tests",                                        1002214000, 1002224000 },
   { "digital_ck:FreqCounter_Gatetime_Tests",                                      1002224000, 1002234000 },
   { "digital_ck:FreqCounter_Gatetime_TSFREQG_Tests",                              1002234000, 1002244000 },
   { "digital_ck:FreqCounter_Gatetime_DUTGate_Tests",                              1002244000, 1002254000 },
   { "digital_ck:HS_FreqCounter_Gatetime_TSFREQG_Tests",                           1002254000, 1002264000 },
   { "digital_ck:HS_FreqCounter_Gatetime_DUTGate_Tests",                           1002264000, 1002274000 },
   { "digital_ck:HD_FreqCounter_Gatetime_TSFREQG_Tests",                           1002274000, 1002284000 },
   { "digital_ck:HD_FreqCounter_Gatetime_DUTGate_Tests",                           1002284000, 1002294000 },
   { "digital_ck:DiffDriveCompare_HS_Tests",                                       1002294000, 1002304000 },
   { "digital_ck:DiffDriveCompare_HD_Tests",                                       1002304000, 1002314000 },
   { "digital_ck:DiffCompare_HV_Tests",                                            1002314000, 1002324000 },
   { "digital_ck:DPM_SVM_SeaOfScan_Dual_Tests",                                    1002324000, 1002334000 },
   { "digital_ck:DPMOS_SVM_SeaOfScan_Dual_Tests",                                  1002334000, 1002344000 },
   { "digital_ck:DPM_SVM_SeaOfScan_Single_Tests",                                  1002344000, 1002354000 },
   { "digital_ck:RegCapSend_Test",                                                 1002354000, 1002364000 },
   { "digital_ck:QuadMuxMode",                                                     1002364000, 1002374000 },
   { "digital_ck:SeqMatch_DVM_200nS_Test",                                         1002374000, 1002384000 },
   { "digital_ck:Pec PATGEN Temp Test",                                            1002384000, 1002394000 },
   { "digital_ck:Dpm_Pattern_Memory_MC_Diag_1_HD",                           	     1002394000, 1002404000 },
   { "digital_ck:Tmp_SyncbusSlave_Test",                                           1002404000, 1002414000 },
   { "digital_ck:GlobalFlag_ck",                                                   1002414000, 1002424000 },
   { "digital_ck:Cpm_Data_Memory_Diag_HD",                                         1002424000, 1002437000 },
   { "digital_ck:Dpm_Vector_Self_Test_HD",                                         1002437000, 1002447000 },
   { "digital_ck:Timing_Gen_Event_Code_Memory_Diag_12_D_HD",                       1002447000, 1002459300 },
   { "digital_ck:Timing_Gen_Event_Code_Memory_Diag_12_R_HD",                       1002459300, 1002471600 },
   { "digital_ck:Timing_Gen_Event_Code_Memory_Diag_34_D_HD",                       1002471600, 1002483900 },
   { "digital_ck:Timing_Gen_Event_Code_Memory_Diag_34_HD",                         1002483900, 1002496200 },
   { "digital_ck:Timing_Generator_Memory_Diag_1_D_HD",                             1002496200, 1002508500 },
   { "digital_ck:Timing_Generator_Memory_Diag_1_R_HD",                             1002508500, 1002520800 },
   { "digital_ck:Timing_Generator_Memory_Diag_2_D_HD",                             1002520800, 1002533100 },
   { "digital_ck:Timing_Generator_Memory_Diag_3_HD",                               1002533100, 1002545400 },
   { "digital_ck:Timing_Generator_Memory_Diag_2_R_HD",                             1002545400, 1002557700 },
   { "digital_ck:Timing_Generator_Memory_Diag_4_D_HD",                             1002557700, 1002570000 },


   // digital_ck
   { "APG_Instr_Memory_Diag", 10000, 11000 },
   { "CheckMatch", 11000, 13000 },
   { "CheckTSets", 13000, 15000 },
   { "CpmDrive", 20000, 28000 },
   { "Cpm_APGX_Rec_Memory_Diag", 32000, 33000 },
   { "Cpm_Data_Memory_Diag", 33000, 37000 },
   { "Cpm_Instr_Data_Memory_Diag_16", 37000, 38000 },
   { "Cpm_Instr_Data_Memory_Diag_4", 38000, 39000 },
   { "Cpm_Instr_Memory_Diag_16", 39000, 40000 },
   { "Cpm_Instr_Memory_Diag_4", 40000, 41000 },
   { "Cpm_PTSA_Data_Memory_Diag_16", 45000, 46000 },
   { "Data_Log_Memory_Diag_0", 46000, 48000 },
   { "Data_Log_Memory_Diag_1", 48000, 50000 },
   { "Data_Log_Memory_Diag_2", 50000, 52000 },
   { "Data_Log_Memory_Diag_3", 52000, 54000 },
   { "DpmDrive", 60000, 63000 },
   { "Dpm_Control_Memory_Diag", 63000, 64000 },
   { "Dpm_Control_Memory_MC_Diag", 64000, 65000 },
   { "Dpm_PTSA_Data_Memory_MC_Diag_1", 65000, 66000 },
   { "Dpm_Record_Memory_MC_Diag_1", 66000, 67000 },
   { "Dpm_Repeat_Count_Memory_MC_Diag_0", 67000, 68000 },
   { "Dpm_Repeat_Count_Memory_MC_Diag_1", 68000, 69000 },
   { "Dpm_Vector_Self_Test", 70000, 72000 },
   { "FormatTest", 80000, 130000 },
   { "LS_Functional_Test", 130000, 146000 },
   { "PecFx DataBus Test", 180000, 195000 },
   { "PecFx EEPPROM Test", 200000, 202000 },
   { "PecFx ID Test", 202000, 204000 },
   { "PecFx PATGEN PLL Test", 204000, 205000 },
   { "PecFx Temp Test", 205000, 208000 },
   { "PecFx_SyncClockC0Test", 208000, 210000 },
   { "Return_Address_Stack_Memory_Diag_16", 218000, 219000 },
   { "Return_Address_Stack_Memory_Diag_4", 219000, 220000 },
   { "Sync_Clock_Period_Memory_Diag", 235000, 236000 },
   { "Timing_Gen_Event_Code_Memory_Diag_12", 236000, 240000 },
   { "Timing_Gen_Event_Code_Memory_Diag_12_D", 240000, 244000 },
   { "Timing_Gen_Event_Code_Memory_Diag_12_DCT_A", 244000, 248000 },
   { "Timing_Gen_Event_Code_Memory_Diag_12_DCT_B", 250000, 254000 },
   { "Timing_Gen_Event_Code_Memory_Diag_12_DCT_C", 254000, 258000 },
   { "Timing_Gen_Event_Code_Memory_Diag_12_DCT_D", 260000, 264000 },
   { "Timing_Gen_Event_Code_Memory_Diag_12_R", 264000, 268000 },
   { "Timing_Gen_Event_Code_Memory_Diag_12_RCT_A", 270000, 274000 },
   { "Timing_Gen_Event_Code_Memory_Diag_12_RCT_B", 274000, 278000 },
   { "Timing_Gen_Event_Code_Memory_Diag_12_RCT_C", 280000, 284000 },
   { "Timing_Gen_Event_Code_Memory_Diag_12_RCT_D", 284000, 288000 },
   { "Timing_Gen_Event_Code_Memory_Diag_34", 290000, 294000 },
   { "Timing_Gen_Event_Code_Memory_Diag_34_D", 294000, 298000 },
   { "Timing_Gen_Event_Code_Memory_Diag_34_DCT_A", 300000, 304000 },
   { "Timing_Gen_Event_Code_Memory_Diag_34_DCT_B", 304000, 308000 },
   { "Timing_Gen_Event_Code_Memory_Diag_34_DCT_C", 310000, 314000 },
   { "Timing_Gen_Event_Code_Memory_Diag_34_DCT_D", 314000, 318000 },
   { "Timing_Gen_Event_Code_Memory_Diag_34_R", 320000, 324000 },
   { "Timing_Gen_Event_Code_Memory_Diag_34_RCT_A", 324000, 328000 },
   { "Timing_Gen_Event_Code_Memory_Diag_34_RCT_B", 330000, 334000 },
   { "Timing_Gen_Event_Code_Memory_Diag_34_RCT_C", 334000, 338000 },
   { "Timing_Gen_Event_Code_Memory_Diag_34_RCT_D", 340000, 344000 },
   { "Timing_Gen_Period_Memory_Diag_16", 344000, 345000 },
   { "Timing_Gen_Period_Memory_Diag_4", 345000, 346000 },
   { "Timing_Generator_Memory_Diag_1", 346000, 350000 },
   { "Timing_Generator_Memory_Diag_1_D", 350000, 354000 },
   { "Timing_Generator_Memory_Diag_1_DCT_A", 354000, 358000 },
   { "Timing_Generator_Memory_Diag_1_DCT_B", 360000, 364000 },
   { "Timing_Generator_Memory_Diag_1_DCT_C", 364000, 368000 },
   { "Timing_Generator_Memory_Diag_1_DCT_D", 370000, 374000 },
   { "Timing_Generator_Memory_Diag_1_R", 374000, 378000 },
   { "Timing_Generator_Memory_Diag_1_RCT_A", 380000, 384000 },
   { "Timing_Generator_Memory_Diag_1_RCT_B", 384000, 388000 },
   { "Timing_Generator_Memory_Diag_1_RCT_C", 390000, 394000 },
   { "Timing_Generator_Memory_Diag_1_RCT_D", 394000, 398000 },
   { "Timing_Generator_Memory_Diag_2", 400000, 404000 },
   { "Timing_Generator_Memory_Diag_2_D", 404000, 408000 },
   { "Timing_Generator_Memory_Diag_2_DCT_A", 410000, 414000 },
   { "Timing_Generator_Memory_Diag_2_DCT_B", 414000, 418000 },
   { "Timing_Generator_Memory_Diag_2_DCT_C", 420000, 424000 },
   { "Timing_Generator_Memory_Diag_2_DCT_D", 424000, 428000 },
   { "Timing_Generator_Memory_Diag_2_R", 430000, 434000 },
   { "Timing_Generator_Memory_Diag_2_RCT_A", 434000, 438000 },
   { "Timing_Generator_Memory_Diag_2_RCT_B", 440000, 444000 },
   { "Timing_Generator_Memory_Diag_2_RCT_C", 444000, 448000 },
   { "Timing_Generator_Memory_Diag_2_RCT_D", 450000, 454000 },
   { "Timing_Generator_Memory_Diag_3", 454000, 458000 },
   { "Timing_Generator_Memory_Diag_3_D", 460000, 464000 },
   { "Timing_Generator_Memory_Diag_3_DCT_A", 464000, 468000 },
   { "Timing_Generator_Memory_Diag_3_DCT_B", 470000, 474000 },
   { "Timing_Generator_Memory_Diag_3_DCT_C", 474000, 478000 },
   { "Timing_Generator_Memory_Diag_3_DCT_D", 480000, 484000 },
   { "Timing_Generator_Memory_Diag_3_R", 484000, 488000 },
   { "Timing_Generator_Memory_Diag_3_RCT_A", 490000, 494000 },
   { "Timing_Generator_Memory_Diag_3_RCT_B", 494000, 498000 },
   { "Timing_Generator_Memory_Diag_3_RCT_C", 500000, 504000 },
   { "Timing_Generator_Memory_Diag_3_RCT_D", 504000, 508000 },
   { "Timing_Generator_Memory_Diag_4", 510000, 514000 },
   { "Timing_Generator_Memory_Diag_4_D", 514000, 518000 },
   { "Timing_Generator_Memory_Diag_4_DCT_A", 520000, 524000 },
   { "Timing_Generator_Memory_Diag_4_DCT_B", 524000, 528000 },
   { "Timing_Generator_Memory_Diag_4_DCT_C", 530000, 534000 },
   { "Timing_Generator_Memory_Diag_4_DCT_D", 534000, 538000 },
   { "Timing_Generator_Memory_Diag_4_R", 540000, 544000 },
   { "Timing_Generator_Memory_Diag_4_RCT_A", 544000, 548000 },
   { "Timing_Generator_Memory_Diag_4_RCT_B", 550000, 554000 },
   { "Timing_Generator_Memory_Diag_4_RCT_C", 554000, 558000 },
   { "Timing_Generator_Memory_Diag_4_RCT_D", 560000, 564000 },
   { "TmbdFx DataBus Test", 564000, 565000 },
   { "TmbdFx EEPROM Test", 565000, 566000 },
   { "TmbdFx IdTest", 566000, 567000 },
   { "TmbdFx Register Test", 567000, 568000 },
   { "TmbdFx Temperature Test", 568000, 569000 },
   { "DCL Checker", 600000, 610000 },
   { "PECHS Cable Check", 610000, 620000 },

//////////////////////////////////////////////////////////////////////////
// PogoVerify

  "Pogo_Verify_Test",                                0,     10000,
  "All_Pins_Open_Test: Iteration 1 of 4",     10000000,  20000000,
  "All_Pins_Shorted_Test: Iteration 1 of 4",  50000000,  60000000,

// End PogoVerify
//////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////
// PEIC Checker

  "Check_Path_Resistance_PECFX",                       0,     10000,
  "Check_Path_Resistance_PECHV",                   10000,     20000,
  "Check_Path_Resistance_PECHS",                   20000,     30000,
  "Check_Path_Resistance_PECHD",                   30000,  10000000,
  "Check DCL to PPMU Path - Driver Impedance", 400000000, 410000000,
  "Check Analog1 to Analog3 Impedance",        420000000, 430000000,
  "Check Analog2 to Analog4 Impedance",        480000000, 490000000,
  "Check Analog1 to CalForceHi Impedance",     440000000, 450000000,
  "Check Bus Connect Impedance",               460000000, 470000000,
// End PEIC Checker
//////////////////////////////////////////////////////////////////////////

   { "PecFx DUT IO Test",                       500000000, 510000000 },
   { "PecHv DUT IO Test",                       510000000, 520000000 },
   { "PecHs DUT IO Test",                       520000000, 530000000 },
   { "PecHd DUT IO Test",                       530000000, 540000000 },

//////////////////////////////////////////////////////////////////////////
// Levels/PPMU Check
   { "Check_Levels_PECFX",                              0,     10000 },
   { "Check_Levels_PECHV",                          10000,     20000 },
   { "Check_Levels_PECHS",                          20000,     30000 },
   { "Check_Levels_PECHD",                          30000,  10000000 },
   { "Check PEC DVH",                            10000000,  20000000 },
   { "Check PEC DVL",                            20000000,  30000000 },
   { "Check PEC CVH",                            30000000,  40000000 },
   { "Check PEC CVL",                            40000000,  50000000 },
   { "Check PEC VTRM",                           50000000,  60000000 },
   { "Check PEC HVTRM",                          60000000,  70000000 },
   { "Check PEC ISRC",                           70000000,  80000000 },
   { "Check PEC ISNK",                           80000000,  90000000 },
   { "Check PEC VREF",                           90000000, 100000000 },
   { "Check PEC VREF_H",                        100000000, 110000000 },
   { "Check PEC VREF_L",                        110000000, 120000000 },
   { "Check PEC TCH",                           120000000, 130000000 },
   { "Check PEC TCL",                           130000000, 140000000 },

   { "Check_PPMU_PECFX",                                0,     10000 },
   { "Check_PPMU_PECHV",                            10000,     20000 },
   { "Check_PPMU_PECHS",                            20000,     30000 },
   { "Check_PPMU_PECHD",                            30000, 200000000 },
   { "Check PEC PPMU Voltage Measure",          200000000, 210000000 },
   { "Check PEC PPMU Voltage Force",            210000000, 220000000 },
   { "Check PEC PPMU Current Measure Range A",  220000000, 221000000 },
   { "Check PEC PPMU Current Measure Range B",  221000000, 222000000 },
   { "Check PEC PPMU Current Measure Range C",  222000000, 223000000 },
   { "Check PEC PPMU Current Measure Range D",  223000000, 224000000 },
   { "Check PEC PPMU Current Measure Range E",  224000000, 230000000 },
   { "Check PEC PPMU Current Force Range A",    230000000, 231000000 },
   { "Check PEC PPMU Current Force Range B",    231000000, 232000000 },
   { "Check PEC PPMU Current Force Range C",    232000000, 233000000 },
   { "Check PEC PPMU Current Force Range D",    233000000, 234000000 },
   { "Check PEC PPMU Current Force Range E",    234000000, 240000000 },
   { "Check PEC PPMU Clamp High",               240000000, 250000000 },
   { "Check PEC PPMU Clamp Low",                250000000, 260000000 },
// End Levels/PPMU Check
//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
// Levels/PPMU Calibration
   { "Calibrate_Levels_PECFX",            0,     10000 },
   { "Calibrate_Levels_PECHV",        10000,     20000 },
   { "Calibrate_Levels_PECHS",        20000,     30000 },
   { "Calibrate_Levels_PECHD",        30000,     40000 },
   { "Calibrate PEC DVH",          10000000,  20000000 },
   { "Calibrate PEC DVL",          20000000,  30000000 },
   { "Calibrate PEC CVH",          30000000,  40000000 },
   { "Calibrate PEC CVL",          40000000,  50000000 },
   { "Calibrate PEC VTRM",         50000000,  60000000 },
   { "Calibrate PEC HVTRM",        60000000,  70000000 },
   { "Calibrate PEC ISRC",         70000000,  80000000 },
   { "Calibrate PEC ISNK",         80000000,  90000000 },
   { "Calibrate PEC VREF",         90000000, 100000000 },
   { "Calibrate PEC VREF_H",      100000000, 110000000 },
   { "Calibrate PEC VREF_L",      110000000, 120000000 },
   { "Calibrate PEC TCH",         120000000, 130000000 },
   { "Calibrate PEC TCL",         130000000, 140000000 },

   { "Calibrate_PPMU_PECFX",                                              0,     10000 },
   { "Calibrate_PPMU_Volt_PECHV",                                     10000,     20000 },
   { "Calibrate_PPMU_PECHS",                                          10000,     20000 },
   { "Calibrate_PPMU_PECHD",                                          10000,     20000 },
   { "Calibrate_PPMU_Current_PECHV",                                  20000,     30000 },
   { "Calibrate_PPMU_Current_PECHS",                                  20000,     30000 },
   { "Calibrate_PPMU_Current_PECHD",                                  20000,     30000 },
   { "Calibrate_PPMU_Clamp_PECHV",                                    30000,     40000 },
   { "Calibrate_PPMU_Clamp_PECHS",                                    30000,     40000 },
   { "Calibrate_PPMU_Clamp_PECHD",                                    30000,     40000 },
   { "Calibrate PEC PPMU Voltage Measure" ,                       200000000, 210000000 },
   { "Calibrate PEC PPMU Voltage Force",                          210000000, 220000000 },
   { "Calibrate PEC PPMU CMRR",                                   220000000, 230000000 },
   { "Calibrate PEC PPMU Current Measure Range A",                230000000, 231000000 },
   { "Calibrate PEC PPMU Current Measure Range B",                231000000, 232000000 },
   { "Calibrate PEC PPMU Current Measure Range C",                232000000, 233000000 },
   { "Calibrate PEC PPMU Current Measure Range D",                233000000, 234000000 },
   { "Calibrate PEC PPMU Current Measure Range E",                234000000, 240000000 },
   { "Calibrate PEC PPMU Current Force Range A",                  240000000, 241000000 },
   { "Calibrate PEC PPMU Current Force Range B",                  241000000, 242000000 },
   { "Calibrate PEC PPMU Current Force Range C",                  242000000, 243000000 },
   { "Calibrate PEC PPMU Current Force Range D",                  243000000, 244000000 },
   { "Calibrate PEC PPMU Current Force Range E",                  244000000, 250000000 },
   { "Calibrate PEC PPMU Cal-Resistor via Cal Bus",               250000000, 260000000 },
   { "Calibrate PEC PPMU BUS_CONNECT to ANALOG1 Path Resistance", 260000000, 270000000 },
   { "Calibrate PEC PPMU Clamp High",                             270000000, 280000000 },
   { "Calibrate PEC PPMU Clamp Low",                              280000000, 290000000 },
// End Levels/PPMU Calibration

//////////////////////////////////////////////////////////////////////////
// Timing Cal
   { "TimeCal VCO Calibration",                500000000, 510000000 },
   { "TimeCal DUT Board Length Measurements",  510000000, 520000000 },
   { "TimeCal LBTP Length Measuerments",       520000000, 530000000 },
   { "TimeCal Compare Marker Alignment",       530000000, 540000000 },
   { "TimeCal Drive Marker Alignment",         540000000, 550000000 },
   { "TimeCal Group Offset",                   550000000, 560010000 },
   { "TimeCal PECHV Drive Rise-Fall Deskew",   560010000, 570000000 },
   { "TimeCal Differential Drive Deskew",      570000000, 580000000 },
   { "TimeCal Compare Cal Factor Check",       580000000, 590000000 },
// End Timing Cal
//////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////
// Levels/PPMU Verify
   { "Verify_Levels_PECFX",               0,     10000 },
   { "Verify_Levels_PECHV",           10000,     20000 },
   { "Verify_Levels_PECHS",           20000,     30000 },
   { "Verify_Levels_PECHD",           30000,  10000000 },
   { "Verify PEC DVH",             10000000,  20000000 },
   { "Verify PEC DVL",             20000000,  30000000 },
   { "Verify PEC CVH",             30000000,  40000000 },
   { "Verify PEC CVL",             40000000,  50000000 },
   { "Verify PEC VTRM",            50000000,  60000000 },
   { "Verify PEC HVTRM",           60000000,  70000000 },
   { "Verify PEC ISRC",            70000000,  80000000 },
   { "Verify PEC ISNK",            80000000,  90000000 },
   { "Verify PEC VREF",            90000000, 100000000 },
   { "Verify PEC VREF_H",         100000000, 110000000 },
   { "Verify PEC VREF_L",         110000000, 120000000 },
   { "Verify PEC TCH",            120000000, 130000000 },
   { "Verify PEC TCL",            130000000, 140000000 },

   { "Verify_PPMU_PECFX",                                 0,     10000 },
   { "Verify_PPMU_PECHV",                             10000,     20000 },
   { "Verify_PPMU_PECHS",                             20000,     30000 },
   { "Verify_PPMU_PECHD",                             30000, 200000000 },
   { "Verify PEC PPMU Voltage Measure",           200000000, 210000000 },
   { "Verify PEC PPMU Voltage Force",             210000000, 220000000 },
   { "Verify PEC PPMU Current Measure Range A",   220000000, 221000000 },
   { "Verify PEC PPMU Current Measure Range B",   221000000, 222000000 },
   { "Verify PEC PPMU Current Measure Range C",   222000000, 223000000 },
   { "Verify PEC PPMU Current Measure Range D",   223000000, 224000000 },
   { "Verify PEC PPMU Current Measure Range E",   224000000, 230000000 },
   { "Verify PEC PPMU Current Force Range A",     230000000, 231000000 },
   { "Verify PEC PPMU Current Force Range B",     231000000, 232000000 },
   { "Verify PEC PPMU Current Force Range C",     232000000, 233000000 },
   { "Verify PEC PPMU Current Force Range D",     233000000, 234000000 },
   { "Verify PEC PPMU Current Force Range E",     234000000, 240000000 },
   { "Verify PEC PPMU Clamp High",                240000000, 250000000 },
   { "Verify PEC PPMU Clamp Low",                 250000000, 260000000 },
// End Levels/PPMU Verify
   { "Verify Digital Timing",                     300000000, 490000000 },

   { "FocusCal:",                                    100000,    300000 },
   { "FocusCal: DUT Board Length Measurements",   700000000, 710000000 },
   { "FocusCal: Drive Marker Alignment",          710000000, 720000000 },
   { "FocusCal: Compare Cal Factor Check",        750000000, 760000000 },

   { "Verify_PTSA",                               800000000, 810000000 },
   { "Verify_Interlock",                          820000000, 830000000 },
//////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////
{ "", 0, 0 } // Array terminator
};


//------------------------------------------------------------------------------
tm_rslt digital_registry::Execute( void )
{
   tm_rslt result = PASS;

   setDcvDlogPntrs(localRegistry);

   return result;
} // digital_registry::Execute */

//------------------------------------------------------------------------------
void digital_registry::MakeReady( EVt_MethodStages  )
{
} // digital_registry::MakeReady */

//------------------------------------------------------------------------------
void digital_registry::StartUp( void )
{
} // digital_registry::StartUp */

//------------------------------------------------------------------------------
boolean digital_registry::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // digital_registry::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue digital_registry::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // digital_registry::RTParamCheck */

//------------------------------------------------------------------------------
void digital_registry::Reset( void )
{
} // digital_registry::Reset */

//------------------------------------------------------------------------------
void digital_registry::Release( void )
{
} // digital_registry::Release */

//------------------------------------------------------------------------------
void digital_registry::Help( void )
{
} // digital_registry::Help */

//------------------------------------------------------------------------------
void digital_registry::ProgramLoad( void )
{
} // digital_registry::ProgramLoad */

//------------------------------------------------------------------------------
void digital_registry::ProgramUnLoad( void )
{
} // digital_registry::ProgramUnLoad */

//------------------------------------------------------------------------------
void digital_registry::ProcessStart( void )
{
} // digital_registry::ProcessStart */

//------------------------------------------------------------------------------
void digital_registry::ProcessEnd( void )
{
} // digital_registry::ProcessEnd */

//------------------------------------------------------------------------------
void digital_registry::ResetRecover( void )
{
} // digital_registry::ResetRecover */

//------------------------------------------------------------------------------
const char* digital_registry::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // digital_registry::CompileDate */


