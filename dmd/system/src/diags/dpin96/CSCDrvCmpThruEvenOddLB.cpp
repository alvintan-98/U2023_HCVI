/**********************************************************************
 * Module:	CSCDrvCmpThruEvenOddLB.cpp
 *
 * Author:	Ovi Chitayat
 *		Copyright 2007, Credence Systems Corporation
 *
 * Purpose:	Run even to odd channels for the pupose of measuring
 *		drive side to compare side offset and the DUT connector
 *
 * Notes:	See
 **********************************************************************/

#include <iostream>
#include <math.h>


#include <string>
#include <map>
#define SPE_CONTROLLER_REV2
#include "cd_pg.h"
#include "CSCAbortTestException.h"
#include "map"
#include "CSCDrvCmpThruEvenOddLB.h"
///<SPR_128061>	- redefinition problem
#ifdef H
#undef H
#endif
///</SPR_128061>

#include "TestIDRegistry_chk.h"


#define ACTIVE_TIME 0
#define PGSTARTADDR 0
#define EVEN_DRV 1
#define TV_VIH 2.0
#define RT_TG_INIT_IGN_FAIL_MOD_SEP_LC_HC 0x55
#define RT_TG_INIT_IGN_FAIL_MOD_EXP_VLD	0xaa
#define RT_TG_INIT_IGN_FAIL_MOD_NORMAL 0x0
//Diamond does sep_hc_lc on T4 only
#define RT_TG_INIT_IGN_FAIL_MOD_SEP_LC_HC_D 0x6a

using namespace csc;
using namespace std;
using namespace CSC::Diag;
using namespace dpin96 ;
using namespace csc_rt ;

static CSCDrvCmpThruEvenOddLB* pCSCDrvCmpThruEvenOddLB ;
static RtTgFmt DisEdge = (RtTgFmt)0x40;
static U32 EvenCh[2] = { 1, RT_VP_EVEN_CH  } ;
static U32 OddCh[2] = { 1, RT_VP_ODD_CH  } ;
static std::vector<double> ranges ;
static std::vector<double> averages ;
static std::vector<double> uranges ;
static std::vector<double> uaverages ;

static std::vector<double> stdevs ;


CSCDrvCmpThruEvenOddLB::CSCDrvCmpThruEvenOddLB()
{
	pCSCDrvCmpThruEvenOddLB = this ;
}
CSCDrvCmpThruEvenOddLB::~CSCDrvCmpThruEvenOddLB()
{
}
void
CSCDrvCmpThruEvenOddLB::eo_pattern()
{
	char s[256] ;
	pRT->w_rt_vp_set_vp(RT_VP_ALL_CH);
	pRT->w_rt_asm_init(TRUE);
	sprintf(s,"L1: tset=0 fset=0 llc=%d lsegs=[0]", LOOPVAL);
	pRT->w_rt_asm_uram(s);
	pRT->w_rt_asm_uram("    tset=1 fset=1 goto L1 if [!LC0] fca_en");
	pRT->w_rt_asm_uram("    tset=0 fset=0 stop");
	if (pRT->w_rt_asm_load(OMNI,0)==ERROR)
		my_printf("%s -> drive_pattern: asm_load error\n", __FILE__);
}

