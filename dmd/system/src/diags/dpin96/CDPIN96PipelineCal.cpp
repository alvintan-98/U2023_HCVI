// file: CDPIN96PipelineCal.cpp

#include "CDPIN96PipelineCal.h"
#include "system/include/dc/dcTaskBase.h"
#include "CSCCaldiagInit.h"
#include "UtilImpl.h"
#include <string>

//<SPR_128261>
// added this undef for resolving redifinition conflict error: "H" redefined
// /vobs/source/include/user/UnitModifier.h:76:1:
// /vobs/dmd/system/include/services/CSCRT_DPIN96TimingGeneratorRT.h:62:1
#ifdef H
  #undef H
#endif
//</SPR_128261>


using namespace std;
using namespace csc_rt;
#define usleep(n) CSCUtilImpl::DMD_wait( ((double) (n)) * 1.0E-06 )

static int id_inc = 0;
/*-----------------------------------------------------------------------*/
#define rt_printf   printf

csc_rt::UINT CdTgAllCh[2] = {1, RT_VP_ALL_CH};
csc_rt::UINT CdTgSysCh[2] = {1, RT_VP_SYS_CH};
csc_rt::UINT CdTgOddCh[2] = {1, RT_VP_ODD_CH};
csc_rt::UINT CdTgEvenCh[2] = {1, RT_VP_EVEN_CH};
csc_rt::UINT UtilChans[3] = {2, RT_VP_UTIL_0, RT_VP_UTIL_1};

// constructor
CSCDPIN96PipelineCal::CSCDPIN96PipelineCal(TDpinCard *dpin, CTaskBase *task, unsigned int s)
   : m_dpin(dpin),
   chans(N_DPIN96_OMNI*(N_OMNI_CHNL+N_OMNI_UTCHNL)),
   m_DCInterface(task),
   m_slot(s)
{
   assert(m_dpin != 0);
   rt = m_dpin->getKalosRT();
   nvm = m_dpin->getNvm();
   m_calUtil = new CSCDCCalUtil();
   assert(rt != 0);
   assert(nvm != 0);
   assert(m_calUtil != 0);
   m_calUtil->set_name("DPIN96PipelineCal");
   m_calUtil->set_desc("Calibrate OMNI's pipelines (per channel).");

   chans = N_DPIN96_OMNI*N_OMNI_CHNL; //cd_vplist[0] ;
   for (int chan = 0 ; chan < chans+1 ; chan++ )
       vp[chan+1] = chan;
   vp[chans+1] = RT_VP_UTIL_0 ; vp[chans+2] = RT_VP_UTIL_1 ;
   vp[chans+3] = RT_VP_UTIL_2 ; vp[chans+4] = RT_VP_UTIL_3 ;
   chans += 4; vp[0] = chans;
}


// destructor
CSCDPIN96PipelineCal::~CSCDPIN96PipelineCal()
{
   if (m_calUtil != 0)  {
      delete m_calUtil;
      m_calUtil = 0;
   }
}


/*-----------------------------------------------------------------------*/
/*
 * CLK10_CLK2P5 calibration
 */
/*-----------------------------------------------------------------------*/
bool  CSCDPIN96PipelineCal::RunCal(bool f_disp)
{
    //rt_cal_10_2p5_init(ALL_OMNI);
    if (previewOnly())    return 0;

    m_calUtil->set_test_mode(CAL);
    bool result = false;

    try
    {
		for(;;)
		{
			result = calibrate(f_disp);
			store(result);
			load();
                        log_hardware(5);

			if(m_DCInterface->CheckState() == keCMD_STOP)
				throw keTR_ABORTED;

			//dump();
#if 1
			int ret = m_DCInterface->ReportMsrmntResult(result ? keTR_PASSED : keTR_FAILED);
			if (ret == keCMD_REPEAT_MEASUREMENT) {
				m_DCInterface->Trace("Repeating the measurement\n", keDCTRACE_TERSE);
				continue;
			}
			else if (ret == keCMD_STOP || ret == keCMD_MAX_FAIL) {

				throw keTR_ABORTED;
			}
			else
				break;
#else
			bool reset_pushed = DiagSupportLib::DiagUserReset();
			if (reset_pushed) {
				string str = DiagSupportLib::GetExternalName();
				str += " Interrupted by User\n";
				m_DCInterface->m_dlog->DLogTestMessage(1, str.c_str());
			}
#endif
		}
	}
	catch(teTaskResult taskResul)
	{
		result = false;
		string str = m_DCInterface->GetName();
		str += " : Aborted by User\n";
		m_DCInterface->m_dlog->DLogTestMessage(1, str.c_str());
	}

	m_dpin->setADCRelays(false, 0xFFFFFF);
	m_dpin->setCalBusFS(RT_VP_ALL_CH, false);
	m_dpin->setCalResRelays(false, 0xFF);
	m_dpin->setPPmuBankRelays(false, 0xFF);
	m_calUtil->enableDrivers( m_dpin );

	return result;
}
/*-----------------------------------------------------------------------*/
/*
 * CLK10_CLK2P5 verification
 */
