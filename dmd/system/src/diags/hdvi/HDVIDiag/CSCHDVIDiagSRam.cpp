//Linux Style EOL
#ifdef WIN32
#include <windows.h>
#define  strcasecmp  stricmp
#else
#include <unistd.h>
#endif

#include <string>
#include "CSCHDVIDiagSRam.h"
#include "PhxUtils.h"

#define VERIFYREG(reg, hexexp, hexread) \
{ \
	if((hexread != hexexp) && (iFailCount<20)){ \
	iFailCount++; \
	teResult = (teTaskResult)ReportMsrmntResultOSI( \
					getTestID(iSubTestNumber + (csc::UINT32)hexexp), \
					getCurrentTaskName(), \
					U_HEX32, \
					(csc::UINT32)hexexp, 	\
					(csc::UINT32)hexread,	\
					(csc::UINT32)hexexp, 	\
					""); } \
	else  teResult = keTR_PASSED; \
	if(teResult == keTR_FAILED) \
		pass = bank_passed = false; \
	ReportMsrmntResult(teResult); \
}

#define VERIFYREG2(reg, hexexp, hexread) \
{ \
	inst()->readReg(slot(), reg, hexread); \
	if((hexread != hexexp) && (iFailCount<20)){ \
		iFailCount++; \
	teResult = (teTaskResult)ReportMsrmntResultOSI( \
					getTestID(iSubTestNumber++), \
					getCurrentTaskName(), \
					U_HEX32, \
					(csc::UINT32)hexexp, 	\
					(csc::UINT32)hexread,	\
					(csc::UINT32)hexexp, 	\
					""); } \
	else  teResult = keTR_PASSED; \
	if(teResult == keTR_FAILED) \
		pass = bank_passed = false; \
	ReportMsrmntResult(teResult); \
}

//version stuff
#define __CSCHDVIVERSION "$Rev: 855 $"

extern DiagRegistry localRegistry[];

std::string HDVIDiagSRAM::getBuildDate()
{
	return __DATE__;
}

std::string HDVIDiagSRAM::getBuildTime()
{
	return __TIME__;
}

csc::UINT32 HDVIDiagSRAM::getVersion()
{
	std::string strrev = __CSCHDVIVERSION;
	strrev = strrev.substr(5);
	return atol(strrev.c_str());
}

std::string HDVIDiagFLASH::getBuildDate()
{
	return __DATE__;
}

std::string HDVIDiagFLASH::getBuildTime()
{
	return __TIME__;
}

csc::UINT32 HDVIDiagFLASH::getVersion()
{
	std::string strrev = __CSCHDVIVERSION;
	strrev = strrev.substr(5);
	return atol(strrev.c_str());
}

using namespace std;

#include <sys/time.h>

void HDVIDiagSRAM::UpdateCharParams()
{
}

