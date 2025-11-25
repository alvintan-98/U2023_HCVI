#include <iostream>
#include <stdlib.h>
#include <vector>
#include <string>
#include <math.h>


#include <map>
#include <set>
#include <time.h>
#include <unistd.h>
#include <sys/time.h>
#include <cstring>


#include "CACWideSkew.h"
#include "CSCDibuDiagBaseClass.h"
#include <fstream>                           //    file stream
#include <sstream>
#include "CSCRelayBoard.h"
#include "testerbus/manager/TesterBusIf.h"
#include "RelativeLimiter.h"


//Uncomment the following line id DTS is present
#define DTS_IS_PRESENT

//<SPR_128261>
// added this undef for resolving redifinition conflict error: "H" redefined
// /vobs/source/include/user/UnitModifier.h:76:1:
// /vobs/dmd/system/include/services/CSCRT_DPIN96TimingGeneratorRT.h:62:1
#ifdef H
  #undef H
#endif

//------------------------------------------------------------------------------
//
using namespace csc;
using namespace std;
using namespace CSC::Services;
using namespace CSC::DMD;
using namespace CSC::Diag;
using namespace dpin96 ;
using namespace csc_rt ;
using namespace CSC::Services::Dibu;
using namespace CSC::Diag::Dibu;
using LTXC::Cosmos::MicroSecDelay;

//------------------------------------------------------------------------------
//
static unsigned int MdataOne[] = {
   //[0:31]	[32:63]     [64:95]	[96:127]    [128:159]	[160:191]   [192:223]
   //fset,tset	parameter   FP bits      w3          w4          w5          w6
   //STIL TAG  		    Opcode
    0x00000000,	0x00000000, 0xFFFF0000, 0xFFFFFFFF, 0x00000000, 0x00000000, 0x00000000,
      //this does incr and brings '1' to M port for all chans
};


//------------------------------------------------------------------------------
//
CSCACWideSkew::CSCACWideSkew  (CTaskBase *DCInterface)
    : Dpin96TimingTestBaseClass(c_allSlots),
      m_DCInterface( DCInterface )
{

    m_pDts = new CSCDts();

}

CSCACWideSkew::~CSCACWideSkew ( )
{
    delete m_pDts;
}

int
CSCACWideSkew::setUpUram( unsigned int      pageData,
		      unsigned int      uramaddr )
{
    vector<string> instructions;
    instructions.push_back("    eset=0");
    instructions.push_back("L1: eset=0");
    instructions.push_back("    eset=0 goto L1");
    instructions.push_back("    eset=0 stop");
    int stats = setupUram( SigAllChannel, uramaddr, instructions );
   return stats;
}


#define DIS_EDGE ((RtTgFmt)0x40)

struct W_Result {
	int mod;
	int slot;
	int signal;
	int edge;
	unsigned int fmt;
	double skew;
};

static   const unsigned int tstFmts[] = { RT_FMT_DH, RT_FMT_DL, RT_FMT_DZ, DIS_EDGE};
static const char *fmt_name[] = 	{     "DH",      "DL",      "DZ"};
static std::vector<W_Result> W_Results ;
static std::vector<W_Result> tmp ;
const double
    halfLim = 250.0, // within a cage in pSec
    betweenLim = 500e-12; // between cages in seconds.

