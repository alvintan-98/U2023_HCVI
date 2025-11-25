/*
 * HSIO_SupportVoltagePpmu.cpp
 *
 *  Created on: Apr 5, 2011
 *      Author: cjones
 */

#include <rtts_macros.h>
#include <HsioCtrl.h>


void
CSerdesVoltagePpmu::Initialize()
{
    HsioCtrl = CHsioCtrl::GetInstance();
}


void CSerdesVoltagePpmu::SetVoltage(const utl_IPinML& iPins, int pinIndex, const FloatM1D& multiValue, double vRange, double iRange,
                double clampLow, double clampHigh, ev_RTLS_on_off state, double userDelay)
{
    ev_hsio_vcom_mode vcom_mode = HsioCtrl->GetVcomMode(iPins, pinIndex);
    if ((vcom_mode == EV_DCL_E_VCOM_D_PPMU_D) || (vcom_mode == EV_DCL_E_VCOM_D_PPMU_E) ||
        (vcom_mode == EV_DCL_D_VCOM_D_PPMU_D) || (vcom_mode == EV_DCL_D_VCOM_D_PPMU_E)) {

        bool ppmu_flg = true;
        if (state == APPLY) {
            if (vcom_mode == EV_DCL_D_VCOM_D_PPMU_D) HsioCtrl->serdesConnect.ExitDutSafe(iPins, pinIndex);
            ppmu_flg = true;
        }

        DoSetVoltage(iPins, pinIndex, multiValue, vRange, iRange, clampLow, clampHigh, state, userDelay);
        if (state == REMOVE) {
            if (vcom_mode == EV_DCL_D_VCOM_D_PPMU_E) HsioCtrl->serdesConnect.EnterDutSafe(iPins, pinIndex);
            ppmu_flg = false;
        }

        if ((state == APPLY) || (state == REMOVE))
            HsioCtrl->StateMachine.SetHSIOPpmuFlag(iPins, pinIndex, ppmu_flg);
    }
    else {
        VcomXferVoltageState(iPins, pinIndex, multiValue, vRange, iRange, clampLow, clampHigh, state, userDelay);
    }
}

