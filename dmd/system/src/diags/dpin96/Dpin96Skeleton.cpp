#include <iostream>
#include <stdlib.h>

#include "CscDmdApi.h"
#include "dcInterfaceDef.h"

#include "CInstrumentManager.h"
#include "DPIN96Type.h"
#include "DPIN96CardImp.h"

#include "CSCDiagSigGroup.h"

#include "CDiagControl.h"
#include "Dpin96Skeleton.h"
#include <iostream>
#include <math.h>


#include "temp_datalog2.h"
#include "Util.h"
#include "CSCFormatLogicManager.h"
#define SPE_CONTROLLER_REV2
#include "cd_pg.h"
#include "CSCAbortTestException.h"
#include "CSCFormatLogicRAM.h"
#include "cosmlib/time/MicroSecDelay.h"

//------------------------------------------------------------------------------
//
using namespace csc;
using namespace std;
using namespace CSC::Services;
using namespace CSC::DMD;
using namespace CSC::Diag;
using namespace dpin96 ;
using namespace csc_rt ;
using LTXC::Cosmos::MicroSecDelay;

const int numVectors = 64 ;
const int startAddr = 0 ;
const int num_vectors_functional = 8192;

#define DIS_EDGE ((RtTgFmt)0x40)


const int NUM_WORDS_PER_VECT    = 7;
const int NUM_WORDS_PER_CAPTURE = 3;
  
// Choose one of the above two incr values, depending on which
// access port we are using.
#define VLC_CACHE_ADDR        A_VMC_VLC_DIRECT_ACCESS_0  
#define CLC_CACHE_ADDR        A_VMC_CLC_DIRECT_ACCESS_0  
#define VMC_CACHE_INCREMENT   (8)
#define  VALUE_PER_LINE  8 

const int by7Pat[] = { 0, 0, 1, 1, 0, 1, 0 } ;

static const string Str = "Newly requested Format might already exist in RAM" ;

static U32 MdataOne[] = {
   //[0:31]	[32:63]     [64:95]	[96:127]    [128:159]	[160:191]   [192:223]
   //fset,tset	parameter   FP bits      w3          w4          w5          w6
   //STIL TAG  		    Opcode            
   0x00000000,	0x00000000, 0xFFFF0000, 0xFFFFFFFF, 0x00000000, 0x00000000, 0x00000000,
	//this does incr and brings '1' to M port for all chans
   };
/*
static U32 MdataOneFset2[] = {
   //[0:31]	[32:63]     [64:95]	[96:127]    [128:159]	[160:191]   [192:223]
   //fset,tset	parameter   FP bits      w3          w4          w5          w6
   //STIL TAG  		    Opcode            
   0x00000002,	0x00000000, 0xFFFF0000, 0xFFFFFFFF, 0x00000000, 0x00000000, 0x00000000,
	//this does incr and brings '1' to M port for all chans
   };
static U32 MNdataOne[] = {
   //[0:31]	[32:63]     [64:95]	[96:127]    [128:159]	[160:191]   [192:223]
   //fset,tset	parameter   FP bits      w3          w4          w5          w6
   //STIL TAG  		    Opcode            
   0x00000000,	0x00000000, 0xFFFF0000, 0xFFFFFFFF, 0xFFFFFFFF, 0x0000FFFF, 0x00000000,
	//this does incr and brings '1' to M&N port for all chans
   };
static U32 MNOdataOne[] = {
   //[0:31]	[32:63]     [64:95]	[96:127]    [128:159]	[160:191]   [192:223]
   //fset,tset	parameter   FP bits      w3          w4          w5          w6
   //STIL TAG  		    Opcode            
   0x00000000,	0x00000000, 0xFFFF0000, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
	//this does incr and brings '1' to M&N port for all chans
   };
static U32 MNOdataOneFset1[] = {
   //[0:31]	[32:63]     [64:95]	[96:127]    [128:159]	[160:191]   [192:223]
   //fset,tset	parameter   FP bits      w3          w4          w5          w6
   //STIL TAG  		    Opcode            
   0x00000001,	0x00000000, 0xFFFF0000, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
	//this does incr and brings '1' to M&N port for all chans
   };
static U32 NdataOne[] = {
   //[0:31]	[32:63]     [64:95]	[96:127]    [128:159]	[160:191]   [192:223]
   //fset,tset	parameter   FP bits      w3          w4          w5          w6
   //STIL TAG  		    Opcode            
   0x00000000,	0x00000000, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x0000FFFF, 0x00000000,
	//this does incr and brings '1' to N port for all chans
   };
static U32 NdataOneFset2[] = {
   //[0:31]	[32:63]     [64:95]	[96:127]    [128:159]	[160:191]   [192:223]
   //fset,tset	parameter   FP bits      w3          w4          w5          w6
   //STIL TAG  		    Opcode            
   0x00000002,	0x00000000, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x0000FFFF, 0x00000000,
	//this does incr and brings '1' to N port for all chans
   };
static U32 NdataOneFset1[] = {
   //[0:31]	[32:63]     [64:95]	[96:127]    [128:159]	[160:191]   [192:223]
   //fset,tset	parameter   FP bits      w3          w4          w5          w6
   //STIL TAG  		    Opcode            
   0x00000001,	0x00000000, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x0000FFFF, 0x00000000,
	//this does incr and brings '1' to N port for all chans
   };
static U32 OdataOne[] = {
   //[0:31]	[32:63]     [64:95]	[96:127]    [128:159]	[160:191]   [192:223]
   //fset,tset	parameter   FP bits      w3          w4          w5          w6
   //STIL TAG  		    Opcode            
   0x00000000,	0x00000000, 0x00000000, 0x00000000, 0x00000000, 0xFFFF0000, 0xFFFFFFFF,
	//this does incr and brings '1' to O port for all chans
   };
static U32 NOdataOne[] = {
   //[0:31]	[32:63]     [64:95]	[96:127]    [128:159]	[160:191]   [192:223]
   //fset,tset	parameter   FP bits      w3          w4          w5          w6
   //STIL TAG  		    Opcode            
   0x00000000,	0x00000000, 0x00000000, 0x00000000, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
	//this does incr and brings '1' to N&O port for all chans
   };
static U32 NOdataOneFset1[] = {
   //[0:31]	[32:63]     [64:95]	[96:127]    [128:159]	[160:191]   [192:223]
   //fset,tset	parameter   FP bits      w3          w4          w5          w6
   //STIL TAG  		    Opcode            
   0x00000001,	0x00000000, 0x00000000, 0x00000000, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
	//this does incr and brings '1' to N&O port for all chans
   };
static U32 MOdataOne[] = {
   //[0:31]	[32:63]     [64:95]	[96:127]    [128:159]	[160:191]   [192:223]
   //fset,tset	parameter   FP bits      w3          w4          w5          w6
   //STIL TAG  		    Opcode            
   0x00000000,	0x00000000, 0xFFFF0000, 0xFFFFFFFF, 0x00000000, 0xFFFF0000, 0xFFFFFFFF,
	//this does incr and brings '1' to M&O port for all chans
   };
*/
static U32 MdataZero[] = {
   //[0:31]	[32:63]     [64:95]	[96:127]    [128:159]	[160:191]   [192:223]
   //fset,tset	parameter   FP bits      w3          w4          w5          w6
   //STIL TAG  		    Opcode            
   0x00000000,	0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
	//this does incr and brings '0' to M port for all chans
   };
