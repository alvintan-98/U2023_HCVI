/**********************************************************************
 * Module:	CSCDtsVernierCal.cpp
 *
 * Author:
 *		Copyright 2008, Credence Systems Corporation
 *
 * Purpose:	This Module contains vernier calibration
 *
 *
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
#include "Dpin96VernierCalibrationEEPROMIO.h"
#include "CSCDtsVernierCal.h"
#include "gpib_wrapper.h"
#include "CSCRelayBoard.h"

//Unomment the following line id DTS is present
#define DTS_IS_PRESENT

// <SPR_128261>
// added this undef for resolving redifinition conflict error: "H" redefined
// /vobs/source/include/user/UnitModifier.h:76:1:
// /vobs/dmd/system/include/services/CSCRT_DPIN96TimingGeneratorRT.h:62:1
#ifdef H
  #undef H
#endif
// </SPR_128261>

#include "TestIDRegistry_cal.h"


using namespace csc;
using namespace std;
using namespace CSC::Diag;
using namespace dpin96 ;
using namespace csc_rt ;
using namespace CSC::Services ;
using namespace CSC::Services::Dibu ;

#define CHN ((int)(chan%N_BOARD_CHNL))
#define RtTgGetE2ERegDrv(T) ((T==T1)?R_TG_A_DRV_CAL:(T==T2)?R_TG_B_DRV_CAL:((T==T3)?R_TG_C_DRV_CAL:((T==T4)?R_TG_D_DRV_CAL:R_SYS_DUMMY)))
#define RtTgGetE2ERegExp(T) ((T==T1)?R_TG_A_EXP_CAL:(T==T2)?R_TG_B_EXP_CAL:((T==T3)?R_TG_C_EXP_CAL:((T==T4)?R_TG_D_EXP_CAL:R_SYS_DUMMY)))
#define RtTgGetE2EReg(DRV,T) ((DRV==DRVSIDE)?RtTgGetE2ERegDrv(T):RtTgGetE2ERegExp(T))
// For MEASURE() delay value is set to 10ms
#define MEASURE(x) switch ( pDts->dts_start_measure_stop(x, dtsMeasureData, 10000 ) ) { \
	case 0 : \
		tmp+=dtsMeasureData.average ; break ; \
	default : \
		switch (GetAnswer("Cable connected? Yes-repeat chan, No-abort, Cancel-skip to next chan", keDlgType_YESNOCANCEL,keDC_CANCEL)){\
		case keDC_YES : goto repeat_chan; break;\
		case keDC_NO  : return false ; break; \
		default : case keDC_CANCEL : \
			ReportMsrmntResult( keTR_FAILED ) ; \
			/*SetChannelResult(keTR_FAILED, CHN);*/ \
			 testPassed = false; \
			goto next_chan ; break ; \
		}\
		break;\
	};
#define TLSB_PS  (RtActivePeriod::Instance()->getActivePeriodLSB()*1e12) // RT_TG_TIM_LSB = 19.53125e-12
#define CVRN_STDEV_LO		0.8	      	/* CVRN STDEV (1-sigma) low  limit */
#define CVRN_STDEV_HI		3.3		/* CVRN STDEV (1-sigma) high limit */
//2.6ns + startup value
static double Buffer[N_BOARD_CHNL][DTS_DELAYS_PER_VER] ;
//static double PICOBuffer32[N_BOARD_CHNL][ALL_PICO_COMB] ;
static int  pico32[N_BOARD_CHNL][ALL_PICO_COMB], nano[N_BOARD_CHNL][NANO_TAPS];
static double base[N_BOARD_CHNL] ;
static int chnDone[N_BOARD_CHNL];
static double DtsPer=DTS_PER;

#define MIN_GATE_DELAY	80000.0
#define MAX_GATE_DELAY	180000.0


CSCDtsVernierCal::CSCDtsVernierCal()
{
	setDCInterface(this) ;
}
CSCDtsVernierCal::~CSCDtsVernierCal()
{
}
void CSCDtsVernierCal::Diag_cleanup()
{
}

