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
#else
#include <unistd.h>
#endif

#include <string>
#include "CSCHDVILeakage.h"
#include "PhxUtils.h"
#include <cmath>

//CWOSI #include "DMDUnitConvert.h"
//CWOSI #include "DMDTesterApi.h"
//CWOSI extern DMDTesterApi *	tester;

#define	WRITE(x,y)	inst()->writeReg(slot(),x,y)
#define	READ(x,y)	inst()->readReg(slot(),x,y)

//version stuff
#define __CSCHDVIVERSION "$Rev: 854 $"

extern DiagRegistry localRegistry[];

std::string CSCHDVILeakage::getBuildDate()
{
	return __DATE__;
}

std::string CSCHDVILeakage::getBuildTime()
{
	return __TIME__;
}

csc::UINT32 CSCHDVILeakage::getVersion()
{
	std::string strrev = __CSCHDVIVERSION;
	strrev = strrev.substr(5);
    return atol(strrev.c_str());
}

using namespace std;
using namespace CSC::DMD;
using namespace CSCHDVI;
using namespace CSCHDVI::REGDEF;

void CSCHDVILeakage::UpdateCharParams()
{
}

bool CSCHDVILeakage::test()
{
   bool bPassFail = keTR_PASSED;
   int iCurrentChannel;
   double MiRange = 15.625e-6;
   vector<double> iranges;
   vector<double> vranges;
//   csc::UINT32 iStartTestNumberVF, iStartTestNumberIM;

	const char *testName = "Leakage Test";
	m_dlog->useRegistry(localRegistry);
	setCurrentTaskName(testName);
	m_dlog->DLogTestTitle(testName);
	
   m_dlog->DLogTestMessage(1, GetName());
   m_dlog->DLogTestMessage(1, "\nStarting the test:\n");
   
   // Get Slot of the board being tested
	std::vector<int> vSlot;
    DiagSupportLib::GetTargetLocation(vSlot);
   
    if((vSlot.size() < 1))
    {
       // React on missing slot information (theoretically, this cannot happen)
       m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "No slot information provided.\n");
       setAbort();
       return keTR_ABORTED;
    }
	
   // This is an example of log message with timestamp
   // AND newline added at the end.
   // NOTE: Usage of trailing '\n' is more preferable, than using 
   // keLF_AddNewLine flag.
   // LogMessage("An example of log message with timestump and newline",
   //             keDCLOG_ALL, keLF_AddTimeStamp | keLF_AddNewLine);

   m_dlog->DLogTestMessage(1, "Do Leakage Test in IR0 Range");

   m_dlog->DLogTestMessage(1, "\n");
    
   // init checker. 
   selectAllChannels();
   inst()->reset(sig(),RESET_SETTINGS);
   inst()->reset(sig(),RESET_CONNECTIONS);
   waitForHdviReady();       
   PhxUtils::DmdBus_waitMilliSecDly(slot(), 50);

   // set channel to vis mode    
   inst()->setGroupMode(sig(),HDVI_VIS);
   // set to VFVM mode, 
   inst()->setForceMode(sig(),VFIM);
    
   // set Measure Current range.
   inst()->setILimitHi(sig(),MiRange,MiRange);
   inst()->setILimitLo(sig(),-MiRange,MiRange);    
    
   inst()->setVForce(sig(),3.6,0.0); 
   inst()->turnOn(sig());
    
   WRITE(CSCHDVI_VIS_ForceSence,0xC000);       // Connect DUT-GND                       
   WRITE(CSCHDVI_VIS_Mode,0x8);                // Local Sense                        
    
   FOR_EACH_SEL_CH(iCurrentChannel)
   {		
	bPassFail = Measure_Leak(iCurrentChannel);                                                                        

        // check if user aborts checker.
		bool reset_pushed = DiagSupportLib::DiagUserReset();
		if (reset_pushed) {
			setAbort();
			string str = static_cast<string>(DiagSupportLib::GetExternalName());
			str += " Interrupted by User\n";
			m_dlog->DLogTestMessage(1,  str.c_str());

			return bPassFail;  //return UDS::RESET;
		}
   }

   // 
   selectAllChannels();
   inst()->turnOff(sig());
   inst()->reset(sig(),RESET_SETTINGS);
   inst()->reset(sig(),RESET_CONNECTIONS);
 
   return bPassFail; 
}



/**
  *	Checks the leakage of the channel using the DPS in the MI IR0 range
  *	The leakage is measured against the GND and against other channels
  *     1. Leakage to GND
  *        Measure current when channel forces 0V
  *        Measure current when channel forces FS (eg 3.6V)
  *        Subtract both measurements and that is the leakage to GND
  *        During both measurements the all other channels forces 0V.
  *     2. Leakage to other DPS
  *        Measure current when other channel is on 0V
  *        Measure current when other channel is on FS
  *        Subtract both measurements and that is the leakage to other DPS
  *        During both measurements the channel forces 0V.
  *	\param	voidMiRange
  *
  *	\return	bool pass/fail flag
  */
