//Linux Style EOL
/***************************************************************************************
 **	 _    _ _______      _______    _____      _ _ _               _   _                
 **	| |  | |  __ \ \    / /_   _|  / ____|    | (_) |             | | (_)               
 **	| |__| | |  | \ \  / /  | |   | |     __ _| |_| |__  _ __ __ _| |_ _  ___  _ __     
 **	|  __  | |  | |\ \/ /   | |   | |    / _` | | | '_ \| '__/ _` | __| |/ _ \| '_ \    
 **	| |  | | |__| | \  /   _| |_  | |___| (_| | | | |_) | | | (_| | |_| | (_) | | | |   
 **	|_|  |_|_____/   \/   |_____|  \_____\__,_|_|_|_.__/|_|  \__,_|\__|_|\___/|_| |_|   
 **                                 
 **                                                                                      
 **	FILE:		CSHDVICalibration.cpp                                                   
 **	DESCRIPTION:	Implementation of HDVI Calibration
 **	COPYRIGHTS:	(c)2007 www.salland.com
 **
 ***************************************************************************************/

/* Revision History
 *
 * May 1st 2007, DJS: Created
 * Jan 15th 2010, RGB: Changed for Write Enable bits (indicated by  )
 *
 * Revision: $Rev: 948 $
 * End revision history */

#ifdef WIN32
#include <windows.h>
#define  strcasecmp  stricmp

#else
#include <unistd.h>
#endif

#include <string>
#include "CSCHDVICalibration.h"
#include <cmath>

#include "PhxUtils.h"
#include "DcvPmu.h"

// Using Phoenix pmu resources
#include "testerbus/manager/TesterBusIf.h"

#include "TestIDRegistryHdvi_cal.h"	// Discuss with Lew
#include "DcvDlogControl.h"

using namespace LTXC;
using namespace std;
using namespace CSC::DMD;
using namespace CSCHDVI;
using namespace CSCHDVI::REGDEF;

// debugging
//#define Capture_MI // enable when debug information must be shown.
//#define LOG_CAL_DETAIL // enable when debug information must be shown.
//#define TEMP_TRACE  //Enable temperature trace during calibration
//#define LOG_CAL_DETAIL_MI // enable when debug information must be shown.
//#define USE_EXTERNAL_METER

#define	WRITE_BOARD(x,y)	inst()->writeReg(slot(),x,y)
#define	WRITE(x,y)			for(int iBoardWrite=0;iBoardWrite<boardCount();iBoardWrite++) {setBoardActive(iBoardWrite);inst()->writeReg(slot(),x,y);}; setBoardActive(0)
#define	READ(x,y)			inst()->readReg(slot(),x,y)

//version stuff
#define __CSCHDVIVERSION "$Rev: 948 $"

std::string CHDVICalRecordTemperature::getBuildDate()
{
	return __DATE__;
}

std::string CHDVICalRecordTemperature::getBuildTime()
{
	return __TIME__;
}

csc::UINT32 CHDVICalRecordTemperature::getVersion()
{
	std::string strrev = __CSCHDVIVERSION;
	strrev = strrev.substr(5);
	return atol(strrev.c_str());
}

void CHDVICalRecordTemperature::UpdateCharParams()
{
}

bool CHDVICalRecordTemperature::test()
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

std::string CSHDVIGeneralCalibration::getBuildDate()
{
	return __DATE__;
}

std::string CSHDVIGeneralCalibration::getBuildTime()
{
	return __TIME__;
}

csc::UINT32 CSHDVIGeneralCalibration::getVersion()
{
	std::string strrev = __CSCHDVIVERSION;
	strrev = strrev.substr(5);
    return atol(strrev.c_str());
}

std::string CSHDVIChannelCalibration::getBuildDate()
{
	return __DATE__;
}

std::string CSHDVIChannelCalibration::getBuildTime()
{
	return __TIME__;
}

csc::UINT32 CSHDVIChannelCalibration::getVersion()
{
	std::string strrev = __CSCHDVIVERSION;
	strrev = strrev.substr(5);
    return atol(strrev.c_str());
}

void CSHDVIGeneralCalibration::UpdateCharParams()
{
}

/* Class implementations */
void CSHDVIGeneralCalibration::registerTask()
{

}

bool CSHDVIGeneralCalibration::test()
{
    int currentChannel;
    char CalFileName[MaxLen];
    int iPassFail= keTR_PASSED;
	bool reset_pushed;

	setCurrentTaskName("General Calibration");
	m_dlog->useRegistry(localRegistry);
	m_dlog->DLogTestTitle(getCurrentTaskName()); 

    // Get Slot of the board being tested
	std::vector<int> vSlot;
    DiagSupportLib::GetTargetLocation(vSlot);
   
    if((vSlot.size() < 1))
    {
       // React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "No slot information provided.");
       setAbort();
       return keTR_ABORTED;
    }

	for(unsigned int iBoard=0;iBoard<ActualHDVICalDataset.size();iBoard++)
	{
		delete ActualHDVICalDataset[iBoard];
	}
	ActualHDVICalDataset.clear();

	for(int iBoard=0;iBoard<boardCount();iBoard++)
	{
		ActualHDVICalDataset.push_back(new HDVICalDataset());
	}

	int iSlot = vSlot[0];

	// check if a dib is present
	if(isDIBPresent()==true)
	{
		// dib is present ->abort
       m_dlog->DLogFailMessage(iSlot, 0, 0, getCurrentTaskName(), "HDVI Calibration is only possible without DIB.");
       setAbort();
       return keTR_ABORTED;
    }    
    
    // first initialize the calibration dataset.
    m_dlog->DLogTestMessage(1, "Init General calfactors");

    for (currentChannel = 0; currentChannel< HDVI_NUM_CHANNELS; currentChannel++)
    {
        // init all calfactors; not only from the available channels!
		for(int iBoard=0;iBoard<boardCount();iBoard++)
		{
			InitCalFactors(board(), currentChannel);
		}
	}

    sprintf(CalFileName,"%s/%s%d%s","/tmp",CALDATAFILENAME,slot(),CALDATAFILEEXT);

    // try to save and load calfactor file
    m_dlog->DLogTestMessage(1, CalFileName);


	if(ActualHDVICalDataset[board()]->SaveData(CalFileName))
    {
        m_dlog->DLogFailMessage(iSlot, 0, 0, getCurrentTaskName(), "Not possible to create Initial Calfile.");
        setAbort();
		iPassFail = keTR_ABORTED;
    }
    else
	{
        m_dlog->DLogTestMessage(1, "Initial Calfile created.");
	}

	if(!ActualHDVICalDataset[board()]->LoadData(CalFileName))
    {
        m_dlog->DLogFailMessage(iSlot, 0, 0, getCurrentTaskName(), "No Calfile available.");
        setAbort();
		iPassFail = keTR_ABORTED;
    }
    else
	{
		m_dlog->DLogTestMessage(1, "Calfile loaded.");
	}

    // reset board
    for (currentChannel = firstChannel(); currentChannel <= lastChannel(); currentChannel++)
    {
       setChannel(currentChannel);	// select 1st available channel       
       // reset channel
       inst()->reset(sig(),RESET_SETTINGS);
       inst()->reset(sig(),RESET_CONNECTIONS);
    }   

    // 1st calibration step: do the resistor calibration.
    iPassFail = DoResistorCalibration(iSlot);     
            
    if(result() == keTR_ABORTED)
        return iPassFail;

    // reset board
    for (currentChannel = firstChannel(); currentChannel <= lastChannel(); currentChannel++)
    {
       setChannel(currentChannel);	// select 1st available channel       
       // reset channel
       inst()->reset(sig(),RESET_SETTINGS);
       inst()->reset(sig(),RESET_CONNECTIONS);
    }   

    reset_pushed = DiagSupportLib::DiagUserReset();
	if (reset_pushed)
	{
		setAbort();
		string str = static_cast<string>(DiagSupportLib::GetExternalName());
		str += " Interrupted by User";
         m_dlog->DLogTestMessage(1,  str.c_str());

         return iPassFail;
    }

    // 2nd step: adc calibration (ch 0,8,16,24,36,48,56,64,72) etc.
    //m_dlog->DLogTestMessage(1, "Do ADC calibration");
    if(iPassFail == keTR_PASSED)
    {
   	for (currentChannel = firstChannel(); currentChannel <= lastChannel(); currentChannel+=8)
   	{   	
            iPassFail = DoAdcCalibration(currentChannel,iSlot);
            
			if(result() == keTR_ABORTED)
			{
				return iPassFail;
			}

			reset_pushed = DiagSupportLib::DiagUserReset();
			if (reset_pushed) {
				setAbort();
				string str = static_cast<string>(DiagSupportLib::GetExternalName());
				str += " Interrupted by User";
				 m_dlog->DLogTestMessage(1,  str.c_str());

				 return iPassFail;
			}
	}
    }

    // reset board
    for (currentChannel = firstChannel(); currentChannel <= lastChannel(); currentChannel++)
    {
       setChannel(currentChannel);	// select 1st available channel
       // reset channel
       inst()->reset(sig(),RESET_SETTINGS);
       inst()->reset(sig(),RESET_CONNECTIONS);
    }         

    if(iPassFail != keTR_ABORTED)
    {
		if(ActualHDVICalDataset[board()]->SaveData(CalFileName)==true)
		{
			m_dlog->DLogFailMessage(iSlot, 0, 0, getCurrentTaskName(), "Not possible to create Calfile.");
			setAbort();
			iPassFail = keTR_ABORTED;
		}
		else
		{
           m_dlog->DLogTestMessage(1, "General calibration data saved.");
    }
	}
    return iPassFail;
}

/**
  *	Does the ADC calibration of this board.
  *
  *	\param	iBoardNumber:	Number of the board which must be calibrated.
  *
  *	\return	bool pass/fail flag
  */
int CSHDVIGeneralCalibration::DoAdcCalibration(int iChannel, int iBoardNumber)         // calibration of the ADC
{
    // declarations
    double dblAdcGain, dblAdcOffset, dblAdcGainSave, dblAdcOffsetSave;
    double dblForceLow, dblForceHigh, dblForceRange;
    double dblMeasAdcLow, dblMeasAdcHigh, dblMeasAdcZero;
    double dblMeasTotal;
    double dblRefMeasureLow, dblRefMeasureHigh, dblRefMeasureZero;
    int iMaxCalLoops, iCurrentCalLoop;
    bool bWithinAccuracy;
    int iPassFail= keTR_PASSED;
	bool reset_pushed;
	const JupiterVRanges AdcCalVrange[]={VR0, VR1, VR2, VR3};
    int RangeCounter = 0;
    int iSubChannelCounter;
    signed int lngAdcHexCalFactor;    
    csc::UINT32 ulHexRead;
    char szLogBuffer[MaxLen];
    //signed int lTemp;
    JupiterVRanges CurrentVrange;
    
	const double gainLimit      = 100e-6 * getLimitSpec(); // ppm
	const double offsetLimit    = 80e-6  * getLimitSpec(); // ppm
	const double offsetLimitVR0 = 120e-6 * getLimitSpec(); // ppm

    // instrument initialization. 

	m_meter = getDMM();
	if(m_meter)
	{
		m_meter->confVoltRng(A3458A_defaultVolt, 1);	 // configure as voltage ->line now only available for reference purpose.
		m_meter->setNPLC(A3458A_Volt,2);
	}

    // configure hdvi
    setChannel(iChannel);	// select 1st available channel   

    // reset channel
    inst()->reset(sig(),RESET_SETTINGS);
    inst()->reset(sig(),RESET_CONNECTIONS);
    PhxUtils::DmdBus_waitMilliSecDly(slot(), 50);

    inst()->connectCal(sig(),(calRelayOptions)(CALRELAY_FORCE|CALRELAY_GUARD));    
    inst()->connectCalLoad(sig(),(calLoadOptions)(CALLOAD_VIHiS|CALLOAD_VIHiF|CALLOAD_AD_Hi|CALLOAD_CAP_1nF));      // connect when only voltage is checked.
    
    // set channel to vis mode    
    inst()->setGroupMode(sig(),HDVI_VIS);
    // set to VFVM mode, 
    inst()->setForceMode(sig(),VFVM);    
    inst()->setAccuracyMode(sig(),HDVI_ACCURACY_LOW);
    
    for(RangeCounter=0; RangeCounter <=3; RangeCounter++)
        {
        // data initialization	
        bWithinAccuracy = false;
        dblAdcGainSave = 1.0;
        dblAdcOffsetSave = 0.0;   
        iMaxCalLoops = 6;
        iCurrentCalLoop = 0;       
        CurrentVrange=AdcCalVrange[RangeCounter];
                
        dblForceHigh = AdcVHi[RangeCounter]*0.6;
        dblForceLow = -dblForceHigh;
        
        if(dblForceHigh<3.6)        
		{
            dblForceRange = 3.6;    // VR1 of FV 
		}
		else
		{
            dblForceRange = 7.0;	// set force voltage range = VR2
		}
        
        if(dblForceHigh > dblForceRange)
		{
            dblForceHigh = dblForceRange;
		}
        
        if(dblForceLow < -dblForceRange)
		{
            dblForceLow = -dblForceRange;        
		}

		// start calibration loop
		while(!bWithinAccuracy && (iCurrentCalLoop<=iMaxCalLoops))
        {               
            // calculate and write correction gain and offset value for ADC.
            lngAdcHexCalFactor = ulCalculateAdcCalFactor(dblAdcGainSave, dblAdcOffsetSave , CurrentVrange);
            
            inst()->setVForce(sig(),dblForceRange, 0.0); 
            // set gain and offset values for driving jupiter
            waitForHdviReady();
			WRITE_BOARD( REG_GAIN_FV, 0x7FFF);
			WRITE_BOARD( REG_OFFSET_FV, 0x7FFF);
            // set right connection into jupiter
			WRITE_BOARD(REG_FORCE_SENSE_CONN, 0xC003); // con EF_FB and set dgs.
			WRITE_BOARD(REG_FEEDBACK_CONTROL,0x200);	// set monitor feedback to ext sense.
            waitForHdviReady();
            inst()->turnOn(sig());   // now do not a gate on                  
            WriteAdcHexCalFactor(iChannel, CurrentVrange, lngAdcHexCalFactor);                        
            // temporary because of fpga issue
            WriteAdcHexCalFactor(iChannel, VR3, lngAdcHexCalFactor);            
            // reroute the ADC:
            waitForHdviReady();

			READ(REG_MEAS_CONFIG, ulHexRead);
			ulHexRead = ulHexRead & 0x3000;

            switch(CurrentVrange)
            {
                case VR0:
                    ulHexRead = ulHexRead | 0x3;
                    break;
                case VR1:                    
                case VIR:
                    ulHexRead = ulHexRead | 0x2;
					break;
                case VR2:
                    ulHexRead = ulHexRead | 0x1;
                    break;
                case VR3:
                    ulHexRead = ulHexRead;
                    break;
            }
            
            waitForHdviReady();
			WRITE(REG_MEAS_CONFIG, ulHexRead | 0x4008); //
            
            PhxUtils::DmdBus_waitMilliSecDly(slot(), 5);
            
            // first measure the adc and agilent when the short on the calbus is closed.
            inst()->disconnectCalLoad(sig(),(calLoadOptions)(CALLOAD_VIHiS|CALLOAD_VIHiF|CALLOAD_AD_Hi|CALLOAD_CAP_1nF));
            PhxUtils::DmdBus_waitMilliSecDly(slot(), 20);
            inst()->connectCalLoad(sig(),(calLoadOptions)(CALLOAD_AD_Hi|CALLOAD_SHORT));      // connect when only voltage is checked.                        
            PhxUtils::DmdBus_waitMilliSecDly(slot(), 20);
            // measure with Calibration instrument.
			if(m_meter)
			{
				m_meter->readMeter(dblRefMeasureZero);                        
			}

            // measure with ADC.        
            dblMeasTotal = 0.0;
            for(int t=0;t<10;t++)
            {
                dblMeasAdcZero = dblDoADCMeasurement(CurrentVrange);
                dblMeasTotal = dblMeasTotal + dblMeasAdcZero;
            }
            dblMeasAdcZero = dblMeasTotal/10.0;
            // done.. reconnect the original cal configuration.
            inst()->disconnectCalLoad(sig(),(calLoadOptions)(CALLOAD_AD_Hi|CALLOAD_SHORT));      // connect when only voltage is checked.                        
            PhxUtils::DmdBus_waitMilliSecDly(slot(), 20);
            inst()->connectCalLoad(sig(),(calLoadOptions)(CALLOAD_VIHiS|CALLOAD_VIHiF|CALLOAD_AD_Hi|CALLOAD_CAP_1nF));
            PhxUtils::DmdBus_waitMilliSecDly(slot(), 20);                        

            // now go back and measure the voltages
			// let VI force to 20% of ADC range ->here the Fv is uncalibrated, so the agilent is the reference we want to use.
            inst()->setVForce(sig(),dblForceRange, dblForceLow); 
            // set gain and offset values        
            waitForHdviReady();
			WRITE_BOARD( REG_GAIN_FV, 0x7FFF);
			WRITE_BOARD( REG_OFFSET_FV, 0x7FFF);
            // set right connection into jupiter
			WRITE_BOARD(REG_FORCE_SENSE_CONN, 0xC003); // con EF_FB and set dgs.
			WRITE_BOARD(REG_FEEDBACK_CONTROL,0x200);	// set monitor feedback to ext sense.
            waitForHdviReady();
            inst()->turnOn(sig());   // gate on                  
            WriteAdcHexCalFactor(iChannel, CurrentVrange, lngAdcHexCalFactor);            
            
            // temporary because of fpga issue
            WriteAdcHexCalFactor(iChannel, VR3, lngAdcHexCalFactor);            
            // reroute the ADC:
            waitForHdviReady();

			READ(REG_MEAS_CONFIG, ulHexRead);
			ulHexRead = ulHexRead & 0x3000;

			ulHexRead = 0;
            switch(CurrentVrange)
            {
                case VR0:
                    ulHexRead =ulHexRead | 0x3;
                    break;
                case VR1:                    
                case VIR:
                    ulHexRead =ulHexRead | 0x2;
                    break;
                case VR2:
                    ulHexRead =ulHexRead | 0x1;
                    break;
                case VR3:
                    ulHexRead =ulHexRead;
                    break;
            }
            
            waitForHdviReady();
			WRITE_BOARD(REG_MEAS_CONFIG, ulHexRead | 0x4008);
            
            PhxUtils::DmdBus_waitMilliSecDly(slot(), 5);
            // measure with Calibration instrument.
			if(m_meter)
			{
				m_meter->readMeter(dblRefMeasureLow);
			}
                        
            // measure with ADC.        
            dblMeasAdcLow = dblDoADCMeasurement(CurrentVrange);
            
            // let VI force appr 80% of ADC range 
            inst()->setVForce(sig(),dblForceRange, dblForceHigh);
            // set gain and offset values
			WRITE_BOARD( REG_GAIN_FV, 0x7FFF);
			WRITE_BOARD( REG_OFFSET_FV, 0x7FFF);
            // set right connection into jupiter
			WRITE_BOARD(REG_FORCE_SENSE_CONN, 0xC003); // con EF_FB
			WRITE_BOARD(REG_FEEDBACK_CONTROL,0x200);	// set monitor feedback to ext sense.
			waitForHdviReady();
			WRITE_BOARD(REG_MEAS_CONFIG, ulHexRead | 0x4008); //

            // wait some time
            PhxUtils::DmdBus_waitMilliSecDly(slot(), 5);
            // measure with Calibration instrument.
			if(m_meter)
			{
				m_meter->readMeter(dblRefMeasureHigh);
			}

            // measure with ADC.        
            dblMeasAdcHigh = dblDoADCMeasurement(CurrentVrange);

			// measurements done ->clsoe down
            inst()->turnOff(sig());

            // calculate gain and offset correction for ADC.    	
            if (dblMeasAdcHigh != dblMeasAdcLow) // verify because otherwise we get division by zero. we do not want that.
            {
                    dblAdcGain =  (dblRefMeasureHigh - dblRefMeasureLow) / (dblMeasAdcHigh - dblMeasAdcLow);
                    dblAdcOffset = (dblRefMeasureHigh - (dblAdcGain * dblMeasAdcHigh));                    
            }
            else
            {
                    dblAdcGain = 1.0; // unwanted situation
                    dblAdcOffset = 0.0;
                    sprintf(szLogBuffer,"ADC Calibration error (divide by zero) [ MeasAdcHigh = MeasAdcLow ]");
					m_dlog->DLogFailMessage(slot(), channel(), 1000000, getCurrentTaskName(), szLogBuffer);
                    iPassFail = keTR_FAILED; // finish this loop.	
            }

            
            // verify if the last gain and offset values are within accuracy.    	
            bWithinAccuracy=true;
            if(iCurrentCalLoop>0)
            {
                    if(fabs(dblAdcGain-1.0) > gainLimit) // gain > 50ppm
                    {
                        bWithinAccuracy=false;
                    }
                    if(RangeCounter>0)
                    {
                        if(fabs(dblAdcOffset/(AdcVHi[RangeCounter]*2.0)) > offsetLimit) // offset > 50ppm of FSR
                        {
                            bWithinAccuracy=false;
                        }    
                    }
                    else
                    {
                        if(fabs(dblMeasAdcZero) > offsetLimitVR0) // offset > 100ppm of FSR
                        {
                            bWithinAccuracy=false;
                        }    
                    }
            }
            else
			{
				bWithinAccuracy=false;
			}
            
            if(bWithinAccuracy==false)
            {
                // calculate gain and offset who are saved to use as a correction factor.    	
                // this is only done when the results with the used gain and offset are not within accuracy.
				if(HWREV_3_OR_NEWER)
				{
                    dblAdcOffset = dblAdcOffset/4.0;
				}

                dblAdcGainSave = dblAdcGainSave * dblAdcGain;    	
                // we now use the measurement on the short to correct the offset error.
                dblAdcOffsetSave = dblAdcOffsetSave - (dblMeasAdcZero/4.0);
            }

            // save dblAdcGainSave and dblAdcOffsetSave correction values
            switch(CurrentVrange)
            {                
                case VR0:
					ActualHDVICalDataset[board()]->SetCalValue(iChannel, HDVI_CF_ADC_M8_G, dblAdcGainSave);
					ActualHDVICalDataset[board()]->SetCalValue(iChannel, HDVI_CF_ADC_M8_O, dblAdcOffsetSave);
                    break;
                case VR1:
                case VIR:
					ActualHDVICalDataset[board()]->SetCalValue(iChannel, HDVI_CF_ADC_M4_G, dblAdcGainSave);
					ActualHDVICalDataset[board()]->SetCalValue(iChannel, HDVI_CF_ADC_M4_O, dblAdcOffsetSave);
                    break;
                case VR2:
					ActualHDVICalDataset[board()]->SetCalValue(iChannel, HDVI_CF_ADC_M2_G, dblAdcGainSave);
					ActualHDVICalDataset[board()]->SetCalValue(iChannel, HDVI_CF_ADC_M2_O, dblAdcOffsetSave);
                    break;
                case VR3:
					ActualHDVICalDataset[board()]->SetCalValue(iChannel, HDVI_CF_ADC_G, dblAdcGainSave);
					ActualHDVICalDataset[board()]->SetCalValue(iChannel, HDVI_CF_ADC_O, dblAdcOffsetSave);
                    break;
            }

            lngAdcHexCalFactor = ulCalculateAdcCalFactor(dblAdcGainSave,  dblAdcOffsetSave, CurrentVrange);
            iCurrentCalLoop++;
        }
                
        // save dblAdcGainSave and dblAdcOffsetSave correction values also for other channels on this adc.
        for(iSubChannelCounter=0;iSubChannelCounter<8;iSubChannelCounter++)
        {
            switch(CurrentVrange)
            {                
                case VR0:
					ActualHDVICalDataset[board()]->SetCalValue(iChannel+iSubChannelCounter, HDVI_CF_ADC_M8_G, dblAdcGainSave);
					ActualHDVICalDataset[board()]->SetCalValue(iChannel+iSubChannelCounter, HDVI_CF_ADC_M8_O, dblAdcOffsetSave);
                    break;
                case VR1:
                case VIR:
					ActualHDVICalDataset[board()]->SetCalValue(iChannel+iSubChannelCounter, HDVI_CF_ADC_M4_G, dblAdcGainSave);
					ActualHDVICalDataset[board()]->SetCalValue(iChannel+iSubChannelCounter, HDVI_CF_ADC_M4_O, dblAdcOffsetSave);
                    break;
                case VR2:
					ActualHDVICalDataset[board()]->SetCalValue(iChannel+iSubChannelCounter, HDVI_CF_ADC_M2_G, dblAdcGainSave);
					ActualHDVICalDataset[board()]->SetCalValue(iChannel+iSubChannelCounter, HDVI_CF_ADC_M2_O, dblAdcOffsetSave);
                    break;
                case VR3:
					ActualHDVICalDataset[board()]->SetCalValue(iChannel+iSubChannelCounter, HDVI_CF_ADC_G, dblAdcGainSave);
					ActualHDVICalDataset[board()]->SetCalValue(iChannel+iSubChannelCounter, HDVI_CF_ADC_O, dblAdcOffsetSave);
                    break;
            }
            lngAdcHexCalFactor = ulCalculateAdcCalFactor(dblAdcGainSave, dblAdcOffsetSave , CurrentVrange);            
            WriteAdcHexCalFactor(iChannel+iSubChannelCounter, CurrentVrange, lngAdcHexCalFactor);            
        }
        
        // check if calibration is pass or not.    
        if(bWithinAccuracy == false)
        {
            // the ADC is not within accuracy
            iPassFail = keTR_FAILED; // finish this loop.	
        }
        
		// widend limits by a factor 3
        sprintf(szLogBuffer,"Range %d Gain Error in ppm",RangeCounter);        
        /*int ret =*/ ReportMsrmntResultOSI( 
                            getTestID(HDVI_TN_CAL_ADC, RangeCounter * TN_RANGE_OFFSET),
                            getCurrentTaskName(), 
                            U_NULL,
					-gainLimit*1e6*3,
                            (dblAdcGain-1.0)*1e6, 
					gainLimit*1e6*3,
                            szLogBuffer);
        
		reset_pushed = DiagSupportLib::DiagUserReset();
		if (reset_pushed)
		{
			 setAbort();
			 string str = static_cast<string>(DiagSupportLib::GetExternalName());
			 str += " Interrupted by User";
			 m_dlog->DLogTestMessage(1,  str.c_str());
			 return iPassFail;
		}

        sprintf(szLogBuffer,"Range %d Offset Error",RangeCounter);   // in uV     
		if(RangeCounter == 0)
		{
            /*ret =*/ ReportMsrmntResultOSI( 
                                getTestID(HDVI_TN_CAL_ADC, TN_SUBTESTNR_OFFSET + RangeCounter * TN_RANGE_OFFSET),
                                getCurrentTaskName(), 
                                U_V,
                                //SPR 1334557 - Remove muliplier
                                -((offsetLimit * (AdcVHi[RangeCounter] * 2.0)) + (30 *1e-6)), 
                                dblAdcOffset, 
                                (offsetLimit * (AdcVHi[RangeCounter] * 2.0)) + (30 *1e-6), 
                                szLogBuffer);
		}
		else
		{
            /*ret =*/ ReportMsrmntResultOSI( 
                                getTestID(HDVI_TN_CAL_ADC, TN_SUBTESTNR_OFFSET + RangeCounter * TN_RANGE_OFFSET),
                                getCurrentTaskName(), 
				U_V,
                                //SPR 1334557 - Remove muliplier
                                -(offsetLimit * (AdcVHi[RangeCounter] * 2.0)), 
                                dblAdcOffset, 
                                offsetLimit * (AdcVHi[RangeCounter] * 2.0), 
                                szLogBuffer);
		}

		reset_pushed = DiagSupportLib::DiagUserReset();
		if (reset_pushed)
		{
			 setAbort();
			 string str = static_cast<string>(DiagSupportLib::GetExternalName());
			 str += " Interrupted by User";
			 m_dlog->DLogTestMessage(1,  str.c_str());
			 return iPassFail;
		}

        sprintf(szLogBuffer,"Range %d Gain ",RangeCounter);        
        /*ret =*/ ReportMsrmntResultOSI( 
                            getTestID(HDVI_TN_CAL_ADC, RangeCounter * TN_RANGE_OFFSET + 1),
                            getCurrentTaskName(), 
                            U_NULL,
                            0.0, 
                            dblAdcGainSave, 
                            2.0, 
                            szLogBuffer);
        
		reset_pushed = DiagSupportLib::DiagUserReset();
		if (reset_pushed)
		{
			setAbort();
			string str = static_cast<string>(DiagSupportLib::GetExternalName());
			str += " Interrupted by User";
			m_dlog->DLogTestMessage(1,  str.c_str());
			 return iPassFail;
		}

        sprintf(szLogBuffer,"Range %d Offset",RangeCounter);    //in uV     
        /*ret =*/ ReportMsrmntResultOSI( 
                            getTestID(HDVI_TN_CAL_ADC, TN_SUBTESTNR_OFFSET + RangeCounter * TN_RANGE_OFFSET + 1),
                            getCurrentTaskName(), 
                            U_V,
                            //SPR 1334557 - Change limits to mV
                            -AdcVHi[RangeCounter] * 1e-3, 
                            dblAdcOffsetSave, 
                            AdcVHi[RangeCounter] * 1e-3, 
                            szLogBuffer);
    }             

    // reset jupiter
	WRITE_BOARD(REG_FORCE_SENSE_CONN, 0x8002); // con EF_FB
	WRITE_BOARD(REG_FEEDBACK_CONTROL,0x200);	// set monitor feedback to ext sense.

    // disconnect calbus.
    inst()->disconnectCalLoad(sig(),(calLoadOptions)(CALLOAD_VIHiS|CALLOAD_VIHiF|CALLOAD_AD_Hi|CALLOAD_CAP_1nF));
    inst()->disconnectCal(sig(),(calRelayOptions)(CALRELAY_FORCE|CALRELAY_GUARD));        
    PhxUtils::DmdBus_waitMilliSecDly(slot(), 20);
    
	WRITE_BOARD( REG_TEST_COMMAND, 0x10);
    // resetmeter.
    inst()->reset(sig(),RESET_SETTINGS);
    inst()->reset(sig(),RESET_CONNECTIONS);
    
	return iPassFail;
}

/* ADC Measurement functionality for calibration */

/**
  *	takes ADC measurement into voltage mode
  *
  *	\param	eVrange:	Number of the board which must be calibrated.
  *
  *	\return	double value
  */
double CSHDVIGeneralCalibration::dblDoADCMeasurement(JupiterVRanges eVrange)
{
	// starts a measurement with the ADC and returns the read value.
	// this measurement is different becasue no DGS measurement is done.

	double dblDivider = 1.0;
	double dblResult;
	signed int ulHexResult = 0x0;
	csc::UINT32 ulHexResult_high, ulHexResult_low;
        csc::UINT32 ulAdcTestCmdReg;

	double dblVreference = 2.5;
        
        double dblVSwing = dblVreference * 8.0;    

        // read adc test command register 
        waitForHdviReady();	
        inst()->readReg(slot(),REG_ADC_RESULT_LOW,ulAdcTestCmdReg);        
        ulAdcTestCmdReg = ulAdcTestCmdReg & 0xFFFC; // cut off last 2 bitd	
        waitForHdviReady();	

        // the divider is related to the range which is set.
        switch(eVrange)
        {
            case VR0:
                dblDivider = 8.0;
                break;
            case VR1:
            case VIR:   // range also normally used for current.
                dblDivider = 4.0;
                break;
            case VR2:
                dblDivider = 2.0;
                break;
            case VR3:
                dblDivider = 1.0;
                break;                
        }
			
	// wait until board is available
	waitForHdviReady();
	
	WRITE_BOARD( REG_MEAS_CONFIG, 0x01A0);	// set Average counter
	WRITE_BOARD( REG_TEST_CTRL,	0x0001);	// start ADC conversion
	
	PhxUtils::DmdBus_waitMilliSecDly(slot(), 5);     //was 50
	
	waitForHdviReady();	
	READ(REG_ADC_RESULT_LOW,ulHexResult_low);
	waitForHdviReady();
	READ(REG_ADC_RESULT_HIGH,ulHexResult_high);
        	
	ulHexResult = (ulHexResult_high <<16) + ulHexResult_low;
        
	// todo: verify readout of ADC (16 bits?)
	dblResult = ((double)ulHexResult) * ((dblVSwing/65535.0) / 16.0) / dblDivider;

	return dblResult;
}

/**
  *	Does the Resistor calibration of this board.
  *
  *	\param	iBoardNumber:	Number of the board which must be calibrated.
  *
  *	\return	bool pass/fail flag
  */
