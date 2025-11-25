/**********************************************************************
 * Module:	CSCDtsVernierLinearityError.cpp                                              
 *                                                                    
 * Author:	Ovi Chitayat
 *		Copyright 2007, Credence Systems Corporation              
 *                                                                    
 * Purpose:	This Module contains code to quantify errors associated with
 *		vernier calibration. Instead of quantifying each individual
 *		pallette location, this module will run a burst that uses all
 *		128 locations in the pallette in one burst and will measure
 *		resulting regression error. 
 *                                                                     
 * Notes:	This code was largely brought over from Kalos.
 **********************************************************************/

#include <iostream>
#include <math.h>


#define SPE_CONTROLLER_REV2
#include "cd_pg.h"
#include "CSCAbortTestException.h"

#include "map"
#include <string>
#include "CSCDtsVernierLinearityError.h"
#include "CSCRelayBoard.h"
///<SPR_128061>	- redefinition problem
#ifdef H
#undef H
#endif
///</SPR_128061>

#include "TestIDRegistry_chk.h"





using namespace csc;
using namespace std;
using namespace CSC::Diag;
using namespace dpin96 ;
using namespace csc_rt ;
using namespace CSC::Services::Dibu ;

#define CHN ((chan==RT_VP_UTIL_0)?N_OMNI_CHNL:((chan==RT_VP_UTIL_1)?(N_OMNI_CHNL+1):chan))
#define RtTgGetE2ERegDrv(T) ((T==T1)?R_TG_A_DRV_CAL:(T==T2)?R_TG_B_DRV_CAL:((T==T3)?R_TG_C_DRV_CAL:((T==T4)?R_TG_D_DRV_CAL:R_SYS_DUMMY)))
#define RtTgGetE2ERegExp(T) ((T==T1)?R_TG_A_EXP_CAL:(T==T2)?R_TG_B_EXP_CAL:((T==T3)?R_TG_C_EXP_CAL:((T==T4)?R_TG_D_EXP_CAL:R_SYS_DUMMY)))
#define RtTgGetE2EReg(DRV,T) ((DRV==DRVSIDE)?RtTgGetE2ERegDrv(T):RtTgGetE2ERegExp(T))

static double DtsPer = 80.0e-9 ;
static CSCDtsVernierLinearityError* pCSCDtsVernierLinearityError = NULL ;
static const int Samples = S_TG_ALL_VRN_CAL_RAM ;
static double minErr, maxErr, Typical ;
static int Blinks ; //erroneous result from DTS, get 2, 3 of these per vernier, still talking to Wavecrest...

CSCDtsVernierLinearityError::CSCDtsVernierLinearityError()
{
	setDCInterface(this) ;
	pCSCDtsVernierLinearityError = NULL ;
}
CSCDtsVernierLinearityError::~CSCDtsVernierLinearityError()
{

}
void CSCDtsVernierLinearityError::Diag_cleanup()
{

}

void CSCDtsVernierLinearityError::UpdateCharParams()
{
	int flag = 0 ;
	bool status ;
    CSCDynamicFormatLogic::getParams();
	status = DiagSupportLib::GetCharParameter("AC_VERIFY/Vernier_Cal/IgnoreDriveSide", flag );
	if (status == true ) bSkipDrvSide = (flag)?true:false;
	flag = 0; bSkipDrvSide = (flag)?true:false;
	status = DiagSupportLib::GetCharParameter("AC_VERIFY/Vernier_Cal/IgnoreExpectSide", flag );
	if (status == true ) bSkipExpSide = (flag)?true:false;
	flag = 1; bSkipExpSide = (flag)?true:false;
	flag = -1 ; status = DiagSupportLib::GetCharParameter("AC_VERIFY/Vernier_Cal/RunOnlyThisChannel", flag );
	if (status == true ) iThisChanOnly = (flag==-1)?-1:(int)flag; // SkipAfterSoManyChans
	flag = -1; iThisChanOnly = (flag==-1)?-1:(int)flag;
	if( !DiagSupportLib::GetCharParameter("AC_VERIFY/Vernier_Cal/SkipAfterSoManyChans", m_SkipAfterSoManyChans ) )
		m_SkipAfterSoManyChans = -1;

}