int CSCACWideSkew::WSstats(bool bypassSlotSkew)
{
	double
        // Expect,
        hi_lim = halfLim*1e-12,
        lo_lim = -hi_lim;
	// bool skewIsOff ;
	unsigned int idx;
	int status = keTR_PASSED;
	if ( bypassSlotSkew == true ) return status ;
	if (  W_Results.size() == 0 ) return status ;
	// curSlot = W_Results[0].slot ;
// 	hi_lim  ; lo_lim = -halfLim*1e-12 ;
//     W_Result WSmin, WSmax ;
    std::vector<W_Result>::iterator it;
    RelativeLimiter lim[2], over_lim;
    double mids[2], over_mid;
    bool doBetween = PhxUtils::isPhoenixSystem();

    for (it = W_Results.begin(); it != W_Results.end(); ++it)
        lim[it->mod].add(it->skew);
    for (idx = 0; idx < 2; ++idx)
    {
        if(lim[idx].empty())
        {
            doBetween = false;
            mids[idx] = -1e9; // Force an obvious error
        }
        else
            mids[idx] = lim[idx].tweak(hi_lim - lo_lim);
        over_lim.eat(lim[idx]);
    }
    over_mid = over_lim.tweak(2 * betweenLim);

// 	WSmin.skew = 1000.0 ; WSmax.skew = -1000.0 ;
// 	for (idx = 0; idx < W_Results.size() ; idx++){
// 		if ( W_Results[idx].skew > WSmax.skew ) WSmax = W_Results[idx];
// 		else if ( W_Results[idx].skew < WSmin.skew ) WSmin = W_Results[idx];
// 	}
// 	Expect = ( WSmin.skew + WSmax.skew ) / 2.0 ;
    for (it = W_Results.begin(); it != W_Results.end(); ++it)
    {
		stringstream os;
        W_Result &rs = *it;
        int
            tid = rs.fmt * 10 + rs.edge,
            slot = rs.slot + 32 * rs.mod,
            ch = rs.signal % 96;

		os << "\t\t\t " << fmt_name[rs.fmt] << "\t\tT" << rs.edge + 1;
		m_DCInterface->m_dlog->DLog
                    (
                    100 + tid, slot, ch,
                    rs.skew - mids[rs.mod],
                    0, lo_lim, hi_lim,
                    DLOG_SCALE_NANO,
                    DLOG_UNIT_SEC,
                    ("Relative Skew" + os.str()).c_str()
                    );
        if(doBetween)
            m_DCInterface->m_dlog->DLog
                        (
                        200 + tid, slot, ch,
                        rs.skew - over_mid,
                        0, -betweenLim, betweenLim,
                        DLOG_SCALE_NANO,
                        DLOG_UNIT_SEC,
                        ("Skew Between Cages" + os.str()).c_str()
                        );
	}
	return status;
}

//These are average measured one-way lengths of the relay board + finger board
//NOTE: Does NOT contain the pogo block.
//NOTE: THIS IS CURRENTLY DUPLICATED IN DESKEW VALIDATION
static double RBFB[96] = {
  917e-12, 1087e-12, 1020e-12, 1013e-12, 1143e-12, 1076e-12,  981e-12,  999e-12,
 1009e-12, 1031e-12, 1057e-12, 1097e-12,  987e-12, 1022e-12, 1018e-12, 1045e-12,
 1031e-12, 1007e-12, 1015e-12, 1045e-12, 1030e-12, 1053e-12, 1020e-12, 1008e-12,
 1001e-12, 1009e-12, 1061e-12, 1067e-12, 1043e-12, 1014e-12, 1017e-12, 1026e-12,
 1002e-12,  991e-12,  958e-12,  942e-12,  957e-12,  976e-12, 1014e-12, 1005e-12,
  968e-12,  949e-12,  963e-12,  987e-12, 1005e-12,  994e-12,  968e-12,  964e-12,
  218e-12,  220e-12,  221e-12,  236e-12,  224e-12,  233e-12,  390e-12,  406e-12,
  382e-12,  382e-12,  416e-12,  403e-12,  373e-12,  394e-12,  395e-12,  400e-12,
  322e-12,  329e-12,  319e-12,  323e-12,  348e-12,  349e-12,  331e-12,  356e-12,
  309e-12,  356e-12,  346e-12,  345e-12,  311e-12,  328e-12,  366e-12,  381e-12,
  358e-12,  357e-12,  370e-12,  378e-12,  371e-12,  372e-12,  379e-12,  387e-12,
  371e-12,  380e-12,  396e-12,  407e-12,  383e-12,  397e-12,  395e-12,  402e-12
};

