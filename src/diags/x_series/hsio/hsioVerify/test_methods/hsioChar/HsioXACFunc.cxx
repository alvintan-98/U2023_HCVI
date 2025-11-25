//******************************************************************************
//
//  Module : HsioXACFunc.cxx
//  Purpose: Source file for HsioXACFunc
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "HsioXACFunc.hxx"
#include "HsioXACFunc.mid"

#include "dcvTask.hxx"
#include "hsioRegistry_char.hxx"
#include "diagTestUtils.hxx"

#include "Pca9501.cpp"          // Needed by Chicklet.cpp
#include "Chicklet.cpp"         // Needed by LbSupport.cpp
#include "LbSupport.cpp"        // For DcvLoadboardInterfac
#include "SetDcvDlog.cpp"       // For setDcvDlogPntrs()

#include "ACVfyBasicFunc.hxx"
#include "ACCharTransmitter.hxx"
#include "ACCharReceiver.hxx"
#include "charUtils.hxx"

    

//------------------------------------------------------------------------------
static void 
load_data_from_controller ( from_dcv_controller* data, DcvRoutineTypes type, string title, DiagRegistry* reg)
{
	data->title = title ;
	data->registry = reg ;
	data->type = type ;
}

tm_rslt HsioXACFunc::Execute( void )
{
    char title[256];
    int failFlag = 0;

    tm_rslt result;
    from_dcv_controller dcvData ;
    dcvData.type = DcvVerifyType;
    dcvData.registry = localHsioRegistry_vrf;
    dcvData.special_breakPoint = HsioSpecialBreakPoint ; //from_tool argument to bp_special

    // user variables
    EV_Pgid pg(HsioPinGroup);
    EV_Pgid pgtx(HsioTxPinGroup);
    EV_Pgid pgrx(HsioRxPinGroup);
    EV_Pgid pgdig(DigitalPinGroup);

    CharOptions_struct COpt;

    // Initialize
    COpt.testPins = pg;
    COpt.testTxPins = pgtx;
    COpt.testRxPins = pgrx;
    COpt.testDigitalPins = pgdig;
    COpt.patternName = Pattern_name;
    COpt.patternTxName = HsioTxPatName;
    COpt.patternRxName = HsioRxPatName;
    COpt.patternDigitalName = DigitalPatName;
    COpt.compmodeCompareOrAcquisition = CompModeCompareOrAcquisition;
    COpt.embeddedPatternIndex = EmbeddedPatternIndex;
    COpt.hsioSpecialBreakPoint = HsioSpecialBreakPoint;
    COpt.eyeMaskPoint = EyeMaskPoint;
    COpt.mtdDivisor = MtdDivisor;
    COpt.userSelected_IPaddress = UserSelected_IPaddress;
    COpt.startVswing = StartVSwing;
    COpt.endVswing = EndVSwing;
    COpt.resolVswing = ResolVSwing;
    COpt.startVod = StartVod;
    COpt.endVod = EndVod;
    COpt.resolVod = ResolVod;
    COpt.fvTempTest = FVTempTest;
    COpt.startPEFloat = StartPEFloat;
    COpt.endPEFloat = EndPEFloat;
    COpt.resolPEFloat = ResolPEFloat;
    COpt.startPreEmp = StartPreEmp;
    COpt.endPreEmp = EndPreEmp;
    COpt.resolPreEmp = ResolPreEmp;
    COpt.startUI = StartUI;
    COpt.endUI = EndUI;
    COpt.resolUI = ResolUI;
    COpt.resolutionBandwidthSA = ResolutionBandwidthSA;
    COpt.startFrequency = StartFrequency;
    COpt.endFrequency = EndFrequency;
    COpt.resolFrequency = ResolFrequency;
    COpt.startPhaseOffset = StartPhaseOffset;
    COpt.endPhaseOffset = EndPhaseOffset;
    COpt.resolPhaseOffset = ResolPhaseOffset;
    COpt.enableDCCouple = EnableDCCouple;
    COpt.enablePreEmpChar = EnablePreEmpChar;
    COpt.enableUISweep = EnableUISweep;
    COpt.enableEyeMaskSweep = EnableEyeMaskSweep;
    COpt.enableTemperatureTest = EnableTemperatureTest;
    COpt.enableMTDTiming = EnableMTDTiming;


    if ( HsioXACEmbeddedTrackEn == TRUE ) {
    	dcvData.title = "hsiox_vrf:AC Embedded Track";
	ACVfyBasicFunc acBasicFunc ( &dcvData,  COpt, ACVfyBasicFunc::hsioEmbeddedTrackEnable);
	result = DcvTask::convertStatus( acBasicFunc.runDcvTask() );

        if (result == FAIL) failFlag +=1;
    }

    if ( HsioXACBasicFuncEn == TRUE ) {
    	dcvData.title = "hsiox_vrf:AC Basic Function";
	ACVfyBasicFunc acBasicFunc ( &dcvData, COpt, ACVfyBasicFunc::hsioBasicFuncEnable);
	result = DcvTask::convertStatus( acBasicFunc.runDcvTask() );

        if (result == FAIL) failFlag +=1;
    }

    if ( HsioXACThermalFullTxRxPpmuEn == TRUE ) {
    	dcvData.title = "hsiox_vrf:AC Basic Function";
	ACVfyBasicFunc acBasicFunc ( &dcvData, COpt, ACVfyBasicFunc::hsioThermalFullTxRxPpmuEnable);
	result = DcvTask::convertStatus( acBasicFunc.runDcvTask() );

        if (result == FAIL) failFlag +=1;
    }

    if ( HsioXACEmbeddedPatternEn == TRUE ) {
    	dcvData.title = "hsiox_vrf:AC Embedded Pattern";
	ACVfyBasicFunc acBasicFunc ( &dcvData, COpt, ACVfyBasicFunc::hsioEmbeddedPatternEnable);
	result = DcvTask::convertStatus( acBasicFunc.runDcvTask() );

        if (result == FAIL) failFlag +=1;
    }

    if ( HsioXACSubRateK285En == TRUE ) {
    	dcvData.title = "hsiox_vrf:AC SubRateK285";
	ACVfyBasicFunc acBasicFunc ( &dcvData, COpt, ACVfyBasicFunc::hsioSubRateK285Enable);
	result = DcvTask::convertStatus( acBasicFunc.runDcvTask() );

        if (result == FAIL) failFlag +=1;
    }

    if ( HsioXACNegativeBasicFuncEn == TRUE ) {
    	dcvData.title = "hsiox_vrf:AC Negative Basic Function";
	ACVfyBasicFunc acBasicFunc ( &dcvData, COpt, ACVfyBasicFunc::hsioNegativeBasicFuncEnable);
	result = DcvTask::convertStatus( acBasicFunc.runDcvTask() );

        if (result == FAIL) failFlag +=1;
    }

    if ( HsioXACMultiTimeDomainEn == TRUE ) {
    	dcvData.title = "hsiox_vrf:AC Multi-Time Domain";
        EV_Pgid pg(EV_Pgid::NameToPin("AllHsioPins"));
        dcvData.PinG = & pg;
	ACVfyBasicFunc acBasicFunc ( &dcvData, COpt, ACVfyBasicFunc::hsioMultiTimeDomainEnable);
	result = DcvTask::convertStatus( acBasicFunc.runDcvTask() );

        if (result == FAIL) failFlag +=1;
    }

    if ( HsioXACEyeMaskTestEn == TRUE ) {
    	dcvData.title = "hsiox_vrf:AC Eye Mask";
	ACVfyBasicFunc acBasicFunc ( &dcvData, COpt, ACVfyBasicFunc::hsioEyeMaskEnable);
	result = DcvTask::convertStatus( acBasicFunc.runDcvTask() );

        if (result == FAIL) failFlag +=1;
    }

    if ( HsioXACSimpleOOBTestEn == TRUE ) {
    	dcvData.title = "hsiox_vrf:AC Out Of Band";
	ACVfyBasicFunc acBasicFunc ( &dcvData, COpt, ACVfyBasicFunc::hsioOutOfBandEnable);
	result = DcvTask::convertStatus( acBasicFunc.runDcvTask() );

        if (result == FAIL) failFlag +=1;
    }


    // DC Characterization
    if ( HsioXDCDynamicVilTestEn == TRUE ) {
    	dcvData.title = "hsiox_char:DC Dynamic Vil";
	ACVfyBasicFunc acBasicFunc ( &dcvData, COpt, ACVfyBasicFunc::hsioDynamicVilEnable);
	result = DcvTask::convertStatus( acBasicFunc.runDcvTask() );

        if (result == FAIL) failFlag +=1;
    }
    if ( HsioXDCDynamicVihTestEn == TRUE ) {
    	dcvData.title = "hsiox_char:DC Dynamic Vih";
	ACVfyBasicFunc acBasicFunc ( &dcvData, COpt, ACVfyBasicFunc::hsioDynamicVihEnable);
	result = DcvTask::convertStatus( acBasicFunc.runDcvTask() );

        if (result == FAIL) failFlag +=1;
    }

    // AC Characterization
    if ( HsioXACTransmitterTestEn == TRUE ) {
    	dcvData.title = "hsiox_char:AC Transmitter Noise";
	ACCharTransmitter acCharTransmitter ( &dcvData, COpt, ACCharTransmitter::hsioTransmitterNoisesEnable );
	result = DcvTask::convertStatus( acCharTransmitter.runDcvTask() );

        if (result == FAIL) failFlag +=1;
    }	
    if ( HsioXACRefClkSpursTestEn == TRUE ) {
    	dcvData.title = "hsiox_char:AC Transmitter Ref Clk";
	ACCharTransmitter acCharTransmitter ( &dcvData, COpt, ACCharTransmitter::hsioTransmitterNoisesRefClkEnable );
	result = DcvTask::convertStatus( acCharTransmitter.runDcvTask() );

        if (result == FAIL) failFlag +=1;
    }	
    if ( HsioXACTransmitterEmbeddedEn == TRUE ) {
    	dcvData.title = "hsiox_char:AC Transmitter Embedded Pattern Noise";
	ACCharTransmitter acCharTransmitter ( &dcvData, COpt, ACCharTransmitter::hsioTransmitterEmbeddedEnable );
	result = DcvTask::convertStatus( acCharTransmitter.runDcvTask() );

        if (result == FAIL) failFlag +=1;
    }	
    if ( HsioXACTxRxLoopbackEmbeddedEn == TRUE ) {
    	dcvData.title = "hsiox_char:AC Transmitter Embedded TxRx Loopback";
	ACCharTransmitter acCharTransmitter ( &dcvData, COpt, ACCharTransmitter::hsioTxRxLoopbackEmbeddedEnable );
	result = DcvTask::convertStatus( acCharTransmitter.runDcvTask() );

        if (result == FAIL) failFlag +=1;
    }	
    if ( HsioXACTransmitterHKALnBistEn == TRUE ) {
    	dcvData.title = "hsiox_char:AC Transmitter HKA LnBist Noise";
	ACCharTransmitter acCharTransmitter ( &dcvData, COpt, ACCharTransmitter::hsioTransmitterHKALnBistEnable );
	result = DcvTask::convertStatus( acCharTransmitter.runDcvTask() );

        if (result == FAIL) failFlag +=1;
    }	
    if ( HsioXACTransmitterJitterInjectionEn == TRUE ) {
    	dcvData.title = "hsiox_char:AC Transmitter Jitter Injection Noise";
	ACCharTransmitter acCharTransmitter ( &dcvData, COpt, ACCharTransmitter::hsioTransmitterJitterInjectionEnable );
	result = DcvTask::convertStatus( acCharTransmitter.runDcvTask() );

        if (result == FAIL) failFlag +=1;
    }	

    // Receiver
    if ( HsioXACReceiverTestEn == TRUE ) {
	dcvData.title = "hsiox_char:AC Receiver Noise";
	ACCharReceiver acCharReceiver ( &dcvData, COpt, ACCharReceiver::hsioReceiverNoiseEnable);
	result = DcvTask::convertStatus( acCharReceiver.runDcvTask() );

        if (result == FAIL) failFlag +=1;
    }
    if ( HsioXACReceiverEyeMaskTestEn == TRUE ) {
	dcvData.title = "hsiox_char:AC Receiver Noise";
	ACCharReceiver acCharReceiver ( &dcvData, COpt, ACCharReceiver::hsioReceiverNoiseEyeMaskEnable);
	result = DcvTask::convertStatus( acCharReceiver.runDcvTask() );

        if (result == FAIL) failFlag +=1;
    }
    if ( HsioXACLoopbackRxToTxTestEn == TRUE ) {
	dcvData.title = "hsiox_char:AC RxToTx Loopback Noise";
	ACCharReceiver acCharReceiver ( &dcvData, COpt, ACCharReceiver::hsioRxToTxLoopbackEnable );
	result = DcvTask::convertStatus( acCharReceiver.runDcvTask() );

        if (result == FAIL) failFlag +=1;
    }

    return((failFlag > 0)?FAIL:PASS); // default return.  Need to be replaced by programmer
} // HsioXACFunc::Execute */

