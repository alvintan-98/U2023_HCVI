
/*************************************************************************\
* (c) Copyright 2013-2013, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: GX1_TemperatureTest.cpp
//
// History:
//		20130423 Lew Mullen
//			Copied from MPT_BasicTests.cpp
//
//////////////////////////////////////////////////////////////////////////

#include "GX1_Checker.h"                                        // class definition.
#include "dev/PinGroupFilter.h"                                 // PinGroupFilter
#include "core/testerbus/resource/RsrcItemIter.h"
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskParameter
#include "genericDlog.h"                                        // DCV::GenericDlog::
#include "system/diag/SYSTEMDiag.h"                             // UTL::UTL_SYSTEMDIAG
#include "libdiags/DcvUtils/DcvUtils.h"
#include "../common/GX1_DiagUtil.h"
#include "GX1_Check_TestID_Registry.h"

#include <math.h>
#include <map>                                                  // for std::map

#define	TESTING				0
#define	ALWAYS_DISPLAY_TEMP	0									// CWLEE: Debugging usage

using namespace LTXC;
using namespace Core;
using namespace DCV;
using namespace DCVAPI;
using namespace UTL;
using namespace	LTXC::PHX_GX1::SEG1::PE;
using LTXC::Cosmos::MicroSecDelay;

//------------------------------------------------------------------------
// Support functions/variables
//------------------------------------------------------------------------
namespace {
    // verbosity level for debugging
    int verbose=0;
}

//=======================================================================
// Temperature Test
//=======================================================================

/*
** structure to save PE data per slot
*/
// Store the PE temperatures as a map[slot] of map[pe] values
//  slot,    pe, 
std::map<int, std::map<int, double> > peTempMap;

/************************************************************************
 * Check Board Temperature
 ************************************************************************/
static bool CheckBoardTemp(const utl_IPinML& iPins) 
{
    bool testPassed=true;
	// TODO: Use XML limits
    double  minTemp = 5.0;
    double  maxTemp = 70.0;
    double  expTemp = INFINITY;
    double  temp=0;

    PinGroupFilter filterOnePinPerSlot(iPins, 192);	// Select any available channel on the slot
    utl_IPinML onePinPerSlot(filterOnePinPerSlot.PinMLGroup());
	SlotIPinMLMap onePinPerSlotMap(filterOnePinPerSlot.SlotPinMLGroupMap());

	int numDigits = 1;
	SlotIPinMLMap::iterator slotItr;
	for (slotItr = onePinPerSlotMap.begin(); slotItr!= onePinPerSlotMap.end(); slotItr++ )
	{
		int slot = (*slotItr).first;

        temp = UTL_SYSTEMDIAG::GetTempSensor(slot, 0, 35.0);
        testPassed &= GenericDlog::DLog(10, slot, TR_NO_INT, temp, expTemp, minTemp, maxTemp,
			DLOG_SCALE_NONE, DLOG_UNIT_DEGREE, "Output Temperature (i2c 0)", numDigits);

        temp = UTL_SYSTEMDIAG::GetTempSensor(slot, 1, 35.0);
        testPassed &= GenericDlog::DLog(20, slot, TR_NO_INT, temp, expTemp, minTemp, maxTemp,
			DLOG_SCALE_NONE, DLOG_UNIT_DEGREE, "Input Temperature (i2c 1)", numDigits);

    }

    return testPassed;
}

#if 0
/************************************************************************
 * Check FPGA Temperature
 ************************************************************************/