void
CSerdesVoltagePpmu::DoSetVoltage(const utl_IPinML& iPins, int pinIndex, const FloatM1D& multiValue, double vRange, double iRange,
                                    double clampLow, double clampHigh, ev_RTLS_on_off state, double userDelay)
{
//    RTTS_TRACE5(EV_VOLTAGE_PPMU, "EVe_SerdesVoltagePmu::Execute-SET_PPMU(%d, %g, %g, %d, %g)", (int) pin_def, (double) multiValue, iRange, state, userDelay);
    double delayValue = 0.0;
    ev_multi_int32 dummy_multi_rng = 0;

    if ((state == POWER_UP) || (state == APPLY) || (state == CONN) || (state == OO_NC) || (state == REMOVE)) {

        HsioCtrl->RestoreFromVoltMeterMode(iPins, pinIndex);

        HsioCtrl->HsioWrite(BPMUCFG, iPins, pinIndex, (unsigned int) (HSIO_PPMU_LOOP_ENA | HSIO_PPMU_VFORCE_MODE | HSIO_PPMU_IMEAS_MODE), HsioIterator::hsio_resource_grp_1, "w BPMUCFG.%d 0x%08x");

        // set inhibit if connected to DUT
        HsioCtrl->serdesConnect.ToggleInhIfDutConnected(iPins, pinIndex, false);

        SetForceV(iPins,  pinIndex, multiValue, delayValue);
        SetIRange(iPins,  pinIndex, multiValue, iRange, delayValue);

        if (TR_DEBUG(EV_VOLTAGE_PMU, BIT_0, 0)) {
            int reg_val = HsioCtrl->GetBFaultRegStatus(iPins,  pinIndex);
            fprintf(stderr, "serdes_voltage_ppmu irange BFAULT= 0x%x\n", reg_val);
        }

        // un-inhibit if was connected to DUT
        HsioCtrl->serdesConnect.ToggleInhIfDutConnected(iPins, pinIndex, true);

        if (state != OO_NC) {

            HsioCtrl->HsioWrite(BPMUDRVCFG, iPins,  pinIndex, (unsigned int)HSIO_PPMUDRV_CONN, HsioIterator::hsio_resource_grp_1, "w BPMUDRVCFG.%d 0x%08x");
            //commented out in orginal code. evWrite( BPMUDRVEN,  pin_def, 0x1 );

            // remote sense mode
            HsioCtrl->HsioWrite(BPMUCFG, iPins,  pinIndex, (unsigned int)HSIO_PPMUCFG_SENSE_REMOTE, HsioIterator::hsio_resource_grp_1, "w BPMUCFG.%d 0x%08x");
            HsioCtrl->HsioWrite(BPMUCHDIAG, iPins,  pinIndex, (unsigned int)HSIO_CHDIAG_SENSE_REMOTE, HsioIterator::hsio_resource_grp_1, "w BPMUCHDIAG.%d 0x%08x");

            if (TR_DEBUG(EV_VOLTAGE_PMU, BIT_0, 0)) {
                int reg_val = HsioCtrl->GetBFaultRegStatus(iPins, pinIndex);
                fprintf(stderr, "serdes_voltage_ppmu_dis_cfg BFAULT= 0x%x\n", reg_val);
            }

        }
    }

    if (state == REMOVE) {

        // open ppmu connection
        HsioCtrl->HsioWrite(BPMUDRVCFG, iPins,  pinIndex, (unsigned int) HSIO_PPMUDRV_DIS_CONN, HsioIterator::hsio_resource_grp_1, "w BPMUDRVCFG.%d 0x%08x");

        if (TR_DEBUG(EV_VOLTAGE_PMU, BIT_0, 0)) {
            int reg_val = HsioCtrl->GetBFaultRegStatus(iPins,  pinIndex);
            fprintf(stderr, "serdes_voltage_ppmu connect BFAULT= 0x%x\n", reg_val);
        }

    }

    HsioCtrl->StateMachine.SetHSIOVFState(iPins,  pinIndex, (int) state);
    HsioCtrl->StateMachine.SetHSIOHiZState(iPins,  pinIndex, false);

    if (F_SPECIFIED(userDelay)) {
        HsioCtrl->PPmuNotBusy(iPins, pinIndex, HSIO_CPU_FIFO_NOT_EMPTY | HSIO_DAC_BUSY | HSIO_ANY_BUSY);
        HsioCtrl->DelayMgr->Wait(userDelay);
    }

    RTTS_TRACE0(EV_VOLTAGE_PPMU, "EVe_SerdesVoltagePmu::Execute-SET_PPMU complete");

}

void CSerdesVoltagePpmu::MeasureVoltage(const utl_IPinML& iPins, int pinIndex, FloatM1D& multiValue, double vRange, int averages, ev_RTLS_on_off state, double delay, ev_RTLS_meas_method method)
{
    double sysDelay = 0.0;
    double userDelay = 0.0;
    double RetVal;

    if (F_SPECIFIED(delay))
        userDelay = delay;

    sysDelay = GetHsioVForceDelay(0x08);
    HsioCtrl->PPmuNotBusy(iPins, pinIndex, HSIO_CPU_FIFO_NOT_EMPTY | HSIO_ANY_BUSY | HSIO_DAC_BUSY);

    HsioCtrl->DelayMgr->Wait(sysDelay + userDelay);

    // setup and trigger hardware to read AD samples
    if (method == SERIAL) {
        HsioCtrl->PpmuMakeMeasurement(iPins, pinIndex, averages, false, delay, true);
    }
    else {
        HsioCtrl->PpmuMakeMeasurement(iPins, pinIndex, averages, true, delay, true);
    }
    if (TR_DEBUG(EV_VOLTAGE_PMU, BIT_0, 0)) {
        int reg_val = HsioCtrl->GetBFaultRegStatus(iPins, pinIndex);
        fprintf(stderr, "serdes_voltage_ppmu measure BFAULT= 0x%x\n", reg_val);
    }

    HsioIterator HsioChanIter(iPins, HsioIterator::hsio_resource_grp_1, pinIndex);
    int tChan = NO_MORE_RESOURCES;
    while ((tChan = HsioChanIter.Next()) != NO_MORE_RESOURCES) {
        UTL::SITE siteIndex = HsioChanIter.GetSite();
        // read back A/D conversion values
        HsioCtrl->HsioRead(BPMUADC, tChan, RetVal);
        const utl_PinSRec *pinSRec = HsioChanIter.GetPinSRec();
        int   tIdx = pinSRec->GetPinIndex();
// if use simulated ressults in the future
//          double RetVal = EVe_simulated_user_result;
        multiValue[siteIndex][tIdx] = RetVal;
    }

    RTTS_TRACE0(EV_MEASURE_VOLTAGE_PPMU, "EVe_SerdesVoltagePmu::Execute-MEASURE_PPMU complete");
}



