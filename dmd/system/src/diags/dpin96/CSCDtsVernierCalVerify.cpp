/**********************************************************************
 * Module:	CSCDtsVernierCalVerify.cpp
 *
 * Author:	Ovi Chitayat
 *		Copyright 2007, Credence Systems Corporation
 *
 * Purpose:	This Module contains vernier calibration verification/characterization
 *		not to be confused with vernier characterization which quantifies
 *		delays asscociated with vernier various taps.
 *
 * Notes:	This code was largely brought over from Kalos.
 **********************************************************************/

#include <iostream>
#include <math.h>


#include "UtilImpl.h"
#include <string>
#define SPE_CONTROLLER_REV2
#include "cd_pg.h"
#include "CSCAbortTestException.h"
#include "map"
#include "CSCDtsVernierCalVerify.h"

//<SPR_128261>
// added this undef for resolving redifinition conflict error: "H" redefined
// /vobs/source/include/user/UnitModifier.h:76:1:
// /vobs/dmd/system/include/services/CSCRT_DPIN96TimingGeneratorRT.h:62:1
#ifdef H
  #undef H
#endif
#include "TestIDRegistry_chk.h"

using namespace csc;
using namespace std;
using namespace CSC::Diag;
using namespace dpin96 ;
using namespace csc_rt ;
using namespace CSC::Services ;
using namespace CSC::Services::Dibu ;
//Unomment the following line id DTS is present
#define DTS_IS_PRESENT
#define CHN ((chan==RT_VP_UTIL_0)?N_OMNI_CHNL:((chan==RT_VP_UTIL_1)?(N_OMNI_CHNL+1):chan))
#define RtTgGetE2ERegDrv(T) ((T==T1)?R_TG_A_DRV_CAL:(T==T2)?R_TG_B_DRV_CAL:((T==T3)?R_TG_C_DRV_CAL:((T==T4)?R_TG_D_DRV_CAL:R_SYS_DUMMY)))
#define RtTgGetE2ERegExp(T) ((T==T1)?R_TG_A_EXP_CAL:(T==T2)?R_TG_B_EXP_CAL:((T==T3)?R_TG_C_EXP_CAL:((T==T4)?R_TG_D_EXP_CAL:R_SYS_DUMMY)))
#define RtTgGetE2EReg(DRV,T) ((DRV==DRVSIDE)?RtTgGetE2ERegDrv(T):RtTgGetE2ERegExp(T))
#define MEASURE(x) switch ( pDts->dts_start_measure_stop(x, dtsMeasureData, 10000 ) ) { \
        case 0 : \
                tmp+=dtsMeasureData.average ; break ; \
        default : \
			switch (GetAnswer("Cable connected? Yes-repeat chan, No-abort, Cancel-skip to next chan", keDlgType_YESNOCANCEL,keDC_CANCEL)){\
                case keDC_YES : goto repeat_chan; break; \
				case keDC_NO  : return false ; break; \
                default : case keDC_CANCEL : \
				/*SetChannelResult(keTR_FAILED, chan%n_board_chnl); */\
				strcpy(failString, "\tFAIL "); \
				ret = false ; \
				goto next_chan ; break ; \
                }\
                break;\
        };

#define DIR (dir==DRVSIDE)?"D":"E"

CSCDtsVernierCalVerify::CSCDtsVernierCalVerify()
{
	setDCInterface(this);
}
CSCDtsVernierCalVerify::~CSCDtsVernierCalVerify()
{

}
void CSCDtsVernierCalVerify::Diag_cleanup()
{

}

void
CSCDtsVernierCalVerify::UpdateCharParams()
{
	int flag = 0 ;
	bool status ;
    CSCDynamicFormatLogic::UpdateCharParams();
	status = DiagSupportLib::GetCharParameter("IgnoreDriveSide", flag);
	if (status == true ) bSkipDrvSide = (flag)?true:false;
	status = DiagSupportLib::GetCharParameter("IgnoreExpectSide", flag);


	if (status == true ) bSkipExpSide = (flag)?true:false;
	status = DiagSupportLib::GetCharParameter("SkipT1", flag);


	if (status == true ) bSkipT1 = (flag)?true:false;
	status = DiagSupportLib::GetCharParameter("SkipT2", flag);

	if (status == true ) bSkipT2 = (flag)?true:false;
	status = DiagSupportLib::GetCharParameter("SkipT3", flag);


	if (status == true ) bSkipT3 = (flag)?true:false;
	status = DiagSupportLib::GetCharParameter("SkipT4", flag);



	if (status == true ) bSkipT4 = (flag)?true:false;
	flag = -1 ; status = DiagSupportLib::GetCharParameter("RunOnlyThisChannel", flag);



	if (status == true ) iThisChanOnly = (flag==-1)?-1:flag;
	RunOldMethod = false ;
	flag = 1 ; status = DiagSupportLib::GetCharParameter("RunOldMethod", flag);




	if ( status == true ) { RunOldMethod = (flag==0)?false:true; }

    status = DiagSupportLib::GetCharParameter("UseSmcChannelList", flag);
	bUseList = status && (flag!=0);

    const char* str = 0;
    status = DiagSupportLib::GetCharParameter("path", str);


    if ( status == true ) dumpfile_path = str;
	bUseDumpfile = status;

    status = DiagSupportLib::GetCharParameter("DtsDev", str);


    if ( status == true ) m_DtsDev = str;
    m_UseDtsDev = status;

    status = DiagSupportLib::GetCharParameter("UseSmcChannelList", flag);
    if (status == true ) m_SmcChannelList = flag;
    m_UseSmcChannelList = status;
}


