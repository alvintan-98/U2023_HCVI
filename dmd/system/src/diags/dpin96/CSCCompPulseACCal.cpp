/**********************************************************************
 * Module:	CSCCompPulseACCal.cpp                                              
 *                                                                    
 * Author:	Ovi Chitayat port over from K-land
 *		Copyright 2007, Credence Systems Corporation              
 *                                                                    
 * Purpose:	Investigate possible improvements to Diamond AC Cal 
 *                                                                     
 * Notes:	
 *		
 **********************************************************************/

#include <iostream>
#include <math.h>


#include <string>
#include <map>
#define SPE_CONTROLLER_REV2
#include "cd_pg.h"
#include "CSCAbortTestException.h"
#include "map"
#include "CSCCompPulseACCal.h"
#include "LoadBoardAccalEeprom.h"
#include "CSCDts.h"
#include "climits"
#include <stdarg.h>
#include <sstream>
#include <stdio.h>
///<SPR_128061>	- redefinition problem
#ifdef H
#undef H
#endif
///</SPR_128061>



using namespace csc;
using namespace std;
using namespace CSC::Diag;
using namespace dpin96 ;
using namespace csc_rt ;

/* Search callbacks need global variables. */
static double *base_ptr, offset_times[MAX_CH_QTY];
static RtTgEdge scan_edge;
static RtTgFmt scan_fmt;

static CSCCompPulseACCal* pCompPulseACCal = NULL ;
static std::vector<double> riseStepDrift ;

//search levels 
static double VRiseStep, VFallStep, VPosPulse, VNegPulse ;


#define BASE	40e-9 // start in the middle, half of cal range

CSCCompPulseACCal::CSCCompPulseACCal()
{
	// setDCInterface(this) ;
	pCompPulseACCal = NULL ;
}
CSCCompPulseACCal::~CSCCompPulseACCal()
{

}


void
CSCCompPulseACCal::levels()
{

	int nullPins = dpin96::IC_VPM_SYS_NULL;
	double range = PE_LEVEL_RANGE ; 
	check_bi_fifo_busy(10);
	pRT->w_rt_vp_set_vp(RT_VP_ALL_CH);
	pRT->w_K2write(IC0, R_IC_CH_REG, allPins);
	
	pDPIN96->setVIH( allPins, range, V_SWING );
	pDPIN96->setVIL( allPins, range, 0 );
	pDPIN96->setVOH( allPins, range, 1.0 );
	pDPIN96->setVOL( allPins, range, 0 );
	pDPIN96->disableVClamp( allPins );
	if (TermMidVoltage)
	{
		pDPIN96->setDriveModeVIHH(allPins);
		pDPIN96->setVIHH( allPins, range, V_SWING/2);
	}
	else
		pDPIN96->setDriveModeHiZ(allPins);
	
	pRT->w_rt_vp_set_vp(RT_VP_NULL);
	pRT->w_K2write(IC0, R_IC_CH_REG, nullPins);
}

void 
CSCCompPulseACCal::compare_levels (double vol, double voh)
{
	pDPIN96->setVOH( allPins, 8.0, voh );
	pDPIN96->setVOL( allPins, 8.0, vol );
}

