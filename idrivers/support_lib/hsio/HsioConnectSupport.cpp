/*
 * HSIO_SupportConnect.cpp
 *
 *  Created on: Apr 5, 2011
 *      Author: cjones
 */
#include <rtts_macros.h>
#include "HsioCtrl.h"

using namespace UTL;


const  int INH_PIN_PER_REG   = 16;

CSerdesConnect::CSerdesConnect()
{
    HsioCtrl = NULL;
    INH_CACHE = NULL;
    m_MaxResourcePerSystem = 0;
}

CSerdesConnect::~CSerdesConnect()
{
    if( INH_CACHE ) {
        delete []INH_CACHE;
        INH_CACHE = NULL;
    }
}

void
CSerdesConnect::Initialize ()
{
    HsioCtrl = CHsioCtrl::GetInstance();

    if( (m_MaxResourcePerSystem = HSIOSupport::GetHardwareConstraint("HSIO_MAX_RESOURCE_PER_SYSTEM")) == 0 )
        return; // token not found

    INH_CACHE = new int[m_MaxResourcePerSystem/INH_PIN_PER_REG];
}

void
CSerdesConnect::ConnectPins(const utl_IPinML& iPins, int pinIndex, ev_RTLS_serdes_relays relayCtrl, double userDelay)
{
//    Region_Timer rt("serdes_connect", __FILE__, __LINE__, 0);
    TR_DEBUG3 (EV_HSIO_DEBUG,BIT_1,0,"ConnectPins(%d, %d, %f)", (int) iPins.GetPgid(), relayCtrl, userDelay);

    if (relayCtrl & EV_SERDES_DCL) {
        HsioIterator HsioChanIter(iPins, HsioIterator::hsio_resource_grp_1, pinIndex);
        int tChan = NO_MORE_RESOURCES;
        int chanInst;
        while ((tChan = HsioChanIter.Next()) != NO_MORE_RESOURCES) {
            chanInst = HsioChanIter.GetInstance();
            if (HsioCtrl->StateMachine.GetHsioDcCoupling(chanInst)) {
                SetDutRlyMode(tChan, chanInst, EV_SERDES_DC_COUPLE);
            }
        }

        SetOobMode(iPins, pinIndex, EV_SERDES_OOB_DIS);
    }

    if (relayCtrl & EV_SERDES_PPMU_REMOTE) {
        // commented out in orginal code but add BPMUDRVCFG to clear the ForceConnect(bit9 BPMUDRVCFG) to support Voltage Meter mode
        // which has sense line hardwired(so no disconnect issue)
        //serdes_set_sense_mode( iPins, EV_PLUTO_SENSE_REMOTE );
        HsioCtrl->HsioWrite(BPMUDRVCFG, iPins,  pinIndex, (unsigned int)HSIO_PPMUDRV_DIS_CONN, HsioIterator::hsio_resource_grp_1, "w BPMUDRVCFG.%d 0x%08x");
        //evWrite( BPMUDRVEN,  iPins, UnsignedS(0x1) );
    }

    if (relayCtrl & EV_SERDES_PPMU_LOCAL) {
        // commented out in orginal code but adding back BPMUDRVCFG  PPMUDRV_CONN here to match with VI.Connect options
        //serdes_set_sense_mode( iPins, EV_PLUTO_SENSE_LOCAL );
        HsioCtrl->HsioWrite(BPMUDRVCFG, iPins,  pinIndex, (unsigned int)HSIO_PPMUDRV_CONN, HsioIterator::hsio_resource_grp_1, "w BPMUDRVCFG.%d 0x%08x");
        HsioCtrl->StateMachine.SetHSIOPpmuFlag(iPins, pinIndex, true);
        //evWrite( BPMUDRVEN,  iPins, 0x1 );
    }

    HsioCtrl->PPmuNotBusy(iPins, pinIndex, (HSIO_CPU_FIFO_NOT_EMPTY |
                                            HSIO_DUT_RLY_BUSY |
                                            HSIO_ANY_BUSY));

    HsioCtrl->DelayMgr->Wait(EVr_DELAY_VALUE(userDelay, EVr_PIN_RELAY_DELAY)); // do the relay delay before changing vterm state

    // since we are connecting, the vterm state needs to be applied now
    // see EVe_SerdesPinMode::SetPinMode() for how the vterm state gets cached
    if (relayCtrl & EV_SERDES_DCL) {

        bool vterm_off = false;
        int load_mode = 0;
        int tChan = NO_MORE_RESOURCES;
        int chanInst;
        HsioIterator HsioChanIter(iPins, HsioIterator::hsio_resource_grp_4_rx, pinIndex);
        while ((tChan = HsioChanIter.Next()) != NO_MORE_RESOURCES) {
            chanInst = HsioChanIter.GetInstance();
            vterm_off = HsioCtrl->StateMachine.GetHSIOVTermState(chanInst);
            if (vterm_off) {
                load_mode = EVh_LODI_TERM_DIS_WE | EVh_LODI_TERM_DIS_BIT; // vterm off
            }
            else {
                load_mode = EVh_LODI_TERM_DIS_WE; // vterm on
            }
            evReg.Write(LORXCSR, tChan, load_mode);
            TR_DEBUG2(EV_HSIO_DEBUG, BIT_24, 0, "w LORXCSR.%d 0x%08x", chanInst, load_mode);
        }

        HsioCtrl->StateMachine.RestoreHSIODrvMode( iPins, pinIndex );
    }
    RTTS_TRACE0(TR_CONNECT, "serdes_connect complete");
}