//------------------------------------------------------------------------------
void HsioXACFunc::MakeReady( EVt_MethodStages  )
{
} // HsioXACFunc::MakeReady */

//------------------------------------------------------------------------------
void HsioXACFunc::StartUp( void )
{
} // HsioXACFunc::StartUp */

//------------------------------------------------------------------------------
boolean HsioXACFunc::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // HsioXACFunc::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue HsioXACFunc::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // HsioXACFunc::RTParamCheck */

//------------------------------------------------------------------------------
void HsioXACFunc::Reset( void )
{
} // HsioXACFunc::Reset */

//------------------------------------------------------------------------------
void HsioXACFunc::Release( void )
{
} // HsioXACFunc::Release */

//------------------------------------------------------------------------------
void HsioXACFunc::Help( void )
{
} // HsioXACFunc::Help */

//------------------------------------------------------------------------------
void HsioXACFunc::ProgramLoad( void )
{
} // HsioXACFunc::ProgramLoad */

//------------------------------------------------------------------------------
void HsioXACFunc::ProgramUnLoad( void )
{
} // HsioXACFunc::ProgramUnLoad */

//------------------------------------------------------------------------------
void HsioXACFunc::ProcessStart( void )
{
} // HsioXACFunc::ProcessStart */

//------------------------------------------------------------------------------
void HsioXACFunc::ProcessEnd( void )
{
} // HsioXACFunc::ProcessEnd */

//------------------------------------------------------------------------------
void HsioXACFunc::ResetRecover( void )
{
} // HsioXACFunc::ResetRecover */

//------------------------------------------------------------------------------
const char* HsioXACFunc::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // HsioXACFunc::CompileDate */

