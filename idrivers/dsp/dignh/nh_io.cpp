/*************************************************************************\
* (c) Copyright 2013-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/********************************************
 * NightHawk RF Physical driver
 * 2011-12-21 rnardi
 ******************************************/
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <vector>
#include <errno.h>
#include <UnisonDriverDiag.h>

#include "nh_io.h"

#include "instrument_generic/i2c/I2cEepromT0.h"
#include "instrument_generic/i2c/I2cGpio.h"
#include "instrument_generic/generic/Instrument.h"
#include <string>
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SlotRsrcIter.h"


#include <cmath>
#include "cosmlib/numeric/EngValue.h"

#include "config/infrastructures/PhxInfrastruc/databus/CPInModule.h"

static int RFNH_BRICK1_SLOT=-1;
static int RFNH_BRICK2_SLOT=-1;
using namespace LTXC;
using namespace std;
extern int using_sim;
extern bool IOLogOn;
static bool NHDelayIO=false;
static unsigned NHDelayIOTime=10;//10usec
namespace {
  enum { CPIX_BUS_INDEX = 2,   // Bus index in our parent instrument (CPIx = 2,  CPIn = 1)
	 CPIN_BUS_INDEX=1,
  };
}

void NHIODelay(bool enb){
  NHDelayIO=enb;
}
void NHIODelayTime(unsigned time){
  NHDelayIOTime=time;
}
/*******************************************
 * Support for switching between CPIx and CPIn
 *******************************************/
void SetFPGAMode(unsigned slot){
  unsigned FPGARev;

  FPGARev=ReadFPGARegister(slot,FPGA_VERSION,0xa5a5);

  if(IOLogOn)
    logStatus("IN: SetFPGAMode FPGARev=0x%08x",FPGARev);
}

/****************************************
 * SetNHBrickSlot
 ****************************************/
void SetNHBrickSlot(unsigned brick, unsigned slot){
  if(brick ==1){
    RFNH_BRICK1_SLOT=slot;
    return;
  }
  if(brick ==2){
    RFNH_BRICK2_SLOT=slot;
    return;
  }
}
/****************************************
 * GetNHBrickSlot
 ****************************************/
int GetNHBrickSlot(unsigned brick){
//  logStatus("GetNHBrickSlot RFNH_BRICK1_SLOT = %d, RFNH_BRICK2_SLOT = %d brick = %d", RFNH_BRICK1_SLOT, RFNH_BRICK2_SLOT, brick);
  if(brick ==1)
    return RFNH_BRICK1_SLOT;
  if(brick ==2)
    return RFNH_BRICK2_SLOT;
  return -1;
}
/****************************************
 * GetBrickNum
 *  Brick 0 is used as invalid brick
 ****************************************/
unsigned GetBrickNum(unsigned slot){
  return slot == RFNH_BRICK1_SLOT ? 1 : slot == RFNH_BRICK2_SLOT ? 2 : 0;
}
/*******************************************************************
 * Overloaded WriteFPGARegister functions
 *******************************************************************/

void WriteFPGARegister(unsigned int slot,const unsigned  address, const unsigned  value){
  if(IOLogOn)
    logStatus("      IO::WriteFPGARegisterCPIx(address ver): add=0x%04x data=0x%08x slot=%d  ", address, value,slot);

  WriteNHRegister(slot,address,value);
}
/************************************/
void WriteFPGARegister(unsigned int slot,FPGA_REGISTER regNum, const unsigned value, bool delay){

 if(IOLogOn)
   logStatus("      IO::WriteFPGARegister(register ver):slot=%d  addr=0x%04x data=0x%08x (%d) ", slot, regNum, value, value);

 WriteNHRegister(slot,regNum,value,delay);
}
/**************************** WriteNHRegister ************************************/
void WriteNHRegister(unsigned slot, unsigned addr, unsigned value, bool delay){
  if(!using_sim){
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
	// if we are on a diamond we need to realign the slot numbers to zero based
	
// *** HACK!!!!!!  this is needed to make the DMD work ***
	std::string const &systemType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
    Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
    if ( NULL != instr) {
      reg.setRegisterBus(instr->getRegisterBusByIndex(CPIN_BUS_INDEX));
      reg.write(addr,value);
    }
    else
      logStatus("ERROR: *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot = %d) returned NULL", slot);

    if( (NHDelayIO) || (delay)){
      usecWait(NHDelayIOTime);
    }
  }
}
/************************ writeDMA **********************************/
NH_IO_STATUS writeDMA(unsigned slot, DMA_MEM_SELECT mem, unsigned FPGAMemAddr, unsigned numTransfers, unsigned *data){

  FPGA_DMA_CTL dmaCtlValue;
  unsigned dmaAddr;

  if(IOLogOn)
    logStatus("      IO::writeDMA slot=%d FPGAaddr=0x%08x numTransfers=%d",slot, FPGAMemAddr,numTransfers);
  if(mem == AWG_MEM){
    dmaAddr=AWG_DMA_HYDRANT_REG;
    dmaCtlValue=WRITE_AWG_MEM;
  }else{
    dmaAddr=DIG_DMA_HYDRANT_REG;
    dmaCtlValue=WRITE_DIG_MEM;
  }
    if(mem == AWG_MEM){
      WriteFPGARegister(slot, FPGA_AWG_DMA_CTRL, (unsigned)AWG_DMA_RESET); //Reset NXP DMA Engine
      WriteFPGARegister(slot, FPGA_AWG_DMA_CTRL, 0); 
    }else{
      WriteFPGARegister(slot, FPGA_DIG_DMA_CTRL, (unsigned)DIG_DMA_RESET); //Reset NXP DMA Engine
      WriteFPGARegister(slot, FPGA_DIG_DMA_CTRL, 0);
    }
    
    WriteFPGARegister(slot,FPGA_ATE_DMA_SADDR,FPGAMemAddr);
    if(mem==DIG_MEM)
      WriteFPGARegister(slot, FPGA_ATE_DMA_LEN,numTransfers*2);
    else
      WriteFPGARegister(slot, FPGA_ATE_DMA_LEN,numTransfers*2);
    
    if(mem == AWG_MEM)
      WriteFPGARegister(slot, FPGA_AWG_DMA_CTRL, (unsigned)dmaCtlValue); //Enable DMA write
    else
      WriteFPGARegister(slot, FPGA_DIG_DMA_CTRL, (unsigned)dmaCtlValue); //Enable DMA write
    
    if(using_sim)
      return NH_STS_OK;

    float timeout = 0.001; //1ms
    if(mem == AWG_MEM){
      while(( ReadFPGARegister(slot,FPGA_STATUS,AWG_DOWN_FIFO_FULL ) & AWG_DOWN_FIFO_FULL ) >0){ //Wait until FIFO not full (indicates reset is finished)
	usecWait(100);//wait 10us
	timeout -=.00001;
	if(timeout<0){
	  return NH_STS_ERROR;
	}
      }
    }else{
      while(( ReadFPGARegister(slot,FPGA_STATUS,DIG_DOWN_FIFO_FULL ) & DIG_DOWN_FIFO_FULL ) >0){ //Wait until FIFO not full (indicates reset is finished)
	usecWait(100);//wait 10us
	timeout -=.00001;
	if(timeout<0){
	  return NH_STS_ERROR;
	}
      }
    }

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
      
      
    // *** HACK!!!!!!  this is needed to make the DMD work ***
    std::string const &systemType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());

    Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
    if ( NULL != instr) {

        Cosmos::ArrayOfInt arr((int *) data, numTransfers, false);

        // loop to recover from dma interrupt
        long long TryLimit = 3;
        for (int tryCount(TryLimit); tryCount > 0; ) {
            try {
                reg.setRegisterBus(instr->getRegisterBusByIndex(CPIN_BUS_INDEX));
                reg.dmaWrite(dmaAddr, arr);
                tryCount = 0; // Good dma, terminate try loop.
            }
            catch (LTXC::Cosmos::DmaInterrupt &err) {
                if (--tryCount <= 0) {
                    err.prependDetail("DmaInterupt retried "+std::to_string(TryLimit)+" times", true);
                    throw err;
                }
            }
            Cosmos::BaseException::clearException();
        }
    }else 
      logStatus("*instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot = %d) returned NULL", slot);

  return NH_STS_OK;
}


