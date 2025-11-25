//Linux Style EOL
//////////////////////////////////////////////////////////////////////////////
//
// File: Span_Check_Diagnostics.cpp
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
#include "CSCHDVISpan_Check.h"
#include "PhxUtils.h"

//CWOSI #include "DMDUnitConvert.h"
//CWOSI #include "DMDTesterApi.h"
//CWOSI extern DMDTesterApi *	tester;

//version stuff
#define __CSCHDVIVERSION "$Rev: 854 $"

extern DiagRegistry localRegistry[];

std::string Span_Check_Diagnostics::getBuildDate()
{
	return __DATE__;
}

std::string Span_Check_Diagnostics::getBuildTime()
{
	return __TIME__;
}

csc::UINT32 Span_Check_Diagnostics::getVersion()
{
	std::string strrev = __CSCHDVIVERSION;
	strrev = strrev.substr(5);
    return atol(strrev.c_str());
}

using namespace std;
using namespace CSC::DMD;
using namespace CSCHDVI;
using namespace CSCHDVI::REGDEF;

void Span_Check_Diagnostics::UpdateCharParams()
{
}

void Span_Check_Diagnostics::registerTask()
{
	//Add to SMC+ xml
    //Register(
	//"Span Check Diagnostics",
	//keTSKTYPE_DIAGNOSTICS,
	//"00000",
	//"001",
	//"Check Cal Span Functionality");

    //// Declare target instrument type
    //DeclareTargetType(csc::keInstrumentType_HDVI);
}