void
CSCDtsVernierLinearityError::getParams()
{
	UpdateCharParams();
}




void
CSCDtsVernierLinearityError::dts_pattern()
{
	int j ;
	char s[80];
	pRT->w_rt_vp_set_vp(RT_VP_SYS_CH);
	pRT->w_rt_asm_init(TRUE);

	for ( j = 0 ; j < 3 ; j++ ) {
		pRT->w_rt_asm_uram("    tset=0 fset=0 rpt lrp=400 ld@boc");	//uram 0
		pRT->w_rt_asm_uram("       tset=1 fset=1");	//uram 1
	}
	for (int i = 2 ; i < Samples - 1 ; i++ ) { //i runs 2 through 126
		sprintf(s,         "    tset=%d fset=1 ", i );	//uram 3,5,7...255, tset runs 2,3,4...126
		for ( j = 0 ; j < 3 ; j++ ) {
			pRT->w_rt_asm_uram("    tset=0  fset=0 rpt lrp=400 ld@boc");	//uram 2,4,6...254
			pRT->w_rt_asm_uram(s);
		}
	}
	sprintf(s,         "    tset=%d fset=1", Samples - 1 );//127
	for ( j = 0 ; j < 3 ; j++ ) {
		pRT->w_rt_asm_uram("    tset=0 fset=0 rpt lrp=400 ld@boc"); //uram
		pRT->w_rt_asm_uram(s);
	}
	sprintf(s,         "    tset=%d fset=1", Samples );//128
	for ( j = 0 ; j < 3 ; j++ ) {
		pRT->w_rt_asm_uram("    tset=0 fset=0 rpt lrp=400 ld@boc"); //uram
		pRT->w_rt_asm_uram(s);
	}
	/*sprintf(s,         "    tset=%d fset=1", Samples + 1 );//129
	for ( j = 0 ; j < 3 ; j++ ) {
		pRT->w_rt_asm_uram("    tset=0 fset=0 rpt lrp=400 ld@boc"); //uram
		pRT->w_rt_asm_uram(s);
	}*/
	pRT->w_rt_asm_uram( "     eset=0 stop");

	if (pRT->w_rt_asm_load(ALL_OMNI,0)==ERROR)
		my_printf("%s::dts_pattern: asm_load error\n",__FILE__);
	pRT->w_rt_vp_set_vp(RT_VP_NULL);
	return;
	
}

void
CSCDtsVernierLinearityError::clr_cal_ram()
{
	RtAddress cal_ram_addr[] = 
		{R_TG_CAL_RAM0,R_TG_CAL_RAM1,R_TG_CAL_RAM2,R_TG_CAL_RAM3};
	U32 i , p[S_TG_CAL_RAM0] = {0} ;
	pRT->w_rt_vp_set_vp(RT_VP_SYS_CH);
	for ( i = 0 ; i < 4 ; i++ )
		pRT->w_K2burstwrite(ALL_OMNI,cal_ram_addr[i], 0, S_TG_CAL_RAM0, p);
}
void
CSCDtsVernierLinearityError::clr_cal_reg()
{
	RtTgEdge t[] = { T1, T2, T3, T4 } ;
	int i ;
	pRT->w_rt_vp_set_vp(RT_VP_SYS_CH);
	for ( i = 0 ; i < 4 ; i++ ){	
		pRT->w_K2write(ALL_OMNI, RtTgGetE2EReg(DRVSIDE,t[i]), 0 );
		pRT->w_K2write(ALL_OMNI, RtTgGetE2EReg(EXPSIDE,t[i]), 0 );
	}
}

