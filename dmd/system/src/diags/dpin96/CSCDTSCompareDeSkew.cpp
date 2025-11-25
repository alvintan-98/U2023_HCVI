/**********************************************************************
 * Module:	CSCCompareSideWideSkew.cpp                                              
 *                                                                    
 * Author:	Ovi Chitayat
 *		Copyright 2007, Credence Systems Corporation              
 *                                                                    
 * Purpose:	This Module contains code to quantify errors associated with
 *		Compare side (as opposed to drive side) Wide (as opposed to
 *		single dpin96) Skew. 
 *                                                                     
 * Notes:	This code developed based on Drive Side Wide skew validation
 *		tool co-developed by Belayneh Z. and M Kanyi.
 **********************************************************************/
#include <iostream>
#include <stdlib.h>
#include <vector>
#include <string>
#include <math.h>
#include <unistd.h>

#include <map>
#include <set>
#include <time.h>
#include <sys/time.h>
#include <cstring>
#include "CSCDTSCompareDeSkew.h"
#include "system/include/diags/dpin96/SdcBoardDiag.h"
#include "system/include/diags/dpin96/CDPin96BoardDiag.h"
#include "CSCDibuDiagBaseClass.h"
#include <fstream>                           //    file stream
#include <sstream>
#define SPE_CONTROLLER_REV2
#include "cd_pg.h"
#include "CSCRelayBoard.h"
#include "CSCCompareLevel.h"

//------------------------------------------------------------------------------
//
using namespace csc;
using namespace std;
using namespace CSC::Services;
using namespace CSC::DMD;
using namespace CSC::Diag;
using namespace Dpin96 ;
using namespace csc_rt ;
using namespace CSC::Services::Dibu;
using namespace CSC::Diag::Dibu;
using LTXC::Cosmos::MicroSecDelay;

#define COMP_WIDE_SKEW_CYCLES 128 
#define DIS_EDGE ((RtTgFmt)0x40)

static double Period = 800e-9;
static SEARCH srch;
static csc::UINT32 Vplist[] = { 1, 0 } ;
static double search_result ;
static CSCDTSCompareDeSkew* pCompareDeSkew = NULL ;

// #define REWRITE

//------------------------------------------------------------------------------
//
CSCDTSCompareDeSkew::CSCDTSCompareDeSkew  ( )
{
	pCompareDeSkew = this ;
}

CSCDTSCompareDeSkew::~CSCDTSCompareDeSkew ( )
{
}

int
CSCDTSCompareDeSkew::setUpUram( void )
{
//  vector<string> instructions;
    pRT->w_rt_asm_init(TRUE);
    pRT->w_rt_asm_uram("    eset=0  fca_rst");
    for ( int i = 1 ; i < COMP_WIDE_SKEW_CYCLES ; i++ )
        pRT->w_rt_asm_uram("    eset=0 fca_en");
    pRT->w_rt_asm_uram("    eset=0  fca_en stop");

	if (pRT->w_rt_asm_load(OMNI, 0)==ERROR)
	{
		my_printf ("Uram assembler error");
		return ERROR;
	}
    return OK; 
}

void CSCDTSCompareDeSkew::searchCallBack(csc::UINT32 * fails )
{
	if (pCompareDeSkew==NULL) return ;
	pCompareDeSkew->compareSideSkewCallBack(fails);       
}
void 
CSCDTSCompareDeSkew::compareSideSkewCallBack (csc::UINT32 *fails)
{
    unsigned int 
        val = (U32)srch.search_val[0],
        ch = srch.vplist[1] ;

    wr2calram(ch, cb_addr, cb_fmt, val);

    pRT->w_rt_pg_set_loop_ctr(OMNI, RT_LC0, COMP_WIDE_SKEW_CYCLES);
    pRT->w_rt_pg_start(OMNI, 0, RT_RST_PG | RT_RST_FP, PG_BURST_UNLIMITED_WAIT);
    pRT->w_rt_tg_get_a_fcnt(srch.vplist, fails);
}

