//Linux Style EOL


//////////////////////////////////////////////////////////////////////////////
//
// File: taskXXX.cpp
//
// Copy this file with another name (by replacing XXX with short task name)
// to add a new task to task (.so) library.
// Replace also all "XXX" below in this file.
// Do the same tith taskXXX.h.
// Change sample implenetation of RegisterTask() and RunTask() functions
// according to new task needs.
// Add this file to appropriate task library makefile.
// Do not forget to add AddTask(new taskYouTask); call to OnLoadLibrary()
// function in initYourLibrary.cpp file.
//
//////////////////////////////////////////////////////////////////////////////

#ifdef WIN32
#include <windows.h>
#define  strcasecmp  stricmp
#endif

#include <string>
#include <sys/time.h>
#include <sys/types.h>
#include <ctype.h>
#include <time.h>
#include <unistd.h>
#include <limits.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include "CSCHDVIDiagCommunication.h"
#include "PhxUtils.h"

// SPR 134559:  Enable the following #define for use by 'sprintf'
#define HEXCHECKERROR "Error: write %.8lX -> read: %.8lX"

using namespace LTXC;
using namespace std;
using namespace CSC::DMD;

//version stuff
#define __CSCHDVIVERSION "$Rev: 948 $"

extern DiagRegistry localRegistry[];

std::string HDVIDiagRecordTemperature::getBuildDate()
{
	return __DATE__;
}

std::string HDVIDiagRecordTemperature::getBuildTime()
{
	return __TIME__;
}

csc::UINT32 HDVIDiagRecordTemperature::getVersion()
{
	std::string strrev = __CSCHDVIVERSION;
	strrev = strrev.substr(5);
	return atol(strrev.c_str());
}

std::string HDVIDiagCharacterizeTemperature::getBuildDate()
{
	return __DATE__;
}

std::string HDVIDiagCharacterizeTemperature::getBuildTime()
{
	return __TIME__;
}

csc::UINT32 HDVIDiagCharacterizeTemperature::getVersion()
{
	std::string strrev = __CSCHDVIVERSION;
	strrev = strrev.substr(5);
	return atol(strrev.c_str());
}

std::string HDVIDiagCheckLocalBus::getBuildDate()
{
	return __DATE__;
}

std::string HDVIDiagCheckLocalBus::getBuildTime()
{
	return __TIME__;
}

csc::UINT32 HDVIDiagCheckLocalBus::getVersion()
{
	std::string strrev = __CSCHDVIVERSION;
	strrev = strrev.substr(5);
	return atol(strrev.c_str());
}

std::string HDVIDiagCheckHighspeedBus::getBuildDate()
{
	return __DATE__;
}

std::string HDVIDiagCheckHighspeedBus::getBuildTime()
{
	return __TIME__;
}

csc::UINT32 HDVIDiagCheckHighspeedBus::getVersion()
{
	std::string strrev = __CSCHDVIVERSION;
	strrev = strrev.substr(5);
	return atol(strrev.c_str());
}

std::string HDVIDiagCheckJupiter::getBuildDate()
{
	return __DATE__;
}

std::string HDVIDiagCheckJupiter::getBuildTime()
{
	return __TIME__;
}

csc::UINT32 HDVIDiagCheckJupiter::getVersion()
{
	std::string strrev = __CSCHDVIVERSION;
	strrev = strrev.substr(5);
	return atol(strrev.c_str());
}

std::string HDVIDiagCheckPAS::getBuildDate()
{
	return __DATE__;
}

std::string HDVIDiagCheckPAS::getBuildTime()
{
	return __TIME__;
}

csc::UINT32 HDVIDiagCheckPAS::getVersion()
{
	std::string strrev = __CSCHDVIVERSION;
	strrev = strrev.substr(5);
	return atol(strrev.c_str());
}

void HDVIDiagRecordTemperature::UpdateCharParams()
{
}

bool HDVIDiagRecordTemperature::test()
{
  bool pass = true;

  double temperatureLoLimit(0.0);
  DiagSupportLib::GetCharParameter("TemperatureLoLimit", temperatureLoLimit);
  int temperatureHiLimit(295.4);
  DiagSupportLib::GetCharParameter("TemperatureHiLimit", temperatureHiLimit);

  std::string const testName(DCVAPI::DiagSupportAPI::GetExternalName());
  m_dlog->useRegistry(localRegistry);
  setCurrentTaskName(testName.c_str());
  m_dlog->DLogTestTitle(testName.c_str());

  pass = readTemperature(temperatureLoLimit, temperatureHiLimit, getTestID(0), " temp reading");

  return pass;
}

