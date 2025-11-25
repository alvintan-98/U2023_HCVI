/*************************************************************************\    
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "NightHawkCPLDModule.h" // 1st include to assure can compile standalone.
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/manager/InstrumentTable.h"
#include "instrument_generic/generic/Instrument.h"

#include <cmath>

using namespace LTXC;
using namespace Core;
using ICpiSupport::NightHawkCPLDModule;
using ICpiSupport::NightHawkUFM;
using ICpiSupport::NightHawkIDUFM;

#define CPIN_BUS_INDEX 1
#define DIN_OFFSET 4
#define DOUT_OFFSET 8
#define NHDelayIOTime 10    //10uSec
#define EepRawSize 256

//-------------------------------------------------------------------------------------------------------------------------------------------------------------
// NightHawkUFM::WriteNHRegister
//-------------------------------------------------------------------------------------------------------------------------------------------------------------
void NightHawkUFM::WriteNHRegister(HWContext& hc, unsigned addr, unsigned value, bool delay)
{
	if (!(hc.isSimMode()))
	{
		Register& reg(hc.getRegister());
		Instrument *instr(TesterBus::InstrumentTable::getInstrumentTable().getInstrument(getInstrInfo().getSlotId()));
		if (instr)
		{
			reg.setRegisterBus(instr->getRegisterBusByIndex(CPIN_BUS_INDEX));
            reg.write(addr, value);
            if(delay)
			    usecWait(NHDelayIOTime);
        }
    }
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------
// NightHawkUFM::ReadNHFRegister
//-------------------------------------------------------------------------------------------------------------------------------------------------------------
unsigned NightHawkUFM::ReadNHRegister(HWContext& hc, unsigned addr)
{
    unsigned value=0;
    
	if (!(hc.isSimMode()))
	{
		Register& reg(hc.getRegister());
		Instrument *instr(TesterBus::InstrumentTable::getInstrumentTable().getInstrument(getInstrInfo().getSlotId()));

        if(NULL != instr)
        {
            reg.setRegisterBus(instr->getRegisterBusByIndex(CPIN_BUS_INDEX));
	        value=reg.read(addr);
        }
        else
        {
		  std::stringstream detail;
		  detail<<" no instrument found";
		  COSMOS_THROW(Cosmos::RuntimeError, "NightHawkUFM::ReadNHRegister",  detail.str());
        }
        usecWait(NHDelayIOTime);

    }
    return value;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------
// NightHawkUFM::WriteNHCpld
//-------------------------------------------------------------------------------------------------------------------------------------------------------------
void NightHawkUFM::WriteNHCpld(HWContext& hc, unsigned cpldReg, unsigned data)
{
     WriteNHRegister(hc, _cpld+DIN_OFFSET,(unsigned)((cpldReg<<16)+(data & 0xffff)), true);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------
// NightHawkUFM::ReadNHCpld
//-------------------------------------------------------------------------------------------------------------------------------------------------------------
unsigned NightHawkUFM::ReadNHCpld(HWContext& hc, unsigned cpldReg)
{
    WriteNHRegister(hc, _cpld+DIN_OFFSET, (unsigned)((cpldReg|0x20)<<16), true);
    return ReadNHRegister(hc, _cpld+DOUT_OFFSET);
}


/*****************************************
 * NightHawkUFM::nanoWait
 **************************************/
void NightHawkUFM::nanoWait(unsigned nsec)
{
  bool done=false;
  struct timespec start,end;

  clock_gettime(CLOCK_MONOTONIC, &start);
  long long nStartTime = start.tv_sec * 1e9 + start.tv_nsec;
  while(!done){
    clock_gettime(CLOCK_MONOTONIC, &end);
    long long nEndTime = end.tv_sec * 1e9 + end.tv_nsec;
    
	if (nEndTime - nStartTime > nsec)
	done = true;
  }
}
/*******************************************
 * NightHawkUFM::usecWait
 *****************************************/
void NightHawkUFM::usecWait(unsigned usec)
{
  nanoWait(usec*1000);
}

/*****************************************************
 * NightHawkUFM::WaitUFMNotBusy
 ****************************************************/
