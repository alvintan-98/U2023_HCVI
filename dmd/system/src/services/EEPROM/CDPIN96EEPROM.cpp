/**********************************************************************
 * Module  :  CDPIN96EEPROM.cpp                                              
 *                                                                    
 * Author  :  Ben White
 *            Copyright 2004, Credence Systems Corporation  
 * Modifier:  Hanna cai Oct, 2005          
 *                                                                    
 * Purpose : DPIN96 EEPROM utilities - implementation file
 *                                                                    
 * Notes   :
 *
 **********************************************************************/

#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "CDPIN96EEPROM.h"
#include "CSCGenericException.h"

#include "assert.h"
#include "dmd_addr.h"
#include "iomanip"

#include "CSCMessageDriverInterface.h"
#include "CDPIN96RegDef.h"
#include "UtilImpl.h"
#include <string>

#include "DPIN96_BI.h"
#include "instrument_generic/generic/Instrument.h"       // LTXC::Core::Resource::Instrument
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"       // for Core::ThreadInfo

#if 1
#include "CSCTracer.h"
#include <cstdio>
#include <stdexcept>
CSCTracer trace_EEPROM("trace_EEPROM");
#endif

using namespace std;
using namespace csc;
using namespace LTXC;

// Preferred xtor
//##ModelId=40A16D9A01A0
CSCDPIN96EEPROM::CSCDPIN96EEPROM(csc::UINT32 slot) :
   m_pInstInfo(CSCMessageDriverInterface::getInstance()->getInstInfoObj(slot)),
   m_dmdBus(m_pInstInfo->getInstr().getBus().getRegisterBus("DmdBus"))
{
   CSCTesterMode  *tmode = CSCTesterMode::getInstance();

   setTesterMode(tmode->getTesterMode());
   // SPR 146228:  The IC machine behaves badly if EEPROM read or write is
   // attempted before resetting the state machine.  This reset assures that
   // any clients that instantiate a CSCDPIN96EEPROM obj also reset the state
   // machine.
   resetEEPROM();
}

// virtual dtor
//##ModelId=40A16D9A01AB
CSCDPIN96EEPROM::~CSCDPIN96EEPROM()
{
}

// write to bit D2 of IC_PE_CNT
//##ModelId=40A16D9A01BE
void CSCDPIN96EEPROM::resetEEPROM()
{
   if (getTesterMode() == csc::keOffline)  {
      return;
   }

   // Wait for DPIN96 BI FIFO to empty.
   //getDpin96Card()->hardware_Busy(dpin96::HardwareBusy_All);
   hardwareBusy(dpin96::HardwareBusy_All);
   
   // Usleep values below 20 are unreliable.
	 Cosmos::MicroSecDelay::wait(20);
   //getDpin96Card()->writeDPIN96Reg(dpin96::Page_IC_0, A_IC_PE_CNT, (1 << 2));
   //reset ic
   writeDPIN96Reg(dpin96::Page_IC_0, A_IC_RST, 0x20 );
	 Cosmos::MicroSecDelay::wait(20);
   writeDPIN96Reg(dpin96::Page_IC_0, A_IC_PE_CNT, (1 << 2));
	 Cosmos::MicroSecDelay::wait(20);
}

// reads IC_PE_CNT bits 12..8 and maps these values to 1 of 3 possible
// states.  This is referred to as the "H state" in the bit charts.
//##ModelId=40A16D9A01BF
CSCDPIN96EEPROM::EEPROMState CSCDPIN96EEPROM::readEEPROMState()
{
    UINT32  state;

    if (getTesterMode() == csc::keOffline)  {
       return(unknownState);
    }

    //getDpin96Card()->readDPIN96Reg(dpin96::Page_IC_0, A_IC_PE_CNT, state);
    readDPIN96Reg(dpin96::Page_IC_0, A_IC_PE_CNT, state);
    state = (state >> 8) & 0x0F;
    
    switch (state)  {
    case 0:
       return(preResetState);
       break;
    case 1:
    case 2:
    case 3:
       return(unknownState);
       break;
    case 4:
       return(readState);
       break;
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
       return(unknownState);
       break;
    case 13:  // 0xD
       return(writeState);
       break;
    case 14:
    case 15:
    default:
       return(unknownState);
       break;
    }
}