/*********************************************************************
 * RF DIAG support to write Part number, Serial number, Revision info
 *********************************************************************/
std::string WriteNighthawkBoardInfo(unsigned slot, std::string& partNum, std::string& serial, std::string& rev, unsigned module )
{

  std::string err = "";
  
  if(!using_sim)
  {
	bool valid;
	std::stringstream stream;
    std::string modName, parent, partName;

	stream << "Slot" << slot;
	Core::Resource rsrc(stream.str(), &valid);  
	stream.clear();
	
    if(valid)
    {
	  Core::SlotRsrcIter rItr(rsrc);
	  if(!rItr.atEnd())
      {
         
		 Core::Instrument &instr(rItr.getInstrument());
         Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());

         parent = "NightHawk";
          
        // ModName has to be an exact match to the module name defined in NightHawkInstrument.cpp
        // If these don't match, a run time error will be thrown.
        
         switch(module)
          {
            case NH_UNIT_INFO:  //NightHawk Instrument
               parent   = "LTXC";
               partName = "NIGHTHAWK";
               modName  = "";  
               break;
            case NH_BASEBOARD_INFO:
                partName = "BaseBoard";
                modName  = "BasMod";
                break;
            case AWG_MODULE_INFO:
                partName = "Awg";
                modName  = "AwgMod";
                break;
            case LED_MODULE_INFO:
                partName = "Led";
                modName  = "LedMod";
                break;
            case CLOCK_MODULE_INFO:
                partName = "Clk";
                modName  = "ClkMod";
               break;
            case SRC_MODULE_INFO:
                partName = "Src";
                modName  = "SrcMod";
               break;
            case DIG_MODULE_INFO:
                partName = "Dig";
                modName  = "DigMod";
               break;
            case RECV_MODULE_INFO:
                partName = "Recv";
                modName  = "RcvMod";
               break;
            case SYNTH_MODULE_INFO:
                partName = "Synth";
                modName  = "SynMod";
               break;
            default:
                err = "Invalid Module Name"; 
                return err;
                break;
          };
          
          if(modName.compare("")==0)
          {
              Core::IdEeprom* pIdEeprom= &instr.getIdEeprom();
              if(pIdEeprom)
              {
                Core::InstrumentId            instrId;
                Core::InstrumentId::Updater   idUpdater(instrId);
          
                idUpdater.setParent(parent);
                idUpdater.setPartName(partName);
                idUpdater.setPartNum(partNum.substr(0, 8));

                if(partNum.size() >= 11)
                    idUpdater.setVarId(partNum.substr(9, 2));
                else
                    idUpdater.setVarId("xx");
          
                    idUpdater.setSerialNum(serial);
                    idUpdater.setRevId(rev);
                    idUpdater.initNames();
          
                    pIdEeprom->updateEepromInfo(hwc,instrId);
               }
               else
                   err = "IdEeprom not found for instrument";
          } //end Instrument ID
          else
          {
              Core::InstrumentModule*        pInstrMod  = &instr.getModule(modName);
              if(pInstrMod)
              {
                  Core::IdEeprom*            pIdEeprom= pInstrMod->findIdEeprom();
                  if(pIdEeprom)
                  {
                    Core::InstrumentId            instrId;
                    Core::InstrumentId::Updater   idUpdater(instrId);
          
                    idUpdater.setParent(parent);
                    idUpdater.setPartName(partName);
                    idUpdater.setPartNum(partNum.substr(0, 8));

                    if(partNum.size() >= 11)
                        idUpdater.setVarId(partNum.substr(9, 2));
                    else
                    idUpdater.setVarId("xx");
          
                    idUpdater.setSerialNum(serial);
                    idUpdater.setRevId(rev);
                    idUpdater.initNames();
          
                    pIdEeprom->updateEepromInfo(hwc,instrId);
                 }
                 else
                   err = "IdEeprom not found for module " + modName;
             }
             else
                 err="Module Not Found: " + modName;
          } // module ID
 	  } // Itr.atEnd
	} //if Valid
  }// NOT using sim
  
  return err;
}


/***************************************************
 * overloaded  ReadFPGARegister  functions
 **************************************************/

/**************************  ReadFPGARegister  ***********************************/
unsigned  ReadFPGARegister(unsigned slot,const unsigned  addr, const unsigned  sim_value){
  unsigned  value;
  std::string me;

  value=ReadNHRegister(slot,addr,sim_value);

  if(IOLogOn)
    logStatus("      IO::ReadFPGARegisterNew(address ver):  addr=0x%04x data=0x%08x  slot=%d ",addr, value,slot);
  return value;

}
/***********************  ReadFPGARegister  ********************************/
unsigned  ReadFPGARegister(unsigned int slot,FPGA_REGISTER regNum, const unsigned  sim_value){
  unsigned  value;

  value=ReadNHRegister(slot,regNum,sim_value);
  if(IOLogOn){
    logStatus("      IO::ReadFPGARegister(register ver): slot=%d addr=0x%04x data=0x%08x (%d)  ", slot,regNum, value,value);
  }
  return value;

}
/*************************  ReadNHRegister  *****************************/
unsigned ReadNHRegister(unsigned slot, unsigned addr, unsigned sim_data){
  unsigned value=sim_data;

  if(!using_sim){
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

// *** HACK!!!!!!  this is needed to make the DMD work ***
	std::string const &systemType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
    Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);

    if(NULL != instr)
      {
        reg.setRegisterBus(instr->getRegisterBusByIndex(CPIN_BUS_INDEX));
	value=reg.read(addr);
      }
    else
      logStatus("*instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot) returned NULL");

    if(NHDelayIO)
      usecWait(NHDelayIOTime);
  }
  return value;
}

/**************************  readDMA  ********************************/

