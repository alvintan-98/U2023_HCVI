/**
 *  Copyright(C) Credence Systems Corporation 2004
 *  All rights reserved.
 *  
 *  dmdInterface - read/write functions interface to DMD RegisterBus.
 *
 *  @author Gary L. Schaps
 *  @version 29Jan04
 *
 *  **********************************************************************
 *   Revision History
 *
 *   Date       Revision	Author		Description
 *   --------------------------------------------------------------------
 *   1/29/04	0.1		gschaps		created	
 *
 *  **********************************************************************
 */
#include "dmdInterface.h"
#include "rt_common.h"

#include "DPIN96_BI.h"
#include "core/instrument_generic/generic/Instrument.h"         // LTXC::Core::Resource::Instrument
#include "core/instrument_generic/generic/InstrumentBusSM.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/ThreadInfo.h"                  // for Core::ThreadInfo

using namespace std;
using namespace LTXC;

/*
 * convert the rt library's notion of "section" to the five bit page
 * register's mapping of chip type and chip ID.
 */
unsigned int SetupPageSel(unsigned int section){

    unsigned int result = 0;

    switch (section) {
        case OMNI0:                     //  Omni Zero
	    break;
        case OMNI1:                     //  Omni One
	    result |= 0x1;
	    break;
	case MCFPGA0:                    //  VMEMC Zero
	    result |= 0x2<<2;
	    break;
	case MCFPGA1:                    //  VMEMC One
	    result |= 0x2<<2 | 0x1;
	    break;
	case IC0:                        //  IC Zero 
	    result |= 0x1<<2;
	    break;
	case OMNI:                       //  Omni ALL
	    result |= 0x3;
	    break;
	case MCFPGA:                     //  VMEMC ALL
	    result |= 0x2<<2 | 0x3;
	    break;
	case IC:                         //  IC ALL
	    result |= 0x1<<2 | 0x3;
	    break;
	case ASICS:                         //  ALL ASICS
	    result |= 0x7<<2 | 0x3;
	    break;
        // For BI, there is no need to write any value to the page register.
        // Thus we assign a dummy value 0x4<<2 (0x10) here for BI.
	case BI:  
	    result |= 0x4<<2;
	    break;
	default:
	    cout << "Error: invalid section: " << section << endl;
	    break;
    }

    return result;
}

/*
 * transform rt library's kread into a call to RegisterBus
 */
unsigned Cmd_Read(unsigned int section, unsigned int Addr, unsigned int* Data, char size,
    Core::InstrumentInfo const * instInfo)
{ 
      unsigned int pageSel = SetupPageSel(section);
      unsigned int readData = 0x0;
      if (instInfo){
          Core::RegisterBus & dmdBus(instInfo->getInstr().getBus().getRegisterBus("DmdBus"));
          // change each caller to use XDB register *.h file as they call the readDPIN96Reg directly
          // pageSel is not need with the new *.h file
          Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
          Core::Register &reg(hwc.getRegister());
          reg.setRegisterBus( dmdBus );
          reg.write(BI_PAGE, pageSel);
          readData = reg.read(Addr);
      }else{
          CSCErrorHardwareFailureException e;
          THROW(CSCErrorHardwareFailureException, "dmdInterface::Cmd_Read()");
      }
      // cout << "Cmd_Read(Section= " << section << " Addr=" << InpBuffer.memAddress << "  Data=" << OutpBuffer << endl;
      // outputbuffer contains read data

      switch (size) {
        case sizeof(unsigned char):
          * Data = * (unsigned char*) &readData;
          break;
        case sizeof(unsigned short):
          * Data = * (unsigned short *) &readData;
          break;
        case sizeof(unsigned int):
          * Data = * (unsigned int *) &readData;
          break;
        default:
          cout << "Invalid data size.." << endl;
   }
   return 1; // signature for read cmd
}


/*
 * transform rt library's Cmd_Write into a call to RegisterBus
 */
unsigned Cmd_Write(unsigned int section, unsigned int Addr, unsigned int Data, char size,
    Core::InstrumentInfo const * instInfo) {

      unsigned int pageSel = SetupPageSel(section);

      if (instInfo){
          Core::RegisterBus & dmdBus(instInfo->getInstr().getBus().getRegisterBus("DmdBus"));
          unsigned int writeData = 0x0;
          switch (size) {
            case sizeof(unsigned char):
              writeData = (unsigned char) Data; //temp value
              break;
            case sizeof(unsigned short):
              writeData = (unsigned short) Data; //temp value
              break;
            case sizeof(unsigned int):
              writeData = (unsigned int) Data; //temp value
              break;
            default:
              cout << "Invalid data size.." << endl;
          }
          // change each caller to use XDB register *.h file as they call the readDPIN96Reg directly
          // pageSel is not need with the new *.h file
          Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
          Core::Register &reg(hwc.getRegister());
          reg.setRegisterBus( dmdBus );
          reg.write(BI_PAGE, pageSel);
          reg.write(Addr, writeData);
      }else{
          CSCErrorHardwareFailureException e;
          THROW(CSCErrorHardwareFailureException, "dmdInterface::Cmd_Write()");
      }
      return 0; // signature for write cmd
}