void HDVIDiagCharacterizeTemperature::UpdateCharParams()
{
}

bool HDVIDiagCharacterizeTemperature::test()
{
  bool pass = true;
  double vforceRange(7.0);
  double iforceRange(0.256);
  double iforce(0.256);

  double const currentLoLimit(iforce - 10e-3);
  double const currentHiLimit(iforce + 10e-3);
  csc::UINT32 hexRead;

  int maxTemperatureLoops(25);
  DiagSupportLib::GetCharParameter("MaxTemperatureLoops", maxTemperatureLoops);
  double temperatureLoLimit(0.0);
  DiagSupportLib::GetCharParameter("TemperatureLoLimit", temperatureLoLimit);
  int temperatureHiLimit(295.4);
  DiagSupportLib::GetCharParameter("TemperatureHiLimit", temperatureHiLimit);

  std::string const testName(DCVAPI::DiagSupportAPI::GetExternalName());
  m_dlog->useRegistry(localRegistry);
  setCurrentTaskName(testName.c_str());
  m_dlog->DLogTestTitle(testName.c_str());

  selectAllChannels();
  // reset channel
  inst()->reset(sig(), RESET_SETTINGS);
  inst()->reset(sig(), RESET_CONNECTIONS);
  inst()->writeReg(slot(), CSCHDVI_VIS_ForceSence, 0x800A); // disconnect GDS, FA-FB, EF-FB for all channels
  PhxUtils::DmdBus_waitMicroSecDly(slot(), 50);
  inst()->readReg(slot(), CSCHDVI_VIS_ForceSence, hexRead);
  inst()->turnOff(sig());
  inst()->setGroupMode(sig(), HDVI_VIS);

  int const maxPairLoop(2);
  for (int pairIdx(0); pairIdx < maxPairLoop; ++pairIdx) {
    for(int evenChan(firstChannel()); evenChan <= lastChannel(); evenChan += 2) {
      int const oddChan(evenChan + 1);
      int const sourceChans[maxPairLoop] = {evenChan, oddChan};
      int const sinkChans  [maxPairLoop] = {oddChan, evenChan};

      int const sourceChan(sourceChans[pairIdx]);
      int const sinkChan(sinkChans[pairIdx]);
    
      // step 1: connect source/sink channel pair
      setChannel(sourceChan);
      inst()->select(sig());

      // connect GDS (bit 14), FA-FB (bit 2), and EF-FB (bit 0) for source channel
      inst()->writeReg(slot(), CSCHDVI_VIS_ForceSence, 0xC00F);
      PhxUtils::DmdBus_waitMicroSecDly(slot(), 50);
      inst()->readReg(slot(), CSCHDVI_VIS_ForceSence, hexRead);
#if 0
      std::cout << "channel=" << sourceChan
        << ", sig=" << sig()
        << ", VIS_ForceSence=0x" << std::hex << hexRead << std::dec
        << std::endl;
#endif
      inst()->turnOn(sig());

      setChannel(sinkChan);
      inst()->select(sig());

      // connect GDS (bit 14), FA-FB (bit 2), and EF-FB (bit 0) for sink channel
      inst()->writeReg(slot(), CSCHDVI_VIS_ForceSence, 0xC00F); 
      PhxUtils::DmdBus_waitMicroSecDly(slot(), 50);
      inst()->readReg(slot(), CSCHDVI_VIS_ForceSence, hexRead);
#if 0
      std::cout << "channel=" << sinkChan
        << ", sig=" << sig()
        << ", VIS_ForceSence=0x" << std::hex << hexRead << std::dec
        << std::endl;
#endif
      inst()->turnOn(sig());

      // step 2: set an sink channel to FVMI and force 0V with 7V range
      inst()->setForceMode(sig(), VFIM);
      inst()->setVForce(sig(), vforceRange, 0.0);
      // set Measure Current range.
      inst()->setILimitHi(sig(), iforceRange, iforceRange);
      inst()->setILimitLo(sig(), -iforceRange, iforceRange);
      inst()->setIClampSrc(sig(), iforceRange, iforceRange);
      inst()->setIClampSink(sig(), iforceRange, iforceRange);

      // step 3: set an source channel FIMV and force 256 mA
      setChannel(sourceChan);
      inst()->select(sig());
      inst()->setForceMode(sig(), IFVM);
      inst()->setIForce(sig(), iforceRange, 0.0);
      inst()->setVLimitHi(sig(), vforceRange, vforceRange);
      inst()->setVClampHi(sig(), vforceRange, vforceRange);
      inst()->setVClampLo(sig(), -vforceRange, vforceRange);

      double vaVbTemp(0.0);
      readTemperature(vaVbTemp);

      //teTaskResult teResult;
      /*teResult =*/ (teTaskResult)ReportMsrmntResultOSI(
        getTestID(1000000) + sourceChan,
        getCurrentTaskName(),
        U_deg_C,
        temperatureLoLimit,
        vaVbTemp,
        temperatureHiLimit,
        " read temp on source chan before FI");

      // force current on the source channel
      inst()->setIForce(sig(), iforceRange, iforce);
      PhxUtils::DmdBus_waitMicroSecDly(slot(), 50);

      // step 4: measure current on the sink channel to make sure the current is 256 mA
      setChannel(sinkChan);
      inst()->select(sig());
      inst()->setForceMode(sig(), VFIM);
      inst()->setILimitHi(sig(), iforceRange, iforceRange);
      double imeas(0.0);
      inst()->measure(sig(), imeas);
      /*teResult =*/ (teTaskResult)ReportMsrmntResultOSI(
        getTestID(2000000) + sinkChan,
        getCurrentTaskName(),
        U_A,
        currentLoLimit,
        -imeas,
        currentHiLimit,
        " MI on sink chan after FI at the begin of loop");

      for (int tempIdx(0); tempIdx < maxTemperatureLoops; ++tempIdx) {
        // step 5: waite 50 msec
        PhxUtils::DmdBus_waitMicroSecDly(slot(), 50000);
 
        // step 6: measure temperature on the source channel
        setChannel(sourceChan);
        inst()->select(sig());
        inst()->setForceMode(sig(), IFVM);
        inst()->setVLimitHi(sig(), vforceRange, vforceRange);
        readTemperature(vaVbTemp);

        /*teResult =*/ (teTaskResult)ReportMsrmntResultOSI(
          getTestID(3000000) + sourceChan + (tempIdx+1) * 1000,
          getCurrentTaskName(),
          U_deg_C,
          temperatureLoLimit,
          vaVbTemp,
          temperatureHiLimit,
          " read temp on source chan after FI");
      }
      setChannel(sinkChan);
      inst()->select(sig());
      inst()->setForceMode(sig(), VFIM);
      inst()->setILimitHi(sig(), iforceRange, iforceRange);
      inst()->measure(sig(), imeas);
      /*teResult =*/ (teTaskResult)ReportMsrmntResultOSI(
        getTestID(4000000) + sinkChan,
        getCurrentTaskName(),
        U_A,
        currentLoLimit,
        -imeas,
        currentHiLimit,
        " MI on sink chan after FI at the end of loop");

      setChannel(sourceChan);
      inst()->select(sig());

      inst()->setIForce(sig(), iforceRange, 0.0);
      PhxUtils::DmdBus_waitMicroSecDly(slot(), 50000);

      // step 14: disconnect source/sink channel pair
      setChannel(sourceChan);
      inst()->select(sig());

      // disconnect GDS (bit 14), FA-FB (bit 2), and EF-FB (bit 0) for source channel
      inst()->writeReg(slot(), CSCHDVI_VIS_ForceSence, 0x800A);
      PhxUtils::DmdBus_waitMicroSecDly(slot(), 50);
      inst()->readReg(slot(), CSCHDVI_VIS_ForceSence, hexRead);
#if 0
      std::cout << "channel=" << sourceChan
        << ", sig=" << sig()
        << ", VIS_ForceSence=0x" << std::hex << hexRead << std::dec
        << std::endl;
#endif
      inst()->turnOff(sig());

      setChannel(sinkChan);
      inst()->select(sig());

      // disconnect GDS (bit 14), FA-FB (bit 2), and EF-FB (bit 0) for sink channel
      inst()->writeReg(slot(), CSCHDVI_VIS_ForceSence, 0x800A);
      PhxUtils::DmdBus_waitMicroSecDly(slot(), 50);
      inst()->readReg(slot(), CSCHDVI_VIS_ForceSence, hexRead);
#if 0
      std::cout << "channel=" << sinkChan
        << ", sig=" << sig()
        << ", VIS_ForceSence=0x" << std::hex << hexRead << std::dec
        << std::endl;
#endif
      inst()->turnOff(sig());
    }
  }

  selectAllChannels();
  // reset channel
  inst()->reset(sig(), RESET_SETTINGS);
  inst()->reset(sig(), RESET_CONNECTIONS);

  return pass;
}