void
CSCDtsVernierCal::UpdateCharParams()
{
	m_flag = 0;
	bool status;
    CSCDynamicFormatLogic::UpdateCharParams();
	status = DiagSupportLib::GetCharParameter("IgnoreDriveSide", m_flag);
	if (!status) m_flag = 0;
	if (status == true ) bSkipDrvSide = (m_flag)?true:false;
        status = DiagSupportLib::GetCharParameter("IgnoreExpectSide", m_flag);
    	if (!status) m_flag = 0;
    if (status == true ) bSkipExpSide = (m_flag)?true:false;
	status = DiagSupportLib::GetCharParameter("RunOnlyThisChannel", m_flag);
	if (!status) m_flag = 0;
	if (status == true ) iThisChanOnly = m_flag;
    status = DiagSupportLib::GetCharParameter("UseSmcChannelList", m_flag);
	if (!status) m_flag = 0;

	bUseList = status && (m_flag!=0);

	string d(dumpfile_path.c_str());
	const char * str;
    status = DiagSupportLib::GetCharParameter("path", str );
    if (!status) d = "";
    else d = str;
	bUseDumpfile = status;
	m_gpibAddrStatus = DiagSupportLib::GetCharParameter("gpibAddr", m_gpibAddr);
	if (!m_gpibAddrStatus) m_gpibAddr = 22;

	m_dtsDev_status = DiagSupportLib::GetCharParameter("DtsDev", str);
    if (!m_dtsDev_status) m_dtsDev_buf = "";
    else m_dtsDev_buf = str;
}


void
CSCDtsVernierCal::dts_pattern()
{
	pRT->w_rt_vp_set_vp(RT_VP_SYS_CH);
	pRT->w_rt_asm_init(TRUE);
	pRT->w_rt_asm_uram("    eset=0");
	pRT->w_rt_asm_uram("    eset=0");
	pRT->w_rt_asm_uram("L1: eset=0");
	pRT->w_rt_asm_uram("    eset=1 goto L1");
	pRT->w_rt_asm_uram("    eset=0 stop");
	if (pRT->w_rt_asm_load(ALL_OMNI,0)==-1)
		my_printf("%s::dts_pattern: asm_load error\n",__FILE__);
	pRT->w_rt_vp_set_vp(RT_VP_NULL);
	return;

}

void
CSCDtsVernierCal::clr_cal_ram()
{
	RtAddress cal_ram_addr[] =
		{R_TG_CAL_RAM0,R_TG_CAL_RAM1,R_TG_CAL_RAM2,R_TG_CAL_RAM3};
	U32 i , p[S_TG_CAL_RAM0] = {0} ;
	pRT->w_rt_vp_set_vp(RT_VP_SYS_CH);
	for ( i = 0 ; i < 4 ; i++ )
		pRT->w_K2burstwrite(ALL_OMNI,cal_ram_addr[i], 0, S_TG_CAL_RAM0, p);
}
void
CSCDtsVernierCal::clr_cal_reg()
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
CSCDtsVernierCal::dtsInitPW(int samples, double threshold)
{
	string buf ;
	char buf1[500] ;
	DTS_STATUS status ;
	pRT->w_rt_pg_stop() ;
	if ( m_dtsDev_status == false ) pDts->dtsInit("DEV0");
	else {
		strcpy(buf1, m_dtsDev_buf.c_str());
		pDts->dtsInit(buf1);
	}
	status =  pDts->dts_setup(PWP, samples,DTS_THRESHOLD,DTS_THRESHOLD) ;
	return status ;

}

void
CSCDtsVernierCal::dts_vernier_in_use(U32 vp, TDrvExp drv_exp)
{
	pRT->w_rt_vp_set_vp(vp);
	switch ( drv_exp ) {
	case DRV_SIDE :
		pRT->w_K2write(ALL_OMNI, R_TG_CAL_MOD, 0x0 );
		break;
	case EXP_SIDE :
		pRT->w_K2write(ALL_OMNI, R_TG_CAL_MOD, 0xff );
		break;
	}
	pRT->w_rt_vp_set_vp(RT_VP_NULL);
}

void
CSCDtsVernierCal::common_init(TDrvExp drv_exp)
{
	eBpmType bpmType;
	U32 moduleCount;
	bool bTHMBPresent;
	CSCInstrumentManager::getIMInstance()->getConfig(bpmType, moduleCount, bTHMBPresent);
	if ( g_tester_mapped ) {
		pDPIN96->init(m_BoardOffset);
		chans_out();
		dts_pattern();
		clr_cal_ram();
		clr_cal_reg();
		pDts->dtsClose();
		if ( dtsInitPW( 256 , DTS_THRESHOLD )  )return ;
		dts_vernier_in_use(RT_VP_SYS_CH, drv_exp);
	}
}