void
CSerdesConnect::DisconnectPins(const utl_IPinML& iPins, int pinIndex, ev_RTLS_serdes_relays relayCtrl, double userDelay)
{
//    Region_Timer rt("serdes_disconnect", __FILE__, __LINE__, 0);
    TR_DEBUG3 (EV_HSIO_DEBUG,BIT_1,0,"DisconnectPins(%d, %d, %f)", (int) iPins.GetPgid(), relayCtrl, userDelay);

    if (relayCtrl & EV_SERDES_DCL) {

        HsioIterator HsioChanIter(iPins, HsioIterator::hsio_resource_grp_1, pinIndex);
        int tChan = NO_MORE_RESOURCES;
        int chanInst;
        while ((tChan = HsioChanIter.Next()) != NO_MORE_RESOURCES) {
            chanInst = HsioChanIter.GetInstance();
            int tOffset = chanInst % HSIO_NUM_RESOURCES_PER_LANE;
            if ((tOffset == HSIO_TX_P_NORMALIZED_RES) || (tOffset == HSIO_TX_N_NORMALIZED_RES)) {
                evReg.Write(STXDPCTL, tChan, HSIO_ENA_OOB);
                TR_DEBUG2(EV_HSIO_DEBUG ,BIT_24, 0, "w STXDPCTL.%d 0x%08x", HsioChanIter.GetInstance(), HSIO_ENA_OOB);
                HsioCtrl->StateMachine.SetHSIOSTXDPCTL(chanInst, HSIO_ENA_OOB);
            }

            if (HsioCtrl->StateMachine.GetHsioDcCoupling(chanInst)) { // DC coupling
                SetDutRlyMode(tChan, chanInst, EV_SERDES_AC_COUPLE);
            }
        }
    }

    if ((relayCtrl & EV_SERDES_PPMU_LOCAL) || (relayCtrl & EV_SERDES_PPMU_REMOTE)) {
        DisconnectPpmu( iPins, pinIndex );
    }

    HsioCtrl->PPmuNotBusy(iPins, pinIndex, (HSIO_CPU_FIFO_NOT_EMPTY |
                                            HSIO_DUT_RLY_BUSY |
                                            HSIO_ANY_BUSY));

    HsioCtrl->DelayMgr->Wait(EVr_DELAY_VALUE(userDelay, EVr_PIN_RELAY_DELAY));
    RTTS_TRACE0(TR_DISCONNECT, "serdes_disconnect complete");
}

