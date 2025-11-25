/**********************************************************************
 * Module:	CSCDynamicFormatLogic.cpp
 *
 * Author:	Ovi Chitayat
 *		Copyright 2006, Credence Systems Corporation
 *
 * Purpose:	Test Formats as defined by new dynamic format generation
 *		implemented for STIL.
 *
 * Notes:	See
 *		$Diamond/dmd_doc/CUP/SwDocs/ DPIN96_Eventbased_Timing_Translation.doc
 *		$Diamond/dmd_doc/CUP/SwDocs/EventsToFormatMap.doc
 *		modeled after (copied and massaged from) CSCMCDramDiag.cpp
 **********************************************************************/

#include <iostream>
#include <math.h>


#include "CSCFormatLogicManager.h"
#include <string>
#include <map>
#define SPE_CONTROLLER_REV2
#include "cd_pg.h"
#include "CSCAbortTestException.h"
#include "map"
#include "string"
#include "UtilImpl.h"
#include "CSCRelayBoard.h"
#include "CSCLimitCheckingLogger.h"
///<SPR_128061>	- redefinition problem
#ifdef H
#undef H
#endif
///</SPR_128061>

#include "TestIDRegistry_chk.h"
#include "testerbus/manager/TesterBusIf.h"
#include <stdexcept>

using namespace csc;
using namespace std;
using namespace CSC::Diag;
using namespace dpin96 ;
using namespace csc_rt ;
using namespace CSC::Services::Dibu ;
using namespace LTXC;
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
static U32 MdataZero[] = {
   //[0:31]	[32:63]     [64:95]	[96:127]    [128:159]	[160:191]   [192:223]
   //fset,tset	parameter   FP bits      w3          w4          w5          w6
   //STIL TAG  		    Opcode
   0x00000000,	0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
	//this does incr and brings '0' to M port for all chans
   };
const unsigned int VECWORDS   = NUM_WORDS_PER_VECT  ;

