/*
 * HSIO_SupportLevels.cpp
 *
 *  Created on: Apr 5, 2011
 *      Author: cjones
 */

#include <HsioCtrl.h>

using namespace UTL;

const double  HSIO_EMPHASIS_RESOLUTION           =  1.0/32;
const double  EQUAL_RNG_0 = 0.25;
const double  EQUAL_RNG_1 = 0.50;
const double  EQUAL_RNG_2 = 0.75;
const double  EQUAL_RNG_3 = 1.00;

CSerdesLevels::CSerdesLevels()
{
    HsioCtrl = NULL;
    savedLOTXOOBCTL.Resize(4,0); // fill with something... will resize later when needed.
}
void CSerdesLevels::Initialize()
{
    HsioCtrl = CHsioCtrl::GetInstance();
    vihProp = vilProp = vobProp = vcomProp = emphasisProp = vodProp = vrefProp = equalizationProp = NULL;
}

void CSerdesLevels::SetVIHVIL(const utl_IPinML& iPins, const FloatM1D&  vih, const FloatM1D&  vil)
{

    utl_IPinMLIter pinIter;
    utl_IRFloatM1DIter IterVih(vih, pinIter);
    utl_IRFloatM1DIter IterVil(vil, pinIter);

    TR_DEBUG0(EV_HSIO_DEBUG,BIT_1,0,"CSerdesLevels::SetVIHVIL(...)");

    LodiLevelPreSetup(iPins, -1);
    for (pinIter = iPins.Begin(NO_SITES); !pinIter.End(); ++pinIter) {
       int   pinIndex = (*pinIter).GetPinIndex();
       double lodiVih = *IterVih;
       double lodiVis = *IterVil - lodiVih;

       HsioCtrl->HsioWrite(BDRHREF, iPins, pinIndex, lodiVih, HsioIterator::hsio_resource_grp_4_tx, "w BDRHREF.%d %f");
       HsioCtrl->HsioWrite(BDRSREF, iPins, pinIndex, lodiVis, HsioIterator::hsio_resource_grp_4_tx, "w BDRSREF.%d %f");
    }
    LodiLevelPostSetup(iPins, -1);

}

void CSerdesLevels::SetVOB(const utl_IPinML& iPins, const FloatM1D& vob)
{
    double lodiShift;
    utl_IPinMLIter pinIter;
    utl_IRFloatM1DIter vobIter(vob, pinIter);

    TR_DEBUG0(EV_HSIO_DEBUG,BIT_1,0,"CSerdesLevels::SetVOB(...)");

    // save what was programmed into LOTXOOBCTL
    savedLOTXOOBCTL.Resize(iPins.GetNumPins(), 0);
    HsioCtrl->HsioRead(LOTXOOBCTL, iPins, -1, savedLOTXOOBCTL, HsioIterator::hsio_resource_grp_4_tx);
    // polling for DAC busy
    HsioCtrl->PPmuNotBusy(iPins, -1,EVr_HSIO_CPU_FIFO_NOT_EMPTY | EVr_HSIO_DAC_BUSY | EVr_HSIO_ANY_BUSY);
    // Diagnostic mode for the term signal p/n H/L Shift off
    HsioCtrl->HsioWrite(STXDPCTL, iPins, -1, (unsigned int) (0x3 << 14) | (0x3 << 16), HsioIterator::hsio_resource_grp_4_tx, "w STXDPCTL.%d 0x%08x");
    // setup the lodi to generate Vih on both iPins (p,n) when term is low
    HsioCtrl->HsioWrite(LOTXOOBCTL, iPins, -1, (unsigned int) 0x7 | ( 0x8 << 3), HsioIterator::hsio_resource_grp_4_tx, "w LOTXOOBCTL.%d 0x%08x");
    HsioCtrl->serdesConnect.ToggleInhIfDutConnected(iPins, -1, false);   // set inhibit flag if connected to DUT

    int tChan = NO_MORE_RESOURCES;
    HsioIterator HsioChanIter(iPins, HsioIterator::hsio_resource_grp_4_tx);
    while ((tChan = HsioChanIter.Next()) != NO_MORE_RESOURCES) {
        const utl_PinSRec *pinSRec = HsioChanIter.GetPinSRec();
        int instance = HsioChanIter.GetInstance();
        double fvob = vob[HsioChanIter.GetSite()][pinSRec->GetPinIndex()];
        double fvih = vihProp -> GetCache(instance);

        lodiShift = fvob - fvih;
        HsioCtrl->HsioWrite(BVSFTP, tChan, lodiShift, "w BVSFTP.%d %f");
        HsioCtrl->HsioWrite(BVSFTN, tChan, lodiShift, "w BVSFTN.%d %f");
        HsioCtrl->StateMachine.SetHSIOVSFTVal(instance, lodiShift);
    }
    // polling for DAC busy
    HsioCtrl->PPmuNotBusy(iPins, -1,EVr_HSIO_CPU_FIFO_NOT_EMPTY | EVr_HSIO_DAC_BUSY | EVr_HSIO_ANY_BUSY);
    HsioCtrl->HsioWrite(LOTXOOBCTL, iPins, -1, (unsigned int) (0x5 | (0x8 << 3)), HsioIterator::hsio_resource_grp_4_tx, "w LOTXOOBCTL.%d 0x%08x");

    // make sure LOTXOOBCTL has been executed, before execute STXDPCTL  Diag_OOB_EN is true. Bit 16(DO) control the state
    HsioCtrl->PPmuNotBusy(iPins, -1,EVr_HSIO_CPU_FIFO_NOT_EMPTY | EVr_HSIO_DAC_BUSY | EVr_HSIO_ANY_BUSY);
    HsioCtrl->HsioWrite(STXDPCTL, iPins, -1, (unsigned int) (0x2 << 14), HsioIterator::hsio_resource_grp_4_tx, "w STXDPCTL.%d 0x%08x");

    HsioCtrl->PPmuNotBusy(iPins, -1,EVr_HSIO_CPU_FIFO_NOT_EMPTY | EVr_HSIO_DAC_BUSY);
    HsioCtrl->StateMachine.RestoreHsioSTXDPCTL (iPins, -1);    //restore STXDPCTL

    // restore what was programmed in LOTXOOBCTL, 0x44 are the write enable bits
    savedLOTXOOBCTL |= 0x44;
    HsioCtrl->HsioWrite(LOTXOOBCTL, iPins, -1, savedLOTXOOBCTL, HsioIterator::hsio_resource_grp_4_tx, "w LOTX00BCTL.%d %d");

    HsioCtrl->serdesConnect.ToggleInhIfDutConnected(iPins, -1, true);   // uninhibit flag if was connected to DUT

}

