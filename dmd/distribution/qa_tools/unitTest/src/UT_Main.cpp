//****************************************************************************
//
//   Revision Information:
//
//   $Revision: 19 $
//   $Date: 2/25/03 3:29p $
//   $Author: Dhoskin $
//
//****************************************************************************
//
//   $Workfile: CTestExecutive.cpp $
//
//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2003
//
//   Version:        1.0
//
//   Date:           3/18/03
//
//   Author:         don hoskin
//
//   Description: main for unit test
//
//	1) stripped out TT_UNIT_TEST
//
//-----------------------------------------------------------------------------
#include <iostream>
#include <string.h>
#include "TF_UserInterface.h"
#include "EH_ErrorData.h"
#include "UT_Test.h"

using namespace std;

int
main( int argc, char *argv[])
{
	try
	{
		UT_Test tests;

		//
		// add unit tests
		//
		tests.addTest( "UT_datalogDL_debug", 			&UT_Test::UT_datalogDL_debug );
		tests.addTest( "UT_datalogDL_release", 			&UT_Test::UT_datalogDL_release );
		tests.addTest( "UT_datalogAPI_debug", 			&UT_Test::UT_generic, DEBUG_BIN, "UT_datalogAPI" );
		tests.addTest( "UT_datalogAPI_release", 		&UT_Test::UT_generic, RELEASE_BIN, "UT_datalogAPI" );
		tests.addTest( "UT_APITimingInterface_debug", 		&UT_Test::UT_generic, DEBUG_BIN, "UT_APITimingInterface" );
		tests.addTest( "UT_APITimingInterface_release", 	&UT_Test::UT_generic, RELEASE_BIN, "UT_APITimingInterface" );
		tests.addTest( "UT_CompilerTimingInterface_debug", 	&UT_Test::UT_generic, DEBUG_BIN, "UT_CompilerTimingInterface" );
		tests.addTest( "UT_CompilerTimingInterface_release", 	&UT_Test::UT_generic, RELEASE_BIN, "UT_CompilerTimingInterface" );
		tests.addTest( "UT_JFParser_debug", 			&UT_Test::UT_JFParser_debug );
		tests.addTest( "UT_JFParser_release", 			&UT_Test::UT_JFParser_release );
		tests.addTest( "UT_SysResSigFilesLoad_debug", 		&UT_Test::UT_SysResSigFilesLoad_debug );
		tests.addTest( "UT_SysResSigFilesLoad_release", 	&UT_Test::UT_SysResSigFilesLoad_release );
		tests.addTest( "UT_SigMapGeneration_debug", 		&UT_Test::UT_SigMapGeneration_debug );
		tests.addTest( "UT_SigMapGeneration_release", 		&UT_Test::UT_SigMapGeneration_release );
		tests.addTest( "UT_Linker_debug", 			&UT_Test::UT_Linker_debug );
		tests.addTest( "UT_Linker_release", 			&UT_Test::UT_Linker_release );
		tests.addTest( "UT_binningTestAPI_debug", 		&UT_Test::UT_generic, DEBUG_BIN, "UT_binningTestAPI" );
		tests.addTest( "UT_binningTestAPI_release", 		&UT_Test::UT_generic, RELEASE_BIN, "UT_binningTestAPI" );
		tests.addTest( "UT_THConfigMap_debug", 			&UT_Test::UT_generic, DEBUG_BIN, "UT_THConfigMap" );
		tests.addTest( "UT_THConfigMap_release", 		&UT_Test::UT_generic, RELEASE_BIN, "UT_THConfigMap" );
		tests.addTest( "UT_DeviceDriver_debug", 		&UT_Test::UT_generic, DEBUG_BIN, "UT_DeviceDriver" );
		tests.addTest( "UT_DeviceDriver_release", 		&UT_Test::UT_generic, RELEASE_BIN, "UT_DeviceDriver" );
		tests.addTest( "UT_exceptionTest_debug", 		&UT_Test::UT_generic, DEBUG_BIN, "UT_exceptionTest" );
		tests.addTest( "UT_exceptionTest_release", 		&UT_Test::UT_generic, RELEASE_BIN, "UT_exceptionTest" );
		tests.addTest( "UT_loadCtrl_debug", 			&UT_Test::UT_generic, DEBUG_BIN, "UT_loadCtrl" );
		tests.addTest( "UT_loadCtrl_release", 			&UT_Test::UT_generic, RELEASE_BIN, "UT_loadCtrl" );
		tests.addTest( "UT_SiteCtrl_debug", 			&UT_Test::UT_generic, DEBUG_BIN, "UT_SiteCtrl" );
		tests.addTest( "UT_SiteCtrl_release", 			&UT_Test::UT_generic, RELEASE_BIN, "UT_SiteCtrl" );
		tests.addTest( "UT_VFMApi_debug", 			&UT_Test::UT_generic, DEBUG_BIN, "UT_VFMApi" );
		tests.addTest( "UT_VFMApi_release", 			&UT_Test::UT_generic, RELEASE_BIN, "UT_VFMApi" );
		tests.addTest( "UT_CSCDirect_debug", 			&UT_Test::UT_generic, DEBUG_BIN, "UT_CSCDirect" );
		tests.addTest( "UT_CSCDirect_release", 			&UT_Test::UT_generic, RELEASE_BIN, "UT_CSCDirect" );
		tests.addTest( "UT_MessageDriverInterface_debug", 	&UT_Test::UT_generic, DEBUG_BIN, "UT_MessageDriverInterface" );
		tests.addTest( "UT_MessageDriverInterface_release", 	&UT_Test::UT_generic, RELEASE_BIN, "UT_MessageDriverInterface" );
		tests.addTest( "UT_STILCompiler_debug", 		&UT_Test::UT_generic, DEBUG_BIN, "UT_STILCompiler" );
		tests.addTest( "UT_STILCompiler_release", 		&UT_Test::UT_generic, RELEASE_BIN, "UT_STILCompiler" );
		tests.addTest( "UT_APGPreprocessor_debug", 		&UT_Test::UT_generic, DEBUG_BIN, "UT_APGPreprocessor" );
		tests.addTest( "UT_APGPreprocessor_release", 		&UT_Test::UT_generic, RELEASE_BIN, "UT_APGPreprocessor" );
		tests.addTest( "UT_IntelHexParser_debug", 		&UT_Test::UT_generic, DEBUG_BIN, "UT_IntelHexParser" );
		tests.addTest( "UT_IntelHexParser_release", 		&UT_Test::UT_generic, RELEASE_BIN, "UT_IntelHexParser" );
		tests.addTest( "UT_VFMTest_debug", 			&UT_Test::UT_generic, DEBUG_BIN, "UT_VFMTest" );
		tests.addTest( "UT_VFMTest_release", 			&UT_Test::UT_generic, RELEASE_BIN, "UT_VFMTest" );
		tests.addTest( "UT_CompilerPatternInterface_debug", 	&UT_Test::UT_generic, DEBUG_BIN, "UT_CompilerPatternInterface" );
		tests.addTest( "UT_CompilerPatternInterface_release", 	&UT_Test::UT_generic, RELEASE_BIN, "UT_CompilerPatternInterface" );
		tests.addTest( "UT_InstrumentManager_debug", 		&UT_Test::UT_generic, DEBUG_BIN, "UT_InstrumentManager" );
		tests.addTest( "UT_InstrumentManager_release", 		&UT_Test::UT_generic, RELEASE_BIN, "UT_InstrumentManager" );
		tests.addTest( "UT_SigMapApi_debug", 			&UT_Test::UT_generic, DEBUG_BIN, "UT_SigMapApi" );
		tests.addTest( "UT_SigMapApi_release", 			&UT_Test::UT_generic, RELEASE_BIN, "UT_SigMapApi" );
		tests.addTest( "UT_Util_debug", 			&UT_Test::UT_generic, DEBUG_BIN, "UT_Util" );
		tests.addTest( "UT_Util_release", 			&UT_Test::UT_generic, RELEASE_BIN, "UT_Util" );
		tests.addTest( "UT_DPIN128CardImp_debug", 		&UT_Test::UT_generic, DEBUG_BIN, "UT_DPIN128CardImp" );
		tests.addTest( "UT_DPIN128CardImp_release", 		&UT_Test::UT_generic, RELEASE_BIN, "UT_DPIN128CardImp" );
		tests.addTest( "UT_TstExecCmds_debug", 			&UT_Test::UT_generic, DEBUG_BIN, "UT_TstExecCmds" );
		tests.addTest( "UT_TstExecCmds_release", 		&UT_Test::UT_generic, RELEASE_BIN, "UT_TstExecCmds" );
		tests.addTest( "UT_testAPI_debug", 			&UT_Test::UT_generic, DEBUG_BIN, "UT_testAPI" );
		tests.addTest( "UT_testAPI_release", 			&UT_Test::UT_generic, RELEASE_BIN, "UT_testAPI" );
		tests.addTest( "UT_DPIN128BrdInit_debug", 		&UT_Test::UT_generic, DEBUG_BIN, "UT_DPIN128BrdInit" );
		tests.addTest( "UT_DPIN128BrdInit_release", 		&UT_Test::UT_generic, RELEASE_BIN, "UT_DPIN128BrdInit" );
		tests.addTest( "UT_TimingDataObject_debug", 		&UT_Test::UT_generic, DEBUG_BIN, "UT_TimingDataObject" );
		tests.addTest( "UT_TimingDataObject_release", 		&UT_Test::UT_generic, RELEASE_BIN, "UT_TimingDataObject" );
		tests.addTest( "UT_KalosRT_debug", 			&UT_Test::UT_generic, DEBUG_BIN, "UT_KalosRT" );
		tests.addTest( "UT_KalosRT_release", 			&UT_Test::UT_generic, RELEASE_BIN, "UT_KalosRT" );
		tests.addTest( "UT_RTOMSeqAPI_debug", 			&UT_Test::UT_generic, DEBUG_BIN, "UT_RTOMSeqAPI" );
		tests.addTest( "UT_RTOMSeqAPI_release", 		&UT_Test::UT_generic, RELEASE_BIN, "UT_RTOMSeqAPI" );
		tests.addTest( "UT_ServicesPPMU_debug", 		&UT_Test::UT_generic, DEBUG_BIN, "UT_ServicesPPMU" );
		tests.addTest( "UT_ServicesPPMU_release", 		&UT_Test::UT_generic, RELEASE_BIN, "UT_ServicesPPMU" );
		tests.addTest( "UT_ServicesDC_debug", 			&UT_Test::UT_generic, DEBUG_BIN, "UT_ServicesDC" );
		tests.addTest( "UT_ServicesDC_release", 		&UT_Test::UT_generic, RELEASE_BIN, "UT_ServicesDC" );
		tests.addTest( "UT_diags_debug", 			&UT_Test::UT_generic, DEBUG_BIN, "UT_diags" );
		tests.addTest( "UT_diags_release", 			&UT_Test::UT_generic, RELEASE_BIN, "UT_diags" );
		tests.addTest( "UT_libraries_debug", 			&UT_Test::UT_generic, DIAGS_SRC, "UT_libraries.csh" );
		tests.addTest( "UT_libraries_release", 			&UT_Test::UT_generic, DIAGS_SRC, "UT_libraries.csh" );
		tests.addTest( "UT_TimingSignature_debug", 		&UT_Test::UT_generic, DEBUG_BIN, "UT_TimingSigniture" );
		tests.addTest( "UT_TimingSignature_release", 		&UT_Test::UT_generic, RELEASE_BIN, "UT_TimingSigniture" );
		tests.addTest( "UT_OmniTimingDataObject_debug",		&UT_Test::UT_generic, DEBUG_BIN, "UT_OmniTimingDataObject" );
		tests.addTest( "UT_OmniTimingDataObject_release",	&UT_Test::UT_generic, RELEASE_BIN, "UT_OmniTimingDataObject" );
		tests.addTest( "UT_DPS16_debug", 			&UT_Test::UT_generic, DEBUG_BIN, "UT_DPS16" );
		tests.addTest( "UT_DPS16_release", 			&UT_Test::UT_generic, RELEASE_BIN, "UT_DPS16" );
		tests.addTest( "UT_DPIN96BrdInit_debug", 		&UT_Test::UT_generic, DEBUG_BIN, "UT_DPIN96BrdInit" );
		tests.addTest( "UT_DPIN96BrdInit_release", 		&UT_Test::UT_generic, RELEASE_BIN, "UT_DPIN96BrdInit" );
		tests.addTest( "UT_DPIN96VPM_debug", 			&UT_Test::UT_generic, DEBUG_BIN, "UT_DPIN96VPM" );
		tests.addTest( "UT_DPIN96VPM_release", 			&UT_Test::UT_generic, RELEASE_BIN, "UT_DPIN96VPM" );
		tests.addTest( "UT_DPIN96CardImp_debug", 		&UT_Test::UT_generic, DEBUG_BIN, "UT_DPIN96CardImp" );
		tests.addTest( "UT_DPIN96CardImp_release", 		&UT_Test::UT_generic, RELEASE_BIN, "UT_DPIN96CardImp" );
                tests.addTest( "UT_FormatLogic_debug", 		        &UT_Test::UT_generic, DEBUG_BIN, "UT_FormatLogic" );
                tests.addTest( "UT_FormatLogic_release", 		&UT_Test::UT_generic, RELEASE_BIN, "UT_FormatLogic" );
		tests.addTest( "UT_CSCTracer_debug", 			&UT_Test::UT_generic, DEBUG_BIN, "UT_CSCTracer" );
		tests.addTest( "UT_CSCTracer_release", 			&UT_Test::UT_generic, RELEASE_BIN, "UT_CSCTracer" );
		tests.addTest( "UT_STILParser_debug", 			&UT_Test::UT_generic, DEBUG_BIN, "UT_STILParser" );
		tests.addTest( "UT_STILParser_release", 		&UT_Test::UT_generic, RELEASE_BIN, "UT_STILParser" );
// already added
//		tests.addTest( "UT_APGPreprocessor_debug", 		&UT_Test::UT_generic, DEBUG_BIN, "UT_APGPreprocessor" );
//		tests.addTest( "UT_APGPreprocessor_release", 		&UT_Test::UT_generic, RELEASE_BIN, "UT_APGPreprocessor" );
		tests.addTest( "UT_IntelHexParser_debug", 		&UT_Test::UT_generic, DEBUG_BIN, "UT_IntelHexParser" );
		tests.addTest( "UT_IntelHexParser_release", 		&UT_Test::UT_generic, RELEASE_BIN, "UT_IntelHexParser" );
		tests.addTest( "UT_CaptureInterface_debug", 		&UT_Test::UT_generic, DEBUG_BIN, "UT_CaptureInterface" );
		tests.addTest( "UT_CaptureInterface_release", 		&UT_Test::UT_generic, RELEASE_BIN, "UT_CaptureInterface" );
		tests.addTest( "UT_CaptureTest_debug", 			&UT_Test::UT_generic, DEBUG_BIN, "UT_CaptureTest" );
		tests.addTest( "UT_CaptureTest_release", 		&UT_Test::UT_generic, RELEASE_BIN, "UT_CaptureTest" );
		tests.addTest( "UT_PatternMemoryApi_debug", 		&UT_Test::UT_generic, DEBUG_BIN, "UT_PatternMemoryApi" );
		tests.addTest( "UT_PatternMemoryApi_release", 		&UT_Test::UT_generic, RELEASE_BIN, "UT_PatternMemoryApi" );
		tests.addTest( "UT_DPSAPI_debug",			&UT_Test::UT_generic, DEBUG_BIN, "UT_DPSAPI" );
		tests.addTest( "UT_DPSAPI_release",			&UT_Test::UT_generic, RELEASE_BIN, "UT_DPSAPI" );
		tests.addTest( "UT_SystemApi_debug",			&UT_Test::UT_generic, DEBUG_BIN, "UT_SystemApi" );
		tests.addTest( "UT_SystemApi_release",			&UT_Test::UT_generic, RELEASE_BIN, "UT_SystemApi" );
		tests.addTest( "UT_eeprom_debug",			&UT_Test::UT_generic, DIAGS_SRC, "UT_eeprom.csh" );
		tests.addTest( "UT_eeprom_release",			&UT_Test::UT_generic, DIAGS_SRC, "UT_eeprom.csh" );
		tests.addTest( "UT_CSCAPIs_debug",			&UT_Test::UT_generic, DEBUG_BIN, "UT_CSCAPIs" );
		tests.addTest( "UT_CSCAPIs_release",			&UT_Test::UT_generic, RELEASE_BIN, "UT_CSCAPIs" );
		//tests.addTest( "UT_DPIN96TimingCompileLink_debug",	&UT_Test::UT_generic, DEBUG_BIN, "UT_DPIN96TimingCompileLink" );
		//tests.addTest( "UT_DPIN96TimingCompileLink_release",	&UT_Test::UT_generic, RELEASE_BIN, "UT_DPIN96TimingCompileLink" );
		tests.addTest( "UT_XMLShowPatternMemory_debug",		&UT_Test::UT_generic, DEBUG_BIN, "UT_XMLShowPatternMemory" );
		tests.addTest( "UT_XMLShowPatternMemory_release",	&UT_Test::UT_generic, RELEASE_BIN, "UT_XMLShowPatternMemory" );
		tests.addTest( "UT_CaptureBufConv_debug",		&UT_Test::UT_generic, DEBUG_BIN, "UT_CaptureBufConv" );
		tests.addTest( "UT_CaptureBufConv_release",		&UT_Test::UT_generic, RELEASE_BIN, "UT_CaptureBufConv" );
		tests.addTest( "UT_BinDefParser_debug",			&UT_Test::UT_generic, DEBUG_BIN, "UT_BinDefParser" );
		tests.addTest( "UT_BinDefParser_release", 		&UT_Test::UT_generic, RELEASE_BIN, "UT_BinDefParser" );
		tests.addTest( "UT_BinMapParser_debug",			&UT_Test::UT_generic, DEBUG_BIN, "UT_BinMapParser" );
		tests.addTest( "UT_BinMapParser_release", 		&UT_Test::UT_generic, RELEASE_BIN, "UT_BinMapParser" );
                tests.addTest( "UT_XMLDataTest_debug",                  &UT_Test::UT_generic, DEBUG_BIN, "UT_XMLDataTest");
                tests.addTest( "UT_XMLDataTest_release",                &UT_Test::UT_generic, RELEASE_BIN, "UT_XMLDataTest");
                tests.addTest( "UT_ShmooTest_debug",                    &UT_Test::UT_generic, DEBUG_BIN, "UT_ShmooTest");
                tests.addTest( "UT_ShmooTest_release",                  &UT_Test::UT_generic, RELEASE_BIN, "UT_ShmooTest");
                tests.addTest( "UT_Shmoo_debug",                        &UT_Test::UT_generic, DEBUG_BIN, "UT_Shmoo");
                tests.addTest( "UT_Shmoo_release",                      &UT_Test::UT_generic, RELEASE_BIN, "UT_Shmoo");
                tests.addTest( "UT_Margin_debug",                       &UT_Test::UT_generic, DEBUG_BIN, "UT_Margin");
                tests.addTest( "UT_Margin_release",                     &UT_Test::UT_generic, RELEASE_BIN, "UT_Margin");
                tests.addTest( "UT_DCMApi_debug",                       &UT_Test::UT_generic, DEBUG_BIN, "UT_DCMApi");
                tests.addTest( "UT_DCMApi_release",                     &UT_Test::UT_generic, RELEASE_BIN, "UT_DCMApi");
		tests.addTest( "UT_WaveScheme_debug",                   &UT_Test::UT_generic, DEBUG_BIN, "UT_WaveScheme" );
		tests.addTest( "UT_WaveScheme_release",                 &UT_Test::UT_generic, RELEASE_BIN, "UT_WaveScheme" );
		tests.addTest( "UT_DPIN96TG_debug",                     &UT_Test::UT_generic, DEBUG_BIN, "UT_DPIN96TG" );
		tests.addTest( "UT_DPIN96TG_release",                   &UT_Test::UT_generic, RELEASE_BIN, "UT_DPIN96TG");
		tests.addTest( "UT_WaveSchemeManager_debug",            &UT_Test::UT_generic, DEBUG_BIN, "UT_WaveSchemeManager" );
		tests.addTest( "UT_WaveSchemeManager_release",          &UT_Test::UT_generic, RELEASE_BIN, "UT_WaveSchemeManager");
		tests.addTest( "UT_APGCompiler_debug", 			&UT_Test::UT_generic, DEBUG_BIN, "UT_APGCompiler" );
		tests.addTest( "UT_APGCompiler_release",		&UT_Test::UT_generic, RELEASE_BIN, "UT_APGCompiler" );
		tests.addTest( "UT_APGSteering_debug",                  &UT_Test::UT_generic, DEBUG_BIN, "UT_APGSteering" );
 		tests.addTest( "UT_APGSteering_release",                &UT_Test::UT_generic, RELEASE_BIN, "UT_APGSteering" );
                tests.addTest( "UT_APGCompilerErrorMsgs_debug",			&UT_Test::UT_generic, "$DMD/tools/unitTestSupportFiles/testCompileErrors", "testCompileErrors.csh" );
                tests.addTest( "UT_APGCompilerErrorMsgs_release",		&UT_Test::UT_generic, "$DMD/tools/unitTestSupportFiles/testCompileErrors", "testCompileErrors.csh" );
		tests.addTest( "UT_flow_debug",                  &UT_Test::UT_generic, DEBUG_BIN, "UT_flow" );
		tests.addTest( "UT_flow_release",                &UT_Test::UT_generic, RELEASE_BIN, "UT_flow" );
		tests.addTest( "UT_CycleCalc_debug",             &UT_Test::UT_generic, DEBUG_BIN,   "UT_CycleCalc" );
		tests.addTest( "UT_CycleCalc_release",           &UT_Test::UT_generic, RELEASE_BIN, "UT_CycleCalc" );
		tests.addTest( "UT_BackwardCompatible_debug", 		&UT_Test::UT_generic, DEBUG_BIN, "UT_BackwardCompatible" );
		tests.addTest( "UT_BackwardCompatible_release",		&UT_Test::UT_generic, RELEASE_BIN, "UT_BackwardCompatible" );
		tests.addTest( "UT_Multiwave_debug", 			&UT_Test::UT_generic, DEBUG_BIN, "UT_MULTIWAVE");
		tests.addTest( "UT_Multiwave_release",			&UT_Test::UT_generic, RELEASE_BIN, "UT_MULTIWAVE");
		tests.addTest( "UT_SaveToSTIL_debug", 			&UT_Test::UT_generic, DEBUG_BIN, "UT_SaveToSTIL");
		tests.addTest( "UT_SaveToSTIL_release",			&UT_Test::UT_generic, RELEASE_BIN, "UT_SaveToSTIL");
        	tests.addTest( "UT_smc_debug",			        &UT_Test::UT_generic, "$DMD/src/dc/smcUT/test", "UT_smc.csh" );
        	tests.addTest( "UT_smc_release",		        &UT_Test::UT_generic, "$DMD/src/dc/smcUT/test", "UT_smc.csh" );
                tests.addTest( "UT_DCLevelsPPmuADCAPITest_debug",       &UT_Test::UT_generic, DEBUG_BIN, "UT_DCLevelsPPmuADCAPITest");
                tests.addTest( "UT_DCLevelsPPmuADCAPITest_release",     &UT_Test::UT_generic, RELEASE_BIN, "UT_DCLevelsPPmuADCAPITest");
        	tests.addTest( "UT_VIS16_debug",		&UT_Test::UT_generic, DEBUG_BIN, "UT_VIS16" );
        	tests.addTest( "UT_VIS16_release",		&UT_Test::UT_generic, RELEASE_BIN, "UT_VIS16" );
        //
		// add core benchmark tests
		//
		tests.addTest( "BM_DPIN96BrdInit_debug",	&UT_Test::UT_generic, DEBUG_BIN, "UT_DPIN96BrdInit" );
		tests.addTest( "BM_DPIN96BrdInit_release",	&UT_Test::UT_generic, RELEASE_BIN, "UT_DPIN96BrdInit" );
		tests.addTest( "BM_CaptureInterface_debug",	&UT_Test::UT_generic, "$DMD/../distribution/SWTest/BenchmarkSuite/BM_CaptureInterface", "BM_CaptureInterface" );
		tests.addTest( "BM_CaptureInterface_release",	&UT_Test::UT_generic, "$DMD/../distribution/SWTest/BenchmarkSuite/BM_CaptureInterface", "BM_CaptureInterface" );
		tests.addTest( "BM_DPIN96DCPPmuADC_debug",	&UT_Test::UT_generic, "$DMD/../distribution/SWTest/BenchmarkSuite/BM_DPIN96DCPPmuADC", "BM_DPIN96DCPPmuADC" );
		tests.addTest( "BM_DPIN96DCPPmuADC_release",	&UT_Test::UT_generic, "$DMD/../distribution/SWTest/BenchmarkSuite/BM_DPIN96DCPPmuADC", "BM_DPIN96DCPPmuADC" );
		tests.addTest( "BM_DPS_debug",		&UT_Test::UT_generic, "$DMD/../distribution/SWTest/BenchmarkSuite/BM_DPS", "BM_DPS" );
		tests.addTest( "BM_DPS_release",	&UT_Test::UT_generic, "$DMD/../distribution/SWTest/BenchmarkSuite/BM_DPS", "BM_DPS" );
		tests.addTest( "BM_VFM1brd_debug",	&UT_Test::UT_generic, "$DMD/../distribution/SWTest/BenchmarkSuite/BM_VFM1brd", "BM_VFM" );
		tests.addTest( "BM_VFM1brd_release",	&UT_Test::UT_generic, "$DMD/../distribution/SWTest/BenchmarkSuite/BM_VFM1brd", "BM_VFM" );
		tests.addTest( "BM_jobLoad_debug",	&UT_Test::UT_generic, "$DMD/../distribution/SWTest/BenchmarkSuite/BM_jobLoad", "BM_jobLoad" );
		tests.addTest( "BM_jobLoad_release",	&UT_Test::UT_generic, "$DMD/../distribution/SWTest/BenchmarkSuite/BM_jobLoad", "BM_jobLoad" );
		
		//
		// add gui tests
		//
		tests.addTest( "GUI_dpin1_debug",	&UT_Test::GUI_generic, "$DMD/tools/unitTestSupportFiles/ITEunitTest/dpin1Test", "RUNdpin1Test" );
		tests.addTest( "GUI_dpin1_release",	&UT_Test::GUI_generic, "$DMD/tools/unitTestSupportFiles/ITEunitTest/dpin1Test", "RUNdpin1Test" );

		//
		// add interface tests
		// 
		tests.addTest( "IT_basic_debug", 	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME, 
				"$DMD/../distribution/qa_tools/interfaceTesting/basic/scripts", "basic_d.prf", 
				"./", "test_result",
				NULL, false );
		tests.addTest( "IT_basic_release", 	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/basic/scripts", "basic.prf", 
				"./", "test_result",
				NULL, false );
		tests.addTest( "IT_bD_debug", 		&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/bD/scripts", "bD_d.prf", 
				"./", "test_result",
				"bD.log", true );
		tests.addTest( "IT_bD_release", 	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/bD/scripts", "bD.prf", 
				"./", "test_result",
				"bD.log", true );
		tests.addTest( "IT_cmdLineDC_debug",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/cmdLine/scripts", "cmdLineDC_d.prf", 
				"./", "test_result",
				NULL, false );
		tests.addTest( "IT_cmdLineDC_debug_hdw",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/cmdLine/scripts", "cmdLineDC_d_hdw.prf", 
				"./", "test_result",
				NULL, false );
		tests.addTest( "IT_cmdLineDC_release",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/cmdLine/scripts", "cmdLineDC.prf", 
				"./", "test_result",
				NULL, false );
		tests.addTest( "IT_cmdLineDC_release_hdw",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/cmdLine/scripts", "cmdLineDC_hdw.prf", 
				"./", "test_result",
				NULL, false );
		tests.addTest( "IT_cmdLineTime_debug",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/cmdLine/scripts", "cmdLineTime_d.prf", 
				"./", "test_result",
				NULL, false );
		tests.addTest( "IT_cmdLineTime_debug_hdw",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/cmdLine/scripts", "cmdLineTime_d_hdw.prf", 
				"./", "test_result",
				NULL, false );
		tests.addTest( "IT_cmdLineTime_release",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/cmdLine/scripts", "cmdLineTime.prf", 
				"./", "test_result",
				NULL, false );
		tests.addTest( "IT_cmdLineTime_release_hdw",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/cmdLine/scripts", "cmdLineTime_hdw.prf", 
				"./", "test_result",
				NULL, false );
		tests.addTest( "IT_cmdLinePPMU_debug",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/cmdLine/scripts", "cmdLinePPMU_d.prf", 
				"./", "test_result",
				NULL, false );
		tests.addTest( "IT_cmdLinePPMU_debug_hdw",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/cmdLine/scripts", "cmdLinePPMU_d_hdw.prf", 
				"./", "test_result",
				NULL, false );
		tests.addTest( "IT_cmdLinePPMU_release",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/cmdLine/scripts", "cmdLinePPMU.prf", 
				"./", "test_result",
				NULL, false );
		tests.addTest( "IT_cmdLinePPMU_release_hdw",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/cmdLine/scripts", "cmdLinePPMU_hdw.prf", 
				"./", "test_result",
				NULL, false );
		tests.addTest( "IT_cmdLineDPS_debug",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/cmdLine/scripts", "cmdLineDPS_d.prf", 
				"./", "test_result",
				NULL, false );
		tests.addTest( "IT_cmdLineDPS_debug_hdw",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/cmdLine/scripts", "cmdLineDPS_d_hdw.prf", 
				"./", "test_result",
				NULL, false );
		tests.addTest( "IT_cmdLineDPS_release",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/cmdLine/scripts", "cmdLineDPS.prf", 
				"./", "test_result",
				NULL, false );
		tests.addTest( "IT_cmdLineDPS_release_hdw",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/cmdLine/scripts", "cmdLineDPS_hdw.prf", 
				"./", "test_result",
				NULL, false );
		tests.addTest( "IT_cmdLineSeq_debug",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/cmdLine/scripts", "cmdLineSeq_d.prf", 
				"./", "test_result",
				NULL, false );
		tests.addTest( "IT_cmdLineSeq_debug_hdw",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/cmdLine/scripts", "cmdLineSeq_d_hdw.prf", 
				"./", "test_result",
				NULL, false );
		tests.addTest( "IT_cmdLineSeq_release",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/cmdLine/scripts", "cmdLineSeq.prf", 
				"./", "test_result",
				NULL, false );
		tests.addTest( "IT_cmdLineSeq_release_hdw",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/cmdLine/scripts", "cmdLineSeq_hdw.prf", 
				"./", "test_result",
				NULL, false );
		tests.addTest( "IT_cmdLineOverride_debug",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/cmdLine/scripts", "cmdLineOverride_d.prf", 
				"./", "test_result",
				NULL, false );
		tests.addTest( "IT_cmdLineOverride_debug_hdw",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/cmdLine/scripts", "cmdLineOverride_d_hdw.prf", 
				"./", "test_result",
				NULL, false );
		tests.addTest( "IT_cmdLineOverride_release",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/cmdLine/scripts", "cmdLineOverride.prf", 
				"./", "test_result",
				NULL, false );
		tests.addTest( "IT_cmdLineOverride_release_hdw",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/cmdLine/scripts", "cmdLineOverride_hdw.prf", 
				"./", "test_result",
				NULL, false );
		tests.addTest( "IT_cmdLineMisc_debug",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/cmdLine/scripts", "cmdLineMisc_d.prf", 
				"./", "test_result",
				NULL, false );
		tests.addTest( "IT_cmdLineMisc_debug_hdw",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/cmdLine/scripts", "cmdLineMisc_d_hdw.prf", 
				"./", "test_result",
				NULL, false );
		tests.addTest( "IT_cmdLineMisc_release",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/cmdLine/scripts", "cmdLineMisc.prf", 
				"./", "test_result",
				NULL, false );
		tests.addTest( "IT_cmdLineMisc_release_hdw",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/cmdLine/scripts", "cmdLineMisc_hdw.prf", 
				"./", "test_result",
				NULL, false );
		tests.addTest( "IT_functionalAPI_debug",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/functionalAPI/scripts", "functionalAPI_d.prf", 
				"./", "test_result",
				"functionalAPI.log", false );
		tests.addTest( "IT_functionalAPI_release",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/functionalAPI/scripts", "functionalAPI.prf", 
				"./", "test_result",
				"functionalAPI.log", false );
		tests.addTest( "IT_functionalAPI_dps_debug",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/functionalAPI/scripts", "functionalAPI_dps_d.prf", 
				"./", "test_result",
				"functionalAPI.log", false );
		tests.addTest( "IT_functionalAPI_dps_release",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/functionalAPI/scripts", "functionalAPI_dps.prf", 
				"./", "test_result",
				"functionalAPI.log", false );
		tests.addTest( "FT_oddEven_debug",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/oddEven/scripts", "oddEven_d.prf", 
				"./", "test_result",
				"oddEven.log", false );
		tests.addTest( "FT_oddEven_release",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/oddEven/scripts", "oddEven.prf", 
				"./", "test_result",
				"oddEven.log", false );
		tests.addTest( "FT_oddEven_debug_hdw",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/oddEven/scripts", "oddEven_hdw_d.prf", 
				"./", "test_result",
				"oddEven.log", false );
		tests.addTest( "FT_oddEven_release_hdw",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/oddEven/scripts", "oddEven_hdw.prf", 
				"./", "test_result",
				"oddEven.log", false );
		tests.addTest( "FT_funcFail_debug",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/oddEven/scripts", "func_fail_d.prf", 
				"./", "test_result",
				"funcFail.log", false );
		tests.addTest( "FT_funcFail_release",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/oddEven/scripts", "func_fail.prf", 
				"./", "test_result",
				"funcFail.log", false );
		tests.addTest( "FT_funcFail_debug_hdw",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/oddEven/scripts", "func_fail_hdw_d.prf", 
				"./", "test_result",
				"funcFail.log", false );
		tests.addTest( "FT_funcFail_release_hdw",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/oddEven/scripts", "func_fail_hdw.prf", 
				"./", "test_result",
				"funcFail.log", false );
		tests.addTest( "FT_big_debug",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/oddEven/scripts", "big_d.prf", 
				"./", "test_result",
				"big.log", false );
		tests.addTest( "FT_big_release",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/oddEven/scripts", "big.prf", 
				"./", "test_result",
				"big.log", false );
		tests.addTest( "FT_big_debug_hdw",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/oddEven/scripts", "big_hdw_d.prf", 
				"./", "test_result",
				"big.log", false );
		tests.addTest( "FT_big_release_hdw",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/oddEven/scripts", "big_hdw.prf", 
				"./", "test_result",
				"big.log", false );
		tests.addTest( "FT_reallyBig_debug",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/oddEven/scripts", "reallyBig_d.prf", 
				"./", "test_result",
				"reallyBig.log", false );
		tests.addTest( "FT_reallyBig_release",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/oddEven/scripts", "reallyBig.prf", 
				"./", "test_result",
				"reallyBig.log", false );
		tests.addTest( "FT_reallyBig_debug_hdw",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/oddEven/scripts", "reallyBig_hdw_d.prf", 
				"./", "test_result",
				"reallyBig.log", false );
		tests.addTest( "FT_reallyBig_release_hdw",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/oddEven/scripts", "reallyBig_hdw.prf", 
				"./", "test_result",
				"reallyBig.log", false );
		tests.addTest( "FT_center_pass_0_walk_debug",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/oddEven/scripts", "center_pass_0_walk_d.prf", 
				"./", "test_result",
				"center_pass_0_walk.log", false );
		tests.addTest( "FT_center_pass_0_walk_release",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/oddEven/scripts", "center_pass_0_walk.prf", 
				"./", "test_result",
				"center_pass_0_walk.log", false );
		tests.addTest( "FT_center_pass_0_walk_debug_hdw",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/oddEven/scripts", "center_pass_0_walk_hdw_d.prf", 
				"./", "test_result",
				"center_pass_0_walk.log", false );
		tests.addTest( "FT_center_pass_0_walk_release_hdw",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/oddEven/scripts", "center_pass_0_walk_hdw.prf", 
				"./", "test_result",
				"center_pass_0_walk.log", false );
		tests.addTest( "FT_center_pass_1_walk_debug",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/oddEven/scripts", "center_pass_1_walk_d.prf", 
				"./", "test_result",
				"center_pass_1_walk.log", false );
		tests.addTest( "FT_center_pass_1_walk_release",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/oddEven/scripts", "center_pass_1_walk.prf", 
				"./", "test_result",
				"center_pass_1_walk.log", false );
		tests.addTest( "FT_center_pass_1_walk_debug_hdw",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/oddEven/scripts", "center_pass_1_walk_hdw_d.prf", 
				"./", "test_result",
				"center_pass_1_walk.log", false );
		tests.addTest( "FT_center_pass_1_walk_release_hdw",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/oddEven/scripts", "center_pass_1_walk_hdw.prf", 
				"./", "test_result",
				"center_pass_1_walk.log", false );
		tests.addTest( "FT_walk_1_and_0_debug",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/oddEven/scripts", "walk_1_and_0_d.prf", 
				"./", "test_result",
				"walk_1_and_0.log", false );
		tests.addTest( "FT_walk_1_and_0_release",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/oddEven/scripts", "walk_1_and_0.prf", 
				"./", "test_result",
				"walk_1_and_0.log", false );
		tests.addTest( "FT_walk_1_and_0_debug_hdw",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/oddEven/scripts", "walk_1_and_0_hdw_d.prf", 
				"./", "test_result",
				"walk_1_and_0.log", false );
		tests.addTest( "FT_walk_1_and_0_release_hdw",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/oddEven/scripts", "walk_1_and_0_hdw.prf", 
				"./", "test_result",
				"walk_1_and_0.log", false );
		tests.addTest( "FT_walk_a_0_debug",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/oddEven/scripts", "walk_a_0_d.prf", 
				"./", "test_result",
				"walk_a_0.log", false );
		tests.addTest( "FT_walk_a_0_release",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/oddEven/scripts", "walk_a_0.prf", 
				"./", "test_result",
				"walk_a_0.log", false );
		tests.addTest( "FT_walk_a_0_debug_hdw",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/oddEven/scripts", "walk_a_0_hdw_d.prf", 
				"./", "test_result",
				"walk_a_0.log", false );
		tests.addTest( "FT_walk_a_0_release_hdw",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/oddEven/scripts", "walk_a_0_hdw.prf", 
				"./", "test_result",
				"walk_a_0.log", false );
		tests.addTest( "FT_walk_a_1_debug",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/oddEven/scripts", "walk_a_1_d.prf", 
				"./", "test_result",
				"walk_a_1.log", false );
		tests.addTest( "FT_walk_a_1_release",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/oddEven/scripts", "walk_a_1.prf", 
				"./", "test_result",
				"walk_a_1.log", false );
		tests.addTest( "FT_walk_a_1_debug_hdw",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/oddEven/scripts", "walk_a_1_hdw_d.prf", 
				"./", "test_result",
				"walk_a_1.log", false );
		tests.addTest( "FT_walk_a_1_release_hdw",	&UT_Test::IT_generic, IT_TOOL_PATH, IT_TOOL_NAME,
				"$DMD/../distribution/qa_tools/interfaceTesting/oddEven/scripts", "walk_a_1_hdw.prf", 
				"./", "test_result",
				"walk_a_1.log", false );
		//
		// add benchmark tests
		//
		tests.addTest( "SM_dsc_omni_debug", 			&UT_Test::SM_dsc_omni_debug );
		tests.addTest( "SM_dsc_omni_release", 			&UT_Test::SM_dsc_omni_release );
		tests.addTest( "SM_dsc_big_debug", 			&UT_Test::SM_dsc_big_debug );
		tests.addTest( "SM_dsc_big_release", 			&UT_Test::SM_dsc_big_release );
		tests.addTest( "SM_dsc_reallyBig_debug", 		&UT_Test::SM_dsc_reallyBig_debug );
		tests.addTest( "SM_dsc_reallyBig_release", 		&UT_Test::SM_dsc_reallyBig_release );
		tests.addTest( "SM_linker_debug", 			&UT_Test::SM_linker_debug );
		tests.addTest( "SM_linker_release", 			&UT_Test::SM_linker_release );
		tests.addTest( "SM_linker_reallyBig_debug", 		&UT_Test::SM_linker_reallyBig_debug );
		tests.addTest( "SM_linker_reallyBig_release", 		&UT_Test::SM_linker_reallyBig_release );
		
		//
		// interface Test tool tests
		//
		tests.addTest( "UT_ExecutionTable_debug", 	&UT_Test::UT_generic, ITT_PROG_DEBUG_BIN, 	"UT_ExecutionTable" );
		tests.addTest( "UT_ExecutionTable_release", 	&UT_Test::UT_generic, ITT_PROG_RELEASE_BIN, 	"UT_ExecutionTable" );
		tests.addTest( "UT_Log_debug", 			&UT_Test::UT_generic, ITT_PROG_DEBUG_BIN, 	"UT_Log" );
		tests.addTest( "UT_Log_release", 		&UT_Test::UT_generic, ITT_PROG_RELEASE_BIN, 	"UT_Log" );
		tests.addTest( "UT_ProfileReader_debug", 	&UT_Test::UT_generic, ITT_PROG_DEBUG_BIN, 	"UT_ProfileReader" );
		tests.addTest( "UT_ProfileReader_release", 	&UT_Test::UT_generic, ITT_PROG_RELEASE_BIN, 	"UT_ProfileReader" );
		tests.addTest( "UT_Program_debug", 		&UT_Test::UT_generic, ITT_PROG_DEBUG_BIN,	"UT_Program" );
		tests.addTest( "UT_Program_release", 		&UT_Test::UT_generic, ITT_PROG_RELEASE_BIN,	"UT_Program" );
		tests.addTest( "UT_StateTable_debug", 		&UT_Test::UT_generic, ITT_PROG_DEBUG_BIN,	"UT_StateTable" );
		tests.addTest( "UT_StateTable_release", 	&UT_Test::UT_generic, ITT_PROG_RELEASE_BIN,	"UT_StateTable" );
		tests.addTest( "UT_Execution_debug", 		&UT_Test::UT_generic, ITT_EXE_DEBUG_BIN,	"UT_Execution" );
		tests.addTest( "UT_Execution_release", 		&UT_Test::UT_generic, ITT_EXE_RELEASE_BIN,	"UT_Execution" );
		tests.addTest( "FT_Program_debug", 		&UT_Test::UT_generic, ITT_PROG_DEBUG_BIN, 	"FT_Program" );
		tests.addTest( "FT_Program_release", 		&UT_Test::UT_generic, ITT_PROG_RELEASE_BIN,	"FT_Program" );
		tests.addTest( "FT_No_Seg_debug", 		&UT_Test::UT_generic, ITT_EXE_DEBUG_BIN,	"FT_No_Seg" );
		tests.addTest( "FT_No_Seg_release", 		&UT_Test::UT_generic, ITT_EXE_RELEASE_BIN,	"FT_No_Seg" );

		//
		// core group functional tests
		//
		tests.addTest( "FT_vpm_dc", 			&UT_Test::FT_core, CORE_FT_DIR, "./FT_vpm_dc", "DoIt.csh" );
		tests.addTest( "FT_deepMemoryBurst_1k",		&UT_Test::FT_core, CORE_FT_DIR, "./FT_deepMemoryBurst", "DoIt.csh all 1k 0 0 0" );
		tests.addTest( "FT_deepMemoryBurst_8k",		&UT_Test::FT_core, CORE_FT_DIR, "./FT_deepMemoryBurst", "DoIt.csh all 8k 0 64 5" );
		tests.addTest( "FT_deepMemoryBurst_16k",	&UT_Test::FT_core, CORE_FT_DIR, "./FT_deepMemoryBurst", "DoIt.csh all 16k 128 128 2" );
		tests.addTest( "FT_deepMemoryBurst_128k",	&UT_Test::FT_core, CORE_FT_DIR, "./FT_deepMemoryBurst", "DoIt.csh all 128k 512 1024 5" );
		tests.addTest( "FT_deepMemoryBurst_8m",		&UT_Test::FT_core, CORE_FT_DIR, "./FT_deepMemoryBurst", "DoIt.csh all 8m 0 0 1" );
		tests.addTest( "FT_LFSR_DPIN96_1k",		&UT_Test::FT_core, CORE_FT_DIR, "./FT_LFSR_DPIN96", "DoIt.csh all 1k 100 200 10 0" );
		tests.addTest( "FT_LFSR_DPIN96_4k",		&UT_Test::FT_core, CORE_FT_DIR, "./FT_LFSR_DPIN96", "DoIt.csh all 4k 50 35 1 1" );
		tests.addTest( "FT_LFSR_DPIN96_16k",		&UT_Test::FT_core, CORE_FT_DIR, "./FT_LFSR_DPIN96", "DoIt.csh all 16k 100 500 10 1" );
		tests.addTest( "FT_PatMemApi",			&UT_Test::FT_core, CORE_FT_DIR, "./FT_PatMemApi", "FT_PatMemApi.csh" );
		tests.addTest( "FT_SeqApi",			&UT_Test::FT_core, CORE_FT_DIR, "./FT_SeqApi", "FT_SeqApi.csh" );
		//
		// diags
		//
		tests.addTest( "FD_Diags_DPIN96_Base_Reg",	&UT_Test::FD_field_diags, FD_PATH,	"diags r",	"diags_base_reg.log" );
		tests.addTest( "FD_Diags_DPIN96_PATE_Reg",	&UT_Test::FD_field_diags, FD_PATH,	"diags p",	"diags_pate_reg.log" );
		
		//
		// hook up the framework
		//
		TF_UserInterface interface( &tests );
		
		//
		// use the command line config file to run the tests
		//
		if( argv[ 1 ] == 0 || strcmp( "help", argv[ 1 ]) == 0 )
		{
			interface.showHelp();
		}
		else
		{
			interface.runTests( argv[ 1 ]);
		}
	}
	catch( EH_ErrorData& error )
	{
		error.handleError();
	}
	catch( ... )
	{
		EH_ErrorData error( "unhandled exception", __LINE__, __FILE__ );
		error.handleError();
	}

	return( 0 );
}
