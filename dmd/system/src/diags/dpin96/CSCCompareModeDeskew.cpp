
/**********************************************************************
 * Module:	CSCCompareModeDekew.cpp                                              
 *                                                                    
 * Author:	Kurt Bunce
 *		Copyright 2007, Credence Systems Corporation              
 *                                                                    
 * Purpose:	This Module contains code to find Comparator Calibration Values
 *                                                                     
 * Notes:	This code developed based on Drive Side Wide skew validation
 *		tool co-developed by Belayneh Z. and M Kanyi.
 **********************************************************************/
#include "CSCCompareModeDeskew.h"
#include "CSCAbortTestException.h"
#define SPE_CONTROLLER_REV2
#include "cd_pg.h"
#include "CSCDts.h"
#include "climits"
#include <stdarg.h>
#include <string>
#include <sstream>
#include <iostream>
#include <stdio.h>
    
//<SPR_128261>
// added this undef for resolving redifinition conflict error: "H" redefined 
// /vobs/source/include/user/UnitModifier.h:76:1:
// /vobs/dmd/system/include/services/CSCRT_DPIN96TimingGeneratorRT.h:62:1
#ifdef H
  #undef H
#endif

#include "TestIDRegistry_chk.h"

//------------------------------------------------------------------------------
using namespace CSC::Diag;
using namespace Dpin96 ;
using LTXC::Cosmos::MicroSecDelay;

#define COMP_WIDE_SKEW_CYCLES 128 
#define DIS_EDGE ((RtTgFmt)0x40)

static double Period = 800.025e-9;

//------------------------------------------------------------------------------
//
CSCCompareModeDeskew::CSCCompareModeDeskew  ( )
: m_log(this, 15e-9, 65e-9, (char *) "nSec") 
{
	simulation = false;
}

CSCCompareModeDeskew::~CSCCompareModeDeskew ( )
{
}

void CSCCompareModeDeskew::UpdateCharParameter()
{
	CSCDynamicFormatLogic::UpdateCharParams();
}

int
CSCCompareModeDeskew::setUpUram( void )
{
    pRT->w_rt_asm_init(TRUE);
    pRT->w_rt_asm_uram("    eset=0  fca_rst");
    for ( int i = 1 ; i < COMP_WIDE_SKEW_CYCLES ; i++ )
        pRT->w_rt_asm_uram("    eset=0 fca_en");
    pRT->w_rt_asm_uram("    eset=0  fca_en stop");

	if (pRT->w_rt_asm_load(OMNI, 0)==-1)  // -1 -> ERROR
	{
		my_printf ("Uram assembler error");
		return -1;  // ERROR
	}
    pRT->w_rt_pg_set_loop_ctr(OMNI, RT_LC0, COMP_WIDE_SKEW_CYCLES);
    return OK; 
}

void CSCCompareModeDeskew::CvalSearch::Callback (csc::UINT32 *fails)
{
    U32 val = static_cast<U32> (0.5 +  *search_val * 51.2e9);

    m_pMom->wr2calram(vplist[1], m_addr, m_fmt, val);

    m_pRT->w_rt_pg_start(OMNI, 0, RT_RST_PG | RT_RST_FP, PG_BURST_UNLIMITED_WAIT);
    m_pRT->w_rt_tg_get_a_fcnt(vplist, fails);
}

CSCCompareModeDeskew::CvalSearch::CvalSearch 
    (CSCCompareModeDeskew *pMom, U32 *vplist, RtTgFmt fmt, double cent)