void CSerdesLevels::SetVCOM(const utl_IPinML& iPins, const FloatM1D& vcom)
{
    utl_IPinMLIter piter;
    utl_IRFloatM1DIter vcomIter(vcom, piter);

    TR_DEBUG0(EV_HSIO_DEBUG,BIT_1,0,"CSerdesLevels::SetVCOM(...)");

    // Iterate thru the iPins
    LodiLevelPreSetup(iPins, -1);
    for (piter = iPins.Begin(NO_SITES); !piter.End(); piter++) {
        int pinIndex = (*piter).GetPinIndex();
        double fvcom = *vcomIter;
        HsioCtrl->HsioWrite(BPMUVF, iPins, pinIndex, fvcom, HsioIterator::hsio_resource_grp_1, "w BPMUVF.%d %f" );
        HsioCtrl->StateMachine.SetHSIOVComVal(iPins, pinIndex, fvcom);
    }
    LodiLevelPostSetup(iPins, -1);
}


void CSerdesLevels::SetEMPHASIS(const utl_IPinML& iPins, const FloatM1D& emphasis)
{
    utl_IPinMLIter piter;
    utl_IRFloatM1DIter emphasisIter(emphasis, piter);

    TR_DEBUG0(EV_HSIO_DEBUG,BIT_1,0,"CSerdesLevels::SetEMPHASIS(...)");

     // Iterate thru the iPins
    for (piter = iPins.Begin(NO_SITES); !piter.End(); piter++) {
        int pinIndex = (*piter).GetPinIndex();
        double fempha = *emphasisIter;
        unsigned int value = static_cast<unsigned int>(static_cast<int>(fabs(fempha) / HSIO_EMPHASIS_RESOLUTION));
        if (value > EVr_LOTXPRPKSD_PPMU_EMPHASIS_MASK) {
            value = EVr_LOTXPRPKSD_PPMU_EMPHASIS_MASK; // make sure 100% get MAX Emphasis amplitude
        }
        unsigned int regData = value & EVr_LOTXPRPKSD_PPMU_EMPHASIS_MASK;

        HsioCtrl->HsioWrite(LOTXPRPKSD, iPins, pinIndex, regData, HsioIterator::hsio_resource_grp_4_tx, "w LOTXPRPKSD.%d 0x%08x");
        HsioCtrl->HsioWrite(LOTXPRPKSI, iPins, pinIndex, regData, HsioIterator::hsio_resource_grp_4_tx, "w LOTXPRPKSI.%d 0x%08x");
    }

    // computePeakSettingFromPercentage is in /vobs/src/tpa_lib/common/ev_hsio_support.cxx
    // int ret_data = (int) ((pcnt /  EMPHA_RSL) - 0.5);
    // int reg_emphasis = (computePeakSettingFromPercentage(Emphasis)) & EVr_HSIO_PPMU_EMPHASIS_MASK;
    // HsioWrite(LOTXPRPKSD, PinDef, reg_emphasis);
    // HsioWrite(LOTXPRPKSI, PinDef, reg_emphasis);

}
void CSerdesLevels::SetVOD(const utl_IPinML& iPins, const FloatM1D& vod)
{
    utl_IPinMLIter piter;
    utl_IRFloatM1DIter vodIter(vod, piter);

    TR_DEBUG0(EV_HSIO_DEBUG,BIT_1,0,"CSerdesLevels::SetVOD(...)");

    // Iterate thru the iPins
    for (piter = iPins.Begin(NO_SITES); !piter.End(); piter++) {
        int pinIndex = (*piter).GetPinIndex();
        double fvod = *vodIter;
        HsioCtrl->HsioWrite(BDCRHREF, iPins, pinIndex, fvod, HsioIterator::hsio_resource_grp_4_rx, "w BDCRHREF.%d %f");
    }
    // HsioWrite(BDCRHREF, PinDef, Vod);
}
void CSerdesLevels::SetVREF(const utl_IPinML& iPins, const FloatM1D& vref)
{
    utl_IPinMLIter piter;
    utl_IRFloatM1DIter vrefIter(vref, piter);

    TR_DEBUG0(EV_HSIO_DEBUG,BIT_1,0,"CSerdesLevels::SetVREF(...)");

    // Iterate thru the iPins
    for (piter = iPins.Begin(NO_SITES); !piter.End(); piter++) {
        int pinIndex = (*piter).GetPinIndex();
        double fvref = *vrefIter;
        HsioCtrl->HsioWrite(BVCTRMREF, iPins, pinIndex, fvref, HsioIterator::hsio_resource_grp_4_rx, "w BVCTRMREF.%d %f");
        HsioCtrl->StateMachine.SetHSIOVTermVal(iPins, pinIndex, fvref);
    }
    // HsioWrite(BVCTRMREF, PinDef, Vref);
    // HsioCtrl->StateMachine.SetHSIOVTermVal(PinDef, Vref);
}
void CSerdesLevels::SetEQUALIZATION(const utl_IPinML& iPins, const FloatM1D& equalization)
{
    utl_IPinMLIter piter;
    utl_IRFloatM1DIter equalizationIter(equalization, piter);

    TR_DEBUG0(TR_LEVELS,BIT_1,0,"CSerdesLevels::SetEQUALIZATION(...)");

    // Iterate thru the iPins
    for (piter = iPins.Begin(NO_SITES); !piter.End(); piter++) {
        int pinIndex = (*piter).GetPinIndex();
        double fequal = *equalizationIter;
        unsigned int  regData = 0;

        if ( fequal <  EQUAL_RNG_0 ) regData = 0;
        if ( fequal >= EQUAL_RNG_0 ) regData = 1;
        if ( fequal >= EQUAL_RNG_1 ) regData = 2;
        if ( fequal >= EQUAL_RNG_2 ) regData = 3;

        regData |= EVr_LORXEQHYS_PPMU_EQUALIZER_WR;
        HsioCtrl->HsioWrite(LORXEQHYS, iPins, pinIndex, regData, HsioIterator::hsio_resource_grp_4_rx, "w LORXEQHYS.%d 0x%08x");
    }
    // int reg_equal = (compute_equalizer_bit(Equalization)) | EVr_HSIO_PPMU_EQUALIZER_WR;
    // HsioWrite(LORXEQHYS, PinDef, reg_equal);
}