void
CSCDtsVernierCal::dts_pw_tim_fmt(RtTgEdge edge, U32 chan)
{
	RtTgFmt fmt = RT_FMT_DH ;
	U32  chn[2] = { 1, 0 } ;
	U32 CdTgSysCh[] = {1, RT_VP_SYS_CH};
	chn[1] = chan ;
	pRT->w_rt_vp_set_vp(RT_VP_SYS_CH);
	setup_fset(CdTgSysCh, 0, DIS_EDGE, DIS_EDGE, DIS_EDGE, DIS_EDGE);
	setup_fset(CdTgSysCh, 1, DIS_EDGE, DIS_EDGE, DIS_EDGE, DIS_EDGE);
	setup_tset(CdTgSysCh, 0, DtsPer, 0.0, .25*DtsPer, .5*DtsPer, .75*DtsPer );
	setup_tset(CdTgSysCh, 1, DtsPer, 0.0, .25*DtsPer, .5*DtsPer, .75*DtsPer );
	switch ( edge ) {
		case T1 :
			setup_fset(chn,0, DIS_EDGE, RT_FMT_DL, DIS_EDGE, DIS_EDGE);
			setup_fset(chn,1, fmt, DIS_EDGE, DIS_EDGE, DIS_EDGE);
			setup_tset(chn,0, DtsPer, .8*DtsPer, .5*DtsPer, .8*DtsPer, .8*DtsPer );
			setup_tset(chn,1, DtsPer, .5*DtsPer, .8*DtsPer, .8*DtsPer, .8*DtsPer );
			break;
		case T2 :
			setup_fset(chn,0, RT_FMT_DL, DIS_EDGE, DIS_EDGE, DIS_EDGE);
			setup_fset(chn,1, DIS_EDGE, fmt, DIS_EDGE, DIS_EDGE);
			setup_tset(chn,0, DtsPer, .5*DtsPer, .8*DtsPer, .8*DtsPer, .8*DtsPer );
			setup_tset(chn,1, DtsPer, .8*DtsPer, .5*DtsPer, .8*DtsPer, .8*DtsPer );
			break;
		case T3 :
			setup_fset(chn,0, RT_FMT_DL, DIS_EDGE, DIS_EDGE, DIS_EDGE);
			setup_fset(chn,1, DIS_EDGE, DIS_EDGE, fmt, DIS_EDGE);
			setup_tset(chn,0, DtsPer, .5*DtsPer, .8*DtsPer, .8*DtsPer, .8*DtsPer );
			setup_tset(chn,1, DtsPer, .8*DtsPer, .8*DtsPer, .5*DtsPer, .8*DtsPer );
			break;
		case T4 :
			setup_fset(chn,0, RT_FMT_DL, DIS_EDGE, DIS_EDGE, DIS_EDGE);
			setup_fset(chn,1, DIS_EDGE, DIS_EDGE, DIS_EDGE, fmt);
			setup_tset(chn,0, DtsPer, .5*DtsPer, .8*DtsPer, .8*DtsPer, .8*DtsPer );
			setup_tset(chn,1, DtsPer, .8*DtsPer, .8*DtsPer, .8*DtsPer, .5*DtsPer );
			break;
	}
	pRT->w_rt_vp_set_vp(RT_VP_NULL);
}

const RtAddress CVRN_R[2][4] = {
	{R_TG_A_DRV_VRN_CAL_RAM, R_TG_B_DRV_VRN_CAL_RAM, R_TG_C_DRV_VRN_CAL_RAM, R_TG_D_DRV_VRN_CAL_RAM},
	{R_TG_A_EXP_VRN_CAL_RAM, R_TG_B_EXP_VRN_CAL_RAM, R_TG_C_EXP_VRN_CAL_RAM, R_TG_D_EXP_VRN_CAL_RAM}
};
void
CSCDtsVernierCal::dts_loadCvrnVal(int chan, int val, RtTgEdge edge, TDrvExp drv_exp)
{
	pRT->w_rt_vp_set_vp(chan);
	for( int i = 0; i < VERNIER_STEPS; i++)
	    pRT->w_K2writeOffset(ALL_OMNI, CVRN_R[drv_exp][edge], i, val ) ;
}

void
CSCDtsVernierCal::LoadCalToHW(U32 ch, TDrvExp drv_exp, RtTgEdge edge, bool valid)
{
	pRT->w_rt_vp_set_vp(ch);
	for( int i = 0; i < VERNIER_STEPS; i++)
        {
		pRT->w_K2writeOffset(ALL_OMNI, CVRN_R[drv_exp][edge], i, curTGcalData.Hw_data[i]);
        }
}

void
CSCDtsVernierCal::dts_levels(U32 chan)
{
	int nullPins = dpin96::IC_VPM_SYS_NULL;
	double range = 8.0 ;
	int allPins = pDPIN96->getVPM()->getBoardAll();
	check_bi_fifo_busy(10);
	pRT->w_rt_vp_set_vp(RT_VP_ALL_CH);
	pRT->w_K2write(IC0, R_IC_CH_REG, allPins);

	pDPIN96->setVIH( allPins, range, DTS_VIH );
	pDPIN96->setVIL( allPins, range, DTS_VIL );
	pDPIN96->setVOH( allPins, range, 0 );
	pDPIN96->setVOL( allPins, range, 0 );
	pDPIN96->disableVClamp( allPins );

	pRT->w_rt_vp_set_vp(RT_VP_NULL);
	pRT->w_K2write(IC0, R_IC_CH_REG, nullPins);
}
void
CSCDtsVernierCal::levelsAllCh()
{
	int nullPins = dpin96::IC_VPM_SYS_NULL;
	double range = 8.0 ;
	int allPins = pDPIN96->getVPM()->getBoardAll();
	check_bi_fifo_busy(10);
	pRT->w_rt_vp_set_vp(RT_VP_ALL_CH);
	pRT->w_K2write(IC0, R_IC_CH_REG, allPins);

	pDPIN96->setVIH( allPins, range, DTS_VIH );
	pDPIN96->setVIL( allPins, range, DTS_VIL );
	pRT->w_rt_vp_set_vp(RT_VP_NULL);
	pRT->w_K2write(IC0, R_IC_CH_REG, nullPins);
}