NH_IO_STATUS readDMA(unsigned slot, DMA_MEM_SELECT mem, unsigned FPGAMemAddr, unsigned numTransfers, unsigned *data){

  FPGA_DMA_CTL dmaCtlValue;
  unsigned dmaAddr;
// *** HACK!!!!!!  this is needed to make the DMD work ***
  std::string const &systemType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
  if(mem == AWG_MEM){
    dmaAddr=AWG_DMA_HYDRANT_REG;
    dmaCtlValue=READ_AWG_MEM;
  }else{
    dmaAddr=DIG_DMA_HYDRANT_REG;
    dmaCtlValue=READ_DIG_MEM;
  }
  
    if(mem == AWG_MEM){
      WriteFPGARegister(slot, FPGA_AWG_DMA_CTRL, (unsigned)AWG_DMA_RESET); //Reset NXP DMA Engine
      WriteFPGARegister(slot, FPGA_AWG_DMA_CTRL, 0); 
    }else{
      WriteFPGARegister(slot, FPGA_DIG_DMA_CTRL, (unsigned)DIG_DMA_RESET); //Reset NXP DMA Engine
      WriteFPGARegister(slot, FPGA_DIG_DMA_CTRL, 0); 
    }
    WriteFPGARegister(slot,FPGA_ATE_DMA_SADDR,FPGAMemAddr);
    if(mem==DIG_MEM)
      WriteFPGARegister(slot, FPGA_ATE_DMA_LEN,numTransfers*2);
    else
      WriteFPGARegister(slot, FPGA_ATE_DMA_LEN,numTransfers*2);
    
    if(mem == AWG_MEM)
      WriteFPGARegister(slot, FPGA_AWG_DMA_CTRL, (unsigned)dmaCtlValue); //Reset NXP DMA Engine
    else
      WriteFPGARegister(slot, FPGA_DIG_DMA_CTRL, (unsigned)dmaCtlValue); //Reset NXP DMA Engine

    if(IOLogOn)
      logStatus("      IO::readDMA slot=%d FPGAaddr=0x%08x numTransfers=%d dmaAddr=0x%08x  data=0x%0x8",
		slot, FPGAMemAddr,numTransfers,dmaAddr,data);
    
    if(using_sim)
      return NH_STS_OK;

    //We need to allow time for the FPGA to start filling the "UP" fifo from the DDR memory before we allow the dma to start. 
    //Otherwise we get fatal error because CPIN times out waiting for data
    //Abritrarily selected 1ms since Xiaojun thinks this is more than enough
    float timeout = 0.001; //1ms
    if(mem == AWG_MEM){
      while(( ReadFPGARegister(slot,FPGA_STATUS,AWG_UP_FIFO_EMPTY ) & AWG_UP_FIFO_EMPTY ) >0){ //Wait until something in the  FIFO before we start the dma
	usecWait(10);//wait 10us
	timeout -=.00001;
	if(timeout<0){
	  return NH_STS_ERROR;
	}
      }
    }else{
      while(( ReadFPGARegister(slot,FPGA_STATUS,DIG_UP_FIFO_EMPTY ) & DIG_UP_FIFO_EMPTY ) >0){ //Wait until something in the  FIFO before we start the dma
	usecWait(100);//wait 10us
	timeout -=.00001;
	if(timeout<0){
	  return NH_STS_ERROR;
	}
      }
    }
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    
    Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
    if(NULL != instr){

        Cosmos::ArrayOfInt arr((int *) data, numTransfers, false);
        // loop to recover from dma interrupt
        long long TryLimit = 3;
        for (int tryCount(TryLimit); tryCount > 0; ) {
            try {
                reg.setRegisterBus(instr->getRegisterBusByIndex(CPIN_BUS_INDEX));
                reg.dmaRead(dmaAddr, arr);
                tryCount = 0; // Good dma, terminate try loop.
            }
            catch (LTXC::Cosmos::DmaInterrupt &err) {
                if (--tryCount <= 0) {
                    err.prependDetail("DmaInterupt retried "+std::to_string(TryLimit)+" times", true);
                    throw err;
                }
            }
            Cosmos::BaseException::clearException();
        }
    }
    else{
      logStatus(" instr pointer is null " );
      return NH_STS_ERROR;
    }


  return NH_STS_OK;
}

/************************************************
 * Read temperature sensor
 ************************************************/
void ReadNighthawkTemperature(unsigned slot, double& outletTemp, double& inletTemp, double& u10Temp, double& u13Temp){
 
  if(!using_sim){
	bool valid;

	std::stringstream stream;
	stream << "Slot" << slot;
	Core::Resource rsrc(stream.str(), &valid);  
	if(valid){
	  Core::SlotRsrcIter rItr(rsrc);
	  if(!rItr.atEnd()){
		Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
		Core::Instrument &instr(rItr.getInstrument());
        LTXC::Phoenix::CPInModule *_myBus(dynamic_cast<Phoenix::CPInModule*>(&instr.getBus()));
		outletTemp = _myBus->getTemp(hwc, (unsigned)0);
		inletTemp = _myBus->getTemp(hwc, (unsigned)1);
        u10Temp = _myBus->getTemp(hwc, (unsigned)2);
        u13Temp = _myBus->getTemp(hwc, (unsigned)3);
	  } // Itr.atEnd
	} //if Valid

  }// using sim
  return;
}


/************************************************
 * Read Part number, Serial number, Revision info
 ************************************************/
std::string ReadNighthawkBoardInfo(unsigned slot, std::string& partNum, std::string& serial, std::string& rev, unsigned module ){

  std::string err = "";
  
  if(!using_sim)
  {
	bool valid;
	std::stringstream stream, revstream, pnstream, snstream;
    std::string name;

	stream << "Slot" << slot;
	Core::Resource rsrc(stream.str(), &valid);  
	stream.clear();
	
    if(valid){
	  Core::SlotRsrcIter rItr(rsrc);
	  if(!rItr.atEnd())
      {
         
		 Core::Instrument &instr(rItr.getInstrument());
          
         switch(module)
          {
            case NH_BASEBOARD_INFO:
                name = "BasMod";
                break;
            case AWG_MODULE_INFO:
                name = "AwgMod";
                break;
            case LED_MODULE_INFO:
                name = "LedMod";
                break;
            case CLOCK_MODULE_INFO:
                name = "ClkMod";
               break;
            case SRC_MODULE_INFO:
                name = "SrcMod";
               break;
            case DIG_MODULE_INFO:
                name = "DigMod";
               break;
            case RECV_MODULE_INFO:
                name = "RcvMod";
               break;
            case SYNTH_MODULE_INFO:
                name = "SynMod";
               break;
            case NH_UNIT_INFO:
            default: //NightHawk unit
                name = "NightHawk";
                break;
          };
          
          const Core::InstrumentModule   &instrMod  = instr.getModule(name);
          
          if(instrMod.doesExist())
          {
              const Core::InstrumentId       &instrId    = instrMod.getId();
              std::string parent = instrId.parentName();
              
//              printf("ReadNighthawkBoardInfo read parentName: %s, for module %s \n", parent.c_str(), name.c_str());
              
              if(parent.compare("**NonExistent") != 0) //If the eeprom does not exist or has a bad checksum the parent field will be set to "**NonExistent"
              {
                  if(instrId.variationId().size() > 0)
                      pnstream << instrId.partNum()<< "-" << instrId.variationId();
                  else
                      pnstream << instrId.partNum();
                  partNum = pnstream.str();
      
                  snstream << instrId.serialNum();
                  serial = snstream.str();
		      
                  revstream << instrId.revisionId();
                  rev = revstream.str();
              }
              else
              {
                err = "ReadNighthawkBoardInfo: IdEeprom read error from: " + name;
              }
          }
          else
            err = "ReadNighthawkBoardInfo: Instrument Module does not exist. Name: " + name;
 	  } // Itr.atEnd
	} //if valid resource
    else
        err = "ReadNighthawkBoardInfo: Invalid Resource: " + stream.str();
  }// not using sim

  return err;
}

/************************************************
 * Read Cpin version
 ************************************************/
