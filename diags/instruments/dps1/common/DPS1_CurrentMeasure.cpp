
/*************************************************************************
* (c) Copyright 2016-2016, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*************************************************************************/
//////////////////////////////////////////////////////////////////////////
//
// Module: DPS1_CurrentMeasure.cpp
//
// Purpose:   DPS1 current measure check, cal, and verify
//
//////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <iomanip>

#include "instruments/dps1/common/DPS1_CurrentMeasure.h"
#include "instruments/dps1/common/DPS1_DiagUtil.h"
#include "dev/PinGroupFilter.h"

#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "core/testerbus/manager/InstrumentTable.h" // for InstrumentTable
#include "UDSDiagSupport.h"
#include "instruments/dps1/check/DPS1_Check_TestID_Registry.h"
#include "instruments/dps1/common/DPS1_Cal_Vrf_TestID_Registry.h"
#include "UnisonDlog.h"
#include "config/rack_hp34401/DMMGlobals.h"
#include "config/phx_dps1/DPS1CalData.h"

#include "dev/UTLPropertyManager.h"

#define	DEBUG_MESSAGE_ENABLE	0
#define	DISPLAY_CAL_FACTORS		0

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

void initCalFactors(const utl_IPinML & iPins, int range_count)
{
	const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
	for (Core::SlotRsrcIter slotItr(groupRsrc); !slotItr.atEnd(); ++slotItr)
	{
		int slot = slotItr.getSlotId();
		Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
		DPS1::DPS1CalData &calData(DPS1::DPS1CalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));

		double coeffs1D[2] = {0.0, 1.0};

		for (int ir = 0; ir < range_count; ir++)
		{
			for (Core::RsrcItemIter rItr(*slotItr); !rItr.atEnd(); ++rItr)
			{
				int ch = rItr.getInstrRelativeId();
				Cosmos::ArrayOfDouble coeffs(&coeffs1D[0], 2 /*size*/, false /*rflg*/);
				// The double array is the coefficients C0, C1, etc. (offset, gain).
				// Subscripts are [range][channel]
				calData.mi.accessElement()[ir][ch].setDArray(coeffs);
			}  // for rItr
		}	// for ir
	}  // for slot
	return;
}

static void ConnectToCalBus(const utl_IPinML &ipins, bool connect)
{
	// Translate utl_IPinML to Core::Resource
	const Core::Resource rsrc(ipins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register  &reg(hwc.getRegister());

	// Loop through all selected channels, one slot / segment at a time.
	for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
		reg.setResource( *sItr );

		if (connect)
		{
			reg.write(CAL_CONNECT, CAL_CONNECT_EN_WE | CAL_CONNECT_EN);
		}
		else
		{
			reg.write(CAL_CONNECT, CAL_CONNECT_EN_WE);
		}
	};  // for sItr
}

static void ConnectChanToHC(const utl_IPinML &ipins, bool enable)
{
	// Translate utl_IPinML to Core::Resource
	const Core::Resource rsrc(ipins.GetFilteredTesterBusResource());
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register  &reg(hwc.getRegister());

	// Loop through all selected channels, one slot / segment at a time.
	for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
		reg.setResource( *sItr );

		if (enable)
		{
			reg.write(CAL_SW_CSR, CAL_SW_CSR_HIGH_EN_WE | CAL_SW_CSR_HIGH_EN);
		}
		else
		{
			reg.write(CAL_SW_CSR, CAL_SW_CSR_HIGH_EN_WE);
		}
	};  // for sItr
}

//#define DEBUG_MEASURE_CURRENT_SAMPLES

#if defined(DEBUG_MEASURE_CURRENT_SAMPLES)
void DumpSamplesM2D(FloatM2D const &fresult2D) {
  for (int pdx(0); pdx < fresult2D.GetSize(2); ++pdx) {
    cout<<"\nP"<<setw(2)<<pdx<<": ";
    for (int idx(0); idx < fresult2D.GetSize(1); ++idx) {
      cout<<"("<<fresult2D[pdx][idx]<<")";
      if ( (9 == (idx % 10)) && (idx != fresult2D.GetSize(1)-1) )
        cout<<"\n     ";
      if ( idx == fresult2D.GetSize(1)-1 )
        cout<<endl;
    }
  }
}
#endif
}  // namespace

