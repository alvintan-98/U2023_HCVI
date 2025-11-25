/*
 * HSIO_StateMachine.cpp
 *
 *  Created on: Apr 6, 2011
 *      Author: cjones
 */

#include "HsioCtrl.h"

using namespace UTL;

/* *****************************************************************************/

HSIOEvent::HSIOEvent( const HSIOEvent &src )
{
    dut_op     = src.dut_op;
    dut_flg    = src.dut_flg;
    vcom_op    = src.vcom_op;
    vcom_flg   = src.vcom_flg;
    ppmu_op    = src.ppmu_op;
    ppmu_fv    = src.ppmu_fv;
    vRange    = src.vRange;
    iRange    = src.iRange;
    clampLow   = src.clampLow;
    clampHigh   = src.clampHigh;
    state      = src.state;
    userDelay = src.userDelay ;
    mvalue     = src.mvalue;
}



HSIOEvent::HSIOEvent( bool idut_op, bool idut_flg, bool ivcom_op, bool ivcom_flg, bool ippmu_op,
            bool ippmu_fv, double iv_range, double ii_range, double iclamp_lo, double iclamp_hi,
            int istate, double  iuser_delay, FloatM1D imvalue ):
    dut_op(idut_op), dut_flg(idut_flg),
    vcom_op(ivcom_op), vcom_flg(ivcom_flg), ppmu_op(ippmu_op),
    ppmu_fv(ippmu_fv), vRange(iv_range), iRange(ii_range),
    clampLow(iclamp_lo), clampHigh(iclamp_hi), state(istate),
    userDelay(iuser_delay), mvalue(imvalue)
{

}


int
HSIOEvent::GetEventNum() const
{
    int nreslt = 0;

    nreslt = (dut_op << 0x2) | (vcom_op << 0x1) | ppmu_op;
    nreslt = nreslt & (BIT_2 | BIT_1 | BIT_0);
    return (nreslt);
}

/* *************************************************************************** */

////////////////////////////////////////////////////////////////////////////////////////////
int
HSIO_No_Op(const utl_IPinML& iPins, int pinIndex, const HSIOEvent &src)
{
    int e_num = src.GetEventNum();
    bool invalidFlg = false;

    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "HSIO_No_Op pinIndex=%d e_num=%d", pinIndex, e_num);

    if ((e_num != 1) || (e_num != 2) || (e_num != 4))
        invalidFlg = true;

    tr_assert(invalidFlg == true);
    return EV_DCL_D_VCOM_D_PPMU_D;
}

int
HSIO_s_0_event_1(const utl_IPinML& iPins, int pinIndex, const HSIOEvent &src)
{
    CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();
    int rtn = 0;
    TR_DEBUG1(EV_HSIO_DEBUG, BIT_1, 0, "HSIO_s_0_event_1 pinIndex=$d", pinIndex);

    if (src.state == APPLY) {
        rtn = EV_DCL_D_VCOM_D_PPMU_E;
        HsioCtrl->serdesConnect.ExitDutSafe(iPins, pinIndex);
    }

    else if (src.state == REMOVE)
        rtn = EV_DCL_D_VCOM_D_PPMU_D;

    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "HSIO_s_0_event_1 pinIndex=%d rtn=%d", pinIndex, rtn);

    if (src.ppmu_fv) {
        HsioCtrl->serdesVoltagePpmu.DoSetVoltage(iPins, pinIndex, src.mvalue,
                src.vRange, src.iRange, src.clampLow, src.clampHigh, (ev_RTLS_on_off)(src.state), src.userDelay);
    }
    else {
        HsioCtrl->serdesCurrentPpmu.DoSetCurrent(iPins, pinIndex, src.mvalue,
                src.iRange, src.clampLow, src.clampHigh, (ev_RTLS_on_off) src.state, src.userDelay);
    }

    return rtn;
}

int
HSIO_s_0_event_2(const utl_IPinML& iPins, int pinIndex, const HSIOEvent &src)
{
    CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();

    int rtn = 0;
    if (src.vcom_flg) {
        HsioIterator HsioChanIter(iPins, HsioIterator::hsio_resource_grp_1, pinIndex);
        int tChan = NO_MORE_RESOURCES;
        while ((tChan = HsioChanIter.Next()) != NO_MORE_RESOURCES) {
            int tAdjChanInst = HsioChanIter.GetInstance() ^ TCHAN_P_N_MAPPING;
            HsioCtrl->StateMachine.SetHSIOVComFlag(tAdjChanInst, true);
        }
        rtn = EV_DCL_D_VCOM_E_PPMU_D;
    }
    else
        rtn = EV_DCL_D_VCOM_D_PPMU_D;

    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "HSIO_s_0_event_2 pinIndex=%d rtn=%d", pinIndex, rtn);

    return rtn;
}

int
HSIO_s_0_event_4(const utl_IPinML& iPins, int pinIndex, const HSIOEvent &src)
{
    CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();
    int rtn = 0;
    if (src.dut_flg) {
        HsioCtrl->serdesConnect.ExitDutSafe(iPins, pinIndex);
        HsioCtrl->serdesConnect.ConnectPins(iPins, pinIndex, EV_SERDES_DCL, src.userDelay);
        rtn = EV_DCL_E_VCOM_D_PPMU_D;
    }
    else {
        rtn = EV_DCL_D_VCOM_D_PPMU_D;
    }

    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "HSIO_s_0_event_4 pinIndex=%d rtn=%d", pinIndex, rtn);

    return rtn;
}

int
HSIO_s_1_event_1(const utl_IPinML& iPins, int pinIndex, const HSIOEvent &src)
{
    CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();
    TR_DEBUG1(EV_HSIO_DEBUG, BIT_1, 0, "HSIO_s_1_event_1 pinIndex=%d", pinIndex);

    int rtn = 0;
    if (src.ppmu_fv) {
        HsioCtrl->serdesVoltagePpmu.DoSetVoltage(iPins, pinIndex, src.mvalue,
                src.vRange, src.iRange, src.clampLow, src.clampHigh, (ev_RTLS_on_off)(src.state), src.userDelay);
    }
    else {
        HsioCtrl->serdesCurrentPpmu.DoSetCurrent(iPins, pinIndex, src.mvalue, src.iRange, src.clampLow,
                        src.clampHigh, (ev_RTLS_on_off) src.state, src.userDelay);
    }

    if (src.state == APPLY)
        rtn = EV_DCL_D_VCOM_D_PPMU_E;
    else if (src.state == REMOVE) {
        HsioCtrl->serdesConnect.EnterDutSafe( iPins, pinIndex);
        rtn = EV_DCL_D_VCOM_D_PPMU_D;
    }

    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "HSIO_s_1_event_1 pinIndex=%d rtn=%d", pinIndex, rtn);

    return rtn;
}

int
HSIO_s_1_event_2(const utl_IPinML& iPins, int pinIndex, const HSIOEvent &src)
{
    CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();
    TR_DEBUG1(EV_HSIO_DEBUG, BIT_1, 0, "HSIO_s_1_event_2 pinIndex=%d", pinIndex);
    int rtn = 0;
    if (src.vcom_flg) {
        HsioIterator HsioChanIter(iPins, HsioIterator::hsio_resource_grp_1, pinIndex);
        int tChan = NO_MORE_RESOURCES;
        while ((tChan = HsioChanIter.Next()) != NO_MORE_RESOURCES) {
            int tAdjChanInst = HsioChanIter.GetInstance() ^ TCHAN_P_N_MAPPING;
            HsioCtrl->StateMachine.SetHSIOVComFlag(tAdjChanInst, true);
        }
        rtn = EV_DCL_D_VCOM_E_PPMU_E;
    }
    else
        rtn = EV_DCL_D_VCOM_D_PPMU_E;

    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "HSIO_s_1_event_2 pinIndex=%d rtn=%d", pinIndex, rtn);

    return rtn;
}

int
HSIO_s_1_event_4(const utl_IPinML& iPins, int pinIndex, const HSIOEvent &src)
{
    CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();
    TR_DEBUG1(EV_HSIO_DEBUG, BIT_1, 0, "HSIO_s_1_event_d pinIndex=%d", pinIndex);
    int rtn = 0;
    if (src.dut_flg) {
        HsioCtrl->serdesConnect.ConnectPins(iPins, pinIndex, EV_SERDES_DCL, src.userDelay);
        rtn = EV_DCL_E_VCOM_D_PPMU_E;
    }
    else {
        rtn = EV_DCL_D_VCOM_D_PPMU_E;
    }
    return rtn;
}

