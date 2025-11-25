
/*************************************************************************
* (c) Copyright 2015-2017, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*************************************************************************/
//////////////////////////////////////////////////////////////////////////
//
// Module: DPS1_VoltageForce.cpp
//
// Purpose:   DPS1 voltage force check, cal, and verify
//
//////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <iomanip>
//#define SET_VRANGE_EARLY
//#define CHECK_ALARMS

#include "instruments/dps1/common/DPS1_VoltageForce.h"
#include "UnisonDiag.h"
#include "instruments/dps1/common/DPS1_DiagUtil.h"

#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "core/testerbus/manager/InstrumentTable.h" // for InstrumentTable
#include "UDSDiagSupport.h"
#include "instruments/dps1/check/DPS1_Check_TestID_Registry.h"
#include "instruments/dps1/common/DPS1_Cal_Vrf_TestID_Registry.h"
#include "UnisonDlog.h"
#include "config/phx_dps1/DPS1CalData.h"

using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace std;
using namespace PHX_DPS1::SEG1::HHOG;

namespace {

// Wait for a hardware-relative delay to elapse.
// Args
//   slot  - slot number where the wait will occur
//   delay - delay in microseconds
void hdwWait(int slot, int delay)
{
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
	const unsigned int segment = 1;  // Use seg 1, it is present in all instruments
	// need to get the regBus for the current slot & segment
	Core::RegisterBus &regBus(instr->getRegisterBusByIndex(segment));
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus( regBus );
	hwc.usDelay().wait(reg.getTag(delay).get());
}

}


static unsigned int convertData(double gain, double offset, int range)
{
	unsigned int 	data		= 0;
	unsigned int	value		= 0;
	double			gain_lsb	= 1.0 / 32768.0;
	double			offset_lsb	= 0.0;
	
	if (range == 0)
	{
		offset_lsb = 1.564679 / 65535.0;
	}
	else
	{
		offset_lsb = 6.159908 / 65535.0;
	}

	if (offset < 0)
	{
		offset = -offset;
		value  = static_cast<unsigned int>(static_cast<int>(offset / offset_lsb + 0.5));
		value  = (~value + 1) & 0x0000FFFF;
	}
	else
	{
		value =static_cast<unsigned int>(static_cast<int>(offset / offset_lsb + 0.5)) & 0x0000FFFF;
	}
	
	value = value | ((static_cast<unsigned int>(static_cast<int>(gain / gain_lsb + 0.5)) & 0x0000FFFF) << 16);

	return value;
}

/*
 * TODO:  Improvements suggested by Scott Conway / Dave Leip, Dec 2015.
 * Need updated bit charts in order to do some of these.

Voltage Force Cal:
Turn off THCTL Vforce
Use local sense:  Set U2014.1 to select FORCEp_DISCONNECT
SC: c33_LO_CAL_SW_CH 
Disable current sinking:  Turn off Disable c33_1A_I_SNK_DISABLE_CH (U2015.1)  
SC: Turn off c33_HCAL_SW_CH (U2003.20)
SC: Turn off c33_IDDQ_EN_CH (U2002.10)
SC: Turn off c33_IM_RNG_20uA_EN_CH (2002.1)
SC: Turn off c33_OUTPUT_CONNECT_CH (U2003.11)
Turn on local Vforce:  turn on c33_HRNG_FET_SW_CH (U2003.10)

 *
 */