void HDVIDiagCheckLocalBus::UpdateCharParams()
{
}

bool HDVIDiagCheckLocalBus::test()
{
	bool pass = true;
	const csc::UINT32 biReg = CSCHDVI_BI_LBUSClk;
	csc::UINT32 hexval, hexread, hexorig;
	csc::UINT32 index;
	teTaskResult teResult;

	const char *testName = "Check local bus";
	m_dlog->useRegistry(localRegistry);
	setCurrentTaskName(testName);
	m_dlog->DLogTestTitle(testName);

	//store original value
	inst()->readReg(slot(), biReg, hexorig);

	// test with walking 1
	hexval = 0;
	for(index = 0; index < 32; ++index)
	{
		//if(index == 30) continue;
		hexval = 1 << index;
		inst()->writeReg(slot(), biReg, hexval);
		PhxUtils::DmdBus_waitMicroSecDly(slot(), 10);
		inst()->readReg(slot(), biReg, hexread);
		teResult = (teTaskResult)ReportMsrmntResultOSI(
						getTestID(index),
						getCurrentTaskName(),
						U_HEX32,
						hexval, 	// low limit
						hexread, 						// measured
						hexval, 	// high limit
						"walking 1");

		if(teResult == keTR_FAILED)
		{
			pass = false;
		}
		ReportMsrmntResult(teResult);
	}

	// test with walking 0
	hexval = 0;
	for(index = 0; index < 32; ++index)
	{
		//if(index == 30) continue;
		hexval = ~(1 << index);
		inst()->writeReg(slot(), biReg, hexval);
		inst()->readReg(slot(), biReg, hexread);
		teResult = (teTaskResult)ReportMsrmntResultOSI(
						getTestID(index+64),
						getCurrentTaskName(),
						U_HEX32,
						hexval, 	// low limit
						hexread, 						// measured
						hexval, 	// high limit
						"walking 0");

		if(teResult == keTR_FAILED)
		{
			pass = false;
		}
		ReportMsrmntResult(teResult);
	}

	//restore original value
	inst()->writeReg(slot(), biReg, hexorig);

	if(!pass)
	{
		setFail();
	}

	return pass;
}