int
HSIO_s_2_event_1(const utl_IPinML& iPins, int pinIndex, const HSIOEvent &src)
{
    CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();
    int rtn = 0;

    if (src.state == APPLY) {
        HsioCtrl->serdesConnect.ExitDutSafe( iPins, pinIndex);

        HsioIterator HsioChanIter(iPins, HsioIterator::hsio_resource_grp_1, pinIndex);
        int tChan = NO_MORE_RESOURCES;
        // exit vcom enter ppmu active CB
        while ((tChan = HsioChanIter.Next()) != NO_MORE_RESOURCES) {
            evReg.Write(BPMUCFG, tChan, HSIO_PPMUCFG_SENSE_REMOTE);
            TR_DEBUG2(EV_HSIO_DEBUG, BIT_24, 0, "w BPMUCFG.%d 0x%08x", HsioChanIter.GetInstance(), HSIO_PPMUCFG_SENSE_REMOTE);
            evReg.Write(BPMUCHDIAG, tChan, HSIO_CHDIAG_SENSE_REMOTE);
            TR_DEBUG2(EV_HSIO_DEBUG, BIT_24, 0, "w BPMUCHDIAG.%d 0x%08x", HsioChanIter.GetInstance(), HSIO_CHDIAG_SENSE_REMOTE);
        }

        if (src.ppmu_fv) {
            HsioCtrl->serdesVoltagePpmu.DoSetVoltage(iPins, pinIndex, src.mvalue,
                    src.vRange, src.iRange, src.clampLow, src.clampHigh, (ev_RTLS_on_off)(src.state), src.userDelay);
        }
        else {
            HsioCtrl->serdesCurrentPpmu.DoSetCurrent(iPins, pinIndex, src.mvalue,
                    src.iRange, src.clampLow, src.clampHigh, (ev_RTLS_on_off) src.state, src.userDelay);
        }
        rtn = EV_DCL_D_VCOM_E_PPMU_E;
    }
    else if (src.state == OO_NC) {
        rtn = EV_DCL_D_VCOM_E_PPMU_D;
    }
    else if (src.state == REMOVE) {
        rtn = EV_DCL_D_VCOM_E_PPMU_D;
    }

    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "HSIO_s_2_event_1 pinIndex=%d rtn=%d", pinIndex, rtn);

    return rtn;
}

int
HSIO_s_2_event_2(const utl_IPinML& iPins, int pinIndex, const HSIOEvent &src)
{
    CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();
    int rtn = 0;
    if (src.vcom_flg) {
        rtn = EV_DCL_D_VCOM_E_PPMU_D;
    }
    else {
        HsioIterator HsioChanIter(iPins, HsioIterator::hsio_resource_grp_1, pinIndex);
        int tChan = NO_MORE_RESOURCES;
        while ((tChan = HsioChanIter.Next()) != NO_MORE_RESOURCES) {
            int tAdjChanInst = HsioChanIter.GetInstance() ^ TCHAN_P_N_MAPPING;
            HsioCtrl->StateMachine.SetHSIOVComFlag(tAdjChanInst, false);
        }
        rtn = EV_DCL_D_VCOM_D_PPMU_D;
    }

    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "HSIO_s_2_event_2 pinIndex=%d rtn=%d", pinIndex, rtn);

    return rtn;
}

int
HSIO_s_2_event_4(const utl_IPinML& iPins, int pinIndex, const HSIOEvent &src)
{
    CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();

    TR_DEBUG1(EV_HSIO_DEBUG, BIT_1, 0, "HSIO_s_2_event_d pinIndex=%d", pinIndex);
    int rtn = 0;
    if (src.dut_flg) {
        HsioCtrl->serdesConnect.ExitDutSafe( iPins, pinIndex);
        HsioCtrl->serdesConnect.ConnectPins(iPins, pinIndex, EV_SERDES_DCL, src.userDelay);
        rtn = EV_DCL_E_VCOM_E_PPMU_D;
    }
    else {
        rtn = EV_DCL_D_VCOM_E_PPMU_D;
    }

    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "HSIO_s_2_event_4 pinIndex=%d rtn=%d", pinIndex, rtn);

    return rtn;
}

int
HSIO_s_3_event_1(const utl_IPinML& iPins, int pinIndex, const HSIOEvent &src)
{
    CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();
   TR_DEBUG1(EV_HSIO_DEBUG, BIT_1, 0, "HSIO_s_3_event_1 pinIndex=%d", pinIndex);
    int rtn = 0;

    if (src.ppmu_fv) {
        HsioCtrl->serdesVoltagePpmu.DoSetVoltage(iPins, pinIndex, src.mvalue,
            src.vRange, src.iRange, src.clampLow, src.clampHigh, (ev_RTLS_on_off)(src.state), src.userDelay);
    }
    else {
        HsioCtrl->serdesCurrentPpmu.DoSetCurrent(iPins, pinIndex, src.mvalue,
            src.iRange, src.clampLow, src.clampHigh, (ev_RTLS_on_off) src.state, src.userDelay);
    }

    if ((src.state == APPLY) || (src.state == OO_NC)) {
        rtn = EV_DCL_D_VCOM_E_PPMU_E;
    }
    else if (src.state == REMOVE) {
        // exit ppmu active and enter dut safe
        HsioCtrl->serdesConnect.EnterDutSafe(iPins, pinIndex);
        rtn = EV_DCL_D_VCOM_E_PPMU_D;
    }

    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "HSIO_s_3_event_1 pinIndex=%d rtn=%d", pinIndex, rtn);

    return rtn;
}

int
HSIO_s_3_event_2(const utl_IPinML& iPins, int pinIndex, const HSIOEvent &src)
{
    CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();
    int rtn = 0;
    if (src.vcom_flg) {
        rtn = EV_DCL_D_VCOM_E_PPMU_E;
    }
    else {
        HsioIterator HsioChanIter(iPins, HsioIterator::hsio_resource_grp_1, pinIndex);
        int tChan = NO_MORE_RESOURCES;
        while ((tChan = HsioChanIter.Next()) != NO_MORE_RESOURCES) {
            int tAdjChanInst = HsioChanIter.GetInstance() ^ TCHAN_P_N_MAPPING;
            HsioCtrl->StateMachine.SetHSIOVComFlag(tAdjChanInst, false);
        }
        rtn = EV_DCL_D_VCOM_D_PPMU_E;
    }

    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "HSIO_s_3_event_2 pinIndex=%d rtn=%d", pinIndex, rtn);

    return rtn;
}

int
HSIO_s_3_event_4(const utl_IPinML& iPins, int pinIndex, const HSIOEvent &src)
{
    CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();
    TR_DEBUG1(EV_HSIO_DEBUG, BIT_1, 0, "HSIO_s_3_event_d pinIndex=%d", pinIndex);
    int rtn = 0;
    if (src.dut_flg) {
        HsioCtrl->serdesConnect.ConnectPins(iPins, pinIndex, EV_SERDES_DCL, src.userDelay);
        rtn = EV_DCL_E_VCOM_E_PPMU_E;
    }
    else {
        rtn = EV_DCL_D_VCOM_E_PPMU_E;
    }

    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "HSIO_s_3_event_4 pinIndex=%d rtn=%d", pinIndex, rtn);

    return rtn;
}

////////////////////////////////////////////////////////////

int
HSIO_s_4_event_1(const utl_IPinML& iPins, int pinIndex, const HSIOEvent &src)
{
    CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();
    int rtn = 0;
    if (src.ppmu_fv) {
        HsioCtrl->serdesVoltagePpmu.DoSetVoltage(iPins, pinIndex, src.mvalue,
                src.vRange, src.iRange, src.clampLow, src.clampHigh, (ev_RTLS_on_off)(src.state), src.userDelay);
    }
    else {
        HsioCtrl->serdesCurrentPpmu.DoSetCurrent(iPins, pinIndex, src.mvalue,
                src.iRange, src.clampLow, src.clampHigh, (ev_RTLS_on_off) src.state, src.userDelay);
    }

    if (src.state == APPLY)
        rtn = EV_DCL_E_VCOM_D_PPMU_E;
    else if (src.state == REMOVE)
        rtn = EV_DCL_E_VCOM_D_PPMU_D;

    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "HSIO_s_4_event_1 pinIndex=%d rtn=%d", pinIndex, rtn);

    return rtn;
}

int
HSIO_s_4_event_2(const utl_IPinML& iPins, int pinIndex, const HSIOEvent &src)
{
    CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();
    int rtn = 0;
    if (src.vcom_flg) {
        HsioIterator HsioChanIter(iPins, HsioIterator::hsio_resource_grp_1, pinIndex);
        int tChan = NO_MORE_RESOURCES;
        while ((tChan = HsioChanIter.Next()) != NO_MORE_RESOURCES) {
            int chanInst = HsioChanIter.GetInstance();
            HsioCtrl->serdesVoltagePpmu.EnterVcomMode(chanInst, HsioCtrl->StateMachine.GetHSIOVComVal(chanInst));
            HsioCtrl->serdesVoltagePpmu.EnterVcomMode(chanInst ^ TCHAN_P_N_MAPPING, HsioCtrl->StateMachine.GetHSIOVComVal(chanInst));
            HsioCtrl->StateMachine.SetHSIOVComState(chanInst ^ TCHAN_P_N_MAPPING, (char) EV_DCL_E_VCOM_E_PPMU_D);
        }
        rtn = EV_DCL_E_VCOM_E_PPMU_D;
    }
    else
        rtn = EV_DCL_E_VCOM_D_PPMU_D;

    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "HSIO_s_4_event_2 pinIndex=%d rtn=%d", pinIndex, rtn);

    return rtn;
}

int
HSIO_s_4_event_4(const utl_IPinML& iPins, int pinIndex, const HSIOEvent &src)
{
    CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();
    int rtn = 0;
    if (src.dut_flg) {
        rtn = EV_DCL_E_VCOM_D_PPMU_D;
    }
    else {
        rtn = EV_DCL_D_VCOM_D_PPMU_D;
        HsioCtrl->serdesConnect.EnterDutSafe( iPins, pinIndex);
        // commented out in orginal code
        //HsioCtrl->DisconnectPins( iPins, EV_SERDES_DCL, src.userDelay );
    }

    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "HSIO_s_4_event_4 pinIndex=%d rtn=%d", pinIndex, rtn);

    return rtn;
}