int CSHDVIGeneralCalibration::DoResistorCalibration(int iBoardNumber)
{
    // declarations
    double dblActualResistance;    
    int iResistorCounter=0;
	int endResistorCounter;
    
    int iPassFail= keTR_PASSED;
    //signed int subtestnr = 0;
	bool reset_pushed;
    
    double dblExpectedResistorValue = 62.0e3;
    double dblExpectedSwitchResistance = 0.2;
    double dblExpectedTotalResistance;
    double dblLimitTolerance = 0.10; //5%
    //double dblLimitSpec;

    std::string const &testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
	m_meter = getDMM();

	if(testerType == "PHX")
	{
		endResistorCounter = HDVI_CF_RES_125E;
	}
	else
	{
		endResistorCounter = HDVI_CF_RES_SHORT;
	}	// end if (testerType == "PHX")

	if(m_meter)
	{
		m_meter->confResRng(A3458A_defaultOhm, 1);    // configure for resistance measurement.       
	}
    
    // configure hdvi
    setChannel(firstChannel());	// select 1st available channel   
    
    // reset channel
    inst()->reset(sig(),RESET_SETTINGS);
    inst()->reset(sig(),RESET_CONNECTIONS);
    PhxUtils::DmdBus_waitMilliSecDly(slot(), 50);
    // connect calbus to hdvi
    inst()->connectCal(sig(),(calRelayOptions)CALRELAY_ALL);
    
    // start calibration loop
    for(iResistorCounter = HDVI_CF_RES_64K; iResistorCounter <= endResistorCounter; iResistorCounter++)     
    {    	
        switch(iResistorCounter)
        {
            case HDVI_CF_RES_64K:
                dblExpectedResistorValue = 62000.0;
			WRITE_BOARD( REG_CAL_LOCAL, (0x100 << ((int)(iResistorCounter - HDVI_CF_RES_64K))) ); // connect right resistor to instrument.
                dblExpectedTotalResistance = dblExpectedResistorValue + dblExpectedSwitchResistance;
                //dblLimitSpec = dblExpectedTotalResistance * dblLimitTolerance * getLimitSpec();
                break;
            case HDVI_CF_RES_8K:
                dblExpectedResistorValue = 7500.0;
			WRITE_BOARD( REG_CAL_LOCAL, (0x100 << ((int)(iResistorCounter - HDVI_CF_RES_64K))) ); // connect right resistor to instrument.
                dblExpectedTotalResistance = dblExpectedResistorValue + dblExpectedSwitchResistance;
                //dblLimitSpec = dblExpectedTotalResistance * dblLimitTolerance * getLimitSpec();
                break;
            case HDVI_CF_RES_1K:
                dblExpectedResistorValue = 1000.0;
			WRITE_BOARD( REG_CAL_LOCAL, (0x100 << ((int)(iResistorCounter - HDVI_CF_RES_64K))) ); // connect right resistor to instrument.
                dblExpectedTotalResistance = dblExpectedResistorValue + dblExpectedSwitchResistance;
                //dblLimitSpec = dblExpectedTotalResistance * dblLimitTolerance * getLimitSpec();
                break;
            case HDVI_CF_RES_125E:
                dblExpectedResistorValue = 120.0;
			WRITE_BOARD( REG_CAL_LOCAL, (0x100 << ((int)(iResistorCounter - HDVI_CF_RES_64K))) ); // connect right resistor to instrument.
                dblExpectedTotalResistance = dblExpectedResistorValue + dblExpectedSwitchResistance;
                //dblLimitSpec = dblExpectedTotalResistance * dblLimitTolerance * getLimitSpec();
                break;
            case HDVI_CF_RES_15E625:
                dblExpectedResistorValue = 6.8;
			WRITE_BOARD( REG_CAL_LOCAL, (0x100 << ((int)(iResistorCounter - HDVI_CF_RES_64K))) ); // connect right resistor to instrument.
                dblExpectedTotalResistance = dblExpectedResistorValue + dblExpectedSwitchResistance;
                //dblLimitSpec = dblExpectedTotalResistance * dblLimitTolerance * getLimitSpec();
                break;
            case HDVI_CF_RES_10E:
			dblExpectedResistorValue = 3.9;
			WRITE_BOARD( REG_CAL_LOCAL, (0x100 << ((int)(iResistorCounter - HDVI_CF_RES_64K))) ); // connect right resistor to instrument.
			dblExpectedTotalResistance = dblExpectedResistorValue + dblExpectedSwitchResistance;
			//dblLimitSpec = dblExpectedTotalResistance * dblLimitTolerance * getLimitSpec();
			break;
		case HDVI_CF_RES_SHORT:
			dblLimitTolerance = 1.0;
			WRITE_BOARD( REG_CAL_LOCAL, 0x200000); // close short switch
			dblExpectedTotalResistance = dblExpectedSwitchResistance;
			//dblLimitSpec = dblExpectedTotalResistance * dblLimitTolerance * getLimitSpec();
			break;
		default:
                break;                                
        }
        
        //subtestnr = (iResistorCounter - HDVI_CF_RES_64K) * TN_SUBTESTNR_OFFSET;
        
	// wait 50ms
	PhxUtils::DmdBus_waitMilliSecDly(slot(), 50);	
	if(m_meter)
		{
        m_meter->readMeter(dblActualResistance);  // read meter
		}
        
        // and save in calibrationset.
		ActualHDVICalDataset[board()]->SetCalValue(0, (HDVICalFactors)(iResistorCounter),  dblActualResistance);

        iPassFail = ReportMsrmntResultOSI( 
                     getTestID(HDVI_TN_CAL_RESISTORS, iResistorCounter),
                     getCurrentTaskName(), 
                     U_Ohms,
                     (dblExpectedTotalResistance - (dblExpectedTotalResistance * dblLimitTolerance)), 
                     dblActualResistance, 
                     (dblExpectedTotalResistance + (dblExpectedTotalResistance * dblLimitTolerance)), 
                    "Resistor value in Ohm");
        
		reset_pushed = DiagSupportLib::DiagUserReset();
		if (reset_pushed)
		{
			setAbort();
			string str = static_cast<string>(DiagSupportLib::GetExternalName());
			str += " Interrupted by User";
			m_dlog->DLogTestMessage(1,  str.c_str());
			 return iPassFail;
		}
    }

	// Calibrate the resistors that is less than 100 Ohms, if the tester is Phoenix system.
	if (testerType == "PHX")
	{
		int					gpmu_slot;
		double				iReading;
		double				vReading;
		CSCDMMInterface*	dvm;

    	eVrng dvmVmeasSetting[ ] = { tenVolt, tenVolt, hundredMiliVolt};

    	// disconnect and reset board
	 	inst()->disconnectCal(sig(),(calRelayOptions)(CALRELAY_ALL));
	 	WRITE_BOARD( REG_CAL_LOCAL, 0x0); // disconnect resistor to instrument.
 
		LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
		int module;
		translator.systemSlot2physicalCageSlot(slot(), module);
		gpmu_slot = translator.physicalCageSlot2systemSlot(module, 30);
		dvm		 	= getDMM();

		g_pmu->init(gpmu_slot);

    	// Start with current source reading. Use DMM to get accurate current source output
		// Close relays K2, K4, K27 
		PhxUtils::controlDvmMIRelay(gpmu_slot, true);
		PhxUtils::controlK1Relay(gpmu_slot, true);

		dvm->confIRng( hundredMiliAmp, 1);	// sample size is hardcoded to 1

		// Force 20 mA (DPS16 cal switch on-resistance prevents use of 100 mA)
		g_pmu->force(gpmu_slot, 1, 6.0, 16.0, 0.02, 0.1,  DcvPmu::ForceCurrent);
		// Close K17
		g_pmu->close_relay_cal_bus(gpmu_slot, 1);
		// Open K47, K5 that are closed under close_relay_cal_bus()
		PhxUtils::controlK47K5Rlay(gpmu_slot, false);
    	PhxUtils::DmdBus_waitSecDly(slot(), 0.001 ); // 1 milli seconds

		// Activate DAC value for the force
		g_pmu->gate_on(gpmu_slot, 1);
    	PhxUtils::DmdBus_waitSecDly(slot(), 0.001 ); // 1 milli seconds

		dvm->readMeter(iReading);

		g_pmu->gate_off(gpmu_slot, 1);
    	PhxUtils::DmdBus_waitSecDly(slot(), 0.001 ); // 1 milli seconds

		// Open K17
		g_pmu->open_relay_cal_bus(gpmu_slot, 1);
		// Open relays K2, K4, K27 
		PhxUtils::controlDvmMIRelay(gpmu_slot, false);
    	PhxUtils::DmdBus_waitSecDly(slot(), 0.001 ); // 1 milli seconds

		// Open all the DVM related relays that are closed in the previous statement
    	PhxUtils::controlDVMRelays(gpmu_slot, false);
		// Close relays K27, K41 and K44
		PhxUtils::controlDvmMVRelay(gpmu_slot, true);

    	// configure hdvi
    	setChannel(firstChannel());	// select 1st available channel   
    
    	// reset channel
    	inst()->reset(sig(),RESET_SETTINGS);
    	inst()->reset(sig(),RESET_CONNECTIONS);
    	PhxUtils::DmdBus_waitMilliSecDly(slot(), 50);

    	inst()->connectCal(sig(),(calRelayOptions)CALRELAY_ALL);

		// Open all the DVM related relays that are closed in the previous statement
    	PhxUtils::controlDVMRelays(gpmu_slot, false);
		// Close relays K27, K41 and K44
		PhxUtils::controlDvmMVRelay(gpmu_slot, true);
 
    	for ( int r = HDVI_CF_RES_15E625; r <= HDVI_CF_RES_SHORT; r++)
		{
        	switch(r)
			{
            	case HDVI_CF_RES_15E625:
                	dblExpectedResistorValue = 6.8;
                	// connect right resistor to instrument.
				WRITE_BOARD( REG_CAL_LOCAL, (0x100 << ((int)(r - HDVI_CF_RES_64K))) );
                	dblExpectedTotalResistance = dblExpectedResistorValue + dblExpectedSwitchResistance;
                	//dblLimitSpec = dblExpectedTotalResistance * dblLimitTolerance * getLimitSpec();
                	break;
            	case HDVI_CF_RES_10E:
                	dblExpectedResistorValue = 3.9;
                	// connect right resistor to instrument.
				WRITE_BOARD( REG_CAL_LOCAL, (0x100 << ((int)(r - HDVI_CF_RES_64K))) );
                	dblExpectedTotalResistance = dblExpectedResistorValue + dblExpectedSwitchResistance;
                	//dblLimitSpec = dblExpectedTotalResistance * dblLimitTolerance * getLimitSpec();
                	break;
            	case HDVI_CF_RES_SHORT:                
                	dblLimitTolerance = 1.0;
                	// close short switch
				WRITE_BOARD( REG_CAL_LOCAL, 0x200000);
                	dblExpectedTotalResistance = dblExpectedSwitchResistance;                
                	//dblLimitSpec = dblExpectedTotalResistance * dblLimitTolerance * getLimitSpec();
                	break;          
			}

			g_pmu->force(gpmu_slot, 1, 6.0, 16.0, 0.02, 0.1,  DcvPmu::ForceCurrent);
			// Close K17
			g_pmu->close_relay_cal_bus(gpmu_slot, 1);
	    	// Open K47, K5
			PhxUtils::controlK47K5Rlay(gpmu_slot, false);
    		PhxUtils::DmdBus_waitSecDly(slot(), 0.001 ); // 1 milli seconds

			g_pmu->gate_on(gpmu_slot, 1);
    		PhxUtils::DmdBus_waitSecDly(slot(), 0.001 ); // 1 milli seconds

			dvm->confVoltRng(dvmVmeasSetting[r - HDVI_CF_RES_15E625], 1);
			//NCO: removed for compatibility with A3458A
			//dvm->setInputImpedance(10.0e+9);
    		PhxUtils::DmdBus_waitSecDly(slot(), 0.001 ); // 1 milli seconds

			dvm->readMeter(vReading);

			g_pmu->gate_off(gpmu_slot, 1);
    		PhxUtils::DmdBus_waitSecDly(slot(), 0.001 ); // 1 milli seconds

			g_pmu->open_relay_cal_bus(gpmu_slot, 1);
        	dblActualResistance = vReading / iReading;

	 		WRITE_BOARD( REG_CAL_LOCAL, 0x0); // disconnect resistor to instrument.

        	// and save in calibrationset.
		  	ActualHDVICalDataset[board()]->SetCalValue(0, (HDVICalFactors)(r),  dblActualResistance);
        
        	iPassFail = ReportMsrmntResultOSI( 
                     getTestID(HDVI_TN_CAL_RESISTORS, r),
                     getCurrentTaskName(), 
                     U_Ohms,
                     (dblExpectedTotalResistance - (dblExpectedTotalResistance * dblLimitTolerance)), 
                     dblActualResistance, 
                     (dblExpectedTotalResistance + (dblExpectedTotalResistance * dblLimitTolerance)), 
                     "Resistor value in Ohm");
        
			reset_pushed = DiagSupportLib::DiagUserReset();
			if (reset_pushed) {
			 	setAbort();
			 	string str = static_cast<string>(DiagSupportLib::GetExternalName());
			 	str += " Interrupted by User";
			 	m_dlog->DLogTestMessage(1,  str.c_str());

			 	return iPassFail;
			}

		}	// end for ( int r = HDVI_CF_RES_15E625;....

		g_pmu->init(gpmu_slot);

		dvm = NULL;
	}	// end if (testerType == "PHX")

    // disconnect and reset board
	inst()->disconnectCal(sig(),(calRelayOptions)(CALRELAY_ALL));
	WRITE_BOARD( REG_CAL_LOCAL, 0x0); // disconnect resistor to instrument.
    
    // TODO: disconnect and set meter in MV mode.
    if(m_meter)
	{
		m_meter->confVoltRng(A3458A_tenVolt, 1);	 // configure back as voltage meter->safest value
	}
    
    inst()->reset(sig(),RESET_SETTINGS);
    inst()->reset(sig(),RESET_CONNECTIONS);
            
    return keTR_PASSED;
}

CSHDVIChannelCalibration::CSHDVIChannelCalibration():
	CSCHDVICalibrationTaskBase()
{
#ifdef USE_EXTERNAL_METER
	CSCHDVITaskBase::disableBoardsParallel();
	m_UseAgilent = true;
#else
	CSCHDVITaskBase::enableBoardsParallel();
	m_UseAgilent = false;
#endif
}

//SMC+ support
void CSHDVIChannelCalibration::UpdateCharParams()
{
   if(! DiagSupportLib::GetCharParameter("HDVI/SAVE_CAL_ALWAYS", m_floatParam))
   {
      // react to missing string parameter
   }
}


/**
  *	Registration of Channelwise calibration task.
  *
  *	\param	none
  *
  *	\return	void
  */
void CSHDVIChannelCalibration::registerTask()
{
}

bool CSHDVIChannelCalibration::setCalFail(int boardnr)
{
	unsigned int brdnum = (unsigned)boardnr;
	if((brdnum >= 0) && (brdnum < m_calPF.size()))
	{
		m_calPF[brdnum] = false;
		return keTR_FAILED;
	}
	else
	{
		m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "Calibration Pass/Fail out of bounds");
		setAbort();
		return keTR_ABORTED;
	}
}

bool CSHDVIChannelCalibration::getCalPassed(int boardnr)
{
	unsigned int brdnum = (unsigned)boardnr;
	if((brdnum >= 0) && (brdnum < m_calPF.size()))
	{
		return m_calPF[brdnum];
	}
	else
	{
		m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "Calibration Pass/Fail out of bounds");
		setAbort();
		return false;
	}
}

/**
  *	Execution of Channelwise calibration task.
  *
  *	\param	none
  *
  *	\return	bool Pass Fail flag
  */
bool CSHDVIChannelCalibration::test()
{
	char CalFileName[MaxLen];
	bool bSaveCalAlways = false;

   // OSI conversion begin
   setCurrentTaskName("Channel Calibration");
   m_dlog->useRegistry(localRegistry);
   m_dlog->DLogTestTitle(getCurrentTaskName()); 
   // OSI conversion end
   
   // Get Slot of the board being tested
   std::vector<int> vSlot;
   DiagSupportLib::GetTargetLocation(vSlot);
   
   if((vSlot.size() < 1))
   {
       // React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "No slot information provided.");
       setAbort();
       return keTR_ABORTED;
   }

	for(unsigned int iBoard=0;iBoard<ActualHDVICalDataset.size();iBoard++)
	{
		delete ActualHDVICalDataset[iBoard];
	}
	ActualHDVICalDataset.clear();

	m_calPF.clear();
	for(int iBoard=0;iBoard<boardCount();iBoard++)
	{
		ActualHDVICalDataset.push_back(new HDVICalDataset());
		m_calPF.push_back(true);
	}

   if(m_floatParam==1.0)
   {
		bSaveCalAlways = true;
      m_dlog->DLogTestMessage(1, "HDVI Calibration is always saved");
   }
   
    // check if a dib is present
	if(isDIBPresent())
	{
		// dib is present ->abort
		m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "HDVI Calibration is only possible without DIB.");
		setAbort();
		return keTR_ABORTED;
	}

	for(unsigned int iBoard = 0; iBoard < ActualHDVICalDataset.size(); iBoard++)
	{
		setBoardActive(iBoard);
   
   // try to load calibration file
   sprintf(CalFileName,"%s/%s%d%s","/tmp",CALDATAFILENAME,slot(),CALDATAFILEEXT);   

   // try to load file
   m_dlog->DLogTestMessage(1, CalFileName);
		if(ActualHDVICalDataset[board()]->LoadData(CalFileName)==false)
   {
			m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "No Calfile available ->please run general calibration first.");
           setAbort();
			return result();
		}
		else
		{
			m_dlog->DLogTestMessage(1, "Calfile loaded.");
		}
	}

	// a QAD implementation of using the Calibration instrument.
	m_meter = getDMM();

	selectAllChannels();
	// reset board
	inst()->reset(sig(),RESET_SETTINGS);
	inst()->reset(sig(),RESET_CONNECTIONS);
        
        // First load ADC calfactors for this channel. these are used within the calibration.
	LoadAllAdcCalFactors();
	// now start with calibration.
	DoDacCalibration();
	DoFvMvCalibration();
	DoMvPasCalibration();
	
	// NCO:
	// MV diag (needed fo FV HiAcc) is already calibrated  in the FVMV cal
	// no need to calibrate it twice
	//DoFvHiAccCalibration();

	DoMvDiffCalibration();
	DoCmrrCalibration();
	DoMiCalibration();
	DoFiMiCalibration();
	DoVClampsCalibration();
	DoPASCalibration();

	selectAllChannels();
	// reset board
	inst()->reset(sig(),RESET_SETTINGS);
	inst()->reset(sig(),RESET_CONNECTIONS);

	for(int iBoard = 0; iBoard < boardCount(); iBoard++)
	{
		setBoardActive(iBoard);

		// set the correct file name
		sprintf(CalFileName,"%s/%s%d%s","/tmp",CALDATAFILENAME,slot(),CALDATAFILEEXT);

		if(ActualHDVICalDataset[iBoard]->SaveData(CalFileName))
		{
			m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "Not possible to create Calfile.");
		}
		else
		{
       m_dlog->DLogTestMessage(1, "CalData saved.");
		}
    
   // save calfactors into the flash of the board.
		if(result() == keTR_ABORTED) // calibration aborted
		{
			if(bSaveCalAlways)
			{
				m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "Auto save incomplete or failed calibration data into HDVI Hardware.");
				SaveCalsetInFlash(0x0002);
			}
			else /*if(AskCommit("Calibration is incomplete. Save Calibration data in hardware?")==keCommit_COMMIT)*/
			{
				m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "Save incomplete calibration data into HDVI Hardware.");
				SaveCalsetInFlash(0x0002);
			}
		}
		else
		{
			if(!getCalPassed(board()))
			{
				if(bSaveCalAlways)
				{
					m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "Auto save failed calibration data into HDVI Hardware.");
					SaveCalsetInFlash(0x0002);
				}
				else
				{
					m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "Calibration data not saved in HDVI Hardware.");
       }
   }           
   else 
   {
     m_dlog->DLogTestMessage(1, "Save Calibration data in hardware");
     SaveCalsetInFlash(0x0000);
   }
		}
	}

	for(unsigned int iBoard=0;iBoard<ActualHDVICalDataset.size();iBoard++)
	{
		delete ActualHDVICalDataset[iBoard];
	}
	ActualHDVICalDataset.clear();

	return result();	 // we return here
}


struct RTDACBITSCALINFO
{
public:
	// store the boardnr so we dont have to loop the boardCount
	int BoardNr;

	// cal factores to store during loops
	csc::UINT32 ulAdcHexValueToWrite;
	double Expected;
	double MinStep;
	signed int HighCode;
	signed int LowCode;
	signed int MinCode;
	signed int Code;

	// lsb step calculated in the fist part
	double dblLsbStep;

	// status
	bool DacBitCalDone;

	// pointer for direct access to the cal dataset
	HDVICalDataset * CalDataSet;

	// implement construtor and destructor to make sure pointers get initialized and released
	RTDACBITSCALINFO() { CalDataSet = NULL; };
	~RTDACBITSCALINFO() { CalDataSet = NULL; };
};

/**
  *	Calibrates the DAC bits of the Real Time Dac into the Jupiter
  *
  *
  *	\param	channel: input channel
  *	\param  eVrange: used Vrange.
  *
  *	\return	bool pass/fail flag.
  */
int CSHDVIChannelCalibration::DoRtDacBitsCalibration(int iChannel, JupiterVRanges eVrange)
{
	bool iPassFail = keTR_PASSED;
	bool reset_pushed;
	double dblADCMeasureLow;
	double dblADCMeasureHigh;
	double ADCGain, ADCOffset;
	JupiterVRanges eADCRange = VR3;
	char szLogBuffer[MaxLen];
	int ret;
	const signed int iAvgCount = 2048;
	csc::UINT32 capturedSampleCount;
	std::vector<double> results;

	// create a vector with boardCount() number of entries
	vector<RTDACBITSCALINFO> vecCalInfo(boardCount());
	// iterator for optimized looping
	vector<RTDACBITSCALINFO>::iterator it_vecCalInfo;

	// init cal info
	int iBoard = 0;
	for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo, ++iBoard)
	{
		// init the calinfo structur
		it_vecCalInfo->BoardNr = iBoard;
		it_vecCalInfo->CalDataSet = ActualHDVICalDataset[iBoard];
	}

	// dac Bits calibration -> calibration of the register in 0x80C1
	// configure hdvi
	setChannel(iChannel);	// select 1st available channel

	// reset channel
	inst()->reset(sig(),RESET_SETTINGS);
	inst()->reset(sig(),RESET_CONNECTIONS);
	PhxUtils::DmdBus_waitMilliSecDly(slot(), 50);

	waitForHdviReady();
	WRITE(REG_MEAS_CONFIG, 0x4000);

	// set ADC calibration value
	for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
	{
		setBoardActive(it_vecCalInfo->BoardNr);

		it_vecCalInfo->CalDataSet->GetCalValue(iChannel, HDVI_CF_ADC_M4_G, ADCGain);
		it_vecCalInfo->CalDataSet->GetCalValue(iChannel, HDVI_CF_ADC_M4_O, ADCOffset);
		it_vecCalInfo->ulAdcHexValueToWrite = ulCalculateAdcCalFactor(ADCGain, ADCOffset, eADCRange);

		WriteFvHexCalFactor(iChannel, VR0, 0x7FFF7FFF,0x0);
		WriteFvHexCalFactor(iChannel, VR1, 0x7FFF7FFF,0x0);
		WriteFvHexCalFactor(iChannel, VR2, 0x7FFF7FFF,0x0);
	}

        WRITE( REG_CAL_LOCAL, 0x43);	// close K1CA and K2Ca, connect adc path to calbus        

        // set channel to vis mode    
        inst()->setGroupMode(sig(),HDVI_VIS);
        // set to VFVM mode, 
        inst()->setForceMode(sig(),VFVM);
        // switch off accuray
        inst()->setAccuracyMode(sig(),HDVI_ACCURACY_LOW);
        
	// the bits calibration uses the on board ADC (in future..)
	// set voltage to 0v (only to get the right settings.
	inst()->setVForce(sig(),JupiterVHi[eVrange],0.0);

	// set the average count
	inst()->setSampleAverageCount(sig(), iAvgCount);

        // set Measure Current range.
        inst()->setVLimitHi(sig(),JupiterVHi[eVrange],JupiterVHi[eVrange]);
        inst()->setVLimitLo(sig(),-JupiterVHi[eVrange],JupiterVHi[eVrange]);        
        
        // set right connection into jupiter
        WRITE(REG_FORCE_SENSE_CONN, 0xC003);    // con EF_FB and set dgs.
        WRITE(REG_FEEDBACK_CONTROL,0x380);      // set monitor feedback to ext sense.                        
        //WRITE(REG_FEEDBACK_CONTROL,0x200);    // set monitor feedback to local
        WRITE(REG_MEAS_UNIT,0x38);              // set con-capb and con-capa on
        WRITE(REG_SLEW_RATE,0x20);              // set con-cext and con-cint to off
        
	// gate on
	inst()->turnOn(sig());
        
        // set calibration values for doing an MV
	for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
	{
		setBoardActive(it_vecCalInfo->BoardNr);
		WriteAdcHexCalFactor(iChannel, eADCRange , it_vecCalInfo->ulAdcHexValueToWrite);
	}
        
        WRITE(REG_MEAS_UNIT,0x2300);   // set the diagnostics to 3 -> dac on diag bus.
        WRITE(REG_FEEDBACK_CONTROL,0x7);   // set mv selector ti the diag bus -> dac via diag to monitor output.
        
	waitForHdviReady();

	// set FV lowlevel to 1st lsb_value		
	WRITE(REG_LEVEL_FV, 0x1000);
        // set gain and offset
        WRITE(REG_OFFSET_FV, 0x7FFF);
        WRITE(REG_GAIN_FV, 0x7FFF);        
        
	// initialize dac bits to zero
	for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
	{
		setBoardActive(it_vecCalInfo->BoardNr);
		lDacBits[board()][0]=0;
		lDacBits[board()][1]=0;
		lDacBits[board()][2]=0;
		lDacBits[board()][3]=0;
		lDacBits[board()][4]=0;
		WriteDacCal(board(), DAC_D11_CAL, 0);
		WriteDacCal(board(), DAC_D12_CAL, 0);
		WriteDacCal(board(), DAC_D13_CAL, 0);
		WriteDacCal(board(), DAC_D14_CAL, 0);
		WriteDacCal(board(), DAC_D15_CAL, 0);
	}

	// set calibration values for doing an MV
	for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
	{
		setBoardActive(it_vecCalInfo->BoardNr);
		WriteAdcHexCalFactor(iChannel, eADCRange , it_vecCalInfo->ulAdcHexValueToWrite);
	}

	PhxUtils::DmdBus_waitMilliSecDly(slot(), 50);
	waitForHdviReady();

	//dblADCMeasureLow	= dblDoADCMeasurement(eADCRange ); // do internal measurement with the adc, multiplier on 2
	inst()->startMeasure(sig());

	waitForHdviReady();
        
	// set FV lowlevel to 2nd lsb_voltage
	WRITE(REG_LEVEL_FV, 0xF000);
        // set gain and offset
        WRITE(REG_OFFSET_FV, 0x7FFF);
        WRITE(REG_GAIN_FV, 0x7FFF);
        
	PhxUtils::DmdBus_waitMilliSecDly(slot(), 50);
        waitForHdviReady();
	
	//dblADCMeasureHigh	= dblDoADCMeasurement(eADCRange ); // do internal measurement with the adc
	inst()->startMeasure(sig());

	// get the measured data from the hardware
	inst()->getCapturedSampleCount(sig(), capturedSampleCount);
	if (capturedSampleCount != 2)
	{
		char errBuffer[MaxLen];
		sprintf(errBuffer,"DAC LSB step. 1.Incorrect number of samples returned, aborting! Expected 2 captured=%d",capturedSampleCount);   //in uV      
		m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), errBuffer);
		return keTR_FAILED;
	}
	inst()->acquire(sig());

	// now we can calculate the lsb step value for this channel.
	for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
	{
		setBoardActive(it_vecCalInfo->BoardNr);
		results.clear();
		inst()->getCapturedDataBySite(sig(), board(), results);

		dblADCMeasureLow = results[0];
		dblADCMeasureHigh = results[1];

		it_vecCalInfo->dblLsbStep = (dblADCMeasureHigh - dblADCMeasureLow) / 57344.0; // = 0xE000;

        sprintf(szLogBuffer,"DAC Bits Calibration - DAC LSB step");   //in uV      
        ret = ReportMsrmntResultOSI( 
                            getTestID(HDVI_TN_CAL_DAC, 100000),
                            getCurrentTaskName(), 
                            U_V,
                            //SPR 1334557 - Change limits to uV
                            225*1e-6, 		// low limit
				it_vecCalInfo->dblLsbStep, 	// measured
                            275*1e-6, 		// high limit
                            szLogBuffer);	// comments (optional parameters: units and scalefactor; see taskbase.h)
        
        if(ret == keTR_FAILED)
        {
			iPassFail = setCalFail(it_vecCalInfo->BoardNr);
		}
        }
        
        // we can start with the dac bits calibration.

	for(int dac_bit = DAC_D11_CAL; dac_bit <= DAC_D15_CAL; ++dac_bit)
	{
		//int N_bits, LoLim, HiLim;
		signed int data_point1, data_point2;
		double step;
		double adcMv1, adcMv2;

//		JupiterVRanges eADCRange = VR3;

		for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
		{
			setBoardActive(it_vecCalInfo->BoardNr);
			it_vecCalInfo->MinCode = 0;
			it_vecCalInfo->MinStep = 10000  ; /* artificially high */

			/*
			 * Bit #   # Adj Bits   # Code   Data Point
			 *  D11         2       +/-1     7000/7800
			 *  D12         3       +/-3     6000/7000
			 *  D13         4       +/-7     5000/7000
			 *  D14         5       +/-15    3000/7000
			 *  D15         6       +/-31    3000/B000
			 */

			switch(dac_bit)
			{
			case DAC_D15_CAL:
				data_point1 = 0x7FFF;
				data_point2 = 0x8000;
				it_vecCalInfo->Expected = 0x1 * it_vecCalInfo->dblLsbStep;
				//N_bits = 6;
				it_vecCalInfo->HighCode = 32; //(2^5)
				it_vecCalInfo->LowCode  = -1 * it_vecCalInfo->HighCode;
				break;
			case DAC_D14_CAL:
				data_point1 = 0x3000;
				data_point2 = 0x7000;
				//N_bits = 5;
				it_vecCalInfo->Expected = 0x4000 * it_vecCalInfo->dblLsbStep;
				it_vecCalInfo->HighCode = 16; //(2^4)
				it_vecCalInfo->LowCode  = -1 * it_vecCalInfo->HighCode;
				break;
			case DAC_D13_CAL:
				data_point1 = 0x5000;
				data_point2 = 0x7000;
				//N_bits = 4;
				it_vecCalInfo->Expected = 0x2000 * it_vecCalInfo->dblLsbStep;
				it_vecCalInfo->HighCode = 8; //(2^3)
				it_vecCalInfo->LowCode  = -1 * it_vecCalInfo->HighCode;
				break;
			case DAC_D12_CAL:
				data_point1 = 0x6000;
				data_point2 = 0x7000;
				//N_bits = 3;
				it_vecCalInfo->Expected = 0x1000 * it_vecCalInfo->dblLsbStep;
				it_vecCalInfo->HighCode = 4; //(2^2)
				it_vecCalInfo->LowCode  = -1 * it_vecCalInfo->HighCode;
				break;
			case DAC_D11_CAL:
				data_point1 = 0x7000;
				data_point2 = 0x7800;
				//N_bits = 2;
				it_vecCalInfo->Expected = 0x800 * it_vecCalInfo->dblLsbStep;
				it_vecCalInfo->HighCode = 2; //(2^1)
				it_vecCalInfo->LowCode  = -1 * it_vecCalInfo->HighCode;
				break;
			default:
				break;
			}

			//HiLim = it_vecCalInfo->HighCode;
			//LoLim = it_vecCalInfo->LowCode;
		}

		bool dacbitcal_done;
		do
		{
			for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
			{
				it_vecCalInfo->Code = (it_vecCalInfo->HighCode + it_vecCalInfo->LowCode) / 2;
				setBoardActive(it_vecCalInfo->BoardNr);
				WriteDacCal(it_vecCalInfo->BoardNr, (DacBits)dac_bit, (signed int)(it_vecCalInfo->Code));
			}
			waitForHdviReady();

			/* Measure 'data_point1' */
			WRITE(REG_LEVEL_FV, (data_point1 & 0xFFFF));
			// set gain and offset
			WRITE(REG_OFFSET_FV, 0x7FFF);
			WRITE(REG_GAIN_FV, 0x7FFF);

			waitForHdviReady();
			PhxUtils::DmdBus_waitMilliSecDly(slot(), 20); // wait until stable
			//adcMv1 = dblDoADCMeasurement(eADCRange); // do internal measurement with the adc
			inst()->startMeasure(sig());

			waitForHdviReady();
			/* Measure 'data_point2' */
			WRITE(REG_LEVEL_FV, (data_point2 & 0xFFFF));
			// set gain and offset
			WRITE(REG_OFFSET_FV, 0x7FFF);
			WRITE(REG_GAIN_FV, 0x7FFF);

			waitForHdviReady();
			PhxUtils::DmdBus_waitMilliSecDly(slot(), 20); // wait until stable

			//adcMv2 = dblDoADCMeasurement( eADCRange ); // do internal measurement with the adc
			inst()->startMeasure(sig());

			// get the measured data from the hardware
			inst()->getCapturedSampleCount(sig(), capturedSampleCount);
			if (capturedSampleCount != 2)
			{
				char errBuffer[MaxLen];
				sprintf(errBuffer,"2. Incorrect number of samples returned, aborting. Expected 2 captured=%d",capturedSampleCount);   //in uV      
				m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), errBuffer);
				return keTR_FAILED;
			}
			inst()->acquire(sig());

			dacbitcal_done = true;
			for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
			{
				setBoardActive(it_vecCalInfo->BoardNr);

				// dont change the calbit if we are already done
				if((it_vecCalInfo->HighCode - it_vecCalInfo->LowCode) <= 1)
				{
					continue;
				}

				results.clear();
				inst()->getCapturedDataBySite(sig(), board(), results);

				adcMv1 = results[0];
				adcMv2 = results[1];

				/* calculate relative step.  Do in mV */
				step = adcMv2 - adcMv1;

				if (fabs(step) < fabs(it_vecCalInfo->MinStep)) // check if the now measured step is better than the step measured before.
				{
					it_vecCalInfo->MinStep = step;
					it_vecCalInfo->MinCode = it_vecCalInfo->Code;
				}

				if(fabs(step-it_vecCalInfo->Expected) <= fabs(it_vecCalInfo->dblLsbStep *1.5)) // the minimum correction-step is 3 lsb. This is the closest one.
				{
					// end point reached
					it_vecCalInfo->HighCode = it_vecCalInfo->LowCode;
					it_vecCalInfo->MinCode = it_vecCalInfo->Code;
				}
				else
				{
					if (step < it_vecCalInfo->Expected)
					{
						it_vecCalInfo->LowCode = it_vecCalInfo->Code;
					}
					else
					{
						it_vecCalInfo->HighCode = it_vecCalInfo->Code;
					}
				}

				/* stop when codes are adjacent/consecutive */
				if((it_vecCalInfo->HighCode - it_vecCalInfo->LowCode) > 1)
				{
					dacbitcal_done = false;
				}
			}
		}
		while(!dacbitcal_done);

		//Write Daccal value into Neptune
		for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
		{
			setBoardActive(it_vecCalInfo->BoardNr);
			WriteDacCal(it_vecCalInfo->BoardNr, (DacBits)dac_bit, (signed int)(it_vecCalInfo->MinCode));

			// send dac calbits back to caller
			switch(dac_bit)
			{
			case DAC_D15_CAL:
				it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_RTDAC_BIT15,(double)(it_vecCalInfo->MinCode*1.0));
				sprintf(szLogBuffer,"DAC Bits Calibration - Dac Bit 15 correction ");
				ret = ReportMsrmntResultOSI(
						getTestID(HDVI_TN_CAL_DAC, 200015),
						getCurrentTaskName(),
						U_INT,
						-31,
						it_vecCalInfo->MinCode,
						+31,
						szLogBuffer);
				break;
			case DAC_D14_CAL:
				it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_RTDAC_BIT14,(double)(it_vecCalInfo->MinCode*1.0));
				sprintf(szLogBuffer,"DAC Bits Calibration - Dac Bit 14 correction ");
				ret = ReportMsrmntResultOSI(
						getTestID(HDVI_TN_CAL_DAC, 200014),
						getCurrentTaskName(),
						U_INT,
						-15,
						it_vecCalInfo->MinCode,
						+15,
						szLogBuffer);
				break;
			case DAC_D13_CAL:
				it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_RTDAC_BIT13,(double)(it_vecCalInfo->MinCode*1.0));
				sprintf(szLogBuffer,"DAC Bits Calibration - Dac Bit 13 correction ");
				ret = ReportMsrmntResultOSI(
						getTestID(HDVI_TN_CAL_DAC, 200013),
						getCurrentTaskName(),
						U_INT,
						-7,
						it_vecCalInfo->MinCode,
						+7,
						szLogBuffer);
				break;
			case DAC_D12_CAL:
				it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_RTDAC_BIT12,(double)(it_vecCalInfo->MinCode*1.0));
				sprintf(szLogBuffer,"DAC Bits Calibration - Dac Bit 12 correction ");
				ret = ReportMsrmntResultOSI(
						getTestID(HDVI_TN_CAL_DAC, 200012),
						getCurrentTaskName(),
						U_INT,
						-3,
						it_vecCalInfo->MinCode,
						+3,
						szLogBuffer);
				break;
			case DAC_D11_CAL:
				it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_RTDAC_BIT11,(double)(it_vecCalInfo->MinCode*1.0));
        sprintf(szLogBuffer,"DAC Bits Calibration - Dac Bit 11 correction ");        
        ret = ReportMsrmntResultOSI( 
                            getTestID(HDVI_TN_CAL_DAC, 200011),
                            getCurrentTaskName(), 
                            U_INT,
                            -1, 
						it_vecCalInfo->MinCode,
                            +1, 
                            szLogBuffer);
				break;
			default:
				break;
			}

			if(ret == keTR_FAILED)
			{
				iPassFail = setCalFail(it_vecCalInfo->BoardNr);
			}
		}
        }
        
	inst()->turnOff(sig());	// gate off
	
	waitForHdviReady();
	WRITE(REG_MEAS_CONFIG, 0x5000);
        
	WRITE( REG_CAL_BUS, 0x0);	// disconnect calbus                     
	WRITE( REG_CAL_LOCAL, 0x0);	// todo: find out which bits must be used to connect output to adc input.		

        inst()->reset(sig(),RESET_SETTINGS);
        inst()->reset(sig(),RESET_CONNECTIONS);

		reset_pushed = DiagSupportLib::DiagUserReset();
	if (reset_pushed)
	{
		 setAbort();
		 string str = static_cast<string>(DiagSupportLib::GetExternalName());
		 str += " Interrupted by User\n";
		 m_dlog->DLogTestMessage(1,  str.c_str());
		 setAbort();
	}

	return iPassFail;
}

struct RTDACGAINCALINFO
{
public:
	// store the boardnr so we dont have to loop the boardCount
	int BoardNr;

	double dblGDacGainSegment[4];
	double dblGDacOffsetSegment[4];

	csc::UINT32 ulRegOffset;

	// pointer for direct access to the cal dataset
	HDVICalDataset * CalDataSet;

	// implement construtor and destructor to make sure pointers get initialized and released
	RTDACGAINCALINFO() { CalDataSet = NULL; };
	~RTDACGAINCALINFO() { CalDataSet = NULL; };
};

/**
  *	Calibrates the DAC Gain segments of the Real Time Dac into the Jupiter
  *	
  *
  *	\param	channel: input channel
  *
  *	\return	bool pass/fail flag.
  */
