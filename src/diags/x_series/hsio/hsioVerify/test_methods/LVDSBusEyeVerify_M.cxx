//******************************************************************************
//
//  Module : LVDSBusEyeVerify_M.cxx
//  Purpose: Source file for LVDSBusEyeVerify_M
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "LVDSBusEyeVerify_M.hxx"
#include "LVDSBusEyeVerify_M.mid"
#include "HSIO_LVDSBUSTest.hxx"
#include "HSIO_LVDSBUSVrf.hxx"
#include "hsioRegistry_vrf.hxx"

//------------------------------------------------------------------------------
tm_rslt LVDSBusEyeVerify_M::Execute( void )
{	tm_rslt result ;
	int failCount = 0 ;
	int noTestCount = 0 ;
	from_dcv_controller dcvData ;
	dcvData.type = DcvCheckType; 
	dcvData.registry= localHsioRegistry_vrf ;
	//EV_Pgid pg(EV_Pgid::NameToPin("AllHsioPins")); 
	EV_Pgid pg(HsioPinGroup); 
	dcvData.PinG = & pg ;
 

	/********************************************************************/
		if (HsioLVDSBusVrfEnable == TRUE ) {
			dcvData.title="hsiox_vrf:LVDSBus Vrf";
			LvdsSetups LvdsParamDbg(LVDS_DriveEn, LVDS_CompareEn, LVDS_FreqStart, LVDS_FreqStop, LVDS_FreqStep, LVDS_DebugFreqEn);
			//	LvdsSetups LvdsParamDbg(true, true, 0.0, 0.0, 0.0, false);
			HSIO_LVDSBUSVrf LVDSEyeVrf(&dcvData, pg, DataLogRaw, LvdsParamDbg);
			result = DcvTask::convertStatus( LVDSEyeVrf.runDcvTask() ) ;
			if ( result == FAIL ) failCount += 1 ;
			if ( result == NO_TEST ) noTestCount += 1 ;
		}
		
	/********************************************************************/
	if ( failCount ) return FAIL ;
	return( PASS ); 
} // LVDSBusEyeVerify_M::Execute */

//------------------------------------------------------------------------------
void LVDSBusEyeVerify_M::MakeReady( EVt_MethodStages  )
{
} // LVDSBusEyeVerify_M::MakeReady */

//------------------------------------------------------------------------------
void LVDSBusEyeVerify_M::StartUp( void )
{
} // LVDSBusEyeVerify_M::StartUp */

//------------------------------------------------------------------------------
boolean LVDSBusEyeVerify_M::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // LVDSBusEyeVerify_M::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue LVDSBusEyeVerify_M::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // LVDSBusEyeVerify_M::RTParamCheck */

//------------------------------------------------------------------------------
void LVDSBusEyeVerify_M::Reset( void )
{
} // LVDSBusEyeVerify_M::Reset */

//------------------------------------------------------------------------------
void LVDSBusEyeVerify_M::Release( void )
{
} // LVDSBusEyeVerify_M::Release */

//------------------------------------------------------------------------------
void LVDSBusEyeVerify_M::Help( void )
{
} // LVDSBusEyeVerify_M::Help */

//------------------------------------------------------------------------------
void LVDSBusEyeVerify_M::ProgramLoad( void )
{
} // LVDSBusEyeVerify_M::ProgramLoad */

//------------------------------------------------------------------------------
void LVDSBusEyeVerify_M::ProgramUnLoad( void )
{
} // LVDSBusEyeVerify_M::ProgramUnLoad */

//------------------------------------------------------------------------------
void LVDSBusEyeVerify_M::ProcessStart( void )
{
} // LVDSBusEyeVerify_M::ProcessStart */

//------------------------------------------------------------------------------
void LVDSBusEyeVerify_M::ProcessEnd( void )
{
} // LVDSBusEyeVerify_M::ProcessEnd */

//------------------------------------------------------------------------------
void LVDSBusEyeVerify_M::ResetRecover( void )
{
} // LVDSBusEyeVerify_M::ResetRecover */

//------------------------------------------------------------------------------
const char* LVDSBusEyeVerify_M::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // LVDSBusEyeVerify_M::CompileDate */