// set/get IC_EE_ADDR (start address for write operations)
//##ModelId=40A16D9A01C0
void CSCDPIN96EEPROM::setEEPROMaddress(csc::UINT32 address)
{
   if (getTesterMode() == csc::keOffline)  {
      return;
   }

   // Wait for DPIN96 BI FIFO to empty.
   //getDpin96Card()->hardware_Busy(dpin96::HardwareBusy_All);
   hardwareBusy(dpin96::HardwareBusy_All);

   //getDpin96Card()->writeDPIN96Reg(dpin96::Page_IC_0, A_IC_EE_ADDR, address);
   writeDPIN96Reg(dpin96::Page_IC_0, A_IC_EE_ADDR, address);
}


// read the EEPROM data.  Acesses IC_EE_RD_DATA.
//##ModelId=40A16D9A01D4
csc::UINT16 CSCDPIN96EEPROM::readEEPROMData(csc::UINT32 address)
{
   static UINT32   data;

   if (getTesterMode() == csc::keOffline)  {
      return(0);
   }

   //getDpin96Card()->writeDPIN96Reg(dpin96::Page_IC_0, A_IC_EE_ADDR, address);
   writeDPIN96Reg(dpin96::Page_IC_0, A_IC_EE_ADDR, address);
   //getDpin96Card()->readDPIN96Reg(dpin96::Page_IC_0, A_IC_EE_RD_DATA, data);
   readDPIN96Reg(dpin96::Page_IC_0, A_IC_EE_RD_DATA, data);
   return(data);
}

// read IC_EE_SEC_SZ
//##ModelId=40A16D9A01DD
csc::UINT32 CSCDPIN96EEPROM::getEEPROMSectorSize()
{
   static UINT32   data;

   if (getTesterMode() == csc::keOffline)  {
      return(0);
   }

   //getDpin96Card()->readDPIN96Reg(dpin96::Page_IC_0, A_IC_EE_SEC_SZ, data);
   readDPIN96Reg(dpin96::Page_IC_0, A_IC_EE_SEC_SZ, data);
   if ((data != 4096) && (data != 32768))  {
       cerr << "Warning!  Unexpected sector size = " << data
            << "in file " << __FILE__ << " line " << __LINE__ << endl;
   }
   return(data);
}

// controls bits D1..0 of IC_PE_CNT
//##ModelId=40A16D9A01DE
CSCDPIN96EEPROM::EEPROMMode CSCDPIN96EEPROM::setEEPROMmode(EEPROMMode mode)
{
   double timeLeft;
   EEPROMState  state;
   // 100 millisec = 100*1000 microsec, for purposes of usleep().
   const double d_100_msec = 100.0E-03;

   if (getTesterMode() == csc::keOffline)  {
      return(mode);
   }

   // Wait for DPIN96 BI FIFO to empty.
   //getDpin96Card()->hardware_Busy(dpin96::HardwareBusy_All);
   hardwareBusy(dpin96::HardwareBusy_All);

   // enum EEPROMMode { writeMode, readMode };
   switch (mode)  {
   case writeMode:
     // begin write mode, aka programming mode.
     //getDpin96Card()->writeDPIN96Reg(dpin96::Page_IC_0, A_IC_PE_CNT, 0x0001);
     writeDPIN96Reg(dpin96::Page_IC_0, A_IC_PE_CNT, 0x0001);

     // sleep 100 msec (allow device to enter programming mode),
     // then check EEPROM status.
     state = unknownState;
     // Change to 6-second timeout, per Dennis Meyer, 2005-03-30
     timeLeft = 6.0;  // 6 second;
     while ((state != writeState) && (timeLeft > 0.0))  {
       CSCUtilImpl::DMD_wait(d_100_msec);
       state = readEEPROMState();
       timeLeft -= d_100_msec;
     }
     if ((state != writeState))  {
       cerr << "Unable to enter EEPROM programming mode after 6 seconds." << endl;
       return CSCDPIN96EEPROM::readMode;
     }
     break;
     
   case readMode:
     // begin read mode.
     //getDpin96Card()->writeDPIN96Reg(dpin96::Page_IC_0, A_IC_PE_CNT, 0x0002);
     writeDPIN96Reg(dpin96::Page_IC_0, A_IC_PE_CNT, 0x0002);
     break;
   default:
     cerr << "Warning!  Unexpected eeprom mode in file "
          << __FILE__ << " line " << __LINE__ << endl;
     break;
   }
   
   return(mode);
}