bool Span_Check_Diagnostics::test()
{
    bool Passed;
    char szbuffer[100];
    double measured_Voltage_Low,measured_Voltage_High,Swing;
    int DPS_No,ret;
    double Jupiter_PAS_Gain_Span,Jupiter_PAS_Offset_Span;
	bool reset_pushed;
    
	const char *testName = "Span Check Diagnostics";
	m_dlog->useRegistry(localRegistry);
	setCurrentTaskName(testName);
	m_dlog->DLogTestTitle(testName);
	
    Jupiter_PAS_Gain_Span = (0.002*8)*2;              //2mV/V   Zero-point=4V Measurepoint=-4V	margin=2
    Jupiter_PAS_Offset_Span = (0.2*2);                      //200mV margin=2	
    
    Passed = true;
    //Measure the GAIN DAC span on max and min value
    FOR_EACH_SEL_CH(DPS_No)
    {	
	//Select Channel
	setChannel(DPS_No);
	inst()->select(sig());

	//Connect the PAS to the pin
        inst()->setGroupMode(sig(),HDVI_PAS);			//HDVI_PAS
	inst()->writeReg(slot(),0x801010,0x204);	//Local Sense and MV Mode
	inst()->writeReg(slot(),0x801018,0xC000);	//Connect DGS to GND
	inst()->writeReg(slot(),0x80105C,0x8000);	//Set RT-DAC on Center

	//************************************************************************************************
	// The next check sets the Gain on its lowest point and measures the Output Voltage with the ADC
	// then the Gain is changed to its maximum and the measurement is done again.
	//************************************************************************************************
        inst()->setVForce(sig(),6.0,4.0);

        inst()->writeReg(slot(),0x801018,0x28);        //Disconnect Instrument Driver
        inst()->writeReg(slot(),0x801004,0x5);         //Set Sense to ForceB
        inst()->writeReg(slot(),0x801014,0xC000);      //Enable ByPass

	//Minimum Gain
	inst()->writeReg(slot(),0x801034,0x17F);
	PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);
	
	inst()->getRawADC(sig(), 1, false, 10, measured_Voltage_Low);

	//Maximum Gain
	inst()->writeReg(slot(),0x801034,0x1FF);
	PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);
	
	inst()->getRawADC(sig(), 1, false, 10, measured_Voltage_High);
	
        Swing = (measured_Voltage_High - measured_Voltage_Low);

        sprintf(szbuffer, "DPS%d PAS Gain Span", DPS_No);
        ret = ReportMsrmntResultOSI(
        		getTestID( DPS_No),
                        getCurrentTaskName(), 
						U_NULL,//Jupiter_PAS_Gain_Span/2, 
                        0.000, 
                        Swing, 
                        Jupiter_PAS_Gain_Span,			
                        szbuffer);


       if (ret == keTR_FAILED) 
   	    Passed = false;
	    
       if (m_iAction == keCMD_REPEAT_MEASUREMENT) 
       {
       		m_dlog->DLogTestMessage(1, "Repeating the measurement\n");
               	continue;
       }

       if (m_iAction == keCMD_STOP) 
       {
       		m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "Aborting\n");
                setAbort();
                return Passed;
       }
		reset_pushed = DiagSupportLib::DiagUserReset();
		if (reset_pushed) {
			setAbort();
			string str = static_cast<string>(DiagSupportLib::GetExternalName());
			str += " Interrupted by User\n";
			m_dlog->DLogTestMessage(1,  str.c_str());

			return Passed;  //return UDS::RESET;
		}

	//************************************************************************************************
	// The next check sets the Offset on its lowest point and measures the Output Voltage with the ADC
	// then the Offset is changed to its maximum and the measurement is done again.
	//************************************************************************************************

	//Set Gain on 1 ||  (Swing < 0.000))
	inst()->writeReg(slot(),0x801034,0x100);
	
	//Minimum Offset
	inst()->writeReg(slot(),0x80105C,0x0000);
	PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);
	
	inst()->getRawADC(sig(), 1, false, 10, measured_Voltage_Low);

	//Maximum Offset
	inst()->writeReg(slot(),0x80105C,0xFFFF);
	PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);
	
	inst()->getRawADC(sig(), 1, false, 10, measured_Voltage_High);

        Swing = measured_Voltage_High - measured_Voltage_Low; 
        
       	//Set Offset back on the mid-point
	inst()->writeReg(slot(),0x80105C,0x7FFF);

 	sprintf(szbuffer, "DPS%d PAS Offset Span", DPS_No);	
        ret = ReportMsrmntResultOSI(
        		getTestID( TN_SUBTESTNR_OFFSET + DPS_No),
                        getCurrentTaskName(), 
						U_NULL,//Jupiter_PAS_Offset_Span/2, 
                        0.000, 
                        Swing, 
                        Jupiter_PAS_Offset_Span,			
                        szbuffer);


       if (ret == keTR_FAILED)
   	    Passed = false;
	    
       if (m_iAction == keCMD_REPEAT_MEASUREMENT) 
       {
       		m_dlog->DLogTestMessage(1, "Repeating the measurement\n");
               	continue;
       }

       if (m_iAction == keCMD_STOP) 
       {
       		m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "Aborting\n");
                setAbort();
                return Passed;
       }
		reset_pushed = DiagSupportLib::DiagUserReset();
		if (reset_pushed) {
			setAbort();
			string str = static_cast<string>(DiagSupportLib::GetExternalName());
			str += " Interrupted by User\n";
			m_dlog->DLogTestMessage(1,  str.c_str());

			return Passed;  //return UDS::RESET;
		}
       
       inst()->writeReg(slot(),0x801014,0x8000);      //Disable ByPass

       // Restore the VIS mode
       inst()->setGroupMode(sig(),HDVI_VIS);

       inst()->reset(sig(), RESET_SETTINGS); 
       inst()->reset(sig(), RESET_CONNECTIONS);       
    }	

    //************************************************************************************************
    // The next check sets the Offset of the PAS on its lowest point and measures the Output Voltage with the ADC
    // then the Offset is changed to its maximum and the measurement is done again.
    //************************************************************************************************
