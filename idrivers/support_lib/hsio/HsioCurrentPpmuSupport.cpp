/*
 * HSIO_SupportCurrentPpmu.cpp
 *
 *  Created on: Apr 5, 2011
 *      Author: cjones
 */

#include <rtts_macros.h>
#include <HsioCtrl.h>

using namespace UTL;

void
CSerdesCurrentPpmu::Initialize ()
{
    HsioCtrl = CHsioCtrl::GetInstance();
}


void
CSerdesCurrentPpmu::MeasureCurrent(const utl_IPinML& iPins, int pinIndex, FloatM1D& multiValue, double iRange, int averages,
                        ev_RTLS_on_off state, double delay, ev_RTLS_meas_method method)
{
    double sysDelay = 0.0, userDelay = 0.0;
    int  hardwareRngVal = 0;  // BPMUADC float value conversion won't use this value. It is here just to keep record straight.

    if (F_SPECIFIED(delay))
        userDelay = delay;
    hardwareRngVal = SetIRange(iPins, pinIndex, multiValue, iRange, sysDelay);
    HsioCtrl->PPmuNotBusy(iPins, pinIndex, HSIO_CPU_FIFO_NOT_EMPTY | HSIO_ANY_BUSY | HSIO_DAC_BUSY);

    HsioCtrl->DelayMgr->Wait(sysDelay + userDelay);

    if (method == MM_NC) {
        HsioCtrl->PpmuMakeMeasurement(iPins, pinIndex, averages, true, delay, false);
    }
    else if (method == SERIAL) {
        HsioCtrl->PpmuMakeMeasurement(iPins, pinIndex, averages, false, delay, false);
    }
    else { // PARALLEL or GANGED
        HsioCtrl->PpmuMakeMeasurement(iPins, pinIndex, averages, true, delay, false);
//        if (method == GANGED)
//            GangedMeas = true;
    }

    // Readback A/D values
    HsioCtrl->HsioReadWithRange(BPMUADC, iPins, pinIndex, multiValue, (int)hardwareRngVal, HsioIterator::hsio_resource_grp_1 );
}


void
CSerdesCurrentPpmu::SetCurrent(const utl_IPinML& iPins, int pinIndex, const FloatM1D &multiValue, double iRange,
                            double clampLow, double clampHigh, ev_RTLS_on_off state, double userDelay)
{
//    Region_Timer rt("EVe_SerdesCurrentPmu::Execute -- SET_PPMU", __FILE__, __LINE__, this);

    ev_hsio_vcom_mode vcom_mode = HsioCtrl->GetVcomMode(iPins, pinIndex);
    if ((vcom_mode == EV_DCL_E_VCOM_D_PPMU_D) || (vcom_mode == EV_DCL_E_VCOM_D_PPMU_E) ||
                    (vcom_mode == EV_DCL_D_VCOM_D_PPMU_D) || (vcom_mode == EV_DCL_D_VCOM_D_PPMU_E)) {
        bool ppmu_flg = true;

        if (state == APPLY) {
            if (vcom_mode == EV_DCL_D_VCOM_D_PPMU_D)
                HsioCtrl->serdesConnect.ExitDutSafe(iPins, pinIndex);
            ppmu_flg = true;
        }

        DoSetCurrent(iPins, pinIndex, multiValue, iRange, clampLow, clampHigh, state, userDelay);

        if (state == REMOVE) {
            if (vcom_mode == EV_DCL_D_VCOM_D_PPMU_E)
                HsioCtrl->serdesConnect.EnterDutSafe(iPins, pinIndex);
            ppmu_flg = false;
        }

        if ((state == APPLY) || (state == REMOVE))
            HsioCtrl->StateMachine.SetHSIOPpmuFlag(iPins, pinIndex, ppmu_flg);
    }
    else {
        VcomXferCurrentState(iPins, pinIndex,  multiValue, iRange, clampLow, clampHigh, state, userDelay);

    }
}