std::string ReadNighthawkCpinVer(unsigned slot){
  string cpiRev = "";
  if(!using_sim){
	bool valid;
	string idValue;
	std::stringstream stream, idStream;
	stream << "Slot" << slot;

	Core::Resource rsrc(stream.str(), &valid);  

	if(valid){
	  Core::SlotRsrcIter rItr(rsrc);
	  if(!rItr.atEnd()){
		  Core::Instrument &instr(rItr.getInstrument());
			unsigned cpiRevInt = instr.getBus().getFpgaList()[0]->getDesignRev();
			idStream << hex <<  cpiRevInt;
//			cout << hex << "cpiRev = " << idStream.str() << endl;
			cpiRev =  idStream.str() ;
	  } // Itr.atEnd
	} //if Valid

  }// using sim
  return cpiRev;
}

/************************************************
 * Read cal storage size
 ************************************************/

unsigned ReadNighthawkCalStorageSize(unsigned slot){
  unsigned temp = 0;
  if(!using_sim){
	bool valid;
	string idValue;
	std::stringstream stream, idStream;
	stream << "Slot" << slot;

	Core::Resource rsrc(stream.str(), &valid);  

	if(valid){
	  Core::SlotRsrcIter rItr(rsrc);
	  if(!rItr.atEnd()){
		Core::Instrument &instr(rItr.getInstrument());
		Core::Eeprom &calStorage = instr.getCalStorage();
		temp = calStorage.getSize();
//		cout << "calStorage.getSize = " << calStorage.getSize() << endl;
	  } // Itr.atEnd
	} //if Valid

  }// using sim
  return temp;
}


double rangeSelection[4]= {5.6, 2.8, 1.4, 00};


/************************************************
 * Power monitor
 ************************************************/