void
CSCDTSCompareDeSkew::initSearch()
{
	srch.search_type = RT_BINARY;       
    srch.low_pass = FALSE ;
	srch.vplist      = Vplist;    
	srch.lo_limit    = 0x100;
	srch.hi_limit    = 0xf00;          
	srch.lsb         = 0.4 ;         
	srch.rule        = COMP_WIDE_SKEW_CYCLES / 2 ;          
	srch.fail_val    = 0x1800; // Search sees a fail, OMNI sees middle of range
	srch.search_val  = & search_result ;
	srch.setup_run = searchCallBack ;
}
void CSCDTSCompareDeSkew::search_EL 
    (const char *desc, teTaskResult &result, double prop_del, double vmid)
{
    UINT32 vpUtil[] = {1, m_uch};
    CSCCompareLevel_single Clvl(pDPIN96, vmid);

    cb_fmt = RT_FMT_EL;
    Clvl.format_levels(allPins, cb_fmt);
    setup_fset(vpUtil, 0, RT_FMT_DL, RT_FMT_DH, DIS_EDGE,  DIS_EDGE);
    search_any(desc, result, prop_del);
}
void CSCDTSCompareDeSkew::search_EH 
    (const char *desc, teTaskResult &result, double prop_del, double vmid)
{
    UINT32 vpUtil[] = {1, m_uch};
    CSCCompareLevel_single Clvl(pDPIN96, vmid);

    cb_fmt = RT_FMT_EH;
    Clvl.format_levels(allPins, cb_fmt);
    setup_fset(vpUtil, 0, RT_FMT_DH, RT_FMT_DL, DIS_EDGE,  DIS_EDGE);
    search_any(desc, result, prop_del);
}
void CSCDTSCompareDeSkew::search_any 
    (const char *desc, teTaskResult &result, double prop_del)
{
    stringstream  sout;

    pRT->w_rt_search(&srch);
    int ch = Vplist[1];
    int rval = (int) (search_result - 0.5 - prop_del * 51.2e9);

    sout << "Chan " << ch << desc ;
    if (search_result == srch.fail_val)
    {
        //SetChannelResult(result = keTR_FAILED, ch);
        sout << -25000 << "**Fail**\n";
    }
    else
    {
        wr2calram(ch, cb_addr, cb_fmt, rval);
        //SetChannelResult(keTR_PASSED, ch);
        sout <<  rval << "\n" ;
    }
    LogMessage(sout, keDCLOG_ALL );
    if (CheckState() == keCMD_STOP)
        throw keTR_ABORTED;
}

void
CSCDTSCompareDeSkew::utilSetTandF(  )
{

    setup_tset(CdTgAllCh, 0, Period, Period/2, Period/2, Period/2, Period/2);
    setup_fset(CdTgAllCh, 0, DIS_EDGE, DIS_EDGE, DIS_EDGE, DIS_EDGE);

    // UINT32 uch = UtilChnlVpin(sigUtil) ;
    UINT32 vpUtil[] = {1, m_uch};
    wr2calram(m_uch, edge2addr(T1), RT_FMT_DH, NOM_DRV_CAL);
    wr2calram(m_uch, edge2addr(T1), RT_FMT_DL, NOM_DRV_CAL);
    wr2calram(m_uch, edge2addr(T2), RT_FMT_DH, NOM_DRV_CAL);
    wr2calram(m_uch, edge2addr(T2), RT_FMT_DL, NOM_DRV_CAL);

    setup_tset(vpUtil, 0, Period, Period /2 -15e-9, 0, 0.75*Period, 0.75*Period);
//  setTset( sigUtil,       0, halfPer, 0, threeFourthPer, threeFourthPer );
}