void
CSCDrvCmpThruEvenOddLB::vp_sort (U32* even_chans, U32* odd_chans)
{
	int i, chans;
	std::shared_ptr<U32> new_vplist = cd_vplist;

    U32 *raw_ptr = new_vplist.get();
	chans = raw_ptr[0] ;
	for ( i = 0, odd_chans[0] = 0, even_chans[0] = 0 ; i < chans; i++){
		if ( raw_ptr[i+1] % 2 ) {
		    odd_chans[0]++ ;
		    odd_chans[odd_chans[0]] = raw_ptr[i+1] ;
		}
		else{
		    even_chans[0]++ ;
		    even_chans[even_chans[0]] = raw_ptr[i+1] ;
		}
	}
}
void
CSCDrvCmpThruEvenOddLB::searchAction(U32 *fail_count)
{

	double *data_ptr;
	U32  kalos_vals[N_BOARD_CHNL];
	U32 i,chans;
	U32 *vp ;


	vp = _SearchPk.vplist ;
	chans = vp[0];
	data_ptr = _SearchPk.search_val;
	for( i = 0; i < chans; i++, data_ptr++ ){

		if ( *data_ptr == _SearchPk.fail_val) {
			kalos_vals[i] = 0 ;
			my_printf("in %s:_searchAction chan %d failed search\n", __FILE__, _SearchPk.vplist[i+1]);
		}
		else
			kalos_vals[i] = SEC(*data_ptr) + SEC(ACTIVE_TIME);
	}
	switch ( srch_Edge ) {
	case T1:
		pRT->w_rt_tg_set_t1(vp, (compStep)?0:1, &kalos_vals[0]);
		break;
	case T2:
		pRT->w_rt_tg_set_t2(vp, (compStep)?0:1, &kalos_vals[0]);
		break;
	case T3:
		pRT->w_rt_tg_set_t3(vp, (compStep)?0:1, &kalos_vals[0]);
		break;
	case T4:
		pRT->w_rt_tg_set_t4(vp, (compStep)?0:1, &kalos_vals[0]);
		break;
	}
	if ( compStep ) pRT->w_rt_pg_set_loop_ctr(OMNI, RT_LC0, PAT_LOOPS);

	pRT->w_rt_pg_start(OMNI, 0, RT_RST_PG | RT_RST_FP, 0);
	pRT->w_rt_tg_get_a_fcnt(vp, fail_count);

	// pRT->w_rt_pg_start(OMNI, PGSTARTADDR, RT_RST_PG | RT_RST_FP, 0.1e12);
	// pRT->w_rt_tg_get_fcnt(RT_TG_CNT_A, vp, fail_count, (U32 *)NULL);
}
void
searchAction_cb(U32 *fail_count)
{
	if ( pCSCDrvCmpThruEvenOddLB )
		pCSCDrvCmpThruEvenOddLB->searchAction(fail_count);
}
void
CSCDrvCmpThruEvenOddLB::init_search(double* reference, U32* vp)
{
	double per = compound_pulse_period();
	_SearchPk.search_type  = RT_BINARY;
	_SearchPk.lo_limit = 0.5*per - 50e-9 ;
	_SearchPk.hi_limit = 0.5*per + 50e-9 ;
	_SearchPk.lsb = 15.0e-12 ;
	_SearchPk.rule = LOOPVAL/2;
	_SearchPk.fail_val = 10.0e-6 ;
	_SearchPk.search_val = reference;
	_SearchPk.setup_run = searchAction_cb;
	_SearchPk.low_pass = FALSE;
	_SearchPk.vplist = vp;
}
void
CSCDrvCmpThruEvenOddLB::eo_levels(RtTgFmt fmt, int term)
{

	pe_levels lev = { 8.0, TV_VIH, 0, 0, 0 };

	double vo ;

	switch (fmt) {
		case RT_FMT_EH :
			lev.vol  = -1.0 ; // - TV_VIH/2 ;
			vo = TV_VIH / 2.0 ;
			if ( term ) { vo /= 2.0 ; vo *= 0.9 ; }
			lev.voh = vo ;
			// Verify_lvl.vt  =  VOLT(TV_VIH* 1.5);
			break;
		case RT_FMT_EL :
			lev.voh  = TV_VIH* 1.5 ;
			vo = TV_VIH / 2.0 ;
			if ( term ) { vo /= 2.0  ; vo *= 0.9 ; }
			lev.vol = vo ;
			// Verify_lvl.vt =  -VOLT(TV_VIH/2.0);
			break;
		default:
			my_printf ("Invalid Expect Format"); return;
	}
	int nullPins = dpin96::IC_VPM_SYS_NULL;
	double range = PE_LEVEL_RANGE ;
	check_bi_fifo_busy(10);
	pRT->w_rt_vp_set_vp(RT_VP_ALL_CH);
	pRT->w_K2write(IC0, R_IC_CH_REG, allPins);

	pDPIN96->setVIH( allPins, range, TV_VIH );
	pDPIN96->setVIL( allPins, range, lev.vil );
	pDPIN96->setVOH( allPins, range, lev.voh);
	pDPIN96->setVOL( allPins, range, lev.vol );
	pDPIN96->disableVClamp( allPins );

	pRT->w_rt_vp_set_vp(RT_VP_NULL);
	pRT->w_K2write(IC0, R_IC_CH_REG, nullPins);
}
void
CSCDrvCmpThruEvenOddLB::d_eo_tim(U32* vp, RtTgEdge t, RtTgFmt fmt)
{

	double per = compound_pulse_period();
	RtTgFmt preset = ( fmt == RT_FMT_DH ) ? RT_FMT_DL : RT_FMT_DH ;
	switch ( t ) {
	case T1:
		setup_fset(vp, 0, DisEdge, preset, DisEdge, DisEdge);
		setup_fset(vp, 1, fmt,		 preset, DisEdge, DisEdge);
		setup_tset(vp, 0, per, .5*per, 0.0, .75*per, .75*per );
		setup_tset(vp, 1, per, .5*per, 0.0, .75*per, .75*per );
		break;
	case T2:
		setup_fset(vp, 0, preset, DisEdge, DisEdge, DisEdge);
		setup_fset(vp, 1, preset, fmt, DisEdge, DisEdge);
		setup_tset(vp, 0, per, 0.0, .5*per, .75*per, .75*per );
		setup_tset(vp, 1, per, 0.0, .5*per, .75*per, .75*per );
		break;
	case T3:
		setup_fset(vp, 0, DisEdge, DisEdge, DisEdge, preset);
		setup_fset(vp, 1, DisEdge, DisEdge, fmt,		 preset);
		setup_tset(vp, 0, .75*per, .75*per , per, .5*per, 0.0);
		setup_tset(vp, 1, .75*per, .75*per , per, .5*per, 0.0);
		break;
	case T4:
		setup_fset(vp, 0, DisEdge, DisEdge, preset, DisEdge);
		setup_fset(vp, 1, DisEdge, DisEdge, preset, fmt);
		setup_tset(vp, 0, per, .75*per, .75*per, 0.0, .5*per);
		setup_tset(vp, 1, per, .75*per, .75*per, 0.0, .5*per);
		break;
	default :
		my_printf("CD_ERROR > in d_eo_tim, illegal edge T%d in file %s\n",
			t+1, __FILE__ );
	}
}
void
CSCDrvCmpThruEvenOddLB::e_eo_tim(U32* vp, RtTgEdge t, RtTgFmt fmt, int term)
{
	double per = compound_pulse_period();
	RtTgFmt preset = (term)? RT_FMT_DL : RT_FMT_DZ ;
	U32 tim = SEC(.5*per);
	setup_fset(vp, 0, preset, preset, preset, preset);
	setup_tset(vp, 0, per, 0.0, 0.0, 0.0, 0.0);
	setup_fset(vp, 1, DisEdge, DisEdge, DisEdge, DisEdge);
	setup_tset(vp, 1, per, 0.0, 0.0, 0.0, 0.0); //searching edge will be placed by search engine
	switch ( t ) {
	case T1:
		pRT->w_rt_tg_set_f1(vp, 1, &fmt);
		pRT->w_rt_tg_set_t1(vp, 1, &tim);
		break;
	case T2:
		pRT->w_rt_tg_set_f2(vp, 1, &fmt);
		pRT->w_rt_tg_set_t2(vp, 1, &tim);
		break;
	case T3:
		pRT->w_rt_tg_set_f3(vp, 1, &fmt);
		pRT->w_rt_tg_set_t3(vp, 1, &tim);
		break;
	case T4:
		pRT->w_rt_tg_set_f4(vp, 1, &fmt);
		pRT->w_rt_tg_set_t4(vp, 1, &tim);
		break;
	default :
		my_printf("CD_ERROR > in e_eo_tim, illegal edge T%d in file %s\n",
			t+1, __FILE__ );
	}
}
void
CSCDrvCmpThruEvenOddLB::eo_tim(int even_drv, RtTgEdge t, RtTgFmt fmt , int term )
{
	d_eo_tim((even_drv==EVEN_DRV)?EvenCh:OddCh,
		t, (fmt==RT_FMT_EH)?RT_FMT_DH:RT_FMT_DL);
	e_eo_tim((even_drv==EVEN_DRV)?OddCh:EvenCh,
			t, fmt, term);
}