bool HDVIDiagSRAM::test()
{
	bool pass = true;
	bool bank_passed;
	char errmsg[500];
	bool busy;
	int iSubTestNumber=0;
	int iFailCount=0;
	teTaskResult teResult;

	const csc::UINT32 BANK_SIZE = 0x10000; // 0x0000 ... 0xFFFF address range per bank, 18 bits
	csc::UINT32 data_Walking1[BANK_SIZE];
	csc::UINT32 data_Walking0[BANK_SIZE];
	csc::UINT32 data_CheckerBoard_Odd[BANK_SIZE];
	csc::UINT32 data_CheckerBoard_Even[BANK_SIZE];

	csc::UINT32 resultData[BANK_SIZE];

	const char *testName = "Check SRAM";
	m_dlog->useRegistry(localRegistry);
	setCurrentTaskName(testName);
	m_dlog->DLogTestTitle(testName);


	// fill walking 1 data
	for(csc::UINT32 i = 0; i < BANK_SIZE; ++i)
	{
		data_Walking1[i] = 1 << (i%18);
	}

	// fill walking 0 data
	for(csc::UINT32 i = 0; i < BANK_SIZE; ++i)
	{
		data_Walking0[i] = ~(1 << (i%18)) & 0x3FFFF;
	}

	// fill checkerboard odd data
	for(csc::UINT32 i = 0; i < BANK_SIZE; ++i)
	{
		data_CheckerBoard_Odd[i] = (i%2) ? 0x15555 : 0x2AAAA;
	}

	// fill checkerboard even data
	for(csc::UINT32 i = 0; i < BANK_SIZE; ++i)
	{
		data_CheckerBoard_Even[i] = (i%2) ? 0x2AAAA : 0x15555;
	}

	for(int membank = 0; membank < 8; ++membank)
	{
		sprintf(errmsg, "Checking memory bank %d...", membank);
		m_dlog->DLogTestMessage(1, errmsg);

		bank_passed = true;

		inst()->isBusy(sig(), busy);
		while(busy)
		{
			PhxUtils::DmdBus_waitMicroSecDly(slot(), 100);
			inst()->isBusy(sig(), busy);
		}

		// select the memory bank to use
		inst()->writeReg(slot(), CSCHDVI_IC_MemoryBankSelect, 0x80 | membank);

		inst()->isBusy(sig(), busy);
		while(busy)
		{
			PhxUtils::DmdBus_waitMicroSecDly(slot(), 100);
			inst()->isBusy(sig(), busy);
		}

		inst()->burstWrite(slot(), CSCHDVI_IC_GROUP_Data, BANK_SIZE, &data_Walking1[0]);

		inst()->isBusy(sig(), busy);
		while(busy)
		{
			PhxUtils::DmdBus_waitMicroSecDly(slot(), 100);
			inst()->isBusy(sig(), busy);
		}

		inst()->burstRead(slot(), CSCHDVI_IC_GROUP_Data, BANK_SIZE, &resultData[0]);

		inst()->isBusy(sig(), busy);
		while(busy)
		{
			PhxUtils::DmdBus_waitMicroSecDly(slot(), 100);
			inst()->isBusy(sig(), busy);
		}

		for(csc::UINT32 memloc = 0; memloc < BANK_SIZE; ++memloc)
		{
			VERIFYREG(CSCHDVI_IC_GROUP_Data | memloc, data_Walking1[memloc], resultData[memloc])
		}

		inst()->isBusy(sig(), busy);
		while(busy)
		{
			PhxUtils::DmdBus_waitMicroSecDly(slot(), 100);
			inst()->isBusy(sig(), busy);
		}

		// check with walking 0
		inst()->burstWrite(slot(), CSCHDVI_IC_GROUP_Data, BANK_SIZE, &data_Walking0[0]);

		inst()->isBusy(sig(), busy);
		while(busy)
		{
			PhxUtils::DmdBus_waitMicroSecDly(slot(), 100);
			inst()->isBusy(sig(), busy);
		}

		inst()->burstRead(slot(), CSCHDVI_IC_GROUP_Data, BANK_SIZE, &resultData[0]);

		inst()->isBusy(sig(), busy);
		while(busy)
		{
			PhxUtils::DmdBus_waitMicroSecDly(slot(), 100);
			inst()->isBusy(sig(), busy);
		}

		for(csc::UINT32 memloc = 0; memloc < BANK_SIZE; ++memloc)
		{
			VERIFYREG(CSCHDVI_IC_GROUP_Data | memloc, data_Walking0[memloc], resultData[memloc])
		}

		inst()->isBusy(sig(), busy);
		while(busy)
		{
			PhxUtils::DmdBus_waitMicroSecDly(slot(), 100);
			inst()->isBusy(sig(), busy);
		}

		// check with checkerboard Odd
		inst()->burstWrite(slot(), CSCHDVI_IC_GROUP_Data, BANK_SIZE, &data_CheckerBoard_Odd[0]);

		inst()->isBusy(sig(), busy);
		while(busy)
		{
			PhxUtils::DmdBus_waitMicroSecDly(slot(), 100);
			inst()->isBusy(sig(), busy);
		}

		inst()->burstRead(slot(), CSCHDVI_IC_GROUP_Data, BANK_SIZE, &resultData[0]);

		inst()->isBusy(sig(), busy);
		while(busy)
		{
			PhxUtils::DmdBus_waitMicroSecDly(slot(), 100);
			inst()->isBusy(sig(), busy);
		}

		for(csc::UINT32 memloc = 0; memloc < BANK_SIZE; ++memloc)
		{
			VERIFYREG(CSCHDVI_IC_GROUP_Data | memloc, data_CheckerBoard_Odd[memloc], resultData[memloc])
		}

		inst()->isBusy(sig(), busy);
		while(busy)
		{
			PhxUtils::DmdBus_waitMicroSecDly(slot(), 100);
			inst()->isBusy(sig(), busy);
		}

		// check with checkerboard Even
		inst()->burstWrite(slot(), CSCHDVI_IC_GROUP_Data, BANK_SIZE, &data_CheckerBoard_Even[0]);

		inst()->isBusy(sig(), busy);
		while(busy)
		{
			PhxUtils::DmdBus_waitMicroSecDly(slot(), 100);
			inst()->isBusy(sig(), busy);
		}

		inst()->burstRead(slot(), CSCHDVI_IC_GROUP_Data, BANK_SIZE, &resultData[0]);

		inst()->isBusy(sig(), busy);
		while(busy)
		{
			PhxUtils::DmdBus_waitMicroSecDly(slot(), 100);
			inst()->isBusy(sig(), busy);
		}

		for(csc::UINT32 memloc = 0; memloc < BANK_SIZE; ++memloc)
		{
			VERIFYREG(CSCHDVI_IC_GROUP_Data | memloc, data_CheckerBoard_Even[memloc], resultData[memloc])
		}
	}

	if(!iFailCount)
	{
		   m_dlog->DLog(getTestID(0), getCurrentTaskName(),
						0, 0, 0, U_INT, "",
						DiagSupportLib::GetSlotNumber(), channel());
	}

	if(!pass)
	{
		setFail();
	}

	return pass;
}