bool CSCHDVILeakage::Measure_Leak(int iChannel)
{
    bool bPassFail = keTR_PASSED;
    double dblAccuracy = 37.5;                            //Leakage 37.5nA == (0.25% FS)
    int iAvgCount = 10; // -> 2^10 = 1024 measurements    
    int ret;
    char szBuf[MaxLen];
    double MiRange = 15.625e-6;
    double FvRange = 3.6;
    double dblForceValueLow = 0.0;
    double dblForceValueHigh = FvRange;
    double dblLeak_High,dblLeak_Low,dblLeak_GND;
	bool reset_pushed;

    selectAllChannels();
    inst()->setVForce(sig(),FvRange,dblForceValueLow);  
    waitForHdviReady();       
    PhxUtils::DmdBus_waitMilliSecDly(slot(), 5);

    setChannel(iChannel);
    //inst()->setForceMode(sig(),VFIM);
    //inst()->setILimitHi(sig(),MiRange,MiRange);
    //inst()->setILimitLo(sig(),-MiRange,MiRange); 
    inst()->doIM(sig(),iAvgCount,MiRange,dblLeak_GND); 

    inst()->setVForce(sig(),FvRange,dblForceValueHigh);
    PhxUtils::DmdBus_waitMilliSecDly(slot(), 5);
    inst()->doIM(sig(),iAvgCount,MiRange,dblLeak_High); 

    selectAllChannels();
    inst()->setVForce(sig(),FvRange,dblForceValueHigh);  
    waitForHdviReady();       
    PhxUtils::DmdBus_waitMilliSecDly(slot(), 5);

    setChannel(iChannel);
    inst()->setVForce(sig(),FvRange,dblForceValueLow);
    PhxUtils::DmdBus_waitMilliSecDly(slot(), 5);
    inst()->doIM(sig(),iAvgCount,MiRange,dblLeak_Low); 

    selectAllChannels();
    inst()->setVForce(sig(),FvRange,dblForceValueLow);     
    waitForHdviReady();       
    PhxUtils::DmdBus_waitMilliSecDly(slot(), 5);

    sprintf(szBuf,"Leakage to GND (nA)");
    ret = ReportMsrmntResultOSI(   
                             getTestID( 0),
                             getCurrentTaskName(), 
							 U_NULL,//0, 
                             -dblAccuracy,
                             (dblLeak_High-dblLeak_GND)*1e9,
                             dblAccuracy,
                             szBuf);

    if (ret == keTR_FAILED)
    {
  	  setFail();
          bPassFail = keTR_FAILED;
    }
    
	reset_pushed = DiagSupportLib::DiagUserReset();
	if (reset_pushed) {
		setAbort();
		string str = static_cast<string>(DiagSupportLib::GetExternalName());
		str += " Interrupted by User\n";
		m_dlog->DLogTestMessage(1,  str.c_str());

		return bPassFail;  //return UDS::RESET;
	}

    sprintf(szBuf,"Leakage to other DPS's (nA)");
    ret = ReportMsrmntResultOSI(   
                             getTestID( 1),
                             getCurrentTaskName(), 
							 U_NULL,//0, 
                             -dblAccuracy,
                             (dblLeak_Low-dblLeak_GND)*1e9,
                             dblAccuracy,
                             szBuf);

    if (ret == keTR_FAILED)
    {
  	  setFail();
          bPassFail = keTR_FAILED;
    }
        

	reset_pushed = DiagSupportLib::DiagUserReset();
	if (reset_pushed) {
		setAbort();
		string str = static_cast<string>(DiagSupportLib::GetExternalName());
		str += " Interrupted by User\n";
		m_dlog->DLogTestMessage(1,  str.c_str());

		return bPassFail;  //return UDS::RESET;
	}
    return bPassFail;
}


/**
  *	Check and wait until hdvi is available.
  *	
  *  
  *
  *	\return	bool when TRUE there is a timeout error
  */
bool CSCHDVILeakage::waitForHdviReady(void)
{
	int iTimeoutCounter;
	bool blBusyFlag;
        
	
	iTimeoutCounter=1000;
	inst()->isBusy(sig(),blBusyFlag);
	while((blBusyFlag==true)&&(iTimeoutCounter>0))
	{
		iTimeoutCounter--;
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 5);
		inst()->isBusy(sig(),blBusyFlag);
	}
	
	if(iTimeoutCounter==0)
        {
                m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "HDVI Timeout!");
		return true;
        }
	else
		return false;
}


