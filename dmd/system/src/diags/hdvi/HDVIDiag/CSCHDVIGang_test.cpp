//Linux Style EOL
//////////////////////////////////////////////////////////////////////////////
//
// File: Gang_Check_Diagnostics.cpp
//
//////////////////////////////////////////////////////////////////////////////

#ifdef WIN32
#include <windows.h>
#define  strcasecmp  stricmp
#else
#include <unistd.h>
#endif

#include <string>
#include "CSCHDVIGang_check.h"
#include "PhxUtils.h"

//CWOSI #include "DMDUnitConvert.h"
//CWOSI #include "DMDTesterApi.h"
//CWOSI extern DMDTesterApi *	tester;

//version stuff
#define __CSCHDVIVERSION "$Rev: 854 $"

extern DiagRegistry localRegistry[];

std::string Gang_Check_Diagnostics::getBuildDate()
{
	return __DATE__;
}

std::string Gang_Check_Diagnostics::getBuildTime()
{
	return __TIME__;
}

unsigned long Gang_Check_Diagnostics::getVersion()
{
	std::string strrev = __CSCHDVIVERSION;
	strrev = strrev.substr(5);
    return atol(strrev.c_str());
}

using namespace std;
using namespace CSC::DMD;
using namespace CSCHDVI;
using namespace CSCHDVI::REGDEF;

int Gang2Sigs = 72;
const int Gang2Sigs_size = 36;
int Gang4Sigs = 108;
const int Gang4Sigs_size = 18;
int Gang8Sigs = 126;
const int Gang8Sigs_size = 9;

void Gang_Check_Diagnostics::UpdateCharParams()
{
}

void Gang_Check_Diagnostics::registerTask()
{
	//Add to SMC+ xml
    //Register(
	//"Gang Check Diagnostics",
	//keTSKTYPE_DIAGNOSTICS,
	//"00000",
	//"001",
	//"Check Gang Functionality");

    //// Declare target instrument type
    //DeclareTargetType(csc::keInstrumentType_HDVI);
}

bool Gang_Check_Diagnostics::test()
{
    bool Passed;

    Passed = true;

	const char *testName = "Gang Check Diagnostics";
	m_dlog->useRegistry(localRegistry);
	setCurrentTaskName(testName);
	m_dlog->DLogTestTitle(testName);
	
    // reload the resourcemap with all the gang 2 signals
//    loadResourceMap(2);
    //sleep(1);
    
    // Test gang2 signals
//    for(int SigNo = Gang2Sigs; SigNo < Gang2Sigs + Gang2Sigs_size; ++SigNo)
//    {
//        if (testGanging(SigNo,2) == false) Passed = false;
//        if (result() == keTR_ABORTED) return Passed;
//    }
    
    // reload the resourcemap with all the gang 4 signals
//    loadResourceMap(4);
    //sleep(1);
    
    // Test gang4 signals
//    for(int SigNo = Gang4Sigs; SigNo < Gang4Sigs + Gang4Sigs_size; ++SigNo)
//    {
//        if (testGanging(SigNo,4) == false) Passed = false;
//        if (result() == keTR_ABORTED) return Passed;
//    }
    
    // reload the resourcemap with all the gang 8 signals
    loadResourceMap(8);
    //sleep(1);
    
    // Test gang8 signals
    //for(int SigNo = Gang8Sigs; SigNo < Gang8Sigs + Gang8Sigs_size; ++SigNo)
    int SigNo = 134;
    {
        if (testGanging(SigNo,8) == false) Passed = false;
        if (result() == keTR_ABORTED) return Passed;
    }
    setResult(Passed);

    return Passed; 
}

