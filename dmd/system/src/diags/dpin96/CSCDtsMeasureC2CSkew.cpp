/**********************************************************************
 * Module:	CSCDtsMeasureC2CSkew.cpp
 *
 * Author:	Ovi Chitayat
 *		Copyright 2007, Credence Systems Corporation
 *
 * Purpose:	This module contains code that uses the Wavecrest DTS2070/75
 * 		to measure channel to channel deskew. The reference is the OMNI's
 *		Utility channel. Originally this used a relay load board. Such board is
 *		yet to exist in Diamond.
 *
 * Notes:	This code is a port from Kalos
 **********************************************************************/

#include <iostream>
#include <math.h>


#include <string>
#include <map>
#define SPE_CONTROLLER_REV2
#include "cd_pg.h"
#include "CSCAbortTestException.h"
#include "map"
#include "CSCDtsMeasureC2CSkew.h"



static char selectionMessage[] =
"Yes:Retry Slot %d channel %d      No:Continue To Next Channel       Cancel:Exit data Collection ";


using namespace csc;
using namespace std;
using namespace CSC::Diag;
using namespace dpin96 ;
using namespace csc_rt ;


#define DIS_EDGE ((RtTgFmt)0x40)



CSCDtsMeasureC2CSkew::CSCDtsMeasureC2CSkew()
{
	setDCInterface(this) ;
	getCalValuesFromRecentCompPulsACCal = true ;
}
CSCDtsMeasureC2CSkew::~CSCDtsMeasureC2CSkew()
{

}
void CSCDtsMeasureC2CSkew::Diag_cleanup()
{

}


void
CSCDtsMeasureC2CSkew::timingAndFormats(U32 chan, RtTgEdge edge, RtTgFmt fmt)
{
	U32 chn[] = {1, 0};
	U32 ref_chan[] = {1, REF_CHAN};
	char EdgeStr[80], FmtStr[80];

	chn[1] = chan ;
	//clear all
	setup_fset(CdTgAllCh,0, RT_FMT_DL, RT_FMT_DL, RT_FMT_DL, RT_FMT_DL);
	setup_tset(CdTgAllCh,0, Period, 0.0, .250*Period, .500*Period, .750*Period);
	//reset ref chan
	setup_fset(ref_chan,0, RT_FMT_DH, RT_FMT_DL, RT_FMT_DL, RT_FMT_DL);
	setup_tset(ref_chan,0, Period, .500*Period  - REF_SHIFT + RtActivePeriod::Instance()->getActivePeriodLSB(), 0.0, 0.0, 0.0);
	if ( chan == REF_CHAN ) return ;
	switch ( edge ) {
	case T1 :
		strcpy(EdgeStr,"T1");
		setup_fset(chn,0, fmt, (fmt==RT_FMT_DL)?RT_FMT_DH:RT_FMT_DL, fmt, fmt);
		setup_tset(chn,0, Period, .500*Period+RtActivePeriod::Instance()->getActivePeriodLSB(), 0.0, .750*Period, .750*Period);
		break;
	case T2 :
		strcpy(EdgeStr,"T2");
		setup_fset(chn,0, (fmt==RT_FMT_DL)?RT_FMT_DH:RT_FMT_DL, fmt, fmt, fmt);
		setup_tset(chn,0, Period, 0.0, .500*Period+RtActivePeriod::Instance()->getActivePeriodLSB(), .750*Period, .750*Period);
		break;
	case T3 :
		strcpy(EdgeStr,"T3");
		setup_fset(chn,0, fmt,  fmt, fmt, (fmt==RT_FMT_DL)?RT_FMT_DH:RT_FMT_DL);
		setup_tset(chn,0, Period, .750*Period, .750*Period, .500*Period+RtActivePeriod::Instance()->getActivePeriodLSB(), 0.0);
		break;
	case T4 :
		strcpy(EdgeStr,"T4");
		setup_fset(chn,0, fmt,  fmt, (fmt==RT_FMT_DL)?RT_FMT_DH:RT_FMT_DL, fmt);
		setup_tset(chn,0, Period, .750*Period, .750*Period, 0.0, .500*Period+RtActivePeriod::Instance()->getActivePeriodLSB());
		break;
	}
	switch ( fmt ) {
		default:
		case RT_FMT_DH :
			strcpy(FmtStr, "DH");
			break;
		case RT_FMT_DL :
			strcpy(FmtStr,"DL");
			break;
		case RT_FMT_DZ:
			strcpy(FmtStr,"DZ");
			break;
	}
	my_printf("\t%s %s", EdgeStr, FmtStr );
}

