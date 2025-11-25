//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// dctm_read.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2012-07-09 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// unison
#include "UnisonDiagnosticDrivers.h"
#include <UTLConnectionManager.h>

// DCTMIDRV
#include "dctm_properties.h"

// IDrivers
#include "Dctm/Dctm.h"

#include <vector>
#include <utility>

#include "PhxXAdapterUtils.h"
#include "config/rack_hp34401/DMMGlobals.h"
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// EXTERNAL REFERENCES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// idriver object
extern Dctm* DCTMIDRV;

extern UTL_PROPERTY_MANAGER* SystemPropertyManager;
extern UTL_PROPERTY_MANAGER *dmmPM;

#define AC_RES_COUNT		88
#define DC_RES_COUNT		80

// global info object (data independent of channel)
iDctm idctm;

typedef std::vector< std::pair<int, int> > InstancesCont_t;
typedef InstancesCont_t::const_iterator InstancesContConstIter_t;

bool Check_Instance(const InstancesCont_t &instCont, int iInst, int iStep = 2)
{
	InstancesContConstIter_t it = instCont.begin();
	InstancesContConstIter_t endIt = instCont.end();
	for (; it != endIt; ++it)
	{
		int iCurInst = it->first;
		while (iCurInst <= it->second)
		{
			if (iInst == iCurInst)
				return true;
			iCurInst += iStep;
		}
	}
	return false;
}