DTS_STATUS
CSCDtsVernierLinearityError::dtsInitPW(int samples, double threshold)
{
	string buf ;
        DTS_STATUS status ;
	pRT->w_rt_pg_stop() ;
	pDts->dtsInit("DEV0");
	status =  pDts->dts_setup(PWP, samples,DTS_THRESHOLD,DTS_THRESHOLD) ;

 
	  // original
	  // pDts->dtsTalk(":SYST:MAC/PW+/1/AUT/STAR/50 50")  ;
	  // pDts->dtsTalk(":SYST:ARM///ARM1/ARM2///POS/POS/1/2") ;

	  // pDts->dtsTalk(":SYST:MAC/PW+/1/AUT/STAR/50 50") ;
	  // pDts->dtsTalk(":SYST:ARM///ARM1/ARM1///POS/NEG/1/2") ;
	  // pDts->dtsTalk( ":CHANSTAR:LEV+.5");
	  // pDts->dtsTalk( ":CHANSTOP:LEV+.5");
      pDts->dts_setMode(PWP, DTS_THRESHOLD, DTS_THRESHOLD, 2);
	return status ;
}

void
CSCDtsVernierLinearityError::dts_vernier_in_use(U32 vp, CdCalDir dir)
{
	pRT->w_rt_vp_set_vp(vp);
	switch ( dir ) {
	case DRVSIDE :
		pRT->w_K2write(ALL_OMNI, R_TG_CAL_MOD, 0x0 );
		break;
	case EXPSIDE :
		pRT->w_K2write(ALL_OMNI, R_TG_CAL_MOD, 0xff );
		break;
	}
	pRT->w_rt_vp_set_vp(RT_VP_NULL);
	
}

DTS_STATUS
CSCDtsVernierLinearityError::common_init()
{
	CSC::Services::eBpmType bpmType;
	U32 moduleCount;
	bool bTHMBPresent;
	CSCInstrumentManager::getIMInstance()->getConfig(bpmType, moduleCount, bTHMBPresent);
	pDPIN96->init(m_BoardOffset);
	chans_out();
	dts_pattern();
	clr_cal_ram();
	clr_cal_reg();
	dts_pw_tim();
	pDts->dtsClose();
	return  dtsInitPW( Samples , DTS_THRESHOLD ) ;
}
void
CSCDtsVernierLinearityError::dts_pw_tim()
{
	double dt ;
	U32 CdTgSysCh[] = {1, RT_VP_SYS_CH};
	//trailing edge timing, only active edge will actually drive low
	setup_tset(CdTgSysCh, 0, DtsPer, 0.0, .25*DtsPer, .5*DtsPer, .75*DtsPer );
	//leading edge timing, only active edge drives high
	for ( int i = 1 ; i <= Samples ; i++ ){
		dt = i * RtActivePeriod::Instance()->getActivePeriodLSB();
		setup_tset(CdTgSysCh, i, DtsPer, 0.0+dt, .25*DtsPer+dt, .5*DtsPer+dt, .75*DtsPer+dt );
	}
}

void
CSCDtsVernierLinearityError::dts_pw_fmt(RtTgEdge edge, U32 chan)
{
	RtTgFmt fmt = RT_FMT_DH ;
	U32  chn[2] = { 1, 0 } ;
	U32 CdTgSysCh[] = {1, RT_VP_SYS_CH};
	chn[1] = chan ;
	pRT->w_rt_vp_set_vp(RT_VP_SYS_CH);
	//all channels
	setup_fset(CdTgSysCh, 0, DIS_EDGE, DIS_EDGE, DIS_EDGE, DIS_EDGE); 
	setup_fset(CdTgSysCh, 1, DIS_EDGE, DIS_EDGE, DIS_EDGE, DIS_EDGE);
	switch ( edge ) {
		case T1 ://Active edge, active channel
			setup_fset(chn,0, RT_FMT_DL, DIS_EDGE, DIS_EDGE, DIS_EDGE); 
			setup_fset(chn,1, fmt, DIS_EDGE, DIS_EDGE, DIS_EDGE); 
			break;
		case T2 :
			setup_fset(chn,0, DIS_EDGE, RT_FMT_DL, DIS_EDGE, DIS_EDGE); 
			setup_fset(chn,1, DIS_EDGE, fmt, DIS_EDGE, DIS_EDGE); 
			break;
		case T3 :
			setup_fset(chn,0, DIS_EDGE, DIS_EDGE, RT_FMT_DL, DIS_EDGE); 
			setup_fset(chn,1, DIS_EDGE, DIS_EDGE, fmt, DIS_EDGE); 
			break;
		case T4 :
			setup_fset(chn,0, DIS_EDGE, DIS_EDGE, DIS_EDGE, RT_FMT_DL ); 
			setup_fset(chn,1, DIS_EDGE, DIS_EDGE, DIS_EDGE, fmt); 
			break;
	}
	pRT->w_rt_vp_set_vp(RT_VP_NULL);
}

