/**********************************************************************
 * Module:	CSCOmniPmuVerCal.cpp
 *
 * Author:	Ze'ev Raz, Oci C., finished by Emil G. ported by Ovi - Uses ADC only
 *		Copyright 2007, Credence Systems Corporation
 *
 * Purpose:	Provide Vernier Cal without external instrumentation
 *
 * Notes:
 * Status:	Needs accuracy work with support from IC FPGA. IC FPGA
 *		should support a burst of ADC conversions.
 *		Once this is done running, it saves results to an xml
 * 		file in /csc/proj/Diamond/PROJECTS/DPIN-Accuracy-Improvement/ToolsRawData/vernier. IN order for
 * 		this to be stored in EEPROM, vcal_load should be run
 *		without arguments, starting it from the above directory.
 *		Also the file name has to be stripped of its serial number
 *		section, typically the last 7 or 8 chars in the file name
 *		not counting the xml extension. The file name should look
 *		like   Dpin96VerCal_S_y.xml  where y is the slot number of the target dpin96.
 *		Setting the env. var ADC_VERNIER_CAL_EXPERIMENT to true
 *		forces a read of the xml file ahead of EEPROM contents.
 *		In this case the file is read from $DMD/cal and is expected
 *		to have the same name as above. This does not commit the
 *		cal data to EEPROM, only writes it to the HW.
 *	OC 7/20/07 - Integrated call to store data directly into EEPROM. xml
 *		data file will still be output - reference only.
 **********************************************************************/

#include <iostream>
#include <math.h>


#include <string>
#include <map>
#define SPE_CONTROLLER_REV2
#include "cd_pg.h"
#include "CSCAbortTestException.h"
#include "map"
#include "CSCOmniPmuVerCal.h"
   #include <stdint.h>  //contains declaration for uint64_t
#include "Dpin96VernierCalibrationEEPROMIO.h"



using namespace csc;
using namespace std;
using namespace CSC::Diag;
using namespace dpin96 ;
using namespace csc_rt ;
using namespace pate;


#define DIS_EDGE ((RtTgFmt)0x40)

#define	VERNIER_STEPS	    	S_TG_ALL_VRN_CAL_RAM
#define ADC_SAMPLES		128
#define	MEAS_AVE_COUNT		25
#define ADC_MEAS_SIGMA		0.004
#define MIN_M			0.25 //250mv for 2.5ns range - below is noteworthy
#define CVRN_WAVEFORM_PERIOD    (double)80.0e-9
#define CVRN_STDEV_LO		0	      	/* CVRN STDEV (1-sigma) low  limit */
#define CVRN_STDEV_HI		3.5		/* CVRN STDEV (1-sigma) high limit */
#define TLSB_PS  (RtActivePeriod::Instance()->getActivePeriodLSB()*1e12)
#define OMNI_CLK_PS	2500

const RtAddress CVRN_R[2][4] = {
	{R_TG_A_DRV_VRN_CAL_RAM, R_TG_B_DRV_VRN_CAL_RAM, R_TG_C_DRV_VRN_CAL_RAM, R_TG_D_DRV_VRN_CAL_RAM},
	{R_TG_A_EXP_VRN_CAL_RAM, R_TG_B_EXP_VRN_CAL_RAM, R_TG_C_EXP_VRN_CAL_RAM, R_TG_D_EXP_VRN_CAL_RAM}
};





CSCOmniPmuVerCal::CSCOmniPmuVerCal()
{
	setDCInterface(this) ;
	quickCalFlag = false ;
}
CSCOmniPmuVerCal::~CSCOmniPmuVerCal()
{

}
void CSCOmniPmuVerCal::Diag_cleanup()
{

}

int CSCOmniPmuVerCal::setup_uram()
{
	pRT->w_rt_asm_init(TRUE);
	pRT->w_rt_asm_uram( "0: goto 0 tset=0 fset=0 !ign");   /* cal T1 vernier */
	pRT->w_rt_asm_uram( "1: goto 1 tset=1 fset=1 !ign");
	pRT->w_rt_asm_uram( "2: goto 2 tset=2 fset=1 !ign");   /* cal T3 vernier */
	pRT->w_rt_asm_uram( "3: goto 3 tset=3 fset=0 !ign");
	pRT->w_rt_asm_uram( "4: goto 4 tset=4 fset=0 !ign");   /* cal T2 vernier */
	pRT->w_rt_asm_uram( "5: goto 5 tset=5 fset=1 !ign");
	pRT->w_rt_asm_uram( "6: goto 6 tset=6 fset=1 !ign");   /* cal T4 vernier */
	pRT->w_rt_asm_uram( "7: goto 7 tset=7 fset=0 !ign");
	int status = pRT->w_rt_asm_load(ALL_OMNI, 0) ;
	pRT->w_K2write(ALL_OMNI, R_PG_URAM_ADD, 0);

	return status;
}




void CSCOmniPmuVerCal::ld_residue_val(U32 chan, TDrvExp drv_exp, RtTgEdge edge,int val)
{
    pRT->w_rt_vp_set_vp(chan);
    for( int i = 0; i < VERNIER_STEPS; i++)
        pRT->w_K2writeOffset(ALL_OMNI, CVRN_R[drv_exp][edge], i, val);
}

bool CSCOmniPmuVerCal::repeatConditions()
{
	if ( repeatTapMeasureFlag == false ) return false ;
	if ( currentChannel != repeatChannelParameter ) return false ;
	if ( FirstOfMeasurements == false ) return false ;
	if ( currentVernierSide != repeatDriveSideVernierParameter ) return false ;
	if ( currentEdge != repeatEdgeParameter ) return false ;
        if ( currentVernierTap != repeatTapParameter ) return false ;
	return true ;
}
void CSCOmniPmuVerCal::delay(U32 ticks)
{
	for ( U32 i = 0 ; i < ticks ; i++ )
		pRT->w_K2read(OMNI0, R_OM_VP_RAM0);
}
double CSCOmniPmuVerCal::adcMeasVolt(int samples)
{
	double meas, conv = 0.0 ;
	int act = 0 ;
	for ( int i = 0 ; i < samples ; i++ ){
		 pDPIN96->startADCConversion();
		 if (pDPIN96->getADCMeasResult(meas) ){
			 conv += meas ;
			 act++ ;
		 }
		 else my_printf("\n----->ADC Error\n");
	}
	return conv/act ;
}