int
HSIO_s_5_event_1(const utl_IPinML& iPins, int pinIndex, const HSIOEvent &src)
{
    CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();
    int rtn = 0;

    if (src.ppmu_fv) {
        HsioCtrl->serdesVoltagePpmu.DoSetVoltage(iPins, pinIndex, src.mvalue,
                src.vRange, src.iRange, src.clampLow, src.clampHigh, (ev_RTLS_on_off)(src.state), src.userDelay);
    }
    else {
        HsioCtrl->serdesCurrentPpmu.DoSetCurrent(iPins, pinIndex, src.mvalue,
                src.iRange, src.clampLow, src.clampHigh, (ev_RTLS_on_off) src.state, src.userDelay);
    }

    if (src.state == APPLY)
        rtn = EV_DCL_E_VCOM_D_PPMU_E;
    else if (src.state == REMOVE)
        rtn = EV_DCL_E_VCOM_D_PPMU_D;

    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "HSIO_s_5_event_1 pinIndex=%d rtn=%d", pinIndex, rtn);

    return rtn;
}

int
HSIO_s_5_event_2(const utl_IPinML& iPins, int pinIndex, const HSIOEvent &src)
{
    CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();
    int rtn = 0;
    if (src.vcom_flg) {
        HsioIterator HsioChanIter(iPins, HsioIterator::hsio_resource_grp_1, pinIndex);
        int tChan = NO_MORE_RESOURCES;
        while ((tChan = HsioChanIter.Next()) != NO_MORE_RESOURCES) {
            int tAdjChanInst = HsioChanIter.GetInstance() ^ TCHAN_P_N_MAPPING;
            HsioCtrl->StateMachine.SetHSIOVComState(tAdjChanInst, (char) EV_DCL_E_VCOM_E_PPMU_E);
        }
        rtn = EV_DCL_E_VCOM_E_PPMU_E;
    }
    else
        rtn = EV_DCL_E_VCOM_D_PPMU_E;

    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "HSIO_s_5_event_2 pinIndex=%d rtn=%d", pinIndex, rtn);

    return rtn;
}

int
HSIO_s_5_event_4(const utl_IPinML& iPins, int pinIndex, const HSIOEvent &src)
{
    CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();
    TR_DEBUG1(EV_HSIO_DEBUG, BIT_1, 0, "HSIO_s_5_event_4 pinIndex=%d", pinIndex);
    int rtn = 0;
    if (src.dut_flg) {
        rtn = EV_DCL_E_VCOM_D_PPMU_E;
    }
    else {
        HsioCtrl->serdesConnect.DisconnectPins(iPins, pinIndex, EV_SERDES_DCL, src.userDelay);
        rtn = EV_DCL_D_VCOM_D_PPMU_E;
    }

    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "HSIO_s_5_event_4 pinIndex=%d rtn=%d", pinIndex, rtn);

    return rtn;
}


int
HSIO_s_6_event_1(const utl_IPinML& iPins, int pinIndex, const HSIOEvent &src)
{
    CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();
    int rtn = 0;
    if (src.state == APPLY) {
        // exit vcom enter ppmu active CB
        // change sense
        HsioIterator HsioChanIter(iPins, HsioIterator::hsio_resource_grp_1, pinIndex);
        int tChan = NO_MORE_RESOURCES;
        while ((tChan = HsioChanIter.Next()) != NO_MORE_RESOURCES) {
            evReg.Write(BPMUCFG, tChan, HSIO_PPMUCFG_SENSE_REMOTE);
            TR_DEBUG2(EV_HSIO_DEBUG, BIT_24, 0, "w BPMUCFG.%d 0x%08x", HsioChanIter.GetInstance(), HSIO_PPMUCFG_SENSE_REMOTE);
            evReg.Write(BPMUCHDIAG, tChan, HSIO_CHDIAG_SENSE_REMOTE);
            TR_DEBUG2(EV_HSIO_DEBUG, BIT_24, 0, "w BPMUCHDIAG.%d 0x%08x", HsioChanIter.GetInstance(), HSIO_CHDIAG_SENSE_REMOTE);
        }

        if (src.ppmu_fv) {
            HsioCtrl->serdesVoltagePpmu.DoSetVoltage(iPins, pinIndex, src.mvalue,
                    src.vRange, src.iRange, src.clampLow, src.clampHigh, (ev_RTLS_on_off)(src.state), src.userDelay);
        }
        else {
            HsioCtrl->serdesCurrentPpmu.DoSetCurrent(iPins, pinIndex, src.mvalue,
                    src.iRange, src.clampLow, src.clampHigh, (ev_RTLS_on_off) src.state, src.userDelay);
        }
        rtn = EV_DCL_E_VCOM_E_PPMU_E;
    }
    else if (src.state == OO_NC) {
        rtn = EV_DCL_E_VCOM_E_PPMU_D;
    }
    else if (src.state == REMOVE) {
        // no op
        rtn = EV_DCL_E_VCOM_E_PPMU_D;
    }

    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "HSIO_s_6_event_1 pinIndex=%d rtn=%d", pinIndex, EV_DCL_E_VCOM_E_PPMU_D);

    return rtn;
}

int
HSIO_s_6_event_2(const utl_IPinML& iPins, int pinIndex, const HSIOEvent &src)
{
    CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();
    int rtn = 0;
    if (!src.vcom_flg) {
        HsioIterator HsioChanIter(iPins, HsioIterator::hsio_resource_grp_1, pinIndex);
        int tChan = NO_MORE_RESOURCES;
        while ((tChan = HsioChanIter.Next()) != NO_MORE_RESOURCES) {
            int chanInst = HsioChanIter.GetInstance();
            HsioCtrl->serdesVoltagePpmu.ExitVcomMode(chanInst ^ TCHAN_P_N_MAPPING);
            HsioCtrl->serdesVoltagePpmu.ExitVcomMode(chanInst);
            HsioCtrl->StateMachine.SetHSIOVComState(chanInst ^ TCHAN_P_N_MAPPING, (char) EV_DCL_E_VCOM_D_PPMU_D);
        }
        rtn = EV_DCL_E_VCOM_D_PPMU_D;
    }
    else
        rtn = EV_DCL_E_VCOM_E_PPMU_D;

    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "HSIO_s_6_event_2 pinIndex=%d rtn=%d", pinIndex, rtn);

    return rtn;
}

int
HSIO_s_6_event_4(const utl_IPinML& iPins, int pinIndex, const HSIOEvent &src)
{
    CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();
    int rtn = 0;
    if (src.dut_flg) {
        rtn = EV_DCL_E_VCOM_E_PPMU_D;
    }
    else {
        // disable vcom
        HsioCtrl->serdesVoltagePpmu.ExitVcomMode(iPins, pinIndex);
        HsioCtrl->serdesConnect.EnterDutSafe(iPins, pinIndex);
        // commented out in the original code
        //HsioCtrl->DisconnectPins( tChan, EV_SERDES_DCL, src.userDelay );
        rtn = EV_DCL_D_VCOM_D_PPMU_D;
    }

    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "HSIO_s_6_event_4 pinIndex=%d rtn=%d", pinIndex, rtn);

    return rtn;
}

int
HSIO_s_7_event_1(const utl_IPinML& iPins, int pinIndex, const HSIOEvent &src)
{
    CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();
    int rtn = 0;

    if (src.ppmu_fv) {
        HsioCtrl->serdesVoltagePpmu.DoSetVoltage(iPins, pinIndex, src.mvalue,
                src.vRange, src.iRange, src.clampLow, src.clampHigh, (ev_RTLS_on_off)(src.state), src.userDelay);
    }
    else {
        HsioCtrl->serdesCurrentPpmu.DoSetCurrent(iPins, pinIndex, src.mvalue,
                src.iRange, src.clampLow, src.clampHigh, (ev_RTLS_on_off) src.state, src.userDelay);
    }

    if ((src.state == APPLY) || (src.state == OO_NC)) {
        rtn = EV_DCL_E_VCOM_E_PPMU_E;
    }
    else if (src.state == REMOVE) {
        // exit ppmu active and enter vcom active
        HsioCtrl->serdesVoltagePpmu.EnterVcomMode(iPins, pinIndex);
        rtn = EV_DCL_E_VCOM_E_PPMU_D;
    }


    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "HSIO_s_7_event_1 pinIndex=%d rtn=%d", pinIndex, rtn);

    return rtn;
}

int
HSIO_s_7_event_2(const utl_IPinML& iPins, int pinIndex, const HSIOEvent &src)
{
   CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();
   int rtn = 0;
   TR_DEBUG1(EV_HSIO_DEBUG, BIT_1, 0, "HSIO_s_7_event_2 pinIndex=%d", pinIndex);
    if (!src.vcom_flg) {
        HsioIterator HsioChanIter(iPins, HsioIterator::hsio_resource_grp_1, pinIndex);
        int tChan = NO_MORE_RESOURCES;
        while ((tChan = HsioChanIter.Next()) != NO_MORE_RESOURCES) {
            int tAdjChanInst = HsioChanIter.GetInstance() ^ TCHAN_P_N_MAPPING;
            HsioCtrl->StateMachine.SetHSIOVComState(tAdjChanInst, (char) EV_DCL_E_VCOM_D_PPMU_E);
        }
        rtn = EV_DCL_E_VCOM_D_PPMU_E;
    }
    else
        rtn = EV_DCL_E_VCOM_E_PPMU_E;

    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "HSIO_s_7_event_2 pinIndex=%d rtn=%d", pinIndex, rtn);

    return rtn;
}

int
HSIO_s_7_event_4(const utl_IPinML& iPins, int pinIndex, const HSIOEvent &src)
{
    CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();
    TR_DEBUG1(EV_HSIO_DEBUG, BIT_1, 0, "HSIO_s_7_event_4 pinIndex=%d", pinIndex);
    int rtn = 0;
    if (src.dut_flg) {
        rtn = EV_DCL_E_VCOM_E_PPMU_E;
    }
    else {
        // disconnect from dcl
        HsioCtrl->serdesConnect.DisconnectPins(iPins, pinIndex, EV_SERDES_DCL, src.userDelay);
        rtn = EV_DCL_D_VCOM_E_PPMU_E;
    }

    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "HSIO_s_7_event_4 pinIndex=%d rtn=%d", pinIndex, rtn);

    return rtn;
}