/*-----------------------------------------------------------------------*/
bool  CSCDPIN96PipelineCal::RunVerify(bool f_disp)
{
    //rt_cal_10_2p5_init(ALL_OMNI);
    if (previewOnly())    return 0;

    m_calUtil->set_test_mode(VER);
    bool result = false;

    try
    {
        csc_rt::UINT
            sv[N_DPIN96_OMNI*(N_OMNI_CHNL+N_OMNI_UTCHNL)],
            *pt = sv ;
        int j;

        for (j = 1; j <= *vp; ++j)
        {
            rt->w_rt_vp_set_vp(vp[j]);
            *pt++ = rt->w_K2read(chan2Omni(vp[j]), R_TG_CLK10_2P5_CAL_VAL);
        }
//
//  	CSCCaldiagInit  *cdInit = new  CSCCaldiagInit();
//
//  	assert(cdInit);
//  	result = cdInit->init_one_board(m_slot);
//  	delete cdInit;
//
//         result = cal_2p5(ALL_OMNI, f_disp);
        result = calibrate(f_disp);
        pt = sv;
        for (j = 1; j <= *vp; ++j)
        {
            rt->w_rt_vp_set_vp(vp[j]);
            rt->w_K2write(chan2Omni(vp[j]), R_TG_CLK10_2P5_CAL_VAL, *pt++);
        }
        log_hardware(5);
    }
    catch(teTaskResult taskResul)
    {
            result = false;
            string str = m_DCInterface->GetName();
            str += " : Aborted by User\n";
            m_DCInterface->m_dlog->DLogTestMessage(1, str.c_str());
    }

    m_dpin->setADCRelays(false, 0xFFFFFF);
    m_dpin->setCalBusFS(RT_VP_ALL_CH, false);
    m_dpin->setCalResRelays(false, 0xFF);
    m_dpin->setPPmuBankRelays(false, 0xFF);
    m_calUtil->enableDrivers( m_dpin );

    return result;
}

/*-----------------------------------------------------------------------*/
//##ModelId=407C8D670290
bool CSCDPIN96PipelineCal::calibrate(bool f_disp)
{
	//rt_cal_10_2p5_init(ALL_OMNI);
	if (previewOnly())    return 0;
	//CSC::Diag::teDiagResult   result;

	CSCCaldiagInit  *cdInit = new  CSCCaldiagInit();
	assert(cdInit != 0);
	/*result =*/ cdInit->init_one_board(m_slot);
	delete cdInit;
	cdInit = 0;

	return(cal_2p5(ALL_OMNI, f_disp));
}

#if 0
/*****************************************************************************/
//##ModelId=407C8D6702D6
void CSCDPIN96PipelineCal::rt_cal_10_2p5_init(csc_rt::UINT omni)
{
	//	void rt_tg_init_vp();
	/**/rt_printf("\n Start clk_10_2p5_map_init()...\n");
	/* OMNI resret */
	rt->w_K2write(omni, R_OM_RST, 0);
	rt->w_K2write(omni, R_OM_RST, 1);
	rt->w_K2write(omni, R_OM_RST, 0);
	rt->w_K2write(omni, R_OM_RST, 0);
	rt->w_K2write(omni, R_OM_RST, 0);
	rt->w_K2write(omni, R_OM_RST, 0);
	rt->w_K2write(omni, R_OM_RST, 0);
	rt->w_K2write(omni, R_OM_RST, 0);
	rt->w_K2write(omni, R_OM_RST, 0);
	rt->w_K2write(omni, R_OM_RST, 0);
	rt->w_K2write(omni, R_OM_RST, 0);
	rt->w_K2write(omni, R_OM_RST, 0);
	/* vpin = 0; */
	rt->w_rt_vp_set_vp(0);
	/* init OMNI_VP_RAM */
	//	rt->w_rt_tg_init_vp();
	//OMNI_FIX_READ_B4_WRITE
}
#endif
/*-----------------------------------------------------------------------*/
//##ModelId=407C8D6702EA
void CSCDPIN96PipelineCal::pat_2p5(csc_rt::UINT omni)
{
	rt->w_rt_asm_init(TRUE);
	rt->w_rt_asm_uram("    eset=0 llc=125 lsegs=[0] ign");
	//	rt->w_rt_asm_uram("    eset=0 ign");
	//  rt->w_rt_asm_uram("    eset=0");
	rt->w_rt_asm_uram("L1: eset=0 sset=255"/*0xff*/);
	rt->w_rt_asm_uram("    eset=0 sset=0 goto L1 if [!LC0]");
	rt->w_rt_asm_uram("    eset=0 stop sset=0");
	if (rt->w_rt_asm_load(omni, 0) == -1) {
		rt_printf("CD_ERROR > _pat_2p5: pattern load error\n");
		return;
	}
	//rt->w_rt_asm_dump();
}

