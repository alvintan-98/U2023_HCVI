/*
 * HSIO_SupportPinMode.cpp
 *
 *  Created on: Apr 4, 2011
 *      Author: cjones
 */
#include <HsioCtrl.h>

CSerdesPinMode::CSerdesPinMode () :
    HsioCtrl (NULL)
{
}

void
CSerdesPinMode::Initialize ()
{
    HsioCtrl = CHsioCtrl::GetInstance();
}

void
CSerdesPinMode::SetCompareMode(const utl_IPinML& iPins, const SerdesCmpModeM1D& cmpMode)
{
    TR_DEBUG2 (EV_HSIO_DEBUG,BIT_1,0,"CSerdesPinMode:SetCompareMode(%d, %d)", iPins.GetPgid(), cmpMode.GetScalarValue());

    utl_IPinMLIter piter;
    utl_IREnumM1DIter cmpModeIter(cmpMode, piter);

    // Iterate thru the iPins
    for (piter = iPins.Begin(NO_SITES); !piter.End(); piter++) {
        SetCompareMode( iPins, (*piter).GetPinIndex(), *cmpModeIter );
    }
}

void
CSerdesPinMode::SetCompareMode(const utl_IPinML& iPins, int pinIndex, const int mode)
{
    int tChan = -1;
    HsioIterator HsioChanIter(iPins, HsioIterator::hsio_resource_grp_4_rx, pinIndex);
    while ((tChan = HsioChanIter.Next()) != NO_MORE_RESOURCES) {
        int chanInst = HsioChanIter.GetInstance();
        int LaneIndex = ((chanInst % HSIO_NUM_RESOURCES_PER_SD) / HSIO_NUM_LANES_PER_SD)*2;
        unsigned int regData = 0;
        if (mode == SERDES_CMP_MODE_OFF)
            regData = 0x03 << LaneIndex;
        else
            regData = 0x02 << LaneIndex;
        HsioCtrl->HsioWrite(SCMPCHMSK, tChan, regData, "w SCMPCHMSK.%d 0x%08x");
    }
}

void
CSerdesPinMode::SetCommonMode(const utl_IPinML& iPins, const SerdesCommonModeM1D& commonMode)
{
    TR_DEBUG2 (EV_HSIO_DEBUG,BIT_1,0,"CSerdesPinMode:SetCommonMode(%d, %d)", iPins.GetPgid(), commonMode.GetScalarValue());

    utl_IPinMLIter piter;
    utl_IREnumM1DIter commonmModeIter(commonMode, piter);

    for (piter = iPins.Begin(NO_SITES); !piter.End(); piter++) {
        int pinIndex = (*piter).GetPinIndex();
        int mode = *commonmModeIter;

        if (mode == SERDES_COM_MODE_ON) {
            Ev_HSIO_Set_Vcom_Flag(iPins, pinIndex, true);
        }
        else if (mode == SERDES_COM_MODE_OFF)
            Ev_HSIO_Set_Vcom_Flag(iPins, pinIndex, false);
    }
}

void
CSerdesPinMode::SetDriveMode(const utl_IPinML& iPins, const SerdesDrvModeM1D& drvMode)
{
    TR_DEBUG2 (EV_HSIO_DEBUG,BIT_1,0,"CSerdesPinMode:SetDriveMode(%d, %d)", iPins.GetPgid(), drvMode.GetScalarValue());

    utl_IPinMLIter piter;
    utl_IREnumM1DIter drvModeIter(drvMode, piter);

    // Iterate thru the iPins
    for (piter = iPins.Begin(NO_SITES); !piter.End(); piter++) {
        SetDriveMode( iPins, (*piter).GetPinIndex(), *drvModeIter );
    }
}