test_case TestCases[] = {
	//drive_format	dram_data_set		set_is_fail     invert  fmtType
	//	expect_format	  dram_data_clear	ports
	{"DUZ",	"LX",	MdataOne, MdataZero,	true,	D_ONLY,	false,	PZ_LX},
	{"DU",	"HLV",	MdataOne, MdataZero,	true,	D_ONLY,	false,	TRPL_E_FMTS},
	{"DUZ",	"TX",	MdataOne, MdataZero,	true,	D_ONLY,	false,	DUZ_TX_FMTS},
	{"DU",	"HLX",	MdataOne, MdataZero,	true,	D_ONLY,	false,	HLX_DU_FMTS},
	{"DU",	"HLT",	MdataOne, MdataZero,	true,	D_ONLY,	false,	DBL_E_D_FMTS},
	{"DUZ",	"LT",	MdataOne, MdataZero,	true,	D_ONLY,	false,	DBL_D_E_FMTS},
	{"DU",	"O",	MdataOne, MdataZero,	true,	D_ONLY,	false, 	OW_FMTS},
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

static CalTimeChannel calTimes[N_CHNL] [4]; /* calUtilTimes,*/

CSCDynamicFormatLogic ::CSCDynamicFormatLogic()
{
	setDCInterface(this) ;
	m_displayUtil = new DiagDisplayUtil ( this );
	CdTgAllCh[0] = 1 ; CdTgAllCh[1] = RT_VP_ALL_CH ;
	term_tweak = 0 ;  /* AC Cal Adjustment for recieve terminations (ps)*/
    trace_tweak = 0;  // Value in psec added to round trip delay (ps)
    traceLength = 0;  // Trace length to the common node (milli-inch)
    ptestTag = "" ;
	datalogFileP = NULL ;
    m_period = 10;
    pDibu = NULL;
    TermMidVoltage = false ;

}
CSCDynamicFormatLogic ::~CSCDynamicFormatLogic()
{
	if ( datalogFileP ) { fclose(datalogFileP) ; datalogFileP = NULL ; }
	delete m_displayUtil;
}
double
CSCDynamicFormatLogic::lmin(U32 num, double* nums)
{
	if ( num <= 0 ) return 0.0 ;
	double ret = nums[0] ;
	for ( U32 i=1 ; i < num ; i++ ) if ( nums[i] < ret ) ret = nums[i] ;
	return ret ;
}
double
CSCDynamicFormatLogic::lavr(U32 num, double* nums)
{
	if ( num <= 0 ) return 0.0 ;
	if ( num == 1 ) return *nums ;
	double sum = 0.0 ;
	for ( U32 i=0 ; i < num ; i++ ) sum += nums[i] ;
	return sum/num;
}
double
CSCDynamicFormatLogic::lmax(U32 num, double* nums)
{
	if ( num <= 0 ) return 0.0 ;
	double ret = nums[0] ;
	for ( U32 i=1 ; i < num ; i++ ) if ( nums[i] > ret ) ret = nums[i] ;
	return ret ;
}
double
CSCDynamicFormatLogic ::lstdev(U32 n, double* v)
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
int
CSCDynamicFormatLogic::writeCalDataToDisk()
{
	FILE* fp ;
	char fname[512] ;
	int items = 0 ;
	sprintf(fname, "/csc/proj/Diamond/PROJECTS/DPIN-Accuracy-Improvement/ToolsRawData/CalData/calData%s_%s.dat", serialNum.c_str(),dateTimeStr().c_str());
	fp = fopen(fname, "wb");
	if ( fp ) {
		items = fwrite((void*)calTimes,sizeof(calTimes),1,fp);
		fclose(fp) ;
	}
	return items ;
}

std::string
CSCDynamicFormatLogic::dateTimeStr()
{
	char dateStr[100] ;
	struct tm* ptm ;
	time_t t = time (0);
	struct tm tmBuf;
	ptm = localtime_r(&t, &tmBuf);
	sprintf(dateStr,"%02d_%02d_%02d_%02d_%02d_%04d",
		ptm->tm_hour, ptm->tm_min, ptm->tm_sec,ptm->tm_mon+1,ptm->tm_mday,ptm->tm_year+1900 );
	return dateStr ;
}
int
CSCDynamicFormatLogic::readCalDataFromDisk()
{
	FILE* fp ;
	int items = 0 ;
	char fname[512] ;
	sprintf(fname, "/csc/proj/Diamond/PROJECTS/DPIN-Accuracy-Improvement/ToolsRawData/CalData/calData.dat");
	fp = fopen(fname, "rb");
	if ( fp ) {
		items = fread((void*)calTimes, sizeof(calTimes),1,fp);
		fclose(fp) ;
	}
	return items;

}
void
CSCDynamicFormatLogic::fill_vec (double fill, double *x)
{
	for (U32 j = 0; j < cd_vplist.get()[0]; ++j) *x++ = fill;
}
/* Multiply a vector by a constant */
void
CSCDynamicFormatLogic::scale_vec (double factor, double *x)
{
	for (U32 j = 0; j < cd_vplist.get()[0]; ++j) *x++ *= factor;
}
void
CSCDynamicFormatLogic::copy_vec (double *src, double *dst)
{
	for (U32 j = 0; j < cd_vplist.get()[0]; ++j)  *dst++ = *src++;
}
void
CSCDynamicFormatLogic::sum_vec (double *x, double *sum)
{
	for (U32 j = 0; j < cd_vplist.get()[0]; ++j) *sum++ += *x++;
}
void
CSCDynamicFormatLogic::adjustCal()
{
	for (U32 chan = 0 ; chan < MAX_CH_QTY ; chan++ ) {
		U32 ch = cd_vplist.get()[chan+1] ;
		for (int edge= (int)T1 ; edge <= (int)T4 ; edge++) {
			calTimes[ch][edge].unmux.dh.val += (U32)(adjustDH/19.53125) ;
			calTimes[ch][edge].unmux.dl.val += (U32)(adjustDL/19.53125) ;
			calTimes[ch][edge].eh.val += (U32)(adjustEH/19.53125) ;
			calTimes[ch][edge].el.val += (U32)(adjustEL/19.53125) ;
		}
	}
}
// void CSCDynamicFormatLogic::save_deskew(NvmTag tag, RtTgEdge edge, double *vallist)
// {
//     U32 ed = edge2nvm(edge);
//     CSCSDPIN96Nvm *myNvm = pDPIN96->getNvm();
//
//     assert (CSCSDPIN96Nvm::et___DO_NOT_USE__ != tag);
//     for (U32 j = 1; j <= *cd_vplist; ++j)
//     {
//         U32 ch = cd_vplist.get()[j] % 96;
//         myNvm->setAcCalibrationData(ch, tag, ed, *vallist++);
//     }
// }
// void CSCDynamicFormatLogic::get_deskew(NvmTag tag, RtTgEdge edge, double *vallist)
// {
//     U32 ed = edge2nvm(edge);
//     CSCSDPIN96Nvm *myNvm = pDPIN96->getNvm();
//
//     assert (CSCSDPIN96Nvm::et___DO_NOT_USE__ != tag);
//     for (U32 j = 1; j <= *cd_vplist; ++j)
//     {
//         U32 ch = cd_vplist.get()[j] % 96;
//         myNvm->getAcCalibrationData(ch, tag, ed, *vallist++);
//     }
// }
//stores cal values in a global data structure
void
CSCDynamicFormatLogic::save_deskew(RtTgFmt fmt, RtTgEdge edge, U32 *vallist)
{

	U32 timingEdgeNumber = edge2nvm(edge), calVal ;
	CSCSDPIN96Nvm::ENvmDataTag edgeType = fmt2nvm (fmt);
	CSCSDPIN96Nvm    *myNvm    = pDPIN96->getNvm();
	for (U32 j = 1; j <= cd_vplist.get()[0]; ++j)
	{
		CalTlsbTime *ptr;
		U32 chan = cd_vplist.get()[j];
		U32 ch = chan % n_board_chnl ;
		switch (fmt) {
			case RT_FMT_DH: ptr = &calTimes[chan][edge].unmux.dh; break;
			case RT_FMT_DL: ptr = &calTimes[chan][edge].unmux.dl; break;
			case RT_FMT_EH: ptr = &calTimes[chan][edge].eh; break;
			case RT_FMT_EL: ptr = &calTimes[chan][edge].el; break;
			case RT_FMT_OW: ptr = &calTimes[chan][edge].ow; break;
			case RT_FMT_DZ: ptr = &calTimes[chan][edge].dz; break;
			default:
				return ;
		}
		myNvm->setAcCalRegValue (ch, edgeType, timingEdgeNumber, calVal = *vallist);
		if ( fmt == RT_FMT_DZ ) { //last 'real' format, assume all data is there to compute composite cal vals
		      calVal = (calTimes[chan][edge].eh.val + calTimes[chan][edge].el.val)/2  ;
		      edgeType = CSCSDPIN96Nvm::et_AcCal_StrbZ ;
		      myNvm->setAcCalRegValue (ch, edgeType, timingEdgeNumber, calVal ); // StrbZ => C_ET

		      edgeType = CSCSDPIN96Nvm::et_AcCal_StrbHZ ;
		      myNvm->setAcCalRegValue (ch, edgeType, timingEdgeNumber, calVal ); // StrbHZ => C_EH_ET

		      edgeType = CSCSDPIN96Nvm::et_AcCal_StrbLZ ;
		      myNvm->setAcCalRegValue (ch, edgeType, timingEdgeNumber, calVal ); // StrbLZ => C_EL_ET

		      edgeType = CSCSDPIN96Nvm::et_AcCal_StrbV ;
		      myNvm->setAcCalRegValue (ch, edgeType, timingEdgeNumber, calVal);

		      edgeType = CSCSDPIN96Nvm::et_AcCal_StrbLV ;
		      myNvm->setAcCalRegValue (ch, edgeType, timingEdgeNumber, calVal);

		      edgeType = CSCSDPIN96Nvm::et_AcCal_StrbHV ;
		      myNvm->setAcCalRegValue (ch, edgeType, timingEdgeNumber, calVal);
		}
		ptr->valid = TRUE;
		ptr->val = calVal ;
		vallist++;
	}
}

CSCSDPIN96Nvm::ENvmDataTag CSCDynamicFormatLogic::fmt2nvm (RtTgFmt fmt)
{
    switch (fmt)
    {
    case RT_FMT_DH: return CSCSDPIN96Nvm::et_AcCal_DH ;
    case RT_FMT_DL: return CSCSDPIN96Nvm::et_AcCal_DL ;
    case RT_FMT_EH: return CSCSDPIN96Nvm::et_AcCal_CH ;
    case RT_FMT_EL: return CSCSDPIN96Nvm::et_AcCal_CL ;
    case RT_FMT_OW: return CSCSDPIN96Nvm::et_AcCal_OPENW ;
    case RT_FMT_DZ: return CSCSDPIN96Nvm::et_AcCal_DHIZ ;
    default:
        return CSCSDPIN96Nvm::et___DO_NOT_USE__;
    }
}
U32 CSCDynamicFormatLogic::edge2nvm (RtTgEdge edge)
{
    switch (edge)
    {
    default:
        assert (false);
    case T1: return 0;
    case T2: return 1;
    case T3: return 2;
    case T4: return 3;
    }
}
#define MAX_BASE_FMTS 6
#define NUM_OF_FMTS	64
static U32 calRamImage[S_TG_CAL_RAM0/*2data_bit*64fmt*/]; /* buffer for one temp ch - Kburstwrite()*/

static RtTgFmt allFmats[NUM_OF_FMTS] = {
	RT_FMT_DL,		RT_FMT_DH,		RT_FMT_DADDR_M,		RT_FMT_DADDR_N,		RT_FMT_DDG_M,
	RT_FMT_DDG_N,	RT_FMT_DDG_O,	RT_FMT_DDG_P,		RT_FMT_DLV_M,		RT_FMT_DLV_N,
	RT_FMT_DLV_O,  	RT_FMT_DSRC1,		RT_FMT_DSRC2,		RT_FMT_DZ,
	RT_FMT_DDF,   	RT_FMT_DLV_N_PRE_Z,  RT_FMT_DADDR_M_,	RT_FMT_DLV_N__PRE_Z,	RT_FMT_DADDR_N_, RT_FMT_DDG_M_,
	RT_FMT_DDG_N_,	RT_FMT_DDG_O_,	RT_FMT_DDG_P_,		RT_FMT_DLV_M_,		RT_FMT_DLV_N_,
	RT_FMT_DLV_O_,	RT_FMT_DLV_P_,	RT_FMT_DSRC1_,		RT_FMT_DSRC2_,		RT_FMT_LVM_HIZ,
	/* Compare Formats */
	RT_FMT_EL,		RT_FMT_EH ,		RT_FMT_EADDR_M,		RT_FMT_EADDR_N,		RT_FMT_EDG_M,
	RT_FMT_EDG_N,	RT_FMT_EDG_O,	RT_FMT_EDG_P,		RT_FMT_ELV_M,		RT_FMT_ELV_N,
	RT_FMT_ELV_O,	RT_FMT_ELV_P,	RT_FMT_ESRC1,		RT_FMT_ESRC2,		RT_FMT_OW ,
	RT_FMT_DC,		RT_FMT_EM,		RT_FMT_EADDR_M_,	RT_FMT_EADDR_N_,	RT_FMT_EDG_M_,
	RT_FMT_EDG_N_,	RT_FMT_EDG_O_,	RT_FMT_EDG_P_,		RT_FMT_ELV_M_,		RT_FMT_ELV_N_,
	RT_FMT_ELV_O_,	RT_FMT_ELV_P_,	RT_FMT_ESRC1_,		RT_FMT_ESRC2_,		RT_FMT_ELVN_MLO,
	RT_FMT_EDMDUT,  RT_FMT_MASK_M,	RT_FMT_MASK_N,		RT_FMT_EV };

void
CSCDynamicFormatLogic::getCalRamImage(U32 ch, RtTgEdge t, U32 fmt_idx, U32 data_bit)
{
	U32 val, fmt_out;
	fmt_out = allFmats[fmt_idx];
	switch( fmt_out) {
		case RT_FMT_DL: val = calTimes[ch][t].unmux.dl.val; break;
		case RT_FMT_DH:	val = calTimes[ch][t].unmux.dh.val; break;
		case RT_FMT_DZ:	val = calTimes[ch][t].dz.val; break;
                case RT_FMT_EL:	val = calTimes[ch][t].el.val; break;
		case RT_FMT_EH:	val = calTimes[ch][t].eh.val; break;
		case RT_FMT_OW:	val = calTimes[ch][t].ow.val; break;
		case RT_FMT_EM:
		case RT_FMT_EV:
			val = ( calTimes[ch][t].el.val + calTimes[ch][t].eh.val ) >> 1;
			break;
		case RT_FMT_DADDR_M:
		case RT_FMT_DADDR_N:
		case RT_FMT_DDG_M:
		case RT_FMT_DDG_N:
		case RT_FMT_DDG_O:
		case RT_FMT_DDG_P:
		case RT_FMT_DLV_M:
		case RT_FMT_DLV_N:
		case RT_FMT_DLV_O:
		case RT_FMT_DSRC1:
		case RT_FMT_DSRC2:
		case RT_FMT_DDF:
			val = (data_bit == 0)?calTimes[ch][t].unmux.dl.val:calTimes[ch][t].unmux.dh.val;
			break;
		case RT_FMT_MASK_M:
		case RT_FMT_MASK_N:
		case RT_FMT_EADDR_M:
		case RT_FMT_EADDR_N:
		case RT_FMT_EDG_M:
		case RT_FMT_EDG_N:
		case RT_FMT_EDG_O:
		case RT_FMT_EDG_P:
		case RT_FMT_ELV_M:
		case RT_FMT_ELV_N:
		case RT_FMT_ELV_O:
		case RT_FMT_ELV_P:
		case RT_FMT_ESRC1:
		case RT_FMT_ESRC2:
		case RT_FMT_ELVN_MLO:
		case RT_FMT_EDMDUT:
			val = (data_bit == 0) ?calTimes[ch][t].el.val:calTimes[ch][t].eh.val;
			break;
		case RT_FMT_DLV_N_PRE_Z:
		case RT_FMT_DLV_N__PRE_Z:
		case RT_FMT_DDG_M_:
		case RT_FMT_DDG_N_:
		case RT_FMT_DDG_O_:
		case RT_FMT_DDG_P_:
		case RT_FMT_DLV_M_:
		case RT_FMT_DLV_N_:
		case RT_FMT_DLV_O_:
		case RT_FMT_DLV_P_:
		case RT_FMT_DSRC1_:
		case RT_FMT_DSRC2_:
		case RT_FMT_LVM_HIZ:
			val = (data_bit == 0)?calTimes[ch][t].unmux.dh.val:calTimes[ch][t].unmux.dl.val;
			break;
		case RT_FMT_EADDR_M_:
		case RT_FMT_EADDR_N_:
		case RT_FMT_EDG_M_:
		case RT_FMT_EDG_N_:
		case RT_FMT_EDG_O_:
		case RT_FMT_EDG_P_:
		case RT_FMT_ELV_M_:
		case RT_FMT_ELV_N_:
		case RT_FMT_ELV_O_:
		case RT_FMT_ELV_P_:
		case RT_FMT_ESRC1_:
		case RT_FMT_ESRC2_:
			val = (data_bit == 0) ?calTimes[ch][t].eh.val:calTimes[ch][t].el.val;
			break;
		default:
			return ;

	}
	calRamImage[data_bit*(S_TG_CAL_RAM0/2) + fmt_idx] = val;
}


//reads from cal data structure and loads to deskew cal registers/memories
void
CSCDynamicFormatLogic::writeCalRam()
{
    int  T;
	U32 fmt_idx, i, ch, chans, data_bit;

	for (chans=cd_vplist.get()[0], i=0; i<chans; i++) {
		ch = cd_vplist.get()[i+1];
		if ( ch >= N_CHNL ) continue ;
		pRT->w_rt_vp_set_vp(ch);
		for (T=(int)T1; T<=(int)T4; T++) {
			for (data_bit=0; data_bit<=1; data_bit++) {
				for (fmt_idx=0; fmt_idx < NUM_OF_FMTS; fmt_idx++) {
					getCalRamImage(ch, (RtTgEdge)T, fmt_idx, data_bit); /* fill calRamImage */
				}
			}
			switch (T) {
				case T1: pRT->w_K2burstwrite(OMNI, R_TG_CAL_RAM0, 0, S_TG_CAL_RAM0, calRamImage); break;
				case T2: pRT->w_K2burstwrite(OMNI, R_TG_CAL_RAM1, 0, S_TG_CAL_RAM1, calRamImage); break;
				case T3: pRT->w_K2burstwrite(OMNI, R_TG_CAL_RAM2, 0, S_TG_CAL_RAM2, calRamImage); break;
				case T4: pRT->w_K2burstwrite(OMNI, R_TG_CAL_RAM3, 0, S_TG_CAL_RAM3, calRamImage); break;
			}
		}

	}
	pRT->w_rt_vp_set_vp(RT_VP_NULL);
	return;
}
void
CSCDynamicFormatLogic::compound_pulse_get_prop_delay()
{
	prop_delay = traceLength * 180e-15 + trace_tweak; /* 180 ps/inch from Johnson */
}
double
CSCDynamicFormatLogic::compound_pulse_period ()
{
	return 2 * COMPULSE_ACTIVE_TIME + 20e-12;
}
double
CSCDynamicFormatLogic::compound_pulse_drive_time()
{
	return COMPULSE_ACTIVE_TIME - prop_delay;
}
double
CSCDynamicFormatLogic::compound_pulse_expect_time()
{
	return COMPULSE_ACTIVE_TIME + prop_delay - term_tweak;
}
void
CSCDynamicFormatLogic::unused_edges (RtTgEdge edgea, RtTgEdge edgeb, RtTgEdge *edgec, RtTgEdge *edged)
{

	unsigned int edgeTemp=(unsigned int)T1;
	while (edgeTemp == (unsigned int)edgea || edgeTemp == (unsigned int)edgeb)
		++edgeTemp;
	*edgec=(RtTgEdge)edgeTemp;
	edgeTemp = (1 + edgeTemp);
	while (edgeTemp == (unsigned int )edgea || edgeTemp == (unsigned int)edgeb)
		++edgeTemp;
	*edged=(RtTgEdge)edgeTemp;
}
RtAddress
CSCDynamicFormatLogic::edge2addr (RtTgEdge edge)
{
	switch (edge)
	{
		case T1: return R_TG_CAL_RAM0;
		case T2: return R_TG_CAL_RAM1;
		case T3: return R_TG_CAL_RAM2;
		case T4: return R_TG_CAL_RAM3;
		default:
			my_printf("CSCDynamicFormatLogic::edge2addr:Invalid edge for cal ram address");
			return 0;
	}
}
void
CSCDynamicFormatLogic::wr2calram(U32 ch, RtAddress addr, RtTgFmt fmt, U32 val)
{
	pRT->w_rt_vp_set_vp(ch);
	pRT->w_K2writeOffset(ALL_OMNI, addr, 0x3f & fmt, val);
	pRT->w_K2writeOffset(ALL_OMNI, addr, (0x3f & fmt)+64, val);
	pRT->w_rt_vp_set_vp(RT_VP_NULL);

}

//reads from the HW and calls the other save_deskew to store in data structures.
void
CSCDynamicFormatLogic::save_deskew(RtTgFmt fmt)
{
	U32 buf[MAX_CH_QTY] ;
	U32 *ptr ;
	RtAddress addr ;
	unsigned int edge;
	U32 j;
	U32 offset ;
	RtTgFmt fmt1 ;
	U32 chan ;

	// std::vector<std::vector<unsigned int> > calValues ;
	fmt1 = fmt ;
	offset  = 0x0 ;
	switch (fmt ) {
		case RT_FMT_DH :
			offset = 0 ; // (U32)-0x1D ; // (U32)-0x37 ;
			break;
		case RT_FMT_DL :
			offset = 0 ; // (U32)-0x21 ; // (U32)-0x26 ;
			break;
		case RT_FMT_OW :
		case RT_FMT_EH :
			offset = 0 ; // (U32)-0x3B ; // (U32)-0x1C ;
			break;
		case RT_FMT_EL :
			offset = 0 ;
			break;
		default:
			offset = 0x0 ;
			break;

	}
	//OW and DZ assume EH, EL and DH having been done already
	if ( fmt == RT_FMT_OW ) fmt1 = RT_FMT_EH ;
	if (fmt == RT_FMT_DZ ) fmt1 = RT_FMT_DH ;
	for (edge=(unsigned int) T1; edge <= (unsigned int)T4; ++edge)
	{
		ptr = buf ;
		addr = edge2addr((RtTgEdge)edge);
		for (j = 1; j <= cd_vplist.get()[0]; ++j)
		{
			chan = cd_vplist.get()[j];
			pRT->w_rt_vp_set_vp(chan);
			*ptr = pRT->w_K2readOffset (OMNI, addr, fmt1 & 0x3f );//use broadcast, assuming vp mem is set right
			if ( fmt == RT_FMT_OW ) {
				*ptr += pRT->w_K2readOffset (OMNI, addr, RT_FMT_EL & 0x3f );
				*ptr /= 2 ;
			}
			if ( fmt==RT_FMT_DZ ) *ptr -= 0x34 ; //about 1ns lag
			*ptr += offset ;
			ptr++;
		}
		save_deskew(fmt, (RtTgEdge)edge, buf);
	}
	pRT->w_rt_vp_set_vp(RT_VP_NULL);
}
void
CSCDynamicFormatLogic::cd_tset_pick (U32* vp, U32 es, double per, RtTgEdge edgea, RtTgEdge edgeb,
	double ta, double tb, double tc, double td)
{
	double times[4];
	RtTgEdge edgec, edged;

	unused_edges (edgea, edgeb, &edgec, &edged);
	times[edgea] = ta;
	times[edgeb] = tb;
	times[edgec] = tc;
	times[edged] = td;
	setup_tset(vp, es, per, times[T1], times[T2], times[T3], times[T4]);
}
void
CSCDynamicFormatLogic::cd_fset_pick(U32* vp, U32 es, RtTgEdge edgea, RtTgEdge edgeb,
	RtTgFmt fa, RtTgFmt fb, RtTgFmt fc, RtTgFmt fd)
{
	RtTgFmt fmts[4];
	RtTgEdge edgec, edged;

	unused_edges (edgea, edgeb, &edgec, &edged);
	fmts[edgea] = fa;
	fmts[edgeb] = fb;
	fmts[edgec] = fc;
	fmts[edged] = fd;
	setup_fset(vp, es, fmts[T1], fmts[T2], fmts[T3], fmts[T4]);
}
void CSCDynamicFormatLogic::UpdateCharParams()
{
	int temp ;
	bool status = DiagSupportLib::GetCharParameter("TerminateMidVoltage", temp );
	if (status == true && temp != 0)
		TermMidVoltage = true ;
	else
		TermMidVoltage = false ;
	if(!DiagSupportLib::GetCharParameter("spreadSheetFormat", temp ))
		temp = 1;
	spreadSheetFormat = (temp != 0 ) ? true : false ;
	if(!DiagSupportLib::GetCharParameter("EnableDataLogFile", temp ))
		temp = 1;
	en_datalogIntoFile = ( temp !=0 ) ? true  : false ;

	//Set the debug flag in the param file
	//to skip loading of format logic memory...
	if( !DiagSupportLib::GetCharParameter("DEBUG FLAG",  m_s_skip_loadAllPins ))
		m_s_skip_loadAllPins = 0;

	///<SPR_128061> does not exist in the "dcParams.xml"
	if( !DiagSupportLib::GetCharParameter("PERIOD",  m_period ))
		m_period = 10;
	///</SPR_128061>

	const char *chTemp = 0;
    if (!DiagSupportLib::GetCharParameter("Data_Collection_Directory", chTemp ))
        m_dir = "/csc/proj/Diamond/PROJECTS/DPIN-Accuracy-Improvement/ToolsRawData/Datalogs/";
    else
    	m_dir = chTemp;
}

void CSCDynamicFormatLogic::getParams(void)
{
    CSCRelayBoard::getParam(this);
}
bool
CSCDynamicFormatLogic::compound_pulse_pattern
    (CdCpPattern pat, RtTgFmt drv_fmt, RtTgEdge drv_edge, RtTgFmt cmp_fmt, RtTgEdge cmp_edge, double offset)
{
	RtTgFmt passive_fmt, recv_fmt;   /* Drive format to turn the edge off */
	// U32 sync_ch[] = { 1, RT_VP_UTIL_0 } ; /* Sync Channel vplist */
	int qty = 0;
	const U32 tset = 0;
	U32 fset ;
	char s[100];

	switch (drv_fmt)
	{
		case RT_FMT_DH: passive_fmt = RT_FMT_DL; break;
		case RT_FMT_DL: passive_fmt = RT_FMT_DH; break;
		default: ASSERT (FALSE); return ERROR;
	};
	if (TermMidVoltage)
		recv_fmt = RT_FMT_DZ;
	else
		recv_fmt = passive_fmt;
	/* Setup a global trace length constant for the type of calibration load board. */
	compound_pulse_get_prop_delay ();

	/* Everybody shares the tset */
	cd_tset_pick(CdTgAllCh, tset, compound_pulse_period(), drv_edge, cmp_edge,
		compound_pulse_drive_time(),			/* drv  */
		compound_pulse_expect_time(),		/* cmp  */
		compound_pulse_drive_time() + offset,/* lead */
		0);									/* zero */

	pRT->w_rt_asm_init(TRUE);
	for (fset = 0; fset < 2 * N_OMNI_CHNL; ++fset)
	{
		U32 vplist[1+N_OMNI/2] =  { 0 };
		U32 k;

		for (k = 1; k <= cd_vplist.get()[0]; ++k)
			if (cd_vplist.get()[k] % (N_OMNI_CHNL * 2) == fset)
				vplist[++vplist[0]] = cd_vplist.get()[k];
		if (vplist[0] == 0)
			continue;
		++qty;
		/* Each channel gets its own fset. */
		switch (pat)
		{
			case COM_PULSE_STEP:
					/* drv     cmp       lead       zero */
				cd_fset_pick(CdTgAllCh, fset, drv_edge, cmp_edge,	 /* Other Channels */
					drv_fmt,   RT_FMT_DC, passive_fmt, drv_fmt);
				cd_fset_pick(vplist, fset, drv_edge,  cmp_edge,	 /* Active Channel */
					RT_FMT_DC, cmp_fmt,  RT_FMT_DC, recv_fmt);
			break;
			case ODD_EVEN_STEP:
					/* drv     cmp       lead       zero */
				cd_fset_pick(CdTgAllCh, fset, drv_edge, cmp_edge,	 /* Other Channels */
					drv_fmt,   RT_FMT_DC, passive_fmt, drv_fmt);
				cd_fset_pick(vplist, fset, drv_edge,  cmp_edge,	 /* Active Channel */
					RT_FMT_DC, cmp_fmt,  RT_FMT_DC, RT_FMT_DZ);
			break;
			case ODD_EVEN_QUIET:
					/* drv     cmp       lead       zero */
				cd_fset_pick(CdTgAllCh, fset, drv_edge, cmp_edge,	 /* Other Channels */
					passive_fmt,   RT_FMT_DC, passive_fmt, passive_fmt);
				cd_fset_pick(vplist, fset, drv_edge,  cmp_edge,	 /* Active Channel */
					RT_FMT_DC, cmp_fmt,  RT_FMT_DC, RT_FMT_DZ);
				for (k = 1; k <= vplist[0]; ++k)
					vplist[k] ^= 1;
				cd_fset_pick(vplist, fset, drv_edge, cmp_edge,	 /* Driving Channel */
					drv_fmt,   RT_FMT_DC, passive_fmt, drv_fmt);
			break;
			case COM_PULSE_PULSE:
					/* drv     cmp       lead       zero */
				cd_fset_pick(CdTgAllCh, fset, drv_edge, cmp_edge,	 /* Other Channels */
					RT_FMT_DC, RT_FMT_DC, RT_FMT_DC, recv_fmt);
				cd_fset_pick(vplist, fset, drv_edge,  cmp_edge,	 /* Active Channel */
					drv_fmt,   cmp_fmt,   RT_FMT_DC, passive_fmt);
			break;
			case COM_PULSE_WINDOW:
					/* drv     cmp       trail      zero */
				cd_fset_pick(CdTgAllCh, fset, drv_edge, cmp_edge,	 /* Other Channels */
					drv_fmt,     RT_FMT_DC, RT_FMT_DC, passive_fmt);
				cd_fset_pick(vplist, fset, drv_edge,  cmp_edge,	 /* Active Channel */
					(RtTgFmt)RT_FMT_DIS_EDGE, RT_FMT_OW, cmp_fmt,  passive_fmt);
			break;
			default: ASSERT (FALSE); return ERROR;
		}
		// setup_fset(sync_ch, fset, RT_FMT_DL, RT_FMT_DL, RT_FMT_DL, RT_FMT_DL);
		if (precondition){
			sprintf(s, "eset=%d", ESET_PRECON);
			pRT->w_rt_asm_uram (s);
		}

		sprintf(s, "fset=%u fca_en", fset);//32_to_64_porting
		pRT->w_rt_asm_uram (s);
	}

	pRT->w_rt_asm_uram ("stop");
	if (pRT->w_rt_asm_load(OMNI, 0)==ERROR)
	{
		my_printf ("Uram assembler error");
		return false;
	}

	pRT->w_rt_asm_init(FALSE);
	if (precondition)
		qty *= 2;
	precondition = FALSE;
	sprintf(s, "%d: goto 0 if [!LC0]", qty - 1);
	pRT->w_rt_asm_uram (s);
	if (pRT->w_rt_asm_load(OMNI, 0)==ERROR)
	{
		my_printf ("Uram assembler error");
		return false;
	}

	/* Debug Flag int1 sets channel which gets the scope sync. */
	/*setup_fset(sync_ch, utilFset,
		//RT_FMT_DL, RT_FMT_DL, RT_FMT_DH,            RT_FMT_DL);
	setup_tset(sync_ch, 0, 2 * COMPULSE_ACTIVE_TIME,
		0,         5e-9,      COMPULSE_ACTIVE_TIME, 10e-9); */

	return true ;
}
RtTgEdge
CSCDynamicFormatLogic::compound_pulse_leading_edge (RtTgEdge drv_edge, RtTgEdge cmp_edge)
{
	RtTgEdge lead, zero;

	unused_edges(drv_edge, cmp_edge, &lead, &zero);
	return lead;
}
void
CSCDynamicFormatLogic::compound_pulse_restore_cmp_edge (RtTgEdge cmp_edge, double lead_skew)
{
	U32 j;

	for (j = 1; j <= cd_vplist.get()[0]; ++j)
		load_time(RT_VP_ALL_CH, cd_vplist.get()[j]%n_board_chnl, cmp_edge, compound_pulse_expect_time() + lead_skew);
}
void
CSCDynamicFormatLogic::load_time(U32 ch, U32 es, U32 edge, double time)
{
	U32 vplist[] =  { 1, ch };
	U32 val = SEC (time);
	switch (edge)
	{
		case T1: pRT->w_rt_tg_set_t1(vplist, es%S_TG_TS_RAM_A, &val); break;
		case T2: pRT->w_rt_tg_set_t2(vplist, es%S_TG_TS_RAM_B, &val); break;
		case T3: pRT->w_rt_tg_set_t3(vplist, es%S_TG_TS_RAM_C, &val); break;
		case T4: pRT->w_rt_tg_set_t4(vplist, es%S_TG_TS_RAM_D, &val); break;
		default: my_printf("ld_time: invalid edge"); break;
	}
}


void
CSCDynamicFormatLogic::compound_pulse_tweak_cmp_edge (RtTgEdge drv_edge, RtTgEdge cmp_edge, double *width)
{
	U32 j;
	char buf[100] ;

	pRT->w_rt_asm_init(FALSE);
	for (j = 1; j <= cd_vplist.get()[0]; ++j)
	{
		U32 ch = cd_vplist.get()[j];
		double  offset = *width++;

		sprintf(buf, "tset=%d", ch%n_board_chnl);//32_to_64_porting
		pRT->w_rt_asm_uram (buf);
	if(fabs(offset)>COMPULSE_ACTIVE_TIME)
		offset = - COMPULSE_ACTIVE_TIME / 2;
	cd_tset_pick(CdTgAllCh, ch%n_board_chnl, compound_pulse_period(), drv_edge, cmp_edge,
		compound_pulse_drive_time(),			/* drv  */
		compound_pulse_expect_time() + offset,	/* cmp  */
		10e-9,					/* leading edge, adjusted by search */
		0);										/* zero */
	}
	if (pRT->w_rt_asm_load(OMNI, 0)==ERROR)
		my_printf ("Uram assembler error");
}
void CSCDynamicFormatLogic::my_printf(const char* fmt, ...)
{
	int rtn;
	char formatted_output_string[2048];
	va_list vaList;
	stringstream  sout;
	va_start(vaList, fmt);
	rtn = vsprintf(formatted_output_string, fmt, vaList);
	va_end(vaList);
	if (rtn ) {
		sout << formatted_output_string ;
		LogMessage(1,sout);
		if (datalogFileP ) fprintf(datalogFileP, formatted_output_string);
	}
}
int
CSCDynamicFormatLogic::ntest(U32 act, U32 lolim, U32 hilim)
{
	my_printf("act: %d	lolim:	%d	hilim:	%d\n", act, lolim, hilim);
	return ((act<lolim)||(act>hilim))?1:0;
}
void
CSCDynamicFormatLogic::chans_out()
{
   //loadPateDataByPin knows which slot is being used and adds the n*96 offset as needed
   int ch ;
   for(ch=0; ch<n_board_chnl; ch++){
       pDPIN96->loadPateDataByPin( ch, A_PE_DRV_CNTL, 0xF );
    }
    for(ch=0; ch<n_board_chnl; ch=ch+2){
	    pDPIN96->loadPateDataByPin( ch, A_PE_DRV_DIN_T, 0x0 ); //0x80
	    pDPIN96->loadPateDataByPin( ch, A_PE_DRV_CFG, 0x0 );  // 0x9 Sel-D0-OR=0, Sel-En0=0, Sel-D0=1
    }
}
static CSC::Diag::BYTE chnldata[N_CHNL] ;
void
CSCDynamicFormatLogic::getlastfail(std::shared_ptr<U32> vplist, BYTE* pResult)
{
	for (U32 i=0; i<vplist.get()[0]; i++) {
		int ch=vplist.get()[i+1];
		pResult[i]=chnldata[ch];
	}
}
void
CSCDynamicFormatLogic::checkDatalogFile(const char* fnamePrefix)
{
	if ( en_datalogIntoFile == false ) return ; //nothing to do
	if ( datalogFileP != NULL ) return ; //already in place, nothing to do

    char fname[100] ;
	char* cptr = fname ;
	sprintf(fname,"%s%sSN%s_%s.txt",m_dir.c_str(), fnamePrefix, serialNum.c_str(),dateTimeStr().c_str());
	while ( *cptr != '\0') { if ( *cptr == ' ' || *cptr == ':') *cptr = '_' ; cptr++ ; }
	datalogFileP = fopen(fname, "a" );
	if ( datalogFileP == NULL ) { en_datalogIntoFile = false ; return ; }
	else fprintf(datalogFileP, "Just Opend**********************\n");
}
int
CSCDynamicFormatLogic::flat_pptest96(U32 *vplist, double *vallist, double hilim, double lolim, const char* unit)
{
	U32 chan, chans = vplist[0] ;
	U32 fails = 0 ;
	for (chan = 0 ; chan < chans ; chan++, vallist++) {
		my_printf("CH%3d\thilim:\t%g\t%s\tact:\t%g\t%s\tlolim:\t%g\t%s\t%s",
			vplist[chan+1],hilim,unit,*vallist,unit,lolim,unit, ptestTag.c_str());
		if ((*vallist<lolim) || (*vallist>hilim)){
			 fails++ ;
			 my_printf(" <F>");
		}
		my_printf("\n");
	}
	return fails ;
}
int
	CSCDynamicFormatLogic::pptest96(U32 *vplist, double *vallist, double hilim, double lolim, const char* unit,const char* comment)
{
     unsigned int i, j, tot, fail_count, tot_num_row/*, omni0_max_row_num*/;
     char actlist_per_line[VALUE_PER_LINE][20];

     if (spreadSheetFormat==true)
	     return flat_pptest96(vplist, vallist, hilim, lolim, unit);
     /* omni0_max_row_num stands for the maximum number of rows for values of OMNI0. */
     //omni0_max_row_num = N_OMNI_CHNL/VALUE_PER_LINE;
     tot_num_row = (1 < n_board_chnl/VALUE_PER_LINE)? (n_board_chnl/VALUE_PER_LINE) : 1;

     fail_count = 0;
     /* tot stands for the total number of channels that have matched the
        ones appearing in vplist. */
     tot = 0;

     //my_printf("Lolim %g%s Hilim %g%s\n", lolim, unit, hilim, unit );
     for (i=0; i<tot_num_row; i++) {
        for (j=0; j<VALUE_PER_LINE; j++) {
           strcpy(actlist_per_line[j], " - ");
           if ((tot<vplist[0]) && ((vplist[tot+1]%n_board_chnl)==(i*VALUE_PER_LINE+j))) {
			   if (!m_dlog->DLog(m_dlog->getTestID(), comment, vallist[tot], lolim,  hilim, U_s, 0, DiagSupportLib::GetSlotNumber(), tot)/*(vallist[tot] <= lolim) || (vallist[tot] >= hilim)*/) {
             //    sprintf(actlist_per_line[j], "%05.04g <F>", vallist[tot]);

                 fail_count++;
		 chnldata[vplist[tot+1]] = 1 ;
              }
	      else {
		      chnldata[vplist[tot+1]] = 0 ;
		   //   sprintf(actlist_per_line[j], "%05.04g    ", vallist[tot]);
	      }
              tot++;
           }
         //  my_printf("%s ", actlist_per_line[j]);
        } // next j
       // my_printf("\n");
      } // next i
     //my_printf("\n");
     return fail_count;
}


int
CSCDynamicFormatLogic::pbtest96(U32 addr, U32 *vplist, U32 *actlist, U32 exp)
{
  int i, j, fail_count, cur_chan_idx ;
  stringstream  sout;

  if ( static_cast<int>(vplist[0]) > n_board_chnl ) return 1 ;

  fail_count = 0;
  sout << hex;
  sout <<  endl;
  LogMessage(1,sout);
  sout <<  endl;
  LogMessage(1,sout);
  sout << "addr 0x" << addr << " expect value 0x" << exp << endl;
  LogMessage(1,sout);
  sout << "\t\t\t----------------------------------expect value " << exp << "------------------------------------" << endl;
  LogMessage(1,sout);

  cur_chan_idx = 1 ;
  for ( i = 0 ; i < n_board_chnl ; i++ ) {
	  if ( i & ( i%8 ) == 0 ) {
		  sout << endl ;
		  LogMessage(1,sout);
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
	  LogMessage(1,sout);
  }

  sout << endl;
  LogMessage(1,sout);

  sout << dec;
  LogMessage(1,sout);

  return fail_count;
}

void
CSCDynamicFormatLogic::cd_init_fp(U32 start_stor, U32 stor_vect, bool stv_mode, bool sof_mode)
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

int CSCDynamicFormatLogic::setup_uram(U32 pageData, int uramaddr, int lvmstart,
      U32 cycCount )
{
   char buf[1024];
   // const int uramAddr = 0;               // URAM data load address

   pRT->w_rt_asm_init(TRUE);
   sprintf(buf, "%d:   fca_rst fcb_rst", uramaddr);
   pRT->w_rt_asm_uram(buf);
   lvmstart |= 0x80000000;
   sprintf(buf, "%d:   next if [lv]  lvmstart=%u lvmcount=%u ",
	   uramaddr+1, (unsigned int) lvmstart, cycCount);//32_to_64_porting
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


void CSCDynamicFormatLogic::convertPer(double per, RtU& period )
{
   period = (RtU)rint(per*1e12); //kalos rt routines take ps for period/egde
}


void CSCDynamicFormatLogic::set_period(U32 addr, double period)
{
   RtU nPeriod;

   convertPer(period, nPeriod );
   pRT->w_rt_tg_set_period(ALL_OMNI,addr, nPeriod);
}

void CSCDynamicFormatLogic::setup_period_ram()
{
   RtU nPeriod;

   convertPer(cd_period, nPeriod );
   pRT->w_rt_tg_set_period(ALL_OMNI, 0, nPeriod);
}

void CSCDynamicFormatLogic::setup_fset(U32* vp_in, U32 fsetAddr, RtTgFmt f1, RtTgFmt f2, RtTgFmt f3, RtTgFmt f4)
{
//   if ( vp[0] != 1 ) return ;
    for (U32 j = 1; j<= *vp_in; ++j)
    {
        U32 vp[] = {1, vp_in[j]};

        pRT->w_rt_tg_set_f1(vp, fsetAddr, &f1);
        pRT->w_rt_tg_set_f2(vp, fsetAddr, &f2);
        pRT->w_rt_tg_set_f3(vp, fsetAddr, &f3);
        pRT->w_rt_tg_set_f4(vp, fsetAddr, &f4);
    }
}

void CSCDynamicFormatLogic::setup_fset(U08& drv_fmt, U08& exp_fmt)
{
   RtU lclVp[] = { 1, RT_VP_ALL_CH } ;
   RtTgFmt f = (RtTgFmt) drv_fmt ;
   pRT->w_rt_tg_set_f1(lclVp, 0, &f);
   f = (RtTgFmt) exp_fmt ;
   pRT->w_rt_tg_set_f2(lclVp, 0, &f);
   f = DIS_EDGE ;
   pRT->w_rt_tg_set_f3(lclVp, 0, &f);
   pRT->w_rt_tg_set_f4(lclVp, 0, &f);
}

void CSCDynamicFormatLogic::setup_fset_dbl_e_d(U08& drv_fmt, U08& exp_fmt, U08& hiz_fmt)
{
   RtU lclVp[] = { 1, RT_VP_ALL_CH } ;
   RtTgFmt f = (RtTgFmt) drv_fmt ;
   pRT->w_rt_tg_set_f1(lclVp, 0, &f);
   f = (RtTgFmt) DIS_EDGE ;
   pRT->w_rt_tg_set_f2(lclVp, 0, &f);
   f = (RtTgFmt) exp_fmt ;
   pRT->w_rt_tg_set_f3(lclVp, 0, &f);
   f = DIS_EDGE ;
   pRT->w_rt_tg_set_f4(lclVp, 0, &f);

   f = (RtTgFmt) drv_fmt ;
   pRT->w_rt_tg_set_f1(lclVp, 1, &f);
   f = (RtTgFmt) hiz_fmt ;
   pRT->w_rt_tg_set_f2(lclVp, 1, &f);
   f = (RtTgFmt) exp_fmt ;
   pRT->w_rt_tg_set_f3(lclVp, 1, &f);
   f = DIS_EDGE ;
   pRT->w_rt_tg_set_f4(lclVp, 1, &f);

}
void CSCDynamicFormatLogic::setup_fset_trpl_e(U08& drv_fmt, U08& exp_fmt, U08& hiz_fmt, U08& drv_lo_fmt)
{
   RtU lclVp[] = { 1, RT_VP_ALL_CH } ;
   RtTgFmt f = (RtTgFmt) drv_fmt ;
   pRT->w_rt_tg_set_f1(lclVp, 0, &f);
   f = DIS_EDGE ;
   pRT->w_rt_tg_set_f2(lclVp, 0, &f);
   f = (RtTgFmt) exp_fmt ;
   pRT->w_rt_tg_set_f3(lclVp, 0, &f);
   f = DIS_EDGE ;
   pRT->w_rt_tg_set_f4(lclVp, 0, &f);

   f = DIS_EDGE ;
   pRT->w_rt_tg_set_f1(lclVp, 1, &f);
   f = (RtTgFmt) hiz_fmt ;
   pRT->w_rt_tg_set_f2(lclVp, 1, &f);
   f = (RtTgFmt) exp_fmt ;
   pRT->w_rt_tg_set_f3(lclVp, 1, &f);
   f = DIS_EDGE ;
   pRT->w_rt_tg_set_f4(lclVp, 1, &f);

   f = (RtTgFmt) drv_lo_fmt ;
   pRT->w_rt_tg_set_f1(lclVp, 2, &f);
   f = DIS_EDGE ;
   pRT->w_rt_tg_set_f2(lclVp, 2, &f);
   f = (RtTgFmt) exp_fmt ;
   pRT->w_rt_tg_set_f3(lclVp, 2, &f);
   f = DIS_EDGE ;
   pRT->w_rt_tg_set_f4(lclVp, 2, &f);

}


void CSCDynamicFormatLogic::setup_tset()
{
   RtU nPeriod;
   RtU lclVp[] = { 1, RT_VP_ALL_CH } ;

   convertPer(cd_period, nPeriod );
   RtU t1 =       0; //drv
   RtU t2 =    nPeriod/2 + 1250 ; //exp 1250 is approx. internal err loop delay in OMNI1
   RtU t3 =    nPeriod/4;
   RtU t4 =    3*nPeriod/4 ;
   pRT->w_rt_tg_set_t1(lclVp, 0, &t1);
   pRT->w_rt_tg_set_t2(lclVp, 0, &t2);
   pRT->w_rt_tg_set_t3(lclVp, 0, &t3);
   pRT->w_rt_tg_set_t4(lclVp, 0, &t4);

}

void CSCDynamicFormatLogic::setup_tset_dbl_e_d()
{
   RtU nPeriod;
   RtU lclVp[] = { 1, RT_VP_ALL_CH } ;

   convertPer(cd_period, nPeriod );
   RtU t1 =    0;		   //drv
   RtU t2 =    250 ;		   //set hiz a little after dd bit
   RtU t3 =    nPeriod/2 + 1250 ; //exp 1250 is approx. internal err loop delay in OMNI1
   RtU t4 =    3*nPeriod/4 ;
   pRT->w_rt_tg_set_t1(lclVp, 0, &t1);
   pRT->w_rt_tg_set_t2(lclVp, 0, &t2);
   pRT->w_rt_tg_set_t3(lclVp, 0, &t3);
   pRT->w_rt_tg_set_t4(lclVp, 0, &t4);

}

void CSCDynamicFormatLogic::setDLEL(U08& drv_lo, U08& exp_lo)
{
	unsigned int fmt_pos;
	CSCFormatLogic::UPDATEPORTDATA Selection;
	CSCFormatLogicManager* pManager = CSCFormatLogicManager::getInstance();
	CSCFormatLogicRAM* pRAM = CSCFormatLogicRAM::getInstance();
	CSCFormatLogic* pFormat;


	pFormat = pManager->getFormat("D");
	Selection.clear();
	pFormat->fixDataPorts(Selection);
	if ( pRAM->addFmtLogic(pFormat, fmt_pos) == false )
		throw domain_error("CSCDynamicFormatLogic::setDLEL ran out of RAM for drv fmt");
	if ( pRAM->getFmtLogic(fmt_pos) != pFormat ){
		sout << Str << endl;
		LogMessage(1,sout);
	}
	drv_lo = pRAM->getFmtLogic(fmt_pos)->getFormat() ;

	pFormat = pManager->getFormat("L");
	Selection.clear();
	pFormat->fixDataPorts(Selection);
	if ( pRAM->addFmtLogic(pFormat, fmt_pos) == false )
		throw domain_error("CSCDynamicFormatLogic::setDLEL ran out of RAM for exp fmt");
	if ( pRAM->getFmtLogic(fmt_pos) != pFormat ){
		sout << Str << endl;
		LogMessage(1,sout);
	}
	exp_lo = pRAM->getFmtLogic(fmt_pos)->getFormat() ;
}
void CSCDynamicFormatLogic::setup_tset(U32* vp_in, U32 tsetAddr, double period, double t1, double t2, double t3, double t4)
{
//   RtU nPeriod;
   /*csc_rt::UINT*/RtU it1, it2, it3, it4 ;

   set_period(tsetAddr, period );
//   convertPer(period, nPeriod );

   convertPer(t1, it1 );
   convertPer(t2, it2 );
   convertPer(t3, it3 );
   convertPer(t4, it4 );
   for (U32 j = 1; j <= *vp_in; ++j)
   {
       U32 vp[] = {1, vp_in[j]};

       pRT->w_rt_tg_set_t1(vp, tsetAddr, &it1);
       pRT->w_rt_tg_set_t2(vp, tsetAddr, &it2);
       pRT->w_rt_tg_set_t3(vp, tsetAddr, &it3);
       pRT->w_rt_tg_set_t4(vp, tsetAddr, &it4);
   }
}


void CSCDynamicFormatLogic::setup_fset_ow(U08& drv_fmt, U08& exp_fmt)
{
   U08 drv_lo, exp_lo;
   RtU lclVp[] = { 1, RT_VP_ALL_CH } ;
   setDLEL(drv_lo, exp_lo);
   RtTgFmt f = (RtTgFmt) exp_fmt ; //OW
   pRT->w_rt_tg_set_f1(lclVp, 0, &f);

   f = (RtTgFmt) drv_fmt ;   //DD from M
   pRT->w_rt_tg_set_f2(lclVp, 0, &f);

   f = (RtTgFmt) drv_lo ; //DL
   pRT->w_rt_tg_set_f3(lclVp, 0, &f);

   f = (RtTgFmt) exp_lo ; //EL
   pRT->w_rt_tg_set_f4(lclVp, 0, &f);
}

void CSCDynamicFormatLogic::setup_tset_ow()
{
   RtU nPeriod;
   RtU lclVp[] = { 1, RT_VP_ALL_CH } ;

   convertPer(cd_period, nPeriod );
   RtU t1 =       0 ; //OW, exp 1250 is approx. internal err loop delay in OMNI1
   RtU t2 =    nPeriod/4 ; //drive data, "1" produces 'glitch'
   RtU t3 =    t2+500;  //drv lo
   RtU t4 =    t3+2000 ; //EL+CW, ordinarily pass, fail on glitches.
   pRT->w_rt_tg_set_t1(lclVp, 0, &t1);
   pRT->w_rt_tg_set_t2(lclVp, 0, &t2);
   pRT->w_rt_tg_set_t3(lclVp, 0, &t3);
   pRT->w_rt_tg_set_t4(lclVp, 0, &t4);
}
void
CSCDynamicFormatLogic::init_calram()
{
	pRT->w_rt_vp_set_vp(RT_VP_ALL_CH);
	for (int i=0; i<S_TG_CAL_RAM; i++)  {
		pRT->w_K2writeOffset(ALL_OMNI, R_TG_CAL_RAM, i, 0x400);
	}
	pRT->w_rt_vp_set_vp(RT_VP_NULL);
}

//resets MCFPGA depending on firmware version, waits for 10usec
void CSCDynamicFormatLogic::mc_init(U32 pageData)
{
   // Andy says that VMC_RST is currently a no-op.  2006-FEB-03.
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_RST, 1);
   // do not poll MC_DM_STAT, just wait 10 usec, per Dennis Meyer, 2005-04-27
   CSCUtilImpl::DMD_wait(10.0E-06);
}

bool CSCDynamicFormatLogic::check_VLD_busy(unsigned int page, unsigned int csr_timeout)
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
	    pDPIN96->readPageDPIN96Reg(singlePage, A_VMC_VLC_CSR, csr_busy);
	    csr_timeout--;
	 }
	 if (csr_timeout == 0) {
	    sout << "Warning:  timeout while setting VMC_VLD_PTR for page "
	    << singlePage << " ! " << endl;
	    LogMessage(1,sout);
	    return(true);
	 }
	}
	return(false);
}

