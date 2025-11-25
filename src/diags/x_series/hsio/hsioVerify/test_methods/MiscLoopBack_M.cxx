//******************************************************************************
//
//  Module : MiscLoopBack_M.cxx
//  Purpose: Source file for MiscLoopBack_M
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "MiscLoopBack_M.hxx"
#include "MiscLoopBack_M.mid"
#include "HSIO_LBFuncTest.hxx"
#include "patLoadTestCases.hxx"


#include "LbSupport.h"

//------------------------------------------------------------------------------
tm_rslt MiscLoopBack_M::Execute( void )
{	tm_rslt result ;
	int failCount = 0 ;
	int noTestCount = 0 ;
	from_dcv_controller dcvData ;
	dcvData.type = DcvVerifyType; 
	dcvData.registry= localHsioRegistry_vrf ;
	//EV_Pgid pg(EV_Pgid::NameToPin("AllHsioPins")); 
	EV_Pgid pg(HsioPinGroup); 
	dcvData.PinG = & pg ;
	basicPatParams basicParams ;
	basicParams.bramStart = HsioBramStartAddr ;
	basicParams.bramSize = HsioBramInitSize ;
	basicParams.bramVal = HsioBramInitValue ;
	basicParams.sdramStart = HsioSdramStartAddr ;
	basicParams.sdramSize = HsioSdramInitSize ;
	basicParams.sdramVal = HsioSdramInitValue ;
	basicParams.debugOutput = HsioOutputDebugData  ;
	basicParams.memDepth = HsioScanMemDepth ;
	basicParams.overrideMemDepth = HsioScanMemDepOverride ;
	basicParams.overrideBuitInPatsFreq = HsioBuiltInFreqOverride ;
	basicParams.overrideNoClockFreq = HsioOverrideNoClkFreq ;
	basicParams.overridePrbsPLFreq = HsioOverridePrbsSeedFreq ;
	basicParams.lane2laneSeedIncr = HsioLaneToLaneSeedIncrement ;
	basicParams.StartScanFreq = HsioStartScanFreq ;
	basicParams.ScanStepFreq = HsioFreqStep ;
	basicParams.EndScanFreq = HsioEndScanFreq ;

	basicParams.HsioExperimentalFreqOvrd = HsioExperimentalFreqOvrd ; //flag
	basicParams.HsioExperimentalFreq = HsioExperimentalFreq; //freq

	basicParams.overrideSdramBusFreq =  HsioSdramBusOverrideFreq ;
	basicParams.SdramBusSeedFreq = HsioSdramBusSeedFreqOvrd ;
	basicParams.SdramBusCompFreq =  HsioSdramBusCompFreqOvrd ;
	basicParams.SdramBramComDepth = HsioSdramBramCpuCompareDepth ;
	basicParams.SdramBusIntoSdram = HsioSdramBusIntoSdram ;

	basicParams.perLaneOverride = HsioPerLaneFreqOvrd;
	basicParams.perLaneFrequency = HsioPerLaneFreq;
	
	dcvData.userStructTestToolParams = &basicParams ; 


	if (HsioBasicPatternLoad== TRUE ) {
		basicParams.enabledTest = _BasicPatTestCase_ ;
		dcvData.title="hsiox_vrf: Basic Pattern Loading"; 
		patLoadTestCases pat(&dcvData, pg, basicParams );
		result = DcvTask::convertStatus( pat.runDcvTask() ) ;
		if ( result == FAIL ) failCount += 1 ;
		if ( result == NO_TEST ) noTestCount += 1 ;
	}
	if ( HsioSdramLBScan == TRUE ) {
		basicParams.enabledTest = _SdramScanFreq_ ;
		dcvData.title="hsiox_vrf: PRBS31 Frequency Scan loop"; 
		patLoadTestCases pat(&dcvData, pg, basicParams );
		result = DcvTask::convertStatus( pat.runDcvTask() ) ;
		if ( result == FAIL ) failCount += 1 ;
		if ( result == NO_TEST ) noTestCount += 1 ;

	}
	if ( HsioBuiltInPatterns == TRUE ) {
		basicParams.enabledTest = _BuiltInPatterns_ ;
		dcvData.title="hsiox_vrf: Built In Patterns"; 
		patLoadTestCases pat(&dcvData, pg, basicParams );
		result = DcvTask::convertStatus( pat.runDcvTask() ) ;
		if ( result == FAIL ) failCount += 1 ;
		if ( result == NO_TEST ) noTestCount += 1 ;
	}

	if ( HsioNoClockRestart == TRUE ) {
		basicParams.enabledTest = _NoClockStart_ ;
		dcvData.title="hsiox_vrf: No Clock Restart"; 
		patLoadTestCases pat(&dcvData, pg, basicParams );
		result = DcvTask::convertStatus( pat.runDcvTask() ) ;
		if ( result == FAIL ) failCount += 1 ;
		if ( result == NO_TEST ) noTestCount += 1 ;
	}

	if ( HsioPrbsSeedPerLane == TRUE ) {
		basicParams.enabledTest = _PrbsSeedPerLane_ ;
		dcvData.title="hsiox_vrf: Prbs Seed Per Lane"; 
		patLoadTestCases pat(&dcvData, pg, basicParams );
		result = DcvTask::convertStatus( pat.runDcvTask() ) ;
		if ( result == FAIL ) failCount += 1 ;
		if ( result == NO_TEST ) noTestCount += 1 ;
	}

	if ( HsioSdramBus == TRUE ) {
		basicParams.enabledTest = _SdramBus_ ;
		dcvData.title="hsiox_vrf: Sdram Bus Char"; 
		patLoadTestCases pat(&dcvData, pg, basicParams );
		result = DcvTask::convertStatus( pat.runDcvTask() ) ;
		if ( result == FAIL ) failCount += 1 ;
		if ( result == NO_TEST ) noTestCount += 1 ;
	}

	if ( HsioPerLaneMatch == TRUE ) {
		basicParams.enabledTest = _perLaneMatch_ ;
		dcvData.title="hsiox_vrf: Per Lane Match Word"; 
		patLoadTestCases pat(&dcvData, pg, basicParams );
		result = DcvTask::convertStatus( pat.runDcvTask() ) ;
		if ( result == FAIL ) failCount += 1 ;
		if ( result == NO_TEST ) noTestCount += 1 ;
	}

	if ( HsioExperimental == TRUE ) {
		basicParams.enabledTest = _Experimental_ ;
		dcvData.title="hsiox_vrf: Experimantal Pattern File"; 
		patLoadTestCases pat(&dcvData, pg, basicParams );
		result = DcvTask::convertStatus( pat.runDcvTask() ) ;
		if ( result == FAIL ) failCount += 1 ;
		if ( result == NO_TEST ) noTestCount += 1 ;
	}

	if ( failCount ) return FAIL ;
	return( PASS ); 
} // MiscLoopBack_M::Execute */

