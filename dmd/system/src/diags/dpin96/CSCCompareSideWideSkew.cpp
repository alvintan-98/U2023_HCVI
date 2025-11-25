/**********************************************************************
 * Module:	CSCCompareSideWideSkew.cpp                                              
 *                                                                    
 * Author:	Ovi Chitayat
 *		Copyright 2007, Credence Systems Corporation              
 *                                                                    
 * Purpose:	This Module contains code to quantify errors associated with
 *		Compare side (as opposed to drive side) Wide (as opposed to
 *		single dpin96) Skew. 
 *                                                                     
 * Notes:	This code developed based on Drive Side Wide skew validation
 *		tool co-developed by Belayneh Z. and M Kanyi.
 **********************************************************************/
#include <iostream>
#include <stdlib.h>
#include <vector>
#include <string>
#include <math.h>
#include <unistd.h>

#include <map>
#include <set>
#include <time.h>
#include <sys/time.h>
#include <cstring>
#include "CSCFormatLogicRAM.h"
#include "CSCCompareSideWideSkew.h"
#include "CSCDibuDiagBaseClass.h"
#include <fstream>                           //    file stream
#include <sstream>
#include "CSCRelayBoard.h"
#include "CSCCompareLevel.h"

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

#define COMP_WIDE_SKEW_CYCLES 128 
#define DIS_EDGE ((RtTgFmt)0x40)

static unsigned int limit = 700 ;
static SEARCH srch;
static csc::UINT32 Vplist[] = { 1, 0 } ;
static double search_result ;
static CSCCompareSideWideSkew* pCompareSideSkew = NULL ;
static int Edge ;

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
CSCCompareSideWideSkew::CSCCompareSideWideSkew(unsigned int slot, CTaskBase *DCInterface)
    : Dpin96TimingTestBaseClass(c_allSlots),
      m_DCInterface( DCInterface )
{
	pCompareSideSkew = this ;
}

CSCCompareSideWideSkew::~CSCCompareSideWideSkew ( )
{
}

int
CSCCompareSideWideSkew::setUpUram( unsigned int      pageData, 
		      unsigned int      uramaddr )
{
	vector<string> instructions;
	instructions.push_back("    eset=0  fca_rst");
	for ( int i = 0 ; i < COMP_WIDE_SKEW_CYCLES-1 ; i++ )
		instructions.push_back("    eset=0 fca_en");
	instructions.push_back("    eset=0  fca_en stop");
	int stats = setupUram( SigAllChannel, uramaddr, instructions );
	
	return stats;
}


void searchCallBack(csc::UINT32 * fails )
{
	if (pCompareSideSkew==NULL) return ;
	pCompareSideSkew->compareSideSkewCallBack(fails);       
}
void 
CSCCompareSideWideSkew::compareSideSkewCallBack (csc::UINT32 *fails)
{
	//insert timing setup here
	unsigned int edgeTime = (unsigned int)srch.search_val[0] ;
	switch ( Edge ) {
	case 0 :
		setTset( SigAllChannel , 0, edgeTime, 0, edgeTime, edgeTime );
		break;
	case 1 :
		setTset( SigAllChannel , 0, 0, edgeTime, edgeTime, edgeTime );
		break;
	case 2 :
		setTset( SigAllChannel , 0, edgeTime, 0, edgeTime, edgeTime );
		break;
	case 3 :
		setTset( SigAllChannel , 0, edgeTime, edgeTime, 0, edgeTime );
		break;
	}
	startOmniPatternRun ( 0 );
	MicroSecDelay::wait ( 200 );
        *fails = getSignalsAfailCnt ( Vplist[1] );

	// pRT->w_rt_tg_get_a_fcnt(cd_vplist, (U32*)fails);
}

void
CSCCompareSideWideSkew::initSearch()
{
	srch.search_type = RT_BINARY;       
	srch.vplist      = Vplist;    
	srch.lo_limit    = 0.25*m_Period;
	srch.hi_limit    = 0.75*m_Period;          
	srch.lsb         = (unsigned int)(RtActivePeriod::Instance()->getActivePeriodLSB()*1e12) ;         
	srch.rule        = COMP_WIDE_SKEW_CYCLES / 2 ;          
	srch.fail_val    = m_Period; 
	srch.search_val  = & search_result ;
	srch.setup_run = searchCallBack ;
    srch.low_pass =  FALSE;
}
void
CSCCompareSideWideSkew::setFsetTset(unsigned int signal,  unsigned int fmt)
{
    
    unsigned int halfPer        = static_cast<unsigned int>( 0.500*m_Period );
    setFset( SigAllChannel,  0, DIS_EDGE, DIS_EDGE, DIS_EDGE, DIS_EDGE );
    setTset( SigAllChannel , 0, halfPer, halfPer, halfPer, halfPer );
    switch ( Edge) {
    case 0 : //T1
	    setFset( signal,  0, fmt, RT_FMT_DZ, DIS_EDGE, DIS_EDGE );
	    setTset( signal , 0, halfPer, 0, halfPer, halfPer );
	    break;
    case 1 : //T2
	    setFset( signal,  0, RT_FMT_DZ, fmt, DIS_EDGE, DIS_EDGE );
	    setTset( signal , 0, 0, halfPer, halfPer, halfPer );
	    break;
    case 2 : //T3
	    setFset( signal,  0, DIS_EDGE, RT_FMT_DZ, fmt, DIS_EDGE );
	    setTset( signal , 0, halfPer, 0, halfPer, halfPer );
	    break;
    case 3 : //T4
	    setFset( signal,  0, DIS_EDGE, DIS_EDGE, RT_FMT_DZ, fmt );
	    setTset( signal , 0, halfPer, halfPer, 0, halfPer );
	    break;

    }
    
}    