void HDVIDiagCheckHighspeedBus::UpdateCharParams()
{
}

bool HDVIDiagCheckHighspeedBus::test()
{
	bool pass = true;
	const csc::UINT32 icWriteReg = CSCHDVI_IC_GROUP_VISSelect0;
	const csc::UINT32 icReadReg = CSCHDVI_IC_GROUP_VISSelect0_RO;
	csc::UINT32 hexval, hexread, hexorig;
	csc::UINT32 index;
	teTaskResult teResult;

	const char *testName = "Check high speed bus";
	m_dlog->useRegistry(localRegistry);
	setCurrentTaskName(testName);
	m_dlog->DLogTestTitle(testName);

	//store original value
	inst()->readReg(slot(), icReadReg, hexorig);

	// test with walking 1
	hexval = 0;
	for(index = 0; index < 32; ++index)
	{
		//if(index == 30) continue;
		hexval = 1 << index;
		inst()->writeReg(slot(), icWriteReg, hexval);
		inst()->readReg(slot(), icReadReg, hexread);
		teResult = (teTaskResult)ReportMsrmntResultOSI(
						getTestID(index),
						getCurrentTaskName(),
						U_HEX32,
						hexval, 	// low limit
						hexread, 						// measured
						hexval, 	// high limit
						"test with walking 1");

		if(teResult == keTR_FAILED)
		{
			pass = false;
		}
		ReportMsrmntResult(teResult);
	}

	// test with walking 0
	hexval = 0;
	for(index = 0; index < 32; ++index)
	{
		//if(index == 30) continue;
		hexval = ~(1 << index);
		inst()->writeReg(slot(), icWriteReg, hexval);
		inst()->readReg(slot(), icReadReg, hexread);
		teResult = (teTaskResult)ReportMsrmntResultOSI(
						getTestID(index+64),
						getCurrentTaskName(),
						U_HEX32,
						hexval, 	// low limit
						hexread, 						// measured
						hexval, 	// high limit
						"test with walking 0");

		if(teResult == keTR_FAILED)
		{
			pass = false;
		}
		ReportMsrmntResult(teResult);
	}

	//restore original value
	inst()->writeReg(slot(), icWriteReg, hexorig);

	if(pass)
	{
		pass = checkBurst();
	}

	if(!pass)
	{
		setFail();
	}

	return pass;
}