int CSHDVIChannelCalibration::DoRtDacGainSegmentCalibration(int iChannel)
{
	bool iPassFail=keTR_PASSED;
        double dblMeasureLow, dblMeasureHigh;
	double dblGainLow, dblGainHigh;
	double dblVLow,dblVHigh,dblVmeasure;
	double dblVmid;

        csc::UINT32 ulTempRead;
	unsigned int uiSegment;

	csc::UINT32 capturedSampleCount;
	std::vector<double> results;
    
	char szLogBuffer[MaxLen];
	int ret;

	const double Vrange				= 3.6;    // = VR1
	const double dblOffsetDacValue	= 0.0;
	const double dblGainMid			= 1.0; // middle of the gain scale.

	// create a vector with boardCount() number of entries
	vector<RTDACGAINCALINFO> vecCalInfo(boardCount());
	// iterator for optimized looping
	vector<RTDACGAINCALINFO>::iterator it_vecCalInfo;

	// init cal info
	int iBoard = 0;
	for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo, ++iBoard)
	{
		// init the calinfo structur
		it_vecCalInfo->BoardNr = iBoard;
		it_vecCalInfo->CalDataSet = ActualHDVICalDataset[iBoard];
	}

	// configure calibration meter.
	if(m_UseAgilent && m_meter)
	{
		m_meter->confVoltRng(A3458A_defaultVolt, 1);    // configure as voltage -> line now only available for reference purpose.
	}

	// configure hdvi
	setChannel(iChannel);	// select channel

	// reset channel
	inst()->reset(sig(),RESET_SETTINGS);
	inst()->reset(sig(),RESET_CONNECTIONS);
	PhxUtils::DmdBus_waitMilliSecDly(slot(), 50);

	// connect calbus to hdvi
	if(m_UseAgilent && m_meter)
	{
		inst()->connectCal(sig(),(calRelayOptions)(CALRELAY_FORCE | CALRELAY_GUARD));  // close K1J and K3J
	}
	inst()->connectCalLoad(sig(),(calLoadOptions)(CALLOAD_VIHiS | CALLOAD_VIHiF));

        // set channel to vis mode    
        inst()->setGroupMode(sig(),HDVI_VIS);
        // set to VFVM mode, 
        inst()->setForceMode(sig(),VFVM);
        // swithc off daccorrection
        inst()->setAccuracyMode(sig(),HDVI_ACCURACY_LOW);
	// the bits calibration uses the on board ADC (in future..)
	// set voltage to 0v (only to get the right settings.
	inst()->setVForce(sig(),Vrange, Vrange);	
	dblVmeasure = Vrange;
        
	waitForHdviReady();
        
        WRITE(REG_LEVEL_FV, 0xFFFF); // set Fv to hexadecimal max value
        // dblVmeasure => set to corresponding value.
        if(Vrange == 7.0)
        {
            dblVmid = 0.5;
            dblVmeasure = 8.5;
        }
        else
        {
            dblVmid = 0.25;        
            dblVmeasure = 4.25;
        }
            
        // set right connection into jupiter
        WRITE(REG_FORCE_SENSE_CONN, 0xC003); // con EF_FB and set dgs.
        WRITE(REG_FEEDBACK_CONTROL,0x380);   // set monitor feedback to ext sense.                        

	inst()->turnOn(sig());
                       
	// calculate hex value for offset and put in ulRegOffset.	    
	for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
	{
		setBoardActive(it_vecCalInfo->BoardNr);
		it_vecCalInfo->ulRegOffset = ulGetDacOffsetRegValue4Segment(it_vecCalInfo->CalDataSet, iChannel, dblOffsetDacValue, VR1) & 0xFFFF;
	}

	//Clear already available samples
	inst()->getCapturedSampleCount(sig(), capturedSampleCount);
	if (capturedSampleCount > 0)
	{
		inst()->acquire(sig());
	}
                
    	// now calibrate the 4 segments.
	for(uiSegment=0;uiSegment<4;uiSegment++)
	{
        	dblMeasureLow = 0.0;
	        dblMeasureHigh = 0.0;
	        
	        // calculate vlow and vhigh
		ulTempRead = (int) (0x666 + (uiSegment * 0x4000));
		WRITE(REG_GAIN_FV,ulTempRead);

		// set offset for each board
		for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
		{
			setBoardActive(it_vecCalInfo->BoardNr);
			WRITE_BOARD(REG_OFFSET_FV, it_vecCalInfo->ulRegOffset);
		}
			
	        dblVLow = 0.25 * ((int)(0x666 + (uiSegment * 0x4000)) / 65535.0) + 0.875;
	            
	        PhxUtils::DmdBus_waitMilliSecDly(slot(), 5);	// wait 5ms

		// measure with adc.
		if(m_UseAgilent && m_meter)
		{
			m_meter->readMeter(dblMeasureLow);
		}
		else
		{
			//inst()->getRawADC(sig(),1,true, 12,dblMeasureLow);
			inst()->startMeasure(sig());
		}
                
	        // set up initial stuff for calibrating dac on Vhigh
		ulTempRead = (int) (0x3999 + (uiSegment * 0x4000));
	        WRITE( REG_GAIN_FV, ulTempRead );

		// set offset for each board
		for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
		{
			setBoardActive(it_vecCalInfo->BoardNr);
			WRITE_BOARD(REG_OFFSET_FV, it_vecCalInfo->ulRegOffset);
		}

		dblVHigh = 0.25 * ((int)(0x3999 + (uiSegment * 0x4000)) / 65535.0) + 0.875;
        
        	PhxUtils::DmdBus_waitMilliSecDly(slot(), 5);	// wait 5ms
        
		// measure with adc
		if(m_UseAgilent && m_meter)
		{
			m_meter->readMeter(dblMeasureHigh);
		}
		else
		{
			//inst()->getRawADC(sig(),1,true, 12,dblMeasureHigh);
			inst()->startMeasure(sig());
		}

		// get the measured data from the hardware
		if(!m_UseAgilent)
		{
			inst()->getCapturedSampleCount(sig(), capturedSampleCount);
			if (capturedSampleCount != 2)
			{
				char errBuffer[MaxLen];
				sprintf(errBuffer,"3. Incorrect number of samples returned, aborting. Expected 2 captured=%d",capturedSampleCount);   //in uV      
				m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), errBuffer);
				setAbort();
				return keTR_ABORTED;
			}
			inst()->acquire(sig());
		}

		for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
		{
			setBoardActive(it_vecCalInfo->BoardNr);

			if(!m_UseAgilent)
			{
				results.clear();
				inst()->getCapturedDataBySite(sig(), board(), results);

				dblMeasureLow = results[0];
				dblMeasureHigh = results[1];
			}

                //  calculate the gain and offset for the gain dac.
	        if ((dblVmeasure - dblVmid) != 0)
		{
                     dblGainLow = (dblMeasureLow - dblVmid) / (dblVmeasure - dblVmid);
                     dblGainHigh = (dblMeasureHigh - dblVmid) / (dblVmeasure - dblVmid);
                     
                     if ((dblVHigh - dblVLow) != 0)
                    {
					it_vecCalInfo->dblGDacGainSegment[uiSegment] = (dblGainHigh - dblGainLow) / (dblVHigh - dblVLow);
					it_vecCalInfo->dblGDacOffsetSegment[uiSegment] = (dblGainHigh - dblGainMid) - it_vecCalInfo->dblGDacGainSegment[uiSegment] * (dblVHigh - dblGainMid);
                    }
                    else
                    {
					it_vecCalInfo->dblGDacGainSegment[uiSegment] = 1.0;
					it_vecCalInfo->dblGDacOffsetSegment[uiSegment] = 0.0;
                    }
                }
                
                sprintf(szLogBuffer,"DAC Gain Segment Calibration - Segment %d Gain correction ",uiSegment);        
                ret = ReportMsrmntResultOSI( 
                            getTestID(HDVI_TN_CAL_DAC, 300000 + uiSegment),
                            getCurrentTaskName(), 
                            U_NULL,
                            0.0, 
					it_vecCalInfo->dblGDacGainSegment[uiSegment],
                            2.0, 
                            szLogBuffer);
                
                if(ret == keTR_FAILED)
                {
				iPassFail = setCalFail(board());
                }
                
                sprintf(szLogBuffer,"DAC Gain Segment Calibration - Segment %d Offset correction ",uiSegment);        
                ret = ReportMsrmntResultOSI( 
                            getTestID(HDVI_TN_CAL_DAC, 300010+uiSegment),
                            getCurrentTaskName(), 
                            U_NULL,
                            -1.0, 
					it_vecCalInfo->dblGDacOffsetSegment[uiSegment],
                            1.0, 
                            szLogBuffer);
                
                if(ret == keTR_FAILED)
                {
				iPassFail = setCalFail(board());
                }

		// save calfactors
		switch(uiSegment)
		{
			case 0:						
				it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_RTDAC_GAIN_S1_VR1_O,it_vecCalInfo->dblGDacOffsetSegment[uiSegment]);
				it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_RTDAC_GAIN_S1_VR1_G,it_vecCalInfo->dblGDacGainSegment[uiSegment]);
				break;
			case 1:
				it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_RTDAC_GAIN_S2_VR1_O,it_vecCalInfo->dblGDacOffsetSegment[uiSegment]);
				it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_RTDAC_GAIN_S2_VR1_G,it_vecCalInfo->dblGDacGainSegment[uiSegment]);
				break;
			case 2:
				it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_RTDAC_GAIN_S3_VR1_O,it_vecCalInfo->dblGDacOffsetSegment[uiSegment]);
				it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_RTDAC_GAIN_S3_VR1_G,it_vecCalInfo->dblGDacGainSegment[uiSegment]);
				break;
			case 3:
				it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_RTDAC_GAIN_S4_VR1_O,it_vecCalInfo->dblGDacOffsetSegment[uiSegment]);
				it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_RTDAC_GAIN_S4_VR1_G,it_vecCalInfo->dblGDacGainSegment[uiSegment]);
				break;
		}
	}
	}

	inst()->turnOff(sig());

        WRITE(REG_FORCE_SENSE_CONN, 0x8002); // disconnect con EF_FB and set dgs.
        WRITE(REG_FEEDBACK_CONTROL,0x200);   // set monitor feedback to original value

        inst()->disconnectCal(sig(),(calRelayOptions)CALRELAY_ALL);
	WRITE( REG_CAL_LOCAL, 0x0);	// todo: find out which bits must be used to connect output to adc input.		

        // reset channel
        inst()->reset(sig(),RESET_SETTINGS);
        inst()->reset(sig(),RESET_CONNECTIONS);	
        
        return iPassFail;
}

struct RTDACOFFSETCALINFO
{
public:
	// store the boardnr so we dont have to loop the boardCount
	int BoardNr;

	double dblODacGainSegment[4];
	double dblODacOffsetSegment[4];

	// pointer for direct access to the cal dataset
	HDVICalDataset * CalDataSet;

	// implement construtor and destructor to make sure pointers get initialized and released
	RTDACOFFSETCALINFO() { CalDataSet = NULL; };
	~RTDACOFFSETCALINFO() { CalDataSet = NULL; };
};

/**
  *	Calibrates the DAC Offset segments of the Real Time Dac into the Jupiter
  *	
  *
  *	\param	channel: input channel
  *
  *	\return	bool pass/fail flag.
  */
int CSHDVIChannelCalibration::DoRtDacOffsetSegmentCalibration(int iChannel)
{	
	bool	iPassFail=keTR_PASSED;
	int uiSegment;
	double dblOffsetRange;
	double dblMeasureLow;
	double dblMeasureHigh;
	double dblVhigh, dblVlow;

	double dblVmid;
        char szLogBuffer[MaxLen];        
        int ret;
        double DacCorrectionMulFactor;

	csc::UINT32 capturedSampleCount;
	std::vector<double> results;

	const double Vrange = 3.6; // VR1

	// create a vector with boardCount() number of entries
	vector<RTDACOFFSETCALINFO> vecCalInfo(boardCount());
	// iterator for optimized looping
	vector<RTDACOFFSETCALINFO>::iterator it_vecCalInfo;

	// init cal info
	int iBoard = 0;
	for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo, ++iBoard)
	{
		// init the calinfo structur
		it_vecCalInfo->BoardNr = iBoard;
		it_vecCalInfo->CalDataSet = ActualHDVICalDataset[iBoard];
	}

	// configure calibration meter.
	if(m_UseAgilent && m_meter)
	{
		m_meter->confVoltRng(A3458A_defaultVolt, 1);    // configure as voltage -> line now only available for reference purpose.
	}

	// configure hdvi
	setChannel(iChannel);	// select channel

	// reset channel
	inst()->reset(sig(),RESET_SETTINGS);
	inst()->reset(sig(),RESET_CONNECTIONS);

	PhxUtils::DmdBus_waitMilliSecDly(slot(), 50);
	// connect calbus to hdvi
	if(m_UseAgilent && m_meter)
	{
		inst()->connectCal(sig(),(calRelayOptions)(CALRELAY_FORCE | CALRELAY_GUARD));  // close K1J and K3J
	}
	inst()->connectCalLoad(sig(),(calLoadOptions)(CALLOAD_VIHiS|CALLOAD_VIHiF));

        // set channel to vis mode    
        inst()->setGroupMode(sig(),HDVI_VIS);
        // set to VFVM mode, 
        inst()->setForceMode(sig(),VFVM);

        // swithc off daccorrection
        inst()->setAccuracyMode(sig(),HDVI_ACCURACY_LOW);
        
	// the bits calibration uses the on board ADC (in future..)
	// set voltage to 0v (only to get the right settings.
	inst()->setVForce(sig(),Vrange, dblVmid);	
	
	waitForHdviReady();
        // set right connection into jupiter
        WRITE(REG_FORCE_SENSE_CONN, 0xC003); // con EF_FB and set dgs.
        WRITE(REG_FEEDBACK_CONTROL,0x380);   // set monitor feedback to ext sense.                        

	inst()->turnOn(sig());
    
	waitForHdviReady();
    	
    	// set up initial stuff for calibrating dac
	WRITE( REG_GAIN_FV, 0x7FFF);
	WRITE( REG_OFFSET_FV, 0x0); 
        
    	//dblOffsetRange = (JupiterVHi[VR1]-JupiterVLo[VR1]) * 0.054;
        if(Vrange==3.6)
        {
            dblOffsetRange = 8.0 * 0.054;
            dblVmid = 0.25;
        }
        else
        {
            dblOffsetRange = 16.0 * 0.054;
            dblVmid = 0.25;
        }
            
        inst()->setVForce(sig(),Vrange, dblVmid);	
        
        // initial settings done, now measure the 4 sections:
	for(uiSegment=0;uiSegment<4;uiSegment++)
	{
		// initial settings done, now measure the 4 sections:
        	dblMeasureLow = 0.0;
        	dblMeasureHigh = 0.0;
    
        	// 1st section 0x0000 to 0x3fff
       		WRITE( REG_GAIN_FV, 0x7FFF);
		WRITE( REG_OFFSET_FV, (0x0666 + (uiSegment * 0x4000)));	   
	        // determine which V-value is correspondent with the given above.
	        dblVlow = (dblOffsetRange * 2.0 * ((1638.0 + (uiSegment * 16384.0)) / 65535.0)) - dblOffsetRange;
	        dblVhigh = (dblOffsetRange * 2.0 * ((14745.0 + (uiSegment * 16384.0)) / 65535.0)) - dblOffsetRange;
		
        	PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);

		if(m_UseAgilent && m_meter)
		{
			m_meter->readMeter(dblMeasureLow);
		}
		else
		{
			//inst()->getRawADC(sig(),1,true, 12,dblMeasureLow);
			inst()->startMeasure(sig());
		}
		    
    		WRITE( REG_GAIN_FV, 0x7FFF);
    		WRITE( REG_OFFSET_FV, (0x3999 + (uiSegment * 0x4000)));	   
        
        	PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);

		if(m_UseAgilent && m_meter)
		{
			m_meter->readMeter(dblMeasureHigh);
		}
		else
		{
			//inst()->getRawADC(sig(),1,true, 12,dblMeasureHigh);
			inst()->startMeasure(sig());
		}

		// get the measured data from the hardware
		if(!m_UseAgilent)
		{
			inst()->getCapturedSampleCount(sig(), capturedSampleCount);
			if (capturedSampleCount != 2)
			{
				char errBuffer[MaxLen];
				sprintf(errBuffer,"4. Incorrect number of samples returned, aborting. Expected 2 captured=%d",capturedSampleCount);   //in uV      
				m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), errBuffer);
				setAbort();
				return keTR_ABORTED;
			}
			inst()->acquire(sig());
		}

		for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
		{
			setBoardActive(it_vecCalInfo->BoardNr);

			if(!m_UseAgilent)
			{
				results.clear();
				inst()->getCapturedDataBySite(sig(), board(), results);

				if (capturedSampleCount != 2)
				{
					char errBuffer[MaxLen];
					sprintf(errBuffer,"5. Incorrect number of samples returned, aborting. Expected 2 captured=%d",capturedSampleCount);   //in uV      
					m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), errBuffer);
					return keTR_FAILED;
				}
				else
				{
					dblMeasureLow = results[0];
					dblMeasureHigh = results[1];
				}
			}

                // calculate gain and offset for this section
	        dblMeasureLow = dblMeasureLow - dblVmid;
	        dblMeasureHigh = dblMeasureHigh - dblVmid;
	
	        if ((dblVhigh - dblVlow) != 0.0) 
		{
				it_vecCalInfo->dblODacGainSegment[uiSegment] = (dblMeasureHigh - dblMeasureLow) / (dblVhigh - dblVlow);
				it_vecCalInfo->dblODacOffsetSegment[uiSegment] = dblMeasureHigh - (it_vecCalInfo->dblODacGainSegment[uiSegment] * dblVhigh);
		}
        	else
		{
				it_vecCalInfo->dblODacGainSegment[uiSegment] = 1.0;
				it_vecCalInfo->dblODacOffsetSegment[uiSegment] = 0.0;
		}
		
		// save calfactors
                sprintf(szLogBuffer,"DAC Offset Segment Calibration - Segment %d Gain correction ",uiSegment);        
                ret = ReportMsrmntResultOSI( 
                            getTestID(HDVI_TN_CAL_DAC, 400000+uiSegment),
                            getCurrentTaskName(), 
                            U_NULL,
                            0.0, 
					it_vecCalInfo->dblODacGainSegment[uiSegment],
                            2.0, 
                            szLogBuffer);
                
                if(ret == keTR_FAILED)
                {
				iPassFail = setCalFail(board());
                }
                
                sprintf(szLogBuffer,"DAC Offset Segment Calibration - Segment %d Offset correction ",uiSegment);        
                ret = ReportMsrmntResultOSI( 
                            getTestID(HDVI_TN_CAL_DAC, 400010+uiSegment),
                            getCurrentTaskName(), 
                            U_NULL,
                            -1.0,
					it_vecCalInfo->dblODacOffsetSegment[uiSegment],
                            1.0,
                            szLogBuffer);
                
                if(ret == keTR_FAILED)
                {
				iPassFail = setCalFail(board());
                }
                
                if(uiSegment==2)
                {
                    // calculate multiplierfactor for DAC correction functionality
				DacCorrectionMulFactor = 400.0/(10.8*((it_vecCalInfo->dblODacGainSegment[uiSegment]+it_vecCalInfo->dblODacGainSegment[uiSegment-1])/2.0));
                    if((DacCorrectionMulFactor - int(DacCorrectionMulFactor))>0.5)
				{
                        DacCorrectionMulFactor=int(DacCorrectionMulFactor)+1; 
				}
				else
				{
                        DacCorrectionMulFactor=int(DacCorrectionMulFactor); 
				}

				it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_DACCOR_MUL,DacCorrectionMulFactor);
                    sprintf(szLogBuffer,"DAC Offset Segment Calibration - Correction Multiplier factor");        
                    ret = ReportMsrmntResultOSI( 
                            getTestID(HDVI_TN_CAL_DAC, 400020+uiSegment),
                            getCurrentTaskName(), 
                            U_NULL,
                            28.0,
                            DacCorrectionMulFactor, 
                            44.0,
                            szLogBuffer);
                    
                    if(ret == keTR_FAILED)
                    {
					iPassFail = setCalFail(board());
                    }
                }
                
		switch(uiSegment)
		{
			case 0:
				it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_RTDAC_OFFSET_S1_VR1_O,it_vecCalInfo->dblODacOffsetSegment[uiSegment]);
				it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_RTDAC_OFFSET_S1_VR1_G,it_vecCalInfo->dblODacGainSegment[uiSegment]);
				break;
			case 1:
				it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_RTDAC_OFFSET_S2_VR1_O,it_vecCalInfo->dblODacOffsetSegment[uiSegment]);
				it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_RTDAC_OFFSET_S2_VR1_G,it_vecCalInfo->dblODacGainSegment[uiSegment]);
				break;
			case 2:
				it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_RTDAC_OFFSET_S3_VR1_O,it_vecCalInfo->dblODacOffsetSegment[uiSegment]);
				it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_RTDAC_OFFSET_S3_VR1_G,it_vecCalInfo->dblODacGainSegment[uiSegment]);
				break;
			case 3:
				it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_RTDAC_OFFSET_S4_VR1_O,it_vecCalInfo->dblODacOffsetSegment[uiSegment]);
				it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_RTDAC_OFFSET_S4_VR1_G,it_vecCalInfo->dblODacGainSegment[uiSegment]);
				break;
		}
	}
	}
	
	inst()->turnOff(sig());

        WRITE(REG_FORCE_SENSE_CONN, 0x8002); // disconnect con EF_FB and set dgs.
        WRITE(REG_FEEDBACK_CONTROL,0x200);   // set monitor feedback to original value

        inst()->disconnectCal(sig(),(calRelayOptions)CALRELAY_ALL);
	WRITE( REG_CAL_LOCAL, 0x0);	// todo: find out which bits must be used to connect output to adc input.		

        // reset channel
        inst()->reset(sig(),RESET_SETTINGS);
        inst()->reset(sig(),RESET_CONNECTIONS);	
        
        return iPassFail;
}


/**
  *	Does Dac calibration of each channel.
  *
  *	\param	iBoardNumber:	Number of the board which must be calibrated.
  *	\param	iChannel:	Number of the channel which must be calibrated.
  *  
  *	\return	bool pass/fail flag
  */
int CSHDVIChannelCalibration::DoDacCalibration()
{
	// declarations
	int iPassFail = keTR_PASSED;
    JupiterVRanges AdcCalVrange = VR2; // used ADC range for DAC calibration.
    
    // into this section the complete DAC calibration of one channel is performed.
    // First do the dac bits calibration.
	for(int iChannel = firstChannel(); iChannel <= lastChannel(); ++iChannel)
	{
		int ret = DoRtDacBitsCalibration(iChannel, AdcCalVrange);
           
    // DAC offset segment calibration
		if(ret == keTR_PASSED)
		{
			ret = DoRtDacOffsetSegmentCalibration(iChannel);
    }
    
    // DAC gain segment calibration        
		if(ret == keTR_PASSED)
		{
			ret = DoRtDacGainSegmentCalibration(iChannel);
		}

		if(ret == keTR_FAILED)
		{
			iPassFail = keTR_FAILED;
		}

		if(CheckState()==keCMD_STOP)
		{
			setAbort();
			iPassFail = keTR_FAILED;
			break;
		}
	}

	return iPassFail;
}

struct FVMVCALINFO
{
public:
	// store the boardnr so we dont have to loop the boardCount
	int BoardNr;

	// hex cal factors
	csc::UINT32 HexFvCalFactor;
	csc::UINT32 HexMvCalFactor;
	csc::UINT32 HexMvDiagCalFactor;
	csc::UINT32 HexMvNormalDiagCalfactor;

	// double cal factors that need to be saved during loops
	double FvGain_save;
	double FvOffset_save;
	double MvGain_save;
	double MvOffset_save;
	double MvDiagGain_save;
	double MvDiagOffset_save;
	double MeasureSpan_save;

	// status
	bool FvWithinAccuracy;
	bool MvWithinAccuracy;
	bool FVMVCalDone;

	// values saved for logging
	double FV_error_20;
	double FV_error_80;
	double FV_error_gain;
	double FV_error_offset;
	double MV_error_20;
	double MV_error_80;
	double MV_error_gain;
	double MV_error_offset;
	double MVDiag_error_20;
	double MVDiag_error_80;
	double MVDiag_error_gain;
	double MVDiag_error_offset;

	// pointer for direct access to the cal dataset
	HDVICalDataset * CalDataSet;

	// implement construtor and destructor to make sure pointers get initialized and released
	FVMVCALINFO() { CalDataSet = NULL; };
	~FVMVCALINFO() { CalDataSet = NULL; };
};

/**
  *	Does FvMv calibration of selected channel.
  *
  *	\return	bool pass/fail flag
  */
