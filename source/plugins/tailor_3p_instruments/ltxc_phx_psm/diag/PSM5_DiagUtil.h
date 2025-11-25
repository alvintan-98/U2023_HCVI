#pragma once

/*************************************************************************\
 * (c) Copyright 2021, Cohu, Inc.                                          *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
 *   writing by Cohu, you have no license to use or exploit this           *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of Cohu, Inc.              *
 *   All Rights Reserved.                                                  *
 \*************************************************************************/

#include "XDB/Phoenix/derived/registers/PHX_GX1.h"
#include "manager/TesterBusIf.h"

namespace {
    const int FIRST_THCTL_SLOT(30);
    const int SECOND_THCTL_SLOT(62);
    const int MAX_NUM_OF_CAGES(2);

    //Resistors on loadboard
    const double Res1KOhms(1000.0);
    const double Res12Ohms(12.0);
    const double Res3Ohms(3.0);
    const double Res50Ohms(50.0);

    // unused VIS16 pins
    const int unusedVis16SlotCage1(0);
    const std::string unusedVis16PinsCage1("Slot0_VI_9+Slot0_VI_10+Slot0_VI_11+Slot0_VI_12+Slot0_VI_13+Slot0_VI_14+Slot0_VI_15+Slot0_VI_16");
    const int unusedVis16SlotCage2(32);
    const std::string unusedVis16PinsCage2("Slot32_VI_9+Slot32_VI_10+Slot32_VI_11+Slot32_VI_12+Slot32_VI_13+Slot32_VI_14+Slot32_VI_15+Slot32_VI_16");

    // unused VI1x pins
    const int unusedVi1xSlotCage1(0);
    const std::string unusedVi1xPinsCage1("Slot0_VI_9_A+Slot0_VI_9_B+Slot0_VI_9_C+Slot0_VI_9_D+Slot0_VI_9_Alt+Slot0_VI_10_A+Slot0_VI_10_B+Slot0_VI_10_C+Slot0_VI_10_D+Slot0_VI_10_Alt+Slot0_VI_11_A+Slot0_VI_11_B+Slot0_VI_11_C+Slot0_VI_11_D+Slot0_VI_11_Alt+Slot0_VI_12_A+Slot0_VI_12_B+Slot0_VI_12_C+Slot0_VI_12_D+Slot0_VI_12_Alt+Slot0_VI_13_A+Slot0_VI_13_B+Slot0_VI_13_C+Slot0_VI_13_D+Slot0_VI_13_Alt+Slot0_VI_14_A+Slot0_VI_14_B+Slot0_VI_14_C+Slot0_VI_14_D+Slot0_VI_14_Alt+Slot0_VI_15_A+Slot0_VI_15_B+Slot0_VI_15_C+Slot0_VI_15_D+Slot0_VI_15_Alt+Slot0_VI_16_A+Slot0_VI_16_B+Slot0_VI_16_C+Slot0_VI_16_D+Slot0_VI_16_Alt");
    const int unusedVi1xSlotCage2(32);
    const std::string unusedVi1xPinsCage2("Slot32_VI_9_A+Slot32_VI_9_B+Slot32_VI_9_C+Slot32_VI_9_D+Slot32_VI_9_Alt+Slot32_VI_10_A+Slot32_VI_10_B+Slot32_VI_10_C+Slot32_VI_10_D+Slot32_VI_10_Alt+Slot32_VI_11_A+Slot32_VI_11_B+Slot32_VI_11_C+Slot32_VI_11_D+Slot32_VI_11_Alt+Slot32_VI_12_A+Slot32_VI_12_B+Slot32_VI_12_C+Slot32_VI_12_D+Slot32_VI_12_Alt+Slot32_VI_13_A+Slot32_VI_13_B+Slot32_VI_13_C+Slot32_VI_13_D+Slot32_VI_13_Alt+Slot32_VI_14_A+Slot32_VI_14_B+Slot32_VI_14_C+Slot32_VI_14_D+Slot32_VI_14_Alt+Slot32_VI_15_A+Slot32_VI_15_B+Slot32_VI_15_C+Slot32_VI_15_D+Slot32_VI_15_Alt+Slot32_VI_16_A+Slot32_VI_16_B+Slot32_VI_16_C+Slot32_VI_16_D+Slot32_VI_16_Alt");