void
CSCDtsVernierLinearityError::dts_levels(U32 chan)
{

	int nullPins = dpin96::IC_VPM_SYS_NULL;
	double range = 8.0 ;
	int allPins = pDPIN96->getVPM()->getBoardAll(); 
	check_bi_fifo_busy(10);
	pRT->w_rt_vp_set_vp(RT_VP_ALL_CH);
	pRT->w_K2write(IC0, R_IC_CH_REG, allPins);
	
	pDPIN96->setVIH( allPins, range, 0 );
	pDPIN96->setVIL( allPins, range, 0 );
	pDPIN96->setVOH( allPins, range, 0 );
	pDPIN96->setVOL( allPins, range, 0 );
	pDPIN96->disableVClamp( allPins );
	
	pDPIN96->setVIH( chan, range, 2.0 );
	pDPIN96->setVIL( chan, range, 0.0 );

	pRT->w_rt_vp_set_vp(RT_VP_NULL);
	pRT->w_K2write(IC0, R_IC_CH_REG, nullPins);
}
bool
CSCDtsVernierLinearityError::process_dts_data(const char* tmp_buf, int chan, RtTgEdge edge, CdCalDir dir)
{
	int inc, i = 0 ;
	const char* tmp = tmp_buf ;
	char c_num_of_bytes[9] ;
	int num_of_bytes ;
	double pws[Samples], errs[Samples];
	double avr  = 0, prev ;

#if DOUBLE_DATA
	double pw ;
#else
	float pw ;  //should be enough accuracy/resolution     	
#endif

	while ( *tmp != '#') { //gross validation of data stream
		tmp++ ; i++ ;
		if (i == 10 ) {
			my_printf("%s::process_dts_data unrecognized data back from DTS\n", __FILE__ );
			return false;
		}
	}
	tmp++;
	//find number of digits in number describing number of bytes in trailing data stream
	switch ( *tmp ) {
	default:
		my_printf("size of word containing size returned from DTS is unexpected - '%c'\n", *tmp);
		return false ;
	case '3' :
		inc = 3 ;
		break;
	}
	tmp++;
	strncpy(c_num_of_bytes, tmp, inc );
	tmp += inc ;
	c_num_of_bytes[inc] = '\0' ;
	num_of_bytes = atoi(c_num_of_bytes);
	my_printf("chn=%d edge=%d dir=%d\t",chan,edge,dir);
	int meas = num_of_bytes/WORD_SIZE ;
	meas = ( meas > Samples ) ? Samples : meas ;
	for (i = 0 ; i < meas ; i++, tmp +=WORD_SIZE ) {
		strncpy((char*)&pw, tmp, WORD_SIZE) ; //this gets around memory alignment issues
		my_printf("%g\t",pw*1e9);
		pws[i] = (double)pw ;
	} 
	my_printf("\n");
	my_printf("Errchn=%d edge=%d dir=%d\t",chan,edge,dir);
	for (i = 0, avr = 0.0 , prev = Typical ; i < meas ; i++){
		errs[i] = DtsPer - i*RtActivePeriod::Instance()->getActivePeriodLSB() - pws[i] ;
		if ( errs[i] > 1e-9 ) {
			Blinks++ ;
			errs[i] = prev ;
		}
		avr += errs[i] ;
		my_printf("%g\t",  errs[i] * 1e12);
		if (errs[i] < minErr) minErr = errs[i] ;
		if (errs[i] > maxErr) maxErr = errs[i] ;
		prev = errs[i] ;
	}
	avr /= meas ;
	Typical = avr ;
	my_printf("\tavr=%g ps stdev=%g ps\n", avr*1.0e12, 1.0e12*lstdev(num_of_bytes/WORD_SIZE, errs) );


	return true ;
}

