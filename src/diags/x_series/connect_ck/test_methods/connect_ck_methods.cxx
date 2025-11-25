//******************************************************************************
//
//  Module : connect_ck_methods.cxx
//  Purpose: Source file for connect_ck_methods
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "connect_ck_methods.hxx"
#include "connect_ck_methods.mid"

#include "Pca9501.cpp"
#include "Chicklet.cpp"
#include "LbSupport.cpp"
#include "DvmChannelCard.cpp"    
#include "SetDcvDlog.cpp" 
#include "TestExecApi.cpp"
#include <diagCriteria.hxx> 

#include "UilbDutSiteChecker.h" // For PerformInterconnects()

	bool g_disable_AWG       = false;
	bool g_disable_AWGHR     = false;
	bool g_disable_AWGHS     = false;
	bool g_disable_AWGHSB    = false;
	bool g_disable_CENTAURTB = false;
	bool g_disable_DCTM      = false;
	bool g_disable_DIG       = false;
	bool g_disable_DIGHR     = false;
	bool g_disable_DIGHS     = false;
	bool g_disable_DIGHSB    = false;
	bool g_disable_DPC       = false;
	bool g_disable_DSQ       = false;
    bool g_disable_DVMCHCD   = false;
	bool g_disable_FCS       = false;
	bool g_disable_HCOVI     = false;
	bool g_disable_HVDP      = false;
	bool g_disable_HVVI      = false;
	bool g_disable_OVI       = false;
	bool g_disable_PECFX     = false;
	bool g_disable_PECHD     = false;
	bool g_disable_PECHS     = false;
	bool g_disable_PECHV     = false;
	bool g_disable_PPVI      = false;
	bool g_disable_QFVI      = false;
	bool g_disable_QTMU      = false;
	bool g_disable_SBA       = false;
	bool g_disable_SSBA      = false;
	bool g_disable_TMBDFX    = false;
	bool g_disable_VI16      = false;
	bool g_disable_VI16B     = false;
    bool g_disable_HSIO      = false;

//------------------------------------------------------------------------------
tm_rslt connect_ck_methods::Execute( void )
{
	StiInstrumentConfig* testerConfig = StiIDriver::GetInstrumentConfig();
	LoadIDriversInTestProgram( *testerConfig, LoadBoardDriver, LoadBoxDriver);

	StiDeviceTestObject theTestExec;
	if (StiIDriver::IsEmulating()) {
		theTestExec.SetEmulating();
	} else {
		theTestExec.ResetEmulating();
	}
	InitializeSystem(&theTestExec);
	InitializeTest();

	// Copy the testtool parameters to globals, for IterateBySlot.cxx
	g_disable_AWG       = Disable_AWG;
	g_disable_AWGHR     = Disable_AWGHR;
	g_disable_AWGHS     = Disable_AWGHS;
	g_disable_AWGHSB    = Disable_AWGHSB;
	g_disable_CENTAURTB = Disable_CENTAURTB;
	g_disable_DCTM      = Disable_DCTM;
	g_disable_DIG       = Disable_DIG;
	g_disable_DIGHR     = Disable_DIGHR;
	g_disable_DIGHS     = Disable_DIGHS;
	g_disable_DIGHSB    = Disable_DIGHSB;
	g_disable_DPC       = Disable_DPC;
	g_disable_DSQ       = Disable_DSQ;
    g_disable_DVMCHCD   = Disable_DVMCHCD;
	g_disable_FCS       = Disable_FCS;
	g_disable_HCOVI     = Disable_HCOVI;
	g_disable_HVDP      = Disable_HVDP;
	g_disable_HVVI      = Disable_HVVI;
	g_disable_OVI       = Disable_OVI;
	g_disable_PECFX     = Disable_PECFX;
	g_disable_PECHD     = Disable_PECHD;
	g_disable_PECHS     = Disable_PECHS;
	g_disable_PECHV     = Disable_PECHV;
	g_disable_PPVI      = Disable_PPVI;
	g_disable_QFVI      = Disable_QFVI;
	g_disable_QTMU      = Disable_QTMU;
	g_disable_SBA       = Disable_SBA;
	g_disable_SSBA      = Disable_SSBA;
	g_disable_TMBDFX    = Disable_TMBDFX;
	g_disable_VI16      = Disable_VI16;
	g_disable_VI16B     = Disable_VI16B;
    g_disable_HSIO      = Disable_HSIO;

    // Enable DiagCriteria break point support
    DiagCriteria::bp_enableBreakPts(); 

    // DiagCriteria - BreakPointTestID and BreakOnPercentLimit entered in OpVars are not yet implemented
    DiagCriteria::bp_setBreakPtTestID(0);           // Set to break on testID
    DiagCriteria::bp_setBreakPtPercentLimit(0.0);   // This needs to be set to 0.0 in order to keep from unintentional breaking

	trumped_result tresult = PerformInterconnects(); 
	switch (tresult)
	{
		case Pass_result:
		// SPR 131242 - Skipped slots do not cause Halted status
		case Skipped_result:
			return PASS;        // Value = 0, Port 0

		case Fail_result:
		default:
			return FAIL;        // Value = 1, Port 1

		case Untested_result:
			return NO_TEST;     // Value = 6, Port 2
	}

    // Disable DiagCriteria break point support
    DiagCriteria::bp_disableBreakPts();

} // connect_ck_methods::Execute */

//------------------------------------------------------------------------------
void connect_ck_methods::MakeReady( EVt_MethodStages  )
{
} // connect_ck_methods::MakeReady */

//------------------------------------------------------------------------------
void connect_ck_methods::StartUp( void )
{
} // connect_ck_methods::StartUp */

//------------------------------------------------------------------------------
boolean connect_ck_methods::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // connect_ck_methods::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue connect_ck_methods::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // connect_ck_methods::RTParamCheck */

//------------------------------------------------------------------------------
void connect_ck_methods::Reset( void )
{
} // connect_ck_methods::Reset */

//------------------------------------------------------------------------------
void connect_ck_methods::Release( void )
{
} // connect_ck_methods::Release */

//------------------------------------------------------------------------------
void connect_ck_methods::Help( void )
{
} // connect_ck_methods::Help */

//------------------------------------------------------------------------------
void connect_ck_methods::ProgramLoad( void )
{
} // connect_ck_methods::ProgramLoad */

//------------------------------------------------------------------------------
void connect_ck_methods::ProgramUnLoad( void )
{
} // connect_ck_methods::ProgramUnLoad */

//------------------------------------------------------------------------------
void connect_ck_methods::ProcessStart( void )
{
} // connect_ck_methods::ProcessStart */

//------------------------------------------------------------------------------
void connect_ck_methods::ProcessEnd( void )
{
} // connect_ck_methods::ProcessEnd */

//------------------------------------------------------------------------------
void connect_ck_methods::ResetRecover( void )
{
} // connect_ck_methods::ResetRecover */

//------------------------------------------------------------------------------
const char* connect_ck_methods::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // connect_ck_methods::CompileDate */