void 
CSCCompPulseACCal::search_callback (U32 *fails)
{
	RtAddress addr = edge2addr (scan_edge);
	U32 j;
	double *base = base_ptr, *offset = offset_times;

	// my_printf("ch0 base value %ld\n", (U32)((*base)*51.2e9));
	// my_printf("ch0 offset value %ld\n", (U32)((*offset)*51.2e9));
	for (j = 1; j <= cd_vplist.get()[0]; ++j)
		wr2calram (cd_vplist.get()[j], addr, scan_fmt, (U32)((*base++ + *offset++) * 51.2e9));
	pRT->w_rt_pg_set_loop_ctr(OMNI, RT_LC0, PAT_LOOPS);
	pRT->w_rt_pg_start(OMNI, 0, RT_RST_PG | RT_RST_FP, 0);
	pRT->w_rt_tg_get_a_fcnt(cd_vplist.get(), fails);
}
static void search_cb(U32* fails)
{
	if ( pCompPulseACCal==NULL ) return ;
	pCompPulseACCal->search_callback(fails);
}
void 
CSCCompPulseACCal::setup_search (RtTgEdge edge, RtTgFmt fmt, SEARCH *srch, double *base)
{
	srch->search_type = RT_BINARY;        /* binary or linear */
	srch->vplist = cd_vplist.get();          /* pointer to vplist */
	srch->lo_limit = 5e-9;                /* low end of the search (sec) */
	srch->hi_limit = 75e-9;          /* high end of the search */
	srch->lsb = 15e-12;                /* system resolution */
	srch->low_pass = TRUE;             /* flag, true if no fails are expected at lo_limit */
	srch->rule = SRCH_RULE;            /* number of fails which determines value has been found */
	srch->fail_val = 5* compound_pulse_period() ; /* value assigned to channel if it failed */
	pCompPulseACCal = this ;
	srch->setup_run = search_cb; /* this functions will load up the hardware, run the */
	srch->search_val=offset_times;       /* points to the buffer of results */

	scan_edge = edge;
	scan_fmt = fmt;
	base_ptr = base;
}
bool 
CSCCompPulseACCal::datalog_tweak (double *times)
{
	BYTE result[MAX_CH_QTY];
	double sum;
	U32 j, good;
	int fails ;

	fails = pptest96(cd_vplist.get(), times, MAX_SANE_DESKEW,MIN_SANE_DESKEW, "s","");
	getlastfail(cd_vplist, result);
	
	sum = good = 0;
	for (j=0; j<cd_vplist.get()[0]; ++j)
		if (result[j] == 0) { ++good; sum += times [j]; }
	if ( good != cd_vplist.get()[0] )
		my_printf("at least one channel failed, failed channels=%d\n", cd_vplist.get()[0] - good );
	if (good) sum /= good; //average all good channels
	else sum = BASE;  //if no good channels were found use 40ns ?????
	for (j=0; j<cd_vplist.get()[0]; ++j) if (result[j] == 1) times[j] = sum; //replace every bad channel result with the average
	return (fails)?false:true ;

}
void
CSCCompPulseACCal::wrAvgs2CalRam (double *val, int qty)
{
	RtAddress addr = edge2addr (scan_edge);
	double mult = 51.2e9 / qty;
	U32 j;
	
	for (j = 1; j <= cd_vplist.get()[0]; ++j)
		wr2calram (cd_vplist.get()[j], addr, scan_fmt, (U32)(*val++ * mult));
}

static double *widths_ptr;
static RtTgEdge width_edge;
static CSCCompPulseACCal* pCSCCompPulseACCal ;
void 
CSCCompPulseACCal::step_lead_callback (U32 *fails)
{
	U32 j;
	double *width = widths_ptr;

	for (j = 1; j <= cd_vplist.get()[0]; ++j)
		load_time(RT_VP_ALL_CH, cd_vplist.get()[j]%n_board_chnl, width_edge, compound_pulse_drive_time() + *width++);
	pRT->w_rt_pg_set_loop_ctr(OMNI, RT_LC0, PAT_LOOPS);
	pRT->w_rt_pg_start(OMNI, 0, RT_RST_PG | RT_RST_FP, 0);
	pRT->w_rt_tg_get_a_fcnt(cd_vplist.get(), fails);
}


bool  
CSCCompPulseACCal::measure_width(RtTgEdge edge, double *widths, rt_search_callback callback, bool lo_pass)
{
	std::string str ;
	SEARCH srch;

	srch.search_type = RT_BINARY;   
	srch.vplist      = cd_vplist.get();
	srch.lo_limit    = -20e-9;   
	srch.hi_limit    = -0.7e-9; 
	srch.lsb         = 15e-12;   
	srch.low_pass    = lo_pass;     
	srch.rule        = SRCH_RULE;
	srch.fail_val    = 1 ;   
	srch.search_val  = widths_ptr = widths;  
	srch.setup_run   = callback /* width_callback */; 
	width_edge = edge;

	pRT->w_rt_search(&srch);
	str = ptestTag ;
	ptestTag = ptestTag + " MW" ;
	my_printf( "Leading Edge Time Pass %d \n", iteration);
	int fails = pptest96(cd_vplist.get(), widths, MAX_SANE_EDGE_DESKEW, MIN_SANE_EDGE_DESKEW, "s", "");
	ptestTag = str ;
	return (fails)?false:true;
}
void
step_lead_cb(U32* fails)
{
	if (pCSCCompPulseACCal != NULL) pCSCCompPulseACCal->step_lead_callback (fails);
}