//------------------------------------------------------------------------------
void MiscLoopBack_M::MakeReady( EVt_MethodStages  )
{
} // MiscLoopBack_M::MakeReady */

//------------------------------------------------------------------------------
void MiscLoopBack_M::StartUp( void )
{
} // MiscLoopBack_M::StartUp */

//------------------------------------------------------------------------------
boolean MiscLoopBack_M::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // MiscLoopBack_M::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue MiscLoopBack_M::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // MiscLoopBack_M::RTParamCheck */

//------------------------------------------------------------------------------
void MiscLoopBack_M::Reset( void )
{
} // MiscLoopBack_M::Reset */

//------------------------------------------------------------------------------
void MiscLoopBack_M::Release( void )
{
} // MiscLoopBack_M::Release */

//------------------------------------------------------------------------------
void MiscLoopBack_M::Help( void )
{
} // MiscLoopBack_M::Help */

//------------------------------------------------------------------------------
void MiscLoopBack_M::ProgramLoad( void )
{
	//	DcvLoadboardInterface::Initialize();
	// lbType = DcvLoadboardInterface::GetLoadboardType();

} // MiscLoopBack_M::ProgramLoad */

//------------------------------------------------------------------------------
void MiscLoopBack_M::ProgramUnLoad( void )
{
} // MiscLoopBack_M::ProgramUnLoad */

//------------------------------------------------------------------------------
void MiscLoopBack_M::ProcessStart( void )
{
} // MiscLoopBack_M::ProcessStart */

//------------------------------------------------------------------------------
void MiscLoopBack_M::ProcessEnd( void )
{
} // MiscLoopBack_M::ProcessEnd */

//------------------------------------------------------------------------------
void MiscLoopBack_M::ResetRecover( void )
{
} // MiscLoopBack_M::ResetRecover */

//------------------------------------------------------------------------------
const char* MiscLoopBack_M::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // MiscLoopBack_M::CompileDate */