void
CSCDrvCmpThruEvenOddLB::load_data(RtTgEdge t, int term, int fmt, U32* vp, double* buf ,const char* comment)
{
	double meas, tmp[N_CHNL], mid = compound_pulse_period() / 2.0 ;
	double lclrange, lclaverage, lclstdev ;
	double *data, *lclmin, *lclmax, tmpmin, tmpmax ;
	int chan, chans ;
	switch ( fmt ) {
	case 0 : //falling edge fmt=EL
		if ( term ) { data = &Mfeot[t][0] ; lclmin = & minEL ; lclmax = & maxEL ; }
		else { data = &Mfeou[t][0] ;; lclmin = & minELu ; lclmax = & maxELu ; }
		break;
	case 1 : //rising edge fmt=EH
		if ( term ) { data = &Mreot[t][0] ; ; lclmin = & minEH ; lclmax = & maxEH ; }
		else { data = &Mreou[t][0] ; ; lclmin = & minEHu ; lclmax = & maxEHu ; }
		break;
	default:
		my_printf("bad fmt number in load_data\n");
		ntest(1,2,3);
		return;
	}
	chans = vp[0] ;
	for ( chan = 0 ; chan < chans ; chan++ ) {
		meas = buf[chan] - mid ;
		data[vp[chan+1]] = tmp[chan] = meas ;
		// if ( t==T1) my_printf("data[%d]= %g \n", vp[chan+1], meas ) ;
	}
	pptest96(vp, tmp, 10e-9, -10e-9, "[s]", comment);
	tmpmin = lmin(vp[0], tmp); tmpmax = lmax(vp[0], tmp);
	lclrange =  tmpmax - tmpmin; lclaverage = lavr(vp[0], tmp); lclstdev = lstdev(vp[0], tmp);
	if ( *lclmin > tmpmin ) *lclmin = tmpmin ;
	if ( *lclmax < tmpmax ) *lclmax = tmpmax ;
	//my_printf("range= %g  avr= %g stdev= %g \n",
	  //lclrange , lclaverage, lclstdev );
	if ( term ) { ::ranges.push_back(lclrange);averages.push_back(lclaverage); }
	else {uranges.push_back(lclrange);uaverages.push_back(lclaverage);}
	stdevs.push_back(lclstdev);
}
void
CSCDrvCmpThruEvenOddLB::initData()
{
	minEL = minELu = minEH = minEHu = 10e-9 ;
	maxEL = maxELu = maxEH = maxEHu = -10e-9 ;
	::ranges.clear();averages.clear();
	uranges.clear();uaverages.clear();
	stdevs.clear();

}