    // unused HDVI pins
    const int unusedHdviSlotCage1(2);
    const std::string unusedHdviPinsCage1("Slot2_VI_47+Slot2_VI_48+Slot2_VI_57+Slot2_VI_58+Slot2_VI_59+Slot2_VI_60+Slot2_VI_61+Slot2_VI_62+Slot2_VI_63+Slot2_VI_64+Slot2_VI_65+Slot2_VI_66+Slot2_VI_67+Slot2_VI_68+Slot2_VI_69+Slot2_VI_70+Slot2_VI_71+Slot2_VI_72");
    const int unusedHdviSlotCage2(34);
    const std::string unusedHdviPinsCage2("Slot34_VI_57+Slot34_VI_58+Slot34_VI_59+Slot34_VI_60+Slot34_VI_61+Slot34_VI_62+Slot34_VI_63+Slot34_VI_64+Slot34_VI_65+Slot34_VI_66+Slot34_VI_67+Slot34_VI_68+Slot34_VI_69+Slot34_VI_70+Slot34_VI_71+Slot34_VI_72");

    // unused PMVIx pins
    const int unusedPmvixSlotCage1(2);
    const std::string unusedPmvixPinsCage1("Slot2_VI_47+Slot2_VI_48+Slot2_VI_57+Slot2_VI_58+Slot2_VI_59+Slot2_VI_60+Slot2_VI_61+Slot2_VI_62+Slot2_VI_63+Slot2_VI_64+Slot2_VI_65+Slot2_VI_66+Slot2_VI_67+Slot2_VI_68+Slot2_VI_69+Slot2_VI_70+Slot2_VI_71+Slot2_VI_72");
    const int unusedPmvixSlotCage2(34);
    const std::string unusedPmvixPinsCage2("Slot34_VI_57+Slot34_VI_58+Slot34_VI_59+Slot34_VI_60+Slot34_VI_61+Slot34_VI_62+Slot34_VI_63+Slot34_VI_64+Slot34_VI_65+Slot34_VI_66+Slot34_VI_67+Slot34_VI_68+Slot34_VI_69+Slot34_VI_70+Slot34_VI_71+Slot34_VI_72");

    // unused HSI2x pins
    const std::string unusedHsi2xPins("ALL_HSI2x_RX");

    // HSI2x channel pairs: TX_1_P/TX_6_P, TX_1_N/TX_6_N, ... TX_16_N/TX_32_N
    const int numHsi2xChans(32);
    const std::string hsi2xPinListA[numHsi2xChans] =
        // are connected for HSI2x
        {"TX_1_P","TX_1_N","TX_2_P","TX_2_N","TX_3_P","TX_3_N","TX_4_P","TX_4_N","TX_5_P","TX_5_N","TX_11_P","TX_11_N","TX_12_P","TX_12_N","TX_13_P","TX_13_N","TX_14_P","TX_14_N","TX_15_P","TX_15_N","TX_22_P","TX_22_N","TX_23_P","TX_23_N","TX_24_P","TX_24_N","TX_25_P","TX_25_N","TX_26_P","TX_26_N","TX_16_P","TX_16_N"};
    const std::string hsi2xPinListB[numHsi2xChans] =
        // are connected for HSI2x
        {"TX_6_P","TX_6_N","TX_7_P","TX_7_N","TX_8_P","TX_8_N","TX_9_P","TX_9_N","TX_10_P","TX_10_N","TX_17_P","TX_17_N","TX_18_P","TX_18_N","TX_19_P","TX_19_N","TX_20_P","TX_20_N","TX_21_P","TX_21_N","TX_27_P","TX_27_N","TX_28_P","TX_28_N","TX_29_P","TX_29_N","TX_30_P","TX_30_N","TX_31_P","TX_31_N","TX_32_P","TX_32_N"};

    // unused MP1 pins
    const int unusedMp1SlotCage1(4);
    const std::string unusedMp1PinsCage1("Slot4_DP_0_D8+Slot4_DP_0_D9+Slot4_DP_1_D8+Slot4_DP_1_D9+Slot4_DP_2_D8+Slot4_DP_2_D9+Slot4_DP_3_D8+Slot4_DP_3_D9+Slot4_DP_4_D8+Slot4_DP_4_D9+Slot4_DP_5_D8+Slot4_DP_5_D8+Slot4_DP_6_D2+Slot4_DP_6_D3+Slot4_DP_6_D4+Slot4_DP_6_D5+Slot4_DP_6_D6+Slot4_DP_6_D7+Slot4_DP_6_D8+Slot4_DP_6_D9");
    const int unusedMp1SlotCage2(36);
    const std::string unusedMp1PinsCage2("Slot36_DP_0_D8+Slot36_DP_0_D9+Slot36_DP_1_D8+Slot36_DP_1_D9+Slot36_DP_2_D8+Slot36_DP_2_D9+Slot36_DP_3_D8+Slot36_DP_3_D9+Slot36_DP_4_D8+Slot36_DP_4_D9+Slot36_DP_5_D8+Slot36_DP_5_D8+Slot36_DP_6_D2+Slot36_DP_6_D3+Slot36_DP_6_D4+Slot36_DP_6_D5+Slot36_DP_6_D6+Slot36_DP_6_D7+Slot36_DP_6_D8+Slot36_DP_6_D9");