void CSCDtsVernierCal::initBufs()
{
	int i, j;
	memset(base, 0, sizeof(base));
	memset(pico32, 0, sizeof(pico32));
	memset(::nano, 0, sizeof(::nano));
	memset(Errs, 0, sizeof(Errs));
	memset(curTGcalData.Hw_data, 0, sizeof(curTGcalData.Hw_data));
	memset(chnDone, 0, sizeof(chnDone));

	for (i=0;i<(N_OMNI_CHNL+2);i++)
		for(j=0;j<DTS_DELAYS_PER_VER;j++)
			Buffer[i][j] = 1e50+i*j*1e50 ; //each entry is huge but also diff is huge
}

int CSCDtsVernierCal::nano_dly(U32 chan, int x)
{
	int i, nano_dly = 0;
	if (x == 0)	return 0;
	for (i=0; i<x; i++)
        {
		nano_dly += ::nano[CHN][i];
        }
	return nano_dly;
}

int CSCDtsVernierCal::pico_dly(U32 chan, int x)
{
	// int i, pico_dly = 0;
	// // if (x == 0)	return 0;
	// for (i=0; i<ALL_PICO_COMB; i++)  if (x == i) pico_dly = pico32[CHN][i];
	// return pico_dly;
	return pico32[CHN][x];
}

void
CSCDtsVernierCal::writeToEeprom()
{
	U32 palet_indx ;
	Dpin96VernierCalData calData;
	Dpin96VernierCalData::VernierCodeArray Code ;
	Dpin96VernierCalibrationEEPROMIO* pEEPROMIO = new Dpin96VernierCalibrationEEPROMIO();
	if (pEEPROMIO->isCalValid(iSlot))
		pEEPROMIO->load(iSlot, calData);
	for (palet_indx = 0; palet_indx < CalDataBuffer.size() ; palet_indx++){
		if (CalDataBuffer[palet_indx].valid != true ) continue ;
		Code.clear();
		for ( int i = 0 ; i < CVRN_STEPS ; i++ )
			Code.push_back( CalDataBuffer[palet_indx].Hw_data[i] ) ;
		calData.setCalData((CalDataBuffer[palet_indx].ch)%N_BOARD_CHNL, TG_ARG, DE_ARG, Code );
	}
	pEEPROMIO->unload(iSlot, calData);
	delete pEEPROMIO ;
}
static double Cpk(int n, double* values, double hiLimit, double loLimit)
{
        double sigma, cpl, cph, Sum, SumOfSqrs ;
	int i ;
        if ( n < 2 )  return 0.0 ;
	for ( i = 0, Sum=0, SumOfSqrs=0 ; i < n ; i++ ) { Sum+=values[i] ; SumOfSqrs+=(values[i]*values[i]); }
        sigma = sqrt((n*SumOfSqrs-Sum*Sum)/(n*(n-1)));
        cpl = (hiLimit-Sum/n)/(3*sigma); cph = (Sum/n-loLimit)/(3*sigma);
        return ( cpl > cph ) ? cph : cpl ;
}


//macro defined DPIN96CardImp.h, used by DPIN96CardImp.cpp as well as in here
#ifdef VER_CAL_BEST_FIT_OUTPUT
extern int chnIndx ;
extern int storeFlag ;
#endif