int
CSCACWideSkew::c2C_wide_validate()
{

    unsigned  int signalNumber = 0;
    double vih = V_SWING;
    double vil = 0.0;
    double range = 8.0;
    struct dtsMeasurements dtsMeasureData ;
    int slotSelected, slot, i, t ;
    int T1 = 0;
    int T4 = 3;
    unsigned int uramStrartaddr = 0;
    DeskewData = new char[800];
    stringstream  sout;
    int status = keTR_PASSED;
    teDcAnswer do_slot(keDC_CANCEL);
    int m_numTargets;
    STargetLocation*  m_parrTargets ;
    W_Result res ;
    // double firstSignalBaseSkew = 20e-9;
    double
        low_limit  = 5e-9,
        high_limit = 35e-9;
    bool bypassSlotSkew, /*signalPassed,*/ b_result, firstSignal = false;
    char* env = NULL ;
    unsigned int numberOfSigs ;

    bypassSlotSkew = false ;
#ifdef DEBUG_MODE
    m_DCInterface->m_dlog->DLogTestMessage(0, "in wide skew 'setenv WIDE_SKEW_BYPASS_SLOT2SLOT_CAL 1' to check performance bypassing effect of slot to slot skew" ) ;
#endif
    env = getenv("WIDE_SKEW_BYPASS_SLOT2SLOT_CAL");
    if ( env != NULL ) bypassSlotSkew = true ;

    W_Results.clear();

	std::vector<int> vSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
    m_numTargets = vSlot.size();
	m_parrTargets = new STargetLocation[m_numTargets];
    std::fill (m_actMods, &m_actMods[MODULE_QTY], false);
	LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
	for (int i = 0 ; i < m_numTargets; ++ i)
	{
		m_parrTargets[i].slotID = vSlot[i];
		int module;
		translator.systemSlot2physicalCageSlot(vSlot[i], module);
		m_actMods[module] = true;
	}
    if (PhxUtils::isPhoenixSystem())
        for(int j = 0; j < MODULE_QTY; ++j)
            if(m_actMods[j])
                PhxUtils::setMSSduSlot(*PhxUtils::getMainStreet (j));

    CSCDPIN96CardImp* firstDpin = m_dpin96Type->getDpin96CardImpBySlot(vSlot.front());
    CSCRelayBoard Rbd (m_slot9Dibu, firstDpin);

    getParams(m_DCInterface);
    if (!m_DCInterface->GetAllTargetsLocation(&m_numTargets, &m_parrTargets)){
           // React on missing slot information (theoretically, this cannot happen)
           m_DCInterface->m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
           m_DCInterface->m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
           throw keTR_ABORTED;
    }

    else { sout << m_numTargets << " Dpin96(s) selected " << endl ; m_DCInterface->LogMessage(1,sout); }
    for ( i = 0 ; i < m_numTargets ; i++ ) m_parrTargets[i].result = keTR_NONE ; //init for case of goto clean_up
    if ( dtsInitWideDsk(512, 0.25*DTS_DSK_PTOP ) ){ //512 measurements, trigger at .5V
		m_DCInterface->m_dlog->DLogTestMessage(0, "DTS Failed to initialize");
		m_DCInterface->GetAnswer("DTS Failed to initialize",keDlgType_OK, keDC_OK) ;
    }
    // selectUtilityChnlToTestPoint ( SigUtil_0, 0 );
    // selectUtilityChnlToTestPoint ( SigUtil_1, 1 );
    unsigned int
        halfPer        = static_cast<unsigned int>( 0.500*m_Period ),
        threeFourthPer = static_cast<unsigned int>( 0.750*m_Period ),
        tsets[] = {halfPer - 20000, 0, threeFourthPer, threeFourthPer},
        fsets[] = {RT_FMT_DH, RT_FMT_DL, RT_FMT_DH,  RT_FMT_DH};


        setUtilityTsetFsetTpt(tsets, fsets, *firstDpin);
//    dpinCardImpForSignal(0)->connectUtilityChnlToTestPoint
//        (CSCDPIN96CardImp::Util _Ch0, CSCDPIN96CardImp::TestPt0);

    setUpUram( Page_Omni_All, uramStrartaddr );
    setOmniStartAddress ( SigAllChannel, uramStrartaddr );
    ldBoardPower(true);
    numberOfSigs = numberOfSignales ( );
    // utilSetTandF( SigUtil_0 );
    levelsInit ( range, vil );
    int module(-1);
    for ( signalNumber = 0; signalNumber < numberOfSigs; signalNumber ++){
        slot = slotNumberForSignal ( signalNumber );
        int mod;
        translator.systemSlot2physicalCageSlot(slot, mod);
	for ( i = 0 ; i < m_numTargets ; i++ )
		if (slot ==  m_parrTargets[i].slotID) break ;
	if ( i == m_numTargets ) continue ;
	slotSelected = i ;
	if ( signalNumber%96 == 0 ) {
		//signalPassed = true ;
repeat_chan:
        if (module != mod)
        {
			bool promptForModule = true, promptTemp = true;
			if(DiagSupportLib::GetCharParameter("Prompt_for_Module", promptTemp )){
				promptForModule = promptTemp;
			} else {
				promptForModule = true;
			}
			if (module != -1) promptForModule = true;
			module = mod;
			if (promptForModule) {
               	std::ostringstream os;
               	os << "Connect channel 2 of the SIA to TCAL_OUT on module " << module;
               	m_DCInterface->GetAnswer(os.str().c_str(), keDlgType_OK, keDC_OK);
			}
		}
        ldBoardPower(false);
        ldBoardPower(true);
       	Rbd.slot(slot);
		do_slot = Rbd.promptPresent(m_DCInterface, keDlgType_OKCANCEL);
	}
    if (do_slot == keDC_OK)
        {
    	loadPateDataByPin(signalNumber, A_PE_DRV_CNTL, PATE_DR_MODE_1_1);
    	setLevels ( signalNumber, range, vih, vil );
        Rbd.connectDriveDeskew(signalNumber);
    	MicroSecDelay::wait(10000);
    	for ( t = T1 ; t <= T4 ; t++ ){
    		for ( i = 0 ; tstFmts[i] != DIS_EDGE ; i++ ){
			if ( tstFmts[i] == RT_FMT_DZ ) setVTTMode( signalNumber );
			if (m_DCInterface->CheckState() == keCMD_STOP) throw keTR_ABORTED;
#ifdef DTS_IS_PRESENT
			if ( setupDtsMeas(tstFmts[i]) ) continue;
#endif //DTS_IS_PRESENT
    		    stopOmniPatternRun ( );
    		    setTsetFsetPer ( t, tstFmts[i] );
    		    startOmniPatternRun ( uramStrartaddr );
                    usleep (3500);
#ifdef DTS_IS_PRESENT
    		    if ( dts_patstart_meas_patstop( ( tstFmts[i]==RT_FMT_DL )? TPDPM:TPDPP, dtsMeasureData ) ) {
			switch ( m_DCInterface->GetAnswer("Cable Connected ? Yes-repeat chan No-abort Cancel-skip to next channel", keDlgType_YESNOCANCEL, keDC_CANCEL)) {
				case  keDC_YES : goto repeat_chan; break;
				case keDC_NO :
					status = keTR_FAILED ;
					m_parrTargets[slotSelected ].result = keTR_FAILED ;
					goto clean_up ;
				break;
				default : case keDC_CANCEL : goto next_chan ; break ;
			}
		    }
#endif //DTS_IS_PRESEN
    		    stopOmniPatternRun ( );
		    dtsMeasureData.average -= RBFB[signalNumber % 96];  //Rbd.delay(signalNumber);
		    if ( bypassSlotSkew == true )
		    	if ( ( signalNumber%N_BOARD_CHNL == 0 ) && ( t == T1 ) && ( tstFmts[i]==RT_FMT_DH  ) ) firstSignal = true ;
		    if ( firstSignal ){
			if ( dtsMeasureData.average < 560.0e-12 ) {
				//signalPassed = false ;
				goto next_chan ;
			};
				sout << "Based on Channel 0 upper limit is "
					<< static_cast<int>(dtsMeasureData.average*1e12 + halfLim) << " [ps] "
					<< "and lower limit is " << static_cast<int>(dtsMeasureData.average*1e12 - halfLim)
					<< " [ps] " << endl ;
			m_DCInterface->LogMessage(1,sout);
			firstSignal = false ;
			low_limit = dtsMeasureData.average - 350e-12;
                        high_limit = dtsMeasureData.average + 350e-12;
		    }
//				sout << "T" << t + 1 << "  " << fmt_name[i];
                                sout << "Absolute Skew\t\t\t" << fmt_name[i] << "\t\tT" << t + 1;
				m_DCInterface->m_dlog->DLog
                                    (
                                      i * 10 + t,                 //  testINumber,
                                      slot,                  //  slot,
                                      signalNumber%N_BOARD_CHNL,  //  channel,
                                      dtsMeasureData.average,     //  value,
                                      TR_NO_FLOAT,                //  expected,
                                      low_limit,                  //  loLimit,
                                      high_limit ,                //  hiLimit,
                                      DLOG_SCALE_NANO,            //  displayScaling,
                                      DLOG_UNIT_SEC,              //  baseUnit,
                                      sout.str().c_str()          // *comment,
                                     );
				sout.str("");
				/*if(status!=keTR_FAILED )
					m_DCInterface->LogMessage(1,sout);
				else
					m_DCInterface->LogFail(DiagSupportLib::GetSlotNumber(), 0, 0, DiagSupportLib::GetExternalName(), sout);
*/
            bool reset_pushed = DiagSupportLib::DiagUserReset();
            if (reset_pushed)
            {
                string str = static_cast<string>(DiagSupportLib::GetExternalName());
                str += " Interrupted by User\n";
                m_DCInterface->m_dlog->DLogTestMessage(1,  str.c_str());

                goto next_chan ;
            }
		    if ( bypassSlotSkew == false ) {
				res.signal=signalNumber; res.edge=t; res.fmt=i;
				res.skew= dtsMeasureData.average;
				res.slot = m_parrTargets[slotSelected ].slotID ;
				W_Results.push_back(res);
		    }
			if ( tstFmts[i] == RT_FMT_DZ ) setHIZMode( signalNumber );
		} //every drive format
            } //every edge
        setLevels ( signalNumber, range, vil, vil );
	if ( signalNumber % N_BOARD_CHNL == (N_BOARD_CHNL-1) ) { // last channel of this slot
		if ( m_parrTargets[ slotSelected ].result != keTR_FAILED)
		m_parrTargets[ slotSelected ].result = keTR_PASSED ;
	}
        } //slot has paddle board
	else m_parrTargets[ slotSelected ].result = keTR_FAILED ;

next_chan:
	int disabled;//This variable added for compability
	//m_DCInterface->SetChannelResult(((signalPassed)?keTR_PASSED:keTR_FAILED), signalNumber);
    }
    status = WSstats(bypassSlotSkew);
clean_up:
    W_Results.clear();
    tmp.clear();
    ldBoardPower(false);
    stopOmniPatternRun ( );

    delete [] DeskewData;
	delete [] m_parrTargets;
    //m_DCInterface->m_dlog->DLogTestMessage(1, "ABOUT TO GO TO SUMMARY");
    return (status);
}