    // MP1 channel pairs: DP_0_D0/DP_1_D0, DP_0_D1/DP_1_D1, ... DP_4_CP/DP_5_CP, DP_6_D0/DP_6_CN, DP_6_D1/CP_6_CP
    const int numMp1Chans(32);
    const std::string mp1PinListA[numMp1Chans] =
        {"DP_0_D0","DP_0_D1","DP_0_D2","DP_0_D3","DP_0_D4","DP_0_D5","DP_0_D6","DP_0_D7","DP_0_CN","DP_0_CP","DP_2_D0","DP_2_D1","DP_2_D2","DP_2_D3","DP_2_D4","DP_2_D5","DP_2_D6","DP_2_D7","DP_2_CN","DP_2_CP","DP_4_D0","DP_4_D1","DP_4_D2","DP_4_D3","DP_4_D4","DP_4_D5","DP_4_D6","DP_4_D7","DP_4_CN","DP_4_CP","DP_6_D0","DP_6_D1"};
    const std::string mp1PinListB[numMp1Chans] =
        {"DP_1_D0","DP_1_D1","DP_1_D2","DP_1_D3","DP_1_D4","DP_1_D5","DP_1_D6","DP_1_D7","DP_1_CN","DP_1_CP","DP_3_D0","DP_3_D1","DP_3_D2","DP_3_D3","DP_3_D4","DP_3_D5","DP_3_D6","DP_3_D7","DP_3_CN","DP_3_CP","DP_5_D0","DP_5_D1","DP_5_D2","DP_5_D3","DP_5_D4","DP_5_D5","DP_5_D6","DP_5_D7","DP_5_CN","DP_5_CP","DP_6_CN","DP_6_CP"};

    // unused GX1 pins
    const int unusedGx1SlotCage1(8);
    const std::string unusedGx1PinsCage1("Slot8_DP_64+Slot8_DP_65+Slot8_DP_66+Slot8_DP_67+Slot8_DP_68+Slot8_DP_69+Slot8_DP_70+Slot8_DP_71+Slot8_DP_72+Slot8_DP_73+Slot8_DP_74+Slot8_DP_75+Slot8_DP_76+Slot8_DP_77+Slot8_DP_78+Slot8_DP_79+Slot8_DP_80+Slot8_DP_81+Slot8_DP_82+Slot8_DP_83+Slot8_DP_84+Slot8_DP_85+Slot8_DP_86+Slot8_DP_87+Slot8_DP_88+Slot8_DP_89+Slot8_DP_90+Slot8_DP_91+Slot8_DP_92+Slot8_DP_93+Slot8_DP_94+Slot8_DP_95+Slot8_DP_96+Slot8_DP_97+Slot8_DP_98+Slot8_DP_99+Slot8_DP_100+Slot8_DP_101+Slot8_DP_102+Slot8_DP_103+Slot8_DP_104+Slot8_DP_105+Slot8_DP_106+Slot8_DP_107+Slot8_DP_108+Slot8_DP_109+Slot8_DP_110+Slot8_DP_111+Slot8_DP_112+Slot8_DP_113+Slot8_DP_114+Slot8_DP_115+Slot8_DP_116+Slot8_DP_117+Slot8_DP_118+Slot8_DP_119+Slot8_DP_120+Slot8_DP_121+Slot8_DP_122+Slot8_DP_123+Slot8_DP_124+Slot8_DP_125+Slot8_DP_126+Slot8_DP_127");
    const int unusedGx1SlotCage2(40);
    const std::string unusedGx1PinsCage2("Slot40_DP_64+Slot40_DP_65+Slot40_DP_66+Slot40_DP_67+Slot40_DP_68+Slot40_DP_69+Slot40_DP_70+Slot40_DP_71+Slot40_DP_72+Slot40_DP_73+Slot40_DP_74+Slot40_DP_75+Slot40_DP_76+Slot40_DP_77+Slot40_DP_78+Slot40_DP_79+Slot40_DP_80+Slot40_DP_81+Slot40_DP_82+Slot40_DP_83+Slot40_DP_84+Slot40_DP_85+Slot40_DP_86+Slot40_DP_87+Slot40_DP_88+Slot40_DP_89+Slot40_DP_90+Slot40_DP_91+Slot40_DP_92+Slot40_DP_93+Slot40_DP_94+Slot40_DP_95+Slot40_DP_96+Slot40_DP_97+Slot40_DP_98+Slot40_DP_99+Slot40_DP_100+Slot40_DP_101+Slot40_DP_102+Slot40_DP_103+Slot40_DP_104+Slot40_DP_105+Slot40_DP_106+Slot40_DP_107+Slot40_DP_108+Slot40_DP_109+Slot40_DP_110+Slot40_DP_111+Slot40_DP_112+Slot40_DP_113+Slot40_DP_114+Slot40_DP_115+Slot40_DP_116+Slot40_DP_117+Slot40_DP_118+Slot40_DP_119+Slot40_DP_120+Slot40_DP_121+Slot40_DP_122+Slot40_DP_123+Slot40_DP_124+Slot40_DP_125+Slot40_DP_126+Slot40_DP_127");
}