double CSCOmniPmuVerCal::cd_meas_ex(U32 samples)
{
    double conv, sum=0.0;
    if ( repeatConditions() == true ) {
	    for (int i = 0 ; i < ((repeatMeasureCount==0)?1:repeatMeasureCount) ; i++ ) {
		    conv = adcMeasVolt(samples);
		    sum += conv ;
		    my_printf("\nch=%d Side=%s edge=T%d Tap=%d ADC Samples=%d Repeat Param=%d iteration=%d measure=%g[mV]",
			      currentChannel,
			      (currentVernierSide==DRV_SIDE)?"DRV":"EXP",
			      (int)currentEdge +1,
			      currentVernierTap,
			      samples,
			      repeatMeasureCount,
			      i,
			      conv*1000);
	    }
	    FirstOfMeasurements = false ; //only first group gets multiplied by params from dcPrams.xml
	    conv = sum / repeatTapParameter ;
    }
    else {
	    conv = adcMeasVolt(samples);
    }
    return conv;
}

double CSCOmniPmuVerCal::ex_meas_pg_burst_delay(U32 start_addr, U32 samples)
{
	double return_val;
      	pRT->w_rt_pg_start(OMNI, start_addr, (RT_RST_PG|RT_RST_FP), -0.5);
	CSCOmniPmuVerCal::delay(2); //burst to settle, initially (Starbridge) 2*3us
	return_val = cd_meas_ex(samples);
	pRT->w_rt_pg_stop();
	return (return_val);
}
double CSCOmniPmuVerCal::_measure_cvrn(int edge, int step)
{
	int start_pg=0;
	double U1, U2;
	switch(edge) {
		case T1: start_pg = 0; break;
		case T3: start_pg = 2; break;
		case T2: start_pg = 4; break;
		case T4: start_pg = 6; break;
	}
	U1 = ex_meas_pg_burst_delay(start_pg++, (adcSamplesParameter==0)?ADC_SAMPLES:adcSamplesParameter);
	U2 = ex_meas_pg_burst_delay(start_pg,   (adcSamplesParameter==0)?ADC_SAMPLES:adcSamplesParameter);
	//my_printf("\nstep=%d \t(U1-U2)=%g \tU1=%g \tU2=%g", step, U1-U2, U1, U2);
	return (U1-U2);
}

double CSCOmniPmuVerCal::measure_cvrn(int edge, int step)
{
	double meas = 0;
	double sigma, V, min_sigma = 1e8;
	int i, cnt = 0;
	double vv[MEAS_AVE_COUNT];
	FirstOfMeasurements = true ;	//only first call to measure gets multiplied by
					//possible params from dcParams.xml
	if (g_tester_mapped ) {
	       do {
			for (i = 0, V = 0.0; i < MEAS_AVE_COUNT; i++) {
				vv[i] = _measure_cvrn(edge, step);
				V += vv[i];
			}
			sigma = VernierCalstdev(vv, MEAS_AVE_COUNT);
			// my_printf("\n ADC meas sigma = %g", sigma);

			if (sigma < min_sigma) {
				min_sigma = sigma;
				meas = V / MEAS_AVE_COUNT;
			}
			if (cnt > 1 ) {
				spike_cnt++;
				my_printf("\n>>>SPIKE ch=%d edge=%d step=%d sigma %g",currentChannel, edge, step, sigma);
			}
			cnt++;
		} while (cnt < 5 && (sigma - ADC_MEAS_SIGMA) > 0.0);
		return meas;
	} else {  // simulate ADC measurements
		double ret;
		if (step == -1)		step = 0;
		if (step == -2)
			ret = -1000e-3 + 625e-3; // 4ps -> 1mV, 2500ps -> 625mV
		else
			ret = -1000e-3 + (step < 32 ? step * 2e-3/*8ps*/ : (step/32)*25e-3/*100ps*/);
		return ret;
	}
}

bool CSCOmniPmuVerCal::get_ref_measurements(U32 ch, TDrvExp drv_exp, RtTgEdge edge, double *Vref_2p5ns, double *Vref_0ns)
{
    bool status ;
    int retry = 0 ;

    do {
	    ld_residue_val(ch, drv_exp, edge, 0);
	    init_cal_cvrn(ch, 2.5e-9);
	    currentVernierTap = -2 ;
	    *Vref_2p5ns = measure_cvrn(edge, -2);
	    init_cal_cvrn(ch, 0.0e-9);
	    currentVernierTap = -1 ;
	    *Vref_0ns = measure_cvrn(edge, -1);
	    *Vref_2p5ns -= *Vref_0ns;
	    status=fabs(*Vref_2p5ns) > MIN_M ;
    }
    while( ( status == false) && (retry++ < 3 ) ) ;
    return status ;
}
void CSCOmniPmuVerCal::cfg_cal_cvrn_setup(bool normal_ch)
{
	cal_cvrn_per    =   ( periodParameter == 0.0 ) ? CVRN_WAVEFORM_PERIOD : periodParameter ;
	cal_cvrn_t1     =   cal_cvrn_per/4.0*1.0;
	cal_cvrn_t2     =   cal_cvrn_per/4.0*2.0;
	cal_cvrn_t3     =   cal_cvrn_per/4.0*3.0;
	cal_cvrn_range	=   (+8.0);
	if (normal_ch) {
		cal_cvrn_vil    =   (-1.0);
		cal_cvrn_vih    =   (+6.0);
		cal_cvrn_vol    =   (+2.0);
		cal_cvrn_voh    =   (+3.0);
	} else {                /* Utility channel */
		cal_cvrn_vil    =   (0.0);
		cal_cvrn_vih    =   (+3.0);
		cal_cvrn_vol    =   (+1.0);
		cal_cvrn_voh    =   (+2.0);
	}
}

