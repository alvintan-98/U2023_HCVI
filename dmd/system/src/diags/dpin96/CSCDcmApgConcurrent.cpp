/***************************************************************************************
*
*       Test Module: CSCDcmApgConcurent.cpp
*
*	By: 	   Hieu Le   8/12/2008
*
*	Description:
*           This test verifies concurent execution of Apg/lvm burst and Dcm capture data
*           during the pattern burst.
*
* 	Test Requirements:
*           VMC FPGA must be configured with bitmap support firmware or test will not execute.
*
*/


#include <iostream>
#include <math.h>

#include <string>
#include <map>
#define SPE_CONTROLLER_REV2
#include "cd_pg.h"
#include "CSCAbortTestException.h"

#include "map"

#include "CSCDcmApgConcurrent.h"

/* Import from DramDiag  */
#include "UtilImpl.h"
#include "CDPin96BoardDiag.h"
///<SPR_128061>	- redefinition problem
#ifdef H
#undef H
#endif
///</SPR_128061>

#include "TestIDRegistry_chk.h"

using namespace std;
using namespace csc;
using namespace dpin96 ;
using namespace CSC::DMD;
using namespace CSC::Diag;
using namespace CSC::Diag::Dpin96;

using namespace csc_rt ;
using LTXC::Cosmos::MicroSecDelay;


#define DPIN96_32M_MAX_ADDR  0x1FFFFFF;
#define DPIN96_16M_MAX_ADDR  0xFFFFFF;


static csc::UINT32 test_pattern3_vmc[] = {
   // STV=1 on all vectors
   // Same STIL tag on each vector
   // Drive Lo, Compare Lo, no repeats.
   //   w0          w1         w2          w3          w4          w5          w6
   0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, // 0
   //                      0x00000001   D64-64 = STV
   //                      0x00001F00   D72-76 = opcode
   };


CSCDcmApgConcurrent::CSCDcmApgConcurrent()
{

   setDCInterface(this) ;
   // m_displayUtil = new DiagDisplayUtil ( this );

   // m_DCInterface->LogMessage(sout, keDCLOG_ALL);

}
CSCDcmApgConcurrent::~CSCDcmApgConcurrent()
{

}


/*************************************************************************
*
* 	Function: 	resrc_init
*
*/


void
CSCDcmApgConcurrent::resrc_init( )
{
   m_slot   = iSlot;

   const CSCTHConfigMap::SlotConfigMap &slotConfigMp(CSCTHConfigMap::getInstance ()->getConfigMapBySlot(m_slot));


   // create services layer card imp to access the registers.

   // m_dp96DcmXfer  	= new Dpin96::CSCDpin96DCMXferDiag( );
   m_dp96DcmXfer  	= new Dpin96::CSCDpin96DCMXferDiag( );

   m_pDCMScramble  	= new CSCDPIN96DCMScramble(slotConfigMp.get_m_instInfoPtr(), m_slot);

   // m_DramDiag		= new CSCMCDramDiag(m_slot, this);

   // m_pScramFunc         = new CSCScramblerFuncTest(m_slot, this);

   m_DcmDiagNew		= new CSCMCDcmDiagNew(m_slot, this);

   m_dp96DcmXfer->init(m_slot);
   m_pDCMScramble->init();

}



/*************************************************************************
*
* 	Function:   get_brd_offset()
*/


int
CSCDcmApgConcurrent::get_brd_offset( )
{
   unsigned int dpin_idx(0);
   CSCTHConfigMap *pTHConfig = CSCTHConfigMap::getInstance();
   CSCTHConfigMap::SlotConfigTable const &slotConfigMaps(pTHConfig->getConfigTable());
   for (CSCTHConfigMap::SlotConfigTable::const_iterator itr(slotConfigMaps.begin()), iEnd(slotConfigMaps.end()); itr != iEnd; ++itr, ++dpin_idx) {
       if (itr->second.get_m_instrumentType() == csc::keInstrumentType_DPin96)  {
          if (static_cast<unsigned int>(iSlot) == itr->second.get_m_slot()) {
             // cout << " iModule is presented as : "  << iModule << endl;
             break;
          }
       }
   }
   return dpin_idx;
}

/*************************************************************************
*
* 	Function: 	Diag_cleanup
*
*/

void CSCDcmApgConcurrent::ApgDiag_cleanup()
{

   //const int omniAllPage    = dpin96::Page_Omni_All;
   const int mcAllPage      = dpin96::Page_MemCtrl_All;


   // cleanup setup_deep_capture()
   // CGEN reset
   pDPIN96->writePageDPIN96Reg(mcAllPage, A_VMC_CGEN_CSR, 0x8000);
   // normal capture no filter
   pDPIN96->writePageDPIN96Reg(mcAllPage, A_VMC_CGEN_CSR, 0x0080);
   // Set input filter mode: in default mode
   pDPIN96->writePageDPIN96Reg(mcAllPage, A_VMC_CGEN_INPUT_FILTER_CSR, 0x808080);            // reset filter mode to default
   // normal capture no filter
   pDPIN96->writePageDPIN96Reg(mcAllPage, A_VMC_CLC_CSR, 0x8000);
   // reset VMC_DCM_CSR
   pDPIN96->writePageDPIN96Reg(mcAllPage, A_VMC_DCM_CSR, 0x100000);

   // put dg output mux back into default state

   U32 tgInmux_m = CSCAPGCmnConstants::OutMuxTopoM;
   U32 tgInmux_n = CSCAPGCmnConstants::OutMuxTopoN;
   U32 tgInmux_o = CSCAPGCmnConstants::OutMuxTopoO;
   U32 tgInmux_p = CSCAPGCmnConstants::OutMuxTopoP;
   U32 offsetVal = 16;
   // U32 brd_offset = iSlot*96;
   U32 brd_offset = 96*get_brd_offset();          // insert on 9/2/2008
   U32 dg_Outmux_default = 0x24;

   // loadAPGTopoOutputTGInputMux( csc::UINT32 vpIndx, csc::UINT32 mux, csc::UINT32 regValue )

   // if (iSlot) {
      // map DG_out to virtual pin;  here the DG_type is defined by mux_type i.e.: DG_M output to mux_m and muxo and DG_N to mux_n and mux_p
   for (U32 idx=0; idx <= 1; idx++) {
     pDPIN96->loadAPGTopoOutputTGInputMux(brd_offset + idx, tgInmux_m, dg_Outmux_default);
     pDPIN96->loadAPGTopoOutputTGInputMux(brd_offset + idx, tgInmux_n, dg_Outmux_default);
     pDPIN96->loadAPGTopoOutputTGInputMux(brd_offset + idx, tgInmux_o, dg_Outmux_default);
     pDPIN96->loadAPGTopoOutputTGInputMux(brd_offset + idx, tgInmux_p, dg_Outmux_default);

     pDPIN96->loadAPGTopoOutputTGInputMux(brd_offset + idx+offsetVal, tgInmux_m, dg_Outmux_default);
     pDPIN96->loadAPGTopoOutputTGInputMux(brd_offset + idx+offsetVal, tgInmux_n, dg_Outmux_default);
     pDPIN96->loadAPGTopoOutputTGInputMux(brd_offset + idx+offsetVal, tgInmux_o, dg_Outmux_default);
     pDPIN96->loadAPGTopoOutputTGInputMux(brd_offset + idx+offsetVal, tgInmux_p, dg_Outmux_default);
   }

   // map DG out to upper 48 pin group
   U32 baseIdx = 48;
   for (U32 idx = baseIdx; idx <= baseIdx + 1; idx++) {
     pDPIN96->loadAPGTopoOutputTGInputMux(brd_offset + idx, tgInmux_m, dg_Outmux_default);
     pDPIN96->loadAPGTopoOutputTGInputMux(brd_offset + idx, tgInmux_n, dg_Outmux_default);
     pDPIN96->loadAPGTopoOutputTGInputMux(brd_offset + idx, tgInmux_o, dg_Outmux_default);
     pDPIN96->loadAPGTopoOutputTGInputMux(brd_offset + idx, tgInmux_p, dg_Outmux_default);

     pDPIN96->loadAPGTopoOutputTGInputMux(brd_offset + idx+offsetVal, tgInmux_m, dg_Outmux_default);
     pDPIN96->loadAPGTopoOutputTGInputMux(brd_offset + idx+offsetVal, tgInmux_n, dg_Outmux_default);
     pDPIN96->loadAPGTopoOutputTGInputMux(brd_offset + idx+offsetVal, tgInmux_o, dg_Outmux_default);
     pDPIN96->loadAPGTopoOutputTGInputMux(brd_offset + idx+offsetVal, tgInmux_p, dg_Outmux_default);
   }


   // put EcrMux back into default state
   int maxIdx = 40;
   int default_state = 0x28;
   int regOffset = 4;

   for (int idx = 0; idx < maxIdx; idx++) {
     pDPIN96->writePageDPIN96Reg(mcAllPage, A_PG_ECR_ADD_MX + idx*regOffset,  default_state);
   }

  /*
   pRT = 0;

   if(pDPIN96) {
     delete pDPIN96;
     pDPIN96 = 0;
   }
  */

   if(m_dp96DcmXfer) {
     delete m_dp96DcmXfer;
     m_dp96DcmXfer = 0;
   }
   if(m_pDCMScramble){
     delete m_pDCMScramble;
     m_pDCMScramble = 0;
   }
   if(m_DcmDiagNew) {
     delete m_DcmDiagNew;
     m_DcmDiagNew = 0;
   }
}


/*************************************************************************
*
* 	Function:	setup_EcrMux
*
*	Description:
*		This function setup ECR mux io map to capture Apg logical
*		address on a selected Data Generation source (either M or N)
*		in the order specified in this routine into DCM block during
*		a pattern burst. This address information is referred to as
*		context info in bitmap terms to provide reference to the Dut
*		specific address where fail has occurs during a test run.
*
*/