enum {
    SUPPORT_INFO          = 0x1,
    AVG_DATA_SAMPLES      = 0x2,
    HW_STATE_INFO         = 0x4,
    SIM_TRACE             = 0x8,
};

enum CmdConfig{
    SEL_ALL_CH            = 0x1,
};

class Psm5DiagUtil
{
public:
    Psm5DiagUtil();
    ~Psm5DiagUtil() {};

    // Find the PSM5 for each crate.  The key of the map is crate number (e.g. 0
    // or 1), and the second is the testerBus slot number where the PSM5 is
    // located in that crate.
    static std::map<int, int> & psm5CageMap();

//    // Look up the testerbus Instrument object for the requested slot.
//    static LTXC::Core::Instrument *getInstrumentForSlot(int slot);
//    // return the PSM5 slot number associated to a given slot (GX1, HDVI, or DPIN96)
//    static int GetPsm5Slot(int slot);

    static void GetPinMLFromIPinMLForPsm5Pin(
        const utl_IPinML & ipins,
        const LTXC::Core::Resource & psm5SelectedRsrc,
        PinML & pins);

//    static bool CheckFingerBoard(
//        const utl_IPinML& iPins,
//        std::string const & fbName,
//        std::string const & altFbName,
//        std::string const & partNum);

    //Get the Slot and pins valid for PSM5 PD2x diags.
    static void GetValidPD2xPinML(const utl_IPinML & psm5iPins, const PinML & allPD2xPins, const std::set<int> & validSlots, PinML & validPD2xPins, bool skipPsm5Check, int cmdConfig = 0);

    typedef enum { Vis16=0, Vi1x, Hdvi, Pmvix, Hsi2x, Mp1, Gx1, All } UnusedViInstType;
    // Get valid VIS16, VI1x, HDVI, PMVIx, HSI2x, MP1, GX1 slots and pins for PSM5
    // psm5IPins: PSM5 pin group passed into the Execute function and used to validate if VI slots are in the correct PSM5.
    // allViPins: All VI pin group passed in from the PinList task parameter. Some pins are not used.
    // unusedViInstType: Unused VI instrument type (Vis16, Vi1x, Hdvi, Pmvix, Hsi2x, Mp1, Gx1)
    // validSlots: a set of valid slots obtained from the SlotList parameter. Skip validation if it is empty
    // validViPins: Valid VI pins after filtered out the invalid pins.
    // skipPsm5Check: flag used to skip PSM5 checking, default to false on the SkipPsm5Check parameter
    static void GetValidViPinML(
        const utl_IPinML & psm5IPins,
        const PinML & allViPins,
        UnusedViInstType unusedViInstType,
        const std::set<int> & validSlots,
        PinML & validViPins,
        bool skipPsm5Check);