bool Dps1VoltageForceCommon::runtest(const utl_IPinML& iPins, int checkerMode)
{
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	bool status (true);
	// Must calibrate both the 4V and 8V ranges.
	double const testPointsCal[2][2] = { {0.0, 1.2 }, {0.0, 5.0} };
	double const vrangeMax[2] = {1.5, 6.0};
	unsigned const numTestPointsCal = sizeof(testPointsCal) / sizeof(testPointsCal[0]);

   	std::vector<std::string> const rangeNames = { "1P5V", "6V" };

	unsigned numTestPoints(9);
	double minTestPoint(0.0);
	double maxTestPoint(6.0);
	if (checkerMode == DCV::calibrate) {
		numTestPoints = 2;
	}
	if (numTestPoints < 2) {
		// Avoid division by zero
		numTestPoints = 2;
	}

	double expectError(0.0), 	 loError(0.0),          hiError(0.0);
	double rngExpect(0.0),       rngLoError(0.0),       rngHiError(0.0);
	double measExpect(0.0),      measLoError(0.0),      measHiError(0.0);
	double expect(0.0),          loLimit(0.0),          hiLimit(0.0);
	double calOffsetExpect(0.0), calOffsetLoLimit(0.0), calOffsetHiLimit(0.0);
	double calGainExpect(0.0),   calGainLoLimit(1.0),   calGainHiLimit(1.0);
	switch (checkerMode) {
	case DCV::checker:
		DiagSupportLib::GetTaskLimits("checkerTest100", expect, loLimit, hiLimit, 0.0, 0.0, 0.0);
		break;
	case DCV::calibrate:
		DiagSupportLib::GetTaskLimits("calTest100",     expect, loLimit, hiLimit, 0.0, 0.0, 0.0);
		DiagSupportLib::GetTaskLimits("calTest100000",  calOffsetExpect, calOffsetLoLimit, calOffsetHiLimit, 0.0, 0.0, 0.0);
		DiagSupportLib::GetTaskLimits("calTest110000",  calGainExpect,   calGainLoLimit,   calGainHiLimit,   1.0, 1.0, 1.0);
		break;
	case DCV::verify:
		DiagSupportLib::GetTaskLimits("measError",   measExpect, measLoError, measHiError, 0.0, 0.0, 0.0);
		break;
	}

	// Unlike Voltage Measure cal, we do not anticipate any difficulty with
	// calibrating all slots / crates in parallel.  This simplifies the pin
	// iteration in this diag.
	{
		int numPins = iPins.GetNumPins();
		const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
		utl_IPinMLIter iPinItr(iPins.Begin());
		int firstSlot = (*iPinItr).GetBoardSlot();  // Slot associated with first DPS1 pin in crate
		PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

#if defined(SET_VRANGE_EARLY)
	    VI.ForceV(pins, 0.0, 6.0);  // from gated off state, prepare to test using the 1.5v force range
#endif
		// Connections for Voltage Force cal.
		// Need updated bit charts in order to do some of these.
		// Note.  Do not call VI.Connect, it does not offer the connect path
		// that we want for cal.

		// Turn off THCTL Vforce.  The force voltage comes from the local DPS channel.
		DPS1DcvUtil::connectCalBusToBackplane(iPins, DPS1DcvUtil::CAL_BUS_DISCONNECT);
		// Turn off the 20uA range enable (by selecting a higher current range)
		VI.SetMeasureIRange(pins, 200e-3);

        // 300 samples is an integer number of power-line cycles at both 50 and 60 Hz.
        // This minimizes the effect of noise from the mains.
        VI.SetMeasureSamples(pins, 300);
        VI.SetMeasureDelay(pins, FloatM(UTL_VOID) /*min delay*/);

		// Use per-channel local sense
		DPS1DcvUtil::SelectLocalSense(iPins, true);
		//DPS1DcvUtil::rangeGateControl(iPins, true /*gate on*/);  // This is managed by the driver via the SetMeasureIRange()
		DPS1DcvUtil::outputGateControl(iPins, false /*gate off*/);
		DPS1DcvUtil::enableCurrentSinking(iPins, true);  // Always enabled, per Dave Leip
		DPS1DcvUtil::connectHCCalBus(iPins, true);
		// Set Measure Source Mux to 1 (Vsense +/-)
		DPS1DcvUtil::setMeasureSourceMux(iPins, DPS1DcvUtil::DPS1MeasureVoltage);

		VI.Gate(pins, VI_GATE_ON);

		// For checker and verify, looping over all test points will test both
		// voltage ranges.  For cal, we must explicitly test (measure) each
		// range.
		// Init all array elements to avoid valgrind errors.
		FloatM1D calPoint0Result(numPins, 0.0);
		FloatM1D calPoint1Result(numPins, 0.0);
		// Calibration is done for two explicit ranges (1.5V and 6V).  Check and
		// Verify are auto-ranging (all test points belong to the same range).
		// We rely on the Unison drivers to select the proper hardware voltage
		// range.

		for (unsigned vr = 0; vr < 2; ++vr)
		{
			if (checkerMode == DCV::verify)
			{
				std::string limitName = rangeNames[vr];
				limitName = "rangeError" + rangeNames[vr];
				DiagSupportLib::GetTaskLimits(limitName.c_str(), rngExpect, rngLoError, rngHiError, 0.0, 0.0, 0.0);
			}

			if (checkerMode != DCV::calibrate)
			{
				if (vr == 0) // 1.5V
				{
					DCVAPI::DiagSupportAPI::GetCharParameter("NUM_POINTS_1P5V", numTestPoints);
					DCVAPI::DiagSupportAPI::GetCharParameter("MIN_POINT_1P5V",  minTestPoint);
					DCVAPI::DiagSupportAPI::GetCharParameter("MAX_POINT_1P5V",  maxTestPoint);
				}
				else		// 6.0V
				{
					DCVAPI::DiagSupportAPI::GetCharParameter("NUM_POINTS_6V", numTestPoints);
					DCVAPI::DiagSupportAPI::GetCharParameter("MIN_POINT_6V",  minTestPoint);
					DCVAPI::DiagSupportAPI::GetCharParameter("MAX_POINT_6V",  maxTestPoint);
				}
			}

			if (0) 
			{ // CWLEE
					const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
					for (Core::SlotRsrcIter slotItr(groupRsrc); !slotItr.atEnd(); ++slotItr) {
						int slot = slotItr.getSlotId();
						Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
						DPS1::DPS1CalData &calData(DPS1::DPS1CalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL, false));
						for (Core::RsrcItemIter rItr(*slotItr); !rItr.atEnd(); ++rItr) {
							int ch = rItr.getInstrRelativeId();
							double coeffs1D[2] = {0.0, 0.0};
							Cosmos::ArrayOfDouble coeffs(&coeffs1D[0], 2 /*size*/, false /*rflg*/);
							coeffs = calData.mv.accessElement()[vr][ch].getDArray();
							printf("slot=%d vr=%d ch=%d mv[0]=%f mv[1]=%f\n", slot, vr, ch, coeffs[0], coeffs[1]);
						}  // for rItr
						for (Core::RsrcItemIter rItr(*slotItr); !rItr.atEnd(); ++rItr) {
							int ch = rItr.getInstrRelativeId();
							double coeffs1D[2] = {0.0, 0.0};
							Cosmos::ArrayOfDouble coeffs(&coeffs1D[0], 2 /*size*/, false /*rflg*/);
							coeffs = calData.fv.accessElement()[vr][ch].getDArray();
							printf("slot=%d vr=%d ch=%d fv[0]=%f fv[1]=%f\n", slot, vr, ch, coeffs[0], coeffs[1]);
						}  // for rItr

					}  // for slot
			} // CWLEE

			std::vector<double> testPoints;
			testPoints.clear();
			switch (checkerMode) {
			case DCV::checker:
			case DCV::verify:
				for (int i=0; i < numTestPoints; ++i) {
					double point = ((i*1.0 / (numTestPoints-1)) * (maxTestPoint - minTestPoint)) + minTestPoint;
					testPoints.push_back(point);
				}
				break;
			case DCV::calibrate:
				for (int i=0; i < numTestPoints; ++i) {
					testPoints.push_back(testPointsCal[vr][i]);
				}
				break;
			}

			for (unsigned i = 0; i < numTestPoints; ++i) {
				VI.ForceV(pins, testPoints[i], vrangeMax[vr]);
				FloatM1D fvRange = VI.GetForceVRange(pins);
				// Set DPS1::ADC_FILT_SEL_VAL = 0 (and ADC_FILT_SEL_GAIN = 0 or 1)
				VI.SetMeasureVRange(pins, FloatM1D(numPins, testPoints[i]));
                FloatM1D mvRange = VI.GetMeasureVRange(pins);
				unsigned const VFORCE_DELAY = 2500;  // usec
				hdwWait(firstSlot, VFORCE_DELAY);

#if defined(CHECK_ALARMS)
                IntM1D alarms = VI.ReadAlarms(pins, 0);  // Check if any alarms are active
                cout << " ALARMS = " << alarms << endl; ;
#endif
				// Init all array elements to avoid valgrind errors.
				FloatM1D result(numPins, 0.0);
				DPS1DcvUtil::AlarmClear(iPins);
				VI.MeasureVAverage(pins, result, testPoints[i] /*simVal*/);
				DPS1DcvUtil::AlarmCheck(iPins, 1000);

				if (checkerMode == DCV::calibrate) {
					// Save cal results for further processing.
					if (i == 0)
						calPoint0Result = result;
					else if (i == 1)
						calPoint1Result = result;
				}
				else if (checkerMode == DCV::verify) {
					loLimit = rngLoError + testPoints[i] * measLoError;
					hiLimit = rngHiError + testPoints[i] * measHiError;
				}

				ostringstream buff;
				buff << "FVrng " << fixed << setw(4) << setprecision(2) << fvRange[SITE_1][0] << " ADC Vmeas " << testPoints[i] << " MVrng " << mvRange[SITE_1][0];

				if (1)
				{
					int index	= 0;
					for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
					{
						int 	chan	= rItr.getInstrRelativeId();
						int 	slot	= rItr.getSlotId();

						GenericDlog::DLog(
										i*100 + vr * 20,
										slot, chan+1, 
										result[SITE_1][index],
										testPoints[i],
										testPoints[i] + loLimit,
										testPoints[i] + hiLimit,
										DCV::DLOG_SCALE_NONE,
										DCV::DLOG_UNIT_VOLT,
										buff.str().c_str());
						index++;
					}

				}
				else
				{
					UnisonDlog::DLog(
							/* testID    */ i*100 + vr * 20,
							/* utl_IPinML*/ iPins,
							/* FloatS1D  */ result[SITE_1],
							/* expected  */ testPoints[i],
							/* loLim     */ testPoints[i] + loLimit,
							/* hiLim     */ testPoints[i] + hiLimit,
							/* scaling   */ DCV::DLOG_SCALE_NONE,
							/* units     */ DCV::DLOG_UNIT_VOLT,
							/* comment   */ buff.str().c_str(),
							/* numDigits */ DCV::DlogDefaultPrecision,
							/*           */ DCV::STDF_RATIO_LINEAR);
				}
			}  // for i

			if (checkerMode == DCV::calibrate) {
				// Determine gain and offset.
				FloatS1D offset(numPins, 0.0);
				FloatS1D gain(numPins, 0.0);
				for (int i=0; i < numPins; ++i) {
					// Calculate gain and offset.
					if (vr == 0)
					{
						offset[i] = -1.0 * (calPoint0Result[SITE_1][i] - testPoints[0]) + 0.030929;
					}
					else
					{
						offset[i] = -1.0 * (calPoint0Result[SITE_1][i] - testPoints[0]) + 0.049328;
					}
					gain[i]   = 1.0 / ((calPoint1Result[SITE_1][i] - calPoint0Result[SITE_1][i]) /
						(testPoints[1] - testPoints[0]));


  					// The constants in the following statements is calculated from (DAC_V_REF LSB)/(DAC_V_COR LSB)
					if (vr == 0)
					{
						gain[i] *= 0.973822;
					}
					else
					{
						gain[i] *= 0.989425;
					}
#if 0
					// remove TEMPORARY tweak that makes cal values unique per
					// pin.
					offset[i] += i / 1000.0;
					gain[i] = gain[i] - offset[i];
#endif
				}

				bool offsetStatus	= true;
				bool gainStatus		= true;

				ostringstream 	buff;
				buff << "offset vrange = " << fixed << setw(4) << setprecision(2) << vrangeMax[vr];

				if (1)
				{
					int index	= 0;
					for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
					{
						int 	chan	= rItr.getInstrRelativeId();
						int 	slot	= rItr.getSlotId();

						offsetStatus &= GenericDlog::DLog(
										100000 + vr * 100,
										slot, chan+1, 
										offset[index],
										calOffsetExpect,
										calOffsetExpect + calOffsetLoLimit,
										calOffsetExpect + calOffsetHiLimit,
										DCV::DLOG_SCALE_AUTO,
										DCV::DLOG_UNIT_VOLT,
										buff.str().c_str());
						index++;
					}

				}
				else
				{
					offsetStatus = UnisonDlog::DLog(
							/* testID    */ 100000 + vr * 100,
							/* utl_IPinML*/ iPins,
							/* FloatS1D  */ offset,
							/* expected  */ calOffsetExpect,
							/* loLim     */ calOffsetExpect + calOffsetLoLimit,
							/* hiLim     */ calOffsetExpect + calOffsetHiLimit,
							/* scaling   */ DCV::DLOG_SCALE_AUTO,
							/* units     */ DCV::DLOG_UNIT_VOLT,
							/* comment   */ buff.str().c_str(),
							/* numDigits */ DCV::DlogDefaultPrecision,
							/*           */ DCV::STDF_RATIO_LINEAR);
				}
				buff.str("");
				buff.clear();
				buff << "gain vrange = " << fixed << setw(4) << setprecision(2) << vrangeMax[vr];
				if (1)
				{
					int index	= 0;
					for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
					{
						int 	chan	= rItr.getInstrRelativeId();
						int 	slot	= rItr.getSlotId();

						gainStatus &= GenericDlog::DLog(
										110000 + vr * 100 + 50,
										slot, chan+1, 
										gain[index],
										calGainExpect,
										calGainExpect * calGainLoLimit,
										calGainExpect * calGainHiLimit,
										DCV::DLOG_SCALE_NONE,
										DCV::DLOG_UNIT_NONE,
										buff.str().c_str());
						index++;
					}

				}
				else
				{

					gainStatus = UnisonDlog::DLog(
						/* testID    */ 110000 + vr * 100 + 50,
						/* utl_IPinML*/ iPins,
						/* FloatS1D  */ gain,
						/* expected  */ calGainExpect,
						/* loLim     */ calGainExpect * calGainLoLimit,
						/* hiLim     */ calGainExpect * calGainHiLimit,
						/* scaling   */ DCV::DLOG_SCALE_NONE,
						/* units     */ DCV::DLOG_UNIT_NONE,
						/* comment   */ buff.str().c_str(),
						/* numDigits */ DCV::DlogDefaultPrecision,
						/*           */ DCV::STDF_RATIO_LINEAR);
				}

				if (offsetStatus && gainStatus) {
					// If cal values are valid, save cal data here

					// TODO:  put in caldata header file
					const int CALFACTOR_OFFSET_INDEX = 0;
					const int CALFACTOR_GAIN_INDEX = 1;

					const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());

					Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
					Core::Register  &reg(hwc.getRegister());

					int cal_index = 0;
					for (Core::SlotRsrcIter slotItr(groupRsrc); !slotItr.atEnd(); ++slotItr) {
						int slot = slotItr.getSlotId();
						Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
						DPS1::DPS1CalData &calData(DPS1::DPS1CalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));
						for (Core::RsrcItemIter rItr(*slotItr); !rItr.atEnd(); ++rItr) {
							reg.setResource( *rItr );
							int ch = rItr.getInstrRelativeId();
							double coeffs1D[2] = {offset[cal_index], gain[cal_index]};
							Cosmos::ArrayOfDouble coeffs(&coeffs1D[0], 2 /*size*/, false /*rflg*/);
							// The double array is the coefficients C0, C1, etc. (offset, gain).
							// Subscripts are [range][channel]
							calData.fv.accessElement()[vr][ch].setDArray(coeffs);

							// Write to the H/W
							unsigned int value = convertData(gain[cal_index], offset[cal_index], vr);
							reg.write(DAC_CAL_P, DAC_CAL_P_ADR_WE  | ch);
							if (vr == 0)
							{
								reg.write(DAC_V_LO_CAL, value);
							}
							else
							{
								reg.write(DAC_V_HI_CAL, value);
							}
							cal_index++;

						}  // for rItr
						
						calData.fv.writeDataToHw(hwc); // CWLEE
					}  // for slot
				}  // if offStatus && gainStatus
			}  // if calibrate
		}  // for vr

		VI.Gate(pins, VI_GATE_OFF_LOZ);
		// DPS1DcvUtil::SelectLocalSense(iPins, false);

	} // for cageItr

	return status;
}