bool HDVIDiagCheckHighspeedBus::checkBurst()
{
	bool pass = true;
	teTaskResult teResult;

	const csc::UINT32 bufferSize = 512; // Mantis #11925
	csc::UINT32 data[bufferSize];
	csc::UINT32 rdata[bufferSize];
	csc::UINT32 rval;
	bool busy;
	char errmsg[500];
	struct timeval t1, t2;
	int i_SubtestIdShift;
	setChannel(0);
	inst()->select(sig());

	// SPR144709 use thread-safe rand_r() because diags run in threads
	time_t currTime;
	time(&currTime);
	struct tm gmtimeBuf;
	struct tm *time_data = gmtime_r(&currTime, &gmtimeBuf);
	unsigned int seed = time_data->tm_year * 200 + (time_data->tm_mon + 1) * 100 + time_data->tm_mday;

	// Mantis #11925
	// create random data

	for(csc::UINT32 i = 0; i < bufferSize; ++i)
	{
		data[i] = (csc::UINT32)( 0x3FFFF * (rand_r(&seed)/(RAND_MAX + 1.0)) );
	}

	inst()->writeReg(slot(),0x800008, 0x87);

	gettimeofday(&t1, NULL);
	for(csc::UINT32 i = 0; i < bufferSize; ++i)
	{
		inst()->writeReg(slot(),0xA00000 + i * 0x4, data[i]);
	}
	gettimeofday(&t2, NULL);

	// Mantis #11925
	inst()->isBusy(sig(), busy);
	while(busy)
	{
		PhxUtils::DmdBus_waitMicroSecDly(slot(), 100);
		inst()->isBusy(sig(), busy);
	}

	sprintf(errmsg, "Time used for %u single writes: %lu sec %lu usec", bufferSize, t2.tv_sec - t1.tv_sec, t2.tv_usec - t1.tv_usec);
	m_dlog->DLogTestMessage(0, errmsg);

	i_SubtestIdShift=128;
	gettimeofday(&t1, NULL);
	for(csc::UINT32 i = 0; i < sizeof(data)/sizeof(csc::UINT32); ++i)
	{
		inst()->readReg(slot(),0xA00000 + i * 0x4,rval);
		teResult = (teTaskResult)ReportMsrmntResultOSI(
						getTestID(i+i_SubtestIdShift),
						getCurrentTaskName(),
						U_HEX32,
						data[i], 	// low limit
						rval, 						// measured
						data[i], 	// high limit
						"Check Burst - register writing in graceful mode");

		if(teResult == keTR_FAILED)
		{
			pass = false;
		}
		ReportMsrmntResult(teResult);
	}
	gettimeofday(&t2, NULL);

	sprintf(errmsg, "Time used for %u single reads: %lu sec %lu usec", bufferSize, t2.tv_sec - t1.tv_sec, t2.tv_usec - t1.tv_usec);
	m_dlog->DLogTestMessage(0, errmsg);
	
	// Mantis #11925
	// create new random data
	for(csc::UINT32 i = 0; i < bufferSize; ++i)
	{
		data[i] = (csc::UINT32)( 0x3FFFF * (rand_r(&seed)/(RAND_MAX + 1.0)) );
	}

	gettimeofday(&t1, NULL);
	inst()->burstWrite(slot(),0xA00000, sizeof(data)/sizeof(csc::UINT32), &data[0]);
	gettimeofday(&t2, NULL);

	sprintf(errmsg, "Time used for burst write of %u values: %lu sec %lu usec", bufferSize, t2.tv_sec - t1.tv_sec, t2.tv_usec - t1.tv_usec);
	m_dlog->DLogTestMessage(0, errmsg);

	i_SubtestIdShift+=64; //128+64
	inst()->isBusy(sig(), busy);
	while(busy)
	{
		PhxUtils::DmdBus_waitMicroSecDly(slot(), 100);
		inst()->isBusy(sig(), busy);
	}
	
	for(csc::UINT32 i = 0; i < sizeof(data)/sizeof(csc::UINT32); ++i)
	{
		inst()->readReg(slot(),0xA00000 + i * 0x4,rval);
		teResult = (teTaskResult)ReportMsrmntResultOSI(
						getTestID(i+i_SubtestIdShift),
						getCurrentTaskName(),
						U_HEX32,
						data[i], 	// low limit
						rval, 						// measured
						data[i], 	// high limit
						"Check Burst - register writing in burst mode");

		if(teResult == keTR_FAILED)
		{
			pass = false;
		}
		ReportMsrmntResult(teResult);
	}

	inst()->isBusy(sig(), busy);
	while(busy)
	{
		PhxUtils::DmdBus_waitMicroSecDly(slot(), 100);
		inst()->isBusy(sig(), busy);
	}

	gettimeofday(&t1, NULL);
	inst()->burstRead(slot(),0xA00000, sizeof(data)/sizeof(csc::UINT32), &rdata[0]);
	gettimeofday(&t2, NULL);

	sprintf(errmsg, "Time used for burst read of %u values: %lu sec %lu usec", bufferSize, t2.tv_sec - t1.tv_sec, t2.tv_usec - t1.tv_usec);
	m_dlog->DLogTestMessage(0, errmsg);

	i_SubtestIdShift+=64; //128+64+64

	for(csc::UINT32 i = 0; i < sizeof(data)/sizeof(csc::UINT32); ++i)
	{
		teResult = (teTaskResult)ReportMsrmntResultOSI(
						getTestID(i+i_SubtestIdShift),
						getCurrentTaskName(),
						U_HEX32,
						data[i], 	// low limit
						rdata[i], 						// measured
						data[i], 	// high limit
						"Check Burst - register reading in burst mode");

		if(teResult == keTR_FAILED)
		{
			pass = false;
		}
		ReportMsrmntResult(teResult);
	}

	return pass;
}