bool Gang_Check_Diagnostics::testGanging(int SigNo,int GangCnt)
{
    bool Passed;
    char szbuffer[100];
    int ret,channel,channel_found;
    double result;
    double Force_Value;
    double Accuracy;
    double Load_Value;
    double Max_Limit,Min_Limit,Expected_Value;
    unsigned long VisSelect0,VisSelect1, VisSelect2,ADC_Value,ADC_Value_High;
	bool reset_pushed;
    
    Accuracy = 0.05;
    Passed = true;
    
    //Select Channel
    setChannel(SigNo);
    inst()->select(sig());
 
    //Connect the external-Sense to GND thru a 4 Ohm Load
    inst()->writeReg(slot(),CSCHDVI_IC_CALLoad,CALLOAD_4_Ohm | CALLOAD_VIHiS | CALLOAD_VIHiF);
    //Load_Value = 4.0274186;
    Load_Value = readResitorValueFormFlash(CALLOAD_4_Ohm);
        
    
//    //******************************************************************************
//    // VFVM
//    //******************************************************************************
//    Force_Value = 0.5;
//    // set channel to vis mode    
//    inst()->setGroupMode(sig(),HDVI_VIS);
//    // set to VFVM mode, 
//    inst()->setForceMode(sig(),VFVM);
//    inst()->turnOn(sig());
//    inst()->setVForce(sig(),7,Force_Value);                               
//    
//    
//    inst()->writeReg(slot(), 0x801018, 0xC003); 	//Connect C-Bit and Cal-Bus
//    inst()->writeReg(slot(), 0x801010, 0x380);	//Connect Feedback on Calbus
//
//    inst()->getRawADC(sig(), 0x0, true, 2, result);
//
//    sprintf(szbuffer, "DPS%d VFVM GANG Check", SigNo);
//    ret = ReportMsrmntResult(
//        		HDVI_TN_DIAG_GANG_CHECK, 
//                        0 * TN_SUBTESTNR_OFFSET,
//			0,
//                        Force_Value-Accuracy, 
//                        result, 
//                        Force_Value+Accuracy,			
//                        szbuffer);
//
//    if ((result >=  Force_Value-Accuracy)  && (result <=  Force_Value+Accuracy)) 
//	Passed = false;
//	    
//    if (ret == keCMD_REPEAT_MEASUREMENT) 
//    {
//	Trace("Repeating the measurement\n", keDCTRACE_TERSE);
//    }
//
//    if (ret == keCMD_STOP) 
//    {
//	Trace("Aborting\n", keDCTRACE_TERSE);
//        setAbort();
//        return Passed;
//    }
//    inst()->turnOff(sig());
    
    //******************************************************************************
    //VFIM
    //******************************************************************************
    Force_Value = 0.5;
    inst()->setForceMode(sig(),VFIM);
    
    
    inst()->setAccuracyMode(sig(),HDVI_ACCURACY_LOW); // set accuracy to low
     
     // set Vclamps to initial value
    //inst()->setVClampHi(sig(),0.0,7);
    //inst()->setVClampLo(sig(),0.0,7);
    // set Measure Current range.
    inst()->writeReg(slot(), 0x801060, 0x0000); 	
    inst()->writeReg(slot(), 0x801064, 0x0000);	
    inst()->writeReg(slot(), 0x80105C, 0x8000);	//ForceI=0	
     
    inst()->setVForce(sig(),7,Force_Value);                               

    inst()->writeReg(slot(), 0x801018, 0xC003); 	//Connect C-Bit and Cal-Bus
    inst()->writeReg(slot(), 0x801010, 0x380);	//Connect Feedback on Calbus
    //inst()->writeReg(slot(), 0x801004, 0x38);         //Close CapA and CapB
    PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);
    //inst()->readReg(slot(), 0x801004,VisSelect0);    
    //inst()->setAccuracyMode(sig(),HDVI_ACCURACY_LOW); // set accuracy to low
    
    inst()->turnOn(sig());

//    PhxUtils::DmdBus_waitMilliSecDly(slot(), 1); 
//     // set Vclamps to initial value
//    inst()->setVClampHi(sig(),Force_Value,7);
//    inst()->setVClampLo(sig(),-1.5,7);
//    PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);
     // set Vclamps to initial value