tr_error_codes_t CSerdesConnect::GetConnect(const utl_IPinML& iPins, int pinIndex, ev_RTLS_serdes_relays &relayCtrl, double &delay)
{
    //    Region_Timer rt("GetConnect", __FILE__, __LINE__, 0);
    TR_DEBUG3 (EV_HSIO_DEBUG,BIT_1,0,"GetConnect(%d, %d, %f)", (int) iPins.GetPgid(), relayCtrl, delay);

    int regVal;
    tr_error_codes_t err_code = EVe_NO_ERROR;

    HsioCtrl->PPmuNotBusy(iPins, pinIndex, HSIO_CPU_FIFO_NOT_EMPTY);
    relayCtrl = (ev_RTLS_serdes_relays) 0;
    HsioCtrl->PPmuNotBusy(iPins, pinIndex, HSIO_CPU_FIFO_NOT_EMPTY | HSIO_ANY_BUSY);

    regVal = HsioCtrl->HsioRead(BDUTRLYCTL, iPins, pinIndex, HsioIterator::hsio_resource_grp_1 );
    if (regVal == TR_MULTI_INT) {
        relayCtrl = EV_SERDES_NO_RELAY;
        err_code = EVe_LIMIT_ERROR;
    } else {
        regVal = regVal & HSIO_RELAY_MASK;
        if (regVal == 1)
            relayCtrl = EV_SERDES_DCL;
        else
            relayCtrl = EV_SERDES_NO_RELAY;
    }

    delay = 0.0;

    return err_code;
}


void
CSerdesConnect::SetOobMode(const utl_IPinML& iPins, int pinIndex, EV_SERDES_OOB_MODE oob_mode)
{
    TR_DEBUG3 (EV_HSIO_DEBUG,BIT_1,0,"SetOobMode(%d, %d, %d)", (int) iPins.GetPgid(), pinIndex, oob_mode);
    unsigned int regVal = 0x0;
    if (oob_mode == EV_SERDES_OOB_ENA)
        regVal = HSIO_ENA_OOB;
    else if (oob_mode == EV_SERDES_OOB_DIS)
        regVal = HSIO_DIS_OOB;

    HsioCtrl->HsioWrite(STXDPCTL, iPins, pinIndex, regVal, HsioIterator::hsio_resource_grp_1, "w STXDPCTL.%d 0x%08x" );
    HsioCtrl->StateMachine.SetHSIOSTXDPCTL(iPins, pinIndex, regVal);
}

void
CSerdesConnect::SetDutRlyMode(int tChan, int chanInst, ev_RTLS_serdes_couple relayMode)
{
    TR_DEBUG3 (EV_HSIO_DEBUG,BIT_1,0,"CSerdesConnect:SetDutRlyMode(%d, %d, %d)", tChan, chanInst, relayMode);

    double vtermVal = 0.0;
    int tOffset = chanInst % HSIO_NUM_RESOURCES_PER_LANE;

    if (relayMode == EV_SERDES_DC_COUPLE) {
        // Make sure the FIFO is empty and LODI DAC has realized
        HsioCtrl->PPmuNotBusy(tChan, HSIO_CPU_FIFO_NOT_EMPTY | HSIO_ANY_BUSY);  // OK
        evReg.Write(BDUTRLYCTL, tChan, HSIO_DUT_RLY_DC);
        TR_DEBUG2(EV_HSIO_DEBUG ,BIT_24, 0, "w BDUTRLYCTL.%d 0x%08x", chanInst, HSIO_DUT_RLY_DC);
    }
    else if (relayMode == EV_SERDES_AC_COUPLE) {

        if ((tOffset == HSIO_RX_P_NORMALIZED_RES) || (tOffset == HSIO_RX_N_NORMALIZED_RES)) {
            vtermVal = HsioCtrl->StateMachine.GetHSIOVTermVal(chanInst);
            if (!F_SPECIFIED(vtermVal))
                vtermVal = HSIO_VTERM_DFLT;
            HsioCtrl->HsioWrite(BVCTRMREF, tChan, vtermVal, "w BVCTRMREF.%d %f");
            evReg.Write(LORXCSR, tChan, EVh_LODI_TERM_DIS_WE);
            TR_DEBUG2(EV_HSIO_DEBUG ,BIT_24, 0, "w LORXCSR.%d 0x%08x", chanInst, EVh_LODI_TERM_DIS_WE);
        }

        // Make sure the FIFO is empty and LODI DAC has realized
        HsioCtrl->PPmuNotBusy(tChan, HSIO_CPU_FIFO_NOT_EMPTY | HSIO_ANY_BUSY);  //
        evReg.Write(BDUTRLYCTL, tChan, HSIO_DUT_RLY_AC);
        TR_DEBUG2(EV_HSIO_DEBUG ,BIT_24, 0, "w BDUTRLYCTL.%d 0x%08x", chanInst, HSIO_DUT_RLY_AC);

    }

}