void
CSerdesCurrentPpmu::DoSetCurrent(const utl_IPinML& iPins, int pinIndex, const FloatM1D &multiValue,
        double iRange, double clampLow, double clampHigh, ev_RTLS_on_off state, double userDelay)
{
//    RTTS_TRACE7(TR_CURRENT_PPMU, "EVe_SerdesCurrentPmu::Execute-SET_PPMU(%d, %g, %g, %g, %g, %d, %g)",
//            (int) iPins.GetPgid(), (double) multiValue, iRange, clampLow, clampHigh, state, userDelay);

    double iForceMin = 0.0;

    double delayValue = 0.0;
    if ((state == POWER_UP) || (state == APPLY) || (state == CONN) || (state == OO_NC) || (state == REMOVE)) {
        // inhibit if connected to DUT
        HsioCtrl->serdesConnect.ToggleInhIfDutConnected(iPins, pinIndex, false);

        if ((multiValue == FloatM1D(0)) && (state != REMOVE) && (state != OO_NC)) {
            // HiZ Mode
            // lowest Current range
            HsioCtrl->HsioWrite(BPMUIRANGE, iPins, pinIndex, (unsigned int)(HSIO_IRANGE_WE | HSIO_8MA_IRANGE), HsioIterator::hsio_resource_grp_1, "w BPMUIRANGE.%d 0x%08x");
            HsioCtrl->HsioWrite(BPMUCFG, iPins, pinIndex, (unsigned int)(0x80 | HSIO_PPMU_VFORCE_MODE | HSIO_PPMU_VMEAS_MODE | HSIO_PPMU_LOOP_ENA), HsioIterator::hsio_resource_grp_1,"w BPMUCFG.%d 0x%08x");

            // gate off PPMU
            HsioCtrl->HsioWrite(BPMUDRVCFG, iPins, pinIndex, (unsigned int) HSIO_PPMUDRV_DIS_CONN, HsioIterator::hsio_resource_grp_1, "w BPMDRVCFG.%d 0x%08x");

            if (TR_DEBUG(EV_CURRENT_PMU, BIT_0, 1)) {
                int regVal = HsioCtrl->GetBFaultRegStatus(iPins, pinIndex);
                fprintf(stderr, "SetVoltMeter BFAULT= 0x%x\n", regVal);
            }

            HsioCtrl->StateMachine.SetHSIOHiZState(iPins, pinIndex, true);

        }
        else {

            // restore back from volmeter mode
            HsioCtrl->RestoreFromVoltMeterMode(iPins, pinIndex);

            if (F_SPECIFIED(clampLow)) {
                HsioCtrl->HsioWrite(BPMUVCL, iPins, pinIndex, clampLow, HsioIterator::hsio_resource_grp_1, "w BPMUVCL.%d %f");
                HsioCtrl->StateMachine.SetHSIOVClampLoVal(iPins, pinIndex, clampLow);

            }
            if (F_SPECIFIED(clampHigh)) {
                HsioCtrl->HsioWrite(BPMUVCH, iPins, pinIndex, clampHigh, HsioIterator::hsio_resource_grp_1, "w BPMUVCH.%d %f");
                HsioCtrl->StateMachine.SetHSIOVClampHiVal(iPins, pinIndex, clampHigh);
            }

            if ((F_SPECIFIED(clampLow)) || (F_SPECIFIED(clampHigh))) {
                HsioCtrl->HsioWrite(BPMUCFG, iPins, pinIndex, (unsigned int)HSIO_PPMU_VCLAMP_ENA, HsioIterator::hsio_resource_grp_1, "w BPMUCFG.%d 0x%08x");
            }

//          In Envision but cause problem when first program ForceI before clampV separately.
//          HsioCtrl->HsioWrite(BPMUIF, iPins, pinIndex, iForceMin, HsioIterator::hsio_resource_grp_1, "w BPMUIF.%d %f");

            if ( multiValue != UTL_VOID ) {

				// set FI Mode
				HsioCtrl->HsioWrite(BPMUCFG, iPins, pinIndex, (unsigned int)HSIO_PPMU_IFORCE_MODE, HsioIterator::hsio_resource_grp_1, "w BPMUCFG.%d 0x%08x");

				if (state != OO_NC) {
					HsioCtrl->HsioWrite(BPMUDRVCFG, iPins, pinIndex, (unsigned int)HSIO_PPMUDRV_CONN, HsioIterator::hsio_resource_grp_1, "w BPMUDRVCFG.%d 0x%08x");
					// commented out in 15.7 HsioCtrl->HsioWrite(BPMUDRVEN, iPins, pinIndex, (unsigned int)0x01, HsioIterator::hsio_resource_grp_1, "w BPMUDRVEN.%d 0x%08x");
				}

				SetIRange(iPins, pinIndex, multiValue, iRange, delayValue);
				SetForceI(iPins, pinIndex, multiValue, delayValue);

				// remote sense mode
				HsioCtrl->HsioWrite(BPMUCFG, iPins, pinIndex, (unsigned int)HSIO_PPMUCFG_SENSE_REMOTE, HsioIterator::hsio_resource_grp_1, "w BPMUCFG.%d 0x%08x");
				HsioCtrl->HsioWrite(BPMUCHDIAG, iPins, pinIndex, (unsigned int)0x1000, HsioIterator::hsio_resource_grp_1, "w BPMUCHDIAG.%d 0x%08x");
            }
        }

        // un-inhibit if was mconnected to DUT
        HsioCtrl->serdesConnect.ToggleInhIfDutConnected(iPins, pinIndex, true);

        if (TR_DEBUG(EV_CURRENT_PMU, BIT_0, 0)) {
            int regVal = HsioCtrl->GetBFaultRegStatus(iPins, pinIndex);
            fprintf(stderr, "SetCurrent BFAULT= 0x%x\n", regVal);
        }

    }

    if (state == REMOVE) {
        HsioCtrl->HsioWrite(BPMUIF, iPins, pinIndex, iForceMin, HsioIterator::hsio_resource_grp_1, "w BPMUIF.%d %f");
        if ((state == REMOVE) || (state == DISCONN) || (state == POWER_DOWN)) {
            HsioCtrl->HsioWrite(BPMUIF, iPins, pinIndex, iForceMin, HsioIterator::hsio_resource_grp_1, "w BPMUIF.%d %f");
            HsioCtrl->HsioWrite(BPMUIRANGE, iPins, pinIndex, (unsigned int)(HSIO_IRANGE_WE | HSIO_8MA_IRANGE), HsioIterator::hsio_resource_grp_1, "w BPMUIRANGE.%d 0x%08x");
            
            HsioCtrl->HsioWrite(BPMUCFG, iPins, pinIndex, (unsigned int)HSIO_PPMU_LOOP_ENA, HsioIterator::hsio_resource_grp_1, "w BPMUCFG.%d 0x%08x");               
        }
        HsioCtrl->HsioWrite(BPMUDRVCFG, iPins, pinIndex, (unsigned int)(HSIO_PPMUDRV_DIS_CONN), HsioIterator::hsio_resource_grp_1, "w BPMUDRVCFG.%d 0x%08x");
        if (TR_DEBUG(EV_CURRENT_PMU, BIT_0, 1)) {
            int regVal = HsioCtrl->GetBFaultRegStatus(iPins, pinIndex);
            fprintf(stderr, "serdes_disconnect_current_ppmu BFAULT= 0x%x\n", regVal);
        }

        HsioCtrl->StateMachine.SetHSIOHiZState(iPins, pinIndex, false);
    }
    HsioCtrl->StateMachine.SetHSIOIFState(iPins, pinIndex, (int) state);

    if (F_SPECIFIED(userDelay)) {
        HsioCtrl->PPmuNotBusy(iPins, pinIndex, HSIO_CPU_FIFO_NOT_EMPTY | HSIO_DAC_BUSY | HSIO_ANY_BUSY);
        HsioCtrl->DelayMgr->Wait(userDelay);
    }
    RTTS_TRACE0(TR_CURRENT_PPMU, "EVe_SerdesCurrentPmu::Execute-SET_PPMU complete");
}


