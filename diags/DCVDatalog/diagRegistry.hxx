//
// Copyright (C) Trillium A Division of LTX 2006
//               ALL RIGHTS RESERVED
//
// Author: Peter Reiter
// Module: diagRegistry.hxx
// Created: Aug 08, 2006
// Description:
//
// Notes:
// 20100101 - Lew Mullen - ASLX port
//   Moved to the "reporting" directory,
//   as one more step toward phase-out.
//   This file now contains the remnants of all 3 predecessors:
//     /vobs/src/include/VX4/diagRegistry.hxx
//     /vobs/src/include/VX6/diagRegistry.hxx
//     /vobs/src/include/DNT/diagRegistry.hxx (soft link to the above)
//
//   This file must only be included in one place (diagCriteria.cxx),
//   but is not moved into that file due to its size.
//
// 20080115 - Lew Mullen - SPR118305 
//   The "-1" feature is no longer supported.
//
// 20080110 - Lew Mullen - SPR118305 
//   This file is being phased out.
//   Create a private registry in the diag directory,
//   and pass it to SetDcvDlogPntrs(localRegistry)
//   or call DiagCriteria::setRegistry(localRegistry).
//
// 20071126 - Lew Mullen
//   Slashes / are not allowed in title or subtitle strings.
//   They are used as delimiters internally to the datalogger.
// 20071105 - Lew Mullen
//   The 2nd (start) column is the first ID to be used.
//   The 3rd (end) column is the last legal value + 1,
//   e.g. for IDs 100 to 199, use "100, 200", (not "100, 199")
//   When "end" is the same as the "start" on the next line,
//   it should be rectangularly copied.

#ifndef DIAGREGISTRY_HXX
#define DIAGREGISTRY_HXX