void HDVIDiagFLASH::UpdateCharParams()
{
}

bool HDVIDiagFLASH::test()
{
	bool pass = true;
	bool bank_passed;
	csc::UINT32 hexread;
	char errmsg[500];
	int iSubTestNumber=0;
	int iFailCount=0;
	teTaskResult teResult;

	const csc::UINT32 BANK_SIZE = 20; // 0x10000 // 0x0000 ... 0xFFFF address range per bank, 16 bits
	const csc::UINT32 signature = 0xA5A5; // 16 bits

	csc::UINT32 data_Walking1[BANK_SIZE];
	csc::UINT32 data_Walking0[BANK_SIZE];
	csc::UINT32 data_CheckerBoard_Odd[BANK_SIZE];
	csc::UINT32 data_CheckerBoard_Even[BANK_SIZE];

	csc::UINT32 resultData[BANK_SIZE];

	csc::UINT32 backup_bank0[BANK_SIZE];
	csc::UINT32 backup_bank1[BANK_SIZE];

	setCurrentTaskName("Check FLASH");
	m_dlog->DLogTestTitle(getCurrentTaskName());

	// fill walking 1 data
	for(csc::UINT32 i = 0; i < BANK_SIZE; ++i)
	{
		data_Walking1[i] = 1 << (i%16);
	}

	// fill walking 0 data
	for(csc::UINT32 i = 0; i < BANK_SIZE; ++i)
	{
		data_Walking0[i] = ~(1 << (i%18)) & 0x0FFFF;
	}

	// fill checkerboard odd data
	for(csc::UINT32 i = 0; i < BANK_SIZE; ++i)
	{
		data_CheckerBoard_Odd[i] = (i%2) ? 0x5555 : 0xAAAA;
	}

	// fill checkerboard even data
	for(csc::UINT32 i = 0; i < BANK_SIZE; ++i)
	{
		data_CheckerBoard_Even[i] = (i%2) ? 0xAAAA : 0x5555;
	}

	// check signature of the flash. If its written the flash is already completely (production) checked once
	// if the signature cannot be found, check the flash completely. Otherwise continue with normal flash check.
	// signature is located at the last value from the second bank (0x1FFFC).

	// Put the flash in command mode
	m_dlog->DLogTestMessage(1, "Checking FLASH Command mode...");
	inst()->writeReg(slot(), CSCHDVI_IC_MemoryBankSelect, 0x100);
	PhxUtils::DmdBus_waitMicroSecDly(slot(), 10000);
	VERIFYREG2(CSCHDVI_IC_MemoryBankSelect, 0x300, hexread);

	// Check the flash status
	m_dlog->DLogTestMessage(1, "Checking FLASH status...");
	inst()->writeReg(slot(), CSCHDVI_IC_GROUP_Data, 0x90);
	PhxUtils::DmdBus_waitMicroSecDly(slot(), 100);
	VERIFYREG2(CSCHDVI_IC_GROUP_Data + 0x00, 0x89, hexread);
	VERIFYREG2(CSCHDVI_IC_GROUP_Data + 0x04, 0x18, hexread);
	VERIFYREG2(CSCHDVI_IC_GROUP_Data + 0x08, 0x00, hexread);

	// Check the flash ID's
	m_dlog->DLogTestMessage(1, "Checking FLASH ID's...");
	inst()->writeReg(slot(), CSCHDVI_IC_GROUP_Data, 0x98);
	PhxUtils::DmdBus_waitMicroSecDly(slot(), 100);
	VERIFYREG2(CSCHDVI_IC_GROUP_Data + 0x40, 0x51, hexread);
	VERIFYREG2(CSCHDVI_IC_GROUP_Data + 0x44, 0x52, hexread);
	VERIFYREG2(CSCHDVI_IC_GROUP_Data + 0x48, 0x59, hexread);
	VERIFYREG2(CSCHDVI_IC_GROUP_Data + 0x4C, 0x01, hexread);

	// first create a local copy of the first and second bank. these banks contains all the calibration data
	// (and disable the command mode)
	inst()->writeReg(slot(), CSCHDVI_IC_MemoryBankSelect, 0x0);
	inst()->burstRead(slot(), CSCHDVI_IC_GROUP_Data, BANK_SIZE, &backup_bank0[0]);
	inst()->writeReg(slot(), CSCHDVI_IC_MemoryBankSelect, 0x1);
	inst()->burstRead(slot(), CSCHDVI_IC_GROUP_Data, BANK_SIZE, &backup_bank1[0]);

	// select the memory bank to use
	inst()->writeReg(slot(), CSCHDVI_IC_MemoryBankSelect, 0x1);
	inst()->readReg(slot(), CSCHDVI_IC_GROUP_Data | 0xFFFF, hexread);

	if(hexread != signature)    // check signature
	{
		m_dlog->DLogTestMessage(1, "Checking FLASH for the first time");

		for(int membank = 0; membank < 128; ++membank)
		{
			// Put in command mode for the selected block
			sprintf(errmsg, "Checking Bank %d...", membank);
			m_dlog->DLogTestMessage(1, errmsg);

			if(!eraseFlash(membank))
			{
				sprintf(errmsg, "Fatal error, could not erase flash for bank %d. Aborting", membank);
				m_dlog->DLogFailMessage(DiagSupportLib::GetSlotNumber(), 0, 0, getCurrentTaskName(), errmsg);
				setFail();
				return 1;
			}

			// select the flash memory bank
			inst()->writeReg(slot(), CSCHDVI_IC_MemoryBankSelect, membank);
			PhxUtils::DmdBus_waitMicroSecDly(slot(), 10000); //any busy bit worth checking?

			// check with walking 1
			inst()->burstWrite(slot(), CSCHDVI_IC_GROUP_Data, BANK_SIZE, &data_Walking1[0]);
			PhxUtils::DmdBus_waitMicroSecDly(slot(), 10000); //any busy bit worth checking?
			inst()->burstRead(slot(), CSCHDVI_IC_GROUP_Data, BANK_SIZE, &resultData[0]);
			for(csc::UINT32 memloc = 0; memloc < BANK_SIZE; ++memloc)
			{
				VERIFYREG(CSCHDVI_IC_GROUP_Data | memloc, data_Walking1[memloc], resultData[memloc])
			}

			if(!eraseFlash(membank))
			{
				sprintf(errmsg, "Fatal error, could not erase flash for bank %d. Aborting", membank);
				m_dlog->DLogFailMessage(DiagSupportLib::GetSlotNumber(), 0, 0, getCurrentTaskName(), errmsg);
				setFail();
				return 1;
			}

			// select the flash memory bank
			inst()->writeReg(slot(), CSCHDVI_IC_MemoryBankSelect, membank);
			PhxUtils::DmdBus_waitMicroSecDly(slot(), 10000); //any busy bit worth checking?

			// check with walking 0
			inst()->burstWrite(slot(), CSCHDVI_IC_GROUP_Data, BANK_SIZE, &data_Walking0[0]);
			PhxUtils::DmdBus_waitMicroSecDly(slot(), 10000); //any busy bit worth checking?
			inst()->burstRead(slot(), CSCHDVI_IC_GROUP_Data, BANK_SIZE, &resultData[0]);
			for(csc::UINT32 memloc = 0; memloc < BANK_SIZE; ++memloc)
			{
				VERIFYREG(CSCHDVI_IC_GROUP_Data | memloc, data_Walking0[memloc], resultData[memloc])
			}

			if(!eraseFlash(membank))
			{
				sprintf(errmsg, "Fatal error, could not erase flash for bank %d. Aborting", membank);
				m_dlog->DLogFailMessage(DiagSupportLib::GetSlotNumber(), 0, 0, getCurrentTaskName(), errmsg);
				setFail();
				return 1;
			}

			// select the flash memory bank
			inst()->writeReg(slot(), CSCHDVI_IC_MemoryBankSelect, membank);
			PhxUtils::DmdBus_waitMicroSecDly(slot(), 10000); //any busy bit worth checking?

			// check with checkerboard Odd
			inst()->burstWrite(slot(), CSCHDVI_IC_GROUP_Data, BANK_SIZE, &data_CheckerBoard_Odd[0]);
			PhxUtils::DmdBus_waitMicroSecDly(slot(), 10000); //any busy bit worth checking?
			inst()->burstRead(slot(), CSCHDVI_IC_GROUP_Data, BANK_SIZE, &resultData[0]);
			for(csc::UINT32 memloc = 0; memloc < BANK_SIZE; ++memloc)
			{
				VERIFYREG(CSCHDVI_IC_GROUP_Data | memloc, data_CheckerBoard_Odd[memloc], resultData[memloc])
			}

			if(!eraseFlash(membank))
			{
				sprintf(errmsg, "Fatal error, could not erase flash for bank %d. Aborting", membank);
				m_dlog->DLogFailMessage(DiagSupportLib::GetSlotNumber(), 0, 0, getCurrentTaskName(), errmsg);
				setFail();
				return 1;
			}

			// select the flash memory bank
			inst()->writeReg(slot(), CSCHDVI_IC_MemoryBankSelect, membank);
			PhxUtils::DmdBus_waitMicroSecDly(slot(), 10000); //any busy bit worth checking?

			// check with checkerboard Even
			inst()->burstWrite(slot(), CSCHDVI_IC_GROUP_Data, BANK_SIZE, &data_CheckerBoard_Even[0]);
			PhxUtils::DmdBus_waitMicroSecDly(slot(), 10000); //any busy bit worth checking?
			inst()->burstRead(slot(), CSCHDVI_IC_GROUP_Data, BANK_SIZE, &resultData[0]);
			for(csc::UINT32 memloc = 0; memloc < BANK_SIZE; ++memloc)
			{
				VERIFYREG(CSCHDVI_IC_GROUP_Data | memloc, data_CheckerBoard_Even[memloc], resultData[memloc])
			}

			if(!eraseFlash(membank))
			{
				sprintf(errmsg, "Fatal error, could not erase flash for bank %d. Aborting", membank);
				m_dlog->DLogFailMessage(DiagSupportLib::GetSlotNumber(), 0, 0, getCurrentTaskName(), errmsg);
				setFail();
				return 1;
			}
		}

		// Write signature
		inst()->writeReg(slot(), CSCHDVI_IC_MemoryBankSelect, 0x1);
		PhxUtils::DmdBus_waitMicroSecDly(slot(), 10000);
		inst()->writeReg(slot(), CSCHDVI_IC_GROUP_Data | 0xFFFF, signature);
	}

	// proceed with the normal check.
	// this check consists of forcing the cal values to be loaded from the flash
	// after they are loaded, compare the loaded cal tables with the one from flash

	// restore first and second bank
	inst()->writeReg(slot(), CSCHDVI_IC_MemoryBankSelect, 0x0);
	inst()->burstWrite(slot(), CSCHDVI_IC_GROUP_Data, BANK_SIZE, &backup_bank0[0]);
	inst()->writeReg(slot(), CSCHDVI_IC_MemoryBankSelect, 0x1);
	inst()->burstWrite(slot(), CSCHDVI_IC_GROUP_Data, BANK_SIZE, &backup_bank1[0]);

	if(!pass)
	{
		setFail();
	}

	return pass;
}