//    inst()->setVClampHi(sig(),1.5,7);
//    inst()->setVClampLo(sig(),-1.5,7);
    PhxUtils::DmdBus_waitMilliSecDly(slot(), 0.3);
    inst()->writeReg(slot(), 0x801060, 0xFFFF); 	
    inst()->writeReg(slot(), 0x801064, 0xFFFF);	
    
//    for (IClamp=0; IClamp<0xFFFF; IClamp=IClamp+0x10)
//    {
//    	inst()->writeReg(slot(), 0x801060, IClamp); 	
//    	inst()->writeReg(slot(), 0x801064, IClamp);	    
//    }
    
    
    
    inst()->doIM(sig(),10,VIS_IRANGE_256mA ,result);   
    //inst()->measure
    //inst()->getRawADC(sig(), 0x0, true, 2, result);

    Expected_Value = Force_Value/Load_Value;
    Max_Limit = (Force_Value/Load_Value) + ((Force_Value/Load_Value)*Accuracy);
    Min_Limit = (Force_Value/Load_Value) - ((Force_Value/Load_Value)*Accuracy);

    sprintf(szbuffer, "VIS%d VFIM GANG Check", SigNo);
    ret = ReportMsrmntResultOSI(
        		getTestID(HDVI_TN_DIAG_GANG_CHECK, 1 * TN_SUBTESTNR_OFFSET+GangCnt*0x10),
                        getCurrentTaskName(), 
						U_A,//Expected_Value,
                        Min_Limit, 
                        result, 
                        Max_Limit,			
                        szbuffer);

    if (ret == keTR_FAILED) 
	Passed = false;
	    
    if (m_iAction == keCMD_REPEAT_MEASUREMENT) 
    {
	m_dlog->DLogTestMessage(1, "Repeating the measurement\n");
    }

	reset_pushed = DiagSupportLib::DiagUserReset();
	if (reset_pushed) {
		setAbort();
		string str = static_cast<string>(DiagSupportLib::GetExternalName());
		str += " Interrupted by User\n";
		m_dlog->DLogTestMessage(1,  str.c_str());

		return Passed; //return UDS::RESET;
	}
    
    if (Passed == false)   
    {
    	inst()->readReg(slot(), 0x8010F0,VisSelect0);
    	inst()->readReg(slot(), 0x8010F4,VisSelect1);
    	inst()->readReg(slot(), 0x8010F8,VisSelect2);
    for (channel=0; channel<72; channel++)
    {	channel_found = 0;
    	if ((channel<32) & (VisSelect0>>(channel&0x3F)))
    	{	setChannel(channel);
    		inst()->select(sig());
		channel_found = 1;
     	}
     	if ((channel>=32) & (channel< 64) & (VisSelect1>>(channel&0x3F)))
    	{	setChannel(channel);
    		inst()->select(sig());
		channel_found = 1;
     	}
     	if ((channel>=64) & (VisSelect2>>(channel&0x3F)))
    	{	setChannel(channel);
    		inst()->select(sig());
		channel_found = 1;
     	}
	if (channel_found)
    	{	inst()->readReg(slot(), 0x8010D0,ADC_Value);
    		inst()->readReg(slot(), 0x8010D4,ADC_Value_High);
    		ADC_Value = ADC_Value + ADC_Value_High*0x10000;
     		result = ADC_Value * (0.512/0x66666);
        	sprintf(szbuffer, "VIS%d VFIM single GANG Check", channel);
    		ret = ReportMsrmntResultOSI(
        	       getTestID(HDVI_TN_DIAG_GANG_CHECK, 1 * TN_SUBTESTNR_OFFSET+GangCnt*0x10+1),
                       getCurrentTaskName(), 
					   U_A,//Expected_Value,
                       Min_Limit/GangCnt,
                       result, 
                       Max_Limit/GangCnt,			
                       szbuffer);
	}
    }

    //Select Channel
    setChannel(SigNo);
    inst()->select(sig());
    }