bool 
CSCCompPulseACCal::search_step(RtTgFmt drv_fmt, RtTgFmt cmp_fmt, const char *hdr3, double pulse, double base[4][MAX_CH_QTY], 
		double *width, double lead_skew)
{
	bool result = true ;
	unsigned int drv_edge, cmp_edge;
	SEARCH srch;
	double /* temp, */sum[MAX_CH_QTY], buf[MAX_CH_QTY];

	U32 j;
	for (cmp_edge = (unsigned int)T1; cmp_edge <= (unsigned int)T4; cmp_edge++)
	{
		fill_vec (0, sum);
		setup_search ((RtTgEdge)cmp_edge, cmp_fmt, &srch, buf);

		for (drv_edge = (unsigned int)T1; drv_edge <=(unsigned int)T4; drv_edge++){
			if ( drv_edge == cmp_edge ) continue ;
			compound_pulse_pattern(COM_PULSE_STEP, drv_fmt, (RtTgEdge)drv_edge, cmp_fmt, (RtTgEdge)cmp_edge, -pulse);
			if (width) {
				/* width is an array of expect times for the leading edge of the */
				/* reflected pulse.  Here we adjust drive times to match.        */
				pCSCCompPulseACCal = this ;
				compound_pulse_tweak_cmp_edge((RtTgEdge)drv_edge, (RtTgEdge)cmp_edge, width);
				if ( measure_width(compound_pulse_leading_edge((RtTgEdge)drv_edge, (RtTgEdge)cmp_edge), 
							buf, step_lead_cb, false) == false ) result = false ;
				compound_pulse_restore_cmp_edge ((RtTgEdge)cmp_edge, lead_skew);
			}
			copy_vec (base[cmp_edge], buf);	/* buf = base */
			if (pulse < 9e-9) {
				double sv_lsb = srch.lsb;

				srch.lo_limit = 5e-9;
				srch.hi_limit = -20e-9;
				srch.lsb = -500e-12;
				srch.search_type = RT_PULSE;
				srch.low_pass = TRUE;
				pRT->w_rt_search (&srch);
				sum_vec(offset_times, buf);	/* buf += offset_times */

				my_printf( hdr3, "Linear", 1 + drv_edge, 1 + cmp_edge, iteration);
				if ( datalog_tweak (buf) == false ) result = false ;

				srch.lo_limit = 0;
				srch.hi_limit = 20e-9;
				srch.lsb = sv_lsb;
				srch.search_type = RT_BINARY;
				srch.low_pass = FALSE;
			}
			else
			{
				srch.lo_limit = -pulse / 2; /* Aim for the middle of a shrunken pulse */
				srch.hi_limit = pulse / 2;
				srch.low_pass = FALSE;
			}
			pRT->w_rt_search (&srch); /* find offset times */
			sum_vec (buf, offset_times);	/* offset_times += buf */

			my_printf( hdr3, "Binary", 1 + drv_edge, 1 + cmp_edge, iteration);
			if ( datalog_tweak(offset_times) == false ) result = false ;
			sum_vec (offset_times, sum); /* sum += offset_times */
		}
		for (j=0; j < MAX_CH_QTY; ++j)
			base[cmp_edge][j] = sum[j] / 3;	/* base[] = sum / 3 */
		if ( cmp_edge ==(unsigned int) T1 && drv_fmt == RT_FMT_DH )
			riseStepDrift.push_back(lavr(cd_vplist.get()[0],base[cmp_edge]));
		wrAvgs2CalRam (sum, 3);				/* cal_ram = sum / 3 */
	}
	return result ;
}
/* Callback routine used to find the leading edge of the reflected pulse */
void 
CSCCompPulseACCal::pulse_lead_callback (U32 *fails)
{
	U32 j;
	double *width = widths_ptr;

	for (j = 1; j <= cd_vplist.get()[0]; ++j)
		load_time(cd_vplist.get()[j], 0, width_edge, compound_pulse_expect_time() + *width++);
	pRT->w_rt_pg_set_loop_ctr(OMNI, RT_LC0, PAT_LOOPS);
	pRT->w_rt_pg_start(OMNI, 0, RT_RST_PG | RT_RST_FP, 0);
	pRT->w_rt_tg_get_a_fcnt(cd_vplist.get(), fails);
}
static void
pulse_lead_cb(U32* fails)
{
	if (pCSCCompPulseACCal != NULL) pCSCCompPulseACCal->pulse_lead_callback (fails);
}
bool 
CSCCompPulseACCal::search_pulse (U32 drv_f, U32 cmp_f, const char *hdr3, double *widths)
{
	double sum[MAX_CH_QTY], times[MAX_CH_QTY], wid_buf[MAX_CH_QTY];
	SEARCH coarse, fine;
	unsigned int drv_edge, cmp_edge;
	RtTgFmt drv_fmt, cmp_fmt ;
	drv_fmt = (RtTgFmt)drv_f ; cmp_fmt = (RtTgFmt)cmp_f ;
	bool status = true ;
	
	if (widths) fill_vec(0, widths);
	for (drv_edge = (unsigned int)T1; drv_edge <= (unsigned int)T4; drv_edge++)
	{
		fill_vec (0, sum) ;		  /* sum = 0 */
		setup_search ((RtTgEdge)drv_edge, drv_fmt, &coarse, times);
		coarse.search_type = RT_PULSE; 
		coarse.lsb = MIN_REFLECTED_PULSE - REFLECTED_PULSE_JITTER; 
		setup_search ((RtTgEdge)drv_edge, drv_fmt, &fine, times);
		fine.hi_limit = 0; 
		fine.lo_limit = -10e-9; 
		for (cmp_edge = (unsigned int)T1; cmp_edge <=(unsigned int) T4; cmp_edge++){
			if ( drv_edge == cmp_edge ) continue ;
			fill_vec (0, times);	 /* times = 0 */
			compound_pulse_pattern (COM_PULSE_PULSE, drv_fmt, (RtTgEdge)drv_edge, cmp_fmt, (RtTgEdge)cmp_edge, -50e-9);
			
			my_printf( hdr3, "Linear", 1 + drv_edge, 1 + cmp_edge, iteration);
			pRT->w_rt_search (&coarse);
			sum_vec (offset_times, times); /* times += offset_times */
			if ( datalog_tweak(times) == false ) status = false ;

			my_printf( hdr3, "Fine Binary", 1 + drv_edge, 1 + cmp_edge, iteration);
			pRT->w_rt_search (&fine);
			sum_vec (offset_times, times); /* times += offset_times */
			if ( datalog_tweak(times) == false ) status = false;
			sum_vec (times, sum);  /* sum += times */
			if (widths) {
				pCSCCompPulseACCal = this ;
				if ( measure_width((RtTgEdge)cmp_edge, wid_buf, pulse_lead_cb, TRUE) == false ) status = false ;
				sum_vec(wid_buf, widths);
			}     
		}
		wrAvgs2CalRam (sum, 3);	 /* cal ram = sum / 3 */
	}
	if (widths) scale_vec(1.0 / 12, widths);
	return status ;
}