void CSCOmniPmuVerCal::_init_cal_cvrn(U32 cur_ch, double t)
{
	static double PER, t0, t1, t2, t3, t4, t5, t6, t7, dt;
	static int prev_ch = -1;
	U32 CdTgSysCh[2] = { 1, RT_VP_SYS_CH };
	U32 vplist_ch[2] = {1,0};
	vplist_ch[1] = cur_ch ;

	cfg_cal_cvrn_setup(true);	// assume Vernier Cal is per SLICE ONLY!!! in Diamond, that would be an instrument
	PER = cal_cvrn_per;
	t0 = 0;
	t1 = cal_cvrn_t1;
	t2 = cal_cvrn_t2;
	t3 = cal_cvrn_t3;
	dt = cal_cvrn_per/8.0;
	t4 = t0 + dt;
	t5 = t1 + dt;
	t6 = t2 + dt;
	t7 = t3 + dt;

	setup_tset( CdTgSysCh, 0, PER,t4,t5,t6,t7);
	setup_tset( CdTgSysCh, 1, PER,t4,t5,t6,t7);
	setup_tset( CdTgSysCh, 2, PER,t4,t5,t6,t7);
	setup_tset( CdTgSysCh, 3, PER,t4,t5,t6,t7);
	setup_tset( CdTgSysCh, 4, PER,t4,t5,t6,t7);
	setup_tset( CdTgSysCh, 5, PER,t4,t5,t6,t7);
	setup_tset( CdTgSysCh, 6, PER,t4,t5,t6,t7);
	setup_tset( CdTgSysCh, 7, PER,t4,t5,t6,t7);

	pRT->w_rt_vp_set_vp(cur_ch);
	// TSETs - current channel
	//		       tset		Period,	T1,	T2	T3		T4
	setup_tset( vplist_ch, 0,		PER,	t0+t,	t1,	t2,		t3);	// cal T1 vernier
	setup_tset( vplist_ch, 1,		PER,	t0+t,	t0+dt,	PER-t2,		t3);	// cal T1 vernier
	setup_tset( vplist_ch, 2,		PER,	t0,	t1,	t2+t,		t3);	// cal T3 vernier
	setup_tset( vplist_ch, 3,		PER,	t0,	t0+dt,	PER-t2+t,	t3);	// cal T3 vernier
	setup_tset( vplist_ch, 4,		PER,	t1,	t0+t,	t3,		t2);	// cal T2 vernier
	setup_tset( vplist_ch, 5,		PER,	t0+dt,	t0+t,	t3,		PER-t2);// cal T2 vernier
	setup_tset( vplist_ch, 6,		PER,	t1,	t0,	t3,		t2+t);	// cal T4 vernier
	setup_tset( vplist_ch, 7,		PER,	t0+dt,	t0,	t3,		PER-t2+t);// cal T4 vernier
	if (prev_ch >= 0) {
	    if (g_tester_mapped ) {
		pDPIN96->setVIH( prev_ch, cal_cvrn_range, 0 );
		pDPIN96->setVIL( prev_ch, cal_cvrn_range, 0 );
	    }
	}
	if (g_tester_mapped ) {
		pDPIN96->setVIH( cur_ch, cal_cvrn_range, cal_cvrn_vih );
		pDPIN96->setVIL( cur_ch, cal_cvrn_range, cal_cvrn_vil );
	}
	prev_ch = cur_ch;
}

void CSCOmniPmuVerCal::init_cal_cvrn(U32 cur_ch, double t)
{
	U32 CdTgSysCh[2] = { 1, RT_VP_SYS_CH };
	U32 vplist_ch[2] = {1,cur_ch};
	RtTgFmt DisEdge = (RtTgFmt)DIS_EDGE;
	pRT->w_rt_vp_set_vp(RT_VP_SYS_CH);

    /* FSETs */
    /*				fset		f1_fmt		f2_fmt		f3_fmt		f4_fmt */
	setup_fset( CdTgSysCh, 0,		DisEdge,	DisEdge,	DisEdge,	DisEdge);
	setup_fset( CdTgSysCh, 1,		DisEdge,	DisEdge,	DisEdge,	DisEdge);

	pRT->w_rt_vp_set_vp(cur_ch);
	setup_fset( vplist_ch, 0,		RT_FMT_DH,	RT_FMT_DH,	RT_FMT_DL,	RT_FMT_DL);
	setup_fset( vplist_ch, 1,		RT_FMT_DL,	RT_FMT_DL,	RT_FMT_DH,	RT_FMT_DH);

	pRT->w_rt_vp_set_vp(RT_VP_SYS_CH);
	_init_cal_cvrn(cur_ch, t);
}

double CSCOmniPmuVerCal::VernierCalstdev(double v[], U32 n)
{
	U32 i;
	double vv, s1=0, s2=0;
	for (i=0; i<n; i++) {
		vv = v[i];
		s1 += vv;
		s2 += (vv * vv);
	}
	return (double)sqrt((n*s2-s1*s1)/n/(n-1));
}