unsigned ReadNighthawkPwrMonStat(unsigned slot, double* results ){
  unsigned pwr = 0;
  if(!using_sim){
	bool valid;
	string idValue;
	std::stringstream stream, idStream;
	stream << "Slot" << slot;
// cout << endl<< endl<< "Resource = " <<  stream.str()<< endl<< endl<< endl<< endl;
	Core::Resource rsrc(stream.str(), &valid);  

	if(valid){
	  Core::SlotRsrcIter rItr(rsrc);
	  if(!rItr.atEnd()){
		Core::Instrument &instr(rItr.getInstrument());
		Core::I2C_Bus &i2c(instr.getBus().getI2cBus("CpiB2"));
		Core::I2C_EepromT0 pwrEep(instr.getInstrInfo(), 0xA0, "PwrMon", i2c, 512, Core::I2C_Bus::S400k);
		Core::I2C_Gpio pwrCmd(i2c, 0xA0, Core::I2C_Bus::S400k);
		Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());

		pwrCmd.setGpio(hwc, 0x98); // Enable extended access
		pwrCmd.setGpio(hwc, 0x9B); // Disable Eeprom Access

		Cosmos::ArrayOfOctet adc_1(17);
		pwrCmd.setGpio(hwc, 0x00); // Set Extended address0 Adc 1-8
		pwrEep.readArr(hwc, 0x95, adc_1); // Do a block read of 16 bytes + count

		Cosmos::ArrayOfOctet adc_9(15);
		pwrCmd.setGpio(hwc, 0x10); // Set extended address 0x10 Adc 9-12 + fail
		pwrEep.readArr(hwc, 0x95, adc_9); // do a block read of 14 bytes + count

		pwrCmd.setGpio(hwc, 0x99); // Enable extended access
		pwrCmd.setGpio(hwc, 0x9B); // Disable Eeprom Access
															 // 
		Cosmos::ArrayOfOctet adcrange1(3);
		pwrCmd.setGpio(hwc, 0x0f); // Set Eeprom address 0x0f, Adc range settings.
		pwrEep.readArr(hwc, 0x95, adcrange1); // Do a block read of 16 bytes + count

		Cosmos::ArrayOfOctet adcrange11(2);
		pwrCmd.setGpio(hwc, 0x11); // Set Eeprom address 0x0f, Adc range settings.
		pwrEep.readArr(hwc, 0x95, adcrange11); // Do a block read of 16 bytes + count

//  To calculate the voltage we need to read the range
//  RegValue * (Range / 1024) 
//  To get the reg value we need to read MSB and LSB from ADC
//  Conversion registers LSB needs to be shifted right by 6 
		int k = 0; 
		double result;
		int rangeShiftIdx = 0;
		unsigned int msb, lsb, combined, range;
		for(int i = 1; i < 16; i+=2) // first we read from ADC1 and range1
		{
			msb = adc_1[i] << 2;
			lsb = adc_1[i+1] >> 6;
			combined = msb + lsb;
//			printf("combined value 0x%x \n", combined );
//			printf("i = %d \n", i );
//			printf("rangeShiftIdx = %d \n", rangeShiftIdx);
			if(rangeShiftIdx == 8) {
				rangeShiftIdx = 0; 
//			printf("setting rangeShiftIdx to 0 \n"); 
       }
//			printf(" adcrange1 [%d]= 0x%x \n", (i/8)+1, adcrange1[(i/8)+1] );
			range = (adcrange1[(i/8)+1]>> (rangeShiftIdx )) & 0x3 ;
//			printf(" range -> adcrange[%d] >> %d & 0x3 =  0x%x \n", (i/8)+1, rangeShiftIdx, range );
			// i is 1 - 15 we readd 8 bits so Mon1 and 2 are in the same read. Then we increment.
			rangeShiftIdx+=2; 
//			printf("incrementing rangeShiftIdx  to %d \n",rangeShiftIdx ); 
			float rangeValue = rangeSelection[(int)range];
//			printf("rangeValue = %f \n", rangeValue);
			// x = adc_value * range /1024
			result = combined * (rangeValue / 1024);
//      printf(" %d Power Stat result = %f \n", k, result);	
			results[k] = result;
			k++;
		}
		rangeShiftIdx = 0;
		for(int i = 1; i < 8; i+=2)
		{
			msb = adc_9[i] << 2;
			lsb = adc_9[i+1] >> 6;
			combined = msb + lsb;		
			if(rangeShiftIdx == 8) {
				rangeShiftIdx = 0; 
			}
			range = (adcrange11[(i/8)+1]>> (rangeShiftIdx )) & 0x3 ;
			float rangeValue = rangeSelection[(int)range];
			result = combined * (rangeValue / 1024);
//			printf(" %d raw data = %x  %x \n", k,  msb, lsb);	
//			printf(" %d range = %f \n", k, rangeValue);	
//      printf(" %d Power Stat result = %f \n", k, result);	
			results[k] = result;
			k++;
		}
		


#ifdef mike
		pwrCmd.setGpio(hwc, 0x99); // Disable extended access
		pwrCmd.setGpio(hwc, 0x9A); // Enable Eeprom Access
															 // 
		Cosmos::ArrayOfOctet errLatch(16);
		pwrCmd.setGpio(hwc, 0x00); // Set Eeprom address 
		pwrEep.readArr(hwc, 0x95, errLatch); // Do a block read 

		Cosmos::ArrayOfOctet adcCfg(17);
		pwrCmd.setGpio(hwc, 0x0f); // Set Eeprom address 
		pwrEep.readArr(hwc, 0x95, adcCfg); // Do a block read


		// registers 23 - 46
// ** Mon1
		Cosmos::ArrayOfOctet Mon1Early(2);
		pwrCmd.setGpio(hwc, 0x23); // Set Eeprom address 
		pwrEep.readArr(hwc, 0x95, Mon1Early); // Do a block 
		printf(" Mon1Early[%d] = 0x%x \n",1,  Mon1Early[1] );

		Cosmos::ArrayOfOctet Mon1Over(2);
		pwrCmd.setGpio(hwc, 0x24); // Set Eeprom address 
		pwrEep.readArr(hwc, 0x95, Mon1Over); // Do a block 
		printf(" Mon1Over[%d] = 0x%x \n",1,  Mon1Over[1] );

		Cosmos::ArrayOfOctet Mon1Under(2);
		pwrCmd.setGpio(hwc, 0x25); // Set Eeprom address 
		pwrEep.readArr(hwc, 0x95, Mon1Under); // Do a block 
		printf(" Mon1Under[%d] = 0x%x \n",1,  Mon1Under[1] );
// ** Mon2
		Cosmos::ArrayOfOctet Mon2Early(2);
		pwrCmd.setGpio(hwc, 0x26); // Set Eeprom address
		pwrEep.readArr(hwc, 0x95, Mon2Early); // Do a block read 
		printf(" Mon2Early[%d] = 0x%x\n",1,  Mon2Early[1] );

		Cosmos::ArrayOfOctet Mon2Over(2);
		pwrCmd.setGpio(hwc, 0x27); // Set Eeprom address 
		pwrEep.readArr(hwc, 0x95, Mon2Over); // Do a block 
		printf(" Mon2Over[%d] = 0x%x \n",1,  Mon2Over[1] );

		Cosmos::ArrayOfOctet Mon2Under(2);
		pwrCmd.setGpio(hwc, 0x28); // Set Eeprom address 
		pwrEep.readArr(hwc, 0x95, Mon2Under); // Do a block 
		printf(" Mon2Under[%d] = 0x%x \n",1,  Mon2Under[1] );
// ** Mon3
		Cosmos::ArrayOfOctet Mon3Early(2);
		pwrCmd.setGpio(hwc, 0x29); // Set Eeprom address
		pwrEep.readArr(hwc, 0x95, Mon3Early); // Do a block read 
		printf(" Mon3Early[%d] = 0x%x\n",1,  Mon3Early[1] );

		Cosmos::ArrayOfOctet Mon3Over(2);
		pwrCmd.setGpio(hwc, 0x30); // Set Eeprom address 
		pwrEep.readArr(hwc, 0x95, Mon3Over); // Do a block 
		printf(" Mon3Over[%d] = 0x%x \n",1,  Mon3Over[1] );

		Cosmos::ArrayOfOctet Mon3Under(2);
		pwrCmd.setGpio(hwc, 0x31); // Set Eeprom address 
		pwrEep.readArr(hwc, 0x95, Mon3Under); // Do a block 
		printf(" Mon3Under[%d] = 0x%x \n",1,  Mon3Under[1] );

// ** Mon4
		Cosmos::ArrayOfOctet Mon4Early(2);
		pwrCmd.setGpio(hwc, 0x2C); // Set Eeprom address
		pwrEep.readArr(hwc, 0x95, Mon4Early); // Do a block read 
		printf(" Mon4Early[%d] = 0x%x\n",1,  Mon4Early[1] );

		Cosmos::ArrayOfOctet Mon4Over(2);
		pwrCmd.setGpio(hwc, 0x2D); // Set Eeprom address 
		pwrEep.readArr(hwc, 0x95, Mon4Over); // Do a block 
		printf(" Mon4Over[%d] = 0x%x \n",1,  Mon4Over[1] );

		Cosmos::ArrayOfOctet Mon4Under(2);
		pwrCmd.setGpio(hwc, 0x2E); // Set Eeprom address 
		pwrEep.readArr(hwc, 0x95, Mon4Under); // Do a block 
		printf(" Mon4Under[%d] = 0x%x \n",1,  Mon4Under[1] );

// ** Mon5
		Cosmos::ArrayOfOctet Mon5Early(2);
		pwrCmd.setGpio(hwc, 0x2F); // Set Eeprom address
		pwrEep.readArr(hwc, 0x95, Mon5Early); // Do a block read 
		printf(" Mon5Early[%d] = 0x%x\n",1,  Mon5Early[1] );

		Cosmos::ArrayOfOctet Mon5Over(2);
		pwrCmd.setGpio(hwc, 0x30); // Set Eeprom address 
		pwrEep.readArr(hwc, 0x95, Mon5Over); // Do a block 
		printf(" Mon5Over[%d] = 0x%x \n",1,  Mon5Over[1] );

		Cosmos::ArrayOfOctet Mon5Under(2);
		pwrCmd.setGpio(hwc, 0x31); // Set Eeprom address 
		pwrEep.readArr(hwc, 0x95, Mon5Under); // Do a block 
		printf(" Mon5Under[%d] = 0x%x \n",1,  Mon5Under[1] );

// ** Mon6
		Cosmos::ArrayOfOctet Mon6Early(2);
		pwrCmd.setGpio(hwc, 0x32); // Set Eeprom address
		pwrEep.readArr(hwc, 0x95, Mon6Early); // Do a block read 
		printf(" Mon6Early[%d] = 0x%x\n",1,  Mon6Early[1] );

		Cosmos::ArrayOfOctet Mon6Over(2);
		pwrCmd.setGpio(hwc, 0x33); // Set Eeprom address 
		pwrEep.readArr(hwc, 0x95, Mon6Over); // Do a block 
		printf(" Mon6Over[%d] = 0x%x \n",1,  Mon6Over[1] );

		Cosmos::ArrayOfOctet Mon6Under(2);
		pwrCmd.setGpio(hwc, 0x34); // Set Eeprom address 
		pwrEep.readArr(hwc, 0x95, Mon6Under); // Do a block 
		printf(" Mon6Under[%d] = 0x%x \n",1,  Mon6Under[1] );

// ** Mon7
		Cosmos::ArrayOfOctet Mon7Early(2);
		pwrCmd.setGpio(hwc, 0x35); // Set Eeprom address
		pwrEep.readArr(hwc, 0x95, Mon7Early); // Do a block read 
		printf(" Mon7Early[%d] = 0x%x\n",1,  Mon7Early[1] );

		Cosmos::ArrayOfOctet Mon7Over(2);
		pwrCmd.setGpio(hwc, 0x36); // Set Eeprom address 
		pwrEep.readArr(hwc, 0x95, Mon7Over); // Do a block 
		printf(" Mon7Over[%d] = 0x%x \n",1,  Mon7Over[1] );

		Cosmos::ArrayOfOctet Mon7Under(2);
		pwrCmd.setGpio(hwc, 0x37); // Set Eeprom address 
		pwrEep.readArr(hwc, 0x95, Mon7Under); // Do a block 
		printf(" Mon7Under[%d] = 0x%x \n",1,  Mon7Under[1] );

// ** Mon8
		Cosmos::ArrayOfOctet Mon8Early(2);
		pwrCmd.setGpio(hwc, 0x38); // Set Eeprom address
		pwrEep.readArr(hwc, 0x95, Mon8Early); // Do a block read 
		printf(" Mon8Early[%d] = 0x%x\n",1,  Mon8Early[1] );

		Cosmos::ArrayOfOctet Mon8Over(2);
		pwrCmd.setGpio(hwc, 0x39); // Set Eeprom address 
		pwrEep.readArr(hwc, 0x95, Mon8Over); // Do a block 
		printf(" Mon8Over[%d] = 0x%x \n",1,  Mon8Over[1] );

		Cosmos::ArrayOfOctet Mon8Under(2);
		pwrCmd.setGpio(hwc, 0x3A); // Set Eeprom address 
		pwrEep.readArr(hwc, 0x95, Mon8Under); // Do a block 
		printf(" Mon8Under[%d] = 0x%x \n",1,  Mon8Under[1] );

// ** Mon9
		Cosmos::ArrayOfOctet Mon9Early(2);
		pwrCmd.setGpio(hwc, 0x3B); // Set Eeprom address
		pwrEep.readArr(hwc, 0x95, Mon9Early); // Do a block read 
		printf(" Mon9Early[%d] = 0x%x\n",1,  Mon9Early[1] );

		Cosmos::ArrayOfOctet Mon9Over(2);
		pwrCmd.setGpio(hwc, 0x3C); // Set Eeprom address 
		pwrEep.readArr(hwc, 0x95, Mon9Over); // Do a block 
		printf(" Mon9Over[%d] = 0x%x \n",1,  Mon9Over[1] );

		Cosmos::ArrayOfOctet Mon9Under(2);
		pwrCmd.setGpio(hwc, 0x3D); // Set Eeprom address 
		pwrEep.readArr(hwc, 0x95, Mon9Under); // Do a block 
		printf(" Mon9Under[%d] = 0x%x \n",1,  Mon9Under[1] );


// ** Mon10
		Cosmos::ArrayOfOctet Mon10Early(2);
		pwrCmd.setGpio(hwc, 0x3E); // Set Eeprom address
		pwrEep.readArr(hwc, 0x95, Mon10Early); // Do a block read 
		printf(" Mon10Early[%d] = 0x%x\n",1,  Mon10Early[1] );

		Cosmos::ArrayOfOctet Mon10Over(2);
		pwrCmd.setGpio(hwc, 0x3F); // Set Eeprom address 
		pwrEep.readArr(hwc, 0x95, Mon10Over); // Do a block 
		printf(" Mon10Over[%d] = 0x%x \n",1,  Mon10Over[1] );

		Cosmos::ArrayOfOctet Mon10Under(2);
		pwrCmd.setGpio(hwc, 0x40); // Set Eeprom address 
		pwrEep.readArr(hwc, 0x95, Mon10Under); // Do a block 
		printf(" Mon10Under[%d] = 0x%x \n",1,  Mon10Under[1] );


// ** Mon11
		Cosmos::ArrayOfOctet Mon11Early(2);
		pwrCmd.setGpio(hwc, 0x41); // Set Eeprom address
		pwrEep.readArr(hwc, 0x95, Mon11Early); // Do a block read 
		printf(" Mon11Early[%d] = 0x%x\n",1,  Mon11Early[1] );

		Cosmos::ArrayOfOctet Mon11Over(2);
		pwrCmd.setGpio(hwc, 0x42); // Set Eeprom address 
		pwrEep.readArr(hwc, 0x95, Mon11Over); // Do a block 
		printf(" Mon11Over[%d] = 0x%x \n",1,  Mon11Over[1] );

		Cosmos::ArrayOfOctet Mon11Under(2);
		pwrCmd.setGpio(hwc, 0x43); // Set Eeprom address 
		pwrEep.readArr(hwc, 0x95, Mon11Under); // Do a block 
		printf(" Mon11Under[%d] = 0x%x \n",1,  Mon11Under[1] );

// ** Mon12
		Cosmos::ArrayOfOctet Mon12Early(2);
		pwrCmd.setGpio(hwc, 0x44); // Set Eeprom address
		pwrEep.readArr(hwc, 0x95, Mon12Early); // Do a block read 
		printf(" Mon12Early[%d] = 0x%x\n",1,  Mon12Early[1] );

		Cosmos::ArrayOfOctet Mon12Over(2);
		pwrCmd.setGpio(hwc, 0x45); // Set Eeprom address 
		pwrEep.readArr(hwc, 0x95, Mon12Over); // Do a block 
		printf(" Mon12Over[%d] = 0x%x \n",1,  Mon12Over[1] );

		Cosmos::ArrayOfOctet Mon12Under(2);
		pwrCmd.setGpio(hwc, 0x46); // Set Eeprom address 
		pwrEep.readArr(hwc, 0x95, Mon12Under); // Do a block 
		printf(" Mon12Under[%d] = 0x%x \n",1,  Mon12Under[1] );



		Cosmos::ArrayOfOctet CritFault(2);
		pwrCmd.setGpio(hwc, 0x47); // Set Eeprom address 0x31, Mon11-15 cfg
		pwrEep.readArr(hwc, 0x95, CritFault); // Do a block read of 15 bytes + count

		printf(" CritFault[%d] = 0x%x \n",1,  CritFault[1] );

#endif
	
/*
		for(int i = 2; i < 16; i++)
			printf(" errLatch[%d] = 00x%08x \n",i,  errLatch[i] );
		for(int i = 2; i < 17; i++)
			printf(" adcCfg[%d] = 00x%08x \n",i,  adcCfg[i] );
		for(int i = 2; i < 16; i++)
			printf(" Mon1[%d] = 00x%08x \n",i, Mon1[i] );
		for(int i = 2; i < 16; i++)
			printf(" Mon6[%d] = 00x%08x \n",i, Mon6[i] );
		for(int i = 2; i < 16; i++)
			printf(" Mon11[%d] = 00x%08x \n",i, Mon11[i] );
*/
/*
printf("  zero   00x%08x   00x%08x     00x%08x \n", Mon1[0], errLatch[0], adc_1[0]);

printf(" idx  Monitor   Error Latch   Adc   \n");
printf("  1   00x%08x   00x%08x     00x%08x \n", Mon1[1], errLatch[4], adc_1[1]);
printf("  2   00x%08x   00x%08x     00x%08x \n", Mon1[4], errLatch[5], adc_1[3]);
printf("  3   00x%08x   00x%08x     00x%08x \n", Mon1[7], errLatch[6], adc_1[5]);
printf("  4   00x%08x   00x%08x     00x%08x \n", Mon1[10], errLatch[7], adc_1[7]);		
printf("  5   00x%08x   00x%08x     00x%08x \n", Mon1[13], errLatch[8], adc_1[9]);
printf("  6   00x%08x   00x%08x     00x%08x \n", Mon6[1], errLatch[9], adc_1[11]);
printf("  7   00x%08x   00x%08x     00x%08x \n", Mon6[4], errLatch[10], adc_1[13]);
printf("  8   00x%08x   00x%08x     00x%08x \n", Mon6[7], errLatch[11], adc_1[15]);
printf("  9   00x%08x   00x%08x     00x%08x \n", Mon6[10], errLatch[12], adc_9[1]);		
printf(" 10   00x%08x   00x%08x     00x%08x \n", Mon6[13], errLatch[13], adc_9[3]);	
printf(" 11   00x%08x   00x%08x     00x%08x \n", Mon11[1], errLatch[14], adc_9[5]);		
printf(" 12   00x%08x   00x%08x     00x%08x \n", Mon11[4], errLatch[15], adc_9[7]);	 
*/
/*
		Cosmos::ArrayOfOctet sft_cfg(2);
		pwrCmd.setGpio(hwc, 0x4D); // Set Extended address 4D Sftw enable cfg
		pwrEep.readArr(hwc, 0x95, sft_cfg); // Do a block read of 8 bytes + count
		printf(" Software Configuration reg 0x4D \n");
			printf("  %x : ", sft_cfg[1] );
*/



//		cout << "Power Monitor stats = " <<   << endl;
		pwrCmd.setGpio(hwc, 0x98); // Enable extended access
		pwrCmd.setGpio(hwc, 0x9B); // Disable Eeprom Access.
	  } // Itr.atEnd
	} //if Valid
  else cout << "Power Monitor stats Resource not valid" << endl  << endl;
	
  }// using sim
  return pwr;
}


