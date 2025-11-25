/**********************************************************************
 * Module:	CSCScanReflectedWave.cpp                                              
 *                                                                    
 * Author:	Ovi Chitayat, ported from Kurt Bunce's Kalos code
 *		Copyright 2007, Credence Systems Corporation              
 *                                                                    
 * Purpose:	Charaterize wave forms seen by OMNI's compare inputs. 
 *                                                                     
 * Notes:	
 **********************************************************************/

#include <iostream>
#include <math.h>


#include <string>
#include <map>
#define SPE_CONTROLLER_REV2
#include "cd_pg.h"
#include "map"
#include "CSCScanReflectedWave.h"
   #include <stdint.h>  //contains declaration for uint64_t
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
using namespace pate;

static CSCScanReflectedWave* pScanReflectedWave = NULL ;

CSCScanReflectedWave::CSCScanReflectedWave()
{
	setDCInterface(this) ;
	scan_loops = 256;
        prop_delay = 7.5 * 180e-12,	/* AC Cal Board Delay  */
	precondition = false;
	utilFset = 0 ;
	lowLimitOffset = 0 ;
	PulseWidthInNs = 10 ;
	ScanLoops = 0 ;
	plolim = 0.0 ;
	philim = 0.0 ;
	en_datalogIntoFile = 1;  // enable log file by default.
}
CSCScanReflectedWave::~CSCScanReflectedWave()
{

}
void CSCScanReflectedWave::Diag_cleanup()
{

}
static double fail_val ;
void 
CSCScanReflectedWave::scan_callback_eh (csc::UINT32 *fails)
{
	pRT->w_rt_pg_set_loop_ctr(OMNI, RT_LC0, scan_loops);
	for ( U32 i = 0 ; i < cd_vplist.get()[0] ; i++)
		if ( scan_levels[i] != fail_val )
			pDPIN96->setVOH( cd_vplist.get()[i+1], PE_LEVEL_RANGE, scan_levels[i] );
	//double pump just as delay until levels settle - crude, will re-visit
	pRT->w_rt_pg_start(OMNI, 0, RT_RST_PG | RT_RST_FP, 0);
	pRT->w_rt_pg_start(OMNI, 0, RT_RST_PG | RT_RST_FP, 0);
	pRT->w_rt_tg_get_a_fcnt(cd_vplist.get(), (U32*)fails);
}
void 
CSCScanReflectedWave::scan_callback_el (csc::UINT32 *fails)
{
	pRT->w_rt_pg_set_loop_ctr(OMNI, RT_LC0, scan_loops);
	for ( U32 i = 0 ; i < cd_vplist.get()[0] ; i++)
		if ( scan_levels[i] != fail_val )
			pDPIN96->setVOL( cd_vplist.get()[i+1], PE_LEVEL_RANGE, scan_levels[i] );
	//double pump just as delay until levels settle - crude, will re-visit
	pRT->w_rt_pg_start(OMNI, 0, RT_RST_PG | RT_RST_FP, 0);
	pRT->w_rt_pg_start(OMNI, 0, RT_RST_PG | RT_RST_FP, 0);
	pRT->w_rt_tg_get_a_fcnt(cd_vplist.get(), (U32*)fails);
}
void scan_cb_el(csc::UINT32 * fails )
{
	if (pScanReflectedWave==NULL) return ;
	pScanReflectedWave->scan_callback_el(fails);       
}
void scan_cb_eh(csc::UINT32 * fails )
{
	if (pScanReflectedWave==NULL) return ;
	pScanReflectedWave->scan_callback_eh(fails);       
}