bool Dps1CurrentMeasureCommon::runtest(const utl_IPinML& iPins, int checkerMode)
{
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	bool status (true);
	// Ben's selections for two points
	// double const testPointsCal[2] = { 0.1, 0.9 };
	double const testPointsCal[2] = { 0.00, 0.95};
	unsigned const numTestPointsCal = sizeof(testPointsCal) / sizeof(testPointsCal[0]);
    std::vector<std::string> const rangeNames = {
        "8A", "2A", "200mA", "20mA", "2mA", "200uA", "20uA" };
    double const iLimit[] = {
        8.0, 2.0, 0.2, 0.02, 10e-3, 10e-3, 10e-3 }; // 10mA is the minimum current limit that is supported
    double const iRangeMax[] = {
        8.0, 2.0, 0.2, 0.02, 0.002, 200e-6, 20e-6 };
	unsigned const NUM_I_RANGES = sizeof(iRangeMax) / sizeof(iRangeMax[0]);

//	double const mvrange[NUM_I_RANGES] = {
//		4.0, 8.0, 8.0, 8.0, 8.0, 8.0, 8.0 };

    double const vforce[NUM_I_RANGES] =  {
        1.5, 6.0, 6.0, 6.0, 6.0, 6.0, 6.0 };

    double const hi_current[NUM_I_RANGES] =  {
        8.0, 2.0, 200.0e-3, 20.0e-3, 2.0e-3, 200.0e-6, 20.0e-6 };

#if (1)
    unsigned const vforceDelay_Hi[NUM_I_RANGES] = { // in microsecond ticks
        5050, 7560, 7560, 7560, 7560, 7560, 7560 };
    unsigned const vforceDelay_Lo[NUM_I_RANGES] = { // in microsecond ticks
        3053, 5300, 5300, 5300, 5300, 5300, 5300 };
#else
    unsigned const vforceDelay_Hi[NUM_I_RANGES] = { // in microsecond ticks
        5050*2, 7560*2, 7560*2, 7560*2, 7560*2, 7560*2, 7560*2 };
    unsigned const vforceDelay_Lo[NUM_I_RANGES] = { // in microsecond ticks
        3053*2, 5300*2, 5300*2, 5300*2, 5300*2, 5300*2, 5300*2 };
#endif

    // Note the resistance shown below for the 8A range is the equivalent
    // resistance of the 3 ohm and .2 ohm resistors connected in parallel,
    // which is the intended usage for Current Measure cal and verify.
    double const loadResistor[NUM_I_RANGES] =  {
        0.1875, 3, 30, 300, 3000, 30000, 300000 };

	// David Leip suggests
	// double const max_6p0_dac = 6.066;
	// double const max_1p5_dac = 1.5165;

	// Highest value for DAC registers
	// double const max_6p0_dac = 6.159;
	// double const max_1p5_dac = 1.533;

	// Preserve head room of Highest value for DAC registers
	double const max_6p0_dac = 6.100;
	double const max_1p5_dac = 1.520;

	int			verbose(0);
    unsigned	numSamples(100);
	unsigned	numTestPoints(9);
	double		minTestPoint(0.0);
	double		maxTestPoint(8.0);

	DCVAPI::DiagSupportAPI::GetCharParameter("NUM_POINTS", numTestPoints);
	if (checkerMode == DCV::calibrate) {
		numTestPoints = numTestPointsCal;
	}
	if (numTestPoints < 2) {
		// Avoid division by zero
		numTestPoints = 2;
	}
	DCVAPI::DiagSupportAPI::GetCharParameter("MIN_POINT",  minTestPoint);
	DCVAPI::DiagSupportAPI::GetCharParameter("MAX_POINT",  maxTestPoint);
	DCVAPI::DiagSupportAPI::GetCharParameter("Verbose",    verbose);

    int tmpPgid = iPins.GetPgid();
    UTL::PinML const & allPinML = UTL_GetPinMLFromPgid(tmpPgid);

    // Put the DPS hardware on the 1.5V Vforce range before setting a
    // current measure range.  Because we may be measuring large currents
    // (greater than 2A), the hardware is limited to 1.5V.
    VI.ForceV(allPinML, 0.0, 1.5);
    VI.SetMeasureIRange(allPinML, 8.0);
    VI.SetMeasureSamples(allPinML, numSamples);
    VI.SetMeasureDelay(allPinML, FloatM(UTL_VOID) /*min delay*/);

	// Set filter to 16.4 kHz
	VI.SetMeasureFilter(allPinML, VI_FILTER_LOW_PASS, 16400);

	if ((checkerMode == DCV::checker) || (checkerMode == DCV::calibrate))
	{
		initCalFactors(iPins, NUM_I_RANGES);
	}

	//disable constraint checking for comparator so that we can search the edges of the user range
	UTL_DRIVER_MANAGER *drvMgr = UTL_DRIVER_MANAGER::GetDriverManager();
	drvMgr->GetDriver("vi")->GetPropertyManager()->SetPropertyValidation(false);

	for (int irng = 0; irng < NUM_I_RANGES; ++irng)
	{
		bool   isVrf(false);
		double expect(0.0),          loLimit(0.0),          hiLimit(0.0);
		double OffsetExpect(0.0),    OffsetLoLimit(0.0),    OffsetHiLimit(0.0);
		double calOffsetExpect(0.0), calOffsetLoLimit(0.0), calOffsetHiLimit(0.0);
		double calGainExpect(0.0),   calGainLoLimit(1.0),   calGainHiLimit(1.0);

		switch (checkerMode) {
		case DCV::checker: {
			std::string limitName = "checker" + rangeNames[irng];
			DiagSupportLib::GetTaskLimits(limitName.c_str(),  expect, loLimit, hiLimit, 0.0, 0.0, 0.0);
			break;
			}
		case DCV::calibrate: {
			std::string limitName = "cal" + rangeNames[irng];
			DiagSupportLib::GetTaskLimits(limitName.c_str(),  expect, loLimit, hiLimit, 0.0, 0.0, 0.0);
			limitName = "calOffsetLimit" + rangeNames[irng];
			DiagSupportLib::GetTaskLimits(limitName.c_str(), calOffsetExpect, calOffsetLoLimit, calOffsetHiLimit, 0.0, 0.0, 0.0);
			DiagSupportLib::GetTaskLimits("calGainLimit",    calGainExpect,   calGainLoLimit,   calGainHiLimit,   1.0, 1.0, 1.0);
			break;
			}
		case DCV::verify: {
			isVrf = true;
			std::string limitName = rangeNames[irng];
			DiagSupportLib::GetTaskLimits("verifyError",  expect, loLimit, hiLimit, 0.0, 0.0, 0.0);
			limitName = "OffsetLimit" + rangeNames[irng];
			DiagSupportLib::GetTaskLimits(limitName.c_str(), OffsetExpect, OffsetLoLimit, OffsetHiLimit, 0.0, 0.0, 0.0);
			break;
			}
		}

		if (irng == 0)
		{
    		VI.SetMeasureSamples(allPinML, 1024);
   			VI.SetMeasureDelay(allPinML, 10.0e-6);
		}
		else
		{
    		VI.SetMeasureSamples(allPinML, numSamples);
   			VI.SetMeasureDelay(allPinML, FloatM(UTL_VOID) /*min delay*/);
		}

		//**************************************************************************************************************
		// For each range, there is one cal resistor is used per DPS1x board, I reserve 128 locations to save the
		// real resistances of the cal resistors against their physical slot numbers.  
		// Example: If there are two DPS1x on the system, one is at slot 12, and another is at slot 44, the resistance 
		//          of the first DPS1x will be saved as cal_resistance[12]=3002.3 Ohm, and the resistance of the 
		//          second DPS1x will be saved as cal_resistance[44]=3001.68 Ohm.
		//**************************************************************************************************************
		double cal_resistance[128] = {0.0};

		// Extract the resistance of the cal resistor from each board's cal data/vobs/diags/instruments/dps1/check/DPS1_CurrentSinkTest.cpp
   		PinGroupFilter filterOnePinPerSlot(iPins, MAX_RESOURCES_PER_BOARD_DPS1);	// Select any available channel on the slot
   		utl_IPinML onePinPerSlot(filterOnePinPerSlot.PinMLGroup());
		SlotIPinMLMap onePinPerSlotMap(filterOnePinPerSlot.SlotPinMLGroupMap());

		SlotIPinMLMap::iterator slotItr;
		for (slotItr = onePinPerSlotMap.begin(); slotItr!= onePinPerSlotMap.end(); slotItr++ )
		{
			int 		slot		= (*slotItr).first;

			Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
			LTXC::DPS1::DPS1CalData &caldata(LTXC::DPS1::DPS1CalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL, false));
			cal_resistance[slot] = caldata.resistor.accessElement()[6 - irng].getD(0);

#			if (DISPLAY_CAL_FACTORS)
			printf("slot=%d al_resistance=%f\n", slot, cal_resistance[slot]);

			double coeffs1D[2] = {0.0, 0.0};
			Cosmos::ArrayOfDouble coeffs(&coeffs1D[0], 2 /*size*/, false /*rflg*/);
			coeffs = caldata.mi.accessElement()[6 - irng][0].getDArray();
			printf("slot=%d chan=0 cf0=%f cf1=%f\n", slot, coeffs[0], coeffs[1]);
			coeffs = caldata.mi.accessElement()[6 - irng][1].getDArray();
			printf("slot=%d chan=1 cf0=%f cf1=%f\n", slot, coeffs[0], coeffs[1]);
#			endif  // DISPLAY_CAL_FACTORS
		}

		// Iterate through one pin per board, all selected boards in parallel.  The
		// use of cal resistors limits us to testing one pin at a time on each board.
		for (int ch=0; ch<MAX_RESOURCES_PER_BOARD_DPS1; ++ch)
		{

			PinGroupFilter	testPinsFilter(iPins, MAX_RESOURCES_PER_BOARD_DPS1,  ch /*selPinFromGrp*/);
			utl_IPinML		testIpins	= testPinsFilter.PinMLGroup();
			PinML 			testPins	= UTL_GetPinMLFromPgid(testIpins.GetPgid());

			if (! testPins.ValidGroup())
				continue;  // for cases where a subset of pins is selected.

			int				numPins		= testPins.GetNumPins();

			//*******************************************************************
			// extract the real resistance of the cal resistor for each
			// tested channel and build the resistance array
			//*******************************************************************
			FloatM1D		calR(numPins, 0.0);			// Real resistance of the cal resistor
			SlotIPinMLMap	chanPerSlotMap(testPinsFilter.SlotPinMLGroupMap());
			SlotIPinMLMap::iterator chanItr;
			int	chan_index = 0;
			for (chanItr = chanPerSlotMap.begin(); chanItr!= chanPerSlotMap.end(); chanItr++ )
			{
				int	slot = (*chanItr).first;
				calR[SITE_1][chan_index] = cal_resistance[slot];
				chan_index++;
			}

			const Core::Resource testPinsRsrc(testIpins.GetFilteredTesterBusResource());
            utl_IPinMLIter iPinItr(testIpins.Begin());
            int firstSlot = (*iPinItr).GetBoardSlot();  // Slot associated with first DPS1 pin in crate

            // Establish current measure connections, which vary depending on
			// current range.  Make Unison driver calls first, because the DCV
			// utility functions may override some of the driver settings.  And for
			// the same reason, be sure to explicitly restore Unison driver calls
			// (settings) during task cleanup, so the hardware and cache are
			// consistent.
			// HC = 8A, 2A, 200mA, 20mA; MC = 2mA, 200uA; LC = 20uA
			// Note.  Do not call VI.Connect, it does not offer the connect path
			// that we want for cal.

			// This next call 1) establishes the correct Isense resistor connection to
			// the mezzanine, 2) selects the proper bypass FET(s) in the DPS
			// output stage, and 3) selects the correct MEASURE-I MUX input on the
			// mezzanine.  This also handles the settings for HRNG_FET_SW and
			// IDDQ_EN, per discussion with David Lam, 2016-01-19.
			// VI.SetMeasureIRange(testPins, iRangeMax[irng]);

			// Loop through all selected channels, one slot / segment at a time.
			// Due to the outer for loop, this will result in writing to one pin on
			// each segment, serially.  This is the best we can do, given the
			// non-broadcast nature of PCIe and the DPS1 hardware limitation of
			// calibrating one channel at a time.

			ConnectToCalBus(testIpins, true);
			switch (irng)
			{
				case 0:  // 8A
				case 1:  // 2A
				case 2:  // 200mA
				case 3:  // 20mA
					// Connect the channel to HC cal bus. HIGH_EN is per board.
					ConnectChanToHC(testIpins, true);
					break;
				case 4:  // 2mA
				case 5:  // 200uA
				case 6:  // 20uA
					// For MC and LC ranges, connect the channel to LC cal bus.
					// HIGH_EN is per board.
					ConnectChanToHC(testIpins, false);
					break;
			}

			// Connect the appropriate load resistor
			unsigned long long const resistorControl[NUM_I_RANGES] = {
					P5V0_TO_8A_FET_ON_CONNECT    | P5V0_TO_2A_FET_ON_CONNECT       | SENSEN_BUS_TO_8A_CAL_LS_CONNECT | SENSEP_BUS_TO_8A_CAL_HS_CONNECT,
					P5V0_TO_2A_FET_ON_CONNECT    | SENSEN_BUS_TO_2A_CAL_LS_CONNECT | SENSEP_BUS_TO_2A_CAL_HS_CONNECT,
					P5V0_TO_200MA_FET_ON_CONNECT | SENSEN_BUS_TO_HC_CAL_LS_CONNECT | SENSEP_BUS_TO_HC_CAL_HS_CONNECT,
					P5V0_TO_20MA_FET_ON_CONNECT  | SENSEN_BUS_TO_HC_CAL_LS_CONNECT | SENSEP_BUS_TO_HC_CAL_HS_CONNECT,
					P5V0_TO_2MA_LD_CONNECT       | SENSEN_BUS_TO_LC_CAL_LS_CONNECT | SENSEP_BUS_TO_LC_CAL_HS_CONNECT,
					P5V0_TO_200UA_LD_CONNECT     | SENSEN_BUS_TO_LC_CAL_LS_CONNECT | SENSEP_BUS_TO_LC_CAL_HS_CONNECT,
					GND_TO_20UA_LD_CONNECT       | SENSEN_BUS_TO_LC_CAL_LS_CONNECT | SENSEP_BUS_TO_LC_CAL_HS_CONNECT };

			DPS1DcvUtil::setupCalSupportSwitches(iPins, resistorControl[irng]);

			// Init all array elements to avoid valgrind errors.
			FloatM1D calPoint0Result(numPins, 0.0);
			FloatM1D calPoint1Result(numPins, 0.0);
			double   iforce[numTestPoints];
			memset(iforce, 0, sizeof(double) * numTestPoints);
			// Calibration is done for two explicit points (10% and 90% of vrange).  Check and
			// Verify are auto-ranging (all test points belong to the same range).
			{
				std::vector<double> testPoints;
				switch (checkerMode) {
				case DCV::checker:
					if (irng == 0)
					{
						maxTestPoint = 0.95;
					}
					else
					{
						maxTestPoint = 1.00;
					}
				case DCV::verify:
					for (int i=0; i < numTestPoints; ++i) {
						double point = ((i*1.0 / (numTestPoints-1)) * (maxTestPoint - minTestPoint)) + minTestPoint;
						testPoints.push_back(point);
					}
					break;
				case DCV::calibrate:
					for (int i=0; i < numTestPoints; ++i) {
						if ((irng == 5)&&(i == 1))		// For 200 uA range, the hight cal point will be 175 uA.
						{
							testPoints.push_back(0.875);
						}
						else
						{
							testPoints.push_back(testPointsCal[i]);
						}
					}
					break;
				}

				VI.ForceV(testPins, 0.0, vforce[irng]);
	           	VI.Gate(testPins, VI_GATE_ON);

	            // TODO:  Do something to prevent or discourage user breakpoints on
	            // the high-current ranges.
	            FloatM1D fvrange(numPins, vforce[irng]);

				for (unsigned i = 0; i < numTestPoints; ++i)
				{
					FloatM1D currForce(numPins, hi_current[irng] * testPoints[i]);
					FloatM1D voltForce(numPins,   0.0);
					FloatM1D diffVForce(numPins,  0.0);
					FloatM1D finalVForce(numPins, 0.0);

				    // VI.SetClampsI(testPins, FloatM1D(numPins, iLimit[irng]));
					VI.SetClampsI(testPins, FloatM1D(numPins, iRangeMax[irng]));

#					if (DEBUG_MESSAGE_ENABLE)
					for (int nn = 0;nn < numPins; nn++)
					{
						printf("CWLEE ch=%d nn = %d fv1=%e fi=%e R=%e\n", ch, nn, currForce[SITE_1][nn] * calR[SITE_1][0],
																				currForce[SITE_1][nn], calR[SITE_1][nn]);
					}
#					endif
					voltForce = currForce * calR;
					
					double 		simVal		= hi_current[irng] * testPoints[i];
					unsigned	vforceDelay	= 0;

					if (testPoints[i] >= 0.5)
					{
						vforceDelay = vforceDelay_Hi[irng];
					}
					else
					{
						vforceDelay = vforceDelay_Lo[irng];
					}

					if (testPoints[i] == 0)
					{
						ConnectToCalBus(testIpins, false);

						if ((irng == 4) || (irng == 5))	// Range 2.0 mA or 200.0 uA
						{
							DPS1DcvUtil::rangeGateControl(testIpins,		true);		// HRNG_FET_SW on
							DPS1DcvUtil::enableLowRangeOutput(testIpins,	false);		// IDDQ_EN off
						}

						VI.ForceV(testPins, voltForce, fvrange);

						if (verbose)
						{
							int index	= 0;
							for (Core::RsrcItemIter rItr(testPinsRsrc); !rItr.atEnd(); ++rItr)
							{
								char	buffer[128];
								int 	chan	= rItr.getInstrRelativeId();
								int 	slot	= rItr.getSlotId();

								sprintf(buffer, "Voltage forced. MI Range=%s, Cal Resistor=%f", rangeNames[irng].c_str(), calR[SITE_1][index]);

								bool check = GenericDlog::DLog(
												(i*1)+(irng*1000) + 500,
												slot, chan+1, 
												voltForce[SITE_1][index], 
												3.0, 0.0, 6.5,
   				 								DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT, buffer);
								index++;
							}
						}

						// Wait for Vforce to settle.  The delay can be relative to any slot in
						// the tester, so we use the first selected slot for simplicity.
						// Settling delay in usec
						hdwWait(firstSlot, vforceDelay);

#						if defined(DEBUG_MEASURE_CURRENT_SAMPLES)
                    	FloatM2D result2D(numPins, numSamples, 0.0);
                    	VI.MeasureISamples(testPins, result2D, simVal);
                    	DumpSamplesM2D(result2D);
#						endif
					}
					else
					{
						if (voltForce[SITE_1][0] <= 4.0)
						{
							VI.SetMeasureVRange(testPins, 4.0);
						}
						else
						{
							VI.SetMeasureVRange(testPins, 8.0);
						}

						// avoid passing invalid finalVForce value (likely caused by bad hardware impact on vreadings value)
						for (int nn = 0;nn < numPins; nn++)
						{
							if (irng == 0)
							{
								if (voltForce[SITE_1][nn]  > max_1p5_dac)
								{
									voltForce[SITE_1][nn] = max_1p5_dac;
								}
							}
							else
							{
								if (voltForce[SITE_1][nn]  > max_6p0_dac)
								{
									voltForce[SITE_1][nn] = max_6p0_dac;
								}
							}
						}
				
						VI.ForceV(testPins, voltForce, fvrange);

						// Wait for Vforce to settle.  The delay can be relative to any slot in
						// the tester, so we use the first selected slot for simplicity.
						// Settling delay in usec
						hdwWait(firstSlot, vforceDelay);

#						if defined(DEBUG_MEASURE_CURRENT_SAMPLES)
       	                FloatM2D result2D(numPins, numSamples, 0.0);
                        VI.MeasureISamples(testPins, result2D, simVal);
                    	DumpSamplesM2D(result2D);
#						endif

						FloatM1D vreadings(numPins, 0.0);
#						if (0)	// Do not check alarm to cause cunfusion
						if (i == numTestPoints - 1)
						{
							DPS1DcvUtil::AlarmClear(testIpins);
						}
#						endif
// GenericDlog::DLogPassMessage(TR_NO_INT, TR_NO_INT, 0, "CWLEE: After forceV",  "");

						VI.MeasureVAverage(testPins, vreadings, simVal * loadResistor[i]);

#						if (0)	// Do not check alarm to cause cunfusion
						if (i == numTestPoints - 1)
						{
							if (irng == 4)
							{
								DPS1DcvUtil::AlarmCheck(testIpins, 900, false, true);
							}
							else
							{
								DPS1DcvUtil::AlarmCheck(testIpins, 900);
							}
						}
#						endif

#						if (DEBUG_MESSAGE_ENABLE)
						for (int nn = 0;nn < numPins; nn++)
						{
							printf("CWLEE ch=%d nn=%d voltForce=%e vreading=%e\n", ch, nn, voltForce[SITE_1][nn], vreadings[SITE_1][nn]);
						}
#						endif

						// Calculate compensation and adjust the values of force voltage to satisfy the expected current
						diffVForce = voltForce - vreadings;
						finalVForce = voltForce + diffVForce;

#						if (DEBUG_MESSAGE_ENABLE)
						for (int nn = 0;nn < numPins; nn++)
						{
							printf("CWLEE 0 ch=%d nn=%d fv2=%e R=%e\n", ch, nn, finalVForce[SITE_1][nn], calR[SITE_1][nn]);
						}
#						endif

						// avoid passing invalid finalVForce value (likely caused by bad hardware impact on vreadings value)
						for (int nn = 0;nn < numPins; nn++)
						{
							if (finalVForce[SITE_1][nn] < 0.0)
							{
								finalVForce[SITE_1][nn] = 0.0;
							}

							if (irng == 0)
							{
								if (finalVForce[SITE_1][nn]  > max_1p5_dac)
								{
									finalVForce[SITE_1][nn] = max_1p5_dac;
								}
							}
							else
							{
								if (finalVForce[SITE_1][nn]  > max_6p0_dac)
								{
									finalVForce[SITE_1][nn] = max_6p0_dac;
								}
							}

						}

						if (verbose)
						{
							int index	= 0;
							for (Core::RsrcItemIter rItr(testPinsRsrc); !rItr.atEnd(); ++rItr)
							{
								char	buffer[128];
								int 	chan	= rItr.getInstrRelativeId();
								int 	slot	= rItr.getSlotId();

								sprintf(buffer, "Voltage forced. MI Range=%s, Cal Resistor=%f", rangeNames[irng].c_str(), calR[SITE_1][index]);

								bool check = GenericDlog::DLog(
												(i*1)+(irng*1000) + 500,
												slot, chan+1, 
												finalVForce[SITE_1][index], 
												3.0, 0.0, 6.5,
   				 								DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT, buffer);
								index++;
							}
						}

						VI.ForceV(testPins, finalVForce, fvrange);
					}

#					if (DEBUG_MESSAGE_ENABLE)
					{
						VI.SetMeasureVRange(testPins, 8.0);
						FloatM1D vreadings(numPins, 0.0);
						VI.MeasureVAverage(testPins, vreadings, 0.0);
						printf("CWLEE Voltage reading=%e\n", vreadings[SITE_1][0]);
					}
#					endif // CWLEE

					VI.SetMeasureVRange(testPins, 4.0); // Only set 4.0 V range to measure
					VI.SetMeasureIRange(testPins, iRangeMax[irng]);
					// Wait for Vforce to settle.  The delay can be relative to any slot in
					// the tester, so we use the first selected slot for simplicity.
					// Settling delay in usec
					hdwWait(firstSlot, vforceDelay);
				
					FloatM1D result(numPins, 0.0);
					if (i == numTestPoints - 1)
					{
						DPS1DcvUtil::AlarmClear(testIpins);
					}
					VI.MeasureIAverage(testPins, result, simVal);
					if (i == numTestPoints - 1)
					{
						if (irng == 4)
						{
							DPS1DcvUtil::AlarmCheck(testIpins, 900, false, true);
						}
						else
						{
							DPS1DcvUtil::AlarmCheck(testIpins, 900);
						}
					}

					if (testPoints[i] == 0)
					{
						ConnectToCalBus(testIpins, true);
						if ((irng == 4) || (irng == 5))	// Range 2.0 mA or 200.0 uA
						{
							DPS1DcvUtil::rangeGateControl(testIpins,		false);		// HRNG_FET_SW off
							DPS1DcvUtil::enableLowRangeOutput(testIpins,	true);		// IDDQ_EN on
						}

					}

					if (checkerMode == DCV::calibrate) {
						// Save cal results for further processing.
						if (i == 0)
							calPoint0Result = result;
						else if (i == 1)
							calPoint1Result = result;
						iforce[i] = simVal;
					}

					// Auto-scaling looks bad in this situation, so specify fixed
					// scaling for each current range tested.
					DCV::DLOG_SCALE_ENUM const scaling[NUM_I_RANGES] = {
						DLOG_SCALE_NONE, DLOG_SCALE_NONE,
						DLOG_SCALE_MILLI, DLOG_SCALE_MILLI, DLOG_SCALE_MILLI, 
						DLOG_SCALE_MICRO, DLOG_SCALE_MICRO, };

					if (isVrf)
					{
						int index	= 0;
						for (Core::RsrcItemIter rItr(testPinsRsrc); !rItr.atEnd(); ++rItr)
						{
							int 	chan	= rItr.getInstrRelativeId();
							int 	slot	= rItr.getSlotId();

							ostringstream buff;
							buff << "Measure Current rng=" << setw(5) << rangeNames[irng] << " FV=" << finalVForce[SITE_1][index] << " V";

							bool check = GenericDlog::DLog(
											(i*1)+(irng*1000),
											slot, chan+1, 
											result[SITE_1][index],
											simVal,
											simVal - loLimit * simVal - OffsetLoLimit,
											simVal + hiLimit * simVal + OffsetHiLimit,
											scaling[irng],
											DCV::DLOG_UNIT_AMP, buff.str().c_str());
							index++;
						}
					}
					else
					{
						int index	= 0;
						for (Core::RsrcItemIter rItr(testPinsRsrc); !rItr.atEnd(); ++rItr)
						{
							int 	chan	= rItr.getInstrRelativeId();
							int 	slot	= rItr.getSlotId();

							ostringstream buff;
							buff << "Measure Current rng=" << setw(5) << rangeNames[irng] << " FV=" << finalVForce[SITE_1][index] << " V";

							bool check = GenericDlog::DLog(
											(i*1)+(irng*1000),
											slot, chan+1, 
											result[SITE_1][index],
											simVal,
											simVal - loLimit,
											simVal + hiLimit,
											scaling[irng],
											DCV::DLOG_UNIT_AMP, buff.str().c_str());
							index++;
						}
					}

				}  // for i

				VI.ForceV(testPins, 0.0, vforce[irng]);
	           	VI.Gate(testPins, VI_GATE_OFF_LOZ);  // Gate off as early as possible to reduce heating effect on the load resistor

            	hdwWait(firstSlot, 1000); // CWLEE

				if (checkerMode == DCV::calibrate) {
					// Determine gain and offset.
					FloatS1D offset(numPins, 0.0);
					FloatS1D gain(numPins, 0.0);
					for (int i=0; i < numPins; ++i) {
						// Calculate gain and offset based on the spot-calibrated THCTL force
						// voltage, not based on the testPoints[] values.
						offset[i] = -1.0 * (calPoint0Result[SITE_1][i] - iforce[0]);
						gain[i]   = 1.0 / ((calPoint1Result[SITE_1][i] - calPoint0Result[SITE_1][i]) /
							(iforce[1] - iforce[0]));
					}
					ostringstream buff;
					buff << "offset rng=" << rangeNames[irng] ;

					bool offsetStatus	= true;
					bool gainStatus		= true;

					if (1)
					{
						int index	= 0;
						for (Core::RsrcItemIter rItr(testPinsRsrc); !rItr.atEnd(); ++rItr)
						{
							int 	chan	= rItr.getInstrRelativeId();
							int 	slot	= rItr.getSlotId();

							offsetStatus &= GenericDlog::DLog(
											100000 + (irng*100),
											slot, chan+1, 
											offset[index],
											calOffsetExpect,
											calOffsetExpect - calOffsetLoLimit,
											calOffsetExpect + calOffsetHiLimit,
											DCV::DLOG_SCALE_AUTO,
											DCV::DLOG_UNIT_AMP,
											buff.str().c_str());
							index++;
						}

					}
					else
					{
						offsetStatus = UnisonDlog::DLog(
							/* testID    */ 100000 + (irng*100),
							/* utl_IPinML*/ testIpins,
							/* FloatS1D  */ offset,
							/* expected  */ calOffsetExpect,
							/* loLim     */ calOffsetExpect - calOffsetLoLimit,
							/* hiLim     */ calOffsetExpect + calOffsetHiLimit,
							/* scaling   */ DCV::DLOG_SCALE_AUTO,
							/* units     */ DCV::DLOG_UNIT_AMP,
							/* comment   */ buff.str().c_str(),
							/* numDigits */ DCV::DlogDefaultPrecision,
							/*           */ DCV::STDF_RATIO_LINEAR);
					}
					buff.str("");
					buff.clear();
					buff << "gain rng=" << rangeNames[irng] ;

					if (1)
					{
						int index	= 0;
						for (Core::RsrcItemIter rItr(testPinsRsrc); !rItr.atEnd(); ++rItr)
						{
							int 	chan	= rItr.getInstrRelativeId();
							int 	slot	= rItr.getSlotId();

							gainStatus &= GenericDlog::DLog(
											110000 + (irng*100),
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
							/* testID    */ 110000 + (irng*100),
							/* utl_IPinML*/ testIpins,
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

						int cal_index = 0;

						for (Core::SlotRsrcIter slotItr(testPinsRsrc); !slotItr.atEnd(); ++slotItr) {
							int slot = slotItr.getSlotId();
							Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
							DPS1::DPS1CalData &calData(DPS1::DPS1CalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));
							for (Core::RsrcItemIter rItr(*slotItr); !rItr.atEnd(); ++rItr) {
								int ch = rItr.getInstrRelativeId();
								double coeffs1D[2] = {offset[cal_index], gain[cal_index]};
								Cosmos::ArrayOfDouble coeffs(&coeffs1D[0], 2 /*size*/, false /*rflg*/);
								// The double array is the coefficients C0, C1, etc. (offset, gain).
								// Subscripts are [range][channel], however the DPS1Caldata
								// object indexes the range from 20uA to 8A, while here in the
								// diag we index from 8A to 20uA, so we must reverse the order
								// of the subscript when indexing into the calData object.
								calData.mi.accessElement()[(NUM_I_RANGES-1) - irng][ch].setDArray(coeffs);
								cal_index++;
							}  // for rItr
						}  // for slot
					}  // if offStatus && gainStatus
				}  // if calibrate
			}

			// Open / restore connections that were made above.
			DPS1DcvUtil::setupCalSupportSwitches(iPins,
					CAL_SWITCH_HIGH_DISCONNECT_ALL | CAL_SWITCH_LOW_DISCONNECT_ALL);

            for (Core::RsrcItemIter rItr(testPinsRsrc); !rItr.atEnd(); ++rItr) {
				reg.setResource( *rItr );
	            reg.write(CAL_SW_CSR, (0 | CAL_SW_CSR_HIGH_EN_WE));  // per board
				reg.write(CAL_CONNECT, ((0 << CAL_CONNECT_EN_OFFSET) | CAL_CONNECT_EN_WE));  // per resource
			}  // for rItr

            VI.ForceV(testPins, 0.0, 1.5);  // from gated off state, prepare to test next item using the 0v in 1.5v force range when gate on occurs
            // 1900 usec is the worst-case transition time (calculated), going from 6V to 0V with iSink enabled.
            unsigned const VFORCE_DECAY = 2*1900;  // delay in usec

            // For the high-current ranges, allow the load resistor to cool before
            // moving to the next channel (for better cal accuracy).
            unsigned const resistorDelay[NUM_I_RANGES] = {
                1000, 1000, 100, 100, 0, 0, 0 };  // delay in usec
            hdwWait(firstSlot, max(VFORCE_DECAY, resistorDelay[irng]));
		}  // for ch
	}  // for iRng

	drvMgr->GetDriver("vi")->GetPropertyManager()->SetPropertyValidation(true);

	return status;
}