void
CSCCompPulseACCal::reportBaseLevels()
{
	my_printf("VRiseStep=%gV VNegPulse=%gV VFallStep=%gV VPosPulse=%gV\n"
		  ,VRiseStep,VNegPulse, VFallStep, VPosPulse );
}
bool
CSCCompPulseACCal::do_compound_deskew()
{

	int i ;
	bool status = true ;
	double 
		eh_base[4][MAX_CH_QTY],  el_base[4][MAX_CH_QTY], 
		pos_lead[MAX_CH_QTY], neg_lead[MAX_CH_QTY], 
		**lead;
	const double lead_skew = 100e-12;	/* Skew from the reflection of the leading edge */
	struct
	{
		bool  done;
		double width, *buf[4];
	} *ptr, list[]=
	{
		//done  width    buf0       buf1      buf2      buf3
		{false, 60e-9,  { NULL,     NULL,     NULL,     NULL     } },
		{false, 30e-9,  { NULL,     NULL,     NULL,     NULL     } },
		{false, 15e-9,  { NULL,     NULL,     NULL,     NULL     } },
		{false, 8e-9,   { NULL,     NULL,     NULL,     NULL     } },
		{false, 5e-9,   { NULL,     NULL,     NULL,     NULL     } },
		{false, 4.2e-9, { NULL,     NULL,     NULL,     NULL     } },
		{false, 4.2e-9, { NULL,     NULL,     NULL,     NULL     } },
		{false, 4.2e-9, { NULL,     neg_lead, NULL,     pos_lead } },
		{false, 3.5e-9, { neg_lead, neg_lead, pos_lead, pos_lead } },
		{false, 3.5e-9, { neg_lead, neg_lead, pos_lead, pos_lead } },
		{false, 3.5e-9, { neg_lead, neg_lead, pos_lead, pos_lead } },
		{false, 3.5e-9, { neg_lead, NULL,     pos_lead, NULL     } },
		{ TRUE }
	};
    
	riseStepDrift.clear();
	pRT->w_rt_init_drv_exp_cal();
	chans_out();
	pRT->w_rt_set_err_loop_same(RT_VP_ALL_CH,  (RtTgErrLoop)0);
	levels();
	for (i = T1; i <= T4; ++i)
		{ fill_vec(BASE, eh_base[i]); fill_vec(BASE, el_base[i]); }//what is this 40ns ?
	checkDatalogFile("DeskewCal");
	reportBaseLevels();
	for(iteration = 1, ptr = list; ptr->done != true ; ++ptr, iteration++)
	{
		lead =  ptr->buf;
		my_printf("Deskew Pass: %d Width: %.1f ns\n", iteration, ptr->width*1e9);
		
		/* Align each EH to the Average DH with the Rising Step. */
		ptestTag = "EHDH" ;
		my_printf( "Rising Step Pass %d %s\n", iteration, ptestTag.c_str());
		compare_levels(VOL_OUTWAY, VRiseStep);
		status = search_step(RT_FMT_DH, RT_FMT_EH,  "%s Search DH T%d EH T%d Pass %d \n", 
			ptr->width, eh_base, *lead++, lead_skew) && status;
//		if (result == false ) return false ;
		
		/* Align each DL to its EH with the negative pulse. */
		ptestTag = "DLEH" ;
		my_printf( "Negative Pulse Pass %d %s\n", iteration, ptestTag.c_str());
		compare_levels(VOL_OUTWAY, VNegPulse);
		status = search_pulse (RT_FMT_DL, RT_FMT_EH, "%s Search DL T%d EH T%d Pass %d \n", *lead++) && status;
//		if (result == false ) return false ;

		/* Align each EL to the Average DL with the falling step. */
		ptestTag = "ELDL" ;
		my_printf( "Falling Step Pass %d %s\n", iteration, ptestTag.c_str());
		compare_levels (VFallStep, VOH_OUTWAY);
		status = search_step(RT_FMT_DL, RT_FMT_EL,  "%s Search DL T%d EL T%d Pass %d \n", 
            ptr->width, el_base, *lead++, lead_skew) && status;
//		if (result == false ) return false ;

		/* Align each DH to its EL with the positive pulse */
		ptestTag = "DHEL" ;
		my_printf( "Positive Pulse Pass %d %s\n", iteration, ptestTag.c_str());
		compare_levels(VPosPulse, VOH_OUTWAY);
		status = search_pulse (RT_FMT_DH, RT_FMT_EL, "%s Search DH T%d EL T%d Pass %d \n", *lead++) && status;
//		if (result == false ) return false ;
		if ( shortCal && iteration >= 8 ) break ;
	} /* end of main loop */
	my_printf("Rise Step convergence for T1 drv, T2 cmp\n");
	for ( U32 drift = 0 ; drift < riseStepDrift.size() ; drift++ )
		my_printf("avr=%g\n", riseStepDrift[drift] );
	save_deskew(RT_FMT_DH);
	save_deskew(RT_FMT_DL);
	save_deskew(RT_FMT_EH);
	save_deskew(RT_FMT_EL);
	// my_printf("done saving, about to exit Compound Pulse AC Cal\n");
	CSC::DMD::VenusDieId dieID = pDPIN96->getVenusType ( 0 );
	pDPIN96->setAcCalVenusType ( dieID. getDieId ( ) );
	pDPIN96->setAcCalibratedState ( true );
	pDPIN96->saveAcCalibrationData();
	writeCalDataToDisk();
        return status ;
}
void
CSCCompPulseACCal::setInitDrvCalRam()
{
     pRT->w_rt_vp_set_vp(RT_VP_SYS_CH);
     pRT->w_K2writeOffset(OMNI, R_TG_CAL_RAM0, RT_FMT_DL, InitDrvCalRam); 
     pRT->w_K2writeOffset(OMNI, R_TG_CAL_RAM0, RT_FMT_DL+64, InitDrvCalRam);
     pRT->w_K2writeOffset(OMNI, R_TG_CAL_RAM0, RT_FMT_DH, InitDrvCalRam); 
     pRT->w_K2writeOffset(OMNI, R_TG_CAL_RAM0, RT_FMT_DH+64, InitDrvCalRam);

     pRT->w_K2writeOffset(OMNI, R_TG_CAL_RAM1, RT_FMT_DL, InitDrvCalRam); 
     pRT->w_K2writeOffset(OMNI, R_TG_CAL_RAM1, RT_FMT_DL+64, InitDrvCalRam);
     pRT->w_K2writeOffset(OMNI, R_TG_CAL_RAM1, RT_FMT_DH, InitDrvCalRam); 
     pRT->w_K2writeOffset(OMNI, R_TG_CAL_RAM1, RT_FMT_DH+64, InitDrvCalRam);

     pRT->w_K2writeOffset(OMNI, R_TG_CAL_RAM2, RT_FMT_DL, InitDrvCalRam); 
     pRT->w_K2writeOffset(OMNI, R_TG_CAL_RAM2, RT_FMT_DL+64, InitDrvCalRam);
     pRT->w_K2writeOffset(OMNI, R_TG_CAL_RAM2, RT_FMT_DH, InitDrvCalRam); 
     pRT->w_K2writeOffset(OMNI, R_TG_CAL_RAM2, RT_FMT_DH+64, InitDrvCalRam);

     pRT->w_K2writeOffset(OMNI, R_TG_CAL_RAM3, RT_FMT_DL, InitDrvCalRam); 
     pRT->w_K2writeOffset(OMNI, R_TG_CAL_RAM3, RT_FMT_DL+64, InitDrvCalRam);
     pRT->w_K2writeOffset(OMNI, R_TG_CAL_RAM3, RT_FMT_DH, InitDrvCalRam); 
     pRT->w_K2writeOffset(OMNI, R_TG_CAL_RAM3, RT_FMT_DH+64, InitDrvCalRam);

}
bool
CSCCompPulseACCal::AcCal() 
{
	shortCal = (strcmp(dpin96PN, "5450"))?true : false ;
	shortCal = false ; //allows bypass of last iterations in call loop
	GetAnswer("Please Mount AC Cal Load Board", keDlgType_OK, keDC_OK);
	allPins = pDPIN96->getVPM()->getBoardAll();
	pRT->w_rt_init_cal_ram();
	setInitDrvCalRam();
	return do_compound_deskew();
};
void
CSCCompPulseACCal::initForAcCalLoadBoard()
{
	traceLength = IF_TRACE_LENGTH ; //init value to old D10 Ac Cal3 load board
	LdbdEeprom ldbd_eeprom;
	LoadBoardAccalEeprom AE;

	AE.read_Accal_Eeprom(LoadBoardAccalEeprom::PnSn, ldbd_eeprom);
	switch ( AcCalLBpartNum = ldbd_eeprom.partNumber){
		case Accal3PnDash20:
			traceLength = IF_DSH20_TRACE_LENGTH ;
			break;
        	default:
		case Accal3PnNative:
        	case Accal3PnFT:
        	case Accal3PnProbe:
        	case Accal3PnD40:
        		traceLength = IF_TRACE_LENGTH ;
			break;
	}
	if( m_TraceLength != -1 )
		traceLength = m_TraceLength ;
}
void CSCCompPulseACCal::UpdateCharParams()
{
	bool status ;
	int temp ;
	double floatparam ;
	status = false ; status = DiagSupportLib::GetCharParameter("AC_CAL/Compound_Pulse_AC_CAL/VRiseStep", floatparam );
	if ( status == true && floatparam != -100 ) VRiseStep = floatparam ;
	status = false ; status = DiagSupportLib::GetCharParameter("AC_CAL/Compound_Pulse_AC_CAL/VFallStep", floatparam );
	if ( status == true && floatparam != -100 ) VFallStep = floatparam ;
	status = false ; status = DiagSupportLib::GetCharParameter("AC_CAL/Compound_Pulse_AC_CAL/VPosPulse", floatparam );
	if ( status == true && floatparam != -100 ) VPosPulse = floatparam ;
	status = false ; status = DiagSupportLib::GetCharParameter("AC_CAL/Compound_Pulse_AC_CAL/VNegPulse", floatparam );
	if ( status == true && floatparam != -100 ) VNegPulse = floatparam ;
	status = DiagSupportLib::GetCharParameter("AC_CAL/Compound_Pulse_AC_CAL/DrvInitCalRam", temp );
	InitDrvCalRam = (U32)temp ;
	if ( status == false ||  temp == -1 )
		InitDrvCalRam = (M_TG_CAL_RAM+1)/4 + 0x100 ;
	if (DiagSupportLib::GetCharParameter("AC_CAL/Compound_Pulse_AC_CAL/TraceTweak", floatparam ))
		trace_tweak = floatparam * 1e-12;
	if (DiagSupportLib::GetCharParameter("AC_CAL/Compound_Pulse_AC_CAL/ComparatorTerminationTime", floatparam ))
		term_tweak = floatparam * 1e-12;


	if( !DiagSupportLib::GetCharParameter("AC_CAL/Compound_Pulse_AC_CAL/TraceLength", m_TraceLength ) )
		m_TraceLength = -1;

	if( !DiagSupportLib::GetCharParameter("AC_CAL/Compound_Pulse_AC_CAL/OverrideLevels", m_OverrideLevels ) )
		m_OverrideLevels = 0;
}