void CSCOmniPmuVerCal::LoadCalToHW(U32 ch, TDrvExp drv_exp, RtTgEdge edge, bool valid)
{
	if ( valid == false ) return ;
	pRT->w_rt_vp_set_vp(ch);
	for( int i = 0; i < VERNIER_STEPS; i++)
		pRT->w_K2writeOffset(ALL_OMNI, CVRN_R[drv_exp][edge], i, curTGcalData.Hw_data[i]);
}
void CSCOmniPmuVerCal::adc_setups()
{
	pDPIN96->hardware_Busy(dpin96::HardwareBusy_ADC);
	pDPIN96->writePageDPIN96Reg( dpin96::Page_IC_0, A_ANS_ADC_IN_RLY_CNTL, CAL_SH_TO_ADCIN);
	pDPIN96->hardware_Busy(dpin96::HardwareBusy_ADC);
	pDPIN96->writePageDPIN96Reg( dpin96::Page_IC_0, A_ANS_ADC_CAL_RLY_CNTL, 0x0);
	pDPIN96->setCalBusFS(RT_VP_ALL_CH, false);
	pDPIN96->loadPateDataByPin(RT_VP_ALL_CH, A_PE_CPU_FORCE, CPU_SV_0_Off);
	pDPIN96->loadPateDataByPin(RT_VP_ALL_CH, A_PE_DRV_CNTL, Sel_RT_SV_Off);
}
void CSCOmniPmuVerCal::chan_connect(int lch)
{
	int ch = lch % n_board_chnl;

	pDPIN96->hardware_Busy(dpin96::HardwareBusy_PE);
	pDPIN96->writePageDPIN96Reg( dpin96::Page_IC_0, A_IC_PE_GRP_SEL, 1<<(ch/24));
	pDPIN96->loadPateDataByPin( RT_VP_ALL_CH, A_PE_PPMU_EXT_F_S, En_Ext_Force_Off | En_Ext_Sense_Off );
	pDPIN96->loadPateDataByPin( ch, A_PE_PPMU_EXT_F_S, En_Ext_Force_Off | En_Ext_Sense_On );
}

void CSCOmniPmuVerCal::rt_BestFit3(int nano_v[], int pico_v[], U32 cvrn[])
{
int i, j, vv, dva, xx, nano, n, x, jj=0, exp, min_dva, pico;
static int pico_dly[NANO_TAPS], nano_dly[NANO_TAPS], v[1024];
    for (pico=0; pico<NANO_TAPS; pico++) {
        pico_dly[pico] = 0;
        for (i=0; i < PICO_5_BITS; i++) {
            if (pico & (1<<i))    pico_dly[pico] += pico_v[i];
        }
    }
   nano_dly[0] = 0;
    for (nano=1; nano<NANO_TAPS; nano++) {
        nano_dly[nano] = nano_dly[nano-1] + nano_v[nano-1];
    }
    for (nano=0; nano<NANO_TAPS; nano++) {
        for (pico=0; pico<NANO_TAPS; pico++) {
            v[((nano<<PICO_5_BITS)& 0x3E0) | pico] = nano_dly[nano] + pico_dly[pico];
        }
    }
    cvrn[0] = 0;
    for (n=1, xx=1; n<VERNIER_STEPS; n++) {
        exp = (int) (n*TLSB_PS*PICO2FEMTO+0.5);
        x = xx;
        for (j=x+95, min_dva=10000; j>=x; j--) {
            vv = v[j];
            dva = abs(exp - vv);
            if (min_dva > dva)
                { min_dva = dva; jj = j; }
            if (vv > exp)
                xx = j;
        }
        cvrn[n] = jj;
    }
}
int CSCOmniPmuVerCal::nano_dly(int x)
{
	int i, nano_dly = 0;
	if (x == 0)	return 0;
	for (i=0; i<x; i++)  nano_dly += nano_ps[i];
	return nano_dly;
}

int CSCOmniPmuVerCal::pico_dly(int x)
{
	int i, pico_dly = 0;
	if (x == 0)	return 0;
	for (i=0; i<PICO_5_BITS; i++)  if (x & (1<<i)) pico_dly += pico_ps[i];
	return pico_dly;
}
double CSCOmniPmuVerCal::stdev(double v[], U32 n)
{
	U32 i;
	double vv, s1=0, s2=0;
	for (i=0; i<n; i++) {
		vv = v[i];
		s1 += vv;
		s2 += (vv * vv);
	}
	return (double)sqrt((n*s2-s1*s1)/n/(n-1));
}