// Returns a bit-field from IC_PE_CNT indicating possible error conditions.
// Will optionally clear the status bits after reading.
//##ModelId=40A16D9A01E7
csc::UINT32 CSCDPIN96EEPROM::getEEPROMErrorStatus(bool clearStatus )
{
   static UINT32   data;
   static UINT32   result;

   if (getTesterMode() == csc::keOffline)  {
      return(0);
   }

   CSCUtilImpl::DMD_wait(0.000001);
   //getDpin96Card()->readDPIN96Reg(dpin96::Page_IC_0, A_BI_RST, data);
   readDPIN96Reg(dpin96::Page_IC_0, A_BI_RST, data);
   if (data & 0x100)  {   // bit D8
#if defined(DEUBG_MODE)
      cerr << "BI_RST D8:  PCI bus timeout -- issuing reset." << endl;
#endif
      //getDpin96Card()->writeDPIN96Reg(dpin96::Page_IC_0, A_BI_RST, 0x100);
      writeDPIN96Reg(dpin96::Page_IC_0, A_BI_RST, 0x100);
   }
#if 0
   if (data & 0x200)  {   // bit D9
      cerr << "BI_RST D9:  Omni read fault! -- issuing reset." << endl;
      //getDpin96Card()->writeDPIN96Reg(dpin96::Page_IC_0, A_BI_RST, 0x200);
      writeDPIN96Reg(dpin96::Page_IC_0, A_BI_RST, 0x200);
   }
#endif

   CSCUtilImpl::DMD_wait(0.000001); // BJW, 2005-02-23
   //getDpin96Card()->readDPIN96Reg(dpin96::Page_IC_0, A_IC_PE_CNT, data);
   readDPIN96Reg(dpin96::Page_IC_0, A_IC_PE_CNT, data);
   
   // status is in bits D6-D1 of IE_PE_CNT.

   const int VPP_err =  0x0002;
   const int CmdSeq_err =  0x0004;
   const int BlkErase_err =  0x0008;
   const int WriteProt_err =  0x0010;
   const int WriteProg_err =  0x0020;
   const int WriteTimeout_err =  0x0040;

   if (data & VPP_err) cerr << "VPP Range err" << endl;
   if (data & CmdSeq_err) cerr << "Cmd Seq err" << endl;
   if (data & BlkErase_err) cerr << "Blk erase err" << endl;
   if (data & WriteProt_err) cerr << "Write Protect err" << endl;
   if (data & WriteProg_err) cerr << "Write Progamming err" << endl;
   if (data & WriteTimeout_err) cerr << "Write Timeout err" << endl;

   result = data >> 1;
   result = result & 0x003F;

   return(result);

}

// Reads bits D31..23 of IC_PE_CNT.  A count of 511 indicates the FIFO
// is completely full.
//##ModelId=40A16D9A01F1
csc::UINT32 CSCDPIN96EEPROM::getEEPROMfIFOCount()
{
   static UINT32   data;

   if (getTesterMode() == csc::keOffline)  {
      return(0);
   }

   //getDpin96Card()->readDPIN96Reg(dpin96::Page_IC_0, A_IC_PE_CNT, data);
   readDPIN96Reg(dpin96::Page_IC_0, A_IC_PE_CNT, data);
   // counter is in bits D31..23 IE_PE_CNT.
   data = (data >> 23) & 0x01FF;

   return(data);
}

// Here's some possible additional functions.