void CSCDynamicFormatLogic::setVectorAddress(unsigned int pageData, unsigned int startaddr)
{

	// set auto-fetch & flush
	pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VLC_CSR, 0x0083);
	// set vector start addr
	pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VLD_PTR, startaddr);
	check_VLD_busy(pageData);
}

void CSCDynamicFormatLogic::writeDramWord(unsigned int pageData,
   unsigned int wordOffset, unsigned int data)
{
   assert(wordOffset < static_cast<unsigned int>(NUM_WORDS_PER_VECT));

   unsigned int vlcAddr ;
   vlcAddr = VLC_CACHE_ADDR + (((wordOffset%NUM_WORDS_PER_VECT)) * VMC_CACHE_INCREMENT);
   pDPIN96->writePageDPIN96Reg(pageData, vlcAddr, data);
   //increment_VLC_addr(pageData, wordOffset);
   if ((wordOffset % NUM_WORDS_PER_VECT) == (NUM_WORDS_PER_VECT - 1))
         // Increment the vector memory pointer.
         pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VLC_CSR, 0x400);
}

void CSCDynamicFormatLogic::flushVLCtoDram(unsigned int pageData)
{
	// Flush once after last write.
	pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VLC_CSR, 0x200);
	check_VLD_busy(pageData);
}