void CSerdesLevels::LodiLevelPreSetup(const utl_IPinML& iPins, int pinIndex)
{
    // save what was programmed into LOTXOOBCTL
    savedLOTXOOBCTL.Resize(iPins.GetNumPins(), 0);
    HsioCtrl->HsioRead(LOTXOOBCTL, iPins, pinIndex, savedLOTXOOBCTL, HsioIterator::hsio_resource_grp_4_tx);

    HsioCtrl->HsioWrite(BVSFTP, iPins, pinIndex, (double) 0.0, HsioIterator::hsio_resource_grp_4_tx, "w BVSFTP.%d %f");
    HsioCtrl->HsioWrite(BVSFTN, iPins, pinIndex, (double) 0.0, HsioIterator::hsio_resource_grp_4_tx, "w BVSFTN.%d %f");
    // polling for DAC busy
    HsioCtrl->PPmuNotBusy(iPins, pinIndex,EVr_HSIO_CPU_FIFO_NOT_EMPTY | EVr_HSIO_DAC_BUSY | EVr_HSIO_ANY_BUSY);
    // Diagnostic mode for the term signal p/n H/L Shift off
    HsioCtrl->HsioWrite(STXDPCTL, iPins, pinIndex, (unsigned int) (0x3 << 14) | (0x3 << 16), HsioIterator::hsio_resource_grp_4_tx, "w STXDPCTL.%d 0x%08x");
    // setup the lodi to generate Vih on both iPins (p,n) when term is low
    HsioCtrl->HsioWrite(LOTXOOBCTL, iPins, pinIndex, (unsigned int) 0x7 | ( 0x8 << 3), HsioIterator::hsio_resource_grp_4_tx, "w LOTXOOBCTL.%d 0x%08x");
    HsioCtrl->serdesConnect.ToggleInhIfDutConnected(iPins, pinIndex, false);   // set inhibit flag if connected to DUT
}