void CSerdesVoltagePpmu::SetIRange(const utl_IPinML& iPins, int pinIndex, const FloatM1D& /* multiValue */, double iRange, double &delayValue)
{

        if (iRange == TR_AUTO_RANGE) {
            HsioCtrl->HsioWrite(BPMUIRANGE, iPins, pinIndex, (unsigned int)(HSIO_IRANGE_WE | HSIO_32MA_IRANGE), HsioIterator::hsio_resource_grp_1, "w BPMUIRANGE.%d 0x%08x");
            
            HsioCtrl->HsioWrite(BPMUCFG, iPins, pinIndex, (unsigned int)(HSIO_PPMU_LOOP_ENA), HsioIterator::hsio_resource_grp_1, "w BPMUCFG.%d 0x%08x");
            delayValue = GetHsioVForceDelay(HSIO_PPMU_IR7_RANGE);
        }

        else if (F_SPECIFIED(iRange)) {
            double curr_range = FLOAT_ABSOLUTE(iRange);

            int rangeIdx = 0;
            for (rangeIdx = 0; rangeIdx < HSIO_MaxIRangeIndex; rangeIdx++) {
                if (curr_range <= HSIO_IRangeVals[rangeIdx])
                    break;
            }
            // write i range
            
            HsioCtrl->HsioWrite(BPMUIRANGE, iPins, pinIndex, (unsigned int)(HSIO_IRANGE_WE | HSIO_IRangeBits[rangeIdx]), HsioIterator::hsio_resource_grp_1, "w BPMUIRANGE.%d 0x%08x");

            unsigned int tightLoop = (rangeIdx > 0) ? (unsigned int)(HSIO_PPMU_LOOP_ENA) : (unsigned int)(HSIO_PPMU_LOOP_DIS);
            HsioCtrl->HsioWrite(BPMUCFG, iPins, pinIndex, tightLoop, HsioIterator::hsio_resource_grp_1, "w BPMUCFG.%d 0x%08x");
            delayValue = GetHsioVForceDelay(HSIO_IRangeBits[rangeIdx]);
        }
        else {
            // if user has not specified current force range
            // delay value base comes from IR7 range
            delayValue = GetHsioVForceDelay(HSIO_PPMU_IR7_RANGE);
        }
}

void CSerdesVoltagePpmu::SetForceV(const utl_IPinML& iPins, int pinIndex, const FloatM1D& multiValue, double delayValue)
{
    if( multiValue != TR_NO_FLOAT ) {
        HsioCtrl->HsioWrite(BPMUVF, iPins, pinIndex, multiValue, HsioIterator::hsio_resource_grp_1, "w BPMUVF.%d %f");
        HsioCtrl->PPmuNotBusy(iPins, pinIndex, HSIO_CPU_FIFO_NOT_EMPTY);
        HsioCtrl->DelayMgr->Wait(delayValue); // Set the delay based on the force range
    }
}