/* This function counts  eye opening width of the eye diagram for chan channel.
    It find's v and its surrounded '.' counts
    ....###.......V....####...
*/
int CSCDPIN96PipelineCal::eye_opening_width(int cval, int chan, string &v)
{
	for (int j = 1; j < 63; ++j)
	{
		bool
                    match = cval < 33760
                    ? (cval >> 5)== j
                    : (cval >> 15)== (j - 30);
		char c =  match ? 'V' : m_data[chan][j-1]==0 ? '.' : '#';
		v.push_back(c);
	}
	string::iterator it = find(v.begin(), v.end(), 'V');
	// didn't find V
	if (it == v.end())
	{
		return 0;
	}
	int eye_opening_value = 1;
	int Vindex = it - v.begin();

	for (int i = Vindex + 1; i< v.size(); ++i )
	{
		if(v[i] != '#')
		{
			++eye_opening_value;
		}else
		{
			break;
		}
	}

	for (int i = Vindex - 1; i>= 0; --i )
	{
		if(v[i] != '#')
		{
			++eye_opening_value;
		}else
		{
			break;
		}
	}

	return eye_opening_value;
}


static int maxValue = 0;
static int maxAllowedValue = 35;
#define VALID_RNG(x,y) (((x-y)>10)&&((x-y)<maxAllowedValue))
#define ERROR_VALUE 62
/*-----------------------------------------------------------------------*/
bool CSCDPIN96PipelineCal::data_log(int testID, int chan, int value, const char * comment)
{
	// this Dlog will write to stdf file
	return m_DCInterface->m_dlog->DLog(testID,
                                           DiagSupportLib::GetSlotNumber(),
                                           chan,
                                           value,
                                           TR_NO_FLOAT /* Not to show actual value*/,
                                           10,
                                           maxAllowedValue,
                                           DLOG_SCALE_AUTO,
                                           DLOG_UNIT_NONE,
                                           comment,
                                           0 /* numDigits */);
}
//##ModelId=407C8D6702FE
bool CSCDPIN96PipelineCal::cal_2p5(csc_rt::UINT omni, bool f_disp)
{

	int rng, maxrng, i, chan, testID = 0;
	unsigned int j;
	//int start_transition, end_transition, start_2nd_transition, end_2nd_transition ;
	csc_rt::UINT val, wr_val, wr_data[62] ;
	RtTgFmt f = (RtTgFmt)RT_FMT_DIS_EDGE ;
	int start1st, end1st ;
	int start2nd, end2nd ;
	char buf1[255], buf2[255];
	char buff[511];
	maxValue = 0;

	rt->w_rt_ld_fset(CdTgSysCh,0, f, f, f, f);
	rt->w_rt_ld_tset(CdTgSysCh,0, 40e-9, 0.0, 10e-9, 20e-9, 30e-9 );
	/****** replace above two lines to run one more burst 'scope visible' bursts
	  rt->w_rt_ld_fset(CdTgSysCh,0, RT_FMT_DL, RT_FMT_DH, f, f);
	  rt->w_rt_ld_tset(CdTgSysCh,0, 40e-9, 0.0, 25e-9, 0.0, 0.0 );
	 ******/
	rt->w_rt_vp_set_vp(RT_VP_SYS_CH);
	rt->w_K2write(omni, R_TG_CLK10_2P5_CAL_MOD, /*(cd_debug_flags.int1)?cd_debug_flags.int1:*/0x0 );
	pat_2p5(omni);
	//	rt_printf("chan\tdelay\treadback\tlocation\n");
	for ( i = 1 ; i < 63 ; i++ ) {
		if ( i < 32 ) wr_val = i << 5 ;
		else wr_val = ((i-31)<<15) | 0x3e0 ;
		rt->w_rt_vp_set_vp(RT_VP_SYS_CH);
		rt->w_K2write(omni, R_TG_CLK10_2P5_CAL_VAL, wr_val);
		rt->w_rt_vp_set_vp(RT_VP_NULL);
		wr_data[i-1] = wr_val ;
		rt->w_rt_pg_start(omni, 0, RT_RST_PG|RT_RST_FP, 0);
		for ( chan = 0 ; chan < chans ; chan++ ) {
			rt->w_rt_vp_set_vp(vp[chan+1]);
			val = rt->w_K2read(omni, R_TG_CLK10_2P5_CAL_CNTR );
			if ( vp[chan+1] == 77777 /*cd_debug_flags.int5*/ ) {
				sprintf(buff, "%u\t%x\t%u\t%d\n",
						vp[chan+1], wr_val, val, i-1);
						m_DCInterface->m_dlog->DLogTestMessage(1, buff);//32_to_64_porting
			}
			m_data[chan][i-1] = val;

			if(m_DCInterface->CheckState() == keCMD_STOP)
        		throw keTR_ABORTED;

		}
//        cout << endl;
        /**/usleep(10);
	}
	for ( chan = 0; chan < chans ; chan++) {
		for ( i = 0, rng = 0 , maxrng = 0  ; i < 62 ; i++ ) {
			if ( m_data[chan][i] == 0 )
                            rng++ ;
			else
                            rng = 0 ;
			if ( rng > maxrng )
                            maxrng = rng ;
		}

//		rt_printf("\n");
//		if ( ! VALID_RNG(maxrng,0) )
//			rt_printf("** irregular ");
//		rt_printf("ch %d maxrng %d ", vp[chan+1], maxrng);
		for ( i = 0 ; i < 62 ; i++ )
                    if ( m_data[chan][i] > 3 /*!= 0*/ )
                        break ;
		if ( i == 62 )
                    {
                    cal[chan].cal_value = CLK2P5_DFLT_VAL ;
                    cal[chan].valid = FALSE ;
                    cal[chan].num_gates_2p5ns = 1 ;
                    data_log(testID, chan, ERROR_VALUE, "Validation range");
                    continue ;
                    } /* 1st err no found */
		//start_transition = i ;
		while ( i < 62 ) {
			if (
                            (m_data[chan][i] <= 3 /*== 0*/ )
                            && (m_data[chan][i+1] <= 3 /*== 0*/ )
                            && (m_data[chan][i+2] <= 3 /*== 0*/ )
                            )
                            break ;
			i++ ;}
		//end_transition = i ;
		if ( i == 62 )
                    {
                    cal[chan].cal_value = CLK2P5_DFLT_VAL ;
                    cal[chan].valid = FALSE ;
                    cal[chan].num_gates_2p5ns = 1 ;
                    data_log(testID, chan, ERROR_VALUE, "Validation range");
                    continue ;
                    } /* strt of 1st range not found */
		/* 1st valid range starts here */
		start1st = i ;
		while ( i < 62 )
                    {
                    if ( m_data[chan][i] > 3 /*!= 0*/ )
                        break ;
                    i++ ;
                    }
		if ( i == 62 )
                    {
                    cal[chan].cal_value = CLK2P5_DFLT_VAL ;
                    cal[chan].valid = FALSE ;
                    cal[chan].num_gates_2p5ns = 1 ;
                    data_log(testID, chan, ERROR_VALUE, "Validation range");
                    continue ;
                    } /* 2nd err no found */
		end1st = i ;
		//start_2nd_transition = i ;
                maxValue = maxValue > end1st - start1st ? maxValue : end1st - start1st;
		if ( 1 /* ! cd_debug_flags.int4 */ ) {
			bool valid_range = data_log(testID, chan, end1st - start1st, "Validation range");
			if (valid_range) { /* normal... */
				cal[chan].cal_value = wr_data[(start1st+end1st)/2] ;
				cal[chan].valid = TRUE ; /*valid*/
				cal[chan].num_gates_2p5ns = (end1st-start1st)?(end1st-start1st):1 ;
//				rt_printf(" 1st range %d cal value 0x%x",  end1st - start1st, cal[chan].cal_value );
				continue ;
			}
		}
		while ( i < 62 ) { // skip over transition region
			if
                            (
                             (m_data[chan][i] <= 3 /*== 0*/ )
                             && (m_data[chan][i+1] <= 3 /*== 0*/ )
                             && (m_data[chan][i+2] <= 3 /*== 0*/ )
                             )
                            break ;
			i++ ;}
		if ( i == 62 ) {
			if ( VALID_RNG(end1st, start1st)){ //invalid second range, use 1st if valid
				cal[chan].cal_value = wr_data[(start1st+end1st)/2] ;
				cal[chan].valid = TRUE ; /*valid*/
				cal[chan].num_gates_2p5ns = (end1st-start1st)?(end1st-start1st):1 ;
//				rt_printf(" 1st range cal value 0x%x, 2nd range runoff", cal[chan].cal_value );
			}
			else{
				cal[chan].cal_value = CLK2P5_DFLT_VAL ;
				cal[chan].valid = FALSE ; /*invalid*/
				cal[chan].num_gates_2p5ns = 1 ;
			}
			continue ;
		}
		//end_2nd_transition = i ;
		/* 2nd valid range starts here */
		start2nd = i ;
		while ( i < 62 )
                    {
                    if ( m_data[chan][i] > 3 /*!= 0*/ )
                        break ;
                    i++ ;
                    }
		if ( i == 62 ) { // fall back to first range, secong range runoff
			if ( VALID_RNG(end1st, start1st)){ //invalid second range, use 1st if valid
				cal[chan].cal_value = wr_data[(start1st+end1st)/2] ;
				cal[chan].valid = TRUE ; /*valid*/
				cal[chan].num_gates_2p5ns = (end1st-start1st)?(end1st-start1st):1 ;
//				rt_printf(" 1st range cal value 0x%x not found end of second range",
//				 cal[chan].cal_value );
			}
			else{
				cal[chan].cal_value = CLK2P5_DFLT_VAL ;
				cal[chan].valid = FALSE ; /*invalid*/
				cal[chan].num_gates_2p5ns = 1 ;
			}
			continue ;
		}
		else end2nd = i ;
		if (  VALID_RNG(end2nd,start2nd) ) {
			cal[chan].cal_value = wr_data[(start2nd+end2nd)/2] ;
			cal[chan].valid = TRUE ; /*valid*/
			cal[chan].num_gates_2p5ns = (end2nd-start2nd)?(end2nd-start2nd):1 ;
//			rt_printf("2nd range cal value 0x%x at end of 2nd range",
//					cal[chan].cal_value );
			continue;
		}
		else if ( VALID_RNG(end1st, start1st) ) {
			cal[chan].cal_value = wr_data[(start1st+end1st)/2] ;
			cal[chan].valid = TRUE ; /*valid*/
			cal[chan].num_gates_2p5ns = (end1st-start1st)?(end1st-start1st):1 ;
//			rt_printf("1st range cal value 0x%x not found end of second range",
//				cal[chan].cal_value );
			continue ;
		}
		else {
			cal[chan].cal_value = CLK2P5_DFLT_VAL ;
			cal[chan].valid = FALSE ; /*invalid*/
			cal[chan].num_gates_2p5ns = 1 ;
		}

		if(m_DCInterface->CheckState() == keCMD_STOP)
        		throw keTR_ABORTED;
	}
	if (f_disp) {
        for ( chan = 0; chan < chans ; chan++)
        {
            string v = "{";
            int eye_open_width_value = eye_opening_width(cal[chan].cal_value, chan, v);
            v.push_back('}');
            data_log(testID + 1, chan, eye_open_width_value, v.c_str());

            if(m_DCInterface->CheckState() == keCMD_STOP)
                    throw keTR_ABORTED;

        }
    }
/****** add these lines to run one more burst with aplied cal clk2p5clk10 values
    store();
    load();
    rt->w_rt_vp_set_vp(RT_VP_SYS_CH);
    rt->w_rt_pg_start(omni, 0, RT_RST_PG|RT_RST_FP, 0);
******/

   bool pass = true;
   for ( chan = 0; chan < chans ; chan++) {
      if (cal[chan].valid == FALSE)  {
         pass = false;
      }
   }

   // cout << "The max delta is " << maxValue << endl;

   return(pass);

}