bool CSCDtsVernierCal::DtsVernierCal(std::shared_ptr<U32> vplist, RtTgEdge edge, TDrvExp drv_exp, bool interactive, int warm)
{
	U32 i, j, m,  val;
	U32 chan, chans ;
	bool testPassed = true;
	struct dtsMeasurements dtsMeasureData ;
	double delay, tmp, EXP, Y, picoSum;
	bool valid, /*foundOneValid,*/ bresult ;
	int chValid;
	char buf[1000] ;
	/*foundOneValid = false;*/ chValid = -1;
        curPNcalData.m_slot = iSlot;
	//teTaskResult result ;
	char failString[10] ;

	sprintf(buf, "Mount Relay on Slot%d, connect DTS CH2 to root of relay LB", iSlot);
	vplist = cd_vplist ;
	common_init(DRV_SIDE);
	levelsAllCh();
	if ( bUseList  == true ) {
				iThisChanOnly = -1 ;
				updateChannelList( vplist.get()) ;
	}
	chans = vplist.get()[0] ;

	initBufs();
	// GetAnswer(buf,keDlgType_OK, keDC_OK);
	CSCRelayBoard Rbd(getDibuCbits(), pDPIN96);
	if (keDC_CANCEL==Rbd.promptPresent(this, keDlgType_OKCANCEL))
		return false;

	dts_pw_tim_fmt(edge, 0); //debug flag may set DtsPer in this function - call it before
	dts_levels(0);

     /* Initialize the DTS gpib interface to:
        Index of GPIB Board (BrdIndx or 'gpib_board'),
        Primary GPIB addres (PAD or 'gpib_device'),
        Secondary GPIB address is 0 (SAD),
        Timeout period is 10 seconds (value #13) (TMO),
        End-of-transfer (EOT) mode is 1 (EOI) and
        EOS detection mode is 0. */
	if ( m_gpibAddrStatus  ) {
             dts_device_no[gpib_device] = ibdev(0,m_gpibAddr,0,13,1,0x4A) ;
        }
    pDts->dts_setMode(PWP, DTS_THRESHOLD, DTS_THRESHOLD, 2);
        // pDts->dtsTalk(":SYST:MAC/PW+/2/AUT/STAR/50 50") ;
        // pDts->dtsTalk(":SYST:ARM///ARM1/ARM1///POS/NEG/1/2") ;
    	// sprintf(buf,":CHANSTAR:LEV+%g",DTS_THRESHOLD);
    	// pDts->dtsTalk ( buf);
    	// sprintf(buf,":CHANSTOP:LEV+%g",DTS_THRESHOLD);
    	// pDts->dtsTalk ( buf);

        nvm = pDPIN96->getNvm();
	nvm->initVernPicoNanoCalData ( curPNcalData );
#ifdef VER_CAL_BEST_FIT_OUTPUT
	storeFlag = 1 ;
#endif

	// sout << "Sigma of BestFit errors in [ps] Lo Lim\t" << CVRN_STDEV_LO << "\tHi Lim\t" << CVRN_STDEV_HI << endl ;
	// LogMessage(sout.str().c_str(), keDCLOG_PASS);

        picoSum = 0.0;
	for ( i = 0 ; i < chans ; i++ ){ // For all the instrument channels
	getDCInterface()->m_dlog->setTestID(0);
	//result = keTR_PASSED ;
	strcpy(failString, " PASS");
	valid = true ;
repeat_chan :
		chan = vplist.get()[i+1];
        Rbd.connectVernierCal(chan);
		// setRelayToChan(chan); //old rel_chan_out(chan);
		//connectVernierCal(chan); // This should be uncommented when new relay board is available

		// DTS_DELAYS_PER_VER is set 37, Nano Stage(32)+Pico stages(5)
		// Nano Stage is a serially connected 32 delay element, each element is 100ps delay
		// These element can be only enabled in serial manner
		// Pico Stage consists of 8, 16, 32, 64, 128ps. These element can be combined any way you want
		if(CheckState() == keCMD_STOP) throw keTR_ABORTED;
                chnDone[CHN] = 0;

		for ( m = 0, tmp = 0 ; m < ALL_PICO_COMB ; m++ ){ // For all Pico delay combinatios
			// "val" is the value write into Cal Mem 128x10
			val = m ;
			dts_pw_tim_fmt(edge, chan);
			dts_loadCvrnVal(chan, val, edge, drv_exp);
			if ( m == 0  )  { tmp = 0.0 ;
#ifdef DTS_IS_PRESENT
			MEASURE(PWP) ;MEASURE(PWP) ;MEASURE(PWP) ; MEASURE(PWP) ;MEASURE(PWP) ;
#endif //DTS_IS_PRESENT
			}
#ifdef DTS_IS_PRESENT
			MEASURE(PWP) ;
#endif //DTS_IS_PRESENT
			if ( m == 0 ) {
				dtsMeasureData.average = tmp / 6 ;
				base[CHN] = dtsMeasureData.average ;
				delay = 0.0 ;
			}
			else delay = base[CHN] - dtsMeasureData.average ;
			delay *= 1e15 ;

                        curPNcalData.m_Delays[(CHN)*TGS_PER_CHAN].m_picoData[m] = pico32[CHN][m] = (int)(delay +.5);

			// Check to see current pico value is not bigger than previous pico sum
			// If current pico value exceeds one system LSB, 19.53125e-12, than we need to datalog Warning message.
			if(((pico32[CHN][m] - picoSum) > 19531.25 ) && m > 0) {
			sprintf(buf, "WARNING: For channel:%d, Pico step %d measurement is bigger than one LSB compare to previous Pico combination value. \n", CHN, (int)m);
			getDCInterface()->m_dlog->DLogFailMessage(DiagSupportLib::GetSlotNumber(), 0, 0, DiagSupportLib::GetExternalName(), buf);
			}

			picoSum = picoSum + pico32[CHN][m];


			if(CheckState() == keCMD_STOP) throw keTR_ABORTED;
		}
		for ( j = 6, tmp = 0 ; j < NANO_TAPS ; j++ ){ // For Nano delay elements
			if ( chnDone[CHN] ) {//fill up with large femto number, could not possibly be a valid gate delay in an OMNI
				curPNcalData.m_Delays[(CHN)*TGS_PER_CHAN].m_nanoData[(j>6)?j-6:0] = ::nano[CHN][(j>6)?j-6:0] = (int)TOP_VRN_DELAY ;
				continue;
			}

			// "val" is the value write into Cal Mem 128x10
			val = (j-5)<<5;
			dts_pw_tim_fmt(edge, chan);
			dts_loadCvrnVal(chan, val, edge, drv_exp);
#ifdef DTS_IS_PRESENT
			MEASURE(PWP) ;
#endif //DTS_IS_PRESENT
			delay = base[CHN] - dtsMeasureData.average ;

			delay *= 1e15 ;
			if ( delay > TOP_VRN_DELAY ) {
				chnDone[CHN] = 1 ; // Exceeding addressable delay, go to next pin
				curPNcalData.m_Delays[(CHN)*TGS_PER_CHAN].m_nanoData[(j>6)?j-6:0] = ::nano[CHN][(j>6)?j-6:0] = (int)TOP_VRN_DELAY ;
				continue ;
			}
			Buffer[CHN][j] = delay ;  // store delay value

			//store individual gate delays in femto seconds
			if ( j == 6 ) curPNcalData.m_Delays[(CHN)*TGS_PER_CHAN].m_nanoData[0] = ::nano[CHN][0] = (int)(delay +.5) ;
			else {
				delay = (Buffer[CHN][j] - Buffer[CHN][j-1]) ;
				curPNcalData.m_Delays[(CHN)*TGS_PER_CHAN].m_nanoData[(j>6)?j-6:0] = ::nano[CHN][(j>6)?j-6:0] = (int)delay;
				bresult =  ( delay > MAX_GATE_DELAY ) || ( delay < MIN_GATE_DELAY )  ;
				if  ( bresult==true  ) { /*result = keTR_FAILED ;*/ testPassed = false;  //SetChannelResult(keTR_FAILED, CHN);
					valid = false ; }

				bool reset_pushed = DiagSupportLib::DiagUserReset();
				if (reset_pushed) {
					string str = static_cast<string>( DiagSupportLib::GetExternalName());
					str += " Interrupted by User\n";
					getDCInterface()->m_dlog->DLogTestMessage(1, str.c_str());

				}


			}
			// Check to see each nano gate is smaller than last pico comb by one tester LSB, 19.53125e-12
			if((::nano[CHN][j-6] - pico32[CHN][31]) > 19531.25) {
			   sprintf(buf, "WARNING: For channel:%d, Nano gate %d delay is %gps Max Pico Delay is %gps Gap is %gps > one LSB \n",
					   CHN, (int)j-6,
					   static_cast<double>(::nano[CHN][j-6]/PICO2FEMTO),
					   static_cast<double>(pico32[CHN][31]/PICO2FEMTO),
					   static_cast<double>((::nano[CHN][j-6]-pico32[CHN][31])/PICO2FEMTO));
					   getDCInterface()->m_dlog->DLogTestMessage(1, buf);
                        }

			if(CheckState() == keCMD_STOP) throw keTR_ABORTED;

		}
		/*only got 31 gates, bestfit wants 32 values? */
		curPNcalData.m_Delays[(CHN)*TGS_PER_CHAN].m_nanoData[31] = ::nano[CHN][31] = ::nano[CHN][30] ;

#ifdef VER_CAL_BEST_FIT_OUTPUT
		chnIndx = CHN ;
#endif
		pDPIN96->bestFit32(::nano[CHN], pico32[CHN], curTGcalData.Hw_data, 1.0 );/*bestfit wants fempto sec*/

		for (j=0; j<VERNIER_STEPS; j++) {
			EXP = j * TLSB_PS + VERNIER_BASE_PS ; // TLSB_PS = 19.53125e-12
			Y	= (nano_dly(CHN, ((curTGcalData.Hw_data[j])>>PICO_5_BITS)&0x1F) + pico_dly(CHN, (curTGcalData.Hw_data[j])&0x1F)) / PICO2FEMTO;
			Errs[CHN][j] = (EXP-Y);

                        bresult = ( fabs(  Errs[CHN][j] ) > TLSB_PS ) ;
			if  ( bresult==true  ) {
				/*result = keTR_FAILED ;*/ testPassed = false;
				//SetChannelResult(keTR_FAILED, CHN);
				strcpy(failString, " FAIL " );
			}
			else strcpy(failString, " PASS" );
			if ( j ) sprintf(buf,"S%d CH:%d LoLim:\t%8.2f\tact:\t%8.2f\tHiLim:\t%8.2f\t[ps] %s\n", iSlot, CHN,
					static_cast<double>(EXP-(-L_VERNIER_LIMIT_PS)),
					static_cast<double>(Y),
					static_cast<double>(EXP+H_VERNIER_LIMIT_PS) ,
					failString );
			if ( j ) getDCInterface()->m_dlog->DLog(getDCInterface()->m_dlog->getTestID(), "DTS Vernier Cal", static_cast<double>(Y * 1e-12), static_cast<double>((EXP-(-L_VERNIER_LIMIT_PS))* 1e-12), static_cast<double>((EXP+H_VERNIER_LIMIT_PS)* 1e-12), U_ps, "", DiagSupportLib::GetSlotNumber(), CHN);

				bool reset_pushed = DiagSupportLib::DiagUserReset();
				if (reset_pushed) {
					string str = static_cast<string>(DiagSupportLib::GetExternalName());
					str += " Interrupted by User\n";
					getDCInterface()->m_dlog->DLogTestMessage(1, str.c_str());

				}
		}
		curPNcalData.m_valid[(CHN)*TGS_PER_CHAN] = valid ;

                //Duplication for rest of 7 edges
		for(int n=1; n<TGS_PER_CHAN; n++)
                {
                   curPNcalData.m_Delays[(CHN)*TGS_PER_CHAN+n] = curPNcalData.m_Delays[(CHN)*TGS_PER_CHAN] ;
		   curPNcalData.m_valid[(CHN)*TGS_PER_CHAN+n] = curPNcalData.m_valid[(CHN)*TGS_PER_CHAN];
                }

                LoadCalToHW(chan, drv_exp, edge, valid); // for first drive edge

		if (valid == true ) {
			//foundOneValid = true ;
			if ( chValid == -1 ) chValid = chan % N_BOARD_CHNL ;
		}
		//push even though it may be un'cale'ed as of yet, validation will put approx values in
		curTGcalData.ch = chan ; curTGcalData.edge = edge ; curTGcalData.drv_exp = drv_exp ;curTGcalData.valid = valid ;
		CalDataBuffer.push_back(curTGcalData);
		//so far we calibrated T1drv only, we'll duplicate this data for all other 7 edges.
		curTGcalData.edge = T2 ;
                LoadCalToHW(chan, drv_exp, curTGcalData.edge, valid);
		CalDataBuffer.push_back(curTGcalData);
		curTGcalData.edge = T3 ;
                LoadCalToHW(chan, drv_exp, curTGcalData.edge, valid);
		CalDataBuffer.push_back(curTGcalData);
		curTGcalData.edge = T4 ;
                LoadCalToHW(chan, drv_exp, curTGcalData.edge, valid);
		CalDataBuffer.push_back(curTGcalData);
		curTGcalData.drv_exp = EXP_SIDE ;
		curTGcalData.edge = T1 ;
                LoadCalToHW(chan, curTGcalData.drv_exp, curTGcalData.edge, valid);
		CalDataBuffer.push_back(curTGcalData);
		curTGcalData.edge = T2 ;
                LoadCalToHW(chan, curTGcalData.drv_exp, curTGcalData.edge, valid);
		CalDataBuffer.push_back(curTGcalData);
		curTGcalData.edge = T3 ;
                LoadCalToHW(chan, curTGcalData.drv_exp, curTGcalData.edge, valid);
		CalDataBuffer.push_back(curTGcalData);
		curTGcalData.edge = T4 ;
                LoadCalToHW(chan, curTGcalData.drv_exp, curTGcalData.edge, valid);
		CalDataBuffer.push_back(curTGcalData);

                // Fill in vernier cal data for Utility channel with channel 24, physically close by to utility channels
		if((chan % N_BOARD_CHNL) == 24) {
                   U32 uch0 = pDPIN96->getVPM()->getUtil_DiagMapOffset();
		   for ( int k =0; k<4; k++) {
                      LoadCalToHW(uch0+k, drv_exp, curTGcalData.edge, valid);
                      curTGcalData.ch = uch0 + k;
		      curTGcalData.drv_exp = DRV_SIDE ;
		      curTGcalData.edge = T1;
                      LoadCalToHW(uch0+k, curTGcalData.drv_exp, curTGcalData.edge, valid);
		      CalDataBuffer.push_back(curTGcalData);
		      curTGcalData.edge = T2;
                      LoadCalToHW(uch0+k, curTGcalData.drv_exp, curTGcalData.edge, valid);
		      CalDataBuffer.push_back(curTGcalData);
		      curTGcalData.edge = T3;
                      LoadCalToHW(uch0+k, curTGcalData.drv_exp, curTGcalData.edge, valid);
		      CalDataBuffer.push_back(curTGcalData);
		      curTGcalData.edge = T4;
                      LoadCalToHW(uch0+k, curTGcalData.drv_exp, curTGcalData.edge, valid);
		      CalDataBuffer.push_back(curTGcalData);

		      curTGcalData.drv_exp = EXP_SIDE ;
		      curTGcalData.edge = T1;
                      LoadCalToHW(uch0+k, curTGcalData.drv_exp, curTGcalData.edge, valid);
		      CalDataBuffer.push_back(curTGcalData);
		      curTGcalData.edge = T2;
                      LoadCalToHW(uch0+k, curTGcalData.drv_exp, curTGcalData.edge, valid);
		      CalDataBuffer.push_back(curTGcalData);
		      curTGcalData.edge = T3;
                      LoadCalToHW(uch0+k, curTGcalData.drv_exp, curTGcalData.edge, valid);
		      CalDataBuffer.push_back(curTGcalData);
		      curTGcalData.edge = T4;
                      LoadCalToHW(uch0+k, curTGcalData.drv_exp, curTGcalData.edge, valid);
		      CalDataBuffer.push_back(curTGcalData);
                   }
		}
		//SetChannelResult(result, CHN);
next_chan: ;

	}

        // Write Pico & Nano delay to EEPROM
	nvm->setVernPicoNanoCalData ( curPNcalData );
	nvm->setAcCalibratedState ( true );
	nvm->saveAcCalibrationData();

	double cpk = Cpk(sizeof(Errs)/sizeof(double),
			(double*)Errs,
			TLSB_PS , -TLSB_PS) ;
	//sout << "Cpk of BestFit errors\t"  <<  cpk << endl ;
	//getDCInterface()->LogMessage(1,sout);
	if ( g_tester_mapped ) pDts->dtsClose();
        return testPassed ;
}