void
CSCDtsMeasureC2CSkew::setup_uram()
{
	pRT->w_rt_vp_set_vp(RT_VP_SYS_CH);
	pRT->w_rt_asm_init(TRUE);
	pRT->w_rt_asm_uram("    eset=0");
	pRT->w_rt_asm_uram("L1: eset=0");
	pRT->w_rt_asm_uram("    eset=0 goto L1");
	pRT->w_rt_asm_uram("    eset=0 stop");
	if (pRT->w_rt_asm_load(OMNI,0)==ERROR)
		my_printf("%s%::setup_uram: asm_load error\n",__FILE__);
	return;
}


void
CSCDtsMeasureC2CSkew::dts_levels(U32 chan, RtTgFmt f)
{

	int nullPins = dpin96::IC_VPM_SYS_NULL;
	double range = 8.0 ;
	int allPins = pDPIN96->getVPM()->getBoardAll();
	check_bi_fifo_busy(10);
	pRT->w_rt_vp_set_vp(RT_VP_ALL_CH);
	pRT->w_K2write(IC0, R_IC_CH_REG, allPins);

	if ( f == RT_FMT_DZ ){
	}
	pDPIN96->setVIH( allPins, range, DTS_VIH );
	pDPIN96->setVIL( allPins, range, DTS_VIL );
	pDPIN96->setVOH( allPins, range, 0 );
	pDPIN96->setVOL( allPins, range, 0 );
	pDPIN96->disableVClamp( allPins );

	pDPIN96->setVIH( chan, range, DTS_VIH );
	pDPIN96->setVIL( chan, range, DTS_VIL );

	pRT->w_rt_vp_set_vp(RT_VP_NULL);
	pRT->w_K2write(IC0, R_IC_CH_REG, nullPins);
}

