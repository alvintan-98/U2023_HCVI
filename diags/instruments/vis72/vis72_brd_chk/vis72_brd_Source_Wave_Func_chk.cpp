
/*************************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

/////////////////////////////////////////////////////////////////////////////////////
/// \file     vis72_brd_Source_Wave_Func_chk.cpp
/// \brief    Tests the Source functionality of the HAWK board. 
///           The user can initialize a wave in the DDR2 memory 
///           and apply these setting to the DPS using triggers/events.
///
///
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <iomanip>
#include "testerbus/eventbus/EventFolder.h"
#include "vis72_brd_Source_Wave_Func_chk.h"

using namespace LTXC;
using namespace LTXC::Core;
using namespace LTXC::DCVAPI;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;

/**
 * RunTask is the "meat" of the vis72 diagnostic task.  This is where measurements are made,
 * and results are datalogged.
 *
 * @return single PASS/FAIL result of the task
 */
LTXC::DCVAPI::DiagStatus vis72_brd_Source_Wave_Func_chk::RunTask()
{
    bool dlogPassed(true);
    bool retrieveXmlParams( true );
    UTL::PinML mypins = UTL_VOID;
    int Initial_Point;
    int ptr;
    int Sim_Result;
    IntM1D measResult;
    IntM2D Read_Data;
    

    //Default_Offset = 0x00008F97; //Force Offset (-2.5V)
    //Default_Gain = 0x0000E0C7;     //Force Gain (0.878)
    Initial_Point = 0x00002891;  //Force 0V on the AD5560


    /* Parameters which are retrieved from the XML file */
    int     XMLPARAM_tnStart;
    int     XMLPARAM_tnEnd;
    int     XMLPARAM_nrErrorLogs;

    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_START",XMLPARAM_tnStart );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_END",XMLPARAM_tnEnd );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_MAX_ERRORS",XMLPARAM_nrErrorLogs );

    DLOG::DLogTestTitle("Source Wave Func Checker",  XMLPARAM_tnStart, XMLPARAM_tnEnd);
    
    if( false == retrieveXmlParams )
    {
        DCVSelectMode( SELECT_PARALLEL );
        DCVSelectFirstPins( mypins );
        DLOG::DLogFailMessage( (*UTL_GetInternalPinML(mypins).Begin()).GetBoardSlot(), 0, 0, "Error while retrieving parameters from XML", "");
        return DCVAPI::DIAGSTATUS_FAIL;
    }

    int testId=0;

    // Create array for result flags and initialize to all pass (0)
    FloatM1D measPassFail(DCVTaskPins().GetNumPins(), 0);
    // Create array for the Number of Fails counter to log
    FloatM1D numberOfFailsToLog(DCVTaskPins().GetNumPins(), XMLPARAM_nrErrorLogs );

    //************************************************************************************************
    //Setup the Event lines
    //************************************************************************************************
    const Cosmos::PooledString psSrcWave("SourceWave");
    LTXC::Core::Resource vis72Rsrcs(VIS72::VI::HARDWARE_TYPENAME_PMVIx);  //Focus to PMVI resources
    #if 0  // The PMVI2 related stuff are removed in idriver.
    vis72Rsrcs |= LTXC::Core::Resource(VIS72::VI::HARDWARE_TYPENAME_PMVI2);
    #endif
    const Cosmos::PooledString psHwDirect("HwDirect");

    EventFolder testXSetup("SourceWaveEventFolder");
    EventMessage &trigEvent(testXSetup.createMessage(psSrcWave));

    trigEvent.addIntent(new EventMessage::Intent(psHwDirect, vis72Rsrcs, "=HwEv0"), true);
    trigEvent.addIntent(new EventMessage::Intent(psHwDirect, vis72Rsrcs, "=HwEv1"), true);
    trigEvent.addIntent(new EventMessage::Intent(psHwDirect, vis72Rsrcs, "=HwEv2"), true);
    trigEvent.addIntent(new EventMessage::Intent(psHwDirect, vis72Rsrcs, "=HwEv3"), true);
    trigEvent.addIntent(new EventMessage::Intent(psHwDirect, vis72Rsrcs, "=HwEv4"), true);
    trigEvent.addIntent(new EventMessage::Intent(psHwDirect, vis72Rsrcs, "=HwEv5"), true);
    trigEvent.addIntent(new EventMessage::Intent(psHwDirect, vis72Rsrcs, "=HwEv6"), true);
    trigEvent.addIntent(new EventMessage::Intent(psHwDirect, vis72Rsrcs, "=HwEv7"), true);

    testXSetup.allocateEvents();  // Throws informative exception error if folder definitions not supported.

    //---Folder is now defined and valid, but not active------

    HWContext &hwc(HWContext::getCurrentThreadHWContext());
    HWContext::ResourcePusher pushit(hwc, vis72Rsrcs);

    testXSetup.registerFolder(hwc);  // Activate folder, allocate HW resources for events.

    //************************************************************************************************
    //Setup the DPS (AD5560) to generate a wave on the TMU.
    //************************************************************************************************
    DCVSelectMode(SELECT_PARALLEL);
    DCVSelectFirstPins(mypins);

    //Reset AD5560
    VI_DIAGS().RegWrite(mypins, RESET_AD5560, RESET_AD5560_RESET_WE | RESET_AD5560_RESET);
    //Wait until Reset is Done
    VI.SetTimeout(0.02);
    if (VI.Wait(mypins).AnyEqual(true))
    {
        utl_IPinMLIter pinIter(UTL_GetInternalPinML(mypins).Begin());
        DLOG::DLogFailMessage( (*pinIter).GetBoardSlot(), (*pinIter).GetBoardChannel(), 0, "A timeout occured" , "");
    }

    //Disable the 50uA pullup in the DUTGND pin
    VI_DIAGS().RegWrite(mypins,AD5560_ALARM_REG, AD5560_ALARM_REG_DIS_DUTALM_WE | AD5560_ALARM_REG_DIS_DUTALM);

    //Power Up the AD5560
    VI_DIAGS().RegWrite(mypins,AD5560_SYS_CTRL, AD5560_SYS_CTRL_PD_WE | AD5560_SYS_CTRL_PD);
    LTXC::Cosmos::MicroSecDelay::wait(2500000); //stable wait, but could be optimized

    //Connect the internal 10k sense connection, Connect DGS AD5560 to GND
    VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG2, AD5560_DPS_REG2_SF0_WE |
                                                AD5560_DPS_REG2_INT10K_WE | AD5560_DPS_REG2_INT10K |
                                                AD5560_DPS_REG2_GUARD_WE | AD5560_DPS_REG2_GUARD | 
                                                AD5560_DPS_REG2_GPO_WE | AD5560_DPS_REG2_GPO);
    //Set the Clamps Values maximal
    VI_DIAGS().RegWrite(mypins,AD5560_CLL_DAC_X1, 0x00000000);
    VI_DIAGS().RegWrite(mypins,AD5560_CLH_DAC_X1, 0x0000FFFF);
    VI_DIAGS().RegWrite(mypins,AD5560_FIN_DAC_X1, Initial_Point);
    //Disable the Clamps
    VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG1, AD5560_DPS_REG1_I_WE | (0x4<<AD5560_DPS_REG1_I_OFFSET) |
                                                AD5560_DPS_REG1_CLEN_WE);
    //Disconnect others
    VI_DIAGS().RegWrite(mypins,SWITCH_CONTROL, SWITCH_CONTROL_CON_PVM_WE |
                                               SWITCH_CONTROL_CAL_MOS_WE |
                                               SWITCH_CONTROL_CBIT_WE |
                                               SWITCH_CONTROL_BYPASS_WE);

    //Wait switch to be closed
    LTXC::Cosmos::MicroSecDelay::wait(1000); //stable wait, but could be optimized
    //Enable the AD5560 Chip
    VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG1, AD5560_DPS_REG1_SW_INH_WE | AD5560_DPS_REG1_SW_INH);

    //************************************************************************************************
    //Setup the TMU to do the measurement.
    //************************************************************************************************

    //Set the Comparator Levels
    VI_DIAGS().RegWrite(mypins,AD5560_CPL_DAC_X1, 0x000025A8);      //Comparator Low = 0.8V
    VI_DIAGS().RegWrite(mypins,AD5560_CPH_DAC_X1, 0x000037BD);      //Comparator High = 2.4V

    //Set the Comparatores on DUT Voltage
    VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG1, AD5560_DPS_REG1_CMP_WE | (0x3<< AD5560_DPS_REG1_CMP_OFFSET));      //CMP=Compare DUT Voltage

    VI_DIAGS().RegWrite(mypins,DDR_SOURCE_POINTER, 0x00000000);
    //Fill the memory with the wave 20 periods
    for (ptr=0; ptr<22; ptr++)
    {
        //Ramp the voltages in steps of 1V from -2.5V to 18.5V
        VI_DIAGS().RegWrite(mypins,SOURCE_MEMORY_DATA, 0x0B60*ptr);
    }
    for (ptr=22; ptr>=0; ptr--)
    {
        //Ramp the voltages in steps of 1V from 19.5V to -2.5V
        VI_DIAGS().RegWrite(mypins,SOURCE_MEMORY_DATA, 0x0B60*ptr);
    }
