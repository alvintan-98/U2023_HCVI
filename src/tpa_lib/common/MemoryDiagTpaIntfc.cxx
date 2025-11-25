/***************************************************************************

	Copyright (C) Trillium A Division of LTX 1988. All rights reserved.

	wrsysmemory.cxx

	Created: 3/20/00 -- based on rtts compiled version, customized for variable length
                            data transfers.

	History:


***************************************************************************/


#include "MemoryDiagTpaIntfc.hxx"
#include "fifo.h"
#include "statement_id.h"


#if defined(PHASE_EXEC_LIB)

#include "tpa.h"
#include <tpa_struct.h>


MemoryDiagTpaArgs::MemoryDiagTpaArgs() : 
                             PtrReg( FIRST_REG ),   WrMemReg( FIRST_REG ), 
                             RdMemReg( FIRST_REG ), Min( 0 ),       Max( 0 ), 
                             Sel( 0 ),              AllPin( 0 ),    IncrAddr( 0 ),
                             AddrIncr( 0 ),         WrMask( -1 ),   RdMask( -1 ),
                             WrPrBits( 0 ),         PtrPrBits( 0 ), WrMemInst( 0 ),
                             RdMemInst( 0 ),        PtrInst( 0 ),   modeFlags( NilMode ),
                             LoopCount( 1 ) {
  
#if defined (VX250) || defined (VX500)

    
    pageNumber = 99;
  
#endif
  
  useMode = MemDiag;
  }



MemoryDiagTpaIntfc::MemoryDiagTpaIntfc(tr_tpa_number Tpa) {tpa = Tpa; rcvPkt = 0;}



MemoryDiagTpaIntfc::~MemoryDiagTpaIntfc() {releaseRspMsg();}




// Set memory to value from min address to max address using register, reg.
// Note:  AddrIncr value is ignored in four cases and replaced by 1!  The cases are somewhat
//        complicated, see MemoryDiagInTPA.cxx.
// Only five memories are supported at time of writing: DPAIM0, DPAIM1, DPACM, IGINS, IGDAT.

void MemoryDiagTpaIntfc::set(int32 val, reg_names reg, int32 min, int32 max) {
MemoryRslts* rslts;

  tpa           = TPA_0;    
  mem.Sel       = 1;     mem.modeFlags  = WriteMemory; 
  mem.useMode   = MemoryDiagTpaArgs::MemDiag;
  mem.WrMemReg  = reg;   mem.Min        = min;         mem.Max       = max; 
  mem.IncrAddr  = FALSE; mem.AddrIncr   =  4;          mem.Pat[0]    = val;       
  mem.AllPin    = TRUE;  mem.WrMask     = -1;          mem.RdMask    = 0;          
  mem.PtrPrBits = 0;     mem.WrMemInst  =  0;          mem.RdMemInst = 0;
  mem.PtrInst   = 0;     mem.LoopCount  =  1;          mem.RdMemReg  = reg;     
  mem.WrPrBits  = 0;     
  
#if defined (VX250) || defined (VX500)

    
    mem.pageNumber =  0;
  
#endif
  
  switch (reg) {
    case DPAIM0 :
    case DPAIM1 : mem.PtrReg = DPASTR; break;
    case DPACM  :
                  #if 0 || defined (VX6)


                    mem.PtrReg = CPMPTR; break;

                  #endif

    case IGINS  :
    case IGDAT  : mem.PtrReg = IGSTART; break;

    default     : printf("Write to Clear Memory failed.  Wrong register names!!!"); return;
    }
  
  rpc(&rslts); releaseRspMsg();
  }


void MemoryDiagTpaIntfc::releaseRspMsg() 
                {if (rcvPkt) {remove_packet(tr_tpa[0].tpa_to_tc_fifo, rcvPkt); rcvPkt = 0;}}


int MemoryDiagTpaIntfc::rpc(MemoryRslts** rspMsg) {
int           selection = mem.Sel;
int           noPatterns;
int           curSize;
int32         trans_num;
Packet*       sndPkt;
int32*        p;
int32*        q;
int           i;
MemoryRslts*  r;

  noPatterns     = 0 <= selection && selection <= 32 || selection == 1024 ? selection : 0;

  curSize =  curSizeofMemStruct(noPatterns);

  sndPkt  = tr_allocate_packet(global_tc_to_tpa_fifo, MEMORYDIAGINTPA, curSize, 
                                                      &trans_num, tr_tpa[0].tpa_to_tc_fifo);

  p = (int32*) sndPkt->parameter_area; q = (int32*) &mem; curSize = curSize / 4;

  for (i = 0; i < curSize; i++) *p++ = *q++;

  tr_send_packet(global_tc_to_tpa_fifo, sndPkt);
  
  rcvPkt = tr_get_packet(tr_tpa[0].tpa_to_tc_fifo);

  r = (MemoryRslts*) rcvPkt->parameter_area; *rspMsg = r; return r->returned;
  }

#endif



#if defined(TPA)

int32 MemoryDiagInTPA_hndlr(void* reqMsg, fifo_ptr tpa_to_tc_fifo) {
Packet*      packet_ptr;
MemoryRslts* r;
int32        trans_num;

  packet_ptr = tr_allocate_packet(tpa_to_tc_fifo, MEMORYDIAGINTPA, 
                                                     sizeof(MemoryRslts), &trans_num, NULL);
  r = (MemoryRslts*) packet_ptr->parameter_area;

  r->returned = MemoryDiagInTPA(reqMsg, r);

  tr_send_packet(tpa_to_tc_fifo, packet_ptr); return 1;
  }

#endif


