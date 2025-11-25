#include <string>
#include <strstream.h>
#include "FX1_register_names.h"
#include "FxSqaCommon.h"
#include "TestExecApi.h"
#include "FXRegCache.h"
#include "EVm_ChanMap.h"
#include "FXConst.h"

static int g_readRegCount = 0;
static int g_writeRegCount = 0;
static int32 g_testRegSim[Num_MSD_Pins / 4];

ev_multi_int32 ReadCacheFmt16ReadRegisterSim(reg_names reg, const EV_Pgid& pgid)
{
    ev_multi_int32 result;
    int chan;

    g_readRegCount++;

    if (pgid.IsTCh()) {
        chan = pgid.GetTCNum();
        result = chan >> 4;
    }
    else {
        result = 0;
        MsdPinIterator pinIter(pgid);
        EV_Pgid pin = pinIter.Start();
        MsdChannelIterator i(pin);
        for (i.Start(); !i.Done(); i.Next()) 
            result[i.Site()] = i.Channel() >> 4;
    }
    return result;
}

ev_multi_int32 ReadCacheFmt4ReadRegisterSim(reg_names reg, const EV_Pgid& pgid)
{
    ev_multi_int32 result;
    int chan;

    g_readRegCount++;

    if (pgid.IsTCh()) {
        chan = pgid.GetTCNum();
        result = chan >> 2;
    }
    else {
        result = 0;
        MsdPinIterator pinIter(pgid);
        EV_Pgid pin = pinIter.Start();
        MsdChannelIterator i(pin);
        for (i.Start(); !i.Done(); i.Next()) 
            result[i.Site()] = i.Channel() >> 2;
    }
    return result;
}

ev_multi_int32 WriteCacheFmt16ReadRegisterSim(reg_names reg, const EV_Pgid& pgid)
{
    ev_multi_int32 result;
    int chan;

    g_readRegCount++;

    if (pgid.IsTCh()) {
        chan = pgid.GetTCNum();
        result = g_testRegSim[chan >> 4];
    }
    else {
        result = 0;
        MsdPinIterator pinIter(pgid);
        EV_Pgid pin = pinIter.Start();
        MsdChannelIterator i(pin);
        for (i.Start(); !i.Done(); i.Next()) 
            result[i.Site()] = g_testRegSim[i.Channel() >> 4];
    }
    return result;
}

void WriteCacheFmt16WriteRegisterSim(reg_names name, const EV_Pgid& pgid, int32 data)
{
    g_writeRegCount++;

    if (pgid.IsTCh()) {
        int chan = pgid.GetTCNum();
        g_testRegSim[chan >> 4] = data;
    }
    else {
        MsdPinIterator pinIter(pgid);
        EV_Pgid pin = pinIter.Start();
        MsdChannelIterator i(pin);
        for (i.Start(); !i.Done(); i.Next()) 
            g_testRegSim[i.Channel() >> 4] = data;
    }
}

ev_multi_int32 WriteCacheFmt4ReadRegisterSim(reg_names reg, const EV_Pgid& pgid)
{
    ev_multi_int32 result;
    int chan;

    g_readRegCount++;

    if (pgid.IsTCh()) {
        chan = pgid.GetTCNum();
        result = g_testRegSim[chan >> 2];
    }
    else {
        result = 0;
        MsdPinIterator pinIter(pgid);
        EV_Pgid pin = pinIter.Start();
        MsdChannelIterator i(pin);
        for (i.Start(); !i.Done(); i.Next()) 
            result[i.Site()] = g_testRegSim[i.Channel() >> 2];
    }
    return result;
}

void WriteCacheFmt4WriteRegisterSim(reg_names name, const EV_Pgid& pgid, int32 data)
{
    g_writeRegCount++;

    if (pgid.IsTCh()) {
        int chan = pgid.GetTCNum();
        g_testRegSim[chan >> 2] = data;
    }
    else {
        MsdPinIterator pinIter(pgid);
        EV_Pgid pin = pinIter.Start();
        MsdChannelIterator i(pin);
        for (i.Start(); !i.Done(); i.Next()) 
            g_testRegSim[i.Channel() >> 2] = data;
    }
}