void CSCDcmApgConcurrent::setup_EcrMux ( 	int pageData,
						int cols,
						int data	)
{

    // cscDirect->write( m_mod, m_slot, PG_ECR_ADD_MX +  0*4,  Y0, PAGE_Omni0 );
    pDPIN96->writePageDPIN96Reg(pageData, A_PG_ECR_ADD_MX + 0*4,  0x20);		// Z0
    pDPIN96->writePageDPIN96Reg(pageData, A_PG_ECR_ADD_MX + 1*4,  0x21);		// Z1
    pDPIN96->writePageDPIN96Reg(pageData, A_PG_ECR_ADD_MX + 2*4,  0x22);		// Z2
    pDPIN96->writePageDPIN96Reg(pageData, A_PG_ECR_ADD_MX + 3*4,  0x10);			// X0
    pDPIN96->writePageDPIN96Reg(pageData, A_PG_ECR_ADD_MX + 4*4,  0x11);			// X1
    pDPIN96->writePageDPIN96Reg(pageData, A_PG_ECR_ADD_MX + 5*4,  0x12);			// X2
    pDPIN96->writePageDPIN96Reg(pageData, A_PG_ECR_ADD_MX + 6*4,  0x13);			// X3
    pDPIN96->writePageDPIN96Reg(pageData, A_PG_ECR_ADD_MX + 7*4,  0x28);	// Z7
    pDPIN96->writePageDPIN96Reg(pageData, A_PG_ECR_ADD_MX + 8*4,  0x28);	// Z7
    pDPIN96->writePageDPIN96Reg(pageData, A_PG_ECR_ADD_MX + 9*4,  0x28);	// Z7
    pDPIN96->writePageDPIN96Reg(pageData, A_PG_ECR_ADD_MX + 10*4, 0x28);	// Z7
    pDPIN96->writePageDPIN96Reg(pageData, A_PG_ECR_ADD_MX + 11*4, 0x28);	// Z7
    pDPIN96->writePageDPIN96Reg(pageData, A_PG_ECR_ADD_MX + 12*4, 0x28);	// Z7
    pDPIN96->writePageDPIN96Reg(pageData, A_PG_ECR_ADD_MX + 13*4, 0x28);	// Z7
    pDPIN96->writePageDPIN96Reg(pageData, A_PG_ECR_ADD_MX + 14*4, 0x28);	// Z7
    pDPIN96->writePageDPIN96Reg(pageData, A_PG_ECR_ADD_MX + 15*4, 0x28);	// Z7
    pDPIN96->writePageDPIN96Reg(pageData, A_PG_ECR_ADD_MX + 16*4, 0x0);	  	// Y0
    pDPIN96->writePageDPIN96Reg(pageData, A_PG_ECR_ADD_MX + 17*4, 0x1);	  	// Y1
    pDPIN96->writePageDPIN96Reg(pageData, A_PG_ECR_ADD_MX + 18*4, 0x2);	  	// Y2
    pDPIN96->writePageDPIN96Reg(pageData, A_PG_ECR_ADD_MX + 19*4, 0x3);	  	// Y3
    pDPIN96->writePageDPIN96Reg(pageData, A_PG_ECR_ADD_MX + 20*4, 0x28);	// Z7
    pDPIN96->writePageDPIN96Reg(pageData, A_PG_ECR_ADD_MX + 21*4, 0x28);	// Z7
    pDPIN96->writePageDPIN96Reg(pageData, A_PG_ECR_ADD_MX + 22*4, 0x28);	// Z7
    pDPIN96->writePageDPIN96Reg(pageData, A_PG_ECR_ADD_MX + 23*4, 0x28);	// Z7
    pDPIN96->writePageDPIN96Reg(pageData, A_PG_ECR_ADD_MX + 24*4, 0x28);	// Z7
    pDPIN96->writePageDPIN96Reg(pageData, A_PG_ECR_ADD_MX + 25*4, 0x28);	// Z7
    pDPIN96->writePageDPIN96Reg(pageData, A_PG_ECR_ADD_MX + 26*4, 0x28);	// Z7
    pDPIN96->writePageDPIN96Reg(pageData, A_PG_ECR_ADD_MX + 27*4, 0x28);	// Z7
    pDPIN96->writePageDPIN96Reg(pageData, A_PG_ECR_ADD_MX + 28*4, 0x28);	// Z7
    pDPIN96->writePageDPIN96Reg(pageData, A_PG_ECR_ADD_MX + 29*4, 0x28);	// Z7
    pDPIN96->writePageDPIN96Reg(pageData, A_PG_ECR_ADD_MX + 30*4, 0x28);	// Z7
    pDPIN96->writePageDPIN96Reg(pageData, A_PG_ECR_ADD_MX + 31*4, 0x28);	// Z7
    pDPIN96->writePageDPIN96Reg(pageData, A_PG_ECR_ADD_MX + 32*4, 0x28);	// Z7
    pDPIN96->writePageDPIN96Reg(pageData, A_PG_ECR_ADD_MX + 33*4, 0x28);	// Z7
    pDPIN96->writePageDPIN96Reg(pageData, A_PG_ECR_ADD_MX + 34*4, 0x28);	// Z7
    pDPIN96->writePageDPIN96Reg(pageData, A_PG_ECR_ADD_MX + 35*4, 0x28);	// Z7
    pDPIN96->writePageDPIN96Reg(pageData, A_PG_ECR_ADD_MX + 36*4, 0x28);	// Z7
    pDPIN96->writePageDPIN96Reg(pageData, A_PG_ECR_ADD_MX + 37*4, 0x28);	// Z7
    pDPIN96->writePageDPIN96Reg(pageData, A_PG_ECR_ADD_MX + 38*4, 0x28);	// Z7
    pDPIN96->writePageDPIN96Reg(pageData, A_PG_ECR_ADD_MX + 39*4, 0x28);	// Z7

}


/*************************************************************************
*
* 	Function: 	setup_uram_concur1
*
*
*/

void CSCDcmApgConcurrent::setup_uram_concur1 ( 	U32 pageData,
			   			int startAddr,
			   			U32 cycCount,
			   			bool ecr_en )
{

   char buf[1024];
   const int loadAddr = 0;               // URAM data load address

/*
#if defined(DEBUG_MODE)
   sout << " setup_uram_rt " << endl;
   LogMessage(sout, keDCLOG_ALL);
#endif
*/
   // initialize the assembler
   pRT->w_rt_asm_init(TRUE);

   // "Or" start address with bit field 31 bit asserted (branch to the specified 24 bit LVM address) (if this bit is 0, it
   // signal vmc continues to the next LVM address or incrementing the current address).
   startAddr |= 0x80000000;
   cycCount = 0x23;          // the cycle count information indicates that there will be 23 cycles before the pattern complete

   // startAddr = 0x80000000, cycCount = 0x23
   // assembler line formatting first with copy text into string, then submit it to the assembler for post processing.
   // remember to add correct line number in ascending order at beginning of each line (important!!! assembler will not assemble
   // and write into Uram if the line number is not properly assigned.

   // line# 0
   sprintf(buf, " ld@boc lvm fca_en lcnt ecr opcode=incc if [dram] lvmstart=%u lvmcount=%u", (unsigned int) startAddr, cycCount);//32_to_64_porting
   // sprintf(buf, " lce=1 ld@boc lvm fca_en lcnt ecr opcode=incc if [dram] lvmstart=%lu lvmcount=%lu", (unsigned int) startAddr, cycCount);
   pRT->w_rt_asm_uram(buf);

   startAddr = 0xFFFFFFFF;
   sprintf(buf, " inv@eoc ld@eoc tset=3 fset=3 stv fca_en lc=0 lgrps[A] lsegs[X,Y,Z] lvmstart=%u", (unsigned int) startAddr);
   pRT->w_rt_asm_uram(buf);

   // unsigned int datVal = 7;
   // sprintf(buf, "  inv@eoc ld@eoc tset=2 fset=3 stv fca_en loadcmd=lc ", datVal);
   sprintf(buf, "  inv@eoc ld@eoc tset=3 fset=3 stv fca_en lc=0x700000000 lgrps[A] lsegs[Z] lvmstart=%u", (unsigned int) startAddr);
   pRT->w_rt_asm_uram(buf);

   sprintf(buf, " inv@eoc ld@eoc tset=3 fset=3 stv fca_en lcc=0x000F0000 lgrps[A] lsegs[Y] lvmstart=%u", (unsigned int) startAddr);
   pRT->w_rt_asm_uram(buf);

   sprintf(buf, "  inv@eoc ld@eoc tset=3 fset=3 stv fca_en lcc=0xF lgrps[A] lsegs[X] lvmstart=%u", (unsigned int) startAddr);
   pRT->w_rt_asm_uram(buf);

   sprintf(buf, " inv@eoc ld@eoc tset=3 fset=3 stv fca_en lcc=0x700000000 lgrps[A] lsegs[Z] lvmstart=%u", (unsigned int) startAddr);
   pRT->w_rt_asm_uram(buf);

   sprintf(buf, " inv@eoc ld@eoc tset=3 fset=3 stv fca_en lce=0x000F0000 lgrps[A] lsegs[Y] lvmstart=%u", (unsigned int) startAddr);
   pRT->w_rt_asm_uram(buf);

   sprintf(buf, " inv@eoc ld@eoc tset=3 fset=3 stv fca_en lce=0xF lgrps[A] lsegs[X] lvmstart=%u", (unsigned int) startAddr);
   pRT->w_rt_asm_uram(buf);

   sprintf(buf, "  inv@eoc ld@eoc tset=3 fset=3 stv fca_en lce=0x700000000 lgrps[A] lsegs[Z] lvmstart=%u", (unsigned int) startAddr);
   pRT->w_rt_asm_uram(buf);

   // sprintf(buf, "9:  llc=7 lsegs=[0] ld@boc tset=3 fset=3 stv fca_en");
   sprintf(buf, "  inv@eoc ld@eoc llc=7 lsegs=[0] lc_rst[0] tset=3 fset=3 stv fca_en stv  lvmstart=%u", (unsigned int) startAddr);
   pRT->w_rt_asm_uram(buf);

   sprintf(buf, " inv@eoc ld@eoc llc=5 lsegs=[1] lc_rst[1] tset=3 fset=3 stv fca_en lvmstart=%u", (unsigned int) startAddr);
   pRT->w_rt_asm_uram(buf);

   startAddr = 0x0;
   sprintf(buf, "  inv@eoc ld@eoc tset=3 fset=3 lvm stv fca_en lcnt ecr  opcode=inc ");
   pRT->w_rt_asm_uram(buf);

   startAddr = 0xFFFFFFFF;
   sprintf(buf, " inv@eoc ld@eoc tset=1 fset=1 stv fca_en lvmstart=%u", (unsigned int) startAddr);
   pRT->w_rt_asm_uram(buf);

   // line 13
   unsigned int bra_addr = 13;
   sprintf(buf, "  inv@eoc ld@eoc tset=1 fset=1 stv fca_en dset_N=1 opcode=brac addr=%u if [!lc0] lvmstart=%u ", bra_addr, (unsigned int)startAddr);
   pRT->w_rt_asm_uram(buf);

   startAddr = 0x20000000;
   sprintf(buf, " inv@eoc ld@eoc tset=2 fset=2 main[A]=DHH alt[A]=DHH lvm stv fca_en lcnt ecr lvmstart=%u ", (unsigned int) startAddr);
   pRT->w_rt_asm_uram(buf);

   bra_addr = 15;
   sprintf(buf, "  inv@eoc ld@eoc tset=2 fset=2 main[A]=DHH alt[A]=DHH lvm stv fca_en lcnt ecr dset_M=1 lvmstart=%u opcode=brac addr=%u if [!lc1]", (unsigned int) startAddr, bra_addr) ;
   pRT->w_rt_asm_uram(buf);

   sprintf(buf, "  inv@eoc ld@eoc tset=2 fset=2 main[A]=DHH alt[A]=DHH lvm stv fca_en lcnt ecr lvmstart=%u ", (unsigned int) startAddr);
   pRT->w_rt_asm_uram(buf);

   sprintf(buf, "  inv@eoc ld@eoc tset=2 fset=2 main[A]=DHH alt[A]=DHH lvm stv fca_en lcnt ecr lvmstart=%u ", (unsigned int) startAddr);
   pRT->w_rt_asm_uram(buf);

   // line# 18
   bra_addr = 12;
   startAddr = 0xFFFFFFFF;
   sprintf(buf, " inv@eoc ld@eoc if [!eq] tset=1 fset=1 main[A]=HII alt[A]=HII lnk[A]=XY csegs[X,Y] stv fca_en opcode=brac addr=%u s0=A s1=Acmp lvmstart=%u ", bra_addr, (unsigned int)startAddr);
   pRT->w_rt_asm_uram(buf);

   sprintf(buf, "  inv@eoc ld@eoc tset=3 fset=3 stv fca_en lvmstart=%u ", (unsigned int)startAddr);
   pRT->w_rt_asm_uram(buf);

   // line# 20
   startAddr = 0x7;
   cycCount  = 0x825;
   sprintf(buf, " tset=0 fset=0 lvm fca_en lcnt ecr opcode=incc if [dram] lvmstart=%u lvmcount=%u", (unsigned int) startAddr, cycCount);//32_to_64_porting
   pRT->w_rt_asm_uram(buf);

   startAddr = 0xD;
   cycCount  = 0x1;
   sprintf(buf, " stop lvm fca_en lcnt ecr lvmstart=%u lvmcount=%u ", (unsigned int) startAddr, cycCount);//32_to_64_porting
   pRT->w_rt_asm_uram(buf);

   // when all lines are entered then a load statement is invoked and status is checked.
   // watch for error message outputs to the standard output terminal.
   unsigned int section = pDPIN96->convertPageToSection(pageData);
   int status = pRT->w_rt_asm_load(section, loadAddr);
   if (status == ERROR)  {
      sout << endl << "Error:  URAM assemble/load error," << __FILE__ << ", "
      << __LINE__ << endl << endl;
      LogMessage(1,sout);
   }

   // Set pattern starting location
   pRT->w_K2write(section, R_PG_URAM_ADD, loadAddr);

}




