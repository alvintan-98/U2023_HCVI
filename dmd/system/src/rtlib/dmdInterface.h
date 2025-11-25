#ifndef DMD_INTERFACE_H
#define DMD_INTERFACE_H

#include <ostream>
#include "CSCGenericException.h"
#include "core/testerbus/instrument/InstrumentInfo.h"

// 32_to_64_porting
/*
 *  transform rt library's section to page register format
 */
unsigned SetupPageSel(unsigned int section);

/*
 *  transform rt library's kread into a RegisterBus call
 */
unsigned Cmd_Read(unsigned int section, unsigned int Addr, unsigned int* Data, char size, LTXC::Core::InstrumentInfo const * instInfo);
/*
 *  transform rt library's kwrite into a RegisterBus call
 */
unsigned Cmd_Write(unsigned int section, unsigned int Addr, unsigned int Data, char size, LTXC::Core::InstrumentInfo const * instInfo);

/*
 *  transform rt library's k2burstread into a RegisterBus() call
 */
unsigned Cmd_BurstRead(unsigned int section, unsigned int Addr, unsigned int nElements, unsigned int* pData, LTXC::Core::InstrumentInfo const * instInfo);

/*
 *  transform rt library's k2burstwrite into a RegisterBus call
 */
unsigned Cmd_BurstWrite(unsigned int section, unsigned int Addr, unsigned int nElements, unsigned int* pData, LTXC::Core::InstrumentInfo const * instInfo);

/*
 *  transform rt library's k2readmodifywrite into a RegisterBus call
 */
unsigned Cmd_RMWrite(unsigned int section, unsigned int offset, unsigned int mask, unsigned int* data, LTXC::Core::InstrumentInfo const * instInfo);

#endif