//    printf("%12.9fA %12.9fV", result, result_GPIB);
    inst()->setVForce(sig(),7,0.0);  
    inst()->turnOff(sig());
    
    //******************************************************************************
    //IFVM
    //******************************************************************************
    Force_Value = 0.050;
    inst()->setForceMode(sig(),IFVM);
    inst()->setIForce(sig(),0.256,Force_Value);                               
    inst()->turnOn(sig());

    inst()->writeReg(slot(), 0x801004, 0x7);      //Use External Sense to Measure

    PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);

    inst()->doVM(sig(),10,result);
    //inst()->getRawADC(sig(), 0x0, false, 2, result);
 
    Expected_Value = Force_Value*Load_Value;
    Max_Limit = (Force_Value*Load_Value) + ((Force_Value*Load_Value)*Accuracy);
    Min_Limit = (Force_Value*Load_Value) - ((Force_Value*Load_Value)*Accuracy);
    
    sprintf(szbuffer, "VIS%d IFVM GANG Check", SigNo);
    ret = ReportMsrmntResultOSI(
        		getTestID(HDVI_TN_DIAG_GANG_CHECK, 2 * TN_SUBTESTNR_OFFSET+GangCnt*0x10),
                        getCurrentTaskName(), 
						U_V,//Expected_Value,
                        Min_Limit,
                        result, 
                        Max_Limit,			
                        szbuffer);

    if (ret == keTR_FAILED) 
	Passed = false;
	    
    if (m_iAction == keCMD_REPEAT_MEASUREMENT) 
    {
	m_dlog->DLogTestMessage(1, "Repeating the measurement\n");
    }

	reset_pushed = DiagSupportLib::DiagUserReset();
	if (reset_pushed) {
		setAbort();
		string str = static_cast<string>(DiagSupportLib::GetExternalName());
		str += " Interrupted by User\n";
		m_dlog->DLogTestMessage(1,  str.c_str());

		return Passed; //return UDS::RESET;
	}
    inst()->setForceMode(sig(),VFIM);
    inst()->turnOff(sig());
    
    //******************************************************************************
    //IFIM
    //******************************************************************************
    Force_Value = 0.100;
    inst()->setForceMode(sig(),IFIM);
    inst()->setIForce(sig(),0.256,Force_Value);                               

    inst()->turnOn(sig());
    
    PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);

    inst()->doIM(sig(),10,VIS_IRANGE_256mA ,result);   

    Expected_Value = Force_Value;
    Max_Limit = Force_Value + (Force_Value*Accuracy);
    Min_Limit = Force_Value - (Force_Value*Accuracy);
    
    sprintf(szbuffer, "VIS%d IFIM GANG Check", SigNo);
    ret = ReportMsrmntResultOSI(
        		getTestID(HDVI_TN_DIAG_GANG_CHECK, 3 * TN_SUBTESTNR_OFFSET+GangCnt*0x10),
                        getCurrentTaskName(), 
						U_A,//Expected_Value,
                        Min_Limit, 
                        result, 
                        Max_Limit,			
                        szbuffer);

    if (ret == keTR_FAILED) 
	Passed = false;
	    
    if (m_iAction == keCMD_REPEAT_MEASUREMENT) 
    {
	m_dlog->DLogTestMessage(1, "Repeating the measurement\n");
    }

	reset_pushed = DiagSupportLib::DiagUserReset();
	if (reset_pushed) {
		setAbort();
		string str = static_cast<string>(DiagSupportLib::GetExternalName());
		str += " Interrupted by User\n";
		m_dlog->DLogTestMessage(1,  str.c_str());

		return Passed; //return UDS::RESET;
	}
    inst()->setForceMode(sig(),VFIM);
    inst()->turnOff(sig());

    inst()->writeReg(slot(), 0x801018, 0x8002); 	//Disconnect C-Bit and Cal-Bus
    inst()->writeReg(slot(), 0x801010, 0x200);	//Disconnect Feedback on Calbus

    return(Passed);
}