const unsigned int VECWORDS   = NUM_WORDS_PER_VECT  ;

test_case skl_TestCases[] = {
	//drive_format	dram_data_set		set_is_fail     invert  fmtType 
	//	expect_format	  dram_data_clear	ports	
    //	{"DUZ",	"LX",	MdataOne, MdataZero,	true,	D_ONLY,	false,	PZ_LX},
    //	{"DU",	"HLV",	MdataOne, MdataZero,	true,	D_ONLY,	false,	TRPL_E_FMTS},
    //	{"DUZ",	"TX",	MdataOne, MdataZero,	true,	D_ONLY,	false,	DUZ_TX_FMTS},
    //	{"DU",	"HLX",	MdataOne, MdataZero,	true,	D_ONLY,	false,	HLX_DU_FMTS},
    //	{"DU",	"HLT",	MdataOne, MdataZero,	true,	D_ONLY,	false,	DBL_E_D_FMTS},
    //	{"DUZ",	"LT",	MdataOne, MdataZero,	true,	D_ONLY,	false,	DBL_D_E_FMTS},
    //	{"DU",	"O",	MdataOne, MdataZero,	true,	D_ONLY,	false, 	OW_FMTS},
	{"DU",	"L",	MdataOne, MdataZero,	true,	D_ONLY,	false, 	REGULAR_FMTS},
	{"DU",	"L",	MdataOne, MdataZero,	false,	D_ONLY,	true,	REGULAR_FMTS},
	{"DU",	"X",	MdataOne, MdataZero,	true,	D_ONLY,	false,	REGULAR_FMTS},
	{"DZ",	"L",	MdataOne, MdataZero,	true,	D_ONLY,	false,	REGULAR_FMTS},
	{"UZ",	"H",	MdataOne, MdataZero,	true,	D_ONLY,	false,	REGULAR_FMTS},
	{"DU",	"H",	MdataOne, MdataZero,	false,	D_ONLY,	false,	REGULAR_FMTS},
	{"DZ",	"T",	MdataOne, MdataZero,	false,	D_ONLY,	false,	REGULAR_FMTS},
	{"DZ",	"V",	MdataOne, MdataZero,	true,	D_ONLY,	false,	REGULAR_FMTS},
	{"U",	"HL",	MdataOne, MdataZero,	false,	E_ONLY,	false,	REGULAR_FMTS},
	{"D",	"HL",	MdataOne, MdataZero,	true,	E_ONLY,	false,	REGULAR_FMTS},
	{"END",	"END",	NULL,	  NULL,		false,	D_ONLY,	false,	REGULAR_FMTS}

};
//static CalTimeChannel calTimes[N_CHNL] [4]; /* calUtilTimes,*/

/*-----------------------------------------------------------------------------
 *
 *
 */
Dpin96Skeleton::Dpin96Skeleton(unsigned int slot)
    : m_cscSigGroup ( 0 ),
      iSlot ( slot )

{
    createSgnalGroup ( );
    
    test ( );
}

/*-----------------------------------------------------------------------------
 *
 *
 */
Dpin96Skeleton::~Dpin96Skeleton ( )
{
    // tell the instrumnet mannager we are done.
    // this will delete all the dpin96cardimps and dpin96type.
    CSCInstrumentManager::getIMInstance()->detachedInstrumentManager ( );

    delete m_cscSigGroup;
}

