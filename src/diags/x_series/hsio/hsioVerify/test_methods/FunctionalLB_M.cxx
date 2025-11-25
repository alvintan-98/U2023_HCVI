//******************************************************************************
//
//  Module : FunctionalLB_M.cxx
//  Purpose: Source file for FunctionalLB_M
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "FunctionalLB_M.hxx"
#include "FunctionalLB_M.mid"
#include "HSIO_LBFuncTest.hxx"
#include "HSIO_DrvRcvImpTest.hxx"
#include "HSIO_DcLBConnectTest.hxx"
#include "HSIO_RlyLeakTest.hxx"
#include "HSIO_LodiTempVer.hxx"

#include "LbSupport.h"

LB_TYPE lbType;
//------------------------------------------------------------------------------
tm_rslt FunctionalLB_M::Execute( void )
{	tm_rslt result ;
	int failCount = 0 ;
	int noTestCount = 0 ;
	from_dcv_controller dcvData ;
	dcvData.type = DcvCheckType; 
	dcvData.registry= localHsioRegistry_vrf ;
	//EV_Pgid pg(EV_Pgid::NameToPin("AllHsioPins")); 
	EV_Pgid pg(HsioPinGroup); 
	dcvData.PinG = & pg ;

	if (( HsioLbInstalledEnable == TRUE )||( HsioFVLB2LbInstalledEnable == TRUE ))  {
		DcvLoadboardInterface::Initialize();
	    lbType = DcvLoadboardInterface::GetLoadboardType();
	}

 	/********************************************************************/
	if ( HsioLbInstalledEnable == TRUE ) {
		if (EVt_CONNECTED_TO_TESTER == FALSE)  // if simulation
			return NO_TEST; // no loadBoard
		if (lbType == LB_NONE)
			return NO_TEST; //No loadBoard detected.

		return PASS; //a loadBoard is loaded.
	}

 	/********************************************************************/

	if ( HsioFVLB2LbInstalledEnable == TRUE ) {
		if ((lbType != LB_EX_FVLB2)&&(EVt_CONNECTED_TO_TESTER == TRUE)){
			char buff[128];	
			sprintf (buff," LB_EX_FVLB2 (974-1075) LoadBoard required.  Skipping the LoopBack Functional tests " );
			tester->DLogTestMessage(1, "\n#*#*#*#*#*#*#*#*#*#*#*#*#**#*#*#*#*#*#*#*#*#*#*#*#**#*#*#*#*#*#*#*#*#*#*#*#**#*#*#*#*");
			tester->DLogTestMessage(1, buff);
			tester->DLogTestMessage(1, "#*#*#*#*#*#*#*#*#*#*#*#*#**#*#*#*#*#*#*#*#*#*#*#*#**#*#*#*#*#*#*#*#*#*#*#*#**#*#*#*#*");
			return FAIL; //The LoadBoard detected is not correct .
		}
		return PASS; //The correct loadBoard is loaded.
	}

	/********************************************************************/
	if (HsioDcLBConnectVrfEnable== TRUE ) {
		dcvData.title="hsiox_vrf: DC LoopBack Connection";
		HSIO_DcLBConnectTest DcLbConDiag(&dcvData, pg, DataLogRaw);
		result = DcvTask::convertStatus( DcLbConDiag.runDcvTask() ) ;
		if ( result == FAIL ) failCount += 1 ;
		if ( result == NO_TEST ) noTestCount += 1 ;	
	}

	/********************************************************************/
	if (HsioDriverReceiverEnable== TRUE ) {
		dcvData.title="hsiox_vrf: Driver Receiver Impedance"; 
		HSIO_DrvRcvImpTest drvRcvZDiag(&dcvData, pg, DataLogRaw);
		result = DcvTask::convertStatus( drvRcvZDiag.runDcvTask() ) ;
		if ( result == FAIL ) failCount += 1 ;
		if ( result == NO_TEST ) noTestCount += 1 ;
	}

	/********************************************************************/
		if (HsioRlyLeakEnable== TRUE ) {
			dcvData.title="hsiox_vrf: Relay Leakage"; 
		HSIO_RlyLeakTest rlyLeakDiag(&dcvData, pg, DataLogRaw);
		result = DcvTask::convertStatus( rlyLeakDiag.runDcvTask() ) ;
		if ( result == FAIL ) failCount += 1 ;
		if ( result == NO_TEST ) noTestCount += 1 ;
	
	   	}

	/********************************************************************/
	if (HsioForceAcqVrfEnable == TRUE ) {
		dcvData.title="hsiox_vrf:ForceAcquire"; 
		HSIO_LBFuncTest LBFuncDiag(&dcvData, pg, DataLogRaw, HSIO_LBFuncTest::_HsioForceAcquireChkEnable_, HsioForceAcq_Tgl_K28_5Enable, HsioForceAcq_PRBS7Enable);
		result = DcvTask::convertStatus( LBFuncDiag.runDcvTask() ) ;
		if ( result == FAIL ) failCount += 1 ;
		if ( result == NO_TEST ) noTestCount += 1 ;
	   	}
	
	/********************************************************************/
	if (HsioLodiHeatsinkEnable == TRUE ) {
		dcvData.title="hsiox_vrf:LodiHeatSink"; 
                dcvData.PinG = &pg;
                HsioLodiTempVerTest LodiTemp (dcvData);
		result = DcvTask::convertStatus( LodiTemp.runDcvTask() ) ;
		if ( result == FAIL ) failCount += 1 ;
		if ( result == NO_TEST ) noTestCount += 1 ;
	   	}
	
	/********************************************************************/
	// not needed for now..
	/*	if (HsioPatternAttrVrfEnable == TRUE ) {
		dcvData.title="hsiox_vrf:Pattern Attributes"; 
		HSIO_LBFuncTest LBFuncDiag(&dcvData, pg, DataLogRaw, HSIO_LBFuncTest::_HsioPatternAttributeChkEnable_, HsioForceAcq_Tgl_K28_5Enable, HsioForceAcq_PRBS7Enable);
		result = DcvTask::convertStatus( LBFuncDiag.runDcvTask() ) ;
		if ( result == FAIL ) failCount += 1 ;
		if ( result == NO_TEST ) noTestCount += 1 ;
	   	}
	*/
	/********************************************************************/

	if ( failCount ) return FAIL ;
	return( PASS ); 
} // FunctionalLB_M::Execute */