extern "C" TESTAPP_API void TestRestRegReadCacheFmt16()
{
    char buff[512];
    EV_Pgid pgid = EVm_CreatePgid("0..15");

    int numPins = pgid.NumPins();
    TestInt(0, "Test register cache pin number", numPins, 16);

    ev_multi_int32* regValues = new ev_multi_int32[numPins];

    {
        RegReadCache testreg(TESTREG, 16);
        testreg.SetReadRegisterCallback(ReadCacheFmt16ReadRegisterSim);

        g_readRegCount = 0;
        testreg.Read(pgid, regValues);
        ev_SiteInfo sites( MSDGetSiteInfo(MSD_ACTIVE_SITES) );
        TestInt(0, "RegReadCache FMT016: read count", g_readRegCount, sites.NumberOfSites());
    
        MsdChannelIterator i(pgid);
        for (i.Start(); !i.Done(); i.Next()) {
            sprintf(buff, "RegReadCache FMT016: pin %d site %d chan %d",(int) i.Pin(), i.Site(), i.Channel());
            TestInt(0, buff, regValues[i.PinIndex()][i.Site()], i.Channel() >> 4);
        }
    }
}

extern "C" TESTAPP_API void TestRestRegReadCacheFmt4()
{
    char buff[512];
    EV_Pgid pgid = EVm_CreatePgid("0..15");

    int numPins = pgid.NumPins();
    TestInt(0, "RegReadCacheFMT004: pin count", numPins, 16);

    ev_multi_int32* regValues = new ev_multi_int32[numPins];

    {
        RegReadCache testreg(_CPAIFC4, 4); // a register available for read/write on all 32 bits
        testreg.SetReadRegisterCallback(ReadCacheFmt4ReadRegisterSim);

        g_readRegCount = 0;
        testreg.Read(pgid, regValues);
        ev_SiteInfo sites( MSDGetSiteInfo(MSD_ACTIVE_SITES) );
        TestInt(0, "RegReadCache FMT004: read count", g_readRegCount, sites.NumberOfSites() * 4);
    
        MsdChannelIterator i(pgid);
        for (i.Start(); !i.Done(); i.Next()) {
            sprintf(buff, "RegReadCache FMT004: pin %d site %d chan %d",(int) i.Pin(), i.Site(), i.Channel());
            TestInt(0, buff, regValues[i.PinIndex()][i.Site()], i.Channel() >> 2);
        }
    }
}