LTXC::DCVAPI::DiagStatus Dps1CurrentMeasureCommon::Execute(const utl_IPinML& iPins)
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

	Dps1CurrentMeasureCommon::runtest(iPins, checkerMode);   // pass the full pin list
	
	// Return status does not really matter:  the DCV datalogger controls the
	// status displayed in the diag summary, and stored in the PDB.
	return DCVAPI::DIAGSTATUS_PASS;
}

void Dps1CurrentMeasureCommon::TaskCleanup(const utl_IPinML& iPins)
{
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());
	PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

	const Core::Resource testPinsRsrc(iPins.GetFilteredTesterBusResource());
	for (Core::RsrcItemIter rItr(testPinsRsrc); !rItr.atEnd(); ++rItr)
	{
		reg.setResource( *rItr );
		reg.write(CAL_CONNECT, ((0 << CAL_CONNECT_EN_OFFSET) | CAL_CONNECT_EN_WE));  // per resource
	}

	UTL_DRIVER_MANAGER *drvMgr = UTL_DRIVER_MANAGER::GetDriverManager();
	drvMgr->GetDriver("vi")->GetPropertyManager()->SetPropertyValidation(true);

	// Disconnect all cal support switches.
	DPS1DcvUtil::setupCalSupportSwitches(iPins,
			CAL_SWITCH_HIGH_DISCONNECT_ALL | CAL_SWITCH_LOW_DISCONNECT_ALL);

	// Set Measure Source Mux to 0
	DPS1DcvUtil::setMeasureSourceMux(iPins, DPS1DcvUtil::DPS1MeasureCurrent);

	DPS1DcvUtil::outputGateControl(iPins, false /*gate off*/);

	// Lastly, force the driver to sync cache and hardware.  The diag code may
	// have changed hardware settings in a way that invalidates the driver
	// cache.
	VI.SetMeasureVRange(pins, 8.0);
	VI.Gate(pins, VI_GATE_OFF_LOZ);
	VI.ForceV(pins, 0.0, 6.0);
	VI.SetMeasureIRange(pins, 2.0);
	VI.SetClampsI(pins, 10.0e-3);
    VI.SetMeasureSamples(pins, 1);
    VI.SetMeasureDelay(pins, 4.0e-6);
	VI.SetMeasureFilter(pins, VI_FILTER_LOW_PASS, 396000);

}