void
CSCDtsVernierLinearityError::dts_restart()
{
	pRT->w_rt_pg_stop() ;
	pRT->w_rt_vp_set_vp(RT_VP_NULL);
	sleep(2); //allows DTS to get set
	pRT->w_rt_pg_start(OMNI, 0, RT_RST_PG, 10) ;
     
}

static void dts_call_back()
{
	if ( pCSCDtsVernierLinearityError == NULL ) return ;
	pCSCDtsVernierLinearityError->dts_restart() ;
}



bool
CSCDtsVernierLinearityError::dtsCvrnData()
{
	RtTgEdge edge ;
	CdCalDir dir ;
	int i,  j, k, chan, chans, chans_done, size, maxChans ;
	string str ;
	char buf[105] ; //why 105 ? because!!
	char tmp_buf[5000]; //why 5000 ? why not ?

    CSCRelayBoard Rbd(getDibuCbits(), pDPIN96);
    switch (Rbd.promptPresent(this, keDlgType_YESNOCANCEL))
    {
    default:
    case keDC_CANCEL: 
        return false;
    case keDC_YES: 
        relayLbPresent = true; break;
    case keDC_NO: 
        relayLbPresent = false; break;
    }

	Blinks = 0 ;
	maxErr = -100.0 ; minErr = 100.0 ; Typical = 100.0e-12 ;
	maxChans = m_SkipAfterSoManyChans;
	std::shared_ptr<U32> vplist = cd_vplist;
	chans = vplist.get()[0] ;
	pRT->w_rt_vp_set_vp(RT_VP_SYS_CH);
	dlg_ptest_init(0.0,0.0, PTST_PREC3 | PTST_UNIT_ns ) ;
        if ( common_init() ) return false ;
	for ( i = 0, chans_done = 0 ; i < chans ; i++, chans_done++ ){
		chan = vplist.get()[i+1] ;
		// if ( chan == 0 ) continue ;
		if ( iThisChanOnly != -1 && iThisChanOnly != (chan % n_board_chnl) ) 
            continue ;
		if ( relayLbPresent == true ) 
            Rbd.connectVernierCal(chan);
		else {
			str = "    Connect to channel " ;
			sprintf(buf, "%d on slot %d    ", chan % n_board_chnl, iSlot );
			str+= buf ;
			if ( GetAnswer(str.c_str(),keDlgType_OKCANCEL, keDC_OK) == keDC_CANCEL) break ;	
		}
		for ( j = 0 ; j < 2 ; j++ ) {
			dir = ( j==0 ) ? DRVSIDE : EXPSIDE ;
			if ( bSkipDrvSide && dir == DRVSIDE ) continue ;
			if ( bSkipExpSide && dir == EXPSIDE ) continue ;
			dts_vernier_in_use(RT_VP_SYS_CH, dir);
			for ( k = (int)T1 ; k <= (int)T4 ; k++ ) {
				edge = (RtTgEdge ) k ;
				dts_pw_fmt(edge, chan);
				dts_levels(chan);
				size = (Samples)*WORD_SIZE+5 ;
				 memset((void*)tmp_buf, 'c' , sizeof(tmp_buf) );
				if ( dts2070_meas_data ( (unsigned char*)tmp_buf, &size, dts_call_back ) ){
						my_printf("dts2070_meas_data returns error");
						return false ;
				}
				else{
					if ( size != ( Samples*WORD_SIZE+5 ) ) {
						my_printf("%s:dts2070_meas_data chn=%d edge=%d dir=%d size requested=%d does not match size read=%d from DTS\n",
							  __FILE__, chan, edge, dir,Samples*WORD_SIZE+5, size);
						return false;
					}
					if ( process_dts_data(tmp_buf, chan, edge, dir ) == false ) return false ; 
				}
			}
		}
		if ( maxChans != -1  && maxChans == (chans_done+1) ) break; // !!!!!
        }
	my_printf("MaxErr=%gps MinErr=%gps Blinks=%d BlinksPerVernier=%d\n", maxErr*1e12, minErr*1e12, Blinks, Blinks/(8*(chans_done+1)) ) ;
	pDts->dtsClose();
	dts_vernier_in_use(RT_VP_SYS_CH, DRVSIDE);
	return true ;
}