/*
 * transform rt library's K2burstwrite into a call to RegisterBus
 */
unsigned Cmd_BurstWrite(unsigned int section, unsigned int Addr, unsigned int nElements, unsigned int *Data, Core::InstrumentInfo const * instInfo) {

    unsigned int pageSel = SetupPageSel(section);
    if (instInfo){
        Core::RegisterBus & dmdBus(instInfo->getInstr().getBus().getRegisterBus("DmdBus"));
        // change each caller to use XDB register *.h file as they call the readDPIN96Reg directly
        // pageSel is not need with the new *.h file
        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::Register &reg(hwc.getRegister());
        reg.setRegisterBus( dmdBus );
        reg.write(BI_PAGE, pageSel);
        Cosmos::ArrayOfInt data((int*) Data, nElements, false);
        //reg.postMemBlkWrite(Addr, data);
        for(int i(0); i < data.size(); ++i)
            reg.write(Addr + i*4, data[i]);
    }else{
        CSCErrorHardwareFailureException e;
        THROW(CSCErrorHardwareFailureException, "dmdInterface::Cmd_BurstRead()");
    }
    return 0; // signature for write cmd
}
// 32_to_64_porting
/*
 * transform rt library's K2burstread into a call to RegisterBus
 */
unsigned Cmd_BurstRead(unsigned int  section, unsigned int  Addr, unsigned int  nElements, unsigned int * pData, Core::InstrumentInfo const * instInfo) {

    unsigned int pageSel = SetupPageSel(section);
    if (instInfo){
        Core::RegisterBus & dmdBus(instInfo->getInstr().getBus().getRegisterBus("DmdBus"));
        // change each caller to use XDB register *.h file as they call the readDPIN96Reg directly
        // pageSel is not need with the new *.h file
        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::Register &reg(hwc.getRegister());
        reg.setRegisterBus( dmdBus );
        reg.write(BI_PAGE, pageSel);
        Cosmos::ArrayOfInt data((int*) pData, nElements, false);
        //reg.postMemBlkRead(Addr, data);
        for(int i(0); i < data.size(); ++i)
            data[i] = reg.read(Addr + i*4);
    }else{
        CSCErrorHardwareFailureException e;
        THROW(CSCErrorHardwareFailureException, "dmdInterface::Cmd_BurstRead()");
    }
    return 1; // signature for read cmd
}

// 32_to_64_porting
/*
 * transform rt library's KmodifyWrite into a call to RegisterBus()
 */
unsigned Cmd_RMWrite(unsigned int section, unsigned int Addr, unsigned int mask, unsigned int* pData, Core::InstrumentInfo const * instInfo)
{ 
    char size = sizeof(*pData);
    unsigned int pageSel = SetupPageSel(section);
    if (instInfo){
        Core::RegisterBus & dmdBus(instInfo->getInstr().getBus().getRegisterBus("DmdBus"));

        unsigned int writeData = 0x0;
        switch (size) {
            case sizeof(unsigned char):
              writeData = (unsigned char) *pData; //temp value
              break;
            case sizeof(unsigned short):
              writeData = (unsigned short) *pData; //temp value
              break;
            case sizeof(unsigned int):
              writeData = (unsigned int) *pData; //temp value
              break;
            default:
              cout<< "Invalid data size.." << endl;
        }
        // change each caller to use XDB register *.h file as they call the readDPIN96Reg directly
        // pageSel is not need with the new *.h file
        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::Register &reg(hwc.getRegister());
        reg.setRegisterBus( dmdBus );
        reg.write(BI_PAGE, pageSel);
        unsigned int tempRead = reg.read(Addr);
        tempRead &= ~mask;
        tempRead |= (writeData & mask);
        reg.write(Addr, tempRead);
    }else{
        CSCErrorHardwareFailureException e;
        THROW(CSCErrorHardwareFailureException, "dmdInterface::Cmd_RMWrite()");
    }
      return 0; // signature for write cmd
}