bool
CSCDtsMeasureC2CSkew::initFile()
{

	int i, ref_value ;
	char buf[400] ;
	sprintf(DeskewData, "/csc/proj/Diamond/PROJECTS/DPIN-Accuracy-Improvement/ToolsRawData/C2Cskew/DtsC2CSkew%d%s_%s.txt", iSlot, serialNum.c_str(),dateTimeStr().c_str() );
	fp = fopen(DeskewData, "w" );
	if ( fp == NULL ) { my_printf("could not fopen %s\n", DeskewData); return false ; }

	sprintf(DeskewData,"\nSlot %d serial number %s\n", iSlot, serialNum.c_str() );
	dualOut(fp, DeskewData);
	strcpy(DeskewData, "\tT1DH\t\t\t\t\t\t\t\tT1DL\t\t\t\t\t\t\t\tT2DH\t\t\t\t\t\t\t\tT2DL\t\t\t\t\t\t\t\t");
	dualOut(fp, DeskewData);
	strcpy(DeskewData, "T3DH\t\t\t\t\t\t\t\tT3DL\t\t\t\t\t\t\t\tT4DH\t\t\t\t\t\t\t\tT4DL\n");
	dualOut(fp, DeskewData);
	strcpy(DeskewData, "MEASURE");
	for (  i = 0 ; i < 8 ; i++ )
		strcat(DeskewData,"\tAVERAGE\tJITTER\tMIN\tMAX\t\t\t\t");
	strcat(DeskewData,"\n");
	dualOut(fp, DeskewData);
	strcpy(DeskewData, "CH0-REF ");
	ref_value = static_cast<int>(REF_SHIFT * 1e12);
	sprintf(buf, "\t%d \t%d \t%d \t%d\t\t\t\t",ref_value,ref_value,ref_value,ref_value);
	for ( i = 0 ; i < 8 ; i++ )
		strcat(DeskewData,buf);
	dualOut(fp, DeskewData);
	return true ;
}
void
CSCDtsMeasureC2CSkew::connect(int chan)
{
	char msg[256];

	sprintf(msg,"Connect tester channel %d to DTS CH2", chan%n_board_chnl );
	GetAnswer(msg,keDlgType_OK, keDC_OK);
}
DTS_STATUS
CSCDtsMeasureC2CSkew::dtsInitDsk(int measurements, double threshold )
{
	DTS_STATUS status ;
	pRT->w_rt_pg_stop() ;
	pDts->dtsInit("DEV0");
	status =  pDts->dts_setup(TPDPP, measurements, threshold, threshold) ;
	return status ;
}
// int
// CSCDtsMeasureC2CSkew::setDtsMode(DtsMode mode)
// {
//     DTS_STATUS status = DTS_OK ;
//     switch ( mode ) {
//         default :
//             return 1 ;
//             break;
//         case PWP :
//             status=pDts->dtsTalk(":SYST:MAC/PW+/1/AUT/STAR/50 50");
//             status|=pDts->dtsTalk(":SYST:ARM///ARM1/ARM2///POS/POS/1/2");
//             break;
//         case PWN :
//             status=pDts->dtsTalk(":SYST:MAC/PW-/1/AUT/STAR/50 50");
//             status|=pDts->dtsTalk(":SYST:ARM///ARM1/ARM2///POS/POS/1/2");
//             break;
//         case TPDPP :
//             status=pDts->dtsTalk(":SYST:MAC/TPD++/BOTH/AUT/STOP/50 50");
//             status|=pDts->dtsTalk(":SYST:ARM/AUTO/STOP/ARM1/ARM2///POS/POS/1/1");
//             break;
//         case TPDPM :
//             status=pDts->dtsTalk(":SYST:MAC/TPD+-/BOTH/AUT/STOP/50 50");
//             status|=pDts->dtsTalk(":SYST:ARM/AUTO/STOP/ARM1/ARM2///POS/NEG/1/1");
//             break;
//     }
//
//     status |= pDts->dtsTalk ( ":CHANSTAR:LEV+0.5");
//     status |= pDts->dtsTalk ( ":CHANSTOP:LEV+0.5");
//     if ( status ) return 1 ;
//     return 0 ;
// }
DTS_STATUS
CSCDtsMeasureC2CSkew::setDtsMeasure(RtTgFmt fmt)
{
	char s[256] ;
	DTS_STATUS status ;
	if ( ( status = pDts->dtsSetTriggerLevels(0.25*DTS_DSK_PTOP,0.25*DTS_DSK_PTOP) ) ){
		sprintf(s, "dtsSetTriggerLevel failed err code %d", status);
		my_printf(s);
		return status ;
	}
	switch ( fmt ) {
		default:
		case RT_FMT_DH :
			if ( pDts->dts_setMode(TPDPP, pDts->UtilThreshold(), DTS_DESKEW_THRESHOLD) ) {
			       my_printf("dtsSetModeTPDPP failed");
			       return 1 ;
			}
			break;
		case RT_FMT_DZ :
			if ( pDts->dts_setMode(TPDPP, pDts->UtilThreshold(), DTS_DESKEW_THRESHOLD) ) {
				my_printf("dtsSetModeTPDPP failed");
				return 1 ;
			}
			break;
		case RT_FMT_DL :
			if ( pDts->dts_setMode(TPDPM, pDts->UtilThreshold(), DTS_DESKEW_THRESHOLD) ) {
				my_printf("dtsSetModeTPDPM failed");
				return 1 ;
			}
			break;
	}
	return 0;
}
void
CSCDtsMeasureC2CSkew::dualOut(FILE* fp, char* buf)
{
	fprintf(fp, buf);
	my_printf(buf);
}
int
CSCDtsMeasureC2CSkew::tst_measure_deskew(int chan)
{
	//skipping HZ for now - not sure if diamond has iloads to sink/source line
	static RtTgFmt tstFmts[] = {RT_FMT_DH, RT_FMT_DL, DIS_EDGE, RT_FMT_DZ };
	struct dtsMeasurements dtsMeasureData ;
	RtTgEdge edge;
	int i, t ;
	pRT->w_rt_vp_set_vp(chan);
	sprintf(DeskewData,"\nCH%d ",chan%n_board_chnl);
	dualOut(fp, DeskewData);
	for ( t = T1 ; t <= T4 ; t++ ){
		edge = static_cast<RtTgEdge>(t);
		for ( i = 0 ; tstFmts[i] != DIS_EDGE ; i++ ){
			dts_levels(chan, tstFmts[i]);
			timingAndFormats(chan, edge, tstFmts[i]);

			if ( setDtsMeasure(tstFmts[i]) ) continue ;
			pDts->dts_find_pulse();
			if ( pDts->dts_start_measure_stop((tstFmts[i]==RT_FMT_DL)?TPDPM:TPDPP, dtsMeasureData, 10000 ) ) return 1;
			if ( fabs(dtsMeasureData.average) > 20.0e-9 ) return 1 ; //must be a bad reading...
			sprintf(DeskewData, "\t%20.10g\t%20.10g\t%20.10g\t%20.10g\t\t\t\t ",
				dtsMeasureData.average  * 1.0e+12 ,
				dtsMeasureData.jitter  * 1.0e+12 ,
				dtsMeasureData.minimum * 1.0e+12 ,
				dtsMeasureData.maximum * 1.0e+12 );
			dualOut(fp, DeskewData);
		}
	}
	return 0 ;
}