/*************************************************************************
*
* 	Function: 	setup_uram_concur2
*
*	Notes: 	This function is same as setup_uram_concur1 with only few
*		differences below:
*
*		  1. First call to Lvm address changed to 0x8000000E
*		  2. lvm address and cycle count on line 20 changed to 0x15 and 0x1225
*		  3. lvm address on line changed to 0x1B.
*/

void CSCDcmApgConcurrent::setup_uram_concur2 ( 	U32 pageData,
			   			int startAddr,
			   			U32 cycCount,
			   			bool ecr_en )
{

   char buf[1024];
   const int loadAddr = 0;               // URAM data load address

/*
#if defined(DEBUG_MODE)
   sout << " setup_uram_rt " << endl;
   LogMessage(sout, keDCLOG_ALL);
#endif
*/
   // initialize the assembler
   pRT->w_rt_asm_init(TRUE);

   // "Or" start address with bit field 31 bit asserted (branch to the specified 24 bit LVM address) (if this bit is 0, it

   startAddr |= 0x8000000E;		// was 0x80000000
   cycCount = 0x23;          // the cycle count information indicates that there will be 23 cycles before the pattern complete

   // line# 0
   sprintf(buf, " ld@boc lvm fca_en lcnt ecr opcode=incc if [dram] lvmstart=%u lvmcount=%u", (unsigned int) startAddr, cycCount);//32_to_64_porting
   // sprintf(buf, " lce=1 ld@boc lvm fca_en lcnt ecr opcode=incc if [dram] lvmstart=%lu lvmcount=%lu", (unsigned int) startAddr, cycCount);
   pRT->w_rt_asm_uram(buf);

   startAddr = 0xFFFFFFFF;
   sprintf(buf, " inv@eoc ld@eoc tset=3 fset=3 stv fca_en lc=0 lgrps[A] lsegs[X,Y,Z] lvmstart=%u", (unsigned int) startAddr);
   pRT->w_rt_asm_uram(buf);

   // unsigned int datVal = 7;
   // sprintf(buf, "  inv@eoc ld@eoc tset=2 fset=3 stv fca_en loadcmd=lc ", datVal);
   sprintf(buf, "  inv@eoc ld@eoc tset=3 fset=3 stv fca_en lc=0x700000000 lgrps[A] lsegs[Z] lvmstart=%u", (unsigned int) startAddr);
   pRT->w_rt_asm_uram(buf);

   sprintf(buf, " inv@eoc ld@eoc tset=3 fset=3 stv fca_en lcc=0x000F0000 lgrps[A] lsegs[Y] lvmstart=%u", (unsigned int) startAddr);
   pRT->w_rt_asm_uram(buf);

   sprintf(buf, "  inv@eoc ld@eoc tset=3 fset=3 stv fca_en lcc=0xF lgrps[A] lsegs[X] lvmstart=%u", (unsigned int) startAddr);
   pRT->w_rt_asm_uram(buf);

   sprintf(buf, " inv@eoc ld@eoc tset=3 fset=3 stv fca_en lcc=0x700000000 lgrps[A] lsegs[Z] lvmstart=%u", (unsigned int) startAddr);
   pRT->w_rt_asm_uram(buf);

   sprintf(buf, " inv@eoc ld@eoc tset=3 fset=3 stv fca_en lce=0x000F0000 lgrps[A] lsegs[Y] lvmstart=%u", (unsigned int) startAddr);
   pRT->w_rt_asm_uram(buf);

   sprintf(buf, " inv@eoc ld@eoc tset=3 fset=3 stv fca_en lce=0xF lgrps[A] lsegs[X] lvmstart=%u", (unsigned int) startAddr);
   pRT->w_rt_asm_uram(buf);

   sprintf(buf, "  inv@eoc ld@eoc tset=3 fset=3 stv fca_en lce=0x700000000 lgrps[A] lsegs[Z] lvmstart=%u", (unsigned int) startAddr);
   pRT->w_rt_asm_uram(buf);

   // sprintf(buf, "9:  llc=7 lsegs=[0] ld@boc tset=3 fset=3 stv fca_en");
   sprintf(buf, "  inv@eoc ld@eoc llc=7 lsegs=[0] lc_rst[0] tset=3 fset=3 stv fca_en stv  lvmstart=%u", (unsigned int) startAddr);
   pRT->w_rt_asm_uram(buf);

   sprintf(buf, " inv@eoc ld@eoc llc=5 lsegs=[1] lc_rst[1] tset=3 fset=3 stv fca_en lvmstart=%u", (unsigned int) startAddr);
   pRT->w_rt_asm_uram(buf);

   startAddr = 0x0;
   sprintf(buf, "  inv@eoc ld@eoc tset=3 fset=3 lvm stv fca_en lcnt ecr  opcode=inc ");
   pRT->w_rt_asm_uram(buf);

   startAddr = 0xFFFFFFFF;
   sprintf(buf, " inv@eoc ld@eoc tset=1 fset=1 stv fca_en lvmstart=%u", (unsigned int) startAddr);
   pRT->w_rt_asm_uram(buf);

   // line 13
   int bra_addr = 13;
   sprintf(buf, "  inv@eoc ld@eoc tset=1 fset=1 stv fca_en dset_N=1 opcode=brac addr=%u if [!lc0] lvmstart=%u ", bra_addr,(unsigned int) startAddr);
   pRT->w_rt_asm_uram(buf);

   startAddr = 0x20000000;
   sprintf(buf, " inv@eoc ld@eoc tset=2 fset=2 main[A]=DHH alt[A]=DHH lvm stv fca_en lcnt ecr lvmstart=%u ", (unsigned int) startAddr);
   pRT->w_rt_asm_uram(buf);

   bra_addr = 15;
   sprintf(buf, "  inv@eoc ld@eoc tset=2 fset=2 main[A]=DHH alt[A]=DHH lvm stv fca_en lcnt ecr dset_M=1 lvmstart=%u opcode=brac addr=%u if [!lc1]", (unsigned int) startAddr, bra_addr) ;
   pRT->w_rt_asm_uram(buf);

   sprintf(buf, "  inv@eoc ld@eoc tset=2 fset=2 main[A]=DHH alt[A]=DHH lvm stv fca_en lcnt ecr lvmstart=%u ", (unsigned int) startAddr);
   pRT->w_rt_asm_uram(buf);

   sprintf(buf, "  inv@eoc ld@eoc tset=2 fset=2 main[A]=DHH alt[A]=DHH lvm stv fca_en lcnt ecr lvmstart=%u ", (unsigned int) startAddr);
   pRT->w_rt_asm_uram(buf);

   // line# 18
   bra_addr = 12;
   // was startAddr = 0xFFFFFFFF;
   sprintf(buf, " inv@eoc ld@eoc if [!eq] tset=1 fset=1 main[A]=HII alt[A]=HII lnk[A]=XY csegs[X,Y] lvm stv fca_en lcnt ecr opcode=brac addr=%u s0=A s1=Acmp lvmstart=%u ", bra_addr, (unsigned int)startAddr);
   pRT->w_rt_asm_uram(buf);

   startAddr = 0xFFFFFFFF;		// move one cycle later in wrong startAddr = 0xFFFFFFFF;
   sprintf(buf, "  inv@eoc ld@eoc tset=3 fset=3 stv fca_en lvmstart=%u ", startAddr);
   pRT->w_rt_asm_uram(buf);

   // line# 20
   startAddr = 0x15;		// was 0x7
   cycCount  = 0x1225;		// was 0x825
   sprintf(buf, " tset=0 fset=0 lvm fca_en lcnt ecr opcode=incc if [dram] lvmstart=%u lvmcount=%u", (unsigned int) startAddr, cycCount);//32_to_64_porting
   pRT->w_rt_asm_uram(buf);

   startAddr = 0x1B;		// was 0xD
   cycCount  = 0x1;
   sprintf(buf, " stop lvm fca_en lcnt ecr lvmstart=%u lvmcount=%u ", (unsigned int) startAddr, cycCount);//32_to_64_porting
   pRT->w_rt_asm_uram(buf);

   // when all lines are entered then a load statement is invoked and status is checked.
   // watch for error message outputs to the standard output terminal.
   unsigned int section = pDPIN96->convertPageToSection(pageData);
   int status = pRT->w_rt_asm_load(section, loadAddr);
   if (status == ERROR)  {
      sout << endl << "Error:  URAM assemble/load error," << __FILE__ << ", "
      << __LINE__ << endl << endl;
      LogMessage(1,sout);
   }

   // Set pattern starting location
   pRT->w_K2write(section, R_PG_URAM_ADD, loadAddr);

}

/*************************************************************************
*
* 	Function: setup_history_ram
*
*/

void CSCDcmApgConcurrent::setup_history_ram(U32 pageData, int brdOffset)
{
   const int  HISTORY_RAM_DEPTH = S_PG_HST_RAM_ALL;
   unsigned int section = pDPIN96->convertPageToSection(pageData);
   U64 arm_val[1] = {0xFFFFFFFF};

   // clear history RAM data.  The PG_HST_RAM_ALL register will write
   // to the full width of history RAM at a given address.
   for (int i=0; i<HISTORY_RAM_DEPTH; i++) {
      m_histCycCnt[i] = 0;
   }
   pRT->w_rt_hist_clear(section);

/*
#if defined(DEBUG_MODE)
   sout << " setup_history_ram " << endl;
   LogMessage(sout, keDCLOG_ALL);
#endif
*/

   // Disable all triggers, and arm on refresh counter (the least
   // likely to occur).
   pRT->w_rt_hist_set_arm_en( section, RT_HIST_ARM_REF, RT_HIST_ARM_REF);
   pRT->w_rt_hist_set_arm_val(section, RT_HIST_ARM_REF, arm_val);
   pRT->w_rt_hist_set_trig_en(section, RT_HIST_TRIG_ALL, 0);

   // Capture first 64 (actually, 63) cycles.
   pRT->w_K2write(section, R_PG_ARM_MOD,  1);
   pRT->w_K2write(section, R_PG_TRIG_MOD, 1);

   // Disable static stop on fail
   pRT->w_rt_pg_set_stop_on_fail(section, FALSE);

   // Log fails only.
   pRT->w_K2write(section, R_PG_HST_MOD_SOF, 1);

   // Log according to ignore URAM STV bit.
   pRT->w_K2write(section, R_PG_HST_MOD_STV, 1);

   // Store up to 63 records in history RAM (the max?).
   pRT->w_rt_hist_set_cyc_ctr(OMNI, 63);

   // set starting location for capture.
   pRT->w_K2write(section, R_PG_HST_ADD, 0);

   // Use glitch registers to store expect data, for all 4 edges.
   for (int i=0+(brdOffset*96); i<(n_board_chnl+(brdOffset*96)); i++)  {
      // The given section (omni) only contains 48 registers, but
      // if VP RAM is initialized properly, the other 48 iterations
      // of this loop will be ignored (i.e. write to NULL channels).
      pRT->w_rt_vp_set_vp(i);
      pRT->w_K2write(section, R_TG_HST_MOD, 0xF);
      pRT->w_rt_vp_set_vp(RT_VP_NULL);
   }
}

/*************************************************************************
*
* 	Function: 	setOmniLoopback
*
*/