double CSCOmniPmuVerCal::average(double v[], U32 n)
{
	U32 i;
	double s=0;
	for (i=0; i<n; i++) {
		s += v[i];
	}
	return s/n;
}
void CSCOmniPmuVerCal::chart(double ERR[], U32 size, double step)
{
	int i, k, v, hit[200]; U32 j;
	char s[200];
	for (j=0; j<size; j+=2) {
		v = (int)(ERR[j] + (ERR[j]>0 ? step/2 : -step/2));
		v = (int)((double)v / step);
		hit[j>>1] = v;
	}
	for (i=9; i>=-9; i--) {
		s[0] = 0;
		for (j=0; j<size; j+=2) {
			k = j>>1;
			v = hit[k];
            /* if (i==9)	my_printf("\n%5.1f <%-4d> ", ERR[j], v); */
			if		(v == i)			s[k] = '*';
			else if (i == 9 && v > 9)	s[k] = '+';
			else if (i == -9 && v < -9)	s[k] = '-';
			else if (i == 0)			s[k] = '-';
			else						s[k] = ' ';
		}
		s[j>>1] = 0;
		my_printf("\n%+4d|%s", (int)(i*step), s);
	}
}
bool CSCOmniPmuVerCal::do_cal_vernier(U32 * cal_vplist, TDrvExp drv_exp, RtTgEdge edge)
{
    U32 ch, i, j, chans;
    double m, /*b,*/ Vref_2p5ns, Vref_0ns, Y, EXP, sigma, /*min_sigma,*/ sigma_all[96];
    double sigma_ave = 0 ;
    double average_ave = 0 ;
    double average_ = 0 ;
    bool testPassed = true ;
    bool get_ref_status, valid, foundOneValid ;
    int pico, nano, chValid;
    double pico_volt[PICO_5_BITS], nano_volt[NANO_TAPS];
    pe_levels lev = { cal_cvrn_range, cal_cvrn_vih, cal_cvrn_vil, cal_cvrn_voh, cal_cvrn_vol };

    foundOneValid = false ; chValid = -1 ;
    //min_sigma = 10e6 ;
    spike_cnt = 0;
    pRT->w_rt_vp_set_vp(RT_VP_SYS_CH);
    pRT->w_K2write (ALL_OMNI, R_TG_CAL_MOD, (drv_exp==DRV_SIDE) ? 0 : 0xFF/*SWAP drv<=>exp verniers*/);
    setup_pe(lev);
    adc_setups();
    setup_uram();
    chans = cal_vplist[0];

    if ((iChansToRun < n_board_chnl) && ( iChansToRun > 0 ) ) chans = iChansToRun ;
    for ( i = 0; i < chans; i++) {
        currentChannel = ch = cal_vplist[i+1] ;
        if ( ((i % 15) == 0) || (i == N_OMNI_CHNL) ) foundOneValid = false ; //force on chan 48
	if ( foundOneValid == true && quickCalFlag == true ) { valid = false ; goto quickCal ; }
	TGsAttempted++ ;
	chan_connect(ch);
	get_ref_status = get_ref_measurements(ch, drv_exp, edge, &Vref_2p5ns, &Vref_0ns);
	if ( get_ref_status == false )
		my_printf("\nch=%d edge=%d drvExp=%d m=%g is too low",ch, edge, drv_exp, Vref_2p5ns );
        for (pico = 0; pico < PICO_5_BITS; pico++) {
		currentVernierTap = pico ;
		ld_residue_val(ch, drv_exp, edge, 1<<pico);
		pico_volt[pico] = measure_cvrn(edge, 1<<pico) - Vref_0ns;
	}
	for (nano = 0; nano < (NANO_TAPS-1); nano++) {
		currentVernierTap = nano + PICO_5_BITS ;
		ld_residue_val(ch, drv_exp, edge, (nano+1)<<PICO_5_BITS);
		nano_volt[nano] = measure_cvrn(edge, (nano+1)<<PICO_5_BITS) - Vref_0ns;
	}
	for (nano = (NANO_TAPS-1); nano > 0; nano--) {
		nano_volt[nano] -= nano_volt[nano-1];
	}
        pDPIN96->setCalBusFS(ch, false);
	m = Vref_2p5ns/(OMNI_CLK_PS*PICO2FEMTO);// b=0;
	// my_printf("\nVref_0ns=%g  Vref_2p5ns=%g  m=%g	 b=%g", Vref_0ns, Vref_2p5ns, m, b);
	for (pico = 0; pico < PICO_5_BITS; pico++) {
		pico_ps[pico] = (U32)((pico_volt[pico] / m) + .5);
		// my_printf("\npico_ps[%d] = %7.3f", pico, pico_ps[pico]*1e-3);
	}
	for (nano = 0; nano < (NANO_TAPS-1); nano++) {
		nano_ps[nano] = (U32)((nano_volt[nano] / m) + .5);
		// my_printf("\nnano_ps[%2d] = %7.3f", nano, nano_ps[nano]*1e-3);
	}
	rt_BestFit3(nano_ps, pico_ps, curTGcalData.Hw_data);
	for (j=0; j<VERNIER_STEPS; j++) {
		EXP = j * TLSB_PS ;
		Y	= (nano_dly(curTGcalData.Hw_data[j]>>PICO_5_BITS) + pico_dly(curTGcalData.Hw_data[j]&0x1F)) / PICO2FEMTO;
		ERR[j] = (EXP-Y);
		//my_printf("\nstep=%3d: < nano=%3d,  pico=%3d > exp=%g value=%g err=%g  ",
		// 	j, curTGcalData.Hw_data[j]>>PICO_5_BITS, curTGcalData.Hw_data[j]&0x1F, EXP, Y, EXP-Y);
	}
	sigma = stdev(ERR, VERNIER_STEPS);
	sigma_all[i] = sigma;
	sigma_ave += sigma;
	average_ = average(ERR, VERNIER_STEPS);
	average_ave += average_;
	my_printf("\nch=%02dT%d%s: Best Fit Error ave=%g[ps], stdev=%g[ps] m=%g   %s",
		  ch, edge+1, (drv_exp==DRV_SIDE)?"DRV":"EXP", average_, sigma, Vref_2p5ns, (quickCalFlag)?"\n":"");
	if (sigma > (ADC_MEAS_SIGMA*PICO2FEMTO) ) chart(ERR, VERNIER_STEPS, 10.0/*step = 10ps*/);
	valid = sigma > CVRN_STDEV_LO && sigma < CVRN_STDEV_HI;
	LoadCalToHW(ch, drv_exp, edge, valid);
	if (valid == true ) {
		foundOneValid = true ;
		if ( chValid == -1 ) chValid = ch % n_board_chnl ;
	}
quickCal:
	//push even though it may be un'cale'ed as of yet, validation will put approx values in
	curTGcalData.ch = ch ; curTGcalData.edge = edge ; curTGcalData.drv_exp = drv_exp ;curTGcalData.valid = valid ;
	CalDataBuffer.push_back(curTGcalData);
    }
    pDPIN96->setPPmuBankRelays(false, 0xFF);
    //my_printf("\n\nAll Ch:  avr stdev=%8.6f		average err=%9.6f", sigma_ave/chans, average_ave/chans);
    //my_printf("\n>>> SPIKE_CNT = %d", spike_cnt);
    /* log sigma */
    U32 ValidChList[] = { 1, 0 } ;
    if (chValid != -1 ) ValidChList[1] = chValid ;
    if (quickCalFlag ){
	    if ( flat_pptest96(ValidChList, &sigma_all[(chValid==-1)?0:chValid], CVRN_STDEV_HI, CVRN_STDEV_LO, "[ps]") ) testPassed = false ;
    }
    else{
	    if ( pptest96(cal_vplist, sigma_all, CVRN_STDEV_HI, CVRN_STDEV_LO, "[ps]","") ) testPassed = false ;
    }
    return testPassed ;
}
//lifted as is from Jim's syscal.cpp and was made to 'fit'
void CSCOmniPmuVerCal::write_ver_file_xml()
{
	    ofstream fout;
	    const string& header = "<?xml version=\"1.0\" ?>";
	    const string& head_comment = "<!-- This is the vernier cal file for a Dpin96 Instrument -->";
	    const string& stylesheet = "<?xml-stylesheet type=\"text/css\" href=\"Dpin96VerCal.css\"?>";
	    const string& cal_comment = "<!-- The 128 vernier cal values single TG version -->";
	    const string& tag_Dpin96VerCal = "Dpin96VerCal";
	    const string& tag_VerCal = "VerCal";
	    const string& tag_Channel = "Channel";
	    const string& tag_Tg = "Tg";
	    const string& tag_Drv = "Drive";
	    const string& tag_Exp = "Expect";
	    const string& attr_serial = " serialNumber=\"";
	    const string& attr_calDate = " calDate=\"";
	    const string& attr_cal_rev = " Rev=\"";
	    const string& attr_number = " number=\"";
	    const string& indent = "  ";
	    const string& tag_begin = "<";
	    const string& tag_end = "</";
	    const string& file = "/csc/proj/Diamond/PROJECTS/DPIN-Accuracy-Improvement/ToolsRawData/vernier/Dpin96VerCal";
	    const string& file_ext = ".xml";
	    const string& rev_num = "0.01";
	    const string& calDate = "05-16-2005";
	    static int serial_num = 0;
	    int tg, i;
	    U32 ch ;
	    string filename;
	    ostringstream slot_s;

	    fout.precision(5);
	    fout.width(5);

	    slot_s << iSlot;
	    filename = file+"_S_"+slot_s.str()+serialNum.c_str()+dateTimeStr()+file_ext;
	    slot_s.str(""); // clear
	    if (!fout.is_open()) {
		cout << "Saving file: " << filename << endl;
		fout.open(filename.data());
		if (!fout.is_open())
		    cout << "Couldn't open file: " << filename << endl;
	    }
	    fout << header << endl;
	    fout << head_comment << endl;
	    fout << stylesheet << endl;
	    // Dpin96 begin
	    fout << tag_begin << tag_Dpin96VerCal << attr_serial << serial_num << "\"" << attr_calDate << calDate << "\">" << endl;
	    // VerCal begin
	    fout << indent << tag_begin << tag_VerCal << attr_cal_rev << rev_num << "\">" << endl;
	    fout << indent << indent << cal_comment << endl;
	    // Channel begin
	    for (ch = 0; ch < CalDataBuffer.size() ; ch++){
		fout << indent << indent << tag_begin << tag_Channel << attr_number << dec << (CalDataBuffer[ch].ch%n_board_chnl) << "\">" << endl;
		// Tg  begin
		    tg = (int) CalDataBuffer[ch].edge ;
		    fout << indent << indent << indent << tag_begin << tag_Tg << attr_number << dec << tg << "\">" << endl;
		    // Drv Side
		    if ( CalDataBuffer[ch].drv_exp == DRV_SIDE ) {
			   fout << indent << indent << indent << indent << tag_begin << tag_Drv << ">";
			   for (i =0; i < S_TG_ALL_VRN_CAL_RAM ; i++){
				if (i%8 == 0)  fout << endl << indent << indent << indent << indent;
				fout << "0x" << hex << CalDataBuffer[ch].Hw_data[i] << " ";
			   }
			   fout << endl;
			   fout << indent << indent << indent << indent;
			   fout << tag_end << tag_Drv << ">" << endl;
		    }
		    if ( CalDataBuffer[ch].drv_exp == EXP_SIDE ) {
			   fout << indent << indent << indent << indent << tag_begin << tag_Exp << ">";
			       //
			   for (i =0; i < S_TG_ALL_VRN_CAL_RAM; i++){
				if (i%8 == 0) fout << endl << indent << indent << indent << indent;
				fout << "0x" << hex << CalDataBuffer[ch].Hw_data[i] << " ";
			   }
			   fout << endl;
			   fout << indent << indent << indent << indent;
			   fout << tag_end << tag_Exp << ">" << endl;
		    }
		    // Tg end
		    fout << indent << indent << indent << tag_end  << tag_Tg << ">" << endl;
		// Channel end
		fout << indent << indent << tag_end  << tag_Channel << ">" << endl;
	   }
	// VerCal end
	fout << indent << tag_end  << tag_VerCal << ">" << endl;
	// Dpin96VerCal end
	fout << tag_end << tag_Dpin96VerCal << ">" << endl;
	fout.close();
}
void CSCOmniPmuVerCal::init_deskew_rams(U32* vplist, U32 val)
{
	U32 i, buf[S_TG_CAL_RAM0], chans = vplist[0];

	for (i=0; i<S_TG_CAL_RAM0; i++) buf[i] = val;

	for (i=0; i<chans; i++) {
		pRT->w_rt_vp_set_vp(vplist[i+1]);
		pRT->w_K2burstwrite(ALL_OMNI, R_TG_CAL_RAM0, 0, S_TG_CAL_RAM0, buf);
		pRT->w_K2burstwrite(ALL_OMNI, R_TG_CAL_RAM1, 0, S_TG_CAL_RAM1, buf);
		pRT->w_K2burstwrite(ALL_OMNI, R_TG_CAL_RAM2, 0, S_TG_CAL_RAM2, buf);
		pRT->w_K2burstwrite(ALL_OMNI, R_TG_CAL_RAM3, 0, S_TG_CAL_RAM3, buf);
	}
}
bool CSCOmniPmuVerCal::cal_cvrn(U32 *vplist, TDrvExp drv_exp, RtTgEdge edge)
{
    bool testPassed = true ;
    init_deskew_rams(vplist, 0);                // init
    testPassed = do_cal_vernier(vplist, drv_exp, edge);      // calibrate
    return testPassed ;
}