void
CSerdesConnect::DisconnectPpmu(const utl_IPinML& iPins, int pinIndex)
{
    HsioCtrl->HsioWrite(BPMUDRVCFG, iPins, pinIndex, (unsigned int)HSIO_PPMUDRV_DIS_CONN, HsioIterator::hsio_resource_grp_1, "w BPMUDRVCFG.%d 0x%08x");
//  disable the ppmu_sense line will affect the measure V result after reconnect or VI.Initialization.
//  HsioCtrl->HsioWrite(BPMUCFG, iPins, pinIndex, (unsigned int)HSIO_DIS_PPMU_SENSE, HsioIterator::hsio_resource_grp_1, "w BPMUCFG.%d 0x%08x");
    HsioCtrl->HsioWrite(BPMUFSCOMP, iPins, pinIndex, (unsigned int)HSIO_FSCOMP_DFLT, HsioIterator::hsio_resource_grp_1, "w BPMUFSCOMP.%d 0x%08x");
    HsioCtrl->StateMachine.SetHSIOPpmuFlag(iPins, pinIndex, false);
}

void
CSerdesConnect::EnterDutSafe(const utl_IPinML& iPins, int pinIndex)
{
    TR_DEBUG2 (EV_HSIO_DEBUG,BIT_1,0,"CSerdesConnect:EnterDutSafe(%d, %d)", iPins.GetPgid(), pinIndex);

    HsioIterator HsioChanIter(iPins, HsioIterator::hsio_resource_grp_1, pinIndex);
    int tChan = NO_MORE_RESOURCES;
    int chanInst;
    while ((tChan = HsioChanIter.Next()) != NO_MORE_RESOURCES) {
        chanInst = HsioChanIter.GetInstance();
        int tOffset = chanInst % HSIO_NUM_RESOURCES_PER_LANE;
        if ((tOffset == HSIO_TX_P_NORMALIZED_RES) || (tOffset == HSIO_TX_N_NORMALIZED_RES)) {
            evReg.Write(STXDPCTL, tChan, HSIO_ENA_OOB);
            TR_DEBUG2(EV_HSIO_DEBUG ,BIT_24, 0, "w STXDPCTL.%d 0x%08x", chanInst, HSIO_ENA_OOB);
            HsioCtrl->StateMachine.SetHSIOSTXDPCTL(chanInst, HSIO_ENA_OOB);
        }

        SetDutRlyMode(tChan, chanInst, EV_SERDES_AC_COUPLE);

        // Close Soft Hiz Rly, Drive VTT channels 0 volt
        evReg.Write(BPMUVRANGE, tChan, HSIO_Sel_RT_HIZ);
        TR_DEBUG2(EV_HSIO_DEBUG ,BIT_24, 0, "w BPMUVRANGE.%d 0x%08x", chanInst, HSIO_Sel_RT_HIZ);
        evReg.Write(BPMUIRANGE, tChan, HSIO_IRANGE_WE | HSIO_8MA_IRANGE);
        TR_DEBUG2(EV_HSIO_DEBUG ,BIT_24, 0, "w BPMUIRANGE.%d 0x%08x", chanInst, HSIO_IRANGE_WE | HSIO_8MA_IRANGE);
        evReg.Write(BPMUCFG, tChan, HSIO_PPMU_LOOP_ENA);
        TR_DEBUG2(EV_HSIO_DEBUG ,BIT_24, 0, "w BPMUCFG.%d 0x%08x", chanInst, HSIO_PPMU_LOOP_ENA);

        // disconnect ppmu
        evReg.Write(BPMUDRVCFG, tChan, HSIO_PPMUDRV_DIS_CONN);
        TR_DEBUG2(EV_HSIO_DEBUG ,BIT_24, 0, "w BPMUDRVCFG.%d 0x%08x", chanInst, HSIO_PPMUDRV_DIS_CONN);

        HsioCtrl->StateMachine.SetDutSafeFlag(chanInst, true);
    }

    HsioCtrl->HsioWrite (SLVLCTRL, iPins, pinIndex, (unsigned int)HSIO_SLV_DUT_SAFE_EN, HsioIterator::hsio_resource_grp_16, "w SLVLCTRL.%d 0x%08x");
    SetInh(iPins, pinIndex, false);
    HsioCtrl->PPmuNotBusy( iPins, pinIndex, (HSIO_CPU_FIFO_NOT_EMPTY | HSIO_ANY_BUSY | HSIO_DUT_RLY_BUSY | HSIO_DAC_BUSY) );

}