void CSCDcmApgConcurrent::setOmniLoopback(RtTgErrLoop mode)
{
    CSCTesterMode  *tmode = CSCTesterMode::getInstance();
    if (tmode->getTesterMode() == csc::keSimulation || tmode->getTesterMode() == csc::keOffline)  {
        return;
    }
   // Set loopback mode.
   const int numChannels = cd_vplist.get()[0];
   RtTgErrLoop  *mask = new RtTgErrLoop[numChannels];

   for (int i=0; i<numChannels; i++)  {
      mask[i] = (RtTgErrLoop) mode;
   }

   // Open the Omni internal loopback, allow data to/from the PE.
   //RtTgErrLoop mask = (RtTgErrLoop) RT_TG_ERR_LOOP_DD_TO_COMP_LO_HI;
   // csc_rt::UINT my_vplist[2] = {1, RT_VP_SYS_CH};
   // pRT->w_rt_set_err_loop(my_vplist, &mask);
   pRT->w_rt_set_err_loop(cd_vplist.get(), mask);

   delete [] mask;
}



/*************************************************************************
*
* 	check dpin96 memdepth option (16/32)
*
*
*/

int
CSCDcmApgConcurrent::dpin96MemDepthCheck ( )
{

  int depth_indx = 0;          // return 16 for 16M / 32 for 32M

  if ( pDPIN96->getVMemDepth ( ) == CSCCardImpBase::VM_32M )  depth_indx = 32;
  if ( pDPIN96->getVMemDepth ( ) == CSCCardImpBase::VM_16M )  depth_indx = 16;

  return depth_indx;

}


/*************************************************************************
*
* 	check dpin96 fpgaREV (16/32)
*
*	Duane Ch. update on 7/8/2008:
*		concurency operation requires minimum VMC rev
*
*		+ Dpin96-16:	4.5.8
*		+ Dpin96-32:	5.2.24
*/

bool
CSCDcmApgConcurrent::fpgaRevCheck ( int memDepthIdx )
{
    if ( 0 == pDPIN96 ) return false;

    if ( CSCTesterMode::getInstance()->isTesterOffLine ( ) )  return true;

    csc::UINT32 rev, cp_rev;
    csc::UINT32 ver, cp_ver;
    csc::UINT32 build, cp_build;

    pDPIN96->getMCVersion ( 0, rev, ver, build );

   // sout <<"\n Current VMC FPGA Revision:  " << rev << "." << ver << "." << build << " \n" << endl;
   LogMessage(1,sout);

    string vmc ( "Vmc" );

    switch ( memDepthIdx ) {
      case 32:
         cp_rev   = 5;
	 cp_ver   = 2;
	 cp_build = 25;
	 break;
      case 16:
         cp_rev   = 4;
	 cp_ver   = 5;
	 cp_build = 11;
	 break;
      default:
         cp_rev   = 0;
	 cp_ver   = 0;
	 cp_build = 0;
         break;
    }


    CSCSFWVersion startOfVmcVersionWithMemCmds ( vmc, cp_rev, cp_ver, cp_build);
    CSCSFWVersion currentVmcVersion ( vmc, rev, ver, build );

    return (currentVmcVersion >= startOfVmcVersionWithMemCmds);

}



/*************************************************************************
*
* 	Function:	lvm_pattern_concur1
*
*	Description:
*		This function generate and load lvm pattern with intent to support
*		Apg-Lvm concurrency burst. During the burst Apg 1st generates Dut
*		address cycle then load data byte during data cycle then call Lvm
*		to perform concurrency operation where VMC starts capture any fail
*		vectors which hold Dut channel info together with the Apg logical
*		address.
*
*
*/

/* Begin loading lvm pattern  */

void CSCDcmApgConcurrent::lvm_pattern_concur1(		U32 		pageData,
      							int		start_addr,
      							U32 		count,
							bool 		load_dram 	)
{

   unsigned int j;

   const int mxcol0 = 10;
   const int mxcol1 = 7;
   const int mxcol2 = 11;
   const int mxcol3 = 4;
   const int mxcol4 = 4;
   const int mxcol5 = 4;
   const int mxcol6 = 3;

   const int rows = 32;
   const int cols = 7;

   const unsigned int wordsPerVector = NUM_WORDS_PER_VECT;
   // const unsigned int n_omni_chnl    = 48;
   //U32 total_vectors;

   mc_init(pageData);

   setVectorAddress(pageData, start_addr);

   //total_vectors = 27;


   if (load_dram == true)  {
      // v stands for vector
      U32 data[NUM_WORDS_PER_VECT];


      int rowIdx, colIdx;

      				// 0	1	2	3	4	5	6

      int indexArr [rows][cols] =  {
      				{ 0,	0,	6,	2,	3,	1,	0},    // row 0
		       	    	{ 0,	0,	0,	0,	0,	2,	1},    // row 1
      				{ 0,	0,	0,	0,	1,	3,	1},    // row 2
      				{ 1,	0,	0,	0,	2,	3,	1},    // row 3
      				{ 2,	4,	3,	0,	2,	3,	1},    // row 4
      				{ 2,	0,	4,	0,	2,	3,	1},    // row 5
      				{ 2,	3,	3,	0,	2,	3,	1},    // row 6
      				{ 3,	0,	0,	0,	2,	3,	1},    // row 7
      				{ 4,	6,	10,	3,	2,	3,	1},    // row 8
      				{ 4,	2,	8,	3,	2,	3,	1},    // row 9
      				{ 4,	0,	9,	3,	2,	3,	1},    // row 10
      				{ 4,	0,	7,	3,	2,	3,	1},    // row 11
      				{ 3,	0,	1,	0,	0,	2,	1},    // row 12
      				{ 3,	1,	2,	0,	0,	2,	1},    // row 13
      				{ 3,	0,	6,	0,	0,	1,	0},    // row 14
      				{ 3,	0,	0,	0,	0,	2,	1},    // row 15
      				{ 3,	0,	0,	0,	1,	3,	1},    // row 16
      				{ 6,	0,	0,	0,	2,	3,	1},    // row 17
				{ 7,	4,	3,	0,	2,	3,	1},    // row 18
      				{ 7,	0,	4,	0,	2,	3,	1},    // row 19
      				{ 7,	3,	3,	0,	2,	3,	1},    // row 20
      				{ 8,	0,	0,	0,	2,	3,	1},    // row 21
      				{ 9,	6,	10,	3,	2,	3,	1},    // row 22
      				{ 9,	5,	8,	3,	2,	3,	1},    // row 23
      				{ 9,	0,	9,	3,	2,	3,	1},    // row 24
      				{ 9,	0,	7,	3,	2,	3,	1},    // row 25
      				{ 8,	0,	1,	0,	0,	2,	1},    // row 26
				{ 8,	1,	2,	0,	0,	2,	1},    // row 27
				// added on 8/10/2008 hle to debug non_concurrent fail sequence
				{ 5,	0,	5,	0,	0,	0,	2},    // row 28
				{ 5,	0,	0,	0,	0,	0,	2},    // row 29
				{ 5,	0,	6,	0,	0,	0,	2},    // row 30
				{ 5,	0,	0,	0,	0,	0,	2}     // row 31

				};

      			   // 0		  1		2	  3		4

      U32 wrd0[mxcol0] = {  0x0       , 0x10000   , 0x1FFFF   , 0x20000   , 0x80020202,
      			    0x20000   , 0x30000   , 0x3FFFF   , 0x40000   , 0x80040202	};

      U32 wrd1[mxcol1] = {  0x0       , 0x1       , 0x3       , 0x8	      , 0x12	  ,
      			    0xD       , 0xFE						};

      U32 wrd2[mxcol2] = {  0x1       , 0x41      , 0x1F01    , 0x8101    , 0x9F01    ,
      			    0x40000001, 0x80000001, 0xFFFF0001, 0xFFFF0101, 0xFFFF0C01,
                            0xFFFF0421 							};

      U32 wrd3[mxcol3] = {  0x0       , 0x1       , 0x8000    , 0xFFFFFFFF		};

      U32 wrd4[mxcol4] = {  0x0       , 0x10001   , 0x30003   , 0x40004000		};

      U32 wrd5[mxcol5] = {  0x0       , 0x7FFF0000, 0xFFFF0000, 0xFFFFFFFF 		};

      U32 wrd6[mxcol6] = {  0xFFFF7FFF, 0xFFFFFFFF, 0x0     				};


      int tmpidx;

      for (rowIdx = 0; rowIdx < rows; rowIdx++)  {

          memcpy(data, test_pattern3_vmc, sizeof(data[0])*NUM_WORDS_PER_VECT);

       	  for (colIdx = 0; colIdx < cols; colIdx++) {

	    tmpidx = indexArr[rowIdx][colIdx];

	    switch (colIdx) {
	      case 0: data[0] = wrd0[tmpidx]; break;
	      case 1: data[1] = wrd1[tmpidx]; break;
	      case 2: data[2] = wrd2[tmpidx]; break;
	      case 3: data[3] = wrd3[tmpidx]; break;
	      case 4: data[4] = wrd4[tmpidx]; break;
	      case 5: data[5] = wrd5[tmpidx]; break;
	      case 6: data[6] = wrd6[tmpidx]; break;
	      default: break;
	    }

	    #if 0
	    sout << "row# " << rowIdx << " col# " << colIdx << endl ;
	    sout << "Data word # " << colIdx << "  "  << showbase << hex << setw(10) << data[colIdx] << endl;
	    LogMessage(1,sout);
	    #endif

	  }


	  // sout << "Lvm Vect Count: " << rowIdx << endl ;
	  // LogMessage(sout, keDCLOG_ALL);
          for (j=0; j<wordsPerVector; j++)  {
	   // sout << "Data word # " << j  << "     "  << showbase << hex << setw(10) << data[j] << endl;
	   // LogMessage(sout, keDCLOG_ALL);
            writeDramWord(pageData, (j%NUM_WORDS_PER_VECT), data[j]);
          }

      }
      flushVLCtoDram(pageData);

   }  	// end if

}


/***************************************************************************************
*
* 	Function:   dg_init(U32 pageData, int mem_length)
*
*	Description: This function initializes dg_ram 0 - 8 to zero
*
*
****************************************************************************************/

// dg_type: 0 = DG_M, 1= DG_N.
void CSCDcmApgConcurrent::dg_init(		U32 	pageData,
						int     size	        )
{
   // unsigned int section = pDPIN96->convertPageToSection(pageData);

   for (int idx = 0; idx < size; idx++) {
     pDPIN96->writePageDPIN96Reg(pageData, (A_PG_DG_RAM0_M + idx*4), 0x0);
     pDPIN96->writePageDPIN96Reg(pageData, (A_PG_DG_RAM1_M + idx*4), 0x0);
     pDPIN96->writePageDPIN96Reg(pageData, (A_PG_DG_RAM2_M + idx*4), 0x0);
     pDPIN96->writePageDPIN96Reg(pageData, (A_PG_DG_RAM3_M + idx*4), 0x0);
     pDPIN96->writePageDPIN96Reg(pageData, (A_PG_DG_RAM4_M + idx*4), 0x0);
     pDPIN96->writePageDPIN96Reg(pageData, (A_PG_DG_RAM5_M + idx*4), 0x0);
     pDPIN96->writePageDPIN96Reg(pageData, (A_PG_DG_RAM6_M + idx*4), 0x0);
     pDPIN96->writePageDPIN96Reg(pageData, (A_PG_DG_RAM7_M + idx*4), 0x0);
     pDPIN96->writePageDPIN96Reg(pageData, (A_PG_DG_RAM8_M + idx*4), 0x0);

     pDPIN96->writePageDPIN96Reg(pageData, (A_PG_DG_RAM0_N + idx*4), 0x0);
     pDPIN96->writePageDPIN96Reg(pageData, (A_PG_DG_RAM1_N + idx*4), 0x0);
     pDPIN96->writePageDPIN96Reg(pageData, (A_PG_DG_RAM2_N + idx*4), 0x0);
     pDPIN96->writePageDPIN96Reg(pageData, (A_PG_DG_RAM3_N + idx*4), 0x0);
     pDPIN96->writePageDPIN96Reg(pageData, (A_PG_DG_RAM4_N + idx*4), 0x0);
     pDPIN96->writePageDPIN96Reg(pageData, (A_PG_DG_RAM5_N + idx*4), 0x0);
     pDPIN96->writePageDPIN96Reg(pageData, (A_PG_DG_RAM6_N + idx*4), 0x0);
     pDPIN96->writePageDPIN96Reg(pageData, (A_PG_DG_RAM7_N + idx*4), 0x0);
     pDPIN96->writePageDPIN96Reg(pageData, (A_PG_DG_RAM8_N + idx*4), 0x0);
   }
}