void HDVIDiagCheckJupiter::UpdateCharParams()
{
}

bool HDVIDiagCheckJupiter::test()
{
	bool pass = true;
	const csc::UINT32 jupReg = CSCHDVI_VIS_RTDACLevel;//CSCHDVI_VIS_VCLSource;
	csc::UINT32 hexval, hexread, hexorig;
	csc::UINT32 index;
	int channel;
	teTaskResult teResult;

	const char *testName = "Check VIS communication";
	m_dlog->useRegistry(localRegistry);
	setCurrentTaskName(testName);
	m_dlog->DLogTestTitle(testName);


	FOR_EACH_SEL_CH(channel)
	{
		bool chanpass = true;
		setChannel(channel);

		//sprintf(errmsg,"Checking channel: %4d", channel);
		//m_dlog->DLogTestMessage(0, errmsg);

		inst()->select(sig());

		bool busy;
		inst()->isBusy(sig(), busy);
		int i = 0;
		while(busy)
		{
			if(i > 10)
			{
				break;
			}
			PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);
			inst()->isBusy(sig(), busy);
			++i;
		}
		if (i>10) 
		{
			m_dlog->DLogTestMessage(1, "Timeout waiting for the hardware...");
		}

		//store original value
		inst()->readReg(slot(), jupReg, hexorig);

		// test with walking 1
		hexval = 0;
		for(index = 0; index < 16; ++index)
		{
			hexval = (1 << index) & 0xFFFF;
			inst()->writeReg(slot(), jupReg, hexval);
			PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);
			inst()->isBusy(sig(), busy);
			i = 0;
			while(busy)
			{
				if(i > 10)
				{
					break;
				}
				PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);
				inst()->isBusy(sig(), busy);
				++i;
			}
			if (i>10) 
			{
				m_dlog->DLogTestMessage(1, "Timeout waiting for the hardware...");
			}

			inst()->readReg(slot(), jupReg, hexread);
			teResult = (teTaskResult)ReportMsrmntResultOSI(
							getTestID(index),
							getCurrentTaskName(),
							U_HEX32,
							hexval, 	// low limit
							hexread, 						// measured
							hexval, 	// high limit
							"Checking VIS: test with walking 1");

			if(teResult == keTR_FAILED)
			{
				chanpass = false;
			}
			ReportMsrmntResult(teResult);
		}

		// test with walking 0
		hexval = 0;
		for(index = 0; index < 16; ++index)
		{
			hexval = ~(1 << index) & 0xFFFF;
			inst()->writeReg(slot(), jupReg, hexval);
			PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);
			inst()->isBusy(sig(), busy);
			i = 0;
			while(busy)
			{
				if(i > 10)
				{
					break;
				}
				PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);
				inst()->isBusy(sig(), busy);
				++i;
			}
			if (i>10)
			{
				m_dlog->DLogTestMessage(1, "Timeout waiting for the hardware...");
			}
			inst()->readReg(slot(), jupReg, hexread);
			teResult = (teTaskResult)ReportMsrmntResultOSI(
							getTestID(index+32),
							getCurrentTaskName(),
							U_HEX32,
							hexval, 	// low limit
							hexread, 						// measured
							hexval, 	// high limit
							"Checking VIS: test with walking 0");

			if(teResult == keTR_FAILED)
			{
				chanpass = false;
			}
			ReportMsrmntResult(teResult);
		}

		//restore original value
		inst()->writeReg(slot(), jupReg, hexorig);

		if(!chanpass)
		{
			pass = chanpass;
		}
	}

	if(!pass)
	{
		setFail();
	}

	return pass;
}