void
CSCScanReflectedWave ::setup_pe(pe_levels& levels)
{

    const double  range = levels.range ; // 8.0;
    const double   vih = levels.vih ;
    const double   vil = levels.vil;
    const double   vo = levels.voh ;
    int nullPins = dpin96::IC_VPM_SYS_NULL;

    int allPins = pDPIN96->getVPM()->getBoardAll(); 
    check_bi_fifo_busy(10);
    pRT->w_rt_vp_set_vp(RT_VP_ALL_CH);
    pRT->w_K2write(IC0, R_IC_CH_REG, allPins);

    pDPIN96->setVIHH( allPins, range, (vih + vil)/2 );
    pDPIN96->setVIH( allPins, range, vih );
    pDPIN96->setVIL( allPins, range, vil );
    pDPIN96->setVOH( allPins, range, vo );
    pDPIN96->setVOL( allPins, range, vo );
    pDPIN96->disableVClamp( allPins );

    pRT->w_rt_vp_set_vp(RT_VP_NULL);
    pRT->w_K2write(IC0, R_IC_CH_REG, nullPins);
}
#define MAX_SAMPLES	3000
static double allSamples[N_BOARD_CHNL][MAX_SAMPLES] ;
void
CSCScanReflectedWave::storeData(U32 sample)
{
	U32 chan, chans = cd_vplist.get()[0] ;
	if ( sample >= MAX_SAMPLES ) {
		my_printf("CSCScanReflectedWave::storeData overflow for sample %ld\n", sample);
		return;
	}
	for ( chan=0;chan<chans;chan++)
		allSamples[chan][sample] = scan_levels[chan] ;
}
void
CSCScanReflectedWave::write_file(U32 samples, double start, double step, char* hdr)
{
	FILE* fp = datalogFileP;
	U32 sample, chan, chans = cd_vplist.get()[0] ;
//  char buf[400] ;
//  sprintf(buf, "/csc/proj/Diamond/PROJECTS/DPIN-Accuracy-Improvement/ToolsRawData/ScanWave/ScanWave%d%s_%s.txt", iSlot, serialNum.c_str(),dateTimeStr() );
//  fp = fopen(buf, "w" );
	if ( fp == NULL ) { my_printf("No Datalog File\n"); return ;}
	fprintf(fp, hdr); fprintf(fp,"\n");
	fprintf(fp, "Time[ns]\t");
	for (chan = 0 ; chan < chans ; chan++) {
		fprintf(fp,"CH%2u\t",cd_vplist.get()[1+chan]%n_board_chnl);//32_to_64_porting
	}
	fprintf(fp,"\n");
	for (sample = 0 ; sample < samples; sample++) {
		fprintf(fp, "%g\t", start+step*sample);
		for (chan = 0 ; chan < chans ; chan++) {
			fprintf(fp,"%g\t",allSamples[chan][sample]);
		}
		fprintf(fp,"\n");
	}
//	fclose(fp);
}
bool 
CSCScanReflectedWave::scan_waveform (CdCpPattern pat, RtTgFmt drv_fmt, RtTgFmt cmp_fmt, const char *heading)
{
	static char s[200] ;
	pe_levels levels = { PE_LEVEL_RANGE, 2.0, 0.0, 0.5, 0.5 } ;
	bool status(true);
	U32 sample, samples ;
	double time, timestep ;
	double 
		lolim = COMPULSE_ACTIVE_TIME - 2.5e-9 + lowLimitOffset * 1e-9, 
		hilim = 10e-9 + lolim, 
		pulse = PulseWidthInNs * 1e-9,
		vout_way;
	// U32 j, jmax ;
	SEARCH srch;
	ASSERT (*cd_vplist <= MAX_CH_QTY);
	scan_loops = 2 * ScanLoops;
	if (scan_loops == 0) scan_loops = 256;
	if (pulse < 1e-9) pulse = 0.75 * COMPULSE_ACTIVE_TIME;
	levels.vih = vih ; levels.vil = vil ;
	setup_pe(levels);
	chans_out();
	pDPIN96->loadAcCal();
	if ( getCalValuesFromRecentCompPulsACCal == true ) {
		readCalDataFromDisk(); //if the file is there, it will be read
		writeCalRam(); //recent comp pulse cal data to be used.
	}
	pRT->w_rt_set_err_loop_same(RT_VP_ALL_CH,  (RtTgErrLoop)0);
	pDPIN96->loadPateDataByPin( RT_VP_ALL_CH, A_PE_PPMU_EXT_F_S, En_Ext_Force_Off | En_Ext_Sense_Off );
	srch.search_type = RT_BINARY;       
	srch.vplist      = cd_vplist.get();    
	srch.lo_limit    = -0.5;
	srch.hi_limit    = 6.5;          
	srch.lsb         = 2e-3;         
	srch.rule        = scan_loops / 2;          
	fail_val = srch.fail_val    = 12.0;         /* Wraps around to zero volts */
	srch.search_val  = scan_levels;       
	switch (cmp_fmt)
	{
		case RT_FMT_EL:
			srch.low_pass =  FALSE;
			pScanReflectedWave = this ;
			srch.setup_run   = scan_cb_el ;
			vout_way = 7.0;
			pDPIN96->setVOH( allPins, PE_LEVEL_RANGE, vout_way );
			break;
		case RT_FMT_EH:
			srch.low_pass =  TRUE;
			pScanReflectedWave = this ;
			srch.setup_run   = scan_cb_eh;
			vout_way = -1.0;
			pDPIN96->setVOL( allPins, PE_LEVEL_RANGE, vout_way );
			break;
		default:  ASSERT (FALSE); return false;
	}
	compound_pulse_pattern(pat, drv_fmt, drv_edge, cmp_fmt, cmp_edge, -pulse);
	if ( ptimeStep < RtActivePeriod::Instance()->getActivePeriodLSB() ) timestep = RtActivePeriod::Instance()->getActivePeriodLSB() ;
	else timestep = ptimeStep ;
	if ( plolim > 1.0e-9 ) lolim = plolim ; 
	if ( philim > 1.0e-9 ) hilim = philim ;
	sprintf(s, "Scanning a %s from %gns to %gns in %gps steps drv=%s cmp=%s\n", 
		heading, lolim*1e9, hilim*1e9, timestep*1e12, 
		drv_fmt==RT_FMT_DL?"DL":"DH",
		cmp_fmt==RT_FMT_EL?"EL":"EH" );
	dlg_hdr(HDR1, s);
	samples = static_cast<U32>((hilim-lolim)/timestep) ;
    time = lolim;
	for ( sample=0 ; sample < samples; sample++ )
    {
		load_time(RT_VP_ALL_CH, 0, cmp_edge, time);	
        time += timestep;
//		dlg_hdr(HDR3, "Time = %6.2f ns", 1e9 * time);
		pRT->w_rt_search(&srch);
//		if ( pptest96(cd_vplist, scan_levels, srch.hi_limit, srch.lo_limit, "[V]") ) status = false ;
		storeData(sample);
	}
	write_file(samples, lolim*1e9, timestep*1e9, s);
	return status ;
}