int
CSCDtsVernierCalVerify::chanIdx(int in)
{
	if ( in < RT_VP_UTIL_0 ) return ( in % n_board_chnl ) ;
	switch ( in ) {
		default:
		case RT_VP_UTIL_0 :
			return 2*N_OMNI_CHNL ;
			break;
		case RT_VP_UTIL_1 :
			return 2*N_OMNI_CHNL + 1 ;
			break;
		case RT_VP_UTIL_2 :
			return 2*N_OMNI_CHNL + 2 ;
			break;
		case RT_VP_UTIL_3 :
			return 2*N_OMNI_CHNL + 3 ;
			break;
	}
}
void
CSCDtsVernierCalVerify::dts_rwCvrnPallette(int chan, RtTgEdge edge, CdCalDir dir, U32* pallette , int read )
{
	RtAddress reg ;
	switch ( edge ) {
		default:
			my_printf("error in %s::dts_rwCvrnPallette***********\n", __FILE__ );
		case T1 :
			reg = ( dir == DRVSIDE )  ? R_TG_A_DRV_VRN_CAL_RAM : R_TG_A_EXP_VRN_CAL_RAM ;
			break;
		case T2 :
			reg = ( dir == DRVSIDE )  ? R_TG_B_DRV_VRN_CAL_RAM : R_TG_B_EXP_VRN_CAL_RAM ;
			break;
		case T3 :
			reg = ( dir == DRVSIDE )  ? R_TG_C_DRV_VRN_CAL_RAM : R_TG_C_EXP_VRN_CAL_RAM ;
			break;
		case T4 :
			reg = ( dir == DRVSIDE )  ? R_TG_D_DRV_VRN_CAL_RAM : R_TG_D_EXP_VRN_CAL_RAM ;
			break;

	}
	pRT->w_rt_vp_set_vp(chan);
	if ( read )
		pRT->w_K2burstread( ( ( chan % N_BOARD_CHNL ) < N_OMNI_CHNL ) ? OMNI0 : OMNI1 , reg, 0, S_TG_A_DRV_VRN_CAL_RAM, pallette );
	else
		pRT->w_K2burstwrite( ( ( chan % N_BOARD_CHNL ) < N_OMNI_CHNL ) ? OMNI0 : OMNI1, reg, 0, S_TG_A_DRV_VRN_CAL_RAM, pallette );
	pRT->w_rt_vp_set_vp(RT_VP_NULL);
}

int
CSCDtsVernierCalVerify::getNumOfChans(char* fl, U32* vp)
{
	int chans ;
	char* tok ;
	char* loc ;
	loc = NULL ;
	tok = strtok_r(fl,"\t\n ", &loc );
	chans=1;
	while ( ( tok = strtok_r(NULL, "\t\n ", &loc )  ) !=  NULL ) {
		if ( sscanf(tok, "%u", &vp[chans] ) != 1 ) break ;//32_to_64_porting
		chans++ ;
	}
	vp[0] = chans-1 ;
	return vp[0] ;
}


static double maxs[2*N_OMNI_CHNL+4] ;
static double avrs[2*N_OMNI_CHNL+4] ;
static double rngs[2*N_OMNI_CHNL+4] ;
static double sigmas[2*N_OMNI_CHNL+4] ;
static double mins[2*N_OMNI_CHNL+4] ;
static char CvrnData[6*2048];
static const char* Fname[] = {
		"DtsVrnT1",
		"DtsVrnT2",
		"DtsVrnT3",
		"DtsVrnT4"
};
static double Buffer[2][4][4][2*N_OMNI_CHNL+4][CVRN_STEPS] ;/*[drv/cmp][dts-stat][edge][chan][step] */
static double errors[CVRN_STEPS] ;
static int Jitter[2][2*N_OMNI_CHNL+4][CVRN_STEPS];
double DtsPer = DTS_PER ;
static double base[2*N_OMNI_CHNL+5] ;
static U32 pallette[2][2*N_OMNI_CHNL+5][CVRN_STEPS] ;
static double errors1[CVRN_STEPS] ;
static U32 offlinePallette[2][4][2*N_OMNI_CHNL+4][S_TG_A_DRV_VRN_CAL_RAM] ;
static double /* x[S_TG_A_DRV_VRN_CAL_RAM], y[S_TG_A_DRV_VRN_CAL_RAM], */Errs[N_OMNI_CHNL+2][S_TG_A_DRV_VRN_CAL_RAM] ;
static U32 lvp[2*N_OMNI_CHNL+4] ;
static char fline[2000] ;
static int delays[2][2*N_OMNI_CHNL+4][37] ;
static int default_delays[] = {
	//picos
	9999,   21000,  44999,  81000, 160999,
	//nanos
	123000, 121999, 123000,
	124999, 123000, 120000, 121999,
	123000, 125999, 123000, 124000,
	124000, 123999, 125000, 123000,
	123999, 122000, 124999, 125999,
	124000, 121999, 120000, 123000,
	120999, 120000, 121999, 120000,
	123999, 121000, 123000, 125999,
	125999
};