bool CSCOmniPmuVerCal::cal_drv_cvrn_t1()
{
	bool testPassed = true ;
	testPassed = cal_cvrn(cd_vplist.get(), currentVernierSide=DRV_SIDE, currentEdge=T1);
	return testPassed ;
}
bool CSCOmniPmuVerCal::cal_drv_cvrn_t2()
{
	bool testPassed = true ;
	testPassed = cal_cvrn(cd_vplist.get(), currentVernierSide=DRV_SIDE, currentEdge=T2);
	return testPassed ;
}
bool CSCOmniPmuVerCal::cal_drv_cvrn_t3()
{
	bool testPassed = true ;
	testPassed = cal_cvrn(cd_vplist.get(), currentVernierSide=DRV_SIDE, currentEdge=T3);
	return testPassed ;
}
bool CSCOmniPmuVerCal::cal_drv_cvrn_t4()
{
	bool testPassed = true ;
	testPassed = cal_cvrn(cd_vplist.get(), currentVernierSide=DRV_SIDE, currentEdge=T4);
	return testPassed ;
}
bool CSCOmniPmuVerCal::cal_exp_cvrn_t1()
{
	bool testPassed = true ;
	testPassed = cal_cvrn(cd_vplist.get(), currentVernierSide=EXP_SIDE, currentEdge=T1);
	return testPassed ;
}
bool CSCOmniPmuVerCal::cal_exp_cvrn_t2()
{
	bool testPassed = true ;
	testPassed = cal_cvrn(cd_vplist.get(), currentVernierSide=EXP_SIDE, currentEdge=T2);
	return testPassed ;
}
bool CSCOmniPmuVerCal::cal_exp_cvrn_t3()
{
	bool testPassed = true ;
	testPassed = cal_cvrn(cd_vplist.get(), currentVernierSide=EXP_SIDE, currentEdge=T3);
	return testPassed ;
}
bool CSCOmniPmuVerCal::cal_exp_cvrn_t4()
{
	bool testPassed = true ;
	testPassed = cal_cvrn(cd_vplist.get(), currentVernierSide=EXP_SIDE, currentEdge=T4);
	return testPassed ;
}