bool 
CSCScanReflectedWave::scanWave (void)
{ 
	bool 
        status = true,
        pos = true, neg = true,
        tdr, pulse, step, eo;

	drv_edge = pos_pulse_drv ; cmp_edge = pos_pulse_exp ;
    if (GetAnswer("Scan Both Polarities?", keDlgType_YESNO, keDC_YES) == keDC_NO)
        if (GetAnswer("Scan Positive?", keDlgType_YESNO, keDC_YES) == keDC_YES)
            neg = false;
        else
            pos = false;
    tdr = keDC_YES == GetAnswer("Scan TDR?", keDlgType_YESNO, keDC_YES);
    pulse = keDC_YES == GetAnswer("Scan Reflected Pulse?", keDlgType_YESNO, keDC_YES);
    step = keDC_YES == GetAnswer("Scan compound Step?", keDlgType_YESNO, keDC_YES);
    eo = keDC_YES == GetAnswer("Scan with Even/Odd board?", keDlgType_YESNO, keDC_YES);
	checkDatalogFile("ScanWave");
    if (tdr)
    {
        GetAnswer("Remove any Load Boards for TDR", keDlgType_OK, keDC_OK);
        if (pos)
            if ( scan_waveform (COM_PULSE_PULSE, RT_FMT_DH, RT_FMT_EH, "Positive TDR") == false ) status = false ;
        if (neg)
            if ( scan_waveform (COM_PULSE_PULSE, RT_FMT_DL, RT_FMT_EL, "Negative TDR") == false ) status = false ;
    }
    if (pulse || step)
        GetAnswer("Install AC Calibration Load Board", keDlgType_OK, keDC_OK);
    if (pulse)
    {
        if (pos)
            if ( scan_waveform (COM_PULSE_PULSE, RT_FMT_DH, RT_FMT_EL, "Positive Pulse") == false ) status = false ;
        if (neg)
            if ( scan_waveform (COM_PULSE_PULSE, RT_FMT_DL, RT_FMT_EH, "Negative Pulse") == false ) status = false ;
    }
    if (step)
    {
        if (pos)
    		if ( scan_waveform (COM_PULSE_STEP,  RT_FMT_DL, RT_FMT_EL, "Falling Step"  ) == false ) status = false ;
        if (neg)
    		if ( scan_waveform (COM_PULSE_STEP , RT_FMT_DH, RT_FMT_EH, "Rising Step"   ) == false ) status = false ;
    }
    if (eo)
    {
       GetAnswer("Install Even/Odd Load Board", keDlgType_OK, keDC_OK);
        if (pos)
    		if ( scan_waveform (ODD_EVEN_STEP, RT_FMT_DH, RT_FMT_EH, "Rising Edge") == false ) status = false ; 
        if (neg)
    		if ( scan_waveform (ODD_EVEN_STEP, RT_FMT_DL, RT_FMT_EL, "Falling Edge")== false ) status = false ;
    }
	return status ;
}