static const char* dly_fnames[] = {
	"/tmp/.caldata/dtsVerCalT1D_delays.txt",
	"/tmp/.caldata/dtsVerCalT2D_delays.txt",
	"/tmp/.caldata/dtsVerCalT3D_delays.txt",
	"/tmp/.caldata/dtsVerCalT4D_delays.txt",
	"/tmp/.caldata/dtsVerCalT1E_delays.txt",
	"/tmp/.caldata/dtsVerCalT2E_delays.txt",
	"/tmp/.caldata/dtsVerCalT3E_delays.txt",
	"/tmp/.caldata/dtsVerCalT4E_delays.txt"
};

void
CSCDtsVernierCalVerify::loadDelays(int files, U32* lvp, char* fl, int dly_tap)
{
	int i, chans, chan;
	char* tok ;
	char* loc ;
	double tmp ;

	CdCalDir dir;
	//RtTgEdge edge ;

	dir = ( CdCalDir ) (files/4) ;
	//edge = (RtTgEdge)(files%4);
	loc = NULL ;
	tok = strtok_r(fl,"\t\n ", &loc ); //ignore delay tap name string
	chans = lvp[0] ;
	for ( i = 0 ; i < chans ; i++ ) {
		tok = strtok_r(NULL, "\t\n ", &loc ) ;
		if ( tok == NULL ) break ;
		chan = lvp[i+1] ;
		sscanf(tok, "%lg", &tmp );
		delays[dir][chanIdx(chan)][dly_tap] = (int)( tmp * 1000 ) ; //store in femto secs
	}
}
int
CSCDtsVernierCalVerify::chanInVp(U32 chan, U32* vp)
{
	int i, chans ;
	for ( i = 0, chans=vp[0] ; i < chans ; i++ )
		if ( chan == vp[i+1] ) return 1 ;
	return 0 ;
}
void
CSCDtsVernierCalVerify::fillInDelays(U32* vp, std::shared_ptr<U32> users_vp, CdCalDir dir)
{
	//extends last gate's delay value to uninitialized taps and
	//copies default delays to channels in the vp list that have
	//no data from file
	int i, chan, chans, fillval, tap ;
	for ( i = 0, chans=vp[0]; i < chans ; i++ ) {
		chan = chanIdx(vp[i+1]);
		for ( tap = 5 ; tap < 37 ; tap++ ) if ( delays[dir][chan][tap] == 0 ) break ;
		for ( fillval = delays[dir][chan][tap-1] ; tap < 37 ; tap++ ) delays[dir][chan][tap] = fillval ;
	}
	for ( i = 0, chans=users_vp.get()[0] ; i < chans ; i++ ) {
		chan = users_vp.get()[i+1] ;
		if ( chanInVp(chan, vp) ) continue ;
		for ( tap = 0 ; tap < 37 ; tap++ )
			delays[dir][chanIdx(chan)][tap] = default_delays[tap] ;
	}
}
void
CSCDtsVernierCalVerify::bestFit(int nano_v[], int pico_v[], U32 cvrn[], int chn)
{
int i, j, vv, dva, xx, nano, n, x, jj=0, exp, min_dva, pico, chan;
static int pico_dly[32], nano_dly[32], v[1024];
	chan = chn ;
	for (pico=0; pico<32; pico++) {
        pico_dly[pico] = 0;
        for (i=0; i < 5; i++) {
            if (pico & (1<<i))    pico_dly[pico] += pico_v[i];
        }
    }
   nano_dly[0] = 0;
    for (nano=1; nano<32; nano++) {
        nano_dly[nano] = nano_dly[nano-1] + nano_v[nano-1]; //!!!
    }
    for (nano=0; nano<32; nano++) {
        for (pico=0; pico<32; pico++) {
            v[((nano<<5)& 0x3E0) | pico] = nano_dly[nano] + pico_dly[pico];
        }
    }
    cvrn[0] = 0; Errs[CHN][0] = 0 ;
    for (n=1, xx=1; n<S_TG_A_DRV_VRN_CAL_RAM; n++) {
        exp = (int) (n*19531.25+0.5);
        x = xx;
        for (j=x+95, min_dva=1000000; j>=x; j--) {
            vv = v[j];
            dva = abs(exp - vv);
            if (min_dva > dva)
                { min_dva = dva; jj = j; }
            if (vv > exp)
                xx = j;
        }
		Errs[CHN][n] = min_dva ;
		cvrn[n] = jj;
    }
}
void
CSCDtsVernierCalVerify::applyBestfit(std::shared_ptr<U32> vp, int edgeIdx)
{
	int i, chan, chans ;
	RtTgEdge edge ;
	CdCalDir dir ;
	dir = ( CdCalDir ) (edgeIdx/4) ;
	edge = (RtTgEdge)(edgeIdx%4);
	for ( i = 0 , chans = vp.get()[0] ; i < chans ; i++ ) {
		chan = chanIdx(vp.get()[i+1]) ;
		bestFit(&delays[dir][chan][5], &delays[dir][chan][0], &offlinePallette[dir][edge][chan][0], chan);
	}
}
void
CSCDtsVernierCalVerify::getOfflinePallette(RtTgEdge edge, CdCalDir dir, std::shared_ptr<U32> users_vp)
{
	FILE* fp ;
	int fnameIdx, /*chans,*/ dly_tap ;

	if ( bSkipDrvSide && dir==DRVSIDE )  return  ;
	if ( bSkipExpSide && dir==EXPSIDE ) return ;
	fnameIdx = (dir==DRVSIDE)?0:4;
	fnameIdx += (int)edge ;
	memset(delays[dir], 0, sizeof(delays)/2);
	fp = fopen(dly_fnames[fnameIdx], "r");
	do fgets(fline,sizeof(fline),fp);
	while ( strncmp(fline,"STEP",4) ) ;
	//chans = getNumOfChans(fline, lvp);
	fgets(fline,sizeof(fline),fp); //ignore REF line
	dly_tap = 0 ;
	do {
		fgets(fline,sizeof(fline),fp);
		if ( feof(fp) ) break ;
		loadDelays(fnameIdx, lvp, fline, dly_tap );
		dly_tap++ ;
		if ( dly_tap == 37 ) break ;
	} while ( ! feof(fp) ) ;
	fclose(fp);
	fillInDelays(lvp, users_vp, (fnameIdx/4==0)?DRVSIDE:EXPSIDE );
	applyBestfit(users_vp, fnameIdx);
}