// --------------------------------------
// reading and writing cafile to flash
// --------------------------------------

// ----------------Support Functions -------------
bool fileExist(const std::string &fileName)
{
	struct stat dmyData;
	int result = stat (fileName.c_str(), &dmyData);
	return result == 0;
}


 unsigned calculateChecksum(std::string filename)
{

  string combined;
  std::stringstream stream; 
  unsigned value = 0; 
  combined = "cat " + filename + " |cksum|cut -d ' ' " + " -f1 >/tmp/rfnh_cksum\n";
  system(combined.c_str());
  unsigned sizeOfCkSumFile;
  FILE* rfnh_cksum_file = fopen("/tmp/rfnh_cksum", "r" );
  if( NULL != rfnh_cksum_file)
  { 
    fseek(rfnh_cksum_file, 0, SEEK_END);
    sizeOfCkSumFile = ftell(rfnh_cksum_file);
    rewind(rfnh_cksum_file);  
    char cksum[sizeOfCkSumFile];
    memset(cksum, 0, sizeof(cksum));
    size_t len = fread(cksum, sizeof(char), sizeof(cksum), rfnh_cksum_file);
    stream <<  cksum;
    stream >> value;
  }
  return value;
}   
    

#define MAX_CKSUM 12
#define HEADER_SIZE sizeof(int64_t) 
#define SEG_SIZE = 1024 * 64 // 64K
#define MAX_FLASH_SIZE = 1024 * 1024 * 12