void CSCOmniPmuVerCal::getParameters()
{
	int flag  = 0 ;
	bool status ;
	status = GetFloatParameter("AC_CAL/Vernier_Cal/period", &periodParameter);
	if (status == false ) {
		periodParameter = 0.0 ;
		my_printf("\ncould not find param AC_CAL/Vernier_Cal/period\n");
	}
	flag = 0 ; status = GetIntParameter("AC_CAL/Vernier_Cal/quickCalFlag", &flag);
	if ( status == true && flag != 0 ) quickCalFlag = true ;
	flag = 0 ; status = GetIntParameter("AC_CAL/Vernier_Cal/repeatTapMeasureFlag", &flag);
	if (status == false ) my_printf("\ncould not find param AC_CAL/Vernier_Cal/repeatTapMeasureFlag\n");
	if (flag != 0 ) { repeatTapMeasureFlag = true ; } else { repeatTapMeasureFlag = false ;};
	if (repeatTapMeasureFlag == true ) {

		repeatChannelParameter = 0 ; //init for use if not set
		status = GetIntParameter("AC_CAL/Vernier_Cal/channel", &repeatChannelParameter);
		if (status == false ) my_printf("\ncould not find param AC_CAL/Vernier_Cal/channel\n");

		repeatEdgeParameter = 0 ; //init for use if not set
		status = GetIntParameter("AC_CAL/Vernier_Cal/edge", &repeatEdgeParameter);
		if (status == false ) my_printf("\ncould not find param AC_CAL/Vernier_Cal/edge\n");

		repeatTapParameter = 15 ; //init for use if not set
		status = GetIntParameter("AC_CAL/Vernier_Cal/tap", &repeatTapParameter);
		if (status == false ) my_printf("\ncould not find param AC_CAL/Vernier_Cal/tap\n");

		repeatDriveSideVernierParameter = 1 ; //init for use if not set
		status = GetIntParameter("AC_CAL/Vernier_Cal/driveSide", &repeatDriveSideVernierParameter);
		if (status == false ) my_printf("\ncould not find param AC_CAL/Vernier_Cal/driveSide\n");

		repeatMeasureCount = 1 ;
		status = GetIntParameter("AC_CAL/Vernier_Cal/repeatMeasureCount", &repeatMeasureCount);
		if (status == false ) my_printf("\ncould not find param AC_CAL/Vernier_Cal/repeatMeasureCount\n");
	}
	adcSamplesParameter = 0 ; GetIntParameter("Vernier_Cal/adcSamples", &adcSamplesParameter);
	iChansToRun = n_board_chnl ;
	flag = -1 ; status = GetIntParameter("AC_CAL/Vernier_Cal/SkipAfterSoManyChans", &flag);
	if (status == true ) iChansToRun = (flag==-1)?n_board_chnl:(flag<n_board_chnl)?flag:n_board_chnl;

}
bool
CSCOmniPmuVerCal::validateCal()
{
	U32 palet_indx, current_valid = 0 ;
	bool found_valid = false ;
	for (palet_indx = 0; palet_indx < CalDataBuffer.size() ; palet_indx++){
		if (CalDataBuffer[palet_indx].valid == true ) { found_valid = true ; current_valid = palet_indx ; continue ;} //no problem
		if ( found_valid == false ) continue ; //unfortunately, 1st n records are invalid
		my_printf("replacing ch=%ld edge%ld side=%ld with ch=%d edge=%ld side=%d\n",
			  CalDataBuffer[palet_indx].ch, CalDataBuffer[palet_indx].edge, CalDataBuffer[palet_indx].drv_exp,
			  CalDataBuffer[current_valid].ch, CalDataBuffer[current_valid].drv_exp, CalDataBuffer[current_valid].edge);
		memcpy(CalDataBuffer[palet_indx].Hw_data, CalDataBuffer[current_valid].Hw_data, S_TG_ALL_VRN_CAL_RAM*sizeof(U32) );
		CalDataBuffer[palet_indx].valid = CalDataBuffer[current_valid].valid ;
		LoadCalToHW(CalDataBuffer[palet_indx].ch, CalDataBuffer[palet_indx].drv_exp, CalDataBuffer[palet_indx].edge, CalDataBuffer[palet_indx].valid);
	}
	//deal with first few that are bad
	if ( found_valid == true ){ // found at least one that is valid
		//seek first valid
		for (palet_indx = 0 ; palet_indx < CalDataBuffer.size() ; palet_indx++ ) {
			if (CalDataBuffer[palet_indx].valid == true ) { current_valid = palet_indx ; break ;}
		}
		//start again and use nearest valid record
		for (palet_indx = 0 ; palet_indx < CalDataBuffer.size() ; palet_indx++ ) {
			if (CalDataBuffer[palet_indx].valid == true ) { current_valid = palet_indx ; continue ;}
			my_printf("2nd pass replacing ch=%ld edge%ld side=%ld with ch=%d edge=%ld side=%d\n",
				  CalDataBuffer[palet_indx].ch, CalDataBuffer[palet_indx].edge, CalDataBuffer[palet_indx].drv_exp,
				  CalDataBuffer[current_valid].ch, CalDataBuffer[current_valid].drv_exp, CalDataBuffer[current_valid].edge);
			memcpy(CalDataBuffer[palet_indx].Hw_data, CalDataBuffer[current_valid].Hw_data, S_TG_ALL_VRN_CAL_RAM*sizeof(U32) );
			CalDataBuffer[palet_indx].valid = CalDataBuffer[current_valid].valid ;
			LoadCalToHW(CalDataBuffer[palet_indx].ch, CalDataBuffer[palet_indx].drv_exp, CalDataBuffer[palet_indx].edge, CalDataBuffer[palet_indx].valid);
		}

	}
	my_printf("\n Attempted to calibrate %d verniers\n", TGsAttempted);
	return found_valid ;
}