LTXC::DCVAPI::DiagStatus Dps1VoltageForceCommon::Execute(const utl_IPinML& iPins)
{
	int checkerMode(0);
	DiagSupportLib::GetTaskParameter("CCV_MODE", checkerMode, 0 /*default*/);
	// Log test title
	switch (checkerMode) {
	case DCV::checker:
		GenericDlog::useRegistry(DPS1_ck_Registry);
		break;
	case DCV::calibrate:
	case DCV::verify:
		GenericDlog::useRegistry(DPS1_cal_vrf_Registry);
		break;
	}
	GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

	runtest(iPins, checkerMode);   // pass the full pin list
	
	DPS1DcvUtil::setMeasureSourceMux(iPins, DPS1DcvUtil::DPS1MeasureCurrent);  // restore default ADC input source

	// Return status does not really matter:  the DCV datalogger controls the
	// status displayed in the diag summary, and stored in the PDB.
	return DCVAPI::DIAGSTATUS_PASS;
}


void Dps1VoltageForceCommon::TaskCleanup(const utl_IPinML& iPins)
{
    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());
    VI.ForceV(pins, 0.0, 6.0);       // restore default force condition
    VI.Gate(pins, VI_GATE_OFF_LOZ);  // restore default gate condition
    VI.SetMeasureIRange(pins, 2.0);  // restore default current sense range
    VI.SetMeasureVRange(pins, 8.0);  // restore default vmeas range
    VI.SetMeasureSamples(pins, 1);   // restore default sample count

	// DPS1DcvUtil::SelectLocalSense(iPins, false);
	DPS1DcvUtil::setMeasureSourceMux(iPins, DPS1DcvUtil::DPS1MeasureCurrent);  // restore default ADC input source
	DPS1DcvUtil::connectHCCalBus(iPins, false);
}