/***************************************************************************************
*
* 	Function:   dg_Dword_setup(U32 pageData, int dg_type)
*
*	Description: This function fill dg word data to pointer array prior to loading
*	             them to DG-ram.
*
****************************************************************************************/

// dg_type: 0 = DG_M, 1= DG_N.
void CSCDcmApgConcurrent::dg_Dword_setup(		U32 	pageData,
							int     dg_type	         )
{
   // passing in pageData, start address, data words to be written to the specified address.

   // unsigned int section = pDPIN96->convertPageToSection(pageData);

   pDPIN96->writePageDPIN96Reg(pageData, (A_PG_DG_RAM4_M + 0*4), 0x81);
   pDPIN96->writePageDPIN96Reg(pageData, (A_PG_DG_RAM4_M + 1*4), 0x0);
   pDPIN96->writePageDPIN96Reg(pageData, (A_PG_DG_RAM4_N + 0*4), 0x0);
   pDPIN96->writePageDPIN96Reg(pageData, (A_PG_DG_RAM4_N + 1*4), 0x0);

}



/*************************************************************************
*
* 	Function:   setup_pg_dgram_Dword (U32 pageData, int dgType, U64 *pDwrd)
*
*	Description: This function write data to DGRAM6 setup ALU and Shift function
*
**/

void CSCDcmApgConcurrent::dg_ram6_setup(	U32 	pageData,
						int 	dg_type	         )
{
   // passing in pageData, start address, data words to be written to the specified address.
   int cnt = 2;
   U32 dw6_m[] = {0x43, 0x1A860};
   U32 dw6_n[] = {0x3 , 0x1A860};
   U32 tpDat(0);
   U32 reg_name(0);

   for (int idx = 0; idx < cnt; idx++) {

      if (dg_type == 0) {
         tpDat = dw6_m[idx];
	 reg_name = A_PG_DG_RAM6_M;
      }
      if (dg_type == 1) {
         tpDat = dw6_n[idx];
	 reg_name = A_PG_DG_RAM6_N;
      }

      // pDPIN96->writePageDPIN96Reg(pageData, A_PG_DG_RAM6_M, tpDat);
      pDPIN96->writePageDPIN96Reg(pageData, (reg_name + idx*4), tpDat);
   }
}


/*************************************************************************
*
* 	Function:   setup_pg_dg_set (U32 pageData, int dgType, U64 *pDwrd)
*
*	Description:
*	   This function sets up data generator data set (DG_SET). This dg_set
*	   is a combination of input mux setting to route apg input and control
*	   of Alu/shifter functions as well as dg_word storage on dg_ram memory
*	   for usage during a burst.
*
*/

/* Begin loading lvm pattern  */

void CSCDcmApgConcurrent::setup_pg_dg_set(		U32 		pageData,
      							int		start_addr,
      							U64 		count         )

{

   int mx_in_j_n_arr[] = {0x10, 0x11, 0x12, 0x13, 0x0, 0x1, 0x2, 0x3};
   int cnt = 36;
   int tpDat;

   // unsigned int section = pDPIN96->convertPageToSection(pageData);

   for(int idx = 0; idx < cnt; idx++) {
      if (idx < 8) {
         tpDat = mx_in_j_n_arr[idx] ;
      }
      else {
         tpDat = 0x28;
      }
      pDPIN96->writePageDPIN96Reg(pageData, (A_PG_DG_MX_IN_J_N + idx*4), tpDat);

   }

}



/*************************************************************************
*
* 	Function: enable_concur_counter(U32 pageData, U32 regVal)
*
*	Description:
*
*/

void CSCDcmApgConcurrent::enable_concur_counter(U32 pageData, U32 regVal)
{
   // the VMC_VGEN_CSR register is also get accessed inside prime_dram routine
   // so the placement of this routine in the setup is important, make sure no
   // side effect on either sides.

   // enable tagged counters (omni and vmc) and concurent counter
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_VGEN_CSR, 0xF500000);

}

/*************************************************************************
*
* 	Function: check_concur_counter()
*
*	Description:
*
*/

bool
CSCDcmApgConcurrent::check_concur_counter(	U32 pageData,
						U32 expTagOmniCnt,
						U32 expTagVmcCnt,
						U32 expConcurCnt,
						bool concur_check,
						int diagMsgEna      )
{

   bool test_result = TRUE;
   int status_bit_check = 0;
   U32 cnt0;
   U32 cnt1;
   U32 cnt2;
   U32 status;
   U32 errVal;



   pDPIN96->readPageDPIN96Reg( pageData, A_VMC_VGEN_TAGGED_COUNT_OMNI, cnt0 );
   pDPIN96->readPageDPIN96Reg( pageData, A_VMC_VGEN_TAGGED_COUNT_VMC , cnt1 );
   pDPIN96->readPageDPIN96Reg( pageData, A_VMC_VGEN_CONCURRENT_COUNT , cnt2 );
   pDPIN96->readPageDPIN96Reg( pageData, A_VMC_VGEN_CSR, status );
   pDPIN96->readPageDPIN96Reg( pageData, A_VMC_VGEN_CONCURRENT_ERR_VAL, errVal );

   if (diagMsgEna) {
      sout << endl << "Testing: VMC#" << ((pageData == dpin96::Page_MemCtrl_0)? "0":"1") << endl << endl;

      sout <<  " OMNI TAGGED COUNT =  "  <<  showbase << hex << setw(10) << cnt0 << endl;
      sout <<  " VMC  TAGGED COUNT =  "  <<  showbase << hex << setw(10) << cnt1 << endl;
      sout <<  " CONCURRENT COUNT  =  "  <<  showbase << hex << setw(10) << cnt2 << endl;

    #if 0

      sout <<  " CONCURRENT COUNT STATUS =  "  <<  (((status & 0x20000) >> 17)? "Set":"Reset") << endl;
      sout <<  " TAGGED COUNT STATUS     =  "  <<  (((status & 0x40000) >> 18)? "Set":"Reset") << endl;


      if (errVal) {
	 sout << endl << " Cause of unSync Concurrent State :"  <<  (((status & 0x80000) >> 19)? "VMC":"OMNI") << endl;
	 sout <<  " Concurrent Counter Last Sync :   "  << showbase
	 << hex << setw(10) << errVal << endl << endl;
      }
    #endif

      LogMessage(1,sout);
   }

   if ((((status & 0x20000) >> 17) | ((status & 0x40000) >> 18)) > 0) {status_bit_check = 1;}

   switch (concur_check) {
     case TRUE:
     	      (cnt0 == cnt1)?  : test_result = FALSE;
	      (cnt1 == cnt2)?  : test_result = FALSE;
	      (status_bit_check == 0)? : test_result = FALSE;
	      break;
     case FALSE:
     	      (cnt0 != cnt1)?  : test_result = FALSE;
	      (cnt1 != cnt2)?  : test_result = FALSE;
	      (status_bit_check == 1)? : test_result = FALSE;
	      break;
   }

   return test_result;
}


/*************************************************************************
*
* 	Function: 	check_pg_busy
*
*	Description:
*
*
*/

int CSCDcmApgConcurrent::check_pg_busy(unsigned int pageData, csc::UINT64 timeout)
{
   csc::UINT32  pgStatus;
   const unsigned int    PG_BUSY = 1;

   if ((n_board_chnl <= 48)  && (pageData == dpin96::Page_Omni_1))  {
      return(0);
   }

   // CSCTesterMode  *tmode = CSCTesterMode::getInstance();

   pgStatus = PG_BUSY;
   while ((pgStatus == PG_BUSY) && (timeout > 0))  {
      pDPIN96->readPageDPIN96Reg(pageData, A_PG_STAT, pgStatus);

      PhxUtils::DmdBus_waitMicroSecDly(DiagSupportLib::GetSlotNumber(), 1000);

      timeout--;
   }
   // sout << endl;

   if (timeout == 0)  {
      m_dlog->DLogFailMessage(DiagSupportLib::GetSlotNumber(), 0, 0, "","Warning:  timeout occurred in check_PG_busy()!");
      //cerr << "Warning:  timeout occurred in check_PG_busy()!" << endl;
      return (1);
   }

   return(0);
}


/*************************************************************************
*
* 	Function: setup_deep_capture
*
*	Description:
*	This function sets up Dcm  Cgen mode register on VMC Fpga and Input
*	filter mode register to capture Apg context data mode 3.
*
*/

void CSCDcmApgConcurrent::setup_deep_capture(	U32 	pageData,
						bool	captFailOnly,
      						U32 	startAdd,
						U32 	vecCnt  	)
{
   // CGEN reset
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_CGEN_CSR, 0x8000);

   // set Enhanced Filter Mode
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_CGEN_CSR, 0x00C0);

   // Set input filter mode: context mode 3, FC/DC range, always trigger/arm
   // Context3(48b) = { 1001, D-tag(1b), F-tag(1b), zero(10b), xyz_address(32b)
   pDPIN96->writePageDPIN96Reg(pageData, A_VMC_CGEN_INPUT_FILTER_CSR, 0x838A91);		// hle corrected 8/8/08

}

/*------------------------------------------------------------------------------
**
**   Function: generateScrambleMapMemoryData (int leftshiftOffset, int bitGroup, UINT32 *pData);
*/

void
CSCDcmApgConcurrent::createScramMapMemDat (int patNum, int offsetNum, int inWidth, U32 *pData)
{
    csc::UINT32 *pTemp   = pData;

    for (int i = 0; i < inWidth; i++)
    {
       switch (patNum) {
	    case 1:
		  *pTemp = offsetNum;
		  break;
	    case 2:
		  if (offsetNum == 32) {
		     *pTemp = offsetNum + i;
		  }
		  break;
	    case 3:
		  if (offsetNum == 16) {
		     *pTemp = offsetNum + i;
		  }
		  break;
	    default:
		  *pTemp = i;
		  break;
          }     // end switch
          pTemp++;
     }
}

/*------------------------------------------------------------------------------
**
**   Function: Function to set Apg_Data_Out_toChannelMap
*/

