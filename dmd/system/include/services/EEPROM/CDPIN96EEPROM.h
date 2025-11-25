#pragma once
#ifndef _DPIN96EEPROM_H__
#define _DPIN96EEPROM_H__

//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CDPIN96EEPROM.h $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2004 Credence Systems Corporation
//
// Version: 1.0
// 
// Date:	
// Author: 
//
// Description: 
//             
//
// 05/11/04 BW: Created.
// xx/xx/xx BW: 
//
// ==========================================================
    

#include "CSCBasicTypes.h"
#include "CSCTesterMode.h"
#include "testerbus/instrument/InstrumentInfo.h"
#include "testerbus/hwaccess/RegisterBus.h"

const unsigned int MAX_EEPROM_FIFO_SIZE = 256;

const unsigned EEPROM_START_ADDR = 0x3D0000;    /* 6.6 Mbytes */
const unsigned EEPROM_END_ADDR = 0x400000;    /* 8 Mbytes */
const unsigned NVM_BIG_BLOCK=0x8000;
const unsigned NVM_CAL_SIZE=(EEPROM_END_ADDR-EEPROM_START_ADDR);
const unsigned EEPROM_START_MIRROR_ADDR=(EEPROM_START_ADDR-NVM_CAL_SIZE);


class CSCDPIN96EEPROM  {

// The following EEPROM library functions are needed.
// I have not included slot in the argument lists,
// because I presume these will be member functions of
// a slot-based class.

public:

   // device size / capacity, measured in 16-bit words
   static const csc::UINT32   knEEPROMSize   = 0x3FFFFF;
   // Start addr of scratch pad area.
   static const csc::UINT32   knScratchAddr  = 0x0;
   // Start addr of firmware area.
   static const csc::UINT32   knFirmwareAddr = 0x10000;
   // Start addr of cal data area.
   // Moved -- BW, 2006-02-10.  This may affect behavior of MultiSetCtrl.cpp
   static const csc::UINT32   knCalDataAddr  = EEPROM_START_ADDR ;
   // For further details on EEPROM data layout, see
   // the data definition spreadsheet.



public:
    // Default Xtor -- no implementation provided
   CSCDPIN96EEPROM();
    // preferred xtor
   CSCDPIN96EEPROM(csc::UINT32 slot);
    // virtual dtor
   ~CSCDPIN96EEPROM();

    // accessor function for private member data
  //id setDpin96Card(CSCDPIN96CardImp* dpin96card)  {m_dpin96card = dpin96card;};
    // accessor function for private member data

    // write to bit D2 of IC_PE_CNT
   void resetEEPROM();

    // From software point of view, there are 3 possible EEPROM states.
   enum EEPROMState { readState, writeState, preResetState, unknownState };
    // reads IC_PE_CNT bits 12..8 and maps these values to 1 of 3 possible
    // states.
   EEPROMState readEEPROMState();

    // set/get IC_EE_ADDR (start address for write operations)
   void setEEPROMaddress(csc::UINT32 address);
    

    // read the EEPROM data.  Acesses IC_EE_RD_DATA.
   csc::UINT16 readEEPROMData(csc::UINT32 address);

    // read IC_EE_SEC_SZ
   csc::UINT32 getEEPROMSectorSize();

   // return size, measured in 16-bit words
   csc::UINT32 getEEPROMSize()  {return(knEEPROMSize);}
   csc::UINT32 getScratchAddr()  {return(knScratchAddr);}
   csc::UINT32 getFirmwareAddr()  {return(knFirmwareAddr);}
   csc::UINT32 getCalDataAddr()  {return(knCalDataAddr);}
   csc::UINT32 getCalDataSize()  {return(knEEPROMSize - knCalDataAddr);}


    // maps bits D1..0 of IC_PE_CNT
   enum EEPROMMode { writeMode, readMode };
    // controls bits D1..0 of IC_PE_CNT
   EEPROMMode setEEPROMmode(EEPROMMode m);

    // Returns a bit-field from IC_PE_CNT indicating possible error conditions.
    // Will optionally clear the status bits after reading.
   csc::UINT32 getEEPROMErrorStatus(bool clearStatus = false);

    // Reads bits D31..23 of IC_PE_CNT.  A count of 511 indicates the FIFO
    // is completely full.
   csc::UINT32 getEEPROMfIFOCount();

    // Here's some possible additional functions.


    // Writes an entire sector of EEPROM data.  Address value is
    // adjusted as described above.
   int writeEEPROMSector(csc::UINT32 address,
         csc::UINT32 count, csc::UINT16 *data);

    // Writes an block of EEPROM data of arbitrary size, at
    // a user-specified address.  Returns the number of words
    // actually written.
    // The "data" area must be allocated by the caller.
   int writeEEPROMBlock(csc::UINT32 address,
         csc::UINT32 count, csc::UINT16 *data);


    // Reads an block of EEPROM data of specified size, at
    // a user-specified address.  Returns the number of bytes
    // actually read.
    // The "data" area must be allocated by the caller.
   int readEEPROMBlock(csc::UINT32 address,
         csc::UINT32 count, csc::UINT16 *data);


protected:
    // These functions are for internal use only.
    // Clients / other classes should query CSCTesterMode directly.
    // accessor function for private member data.
   void setTesterMode(csc::teOnlineMode  mode)  {m_testerMode = mode;};
    // accessor function for private member data.
   csc::teOnlineMode  getTesterMode()  {return m_testerMode;};

private:
  // this device pointer is used to access the hardware
  LTXC::Core::InstrumentInfo const * m_pInstInfo;
  LTXC::Core::RegisterBus & m_dmdBus;

  csc::teOnlineMode  m_testerMode;

  // some helper functions
  // reading a dpin96 register
  bool readDPIN96Reg(csc::UINT32 pageSelect,
                csc::UINT32 addr,
                csc::UINT32 &data);
  
  // writing a dpin96 register
  bool writeDPIN96Reg(csc::UINT32 pageSelect,
                 csc::UINT32 addr,
                 csc::UINT32 data);

  csc::UINT32 getBIInstBuffDepth();

  //waiting for DPIN96 BI FIFO to empty
  bool hardwareBusy(csc::UINT32 whichBusyBit);

};

#endif  // _DPIN96EEPROM_H__
