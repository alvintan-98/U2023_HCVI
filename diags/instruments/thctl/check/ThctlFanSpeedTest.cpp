//*************************************************************************************
//*                                                           
//*          Confidential and Proprietary.  Copyright 2010 by LTXC,
//*                         Milpitas, California.                 
//*  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States.
//*                         All Rights Reserved.                                 
//*                                                                              
//*    LTXC reserves all rights, title and interest with respect to copying,      
//*    modification or the distribution of such software programs and associated 
//*    documentation.                                                            
//*                                                                              
//*************************************************************************************
//*
//* Module:  ThctlFanSpeedTest.cxx
//*
//* Purpose: Test Fan speed controls on THCTL
//*
//* History:
//*          07/28/2010 - Created.
//*
//*************************************************************************************

#include "ThctlFanSpeedTest.h"
#include "SYSTEMDiag.h"
#include "XDB/Phoenix/derived/registers/THCTL.h"
#include "TestIDRegistry.h"			// for localRegistry[]
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/manager/InstrumentTable.h"
#include "instrument_generic/generic/Instrument.h"
#include "UDSDiagSupport.h"

using namespace DCV;
using namespace UTL; // For Unison data type
using namespace LTXC::THCTL::SEG2::THC; 

//**********************************************************************************
//* 
//**********************************************************************************
void 
ThFanSpeedTask::DCVTaskExecute()        // Used to execute a Task
{
	char 			comment[256];

    int             n;

    float           c_rpm;
    FloatS          expected_speed;
    FloatS          low_speed_limit;
    FloatS          high_speed_limit;

    const	IntS	chan 			= 1;

    int             test_id;

	m_dlog->useRegistry(localRegistry);
	m_dlog->DLogTestTitle("Fan Speed Test");

	//Get all pins that match the Hardware Type Attribute in Task Description
	const utl_IPinML taskConfiguredIPinML = GetTaskConfiguredPins();
        LTXC::Core::Resource thcRsrc("_PHX_THCTL");
        LTXC::Core::Resource fanRsrc("_THCTLNEWFAN");

	SetSlotsToTest(taskConfiguredIPinML);  //Get slots to test from input pins.

	for (int slot = 0; slot < MAX_PHX_SLOTS; slot++)
	{
        StringS name;
        int		n		= 0;

        if (!TestSlot(slot)) continue;
        if (!thcRsrc.constructMask(false)[slot]) continue;

        name = UTL_SYSTEMDIAG::GetInstrumentNameForSlot(slot);

        test_id = 0;
		c_rpm 	= -1;

		// For old firmware, the reading may not be available immediately. The typical
		// waiting period is around 4.6 seconds, the 7 second time period should be
		// sufficient for the worst case. Otherwise it must be the hardware problem.
		while (n < 350000)
		{
        	c_rpm = UTL_SYSTEMDIAG::GetFanSpeed(slot, 2000.0);
			if (c_rpm == -1)
			{
				LTXC::Cosmos::MicroSecDelay::wait(20);
				n++;
			}
			else
			{
				break;
			}
		}

		StringS part = UTL_SYSTEMDIAG::ReadPartNumber(slot);
		StringS rev  = UTL_SYSTEMDIAG::ReadBoardRevision(slot);
		
                if (fanRsrc.constructMask(false)[slot])
		{	// New type of THCTL 
			GetTaskLimits("ServoFanSpeedLimitNewRev", expected_speed, low_speed_limit, high_speed_limit, 0.0, 0.0, 0.0);
		}
		else
		{	// Old type of THCTL
			GetTaskLimits("ServoFanSpeedLimitOldRev", expected_speed, low_speed_limit, high_speed_limit, 0.0, 0.0, 0.0);
		}

        sprintf(comment, "RPM value");
        
       	m_dlog->DLog (test_id, comment, c_rpm, low_speed_limit, high_speed_limit, U_INT, "", slot, chan);

        if (DiagSupportLib::GetFactoryMode())
        {
            m_dlog->DLogSubtitle("Fan PWM Test");
    
            LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
            LTXC::Core::Register &reg(hwc.getRegister());
      
            LTXC::Core::Instrument *instr = LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
            const unsigned int segment = 2;  // THC FPGA is in bus seg 2
            LTXC::Core::RegisterBus &regBus(instr->getRegisterBusByIndex(segment)); // need to get the regBus for the current slot
    
            unsigned int RPMCode[2] = {7,4};
            unsigned int fanDelay = 10;
            unsigned int regData = 0;
    
            unsigned int previousRPMCode = UTL_SYSTEMDIAG::ReadRegister(TH_FAN_TACHV,  slot, 2, 0) & TH_FAN_TACHV_REQ_RPM;
            
            for(int rpmIdx = 0; rpmIdx < 2; rpmIdx++)
            {
                std::stringstream testRPMSpeedName;
                std::stringstream testRPMSpeedLimits;
                            
                testRPMSpeedName << "Fan Speed " << RPMCode[rpmIdx];
                testRPMSpeedLimits << "RPMSpeedCode" << RPMCode[rpmIdx];
                
                GetTaskLimits(testRPMSpeedLimits.str().c_str(), expected_speed, low_speed_limit, high_speed_limit, 0.0, 0.0, 0.0);
                
                //Loop twice in the event that set rpm code is changed by fan controller (every TH_FAN_SOAK sec) before the RPM value is read
                for( int idx = 0; idx < 2; idx++)
                {
                    unsigned int setRPMCode = (RPMCode[rpmIdx] << TH_FAN_TACHV_REQ_RPM_OFFSET) | TH_FAN_TACHV_REQ_RPM_WE;
                    UTL_SYSTEMDIAG::WriteRegister(TH_FAN_TACHV,  slot, 2, setRPMCode);
                    
                    //Delay RPM measurment by 10 sec for fan to stabilize 
                    for(int timeIdx = 0; timeIdx < fanDelay; timeIdx++)
                    {
                        //Delay 1 sec
                        reg.setRegisterBus( regBus );
                        hwc.usDelay() |= reg.getTag(0).get(); // tag can only handle about 400ms max.
                        hwc.usDelay().wait();  // wait for 0 delay tag, then
                        hwc.usDelay().wait(1000000); // wait for delay to complete using CPU 1 sec delay.
                    }
                    
                    regData = (UTL_SYSTEMDIAG::ReadRegister(TH_FAN_TACHVI,  slot, 2, (expected_speed/10)) & TH_FAN_TACHVI_DAT) >> TH_FAN_TACHVI_DAT_OFFSET;
                    c_rpm = regData * 10;
                    
                    unsigned int readRPMCode = (UTL_SYSTEMDIAG::ReadRegister(TH_FAN_TACHV,  slot, 2, 0) & TH_FAN_TACHV_REQ_RPM ) >> TH_FAN_TACHV_REQ_RPM_OFFSET;
                    
                    if(readRPMCode == RPMCode[rpmIdx])
                        break;
                    else
                        continue;
                }
                
                test_id += 100;
                m_dlog->DLog(test_id, slot, chan, c_rpm, expected_speed, low_speed_limit, high_speed_limit, DLOG_SCALE_NONE, DLOG_UNIT_RPM, testRPMSpeedName.str().c_str(), 1);
             }
             
             previousRPMCode |= TH_FAN_TACHV_REQ_RPM_WE;
             UTL_SYSTEMDIAG::WriteRegister(TH_FAN_TACHV,  slot, 2, previousRPMCode);
         
         }
         
	}

} // end ThFanSpeedTask DCVTaskExecute
