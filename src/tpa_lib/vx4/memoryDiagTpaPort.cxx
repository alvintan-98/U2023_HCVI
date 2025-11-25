/***************************************************************************

	Copyright (C) Trillium A Division of LTX 1988. All rights reserved.

	wrsysmemory.cxx

	Created: 3/20/00 -- based on rtts compiled version, customized for variable length
                            data transfers.

	History:


***************************************************************************/


#include "memoryDiagTpaPort.hxx"
#include "fifo.h"
#include "statement_id.h"


#if defined(PHASE_EXEC_LIB)

#include "tpa.h"
#include <tpa_struct.h>


MemoryDiagArgsTpa::MemoryDiagArgsTpa() :
                              Sel(0),                       uniqueValue(0),
                              firstVectorAddress(0),        endVectorAddress(0), 
                              noVectPerWord(1),             majorCarrySpan(32),
                              addressRegister(FIRST_REG),   addressRegProtectBits(0),
                              dataRegister(FIRST_REG),      writeProtectBits(0),
                              mask(-1),                     LoopCount(1) {

  bits.write = TRUE; bits.useMode = MemDiag; bits.allPin = 0; bits.fullTest = FALSE;

  bits.pin = 0; bits.autoIncrement = FALSE; bits.simulateErrors  = FALSE;

  noDataElements = 0;
  }


MemoryDiagTpaPort::~MemoryDiagTpaPort() {releaseRspMsg();}




// Set memory to value from min address to max address using register, reg.
// Note:  noVectPerWord value is ignored in four cases and replaced by 1!  The cases are 
//        somewhat complicated, see MemoryDiagInTPA.cxx.
// Only five memories are supported at time of writing: DPAIM0, DPAIM1, DPACM, IGINS, IGDAT.

void MemoryDiagTpaPort::set(int32 val, reg_names reg, int32 firstWordAddr, 
                                                                        int32 endWordAddr) {
MemoryRslts* rslts;

  mem.Sel          = 1;      mem.bits.write  = TRUE;   mem.bits.allPin = TRUE;      
  mem.dataRegister = reg;    mem.Pat[0]      = val;
  
  switch (reg) {
    case DPAIM0 :
    case DPAIM1 : mem.addressRegister = DPASTR;  mem.noVectPerWord    = 4; break;

    case DPACM  : mem.addressRegister = CPMPTR;  mem.noVectPerWord    = 1; break;

    case IGINS  :
    case IGDAT  : mem.addressRegister = IGSTART; mem.noVectPerWord    = 1; break;

    default     : printf("Write to Clear Memory failed.  Wrong register names!!!"); return;
    }
  
  mem.firstVectorAddress = firstWordAddr * mem.noVectPerWord;   
  mem.endVectorAddress   = endWordAddr   * mem.noVectPerWord; 

  rpc(&rslts); releaseRspMsg();
  }


void MemoryDiagTpaPort::releaseRspMsg() 
                {if (rcvPkt) {remove_packet(tr_tpa[0].tpa_to_tc_fifo, rcvPkt); rcvPkt = 0;}}




int MemoryDiagTpaPort::rpc(MemoryRslts** rspMsg) {
int           selection = mem.Sel;
int           curSize;
int32         trans_num;
Packet*       sndPkt;
int32*        p;
int32*        q;
int           i;
MemoryRslts*  r;

  curSize =  curSizeofMemStruct(mem.noDataElements);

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