void CSerdesLevels::LodiLevelPostSetup(const utl_IPinML& iPins, int pinIndex)
{
    // polling for DAC busy
    HsioCtrl->PPmuNotBusy(iPins, pinIndex,EVr_HSIO_CPU_FIFO_NOT_EMPTY | EVr_HSIO_DAC_BUSY | EVr_HSIO_ANY_BUSY);
    HsioCtrl->HsioWrite(LOTXOOBCTL, iPins, pinIndex, (unsigned int) (0x5 | (0x8 << 3)), HsioIterator::hsio_resource_grp_4_tx, "w LOTXOOBCTL.%d 0x%08x");

    // make sure LOTXOOBCTL has been executed, before execute STXDPCTL  Diag_OOB_EN is true. Bit 16(DO) control the state
    HsioCtrl->PPmuNotBusy(iPins, pinIndex,EVr_HSIO_CPU_FIFO_NOT_EMPTY | EVr_HSIO_DAC_BUSY | EVr_HSIO_ANY_BUSY);
    HsioCtrl->HsioWrite(STXDPCTL, iPins, pinIndex, (unsigned int) (0x2 << 14), HsioIterator::hsio_resource_grp_4_tx, "w STXDPCTL.%d 0x%08x");

    HsioCtrl->PPmuNotBusy(iPins, pinIndex,EVr_HSIO_CPU_FIFO_NOT_EMPTY | EVr_HSIO_DAC_BUSY);
    HsioCtrl->StateMachine.RestoreHsioSTXDPCTL (iPins, pinIndex);    //restore STXDPCTL

    HsioCtrl->PPmuNotBusy (iPins, pinIndex,EVr_HSIO_CPU_FIFO_NOT_EMPTY | EVr_HSIO_DAC_BUSY);
    HsioCtrl->StateMachine.RestoreHsioVSFTVal (iPins, pinIndex);

    // restore what was programmed in LOTXOOBCTL
    savedLOTXOOBCTL |= 0x44;
    HsioCtrl->HsioWrite(LOTXOOBCTL, iPins, pinIndex, savedLOTXOOBCTL, HsioIterator::hsio_resource_grp_4_tx, "w LOTX00BCTL.%d %d");

    HsioCtrl->serdesConnect.ToggleInhIfDutConnected(iPins, pinIndex, true);   // uninhibit flag if was connected to DUT
}


void CSerdesLevels::SetPropertyReference(UTL_PROPERTY_FLOAT_PM1D *vihP,
                                         UTL_PROPERTY_FLOAT_PM1D *vilP,
                                         UTL_PROPERTY_FLOAT_PM1D *vobP,
                                         UTL_PROPERTY_FLOAT_PM1D *vcomP,
                                         UTL_PROPERTY_FLOAT_PM1D *emphasisP,
                                         UTL_PROPERTY_FLOAT_PM1D *vodP,
                                         UTL_PROPERTY_FLOAT_PM1D *vrefP,
                                         UTL_PROPERTY_FLOAT_PM1D *equalizationP)
{
    vihProp  = vihP;
    vilProp  = vilP;
    vobProp  = vobP;
    vcomProp = vcomP;
    emphasisProp = emphasisP;
    vodProp  = vodP;
    vrefProp = vrefP;
    equalizationProp = equalizationP;
}