/* *************************************************************************** */
CHsioStateMachine::
CHsioStateMachine()
{
    HsioCtrl = NULL;

    HSIO_VTERM_Val = NULL;
    HSIO_VSFT_Val  = NULL;
    HSIO_OOBCTL    = NULL;
    HSIO_STXDPCTL  = NULL;

    HSIO_VCOM_Val   = NULL;
    HSIO_BPMUVF_Val = NULL;
    HSIO_BPMUIF_Val = NULL;
    HSIO_VCL_HI_Val = NULL;
    HSIO_VCL_LO_Val = NULL;

    HSIO_MA_State = NULL;
    HSIO_VF_State = NULL;
    HSIO_IF_State = NULL;
    HSIO_DRV_MD   = NULL;

    m_MaxResourcePerSystem = 0;
    m_MaxLanesPerSystem = 0;
}

CHsioStateMachine::~CHsioStateMachine()
{
    HsioCtrl = NULL;
    if( HSIO_VTERM_Val ) {
        delete []HSIO_VTERM_Val;
        HSIO_VTERM_Val = NULL;
    }
    if( HSIO_VSFT_Val ) {
        delete []HSIO_VSFT_Val;
        HSIO_VSFT_Val = NULL;
    }
    if( HSIO_OOBCTL ) {
        delete []HSIO_OOBCTL;
        HSIO_OOBCTL = NULL;
    }
    if( HSIO_STXDPCTL ) {
        delete []HSIO_STXDPCTL;
        HSIO_STXDPCTL = NULL;
    }
    if( HSIO_VCOM_Val ) {
        delete []HSIO_VCOM_Val;
        HSIO_VCOM_Val = NULL;
    }
    if( HSIO_BPMUVF_Val ) {
        delete []HSIO_BPMUVF_Val;
        HSIO_BPMUVF_Val = NULL;
    }
    if( HSIO_BPMUIF_Val ) {
        delete []HSIO_BPMUIF_Val;
        HSIO_BPMUIF_Val = NULL;
    }
    if( HSIO_VCL_HI_Val ) {
        delete []HSIO_VCL_HI_Val;
        HSIO_VCL_HI_Val = NULL;
    }
    if( HSIO_VCL_LO_Val ) {
        delete []HSIO_VCL_LO_Val;
        HSIO_VCL_LO_Val = NULL;
    }
    if( HSIO_MA_State ) {
        delete []HSIO_MA_State;
        HSIO_MA_State = NULL;
    }
    if( HSIO_VF_State ) {
        delete []HSIO_VF_State;
        HSIO_VF_State = NULL;
    }
    if( HSIO_IF_State ) {
        delete []HSIO_IF_State;
        HSIO_IF_State = NULL;
    }
    if( HSIO_DRV_MD ) {
        delete []HSIO_DRV_MD;
        HSIO_DRV_MD = NULL;
    }
    m_MaxResourcePerSystem = 0;
    m_MaxLanesPerSystem = 0;
}

void
CHsioStateMachine::Initialize ()
{
    if( (m_MaxResourcePerSystem = HSIOSupport::GetHardwareConstraint("HSIO_MAX_RESOURCE_PER_SYSTEM")) == 0)
        return; // token not found
    m_MaxLanesPerSystem = m_MaxResourcePerSystem / HSIO_NUM_RESOURCES_PER_LANE;

    if (HSIO_VTERM_Val == NULL) {
        HSIO_VTERM_Val = new double[m_MaxLanesPerSystem]();
    }
    if (HSIO_VSFT_Val == NULL) {
        HSIO_VSFT_Val = new double[m_MaxLanesPerSystem]();
    }
    if (HSIO_OOBCTL == NULL) {
        HSIO_OOBCTL = new unsigned int[m_MaxLanesPerSystem]();
    }
    if (HSIO_STXDPCTL == NULL) {
        HSIO_STXDPCTL = new unsigned int[m_MaxLanesPerSystem]();
    }

    if (HSIO_VCOM_Val == NULL) {
        HSIO_VCOM_Val = new double[m_MaxResourcePerSystem]();
    }
    if (HSIO_BPMUVF_Val == NULL) {
        HSIO_BPMUVF_Val = new double[m_MaxResourcePerSystem]();
    }
    if (HSIO_BPMUIF_Val == NULL) {
        HSIO_BPMUIF_Val = new double[m_MaxResourcePerSystem]();
    }
    if (HSIO_VCL_HI_Val == NULL) {
        HSIO_VCL_HI_Val = new double[m_MaxResourcePerSystem]();
    }
    if (HSIO_VCL_LO_Val == NULL) {
        HSIO_VCL_LO_Val = new double[m_MaxResourcePerSystem]();
    }

    if (HSIO_MA_State == NULL) {
        HSIO_MA_State = new unsigned int[m_MaxResourcePerSystem]();
    }
    if (HSIO_VF_State == NULL) {
        HSIO_VF_State = new unsigned int[m_MaxResourcePerSystem]();
    }
    if (HSIO_IF_State == NULL) {
        HSIO_IF_State = new unsigned int[m_MaxResourcePerSystem]();
    }
    if (HSIO_DRV_MD == NULL) {
        HSIO_DRV_MD = new unsigned int[m_MaxResourcePerSystem]();
    }

    int ii, jj;
    memset (HSIO_MA_State, 0, m_MaxResourcePerSystem * sizeof( unsigned int ));

    for( ii=0; ii < m_MaxLanesPerSystem; ii++ ) {
        HSIO_VTERM_Val[ii] = TR_NO_FLOAT;
        HSIO_VSFT_Val [ii] = TR_NO_FLOAT;
    }

    for( ii=0; ii < m_MaxResourcePerSystem; ii++ ) {
        HSIO_VCOM_Val [ii] = TR_NO_FLOAT;
        HSIO_BPMUVF_Val[ii] = TR_NO_FLOAT;
        HSIO_BPMUIF_Val[ii] = TR_NO_FLOAT;
        HSIO_VCL_HI_Val[ii] = TR_NO_FLOAT;
        HSIO_VCL_LO_Val[ii] = TR_NO_FLOAT;

        HSIO_VF_State [ii] = (int)REMOVE;
        HSIO_IF_State [ii] = (int)REMOVE;
        HSIO_DRV_MD [ii] = SERDES_DRV_MODE_PAT;
    }

    for( ii=0; ii < EV_VCOM_MODE_LAST; ii++ )
        for( jj=0; jj < 8; jj++ )
            State_Tbl [ii][jj] = &HSIO_No_Op;

    State_Tbl[EV_DCL_D_VCOM_D_PPMU_D][1] = &HSIO_s_0_event_1;
    State_Tbl[EV_DCL_D_VCOM_D_PPMU_D][2] = &HSIO_s_0_event_2;
    State_Tbl[EV_DCL_D_VCOM_D_PPMU_D][4] = &HSIO_s_0_event_4;

    State_Tbl[EV_DCL_D_VCOM_D_PPMU_E][1] = &HSIO_s_1_event_1;
    State_Tbl[EV_DCL_D_VCOM_D_PPMU_E][2] = &HSIO_s_1_event_2;
    State_Tbl[EV_DCL_D_VCOM_D_PPMU_E][4] = &HSIO_s_1_event_4;

    State_Tbl[EV_DCL_D_VCOM_E_PPMU_D][1] = &HSIO_s_2_event_1;
    State_Tbl[EV_DCL_D_VCOM_E_PPMU_D][2] = &HSIO_s_2_event_2;
    State_Tbl[EV_DCL_D_VCOM_E_PPMU_D][4] = &HSIO_s_2_event_4;

    State_Tbl[EV_DCL_D_VCOM_E_PPMU_E][1] = &HSIO_s_3_event_1;
    State_Tbl[EV_DCL_D_VCOM_E_PPMU_E][2] = &HSIO_s_3_event_2;
    State_Tbl[EV_DCL_D_VCOM_E_PPMU_E][4] = &HSIO_s_3_event_4;

    State_Tbl[EV_DCL_E_VCOM_D_PPMU_D][1] = &HSIO_s_4_event_1;
    State_Tbl[EV_DCL_E_VCOM_D_PPMU_D][2] = &HSIO_s_4_event_2;
    State_Tbl[EV_DCL_E_VCOM_D_PPMU_D][4] = &HSIO_s_4_event_4;

    State_Tbl[EV_DCL_E_VCOM_D_PPMU_E][1] = &HSIO_s_5_event_1;
    State_Tbl[EV_DCL_E_VCOM_D_PPMU_E][2] = &HSIO_s_5_event_2;
    State_Tbl[EV_DCL_E_VCOM_D_PPMU_E][4] = &HSIO_s_5_event_4;

    State_Tbl[EV_DCL_E_VCOM_E_PPMU_D][1] = &HSIO_s_6_event_1;
    State_Tbl[EV_DCL_E_VCOM_E_PPMU_D][2] = &HSIO_s_6_event_2;
    State_Tbl[EV_DCL_E_VCOM_E_PPMU_D][4] = &HSIO_s_6_event_4;

    State_Tbl[EV_DCL_E_VCOM_E_PPMU_E][1] = &HSIO_s_7_event_1;
    State_Tbl[EV_DCL_E_VCOM_E_PPMU_E][2] = &HSIO_s_7_event_2;
    State_Tbl[EV_DCL_E_VCOM_E_PPMU_E][4] = &HSIO_s_7_event_4;

    HsioCtrl = CHsioCtrl::GetInstance();

}