extern "C" TESTAPP_API void TestRestRegWriteCacheFmt16()
{
    char buff[512];
    EV_Pgid pgid = EVm_CreatePgid("0..15");

    ev_SiteInfo actSites( MSDGetSiteInfo(MSD_ACTIVE_SITES) );

    int numPins = pgid.NumPins();
    TestInt(0, "RegWriteCache: pin count", numPins, 16);
    ev_multi_int32* regValues = new ev_multi_int32[numPins];

    int32 mask;
    int32 shift;
    int32 data;
    // Test read register simulator for this test
    {
        RegReadCache testreg(TESTREG, 16);
        testreg.SetReadRegisterCallback(WriteCacheFmt16ReadRegisterSim);

        g_readRegCount = 0;
        memset(&g_testRegSim[0], 0, sizeof(g_testRegSim));

        testreg.Read(pgid, regValues);
        TestInt(0, "RegWriteCache: ReadRegister sim test clear: read count", g_readRegCount, actSites.NumberOfSites());

        MsdChannelIterator i(pgid);
        for (i.Start(); !i.Done(); i.Next()) {
            sprintf(buff, "RegWriteCache: ReadRegister sim test clear: pin %d site %d chan %", (int)i.Pin(), i.Site(), i.Channel());
            TestInt(0, buff, regValues[i.PinIndex()][i.Site()], 0);
        }
    }

    {
        RegReadCache testreg(TESTREG, 16);
        testreg.SetReadRegisterCallback(WriteCacheFmt16ReadRegisterSim);

        g_readRegCount = 0;
        for (int ii = 0; ii < Num_MSD_PECs; ii++) 
            g_testRegSim[ii] = ii;

        testreg.Read(pgid, regValues);
        TestInt(0, "RegWriteCache: ReadRegister sim test data: read count", g_readRegCount, actSites.NumberOfSites());

        MsdChannelIterator i(pgid);
        for (i.Start(); !i.Done(); i.Next()) {
            sprintf(buff, "RegWriteCache: ReadRegister sim test data: pin %d site %d chan %", (int)i.Pin(), i.Site(), i.Channel());
            TestInt(0, buff, regValues[i.PinIndex()][i.Site()], i.Channel()>>4);
        }
    }

    // Write same value to all registers
    {
        RegWriteCache testreg(TESTREG, 16, false); // no read-modify-write
        testreg.SetWriteRegisterCallback(WriteCacheFmt16WriteRegisterSim);

        g_readRegCount = 0;
        g_writeRegCount = 0;
        memset(&g_testRegSim[0], 0, sizeof(g_testRegSim));

        mask = 0xFFFF;
        data = 0xFFFF;
        testreg.SetBits(pgid, mask, data);
        testreg.Write();
        TestInt(0, "RegWriteCache: Set same bits: write count", g_writeRegCount, actSites.NumberOfSites());

        int32 expected[Num_MSD_PECs];
        memset(&expected[0], 0, sizeof(expected));
        MsdChannelIterator i(pgid);
        for (i.Start (); !i.Done (); i.Next ()) 
            expected[i.Channel() >> 4] = 0xFFFF;

        for (int ii = 0; ii < Num_MSD_PECs; ii++) {
            sprintf(buff, "RegWriteCache: Set same bits: PEC %d result", ii);
            TestInt(0, buff, g_testRegSim[ii], expected[ii], "0x%x");
        }
    }

    // Clear select bits
    {
        RegWriteCache testreg(TESTREG, 16, true); // enable read-modify-write
        testreg.SetWriteRegisterCallback(WriteCacheFmt16WriteRegisterSim);
        testreg.SetReadRegisterCallback(WriteCacheFmt16ReadRegisterSim);

        g_readRegCount = 0;
        g_writeRegCount = 0;
        int32 expected[Num_MSD_PECs];
        memset(&g_testRegSim[0], 0, sizeof(g_testRegSim));
        memset(&expected[0], 0, sizeof(expected));

        MsdChannelIterator i(pgid);
        for (i.Start (); !i.Done (); i.Next ()) {
            expected[i.Channel() >> 4] = 0xF0F0;
            g_testRegSim[i.Channel() >> 4] = 0xFFFF;
        }

        mask = 0x0F0F;
        data = 0x0;
        testreg.ClearBits(pgid, mask);
        testreg.Write();
        TestInt(0, "RegWriteCache: Clear same bits: write count", g_writeRegCount, actSites.NumberOfSites());
        TestInt(0, "RegWriteCache: Clear same bits: read count", g_readRegCount, actSites.NumberOfSites());

        for (int ii = 0; ii < Num_MSD_PECs; ii++) {
            sprintf(buff, "RegWriteCache: Clear same bits: PEC %d result", ii);
            TestInt(0, buff, g_testRegSim[ii], expected[ii], "0x%x");
        }
    }

    // Set bits on even channels
    {
        RegWriteCache testreg(TESTREG, 16, true); // enable read-modify-write
        testreg.SetWriteRegisterCallback(WriteCacheFmt16WriteRegisterSim);
        testreg.SetReadRegisterCallback(WriteCacheFmt16ReadRegisterSim);

        g_readRegCount = 0;
        g_writeRegCount = 0;
        int32 expected[Num_MSD_PECs];
        memset(&g_testRegSim[0], 0, sizeof(g_testRegSim));
        memset(&expected[0], 0, sizeof(expected));

        pgid = EVm_CreatePgid("0,2,4,6,8,10,12,14");
        MsdChannelIterator i(pgid);
        for (i.Start (); !i.Done (); i.Next ()) {
            expected[i.Channel() >> 4] = 0x5555;
            shift = (i.Channel() & 0x0F);
            mask =  1 << shift;
            data = 1 << shift;
            testreg.SetBits(i.Channel(),mask,data);
        }

        testreg.Write();
        TestInt(0, "RegWriteCache: Set even bits: write count", g_writeRegCount, actSites.NumberOfSites());
        TestInt(0, "RegWriteCache: Set even bits: read count", g_readRegCount, actSites.NumberOfSites());

        for (int ii = 0; ii < Num_MSD_PECs; ii++) {
            sprintf(buff, "RegWriteCache: WriteRegister sim set even bits: PEC %d result", ii);
            TestInt(0, buff, g_testRegSim[ii], expected[ii], "0x%x");
        }
    }

    // Set bits on odd channels with mask
    {
        RegWriteCache testreg(TESTREG, 16, true); // enable read-modify-write
        testreg.SetWriteRegisterCallback(WriteCacheFmt16WriteRegisterSim);
        testreg.SetReadRegisterCallback(WriteCacheFmt16ReadRegisterSim);

        g_readRegCount = 0;
        g_writeRegCount = 0;
        int32 expected[Num_MSD_PECs];
        memset(&g_testRegSim[0], 0, sizeof(g_testRegSim));
        memset(&expected[0], 0, sizeof(expected));

        pgid = EVm_CreatePgid("1,3,5,7,9,11,13,15");
        MsdChannelIterator i(pgid);
        for (i.Start (); !i.Done (); i.Next ()) {
            expected[i.Channel() >> 4] = 0xAAAA;
            shift = (i.Channel() & 0x0F);
            mask =  1 << shift;
            data = 0xFFFFFFFF;
            testreg.SetBits(i.Channel(),mask,data);
        }

        testreg.Write();
        TestInt(0, "RegWriteCache: Set odd bits mask: write count", g_writeRegCount, actSites.NumberOfSites());
        TestInt(0, "RegWriteCache: Set odd bits mask: read count", g_readRegCount, actSites.NumberOfSites());

        for (int ii = 0; ii < Num_MSD_PECs; ii++) {
            sprintf(buff, "RegWriteCache: Set odd bits mask: PEC %d result", ii);
            TestInt(0, buff, g_testRegSim[ii], expected[ii], "0x%x");
        }
    }

    // "Random" 2 bit read-write test
    {
        RegWriteCache testRegWrite(TESTREG, 16, true); // enable read-modify-write
        testRegWrite.SetWriteRegisterCallback(WriteCacheFmt16WriteRegisterSim);
        testRegWrite.SetReadRegisterCallback(WriteCacheFmt16ReadRegisterSim);

        g_readRegCount = 0;
        g_writeRegCount = 0;
        int32 expected[Num_MSD_PECs];
        memset(&g_testRegSim[0], 0, sizeof(g_testRegSim));
        memset(&expected[0], 0, sizeof(expected));

        pgid = EVm_CreatePgid("1,5,6,8,11,13,14,15");
        // For channel c set bits (c) and (31 - c)
        {
            MsdChannelIterator i(pgid);
            for (i.Start (); !i.Done (); i.Next ()) {
                expected[i.Channel() >> 4] = 0x4697E962;
                shift = (i.Channel() & 0x0F);
                mask =  (1 << shift) | (1 << (31 - shift));
                data = 0xFFFFFFFF;
                testRegWrite.SetBits(i.Channel(), mask, data);
            }
        }

        testRegWrite.Write();
        TestInt(0, "RegWriteCache: Rnd 2 bit write masked: write count", g_writeRegCount, actSites.NumberOfSites());
        TestInt(0, "RegWriteCache: Rnd 2 bit write masked: read count", g_readRegCount, actSites.NumberOfSites());

        for (int ii = 0; ii < Num_MSD_PECs; ii++) {
            sprintf(buff, "RegWriteCache: Rnd 2 bit write masked: PEC %d result", ii);
            TestInt(0, buff, g_testRegSim[ii], expected[ii], "0x%x");
        }

        RegReadCache testRegRead(TESTREG, 16);
        testRegRead.SetWriteRegisterCallback(WriteCacheFmt16WriteRegisterSim);
        testRegRead.SetReadRegisterCallback(WriteCacheFmt16ReadRegisterSim);
        g_readRegCount = 0;
        g_writeRegCount = 0;
        testRegRead.Read(pgid, regValues);
        TestInt(0, "RegWriteCache: Rnd 2 bit read: write count", g_writeRegCount, 0);
        TestInt(0, "RegWriteCache: Rnd 2 bit read: read count", g_readRegCount, actSites.NumberOfSites());

        {
            MsdChannelIterator i(pgid);
            for (i.Start (); !i.Done (); i.Next ()) {
                sprintf(buff, "RegWriteCache: ReadRegister sim test data: pin %d site %d chan %d", (int)i.Pin(), i.Site(), i.Channel());
                TestInt(0, buff, regValues[i.PinIndex()][i.Site()], expected[i.Channel() >> 4], "0x%x");
            }
        }
    }
}