void HDVIDiagCheckPAS::UpdateCharParams()
{
}

bool HDVIDiagCheckPAS::test()
{
	bool pass = true;
	const csc::UINT pasReg = CSCHDVI_PAS_DAC;
	csc::UINT32 hexval, hexread, hexorig;
	csc::UINT32 index;
	int channel;
	teTaskResult teResult;

	const char *testName = "Check PAS communication";
	m_dlog->useRegistry(localRegistry);
	setCurrentTaskName(testName);
	m_dlog->DLogTestTitle(testName);

	for(channel = 0; channel < 2; ++channel)
	{
		setChannel(channel);
		inst()->select(sig());

		//store original value
		inst()->readReg(slot(), pasReg, hexorig);

		// test with walking 1
		hexval = 0;
		for(index = 0; index < 16; ++index)
		{
			hexval = (1 << index) & 0xFFFF;
			inst()->writeReg(slot(), pasReg, hexval);
			inst()->readReg(slot(), pasReg, hexread);
			teResult = (teTaskResult)ReportMsrmntResultOSI(
							getTestID(index),
							getCurrentTaskName(),
							U_HEX32,
							hexval, 	// low limit
							hexread, 						// measured
							hexval, 	// high limit
							"Checking PAS: test with walking 1");

			if(teResult == keTR_FAILED)
			{
				pass = false;
			}
			ReportMsrmntResult(teResult);
		}

		// test with walking 0
		hexval = 0;
		for(index = 0; index < 16; ++index)
		{
			hexval = ~(1 << index) & 0xFFFF;
			inst()->writeReg(slot(), pasReg, hexval);
			inst()->readReg(slot(), pasReg, hexread);

			teResult = (teTaskResult)ReportMsrmntResultOSI(
							getTestID(index+32),
							getCurrentTaskName(),
							U_HEX32,
							hexval, 	// low limit
							hexread, 						// measured
							hexval, 	// high limit
							"Checking PAS: test with walking 0");

			if(teResult == keTR_FAILED)
			{
				pass = false;
			}
			ReportMsrmntResult(teResult);
		}

		//restore original value
		inst()->writeReg(slot(), pasReg, hexorig);
	}

	if(!pass)
	{
		setFail();
	}

	return pass;
}