// Writes an entire sector of EEPROM data.  Address value is
// adjusted as described above.
// Return value:  > 0 indicates number of bytes written. < 0 indicates error.
//##ModelId=40A16D9A01FC
int CSCDPIN96EEPROM::writeEEPROMSector(UINT32 address,
         UINT32 count, csc::UINT16 *data)
{

  //UINT32 startingCount = count;
   UINT32 wordsWritten = 0;

   if (getTesterMode() == csc::keOffline)  {
      return(wordsWritten);
   }

#if defined(DEBUG_MODE)
   cerr << "Writing " << dec << count << " words starting at addr "
        << showbase << hex << address << " . " ;
   cerr << dec << endl;
#endif

   if (data == 0)  {
      cerr << "Invalid data pointer in file "
           << __FILE__ << " line " << __LINE__ << endl;
      return(-1);
   }

   // Wait for DPIN96 BI FIFO to empty.
   //getDpin96Card()->hardware_Busy(dpin96::HardwareBusy_All);
   hardwareBusy(dpin96::HardwareBusy_All);

   setEEPROMaddress(address);
   UINT32 secSize = getEEPROMSectorSize();
   if ((address % secSize) != 0)  {
      cerr << "Warning:  EEPROM address " << address
           << " is not on a sector boundary." << endl;
   }

   if (count > secSize)  {
      cerr << "Word count " << count << " is greater than sector size "
           << secSize << " !! " << endl;
      return(-1);
   }

   // sleep(5);
   setEEPROMmode(writeMode);

   // Okay, now the device is in programming mode; make sure
   // there are no error conditions.
   // If there was an error, we will retry once only.
   UINT32  errorStatus = getEEPROMErrorStatus(true);
   if (errorStatus != 0)  {
      setEEPROMmode(writeMode);
   }
   errorStatus = getEEPROMErrorStatus(true);
   if (errorStatus != 0)  {
      cerr << "Error!  Unable to write to EEPROM in file "
           << __FILE__ << " line " << __LINE__ << endl;
      cerr << "Status code = " << showbase << hex << errorStatus ;
      cerr << dec << endl;
      setEEPROMmode(readMode);
      return(-1);
   }

   // Finally!  It's now okay to start writing data.
   while ((count > 0) && (secSize > 0))  {
      // Wait for DPIN96 BI FIFO to empty.
      //getDpin96Card()->hardware_Busy(dpin96::HardwareBusy_All);
     hardwareBusy(dpin96::HardwareBusy_All);

     //getDpin96Card()->writeDPIN96Reg(dpin96::Page_IC_0, A_IC_EE_DATA, *data);
     writeDPIN96Reg(dpin96::Page_IC_0, A_IC_EE_DATA, *data);
      errorStatus = getEEPROMErrorStatus(true);
      if (errorStatus != 0)  {
         cerr << "Error writing data to EEPROM; unable to recover." << endl;
         cerr << "File " << __FILE__ << " line " << __LINE__ << endl;
         cerr << "Status code = " << showbase << hex << errorStatus << endl;
         cerr << "Count = " << count << " and secSize =  " << secSize ;
         cerr << dec << endl;
         setEEPROMmode(readMode);
         return(-1);
      }
      wordsWritten++;
      //usleep(5);

      // Don't wait until FIFO is full.  If it's close to full,
      // stop and allow it to empty.
      // Sleep for 8 microsec per word in the FIFO, plus 8 more
      // for good measure.
      // Changed '8' to '80', 2004-08-03, BJW.
      UINT32 FifoDepth = getEEPROMfIFOCount();
      UINT32 timeout = 100;
      while ((FifoDepth > 0) && (timeout > 0))  {
         CSCUtilImpl::DMD_wait(20.0E-06);
         FifoDepth = getEEPROMfIFOCount();
         timeout--;
      }
      if (timeout == 0)  {
          cerr << "Timeout waiting for EEPROM FIFO to clear," << endl;
          cerr << "File " << __FILE__ << " line " << __LINE__ << endl;
      }
      FifoDepth = getEEPROMfIFOCount();
      if (FifoDepth > (MAX_EEPROM_FIFO_SIZE-10))  {
          cerr << "FIFO near-full condition." << endl;
          cerr << "File " << __FILE__ << " line " << __LINE__ << endl;
          // Change to 5-second timeout, per Dennis Meyer, 2005-03-30
          sleep(5);
      }

      data++;
      count--;
      secSize--;
   }

   if ((count > 0) && (secSize == 0))  {
       cerr << "Sector was filled before write buffer was empty -- "
            << "Incomplete write operation. " << endl;
       cerr << "File " << __FILE__ << " line " << __LINE__ << endl;
   }

   // stop programming mode and clean up.
   setEEPROMmode(readMode);
   errorStatus = getEEPROMErrorStatus(true);
   if (errorStatus != 0)  {
      cerr << "Unable to exit from EEPROM programming mode." << endl;
      cerr << "Status code = " << showbase << hex << errorStatus ;
      cerr << dec << endl;
      setEEPROMmode(readMode);
      return(-1);
   }

    return(wordsWritten);
}