extern "C" TESTAPP_API void TestRestRegWriteCacheFmt4()
{
    char buff[512];
    EV_Pgid pgid = EVm_CreatePgid("0..15");

    ev_SiteInfo actSites( MSDGetSiteInfo(MSD_ACTIVE_SITES) );

    int numPins = pgid.NumPins();
    TestInt(0, "RegWriteCache FMT004: pin count", numPins, 16);
    ev_multi_int32* regValues = new ev_multi_int32[numPins];

    int32 mask;
    int32 shift;
    int32 data;
    // Test read register simulator for this test
    {
        RegReadCache testreg(_CPAIFC4, 4);
        testreg.SetReadRegisterCallback(WriteCacheFmt16ReadRegisterSim);

        g_readRegCount = 0;
        memset(&g_testRegSim[0], 0, sizeof(g_testRegSim));

        testreg.Read(pgid, regValues);
        TestInt(0, "RegWriteCache FMT004: ReadRegister sim test clear: read count", g_readRegCount, actSites.NumberOfSites() * 4);

        MsdChannelIterator i(pgid);
        for (i.Start(); !i.Done(); i.Next()) {
            sprintf(buff, "RegWriteCache FMT004: ReadRegister sim test clear: pin %d site %d chan %", (int)i.Pin(), i.Site(), i.Channel());
            TestInt(0, buff, regValues[i.PinIndex()][i.Site()], 0);
        }
    }

    {
        RegReadCache testreg(_CPAIFC4, 4);
        testreg.SetReadRegisterCallback(WriteCacheFmt4ReadRegisterSim);

        g_readRegCount = 0;
        for (int ii = 0; ii < Num_MSD_Pins / 4; ii++) 
            g_testRegSim[ii] = ii;

        testreg.Read(pgid, regValues);
        TestInt(0, "RegWriteCache FMT004: ReadRegister sim test data: read count", g_readRegCount, actSites.NumberOfSites() * 4);

        MsdChannelIterator i(pgid);
        for (i.Start(); !i.Done(); i.Next()) {
            sprintf(buff, "RegWriteCache FMT004: ReadRegister sim test data: pin %d site %d chan %", (int)i.Pin(), i.Site(), i.Channel());
            TestInt(0, buff, regValues[i.PinIndex()][i.Site()], i.Channel() >> 2);
        }
    }

    // Write same value to all registers
    {
        RegWriteCache testreg(_CPAIFC4, 4, false); // no read-modify-write
        testreg.SetWriteRegisterCallback(WriteCacheFmt4WriteRegisterSim);

        g_readRegCount = 0;
        g_writeRegCount = 0;
        memset(&g_testRegSim[0], 0, sizeof(g_testRegSim));

        mask = 0xFFFF;
        data = 0xFFFF;
        testreg.SetBits(pgid, mask, data);
        testreg.Write();
        TestInt(0, "RegWriteCache FMT004: Set same bits: write count", g_writeRegCount, actSites.NumberOfSites() * 4);

        int32 expected[Num_MSD_Pins / 4];
        memset(&expected[0], 0, sizeof(expected));
        MsdChannelIterator i(pgid);
        for (i.Start (); !i.Done (); i.Next ()) 
            expected[i.Channel() >> 2] = 0xFFFF;

        for (int ii = 0; ii < Num_MSD_Pins / 4; ii++) {
            sprintf(buff, "RegWriteCache FMT004: Set same bits: PatGen %d result", ii);
            TestInt(0, buff, g_testRegSim[ii], expected[ii], "0x%x");
        }
    }

    // Clear select bits
    {
        RegWriteCache testreg(_CPAIFC4, 4, true); // enable read-modify-write
        testreg.SetWriteRegisterCallback(WriteCacheFmt4WriteRegisterSim);
        testreg.SetReadRegisterCallback(WriteCacheFmt4ReadRegisterSim);

        g_readRegCount = 0;
        g_writeRegCount = 0;
        int32 expected[Num_MSD_Pins / 4];
        memset(&g_testRegSim[0], 0, sizeof(g_testRegSim));
        memset(&expected[0], 0, sizeof(expected));

        MsdChannelIterator i(pgid);
        for (i.Start (); !i.Done (); i.Next ()) {
            expected[i.Channel() >> 2] = 0xF0F0;
            g_testRegSim[i.Channel() >> 2] = 0xFFFF;
        }

        mask = 0x0F0F;
        data = 0x0;
        testreg.ClearBits(pgid, mask);
        testreg.Write();
        TestInt(0, "RegWriteCache FMT004: Clear same bits: write count", g_writeRegCount, actSites.NumberOfSites() * 4);
        TestInt(0, "RegWriteCache FMT004: Clear same bits: read count", g_readRegCount, actSites.NumberOfSites() * 4);

        for (int ii = 0; ii < Num_MSD_Pins / 4; ii++) {
            sprintf(buff, "RegWriteCache FMT004: Clear same bits: PatGen %d result", ii);
            TestInt(0, buff, g_testRegSim[ii], expected[ii], "0x%x");
        }
    }

    // Set bits on even channels
    {
        RegWriteCache testreg(_CPAIFC4, 4, true); // enable read-modify-write
        testreg.SetWriteRegisterCallback(WriteCacheFmt4WriteRegisterSim);
        testreg.SetReadRegisterCallback(WriteCacheFmt4ReadRegisterSim);

        g_readRegCount = 0;
        g_writeRegCount = 0;
        int32 expected[Num_MSD_Pins / 4];
        memset(&g_testRegSim[0], 0, sizeof(g_testRegSim));
        memset(&expected[0], 0, sizeof(expected));

        pgid = EVm_CreatePgid("0,2,4,6,8,10,12,14");
        MsdChannelIterator i(pgid);
        for (i.Start (); !i.Done (); i.Next ()) {
            expected[i.Channel() >> 2] = 0x05;
            shift = (i.Channel() & 0x03);
            mask =  1 << shift;
            data = 1 << shift;
            testreg.SetBits(i.Channel(),mask,data);
        }

        testreg.Write();
        TestInt(0, "RegWriteCache FMT004: Set even bits: write count", g_writeRegCount, actSites.NumberOfSites() * 4);
        TestInt(0, "RegWriteCache FMT004: Set even bits: read count", g_readRegCount, actSites.NumberOfSites() * 4);

        for (int ii = 0; ii < Num_MSD_Pins / 4; ii++) {
            sprintf(buff, "RegWriteCache FMT004: WriteRegister sim set even bits: PatGen %d result", ii);
            TestInt(0, buff, g_testRegSim[ii], expected[ii], "0x%x");
        }
    }

    // Set bits on odd channels with mask
    {
        RegWriteCache testreg(_CPAIFC4, 4, true); // enable read-modify-write
        testreg.SetWriteRegisterCallback(WriteCacheFmt4WriteRegisterSim);
        testreg.SetReadRegisterCallback(WriteCacheFmt4ReadRegisterSim);

        g_readRegCount = 0;
        g_writeRegCount = 0;
        int32 expected[Num_MSD_Pins / 4];
        memset(&g_testRegSim[0], 0, sizeof(g_testRegSim));
        memset(&expected[0], 0, sizeof(expected));

        pgid = EVm_CreatePgid("1,3,5,7,9,11,13,15");
        MsdChannelIterator i(pgid);
        for (i.Start (); !i.Done (); i.Next ()) {
            expected[i.Channel() >> 2] = 0xA;
            shift = (i.Channel() & 0x03);
            mask =  1 << shift;
            data = 0xFFFFFFFF;
            testreg.SetBits(i.Channel(),mask,data);
        }

        testreg.Write();
        TestInt(0, "RegWriteCache FMT004: Set odd bits mask: write count", g_writeRegCount, actSites.NumberOfSites() * 4);
        TestInt(0, "RegWriteCache FMT004: Set odd bits mask: read count", g_readRegCount, actSites.NumberOfSites() * 4);

        for (int ii = 0; ii < Num_MSD_Pins / 4; ii++) {
            sprintf(buff, "RegWriteCache FMT004: Set odd bits mask: PatGen %d result", ii);
            TestInt(0, buff, g_testRegSim[ii], expected[ii], "0x%x");
        }
    }

    {
        RegWriteCache testreg(_CPAIFC4, 4, false); // disable read-modify-write
        testreg.SetWriteRegisterCallback(WriteCacheFmt4WriteRegisterSim);
        testreg.SetReadRegisterCallback(WriteCacheFmt4ReadRegisterSim);

        g_readRegCount = 0;
        g_writeRegCount = 0;
        int32 expected[Num_MSD_Pins / 4];
        memset(&g_testRegSim[0], 0, sizeof(g_testRegSim));
        memset(&expected[0], 0, sizeof(expected));

        pgid = EVm_CreatePgid("0,1,2,3, 8,9,10,11");
        MsdChannelIterator i(pgid);
        for (i.Start (); !i.Done (); i.Next ()) {
            expected[i.Channel() >> 2] = 0x0F0F0F0F;
            shift = (i.Channel() & 0x03) << 3; // 8 bits per channel
            mask =  0x0F << shift; // set lower 4 bits per register
            data = 0xFFFFFFFF;
            testreg.SetBits(i.Channel(),mask,data);
        }

        testreg.Write();
        TestInt(0, "RegWriteCache FMT004: 2 PatGen 4 bit mask write: write count", g_writeRegCount, actSites.NumberOfSites() * 2);
        TestInt(0, "RegWriteCache FMT004: 2 PatGen 4 bit mask write: read count", g_readRegCount, 0);

        for (int ii = 0; ii < Num_MSD_Pins / 4; ii++) {
            sprintf(buff, "RegWriteCache FMT004: 2 PatGen 4 bit mask write: PatGen %d result", ii);
            TestInt(0, buff, g_testRegSim[ii], expected[ii], "0x%x");
        }
    }

    {
        RegWriteCache testreg(_CPAIFC4, 4, false); // disable read-modify-write
        testreg.SetWriteRegisterCallback(WriteCacheFmt4WriteRegisterSim);
        testreg.SetReadRegisterCallback(WriteCacheFmt4ReadRegisterSim);

        g_readRegCount = 0;
        g_writeRegCount = 0;
        int32 expected[Num_MSD_Pins / 4];
        memset(&g_testRegSim[0], 0, sizeof(g_testRegSim));
        memset(&expected[0], 0, sizeof(expected));
        int32 expected_template[4] = {0x0F0F000F, 0x00000000, 0x0F000F0F, 0x00000000}; 

        pgid = EVm_CreatePgid("0,2,3, 8,9,11");
        MsdChannelIterator i(pgid);
        for (i.Start (); !i.Done (); i.Next ()) {
            expected[i.Channel() >> 2] = expected_template[(i.Channel() & 0x0F) >> 2];
            shift = (i.Channel() & 0x03) << 3; // 8 bits per channel
            mask =  0x0F << shift; // set lower 4 bits per register
            data = 0xFFFFFFFF;
            testreg.SetBits(i.Channel(),mask,data);
        }

        testreg.Write();
        TestInt(0, "RegWriteCache FMT004: 2 PatGen 4 bit mask write 2: write count", g_writeRegCount, actSites.NumberOfSites() * 2);
        TestInt(0, "RegWriteCache FMT004: 2 PatGen 4 bit mask write 2: read count", g_readRegCount, 0);

        for (int ii = 0; ii < Num_MSD_Pins / 4; ii++) {
            sprintf(buff, "RegWriteCache FMT004: 2 PatGen 4 bit mask write 2: PatGen %d result", ii);
            TestInt(0, buff, g_testRegSim[ii], expected[ii], "0x%x");
        }
    }

    // "Random" 4 bit read-write test
    {
        RegWriteCache testRegWrite(_CPAIFC4, 4, true); // enable read-modify-write
        testRegWrite.SetWriteRegisterCallback(WriteCacheFmt4WriteRegisterSim);
        testRegWrite.SetReadRegisterCallback(WriteCacheFmt4ReadRegisterSim);

        g_readRegCount = 0;
        g_writeRegCount = 0;
        int32 expected[Num_MSD_Pins / 4];
        int32 expected_template[4] = {0x00000000, 0x66000066, 0x99000099, 0x770000EE}; 
        
        memset(&g_testRegSim[0], 0, sizeof(g_testRegSim));
        memset(&expected[0], 0, sizeof(expected));

        pgid = EVm_CreatePgid("5,6, 8,11, 13,14,15");
        // For channel c set bits (c) , (c+4) , (27-c) (31 - c), c is in 0..3
        {
            MsdChannelIterator i(pgid);
            for (i.Start (); !i.Done (); i.Next ()) {
                expected[i.Channel() >> 2 ] = expected_template[(i.Channel() & 0x0F) >> 2]; // pins 1..4
                shift = (i.Channel() & 0x03);
                mask =  (1 << shift) | (1 << (31 - shift)) | (1 << (27 - shift)) | (1 << (shift + 4));
                data = 0xFFFFFFFF;
                testRegWrite.SetBits(i.Channel(), mask, data);
            }
        }

        testRegWrite.Write();
        TestInt(0, "RegWriteCache FMT004: Rnd 4 bit write masked: write count", g_writeRegCount, actSites.NumberOfSites() * 3);
        TestInt(0, "RegWriteCache FMT004: Rnd 4 bit write masked: read count", g_readRegCount, actSites.NumberOfSites() * 3);

        for (int ii = 0; ii < Num_MSD_Pins / 4; ii++) {
            sprintf(buff, "RegWriteCache FMT004: Rnd 4 bit write masked: PatGen %d result", ii);
            TestInt(0, buff, g_testRegSim[ii], expected[ii], "0x%x");
        }

        RegReadCache testRegRead(_CPAIFC4, 4);
        testRegRead.SetWriteRegisterCallback(WriteCacheFmt4WriteRegisterSim);
        testRegRead.SetReadRegisterCallback(WriteCacheFmt4ReadRegisterSim);
        g_readRegCount = 0;
        g_writeRegCount = 0;
        testRegRead.Read(pgid, regValues);
        TestInt(0, "RegWriteCache FMT004: Rnd 4 bit read: write count", g_writeRegCount, 0);
        TestInt(0, "RegWriteCache FMT004: Rnd 4 bit read: read count", g_readRegCount, actSites.NumberOfSites() * 3);

        {
            MsdChannelIterator i(pgid);
            for (i.Start (); !i.Done (); i.Next ()) {
                sprintf(buff, "RegWriteCache FMT004: Rnd 4 bit read pin %d site %d chan %d", (int)i.Pin(), i.Site(), i.Channel());
                TestInt(0, buff, regValues[i.PinIndex()][i.Site()], expected[i.Channel() >> 2], "0x%x");
            }
        }
    }
}