void
CSCCompPulseACCal::getParams()
{
	CSCDynamicFormatLogic::getParams();
	if ( TermMidVoltage )
    {
        VRiseStep = VFallStep = V_SWING /2;
        VPosPulse = 3 * V_SWING / 4;
        VNegPulse = V_SWING / 4;
    }
    else
    {
        VRiseStep = V_RISE_STEP ;
        VFallStep = V_FALL_STEP ;
        VPosPulse = V_POS_PULSE ;
        VNegPulse = V_NEG_PULSE ;
    }

}
void
CSCCompPulseACCal::OverrideLevels()
{
    // If we use the Venus chips termination voltage feature with the voltage set at the 
    //as opposed to the theoretical development of levels in Kurt's original version
	//the override levels come from scanning plots, i.e - empirically.
	//the override levels are picked for a dpin/calLB pair.
	int basePN ;
	double VpathRes, posPulseOverShoot,negPulseUnderShoot ;

	dpin96PN[0] = '\0' ;
	const char* szPartNumber = GetPartNumber(iSlot);
	//strncpy(dpin96PN, &szPartNumber[4], 4 );
	if (strlen(szPartNumber) > 4)
	{
		dpin96PN[0] = szPartNumber[4];
		dpin96PN[1] = szPartNumber[5];
		dpin96PN[2] = szPartNumber[6];
		dpin96PN[3] = szPartNumber[7];
		dpin96PN[4] = '\0' ;
	}
	basePN = atoi(dpin96PN) ;
	if ( m_OverrideLevels == 0 ) return ;
	//These numbers are default
	//belong to 7498-10 running on a 5450 dpin96
	VpathRes = 0.17 ;
	posPulseOverShoot = 0.076 ;
	negPulseUnderShoot = .05 ;
	switch ( AcCalLBpartNum ) {
	case Accal3PnDash20:
		switch ( basePN ) { //dpin type 16/32M
		default:
		case 5450 :
			VpathRes = 0.423 ;
			posPulseOverShoot = 0.08 ;
			negPulseUnderShoot = .12 ;
			break;
		case 7419:
			VpathRes = 0.423 ;
			posPulseOverShoot = 0.08 ;
			negPulseUnderShoot = .12 ;
			break;
		}
		break;
	default:
	case Accal3PnNative:
		switch ( basePN ) {
		default:
		case 5450 :
			VpathRes = 0.17 ;
			posPulseOverShoot = 0.076 ;
			negPulseUnderShoot = .05 ;
			break;
		case 7419:
			VpathRes = 0.17 ;
			posPulseOverShoot = 0.076 ;
			negPulseUnderShoot = .05 ;
			break;
		}
		break;
	case Accal3PnFT:
	case Accal3PnProbe:
	case Accal3PnD40:
		break;
	}
	VRiseStep = ( V_SWING -  VpathRes ) / 2.0 ;
	VFallStep =  ( V_SWING - negPulseUnderShoot + VpathRes ) / 2.0 ;
	VPosPulse = ( V_SWING / 2.0  + posPulseOverShoot + VpathRes ) / 2.0 ; 
	VNegPulse = ( V_SWING - VpathRes + V_SWING/2.0 - negPulseUnderShoot ) /2.0;	
}