#if 0
void CSCDPIN96CardImp::loadAPGTopoOutputTGInputMux( csc::UINT32 vpIndx,
                                                    csc::UINT32 mux,
                                                    csc::UINT32 regValue )
{
    UINT32 addr       = A_TG_IN_MX_DAT_M;
    UINT32 destVpIndx = vpIndx;
    if( m_bMultiSite) {
      m_pVPM->writeVPMChanReg( vpIndx );
      destVpIndx = dpin96::OMNI_VPM_MULTISITE_OFFSET;
    }

    switch( mux ) {
    case CSCAPGCmnConstants::OutMuxTopoM:
        regValue = regValue & M_TG_IN_MX_DAT_M;
        addr     = A_TG_IN_MX_DAT_M;
        break;
    case CSCAPGCmnConstants::OutMuxTopoN:
        regValue = regValue & M_TG_IN_MX_DAT_N;
        addr     = A_TG_IN_MX_DAT_N;
        break;
    case CSCAPGCmnConstants::OutMuxTopoO:
        regValue = regValue & M_TG_IN_MX_DAT_O;
        addr     = A_TG_IN_MX_DAT_O;
        break;
    case CSCAPGCmnConstants::OutMuxTopoP:
        regValue = regValue & M_TG_IN_MX_DAT_P;
        addr     = A_TG_IN_MX_DAT_P;
        break;
    default:
        CSCErrorInvalidParam e("CSCDPIN96CardImp::loadAPGTopoOutputTGInputMux - invalid mux argument.");
        e.setFormattedMessage(e.getFormat(), "loadAPGTopoOutputTGInputMux::invalid mux argument.");
        THROW_FORMAT(e);
        break;
    }

    // set omni channel reg
    m_pRT->vp_set_vp( destVpIndx );
    writePageDPIN96Reg( dpin96::Page_Omni_All, addr, regValue );

    m_pRT->vp_set_vp(RT_VP_NULL);
}
-
#endif


/*------------------------------------------------------------------------------
**
**   Function: generateExpectTestData (int testMode, int vecCnt, UINT32 *pExpect);
*/

void
CSCDcmApgConcurrent::genExpTestData (U32 startAdd, U32 vecCnt, bool concur_test, U32 *pExpect)
{


   /*  	startAdd 	__ indicates where pattern begins
        vecCnt		__ total number of vectors execution.
	pExpect		__ pointer to expect data array
   */


   U32 *tmpExPt  = pExpect;

   // new variables
   U32 z_cntr, y_cntr, x_cntr;
   U32 z_cntSeq0[] = {0x7, 0x1, 0x0};
   U32 z_cntSeq1[] = {0x7, 0x1, 0x0, 0x7};

   int maxCnt;


   U32 wrd1 = 0;
   U32 wrd0 = 0x10001;

   int y_ena, x_ena;

   z_cntr = 0;
   y_cntr = 0;
   x_cntr = 0;
   y_ena  = 0;
   x_ena  = 0;

   if (concur_test) {
      maxCnt = 3;
   }
   else {
      maxCnt = 4;
   }

   for (U32 cnt = startAdd; cnt < startAdd + vecCnt;  cnt++) {

     // gerate two words to compare to data received from Dcm.
     // order of word to store into storage array will be lsb first then msb.
     // The pattern will be:
     //		++  1st bit group [2:0] (3 bits) has counting sequence { 7, 1, 0 }
     // 	++  2nd bit group [6:3] (4 bits) has counting sequence { incrementing when 1st bit group reaches min count }
     //		++  3rd bit group [19:16] (4 bits) has counting sequence { incrementing when 2nd bit group reach max count }


     for (int idx = 0; idx < maxCnt; idx++) {

	*tmpExPt = wrd0;
	tmpExPt++;

        if (concur_test) {
           z_cntr = z_cntSeq0[idx];
	}
	else {
	   z_cntr = z_cntSeq1[idx];
	}

	wrd1 = (x_cntr << 16) | (y_cntr << 3) | z_cntr;
	*tmpExPt = wrd1;
	tmpExPt++;


	if (concur_test) {
	  if (z_cntr == 0x0) { y_ena = 1;}
	  if ((y_cntr == 0xF) && (z_cntr == 0x0)) { x_ena = 1;}
	}
	else {
	  if (idx == maxCnt - 1) {
	    if (z_cntr == 0x7) { y_ena = 1;}
	    if ((y_cntr == 0xF) && (z_cntr == 0x7)) { x_ena = 1;}
	  }
	}

	/*
	sout << "Cnt# " << dec <<  cnt << showbase << hex << setw(10) <<"data 1: " << wrd1
             << "     data 0:  "       << showbase << hex << setw(10) <<  wrd0 << endl;
	LogMessage(sout, keDCLOG_PASS);
	*/
     }

     if (y_ena) {
        if (concur_test) {
          if ((y_cntr == 0xF) && (z_cntr == 0x0))  {
	     y_cntr = 0;
	  }
	  else {
	    y_cntr++;
	  }
	}
	else {
          if ((y_cntr == 0xF) && (z_cntr == 0x7))  {
	     y_cntr = 0;
	  }
	  else {
	    y_cntr++;
	  }
	}
	y_ena = 0;
     }

     if (x_ena) {
        if (concur_test) {
          if ((x_cntr == 0xF) && (z_cntr == 0x0) && (y_cntr == 0xF)) {
	    x_cntr = 0;
	  }
	  else {
	     x_cntr++;
	  }
	}
	else {
          if ((x_cntr == 0xF) && (z_cntr == 0x7) && (y_cntr == 0xF)) {
	    x_cntr = 0;
	  }
	  else {
	     x_cntr++;
	  }
	}

	x_ena = 0;
     }
   }
}


/*------------------------------------------------------------------------------
**
**   Function: compareTestResult (int vecCnt, csc::UINT32 *recvPtr, csc::UINT32 *expPtr);
*/

bool
CSCDcmApgConcurrent::compareTestResult(int vecCnt, UINT32 *recvPt, UINT32 *exPt)
{
     csc::UINT32 *tmpRecv = recvPt;
     csc::UINT32 *tmpExpt = exPt;
     csc::UINT32 tmpData1(0), tmpData2(0);

     bool testPassed = true;
     bool testResult = true;
     int  first_occ  = 0;

     // char *msg_str = new char[128];

     int  wordCnt    = 0;
     int  multiplier = 2;        	// for BITMAP each vector contains 2 data words

/*
     sout << "\nBITMAP TRANSFER TEST RESULT: "  << endl ;
     sout << "  Vec#"   <<  "\t\t Expected Data " << "\t\t RECEIVED DATA " << endl;
     sout << "      "   <<  "\t\t Word2 \t Word1      "  << "\t Word2\t Word1    \n" << endl;

     LogMessage(sout, keDCLOG_PASS);
*/

     for (int idx = 0; idx < vecCnt*2; idx++)
     {
        if (wordCnt <= multiplier - 1) {

	  if (wordCnt == 0)   // (!wordCnt)
	  {
	     tmpData1 = *tmpExpt;
	     tmpData2 = *tmpRecv;
	  }

          (*tmpExpt == *tmpRecv)?  : testPassed = false;
	}

	if (wordCnt == multiplier - 1)
	{
           /*
	   if (!first_occ) {
	      sout << "  "   <<  dec << setw(4) << idx/(multiplier) + 1 ;
	      sout << "\t"   <<  hex << setw(10)  << *tmpExpt << "  " << setw(10)  << tmpData1;
	      sout << "\t"   <<  hex << setw(10)  << *tmpRecv << "  " << setw(10)  << tmpData2;
           }
           */

	   if (*tmpExpt == *tmpRecv && tmpData1 == tmpData2) {

	   }
	   else
	   {
              /*
               if (!first_occ) {
	          sout << "\t ** FAIL **";
               }
              */
	       testPassed = false;
	   }
	   if (!first_occ && !testPassed) {
	      sout << "Received data mismatched begins at address: " << dec << setw(4) << idx/multiplier << endl;
	      LogMessage(1,sout);
	      // LogMessage(sout, (testPassed)? keDCLOG_PASS : keDCLOG_FAIL);
              first_occ++;
	   }
	   wordCnt = 0;

	   if (!testPassed) {
	      testResult = false;
	   }

//           ReportMsrmntResult((testPassed == true) ? keTR_PASSED : keTR_FAILED);
	       testPassed = true;
        }
        else
	{
           wordCnt++ ;
        }

	tmpRecv++;
	tmpExpt++;
     }

     return testResult;
}

/*************************************************************************
*
* 	Function: 	dcmDataTransferToHost
*
*	Description:
*
*
*/

bool
CSCDcmApgConcurrent::scramOutMap1(int m_slot,
						bool concur_test,
	    			 		U32 vecCnt,
						U32 startAdd )
{
   XferError 	trx_result;
   bool      	testPassed 	= true;
   bool     	cp_result 	= true;
   int      	mc_num 		= 0;
   int 		mcAll		= 2;
   //int      	vmc_Page;

   U32   	patStart;

   csc::UINT32 scalar  	= 4;
   csc::UINT32 wordSizeBlk   	= vecCnt * 3;  						// size in word
   csc::UINT32 byteSizeBlk    = wordSizeBlk * scalar;  				// size in byte
   csc::UINT32 *pData       	= new csc::UINT32[byteSizeBlk];
   csc::UINT32 *recvData    	= new csc::UINT32[byteSizeBlk];
   csc::UINT32 *stoPat       	= new csc::UINT32[byteSizeBlk];               	// to store DCM readback
   csc::UINT32 *pExpect     	= new csc::UINT32[byteSizeBlk];               	// to store Expect received data

   memset( pData,    0, byteSizeBlk * sizeof(csc::UINT32));
   memset( recvData, 0, byteSizeBlk * sizeof(csc::UINT32));
   memset( stoPat,   0, byteSizeBlk * sizeof(csc::UINT32));
   memset( pExpect,  0, byteSizeBlk * sizeof(csc::UINT32));

   int 	patNumber1;
   //int	patNumber2;
   int  scramStartIdx 	= 0;
   int 	scramEndIdx   	= 31;
   int 	testMode        = BITMAP;		// RAW_96BIT, DATA_SCRAMBLE,       BYPASS_SCRAM0 = 1<<4, BYPASS_SCRAM1 = 1<<5

   int 	cnt1             = 0;                 // used to generate offset in mapmem
   //int 	cnt2             = 0;

   const unsigned int	maxscramWidth  	= 64;
   CSC::Services::DCMScramblWdth scramInWidth = CSC::Services::DCM_SCRAMBL_64BIT;

   unsigned int 	group		= 32;

   int 			testNumber 	= 1;

   int			testPatIdx;			// 1 = walkingOne , 0 = walkingZero

   UINT32 		scramPENA1  	= 0xFFFFFFFF;


   UINT32      		tPatMode        = 1;	        // mode for expected testpat generation  1= walkingOne

   //UINT32		shift1		= 0;
   //UINT32		shift2		= 0;

   UINT32 		*scramMpData 	= new csc::UINT32[maxscramWidth + 1];
   UINT32 		*scramMpData2 	= new csc::UINT32[maxscramWidth + 1];

   // initialize memory block data
   memset( scramMpData,  0, (maxscramWidth+1)*sizeof(csc::UINT32));  		// scram1 input range [63:0]
   memset( scramMpData2, 0, (maxscramWidth+1)*sizeof(csc::UINT32));         	// scram2 input range [95:48]

   for (mc_num = 0; mc_num < mcAll; mc_num++) {

      if (mc_num == 0) {
       	//vmc_Page = 0x8;
	patStart = startAdd;

      } else
      if (mc_num == 1) {
        //vmc_Page = 0x9;
	patStart = startAdd;
      }

      for (int idx = 0; idx <  testNumber  /* vecCnt */; idx++)
      {

	 switch (idx) {
            case 0:
		    patNumber1  	= 0;
		    //patNumber2  	= patNumber1;
		    cnt1        	= 0;
		    //cnt2		= cnt1;
		    //shift1             	= cnt1;
		    //shift2             	= cnt2;
		    testPatIdx		= 1;
		    tPatMode        	= testPatIdx;
		    break;
            case 1:
		    patNumber1  	= 2;
		    //patNumber2 		= 3;
		    cnt1        	= 32;
		    //cnt2 		= 16;
		    //shift1             	= cnt1;
		    //shift2             	= cnt2;
		    tPatMode        	= 1;
		    break;
            default:
		    patNumber1  	= 0;
		    //patNumber2  	= patNumber1;
		    cnt1        	= 0;
		    //cnt2		= cnt1;
		    //shift1             	= cnt1;
		    //shift2             	= cnt2;
		    testPatIdx		= 1;
		    tPatMode        	= testPatIdx;
	            break;
	  }

	  m_pScramFunc->create_DCMpattern ( stoPat, tPatMode, vecCnt );

	  genExpTestData (startAdd, vecCnt, concur_test, pExpect);    			// new expect data gen function  hle 8/12/08

	  // reset scram state machine
	  m_pDCMScramble->DCM_Scram_Reset();

	  m_pDCMScramble->writeDCM_Scram_Mode_Width(scramInWidth);
/*
	  sout << "\n\nTESTING DCM Data Generation using Apg/Lvm burst on slot:" << dec << " slot: " << m_slot << " vmc# " << mc_num << endl;
	  sout << "\nTest pattern = Apg XYZ Address "  << "  _____________________________\n"  << endl;

	  LogMessage(sout, keDCLOG_PASS);
*/

	  // enable SCRAM0 , write SCRAM0 map memory,  read SCRAM0 map memory
	  m_pDCMScramble->writeDCM_SCRAM_PSB_ENABLE( scramPENA1 );
	  //m_pScramFunc->writeDCM_SCRAM_PSB_ENABLE2( scramPENA2 );                           // local function call

	  // create map data for writing to SCRAM1 & SCRAM2
	  // createScramMapMemDat (int patNum, int offsetNum, int InWidth, U32 *pData)
	  createScramMapMemDat (patNumber1, cnt1, group,  scramMpData);
	  m_pDCMScramble->writeDCMScrambleMemory( scramStartIdx, scramEndIdx, scramMpData);

	  // m_pScramFunc->generateScrambleMapMemoryData (patNumber2, cnt2, group,  scramMpData2);
	  // m_pScramFunc->writeDCMScrambleMemory2( scramStartIdx, scramEndIdx, scramMpData2);

	  // EXECUTE THE TRANSFER AND DISPLAY RECEIVED DATA ON HOST

	  trx_result = m_dp96DcmXfer->runDCMXfer( testMode | BYPASS_SCRAM0 | BYPASS_SCRAM1,
	  		patStart, vecCnt, recvData, mc_num, 0, CAPTURE_ALL, 0 );

	  // cp_result = m_pScramFunc->compareTestResult(vecCnt, recvData, pExpect);
	  // displayHostRecData ( testMode,startAdd, vecCnt, recvData  );

	  // cp_result = true;
          cp_result = compareTestResult(vecCnt/2, recvData, pExpect);         // hle 6/2/08  divided by 2 due to FC and increment pointer to align expect

	  if (trx_result || !cp_result) {
	     if (trx_result){
		sout <<"\n DCM Transfer vector has encountered an ERROR !!!: \n\n" << vecCnt << endl;
		LogMessage(1,sout);

	     }
             testPassed = false;
	  }
       }   //  end if cnt

   }     // mc_num

   delete [] scramMpData;
   delete [] scramMpData2;
   delete  [] pData;
   delete [] recvData;
   delete [] stoPat;
   delete [] pExpect;

   return testPassed;
}