// Writes an block of EEPROM data of arbitrary size, at
// a user-specified address.  Returns the number of words
// actually written.
// The "data" area must be allocated by the caller.
// As of 12/01/04, this function has NOT been tested.   BJW
// LIMITATION:  the current version requires that addresses
//              start on a sector boundary.
// LIMITATION:  This function will work on 32K sectors only,
//              which covers most of the EEPROM (except the
//              scratch pad area).
//##ModelId=411BF25903CB
int CSCDPIN96EEPROM::writeEEPROMBlock(csc::UINT32 address,
   csc::UINT32 count, csc::UINT16 *data)
{
   UINT32  wordsWrittenToSector;
   int TotalwordsWritten = 0;
   UINT32 sectorSize;
   //int  byte1, byte2;
   csc::UINT16  word;
   UINT32 wordCount;

   // EEPROM start/end addresses for IC firmware
   UINT32 endAddress    = address + count - 1;
   const UINT32 sectorSize32K = 32768;
   const UINT32 sectorSize4K = 4096;

   csc::UINT16  buffer[sectorSize32K];


   if (getTesterMode() == csc::keOffline)  {
      return(TotalwordsWritten);
   }

#if defined(OUTPUT_TO_FILE)
   sectorSize = sectorSize32K;
#else
   this->resetEEPROM();
   CSCDPIN96EEPROM::EEPROMState state = this->readEEPROMState();
   if (state != CSCDPIN96EEPROM::readState)  {
      cerr << "Couldn't reset EEPROM, state = " << state << endl;
      return 0;
   }

   this->setEEPROMaddress(address);
   sectorSize = this->getEEPROMSectorSize();
   if ((sectorSize != sectorSize4K) && (sectorSize != sectorSize32K))  {
      cerr << "Error:  sector size != 4K nor 32K. " << endl;
      return 0;
   }
#endif

   // If start address is not on a sector boundary, we need to back
   // up to the sector start address, and preserve the preceding data,
   // before writing the new data.
   csc::UINT16  preDataBuffer[sectorSize32K];
   UINT32       preDataLength = 0;
   if ((address % sectorSize) != 0)  {
      UINT32 sectorStartAddr = address - (address % sectorSize);
      preDataLength = address - sectorStartAddr;
#if defined(DEBUG_MODE)
	cout << endl << "frontend pad " << preDataLength << endl ;
#endif
      this->readEEPROMBlock(sectorStartAddr, preDataLength, preDataBuffer);
      address = sectorStartAddr;
   }

   // If end address is not on a sector boundary (minus 1), we need to advance
   // up to the start of the next sector, and preserve the trailing data,
   // before writing the new data.
   csc::UINT16  postDataBuffer[sectorSize32K];
   UINT32       postDataLength = 0;
   if (((endAddress+1) % sectorSize) != 0)  {
      UINT32 nextSectorStartAddr = (endAddress & ~(sectorSize-1)) + sectorSize;
      // Do we need to add 1 here?
      postDataLength = nextSectorStartAddr - endAddress;
#if 0 && defined(DEBUG_MODE)
	cout << endl << "backend pad " << postDataLength << endl ;
#endif
      this->readEEPROMBlock(endAddress, postDataLength, postDataBuffer);
      endAddress = nextSectorStartAddr - 1;
   }

   // Create a new "combined" buffer containing the prepend data from
   // sector start, the trailing data, as well as the actual passed
   // by the caller.
   // Count is multiplied by two, because memcpy expects # of bytes
   // as the third argument
   csc::UINT16 *combinedDataBuffer =
     new csc::UINT16 [preDataLength + count + postDataLength];

   // size of buffer, measured in bytes
   if ( preDataLength != 0 ) memcpy(combinedDataBuffer, preDataBuffer, preDataLength*2);

   memcpy(&combinedDataBuffer[preDataLength], (void *) data, count*2);

   if ( postDataLength ) 
        memcpy(&combinedDataBuffer[preDataLength+count], postDataBuffer, postDataLength*2);

   data = combinedDataBuffer;

   // Write 1 sector of data at a time to EEPROM.  For now, we will just
   // assume that all sectors are 32K. 
   
   this->setEEPROMaddress(address);
   sectorSize = this->getEEPROMSectorSize();

   wordCount = 0;
   while ((address <= endAddress))  {

      // May need to swap bytes here for big endian vs. little endian?
      word = *data++;
      buffer[wordCount] = word;
      wordCount++;

      if ((wordCount >= sectorSize) || (address+wordCount > endAddress))  {
         // Write the buffer out to EEPROM.
         wordsWrittenToSector = this->writeEEPROMSector(address,
               wordCount, buffer);
         CSCUtilImpl::DMD_wait(100E-6);  // 100 usec
         if (wordsWrittenToSector != wordCount)  {
            cerr << "Warning:  wordsWrittenToSector = " << wordsWrittenToSector
                 << ", but wordCount = "  << wordCount << " ." << endl;
         }
         address += sectorSize;
         wordCount = 0;
         TotalwordsWritten += wordsWrittenToSector;

         // This EEPROM has varying sector sizes, so after writing a sector,
         // check the size of the next one.
         this->setEEPROMaddress(address);
         sectorSize = this->getEEPROMSectorSize();
      }
   }

   delete [] combinedDataBuffer;
   return(TotalwordsWritten);

}