teDiagResult 
CSCCompPulseACCal::Test ()
{
	bool testPassed = true;
    try {
	    initForAlltestRuns(); 
	    getParams();
	    initForAcCalLoadBoard();
	    OverrideLevels();
	    testPassed = AcCal();
	    if ( datalogFileP ) { fclose(datalogFileP); datalogFileP = NULL ; }
    } catch ( Diag::MaxFailAbortTestException e ) {
	;
    } catch ( Diag::AbortTestException e ) {
	cleanup ( );
	return keCalDiagAborted;
    } 
    cleanup ( );
    m_strStrm << endl << " CSCCompPulseACCal " 
	      << ( testPassed ? " Passed " : " Failed " )
	      << endl;
    m_displayUtil->logOutPut ( m_strStrm );
    return testPassed ? keCalDiagPass : keCalDiagFail;
}

int CSCCompPulseACCal::runTask()
{
   ::teDiagResult result(keCalDiagPass);
   if(!GetTargetLocation(&iSlot)) {
       // React on missing slot information (theoretically, this cannot happen)
       m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
       m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
       return keTR_ABORTED;
   }

   const char* taskName = "Compound Pulse AC Cal";
   m_dlog->DLogTestTitle(taskName);

   setDCInterface(this) ;
   try {
      Dpin96_init(iSlot, 0);   // gets a board handle for slot:mod and hooks
      result = Test();
      Diag_cleanup();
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

void CSCCompPulseACCal::registerTask()
{
    // Register("Compound Pulse AC Cal",
          // keTSKTYPE_DIAGNOSTICS,
          // ((std::string(__FILE__) + std::string(__func__)).c_str()),
          // "REV000",
          // // description:
          // "Channel to Channel Deskew without external equipment");
    // DeclareTargetType(keInstrumentType_DPin96);
}