int
CSerdesCurrentPpmu::SetIRange(const utl_IPinML& iPins, int pinIndex, const FloatM1D& multiValue, double iRange, double &delayValue)
{
	int hardwareRngVal = 0; // This is not used when converting the ADC reading at rd_cal_BPMUADC(...) which get the range from a low level register cache
    if (iRange == TR_AUTO_RANGE) {
        HsioCtrl->HsioWrite(BPMUIRANGE, iPins, pinIndex, (unsigned int)(HSIO_IRANGE_WE | HSIO_32MA_IRANGE), HsioIterator::hsio_resource_grp_1, "w BPMUIRANGE.%d 0x%08x");
        
        HsioCtrl->HsioWrite(BPMUCFG, iPins, pinIndex, (unsigned int)HSIO_PPMU_LOOP_ENA, HsioIterator::hsio_resource_grp_1, "w BPMUCFG.%d 0x%08x");        
        delayValue = GetHsioIForceDelay(HSIO_PPMU_IR7_RANGE, TR_NO_FLOAT);
        hardwareRngVal = HSIO_PPMU_IR7_RANGE;
    }
    else if (F_SPECIFIED(iRange)) {
        double curr_range = FLOAT_ABSOLUTE(iRange);
        int rangeIndex = 0;
        for (; rangeIndex < HSIO_MaxIRangeIndex; rangeIndex++)
            if (curr_range <= HSIO_IRangeVals[rangeIndex])
                break;                
        HsioCtrl->HsioWrite(BPMUIRANGE, iPins, pinIndex, (unsigned int)(HSIO_IRANGE_WE | HSIO_IRangeBits[rangeIndex]), HsioIterator::hsio_resource_grp_1, "w BPMUIRANGE.%d 0x%08x");

        unsigned int tightLoop = (rangeIndex > 0) ? (unsigned int)HSIO_PPMU_LOOP_ENA : (unsigned int)HSIO_PPMU_LOOP_DIS;
        HsioCtrl->HsioWrite(BPMUCFG, iPins, pinIndex, tightLoop, HsioIterator::hsio_resource_grp_1, "w BPMUCFG.%d 0x%08x");
        hardwareRngVal = HSIO_IRangeBits[rangeIndex];
        delayValue = GetHsioIForceDelay(HSIO_IRangeBits[rangeIndex], TR_NO_FLOAT);
        
    }
    else {
        // if user has not specified current force range
        // get the current range based on the force value
        double value = TR_NO_FLOAT;
        int tChan = NO_MORE_RESOURCES;
        HsioIterator HsioChanIter(iPins, HsioIterator::hsio_resource_grp_1, ACTIVE_SITES, pinIndex);
        tChan = HsioChanIter.Next();
        if( tChan != NO_MORE_RESOURCES ) {
            UTL::SITE siteIndex = HsioChanIter.GetSite();
            value = multiValue[siteIndex][pinIndex];
            double localIRange = FLOAT_ABSOLUTE(value);
            int rangeIndex = 1;  // since we don't support 8uA force IRange
                                 // if range is not specified, start with 8mA up
            for (; rangeIndex < HSIO_MaxIRangeIndex; rangeIndex++)
                if (localIRange <= HSIO_IRangeVals[rangeIndex])
                    break;
            HsioCtrl->HsioWrite(BPMUIRANGE, iPins, pinIndex, (unsigned int)(HSIO_IRANGE_WE | HSIO_IRangeBits[rangeIndex]), HsioIterator::hsio_resource_grp_1, "w BPMUIRANGE.%d 0x%08x");
            unsigned int tightLoop = (rangeIndex > 0) ? (unsigned int)HSIO_PPMU_LOOP_ENA : (unsigned int)HSIO_PPMU_LOOP_DIS;
            HsioCtrl->HsioWrite(BPMUCFG, iPins, pinIndex, tightLoop, HsioIterator::hsio_resource_grp_1, "w BPMUCFG.%d 0x%08x");
            hardwareRngVal = HSIO_IRangeBits[rangeIndex];
            delayValue = GetHsioIForceDelay(HSIO_IRangeBits[rangeIndex], value);
        }
    }
    return hardwareRngVal;
}

