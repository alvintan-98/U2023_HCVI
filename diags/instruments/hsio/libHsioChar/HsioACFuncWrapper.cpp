#include "hsioRegistry_char.hxx"

#include "ACVfyBasicFunc.hxx"
#include "ACCharTransmitter.hxx"
#include "ACCharReceiver.hxx"

#include "UDSDiagSupport.h"  //For UDS Diag Support Lib

#include <memory>

using namespace std;

// ==========================================
// Begin code moved over from TM
// ==========================================
namespace 
{
	template<typename T>
	void LoadParam(T &paramValue, const char * ParamName, T default_value)
	{
		if (!DiagSupportLib::GetCharParameter(ParamName, paramValue))
		{
			paramValue = default_value;
		}
#ifdef _DEBUG_
		cout<< ParamName << "=" << paramValue << endl;
#endif
	}


	// specializations for EV_String and float
	void LoadParam(EV_String &paramValue, const char * ParamName, const char * default_value)
	{
		const char * tempVal;
		if (DiagSupportLib::GetCharParameter(ParamName, tempVal))
		{
			paramValue = tempVal;
		}
		else
		{
			paramValue = default_value;
		}
#ifdef _DEBUG_
		cout<< ParamName << "=" << paramValue << endl;
#endif
	}


	void LoadParam(float &paramValue, const char * ParamName, float default_value)
	{
		double tempVal;
		if (DiagSupportLib::GetCharParameter(ParamName, tempVal))
		{
			paramValue = tempVal;
		}
		else
		{
			paramValue = default_value;
		}
#ifdef _DEBUG_
		cout<< ParamName << "=" << paramValue << endl;
#endif
	}

	void ReadParams(CharOptions_struct& COpt)
	{
		LoadParam(COpt.patternName, "Pattern_name", "");
		LoadParam(COpt.patternTxName, "HsioTxPatName", "");
		LoadParam(COpt.patternRxName, "HsioRxPatName", "");
		LoadParam(COpt.patternDigitalName,"DigitalPatName", "Digital_Pattern");
		LoadParam(COpt.compmodeCompareOrAcquisition, "CompModeCompareOrAcquisition", 0);
		LoadParam(COpt.embeddedPatternIndex, "EmbeddedPatternIndex", 2);
		LoadParam(COpt.hsioSpecialBreakPoint, "HsioSpecialBreakPoint", -2); 
		LoadParam(COpt.eyeMaskPoint, "EyeMaskPoint", 6);
		LoadParam(COpt.mtdDivisor, "MtdDivisor", 1);
		LoadParam(COpt.userSelected_IPaddress, "UserSelected_IPaddress", "LCRY0409N11959");
		LoadParam(COpt.startVswing, "StartVSwing", 0.5f);
		LoadParam(COpt.endVswing, "EndVSwing", 1.5f);
		LoadParam(COpt.resolVswing , "ResolVSwing", 0.5f);
		LoadParam(COpt.startVod, "StartVod", 0);
		LoadParam(COpt.endVod, "EndVod", 0);
		LoadParam(COpt.resolVod, "ResolVod", 0.1f);
		LoadParam(COpt.fvTempTest, "FVTempTest", 1.0f);
		LoadParam(COpt.startPEFloat, "StartPEFloat", 0.99f);
		LoadParam(COpt.endPEFloat, "EndPEFloat", 0.99f);
		LoadParam(COpt.resolPEFloat, "ResolPEFloat", 0.1f);
		LoadParam(COpt.startPreEmp, "StartPreEmp", 0);
		LoadParam(COpt.endPreEmp, "EndPreEmp", 31);
		LoadParam(COpt.resolPreEmp, "ResolPreEmp", 1);
		LoadParam(COpt.startUI, "StartUI", 250e-12f);
		LoadParam(COpt.endUI, "EndUI", 1e-6f);
		LoadParam(COpt.resolUI, "ResolUI", 50e-12f);
		LoadParam(COpt.resolutionBandwidthSA, "ResolutionBandwidthSA", 3e+3f);
		LoadParam(COpt.startFrequency, "StartFrequency", 1e+9f);
		LoadParam(COpt.endFrequency, "EndFrequency", 6.4e+9f);
		LoadParam(COpt.resolFrequency, "ResolFrequency", 0.1e+9f);
		LoadParam(COpt.startPhaseOffset, "StartPhaseOffset", 0);
		LoadParam(COpt.endPhaseOffset, "EndPhaseOffset", 2048);
		LoadParam(COpt.resolPhaseOffset, "ResolPhaseOffset", 64);

		LoadParam(COpt.enableDCCouple, "EnableDCCouple", true);
		LoadParam(COpt.enablePreEmpChar, "EnablePreEmpChar", false);
		LoadParam(COpt.enableUISweep, "EnableUISweep",false);
		LoadParam(COpt.enableEyeMaskSweep, "EnableEyeMaskSweep", false);
		LoadParam(COpt.enableTemperatureTest, "EnableTemperatureTest", false);
		LoadParam(COpt.enableMTDTiming, "EnableMTDTiming", 0);
	}

	typedef map <std::string, int> nameTrans_type;
	