void CSCDynamicFormatLogic::setDramPattern(U32 pageData,int testcase)
{
   std::vector<RT_BIT> Bitstream ;
   unsigned int vec, vword, fail_val ;
   m_count = 3 * sizeof(by7Pat)/sizeof(int) ;
   mc_init(pageData); //resets MCFPGA
   setVectorAddress(pageData, 0); //start at 0, this isn't a dram diag
   m_failCount = 0 ;
   fail_val = ( TestCases[testcase].expect_format == "X") ? 0 : 1 ;
   for ( vec = 0 ; vec < m_count ; vec++ ) {
	   if (by7Pat[vec%7]) {
	        if ( TestCases[testcase].set_is_fail == true ) {
			m_failCount += fail_val ;
			Bitstream.push_back(fail_val);
		}
		else Bitstream.push_back(0);
		for (vword = 0 ; vword < VECWORDS; vword ++ )
		       writeDramWord(pageData, (vword%VECWORDS), TestCases[testcase].dram_data_set[ vword%VECWORDS ]);
	   }
	   else{
		if ( TestCases[testcase].set_is_fail == false ) {
			m_failCount += fail_val ;
			Bitstream.push_back(fail_val);
		}
		else Bitstream.push_back(0);
		for (vword = 0 ; vword < VECWORDS; vword ++ )
		       writeDramWord(pageData, (vword%VECWORDS), TestCases[testcase].dram_data_clear[ vword%VECWORDS ]);
	   }
   }
   flushVLCtoDram(pageData);

   pRT->w_rt_vp_set_vp(RT_VP_ALL_CH);
   pRT->w_rt_LFSR_init(0);//seed lFSR

   m_expectLFSR = pRT->w_rt_LFSR_calc((RtU) m_count, &Bitstream[0]);

   //sout << "Expect LFSR value =  0x" << hex << m_expectLFSR << dec << endl;
   //LogMessage(1,sout);
   this->CheckState();
}
void CSCDynamicFormatLogic::setDramPattern_dbl_d_e(U32 pageData,int testcase)
{
   U32* dram_pat ;
   std::vector<RT_BIT> Bitstream ;
   unsigned int vec, vword, fail_val ;
   m_count = 3 * sizeof(by7Pat)/sizeof(int) ;
   mc_init(pageData); //resets MCFPGA
   setVectorAddress(pageData, 0); //start at 0, this isn't a dram diag
   m_failCount = 0 ;
   for ( vec = 0 ; vec < m_count ; vec++ ) {
	   fail_val = 1 ;
	   switch (vec%7) {
	   case 0:
		   dram_pat = OdataOne ;
		   break;
	   case 1:
		   fail_val = 0 ;
		   dram_pat = NOdataOne ;
		   break;
	   case 2:
		   dram_pat = NdataOne ;
		   break;
	   case 3:
		   dram_pat = MOdataOne ;
		   break;
	   case 4:
		   dram_pat = MNdataOne ;
		   break;
	   case 5:
		   fail_val = 0 ;
		   dram_pat = MdataZero ;
		   break;
	   case 6:
		   dram_pat = MdataOne ;
		   break;
	   }
	   m_failCount += fail_val ;
	   Bitstream.push_back(fail_val);
	   for (vword = 0 ; vword < VECWORDS; vword ++ )
		       writeDramWord(pageData, (vword%VECWORDS), dram_pat[vword%VECWORDS]);
   }
   flushVLCtoDram(pageData);
   pRT->w_rt_vp_set_vp(RT_VP_ALL_CH);
   pRT->w_rt_LFSR_init(0);//seed lFSR

   m_expectLFSR = pRT->w_rt_LFSR_calc((RtU) m_count, &Bitstream[0]);

   //sout << "Expect LFSR value =  " << hex << m_expectLFSR << dec << endl;
   //LogMessage(1,sout);
   this->CheckState();
}
void CSCDynamicFormatLogic::setDramPattern_dbl_e_d(U32 pageData,int testcase)
{
   U32* dram_pat ;
   std::vector<RT_BIT> Bitstream ;
   unsigned int vec, vword, fail_val ;
   m_count = 3 * sizeof(by7Pat)/sizeof(int) ;
   mc_init(pageData); //resets MCFPGA
   setVectorAddress(pageData, 0); //start at 0, this isn't a dram diag
   m_failCount = 0 ;
   for ( vec = 0 ; vec < m_count ; vec++ ) {
	   fail_val = 1 ;
	   switch (vec%7) {
	   case 0:
		   fail_val = 0 ;
		   dram_pat = MdataZero ; // OdataOne ;
		   break;
	   case 1:
		   fail_val = 0 ;
		   dram_pat = MNOdataOne ;
		   break;
	   case 2:
		   fail_val = 0 ;
		   dram_pat = NdataOneFset1 ;
		   break;
	   case 3:
		   dram_pat = MNdataOne ;
		   break;
	   case 4:
		   dram_pat = NOdataOne ;
		   break;
	   case 5:
		   dram_pat = MNOdataOneFset1 ;
		   break;
	   case 6:
		   fail_val = 0 ;
		   dram_pat = MdataZero ;
		   break;
	   }
	   m_failCount += fail_val ;
	   Bitstream.push_back(fail_val);
	   for (vword = 0 ; vword < VECWORDS; vword ++ )
		       writeDramWord(pageData, (vword%VECWORDS), dram_pat[vword%VECWORDS]);
   }
   flushVLCtoDram(pageData);
   pRT->w_rt_vp_set_vp(RT_VP_ALL_CH);
   pRT->w_rt_LFSR_init(0);//seed lFSR

   m_expectLFSR = pRT->w_rt_LFSR_calc((RtU) m_count, &Bitstream[0]);

   //sout << "Expect LFSR value =  " << hex << m_expectLFSR << dec << endl;
   //LogMessage(1,sout);
   this->CheckState();
}