void
CSCACWideSkew::setTsetFsetPer( unsigned int edge,
			 unsigned int fmt ){

    unsigned int halfPer        = static_cast<unsigned int>( 0.500*m_Period );
    unsigned int threeFourthPer = static_cast<unsigned int>( 0.750*m_Period );

    switch ( edge ) {
    case T1 :
	setFset( SigAllChannel,  0, fmt, (fmt==RT_FMT_DL)?RT_FMT_DH:RT_FMT_DL, fmt, fmt );
	setTset( SigAllChannel , 0, halfPer,         0, threeFourthPer, threeFourthPer );
	break;
    case T2 :
	setFset( SigAllChannel, 0, (fmt==RT_FMT_DL)?RT_FMT_DH:RT_FMT_DL, fmt, fmt, fmt );
	setTset( SigAllChannel, 0, 0, halfPer,         threeFourthPer, threeFourthPer );
	break;
    case T3 :
	setFset( SigAllChannel, 0, fmt,  fmt, fmt, (fmt==RT_FMT_DL)?RT_FMT_DH:RT_FMT_DL );
	setTset( SigAllChannel, 0, threeFourthPer, threeFourthPer, halfPer, 0 );
	break;
    case T4 :
	setFset( SigAllChannel, 0, fmt,  fmt, (fmt==RT_FMT_DL)?RT_FMT_DH:RT_FMT_DL, fmt );
	setTset( SigAllChannel, 0, threeFourthPer, threeFourthPer, 0, halfPer );
	break;
    }
    setPeriod ( SigAllChannel, 0, m_Period );
}