void
CSerdesConnect::ExitDutSafe(const utl_IPinML& iPins, int pinIndex)
{
    TR_DEBUG2 (EV_HSIO_DEBUG,BIT_1,0,"CSerdesConnect:ExitDutSafe(%d, %d)", iPins.GetPgid(), pinIndex);

    HsioIterator HsioChanIter(iPins, HsioIterator::hsio_resource_grp_1, pinIndex);
    int tChan = NO_MORE_RESOURCES;
    int chanInst;
    while ((tChan = HsioChanIter.Next()) != NO_MORE_RESOURCES) {
        chanInst = HsioChanIter.GetInstance();
        int tOffset = chanInst % HSIO_NUM_RESOURCES_PER_LANE;
        if ((tOffset == HSIO_TX_P_NORMALIZED_RES) || (tOffset == HSIO_TX_N_NORMALIZED_RES)) {
            evReg.Write(STXDPCTL, tChan, HSIO_DIS_OOB); // disable OOB
            TR_DEBUG2(EV_HSIO_DEBUG ,BIT_24, 0, "w STXDPCTL.%d 0x%08x", chanInst, HSIO_DIS_OOB);
            HsioCtrl->StateMachine.SetHSIOSTXDPCTL(chanInst, HSIO_DIS_OOB);
        }

        // open HiZ Rly
        evReg.Write(BPMUVRANGE, tChan, HSIO_Sel_CPU_HIZ);
        TR_DEBUG2(EV_HSIO_DEBUG ,BIT_24, 0, "w BPMUVRANGE.%d 0x%08x", chanInst, HSIO_Sel_CPU_HIZ);

        // update cache
        HsioCtrl->StateMachine.SetDutSafeFlag(chanInst, false);

    }

    HsioCtrl->HsioWrite (SLVLCTRL, iPins, pinIndex, (unsigned int)HSIO_SLV_DUT_SAFE_DIS, HsioIterator::hsio_resource_grp_16, "w SLVLCTRL.%d 0x%08x");
    SetInh(iPins, pinIndex, true); // un-inhinit the resources

    HsioCtrl->PPmuNotBusy( iPins, pinIndex, (HSIO_CPU_FIFO_NOT_EMPTY | HSIO_ANY_BUSY | HSIO_DUT_RLY_BUSY | HSIO_DAC_BUSY) );
}

