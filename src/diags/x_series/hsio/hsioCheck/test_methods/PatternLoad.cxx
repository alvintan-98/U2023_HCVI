//******************************************************************************
//
//  Module : PatternLoad.cxx
//  Purpose: Source file for PatternLoad
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "dcvTask.hxx"
#include "hsioRegistry_ck.hxx"
#include "PatternLoad.hxx"
#include "PatternLoad.mid"
#include "HSIO_diagPatternLdr.hxx"
#include "HsioDcvPattern.hxx"
#include "etic/EVe_SerdesConnect.hxx"
#include "etic/EVe_SerdesLevels.hxx"
#include "etic/EVe_SerdesVoltagePpmu.hxx"
#include "patLoadTestCases.hxx"


void
clearBram(uInt bramDepth)
{
	EV_Pgid AllPins(EV_Pgid::NameToPin("AllHsioPins")) ;
	HsioPinGroupFilter LanesFMT004(AllPins, 2); //8 per board
	tr_write_int(STXBRIX, LanesFMT004.DlogGroup(), 0, 0 ) ;
	tr_write_int(SRXBRIX, LanesFMT004.DlogGroup(), 0, 0 ) ;
	for ( int i = 0 ; i < bramDepth ; i++ ){
		tr_write_int(STXBRD, LanesFMT004.DlogGroup(), 0xa, 0 ) ;
		tr_write_int(SRXBRD, LanesFMT004.DlogGroup(), 0x5, 0 ) ;
	}

}

void
clearSram(uInt sramDepth)
{
	EV_Pgid AllPins(EV_Pgid::NameToPin("AllHsioPins")) ;
	HsioPinGroupFilter LanesFMT004(AllPins, 2); //8 per board
	evPinIterator sdramLanes(LanesFMT004.DlogGroup());
	sdramLanes.Start();
	for ( EV_Pgid lane = sdramLanes.Next(); !sdramLanes.Done(); lane = sdramLanes.Next() ) {
		tr_write_int(SSDRIX, lane, 0, 0 ) ;
		for ( int i = 0 ; i < sramDepth/2 ; i++ )
			tr_write_int(SSDRDA, lane, 0, 0 ) ;
	}
}
//------------------------------------------------------------------------------
tm_rslt PatternLoad::Execute( void )
{	
	tm_rslt result ;
	from_dcv_controller dcvData ;
	//this is a sample dcv pattern loading test method.
	// uInt bramDepth = 0 ;
	// uInt sramDepth = 0 ;
	HsioDcvPattern pat ;
	double value = 0 ;
	dcvData.type = DcvCheckType; 
	dcvData.registry= localHsioRegistry_ck ;
	//EV_Pgid pg(EV_Pgid::NameToPin("AllHsioPins"));
	EV_Pgid pg(HsioPinGroup); 
	dcvData.PinG = & pg ;
	EV_Pgid AllPins(EV_Pgid::NameToPin("AllHsioPins")) ;
	dcvData.title="hsiox_ck:basicPatLoadTestCase";


	// char* bramLengthS = getenv("DCV_HSIO_CLEAR_BRAM") ;
	// if ( bramLengthS != NULL && 1 == sscanf(bramLengthS,"%d", &bramDepth ) )
	if ( BramClear > 0  ) 
		clearBram(BramClear);
	// char* sramLengthS = getenv("DCV_HSIO_CLEAR_SRAM") ;
	// if ( sramLengthS != NULL && 1 == sscanf(sramLengthS,"%d", &sramDepth ) )
	if ( SdramClear > 0 ) 
		clearSram(SdramClear);
	// if ( getenv("DCV_HSIO_ENABLE_PAT_LOAD") == NULL ) return PASS ;
	if ( BasicPatTestCase == false ) return PASS ;
	if ( false == pat.dcvPatLoad("HsioPattern.pat") ) {
		return FAIL ;
	}
 	serdes_voltage_ppmu(	AllPins,	// const EV_Pgid &pin_def,
							value,		// const ev_multi_float &value,
							0,			//tr_float_t v_range,
							0,			//tr_float_t i_range,
							TR_NO_FLOAT,  // clamp lo
							TR_NO_FLOAT,  // clamp hi
							REMOVE,       // disconnect ppmu
							0.1         // delay .1 S
                    );
	serdes_connect_pins( 	AllPins,	// const EV_Pgid &pin_def,
                     		EV_SERDES_DCL,   // dc couple
                     		0.001);
	serdes_levels(		AllPins,	// const EV_Pgid &pin_def,
							0.0,		// tr_float_t vil,
							1.5,		// tr_float_t vih,
							TR_NO_FLOAT,// tr_float_t vob	,
							TR_NO_FLOAT,// tr_float_t vcom,
							0,			// tr_float_t emphasis,
							0.0,		// tr_float_t vod,
							.75,		// tr_float_t vref,
							0			// tr_float_t equalization,
                 );
	if ( false == pat.dcvPatLaunch(false /* bool block */, 0 /* uInt timeoutMsi */) ) {
		return FAIL ;
	}
	//======================================
	//IF THERE IS A NEED TO REUSE 'pat' OBJECT TO LOAD YET ANOTHER PATTERN dcvPatReload(fname2nd)
	//HAS TO BE CALLED
	//====================================
	return( PASS ); 
} // PatternLoad::Execute */

//------------------------------------------------------------------------------
void PatternLoad::MakeReady( EVt_MethodStages  )
{
} // PatternLoad::MakeReady */

//------------------------------------------------------------------------------
void PatternLoad::StartUp( void )
{
} // PatternLoad::StartUp */

//------------------------------------------------------------------------------
boolean PatternLoad::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // PatternLoad::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue PatternLoad::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // PatternLoad::RTParamCheck */

//------------------------------------------------------------------------------
void PatternLoad::Reset( void )
{
} // PatternLoad::Reset */

//------------------------------------------------------------------------------
void PatternLoad::Release( void )
{
} // PatternLoad::Release */

//------------------------------------------------------------------------------
void PatternLoad::Help( void )
{
} // PatternLoad::Help */

//------------------------------------------------------------------------------
void PatternLoad::ProgramLoad( void )
{
} // PatternLoad::ProgramLoad */

//------------------------------------------------------------------------------
void PatternLoad::ProgramUnLoad( void )
{
} // PatternLoad::ProgramUnLoad */

//------------------------------------------------------------------------------
void PatternLoad::ProcessStart( void )
{
} // PatternLoad::ProcessStart */

//------------------------------------------------------------------------------
void PatternLoad::ProcessEnd( void )
{
} // PatternLoad::ProcessEnd */

//------------------------------------------------------------------------------
void PatternLoad::ResetRecover( void )
{
} // PatternLoad::ResetRecover */

//------------------------------------------------------------------------------
const char* PatternLoad::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // PatternLoad::CompileDate */