// void
// CSCACWideSkew::utilSetTandF( unsigned int sigUtil)
// {
//     unsigned int halfPer        = static_cast<unsigned int>( 0.500*m_Period );
//     unsigned int threeFourthPer = static_cast<unsigned int>( 0.750*m_Period );
//     setFset( sigUtil,       0, RT_FMT_DH, RT_FMT_DL, RT_FMT_DH,  RT_FMT_DH);
//     setTset( sigUtil,       0, halfPer - 20000, 0, threeFourthPer, threeFourthPer );
// }

// DTS_STATUS
// CSCACWideSkew::setupDtsMode( DtsMode mode )
// {
//     DTS_STATUS status = DTS_OK ;
//     switch ( mode ) {
//         default :
//             return 1 ;
//             break;
//         case PWP :
//             status = m_pDts->dtsTalk(":SYST:MAC/PW+/1/AUT/STAR/50 50");
//             status|= m_pDts->dtsTalk(":SYST:ARM///ARM1/ARM2///POS/POS/1/2");
//             break;
//         case PWN :
//             status = m_pDts->dtsTalk(":SYST:MAC/PW-/1/AUT/STAR/50 50");
//             status|= m_pDts->dtsTalk(":SYST:ARM///ARM1/ARM2///POS/POS/1/2");
//             break;
//         case TPDPP :
//             status = m_pDts->dtsTalk(":SYST:MAC/TPD++/BOTH/AUT/STOP/50 50");
//             status|= m_pDts->dtsTalk(":SYST:ARM/AUTO/STOP/ARM1/ARM2///POS/POS/1/1");
//             break;
//         case TPDPM :
//             status = m_pDts->dtsTalk(":SYST:MAC/TPD+-/BOTH/AUT/STOP/50 50");
//             status|= m_pDts->dtsTalk(":SYST:ARM/AUTO/STOP/ARM1/ARM2///POS/NEG/1/1");
//             break;
//     }
//
//     status |= m_pDts->dtsTalk ( ":CHANSTAR:LEV+0.5");
//     status |= m_pDts->dtsTalk ( ":CHANSTOP:LEV+0.5");
//     if ( status ) return 1 ;
//     return 0 ;
// }