void
CSerdesConnect::SetInh(const utl_IPinML& iPins, int pinIndex, bool update)
{
    TR_DEBUG3 (EV_HSIO_DEBUG,BIT_1,0,"CSerdesConnect:SetInh(%d, %d, %d)", iPins.GetPgid(), pinIndex, update);

    memset(INH_CACHE, 0, sizeof(int) * (m_MaxResourcePerSystem/INH_PIN_PER_REG));

    HsioIterator HsioChanIter(iPins, HsioIterator::hsio_resource_grp_1, pinIndex);
    int tChan = NO_MORE_RESOURCES;
    while ((tChan = HsioChanIter.Next()) != NO_MORE_RESOURCES) {
        int tInhIdx = (HsioChanIter.GetInstance()) / INH_PIN_PER_REG;
        int tInhOffset = (HsioChanIter.GetInstance()) % INH_PIN_PER_REG;
        int tPos = tInhOffset << 1; // mult by 2
        if (update)
            INH_CACHE[tInhIdx] = INH_CACHE[tInhIdx] | (BIT0 << (tPos + 1));
        else {
            // assert inhibit for cache
            INH_CACHE[tInhIdx] = INH_CACHE[tInhIdx] | (BIT0 << tPos) | (BIT0 << (tPos + 1));
        }
    }

    HsioIterator HsioChanIter2(iPins, HsioIterator::hsio_resource_grp_16, pinIndex);
    while ((tChan = HsioChanIter2.Next()) != NO_MORE_RESOURCES) {
        int tInhIdx = (HsioChanIter2.GetInstance()) / INH_PIN_PER_REG;
        int pinOffset = (HsioChanIter2.GetInstance()) % HSIO_NUM_RESOURCE_PER_INSTRUMENT;
        if ( pinOffset < INH_PIN_PER_REG) {
            evReg.Write(BLVLINHL, tChan, INH_CACHE[tInhIdx]);
            TR_DEBUG2(EV_HSIO_DEBUG, BIT_24, 0, "w BLVLINHL.%d 0x%08x", HsioChanIter2.GetInstance(), INH_CACHE[tInhIdx]);
        }
        else {
            evReg.Write(BLVLINHH, tChan, INH_CACHE[tInhIdx]);
            TR_DEBUG2(EV_HSIO_DEBUG, BIT_24, 0, "w BLVLINHH.%d 0x%08x", HsioChanIter2.GetInstance(), INH_CACHE[tInhIdx]);
       }
    }
}

void
CSerdesConnect::ToggleInhIfDutConnected(const utl_IPinML& iPins, int pinIndex, bool bInhFlag)
{
    // if bInhFlag = false then set Inhibit, else set uninhibit

    HsioCtrl->PPmuNotBusy(iPins, pinIndex, EVr_HSIO_CPU_FIFO_NOT_EMPTY | EVr_HSIO_DAC_BUSY);
    memset(INH_CACHE, 0, sizeof(int) * (m_MaxResourcePerSystem/INH_PIN_PER_REG));

    HsioIterator HsioChanIter(iPins, HsioIterator::hsio_resource_grp_1, pinIndex);
    int tChan = NO_MORE_RESOURCES;
    while ((tChan = HsioChanIter.Next()) != NO_MORE_RESOURCES) {
        int chanInst = HsioChanIter.GetInstance();
        if ( HsioCtrl->StateMachine.GetDutSafeFlag( chanInst ) == false ) {
            int tInhIdx = chanInst / INH_PIN_PER_REG;
            int tInhOffset = chanInst % INH_PIN_PER_REG;
            int tPos = tInhOffset << 1; // mult by 2
            if (bInhFlag)
                INH_CACHE[tInhIdx] = INH_CACHE[tInhIdx] | (BIT0 << (tPos + 1));
            else {
                // assert inhibit for cache
                INH_CACHE[tInhIdx] = INH_CACHE[tInhIdx] | (BIT0 << tPos) | (BIT0 << (tPos + 1));
            }
        }
    }

    HsioIterator HsioChanIter2(iPins, HsioIterator::hsio_resource_grp_16, pinIndex);
    while ((tChan = HsioChanIter2.Next()) != NO_MORE_RESOURCES) {
        int chanInst = HsioChanIter2.GetInstance();
        if ( HsioCtrl->StateMachine.GetDutSafeFlag( chanInst ) == false ) {
            int tInhIdx = chanInst / INH_PIN_PER_REG;
            int pinOffset = chanInst % HSIO_NUM_RESOURCE_PER_INSTRUMENT;
            if ( pinOffset < INH_PIN_PER_REG) {
                evReg.Write(BLVLINHL, tChan, INH_CACHE[tInhIdx]);
                TR_DEBUG2(EV_HSIO_DEBUG, BIT_24, 0, "w BLVLINHL.%d 0x%08x", HsioChanIter2.GetInstance(), INH_CACHE[tInhIdx]);
            }
            else {
                evReg.Write(BLVLINHH, tChan, INH_CACHE[tInhIdx]);
                TR_DEBUG2(EV_HSIO_DEBUG, BIT_24, 0, "w BLVLINHH.%d 0x%08x", HsioChanIter2.GetInstance(), INH_CACHE[tInhIdx]);
           }
        }
    }
}