#if 1
int CSHDVIChannelCalibration::DoFvMvCalibration()
{
	int iPassFail = keTR_PASSED;

	// values needed for calibration.
	double FvLow, MvLow, MeasureLow, MvDiagLow;
	double FvHigh, MvHigh, MeasureHigh, MvDiagHigh/*,MeasureLowHiAcc,MeasureHighHiAcc*/;

	// gain and offset values.
	double FvGain, FvOffset, MvGain, MvOffset, MvDiagGain, MvDiagOffset;	
	double FvMin, FvRange;
        bool bSwapAdcValues = false;
        double MeasureSpanHigh,MeasureSpanLow;
        
	// middle of range (needed for calibration)
	//double VMid;	

	int ActualLoop;
	const int MaxLoops = 8;

	const JupiterVRanges ActualVoltageRange[]={VR0,VR1,VR2};
	JupiterVRanges eDiagVRange;
	JupiterVRanges eMeasVRange;
	int iRangeCounter;

	const int iAvgCount = 2048;
	const csc::UINT32 ulGapOffsetFactor = 0x800;

	// create a vector with boardCount() number of entries
	vector<FVMVCALINFO> vecCalInfo(boardCount());
	// iterator for optimized looping
	vector<FVMVCALINFO>::iterator it_vecCalInfo;

	std::vector<double> results;
	csc::UINT32 capturedSampleCount;

	char szBuf[MaxLen];
	int ret;

	bool withinAccuracy;
        
        // spec limits
        double dblMvSpecLimit = 0.0005 * getLimitSpec(); //double dblMvSpecLimit = 0.000125 * getLimitSpec();     
        double dblFvSpecLimit = 0.001 * getLimitSpec(); //double dblFvSpecLimit = 0.00025 * getLimitSpec();           
    	
        // configure calibration meter.
	if(m_meter && m_UseAgilent)
	{
		m_meter->confVoltRng(A3458A_defaultVolt, 1);	 // configure as voltage ->line now only available for reference purpose.
	}

	for(int iChannel = firstChannel(); iChannel <= lastChannel(); ++iChannel)
	{
		// configure hdvi
		setChannel(iChannel);	// select channel

		// set boolean to swap values if neccessary.
		if(!(HWREV_3_OR_NEWER) && (iChannel & 1)==0)
		{
			bSwapAdcValues = true;
		}
		else
		{
			bSwapAdcValues = false;
		}

		// reset channel
		inst()->reset(sig(),RESET_SETTINGS);
		inst()->reset(sig(),RESET_CONNECTIONS);
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 50);

		// connect calbus to hdvi
		if(m_meter && m_UseAgilent)
		{
			inst()->connectCal(sig(),(calRelayOptions)(CALRELAY_FORCE|CALRELAY_GUARD));
			inst()->connectCalLoad(sig(),(calLoadOptions)(CALLOAD_VIHiS|CALLOAD_VIHiF));
		}
		else
		{
			inst()->connectCalLoad(sig(),(calLoadOptions)(CALLOAD_VIHiS|CALLOAD_VIHiF));
		}

		// set channel to vis mode
		inst()->setGroupMode(sig(),HDVI_VIS);

		// set to VFVM mode,
		inst()->setForceMode(sig(),VFVM);

		// disable DAC correction
		inst()->setAccuracyMode(sig(),HDVI_ACCURACY_LOW);

		// set the average count
		inst()->setSampleAverageCount(sig(), iAvgCount);

		waitForHdviReady();
		// set right connection into jupiter
		WRITE(REG_FORCE_SENSE_CONN, 0xC003); // con EF_FB and set dgs.
		WRITE(REG_FEEDBACK_CONTROL,0x380);	// set monitor feedback to ext sense.
		WRITE(REG_MEAS_UNIT,0x7);	// set monitor feedback to ext sense, and switch off capacitors.

		//Clear already available samples
		inst()->getCapturedSampleCount(sig(), capturedSampleCount);
		if (capturedSampleCount > 0)
		{
			inst()->acquire(sig());
		}

		// for each range:
		for(iRangeCounter=0 ; iRangeCounter <= 2; iRangeCounter++)
		{
			// set calibration values
			switch (ActualVoltageRange[iRangeCounter])
			{
				case VR0:	// not used.
					FvMin = -1.875;
					FvRange = 4.0;
					eDiagVRange = VR1;
					eMeasVRange = VR2;
					break;
				case VR1:
					FvMin = -3.75;
					FvRange = 8.0;
					eDiagVRange = VR2;
					eMeasVRange = VR1;
					break;
				case VR2:
					FvMin = -7.5;
					FvRange = 16.0;
					eDiagVRange = VR3;
					eMeasVRange = VR0;
					break;
				case VR3:
					FvMin = -15.0;
					FvRange = 32.0;
					eDiagVRange = VR3;
					eMeasVRange = VR0;
					break;
				default:
					break;
			}

			// calculate forcing levels and Vmid
			FvLow = FvMin + (FvRange * 0.2);	// 20%
			FvHigh = FvMin + (FvRange * 0.8);	// 80%
			//VMid = FvMin + (FvRange * 0.5);		// 50%

			// initialize the cal info values
			int iBoard = 0;
			for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo, ++iBoard)
			{
				// init the calinfo structur
				it_vecCalInfo->BoardNr = iBoard;
				it_vecCalInfo->CalDataSet = ActualHDVICalDataset[iBoard];

				// set initial gain and offset values
				it_vecCalInfo->FvGain_save = 1.0;
				it_vecCalInfo->FvOffset_save = 0.0;
				it_vecCalInfo->MvGain_save = 1.0;
				it_vecCalInfo->MvOffset_save = 0.0;
				it_vecCalInfo->MvDiagGain_save = 1.0;
				it_vecCalInfo->MvDiagOffset_save = 0.0;
				it_vecCalInfo->FvWithinAccuracy = false;	// reset accuracy flag
				it_vecCalInfo->MvWithinAccuracy = false;	// reset accuracy flag
				it_vecCalInfo->FVMVCalDone = false;

				// set the offset gap factor fixed to 0x800
				it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_GAPOFFSET,ulGapOffsetFactor);
			}
                
                //MeasureLowHiAcc=0.0;
                //MeasureHighHiAcc=0.0;
                
			ActualLoop = 0; // reset actual loop counter

			// set levels of MV
			inst()->setVLimitHi(sig(),JupiterVHi[(ActualVoltageRange[iRangeCounter])],JupiterVHi[(ActualVoltageRange[iRangeCounter])]);
			inst()->setVLimitLo(sig(),-JupiterVHi[(ActualVoltageRange[iRangeCounter])],JupiterVHi[(ActualVoltageRange[iRangeCounter])]);

			withinAccuracy = false;
			while ((ActualLoop < MaxLoops) && !withinAccuracy)
			{
				// assume the best, if a check wont make it this flag is set to false
				withinAccuracy = true;

				for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
				{
					setBoardActive(it_vecCalInfo->BoardNr);

					// calculate and set gain and offset corrections
					it_vecCalInfo->HexFvCalFactor 				= ulCalculateFvCalFactor(
																	it_vecCalInfo->CalDataSet,
																	iChannel,
																	it_vecCalInfo->FvGain_save,
																	it_vecCalInfo->FvOffset_save,
																	ActualVoltageRange[iRangeCounter]);
					it_vecCalInfo->HexMvCalFactor 				= ulCalculateMvCalFactor(
																	it_vecCalInfo->MvGain_save,
																	it_vecCalInfo->MvOffset_save,
																	ActualVoltageRange[iRangeCounter]);
					it_vecCalInfo->HexMvDiagCalFactor 			= ulCalculateMvCalFactor(
																	it_vecCalInfo->MvDiagGain_save,
																	it_vecCalInfo->MvDiagOffset_save,
																	ActualVoltageRange[iRangeCounter]);
					it_vecCalInfo->HexMvNormalDiagCalfactor 	= GetAdcCalFactor(
																	board(),
																	iChannel,
																	eDiagVRange);

					WriteFvHexCalFactor(iChannel, ActualVoltageRange[iRangeCounter], it_vecCalInfo->HexFvCalFactor,ulGapOffsetFactor);
				}

				waitForHdviReady();

			// set 20% voltage                        
                        inst()->setVForce(sig(),JupiterVHi[(ActualVoltageRange[iRangeCounter])],FvLow);                                                
                        			                        
				for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
				{
					setBoardActive(it_vecCalInfo->BoardNr);

					// set gain and offset corrections
					WRITE_BOARD( REG_OFFSET_FV, it_vecCalInfo->HexFvCalFactor &0xFFFF );
					WRITE_BOARD( REG_GAIN_FV, ((it_vecCalInfo->HexFvCalFactor &0xFFFF0000) >> 16));
					// MV calfactor when ADC multiplier is set to eMeasVRange
					WriteMvHexCalFactor(iChannel, eMeasVRange, it_vecCalInfo->HexMvCalFactor);
				}

				inst()->turnOn(sig());

				if(ActualLoop==0)
				{
					// first do a span check on the offset ->find out what the gap size is.
                            WRITE( REG_OFFSET_FV, 0x7FFF );
                            PhxUtils::DmdBus_waitMilliSecDly(slot(), 50);	// wait 10ms
					if(m_meter && m_UseAgilent)
					{
								m_meter->readMeter(MeasureSpanLow);                        
					}
					else
					{
						startMeasure_Calbus(sig()); //MeasureSpanLow
					}

                            WRITE( REG_OFFSET_FV, 0x8000 );
					PhxUtils::DmdBus_waitMilliSecDly(slot(), 50);

					if(m_meter && m_UseAgilent)
					{
								m_meter->readMeter(MeasureSpanHigh);
					}
					else
					{
						startMeasure_Calbus(sig()); //MeasureSpanHigh
					}
				}
                        
                        // set back the old value and go on with calibration.
				for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
				{
					setBoardActive(it_vecCalInfo->BoardNr);
					WRITE_BOARD( REG_OFFSET_FV, it_vecCalInfo->HexFvCalFactor &0xFFFF );
				}
				// do measurement with the gpib meter
				PhxUtils::DmdBus_waitMilliSecDly(slot(), 50);	// wait 10ms

				if(m_meter && m_UseAgilent)
				{
							m_meter->readMeter(MeasureLow);                        
				}
				else
				{
					// ADC multiplier is set to eDiagVRange
					for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
					{
						setBoardActive(it_vecCalInfo->BoardNr);
						WriteDiagHexCalFactor(iChannel, eDiagVRange, it_vecCalInfo->HexMvNormalDiagCalfactor);
					}
					startMeasure_Calbus(sig());
				}

                        // do MV                                                                        
				inst()->startMeasure(sig()); //MvLow

                        // do a lowlevel measurement on the diag output with the rtdac
                        WRITE(REG_MEAS_UNIT,0x2300);    // set sel_diag to the RTDac
                        WRITE(REG_FEEDBACK_CONTROL,0x7); // set selmon to diagnostics
                        waitForHdviReady();

				// do lowlevel measurement
				// ADC multiplier is set to eDiagVRange
				for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
				{
					setBoardActive(it_vecCalInfo->BoardNr);
					WriteDiagHexCalFactor(iChannel, eDiagVRange, it_vecCalInfo->HexMvDiagCalFactor);
				}
				waitForHdviReady();
				inst()->startMeasure(sig()); //MvDiagLow
                        
                        // do a lowlevel measurement on the diag output with the dgs
                        WRITE(REG_MEAS_UNIT,0x2000);    // set sel_diag to the GND
                        WRITE(REG_FEEDBACK_CONTROL,0x4); // set selmon back to mv
                        waitForHdviReady();
                        
			// set 80% voltage                        
                        inst()->setVForce(sig(),JupiterVHi[(ActualVoltageRange[iRangeCounter])],FvHigh);
			
				// set gain and offset corrections
				for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
				{
					setBoardActive(it_vecCalInfo->BoardNr);
					WRITE_BOARD( REG_OFFSET_FV, it_vecCalInfo->HexFvCalFactor &0xFFFF );
					WRITE_BOARD( REG_GAIN_FV, ((it_vecCalInfo->HexFvCalFactor &0xFFFF0000) >> 16));

					// MV calfactor when ADC multiplier is set to eMeasVRange
					WriteMvHexCalFactor(iChannel, eMeasVRange, it_vecCalInfo->HexMvCalFactor);
				}
				PhxUtils::DmdBus_waitMilliSecDly(slot(), 50);

				// do measurement with the gpib meter
				if(m_meter && m_UseAgilent)
				{
					m_meter->readMeter(MeasureHigh);
				}
				else
				{
					// ADC multiplier is set to eDiagVRange
					for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
					{
						setBoardActive(it_vecCalInfo->BoardNr);
						WriteDiagHexCalFactor(iChannel, eDiagVRange, it_vecCalInfo->HexMvNormalDiagCalfactor);
					}
					startMeasure_Calbus(sig()); //MeasureHigh
				}

			// do internal MV measurement
				inst()->startMeasure(sig()); //MvHigh

                        // do a measurement with ADC on the rtdac diagnostics output.                        
                        // this measurement is part of the high accuracy rt-dac mode.
                        WRITE(REG_MEAS_UNIT,0x2300);    // set sel_diag to the RTDac
                        WRITE(REG_FEEDBACK_CONTROL,0x7); // set selmon to diagnostics
                        waitForHdviReady();

				// do lowlevel measurement
				for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
				{
					setBoardActive(it_vecCalInfo->BoardNr);
					WriteDiagHexCalFactor(iChannel, eDiagVRange, it_vecCalInfo->HexMvDiagCalFactor); // ADC multiplier is set to 1
				}
				inst()->startMeasure(sig()); //MvDiagHigh
				waitForHdviReady();
                        
                        // and set selmon back to MV
                        WRITE(REG_FEEDBACK_CONTROL,0x4); // set selmon bck to mv                                                                        
                        waitForHdviReady();
                        
                        // now turn off instrument.                        
			inst()->turnOff(sig());
                        
				// get the measured data from the hardware
				inst()->getCapturedSampleCount(sig(), capturedSampleCount);
				inst()->acquire(sig());

				for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
				{
					setBoardActive(it_vecCalInfo->BoardNr);

					// dont correct this board anymore, its done
					if(it_vecCalInfo->FVMVCalDone)
					{
						continue;
					}

					results.clear();
					inst()->getCapturedDataBySite(sig(), it_vecCalInfo->BoardNr, results);

					if(!m_UseAgilent)
					{
						if(ActualLoop==0)
						{
							if (capturedSampleCount != 8)
							{
								char errBuffer[MaxLen];
								sprintf(errBuffer,"6. Incorrect number of samples returned, aborting. Expected 8 captured=%d",capturedSampleCount);   //in uV      
								m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), errBuffer);
								setAbort();
								return keTR_ABORTED;
							}

							MeasureSpanHigh = results[0];
							MeasureSpanLow = results[1];
							MeasureLow = results[2];
							MvLow = results[3];
							MvDiagLow = results[4];
							MeasureHigh = results[5];
							MvHigh = results[6];
							MvDiagHigh = results[7];
						}
						else
						{
							if (capturedSampleCount != 6)
							{
								char errBuffer[MaxLen];
								sprintf(errBuffer,"7. Incorrect number of samples returned, aborting. Expected 6 captured=%d",capturedSampleCount);   //in uV      
								m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), errBuffer);
								setAbort();
								return keTR_ABORTED;
							}

							MeasureLow = results[0];
							MvLow = results[1];
							MvDiagLow = results[2];
							MeasureHigh = results[3];
							MvHigh = results[4];
							MvDiagHigh = results[5];
						}
					}
					else
					{
						if (capturedSampleCount != 4)
						{
							char errBuffer[MaxLen];
							sprintf(errBuffer,"8. Incorrect number of samples returned, aborting. Expected 4 captured=%d",capturedSampleCount);   //in uV      
							m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), errBuffer);
							return keTR_ABORTED;
						}

						MvLow = results[0];
						MvDiagLow = results[1];
						MvHigh = results[2];
						MvDiagHigh = results[3];
					}

					if(ActualLoop==0)
					{
						it_vecCalInfo->MeasureSpan_save = MeasureSpanHigh - MeasureSpanLow;
					}

					switch(ActualVoltageRange[iRangeCounter])
					{
						case VR0:
							// ADC multiplier is set to 4
							MvDiagLow 	= (0.8 * MvDiagLow)  + 0.125 + (FvRange/65535.0);
							MvDiagHigh 	= (0.8 * MvDiagHigh) + 0.125;
							break;
						case VR1:
							// ADC multiplier is set to 2
							MvDiagLow = (0.8 * MvDiagLow)  + 0.250 + (FvRange/65535.0);
							MvDiagHigh = (0.8 * MvDiagHigh) + 0.250;
							break;
						case VR2:
						case VR3:
							// ADC multiplier is set to 1
							MvDiagLow = (0.8 * MvDiagLow)  + 0.5 + (FvRange/65535.0);
							MvDiagHigh = (0.8 * MvDiagHigh)  + 0.50;
							break;
						default:
							break;
					}

					// Calucalte MV gain and offset
					if (MvHigh != MvLow)
					{
						MvGain =  (MeasureHigh - MeasureLow) / (MvHigh - MvLow);
					}
					else
					{
						MvGain = 1.0; // unwanted situation
					}

					if(bSwapAdcValues==false)
					{
                            MvOffset = (MvGain * MvHigh) - MeasureHigh;
					}
					else
					{
                            MvOffset = MeasureHigh - (MvGain * MvHigh);                        
					}
                        
			// Calucalte MVDiag gain and offset
			if (MvDiagHigh != MvDiagLow)
					{
				MvDiagGain =  (MeasureHigh - MeasureLow) / (MvDiagHigh - MvDiagLow);
					}
					else
					{
				MvDiagGain = 1.0; // unwanted situation
					}

					if(bSwapAdcValues==false)
					{
                            MvDiagOffset = (MvDiagGain * MvDiagHigh) - MeasureHigh;
					}
					else
					{
                            MvDiagOffset = MeasureHigh - (MvDiagGain * MvDiagHigh);                        
					}
                        
                        // Calculate FV gain and offset
			if (MeasureHigh != MeasureLow)
					{
		                FvGain = (FvHigh - FvLow) / (MeasureHigh - MeasureLow);               
					}
					else
					{
		                FvGain = 1.0;
					}

                        FvOffset = FvHigh - (FvGain * (MeasureHigh));            		                        
                        
					// store values for logging later
					// FV logging
					it_vecCalInfo->FV_error_20 = MeasureHigh;
					it_vecCalInfo->FV_error_80 = MeasureLow;
					it_vecCalInfo->FV_error_gain = (FvGain - 1.0) * 1e6;
					it_vecCalInfo->FV_error_offset = FvOffset;
					//MV logging
					it_vecCalInfo->MV_error_20 = MvHigh - MeasureHigh;
					it_vecCalInfo->MV_error_80 = MvLow - MeasureLow;
					it_vecCalInfo->MV_error_gain = (MvGain - 1.0) * 1e6;
					it_vecCalInfo->MV_error_offset = MvOffset;
					// MVDiag logging
					it_vecCalInfo->MVDiag_error_20 = MvDiagHigh - MeasureHigh;
					it_vecCalInfo->MVDiag_error_80 = MvDiagLow - MeasureLow;
					it_vecCalInfo->MVDiag_error_gain = ( MvDiagGain - 1.0) * 1e6;
					it_vecCalInfo->MVDiag_error_offset = MvDiagOffset;

					// TODO: verify if the gain and offset errors are within spec.
					if(ActualLoop >= 1)
					{
						it_vecCalInfo->MvWithinAccuracy = true;
						it_vecCalInfo->FvWithinAccuracy = true;
						// MV check
						// check on 125 ppm
                                if( fabs(MvHigh - MeasureHigh) > ((dblMvSpecLimit / 4.0) * JupiterVHi[(ActualVoltageRange[iRangeCounter])]))
						{
							it_vecCalInfo->MvWithinAccuracy = false;
						}
				if(fabs(MvLow - MeasureLow) > ((dblMvSpecLimit / 4.0) * JupiterVHi[(ActualVoltageRange[iRangeCounter])]))
						{
							it_vecCalInfo->MvWithinAccuracy = false;
						}
                                
                                // MV Diag check
                                if( fabs(MvDiagHigh - MeasureHigh) > ((dblMvSpecLimit / 4.0) * JupiterVHi[(ActualVoltageRange[iRangeCounter])]))
						{
							it_vecCalInfo->MvWithinAccuracy = false;
						}
				if(fabs(MvDiagLow - MeasureLow) > ((dblMvSpecLimit / 4.0) * JupiterVHi[(ActualVoltageRange[iRangeCounter])]))
						{
							it_vecCalInfo->MvWithinAccuracy = false;
						}
                                
                                // FV check on 500 ppm
                                if(fabs(FvHigh - MeasureHigh) > ((dblFvSpecLimit / 4.0) * JupiterVHi[(ActualVoltageRange[iRangeCounter])]))
						{
							it_vecCalInfo->FvWithinAccuracy = false;
						}
                                if(fabs(FvLow - MeasureLow) > ((dblFvSpecLimit / 4.0) * JupiterVHi[(ActualVoltageRange[iRangeCounter])]))
						{
							it_vecCalInfo->FvWithinAccuracy = false;
						}

						if(!it_vecCalInfo->MvWithinAccuracy || !it_vecCalInfo->FvWithinAccuracy)
						{
							withinAccuracy = false;
						}

						if(it_vecCalInfo->MvWithinAccuracy && it_vecCalInfo->FvWithinAccuracy)
						{
							it_vecCalInfo->FVMVCalDone = true; // stop bothering me!
						}
					}
					else
					{
						it_vecCalInfo->MvWithinAccuracy = false;
						it_vecCalInfo->FvWithinAccuracy = false;
						it_vecCalInfo->FVMVCalDone = false;
						withinAccuracy = false;
					}

					if(!it_vecCalInfo->FVMVCalDone)
					{
						// add values to saved values
						it_vecCalInfo->FvGain_save 	= it_vecCalInfo->FvGain_save * FvGain;
						it_vecCalInfo->FvOffset_save 	= it_vecCalInfo->FvOffset_save + FvOffset;
						it_vecCalInfo->MvGain_save 	= it_vecCalInfo->MvGain_save * MvGain;

						if(HWREV_3_OR_NEWER)
						{
							MvOffset  = MvOffset/4.0;
						}

						it_vecCalInfo->MvOffset_save 	= it_vecCalInfo->MvOffset_save - MvOffset;
						it_vecCalInfo->MvDiagGain_save = it_vecCalInfo->MvDiagGain_save * MvDiagGain;

						if(HWREV_3_OR_NEWER)
						{
                            MvDiagOffset  = MvDiagOffset/4.0;
						}

						it_vecCalInfo->MvDiagOffset_save = it_vecCalInfo->MvDiagOffset_save - MvDiagOffset;
					}
				}
				ActualLoop++;
			}

			for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
			{
				setBoardActive(it_vecCalInfo->BoardNr);

				// do some logging
				sprintf(szBuf," FVMV calibration - FV (%g V) offset gap", JupiterVHi[(ActualVoltageRange[iRangeCounter])]);	// in mV, L:%g, H:%g	 ,MeasureSpanLow,MeasureSpanHigh
				ret = ReportMsrmntResultOSI(
							getTestID(HDVI_TN_CAL_VF, 101000 + ActualVoltageRange[iRangeCounter]),
							getCurrentTaskName(),
							U_V,
							//SPR 1334557 - Change limits to mV
							-100*1e-3, 	// low limit
							it_vecCalInfo->MeasureSpan_save,	// measured
							100*1e-3, 	// high limit
							szBuf);	// comments (optional parameters: units and scalefactor; see taskbase.h)

				if(ret == keTR_FAILED)
				{
					iPassFail = setCalFail(board());
				}

        	sprintf(szBuf," FVMV calibration - FV (%g V) error 20%%", JupiterVHi[(ActualVoltageRange[iRangeCounter])]);        
				ret = ReportMsrmntResultOSI(
                            getTestID(HDVI_TN_CAL_VF, 100000 + ActualVoltageRange[iRangeCounter]),
                            getCurrentTaskName(), 
                            U_V,
                            FvHigh-(dblFvSpecLimit * JupiterVHi[(ActualVoltageRange[iRangeCounter])]), 	// low limit
							it_vecCalInfo->FV_error_20,			// measured
                            FvHigh+(dblFvSpecLimit * JupiterVHi[(ActualVoltageRange[iRangeCounter])]), 	// high limit
                            szBuf);	// comments (optional parameters: units and scalefactor; see taskbase.h)
		
				if(ret == keTR_FAILED)
				{
					iPassFail = setCalFail(board());
				}

        	sprintf(szBuf," FVMV calibration - FV (%g V) error 80%%", JupiterVHi[(ActualVoltageRange[iRangeCounter])]);        
        	ret = ReportMsrmntResultOSI( 
                            getTestID(HDVI_TN_CAL_VF, 110000 + ActualVoltageRange[iRangeCounter]),
                            getCurrentTaskName(), 
                            U_V,
                            FvLow-(dblFvSpecLimit * JupiterVHi[(ActualVoltageRange[iRangeCounter])]), 	// low limit
							it_vecCalInfo->FV_error_80, 		// measured
                            FvLow+(dblFvSpecLimit * JupiterVHi[(ActualVoltageRange[iRangeCounter])]), 	// high limit
                            szBuf);	// comments (optional parameters: units and scalefactor; see taskbase.h)

				if(ret == keTR_FAILED)
				{
					iPassFail = setCalFail(board());
				}

        	sprintf(szBuf," FVMV calibration - FV (%g V) gain error in ppm", JupiterVHi[(ActualVoltageRange[iRangeCounter])]);        
        	ret = ReportMsrmntResultOSI( 
                            getTestID(HDVI_TN_CAL_VF, 120000 + ActualVoltageRange[iRangeCounter]),
                            getCurrentTaskName(), 
                            U_NULL,
                            -1500.0, 	// low limit
							it_vecCalInfo->FV_error_gain, 		// measured
                            1500.0, 	// high limit
                            szBuf);	// comments (optional parameters: units and scalefactor; see taskbase.h)
		
				if(ret == keTR_FAILED)
				{
					iPassFail = setCalFail(board());
				}

        	sprintf(szBuf," FVMV calibration - FV (%g V) offset error", JupiterVHi[(ActualVoltageRange[iRangeCounter])]);      //in uV   
        	ret = ReportMsrmntResultOSI( 
                            getTestID(HDVI_TN_CAL_VF, 130000 + ActualVoltageRange[iRangeCounter]),
                            getCurrentTaskName(), 
                            U_V,
                            //SPR 1334557 - Remove multiplier
                            - (dblFvSpecLimit * JupiterVHi[(ActualVoltageRange[iRangeCounter])]), 	// low limit
							it_vecCalInfo->FV_error_offset, 	// measured
                            (dblFvSpecLimit * JupiterVHi[(ActualVoltageRange[iRangeCounter])]), 	// high limit
                            szBuf);	// comments (optional parameters: units and scalefactor; see taskbase.h)

				if(ret == keTR_FAILED)
				{
					iPassFail = setCalFail(board());
				}

        	sprintf(szBuf," FVMV calibration - FV (%g V) gain correction", JupiterVHi[(ActualVoltageRange[iRangeCounter])]);        
        	ret = ReportMsrmntResultOSI( 
                            getTestID(HDVI_TN_CAL_VF, 140000 + ActualVoltageRange[iRangeCounter]),
                            getCurrentTaskName(), 
                            U_NULL,
                            0.875, 	// low limit
							it_vecCalInfo->FvGain_save, 						// measured
                            1.125, 	// high limit
                            szBuf);	// comments (optional parameters: units and scalefactor; see taskbase.h)

				if(ret == keTR_FAILED)
				{
					iPassFail = setCalFail(board());
				}
		
        	sprintf(szBuf," FVMV calibration - FV (%g V) offset correction", JupiterVHi[(ActualVoltageRange[iRangeCounter])]);        
        	ret = ReportMsrmntResultOSI( 
                            getTestID(HDVI_TN_CAL_VF, 150000 + ActualVoltageRange[iRangeCounter]),
                            getCurrentTaskName(), 
                            U_V,
                            -(FvRange*0.054), 	// low limit
							it_vecCalInfo->FvOffset_save, 									// measured
                            (FvRange*0.054), 	// high limit
                            szBuf);	// comments (optional parameters: units and scalefactor; see taskbase.h)

				if(ret == keTR_FAILED)
				{
					iPassFail = setCalFail(board());
				}

		// MV logging

        	sprintf(szBuf," FVMV calibration - MV (%g V) error 20%%", JupiterVHi[(ActualVoltageRange[iRangeCounter])]);        
        	ret = ReportMsrmntResultOSI( 
                            getTestID(HDVI_TN_CAL_VM, 100000 + ActualVoltageRange[iRangeCounter]),
                            getCurrentTaskName(), 
                            U_V,
                            //SPR 1334557 - Fixed changing limits
                            -(dblMvSpecLimit * JupiterVHi[(ActualVoltageRange[iRangeCounter])]), 	// low limit
							it_vecCalInfo->MV_error_20, 						// measured
                            (dblMvSpecLimit * JupiterVHi[(ActualVoltageRange[iRangeCounter])]), 	// high limit
							szBuf);	// comments (optional parameters: units and scalefactor; see taskbase.h)

				if(ret == keTR_FAILED)
				{
					iPassFail = setCalFail(board());
				}
		
        	sprintf(szBuf," FVMV calibration - MV (%g V) error 80%%", JupiterVHi[(ActualVoltageRange[iRangeCounter])]);        
        	ret = ReportMsrmntResultOSI( 
                            getTestID(HDVI_TN_CAL_VM, 110000 + ActualVoltageRange[iRangeCounter]),
                            getCurrentTaskName(), 
                            U_V,
                            //SPR 1334557 - Fixed changing limits
                            -(dblMvSpecLimit * JupiterVHi[(ActualVoltageRange[iRangeCounter])]), 	// low limit
							it_vecCalInfo->MV_error_80, 						// measured
                            (dblMvSpecLimit * JupiterVHi[(ActualVoltageRange[iRangeCounter])]), 	// high limit
							szBuf);	// comments (optional parameters: units and scalefactor; see taskbase.h)

				if(ret == keTR_FAILED)
				{
					iPassFail = setCalFail(board());
				}

        	sprintf(szBuf," FVMV calibration - MV (%g V) gain error in ppm", JupiterVHi[(ActualVoltageRange[iRangeCounter])]);        
        	ret = ReportMsrmntResultOSI( 
                            getTestID(HDVI_TN_CAL_VM, 120000 + ActualVoltageRange[iRangeCounter]),
                            getCurrentTaskName(), 
                            U_NULL,
                            -500.0, 	// low limit, was -250
							it_vecCalInfo->MV_error_gain, 						// measured
                            500.0, 	// high limit was 250
                            szBuf);	// comments (optional parameters: units and scalefactor; see taskbase.h)
		
				if(ret == keTR_FAILED)
				{
					iPassFail = setCalFail(board());
				}

        	sprintf(szBuf," FVMV calibration - MV (%g V) offset error", JupiterVHi[(ActualVoltageRange[iRangeCounter])]);    // in uV    
        	ret = ReportMsrmntResultOSI( 
                            getTestID(HDVI_TN_CAL_VM, 130000 + ActualVoltageRange[iRangeCounter]),
                            getCurrentTaskName(), 
                            U_V,
                            //SPR 1334557 - Remove multiplier
                            - (dblMvSpecLimit * JupiterVHi[(ActualVoltageRange[iRangeCounter])]), 	// low limit
							it_vecCalInfo->MV_error_offset, 									// measured
                            (dblMvSpecLimit * JupiterVHi[(ActualVoltageRange[iRangeCounter])]), 	// high limit
                            szBuf);	// comments (optional parameters: units and scalefactor; see taskbase.h)

				if(ret == keTR_FAILED)
				{
					iPassFail = setCalFail(board());
				}

        	sprintf(szBuf," FVMV calibration - MV (%g V) gain correction", JupiterVHi[(ActualVoltageRange[iRangeCounter])]);        
        	ret = ReportMsrmntResultOSI( 
                            getTestID(HDVI_TN_CAL_VM, 140000 + ActualVoltageRange[iRangeCounter]),
                            getCurrentTaskName(), 
                            U_NULL,
                            0.0, 	// low limit
							it_vecCalInfo->MvGain_save, 						// measured
                            2.0, 	// high limit
                            szBuf);	// comments (optional parameters: units and scalefactor; see taskbase.h)

				if(ret == keTR_FAILED)
				{
					iPassFail = setCalFail(board());
				}
		
        	sprintf(szBuf," FVMV calibration - MV (%g V) offset correction", JupiterVHi[(ActualVoltageRange[iRangeCounter])]);        
        	ret = ReportMsrmntResultOSI( 
                            getTestID(HDVI_TN_CAL_VM, 150000 + ActualVoltageRange[iRangeCounter]),
                            getCurrentTaskName(), 
                            U_V,
                            -(FvRange*0.25), 	// low limit
							it_vecCalInfo->MvOffset_save, 									// measured
                            (FvRange*0.25), 	// high limit
                            szBuf);	// comments (optional parameters: units and scalefactor; see taskbase.h)

				if(ret == keTR_FAILED)
				{
					iPassFail = setCalFail(board());
				}

                // save also MVdiag factors

        	sprintf(szBuf," FVMV calibration - MV Diag (%g V) error 20%%", JupiterVHi[(ActualVoltageRange[iRangeCounter])]);        
        	ret = ReportMsrmntResultOSI( 
                            getTestID(HDVI_TN_CAL_VM, 101000 + ActualVoltageRange[iRangeCounter]),
                            getCurrentTaskName(), 
                            U_V,
                            //SPR 1334557 - Fixed changing limilts
                            -(dblMvSpecLimit * JupiterVHi[(ActualVoltageRange[iRangeCounter])]), 	// low limit
							it_vecCalInfo->MVDiag_error_20, 						// measured
                            (dblMvSpecLimit * JupiterVHi[(ActualVoltageRange[iRangeCounter])]), 	// high limit
                            szBuf);	// comments (optional parameters: units and scalefactor; see taskbase.h)

				if(ret == keTR_FAILED)
				{
					iPassFail = setCalFail(board());
				}
		
        	sprintf(szBuf," FVMV calibration - MV Diag (%g V) error 80%%", JupiterVHi[(ActualVoltageRange[iRangeCounter])]);        
        	ret = ReportMsrmntResultOSI( 
                            getTestID(HDVI_TN_CAL_VM, 111000 + ActualVoltageRange[iRangeCounter]),
                            getCurrentTaskName(), 
                            U_V,
                            //SPR 1334557 - Fixed changing limilts
                            -(dblMvSpecLimit * JupiterVHi[(ActualVoltageRange[iRangeCounter])]), 	// low limit
							it_vecCalInfo->MVDiag_error_80, 						// measured
                            (dblMvSpecLimit * JupiterVHi[(ActualVoltageRange[iRangeCounter])]), 	// high limit
                            szBuf);	// comments (optional parameters: units and scalefactor; see taskbase.h)

				if(ret == keTR_FAILED)
				{
					iPassFail = setCalFail(board());
				}

        	sprintf(szBuf," FVMV calibration - MV Diag (%g V) gain error in ppm", JupiterVHi[(ActualVoltageRange[iRangeCounter])]);        
        	ret = ReportMsrmntResultOSI( 
                            getTestID(HDVI_TN_CAL_VM, 121000 + ActualVoltageRange[iRangeCounter]),
                            getCurrentTaskName(), 
                            U_NULL,
                            -500.0, 	// low limit, was -250
							it_vecCalInfo->MVDiag_error_gain, 						// measured
                            500.0, 	// high limit, was 250
                            szBuf);	// comments (optional parameters: units and scalefactor; see taskbase.h)

				if(ret == keTR_FAILED)
				{
					iPassFail = setCalFail(board());
				}
		
        	sprintf(szBuf," FVMV calibration - MV Diag (%g V) offset error", JupiterVHi[(ActualVoltageRange[iRangeCounter])]);   //in uV      
        	ret = ReportMsrmntResultOSI( 
                            getTestID(HDVI_TN_CAL_VM, 131000 + ActualVoltageRange[iRangeCounter]),
                            getCurrentTaskName(), 
                            U_V,
                            //SPR 1334557 - Remove multiplier
                            - (dblMvSpecLimit * JupiterVHi[(ActualVoltageRange[iRangeCounter])]), 	// low limit
							it_vecCalInfo->MVDiag_error_offset, 									// measured
                            (dblMvSpecLimit * JupiterVHi[(ActualVoltageRange[iRangeCounter])]), 	// high limit
                            szBuf);	// comments (optional parameters: units and scalefactor; see taskbase.h)

				if(ret == keTR_FAILED)
				{
					iPassFail = setCalFail(board());
				}

        	sprintf(szBuf," FVMV calibration - MV Diag (%g V) gain correction", JupiterVHi[(ActualVoltageRange[iRangeCounter])]);        
        	ret = ReportMsrmntResultOSI( 
                            getTestID(HDVI_TN_CAL_VM, 141000 + ActualVoltageRange[iRangeCounter]),
                            getCurrentTaskName(), 
                            U_NULL,
                            0.0, 	// low limit
							it_vecCalInfo->MvDiagGain_save, 						// measured
                            2.0, 	// high limit
                            szBuf);	// comments (optional parameters: units and scalefactor; see taskbase.h)

				if(ret == keTR_FAILED)
				{
					iPassFail = setCalFail(board());
				}
		
        	sprintf(szBuf," FVMV calibration - MV Diag (%g V) offset correction", JupiterVHi[(ActualVoltageRange[iRangeCounter])]);        
        	ret = ReportMsrmntResultOSI( 
                            getTestID(HDVI_TN_CAL_VM, 151000 + ActualVoltageRange[iRangeCounter]),
                            getCurrentTaskName(), 
                            U_V,
                            -(FvRange*0.25), 	// low limit
							it_vecCalInfo->MvDiagOffset_save, 									// measured
                            (FvRange*0.25), 	// high limit
                            szBuf);	// comments (optional parameters: units and scalefactor; see taskbase.h)                

		// save factors in array
				switch (ActualVoltageRange[iRangeCounter])
				{
					case VR0:	// mv calibration is done with multiplier set to 4.0
						it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_FV_VR0_G, it_vecCalInfo->FvGain_save);
						it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_FV_VR0_O, it_vecCalInfo->FvOffset_save);
						it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_MV_VR0_G, (double)((it_vecCalInfo->HexMvCalFactor&0xFFFF0000)>>16)  );
						it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_MV_VR0_O, (double)(it_vecCalInfo->HexMvCalFactor&0xFFFF)  );
						// correct dialog value for use with dac correction algorithm.
						it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_DIAG_MUL4_G, it_vecCalInfo->MvDiagGain_save);
						it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_DIAG_MUL4_O, it_vecCalInfo->MvDiagOffset_save);
						break;
					case VR1:	// mv calibration is done with multiplier set to 2.0
						it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_FV_VR1_G, it_vecCalInfo->FvGain_save);
						it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_FV_VR1_O, it_vecCalInfo->FvOffset_save);
						it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_MV_VR1_G, (double)((it_vecCalInfo->HexMvCalFactor&0xFFFF0000)>>16)  );
						it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_MV_VR1_O, (double)(it_vecCalInfo->HexMvCalFactor&0xFFFF)  );
						// correct dialog value for use with dac correction algorithm.
						it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_DIAG_MUL2_G, it_vecCalInfo->MvDiagGain_save);
						it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_DIAG_MUL2_O, it_vecCalInfo->MvDiagOffset_save);
						break;
					case VR2:	// mv calibration is done with multiplier set to 1.0
						it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_FV_VR2_G, it_vecCalInfo->FvGain_save);
						it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_FV_VR2_O, it_vecCalInfo->FvOffset_save);
						it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_MV_VR2_G, (double)((it_vecCalInfo->HexMvCalFactor&0xFFFF0000)>>16)  );
						it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_MV_VR2_O, (double)(it_vecCalInfo->HexMvCalFactor&0xFFFF)  );
						// correct dialog value for use with dac correction algorithm.
						it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_DIAG_MUL1_G, it_vecCalInfo->MvDiagGain_save);
						it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_DIAG_MUL1_O, it_vecCalInfo->MvDiagOffset_save);
						break;
					case VR3:
						it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_FV_VR3_G, it_vecCalInfo->FvGain_save);
						it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_FV_VR3_O, it_vecCalInfo->FvOffset_save);
						it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_MV_VR3_G, (double)((it_vecCalInfo->HexMvCalFactor&0xFFFF0000)>>16)  );
						it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_MV_VR3_O, (double)(it_vecCalInfo->HexMvCalFactor&0xFFFF)  );
						break;
					default:
						break;
				}

				// calculate / get cal factors
				it_vecCalInfo->HexFvCalFactor 				= ulCalculateFvCalFactor(
																it_vecCalInfo->CalDataSet,
																iChannel,
																it_vecCalInfo->FvGain_save,
																it_vecCalInfo->FvOffset_save,
																ActualVoltageRange[iRangeCounter]);
				it_vecCalInfo->HexMvCalFactor 				= ulCalculateMvCalFactor(
																it_vecCalInfo->MvGain_save,
																it_vecCalInfo->MvOffset_save,
																ActualVoltageRange[iRangeCounter]);
				it_vecCalInfo->HexMvDiagCalFactor 			= ulCalculateMvCalFactor(
																it_vecCalInfo->MvDiagGain_save,
																it_vecCalInfo->MvDiagOffset_save,
																ActualVoltageRange[iRangeCounter]);
				it_vecCalInfo->HexMvNormalDiagCalfactor 	= GetAdcCalFactor(
																board(),
																iChannel,
																ActualVoltageRange[iRangeCounter]);

				// write to module memory
				WRITE_BOARD( REG_OFFSET_FV, it_vecCalInfo->HexFvCalFactor &0xFFFF );
				WRITE_BOARD( REG_GAIN_FV, ((it_vecCalInfo->HexFvCalFactor &0xFFFF0000) >> 16));
				// MV calfactor when ADC multiplier is set to eMeasVrange
				WriteMvHexCalFactor(iChannel, eMeasVRange, it_vecCalInfo->HexMvCalFactor);
				// ADC multiplier is set to eDiagVRange
				WriteDiagHexCalFactor(iChannel, eDiagVRange, it_vecCalInfo->HexMvNormalDiagCalfactor);
				WriteDacCalMvHexCalFactor(iChannel, eDiagVRange, it_vecCalInfo->HexMvDiagCalFactor);
				// FV Cal factor
				WriteFvHexCalFactor(iChannel, ActualVoltageRange[iRangeCounter], it_vecCalInfo->HexFvCalFactor,ulGapOffsetFactor);
			}
		}	// end range loop

		waitForHdviReady();

		// set right connection into jupiter
		WRITE(REG_FORCE_SENSE_CONN, 0x8002); // open con EF_FB and restore dgs.
		WRITE(REG_FEEDBACK_CONTROL,0x200);	// reset monitor feedback to ext sense.

		// disconnect calbus to hdvi
		if(m_UseAgilent && m_meter)
		{
			inst()->disconnectCal(sig(),(calRelayOptions)CALRELAY_ALL);
		}
		inst()->disconnectCalLoad(sig(),(calLoadOptions)(~CALLOAD_NONE));

		// reset channel
		inst()->reset(sig(),RESET_SETTINGS);
		inst()->reset(sig(),RESET_CONNECTIONS);
	}
	return iPassFail;

}
#endif

struct MVPASCALINFO
{
public:
	// store the boardnr so we dont have to loop the boardCount
	int BoardNr;

	// cal factors to save
	csc::UINT32 HexMvCalFactor;

	// cal values to save
	double MvGain_save;
	double MvOffset_save;

	// pointer for direct access to the cal dataset
	HDVICalDataset * CalDataSet;

	// status
	int MvWithinAccuracy;

	// save for logging
	double error_20;
	double error_80;
	double error_gain;
	double error_offset;

	// implement construtor and destructor to make sure pointers get initialized and released
	MVPASCALINFO() { CalDataSet = NULL; };
	~MVPASCALINFO() { CalDataSet = NULL; };
};

/**
  *	Does Mv Multiplier 8 calibration of selected channel. Used for baseline calibration of the PAS
  *
  *	\return	bool pass/fail flag
  */
int CSHDVIChannelCalibration::DoMvPasCalibration()
{
	bool	iPassFail=keTR_PASSED;
	
	// values needed for calibration.
	double FvLow, MvLow, MeasureLow, MvZero;
	double FvHigh, MvHigh, MeasureHigh,MeasureZero;
	// gain and offset values.
	double MvGain, MvOffset;	
	double FvMin, FvRange;
        //bool bSwapAdcValues = false;        
        
	std::vector<double> results;
	csc::UINT32 capturedSampleCount;

	const signed int iAvgCount = 4096;

	// middle of range (needed for calibration)
	//double VMid;

	bool withinAccuracy;

	int ActualLoop;
	static int MaxLoops = 8;

	char szBuf[MaxLen];

	// spec limits
        double dblMvSpecLimit = 0.00072 * getLimitSpec(); // double dblMvSpecLimit = 0.00025 * getLimitSpec();             
    	
	// create a vector with boardCount() number of entries
	vector<MVPASCALINFO> vecCalInfo(boardCount());
	// iterator for optimized looping
	vector<MVPASCALINFO>::iterator it_vecCalInfo;

	// configure calibration meter.
	if(m_meter && m_UseAgilent)
	{
		m_meter->confVoltRng(A3458A_defaultVolt, 1);	// configure as voltage ->line now only available for reference purpose.
			m_meter->setNPLC(A3458A_Volt,8);
        }

	for(int iChannel = firstChannel(); iChannel <= lastChannel(); ++iChannel)
	{
		// configure hdvi
		setChannel(iChannel);	// select channel

		// set boolean to swap values if neccessary.
		/*if(!(HWREV_3_OR_NEWER) && (iChannel & 1)==0)
		{
			bSwapAdcValues = true;
		}
		else
		{
			bSwapAdcValues = false;
		}*/

		// init cal info
		int iBoard = 0;
		for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo, ++iBoard)
		{
			// init the calinfo structur
			it_vecCalInfo->BoardNr = iBoard;
			it_vecCalInfo->CalDataSet = ActualHDVICalDataset[iBoard];
		}

		// reset channel
		inst()->reset(sig(),RESET_SETTINGS);
		inst()->reset(sig(),RESET_CONNECTIONS);
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 50);

		// set channel to vis mode
		inst()->setGroupMode(sig(),HDVI_VIS);
		// set to VFVM mode,
		inst()->setForceMode(sig(),VFVM);
		// disable DAC correction
		inst()->setAccuracyMode(sig(),HDVI_ACCURACY_LOW);

		// set the sample average count
		inst()->setSampleAverageCount(sig(), iAvgCount);
        
	waitForHdviReady();
        // set right connection into jupiter
        WRITE(REG_FORCE_SENSE_CONN, 0xC003); // con EF_FB and set dgs.
        WRITE(REG_FEEDBACK_CONTROL,0x380);   // set monitor feedback to ext sense.                                
        WRITE(REG_MEAS_UNIT,0x7);   // set monitor feedback to ext sense, and switch off capacitors.
    		
	// for mul 8 range:
        FvMin = -1.25;  // lowest point
        FvRange = 2.5;  // full scale                                

        // calculate forcing levels and Vmid
        FvLow = FvMin + (FvRange * 0.2);	// 20%
        FvHigh = FvMin + (FvRange * 0.8);	// 80%
        //VMid = FvMin + (FvRange * 0.5);		// 50%

		ActualLoop = 0; // reset actual loop counter

		//Clear already available samples
		inst()->getCapturedSampleCount(sig(), capturedSampleCount);
		if (capturedSampleCount > 0)
		{
			inst()->acquire(sig());
		}

		// set initial gain and offset values
		for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
		{
			setBoardActive(it_vecCalInfo->BoardNr);
			it_vecCalInfo->MvGain_save = 1.0;
			it_vecCalInfo->MvOffset_save = 0.0;
			it_vecCalInfo->MvWithinAccuracy = false;
		}

		withinAccuracy = false;
		while ((ActualLoop < MaxLoops) && (!withinAccuracy) )
		{
			withinAccuracy = true;

			// calculate and set gain and offset corrections
			for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
			{
				setBoardActive(it_vecCalInfo->BoardNr);
				it_vecCalInfo->HexMvCalFactor 			= ulCalculateMvCalFactor(
																it_vecCalInfo->MvGain_save,
																it_vecCalInfo->MvOffset_save,
																VR0);
			}
                
                // force zero.
                inst()->setVForce(sig(),JupiterVHi[VR0],0.0);                                                
                
                // create a short on the calbus to measure zero
			if(m_meter && m_UseAgilent)
			{
                inst()->connectCal(sig(),(calRelayOptions)(CALRELAY_FORCE|CALRELAY_GUARD));    // and connect Agilent.
                inst()->connectCalLoad(sig(),(calLoadOptions)(CALLOAD_VIHiS|CALLOAD_SHORT));
			}
			else
			{
				inst()->connectCalLoad(sig(),(calLoadOptions)(CALLOAD_VIHiS|CALLOAD_SHORT|CALLOAD_AD_Hi|CALLOAD_CAP_1nF));
			}


			WRITE(REG_MEAS_CONFIG,0x500B);	// set adc to normal MV and set multiplier to 8

                // write calfactor for multiplier 8                
			for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
			{
				setBoardActive(it_vecCalInfo->BoardNr);
				WriteMvHexCalFactor(iChannel, VR3, it_vecCalInfo->HexMvCalFactor); // MV calfactor when ADC multiplier is set to 8
			}

			// do measurement with the gpib meter
			PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);	// wait 10ms

			if(m_meter && m_UseAgilent)
			{
					m_meter->readMeter(MeasureZero); // this is the voltage measured when the short is in: our zero
			}
			else
			{
				startMeasure_Calbus(sig()); //MeasureZero
			}

			if(m_meter && m_UseAgilent)
			{
				inst()->disconnectCal(sig(),(calRelayOptions)(CALRELAY_FORCE|CALRELAY_GUARD));
			}

			PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);	// wait 10ms
			inst()->startMeasure(sig()); //MvZero

			inst()->disconnectCalLoad(sig(),(calLoadOptions)(CALLOAD_VIHiS|CALLOAD_SHORT)); // disconnect short.
                inst()->connectCalLoad(sig(),(calLoadOptions)(CALLOAD_VIHiS|CALLOAD_VIHiF));    // connect normal in force mode
			if(m_meter && m_UseAgilent)
			{
				inst()->connectCal(sig(),(calRelayOptions)(CALRELAY_FORCE|CALRELAY_GUARD));	// and reconnect Agilent.
			}
                
                // now set 20% of the voltage
                inst()->setVForce(sig(),JupiterVHi[VR0],FvLow);
                inst()->turnOn(sig());                        
			WRITE(REG_MEAS_CONFIG,0x500B);	// set adc to normal MV and set multiplier to 8

			PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);	// wait 10ms
			if(m_meter && m_UseAgilent)
			{
					m_meter->readMeter(MeasureLow); // this is the voltage measured when the short is in: our zero
			}
			else
			{
				startMeasure_Calbus(sig());
			}

			if(m_meter && m_UseAgilent)
			{
				inst()->disconnectCal(sig(),(calRelayOptions)(CALRELAY_FORCE|CALRELAY_GUARD));
			}
			PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);	// wait 10ms
			inst()->startMeasure(sig()); //MvLow

			if(m_meter && m_UseAgilent)
			{
				inst()->connectCal(sig(),(calRelayOptions)(CALRELAY_FORCE|CALRELAY_GUARD));	// and reconnect Agilent.
			}

                // set 80% voltage                                        
                inst()->setVForce(sig(),JupiterVHi[VR0],FvHigh);

			WRITE(REG_MEAS_CONFIG,0x500B);	// set adc to normal MV and set multiplier to 8

			PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);	// wait 10ms
			if(m_meter && m_UseAgilent)
			{
					m_meter->readMeter(MeasureHigh); // this is the voltage measured when the short is in: our zero
			}
			else
			{
				startMeasure_Calbus(sig()); //MeasureHigh
			}

			if(m_meter && m_UseAgilent)
			{
				inst()->disconnectCal(sig(),(calRelayOptions)(CALRELAY_FORCE|CALRELAY_GUARD));
			}

			PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);	// wait 10ms
			inst()->startMeasure(sig()); //MvHigh

			inst()->turnOff(sig());

			// we need to fool the aqcuire function since it wont accept a multiplier of 8 in MV mode
			WRITE(CSCHDVI_VIS_Measurement_Config, 0x2 | 0x8);

			// get the measured data from the hardware
			inst()->getCapturedSampleCount(sig(), capturedSampleCount);
			inst()->acquire(sig());

			// restore the multiplier again
			WRITE(CSCHDVI_VIS_Measurement_Config, 0x3 | 0x8);

			for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
			{
				setBoardActive(it_vecCalInfo->BoardNr);

				results.clear();
				inst()->getCapturedDataBySite(sig(), it_vecCalInfo->BoardNr, results);

				if(!m_UseAgilent)
				{
					if (capturedSampleCount != 6)
					{
						char errBuffer[MaxLen];
						sprintf(errBuffer,"9. Incorrect number of samples returned, aborting. Expected 6 captured=%d",capturedSampleCount);   //in uV      
						m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), errBuffer);
						setAbort();
						return keTR_ABORTED;
					}

					// divide the results with 2 since we fooled the aqcuire function
					MeasureZero = results[0] / 2;
					MvZero 		= results[1] / 2;
					MeasureLow 	= results[2] / 2;
					MvLow 		= results[3] / 2;
					MeasureHigh = results[4] / 2;
					MvHigh 		= results[5] / 2;
				}
				else
				{
					if (capturedSampleCount != 3)
					{
						char errBuffer[MaxLen];
						sprintf(errBuffer,"10. Incorrect number of samples returned, aborting. Expected 3 captured=%d",capturedSampleCount);   //in uV      
						m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), errBuffer);
						setAbort();
						return keTR_ABORTED;
					}

					// divide the results with 2 since we fooled the aqcuire function
					MvZero 	= results[0] / 2;
					MvLow 	= results[1] / 2;
					MvHigh 	= results[2] / 2;
				}

				// Calucalte MV gain and offset
				if (MvHigh != MvLow)
				{
					MvGain =  (MeasureHigh - MeasureLow) / (MvHigh - MvLow);
				}
				else
				{
					MvGain = 1.0; // unwanted situation
				}

                MvOffset = MeasureZero - MvZero;                        

				it_vecCalInfo->error_20 	= MvHigh - MeasureHigh;
				it_vecCalInfo->error_80 	= MvLow - MeasureLow;
				it_vecCalInfo->error_gain 	= (MvGain - 1.0) * 1e6;
				it_vecCalInfo->error_offset = MvOffset * 2.0;

				it_vecCalInfo->MvWithinAccuracy = true;
				if(ActualLoop >= 1)
				{
					// MV check
					// check on 125 ppm
                    if( fabs(MvHigh - MeasureHigh) > ((dblMvSpecLimit / 4.0) * 1.25))
					{
						it_vecCalInfo->MvWithinAccuracy = false;
					}
                    if(fabs(MvLow - MeasureLow) > ((dblMvSpecLimit / 4.0) * 1.25))
					{
						it_vecCalInfo->MvWithinAccuracy = false;
					}
				}
				else
				{
					it_vecCalInfo->MvWithinAccuracy = false;
				}

				// signal we need another pass if we didnt make it
				if(!it_vecCalInfo->MvWithinAccuracy)
				{
					withinAccuracy = false;
				}

				// add values to saved values
				it_vecCalInfo->MvGain_save = it_vecCalInfo->MvGain_save * MvGain;

				if(HWREV_3_OR_NEWER)
				{
					MvOffset  = MvOffset/2.0; //->divide by 2 in stead of 4, because we do not have a correction calculation for multiply by 8
				}

				it_vecCalInfo->MvOffset_save = it_vecCalInfo->MvOffset_save + MvOffset;
			}

			ActualLoop++;
		}

		// MV logging
		for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
		{
			setBoardActive(it_vecCalInfo->BoardNr);

			sprintf(szBuf," PAS MV (%g V) error 20%%", 1.25);
        	int ret = ReportMsrmntResultOSI( 
                            getTestID(HDVI_TN_CAL_VM, 100003),
                            getCurrentTaskName(), 
                            U_V,
                            //SPR 1334557 - Fixed changing limilts
                            -(dblMvSpecLimit * 1.25), 	// low limit
						it_vecCalInfo->error_20, 						// measured
                            (dblMvSpecLimit * 1.25), 	// high limit
						szBuf);	// comments (optional parameters: units and scalefactor; see taskbase.h)

			if(ret == keTR_FAILED)
			{
				iPassFail = setCalFail(board());
			}

			sprintf(szBuf," PAS MV (%g V) error 80%%", 1.25);
        	ret = ReportMsrmntResultOSI( 
                            getTestID(HDVI_TN_CAL_VM, 110003),
                            getCurrentTaskName(), 
                            U_V,
                            //SPR 1334557 - Fixed changing limilts
                            -(dblMvSpecLimit * 1.25), 	// low limit
						it_vecCalInfo->error_80, 						// measured
                            (dblMvSpecLimit * 1.25), 	// high limit
						szBuf);	// comments (optional parameters: units and scalefactor; see taskbase.h)

			if(ret == keTR_FAILED)
			{
				iPassFail = setCalFail(board());
			}

			sprintf(szBuf," PAS MV (%g V) gain error in ppm", 1.25);
        	ret = ReportMsrmntResultOSI( 
                            getTestID(HDVI_TN_CAL_VM, 120003),
                            getCurrentTaskName(), 
                            U_NULL,
                            -500.0, 	// low limit, was -250
						it_vecCalInfo->error_gain, 						// measured
                            500.0, 	// high limit, was 250
                            szBuf);	// comments (optional parameters: units and scalefactor; see taskbase.h)
		
			if(ret == keTR_FAILED)
			{
				iPassFail = setCalFail(board());
			}

			sprintf(szBuf," PAS MV (%g V) offset error", 1.25);	//in uV
        	ret = ReportMsrmntResultOSI( 
                            getTestID(HDVI_TN_CAL_VM, 120103),
                            getCurrentTaskName(), 
                            U_V,
                            //SPR 1334557 - Removed multiplier
                            -(dblMvSpecLimit * 1.25), 	// low limit
						it_vecCalInfo->error_offset, 									// measured
                            dblMvSpecLimit * 1.25, 	// high limit
                            szBuf);	// comments (optional parameters: units and scalefactor; see taskbase.h)

			if(ret == keTR_FAILED)
			{
				iPassFail = setCalFail(board());
			}

			sprintf(szBuf," PAS MV (%g V) gain correction", 1.25);
        	ret = ReportMsrmntResultOSI( 
                            getTestID(HDVI_TN_CAL_VM, 130003),
                            getCurrentTaskName(), 
                            U_NULL,
                            0.0, 	// low limit
						it_vecCalInfo->MvGain_save, 						// measured
                            2.0, 	// high limit
                            szBuf);	// comments (optional parameters: units and scalefactor; see taskbase.h)
		
			if(ret == keTR_FAILED)
			{
				iPassFail = setCalFail(board());
			}

			sprintf(szBuf," PAS MV (%g V) offset correction", 1.25);
        	ret = ReportMsrmntResultOSI( 
                            getTestID(HDVI_TN_CAL_VM, 140003),
                            getCurrentTaskName(), 
                            U_V,
                            -(FvRange*0.25), 	// low limit
						it_vecCalInfo->MvOffset_save, 									// measured
                            (FvRange*0.25), 	// high limit
                            szBuf);	// comments (optional parameters: units and scalefactor; see taskbase.h)

			if(ret == keTR_FAILED)
			{
				iPassFail = setCalFail(board());
			}

			// save factors in array
			it_vecCalInfo->HexMvCalFactor = ulCalculateMvCalFactor(
												it_vecCalInfo->MvGain_save,
												it_vecCalInfo->MvOffset_save,
												VR0);
			WriteMvHexCalFactor(iChannel,VR3,it_vecCalInfo->HexMvCalFactor);
			// correct dialog value for use with dac correction algorithm.
			it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_MV_VR3_G, (double)((it_vecCalInfo->HexMvCalFactor&0xFFFF0000)>>16)  );
			it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_MV_VR3_O, (double)(it_vecCalInfo->HexMvCalFactor&0xFFFF)  );
		}

		waitForHdviReady();
		// set right connection into jupiter
		WRITE(REG_FORCE_SENSE_CONN, 0x8002); // open con EF_FB and restore dgs.
		WRITE(REG_FEEDBACK_CONTROL,0x200);	// reset monitor feedback to ext sense.

		if(m_UseAgilent && m_meter)
		{
			inst()->disconnectCal(sig(),(calRelayOptions)CALRELAY_ALL);
		}
		inst()->disconnectCalLoad(sig(),(calLoadOptions)(CALLOAD_VIHiS|CALLOAD_VIHiF));	  // connect when only voltage is checked.

		// reset channel
		inst()->reset(sig(),RESET_SETTINGS);
		inst()->reset(sig(),RESET_CONNECTIONS);
		if(m_meter && m_UseAgilent)
		{
			m_meter->confVoltRng(A3458A_defaultVolt, 1);	// configure as voltage ->line now only available for reference purpose.
			m_meter->setNPLC(A3458A_Volt,1);
		}
	}
	return iPassFail;
}