void
CSCDtsVernierCalVerify::dts_pattern()
{
	pRT->w_rt_asm_init(TRUE);
	pRT->w_rt_asm_uram("    eset=0");
	pRT->w_rt_asm_uram("    eset=0");
	pRT->w_rt_asm_uram("L1: eset=0");
	pRT->w_rt_asm_uram("    eset=1 goto L1");
	pRT->w_rt_asm_uram("    eset=0 stop");
	if (pRT->w_rt_asm_load(ALL_OMNI,0)==-1)
		my_printf("%s::dts_pattern: asm_load error\n",__FILE__);
	return;

}

void
CSCDtsVernierCalVerify::clr_cal_ram()
{
	RtAddress cal_ram_addr[] =
		{R_TG_CAL_RAM0,R_TG_CAL_RAM1,R_TG_CAL_RAM2,R_TG_CAL_RAM3};
	U32 i , p[S_TG_CAL_RAM0] = {0} ;
	pRT->w_rt_vp_set_vp(RT_VP_SYS_CH);
	for ( i = 0 ; i < 4 ; i++ )
		pRT->w_K2burstwrite(ALL_OMNI,cal_ram_addr[i], 0, S_TG_CAL_RAM0, p);
}
void
CSCDtsVernierCalVerify::clr_cal_reg()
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
CSCDtsVernierCalVerify::dtsInitPW(int samples, double threshold)
{
	char buf1[500] ;
	DTS_STATUS status ;
	pRT->w_rt_pg_stop() ;
	if ( m_UseDtsDev == false ) pDts->dtsInit("DEV0");
	else {
		strcpy(buf1, m_DtsDev.c_str());
		pDts->dtsInit(buf1);
	}
	status =  pDts->dts_setup(PWP, samples,DTS_THRESHOLD,DTS_THRESHOLD) ;
	return status ;

}

void
CSCDtsVernierCalVerify::dts_vernier_in_use(U32 vp, CdCalDir dir)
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

void
CSCDtsVernierCalVerify::common_init(CdCalDir dir)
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
		if ( dtsInitPW( 256, DTS_THRESHOLD )  )return ;
		dts_vernier_in_use(RT_VP_SYS_CH, dir);
	}
}


void
CSCDtsVernierCalVerify::dts_pw_tim_fmt(RtTgEdge edge, U32 chan)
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

const RtAddress vernierReg[2][4] = {
	{R_TG_A_DRV_VRN_CAL_RAM, R_TG_B_DRV_VRN_CAL_RAM, R_TG_C_DRV_VRN_CAL_RAM, R_TG_D_DRV_VRN_CAL_RAM},
	{R_TG_A_EXP_VRN_CAL_RAM, R_TG_B_EXP_VRN_CAL_RAM, R_TG_C_EXP_VRN_CAL_RAM, R_TG_D_EXP_VRN_CAL_RAM}
};
void
CSCDtsVernierCalVerify::dts_loadCvrnVal(int chan, int val, RtTgEdge edge, CdCalDir dir)
{
	pRT->w_rt_vp_set_vp(chan);
	pRT->w_K2write(( (chan % N_BOARD_CHNL) < N_OMNI_CHNL )? OMNI0 : OMNI1, vernierReg[dir][edge], val ) ;
	pRT->w_rt_vp_set_vp(RT_VP_NULL);
}

void
CSCDtsVernierCalVerify::levelsAllCh()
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
void
CSCDtsVernierCalVerify::getOfflineDelay ( struct dtsMeasurements* dtsMeasureData , U32 val, int chan, CdCalDir dir )
{
	double tmp ;
	int i, gates, chnIdx ;
	chnIdx = chanIdx(chan);
	tmp = 0 ;
	if ( val & 0x1 ) tmp = delays[dir][chnIdx][0] ;
	if ( val & 0x2 ) tmp += delays[dir][chnIdx][1] ;
	if ( val & 0x4 ) tmp += delays[dir][chnIdx][2] ;
	if ( val & 0x8 ) tmp += delays[dir][chnIdx][3] ;
	if ( val & 0x10 ) tmp += delays[dir][chnIdx][4] ;
	gates = (val>>5)&0x1f ;
	for ( i = 0 ; i < gates ; i++ )
		tmp+=delays[dir][chnIdx][i+5] ;

	dtsMeasureData->average = DtsPer - tmp * 1e-15 ;
	dtsMeasureData->jitter = 5e-12 ;
}