double
CSCDTSCompareDeSkew::levels()
{
    double vih = 2.0;
    double vil = 0.0;
    double range = 8.0;
    double voh, vol, vihh ;
    vihh = voh = vol = (vih+vil)/2.0 ;

	check_bi_fifo_busy(10);
	pRT->w_rt_vp_set_vp(RT_VP_ALL_CH);
	pRT->w_K2write(IC0, R_IC_CH_REG, allPins);
    
 //   csc::UINT32 signalId = signalIdFor ( SigAllChannel );
    pDPIN96->setVIL( allPins, range, vil );
    pDPIN96->setVIH( allPins, range, vih );
    pDPIN96->setVOL( allPins, range, vol );
    pDPIN96->setVOH( allPins, range, voh );
    pDPIN96->setVIHH( allPins, range, vihh );
    pDPIN96->setDriveModeVIHH( allPins);
    return vihh;
}
bool
CSCDTSCompareDeSkew::deskew_compare()
{
    stringstream  sout;
    teTaskResult overall_result ;
    // CSCRelayBoard Rbd(pDibu, pDPIN96);
    CSCRelayBoard Rbd(getDibuCbits(), pDPIN96);
    if (keDC_CANCEL==Rbd.promptPresent(this, keDlgType_OKCANCEL))
        return false;
    
	allPins = pDPIN96->getVPM()->getBoardAll();

    overall_result = keTR_PASSED ;
    initSearch() ;
    // selectUtilityChnlToTestPoint ( sigUtil, 0 );
    // assert(sigUtil == Util_Ch0);
    m_uch = pDPIN96->connectUtilityChnlToTestPoint
        (CSCDPIN96CardImp::Util_Ch0, CSCDPIN96CardImp::TestPt0);
    setUpUram( );	  
    utilSetTandF(  );
    double vmid = levels();
    for (unsigned int j = 1; j <= *cd_vplist; ++j )
    {
        int ch = cd_vplist.get()[j];
    	Vplist[1] = ch ;
        Rbd.connectCompareDeskew(ch);
        double prop_del = Rbd.delay(ch);
    	MicroSecDelay::wait(10000);

        cb_addr = edge2addr (T1);
        setup_tset(Vplist, 0, Period, Period/2, 0, Period/2, Period /2);
        setup_fset(Vplist, 0, RT_FMT_EH, RT_FMT_DZ, DIS_EDGE, DIS_EDGE);
        search_EH(" edge T1 EH ", overall_result, prop_del, vmid);
        setup_fset(Vplist, 0, RT_FMT_EL, RT_FMT_DZ, DIS_EDGE, DIS_EDGE);
        search_EL(" edge T1 EL ", overall_result, prop_del, vmid);

        cb_addr = edge2addr (T2);
        setup_tset(Vplist, 0, Period, 0, Period/2, Period/2, Period /2);
        setup_fset(Vplist, 0, RT_FMT_DZ, RT_FMT_EH, DIS_EDGE, DIS_EDGE);
        search_EH(" edge T2 EH ", overall_result, prop_del, vmid);
        setup_fset(Vplist, 0, RT_FMT_DZ, RT_FMT_EL, DIS_EDGE, DIS_EDGE);
        search_EL(" edge T2 EL ", overall_result, prop_del, vmid);

        cb_addr = edge2addr (T3);
        setup_tset(Vplist, 0, Period, Period/2, Period/2, Period /2, 0);
        setup_fset(Vplist, 0, DIS_EDGE, RT_FMT_DZ, RT_FMT_EH, DIS_EDGE);
        search_EH(" edge T3 EH ", overall_result, prop_del, vmid);
        setup_fset(Vplist, 0, DIS_EDGE, RT_FMT_DZ, RT_FMT_EL, DIS_EDGE);
        search_EL(" edge T3 EL ", overall_result, prop_del, vmid);

        cb_addr = edge2addr (T4);
        setup_tset(Vplist, 0, Period, Period/2, Period/2, 0, Period /2);
        setup_fset(Vplist, 0, DIS_EDGE, DIS_EDGE, RT_FMT_DZ, RT_FMT_EH);
        search_EH(" edge T4 EH ", overall_result, prop_del, vmid);
        setup_fset(Vplist, 0, DIS_EDGE, DIS_EDGE, RT_FMT_DZ, RT_FMT_EL);
        search_EL(" edge T4 EL ", overall_result, prop_del, vmid);

        setup_fset(Vplist, 0, DIS_EDGE, DIS_EDGE, DIS_EDGE, DIS_EDGE);
        setup_tset(Vplist, 0, Period, Period/2, Period/2, Period /2, Period /2);
    }
    save_deskew(RT_FMT_EH);
    save_deskew(RT_FMT_EL);
    // See if this works
	CSC::DMD::VenusDieId dieID = pDPIN96->getVenusType ( 0 );
	pDPIN96->setAcCalVenusType ( dieID. getDieId ( ) );	
	pDPIN96->setAcCalibratedState ( true );
	pDPIN96->saveAcCalibrationData();
	writeCalDataToDisk();
    releaseDibuCbits();
    return overall_result ;
}
teDiagResult 
CSCDTSCompareDeSkew::Test ()
{
	bool testPassed = true;
    try {
	    getParams();
        GetFloatParameter("AC_CAL/DTS_AC_CAL/period", &Period);
        CSCCompareLevel::getParams
            (this, (char *)  "AC_CAL/DTS_AC_CAL/RelayNrActiveComparators");
	    initForAlltestRuns(false); 
        testPassed = deskew_compare();
    } catch ( Diag::MaxFailAbortTestException e ) {
	;
    } catch ( Diag::AbortTestException e ) {
	cleanup ( );
	return keCalDiagAborted;
    } cleanup ( );
    m_strStrm << endl << " CSCDtsVernierCalVerify " 
	      << ( testPassed ? " Passed " : " Failed " )
	      << endl;
    m_displayUtil->logOutPut ( m_strStrm );
    return testPassed ? keCalDiagPass : keCalDiagFail;
}
       	
int CSCDTSCompareDeSkew::runTask()
{
   ::teDiagResult result(keCalDiagPass);
   if(!GetTargetLocation(&iSlot)) {
       Trace("No slot information provided.\n", keDCTRACE_ALL);
       return keTR_ABORTED;
   }
   setDCInterface(this) ;
   try {
      Dpin96_init(iSlot, 0);   // gets a board handle for slot:mod and hooks  					    //up thr RT library
      // promptRelayBoard();
      result = Test();
      Diag_cleanup();
      // powerDownRelayBoard();
      // delete pDibu ;
   } 
   catch (teTaskResult tr) // User aborts
   {
       cleanup();
       return tr;
   }
   catch (CSCErrorException  &e)  {
     cerr << e.getMessage().c_str();
     cerr << e.getInternalMessage().c_str();
   }
   if ((result == keCalDiagPass))  {
      return(keTR_PASSED);
   }
   else {
      return(keTR_FAILED);
   }
}
void CSCDTSCompareDeSkew::registerTask()
{
    Register("Relay LB AC Compare Cal",
          keTSKTYPE_DIAGNOSTICS,
          ((std::string(__FILE__) + std::string(__func__)).c_str()),
          "REV000",
          // description:
          "Timing Calibration of Compare Edges with a Relay Load Board ");
    DeclareTargetType(keInstrumentType_DPin96);
}
