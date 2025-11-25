////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2012
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////

#undef TC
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

static const int UT_STDF_MAX_SITE = 256; // SPR 158396
static const int UT_STDF_HEAD_SKIP = 16; // SPR 158396
static const int UT_STDF_SITE_GRP = UT_STDF_MAX_SITE - 1; 


//-----------------------------------------------------------------------------
TEST (Datalog)
{
    std::stringstream strm;

    // enable datalog
    EV_CURTP -> SetDlogFilter(EV_FILTER_ON);

    std::ofstream out("DatalogTestSTDF_1024Sites.std");
    UTLDatalogMethod::SetOutputStream(0, out);
    UTLDatalogMethod::SetOutputStream(1, strm);
    UTLDatalogMethod::EnableDatalogMethod(0, true, false);
    UTLDatalogMethod::EnableDatalogMethod(1, true, false);
    UTLDatalogMethod::SetupDatalogEnables();

    UTLDatalogMethod::DoStartOfTest();

    // These are the number of recs for each type of record that should come out.
    const int DTR_Recs = 5;
    const int SDR_Recs = 0;
    const int PMR_Recs = 13312;
    const int PIR_Recs = 1024;
    const int PTR_Recs = 1024;
    const int MPR_Recs = 1024;
    const int FTR_Recs = 1024;
    const int PRR_Recs = 1024;
    const int TSR_Recs = 1025;
    const int HBR_Recs = 2050;
    const int SBR_Recs = 2050;
    const int PCR_Recs = 1025;

    //These are the actual number of recs for each type of record 
    int DTR_Recs_act = 0;
    int SDR_Recs_act = 0;
    int PMR_Recs_act = 0;
    int PIR_Recs_act = 0;
    int PTR_Recs_act = 0;
    int MPR_Recs_act = 0;
    int FTR_Recs_act = 0;
    int PRR_Recs_act = 0;
    int TSR_Recs_act = 0;
    int HBR_Recs_act = 0;
    int SBR_Recs_act = 0;
    int PCR_Recs_act = 0;

    stdf::Reader reader(strm);
    stdf::Reader::record_ptr_type cur;
    const int NumPins = 13;  // P000 thru P012
    const int NumBins = 2;
    int ii=0; // will be reset to 0 for every set of records.

    while (!reader.eof() && (cur = reader.NextRecord()))
    {
	// Get DTR records
	if (cur->Type() == stdf::Record::DTR) {
	    const stdf::DTR_struct & ref = cur->Get<stdf::DTR_struct>();
	    std::string txt(ref.TEXT_DAT);
	    std::stringstream strm;
	    strm << "{'TYPE':'ESC','HEAD_NUM':" << (( DTR_Recs_act * UT_STDF_HEAD_SKIP) + 1) << ",'SITE_OFFSET':" << ( DTR_Recs_act * UT_STDF_MAX_SITE) << "}";	    
	    fprintf(stdout, "DTR: %s\n", strm.str().c_str());
	    CHECK_EQUAL(0, txt.compare(strm.str()));
	    DTR_Recs_act++;
	}

	// Get SDR Record
	// No SDR record if sites are greater than 255
	if (cur->Type() == stdf::Record::SDR) {
	    const stdf::SDR_struct & ref = cur->Get<stdf::SDR_struct>();
	    stdf::_kxu1 siteList = ref.SITE_NUM;
	    CHECK_EQUAL(siteList.size(), ref.SITE_CNT);
	    CHECK_EQUAL(1, ref.HEAD_NUM);
	    SDR_Recs_act++;
	}
	
	// Get PMR Records
	// Head 1 only has sites 1-255.
	// All other heads have sites 0-255.
	// 13 pins * 255 sites = 3115 records.
	if (cur->Type() == stdf::Record::PMR) {
	    const stdf::PMR_struct & ref = cur->Get<stdf::PMR_struct>();
	    int index = PMR_Recs_act + 1;
	    int head_num = (index < (UT_STDF_SITE_GRP * NumPins) + 1) ? 1 : (((((PMR_Recs_act - (UT_STDF_SITE_GRP * NumPins)) / NumPins) / UT_STDF_MAX_SITE) * UT_STDF_HEAD_SKIP) + (1 + UT_STDF_HEAD_SKIP));	
	    int site_num = (((PMR_Recs_act / NumPins) + 1) & UT_STDF_SITE_GRP);
	    // fprintf(stdout, "index: %d head: %d site: %d %d\n", index, head_num, site_num, PMR_Recs_act-3315);
	    CHECK_EQUAL(index, ref.PMR_INDX);
	    CHECK_EQUAL(head_num, (int)ref.HEAD_NUM);
	    CHECK_EQUAL(site_num, (int)ref.SITE_NUM);
	    PMR_Recs_act++;
	}

	// Get PIR Records
	if (cur->Type() == stdf::Record::PIR) {
	    const stdf::PIR_struct & ref = cur->Get<stdf::PIR_struct>();
	    int head_num = (PIR_Recs_act < UT_STDF_SITE_GRP) ?  (((((PIR_Recs_act)) / UT_STDF_MAX_SITE) * UT_STDF_HEAD_SKIP) + 1) :
		((((PIR_Recs_act - UT_STDF_SITE_GRP) / UT_STDF_MAX_SITE) * UT_STDF_HEAD_SKIP) + (1 + UT_STDF_HEAD_SKIP));
	    int site_num = ((PIR_Recs_act + 1) & UT_STDF_SITE_GRP);
	    //	    fprintf(stdout, "PIR: head: %d site: %d\n", head_num, site_num);
	    CHECK_EQUAL(head_num, (int)ref.HEAD_NUM);
	    CHECK_EQUAL(site_num, (int)ref.SITE_NUM);
	    PIR_Recs_act++;
	}
    }	    

    reader.strm().clear();
    PinML pins("ChanA4Pin");
    CHECK(pins.Valid());

    FloatM1D min(4,20),max(4,40),m1d(4,30);
    BoolM1D ORFail(2, false);

    UTL_DLOG::Value(pins, m1d, min, max, "V", "Pass1", "FailMTD", ORFail, 10);
    
    while (!reader.eof() && (cur = reader.NextRecord()))
    {
	// Get MPR Records
	if (cur->Type() == stdf::Record::MPR) {
	    const stdf::MPR_struct & ref = cur->Get<stdf::MPR_struct>();
	    int head_num = (MPR_Recs_act < UT_STDF_SITE_GRP) ?  (((MPR_Recs_act / UT_STDF_MAX_SITE) * UT_STDF_HEAD_SKIP) + 1) :
		((((MPR_Recs_act - UT_STDF_SITE_GRP) / UT_STDF_MAX_SITE) * UT_STDF_HEAD_SKIP) + (1 + UT_STDF_HEAD_SKIP));
	    int site_num = ((MPR_Recs_act + 1) & UT_STDF_SITE_GRP);
	    // fprintf(stdout, "MPR: head: %d site: %d\n", head_num, site_num);
	    CHECK_EQUAL(head_num, (int)ref.HEAD_NUM);
	    CHECK_EQUAL(site_num, (int)ref.SITE_NUM);
	    MPR_Recs_act++;
	}
    }

    // Cannot get STDF records from functional.
    // A pattern needs to execute and that doesn't happen in simulate.
    reader.strm().clear();
    STDFV4_FTR FTR;
    int nsites;
    const SITE *sites = utl_Sites::GetActiveSites(nsites);
    for (int ii = 0; ii < nsites; ii++) {
	const SITE site = sites[ii];
	FTR.SetContext(site, 1);
	STDFV4Interface::Write(FTR);
    }
    while (!reader.eof() && (cur = reader.NextRecord()))
    {
	// Get FTR Records
	if (cur->Type() == stdf::Record::FTR) {
	    const stdf::FTR_struct & ref = cur->Get<stdf::FTR_struct>();
	    int head_num = (FTR_Recs_act < UT_STDF_SITE_GRP) ?  (((((FTR_Recs_act)) / UT_STDF_MAX_SITE) * UT_STDF_HEAD_SKIP) + 1) :
		((((FTR_Recs_act - UT_STDF_SITE_GRP) / UT_STDF_MAX_SITE) * UT_STDF_HEAD_SKIP) + (1 + UT_STDF_HEAD_SKIP));
	    int site_num = ((FTR_Recs_act + 1) & UT_STDF_SITE_GRP);
	    // fprintf(stdout, "FTR: head: %d site: %d\n", head_num, site_num);
	    CHECK_EQUAL(head_num, (int)ref.HEAD_NUM);
	    CHECK_EQUAL(site_num, (int)ref.SITE_NUM);
	    FTR_Recs_act++;
	}
    }

    // Now get PTR records.
    reader.strm().clear();
    STDFV4_PTR PTR;
    for (int ii = 0; ii < nsites; ii++) {
	const SITE site = sites[ii];
	PTR.SetContext(site, 1);
	STDFV4Interface::Write(PTR);
    }
    while (!reader.eof() && (cur = reader.NextRecord()))
    {
	// Get PTR Records
	if (cur->Type() == stdf::Record::PTR) {
	    const stdf::PTR_struct & ref = cur->Get<stdf::PTR_struct>();
	    int head_num = (PTR_Recs_act < UT_STDF_SITE_GRP) ?  (((((PTR_Recs_act)) / UT_STDF_MAX_SITE) * UT_STDF_HEAD_SKIP) + 1) :
		((((PTR_Recs_act - UT_STDF_SITE_GRP) / UT_STDF_MAX_SITE) * UT_STDF_HEAD_SKIP) + (1 + UT_STDF_HEAD_SKIP));
	    int site_num = ((PTR_Recs_act + 1) & UT_STDF_SITE_GRP);
	    // fprintf(stdout, "PTR: head: %d site: %d\n", head_num, site_num);
	    CHECK_EQUAL(head_num, (int)ref.HEAD_NUM);
	    CHECK_EQUAL(site_num, (int)ref.SITE_NUM);
	    PTR_Recs_act++;
	}
    }

    reader.strm().clear();
    UTLDatalogMethod::DoEndOfTest();   

    while (!reader.eof() && (cur = reader.NextRecord()))
    {
	// Get PRR Records
	if (cur->Type() == stdf::Record::PRR) {
	    const stdf::PRR_struct & ref = cur->Get<stdf::PRR_struct>();
	    int head_num = (PRR_Recs_act < UT_STDF_SITE_GRP) ?  (((((PRR_Recs_act)) / UT_STDF_MAX_SITE) * UT_STDF_HEAD_SKIP) + 1) :
		((((PRR_Recs_act - UT_STDF_SITE_GRP) / UT_STDF_MAX_SITE) * UT_STDF_HEAD_SKIP) + (1 + UT_STDF_HEAD_SKIP));
	    int site_num = ((PRR_Recs_act + 1) & UT_STDF_SITE_GRP);
	    // fprintf(stdout, "PRR: head: %d site: %d\n", head_num, site_num);
	    CHECK_EQUAL(head_num, (int)ref.HEAD_NUM);
	    CHECK_EQUAL(site_num, (int)ref.SITE_NUM);
	    PRR_Recs_act++;
	}
    }
 
    reader.strm().clear();
    UTLDatalogMethod::DoSummary(false);

    while (!reader.eof() && (cur = reader.NextRecord()))
    {
	// Get TSR Records
	if (cur->Type() == stdf::Record::TSR) {
	    const stdf::TSR_struct & ref = cur->Get<stdf::TSR_struct>();
	    int head_num = (TSR_Recs_act < UT_STDF_SITE_GRP) ?  (((TSR_Recs_act / UT_STDF_MAX_SITE) * UT_STDF_HEAD_SKIP) + 1) :
		((((TSR_Recs_act - UT_STDF_SITE_GRP) / UT_STDF_MAX_SITE) * UT_STDF_HEAD_SKIP) + (1 + UT_STDF_HEAD_SKIP));
	    int site_num = ((TSR_Recs_act + 1) & UT_STDF_SITE_GRP);
	    // fprintf(stdout, "TSR: head: %d site: %d\n", head_num, site_num);
	    int ref_head_num = (int)ref.HEAD_NUM;
	    if (ref_head_num < UT_STDF_SITE_GRP) {// don't check the record where head_num = 255
		CHECK_EQUAL(head_num, ref_head_num);
		CHECK_EQUAL(site_num, (int)ref.SITE_NUM);
	    }
	    else {
		CHECK_EQUAL(UT_STDF_SITE_GRP, ref_head_num);
		CHECK_EQUAL(UT_STDF_SITE_GRP, (int)ref.SITE_NUM);
	    }
	    TSR_Recs_act++;
	}

	// Get HBR Records
	if (cur->Type() == stdf::Record::HBR) {
	    const stdf::HBR_struct & ref = cur->Get<stdf::HBR_struct>();
	    int head_num = (HBR_Recs_act < (UT_STDF_SITE_GRP * NumBins)) ?  (((HBR_Recs_act / NumBins / UT_STDF_MAX_SITE) * UT_STDF_HEAD_SKIP) + 1) :
		((((HBR_Recs_act - (UT_STDF_SITE_GRP * NumBins)) / NumBins / UT_STDF_MAX_SITE) * UT_STDF_HEAD_SKIP) + (1 + UT_STDF_HEAD_SKIP));
	    int site_num = (((HBR_Recs_act / NumBins) + 1) & UT_STDF_SITE_GRP);
	    // fprintf(stdout, "HBR: head: %d site: %d\n", head_num, site_num);
	    int ref_head_num = (int)ref.HEAD_NUM;
	    if (ref_head_num < UT_STDF_SITE_GRP) {// don't check the record where head_num = 255
		CHECK_EQUAL(head_num, ref_head_num);
		CHECK_EQUAL(site_num, (int)ref.SITE_NUM);
	    }
	    else {
		CHECK_EQUAL(UT_STDF_SITE_GRP, ref_head_num);
		CHECK_EQUAL(0, (int)ref.SITE_NUM);
	    }
	    HBR_Recs_act++;
	}

 	// Get SBR Records
	if (cur->Type() == stdf::Record::SBR) {
	    const stdf::SBR_struct & ref = cur->Get<stdf::SBR_struct>();
	    int head_num = (SBR_Recs_act < (UT_STDF_SITE_GRP * NumBins)) ?  (((SBR_Recs_act / NumBins / UT_STDF_MAX_SITE) * UT_STDF_HEAD_SKIP) + 1) :
		((((SBR_Recs_act - (UT_STDF_SITE_GRP * NumBins)) / NumBins / UT_STDF_MAX_SITE) * UT_STDF_HEAD_SKIP) + (1 + UT_STDF_HEAD_SKIP));
	    int site_num = (((SBR_Recs_act / NumBins) + 1) & UT_STDF_SITE_GRP);
	    // fprintf(stdout, "SBR: head: %d site: %d\n", head_num, site_num);
	    int ref_head_num = (int)ref.HEAD_NUM;
	    if (ref_head_num < UT_STDF_SITE_GRP) {// don't check the record where head_num = 255
		CHECK_EQUAL(head_num, ref_head_num);
		CHECK_EQUAL(site_num, (int)ref.SITE_NUM);
	    }
	    else {
		CHECK_EQUAL(UT_STDF_SITE_GRP, ref_head_num);
		CHECK_EQUAL(0, (int)ref.SITE_NUM);
	    }
	    SBR_Recs_act++;
	}

 	// Get PCR Records
	if (cur->Type() == stdf::Record::PCR) {
	    const stdf::PCR_struct & ref = cur->Get<stdf::PCR_struct>();
	    int head_num = (PCR_Recs_act < UT_STDF_SITE_GRP) ?  (((PCR_Recs_act / UT_STDF_MAX_SITE) * UT_STDF_HEAD_SKIP) + 1) :
		((((PCR_Recs_act - UT_STDF_SITE_GRP) / UT_STDF_MAX_SITE) * UT_STDF_HEAD_SKIP) + (1 + UT_STDF_HEAD_SKIP));
	    int site_num = ((PCR_Recs_act + 1) & UT_STDF_SITE_GRP);
	    // fprintf(stdout, "PCR: head: %d site: %d\n", head_num, site_num);
	    int ref_head_num = (int)ref.HEAD_NUM;
	    if (ref_head_num < UT_STDF_SITE_GRP) {// don't check the record where head_num = 255
		CHECK_EQUAL(head_num, ref_head_num);
		CHECK_EQUAL(site_num, (int)ref.SITE_NUM);
	    }
	    else {
		CHECK_EQUAL(UT_STDF_SITE_GRP, ref_head_num);
		CHECK_EQUAL(0, (int)ref.SITE_NUM);
	    }
	    PCR_Recs_act++;
	}
    }
    

    // Check that we have the correct number of records.
    CHECK_EQUAL(DTR_Recs, DTR_Recs_act);
    CHECK_EQUAL(SDR_Recs, SDR_Recs_act);
    CHECK_EQUAL(PMR_Recs, PMR_Recs_act);
    CHECK_EQUAL(PIR_Recs, PIR_Recs_act);
    CHECK_EQUAL(PTR_Recs, PTR_Recs_act);
    CHECK_EQUAL(MPR_Recs, MPR_Recs_act);
    CHECK_EQUAL(FTR_Recs, FTR_Recs_act);
    CHECK_EQUAL(PRR_Recs, PRR_Recs_act);
    CHECK_EQUAL(TSR_Recs, TSR_Recs_act);
    CHECK_EQUAL(HBR_Recs, HBR_Recs_act);
    CHECK_EQUAL(SBR_Recs, SBR_Recs_act);
    CHECK_EQUAL(PCR_Recs, PCR_Recs_act);        

    UTLDatalogMethod::ClearOutputStream(0);
    UTLDatalogMethod::ClearOutputStream(1);
}


//-----------------------------------------------------------------------------
bool init ()
{
    // CompilePatterns("GX1024Site.una");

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
    EV_CURTP -> SetCollectTestSummaryInfo(TRUE);

    // sync datalog records setup above
    extern void utl_install_dlmid();
    utl_install_dlmid();

    return true;
}

//-----------------------------------------------------------------------------
LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP ("GX1024Site.una", init, setupDlog);