// bool
// CSCScanReflectedWave::scanWave()
// {
//	return scan_positive_pulse();
// }
void
CSCScanReflectedWave::validate_edges()
{
	unsigned int tmpd, tmpe ;
	if (pos_pulse_drv == pos_pulse_exp) {
		pos_pulse_drv = T1 ; pos_pulse_exp = T2;
	}
	tmpd = (int)pos_pulse_drv ; tmpe = (int)pos_pulse_exp ;
	if (tmpd > 3 || tmpe > 3 ) {
		pos_pulse_drv = T1 ; pos_pulse_exp = T2;
	}
}

void CSCScanReflectedWave::UpdateCharParams()
{
    bool status(true);
	int temp ;
	double tempf;
	
	int fset ;
	///<SPR_128061> does not exist in the dcParams.xml
	traceLength = IF_TRACE_LENGTH ; status = DiagSupportLib::GetCharParameter("AC_CAL/Compound_Pulse_AC_CAL/TraceLength", traceLength );
	traceLength = 16660;
	///</SPR_128061>
	if (status == true ) traceLength = (traceLength==-1)?IF_TRACE_LENGTH:(traceLength==0)?IF_TRACE_LENGTH:(int)traceLength;
	status = DiagSupportLib::GetCharParameter("AC_VERIFY/Deskew_Cal/syncFset", fset );
	if ( status == true )   utilFset = (U32)fset ;
	fset = 0;
	utilFset = (U32)fset;
	status = DiagSupportLib::GetCharParameter("AC_VERIFY/Deskew_Cal/lowLimitOffsetInNs", lowLimitOffset );
	lowLimitOffset = 10.0;
	status = DiagSupportLib::GetCharParameter("AC_VERIFY/Deskew_Cal/PulseWidthInNs", PulseWidthInNs );
	PulseWidthInNs = 5.0;
	status = DiagSupportLib::GetCharParameter("AC_VERIFY/Deskew_Cal/ScanLoops", ScanLoops );
	ScanLoops = 0;
	status = DiagSupportLib::GetCharParameter("AC_VERIFY/Deskew_Cal/PosPulseDrvEdge", temp );
	if (status == true ) pos_pulse_drv = (RtTgEdge)(int)temp ;
	temp = 0;
	pos_pulse_drv = (RtTgEdge)(int)temp ;
	status = DiagSupportLib::GetCharParameter("AC_VERIFY/Deskew_Cal/PosPulseExpEdge", temp );
	if (status == true ) pos_pulse_exp = (RtTgEdge)(int)temp ;
	temp = 1;
	pos_pulse_exp = (RtTgEdge)(int)temp ;
	validate_edges();
	status = DiagSupportLib::GetCharParameter("AC_VERIFY/Deskew_Cal/vih", vih );
	if (status == false ) vih = 3.0 ;
	vih = 2.0;
	status = DiagSupportLib::GetCharParameter("AC_VERIFY/Deskew_Cal/vil", vil );
	if (status == false ) vil = 0.0 ;
	vil = 0.0;
	status = DiagSupportLib::GetCharParameter("AC_VERIFY/Deskew_Cal/lolim", tempf );
	if (status == true ) plolim = tempf * 1e-9;
	 tempf= 185;
	plolim = tempf * 1e-9;
	status = DiagSupportLib::GetCharParameter("AC_VERIFY/Deskew_Cal/hilim", tempf );
	if (status == true ) philim = tempf * 1e-9;
	 tempf= 225;
	philim = tempf * 1e-9;
	status = DiagSupportLib::GetCharParameter("AC_VERIFY/Deskew_Cal/timeStep", tempf );
	if (status == true ) ptimeStep = tempf * 1e-12;
	tempf = 100.0;
	ptimeStep = tempf * 1e-12;
	temp = -1 ; status = DiagSupportLib::GetCharParameter("AC_VERIFY/Deskew_Cal/ApplyCalValues", temp );
	if (status == true ) getCalValuesFromRecentCompPulsACCal = (temp==-1)?false:(temp==0)?false:true;
	temp = 0;
	getCalValuesFromRecentCompPulsACCal = (temp==-1)?false:(temp==0)?false:true;
}
void
CSCScanReflectedWave::getParams()
{

    CSCDynamicFormatLogic::getParams();

}
teDiagResult
CSCScanReflectedWave::Test ()
{
   bool testPassed = true;

//   try {
      std::vector<int> vSlot;
      DiagSupportLib::GetTargetLocation(vSlot);

      if(vSlot.size() < 1)
      {
         // React on missing slot information (theoretically, this cannot happen)
//         return keTR_ABORTED;
      }

      for (int i = 0; i < vSlot.size();++ i)
      {
         iSlot = vSlot[i];
         DiagSupportLib::SetSlotNumber(iSlot);

         Dpin96_init(iSlot, 0);   // gets a board handle for slot:mod and hooks
         UpdateCharParams();
         initForAlltestRuns(false); //configure for NO internal loop-back

         getParams();
         allPins = pDPIN96->getVPM()->getBoardAll();
         testPassed = scanWave();

      } 
      cleanup ( );
//   }
    /*m_strStrm << endl << " CSCScanReflectedWave " 
	      << ( testPassed ? " Passed " : " Failed " )
	      << endl;
    m_displayUtil->logOutPut ( m_strStrm );*/
    return testPassed ? keCalDiagPass : keCalDiagFail;
}

int CSCScanReflectedWave::runTask()
{
	UpdateCharParams();
   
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
   const char* taskName = "Scan Wave";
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
   if ((result == keCalDiagPass))  {
      return(keTR_PASSED);
   }
   else {
      return(keTR_FAILED);
   }
}

void CSCScanReflectedWave::registerTask()
{
    // Register("Scan Wave",
          // keTSKTYPE_DIAGNOSTICS,
          // ((std::string(__FILE__) + std::string(__func__)).c_str()),
          // "REV000",
          // // description:
          // "plot reflected wave form seen by OMNI's compare inputs");
    // DeclareTargetType(keInstrumentType_DPin96);
}
