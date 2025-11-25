/*************************************************************************\
* (c) Copyright 2018-2018, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/
// This unit test tests all the functionality of the PRISM config support functions.
// Each TEST() should leave the instrument in its default state to avoid interaction between tests.

#include <iomanip> // std::setw
#include <vector>
#include "cosmos/cap/area/CapArea.h" // to debug with cap area access
#include "support_lib/prism/prismUnitTestDebug.h"
#include "support_lib/prism/config/prismChannelIter.h"
#include "support_lib/prism/config/prismConfigSupport.h"
#include "support_lib/prism/config/prismBoardCalData.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "XDB/Phoenix/derived/registers/PHX_PRISM.h"
#include "UnisonDriver.h"
#include "unit_test/LtxUtso.h"

#define PRISM_RESOURCE_MANAGER_TEST                 1
#define PRISM_AWG_CHANNEL_GROUP_ITERATOR_TEST       1
#define PRISM_DIG_CHANNEL_GROUP_ITERATOR_TEST       1
#define PRISM_AWG_ALT_CHANNEL_GROUP_ITERATOR_TEST   1
#define PRISM_DIG_ALT_CHANNEL_GROUP_ITERATOR_TEST   1
#define PRISM_CONFIG_SUPPORT_TEST                   1
#define PRISM_DSP_CHANNEL_GROUP_ITERATOR_TEST       1
#define PRISM_CAL_DATA_INITIALIZATION_TEST          1
#define PRISM_CAL_DATA_NEGATIVE_TEST                1
#define PRISM_CAL_DATA_LOAD_DEFAULT_CAL_TEST        1
#define PRISM_CAL_DATA_WRITE_TO_HW_TEST             1
#define PRISM_CAL_DATA_DUMP_CAL_TEST                1

// ---------------------------------------------------------------------------

namespace {

    int isDebug() {
        static int debug(0);
        static bool first(true);
        if (first) {
            first = false;
            char *tmp(getenv("PRISM_DEBUG"));
            if (tmp)
                debug = ('\0' == *tmp) ? 1 : strtol(tmp, 0, 10);
        }
        return debug;
    }

    struct ChIterTestStruct {
        const char *slot;
        const char *chRes;
        const char *chGrpRes;
        const char *chGrp1Res;
        const char *chGrp2Res;
    };

    // Pins used by various tests
    PinM awg1ap("awg1ap"), awg1an("awg1an"), awg1bp("awg1bp"), awg1bn("awg1bn"), awg1altp("awg1altp"), awg1altn("awg1altn"), awg1vcm1("awg1vcm1"), awg1vcm2("awg1vcm2"), awg1vcm_alt("awg1vcm_alt");
    PinM awg2ap("awg2ap"), awg2an("awg2an"), awg2bp("awg2bp"), awg2bn("awg2bn"), awg2altp("awg2altp"), awg2altn("awg2altn"), awg2vcm1("awg2vcm1"), awg2vcm2("awg2vcm2"), awg2vcm_alt("awg2vcm_alt");
    PinM awg3ap("awg3ap"), awg3an("awg3an"), awg3bp("awg3bp"), awg3bn("awg3bn"), awg3altp("awg3altp"), awg3altn("awg3altn"), awg3vcm1("awg3vcm1"), awg3vcm2("awg3vcm2"), awg3vcm_alt("awg3vcm_alt");
    PinM awg4ap("awg4ap"), awg4an("awg4an"), awg4bp("awg4bp"), awg4bn("awg4bn"), awg4altp("awg4altp"), awg4altn("awg4altn"), awg4vcm1("awg4vcm1"), awg4vcm2("awg4vcm2"), awg4vcm_alt("awg4vcm_alt");
    PinM awg5ap("awg5ap"), awg5an("awg5an"), awg5bp("awg5bp"), awg5bn("awg5bn"), awg5altp("awg5altp"), awg5altn("awg5altn"), awg5vcm1("awg5vcm1"), awg5vcm2("awg5vcm2"), awg5vcm_alt("awg5vcm_alt");
    PinM awg6ap("awg6ap"), awg6an("awg6an"), awg6bp("awg6bp"), awg6bn("awg6bn"), awg6altp("awg6altp"), awg6altn("awg6altn"), awg6vcm1("awg6vcm1"), awg6vcm2("awg6vcm2"), awg6vcm_alt("awg6vcm_alt");
    PinM awg7ap("awg7ap"), awg7an("awg7an"), awg7bp("awg7bp"), awg7bn("awg7bn"), awg7altp("awg7altp"), awg7altn("awg7altn"), awg7vcm1("awg7vcm1"), awg7vcm2("awg7vcm2"), awg7vcm_alt("awg7vcm_alt");
    PinM awg8ap("awg8ap"), awg8an("awg8an"), awg8bp("awg8bp"), awg8bn("awg8bn"), awg8altp("awg8altp"), awg8altn("awg8altn"), awg8vcm1("awg8vcm1"), awg8vcm2("awg8vcm2"), awg8vcm_alt("awg8vcm_alt");

    PinM dig1ap("dig1ap"), dig1an("dig1an"), dig1bp("dig1bp"), dig1bn("dig1bn"), dig1altp("dig1altp"), dig1altn("dig1altn"), dig1vcm1("dig1vcm1"), dig1vcm2("dig1vcm2"), dig1vcm_alt("dig1vcm_alt");
    PinM dig2ap("dig2ap"), dig2an("dig2an"), dig2bp("dig2bp"), dig2bn("dig2bn"), dig2altp("dig2altp"), dig2altn("dig2altn"), dig2vcm1("dig2vcm1"), dig2vcm2("dig2vcm2"), dig2vcm_alt("dig2vcm_alt");
    PinM dig3ap("dig3ap"), dig3an("dig3an"), dig3bp("dig3bp"), dig3bn("dig3bn"), dig3altp("dig3altp"), dig3altn("dig3altn"), dig3vcm1("dig3vcm1"), dig3vcm2("dig3vcm2"), dig3vcm_alt("dig3vcm_alt");
    PinM dig4ap("dig4ap"), dig4an("dig4an"), dig4bp("dig4bp"), dig4bn("dig4bn"), dig4altp("dig4altp"), dig4altn("dig4altn"), dig4vcm1("dig4vcm1"), dig4vcm2("dig4vcm2"), dig4vcm_alt("dig4vcm_alt");
    PinM dig5ap("dig5ap"), dig5an("dig5an"), dig5bp("dig5bp"), dig5bn("dig5bn"), dig5altp("dig5altp"), dig5altn("dig5altn"), dig5vcm1("dig5vcm1"), dig5vcm2("dig5vcm2"), dig5vcm_alt("dig5vcm_alt");
    PinM dig6ap("dig6ap"), dig6an("dig6an"), dig6bp("dig6bp"), dig6bn("dig6bn"), dig6altp("dig6altp"), dig6altn("dig6altn"), dig6vcm1("dig6vcm1"), dig6vcm2("dig6vcm2"), dig6vcm_alt("dig6vcm_alt");
    PinM dig7ap("dig7ap"), dig7an("dig7an"), dig7bp("dig7bp"), dig7bn("dig7bn"), dig7altp("dig7altp"), dig7altn("dig7altn"), dig7vcm1("dig7vcm1"), dig7vcm2("dig7vcm2"), dig7vcm_alt("dig7vcm_alt");
    PinM dig8ap("dig8ap"), dig8an("dig8an"), dig8bp("dig8bp"), dig8bn("dig8bn"), dig8altp("dig8altp"), dig8altn("dig8altn"), dig8vcm1("dig8vcm1"), dig8vcm2("dig8vcm2"), dig8vcm_alt("dig8vcm_alt");

    double computePerChanPerRangeValue(int chan, int range, double chanWeight, double rangeWeight)
    {
        double value = (chan * chanWeight) + (range * rangeWeight);
        return value;

    }

    const int gainLsb = 0;
    const int offsetLsb = 1;

} // namespace

using namespace LTXC;
using namespace LTXC::PHX_PRISM;

// ---------------------------------------------------------------------------

#ifdef PRISM_RESOURCE_MANAGER_TEST
TEST(PrismResourceGroupManager_Test)
{
    PrintTestName();

    PrismResourceGroupManager *prismResMgr = PrismResourceGroupManager::instance();
    CHECK(prismResMgr != NULL);
    // Dump the content of PrismResourceGroupManager singleton object
    prismResMgr->DebugDump();
} // TEST(PrismResourceGroupManager)
#endif // PRISM_RESOURCE_MANAGER_TEST

// ---------------------------------------------------------------------------

#ifdef PRISM_AWG_CHANNEL_GROUP_ITERATOR_TEST
TEST(PRISM_AwgChannelGroupIter_Test)
{
    PrintTestName();

    // Case #1: Awg pins only
    std::cout << "    Case #1: Awg pins only" << std::endl;
    {
        PinML TestPins(awg1ap+awg1an+awg1bp+awg1bn+awg2ap+awg2an+awg4ap+awg5an+awg5bp+awg5bn+awg6bp+awg6bn+awg8ap+awg8an+awg8bp+awg8bn);
        utl_IPinML iTestPins = UTL_GetInternalPinML(TestPins);
        if (isDebug()) std::cout << "        TestPins: " << TestPins << std::endl;

        ChIterTestStruct expectArray[] = {
            // Slot#        AP   AN   BP   BN     GrpRsrc  AGrpRsrc   BGrpRsrc       Idx
            { "Slot6",  "    0,   1,   2,   3",     "0-3",     "0,1",     "2,3" },  //  0, s1 - awg1ap+awg1an+awg1bp+awg1bn
            { "Slot6",  "    4,   5          ",     "4-7",     "4,5",     "6-7" },  //  1, s1 - awg2ap+awg2an
            { "Slot6",  "   68               ",   "68-71",   "68,69",   "70-71" },  //  2, s1 - awg4ap
            { "Slot6",  "       129, 130, 131", "128-131", "128,129", "130,131" },  //  3, s1 -        awg5an+awg5bp+awg5bn
            { "Slot6",  "            134, 135", "132-135", "132,133", "134,135" },  //  4, s1 -               awg6bp+awg6bn
            { "Slot6",  "  196, 197, 198, 199", "196-199", "196,197", "198,199" },  //  5, s1 - awg8ap+awg8an+awg8bp+awg8bn
            { "Slot34", "    0,   1,   2,   3",     "0-3",     "0,1",     "2,3" },  //  6, s2 - awg1ap+awg1an+awg1bp+awg1bn
            { "Slot34", "    4,   5          ",     "4-7",     "4,5",     "6,7" },  //  7, s2 - awg2ap+awg2an
            { "Slot34", "   68               ",   "68-71",   "68,69",   "70-71" },  //  8, s2 - awg4ap
            { "Slot34", "       129, 130, 131", "128-131", "128,129", "130,131" },  //  9, s2 -        awg5an+awg5bp+awg5bn
            { "Slot34", "            134, 135", "132-135", "132,133", "134,135" },  // 10, s2 -               awg6bp+awg6bn
            { "Slot34", "  196, 197, 198, 199", "196-199", "196,197", "198,199" },  // 11, s2 - awg8ap+awg8an+awg8bp+awg8bn
            {       "",                     "",        "",        "",        "" }   // 12, NullResourceItem (at the end of the loop)
        };

        int idx(0);
        for (AwgChannelGroupIter chItr(iTestPins.GetFilteredTesterBusResource()); idx < (sizeof(expectArray) / sizeof(ChIterTestStruct)); ++chItr, ++idx) {
            Core::Resource slotRsrc(expectArray[idx].slot);
            int slotRsrcOffset = slotRsrc.getFirstResourceItem().getRsrcNum();

            Core::Resource chRsrcs(*chItr);
            Cosmos::BitMask chRsrcsBitMask(chRsrcs.constructMask()); chRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "        idx: " << idx << ", Channel resources: " << chRsrcs << ", Slot relative chRsrcsBitMask: " << chRsrcsBitMask << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chRes), chRsrcsBitMask);

            Core::Resource chGrpRsrcs;
            chItr.getGroupRsrc(chGrpRsrcs);
            Cosmos::BitMask chGrpRsrcsBitMask(chGrpRsrcs.constructMask()); chGrpRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "            Channel group resources: " << chGrpRsrcs << ", Slot relative chGrpRsrcsBitMask: " << chGrpRsrcsBitMask  << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chGrpRes), chGrpRsrcsBitMask);

            Core::Resource chGrpARsrcs;
            chItr.getGroupARsrc(chGrpARsrcs);
            Cosmos::BitMask chGrpARsrcsBitMask(chGrpARsrcs.constructMask()); chGrpARsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "            Channel group A resources: " << chGrpARsrcs << ", Slot relative chGrpARsrcsBitMask: " << chGrpARsrcsBitMask  << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chGrp1Res), chGrpARsrcsBitMask);

            Core::Resource chGrpBRsrcs;
            chItr.getGroupBRsrc(chGrpBRsrcs);
            Cosmos::BitMask chGrpBRsrcsBitMask(chGrpBRsrcs.constructMask()); chGrpBRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "            Channel group B resources: " << chGrpBRsrcs << ", Slot relative chGrpBRsrcsBitMask: " << chGrpBRsrcsBitMask  << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chGrp2Res), chGrpBRsrcsBitMask);
        }
        CHECK_EQUAL((sizeof(expectArray) / sizeof(ChIterTestStruct)), idx);
    }

    // Case #2: Awg+AwgAlt pins
    std::cout << "    Case #2: Awg+AwgAlt pins" << std::endl;
    {
        PinML TestPins(awg1ap+awg2altp+awg3an+awg4altn+awg5bp+awg5altp+awg7bn+awg8altp);
        utl_IPinML iTestPins = UTL_GetInternalPinML(TestPins);
        if (isDebug()) std::cout << "        TestPins: " << TestPins << std::endl;

        ChIterTestStruct expectArray[] = {
            // Slot#        AP   AN   BP   BN     GrpRsrc  AGrpRsrc   BGrpRsrc       Idx
            { "Slot6",  "    0               ",     "0-3",     "0,1",     "2,3" },  //  0, s1 - awg1ap
            { "Slot6",  "       65           ",   "64-67",   "64,65",   "66,67" },  //  1, s1 -        awg3an
            { "Slot6",  "            130     ", "128-131", "128,129", "130,131" },  //  2, s1 -               awg5bp
            { "Slot6",  "                 195", "192-195", "192,193", "194,195" },  //  3, s1 -                      awg7bn
            { "Slot34", "    0               ",     "0-3",     "0,1",     "2,3" },  //  4, s2 - awg1ap
            { "Slot34", "       65           ",   "64-67",   "64,65",   "66,67" },  //  5, s2 -        awg3an
            { "Slot34", "            130     ", "128-131", "128,129", "130,131" },  //  6, s2 -               awg5bp
            { "Slot34", "                 195", "192-195", "192,193", "194,195" },  //  7, s2 -                      awg7bn
            {       "",                     "",        "",        "",        "" }   //  8, NullResourceItem (at the end of the loop)
        };

        int idx(0);
        for (AwgChannelGroupIter chItr(iTestPins.GetFilteredTesterBusResource()); idx < (sizeof(expectArray) / sizeof(ChIterTestStruct)); ++chItr, ++idx) {
            Core::Resource slotRsrc(expectArray[idx].slot);
            int slotRsrcOffset = slotRsrc.getFirstResourceItem().getRsrcNum();

            Core::Resource chRsrcs(*chItr);
            Cosmos::BitMask chRsrcsBitMask(chRsrcs.constructMask()); chRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "        idx: " << idx << ", Channel resources: " << chRsrcs << ", Slot relative chRsrcsBitMask: " << chRsrcsBitMask << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chRes), chRsrcsBitMask);

            Core::Resource chGrpRsrcs;
            chItr.getGroupRsrc(chGrpRsrcs);
            Cosmos::BitMask chGrpRsrcsBitMask(chGrpRsrcs.constructMask()); chGrpRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "            Channel group resources: " << chGrpRsrcs << ", Slot relative chGrpRsrcsBitMask: " << chGrpRsrcsBitMask  << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chGrpRes), chGrpRsrcsBitMask);

            Core::Resource chGrpARsrcs;
            chItr.getGroupARsrc(chGrpARsrcs);
            Cosmos::BitMask chGrpARsrcsBitMask(chGrpARsrcs.constructMask()); chGrpARsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "            Channel group A resources: " << chGrpARsrcs << ", Slot relative chGrpARsrcsBitMask: " << chGrpARsrcsBitMask  << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chGrp1Res), chGrpARsrcsBitMask);

            Core::Resource chGrpBRsrcs;
            chItr.getGroupBRsrc(chGrpBRsrcs);
            Cosmos::BitMask chGrpBRsrcsBitMask(chGrpBRsrcs.constructMask()); chGrpBRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "            Channel group B resources: " << chGrpBRsrcs << ", Slot relative chGrpBRsrcsBitMask: " << chGrpBRsrcsBitMask  << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chGrp2Res), chGrpBRsrcsBitMask);
        }
        CHECK_EQUAL((sizeof(expectArray) / sizeof(ChIterTestStruct)), idx);
    }

    // Case #3: Awg+AwgAlt+AwgVcm+AwgVcmAlt+Dig+DigAlt+DigVcm+DigVcmAlt pins
    std::cout << "    Case #3: Awg+AwgAlt+AwgVcm+AwgVcmAlt+Dig+DigAlt+DigVcm+DigVcmAlt pins" << std::endl;
    {
        PinML TestPins(awg1ap+awg2altp+awg3vcm1+awg4vcm_alt+dig5ap+dig6altp+dig7vcm1+dig8vcm_alt+
                       dig1ap+dig2altp+dig3vcm1+dig4vcm_alt+awg5ap+awg6altp+awg7vcm1+awg8vcm_alt);
        utl_IPinML iTestPins = UTL_GetInternalPinML(TestPins);
        if (isDebug()) std::cout << "        TestPins: " << TestPins << std::endl;

        ChIterTestStruct expectArray[] = {
            // Slot#        AP   AN   BP   BN     GrpRsrc  AGrpRsrc   BGrpRsrc       Idx
            { "Slot6",  "    0               ",     "0-3",     "0,1",     "2,3" },  //  0, s1 - awg1ap
            { "Slot6",  "  128               ", "128-131", "128,129", "130,131" },  //  1, s1 - awg5ap
            { "Slot34", "    0               ",     "0-3",     "0,1",     "2,3" },  //  2, s2 - awg1ap
            { "Slot34", "  128               ", "128-131", "128,129", "130,131" },  //  3, s2 - awg5ap
            {       "",                     "",        "",        "",        "" }   //  4, NullResourceItem (at the end of the loop)
        };

        int idx(0);
        for (AwgChannelGroupIter chItr(iTestPins.GetFilteredTesterBusResource()); idx < (sizeof(expectArray) / sizeof(ChIterTestStruct)); ++chItr, ++idx) {
            Core::Resource slotRsrc(expectArray[idx].slot);
            int slotRsrcOffset = slotRsrc.getFirstResourceItem().getRsrcNum();

            Core::Resource chRsrcs(*chItr);
            Cosmos::BitMask chRsrcsBitMask(chRsrcs.constructMask()); chRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "        idx: " << idx << ", Channel resources: " << chRsrcs << ", Slot relative chRsrcsBitMask: " << chRsrcsBitMask << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chRes), chRsrcsBitMask);

            Core::Resource chGrpRsrcs;
            chItr.getGroupRsrc(chGrpRsrcs);
            Cosmos::BitMask chGrpRsrcsBitMask(chGrpRsrcs.constructMask()); chGrpRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "            Channel group resources: " << chGrpRsrcs << ", Slot relative chGrpRsrcsBitMask: " << chGrpRsrcsBitMask  << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chGrpRes), chGrpRsrcsBitMask);

            Core::Resource chGrpARsrcs;
            chItr.getGroupARsrc(chGrpARsrcs);
            Cosmos::BitMask chGrpARsrcsBitMask(chGrpARsrcs.constructMask()); chGrpARsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "            Channel group A resources: " << chGrpARsrcs << ", Slot relative chGrpARsrcsBitMask: " << chGrpARsrcsBitMask  << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chGrp1Res), chGrpARsrcsBitMask);

            Core::Resource chGrpBRsrcs;
            chItr.getGroupBRsrc(chGrpBRsrcs);
            Cosmos::BitMask chGrpBRsrcsBitMask(chGrpBRsrcs.constructMask()); chGrpBRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "            Channel group B resources: " << chGrpBRsrcs << ", Slot relative chGrpBRsrcsBitMask: " << chGrpBRsrcsBitMask  << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chGrp2Res), chGrpBRsrcsBitMask);
        }
        CHECK_EQUAL((sizeof(expectArray) / sizeof(ChIterTestStruct)), idx);
    }

    // Case #4: AwgAlt+AwgVcm+AwgVcmAlt+Dig+DigAlt+DigVcm+DigVcmAlt pins (no valid pins)
    std::cout << "    Case #4: AwgAlt+AwgVcm+AwgVcmAlt+Dig+DigAlt+DigVcm+DigVcmAlt pins (no valid pins)" << std::endl;
    {
        PinML TestPins(       awg2altp+awg3vcm1+awg4vcm_alt+dig5ap+dig6altp+dig7vcm1+dig8vcm_alt+
                       dig1ap+dig2altp+dig3vcm1+dig4vcm_alt       +awg6altp+awg7vcm1+awg8vcm_alt);
        utl_IPinML iTestPins = UTL_GetInternalPinML(TestPins);
        if (isDebug()) std::cout << "        TestPins: " << TestPins << std::endl;

        ChIterTestStruct expectArray[] = {
            // Slot#        AP   AN   BP   BN     GrpRsrc  AGrpRsrc   BGrpRsrc       Idx
            // Intentionally left blank
            {       "",                     "",        "",        "",        "" }   // 0, NullResourceItem (at the end of the loop)
        };

        int idx(0);
        for (AwgChannelGroupIter chItr(iTestPins.GetFilteredTesterBusResource()); idx < (sizeof(expectArray) / sizeof(ChIterTestStruct)); ++chItr, ++idx) {
            Core::Resource slotRsrc(expectArray[idx].slot);
            int slotRsrcOffset = slotRsrc.getFirstResourceItem().getRsrcNum();

            Core::Resource chRsrcs(*chItr);
            Cosmos::BitMask chRsrcsBitMask(chRsrcs.constructMask()); chRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "        idx: " << idx << ", Channel resources: " << chRsrcs << ", Slot relative chRsrcsBitMask: " << chRsrcsBitMask << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chRes), chRsrcsBitMask);

            Core::Resource chGrpRsrcs;
            chItr.getGroupRsrc(chGrpRsrcs);
            Cosmos::BitMask chGrpRsrcsBitMask(chGrpRsrcs.constructMask()); chGrpRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "            Channel group resources: " << chGrpRsrcs << ", Slot relative chGrpRsrcsBitMask: " << chGrpRsrcsBitMask  << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chGrpRes), chGrpRsrcsBitMask);

            Core::Resource chGrpARsrcs;
            chItr.getGroupARsrc(chGrpARsrcs);
            Cosmos::BitMask chGrpARsrcsBitMask(chGrpARsrcs.constructMask()); chGrpARsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "            Channel group A resources: " << chGrpARsrcs << ", Slot relative chGrpARsrcsBitMask: " << chGrpARsrcsBitMask  << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chGrp1Res), chGrpARsrcsBitMask);

            Core::Resource chGrpBRsrcs;
            chItr.getGroupBRsrc(chGrpBRsrcs);
            Cosmos::BitMask chGrpBRsrcsBitMask(chGrpBRsrcs.constructMask()); chGrpBRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "            Channel group B resources: " << chGrpBRsrcs << ", Slot relative chGrpBRsrcsBitMask: " << chGrpBRsrcsBitMask  << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chGrp2Res), chGrpBRsrcsBitMask);
        }
        CHECK_EQUAL((sizeof(expectArray) / sizeof(ChIterTestStruct)), idx);
    }
} // TEST(PRISM_AwgChannelGroupIter_Test)
#endif // PRISM_AWG_CHANNEL_GROUP_ITERATOR_TEST

// ---------------------------------------------------------------------------

#ifdef PRISM_DIG_CHANNEL_GROUP_ITERATOR_TEST
TEST(PRISM_DigChannelGroupIter_Test)
{
    PrintTestName();

    // Case #1: Dig pins only
    std::cout << "    Case #1: Dig pins only" << std::endl;
    {
        PinML TestPins(dig1ap+dig1an+dig1bp+dig1bn+dig2ap+dig2an+dig4ap+dig5an+dig5bp+dig5bn+dig6bp+dig6bn+dig8ap+dig8an+dig8bp+dig8bn);
        utl_IPinML iTestPins = UTL_GetInternalPinML(TestPins);
        if (isDebug()) std::cout << "        TestPins: " << TestPins << std::endl;

        ChIterTestStruct expectArray[] = {
            // Slot#        AP   AN   BP   BN     GrpRsrc  AGrpRsrc   BGrpRsrc       Idx
            { "Slot6",  "   8,   9,  10,  11",    "8-11",     "8,9",   "10,11" },  //  0, s1 - dig1ap+dig1an+dig1bp+dig1bn
            { "Slot6",  "  12,  13          ",   "12-15",   "12,13",   "14,15" },  //  1, s1 - dig2ap+dig2an
            { "Slot6",  "  76               ",   "76-79",   "76,77",   "78,79" },  //  2, s1 - dig4ap
            { "Slot6",  "      137, 138, 139", "136-139", "136,137", "138,139" },  //  3, s1 -        dig5an+dig5bp+dig5bn
            { "Slot6",  "           142, 143", "140-143", "140,141", "142,143" },  //  4, s1 -               dig6bp+dig6bn
            { "Slot6",  " 204, 205, 206, 207", "204-207", "204,205", "206,207" },  //  5, s1 - dig8ap+dig8an+dig8bp+dig8bn
            { "Slot34", "   8,   9,  10,  11",    "8-11",     "8,9",   "10,11" },  //  6, s2 - dig1ap+dig1an+dig1bp+dig1bn
            { "Slot34", "  12,  13          ",   "12-15",   "12,13",   "14,15" },  //  7, s2 - dig2ap+dig2an
            { "Slot34", "  76               ",   "76-79",   "76,77",   "78,79" },  //  8, s2 - dig4ap
            { "Slot34", "      137, 138, 139", "136-139", "136,137", "138,139" },  //  9, s2 -        dig5an+dig5bp+dig5bn
            { "Slot34", "           142, 143", "140-143", "140,141", "142,143" },  // 10, s2 -               dig6bp+dig6bn
            { "Slot34", " 204, 205, 206, 207", "204-207", "204,205", "206,207" },  // 11, s2 - dig8ap+dig8an+dig8bp+dig8bn
            {       "",                    "",        "",        "",        "" }   // 12, NullResourceItem (at the end of the loop)
        };

        int idx(0);
        for (DigChannelGroupIter chItr(iTestPins.GetFilteredTesterBusResource()); idx < (sizeof(expectArray) / sizeof(ChIterTestStruct)); ++chItr, ++idx) {
            Core::Resource slotRsrc(expectArray[idx].slot);
            int slotRsrcOffset = slotRsrc.getFirstResourceItem().getRsrcNum();

            Core::Resource chRsrcs(*chItr);
            Cosmos::BitMask chRsrcsBitMask(chRsrcs.constructMask()); chRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "        idx: " << idx << ", Channel resources: " << chRsrcs << ", Slot relative chRsrcsBitMask: " << chRsrcsBitMask << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chRes), chRsrcsBitMask);

            Core::Resource chGrpRsrcs;
            chItr.getGroupRsrc(chGrpRsrcs);
            Cosmos::BitMask chGrpRsrcsBitMask(chGrpRsrcs.constructMask()); chGrpRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "            Channel group resources: " << chGrpRsrcs << ", Slot relative chGrpRsrcsBitMask: " << chGrpRsrcsBitMask  << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chGrpRes), chGrpRsrcsBitMask);

            Core::Resource chGrpARsrcs;
            chItr.getGroupARsrc(chGrpARsrcs);
            Cosmos::BitMask chGrpARsrcsBitMask(chGrpARsrcs.constructMask()); chGrpARsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "            Channel group A resources: " << chGrpARsrcs << ", Slot relative chGrpARsrcsBitMask: " << chGrpARsrcsBitMask  << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chGrp1Res), chGrpARsrcsBitMask);

            Core::Resource chGrpBRsrcs;
            chItr.getGroupBRsrc(chGrpBRsrcs);
            Cosmos::BitMask chGrpBRsrcsBitMask(chGrpBRsrcs.constructMask()); chGrpBRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "            Channel group B resources: " << chGrpBRsrcs << ", Slot relative chGrpBRsrcsBitMask: " << chGrpBRsrcsBitMask  << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chGrp2Res), chGrpBRsrcsBitMask);
        }
        CHECK_EQUAL((sizeof(expectArray) / sizeof(ChIterTestStruct)), idx);
    }

    // Case #2: Dig+DigAlt pins
    std::cout << "    Case #2: Dig+DigAlt pins" << std::endl;
    {
        PinML TestPins(dig1ap+dig2altp+dig3an+dig4altn+dig5bp+dig5altp+dig7bn+dig8altp);
        utl_IPinML iTestPins = UTL_GetInternalPinML(TestPins);
        if (isDebug()) std::cout << "        TestPins: " << TestPins << std::endl;

        ChIterTestStruct expectArray[] = {
            // Slot#        AP   AN   BP   BN     GrpRsrc  AGrpRsrc   BGrpRsrc       Idx
            { "Slot6",  "    8               ",    "8-11",     "8,9",   "10,11" },  //  0, s1 - dig1ap
            { "Slot6",  "        73          ",   "72-75",   "72,73",   "74,75" },  //  1, s1 -        dig3an
            { "Slot6",  "            138     ", "136-139", "136,137", "138,139" },  //  2, s1 -               dig5bp
            { "Slot6",  "                 203", "200-203", "200,201", "202,203" },  //  3, s1 -                      dig7bn
            { "Slot34", "    8               ",    "8-11",     "8,9",   "10,11" },  //  4, s2 - dig1ap
            { "Slot34", "       73           ",   "72-75",   "72,73",   "74,75" },  //  5, s2 -        dig3an
            { "Slot34", "            138     ", "136-139", "136,137", "138,139" },  //  6, s2 -               dig5bp
            { "Slot34", "                 203", "200-203", "200,201", "202,203" },  //  7, s2 -                      dig7bn
            {       "",                     "",        "",        "",        "" }   //  8, NullResourceItem (at the end of the loop)
        };

        int idx(0);
        for (DigChannelGroupIter chItr(iTestPins.GetFilteredTesterBusResource()); idx < (sizeof(expectArray) / sizeof(ChIterTestStruct)); ++chItr, ++idx) {
            Core::Resource slotRsrc(expectArray[idx].slot);
            int slotRsrcOffset = slotRsrc.getFirstResourceItem().getRsrcNum();

            Core::Resource chRsrcs(*chItr);
            Cosmos::BitMask chRsrcsBitMask(chRsrcs.constructMask()); chRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "        idx: " << idx << ", Channel resources: " << chRsrcs << ", Slot relative chRsrcsBitMask: " << chRsrcsBitMask << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chRes), chRsrcsBitMask);

            Core::Resource chGrpRsrcs;
            chItr.getGroupRsrc(chGrpRsrcs);
            Cosmos::BitMask chGrpRsrcsBitMask(chGrpRsrcs.constructMask()); chGrpRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "            Channel group resources: " << chGrpRsrcs << ", Slot relative chGrpRsrcsBitMask: " << chGrpRsrcsBitMask  << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chGrpRes), chGrpRsrcsBitMask);

            Core::Resource chGrpARsrcs;
            chItr.getGroupARsrc(chGrpARsrcs);
            Cosmos::BitMask chGrpARsrcsBitMask(chGrpARsrcs.constructMask()); chGrpARsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "            Channel group A resources: " << chGrpARsrcs << ", Slot relative chGrpARsrcsBitMask: " << chGrpARsrcsBitMask  << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chGrp1Res), chGrpARsrcsBitMask);

            Core::Resource chGrpBRsrcs;
            chItr.getGroupBRsrc(chGrpBRsrcs);
            Cosmos::BitMask chGrpBRsrcsBitMask(chGrpBRsrcs.constructMask()); chGrpBRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "            Channel group B resources: " << chGrpBRsrcs << ", Slot relative chGrpBRsrcsBitMask: " << chGrpBRsrcsBitMask  << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chGrp2Res), chGrpBRsrcsBitMask);
        }
        CHECK_EQUAL((sizeof(expectArray) / sizeof(ChIterTestStruct)), idx);
    }

    // Case #3: Dig+DigAlt+DigVcm+DigVcmAlt+Awg+AwgAlt+AwgVcm+AwgVcmAlt pins
    std::cout << "    Case #3: Dig+DigAlt+DigVcm+DigVcmAlt+Awg+AwgAlt+AwgVcm+AwgVcmAlt pins" << std::endl;
    {
        PinML TestPins(dig1ap+dig2altp+dig3vcm1+dig4vcm_alt+awg5ap+awg6altp+awg7vcm1+awg8vcm_alt+
                       awg1ap+awg2altp+awg3vcm1+awg4vcm_alt+dig5ap+dig6altp+dig7vcm1+dig8vcm_alt);
        utl_IPinML iTestPins = UTL_GetInternalPinML(TestPins);
        if (isDebug()) std::cout << "        TestPins: " << TestPins << std::endl;

        ChIterTestStruct expectArray[] = {
            // Slot#        AP   AN   BP   BN     GrpRsrc  AGrpRsrc   BGrpRsrc       Idx
            { "Slot6",  "    8               ",    "8-11",     "8,9",   "10,11" },  //  0, s1 - dig1ap
            { "Slot6",  "  136               ", "136-139", "136,137", "138,139" },  //  1, s1 - dig5ap
            { "Slot34", "    8               ",    "8-11",     "8,9",   "10,11" },  //  2, s2 - dig1ap
            { "Slot34", "  136               ", "136-139", "136,137", "138,139" },  //  3, s2 - dig5ap
            {       "",                     "",        "",        "",        "" }   //  4, NullResourceItem (at the end of the loop)
        };

        int idx(0);
        for (DigChannelGroupIter chItr(iTestPins.GetFilteredTesterBusResource()); idx < (sizeof(expectArray) / sizeof(ChIterTestStruct)); ++chItr, ++idx) {
            Core::Resource slotRsrc(expectArray[idx].slot);
            int slotRsrcOffset = slotRsrc.getFirstResourceItem().getRsrcNum();

            Core::Resource chRsrcs(*chItr);
            Cosmos::BitMask chRsrcsBitMask(chRsrcs.constructMask()); chRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "        idx: " << idx << ", Channel resources: " << chRsrcs << ", Slot relative chRsrcsBitMask: " << chRsrcsBitMask << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chRes), chRsrcsBitMask);

            Core::Resource chGrpRsrcs;
            chItr.getGroupRsrc(chGrpRsrcs);
            Cosmos::BitMask chGrpRsrcsBitMask(chGrpRsrcs.constructMask()); chGrpRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "            Channel group resources: " << chGrpRsrcs << ", Slot relative chGrpRsrcsBitMask: " << chGrpRsrcsBitMask  << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chGrpRes), chGrpRsrcsBitMask);

            Core::Resource chGrpARsrcs;
            chItr.getGroupARsrc(chGrpARsrcs);
            Cosmos::BitMask chGrpARsrcsBitMask(chGrpARsrcs.constructMask()); chGrpARsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "            Channel group A resources: " << chGrpARsrcs << ", Slot relative chGrpARsrcsBitMask: " << chGrpARsrcsBitMask  << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chGrp1Res), chGrpARsrcsBitMask);

            Core::Resource chGrpBRsrcs;
            chItr.getGroupBRsrc(chGrpBRsrcs);
            Cosmos::BitMask chGrpBRsrcsBitMask(chGrpBRsrcs.constructMask()); chGrpBRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "            Channel group B resources: " << chGrpBRsrcs << ", Slot relative chGrpBRsrcsBitMask: " << chGrpBRsrcsBitMask  << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chGrp2Res), chGrpBRsrcsBitMask);
        }
        CHECK_EQUAL((sizeof(expectArray) / sizeof(ChIterTestStruct)), idx);
    }

    // Case #4: DigAlt+DigVcm+DigVcmAlt+Awg+AwgAlt+AwgVcm+AwgVcmAlt pins (no valid pins)
    std::cout << "    Case #4: DigAlt+DigVcm+DigVcmAlt+Awg+AwgAlt+AwgVcm+AwgVcmAlt pins (no valid pins)" << std::endl;
    {
        PinML TestPins(       dig2altp+dig3vcm1+dig4vcm_alt+awg5ap+awg6altp+awg7vcm1+awg8vcm_alt+
                       awg1ap+awg2altp+awg3vcm1+awg4vcm_alt       +dig6altp+dig7vcm1+dig8vcm_alt);
        utl_IPinML iTestPins = UTL_GetInternalPinML(TestPins);
        if (isDebug()) std::cout << "        TestPins: " << TestPins << std::endl;

        ChIterTestStruct expectArray[] = {
            // Slot#        AP   AN   BP   BN     GrpRsrc  AGrpRsrc   BGrpRsrc       Idx
            // Intentionally left blank
            {       "",                     "",        "",        "",        "" }   //  0, NullResourceItem (at the end of the loop)
        };

        int idx(0);
        for (DigChannelGroupIter chItr(iTestPins.GetFilteredTesterBusResource()); idx < (sizeof(expectArray) / sizeof(ChIterTestStruct)); ++chItr, ++idx) {
            Core::Resource slotRsrc(expectArray[idx].slot);
            int slotRsrcOffset = slotRsrc.getFirstResourceItem().getRsrcNum();

            Core::Resource chRsrcs(*chItr);
            Cosmos::BitMask chRsrcsBitMask(chRsrcs.constructMask()); chRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "        idx: " << idx << ", Channel resources: " << chRsrcs << ", Slot relative chRsrcsBitMask: " << chRsrcsBitMask << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chRes), chRsrcsBitMask);

            Core::Resource chGrpRsrcs;
            chItr.getGroupRsrc(chGrpRsrcs);
            Cosmos::BitMask chGrpRsrcsBitMask(chGrpRsrcs.constructMask()); chGrpRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "            Channel group resources: " << chGrpRsrcs << ", Slot relative chGrpRsrcsBitMask: " << chGrpRsrcsBitMask  << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chGrpRes), chGrpRsrcsBitMask);

            Core::Resource chGrpARsrcs;
            chItr.getGroupARsrc(chGrpARsrcs);
            Cosmos::BitMask chGrpARsrcsBitMask(chGrpARsrcs.constructMask()); chGrpARsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "            Channel group A resources: " << chGrpARsrcs << ", Slot relative chGrpARsrcsBitMask: " << chGrpARsrcsBitMask  << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chGrp1Res), chGrpARsrcsBitMask);

            Core::Resource chGrpBRsrcs;
            chItr.getGroupBRsrc(chGrpBRsrcs);
            Cosmos::BitMask chGrpBRsrcsBitMask(chGrpBRsrcs.constructMask()); chGrpBRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "            Channel group B resources: " << chGrpBRsrcs << ", Slot relative chGrpBRsrcsBitMask: " << chGrpBRsrcsBitMask  << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chGrp2Res), chGrpBRsrcsBitMask);
        }
        CHECK_EQUAL((sizeof(expectArray) / sizeof(ChIterTestStruct)), idx);
    }
} // TEST(PRISM_DigChannelGroupIter_Test)
#endif // PRISM_DIG_CHANNEL_GROUP_ITERATOR_TEST

// ---------------------------------------------------------------------------

#ifdef PRISM_AWG_ALT_CHANNEL_GROUP_ITERATOR_TEST
// The PRISM_SetActiveSites_Test MUST go before any tests that call AwgAltChannelGroupIter.
// It tests for the issue reported in SPR177602, first run after load with some sites disabled 
// causes issues when re-enabling those sites later on.
TEST(PRISM_SetActiveSites_Test)
{
    PrintTestName();

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    PinML TestPins(awg1ap+awg1an+awg1bp+awg1bn+awg2ap+awg2an+awg4ap+awg5an+awg5bp+awg5bn+awg6bp+awg6bn+awg8ap+awg8an+awg8bp+awg8bn);

    Sites savedSites = ActiveSites;
    RunTime.SetActiveSites(ActiveSites.Begin().GetValue());
    utl_IPinML iTestPins = UTL_GetInternalPinML(TestPins);
    AwgAltChannelGroupIter chItr(iTestPins.GetFilteredTesterBusResource());
    Core::SitelessHwResource channelRsrcs;
    chItr.getGroupPRsrc(channelRsrcs);
    reg.setResource(channelRsrcs);
    reg.getStatusItem("CONNECT_BUSY");

    RunTime.SetActiveSites(savedSites);
}

TEST(PRISM_AwgAltChannelGroupIter_Test)
{
    PrintTestName();

    // Case #1: Awg pins only
    std::cout << "    Case #1: Awg pins only" << std::endl;
    {
        PinML TestPins(awg1ap+awg1an+awg1bp+awg1bn+awg2ap+awg2an+awg4ap+awg5an+awg5bp+awg5bn+awg6bp+awg6bn+awg8ap+awg8an+awg8bp+awg8bn);
        utl_IPinML iTestPins = UTL_GetInternalPinML(TestPins);
        if (isDebug()) std::cout << "        TestPins: " << TestPins << std::endl;

        ChIterTestStruct expectArray[] = {
            // Slot#        AP   AN   BP   BN     GrpRsrc  PGrpRsrc   NGrpRsrc       Idx
            { "Slot6",  "    0,   1,   2,   3",     "0-3",     "0,2",     "1,3" },  //  0, s1 - awg1ap+awg1an+awg1bp+awg1bn
            { "Slot6",  "    4,   5          ",     "4-7",     "4,6",     "5,7" },  //  1, s1 - awg2ap+awg2an
            { "Slot6",  "   68               ",   "68-71",   "68,70",   "69,71" },  //  2, s1 - awg4ap
            { "Slot6",  "       129, 130, 131", "128-131", "128,130", "129,131" },  //  3, s1 -        awg5an+awg5bp+awg5bn
            { "Slot6",  "            134, 135", "132-135", "132,134", "133,135" },  //  4, s1 -               awg6bp+awg6bn
            { "Slot6",  "  196, 197, 198, 199", "196-199", "196,198", "197,199" },  //  5, s1 - awg8ap+awg8an+awg8bp+awg8bn
            { "Slot34", "    0,   1,   2,   3",     "0-3",     "0,2",     "1,3" },  //  6, s2 - awg1ap+awg1an+awg1bp+awg1bn
            { "Slot34", "    4,   5          ",     "4-7",     "4,6",     "5,7" },  //  7, s2 - awg2ap+awg2an
            { "Slot34", "   68               ",   "68-71",   "68,70",   "69,71" },  //  8, s2 - awg4ap
            { "Slot34", "       129, 130, 131", "128-131", "128,130", "129,131" },  //  9, s2 -        awg5an+awg5bp+awg5bn
            { "Slot34", "            134, 135", "132-135", "132,134", "133,135" },  // 10, s2 -               awg6bp+awg6bn
            { "Slot34", "  196, 197, 198, 199", "196-199", "196,198", "197,199" },  // 11, s2 - awg8ap+awg8an+awg8bp+awg8bn
            {       "",                     "",        "",        "",        "" }   // 12, NullResourceItem (at the end of the loop)
        };

        int idx(0);
        for (AwgAltChannelGroupIter chItr(iTestPins.GetFilteredTesterBusResource()); idx < (sizeof(expectArray) / sizeof(ChIterTestStruct)); ++chItr, ++idx) {
            Core::Resource slotRsrc(expectArray[idx].slot);
            int slotRsrcOffset = slotRsrc.getFirstResourceItem().getRsrcNum();

            Core::Resource chRsrcs(*chItr);
            Cosmos::BitMask chRsrcsBitMask(chRsrcs.constructMask()); chRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "        idx: " << idx << ", Channel resources: " << chRsrcs << ", Slot relative chRsrcsBitMask: " << chRsrcsBitMask << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chRes), chRsrcsBitMask);

            Core::Resource chGrpRsrcs;
            chItr.getGroupRsrc(chGrpRsrcs);
            Cosmos::BitMask chGrpRsrcsBitMask(chGrpRsrcs.constructMask()); chGrpRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "            Channel group resources: " << chGrpRsrcs << ", Slot relative chGrpRsrcsBitMask: " << chGrpRsrcsBitMask  << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chGrpRes), chGrpRsrcsBitMask);

            Core::Resource chGrpPRsrcs;
            chItr.getGroupPRsrc(chGrpPRsrcs);
            Cosmos::BitMask chGrpPRsrcsBitMask(chGrpPRsrcs.constructMask()); chGrpPRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "            Channel group P resources: " << chGrpPRsrcs << ", Slot relative chGrpPRsrcsBitMask: " << chGrpPRsrcsBitMask  << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chGrp1Res), chGrpPRsrcsBitMask);

            Core::Resource chGrpNRsrcs;
            chItr.getGroupNRsrc(chGrpNRsrcs);
            Cosmos::BitMask chGrpNRsrcsBitMask(chGrpNRsrcs.constructMask()); chGrpNRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "            Channel group N resources: " << chGrpNRsrcs << ", Slot relative chGrpNRsrcsBitMask: " << chGrpNRsrcsBitMask  << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chGrp2Res), chGrpNRsrcsBitMask);
        }
        CHECK_EQUAL((sizeof(expectArray) / sizeof(ChIterTestStruct)), idx);
    }

    // Case #2: Awg+AwgAlt pins
    std::cout << "    Case #2: Awg+AwgAlt pins" << std::endl;
    {
        PinML TestPins(awg1ap+awg2altp+awg3an+awg4altn+awg5bp+awg5altp+awg7bn+awg8altp);
        utl_IPinML iTestPins = UTL_GetInternalPinML(TestPins);
        if (isDebug()) std::cout << "        TestPins: " << TestPins << std::endl;

        ChIterTestStruct expectArray[] = {
            // Slot#        AP   AN   BP   BN ALTP ALTN     GrpRsrc   PGrpRsrc  NGrpRsrc       Idx
            { "Slot6",  "    0                         ",     "0-3",     "0,2",     "1,3" },  //  0, s1 - awg1ap
            { "Slot6",  "                       20     ",     "4-7",     "4,6",     "5,7" },  //  1, s1 -                             awg2altp
            { "Slot6",  "        65                    ",   "64-67",   "64,66",   "65,67" },  //  2, s1 -        awg3an
            { "Slot6",  "                       85     ",   "68-71",   "68,70",   "69,71" },  //  3, s1 -                                      awg4altn
            { "Slot6",  "            130,      144     ", "128-131", "128,130", "129,131" },  //  4, s1 -               awg5bp        awg5altp
            { "Slot6",  "                 195          ", "192-195", "192,194", "193,195" },  //  5, s1 -                      awg7bn
            { "Slot6",  "                      212     ", "196-199", "196,198", "197,199" },  //  6, s1 -                             awg8altp
            { "Slot34", "    0                         ",     "0-3",     "0,2",     "1,3" },  //  7, s2 - awg1ap
            { "Slot34", "                       20     ",     "4-7",     "4,6",     "5,7" },  //  8, s2 -                             awg2altp
            { "Slot34", "        65                    ",   "64-67",   "64,66",   "65,67" },  //  9, s2 -        awg3an
            { "Slot34", "                       85     ",   "68-71",   "68,70",   "69,71" },  // 10, s2 -                                      awg4altn
            { "Slot34", "            130,      144     ", "128-131", "128,130", "129,131" },  // 11, s2 -               awg5bp        awg5altp
            { "Slot34", "                 195          ", "192-195", "192,194", "193,195" },  // 12, s2 -                      awg7bn
            { "Slot34", "                      212     ", "196-199", "196,198", "197,199" },  // 13, s2 -                             awg8altp
            {       "",                               "",        "",        "",        "" }   // 14, NullResourceItem (at the end of the loop)
        };

        int idx(0);
        for (AwgAltChannelGroupIter chItr(iTestPins.GetFilteredTesterBusResource()); idx < (sizeof(expectArray) / sizeof(ChIterTestStruct)); ++chItr, ++idx) {
            Core::Resource slotRsrc(expectArray[idx].slot);
            int slotRsrcOffset = slotRsrc.getFirstResourceItem().getRsrcNum();

            Core::Resource chRsrcs(*chItr);
            Cosmos::BitMask chRsrcsBitMask(chRsrcs.constructMask()); chRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "        idx: " << idx << ", Channel resources: " << chRsrcs << ", Slot relative chRsrcsBitMask: " << chRsrcsBitMask << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chRes), chRsrcsBitMask);

            Core::Resource chGrpRsrcs;
            chItr.getGroupRsrc(chGrpRsrcs);
            Cosmos::BitMask chGrpRsrcsBitMask(chGrpRsrcs.constructMask()); chGrpRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "            Channel group resources: " << chGrpRsrcs << ", Slot relative chGrpRsrcsBitMask: " << chGrpRsrcsBitMask  << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chGrpRes), chGrpRsrcsBitMask);

            Core::Resource chGrpPRsrcs;
            chItr.getGroupPRsrc(chGrpPRsrcs);
            Cosmos::BitMask chGrpPRsrcsBitMask(chGrpPRsrcs.constructMask()); chGrpPRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "            Channel group P resources: " << chGrpPRsrcs << ", Slot relative chGrpPRsrcsBitMask: " << chGrpPRsrcsBitMask  << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chGrp1Res), chGrpPRsrcsBitMask);

            Core::Resource chGrpNRsrcs;
            chItr.getGroupNRsrc(chGrpNRsrcs);
            Cosmos::BitMask chGrpNRsrcsBitMask(chGrpNRsrcs.constructMask()); chGrpNRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "            Channel group N resources: " << chGrpNRsrcs << ", Slot relative chGrpNRsrcsBitMask: " << chGrpNRsrcsBitMask  << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chGrp2Res), chGrpNRsrcsBitMask);
        }
        CHECK_EQUAL((sizeof(expectArray) / sizeof(ChIterTestStruct)), idx);
    }

    // Case #3: Awg+AwgAlt+AwgVcm+AwgVcmAlt+Dig+DigAlt+DigVcm+DigVcmAlt pins
    std::cout << "    Case #3: Awg+AwgAlt+AwgVcm+AwgVcmAlt+Dig+DigAlt+DigVcm+DigVcmAlt pins" << std::endl;
    {
        PinML TestPins(awg1ap+awg2altp+awg3vcm1+awg4vcm_alt+dig5ap+dig6altp+dig7vcm1+dig8vcm_alt+
                       dig1ap+dig2altp+dig3vcm1+dig4vcm_alt+awg5ap+awg6altp+awg7vcm1+awg8vcm_alt);
        utl_IPinML iTestPins = UTL_GetInternalPinML(TestPins);
        if (isDebug()) std::cout << "        TestPins: " << TestPins << std::endl;

        ChIterTestStruct expectArray[] = {
            // Slot#        AP   AN   BP   BN ALTP ALTN     GrpRsrc   PGrpRsrc  NGrpRsrc       Idx
            { "Slot6",  "    0                         ",     "0-3",     "0,2",     "1,3" },  //  0, s1 - awg1ap
            { "Slot6",  "                       20     ",     "4-7",     "4,6",     "5,7" },  //  1, s1 -        awg2altp
            { "Slot6",  "  128                         ", "128-131", "128,130", "129,131" },  //  2, s1 - awg5ap
            { "Slot6",  "                      148     ", "132-135", "132,134", "133,135" },  //  3, s1 -        awg6altp
            { "Slot34", "    0                         ",     "0-3",     "0,2",     "1,3" },  //  4, s1 - awg1ap
            { "Slot34", "                       20     ",     "4-7",     "4,6",     "5,7" },  //  5, s1 -        awg2altp
            { "Slot34", "  128                         ", "128-131", "128,130", "129,131" },  //  6, s1 - awg5ap
            { "Slot34", "                      148     ", "132-135", "132,134", "133,135" },  //  7, s1 -        awg6altp
            {       "",                               "",        "",        "",        "" }   //  8, NullResourceItem (at the end of the loop)
        };

        int idx(0);
        for (AwgAltChannelGroupIter chItr(iTestPins.GetFilteredTesterBusResource()); idx < (sizeof(expectArray) / sizeof(ChIterTestStruct)); ++chItr, ++idx) {
            Core::Resource slotRsrc(expectArray[idx].slot);
            int slotRsrcOffset = slotRsrc.getFirstResourceItem().getRsrcNum();

            Core::Resource chRsrcs(*chItr);
            Cosmos::BitMask chRsrcsBitMask(chRsrcs.constructMask()); chRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "        idx: " << idx << ", Channel resources: " << chRsrcs << ", Slot relative chRsrcsBitMask: " << chRsrcsBitMask << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chRes), chRsrcsBitMask);

            Core::Resource chGrpRsrcs;
            chItr.getGroupRsrc(chGrpRsrcs);
            Cosmos::BitMask chGrpRsrcsBitMask(chGrpRsrcs.constructMask()); chGrpRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "            Channel group resources: " << chGrpRsrcs << ", Slot relative chGrpRsrcsBitMask: " << chGrpRsrcsBitMask  << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chGrpRes), chGrpRsrcsBitMask);

            Core::Resource chGrpPRsrcs;
            chItr.getGroupPRsrc(chGrpPRsrcs);
            Cosmos::BitMask chGrpPRsrcsBitMask(chGrpPRsrcs.constructMask()); chGrpPRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "            Channel group P resources: " << chGrpPRsrcs << ", Slot relative chGrpPRsrcsBitMask: " << chGrpPRsrcsBitMask  << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chGrp1Res), chGrpPRsrcsBitMask);

            Core::Resource chGrpNRsrcs;
            chItr.getGroupNRsrc(chGrpNRsrcs);
            Cosmos::BitMask chGrpNRsrcsBitMask(chGrpNRsrcs.constructMask()); chGrpNRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "            Channel group N resources: " << chGrpNRsrcs << ", Slot relative chGrpNRsrcsBitMask: " << chGrpNRsrcsBitMask  << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chGrp2Res), chGrpNRsrcsBitMask);
        }
        CHECK_EQUAL((sizeof(expectArray) / sizeof(ChIterTestStruct)), idx);
    }

    // Case #4: AwgAlt+AwgVcm+AwgVcmAlt+Dig+DigAlt+DigVcm+DigVcmAlt pins (no valid pins)
    std::cout << "    Case #4: AwgVcm+AwgVcmAlt+Dig+DigAlt+DigVcm+DigVcmAlt pins (no valid pins)" << std::endl;
    {
        PinML TestPins(                awg3vcm1+awg4vcm_alt+dig5ap+dig6altp+dig7vcm1+dig8vcm_alt+
                       dig1ap+dig2altp+dig3vcm1+dig4vcm_alt                +awg7vcm1+awg8vcm_alt);
        utl_IPinML iTestPins = UTL_GetInternalPinML(TestPins);
        if (isDebug()) std::cout << "        TestPins: " << TestPins << std::endl;

        ChIterTestStruct expectArray[] = {
            // Slot#        AP   AN   BP   BN ALTP ALTN     GrpRsrc   PGrpRsrc  NGrpRsrc       Idx
            // Intentionally left blank
            {       "",                               "",        "",        "",        "" }   //  0, NullResourceItem (at the end of the loop)
        };

        int idx(0);
        for (AwgAltChannelGroupIter chItr(iTestPins.GetFilteredTesterBusResource()); idx < (sizeof(expectArray) / sizeof(ChIterTestStruct)); ++chItr, ++idx) {
            Core::Resource slotRsrc(expectArray[idx].slot);
            int slotRsrcOffset = slotRsrc.getFirstResourceItem().getRsrcNum();

            Core::Resource chRsrcs(*chItr);
            Cosmos::BitMask chRsrcsBitMask(chRsrcs.constructMask()); chRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "        idx: " << idx << ", Channel resources: " << chRsrcs << ", Slot relative chRsrcsBitMask: " << chRsrcsBitMask << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chRes), chRsrcsBitMask);

            Core::Resource chGrpRsrcs;
            chItr.getGroupRsrc(chGrpRsrcs);
            Cosmos::BitMask chGrpRsrcsBitMask(chGrpRsrcs.constructMask()); chGrpRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "            Channel group resources: " << chGrpRsrcs << ", Slot relative chGrpRsrcsBitMask: " << chGrpRsrcsBitMask  << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chGrpRes), chGrpRsrcsBitMask);

            Core::Resource chGrpPRsrcs;
            chItr.getGroupPRsrc(chGrpPRsrcs);
            Cosmos::BitMask chGrpPRsrcsBitMask(chGrpPRsrcs.constructMask()); chGrpPRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "            Channel group P resources: " << chGrpPRsrcs << ", Slot relative chGrpPRsrcsBitMask: " << chGrpPRsrcsBitMask  << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chGrp1Res), chGrpPRsrcsBitMask);

            Core::Resource chGrpNRsrcs;
            chItr.getGroupNRsrc(chGrpNRsrcs);
            Cosmos::BitMask chGrpNRsrcsBitMask(chGrpNRsrcs.constructMask()); chGrpNRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "            Channel group N resources: " << chGrpNRsrcs << ", Slot relative chGrpNRsrcsBitMask: " << chGrpNRsrcsBitMask  << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chGrp2Res), chGrpNRsrcsBitMask);
        }
        CHECK_EQUAL((sizeof(expectArray) / sizeof(ChIterTestStruct)), idx);
    }
} // TEST(PRISM_AwgAltChannelGroupIter_Test)
#endif // PRISM_AWG_ALT_CHANNEL_GROUP_ITERATOR_TEST

// ---------------------------------------------------------------------------

#ifdef PRISM_DIG_ALT_CHANNEL_GROUP_ITERATOR_TEST
TEST(PRISM_DigAltChannelGroupIter_Test)
{
    PrintTestName();

    // Case #1: Dig pins only
    std::cout << "    Case #1: Dig pins only" << std::endl;
    {
        PinML TestPins(dig1ap+dig1an+dig1bp+dig1bn+dig2ap+dig2an+dig4ap+dig5an+dig5bp+dig5bn+dig6bp+dig6bn+dig8ap+dig8an+dig8bp+dig8bn);
        utl_IPinML iTestPins = UTL_GetInternalPinML(TestPins);
        if (isDebug()) std::cout << "        TestPins: " << TestPins << std::endl;

        ChIterTestStruct expectArray[] = {
            // Slot#        AP   AN   BP   BN     GrpRsrc  PGrpRsrc   NGrpRsrc       Idx
            { "Slot6",  "    8,   9,  10,  11",    "8-11",    "8,10",    "9,11" },  //  0, s1 - dig1ap+dig1an+dig1bp+dig1bn
            { "Slot6",  "   12,  13          ",   "12-15",   "12,14",   "13,15" },  //  1, s1 - dig2ap+dig2an
            { "Slot6",  "   76               ",   "76-79",   "76,78",   "77,79" },  //  2, s1 - dig4ap
            { "Slot6",  "       137, 138, 139", "136-139", "136,138", "137,139" },  //  3, s1 -        dig5an+dig5bp+dig5bn
            { "Slot6",  "            142, 143", "140-143", "140,142", "141,143" },  //  4, s1 -               dig6bp+dig6bn
            { "Slot6",  "  204, 205, 206, 207", "204-207", "204,206", "205,207" },  //  5, s1 - dig8ap+dig8an+dig8bp+dig8bn
            { "Slot34", "    8,   9,  10,  11",    "8-11",    "8,10",    "9,11" },  //  6, s2 - dig1ap+dig1an+dig1bp+dig1bn
            { "Slot34", "   12,  13          ",   "12-15",   "12,14",   "13,15" },  //  7, s2 - dig2ap+dig2an
            { "Slot34", "   76               ",   "76-79",   "76,78",   "77,79" },  //  8, s2 - dig4ap
            { "Slot34", "       137, 138, 139", "136-139", "136,138", "137,139" },  //  9, s2 -        dig5an+dig5bp+dig5bn
            { "Slot34", "            142, 143", "140-143", "140,142", "141,143" },  // 10, s2 -               dig6bp+dig6bn
            { "Slot34", "  204, 205, 206, 207", "204-207", "204,206", "205,207" },  // 11, s2 - dig8ap+dig8an+dig8bp+dig8bn
            {       "",                     "",        "",        "",        "" }   // 12, NullResourceItem (at the end of the loop)
        };

        int idx(0);
        for (DigAltChannelGroupIter chItr(iTestPins.GetFilteredTesterBusResource()); idx < (sizeof(expectArray) / sizeof(ChIterTestStruct)); ++chItr, ++idx) {
            Core::Resource slotRsrc(expectArray[idx].slot);
            int slotRsrcOffset = slotRsrc.getFirstResourceItem().getRsrcNum();

            Core::Resource chRsrcs(*chItr);
            Cosmos::BitMask chRsrcsBitMask(chRsrcs.constructMask()); chRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "        idx: " << idx << ", Channel resources: " << chRsrcs << ", Slot relative chRsrcsBitMask: " << chRsrcsBitMask << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chRes), chRsrcsBitMask);

            Core::Resource chGrpRsrcs;
            chItr.getGroupRsrc(chGrpRsrcs);
            Cosmos::BitMask chGrpRsrcsBitMask(chGrpRsrcs.constructMask()); chGrpRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "            Channel group resources: " << chGrpRsrcs << ", Slot relative chGrpRsrcsBitMask: " << chGrpRsrcsBitMask  << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chGrpRes), chGrpRsrcsBitMask);

            Core::Resource chGrpPRsrcs;
            chItr.getGroupPRsrc(chGrpPRsrcs);
            Cosmos::BitMask chGrpPRsrcsBitMask(chGrpPRsrcs.constructMask()); chGrpPRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "            Channel group P resources: " << chGrpPRsrcs << ", Slot relative chGrpPRsrcsBitMask: " << chGrpPRsrcsBitMask  << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chGrp1Res), chGrpPRsrcsBitMask);

            Core::Resource chGrpNRsrcs;
            chItr.getGroupNRsrc(chGrpNRsrcs);
            Cosmos::BitMask chGrpNRsrcsBitMask(chGrpNRsrcs.constructMask()); chGrpNRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "            Channel group N resources: " << chGrpNRsrcs << ", Slot relative chGrpNRsrcsBitMask: " << chGrpNRsrcsBitMask  << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chGrp2Res), chGrpNRsrcsBitMask);
        }
        CHECK_EQUAL((sizeof(expectArray) / sizeof(ChIterTestStruct)), idx);
    }

    // Case #2: Dig+DigAlt pins
    std::cout << "    Case #2: Dig+DigAlt pins" << std::endl;
    {
        PinML TestPins(dig1ap+dig2altp+dig3an+dig4altn+dig5bp+dig5altp+dig7bn+dig8altp);
        utl_IPinML iTestPins = UTL_GetInternalPinML(TestPins);
        if (isDebug()) std::cout << "        TestPins: " << TestPins << std::endl;

        ChIterTestStruct expectArray[] = {
            // Slot#        AP   AN   BP   BN ALTP ALTN     GrpRsrc   PGrpRsrc  NGrpRsrc       Idx
            { "Slot6",  "    8                         ",    "8-11",    "8,10",    "9,11" },  //  0, s1 - dig1ap
            { "Slot6",  "                       28     ",   "12-15",   "12,14",   "13,15" },  //  1, s1 -                             dig2altp
            { "Slot6",  "        73                    ",   "72-75",   "72,74",   "73,75" },  //  2, s1 -        dig3an
            { "Slot6",  "                       93     ",   "76-79",   "76,78",   "77,79" },  //  3, s1 -                                      dig4altn
            { "Slot6",  "            138,      152     ", "136-139", "136,138", "137,139" },  //  4, s1 -               dig5bp        dig5altp
            { "Slot6",  "                 203          ", "200-203", "200,202", "201,203" },  //  5, s1 -                      dig7bn
            { "Slot6",  "                      220     ", "204-207", "204,206", "205,207" },  //  6, s1 -                             dig8altp
            { "Slot34", "    8                         ",    "8-11",    "8,10",    "9,11" },  //  7, s2 - dig1ap
            { "Slot34", "                       28     ",   "12-15",   "12,14",   "13,15" },  //  8, s2 -                             dig2altp
            { "Slot34", "        73                    ",   "72-75",   "72,74",   "73,75" },  //  9, s2 -        dig3an
            { "Slot34", "                       93     ",   "76-79",   "76,78",   "77,79" },  // 10, s2 -                                      dig4altn
            { "Slot34", "            138,      152     ", "136-139", "136,138", "137,139" },  // 11, s2 -               dig5bp        dig5altp
            { "Slot34", "                 203          ", "200-203", "200,202", "201,203" },  // 12, s2 -                      dig7bn
            { "Slot34", "                      220     ", "204-207", "204,206", "205,207" },  // 13, s2 -                             dig8altp
            {       "",                               "",        "",        "",        "" }   // 14, NullResourceItem (at the end of the loop)
        };

        int idx(0);
        for (DigAltChannelGroupIter chItr(iTestPins.GetFilteredTesterBusResource()); idx < (sizeof(expectArray) / sizeof(ChIterTestStruct)); ++chItr, ++idx) {
            Core::Resource slotRsrc(expectArray[idx].slot);
            int slotRsrcOffset = slotRsrc.getFirstResourceItem().getRsrcNum();

            Core::Resource chRsrcs(*chItr);
            Cosmos::BitMask chRsrcsBitMask(chRsrcs.constructMask()); chRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "        idx: " << idx << ", Channel resources: " << chRsrcs << ", Slot relative chRsrcsBitMask: " << chRsrcsBitMask << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chRes), chRsrcsBitMask);

            Core::Resource chGrpRsrcs;
            chItr.getGroupRsrc(chGrpRsrcs);
            Cosmos::BitMask chGrpRsrcsBitMask(chGrpRsrcs.constructMask()); chGrpRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "            Channel group resources: " << chGrpRsrcs << ", Slot relative chGrpRsrcsBitMask: " << chGrpRsrcsBitMask  << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chGrpRes), chGrpRsrcsBitMask);

            Core::Resource chGrpPRsrcs;
            chItr.getGroupPRsrc(chGrpPRsrcs);
            Cosmos::BitMask chGrpPRsrcsBitMask(chGrpPRsrcs.constructMask()); chGrpPRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "            Channel group P resources: " << chGrpPRsrcs << ", Slot relative chGrpPRsrcsBitMask: " << chGrpPRsrcsBitMask  << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chGrp1Res), chGrpPRsrcsBitMask);

            Core::Resource chGrpNRsrcs;
            chItr.getGroupNRsrc(chGrpNRsrcs);
            Cosmos::BitMask chGrpNRsrcsBitMask(chGrpNRsrcs.constructMask()); chGrpNRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "            Channel group N resources: " << chGrpNRsrcs << ", Slot relative chGrpNRsrcsBitMask: " << chGrpNRsrcsBitMask  << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chGrp2Res), chGrpNRsrcsBitMask);
        }
        CHECK_EQUAL((sizeof(expectArray) / sizeof(ChIterTestStruct)), idx);
    }

    // Case #3: Dig+DigAlt+DigVcm+DigVcmAlt+Awg+AwgAlt+AwgVcm+AwgVcmAlt pins
    std::cout << "    Case #3: Dig+DigAlt+DigVcm+DigVcmAlt+Awg+AwgAlt+AwgVcm+AwgVcmAlt pins" << std::endl;
    {
        PinML TestPins(dig1ap+dig2altp+dig3vcm1+dig4vcm_alt+awg5ap+awg6altp+awg7vcm1+awg8vcm_alt+
                       awg1ap+awg2altp+awg3vcm1+awg4vcm_alt+dig5ap+dig6altp+dig7vcm1+dig8vcm_alt);
        utl_IPinML iTestPins = UTL_GetInternalPinML(TestPins);
        if (isDebug()) std::cout << "        TestPins: " << TestPins << std::endl;

        ChIterTestStruct expectArray[] = {
            // Slot#        AP   AN   BP   BN ALTP ALTN     GrpRsrc   PGrpRsrc  NGrpRsrc       Idx
            { "Slot6",  "    8                         ",    "8-11",    "8,10",    "9,11" },  //  0, s1 - dig1ap
            { "Slot6",  "                       28     ",   "12-15",   "12,14",   "13,15" },  //  1, s1 -        dig2altp
            { "Slot6",  "  136                         ", "136-139", "136,138", "137,139" },  //  2, s1 - dig5ap
            { "Slot6",  "                      156     ", "140-143", "140,142", "141,143" },  //  3, s1 -        dig6altp
            { "Slot34", "    8                         ",    "8-11",    "8,10",    "9,11" },  //  4, s1 - dig1ap
            { "Slot34", "                       28     ",   "12-15",   "12,14",   "13,15" },  //  5, s1 -        dig2altp
            { "Slot34", "  136                         ", "136-139", "136,138", "137,139" },  //  6, s1 - dig5ap
            { "Slot34", "                      156     ", "140-143", "140,142", "141,143" },  //  7, s1 -        dig6altp
            {       "",                               "",        "",        "",        "" }   //  8, NullResourceItem (at the end of the loop)
        };

        int idx(0);
        for (DigAltChannelGroupIter chItr(iTestPins.GetFilteredTesterBusResource()); idx < (sizeof(expectArray) / sizeof(ChIterTestStruct)); ++chItr, ++idx) {
            Core::Resource slotRsrc(expectArray[idx].slot);
            int slotRsrcOffset = slotRsrc.getFirstResourceItem().getRsrcNum();

            Core::Resource chRsrcs(*chItr);
            Cosmos::BitMask chRsrcsBitMask(chRsrcs.constructMask()); chRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "        idx: " << idx << ", Channel resources: " << chRsrcs << ", Slot relative chRsrcsBitMask: " << chRsrcsBitMask << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chRes), chRsrcsBitMask);

            Core::Resource chGrpRsrcs;
            chItr.getGroupRsrc(chGrpRsrcs);
            Cosmos::BitMask chGrpRsrcsBitMask(chGrpRsrcs.constructMask()); chGrpRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "            Channel group resources: " << chGrpRsrcs << ", Slot relative chGrpRsrcsBitMask: " << chGrpRsrcsBitMask  << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chGrpRes), chGrpRsrcsBitMask);

            Core::Resource chGrpPRsrcs;
            chItr.getGroupPRsrc(chGrpPRsrcs);
            Cosmos::BitMask chGrpPRsrcsBitMask(chGrpPRsrcs.constructMask()); chGrpPRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "            Channel group P resources: " << chGrpPRsrcs << ", Slot relative chGrpPRsrcsBitMask: " << chGrpPRsrcsBitMask  << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chGrp1Res), chGrpPRsrcsBitMask);

            Core::Resource chGrpNRsrcs;
            chItr.getGroupNRsrc(chGrpNRsrcs);
            Cosmos::BitMask chGrpNRsrcsBitMask(chGrpNRsrcs.constructMask()); chGrpNRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "            Channel group N resources: " << chGrpNRsrcs << ", Slot relative chGrpNRsrcsBitMask: " << chGrpNRsrcsBitMask  << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chGrp2Res), chGrpNRsrcsBitMask);
        }
        CHECK_EQUAL((sizeof(expectArray) / sizeof(ChIterTestStruct)), idx);
    }

    // Case #4: DigAlt+DigVcm+DigVcmAlt+Awg+AwgAlt+AwgVcm+AwgVcmAlt pins (no valid pins)
    std::cout << "    Case #4: DigVcm+DigVcmAlt+Awg+AwgAlt+AwgVcm+AwgVcmAlt pins (no valid pins)" << std::endl;
    {
        PinML TestPins(                dig3vcm1+dig4vcm_alt+awg5ap+awg6altp+awg7vcm1+awg8vcm_alt+
                       awg1ap+awg2altp+awg3vcm1+awg4vcm_alt                +dig7vcm1+dig8vcm_alt);
        utl_IPinML iTestPins = UTL_GetInternalPinML(TestPins);
        if (isDebug()) std::cout << "        TestPins: " << TestPins << std::endl;

        ChIterTestStruct expectArray[] = {
            // Slot#        AP   AN   BP   BN ALTP ALTN     GrpRsrc   PGrpRsrc  NGrpRsrc       Idx
            // Intentionally left blank
            {       "",                               "",        "",        "",        "" }   // 0, NullResourceItem (at the end of the loop)
        };

        int idx(0);
        for (DigAltChannelGroupIter chItr(iTestPins.GetFilteredTesterBusResource()); idx < (sizeof(expectArray) / sizeof(ChIterTestStruct)); ++chItr, ++idx) {
            Core::Resource slotRsrc(expectArray[idx].slot);
            int slotRsrcOffset = slotRsrc.getFirstResourceItem().getRsrcNum();

            Core::Resource chRsrcs(*chItr);
            Cosmos::BitMask chRsrcsBitMask(chRsrcs.constructMask()); chRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "        idx: " << idx << ", Channel resources: " << chRsrcs << ", Slot relative chRsrcsBitMask: " << chRsrcsBitMask << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chRes), chRsrcsBitMask);

            Core::Resource chGrpRsrcs;
            chItr.getGroupRsrc(chGrpRsrcs);
            Cosmos::BitMask chGrpRsrcsBitMask(chGrpRsrcs.constructMask()); chGrpRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "            Channel group resources: " << chGrpRsrcs << ", Slot relative chGrpRsrcsBitMask: " << chGrpRsrcsBitMask  << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chGrpRes), chGrpRsrcsBitMask);

            Core::Resource chGrpPRsrcs;
            chItr.getGroupPRsrc(chGrpPRsrcs);
            Cosmos::BitMask chGrpPRsrcsBitMask(chGrpPRsrcs.constructMask()); chGrpPRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "            Channel group P resources: " << chGrpPRsrcs << ", Slot relative chGrpPRsrcsBitMask: " << chGrpPRsrcsBitMask  << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chGrp1Res), chGrpPRsrcsBitMask);

            Core::Resource chGrpNRsrcs;
            chItr.getGroupNRsrc(chGrpNRsrcs);
            Cosmos::BitMask chGrpNRsrcsBitMask(chGrpNRsrcs.constructMask()); chGrpNRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "            Channel group N resources: " << chGrpNRsrcs << ", Slot relative chGrpNRsrcsBitMask: " << chGrpNRsrcsBitMask  << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chGrp2Res), chGrpNRsrcsBitMask);
        }
        CHECK_EQUAL((sizeof(expectArray) / sizeof(ChIterTestStruct)), idx);
    }
} // TEST(PRISM_DigAltChannelGroupIter_Test)
#endif // PRISM_DIG_ALT_CHANNEL_GROUP_ITERATOR_TEST

// ---------------------------------------------------------------------------

#ifdef PRISM_CONFIG_SUPPORT_TEST
TEST(PrismConfigSupport_Test)
{
    PrintTestName();

    struct TestStruct {
        int instance;     // Unison instance number (utl_PinSRec::GetInstance())
        int rsrcNum;      // Tester bus resource number (relative on the instrument)
        int dspRelId;     // Relative DspId (PrismConfigSupport::getDspRelChannelId(rsrcItem))
        int ch1RsrcNum;   // Tester bus channel group first resource number (PrismConfigSupport::getChannelFirstRsrcItem(rsrcItem))
        int seg1RsrcNum;  // Tester bus channel group segment first resource number (PrismConfigSupport::getSegmentFirstRsrcItem(rsrcItem))
        int chPairRsrcNum;// Tester bus channel pair resource number (PrismConfigSupport::getPairChannelRsrcItem(rsrcItem))
        int slot1RsrcNum; // Tester bus channel group slot first resource number (PrismConfigSupport::getSlotFirstRsrcItem(rsrcItem))
    };

    // Case #1: Single AWG Channel pins (AP+AN+BP+BN+ALTP+ALTN+VCM1+VMC2+VCM_ALT)
    std::cout << "    Case #1: Single AWG Channel pins (AP+AN+BP+BN+ALTP+ALTN+VCM1+VMC2+VCM_ALT)" << std::endl;
    {
        PinML TestPins(awg1ap+awg1an+awg1bp+awg1bn+awg1altp+awg1altn+awg1vcm1+awg1vcm2+awg1vcm_alt);
        utl_IPinML iTestPins = UTL_GetInternalPinML(TestPins);
        if (isDebug()) std::cout << "        TestPins: " << TestPins << std::endl;

        TestStruct expectArray[] = {
            //instance - Unison instance number (utl_PinSRec::GetInstance())
            //    rsrcNum - Tester bus resource number (relative on the instrument)
            //         dspRelId - Relative DspId (PrismConfigSupport::getDspRelChannelId(rsrcItem))
            //              ch1RsrcNum - Tester bus channel group first resource number (PrismConfigSupport::getChannelFirstRsrcItem(rsrcItem))
            //                   seg1RsrcNum - Tester bus channel group segment first resource number (PrismConfigSupport::getSegmentFirstRsrcItem(rsrcItem))
            //                        chPairRsrcNum - Tester bus channel pair resource number (PrismConfigSupport::getPairChannelRsrcItem(rsrcItem))
            //                             slot1RsrcNum - Tester bus group slot first resource number (PrismConfigSupport::getSlotFirstRsrcItem(rsrcItem))
            {   0,   0,   0,   0,   0,   4,   0 }, //   0, Pin:      awg1ap, Site: 1, Res:       Slot6.AWG_1_AP
            {  64,   0,   0,   0,   0,   4,   0 }, //   1, Pin:      awg1ap, Site: 2, Res:      Slot34.AWG_1_AP
            {   1,   1,   0,   0,   0,   5,   0 }, //   2, Pin:      awg1an, Site: 1, Res:       Slot6.AWG_1_AN
            {  65,   1,   0,   0,   0,   5,   0 }, //   3, Pin:      awg1an, Site: 2, Res:      Slot34.AWG_1_AN
            {   2,   2,   0,   0,   0,   6,   0 }, //   4, Pin:      awg1bp, Site: 1, Res:       Slot6.AWG_1_BP
            {  66,   2,   0,   0,   0,   6,   0 }, //   5, Pin:      awg1bp, Site: 2, Res:      Slot34.AWG_1_BP
            {   3,   3,   0,   0,   0,   7,   0 }, //   6, Pin:      awg1bn, Site: 1, Res:       Slot6.AWG_1_BN
            {  67,   3,   0,   0,   0,   7,   0 }, //   7, Pin:      awg1bn, Site: 2, Res:      Slot34.AWG_1_BN
            {   0,  16,   0,   0,   0,  20,   0 }, //   8, Pin:    awg1altp, Site: 1, Res:     Slot6.AWG_1_ALTP
            {  32,  16,   0,   0,   0,  20,   0 }, //   9, Pin:    awg1altp, Site: 2, Res:    Slot34.AWG_1_ALTP
            {   1,  17,   0,   0,   0,  21,   0 }, //  10, Pin:    awg1altn, Site: 1, Res:     Slot6.AWG_1_ALTN
            {  33,  17,   0,   0,   0,  21,   0 }, //  11, Pin:    awg1altn, Site: 2, Res:    Slot34.AWG_1_ALTN
            {   0,  32,   0,   0,   0,  36,   0 }, //  12, Pin:    awg1vcm1, Site: 1, Res:     Slot6.AWG_1_VCM1
            {  32,  32,   0,   0,   0,  36,   0 }, //  13, Pin:    awg1vcm1, Site: 2, Res:    Slot34.AWG_1_VCM1
            {   1,  33,   0,   0,   0,  37,   0 }, //  14, Pin:    awg1vcm2, Site: 1, Res:     Slot6.AWG_1_VCM2
            {  33,  33,   0,   0,   0,  37,   0 }, //  15, Pin:    awg1vcm2, Site: 2, Res:    Slot34.AWG_1_VCM2
            {   0,  48,   0,   0,   0,  52,   0 }, //  16, Pin: awg1vcm_alt, Site: 1, Res:  Slot6.AWG_1_VCM_ALT
            {  16,  48,   0,   0,   0,  52,   0 }, //  17, Pin: awg1vcm_alt, Site: 2, Res: Slot34.AWG_1_VCM_ALT
        };

        int idx(0);
        for (utl_IPinMLIter pinItr = iTestPins.Begin(); !pinItr.End(); ++pinItr, ++idx) {
            const utl_PinSRec &sRec = *pinItr;
            const Core::ResourceItem &rsrcItem = sRec.GetTesterBusResourceItem();
            const Core::ResourceItem &ch1stRsrcItem = PrismConfigSupport::getChannelFirstRsrcItem(rsrcItem);
            const Core::ResourceItem &seg1stRsrcItem = PrismConfigSupport::getSegmentFirstRsrcItem(rsrcItem);
            const Core::ResourceItem &chPairRsrcItem = PrismConfigSupport::getPairChannelRsrcItem(rsrcItem);
            const Core::ResourceItem &slot1stRsrcItem = PrismConfigSupport::getSlotFirstRsrcItem(rsrcItem);
            int baseRsrcNum = rsrcItem.getInstrInfo().getBaseRsrc();

            int const instance(sRec.GetInstance());
            int rsrcNum = rsrcItem.getRsrcNum() - baseRsrcNum;
            int dspRelId = PrismConfigSupport::getDspRelChannelId(rsrcItem);
            int ch1RsrcNum = ch1stRsrcItem.getRsrcNum() - baseRsrcNum;
            int seg1RsrcNum = seg1stRsrcItem.getRsrcNum() - baseRsrcNum;
            int chPairRsrcNum = chPairRsrcItem.getRsrcNum() - baseRsrcNum;
            int slot1RsrcNum = slot1stRsrcItem.getRsrcNum() - baseRsrcNum;

            if (isDebug()) std::cout << "            idx: " << idx << ", instance: " << instance << ", rsrcNum: " << rsrcNum << ", dspRelId: " << dspRelId << ", ch1RsrcNum: " << ch1RsrcNum << ", seg1RsrcNum: " << seg1RsrcNum << ", chPairRsrcNum: " << chPairRsrcNum << ", slot1RsrcNum: " << slot1RsrcNum << std::endl;
            CHECK_EQUAL(expectArray[idx].instance, instance);
            CHECK_EQUAL(expectArray[idx].rsrcNum, rsrcNum);
            CHECK_EQUAL(expectArray[idx].dspRelId, dspRelId);
            CHECK_EQUAL(expectArray[idx].ch1RsrcNum, ch1RsrcNum);
            CHECK_EQUAL(expectArray[idx].seg1RsrcNum, seg1RsrcNum);
            CHECK_EQUAL(expectArray[idx].chPairRsrcNum, chPairRsrcNum);
            CHECK_EQUAL(expectArray[idx].slot1RsrcNum, slot1RsrcNum);
        }
    }

    // Case #2: Single DIG Channel pins (AP+AN+BP+BN+ALTP+ALTN+VCM1+VMC2+VCM_ALT)
    std::cout << "    Case #2: Single DIG Channel pins (AP+AN+BP+BN+ALTP+ALTN+VCM1+VMC2+VCM_ALT)" << std::endl;
    {
        PinML TestPins(dig1ap+dig1an+dig1bp+dig1bn+dig1altp+dig1altn+dig1vcm1+dig1vcm2+dig1vcm_alt);
        utl_IPinML iTestPins = UTL_GetInternalPinML(TestPins);
        if (isDebug()) std::cout << "        TestPins: " << TestPins << std::endl;

        TestStruct expectArray[] = {
            //instance - Unison instance number (utl_PinSRec::GetInstance())
            //    rsrcNum - Tester bus resource number (relative on the instrument)
            //         dspRelId - Relative DspId (PrismConfigSupport::getDspRelChannelId(rsrcItem))
            //              ch1RsrcNum - Tester bus channel group first resource number (PrismConfigSupport::getChannelFirstRsrcItem(rsrcItem))
            //                   seg1RsrcNum - Tester bus channel group segment first resource number (PrismConfigSupport::getSegmentFirstRsrcItem(rsrcItem))
            //                        chPairRsrcNum - Tester bus channel pair resource number (PrismConfigSupport::getPairChannelRsrcItem(rsrcItem))
            //                             slot1RsrcNum - Tester bus group slot first resource number (PrismConfigSupport::getSlotFirstRsrcItem(rsrcItem))
            {   0,   8,   0,   8,   0,  12,   0 }, //   0, Pin:      dig1ap, Site: 1, Res:       Slot6.DIG_1_AP
            {  64,   8,   0,   8,   0,  12,   0 }, //   1, Pin:      dig1ap, Site: 2, Res:      Slot34.DIG_1_AP
            {   1,   9,   0,   8,   0,  13,   0 }, //   2, Pin:      dig1an, Site: 1, Res:       Slot6.DIG_1_AN
            {  65,   9,   0,   8,   0,  13,   0 }, //   3, Pin:      dig1an, Site: 2, Res:      Slot34.DIG_1_AN
            {   2,  10,   0,   8,   0,  14,   0 }, //   4, Pin:      dig1bp, Site: 1, Res:       Slot6.DIG_1_BP
            {  66,  10,   0,   8,   0,  14,   0 }, //   5, Pin:      dig1bp, Site: 2, Res:      Slot34.DIG_1_BP
            {   3,  11,   0,   8,   0,  15,   0 }, //   6, Pin:      dig1bn, Site: 1, Res:       Slot6.DIG_1_BN
            {  67,  11,   0,   8,   0,  15,   0 }, //   7, Pin:      dig1bn, Site: 2, Res:      Slot34.DIG_1_BN
            {   0,  24,   0,   8,   0,  28,   0 }, //   8, Pin:    dig1altp, Site: 1, Res:     Slot6.DIG_1_ALTP
            {  32,  24,   0,   8,   0,  28,   0 }, //   9, Pin:    dig1altp, Site: 2, Res:    Slot34.DIG_1_ALTP
            {   1,  25,   0,   8,   0,  29,   0 }, //  10, Pin:    dig1altn, Site: 1, Res:     Slot6.DIG_1_ALTN
            {  33,  25,   0,   8,   0,  29,   0 }, //  11, Pin:    dig1altn, Site: 2, Res:    Slot34.DIG_1_ALTN
            {   0,  40,   0,   8,   0,  44,   0 }, //  12, Pin:    dig1vcm1, Site: 1, Res:     Slot6.DIG_1_VCM1
            {  32,  40,   0,   8,   0,  44,   0 }, //  13, Pin:    dig1vcm1, Site: 2, Res:    Slot34.DIG_1_VCM1
            {   1,  41,   0,   8,   0,  45,   0 }, //  14, Pin:    dig1vcm2, Site: 1, Res:     Slot6.DIG_1_VCM2
            {  33,  41,   0,   8,   0,  45,   0 }, //  15, Pin:    dig1vcm2, Site: 2, Res:    Slot34.DIG_1_VCM2
            {   0,  56,   0,   8,   0,  60,   0 }, //  16, Pin: dig1vcm_alt, Site: 1, Res:  Slot6.DIG_1_VCM_ALT
            {  16,  56,   0,   8,   0,  60,   0 }, //  17, Pin: dig1vcm_alt, Site: 2, Res: Slot34.DIG_1_VCM_ALT
        };

        int idx(0);
        for (utl_IPinMLIter pinItr = iTestPins.Begin(); !pinItr.End(); ++pinItr, ++idx) {
            const utl_PinSRec &sRec = *pinItr;
            const Core::ResourceItem &rsrcItem = sRec.GetTesterBusResourceItem();
            const Core::ResourceItem &ch1stRsrcItem = PrismConfigSupport::getChannelFirstRsrcItem(rsrcItem);
            const Core::ResourceItem &seg1stRsrcItem = PrismConfigSupport::getSegmentFirstRsrcItem(rsrcItem);
            const Core::ResourceItem &chPairRsrcItem = PrismConfigSupport::getPairChannelRsrcItem(rsrcItem);
            const Core::ResourceItem &slot1stRsrcItem = PrismConfigSupport::getSlotFirstRsrcItem(rsrcItem);
            int baseRsrcNum = rsrcItem.getInstrInfo().getBaseRsrc();

            int const instance(sRec.GetInstance());
            int rsrcNum = rsrcItem.getRsrcNum() - baseRsrcNum;
            int dspRelId = PrismConfigSupport::getDspRelChannelId(rsrcItem);
            int ch1RsrcNum = ch1stRsrcItem.getRsrcNum() - baseRsrcNum;
            int seg1RsrcNum = seg1stRsrcItem.getRsrcNum() - baseRsrcNum;
            int chPairRsrcNum = chPairRsrcItem.getRsrcNum() - baseRsrcNum;
            int slot1RsrcNum = slot1stRsrcItem.getRsrcNum() - baseRsrcNum;

            if (isDebug()) std::cout << "            idx: " << idx << ", instance: " << instance << ", rsrcNum: " << rsrcNum << ", dspRelId: " << dspRelId << ", ch1RsrcNum: " << ch1RsrcNum << ", seg1RsrcNum: " << seg1RsrcNum << ", chPairRsrcNum: " << chPairRsrcNum << ", slot1RsrcNum: " << slot1RsrcNum << std::endl;
            CHECK_EQUAL(expectArray[idx].instance, instance);
            CHECK_EQUAL(expectArray[idx].rsrcNum, rsrcNum);
            CHECK_EQUAL(expectArray[idx].dspRelId, dspRelId);
            CHECK_EQUAL(expectArray[idx].ch1RsrcNum, ch1RsrcNum);
            CHECK_EQUAL(expectArray[idx].seg1RsrcNum, seg1RsrcNum);
            CHECK_EQUAL(expectArray[idx].chPairRsrcNum, chPairRsrcNum);
            CHECK_EQUAL(expectArray[idx].slot1RsrcNum, slot1RsrcNum);
        }
    }

    // Case #3: Last AWG and Last DIG Channel pins (AP+AN+BP+BN)
    std::cout << "    Case #3: Last AWG and Last DIG Channel pins (AP+AN+BP+BN)" << std::endl;
    {
        PinML TestPins(awg8ap+awg8an+awg8bp+awg8bn+dig8ap+dig8an+dig8bp+dig8bn);
        utl_IPinML iTestPins = UTL_GetInternalPinML(TestPins);
        if (isDebug()) std::cout << "        TestPins: " << TestPins << std::endl;

        TestStruct expectArray[] = {
            //instance - Unison instance number (utl_PinSRec::GetInstance())
            //    rsrcNum - Tester bus resource number (relative on the instrument)
            //         dspRelId - Relative DspId (PrismConfigSupport::getDspRelChannelId(rsrcItem))
            //              ch1RsrcNum - Tester bus channel group first resource number (PrismConfigSupport::getChannelFirstRsrcItem(rsrcItem))
            //                   seg1RsrcNum - Tester bus channel group segment first resource number (PrismConfigSupport::getSegmentFirstRsrcItem(rsrcItem))
            //                        chPairRsrcNum - Tester bus channel pair resource number (PrismConfigSupport::getPairChannelRsrcItem(rsrcItem))
            //                             slot1RsrcNum - Tester bus group slot first resource number (PrismConfigSupport::getSlotFirstRsrcItem(rsrcItem))
            {  28, 196,   7, 196, 192, 192,  0 }, //   0, Pin:      awg8ap, Site: 1, Res:       Slot6.AWG_8_AP
            {  92, 196,   7, 196, 192, 192,  0 }, //   1, Pin:      awg8ap, Site: 2, Res:      Slot34.AWG_8_AP
            {  29, 197,   7, 196, 192, 193,  0 }, //   2, Pin:      awg8an, Site: 1, Res:       Slot6.AWG_8_AN
            {  93, 197,   7, 196, 192, 193,  0 }, //   3, Pin:      awg8an, Site: 2, Res:      Slot34.AWG_8_AN
            {  30, 198,   7, 196, 192, 194,  0 }, //   4, Pin:      awg8bp, Site: 1, Res:       Slot6.AWG_8_BP
            {  94, 198,   7, 196, 192, 194,  0 }, //   5, Pin:      awg8bp, Site: 2, Res:      Slot34.AWG_8_BP
            {  31, 199,   7, 196, 192, 195,  0 }, //   6, Pin:      awg8bn, Site: 1, Res:       Slot6.AWG_8_BN
            {  95, 199,   7, 196, 192, 195,  0 }, //   7, Pin:      awg8bn, Site: 2, Res:      Slot34.AWG_8_BN
            {  28, 204,   7, 204, 192, 200,  0 }, //   8, Pin:      dig8ap, Site: 1, Res:       Slot6.DIG_8_AP
            {  92, 204,   7, 204, 192, 200,  0 }, //   9, Pin:      dig8ap, Site: 2, Res:      Slot34.DIG_8_AP
            {  29, 205,   7, 204, 192, 201,  0 }, //  10, Pin:      dig8an, Site: 1, Res:       Slot6.DIG_8_AN
            {  93, 205,   7, 204, 192, 201,  0 }, //  11, Pin:      dig8an, Site: 2, Res:      Slot34.DIG_8_AN
            {  30, 206,   7, 204, 192, 202,  0 }, //  12, Pin:      dig8bp, Site: 1, Res:       Slot6.DIG_8_BP
            {  94, 206,   7, 204, 192, 202,  0 }, //  13, Pin:      dig8bp, Site: 2, Res:      Slot34.DIG_8_BP
            {  31, 207,   7, 204, 192, 203,  0 }, //  14, Pin:      dig8bn, Site: 1, Res:       Slot6.DIG_8_BN
            {  95, 207,   7, 204, 192, 203,  0 }, //  15, Pin:      dig8bn, Site: 2, Res:      Slot34.DIG_8_BN
        };

        int idx(0);
        for (utl_IPinMLIter pinItr = iTestPins.Begin(); !pinItr.End(); ++pinItr, ++idx) {
            const utl_PinSRec &sRec = *pinItr;
            const Core::ResourceItem &rsrcItem = sRec.GetTesterBusResourceItem();
            const Core::ResourceItem &ch1stRsrcItem = PrismConfigSupport::getChannelFirstRsrcItem(rsrcItem);
            const Core::ResourceItem &seg1stRsrcItem = PrismConfigSupport::getSegmentFirstRsrcItem(rsrcItem);
            const Core::ResourceItem &chPairRsrcItem = PrismConfigSupport::getPairChannelRsrcItem(rsrcItem);
            const Core::ResourceItem &slot1stRsrcItem = PrismConfigSupport::getSlotFirstRsrcItem(rsrcItem);
            int baseRsrcNum = rsrcItem.getInstrInfo().getBaseRsrc();

            int const instance(sRec.GetInstance());
            int rsrcNum = rsrcItem.getRsrcNum() - baseRsrcNum;
            int dspRelId = PrismConfigSupport::getDspRelChannelId(rsrcItem);
            int ch1RsrcNum = ch1stRsrcItem.getRsrcNum() - baseRsrcNum;
            int seg1RsrcNum = seg1stRsrcItem.getRsrcNum() - baseRsrcNum;
            int chPairRsrcNum = chPairRsrcItem.getRsrcNum() - baseRsrcNum;
            int slot1RsrcNum = slot1stRsrcItem.getRsrcNum() - baseRsrcNum;

            if (isDebug()) std::cout << "            idx: " << idx << ", instance: " << instance << ", rsrcNum: " << rsrcNum << ", dspRelId: " << dspRelId << ", ch1RsrcNum: " << ch1RsrcNum << ", seg1RsrcNum: " << seg1RsrcNum << ", chPairRsrcNum: " << chPairRsrcNum << ", slot1RsrcNum: " << slot1RsrcNum << std::endl;
            CHECK_EQUAL(expectArray[idx].instance, instance);
            CHECK_EQUAL(expectArray[idx].rsrcNum, rsrcNum);
            CHECK_EQUAL(expectArray[idx].dspRelId, dspRelId);
            CHECK_EQUAL(expectArray[idx].ch1RsrcNum, ch1RsrcNum);
            CHECK_EQUAL(expectArray[idx].seg1RsrcNum, seg1RsrcNum);
            CHECK_EQUAL(expectArray[idx].chPairRsrcNum, chPairRsrcNum);
            CHECK_EQUAL(expectArray[idx].slot1RsrcNum, slot1RsrcNum);
        }
    }

    // Case #4: Walking AWG and DIG channel (1AP+2AN+3BP+4BN)
    std::cout << "    Case #4: Walking AWG and DIG channel (1AP+2AN+3BP+4BN)" << std::endl;
    {
        PinML TestPins(awg1ap+awg2an+awg3bp+awg4bn+awg5ap+awg6an+awg7bp+awg8bn+
                       dig1ap+dig2an+dig3bp+dig4bn+dig5ap+dig6an+dig7bp+dig8bn);
        utl_IPinML iTestPins = UTL_GetInternalPinML(TestPins);
        if (isDebug()) std::cout << "        TestPins: " << TestPins << std::endl;

        TestStruct expectArray[] = {
            //instance - Unison instance number (utl_PinSRec::GetInstance())
            //    rsrcNum - Tester bus resource number (relative on the instrument)
            //         dspRelId - Relative DspId (PrismConfigSupport::getDspRelChannelId(rsrcItem))
            //              ch1RsrcNum - Tester bus channel group first resource number (PrismConfigSupport::getChannelFirstRsrcItem(rsrcItem))
            //                   seg1RsrcNum - Tester bus channel group segment first resource number (PrismConfigSupport::getSegmentFirstRsrcItem(rsrcItem))
            //                        chPairRsrcNum - Tester bus channel pair resource number (PrismConfigSupport::getPairChannelRsrcItem(rsrcItem))
            //                             slot1RsrcNum - Tester bus group slot first resource number (PrismConfigSupport::getSlotFirstRsrcItem(rsrcItem))
            {   0,   0,   0,   0,   0,   4,   0 }, //   0, Pin:      awg1ap, Site: 1, Res:       Slot6.AWG_1_AP
            {  64,   0,   0,   0,   0,   4,   0 }, //   1, Pin:      awg1ap, Site: 2, Res:      Slot34.AWG_1_AP
            {   5,   5,   1,   4,   0,   1,   0 }, //   2, Pin:      awg2an, Site: 1, Res:       Slot6.AWG_2_AN
            {  69,   5,   1,   4,   0,   1,   0 }, //   3, Pin:      awg2an, Site: 2, Res:      Slot34.AWG_2_AN
            {  10,  66,   2,  64,  64,  70,   0 }, //   4, Pin:      awg3bp, Site: 1, Res:       Slot6.AWG_3_BP
            {  74,  66,   2,  64,  64,  70,   0 }, //   5, Pin:      awg3bp, Site: 2, Res:      Slot34.AWG_3_BP
            {  15,  71,   3,  68,  64,  67,   0 }, //   6, Pin:      awg4bn, Site: 1, Res:       Slot6.AWG_4_BN
            {  79,  71,   3,  68,  64,  67,   0 }, //   7, Pin:      awg4bn, Site: 2, Res:      Slot34.AWG_4_BN
            {  16, 128,   4, 128, 128, 132,   0 }, //   8, Pin:      awg5ap, Site: 1, Res:       Slot6.AWG_5_AP
            {  80, 128,   4, 128, 128, 132,   0 }, //   9, Pin:      awg5ap, Site: 2, Res:      Slot34.AWG_5_AP
            {  21, 133,   5, 132, 128, 129,   0 }, //  10, Pin:      awg6an, Site: 1, Res:       Slot6.AWG_6_AN
            {  85, 133,   5, 132, 128, 129,   0 }, //  11, Pin:      awg6an, Site: 2, Res:      Slot34.AWG_6_AN
            {  26, 194,   6, 192, 192, 198,   0 }, //  12, Pin:      awg7bp, Site: 1, Res:       Slot6.AWG_7_BP
            {  90, 194,   6, 192, 192, 198,   0 }, //  13, Pin:      awg7bp, Site: 2, Res:      Slot34.AWG_7_BP
            {  31, 199,   7, 196, 192, 195,   0 }, //  14, Pin:      awg8bn, Site: 1, Res:       Slot6.AWG_8_BN
            {  95, 199,   7, 196, 192, 195,   0 }, //  15, Pin:      awg8bn, Site: 2, Res:      Slot34.AWG_8_BN
            {   0,   8,   0,   8,   0,  12,   0 }, //  16, Pin:      dig1ap, Site: 1, Res:       Slot6.DIG_1_AP
            {  64,   8,   0,   8,   0,  12,   0 }, //  17, Pin:      dig1ap, Site: 2, Res:      Slot34.DIG_1_AP
            {   5,  13,   1,  12,   0,   9,   0 }, //  18, Pin:      dig2an, Site: 1, Res:       Slot6.DIG_2_AN
            {  69,  13,   1,  12,   0,   9,   0 }, //  19, Pin:      dig2an, Site: 2, Res:      Slot34.DIG_2_AN
            {  10,  74,   2,  72,  64,  78,   0 }, //  20, Pin:      dig3bp, Site: 1, Res:       Slot6.DIG_3_BP
            {  74,  74,   2,  72,  64,  78,   0 }, //  21, Pin:      dig3bp, Site: 2, Res:      Slot34.DIG_3_BP
            {  15,  79,   3,  76,  64,  75,   0 }, //  22, Pin:      dig4bn, Site: 1, Res:       Slot6.DIG_4_BN
            {  79,  79,   3,  76,  64,  75,   0 }, //  23, Pin:      dig4bn, Site: 2, Res:      Slot34.DIG_4_BN
            {  16, 136,   4, 136, 128, 140,   0 }, //  24, Pin:      dig5ap, Site: 1, Res:       Slot6.DIG_5_AP
            {  80, 136,   4, 136, 128, 140,   0 }, //  25, Pin:      dig5ap, Site: 2, Res:      Slot34.DIG_5_AP
            {  21, 141,   5, 140, 128, 137,   0 }, //  26, Pin:      dig6an, Site: 1, Res:       Slot6.DIG_6_AN
            {  85, 141,   5, 140, 128, 137,   0 }, //  27, Pin:      dig6an, Site: 2, Res:      Slot34.DIG_6_AN
            {  26, 202,   6, 200, 192, 206,   0 }, //  28, Pin:      dig7bp, Site: 1, Res:       Slot6.DIG_7_BP
            {  90, 202,   6, 200, 192, 206,   0 }, //  29, Pin:      dig7bp, Site: 2, Res:      Slot34.DIG_7_BP
            {  31, 207,   7, 204, 192, 203,   0 }, //  30, Pin:      dig8bn, Site: 1, Res:       Slot6.DIG_8_BN
            {  95, 207,   7, 204, 192, 203,   0 }, //  31, Pin:      dig8bn, Site: 2, Res:      Slot34.DIG_8_BN
        };

        int idx(0);
        for (utl_IPinMLIter pinItr = iTestPins.Begin(); !pinItr.End(); ++pinItr, ++idx) {
            const utl_PinSRec &sRec = *pinItr;
            const Core::ResourceItem &rsrcItem = sRec.GetTesterBusResourceItem();
            const Core::ResourceItem &ch1stRsrcItem = PrismConfigSupport::getChannelFirstRsrcItem(rsrcItem);
            const Core::ResourceItem &seg1stRsrcItem = PrismConfigSupport::getSegmentFirstRsrcItem(rsrcItem);
            const Core::ResourceItem &chPairRsrcItem = PrismConfigSupport::getPairChannelRsrcItem(rsrcItem);
            const Core::ResourceItem &slot1stRsrcItem = PrismConfigSupport::getSlotFirstRsrcItem(rsrcItem);
            int baseRsrcNum = rsrcItem.getInstrInfo().getBaseRsrc();

            int const instance(sRec.GetInstance());
            int rsrcNum = rsrcItem.getRsrcNum() - baseRsrcNum;
            int dspRelId = PrismConfigSupport::getDspRelChannelId(rsrcItem);
            int ch1RsrcNum = ch1stRsrcItem.getRsrcNum() - baseRsrcNum;
            int seg1RsrcNum = seg1stRsrcItem.getRsrcNum() - baseRsrcNum;
            int chPairRsrcNum = chPairRsrcItem.getRsrcNum() - baseRsrcNum;
            int slot1RsrcNum = slot1stRsrcItem.getRsrcNum() - baseRsrcNum;

            if (isDebug()) std::cout << "            idx: " << idx << ", instance: " << instance << ", rsrcNum: " << rsrcNum << ", dspRelId: " << dspRelId << ", ch1RsrcNum: " << ch1RsrcNum << ", seg1RsrcNum: " << seg1RsrcNum << ", chPairRsrcNum: " << chPairRsrcNum << ", slot1RsrcNum: " << slot1RsrcNum << std::endl;
            CHECK_EQUAL(expectArray[idx].instance, instance);
            CHECK_EQUAL(expectArray[idx].rsrcNum, rsrcNum);
            CHECK_EQUAL(expectArray[idx].dspRelId, dspRelId);
            CHECK_EQUAL(expectArray[idx].ch1RsrcNum, ch1RsrcNum);
            CHECK_EQUAL(expectArray[idx].seg1RsrcNum, seg1RsrcNum);
            CHECK_EQUAL(expectArray[idx].chPairRsrcNum, chPairRsrcNum);
            CHECK_EQUAL(expectArray[idx].slot1RsrcNum, slot1RsrcNum);
        }
    }

    // Case #5: All AWG and DIG pins (AP+AN+BP+BN+ALTP+ALTN+VCM1+VMC2+VCM_ALT)
    std::cout << "    Case #5: All AWG and DIG pins (AP+AN+BP+BN+ALTP+ALTN+VCM1+VMC2+VCM_ALT)" << std::endl;
    {
        PinML TestPins(awg1ap+awg1an+awg1bp+awg1bn+awg1altp+awg1altn+awg1vcm1+awg1vcm2+awg1vcm_alt+
                       awg2ap+awg2an+awg2bp+awg2bn+awg2altp+awg2altn+awg2vcm1+awg2vcm2+awg2vcm_alt+
                       awg3ap+awg3an+awg3bp+awg3bn+awg3altp+awg3altn+awg3vcm1+awg3vcm2+awg3vcm_alt+
                       awg4ap+awg4an+awg4bp+awg4bn+awg4altp+awg4altn+awg4vcm1+awg4vcm2+awg4vcm_alt+
                       awg5ap+awg5an+awg5bp+awg5bn+awg5altp+awg5altn+awg5vcm1+awg5vcm2+awg5vcm_alt+
                       awg6ap+awg6an+awg6bp+awg6bn+awg6altp+awg6altn+awg6vcm1+awg6vcm2+awg6vcm_alt+
                       awg7ap+awg7an+awg7bp+awg7bn+awg7altp+awg7altn+awg7vcm1+awg7vcm2+awg7vcm_alt+
                       awg8ap+awg8an+awg8bp+awg8bn+awg8altp+awg8altn+awg8vcm1+awg8vcm2+awg8vcm_alt+
                       dig1ap+dig1an+dig1bp+dig1bn+dig1altp+dig1altn+dig1vcm1+dig1vcm2+dig1vcm_alt+
                       dig2ap+dig2an+dig2bp+dig2bn+dig2altp+dig2altn+dig2vcm1+dig2vcm2+dig2vcm_alt+
                       dig3ap+dig3an+dig3bp+dig3bn+dig3altp+dig3altn+dig3vcm1+dig3vcm2+dig3vcm_alt+
                       dig4ap+dig4an+dig4bp+dig4bn+dig4altp+dig4altn+dig4vcm1+dig4vcm2+dig4vcm_alt+
                       dig5ap+dig5an+dig5bp+dig5bn+dig5altp+dig5altn+dig5vcm1+dig5vcm2+dig5vcm_alt+
                       dig6ap+dig6an+dig6bp+dig6bn+dig6altp+dig6altn+dig6vcm1+dig6vcm2+dig6vcm_alt+
                       dig7ap+dig7an+dig7bp+dig7bn+dig7altp+dig7altn+dig7vcm1+dig7vcm2+dig7vcm_alt+
                       dig8ap+dig8an+dig8bp+dig8bn+dig8altp+dig8altn+dig8vcm1+dig8vcm2+dig8vcm_alt);
        utl_IPinML iTestPins = UTL_GetInternalPinML(TestPins);
        if (isDebug()) std::cout << "        TestPins: " << TestPins << std::endl;

        TestStruct expectArray[] = {
            //instance - Unison instance number (utl_PinSRec::GetInstance())
            //    rsrcNum - Tester bus resource number (relative on the instrument)
            //         dspRelId - Relative DspId (PrismConfigSupport::getDspRelChannelId(rsrcItem))
            //              ch1RsrcNum - Tester bus channel group first resource number (PrismConfigSupport::getChannelFirstRsrcItem(rsrcItem))
            //                   seg1RsrcNum - Tester bus channel group segment first resource number (PrismConfigSupport::getSegmentFirstRsrcItem(rsrcItem))
            //                        chPairRsrcNum - Tester bus channel pair resource number (PrismConfigSupport::getPairChannelRsrcItem(rsrcItem))
            //                             slot1RsrcNum - Tester bus group slot first resource number (PrismConfigSupport::getSlotFirstRsrcItem(rsrcItem))
            {   0,   0,   0,   0,   0,   4,  0 }, //   0, Pin:      awg1ap, Site: 1, Res:       Slot6.AWG_1_AP
            {  64,   0,   0,   0,   0,   4,  0 }, //   1, Pin:      awg1ap, Site: 2, Res:      Slot34.AWG_1_AP
            {   1,   1,   0,   0,   0,   5,  0 }, //   2, Pin:      awg1an, Site: 1, Res:       Slot6.AWG_1_AN
            {  65,   1,   0,   0,   0,   5,  0 }, //   3, Pin:      awg1an, Site: 2, Res:      Slot34.AWG_1_AN
            {   2,   2,   0,   0,   0,   6,  0 }, //   4, Pin:      awg1bp, Site: 1, Res:       Slot6.AWG_1_BP
            {  66,   2,   0,   0,   0,   6,  0 }, //   5, Pin:      awg1bp, Site: 2, Res:      Slot34.AWG_1_BP
            {   3,   3,   0,   0,   0,   7,  0 }, //   6, Pin:      awg1bn, Site: 1, Res:       Slot6.AWG_1_BN
            {  67,   3,   0,   0,   0,   7,  0 }, //   7, Pin:      awg1bn, Site: 2, Res:      Slot34.AWG_1_BN
            {   0,  16,   0,   0,   0,  20,  0 }, //   8, Pin:    awg1altp, Site: 1, Res:     Slot6.AWG_1_ALTP
            {  32,  16,   0,   0,   0,  20,  0 }, //   9, Pin:    awg1altp, Site: 2, Res:    Slot34.AWG_1_ALTP
            {   1,  17,   0,   0,   0,  21,  0 }, //  10, Pin:    awg1altn, Site: 1, Res:     Slot6.AWG_1_ALTN
            {  33,  17,   0,   0,   0,  21,  0 }, //  11, Pin:    awg1altn, Site: 2, Res:    Slot34.AWG_1_ALTN
            {   0,  32,   0,   0,   0,  36,  0 }, //  12, Pin:    awg1vcm1, Site: 1, Res:     Slot6.AWG_1_VCM1
            {  32,  32,   0,   0,   0,  36,  0 }, //  13, Pin:    awg1vcm1, Site: 2, Res:    Slot34.AWG_1_VCM1
            {   1,  33,   0,   0,   0,  37,  0 }, //  14, Pin:    awg1vcm2, Site: 1, Res:     Slot6.AWG_1_VCM2
            {  33,  33,   0,   0,   0,  37,  0 }, //  15, Pin:    awg1vcm2, Site: 2, Res:    Slot34.AWG_1_VCM2
            {   0,  48,   0,   0,   0,  52,  0 }, //  16, Pin: awg1vcm_alt, Site: 1, Res:  Slot6.AWG_1_VCM_ALT
            {  16,  48,   0,   0,   0,  52,  0 }, //  17, Pin: awg1vcm_alt, Site: 2, Res: Slot34.AWG_1_VCM_ALT
            {   4,   4,   1,   4,   0,   0,  0 }, //  18, Pin:      awg2ap, Site: 1, Res:       Slot6.AWG_2_AP
            {  68,   4,   1,   4,   0,   0,  0 }, //  19, Pin:      awg2ap, Site: 2, Res:      Slot34.AWG_2_AP
            {   5,   5,   1,   4,   0,   1,  0 }, //  20, Pin:      awg2an, Site: 1, Res:       Slot6.AWG_2_AN
            {  69,   5,   1,   4,   0,   1,  0 }, //  21, Pin:      awg2an, Site: 2, Res:      Slot34.AWG_2_AN
            {   6,   6,   1,   4,   0,   2,  0 }, //  22, Pin:      awg2bp, Site: 1, Res:       Slot6.AWG_2_BP
            {  70,   6,   1,   4,   0,   2,  0 }, //  23, Pin:      awg2bp, Site: 2, Res:      Slot34.AWG_2_BP
            {   7,   7,   1,   4,   0,   3,  0 }, //  24, Pin:      awg2bn, Site: 1, Res:       Slot6.AWG_2_BN
            {  71,   7,   1,   4,   0,   3,  0 }, //  25, Pin:      awg2bn, Site: 2, Res:      Slot34.AWG_2_BN
            {   2,  20,   1,   4,   0,  16,  0 }, //  26, Pin:    awg2altp, Site: 1, Res:     Slot6.AWG_2_ALTP
            {  34,  20,   1,   4,   0,  16,  0 }, //  27, Pin:    awg2altp, Site: 2, Res:    Slot34.AWG_2_ALTP
            {   3,  21,   1,   4,   0,  17,  0 }, //  28, Pin:    awg2altn, Site: 1, Res:     Slot6.AWG_2_ALTN
            {  35,  21,   1,   4,   0,  17,  0 }, //  29, Pin:    awg2altn, Site: 2, Res:    Slot34.AWG_2_ALTN
            {   2,  36,   1,   4,   0,  32,  0 }, //  30, Pin:    awg2vcm1, Site: 1, Res:     Slot6.AWG_2_VCM1
            {  34,  36,   1,   4,   0,  32,  0 }, //  31, Pin:    awg2vcm1, Site: 2, Res:    Slot34.AWG_2_VCM1
            {   3,  37,   1,   4,   0,  33,  0 }, //  32, Pin:    awg2vcm2, Site: 1, Res:     Slot6.AWG_2_VCM2
            {  35,  37,   1,   4,   0,  33,  0 }, //  33, Pin:    awg2vcm2, Site: 2, Res:    Slot34.AWG_2_VCM2
            {   1,  52,   1,   4,   0,  48,  0 }, //  34, Pin: awg2vcm_alt, Site: 1, Res:  Slot6.AWG_2_VCM_ALT
            {  17,  52,   1,   4,   0,  48,  0 }, //  35, Pin: awg2vcm_alt, Site: 2, Res: Slot34.AWG_2_VCM_ALT
            {   8,  64,   2,  64,  64,  68,  0 }, //  36, Pin:      awg3ap, Site: 1, Res:       Slot6.AWG_3_AP
            {  72,  64,   2,  64,  64,  68,  0 }, //  37, Pin:      awg3ap, Site: 2, Res:      Slot34.AWG_3_AP
            {   9,  65,   2,  64,  64,  69,  0 }, //  38, Pin:      awg3an, Site: 1, Res:       Slot6.AWG_3_AN
            {  73,  65,   2,  64,  64,  69,  0 }, //  39, Pin:      awg3an, Site: 2, Res:      Slot34.AWG_3_AN
            {  10,  66,   2,  64,  64,  70,  0 }, //  40, Pin:      awg3bp, Site: 1, Res:       Slot6.AWG_3_BP
            {  74,  66,   2,  64,  64,  70,  0 }, //  41, Pin:      awg3bp, Site: 2, Res:      Slot34.AWG_3_BP
            {  11,  67,   2,  64,  64,  71,  0 }, //  42, Pin:      awg3bn, Site: 1, Res:       Slot6.AWG_3_BN
            {  75,  67,   2,  64,  64,  71,  0 }, //  43, Pin:      awg3bn, Site: 2, Res:      Slot34.AWG_3_BN
            {   4,  80,   2,  64,  64,  84,  0 }, //  44, Pin:    awg3altp, Site: 1, Res:     Slot6.AWG_3_ALTP
            {  36,  80,   2,  64,  64,  84,  0 }, //  45, Pin:    awg3altp, Site: 2, Res:    Slot34.AWG_3_ALTP
            {   5,  81,   2,  64,  64,  85,  0 }, //  46, Pin:    awg3altn, Site: 1, Res:     Slot6.AWG_3_ALTN
            {  37,  81,   2,  64,  64,  85,  0 }, //  47, Pin:    awg3altn, Site: 2, Res:    Slot34.AWG_3_ALTN
            {   4,  96,   2,  64,  64, 100,  0 }, //  48, Pin:    awg3vcm1, Site: 1, Res:     Slot6.AWG_3_VCM1
            {  36,  96,   2,  64,  64, 100,  0 }, //  49, Pin:    awg3vcm1, Site: 2, Res:    Slot34.AWG_3_VCM1
            {   5,  97,   2,  64,  64, 101,  0 }, //  50, Pin:    awg3vcm2, Site: 1, Res:     Slot6.AWG_3_VCM2
            {  37,  97,   2,  64,  64, 101,  0 }, //  51, Pin:    awg3vcm2, Site: 2, Res:    Slot34.AWG_3_VCM2
            {   2, 112,   2,  64,  64, 116,  0 }, //  52, Pin: awg3vcm_alt, Site: 1, Res:  Slot6.AWG_3_VCM_ALT
            {  18, 112,   2,  64,  64, 116,  0 }, //  53, Pin: awg3vcm_alt, Site: 2, Res: Slot34.AWG_3_VCM_ALT
            {  12,  68,   3,  68,  64,  64,  0 }, //  54, Pin:      awg4ap, Site: 1, Res:       Slot6.AWG_4_AP
            {  76,  68,   3,  68,  64,  64,  0 }, //  55, Pin:      awg4ap, Site: 2, Res:      Slot34.AWG_4_AP
            {  13,  69,   3,  68,  64,  65,  0 }, //  56, Pin:      awg4an, Site: 1, Res:       Slot6.AWG_4_AN
            {  77,  69,   3,  68,  64,  65,  0 }, //  57, Pin:      awg4an, Site: 2, Res:      Slot34.AWG_4_AN
            {  14,  70,   3,  68,  64,  66,  0 }, //  58, Pin:      awg4bp, Site: 1, Res:       Slot6.AWG_4_BP
            {  78,  70,   3,  68,  64,  66,  0 }, //  59, Pin:      awg4bp, Site: 2, Res:      Slot34.AWG_4_BP
            {  15,  71,   3,  68,  64,  67,  0 }, //  60, Pin:      awg4bn, Site: 1, Res:       Slot6.AWG_4_BN
            {  79,  71,   3,  68,  64,  67,  0 }, //  61, Pin:      awg4bn, Site: 2, Res:      Slot34.AWG_4_BN
            {   6,  84,   3,  68,  64,  80,  0 }, //  62, Pin:    awg4altp, Site: 1, Res:     Slot6.AWG_4_ALTP
            {  38,  84,   3,  68,  64,  80,  0 }, //  63, Pin:    awg4altp, Site: 2, Res:    Slot34.AWG_4_ALTP
            {   7,  85,   3,  68,  64,  81,  0 }, //  64, Pin:    awg4altn, Site: 1, Res:     Slot6.AWG_4_ALTN
            {  39,  85,   3,  68,  64,  81,  0 }, //  65, Pin:    awg4altn, Site: 2, Res:    Slot34.AWG_4_ALTN
            {   6, 100,   3,  68,  64,  96,  0 }, //  66, Pin:    awg4vcm1, Site: 1, Res:     Slot6.AWG_4_VCM1
            {  38, 100,   3,  68,  64,  96,  0 }, //  67, Pin:    awg4vcm1, Site: 2, Res:    Slot34.AWG_4_VCM1
            {   7, 101,   3,  68,  64,  97,  0 }, //  68, Pin:    awg4vcm2, Site: 1, Res:     Slot6.AWG_4_VCM2
            {  39, 101,   3,  68,  64,  97,  0 }, //  69, Pin:    awg4vcm2, Site: 2, Res:    Slot34.AWG_4_VCM2
            {   3, 116,   3,  68,  64, 112,  0 }, //  70, Pin: awg4vcm_alt, Site: 1, Res:  Slot6.AWG_4_VCM_ALT
            {  19, 116,   3,  68,  64, 112,  0 }, //  71, Pin: awg4vcm_alt, Site: 2, Res: Slot34.AWG_4_VCM_ALT
            {  16, 128,   4, 128, 128, 132,  0 }, //  72, Pin:      awg5ap, Site: 1, Res:       Slot6.AWG_5_AP
            {  80, 128,   4, 128, 128, 132,  0 }, //  73, Pin:      awg5ap, Site: 2, Res:      Slot34.AWG_5_AP
            {  17, 129,   4, 128, 128, 133,  0 }, //  74, Pin:      awg5an, Site: 1, Res:       Slot6.AWG_5_AN
            {  81, 129,   4, 128, 128, 133,  0 }, //  75, Pin:      awg5an, Site: 2, Res:      Slot34.AWG_5_AN
            {  18, 130,   4, 128, 128, 134,  0 }, //  76, Pin:      awg5bp, Site: 1, Res:       Slot6.AWG_5_BP
            {  82, 130,   4, 128, 128, 134,  0 }, //  77, Pin:      awg5bp, Site: 2, Res:      Slot34.AWG_5_BP
            {  19, 131,   4, 128, 128, 135,  0 }, //  78, Pin:      awg5bn, Site: 1, Res:       Slot6.AWG_5_BN
            {  83, 131,   4, 128, 128, 135,  0 }, //  79, Pin:      awg5bn, Site: 2, Res:      Slot34.AWG_5_BN
            {   8, 144,   4, 128, 128, 148,  0 }, //  80, Pin:    awg5altp, Site: 1, Res:     Slot6.AWG_5_ALTP
            {  40, 144,   4, 128, 128, 148,  0 }, //  81, Pin:    awg5altp, Site: 2, Res:    Slot34.AWG_5_ALTP
            {   9, 145,   4, 128, 128, 149,  0 }, //  82, Pin:    awg5altn, Site: 1, Res:     Slot6.AWG_5_ALTN
            {  41, 145,   4, 128, 128, 149,  0 }, //  83, Pin:    awg5altn, Site: 2, Res:    Slot34.AWG_5_ALTN
            {   8, 160,   4, 128, 128, 164,  0 }, //  84, Pin:    awg5vcm1, Site: 1, Res:     Slot6.AWG_5_VCM1
            {  40, 160,   4, 128, 128, 164,  0 }, //  85, Pin:    awg5vcm1, Site: 2, Res:    Slot34.AWG_5_VCM1
            {   9, 161,   4, 128, 128, 165,  0 }, //  86, Pin:    awg5vcm2, Site: 1, Res:     Slot6.AWG_5_VCM2
            {  41, 161,   4, 128, 128, 165,  0 }, //  87, Pin:    awg5vcm2, Site: 2, Res:    Slot34.AWG_5_VCM2
            {   4, 176,   4, 128, 128, 180,  0 }, //  88, Pin: awg5vcm_alt, Site: 1, Res:  Slot6.AWG_5_VCM_ALT
            {  20, 176,   4, 128, 128, 180,  0 }, //  89, Pin: awg5vcm_alt, Site: 2, Res: Slot34.AWG_5_VCM_ALT
            {  20, 132,   5, 132, 128, 128,  0 }, //  90, Pin:      awg6ap, Site: 1, Res:       Slot6.AWG_6_AP
            {  84, 132,   5, 132, 128, 128,  0 }, //  91, Pin:      awg6ap, Site: 2, Res:      Slot34.AWG_6_AP
            {  21, 133,   5, 132, 128, 129,  0 }, //  92, Pin:      awg6an, Site: 1, Res:       Slot6.AWG_6_AN
            {  85, 133,   5, 132, 128, 129,  0 }, //  93, Pin:      awg6an, Site: 2, Res:      Slot34.AWG_6_AN
            {  22, 134,   5, 132, 128, 130,  0 }, //  94, Pin:      awg6bp, Site: 1, Res:       Slot6.AWG_6_BP
            {  86, 134,   5, 132, 128, 130,  0 }, //  95, Pin:      awg6bp, Site: 2, Res:      Slot34.AWG_6_BP
            {  23, 135,   5, 132, 128, 131,  0 }, //  96, Pin:      awg6bn, Site: 1, Res:       Slot6.AWG_6_BN
            {  87, 135,   5, 132, 128, 131,  0 }, //  97, Pin:      awg6bn, Site: 2, Res:      Slot34.AWG_6_BN
            {  10, 148,   5, 132, 128, 144,  0 }, //  98, Pin:    awg6altp, Site: 1, Res:     Slot6.AWG_6_ALTP
            {  42, 148,   5, 132, 128, 144,  0 }, //  99, Pin:    awg6altp, Site: 2, Res:    Slot34.AWG_6_ALTP
            {  11, 149,   5, 132, 128, 145,  0 }, // 100, Pin:    awg6altn, Site: 1, Res:     Slot6.AWG_6_ALTN
            {  43, 149,   5, 132, 128, 145,  0 }, // 101, Pin:    awg6altn, Site: 2, Res:    Slot34.AWG_6_ALTN
            {  10, 164,   5, 132, 128, 160,  0 }, // 102, Pin:    awg6vcm1, Site: 1, Res:     Slot6.AWG_6_VCM1
            {  42, 164,   5, 132, 128, 160,  0 }, // 103, Pin:    awg6vcm1, Site: 2, Res:    Slot34.AWG_6_VCM1
            {  11, 165,   5, 132, 128, 161,  0 }, // 104, Pin:    awg6vcm2, Site: 1, Res:     Slot6.AWG_6_VCM2
            {  43, 165,   5, 132, 128, 161,  0 }, // 105, Pin:    awg6vcm2, Site: 2, Res:    Slot34.AWG_6_VCM2
            {   5, 180,   5, 132, 128, 176,  0 }, // 106, Pin: awg6vcm_alt, Site: 1, Res:  Slot6.AWG_6_VCM_ALT
            {  21, 180,   5, 132, 128, 176,  0 }, // 107, Pin: awg6vcm_alt, Site: 2, Res: Slot34.AWG_6_VCM_ALT
            {  24, 192,   6, 192, 192, 196,  0 }, // 108, Pin:      awg7ap, Site: 1, Res:       Slot6.AWG_7_AP
            {  88, 192,   6, 192, 192, 196,  0 }, // 109, Pin:      awg7ap, Site: 2, Res:      Slot34.AWG_7_AP
            {  25, 193,   6, 192, 192, 197,  0 }, // 110, Pin:      awg7an, Site: 1, Res:       Slot6.AWG_7_AN
            {  89, 193,   6, 192, 192, 197,  0 }, // 111, Pin:      awg7an, Site: 2, Res:      Slot34.AWG_7_AN
            {  26, 194,   6, 192, 192, 198,  0 }, // 112, Pin:      awg7bp, Site: 1, Res:       Slot6.AWG_7_BP
            {  90, 194,   6, 192, 192, 198,  0 }, // 113, Pin:      awg7bp, Site: 2, Res:      Slot34.AWG_7_BP
            {  27, 195,   6, 192, 192, 199,  0 }, // 114, Pin:      awg7bn, Site: 1, Res:       Slot6.AWG_7_BN
            {  91, 195,   6, 192, 192, 199,  0 }, // 115, Pin:      awg7bn, Site: 2, Res:      Slot34.AWG_7_BN
            {  12, 208,   6, 192, 192, 212,  0 }, // 116, Pin:    awg7altp, Site: 1, Res:     Slot6.AWG_7_ALTP
            {  44, 208,   6, 192, 192, 212,  0 }, // 117, Pin:    awg7altp, Site: 2, Res:    Slot34.AWG_7_ALTP
            {  13, 209,   6, 192, 192, 213,  0 }, // 118, Pin:    awg7altn, Site: 1, Res:     Slot6.AWG_7_ALTN
            {  45, 209,   6, 192, 192, 213,  0 }, // 119, Pin:    awg7altn, Site: 2, Res:    Slot34.AWG_7_ALTN
            {  12, 224,   6, 192, 192, 228,  0 }, // 120, Pin:    awg7vcm1, Site: 1, Res:     Slot6.AWG_7_VCM1
            {  44, 224,   6, 192, 192, 228,  0 }, // 121, Pin:    awg7vcm1, Site: 2, Res:    Slot34.AWG_7_VCM1
            {  13, 225,   6, 192, 192, 229,  0 }, // 122, Pin:    awg7vcm2, Site: 1, Res:     Slot6.AWG_7_VCM2
            {  45, 225,   6, 192, 192, 229,  0 }, // 123, Pin:    awg7vcm2, Site: 2, Res:    Slot34.AWG_7_VCM2
            {   6, 240,   6, 192, 192, 244,  0 }, // 124, Pin: awg7vcm_alt, Site: 1, Res:  Slot6.AWG_7_VCM_ALT
            {  22, 240,   6, 192, 192, 244,  0 }, // 125, Pin: awg7vcm_alt, Site: 2, Res: Slot34.AWG_7_VCM_ALT
            {  28, 196,   7, 196, 192, 192,  0 }, // 126, Pin:      awg8ap, Site: 1, Res:       Slot6.AWG_8_AP
            {  92, 196,   7, 196, 192, 192,  0 }, // 127, Pin:      awg8ap, Site: 2, Res:      Slot34.AWG_8_AP
            {  29, 197,   7, 196, 192, 193,  0 }, // 128, Pin:      awg8an, Site: 1, Res:       Slot6.AWG_8_AN
            {  93, 197,   7, 196, 192, 193,  0 }, // 129, Pin:      awg8an, Site: 2, Res:      Slot34.AWG_8_AN
            {  30, 198,   7, 196, 192, 194,  0 }, // 130, Pin:      awg8bp, Site: 1, Res:       Slot6.AWG_8_BP
            {  94, 198,   7, 196, 192, 194,  0 }, // 131, Pin:      awg8bp, Site: 2, Res:      Slot34.AWG_8_BP
            {  31, 199,   7, 196, 192, 195,  0 }, // 132, Pin:      awg8bn, Site: 1, Res:       Slot6.AWG_8_BN
            {  95, 199,   7, 196, 192, 195,  0 }, // 133, Pin:      awg8bn, Site: 2, Res:      Slot34.AWG_8_BN
            {  14, 212,   7, 196, 192, 208,  0 }, // 134, Pin:    awg8altp, Site: 1, Res:     Slot6.AWG_8_ALTP
            {  46, 212,   7, 196, 192, 208,  0 }, // 135, Pin:    awg8altp, Site: 2, Res:    Slot34.AWG_8_ALTP
            {  15, 213,   7, 196, 192, 209,  0 }, // 136, Pin:    awg8altn, Site: 1, Res:     Slot6.AWG_8_ALTN
            {  47, 213,   7, 196, 192, 209,  0 }, // 137, Pin:    awg8altn, Site: 2, Res:    Slot34.AWG_8_ALTN
            {  14, 228,   7, 196, 192, 224,  0 }, // 138, Pin:    awg8vcm1, Site: 1, Res:     Slot6.AWG_8_VCM1
            {  46, 228,   7, 196, 192, 224,  0 }, // 139, Pin:    awg8vcm1, Site: 2, Res:    Slot34.AWG_8_VCM1
            {  15, 229,   7, 196, 192, 225,  0 }, // 140, Pin:    awg8vcm2, Site: 1, Res:     Slot6.AWG_8_VCM2
            {  47, 229,   7, 196, 192, 225,  0 }, // 141, Pin:    awg8vcm2, Site: 2, Res:    Slot34.AWG_8_VCM2
            {   7, 244,   7, 196, 192, 240,  0 }, // 142, Pin: awg8vcm_alt, Site: 1, Res:  Slot6.AWG_8_VCM_ALT
            {  23, 244,   7, 196, 192, 240,  0 }, // 143, Pin: awg8vcm_alt, Site: 2, Res: Slot34.AWG_8_VCM_ALT
            {   0,   8,   0,   8,   0,  12,  0 }, // 144, Pin:      dig1ap, Site: 1, Res:       Slot6.DIG_1_AP
            {  64,   8,   0,   8,   0,  12,  0 }, // 145, Pin:      dig1ap, Site: 2, Res:      Slot34.DIG_1_AP
            {   1,   9,   0,   8,   0,  13,  0 }, // 146, Pin:      dig1an, Site: 1, Res:       Slot6.DIG_1_AN
            {  65,   9,   0,   8,   0,  13,  0 }, // 147, Pin:      dig1an, Site: 2, Res:      Slot34.DIG_1_AN
            {   2,  10,   0,   8,   0,  14,  0 }, // 148, Pin:      dig1bp, Site: 1, Res:       Slot6.DIG_1_BP
            {  66,  10,   0,   8,   0,  14,  0 }, // 149, Pin:      dig1bp, Site: 2, Res:      Slot34.DIG_1_BP
            {   3,  11,   0,   8,   0,  15,  0 }, // 150, Pin:      dig1bn, Site: 1, Res:       Slot6.DIG_1_BN
            {  67,  11,   0,   8,   0,  15,  0 }, // 151, Pin:      dig1bn, Site: 2, Res:      Slot34.DIG_1_BN
            {   0,  24,   0,   8,   0,  28,  0 }, // 152, Pin:    dig1altp, Site: 1, Res:     Slot6.DIG_1_ALTP
            {  32,  24,   0,   8,   0,  28,  0 }, // 153, Pin:    dig1altp, Site: 2, Res:    Slot34.DIG_1_ALTP
            {   1,  25,   0,   8,   0,  29,  0 }, // 154, Pin:    dig1altn, Site: 1, Res:     Slot6.DIG_1_ALTN
            {  33,  25,   0,   8,   0,  29,  0 }, // 155, Pin:    dig1altn, Site: 2, Res:    Slot34.DIG_1_ALTN
            {   0,  40,   0,   8,   0,  44,  0 }, // 156, Pin:    dig1vcm1, Site: 1, Res:     Slot6.DIG_1_VCM1
            {  32,  40,   0,   8,   0,  44,  0 }, // 157, Pin:    dig1vcm1, Site: 2, Res:    Slot34.DIG_1_VCM1
            {   1,  41,   0,   8,   0,  45,  0 }, // 158, Pin:    dig1vcm2, Site: 1, Res:     Slot6.DIG_1_VCM2
            {  33,  41,   0,   8,   0,  45,  0 }, // 159, Pin:    dig1vcm2, Site: 2, Res:    Slot34.DIG_1_VCM2
            {   0,  56,   0,   8,   0,  60,  0 }, // 160, Pin: dig1vcm_alt, Site: 1, Res:  Slot6.DIG_1_VCM_ALT
            {  16,  56,   0,   8,   0,  60,  0 }, // 161, Pin: dig1vcm_alt, Site: 2, Res: Slot34.DIG_1_VCM_ALT
            {   4,  12,   1,  12,   0,   8,  0 }, // 162, Pin:      dig2ap, Site: 1, Res:       Slot6.DIG_2_AP
            {  68,  12,   1,  12,   0,   8,  0 }, // 163, Pin:      dig2ap, Site: 2, Res:      Slot34.DIG_2_AP
            {   5,  13,   1,  12,   0,   9,  0 }, // 164, Pin:      dig2an, Site: 1, Res:       Slot6.DIG_2_AN
            {  69,  13,   1,  12,   0,   9,  0 }, // 165, Pin:      dig2an, Site: 2, Res:      Slot34.DIG_2_AN
            {   6,  14,   1,  12,   0,  10,  0 }, // 166, Pin:      dig2bp, Site: 1, Res:       Slot6.DIG_2_BP
            {  70,  14,   1,  12,   0,  10,  0 }, // 167, Pin:      dig2bp, Site: 2, Res:      Slot34.DIG_2_BP
            {   7,  15,   1,  12,   0,  11,  0 }, // 168, Pin:      dig2bn, Site: 1, Res:       Slot6.DIG_2_BN
            {  71,  15,   1,  12,   0,  11,  0 }, // 169, Pin:      dig2bn, Site: 2, Res:      Slot34.DIG_2_BN
            {   2,  28,   1,  12,   0,  24,  0 }, // 170, Pin:    dig2altp, Site: 1, Res:     Slot6.DIG_2_ALTP
            {  34,  28,   1,  12,   0,  24,  0 }, // 171, Pin:    dig2altp, Site: 2, Res:    Slot34.DIG_2_ALTP
            {   3,  29,   1,  12,   0,  25,  0 }, // 172, Pin:    dig2altn, Site: 1, Res:     Slot6.DIG_2_ALTN
            {  35,  29,   1,  12,   0,  25,  0 }, // 173, Pin:    dig2altn, Site: 2, Res:    Slot34.DIG_2_ALTN
            {   2,  44,   1,  12,   0,  40,  0 }, // 174, Pin:    dig2vcm1, Site: 1, Res:     Slot6.DIG_2_VCM1
            {  34,  44,   1,  12,   0,  40,  0 }, // 175, Pin:    dig2vcm1, Site: 2, Res:    Slot34.DIG_2_VCM1
            {   3,  45,   1,  12,   0,  41,  0 }, // 176, Pin:    dig2vcm2, Site: 1, Res:     Slot6.DIG_2_VCM2
            {  35,  45,   1,  12,   0,  41,  0 }, // 177, Pin:    dig2vcm2, Site: 2, Res:    Slot34.DIG_2_VCM2
            {   1,  60,   1,  12,   0,  56,  0 }, // 178, Pin: dig2vcm_alt, Site: 1, Res:  Slot6.DIG_2_VCM_ALT
            {  17,  60,   1,  12,   0,  56,  0 }, // 179, Pin: dig2vcm_alt, Site: 2, Res: Slot34.DIG_2_VCM_ALT
            {   8,  72,   2,  72,  64,  76,  0 }, // 180, Pin:      dig3ap, Site: 1, Res:       Slot6.DIG_3_AP
            {  72,  72,   2,  72,  64,  76,  0 }, // 181, Pin:      dig3ap, Site: 2, Res:      Slot34.DIG_3_AP
            {   9,  73,   2,  72,  64,  77,  0 }, // 182, Pin:      dig3an, Site: 1, Res:       Slot6.DIG_3_AN
            {  73,  73,   2,  72,  64,  77,  0 }, // 183, Pin:      dig3an, Site: 2, Res:      Slot34.DIG_3_AN
            {  10,  74,   2,  72,  64,  78,  0 }, // 184, Pin:      dig3bp, Site: 1, Res:       Slot6.DIG_3_BP
            {  74,  74,   2,  72,  64,  78,  0 }, // 185, Pin:      dig3bp, Site: 2, Res:      Slot34.DIG_3_BP
            {  11,  75,   2,  72,  64,  79,  0 }, // 186, Pin:      dig3bn, Site: 1, Res:       Slot6.DIG_3_BN
            {  75,  75,   2,  72,  64,  79,  0 }, // 187, Pin:      dig3bn, Site: 2, Res:      Slot34.DIG_3_BN
            {   4,  88,   2,  72,  64,  92,  0 }, // 188, Pin:    dig3altp, Site: 1, Res:     Slot6.DIG_3_ALTP
            {  36,  88,   2,  72,  64,  92,  0 }, // 189, Pin:    dig3altp, Site: 2, Res:    Slot34.DIG_3_ALTP
            {   5,  89,   2,  72,  64,  93,  0 }, // 190, Pin:    dig3altn, Site: 1, Res:     Slot6.DIG_3_ALTN
            {  37,  89,   2,  72,  64,  93,  0 }, // 191, Pin:    dig3altn, Site: 2, Res:    Slot34.DIG_3_ALTN
            {   4, 104,   2,  72,  64, 108,  0 }, // 192, Pin:    dig3vcm1, Site: 1, Res:     Slot6.DIG_3_VCM1
            {  36, 104,   2,  72,  64, 108,  0 }, // 193, Pin:    dig3vcm1, Site: 2, Res:    Slot34.DIG_3_VCM1
            {   5, 105,   2,  72,  64, 109,  0 }, // 194, Pin:    dig3vcm2, Site: 1, Res:     Slot6.DIG_3_VCM2
            {  37, 105,   2,  72,  64, 109,  0 }, // 195, Pin:    dig3vcm2, Site: 2, Res:    Slot34.DIG_3_VCM2
            {   2, 120,   2,  72,  64, 124,  0 }, // 196, Pin: dig3vcm_alt, Site: 1, Res:  Slot6.DIG_3_VCM_ALT
            {  18, 120,   2,  72,  64, 124,  0 }, // 197, Pin: dig3vcm_alt, Site: 2, Res: Slot34.DIG_3_VCM_ALT
            {  12,  76,   3,  76,  64,  72,  0 }, // 198, Pin:      dig4ap, Site: 1, Res:       Slot6.DIG_4_AP
            {  76,  76,   3,  76,  64,  72,  0 }, // 199, Pin:      dig4ap, Site: 2, Res:      Slot34.DIG_4_AP
            {  13,  77,   3,  76,  64,  73,  0 }, // 200, Pin:      dig4an, Site: 1, Res:       Slot6.DIG_4_AN
            {  77,  77,   3,  76,  64,  73,  0 }, // 201, Pin:      dig4an, Site: 2, Res:      Slot34.DIG_4_AN
            {  14,  78,   3,  76,  64,  74,  0 }, // 202, Pin:      dig4bp, Site: 1, Res:       Slot6.DIG_4_BP
            {  78,  78,   3,  76,  64,  74,  0 }, // 203, Pin:      dig4bp, Site: 2, Res:      Slot34.DIG_4_BP
            {  15,  79,   3,  76,  64,  75,  0 }, // 204, Pin:      dig4bn, Site: 1, Res:       Slot6.DIG_4_BN
            {  79,  79,   3,  76,  64,  75,  0 }, // 205, Pin:      dig4bn, Site: 2, Res:      Slot34.DIG_4_BN
            {   6,  92,   3,  76,  64,  88,  0 }, // 206, Pin:    dig4altp, Site: 1, Res:     Slot6.DIG_4_ALTP
            {  38,  92,   3,  76,  64,  88,  0 }, // 207, Pin:    dig4altp, Site: 2, Res:    Slot34.DIG_4_ALTP
            {   7,  93,   3,  76,  64,  89,  0 }, // 208, Pin:    dig4altn, Site: 1, Res:     Slot6.DIG_4_ALTN
            {  39,  93,   3,  76,  64,  89,  0 }, // 209, Pin:    dig4altn, Site: 2, Res:    Slot34.DIG_4_ALTN
            {   6, 108,   3,  76,  64, 104,  0 }, // 210, Pin:    dig4vcm1, Site: 1, Res:     Slot6.DIG_4_VCM1
            {  38, 108,   3,  76,  64, 104,  0 }, // 211, Pin:    dig4vcm1, Site: 2, Res:    Slot34.DIG_4_VCM1
            {   7, 109,   3,  76,  64, 105,  0 }, // 212, Pin:    dig4vcm2, Site: 1, Res:     Slot6.DIG_4_VCM2
            {  39, 109,   3,  76,  64, 105,  0 }, // 213, Pin:    dig4vcm2, Site: 2, Res:    Slot34.DIG_4_VCM2
            {   3, 124,   3,  76,  64, 120,  0 }, // 214, Pin: dig4vcm_alt, Site: 1, Res:  Slot6.DIG_4_VCM_ALT
            {  19, 124,   3,  76,  64, 120,  0 }, // 215, Pin: dig4vcm_alt, Site: 2, Res: Slot34.DIG_4_VCM_ALT
            {  16, 136,   4, 136, 128, 140,  0 }, // 216, Pin:      dig5ap, Site: 1, Res:       Slot6.DIG_5_AP
            {  80, 136,   4, 136, 128, 140,  0 }, // 217, Pin:      dig5ap, Site: 2, Res:      Slot34.DIG_5_AP
            {  17, 137,   4, 136, 128, 141,  0 }, // 218, Pin:      dig5an, Site: 1, Res:       Slot6.DIG_5_AN
            {  81, 137,   4, 136, 128, 141,  0 }, // 219, Pin:      dig5an, Site: 2, Res:      Slot34.DIG_5_AN
            {  18, 138,   4, 136, 128, 142,  0 }, // 220, Pin:      dig5bp, Site: 1, Res:       Slot6.DIG_5_BP
            {  82, 138,   4, 136, 128, 142,  0 }, // 221, Pin:      dig5bp, Site: 2, Res:      Slot34.DIG_5_BP
            {  19, 139,   4, 136, 128, 143,  0 }, // 222, Pin:      dig5bn, Site: 1, Res:       Slot6.DIG_5_BN
            {  83, 139,   4, 136, 128, 143,  0 }, // 223, Pin:      dig5bn, Site: 2, Res:      Slot34.DIG_5_BN
            {   8, 152,   4, 136, 128, 156,  0 }, // 224, Pin:    dig5altp, Site: 1, Res:     Slot6.DIG_5_ALTP
            {  40, 152,   4, 136, 128, 156,  0 }, // 225, Pin:    dig5altp, Site: 2, Res:    Slot34.DIG_5_ALTP
            {   9, 153,   4, 136, 128, 157,  0 }, // 226, Pin:    dig5altn, Site: 1, Res:     Slot6.DIG_5_ALTN
            {  41, 153,   4, 136, 128, 157,  0 }, // 227, Pin:    dig5altn, Site: 2, Res:    Slot34.DIG_5_ALTN
            {   8, 168,   4, 136, 128, 172,  0 }, // 228, Pin:    dig5vcm1, Site: 1, Res:     Slot6.DIG_5_VCM1
            {  40, 168,   4, 136, 128, 172,  0 }, // 229, Pin:    dig5vcm1, Site: 2, Res:    Slot34.DIG_5_VCM1
            {   9, 169,   4, 136, 128, 173,  0 }, // 230, Pin:    dig5vcm2, Site: 1, Res:     Slot6.DIG_5_VCM2
            {  41, 169,   4, 136, 128, 173,  0 }, // 231, Pin:    dig5vcm2, Site: 2, Res:    Slot34.DIG_5_VCM2
            {   4, 184,   4, 136, 128, 188,  0 }, // 232, Pin: dig5vcm_alt, Site: 1, Res:  Slot6.DIG_5_VCM_ALT
            {  20, 184,   4, 136, 128, 188,  0 }, // 233, Pin: dig5vcm_alt, Site: 2, Res: Slot34.DIG_5_VCM_ALT
            {  20, 140,   5, 140, 128, 136,  0 }, // 234, Pin:      dig6ap, Site: 1, Res:       Slot6.DIG_6_AP
            {  84, 140,   5, 140, 128, 136,  0 }, // 235, Pin:      dig6ap, Site: 2, Res:      Slot34.DIG_6_AP
            {  21, 141,   5, 140, 128, 137,  0 }, // 236, Pin:      dig6an, Site: 1, Res:       Slot6.DIG_6_AN
            {  85, 141,   5, 140, 128, 137,  0 }, // 237, Pin:      dig6an, Site: 2, Res:      Slot34.DIG_6_AN
            {  22, 142,   5, 140, 128, 138,  0 }, // 238, Pin:      dig6bp, Site: 1, Res:       Slot6.DIG_6_BP
            {  86, 142,   5, 140, 128, 138,  0 }, // 239, Pin:      dig6bp, Site: 2, Res:      Slot34.DIG_6_BP
            {  23, 143,   5, 140, 128, 139,  0 }, // 240, Pin:      dig6bn, Site: 1, Res:       Slot6.DIG_6_BN
            {  87, 143,   5, 140, 128, 139,  0 }, // 241, Pin:      dig6bn, Site: 2, Res:      Slot34.DIG_6_BN
            {  10, 156,   5, 140, 128, 152,  0 }, // 242, Pin:    dig6altp, Site: 1, Res:     Slot6.DIG_6_ALTP
            {  42, 156,   5, 140, 128, 152,  0 }, // 243, Pin:    dig6altp, Site: 2, Res:    Slot34.DIG_6_ALTP
            {  11, 157,   5, 140, 128, 153,  0 }, // 244, Pin:    dig6altn, Site: 1, Res:     Slot6.DIG_6_ALTN
            {  43, 157,   5, 140, 128, 153,  0 }, // 245, Pin:    dig6altn, Site: 2, Res:    Slot34.DIG_6_ALTN
            {  10, 172,   5, 140, 128, 168,  0 }, // 246, Pin:    dig6vcm1, Site: 1, Res:     Slot6.DIG_6_VCM1
            {  42, 172,   5, 140, 128, 168,  0 }, // 247, Pin:    dig6vcm1, Site: 2, Res:    Slot34.DIG_6_VCM1
            {  11, 173,   5, 140, 128, 169,  0 }, // 248, Pin:    dig6vcm2, Site: 1, Res:     Slot6.DIG_6_VCM2
            {  43, 173,   5, 140, 128, 169,  0 }, // 249, Pin:    dig6vcm2, Site: 2, Res:    Slot34.DIG_6_VCM2
            {   5, 188,   5, 140, 128, 184,  0 }, // 250, Pin: dig6vcm_alt, Site: 1, Res:  Slot6.DIG_6_VCM_ALT
            {  21, 188,   5, 140, 128, 184,  0 }, // 251, Pin: dig6vcm_alt, Site: 2, Res: Slot34.DIG_6_VCM_ALT
            {  24, 200,   6, 200, 192, 204,  0 }, // 252, Pin:      dig7ap, Site: 1, Res:       Slot6.DIG_7_AP
            {  88, 200,   6, 200, 192, 204,  0 }, // 253, Pin:      dig7ap, Site: 2, Res:      Slot34.DIG_7_AP
            {  25, 201,   6, 200, 192, 205,  0 }, // 254, Pin:      dig7an, Site: 1, Res:       Slot6.DIG_7_AN
            {  89, 201,   6, 200, 192, 205,  0 }, // 255, Pin:      dig7an, Site: 2, Res:      Slot34.DIG_7_AN
            {  26, 202,   6, 200, 192, 206,  0 }, // 256, Pin:      dig7bp, Site: 1, Res:       Slot6.DIG_7_BP
            {  90, 202,   6, 200, 192, 206,  0 }, // 257, Pin:      dig7bp, Site: 2, Res:      Slot34.DIG_7_BP
            {  27, 203,   6, 200, 192, 207,  0 }, // 258, Pin:      dig7bn, Site: 1, Res:       Slot6.DIG_7_BN
            {  91, 203,   6, 200, 192, 207,  0 }, // 259, Pin:      dig7bn, Site: 2, Res:      Slot34.DIG_7_BN
            {  12, 216,   6, 200, 192, 220,  0 }, // 260, Pin:    dig7altp, Site: 1, Res:     Slot6.DIG_7_ALTP
            {  44, 216,   6, 200, 192, 220,  0 }, // 261, Pin:    dig7altp, Site: 2, Res:    Slot34.DIG_7_ALTP
            {  13, 217,   6, 200, 192, 221,  0 }, // 262, Pin:    dig7altn, Site: 1, Res:     Slot6.DIG_7_ALTN
            {  45, 217,   6, 200, 192, 221,  0 }, // 263, Pin:    dig7altn, Site: 2, Res:    Slot34.DIG_7_ALTN
            {  12, 232,   6, 200, 192, 236,  0 }, // 264, Pin:    dig7vcm1, Site: 1, Res:     Slot6.DIG_7_VCM1
            {  44, 232,   6, 200, 192, 236,  0 }, // 265, Pin:    dig7vcm1, Site: 2, Res:    Slot34.DIG_7_VCM1
            {  13, 233,   6, 200, 192, 237,  0 }, // 266, Pin:    dig7vcm2, Site: 1, Res:     Slot6.DIG_7_VCM2
            {  45, 233,   6, 200, 192, 237,  0 }, // 267, Pin:    dig7vcm2, Site: 2, Res:    Slot34.DIG_7_VCM2
            {   6, 248,   6, 200, 192, 252,  0 }, // 268, Pin: dig7vcm_alt, Site: 1, Res:  Slot6.DIG_7_VCM_ALT
            {  22, 248,   6, 200, 192, 252,  0 }, // 269, Pin: dig7vcm_alt, Site: 2, Res: Slot34.DIG_7_VCM_ALT
            {  28, 204,   7, 204, 192, 200,  0 }, // 270, Pin:      dig8ap, Site: 1, Res:       Slot6.DIG_8_AP
            {  92, 204,   7, 204, 192, 200,  0 }, // 271, Pin:      dig8ap, Site: 2, Res:      Slot34.DIG_8_AP
            {  29, 205,   7, 204, 192, 201,  0 }, // 272, Pin:      dig8an, Site: 1, Res:       Slot6.DIG_8_AN
            {  93, 205,   7, 204, 192, 201,  0 }, // 273, Pin:      dig8an, Site: 2, Res:      Slot34.DIG_8_AN
            {  30, 206,   7, 204, 192, 202,  0 }, // 274, Pin:      dig8bp, Site: 1, Res:       Slot6.DIG_8_BP
            {  94, 206,   7, 204, 192, 202,  0 }, // 275, Pin:      dig8bp, Site: 2, Res:      Slot34.DIG_8_BP
            {  31, 207,   7, 204, 192, 203,  0 }, // 276, Pin:      dig8bn, Site: 1, Res:       Slot6.DIG_8_BN
            {  95, 207,   7, 204, 192, 203,  0 }, // 277, Pin:      dig8bn, Site: 2, Res:      Slot34.DIG_8_BN
            {  14, 220,   7, 204, 192, 216,  0 }, // 278, Pin:    dig8altp, Site: 1, Res:     Slot6.DIG_8_ALTP
            {  46, 220,   7, 204, 192, 216,  0 }, // 279, Pin:    dig8altp, Site: 2, Res:    Slot34.DIG_8_ALTP
            {  15, 221,   7, 204, 192, 217,  0 }, // 280, Pin:    dig8altn, Site: 1, Res:     Slot6.DIG_8_ALTN
            {  47, 221,   7, 204, 192, 217,  0 }, // 281, Pin:    dig8altn, Site: 2, Res:    Slot34.DIG_8_ALTN
            {  14, 236,   7, 204, 192, 232,  0 }, // 282, Pin:    dig8vcm1, Site: 1, Res:     Slot6.DIG_8_VCM1
            {  46, 236,   7, 204, 192, 232,  0 }, // 283, Pin:    dig8vcm1, Site: 2, Res:    Slot34.DIG_8_VCM1
            {  15, 237,   7, 204, 192, 233,  0 }, // 284, Pin:    dig8vcm2, Site: 1, Res:     Slot6.DIG_8_VCM2
            {  47, 237,   7, 204, 192, 233,  0 }, // 285, Pin:    dig8vcm2, Site: 2, Res:    Slot34.DIG_8_VCM2
            {   7, 252,   7, 204, 192, 248,  0 }, // 286, Pin: dig8vcm_alt, Site: 1, Res:  Slot6.DIG_8_VCM_ALT
            {  23, 252,   7, 204, 192, 248,  0 }, // 287, Pin: dig8vcm_alt, Site: 2, Res: Slot34.DIG_8_VCM_ALT
        };

        int idx(0);
        for (utl_IPinMLIter pinItr = iTestPins.Begin(); !pinItr.End(); ++pinItr, ++idx) {
            const utl_PinSRec &sRec = *pinItr;
            const Core::ResourceItem &rsrcItem = sRec.GetTesterBusResourceItem();
            const Core::ResourceItem &ch1stRsrcItem = PrismConfigSupport::getChannelFirstRsrcItem(rsrcItem);
            const Core::ResourceItem &seg1stRsrcItem = PrismConfigSupport::getSegmentFirstRsrcItem(rsrcItem);
            const Core::ResourceItem &chPairRsrcItem = PrismConfigSupport::getPairChannelRsrcItem(rsrcItem);
            const Core::ResourceItem &slot1stRsrcItem = PrismConfigSupport::getSlotFirstRsrcItem(rsrcItem);
            int baseRsrcNum = rsrcItem.getInstrInfo().getBaseRsrc();

            int const instance(sRec.GetInstance());
            int rsrcNum = rsrcItem.getRsrcNum() - baseRsrcNum;
            int dspRelId = PrismConfigSupport::getDspRelChannelId(rsrcItem);
            int ch1RsrcNum = ch1stRsrcItem.getRsrcNum() - baseRsrcNum;
            int seg1RsrcNum = seg1stRsrcItem.getRsrcNum() - baseRsrcNum;
            int chPairRsrcNum = chPairRsrcItem.getRsrcNum() - baseRsrcNum;
            int slot1RsrcNum = slot1stRsrcItem.getRsrcNum() - baseRsrcNum;

            if (isDebug()) std::cout << "            idx: " << idx << ", instance: " << instance << ", rsrcNum: " << rsrcNum << ", dspRelId: " << dspRelId << ", ch1RsrcNum: " << ch1RsrcNum << ", seg1RsrcNum: " << seg1RsrcNum << ", chPairRsrcNum: " << chPairRsrcNum << ", slot1RsrcNum: " << slot1RsrcNum << std::endl;
            CHECK_EQUAL(expectArray[idx].instance, instance);
            CHECK_EQUAL(expectArray[idx].rsrcNum, rsrcNum);
            CHECK_EQUAL(expectArray[idx].dspRelId, dspRelId);
            CHECK_EQUAL(expectArray[idx].ch1RsrcNum, ch1RsrcNum);
            CHECK_EQUAL(expectArray[idx].seg1RsrcNum, seg1RsrcNum);
            CHECK_EQUAL(expectArray[idx].chPairRsrcNum, chPairRsrcNum);
            CHECK_EQUAL(expectArray[idx].slot1RsrcNum, slot1RsrcNum);
        }
    }

    // Case #6: Random AWG and DIG Channel pins
    std::cout << "    Case #6: Random AWG and DIG Channel pins" << std::endl;
    {
        PinML TestPins(awg2bp+awg7ap+awg8bn+dig2vcm_alt+dig8bn);
        utl_IPinML iTestPins = UTL_GetInternalPinML(TestPins);
        if (isDebug()) std::cout << "        TestPins: " << TestPins << std::endl;

        TestStruct expectArray[] = {
            //instance - Unison instance number (utl_PinSRec::GetInstance())
            //    rsrcNum - Tester bus resource number (relative on the instrument)
            //         dspRelId - Relative DspId (PrismConfigSupport::getDspRelChannelId(rsrcItem))
            //              ch1RsrcNum - Tester bus channel group first resource number (PrismConfigSupport::getChannelFirstRsrcItem(rsrcItem))
            //                   seg1RsrcNum - Tester bus channel group segment first resource number (PrismConfigSupport::getSegmentFirstRsrcItem(rsrcItem))
            //                        chPairRsrcNum - Tester bus channel pair resource number (PrismConfigSupport::getPairChannelRsrcItem(rsrcItem))
            //                             slot1RsrcNum - Tester bus group slot first resource number (PrismConfigSupport::getSlotFirstRsrcItem(rsrcItem))
            {   6,   6,   1,   4,   0,   2,   0 }, //   0, Pin:      awg2bp, Site: 1, Res:       Slot6.AWG_2_BP
            {  70,   6,   1,   4,   0,   2,   0 }, //   1, Pin:      awg2bp, Site: 2, Res:      Slot34.AWG_2_BP
            {  24, 192,   6, 192, 192, 196,   0 }, //   2, Pin:      awg7ap, Site: 1, Res:       Slot6.AWG_7_AP
            {  88, 192,   6, 192, 192, 196,   0 }, //   3, Pin:      awg7ap, Site: 2, Res:      Slot34.AWG_7_AP
            {  31, 199,   7, 196, 192, 195,   0 }, //   4, Pin:      awg8bn, Site: 1, Res:       Slot6.AWG_8_BN
            {  95, 199,   7, 196, 192, 195,   0 }, //   5, Pin:      awg8bn, Site: 2, Res:      Slot34.AWG_8_BN
            {   1,  60,   1,  12,   0,  56,   0 }, //   6, Pin: dig2vcm_alt, Site: 1, Res:  Slot6.DIG_2_VCM_ALT
            {  17,  60,   1,  12,   0,  56,   0 }, //   7, Pin: dig2vcm_alt, Site: 2, Res: Slot34.DIG_2_VCM_ALT
            {  31, 207,   7, 204, 192, 203,   0 }, //   8, Pin:      dig8bn, Site: 1, Res:       Slot6.DIG_8_BN
            {  95, 207,   7, 204, 192, 203,   0 }, //   9, Pin:      dig8bn, Site: 2, Res:      Slot34.DIG_8_BN
        };

        int idx(0);
        for (utl_IPinMLIter pinItr = iTestPins.Begin(); !pinItr.End(); ++pinItr, ++idx) {
            const utl_PinSRec &sRec = *pinItr;
            const Core::ResourceItem &rsrcItem = sRec.GetTesterBusResourceItem();
            const Core::ResourceItem &ch1stRsrcItem = PrismConfigSupport::getChannelFirstRsrcItem(rsrcItem);
            const Core::ResourceItem &seg1stRsrcItem = PrismConfigSupport::getSegmentFirstRsrcItem(rsrcItem);
            const Core::ResourceItem &chPairRsrcItem = PrismConfigSupport::getPairChannelRsrcItem(rsrcItem);
            const Core::ResourceItem &slot1stRsrcItem = PrismConfigSupport::getSlotFirstRsrcItem(rsrcItem);
            int baseRsrcNum = rsrcItem.getInstrInfo().getBaseRsrc();

            int const instance(sRec.GetInstance());
            int rsrcNum = rsrcItem.getRsrcNum() - baseRsrcNum;
            int dspRelId = PrismConfigSupport::getDspRelChannelId(rsrcItem);
            int ch1RsrcNum = ch1stRsrcItem.getRsrcNum() - baseRsrcNum;
            int seg1RsrcNum = seg1stRsrcItem.getRsrcNum() - baseRsrcNum;
            int chPairRsrcNum = chPairRsrcItem.getRsrcNum() - baseRsrcNum;
            int slot1RsrcNum = slot1stRsrcItem.getRsrcNum() - baseRsrcNum;

            if (isDebug()) std::cout << "            idx: " << idx << ", instance: " << instance << ", rsrcNum: " << rsrcNum << ", dspRelId: " << dspRelId << ", ch1RsrcNum: " << ch1RsrcNum << ", seg1RsrcNum: " << seg1RsrcNum << ", chPairRsrcNum: " << chPairRsrcNum << ", slot1RsrcNum: " << slot1RsrcNum << std::endl;
            CHECK_EQUAL(expectArray[idx].instance, instance);
            CHECK_EQUAL(expectArray[idx].rsrcNum, rsrcNum);
            CHECK_EQUAL(expectArray[idx].dspRelId, dspRelId);
            CHECK_EQUAL(expectArray[idx].ch1RsrcNum, ch1RsrcNum);
            CHECK_EQUAL(expectArray[idx].seg1RsrcNum, seg1RsrcNum);
            CHECK_EQUAL(expectArray[idx].chPairRsrcNum, chPairRsrcNum);
            CHECK_EQUAL(expectArray[idx].slot1RsrcNum, slot1RsrcNum);
        }
    }

    // Case #7: Validate handling of invalid resource item
    std::cout << "    Case #7: Validate handling of invalid resource item" << std::endl;
    {
        Core::ResourceItem &rsrcItem = Core::ResourceManager::Reference().getNullResourceItem();
        if (isDebug()) std::cout << "        rsrcItem: " << rsrcItem << std::endl;

        const Core::ResourceItem &ch1stRsrcItem = PrismConfigSupport::getChannelFirstRsrcItem(rsrcItem);
        const Core::ResourceItem &seg1stRsrcItem = PrismConfigSupport::getSegmentFirstRsrcItem(rsrcItem);
        const Core::ResourceItem &chPairRsrcItem = PrismConfigSupport::getPairChannelRsrcItem(rsrcItem);
        const Core::ResourceItem &slot1stRsrcItem = PrismConfigSupport::getSlotFirstRsrcItem(rsrcItem);
        int dspRelId = PrismConfigSupport::getDspRelChannelId(rsrcItem);
        int rsrcNum = rsrcItem.getRsrcNum();
        int instance = -1;
        int ch1RsrcNum = -1;
        int seg1RsrcNum = -1;
        int chPairRsrcNum = -1;
        int slot1RsrcNum = -1;

        TestStruct expectArray[] = {
            //instance - Unison instance number (utl_PinSRec::GetInstance())
            //    rsrcNum - Tester bus resource number (relative on the instrument)
            //         dspRelId - Relative DspId (PrismConfigSupport::getDspRelChannelId(rsrcItem))
            //              ch1RsrcNum - Tester bus channel group first resource number (PrismConfigSupport::getChannelFirstRsrcItem(rsrcItem))
            //                   seg1RsrcNum - Tester bus channel group segment first resource number (PrismConfigSupport::getSegmentFirstRsrcItem(rsrcItem))
            //                        chPairRsrcNum - Tester bus channel pair resource number (PrismConfigSupport::getPairChannelRsrcItem(rsrcItem))
            //                             slot1RsrcNum - Tester bus group slot first resource number (PrismConfigSupport::getSlotFirstRsrcItem(rsrcItem))
            {  -1,  -1,  -1,  -1,  -1,  -1,  -1 }, //   0, Pin: NullResourceItem
        };

        int idx(0);
        if (isDebug()) std::cout << "            idx: " << idx << ", instance: " << instance << ", rsrcNum: " << rsrcNum << ", dspRelId: " << dspRelId << ", ch1RsrcNum: " << ch1RsrcNum << ", seg1RsrcNum: " << seg1RsrcNum << ", chPairRsrcNum: " << chPairRsrcNum << ", slot1RsrcNum: " << slot1RsrcNum << std::endl;
        CHECK_EQUAL(expectArray[idx].instance, instance);
        CHECK_EQUAL(expectArray[idx].rsrcNum, rsrcNum);
        CHECK_EQUAL(expectArray[idx].dspRelId, dspRelId);
        CHECK_EQUAL(expectArray[idx].ch1RsrcNum, ch1RsrcNum);
        CHECK_EQUAL(expectArray[idx].seg1RsrcNum, seg1RsrcNum);
        CHECK_EQUAL(expectArray[idx].chPairRsrcNum, chPairRsrcNum);
        CHECK_EQUAL(expectArray[idx].slot1RsrcNum, slot1RsrcNum);
    }
} // TEST(PrismConfigSupport_Test)
#endif // PRISM_CONFIG_SUPPORT_TEST

// ---------------------------------------------------------------------------

#ifdef PRISM_DSP_CHANNEL_GROUP_ITERATOR_TEST
TEST(PRISM_DspChannelGroupIter_Test)
{
    PrintTestName();

    // Case #1: Awg pins only
    std::cout << "    Case #1: Awg pins only" << std::endl;
    {
        PinML TestPins(awg1ap+awg1an+awg1bp+awg1bn+awg2ap+awg2an+awg4ap+awg5an+awg5bp+awg5bn+awg6bp+awg6bn+awg8ap+awg8an+awg8bp+awg8bn);
        utl_IPinML iTestPins = UTL_GetInternalPinML(TestPins);
        if (isDebug()) std::cout << "        TestPins: " << TestPins << std::endl;

        ChIterTestStruct expectArray[] = {
            // Slot#        AP   AN   BP   BN     GrpRsrc    APRsrc     Unused       Idx
            { "Slot6",  "    0,   1,   2,   3",     "0-3",      "0",        "" },  //  0, s1 - awg1ap+awg1an+awg1bp+awg1bn
            { "Slot6",  "    4,   5          ",     "4-7",      "4",        "" },  //  1, s1 - awg2ap+awg2an
            { "Slot6",  "   68               ",   "68-71",     "68",        "" },  //  2, s1 - awg4ap
            { "Slot6",  "       129, 130, 131", "128-131",    "128",        "" },  //  3, s1 -        awg5an+awg5bp+awg5bn
            { "Slot6",  "            134, 135", "132-135",    "132",        "" },  //  4, s1 -               awg6bp+awg6bn
            { "Slot6",  "  196, 197, 198, 199", "196-199",    "196",        "" },  //  5, s1 - awg8ap+awg8an+awg8bp+awg8bn
            { "Slot34", "    0,   1,   2,   3",     "0-3",      "0",        "" },  //  6, s2 - awg1ap+awg1an+awg1bp+awg1bn
            { "Slot34", "    4,   5          ",     "4-7",      "4",        "" },  //  7, s2 - awg2ap+awg2an
            { "Slot34", "   68               ",   "68-71",     "68",        "" },  //  8, s2 - awg4ap
            { "Slot34", "       129, 130, 131", "128-131",    "128",        "" },  //  9, s2 -        awg5an+awg5bp+awg5bn
            { "Slot34", "            134, 135", "132-135",    "132",        "" },  // 10, s2 -               awg6bp+awg6bn
            { "Slot34", "  196, 197, 198, 199", "196-199",    "196",        "" },  // 11, s2 - awg8ap+awg8an+awg8bp+awg8bn
            {       "",                     "",        "",       "",        "" }   // 12, NullResourceItem (at the end of the loop)
        };

        int idx(0);
        for (DspChannelGroupIter chItr(iTestPins.GetFilteredTesterBusResource()); idx < (sizeof(expectArray) / sizeof(ChIterTestStruct)); ++chItr, ++idx) {
            Core::Resource slotRsrc(expectArray[idx].slot);
            int slotRsrcOffset = slotRsrc.getFirstResourceItem().getRsrcNum();

            Core::Resource chRsrcs(*chItr);
            Cosmos::BitMask chRsrcsBitMask(chRsrcs.constructMask()); chRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "        idx: " << idx << ", Channel resources: " << chRsrcs << ", Slot relative chRsrcsBitMask: " << chRsrcsBitMask << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chRes), chRsrcsBitMask);

            Core::Resource chGrpRsrcs;
            chItr.getGroupRsrc(chGrpRsrcs);
            Cosmos::BitMask chGrpRsrcsBitMask(chGrpRsrcs.constructMask()); chGrpRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "            Channel group resources: " << chGrpRsrcs << ", Slot relative chGrpRsrcsBitMask: " << chGrpRsrcsBitMask  << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chGrpRes), chGrpRsrcsBitMask);

            const Core::ResourceItem &APRsrcItem = chItr.getAPResourceItem();
            Cosmos::BitMask chAPRsrcBitMask(Core::Resource(APRsrcItem).constructMask()); chAPRsrcBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "            Channel group AP resources: " << APRsrcItem << ", Slot relative chAPRsrcBitMask: " << chAPRsrcBitMask  << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chGrp1Res), chAPRsrcBitMask);
        }
        CHECK_EQUAL((sizeof(expectArray) / sizeof(ChIterTestStruct)), idx);
    }

    // Case #2: Dig pins only
    std::cout << "    Case #2: Dig pins only" << std::endl;
    {
        PinML TestPins(dig1ap+dig1an+dig1bp+dig1bn+dig2ap+dig2an+dig4ap+dig5an+dig5bp+dig5bn+dig6bp+dig6bn+dig8ap+dig8an+dig8bp+dig8bn);
        utl_IPinML iTestPins = UTL_GetInternalPinML(TestPins);
        if (isDebug()) std::cout << "        TestPins: " << TestPins << std::endl;

        ChIterTestStruct expectArray[] = {
            // Slot#        AP   AN   BP   BN     GrpRsrc   APRsrc     Unused       Idx
            { "Slot6",  "    8,   9,  10,  11",    "8-11",      "8",        "" },  //  0, s1 - dig1ap+dig1an+dig1bp+dig1bn
            { "Slot6",  "   12,  13          ",   "12-15",     "12",        "" },  //  1, s1 - dig2ap+dig2an
            { "Slot6",  "   76               ",   "76-79",     "76",        "" },  //  2, s1 - dig4ap
            { "Slot6",  "       137, 138, 139", "136-139",    "136",        "" },  //  3, s1 -        dig5an+dig5bp+dig5bn
            { "Slot6",  "            142, 143", "140-143",    "140",        "" },  //  4, s1 -               dig6bp+dig6bn
            { "Slot6",  "  204, 205, 206, 207", "204-207",    "204",        "" },  //  5, s1 - dig8ap+dig8an+dig8bp+dig8bn
            { "Slot34", "    8,   9,  10,  11",    "8-11",      "8",        "" },  //  6, s2 - dig1ap+dig1an+dig1bp+dig1bn
            { "Slot34", "   12,  13          ",   "12-15",     "12",        "" },  //  7, s2 - dig2ap+dig2an
            { "Slot34", "   76               ",   "76-79",     "76",        "" },  //  8, s2 - dig4ap
            { "Slot34", "       137, 138, 139", "136-139",    "136",        "" },  //  9, s2 -        dig5an+dig5bp+dig5bn
            { "Slot34", "            142, 143", "140-143",    "140",        "" },  // 10, s2 -               dig6bp+dig6bn
            { "Slot34", "  204, 205, 206, 207", "204-207",    "204",        "" },  // 11, s2 - dig8ap+dig8an+dig8bp+dig8bn
            {       "",                     "",        "",       "",        "" }   // 12, NullResourceItem (at the end of the loop)
        };

        int idx(0);
        for (DspChannelGroupIter chItr(iTestPins.GetFilteredTesterBusResource()); idx < (sizeof(expectArray) / sizeof(ChIterTestStruct)); ++chItr, ++idx) {
            Core::Resource slotRsrc(expectArray[idx].slot);
            int slotRsrcOffset = slotRsrc.getFirstResourceItem().getRsrcNum();

            Core::Resource chRsrcs(*chItr);
            Cosmos::BitMask chRsrcsBitMask(chRsrcs.constructMask()); chRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "        idx: " << idx << ", Channel resources: " << chRsrcs << ", Slot relative chRsrcsBitMask: " << chRsrcsBitMask << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chRes), chRsrcsBitMask);

            Core::Resource chGrpRsrcs;
            chItr.getGroupRsrc(chGrpRsrcs);
            Cosmos::BitMask chGrpRsrcsBitMask(chGrpRsrcs.constructMask()); chGrpRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "            Channel group resources: " << chGrpRsrcs << ", Slot relative chGrpRsrcsBitMask: " << chGrpRsrcsBitMask  << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chGrpRes), chGrpRsrcsBitMask);

            const Core::ResourceItem &APRsrcItem = chItr.getAPResourceItem();
            Cosmos::BitMask chAPRsrcBitMask(Core::Resource(APRsrcItem).constructMask()); chAPRsrcBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "            Channel group AP resources: " << APRsrcItem << ", Slot relative chAPRsrcBitMask: " << chAPRsrcBitMask  << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chGrp1Res), chAPRsrcBitMask);
        }
        CHECK_EQUAL((sizeof(expectArray) / sizeof(ChIterTestStruct)), idx);
    }

    // Case #3: Awg+AwgAlt pins
    std::cout << "    Case #3: Awg+AwgAlt pins" << std::endl;
    {
        PinML TestPins(awg1ap+awg2altp+awg3an+awg4altn+awg5bp+awg5altp+awg7bn+awg8altp);
        utl_IPinML iTestPins = UTL_GetInternalPinML(TestPins);
        if (isDebug()) std::cout << "        TestPins: " << TestPins << std::endl;

        ChIterTestStruct expectArray[] = {
            // Slot#        AP   AN   BP   BN     GrpRsrc    APRsrc     Unused       Idx
            { "Slot6",  "    0               ",     "0-3",      "0",        "" },  //  0, s1 - awg1ap
            { "Slot6",  "       65           ",   "64-67",     "64",        "" },  //  1, s1 -        awg3an
            { "Slot6",  "            130     ", "128-131",    "128",        "" },  //  2, s1 -               awg5bp
            { "Slot6",  "                 195", "192-195",    "192",        "" },  //  3, s1 -                      awg7bn
            { "Slot34", "    0               ",     "0-3",      "0",        "" },  //  4, s2 - awg1ap
            { "Slot34", "       65           ",   "64-67",     "64",        "" },  //  5, s2 -        awg3an
            { "Slot34", "            130     ", "128-131",    "128",        "" },  //  6, s2 -               awg5bp
            { "Slot34", "                 195", "192-195",    "192",        "" },  //  7, s2 -                      awg7bn
            {       "",                     "",        "",       "",        "" }   //  8, NullResourceItem (at the end of the loop)
        };

        int idx(0);
        for (DspChannelGroupIter chItr(iTestPins.GetFilteredTesterBusResource()); idx < (sizeof(expectArray) / sizeof(ChIterTestStruct)); ++chItr, ++idx) {
            Core::Resource slotRsrc(expectArray[idx].slot);
            int slotRsrcOffset = slotRsrc.getFirstResourceItem().getRsrcNum();

            Core::Resource chRsrcs(*chItr);
            Cosmos::BitMask chRsrcsBitMask(chRsrcs.constructMask()); chRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "        idx: " << idx << ", Channel resources: " << chRsrcs << ", Slot relative chRsrcsBitMask: " << chRsrcsBitMask << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chRes), chRsrcsBitMask);

            Core::Resource chGrpRsrcs;
            chItr.getGroupRsrc(chGrpRsrcs);
            Cosmos::BitMask chGrpRsrcsBitMask(chGrpRsrcs.constructMask()); chGrpRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "            Channel group resources: " << chGrpRsrcs << ", Slot relative chGrpRsrcsBitMask: " << chGrpRsrcsBitMask  << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chGrpRes), chGrpRsrcsBitMask);

            const Core::ResourceItem &APRsrcItem = chItr.getAPResourceItem();
            Cosmos::BitMask chAPRsrcBitMask(Core::Resource(APRsrcItem).constructMask()); chAPRsrcBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "            Channel group AP resources: " << APRsrcItem << ", Slot relative chAPRsrcBitMask: " << chAPRsrcBitMask  << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chGrp1Res), chAPRsrcBitMask);
        }
        CHECK_EQUAL((sizeof(expectArray) / sizeof(ChIterTestStruct)), idx);
    }

    // Case #4: Dig+DigAlt pins
    std::cout << "    Case #4: Dig+DigAlt pins" << std::endl;
    {
        PinML TestPins(dig1ap+dig2altp+dig3an+dig4altn+dig5bp+dig5altp+dig7bn+dig8altp);
        utl_IPinML iTestPins = UTL_GetInternalPinML(TestPins);
        if (isDebug()) std::cout << "        TestPins: " << TestPins << std::endl;

        ChIterTestStruct expectArray[] = {
            // Slot#        AP   AN   BP   BN     GrpRsrc    APRsrc     Unused       Idx
            { "Slot6",  "    8               ",    "8-11",      "8",        "" },  //  0, s1 - dig1ap
            { "Slot6",  "        73          ",   "72-75",     "72",        "" },  //  1, s1 -        dig3an
            { "Slot6",  "            138     ", "136-139",    "136",        "" },  //  2, s1 -               dig5bp
            { "Slot6",  "                 203", "200-203",    "200",        "" },  //  3, s1 -                      dig7bn
            { "Slot34", "    8               ",    "8-11",      "8",        "" },  //  4, s2 - dig1ap
            { "Slot34", "       73           ",   "72-75",     "72",        "" },  //  5, s2 -        dig3an
            { "Slot34", "            138     ", "136-139",    "136",        "" },  //  6, s2 -               dig5bp
            { "Slot34", "                 203", "200-203",    "200",        "" },  //  7, s2 -                      dig7bn
            {       "",                     "",        "",       "",        "" }   //  8, NullResourceItem (at the end of the loop)
        };

        int idx(0);
        for (DspChannelGroupIter chItr(iTestPins.GetFilteredTesterBusResource()); idx < (sizeof(expectArray) / sizeof(ChIterTestStruct)); ++chItr, ++idx) {
            Core::Resource slotRsrc(expectArray[idx].slot);
            int slotRsrcOffset = slotRsrc.getFirstResourceItem().getRsrcNum();

            Core::Resource chRsrcs(*chItr);
            Cosmos::BitMask chRsrcsBitMask(chRsrcs.constructMask()); chRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "        idx: " << idx << ", Channel resources: " << chRsrcs << ", Slot relative chRsrcsBitMask: " << chRsrcsBitMask << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chRes), chRsrcsBitMask);

            Core::Resource chGrpRsrcs;
            chItr.getGroupRsrc(chGrpRsrcs);
            Cosmos::BitMask chGrpRsrcsBitMask(chGrpRsrcs.constructMask()); chGrpRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "            Channel group resources: " << chGrpRsrcs << ", Slot relative chGrpRsrcsBitMask: " << chGrpRsrcsBitMask  << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chGrpRes), chGrpRsrcsBitMask);

            const Core::ResourceItem &APRsrcItem = chItr.getAPResourceItem();
            Cosmos::BitMask chAPRsrcBitMask(Core::Resource(APRsrcItem).constructMask()); chAPRsrcBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "            Channel group AP resources: " << APRsrcItem << ", Slot relative chAPRsrcBitMask: " << chAPRsrcBitMask  << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chGrp1Res), chAPRsrcBitMask);
        }
        CHECK_EQUAL((sizeof(expectArray) / sizeof(ChIterTestStruct)), idx);
    }

    // Case #5: Awg+AwgAlt+AwgVcm+AwgVcmAlt+Dig+DigAlt+DigVcm+DigVcmAlt pins
    std::cout << "    Case #5: Awg+AwgAlt+AwgVcm+AwgVcmAlt+Dig+DigAlt+DigVcm+DigVcmAlt pins" << std::endl;
    {
        PinML TestPins(awg1ap+awg2altp+awg3vcm1+awg4vcm_alt+dig5ap+dig6altp+dig7vcm1+dig8vcm_alt+
                       dig1ap+dig2altp+dig3vcm1+dig4vcm_alt+awg5ap+awg6altp+awg7vcm1+awg8vcm_alt);
        utl_IPinML iTestPins = UTL_GetInternalPinML(TestPins);
        if (isDebug()) std::cout << "        TestPins: " << TestPins << std::endl;

        ChIterTestStruct expectArray[] = {
            // Slot#        AP   AN   BP   BN     GrpRsrc    APRsrc      Unused       Idx
            { "Slot6",  "    0               ",     "0-3",       "0",        "" },  //  0, s1 - awg1ap
            { "Slot6",  "    8               ",    "8-11",       "8",        "" },  //  1, s1 - dig1ap
            { "Slot6",  "  128               ", "128-131",     "128",        "" },  //  2, s1 - awg5ap
            { "Slot6",  "  136               ", "136-139",     "136",        "" },  //  3, s1 - dig5ap
            { "Slot34", "    0               ",     "0-3",       "0",        "" },  //  4, s1 - awg1ap
            { "Slot34", "    8               ",    "8-11",       "8",        "" },  //  5, s1 - dig1ap
            { "Slot34", "  128               ", "128-131",     "128",        "" },  //  6, s1 - awg5ap
            { "Slot34", "  136               ", "136-139",     "136",        "" },  //  7, s1 - dig5ap
            {       "",                     "",        "",        "",        "" }   //  8, NullResourceItem (at the end of the loop)
        };

        int idx(0);
        for (DspChannelGroupIter chItr(iTestPins.GetFilteredTesterBusResource()); idx < (sizeof(expectArray) / sizeof(ChIterTestStruct)); ++chItr, ++idx) {
            Core::Resource slotRsrc(expectArray[idx].slot);
            int slotRsrcOffset = slotRsrc.getFirstResourceItem().getRsrcNum();

            Core::Resource chRsrcs(*chItr);
            Cosmos::BitMask chRsrcsBitMask(chRsrcs.constructMask()); chRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "        idx: " << idx << ", Channel resources: " << chRsrcs << ", Slot relative chRsrcsBitMask: " << chRsrcsBitMask << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chRes), chRsrcsBitMask);

            Core::Resource chGrpRsrcs;
            chItr.getGroupRsrc(chGrpRsrcs);
            Cosmos::BitMask chGrpRsrcsBitMask(chGrpRsrcs.constructMask()); chGrpRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "            Channel group resources: " << chGrpRsrcs << ", Slot relative chGrpRsrcsBitMask: " << chGrpRsrcsBitMask  << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chGrpRes), chGrpRsrcsBitMask);

            const Core::ResourceItem &APRsrcItem = chItr.getAPResourceItem();
            Cosmos::BitMask chAPRsrcBitMask(Core::Resource(APRsrcItem).constructMask()); chAPRsrcBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "            Channel group AP resources: " << APRsrcItem << ", Slot relative chAPRsrcBitMask: " << chAPRsrcBitMask  << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chGrp1Res), chAPRsrcBitMask);
        }
        CHECK_EQUAL((sizeof(expectArray) / sizeof(ChIterTestStruct)), idx);
    }

    // Case #6: AwgAlt+AwgVcm+AwgVcmAlt+DigAlt+DigVcm+DigVcmAlt pins (no valid pins)
    std::cout << "    Case #6: AwgAlt+AwgVcm+AwgVcmAlt+DigAlt+DigVcm+DigVcmAlt pins (no valid pins)" << std::endl;
    {
        PinML TestPins(awg1altn+awg2altp+awg3vcm1+awg4vcm_alt+awg5vcm2+dig6altp+dig7vcm1+dig8vcm_alt+
                       dig1altn+dig2altp+dig3vcm1+dig4vcm_alt+dig5vcm2+awg6altp+awg7vcm1+awg8vcm_alt);
        utl_IPinML iTestPins = UTL_GetInternalPinML(TestPins);
        if (isDebug()) std::cout << "        TestPins: " << TestPins << std::endl;

        ChIterTestStruct expectArray[] = {
            // Slot#        AP   AN   BP   BN     GrpRsrc    APRsrc      Unused       Idx
            // Intentionally left blank
            {       "",                     "",        "",        "",        "" }   // 0, NullResourceItem (at the end of the loop)
        };

        int idx(0);
        for (DspChannelGroupIter chItr(iTestPins.GetFilteredTesterBusResource()); idx < (sizeof(expectArray) / sizeof(ChIterTestStruct)); ++chItr, ++idx) {
            Core::Resource slotRsrc(expectArray[idx].slot);
            int slotRsrcOffset = slotRsrc.getFirstResourceItem().getRsrcNum();

            Core::Resource chRsrcs(*chItr);
            Cosmos::BitMask chRsrcsBitMask(chRsrcs.constructMask()); chRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "        idx: " << idx << ", Channel resources: " << chRsrcs << ", Slot relative chRsrcsBitMask: " << chRsrcsBitMask << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chRes), chRsrcsBitMask);

            Core::Resource chGrpRsrcs;
            chItr.getGroupRsrc(chGrpRsrcs);
            Cosmos::BitMask chGrpRsrcsBitMask(chGrpRsrcs.constructMask()); chGrpRsrcsBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "            Channel group resources: " << chGrpRsrcs << ", Slot relative chGrpRsrcsBitMask: " << chGrpRsrcsBitMask  << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chGrpRes), chGrpRsrcsBitMask);

            const Core::ResourceItem &APRsrcItem = chItr.getAPResourceItem();
            Cosmos::BitMask chAPRsrcBitMask(Core::Resource(APRsrcItem).constructMask()); chAPRsrcBitMask.shift(-slotRsrcOffset);
            if (isDebug()) std::cout << "            Channel group AP resources: " << APRsrcItem << ", Slot relative chAPRsrcBitMask: " << chAPRsrcBitMask  << std::endl;
            CHECK_EQUAL(Cosmos::BitMask(expectArray[idx].chGrp1Res), chAPRsrcBitMask);
        }
        CHECK_EQUAL((sizeof(expectArray) / sizeof(ChIterTestStruct)), idx);
    }
} // TEST(PRISM_DspChannelGroupIter_Test)
#endif // PRISM_DSP_CHANNEL_GROUP_ITERATOR_TEST

// ---------------------------------------------------------------------------

#ifdef PRISM_CAL_DATA_INITIALIZATION_TEST
TEST(CalDataInitialization)
{
    using namespace LTXC::PHX_PRISM::SEG1::PRISM;
    PrintTestName();
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Resource rsrc("PRISM_DSP");
    Core::Resource awgRsrc("AWGPRISM");

    double expectValOff = 0;
    double expectValGn = 0;
    for (DspChannelGroupIter chanItr(rsrc); !chanItr.atEnd(); ++chanItr)
    {
        Core::Resource const &chanRsrc(chanItr.getFirstResourceItem());
        Core::Register &reg(hwc.getRegister());
        reg.setResource(chanRsrc);
        int const slotNum(chanItr.getSlotId());
        int const chan = PrismConfigSupport::getDspRelChannelId(chanItr.getFirstResourceItem());

        if (slotNum == 34) // Slot 34 Calfile does not exist, so no data will be written to hardware at initialization
            continue;

        if ((chanRsrc).hasIntersect(awgRsrc)) // Awg Chan
        {
            // Check if cal is enabled
            unsigned int enableBits;
            enableBits = reg.read(CAL_CSR);
            CHECK_EQUAL(((0 << CAL_CSR_SRC_VOS_CAL_DIS_OFFSET) | (0 << CAL_CSR_SRC_VCM_CAL_DIS_OFFSET)), enableBits);
            enableBits = reg.read(SRC_CSR); // Check enable bit for SRC_DDS_ASF_CAL
            CHECK_EQUAL((0 << SRC_CSR_DDS_ASF_CAL_DIS_OFFSET), enableBits);

            reg.write(SRC_VOS_CAL_P, 0); // Auto-increment
            reg.write(SRC_VCM_CAL_P, 0); // Auto-increment
            reg.write(SRC_DDS_ASF_CAL_P, 0); // Auto-increment

            for(int n = 2; n >= 0; --n) //Total of 6 addresses for SRC_VOS_CAL cal hydrant
            {
                int off = reg.read(SRC_VOS_CAL);
                int gn  = reg.read(SRC_VOS_CAL);
                if (isDebug()) std::cout << "SRC_VOS_CAL" << " Slot " << std::setw(2) << slotNum << " Chan " << std::setw(2) << chanRsrc << " Address " << std::setw(2) << n
                    << ": OffValue = 0x" << std::hex << off << std::dec << std::setw(8)<< (off * SRC_VOS_CAL_DATA_LSB_arr[offsetLsb]) << "V" << std::endl;
                if (isDebug()) std::cout << "SRC_VOS_CAL" << " Slot " << std::setw(2) << slotNum << " Chan " << std::setw(2) << chanRsrc << " Address " << std::setw(2) << n
                    << ": GnValue  = 0x"  << std::hex << gn << std::dec << std::setw(5)<< (gn * SRC_VOS_CAL_DATA_LSB_arr[gainLsb]) << std::endl;
                expectValOff = computePerChanPerRangeValue(chan, n, SRC_VOS_CAL_DATA_LSB_arr[offsetLsb], SRC_VOS_CAL_DATA_LSB_arr[offsetLsb]*2);
                expectValGn = computePerChanPerRangeValue(chan, n, SRC_VOS_CAL_DATA_LSB_arr[gainLsb], SRC_VOS_CAL_DATA_LSB_arr[gainLsb]*2);
                CHECK_CLOSE(expectValOff, off*SRC_VOS_CAL_DATA_LSB_arr[offsetLsb], SRC_VOS_CAL_DATA_LSB_arr[offsetLsb]);
                CHECK_CLOSE(expectValGn, gn*SRC_VOS_CAL_DATA_LSB_arr[gainLsb], SRC_VOS_CAL_DATA_LSB_arr[gainLsb]);
            }
            for(int n = 2; n >= 0; --n) //Total of 6 addresses for SRC_VCM_CAL cal hydrant
            {
                int off = reg.read(SRC_VCM_CAL);
                int gn  = reg.read(SRC_VCM_CAL);
                if (isDebug()) std::cout << "SRC_VCM_CAL" << " Slot " << std::setw(2) << slotNum << " Chan " << std::setw(2) << chanRsrc << " Address " << std::setw(2) << n
                    << ": OffValue = 0x" << std::hex << off << std::dec << std::setw(8)<< (off * SRC_VCM_CAL_DATA_LSB_arr[offsetLsb]) << "V" << std::endl;
                if (isDebug()) std::cout << "SRC_VCM_CAL" << " Slot " << std::setw(2) << slotNum << " Chan " << std::setw(2) << chanRsrc << " Address " << std::setw(2) << n
                    << ": GnValue  = 0x"  << std::hex << gn << std::dec << std::setw(5)<< (gn  * SRC_VCM_CAL_DATA_LSB_arr[gainLsb]) << std::endl;
                expectValOff = computePerChanPerRangeValue(chan, n, SRC_VCM_CAL_DATA_LSB_arr[offsetLsb]*3, SRC_VCM_CAL_DATA_LSB_arr[offsetLsb]*4);
                expectValGn = computePerChanPerRangeValue(chan, n, SRC_VCM_CAL_DATA_LSB_arr[gainLsb]*3, SRC_VCM_CAL_DATA_LSB_arr[gainLsb]*4);
                CHECK_CLOSE(expectValOff, off*SRC_VCM_CAL_DATA_LSB_arr[offsetLsb], SRC_VCM_CAL_DATA_LSB_arr[offsetLsb]);
                CHECK_CLOSE(expectValGn, gn*SRC_VCM_CAL_DATA_LSB_arr[gainLsb], SRC_VCM_CAL_DATA_LSB_arr[gainLsb]);
            }
            for(int n = 2; n >= 0; --n) //Total of 6 addresses for SRC_DDS_ASF_CAL cal hydrant
            {
                int off = reg.read(SRC_DDS_ASF_CAL);
                int gn  = reg.read(SRC_DDS_ASF_CAL);
                if (isDebug()) std::cout << "SRC_DDS_ASF_CAL" << " Slot " << std::setw(2) << slotNum << " Chan " << std::setw(2) << chanRsrc << " Address " << std::setw(2) << n
                    << ": OffValue = 0x" << std::hex << off << std::dec << std::setw(8)<< (off * SRC_DDS_ASF_CAL_DATA_LSB_arr[offsetLsb]) << "V" << std::endl;
                if (isDebug()) std::cout << "SRC_DDS_ASF_CAL" << " Slot " << std::setw(2) << slotNum << " Chan " << std::setw(2) << chanRsrc << " Address " << std::setw(2) << n
                    << ": GnValue  = 0x"  << std::hex << gn << std::dec << std::setw(5)<< (gn  * SRC_DDS_ASF_CAL_DATA_LSB_arr[gainLsb]) << std::endl;
                expectValOff = computePerChanPerRangeValue(chan, n, SRC_DDS_ASF_CAL_DATA_LSB_arr[offsetLsb]*25, SRC_DDS_ASF_CAL_DATA_LSB_arr[offsetLsb]*26);
                expectValGn = computePerChanPerRangeValue(chan, n, SRC_DDS_ASF_CAL_DATA_LSB_arr[gainLsb]*25, SRC_DDS_ASF_CAL_DATA_LSB_arr[gainLsb]*26);
                CHECK_CLOSE(expectValOff, off*SRC_DDS_ASF_CAL_DATA_LSB_arr[offsetLsb], SRC_DDS_ASF_CAL_DATA_LSB_arr[offsetLsb]);
                CHECK_CLOSE(expectValGn, gn*SRC_DDS_ASF_CAL_DATA_LSB_arr[gainLsb], SRC_DDS_ASF_CAL_DATA_LSB_arr[gainLsb]);
            }
        }
        else // Dig Chan
        {
            // Check if cal is enabled
            unsigned int enableBits;
            enableBits = reg.read(CAL_CSR);
            CHECK_EQUAL(((0 << CAL_CSR_DIG_ADC_CAL_DIS_OFFSET) | (0 << CAL_CSR_DIG_VCM_CAL_DIS_OFFSET)), enableBits);

            reg.write(DIG_ADC_CAL_P, 0); // Auto-increment
            reg.write(DIG_VCM_CAL_P, 0); // Auto-increment,
            int multiplier = 5;
            for (int i = 0; i < 6; ++i)
            {
                for (int n = 0; n < 4; ++n) // Total of 48 addresses per channel for DIG_ADC_CAL cal hydrant
                {
                    int off = reg.read(DIG_ADC_CAL);
                    int gn  = reg.read(DIG_ADC_CAL);
                    if (isDebug())std::cout << "DIG_ADC_CAL" << " Slot " << std::setw(2) << slotNum << " Chan " << std::setw(2) << chanRsrc << " Address " << std::setw(2) << n
                        << ": OffValue = 0x" << std::hex << off << std::dec << std::setw(10)<< (off * DIG_ADC_CAL_DATA_LSB_arr[offsetLsb]) << "V" << std::endl;
                    if (isDebug())std::cout << "DIG_ADC_CAL" << " Slot " << std::setw(2) << slotNum << " Chan " << std::setw(2) << chanRsrc << " Address " << std::setw(2) << n
                        << ": GnValue  = 0x"  << std::hex << gn << std::dec << std::setw(10)<< (gn * DIG_ADC_CAL_DATA_LSB_arr[gainLsb]) << std::endl;
                    expectValOff = computePerChanPerRangeValue(chan, n, DIG_ADC_CAL_DATA_LSB_arr[offsetLsb]*multiplier, DIG_ADC_CAL_DATA_LSB_arr[offsetLsb]*(multiplier+1));
                    expectValGn = computePerChanPerRangeValue(chan, n, DIG_ADC_CAL_DATA_LSB_arr[gainLsb]*multiplier, DIG_ADC_CAL_DATA_LSB_arr[gainLsb]*(multiplier+1));
                    CHECK_CLOSE(expectValOff, off*DIG_ADC_CAL_DATA_LSB_arr[offsetLsb], DIG_ADC_CAL_DATA_LSB_arr[offsetLsb]);
                    CHECK_CLOSE(expectValGn, gn*DIG_ADC_CAL_DATA_LSB_arr[gainLsb], DIG_ADC_CAL_DATA_LSB_arr[gainLsb]);
                }
                multiplier += 2;
            }
            multiplier = 17;
            for (int i = 0; i < 4; ++i)
            {

                for(int n = 0; n < 4; ++n) // Total of 48 addresses for DIG_ADC_CAL cal hydrant
                {
                    int off = reg.read(DIG_VCM_CAL);
                    int gn  = reg.read(DIG_VCM_CAL);
                    if (isDebug())std::cout << "DIG_VCM_CAL" << " Slot " << std::setw(2) << slotNum << " Chan " << std::setw(2) << chanRsrc << " Address " << std::setw(2) << n
                        << ": OffValue = 0x" << std::hex << off << std::dec << std::setw(10)<< (off * DIG_VCM_CAL_DATA_LSB) << "V" << std::endl;
                    if (isDebug())std::cout << "DIG_VCM_CAL" << " Slot " << std::setw(2) << slotNum << " Chan " << std::setw(2) << chanRsrc << " Address " << std::setw(2) << n
                        << ": GnValue  = 0x"  << std::hex << gn << std::dec << std::setw(10)<< (gn * DIG_VCM_CAL_DATA_LSB) << std::endl;
                    expectValOff = computePerChanPerRangeValue(chan, n, DIG_VCM_CAL_DATA_LSB_arr[offsetLsb]*multiplier, DIG_VCM_CAL_DATA_LSB_arr[offsetLsb]*(multiplier+1));
                    expectValGn = computePerChanPerRangeValue(chan, n, DIG_VCM_CAL_DATA_LSB_arr[gainLsb]*multiplier, DIG_VCM_CAL_DATA_LSB_arr[gainLsb]*(multiplier+1));
                    CHECK_CLOSE(expectValOff, off*DIG_VCM_CAL_DATA_LSB_arr[offsetLsb], DIG_VCM_CAL_DATA_LSB_arr[offsetLsb]);
                    CHECK_CLOSE(expectValGn, gn*DIG_VCM_CAL_DATA_LSB_arr[gainLsb], DIG_VCM_CAL_DATA_LSB_arr[gainLsb]);

                }
                multiplier += 2;
            }
            for (int i = 0; i < 2; ++i) // Verify Default values are still loaded for the diff addresses
            {

                for(int n = 0; n < 4; ++n) //Total of 48 addresses for DIG_ADC_CAL cal hydrant
                {
                    int off = reg.read(DIG_VCM_CAL);
                    int gn  = reg.read(DIG_VCM_CAL);
                    if (isDebug())std::cout << "DIG_VCM_CAL" << " Slot " << std::setw(2) << slotNum << " Chan " << std::setw(2) << chanRsrc << " Address " << std::setw(2) << n
                        << ": OffValue = 0x" << std::hex << off << std::dec << std::setw(10)<< (off * DIG_VCM_CAL_DATA_LSB) << "V" << std::endl;
                    if (isDebug())std::cout << "DIG_VCM_CAL" << " Slot " << std::setw(2) << slotNum << " Chan " << std::setw(2) << chanRsrc << " Address " << std::setw(2) << n
                        << ": GnValue  = 0x"  << std::hex << gn << std::dec << std::setw(10)<< (gn * DIG_VCM_CAL_DATA_LSB) << std::endl;
                    expectValOff = 0; // Offset is defaulted to 0
                    expectValGn = 1; // Gain is defaulted to 1
                    CHECK_CLOSE(expectValOff, off*DIG_VCM_CAL_DATA_LSB_arr[offsetLsb], DIG_VCM_CAL_DATA_LSB_arr[offsetLsb]);
                    CHECK_CLOSE(expectValGn, gn*DIG_VCM_CAL_DATA_LSB_arr[gainLsb], DIG_VCM_CAL_DATA_LSB_arr[gainLsb]);

                }
            }
        }
    }
}
#endif // PRISM_CAL_DATA_INITIALIZATION_TEST

// ---------------------------------------------------------------------------

#ifdef PRISM_CAL_DATA_NEGATIVE_TEST
TEST(NegativeTest)
{
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Resource rsrc("PRISM_DSP");
    PrintTestName();
    for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
        int const slot(sItr.getSlotId());
        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        PRISMBoardCalData &calData(PRISMBoardCalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::READONLY_CAL));

        std::cout << "    Case #1: IsValid Test" << std::endl;
        if(slot == 34)
            CHECK_EQUAL(false, calData.isValid()); // Should return false since the calfile for Slot 34 does not exist
        else
            CHECK_EQUAL(true, calData.source.isValid()); // Should return true since calfiles with valid Source data exist for Slots 6 and 7

        std::cout << "    Case #2: Read Only Mode Save Test" << std::endl;
        // Should throw an exception since trying to save while referencing READONLY_CAL
        CHECK_THROW(calData.save(), LTXC::Cosmos::RuntimeError);

        std::cout << "    Case #3: Factory Mode Test" << std::endl;
        //Should thow an exception since Factory Cal is "Disabled" for Prism
        CHECK_THROW(PRISMBoardCalData &calData1(PRISMBoardCalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FACTORY_CAL)), LTXC::Cosmos::RuntimeError);
    }
}
#endif // PRISM_CAL_DATA_NEGATIVE_TEST

// ---------------------------------------------------------------------------

#ifdef PRISM_CAL_DATA_LOAD_DEFAULT_CAL_TEST
TEST(LoadDefaultCal)
{
    PrintTestName();
    using namespace LTXC::PHX_PRISM::SEG1::PRISM;
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Resource rsrc("PRISM_DSP");

    for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
        int const slot(sItr.getSlotId());
        Core::HWContext::ResourcePusher pushit(hwc, *sItr);
        Core::Register &reg(hwc.getRegister());
        reg.setResource(hwc.getResource());
        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        LTXC::PHX_PRISM::PRISMBoardCalData &calData(LTXC::PHX_PRISM::PRISMBoardCalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));
        calData.writeDefaultsToHw(hwc);
    }

    std::cout << "    Case #1: Readback Dig Cal Disable Bits" << std::endl;
    // readback registers verify data has been written correctly
    for (DigChannelGroupIter digItr(rsrc); !digItr.atEnd(); ++digItr)
    {
        Core::Resource const &chanRsrc(digItr.getFirstResourceItem());
        Core::Register &reg(hwc.getRegister());
        reg.setResource(chanRsrc);
        unsigned int enableBits;
        enableBits = reg.read(CAL_CSR);
        CHECK_EQUAL((CAL_CSR_DIG_ADC_CAL_DIS | CAL_CSR_DIG_VCM_CAL_DIS), enableBits);
    }

    std::cout << "    Case #2: Readback Awg Cal Disable Bits" << std::endl;
    for (AwgChannelGroupIter awgItr(rsrc); !awgItr.atEnd(); ++awgItr)
    {
        Core::Resource const &chanRsrc(awgItr.getFirstResourceItem());
        Core::Register &reg(hwc.getRegister());
        reg.setResource(chanRsrc);
        unsigned int enableBits;
        enableBits = reg.read(CAL_CSR);
        CHECK_EQUAL((CAL_CSR_SRC_VOS_CAL_DIS | CAL_CSR_SRC_VCM_CAL_DIS), enableBits);
        enableBits = reg.read(SRC_CSR); // Check enable bit for SRC_DDS_ASF_CAL
        CHECK_EQUAL(SRC_CSR_DDS_ASF_CAL_DIS, enableBits);
    }
}
#endif // PRISM_CAL_DATA_LOAD_DEFAULT_CAL_TEST

// ---------------------------------------------------------------------------

#ifdef PRISM_CAL_DATA_WRITE_TO_HW_TEST
TEST(WriteCalData)
{
    using namespace LTXC::PHX_PRISM::SEG1::PRISM;
    PrintTestName();
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Resource rsrc("PRISM_DSP");
    Core::Resource awgRsrc("AWGPRISM");

    for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr)
    {
        int const slotId(sItr.getSlotId());
        Core::HWContext::ResourcePusher pushit(hwc, *sItr);
        Core::Register &reg(hwc.getRegister());
        reg.setResource(hwc.getResource());
        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotId));
        LTXC::PHX_PRISM::PRISMBoardCalData &calData(LTXC::PHX_PRISM::PRISMBoardCalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));
        // To generate new gold files, change the == to !=
        // For additional info, see http://ca-wiki.ltx.com/twiki/bin/view/Software/PrismConfigEut
        if(slotId == 34) // Store data to cal structure
        {
            std::vector<double> coeffs1D;
            coeffs1D.clear();
            double valOff = 0;
            double valGn = 0;

            for(int chan = 0; chan <= 7; ++chan)
            {
                for(int range = 0; range <= 2; ++range)
                {
                    valOff = computePerChanPerRangeValue(chan, range, SRC_VOS_CAL_DATA_LSB_arr[offsetLsb], SRC_VOS_CAL_DATA_LSB_arr[offsetLsb]*2);
                    valGn = computePerChanPerRangeValue(chan, range, SRC_VOS_CAL_DATA_LSB_arr[gainLsb], SRC_VOS_CAL_DATA_LSB_arr[gainLsb]*2);
                    coeffs1D.push_back((valOff));
                    coeffs1D.push_back((valGn));
                    Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
                    calData.source.dc.vos.data.accessElement()[range][chan].setDArray(coeffs);
                    coeffs1D.clear();

                }
                for(int range = 0; range <= 2; ++range)
                {
                    valOff = computePerChanPerRangeValue(chan, range, SRC_VCM_CAL_DATA_LSB_arr[offsetLsb]*3, SRC_VCM_CAL_DATA_LSB_arr[offsetLsb]*4);
                    valGn = computePerChanPerRangeValue(chan, range, SRC_VCM_CAL_DATA_LSB_arr[gainLsb]*3, SRC_VCM_CAL_DATA_LSB_arr[gainLsb]*4);
                    coeffs1D.push_back((valOff));
                    coeffs1D.push_back((valGn));
                    Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
                    calData.source.dc.vcm.data.accessElement()[range][chan].setDArray(coeffs);
                    coeffs1D.clear();
                }

                for(int range = 0; range <= 3; ++range)
                {
                    valOff = computePerChanPerRangeValue(chan, range, DIG_ADC_CAL_DATA_LSB_arr[offsetLsb]*5, DIG_ADC_CAL_DATA_LSB_arr[offsetLsb]*6);
                    valGn = computePerChanPerRangeValue(chan, range, DIG_ADC_CAL_DATA_LSB_arr[gainLsb]*5, DIG_ADC_CAL_DATA_LSB_arr[gainLsb]*6);
                    coeffs1D.push_back((valOff));
                    coeffs1D.push_back((valGn));
                    Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
                    calData.digitizer.dc.adc.hizsen.accessElement()[range][chan].setDArray(coeffs);
                    coeffs1D.clear();
                }
                for(int range = 0; range <= 3; ++range)
                {
                    valOff = computePerChanPerRangeValue(chan, range, DIG_ADC_CAL_DATA_LSB_arr[offsetLsb]*7, DIG_ADC_CAL_DATA_LSB_arr[offsetLsb]*8);
                    valGn = computePerChanPerRangeValue(chan, range, DIG_ADC_CAL_DATA_LSB_arr[gainLsb]*7, DIG_ADC_CAL_DATA_LSB_arr[gainLsb]*8);
                    coeffs1D.push_back((valOff));
                    coeffs1D.push_back((valGn));
                    Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
                    calData.digitizer.dc.adc.termsen.accessElement()[range][chan].setDArray(coeffs);
                    coeffs1D.clear();
                }
                for(int range = 0; range <= 3; ++range)
                {
                    valOff = computePerChanPerRangeValue(chan, range, DIG_ADC_CAL_DATA_LSB_arr[offsetLsb]*9, DIG_ADC_CAL_DATA_LSB_arr[offsetLsb]*10);
                    valGn = computePerChanPerRangeValue(chan, range, DIG_ADC_CAL_DATA_LSB_arr[gainLsb]*9, DIG_ADC_CAL_DATA_LSB_arr[gainLsb]*10);
                    coeffs1D.push_back((valOff));
                    coeffs1D.push_back((valGn));
                    Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
                    calData.digitizer.dc.adc.hizsep.accessElement()[range][chan].setDArray(coeffs);
                    coeffs1D.clear();
                }
                for(int range = 0; range <= 3; ++range)
                {
                    valOff = computePerChanPerRangeValue(chan, range, DIG_ADC_CAL_DATA_LSB_arr[offsetLsb]*11, DIG_ADC_CAL_DATA_LSB_arr[offsetLsb]*12);
                    valGn = computePerChanPerRangeValue(chan, range, DIG_ADC_CAL_DATA_LSB_arr[gainLsb]*11, DIG_ADC_CAL_DATA_LSB_arr[gainLsb]*12);
                    coeffs1D.push_back((valOff));
                    coeffs1D.push_back((valGn));
                    Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
                    calData.digitizer.dc.adc.termsep.accessElement()[range][chan].setDArray(coeffs);
                    coeffs1D.clear();
                }
                for(int range = 0; range <= 3; ++range)
                {
                    valOff = computePerChanPerRangeValue(chan, range, DIG_ADC_CAL_DATA_LSB_arr[offsetLsb]*13, DIG_ADC_CAL_DATA_LSB_arr[offsetLsb]*14);
                    valGn = computePerChanPerRangeValue(chan, range, DIG_ADC_CAL_DATA_LSB_arr[gainLsb]*13, DIG_ADC_CAL_DATA_LSB_arr[gainLsb]*14);
                    coeffs1D.push_back((valOff));
                    coeffs1D.push_back((valGn));
                    Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
                    calData.digitizer.dc.adc.hizdiff.accessElement()[range][chan].setDArray(coeffs);
                    coeffs1D.clear();
                }
                for(int range = 0; range <= 3; ++range)
                {
                    valOff = computePerChanPerRangeValue(chan, range, DIG_ADC_CAL_DATA_LSB_arr[offsetLsb]*15, DIG_ADC_CAL_DATA_LSB_arr[offsetLsb]*16);
                    valGn = computePerChanPerRangeValue(chan, range, DIG_ADC_CAL_DATA_LSB_arr[gainLsb]*15, DIG_ADC_CAL_DATA_LSB_arr[gainLsb]*16);
                    coeffs1D.push_back((valOff));
                    coeffs1D.push_back((valGn));
                    Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
                    calData.digitizer.dc.adc.termdiff.accessElement()[range][chan].setDArray(coeffs);
                    coeffs1D.clear();
                }

                for(int range = 0; range <= 3; ++range)
                {
                    valOff = computePerChanPerRangeValue(chan, range, DIG_VCM_CAL_DATA_LSB_arr[offsetLsb]*17, DIG_VCM_CAL_DATA_LSB_arr[offsetLsb]*18);
                    valGn = computePerChanPerRangeValue(chan, range, DIG_VCM_CAL_DATA_LSB_arr[gainLsb]*17, DIG_VCM_CAL_DATA_LSB_arr[gainLsb]*18);
                    coeffs1D.push_back((valOff));
                    coeffs1D.push_back((valGn));
                    Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
                    calData.digitizer.dc.vcm.hizsen.accessElement()[range][chan].setDArray(coeffs);
                    coeffs1D.clear();
                }
                for(int range = 0; range <= 3; ++range)
                {
                    valOff = computePerChanPerRangeValue(chan, range, DIG_VCM_CAL_DATA_LSB_arr[offsetLsb]*19, DIG_VCM_CAL_DATA_LSB_arr[offsetLsb]*20);
                    valGn = computePerChanPerRangeValue(chan, range, DIG_VCM_CAL_DATA_LSB_arr[gainLsb]*19, DIG_VCM_CAL_DATA_LSB_arr[gainLsb]*20);
                    coeffs1D.push_back((valOff));
                    coeffs1D.push_back((valGn));
                    Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
                    calData.digitizer.dc.vcm.termsen.accessElement()[range][chan].setDArray(coeffs);
                    coeffs1D.clear();
                }
                for(int range = 0; range <= 3; ++range)
                {
                    valOff = computePerChanPerRangeValue(chan, range, DIG_VCM_CAL_DATA_LSB_arr[offsetLsb]*21, DIG_VCM_CAL_DATA_LSB_arr[offsetLsb]*22);
                    valGn = computePerChanPerRangeValue(chan, range, DIG_VCM_CAL_DATA_LSB_arr[gainLsb]*21, DIG_VCM_CAL_DATA_LSB_arr[gainLsb]*22);
                    coeffs1D.push_back((valOff));
                    coeffs1D.push_back((valGn));
                    Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
                    calData.digitizer.dc.vcm.hizsep.accessElement()[range][chan].setDArray(coeffs);
                    coeffs1D.clear();
                }
                for(int range = 0; range <= 3; ++range)
                {
                    valOff = computePerChanPerRangeValue(chan, range, DIG_VCM_CAL_DATA_LSB_arr[offsetLsb]*23, DIG_VCM_CAL_DATA_LSB_arr[offsetLsb]*24);
                    valGn = computePerChanPerRangeValue(chan, range, DIG_VCM_CAL_DATA_LSB_arr[gainLsb]*23, DIG_VCM_CAL_DATA_LSB_arr[gainLsb]*24);
                    coeffs1D.push_back((valOff));
                    coeffs1D.push_back((valGn));
                    Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
                    calData.digitizer.dc.vcm.termsep.accessElement()[range][chan].setDArray(coeffs);
                    coeffs1D.clear();
                }
                for(int range = 0; range <= 2; ++range)
                {
                    valOff = computePerChanPerRangeValue(chan, range, SRC_DDS_ASF_CAL_DATA_LSB_arr[offsetLsb]*25, SRC_DDS_ASF_CAL_DATA_LSB_arr[offsetLsb]*26);
                    valGn = computePerChanPerRangeValue(chan, range, SRC_DDS_ASF_CAL_DATA_LSB_arr[gainLsb]*25, SRC_DDS_ASF_CAL_DATA_LSB_arr[gainLsb]*26);
                    coeffs1D.push_back((valOff));
                    coeffs1D.push_back((valGn));
                    Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
                    calData.source.dc.asf.data.accessElement()[range][chan].setDArray(coeffs);
                    coeffs1D.clear();
                }
            }
            calData.save();
        }
        calData.writeDataToHw(hwc); //Write data from cal data structure to hardware
    }

    double expectValOff = 0;
    double expectValGn = 0;
    for (DspChannelGroupIter chanItr(rsrc); !chanItr.atEnd(); ++chanItr)
    {
        Core::Resource const &chanRsrc(chanItr.getFirstResourceItem());
        Core::Register &reg(hwc.getRegister());
        reg.setResource(chanRsrc);
        int const slotNum(chanItr.getSlotId());
        int const chan = PrismConfigSupport::getDspRelChannelId(chanItr.getFirstResourceItem());

        if ((chanRsrc).hasIntersect(awgRsrc)) // Awg Chan
        {
            // Check if cal is enabled
            unsigned int enableBits;
            enableBits = reg.read(CAL_CSR);
            if (isDebug()) std::cout << "Slot= " << slotNum << " CAL_CSR = " << std::hex << enableBits << std::dec << std::endl;
            CHECK_EQUAL(((0 << CAL_CSR_SRC_VOS_CAL_DIS_OFFSET) | (0 << CAL_CSR_SRC_VCM_CAL_DIS_OFFSET)), enableBits);
            enableBits = reg.read(SRC_CSR); // Check enable bit for SRC_DDS_ASF_CAL
            if (isDebug()) std::cout << "SRC_CSR = " << std::hex << enableBits << std::dec << std::endl;
            CHECK_EQUAL((0 << SRC_CSR_DDS_ASF_CAL_DIS_OFFSET), enableBits);

            reg.write(SRC_VOS_CAL_P, 0); // Auto-increment
            reg.write(SRC_VCM_CAL_P, 0); // Auto-increment
            reg.write(SRC_DDS_ASF_CAL_P, 0); // Auto-increment

            for(int n = 2; n >= 0; --n) //Total of 6 addresses for SRC_VOS_CAL cal hydrant
            {
                int off = reg.read(SRC_VOS_CAL);
                int gn  = reg.read(SRC_VOS_CAL);
                if (isDebug()) std::cout << "SRC_VOS_CAL" << " Slot " << std::setw(2) << slotNum << " Chan " << std::setw(2) << chanRsrc << " Address " << std::setw(2) << n
                    << ": OffValue = 0x" << std::hex << off << std::dec << std::setw(8)<< (off * SRC_VOS_CAL_DATA_LSB_arr[offsetLsb]) << "V" << std::endl;
                if (isDebug()) std::cout << "SRC_VOS_CAL" << " Slot " << std::setw(2) << slotNum << " Chan " << std::setw(2) << chanRsrc << " Address " << std::setw(2) << n
                    << ": GnValue  = 0x"  << std::hex << gn << std::dec << std::setw(5)<< (gn * SRC_VOS_CAL_DATA_LSB_arr[gainLsb]) << std::endl;
                expectValOff = computePerChanPerRangeValue(chan, n, SRC_VOS_CAL_DATA_LSB_arr[offsetLsb], SRC_VOS_CAL_DATA_LSB_arr[offsetLsb]*2);
                expectValGn = computePerChanPerRangeValue(chan, n, SRC_VOS_CAL_DATA_LSB_arr[gainLsb], SRC_VOS_CAL_DATA_LSB_arr[gainLsb]*2);
                CHECK_CLOSE(expectValOff, off*SRC_VOS_CAL_DATA_LSB_arr[offsetLsb], SRC_VOS_CAL_DATA_LSB_arr[offsetLsb]);
                CHECK_CLOSE(expectValGn, gn*SRC_VOS_CAL_DATA_LSB_arr[gainLsb], SRC_VOS_CAL_DATA_LSB_arr[gainLsb]);
            }
            for(int n = 2; n >= 0; --n) //Total of 6 addresses for SRC_VCM_CAL cal hydrant
            {
                int off = reg.read(SRC_VCM_CAL);
                int gn  = reg.read(SRC_VCM_CAL);
                if (isDebug()) std::cout << "SRC_VCM_CAL" << " Slot " << std::setw(2) << slotNum << " Chan " << std::setw(2) << chanRsrc << " Address " << std::setw(2) << n
                    << ": OffValue = 0x" << std::hex << off << std::dec << std::setw(8)<< (off * SRC_VCM_CAL_DATA_LSB_arr[offsetLsb]) << "V" << std::endl;
                if (isDebug()) std::cout << "SRC_VCM_CAL" << " Slot " << std::setw(2) << slotNum << " Chan " << std::setw(2) << chanRsrc << " Address " << std::setw(2) << n
                    << ": GnValue  = 0x"  << std::hex << gn << std::dec << std::setw(5)<< (gn  * SRC_VCM_CAL_DATA_LSB_arr[gainLsb]) << std::endl;
                expectValOff = computePerChanPerRangeValue(chan, n, SRC_VCM_CAL_DATA_LSB_arr[offsetLsb]*3, SRC_VCM_CAL_DATA_LSB_arr[offsetLsb]*4);
                expectValGn = computePerChanPerRangeValue(chan, n, SRC_VCM_CAL_DATA_LSB_arr[gainLsb]*3, SRC_VCM_CAL_DATA_LSB_arr[gainLsb]*4);
                CHECK_CLOSE(expectValOff, off*SRC_VCM_CAL_DATA_LSB_arr[offsetLsb], SRC_VCM_CAL_DATA_LSB_arr[offsetLsb]);
                CHECK_CLOSE(expectValGn, gn*SRC_VCM_CAL_DATA_LSB_arr[gainLsb], SRC_VCM_CAL_DATA_LSB_arr[gainLsb]);
            }
            for(int n = 2; n >= 0; --n) //Total of 6 addresses for SRC_DDS_ASF_CAL cal hydrant
            {
                int off = reg.read(SRC_DDS_ASF_CAL);
                int gn  = reg.read(SRC_DDS_ASF_CAL);
                if (isDebug()) std::cout << "SRC_DDS_ASF_CAL" << " Slot " << std::setw(2) << slotNum << " Chan " << std::setw(2) << chanRsrc << " Address " << std::setw(2) << n
                    << ": OffValue = 0x" << std::hex << off << std::dec << std::setw(8)<< (off * SRC_DDS_ASF_CAL_DATA_LSB_arr[offsetLsb]) << "V" << std::endl;
                if (isDebug()) std::cout << "SRC_DDS_ASF_CAL" << " Slot " << std::setw(2) << slotNum << " Chan " << std::setw(2) << chanRsrc << " Address " << std::setw(2) << n
                    << ": GnValue  = 0x"  << std::hex << gn << std::dec << std::setw(5)<< (gn  * SRC_DDS_ASF_CAL_DATA_LSB_arr[gainLsb]) << std::endl;
                expectValOff = computePerChanPerRangeValue(chan, n, SRC_DDS_ASF_CAL_DATA_LSB_arr[offsetLsb]*25, SRC_DDS_ASF_CAL_DATA_LSB_arr[offsetLsb]*26);
                expectValGn = computePerChanPerRangeValue(chan, n, SRC_DDS_ASF_CAL_DATA_LSB_arr[gainLsb]*25, SRC_DDS_ASF_CAL_DATA_LSB_arr[gainLsb]*26);
                CHECK_CLOSE(expectValOff, off*SRC_DDS_ASF_CAL_DATA_LSB_arr[offsetLsb], SRC_DDS_ASF_CAL_DATA_LSB_arr[offsetLsb]);
                CHECK_CLOSE(expectValGn, gn*SRC_DDS_ASF_CAL_DATA_LSB_arr[gainLsb], SRC_DDS_ASF_CAL_DATA_LSB_arr[gainLsb]);
            }
        }
        else // Dig Chan
        {
            // Check if cal is enabled
            unsigned int enableBits;
            enableBits = reg.read(CAL_CSR);
            CHECK_EQUAL(((0 << CAL_CSR_DIG_ADC_CAL_DIS_OFFSET) | (0 << CAL_CSR_DIG_VCM_CAL_DIS_OFFSET)), enableBits);

            reg.write(DIG_ADC_CAL_P, 0); // Auto-increment
            reg.write(DIG_VCM_CAL_P, 0); // Auto-increment, skip diff addrs
            int multiplier = 5;
            for (int i = 0; i < 6; ++i)
            {
                for (int n = 0; n < 4; ++n) //Total of 48 addresses per channel for DIG_ADC_CAL cal hydrant
                {
                    int off = reg.read(DIG_ADC_CAL);
                    int gn  = reg.read(DIG_ADC_CAL);
                    if (isDebug())std::cout << "DIG_ADC_CAL" << " Slot " << std::setw(2) << slotNum << " Chan " << std::setw(2) << chanRsrc << " Address " << std::setw(2) << n
                        << ": OffValue = 0x" << std::hex << off << std::dec << std::setw(10)<< (off * DIG_ADC_CAL_DATA_LSB_arr[offsetLsb]) << "V" << std::endl;
                    if (isDebug())std::cout << "DIG_ADC_CAL" << " Slot " << std::setw(2) << slotNum << " Chan " << std::setw(2) << chanRsrc << " Address " << std::setw(2) << n
                        << ": GnValue  = 0x"  << std::hex << gn << std::dec << std::setw(10)<< (gn * DIG_ADC_CAL_DATA_LSB_arr[gainLsb]) << std::endl;
                    expectValOff = computePerChanPerRangeValue(chan, n, DIG_ADC_CAL_DATA_LSB_arr[offsetLsb]*multiplier, DIG_ADC_CAL_DATA_LSB_arr[offsetLsb]*(multiplier+1));
                    expectValGn = computePerChanPerRangeValue(chan, n, DIG_ADC_CAL_DATA_LSB_arr[gainLsb]*multiplier, DIG_ADC_CAL_DATA_LSB_arr[gainLsb]*(multiplier+1));
                    CHECK_CLOSE(expectValOff, off*DIG_ADC_CAL_DATA_LSB_arr[offsetLsb], DIG_ADC_CAL_DATA_LSB_arr[offsetLsb]);
                    CHECK_CLOSE(expectValGn, gn*DIG_ADC_CAL_DATA_LSB_arr[gainLsb], DIG_ADC_CAL_DATA_LSB_arr[gainLsb]);
                }
                multiplier += 2;
            }
            multiplier = 17;
            for (int i = 0; i < 4; ++i)
            {

                for(int n = 0; n < 4; ++n) //Total of 48 addresses for DIG_ADC_CAL cal hydrant (32 addresses tested in this loop (excluding diff value)
                {
                    int off = reg.read(DIG_VCM_CAL);
                    int gn  = reg.read(DIG_VCM_CAL);
                    if (isDebug())std::cout << "DIG_VCM_CAL" << " Slot " << std::setw(2) << slotNum << " Chan " << std::setw(2) << chanRsrc << " Address " << std::setw(2) << n
                        << ": OffValue = 0x" << std::hex << off << std::dec << std::setw(10)<< (off * DIG_VCM_CAL_DATA_LSB) << "V" << std::endl;
                    if (isDebug())std::cout << "DIG_VCM_CAL" << " Slot " << std::setw(2) << slotNum << " Chan " << std::setw(2) << chanRsrc << " Address " << std::setw(2) << n
                        << ": GnValue  = 0x"  << std::hex << gn << std::dec << std::setw(10)<< (gn * DIG_VCM_CAL_DATA_LSB) << std::endl;
                    expectValOff = computePerChanPerRangeValue(chan, n, DIG_VCM_CAL_DATA_LSB_arr[offsetLsb]*multiplier, DIG_VCM_CAL_DATA_LSB_arr[offsetLsb]*(multiplier+1));
                    expectValGn = computePerChanPerRangeValue(chan, n, DIG_VCM_CAL_DATA_LSB_arr[gainLsb]*multiplier, DIG_VCM_CAL_DATA_LSB_arr[gainLsb]*(multiplier+1));
                    CHECK_CLOSE(expectValOff, off*DIG_VCM_CAL_DATA_LSB_arr[offsetLsb], DIG_VCM_CAL_DATA_LSB_arr[offsetLsb]);
                    CHECK_CLOSE(expectValGn, gn*DIG_VCM_CAL_DATA_LSB_arr[gainLsb], DIG_VCM_CAL_DATA_LSB_arr[gainLsb]);

                }
                multiplier += 2;
            }
            for (int i = 0; i < 2; ++i) // Verify Default values are still loaded for the diff addresses
            {
                for(int n = 0; n < 4; ++n) //Total of 48 addresses for DIG_ADC_CAL cal hydrant
                {
                    int off = reg.read(DIG_VCM_CAL);
                    int gn  = reg.read(DIG_VCM_CAL);
                    if (isDebug())std::cout << "DIG_VCM_CAL" << " Slot " << std::setw(2) << slotNum << " Chan " << std::setw(2) << chanRsrc << " Address " << std::setw(2) << n
                        << ": OffValue = 0x" << std::hex << off << std::dec << std::setw(10)<< (off * DIG_VCM_CAL_DATA_LSB) << "V" << std::endl;
                    if (isDebug())std::cout << "DIG_VCM_CAL" << " Slot " << std::setw(2) << slotNum << " Chan " << std::setw(2) << chanRsrc << " Address " << std::setw(2) << n
                        << ": GnValue  = 0x"  << std::hex << gn << std::dec << std::setw(10)<< (gn * DIG_VCM_CAL_DATA_LSB) << std::endl;
                    expectValOff = 0; // Offset is defaulted to 0
                    expectValGn = 1; // Gain is defaulted to 1
                    CHECK_CLOSE(expectValOff, off*DIG_VCM_CAL_DATA_LSB_arr[offsetLsb], DIG_VCM_CAL_DATA_LSB_arr[offsetLsb]);
                    CHECK_CLOSE(expectValGn, gn*DIG_VCM_CAL_DATA_LSB_arr[gainLsb], DIG_VCM_CAL_DATA_LSB_arr[gainLsb]);

                }
            }

        }
    }
    // Set environment back to initial condition by removing the generated
    // calfile for Slot 34 to avoid failures on subsequent runs
    system("rm -f LTXC_PHX_PRISM_SN88880002_Slot34.xml");
}
#endif // PRISM_CAL_DATA_WRITE_TO_HW_TEST

// ---------------------------------------------------------------------------

#ifdef PRISM_CAL_DATA_DUMP_CAL_TEST
TEST(DumpCal)
{
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Resource rsrc("PRISM_DSP");
    PrintTestName();
    for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
        int status (Core::InstrCal::NullCheck);
        int const slot(sItr.getSlotId());
        Core::HWContext::ResourcePusher pushit(hwc, *sItr);
        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        PRISMBoardCalData &calData(PRISMBoardCalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));
        if (slot == 6)
        {
            subTestHeader("Case #1: Check Pass");
            status = calData.displayHwCal(std::cout, true /*checkFlags*/, hwc);
            CHECK_EQUAL(Core::InstrCal::CheckPassed, (status & (1 << 1)));
        }
        else if (slot == 7)
        {
            subTestHeader("Case #2: Check Fail");
            std::vector<double> coeffs1D;
            coeffs1D.push_back((5));
            coeffs1D.push_back((6));
            Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
            calData.digitizer.dc.vcm.termsen.accessElement()[0][0].setDArray(coeffs);
            status = calData.digitizer.dc.vcm.termsen.displayHwCal(std::cout, true /*checkFlags*/, hwc);
            CHECK_EQUAL(Core::InstrCal::CheckFailed, (status & (1 << 0)));
        }
        else if (slot == 34)
        {
            subTestHeader("Case #3: No Check");
            status = calData.source.dc.vos.data.displayHwCal(std::cout, false /*checkFlags*/, hwc);
            CHECK_EQUAL(Core::InstrCal::NoCheck, status);
        }
    }

    if (isGcov()) {
        Cosmos::CapArea::Pointer cap(Cosmos::CapArea::rootArea(""));
        subTestHeader("CalCapDriver::help");
        VERBOSE(cap->setS("Hw.PRISM.CAL.execCmd", "help"));
        subTestHeader("CalCapDriver::all");
        VERBOSE(cap->setS("Hw.PRISM.CAL.execCmd", "all"));
        subTestHeader("CalCapDriver::slot=6");
        VERBOSE(cap->setS("Hw.PRISM.CAL.execCmd", "slot=6"));
        subTestHeader("CalCapDriver::branch=digitizer");
        VERBOSE(cap->setS("Hw.PRISM.CAL.execCmd", "branch=digitizer"));
        subTestHeader("CalCapDriver::branch=digitizer.dc");
        VERBOSE(cap->setS("Hw.PRISM.CAL.execCmd", "branch=digitizer.dc"));
        subTestHeader("CalCapDriver::branch=digitizer.dc.adc");
        VERBOSE(cap->setS("Hw.PRISM.CAL.execCmd", "branch=digitizer.dc.adc"));
        subTestHeader("CalCapDriver::branch=digitizer.dc.adc.hizdiff");
        VERBOSE(cap->setS("Hw.PRISM.CAL.execCmd", "branch=digitizer.dc.adc.hizdiff"));
        subTestHeader("CalCapDriver::branch=digitizer.dc.adc.hizsep");
        VERBOSE(cap->setS("Hw.PRISM.CAL.execCmd", "branch=digitizer.dc.adc.hizsep"));
        subTestHeader("CalCapDriver::branch=digitizer.dc.adc.hizsen");
        VERBOSE(cap->setS("Hw.PRISM.CAL.execCmd", "branch=digitizer.dc.adc.hizsen"));
        subTestHeader("CalCapDriver::branch=digitizer.dc.adc.termdiff");
        VERBOSE(cap->setS("Hw.PRISM.CAL.execCmd", "branch=digitizer.dc.adc.termdiff"));
        subTestHeader("CalCapDriver::branch=digitizer.dc.adc.termsep");
        VERBOSE(cap->setS("Hw.PRISM.CAL.execCmd", "branch=digitizer.dc.adc.termsep"));
        subTestHeader("CalCapDriver::branch=digitizer.dc.adc.termsen");
        VERBOSE(cap->setS("Hw.PRISM.CAL.execCmd", "branch=digitizer.dc.adc.termsen"));
        subTestHeader("CalCapDriver::branch=digitizer.dc.vcm");
        VERBOSE(cap->setS("Hw.PRISM.CAL.execCmd", "branch=digitizer.dc.vcm"));
        subTestHeader("CalCapDriver::branch=digitizer.dc.vcm.hizdiff");
        VERBOSE(cap->setS("Hw.PRISM.CAL.execCmd", "branch=digitizer.dc.vcm.hizdiff"));
        subTestHeader("CalCapDriver::branch=digitizer.dc.vcm.hizsep");
        VERBOSE(cap->setS("Hw.PRISM.CAL.execCmd", "branch=digitizer.dc.vcm.hizsep"));
        subTestHeader("CalCapDriver::branch=digitizer.dc.vcm.hizsen");
        VERBOSE(cap->setS("Hw.PRISM.CAL.execCmd", "branch=digitizer.dc.vcm.hizsen"));
        subTestHeader("CalCapDriver::branch=digitizer.dc.vcm.termdiff");
        VERBOSE(cap->setS("Hw.PRISM.CAL.execCmd", "branch=digitizer.dc.vcm.termdiff"));
        subTestHeader("CalCapDriver::branch=digitizer.dc.vcm.termsep");
        VERBOSE(cap->setS("Hw.PRISM.CAL.execCmd", "branch=digitizer.dc.vcm.termsep"));
        subTestHeader("CalCapDriver::branch=digitizer.dc.vcm.termsen");
        VERBOSE(cap->setS("Hw.PRISM.CAL.execCmd", "branch=digitizer.dc.vcm.termsen"));
        subTestHeader("CalCapDriver::branch=source");
        VERBOSE(cap->setS("Hw.PRISM.CAL.execCmd", "branch=source"));
        subTestHeader("CalCapDriver::branch=source.dc");
        VERBOSE(cap->setS("Hw.PRISM.CAL.execCmd", "branch=source.dc"));
        subTestHeader("CalCapDriver::branch=source.dc.vos");
        VERBOSE(cap->setS("Hw.PRISM.CAL.execCmd", "branch=source.dc.vos"));
        subTestHeader("CalCapDriver::branch=source.dc.vos.data");
        VERBOSE(cap->setS("Hw.PRISM.CAL.execCmd", "branch=source.dc.vos.data"));
        subTestHeader("CalCapDriver::branch=source.dc.asf");
        VERBOSE(cap->setS("Hw.PRISM.CAL.execCmd", "branch=source.dc.asf"));
        subTestHeader("CalCapDriver::branch=source.dc.asf.data");
        VERBOSE(cap->setS("Hw.PRISM.CAL.execCmd", "branch=source.dc.asf.data"));
        subTestHeader("CalCapDriver::branch=source.dc.vcm");
        VERBOSE(cap->setS("Hw.PRISM.CAL.execCmd", "branch=source.dc.vcm"));
        subTestHeader("CalCapDriver::branch=source.dc.vcm.data");
        VERBOSE(cap->setS("Hw.PRISM.CAL.execCmd", "branch=source.dc.vcm.data"));
        subTestHeader("CalCapDriver::branch=unrecognizedBranch");
        VERBOSE(cap->setS("Hw.PRISM.CAL.execCmd", "branch=unrecognizedBranch"));
    }
}
#endif // PRISM_CAL_DATA_DUMP_CAL_TEST

// ---------------------------------------------------------------------------