/*-----------------------------------------------------------------------*/
// Save data to the CSCSDPIN96Nvm class object,
// then write to EEPROM or disk file, depending on parameter settings.
//                                      BJW, 2005-AUG-29.
int CSCDPIN96PipelineCal::store(bool pass)
{

    // For Pipeline cal, we will automatically commit cal values in the
    // event that it passed.  We only query the user if pipeline cal
    // failed.

    if (pass != true)  {
//    m_DCInterface->m_dlog->DLogFailMessage(m_slot, 0, 0, "Pipeline Cal", "Pipecal data NOT committed");
       return(-1);
    }
	int i, chan;
    for ( i = 0 ; i < chans ; i++ ) {
		chan = vp[i+1] ;
//		rt->w_rt_vp_set_vp(chan);
//		rt->w_K2write(omni, R_TG_CLK10_2P5_CAL_VAL, (cal[i].valid==TRUE)?cal[i].cal_value:CLK2P5_DFLT_VAL);
		cal[i].num_gates_2p5ns += 3 ; /* typical width of 'transition region' */
		switch (chan) {
		case RT_VP_UTIL_1 :
		case RT_VP_UTIL_0 :
		case RT_VP_UTIL_2 :
        case RT_VP_UTIL_3 :
            nvm->setPipelineUtilCor((const csc::UINT16)(chan%RT_VP_UTIL_0), cal[i]);
			break;
		default:
            nvm->setPipelineChanCor(chan%(N_DPIN96_OMNI*N_OMNI_CHNL), cal[i]);
		}
	}
    nvm->setPipelineCalibrated(TRUE);
    nvm->set_eeprom();
//    m_DCInterface->m_dlog->DLogTestMessage(1, "Pipecal data committed");
    return 0;
}