void CSCDynamicFormatLogic::setDramPattern_trpl_e(U32 pageData,int testcase)
{
   U32* dram_pat ;
   std::vector<RT_BIT> Bitstream ;
   unsigned int vec, vword, fail_val ;
   m_count = 3 * sizeof(by7Pat)/sizeof(int) ;
   mc_init(pageData); //resets MCFPGA
   setVectorAddress(pageData, 0); //start at 0, this isn't a dram diag
   m_failCount = 0 ;
   for ( vec = 0 ; vec < m_count ; vec++ ) {
	   fail_val = 1 ;
	   switch (vec%7) {
	   case 0:
		   dram_pat = MdataOneFset2 ;
		   break;
	   case 1:
		   dram_pat = NdataOneFset2 ;
		   break;
	   case 2:
		   fail_val = 0 ;
		   dram_pat = MNdataOne ;
		   break;
	   case 3:
		   dram_pat = OdataOne ;
		   break;
	   case 4:
		   fail_val = 0 ;
		   dram_pat = MOdataOne ;
		   break;
	   case 5:
		   fail_val = 0 ;
		   dram_pat = NOdataOneFset1 ;
		   break;
	   case 6:
		   fail_val = 0 ;
		   dram_pat = MNOdataOne ;
		   break;
	   }
	   m_failCount += fail_val ;
	   Bitstream.push_back(fail_val);
	   for (vword = 0 ; vword < VECWORDS; vword ++ )
		       writeDramWord(pageData, (vword%VECWORDS), dram_pat[vword%VECWORDS]);
   }
   flushVLCtoDram(pageData);
   pRT->w_rt_vp_set_vp(RT_VP_ALL_CH);
   pRT->w_rt_LFSR_init(0);//seed lFSR

   m_expectLFSR = pRT->w_rt_LFSR_calc((RtU) m_count, &Bitstream[0]);

   //sout << "Expect LFSR value =  " << hex << m_expectLFSR << dec << endl;
   //LogMessage(1,sout);
   this->CheckState();
}
void CSCDynamicFormatLogic::setDramPattern_hlx(U32 pageData,int testcase)
{
   U32* dram_pat ;
   std::vector<RT_BIT> Bitstream ;
   unsigned int vec, vword, fail_val ;
   m_count = 3 * sizeof(by7Pat)/sizeof(int) ;
   mc_init(pageData); //resets MCFPGA
   setVectorAddress(pageData, 0); //start at 0, this isn't a dram diag
   m_failCount = 0 ;
   for ( vec = 0 ; vec < m_count ; vec++ ) {
	   fail_val = 1 ;
	   switch (vec%7) {
	   case 0:
		   dram_pat = OdataOne ;
		   break;
	   case 1:
		   fail_val = 0 ;
		   dram_pat = MOdataOne ;
		   break;
	   case 2:
		   fail_val = 0 ;
		   dram_pat = MOdataOne ;
		   break;
	   case 3:
		   fail_val = 0 ;
		   dram_pat = MNdataOne ;
		   break;
	   case 4:
		   dram_pat = OdataOne ;
		   break;
	   case 5:
		   dram_pat = MdataOne ;
		   break;
	   case 6:
		   fail_val = 0 ;
		   dram_pat = MdataZero ;
		   break;
	   }
	   m_failCount += fail_val ;
	   Bitstream.push_back(fail_val);
	   for (vword = 0 ; vword < VECWORDS; vword ++ )
		       writeDramWord(pageData, (vword%VECWORDS), dram_pat[vword%VECWORDS]);
   }
   flushVLCtoDram(pageData);
   pRT->w_rt_vp_set_vp(RT_VP_ALL_CH);
   pRT->w_rt_LFSR_init(0);//seed lFSR

   m_expectLFSR = pRT->w_rt_LFSR_calc((RtU) m_count, &Bitstream[0]);

   //sout << "Expect LFSR value =  " << hex << m_expectLFSR << dec << endl;
   //LogMessage(1,sout);
   this->CheckState();
}
void CSCDynamicFormatLogic::setDramPattern_duz(U32 pageData,int testcase)
{
   U32* dram_pat ;
   std::vector<RT_BIT> Bitstream ;
   unsigned int vec, vword, fail_val ;
   m_count = 3 * sizeof(by7Pat)/sizeof(int) ;
   mc_init(pageData); //resets MCFPGA
   setVectorAddress(pageData, 0); //start at 0, this isn't a dram diag
   m_failCount = 0 ;
   for ( vec = 0 ; vec < m_count ; vec++ ) {
	   fail_val = 1 ;
	   switch (vec%7) {
	   case 0:
		   fail_val = 0 ;
		   dram_pat = OdataOne ;
		   break;
	   case 1:
		   fail_val = 0 ;
		   dram_pat = MNdataOne ;
		   break;
	   case 2:
		   dram_pat = MdataOne ;
		   break;
	   case 3:
		   dram_pat = MdataZero ;
		   break;
	   case 4:
		   fail_val = 0 ;
		   dram_pat = MOdataOne ;
		   break;
	   case 5:
		   fail_val = 0 ;
		   dram_pat = NOdataOne ;
		   break;
	   case 6:
		   fail_val = 0 ;
		   dram_pat = OdataOne ;
		   break;
	   }
	   m_failCount += fail_val ;
	   Bitstream.push_back(fail_val);
	   for (vword = 0 ; vword < VECWORDS; vword ++ )
		       writeDramWord(pageData, (vword%VECWORDS), dram_pat[vword%VECWORDS]);
   }
   flushVLCtoDram(pageData);
   pRT->w_rt_vp_set_vp(RT_VP_ALL_CH);
   pRT->w_rt_LFSR_init(0);//seed lFSR

   m_expectLFSR = pRT->w_rt_LFSR_calc((RtU) m_count, &Bitstream[0]);

   //sout << "Expect LFSR value =  " << hex << m_expectLFSR << dec << endl;
   //LogMessage(1,sout);
   this->CheckState();
}

void CSCDynamicFormatLogic::setDramPattern_pz_lx(U32 pageData, int testcase)
{
   U32* dram_pat ;
   std::vector<RT_BIT> Bitstream ;
   unsigned int vec, vword, fail_val ;
   m_count = 3 * sizeof(by7Pat)/sizeof(int) ;
   mc_init(pageData); //resets MCFPGA
   setVectorAddress(pageData, 0); //start at 0, this isn't a dram diag
   m_failCount = 0 ;
   for ( vec = 0 ; vec < m_count ; vec++ ) {
	   fail_val = 1 ;
	   switch (vec%7) {
	   case 0:
		   fail_val = 0 ;
		   dram_pat = MdataZero ;
		   break;
	   case 1:
		   dram_pat = MdataOne ;
		   break;
	   case 2:
		   fail_val = 0 ;
		   dram_pat = NdataOne ;
		   break;
	   case 3:
		   dram_pat = MNdataOne ;
		   break;
	   case 4:
		   fail_val = 0 ;
		   dram_pat = OdataOne ;
		   break;
	   case 5:
		   dram_pat = MOdataOne ;
		   break;
	   case 6:
		   dram_pat = MNOdataOne ;
		   break;
	   }
	   m_failCount += fail_val ;
	   Bitstream.push_back(fail_val);
	   for (vword = 0 ; vword < VECWORDS; vword ++ )
		       writeDramWord(pageData, (vword%VECWORDS), dram_pat[vword%VECWORDS]);
   }
   flushVLCtoDram(pageData);
   pRT->w_rt_vp_set_vp(RT_VP_ALL_CH);
   pRT->w_rt_LFSR_init(0);//seed lFSR

   m_expectLFSR = pRT->w_rt_LFSR_calc((csc_rt::UINT) m_count, &Bitstream[0]);

   //sout << "Expect LFSR value =  " << hex << m_expectLFSR << dec << endl;
   //LogMessage(1,sout);
   this->CheckState();
}

// This function is used to manually prime the vectors into the memory
// controller.  This is necessary to make sure vector data is present when a
// pattern burst starts.
void CSCDynamicFormatLogic::prime_from_dram(U32 pageData, U32 addr, U32 count )
{
	assert(pDPIN96 != 0);
	//"Priming from dram addr " << hex << addr << dec << endl;
	// Disable run mode, in order to write to other VGEN ctrl bits.
	pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VGEN_CSR, 0x0080);

	// Reset the VMC sequencer
	pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VGEN_CSR, 0x8000);
	// Set vector start addr pointer
	pDPIN96->writePageDPIN96Reg(pageData, A_VMC_PVC_RUN_PTR, addr);
	// Init the VMC sequencer.  How does this differ from a reset?
	pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VGEN_CSR, 0x0400);
	CSCUtilImpl::DMD_wait(10.0E-06);
	// set run mode #1 (MCFPGA compatible)
	pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VGEN_CSR, 0x0081);
	CSCUtilImpl::DMD_wait(10.0E-06);
}