/**************************************************************************************
*
* 	Function: 	apg_concur_burst_test
*
*	Description:
*		This function generates apg and lvm pattern that runs burst concurently
*               within the pattern and capture apg context info of failed vectors into
* 		Dcm block at the same time during its concurency operation.
*
*/


CSC::Diag::teDiagResult
CSCDcmApgConcurrent::apg_concur_burst_test	(	U32 	section,
							int 	brdOffset,
							U32 	startAdd,
							U32 	cycCnt,
							bool 	concurrent_test,
                            unsigned int testID,
                            const char* comment)    // was load_dram
{

   //csc::UINT32 omniPage;
   //csc::UINT32 mcPage;
   //csc::UINT32 ICpage;
   //csc::UINT32 omniSection;
   //csc::UINT32 mcSection;
   csc::UINT32 ICsection;

   const int mcAllPage      = dpin96::Page_MemCtrl_All;
   const int omniAllPage    = dpin96::Page_Omni_All;
   const int omniAllSection = OMNI;

   CSC::Diag::teDiagResult result = CSC::Diag::keCalDiagPass;
   csc::UINT32  numFail = 0;
   bool test_passed = TRUE;

   // tmp variable def
   int cols = 4;
   int data = 3;

   // Allow for a 'pad' vector between each walk bit vector.
   //int num_vectors = 144 * 2;

   int num_vectors ;

   if (cycCnt % 288) {
      num_vectors = (cycCnt + (cycCnt % 288)) + 32;              // extra 32 vectors make sure data log is alway fill up.
   }
   else {
      num_vectors = cycCnt + 32;
   }


   // m_DCInterface->spe_dlg_hdr(HDR2, "MCFPGA M,N,O bit walk test, Asic %d", section);
   int num_cycles_to_run = num_vectors - 1;

   int m_start_address = 0;
   static int pattern_start_address = m_start_address;


   setSlice(section - MCFPGA0);
   switch (section)  {
   case MCFPGA0:
   case OMNI0:
      //omniPage    = dpin96::Page_Omni_0;
      //omniSection = OMNI0;
      //mcPage      = dpin96::Page_MemCtrl_0;
      //mcSection   = section;
      //ICpage      = dpin96::Page_IC_0;
      ICsection   = IC0;
      break;
   case MCFPGA1:
   case OMNI1:
      //omniPage    = dpin96::Page_Omni_1;
      //omniSection = OMNI1;
      //mcPage      = dpin96::Page_MemCtrl_1;
      //mcSection   = section;
      //ICpage      = dpin96::Page_IC_0;
      ICsection   = IC0;
      break;
   default:
      cerr << "Unknown MC section selected in mc_bit_walk_test." << endl;
      break;
   }

   if (concurrent_test) {

      setOmniLoopback(RT_TG_ERR_LOOP_DD_TO_COMP_LO_HI);

      // Set SF fail loopback from IC to Omni.
      pRT->w_K2write(ICsection, R_IC_SF_BRD_LOOP_EN, 0);



      setup_EcrMux (omniAllPage, cols, data);			// setup ECR mux 	hle 7/29/08


      setup_uram_concur1 (omniAllPage, pattern_start_address, num_cycles_to_run+1,
      						   pattern_start_address+(num_vectors - 1));


      setup_history_ram(omniAllPage, brdOffset);

      // setup period
      double period = 100;

      cd_period = period*1e-9;
    //  setup_period_ram();

      set_period(0, cd_period);
      set_period(1, cd_period);
      set_period(2, cd_period);
      set_period(3, cd_period);


      // select all channel
      U32 vp[] = { 1, RT_VP_ALL_CH } ;

      U32 tgInmux_m = CSCAPGCmnConstants::OutMuxTopoM;
      U32 tgInmux_n = CSCAPGCmnConstants::OutMuxTopoN;
      U32 tgInmux_o = CSCAPGCmnConstants::OutMuxTopoO;
      U32 tgInmux_p = CSCAPGCmnConstants::OutMuxTopoP;
      // U32 regVal;
      U32 offsetVal = 16;
      U32 brd_offset; //  = iSlot*96;

      // cout << "The board offset value is:  " << get_brd_offset() << endl ;

      brd_offset = 96*get_brd_offset();          // insert on 8/29/2008

      // loadAPGTopoOutputTGInputMux( csc::UINT32 vpIndx, csc::UINT32 mux, csc::UINT32 regValue )

 //     if (iSlot) {
	 // map DG_out to virtual pin;  here the DG_type is defined by mux_type i.e.: DG_M output to mux_m and muxo and DG_N to mux_n and mux_p
	 for (U32 idx=0; idx <= 1; idx++) {
	   pDPIN96->loadAPGTopoOutputTGInputMux(brd_offset + idx, tgInmux_m, idx);
	   pDPIN96->loadAPGTopoOutputTGInputMux(brd_offset + idx, tgInmux_n, idx);
	   pDPIN96->loadAPGTopoOutputTGInputMux(brd_offset + idx, tgInmux_o, idx);
	   pDPIN96->loadAPGTopoOutputTGInputMux(brd_offset + idx, tgInmux_p, idx);

	   pDPIN96->loadAPGTopoOutputTGInputMux(brd_offset + idx+offsetVal, tgInmux_m, idx);
	   pDPIN96->loadAPGTopoOutputTGInputMux(brd_offset + idx+offsetVal, tgInmux_n, idx);
	   pDPIN96->loadAPGTopoOutputTGInputMux(brd_offset + idx+offsetVal, tgInmux_o, idx);
	   pDPIN96->loadAPGTopoOutputTGInputMux(brd_offset + idx+offsetVal, tgInmux_p, idx);
	 }

	 // map DG out to upper 48 pin group
	 U32 baseIdx = 48;
	 for (U32 idx = baseIdx; idx <= baseIdx + 1; idx++) {
	   pDPIN96->loadAPGTopoOutputTGInputMux(brd_offset + idx, tgInmux_m, idx-baseIdx);
	   pDPIN96->loadAPGTopoOutputTGInputMux(brd_offset + idx, tgInmux_n, idx-baseIdx);
	   pDPIN96->loadAPGTopoOutputTGInputMux(brd_offset + idx, tgInmux_o, idx-baseIdx);
	   pDPIN96->loadAPGTopoOutputTGInputMux(brd_offset + idx, tgInmux_p, idx-baseIdx);

	   pDPIN96->loadAPGTopoOutputTGInputMux(brd_offset + idx+offsetVal, tgInmux_m, idx-baseIdx);
	   pDPIN96->loadAPGTopoOutputTGInputMux(brd_offset + idx+offsetVal, tgInmux_n, idx-baseIdx);
	   pDPIN96->loadAPGTopoOutputTGInputMux(brd_offset + idx+offsetVal, tgInmux_o, idx-baseIdx);
	   pDPIN96->loadAPGTopoOutputTGInputMux(brd_offset + idx+offsetVal, tgInmux_p, idx-baseIdx);
	 }
 //     }
/*
      else {
	  // map DG_out to virtual pin;  here the DG_type is defined by mux_type i.e.: DG_M output to mux_m and muxo and DG_N to mux_n and mux_p
	 for (U32 idx=0; idx <= 1; idx++) {
	   pDPIN96->loadAPGTopoOutputTGInputMux(idx, tgInmux_m, idx);
	   pDPIN96->loadAPGTopoOutputTGInputMux(idx, tgInmux_n, idx);
	   pDPIN96->loadAPGTopoOutputTGInputMux(idx, tgInmux_o, idx);
	   pDPIN96->loadAPGTopoOutputTGInputMux(idx, tgInmux_p, idx);

	   pDPIN96->loadAPGTopoOutputTGInputMux(idx+offsetVal, tgInmux_m, idx);
	   pDPIN96->loadAPGTopoOutputTGInputMux(idx+offsetVal, tgInmux_n, idx);
	   pDPIN96->loadAPGTopoOutputTGInputMux(idx+offsetVal, tgInmux_o, idx);
	   pDPIN96->loadAPGTopoOutputTGInputMux(idx+offsetVal, tgInmux_p, idx);
	 }

	 // map DG out to upper 48 pin group
	 U32 baseIdx = 48;
	 for (U32 idx = baseIdx; idx <= baseIdx + 1; idx++) {
	   pDPIN96->loadAPGTopoOutputTGInputMux(idx, tgInmux_m, idx-baseIdx);
	   pDPIN96->loadAPGTopoOutputTGInputMux(idx, tgInmux_n, idx-baseIdx);
	   pDPIN96->loadAPGTopoOutputTGInputMux(idx, tgInmux_o, idx-baseIdx);
	   pDPIN96->loadAPGTopoOutputTGInputMux(idx, tgInmux_p, idx-baseIdx);

	   pDPIN96->loadAPGTopoOutputTGInputMux(idx+offsetVal, tgInmux_m, idx-baseIdx);
	   pDPIN96->loadAPGTopoOutputTGInputMux(idx+offsetVal, tgInmux_n, idx-baseIdx);
	   pDPIN96->loadAPGTopoOutputTGInputMux(idx+offsetVal, tgInmux_o, idx-baseIdx);
	   pDPIN96->loadAPGTopoOutputTGInputMux(idx+offsetVal, tgInmux_p, idx-baseIdx);
	 }
      } // slot 0
*/

      // setup fset

      // setup_fset(vp, 0, RT_FMT_LVM_HIZ, RT_FMT_DADDR_N_, DIS_EDGE, RT_FMT_ELVN_MLO);		// RT_FMT_DADDR_N_ this macro generates 0x10 in fset ram
      setup_fset(vp, 0, RT_FMT_LVM_HIZ,(RtTgFmt)(RT_FMT_DADDR_N_ +1), (RtTgFmt)RT_FMT_DIS_EDGE, RT_FMT_ELVN_MLO);  // replaced DIS_EDGE with RT_FMT_DIS_EDGE  hle 8/6/08
      setup_fset(vp, 1, RT_FMT_DDG_N  ,(RtTgFmt)RT_FMT_DIS_EDGE     , (RtTgFmt)RT_FMT_DIS_EDGE, (RtTgFmt)RT_FMT_DIS_EDGE);
      setup_fset(vp, 2, RT_FMT_DL     , RT_FMT_EDG_M                , (RtTgFmt)RT_FMT_DIS_EDGE, (RtTgFmt)RT_FMT_DIS_EDGE);
      setup_fset(vp, 3, RT_FMT_DL     ,(RtTgFmt)RT_FMT_DIS_EDGE     , (RtTgFmt)RT_FMT_DIS_EDGE, (RtTgFmt)RT_FMT_DIS_EDGE);


      // setup tset
      setup_tset(vp, 0, 0.0          , cd_period/5.0, 0.0, 3*cd_period/5.0);
      setup_tset(vp, 1, cd_period/4.0, 0.0          , 0.0, 0.0            );
      setup_tset(vp, 2, cd_period/4.0, cd_period/2.0, 0.0, 0.0            );
      setup_tset(vp, 3, cd_period/4.0, 0.0          , 0.0, 0.0            );


      // new lvm concur pattern loaded into both VMC 0 and 1	hle 7/22/2008
      lvm_pattern_concur1 (dpin96::Page_MemCtrl_0, pattern_start_address,
      				   num_vectors, TRUE );

      lvm_pattern_concur1 (dpin96::Page_MemCtrl_1, pattern_start_address,
      				   num_vectors, TRUE );

      // turned on setup_deep_capture  hle  7/28/08
      setup_deep_capture(mcAllPage, false, pattern_start_address, num_vectors);

      int size = 2;

      dg_init(omniAllPage,size);

      // set up dg_set
      dg_ram6_setup(omniAllPage,0); // setup dg_m
      dg_ram6_setup(omniAllPage,1); // setup dg_n
      dg_Dword_setup(dpin96::Page_Omni_0,0); // setup dg_n
      dg_Dword_setup(dpin96::Page_Omni_1,0); // setup dg_n

      // setup_pg_dg_set(dpin96::Page_Omni_0, pattern_start_address, num_vectors);
      setup_pg_dg_set(omniAllPage, pattern_start_address, num_vectors);

      // enable concurent cntr on VMC
      enable_concur_counter(dpin96::Page_MemCtrl_0, 0);
      enable_concur_counter(dpin96::Page_MemCtrl_1, 0);

   }
   else {

      setup_uram_concur2 (omniAllPage, pattern_start_address, num_cycles_to_run+1,
      						pattern_start_address+(num_vectors - 1));

      // turned on setup_deep_capture  hle  7/28/08
      pDPIN96->writePageDPIN96Reg(mcAllPage, A_VMC_CSC_PTR, 0x0);		// issue a hard reset to start capture from Dcn addr 0
      setup_deep_capture(mcAllPage, false, pattern_start_address, num_vectors);
   }

   data = 5;    // dummy line to set break point


   // transfer dram to sram (prime)
   prime_from_dram(dpin96::Page_MemCtrl_0, pattern_start_address, min(num_vectors, 2048));
   prime_from_dram(dpin96::Page_MemCtrl_1, pattern_start_address, min(num_vectors, 2048));

   // PG reset -- write to 1, then write back to zero.
   pRT->w_K2write(omniAllSection, R_OM_RST, 0x6);
   PhxUtils::DmdBus_waitMicroSecDly(DiagSupportLib::GetSlotNumber(), 1);
   pRT->w_K2write(omniAllSection, R_OM_RST, 0x0);

   // trigger pattern burst
   // pRT->w_K2write(omniAllSection, R_OM_PG_STRT, 0x1);
   pRT->w_rt_pg_start(omniAllSection, 0, (RT_RST_PG|RT_RST_FP), -1.0);

   // Wait for pattern run to finish before exiting the
   // program:  this is important if you want to capture
   // a complete signal scan in DSIM.
   numFail += check_pg_busy(dpin96::Page_Omni_0, num_cycles_to_run);
   if (n_board_chnl > 48)  {
      numFail += check_pg_busy(dpin96::Page_Omni_1, 10);
   }
   // Stop the omni pattern burst, and shut down the pipe to cache
   // on MCFPGA.
   pRT->w_K2write(omniAllSection, R_OM_PG_STOP, 0x1);

   // disable run mode
   pDPIN96->writePageDPIN96Reg(dpin96::Page_MemCtrl_0, A_VMC_VGEN_CSR, 0x0080);
   pDPIN96->writePageDPIN96Reg(dpin96::Page_MemCtrl_1, A_VMC_VGEN_CSR, 0x0080);

   CSCUtilImpl::DMD_wait(1.0e-06);

   U32 expCnt;

   expCnt = cycCnt;

   bool subtest_passed;
   subtest_passed = check_concur_counter(dpin96::Page_MemCtrl_0, expCnt, expCnt,expCnt, concurrent_test,1);
   test_passed = m_dlog->DLog(
       testID,
       comment,
       subtest_passed,
       TRUE,
       TRUE,
       U_INT,
       " Page MemCtrl 0",
       DiagSupportLib::GetSlotNumber(),
       TR_NO_INT);

   subtest_passed = check_concur_counter(dpin96::Page_MemCtrl_1, expCnt, expCnt,expCnt, concurrent_test,1);
   test_passed &= m_dlog->DLog(
       testID + 10,
       comment,
       subtest_passed,
       TRUE,
       TRUE,
       U_INT,
       " Page MemCtrl 1",
       DiagSupportLib::GetSlotNumber(),
       TR_NO_INT);
 /*
   // read history ram and compare important fields vs. expect data.
   // numFail += dumpHistoryRAM(dpin96::Page_Omni_0, brdOffset);
   if (n_board_chnl > 48)  {
      // numFail += dumpHistoryRAM(dpin96::Page_Omni_1, brdOffset);
   }
 */

   if ((!test_passed) || (numFail > 0))  {
      result = CSC::Diag::keCalDiagFail;
   }
   return(result);
}