teDiagResult
CSCDtsVernierCal::Test()
{
	DibuPowerSupplyVector PsVec ;
	PsVec.push_back ( DibuPowerSupplyP12V );
	bool testPassed = true;
    try {
	    initForAlltestRuns();
	    CalDataBuffer.clear();
	    //this call will actually duplicate vernier cal values from T1 to all other
	    //7 edges/TGs
	    testPassed = DtsVernierCal(cd_vplist, T1, DRV_SIDE, TRUE, 0); // run Vernier Calibration
	    //write_ver_file_xml();
            writeToEeprom(); //direct store into EEPROM, xml file is for later reference only

    } catch ( Diag::MaxFailAbortTestException e ) {
	;
    } catch ( Diag::AbortTestException e ) {
	cleanup ( );
	return keCalDiagAborted;
    }
    // if ( pDibu != NULL ) {
	//     pDibu->turnOffSupply(PsVec);
	//     delete pDibu ;
    // }
    releaseDibuCbits();
    cleanup ( );
   /* m_strStrm << endl << " CSCDtsVernierCal "
	      << ( testPassed ? " Passed " : " Failed " )
	      << endl;
    m_displayUtil->logOutPut ( m_strStrm );*/
    return testPassed ? keCalDiagPass : keCalDiagFail;
}

int CSCDtsVernierCal::runTask()
{
   ::teDiagResult result(keCalDiagPass);
   std::vector<int> vSlot;

   // Get Slot of the board being tested
   DiagSupportLib::GetTargetLocation(vSlot);
   UpdateCharParams();
   if(vSlot.size() < 1)
   {
       // React on missing slot information (theoretically, this cannot happen)
       m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
       m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
       return keTR_ABORTED;
   }

   m_dlog->useRegistry(localRegistry);
   const char* taskName = "Vernier";
   m_dlog->DLogTestTitle(taskName);

   // TODO: this onliy visits the first slot. Need to iterate over all
   // user-selected slots.
   iSlot = vSlot[0];
   DiagSupportLib::SetSlotNumber(iSlot);

   setDCInterface(this) ;
   try {
      // gets a board handle for slot:mod and hooks up thr RT library
      Dpin96_init(iSlot, 0);
      pDts = new CSCDts(pRT) ;
      result = Test();
      Diag_cleanup();
      delete pDts ;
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

void CSCDtsVernierCal::registerTask()
{
}

