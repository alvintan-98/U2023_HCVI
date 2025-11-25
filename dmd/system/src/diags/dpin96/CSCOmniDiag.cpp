/**********************************************************************
 * Module:	CSCOmniDiag.cpp                                              
 *                                                                    
 * Author:	Ovi Chitayat
 *		Copyright 2007, Credence Systems Corporation              
 *                                                                    
 * Purpose:	Provide Added coverage for OMNI as needed. 
 *                                                                     
 * Notes:	See 
 *		$Diamond/dmd_doc/CUP/SwDocs/ DPIN96_Eventbased_Timing_Translation.doc
 *		$Diamond/dmd_doc/CUP/SwDocs/EventsToFormatMap.doc
 *		base class is in CSCDynamicFormatLogic.cpp and that is modeled 
 *		after (copied and massaged from) CSCMCDramDiag.cpp
 **********************************************************************/

#include <iostream>
#include <math.h>


#include <string>
#include <map>
#define SPE_CONTROLLER_REV2
#include "cd_pg.h"
#include "CSCAbortTestException.h"
#include "map"
#include "CSCOmniDiag.h"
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


#define DIS_EDGE ((RtTgFmt)0x40)

static const int by7Pat[] = { 0, 0, 1, 1, 0, 1, 0 } ;

static const string Str = "Newly requested Format might already exist in RAM" ;

#if 0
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

#endif

CSCOmniDiag::CSCOmniDiag()
{
	setDCInterface(this) ;
}
CSCOmniDiag::~CSCOmniDiag()
{

}
void CSCOmniDiag::Diag_cleanup()
{

}


void
CSCOmniDiag::timingAndFormats() 
{
	U32 vpAll[] = { 1, RT_VP_ALL_CH } ;
	U32 vp0[] = { 1, 0 } ;
	U32 vp1[] = { 1, 1 } ;

	//quite everybody
	setup_fset(vpAll, 0, RT_FMT_DC, RT_FMT_DC, RT_FMT_DC, RT_FMT_DC);
	setup_fset(vpAll, 1, RT_FMT_DC, RT_FMT_DC, RT_FMT_DC, RT_FMT_DC);

	//chan 0 drive 
	setup_fset(vp0, 0, RT_FMT_DL, RT_FMT_DH, RT_FMT_DC, RT_FMT_DC);
	setup_fset(vp0, 1, RT_FMT_DC, RT_FMT_DC, RT_FMT_DL, RT_FMT_DC);
	setup_tset(vp0, 0, cd_period, 0.0, 20e-9, 3*cd_period/4.0, 3*cd_period/4.0);
	setup_tset(vp0, 1, cd_period, 0.0, 3*cd_period/4.0, 20e-9, 3*cd_period/4.0);

	//chan 1 strobe
	setup_fset(vp1, 0, RT_FMT_DL, RT_FMT_DH, DIS_EDGE, DIS_EDGE);
	setup_fset(vp1, 1, RT_FMT_DC, DIS_EDGE, RT_FMT_DL, DIS_EDGE);
	setup_tset(vp1, 0, cd_period, 0.0, 20e-9, 3*cd_period/4.0, 3*cd_period/4.0);
	setup_tset(vp1, 1, cd_period, 0.0, 3*cd_period/4.0, 20e-9, 3*cd_period/4.0);
}

int CSCOmniDiag::setup_uram()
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

bool CSCOmniDiag::TsetOmniOnly()
{
	bool testPassed = true;
	
	cd_init_fp(0, 63, false, false);
	setup_uram();
	timingAndFormats();
	if ( pgAndDatalog() != keTR_PASSED) testPassed = false ;

	return testPassed ;
}


teDiagResult 
CSCOmniDiag::Test ()
{
	bool testPassed = true;
    try {
	    initForAlltestRuns(); 
	    testPassed = TsetOmniOnly();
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
    m_strStrm << endl << " CSCOmniDiag " 
	      << ( testPassed ? " Passed " : " Failed " )
	      << endl;
    m_displayUtil->logOutPut ( m_strStrm );
    return testPassed ? keCalDiagPass : keCalDiagFail;
}

int CSCOmniDiag::runTask()
{
   ::teDiagResult result(keCalDiagPass);
   if(!GetTargetLocation(&iSlot)) {
       // React on missing slot information (theoretically, this cannot happen)
       m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
       m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
       return keTR_ABORTED;
   }

   const char* taskName = "Basic Omni";
   m_dlog->DLogTestTitle(taskName);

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

void CSCOmniDiag::registerTask()
{
//    Register("Basic Omni",
//          keTSKTYPE_DIAGNOSTICS,
//          ((std::string(__FILE__) + std::string(__func__)).c_str()),
//          "REV000",
//          // description:
//          "Tests TGs against each other");
//    DeclareTargetType(keInstrumentType_DPin96);
}