// Reads an block of EEPROM data of specified size, at
// a user-specified address.  Returns the number of bytes
// actually read.
// The "data" area must be allocated by the caller.
//##ModelId=411BF25A003D
int CSCDPIN96EEPROM::readEEPROMBlock(csc::UINT32 address,
   csc::UINT32 count, csc::UINT16 *data)
{
   std::ifstream fin;
   //int  totalWordsRead = 0;
   UINT32 sectorSize;
   //int  byte1, byte2;
   csc::UINT16  word;
   UINT32 wordCount;
   UINT32 errorStatus = 0;

   // EEPROM start/end addresses for IC firmware
   const UINT32 endAddress    = address + count;
   const UINT32 sectorSize4K = 4096;
   const UINT32 sectorSize32K = 32768;

   //csc::UINT16  buffer[sectorSize32K];


   if (getTesterMode() == csc::keOffline)  {
      return(count);
   }

   this->resetEEPROM();
   CSCDPIN96EEPROM::EEPROMState state = this->readEEPROMState();
   if (state != CSCDPIN96EEPROM::readState)  {
      cerr << "Couldn't reset EEPROM, state = " << state << endl;
      return 0;
   }

   this->setEEPROMaddress(address);
   sectorSize = this->getEEPROMSectorSize();
   if ((sectorSize != sectorSize32K) && (sectorSize != sectorSize4K))  {
      cerr << "Warning:  sector size != 32K nor 4K. " << endl;
      return 0;
   }

   // Read 1 word of data at a time from EEPROM.  For now, we will just
   // assume that all sectors are 32K, as documented in the DPIN96_DS.doc.
   // For firmware config data, this should be true; for cal data it
   // might not be.
   
   wordCount = 0;
   while ((address < endAddress) && (errorStatus == 0))  {

      word  = this->readEEPROMData(address);
      //usleep(100);
      wordCount++;
      address++;

      *data = word;
      data++;

   }

   return(wordCount);

}


