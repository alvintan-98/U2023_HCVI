/***************************************************************************

	Copyright (C) Trillium A Division of LTX 1988. All rights reserved.

	wrsysmemory.cxx

	Created: 3/20/00 -- based on rtts compiled version, customized for variable length
                            data transfers.

	History:


***************************************************************************/


#include "memDiagTpaPort.hxx"


#if defined(PHASE_EXEC_LIB)

#include "tpa.h"


memDiagArgsTpa::memDiagArgsTpa() :
                              Sel(0),                       uniqueValue(0),
                              firstVectorAddress(0),        endVectorAddress(0), 
                              noVectPerWord(1),             majorCarrySpan(32),
                              addressRegister(FIRST_REG),   addressRegProtectBits(0),
                              dataRegister(FIRST_REG),      writeProtectBits(0),
                              mask(-1),                     LoopCount(1) {

  bits.write = TRUE; bits.useMode = MemDiag; bits.allPin = 0; bits.fullTest = FALSE;

  bits.pin = 0; bits.autoIncrement = FALSE; bits.simulateErrors  = FALSE;

  noDataElements = 0;
  BdName=""; // initialize BdName to something
  }


memDiagTpaPort::~memDiagTpaPort() {releaseRspMsg();}




// Set memory to value from min address to max address using register, reg.
// Note:  noVectPerWord value is ignored in four cases and replaced by 1!  The cases are 
//        somewhat complicated, see memDiagInTPA.cxx.
// Only five memories are supported at time of writing: DPAIM0, DPAIM1, DPACM, IGINS, IGDAT.

void memDiagTpaPort::set(int32 val, reg_names reg, int32 firstWordAddr, 
                                                                        int32 endWordAddr) {
//MemoryRslts* rslts;
MemoryRslts  res;
MemoryRslts* rslts = &res;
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


void memDiagTpaPort::releaseRspMsg() 
                {if (rcvPkt) {remove_packet(tr_tpa[0].tpa_to_tc_fifo, rcvPkt); rcvPkt = 0;}}


extern int32 memDiagInTPA(void* SndMsg, void* RspMsg);

int memDiagTpaPort::rpc(MemoryRslts** rspMsg) {
  return memDiagInTPA((void*) &mem, (void*) *rspMsg);
}

#endif



#if defined(TPA)
#endif