namespace {
    PinM const getDctmMeter()
    {
        LTXC::Core::Resource systemDmm(PhxXAdapterUtils::isPhoenixSystem() ? LTXC::SYSTEM_METER_NAME : "DCTM_METER");
        if (systemDmm.empty())
            COSMOS_THROW(LTXC::Cosmos::RuntimeError, "No system meter detected", "Please properly connect the System meter (data bus and calbus connectors)");
        utl_PinSRec const &pinsrec(utl_PinSRec::Lookup(systemDmm.getFirstResourceItem()));
        return UTL_GetPinMFromPgid(pinsrec.GetPgid());
    }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// READ METHODS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_ABUS_CONNECT_QUERY
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DCTM_PR_ABUS_CONNECT_QUERY::Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT& value)
{
	// no tester type found (when no user_config)
	if (DCTMDRV->NoTester())
		return;
	// Set AD and DC instances.
	InstancesCont_t AC_UTL_ABUS_1_Cont;
	InstancesCont_t AC_UTL_ABUS_2_Cont;
	InstancesCont_t AC_UTL_ABUS_3_Cont;
	InstancesCont_t AC_UTL_ABUS_4_Cont;

	InstancesCont_t DC_UTL_ABUS_1_Cont;
	InstancesCont_t DC_UTL_ABUS_2_Cont;
	InstancesCont_t DC_UTL_ABUS_3_Cont;
	InstancesCont_t DC_UTL_ABUS_4_Cont;

	AC_UTL_ABUS_1_Cont.push_back( std::make_pair( 0, 8 ) );
	AC_UTL_ABUS_1_Cont.push_back( std::make_pair( 11, 21 ) );
	AC_UTL_ABUS_1_Cont.push_back( std::make_pair( 22, 30 ) );
	AC_UTL_ABUS_1_Cont.push_back( std::make_pair( 33, 43 ) );

	AC_UTL_ABUS_2_Cont.push_back( std::make_pair( 1, 9 ) );
	AC_UTL_ABUS_2_Cont.push_back( std::make_pair( 10, 20 ) );
	AC_UTL_ABUS_2_Cont.push_back( std::make_pair( 23, 31 ) );
	AC_UTL_ABUS_2_Cont.push_back( std::make_pair( 32, 42 ) );

	AC_UTL_ABUS_3_Cont.push_back( std::make_pair( 44, 52 ) );
	AC_UTL_ABUS_3_Cont.push_back( std::make_pair( 55, 65 ) );
	AC_UTL_ABUS_3_Cont.push_back( std::make_pair( 66, 74 ) );
	AC_UTL_ABUS_3_Cont.push_back( std::make_pair( 77, 87 ) );

	AC_UTL_ABUS_4_Cont.push_back( std::make_pair( 45, 53 ) );
	AC_UTL_ABUS_4_Cont.push_back( std::make_pair( 54, 64 ) );
	AC_UTL_ABUS_4_Cont.push_back( std::make_pair( 67, 75 ) );
	AC_UTL_ABUS_4_Cont.push_back( std::make_pair( 76, 86 ) );

	DC_UTL_ABUS_1_Cont.push_back( std::make_pair( 0, 8 ) );
	DC_UTL_ABUS_1_Cont.push_back( std::make_pair( 11, 19 ) );
	DC_UTL_ABUS_1_Cont.push_back( std::make_pair( 20, 28 ) );
	DC_UTL_ABUS_1_Cont.push_back( std::make_pair( 31, 39 ) );

	DC_UTL_ABUS_2_Cont.push_back( std::make_pair( 1, 9 ) );
	DC_UTL_ABUS_2_Cont.push_back( std::make_pair( 10, 18 ) );
	DC_UTL_ABUS_2_Cont.push_back( std::make_pair( 21, 29 ) );
	DC_UTL_ABUS_2_Cont.push_back( std::make_pair( 30, 38 ) );

	DC_UTL_ABUS_3_Cont.push_back( std::make_pair( 40, 48 ) );
	DC_UTL_ABUS_3_Cont.push_back( std::make_pair( 51, 59 ) );
	DC_UTL_ABUS_3_Cont.push_back( std::make_pair( 60, 68 ) );
	DC_UTL_ABUS_3_Cont.push_back( std::make_pair( 71, 79 ) );

	DC_UTL_ABUS_4_Cont.push_back( std::make_pair( 41, 49 ) );
	DC_UTL_ABUS_4_Cont.push_back( std::make_pair( 50, 58 ) );
	DC_UTL_ABUS_4_Cont.push_back( std::make_pair( 61, 69 ) );
	DC_UTL_ABUS_4_Cont.push_back( std::make_pair( 70, 78 ) );

	// get reference to struct
	UTL_ABUS_CONNECT_QUERY_STRUCT& st = (UTL_ABUS_CONNECT_QUERY_STRUCT&)value;

	// ac or dc
	DCTMFunction->IsAC(pins);

	// loop pins
	for (utl_IPinMLIter ipin = pins.Begin() ; !ipin.End() ; ipin++)
	{
		// get pin info
		int instance;
		if (DCTMDRV->IsPHX())
			instance = mapToDctmInstance(ipin);
		else
			instance = dctmIndexer->GetPinInstance( *ipin );
		SITE site = (*ipin).GetSite();
		int pin_index = (*ipin).GetPinIndex();
		UINT channel = mapToDctmBoardChannel(ipin);
		UINT slot = (*ipin).GetBoardSlot();

		// define abus connection 
		UTL_ABUS_LINE abus = (UTL_ABUS_LINE)0;

		if (DCTMDRV->IsPHX())
		{
			int iResCount;
			InstancesCont_t UTL_ABUS_1_Cont;
			InstancesCont_t UTL_ABUS_2_Cont;
			InstancesCont_t UTL_ABUS_3_Cont;
			InstancesCont_t UTL_ABUS_4_Cont;
			if (DCTMFunction->IsAC())
			{
				iResCount = AC_RES_COUNT;
				UTL_ABUS_1_Cont = AC_UTL_ABUS_1_Cont;
				UTL_ABUS_2_Cont = AC_UTL_ABUS_2_Cont;
				UTL_ABUS_3_Cont = AC_UTL_ABUS_3_Cont;
				UTL_ABUS_4_Cont = AC_UTL_ABUS_4_Cont;
			}
			else
			{
				iResCount = DC_RES_COUNT;
				UTL_ABUS_1_Cont = DC_UTL_ABUS_1_Cont;
				UTL_ABUS_2_Cont = DC_UTL_ABUS_2_Cont;
				UTL_ABUS_3_Cont = DC_UTL_ABUS_3_Cont;
				UTL_ABUS_4_Cont = DC_UTL_ABUS_4_Cont;
			}
			// dut or instrument paths
			if (st.Path == SYS_PATH_INSTRUMENT || st.Path == SYS_PATH_DUT)
			{
				// single ended
				if (st.Mode == SYS_DSP_MODE_SE)
				{
					if( Check_Instance( UTL_ABUS_1_Cont, instance % iResCount ) )
						abus = UTL_ABUS_1;
					else if( Check_Instance( UTL_ABUS_2_Cont, instance % iResCount ) )
						abus = UTL_ABUS_2;
					else if( Check_Instance( UTL_ABUS_3_Cont, instance % iResCount ) )
						abus = UTL_ABUS_3;
					else if( Check_Instance( UTL_ABUS_4_Cont, instance % iResCount ) )
						abus = UTL_ABUS_4;
				}

				// diff, pseudo diff or single ended shorted
				else if (st.Mode == SYS_DSP_MODE_DIFF || st.Mode == SYS_DSP_MODE_PSEUDO_DIFF || st.Mode == SYS_DSP_MODE_SE_SHORTED)
				{
					abus = (UTL_ABUS_LINE)(((instance % iResCount) < (iResCount / 2)) ? UTL_ABUS_12 : UTL_ABUS_34);
				}

				// invalid mode
				else
				{
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid ABUS Connect Mode Specified", NO_SITES, UTL_VOID, __FILE__, __LINE__);
					UTL_ABUS_1_Cont.clear();
					UTL_ABUS_2_Cont.clear();
					UTL_ABUS_3_Cont.clear();
					UTL_ABUS_4_Cont.clear();
					AC_UTL_ABUS_1_Cont.clear();
					AC_UTL_ABUS_2_Cont.clear();
					AC_UTL_ABUS_3_Cont.clear();
					AC_UTL_ABUS_4_Cont.clear();
					DC_UTL_ABUS_1_Cont.clear();
					DC_UTL_ABUS_2_Cont.clear();
					DC_UTL_ABUS_3_Cont.clear();
					DC_UTL_ABUS_4_Cont.clear();
					return;
				}
			}
			// invalid path
			else
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid ABUS Connect Path Specified",  NO_SITES, UTL_VOID, __FILE__, __LINE__);
				UTL_ABUS_1_Cont.clear();
				UTL_ABUS_2_Cont.clear();
				UTL_ABUS_3_Cont.clear();
				UTL_ABUS_4_Cont.clear();
				AC_UTL_ABUS_1_Cont.clear();
				AC_UTL_ABUS_2_Cont.clear();
				AC_UTL_ABUS_3_Cont.clear();
				AC_UTL_ABUS_4_Cont.clear();
				DC_UTL_ABUS_1_Cont.clear();
				DC_UTL_ABUS_2_Cont.clear();
				DC_UTL_ABUS_3_Cont.clear();
				DC_UTL_ABUS_4_Cont.clear();
				return;
			}

			UTL_ABUS_1_Cont.clear();
			UTL_ABUS_2_Cont.clear();
			UTL_ABUS_3_Cont.clear();
			UTL_ABUS_4_Cont.clear();
		}
		else
		{
			// dut or instrument paths
			if (st.Path == SYS_PATH_INSTRUMENT || st.Path == SYS_PATH_DUT)
			{
				// single ended
				if (st.Mode == SYS_DSP_MODE_SE)
				{
					UTL_ABUS_LINE abus_line[] = { UTL_ABUS_1, UTL_ABUS_2, UTL_ABUS_2, UTL_ABUS_1, UTL_ABUS_1, UTL_ABUS_2, UTL_ABUS_2, UTL_ABUS_1,
													UTL_ABUS_3, UTL_ABUS_4, UTL_ABUS_4, UTL_ABUS_3, UTL_ABUS_3, UTL_ABUS_4, UTL_ABUS_4, UTL_ABUS_3 };
					abus = abus_line[instance % 16];
				}

				// diff, pseudo diff or single ended shorted
				else if (st.Mode == SYS_DSP_MODE_DIFF || st.Mode == SYS_DSP_MODE_PSEUDO_DIFF || st.Mode == SYS_DSP_MODE_SE_SHORTED)
					abus = (UTL_ABUS_LINE)(instance % 16 < 8 ? UTL_ABUS_12 : UTL_ABUS_34);

				// invalid mode
				else
				{
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid ABUS Connect Mode Specified", NO_SITES, UTL_VOID, __FILE__, __LINE__);
					AC_UTL_ABUS_1_Cont.clear();
					AC_UTL_ABUS_2_Cont.clear();
					AC_UTL_ABUS_3_Cont.clear();
					AC_UTL_ABUS_4_Cont.clear();
					DC_UTL_ABUS_1_Cont.clear();
					DC_UTL_ABUS_2_Cont.clear();
					DC_UTL_ABUS_3_Cont.clear();
					DC_UTL_ABUS_4_Cont.clear();
					return;
				}
			}

			// invalid path
			else
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid ABUS Connect Path Specified",  NO_SITES, UTL_VOID, __FILE__, __LINE__);
				AC_UTL_ABUS_1_Cont.clear();
				AC_UTL_ABUS_2_Cont.clear();
				AC_UTL_ABUS_3_Cont.clear();
				AC_UTL_ABUS_4_Cont.clear();
				DC_UTL_ABUS_1_Cont.clear();
				DC_UTL_ABUS_2_Cont.clear();
				DC_UTL_ABUS_3_Cont.clear();
				DC_UTL_ABUS_4_Cont.clear();
				return;
			}
		}

		// fill structure
		st.ConnectionNum[site][pin_index] = 1;
		st.ConnectionID[site][pin_index][0] = ++m_connection_id;
		st.ConnectionPoints[site][pin_index][0] = abus;
	}

	AC_UTL_ABUS_1_Cont.clear();
	AC_UTL_ABUS_2_Cont.clear();
	AC_UTL_ABUS_3_Cont.clear();
	AC_UTL_ABUS_4_Cont.clear();
	DC_UTL_ABUS_1_Cont.clear();
	DC_UTL_ABUS_2_Cont.clear();
	DC_UTL_ABUS_3_Cont.clear();
	DC_UTL_ABUS_4_Cont.clear();
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_CLOCK_PHASE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DCTM_PR_CLOCK_PHASE::Read(const utl_IPinML& pins, FloatM1D& phase)
{
	// read phase from driver
	utl_IPinMLIter ipin;
	utl_IRWFloatM1DIter iphase(phase, ipin);
	for (ipin = pins.Begin() ; !ipin.End() ; ipin++)
		if (DCTMIDRV->GetACSrcInitialPhase ((*ipin).GetBoardSlot(), mapToDctmBoardChannel(ipin), &(*iphase)) != STISTATUS_OK)
			return;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_CONFIGURATION
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DCTM_PR_CONFIGURATION::Read(const utl_IPinML& pins, DSPConfigM1D& config)
{
	// call function based version
	DCTMFunction->IsAC(pins) ? DCTMConfigurationAC->Get(pins, config) : DCTMConfigurationDC->Get(pins, config);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_CONNECT_MODE_ABUS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DCTM_PR_CONNECT_MODE_ABUS::Read(const utl_IPinML& pins, DSPConnectModeM1D& mode)
{
	// call function based version
	DCTMFunction->IsAC(pins) ? DCTMConnectModeABUSAC->Get(pins, mode) : DCTMConnectModeABUSDC->Get(pins, mode);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_CONNECT_MODE_DUT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DCTM_PR_CONNECT_MODE_DUT::Read(const utl_IPinML& pins, DSPConnectModeM1D& mode)
{
	// call function based version
	DCTMFunction->IsAC(pins) ? DCTMConnectModeDUTAC->Get(pins, mode) : DCTMConnectModeDUTDC->Get(pins, mode);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_CONNECT_MODE_DUT_ABUS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DCTM_PR_CONNECT_MODE_DUT_ABUS::Read(const utl_IPinML& pins, DSPConnectModeM1D& mode)
{
	// call function based version
	DCTMFunction->IsAC(pins) ? DCTMConnectModeDUTABUSAC->Get(pins, mode) : DCTMConnectModeDUTABUSDC->Get(pins, mode);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_CONNECT_MODE_LOOPBACK
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DCTM_PR_CONNECT_MODE_LOOPBACK::Read(const utl_IPinML& pins, DSPConnectModeM1D& mode)
{
	// call function based version
	DCTMFunction->IsAC(pins) ? DCTMConnectModeLoopbackAC->Get(pins, mode) : DCTMConnectModeLoopbackDC->Get(pins, mode);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_CONNECT_STATE_ABUS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DCTM_PR_CONNECT_STATE_ABUS::Read(const utl_IPinML& pins, ConnectStateM1D& mode)
{
	// call function based version
	DCTMFunction->IsAC(pins) ? DCTMConnectStateABUSAC->Get(pins, mode) : DCTMConnectStateABUSDC->Get(pins, mode);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_CONNECT_STATE_DUT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DCTM_PR_CONNECT_STATE_DUT::Read(const utl_IPinML& pins, ConnectStateM1D& mode)
{
	// call function based version
	DCTMFunction->IsAC(pins) ? DCTMConnectStateDUTAC->Get(pins, mode) : DCTMConnectStateDUTDC->Get(pins, mode);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_CONNECT_STATE_DUT_ABUS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DCTM_PR_CONNECT_STATE_DUT_ABUS::Read(const utl_IPinML& pins, ConnectStateM1D& mode)
{
	// call function based version
	DCTMFunction->IsAC(pins) ? DCTMConnectStateDUTABUSAC->Get(pins, mode) : DCTMConnectStateDUTABUSDC->Get(pins, mode);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_CONNECT_STATE_LOOPBACK
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DCTM_PR_CONNECT_STATE_LOOPBACK::Read(const utl_IPinML& pins, ConnectStateM1D& mode)
{
	// call function based version
	DCTMFunction->IsAC(pins) ? DCTMConnectStateLoopbackAC->Get(pins, mode) : DCTMConnectStateLoopbackDC->Get(pins, mode);
}

#if 0
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_CONNECT_DZ
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DCTM_PR_CONNECT_DZ::Read(const utl_IPinML& pins, DSPConnectDZModeM1D& mode)
{
	// call function based version
	DCTMFunction->IsAC(pins) ? DCTMConnectDzAC->Get(pins, mode) : DCTMConnectDzDC->Get(pins, mode);
}
#endif

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_EXECUTE_DC_SRC_CAL
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DCTM_PR_EXECUTE_DC_SRC_CAL::MeterConfig(const PinM& Dmm_Pin, double voltage, bool doReset, double nplc, int displayDigits)
{
	char cmdStr[1024];

	//Do reset
	if(doReset){
		dmmPM->WriteProperty(DMM_PR_INITIALIZE, Dmm_Pin, 0);

		dmmPM->WriteProperty(DMM_PR_STRING, PinML(Dmm_Pin), StringM1D(1, "RESET\n"));


		// PRESET NORM is optimized for remote operation
		dmmPM->WriteProperty(DMM_PR_STRING, PinML(Dmm_Pin), StringM1D(1, "PRESET NORM\n"));

		// INBUF ON is optimized for remote operation
		dmmPM->WriteProperty(DMM_PR_STRING, PinML(Dmm_Pin), StringM1D(1, "INBUF ON\n"));

		// enable EOI (End Or Identify) function
		// required - the HP3458A is not responsive to read commands without this
		dmmPM->WriteProperty(DMM_PR_STRING, PinML(Dmm_Pin), StringM1D(1, "END ALWAYS\n"));

		// not required, but insures that minimal numeric information is sent
		// the alternative is ALPHA which sends longer messages which must be parsed
		dmmPM->WriteProperty(DMM_PR_STRING, PinML(Dmm_Pin), StringM1D(1, "QFORMAT NORM\n"));

		// set up single trgger with no read buffer
		// note: SYN refers to synchronized - this will trigger on a read
		dmmPM->WriteProperty(DMM_PR_STRING, PinML(Dmm_Pin), StringM1D(1, "TARM AUTO; TRIG SYN; NRDGS 1, AUTO\n"));
	}

	DMM.SetMeasureMode(Dmm_Pin, DMM_MODE_MEASURE_V);
	//Set Range
	dmmPM->WriteProperty(DMM_PR_MEASURE_RANGE, PinML(Dmm_Pin), FloatM1D(1, voltage));
	//Set NPLC
	dmmPM->WriteProperty(DMM_PR_NPLC, PinML(Dmm_Pin), DMM_NPLC_STRUCT(DMM_MODE_MEASURE_V, nplc));
	//Set NDIG

	sprintf(cmdStr, "NDIG %d\n", displayDigits);
	dmmPM->WriteProperty(DMM_PR_STRING, PinML(Dmm_Pin), StringM1D(1, cmdStr));
}

bool UTL_DCTM_PR_EXECUTE_DC_SRC_CAL::Execute(unsigned int slot, unsigned int channel, bool calibration)
{
	// check for calibration
	if (!((DctmBoard*)GetTestHeadBoard(slot, TH_SLOT_DCTM))->GetCalibration()){
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unable to retrieve calibration", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
		return false;
	}

	// set user cal factors to nominal and reload them to fpga
	if (calibration)
		for (DCTM_DSRC_DIFF_MODE diff = DCTM_DSRC_DIFF_MODE_PSEUDO ; diff <= DCTM_DSRC_DIFF_MODE_FULL ; ++diff)
			for (DCTM_DSRC_RANGE range = DCTM_DSRC_RANGE_1_375V ; range <= DCTM_DSRC_RANGE_11V ; ++range)
			{
				((DctmBoard*)GetTestHeadBoard(slot, TH_SLOT_DCTM))->GetCalibration()->SetDCSrcGainUser(channel, diff, range, 1.0);
				DctmLoadDCSrcGainFactor(slot, channel, diff, range);
				((DctmBoard*)GetTestHeadBoard(slot, TH_SLOT_DCTM))->GetCalibration()->SetDCSrcOffsetUser(channel, diff, range, 0.0);
				DctmLoadDCSrcOffsetFactor(slot, channel, diff, range);
			}

	// setup channel
	DctmSetDCSrcOffsetToGround(slot, channel);

	unsigned int thctl_slot = (slot < 32) ? 30 : 62;
        PinM Dmm_Pin = getDctmMeter();
	if(!Dmm_Pin.Valid())
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, " Unable to talk to HP3458", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
		return false;
	}

	//DMM.Initialize(Dmm_Pin);
	dmmPM->WriteProperty(DMM_PR_INITIALIZE, Dmm_Pin, 0);

	// connect source to meter
	if(!PhxXAdapterUtils::isPhoenixSystem()){
		DctmConnectDC(slot, channel, DCTM_DC_CONN_RELAY_HPMH_DSHS | DCTM_DC_CONN_RELAY_HPML_DSLS | DCTM_DC_CONN_RELAY_BRD_CAL_HPMH | DCTM_DC_CONN_RELAY_BRD_CAL_HPML | 
				DCTM_DC_CONN_RELAY_BRD_3458A_FH | DCTM_DC_CONN_RELAY_BRD_3458A_FL);
	}else {
		//Connect DVM
		PhxXAdapterUtils::controlDVMRelays(slot,
				true,//force_hi,
				false,//sense_hi,
				true,//force_low,
				false,//sense_low,
				false);

		DctmConnectDC(slot, channel, DCTM_DC_CONN_RELAY_HPMH_DSHS | DCTM_DC_CONN_RELAY_HPML_DSLS | DCTM_DC_CONN_RELAY_BRD_CAL_HPMH | DCTM_DC_CONN_RELAY_BRD_CAL_HPML);
		PhxXAdapterUtils::controlXAdapterCalRelays(slot,
				false, // force_hi
				true, // sense_hi
				false, // force_low
				true, // sense_low
				false // guard_hi
				);
		SystemPropertyManager->WriteProperty(SYSTEM_PR_DCV_RELAY_CONTROL, SYSTEM_DCV_RELAY_STRUCT(thctl_slot, static_cast<std::string>("O_BHS_DHF_N"), true));// K41
		SystemPropertyManager->WriteProperty(SYSTEM_PR_DCV_RELAY_CONTROL, SYSTEM_DCV_RELAY_STRUCT(thctl_slot, static_cast<std::string>("O_BLS_DLF_N"), true));// K44
	}

	// perform cal for both diff and pseudo diff modes and all ranges
	for (DCTM_DSRC_DIFF_MODE diff = DCTM_DSRC_DIFF_MODE_PSEUDO ; diff <= DCTM_DSRC_DIFF_MODE_FULL ; ++diff)
		for (DCTM_DSRC_RANGE range = DCTM_DSRC_RANGE_1_375V ; range <= DCTM_DSRC_RANGE_11V ; ++range)
		{
			// setup diff mode and range
			DctmSetDCSrcDiffMode(slot, channel, diff);
			DctmSetDCSrcRange(slot, channel, idctm.GetDCSrcRangeVoltage(range));

			// measure -fs, 0, +fs, 0, -fs, ...
			unsigned short avg_num = 16;
			double msr_offset = 0.0;
			double msr_gain[2] = { 0.0, 0.0 };
			double voltage = -idctm.GetDCSrcRangeVoltage(range);
			for (unsigned short avg = 1 ; avg <= avg_num ; avg++)
			{
				// set source to -fs/+fs depending on direction
				DctmSetDCSrcOutput(slot, channel, voltage);
				// configure meter and perform measurement (for gain)
				MeterConfig(Dmm_Pin, diff == DCTM_DSRC_DIFF_MODE_FULL && range == DCTM_DSRC_RANGE_11V ? 100.0 : 10.0,  false, 1.0, 8);
				WaitWithSlotWrite(10000, slot);
				FloatM1D resultM1D(1, 0.0);
				FloatM1D simValueM1D(1, 0.0);

				dmmPM->ReadProperty(DMM_PR_READ_MEASURE,static_cast<const PinML>(Dmm_Pin), resultM1D, simValueM1D);
				double measure = resultM1D[UTL_SiteInfo::GetFirstActiveSite()][0];
				msr_gain[voltage < 0.0 ? 0 : 1] += measure;

				// invert voltage for opposite direction
				voltage *= -1.0;

				// set source to 0V
				DctmSetDCSrcOutput(slot, channel, 0.0);

				// configure meter and perform measurement (for gain)
				MeterConfig(Dmm_Pin, 0.1, true, 1.0, 8);
				WaitWithSlotWrite(10000, slot);
				dmmPM->ReadProperty(DMM_PR_READ_MEASURE,static_cast<const PinML>(Dmm_Pin), resultM1D, simValueM1D);
				measure = resultM1D[UTL_SiteInfo::GetFirstActiveSite()][0];
				msr_offset += measure;
			}

			// calculate and save the offset and gain cal factors
			double gain = (msr_gain[1] - msr_gain[0]) / (avg_num / 2.0) / ((diff == DCTM_DSRC_DIFF_MODE_PSEUDO ? 2.0 : 4.0) * fabs(voltage));
			((DctmBoard*)GetTestHeadBoard(slot, TH_SLOT_DCTM))->GetCalibration()->SetDCSrcGainUser(channel, diff, range, gain);

			// calculate and save the offset and gain cal factors
			double offset = msr_offset / avg_num / (diff == DCTM_DSRC_DIFF_MODE_PSEUDO ? 1.0 : 2.0);
			((DctmBoard*)GetTestHeadBoard(slot, TH_SLOT_DCTM))->GetCalibration()->SetDCSrcOffsetUser(channel, diff, range, offset);
		}
	// define limits for gain and offset
	double gain_limit[2][DCTM_DSRC_DIFF_MODE_NUM][DCTM_DSRC_RANGE_NUM] =   { { { 80e-6,  80e-6,  80e-6,  80e-6 }, { 80e-6,  80e-6,  80e-6,  80e-6 } }, 
		{ { 30e-6,  30e-6,  20e-6,  25e-6 }, { 30e-6,  30e-6,  20e-6,  45e-6 } } };
	double offset_limit[2][DCTM_DSRC_DIFF_MODE_NUM][DCTM_DSRC_RANGE_NUM] = { { { 30e-6,  50e-6, 100e-6, 190e-6 }, { 57e-6, 100e-6, 195e-6, 390e-6 } }, 
		{ { 10e-6,  15e-6,  25e-6,  50e-6 }, { 15e-6,  25e-6,  50e-6, 100e-6 } } };
	unsigned short spec = (calibration ? 0 : 1);

	// check all factors before applying them
	bool ok = true;
	for (DCTM_DSRC_DIFF_MODE diff = DCTM_DSRC_DIFF_MODE_PSEUDO ; diff <= DCTM_DSRC_DIFF_MODE_FULL ; ++diff)
		for (DCTM_DSRC_RANGE range = DCTM_DSRC_RANGE_1_375V ; range <= DCTM_DSRC_RANGE_11V ; ++range)
		{
			// check gain
			double gain = ((DctmBoard*)GetTestHeadBoard(slot, TH_SLOT_DCTM))->GetCalibration()->GetDCSrcGainUser(channel, diff, range);
			if (gain < (1.0 - gain_limit[spec][diff][range]) || gain > (1.0 + gain_limit[spec][diff][range]))
			{
				// mark it as failed
				ok = false;
			}
			// check offset
			double offset = ((DctmBoard*)GetTestHeadBoard(slot, TH_SLOT_DCTM))->GetCalibration()->GetDCSrcOffsetUser(channel, diff, range);
			if (offset < -offset_limit[spec][diff][range] || offset > offset_limit[spec][diff][range])
			{
				// mark it as failed
				ok = false;
			}
		}
	
	// if ok, apply cal factors, otherwise put them back to nominals
	if (!ok)
		for (DCTM_DSRC_DIFF_MODE diff = DCTM_DSRC_DIFF_MODE_PSEUDO ; diff <= DCTM_DSRC_DIFF_MODE_FULL ; ++diff)
			for (DCTM_DSRC_RANGE range = DCTM_DSRC_RANGE_1_375V ; range <= DCTM_DSRC_RANGE_11V ; ++range)
			{
				((DctmBoard*)GetTestHeadBoard(slot, TH_SLOT_DCTM))->GetCalibration()->SetDCSrcGainUser(channel, diff, range, 1.0);
				((DctmBoard*)GetTestHeadBoard(slot, TH_SLOT_DCTM))->GetCalibration()->SetDCSrcOffsetUser(channel, diff, range, 0.0);
			}
	else if (calibration)
		for (DCTM_DSRC_DIFF_MODE diff = DCTM_DSRC_DIFF_MODE_PSEUDO ; diff <= DCTM_DSRC_DIFF_MODE_FULL ; ++diff)
			for (DCTM_DSRC_RANGE range = DCTM_DSRC_RANGE_1_375V ; range <= DCTM_DSRC_RANGE_11V ; ++range)
			{
				DctmLoadDCSrcGainFactor(slot, channel, diff, range);
				DctmLoadDCSrcOffsetFactor(slot, channel, diff, range);
			}
	// disconnect source from meter
	if(!PhxXAdapterUtils::isPhoenixSystem()){
		DctmDisconnectDC(slot, channel, DCTM_DC_CONN_RELAY_HPMH_DSHS | DCTM_DC_CONN_RELAY_HPML_DSLS | DCTM_DC_CONN_RELAY_BRD_CAL_HPMH | DCTM_DC_CONN_RELAY_BRD_CAL_HPML | 
				DCTM_DC_CONN_RELAY_BRD_3458A_FH | DCTM_DC_CONN_RELAY_BRD_3458A_FL);
	} else {
		DctmDisconnectDC(slot, channel, DCTM_DC_CONN_RELAY_HPMH_DSHS | DCTM_DC_CONN_RELAY_HPML_DSLS | DCTM_DC_CONN_RELAY_BRD_CAL_HPMH | DCTM_DC_CONN_RELAY_BRD_CAL_HPML );
		PhxXAdapterUtils::controlXAdapterCalRelays(slot,
				false, // force_hi
				false, // sense_hi
				false, // force_low
				false, // sense_low
				false // guard_hi
				);
		SystemPropertyManager->WriteProperty(SYSTEM_PR_DCV_RELAY_CONTROL, SYSTEM_DCV_RELAY_STRUCT(thctl_slot, static_cast<std::string>("O_BHS_DHF_N"), false));// K41
		SystemPropertyManager->WriteProperty(SYSTEM_PR_DCV_RELAY_CONTROL, SYSTEM_DCV_RELAY_STRUCT(thctl_slot, static_cast<std::string>("O_BLS_DLF_N"), false));// K44
		PhxXAdapterUtils::controlXAdapterCalRelays(slot,false);
		PhxXAdapterUtils::controlDVMRelays(slot,false);
	}

	// return status based on cal results
	return ok ? STISTATUS_OK : STISTATUS_WARNING;
}

void UTL_DCTM_PR_EXECUTE_DC_SRC_CAL::Read(const utl_IPinML& pins, BoolM1D& result)
{
	// ac or dc
	DCTMFunction->IsAC(pins);

	// loop pins
	utl_IPinMLIter ipin;
	utl_IRWBoolM1DIter iresult(result, ipin);
	for (ipin = pins.Begin() ; !ipin.End() ; ipin++)
	{
		// check for DC src pins only
		if (!DCTMFunction->IsDCSrc(CONVERT_INSTANCE(*ipin)))
		{
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "DC source pin required for calibartion", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
			return; 
		}

		// calibrate, verify and update result
		*iresult = (Execute((*ipin).GetBoardSlot(), (*ipin).GetBoardChannel(), true) == STISTATUS_OK);
		if (*iresult)
			*iresult = (Execute((*ipin).GetBoardSlot(), (*ipin).GetBoardChannel(), false) == STISTATUS_OK);
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_MEASURE_INVERT_FLAG_VALUE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DCTM_PR_MEASURE_INVERT_FLAG_VALUE::Read(const utl_IPinML& pins, BoolM1D& invert)
{
	// loop pins
	for (utl_IPinMLIter ipin = pins.Begin() ; !ipin.End() ; ipin++)
	{
		// check for msr pins
		if (!DCTMFunction->IsMsr(CONVERT_INSTANCE(*ipin)))
		{
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid source pin for measure only API", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
			return; 
		}

		// save result
		invert[(*ipin).GetSite()][(*ipin).GetPinIndex()] = false;
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_OFFSET
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DCTM_PR_OFFSET::Read(const utl_IPinML& pins, FloatM1D& offset)
{
	// call function based version
	DCTMFunction->IsAC(pins) ? DCTMOffsetAC->Get(pins, offset) : DCTMOffsetDC->Get(pins, offset);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_OFFSET_MODE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DCTM_PR_OFFSET_MODE::Read(const utl_IPinML& pins, DSPOffsetModeM1D& mode)
{
	// call function based version
	DCTMFunction->IsAC(pins) ? DCTMOffsetModeAC->Get(pins, mode) : DCTMOffsetModeDC->Get(pins, mode);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_OVERRANGE_FLAG
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DCTM_PR_OVERRANGE_FLAG::Read(const utl_IPinML& pins, BoolM1D& overrange)
{
	// ac or dc
	DCTMFunction->IsAC(pins);
	// loop pins
	bool overrangeStatus = false;
	for (utl_IPinMLIter ipin = pins.Begin() ; !ipin.End() ; ipin++)
	{
		int instance = CONVERT_INSTANCE(*ipin);

		// check for DC src pins
		if ( DCTMFunction->IsDCSrc( instance ) )
		{
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid API for a DC source pin", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
			return; 
		}
		// check for AC src pins
		if ( DCTMFunction->IsACSrc( instance ) )
		{
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid API for an AC source pin", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
			return; 
		}

		// read overrange flag
		if ( DCTMFunction->IsACMsr( instance ) )
		{
			if (DCTMIDRV->GetStatus((*ipin).GetBoardSlot(), (*ipin).GetBoardChannel(), DCTM_FLAG_AMSR_OVER_RANGE, &overrangeStatus) != STISTATUS_OK)
			return;
		}
		else if ( DCTMFunction->IsDCMsr( instance ) )
		{
			int inst = dctmIndexer->GetPinInstance( *ipin );
			int mode = 0;
			if(PhxXAdapterUtils::isPhoenixSystem())
				mode = DCTMOverrangeModeDC->GetCache( inst );
			else 	
				mode = DCTMOverrangeMode->GetCache( inst );
			if (DCTMIDRV->GetDCMsrOverrangeStatus((*ipin).GetBoardSlot(), (*ipin).GetBoardChannel(), mode, &overrangeStatus) != STISTATUS_OK)
				return;
		}

		// save result
		overrange[(*ipin).GetSite()][(*ipin).GetPinIndex()] = overrangeStatus;
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_SAMPLE_CLOCK_SOURCE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DCTM_PR_SAMPLE_CLOCK_SOURCE::Read(const utl_IPinML& pins, DSPClockSourceM1D& mode)
{
	// call function based version
	DCTMFunction->IsAC(pins) ? DCTMSampleClockSourceAC->Get(pins, mode) : DCTMSampleClockSourceDC->Get(pins, mode);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_SAMPLE_RATE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DCTM_PR_SAMPLE_RATE::Read(const utl_IPinML& pins, FloatM1D& sample_rate)
{
	// ac or dc
	DCTMFunction->IsAC(pins);

	// no tester type found (when no user_config)
	if (DCTMDRV->NoTester())
		return;
	utl_IPinMLIter ipin;
	utl_IRWFloatM1DIter isample_rate (sample_rate, ipin);
	for (ipin = pins.Begin() ; !ipin.End() ; ipin++)
	{
		// get pin info
		int instance = dctmIndexer->GetPinInstance( *ipin );
		int instanceCheck = CONVERT_INSTANCE(*ipin);

		// return sample rate
		if (DCTMFunction->IsACSrc(instanceCheck))
			*isample_rate = 192e3;
		else if (DCTMFunction->IsDCSrc(instanceCheck))
			*isample_rate = 980e3;
		else if (DCTMFunction->IsDCMsr(instanceCheck))
			*isample_rate = 1e6;
		else if (DCTMSampleClockSourceAC->GetCache(instance) == DSP_CLOCK_AWG)
			*isample_rate = 192e3;
		else
		{
				*isample_rate = (DCTMFunction->IsAC()) ? DCTMSampleRateAC->GetCache(instance) : DCTMSampleRateDC->GetCache(instance);
		}
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_SELECTED_PATTERN_NAME
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DCTM_PR_SELECTED_PATTERN_NAME::Read(const utl_IPinML& pins, StringM1D& name)
{
	// call function based version
	//DCTMFunction->IsAC(pins) ? DCTMSelectedPatternNameAC->Get(pins, name) : DCTMSelectedPatternNameDC->Get(pins, name);

  // no tester type found (when no user_config)
	if (DCTMDRV->NoTester())
		return;

	// ac or dc
	if (DCTMFunction->IsAC(pins)) // check for AC SRC channel
  {
    // loop pins
    for (utl_IPinMLIter ipin = pins.Begin(utl_IPinML::Remove); !ipin.End(); ipin++)
    {
      // pin info
      int instance = dctmIndexer->GetPinInstance( *ipin );
      int instanceCheck = CONVERT_INSTANCE(*ipin);
      SITE site = (*ipin).GetSite();
      int pin_index = (*ipin).GetPinIndex();
  
      const char *pin_Name = UTL_GetPinName(*ipin);
      UTL::StringS res_Name = (*ipin).GetResourceName();
      
      if (DCTMFunction->IsACSrc(instanceCheck))
      {
        if (strcmp(pin_Name, "__dctm_dyn__mh") == 0)
        {
					instance = -1;
        }
      }
      
			// special case for null waveform (chache it as source instead)
			if (DCTMFunction->IsACMsr(instanceCheck))
      {
        if (strcmp(pin_Name, "__dctm_dyn__hf") == 0)
        {
					instance -= 2;
        }
      }
      
      name[site][pin_index] = DCTMSelectedPatternNameAC->GetCache(instance);
    }
	}
  else
    DCTMSelectedPatternNameDC->Get(pins, name);

}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_WAIT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DCTM_PR_WAIT::Read(const utl_IPinML& pins, BoolM1D& wait)
{
	// ac or dc
	DCTMFunction->IsAC(pins);

	// loop pins
	for (utl_IPinMLIter ipin = pins.Begin() ; !ipin.End() ; ipin++)
	{
		// wait
		STISTATUS status;
		if (DCTMFunction->IsAC())
			status = DCTMIDRV->WaitACMsr((*ipin).GetBoardSlot(), mapToDctmBoardChannel(ipin), DCTMTimeout->GetCache());
		else
			status = DCTMIDRV->WaitDCMsr((*ipin).GetBoardSlot(), mapToDctmBoardChannel(ipin), DCTMTimeout->GetCache());
		if (status == STISTATUS_ERROR)
			return;

		// save result
		wait[(*ipin).GetSite()][(*ipin).GetPinIndex()] = (status == STISTATUS_WARNING ? true : false);
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_WAVEFORM_DATA
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DCTM_PR_WAVEFORM_DATA::Read(const utl_IPinML& pins, FloatM2D& data)
{
	// call function based procedure
	DCTMFunction->IsAC(pins) ? ReadACMeasure(pins, data) : ReadDCMeasure(pins, data);
}

void UTL_DCTM_PR_WAVEFORM_DATA::ReadACMeasure(const utl_IPinML& pins, FloatM2D& data)
{
	// debug
	if (DCTMDBG) DCTM_DBG("UTL_DCTM_PR_WAVEFORM_DATA::ReadACMeasure()");

	// get data size
	unsigned int data_size = data.GetSize(1);

	// loop pins
	for (utl_IPinMLIter ipin = pins.Begin() ; !ipin.End() ; ipin++)
	{
		// get pin info
		SITE site = (*ipin).GetSite();
		UINT slot = (*ipin).GetBoardSlot();
		UINT channel = mapToDctmBoardChannel(ipin);
		int pin_index = (*ipin).GetPinIndex();

		// get # of points captured
		unsigned int all_points = DCTMWaveformRead->m_read->Waveform->GetPoints()[site];

		// get # of points requested
		unsigned int points = DCTMWaveformRead->m_read->CountM1D[site][pin_index];
		points = (points > all_points ? all_points : points);

		// get data offset
		unsigned int offset = DCTMWaveformRead->m_read->OffsetM1D[site][pin_index];

		// check data size against wave size
		if (points > data_size)
		{
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid data size", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
			return;
		}

		// get internal pointer to return data
		double *data_ptr, *dummy;
		data[site].GetPointers(data_ptr, dummy);
		data_ptr += (pin_index * points);

		// if reading full capture
		if (points == all_points && offset == 0)
		{
			if (DCTMIDRV->ReadACMsrCapture (slot, channel, data_ptr, DCTMTimeout->GetCache()) != STISTATUS_OK)
				return;
		}

		// if reading partial capture
		else
		{
			// allocate local array
			double* local_data_ptr = new double[all_points];

			// read data into local array
			if (DCTMIDRV->ReadACMsrCapture (slot, channel, local_data_ptr, DCTMTimeout->GetCache()) != STISTATUS_OK)
				return;

			// copy data to final array
			memcpy(data_ptr, (double*)(local_data_ptr + offset), points * sizeof(double));

			// delete local array
			delete [] local_data_ptr;
		}
	}
}

void UTL_DCTM_PR_WAVEFORM_DATA::ReadDCMeasure(const utl_IPinML& pins, FloatM2D& data)
{
	// debug
	if (DCTMDBG) DCTM_DBG("UTL_DCTM_PR_WAVEFORM_DATA::ReadDCMeasure()");

	// get data size
	unsigned int data_size = data.GetSize(1);

	// save data type requested
	DSP_DATA_TYPE data_type = DCTMWaveformRead->m_read->DataType;

	// loop pins
	for (utl_IPinMLIter ipin = pins.Begin() ; !ipin.End() ; ipin++)
	{
		// get pin info
		SITE site = (*ipin).GetSite();
		UINT slot = (*ipin).GetBoardSlot();
		UINT channel = mapToDctmBoardChannel(ipin);
		int pin_index = (*ipin).GetPinIndex();

		// get # of points captured
		unsigned int points = DCTMWaveformRead->m_read->Waveform->GetPoints()[site];
		unsigned int samples_per_point = DCTMWaveformRead->m_read->Waveform->GetSamplesPerPoint();
		if (samples_per_point > 1 && DCTMWaveformRead->m_read->Waveform->GetMeasureMode() == DSP_MEASURE_SAMPLES)
			points *= samples_per_point;

		// get # of points requested
		unsigned int read_points = DCTMWaveformRead->m_read->CountM1D[site][pin_index];

		// check data size against wave size
		if (read_points > data_size)
		{
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid data size", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
			return;
		}

		// get data offset
		unsigned int offset = DCTMWaveformRead->m_read->OffsetM1D[site][pin_index];

		// get internal pointer to return data
		double *data_ptr, *dummy;
		FloatS1DRef ref = data[site][pin_index];
		ref.GetPointers(data_ptr, dummy);

		// if DSP_DATA_TYPE_ALL use differential version
		if (data_type == DSP_DATA_TYPE_ALL || data_type == DSP_DATA_TYPE_ALL_DUT)
		{
			// slice
			if (read_points != points && offset > 0)
			{
				// define destination based on full or partial read
				double* all = new double[points];

				// read differential data
				if (DCTMIDRV->ReadDCMsrCapture (slot, channel, all, DCTMTimeout->GetCache(), NULL, data_type == DSP_DATA_TYPE_ALL_DUT) != STISTATUS_OK)
					return;

				// copy slice
				for (unsigned int i = 0 ; i < read_points ; i++)
					data_ptr[i] = all[i + offset];

				// delete data array
				delete [] all;
			}

			// all data
			else
			{
				if (DCTMIDRV->ReadDCMsrCapture (slot, channel, data_ptr, DCTMTimeout->GetCache(), NULL, data_type == DSP_DATA_TYPE_ALL_DUT) != STISTATUS_OK)
					return;
			}
		}

		// if DSP_DATA_TYPE_HI, DSP_DATA_TYPE_LO or DSP_DATA_TYPE_SRC use individual version 
		else
		{
			// allocate temporary data storage
			double* hi_lo_ss[3];
			for (short i = 0 ; i < 3 ; i++)
				hi_lo_ss[i] = (i == (data_type - DSP_DATA_TYPE_HI) ? (double*)data_ptr : new double[points]);

			// read hi, lo and ss data
			DCTMIDRV->ReadDCMsrCapture (slot, channel, hi_lo_ss[0], hi_lo_ss[1], hi_lo_ss[2], DCTMTimeout->GetCache());

			// delete array data
			for (short i = 0 ; i < 3 ; i++)
				if (i != (data_type - DSP_DATA_TYPE_HI))
                                    delete [] hi_lo_ss[i];
		}
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_WAVEFORM_SETUP_READ
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DCTM_PR_WAVEFORM_SETUP_READ::Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value) 
{
	// debug
	if (DCTMDBG) DCTM_DBG("UTL_DCTM_PR_WAVEFORM_SETUP_READ::Read()");

	// no tester type found (when no user_config)
	if (DCTMDRV->NoTester())
		return;

	// get reference to struct
	UTL_DSP_WAVEFORM_SETUP_READ_STRUCT& st = (UTL_DSP_WAVEFORM_SETUP_READ_STRUCT&) value;

	// check for ac or dc
	DCTMFunction->IsAC(pins);

	// create pin iterator
	utl_IPinMLIter ipin;

	// task UTL_DSP_WAVEFORM_SETUP_READ_BAND_REJECT_TASK
	if (st.Task == UTL_DSP_WAVEFORM_SETUP_READ_BAND_REJECT_TASK)
		st.BandRejectFilter = DSP_FILTER_BYPASS;

	// task UTL_DSP_WAVEFORM_SETUP_READ_FILTER_TASK
	else if (st.Task == UTL_DSP_WAVEFORM_SETUP_READ_FILTER_TASK)
	{
		utl_IRWEnumM1DIter ifilter(st.Filter, ipin);
		for (ipin = pins.Begin(); !ipin.End(); ipin++)
		{
			int instance = dctmIndexer->GetPinInstance( *ipin );
			*ifilter = (DCTMFunction->IsAC() ? DCTMFilterAC->GetCache(instance) : DCTMFilterDC->GetCache(instance));
		}
	}

	// task UTL_DSP_WAVEFORM_SETUP_READ_FILTER_FREQUENCY_TASK
	else if (st.Task == UTL_DSP_WAVEFORM_SETUP_READ_FILTER_FREQUENCY_TASK)
	{
		utl_IRWFloatM1DIter ifrequency(st.FilterFrequency, ipin);
		for (ipin = pins.Begin(); !ipin.End(); ipin++)
		{
			int instance = dctmIndexer->GetPinInstance( *ipin );
			*ifrequency = ((DCTMFunction->IsAC() ? DCTMFilterAC->GetCache(instance) : DCTMFilterDC->GetCache(instance)) == DSP_FILTER_LOW_PASS ? 200e3 : 999e9);
		}
	}

	// task UTL_DSP_WAVEFORM_SETUP_READ_RANGE_TASK
	else if (st.Task == UTL_DSP_WAVEFORM_SETUP_READ_RANGE_TASK)
	{
		utl_IRWFloatM1DIter irange(st.Range, ipin);
		for (ipin = pins.Begin(); !ipin.End(); ipin++)
		{
			int instance = dctmIndexer->GetPinInstance( *ipin );
			*irange = (DCTMFunction->IsAC() ? DCTMRangeAC->GetCache(instance) : DCTMRangeDC->GetCache(instance));
		}
	}

	// task UTL_DSP_WAVEFORM_SETUP_READ_SAMPLE_RATE_TASK
	else if (st.Task == UTL_DSP_WAVEFORM_SETUP_READ_SAMPLE_RATE_TASK)
	{
		utl_IRWFloatM1DIter isample_rate(st.SampleRate, ipin);
		for (ipin = pins.Begin(); !ipin.End(); ipin++)
		{
			int instance = dctmIndexer->GetPinInstance( *ipin );
				*isample_rate = (DCTMFunction->IsAC()) ? DCTMSampleRateAC->GetCache(instance) : DCTMSampleRateDC->GetCache(instance);
		}
	}

	else
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
}