bool
CSCDPIN96EEPROM::readDPIN96Reg(csc::UINT32 pageSelect,
                               csc::UINT32 addr,
                               csc::UINT32 &data)
{
  // change each caller to use XDB register *.h file as they call the readDPIN96Reg directly
  // pageSel is not need with the new *.h file
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());
  reg.setRegisterBus( m_dmdBus );
  reg.write(BI_PAGE, pageSelect);
  data = reg.read(addr);
  return true;
}

bool
CSCDPIN96EEPROM::writeDPIN96Reg(csc::UINT32 pageSel,
                                csc::UINT32 addr,
                                csc::UINT32 data)
{
  // change each caller to use XDB register *.h file as they call the readDPIN96Reg directly
  // pageSel is not need with the new *.h file
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());
  reg.setRegisterBus( m_dmdBus );
  reg.write(BI_PAGE, pageSel);
  reg.write(addr, data);
  return true;
}

bool
CSCDPIN96EEPROM::hardwareBusy(csc::UINT32 whichBusyBit){
  bool status = true;
  csc::UINT32 busyBit = 0;
  csc::UINT32 brdAddr = 0;
  csc::UINT32 data = 0;
  csc::UINT32 timeOut      = 0x00;
  csc::UINT32 max_time_out = 0x1000;
  
  csc::UINT32 biBufferDepth = 0;
    
  biBufferDepth = getBIInstBuffDepth();
  
  timeOut = 0;
    
  if( biBufferDepth > 0 ) {
    for( timeOut =0; timeOut < 100; timeOut++ ){
      biBufferDepth = getBIInstBuffDepth();
      if( biBufferDepth == 0 ){
        break;
      }
      CSCUtilImpl::DMD_wait(0.010);   // 10 msec, BJW, 23-FEB-2005
    }
    if (timeOut == 100) {
      // Time out
      CSCErrorHardwareFailureException e("CSCDPIN96CardImp::hardware_Busy - time out.");
      e.setFormattedMessage(e.getFormat(), "hardware time out BI_FF_DPTH.");
      THROW_FORMAT(e); 
      return false; 
    }
  }
  
#ifdef DSIM_SIMULATION
  //CSCTHConfigMap    *pTHConfig         = CSCTHConfigMap::getInstance();
  //csc::teOnlineMode testerMode         = pTHConfig->get_THConfigMode();
  
  // for Simulation only
  if( m_testerMode == csc::keSimulation ){
	  Cosmos::MicroSecDelay::wait(Core::TesterBusIf().getThreadInfo().getHWContext().getRegister().getTag(0).get());
  }
#endif
  
  // Read back register IC_SRDS_BSY
  brdAddr = A_IC_SRDS_BSY; 
  data = 0;
  status = readDPIN96Reg(dpin96::Page_IC_0, brdAddr, data);
  if(status != true) {
    return false;
  }
  
  busyBit = data & whichBusyBit;
  timeOut = 0;
  do {
    if(!busyBit ) {
      break;
    }
    CSCUtilImpl::DMD_wait(0.000001);
    
    data = 0;
        status = readDPIN96Reg(dpin96::Page_IC_0, brdAddr, data);
        if(status != true) {
            return false;
        }
        busyBit = data & whichBusyBit;
        timeOut++;
        
    } while( timeOut < max_time_out);

    if (timeOut == max_time_out) {
        // Time out
        CSCErrorHardwareFailureException e("CSCDPIN96CardImp::hardware_Busy - time out.");
        e.setFormattedMessage(e.getFormat(), "hardware time out IC_SRDS_BSY.");
        THROW_FORMAT(e); 
        return false; 
    }

    return true;
}

csc::UINT32
CSCDPIN96EEPROM::getBIInstBuffDepth(){
  UINT32 data;
  UINT32 addr= A_BI_FF_DPTH;
  UINT32 page= dpin96::Page_IC_0;
  
  readDPIN96Reg( page, addr, data );
  data = data & M_BI_FF_DPTH;
  return data;
}

#include "climits"