static bool CheckFpgaTemp(const utl_IPinML& iPins, int fpgaTestId) 
{
    int  csrAddr, adrAddr, datAddr, rdData;
    int  adcStart, adcBusy, adcData;
    int  adcBusyTimeout = 10; //TODO
    bool status=true;
    char dlogMsg[125], strMsg[125];
    string fpgaName;
    double  minTemp = 25.0;
    double  maxTemp = 85.0;
    double  temp=0;

    // XPAT:
    if (fpgaTestId == XPAT) {   
        fpgaName = "XPAT";
        csrAddr  = XPAT_XADC_MEAS_CSR;
        adrAddr  = XPAT_XADC_DRP_ADR;
        datAddr  = XPAT_XADC_DRP_DAT;
        adcStart = XPAT_XADC_MEAS_CSR_START;
        adcBusy  = XPAT_XADC_MEAS_CSR_BUSY;
        adcData  = XPAT_XADC_DRP_DAT_DAT;        
    }
    // MPAT:
    else { 
        fpgaName = "MPAT";
        csrAddr  = MPAT_XADC_MEAS_CSR;
        adrAddr  = MPAT_XADC_DRP_ADR;
        datAddr  = MPAT_XADC_DRP_DAT;
        adcStart = MPAT_XADC_MEAS_CSR_START;
        adcBusy  = MPAT_XADC_MEAS_CSR_BUSY;
        adcData  = MPAT_XADC_DRP_DAT_DAT;        
    } 

    // Get resources
    const core::Resource gRsrc(iPins.GetFilteredTesterBusResource());
    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
    Register  &reg(hwc.getRegister());

    //loop on all resources: regFmt=0, bus register, set the right segment
    for (SegmentRsrcIter rItr(gRsrc); !rItr.atEnd(); ++rItr) {

        int segNum=1; //TODO
        int slot = rItr.getSlotId();
        Instrument *instr(TesterBus::InstrumentTable::getInstrumentTable()
                                       .getInstrument(slot));
        RegisterBus &regBus(instr->getRegisterBusByIndex(segNum));
        reg.setRegisterBus(regBus);   

        ////////////////////////////////////////////////////
        // Configure ADC to measure On-chip temperature
        ////////////////////////////////////////////////////
        // Set Config Register #0 address
        int configRegAddr = 0x40;   
        reg.write(adrAddr, configRegAddr);
        snprintf(strMsg, sizeof(strMsg), "Slot %2d: reg=0x%04X, "
                "wrData=0x%08X", slot, adrAddr, configRegAddr);
        DIAG_DEBUG("Set config reg #0 addr", strMsg);

        // Set ADC channel to 0
        int adcChannel = 0x001f0000;
        reg.write(datAddr, adcChannel); 
        snprintf(strMsg, sizeof(strMsg), "Slot %2d: reg=0x%04X, "
                "wrData=0x%08X", slot, datAddr, adcChannel);
        DIAG_DEBUG("Set ADC channel to 0", strMsg);

        // Read back to verify
        if (verbose) {
            rdData = reg.read(datAddr);
            snprintf(strMsg, sizeof(strMsg), "Slot %2d: reg=0x%04X, "
                    "rdData=0x%08X", slot, datAddr, rdData);
            DIAG_DEBUG("Read config reg #0 data", strMsg);
        }

        ///////////////////////////////////////////////////
        // Start the ADC measurement
        ///////////////////////////////////////////////////
        // Enable ADC measurement
        reg.write(csrAddr, adcStart);
        snprintf(strMsg, sizeof(strMsg), "Slot %2d: reg=0x%04X, "
                "wrData=0x%08X", slot, csrAddr, adcStart);
        DIAG_DEBUG("Enable ADC measurement", strMsg);

        // Wait for completion
        int timeout = adcBusyTimeout;
        while (timeout-- && adcBusy) {
            rdData = reg.read(csrAddr);
            adcBusy = rdData & adcBusy;
            snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
                    "rdData=0x%08X, loopCnt=%d", slot, csrAddr, rdData,
                    adcBusyTimeout-timeout);
            DIAG_DEBUG("Check ADC busy bit", dlogMsg);

            // delay 100 usec
            TIME.Wait(100e-6);
        }
        if (timeout <= 0) { // do dlog if timeout
            DCV::GenericDlog::DLog(-1 , NULL, 2, 0, 0, U_HEX32,
                                    "ADC Busy bit has timed out", slot,0);
            return false;
        }

        // Set ADC address for temperature sensor
        int tempAddr = 0x0;
        reg.write(adrAddr, tempAddr);
        snprintf(strMsg, sizeof(strMsg), "Slot %2d: reg=0x%04X, "
                "wrData=0x%08X", slot, adrAddr, tempAddr);
        DIAG_DEBUG("Set ADC addr for temperature", strMsg);

        // Read ADC temperature data
        rdData = reg.read(datAddr);
        snprintf(strMsg, sizeof(strMsg), "Slot %2d: reg=0x%04X, "
                "rdData=0x%08X", slot, datAddr, rdData);
        DIAG_DEBUG("Read ADC temperature data", strMsg);

        // Calculate the temperature (12-bit MSB)
        temp = (((rdData & adcData) >> 4) * 503.975)/4096 - 273.15;
        if (TesterBusIf::isSimMode()) {
            temp = (maxTemp - minTemp) / 2 + minTemp;
        }

        // dlog
        snprintf(dlogMsg, sizeof(dlogMsg), "%s Temperature", 
                fpgaName.c_str());
        status &= GenericDlog::DLog(-1, dlogMsg, temp, minTemp, maxTemp,
                                    U_deg_C, NULL, slot, 0);
    }

    return status;
}
#endif /* 0 */