/*-----------------------------------------------------------------------*/
//##ModelId=407C8D6702B8
int CSCDPIN96PipelineCal::load(void)
{
	int i, chan;
    csc::UINT omni; // = OMNI0;
    for ( i = 0 ; i < chans ; i++ ) {
		chan = vp[i+1] ;
        omni = (chan < N_OMNI_CHNL || chan == RT_VP_UTIL_0 || chan == RT_VP_UTIL_1)? OMNI0:OMNI1;
		rt->w_rt_vp_set_vp(chan);
		rt->w_K2write(omni, R_TG_CLK10_2P5_CAL_VAL, (cal[i].valid==TRUE)?cal[i].cal_value:CLK2P5_DFLT_VAL);
	}
    return 0;
}

void CSCDPIN96PipelineCal::log_hardware(int TestId)
{
    for (int i = 0 ; i < chans ; i++ )
    {
        string v = "Hardware: {";
        int rdat, chan = vp[i+1];
        csc::UINT omni = chan2Omni(chan);

        rt->w_rt_vp_set_vp(chan);
        rdat = rt->w_K2read(omni, R_TG_CLK10_2P5_CAL_VAL);
        eye_opening_width(rdat, i, v);
        v.push_back('}');
	m_DCInterface->m_dlog->DLog
            (
            TestId,                               // testINumber,
            DiagSupportLib::GetSlotNumber(), // slot,
            chan,                            // channel,
            rdat,                            // value,
            TR_NO_FLOAT,                     // expected,
            TR_NO_FLOAT,                     // loLimit,
            TR_NO_FLOAT,                     // hiLimit,
            DLOG_SCALE_NONE,                 // displayScaling,
            DLOG_UNIT_HEX32,                 // baseUnit,
            v.c_str()                        // comment,
            );
    }
    rt->w_rt_vp_set_vp(RT_VP_NULL);
}
csc::UINT CSCDPIN96PipelineCal::chan2Omni (int chan)
{
    switch (chan)
    {
    case RT_VP_UTIL_0:
    case RT_VP_UTIL_1:
        return OMNI0;
    case RT_VP_UTIL_2:
    case RT_VP_UTIL_3:
        return OMNI1;
        break;
    default:
        return (chan < N_OMNI_CHNL) ? OMNI0 : OMNI1;
    }
}
#if 0
/*-----------------------------------------------------------------------*/
//##ModelId=407C8D6702CC
int CSCDPIN96PipelineCal::dump(void)
{

    int i;
    bool status = true;
    int testID = m_DCInterface->m_dlog->getTestID();

    for ( i = 0 ; i < chans ; i++ )
    {
        if (!m_DCInterface->m_dlog->DLog(testID, "status for channel", cal[i].valid , TRUE, TRUE, U_INT, 0, m_slot, i))
        {
             status = false;
        }
    }

    return status;
}
#endif