:   CSCRT_SearchBase(pMom->pRT, false, RT_BINARY, vplist)
{
    m_pMom = pMom;
    m_fmt = fmt;
    if (cent <0)
    {
        lo_limit = 5e-9;
        hi_limit = 75e-9;
    }
    else
    {
        lo_limit = cent - 5e-9;
        hi_limit = cent + 5e-9;
    }
    lsb = 8e-12;
    fail_val = 120e-9;
    rule = COMP_WIDE_SKEW_CYCLES / 2 ;
}
CSCCompareModeDeskew::CvalSearch::~CvalSearch ()
{
}
double CSCCompareModeDeskew::search_any 
    (const int id_inc, RtTgEdge edge, const char *desc, CvalSearch &srch, CSCRelayBoard &Rbd)
{
    stringstream  sout;
    sout << desc << "\tT" << edge + 1;

    int ch = srch.vplist[1];
	double rval;
	if (simulation) 
		rval = (65e-9 + 15e-9) /2;
	else
		rval = srch.GoWith(edge) - Rbd.delay(ch);
    m_log.log_chan(id_inc, sout, ch, rval);

    // sout << desc <<  ch << "\tT" << edge + 1 << '\t' << rval * 1e9;
    // if (rval == srch.fail_val)
    // {
    //     SetChannelResult(result = keTR_FAILED, ch);
    //     sout << "**Fail**";
    // }
    // else
    //     SetChannelResult(keTR_PASSED, ch);
    // 
    // sout << "\n" ;
    // LogMessage(sout.str().c_str(), keDCLOG_ALL );
    // if (CheckState() == keCMD_STOP)
    //     throw keTR_ABORTED;
    return rval;
}
double CSCCompareModeDeskew::CvalSearch::GoWith (RtTgEdge edge)
{
    double ret;
    m_addr = m_pMom->edge2addr(edge);
    Go(&ret);
    return ret;
}
void
CSCCompareModeDeskew::utilSetTandF(  )
{
    setup_tset(CdTgAllCh, 0, Period, Period/2, Period/2, Period/2, Period/2);
    setup_fset(CdTgAllCh, 0, DIS_EDGE, DIS_EDGE, DIS_EDGE, DIS_EDGE);

    //U32 uch = UtilChnlVpin(sigUtil) ;

    wr2calram(m_uch, edge2addr(T1), RT_FMT_DH, NOM_DRV_CAL);
    wr2calram(m_uch, edge2addr(T1), RT_FMT_DL, NOM_DRV_CAL);
    wr2calram(m_uch, edge2addr(T2), RT_FMT_DH, NOM_DRV_CAL);
    wr2calram(m_uch, edge2addr(T2), RT_FMT_DL, NOM_DRV_CAL);
}