//------------------------------------------------------------------------------
void FunctionalLB_M::MakeReady( EVt_MethodStages  )
{
	//SetCalMethod();
} // FunctionalLB_M::MakeReady */

//------------------------------------------------------------------------------
void FunctionalLB_M::StartUp( void )
{
} // FunctionalLB_M::StartUp */

//------------------------------------------------------------------------------
boolean FunctionalLB_M::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // FunctionalLB_M::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue FunctionalLB_M::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // FunctionalLB_M::RTParamCheck */

//------------------------------------------------------------------------------
void FunctionalLB_M::Reset( void )
{
} // FunctionalLB_M::Reset */

//------------------------------------------------------------------------------
void FunctionalLB_M::Release( void )
{
} // FunctionalLB_M::Release */

//------------------------------------------------------------------------------
void FunctionalLB_M::Help( void )
{
} // FunctionalLB_M::Help */

//------------------------------------------------------------------------------
void FunctionalLB_M::ProgramLoad( void )
{
	//	DcvLoadboardInterface::Initialize();
	// lbType = DcvLoadboardInterface::GetLoadboardType();

} // FunctionalLB_M::ProgramLoad */

//------------------------------------------------------------------------------
void FunctionalLB_M::ProgramUnLoad( void )
{
} // FunctionalLB_M::ProgramUnLoad */

//------------------------------------------------------------------------------
void FunctionalLB_M::ProcessStart( void )
{
} // FunctionalLB_M::ProcessStart */

//------------------------------------------------------------------------------
void FunctionalLB_M::ProcessEnd( void )
{
} // FunctionalLB_M::ProcessEnd */

//------------------------------------------------------------------------------
void FunctionalLB_M::ResetRecover( void )
{
} // FunctionalLB_M::ResetRecover */

//------------------------------------------------------------------------------
const char* FunctionalLB_M::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // FunctionalLB_M::CompileDate */