void
CHsioStateMachine::InitHSIOCoupling()
{
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "InitHSIOCoupling");

    for (int ii = 0; ii < m_MaxResourcePerSystem; ii++)
        HSIO_MA_State[ii] = HSIO_MA_State[ii] & 0xfffffff0;
} // CHsioStateMachine::InitHSIOCoupling()

void
CHsioStateMachine::SetHsioCoupling(const utl_IPinML& iPins, const bool dcCoupled)
{
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "SetHsioCoupling Pgid=%d dcCoupled=%d", iPins.GetPgid(), dcCoupled);

    HsioIterator HsioChanIter(iPins, HsioIterator::hsio_resource_grp_1);
    int resource = NO_MORE_RESOURCES;
    while ((resource = HsioChanIter.Next()) != NO_MORE_RESOURCES) {
        int chanInst = HsioChanIter.GetInstance();
        HSIO_MA_State[chanInst] = (HSIO_MA_State[chanInst] & 0xfffffff0) | dcCoupled;
    } // while ((resource = HsioChanIter.Next()) != NO_MORE_RESOURCES)
} // CHsioStateMachine::SetHsioCoupling()

bool
CHsioStateMachine::GetHsioDcRelayStatus(int chanInst)
{
    return (bool)(evReg.Read(BDUTRLYCTL, chanInst) & 0x01);
}

bool
CHsioStateMachine::GetHsioDcCoupling(int chanInst) const
{
    char rtn_val(0);
    // cache 0 base
    if ((chanInst < m_MaxResourcePerSystem) && (chanInst >= 0)) {
        rtn_val = HSIO_MA_State[chanInst] & 0xF;
    }

    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "GetHsioDcCoupling chanInst=%d rtn_val=%d", chanInst, rtn_val);

    if(rtn_val)
        return true;
    return false;
}

void
CHsioStateMachine::InitHSIOVFState()
{
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "InitHSIOVFState");

    for (int ii = 0; ii < m_MaxResourcePerSystem; ii++)
        HSIO_VF_State[ii] = (int) REMOVE;

}
void
CHsioStateMachine::SetHSIOVFState(int chanInst, int fv_state)
{
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "SetHSIOVFState chanInst=%d fv_state=%d", chanInst, fv_state);

    if ((chanInst < m_MaxResourcePerSystem) && (chanInst >= 0)) {
        if ((fv_state == APPLY) || (fv_state == REMOVE))
            HSIO_VF_State[chanInst] = fv_state;
    }
}


void
CHsioStateMachine::SetHSIOVFState(const utl_IPinML &iPins, int pinIndex, int fv_state)
{
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "SetHSIOVFState pinIndex=%d fv_state=%d", pinIndex, fv_state);

    HsioIterator HsioChanIter(iPins, HsioIterator::hsio_resource_grp_1, pinIndex);
    while ((HsioChanIter.Next()) != NO_MORE_RESOURCES) {
        SetHSIOVFState(HsioChanIter.GetInstance(), fv_state);
    }
}

void
CHsioStateMachine::InitHSIOIFState()
{
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "InitHSIOIFState");

    for (int ii = 0; ii < m_MaxResourcePerSystem; ii++)
        HSIO_IF_State[ii] = (int) REMOVE;

}

void
CHsioStateMachine::SetHSIOIFState(int chanInst, int fi_state)
{
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "SetHSIOIFState chanInst=%d fv_state=%d", chanInst, fi_state);

    if ((chanInst < m_MaxResourcePerSystem) && (chanInst >= 0)) {
        if ((fi_state == APPLY) || (fi_state == REMOVE))
            HSIO_IF_State[chanInst] = fi_state;
    }
}


void
CHsioStateMachine::SetHSIOIFState(const utl_IPinML &iPins,  int pinIndex, int fi_state)
{
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "SetHSIOIFState pinIndex=%d fi_state=%d", pinIndex, fi_state);

    HsioIterator HsioChanIter(iPins, HsioIterator::hsio_resource_grp_1, pinIndex);
    int tChan = NO_MORE_RESOURCES;

    while ((tChan = HsioChanIter.Next()) != NO_MORE_RESOURCES) {
        SetHSIOIFState(HsioChanIter.GetInstance(), fi_state);
    }
}

void
CHsioStateMachine::InitHSIODrvMode()
{
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "InitHSIODrvMode");

    for (int ii = 0; ii < m_MaxResourcePerSystem; ii++)
        HSIO_DRV_MD[ii] = SERDES_DRV_MODE_PAT;
}

void
CHsioStateMachine::SetHSIODrvMode(const utl_IPinML &iPins,  int pinIndex, int drvMode)
{
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "SetHSIODrvMode pinIndex=%d drvMode=%d", pinIndex, drvMode);

    HsioIterator HsioChanIter(iPins, HsioIterator::hsio_resource_grp_1, pinIndex);
    int tChan = NO_MORE_RESOURCES;

    while ((tChan = HsioChanIter.Next()) != NO_MORE_RESOURCES) {
        int chanInst = HsioChanIter.GetInstance();
        if ((chanInst < m_MaxResourcePerSystem) && (chanInst >= 0)) {
            HSIO_DRV_MD[chanInst] = drvMode;
        }
    }
}

void
CHsioStateMachine::RestoreHSIODrvMode(const utl_IPinML &iPins,  int pinIndex)
{
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_1, 0, "RestoreHSIODrvMode pinIndex=%d", pinIndex );

    HsioIterator HsioChanIter(iPins, HsioIterator::hsio_resource_grp_1, pinIndex);
    int tChan = NO_MORE_RESOURCES;

    while ((tChan = HsioChanIter.Next()) != NO_MORE_RESOURCES) {
        int chanInst = HsioChanIter.GetInstance();
        if ((chanInst < m_MaxResourcePerSystem) && (chanInst >= 0)) {
            HsioCtrl->serdesPinMode.SetDriveMode(iPins, pinIndex, HSIO_DRV_MD[chanInst]);
        }
    }
}

void
CHsioStateMachine::InitHSIOVComVal()
{
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "InitHSIOVComVal");

    for (int ii = 0; ii < m_MaxResourcePerSystem; ii++)
        HSIO_VCOM_Val[ii] = TR_NO_FLOAT;
}

void
CHsioStateMachine::SetHSIOVComVal(int chanInst, double vcom_val)
{
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "SetHSIOVComVal chanInst=%d vcom_val=%f", chanInst, vcom_val);

    if ((chanInst < m_MaxResourcePerSystem) && (chanInst >= 0)) {
        HSIO_VCOM_Val[chanInst] = vcom_val;
    }
}

void
CHsioStateMachine::SetHSIOVComVal(const utl_IPinML &iPins,  int pinIndex, double vcom_val)
{
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "SetHSIOVComVal pinIndex=%d vcom_val=%f", pinIndex, vcom_val);

    HsioIterator HsioChanIter(iPins, HsioIterator::hsio_resource_grp_1, pinIndex);
    int tChan = NO_MORE_RESOURCES;

    while ((tChan = HsioChanIter.Next()) != NO_MORE_RESOURCES) {
        SetHSIOVComVal(HsioChanIter.GetInstance(), vcom_val);
    }
}

double
CHsioStateMachine::GetHSIOVComVal(int chanInst) const
{
    double vcom_val = 0.0;
    if ((chanInst < m_MaxResourcePerSystem) && (chanInst >= 0)) {
        vcom_val = HSIO_VCOM_Val[chanInst];
    }

    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "GetHSIOVComVal chanInst=%d vcom_val=%f", chanInst, vcom_val);

    return vcom_val;
}

void
CHsioStateMachine::InitHSIOVTermVal()
{
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "InitHSIOVTermVal");

    for (int ii = 0; ii <  m_MaxLanesPerSystem; ii++)
        HSIO_VTERM_Val[ii] = TR_NO_FLOAT;
}

void
CHsioStateMachine::SetHSIOVTermVal(int chanInst, double vterm_val)
{
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "SetHSIOVTermVal chanInst=%d vterm_val=%f", chanInst, vterm_val);

    int lane = chanInst / HSIO_NUM_RESOURCES_PER_LANE;
    if ((lane < m_MaxLanesPerSystem) && (lane >= 0)) {
        HSIO_VTERM_Val[lane] = vterm_val;
    }
}

void
CHsioStateMachine::SetHSIOVTermVal(const utl_IPinML &iPins,  int pinIndex, double vterm_val)
{
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "SetHSIOVTermVal pinIndex=%d vterm_val=%f", pinIndex, vterm_val);

    HsioIterator HsioChanIter(iPins, HsioIterator::hsio_resource_grp_4_rx, pinIndex);
    int tChan = NO_MORE_RESOURCES;

    while ((tChan = HsioChanIter.Next()) != NO_MORE_RESOURCES) {
        SetHSIOVTermVal(HsioChanIter.GetInstance(), vterm_val);
    }
}

double
CHsioStateMachine::GetHSIOVTermVal(int chanInst) const
{
    double vterm_val = 0.0;
    int lane = chanInst / HSIO_NUM_RESOURCES_PER_LANE;
    if ((lane < m_MaxLanesPerSystem) && (lane >= 0)) {
        vterm_val = HSIO_VTERM_Val[lane];
    }

    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "GetHSIOVTermVal chanInst=%d vterm_val=%f", chanInst, vterm_val);

    return vterm_val;
}

void
CHsioStateMachine::InitHSIOVSFTVal()
{
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "InitHSIOVSFTVal");

    for (int ii = 0; ii < m_MaxLanesPerSystem; ii++)
        HSIO_VSFT_Val[ii] = TR_NO_FLOAT;

}