void
CSCCompareSideWideSkew::utilSetTandF
    ( unsigned int sigUtil, unsigned int fmt)
{
    unsigned int halfPer        = static_cast<unsigned int>( 0.500*m_Period );
    unsigned int threeFourthPer = static_cast<unsigned int>( 0.750*m_Period );
    //unsigned int narrowPer      = halfPer - 20000;
    //unsigned int widePer        = 20000;
    if (RT_FMT_EH == fmt)
        setFset( sigUtil,   0, RT_FMT_DH, RT_FMT_DL, DIS_EDGE,  DIS_EDGE);
    else
        setFset( sigUtil,   0, RT_FMT_DL, RT_FMT_DH, DIS_EDGE,  DIS_EDGE);
    setTset( sigUtil,       0, halfPer,   0,    threeFourthPer, threeFourthPer );
}

double CSCCompareSideWideSkew::levels(bool term)
{
    double vih = 2.0;
    double vil = 0.0;
    double range = 8.0;
    double voh, vol ;
    voh = vol = (vih+vil)/2.0 ;

    
    csc::UINT32 signalId = signalIdFor ( SigAllChannel );
    m_dpin96Type->setVIL( signalId, range, vil );
    m_dpin96Type->setVIH( signalId, range, vih );
    m_dpin96Type->setVOL( signalId, range, vol );
    m_dpin96Type->setVOH( signalId, range, voh );
    m_dpin96Type->setVIHH( signalId, range, voh );
    if (term)
        m_dpin96Type->setDriveModeVIHH( signalId);
    else
        m_dpin96Type->setDriveModeHiZ(signalId);
    return voh;
}
int
CSCCompareSideWideSkew::c2C_wide_validate(CSCDpin96CompCalMode CalMode)
{
    unsigned int signalNumber = SigAllChannel;
    //    unsigned  int signalNumber = 0;

    CSCKalosRT RT;
    
    unsigned int tstFmts[] = { RT_FMT_EH, RT_FMT_EL,DIS_EDGE};
    const char *fmt_name[] = {"EH", "EL"};
    int i;
    int T1 = 0;
    int T4 = 3;
    unsigned int uramStrartaddr = 0;
    DeskewData = new char[10000];
    stringstream  sout;
    teTaskResult /*result,*/ overall_result ;
    teDcAnswer do_slot(keDC_CANCEL);
    bool term, dual, narrow;
    CSCRelayBoard Rbd (m_slot9Dibu);
    
    term = dual = narrow = false;
    const char* calModeName(0);
    switch (CalMode)
    {
    case CSCDpin96CompCalTerm1:       term = true; calModeName =  "Term1Mode"; break;
    case CSCDpin96CompCalHiZ1:        calModeName =  "HiZ1Mode"; break;
    case CSCDpin96CompCalTerm2:       term = dual = true;calModeName =  "Term2Mode"; break;
    case CSCDpin96CompCalHiZ2:        dual = true; calModeName =  "HiZ2Mode";break;
    case CSCDpin96CompCalNarrowTerm1: narrow = term = true; calModeName =  "NarrowTerm1Mode";break;
    case CSCDpin96CompCalNarrowHiZ1:  narrow = true; calModeName =  "NarrowHiZ1Mode";break;
    case CSCDpin96CompCalNarrowTerm2: narrow = dual = true; calModeName =  "NarrowTerm2Mode"; break;
    case CSCDpin96CompCalNarrowHiZ2:  narrow = dual = term = true; calModeName =  "NarrowHiZ2Mode"; break;
    }
    getParams(m_DCInterface);
    // CSCCompareLevel::compare_mode(dual);
    overall_result = keTR_PASSED ;
    initSearch() ;
    setPeriod ( SigAllChannel, 0, m_Period );		
    // m_DCInterface->GetAnswer("Mount Relay base Loadboard.  connect the slot zero utility channel to the Paddle Board",keDlgType_OK, keDC_OK) ;
    // selectUtilityChnlToTestPoint ( SigUtil_0, 0 );
    dpinCardImpForSignal(0)->connectUtilityChnlToTestPoint
        (CSCDPIN96CardImp::Util_Ch0, CSCDPIN96CardImp::TestPt0);

    setUpUram( Page_Omni_All, uramStrartaddr );	  
    setOmniStartAddress ( SigAllChannel, uramStrartaddr );    
    // If we make this work, the module number will need to be real.
    turnOnLbSupply (0, CSC::Services::Dibu::DibuPowerSupplyP12V, AUTO_OFF);
    unsigned int numberOfSigs = numberOfSignales ( );
    CSCCompareLevel_multi Clvl(m_dpin96Type, levels(term));

    csc::UINT32 signalId = signalIdFor ( SigAllChannel );
    m_dpin96Type->enableComparator ( signalId /* csc::SignalID sigID */) ;
    for ( signalNumber = 0; signalNumber < numberOfSigs; signalNumber ++){	
	if ( signalNumber%96 == 0 )
    {
        int slot = slotNumberForSignal(signalNumber);
	    // turnOffLbSupply ( CSC::Services::Dibu::DibuPowerSupplyP12V);
        // sprintf (DeskewData,
        //     "Install the Paddle Board in Slot: %d.  Or, Press Cancel to skip to the next slot", slot);
	    // do_slot = m_DCInterface->GetAnswer(DeskewData,keDlgType_OKCANCEL, keDC_OK) ;
	    // turnOnLbSupply ( CSC::Services::Dibu::DibuPowerSupplyP12V, AUTO_OFF);
        Rbd.slot(slot);
        do_slot = Rbd.promptPresent(m_DCInterface, keDlgType_OKCANCEL);
	}
    if (do_slot == keDC_OK)
    {
    	Vplist[1] = signalNumber ;
        Rbd.connectCompareDeskew(signalNumber);
    	MicroSecDelay::wait(10000);
    	for ( Edge = T1 ; Edge <= T4 ; Edge++ ){
    		for ( i = 0 ; tstFmts[i] != DIS_EDGE ; i++ ){
    			unsigned int fmt = tstFmts[i] ;
                if (m_DCInterface->CheckState() == keCMD_STOP)
                    throw keTR_ABORTED;
                utilSetTandF( SigUtil_0, fmt );
    			setFsetTset(signalNumber, fmt) ;
                Clvl.format_levels( signalIdFor(signalNumber), fmt);
    			RT.w_rt_search(&srch);
                search_result -= 1e12 * Rbd.delay(signalNumber);
    			sprintf(DeskewData, "Sig: %d CalMode:%s   T%d %s \t%20.10g ps",
						signalNumber,calModeName ,Edge + 1, fmt_name[i], search_result-.5*m_Period );
    			sout << DeskewData;
				//m_DCInterface->LogMessage(1,sout);   			
				sout.str("");
    			//result = ((search_result-.5*m_Period) > limit ) ? keTR_PASSED : (overall_result = keTR_FAILED ) ;
                            //m_DCInterface->SetChannelResult(result, signalNumber);
				//m_DCInterface->m_dlog->DLog((int)CalMode * 100000 + signalNumber * 10 + (i * 10000) + Edge, DeskewData,(search_result-.5*m_Period),limit, (search_result-.5*m_Period) , U_s, "", DiagSupportLib::GetSlotNumber(), -1);
				//m_DCInterface->m_dlog->DLog((int)CalMode * 100000 + signalNumber * 10 + (i * 10000) + Edge,DiagSupportLib::GetSlotNumber(), -1,(search_result-.5*m_Period),0,limit,(search_result-.5*m_Period),DLOG_SCALE_PICO,DLOG_UNIT_SEC,DeskewData);
				//Checking limits and generate output with dlog
				m_DCInterface->m_dlog->DLog(
			/* int                   testINumber    */ (int)CalMode * 100000 +  (i * 10000) + Edge,
			/* int                   slot           */ slotNumberForSignal ( signalNumber ),
			/* int                   channel        */ signalNumber%96,
			/* double                value          */ (search_result-.5*m_Period) * 1e-12,
			/* double                expected       */ TR_NO_FLOAT,
					/* double                loLimit*/ limit * 1e-12,
					/* double                hiLimit*/ srch.hi_limit* 1e-12,
			/* DCV::DLOG_SCALE_ENUM  displayScaling */ DLOG_SCALE_PICO,
			/* DCV::DLOG_UNIT_ENUM   baseUnit       */ DLOG_UNIT_SEC,
			/* const char           *comment        */ DeskewData
			/* int                   numDigits      */ /* default*/
			/* DCV::STDF_RATIO_ENUM  stdfRatio      */ /* default*/
		);
    	    }
	}
    }
    }
    // watch the module parameter in a multi IMA system
    turnOffLbSupply (0, CSC::Services::Dibu::DibuPowerSupplyP12V);
    stopOmniPatternRun ( );
    delete []DeskewData;
    return overall_result ;
}
       	