	void fillMap(const string & testType, nameTrans_type & nameTrans) 
	{
		//Build translation table of task names to enums
		if (testType == "basic")
		{
			nameTrans["hsiox_vrf:AC Embedded Track"]			= ACVfyBasicFunc::hsioEmbeddedTrackEnable;
			nameTrans["hsiox_vrf:AC Basic Function"]			= ACVfyBasicFunc::hsioBasicFuncEnable;
			nameTrans["hsiox_vrf:AC Thermal Full TxRx Ppmu"]	= ACVfyBasicFunc::hsioThermalFullTxRxPpmuEnable;
			nameTrans["hsiox_vrf:AC Embedded Pattern"]			= ACVfyBasicFunc::hsioEmbeddedPatternEnable ;
			nameTrans["hsiox_vrf:AC SubRateK285"]				= ACVfyBasicFunc::hsioSubRateK285Enable;
			nameTrans["hsiox_vrf:AC Negative Basic Function"]	= ACVfyBasicFunc::hsioNegativeBasicFuncEnable;
			nameTrans["hsiox_vrf:AC Multi-Time Domain"]			= ACVfyBasicFunc::hsioMultiTimeDomainEnable;
			nameTrans["hsiox_vrf:AC Eye Mask"]					= ACVfyBasicFunc::hsioEyeMaskEnable ;
			nameTrans["hsiox_vrf:AC Out Of Band"]				= ACVfyBasicFunc::hsioOutOfBandEnable;
			nameTrans["hsiox_char:DC Dynamic Vil"]				= ACVfyBasicFunc::hsioDynamicVilEnable;
			nameTrans["hsiox_char:DC Dynamic Vih"]				= ACVfyBasicFunc::hsioDynamicVihEnable;
		}
		else if (testType == "transmitter")
		{
			nameTrans["hsiox_char:AC Transmitter Noise"]					= ACCharTransmitter::hsioTransmitterNoisesEnable;
			nameTrans["hsiox_char:AC Transmitter Ref Clk"]					= ACCharTransmitter::hsioTransmitterNoisesRefClkEnable;
			nameTrans["hsiox_char:AC Transmitter Embedded Pattern Noise"]	= ACCharTransmitter::hsioTransmitterEmbeddedEnable;
			nameTrans["hsiox_char:AC Transmitter Embedded TxRx Loopback"]	= ACCharTransmitter::hsioTxRxLoopbackEmbeddedEnable; ;
			nameTrans["hsiox_char:AC Transmitter HKA LnBist Noise"]			= ACCharTransmitter::hsioTransmitterHKALnBistEnable;
			nameTrans["hsiox_char:AC Transmitter Jitter Injection Noise"]	= ACCharTransmitter::hsioTransmitterJitterInjectionEnable;
		}
		else if (testType == "receiver")
		{
			nameTrans["hsiox_char:AC Receiver Noise"]			= ACCharReceiver::hsioReceiverNoiseEnable;
			nameTrans["hsiox_char:AC Receiver Noise Eye Mask"]	= ACCharReceiver::hsioReceiverNoiseEyeMaskEnable;
			nameTrans["hsiox_char:AC RxToTx Loopback Noise"]	= ACCharReceiver::hsioRxToTxLoopbackEnable;
		}
	}
}

CCV_STATE HSIO_ACFunc_Common_Test(const string & testType)
{
	from_dcv_controller dcvData ;
	dcvData.type = DcvVerifyType; 
	dcvData.registry = localHsioRegistry_vrf ;

	CharOptions_struct COpt;
	ReadParams(COpt);

        int intPgid = DiagSupportLib::GetTaskTestPins() ;
        if ( intPgid == -1 )
        {
            cout << "DiagSupportLib::GetTaskTestPins() returns a -1 " << endl ;
            return CCV_NOT_RUN;
        }

        EV_Pgid pg;
        pg = ( EV_Pgid ) intPgid;
        XS_N_EVe_VerifyPinGroup(pg);
        tr_write_int(BPEST, pg, 0x3000, 0 );  //override dut_site_on being off

	const char *taskName;
	if (!DiagSupportLib::GetTaskParameter("DCV_TASK_NAME", taskName, "_NO_TASK_")){
		cout << "DiagSupportLib::GetTaskParameter() for DCV_TASK_NAME could not be found" << endl ;
		return CCV_NOT_RUN;  
	}


	dcvData.title = taskName;  //"hsiox_ck:BoardId, etc"; 
	nameTrans_type nameTrans;

	fillMap(testType, nameTrans);

	int taskSelect;
	nameTrans_type::const_iterator it = nameTrans.find(taskName);
	if (it != nameTrans.end())
	{
		taskSelect = it->second;
	}
	else
	{
		cout << taskName << " is not found in nameTrans table" << endl ;
		return CCV_NOT_RUN;
	}

	typedef unique_ptr<DcvTask> dcv_ptr_type;
	dcv_ptr_type dcv_ptr;

	if (testType == "basic")
	{
		dcv_ptr = dcv_ptr_type(new ACVfyBasicFunc( &dcvData, pg, COpt, (ACVfyBasicFunc::EnableTests)taskSelect));
	}
	else if (testType == "transmitter")
	{
		dcv_ptr = dcv_ptr_type(new ACCharTransmitter( &dcvData, pg, COpt, (ACCharTransmitter::EnableTransmitterTests)taskSelect));
	}
	else if (testType == "receiver")
	{
		dcv_ptr = dcv_ptr_type(new ACCharReceiver( &dcvData, pg, COpt, (ACCharReceiver::EnableReceiverTests)taskSelect));
	}

	return DcvTask::convertStatus(dcv_ptr->runDcvTask());
}
