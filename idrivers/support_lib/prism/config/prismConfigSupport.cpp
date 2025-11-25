/*************************************************************************\
* (c) Copyright 2018-2019, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/
// common helpers for config idrivers for PHX_PRISM

#include "prismConfigSupport.h"
#include "instrument_generic/generic/Instrument.h"

using namespace LTXC;
using namespace PHX_PRISM;

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// class PrismConfigSupport
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Support function to return the 1st channel resource item for the given rsrcItem
// e.g., Input                                      Output
//       -----------------------------------        --------
//       AWG_1_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        AWG_1_AP
//       AWG_2_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        AWG_2_AP
//       ...                                        ...
//       AWG_8_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        AWG_8_AP
//       DIG_1_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        DIG_1_AP
//       DIG_2_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        DIG_2_AP
//       ...                                        ...
//       DIG_8_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        DIG_8_AP
// ---------------------------------------------------------------------------
const Core::ResourceItem& PrismConfigSupport::getChannelFirstRsrcItem(const Core::ResourceItem& rsrcItem)
{
    int rsrcNum = rsrcItem.getRsrcNum();
    if (rsrcNum != -1) {
        int resRelId   = rsrcItem.getInstrRelativeId();
        int resRelChId = resRelId >> 2;    // = resRelId / 4 (AP, AN, BP, BN)
        int segIdx     = resRelChId >> 2;  // = resRelChId / 4
        int segChIdx   = resRelChId & 0x3; // = 0, 1 (for AWG) and 2, 3 (for DIG)
        // resItmIdx in Insturment is compressed index, hence *36 per segment
        int resItmIdx  = ((segIdx << 5) + (segChIdx << 2)) + (segIdx << 2); // = (segIdx * 36) + (segChIdx * 4);

        const Core::ResourceItemList &instRsrcItmList = rsrcItem.getInstrument().getResourceItemList();
        return (*(instRsrcItmList[resItmIdx]));
    }
    return rsrcItem;
}

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Support function to return the 1st segment channel resource item for the given rsrcItem
// e.g., Input                                      Output
//       -----------------------------------        --------
//       AWG_1_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        AWG_1_AP (Seg1)
//       AWG_2_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        AWG_1_AP (Seg1)
//       AWG_3_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        AWG_3_AP (Seg2)
//       ...                                        ...
//       AWG_8_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        AWG_7_AP (Seg4)
//       DIG_1_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        AWG_1_AP (Seg1)
//       DIG_2_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        AWG_1_AP (Seg1)
//       DIG_3_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        AWG_3_AP (Seg2)
//       ...                                        ...
//       DIG_8_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        AWG_7_AP (Seg4)
// ---------------------------------------------------------------------------
const Core::ResourceItem& PrismConfigSupport::getSegmentFirstRsrcItem(const Core::ResourceItem& rsrcItem)
{
    int rsrcNum = rsrcItem.getRsrcNum();
    if (rsrcNum != -1) {
        int resRelId   = rsrcItem.getInstrRelativeId();
        int segIdx     = resRelId >> 4;                   // = resRelId / 16
        // resItmIdx in Insturment is compressed index, hence *36 per segment
        int resItmIdx  = (segIdx << 5) + (segIdx << 2);   // = (segIdx * 36)

        const Core::ResourceItemList &instRsrcItmList = rsrcItem.getInstrument().getResourceItemList();
        return (*(instRsrcItmList[resItmIdx]));
    }
    return rsrcItem;
}

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Support function to return the 1st slot resource item for the given rsrcItem
// e.g., Input                                      Output
//       -----------------------------------        --------
//       AWG_1_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        AWG_1_AP (Seg1)
//       AWG_2_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        AWG_1_AP (Seg1)
//       AWG_3_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        AWG_1_AP (Seg1)
//       ...                                        ...
//       AWG_8_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        AWG_1_AP (Seg1)
//       DIG_1_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        AWG_1_AP (Seg1)
//       DIG_2_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        AWG_1_AP (Seg1)
//       DIG_3_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        AWG_1_AP (Seg1)
//       ...                                        ...
//       DIG_8_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        AWG_1_AP (Seg1)
// ---------------------------------------------------------------------------
const Core::ResourceItem& PrismConfigSupport::getSlotFirstRsrcItem(const Core::ResourceItem& rsrcItem)
{
    int rsrcNum = rsrcItem.getRsrcNum();
    if (rsrcNum != -1) {
        int resRelId   = rsrcItem.getInstrRelativeId();
        int slotIdx    = resRelId >> 6;                   // = resRelId / 64
        // resItmIdx in Instrument is compressed index, hence *36 per segment, *4 segs per slot
        int resItmIdx  = (slotIdx << 7) + (slotIdx << 4);   // = (slotIdx * 144)

        const Core::ResourceItemList &instRsrcItmList = rsrcItem.getInstrument().getResourceItemList();
        return (*(instRsrcItmList[resItmIdx]));
    }
    return rsrcItem;
}

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Support function to return the corresponding resource item from the other channel of the segment for the given rsrcItem
// e.g., Input                                      Output
//       -----------------------------------        -----------------------------------
//       AWG_1_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        AWG_2_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT (Seg1)
//       AWG_2_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        AWG_1_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT (Seg1)
//       AWG_3_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        AWG_4_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT (Seg2)
//       ...                                        ...
//       AWG_8_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        AWG_7_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT (Seg4)
//       DIG_1_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        DIG_2_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT (Seg1)
//       DIG_2_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        DIG_1_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT (Seg1)
//       DIG_3_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        DIG_4_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT (Seg2)
//       ...                                        ...
//       DIG_8_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        DIG_7_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT (Seg4)
// ---------------------------------------------------------------------------
const Core::ResourceItem& PrismConfigSupport::getPairChannelRsrcItem(const Core::ResourceItem& rsrcItem)
{
    int rsrcNum = rsrcItem.getRsrcNum();
    if (rsrcNum != -1) {
        int baseRsrcNum = rsrcItem.getInstrInfo().getBaseRsrc();
        int relRsrcNum = rsrcNum - baseRsrcNum;
        int relRsrcSegIdx = relRsrcNum >> 6;              // = relRsrcNum / 64
        int relSegRsrcNum = relRsrcNum & 0x3F;            // = relRsrcNum % 64
        int relSegRsrcChNum = (relSegRsrcNum & 0xF) >> 2; // = (relSegRsrcNum % 16) / 4
        int relSegRsrcChPairNum = relSegRsrcChNum ^ 0x1;  // Switch the LSB
        int relSegRsrcMod4  = relSegRsrcNum & 0x3;        // Mod 4 resource number (AP, AN, BP, BN)
        int relRxrcPairItemIdx = 0; // Note: relRxrcPairItemIdx in the Insturment is compressed index, hence *36 per segment
        if (relSegRsrcNum < 16) { // [AWG,DIG]_#_[AP,BP,AN,BN]
            relRxrcPairItemIdx = (relRsrcSegIdx * 36) + (relSegRsrcChPairNum * 4) + relSegRsrcMod4 + 0;
        }
        else if (relSegRsrcNum < 32) { // [AWG,DIG]_#_[ALTP,ALTN]
            relRxrcPairItemIdx = (relRsrcSegIdx * 36) + (relSegRsrcChPairNum * 2) + relSegRsrcMod4 + 16;
        }
        else if (relSegRsrcNum < 48) { // [AWG,DIG]_#_[VCM1,VCM2]
            relRxrcPairItemIdx = (relRsrcSegIdx * 36) + (relSegRsrcChPairNum * 2) + relSegRsrcMod4 + 24;
        }
        else { // [AWG,DIG]_#_VCM_ALT
            relRxrcPairItemIdx = (relRsrcSegIdx * 36) + (relSegRsrcChPairNum * 1) + relSegRsrcMod4 + 32;
        }
        // std::cout << ">>relRsrcNum: " << relRsrcNum << ", relRsrcSegIdx: " << relRsrcSegIdx << ", relSegRsrcNum: " << relSegRsrcNum << ", relSegRsrcChNum: " << relSegRsrcChNum << ", relSegRsrcChPairNum: " << relSegRsrcChPairNum << ", relRxrcPairItemIdx: " << relRxrcPairItemIdx << "<<<" << std::endl;
        const Core::ResourceItemList &instRsrcItmList = rsrcItem.getInstrument().getResourceItemList();
        return (*(instRsrcItmList[relRxrcPairItemIdx]));
    }
    return rsrcItem;
}

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Support function to return the relative DSP channel id (AWG and DIG together)
// e.g., Input                                      Output
//       -----------------------------------        --------
//       AWG_1_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        0
//       AWG_2_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        1
//       AWG_3_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        2
//       ...                                        ...
//       AWG_8_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        7
//       DIG_1_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        0
//       DIG_2_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        1
//       DIG_3_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        2
//       ...                                        ...
//       DIG_8_AP/AN/BP/BN/VCM1/VCM2/VCM_ALT        7
// ---------------------------------------------------------------------------
int PrismConfigSupport::getDspRelChannelId(const Core::ResourceItem& rsrcItem)
{
    int rsrcNum = rsrcItem.getRsrcNum();
    if (rsrcNum != -1) {
        int resRelId   = rsrcItem.getInstrRelativeId();
        return PrismConfigSupport::getDspRelChannelId(resRelId);
    }
    return -1;
}

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Support function to return the relative DSP channel id from instrRelativeId (AWG and DIG together)
// e.g., Input                                      Output
//       -----------------------------------        --------
//       0/1/2/3/8/9/10/11                          0
//       4/5/6/7/12/13/14/15                        1
//       16/17/18/19/24/25/26/27                    2
//       20/21/22/23/28/29/30/31                    3
//       32/33/34/35/40/41/42/43                    4
//       36/37/38/39/44/45/46/47                    5
//       48/49/50/51/56/57/58/59                    6
//       52/53/54/55/60/61/62/63                    7
// ---------------------------------------------------------------------------
int PrismConfigSupport::getDspRelChannelId(const int instrRelId)
{
    if (instrRelId >= 0 && instrRelId <= 63)
    {
        int resRelChId = instrRelId >> 2;                 // = resRelId / 4 (AP, AN, BP, BN)
        int segIdx     = resRelChId >> 2;                 // = resRelChId / 4
        int dspChIdx   = resRelChId & 0x1;                // = 0, 1 (for AWG, DIG)
        int dspRelIdx  = (segIdx << 1) + dspChIdx;        // = (segIdx * 2) + dspChIdx;

        return (dspRelIdx);
    }
    return -1;
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