bool HDVIDiagFLASH::eraseFlash(int membank)
{
	int iTimeout;
	csc::UINT32 hexread;

	inst()->writeReg(slot(), CSCHDVI_IC_MemoryBankSelect, 0x100 | membank);

	iTimeout = 5000;
	inst()->readReg(slot(), CSCHDVI_IC_MemoryBankSelect, hexread);
	while((hexread != (csc::UINT32)(0x300 | membank)) && (iTimeout>0))
	{
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 1); // wait 1ms
		iTimeout--;
		inst()->readReg(slot(), CSCHDVI_IC_MemoryBankSelect, hexread);
	}
	if(hexread != (csc::UINT32)(0x0300 | membank))
	{
		return false;
	}

	// erase the memory bank
	inst()->writeReg(slot(),CSCHDVI_IC_GROUP_Data, 0x20);  // Block Erase
	inst()->writeReg(slot(),CSCHDVI_IC_GROUP_Data, 0xD0);  // confirm erase

	iTimeout = 5000;
	inst()->readReg(slot(), CSCHDVI_IC_MemoryBankSelect, hexread);
	while((hexread != (csc::UINT32)(0x300 | membank)) && (iTimeout>0))
	{
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 10); // wait 10ms
		iTimeout--;
		inst()->readReg(slot(), CSCHDVI_IC_MemoryBankSelect, hexread);
	}

	if(hexread != (csc::UINT32)(0x0300 | membank))
	{
		return false;
	}

	return true;
}