void CSerdesCurrentPpmu::
SetForceI(const utl_IPinML& iPins, int pinIndex, const FloatM1D& multiValue, double delayValue)
{
    if( multiValue != TR_NO_FLOAT ) {
        HsioCtrl->HsioWrite(BPMUIF, iPins, pinIndex, multiValue, HsioIterator::hsio_resource_grp_1, "w BPMUIF.%d %f");
        // todo: no need to wait for HSIO_PPmuNotBusy() here?
        HsioCtrl->DelayMgr->Wait(delayValue); // Set the delay based on the force range
    }
}

double CSerdesCurrentPpmu::
GetHsioIForceDelay(int iRangeBit, double iForce)
{
    const double FIMV_Volt = 1.0;
    double retVal = 0.0;

    if (iForce != TR_NO_FLOAT) {
        retVal = (FIMV_Volt / abs(iForce) * 1.0E-7) + 100.0E-6;
    }
    else {
        switch (iRangeBit) {
            case HSIO_PPMU_IR1_RANGE:
                // 8 uA range
                retVal = (FIMV_Volt / 8.0E-6 * 1.0E-7) + 100.0E-6;
                break;
            case HSIO_PPMU_IR6_RANGE:
                // 8 mA range
                retVal = (FIMV_Volt / 8.0E-3 * 1.0E-7) + 100.0E-6;
                break;
            case HSIO_PPMU_IR7_RANGE:
                // 32 mA range
                retVal = (FIMV_Volt / 32.0E-3 * 1.0E-7) + 100.0E-6;
                break;
            default:
                break;
        }
    }
    return retVal;
}

void
CSerdesCurrentPpmu::VcomXferCurrentState(const utl_IPinML& iPins, int pinIndex, const FloatM1D& value, double iRange,
                            double clampLow, double clampHigh, ev_RTLS_on_off state, double delay)
{
    HSIOEvent event;

    event.ppmu_op = true;
    event.ppmu_fv = false;
    event.iRange = iRange;
    event.clampLow = clampLow;
    event.clampHigh = clampHigh;
    event.state = state;
    event.userDelay = delay;
    event.mvalue = value;

    HsioCtrl->StateMachine.UpdateStateMachine(iPins, pinIndex, event);

}