/************************************************************************
 * Get PE Temperature
 ************************************************************************/
#if 0
static bool GetPeTemp(const utl_IPinML& iPins)
{
    bool status = true;
    double  readTemp= 0.0;

    // Clear structure
    peTempMap.clear();

#if 0
    // Get resources
    PinGroupFilter filtGrpBy8(iPins, 8);
    utl_IPinML pinGrpBy8(filtGrpBy8.PinMLGroup());
    
    const Core::Resource rsrcBy8(pinGrpBy8.GetFilteredTesterBusResource());

    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
    Register  &reg(hwc.getRegister());

    int  regAddr, rdData, wrData;
    double  minTemp = 25.0;
    double  maxTemp = 110.0;

    //loop through all selected pins (regFmt=8, segNum=1).
    for (RsrcItemIter rItr(rsrcBy8); !rItr.atEnd();)
	{
        int slot =rItr.getSlotId();
        int channel = rItr.getInstrRelativeId();
        int peNum = channel / 8;

        // regFmt != 0: Push resource into the context for access.
        HWContext::ResourcePusher pushit(hwc,*rItr );
        reg.setResource(hwc.getResource());

        // Enable thermal monitor (PE_CH_PWR_DN1: bit[15])
        regAddr = PE_CH_PWR_DN1;
        wrData = PE_CH_PWR_DN1_TJ_ON_WE | PE_CH_PWR_DN1_TJ_ON;
        reg.write(regAddr, wrData);
        snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
                "wrData=0x%08X", slot, regAddr, wrData);
        DIAG_DEBUG("Enable thermal monitor", dlogMsg);

        // Set to Chip ground and An-Diag (PE_CH_MON_CTL bits[6:4][2:0])
        regAddr = PE_CH_MON_CTL;
        wrData = PE_CH_MON_CTL_SEL_MON_N_WE |
                 PE_CH_MON_CTL_SEL_MON_N    |
                 PE_CH_MON_CTL_SEL_MON_P_WE |
                 PE_CH_MON_CTL_SEL_MON_P;
        reg.write(regAddr, wrData);
        snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
                "wrData=0x%08X", slot, regAddr, wrData);
        DIAG_DEBUG("Set chip group and An-Diag", dlogMsg);

        // Set to Central-Diag (PE_CH_DIAG bits[4:0])
        regAddr = PE_CH_DIAG;
        wrData = PE_CH_DIAG_SEL_AD_WE | PE_CH_DIAG_SEL_AD;
        reg.write(regAddr, wrData);
        snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
                "wrData=0x%08X", slot, regAddr, wrData);
        DIAG_DEBUG("Set Central-Diag", dlogMsg);

        // Set the sample count. fpga collects the samples, average it
        // apply calibration and return the result to the same register.
        regAddr = PMU_ADC_CSR;
        wrData  = PMU_ADC_CSR_SMPL_WE | PMU_ADC_CSR_SMPL;
        reg.write(regAddr, wrData);
        snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
                "wrData=0x%08X", slot, regAddr, wrData);
        DIAG_DEBUG("Set sample count", dlogMsg);

        // Set the ADC input mux. Select 1 of 12 channels, relative to 
        // current PE & ADC.
        int relativeId = (*rItr).getInstrRelativeId() % MPT_REGFMT_12;
        regAddr = PMU_ADC_CSR;
        wrData  = PMU_ADC_CSR_CH_WE | 
                  ((relativeId<<PMU_ADC_CSR_CH_OFFSET) & PMU_ADC_CSR_CH);
        reg.write(regAddr, wrData);
        snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
                "wrData=0x%08X", slot, regAddr, wrData);
        DIAG_DEBUG("Set test channel", dlogMsg);

        // Start collecting ADC samples and computing averages
        regAddr = PMU_ADC_CSR;
        wrData  = PMU_ADC_CSR_GO;
        reg.write(regAddr, wrData);
        snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
                "wrData=0x%08X", slot, regAddr, wrData);
        DIAG_DEBUG("Start ADC measurement", dlogMsg);

        // Poll on the ADC busy bit to be cleared in LVL_STATUS register
        int adcBusy = 1;
        int timeout = ADC_BUSY_TIMEOUT;
        while (timeout-- && adcBusy) {
            regAddr = LVL_STATUS;
            rdData = reg.read(regAddr);
            adcBusy = rdData & LVL_STATUS_ADC_BUSY;
            snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
                    "rdData=0x%08X, loopCnt=%d", slot, regAddr, adcBusy,
                    ADC_BUSY_TIMEOUT-timeout);
            DIAG_DEBUG("Read ADC busy bit", dlogMsg);

            // delay 100 usec
            TIME.Wait(100e-6);
        }
        if (timeout <= 0) { // do dlog if timeout
            DCV::GenericDlog::DLog(-1 , NULL, 2, 0, 0, U_HEX32,
                                    "ADC Busy bit has timed out", 
                                    slot, channel);
            return false;
        }

        // Read PMU_ADC value
        regAddr = PMU_ADC;
        rdData = (reg.read(regAddr) & PMU_ADC_ADC_READ) >> 
                PMU_ADC_ADC_READ_OFFSET;
        snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
                "rdData=0x%08X", slot, regAddr, rdData);
        DIAG_DEBUG("ADC measured value", dlogMsg);

        // Do the calculation
        readTemp = 24 - (rdData - 2.08) * 1000/5.6;
        if (TesterBusIf::isSimMode()) {
            readTemp = (maxTemp - minTemp) / 2 + minTemp;
        }

        // dlog
        snprintf(dlogMsg, sizeof(dlogMsg), "PE %d Temperature", peNum);
        status &= DCV::GenericDlog::DLog(-1, dlogMsg, readTemp, minTemp, 
                                maxTemp, U_deg_C, NULL, slot, channel);