bool
CSCDtsVernierCalVerify::dtsCvrnData(RtTgEdge edge, CdCalDir dir, CSCRelayBoard &Rbd)
{
	double sample, midChan, minChan, maxChan, diff, tmp;
	int i, j, step(0), cvrnTestPts, val, chan, chans, chans_done;
	struct dtsMeasurements dtsMeasureData ;
	string str ;
	char buf[1000] ;
	teTaskResult result(keTR_NONE);
	bool ret = true ;
	char failString[100] ;
	CSCUtilImpl clk;
	//unsigned long long ticks ;
	stringstream os;
	clk.calibrateWait();
	//ticks = clk.getNanoSecTime() ;
	std::shared_ptr<U32> vplist = cd_vplist;
	pRT->w_rt_vp_set_vp(RT_VP_SYS_CH);
	dlg_ptest_init(0.0,0.0, PTST_PREC3 | PTST_UNIT_ns ) ;
	cvrnTestPts = CVRN_STEPS ;
	if ( m_UseSmcChannelList )
		if ( m_SmcChannelList ) {
			iThisChanOnly = -1 ;
			updateChannelList( vplist.get()) ;
		}
	chans = vplist.get()[0] ;
	if ( g_tester_mapped ) { //read in content of vernier cal ram for current edge
		if ( iThisChanOnly == -1 ) {
			for ( i = 0 ; i < chans ; i++ ){
				chan = vplist.get()[i+1] ;
				dts_rwCvrnPallette(chan, edge, dir, pallette[dir][chanIdx(chan)] , 1);
			}
		}
		else
			dts_rwCvrnPallette(iThisChanOnly, edge, dir, pallette[dir][chanIdx(iThisChanOnly)] , 1);
	}
	else{	//create simulation data for offline vernier.
		getOfflinePallette(edge, dir, vplist) ;
		for ( i = 0 ; i < chans ; i++ ){
			chan = vplist.get()[i+1] ;
			memcpy(pallette[dir][chanIdx(chan)], offlinePallette[dir][edge][chanIdx(chan)],
				sizeof(U32)*S_TG_A_DRV_VRN_CAL_RAM );
		}
	}
	for ( i = 0 ; i < CVRN_STEPS ; i++ ) errors1[i] = i ;
	common_init(dir);
 	if ( g_tester_mapped ) {
			levelsAllCh();
            pDts->dts_setMode(PWP, DTS_THRESHOLD, DTS_THRESHOLD, 2);
            // pDts->dtsTalk(":SYST:MAC/PW+/2/AUT/STAR/50 50") ;
            // sprintf(buf,":CHANSTAR:LEV+%g",DTS_THRESHOLD);
            // pDts->dtsTalk ( buf);
            // sprintf(buf,":CHANSTOP:LEV+%g",DTS_THRESHOLD);
            // pDts->dtsTalk ( buf);
  	}
	memset(base, 0, sizeof(base));

        int tid = edge * 1000;
        char tname[40];

        if(dir)
            tid += 5000;
        sprintf (tname, "%s\t\tT%d", dir ? "EXP" : "DRV", edge + 1);
	//sprintf(buf, "Vernier Errors LoLim=\t%g\t[ps]\tHiLim=\t%g\t[ps]\n", L_VERNIER_LIMIT_PS, H_VERNIER_LIMIT_PS );
	//LogMessage(buf, keDCLOG_ALL);
	for ( i = 0, tmp = 0.0, chans_done = 0 ; i < chans ; i++, tmp = 0.0, chans_done++ ){
		result = keTR_PASSED ;
		chan = vplist.get()[i+1] ;
repeat_chan:
		minChan = 999.0e20 ;
		maxChan = -999.0e20 ;
		if ( iThisChanOnly != -1 && iThisChanOnly != (chan % n_board_chnl) ) continue ;
		if ( relayLBpresent == true )
			Rbd.connectVernierCal(chan);
		else {
			str = "    Connect to channel " ;
			sprintf(buf, "%d on slot %d    ", chan % n_board_chnl, DiagSupportLib::GetSlotNumber() );
			str+= buf ;
			if ( GetAnswer(str.c_str(),keDlgType_OKCANCEL, keDC_OK) == keDC_CANCEL ) break ;
		}
		if ( g_tester_mapped ) {
			dts_pw_tim_fmt(edge, chan);
			dts_loadCvrnVal(chan, pallette[dir][chanIdx(chan)][0], edge, dir);
			tmp = 0 ;
#ifdef DTS_IS_PRESENT
                        sprintf (buf, "Tap Zero Pulse Width\t\t\t%s ", tname);
                        for (int j = 0; j < 6; ++j)
                        {
                            MEASURE(PWP);
                            GenericDlog::DLog
                                (tid, DiagSupportLib::GetSlotNumber(), chanIdx(chan),
                                 dtsMeasureData.average, 80e-9, 70e-9, 90e-9,
                                 DLOG_SCALE_AUTO, DLOG_UNIT_SEC, buf, 4);
                        }
#endif //DTS_IS_PRESENT
			dtsMeasureData.average = tmp / 6 ;
		}
		else getOfflineDelay ( & dtsMeasureData, 0, chan, dir ) ;
		Jitter[dir][chanIdx(chan)][0] = (int)(dtsMeasureData.jitter * 1e15) ;
		base[chanIdx(chan)] = dtsMeasureData.average ;
		errors[0]=0 ;
		if(CheckState() == keCMD_STOP) throw keTR_ABORTED;
		for ( j = 1; j < cvrnTestPts ; j++ ){
			strcpy(failString, "\tPASS ");
			val = pallette[dir][chanIdx(chan)][j] ;
			if ( g_tester_mapped ) {
				dts_loadCvrnVal(chan, val, edge, dir);
#ifdef DTS_IS_PRESENT
				MEASURE(PWP) ;
#endif //DTS_IS_PRESENT
			}
			else
                            getOfflineDelay ( & dtsMeasureData, val, chan, dir ) ;
			Jitter[dir][chanIdx(chan)][j] = (int)(dtsMeasureData.jitter * 1e15) ;
			sample = ( base[chanIdx(chan)] - dtsMeasureData.average ) ; //sample in secs
                        sprintf (buf, "Delta: Tap %d \t\t\t%s",j,  tname);
                        GenericDlog::DLog
                            (tid + 200 + j, DiagSupportLib::GetSlotNumber(), chanIdx(chan), sample,
                             j * RtActivePeriod::Instance()->getActivePeriodLSB(), j * RtActivePeriod::Instance()->getActivePeriodLSB() - 120e-12, j * RtActivePeriod::Instance()->getActivePeriodLSB() + 120e-12,
                             DLOG_SCALE_NANO, DLOG_UNIT_SEC, buf, 4);
			Buffer[dir][DTSAVR][edge][chanIdx(chan)][j] = 1e12*sample ; //Buffer in ps
			diff = sample - j * RtActivePeriod::Instance()->getActivePeriodLSB() ;
			errors[j]=diff  * 1e12;
			if ( diff > maxChan ) maxChan = diff ;
			if ( diff < minChan ) minChan = diff ;
 		//	sprintf(buf, "S%d\tchan=\t%d\t%s\tT%d\tdif=\t%5.3f\t[ps]\n",
			//	iSlot, chan%n_board_chnl, (dir==0)?"DRV":"EXP", edge + 1, diff);
			//LogMessage(buf, keDCLOG_PASS );
			if(CheckState() == keCMD_STOP) throw keTR_ABORTED;
		}
		midChan = ( minChan + maxChan ) / 2.0 ;
		for ( j = 0 ; j < cvrnTestPts ; j++ )
                    {
                    sprintf (buf, "Error: Tap %d\t%6.3f\tnSec\t%s", j, j * RtActivePeriod::Instance()->getActivePeriodLSB() * 1e9, tname);
                    if (GenericDlog::DLog
                        (tid + 400 + j, DiagSupportLib::GetSlotNumber(), chanIdx(chan),
                         errors[j] * 1e-12 - midChan,
                         0, -60e-12, 60e-12, DLOG_SCALE_AUTO, DLOG_UNIT_SEC, buf, 1)
                        )
			{ ret = false ; result = keTR_FAILED ; step = j ; }
                }
		if ( result == keTR_FAILED )
                    sprintf(failString, " FAIL STEP %d VALUE %g", step, errors[step] );
		else
                    sprintf(failString, "%s", " PASS " );
	//	sprintf(buf, "chan\t%d\tT%d%s\tmin=\t%g\tmax=\t%g\tstdev=\t%g\t%s\n", chan%n_board_chnl, edge+1, DIR, minChan, maxChan, stdev(errors,S_TG_A_DRV_VRN_CAL_RAM), failString );
//		LogMessage(buf, ( result==keTR_FAILED  )? keDCLOG_FAIL :  keDCLOG_PASS );
// 		os << "T" << (edge+1) << ((dir==0)?"  DRV":"  EXP");
// 		m_dlog->DLog(1000 * (edge+1) +dir , os.str().c_str(), (fabs(errors[j] - midChan)) , 0* 1e-12,  45.0* 1e-12, U_s, "", DiagSupportLib::GetSlotNumber(), chan%n_board_chnl);
// 		os.str("");
//<SPR_128261>
// this two lines commented and replaced by one because there was compilation error:
// crosses initialization of ‘bool reset_pushed’
//        bool reset_pushed = DiagSupportLib::DiagUserReset();
//        if (reset_pushed)
        if (DiagSupportLib::DiagUserReset())
        {
           string str = DiagSupportLib::GetExternalName();
           str += " Interrupted by User\n";
           LogMessage( str.c_str(), keDCTRACE_ALL);

           goto next_chan ;
        }

next_chan:
		//SetChannelResult(result, chan%n_board_chnl);
		if ( g_tester_mapped ) dts_loadCvrnVal(chan, 0, edge, dir);
	}
	if ( g_tester_mapped ) pDts->dtsClose();
	dts_vernier_in_use(RT_VP_SYS_CH, DRVSIDE);
	if ( chans_done ) {
		writeFile(edge, dir, chans_done, vplist.get());
		outJit(vplist.get(), edge, dir, chans_done);
	}
	return ret ;
}