void
CSerdesPinMode::SetDriveMode(const utl_IPinML& iPins, int pinIndex, const int mode)
{
    int tChan = -1;

    if (mode == SERDES_DRV_MODE_PAT) {
        // Iterate thru the test channels
        HsioIterator HsioChanIter(iPins, HsioIterator::hsio_resource_grp_1, pinIndex);
        while ((tChan = HsioChanIter.Next()) != -1) {
            int chanInst = HsioChanIter.GetInstance();
            int tOffset = chanInst %  HSIO_NUM_RESOURCES_PER_LANE;
            if (tOffset == HSIO_TX_P_NORMALIZED_RES || tOffset == HSIO_TX_N_NORMALIZED_RES) {
                int oob = LODI_OOB_DINH_EN | LODI_OOB_DINH_ON_WE | LODI_OOB_LVL_SHIFT_WE;    // 0x5 | (0x8 << 3);
                evReg.Write(LOTXOOBCTL, tChan, oob);
                TR_DEBUG2(EV_HSIO_DEBUG, BIT_24, 0, "w LOTXOOBCTL.%d 0x%08x", chanInst, oob);
                HsioCtrl->StateMachine.SetHSIOOOBCTL(chanInst, oob);
                int dp = EVr_SERDES_TX_DIAG_OOB_EN_OFF;                                      // 0x2 << 14;
                evReg.Write(STXDPCTL, tChan, dp);
                TR_DEBUG2(EV_HSIO_DEBUG, BIT_24, 0, "w STXDPCTL.%d 0x%08x", chanInst, dp);
                HsioCtrl->StateMachine.SetHSIOSTXDPCTL(chanInst, dp);
                evReg.Write(LOTXCSR, tChan, LODI_TX_CSR_DRV_SEL_WE | LODI_TX_CSR_DRV_SEL_DRV2); // switch to Lapis 0x05
                TR_DEBUG2(EV_HSIO_DEBUG, BIT_24, 0, "w LOTXCSR.%d 0x%08x", chanInst, LODI_TX_CSR_DRV_SEL_WE | LODI_TX_CSR_DRV_SEL_DRV2);
            }
        }
    } // if drvMode == SERDES_DRV_MODE_PAT
    else {
        unsigned int dp = (EVr_SERDES_TX_DIAG_OOB_ON | EVr_SERDES_TX_DIAG_OOB_EN_ON);
        // pshifton = mshifton =0, shiftpol = 1
        unsigned int oob = (LODI_OOB_LVL_SHIFTPOL | LODI_OOB_LVL_SHIFT_WE | LODI_OOB_DINH_ON_WE);    //0x9 << 3 | 0x4;
        if (mode == SERDES_DRV_MODE_HIGH) {
                dp |= EVr_SERDES_TX_LODI_DIAG_ON;     // 0x3 << 18; // p high
        }
        else if (mode == SERDES_DRV_MODE_LOW) {
                dp |= EVr_SERDES_TX_LODI_DIAG_OFF;    // 0x2 << 18; // b high
        }

        HsioCtrl->HsioWrite(STXDPCTL, iPins, pinIndex, dp, HsioIterator::hsio_resource_grp_4_tx, "w STXDPCTL.%d 0x%08x");
        HsioCtrl->StateMachine.SetHSIOSTXDPCTL(iPins, pinIndex, dp);
        HsioCtrl->HsioWrite(LOTXOOBCTL, iPins, pinIndex, oob, HsioIterator::hsio_resource_grp_4_tx, "w LOTXOOBCTL.%d 0x%08x");
        HsioCtrl->StateMachine.SetHSIOOOBCTL(iPins, pinIndex, oob);
        HsioCtrl->HsioWrite(LOTXCSR, iPins, pinIndex, (unsigned int)LODI_TX_CSR_DRV_SEL_WE, HsioIterator::hsio_resource_grp_4_tx, "w LOTXCSR.%d 0x%08x"); // signal from SD FPGA

    }
    HsioCtrl->StateMachine.SetHSIODrvMode(iPins, pinIndex, mode);
}

void
CSerdesPinMode::SetJitterMode(const utl_IPinML& iPins, const SerdesJitterModeM1D& jitterMode)
{
    TR_DEBUG2 (EV_HSIO_DEBUG,BIT_1,0,"CSerdesPinMode:SetJitterMode(%d, %d)", iPins.GetPgid(), jitterMode.GetScalarValue());

    unsigned int jtr_mode;
    utl_IPinMLIter piter;
    utl_IREnumM1DIter jitterModeIter(jitterMode, piter);

    for (piter = iPins.Begin(NO_SITES); !piter.End(); piter++) {
        int pinIndex = (*piter).GetPinIndex();
        int resource = (*piter).GetResource();
        int sd_idx = HSIOSupport::ConvertResourceToSdIndex(resource);
        int mode = *jitterModeIter;
        jtr_mode = EVr_SJITTERCSR_SD_JITTER_SOURCE_SEL_WE | EVr_SJITTERCSR_SD_JITTER_EN_WE;
        if (mode == SERDES_JT_MODE_PATTERN) {
            jtr_mode |= EVr_SJITTERCSR_SD_JITTER_SOURCE_SEL;
            HsioCtrl->HsioWrite(SJITTERCSR, iPins, pinIndex, jtr_mode, HsioIterator::hsio_resource_grp_16_tx, "w SJITTERCSR.%d 0x%08x");
            HsioCtrl->JitterState.SetHSIOJitterModeIsPattern(sd_idx, true);
        }
        else if (mode == SERDES_JT_MODE_OFF) {
            HsioCtrl->HsioWrite(SJITTERCSR, iPins, pinIndex, jtr_mode, HsioIterator::hsio_resource_grp_16_tx, "w SJITTERCSR.%d 0x%08x");
            HsioCtrl->JitterState.SetHSIOJitterModeIsPattern(sd_idx, false);
        }
    }

}

