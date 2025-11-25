////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2012
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////

#undef TC
#undef V3
#include <boost/foreach.hpp>
#include <STDFv4Reader.h>

#include "unit_test/LtxSutMacros.h"
#include "TestProg.hxx"
#include "dlfcn.h"
#include "UtlDatalogMethod.h"
#include "Unison.h"
#include "BaseObjSupport.h"

#include <dev/UTL_ModelSupport.h>

#include <sstream>

namespace stdf = LTXC::STDFv4;

//-----------------------------------------------------------------------------
TEST (Datalog)
{
    std::stringstream strm;

    // enable datalog
    EV_CURTP -> SetDlogFilter(EV_FILTER_ON);

    std::ofstream out("DatalogTestSTDF.std");
    UTLDatalogMethod::SetOutputStream(0, out);
    UTLDatalogMethod::SetOutputStream(1, strm);
    UTLDatalogMethod::EnableDatalogMethod(0, true, false);
    UTLDatalogMethod::EnableDatalogMethod(1, true, false);

    UTLDatalogMethod::DoStartOfTest();
    stdf::Reader reader(strm);
    
    stdf::Reader::record_ptr_type cur;
    bool found_SDR = false;
    while (!reader.eof() && (cur = reader.NextRecord()))
    {
	if (cur->Type() == stdf::Record::DTR) 
	{
	    CHECK(0); // Not suppose to get here.  No DTR records unless above 255 pins.
	}

	// Get SDR Record
	// Should have an SDR record if sites are less than 256
	if (cur->Type() == stdf::Record::SDR) {
	    const stdf::SDR_struct & ref = cur->Get<stdf::SDR_struct>();
	    stdf::_kxu1 siteList = ref.SITE_NUM;
	    CHECK_EQUAL(siteList.size(), ref.SITE_CNT);
	    CHECK_EQUAL(1, ref.HEAD_NUM);
	    found_SDR = true;
	}
    }
    CHECK(found_SDR);
    reader.strm().clear();

    // SPR146604
    // UTL_VOID_VALUE not working correctly with the RES_SCAL
    // 146646 - OPT_FLAG not set correctly, should be able to reenable the checks when merged
    {
        PinML pins("ChanA4Pin");
        CHECK(pins.Valid());

        FloatM1D min(4),max(4,42),m1d(4);
        BoolM1D ORFail(2, false);
        min[SITE_1][0] = 10;
        min[SITE_1][1] = UTL_VOID_VALUE;
        min[SITE_1][2] = 20;
        min[SITE_1][3] = UTL_VOID_VALUE;

        max[SITE_1][0] = UTL_VOID_VALUE;
        max[SITE_1][1] = 20;
        max[SITE_1][2] = 30;
        max[SITE_1][3] = UTL_VOID_VALUE;

        min[SITE_2][0] = UTL_VOID_VALUE;
        min[SITE_2][1] = 30;
        min[SITE_2][2] = 40;
        min[SITE_2][3] = UTL_VOID_VALUE;

        max[SITE_2][0] = 40;
        max[SITE_2][1] = UTL_VOID_VALUE;
        max[SITE_2][2] = 50;
        max[SITE_2][3] = UTL_VOID_VALUE;

        m1d[SITE_1][0] = 45; // 10 / VOID
        m1d[SITE_1][1] = 15; // VOID / 20
        m1d[SITE_1][2] = 25; // 20 / 30
        m1d[SITE_1][3] = 99; // VOID / VOID

        m1d[SITE_2][0] = 15; // VOID / 40
        m1d[SITE_2][1] = 82; // 30 / VOID
        m1d[SITE_2][2] = 45; // 40 / 50
        m1d[SITE_2][3] = 68; // VOID / VOID

        
	// re-install the datalog methods
	extern void ev_connect_dlmid();
	ev_connect_dlmid();
	UTLDatalogMethod::EnableDatalogMethod(0, true, false);
	UTLDatalogMethod::EnableDatalogMethod(1, true, false);

        UTL_DLOG::Value(pins, m1d, min, max, "V", "Pass1", "Pass_10MHz", ORFail, 10);
    
        unsigned val = 0;
        while (!reader.eof() && (cur = reader.NextRecord()))
        {
            CHECK_EQUAL(cur->Type(), stdf::Record::PTR);
            const stdf::PTR_struct & ref = cur->Get<stdf::PTR_struct>();

            SITE site = static_cast<SITE>(ref.SITE_NUM);

            CHECK_EQUAL(ref.RES_SCAL, 0);
            CHECK_EQUAL(ref.RESULT, m1d[site][val%4]);

            //std::cout << "4: " << ref.OPT_FLAG.test(4) << std::endl;
            //std::cout << "5: " << ref.OPT_FLAG.test(5) << std::endl;
            //std::cout << "6: " << ref.OPT_FLAG.test(6) << std::endl;
            //std::cout << "7: " << ref.OPT_FLAG.test(7) << std::endl;

            if (min[site][val%4] != UTL_VOID_VALUE)
                CHECK_EQUAL(ref.LO_LIMIT, min[site][val%4]);
            //else
                //CHECK(!ref.OPT_FLAG.test(4) && ref.OPT_FLAG.test(6));

            if (max[site][val%4] != UTL_VOID_VALUE)
                CHECK_EQUAL(ref.HI_LIMIT, max[site][val%4]);
            //else
                //CHECK(!ref.OPT_FLAG.test(5) && ref.OPT_FLAG.test(7));
            
            CHECK_EQUAL(ref.UNITS, "V");

            ++val;
        }
    }

    // Get an FTR record and Verify TEST_FLG bit 1 is 0.  SPR 158604
    reader.strm().clear();
    STDFV4_FTR FTR;
    int nsites;
    const SITE *sites = utl_Sites::GetActiveSites(nsites);
    const SITE site = sites[0];
    FTR.SetContext(site, 1);
    STDFV4Interface::Write(FTR);
    while (!reader.eof() && (cur = reader.NextRecord()))
    {
	// Get FTR Records
	if (cur->Type() == stdf::Record::FTR) {
	    const stdf::FTR_struct & ref = cur->Get<stdf::FTR_struct>();
	    // fprintf(stdout, "FTR: TEST_FLG 0x%X\n", ref.TEST_FLG);
	    CHECK_EQUAL(0xFD, (ref.TEST_FLG & 0xFF));
	}
    }

    UTLDatalogMethod::DoSummary(false);

    UTLDatalogMethod::ClearOutputStream(0);
    UTLDatalogMethod::ClearOutputStream(1);
}