static double Cpk(int n, double SumOfSqrs, double Sum, double hLimit, double lLimit)
{
	double sigma, cpl, cph ;
	if ( n < 2 )  return 0.0 ;
	sigma = sqrt((n*SumOfSqrs-Sum*Sum)/(n*(n-1)));
	cpl = (hLimit-Sum/n)/(3*sigma); cph = (Sum/n-lLimit)/(3*sigma);
	return ( cpl > cph ) ? cph : cpl ;
}

void
CSCDtsVernierCalVerify::writeFile(RtTgEdge edge, CdCalDir dir, int chans_done, U32* vplist)
{

	FILE* fp ;
	char msg[256], buf[512], buf1[512];
	int chan, chanIndex, val, j, i, cvrnTestPts ;
	double sumAll, sumOfSqrsAll;
	double sum, sumOfSqrs, cpk, diff ;
	int n, N ;

	sprintf(buf,"/csc/proj/Diamond/PROJECTS/DPIN-Accuracy-Improvement/ToolsRawData/vernier/%s%s%s_%s_%s.txt", Fname[edge],DIR, "Cal",serialNum.c_str(), dateTimeStr().c_str());
	fp = fopen(buf, "w" );
	if ( fp == NULL ) { my_printf("could not fopen %s\n", buf); return ; }
        cvrnTestPts =  CVRN_STEPS  ;
	strcpy(CvrnData,"Vernier Calibration Accuracy\n");
	fprintf(fp, CvrnData);
	sprintf( CvrnData,"\n\n\n\n\n\nT%d%s\t",edge+1,DIR );
	strcat(CvrnData, "REF\t");
	for ( i = 0 ; i < chans_done ; i++ ){
		chan = vplist[i+1];
		if ( iThisChanOnly != -1 && iThisChanOnly != chan ) continue ;
		sprintf(msg,"CH %d\t",chan);
		strcat(CvrnData,msg);
	}
	strcat(CvrnData,"\t\t");
	for ( i = 0 ; i < chans_done ; i++ ){
		chan = vplist[i+1];
		if ( iThisChanOnly != -1 && iThisChanOnly != chan ) continue ;
		sprintf(msg,"%sER%d\t",DIR, chan);
		strcat(CvrnData,msg);
	}
	strcat(CvrnData, "\tAverage\tCpk\n");
	fprintf(fp, CvrnData);
	for ( val = 0, N=0, sumOfSqrsAll = 0.0, sumAll=0.0 ; val < cvrnTestPts ; val++ ){
		j = val ;
		sprintf(CvrnData,"step %d\t%g\t",j, j*RtActivePeriod::Instance()->getActivePeriodLSB()*1e12);
		for ( chanIndex = 0 ; chanIndex < chans_done ; chanIndex++ ){
			chan = vplist[chanIndex+1] ;
			if ( iThisChanOnly != -1 && iThisChanOnly != chan ) continue ;
			sprintf(buf1, "%20.10g\t", Buffer[dir][DTSAVR][edge][chanIdx(chan)][val] ) ;
			strcat(CvrnData, buf1);
			if ( sizeof(CvrnData) - strlen(CvrnData) < 40 ) {
				my_printf("!!!!!!! data truncated\n");
				strcat(CvrnData,"Data Truncated");
				break;
			}
		}
		strcat(CvrnData, "\t\t");
		for ( chanIndex = 0, n=1, sum=0.0, sumOfSqrs = 0.0 ; chanIndex < chans_done ; chanIndex++,n++ ){
			chan = vplist[chanIndex+1] ;
			if ( iThisChanOnly != -1 && iThisChanOnly != chan ) continue ;
			diff =  Buffer[dir][DTSAVR][edge][chanIdx(chan)][j] - j*RtActivePeriod::Instance()->getActivePeriodLSB()*1e12 ;
 			if (j==0) continue;
			sum += diff ; sumOfSqrs += ( diff * diff ) ;
			sprintf(buf1, "%20.10g\t", diff ) ;
			strcat(CvrnData, buf1);
		}
		sumOfSqrsAll += sumOfSqrs ; sumAll += sum ; N += n ;
		cpk =  Cpk(n-1, sumOfSqrs, sum, H_VERNIER_LIMIT_PS, L_VERNIER_LIMIT_PS ) ;
		sprintf(buf1, "\t%20.10g\t%20.10g\n", (n>1)?sum/n:sum, cpk ) ;
		strcat(CvrnData, buf1);
		fprintf(fp, CvrnData);
	}
	cpk = Cpk(N-1, sumOfSqrsAll, sumAll,  H_VERNIER_LIMIT_PS, L_VERNIER_LIMIT_PS ) ;
	sprintf(CvrnData, "\n Overall cpk\t%20.10g\nOverall Average\t%20.10g\n\n", cpk, (N>1)?sumAll/N:sumAll ) ;
	fprintf(fp, CvrnData);
	sprintf(buf, "Overall Cpk\t%20.10g\tAverage\t%20.10g\n" , cpk, (n>1)?sumAll/N:sumAll );
	//LogMessage(buf, keDCLOG_ALL );
	fclose(fp);
}
void
CSCDtsVernierCalVerify::outJit(U32* vp, RtTgEdge edge, CdCalDir dir, const U32 chans)
{
	FILE* Fp ;
	char buf[1024] ;
	int chan ;
	U32 i, step ;
	sprintf(buf, "/csc/proj/Diamond/PROJECTS/DPIN-Accuracy-Improvement/ToolsRawData/vernier/dtsCalCharT%d%s_%s_%s_jitter.txt", edge+1, DIR, serialNum.c_str(), dateTimeStr().c_str());
	Fp = fopen (buf,"w");
	if ( Fp == NULL ) { my_printf("in %s:outJit failed to open file\n", __FILE__); return; }
	fprintf(Fp, "DTS Vernier Cal Char. - jitter for edge T%d\n", edge+1);
	fprintf(Fp,"STEP/CHN\t");
	for ( i = 0 ; i < chans ; i++ ){
		chan = vp[i+1] ;
		if ( iThisChanOnly != -1 && iThisChanOnly != chan ) continue ;
		fprintf(Fp,"%s%d\t", DIR, chan ) ;
	}

	fprintf(Fp,"\n");

	for ( step = 0; step < CVRN_STEPS ; step++ ) {
		fprintf(Fp,"%u\t", step);//32_to_64_porting
		for ( i = 0 ; i < chans ; i++ ){
			chan = vp[i+1] ;
			if ( iThisChanOnly != -1 && iThisChanOnly != chan ) continue ;
			fprintf(Fp,"%g\t", Jitter[dir][chanIdx(chan)][step]/1000.0);
		}
		fprintf(Fp,"\n");
	}
	fclose(Fp);
}
bool CSCDtsVernierCalVerify::DtsVernierCalVerify()
{
	bool testPassed = true;
	relayLBpresent = true ;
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

	// if ( GetAnswer("Relay Load Board present?",keDlgType_YESNO, keDC_YES) == keDC_NO )
	//     relayLBpresent = false ;
	if ( !bSkipT1 ) {
		if ( !bSkipDrvSide) if ( false == dtsCvrnData(T1, DRVSIDE, Rbd) ) testPassed = false ;
		if ( !bSkipExpSide) if ( false == dtsCvrnData(T1, EXPSIDE, Rbd) ) testPassed = false ;
	}
	if ( !bSkipT2 ) {
		if ( !bSkipDrvSide) if ( false == dtsCvrnData(T2, DRVSIDE, Rbd) ) testPassed = false ;
		if ( !bSkipExpSide) if ( false == dtsCvrnData(T2, EXPSIDE, Rbd) ) testPassed = false ;
	}
	if ( !bSkipT3 ) {
		if ( !bSkipDrvSide) if ( false == dtsCvrnData(T3, DRVSIDE, Rbd) ) testPassed = false ;
		if ( !bSkipExpSide) if ( false == dtsCvrnData(T3, EXPSIDE, Rbd) ) testPassed = false ;
	}
	if ( !bSkipT4 ) {
		if ( !bSkipDrvSide) if ( false == dtsCvrnData(T4, DRVSIDE, Rbd) ) testPassed = false ;
		if ( !bSkipExpSide) if ( false == dtsCvrnData(T4, EXPSIDE, Rbd) ) testPassed = false ;
	}
	return testPassed ;
}