struct FVHIACCCALINFO
{
public:
	// store the boardnr so we dont have to loop the boardCount
	int BoardNr;

	double MvDiagGain_save;
	double MvDiagOffset_save;

	csc::UINT32 HexMvDiagCalFactor;

	// pointer for direct access to the cal dataset
	HDVICalDataset * CalDataSet;

	// status
	bool FvWithinAccuracy;

	// save for logging
	double error_offset;

	// implement construtor and destructor to make sure pointers get initialized and released
	FVHIACCCALINFO() { CalDataSet = NULL; };
	~FVHIACCCALINFO() { CalDataSet = NULL; };
};


struct MVDIFFCALINFO
{
public:
	// store the boardnr so we dont have to loop the boardCount
	int BoardNr;

	double MvGain_save;
	double MvOffset_save;
	csc::UINT32 HexMvCalFactor;

	// pointer for direct access to the cal dataset
	HDVICalDataset * CalDataSet;

	// status
	int MvWithinAccuracy;

	// save for logging
	double error_20;
	double error_80;
	double error_gain;
	double error_offset;

	// implement construtor and destructor to make sure pointers get initialized and released
	MVDIFFCALINFO() { CalDataSet = NULL; };
	~MVDIFFCALINFO() { CalDataSet = NULL; };
};

/**
  *	Does Mv differential calibration of selected channel and the channel before.
  *     Channels are only calibrated in pairs
  *
  *	\param	iBoardNumber:	Number of the board which must be calibrated.
  *	\param	iChannel:	Number of the channel which must be calibrated.
  *
  *	\return	bool pass/fail flag
  */
int CSHDVIChannelCalibration::DoMvDiffCalibration()
{

	/*
	 * Calibration principle:
	 * The 1st channel forces a positive voltage, and the 2nd channel forces a negative voltage.
	 * then the differential measurement is performed.
	 * The reference voltage is measured by use of the Agilent.
	 * the voltage is measured by connecting the agilent separately to the 1st and 2nd measurement point.
	 */

	bool	iPassFail=keTR_PASSED;

	// values needed for calibration.
	double FvLow, MeasureLow;
	double FvHigh, MeasureHigh;

	// gain and offset values.
	double MvGain, MvOffset;
	double FvMin, FvRange;
	bool bSwapAdcValues = false;
	double MeasureChannel1_lo, MeasureChannel2_lo;
	double MeasureChannel1_hi, MeasureChannel2_hi;
	double MvDiff1, MvDiff2;

	// middle of range (needed for calibration)
	//double VMid;
	int ActualLoop;
	const int MaxLoops = 8;
	const int iAvgCount = 2048;

	// base delay = 55 usec
	// delay per each sample average count = 6 usec
	const int uCpuTrigDelay(55 + 6 * iAvgCount);

	JupiterVRanges ActualVoltageRange[]={VR0,VR1,VR2};
	int iRangeCounter;

	std::vector<double> results;
	csc::UINT32 capturedSampleCount;

	char szBuf[MaxLen];

	// spec limits
	double dblMvSpecLimit = 0.0005 * getLimitSpec();     //double dblMvSpecLimit = 0.000125 * getLimitSpec();

	// create a vector with boardCount() number of entries
	vector<MVDIFFCALINFO> vecCalInfo(boardCount());
	// iterator for optimized looping
	vector<MVDIFFCALINFO>::iterator it_vecCalInfo;

	bool withinAccuracy;

	// init cal info
	int iBoard = 0;
	for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo, ++iBoard)
	{
		// init the calinfo structur
		it_vecCalInfo->BoardNr = iBoard;
		it_vecCalInfo->CalDataSet = ActualHDVICalDataset[iBoard];
	}

	// configure calibration meter.
	if(m_UseAgilent && m_meter)
	{
		m_meter->confVoltRng(A3458A_defaultVolt, 1);    // configure as voltage -> line now only available for reference purpose.
	}

	for(int iChannel = firstChannel(); iChannel <= lastChannel(); iChannel+=2)
	{
		// reset up the 2nd channel
		setChannel(iChannel+1);	// select next channel
		// reset channel
		inst()->reset(sig(),RESET_SETTINGS);
		inst()->reset(sig(),RESET_CONNECTIONS);

		// First configure hdvi for the 1st channel
		setChannel(iChannel);	// select channel
		// reset channel
		inst()->reset(sig(),RESET_SETTINGS);
		inst()->reset(sig(),RESET_CONNECTIONS);
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 50);

		//Clear already available samples
		inst()->getCapturedSampleCount(sig(), capturedSampleCount);
		if (capturedSampleCount > 0)
		{
			inst()->acquire(sig());
		}

		// connect calbus to hdvi (only 1st channel)
		if(m_UseAgilent && m_meter)
		{
			inst()->connectCal(sig(),(calRelayOptions)(CALRELAY_FORCE|CALRELAY_GUARD));
		}
		inst()->connectCalLoad(sig(),(calLoadOptions)(CALLOAD_VIHiS|CALLOAD_VIHiF));      // connect when only voltage is checked.

		// set channel to vis mode
		inst()->setGroupMode(sig(),HDVI_VIS);
		// set to VFVM mode,
		inst()->setForceMode(sig(),VFVM);
		// disable DAC correction
		inst()->setAccuracyMode(sig(),HDVI_ACCURACY_LOW);
		// now the highlevel settings are done, we can set up the lowlevel connections.
		waitForHdviReady();
		// set right connection into jupiter
		WRITE(REG_FORCE_SENSE_CONN, 0xC000); // set dgs.
		WRITE(REG_FEEDBACK_CONTROL,0x280);   // set monitor feedback to Force_B.
		WRITE(REG_MEAS_UNIT,0x5);   // set monitor feedback to Force_B, and switch off capacitors.
		waitForHdviReady();
		inst()->turnOn(sig());

		// now set up the 2nd channel
		setChannel(iChannel+1);	// select next channel
		// set channel to vis mode
		inst()->setGroupMode(sig(),HDVI_VIS);
		// set to VFVM mode,
		inst()->setForceMode(sig(),VFVM);
		// disable DAC correction
		inst()->setAccuracyMode(sig(),HDVI_ACCURACY_LOW);
		// set the sample average count
		inst()->setSampleAverageCount(sig(), iAvgCount);

		waitForHdviReady();
		// set right connection into jupiter
		WRITE(REG_FORCE_SENSE_CONN, 0xC000); // set dgs.
		WRITE(REG_FEEDBACK_CONTROL,0x280);   // set monitor feedback to Force_B.
		WRITE(REG_MEAS_UNIT,0x5);   // set monitor feedback to Force_B, and switch off capacitors.
		waitForHdviReady();
		inst()->turnOn(sig());

		// for each range:
		for(iRangeCounter=0 ; iRangeCounter <= 2; iRangeCounter++)
		{
			// set calibration values
			switch (ActualVoltageRange[iRangeCounter])
			{
			case VR0:
				FvMin = -1.8;
				FvRange = 3.6;
				break;
			case VR1:
				FvMin = -3.6;
				FvRange = 7.2;
				break;
			case VR2:
				FvMin = -7.0;
				FvRange = 14.0;
				break;
			case VR3:   // not used.
				FvMin = -15.0;
				FvRange = 32.0;
				break;
			default:
				   break;
			}

			// calculate forcing levels and Vmid
			FvLow = FvMin + (FvRange * 0.2);	// 20%
			FvHigh = FvMin + (FvRange * 0.8);	// 80%
			//VMid = FvMin + (FvRange * 0.5);		// 50%

			for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
			{
				setBoardActive(it_vecCalInfo->BoardNr);
				// set initial gain and offset values
				it_vecCalInfo->MvGain_save = 1.0;
				it_vecCalInfo->MvOffset_save = 0.0;

				// reset accuracy flag
				it_vecCalInfo->MvWithinAccuracy = false;
			}

			ActualLoop = 0; // reset actual loop counter

			// set levels of MV
			inst()->setVLimitHi(sig(),JupiterVHi[(ActualVoltageRange[iRangeCounter])],JupiterVHi[(ActualVoltageRange[iRangeCounter])]);
			inst()->setVLimitLo(sig(),-JupiterVHi[(ActualVoltageRange[iRangeCounter])],JupiterVHi[(ActualVoltageRange[iRangeCounter])]);

			withinAccuracy = false;
			while ((ActualLoop < MaxLoops) && (!withinAccuracy) )
			{
				// set 80% voltage to upper channel, and set 0V to the lower FV
				setChannel(iChannel);	// select channel
				inst()->setVForce(sig(),JupiterVHi[(ActualVoltageRange[iRangeCounter])],FvHigh/2.0);
				waitForHdviReady();

				WRITE(REG_FORCE_SENSE_CONN,0x3); // connect EF-FB to measure voltage.
				PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);	// wait 10ms
				waitForHdviReady();

				// measure with agilent
				if(m_UseAgilent && m_meter)
				{
					m_meter->readMeter(MeasureChannel1_hi);
				}
				else
				{
					// need a delay after a trigger to finish the measure before swiching channels
					startMeasure_Calbus(sig(), uCpuTrigDelay); //MeasureChannel1_hi
				}

				WRITE(REG_FORCE_SENSE_CONN,0x2); // disable EF_FB -> disconnect from calbus
				waitForHdviReady();

				// now set up the 2nd channel and measure it.
				PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);
				setChannel(iChannel+1);	// select channel
				inst()->setVForce(sig(),JupiterVHi[(ActualVoltageRange[iRangeCounter])],FvLow/2.0);
				waitForHdviReady();

				WRITE(REG_FORCE_SENSE_CONN,0x3); // set sel-ES to Force_A and enable ES_OE
				PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);	// wait 10ms
				waitForHdviReady();

				// measure with agilent
				if(m_UseAgilent && m_meter)
				{
					m_meter->readMeter(MeasureChannel2_hi);
				}
				else
				{
					// need a delay after a trigger to finish the measure before swiching channels
					startMeasure_Calbus(sig(), uCpuTrigDelay); //MeasureChannel2_hi
				}

				WRITE(REG_FORCE_SENSE_CONN,0x2); // disable ES_OE -> disconnect from calbus
				waitForHdviReady();

				// now we can measure with the MV in differential mode.
				// first set the calfactor.
				for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
				{
					setBoardActive(it_vecCalInfo->BoardNr);
					it_vecCalInfo->HexMvCalFactor = ulCalculateMvCalFactor(
														it_vecCalInfo->MvGain_save,
														it_vecCalInfo->MvOffset_save,
														ActualVoltageRange[iRangeCounter]);

					switch(ActualVoltageRange[iRangeCounter])
					{
					case VR0:
						WriteMvDiffHexCalFactor(iChannel, VR2,it_vecCalInfo->HexMvCalFactor); // MV calfactor when ADC multiplier is set to 4
						WriteMvDiffHexCalFactor(iChannel+1, VR2,it_vecCalInfo->HexMvCalFactor); // MV calfactor when ADC multiplier is set to 4
						break;
					case VR1:
						WriteMvDiffHexCalFactor(iChannel, VR1,it_vecCalInfo->HexMvCalFactor); // MV calfactor when ADC multiplier is set to 2
						WriteMvDiffHexCalFactor(iChannel+1, VR1,it_vecCalInfo->HexMvCalFactor); // MV calfactor when ADC multiplier is set to 2
						break;
					case VR2:
					case VR3:
						WriteMvDiffHexCalFactor(iChannel, VR0,it_vecCalInfo->HexMvCalFactor); // MV calfactor when ADC multiplier is set to 1
						WriteMvDiffHexCalFactor(iChannel+1, VR0,it_vecCalInfo->HexMvCalFactor); // MV calfactor when ADC multiplier is set to 2
						break;
					default:
						break;
					}
				}
				// now do measurement
				PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);
				setChannel(iChannel);	// select channel
				inst()->startMeasure(sig(), uCpuTrigDelay); //MvDiff1

				// had to do the diff measure low level
				WRITE(CSCHDVI_VIS_Measurement_Config, 0x6000 | 0x0100 | (12 << 4));             // measure differential
				waitForHdviReady();
				WRITE(CSCHDVI_VIS_StartMeasurement,0x1); // measure MvDiff1
				waitForHdviReady();
				PhxUtils::DmdBus_waitMilliSecDly(slot(), uCpuTrigDelay * 1e-3);
				WRITE(CSCHDVI_VIS_Measurement_Config, 0x5000  | 0x0100 | (12 << 4));             // measure on Single ended
				waitForHdviReady();

				// set 20% voltage to upper channel, and set 0V to the lower FV
				setChannel(iChannel);	// select channel
				inst()->setVForce(sig(),JupiterVHi[(ActualVoltageRange[iRangeCounter])],FvLow/2.0);
				waitForHdviReady();

				WRITE(REG_FORCE_SENSE_CONN,0x3); // connect EF-FB to measure voltage.
				PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);	// wait 10ms
				waitForHdviReady();

				// measure with agilent
				if(m_UseAgilent && m_meter)
				{
					m_meter->readMeter(MeasureChannel1_lo);
				}
				else
				{
					// need a delay after a trigger to finish the measure before swiching channels
					startMeasure_Calbus(sig(), uCpuTrigDelay); //MeasureChannel1_lo
				}

				WRITE(REG_FORCE_SENSE_CONN,0x2); // disable EF_FB -> disconnect from calbus
				waitForHdviReady();

				// now set up the 2nd channel and measure it.
				PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);
				setChannel(iChannel+1);	// select channel
				inst()->setVForce(sig(),JupiterVHi[(ActualVoltageRange[iRangeCounter])],FvHigh/2.0);
				waitForHdviReady();

				WRITE(REG_FORCE_SENSE_CONN,0x3); // set sel-ES to Force_A and enable ES_OE
				PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);	// wait 10ms
				waitForHdviReady();

				// measure with agilent
				if(m_UseAgilent && m_meter)
				{
					m_meter->readMeter(MeasureChannel2_lo);
				}
				else
				{
					// need a delay after a trigger to finish the measure before swiching channels
					startMeasure_Calbus(sig(), uCpuTrigDelay); //MeasureChannel2_lo
				}

				WRITE(REG_FORCE_SENSE_CONN,0x2); // disable ES_OE -> disconnect from calbus
				waitForHdviReady();

				// now do measurement (double not set calfactor -> is already set earlier.
				PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);
				setChannel(iChannel);	// select channel
				// need a delay after a trigger to finish the measure before swiching channels
				inst()->startMeasure(sig(), uCpuTrigDelay); //MvDiff2

				// had to do the diff measure low level
				WRITE(CSCHDVI_VIS_Measurement_Config, 0x6000 | 0x0100 | (12 << 4));             // measure differential
				waitForHdviReady();
				WRITE(CSCHDVI_VIS_StartMeasurement,0x1); // measure MvDiff2
				waitForHdviReady();
				PhxUtils::DmdBus_waitMilliSecDly(slot(), uCpuTrigDelay * 1e-3);
				WRITE(CSCHDVI_VIS_Measurement_Config, 0x5000  | 0x0100 | (12 << 4));             // measure on Single ended
				waitForHdviReady();

				//get the measured data from the hardware
				if(!m_UseAgilent)
				{
					inst()->getCapturedSampleCount(sig(), capturedSampleCount);
					if (capturedSampleCount != 6)
					{
						char errBuffer[MaxLen];
						sprintf(errBuffer,"12. Incorrect number of samples returned, aborting. Expected 6 captured=%d",capturedSampleCount);   //in uV      
						m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), errBuffer);
						return keTR_FAILED;
					}
					inst()->acquire(sig());

					//also get the samples for the other channels
					setChannel(iChannel + 1);

					inst()->getCapturedSampleCount(sig(), capturedSampleCount);
					if (capturedSampleCount != 2)
					{
						char errBuffer[MaxLen];
						sprintf(errBuffer,"13 Incorrect number of samples returned, aborting. Expected 2 captured=%d",capturedSampleCount);   //in uV      
						m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), errBuffer);
						return keTR_FAILED;
					}
					inst()->acquire(sig());

					setChannel(iChannel);
				}
				else
				{
					if (capturedSampleCount != 2)
					{
						char errBuffer[MaxLen];
						sprintf(errBuffer,"14. Incorrect number of samples returned, aborting. Expected 2 captured=%d",capturedSampleCount);   //in uV      
						m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), errBuffer);
						return keTR_FAILED;
					}
				}

				withinAccuracy = true;
				for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
				{
					setBoardActive(it_vecCalInfo->BoardNr);

					if(it_vecCalInfo->MvWithinAccuracy)
					{
						continue;
					}

					setChannel(iChannel);

					results.clear();
					inst()->getCapturedDataBySite(sig(), it_vecCalInfo->BoardNr, results);

					if(!m_UseAgilent)
					{
						MeasureChannel1_hi 	= results[0];
						MvDiff1				= results[2];
						MeasureChannel1_lo 	= results[3];
						MvDiff2				= results[5];

						setChannel(iChannel + 1);

						results.clear();
						inst()->getCapturedDataBySite(sig(), it_vecCalInfo->BoardNr, results);

						MeasureChannel2_hi 	= results[0];
						MeasureChannel2_lo 	= results[1];

						setChannel(iChannel);
					}
					else
					{
						MvDiff1 	= results[0];
						MvDiff2 	= results[1];
					}

					MeasureHigh = MeasureChannel1_hi - MeasureChannel2_hi;
					MeasureLow = MeasureChannel1_lo - MeasureChannel2_lo;

					// Now calculate MV gain and offset
					if (MvDiff1 != MvDiff2)
					{
						MvGain =  (MeasureHigh - MeasureLow) / (MvDiff1 - MvDiff2);
					}
					else
					{
						MvGain = 1.0; // unwanted situation
					}

					if(!bSwapAdcValues)
					{
						MvOffset = (MvGain * MvDiff1) - MeasureHigh;
					}
					else
					{
						MvOffset = MeasureHigh - (MvGain * MvDiff1);
					}

					it_vecCalInfo->error_20 = MvDiff1 - MeasureHigh;
					it_vecCalInfo->error_80 = MvDiff2 - MeasureLow;
					it_vecCalInfo->error_gain = (MvGain - 1.0) * 1e6;
					it_vecCalInfo->error_offset = MvOffset;

					it_vecCalInfo->MvWithinAccuracy = true;
					if(ActualLoop >= 1)
					{
						// MV check
						// check on 125 ppm
						if( fabs(MvDiff1 - MeasureHigh) > ((dblMvSpecLimit/4.0) * JupiterVHi[(ActualVoltageRange[iRangeCounter])]))
						{
							it_vecCalInfo->MvWithinAccuracy = false;
						}

						if(fabs(MvDiff2 - MeasureLow) > ((dblMvSpecLimit/4.0) * JupiterVHi[(ActualVoltageRange[iRangeCounter])]))
						{
							it_vecCalInfo->MvWithinAccuracy = false;
						}
					}
					else
					{
						it_vecCalInfo->MvWithinAccuracy = false;
					}

					// add values to saved values
					it_vecCalInfo->MvGain_save = it_vecCalInfo->MvGain_save * MvGain;

					if(HWREV_3_OR_NEWER)
					{
						MvOffset  = MvOffset/4.0;
					}
					it_vecCalInfo->MvOffset_save = it_vecCalInfo->MvOffset_save - MvOffset;

					if(!it_vecCalInfo->MvWithinAccuracy)
					{
						withinAccuracy = false;
					}
				}
				ActualLoop++;
			}

			// MV logging
			for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
			{
				int ret;
				setBoardActive(it_vecCalInfo->BoardNr);
				setChannel(iChannel);

				sprintf(szBuf,"MV diff (%g V) error 20%%", JupiterVHi[(ActualVoltageRange[iRangeCounter])]);
				ret = ReportMsrmntResultOSI(
						getTestID(HDVI_TN_CAL_VM, 200000 + ActualVoltageRange[iRangeCounter]),
						getCurrentTaskName(),
						U_V,
						//SPR 1334557 - Fix changing limits
						-(dblMvSpecLimit * JupiterVHi[(ActualVoltageRange[iRangeCounter])]), 	// low limit
						it_vecCalInfo->error_20, 						// measured
						(dblMvSpecLimit * JupiterVHi[(ActualVoltageRange[iRangeCounter])]), 	// high limit
						szBuf);	// comments (optional parameters: units and scalefactor; see taskbase.h)

				if(ret == keTR_FAILED)
				{
					iPassFail = setCalFail(it_vecCalInfo->BoardNr);
				}

				sprintf(szBuf,"MV diff (%g V) error 80%%", JupiterVHi[(ActualVoltageRange[iRangeCounter])]);
				ret = ReportMsrmntResultOSI(
						getTestID(HDVI_TN_CAL_VM, 210000 + ActualVoltageRange[iRangeCounter]),
						getCurrentTaskName(),
						U_V,
						//SPR 1334557 - Fix changing limits
						-(dblMvSpecLimit * JupiterVHi[(ActualVoltageRange[iRangeCounter])]), 	// low limit
						it_vecCalInfo->error_80, 						// measured
						(dblMvSpecLimit * JupiterVHi[(ActualVoltageRange[iRangeCounter])]), 	// high limit
						szBuf);	// comments (optional parameters: units and scalefactor; see taskbase.h)

				if(ret == keTR_FAILED)
				{
					iPassFail = setCalFail(it_vecCalInfo->BoardNr);
				}

				// widend limits to 1000. informative
				sprintf(szBuf,"MV diff (%g V) gain error in ppm", JupiterVHi[(ActualVoltageRange[iRangeCounter])]);
				ret = ReportMsrmntResultOSI(
						getTestID(HDVI_TN_CAL_VM, 220000 + ActualVoltageRange[iRangeCounter]),
						getCurrentTaskName(),
						U_NULL,
						-1000.0, 	// low limit
						it_vecCalInfo->error_gain, 						// measured
						1000.0, 	// high limit
						szBuf);	// comments (optional parameters: units and scalefactor; see taskbase.h)

				if(ret == keTR_FAILED)
				{
					iPassFail = setCalFail(it_vecCalInfo->BoardNr);
				}

				sprintf(szBuf,"MV diff (%g V) offset error", JupiterVHi[(ActualVoltageRange[iRangeCounter])]);    //in uV
				ret = ReportMsrmntResultOSI(
						getTestID(HDVI_TN_CAL_VM, 230000 + ActualVoltageRange[iRangeCounter]),
						getCurrentTaskName(),
						U_V,
						//SPR 1334557 - Remove muliplier
						- (dblMvSpecLimit * JupiterVHi[(ActualVoltageRange[iRangeCounter])]), 	// low limit
						it_vecCalInfo->error_offset, 									// measured
						(dblMvSpecLimit * JupiterVHi[(ActualVoltageRange[iRangeCounter])]), 	// high limit
						szBuf);	// comments (optional parameters: units and scalefactor; see taskbase.h)

				if(ret == keTR_FAILED)
				{
					iPassFail = setCalFail(it_vecCalInfo->BoardNr);
				}

				sprintf(szBuf,"MV diff (%g V) gain correction", JupiterVHi[(ActualVoltageRange[iRangeCounter])]);
				ret = ReportMsrmntResultOSI(
						getTestID(HDVI_TN_CAL_VM, 240000 + ActualVoltageRange[iRangeCounter]),
						getCurrentTaskName(),
						U_NULL,
						0.0, 	// low limit
						it_vecCalInfo->MvGain_save, 						// measured
						2.0, 	// high limit
						szBuf);	// comments (optional parameters: units and scalefactor; see taskbase.h)

				if(ret == keTR_FAILED)
				{
					iPassFail = setCalFail(it_vecCalInfo->BoardNr);
				}

				sprintf(szBuf,"MV diff (%g V) offset correction", JupiterVHi[(ActualVoltageRange[iRangeCounter])]);
				ret = ReportMsrmntResultOSI(
						getTestID(HDVI_TN_CAL_VM, 250000 + ActualVoltageRange[iRangeCounter]),
						getCurrentTaskName(),
						U_V,
						-(FvRange*0.25), 	// low limit
						it_vecCalInfo->MvOffset_save, 									// measured
						(FvRange*0.25), 	// high limit
						szBuf);	// comments (optional parameters: units and scalefactor; see taskbase.h)

				if(ret == keTR_FAILED)
				{
					iPassFail = setCalFail(it_vecCalInfo->BoardNr);
				}

				// write to module memory
				it_vecCalInfo->HexMvCalFactor = ulCalculateMvCalFactor(
													it_vecCalInfo->MvGain_save,
													it_vecCalInfo->MvOffset_save,
													ActualVoltageRange[iRangeCounter]);

				// save factors in array
				switch (ActualVoltageRange[iRangeCounter])
				{
				case VR0:   // mv calibration is done with multiplier set to 4.0
					it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_MV_VR0_DIFF_G, (double)((it_vecCalInfo->HexMvCalFactor&0xFFFF0000)>>16)  );
					it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_MV_VR0_DIFF_O, (double)( it_vecCalInfo->HexMvCalFactor&0xFFFF)  );
					it_vecCalInfo->CalDataSet->SetCalValue(iChannel+1,HDVI_CF_MV_VR0_DIFF_G, (double)((it_vecCalInfo->HexMvCalFactor&0xFFFF0000)>>16)  );
					it_vecCalInfo->CalDataSet->SetCalValue(iChannel+1,HDVI_CF_MV_VR0_DIFF_O, (double)( it_vecCalInfo->HexMvCalFactor&0xFFFF)  );
					break;
				case VR1:   // mv calibration is done with multiplier set to 2.0
					it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_MV_VR1_DIFF_G, (double)((it_vecCalInfo->HexMvCalFactor&0xFFFF0000)>>16)  );
					it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_MV_VR1_DIFF_O, (double)( it_vecCalInfo->HexMvCalFactor&0xFFFF)  );
					it_vecCalInfo->CalDataSet->SetCalValue(iChannel+1,HDVI_CF_MV_VR1_DIFF_G, (double)((it_vecCalInfo->HexMvCalFactor&0xFFFF0000)>>16)  );
					it_vecCalInfo->CalDataSet->SetCalValue(iChannel+1,HDVI_CF_MV_VR1_DIFF_O, (double)( it_vecCalInfo->HexMvCalFactor&0xFFFF)  );
					break;
				case VR2:   // mv calibration is done with multiplier set to 1.0
					it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_MV_VR2_DIFF_G, (double)((it_vecCalInfo->HexMvCalFactor&0xFFFF0000)>>16)  );
					it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_MV_VR2_DIFF_O, (double)( it_vecCalInfo->HexMvCalFactor&0xFFFF)  );
					it_vecCalInfo->CalDataSet->SetCalValue(iChannel+1,HDVI_CF_MV_VR2_DIFF_G, (double)((it_vecCalInfo->HexMvCalFactor&0xFFFF0000)>>16)  );
					it_vecCalInfo->CalDataSet->SetCalValue(iChannel+1,HDVI_CF_MV_VR2_DIFF_O, (double)( it_vecCalInfo->HexMvCalFactor&0xFFFF)  );
					break;
				case VR3:
					it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_MV_VR3_DIFF_G, (double)((it_vecCalInfo->HexMvCalFactor&0xFFFF0000)>>16)  );
					it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_MV_VR3_DIFF_O, (double)( it_vecCalInfo->HexMvCalFactor&0xFFFF)  );
					it_vecCalInfo->CalDataSet->SetCalValue(iChannel+1,HDVI_CF_MV_VR3_DIFF_G, (double)((it_vecCalInfo->HexMvCalFactor&0xFFFF0000)>>16)  );
					it_vecCalInfo->CalDataSet->SetCalValue(iChannel+1,HDVI_CF_MV_VR3_DIFF_O, (double)( it_vecCalInfo->HexMvCalFactor&0xFFFF)  );
					break;
				default:
					break;
				}

				// set calfactor.
				switch(ActualVoltageRange[iRangeCounter])
				{
				case VR0:
					WriteMvDiffHexCalFactor(iChannel, VR2,it_vecCalInfo->HexMvCalFactor); // MV calfactor when ADC multiplier is set to 4
					WriteMvDiffHexCalFactor(iChannel+1, VR2,it_vecCalInfo->HexMvCalFactor); // MV calfactor when ADC multiplier is set to 4
					break;
				case VR1:
					WriteMvDiffHexCalFactor(iChannel, VR1,it_vecCalInfo->HexMvCalFactor); // MV calfactor when ADC multiplier is set to 2
					WriteMvDiffHexCalFactor(iChannel+1, VR1,it_vecCalInfo->HexMvCalFactor); // MV calfactor when ADC multiplier is set to 2
					break;
				case VR2:
				case VR3:
					WriteMvDiffHexCalFactor(iChannel, VR0,it_vecCalInfo->HexMvCalFactor); // MV calfactor when ADC multiplier is set to 1
					WriteMvDiffHexCalFactor(iChannel+1, VR0,it_vecCalInfo->HexMvCalFactor); // MV calfactor when ADC multiplier is set to 2
					break;
				default:
					break;
				}
			}

			// reset channel
			setChannel(iChannel);	// select channel
			inst()->setVForce(sig(),JupiterVHi[(ActualVoltageRange[iRangeCounter])],0.0);
			setChannel(iChannel+1);	// select channel
			inst()->setVForce(sig(),JupiterVHi[(ActualVoltageRange[iRangeCounter])],0.0);
		}	// end range loop

		waitForHdviReady();

		// set right connection into jupiter
		WRITE(REG_FORCE_SENSE_CONN, 0x8002); // open con EF_FB and restore dgs.
		WRITE(REG_FEEDBACK_CONTROL,0x200);   // reset monitor feedback to ext sense.

		// disconnect calbus to hdvi
		inst()->disconnectCal(sig(),(calRelayOptions)CALRELAY_ALL);
		inst()->disconnectCalLoad(sig(),(calLoadOptions)(CALLOAD_VIHiS|CALLOAD_VIHiF));      // connect when only voltage is checked.

		// reset channel
		setChannel(iChannel);	// select channel
		inst()->turnOff(sig());
		inst()->reset(sig(),RESET_SETTINGS);
		inst()->reset(sig(),RESET_CONNECTIONS);
		setChannel(iChannel+1);	// select channel
		inst()->turnOff(sig());
		inst()->reset(sig(),RESET_SETTINGS);
		inst()->reset(sig(),RESET_CONNECTIONS);
	}
	return iPassFail;
}

struct CMRRCALINFO
{
public:
	// store the boardnr so we dont have to loop the boardCount
	int BoardNr;

	//
	double dblCmrr;
	double dblMIOffset;

	// pointer for direct access to the cal dataset
	HDVICalDataset * CalDataSet;

	// implement construtor and destructor to make sure pointers get initialized and released
	CMRRCALINFO() { CalDataSet = NULL; };
	~CMRRCALINFO() { CalDataSet = NULL; };
};

/**
  *	Does Cmrr calibration of selected channel (must be done prior before FiMi cal).
  *
  *	\param	iBoardNumber:	Number of the board which must be calibrated.
  *	\param	iChannel:	Number of the channel which must be calibrated.
  *  
  *	\return	bool pass/fail flag
  */