void
CSerdesPinMode::Ev_HSIO_Set_Vcom_Flag(const utl_IPinML& iPins, int pinIndex, bool vcom_ena)
{
    HSIOEvent event;

    event.vcom_op = true;
    event.vcom_flg = vcom_ena;
    HsioCtrl->StateMachine.UpdateStateMachine(iPins, pinIndex, event);
}


void
CSerdesPinMode::SetLoadMode(const utl_IPinML& iPins, const SerdesLoadModeM1D& loadMode)
{
    TR_DEBUG2 (EV_HSIO_DEBUG,BIT_1,0,"CSerdesPinMode:SetLoadMode(%d, %d)", iPins.GetPgid(), loadMode.GetScalarValue());

    int load_mode = 0x0;
    bool vterm_off = false; // false is on (the normal condition), true is off

    utl_IPinMLIter piter;
    utl_IREnumM1DIter loadModeIter(loadMode, piter);

    // Iterate thru the iPins
    for (piter = iPins.Begin(NO_SITES); !piter.End(); piter++) {
        int pinIndex = (*piter).GetPinIndex();
        int mode = *loadModeIter;

        if  (mode == SERDES_LD_MODE_OFF) {
            mode = EVh_LODI_TERM_DIS_WE | EVh_LODI_TERM_DIS_BIT;
            vterm_off = true;
        }
        else if (mode == SERDES_LD_MODE_VTT) {
            mode = EVh_LODI_TERM_DIS_WE;
            vterm_off = false;
        }
        // load mode must be delayed, if we are in dut safe mode, until after "connect"
        // any iPins which are not in DUT safe mode get vterm mode applied now
        // if the pin is AC coupled, and use asks for vterm off, we will ignore his request
        //since this will cause an error condition (yellow led)
        int tChan = -1;;
        bool dc_coupled = false;
        bool dut_safe = false;
        HsioIterator HsioChanIter(iPins, HsioIterator::hsio_resource_grp_4_rx, pinIndex);
        while ((tChan = HsioChanIter.Next()) != -1) {
            int chanInst = HsioChanIter.GetInstance();
            dut_safe = HsioCtrl->StateMachine.GetDutSafeFlag(chanInst);
            dc_coupled = HsioCtrl->StateMachine.GetHsioDcCoupling(chanInst) & 0x1;

            if (dc_coupled) { // if it is dc coupled, can set the user's desired state, but not necessarily apply it yet
                HsioCtrl->StateMachine.SetHSIOVTermState(chanInst, vterm_off); // set the vterm enable cache value to what the user specified
            }
            else {
                vterm_off = false; // override the user state if necessary
                HsioCtrl->StateMachine.SetHSIOVTermState(chanInst, vterm_off); // set the cache value to vterm enable
            }
            if (!dc_coupled && vterm_off) { // error condition, may want to insert an error here
                vterm_off = false;
            }

            if (!dut_safe) { // apply the value
                if (vterm_off) {
                    mode = EVh_LODI_TERM_DIS_WE | EVh_LODI_TERM_DIS_BIT; // vterm off
                }
                else {
                    mode = EVh_LODI_TERM_DIS_WE; // vterm on
                }
                evReg.Write(LORXCSR, tChan, load_mode);
                TR_DEBUG2(EV_HSIO_DEBUG, BIT_24, 0, "w LORXCSR.%d 0x%08x", chanInst, load_mode);
           }
        }
    } // for

}