#endif /* 0 */

		int slot = 2;
		int peNum = 5;
        // Save temperature
		peTempMap[slot][peNum] = readTemp;

#if 0

        peInf.slot               = slot;
        peInf.measTempArr[peNum] = readTemp;   // per PE
        peInf.isMeasured[peNum]  = true;       // this PE is measured
        peInf.numOfPEs           = peNum+1;

        ++rItr;

        if (!rItr.atEnd()) {
            if (slot != rItr.getSlotId()) { 
                peTempVec[slot] = peInf;  
            }
        } else {
            peTempVec.push_back(peInf);  // last one
        }
        
    }

#endif /* 0 */
    return status;
}
#endif /* 0 */

#if 0
/************************************************************************
 * Check PE Temperature
 ************************************************************************/
static bool CheckPeTemp(const utl_IPinML& iPins) 
{
    bool status=true;
    char dlogMsg[128];
    double lowTemp=0.0, highTemp=0.0, worseDelta=0.0;
    double delta1, delta2, delta3;

    // TODO
    double minTempPE_All = 0;
    double maxTempPE_All = 20;
    double minTempPE_SameHeatsink = 0;
    double maxTempPE_SameHeatsink = 10;

    // Get PE temperature
    status &= GetPeTemp(iPins);
    if (!status) {
        return status;
    }

    //---------------------------------------------------------
    // PE 0-1: using the same heatsink 1
    // PE 2-3: using the same heatsink 2
    // PE 4-6: using the same heatsink 3
    //---------------------------------------------------------

    //---------------------------------------------------------
    // Delta between the same heatsink
    //---------------------------------------------------------
    vector<PeInfo>::iterator it;

    // loop on all the slots in the vector and get the temperature
    for (it=peTempVec.begin(); it<peTempVec.end(); it++) {

        // Temperature delta between PE0 and PE1 (shared heatsink 1)
        if ((it->isMeasured[0]) && (it->isMeasured[1])) {
            delta1 = fabs(it->measTempArr[0] - it->measTempArr[1]);
            status &= GenericDlog::DLog(-1, "PE 0-1 delta (heatsink 1)", 
            delta1, minTempPE_SameHeatsink, maxTempPE_SameHeatsink, 
            U_deg_C, NULL, it->slot, 0);
        }

        // Temperature delta between PE2 and PE3 (shared heatsink 2)
        if ((it->isMeasured[2]) && (it->isMeasured[3])) {
            delta2 = fabs(it->measTempArr[2] - it->measTempArr[3]);
            status &= GenericDlog::DLog(-1, "PE 2-3 delta (heatsink 2)", 
            delta2, minTempPE_SameHeatsink, maxTempPE_SameHeatsink, 
            U_deg_C, NULL, it->slot, 0);
        }
        
        // Temperature delta between PE4, 5 and 6 (shared heatsink 3)
        bool firstTime=true; //use this to initialize the low and high temp
        int  peCnt=0;        //use this to count PEs sharing the heatsink 3
        for (int i=4; i<=6; i++) {
            if (it->isMeasured[i]) {
                peCnt++;
                if (firstTime) { 
                    lowTemp  = it->measTempArr[i];
                    highTemp = it->measTempArr[i];
                    firstTime = false;
                }
                else {
                    // set the lowest temp
                    if (lowTemp > it->measTempArr[i]) {
                        lowTemp = it->measTempArr[i];
                    }
                    // set the highest temp
                    if (highTemp < it->measTempArr[i]) { 
                        highTemp = it->measTempArr[i]; 
                    }
                }
            }
        }

        // Check only if heatsink 3 has two or three PEs 
        if (peCnt >= 2) {
            delta3 = highTemp - lowTemp;
            status &= GenericDlog::DLog(-1, "PE 4-6 delta (heatsink 3)", 
            delta3, minTempPE_SameHeatsink, maxTempPE_SameHeatsink, 
            U_deg_C, NULL, it->slot, 0);
        }
    }

    //---------------------------------------------------------
    // The worse delta between different heatsinks
    //---------------------------------------------------------
    // loop on all the slots in the vector and get the temperature
    for (it=peTempVec.begin(); it<peTempVec.end(); it++) {
        //use this to initialize the low and high temp
        bool firstTime=true;

        for ( int i=0; i<it->numOfPEs; i++) {
            if (it->isMeasured[i]) {
                // Initialize lowTemp and highTemp with the first measured
                if (firstTime) { 
                    lowTemp  = it->measTempArr[i];
                    highTemp = it->measTempArr[i];
                    firstTime = false;
                }
                else {
                    // set the lowest temp
                    if (lowTemp > it->measTempArr[i]) {
                        lowTemp = it->measTempArr[i];
                    }
                    // set the highest temp
                    if (highTemp < it->measTempArr[i]) { 
                        highTemp = it->measTempArr[i]; 
                    }
                }
            }
        }

        if (it->numOfPEs > 2) { //if more than two heatsinks
            worseDelta = highTemp - lowTemp;
            snprintf(dlogMsg, sizeof(dlogMsg), "PE 0-%d worse delta",
                    it->numOfPEs-1);
            status &= GenericDlog::DLog(-1, dlogMsg, worseDelta, 
                minTempPE_All, maxTempPE_All, U_deg_C, NULL, it->slot, 0);
        }
    }

    return status;
}
#endif /* 0 */