bool CSCDtsVernierLinearityError::DtsVernierLinErrs()
{
	bool testPassed ;
	// relayLbPresent  = true ;
	getParams();
	// if ( GetAnswer("Use Relay Load Board?",keDlgType_YESNO, keDC_YES) == keDC_NO )
	//     relayLbPresent = false ;

	testPassed = dtsCvrnData()  ;
	return testPassed ;
}


teDiagResult 
CSCDtsVernierLinearityError::Test ()
{
	DibuPowerSupplyVector PsVec ;
	PsVec.push_back ( CSC::Services::Dibu::DibuPowerSupplyP12V );
	bool testPassed = true;
    try {
	    // pDibu = NULL ;
	    // pDibu = getDibuCardImp();
	    // pDibu->init();
	    // pDibu->enableCbits();
	    // pDibu->turnOnSupply(PsVec, CSC::DMD::KEEP_ON );
	    initForAlltestRuns(); 
	    testPassed = DtsVernierLinErrs();
    } catch ( Diag::MaxFailAbortTestException e ) {
	;
    } catch ( Diag::AbortTestException e ) {
	cleanup ( );
	return keCalDiagAborted;
    } 

    releaseDibuCbits();
    // if ( pDibu != NULL ) {
	//     pDibu->turnOffSupply(PsVec);
	//     delete pDibu ;
    // }

    cleanup ( );
   /* m_strStrm << endl << " CSCDtsVernierLinearityError " 
	      << ( testPassed ? " Passed " : " Failed " )
	      << endl;
    m_displayUtil->logOutPut ( m_strStrm );*/
    return testPassed ? keCalDiagPass : keCalDiagFail;
}

int CSCDtsVernierLinearityError::runTask()
{
   ::teDiagResult result(keCalDiagPass);
   // Get Slot of the board being tested
   std::vector<int> vSlot;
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
   const char* taskName = "Vernier Linearity Errors";
   m_dlog->DLogTestTitle(taskName);

   // TODO: this onliy visits the first slot. Need to iterate over all
   // user-selected slots. 
   iSlot = vSlot[0];
   DiagSupportLib::SetSlotNumber(iSlot);
   setDCInterface(this) ;
   pCSCDtsVernierLinearityError = this ;
   try {
      Dpin96_init(iSlot, 0);   // gets a board handle for slot:mod and hooks  					    //up thr RT library
      if ( ! g_tester_mapped ) return(keTR_FAILED);
      pDts = new CSCDts(pRT) ;
      result = Test();
      Diag_cleanup();
      delete pDts ;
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

void CSCDtsVernierLinearityError::registerTask()
{
    // Register("Vernier Linearity Errors",
          // keTSKTYPE_DIAGNOSTICS,
          // ((std::string(__FILE__) + std::string(__func__)).c_str()),
          // "REV000",
          // // description:
          // "Quantifies Linearity errors in OMNI vernier calibration using DTS");
    // DeclareTargetType(keInstrumentType_DPin96);
}