bool
CSCDtsMeasureC2CSkew::dts_measure_deskews()
{
	char msg[256] ;
	int i=0, chans=0;
	chans = cd_vplist.get()[0] ;
	GetAnswer("Make sure DTS is powered on and connected",keDlgType_OK, keDC_OK) ;
	if ( dtsInitDsk(512, 0.25*DTS_DSK_PTOP ) ){ //512 measurements, trigger at .5V
		sprintf(msg, "DTS Failed to initialize Slot %d", iSlot );
		GetAnswer(msg,keDlgType_OK, keDC_OK) ;
		return false ;
	}
	else {
		sprintf(msg, "Mount Load Board onSlot %d and connect chan %d to DTS CH1", iSlot, REF_CHAN%n_board_chnl );//32_to_64 porting
		GetAnswer(msg,keDlgType_OK, keDC_OK) ;
	}
	chans_out();
	setup_uram();
	dts_levels(REF_CHAN, RT_FMT_DH);
        pRT->w_rt_set_err_loop_same(RT_VP_ALL_CH,  (RtTgErrLoop)0);
	pDPIN96->loadAcCal();
	if ( getCalValuesFromRecentCompPulsACCal == true ) {
		readCalDataFromDisk(); //if the file is there, it will be read
		writeCalRam(); //recent comp pulse cal data to be used.
	}
	timingAndFormats(REF_CHAN, T1, RT_FMT_DH);
	if ( initFile() == false ) {
		my_printf("failed to open a file in %s:CSCDtsMeasureC2CSkew",__FILE__);
		return false;
	}
	for ( i = 1 ; i < chans ; i++ ){
		int chan = cd_vplist.get()[i+1] ;
		connect (chan);
		while ( tst_measure_deskew(chan) ) {
			pRT->w_rt_pg_stop() ;
			sprintf(msg,selectionMessage, iSlot, chan%n_board_chnl );
			switch (GetAnswer(msg,keDlgType_YESNOCANCEL, keDC_YES) ){
			case keDC_CANCEL :
				goto qexit ;
				break;
			case keDC_YES :
				break ;
			default:
			case keDC_NO :
				goto nextchan ;
				break;
			}
		}
nextchan:
		my_printf("next channel\n");
	}
qexit:
	fclose(fp);
	pDts->dtsClose();
	return true ;
}

teDiagResult
CSCDtsMeasureC2CSkew::Test ()
{
	bool testPassed = true;
	// if ( checkTP()) return keCalDiagPass ;
    try {
	    DeskewData = new char[10000] ;
	    if ( DeskewData == NULL ) {
		    my_printf("failed to acquire memory for DeskewData in %s", __FILE__);
		    return keCalDiagFail ;
	    }
	    initForAlltestRuns();
	    testPassed = dts_measure_deskews();
	    delete DeskewData ;
    } catch ( Diag::MaxFailAbortTestException e ) {
	;
    } catch ( Diag::AbortTestException e ) {
	cleanup ( );
	return keCalDiagAborted;
    }
    cleanup ( );
    m_strStrm << endl << " CSCDtsMeasureC2CSkew "
	      << ( testPassed ? " Passed " : " Failed " )
	      << endl;
    m_displayUtil->logOutPut ( m_strStrm );
    return testPassed ? keCalDiagPass : keCalDiagFail;
}
void
CSCDtsMeasureC2CSkew::getParams()
{
	int flag ;
	bool status ;
	flag = -1 ; status = GetIntParameter("AC_VERIFY/Deskew_Cal/ApplyCalValues", &flag);
	if (status == true ) getCalValuesFromRecentCompPulsACCal = (flag==-1)?false:(flag==0)?false:true;
}
int CSCDtsMeasureC2CSkew::runTask()
{
   ::teDiagResult result(keCalDiagPass);
   if(!GetTargetLocation(&iSlot)) {
       Trace("No slot information provided.\n", keDCTRACE_ALL);
       return keTR_ABORTED;
   }
   setDCInterface(this) ;
   try {
      Dpin96_init(iSlot, 0);   // gets a board handle for slot:mod and hooks  					    //up thr RT library
      pDts = new CSCDts(pRT) ;
      getParams();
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

void CSCDtsMeasureC2CSkew::registerTask()
{
    Register("DTS Measure C2C Skew",
          keTSKTYPE_DIAGNOSTICS,
          ((std::string(__FILE__) + std::string(__func__)).c_str()),
          "REV000",
          // description:
          "All Channels, all TGs in both rising and falling edges are measured against channel 0's rising edge");
    DeclareTargetType(keInstrumentType_DPin96);
}