    // Get all valid VI pins, valid VI group A pins, and valid VI group B pins for PSM5. The order of 
    // channel pairs will be returned.
    // psm5IPins: PSM5 pin group passed into the Execute function and used to validate if VI slots are in the correct PSM5.
    // allViPins: All VI pin group passed in from the PinList task parameter. Some pins are not used.
    // unusedViInstType: Unused VI instrument type (Vis16, Vi1x, Hdvi, Pmvix, Hsi2x, Mp1, Gx1)
    // validSlots: a set of valid slots obtained from the SlotList parameter. Skip validation if it is empty
    // validViPins: Valid VI (eg. HSI2x) pins after filtered out the invalid pins.
    // The order of A/B channel pairs are returned as the following:
    //   TX_1_P/TX_6_P,   TX_1_N/TX_6_N,   ... TX_5_P/TX_10_P,  TX_5_N/TX_10_N
    //   TX_11_P/TX_17_P, TX_11_N/TX_17_N, ... TX_15_P/TX_21_P, TX_15_N/TX_21_N
    //   TX_22_P/TX_27_P, TX_22_N/TX_27_N, ... TX_26_P/TX_31_P, TX_26_N/TX_31_N
    //   TX_16_P/TX_32_P, TX_16_N/TX_32_N
    // validViPinsA: Valid VI (eg. HSI2x) group A pins. The order of group A pins is the following:
    //   TX_1_P,  TX_1_N,  ... TX_5_P,  TX_5_N
    //   TX_11_P, TX_11_N, ... TX_15_P, TX_15_N
    //   TX_22_P, TX_22_N, ... TX_26_P, TX_26_N
    //   TX_16_P, TX_16_N
    // validViPinsB: Valid VI (eg. HSI2x) group B pins. The order of group B pins is the following:
    //   TX_6_P,  TX_6_N,  ... TX_10_P, TX_10_N
    //   TX_17_P, TX_17_N, ... TX_21_P, TX_21_N
    //   TX_27_P, TX_27_N, ... TX_31_P, TX_31_N
    //   TX_32_P, TX_32_N
    // skipPsm5Check: flag used to skip PSM5 checking, default to false on the SkipPsm5Check parameter
    static void GetValidOrderViPinML(
        const utl_IPinML & psm5IPins,
        const PinML & allViPins,
        UnusedViInstType unusedViInstType,
        const std::set<int> & validSlots,
        PinML & validViPins,
        PinML & validViPinsA,
        PinML & validViPinsB,
        bool skipPsm5Check);

    //Get the Slot and pins valid for PSM5 SDU diags.
    static void GetValidSDUPinML(const utl_IPinML & psm5iPins, const PinML & allSDUPins, const std::set<int> & validSlots, PinML & validSDUPins, bool skipPsm5Check);

    // Parse the comma-saparated slotList string (ex. "2,12") to optain the set of slots.
    static void getSlotSet(std::string slotList, std::set<int> & slotSet);

    // Parse the comma-saparated slotList string (ex. "2,12") to optain the set of slots.
    // Used when the order of the slotList is important. 
    static void getSlotVector(std::string slotList, std::vector<int> & slotVector);

    // Get SDU CBit pin from a given channel number
    static bool getSduCbitPin(const utl_IPinML& iPinsSduCbit, int chan, PinML &pinUsableCbit);
    // Get force & meas pins from the given slot and force/meas channel numbers
    static bool getForceMeasPins(
        const utl_IPinML& iPins,
        int slot,
        int forceChan,
        int measChan,
        PinML &forcePin,
        PinML &measPin,
        PinML &bothPins);
    // Get the set of slots from a given cage and the set of all slots
    static bool getSlotSetByCage(
        const utl_IPinML& psm5IPins,
        const std::set<int> & slotSet,
        int cage,
        std::set<int> & slotSetByCage);
    // Get the set of slots from a given cage and all pins
    static bool getSlotSetByCage(
        const utl_IPinML& iPins,
        int cage,
        std::set<int> & slotSetByCage);
    // Get the set of slots from a given cage and the set of all slots
    static bool getSlotSetByCage(
        const std::set<int> & slotSet,
        int cage,
        std::set<int> & slotSetByCage);

    static bool getGx1FixtureCalVal(const utl_IPinML& iPins, StringS filename, std::map <std::string,double> &diLengths);

private:
    // Find A/B channel pair for each slot and the group A and B channel names.
    // It returns true if both groups A and B channels are found; otherwise, false.
    // slotRsrc: all resources for this slot
    // pinNameA: the group A channel name
    // pinNameB: the group B channel name
    // pinRecA:  PinSRec of the group A channel
    // pinRecB:  PinSRec of the group B channel
    static bool findPinPair(
        LTXC::Core::Resource const &slotRsrc,
        std::string const &pinNameA,
        std::string const &pinNameB,
        utl_PinSRec &pinRecA,
        utl_PinSRec &pinRecB);

    // Find a slot from the given resource
    // Return true if the slot is found; otherwise, false
    static bool findSlot(LTXC::Core::Resource const & rsrc, int slot);
};