bool ClearNighthawkCalfactorsFromFlash(unsigned slot )
{
bool calStatus = false;
  if(!using_sim){
	bool valid;
	string idValue;
	std::stringstream stream, idStream;
	stream << "Slot" << slot;
    cout << "*****************Inside ClearNighthawkCalfactorsFromFlash *********************" << endl;
	Core::Resource rsrc(stream.str(), &valid);  
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	if(valid){
	  Core::SlotRsrcIter rItr(rsrc);
	  if(!rItr.atEnd()){
		Core::Instrument &instr(rItr.getInstrument());
		Core::Eeprom &nighthawkcalStorage = instr.getCalStorage();
        // Get the size of data that was written to flash
        int64_t len = MAX_CKSUM + HEADER_SIZE;
        unsigned char readCalSize[len];
        nighthawkcalStorage.read(hwc, 0, readCalSize, len);
        std::stringstream readBack;
        std::string readBackValue;
        cout << " readCalSize" << "  ";
        for(int idx = 0; idx <HEADER_SIZE; idx++)
          readBack << dec <<  readCalSize[idx] ;

        readBackValue = readBack.str();
        cout << "readBackValue = " << readBackValue << endl;
        char* pEnd;
        int64_t testReadCalSize = strtoll(readBackValue.c_str(), &pEnd, 10);
        double segmentSize = 1024 * 64;

        // the bufsize needs to be on 65k segments
        signed int clearBufSize = (int64_t)((ceil((double)testReadCalSize / (double)segmentSize)) * segmentSize);
        // ok lets clear it
        nighthawkcalStorage.clear(hwc, 0, clearBufSize);
        usecWait(NHDelayIOTime*200);
        calStatus = true;
      }
    }
  }
return calStatus;
}



bool ReadNighthawkCalfactorsFromFlash(unsigned slot, std::string filename )
{
  cout << "*****************Inside ReadNighthawkCalfactorsFromFlash *********************" << endl;
  bool calStatus = false;
  LTXC::Cosmos::CpuTickTime startTime;
  // if the file exists lets do a check sum if it doesnt match we will back it up and 
  // create a new file using the data from flash.
  LTXC::Core::Eeprom *nighthawkcalStorage = 0;

  // first we read the size of the cal file that we wrote to flash
  std::stringstream stream;
  stream << "Slot" << GetNHBrickSlot(slot);
  bool valid;
  LTXC::Core::Resource rsrc(stream.str(), &valid);  
  LTXC::Core::HWContext &hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext());
  int64_t sizeOfCalFile = 0;
  int64_t  calflashSize = 0; 
  unsigned calflashCkSum = 0;
  int len = HEADER_SIZE + MAX_CKSUM;

  if ( valid )
  {
    LTXC::Core::SlotRsrcIter rItr(rsrc);
    if ( !rItr.atEnd() )
    {
      LTXC::Core::Instrument &instr(rItr.getInstrument());
      nighthawkcalStorage = &instr.getCalStorage();
      unsigned char readCalSizeCkSum[len];
      memset(readCalSizeCkSum, 0, sizeof(readCalSizeCkSum));
      nighthawkcalStorage->read(hwc, 0, readCalSizeCkSum,len );
      std::stringstream readBack, readBackCkSum;
      std::string readBackValue;

      for ( int idx = 0; idx < HEADER_SIZE; idx++ )
      {
        readBack << dec <<  readCalSizeCkSum[idx] ;
      }
      readBack >> readBackValue;
      char* pEnd;
      calflashSize = strtoll(readBackValue.c_str(), &pEnd, 10 ); // 10 is the base
      
      for ( int idx = HEADER_SIZE; idx < len; idx++ )
      {
        readBackCkSum << std::hex <<  readCalSizeCkSum[idx] ;
      }      
      readBackCkSum >> readBackValue;  
      
      char* pEnd2;      
      calflashCkSum = strtoll(readBackValue.c_str(), &pEnd, 10 );  // 10 is the base
    }
  } // if valid
  
  if ( 0 ==  calflashSize )
  {
    cout << "Flash is empty" << endl;
    calStatus = false;
    return calStatus;
  }
  
  // if cal file exists open file and get size 
  FILE* calfile = (fileExist(filename)) ? fopen(filename.c_str(), "r" ) : NULL;
  if (  NULL != calfile )
  {
    // check size
    fseek(calfile, 0, SEEK_END);
    sizeOfCalFile = ftell(calfile);
    rewind(calfile);   

    bool checkSumPass = false;
    if ( sizeOfCalFile == calflashSize )
    {
      // perform check sum start at offset 4 because of the file size we wrote to the flash

      unsigned checksum = 0;
      checksum = calculateChecksum(filename.c_str());
    
      if(checksum == calflashCkSum)      
        checkSumPass = true;
      else
      {
        cout << std::dec << "sizeOfCalFile = " << sizeOfCalFile << "\n";    
        cout << std::hex << "Check sum of file = " << checksum << "\n";        
        cout << std::hex << "Check sum in eeprom = " << calflashCkSum << "\n";          
      }
 
      if ( checkSumPass )
      {
        cout << "RFNH checksum passed leave file as is " << endl;
        calStatus = true;
        return calStatus;
      }
    }
    cout << "RFNH checksum failed retrieve file out of flash " << endl;
    // the cal file size or checksum failed so we need to backup current file and read from flash
    if ( calfile ) fclose (calfile); // close the file for reading
    std::string backupFile;
    std::stringstream stream2;

    backupFile = filename + "_backup";
    cout << "Failed checksum moving file: " << filename << " to " << backupFile << endl;
    rename(filename.c_str(), backupFile.c_str()); 
  } // if calfile != null

  if(nighthawkcalStorage)
  {
    signed int flashSize = calflashSize + HEADER_SIZE + MAX_CKSUM;
   
    signed int maxWriteSize = 1024 * 64 * 6;
    signed int writeBuf = 0;

    unsigned char readCalFactorsFromFlash[calflashSize];
    unsigned char readFullFlash[flashSize];
    nighthawkcalStorage->read(hwc, 0, readFullFlash, flashSize);

    for(int idx = 0; idx < calflashSize; idx++){
      readCalFactorsFromFlash[idx] = readFullFlash[idx + (MAX_CKSUM + HEADER_SIZE)];
    }

	FILE* newCalFile = fopen(filename.c_str(), "w" );
	if (  NULL != newCalFile )
	{
		unsigned int bytesWritten3 = fwrite(&readCalFactorsFromFlash, 1, calflashSize, newCalFile); 
		//cout << "bytesWritten to " <<filename.c_str() <<" = " <<  bytesWritten3 << endl;
		fclose(newCalFile);
		calStatus=true;
	}
	else
	{
		std::stringstream err;
		err << "NightHawk brick in Slot " << GetNHBrickSlot(slot) << " cannot store calibration data to file " << filename.c_str() << ". NighHawk may be uncalibrated. " << endl;
		UTL_ReportError (UTL_ERR_GENERIC_WARNING, err.str().c_str());
		cout << err.str() << endl;
	}
  }
  else cout << "Access to flash memory failed" << endl;

  cout << "Finished Reading calfactors" << endl;
  LTXC::Cosmos::CpuTickTime endLoadTime;
  cout << "Time to readCalData and write binary file= "<<LTXC::Cosmos::SecondsValue(endLoadTime.time(startTime)) <<std::endl;

  return calStatus;
}