namespace DCV {


DiagRegistry diagRegistry[]
= {
//
// NOTE: These are used by FX1 (=VX6) digital verify so if you are thinking about
//       changing them the test IDs need to work with the test IDs defined
//       in the file
//
//    $ms/diags/x_series/fx_digital/digital_verify/test_methods/DigitalVrf_Registry.cxx
//
//////////////////////////////////////////////////////////////////////////
// Description                                         First  Last+1
// ------------------------------------------          -----  ------
   { "FocusCal:",                                    100000,    300000 },
   { "FocusCal: DUT Board Length Measurements",   700000000, 710000000 },
   { "FocusCal: Drive Marker Alignment",          710000000, 720000000 },
   { "FocusCal: Compare Cal Factor Check",        750000000, 760000000 },
   { "FocusCal: Differential Drive Deskew",       760000000, 770000000 },
   { "FocusCal: Differential Drive Deskew",       760000000, 770000000 },

   //////////////////////////////////////////////////////////////////////////
   // Titles originating somehwere in VX4 checkers.
   // Please excuse the non-columnar formatting here; these test ID's were
   // programatically generated.

  { "Basic_LC_Test", 50000000, 51000000 },
  { "Clamps_test", 51000000, 52000000 },
  { "Comparator_tests", 52000000, 53000000 },
  { "CONT_Mode_Test", 53000000, 54000000 },
  { "Cpm04nsDVMCT1FirstLastPerBoard_Test", 54000000, 55000000 },
  { "Cpm04nsDVMCT2FirstLastPerBoard_Test", 55000000, 56000000 },
  { "Cpm04nsDVMFailPerBoard_Test", 56000000, 57000000 },
  { "Cpm04nsDVMPatternLog_Test", 57000000, 58000000 },
  { "Cpm08nsDVMDrive_Test", 58000000, 59000000 },
  { "Cpm08nsDVMStrobe_Test", 59000000, 60000000 },
  { "Cpm08nsSVMCT1FirstLastPerBoard_Test", 60000000, 61000000 },
  { "Cpm08nsSVMCT2FirstLastPerBoard_Test", 61000000, 62000000 },
  { "Cpm08nsSVMFailPerBoard_Test", 62000000, 63000000 },
  { "Cpm08nsSVMPatternLog_Test", 63000000, 73000000 },
  { "Cpm10nsDVMDrive_Test", 73000000, 74000000 },
  { "Cpm10nsDVMStrobe_Test", 74000000, 75000000 },
  { "Cpm10nsSVMDrive_Test", 75000000, 76000000 },
  { "Cpm10nsSVMStrobe_Test", 76000000, 77000000 },
  { "Cpm200nsDVMDrive_Test", 77000000, 78000000 },
  { "Cpm200nsDVMStrobe_Test", 78000000, 79000000 },
  { "Cpm200nsSVMDrive_Test", 79000000, 80000000 },
  { "Cpm200nsSVMStrobe_Test", 80000000, 81000000 },
  { "Cpm200nsTgMux_InvABPeicDrNormMode_Test", 81000000, 82000000 },
  { "Cpm200nsTgMux_InvAPeicDrNormMode_Test", 82000000, 83000000 },
  { "Cpm200nsTgMux_InvBPeicDrNormMode_Test", 83000000, 84000000 },
  { "Cpm200nsTgMux_PeicDrNormMode_Test", 84000000, 85000000 },
  { "Cpm200nsTGNorm_DrDiffXOMUX_Tests", 85000000, 86000000 },
  { "Cpm200nsTgNorm_InvABPeicDrNormMode_Test", 86000000, 87000000 },
  { "Cpm200nsTgNorm_InvAPeicDrNormMode_Test", 87000000, 88000000 },
  { "Cpm200nsTgNorm_InvBPeicDrNormMode_Test", 88000000, 89000000 },
  { "Cpm200nsTgNorm_PeicDrNormMode_Test", 89000000, 90000000 },
  { "Cpm20nsDVMDrive_Test", 90000000, 91000000 },
  { "Cpm20nsDVMStrobe_Test", 91000000, 92000000 },
  { "Cpm20nsSVMDrive_Test", 92000000, 93000000 },
  { "Cpm20nsSVMStrobe_Test", 93000000, 94000000 },
  { "Cpm6400psDVMDrive_Test", 94000000, 95000000 },
  { "Cpm6400psDVMStrobe_Test", 95000000, 96000000 },
  { "Cpm6400psSVMDrive_Test", 96000000, 97000000 },
  { "Cpm6400psSVMStrobe_Test", 97000000, 98000000 },
  { "Cpm7999psDVMCT1FirstLastPerBoard_Test", 98000000, 99000000 },
  { "Cpm7999psDVMCT2FirstLastPerBoard_Test", 99000000, 100000000 },
  { "Cpm7999psDVMFailPerBoard_Test", 100000000, 101000000 },
  { "Cpm7999psSVMCT1FirstLastPerBoard_Test", 101000000, 102000000 },
  { "Cpm7999psSVMCT2FirstLastPerBoard_Test", 102000000, 103000000 },
  { "Cpm7999psSVMFailPerBoard_Test", 103000000, 104000000 },
  { "Cpm_Calling_Dpm_08ns_Tests", 104000000, 105000000 },
  { "Cpm_Calling_Dpm_09ns_Tests", 105000000, 106000000 },
  { "Cpm_Calling_Dpm_10ns_Tests", 106000000, 107000000 },
  { "Cpm_Calling_Dpm_11ns_Tests", 107000000, 108000000 },
  { "Cpm_Calling_Dpm_16ns_Tests", 108000000, 109000000 },
  { "Cpm_Calling_Dpm_40ns_Tests", 109000000, 110000000 },
  { "Cpm_Calling_Dpm_6_4ns_Tests", 110000000, 111000000 },
  { "CPM_CJMP_Tests", 111000000, 112000000 },
  { "Cpm_DCn_Tests", 112000000, 113000000 },
  { "Cpm_Dpm08nsDVMDrive_Test", 113000000, 114000000 },
  { "Cpm_Dpm10nsDVMDrive_Test", 114000000, 115000000 },
  { "Cpm_Dpm10nsSVMDrive_Test", 115000000, 116000000 },
  { "Cpm_Dpm200nsDVMDrive_Test", 116000000, 117000000 },
  { "Cpm_Dpm200nsSVMDrive_Test", 117000000, 118000000 },
  { "Cpm_Dpm20nsDVMDrive_Test", 118000000, 119000000 },
  { "Cpm_Dpm20nsSVMDrive_Test", 119000000, 120000000 },
  { "Cpm_Dpm6400psDVMDrive_Test", 120000000, 121000000 },
  { "Cpm_Dpm6400psSVMDrive_Test", 121000000, 122000000 },
  { "Cpm_DVM_08nsMultisite_Test", 122000000, 123000000 },
  { "Cpm_DVM_10nsMultisite_Test", 123000000, 124000000 },
  { "Cpm_DVM_20nsMultisite_Test", 124000000, 125000000 },
  { "CPM_DVM_IgnoredFailOnAddressPlusCount_Tests", 125000000, 126000000 },
  { "CPM_DVM_IgnoredFailOnAddress_Tests", 126000000, 127000000 },
  { "CPM_DVM_IgnoredFailOnCount_Tests", 127000000, 128000000 },
  { "CPM_JMP_Tests", 128000000, 129000000 },
  { "Cpm_JSRI_Tests", 129000000, 130000000 },
  { "CpmOverLay_Tests", 130000000, 131000000 },
  { "CPM_RPT_Tests", 131000000, 132000000 },
  { "Cpm_SSBibAsistEven_Tests", 132000000, 133000000 },
  { "Cpm_SSBibAsistOdd_Tests", 133000000, 134000000 },
  { "Cpm_SVM_08nsMultisite_Test", 134000000, 135000000 },
  { "Cpm_SVM_10nsMultisite_Test", 135000000, 136000000 },
  { "Cpm_SVM_20nsMultisite_Test", 136000000, 137000000 },
  { "CPM_SVM_IgnoredFailOnAddressPlusCount_Tests", 137000000, 138000000 },
  { "CPM_SVM_IgnoredFailOnAddress_Tests", 138000000, 139000000 },
  { "CPM_SVM_IgnoredFailOnCount_Tests", 139000000, 140000000 },
  { "CPM_SVM_IntSourceSync_Tests", 140000000, 141000000 },
  { "CpmSwitchResp_Test", 141000000, 142000000 },
  { "Cpm_SyncClk_FreeRun_Mode_Test", 142000000, 143000000 },
  { "Cpm_VirtBasePer_Drive_Test", 143000000, 144000000 },
  { "Cpm_VirtBasePer_Strobe_Test", 144000000, 145000000 },
  { "Differential_mode_adapter", 145000000, 146000000 },
  { "DMM_dpm_with_ZRTD_adapter", 146000000, 147000000 },
  { "Dpm04nsDVMPatternLog_Test", 147000000, 148000000 },
  { "Dpm08nsDVMDrive_Test", 148000000, 149000000 },
  { "Dpm08nsDVMStrobe_Test", 149000000, 150000000 },
  { "Dpm08nsSVMPatternLog_Test", 150000000, 151000000 },
  { "Dpm10nsDVMDrive_Test", 151000000, 152000000 },
  { "Dpm10nsDVMStrobe_Test", 152000000, 153000000 },
  { "Dpm10nsSVMDrive_Test", 153000000, 154000000 },
  { "Dpm10nsSVMStrobe_Test", 154000000, 155000000 },
  { "Dpm200nsDVMDrive_Test", 155000000, 156000000 },
  { "Dpm200nsDVMStrobe_Test", 156000000, 157000000 },
  { "Dpm200nsSVMDrive_Test", 157000000, 158000000 },
  { "Dpm200nsSVMStrobe_Test", 158000000, 159000000 },
  { "Dpm20nsDVMDrive_Test", 159000000, 160000000 },
  { "Dpm20nsDVMStrobe_Test", 160000000, 161000000 },
  { "Dpm20nsSVMDrive_Test", 161000000, 162000000 },
  { "Dpm20nsSVMStrobe_Test", 162000000, 163000000 },
  { "Dpm6400psDVMDrive_Test", 163000000, 164000000 },
  { "Dpm6400psDVMStrobe_Test", 164000000, 165000000 },
  { "Dpm6400psSVMDrive_Test", 165000000, 166000000 },
  { "Dpm6400psSVMStrobe_Test", 166000000, 167000000 },
  { "Dpm_Instr_Memory_MC_Diag_0", 167000000, 168000000 },
  { "Dpm_Instr_Memory_MC_Diag_1", 168000000, 169000000 },
  { "Dpm_Instr_Memory_MC_Diag_2", 169000000, 170000000 },
  { "Dpm_Instr_Rpt_Cnt_Memory_MC_Diag_0", 170000000, 171000000 },
  { "Dpm_Instr_Rpt_Cnt_Memory_MC_Diag_1", 171000000, 172000000 },
  { "DpmLoop_DigSend_08ns", 172000000, 182000000 },
  { "DpmLoop_DigSend_09ns", 182000000, 192000000 },
  { "DpmLoop_DigSend_10ns", 192000000, 202000000 },
  { "DpmMajorCarry_12_8ns_Test", 202000000, 212000000 },
  { "DpmMajorCarry_6_4ns_Test", 212000000, 222000000 },
  { "Dpm_Pattern_Memory_MC_Diag_1", 222000000, 223000000 },
  { "Dpm_PTSA_Data_Memory_MC_Diag_1", 223000000, 224000000 },
  { "Dpm_Record_Memory_MC_Diag_1", 224000000, 225000000 },
  { "Dpm_Repeat_08ns_Tests", 225000000, 226000000 },
  { "Dpm_Repeat_09ns_Tests", 226000000, 227000000 },
  { "Dpm_Repeat_10ns_Tests", 227000000, 237000000 },
  { "Dpm_Repeat_11ns_Tests", 237000000, 238000000 },
  { "Dpm_Repeat_200ns_Tests", 238000000, 239000000 },
  { "Dpm_Repeat_20ns_Tests", 239000000, 240000000 },
  { "Dpm_Repeat_400ns_Tests", 240000000, 241000000 },
  { "Dpm_Repeat_40ns_Tests", 241000000, 242000000 },
  { "Dpm_Repeat_Count_Memory_MC_Diag_0", 242000000, 243000000 },
  { "Dpm_Repeat_Count_Memory_MC_Diag_1", 243000000, 244000000 },
  { "Dpm_Scope_Sync_Memory_MC_Diag_1", 244000000, 245000000 },
  { "DPM_SVM_Serial_Scan_Tests", 245000000, 246000000 },
  { "DPSTriggerOnAddressPlusCount_Tests", 246000000, 247000000 },
  { "DPSTriggerOnAddress_Tests", 247000000, 248000000 },
  { "DPSTriggerOnCount_Tests", 248000000, 249000000 },
  { "Drive Marker Alignment", 249000000, 250000000 },
  { "Driver_tests", 250000000, 251000000 },
  { "DUT Board Length Calibration", 251000000, 252000000 },
  { "DVM_cpm_adapter", 252000000, 253000000 },
  { "DVM_dpm_adapter", 253000000, 254000000 },
  { "DVM_mux_adapter", 254000000, 255000000 },
  { "FACB_Registers", 255000000, 256000000 },
  { "FailCounter_DVM_Tests", 256000000, 257000000 },
  { "FailCounter_Freq_Tests", 257000000, 258000000 },
  { "FailCounter_Tests", 258000000, 259000000 },
  { "Flag_Test", 259000000, 260000000 },
  { "FreqCounter_Channel_A_Tests", 260000000, 261000000 },
  { "FreqCounter_Channel_B_Tests", 261000000, 262000000 },
  { "FreqCounter_Channel_C_Tests", 262000000, 263000000 },
  { "FreqCounter_Channel_D_Tests", 263000000, 264000000 },
  { "FreqCounter_Gatetime_Tests", 264000000, 265000000 },
  { "FreqCounter_MemClk_Tests", 265000000, 266000000 },
  { "FreqCounter_RefClk_Tests", 266000000, 267000000 },
  { "Frequency_tests", 267000000, 268000000 },
  { "GLOBAL_Registers", 268000000, 269000000 },
  { "HiFrequencyMode_evx6_3200ps_Test", 269000000, 270000000 },
  { "HiFrequencyMode_evx6_32ns_Test", 270000000, 271000000 },
  { "HiFrequencyMode_evx6_6400ps_Test", 271000000, 272000000 },
  { "HiFrequencyMode_evx6Mux_32ns_Test", 272000000, 273000000 },
  { "HiFrequencyMode_evx6Mux_3750ps_Test", 273000000, 274000000 },
  { "HiFrequencyMode_evx6Mux_6400ps_Test", 274000000, 275000000 },
  { "HiFrequencyMode_evx8_Test", 275000000, 276000000 },
  { "High_frequency_measurement", 276000000, 277000000 },
  { "JSRStack_Test", 277000000, 278000000 },
  { "JSR_Test", 278000000, 279000000 },
  { "LLA_Tests_11ns", 279000000, 289000000 },
  { "LLA_Tests_20ns", 289000000, 299000000 },
  { "Load_LoopCounter1_Test", 299000000, 300000000 },
  { "Load_LoopCounter2_Test", 300000000, 301000000 },
  { "Load_LoopCounter3_Test", 301000000, 302000000 },
  { "Load_LoopCounter4_Test", 302000000, 303000000 },
  { "LS_Functional_Test", 303000000, 304000000 },
  { "Multiseg_test_2486", 304000000, 305000000 },
  { "Multiseg_test_2846", 305000000, 306000000 },
  { "Multiseg_test_4628", 306000000, 307000000 },
  { "Multiseg_test_6284", 307000000, 308000000 },
  { "Multiseg_test_8462", 308000000, 309000000 },
  { "Multiseg_test_8624", 309000000, 310000000 },
  { "Mux_mode_adapter", 310000000, 311000000 },
  { "Mux_mode_cal", 311000000, 312000000 },
  { "Normal_mode_adapter", 312000000, 313000000 },
  { "Norm_mode_cal", 313000000, 314000000 },
  { "PatSeq_DVM_CPMOnly_Tests", 314000000, 315000000 },
  { "PatSeq_DVM_DPMOnly_Tests", 315000000, 316000000 },
  { "PatSeq_DVM_PatLabel_Tests", 316000000, 317000000 },
  { "PatSeq_SVM_CPMOnly_Tests", 317000000, 318000000 },
  { "PatSeq_SVM_DPMOnly_Tests", 318000000, 319000000 },
  { "PatSeq_SVM_PatLabel_Tests", 319000000, 320000000 },
  { "PEC_leakage", 320000000, 321000000 },
  { "PECVX_Registers", 321000000, 331000000 },
  { "Peic_Checker", 331000000, 332000000 },
  { "PeriodSwitching_Tests", 332000000, 333000000 },
  { "Pogo_Verify_Test", 333000000, 334000000 },
  { "PPMU_and_PMU_tests", 334000000, 335000000 },
  { "QMM_dpm_with_ZRTD_adapter", 335000000, 336000000 },
  { "Relay_tests", 336000000, 337000000 },
  { "Reload_Counter_Tests", 337000000, 338000000 },
  { "SeqMatch_DVM_Mask_Test", 338000000, 339000000 },
  { "SeqMatch_DVM_Test", 339000000, 340000000 },
  { "SeqMatch_Freq_Test", 340000000, 341000000 },
  { "SeqMatch_Mask_Freq_Test", 341000000, 342000000 },
  { "SeqMatch_Mask_Test", 342000000, 343000000 },
  { "SeqMatch_Tests", 343000000, 344000000 },
  { "SeqMatch_WalkOneLower_Test", 344000000, 345000000 },
  { "SeqMatch_WalkOneUpper_Test", 345000000, 346000000 },
  { "Slew_rate_tests_with_searches", 346000000, 347000000 },
  { "SS_DDR_data_mux_mode_adapter", 347000000, 348000000 },
  { "SS_DDR_data_nonmux_mode_adapter", 348000000, 349000000 },
  { "SS_DDR_data_nonmux_mode_adjdrv_adapter_AB", 349000000, 350000000 },
  { "SS_DDR_data_nonmux_mode_adjdrv_adapter_BA", 350000000, 351000000 },
  { "SS_SDR_data_adapter", 351000000, 352000000 },
  { "Stop_On_Fail_Test", 352000000, 353000000 },
  { "SVMWaveformCaptureResolutionCheck_Test", 353000000, 354000000 },
  { "SVMWaveformCaptureTriggerOnAddress_Test", 354000000, 355000000 },
  { "SVMWaveformCaptureTriggerOnCount_Test", 355000000, 356000000 },
  { "TCITests", 356000000, 357000000 },
  { "Timing_sets_adapter", 357000000, 358000000 },
  { "TLBD3_Registers", 358000000, 359000000 },
  { "TMBD_Registers", 359000000, 360000000 },
  { "TMM_dpm_with_ZRTD_adapter", 360000000, 361000000 },
  { "VectorModXOR_Test", 361000000, 362000000 },
  { "VXBUF_Registers", 362000000, 363000000 },
  { "Cpm08nsSVMDrive_Test", 363000000, 364000000 },
  { "Cpm_Dpm08nsSVMDrive_Test", 364000000, 365000000 },
  { "Dpm08nsSVMDrive_Test", 365000000, 366000000 },
  { "Dpm08nsSVMStrobe_Test", 366000000, 367000000 },
  { "FALL_TIME", 367000000, 368000000 },
  { "FREQUENCY_MEAS", 368000000, 369000000 },
  { "HwStoredState_Tests", 369000000, 370000000 },
  { "LDA_Pat_Test", 370000000, 371000000 },
  { "LDA_Test", 371000000, 372000000 },
  { "LLA_Tests_08ns", 372000000, 373000000 },
  { "LLA_Tests_09ns", 373000000, 374000000 },
  { "LLA_Tests_10ns", 374000000, 375000000 },
  { "PERIOD_MEAS", 375000000, 376000000 },
  { "PULSE_WIDTH", 376000000, 377000000 },
  { "RISE_TIME", 377000000, 378000000 },
  { "TMU_tests", 378000000, 379000000 },
  { "TPD_TEST", 379000000, 380000000 },
  { "Normal_mode_no_adapter", 380000000, 381000000 },
  { "RegisterPEVCOCA_Functional_Test", 381000000, 382000000 },
  { "AcLevels_Test", 382000000, 383000000 },
  { "Cpm08nsSVMStrobe_Test", 383000000, 384000000 },
  { "Timing_sets_no_adapter", 384000000, 385000000 },
  { "DVM_cpm_no_adapter", 385000000, 386000000 },
  { "DVM_dpm_no_adapter", 386000000, 387000000 },
  { "Mux_mode_no_adapter", 387000000, 388000000 },
  { "DVM_mux_no_adapter", 388000000, 389000000 },
  { "Current_load_tests", 389000000, 390000000 },
  { "Differential_mode_no_adapter", 390000000, 391000000 },
  { "DMM_dpm_no_adapter", 391000000, 392000000 },
  { "TMM_dpm_no_adapter", 392000000, 393000000 },
  { "QMM_dpm_no_adapter", 393000000, 394000000 },
  { "Multiseg_test_2486_no_adapter", 394000000, 395000000 },
  { "Multiseg_test_2846_no_adapter", 395000000, 396000000 },
  { "Multiseg_test_4628_no_adapter", 396000000, 397000000 },
  { "Multiseg_test_6284_no_adapter", 397000000, 398000000 },
  { "Multiseg_test_8462_no_adapter", 398000000, 399000000 },
  { "Multiseg_test_8624_no_adapter", 399000000, 400000000 },

   //////////////////////////////////////////////////////////////////////////
   // Titles originating somehwere in VX4 levels, ppmu, or timing cal.
   // Please excuse the non-columnar formatting here; these test ID's were
   // programatically generated.

  { "Comparator Calibration", 500000000, 501000000 },
  { "Comparator Checker", 501000000, 502000000 },
  { "Compare Marker Alignment", 502000000, 503000000 },
  { "Compare Reclock Cal", 503000000, 504000000 },
  { "Differential Comparator Calibration", 504000000, 505000000 },
  { "Differential Comparator Checker", 505000000, 506000000 },
  { "Drive Marker Alignment", 506000000, 507000000 },
  { "Drive Rise-Fall Deskew", 507000000, 508000000 },
  { "Driver Calibration", 508000000, 509000000 },
  { "Driver Checker", 509000000, 510000000 },
  { "DUT Board Length Calibration", 510000000, 511000000 },
  { "DZ Voltage Measure Checker", 511000000, 512000000 },
  { "Group Offset Measurements", 512000000, 513000000 },
  { "LBTP Electrical Length Measurement", 513000000, 514000000 },
  { "Low Voltage Driver Calibration", 514000000, 515000000 },
  { "LV Driver Checker", 515000000, 516000000 },
  { "Marker Vernier Span DAC Calibration", 516000000, 517000000 },
  { "Mem Diag", 517000000, 518000000 },
  { "Peic_Checker", 518000000, 519000000 },
  { "Per-Pin Fail PS Capture Calibration", 519000000, 520000000 },
  { "Per-Pin PS Capture Calibration", 520000000, 521000000 },
  { "PogoVerify", 521000000, 522000000 },
  { "PPMU Clamp Calibration", 522000000, 523000000 },
  { "PPMU Current Force Calibration", 523000000, 524000000 },
  { "PPMU Current Force Checker", 524000000, 525000000 },
  { "PPMU Current Measure Calibration", 525000000, 526000000 },
  { "PPMU Current Measure Checker", 526000000, 527000000 },
  { "PPMU Voltage Clamp Checker", 527000000, 528000000 },
  { "PPMU Voltage Force Calibration (Par)", 528000000, 529000000 },
  { "PPMU Voltage Force Calibration (Ser)", 529000000, 530000000 },
  { "PPMU Voltage Force Checker", 530000000, 531000000 },
  { "PPMU Voltage Measure Calibration", 531000000, 532000000 },
  { "PPMU Voltage Measure Checker", 532000000, 533000000 },
  { "Programmable Load Calibration", 533000000, 534000000 },
  { "Programmable Load Checker", 534000000, 535000000 },
  { "SignalGuard Calibration", 535000000, 536000000 },
  { "SignalGuard Checker", 536000000, 537000000 },
  { "Source - Sync Clock Delay Cal", 537000000, 538000000 },
  { "Source - Sync Clock vs Data Cal", 538000000, 539000000 },
  { "Source - Sync Compare Delay Cal", 539000000, 540000000 },
  { "Verifying skew specs using Robot", 540000000, 541000000 },
  { "VTT Calibration", 541000000, 542000000 },
  { "VTT Check", 542000000, 543000000 },
  { "CTMU Calibration", 543000000, 544000000 },
  // This title used in DCV tests to datalog no slot/module information.
  // For example see runTask() in /vobs/dmd/system/include/diags/mwave/_CSimpleDiagTools.cpp
  { "Parameter Check", 544000000, 545000000 },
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
  { "", 0, 0 } // array terminator
};

}; // end namespace DCV

#endif /* DIAGREGISTRY_HXX */