double
CSCCompareModeDeskew::levels()
{
    double vih = V_SWING;
    double vil = 0.0;
    double voh, vol, vihh ;
    vihh = voh = vol = (vih+vil)/2.0 ;

	check_bi_fifo_busy(10);
	pRT->w_rt_vp_set_vp(RT_VP_ALL_CH);
	pRT->w_K2write(IC0, R_IC_CH_REG, allPins);
    
    pDPIN96->setVOL( allPins, PE_LEVEL_RANGE, VOL_OUTWAY);
    pDPIN96->setVIL( allPins, PE_LEVEL_RANGE, 0 );
    pDPIN96->setVOH( allPins, PE_LEVEL_RANGE, V_SWING/2);
    pDPIN96->setVIHH(allPins, PE_LEVEL_RANGE, V_SWING/2);
    pDPIN96->setVIH( allPins, PE_LEVEL_RANGE, V_SWING );
    pDPIN96->setDriveModeVIHH( allPins);
    return vihh;
}
bool
CSCCompareModeDeskew::deskew_compare()
{
    stringstream  sout;
    CSCRelayBoard Rbd(getDibuCbits(), pDPIN96);
    if (keDC_CANCEL==Rbd.promptPresent(this, keDlgType_OKCANCEL))
        return false;
    m_log.reset();
    
	allPins = pDPIN96->getVPM()->getBoardAll();
	if (!simulation)
    m_uch = pDPIN96->connectUtilityChnlToTestPoint
        (CSCDPIN96CardImp::Util_Ch0, CSCDPIN96CardImp::TestPt0);
    // selectUtilityChnlToTestPoint ( sigUtil, 0 );
    setUpUram( );	  
    utilSetTandF(  );
    levels();

    DeskewCompareStruct cal;
    CSCSDPIN96Nvm *pNvm = pDPIN96->getNvm();
    pNvm->getDeskewExpectCalData(cal);

    for (unsigned int j = 1; j <= *smc_vplist; ++j )
    {
        U32 ch = smc_vplist[j];
        double cent;

        Rbd.connectCompareDeskew(ch);
        MicroSecDelay::wait(10000);

        pDPIN96->setVOL( ch, PE_LEVEL_RANGE, VOL_OUTWAY);
        rise_mode(0,  "Single\tTerminated\tEH\t", ch,cal.ehs.cm0.getDeskewCompTimeT().getExpH().calValues, Rbd);
        pDPIN96->setDriveModeHiZ( ch);
        rise_mode(100,  "Single\tHi-Z\tEH\t", ch,cal.ehs.cm0.getDeskewCompTimeZ().getExpH().calValues, Rbd);
        pDPIN96->setVOL( ch, PE_LEVEL_RANGE, V_SWING/2);
        rise_mode(200,  "Dual\tHi-Z\tEH\t", ch,cal.ehs.cm0.getDeskewCompTimeZ2().getExpH().calValues, Rbd);
        cent = fall_mode(300, (char *) "Dual\tHi-Z\tEL\t", ch, cal.els.cm1.getDeskewCompTimeZ2().getExpL().calValues, Rbd);
        fall_mode(400,  "Dual\tHi-Z\tNarrow EL\t", ch, cal.nels.cm2.getDeskewCompTimeZ2().getNExpL().calValues, Rbd, cent);
        pDPIN96->setDriveModeVIHH( ch);
        rise_mode(500, "Dual\tTerminated\tEH\t", ch,cal.ehs.cm0.getDeskewCompTimeT2().getExpH().calValues, Rbd);
        cent = fall_mode(600,(char *)  "Dual\tTerminated\tEL\t", ch, cal.els.cm1.getDeskewCompTimeT2().getExpL().calValues, Rbd);
        fall_mode(700, "Dual\tTerminated\tNarrow EL\t", ch, cal.nels.cm2.getDeskewCompTimeT2().getNExpL().calValues, Rbd, cent);
        pDPIN96->setVOH( ch, PE_LEVEL_RANGE, VOH_OUTWAY);
        cent = fall_mode(800, (char *) "Single\tTerminated\tEL\t", ch, cal.els.cm1.getDeskewCompTimeT().getExpL().calValues, Rbd);
        fall_mode(900, "Single\tTerminated\tNarrow EL\t", ch, cal.nels.cm2.getDeskewCompTimeT().getNExpL().calValues, Rbd, cent);
        pDPIN96->setDriveModeHiZ( ch);
        cent = fall_mode(1000, (char *) "Single\tHi-Z\tEL\t", ch, cal.els.cm1.getDeskewCompTimeZ().getExpL().calValues, Rbd);
        fall_mode(1100, "Single\tHi-Z\tNarrow EL\t", ch, cal.nels.cm2.getDeskewCompTimeZ().getNExpL().calValues, Rbd, cent);

        U32 vpl[] = {1, ch};
        setup_fset(vpl, 0, DIS_EDGE, DIS_EDGE, DIS_EDGE, DIS_EDGE);
        setup_tset(vpl, 0, Period, Period/2, Period/2, Period /2, Period /2);
    }
    // save_deskew(RT_FMT_EH);
    // save_deskew(RT_FMT_EL);
    // // See if this works
	// CSC::DMD::VenusDieId dieID = pDPIN96->getVenusType ( 0 );
	// pDPIN96->setAcCalVenusType ( dieID. getDieId ( ) );
	// pDPIN96->setAcCalibratedState ( true );
	// pDPIN96->saveAcCalibrationData();
	// writeCalDataToDisk();
    cal.ehs.setFinal(false);
    pNvm->setDeskewExpectCalData(cal);
    zeroSlotCal(pNvm);
    pNvm->saveAcCalibrationData();

    releaseDibuCbits();
    return m_log.result() == keCalDiagPass ;
}
void CSCCompareModeDeskew::rise_mode 
    (const int id_inc, const char *desc, U32 ch, OneTimingEdgeTypeAcCalValues &tma, CSCRelayBoard &Rbd)
{
    U32 
        vpl[] = {1, ch},
        vpUtil[] = {1, m_uch},
        ix = ch % NUM_CH_D96;
    double tact = Period /2 -15e-9;
    CvalSearch srch (this, vpl, RT_FMT_EH);

    setup_tset(vpUtil, 0, Period, tact,      tact - 100e-9, 0,        0);
    setup_fset(vpUtil, 0,         RT_FMT_DH, RT_FMT_DL,     DIS_EDGE, DIS_EDGE);

    setup_tset(vpl, 0, Period, Period/2, 0, Period/2, Period /2);
    setup_fset(vpl, 0, RT_FMT_EH, RT_FMT_DZ, DIS_EDGE, DIS_EDGE);
    tma[ix][0] = static_cast<unsigned int>( search_any(id_inc + (int)T1, T1, desc, srch, Rbd) * 1.0e12);

    setup_tset(vpl, 0, Period, 0, Period/2, Period/2, Period /2);
    setup_fset(vpl, 0, RT_FMT_DZ, RT_FMT_EH, DIS_EDGE, DIS_EDGE);
    tma[ix][1] = static_cast<unsigned int>( search_any(id_inc + (int)T2, T2, desc, srch, Rbd) * 1.0e12);

    setup_tset(vpl, 0, Period, Period/2, Period/2, Period /2, 0);
    setup_fset(vpl, 0, DIS_EDGE, RT_FMT_DZ, RT_FMT_EH, DIS_EDGE);
    tma[ix][2] = static_cast<unsigned int>( search_any(id_inc + (int)T3, T3, desc, srch, Rbd) * 1.0e12);

    setup_tset(vpl, 0, Period, Period/2, Period/2, 0, Period /2);
    setup_fset(vpl, 0, DIS_EDGE, DIS_EDGE, RT_FMT_DZ, RT_FMT_EH);
    tma[ix][3] = static_cast<unsigned int>( search_any(id_inc + (int)T4, T4, desc, srch, Rbd) * 1.0e12);
}
double CSCCompareModeDeskew::fall_mode 
    (const int id_inc, const char *desc, U32 ch, OneTimingEdgeTypeAcCalValues &tma, 
     CSCRelayBoard &Rbd, double center)
{
    U32 
        vpl[] = {1, ch},
        vpUtil[] = {1, m_uch},
        ix = ch % NUM_CH_D96;
    CvalSearch srch(this, vpl, RT_FMT_EL, center);

    double ret, search_any_val, tact = Period /2 -15e-9;

    if(center < 0)
        setup_tset(vpUtil, 0, Period, tact,  tact - 100e-9, 0,        0);
    else
        setup_tset(vpUtil, 0, Period, tact,  tact - 20e-9,  0,        0);
    setup_fset(vpUtil, 0,          RT_FMT_DL, RT_FMT_DH,  DIS_EDGE,  DIS_EDGE);

    setup_tset(vpl, 0, Period, Period/2, 0, Period/2, Period /2);
    setup_fset(vpl, 0, RT_FMT_EL, RT_FMT_DZ, DIS_EDGE, DIS_EDGE);
    ret = search_any_val = search_any(id_inc + (int)T1, T1, desc, srch, Rbd);
    tma[ix][0] = static_cast<unsigned int>( search_any_val * 1.0e12 );

    setup_tset(vpl, 0, Period, 0, Period/2, Period/2, Period /2);
    setup_fset(vpl, 0, RT_FMT_DZ, RT_FMT_EL, DIS_EDGE, DIS_EDGE);
    ret += search_any_val = search_any(id_inc + (int)T2, T2, desc, srch, Rbd);
    tma[ix][1] = static_cast<unsigned int>( search_any_val * 1.0e12 );

    setup_tset(vpl, 0, Period, Period/2, Period/2, Period /2, 0);
    setup_fset(vpl, 0, DIS_EDGE, RT_FMT_DZ, RT_FMT_EL, DIS_EDGE);
    ret += search_any_val = search_any(id_inc + (int)T3, T3, desc, srch, Rbd);
    tma[ix][2] = static_cast<unsigned int>( search_any_val * 1.0e12 );

    setup_tset(vpl, 0, Period, Period/2, Period/2, 0, Period /2);
    setup_fset(vpl, 0, DIS_EDGE, DIS_EDGE, RT_FMT_DZ, RT_FMT_EL);
    ret += search_any_val = search_any(id_inc + (int)T4, T4, desc, srch, Rbd);
    tma[ix][3] = static_cast<unsigned int>( search_any_val * 1.0e12 );
    return ret / 4;
}
teDiagResult 
CSCCompareModeDeskew::Test ()
{
	bool testPassed = true;
    try {
	    getParams();
        // DiagSupportLib::GetFloatParameter("AC_CAL/DTS_AC_CAL/period", &Period);
        // CSCCompareLevel::getParams
        //     (this, "AC_CAL/DTS_AC_CAL/RelayNrActiveComparators");
	    initForAlltestRuns(false); 
        pDPIN96->suspendVernierTemperatureCompensation();
        testPassed = deskew_compare();
        pDPIN96->reinstateVernierTemperatureCompensation();
    } catch ( Diag::MaxFailAbortTestException e ) {
	;
    } catch ( Diag::AbortTestException e ) {
	cleanup ( );
	return keCalDiagAborted;
    } 
    cleanup ( );
  /*  m_strStrm << endl << " CSCCompareModeDeskew " 
	      << ( testPassed ? " Passed " : " Failed " )
	      << endl;
    m_displayUtil->logOutPut ( m_strStrm );*/
    return testPassed ? keCalDiagPass : keCalDiagFail;
}
       	