bool WriteNighthawkCalfactorsToFlash(unsigned slot, std::string filename )
{
  cout << "*****************Inside WriteNighthawkCalfactorsToFlash *********************" << endl;
  bool calStatus = false;
 
  FILE* calfile = fopen(filename.c_str(), "r" );
  if ( NULL == calfile )
  {
    cout << " ERROR: File doesnt exist: " << filename << endl;
    return calStatus; 
  }
  fseek(calfile, 0, SEEK_END);
  uint64_t sizeOfCalFile = ftell(calfile);
  rewind(calfile);

  unsigned checksum = 0;
  checksum = calculateChecksum(filename.c_str());
  
  //cout << std::dec << "sizeOfCalFile = " << sizeOfCalFile << "\n";    
  //cout << std::hex << "Check sum = " << checksum << "\n";  

  uint64_t tmpFileSize = sizeOfCalFile + HEADER_SIZE + MAX_CKSUM; // add space to the fileSize to write the size and Date to flash
  // forcing writeBufSize to be on a 64K segment boundry
  uint64_t segmentSize = 1024 * 64;
  uint64_t writeBufSize = (uint64_t)((ceil((double)tmpFileSize / (double)segmentSize)) * segmentSize);
  //cout << "After calculation of writeBufSize = " << writeBufSize << endl;
  if ( (writeBufSize % segmentSize)!=0 )
  {
    calStatus = false;
    cout << "writeBufSize is not on the segment size boundry" << endl;
    return calStatus;
  }

  // make sure the file size is less than 12Meg
  if ( (1024 * 1024 * 12) <= tmpFileSize )
  {
    cout << "ERROR: Calfile size (" << std::dec << sizeOfCalFile <<") too large for flash"  << endl;
    fclose (calfile);
    calStatus = true;
    return calStatus;
  }

  std::stringstream stream;
  stream << "Slot" << GetNHBrickSlot(slot);
  bool valid;
  LTXC::Core::Resource rsrc(stream.str(), &valid);  
  LTXC::Core::HWContext &hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext());

  if ( valid )
  {
    LTXC::Core::SlotRsrcIter rItr(rsrc);
    if ( !rItr.atEnd() )
    {
      LTXC::Core::Instrument &instr(rItr.getInstrument());
      LTXC::Core::Eeprom &nighthawkcalStorage = instr.getCalStorage();

      // we will create a check sum to store in flash to determine if we need to copy a new file from the EEPROM to 
      // opt/ltx_nic/calfiles
      
      
      // Because we need to write in 64k segments we need to stuff the file size into the data
      std::stringstream stringstream;
      std::string value;
      stringstream <<  sizeOfCalFile << ' ' << checksum;
      value = stringstream.str();

      int len = HEADER_SIZE + MAX_CKSUM;
      //cout << std::dec << " len = " << len << " HEADER_SIZE = " << HEADER_SIZE <<" MAX_CKSUM = "<< MAX_CKSUM <<"\n";

	  unsigned char* dataToWriteToFlash = (unsigned char *)malloc(writeBufSize);
	  if (!dataToWriteToFlash)
	  {
		  cout<<"Error allocating space for flash data"<<endl;
		  calStatus = true;
		  return calStatus;
	  }

      for (int i = 0; i < len; ++i )
      {
		  if (i < value.length())
			  dataToWriteToFlash[i] = value[i];    
		  else
			  dataToWriteToFlash[i] = 0x0b;
      }

	  std::stringstream dataStream(std::stringstream::binary);

      fread(&dataToWriteToFlash[len], 1, sizeOfCalFile, calfile); // read data from calfile into flash data structure
     
      for ( signed int fileOffset = 0; fileOffset < writeBufSize; )  // fileOffset it the placemarker of the file
      {
        LTXC::Cosmos::CpuTickTime startTime;
        nighthawkcalStorage.write(hwc, fileOffset, dataToWriteToFlash, writeBufSize);
        // -----  Reporting the time it took to write to flash --------
        LTXC::Cosmos::CpuTickTime endLoadTime;
        cout << "Time to writeCalData = "<<LTXC::Cosmos::SecondsValue(endLoadTime.time(startTime)) << endl;
        fileOffset += writeBufSize;
        calStatus = true;
      }   

	  if(dataToWriteToFlash) free(dataToWriteToFlash);
	} //rItr
  }// if valid
  if ( calfile ) fclose (calfile);

  cout << endl << endl;

  return calStatus;
}





struct timespec timers[10];

/*****************************************
 * nanoWait
 **************************************/
void nanoWait(unsigned nsec){
  bool done=false;
  struct timespec start,end;

  clock_gettime(CLOCK_MONOTONIC, &start);
  while(!done){
    clock_gettime(CLOCK_MONOTONIC, &end);
    if((end.tv_nsec-start.tv_nsec)>=nsec)
      done=true;
    if(end.tv_nsec<start.tv_nsec){
      if(end.tv_nsec >=nsec)
	done=true;
    }
  }
}
/*******************************************
 * usecWait
 *****************************************/
void usecWait(unsigned usec){
  nanoWait(usec*1000);
}
/*******************************************
 * msecWait
 ******************************************/
void msecWait(unsigned msec){
  struct timespec slp;

  if(msec<=10)//Less than a kernel time tick
    nanoWait(msec*1000000);//We'll do it
  else{ //Else Let the kernel do it
  slp.tv_sec=0;
  slp.tv_nsec=msec * 1000000;
  nanosleep(&slp,NULL);
  }
}