namespace LTXC
{
    extern bool GetR4FromBasicVar(const UTL::BasicVar &value, float &val);
}

TEST (GetR4FromBasicVar)
{
    float value = 1;

    CHECK_EQUAL(LTXC::GetR4FromBasicVar(UTL_VOID, value), false);
    CHECK_EQUAL(0, value);

    UTL::UnsignedS uint = INT_MAX;
    CHECK_EQUAL(LTXC::GetR4FromBasicVar(uint, value), true);
    CHECK_EQUAL((float)uint, value);

    uint += 1; // SPR 189916
    CHECK_EQUAL(LTXC::GetR4FromBasicVar(uint, value), true);
    CHECK_EQUAL((float)uint, value);

    UTL::IntS sint = -1;
    CHECK_EQUAL(LTXC::GetR4FromBasicVar(sint, value), true);
    CHECK_EQUAL((float)sint, value);
}


//-----------------------------------------------------------------------------
bool init ()
{
    CompilePatterns("DLOGTestSUT.una", "D96");

    return true;
}

//-----------------------------------------------------------------------------
bool setupDlog ()
{
    // setup UnisonDatalog:ASCII datalog
    BaseSymbol * mid = TR_FindSymbol("UnisonDatalog", EV_MID_DATALOG_METHOD);
    if (!mid)
    {
        std::cout << "Cannot find 'UnisonDatalog'" << std::endl;
        return false;
    }
    EV_CURTP -> GetUTLDlogImmediate()[0] = *(UTL_DatalogMethod *)mid;
    EV_CURTP -> GetUTLDlogFormatNames()[0].strcpy("STDFV4", BASE_SHMINFO);
    EV_CURTP -> GetUTLDlogImmediate()[1] = *(UTL_DatalogMethod *)mid;
    EV_CURTP -> GetUTLDlogFormatNames()[1].strcpy("STDFV4", BASE_SHMINFO);

    // sync datalog records setup above
    extern void utl_install_dlmid();
    utl_install_dlmid();

    return true;
}

//-----------------------------------------------------------------------------
LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP ("DLOGTestSUT.una", init, setupDlog);