int CSCCompareModeDeskew::runTask()
{
   ::teDiagResult result(keCalDiagPass);
 
   std::vector<int> vSlot;

   // Get Slot of the board being tested
   DiagSupportLib::GetTargetLocation(vSlot);
   UpdateCharParameter();
   if(vSlot.size() < 1)
   {
       // React on missing slot information (theoretically, this cannot happen)
       m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
       m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
       return keTR_ABORTED;
   }

   m_dlog->useRegistry(localRegistry);
   const char* taskName = "Comparator";
   m_dlog->DLogTestTitle(taskName);

   // TODO: this onliy visits the first slot. Need to iterate over all
   // user-selected slots. 
   iSlot = vSlot[0];
   DiagSupportLib::SetSlotNumber(iSlot);
    int testerMode = CSCTesterMode::getInstance()->getTesterMode();
    if (testerMode == csc::keOffline || testerMode == csc::keSimulation){
        m_dlog->DLogTestMessage(1, "Tester is in simulation mode");
        simulation = true;
    }
   setDCInterface(this) ;
   try {
      Dpin96_init(iSlot, 0);   // gets a board handle for slot:mod and hooks  					    //up thr RT library
      // promptRelayBoard();
      result = Test();
      Diag_cleanup();
      // powerDownRelayBoard();
      // delete pDibu ;
      // pDibu = NULL;
   } 
   catch (CSCErrorException  &e)  { // THROW_FORMAT
     cerr << e.getMessage().c_str();
     cerr << e.getInternalMessage().c_str();
   }
   catch (teTaskResult tr) // User aborts
   {
       cleanup();
       return tr;
   }
   switch (result)
   {
   case keCalDiagPass: return keTR_PASSED;
   default:    
   case keCalDiagFail: return keTR_FAILED;   
   case keCalDiagAborted: return keTR_ABORTED;
   }
}
void CSCCompareModeDeskew::registerTask()
{
}