double CSerdesVoltagePpmu::GetHsioVForceDelay(int iRangeBit)
{
    // FVMI settling is control by the termination impedance
    // AC coupling cap -> tc is about 10E-6 sec
    // The cap spec error is 5mV. Therefore, settling time is
    // about 10 time constants or 100 usec
    double ret_val = 100E-6;
    return ret_val;
}


void
CSerdesVoltagePpmu::VcomXferVoltageState(const utl_IPinML& iPins, int pinIndex, const FloatM1D& value, double vRange, double iRange,
                double clampLow, double clampHigh, ev_RTLS_on_off state, double userDelay)
{
    HSIOEvent event;

    event.ppmu_op = true;
    event.ppmu_fv = true;
    event.vRange = vRange;
    event.iRange = iRange;
    event.clampLow = clampLow;
    event.clampHigh = clampHigh;
    event.state = state;
    event.userDelay = userDelay;
    event.mvalue = value;

    HsioCtrl->StateMachine.UpdateStateMachine(iPins, pinIndex, event);
}

void
CSerdesVoltagePpmu::EnterVcomMode(const utl_IPinML& iPins, int pinIndex)
{
    HsioIterator HsioChanIter(iPins, HsioIterator::hsio_resource_grp_1, pinIndex);
    int tChan = NO_MORE_RESOURCES;
    while ((tChan = HsioChanIter.Next()) != NO_MORE_RESOURCES) {
        int chanInst = HsioChanIter.GetInstance();
        EnterVcomMode(chanInst, HsioCtrl->StateMachine.GetHSIOVComVal(chanInst));
        EnterVcomMode(chanInst ^ TCHAN_P_N_MAPPING, HsioCtrl->StateMachine.GetHSIOVComVal(chanInst));
    }
}

void
CSerdesVoltagePpmu::EnterVcomMode(int chanInst, double dVcomVal)
{
    evReg.Write(BPMUIRANGE, chanInst, HSIO_IRANGE_WE | HSIO_PPMU_IR7_RANGE);
    
    TR_DEBUG2(EV_HSIO_DEBUG, BIT_24, 0, "w BPMUIRANGE.%d 0x%08x", chanInst, HSIO_IRANGE_WE | HSIO_PPMU_IR7_RANGE);

    // Internal Vsense
    evReg.Write(BPMUCFG, chanInst, HSIO_PPMUCFG_SENSE_LOCAL);
    TR_DEBUG2(EV_HSIO_DEBUG, BIT_24, 0, "w BPMUCFG.%d 0x%08x", chanInst, HSIO_PPMUCFG_SENSE_LOCAL);
    evReg.Write(BPMUCHDIAG, chanInst, HSIO_CHDIAG_SENSE_LOCAL);
    TR_DEBUG2(EV_HSIO_DEBUG, BIT_24, 0, "w BPMUCHDIAG.%d 0x%08x", chanInst, HSIO_CHDIAG_SENSE_LOCAL);

    // set FV Mode, TightLoop
    evReg.Write(BPMUCFG, chanInst, HSIO_PPMU_LOOP_ENA | HSIO_PPMU_VFORCE_MODE);
    TR_DEBUG2(EV_HSIO_DEBUG, BIT_24, 0, "w BPMUCFG.%d 0x%08x", chanInst, HSIO_PPMU_LOOP_ENA | HSIO_PPMU_VFORCE_MODE);

    HsioCtrl->HsioWrite(BPMUVF, chanInst, dVcomVal, "w BPMUVF.%d %f");

    // Config PPMU
    evReg.Write(BPMUDRVCFG, chanInst, HSIO_PPMUDRV_CONN);
    TR_DEBUG2(EV_HSIO_DEBUG, BIT_24, 0, "w BPMUDRVCFG.%d 0x%08x", chanInst, HSIO_PPMUDRV_CONN);
}