void
CHsioStateMachine::SetHSIOVSFTVal(int chanInst, double vsft_val)
{
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "SetHSIOVSFTVal chanInst=%d vsft_val=%f", chanInst, vsft_val);

    int lane = chanInst / HSIO_NUM_RESOURCES_PER_LANE;
    if ((lane < m_MaxLanesPerSystem) && (lane >= 0)) {
        HSIO_VSFT_Val[lane] = vsft_val;
    }
}


void
CHsioStateMachine::RestoreHsioVSFTVal(const utl_IPinML &iPins,  int pinIndex ) const
{
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_1, 0, "RestoreHsioVSFTVal pinIndex=%d", pinIndex);

    double vsftVal;
    int lane;

    HsioIterator HsioChanIter(iPins, HsioIterator::hsio_resource_grp_4, pinIndex);
    int tChan = NO_MORE_RESOURCES;
    while ((tChan = HsioChanIter.Next()) != NO_MORE_RESOURCES) {
        lane = HsioChanIter.GetInstance() / HSIO_NUM_RESOURCES_PER_LANE;
        if ((lane < m_MaxLanesPerSystem) && (lane >= 0)) {
            vsftVal = HSIO_VSFT_Val[lane];
            if (vsftVal != TR_NO_FLOAT) { // Only restore if there is saved value in there
                HsioCtrl->HsioWrite (BVSFTP, tChan, vsftVal, "w BVSFTP.%d(t) %f");
                HsioCtrl->HsioWrite (BVSFTN, tChan, vsftVal, "w BVSFTN.%d(t) %f");
            }
        }
    }
}

void
CHsioStateMachine::InitHSIOOOOBCTL()
{
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "InitHSIOOOOBCTL");

    for (int ii = 0; ii < m_MaxLanesPerSystem; ii++)
        HSIO_OOBCTL[ii] = 0x1;
}

void
CHsioStateMachine::SetHSIOOOBCTL(int chanInst, int oobctl)
{
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "SetHSIOOOBCTL chanInst=%d oobctl=%d", chanInst, oobctl);

    int lane = chanInst / HSIO_NUM_RESOURCES_PER_LANE;
    if ((lane < m_MaxLanesPerSystem) && (lane >= 0)) {
        if (oobctl & LODI_OOB_DINH_ON_WE) {
            // update bit 0 and 1  OOBC
            HSIO_OOBCTL[lane] &= (~LODI_OOB_DINH_ON_WE);
            HSIO_OOBCTL[lane] |= (oobctl & (LODI_OOB_DINH_EN | LODI_OOB_DINH_ON));      // (oobctl & 0x3);

        }
        if (oobctl & LODI_OOB_LVL_SHIFT_WE) {
            // update bit 3, 4 and 5 LVLCTL
            HSIO_OOBCTL[lane] &= (~LODI_OOB_LVL_SHIFT_MASK);
            HSIO_OOBCTL[lane] |= (oobctl & LODI_OOB_LVL_SHIFT_MASK);

        }
    }
}

void
CHsioStateMachine::SetHSIOOOBCTL(const utl_IPinML &iPins, int pinIndex, int oobctl)
{
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "SetHSIOOOBCTL pinIndex=%d oobctl=%d", pinIndex, oobctl);

    HsioIterator HsioChanIter(iPins, HsioIterator::hsio_resource_grp_1, pinIndex);
    int tChan = NO_MORE_RESOURCES;

    while ((tChan = HsioChanIter.Next()) != NO_MORE_RESOURCES) {
        SetHSIOOOBCTL(HsioChanIter.GetInstance(), oobctl);
    }
}


void
CHsioStateMachine::InitHSIOSTXDPCTL()
{
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "InitHSIOOOOBCTL");

    for (int ii = 0; ii < m_MaxLanesPerSystem; ii++)
        HSIO_STXDPCTL[ii] = EVr_SERDES_TX_DIAG_OOB_EN | EVr_SERDES_TX_DIAG_OOB; // 0x14000;

}

void
CHsioStateMachine::SetHSIOSTXDPCTL(int chanInst, int stxdpctl)
{
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "SetHSIOSTXDPCTL chanInst=%d stxdpctl=%d", chanInst, stxdpctl);

    int lane = chanInst / HSIO_NUM_RESOURCES_PER_LANE;
    if ((lane < m_MaxLanesPerSystem) && (lane >= 0)) {

        if (stxdpctl & EVr_SERDES_TX_DIAG_OOB_WE) {
            // update bit 16 DO
            HSIO_STXDPCTL[lane] &= (~EVr_SERDES_TX_DIAG_OOB);
            HSIO_STXDPCTL[lane] |= (stxdpctl & EVr_SERDES_TX_DIAG_OOB);

        }
        if (stxdpctl & EVr_SERDES_TX_DIAG_OOB_EN_WE) {
            // update bit 14 OE
            HSIO_STXDPCTL[lane] &= (~EVr_SERDES_TX_DIAG_OOB_EN);
            HSIO_STXDPCTL[lane] |= (stxdpctl & EVr_SERDES_TX_DIAG_OOB_EN);
        }
    }
}

void
CHsioStateMachine::SetHSIOSTXDPCTL(const utl_IPinML &iPins,  int pinIndex, int stxdpctl)
{
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "SetHSIOSTXDPCTL pinIndex=%d stxdpctl=%d", pinIndex, stxdpctl);

    HsioIterator HsioChanIter(iPins, HsioIterator::hsio_resource_grp_1, pinIndex);
    int tChan = NO_MORE_RESOURCES;

    while ((tChan = HsioChanIter.Next()) != NO_MORE_RESOURCES) {
        SetHSIOSTXDPCTL(HsioChanIter.GetInstance(), stxdpctl);
    }

}

void
CHsioStateMachine::RestoreHsioSTXDPCTL(const utl_IPinML &iPins,  int pinIndex) const
{
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_1, 0, "RestoreHsioSTXDPCTL pinIndex=%d", pinIndex);

    int stxdpctl, lane;

    HsioIterator HsioChanIter(iPins, HsioIterator::hsio_resource_grp_1, pinIndex);
    int tChan = NO_MORE_RESOURCES;
    while ((tChan = HsioChanIter.Next()) != NO_MORE_RESOURCES) {
        lane = HsioChanIter.GetInstance() / HSIO_NUM_RESOURCES_PER_LANE;
        if ((lane < m_MaxLanesPerSystem) && (lane >= 0)) {
            stxdpctl = HSIO_STXDPCTL[lane] | (BIT_0 << 15 | BIT_0 << 17);
            evReg.Write (STXDPCTL, tChan, stxdpctl);
            TR_DEBUG2(EV_HSIO_DEBUG, BIT_24, 0, "w STXDPCTL.%d 0x%08x", HsioChanIter.GetInstance(), stxdpctl);
        }
    }
}

void
CHsioStateMachine::InitHSIOBPMUVFVal()
{
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "InitHSIOBPMUVFVal");

    for (int ii = 0; ii < m_MaxResourcePerSystem; ii++)
        HSIO_BPMUVF_Val[ii] = TR_NO_FLOAT;
}


void
CHsioStateMachine::InitHSIOBPMUIFVal()
{
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "InitHSIOBPMUIFVal");

    for (int ii = 0; ii < m_MaxResourcePerSystem; ii++)
        HSIO_BPMUIF_Val[ii] = TR_NO_FLOAT;
}



void
CHsioStateMachine::InitHSIOVClampHiVal()
{
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "InitHSIOVClampHiVal");

    for (int ii = 0; ii < m_MaxResourcePerSystem; ii++)
        HSIO_VCL_HI_Val[ii] = 2.0; // define at HSIO init funct
}

void
CHsioStateMachine::SetHSIOVClampHiVal(const utl_IPinML &iPins, int pinIndex, double vclamp_hi)
{
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "SetHSIOVClampHiVal pinIndex=%d vclamp_hi=%f", pinIndex, vclamp_hi);

    HsioIterator HsioChanIter(iPins, HsioIterator::hsio_resource_grp_1, pinIndex);
    int tChan = NO_MORE_RESOURCES;
    while ((tChan = HsioChanIter.Next()) != NO_MORE_RESOURCES) {
        int chanInst = HsioChanIter.GetInstance();
        if ((chanInst < m_MaxResourcePerSystem) && (chanInst >= 0))
            HSIO_VCL_HI_Val[chanInst] = vclamp_hi;
    }
}


void
CHsioStateMachine::InitHSIOVClampLoVal()
{
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "InitHSIOVClampLoVal");

    for (int ii = 0; ii < m_MaxResourcePerSystem; ii++)
        HSIO_VCL_LO_Val[ii] = -0.5; // define at HSIO init funct

}
void
CHsioStateMachine::SetHSIOVClampLoVal(const utl_IPinML &iPins, int pinIndex, double vclamp_lo)
{
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "SetHSIOVClampLoVal pinIndex=%d vclamp_lo=%f", pinIndex, vclamp_lo);

    HsioIterator HsioChanIter(iPins, HsioIterator::hsio_resource_grp_1, pinIndex);
    int tChan = NO_MORE_RESOURCES;
    while ((tChan = HsioChanIter.Next()) != NO_MORE_RESOURCES) {
        int chanInst = HsioChanIter.GetInstance();
        if ((chanInst < m_MaxResourcePerSystem) && (chanInst >= 0))
            HSIO_VCL_LO_Val[chanInst] = vclamp_lo;
    }
}