#if 0
/*-----------------------------------------------------------------------*/
static void
do_cal_10_2p5_datalog(void (*cal_routine)())
{
unsigned int i, fail_ch[N_OMNI_CHNL];
REAL gate_delays[N_OMNI_CHNL], duty_cycle[N_OMNI_CHNL];


	(*cal_routine)() ;

	/* datalog Ordinary channels */

	TPESetTestCount(MLT_CHAN);
	for (i=0; i<N_OMNI_CHNL; i++)
		fail_ch[i] = F_CLK10_CLK2P5_Chan[cd_vplist[i+1]].valid == FALSE ;
	dlg_hdr(HDR1, "CLK10_CLK2P5 (Chan) cal results (fail channels = '1')");
	dlg_pntest48(cd_vplist, fail_ch, 0, 0);

	TPEIncTestCount(10);
	for (i=0; i<N_OMNI_CHNL; i++)
		gate_delays[i] = 2.5e-9/F_CLK10_CLK2P5_Chan[cd_vplist[i+1]].num_gates_2p5ns;
	dlg_hdr(HDR1, "CLK10_CLK2P5 (Chan) cal: average gate delays [ps]");
	dlg_ptest_init(0, 0, PTST_PREC1|PTST_UNIT_ps);
	dlg_pptest48(cd_vplist, gate_delays);	/* datalog results */

	TPEIncTestCount(10);
	for (i=0; i<N_OMNI_CHNL; i++)
		duty_cycle[i] = (double)(100 * F_CLK10_CLK2P5_Chan[cd_vplist[i+1]].num_gates_posPW)
						/ F_CLK10_CLK2P5_Chan[cd_vplist[i+1]].num_gates_2p5ns ;
	dlg_hdr(HDR1, "CLK10_CLK2P5 (Chan) cal: duty cycle [PERCENT %c]", '%');
	dlg_ptest_init(0, 0, PTST_PREC2|PTST_UNIT_NULL);
	dlg_pptest48(cd_vplist, duty_cycle);	/* datalog results */


	/* datalog Utility channels */

	TPEIncTestCount(10);
	for (i=0; i<N_OMNI_UTCHNL; i++)
		fail_ch[i] = F_CLK10_CLK2P5_Util[i].cal_value == 0;
	dlg_hdr(HDR1, "CLK10_CLK2P5 (Util) cal results (fail channels = '1')");
	dlg_pntest48(dlgUtilChans, fail_ch, 0, 0);

	TPEIncTestCount(10);
	for (i=0; i<N_OMNI_UTCHNL; i++)
		gate_delays[i] = 2.5e-9/F_CLK10_CLK2P5_Util[i].num_gates_2p5ns;
	dlg_hdr(HDR1, "CLK10_CLK2P5 (Util) cal: average gate delays [ps]");
	dlg_ptest_init(0, 0, PTST_PREC1|PTST_UNIT_ps);
	dlg_pptest48(dlgUtilChans, gate_delays);	/* datalog results */

	TPEIncTestCount(10);
	for (i=0; i<N_OMNI_UTCHNL; i++)
		duty_cycle[i] = (double)(100 * F_CLK10_CLK2P5_Util[i].num_gates_posPW)
						/ F_CLK10_CLK2P5_Util[i].num_gates_2p5ns ;
	dlg_hdr(HDR1, "CLK10_CLK2P5 (Util) cal: duty cycle [PERCENT %c]", '%');
	dlg_ptest_init(0, 0, PTST_PREC2|PTST_UNIT_NULL);
	dlg_pptest48(dlgUtilChans, duty_cycle);	/* datalog results */
}

/*-----------------------------------------------------------------------*/
void
do_cal_10_2p5_orig()
{
	extern void rt->w_rt->w_rt->w_rt_cal_10_2p5(void);
	do_cal_10_2p5_datalog(rt->w_rt->w_rt->w_rt_cal_10_2p5);
}

/*-----------------------------------------------------------------------*/
void
do_cal_10_2p5_new()
{
	do_cal_10_2p5_datalog(cal_2p5);
}


#endif