bool
CSCDynamicFormatLogic::cd_inv_btest(U32* vp, RtAddress addr, U32 mask, U32 offset, U32 exp, const char * comment)
{
	unsigned int test_num(0), btest_test_num(0);
	bool status = true ;
	U32 act, inv_act, inv_exp ;
	U32 i, chan, chans, f_act[MAX_CHANNELS] ;

	if ( pRT->w_rt_vp_set_vp_map(dpin96::RT_VP_CD1, vp) == ERROR ) return ERROR;
	pRT->w_rt_vp_set_vp(dpin96::RT_VP_CD1);
	inv_exp = ~exp & mask ;
	pRT->w_K2write(ALL_OMNI, R_OM_INV_RD, 0);
	act = mask & pRT->w_K2readOffset(ALL_OMNI, addr, offset);
	TPESetTestCount(btest_test_num=0);
	if (!m_dlog->DLog(m_dlog->getTestID(),comment,act,exp,exp,U_HEX32,"LFSR",DiagSupportLib::GetSlotNumber(),TR_NO_INT)){
	//if ( dlg_btest(pRT->w_RtGetRegAddress(addr), act, exp) ){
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
	if (!m_dlog->DLog(-1,comment,inv_act,inv_exp,inv_exp,U_HEX32,"",DiagSupportLib::GetSlotNumber(),TR_NO_INT)){
	//if ( dlg_btest(pRT->w_RtGetRegAddress(addr), inv_act, inv_exp) ){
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


//this routine searches for specific dpin96 brd as instructed by
// smc, establishes a driver level handle to it.It gets a handle to
// rt library routines pRT and pDPIN96
int CSCDynamicFormatLogic::Dpin96_init(unsigned int slot, unsigned int slice)
{
    CSCTHConfigMap::SlotConfigMap& slotConfigMp = CSCTHConfigMap::getInstance()->getConfigMapBySlot(slot);

    pDPIN96 = 0;
    if ( slotConfigMp.get_m_instrumentType ( ) == csc::keInstrumentType_DPin96 )
        {
    	serialNum = slotConfigMp.get_m_serialNum();
        Core::InstrumentInfo const * instInfo(slotConfigMp.get_m_instInfoPtr());
    	pDPIN96 = new CSCDPIN96CardImp(instInfo, slot, "");
    	pDPIN96->disableMultiSite();   // 2005-12-08  BJW
    	pRT = pDPIN96->getKalosRT();
    	DPIN96FixtureCalLoader *pFCalLoad = new DPIN96FixtureCalLoader(instInfo);
    	UINT32 diagMapOffset = pDPIN96->getVPM()->getIO_DiagMapOffset();
    	pFCalLoad->init_vernier_cal_ram
            ( diagMapOffset, diagMapOffset + dpin96::IC_VPM_IO_CHAN_NUM );
    	setSlot(slot);
    	setSlice(slice);
    	m_BoardOffset = slotConfigMp.get_m_sequence();
        sprintf(m_slot_name, "S%d\t", slot);
        }

    assert ( pDPIN96 != 0 );

    return 0;
}
const char *CSCDynamicFormatLogic::GetSlotName ()
{
    return m_slot_name;
}

void CSCDynamicFormatLogic::Diag_cleanup()
{
   //the following was shamelessly brought over from CSCMCDramDiag.cpp
   // copied from PateDiag.h
   const U32  PATE_DR_MODE_0_1                    = 0xC0;
   const U32  PATE_SEL_RT_EN_1_CPU_MODE           = 0x8;
   const U32  PATE_CPU_EN_0_ENABLE                = 0xC;
   const U32  PATE_FAST_HIZ_EN_1                  = 0xC0;
   chk_pg_cd_vplist_free();
   // Enable Venus driver outputs, and drive 0.0V via VTT.  We need to leave
   // the drivers in this state when diags & cal exit, to help protect against
   // ESD.
   {
      // 1.  Set Driver mode to 1 (3-level driver with no HiZ).
      pDPIN96->loadPateDataByBrdAll( A_PE_DRV_CNTL, PATE_DR_MODE_0_1);
      // 2.  Select CPU control of driver enable / disable.
      pDPIN96->loadPateDataByBrdAll( A_PE_DRV_CNTL, PATE_SEL_RT_EN_1_CPU_MODE);
      // 3.  Set CPU control value to "enable".
      pDPIN96->loadPateDataByBrdAll( A_PE_CPU_FORCE, PATE_CPU_EN_0_ENABLE);
      // 0x2000 = 0V on the VR1 range.  -1.0 <= V <= +8.0
      pDPIN96->loadPateDataByBrdAll( A_PE_LVL_VTT, 0x2000);
      // 4.  Enable fast HiZ mode.
      pDPIN96->loadPateDataByBrdAll( A_PE_DRV_CFG, PATE_FAST_HIZ_EN_1);
   }
   delete pDPIN96;
   pDPIN96 = 0;
   pRT = 0;
   if ( datalogFileP ) { fclose(datalogFileP) ; datalogFileP = NULL ; }
}

void
CSCDynamicFormatLogic::dramSetups(int testcase)
{
	switch ( TestCases[testcase].fmtType ) {
	case PZ_LX :
		setDramPattern_pz_lx(Page_MemCtrl_All, testcase);
	break;
	case TRPL_E_FMTS :
		setDramPattern_trpl_e(Page_MemCtrl_All, testcase);
	break;
	case DBL_E_D_FMTS :
		setDramPattern_dbl_e_d(Page_MemCtrl_All, testcase);
	break;
	case DBL_D_E_FMTS :
		setDramPattern_dbl_d_e(Page_MemCtrl_All, testcase);
	break;
	case HLX_DU_FMTS:
		setDramPattern_hlx(Page_MemCtrl_All, testcase);
	break;
	case DUZ_TX_FMTS :
		setDramPattern_duz(Page_MemCtrl_All, testcase);
	break;
	default:
		setDramPattern(Page_MemCtrl_All, testcase);
		break;
	}
	//transfer dram to sram (prime)
	prime_from_dram(Page_MemCtrl_0, 0, m_count);
	prime_from_dram(Page_MemCtrl_1, 0, m_count);
}

int CSCDynamicFormatLogic::check_bi_fifo_busy(unsigned int timeout)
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


void
CSCDynamicFormatLogic ::setup_pe(pe_levels& levels)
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

    pDPIN96->setVIH( allPins, range, vih );
    pDPIN96->setVIL( allPins, range, vil );
    pDPIN96->setVOH( allPins, range, vo );
    pDPIN96->setVOL( allPins, range, vo );
    pDPIN96->disableVClamp( allPins );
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
CSCDynamicFormatLogic :: initForAtestRun(int testcase)
{
	CSCFormatLogicRAM* pRAM = CSCFormatLogicRAM::getInstance();
	U08 drv_fmt, exp_fmt, hiz_fmt, drv_lo_fmt, drv_prime_fmt, drv_pz_fmt ;

	//prepare tg history ram, just for debug of diag itself.
	cd_init_fp(0, 63, false, false);
	dramSetups(testcase); //sets m_count
	setup_uram(Page_Omni_All, 0, 0, m_count );//uses m_count

	switch ( TestCases[testcase].fmtType ) {
	case PZ_LX:
		loadFormats_pz_lx(testcase, drv_fmt, exp_fmt, drv_prime_fmt, drv_pz_fmt);
		setup_fset_pz_lx(drv_fmt, exp_fmt, drv_prime_fmt, drv_pz_fmt);
		setup_tset_pz_lx();
	break;
	case OW_FMTS :
		loadFormats(testcase, drv_fmt, exp_fmt);
		setup_fset_ow(drv_fmt, exp_fmt); //adds 2 formats
		setup_tset_ow();
	break;
	case DBL_D_E_FMTS :
		loadFormats_dbl_d_e(testcase, drv_fmt, exp_fmt);
		setup_fset(drv_fmt, exp_fmt);
		setup_tset();
	break;
	case DBL_E_D_FMTS :
		loadFormats_dbl_e_d(testcase, drv_fmt, exp_fmt, hiz_fmt);
		setup_fset_dbl_e_d(drv_fmt, exp_fmt, hiz_fmt);
		setup_tset_dbl_e_d();
	break;
	case TRPL_E_FMTS :
		loadFormats_trpl_e(testcase, drv_fmt, exp_fmt, hiz_fmt, drv_lo_fmt);
		setup_fset_trpl_e(drv_fmt, exp_fmt, hiz_fmt, drv_lo_fmt);
		setup_tset_dbl_e_d();
	break;
	case HLX_DU_FMTS :
		loadFormats_hlx(testcase, drv_fmt, exp_fmt);
		setup_fset(drv_fmt, exp_fmt);
		setup_tset();
	break;
	case DUZ_TX_FMTS :
		loadFormats_duz(testcase, drv_fmt, exp_fmt);
		setup_fset(drv_fmt, exp_fmt);
		setup_tset();
	break;
	case REGULAR_FMTS :
	default:
		loadFormats(testcase, drv_fmt, exp_fmt);
		setup_fset(drv_fmt, exp_fmt);
		setup_tset();
	break;
	}
	if ( ! m_skip_loadAllPins ) pRAM->loadAllPins(pDPIN96);
}

#define FOR_EACH_SEL_CH    for  ( ch= \
      			selChnls ? GetFirstSelectedChannelID() : 0 ; \
      			selChnls ? (ch != -1) : static_cast<unsigned int>(ch) < static_cast<unsigned int>(num_ch); \
      			selChnls ? (ch = GetNextSelectedChannelID(ch)) : ch++ )
void
CSCDynamicFormatLogic::updateChannelList(U32* vplist)
{
	int i, selChnls, ch(0), num_ch(0);
	if ( GetNumberOfSelectedChannels() == 0 ) return ;
	if ( GetFirstSelectedChannelID() == -1  ) return ;
	selChnls = GetNumberOfSelectedChannels();
	i = 1; vplist[0] = 0;
	FOR_EACH_SEL_CH {
		if ( ch >= n_board_chnl ) continue ;
		vplist[i++] = m_BoardOffset*n_board_chnl + ch ;
		vplist[0] += 1 ;
	}
}

void
CSCDynamicFormatLogic :: initForAlltestRuns(bool InternalLoopBack)
{
			//range,vih,vil,voh,vol
	UpdateCharParams();
	pe_levels lev = { 8.0, 2.0, 0.0, .5, .5 };
	m_skip_loadAllPins = m_s_skip_loadAllPins;
	setSlice(0);
	chk_pg_1brd_offset_cd_vplist_init(m_BoardOffset);
	*smc_vpbuffer = 500;
	updateChannelList(smc_vpbuffer);
	if(500 == *smc_vpbuffer)
		smc_vplist = cd_vplist.get();
	else
		smc_vplist = smc_vpbuffer;
	pRT->w_rt_init_vars();
	pDPIN96->loadAcCalAtInit(); //this enables loading of ac cal in the following dpin->init(brd) call
	if ( false == pDPIN96->init(m_BoardOffset) )
		cerr << __FILE__ << ":" << __LINE__ << " dpin->init failed " << endl ;
	pDPIN96->enableComparator(dpin96::SIG_SysAll);
	pRT->w_rt_vp_init(m_BoardOffset);
	if (InternalLoopBack) pRT->w_rt_set_err_loop_same(RT_VP_ALL_CH,  RT_TG_ERR_LOOP_DD_TO_COMP_LO_HI);
	pRT->w_K2write(IC0, R_IC_SF_BRD_LOOP_EN, 0);//Set SF fail loopback from IC to Omni.
	chk_pg_cd_period_init();
	pDPIN96->enableComparator(dpin96::SIG_SysAll);
	if ( m_period ) {
		cd_period = m_period * 1e-9 ;
	}
	setup_period_ram();
	setup_pe(lev);
	init_calram();
    CSCLimitCheckingLogger::initChannelResults ();
}

void
CSCDynamicFormatLogic::pg_action()
{

	pRT->w_rt_vp_set_vp(RT_VP_NULL); //OMNI bug
	if ( pRT->w_rt_pg_start(OMNI, 0, (RT_RST_PG|RT_RST_FP), 0.0) == ERROR ){
		sout << endl;
		sout << "CSCDynamicFormatLogic::pg_action pg_start returns error" << endl ;
		LogFail(DiagSupportLib::GetSlotNumber(), 0, 0, DiagSupportLib::GetExternalName(), sout);
		//force datalog error, we are not expecting LFSR to have 0
		pRT->w_rt_vp_set_vp(RT_VP_ALL_CH);
		pRT->w_rt_LFSR_init(0);//clears lFSRs
		pRT->w_rt_vp_set_vp(RT_VP_NULL);
	}
}

void
CSCDynamicFormatLogic::stop_pg()
{
	//Stop the omni pattern burst, and shut down the pipe to cache
	//on MCFPGA.
	pRT->w_K2write(OMNI, R_OM_PG_STOP, 0x1);
	pDPIN96->writePageDPIN96Reg(Page_MemCtrl_0, A_VMC_VGEN_CSR, 0x0080);
	pDPIN96->writePageDPIN96Reg(Page_MemCtrl_1, A_VMC_VGEN_CSR, 0x0080);
	CSCUtilImpl::DMD_wait(1.0e-06);
}

//#ifdef MYfixPorts
	//	pFormat->fixDataPorts(pFormat->Sel_LV_M, false, pFormat->Sel_NoChange, false, pFormat->Sel_NoChange, false);
// #else
// Selection.~vector<std::pair< CSCFormatLogic::FmtMUXSel, bool > >();

bool
CSCDynamicFormatLogic::loadFormats(int testcase, U08& drv_fmt, U08& exp_fmt)
{
	bool status = true;
	unsigned int drv_pos, exp_pos ;
	CSCFormatLogic* pFormat;
	bool invert = TestCases[testcase].invert ;
	try{
		CSCFormatLogic::UPDATEPORTDATA Selection;
		CSCFormatLogicManager* pManager = CSCFormatLogicManager::getInstance();
		CSCFormatLogicRAM* pRAM = CSCFormatLogicRAM::getInstance();

		pFormat = pManager->getFormat(TestCases[testcase].drive_format);
		switch (TestCases[testcase].ports){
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
			LogMessage(1,sout);
		}
		drv_fmt = pRAM->getFmtLogic(drv_pos)->getFormat();

		pFormat = pManager->getFormat(TestCases[testcase].expect_format);
		switch ( TestCases[testcase].ports) {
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
			LogMessage(1,sout);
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
bool
CSCDynamicFormatLogic::loadFormats_dbl_d_e(int testcase, U08& drv_fmt, U08& exp_fmt)
{
	bool status = true;
	unsigned int drv_pos, exp_pos ;
	CSCFormatLogic* pFormat;
	bool invert = TestCases[testcase].invert ;
	try{
		CSCFormatLogic::UPDATEPORTDATA Selection;
		CSCFormatLogicManager* pManager = CSCFormatLogicManager::getInstance();
		CSCFormatLogicRAM* pRAM = CSCFormatLogicRAM::getInstance();

		pFormat = pManager->getFormat(TestCases[testcase].drive_format);
		Selection.push_back(std::pair< CSCFormatLogic::FmtMUXSel, bool >(pFormat->Sel_LV_M,invert));
		Selection.push_back(std::pair< CSCFormatLogic::FmtMUXSel, bool >(pFormat->Sel_LV_N,invert));
		pFormat->fixDataPorts(Selection);
		if ( pRAM->addFmtLogic(pFormat, drv_pos)== false )
			throw domain_error("CSCDynamicFormatLogic::loadFormats_dbl_d_e out of RAM locations for drv fmt");
		if ( pRAM->getFmtLogic(drv_pos) != pFormat ){
			sout << Str << endl;
			LogMessage(1,sout);
		}
		drv_fmt = pRAM->getFmtLogic(drv_pos)->getFormat();

		Selection.clear();

		pFormat = pManager->getFormat(TestCases[testcase].expect_format);
		Selection.push_back(std::pair< CSCFormatLogic::FmtMUXSel, bool >(pFormat->Sel_LV_O,invert));
		pFormat->fixDataPorts(Selection);
		if ( pRAM->addFmtLogic(pFormat, exp_pos) == false )
			throw domain_error("CSCDynamicFormatLogic::loadFormats_dbl_d_e out of RAM locations for exp fmt");
		if ( pRAM->getFmtLogic(exp_pos) != pFormat ){
			sout << Str << endl;
			LogMessage(1,sout);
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
bool
CSCDynamicFormatLogic::loadFormats_dbl_e_d(int testcase, U08& drv_fmt, U08& exp_fmt, U08& hiz_fmt)
{
	bool status = true;
	unsigned int drv_pos, exp_pos, hiz_pos ;
	CSCFormatLogic* pFormat;
	bool invert = TestCases[testcase].invert ;
	try{
		CSCFormatLogic::UPDATEPORTDATA Selection;
		CSCFormatLogicManager* pManager = CSCFormatLogicManager::getInstance();
		CSCFormatLogicRAM* pRAM = CSCFormatLogicRAM::getInstance();

		pFormat = pManager->getFormat(TestCases[testcase].drive_format);
		Selection.push_back(std::pair< CSCFormatLogic::FmtMUXSel, bool >(pFormat->Sel_LV_M,invert));
		pFormat->fixDataPorts(Selection);
		if ( pRAM->addFmtLogic(pFormat, drv_pos)== false )
			throw domain_error("CSCDynamicFormatLogic::loadFormats_dbl_e_d TRPL_E_FMTSout of RAM locations for drv fmt");
		if ( pRAM->getFmtLogic(drv_pos) != pFormat ){
			sout << Str << endl;
			LogMessage(1,sout);
		}
		drv_fmt = pRAM->getFmtLogic(drv_pos)->getFormat();

		Selection.clear();

		pFormat = pManager->getFormat(TestCases[testcase].expect_format);
		Selection.push_back(std::pair< CSCFormatLogic::FmtMUXSel, bool >(pFormat->Sel_LV_O,invert));
		Selection.push_back(std::pair< CSCFormatLogic::FmtMUXSel, bool >(pFormat->Sel_LV_N,invert));
		pFormat->fixDataPorts(Selection);
		if ( pRAM->addFmtLogic(pFormat, exp_pos) == false )
			throw domain_error("CSCDynamicFormatLogic::loadFormats_dbl_e_d out of RAM locations for exp fmt");
		if ( pRAM->getFmtLogic(exp_pos) != pFormat ){
			sout << Str << endl;
			LogMessage(1,sout);
		}
		exp_fmt = pRAM->getFmtLogic(exp_pos)->getFormat();

		Selection.clear();
		pFormat = pManager->getFormat("Z");
		pFormat->fixDataPorts(Selection);
		if ( pRAM->addFmtLogic(pFormat, hiz_pos) == false )
			throw domain_error("CSCDynamicFormatLogic::loadFormats_dbl_e_d out of RAM locations for hiz fmt");
		if ( pRAM->getFmtLogic(hiz_pos) != pFormat ){
			sout << Str << endl;
			LogMessage(1,sout);
		}
		hiz_fmt = pRAM->getFmtLogic(hiz_pos)->getFormat();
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
bool
CSCDynamicFormatLogic::loadFormats_hlx(int testcase, U08& drv_fmt, U08& exp_fmt)
{
	bool status = true;
	unsigned int drv_pos, exp_pos ;
	CSCFormatLogic* pFormat;
	bool invert = TestCases[testcase].invert ;
	try{
		CSCFormatLogic::UPDATEPORTDATA Selection;
		CSCFormatLogicManager* pManager = CSCFormatLogicManager::getInstance();
		CSCFormatLogicRAM* pRAM = CSCFormatLogicRAM::getInstance();

		pFormat = pManager->getFormat(TestCases[testcase].drive_format);
		Selection.push_back(std::pair< CSCFormatLogic::FmtMUXSel, bool >(pFormat->Sel_LV_O,invert));
		pFormat->fixDataPorts(Selection);
		if ( pRAM->addFmtLogic(pFormat, drv_pos)== false )
			throw domain_error("CSCDynamicFormatLogic::loadFormats_hlx out of RAM locations for drv fmt");
		if ( pRAM->getFmtLogic(drv_pos) != pFormat ){
			sout << Str << endl;
			LogMessage(1,sout);
		}
		drv_fmt = pRAM->getFmtLogic(drv_pos)->getFormat();

		Selection.clear();

		pFormat = pManager->getFormat(TestCases[testcase].expect_format);
		Selection.push_back(std::pair< CSCFormatLogic::FmtMUXSel, bool >(pFormat->Sel_LV_M,invert));
		Selection.push_back(std::pair< CSCFormatLogic::FmtMUXSel, bool >(pFormat->Sel_LV_N,invert));
		pFormat->fixDataPorts(Selection);
		if ( pRAM->addFmtLogic(pFormat, exp_pos) == false )
			throw domain_error("CSCDynamicFormatLogic::loadFormats_dbl_e_d out of RAM locations for exp fmt");
		if ( pRAM->getFmtLogic(exp_pos) != pFormat ){
			sout << Str << endl;
			LogMessage(1,sout);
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

bool
CSCDynamicFormatLogic::loadFormats_duz(int testcase, U08& drv_fmt, U08& exp_fmt)
{
	bool status = true;
	unsigned int drv_pos, exp_pos ;
	CSCFormatLogic* pFormat;
	bool invert = TestCases[testcase].invert ;
	try{
		CSCFormatLogic::UPDATEPORTDATA Selection;
		CSCFormatLogicManager* pManager = CSCFormatLogicManager::getInstance();
		CSCFormatLogicRAM* pRAM = CSCFormatLogicRAM::getInstance();

		pFormat = pManager->getFormat(TestCases[testcase].drive_format);
		Selection.push_back(std::pair< CSCFormatLogic::FmtMUXSel, bool >(pFormat->Sel_LV_M,invert));
		Selection.push_back(std::pair< CSCFormatLogic::FmtMUXSel, bool >(pFormat->Sel_LV_N,invert));
		pFormat->fixDataPorts(Selection);
		if ( pRAM->addFmtLogic(pFormat, drv_pos)== false )
			throw domain_error("CSCDynamicFormatLogic::loadFormats_duz out of RAM locations for drv fmt");
		if ( pRAM->getFmtLogic(drv_pos) != pFormat ){
			sout << Str << endl;
			LogMessage(1,sout);
		}
		drv_fmt = pRAM->getFmtLogic(drv_pos)->getFormat();

		Selection.clear();

		pFormat = pManager->getFormat(TestCases[testcase].expect_format);
		Selection.push_back(std::pair< CSCFormatLogic::FmtMUXSel, bool >(pFormat->Sel_LV_O,invert));
		pFormat->fixDataPorts(Selection);
		if ( pRAM->addFmtLogic(pFormat, exp_pos) == false )
			throw domain_error("CSCDynamicFormatLogic::loadFormats_duz out of RAM locations for exp fmt");
		if ( pRAM->getFmtLogic(exp_pos) != pFormat ){
			sout << Str << endl;
			LogMessage(1,sout);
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


bool
CSCDynamicFormatLogic::loadFormats_trpl_e(int testcase, U08& drv_fmt, U08& exp_fmt, U08& hiz_fmt, U08& drv_lo_fmt)
{
	bool status = true;
	unsigned int drv_pos, drv_lo_pos, exp_pos, hiz_pos ;
	CSCFormatLogic* pFormat;
	bool invert = TestCases[testcase].invert ;
	try{
		CSCFormatLogic::UPDATEPORTDATA Selection;
		CSCFormatLogicManager* pManager = CSCFormatLogicManager::getInstance();
		CSCFormatLogicRAM* pRAM = CSCFormatLogicRAM::getInstance();

		pFormat = pManager->getFormat("U");
		pFormat->fixDataPorts(Selection);
		if ( pRAM->addFmtLogic(pFormat, drv_pos)== false )
			throw domain_error("CSCDynamicFormatLogic::loadFormats_trpl_e out of RAM locations for drv hi");
		if ( pRAM->getFmtLogic(drv_pos) != pFormat ){
			sout << Str << endl;
			LogMessage(1,sout);
		}
		drv_fmt = pRAM->getFmtLogic(drv_pos)->getFormat();

		Selection.clear();
		pFormat = pManager->getFormat("D");
		pFormat->fixDataPorts(Selection);
		if ( pRAM->addFmtLogic(pFormat, drv_lo_pos)== false )
			throw domain_error("CSCDynamicFormatLogic::loadFormats_trpl_e out of RAM locations for drv hi");
		if ( pRAM->getFmtLogic(drv_lo_pos) != pFormat ){
			sout << Str << endl;
			LogMessage(1,sout);
		}
		drv_lo_fmt = pRAM->getFmtLogic(drv_lo_pos)->getFormat();

		Selection.clear();
		pFormat = pManager->getFormat("Z");
		pFormat->fixDataPorts(Selection);
		if ( pRAM->addFmtLogic(pFormat, hiz_pos)== false )
			throw domain_error("CSCDynamicFormatLogic::loadFormats_trpl_e out of RAM locations for drv hi");
		if ( pRAM->getFmtLogic(hiz_pos) != pFormat ){
			sout << Str << endl;
			LogMessage(1,sout);
		}
		hiz_fmt = pRAM->getFmtLogic(hiz_pos)->getFormat();

		Selection.clear();
		pFormat = pManager->getFormat(TestCases[testcase].expect_format);
		Selection.push_back(std::pair< CSCFormatLogic::FmtMUXSel, bool >(pFormat->Sel_LV_M,invert));//HC
		Selection.push_back(std::pair< CSCFormatLogic::FmtMUXSel, bool >(pFormat->Sel_LV_N,invert));//LC
		Selection.push_back(std::pair< CSCFormatLogic::FmtMUXSel, bool >(pFormat->Sel_LV_O,invert));//FF
		pFormat->fixDataPorts(Selection);
		if ( pRAM->addFmtLogic(pFormat, exp_pos) == false )
			throw domain_error("CSCDynamicFormatLogic::loadFormats_trpl_e out of RAM locations for exp fmt");
		if ( pRAM->getFmtLogic(exp_pos) != pFormat ){
			sout << Str << endl;
			LogMessage(1,sout);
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



void CSCDynamicFormatLogic::setup_tset(U32* vp, U32 tsetAddr, double t1, double t2, double t3, double t4)
{
   RtU t ;
   U32 ut ;

   if ( vp[0] != 1 ) return ;
   convertPer(t1, t ); ut = t ;
   pRT->w_rt_tg_set_t1(vp, tsetAddr, &ut);
   convertPer(t2, t ); ut = t ;
   pRT->w_rt_tg_set_t2(vp, tsetAddr, &ut);
   convertPer(t3, t ); ut = t ;
   pRT->w_rt_tg_set_t3(vp, tsetAddr, &ut);
   convertPer(t4, t );ut = t ;
   pRT->w_rt_tg_set_t4(vp, tsetAddr, &ut);
}
bool
CSCDynamicFormatLogic::loadFormats_pz_lx(int testcase, U08& drv_fmt, U08& exp_fmt,
					 U08& drv_prime_fmt, U08& drv_pz_fmt)
{
	bool status = true;
	unsigned int drv_pos, exp_pos, drv_prime_pos, drv_pz_pos ;
	CSCFormatLogic* pFormat;
	// bool invert = TestCases[testcase].invert ;
	try{
		CSCFormatLogic::UPDATEPORTDATA Selection;
		CSCFormatLogicManager* pManager = CSCFormatLogicManager::getInstance();
		CSCFormatLogicRAM* pRAM = CSCFormatLogicRAM::getInstance();

		pFormat = pManager->getFormat("PZ"); //pz
		Selection.push_back(std::pair< CSCFormatLogic::FmtMUXSel, bool >(pFormat->Sel_LV_M,false));
		pFormat->fixDataPorts(Selection);
		if ( pRAM->addFmtLogic(pFormat, drv_pz_pos)== false )
			throw domain_error("CSCDynamicFormatLogic::loadFormats_pz_lx out of RAM locations for drv hi");
		if ( pRAM->getFmtLogic(drv_pz_pos) != pFormat ){
			sout << Str << endl;
			LogMessage(1,sout);
		}
		drv_pz_fmt = pRAM->getFmtLogic(drv_pz_pos)->getFormat();

		Selection.clear();

		pFormat = pManager->getFormat(TestCases[testcase].drive_format); //duz
		Selection.push_back(std::pair< CSCFormatLogic::FmtMUXSel, bool >(pFormat->Sel_LV_N,false));
		Selection.push_back(std::pair< CSCFormatLogic::FmtMUXSel, bool >(pFormat->Sel_LV_M,false));
		pFormat->fixDataPorts(Selection);
		if ( pRAM->addFmtLogic(pFormat, drv_pos)== false )
			throw domain_error("CSCDynamicFormatLogic::loadFormats_pz_lx out of RAM locations for drv hi");
		if ( pRAM->getFmtLogic(drv_pos) != pFormat ){
			sout << Str << endl;
			LogMessage(1,sout);
		}
		drv_fmt = pRAM->getFmtLogic(drv_pos)->getFormat();

		Selection.clear();

		pFormat = pManager->getFormat(TestCases[testcase].expect_format);
		Selection.push_back(std::pair< CSCFormatLogic::FmtMUXSel, bool >(pFormat->Sel_LV_M,true));
		pFormat->fixDataPorts(Selection);
		if ( pRAM->addFmtLogic(pFormat, exp_pos) == false )
			throw domain_error("CSCDynamicFormatLogic::loadFormats_pz_lx out of RAM locations for exp fmt");
		if ( pRAM->getFmtLogic(exp_pos) != pFormat ){
			sout << Str << endl;
			LogMessage(1,sout);
		}
		exp_fmt = pRAM->getFmtLogic(exp_pos)->getFormat();

		Selection.clear();
		pFormat = pManager->getFormat("DU"); //drv_hi
		Selection.push_back(std::pair< CSCFormatLogic::FmtMUXSel, bool >(pFormat->Sel_LV_O,false));
		pFormat->fixDataPorts(Selection);
		if ( pRAM->addFmtLogic(pFormat, drv_prime_pos)== false )
			throw domain_error("CSCDynamicFormatLogic::loadFormats_pz_lx out of RAM locations for drv hi");
		if ( pRAM->getFmtLogic(drv_prime_pos) != pFormat ){
			sout << Str << endl;
			LogMessage(1,sout);
		}
		drv_prime_fmt = pRAM->getFmtLogic(drv_prime_pos)->getFormat();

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

void CSCDynamicFormatLogic::setup_fset_pz_lx(U08& drv_fmt, U08& exp_fmt,
					     U08& drv_prime_fmt, U08& drv_pz_fmt)
{
   csc_rt::UINT lclVp[] = { 1, RT_VP_ALL_CH } ;
   RtTgFmt f = (RtTgFmt) drv_prime_fmt ; //prime data O
   pRT->w_rt_tg_set_f1(lclVp, 0, &f);

   f = (RtTgFmt) drv_pz_fmt ;   //PZ_M
   pRT->w_rt_tg_set_f2(lclVp, 0, &f);

   f = (RtTgFmt) drv_fmt ; //DUZ_N_M
   pRT->w_rt_tg_set_f3(lclVp, 0, &f);

   f = (RtTgFmt) exp_fmt ; //LX_M_
   pRT->w_rt_tg_set_f4(lclVp, 0, &f);
}
void CSCDynamicFormatLogic::setup_tset_pz_lx()
{
   RtU nPeriod;
   csc_rt::UINT lclVp[] = { 1, RT_VP_ALL_CH } ;

   convertPer(cd_period, nPeriod );
   csc_rt::UINT t1 =       0; //drv
   csc_rt::UINT t2 =    nPeriod/4 ; //PZ
   csc_rt::UINT t3 =    nPeriod/2;   //DUZ
   csc_rt::UINT t4 =    3*nPeriod/4 + 1250 ; //LX_M_
   pRT->w_rt_tg_set_t1(lclVp, 0, &t1);
   pRT->w_rt_tg_set_t2(lclVp, 0, &t2);
   pRT->w_rt_tg_set_t3(lclVp, 0, &t3);
   pRT->w_rt_tg_set_t4(lclVp, 0, &t4);
}
teTaskResult
CSCDynamicFormatLogic::pgAndDatalog(const char *comment)
{
	pg_action();
	stop_pg();
	if ( cd_inv_btest(cd_vplist.get(), R_TG_FP_LF_SHFT, M_TG_FP_LF_SHFT, 0, m_expectLFSR, comment) == false )
		return keTR_FAILED ;
	else return keTR_PASSED ;
}

DIBUCardImp*
CSCDynamicFormatLogic::getDibuCardImp (  )
{
    DIBUCardImp* diubCardImp = 0;

    if(PhxUtils::isPhoenixSystem()) //KRB SPR 133928
        return diubCardImp;
    CSCTHConfigMap  *config = CSCTHConfigMap::getInstance();
    try {
	LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
	int module;
	translator.systemSlot2physicalCageSlot(DiagSupportLib::GetSlotNumber(), module);
	int slotDibu(translator.physicalCageSlot2systemSlot(module, 9));
	CSCTHConfigMap::SlotConfigMap& entry = config->getConfigMapBySlot(slotDibu);
	if ( csc::keInstrumentType_DIBU == entry.get_m_instrumentType() ) {
            Core::InstrumentInfo const * instInfo( entry.get_m_instInfoPtr( ));
	    if (0 != instInfo) diubCardImp = new DIBUCardImp(instInfo, slotDibu, "");
	}
    } catch ( ... ) {
    }

    return diubCardImp;
}

DIBUCardImp* CSCDynamicFormatLogic::getDibuCbits()
{
    if(PhxUtils::isPhoenixSystem()) //KRB SPR 133928
        return 0;
    if (!pDibu)
    {
        pDibu = getDibuCardImp();
        pDibu->init();
        pDibu->enableCbits();
    }
    return pDibu;
}
void CSCDynamicFormatLogic::releaseDibuCbits()
{
    // if(!PhxUtils::isPhoenixSystem()) //KRB SPR 133928
    CSCRelayBoard rbd(pDibu, pDPIN96);

    rbd.power(pDibu, false);
    delete pDibu;
    pDibu = NULL;
}

void CSCDynamicFormatLogic::zeroSlotCal (CSCSDPIN96Nvm *pNvm)
{
    Slot2SlotCalStruct s2s;

    pNvm->getSlot2SlotCalData(s2s);
    s2s.setSlot2SlotCalValue(0);
    s2s.setSlot2SlotFlag(false);
    pNvm->setSlot2SlotCalData(s2s);
}

time_t CSCDynamicFormatLogic::calValueOk
    (teDiagResult &result, BaseCalStruct &cal, time_t tmin,
        const char *name, stringstream &os)
{
    if (! tmin)
    {
        tm tearly;

        // 2:25 PM May 25, 2006, a day that will live in infamy
        tearly.tm_hour = 14 + 8; // Pacific Time to GMT
        tearly.tm_min = 25;
        tearly.tm_sec = 0;
        tearly.tm_mon = 5;
        tearly.tm_mday = 25;
        tearly.tm_year = 106;
        tearly.tm_isdst = true;
        tmin = mktime(&tearly);
    }
    time_t ret(0);
    bool ok = false;
    const char *pre = " cal Structure ";

    if (! cal.isCRCValid())
        os << name << pre << "invalid CRC\n";
    else if (cal.isDefaultData())
        os << name << pre << "contains default data\n";
    else if (! cal.isTimeValid())
        os << name << pre << "has an invalid time stamp\n";
    else if (tmin > (ret = cal.getTimeDate()))
        os << name << pre << "is out of date\n";
    else
        ok = true;

    switch (result)
	{
	case keCalDiagFail:
	case keCalDiagAborted:
	    break;
	case keCalDiagNone:
	case keCalDiagPass:
	    if (ok)
    		result = keCalDiagPass;
	    else
    		result = keCalDiagFail;
	    break;
	case keDiagErrorCode_Last:
	    assert (false); break;
    }
    if (ok)
        return ret;
    else
        return time(NULL) + 365 * 24 * 60 * 60;  // A year from now
}

void
CSCDynamicFormatLogic ::local_cleanup( )
{
    CSCFormatLogicRAM::getInstance()->clear();
    cleanup();
}
void
CSCDynamicFormatLogic ::cleanup( )
{
}

teDiagResult
CSCDynamicFormatLogic :: Test( )
{
    bool testPassed = true;
    try {
	initForAlltestRuns(true);
	for (int testcase = 0 ; TestCases[testcase].dram_data_set != NULL ; testcase++ ){
		char buff[60] = "";
		sprintf(buff, "Drive %s Expect %s",TestCases[testcase].drive_format.c_str(),TestCases[testcase].expect_format.c_str());
		//sout << "Drive " << TestCases[testcase].drive_format << " Expect " << TestCases[testcase].expect_format << endl;
		//LogMessage(1,sout);
		initForAtestRun (testcase);
		m_dlog->setTestID(1000 + (testcase * 10));
		if ( pgAndDatalog(buff) != keTR_PASSED){ testPassed = false ;}
	}
    } catch ( Diag::MaxFailAbortTestException e ) {
	;
    } catch ( Diag::AbortTestException e ) {
	local_cleanup ( );
	return keCalDiagAborted;
    } catch ( ... ) {
	local_cleanup ( );
	return keCalDiagAborted;
    }
    local_cleanup ( );
    /*m_strStrm << endl << " CSCDynamicFormatLogic "
	      << ( testPassed ? " Passed " : " Failed " )
	      << endl;
    m_displayUtil->logOutPut ( m_strStrm );*/
    return testPassed ? keCalDiagPass : keCalDiagFail;
}

int CSCDynamicFormatLogic::runTask()
{
   //This diag uses the 3 base classes for the new timing format scheme
   //to be emloyed by STIL and job language
   ::teDiagResult result;
   int resultPass = 0;
   int resultFail = 0;
   // Get Slot of the board being tested
   std::vector<int> vSlot;
   DiagSupportLib::GetTargetLocation(vSlot);

   if(vSlot.size() < 1)
   {
       // React on missing slot information (theoretically, this cannot happen)
       m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
       m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
       return keTR_ABORTED;
   }

   m_dlog->useRegistry(localRegistry);
   const char* taskName = "Dynamic Format Logic";
   m_dlog->DLogTestTitle(taskName);

   setDCInterface(this) ;
   for (int i = 0; i < vSlot.size(); ++ i) {
   	iSlot = vSlot[i];
	DiagSupportLib::SetSlotNumber(iSlot);

   	try {
  		Dpin96_init(iSlot, 0);   // gets a board handle for slot:mod and hooks  					    //up thr RT library
     		result = Test();
	      	Diag_cleanup();
 		if (result == keCalDiagPass)
			++resultPass;
		else
			++resultFail;

	}
   	catch (CSCErrorException  &e)  {
     		cerr << e.getMessage().c_str();
     		cerr << e.getInternalMessage().c_str();
   	}
   	catch (exception  &e)  {
     		cerr << e.what() << endl;
   	}
   }
   if ((resultFail + resultPass) != vSlot.size())
	return keTR_ABORTED;
   if (resultFail)
	return keTR_FAILED;
   else
	return keTR_PASSED;
}

void CSCDynamicFormatLogic::registerTask()
{
    // Register("Dynamic Format Logic",
          // keTSKTYPE_DIAGNOSTICS,
          // ((std::string(__FILE__) + std::string(__func__)).c_str()),
          // "REV000",
          // // description:
          // "Tests Formats created by format classes used by STIL compiler");
    // DeclareTargetType(keInstrumentType_DPin96);
}
CSCBasicOmni::CSCBasicOmni()
{
	setDCInterface(this) ;
}
CSCBasicOmni::~CSCBasicOmni()
{

}
void CSCBasicOmni::Diag_cleanup()
{

}


void
CSCBasicOmni::timingAndFormats(RtTgEdge tDrv, RtTgEdge tExp )
{
	U32 vp[] = { 1, RT_VP_ALL_CH } ;
	switch (tDrv) {
	case T1:
		switch (tExp){
		case T1:
			return;
		case T2:
			setup_fset(vp, 0, RT_FMT_DL, RT_FMT_EL, DIS_EDGE, DIS_EDGE);
			setup_fset(vp, 1, RT_FMT_DH, RT_FMT_EL, DIS_EDGE, DIS_EDGE);
			setup_tset(vp, 0, 0.0, cd_period/2.0, 3*cd_period/4.0, 3*cd_period/4.0);
			break;
		case T3:
			setup_fset(vp, 0, RT_FMT_DL, DIS_EDGE, RT_FMT_EL, DIS_EDGE);
			setup_fset(vp, 1, RT_FMT_DH, DIS_EDGE, RT_FMT_EL, DIS_EDGE);
			setup_tset(vp, 0, 0.0, 3*cd_period/4.0, cd_period/2.0, 3*cd_period/4.0);
			break;
		case T4:
			setup_fset(vp, 0, RT_FMT_DL, DIS_EDGE, DIS_EDGE, RT_FMT_EL);
			setup_fset(vp, 1, RT_FMT_DH, DIS_EDGE, DIS_EDGE, RT_FMT_EL);
			setup_tset(vp, 0, 0.0, 3*cd_period/4.0, 3*cd_period/4.0, cd_period/2.0);
			break;
		}
		break;
	case T2:
		switch (tExp){
		case T1:
			setup_fset(vp, 0, RT_FMT_EL, RT_FMT_DL, DIS_EDGE, DIS_EDGE);
			setup_fset(vp, 1, RT_FMT_EL, RT_FMT_DH, DIS_EDGE, DIS_EDGE);
			setup_tset(vp, 0, cd_period/2.0, 0.0, 3*cd_period/4.0, 3*cd_period/4.0);
			break;
		case T2:
			return;
		case T3:
			setup_fset(vp, 0, DIS_EDGE, RT_FMT_DL, RT_FMT_EL, DIS_EDGE);
			setup_fset(vp, 1, DIS_EDGE, RT_FMT_DH, RT_FMT_EL, DIS_EDGE);
			setup_tset(vp, 0, 3*cd_period/4.0, 0.0, cd_period/2.0, 3*cd_period/4.0);
			break;
		case T4:
			setup_fset(vp, 0, DIS_EDGE, RT_FMT_DL, DIS_EDGE, RT_FMT_EL);
			setup_fset(vp, 1, DIS_EDGE, RT_FMT_DH, DIS_EDGE, RT_FMT_EL);
			setup_tset(vp, 0, 3*cd_period/4.0, 0.0, 3*cd_period/4.0, cd_period/2.0);
			break;
		}
		break;
	case T3:
		switch (tExp){
		case T1:
			setup_fset(vp, 0, RT_FMT_EL, DIS_EDGE, RT_FMT_DL, DIS_EDGE);
			setup_fset(vp, 1, RT_FMT_EL, DIS_EDGE, RT_FMT_DH, DIS_EDGE);
			setup_tset(vp, 0, cd_period/2.0, 3*cd_period/4.0, 0.0, 3*cd_period/4.0);
			break;
		case T2:
			setup_fset(vp, 0, DIS_EDGE, RT_FMT_EL, RT_FMT_DL, DIS_EDGE);
			setup_fset(vp, 1, DIS_EDGE, RT_FMT_EL, RT_FMT_DH, DIS_EDGE);
			setup_tset(vp, 0, 3*cd_period/4.0, cd_period/2.0, 0.0, 3*cd_period/4.0);
			break;
		case T3:
		        return;
		case T4:
			setup_fset(vp, 0, DIS_EDGE, DIS_EDGE, RT_FMT_DL, RT_FMT_EL);
			setup_fset(vp, 1, DIS_EDGE, DIS_EDGE, RT_FMT_DH, RT_FMT_EL);
			setup_tset(vp, 0, 3*cd_period/4.0, 3*cd_period/4.0, 0.0, cd_period/2.0);
			break;
		}
		break;
	case T4:
		switch (tExp){
		case T1:
			setup_fset(vp, 0, RT_FMT_EL, DIS_EDGE, DIS_EDGE, RT_FMT_DL);
			setup_fset(vp, 1, RT_FMT_EL, DIS_EDGE, DIS_EDGE, RT_FMT_DH);
			setup_tset(vp, 0, cd_period/2.0, 3*cd_period/4.0, 3*cd_period/4.0, 0.0);
			break;
		case T2:
			setup_fset(vp, 0, DIS_EDGE, RT_FMT_EL, DIS_EDGE, RT_FMT_DL);
			setup_fset(vp, 1, DIS_EDGE, RT_FMT_EL, DIS_EDGE, RT_FMT_DH);
			setup_tset(vp, 0, 3*cd_period/4.0, cd_period/2.0, 3*cd_period/4.0, 0.0);
			break;
		case T3:
			setup_fset(vp, 0, DIS_EDGE, DIS_EDGE, RT_FMT_EL, RT_FMT_DL);
			setup_fset(vp, 1, DIS_EDGE, DIS_EDGE, RT_FMT_EL, RT_FMT_DH);
			setup_tset(vp, 0, 3*cd_period/4.0, 3*cd_period/4.0, cd_period/2.0, 0.0);
			break;
		case T4:
			return;;
		}
		break;
	}
}

int CSCBasicOmni::setup_uram()
{
   std::vector<RT_BIT> Bitstream ;
   int fail_pat[] = { 0, 0, 1, 0, 1, 1, 0 } ;
   char buf[1024];

   m_count = 3 * sizeof(fail_pat)/sizeof(int) ;
   pRT->w_rt_asm_init(TRUE);
   for ( U32 i = 0 ; i < m_count ; i++ ) {
	   sprintf(buf, "fset=%d tset=0 fcb_en ",fail_pat[i%7]);
	   if ( i==0 ) strcat(buf, " fcb_rst " );
	   pRT->w_rt_asm_uram(buf);
	   Bitstream.push_back(fail_pat[i%7]);
   }
   pRT->w_rt_asm_uram("stop");

   pRT->w_rt_vp_set_vp(RT_VP_ALL_CH);
   pRT->w_rt_LFSR_init(0);//seed lFSR

   m_expectLFSR = pRT->w_rt_LFSR_calc(m_count, &Bitstream[0]);

   int status = pRT->w_rt_asm_load(ALL_OMNI, 0);
   // Set pattern starting location
   pRT->w_K2write(ALL_OMNI, R_PG_URAM_ADD, 0);

   return status;
}

bool CSCBasicOmni::basicOmni()
{
	bool testPassed = true;
	int i, j ;
	RtTgEdge tDrv, tExp ;

	for (i = 0 ; i < 4 ; i++ ) {
		for ( j = 0 ; j < 4 ; j++ ) {
			if ( i == j ) continue ;
			cd_init_fp(0, 63, false, false);
			char buff[60] = "";
			sprintf(buff, "Drive T 0x%x Expect 0x%x", i+1, j+1);
			setup_uram(); //uram remains the same, but LFSR has to be re-seeded
			//sout << "Drive T" << i+1 << " Expect T" << j+1 << endl;
			//LogMessage(1,sout);
			tDrv = (RtTgEdge)i ; tExp = (RtTgEdge)j ;
			timingAndFormats(tDrv, tExp);
			m_dlog->setTestID(i * 20 + j * 5);
			if ( pgAndDatalog(buff) != keTR_PASSED){ testPassed = false ;}
		}
	}
	return testPassed ;
}


teDiagResult
CSCBasicOmni::Test ()
{
	bool testPassed = true;
    try {
	    initForAlltestRuns(true);
	    testPassed = basicOmni();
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
    /*m_strStrm << endl << " CSCBasicOmni "
	      << ( testPassed ? " Passed " : " Failed " )
	      << endl;
    m_displayUtil->logOutPut ( m_strStrm );*/
    return testPassed ? keCalDiagPass : keCalDiagFail;
}

int CSCBasicOmni::runTask()
{
   //This diag uses 'old style', predefined formats.
   // It attempts to accomplish a basic wiggle test
   // It runs every TG as drive and strobes with any other TG.
   // Timing is loose and the only OMNI output used is dd bit
   ::teDiagResult result;
   int resultPass = 0;
   int resultFail = 0;

   // Get Slot of the board being tested
   std::vector<int> vSlot;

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
   const char* taskName = "Basic Omni";
   m_dlog->DLogTestTitle(taskName);
   setDCInterface(this) ;

   for (int i = 0; i < vSlot.size(); ++ i) {
   	iSlot = vSlot[i];
	DiagSupportLib::SetSlotNumber(iSlot);

	try {
		Dpin96_init(iSlot, 0);   // gets a board handle for slot:mod and hooks  					    //up thr RT library
		result = Test();
		Diag_cleanup();
		if (result == keCalDiagPass)
			++resultPass;
		else
			++resultFail;
   	}
	catch (CSCErrorException  &e)  {
	     cerr << e.getMessage().c_str();
	     cerr << e.getInternalMessage().c_str();
	}
	catch (exception  &e)  {
	     cerr << e.what() << endl;
	}
   }
   if ((resultFail + resultPass) != vSlot.size())
	return keTR_ABORTED;
   if (resultFail)
	return keTR_FAILED;
   else
	return keTR_PASSED;
}

void CSCBasicOmni::registerTask()
{
    // Register("Basic Omni",
          // keTSKTYPE_DIAGNOSTICS,
          // ((std::string(__FILE__) + std::string(__func__)).c_str()),
          // "REV000",
          // // description:
          // "Tests TGs against each other");
    // DeclareTargetType(keInstrumentType_DPin96);
}

CSCLogGateDelays::CSCLogGateDelays()
{
        setDCInterface(this) ;
}
CSCLogGateDelays::~CSCLogGateDelays()
{

}

teDiagResult
CSCLogGateDelays::Test ()
{
        bool testPassed = true;
	int i , k ;
 	float nanoDelay, avrNanoDelay0, avrNanoDelay1 ;
	VernierCalStruct getVernCalTest;
        TempBaselineCalStruct getTempBLCalStruct;
        Slot2SlotCalStruct getS2CalStruct;
    try {
	CSCSDPIN96Nvm *nvm = pDPIN96->getNvm();
	nvm->getVernPicoNanoCalData ( getVernCalTest );
        nvm->getTempBaselineCalData ( getTempBLCalStruct );
        nvm->getSlot2SlotCalData ( getS2CalStruct );
        float* baselineIncident = getTempBLCalStruct.getIncident();
        float* slotCalIncident = getS2CalStruct.getSlotCalIncident();
 	for( i = 0 ; i < N_BOARD_CHNL ; i++)
        {
		for ( k = 0, avrNanoDelay0 = 0.0,  avrNanoDelay1 = 0.0 ; k < NANO_TAPS ; k++ ) {
                        nanoDelay = getVernCalTest.m_Delays[(i%N_BOARD_CHNL)*TGS_PER_CHAN].m_nanoData[k];
                        if ( nanoDelay >= TOP_VRN_DELAY ) break ;
                        if ( i < N_BOARD_CHNL/2 )
				avrNanoDelay0 += nanoDelay ;
			else
				avrNanoDelay1 += nanoDelay ;
                }
                avrNanoDelay0 = ( k ) ? avrNanoDelay0/((k-1)*1.0) : 0.0 ;//in case eeprom has bad data...
                avrNanoDelay1 = ( k ) ? avrNanoDelay1/((k-1)*1.0) : 0.0 ;//in case eeprom has bad data...
		sout << "chan " << i <<
			" avr gate delay OMNI" << ( ( i < N_BOARD_CHNL/2 )?"0\t":"1\t" ) <<
			(( i < N_BOARD_CHNL/2 )? avrNanoDelay0/1000.0  : avrNanoDelay1/1000.0 ) << "\tps"
			"Tincident Diff \t " << ( slotCalIncident[i]*1e12 -  baselineIncident[i]*1e12 ) << endl;
		LogMessage(1,sout);
	}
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
    m_strStrm << endl << " CSCLogGateDelays "
              << ( testPassed ? " Passed " : " Failed " )
              << endl;
    m_displayUtil->logOutPut ( m_strStrm );
    return testPassed ? keCalDiagPass : keCalDiagFail;
}
int CSCLogGateDelays::runTask()
{
   ::teDiagResult result(keCalDiagPass);

   // Get Slot of the board being tested
   std::vector<int> vSlot;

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
   const char* taskName = "Log Vernier Gate Delays";
   m_dlog->DLogTestTitle(taskName);

   // TODO: this onliy visits the first slot. Need to iterate over all
   // user-selected slots.
   iSlot = vSlot[0];
   DiagSupportLib::SetSlotNumber(iSlot);

   setDCInterface(this) ;
   try {
      Dpin96_init(iSlot, 0);   // gets a board handle for slot:mod and hooks                                       //up thr RT library
      result = Test();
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

void CSCLogGateDelays::registerTask()
{
    // Register("Log Vernier Gate Delays",
          // keTSKTYPE_DIAGNOSTICS,
          // ((std::string(__FILE__) + std::string(__func__)).c_str()),
          // "REV000",
          // // description:
          // "Loads vernier delays from eeprom, logs and calculates average");
    // DeclareTargetType(keInstrumentType_DPin96);
}

CSCLogTincidentDiff::CSCLogTincidentDiff()
{
        setDCInterface(this) ;
}
CSCLogTincidentDiff::~CSCLogTincidentDiff()
{

}

teDiagResult
CSCLogTincidentDiff::Test ()
{
        TempBaselineCalStruct getTempBLCalStruct;
        Slot2SlotCalStruct getS2CalStruct;
        bool testPassed = true;
	int i ;
    try {
	CSCSDPIN96Nvm *nvm = pDPIN96->getNvm();
	nvm->getTempBaselineCalData ( getTempBLCalStruct );
        nvm->getSlot2SlotCalData ( getS2CalStruct );
	float* baselineIncident = getTempBLCalStruct.getIncident();
        float* slotCalIncident = getS2CalStruct.getSlotCalIncident();
	m_dlog->DLogTestMessage(1, "Tincident in eeprom\n");
 	for( i = 0 ; i < N_BOARD_CHNL ; i++)
        {
		sout << "chan " << i <<
			" Slot " <<  slotCalIncident[i]*1e12  <<  " Baseline " << baselineIncident[i]*1e12 << endl;
		LogMessage(1,sout);
	}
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
    m_strStrm << endl << " CSCLogTincidentDiff "
              << ( testPassed ? " Passed " : " Failed " )
              << endl;
    m_displayUtil->logOutPut ( m_strStrm );
    return testPassed ? keCalDiagPass : keCalDiagFail;
}
int CSCLogTincidentDiff::runTask()
{
   ::teDiagResult result(keCalDiagPass);

   // Get Slot of the board being tested
   std::vector<int> vSlot;
   DiagSupportLib::GetTargetLocation(vSlot);

   if(vSlot.size() < 1)
   {
       // React on missing slot information (theoretically, this cannot happen)
       m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
       m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
       return keTR_ABORTED;
   }

   m_dlog->useRegistry(localRegistry);
   const char* taskName = "Log Tincident Diff";
   m_dlog->DLogTestTitle(taskName);

   // TODO: this onliy visits the first slot. Need to iterate over all
   // user-selected slots.
   iSlot = vSlot[0];
   DiagSupportLib::SetSlotNumber(iSlot);

   setDCInterface(this) ;
   try {
      Dpin96_init(iSlot, 0);   // gets a board handle for slot:mod and hooks                                       //up thr RT library
      result = Test();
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

void CSCLogTincidentDiff::registerTask()
{
    // Register("Log Tincident Diff",
          // keTSKTYPE_DIAGNOSTICS,
          // ((std::string(__FILE__) + std::string(__func__)).c_str()),
          // "REV000",
          // // description:
          // "Loads Tincident from Baseline and Slot cals and logs");
    // DeclareTargetType(keInstrumentType_DPin96);
}

CSCTestTimer3::CSCTestTimer3()
{
        setDCInterface(this) ;
}
CSCTestTimer3::~CSCTestTimer3()
{

}

extern "C" int rt_timer_set_smart_timer(double the_pause);
extern "C" int rt_timer_get_smart_timer(double* the_pause);
extern "C" unsigned int K2read(csc_rt::UINT,  RtAddress _reg);

teDiagResult
CSCTestTimer3::Test ()
{
	CSCUtilImpl clk;
	unsigned long long ticks ;
	int i ;
	char s[100] ;
        bool testPassed = true;
    try {
        // CSCSDPIN96Nvm *nvm = pDPIN96->getNvm();
	clk.calibrateWait();
        m_dlog->DLogTestMessage(1, "100 dpin init\n");
        ticks = clk.getNanoSecTime() ;
	// pRT->w_K2write(IC0, R_IC_TIMER3_RST , 1);
	// pRT->w_K2write(IC0, R_IC_TIMER3, 1);
	// while( pRT->w_K2read(IC0, R_IC_TIMER3) &&  CheckState() != keCMD_STOP ) ;
	//double timeout ;
	for ( i = 0 ; i < 50 ; i++ ) {
        	pDPIN96->init(m_BoardOffset);
			// pRT->w_K2read(OMNI0, R_PG_BUSY);
			//pRT->w_K2read(IC0, R_IC_TIMER3);
			//K2read(IC0, R_PG_BUSY);
			// K2read(IC0, R_IC_TIMER3);
			//rt_timer_get_smart_timer(&timeout);
			// rt_timer_set_smart_timer(5.0e8);
			//pRT->w_rt_pg_wait(500000000, FALSE);
			// pRT->w_rt_pg_stop();
			//pRT->w_K2read(OMNI0, R_IC_TIMER3) ;
			// pRT->w_K2read(OMNI1, R_IC_TIMER3) ;
	}
	ticks = clk.getNanoSecTime() - ticks ;
	i = static_cast<int>(ticks) ;
	sprintf(s, "pres timer interval is %d\n", i );
        m_dlog->DLogTestMessage(1, s);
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
    m_strStrm << endl << " CSCTestTimer3 "
              << ( testPassed ? " Passed " : " Failed " )
              << endl;
    m_displayUtil->logOutPut ( m_strStrm );
    return testPassed ? keCalDiagPass : keCalDiagFail;
}

int CSCTestTimer3::runTask()
{
   ::teDiagResult result(keCalDiagPass);

   // Get Slot of the board being tested
   std::vector<int> vSlot;
   DiagSupportLib::GetTargetLocation(vSlot);

   if(vSlot.size() < 1)
   {
       // React on missing slot information (theoretically, this cannot happen)
       m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
       m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
       return keTR_ABORTED;
   }

   m_dlog->useRegistry(localRegistry);
   const char* taskName = "TIMER3";
   m_dlog->DLogTestTitle(taskName);

   // TODO: this onliy visits the first slot. Need to iterate over all
   // user-selected slots.
   iSlot = vSlot[0];
   DiagSupportLib::SetSlotNumber(iSlot);

   setDCInterface(this) ;
   try {
      Dpin96_init(iSlot, 0);   // gets a board handle for slot:mod and hooks                                       //up thr RT library
      result = Test();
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

void CSCTestTimer3::registerTask()
{
    // Register("TIMER3",
          // keTSKTYPE_DIAGNOSTICS,
          // ((std::string(__FILE__) + std::string(__func__)).c_str()),
          // "REV000",
          // // description:
          // "Use hi res timer to check IC FPGA's TIMER3");
    // DeclareTargetType(keInstrumentType_DPin96);
}