void
CHsioStateMachine::InitHSIOVComMode()
{
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "InitHSIOVComMode");

    for (int ii = 0; ii < m_MaxResourcePerSystem; ii++)
        HSIO_MA_State[ii] = (HSIO_MA_State[ii] & 0xfffff00f) | 0x400;
}

void
CHsioStateMachine::SetHSIOVComState(int chanInst, char VComMode)
{
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "SetHSIOVComState chanInst=%d VComMode=%d", chanInst, VComMode);

    unsigned int tmp = (VComMode & 0xf) << 0x4;

    // cache 0 base
    if ((chanInst < m_MaxResourcePerSystem) && (chanInst >= 0)) {
        HSIO_MA_State[chanInst] = (HSIO_MA_State[chanInst] & 0xffffff0f) | tmp;
        HSIOVComRealize(chanInst);
    }
}

bool
CHsioStateMachine::GetHSIOVComFlag(int chanInst)
{
	bool flag = false;

	if ((chanInst < m_MaxResourcePerSystem) && (chanInst >= 0)) {
    	flag = (HSIO_MA_State[chanInst] >> hsio_state_vcom_bit) & 1;
    }
	return flag;
}

void
CHsioStateMachine::SetHSIOVComFlag(int chanInst, bool vcom_stat)
{
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "SetHSIOVComFlag chanInst=%d vcom_stat=%d", chanInst, vcom_stat);

    unsigned int tmp = (vcom_stat & 0x1) << hsio_state_vcom_bit;

    // cache 0 base
    if ((chanInst < m_MaxResourcePerSystem) && (chanInst >= 0)) {
        HSIO_MA_State[chanInst] = (HSIO_MA_State[chanInst] & 0xffffffDf) | tmp;
        HSIOVComRealize(chanInst);
    }
}

void
CHsioStateMachine::SetHSIOPpmuFlag(int chanInst, bool ppmu_stat)
{
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "SetHSIOPpmuFlag chanInst=%d ppmu_stat=%d", chanInst, ppmu_stat);

    unsigned int tmp = (ppmu_stat & 0x1) << hsio_state_ppmu_bit;

    // cache 0 base
    if ((chanInst < m_MaxResourcePerSystem) && (chanInst >= 0)) {
        HSIO_MA_State[chanInst] = (HSIO_MA_State[chanInst] & 0xffffffEf) | tmp;
        HSIOVComRealize(chanInst);
    }
}


void
CHsioStateMachine::HSIOVComRealize(int chanInst)
{
    if ((chanInst < m_MaxResourcePerSystem) && (chanInst >= 0)) {

        bool dclState = (HSIO_MA_State[chanInst] >> hsio_state_dcl_bit) & BIT_0;
        bool vcomState = (HSIO_MA_State[chanInst] >> hsio_state_vcom_bit) & BIT_0;
        bool ppmuState = (HSIO_MA_State[chanInst] >> hsio_state_ppmu_bit) & BIT_0;

        if ( !ppmuState  && !dclState )
            HSIO_MA_State[chanInst] = (HSIO_MA_State[chanInst] & 0xfffff8ff) | (BIT_0 << hsio_state_act_dsafe_bit);
        else if ( (ppmuState && vcomState) || ppmuState )
            HSIO_MA_State[chanInst] = (HSIO_MA_State[chanInst] & 0xfffff8ff) | (BIT_0 << hsio_state_act_ppmu_bit);
        else if ( vcomState )
            HSIO_MA_State[chanInst] = (HSIO_MA_State[chanInst] & 0xfffff8ff) | (BIT_0 << hsio_state_act_vcom_bit);
        else
            HSIO_MA_State[chanInst] = (HSIO_MA_State[chanInst] & 0xfffff8ff);

        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "HSIOVComRealize chanInst=%d dcl_vcom_ppmu_state=%x", chanInst, HSIO_MA_State[chanInst] & 0x0700 );
    }
}

bool
CHsioStateMachine::HSIOVComActState(int chanInst)
{
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_1, 0, "HSIOVComActState chanInst=%d", chanInst);

    bool rtnFlag(false);

    if ((chanInst < m_MaxResourcePerSystem) && (chanInst >= 0)) {
        unsigned int tmp = (HSIO_MA_State[chanInst] >> hsio_state_act_vcom_bit) & 0x1;
        if (tmp)
            rtnFlag = true;
        else
            rtnFlag = false;
    }
    return rtnFlag;
}

bool
CHsioStateMachine::HSIOPPmuActState(int chanInst)
{
    bool rtnFlag(false);

    if ((chanInst < m_MaxResourcePerSystem) && (chanInst >= 0)) {
        unsigned int tmp = (HSIO_MA_State[chanInst] >> hsio_state_act_ppmu_bit) & 0x1;
        if (tmp)
            rtnFlag = true;
        else
            rtnFlag = false;
    }
    return rtnFlag;
}


void
CHsioStateMachine::SetDutSafeFlag(int chanInst, bool dsafe_stat)
{
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "SetHSIODutSafeFlag chanInst=%d dsafe_stat=%d", chanInst, dsafe_stat);

    unsigned int tmp = (dsafe_stat & 0x1) << hsio_state_dcl_bit;
    unsigned int mask = ~(BIT_0 << hsio_state_dcl_bit);
    // cache 0 base
    if ((chanInst < m_MaxResourcePerSystem) && (chanInst >= 0)) {
        HSIO_MA_State[chanInst] = (HSIO_MA_State[chanInst] & mask) | tmp;
        HSIOVComRealize(chanInst);
    }
}

bool
CHsioStateMachine::GetDutSafeFlag(int chanInst)
{
    bool rtnFlag(false);

    if ((chanInst < m_MaxResourcePerSystem) && (chanInst >= 0)) {
        unsigned int tmp = (HSIO_MA_State[chanInst] >> hsio_state_act_dsafe_bit) & 0x1;
        if (tmp)
            rtnFlag = true;
        else
            rtnFlag = false;
    }

    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "HSIODutSafeActState chanInst=%d rtnFlag=%d", chanInst, rtnFlag);

    return rtnFlag;
}


void
CHsioStateMachine::SetHSIOVTermState(int chanInst, bool vterm_stat)
{
    unsigned int tmp = (vterm_stat & 0x1) << hsio_state_vterm_bit;
    unsigned int mask = ~(BIT_0 << hsio_state_vterm_bit);
    // cache 0 base
    if ((chanInst < m_MaxResourcePerSystem) && (chanInst >= 0)) {
        chanInst -= chanInst % 4; // only store on boundaries of 4
        HSIO_MA_State[chanInst] = (HSIO_MA_State[chanInst] & mask) | tmp;
    }
}

bool
CHsioStateMachine::GetHSIOVTermState(int chanInst) const
{
    bool rtnFlag(false);

    if ((chanInst < m_MaxResourcePerSystem) && (chanInst >= 0)) {
        chanInst -= chanInst % 4; // only stored on boundaries of 4
        unsigned int tmp = (HSIO_MA_State[chanInst] >> hsio_state_vterm_bit) & 0x1;
        if (tmp)
            rtnFlag = true;
        else
            rtnFlag = false;
    }
    return rtnFlag;
}
// end vterm state methods

void
CHsioStateMachine::InitHSIOHiZState()
{
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "InitHSIOHiZState");

    unsigned int mask = ~(BIT_0 << hsio_state_hiz_bit);
    for (int ii = 0; ii < m_MaxResourcePerSystem; ii++)
        HSIO_MA_State[ii] = HSIO_MA_State[ii] & mask;

}

void
CHsioStateMachine::SetHSIOHiZState(int chanInst, bool hiz_stat)
{
    unsigned int tmp = (hiz_stat & 0x1) << hsio_state_hiz_bit;
    unsigned int mask = ~(BIT_0 << hsio_state_hiz_bit);

    if ((chanInst < m_MaxResourcePerSystem) && (chanInst >= 0)) {
        HSIO_MA_State[chanInst] = (HSIO_MA_State[chanInst] & mask) | tmp;
    }

    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "SetHSIOHiZState chanInst=%d state=%d", chanInst, HSIO_MA_State[chanInst]);
}


void
CHsioStateMachine::SetHSIOHiZState(const utl_IPinML &iPins, int pinIndex, bool hiZ_stat)
{
//    HsioIterator HsioChanIter(iPins, HsioIterator::hsio_resource_grp_1, pinIndex);
    HsioIterator HsioChanIter(iPins, HsioIterator::hsio_resource_grp_1, pinIndex);
    int tChan = NO_MORE_RESOURCES;
    while ((tChan = HsioChanIter.Next()) != NO_MORE_RESOURCES) {
        SetHSIOHiZState(HsioChanIter.GetInstance(), hiZ_stat);
    }
}

ev_hsio_vcom_mode
CHsioStateMachine::GetHSIOVComMode(int chanInst)
{
    unsigned int tmp_val(0);

    ev_hsio_vcom_mode rtn_val(EV_DCL_D_VCOM_D_PPMU_D);

    if ((chanInst < m_MaxResourcePerSystem) && (chanInst >= 0)) {
        tmp_val = HSIO_MA_State[chanInst] & 0xF0;
        tmp_val = tmp_val >> 0x4;
    }
    rtn_val = (ev_hsio_vcom_mode)(tmp_val & 0xf);

    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "GetHSIOVComMode chanInst=%d rtn_val=%d", chanInst, rtn_val);

    return rtn_val;
}


void
CHsioStateMachine::SetHSIOPpmuFlag(const utl_IPinML &iPins, int pinIndex, bool ppmu_stat)
{
    HsioIterator HsioChanIter(iPins, HsioIterator::hsio_resource_grp_1, pinIndex);
    int tChan = NO_MORE_RESOURCES;
    while ((tChan = HsioChanIter.Next()) != NO_MORE_RESOURCES) {
        SetHSIOPpmuFlag(HsioChanIter.GetInstance(), ppmu_stat);
    }
}

