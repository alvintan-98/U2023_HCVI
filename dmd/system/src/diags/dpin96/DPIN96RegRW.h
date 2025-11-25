#ifndef DPIN96RegRW_h_included
#define DPIN96RegRW_h_included

#include "CSCBasicTypes.h"
#include "dmd_addr.h"
#include "testerbus/hwaccess/RegisterBus.h"

bool readDPIN96Reg(LTXC::Core::RegisterBus & dmdBus, csc::UINT32 pageSel, csc::UINT32 addr, csc::UINT32 &data);
bool writeDPIN96Reg(LTXC::Core::RegisterBus & dmdBus, csc::UINT32 pageSel, csc::UINT32 addr, csc::UINT32 data);

#endif //#ifndef DPIN96RegRW_h_included