int CSHDVIChannelCalibration::DoCmrrCalibration()
{
	//Private Function do_cmrr_cal(channelstring As String, slot As Long, channel As Integer)
        bool	iPassFail=keTR_PASSED;	
	csc::UINT32 ulAdcHexValueToWrite;

        JupiterIRanges eActualCurrentRange[]={IR0,IR1,IR2,IR3,IR4,IR5};
	int RangeCounter;
        double dblVrange = 7.0; // VR1

    	double dblF20, dblF80;
	//double dblGain1, dblGain2;
	double dblM20_1, dblM20_2, dblM80_1, dblM80_2;
	double dblMIZero;
        double ADCGain, ADCOffset;
	int iAvgCount = 2048;
        char szBuffer[MaxLen];

	std::vector<double> results;
	csc::UINT32 capturedSampleCount;

	// create a vector with boardCount() number of entries
	vector<CMRRCALINFO> vecCalInfo(boardCount());
	// iterator for optimized looping
	vector<CMRRCALINFO>::iterator it_vecCalInfo;

	// init cal info
	int iBoard = 0;
	for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo, ++iBoard)
	{
		// init the calinfo structur
		it_vecCalInfo->BoardNr = iBoard;
		it_vecCalInfo->CalDataSet = ActualHDVICalDataset[iBoard];
	}
        
        // switched off due to problems with CMRR calibration.
        dblF20 = -6.6;
        dblF80 = +6.6;
        
	for(int iChannel = firstChannel(); iChannel <= lastChannel(); ++iChannel)
	{
        // configure hdvi
        setChannel(iChannel);	// select channel   

        // reset channel
        inst()->reset(sig(),RESET_SETTINGS);
        inst()->reset(sig(),RESET_CONNECTIONS);

		//Clear already available samples
		inst()->getCapturedSampleCount(sig(), capturedSampleCount);
		if (capturedSampleCount > 0)
		{
			inst()->acquire(sig());
		}

        // set channel to vis mode    
        inst()->setGroupMode(sig(),HDVI_VIS);
        // set to VFVM mode, 
        inst()->setForceMode(sig(),VFIM);  

        //
        inst()->setAccuracyMode(sig(),HDVI_ACCURACY_LOW); // set accuracy to low
        inst()->setAccuracyMode(sig(),HDVI_ACCURACY_LOW); // set accuracy to low
        
		// set the sample average count
		inst()->setSampleAverageCount(sig(), iAvgCount);
        
	for(RangeCounter=0; RangeCounter<=5;RangeCounter++)
	{
			// set the current limits -> sets current range.
			inst()->setILimitHi(sig(),JupiterIHi[eActualCurrentRange[RangeCounter]],JupiterIHi[eActualCurrentRange[RangeCounter]]);
			inst()->setILimitLo(sig(),-JupiterIHi[eActualCurrentRange[RangeCounter]],-JupiterIHi[eActualCurrentRange[RangeCounter]]);

			// get ADC calcorrection for this channel -> made during ADC calibration and saved
			for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
			{
				setBoardActive(it_vecCalInfo->BoardNr);
				it_vecCalInfo->CalDataSet->GetCalValue(iChannel, HDVI_CF_ADC_M8_G, ADCGain);
				it_vecCalInfo->CalDataSet->GetCalValue(iChannel, HDVI_CF_ADC_M8_O, ADCOffset);
                ulAdcHexValueToWrite = ulCalculateAdcCalFactor(ADCGain, ADCOffset , VR2);	                            
                
				it_vecCalInfo->dblCmrr = 0;
				it_vecCalInfo->dblMIOffset = 0;

				//set this ADC calcorrection into memory.
				WriteMiHexCalFactor(iChannel, eActualCurrentRange[RangeCounter],ulAdcHexValueToWrite,ulAdcHexValueToWrite);
			}

		// set up channel to 20% point, cmrr-15.
		inst()->setVForce(sig(),dblVrange,dblF20);
                                
			WRITE(REG_FORCE_SENSE_CONN, 0xC000); // set C-bit to connect dgs
			WRITE(REG_FEEDBACK_CONTROL,0x280);  // set sel-FB to 0: feedback on forceB
                
		inst()->turnOn(sig());
    
		// set the CMRR value to -15
		WRITE(REG_CMRR_ADJ,0x83F0);    
                inst()->setVForce(sig(),dblVrange,dblF20);
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);
		waitForHdviReady();                                
			inst()->startMeasure(sig()); //dblM20_1
			waitForHdviReady();

			inst()->setVForce(sig(),dblVrange,dblF80);
			PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);
			waitForHdviReady();
			inst()->startMeasure(sig()); //dblM80_1
			waitForHdviReady();
                
                // 20% point, cmrr +15
		WRITE(REG_CMRR_ADJ,0x82F0);    
                inst()->setVForce(sig(),dblVrange,dblF20);
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);
		waitForHdviReady();				        
			inst()->startMeasure(sig()); //dblM20_2
			waitForHdviReady();
						
		inst()->setVForce(sig(),dblVrange,dblF80);                
                PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);
		waitForHdviReady();
			inst()->startMeasure(sig()); //dblM80_2
			waitForHdviReady();

			// get the measured data from the hardware
			inst()->getCapturedSampleCount(sig(), capturedSampleCount);
			if (capturedSampleCount != 4)
			{
				char errBuffer[MaxLen];
				sprintf(errBuffer,"15. Incorrect number of samples returned, aborting. Expected 4 captured=%d",capturedSampleCount);   //in uV      
				m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), errBuffer);
				setAbort();
				return keTR_ABORTED;
			}
			inst()->acquire(sig());

			for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
			{
				setBoardActive(it_vecCalInfo->BoardNr);

				results.clear();
				inst()->getCapturedDataBySite(sig(), it_vecCalInfo->BoardNr, results);

				dblM20_1 	= results[0];
				dblM80_1	= results[1];
				dblM20_2 	= results[2];
				dblM80_2	= results[3];
		
		// calculate cmrr                
		//dblGain1 = (dblM80_1 - dblM20_1) / (dblF80 - dblF20);
		//dblGain2 = (dblM80_2 - dblM20_2) / (dblF80 - dblF20);

				if((dblM80_2-dblM20_2-dblM80_1+dblM20_1)!=0)
				{
					it_vecCalInfo->dblCmrr = -15.0 + fabs(30.0*(dblM80_1-dblM20_1)/(dblM80_2-dblM20_2-dblM80_1+dblM20_1));
				}
				else
				{
					it_vecCalInfo->dblCmrr=0.0;
				}
                
                if(JupiterIHi[eActualCurrentRange[RangeCounter]]==0.256)
                {
                    dblM20_1 = dblM20_1/0.512;
                    dblM80_1 = dblM80_1/0.512;
                    dblM20_2 = dblM20_2/0.512;
                    dblM20_2 = dblM20_2/0.512;
                } 
                else
                {
                    dblM20_1 = dblM20_1/JupiterIHi[eActualCurrentRange[RangeCounter]];
                    dblM80_1 = dblM80_1/JupiterIHi[eActualCurrentRange[RangeCounter]];
                    dblM20_2 = dblM20_2/JupiterIHi[eActualCurrentRange[RangeCounter]];
                    dblM20_2 = dblM20_2/JupiterIHi[eActualCurrentRange[RangeCounter]];
                }    
                
                //dblGain1 = (dblM80_1 - dblM20_1) / (dblF80 - dblF20);
		//dblGain2 = (dblM80_2 - dblM20_2) / (dblF80 - dblF20);
                
				if(it_vecCalInfo->dblCmrr > 15)
				{
					it_vecCalInfo->dblCmrr=15;
				}

				if(it_vecCalInfo->dblCmrr < -15)
				{
					it_vecCalInfo->dblCmrr=-15;
				}

				if((it_vecCalInfo->dblCmrr-((int)it_vecCalInfo->dblCmrr)) >0.5)
				{
					it_vecCalInfo->dblCmrr = (int)it_vecCalInfo->dblCmrr+1.0;
				}
				else if((it_vecCalInfo->dblCmrr-((int)it_vecCalInfo->dblCmrr)) < -0.5)
				{
					it_vecCalInfo->dblCmrr = (int)it_vecCalInfo->dblCmrr-1.0;
				}
				else
				{
					it_vecCalInfo->dblCmrr = (int)it_vecCalInfo->dblCmrr;
				}

				// save calfactor
				WriteCmrrHexCalFactor(iChannel, eActualCurrentRange[RangeCounter], (signed int) it_vecCalInfo->dblCmrr, 0.0);
			}

			if(RangeCounter < 3)
                {
                    // find MI-I-0 value -> needed for MI_os register.
                    inst()->setVForce(sig(),1.8,0.0);                
                    PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);
				inst()->startMeasure(sig()); //dblMIZero
				waitForHdviReady();

				// get the measured data from the hardware
				inst()->getCapturedSampleCount(sig(), capturedSampleCount);
				if (capturedSampleCount != 1)
				{
					char errBuffer[MaxLen];
					sprintf(errBuffer,"16. Incorrect number of samples returned, aborting. Expected 1 captured=%d",capturedSampleCount);   //in uV      
					m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), errBuffer);
					setAbort();
					return keTR_ABORTED;
				}
				inst()->acquire(sig());

				for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
				{
					setBoardActive(it_vecCalInfo->BoardNr);

					results.clear();
					inst()->getCapturedDataBySite(sig(), it_vecCalInfo->BoardNr, results);

					dblMIZero 	= results[0];

					// calulate the MI_Os register
					it_vecCalInfo->dblMIOffset = 1.0 * dblMIZero / 3.0e-6;

					if( (it_vecCalInfo->dblMIOffset-((int)it_vecCalInfo->dblMIOffset)) >0.5)
					{
						it_vecCalInfo->dblMIOffset = (int)it_vecCalInfo->dblMIOffset+1.0;
					}
					else if( (it_vecCalInfo->dblMIOffset-((int)it_vecCalInfo->dblMIOffset)) < -0.5)
					{
						it_vecCalInfo->dblMIOffset = (int)it_vecCalInfo->dblMIOffset-1.0;
					}
					else
					{
						it_vecCalInfo->dblMIOffset = (int)it_vecCalInfo->dblMIOffset;
					}

					if(it_vecCalInfo->dblMIOffset > 15.0)
					{
						it_vecCalInfo->dblMIOffset= 15.0;
					}

					if(it_vecCalInfo->dblMIOffset < -15.0)
					{
						it_vecCalInfo->dblMIOffset= -15.0;
					}
				}
                }
                else
                {
                    dblMIZero=0.0;
			}

			inst()->turnOff(sig());

			for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
			{
				setBoardActive(it_vecCalInfo->BoardNr);

				// save calfactor
				WriteCmrrHexCalFactor(iChannel, eActualCurrentRange[RangeCounter], (signed int) it_vecCalInfo->dblCmrr, (signed int)it_vecCalInfo->dblMIOffset);

        	//SPR 142595 - disable STDF data collection for this value
        	DcvDlogControl::SetStdfEnable(false);

				// changed logging unit to INT
        	sprintf(szBuffer,"CMRR correction IR%d", RangeCounter);        
        	/*int ret =*/ ReportMsrmntResultOSI( 
                            getTestID(HDVI_TN_CAL_CMRR, 100000 + RangeCounter),
                            getCurrentTaskName(), 
					U_INT,
					-15, 	// low limit
					it_vecCalInfo->dblCmrr, 						// measured
					15, 	// high limit
					szBuffer);	// comments (optional parameters: units and scalefactor; see taskbase.h)


				//Re-enable STDF data collection
				DcvDlogControl::SetStdfEnable(true);

				// changed logging unit to INT
        	sprintf(szBuffer,"MI-OS correction IR%d", RangeCounter);   // (%guA)  ,dblMIZero*1e6    
        	/*ret =*/ ReportMsrmntResultOSI( 
                            getTestID(HDVI_TN_CAL_CMRR, 200000 + RangeCounter),
                            getCurrentTaskName(), 
					U_INT,
					-15, 	// low limit
					it_vecCalInfo->dblMIOffset, 						// measured
					15, 	// high limit
                            szBuffer);	// comments (optional parameters: units and scalefactor; see taskbase.h)
                
		// save calfactor        
		switch(eActualCurrentRange[RangeCounter])
		{
			case IR0:
						it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_CMRR_IR0,it_vecCalInfo->dblCmrr);
						it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_MI_OS_IR0_O,it_vecCalInfo->dblMIOffset);
				break;
			case IR1:
						it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_CMRR_IR1,it_vecCalInfo->dblCmrr);
						it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_MI_OS_IR1_O,it_vecCalInfo->dblMIOffset);
				break;
			case IR2:
						it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_CMRR_IR2,it_vecCalInfo->dblCmrr);
						it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_MI_OS_IR2_O,it_vecCalInfo->dblMIOffset);
				break;
			case IR3:
						it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_CMRR_IR3,it_vecCalInfo->dblCmrr);
						it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_MI_OS_IR3_O,it_vecCalInfo->dblMIOffset);
				break;
			case IR4:
						it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_CMRR_IR4,it_vecCalInfo->dblCmrr);
						it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_MI_OS_IR4_O,it_vecCalInfo->dblMIOffset);
				break;
			case IR5:
						it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_CMRR_IR5,it_vecCalInfo->dblCmrr);
						it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_MI_OS_IR5_O,it_vecCalInfo->dblMIOffset);
				break;
                        default:
                                break;
				}
		}
                // next step is to determine the MI offset when current is zero.
                // this is needed to write the MIOS register.
	}

	// reset channel
        inst()->disconnectCal(sig(),(calRelayOptions)CALRELAY_ALL);
	WRITE( REG_CAL_LOCAL, 0x0);	
        // reset channel
        inst()->reset(sig(),RESET_SETTINGS);
        inst()->reset(sig(),RESET_CONNECTIONS);
	}

	return iPassFail;    
}

struct MICALINFO
{
public:
	// store the boardnr so we dont have to loop the boardCount
	int BoardNr;

	//
	double ResistorValue;
	double dblMIOffset;
	double dblCmrr;
	csc::UINT32 HexMiCalFactor;
	csc::UINT32 HexMiCalFactorHi;

	// save values
	double MiGain_save;
	double MiOffset_save;
	double MiGainHi_save;
	double MiOffsetHi_save;

	// pointer for direct access to the cal dataset
	HDVICalDataset * CalDataSet;

	// logging
	double error_gain;
	double error_gainhi;
	double error_offset;
	double error_offsethi;
	int ActualLoop;

	// status
	bool MiWithinAccuracyLo;
	bool MiWithinAccuracyHi;

	// implement construtor and destructor to make sure pointers get initialized and released
	MICALINFO() { CalDataSet = NULL; };
	~MICALINFO() { CalDataSet = NULL; };
};

/**
  *	Does Mi calibration of selected channel (In FvMi Mode)
  *
  *
  *	\return	bool pass/fail flag
  */
int CSHDVIChannelCalibration::DoMiCalibration()
{
	bool iPassFail=keTR_PASSED;

	// values needed for calibration.
	double FiLow, MeasureLow;
	double FiHigh, MeasureHigh;

	double MiLow, MiHigh, MiZeroLo, MiZeroHi;
	double MiGain, MiOffset;
	double MiGainHi, MiOffsetHi;
	const double FVrange = 1.8;
	calLoadOptions Resistor_Connection;
	int ActualLoop;
	int ActualRetryLoop;
	char szBuf[MaxLen];
	bool bSwapAdcValues;

	bool withinAccuracy;

	const int iAvgCount = 16384;
	//const int AverageCnt = 14;
	const int MaxRetryLoops = 4;
	const double Cal_Accuracy=500e-6;
	const int MaxLoops = 16;
	const JupiterIRanges ActualCurrentRange[]={IR0,IR1,IR2,IR3,IR4,IR5};

	std::vector<double> results;
	csc::UINT32 capturedSampleCount;

	// create a vector with boardCount() number of entries
	vector<MICALINFO> vecCalInfo(boardCount());
	// iterator for optimized looping
	vector<MICALINFO>::iterator it_vecCalInfo;

	// init cal info
	int iBoard = 0;
	for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo, ++iBoard)
	{
		// init the calinfo structur
		it_vecCalInfo->BoardNr = iBoard;
		it_vecCalInfo->CalDataSet = ActualHDVICalDataset[iBoard];
	}

	//Clear already available samples
	inst()->getCapturedSampleCount(sig(), capturedSampleCount);
	if (capturedSampleCount > 0)
	{
		inst()->acquire(sig());
	}

	// iterate of the 3 smallest ranges in reverse order, starting with IR2
	for(int RangeCounter = 2; RangeCounter >= 0; --RangeCounter)
	{
		for(int iChannel = firstChannel(); iChannel <= lastChannel(); ++iChannel)
		{
			ActualRetryLoop = 0;

			withinAccuracy = false;

			for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
			{
				setBoardActive(it_vecCalInfo->BoardNr);

				// reset the status
				it_vecCalInfo->MiWithinAccuracyLo = false;
				it_vecCalInfo->MiWithinAccuracyHi = false;

				it_vecCalInfo->ActualLoop = 0;
			}

			while((ActualRetryLoop < MaxRetryLoops) && !withinAccuracy)
			{
				// configure hdvi
				setChannel(iChannel);	// select channel

				// set boolean to swap values if neccessary.
				if(!HWREV_3_OR_NEWER && (iChannel & 1)==0)
				{
					bSwapAdcValues = true;
				}
				else
				{
					bSwapAdcValues = false;
				}

				// reset channel
				inst()->reset(sig(),RESET_SETTINGS);
				inst()->reset(sig(),RESET_CONNECTIONS);
				PhxUtils::DmdBus_waitMilliSecDly(slot(), 50);

				// set channel to vis mode
				inst()->setGroupMode(sig(),HDVI_VIS);

				// set to VFIM mode,
				inst()->setForceMode(sig(),VFIM);

				// set DAC cal correction off
				inst()->setAccuracyMode(sig(),HDVI_ACCURACY_HIGH);

				// set the sample average count
				inst()->setSampleAverageCount(sig(), iAvgCount);

				// set Measure Current range.
				inst()->setILimitHi(sig(),JupiterIHi[ActualCurrentRange[RangeCounter]],JupiterIHi[ActualCurrentRange[RangeCounter]]);
				inst()->setILimitLo(sig(),-JupiterIHi[ActualCurrentRange[RangeCounter]],JupiterIHi[ActualCurrentRange[RangeCounter]]);

				for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
				{
					setBoardActive(it_vecCalInfo->BoardNr);

					switch(ActualCurrentRange[RangeCounter])
					{
						case IR0:
							Resistor_Connection = CALLOAD_62k_Ohm;
							it_vecCalInfo->CalDataSet->GetCalValue(0,HDVI_CF_RES_64K, it_vecCalInfo->ResistorValue);
							it_vecCalInfo->CalDataSet->GetCalValue(iChannel,HDVI_CF_CMRR_IR0, it_vecCalInfo->dblCmrr);
							it_vecCalInfo->CalDataSet->GetCalValue(iChannel,HDVI_CF_MI_OS_IR0_O, it_vecCalInfo->dblMIOffset);
							break;
						case IR1:
							Resistor_Connection = CALLOAD_7k5_Ohm;
							it_vecCalInfo->CalDataSet->GetCalValue(0,HDVI_CF_RES_8K, it_vecCalInfo->ResistorValue);
							it_vecCalInfo->CalDataSet->GetCalValue(iChannel,HDVI_CF_CMRR_IR1, it_vecCalInfo->dblCmrr);
							it_vecCalInfo->CalDataSet->GetCalValue(iChannel,HDVI_CF_MI_OS_IR1_O, it_vecCalInfo->dblMIOffset);
							break;
						case IR2:
							Resistor_Connection = CALLOAD_1k_Ohm;
							it_vecCalInfo->CalDataSet->GetCalValue(0,HDVI_CF_RES_1K, it_vecCalInfo->ResistorValue);
							it_vecCalInfo->CalDataSet->GetCalValue(iChannel,HDVI_CF_CMRR_IR2, it_vecCalInfo->dblCmrr);
							it_vecCalInfo->CalDataSet->GetCalValue(iChannel,HDVI_CF_MI_OS_IR2_O, it_vecCalInfo->dblMIOffset);
							break;
						default:
							Resistor_Connection = CALLOAD_NONE;
							it_vecCalInfo->ResistorValue = 1e100;
							break;
					}

					if(0.1 > it_vecCalInfo->ResistorValue)
					{
						m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "Incorrect resistor value read back from the caldataset, value is near 0 Ohm. Aborting!");
						setAbort();
						return keTR_ABORTED;
					}

					// set initial gain and offset values
					if(!it_vecCalInfo->MiWithinAccuracyLo && !it_vecCalInfo->MiWithinAccuracyHi)
					{
						it_vecCalInfo->MiGain_save = 1.0;
						it_vecCalInfo->MiOffset_save = 0.0;
						it_vecCalInfo->MiGainHi_save = 1.0;
						it_vecCalInfo->MiOffsetHi_save = 0.0;
					}
				}

				// connect calbus to hdvi
				inst()->connectCalLoad(sig(),(calLoadOptions)(Resistor_Connection|CALLOAD_AD_Hi|CALLOAD_VIHiS|CALLOAD_VIHiF));

				waitForHdviReady();
				// set right connection into jupiter
				WRITE(REG_FORCE_SENSE_CONN, 0xC003); // con EF_FB and set dgs.
				WRITE(REG_FEEDBACK_CONTROL,0xF85);	// set monitor feedback to ext sense set semon to MI and set monref to 1 (=meas to ground)

				WRITE(REG_MEAS_UNIT,0xE0);  // close Cmin only

				PhxUtils::DmdBus_waitMilliSecDly(slot(), 5);
				waitForHdviReady(); // Important to wait here. Sometimes the resistor is not connected!

				FiLow = (0.2 * JupiterIHi[ActualCurrentRange[RangeCounter]] * 2.0) - JupiterIHi[ActualCurrentRange[RangeCounter]]; // 20%
				FiHigh = (0.8 * JupiterIHi[ActualCurrentRange[RangeCounter]] * 2.0) - JupiterIHi[ActualCurrentRange[RangeCounter]]; // 80%

				ActualLoop = 0; // reset actual loop counter
				while ((ActualLoop < MaxLoops) && !withinAccuracy)
				{
					withinAccuracy = true;

					// calculate and set gain and offset corrections
					for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
					{
						setBoardActive(it_vecCalInfo->BoardNr);
						it_vecCalInfo->HexMiCalFactor 		= ulCalculateMiCalFactor(
																it_vecCalInfo->MiGain_save,
																it_vecCalInfo->MiOffset_save,
																JupiterIHi[ActualCurrentRange[RangeCounter]]);
						it_vecCalInfo->HexMiCalFactorHi 	= ulCalculateMiCalFactor(
																it_vecCalInfo->MiGainHi_save,
																it_vecCalInfo->MiOffsetHi_save,
																JupiterIHi[ActualCurrentRange[RangeCounter]]);
						WriteCmrrHexCalFactor(iChannel, ActualCurrentRange[RangeCounter], (signed int) it_vecCalInfo->dblCmrr, (signed int)it_vecCalInfo->dblMIOffset);
						WriteMiHexCalFactor(iChannel, ActualCurrentRange[RangeCounter],it_vecCalInfo->HexMiCalFactor,it_vecCalInfo->HexMiCalFactor);
					}

					//*************************************************************************************************************************************************
					//Measure the Zereo Points
					//*************************************************************************************************************************************************
					// do internal MI measurement again
					inst()->disconnectCalLoad(sig(),(calLoadOptions)(Resistor_Connection));
					inst()->turnOn(sig());

					inst()->setVForce(sig(),FVrange, 0.0);	//Force 0V
					PhxUtils::DmdBus_waitMilliSecDly(slot(), 5);
					waitForHdviReady();

					inst()->startMeasure(sig()); // MiZeroLo

					for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
					{
						setBoardActive(it_vecCalInfo->BoardNr);
						WriteMiHexCalFactor(iChannel, ActualCurrentRange[RangeCounter],it_vecCalInfo->HexMiCalFactorHi,it_vecCalInfo->HexMiCalFactorHi);
					}
					waitForHdviReady();

					inst()->startMeasure(sig()); // MiZeroHi
					inst()->turnOff(sig());

					//*************************************************************************************************************************************************
					//Measure the 80% Point
					//*************************************************************************************************************************************************
					// finally reconnect including resistance.
					inst()->connectCalLoad(sig(),(calLoadOptions)(Resistor_Connection|CALLOAD_AD_Hi|CALLOAD_VIHiS|CALLOAD_VIHiF));
					PhxUtils::DmdBus_waitMilliSecDly(slot(), 100);		//100ms for Cool down

					// set gain and offset corrections into fpga
					for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
					{
						setBoardActive(it_vecCalInfo->BoardNr);
						WriteMiHexCalFactor(iChannel, ActualCurrentRange[RangeCounter],it_vecCalInfo->HexMiCalFactor,it_vecCalInfo->HexMiCalFactorHi);
					}
					inst()->turnOn(sig());
					waitForHdviReady();

					// set 80% current (done with FV)
					for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
					{
						setBoardActive(it_vecCalInfo->BoardNr);
						inst()->setVForce(sig(),FVrange, FiHigh * it_vecCalInfo->ResistorValue);
					}
					waitForHdviReady();

					WRITE(REG_SLEW_RATE,0x07E0);	// set slew rate to 'fastest'
					WRITE(REG_MEAS_UNIT,0xE0);  // disconnect CapA and CapB and connect Cmin
					waitForHdviReady();
					PhxUtils::DmdBus_waitMilliSecDly(slot(), 5);
					// do internal MI measurement
					inst()->startMeasure(sig()); // MiHigh
					waitForHdviReady();

					// do measurement on calbus
					startMeasure_Calbus(sig()); //MeasureHigh
					waitForHdviReady();

					//*************************************************************************************************************************************************
					//Measure the 20% Point
					//*************************************************************************************************************************************************
					// set 20% current
					for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
					{
						setBoardActive(it_vecCalInfo->BoardNr);
						inst()->setVForce(sig(),FVrange, FiLow * it_vecCalInfo->ResistorValue);
					}

					WRITE(REG_SLEW_RATE,0x07E0);	// set slew rate to 'fastest'
					WRITE(REG_MEAS_UNIT,0xE0);  	// connect C-min

					// set gain and offset corrections into fpga
					for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
					{
						setBoardActive(it_vecCalInfo->BoardNr);
						WriteMiHexCalFactor(iChannel, ActualCurrentRange[RangeCounter],it_vecCalInfo->HexMiCalFactor,it_vecCalInfo->HexMiCalFactorHi);
					}
					waitForHdviReady();
					PhxUtils::DmdBus_waitMilliSecDly(slot(), 5);

					// do internal MI measurement
					inst()->startMeasure(sig()); // MiLow
					waitForHdviReady();

					// do measurement on calbus
					startMeasure_Calbus(sig()); // MeasureLow
					waitForHdviReady();

					inst()->turnOff(sig());

					// get the measured data from the hardware
					inst()->getCapturedSampleCount(sig(), capturedSampleCount);
					inst()->acquire(sig());

					if (capturedSampleCount != 6)
					{
						char errBuffer[MaxLen];
						sprintf(errBuffer,"DoMiCalibration. 17. Incorrect number of samples returned, aborting. Expected 6 captured=%d",capturedSampleCount);   //in uV      
						m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), errBuffer);
						setAbort();
						return keTR_ABORTED;
					}

					for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
					{
						setBoardActive(it_vecCalInfo->BoardNr);

						// continue with the next board if this board is done
						if (it_vecCalInfo->MiWithinAccuracyLo && it_vecCalInfo->MiWithinAccuracyHi)
						{
							continue;
						}

						results.clear();
						inst()->getCapturedDataBySite(sig(), it_vecCalInfo->BoardNr, results);

						MiZeroLo = results[0];
						MiZeroHi = results[1];
						MiHigh = results[2];
						MeasureHigh = results[3];
						MiLow = results[4];
						MeasureLow = results[5];


						// MeasureHigh and MeasureLow need are returned by the driver as MI measurements, but they are MV measurements
						// in order to get the right result, these values first need to be divided by the current range to get the measured voltage back.
						// After this the measured voltage can be divided with the resistor value to get the actual MI value on the calbus
						MeasureHigh = ((MeasureHigh / JupiterIHi[ActualCurrentRange[RangeCounter]]) / it_vecCalInfo->ResistorValue);
						MeasureLow = ((MeasureLow / JupiterIHi[ActualCurrentRange[RangeCounter]]) / it_vecCalInfo->ResistorValue);

						//*************************************************************************************************************************************************
						// Calculate MI gain and offset
						//*************************************************************************************************************************************************
						if (!it_vecCalInfo->MiWithinAccuracyHi)
						{
							if (MiHigh != MiZeroHi)
							{
								MiGainHi =  (MeasureHigh - 0.0) / (MiHigh - MiZeroHi);
							}
							else
							{
								MiGainHi = 1.0; // unwanted situation
							}
							MiOffsetHi = -MiZeroHi;
						}
						if (!it_vecCalInfo->MiWithinAccuracyLo)
						{
							if (MiZeroLo != MiLow)
							{
								MiGain =  (0.0 - MeasureLow) / (MiZeroLo - MiLow);
							}
							else
							{
								MiGain = 1.0; // unwanted situation
							}
							MiOffset = -MiZeroLo;
						}

						// save for logging
						it_vecCalInfo->error_gain = (MiGain - 1.0) * 1e6;
						it_vecCalInfo->error_gainhi = (MiGainHi - 1.0) * 1e6;
						it_vecCalInfo->error_offset = MiOffset;
						it_vecCalInfo->error_offsethi = MiOffsetHi;

						//*************************************************************************************************************************************************
						// Check the limits
						//*************************************************************************************************************************************************
						if(ActualLoop >= 1)
						{
							// MI check
							it_vecCalInfo->MiWithinAccuracyLo = true;
							it_vecCalInfo->MiWithinAccuracyHi = true;
							if ((fabs(1.0-MiGain) >= Cal_Accuracy) || (fabs(MiOffset) >= (Cal_Accuracy * JupiterIHi[ActualCurrentRange[RangeCounter]])))
							{
								it_vecCalInfo->MiWithinAccuracyLo = false;
							}
							if ((fabs(1.0-MiGainHi) >= Cal_Accuracy) || (fabs(MiOffsetHi) >= (Cal_Accuracy * JupiterIHi[ActualCurrentRange[RangeCounter]])))
							{
								it_vecCalInfo->MiWithinAccuracyHi = false;
							}
						}
						else
						{
							it_vecCalInfo->MiWithinAccuracyLo = false;
							it_vecCalInfo->MiWithinAccuracyHi = false;
						}

						//*************************************************************************************************************************************************
						//Only Correct the Offset/Gain when not within Accuracy (High Side)
						//*************************************************************************************************************************************************
						if (!it_vecCalInfo->MiWithinAccuracyHi)
						{
							if(HWREV_3_OR_NEWER)
							{
								MiOffsetHi = MiOffsetHi / 4.0;
							}

							// add values to saved values
							it_vecCalInfo->MiGainHi_save = it_vecCalInfo->MiGainHi_save * MiGainHi;

							if(bSwapAdcValues == true)
							{
								it_vecCalInfo->MiOffsetHi_save = it_vecCalInfo->MiOffsetHi_save - MiOffsetHi;
							}
							else
							{
								it_vecCalInfo->MiOffsetHi_save = it_vecCalInfo->MiOffsetHi_save + MiOffsetHi;
							}
						}
						else
						{
							// save calfactor
							switch(ActualCurrentRange[RangeCounter])
							{
								case IR0:
										it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_MI_IR0_O_HI,it_vecCalInfo->MiOffsetHi_save);
										it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_MI_IR0_G_HI,it_vecCalInfo->MiGainHi_save);
										break;
								case IR1:
										it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_MI_IR1_O_HI,it_vecCalInfo->MiOffsetHi_save);
										it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_MI_IR1_G_HI,it_vecCalInfo->MiGainHi_save);
										break;
								case IR2:
										it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_MI_IR2_O_HI,it_vecCalInfo->MiOffsetHi_save);
										it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_MI_IR2_G_HI,it_vecCalInfo->MiGainHi_save);
										break;
								case IR3:
										it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_MI_IR3_O_HI,it_vecCalInfo->MiOffsetHi_save);
										it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_MI_IR3_G_HI,it_vecCalInfo->MiGainHi_save);
										break;
								case IR4:
										it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_MI_IR4_O_HI,it_vecCalInfo->MiOffsetHi_save);
										it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_MI_IR4_G_HI,it_vecCalInfo->MiGainHi_save);
										break;
								case IR5:
										it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_MI_IR5_O_HI,it_vecCalInfo->MiOffsetHi_save);
										it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_MI_IR5_G_HI,it_vecCalInfo->MiGainHi_save);
										break;
							}
						}

						//*************************************************************************************************************************************************
						//Only Correct the Offset/Gain when not within Accuracy (Low Side)
						//*************************************************************************************************************************************************
						if (!it_vecCalInfo->MiWithinAccuracyLo)
						{
							if(HWREV_3_OR_NEWER)
							{
								MiOffset = MiOffset / 4.0;
							}

							// add values to saved values
							it_vecCalInfo->MiGain_save = it_vecCalInfo->MiGain_save * MiGain;

							if(bSwapAdcValues)
							{
								it_vecCalInfo->MiOffset_save = it_vecCalInfo->MiOffset_save - MiOffset;
							}
							else
							{
								it_vecCalInfo->MiOffset_save = it_vecCalInfo->MiOffset_save + MiOffset;
							}
						}
						else
						{
							// save calfactor
							switch(ActualCurrentRange[RangeCounter])
							{
								case IR0:
									it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_MI_IR0_O,it_vecCalInfo->MiOffset_save);
									it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_MI_IR0_G,it_vecCalInfo->MiGain_save);
									break;
								case IR1:
									it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_MI_IR1_O,it_vecCalInfo->MiOffset_save);
									it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_MI_IR1_G,it_vecCalInfo->MiGain_save);
									break;
								case IR2:
									it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_MI_IR2_O,it_vecCalInfo->MiOffset_save);
									it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_MI_IR2_G,it_vecCalInfo->MiGain_save);
									break;
								case IR3:
									it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_MI_IR3_O,it_vecCalInfo->MiOffset_save);
									it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_MI_IR3_G,it_vecCalInfo->MiGain_save);
									break;
								case IR4:
									it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_MI_IR4_O,it_vecCalInfo->MiOffset_save);
									it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_MI_IR4_G,it_vecCalInfo->MiGain_save);
									break;
								case IR5:
									it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_MI_IR5_O,it_vecCalInfo->MiOffset_save);
									it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_MI_IR5_G,it_vecCalInfo->MiGain_save);
									break;
							}
						}

						if (!it_vecCalInfo->MiWithinAccuracyLo || !it_vecCalInfo->MiWithinAccuracyHi)
						{
							it_vecCalInfo->ActualLoop++;
							withinAccuracy = false;
						}
					}

					ActualLoop++;
				}
				ActualRetryLoop++; // retry complete MI calibration.
			}

			for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
			{
				setBoardActive(it_vecCalInfo->BoardNr);

				//SPR 142595 - disable STDF data collection for these values
				DcvDlogControl::SetStdfEnable(false);

				sprintf(szBuf," MI IR%d gain Lo error in ppm", ActualCurrentRange[RangeCounter]);
				int ret = ReportMsrmntResultOSI(
							getTestID(HDVI_TN_CAL_IM, 100000 + ActualCurrentRange[RangeCounter]),
							getCurrentTaskName(),
							U_NULL,
							-Cal_Accuracy*1e6,				// low limit
							it_vecCalInfo->error_gain, 		// measured
							Cal_Accuracy*1e6, 				// high limit
							szBuf);							// comments (optional parameters: units and scalefactor; see taskbase.h)

				if(ret == keTR_FAILED)
				{
					iPassFail = setCalFail(board());
				}
			
				sprintf(szBuf," MI IR%d gain Hi error in ppm", ActualCurrentRange[RangeCounter]);
				ret = ReportMsrmntResultOSI(
							getTestID(HDVI_TN_CAL_IM, 110000 + ActualCurrentRange[RangeCounter]),
							getCurrentTaskName(),
							U_NULL,
							-Cal_Accuracy*1e6, 				// low limit
							it_vecCalInfo->error_gainhi,	// measured
							Cal_Accuracy*1e6, 				// high limit
							szBuf);							// comments (optional parameters: units and scalefactor; see taskbase.h)

				if(ret == keTR_FAILED)
				{
					iPassFail = setCalFail(board());
				}
				
				//Re-enable STDF data collection
				DcvDlogControl::SetStdfEnable(true);

				// note for both lo and hi ogffset errors the limits are set *3 to allow for a decent cp/cpk value.
				// both values are logged again when the channel fails to calibrate with the appropiate limits
				sprintf(szBuf," MI IR%d offset Lo error", ActualCurrentRange[RangeCounter]);
				ret = ReportMsrmntResultOSI(
							getTestID(HDVI_TN_CAL_IM, 120000 + ActualCurrentRange[RangeCounter]),
							getCurrentTaskName(),
							U_A,
							-(Cal_Accuracy * JupiterIHi[ActualCurrentRange[RangeCounter]] * 3), 	// low limit
							it_vecCalInfo->error_offset, 											// measured
							(Cal_Accuracy * JupiterIHi[ActualCurrentRange[RangeCounter]] * 3),		// high limit
							szBuf);																	// comments (optional parameters: units and scalefactor; see taskbase.h)

				if(ret == keTR_FAILED)
				{
					iPassFail = setCalFail(board());
				}

				// added offset hi to the logging				
				sprintf(szBuf," MI IR%d offset Hi error", ActualCurrentRange[RangeCounter]);
				ret = ReportMsrmntResultOSI(
							getTestID(HDVI_TN_CAL_IM, 121000 + ActualCurrentRange[RangeCounter]),
							getCurrentTaskName(),
							U_A,
							-(Cal_Accuracy * JupiterIHi[ActualCurrentRange[RangeCounter]] * 3), 	// low limit
							it_vecCalInfo->error_offsethi, 											// measured
							(Cal_Accuracy * JupiterIHi[ActualCurrentRange[RangeCounter]] * 3),		// high limit
							szBuf);																	// comments (optional parameters: units and scalefactor; see taskbase.h)

				if(ret == keTR_FAILED)
				{
					iPassFail = setCalFail(board());
				}
				
				sprintf(szBuf," MI IR%d gain Lo", ActualCurrentRange[RangeCounter]);
				ret = ReportMsrmntResultOSI(
							getTestID(HDVI_TN_CAL_IM, 130000 + ActualCurrentRange[RangeCounter]),
							getCurrentTaskName(),
							U_NULL,
							0.0, 								// low limit
							it_vecCalInfo->MiGain_save, 		// measured
							2.0, 								// high limit
							szBuf);								// comments (optional parameters: units and scalefactor; see taskbase.h)

				if(ret == keTR_FAILED)
				{
					iPassFail = setCalFail(board());
				}
				
				sprintf(szBuf," MI IR%d gain Hi", ActualCurrentRange[RangeCounter]);
				ret = ReportMsrmntResultOSI(
							getTestID(HDVI_TN_CAL_IM, 140000 + ActualCurrentRange[RangeCounter]),
							getCurrentTaskName(),
							U_NULL,
							0.0, 								// low limit
							it_vecCalInfo->MiGainHi_save, 		// measured
							2.0, 								// high limit
							szBuf);								// comments (optional parameters: units and scalefactor; see taskbase.h)

				if(ret == keTR_FAILED)
				{
					iPassFail = setCalFail(board());
				}
				
				sprintf(szBuf," MI IR%d offset", ActualCurrentRange[RangeCounter]);  //in mA
				ret = ReportMsrmntResultOSI(
							getTestID(HDVI_TN_CAL_IM, 150000 + ActualCurrentRange[RangeCounter]),
							getCurrentTaskName(),
							U_A,
							//SPR 1334557 - Removed muliplier
							-(0.25 * JupiterIHi[ActualCurrentRange[RangeCounter]]), 	// low limit
							it_vecCalInfo->MiOffset_save, 								// measured
							(0.25 * JupiterIHi[ActualCurrentRange[RangeCounter]]), 		// high limit
							szBuf);														// comments (optional parameters: units and scalefactor; see taskbase.h)

				if(ret == keTR_FAILED)
				{
					iPassFail = setCalFail(board());
				}
				
				sprintf(szBuf," MI IR%d Iterration Needed", ActualCurrentRange[RangeCounter]);
				ret = ReportMsrmntResultOSI(
							getTestID(HDVI_TN_CAL_IM, 160000 + ActualCurrentRange[RangeCounter]),
							getCurrentTaskName(),
							U_INT,  					//SPR 142595 - Change type to INT
							0.0, 						// low limit
							it_vecCalInfo->ActualLoop, 	// measured
							+15.0, 						// high limit
							szBuf);						// comments (optional parameters: units and scalefactor; see taskbase.h)

				if(ret == keTR_FAILED)
				{
					iPassFail = setCalFail(board());
				}
				
				// write to module memory
				it_vecCalInfo->HexMiCalFactor 		= ulCalculateMiCalFactor(
														it_vecCalInfo->MiGain_save,
														it_vecCalInfo->MiOffset_save,
														JupiterIHi[ActualCurrentRange[RangeCounter]]);
				it_vecCalInfo->HexMiCalFactorHi 	= ulCalculateMiCalFactor(
														it_vecCalInfo->MiGainHi_save,
														it_vecCalInfo->MiOffsetHi_save,
														JupiterIHi[ActualCurrentRange[RangeCounter]]);
				WriteMiHexCalFactor(iChannel, ActualCurrentRange[RangeCounter],it_vecCalInfo->HexMiCalFactor,it_vecCalInfo->HexMiCalFactorHi);

				if(!it_vecCalInfo->MiWithinAccuracyLo || !it_vecCalInfo->MiWithinAccuracyHi)
				{
					sprintf(szBuf," MI IR%d offset Lo error (Fail limits)", ActualCurrentRange[RangeCounter]);
					ret = ReportMsrmntResultOSI(
								getTestID(HDVI_TN_CAL_IM, 161000 + ActualCurrentRange[RangeCounter]),
								getCurrentTaskName(),
								U_A,
								-(Cal_Accuracy * JupiterIHi[ActualCurrentRange[RangeCounter]]), 	// low limit
								it_vecCalInfo->error_offset, 											// measured
								(Cal_Accuracy * JupiterIHi[ActualCurrentRange[RangeCounter]]),		// high limit
								szBuf);																	// comments (optional parameters: units and scalefactor; see taskbase.h)
								
					sprintf(szBuf," MI IR%d offset Hi error (Fail limits)", ActualCurrentRange[RangeCounter]);
					ret = ReportMsrmntResultOSI(
								getTestID(HDVI_TN_CAL_IM, 161100 + ActualCurrentRange[RangeCounter]),
								getCurrentTaskName(),
								U_A,
								-(Cal_Accuracy * JupiterIHi[ActualCurrentRange[RangeCounter]]), 	// low limit
								it_vecCalInfo->error_offsethi, 											// measured
								(Cal_Accuracy * JupiterIHi[ActualCurrentRange[RangeCounter]]),		// high limit
								szBuf);																	// comments (optional parameters: units and scalefactor; see taskbase.h)
								
					// error message, because the pmu is not calibrated.
					sprintf(szBuf, "MI Ch %d IR%d not within accuracy." ,iChannel, RangeCounter);
					m_dlog->DLogFailMessage(slot(), iChannel, getTestID(HDVI_TN_CAL_IM, 162000 + ActualCurrentRange[RangeCounter]), getCurrentTaskName(), szBuf);
				}
			}

			// reset connections
			waitForHdviReady();
			// reset right connection into jupiter
			WRITE(REG_FORCE_SENSE_CONN, 0x8002); // reset con EF_FB and set dgs.
			inst()->disconnectCalLoad(sig(),(calLoadOptions)(Resistor_Connection|CALLOAD_AD_Hi|CALLOAD_VIHiS|CALLOAD_VIHiF));
			// reset channel
			inst()->reset(sig(),RESET_SETTINGS);
			inst()->reset(sig(),RESET_CONNECTIONS);
		}
	}

	return iPassFail;
}