bool
CSCDrvCmpThruEvenOddLB::MeasureEvenOdd()
{
	char msg[200] ;
	unsigned int t ;
	int term, eo, fmt ;
	initData();
	//sprintf(msg, "Please mount Even-Odd Load Board on slot %d", iSlot);
	GetAnswer(msg ,keDlgType_OK, keDC_OK);
	checkDatalogFile("EvenOdd");
	//my_printf("Measure DH Using Even-Odd Load Board\n");
	eo_pattern();
	compStep = 0 ; //tell search call back routine who is caller
	chans_out();
        pDPIN96->setDriveModeHiZ( allPins );
	vp_sort(Even_chans, Odd_chans);
	init_search(Reference, Odd_chans);
	pRT->w_rt_set_err_loop_same(RT_VP_ALL_CH,  (RtTgErrLoop)0);
	//load released cal and then override with com. pulse if set in dcParams.xml
	pDPIN96->loadAcCal();
	if ( getCalValuesFromRecentCompPulsACCal == true ) {
		readCalDataFromDisk(); //if the file is there, it will be read
		if (adjustCalValues) adjustCal();
		writeCalRam(); //recent comp pulse cal data to be used.
	}
	stringstream os;
	m_dlog->setTestIDIncrement(0);
	int id_inc = 0;
	for ( t = (unsigned int) T1 ; t <= (unsigned int)T4 ; t++ ) {
		for ( eo = 0 ; eo < 2 ; eo++ ) {
			for ( term = 0 ; term < 2 ; term++ ){
				for ( fmt = 0 ; fmt < 2 ; fmt++ ){
					m_dlog->setTestID(id_inc);
					os << "Edge=T" << t+1 << " Fmt=" << ((fmt)?"EH":"EL  ") << ((term)?"":"UN") << "TERMINATED "
						<< "dir=" << ((eo==EVEN_DRV)?"Even":"Odd");
					//printf("Edge=T%d Fmt=%s %sTERMINATED dir=%s side drives\n",
						//t+1,(fmt)?"EH":"EL",(term)?"":"UN",(eo==EVEN_DRV)?"Even":"Odd");
					eo_levels((fmt)?RT_FMT_EH:RT_FMT_EL, term) ;
					eo_tim(eo,(RtTgEdge) t, (fmt)?RT_FMT_EH:RT_FMT_EL, term) ;
					_SearchPk.vplist = (eo==EVEN_DRV)?Odd_chans:Even_chans;
					srch_Edge = (RtTgEdge) t;
					pRT->w_rt_search(&_SearchPk);
					load_data((RtTgEdge)t, term, fmt, _SearchPk.vplist, Reference,os.str().c_str());
					os.str("");
					++id_inc;
				}
			}
		}
	}
//	reportStats();
	return true;
}