//    //Wait
//    LTXC::Cosmos::MicroSecDelay::wait(1000); //stable wait, but could be optimized

    //****************************************************************************************************
    //VI_DIAGS().RegWrite(mypins,WAVE_CONFIG, 0xFFFF0000);
    VI_DIAGS().RegWrite(mypins,WAVE_CONFIG, WAVE_CONFIG_START_WAVE_WE |
                                            WAVE_CONFIG_PRELOAD_WE |
                                            WAVE_CONFIG_LOOPCOUNT_WE | 2);
    VI_DIAGS().RegWrite(mypins,WAVE_BUF_START, 0);
    VI_DIAGS().RegWrite(mypins,WAVE_BUF_END, 44);
    VI_DIAGS().RegWrite(mypins,FORCE_EVENTS_CONFIG, 0x01FF0000);

    //Start Wave
    VI_DIAGS().RegWrite(mypins,WAVE_CONFIG, WAVE_CONFIG_START_WAVE_WE | WAVE_CONFIG_START_WAVE);

    //Verify if no Preload is done
    measResult = VI_DIAGS().RegRead(mypins, AD5560_FIN_DAC_X1, Initial_Point);
    for (ptr=0; ptr<mypins.GetNumPins(); ptr++)
    {
        //Check the Measure Mode
        if (measResult[SITE_1][ptr] != Initial_Point)
        {
            measPassFail[SITE_1][ptr]=1.0;
            if (numberOfFailsToLog[SITE_1][ptr] > 0)
            {
                std::cout << std::hex << "Expected Value1:" << Initial_Point << std::endl;
                std::cout << std::hex << "Actual Value:" << measResult[SITE_1][ptr] << std::endl;
                --numberOfFailsToLog[SITE_1][ptr];
            }
        }
    }
    //Stop Wave
    VI_DIAGS().RegWrite(mypins,WAVE_CONFIG, WAVE_CONFIG_START_WAVE_WE);
    //****************************************************************************************************
    //Check PreLoad Functionality
    //****************************************************************************************************
    VI_DIAGS().RegWrite(mypins,WAVE_CONFIG, WAVE_CONFIG_START_WAVE_WE |
                                            WAVE_CONFIG_PRELOAD_WE | WAVE_CONFIG_PRELOAD |
                                            WAVE_CONFIG_LOOPCOUNT_WE | 2);
    //VI_DIAGS().RegWrite(mypins,WAVE_BUF_START, 0);

    //Start Wave
    VI_DIAGS().RegWrite(mypins,WAVE_CONFIG, WAVE_CONFIG_START_WAVE_WE | WAVE_CONFIG_START_WAVE);

    //Wait until Pre-Load is done
    LTXC::Cosmos::MicroSecDelay::wait(10000); //stable wait, but could be optimized

    //Verify if Preload is done
    measResult = VI_DIAGS().RegRead(mypins, AD5560_FIN_DAC_X1, 0);
    for (ptr=0; ptr<mypins.GetNumPins(); ptr++)
    {
        //Check the Measure Mode
        if (measResult[SITE_1][ptr] != 0)
        {
            measPassFail[SITE_1][ptr]=1.0;
            if (numberOfFailsToLog[SITE_1][ptr] > 0)
            {
                std::cout << std::hex << "Expected Value2:" << 0 << std::endl;
                std::cout << std::hex << "Actual Value:" << measResult[SITE_1][ptr] << std::endl;
                --numberOfFailsToLog[SITE_1][ptr];
            }
        }
    }
    //Stop Wave
    VI_DIAGS().RegWrite(mypins,WAVE_CONFIG, WAVE_CONFIG_START_WAVE_WE);

    DCVSelectMode(SELECT_PARALLEL);
    DCVSelectFirstPins(mypins);
    
    if( using_sim )
    {
       measPassFail = 0; 
    }
    dlogPassed &= logMultiPinsResult(
                            mypins,
                            testId,
                            measPassFail,
                            0,
                            0,
                            DLOG::DLOG_SCALE_NONE,
                            DLOG::DLOG_UNIT_NONE,
                            "Source Wave Preload Checker"  );

    //****************************************************************************************************
    DCVSelectMode(SELECT_PARALLEL);
    DCVSelectFirstPins(mypins);

    FloatM1D measHighTimeValue(mypins.GetNumPins());
    FloatM1D measLowTimeValue(mypins.GetNumPins());

    //Clear the TSU Memory
    VI_DIAGS().RegWrite(mypins,TSU_LB_ADDR, 0x00000000);
    for (ptr=0; ptr<22; ptr++)
    {
        VI_DIAGS().RegWrite(mypins,TSU_LB_MEM,0x00000000);
    }

    VI_DIAGS().RegWrite(mypins,WAVE_CONFIG, WAVE_CONFIG_START_WAVE_WE |
                                            WAVE_CONFIG_PRELOAD_WE | WAVE_CONFIG_PRELOAD |
                                            WAVE_CONFIG_LOOPCOUNT_WE | 2);

    VI_DIAGS().RegWrite(mypins,WAVE_BUF_START, 00);
    VI_DIAGS().RegWrite(mypins,WAVE_BUF_END, 44);
    VI_DIAGS().RegWrite(mypins,FORCE_EVENTS_CONFIG, FORCE_EVENTS_CONFIG_EVNT1_EN_WE |
                                                    FORCE_EVENTS_CONFIG_EVNT1_NO_WE|
                                                    FORCE_EVENTS_CONFIG_EVNT_EN_WE | FORCE_EVENTS_CONFIG_EVNT_EN |
                                                    FORCE_EVENTS_CONFIG_EVNT_NO_WE | 0x8); //Set the Force Events to the internal timer




   //Setup the Capture in the TSU mode
    VI_DIAGS().RegWrite(mypins,TSU_LB_CSR, TSU_LB_CSR_RSRC_TYPE_WE | (0 << TSU_LB_CSR_RSRC_TYPE_OFFSET));           //the Fm_Start_Gate is the CPOH of his own channel
    VI_DIAGS().RegWrite(mypins,TSU_LB_MODE, TSU_LB_MODE_CHR_WE | TSU_LB_MODE_CHR |                                  //Enable All Edges
                                            TSU_LB_MODE_CHF_WE | TSU_LB_MODE_CHF |
                                            TSU_LB_MODE_CLF_WE | TSU_LB_MODE_CLF |
                                            TSU_LB_MODE_CLR_WE | TSU_LB_MODE_CLR |
                                            TSU_LB_MODE_REC_WE);                                                    //Start recording on the rising edge High Point
    VI_DIAGS().RegWrite(mypins,TSU_LB_REQ_SMPL, 10);                                                                //Capture 10 samples
    VI_DIAGS().RegWrite(mypins,TSU_LB_CAPT_ADDR, 0x00000000);

    //If the previous run had less channels an then all channels are selected the TSU must
    //be stopped for all channels because the TSU_Start was send to all channels. (This must be removed in the next FW version)
    //VI_DIAGS().RegWrite(mypins,TSU_LB_CSR, TSU_LB_CSR_EN_WE | (0 << TSU_LB_CSR_EN_OFFSET));         //Stop recording manual

    for (int Trig_Src=0; Trig_Src<9; Trig_Src++)
    {
        measPassFail = 0;
        std::ostringstream Wave_Value("");
        char EventName[20];

        if (Trig_Src==8) 
        {
            Wave_Value << "Source Wave Using Internal Timer";
        }
        else 
        {
            Wave_Value << "Source Wave Using HwEV" << std::setw(1) << Trig_Src;
        }

        VI_DIAGS().RegWrite(mypins,FORCE_EVENTS_CONFIG, FORCE_EVENTS_CONFIG_EVNT_NO_WE | Trig_Src); //Set the Event Source
        if (Trig_Src==8)
        {
            VI_DIAGS().RegWrite(mypins,EVENT_TIMER, 25000);                            //Set event interval on 0.5mS
        }

        for(int Step=0; Step<11; Step++)
        {
            measHighTimeValue = 0;
            measLowTimeValue = 0;
            float LimitHi = (0.5 + Step)*1e-3;
            float LimitLo = (21.5 - Step)*1e-3;
            std::ostringstream High_Value;
            std::ostringstream Low_Value;
            High_Value << "Step " << (21-Step) << " of Trapezium";
            Low_Value << "Step " << Step << " of Trapezium";

            VI_DIAGS().RegWrite(mypins,AD5560_CPL_DAC_X1, (0x5B0 + (0x0B60*Step)));      //Comparator Low = -2.5 + (0.5V + 1V*Step)
            VI_DIAGS().RegWrite(mypins,AD5560_CPH_DAC_X1, (((22-Step)*0x0B60) - 0x5B0));  //Comparator High = -2.5 + (21*Step)*1V - 0.5V

            VI_DIAGS().RegWrite(mypins,TSU_LB_REQ_SMPL, 10);                                                //Capture 10 samples

            VI_DIAGS().RegWrite(mypins,WAVE_BUF_START, 00);

            VI_DIAGS().RegWrite(mypins,TSU_LB_CSR, TSU_LB_CSR_EN_WE | (2 << TSU_LB_CSR_EN_OFFSET));         //Enable recording manually

            //Wait
            LTXC::Cosmos::MicroSecDelay::wait(1000); //stable wait, but could be optimized

            //Start the wave and capture the data
            VI_DIAGS().RegWrite(mypins,WAVE_CONFIG, WAVE_CONFIG_START_WAVE_WE | WAVE_CONFIG_START_WAVE);    //Start The Wave

            if (Trig_Src==8) LTXC::Cosmos::MicroSecDelay::wait(50000); //stable wait, but could be optimized
            else
            {
                for (ptr=0; ptr<100; ptr++)
                {
                    //Setup HW for test.
                    trigEvent.generateEvent(hwc);   // Generate HW event.
                    //Wait switch to be closed
                    LTXC::Cosmos::MicroSecDelay::wait(500); //stable wait, but could be optimized
                }
            }

            VI_DIAGS().RegWrite(mypins,WAVE_CONFIG, WAVE_CONFIG_START_WAVE_WE);                             //Stop The Wave

            VI_DIAGS().RegWrite(mypins,TSU_LB_CSR, TSU_LB_CSR_EN_WE | (0 << TSU_LB_CSR_EN_OFFSET));         //Stop recording manual

            //Verify the Wave
            int Pin_No=0;
            DCVSelectMode(SELECT_SERIAL);
            while(DCVSelectNextPins(mypins))
            {
                //Verify if the number of Time Stamps is correct
                measResult = VI_DIAGS().RegRead(mypins, TSU_LB_CAPT_ADDR, 8);
                for (ptr=0; ptr<mypins.GetNumPins(); ptr++)
                {
                    if (measResult[SITE_1][ptr] != 8)
                    {
                        measPassFail[SITE_1][GetPinMLIndex(mypins[ptr])]=1.0;
                        if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])] > 0)
                        {
                            std::cout << "Not enough timestamps found" << std::endl;
                            std::cout << "  No Timestamps Found:" << std::hex << measResult[SITE_1][ptr] << std::endl;
                            --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])];
                        }
                     }
                }

                if (Trig_Src==8)
                {
                    VI_DIAGS().RegWrite(mypins, TSU_LB_ADDR, 0x00000000);

                    Read_Data = VI_DIAGS().HydrantRead(mypins, TSU_LB_MEM, 10);

                    measHighTimeValue[SITE_1][Pin_No] = ((Read_Data[SITE_1][0][2] & 0xFFFFFFF) - (Read_Data[SITE_1][0][1] & 0xFFFFFFF)) * 20e-9;
                    measLowTimeValue[SITE_1][Pin_No] = ((Read_Data[SITE_1][0][3] & 0xFFFFFFF) - (Read_Data[SITE_1][0][0] & 0xFFFFFFF)) * 20e-9;
                }
                Pin_No++;
            }

            DCVSelectMode(SELECT_PARALLEL);
            DCVSelectFirstPins(mypins);
            if (Trig_Src==8)
            {
                if( using_sim )
                {
                   measHighTimeValue = LimitHi; 
                }
                dlogPassed &= logMultiPinsResult(
                                            mypins,
                                            ++testId,
                                            measHighTimeValue,
                                            LimitHi,
                                            10e-6,
                                            DLOG::DLOG_SCALE_MILLI,
                                            DLOG::DLOG_UNIT_SEC,
                                            High_Value  );
                
                if( using_sim )
                {
                   measLowTimeValue = LimitLo; 
                }
                dlogPassed &= logMultiPinsResult(
                                            mypins,
                                            ++testId,
                                            measLowTimeValue,
                                            LimitLo,
                                            10e-6,
                                            DLOG::DLOG_SCALE_MILLI,
                                            DLOG::DLOG_UNIT_SEC,
                                            Low_Value  );
            }



        }

        VI_DIAGS().RegWrite(mypins,EVENT_TIMER, 0);   //Stop Free Running Timer

        DCVSelectMode(SELECT_PARALLEL);
        DCVSelectFirstPins(mypins);
        
        if( using_sim )
        {
           measPassFail = 0; 
        }
        
        dlogPassed &= logMultiPinsResult(
                                mypins,
                                ++testId,
                                measPassFail,
                                0,
                                0,
                                DLOG::DLOG_SCALE_NONE,
                                DLOG::DLOG_UNIT_NONE,
                                Wave_Value  );
    }
    //Look for results.
    testXSetup.releaseFolder(hwc);  // De-activate folder, release HW events usage for other tests to use.

    //Stop The Wave
    VI_DIAGS().RegWrite(mypins,FORCE_EVENTS_CONFIG, FORCE_EVENTS_CONFIG_EVNT1_EN_WE |
                                                    FORCE_EVENTS_CONFIG_EVNT1_NO_WE|
                                                    FORCE_EVENTS_CONFIG_EVNT_EN_WE |
                                                    FORCE_EVENTS_CONFIG_EVNT_NO_WE);

    // restore calibration values
    WriteDefaultCalToHardware();

    return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}