void
CHsioStateMachine::SetHSIOVComState(const utl_IPinML &iPins, int pinIndex, char VComMode)
{
    HsioIterator HsioChanIter(iPins, HsioIterator::hsio_resource_grp_1, pinIndex);
    int tChan = NO_MORE_RESOURCES;
    while ((tChan = HsioChanIter.Next()) != NO_MORE_RESOURCES) {
        SetHSIOVComState(HsioChanIter.GetInstance(), VComMode);
    }
}

ev_hsio_vcom_mode
CHsioStateMachine::GetHSIOVComMode(const utl_IPinML &iPins, int pinIndex)
{
    HsioIterator HsioChanIter(iPins, HsioIterator::hsio_resource_grp_1, pinIndex);
    int tChan = NO_MORE_RESOURCES;
    if( (tChan = HsioChanIter.Next()) != NO_MORE_RESOURCES) {
        return (GetHSIOVComMode(HsioChanIter.GetInstance()));
    }
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Bad tester channel number in GetHSIOVComMode", NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return EV_DCL_E_VCOM_E_PPMU_E;

}

void CHsioStateMachine::
UpdateStateMachine(const utl_IPinML& iPins, const HSIOEvent& event)
{
    int current_state = 0;
    int new_state = 0;
    int event_num = event.GetEventNum();

    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "UpdateStateMachine iPins_Id=%d event_num=%d", iPins.GetPgid(), event_num);

    for (utl_IPinMLIter piter = iPins.Begin(NO_SITES); !piter.End(); piter++) {
        int pinIndex = (*piter).GetPinIndex();
        current_state = (int) GetHSIOVComMode(iPins, pinIndex);
        new_state = (*State_Tbl[current_state][event_num])(iPins, pinIndex, event);
        SetHSIOVComState(iPins, pinIndex, (char) new_state);
    }
}

void CHsioStateMachine::
UpdateStateMachine(const utl_IPinML& iPins, int pinIndex, const HSIOEvent& event)
{
    if (pinIndex == -1)
        UpdateStateMachine (iPins, event);
    else {
        int current_state = 0;
        int new_state = 0;
        int event_num = event.GetEventNum();

        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "UpdateStateMachine pinIndex=%d event_num=%d", pinIndex, event_num);

        current_state = (int) GetHSIOVComMode(iPins, pinIndex);
        new_state = (*State_Tbl[current_state][event_num])(iPins, pinIndex, event);
        SetHSIOVComState(iPins, pinIndex, (char) new_state);
    }
}

/* *************************************************************************** */

CHsioJitterState::
CHsioJitterState()
{
    m_MaxSdPerSystem = 0;
    m_Type = NULL;
    m_Amplitude = NULL;
    m_Frequency = NULL;
    m_UI = NULL;
    m_SubRate = NULL;
    m_Loaded = NULL;
    m_modeIsPattern = NULL;
}

CHsioJitterState::~CHsioJitterState()
{
    delete []m_Type;      // sine, triangle, square
    delete []m_Amplitude; // percentage of UI
    delete []m_Frequency;
    delete []m_UI;
    delete []m_SubRate;
    delete []m_Loaded;    // jitter table has already been load, it used this HSIO_JITTER_UI, HSIO_JITTER_SubRate
    delete []m_modeIsPattern;
}

void
CHsioJitterState::Initialize ()
{
    if( (m_MaxSdPerSystem = HSIOSupport::GetHardwareConstraint("HSIO_MAX_SD_PER_SYSTEM")) == 0 )
        return; // token not found

    if( m_Type == NULL ) {
        m_Type = new SERDES_JITTER_WF_TYPE[m_MaxSdPerSystem];
    }
    if( m_Amplitude == NULL ) {
        m_Amplitude = new int[m_MaxSdPerSystem];
    }
    if( m_Frequency == NULL ) {
        m_Frequency = new double[m_MaxSdPerSystem];
    }
    if( m_UI== NULL ) {
        m_UI = new double[m_MaxSdPerSystem];
    }
    if( m_SubRate == NULL ) {
        m_SubRate = new int[m_MaxSdPerSystem];
    }
    if( m_Loaded == NULL ) {
        m_Loaded = new bool[m_MaxSdPerSystem];
    }
    if( m_modeIsPattern == NULL ) {
        m_modeIsPattern = new bool[m_MaxSdPerSystem];
    }

    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "CHsioJitterState::Initialize");

    // set jitter enable to "pattern". Three possible jitter enable states are : on, pattern, and off
    for(int chan = 0; chan < EV_HSIO_MAX_CHANNEL; chan += HSIO_NUM_RESOURCES_PER_LANE)
    {
//  Chi, Need to fix it to only initialize the installed resources
//  tpo 5/16 temporary fix
//      evReg.Write( SJITTERCSR, HSIOTX1P + chan,
//                EVr_SJITTERCSR_SD_JITTER_SOURCE_SEL_WE | EVr_SJITTERCSR_SD_JITTER_SOURCE_SEL);
    }
    memset (m_Type,      0, m_MaxSdPerSystem * sizeof (SERDES_JITTER_WF_TYPE));
    memset (m_Amplitude, 0, m_MaxSdPerSystem * sizeof (int));
    memset (m_Frequency, 0, m_MaxSdPerSystem * sizeof (double));
    memset (m_UI,        0, m_MaxSdPerSystem * sizeof (double));
    memset (m_SubRate,   0, m_MaxSdPerSystem * sizeof (int));

    for ( int i = 0; i < m_MaxSdPerSystem; i++) {
        m_Loaded[i] = false;
        m_modeIsPattern[i] = true;
    }
}

SERDES_JITTER_WF_TYPE
CHsioJitterState::GetHSIOJitterType(int sd_idx) const
{
    if ((sd_idx >= 0) && (sd_idx < m_MaxSdPerSystem)) {
        return m_Type[sd_idx];
    }
    return SERDES_JT_SINE_WAVE;
}

void
CHsioJitterState::SetHSIOJitterType(int sd_idx, SERDES_JITTER_WF_TYPE jt)
{
    if ((sd_idx >= 0) && (sd_idx < m_MaxSdPerSystem)) {
        m_Type[sd_idx] = jt;
    }
}


int
CHsioJitterState::GetHSIOJitterAmplitude(int sd_idx) const
{
    if ((sd_idx >= 0) && (sd_idx < m_MaxSdPerSystem)) {
        return m_Amplitude[sd_idx];
    }
    return 0;
}

void
CHsioJitterState::SetHSIOJitterAmplitude(int sd_idx, int amp)
{
    if ((sd_idx >= 0) && (sd_idx < m_MaxSdPerSystem)) {
        m_Amplitude[sd_idx] = amp;
    }
}


double
CHsioJitterState::GetHSIOJitterFrequency(int sd_idx) const
{
    if ((sd_idx >= 0) && (sd_idx < m_MaxSdPerSystem)) {
        return m_Frequency[sd_idx];
    }
    return 0.0;
}

void
CHsioJitterState::SetHSIOJitterFrequency(int sd_idx, double freq)
{
    if ((sd_idx >= 0) && (sd_idx < m_MaxSdPerSystem)) {
        m_Frequency[sd_idx] = freq;
    }
}


void
CHsioJitterState::SetHSIOJitterUI(int sd_idx, double ui)
{
    if ((sd_idx >= 0) && (sd_idx < m_MaxSdPerSystem)) {
        m_UI[sd_idx] = ui;
    }
}

double
CHsioJitterState::GetHSIOJitterUI(int sd_idx) const
{
    if ((sd_idx >= 0) && (sd_idx < m_MaxSdPerSystem)) {
        return m_UI[sd_idx];
    }
    return 0.0;
}


void
CHsioJitterState::SetHSIOJitterSubRate(int sd_idx, int sr)
{
    if ((sd_idx >= 0) && (sd_idx < m_MaxSdPerSystem)) {
        m_SubRate[sd_idx] = sr;
    }
}

int
CHsioJitterState::GetHSIOJitterSubRate(int sd_idx) const
{
    if ((sd_idx >= 0) && (sd_idx < m_MaxSdPerSystem)) {
        return m_SubRate[sd_idx];
    }
    return 1;
}


void
CHsioJitterState::SetHSIOJitterLoaded(int sd_idx, bool loaded)
{
    if ((sd_idx >= 0) && (sd_idx < m_MaxSdPerSystem)) {
        m_Loaded[sd_idx] = loaded;
    }
}

bool
CHsioJitterState::GetHSIOJitterLoaded(int sd_idx) const
{
    if ((sd_idx >= 0) && (sd_idx < m_MaxSdPerSystem)) {
        return m_Loaded[sd_idx];
    }
    return false;
}

void
CHsioJitterState::InitHSIOJitterModeIsPattern()
{
    for (int i = 0; i < m_MaxSdPerSystem; i++) {
        m_modeIsPattern[i] = true;
    }
}

void
CHsioJitterState::SetHSIOJitterModeIsPattern(int sd_idx, bool val)
{
    if ((sd_idx >= 0) && (sd_idx < m_MaxSdPerSystem)) {
        m_modeIsPattern[sd_idx] = val;
    }
}

bool
CHsioJitterState::GetHSIOJitterModeIsPattern(int sd_idx) const
{
    if ((sd_idx >= 0) && (sd_idx < m_MaxSdPerSystem)) {
            return m_modeIsPattern[sd_idx];
    }
    return true;
}
/* *************************************************************************** */