#define TG_ARG  (CalDataBuffer[palet_indx].edge==T1)?(Dpin96VernierCalData::TG_A) : \
		(CalDataBuffer[palet_indx].edge==T2)?(Dpin96VernierCalData::TG_B) : \
		(CalDataBuffer[palet_indx].edge==T3)?(Dpin96VernierCalData::TG_C) : \
			Dpin96VernierCalData::TG_D
#define DE_ARG  (CalDataBuffer[palet_indx].drv_exp==DRV_SIDE)?Dpin96VernierCalData::DRIVE:Dpin96VernierCalData::EXPECT

void
CSCOmniPmuVerCal::writeToEeprom()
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
		for ( int i = 0 ; i < VERNIER_STEPS ; i++ )
			Code.push_back( CalDataBuffer[palet_indx].Hw_data[i] ) ;
		calData.setCalData((CalDataBuffer[palet_indx].ch)%n_board_chnl, TG_ARG, DE_ARG, Code );
	}
	pEEPROMIO->unload(iSlot, calData);
	delete pEEPROMIO ;
}
bool CSCOmniPmuVerCal::VernierCal()
{
	bool testPassed = true;

	GetAnswer("Please remove any and all load boards", keDlgType_OK, keDC_OK);
	getParameters();
	CalDataBuffer.clear();
	TGsAttempted = 0 ;
	if ( cal_drv_cvrn_t1() == false ) testPassed = false ;
	if ( cal_exp_cvrn_t1() == false ) testPassed = false ;
	if ( cal_drv_cvrn_t2() == false ) testPassed = false ;
	if ( cal_exp_cvrn_t2() == false ) testPassed = false ;
	if ( cal_drv_cvrn_t3() == false ) testPassed = false ;
	if ( cal_exp_cvrn_t3() == false ) testPassed = false ;
	if ( cal_drv_cvrn_t4() == false ) testPassed = false ;
	if ( cal_exp_cvrn_t4() == false ) testPassed = false ;
	testPassed = validateCal(); //this searchs out invalid records in CalDataBuffer
				    // and replaces each with the closest valid record
				    // test will pass if found at least one valid record.
	write_ver_file_xml(); //once file is there, use vcal_load to commit
			      //to eeprom and cal ram
	if ( testPassed ) writeToEeprom(); //direct store into EEPROM, xml file is for later reference only
	return testPassed ;
}

teDiagResult
CSCOmniPmuVerCal::Test ()
{
	bool testPassed = true;
    try {
	    spike_cnt = 0 ;
	    initForAlltestRuns();
	    testPassed = VernierCal();
    } catch ( Diag::MaxFailAbortTestException e ) {
	;
    } catch ( Diag::AbortTestException e ) {
	cleanup ( );
	return keCalDiagAborted;
    } catch ( ... ) {
	cleanup ( );
	return keCalDiagAborted;
    }
    cleanup ( );
    m_strStrm << endl << " CSCOmniPmuVerCal "
	      << ( testPassed ? " Passed " : " Failed " )
	      << endl;
    m_displayUtil->logOutPut ( m_strStrm );
    return testPassed ? keCalDiagPass : keCalDiagFail;
}

int CSCOmniPmuVerCal::runTask()
{
   ::teDiagResult result(keCalDiagPass);
   if(!GetTargetLocation(&iSlot)) {
       Trace("No slot information provided.\n", keDCTRACE_ALL);
       return keTR_ABORTED;
   }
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

void CSCOmniPmuVerCal::registerTask()
{
    Register("ADC Vernier Cal",
          keTSKTYPE_DIAGNOSTICS,
          ((std::string(__FILE__) + std::string(__func__)).c_str()),
          "REV000",
          // description:
          "Use ADC to cal OMNI vernier");
    DeclareTargetType(keInstrumentType_DPin96);
}