/*************************************************************************
*
* 	Function: 	getBoardOffset
*
*/

int getBoardOffset(int slot){

   int brdOffset;

   if (slot != 0) {
     brdOffset = slot - 1;
   }
   else {
     brdOffset = 0;
   }

   return brdOffset;
}

/*************************************************************************
*
* 	Function: 	runPatburst
*
*/

bool CSCDcmApgConcurrent::runPatburst (){

    bool testPassed = true;

    U32 vecCnt ;

    int brdOffset;
    int vmc_Page0 = 0x8;
    int vmc_Page1 = 0x9;
    U32 startAdd	= 0;
    U32 cycCnt 	;
    bool concurrent_test;

    brdOffset = getBoardOffset(m_slot);

    // correct concurrent burst

    /*sout << endl << "Concurrent Test Execution: Sync Concurrency " << endl;
    LogMessage(1,sout);*/
    CheckState();

    cycCnt = 0x300;

    m_DcmDiagNew->vmcDcmFillMemoryAllOne( vmc_Page0, startAdd, cycCnt*2 );
    m_DcmDiagNew->vmcDcmFillMemoryAllOne( vmc_Page1, startAdd, cycCnt*2 );

    concurrent_test = true;
    if(apg_concur_burst_test(MCFPGA0, brdOffset, startAdd, cycCnt, concurrent_test, 0, "Sync Concurrency ") == CSC::Diag::keCalDiagFail){
        testPassed = false;
    }
    vecCnt = cycCnt;    	// changed cycCnt to 0x300 to accomodate data log of concurrent pattern#1  hle 8/8/08
    testPassed &= scramOutMap1(m_slot, TRUE, vecCnt, startAdd);

    // rerun with wrong concurent burst

    /*sout << endl << "Concurrent Test Execution: UnSync Concurrency " << endl;
    LogMessage(1,sout);*/

    CheckState();

    cycCnt = 0x300;

    m_DcmDiagNew->vmcDcmFillMemoryAllOne( vmc_Page0, startAdd, cycCnt*2 );
    m_DcmDiagNew->vmcDcmFillMemoryAllOne( vmc_Page1, startAdd, cycCnt*2 );

    concurrent_test = false;
    if(apg_concur_burst_test(MCFPGA0, brdOffset, startAdd, cycCnt, concurrent_test, 20, "UnSync Concurrency ") == CSC::Diag::keCalDiagFail){
        testPassed = false;
    }
    vecCnt = cycCnt;    	// changed cycCnt to 0x300 to accomodate data log of concurrent pattern#1  hle 8/8/08
    testPassed &= scramOutMap1(m_slot, FALSE, vecCnt, startAdd);

    // sout << endl << " CSCDcmApgConcurrent Test is running. "  << endl;
    // LogMessage(sout, keDCLOG_PASS);

    return testPassed;
}

/*************************************************************************
*
* 	Function: 	Test
*
*/

teDiagResult
CSCDcmApgConcurrent::Test ()
{

   bool testPassed = true;
   try {
	   initForAlltestRuns();
	   testPassed = runPatburst();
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
   /*m_dlog->DLog(0,
				"CSCDcmApgConcurrent Test",
				testPassed,
				true,
				true,
				U_INT,
				"",
				DiagSupportLib::GetSlotNumber(),
				TR_NO_INT);	   */

   return testPassed ? keCalDiagPass : keCalDiagFail;
}



/*************************************************************************
*
* 	Function: 	runTask()
*
*/


int CSCDcmApgConcurrent::runTask()
{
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
	const char* taskName = "Dcm Apg concurrent burst";
	m_dlog->DLogTestTitle(taskName);

	// TODO: this onliy visits the first slot. Need to iterate over all
	// user-selected slots.
	for (int i = 0; i < vSlot.size(); ++ i) {
		iSlot = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);

		try {
			Dpin96_init(iSlot, 0);   // gets a board handle for slot:mod and hook up the RT library
			resrc_init();
			if  (!fpgaRevCheck ( dpin96MemDepthCheck( ))) {
				m_dlog->DLogFailMessage(iSlot, 0, 0, taskName, "Current VMC FPGA Firmware does not support Concurrency Testing");
				return keTR_NONE;
			}
			result =  Test();
			ApgDiag_cleanup();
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


/*************************************************************************
*
* 	Function: registerTask()
*
*/

void CSCDcmApgConcurrent::registerTask()
{
    // Register("Dcm Apg concurrent burst",
          // keTSKTYPE_DIAGNOSTICS,
          // ((std::string(__FILE__) + std::string(__func__)).c_str()),
          // "REV000",
          // // description:
          // "Verify correctness of fail captured data in deep capture memory after an lvm burst");
    // DeclareTargetType(keInstrumentType_DPin96);
}