teDiagResult
CSCDtsVernierCalVerify::Test ()
{
	DibuPowerSupplyVector PsVec ;
	PsVec.push_back ( DibuPowerSupplyP12V );
	bool testPassed = true;
    try {
            getParams();
	    // pDibu = NULL ;
	    // pDibu = getDibuCardImp();
	    // pDibu->init();
	    // pDibu->enableCbits();
	    // pDibu->turnOnSupply(PsVec, CSC::DMD::KEEP_ON );
	    initForAlltestRuns();
	    testPassed = DtsVernierCalVerify() ;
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
  /*  m_strStrm << endl << " CSCDtsVernierCalVerify "
	      << ( testPassed ? " Passed " : " Failed " )
	      << endl;
    m_displayUtil->logOutPut ( m_strStrm );*/
    return testPassed ? keCalDiagPass : keCalDiagFail;
}

int CSCDtsVernierCalVerify::runTask()
{
   ::teDiagResult result;
   std::vector<int> vSlot;
   unsigned int resultPass = 0;
   unsigned int resultFail = 0;
   UpdateCharParams();
   // Get Slot of the board being tested
   DiagSupportLib::GetTargetLocation(vSlot);

   if(vSlot.size() < 1)
   {
       // React on missing slot information (theoretically, this cannot happen)
       m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
       m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
       return keTR_ABORTED;
   }

   m_dlog->useRegistry(localRegistry);
   const char* taskName = "Vernier Cal Verify";
   m_dlog->DLogTestTitle(taskName);

   for (int i = 0; i < vSlot.size();++ i) {
	   iSlot = vSlot[i];
	   DiagSupportLib::SetSlotNumber(iSlot);

   setDCInterface(this) ;
   try {
      Dpin96_init(iSlot, 0);   // gets a board handle for slot:mod and hooks  					    //up thr RT library
      pDts = new CSCDts(pRT) ;
      result = Test();
	  		  if (result == keCalDiagPass)
			  ++resultPass;
		  if (result == keCalDiagFail)
			++resultFail;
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
   }
    if ((resultFail + resultPass) != vSlot.size())
	  return keTR_ABORTED;
  if (resultFail)
	  return keTR_FAILED;
  else
	  return keTR_PASSED;
}

void CSCDtsVernierCalVerify::registerTask()
{
}