bool NightHawkUFM::WaitUFMNotBusy(HWContext& hc)
{
  unsigned ctr=0;
  unsigned status;
  
  while((status=ReadNHCpld(hc, _setup)) & 0x8000)
  {
    if(ctr++>10000) //Wait up to 1 sec
    {
      return false;
    }
    else
      nanoWait(100000); //100us
  }
  
  return true;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------
// NightHawkUFM::eRead
// returns number of bytes read
//-------------------------------------------------------------------------------------------------------------------------------------------------------------
int NightHawkUFM::eRead(HWContext& hc, int addr, unsigned char data[], int size)
{
    unsigned temp;
    unsigned CPLDRev;
    
    if (hc.isSimMode())
        return false;
  
    if(3==_nfmt)    //Dig module
    {
        CPLDRev=ReadNHCpld(hc,1); //ADC_REV_RST=0x1
        CPLDRev &= 0xff;
        if (CPLDRev<2)   //Need to turn on Oscillator in old Rev CPLD
        {
            WriteNHCpld(hc,1,0x6000);
            nanoWait(1000000000);
        }
    }

    if(!WaitUFMNotBusy(hc))
    {
	    std::stringstream detail;
	    detail<<"  UFM busy timeout error";
	    COSMOS_THROW(Cosmos::RuntimeError, "NightHawkUFM::eRead",  detail.str());
        return false;
    }

	for (short i = 0 ; i < size ; i++)
	{
        WriteNHCpld(hc, _setup, 0x2200+addr+i);  //Read request
        
        //Wait for UFM_DV (data valid)
		bool valid = false;
		int tries = 0;
		while (!valid && tries++ < 10)
        {
			valid = ReadNHCpld(hc, _setup) & 0x4000;
            nanoWait(10000);
        }

		if (!valid)
        {
    	    std::stringstream detail;
    	    detail<<"  UFM data valid timeout error";
    	    COSMOS_THROW(Cosmos::RuntimeError, "NightHawkUFM::eRead",  detail.str());
            return i;
        }

        switch(_nfmt)
        {
            case 1: //Src and Msr modules use this format
                temp = ReadNHCpld(hc, _rdat);
                data[i]=(char)((temp&0xff00)>>8);
                break;
            case 2: //Synth module uses this format
            case 3: //Dig module uses this format
                temp = ReadNHCpld(hc, _rdat);
                data[i]=(char)(temp&0xff);
                break;
            default:
                break;
        }
	}

    if(3==_nfmt)    //Dig module
    {
        if (CPLDRev<2)   //Need to turn off Oscillator in old Rev CPLD
            WriteNHCpld(hc,0x1,0x4000);
    }
    
	return size; 
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------
// NightHawkUFM::eWrite
//-------------------------------------------------------------------------------------------------------------------------------------------------------------
int NightHawkUFM::eWrite(HWContext& hc, int addr, const unsigned char data[], int size, bool preClear, bool byPage)
{

    unsigned CPLDRev;

	if (hc.isSimMode())
        return false;

    if(3==_nfmt)    //Dig module
    {
        CPLDRev=ReadNHCpld(hc,1); //ADC_REV_RST=0x1
        CPLDRev &= 0xff;
        if (CPLDRev<2)   //Need to turn on Oscillator in old Rev CPLD
        {
            WriteNHCpld(hc,1,0x6000);
    	    nanoWait(1000000000);
        }
    }


    if(!WaitUFMNotBusy(hc))
    {
   	    std::stringstream detail;
   	    detail<<"  UFM busy timeout error on entry";
   	    COSMOS_THROW(Cosmos::RuntimeError, "NightHawkUFM::eWrite",  detail.str());
        return false;
    }

	// clear eeprom
    //Erase low 256 bytes of flash
    WriteNHCpld(hc, _setup,0x0A00);

    if(!WaitUFMNotBusy(hc))
    {
	    std::stringstream detail;
   	    detail<<"  UFM busy timeout error after clear";
   	    COSMOS_THROW(Cosmos::RuntimeError, "NightHawkUFM::eWrite",  detail.str());
        return false;
    }

	for (short i = 0 ; i < size ; i++)
	{
      WriteNHCpld(hc, _wdat, data[i]);        //write data first
      WriteNHCpld(hc, _setup,0x1200+addr+i);  //then address
      if(!WaitUFMNotBusy(hc))
      {
	     std::stringstream detail;
   	     detail<<"  UFM busy timeout error during write. Index %d"<<i;
   	     COSMOS_THROW(Cosmos::RuntimeError, "NightHawkUFM::eWrite",  detail.str());
         return false;
      }
	}

    if(3==_nfmt)    //Dig module
    {
        if (CPLDRev<2)   //Need to turn off Oscillator in old Rev CPLD
            WriteNHCpld(hc,0x1,0x4000);
    }

	return size; 
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------
// NightHawkUFM::isAvailable
//-------------------------------------------------------------------------------------------------------------------------------------------------------------
bool NightHawkUFM::isAvailable(HWContext& hc)
{
	return true; 
}


//-------------------------------------------------------------------------------------------------------------------------------------------------------------
// NightHawkIDUFM::updateInstrId
//-------------------------------------------------------------------------------------------------------------------------------------------------------------
bool NightHawkIDUFM::updateInstrId(HWContext& hc)
{
	InstrumentId& id(getParentId());
	if (!(hc.isSimMode()))
	{
		// data from InstrumentId object
		std::string part;
		std::string var;
		std::string rev;
		std::string ser;

		// read from data from UFM
    	int eeSize(eeprom().getSize());
    	Cosmos::ArrayOfOctet buff(eeSize);
        
//		eeprom().read(hc, 0x0000, &buff[0], eeSize);

		// convert flash format to InstrumentId strings
		// TO BE DONE

		// update InstrumentId object
		Core::InstrumentId::Updater updater(id);
		updater.setDefault();
		updater.setPartNum(part);
		updater.setVarId(var);
		updater.setRevId(rev);
		updater.setSerialNum(ser);
		updater.setParent("NightHawk");
		updater.setPartName(part.substr(5));
	}
	return true;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------
// NightHawkIDUFM::updateEepromInfo
//-------------------------------------------------------------------------------------------------------------------------------------------------------------
void NightHawkIDUFM::updateEepromInfo(HWContext& hc, const InstrumentId& instrId)
{
	InstrumentId& id(getParentId());
	if (!(hc.isSimMode()))
	{
		// data from InstrumentId object
		std::string part = id.partName();
		std::string var = id.variationId();
		std::string rev = id.revisionId();
		std::string ser = id.serialNum();

		// convert InstrumentId strings to flash format and add to buffer
		// TO BE DONE
    	int eeSize(eeprom().getSize());
    	Cosmos::ArrayOfOctet buff(eeSize);

		// write converted string to flash as 18 byte array
//		eeprom().writeArr(hc, 0x0000, buf);
	}
}


//-------------------------------------------------------------------------------------------------------------------------------------------------------------
// NightHawkCPLDModule::NightHawkCPLDModule
//-------------------------------------------------------------------------------------------------------------------------------------------------------------
NightHawkCPLDModule::NightHawkCPLDModule(Core::InstrumentInfo& iInfo, const std::string &name, 
                                                        const unsigned int &cpldAddress,
                                                        const unsigned int &setupAddress,
                                                        const unsigned int &wdatAddress,
                                                        const unsigned int &rdatAddress,
                                                        const unsigned int &nibbleFormat):
	InstrumentModule(iInfo, name),
	_hwEeprom(iInfo, name, EepRawSize, cpldAddress, setupAddress, wdatAddress, rdatAddress, nibbleFormat),
	_idEeprom(new Core::EepromSection(_hwEeprom, name+"Id", 0, 256))
{
	_idEeprom.registerId(_modId);
    _state = Instanciated;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------
// NightHawkCPLDModule::~NightHawkCPLDModule
//-------------------------------------------------------------------------------------------------------------------------------------------------------------
NightHawkCPLDModule::~NightHawkCPLDModule()
{
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------
// NightHawkCPLDModule::validId
//-------------------------------------------------------------------------------------------------------------------------------------------------------------
bool NightHawkCPLDModule::validId(Core::HWContext& hwc)
{
//    return _hwEeprom.isAvailable(hwc);
	return true;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------
// NightHawkCPLDModule::hwProbe
//-------------------------------------------------------------------------------------------------------------------------------------------------------------
void NightHawkCPLDModule::hwProbe(Core::HWContext& hwc)
{
	if (!validId(hwc)) 
		_state = NonExistent;
	else
		_state = Instanciated;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------
// NightHawkCPLDModule::configFinalize
//-------------------------------------------------------------------------------------------------------------------------------------------------------------
void NightHawkCPLDModule::configFinalize(Core::HWContext& hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	// Do not redo if not existent first time.
//	if (_state >= ConfigError) 
//		return;

	_state = IsAlive;
	if (_idEeprom.updateInstrId(hwc)) 
		return;

	// Error reading ModuleID.
//	_state = ConfigError;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------
// NightHawkCPLDModule::findEeprom
//-------------------------------------------------------------------------------------------------------------------------------------------------------------
Core::Eeprom* NightHawkCPLDModule::findEeprom(const std::string &name, std::string *nameList)
{ 
	Cosmos::Token tok(name.c_str());
	if (tok == "Id") return &_hwEeprom;
	if (nameList && name.empty()) *nameList = "Id";
	return 0; 
}