/*
    //Select Channel 0
    TestNo = TestNo+2;
    for (Range=0; Range<2; Range++)
    {
        for (DPS_No=0; DPS_No<2; DPS_No++)
        {   //We use a margin of 2 for the specs	
            PAS_Offset_Course_Span = (0.005)*2;                 //5mV
            PAS_Offset_Fine_Span =  (0.0005)*2;                 //0.5mV
            PAS_Gain_Course_Span =  (0.006 * 3*(Range+1))*2;    //6mV/V
            PAS_Gain_Fine_Span =  (0.0006 * 3*(Range+1))*2;     //0.6mV/V

            setChannel(DPS_No);
            inst()->select(sig());

            //Connect the PAS to the pin
            inst()->setGroupMode(sig(),HDVI_PAS);		//HDVI_PAS
            inst()->writeReg(slot(),0x801010,0x204);	//Local Sense and MV Mode
            inst()->writeReg(slot(),0x801018,0xC000);	//Connect DGS to GND
            inst()->writeReg(slot(),0x80105C,0x8000);	//Set RT-DAC on Center

            inst()->setVForce(sig(),3.0*(Range+1),0.0);

            //Set Offset Course maximum
            inst()->writeReg(slot(),0x802500+(0x10*DPS_No)+(0x20*Range),0x3FF);
            inst()->writeReg(slot(),0x80202C+(0x200*DPS_No),Range);
            PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);

            inst()->getRawADC(sig(), 3, false, 10, measured_Voltage_Low);

            //Set Offset Course minimum
            inst()->writeReg(slot(),0x802500+(0x10*DPS_No)+(0x20*Range),0x000);
            inst()->writeReg(slot(),0x80202C+(0x200*DPS_No),Range);
            PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);

            inst()->getRawADC(sig(), 3, false, 10, measured_Voltage_High);

            //Set Back to Mid-point
            inst()->writeReg(slot(),0x802500+(0x10*DPS_No)+(0x20*Range),0x1FF);

            sprintf(szbuffer, "DPS%d PAS Offset Course Span", DPS_No);	
            ret = ReportMsrmntResult(
                            
                            10 * TN_SUBTESTNR_OFFSET,
                            PAS_Offset_Course_Span/2,
                            -PAS_Offset_Course_Span,
                            (measured_Voltage_High - measured_Voltage_Low), 
                            PAS_Offset_Course_Span,			
                            szbuffer);
            TestNo = TestNo +1;

           if ((measured_Voltage_High - measured_Voltage_Low) > Jupiter_PAS_Gain_Span) 
                Passed = false;

           if (ret == keCMD_STOP) 
           {
                    Trace("Aborting\n", keDCTRACE_TERSE);
                    setAbort();
                    return Passed;
           }

            //Set Offset Fine maximum 
            inst()->writeReg(slot(),0x802504+(0x10*DPS_No)+(0x20*Range),0x3FF);
            inst()->writeReg(slot(),0x80202C+(0x200*DPS_No),Range);
            PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);

            inst()->getRawADC(sig(), 3, false, 10, measured_Voltage_Low);

            //Set Offset Fine minimum 
            inst()->writeReg(slot(),0x802504+(0x10*DPS_No)+(0x20*Range),0x000);
            inst()->writeReg(slot(),0x80202C+(0x200*DPS_No),Range);
            PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);

            inst()->getRawADC(sig(), 3, false, 10, measured_Voltage_High);

            //Set Back to Mid-point
            inst()->writeReg(slot(),0x802504+(0x10*DPS_No)+(0x20*Range),0x1FF);

            sprintf(szbuffer, "DPS%d PAS Offset Fine Span", DPS_No);	
            ret = ReportMsrmntResult(
                            
                            11 * TN_SUBTESTNR_OFFSET,
                            PAS_Offset_Fine_Span/2, 
                            -PAS_Offset_Fine_Span, 
                            (measured_Voltage_High - measured_Voltage_Low), 
                            PAS_Offset_Fine_Span,			
                            szbuffer);
           TestNo = TestNo +1;

           if ((measured_Voltage_High - measured_Voltage_Low) > Jupiter_PAS_Gain_Span) 
                Passed = false;

           if (ret == keCMD_STOP) 
           {
                    Trace("Aborting\n", keDCTRACE_TERSE);
                    setAbort();
                    return Passed;
           }

            inst()->setVForce(sig(),3.0*(Range+1),3.0*(Range+1));

            //Set Gain Course maximum
            inst()->writeReg(slot(),0x802508+(0x10*DPS_No)+(0x20*Range),0x000);
            inst()->writeReg(slot(),0x80202C+(0x200*DPS_No),Range);
            PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);

            inst()->getRawADC(sig(), 0, false, 10, measured_Voltage_Low);

            //Set Gain Course minimum
            inst()->writeReg(slot(),0x802508+(0x10*DPS_No)+(0x20*Range),0x3FF);
            inst()->writeReg(slot(),0x80202C+(0x200*DPS_No),Range);
            PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);

            inst()->getRawADC(sig(), 0, false, 10, measured_Voltage_High);

            //Set Back to Mid-point
            inst()->writeReg(slot(),0x802508+(0x10*DPS_No)+(0x20*Range),0x1FF);

            sprintf(szbuffer, "DPS%d PAS Gain Course Span", DPS_No);	
            ret = ReportMsrmntResult(
                            
                            20 * TN_SUBTESTNR_OFFSET,
                            PAS_Gain_Course_Span/2,	
                            -PAS_Gain_Course_Span,
                            (measured_Voltage_High - measured_Voltage_Low), 
                            PAS_Gain_Course_Span,			
                            szbuffer);
           TestNo = TestNo +1;


           if ((measured_Voltage_High - measured_Voltage_Low) > Jupiter_PAS_Gain_Span) 
                Passed = false;

           if (ret == keCMD_STOP) 
           {
                    Trace("Aborting\n", keDCTRACE_TERSE);
                    setAbort();
                    return Passed;
           }

            //Set Gain Fine maximum 
            inst()->writeReg(slot(),0x80250C+(0x10*DPS_No)+(0x20*Range),0x000);
            inst()->writeReg(slot(),0x80202C+(0x200*DPS_No),Range);
            PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);

            inst()->getRawADC(sig(), 0, false, 10, measured_Voltage_Low);

            //Set Gain Fine minimum
            inst()->writeReg(slot(),0x80250C+(0x10*DPS_No)+(0x20*Range),0x3FF);
            inst()->writeReg(slot(),0x80202C+(0x200*DPS_No),Range);
            PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);

            inst()->getRawADC(sig(), 0, false, 10, measured_Voltage_High);

            //Set Back to Mid-point
            inst()->writeReg(slot(),0x80250C+(0x10*DPS_No)+(0x20*Range),0x1FF);

            sprintf(szbuffer, "DPS%d PAS Gain Fine Span", DPS_No);	
            ret = ReportMsrmntResult(
                            
                            21 * TN_SUBTESTNR_OFFSET,
                            PAS_Gain_Fine_Span/2,
                            -PAS_Gain_Fine_Span,
                            (measured_Voltage_High - measured_Voltage_Low), 
                            PAS_Gain_Fine_Span,			
                            szbuffer);
           TestNo = TestNo +1;


           if ((measured_Voltage_High - measured_Voltage_Low) > Jupiter_PAS_Gain_Span) 
                Passed = false;

           if (ret == keCMD_STOP) 
           {
                    Trace("Aborting\n", keDCTRACE_TERSE);
                    setAbort();
                    return Passed;
           }
           
           inst()->reset(sig(), RESET_CONNECTIONS); 
           inst()->reset(sig(), RESET_SETTINGS); 

        }
    }
*/    
    setResult(Passed);

    return Passed; 
}