struct FIMICALINFO
{
public:
	// store the boardnr so we dont have to loop the boardCount
	int BoardNr;

	//
	double ResistorValue;

	csc::UINT32 HexFiCalFactor;
	csc::UINT32 HexFiCalFactorHi;
	csc::UINT32 HexMiCalFactor;
	csc::UINT32 HexMiCalFactorHi;
        csc::UINT32 ulHexJupiterTemperature;

	double FiGain_save;
	double FiOffset_save;

	double MiGain_save;
	double MiOffset_save;

	double FiGainHi_save;
	double FiOffsetHi_save;
	double MiGainHi_save;
	double MiOffsetHi_save;

	// pointer for direct access to the cal dataset
	HDVICalDataset * CalDataSet;

	// logging
	double error_fi_gain;
	double error_fi_gainhi;
	double error_fi_offset;
	double error_mi_gain;
	double error_mi_gainhi;
	double error_mi_offset;

	// status
	bool FiWithinAccuracy;
	bool MiWithinAccuracy;

	// implement construtor and destructor to make sure pointers get initialized and released
	FIMICALINFO() { CalDataSet = NULL; };
	~FIMICALINFO() { CalDataSet = NULL; };
};

/**
  *	Does FiMi calibration of selected channel.
  *
  *	\return	bool pass/fail flag
  */
int CSHDVIChannelCalibration::DoFiMiCalibration()
{
	bool iPassFail=keTR_PASSED;

	// values needed for calibration.
	double FiLow, MeasureLow;
	double FiHigh, MeasureHigh;
	// gain and offset values.
	double FiGain, FiOffset;

	double MiLow, MiHigh;

	double MiZeroLo, MiZeroHi, MeasureZero;
	double MiGain, MiOffset;
	double MiGainHi, MiOffsetHi;
	double FiGainHi, FiOffsetHi;
	calLoadOptions Resistor_Connection;

	bool withinAccuracy;
	int ActualLoop;
	static int MaxLoops = 4;

	const int iAvgCount = 1024;

	JupiterIRanges ActualCurrentRange[]={IR0,IR1,IR2,IR3,IR4,IR5};
	int RangeCounter;

	char szBuf[MaxLen];
	bool bSwapAdcValues;
	csc::UINT32 ulMultiplier;

	std::vector<double> results;
	csc::UINT32 capturedSampleCount;

	// create a vector with boardCount() number of entries
	vector<FIMICALINFO> vecCalInfo(boardCount());
	// iterator for optimized looping
	vector<FIMICALINFO>::iterator it_vecCalInfo;

	// init cal info
	int iBoard = 0;
	for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo, ++iBoard)
	{
		// init the calinfo structur
		it_vecCalInfo->BoardNr = iBoard;
		it_vecCalInfo->CalDataSet = ActualHDVICalDataset[iBoard];
	}

	//Clear already available samples
	inst()->getCapturedSampleCount(sig(), capturedSampleCount);
	if (capturedSampleCount > 0)
	{
		inst()->acquire(sig());
	}

	if(m_UseAgilent && m_meter)
	{
		// configure calibration meter.
		m_meter->confVoltRng(A3458A_defaultVolt, 1);
	}

	for(int iChannel = firstChannel(); iChannel <= lastChannel(); ++iChannel)
	{
		// configure hdvi
		setChannel(iChannel);	// select channel

		// set boolean to swap values if neccessary.
		if(!HWREV_3_OR_NEWER && (iChannel & 1)==0)
		{
			bSwapAdcValues = true;
		}
		else
		{
			bSwapAdcValues = false;
		}

		// reset channel
		inst()->reset(sig(),RESET_SETTINGS);
		inst()->reset(sig(),RESET_CONNECTIONS);
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 50);

		// connect calbus to hdvi
		if(m_UseAgilent && m_meter)
		{
			inst()->connectCal(sig(),(calRelayOptions)(CALRELAY_FORCE | CALRELAY_GUARD));  // close K1J and K3J
			inst()->connectCalLoad(sig(),(calLoadOptions)(CALLOAD_VIHiF));
		}
		else
		{
			//inst()->connectCalLoad(sig(),(calLoadOptions)(CALLOAD_VIHiS|CALLOAD_VIHiF|CALLOAD_AD_Hi|CALLOAD_CAP_1nF));
			inst()->connectCalLoad(sig(),(calLoadOptions)(CALLOAD_VIHiS|CALLOAD_VIHiF|CALLOAD_AD_Hi|CALLOAD_CAP_1nF));
		}

		// set channel to vis mode
		inst()->setGroupMode(sig(),HDVI_VIS);

		// set the vrange before switching to IFIM mode
		inst()->setVLimitHi(sig(),3.6,3.6);
        inst()->setVLimitLo(sig(),-3.6,3.6);

        // set to VFVM mode,
        inst()->setForceMode(sig(),IFIM);

		// set the sample average count
		inst()->setSampleAverageCount(sig(), iAvgCount);

	waitForHdviReady();
        // set right connection into jupiter
        WRITE(REG_FORCE_SENSE_CONN, 0xC003); // con EF_FB and reset dgs.
		WRITE(REG_FEEDBACK_CONTROL,0x380);	// do not set monitor feedback to ext sense. ->not needed when current is done.
        
		// for each range:
		for(RangeCounter=3 ; RangeCounter<=5;RangeCounter++)
		{
			// set calibration values. These values are based on the 20% and 80% values of each range.
			// only the highest range is done on 30% and 90% (due to the lower power limits)
			for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
			{
				setBoardActive(it_vecCalInfo->BoardNr);
				switch(ActualCurrentRange[RangeCounter])
				{
					case IR3:
						Resistor_Connection = CALLOAD_1k_Ohm;
						it_vecCalInfo->CalDataSet->GetCalValue(0,HDVI_CF_RES_1K, it_vecCalInfo->ResistorValue);
						ulMultiplier = 0;
						break;
					case IR4:
						Resistor_Connection = CALLOAD_6E8_Ohm;
						it_vecCalInfo->CalDataSet->GetCalValue(0,HDVI_CF_RES_15E625, it_vecCalInfo->ResistorValue);
						ulMultiplier = 3;
						break;
					case IR5:
						Resistor_Connection = CALLOAD_4_Ohm;
						it_vecCalInfo->CalDataSet->GetCalValue(0,HDVI_CF_RES_10E, it_vecCalInfo->ResistorValue);
						ulMultiplier = 3;
						break;
					default:
						Resistor_Connection = CALLOAD_NONE;
						it_vecCalInfo->ResistorValue = 1e100;
						break;
				}

				if(0.1 > it_vecCalInfo->ResistorValue)
				{
					m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "Incorrect resistor value read back from the caldataset, value is near 0 Ohm. Aborting!");
					setAbort();
					return keTR_ABORTED;
				}
			}

			// connect calbus to hdvi
			inst()->connectCalLoad(sig(),Resistor_Connection);
           
                PhxUtils::DmdBus_waitMilliSecDly(slot(), 100);
                waitForHdviReady(); // Important to wait here. Sometimes the resistor is not connected!
                           
		FiLow = 0.1 * (JupiterIHi[ActualCurrentRange[RangeCounter]] * 2.0) - JupiterIHi[ActualCurrentRange[RangeCounter]]; // 10%
		FiHigh = 0.9 * (JupiterIHi[ActualCurrentRange[RangeCounter]] * 2.0) - JupiterIHi[ActualCurrentRange[RangeCounter]]; // 90%		
                
		// set initial gain and offset values
			for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
			{
				setBoardActive(it_vecCalInfo->BoardNr);

				it_vecCalInfo->FiGain_save = 1.0;
				it_vecCalInfo->FiOffset_save = 0.0;
				it_vecCalInfo->FiGainHi_save = 1.0;
				it_vecCalInfo->FiOffsetHi_save = 0.0;

				it_vecCalInfo->MiGain_save = 1.0;
				it_vecCalInfo->MiOffset_save = 0.0;
				it_vecCalInfo->MiGainHi_save = 1.0;
				it_vecCalInfo->MiOffsetHi_save = 0.0;

				// reset accuracy flag
				it_vecCalInfo->MiWithinAccuracy = false;
				it_vecCalInfo->FiWithinAccuracy = false;
			}

			ActualLoop = 0; // reset actual loop counter

			withinAccuracy = false;
			while ((ActualLoop < MaxLoops) && !withinAccuracy)
			{
				withinAccuracy = true;

				// calculate and set gain and offset corrections into neptune
				for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
				{
					setBoardActive(it_vecCalInfo->BoardNr);

					it_vecCalInfo->HexFiCalFactor 		= ulCalculateFiCalFactor(
															it_vecCalInfo->CalDataSet,
															iChannel,
															it_vecCalInfo->FiGain_save,
															it_vecCalInfo->FiOffset_save,
															JupiterIHi[ActualCurrentRange[RangeCounter]]);
					it_vecCalInfo->HexFiCalFactorHi 	= ulCalculateFiCalFactor(
															it_vecCalInfo->CalDataSet,
															iChannel,
															it_vecCalInfo->FiGainHi_save,
															it_vecCalInfo->FiOffsetHi_save,
															JupiterIHi[ActualCurrentRange[RangeCounter]]);

					WriteFiHexCalFactor(iChannel, ActualCurrentRange[RangeCounter], it_vecCalInfo->HexFiCalFactor, it_vecCalInfo->HexFiCalFactorHi);

					it_vecCalInfo->HexMiCalFactor 		= ulCalculateMiCalFactor(
															it_vecCalInfo->MiGain_save,
															it_vecCalInfo->MiOffset_save,
															JupiterIHi[ActualCurrentRange[RangeCounter]]);
					it_vecCalInfo->HexMiCalFactorHi 	= ulCalculateMiCalFactor(
															it_vecCalInfo->MiGainHi_save,
															it_vecCalInfo->MiOffsetHi_save,
															JupiterIHi[ActualCurrentRange[RangeCounter]]);

					WriteMiHexCalFactor(iChannel, ActualCurrentRange[RangeCounter], it_vecCalInfo->HexMiCalFactor, it_vecCalInfo->HexMiCalFactorHi);
				}

                        // set 50% current
			inst()->setIForce(sig(),JupiterIHi[ActualCurrentRange[RangeCounter]],0.0);
                                                
			waitForHdviReady();
						                        
                        WRITE(REG_SLEW_RATE,0x07E0);    // set slew rate to 'fastest'                        
                        WRITE(REG_MEAS_UNIT,0xE0);  // disconnect CapA and CapB to stabilize current measurement
                                                
			waitForHdviReady();                        
                        
				for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
				{
					setBoardActive(it_vecCalInfo->BoardNr);
					WriteMiHexCalFactor(iChannel, ActualCurrentRange[RangeCounter], it_vecCalInfo->HexMiCalFactor, it_vecCalInfo->HexMiCalFactorHi);
				}

				inst()->turnOn(sig());
				// set gain and offset corrections into neptune
				waitForHdviReady();

				if(m_UseAgilent && m_meter)
				{
					PhxUtils::DmdBus_waitMilliSecDly(slot(), 5);
				m_meter->readMeter(MeasureZero);    // measure with agilent
				}
				else
				{
					// do measurement with adc

					// override the multiplier and set to calbus
					WRITE(CSCHDVI_VIS_Measurement_Config, 0x4008 | ulMultiplier);
					waitForHdviReady();
					PhxUtils::DmdBus_waitMilliSecDly(slot(), 5);

					inst()->startMeasure(sig()); //MeasureZero
					waitForHdviReady();

					// restore multiplier and back to single ended
					WRITE(CSCHDVI_VIS_Measurement_Config, 0x500B);
					waitForHdviReady();
				}
                        
                        // zet MI factors to lo
				for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
				{
					setBoardActive(it_vecCalInfo->BoardNr);
					WriteMiHexCalFactor(iChannel, ActualCurrentRange[RangeCounter], it_vecCalInfo->HexMiCalFactor, it_vecCalInfo->HexMiCalFactor);
				}
				waitForHdviReady();
				// do internal MI measurement
				inst()->startMeasure(sig()); //MiZeroLo
			
                        // zet MI factors to hi
				for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
				{
					setBoardActive(it_vecCalInfo->BoardNr);
					WriteMiHexCalFactor(iChannel, ActualCurrentRange[RangeCounter], it_vecCalInfo->HexMiCalFactorHi, it_vecCalInfo->HexMiCalFactorHi);
				}
				waitForHdviReady();

				// do internal MI measurement
				inst()->startMeasure(sig()); //MiZeroHi
                        
                        // set back calfactors to original
				for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
				{
					setBoardActive(it_vecCalInfo->BoardNr);
					WriteMiHexCalFactor(iChannel, ActualCurrentRange[RangeCounter], it_vecCalInfo->HexMiCalFactor, it_vecCalInfo->HexMiCalFactorHi);
				}
				waitForHdviReady();

				for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
				{
					setBoardActive(it_vecCalInfo->BoardNr);
					WRITE_BOARD( REG_OFFSET_FI, it_vecCalInfo->HexFiCalFactor & 0xFFFF );
					WRITE_BOARD( REG_GAIN_FI, ((it_vecCalInfo->HexFiCalFactor & 0xFFFF0000) >> 16));
				}
                        
                        WRITE(REG_SLEW_RATE,0x07E0);    // set slew rate to 'fastest'                        
                        WRITE(REG_MEAS_UNIT,0xE0);  // disconnect CapA and CapB to stabilize current measurement
                        // set 80% current
			inst()->setIForce(sig(),JupiterIHi[ActualCurrentRange[RangeCounter]],FiLow);
                                                
			waitForHdviReady();

				if(m_UseAgilent && m_meter)
				{
					PhxUtils::DmdBus_waitMilliSecDly(slot(), 5);
				m_meter->readMeter(MeasureLow);    // measure with agilent
				}
				else
				{
					// do measurement with adc

					// override the multiplier and set to calbus
					WRITE(CSCHDVI_VIS_Measurement_Config, 0x4008 | ulMultiplier);
					waitForHdviReady();
					PhxUtils::DmdBus_waitMilliSecDly(slot(), 5);

					inst()->startMeasure(sig()); //MeasureLow
					waitForHdviReady();

					// restore multiplier and back to single ended
					WRITE(CSCHDVI_VIS_Measurement_Config, 0x500B);
					waitForHdviReady();
				}
                        
                        // set gain and offset for MI Low
				for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
				{
					setBoardActive(it_vecCalInfo->BoardNr);
					WriteMiHexCalFactor(iChannel, ActualCurrentRange[RangeCounter], it_vecCalInfo->HexMiCalFactor, it_vecCalInfo->HexMiCalFactor);
				}
				waitForHdviReady();
				// do internal MI measurement
				inst()->startMeasure(sig()); //MiLow

				inst()->turnOff(sig());
				PhxUtils::DmdBus_waitMilliSecDly(slot(), 500);	  //Cool down
                        
			// set 20% current
			inst()->setIForce(sig(),JupiterIHi[ActualCurrentRange[RangeCounter]],FiHigh);
			// set gain and offset corrections into neptune
			waitForHdviReady();

			inst()->turnOn(sig());
			// set gain and offset corrections into neptune
			waitForHdviReady();
						
				for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
				{
					setBoardActive(it_vecCalInfo->BoardNr);
					WRITE_BOARD( REG_OFFSET_FI, it_vecCalInfo->HexFiCalFactorHi &0xFFFF );
					WRITE_BOARD( REG_GAIN_FI, ((it_vecCalInfo->HexFiCalFactorHi &0xFFFF0000) >> 16));
				}

				WRITE(REG_SLEW_RATE,0x07E0);	// set slew rate to 'fastest'
				WRITE(REG_MEAS_UNIT,0xE0);  // disconnect CapA and CapB to stabilize current measurement

				waitForHdviReady();

				for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
				{
					setBoardActive(it_vecCalInfo->BoardNr);
					WriteMiHexCalFactor(iChannel, ActualCurrentRange[RangeCounter], it_vecCalInfo->HexMiCalFactor, it_vecCalInfo->HexMiCalFactorHi);
				}
				waitForHdviReady();

				if(m_UseAgilent && m_meter)
				{
					// do measurement with the gpib meter
					PhxUtils::DmdBus_waitMilliSecDly(slot(), 5);
					m_meter->readMeter(MeasureHigh);
				}
				else
				{
					// do measurement with adc

					// override the multiplier and set to calbus
					WRITE(CSCHDVI_VIS_Measurement_Config, 0x4008 | ulMultiplier);
					waitForHdviReady();
					PhxUtils::DmdBus_waitMilliSecDly(slot(), 5);

					inst()->startMeasure(sig()); //MeasureHigh
					waitForHdviReady();

					// restore multiplier and back to single ended
					WRITE(CSCHDVI_VIS_Measurement_Config, 0x500B);
					waitForHdviReady();
				}
                        
                        // set gain and offset for MI High
				for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
				{
					setBoardActive(it_vecCalInfo->BoardNr);
					WriteMiHexCalFactor(iChannel, ActualCurrentRange[RangeCounter], it_vecCalInfo->HexMiCalFactorHi, it_vecCalInfo->HexMiCalFactorHi);
				}
				waitForHdviReady();

				// do internal MI measurement
				inst()->startMeasure(sig()); //MiHigh

                        // read temperature (for later temp correction)
				for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
				{
					setBoardActive(it_vecCalInfo->BoardNr);
					READ(REG_JUPITER_TEMPERATURE,it_vecCalInfo->ulHexJupiterTemperature);
				}

				inst()->turnOff(sig());
				PhxUtils::DmdBus_waitMilliSecDly(slot(), 500);	  //Cool down

				// get the measured data from the hardware
				inst()->getCapturedSampleCount(sig(), capturedSampleCount);
				inst()->acquire(sig());

				if(m_UseAgilent && m_meter)
				{
					if (capturedSampleCount != 4)
					{
						char errBuffer[MaxLen];
						sprintf(errBuffer,"18. Incorrect number of samples returned, aborting. Expected 4 captured=%d",capturedSampleCount);   //in uV      
						m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), errBuffer);
						setAbort();
						return keTR_ABORTED;
					}
				}
				else
				{
					if (capturedSampleCount != 7)
					{
						char errBuffer[MaxLen];
						sprintf(errBuffer,"19. Incorrect number of samples returned, aborting. Expected 7 captured=%d",capturedSampleCount);   //in uV      
						m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), errBuffer);
						setAbort();
						return keTR_ABORTED;
					}
				}

				for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
				{
					setBoardActive(it_vecCalInfo->BoardNr);

					if(it_vecCalInfo->FiWithinAccuracy && it_vecCalInfo->MiWithinAccuracy)
					{
						continue; // continue with the next board if this one is finished
					}

					results.clear();
					inst()->getCapturedDataBySite(sig(), it_vecCalInfo->BoardNr, results);

					if(m_UseAgilent && m_meter)
					{
						MiZeroLo = results[0];
						MiZeroHi = results[1];
						MiLow = results[2];
						MiHigh = results[3];

						// modify the measurements with the DMM so they reflect the current through the resistor
						MeasureZero	= (MeasureZero / it_vecCalInfo->ResistorValue);
						MeasureLow 	= (MeasureLow / it_vecCalInfo->ResistorValue);
						MeasureHigh	= (MeasureHigh / it_vecCalInfo->ResistorValue);
					}
					else
					{
						MeasureZero = results[0];
						MiZeroLo = results[1];
						MiZeroHi = results[2];
						MeasureLow = results[3];
						MiLow = results[4];
						MeasureHigh = results[5];
						MiHigh = results[6];

						// MeasureZero, MeasureHigh and MeasureLow need are returned by the driver as MI measurements, but they are MV measurements
						// in order to get the right result, these values first need to be divided by the current range to get the measured voltage back.
						// After this the measured voltage can be divided with the resistor value to get the actual MI value on the calbus

						switch(ActualCurrentRange[RangeCounter])
						{
							case IR3:
								// IR3 is measured in VR2, so apply the difference in multiply factor
								MeasureZero	*= 8;
								MeasureLow	*= 8;
								MeasureHigh	*= 8;
								/* FALL THROUGH */
							case IR4: // For IR3 and IR4 we now can just divide by the current range value
								MeasureZero	/= JupiterIHi[ActualCurrentRange[RangeCounter]];
								MeasureLow 	/= JupiterIHi[ActualCurrentRange[RangeCounter]];
								MeasureHigh	/= JupiterIHi[ActualCurrentRange[RangeCounter]];
								break;
							case IR5: // For IR5 we need to divide with 0.512 since that is the actual current range in the hardware
								MeasureZero	/= 0.512;
								MeasureLow 	/= 0.512;
								MeasureHigh	/= 0.512;
								break;
							default:
								break;
						}

						MeasureZero /= it_vecCalInfo->ResistorValue;
						MeasureLow /= it_vecCalInfo->ResistorValue;
						MeasureHigh /= it_vecCalInfo->ResistorValue;
					}



					// calulate gain and offset correction values
                        // higher segment
			if (MiHigh != MiZeroHi)
					{
				MiGainHi =  (MeasureHigh - MeasureZero) / (MiHigh - MiZeroHi);
					}
					else
					{
						MiGainHi = 1.0; // unwanted situation
					}
                        
                        MiOffsetHi = MeasureZero - MiZeroHi;
                        
                        // lower segment
			if (MiZeroLo != MiLow)
					{
				MiGain =  (MeasureZero - MeasureLow) / (MiZeroLo - MiLow);
					}
					else
					{
						MiGain = 1.0; // unwanted situation
					}

                        MiOffset = MeasureZero- MiZeroLo;
                        
                        if(HWREV_3_OR_NEWER)
                        {
                            MiOffset =MiOffset / 4.0;                            		
                            MiOffsetHi =MiOffsetHi / 4.0;                            		
                        }
                        
                        // calculate gain and offset for high part.
                        if (MeasureHigh != MeasureZero)
					{
                            FiGainHi = (FiHigh - 0.0) / (MeasureHigh - MeasureZero);                    
					}
					else
					{
                            FiGainHi = 1.0;
					}

                        FiOffsetHi = - MeasureZero;
                                                
                        // calculate gain and offset for low part.
                        if (MeasureZero != MeasureLow)
					{
                            FiGain = (0.0 - FiLow) / (MeasureZero - MeasureLow);                    
					}
					else
					{
                            FiGain = 1.0;
					}

                        FiOffset = - MeasureZero;

					// verify if the gain and offset errors are within spec.
					it_vecCalInfo->MiWithinAccuracy = true;
					it_vecCalInfo->FiWithinAccuracy = true;

			if(ActualLoop >= 2)
			{                                
				// MI check
				if(fabs(1.0-MiGain) > 1250e-6)
						{
							it_vecCalInfo->MiWithinAccuracy = false;
						}

				if(fabs(MiOffset) > (1250e-6 * JupiterIHi[ActualCurrentRange[RangeCounter]]))
						{
							it_vecCalInfo->MiWithinAccuracy = false;
						}

                                if(fabs(1.0-MiGainHi) > 1250e-6)
						{
							it_vecCalInfo->MiWithinAccuracy = false;
						}

				if(fabs(MiOffsetHi) > (1250e-6 * JupiterIHi[ActualCurrentRange[RangeCounter]]))
						{
							it_vecCalInfo->MiWithinAccuracy = false;
						}

				// FI check
				if(fabs(1.0-FiGain) > 1250e-6 )
						{
							it_vecCalInfo->FiWithinAccuracy = false;
						}

				if(fabs(FiOffset) > (1250e-6 * JupiterIHi[ActualCurrentRange[RangeCounter]]))
						{
							it_vecCalInfo->FiWithinAccuracy = false;
						}

                                if(fabs(1.0-FiGainHi) > 1250e-6 )
						{
							it_vecCalInfo->FiWithinAccuracy = false;
						}

				if(fabs(FiOffsetHi) > (1250e-6 * JupiterIHi[ActualCurrentRange[RangeCounter]]))
						{
							it_vecCalInfo->FiWithinAccuracy = false;
						}
					}
					else
					{
						it_vecCalInfo->FiWithinAccuracy = false;
						it_vecCalInfo->MiWithinAccuracy = false;
					}

					if(!it_vecCalInfo->FiWithinAccuracy || !it_vecCalInfo->MiWithinAccuracy)
					{
						withinAccuracy = false;
					}

					it_vecCalInfo->error_fi_gain	= (FiGain - 1.0) * 1e6;
					it_vecCalInfo->error_fi_gainhi	= (FiGainHi - 1.0) * 1e6;
					it_vecCalInfo->error_fi_offset	= FiOffset;
					it_vecCalInfo->error_mi_gain	= (MiGain - 1.0) * 1e6;;
					it_vecCalInfo->error_mi_gainhi	= (MiGainHi - 1.0) * 1e6;;
					it_vecCalInfo->error_mi_offset	= MiOffset;

					if(!it_vecCalInfo->FiWithinAccuracy)
					{
						// add values to saved values
						it_vecCalInfo->FiGain_save = it_vecCalInfo->FiGain_save * FiGain;
						it_vecCalInfo->FiOffset_save = it_vecCalInfo->FiOffset_save + FiOffset;
						it_vecCalInfo->FiGainHi_save = it_vecCalInfo->FiGainHi_save * FiGainHi;
						it_vecCalInfo->FiOffsetHi_save = it_vecCalInfo->FiOffsetHi_save + FiOffsetHi;
					}

					if(!it_vecCalInfo->MiWithinAccuracy)
					{
						it_vecCalInfo->MiGain_save = it_vecCalInfo->MiGain_save * MiGain;
						it_vecCalInfo->MiGainHi_save = it_vecCalInfo->MiGainHi_save * MiGainHi;

						if(bSwapAdcValues)
						{
							it_vecCalInfo->MiOffset_save = it_vecCalInfo->MiOffset_save - MiOffset;
							it_vecCalInfo->MiOffsetHi_save = it_vecCalInfo->MiOffsetHi_save - MiOffsetHi;
						}
						else
						{
							it_vecCalInfo->MiOffset_save = it_vecCalInfo->MiOffset_save + MiOffset;
							it_vecCalInfo->MiOffsetHi_save = it_vecCalInfo->MiOffsetHi_save + MiOffsetHi;
						}
					}

					// save calfactor
					switch(ActualCurrentRange[RangeCounter])
					{
						case IR3:
							it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_FI_IR3_O,it_vecCalInfo->FiOffset_save);
							it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_FI_IR3_G,it_vecCalInfo->FiGain_save);
							it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_FI_IR3_O_HI,it_vecCalInfo->FiOffsetHi_save);
							it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_FI_IR3_G_HI,it_vecCalInfo->FiGainHi_save);

							it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_MI_IR3_O,it_vecCalInfo->MiOffset_save);
							it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_MI_IR3_G,it_vecCalInfo->MiGain_save);
							it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_MI_IR3_O_HI,it_vecCalInfo->MiOffsetHi_save);
							it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_MI_IR3_G_HI,it_vecCalInfo->MiGainHi_save);

							it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_FI_CALTEMP_IR3,it_vecCalInfo->ulHexJupiterTemperature);
							break;
						case IR4:
							it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_FI_IR4_O,it_vecCalInfo->FiOffset_save);
							it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_FI_IR4_G,it_vecCalInfo->FiGain_save);
							it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_FI_IR4_O_HI,it_vecCalInfo->FiOffsetHi_save);
							it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_FI_IR4_G_HI,it_vecCalInfo->FiGainHi_save);

							it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_MI_IR4_O,it_vecCalInfo->MiOffset_save);
							it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_MI_IR4_G,it_vecCalInfo->MiGain_save);
							it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_MI_IR4_O_HI,it_vecCalInfo->MiOffsetHi_save);
							it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_MI_IR4_G_HI,it_vecCalInfo->MiGainHi_save);

							it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_FI_CALTEMP_IR4,it_vecCalInfo->ulHexJupiterTemperature);
							break;
						case IR5:
							it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_FI_IR5_O,it_vecCalInfo->FiOffset_save);
							it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_FI_IR5_G,it_vecCalInfo->FiGain_save);
							it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_FI_IR5_O_HI,it_vecCalInfo->FiOffsetHi_save);
							it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_FI_IR5_G_HI,it_vecCalInfo->FiGainHi_save);

							it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_MI_IR5_O,it_vecCalInfo->MiOffset_save);
							it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_MI_IR5_G,it_vecCalInfo->MiGain_save);
							it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_MI_IR5_O_HI,it_vecCalInfo->MiOffsetHi_save);
							it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_MI_IR5_G_HI,it_vecCalInfo->MiGainHi_save);

							it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_FI_CALTEMP_IR5,it_vecCalInfo->ulHexJupiterTemperature);
							break;
						default:
							break;
					}
				}
				ActualLoop++;
			}

			for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
			{
				setBoardActive(it_vecCalInfo->BoardNr);

				// do some logging
				sprintf(szBuf," FI IR%d gain Lo error in ppm", ActualCurrentRange[RangeCounter]);
                int ret = ReportMsrmntResultOSI( 
                            getTestID(HDVI_TN_CAL_IF, 100000 + ActualCurrentRange[RangeCounter]),
                            getCurrentTaskName(), 
                            U_NULL,
                            -2500.0, 	// low limit
							it_vecCalInfo->error_fi_gain, 	// measured
                            2500.0, 	// high limit
                            szBuf);	// comments (optional parameters: units and scalefactor; see taskbase.h)

				if(ret == keTR_FAILED)
				{
					iPassFail = setCalFail(board());
				}
				
				sprintf(szBuf," FI IR%d gain Hi error in ppm", ActualCurrentRange[RangeCounter]);
                ret = ReportMsrmntResultOSI( 
                            getTestID(HDVI_TN_CAL_IF, 110000 + ActualCurrentRange[RangeCounter]),
                            getCurrentTaskName(), 
                            U_NULL,
                            -2500.0, 	// low limit
							it_vecCalInfo->error_fi_gainhi, 	// measured
                            2500.0, 	// high limit
                            szBuf);	// comments (optional parameters: units and scalefactor; see taskbase.h)                                                

				if(ret == keTR_FAILED)
				{
					iPassFail = setCalFail(board());
				}
				
				sprintf(szBuf," FI IR%d offset error", ActualCurrentRange[RangeCounter]);
				if(ActualCurrentRange[RangeCounter] < 5)
				{	// normal accuracy check ->done for all ranges except IR5 (highest range)
                    ret = ReportMsrmntResultOSI( 
                                getTestID(HDVI_TN_CAL_IF, 120000 + ActualCurrentRange[RangeCounter]),
                                getCurrentTaskName(), 
                                U_A,
                                //SPR 1334557 - Removed multiplier
                                -(2500e-6 * JupiterIHi[ActualCurrentRange[RangeCounter]]), 	// low limit
								it_vecCalInfo->error_fi_offset,								// measured
                                (2500e-6 * JupiterIHi[ActualCurrentRange[RangeCounter]]), 	// high limit
                                szBuf);	// comments (optional parameters: units and scalefactor; see taskbase.h)                                                
				}
				else
				{	// Accuracy check for IR5 is done on a different level because the spec is different.
                    ret = ReportMsrmntResultOSI( 
                                getTestID(HDVI_TN_CAL_IF, 120000 + ActualCurrentRange[RangeCounter]),
                                getCurrentTaskName(), 
                                U_A,
                                //SPR 1334557 - Removed multiplier
                                -(5000e-6 * JupiterIHi[ActualCurrentRange[RangeCounter]]), 	// low limit
								it_vecCalInfo->error_fi_offset,								// measured
                                (5000e-6 * JupiterIHi[ActualCurrentRange[RangeCounter]]), 	// high limit
                                szBuf);	// comments (optional parameters: units and scalefactor; see taskbase.h)                                                
                }
                
				if(ret == keTR_FAILED)
				{
					iPassFail = setCalFail(board());
				}
				
				sprintf(szBuf," FI IR%d gain Lo", ActualCurrentRange[RangeCounter]);
                ret = ReportMsrmntResultOSI( 
                            getTestID(HDVI_TN_CAL_IF, 130000 + ActualCurrentRange[RangeCounter]),
                            getCurrentTaskName(), 
                            U_NULL,
                            0.6, 	// low limit
							it_vecCalInfo->FiGain_save, 	// measured
                            1.4, 	// high limit
                            szBuf);	// comments (optional parameters: units and scalefactor; see taskbase.h)

				if(ret == keTR_FAILED)
				{
					iPassFail = setCalFail(board());
				}
				
				sprintf(szBuf," FI IR%d gain Hi", ActualCurrentRange[RangeCounter]);
                ret = ReportMsrmntResultOSI( 
                            getTestID(HDVI_TN_CAL_IF, 140000 + ActualCurrentRange[RangeCounter]),
                            getCurrentTaskName(), 
                            U_NULL,
                            0.6, 	// low limit
							it_vecCalInfo->FiGainHi_save, 	// measured
                            1.4, 	// high limit
                            szBuf);	// comments (optional parameters: units and scalefactor; see taskbase.h)

				if(ret == keTR_FAILED)
				{
					iPassFail = setCalFail(board());
				}
				
				// widend limits by a factor 3
				sprintf(szBuf," FI IR%d offset", ActualCurrentRange[RangeCounter]); //in mA
                ret = ReportMsrmntResultOSI( 
                            getTestID(HDVI_TN_CAL_IF, 150000 + ActualCurrentRange[RangeCounter]),
                            getCurrentTaskName(), 
                            U_A,
                            //SPR 1334557 - Removed multiplier
							-(0.054 * JupiterIHi[ActualCurrentRange[RangeCounter]]*6.0), 	// low limit
							it_vecCalInfo->FiOffset_save, 									// measured
							(0.054 * JupiterIHi[ActualCurrentRange[RangeCounter]]*6.0), 	// high limit
                            szBuf);	// comments (optional parameters: units and scalefactor; see taskbase.h)

				if(ret == keTR_FAILED)
				{
					iPassFail = setCalFail(board());
				}
				
				sprintf(szBuf," MI IR%d gain Lo error in ppm", ActualCurrentRange[RangeCounter]);
				ret = ReportMsrmntResultOSI(
							getTestID(HDVI_TN_CAL_IM, 100000 + ActualCurrentRange[RangeCounter]),
							getCurrentTaskName(),
							U_NULL,
							-2500.0, 						// low limit
							it_vecCalInfo->error_mi_gain, 	// measured
							2500.0, 						// high limit
							szBuf);							// comments (optional parameters: units and scalefactor; see taskbase.h)

				if(ret == keTR_FAILED)
				{
					iPassFail = setCalFail(board());
				}
				
				sprintf(szBuf," MI IR%d gain Hi error in ppm", ActualCurrentRange[RangeCounter]);
				ret = ReportMsrmntResultOSI(
							getTestID(HDVI_TN_CAL_IM, 110000 + ActualCurrentRange[RangeCounter]),
							getCurrentTaskName(),
							U_NULL,
							-2500.0, 						// low limit
							it_vecCalInfo->error_mi_gainhi,	// measured
							2500.0, 						// high limit
							szBuf);							// comments (optional parameters: units and scalefactor; see taskbase.h)

				if(ret == keTR_FAILED)
				{
					iPassFail = setCalFail(board());
				}
				
				sprintf(szBuf," MI IR%d offset error", ActualCurrentRange[RangeCounter]);
                ret = ReportMsrmntResultOSI( 
                            getTestID(HDVI_TN_CAL_IM, 120000 + ActualCurrentRange[RangeCounter]),
                            getCurrentTaskName(), 
                            U_A,
                            //SPR 1334557 - Removed multiplier
                            -(1250e-6 * JupiterIHi[ActualCurrentRange[RangeCounter]]), 	// low limit
							it_vecCalInfo->error_mi_offset, 							// measured
                            (1250e-6 * JupiterIHi[ActualCurrentRange[RangeCounter]]), 	// high limit
                            szBuf);	// comments (optional parameters: units and scalefactor; see taskbase.h)

				if(ret == keTR_FAILED)
				{
					iPassFail = setCalFail(board());
				}
				
				sprintf(szBuf," MI IR%d gain Lo", ActualCurrentRange[RangeCounter]);
				ret = ReportMsrmntResultOSI(
							getTestID(HDVI_TN_CAL_IM, 130000 + ActualCurrentRange[RangeCounter]),
							getCurrentTaskName(),
							U_NULL,
							0.0, 							// low limit
							it_vecCalInfo->MiGain_save, 	// measured
							2.0, 							// high limit
							szBuf);							// comments (optional parameters: units and scalefactor; see taskbase.h)

				if(ret == keTR_FAILED)
				{
					iPassFail = setCalFail(board());
				}
				
				sprintf(szBuf," MI IR%d gain Hi", ActualCurrentRange[RangeCounter]);
				ret = ReportMsrmntResultOSI(
							getTestID(HDVI_TN_CAL_IM, 140000 + ActualCurrentRange[RangeCounter]),
							getCurrentTaskName(),
							U_NULL,
							0.0, 							// low limit
							it_vecCalInfo->MiGainHi_save, 	// measured
							2.0, 							// high limit
							szBuf);							// comments (optional parameters: units and scalefactor; see taskbase.h)

				if(ret == keTR_FAILED)
				{
					iPassFail = setCalFail(board());
				}
				
				sprintf(szBuf," MI IR%d offset", ActualCurrentRange[RangeCounter]); //in mA
                ret = ReportMsrmntResultOSI( 
                            getTestID(HDVI_TN_CAL_IM, 150000 + ActualCurrentRange[RangeCounter]),
                            getCurrentTaskName(), 
                            U_uA,
                            //SPR 1334557 - Removed multiplier
                            -(0.25 * JupiterIHi[ActualCurrentRange[RangeCounter]]), 	// low limit
							it_vecCalInfo->MiOffset_save, 								// measured
                            (0.25 * JupiterIHi[ActualCurrentRange[RangeCounter]]), 	// high limit
                            szBuf);	// comments (optional parameters: units and scalefactor; see taskbase.h)

				// write to module memory
				it_vecCalInfo->HexFiCalFactor 		= ulCalculateFiCalFactor(
														it_vecCalInfo->CalDataSet,
														iChannel,
														it_vecCalInfo->FiGain_save,
														it_vecCalInfo->FiOffset_save,
														JupiterIHi[ActualCurrentRange[RangeCounter]]);
				it_vecCalInfo->HexFiCalFactorHi 	= ulCalculateFiCalFactor(
														it_vecCalInfo->CalDataSet,
														iChannel,
														it_vecCalInfo->FiGainHi_save,
														it_vecCalInfo->FiOffsetHi_save,
														JupiterIHi[ActualCurrentRange[RangeCounter]]);

				it_vecCalInfo->HexMiCalFactor 		= ulCalculateMiCalFactor(
														it_vecCalInfo->MiGain_save,
														it_vecCalInfo->MiOffset_save,
														JupiterIHi[ActualCurrentRange[RangeCounter]]);
				it_vecCalInfo->HexMiCalFactorHi 	= ulCalculateMiCalFactor(
														it_vecCalInfo->MiGainHi_save,
														it_vecCalInfo->MiOffsetHi_save,
														JupiterIHi[ActualCurrentRange[RangeCounter]]);

				WRITE_BOARD( REG_OFFSET_FI, it_vecCalInfo->HexFiCalFactor &0xFFFF );
				WRITE_BOARD( REG_GAIN_FI, ((it_vecCalInfo->HexFiCalFactor &0xFFFF0000) >> 16));

				WriteMiHexCalFactor(iChannel, ActualCurrentRange[RangeCounter], it_vecCalInfo->HexMiCalFactor, it_vecCalInfo->HexMiCalFactorHi);
				WriteFiHexCalFactor(iChannel, ActualCurrentRange[RangeCounter], it_vecCalInfo->HexFiCalFactor, it_vecCalInfo->HexFiCalFactorHi);
			}
			inst()->disconnectCalLoad(sig(),Resistor_Connection);
	}	// end range loop

        // set FI back to zero
        inst()->setIForce(sig(),JupiterIHi[ActualCurrentRange[0]],0.0);

	// reset connections
	waitForHdviReady();
        // reset right connection into jupiter
        WRITE(REG_FORCE_SENSE_CONN, 0x8002); // reset con EF_FB and set dgs.

		if(m_UseAgilent && m_meter)
		{
			// set calmeter back to Measuring volts ->safe
			m_meter->confVoltRng(A3458A_defaultVolt, 1);
			// disconnect calbus
			inst()->disconnectCal(sig(),(calRelayOptions)CALRELAY_ALL);
		}
		inst()->disconnectCalLoad(sig(),(calLoadOptions)(~CALLOAD_NONE));

		// reset channel
		inst()->reset(sig(),RESET_SETTINGS);
		inst()->reset(sig(),RESET_CONNECTIONS);

	}

	return iPassFail;
}