void CSerdesVoltagePpmu::ExitVcomMode(int chanInst)
{
    // External Vsense 
    evReg.Write(BPMUCFG, chanInst, HSIO_PPMUCFG_SENSE_REMOTE);
    TR_DEBUG2(EV_HSIO_DEBUG, BIT_24, 0, "w BPMUCFG.%d 0x%08x", chanInst, HSIO_PPMUCFG_SENSE_REMOTE);
    evReg.Write(BPMUCHDIAG, chanInst, HSIO_CHDIAG_SENSE_REMOTE);
    TR_DEBUG2(EV_HSIO_DEBUG, BIT_24, 0, "w BPMUCHDIAG.%d 0x%08x", chanInst, HSIO_CHDIAG_SENSE_REMOTE);

    HsioCtrl->HsioWrite(BPMUIF, chanInst, (double) 0.0, "w BPMUIF.%d %f");

    evReg.Write(BPMUIRANGE, chanInst, HSIO_IRANGE_WE | HSIO_8MA_IRANGE);
    
    TR_DEBUG2(EV_HSIO_DEBUG, BIT_24, 0, "w BPMUIRANGE.%d 0x%08x", chanInst, HSIO_IRANGE_WE | HSIO_8MA_IRANGE);

    HsioCtrl->HsioWrite(BPMUVF, chanInst, (double) 0.0, "w BPMUVF.%d %f");

    // disconnect ppmu
    evReg.Write(BPMUDRVCFG, chanInst, HSIO_PPMUDRV_DIS_CONN);
    TR_DEBUG2(EV_HSIO_DEBUG, BIT_24, 0, "w BPMUDRVCFG.%d 0x%08x", chanInst, HSIO_PPMUDRV_DIS_CONN);
     
    // tightloop
    evReg.Write(BPMUCFG, chanInst, HSIO_PPMU_LOOP_ENA | HSIO_PPMU_VFORCE_MODE | HSIO_PPMU_IMEAS_MODE);
    TR_DEBUG2(EV_HSIO_DEBUG, BIT_24, 0, "w BPMUCFG.%d 0x%08x", chanInst, HSIO_PPMU_LOOP_ENA | HSIO_PPMU_VFORCE_MODE | HSIO_PPMU_IMEAS_MODE);
}

void CSerdesVoltagePpmu::ExitVcomMode(const utl_IPinML& iPins, int pinIndex)
{
    // External Vsense
    HsioCtrl->HsioWrite(BPMUCFG, iPins, pinIndex, (unsigned int) HSIO_PPMUCFG_SENSE_REMOTE, HsioIterator::hsio_resource_grp_1, "w BPMUCFG.%d 0x%08x");
    HsioCtrl->HsioWrite(BPMUCHDIAG, iPins, pinIndex, (unsigned int) HSIO_CHDIAG_SENSE_REMOTE, HsioIterator::hsio_resource_grp_1, "w BPMUCHDIAG.%d 0x%08x");
    HsioCtrl->HsioWrite(BPMUIF, iPins, pinIndex, (double) 0.0, HsioIterator::hsio_resource_grp_1, "w BPMUIF.%d %f");
    HsioCtrl->HsioWrite(BPMUIRANGE, iPins, pinIndex, (unsigned int) HSIO_IRANGE_WE | HSIO_8MA_IRANGE, HsioIterator::hsio_resource_grp_1, "w BPMUIRANGE.%d 0x%08x");
    HsioCtrl->HsioWrite(BPMUVF, iPins, pinIndex, (double) 0.0, HsioIterator::hsio_resource_grp_1, "w BPMVF.%d %f");

    // disconnect ppmu
    HsioCtrl->HsioWrite(BPMUDRVCFG, iPins, pinIndex, (unsigned int) HSIO_PPMUDRV_DIS_CONN, HsioIterator::hsio_resource_grp_1, "w BPMUDRVCFG.%d 0x%08x");
    HsioCtrl->HsioWrite(BPMUCFG, iPins, pinIndex, (unsigned int) HSIO_PPMU_LOOP_ENA | HSIO_PPMU_VFORCE_MODE | EVr_HSIO_PPMU_IMEAS_MODE, HsioIterator::hsio_resource_grp_1, "w BPMUCFG.%d 0x%08x");

}