DTS_STATUS
CSCACWideSkew::setupDtsMeas(  unsigned int fmt ){
    char s[256] ;
    DTS_STATUS status ;
    if ( ( status = m_pDts->dtsSetTriggerLevels( 0.25*DTS_DSK_PTOP,0.25*DTS_DSK_PTOP ) ) ){
	sprintf(s, "dtsSetTriggerLevel failed err code %d", status);
	return status ;
    }
    switch ( fmt ) {
    default:
    case RT_FMT_DH :
	if ( m_pDts->dts_setMode(TPDPP, m_pDts->UtilThreshold(), DTS_DESKEW_THRESHOLD) ) {
	    sprintf( s, "dtsSetModeTPDPP failed" );
	    return 1 ;
	}
	break;
    case RT_FMT_DZ :
	if ( m_pDts->dts_setMode(TPDPP, m_pDts->UtilThreshold(), DTS_DESKEW_THRESHOLD) ) {
	    sprintf( s, "dtsSetModeTPDPP failed" );
	    return 1 ;
	}
	break;
    case RT_FMT_DL :
	if ( m_pDts->dts_setMode(TPDPM, m_pDts->UtilThreshold(), DTS_DESKEW_THRESHOLD) ) {
	    sprintf( s, "dtsSetModeTPDPM failed" );
	    return 1 ;
	}
	break;
    }
    return 0;
}

// void
// CSCACWideSkew::dts_grab_pulse( unsigned int uramStrartaddr ){
//
//     startOmniPatternRun ( uramStrartaddr );
//     sleep(1);
//     m_pDts->dtsTalk(":ACQ:LEV" );
//     stopOmniPatternRun ( );
// }

DTS_STATUS
CSCACWideSkew::dts_patstart_meas_patstop( DtsMode mode, struct dtsMeasurements& Mes )
{
	DTS_STATUS dtsStatus = DTS_OK ;
	Mes.average = 999.99 ;
	switch ( mode ) {
	default :
	case TPDPP :
	    dtsStatus = m_pDts->dtsMeasureTPDPP(Mes);
	    break;
	case TPDPM :
	    dtsStatus = m_pDts->dtsMeasureTPDPM(Mes);
	    break;
	}
	return  dtsStatus;
}

DTS_STATUS
CSCACWideSkew::dtsInitWideDsk(int measurements, double threshold )
{
	DTS_STATUS status ;
	m_pDts->dtsInit("DEV0");
    status = m_pDts->dtsSetTimeFilter(-50e-9, 100e-9);
    if(DTS_OK == status)
    	status =  m_pDts->dts_setup(TPDPP, measurements, threshold, threshold) ;
	return status ;
}

void CSCACWideSkew::ldBoardPower (bool on)
{
    for(int j = 0; j < MODULE_QTY; ++j)
        if (m_actMods[j])
            if(on)
                turnOnLbSupply (j, CSC::Services::Dibu::DibuPowerSupplyP12V, AUTO_OFF);
            else
                turnOffLbSupply (j, CSC::Services::Dibu::DibuPowerSupplyP12V);
}