struct VCLAMPCALINFO
{
public:
	// store the boardnr so we dont have to loop the boardCount
	int BoardNr;

	//
	csc::UINT32 HexCalVCLoFactor[HDVI_NUMBEROFCHANNELS];
	csc::UINT32 HexCalVCHiFactor[HDVI_NUMBEROFCHANNELS];
	double dblVClampsLoGain_Save[HDVI_NUMBEROFCHANNELS];
	double dblVClampsLoOffset_Save[HDVI_NUMBEROFCHANNELS];
	double dblVClampsHiGain_Save[HDVI_NUMBEROFCHANNELS];
	double dblVClampsHiOffset_Save[HDVI_NUMBEROFCHANNELS];

	// pointer for direct access to the cal dataset
	HDVICalDataset * CalDataSet;

	// logging
	double error_lo_20[HDVI_NUMBEROFCHANNELS];
	double error_lo_80[HDVI_NUMBEROFCHANNELS];
	double error_hi_20[HDVI_NUMBEROFCHANNELS];
	double error_hi_80[HDVI_NUMBEROFCHANNELS];

	// status
	bool VClampsLoWithinAccuracy[HDVI_NUMBEROFCHANNELS];
	bool VClampsHiWithinAccuracy[HDVI_NUMBEROFCHANNELS];


	// implement construtor and destructor to make sure pointers get initialized and released
	VCLAMPCALINFO() { CalDataSet = NULL; };
	~VCLAMPCALINFO() { CalDataSet = NULL; };
};

/**
  *	Does Vclamps calibration of selected channel.
  *
  *	\param	iBoardNumber:	Number of the board which must be calibrated.
  *	\param	iChannel:	Number of the channel which must be calibrated.
  *
  *	\return	int pass/fail flag
  */
int CSHDVIChannelCalibration::DoVClampsCalibration()
{
	bool	iPassFail=keTR_PASSED;

	// values needed for calibration.
	double dblVclampsSetLow,dblVclampsSetHigh;
	// gain and offset values.
	double dblVClampsLoGain, dblVClampsLoOffset;
	double dblVClampsHiGain, dblVClampsHiOffset;
	double FvMin, FvRange;
	double dblMeasureVClampsLoMin, dblMeasureVClampsLoMax;
	double dblMeasureVClampsHiMin, dblMeasureVClampsHiMax;
	// middle of range (needed for calibration)
	double VMid;

	bool withinAccuracy;
	int ActualLoop;
	static int MaxLoops = 4;
	int iAvgCount = 1024; // ->2^10 = 1024 measurements

	JupiterVRanges ActualVoltageRange[]={VR0,VR1,VR2};
	int iRangeCounter;

	char szBuf[MaxLen];

	const JupiterIRanges  eUsedFIrange = IR4;

	std::vector<double> results;
	csc::UINT32 capturedSampleCount;

	// create a vector with boardCount() number of entries
	vector<VCLAMPCALINFO> vecCalInfo(boardCount());
	// iterator for optimized looping
	vector<VCLAMPCALINFO>::iterator it_vecCalInfo;

	// init cal info
	int iBoard = 0;
	for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo, ++iBoard)
	{
		// init the calinfo structur
		it_vecCalInfo->BoardNr = iBoard;
		it_vecCalInfo->CalDataSet = ActualHDVICalDataset[iBoard];
	}

	// select all channel
	selectAllChannels();

	//Clear already available samples
	inst()->getCapturedSampleCount(sig(), capturedSampleCount);
	if (capturedSampleCount > 0)
	{
		inst()->acquire(sig());
	}

	// reset channel
	inst()->reset(sig(),RESET_SETTINGS);
	inst()->reset(sig(),RESET_CONNECTIONS);
	PhxUtils::DmdBus_waitMilliSecDly(slot(), 50);

	// set channel to vis mode
	inst()->setGroupMode(sig(),HDVI_VIS);

	// set to IFVM mode ->Vclamps are switched on!
	inst()->setForceMode(sig(),IFVM);

	// set the sample average count
	inst()->setSampleAverageCount(sig(), iAvgCount);

	waitForHdviReady();
	// set right connection into jupiter
	WRITE(CSCHDVI_VIS_MeasurementUnit, 0xF8);      // connect Cmin,CapA and CapB.
	WRITE(CSCHDVI_VIS_ForceSence, 0xC000);         //Connect DGS to GND

	// for each range:
	for(iRangeCounter=1 ; iRangeCounter <= 2; iRangeCounter++)
	{
		// set calibration values
		switch (ActualVoltageRange[iRangeCounter])
		{
			case VR0:	// not used.
				FvMin = -1.875;
				FvRange = 4.0;
				break;
			case VR1:
				FvMin = -3.75;
				FvRange = 8.0;
				break;
			case VR2:
				FvMin = -7.5;
				FvRange = 16.0;
				break;
			case VR3:       // not used
				FvMin = -15.0;
				FvRange = 32.0;
				break;
			default:
				break;
		}

		// calculate forcing levels and Vmid
		dblVclampsSetLow = FvMin + (FvRange * 0.2);	// 20%
		dblVclampsSetHigh = FvMin + (FvRange * 0.8);	// 80%
		VMid = FvMin + (FvRange * 0.5);		// 50%

		// set initial gain and offset values
		for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
		{
			setBoardActive(it_vecCalInfo->BoardNr);

			for(int iChannel = firstChannel(); iChannel <= lastChannel(); ++iChannel)
			{
				// configure hdvi
				setChannel(iChannel);	// select channel
				it_vecCalInfo->dblVClampsLoGain_Save[iChannel] = 1.0;
				it_vecCalInfo->dblVClampsLoOffset_Save[iChannel] = 0.0;
				it_vecCalInfo->dblVClampsHiGain_Save[iChannel] = 1.0;
				it_vecCalInfo->dblVClampsHiOffset_Save[iChannel] = 0.0;

				it_vecCalInfo->VClampsLoWithinAccuracy[iChannel] = false;
				it_vecCalInfo->VClampsHiWithinAccuracy[iChannel] = false;
			}
		}

		// select all channel
		selectAllChannels();

		ActualLoop = 0; // reset actual loop counter

		withinAccuracy = false;
		while ((ActualLoop < MaxLoops) && !withinAccuracy)
		{
			withinAccuracy = true;

			// calculate gain and offset corrections for clamps
			for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
			{
				setBoardActive(it_vecCalInfo->BoardNr);

				for(int iChannel = firstChannel(); iChannel <= lastChannel(); ++iChannel)
				{
					// configure hdvi
					setChannel(iChannel);	// select channel
					it_vecCalInfo->HexCalVCLoFactor[iChannel] = ulCalculateFvCalFactor(
																	it_vecCalInfo->CalDataSet,
																	iChannel,
																	it_vecCalInfo->dblVClampsLoGain_Save[iChannel],
																	it_vecCalInfo->dblVClampsLoOffset_Save[iChannel],
																	ActualVoltageRange[iRangeCounter]
																);
					it_vecCalInfo->HexCalVCHiFactor[iChannel] = ulCalculateFvCalFactor(
																	it_vecCalInfo->CalDataSet,
																	iChannel,
																	it_vecCalInfo->dblVClampsHiGain_Save[iChannel],
																	it_vecCalInfo->dblVClampsHiOffset_Save[iChannel],
																	ActualVoltageRange[iRangeCounter]
																);
				}
			}

			// select all channel
			selectAllChannels();

			// set Measure Voltage range.
			inst()->setVLimitHi(sig(),JupiterVHi[(ActualVoltageRange[iRangeCounter])],JupiterVHi[(ActualVoltageRange[iRangeCounter])]);
			inst()->setVLimitLo(sig(),-JupiterVHi[(ActualVoltageRange[iRangeCounter])],JupiterVHi[(ActualVoltageRange[iRangeCounter])]);

			// now set Iforce to negative ->output is open, so VclampsLo activated.
			//***************************************************************************************
			// set VclampLo to 20% of the range and VclampHi to 80% of the range.
			inst()->setVClampLo(sig(),dblVclampsSetLow,JupiterVHi[(ActualVoltageRange[iRangeCounter])]);
			inst()->setVClampHi(sig(),dblVclampsSetHigh,JupiterVHi[(ActualVoltageRange[iRangeCounter])]);

			inst()->setIForce(sig(),JupiterIHi[eUsedFIrange],-JupiterIHi[eUsedFIrange]);
			inst()->turnOn(sig());

			// write calfactors in jupiter.
			for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
			{
				setBoardActive(it_vecCalInfo->BoardNr);
				for(int iChannel = firstChannel(); iChannel <= lastChannel(); ++iChannel)
				{
					// configure hdvi
					setChannel(iChannel);	// select channel
					inst()->select(sig());
					WRITE_BOARD( REG_OFFSET_VCLO, it_vecCalInfo->HexCalVCLoFactor[iChannel] &0xFFFF );
					WRITE_BOARD( REG_GAIN_VCLO, ((it_vecCalInfo->HexCalVCLoFactor[iChannel] &0xFFFF0000) >> 16));
					WRITE_BOARD( REG_OFFSET_VCHI, it_vecCalInfo->HexCalVCHiFactor[iChannel] &0xFFFF );
					WRITE_BOARD( REG_GAIN_VCHI, ((it_vecCalInfo->HexCalVCHiFactor[iChannel] &0xFFFF0000) >> 16));
				}
			}

			// select all channel
			selectAllChannels();
			inst()->select(sig());

			if(HWREV_4_OR_NEWER)
			{
				WRITE(REG_MEAS_UNIT,0x6); // set MV to sense ->on RevE boards the sense is connected to forceB with 1Mohm.
			}
			else
			{
				WRITE(REG_MEAS_UNIT,0x5); // set MV to ForceB
				WRITE(REG_FEEDBACK_CONTROL,0x280); // set Force feedback to forceb
			}
			waitForHdviReady();
			PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);	// wait 10ms
			inst()->startMeasure(sig()); //dblMeasureVClampsLoMin


			//***************************************************************************************
			// now set current to max value ->ClampsHi are activated.
			inst()->setIForce(sig(),JupiterIHi[eUsedFIrange],JupiterIHi[eUsedFIrange]);

			// write calfactors in jupiter.
			for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
			{
				setBoardActive(it_vecCalInfo->BoardNr);
				for(int iChannel = firstChannel(); iChannel <= lastChannel(); ++iChannel)
				{
					// configure hdvi
					setChannel(iChannel);	// select channel
					inst()->select(sig());
					WRITE_BOARD( REG_OFFSET_VCLO, it_vecCalInfo->HexCalVCLoFactor[iChannel] &0xFFFF );
					WRITE_BOARD( REG_GAIN_VCLO, ((it_vecCalInfo->HexCalVCLoFactor[iChannel] &0xFFFF0000) >> 16));
					WRITE_BOARD( REG_OFFSET_VCHI, it_vecCalInfo->HexCalVCHiFactor[iChannel] &0xFFFF );
					WRITE_BOARD( REG_GAIN_VCHI, ((it_vecCalInfo->HexCalVCHiFactor[iChannel] &0xFFFF0000) >> 16));
				}
			}

			// select all channel
			selectAllChannels();

			// measure voltage with the agilent ->clamps hi value on 80%.
			waitForHdviReady();
			PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);	// wait 10ms
			inst()->startMeasure(sig()); //dblMeasureVClampsHiMax

			// now we can go to the other side. We now leave the current, but set clamps lo to the most lowest and clamps hi to the 20% value.

			//***************************************************************************************
			// the effect is that the clamps are forcing the jupiter to the 20% value.
			inst()->setVClampLo(sig(),-JupiterVHi[(ActualVoltageRange[iRangeCounter])],JupiterVHi[(ActualVoltageRange[iRangeCounter])]);
			inst()->setVClampHi(sig(),dblVclampsSetLow,JupiterVHi[(ActualVoltageRange[iRangeCounter])]);

			// write calfactors in jupiter.
			for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
			{
				setBoardActive(it_vecCalInfo->BoardNr);
				for(int iChannel = firstChannel(); iChannel <= lastChannel(); ++iChannel)
				{
					// configure hdvi
					setChannel(iChannel);	// select channel
					inst()->select(sig());
					WRITE_BOARD( REG_OFFSET_VCLO, it_vecCalInfo->HexCalVCLoFactor[iChannel] &0xFFFF );
					WRITE_BOARD( REG_GAIN_VCLO, ((it_vecCalInfo->HexCalVCLoFactor[iChannel] &0xFFFF0000) >> 16));
					WRITE_BOARD( REG_OFFSET_VCHI, it_vecCalInfo->HexCalVCHiFactor[iChannel] &0xFFFF );
					WRITE_BOARD( REG_GAIN_VCHI, ((it_vecCalInfo->HexCalVCHiFactor[iChannel] &0xFFFF0000) >> 16));
				}
			}

			// select all channel
			selectAllChannels();

			// measure voltage with the agilent ->clamps hi value on 20%.
			waitForHdviReady();
			PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);	// wait 10ms
			inst()->startMeasure(sig()); //dblMeasureVClampsHiMin

			//***************************************************************************************
			// now we go to the last measurement: we are setting back the current to negative, but are now setting the clamps hi to max and the clamps lo to 80%
			inst()->setVClampLo(sig(),dblVclampsSetHigh,JupiterVHi[(ActualVoltageRange[iRangeCounter])]);
			inst()->setVClampHi(sig(),JupiterVHi[(ActualVoltageRange[iRangeCounter])],JupiterVHi[(ActualVoltageRange[iRangeCounter])]);

			// write calfactors in jupiter.
			for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
			{
				setBoardActive(it_vecCalInfo->BoardNr);
				for(int iChannel = firstChannel(); iChannel <= lastChannel(); ++iChannel)
				{
					// configure hdvi
					setChannel(iChannel);	// select channel
					inst()->select(sig());
					WRITE_BOARD( REG_OFFSET_VCLO, it_vecCalInfo->HexCalVCLoFactor[iChannel] &0xFFFF );
					WRITE_BOARD( REG_GAIN_VCLO, ((it_vecCalInfo->HexCalVCLoFactor[iChannel] &0xFFFF0000) >> 16));
					WRITE_BOARD( REG_OFFSET_VCHI, it_vecCalInfo->HexCalVCHiFactor[iChannel] &0xFFFF );
					WRITE_BOARD( REG_GAIN_VCHI, ((it_vecCalInfo->HexCalVCHiFactor[iChannel] &0xFFFF0000) >> 16));
				}
			}

			// select all channel
			selectAllChannels();

			inst()->setIForce(sig(),JupiterIHi[eUsedFIrange],-JupiterIHi[eUsedFIrange]);
			// measure voltage with the agilent ->clamps hi value on 80%.
			waitForHdviReady();
			PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);	// wait 10ms
			inst()->startMeasure(sig()); //dblMeasureVClampsLoMax

			inst()->turnOff(sig());

			// get the measured data from the hardware
			inst()->getCapturedSampleCount(sig(), capturedSampleCount);
			inst()->acquire(sig());

			if (capturedSampleCount != 4)
			{
				char errBuffer[MaxLen];
				sprintf(errBuffer,"20. Incorrect number of samples returned, aborting. Expected 4 captured=%d",capturedSampleCount);   //in uV      
				m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), errBuffer);
				setAbort();
				return keTR_ABORTED;
			}

			//***************************************************************************************
			// Calculate clamps gain and offset
			for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
			{
				setBoardActive(it_vecCalInfo->BoardNr);

				for(int iChannel = firstChannel(); iChannel <= lastChannel(); ++iChannel)
				{
					// configure hdvi
					setChannel(iChannel);	// select channel

					if(it_vecCalInfo->VClampsLoWithinAccuracy[iChannel] && it_vecCalInfo->VClampsHiWithinAccuracy[iChannel])
					{
						// skip this board if it is already within accuracy
						continue;
					}

					results.clear();
					inst()->getCapturedDataBySite(sig(), it_vecCalInfo->BoardNr, results);

					dblMeasureVClampsLoMin = results[0];
					dblMeasureVClampsHiMax = results[1];
					dblMeasureVClampsHiMin = results[2];
					dblMeasureVClampsLoMax = results[3];

					if (dblMeasureVClampsLoMax != dblMeasureVClampsLoMin)
					{
						dblVClampsLoGain = (dblVclampsSetHigh - dblVclampsSetLow) / (dblMeasureVClampsLoMax - dblMeasureVClampsLoMin);
					}
					else
					{
						dblVClampsLoGain = 1.0;
					}

					dblVClampsLoOffset = dblVclampsSetHigh - VMid - (dblVClampsLoGain * (dblMeasureVClampsLoMax  - VMid));

					if (dblMeasureVClampsHiMax != dblMeasureVClampsHiMin)
					{
						dblVClampsHiGain= (dblVclampsSetHigh - dblVclampsSetLow) / (dblMeasureVClampsHiMax - dblMeasureVClampsHiMin);
					}
					else
					{
						dblVClampsHiGain = 1.0;
					}

					dblVClampsHiOffset = dblVclampsSetHigh - VMid - (dblVClampsHiGain * (dblMeasureVClampsHiMax  - VMid));

					// verify if the gain and offset errors are within spec.
					it_vecCalInfo->VClampsLoWithinAccuracy[iChannel] = true;
					it_vecCalInfo->VClampsHiWithinAccuracy[iChannel] = true;

					// save for logging
					it_vecCalInfo->error_lo_20[iChannel] = dblMeasureVClampsLoMin;
					it_vecCalInfo->error_lo_80[iChannel] = dblMeasureVClampsLoMax;
					it_vecCalInfo->error_hi_20[iChannel] = dblMeasureVClampsHiMin;
					it_vecCalInfo->error_hi_80[iChannel] = dblMeasureVClampsHiMax;

					if(ActualLoop > 1)
					{
						// Clamps Low check
						if( fabs(dblVclampsSetHigh - dblMeasureVClampsLoMax) > (0.0005 * JupiterVHi[(ActualVoltageRange[iRangeCounter])]))
						{
							it_vecCalInfo->VClampsLoWithinAccuracy[iChannel] = false;
						}
						if(fabs(dblVclampsSetLow - dblMeasureVClampsLoMin) > (0.0005 * JupiterVHi[(ActualVoltageRange[iRangeCounter])]))
						{
							it_vecCalInfo->VClampsLoWithinAccuracy[iChannel] = false;
						}
						// Clamps High check
						if( fabs(dblVclampsSetHigh - dblMeasureVClampsHiMax) > (0.0005 * JupiterVHi[(ActualVoltageRange[iRangeCounter])]))
						{
							it_vecCalInfo->VClampsHiWithinAccuracy[iChannel] = false;
						}
						if(fabs(dblVclampsSetLow - dblMeasureVClampsHiMin) > (0.0005 * JupiterVHi[(ActualVoltageRange[iRangeCounter])]))
						{
							it_vecCalInfo->VClampsHiWithinAccuracy[iChannel] = false;
						}
					}
					else
					{
						it_vecCalInfo->VClampsLoWithinAccuracy[iChannel] = false;
						it_vecCalInfo->VClampsHiWithinAccuracy[iChannel] = false;
					}

					if(!it_vecCalInfo->VClampsLoWithinAccuracy[iChannel] || !it_vecCalInfo->VClampsHiWithinAccuracy[iChannel] )
					{
						withinAccuracy = false;
					}

					// add values to saved values
					it_vecCalInfo->dblVClampsLoGain_Save[iChannel] = it_vecCalInfo->dblVClampsLoGain_Save[iChannel] * dblVClampsLoGain;
					it_vecCalInfo->dblVClampsLoOffset_Save[iChannel] = it_vecCalInfo->dblVClampsLoOffset_Save[iChannel] + dblVClampsLoOffset;
					it_vecCalInfo->dblVClampsHiGain_Save[iChannel] = it_vecCalInfo->dblVClampsHiGain_Save[iChannel] * dblVClampsHiGain;
					it_vecCalInfo->dblVClampsHiOffset_Save[iChannel] = it_vecCalInfo->dblVClampsHiOffset_Save[iChannel] + dblVClampsHiOffset;
				}

				// select all channel
				selectAllChannels();
			}
			ActualLoop++;
		}

		for(it_vecCalInfo = vecCalInfo.begin(); it_vecCalInfo != vecCalInfo.end(); ++it_vecCalInfo)
		{
			setBoardActive(it_vecCalInfo->BoardNr);

			for(int iChannel = firstChannel(); iChannel <= lastChannel(); ++iChannel)
			{
				// configure hdvi
				setChannel(iChannel);	// select channel
				inst()->select(sig());

				// do some logging
				sprintf(szBuf,"VClamps Lo (%g V) error 20%%", JupiterVHi[(ActualVoltageRange[iRangeCounter])]);
				int ret = ReportMsrmntResultOSI(
							getTestID(HDVI_TN_CAL_VCLAMP, 100000 + ActualVoltageRange[iRangeCounter]),
							getCurrentTaskName(),
							U_V,
							dblVclampsSetLow-(0.001 * 2.0 * JupiterVHi[(ActualVoltageRange[iRangeCounter])]), 	// low limit
							it_vecCalInfo->error_lo_20[iChannel], 						// measured
							dblVclampsSetLow+(0.001 * 2.0 * JupiterVHi[(ActualVoltageRange[iRangeCounter])]), 	// high limit
							szBuf);	// comments (optional parameters: units and scalefactor; see taskbase.h)

				if(ret == keTR_FAILED)
				{
					iPassFail = setCalFail(it_vecCalInfo->BoardNr);
				}

				sprintf(szBuf,"VClamps Lo (%g V) error 80%%", JupiterVHi[(ActualVoltageRange[iRangeCounter])]);
				ret = ReportMsrmntResultOSI(
							getTestID(HDVI_TN_CAL_VCLAMP, 101000 + ActualVoltageRange[iRangeCounter]),
							getCurrentTaskName(),
							U_V,
							dblVclampsSetHigh-(0.001 * 2.0 * JupiterVHi[(ActualVoltageRange[iRangeCounter])]), 	// low limit
							it_vecCalInfo->error_lo_80[iChannel], 						// measured
							dblVclampsSetHigh+(0.001 * 2.0 * JupiterVHi[(ActualVoltageRange[iRangeCounter])]), 	// high limit
							szBuf);	// comments (optional parameters: units and scalefactor; see taskbase.h)

				if(ret == keTR_FAILED)
				{
					iPassFail = setCalFail(it_vecCalInfo->BoardNr);
				}

				sprintf(szBuf,"VClamps Hi (%g V) error 20%%", JupiterVHi[(ActualVoltageRange[iRangeCounter])]);
				ret = ReportMsrmntResultOSI(
							getTestID(HDVI_TN_CAL_VCLAMP, 110000 + ActualVoltageRange[iRangeCounter]),
							getCurrentTaskName(),
							U_V,
							dblVclampsSetLow-(0.001 * 2.0 * JupiterVHi[(ActualVoltageRange[iRangeCounter])]), 	// low limit
							it_vecCalInfo->error_hi_20[iChannel], 						// measured
							dblVclampsSetLow+(0.001 * 2.0 * JupiterVHi[(ActualVoltageRange[iRangeCounter])]), 	// high limit
							szBuf);	// comments (optional parameters: units and scalefactor; see taskbase.h)

				if(ret == keTR_FAILED)
				{
					iPassFail = setCalFail(it_vecCalInfo->BoardNr);
				}

				sprintf(szBuf,"VClamps Hi (%g V) error 80%%", JupiterVHi[(ActualVoltageRange[iRangeCounter])]);
				ret = ReportMsrmntResultOSI(
							getTestID(HDVI_TN_CAL_VCLAMP, 111000 + ActualVoltageRange[iRangeCounter]),
							getCurrentTaskName(),
							U_V,
							dblVclampsSetHigh-(0.001 * 2.0 * JupiterVHi[(ActualVoltageRange[iRangeCounter])]), 	// low limit
							it_vecCalInfo->error_hi_80[iChannel], 						// measured
							dblVclampsSetHigh+(0.001 * 2.0 * JupiterVHi[(ActualVoltageRange[iRangeCounter])]), 	// high limit
							szBuf);	// comments (optional parameters: units and scalefactor; see taskbase.h)

				if(ret == keTR_FAILED)
				{
					iPassFail = setCalFail(it_vecCalInfo->BoardNr);
				}

				sprintf(szBuf,"VClamps Lo (%g V) gain correction", JupiterVHi[(ActualVoltageRange[iRangeCounter])]);
				ret = ReportMsrmntResultOSI(
							getTestID(HDVI_TN_CAL_VCLAMP, 140000 + ActualVoltageRange[iRangeCounter]),
							getCurrentTaskName(),
							U_NULL,
							0.875, 	// low limit
							it_vecCalInfo->dblVClampsLoGain_Save[iChannel], 						// measured
							1.125, 	// high limit
							szBuf);	// comments (optional parameters: units and scalefactor; see taskbase.h)

				if(ret == keTR_FAILED)
				{
					iPassFail = setCalFail(it_vecCalInfo->BoardNr);
				}

				sprintf(szBuf,"VClamps Hi (%g V) gain correction", JupiterVHi[(ActualVoltageRange[iRangeCounter])]);
				ret = ReportMsrmntResultOSI(
							getTestID(HDVI_TN_CAL_VCLAMP, 141000 + ActualVoltageRange[iRangeCounter]),
							getCurrentTaskName(),
							U_NULL,
							0.875, 	// low limit
							it_vecCalInfo->dblVClampsHiGain_Save[iChannel], 						// measured
							1.125, 	// high limit
							szBuf);	// comments (optional parameters: units and scalefactor; see taskbase.h)

				if(ret == keTR_FAILED)
				{
					iPassFail = setCalFail(it_vecCalInfo->BoardNr);
				}

				sprintf(szBuf,"VClamps Lo (%g V) offset correction", JupiterVHi[(ActualVoltageRange[iRangeCounter])]);
				ret = ReportMsrmntResultOSI(
							getTestID(HDVI_TN_CAL_VCLAMP, 150000 + ActualVoltageRange[iRangeCounter]),
							getCurrentTaskName(),
							U_V,
							-(FvRange*0.054), 	// low limit
							it_vecCalInfo->dblVClampsLoOffset_Save[iChannel], 									// measured
							(FvRange*0.054), 	// high limit
							szBuf);	// comments (optional parameters: units and scalefactor; see taskbase.h)

				if(ret == keTR_FAILED)
				{
					iPassFail = setCalFail(it_vecCalInfo->BoardNr);
				}

				sprintf(szBuf,"VClamps Hi (%g V) offset correction", JupiterVHi[(ActualVoltageRange[iRangeCounter])]);
				ret = ReportMsrmntResultOSI(
							getTestID(HDVI_TN_CAL_VCLAMP, 151000 + ActualVoltageRange[iRangeCounter]),
							getCurrentTaskName(),
							U_V,
							-(FvRange*0.054), 	// low limit
							it_vecCalInfo->dblVClampsHiOffset_Save[iChannel], 									// measured
							(FvRange*0.054), 	// high limit
							szBuf);	// comments (optional parameters: units and scalefactor; see taskbase.h)

				if(ret == keTR_FAILED)
				{
					iPassFail = setCalFail(it_vecCalInfo->BoardNr);
				}

				// save factors in array
				switch (ActualVoltageRange[iRangeCounter])
				{
					case VR0:
						it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_VCL_VR0_G,it_vecCalInfo->dblVClampsLoGain_Save[iChannel]);
						it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_VCL_VR0_O,it_vecCalInfo->dblVClampsLoOffset_Save[iChannel]);
						it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_VCH_VR0_G,it_vecCalInfo->dblVClampsHiGain_Save[iChannel]);
						it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_VCH_VR0_O,it_vecCalInfo->dblVClampsHiOffset_Save[iChannel]);
						break;
					case VR1:
						it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_VCL_VR1_G,it_vecCalInfo->dblVClampsLoGain_Save[iChannel]);
						it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_VCL_VR1_O,it_vecCalInfo->dblVClampsLoOffset_Save[iChannel]);
						it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_VCH_VR1_G,it_vecCalInfo->dblVClampsHiGain_Save[iChannel]);
						it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_VCH_VR1_O,it_vecCalInfo->dblVClampsHiOffset_Save[iChannel]);
						break;
					case VR2:
						it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_VCL_VR2_G,it_vecCalInfo->dblVClampsLoGain_Save[iChannel]);
						it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_VCL_VR2_O,it_vecCalInfo->dblVClampsLoOffset_Save[iChannel]);
						it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_VCH_VR2_G,it_vecCalInfo->dblVClampsHiGain_Save[iChannel]);
						it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_VCH_VR2_O,it_vecCalInfo->dblVClampsHiOffset_Save[iChannel]);
						break;
					case VR3:
						it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_VCL_VR3_G,it_vecCalInfo->dblVClampsLoGain_Save[iChannel]);
						it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_VCL_VR3_O,it_vecCalInfo->dblVClampsLoOffset_Save[iChannel]);
						it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_VCH_VR3_G,it_vecCalInfo->dblVClampsHiGain_Save[iChannel]);
						it_vecCalInfo->CalDataSet->SetCalValue(iChannel,HDVI_CF_VCH_VR3_O,it_vecCalInfo->dblVClampsHiOffset_Save[iChannel]);
						break;
					default:
						break;
				}

				// write to module memory
				it_vecCalInfo->HexCalVCLoFactor[iChannel] = ulCalculateFvCalFactor(
																it_vecCalInfo->CalDataSet,
																iChannel,
																it_vecCalInfo->dblVClampsLoGain_Save[iChannel],
																it_vecCalInfo->dblVClampsLoOffset_Save[iChannel],
																ActualVoltageRange[iRangeCounter]
															);
				it_vecCalInfo->HexCalVCHiFactor[iChannel] = ulCalculateFvCalFactor(
																it_vecCalInfo->CalDataSet,
																iChannel,
																it_vecCalInfo->dblVClampsHiGain_Save[iChannel],
																it_vecCalInfo->dblVClampsHiOffset_Save[iChannel],
																ActualVoltageRange[iRangeCounter]
															);
				WRITE_BOARD( REG_OFFSET_VCLO, it_vecCalInfo->HexCalVCLoFactor[iChannel] &0xFFFF );
				WRITE_BOARD( REG_GAIN_VCLO, ((it_vecCalInfo->HexCalVCLoFactor[iChannel] &0xFFFF0000) >> 16));
				WRITE_BOARD( REG_OFFSET_VCHI, it_vecCalInfo->HexCalVCHiFactor[iChannel] &0xFFFF );
				WRITE_BOARD( REG_GAIN_VCHI, ((it_vecCalInfo->HexCalVCHiFactor[iChannel] &0xFFFF0000) >> 16));
			}
		}

		// select all channel
		selectAllChannels();
	}	// end range loop

	// select all channel
	selectAllChannels();

	// reset channel
	inst()->reset(sig(),RESET_SETTINGS);
	inst()->reset(sig(),RESET_CONNECTIONS);

	return iPassFail;
}