/*-----------------------------------------------------------------------------
 * This routine creats the signal group for the dpin channels, loads the signal
 * map to hardware and get the DPIN96Type. There is only one DPIN96Type per test.
 */
void
Dpin96Skeleton::createSgnalGroup ( bool initInstrument )
{

    m_cscSigGroup = new CSCDiagSigGroup(iSlot, csc::keInstrumentType_DPin96);

    CSCInstrumentType *InstrumentType = CSCRM_ServicesResMapInterfaceImpl::getInterface()
	->getInstrumentTypePtr( csc::keInstrumentType_DPin96 );

    m_dpin96Type  = (CSCDPIN96Type*) InstrumentType;

    if ( 0 == m_dpin96Type  ) {
	m_dlog->DLogTestMessage(0, "No DPIN96 Type available" );
	return;
    }

    if ( initInstrument ) m_dpin96Type->initInstruments ( );

    // this has to be done after initializing the instrument.
    m_cscSigGroup->loadResource ( );

}

/*-----------------------------------------------------------------------------
 *
 *
 */
CSCDPIN96CardImp*
Dpin96Skeleton::dpinCardImpForSigId ( unsigned int signalId ) 
{
    return m_dpin96Type->getDpin96CardImp ( signalId  );
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
Dpin96Skeleton::test ( )
{
    unsigned int slot = 0;

    // get the signal id for channel 0 on slot 0
    //    csc::UINT32 signalId = m_cscSigGroup->signalIdFor(0, slot);
    // get the signal id for all channels on slot 0
    csc::UINT32 signalId = m_cscSigGroup->signalIdFor(CSC::Diag::SigAllChannel, slot);
    CSCDPIN96CardImp* dpin96CardImp  = dpinCardImpForSigId ( signalId );
    // get the signal id for all channels on slot 0
    //    signalId = m_cscSigGroup->signalIdFor(CSC::Diag::SigAllChannel, slot);
    pDPIN96 = dpin96CardImp;
    pRT     = pDPIN96->getKalosRT ( );

    initForAtestRun (signalId, 0);
    return;

    // a second way to get the cardimp using the slot
    //CSCDPIN96CardImp *dpin96CardImp2 = m_dpin96Type->getDpin96CardImpBySlot(slot);

    CSCDPIN96PlanetATE * pate = dpin96CardImp->getpPate( );

    // set the current i highlimit for one channel going directly to the pate
    pate->setIHighLimit ( signalId, 2e-6, 1e-6, dpin96CardImp->getNvm ( ));

    // set the current i highlimit for one channel going through dpin96 type
    m_dpin96Type->setPPmuIHighLimit ( signalId, 2e-6, 1e-6 );

    // get the signal id for all channels on slot 0
    //    signalId = m_cscSigGroup->signalIdFor(CSC::Diag::SigAllChannel, slot);

    // set the current i highlimit for all channels going directly to the pate
    //    pate->setIHighLimit ( signalId, 2e-6, 1e-6, dpin96CardImp->getNvm ( ));

    // set the current i highlimit for all channels going through dpin96 type
    //    m_dpin96Type->setPPmuIHighLimit ( signalId, 2e-6, 1e-6 );

    //start of new code
    bool testPassed = true;
    initForAlltestRuns(signalId);
    for (int testcase = 0 ; skl_TestCases[testcase].dram_data_set != NULL ; testcase++ ){
	sout << "Drive " << skl_TestCases[testcase].drive_format << " Expect " << skl_TestCases[testcase].expect_format << endl;
	//	LogMessage(sout, keDCLOG_ALL);
	initForAtestRun (signalId, testcase);
	if ( pgAndDatalog() != keTR_PASSED) testPassed = false ;
    }
}

void
Dpin96Skeleton :: initForAlltestRuns(csc::UINT32 signalId)
{
	int period = 0 ;
			//range,vih,vil,voh,vol
	pe_levels lev = { 8.0, 2.0, 0.0, .5, .5 };
	m_skip_loadAllPins = 0 ;
	//Set the debug flag in the param file
	//to skip loading of format logic memory...
	//	GetIntParameter("Omni Diagnostics/DEBUG FLAG",  &m_skip_loadAllPins );
	setSlice(0);
	chk_pg_1brd_offset_cd_vplist_init(m_BoardOffset);
	pRT->w_rt_init_vars();
	pDPIN96->init(m_BoardOffset);
	pDPIN96->enableComparator(dpin96::SIG_SysAll);
	pRT->w_rt_vp_init(m_BoardOffset);
	pRT->w_rt_set_err_loop_same(RT_VP_ALL_CH,  RT_TG_ERR_LOOP_DD_TO_COMP_LO_HI);
	pRT->w_K2write(IC0, R_IC_SF_BRD_LOOP_EN, 0);//Set SF fail loopback from IC to Omni.
	chk_pg_cd_period_init();
	pDPIN96->enableComparator(dpin96::SIG_SysAll);
	//	GetIntParameter("Omni Diagnostics/PERIOD",  &period ); what is the period??
	if ( period ) {
		cd_period = period * 1e-9 ;
	}
	setup_period_ram(); 
	setup_pe( signalId, lev );
	init_calram();           
}

void
Dpin96Skeleton:: initForAtestRun(csc::UINT32 signalId, int testcase)
{
    CSCFormatLogicRAM* pRAM = CSCFormatLogicRAM::getInstance();
    U08 drv_fmt, exp_fmt;
    //    U08 hiz_fmt, drv_lo_fmt, drv_prime_fmt, drv_pz_fmt ;
    
    //prepare tg history ram, just for debug of diag itself.
    cd_init_fp(0, 63, false, false);
    dramSetups(testcase); //sets m_count
    setup_uram(Page_Omni_All, 0, 0, m_count );//uses m_count
    
    loadFormats(testcase, drv_fmt, exp_fmt);
    setup_fset(signalId,drv_fmt, exp_fmt);
    setup_tset(signalId);
    
    //    if ( ! m_skip_loadAllPins ) pRAM->loadAllPins(pDPIN96);  
    pRAM->loadAllPins(pDPIN96); 
}

void
Dpin96Skeleton::setup_period_ram()
{
   RtU nPeriod;

   convertPer(cd_period, nPeriod );
   pRT->w_rt_tg_set_period(ALL_OMNI, 0, nPeriod);   
}

void
Dpin96Skeleton::setup_pe(csc::UINT32 signalId, pe_levels& levels)
{

    const double  range = levels.range ; // 8.0;
    const double   vih = levels.vih ;
    const double   vil = levels.vil;
    const double   vo = levels.voh ;
    int ch, base_ch, top_ch ;
    int nullPins = dpin96::IC_VPM_SYS_NULL;

    int allPins = pDPIN96->getVPM()->getBoardAll(); 
    check_bi_fifo_busy(10);
    pRT->w_rt_vp_set_vp(RT_VP_ALL_CH);
    pRT->w_K2write(IC0, R_IC_CH_REG, allPins);

    //    pDPIN96->setVIH( allPins, range, vih );
    //    pDPIN96->setVIL( allPins, range, vil );
    //    pDPIN96->setVOH( allPins, range, vo );
    //    pDPIN96->setVOL( allPins, range, vo );
    //    pDPIN96->>disableVClamp(allPins);
    //new dpin96 type functions mk
    m_dpin96Type->setVIH( signalId, range, vih );
    m_dpin96Type->setVIL( signalId, range, vil );
    m_dpin96Type->setVOH( signalId, range, vo );
    m_dpin96Type->setVOL( signalId, range, vo );
    m_dpin96Type->disableVClamp( signalId );

    base_ch = 0 ; // m_BoardOffset*n_board_chnl ;
    top_ch = n_board_chnl ; // base_ch + n_board_chnl - 1 ;
    for(ch=base_ch; ch<top_ch; ch++){
       pDPIN96->loadPateDataByPin( ch, A_PE_DRV_CNTL, 0xF );
    }
    // for(int ch=!startChnl; ch<n_board_chnl; ch=ch+2){ //orig. - startChnl=2
    for(ch=base_ch; ch<top_ch; ch=ch+2){
	    //Driver Source Selection: DATA_(1-#)
	    pDPIN96->loadPateDataByPin( ch, A_PE_DRV_DIN_T, 0x0 ); //0x80
	    pDPIN96->loadPateDataByPin( ch, A_PE_DRV_CFG, 0x0 );  // 0x9 Sel-D0-OR=0, Sel-En0=0, Sel-D0=1
    }
    // pDPIN96->driverEnable(allPins);
    pRT->w_rt_vp_set_vp(RT_VP_NULL);
    pRT->w_K2write(IC0, R_IC_CH_REG, nullPins);
}

void
 Dpin96Skeleton::init_calram()
{
	pRT->w_rt_vp_set_vp(RT_VP_ALL_CH);
	for (int i=0; i<S_TG_CAL_RAM; i++)  {
		pRT->w_K2writeOffset(ALL_OMNI, R_TG_CAL_RAM, i, 0x400);
	}
	pRT->w_rt_vp_set_vp(RT_VP_NULL);
}


void
Dpin96Skeleton::setup_tset(csc::UINT32 signalId, 
			   unsigned int offset,
			   unsigned int t0TimeInPecoSecond,
			   unsigned int t1TimeInPecoSecond,
			   unsigned int t2TimeInPecoSecond,
			   unsigned int t3TimeInPecoSecond )
{
   m_dpin96Type->setTiming(signalId, offset, 0, t0TimeInPecoSecond );
   m_dpin96Type->setTiming(signalId, offset, 1, t1TimeInPecoSecond );
   m_dpin96Type->setTiming(signalId, offset, 2, t2TimeInPecoSecond );
   m_dpin96Type->setTiming(signalId, offset, 3, t3TimeInPecoSecond );
}

void
Dpin96Skeleton::setup_tset(csc::UINT32 signalId)
{
   RtU nPeriod;
   //   RtU lclVp[] = { 1, RT_VP_ALL_CH } ;

   convertPer(cd_period, nPeriod );
   RtU t1 =       0; //drv
   RtU t2 =    nPeriod/2 + 1250 ; //exp 1250 is approx. internal err loop delay in OMNI1 
   RtU t3 =    nPeriod/4;    
   RtU t4 =    3*nPeriod/4 ;  

   //   pRT->w_rt_tg_set_t2(lclVp, 0, &t2);  
   //   pRT->w_rt_tg_set_t3(lclVp, 0, &t3);
   //   pRT->w_rt_tg_set_t4(lclVp, 0, &t4); 
   // //new dpin96 type functions mk

   setup_tset ( signalId, 0, t1, t2, t3, t4 );
}

void
Dpin96Skeleton::cd_init_fp(U32 start_stor, U32 stor_vect, bool stv_mode, bool sof_mode)
{
	
	RtHistCtrl fpCtrl ;
	csc_rt::UINT64 strt = start_stor ;
	pRT->w_rt_vp_set_vp(RT_VP_ALL_CH);
	for (U32 i=0; i<stor_vect-1; i++)  {
		pRT->w_K2writeOffset(ALL_OMNI, R_TG_HST_RAM, i, 0x0);
	}
	fpCtrl.stop_cyc_cnt = stor_vect ;
	pRT->w_rt_hist_set_addr(ALL_OMNI, 0);
	if ( start_stor == 0 ){
		fpCtrl.arm_first_cyc = true ;
		fpCtrl.trig_first_cyc = true ;
	}
	else{
		fpCtrl.arm_first_cyc = false ;
		fpCtrl.trig_first_cyc = false ;
		pRT->w_rt_hist_set_arm_en(ALL_OMNI, RT_HIST_ARM_ALL, RT_HIST_ARM_URAM_ADDR );
		pRT->w_rt_hist_set_arm_val(ALL_OMNI, RT_HIST_ARM_URAM_ADDR, &strt );
		pRT->w_rt_hist_set_trig_en(ALL_OMNI, RT_HIST_TRIG_ALL, RT_HIST_TRIG_URAM_ADDR );
		pRT->w_rt_hist_set_trig_val(ALL_OMNI, RT_HIST_TRIG_URAM_ADDR, &strt );
	}
	fpCtrl.stv_on = stv_mode ;
	fpCtrl.sof_on = sof_mode ;
	fpCtrl.tga_exp = 1 ;
	fpCtrl.tgb_exp = 1 ;
	fpCtrl.tgc_exp = 1 ;
	fpCtrl.tgd_exp = 1 ;
	pRT->w_rt_hist_set_ctrl(ALL_OMNI, fpCtrl);
}

void
Dpin96Skeleton::dramSetups(int testcase)
{
    
    setDramPattern(Page_MemCtrl_All, testcase);
    //transfer dram to sram (prime)
    prime_from_dram(Page_MemCtrl_0, 0, m_count);
    prime_from_dram(Page_MemCtrl_1, 0, m_count);
}

int
Dpin96Skeleton::setup_uram(U32 pageData, int uramaddr, int lvmstart,
			   U32 cycCount )
{
   char buf[1024];
   // const int uramAddr = 0;               // URAM data load address

   pRT->w_rt_asm_init(TRUE);
   sprintf(buf, "%d:   fca_rst fcb_rst", uramaddr);
   pRT->w_rt_asm_uram(buf);
   lvmstart |= 0x80000000;
   sprintf(buf, "%d:   next if [lv]  lvmstart=%lu lvmcount=%lu ", 
	   uramaddr+1, (unsigned long) lvmstart, cycCount);
   strcat(buf,  "eset=0  lcnt lvm fca_en fcb_en  "); 
   // Enable external capture ram (aka deep capture memory).
   pRT->w_rt_asm_uram(buf);
   sprintf(buf, "%d:   stop ",uramaddr+2 );
   // Enable external capture ram (aka deep capture memory).
   pRT->w_rt_asm_uram(buf);
   int status = pRT->w_rt_asm_load(ALL_OMNI, uramaddr);
   // Set pattern starting location
   pRT->w_K2write(ALL_OMNI, R_PG_URAM_ADD, uramaddr);

   return status;
}

bool
Dpin96Skeleton::loadFormats(int testcase, U08& drv_fmt, U08& exp_fmt)
{
	bool status = true;
	unsigned long drv_pos, exp_pos ;
	CSCFormatLogic* pFormat;
	bool invert = skl_TestCases[testcase].invert ;
	try{	
		CSCFormatLogic::UPDATEPORTDATA Selection;
		CSCFormatLogicManager* pManager = CSCFormatLogicManager::getInstance();
		CSCFormatLogicRAM* pRAM = CSCFormatLogicRAM::getInstance();

		pFormat = pManager->getFormat(skl_TestCases[testcase].drive_format);
		switch (skl_TestCases[testcase].ports){
		default:
		case D_ONLY :
			Selection.push_back(std::pair< CSCFormatLogic::FmtMUXSel, bool >(pFormat->Sel_LV_M,invert));
			break;
		case E_ONLY :
			Selection.clear();
			break;
			
		}
		pFormat->fixDataPorts(Selection);
		if ( pRAM->addFmtLogic(pFormat, drv_pos)== false ) 
			throw domain_error("CSCDynamicFormatLogic::loadFormats out of RAM locations for drv fmt");
		if ( pRAM->getFmtLogic(drv_pos) != pFormat ){
			sout << Str << endl;
			//			LogMessage(sout, keDCLOG_ALL);
		}
		drv_fmt = pRAM->getFmtLogic(drv_pos)->getFormat();

		pFormat = pManager->getFormat(skl_TestCases[testcase].expect_format);
		switch ( skl_TestCases[testcase].ports) {
		default:
		case D_ONLY :
			Selection.clear();
			break;
		case E_ONLY :
			Selection.push_back(std::pair< CSCFormatLogic::FmtMUXSel, bool >(pFormat->Sel_LV_M,invert));
			break;
		}
		pFormat->fixDataPorts(Selection);
		if ( pRAM->addFmtLogic(pFormat, exp_pos) == false )
			throw domain_error("CSCDynamicFormatLogic::loadFormats out of RAM locations for exp fmt");
		if ( pRAM->getFmtLogic(exp_pos) != pFormat ){
			sout << Str << endl;
			//			LogMessage(sout, keDCLOG_ALL);
		}
		exp_fmt = pRAM->getFmtLogic(exp_pos)->getFormat();
	}
	catch(CSCErrorException& cscError){
	    //catching csc exception
	    status = false;
	    CSCOutputImpl* msg = CSCOutputImpl::getInstance();
	    msg->output(Error_T, cscError.getMessage().c_str());
	}
	catch(const exception& error){
	    //catching out specific exception
	    status = false ;
	    cerr << error.what() << endl;
	}
	return status ;
}


void
Dpin96Skeleton::setup_fset(csc::UINT32 signalId, 
			   unsigned int offset,
			   unsigned int fset0,
			   unsigned int fset1,
			   unsigned int fset2,
			   unsigned int fset3)
{
   unsigned int allTgsFormat = ( fset3 << 24 ) |
       ( fset2 << 16 ) | ( fset1 << 8 )| fset0 ;

   m_dpin96Type->setFormat(signalId, offset, allTgsFormat);
}

void
Dpin96Skeleton::setup_fset(csc::UINT32 signalId, U08& drv_fmt, U08& exp_fmt)
{
//   RtU lclVp[] = { 1, RT_VP_ALL_CH } ;

//    RtTgFmt f = (RtTgFmt) drv_fmt ; 
//    pRT->w_rt_tg_set_f1(lclVp, 0, &f);

//    f = (RtTgFmt) exp_fmt ; 
//    pRT->w_rt_tg_set_f2(lclVp, 0, &f);

//    f = DIS_EDGE ;
//    m_dpin96Type->setFormat(signalId, 2, temp_f);

//    pRT->w_rt_tg_set_f4(lclVp, 0, &f);   

   setup_fset (signalId, 0, DIS_EDGE, DIS_EDGE, 
	       exp_fmt, drv_fmt );
   
}

int
Dpin96Skeleton::check_bi_fifo_busy(unsigned int timeout)
{
   csc::UINT32  fifoDepth;
   const unsigned int    MAX_DEPTH = 8;

   CSCMessageDriverInterface *p_msgDvr = CSCMessageDriverInterface::getInstance();
   CSCTesterMode  *tmode = CSCTesterMode::getInstance();

   if (tmode->getTesterMode() == csc::keSimulation)  return(0);

   fifoDepth = 9999;
   while ((fifoDepth > MAX_DEPTH) && (timeout > 0))  {
      int slot = pDPIN96->getSlot();
      fifoDepth = p_msgDvr->readData(slot, A_BI_FF_DPTH);
      MicroSecDelay::wait(1000);
      timeout--;
   }

   if (timeout == 0)  {
      cerr << "Warning:  timeout occurred in check_bi_fifo_busy()!" << endl;
      return (-1);
   }
   return(0);
}

// This function is used to manually prime the vectors into the memory
// controller.  This is necessary to make sure vector data is present when a
// pattern burst starts.
void
Dpin96Skeleton::prime_from_dram(U32 pageData, U32 addr, U32 count )
{
	assert(pDPIN96 != 0);
	//"Priming from dram addr " << hex << addr << dec << endl;
	// Disable run mode, in order to write to other VGEN ctrl bits.
	pDPIN96->writeDPIN96Reg(pageData, A_VMC_VGEN_CSR, 0x0080);
	
	// Reset the VMC sequencer
	pDPIN96->writeDPIN96Reg(pageData, A_VMC_VGEN_CSR, 0x8000);
	// Set vector start addr pointer
	pDPIN96->writeDPIN96Reg(pageData, A_VMC_PVC_RUN_PTR, addr);
	// Init the VMC sequencer.  How does this differ from a reset?
	pDPIN96->writeDPIN96Reg(pageData, A_VMC_VGEN_CSR, 0x0400);
	CSCUtil::wait(10.0E-06);
	// set run mode #1 (MCFPGA compatible)
	pDPIN96->writeDPIN96Reg(pageData, A_VMC_VGEN_CSR, 0x0081);
	CSCUtil::wait(10.0E-06);    
}

teTaskResult
Dpin96Skeleton::pgAndDatalog()
{
	pg_action();
	stop_pg();
	if ( cd_inv_btest(cd_vplist, R_TG_FP_LF_SHFT, M_TG_FP_LF_SHFT, 0, m_expectLFSR) == false )
		return keTR_FAILED ;
	else return keTR_PASSED ;
}

void Dpin96Skeleton::convertPer(double per, RtU& period )
{
   period = (RtU)rint(per*1e12); //kalos rt routines take ps for period/egde
}

void Dpin96Skeleton::setDramPattern(U32 pageData,int testcase)
{
   std::vector<RT_BIT> Bitstream ;
   unsigned int vec, vword, fail_val ;
   m_count = 3 * sizeof(by7Pat)/sizeof(int) ;
   mc_init(pageData); //resets MCFPGA
   setVectorAddress(pageData, 0); //start at 0, this isn't a dram diag
   m_failCount = 0 ;
   fail_val = ( skl_TestCases[testcase].expect_format == "X") ? 0 : 1 ;
   for ( vec = 0 ; vec < m_count ; vec++ ) {
	   if (by7Pat[vec%7]) {
	        if ( skl_TestCases[testcase].set_is_fail == true ) {
			m_failCount += fail_val ;
			Bitstream.push_back(fail_val);
		}
		else Bitstream.push_back(0);
		for (vword = 0 ; vword < VECWORDS; vword ++ )
		       writeDramWord(pageData, (vword%VECWORDS), skl_TestCases[testcase].dram_data_set[ vword%VECWORDS ]);
	   }
	   else{
		if ( skl_TestCases[testcase].set_is_fail == false ) {
			m_failCount += fail_val ;
			Bitstream.push_back(fail_val);
		}
		else Bitstream.push_back(0);
		for (vword = 0 ; vword < VECWORDS; vword ++ )
		       writeDramWord(pageData, (vword%VECWORDS), skl_TestCases[testcase].dram_data_clear[ vword%VECWORDS ]);
	   }
   }
   flushVLCtoDram(pageData);

   pRT->w_rt_vp_set_vp(RT_VP_ALL_CH);
   pRT->w_rt_LFSR_init(0);//seed lFSR
	
   m_expectLFSR = pRT->w_rt_LFSR_calc((RtU) m_count, &Bitstream[0]);

   sout << "Expect LFSR value =  0x" << hex << m_expectLFSR << dec << endl;
   //   LogMessage(sout, keDCLOG_ALL);
   //   this->CheckState();
}

void
Dpin96Skeleton::setVectorAddress(unsigned int pageData, unsigned int startaddr)
{
   
	// set auto-fetch & flush
	pDPIN96->writeDPIN96Reg(pageData, A_VMC_VLC_CSR, 0x0083);
	// set vector start addr
	pDPIN96->writeDPIN96Reg(pageData, A_VMC_VLD_PTR, startaddr);
	check_VLD_busy(pageData);
}

bool
Dpin96Skeleton::cd_inv_btest(U32* vp, RtAddress addr, U32 mask, U32 offset, U32 exp)
{
	unsigned long test_num, btest_test_num ;
	bool status = true ;
	U32 act, inv_act, inv_exp ;
	U32 i, chan, chans, f_act[MAX_CHANNELS] ;
	
	if ( pRT->w_rt_vp_set_vp_map(dpin96::RT_VP_CD1, vp) == ERROR ) return ERROR;
	pRT->w_rt_vp_set_vp(dpin96::RT_VP_CD1);
	inv_exp = ~exp & mask ;
	pRT->w_K2write(ALL_OMNI, R_OM_INV_RD, 0);
	act = mask & pRT->w_K2readOffset(ALL_OMNI, addr, offset);
	TPESetTestCount(btest_test_num=0);
	if ( dlg_btest(pRT->w_RtGetRegAddress(addr), act, exp) ){
		status = false ;
		chans = vp[0] ;
		for ( i = 0 ; i < chans ; i++ ){
			chan = vp[i+1] ;
			pRT->w_rt_vp_set_vp(chan);
			act = mask & pRT->w_K2readOffset(ALL_OMNI, addr, offset);
			f_act[chan] = act ;
		}
		btest_test_num++ ; test_num++ ;
		TPESetTestCount(test_num);
		pbtest96(pRT->w_RtGetRegAddress(addr), vp, f_act, exp);
	}
	else { btest_test_num+=2 ; test_num+=2 ; };	
	if ( exp == 0 ) { TPESetTestCount(test_num+2); return status ; }
	pRT->w_rt_vp_set_vp(dpin96::RT_VP_CD1);
	pRT->w_K2write(ALL_OMNI, R_OM_INV_RD, 1);
	inv_act = mask & pRT->w_K2readOffset(ALL_OMNI, addr, offset);
	TPESetTestCount(btest_test_num);
	if ( dlg_btest(pRT->w_RtGetRegAddress(addr), inv_act, inv_exp) ){
		status = false ;
		chans = vp[0] ;
		for ( i = 0 ; i < chans ; i++ ){
			chan = vp[i+1] ;
			pRT->w_rt_vp_set_vp(chan);
			inv_act = mask & pRT->w_K2readOffset(ALL_OMNI, addr, offset);
			f_act[chan] = inv_act;
		}
		btest_test_num++ ; test_num++ ;
		TPESetTestCount(test_num);
		pbtest96(pRT->w_RtGetRegAddress(addr), vp, f_act, inv_exp);
	}
	else { btest_test_num+=2 ; test_num+=2 ; };	
	TPESetTestCount(test_num);
	pRT->w_K2write(ALL_OMNI, R_OM_INV_RD, 0);
	return status ;
}

void
Dpin96Skeleton::stop_pg()
{
	//Stop the omni pattern burst, and shut down the pipe to cache
	//on MCFPGA.
	pRT->w_K2write(OMNI, R_OM_PG_STOP, 0x1);
	pDPIN96->writeDPIN96Reg(Page_MemCtrl_0, A_VMC_VGEN_CSR, 0x0080);
	pDPIN96->writeDPIN96Reg(Page_MemCtrl_1, A_VMC_VGEN_CSR, 0x0080);
	CSCUtil::wait(1.0e-06);
}

void
Dpin96Skeleton::writeDramWord(unsigned int pageData,
			      unsigned int wordOffset, unsigned int data)
{
   assert(wordOffset < static_cast<unsigned int>(NUM_WORDS_PER_VECT));

   unsigned int vlcAddr ;
   vlcAddr = VLC_CACHE_ADDR + (((wordOffset%NUM_WORDS_PER_VECT)) * VMC_CACHE_INCREMENT);
   pDPIN96->writeDPIN96Reg(pageData, vlcAddr, data);
   //increment_VLC_addr(pageData, wordOffset);
   if ((wordOffset % NUM_WORDS_PER_VECT) == (NUM_WORDS_PER_VECT - 1))
         // Increment the vector memory pointer.
         pDPIN96->writeDPIN96Reg(pageData, A_VMC_VLC_CSR, 0x400);
}

void
Dpin96Skeleton::flushVLCtoDram(unsigned int pageData)
{
	// Flush once after last write.
	pDPIN96->writeDPIN96Reg(pageData, A_VMC_VLC_CSR, 0x200);
	check_VLD_busy(pageData);
}

void
Dpin96Skeleton::pg_action()
{

	pRT->w_rt_vp_set_vp(RT_VP_NULL); //OMNI bug
	if ( pRT->w_rt_pg_start(OMNI, 0, (RT_RST_PG|RT_RST_FP), 0.0) == ERROR ){
		sout << endl;
		sout << "CSCDynamicFormatLogic::pg_action pg_start returns error" << endl ;
		//		LogMessage(sout, keDCLOG_ALL);
		//force datalog error, we are not expecting LFSR to have 0 
		pRT->w_rt_vp_set_vp(RT_VP_ALL_CH);
		pRT->w_rt_LFSR_init(0);//clears lFSRs
		pRT->w_rt_vp_set_vp(RT_VP_NULL);
	}
}

int 
Dpin96Skeleton::pbtest96(U32 addr, U32 *vplist, U32 *actlist, U32 exp) 
{ 
  int i, j, fail_count, cur_chan_idx ;
  stringstream  sout;
  
  if ( static_cast<int>(vplist[0]) > n_board_chnl ) return 1 ;

  fail_count = 0;
  sout << hex;
  sout <<  endl;
  //  LogMessage(sout, keDCLOG_ALL );
  sout <<  endl;
  //  LogMessage(sout, keDCLOG_ALL );
  sout << "addr 0x" << addr << " expect value 0x" << exp << endl;
  //  LogMessage(sout, keDCLOG_ALL );
  sout << "\t\t\t----------------------------------expect value " << exp << "------------------------------------" << endl;
  //  LogMessage(sout, keDCLOG_ALL );

  cur_chan_idx = 1 ;
  for ( i = 0 ; i < n_board_chnl ; i++ ) {
	  if ( i & ( i%8 ) == 0 ) { 
		  sout << endl ;
		  //		  LogMessage(sout, keDCLOG_ALL );
	  }
	  sout << getSlotStr() << ((i>=N_OMNI_CHNL)? "s1 " : "s0 ") ;
	  sout << dec << "(ch " << i << ".." << i+7 << ") "  << '\t' << hex ;
	  for ( j = 0 ; j < CHAN_PER_LINE ; j++,i++ ) {
		  if ( i == ( static_cast<int>( vplist[cur_chan_idx]) % n_board_chnl) ) {
		    sout << " 0x" << actlist[vplist[cur_chan_idx]] ;
		    if ( actlist[vplist[cur_chan_idx]] == exp ) {
			    sout << "    " ;
		    }
		    else{
			    sout << "<F> " ;
			    fail_count++;
		    }
		    cur_chan_idx++ ;
		  }
		  else sout << " -------- " ;
	  }
	  i--;
	  sout << endl ;
	  //	  LogMessage(sout, keDCLOG_ALL );
  }
  
  sout << endl;
  //  LogMessage(sout, keDCLOG_ALL );

  sout << dec;
  //  LogMessage(sout, keDCLOG_ALL );

  return fail_count;
}

bool Dpin96Skeleton::check_VLD_busy(unsigned int page, unsigned int csr_timeout)
{
	unsigned int singlePage;
	
	U32 csr_busy = 0xffffffff;
      
	//keDpin96_VMC is the only version supported
	// Broadcast read is not allowed.  Check one page (memory controller) at
	// a time, regardless of page select value supplied by the caller.
	// Check lower memory controller (0).
	for (singlePage = Page_MemCtrl_0;
	   singlePage <= Page_MemCtrl_1; singlePage++) {
	
	 while (((csr_busy & 0x3000000) != 0) && (csr_timeout > 0)) {
	    pDPIN96->readDPIN96Reg(singlePage, A_VMC_VLC_CSR, csr_busy);
	    csr_timeout--;
	 }
	 if (csr_timeout == 0) {
	    sout << "Warning:  timeout while setting VMC_VLD_PTR for page "
	    << singlePage << " ! " << endl;
	    //	    LogMessage(sout, keDCLOG_ALL);
	    return(true);
	 }
	}
	return(false);
}

//resets MCFPGA depending on firmware version, waits for 10usec
void Dpin96Skeleton::mc_init(U32 pageData)
{
   // Andy says that VMC_RST is currently a no-op.  2006-FEB-03.
   pDPIN96->writeDPIN96Reg(pageData, A_VMC_RST, 1);
   // do not poll MC_DM_STAT, just wait 10 usec, per Dennis Meyer, 2005-04-27
   CSCUtil::wait(10.0E-06);
}