void CSCDrvCmpThruEvenOddLB::UpdateCharParams()
{
	int temp, flag ;
	bool status ;
	flag = -1 ; status = DiagSupportLib::GetCharParameter("AC_VERIFY/Deskew_Cal/ApplyCalValues", flag );
	if (status == true ) getCalValuesFromRecentCompPulsACCal = (flag==-1)?false:(flag==0)?false:true;
	if(!DiagSupportLib::GetCharParameter("AC_CAL/Compound_Pulse_AC_CAL/EnableDataLogFile", temp ))
		temp = 1;
	en_datalogIntoFile = ( temp !=0 ) ? true  : false ;
	if (DiagSupportLib::GetCharParameter("AC_VERIFY/Deskew_Cal/AdjustCalValues", flag ) == true)  {
		adjustCalValues = (flag==0)?false:true ;
		status = DiagSupportLib::GetCharParameter("AC_VERIFY/Deskew_Cal/EL", adjustEL );
		if (status == false) adjustEL = 0 ;
		status = DiagSupportLib::GetCharParameter("AC_VERIFY/Deskew_Cal/EH", adjustEH );
		if (status == false) adjustEH = 0 ;
		status = DiagSupportLib::GetCharParameter("AC_VERIFY/Deskew_Cal/DL", adjustDL );
		if (status == false) adjustDL = 0 ;
		status = DiagSupportLib::GetCharParameter("AC_VERIFY/Deskew_Cal/DH", adjustDH );
		if (status == false) adjustDH = 0 ;
	}
	else adjustCalValues = false ;
}

void
CSCDrvCmpThruEvenOddLB::getParams()
{
#if 0
<parameter name="AdjustCalValues" value="1"/>
          <parameter name="EL" value="1320"/>
          <parameter name="EH" value="758"/>
	  <parameter name="EL" value="1320"/>
          <parameter name="EH" value="758"/>
#endif
}
teDiagResult
CSCDrvCmpThruEvenOddLB::Test ()
{
	bool testPassed = true;
    try {
	    getParams();
	    initForAlltestRuns();
	    allPins = pDPIN96->getVPM()->getBoardAll();
	    testPassed = MeasureEvenOdd();
	    if ( datalogFileP ) { fclose(datalogFileP); datalogFileP = NULL ; }
    } catch ( Diag::MaxFailAbortTestException e ) {
	;
    } catch ( Diag::AbortTestException e ) {
	cleanup ( );
	return keCalDiagAborted;
    }
    cleanup ( );
   // m_strStrm << endl << " CSCDrvCmpThruEvenOddLB "
	  //    << ( testPassed ? " Passed " : " Failed " )
	    //  << endl;
    //m_displayUtil->logOutPut ( m_strStrm );
    return testPassed ? keCalDiagPass : keCalDiagFail;
}

int CSCDrvCmpThruEvenOddLB::runTask()
{
   ::teDiagResult result(keCalDiagPass);
   // Get Slot of the board being tested
   std::vector<int> vSlot;

   // Get Slot of the board being tested
   int iSlot;
   DiagSupportLib::GetTargetLocation(vSlot);

   if(vSlot.size() < 1)
   {
       // React on missing slot information (theoretically, this cannot happen)
       m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
       m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
       return keTR_ABORTED;
   }

   m_dlog->useRegistry(localRegistry);
   const char* taskName = "Drive To Compare Offsets via Even Odd LB";
   m_dlog->DLogTestTitle(taskName);

   // TODO: this onliy visits the first slot. Need to iterate over all
   // user-selected slots.
   iSlot = vSlot[0];
   DiagSupportLib::SetSlotNumber(iSlot);
   setDCInterface(this) ;
   try {
      Dpin96_init(iSlot, 0);   // gets a board handle for slot:mod and hooks  					    //up thr RT library
      result = Test();
      Diag_cleanup();
   }
   catch (CSCErrorException  &e)  {
     cerr << e.getMessage().c_str();
     cerr << e.getInternalMessage().c_str();
   }
   catch (exception  &e)  {
     cerr << e.what() << endl;
   }
   if ((result == keCalDiagPass))  {
      return(keTR_PASSED);
   }
   else {
      return(keTR_FAILED);
   }
}

void CSCDrvCmpThruEvenOddLB::registerTask()
{
    // Register("Drive To Compare Offsets via Even Odd LB",
          // keTSKTYPE_DIAGNOSTICS,
          // ((std::string(__FILE__) + std::string(__func__)).c_str()),
          // "REV000",
          // // description:
          // "Tests TGs against each other");
    // DeclareTargetType(keInstrumentType_DPin96);
}