//=======================================================================
// GX1_TemperatureTest::Execute()
//=======================================================================
LTXC::DCVAPI::DiagStatus GX1_TemperatureTest::Execute(const utl_IPinML& iPins)
{
    bool		testPassed(true);
    
	int			pin_count = iPins.GetNumPins();

	FloatS1D	meas0(pin_count, 5000.0);
	FloatS1D	meas1(pin_count, 5000.0);

    // Log test title
    GenericDlog::useRegistry(GX1_ck_Registry);
    GenericDlog::DLogTestTitle("GX1 Temperature Chk"); 

    // Get task parameters
    DiagSupportLib::GetCharParameter("Verbose", verbose);

    // Check CPI temperature sensors
#if (0)
    testPassed &= CheckBoardTemp(iPins);
#else

   	PinML allPin = UTL_GetPinMLFromPgid(iPins.GetPgid());

	GX1DcvUtil::setMvMi(iPins, 0);		// MV

	// Disconnect from cal bus
	GX1DcvUtil::connectPeCalBusSenseToAdc(iPins, false);
	GX1DcvUtil::connectPpmuToPeCalBusSense(iPins, false);

	// Set driver off
	DIGITAL.SetDriveMode(allPin, DIGITAL_DRV_MODE_OFF);

	// Turn on PMU power
	DcvUtils::RegWrite(iPins, PWRCTL, PWRCTL_PMU_ENA_WE | PWRCTL_PMU_ENA, verbose, 100);

#if (TESTING)
	GX1DcvUtil::selectAdcMeasTarget(iPins, DriverToAdc, 4,		// Drive Temp_Vb
										   DriverToAdc, 4);		// Drive Temp_Va;
#else
	GX1DcvUtil::selectAdcMeasTarget(iPins, PpmuToAdc, PMU_MH_GND_REF,
                    		               PpmuToAdc, PMU_GND_REF);
#endif // TESTING 

	MicroSecDelay::wait(500);

	GX1DcvUtil::readADCVoltageMeasure(iPins, 100, meas0, 0, false);

#	if (0)
	for (int i= 0; i < pin_count; i++)
	{
		printf("%d: m0=%f\n", i, meas0[i]);
	}
	GenericDlog::DLog(0, "test 1", 0, 0, 0, U_INT, "", 0, 0);	// Debug statement
#	endif

#if (TESTING)
	GX1DcvUtil::selectAdcMeasTarget(iPins, PpmuToAdc, PMU_MH_GND_REF,
                    		               PpmuToAdc, PMU_GND_REF);
#else
	GX1DcvUtil::selectAdcMeasTarget(iPins, DriverToAdc, 4,		// Drive Temp_Vb
										   DriverToAdc, 4);		// Drive Temp_Va;
#endif // TESTING 

	MicroSecDelay::wait(500);
	GX1DcvUtil::readADCVoltageMeasure(iPins, 100, meas1, 0, false);

#	if (0)
	for (int i= 0; i < pin_count; i++)
	{
		printf("%d: m0=%f\n", i, meas1[i]);
	}
	GenericDlog::DLog(0, "test 2", 0, 0, 0, U_INT, "", 0, 0);	// Debug statement
#	endif

	const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

	int index 	= 0;
	for (RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
	{
		//bool	data_check;
		int 	slot = rItr.getSlotId();
		int		chan = rItr.getInstrRelativeId();

#if (0)
		// CWLEE: This is a temp section. It will be deleted when FPGA is fixed.
		if (meas0[index] < -9.9)
		{
			meas0[index] = 0.0;
		}
#		endif

#if (TESTING)
		double	temp = 1987 * (meas0[index] - meas1[index]) -273;
#else
		double	temp = 1987 * (meas1[index] - meas0[index]) -273;
#endif

#		if (ALWAYS_DISPLAY_TEMP)
		printf("s=%d ch=%d temp=%f\n", slot, chan, temp);
#		endif
		/*data_check =*/ GenericDlog::DLog((chan / 64) * 10, "Channel Temperature", temp, 10.0, 120.0, U_deg_C, "", slot, chan);
		index++;
	}

#endif

#if 0
	TODO: Use the config Instrument * to determine which FPGA's and Spear's are present,
	then test the ones that actually exist.

    // Check XPAT temperature
    testPassed &= CheckFpgaTemp(iPins, XPAT);

    // Check MPAT temperature
    testPassed &= CheckFpgaTemp(iPins, MPAT);

    // Check PE temperature
    testPassed &= CheckPeTemp(iPins, enableComparison);
#endif /* 0 */

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

//=======================================================================
// HeatSinkTest::Execute()
//=======================================================================
LTXC::DCVAPI::DiagStatus HeatSinkTest::Execute(const utl_IPinML& iPins)
{
    bool testPassed(true);
    
    // Log test title
    GenericDlog::useRegistry(GX1_ck_Registry);
    GenericDlog::DLogTestTitle("HeatSink"); 

    // Get task parameters
    DiagSupportLib::GetCharParameter("Verbose", verbose);

    // Check CPI temperature sensors
    testPassed &= CheckBoardTemp(iPins);

#if 0
    // Check XPAT temperature
    testPassed &= CheckFpgaTemp(iPins, XPAT);

    // Check MPAT temperature
    testPassed &= CheckFpgaTemp(iPins, MPAT);

	// TODO: Add a parameter to enable Temperature comparison between Spear's (= Heat Sink Test)
	bool enableComparison(false);

    // Check PE temperature
    testPassed &= CheckPeTemp(iPins, enableComparison);
#endif /* 0 */

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

//=======================================================================
// Spearless_TemperatureTest::Execute()
//=======================================================================
LTXC::DCVAPI::DiagStatus Spearless_TemperatureTest::Execute(const utl_IPinML& iPins)
{
    bool testPassed(true);
    
    // Log test title
    GenericDlog::useRegistry(GX1_ck_Registry);
    GenericDlog::DLogTestTitle("Spearless Temperature"); 

    // Get task parameters
    DiagSupportLib::GetCharParameter("Verbose", verbose);

    // Check CPI temperature sensors
    testPassed &= CheckBoardTemp(iPins);

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

