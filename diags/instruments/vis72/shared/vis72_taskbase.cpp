/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

/////////////////////////////////////////////////////////////////////////////////////
/// \file     vis72_taskbase.cpp
/// \brief    VIS72 TaskBase. Handles the basic interface with the Unison environment
///           as well as the channel selections.
///
/////////////////////////////////////////////////////////////////////////////////////


#include <iostream>
#include <iomanip>
#include <math.h>
#include <sstream>
#include <fstream>

#include "vis72_taskbase.h"
#include "include/dev/DcvApiPmu.h"
#include "VIS72Instrument.h"
#include "SYSTEMDiag.h"
#include <stdexcept>
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstrumentTable.h"
#include "vi/support/pmvi/idriver/vis72_vi_cal_support.h"   // for cal support functions

using namespace LTXC;
using namespace LTXC::DCVAPI;
using namespace LTXC::PHX_VIS72;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;
using namespace LTXC::PHX_VIS72::SEG1;
/**
 * Constructor
 */
vis72_taskbase::vis72_taskbase()
{
//  m_TaskPins = NULL;
    m_SelectionMode = SELECT_INVALID;
    m_DcvMeter_Available = false;
    m_34401A1_Available = false;
    m_DcvMeter = NULL;
    
    DPS_FV_CONST = 5e-3;                       
    DPS_FV_VAR = 0.0;

    PVM_MV_LOW_CONST_3458A = 100e-6;
    PVM_MV_LOW_VAR_3458A = 0.0002;
    PVM_MV_LOW_CONST_34401A = 500e-6;
    PVM_MV_LOW_VAR_34401A = 0.001;
    PVM_MV_HIGH_CONST_3458A = 500e-6;
    PVM_MV_HIGH_VAR_3458A = 0.0002;
    PVM_MV_HIGH_CONST_34401A = 5.00E-04;
    PVM_MV_HIGH_VAR_34401A = 0.002;

    DPS_MV_LOW_CONST = 3.00E-03;
    DPS_MV_LOW_VAR = 0.0005;
    DPS_MV_HIGH_CONST = 2.00E-02;
    DPS_MV_HIGH_VAR = 0.0005;

    DPS_MI_5uA_CONST = 6.00E-09;
    DPS_MI_5uA_VARMV = 0.0005;
    DPS_MI_5uA_VARCM = 5.00E-10;

    DPS_MI_25uA_CONST = 4.50E-08;
    DPS_MI_25uA_VARMV = 0.00015;
    DPS_MI_25uA_VARCM = 2.50E-09;

    DPS_MI_250uA_CONST = 5.00E-07;
    DPS_MI_250uA_VARMV = 0.00015;
    DPS_MI_250uA_VARCM = 2.50E-08;

    DPS_MI_2m5A_CONST = 4.10E-06; 
    DPS_MI_2m5A_VARMV = 0.0002;
    DPS_MI_2m5A_VARCM = 2.50E-07;

    DPS_MI_25mA_CONST = 5.00E-05;
    DPS_MI_25mA_VARMV = 0.0003;
    DPS_MI_25mA_VARCM = 2.50E-06;

    DPS_MI_500mA_CONST = 6.00E-04;
    DPS_MI_500mA_VARMV = 0.00035;
    DPS_MI_500mA_VARCM = 5.00E-05;

    DPS_MI_1A_CONST = 1.10E-03;
    DPS_MI_1A_VARMV = 0.00035;
    DPS_MI_1A_VARCM = 1.00E-04; 
    
    PCL_SI_MIN_1A_CONST =  5e-3;  
    PCL_SI_MIN_1A_VAR   =  0.005;  
    PCL_SI_MIN_1A_VARCM =  100e-6; 
    
    PCL_SI_MIN_200mA_CONST = 2.5e-3; 
    PCL_SI_MIN_200mA_VAR   = 0.005;  
    PCL_SI_MIN_200mA_VARCM = 200e-6; 
    
    PCL_SI_PLUS_200mA_CONST =   2.5e-3; 
    PCL_SI_PLUS_200mA_VAR   =   0.005;  
    PCL_SI_PLUS_200mA_VARCM =   100e-6; 
    
    PCL_MI_1A_CONST = 5e-3;   
    PCL_MI_1A_VAR   = 0.005;  
    PCL_MI_1A_VARCM = 240e-6; 
    
    PCL_MI_200mA_CONST  = 2.5e-3; 
    PCL_MI_200mA_VAR    = 0.005;  
    PCL_MI_200mA_VARCM  = 240e-6; 
}

/**
 * Destructor
 */
vis72_taskbase::~vis72_taskbase()
{
    if(NULL != m_DcvMeter)
    {
        delete m_DcvMeter;
    }
}

void vis72_taskbase::Init_DMM()
{
    m_DcvMeter_Available = false;
    m_34401A1_Available = false;

    if(NULL == m_DcvMeter)
    {
        m_DcvMeter = new DcvMeter();
    }

    if(NULL != m_DcvMeter)
    {
        Core::Resource sysDmmRrc("SYSTEM_DMM");
        if (!sysDmmRrc.empty()) {
            m_DcvMeter_Available = true;
            // Define the Unison PinM object for the system meter.  This pin object
            // is needed for all calls to the Unison DMM driver.	
            const int GPIB_Slot(sysDmmRrc.getFirstResourceItem().getSlotId()); 
        BoolS valid;
        StringS1D dmm_hw_type = SYS.GetHardwareType(GPIB_Slot, valid);

        if(valid)
        {
            m_DcvMeter_Available = true;
            if((dmm_hw_type[0] == "DMM34401A") ||(dmm_hw_type[0] == "DMM34461A"))
            {
                m_34401A1_Available = true;
            }
        }

        }
    }
}

bool vis72_taskbase::logMultiPinsResult(
                                const UTL::PinML&                           mypins,
                                int                                         testIdNumber,
                                const UTL::FloatM1D&                        measureResults,
                                double                                      expected,
                                double                                      accuracyLimit,
                                LTXC::DCVAPI::DLOG::DLOG_SCALE_ENUM         displayScaling,
                                LTXC::DCVAPI::DLOG::DLOG_UNIT_ENUM          baseUnit,
                                std::ostringstream&                         comment,
                                int                                         numDigits,
                                LTXC::DCVAPI::DLOG::STDF_RATIO_ENUM         stdfRatio
                            ) const
{
    bool dlogPassed = true;

    int i = 0;

    char commandBuf[ 100 ];
    std::string command = comment.str();
    strcpy( commandBuf, command.c_str());
    utl_IPinML ipins = UTL_GetInternalPinML(mypins);

    for( utl_IPinMLIter pinIter = ipins.Begin(); !pinIter.End(); ++pinIter, ++i)
    {
        //we don't use the PVM, so all measurements need to be made sequential
        int slot = (*pinIter).GetBoardSlot();
        int chan = (*pinIter).GetBoardChannel();

        dlogPassed &= DLOG::DLog(
            testIdNumber,
            slot ,
            chan,
            measureResults[ SITE_1 ][ i ],  //measured result always single site
            expected,                         // expected value
            expected - accuracyLimit, expected + accuracyLimit,   // lower & upper limits calculation
            displayScaling,
            baseUnit,
            commandBuf,
            numDigits,
            stdfRatio );
    }
    /* clear the std::ostringstream */
    comment.str("");
    return dlogPassed;
}

bool vis72_taskbase::logMultiPinsResult(
                                const UTL::PinML&                           mypins,
                                int                                         testIdNumber,
                                const UTL::FloatM1D&                        measureResults,
                                double                                      expected,
                                double                                      accuracyLimit,
                                LTXC::DCVAPI::DLOG::DLOG_SCALE_ENUM         displayScaling,
                                LTXC::DCVAPI::DLOG::DLOG_UNIT_ENUM          baseUnit,
                                const char*                                 comment,
                                int                                         numDigits,
                                LTXC::DCVAPI::DLOG::STDF_RATIO_ENUM         stdfRatio
                            ) const
{
    bool dlogPassed = true;

    int i = 0;
    utl_IPinML ipins = UTL_GetInternalPinML(mypins);

    for( utl_IPinMLIter pinIter = ipins.Begin(); !pinIter.End(); ++pinIter, ++i)
    {
        //we don't use the PVM, so all measurements need to be made sequential
        int slot = (*pinIter).GetBoardSlot();
        int chan = (*pinIter).GetBoardChannel();

        dlogPassed &= DLOG::DLog(
            testIdNumber,
            slot,
            chan,
            measureResults[ SITE_1 ][ i ],  //measured result always single site
            expected,                         // expected value
            expected - accuracyLimit, expected + accuracyLimit,   // lower & upper limits calculation
            displayScaling,
            baseUnit,
            comment,
            numDigits,
            stdfRatio );
    }

    return dlogPassed;
}

unsigned int vis72_taskbase::getTHCtlForSlot(int slot) 
{ 
   LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
   int module;
   translator.systemSlot2physicalCageSlot(slot, module);
   return translator.physicalCageSlot2systemSlot(module, 30);
} 

VIS72_DCVMETER vis72_taskbase::getDMMAvailable()
{
    if(!m_DcvMeter_Available)
    {
        return DCVMETER_NONE;
    }
    else
    {
        if(m_34401A1_Available)
        {
            return DCVMETER_34401A1;
        }
        else
        {
            // for the time being assume that if the is a DMM but its not the 34401, then its the 3458
            return DCVMETER_3458A;
        }
    }
}

/**
 * InitParams is intended for initializing task data, such as characterization
 * parameters.  It is called once per session.
 */
void vis72_taskbase::InitParams(const utl_IPinML& Pins)
{
}

/**
 * Setup is intended for initializing hardware. It is called once per task execution.
 * Note that the there is no pin selection available in Cleanup()
 */
void vis72_taskbase::TaskSetup(const utl_IPinML& Pins)
{
}

/**
 * Execute is the "meat" of the task.  This is where measurements are made,
 * and results are datalogged. In case of the vis72_taskbase, Unison will always call thuis function first.
 * This specific Execure function will call the RunTask function in which the vis72 tasks should be implemented.
 * It is possible to override the Execute functions,
 * but this means that the functions in the vis72_taskbase should not be used at all anymore.
 *
 * @param iPins the channel selection made by the user
 * @return PASS/FAIL
 */
LTXC::DCVAPI::DiagStatus vis72_taskbase::Execute(const utl_IPinML& iPins)
{
    m_TaskPins = iPins;
    m_SelectionMode = SELECT_INVALID;
    LTXC::DCVAPI::DiagStatus status;

    // select all channels by default
    DCVSelectMode(SELECT_PARALLEL);
    // directly initialize the VI with all pins selected
    FullInitialize();
    
    // get limits from xml
    retrieveTaskLimits();

    // Call the RunTask implemented by the diagnostics
    if(0 < m_TaskPins.GetNumPins())
    {
        status = RunTask();
    }
    else
    {
        status = DIAGSTATUS_ERROR;
    }

    DCVSelectMode(SELECT_INVALID);
    
    return status;
}

/**
 * Cleanup is intended for restoring hardware state after task execution.
 * It is called after Execute(), even if Execute() (RunTask()) returns early due to an
 * exception condition. Note that the there is no pin selection available in Cleanup()
 */
void vis72_taskbase::TaskCleanup(const utl_IPinML& iPins)
{
    m_TaskPins = iPins;
    PinML pins;
    
    DCVSelectMode( SELECT_PER_BOARD );

    FullInitialize();
    
    while( DCVSelectNextPins(pins) )
    {
        if(DMMValid())
        {
            DMM().DisconnectDVM( (*UTL_GetInternalPinML(pins).Begin()).GetBoardSlot() );
        }
        
        /*always disconnect cal_relay/photo_relay */
        int boardRelays = ( VIS72::VI::REL_PVM_BYPASS | VIS72::VI::REL_CAL_PHOTO );
        boardRelays |= ( VIS72::VI::REL_CON_LS_GND | VIS72::VI::REL_VI_BYPASS );


        int calRelays = ( VIS72::VI::REL_CON_GRP1_SNS | VIS72::VI::REL_CON_GRP2_SNS | VIS72::VI::REL_CON_GRP3_SNS );
        calRelays |= ( VIS72::VI::REL_CON_CAL_SNS | VIS72::VI::REL_CON_CAL_FRC );
        calRelays |= ( VIS72::VI::REL_CON_BHF_SHF | VIS72::VI::REL_CON_BHS_SHS |
                    VIS72::VI::REL_CON_BLF_SLF | VIS72::VI::REL_CON_BLS_SLS |
                    VIS72::VI::REL_CON_BHG_SHG);

        calRelays |=  ( VIS72::VI::REL_CON_RES_500_mOHM | VIS72::VI::REL_CON_RES_1_OHM | VIS72::VI::REL_CON_RES_100_OHM
                  | VIS72::VI::REL_CON_RES_1_KOHM | VIS72::VI::REL_CON_RES_10_KOHM  | VIS72::VI::REL_CON_RES_100_KOHM
                  | VIS72::VI::REL_CON_RES_500_KOHM  | VIS72::VI::REL_CON_CAP | VIS72::VI::REL_CON_RES_HIZ );

        SetBoardRelay( pins, (VIS72::VI::VIS72_BOARD_RELAYS)( boardRelays ), false );
        SetCalibrationRelay( pins, (VIS72::VI::VIS72_CALIBRATION_RELAYS) ( calRelays ), false );

        //open-time of the relais-contacts
        TIME.Wait( RELAY_RELEASE_TIME );
    }
}


/**
 * UpdateCharParams is called when the user edits characterization parameter
 * values in the SMC+ GUI.  No implementation is required, even if your
 * diagnostic uses char params.  It can be used for cases which require
 * parameter validation.
 */
void vis72_taskbase::UpdateCharParams(const utl_IPinML& Pins)
{

}
/**
 * Set the mode on which the channel selections are based.
 * Possible options:
 * <BR>- SELECT_PARALLEL - select all available channels in parallel
 * <BR>- SELECT_SERIAL - go through all the available channels 1 by 1
 * <BR>- SELECT_PER_CALSEGMENT - split up the selection to select 1 channel per calsegment
 * <BR>- SELECT_PER_PVM - split up the selection to select 1 channel per pvm
 * <BR>- SELECT_PER_PCL - split up the selection to select 1 channel per pcl
 * <BR>- SELECT_PER_BOARD - split up the selection to select 1 channel per board
 * <BR>- SELECT_EVEN_ODD - split up the selection to select all even or odd channels
 * <BR>- SELECT_PER_PVM_PER_BOARD - split up the selection to select 1 channel per pvm per board
 * <BR>- SELECT_PER_SEGBUS - split up the selection to select 1 channel per Segbus per board
 * <BR>- SELECT_INVALID - invalidates the selection
 * <BR>- SELECT_PARALLEL_PER_BOARD - select all available channels in parallel per board
 * <BR>- SELECT_PER_SEGBUS_PER_BOARD - split up the selection to select 1 channel per segbus per board
 * <BR>- SELECT_FIRST_PVM_MODULE_CHANNELS_PER_BOARD- selects 1 channel of each physical PVM-MODULE per board
 * <BR>
 * Selecting the same mode twice will only restart the selection
 *
 * @param mode the channel selection mode
 * @see VIS72_DCVTASK_SELECTION_MODE
 * @see getDCVSelectMode
 * @see DCVSelectFirstChannel
 * @see DCVSelectNextChannel
 */
void vis72_taskbase::DCVSelectMode(VIS72_DCVTASK_SELECTION_MODE mode)
{
    // nothing to do
    if(m_SelectionMode == mode)
    {
        // restart current selection again
        if(!m_SelectionPins.empty())
        {
            m_iter_SelectionPins = m_SelectionPins.begin();
        }
        else
        {
            m_iter_SelectionPins = m_SelectionPins.end();
        }
        return;
    }

    // update to the new mode
    m_SelectionMode = mode;
    // clear the current selections
    m_SelectionPins.clear();

    //nothing to work with, set mode to invalid and return
    if(0 == DCVTaskPins().GetNumPins())
    {
        m_SelectionMode = SELECT_INVALID;
        return;
    }

    // get individual groups
    std::set<int> slots;
    int maxslotnr = -1;
    for (utl_IPinMLIter ipinIter = DCVTaskPins().Begin(); !ipinIter.End(); ++ipinIter)
    {
        int slotnr = (*ipinIter).GetBoardSlot();
        if(slotnr > maxslotnr)
        {
            maxslotnr = slotnr;
        }
        if(slots.find(slotnr) == slots.end())
        {
            slots.insert(slotnr);
        }
    }

    switch(mode)
    {
        case SELECT_PARALLEL:
        {
            // just grab all available pins
            m_SelectionPins.push_back(UTL_GetPinMLFromPgid(DCVTaskPins().GetPgid()));
            break;
        }
        case SELECT_SERIAL:
        {
            // add each pin individually
            for (utl_IPinMLIter ipinIter = DCVTaskPins().Begin(); !ipinIter.End(); ++ipinIter)
            {
                m_SelectionPins.push_back(UTL_GetPinMLFromPgid((*ipinIter).GetPgid()));
            }
            break;
        }
        case SELECT_PER_CALSEGMENT:
        {
            const int NR_OF_GROUPS = 24;
            ArrayOfPinML pin_arr(NR_OF_GROUPS);
            ArrayOfPinML sel_arr[maxslotnr+1];
            int index;

            // get individual groups
            for (utl_IPinMLIter ipinIter = DCVTaskPins().Begin(); !ipinIter.End(); ++ipinIter)
            {
                int slotnr = (*ipinIter).GetBoardSlot();
                index = (int)(((*ipinIter).GetBoardChannel()) / NR_OF_GROUPS);
                if((index + 1) > sel_arr[slotnr].GetSize())
                {
                    sel_arr[slotnr].Resize(index + 1);
                }
                sel_arr[slotnr][index] += UTL_GetPinMLFromPgid((*ipinIter).GetPgid());
            }

            // get pins from the individual groups
            for(int slotnr = 0; slotnr < (maxslotnr+1); ++slotnr)
            {
                if(0 != sel_arr[slotnr].GetSize())
                {
                    for(index = 0; index < sel_arr[slotnr].GetSize(); ++index)
                    {
                        int group_index = 0;
                        for (PinMLIter pinIter = sel_arr[slotnr][index].Begin(); !pinIter.End(); ++pinIter, ++group_index)
                        {
                            pin_arr[group_index] += (*pinIter);
                        }
                    }
                }
            }

            // insert the created PinML's into the selection vector
            for(index = 0; index < NR_OF_GROUPS; ++index)
            {
                if(pin_arr[index].ValidGroup())
                {
                    m_SelectionPins.push_back(pin_arr[index]);
                }
            }
            break;
        }
        case SELECT_PER_PVM:
        {
            const int NR_OF_GROUPS = 8;
            ArrayOfPinML pin_arr(NR_OF_GROUPS);
            ArrayOfPinML sel_arr[maxslotnr+1];
            int index;

            // get individual groups
            for (utl_IPinMLIter ipinIter = DCVTaskPins().Begin(); !ipinIter.End(); ++ipinIter)
            {
                int slotnr = (*ipinIter).GetBoardSlot();
                index = (int)(((*ipinIter).GetBoardChannel()) / NR_OF_GROUPS);
                if((index + 1) > sel_arr[slotnr].GetSize())
                {
                    sel_arr[slotnr].Resize(index + 1);
                }
                sel_arr[slotnr][index] += UTL_GetPinMLFromPgid((*ipinIter).GetPgid());
            }

            // get pins from the individual groups
            for(int slotnr = 0; slotnr < (maxslotnr+1); ++slotnr)
            {
                if(0 != sel_arr[slotnr].GetSize())
                {
                    for(index = 0; index < sel_arr[slotnr].GetSize(); ++index)
                    {
                        int group_index = 0;
                        for (PinMLIter pinIter = sel_arr[slotnr][index].Begin(); !pinIter.End(); ++pinIter, ++group_index)
                        {
                            pin_arr[group_index] += (*pinIter);
                        }
                    }
                }
            }

            // insert the created PinML's into the selection vector
            for(index = 0; index < NR_OF_GROUPS; ++index)
            {
                if(pin_arr[index].ValidGroup())
                {
                    m_SelectionPins.push_back(pin_arr[index]);
                }
            }
            break;
        }
        case SELECT_PER_PCL:
        {
            const int NR_OF_GROUPS = 4;
            ArrayOfPinML pin_arr(NR_OF_GROUPS);
            ArrayOfPinML sel_arr[maxslotnr+1];
            int index;
            
            // get individual groups
            for (utl_IPinMLIter ipinIter = DCVTaskPins().Begin(); !ipinIter.End(); ++ipinIter)
            {
                int slotnr = (*ipinIter).GetBoardSlot();
                index = (int)(((*ipinIter).GetBoardChannel()) / ( NR_OF_GROUPS * 2 ));
                index *= 2;
                index += (int) (((*ipinIter).GetBoardChannel()) % 2 );
                if((index + 1) > sel_arr[slotnr].GetSize())
                {
                    sel_arr[slotnr].Resize(index + 1);
                }
                sel_arr[slotnr][index] += UTL_GetPinMLFromPgid((*ipinIter).GetPgid());

            }

            // get pins from the individual groups
            for(int slotnr = 0; slotnr < (maxslotnr+1); ++slotnr)
            {
                if(0 != sel_arr[slotnr].GetSize())
                {
                    for(index = 0; index < sel_arr[slotnr].GetSize(); ++index)
                    {
                        int group_index = 0;
                        for (PinMLIter pinIter = sel_arr[slotnr][index].Begin(); !pinIter.End(); ++pinIter, ++group_index)
                        {
                            pin_arr[group_index] += (*pinIter);
                        }
                    }
                }
            }

            // insert the created PinML's into the selection vector
            for(index = 0; index < NR_OF_GROUPS; ++index)
            {
                if(pin_arr[index].ValidGroup())
                {
                    m_SelectionPins.push_back(pin_arr[index]);
                }
            }
            break;
        }
        case SELECT_PER_BOARD:
        {
            const int NR_OF_GROUPS = 72;
            ArrayOfPinML pin_arr(NR_OF_GROUPS);
            int index;

            // fill the PinML array based on the channelnumber % 8
            for (utl_IPinMLIter ipinIter = DCVTaskPins().Begin(); !ipinIter.End(); ipinIter++)
            {
                index = (int)(((*ipinIter).GetBoardChannel()) % NR_OF_GROUPS);
                pin_arr[index] += UTL_GetPinMLFromPgid((*ipinIter).GetPgid());
            }  // for ipinIter

            // insert the created PinML's into the selection vector
            for(index = 0; index < NR_OF_GROUPS; ++index)
            {
                if(pin_arr[index].ValidGroup())
                {
                    m_SelectionPins.push_back(pin_arr[index]);
                }
            }
            break;
        }
        case SELECT_EVEN_ODD:
        {
            const int NR_OF_GROUPS = 2;
            ArrayOfPinML pin_arr(NR_OF_GROUPS);
            int index;

            // fill the PinML array based on the channelnumber % 24
            for (utl_IPinMLIter ipinIter = DCVTaskPins().Begin(); !ipinIter.End(); ipinIter++)
            {
                index = (int)(((*ipinIter).GetBoardChannel()) % NR_OF_GROUPS);
                pin_arr[index] += UTL_GetPinMLFromPgid((*ipinIter).GetPgid());
            }  // for ipinIter

            // insert the created PinML's into the selection vector
            for(index = 0; index < NR_OF_GROUPS; ++index)
            {
                if(pin_arr[index].ValidGroup())
                {
                    m_SelectionPins.push_back(pin_arr[index]);
                }
            }
            break;
        }
        case SELECT_PER_PVM_PER_BOARD:
        {
            const int NR_OF_GROUPS = 8;
            ArrayOfPinML sel_arr[maxslotnr+1];
            PinML pins;
            int index;

            // get individual groups
            for (utl_IPinMLIter ipinIter = DCVTaskPins().Begin(); !ipinIter.End(); ++ipinIter)
            {
                int slotnr = (*ipinIter).GetBoardSlot();
                index = (int)(((*ipinIter).GetBoardChannel()) / NR_OF_GROUPS);
                if((index + 1) > sel_arr[slotnr].GetSize())
                {
                    sel_arr[slotnr].Resize(index + 1);
                }
                sel_arr[slotnr][index] += UTL_GetPinMLFromPgid((*ipinIter).GetPgid());
            }

            // get pins from the individual groups
            for(int slotnr = 0; slotnr < (maxslotnr+1); ++slotnr)
            {
                if(0 != sel_arr[slotnr].GetSize())
                {
                    for(index = 0; index < sel_arr[slotnr].GetSize(); ++index)
                    {
                        if(0 < sel_arr[slotnr][index].GetNumPins())
                        {   // if not an empty group, get the first selected pin
                            pins += (*sel_arr[slotnr][index].Begin());
                        }
                    }
                    if(pins.ValidGroup())
                    {
                        m_SelectionPins.push_back(pins);
                    }
                    pins.Clear();
                }
            }
            break;
        }
        case SELECT_GANG_2:
        case SELECT_GANG_4:
        case SELECT_GANG_8:
        case SELECT_GANG_16:
        {
            int gang;
            if (mode!=SELECT_GANG_16)
            {
                gang = pow(2, ((mode+1)-SELECT_GANG_2));
            }
            else
            {
                gang = 24;
            }
            const int NR_OF_GROUPS = (24 / gang);
            ArrayOfPinML pin_arr(NR_OF_GROUPS);
            int index;

            // fill the PinML array based on the channelnumber % 2
            for (utl_IPinMLIter ipinIter = DCVTaskPins().Begin(); !ipinIter.End(); ipinIter++)
            {
                if ((int)(((*ipinIter).GetBoardChannel()) % gang) == 0)
                {
                    index = (int)((((*ipinIter).GetBoardChannel()) % 24) / gang);
                    pin_arr[index] += UTL_GetPinMLFromPgid((*ipinIter).GetPgid());
                }
            }  // for ipinIter

            // insert the created PinML's into the selection vector
            for(index = 0; index < NR_OF_GROUPS; ++index)
            {
                if(pin_arr[index].ValidGroup())
                {
                    m_SelectionPins.push_back(pin_arr[index]);
                }
            }
            break;
        }

        case SELECT_PER_SEGBUS:
        {
            const int NR_OF_GROUPS = 40;
            ArrayOfPinML pin_arr(NR_OF_GROUPS);
            ArrayOfPinML sel_arr[maxslotnr+1];
            int index;

            // get individual groups
            for (utl_IPinMLIter ipinIter = DCVTaskPins().Begin(); !ipinIter.End(); ++ipinIter)
            {
                int slotnr = (*ipinIter).GetBoardSlot();
                index = (int)(((*ipinIter).GetBoardChannel()) / NR_OF_GROUPS);
                if((index + 1) > sel_arr[slotnr].GetSize())
                {
                    sel_arr[slotnr].Resize(index + 1);
                }
                sel_arr[slotnr][index] += UTL_GetPinMLFromPgid((*ipinIter).GetPgid());
            }

            // get pins from the individual groups
            for(int slotnr = 0; slotnr < (maxslotnr+1); ++slotnr)
            {
                if(0 != sel_arr[slotnr].GetSize())
                {
                    for(index = 0; index < sel_arr[slotnr].GetSize(); ++index)
                    {
                        int group_index = 0;
                        for (PinMLIter pinIter = sel_arr[slotnr][index].Begin(); !pinIter.End(); ++pinIter, ++group_index)
                        {
                            pin_arr[group_index] += (*pinIter);
                        }
                    }
                }
            }

            // insert the created PinML's into the selection vector
            for(index = 0; index < NR_OF_GROUPS; ++index)
            {
                if(pin_arr[index].ValidGroup())
                {
                    m_SelectionPins.push_back(pin_arr[index]);
                }
            }
            break;
         }
        case SELECT_PARALLEL_PER_BOARD:
        {
            ArrayOfPinML pin_arr( maxslotnr+1 );
            int index , slot;

            // fill the PinML array, afterwards each element contains the pins of one slot
            for (utl_IPinMLIter ipinIter = DCVTaskPins().Begin(); !ipinIter.End(); ipinIter++)
            {
                slot = (int)((*ipinIter).GetBoardSlot());

                if( slot < maxslotnr+1)
                {
                    pin_arr[ slot ] += UTL_GetPinMLFromPgid((*ipinIter).GetPgid());
                }

            }  // for ipinIter
            
            // insert the created PinML's into the selection vector
            for(index = 0; index < maxslotnr+1; ++index)
            {
                /* only when there are active pins present..push_back values*/
                if(pin_arr[index].ValidGroup())
                {
                    m_SelectionPins.push_back(pin_arr[index]);
                }
            }
            break;
        }
        case SELECT_PER_SEGBUS_PER_BOARD:
        {
            const int NR_OF_GROUPS = 40;
            ArrayOfPinML sel_arr[maxslotnr+1];
            PinML pins;
            int index;

            // get individual groups
            for (utl_IPinMLIter ipinIter = DCVTaskPins().Begin(); !ipinIter.End(); ++ipinIter)
            {
                int slotnr = (*ipinIter).GetBoardSlot();
                index = (int)(((*ipinIter).GetBoardChannel()) / NR_OF_GROUPS);
                if((index + 1) > sel_arr[slotnr].GetSize())
                {
                    sel_arr[slotnr].Resize(index + 1);
                }
                sel_arr[slotnr][index] += UTL_GetPinMLFromPgid((*ipinIter).GetPgid());
            }

            // get pins from the individual groups
            for(int slotnr = 0; slotnr < (maxslotnr+1); ++slotnr)
            {
                if(0 != sel_arr[slotnr].GetSize())
                {
                    for(index = 0; index < sel_arr[slotnr].GetSize(); ++index)
                    {
                        PinMLIter pinIter = sel_arr[slotnr][index].Begin(); 
                        if( !pinIter.End() )
                        {                        
                            pins += (*pinIter);
                        }
                    }
                    if( pins.ValidGroup() )
                    {
                        m_SelectionPins.push_back(pins);
                    }
                    pins.Clear();
                }
            }
            break;
        }
        case SELECT_FIRST_PVM_MODULE_CHANNELS_PER_BOARD:
        {
            const int NR_OF_GROUPS = 24;
            ArrayOfPinML sel_arr[maxslotnr+1];
            PinML pins;
            int index;

            // get individual groups
            for (utl_IPinMLIter ipinIter = DCVTaskPins().Begin(); !ipinIter.End(); ++ipinIter)
            {
                int slotnr = (*ipinIter).GetBoardSlot();
                index = (int)(((*ipinIter).GetBoardChannel()) / NR_OF_GROUPS);
                if((index + 1) > sel_arr[slotnr].GetSize())
                {
                    sel_arr[slotnr].Resize(index + 1);
                }
                sel_arr[slotnr][index] += UTL_GetPinMLFromPgid((*ipinIter).GetPgid());
            }

            // get pins from the individual groups
            for(int slotnr = 0; slotnr < (maxslotnr+1); ++slotnr)
            {
                if(0 != sel_arr[slotnr].GetSize())
                {
                    for(index = 0; index < sel_arr[slotnr].GetSize(); ++index)
                    {
                        PinMLIter pinIter = sel_arr[slotnr][index].Begin(); 
                        if( !pinIter.End() )
                        {                        
                            pins += (*pinIter);
                        }
                    }
                    if( pins.ValidGroup() )
                    {
                        m_SelectionPins.push_back(pins);
                    }
                    pins.Clear();
                }
            }
            break;
        }
    case SELECT_INVALID:
        break;
    default:
        break;
    }

    if(!m_SelectionPins.empty())
    {
        m_iter_SelectionPins = m_SelectionPins.begin();
    }
    else
    {
        m_iter_SelectionPins = m_SelectionPins.end();
    }
}

/**
 * Selects the first pin group based on the selection made with DCVSelectMode
 *
 * @param pins your pins selection variable. will be updated with the new selection
 * @see DCVSelectMode
 * @see DCVSelectNextPins
  * @return false if there are no valid pins to select
 */
bool vis72_taskbase::DCVSelectFirstPins(UTL::PinML& pins)
{
    // nothing to work with
    if(m_SelectionPins.empty())
    {
        return false;
    }

    // set the iterator the the first selection
    m_iter_SelectionPins = m_SelectionPins.begin();

    // update the pins variable and increment the iterator
    pins = (*m_iter_SelectionPins);
    ++m_iter_SelectionPins;

    return true;

}

/**
 * Selects the next pin group based on the selection made with DCVSelectMode
 *
 * @param pins your pins selection variable. will be updated with the new selection
 * @see DCVSelectMode
 * @see DCVSelectFirstChannel
 * @return false if there are no valid pins to select of if all the pin selections have been done
 */
bool vis72_taskbase::DCVSelectNextPins(UTL::PinML& pins)
{
    // nothing to work with
    if(m_SelectionPins.empty())
    {
        return false;
    }

    // we reached the end, reset the iterator and return false
    if(m_SelectionPins.end() == m_iter_SelectionPins)
    {
        m_iter_SelectionPins = m_SelectionPins.begin();
        return false;
    }

    // update the pins variable and increment the iterator
    pins = (*m_iter_SelectionPins);
    ++m_iter_SelectionPins;

    return true;
}

/**
 * Get the GetSlotNumber from the pinM of the given PinML
 *
 * @param pins the pins to get the SlotNumber from.
 * @return the requested SlotNumber
 */
IntS vis72_taskbase::GetSlotNumber(UTL::PinM mypin)
{
    return mypin.GetSlotNumber()[SITE_1];
}

/**
 * Get the Index from the pinM into the complete selection of the DCV task
 *
 * @param pins the pins to get the Index from.
 * @return the retrieved index
 */
IntS vis72_taskbase::GetPinMLIndex(UTL::PinM mypin)
{
     return UTL_GetPinMLFromPgid(DCVTaskPins().GetPgid()).Find(mypin);
}


double vis72_taskbase::calculateAccuracyLimitDps( double FVvalue )
{
    /* Voltage accuracy of the Force Voltage is the same over all the ranges */
    /* Voltage accuracy is +/- 5mV */
    
   return (( DPS_FV_VAR * FVvalue ) + DPS_FV_CONST );
}

double vis72_taskbase::calculateAccuracyLimitADCDps( const VIS72_RANGES &ranges, double vForce)
{
    FloatS vForceAbs = FloatS(vForce);
    vForce = MATH.Abs( vForceAbs );

    double Acc;

    if(  ranges.VOLTAGE_HIGH <= VIS72::VI::MAX_V_PVMMV0 )
    {
        Acc = DPS_MV_LOW_CONST + ( DPS_MV_LOW_VAR * vForce ); //3mV + 0.05% of expected result
    }
    else
    {
        Acc = DPS_MV_HIGH_CONST + ( DPS_MV_HIGH_VAR * vForce ); //20mV + 0.05% of expected result
    }
    return Acc;
}

double vis72_taskbase::calculateAccuracyLimitsMIDps( double currentRangeA, double iMeasure, double vForce, int gangAmount )
{
    double voltage = MATH.Abs( vForce );
    double current = MATH.Abs( iMeasure );
    double Acc;

    //to be able to go with a double into the switch. the double is converted from
    //Ampere to uA and also converted to an integer.
    int currentRangeuA = ((int) (currentRangeA * 1e6));

    //all accuracylimits starts with the currentRange multiplied with a percentage
    //all percentages are represented as x.xe-2 for example 0.1% = 0.1e-2

    switch( currentRangeuA )
    {
        case 5: //5uA
        {
            Acc  = DPS_MI_5uA_CONST;
            Acc += ( current * DPS_MI_5uA_VARMV ); // 0.050%
            Acc += ( voltage * DPS_MI_5uA_VARCM ); // 0.5 nA/V
            break;
        }
        case 25: //25uA
        {
            Acc  = DPS_MI_25uA_CONST;
            Acc += ( current * DPS_MI_25uA_VARMV ); // 0.015%
            Acc += ( voltage * DPS_MI_25uA_VARCM ); // 2.5 nA/V
            break;
        }
        case 250: //250uA
        {
            Acc  = DPS_MI_250uA_CONST;
            Acc += ( current * DPS_MI_250uA_VARMV ); // 0.015%
            Acc += ( voltage * DPS_MI_250uA_VARCM ); // 25.0 nA/V
            break;
        }
        case 2500: //2.5mA
        {
            Acc  = DPS_MI_2m5A_CONST;
            Acc += ( current * DPS_MI_2m5A_VARMV ); // 0.020%
            Acc += ( voltage * DPS_MI_2m5A_VARCM ); // 250.0 nA/V
            break;
        }
        case 25000: //25.0mA
        {
            Acc  = DPS_MI_25mA_CONST;
            Acc += ( voltage * DPS_MI_25mA_VARCM ); // 2.5 uA/V
            Acc *= gangAmount;
            Acc += ( current * DPS_MI_25mA_VARMV ); // 0.030%
            break;
        }
        case 500000: //500mA
        {
            Acc  = DPS_MI_500mA_CONST;
            Acc += ( voltage * DPS_MI_500mA_VARCM ); // 20 uA/V
            Acc *= gangAmount;
            Acc += ( current * DPS_MI_500mA_VARMV ); // 0.035%
            break;
        }
        case 1000000: //1000mA
        {
            Acc  = DPS_MI_1A_CONST;
            Acc += ( voltage * DPS_MI_1A_VARCM ); // 20 uA/V
            Acc *= gangAmount;
            Acc += ( current * DPS_MI_1A_VARMV ); // 0.035%
            break;
        }
        default:
        {
            Acc = 0; //0 should give an error
            break;
        }
    }

    return Acc;
}

void vis72_taskbase::getDPSMVRangesandAveraging( std::vector<VIS72_RANGES> &ranges )
{
    ranges.push_back( VIS72_RANGES( -2.5, 10.0, 0.0,  0.0, 10,  20 ) );
    ranges.push_back( VIS72_RANGES( -2.5, 20.0, 0.0,  0.0, 30,  40 ) );
}

void vis72_taskbase::getPVMRangesandAveraging( std::vector<VIS72_RANGES> &ranges )
{
    ranges.push_back( VIS72_RANGES( -2.5,   6.0,    0.0,  0.0,  10, 20 ) );
    ranges.push_back( VIS72_RANGES( -2.5,   20.0,   0.0,  0.0,  30, 40 ) );
}

void vis72_taskbase::getDPSRangesandAveraging( std::vector<VIS72_RANGES> &ranges  )
{
    ranges.push_back( VIS72_RANGES( -2.5,   2.5,   -0.1,    1.0,    10, 20 ) );
    ranges.push_back( VIS72_RANGES( -2.5,   6.0,    0.0,    0.5,    30, 40 ) );
    ranges.push_back( VIS72_RANGES( -2.5,   20.0,   0.0,    0.025,  15, 20 ) );
}

void vis72_taskbase::getIRangesandAveraging( std::vector<VIS72_RESISTORS_IRANGES> &ranges )
{
    //resistorsValue in Ohm,CurrentRange in A, MI averaging
    ranges.push_back( VIS72_RESISTORS_IRANGES( 500000.0,    497003.0,    -5e-6,      5e-6,      -2.5,   20.0,     10) );
    ranges.push_back( VIS72_RESISTORS_IRANGES( 100000.0,    99943.5,     -25e-6,     25e-6,     -2.5,   20.0,     30) );
    ranges.push_back( VIS72_RESISTORS_IRANGES( 10000.0,     10009.5,     -250e-6,    250e-6,    -2.5,   20.0,     15) );
    ranges.push_back( VIS72_RESISTORS_IRANGES( 1000.0,      999.8,       -2.5e-3,    2.5e-3,    -2.5,   20.0,     10)  );
    ranges.push_back( VIS72_RESISTORS_IRANGES( 100.0,       100.02,      -25e-3,     25e-3,     -2.5,   20.0,     30 ) );
    ranges.push_back( VIS72_RESISTORS_IRANGES( 1.0,         1.00021,     -100e-3,    500e-3,    -2.5,   6.0,      15  ) );
    ranges.push_back( VIS72_RESISTORS_IRANGES( 0.5,         0.500098,    -100e-3,    1000e-3,   -2.5,   2.5,      15  ) );
}

void vis72_taskbase::getPCLRangesandAveraging( std::vector<VIS72_FI_RANGES> &ranges )
{
    ranges.push_back( VIS72_FI_RANGES(  2.5,   -1.0,    -0.02,   10,     2.5,    1.0 ) );
    ranges.push_back( VIS72_FI_RANGES(  8.0,   -0.2,    -0.01,   30,     6.0,    0.5 ) );
    ranges.push_back( VIS72_FI_RANGES( -2.5,    0.2,     0.01,   15,    -2.5,   -0.1 ) );
}

double vis72_taskbase::calculateAccuracyLimitMIPcl( VIS72_FI_RANGES &ranges, double current, double vDut, int gang )
{   
    double accuracyLimit = 0;

    FloatS vCurrentAbs = FloatS(current);
    current = MATH.Abs( vCurrentAbs );
    FloatS vDutAbs = FloatS( vDut );
    vDut = MATH.Abs( vDutAbs );
    

    if( ranges.CURRENT < -0.3)
    {
        //accuracyLimit = (current / 100 * 0.5 ) + ( 0.005 + (240e-6*vDut ));
        accuracyLimit = (current * PCL_MI_1A_VAR ) + gang * ( PCL_MI_1A_CONST + ( PCL_MI_1A_VARCM * vDut ) );
    }
    else
    {
        //accuracyLimit = (current / 100 * 0.5 ) + ( 0.0025 + (120e-6*vDut ));
        accuracyLimit = (current * PCL_MI_200mA_VAR ) + gang * ( PCL_MI_200mA_CONST + ( PCL_MI_200mA_VARCM * vDut ) );
    }

    return accuracyLimit;
}

double vis72_taskbase::calculateAccuracyLimitFIPcl( VIS72_FI_RANGES &ranges, double current, double vDut, int gang )
{
    double accuracyLimit = 0;
    FloatS vCurrentAbs = FloatS(current);
    current = MATH.Abs( vCurrentAbs );
    
    FloatS vDutAbs = FloatS( vDut );
    vDut = MATH.Abs( vDutAbs );
    
    if( ranges.CURRENT < -0.3)
    {
        accuracyLimit = (current / 100 * 0.5 ) + ( 0.005 + (300e-6*vDut ));
        //accuracyLimit = (current / PCL_SI_MIN_1A_VAR ) + gang * ( PCL_SI_MIN_1A_CONST + ( PCL_SI_MIN_1A_VARCM * vDut ) );
    }
    else
    {
        accuracyLimit = (current / 100 * 0.5 ) + ( 0.0025 + (150e-6*vDut ));//0.0025 + (current / 100 * 0.5 );
        //accuracyLimit = (current / PCL_SI_MIN_200mA_VAR ) + gang * ( PCL_SI_MIN_200mA_CONST + ( PCL_SI_MIN_200mA_VARCM * vDut ) );
    }

    return accuracyLimit;
}

double vis72_taskbase::calculateAccuracyLimitPvm( VIS72_DCVMETER dcvMeter, VIS72_RANGES &ranges, double vForce )
{
    FloatS vForceAbs = FloatS(vForce);
    vForce = MATH.Abs( vForceAbs );

    double Acc;
    if( dcvMeter ==  DCVMETER_3458A )
    {
        if(  ranges.VOLTAGE_HIGH <= VIS72::VI::MAX_V_PVMMV0 )
        {
            Acc = PVM_MV_LOW_CONST_3458A + ( PVM_MV_LOW_VAR_3458A * vForce ); //100uV + 200ppm of expected result
        }
        else
        {
            Acc = PVM_MV_HIGH_CONST_3458A + ( PVM_MV_HIGH_VAR_3458A * vForce ); //500uV + 1000ppm of expected result
        }
    }
    else if ( dcvMeter == DCVMETER_34401A1 )
    {
        if(  ranges.VOLTAGE_HIGH <= VIS72::VI::MAX_V_PVMMV0 )
        {
            Acc = PVM_MV_LOW_CONST_34401A + ( PVM_MV_LOW_VAR_34401A * vForce ); //500uV + 200ppm of expected result
        }
        else
        {
            Acc = PVM_MV_HIGH_CONST_34401A + ( PVM_MV_HIGH_VAR_34401A * vForce ); //500uV + 1000ppm of expected result
        }
    }
    return Acc;
}

int vis72_taskbase::calculateTestIdDmm( VIS72_DCVMETER actualdcvMeter, const int testIdDefault, const int stepSize, const int step, const bool currentMeasurement, const bool Alternative )
{
    int testId = testIdDefault;

    int alternativeMultiplier = 1;
    if( Alternative )
    {
        alternativeMultiplier = 10;
    }

    /* determine digit "Log Results", for 3458A it is 2xxxx
     * for 34401A it is 1xxxx */
    switch( actualdcvMeter )
    {
        case DCVMETER_34401A1:
        {
            if( currentMeasurement )
            {
                testId += ( 60000 * alternativeMultiplier );
            }
            else
            {
                testId += ( 10000 * alternativeMultiplier );
            }
            break;
        }
        case DCVMETER_3458A:
        default:
        {
            if( currentMeasurement )
            {
                testId += ( 70000 * alternativeMultiplier );
            }
            else
            {
                testId += ( 20000 * alternativeMultiplier );
            }
            break;
        }
    }

    testId += stepSize * step;
    return testId;
}

int vis72_taskbase::calculateGangTestNumbers(   const VIS72_DCVMETER dmmDuringCal, const VIS72_DCVMETER dmmDuringMeas, const int stepSize, 
                                                const int step, VIS72_MEASUREMENT_TYPE measurementType, int gang )
{
    int testId = 0;
    
    if( ( DCVMETER_34401A1 == dmmDuringCal ) && ( DCVMETER_34401A1 == dmmDuringMeas ) )
    {
        testId = 100000000;
    }
    else
    if( ( DCVMETER_34401A1 == dmmDuringCal ) && ( DCVMETER_3458A == dmmDuringMeas ))
    {
        testId = 200000000;
    }
    else
    if( ( DCVMETER_3458A == dmmDuringCal ) && ( DCVMETER_34401A1 == dmmDuringMeas ))
    {
        testId = 300000000;
    }
    else
    if( ( DCVMETER_3458A == dmmDuringCal ) && ( DCVMETER_3458A == dmmDuringMeas ))
    {
        testId = 400000000;
    }

    
    switch( measurementType )
    {
        case DMM_MV:
        {
            testId += 1000;
            break;
        }
        case DPS_MI:
        {
            testId += 2000;
            break;
        }
        case CLAMP_MI:
        {
            testId += 3000;
            break;
        }
        case CLAMP_MV:
        {
            testId += 4000;
            break;
        }
        case PVM_MV:
        {
            testId += 5000;
            break;
        }
        default:
        {
            /* when not valid option is given, the testId is reset*/
            std::cout << "not a valid option is given " << std::endl;
            testId = 0;
            break;
        }
    }
    
    switch( gang )
    {
        case 1: 
        {
            //nop
            break;
        }
        case 2:
        {
            testId += 100000;
            break;
        }
        case 4:
        {
            testId += 200000;
            break;
        }
        case 8:
        {
            testId += 300000;
            break;
        }
        case 16:
        {
            testId += 400000;
            break;
        }
        default:
        {
            testId = 0;
            std::cout << "not a valid gangnumber option is given " << std::endl;
            break;
        }
    }
    testId += stepSize * step;
    
    return testId;
}

int vis72_taskbase::calculateTestIdPvm( const int testIdDefault, const int stepSize, const int step, const bool currentMeasurement, const bool Alternative )
{
    int testId = testIdDefault;

    int alternativeMultiplier = 1;

    if( Alternative )
    {
        alternativeMultiplier = 10;
    }

    /* determine digit "Log Results", for Pvm it is 3xxxx */
    /* when doing a current measurement by means of MeasV/ Rreal, it is 4xxxx */
    if( currentMeasurement )
    {
        testId += ( 40000 * alternativeMultiplier );
    }
    else
    {
        testId += ( 30000 * alternativeMultiplier );
    }

    testId += stepSize * step;

    return testId;
}

int vis72_taskbase::calculateTestIdDps( const int testIdDefault, const int stepSize, const int step, const bool currentMeasurement, const bool Alternative  )
{
    int testId = testIdDefault;

    int alternativeMultiplier = 1;
    if( Alternative )
    {
        alternativeMultiplier = 10;
    }

      /* when doing a current measurement with DPS, it is 6xxxx
       else it is 7xxxx */
    if( currentMeasurement )
    {
        testId += ( 80000 * alternativeMultiplier );
    }
    else
    {
        testId += ( 50000 * alternativeMultiplier );
    }

    testId += stepSize * step;

    return testId;
}

int vis72_taskbase::calculateTestIdPCL( const int testIdDefault, const int stepSize, const int step, const bool Alternative )
{
    int testId = testIdDefault;

    int alternativeMultiplier = 1;
    if( Alternative )
    {
        alternativeMultiplier = 10;
    }

    /* when doing a current measurement with PCL, offset is 9xxxx */
    testId += ( 90000 * alternativeMultiplier );


    testId += stepSize * step;

    return testId;
}

int vis72_taskbase::calculateDefaultTestIdOffset( VIS72_DCVMETER dcvMeterForCalibrating, int /*diagType*/ )
{
    int testId = 0;

    /* Determine digit "DMM" */
    switch( dcvMeterForCalibrating )
    {
        case DCVMETER_34401A1:
        {
            testId += 100000;
            break;
        }
        default:
            std::cout << "Unknown which meter was used during calibration, assuming A3458A" << std::endl;
            /* FALL THROUGH */
        case DCVMETER_3458A:
            // do not change the ID in this case
            break;
    }

    return testId;
}

void vis72_taskbase::GetResistorValues(const UTL::PinML& pins, const VIS72_RESINDEX resistor, const VIS72_RESSELECT select, UTL::FloatM1D& values)
{
    if(0 >= pins.GetNumPins())
    {
        COSMOS_THROW(Cosmos::RuntimeError, "taskbase::GetResistorValues() error", "Empty UTL::PinML provided");
    }

    if((0 > resistor) || ((int)VIS72::CAL::CAL_NUM_RANGES_RESISTORS <= (int)resistor))
    {
        COSMOS_THROW(Cosmos::RuntimeError, "taskbase::GetResistorValues() error", "Resistor index out of bounds");
    }

    values.Clear();
    values.Resize(pins.GetNumPins());

    if(VIS72_RES_IDEAL == select)
    {
        values = VIS72::CAL::CAL_RESISTORS_Defaultl[resistor];
        return;
    }

    if(VIS72_RES_MEAS == select)
    {
        int slot, calseg;
        UTL::RWFloatS1DIter valiter = values[SITE_1].Begin();

        utl_IPinML ipins = UTL_GetInternalPinML(pins);
        for(utl_IPinMLIter pinIter = ipins.Begin(); !pinIter.End(); ++pinIter, ++valiter)
        {
            slot = (*pinIter).GetBoardSlot();
            calseg = int((*pinIter).GetBoardChannel() / 24);
            
            int key = (slot * 1000) + (calseg * 100) + resistor;
            
            std::map<int,double>::iterator itres = m_ResistorMeasValues.find(key);
            
            if(itres == m_ResistorMeasValues.end())
            {
                COSMOS_THROW(Cosmos::RuntimeError, "taskbase::GetResistorValues() error",
                        "Requesting a measured resistor value while the resistor does not have a valid measurement");
            }
            
            if(0.0 > itres->second)
            {
                COSMOS_THROW(Cosmos::RuntimeError, "taskbase::GetResistorValues() error",
                        "Requesting a measured resistor value while the resistor does not have a valid measurement");
            }

            *valiter = itres->second;
        }
        return;
    }

    if(VIS72_RES_CAL == select)
    {
        int prev_slot = -1;
        int segbus;
        LTXC::Cosmos::ArrayOfDouble resvalues;

        UTL::RWFloatS1DIter valiter = values[SITE_1].Begin();

        utl_IPinML ipins = UTL_GetInternalPinML(pins);

        for (utl_IPinMLIter pinIter = ipins.Begin(); !pinIter.End(); ++pinIter, ++valiter)
        {
            if(prev_slot != (*pinIter).GetBoardSlot())
            {
                prev_slot = (*pinIter).GetBoardSlot();

            }

            segbus = int((*pinIter).GetBoardChannel() / 24.0);

            VIS72_VI_CAL_SUPPORT::AccessCalValues(
                    (*pinIter).GetBoardSlot(),
                    0,
                    VIS72::CAL::CAL_STRUCT_RESISTORS,
                    (VIS72::CAL::CAL_RANGE_INDEX)segbus,
                    resvalues,
                    false);

            *valiter = resvalues[resistor];
        }

        return;
    }

    COSMOS_THROW(Cosmos::RuntimeError, "taskbase::GetResistorValues() error", "Unknown option for the parameter: select");
}

void vis72_taskbase::GetMeasuredResValuesByCalSeg(int slot, int calseg, LTXC::Cosmos::ArrayOfDouble& resvalues)
{
    resvalues.resize((int)VIS72::CAL::CAL_NUM_RANGES_RESISTORS);
    for(int rid = 0; rid < (int)VIS72::CAL::CAL_NUM_RANGES_RESISTORS; ++rid)
    {
        int key = (slot * 1000) + (calseg * 100) + rid;
        std::map<int,double>::iterator itres = m_ResistorMeasValues.find(key);
        
        if(itres == m_ResistorMeasValues.end())
        {
            COSMOS_THROW(Cosmos::RuntimeError, "taskbase::GetMeasuredResValuesByCalSeg() error",
                    "Requesting a measured resistor value while the resistor does not have a valid measurement");
        }
        
        if(0.0 > itres->second)
        {
            COSMOS_THROW(Cosmos::RuntimeError, "taskbase::GetMeasuredResValuesByCalSeg() error",
                    "Requesting a measured resistor value while the resistor does not have a valid measurement");
        }

        resvalues[rid] = itres->second;
    }
}

VIS72_DCVMETER vis72_taskbase::GetDmmUsedCal(const UTL::PinML& pins)
{
    if(0 >= pins.GetNumPins())
    {
        COSMOS_THROW(Cosmos::RuntimeError, "taskbase::GetDmmUsedCal() error", "Empty UTL::PinML provided");
    }

    LTXC::Cosmos::ArrayOfDouble darr;
    utl_IPinML ipins = UTL_GetInternalPinML(pins);

    VIS72_VI_CAL_SUPPORT::AccessCalValues(
                    (*(ipins.Begin())).GetBoardSlot(),
                    (*(ipins.Begin())).GetBoardChannel(),
                    VIS72::CAL::CAL_STRUCT_DMM_USED,
                    VIS72::CAL::CAL_RANGE_DMM_USED,
                    darr,
                    false);

    return (VIS72_DCVMETER)darr[0];
}

void vis72_taskbase::WriteDefaultCalToHardware()
{
    // load default cal factors to hardware
    VIS72_VI_CAL_SUPPORT::WriteDefaultCalToHW(UTL_GetInternalPinML(UTL_GetPinMLFromPgid(DCVTaskPins().GetPgid())));
}

void vis72_taskbase::retrieveTaskLimits()
{
    double exp = 0.0; 
    double specLo = 0.0; 
    double specHi = 0.0; 
    bool retrieveXmlParams( true );
    
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("DPS_FV_CONST"            ,  DPS_FV_CONST               , specLo, specHi, 5e-3,       0.0, 0.0 );  
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("DPS_FV_VAR"              ,  DPS_FV_VAR                 , specLo, specHi, 0.0,        0.0, 0.0 );
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("PVM_MV_LOW_CONST_3458A"  ,  PVM_MV_LOW_CONST_3458A     , specLo, specHi, 100e-6,     0.0, 0.0 );
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("PVM_MV_LOW_VAR_3458A"    ,  PVM_MV_LOW_VAR_3458A       , specLo, specHi, 0.0002,     0.0, 0.0 );
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("PVM_MV_LOW_CONST_34401A" ,  PVM_MV_LOW_CONST_34401A    , specLo, specHi, 500e-6,     0.0, 0.0 );
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("PVM_MV_LOW_VAR_34401A"   ,  PVM_MV_LOW_VAR_34401A      , specLo, specHi, 0.001,      0.0, 0.0 );
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("PVM_MV_HIGH_CONST_3458A" ,  PVM_MV_HIGH_CONST_3458A    , specLo, specHi, 500e-6,     0.0, 0.0 );
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("PVM_MV_HIGH_VAR_3458A"   ,  PVM_MV_HIGH_VAR_3458A      , specLo, specHi, 0.0002,     0.0, 0.0 );
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("PVM_MV_HIGH_CONST_34401A",  PVM_MV_HIGH_CONST_34401A   , specLo, specHi, 5.00E-04,   0.0, 0.0 );
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("PVM_MV_HIGH_VAR_34401A"  ,  PVM_MV_HIGH_VAR_34401A     , specLo, specHi, 0.002,      0.0, 0.0 );
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("DPS_MV_LOW_CONST"        ,  DPS_MV_LOW_CONST           , specLo, specHi, 3.00E-03,   0.0, 0.0 );
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("DPS_MV_LOW_VAR"          ,  DPS_MV_LOW_VAR             , specLo, specHi, 0.0005,     0.0, 0.0 );
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("DPS_MV_HIGH_CONST"       ,  DPS_MV_HIGH_CONST          , specLo, specHi, 2.00E-02,   0.0, 0.0 );
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("DPS_MV_HIGH_VAR"         ,  DPS_MV_HIGH_VAR            , specLo, specHi, 0.0005,     0.0, 0.0 );
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("DPS_MI_5uA_CONST"        ,  DPS_MI_5uA_CONST           , specLo, specHi, 6.00E-09,   0.0, 0.0 );
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("DPS_MI_5uA_VARMV"        ,  DPS_MI_5uA_VARMV           , specLo, specHi, 0.0005,     0.0, 0.0 );
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("DPS_MI_5uA_VARCM"        ,  DPS_MI_5uA_VARCM           , specLo, specHi, 5.00E-10,   0.0, 0.0 );
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("DPS_MI_25uA_CONST"       ,  DPS_MI_25uA_CONST          , specLo, specHi, 4.50E-08,   0.0, 0.0 );
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("DPS_MI_25uA_VARMV"       ,  DPS_MI_25uA_VARMV          , specLo, specHi, 0.00015,    0.0, 0.0 );
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("DPS_MI_25uA_VARCM"       ,  DPS_MI_25uA_VARCM          , specLo, specHi, 2.50E-09,   0.0, 0.0 );
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("DPS_MI_250uA_CONST"      ,  DPS_MI_250uA_CONST         , specLo, specHi, 5.00E-07,   0.0, 0.0 );
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("DPS_MI_250uA_VARMV"      ,  DPS_MI_250uA_VARMV         , specLo, specHi, 0.00015,    0.0, 0.0 );
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("DPS_MI_250uA_VARCM"      ,  DPS_MI_250uA_VARCM         , specLo, specHi, 2.50E-08,   0.0, 0.0 );
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("DPS_MI_2m5A_CONST"       ,  DPS_MI_2m5A_CONST          , specLo, specHi, 4.10E-06 ,  0.0, 0.0 );
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("DPS_MI_2m5A_VARMV"       ,  DPS_MI_2m5A_VARMV          , specLo, specHi, 0.0002,     0.0, 0.0 );
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("DPS_MI_2m5A_VARCM"       ,  DPS_MI_2m5A_VARCM          , specLo, specHi, 2.50E-07,   0.0, 0.0 );
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("DPS_MI_25mA_CONST"       ,  DPS_MI_25mA_CONST          , specLo, specHi, 5.00E-05,   0.0, 0.0 );
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("DPS_MI_25mA_VARMV"       ,  DPS_MI_25mA_VARMV          , specLo, specHi, 0.0003,     0.0, 0.0 );
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("DPS_MI_25mA_VARCM"       ,  DPS_MI_25mA_VARCM          , specLo, specHi, 2.50E-06,   0.0, 0.0 );
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("DPS_MI_500mA_CONST"      ,  DPS_MI_500mA_CONST         , specLo, specHi, 6.00E-04,   0.0, 0.0 );
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("DPS_MI_500mA_VARMV"      ,  DPS_MI_500mA_VARMV         , specLo, specHi, 0.00035,    0.0, 0.0 );
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("DPS_MI_500mA_VARCM"      ,  DPS_MI_500mA_VARCM         , specLo, specHi, 2.00E-05,   0.0, 0.0 );
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("DPS_MI_1A_CONST"         ,  DPS_MI_1A_CONST            , specLo, specHi, 1.10E-03,   0.0, 0.0 );
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("DPS_MI_1A_VARMV"         ,  DPS_MI_1A_VARMV            , specLo, specHi, 0.00035,    0.0, 0.0 );
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("DPS_MI_1A_VARCM"         ,  DPS_MI_1A_VARCM            , specLo, specHi, 5.00E-05,   0.0, 0.0 );
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("PCL_SI_MIN_1A_CONST"     ,  PCL_SI_MIN_1A_CONST        , specLo, specHi, 1.10E-03,   0.0, 0.0 );
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("PCL_SI_MIN_1A_VAR"       ,  PCL_SI_MIN_1A_VAR          , specLo, specHi, 0.00035,    0.0, 0.0 );
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("PCL_SI_MIN_1A_VARCM"     ,  PCL_SI_MIN_1A_VARCM        , specLo, specHi, 1.00E-04,   0.0, 0.0 );
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("PCL_SI_MIN_200mA_CONST"  ,  PCL_SI_MIN_200mA_CONST     , specLo, specHi, 5e-3,       0.0, 0.0 );
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("PCL_SI_MIN_200mA_VAR"    ,  PCL_SI_MIN_200mA_VAR       , specLo, specHi, 0.005,      0.0, 0.0 );
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("PCL_SI_MIN_200mA_VARCM"  ,  PCL_SI_MIN_200mA_VARCM     , specLo, specHi, 100e-6,     0.0, 0.0 );
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("PCL_SI_PLUS_200mA_CONST" ,  PCL_SI_PLUS_200mA_CONST    , specLo, specHi, 2.5e-3,     0.0, 0.0 );
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("PCL_SI_PLUS_200mA_VAR"   ,  PCL_SI_PLUS_200mA_VAR      , specLo, specHi, 0.005,      0.0, 0.0 );
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("PCL_SI_PLUS_200mA_VARCM" ,  PCL_SI_PLUS_200mA_VARCM    , specLo, specHi, 200e-6,     0.0, 0.0 );
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("PCL_MI_1A_CONST"         ,  PCL_MI_1A_CONST            , specLo, specHi, 5e-3,     0.0, 0.0 );
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("PCL_MI_1A_VAR"           ,  PCL_MI_1A_VAR              , specLo, specHi, 0.005,      0.0, 0.0 );
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("PCL_MI_1A_VARCM"         ,  PCL_MI_1A_VARCM            , specLo, specHi, 240e-6,     0.0, 0.0 );
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("PCL_MI_200mA_CONST"      ,  PCL_MI_200mA_CONST         , specLo, specHi, 5e-3,       0.0, 0.0 );
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("PCL_MI_200mA_VAR"        ,  PCL_MI_200mA_VAR           , specLo, specHi, 0.005,      0.0, 0.0 );
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("PCL_MI_200mA_VARCM"      ,  PCL_MI_200mA_VARCM         , specLo, specHi, 240e-6,     0.0, 0.0 );

    if( false == retrieveXmlParams )
    {
        COSMOS_THROW(Cosmos::RuntimeError, "taskbase::retrieveTaskLimits() error", "Missing limits in XML");
    }
#if 0
    DPS_MI_1A_CONST =           1.10E-03,
    DPS_MI_1A_VARMV =           0.00035,
    DPS_MI_1A_VARCM =           2.00E-05, 
    PCL_SI_MIN_1A_CONST =       5e-3,  
    PCL_SI_MIN_1A_VAR   =       0.005,  
    PCL_SI_MIN_1A_VARCM =       100e-6, 
    PCL_SI_MIN_200mA_CONST =    2.5e-3, 
    PCL_SI_MIN_200mA_VAR   =    0.005,  
    PCL_SI_MIN_200mA_VARCM =    200e-6, 
    PCL_SI_PLUS_200mA_CONST =   2.5e-3, 
    PCL_SI_PLUS_200mA_VAR   =   0.005,  
    PCL_SI_PLUS_200mA_VARCM =   100e-6, 
    PCL_MI_1A_CONST =           5e-3,   
    PCL_MI_1A_VAR   =           0.005,  
    PCL_MI_1A_VARCM =           100e-6, 
    PCL_MI_200mA_CONST  =       2.5e-3, 
    PCL_MI_200mA_VAR    =       0.005,  
    PCL_MI_200mA_VARCM  =       200e-6, 
            
    CBIT_BYPASS_CURRENT_LIMIT = 118e-6;
    
    CAL_RESISTOR_500K = 500e3;
    CAL_RESISTOR_100K = 100e3;
    CAL_RESISTOR_10K = 10e3;
    CAL_RESISTOR_1K = 1e3;
    CAL_RESISTOR_100R = 100.0;
    CAL_RESISTOR_1R = 1.0;
    CAL_RESISTOR_0R5 = 0.5;
#endif
}

void vis72_taskbase::MeasureResistors()
{
    const VIS72::VI::VIS72_CALIBRATION_RELAYS resistors[VIS72::CAL::CAL_NUM_RANGES_RESISTORS] =
    {
        VIS72::VI::REL_CON_RES_500_KOHM,
        VIS72::VI::REL_CON_RES_100_KOHM,
        VIS72::VI::REL_CON_RES_10_KOHM,
        VIS72::VI::REL_CON_RES_1_KOHM,
        VIS72::VI::REL_CON_RES_100_OHM,
        VIS72::VI::REL_CON_RES_1_OHM,
        VIS72::VI::REL_CON_RES_500_mOHM
    };

    const DcvMeter::Measure_Range dmm_range[VIS72::CAL::CAL_NUM_RANGES_RESISTORS] =
    {
        DcvMeter::DCVM_1M_OHM,
        DcvMeter::DCVM_100K_OHM,
        DcvMeter::DCVM_10K_OHM,
        DcvMeter::DCVM_1K_OHM,
        DcvMeter::DCVM_100_OHM,
        DcvMeter::DCVM_100_OHM,
        DcvMeter::DCVM_100_OHM
    };

    // intern to extern
    const int calRelays =
        VIS72::VI::REL_CON_BHF_SHF |
        VIS72::VI::REL_CON_BHS_SHS |
        VIS72::VI::REL_CON_BLF_SLF |
        VIS72::VI::REL_CON_BLS_SLS |
        VIS72::VI::REL_CON_BHG_SHG |
        VIS72::VI::REL_CON_CAL_FRC |
        VIS72::VI::REL_CON_CAL_SNS;

    PinML pins;
    PinMLIter it_pins;
    
    DcvPmu* gpmu = new DcvPmu();

    // Initialize the DMM
    Init_DMM();
    
    // clear existing measured resistor values
    m_ResistorMeasValues.clear();

    if(DCVMETER_NONE == getDMMAvailable())
    {
        COSMOS_THROW(Cosmos::RuntimeError, "taskbase::MeasureResistors() error", "No DMM available");
    }

    DCVSelectMode(SELECT_PER_CALSEGMENT);
    DCVSelectFirstPins(pins);

    DMM().set_remote();
    DMM().SetInputResistance( 10.0E+09 );

    //1.    For each hawk-cal-segment
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    utl_IPinMLIter pinIter = ipins.Begin();
    for(it_pins = pins.Begin(); !it_pins.End(); ++it_pins, ++pinIter)
    {
        int channel_slot, calseg, gpmu_slot;
        channel_slot = (*pinIter).GetBoardSlot();
        calseg = int((*pinIter).GetBoardChannel() / 24);
        gpmu_slot = getTHCtlForSlot(channel_slot);

        if(!gpmu->is_pmu_calibrated(gpmu_slot))
        {
            std::cout << "WARNING: THCTL PMU is not calibrated! results may be inaccurate" << std::endl;
        }

        // connect the calsegment to the BP relays
        SetCalibrationRelay( *it_pins, (VIS72::VI::VIS72_CALIBRATION_RELAYS) ( calRelays ), true );

        //   1. Configure DMM in 4W-resistor mode
        DMM().ConnectDVMResistance(channel_slot, true);

        // measure R>100Ω with DMM
        // a.   For each resistor
        for(int resindex = 0; resindex < VIS72::CAL::CAL_NUM_RANGES_RESISTORS; ++resindex)
        {
            int resmapkey = (channel_slot * 1000) + (calseg * 100) + resindex;
        
            // b.   Expected resistor value > 100 Ω?
            if(100.0 < VIS72::CAL::CAL_RESISTORS_Defaultl[resindex])
            { // i.     Yes
                double meas_res;

                DMM().set_meter_config(
                        DcvMeter::DCVM_FOUR_RES,
                        dmm_range[resindex],
                        DcvMeter::DCVM_NULL_RATE,
                        1 );

                //   2. Connect DMM to resistor in 4W-resistor mode
                SetCalibrationRelay(
                        *it_pins,
                        resistors[resindex],           // resistor
                        true);

                TIME.Wait(0.010); //connect-time of the relais

                //   3. Measure resistor value
                DMM().make_meter_measurement(meas_res, VIS72::CAL::CAL_RESISTORS_Defaultl[resindex]);

                //   4. Store resistor value
                m_ResistorMeasValues[resmapkey] = meas_res;

                // disconnect the resistor again
                SetCalibrationRelay(
                        *it_pins,
                        resistors[resindex],           // resistor
                        false);

                TIME.Wait(0.010); //disconnect time of the relais
            }
            else
            {//  ii.    No
                continue;
            }
        }

        //   5. Disconnect DMM
        SetCalibrationRelay( *it_pins, (VIS72::VI::VIS72_CALIBRATION_RELAYS) ( calRelays ), false );
        DMM().DisconnectDVM(channel_slot);
        TIME.Wait(0.001); // 1 milli seconds

        // Configure DMM in MI-mode
        DMM().ConnectDVMCurrent(channel_slot);
        DMM().set_meter_config(DcvMeter::DCVM_CURRENT_DC, DcvMeter::DCVM_100_MILLI_I, DcvMeter::DCVM_NULL_RATE, 1e-5);

        // measure R<=100Ω with gpmu
        // start by setting up the gpmu and measure the 20mA current with the DMM
        const double fi_value = 0.02;
        double meas_curr;
        double meas_volt;
        double val_res;

        // Configure THCTL in FI-mode
        gpmu->init(gpmu_slot);

        // Start with current source reading. Use DMM to get accurate current source output
        // Close relays K2, K4, K27
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "R_BLF_DLF", true); // K2
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "R_BHF_DHI", true); // K4
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "R_BLF_GND", true); // K27

        // Force current with THCTL (known amount of current)
        // Force 20 mA
        gpmu->force(gpmu_slot, 1, 6.0, 16.0, fi_value, 0.1, DcvPmu::ForceCurrent);
        // Close K17
        gpmu->close_relay_cal_bus(gpmu_slot, 1);
        // Open K47, K5 that are closed under close_relay_cal_bus()
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_MLF_BLF_N", false); // K47
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_MHF_BHF_N", false); // K5
        TIME.Wait(0.001); // 1 milli seconds

        // Activate DAC value for the force
        gpmu->gate_on(gpmu_slot, 1);
        TIME.Wait(0.001); // 1 milli seconds

        // Measure current with DMM
        DMM().make_meter_measurement(meas_curr, fi_value);

        gpmu->gate_off(gpmu_slot, 1);
        TIME.Wait(0.001); // 1 milli seconds

        // Open K17
        gpmu->open_relay_cal_bus(gpmu_slot, 1);

        // Open relays K2, K4, K27
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "R_BLF_DLF", false); // K2
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "R_BHF_DHI", false); // K4
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "R_BLF_GND", false); // K27

        TIME.Wait(0.001); // 1 milli seconds
        DMM().DisconnectDVM(channel_slot);

        SetCalibrationRelay( *it_pins, (VIS72::VI::VIS72_CALIBRATION_RELAYS) ( calRelays ), true );

        DMM().ConnectDVMVoltage(channel_slot);
        DMM().set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_10_V, DcvMeter::DCVM_NULL_RATE, 1e-5);

        // Close relays K2, K41, K44, K27
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_BHS_DHF_N", true); // K41
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_BLS_DLF_N", true); // K44
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "R_BLF_GND", true); // K27

        gpmu->force(gpmu_slot, 1, 6.0, 16.0, fi_value, 0.1, DcvPmu::ForceCurrent);
        // Close K17
        gpmu->close_relay_cal_bus(gpmu_slot, 1);
        // Open K47, K5 that are closed under close_relay_cal_bus()
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_MLF_BLF_N", false); // K47
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_MHF_BHF_N", false); // K5
        // Make sure hi and lo force are not connected directly
        // Open K2, K3, K42, K43
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "R_BLF_DLF", false); // K2
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "R_BHF_DHF", false); // K3
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_BHF_DHF_N", false); // K42
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_BLF_DLF_N", false); // K43
        TIME.Wait(0.001); // 1 milli seconds

        for(int resindex = 0; resindex < VIS72::CAL::CAL_NUM_RANGES_RESISTORS; ++resindex)
        {
            if(100.0 < VIS72::CAL::CAL_RESISTORS_Defaultl[resindex])
            {
                continue;
            }
            
            int resmapkey = (channel_slot * 1000) + (calseg * 100) + resindex;

            SetCalibrationRelay( *it_pins, (VIS72::VI::VIS72_CALIBRATION_RELAYS) ( resistors[resindex] ), true );

            // Activate DAC value for the force
            gpmu->gate_on(gpmu_slot, 1);
            TIME.Wait(0.001); // 1 milli seconds

            // Measure current with DMM
            DMM().make_meter_measurement(meas_volt, fi_value * VIS72::CAL::CAL_RESISTORS_Defaultl[resindex]);
            val_res = meas_volt / meas_curr;
            
            // Store the resistor value
            m_ResistorMeasValues[resmapkey] = val_res;

            gpmu->gate_off(gpmu_slot, 1);
            SetCalibrationRelay( *it_pins, (VIS72::VI::VIS72_CALIBRATION_RELAYS) ( resistors[resindex] ), false );
            TIME.Wait(0.001); // 1 milli seconds
        }

        // Open K17
        gpmu->open_relay_cal_bus(gpmu_slot, 1);

        TIME.Wait(0.001); // 1 milli seconds
        // Open relays K2, K41, K44, K27
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_BHS_DHF_N", false); // K41
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_BLS_DLF_N", false); // K44
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "R_BLF_GND", false); // K27

        SetCalibrationRelay( *it_pins, (VIS72::VI::VIS72_CALIBRATION_RELAYS) ( calRelays ), false );

        DMM().DisconnectDVM(channel_slot);
        
        // reinit the gpmu to get it in a default save state
        gpmu->init(gpmu_slot);
    }
    
    delete gpmu;
}

/**
 * Open or close a calibration relay on the board
 * More then one relay can be close at a time, but only if the enums are OR'ed together
 * Adding the enums together will result in an error
 *
 * @param iPins pin selection
 * @param relays relays to close
 * @param close true for close, false for open
 */
void vis72_taskbase::SetCalibrationRelay(const UTL::PinML& pins,const VIS72::VI::VIS72_CALIBRATION_RELAYS& relays, const bool& relclose)
{
    VI_DIAGS().SetCalibrationRelay(pins, relays, relclose);
}

/**
 * Open or close a board relay (non calibration relay)
 * More then one relay can be close at a time, but only if the enums are OR'ed together
 * Adding the enums together will result in an error
 *
 * @param pins pin selection
 * @param relays relays to close
 * @param close true for close, false for open
 */
void vis72_taskbase::SetBoardRelay(const UTL::PinML& pins,const VIS72::VI::VIS72_BOARD_RELAYS& relays, const bool& relclose)
{
    VI_DIAGS().SetBoardRelay(pins, relays, relclose);
}



/**
 * Dump relevant registers to standard output
 * @param pins
 */
void vis72_taskbase::dumpRegisters( const PinML &pins )
{
    DUMP_REGISTER registerArray[] = {

      { FPGA_BUILD_DATE, "FPGA_BUILD_DATE", false},
      { FPGA_STATUS, "FPGA_STATUS", false},
      { RESET_AD5560, "RESET_AD5560", false},
      { DPS_ALARM_1, "DPS_ALARM_1", false},
      { DPS_ALARM_2, "DPS_ALARM_2", false},
      { PCL_ALARM, "PCL_ALARM", false},
      { EVENT_TIMER, "EVENT_TIMER", false},
      { TEST_REG, "TEST_REG", false},
      { DPS_ADC_CONFIG, "DPS_ADC_CONFIG", false},
      { PCL_ADC_CONFIG, "PCL_ADC_CONFIG", false},
      { DDR_SOURCE_POINTER, "DDR_SOURCE_POINTER", false},
      { DDR_STATUS, "DDR_STATUS", false},
      { SOURCE_MEMORY_DATA, "SOURCE_MEMORY_DATA", false},
      { DDR_CAPTURE_POINTER, "DDR_CAPTURE_POINTER", false},
      { CAPTURE_MEMORY_DATA, "CAPTURE_MEMORY_DATA", false},
      { AD5560_NOP, "AD5560_NOP", true },
      { AD5560_SYS_CTRL, "AD5560_SYS_CTRL", true },
      { AD5560_DPS_REG1, "AD5560_DPS_REG1", true },
      { AD5560_DPS_REG2, "AD5560_DPS_REG2", true },
      { AD5560_COMP_REG1, "AD5560_COMP_REG1", true },
      { AD5560_COMP_REG2, "AD5560_COMP_REG2", true },
      { AD5560_DIAG_REG, "AD5560_DIAG_REG", true },
      { AD5560_FIN_DAC_X1, "AD5560_FIN_DAC_X1", true },
      { AD5560_FIN_DAC_M, "AD5560_FIN_DAC_M", true },
      { AD5560_FIN_DAC_C, "AD5560_FIN_DAC_C", true },
      { AD5560_OFFSET_DAC_X, "AD5560_OFFSET_DAC_X", true },
      { AD5560_OSD_DAC_X, "AD5560_OSD_DAC_X", true },
      { AD5560_CLL_DAC_X1, "AD5560_CLL_DAC_X1", true },
      { AD5560_CLL_DAC_M, "AD5560_CLL_DAC_M", true },
      { AD5560_CLL_DAC_C, "AD5560_CLL_DAC_C", true },
      { AD5560_CLH_DAC_X1, "AD5560_CLH_DAC_X1", true },
      { AD5560_CLH_DAC_M, "AD5560_CLH_DAC_M", true },
      { AD5560_CLH_DAC_C, "AD5560_CLH_DAC_C", true },
      { AD5560_CPL_DAC_X1_5UA, "AD5560_CPL_DAC_X1_5UA", true },
      { AD5560_CPL_DAC_M_5UA, "AD5560_CPL_DAC_M_5UA", true },
      { AD5560_CPL_DAC_C_5UA, "AD5560_CPL_DAC_C_5UA", true },
      { AD5560_CPL_DAC_X1_25UA, "AD5560_CPL_DAC_X1_25UA", true },
      { AD5560_CPL_DAC_M_25UA, "AD5560_CPL_DAC_M_25UA", true },
      { AD5560_CPL_DAC_C_25UA, "AD5560_CPL_DAC_C_25UA", true },
      { AD5560_CPL_DAC_X1_250UA, "AD5560_CPL_DAC_X1_250UA", true },
      { AD5560_CPL_DAC_M_250UA, "AD5560_CPL_DAC_M_250UA", true },
      { AD5560_CPL_DAC_C_250UA, "AD5560_CPL_DAC_C_250UA", true },
      { AD5560_CPL_DAC_X1_2_5MA, "AD5560_CPL_DAC_X1_2_5MA", true },
      { AD5560_CPL_DAC_M_2_5MA, "AD5560_CPL_DAC_M_2_5MA", true },
      { AD5560_CPL_DAC_C_2_5MA, "AD5560_CPL_DAC_C_2_5MA", true },
      { AD5560_CPL_DAC_X1_25MA, "AD5560_CPL_DAC_X1_25MA", true },
      { AD5560_CPL_DAC_M_25MA, "AD5560_CPL_DAC_M_25MA", true },
      { AD5560_CPL_DAC_C_25MA, "AD5560_CPL_DAC_C_25MA", true },
      { AD5560_CPL_DAC_X1_EXT_R2, "AD5560_CPL_DAC_X1_EXT_R2", true },
      { AD5560_CPL_DAC_M_EXT_R2, "AD5560_CPL_DAC_M_EXT_R2", true },
      { AD5560_CPL_DAC_C_EXT_R2, "AD5560_CPL_DAC_C_EXT_R2", true },
      { AD5560_CPL_DAC_X1_EXT_R1, "AD5560_CPL_DAC_X1_EXT_R1", true },
      { AD5560_CPL_DAC_M_EXT_R1, "AD5560_CPL_DAC_M_EXT_R1", true },
      { AD5560_CPL_DAC_C_EXT_R1, "AD5560_CPL_DAC_C_EXT_R1", true },
      { AD5560_CPH_DAC_X1_5UA, "AD5560_CPH_DAC_X1_5UA", true },
      { AD5560_CPH_DAC_M_5UA, "AD5560_CPH_DAC_M_5UA", true },
      { AD5560_CPH_DAC_C_5UA, "AD5560_CPH_DAC_C_5UA", true },
      { AD5560_CPH_DAC_X1_25UA, "AD5560_CPH_DAC_X1_25UA", true },
      { AD5560_CPH_DAC_M_25UA, "AD5560_CPH_DAC_M_25UA", true },
      { AD5560_CPH_DAC_C_25UA, "AD5560_CPH_DAC_C_25UA", true },
      { AD5560_CPH_DAC_X1_250UA, "AD5560_CPH_DAC_X1_250UA", true },
      { AD5560_CPH_DAC_M_250UA, "AD5560_CPH_DAC_M_250UA", true },
      { AD5560_CPH_DAC_C_250UA, "AD5560_CPH_DAC_C_250UA", true },
      { AD5560_CPH_DAC_X1_2_5MA, "AD5560_CPH_DAC_X1_2_5MA", true },
      { AD5560_CPH_DAC_M_2_5MA, "AD5560_CPH_DAC_M_2_5MA", true },
      { AD5560_CPH_DAC_C_2_5MA, "AD5560_CPH_DAC_C_2_5MA", true },
      { AD5560_CPH_DAC_X1_25MA, "AD5560_CPH_DAC_X1_25MA", true },
      { AD5560_CPH_DAC_M_25MA, "AD5560_CPH_DAC_M_25MA", true },
      { AD5560_CPH_DAC_C_25MA, "AD5560_CPH_DAC_C_25MA", true },
      { AD5560_CPH_DAC_X1_EXT_R2, "AD5560_CPH_DAC_X1_EXT_R2", true },
      { AD5560_CPH_DAC_M_EXT_R2, "AD5560_CPH_DAC_M_EXT_R2", true },
      { AD5560_CPH_DAC_C_EXT_R2, "AD5560_CPH_DAC_C_EXT_R2", true },
      { AD5560_CPH_DAC_X1_EXT_R1, "AD5560_CPH_DAC_X1_EXT_R1", true },
      { AD5560_CPH_DAC_M_EXT_R1, "AD5560_CPH_DAC_M_EXT_R1", true },
      { AD5560_CPH_DAC_C_EXT_R1, "AD5560_CPH_DAC_C_EXT_R1", true },
      { AD5560_CPL_DAC_X1, "AD5560_CPL_DAC_X1", true },
      { AD5560_CPL_DAC_M, "AD5560_CPL_DAC_M", true },
      { AD5560_CPL_DAC_C, "AD5560_CPL_DAC_C", true },
      { AD5560_CPH_DAC_X1, "AD5560_CPH_DAC_X1", true },
      { AD5560_CPH_DAC_M, "AD5560_CPH_DAC_M", true },
      { AD5560_CPH_DAC_C, "AD5560_CPH_DAC_C", true },
      { AD5560_DGS_DAC, "AD5560_DGS_DAC", true },
      { AD5560_RAMP_END_CODE, "AD5560_RAMP_END_CODE", true },
      { AD5560_RAMP_STEP_SIZE, "AD5560_RAMP_STEP_SIZE", true },
      { AD5560_RCLK_DIV, "AD5560_RCLK_DIV", true },
      { AD5560_ENABLE_RAMP, "AD5560_ENABLE_RAMP", true },
      { AD5560_INT_RAMP, "AD5560_INT_RAMP", true },
      { SWITCH_CONTROL, "SWITCH_CONTROL", false },
      { READ_HW_REGISTER, "READ_HW_REGISTER", false },
      { AD5560_ALARM_REG, "AD5560_ALARM_REG", true },
      { AD5560_ALARM_STATUS, "AD5560_ALARM_STATUS", true },
      { AD5560_ALARM_STATUS_CLEAR, "AD5560_ALARM_STATUS_CLEAR", true },
      { WAVE_CONFIG, "WAVE_CONFIG", false},
      { WAVE_BUF_POINTER, "WAVE_BUF_POINTER", false},
      { WAVE_BUF_START, "WAVE_BUF_START", false},
      { WAVE_BUF_END, "WAVE_BUF_END", false},
      { FORCE_EVENTS_CONFIG, "FORCE_EVENTS_CONFIG", false},
      { START_MEASUREMENT, "START_MEASUREMENT", false},
      { GATE_EVENT_CONFIG, "GATE_EVENT_CONFIG", false},
      { MEASURED_VALUE, "MEASURED_VALUE", false},
      { MEAS_BUF_POINTER, "MEAS_BUF_POINTER", false},
      { MEASURE_EVENTS_CONFIG, "MEASURE_EVENTS_CONFIG", false},
      { MEASURE_EVENTS_COUNT, "MEASURE_EVENTS_COUNT", false},
      { PCL_SET_CURRENT, "PCL_SET_CURRENT", false},
      { PCL_SET_LEVEL, "PCL_SET_LEVEL", false},
      { PCL_INTERNAL, "PCL_INTERNAL", false},
      { PCL_Q2_GAIN, "PCL_Q2_GAIN", false},
      { PCL_Q2_OFFSET, "PCL_Q2_OFFSET", false},
      { PCL_Q4_LO_GAIN, "PCL_Q4_LO_GAIN", false},
      { PCL_Q4_LO_OFFSET, "PCL_Q4_LO_OFFSET", false},
      { PCL_Q4_HI_GAIN, "PCL_Q4_HI_GAIN", false},
      { PCL_Q4_HI_OFFSET, "PCL_Q4_HI_OFFSET", false},
      { PCL_LEV_GAIN, "PCL_LEV_GAIN", false},
      { PCL_LEV_OFFSET, "PCL_LEV_OFFSET", false},
      { PCL_VPROT_POS_GAIN, "PCL_VPROT_POS_GAIN", false},
      { PCL_VPROT_POS_OFFSET, "PCL_VPROT_POS_OFFSET", false},
      { DPS_MEASURE_CONFIG, "DPS_MEASURE_CONFIG", false},
      { DPS_SETTLING_DELAY, "DPS_SETTLING_DELAY", false},
      { PVM_MEASURE_CONFIG, "PVM_MEASURE_CONFIG", false},
      { PVM_SETTLING_DELAY, "PVM_SETTLING_DELAY", false},
      { PVM_LOOP_DATA, "PVM_LOOP_DATA", false},
      { PCL_MEASURE_CONFIG, "PCL_MEASURE_CONFIG", false},
      { PCL_SETTLING_DELAY, "PCL_SETTLING_DELAY", false},
      { PCL_CONNECT, "PCL_CONNECT", false},
      { PCL_STATUS, "PCL_STATUS", false},
      { PCL0_CONFIG, "PCL0_CONFIG", false},
      { PCL1_CONFIG, "PCL1_CONFIG", false},
      { PORT_EXP1, "PORT_EXP1", false},
      { PORT_EXP2, "PORT_EXP2", false},
//      { TMU_LB_FREQ_CSR, "TMU_LB_FREQ_CSR", false},
//      { TMU_LB_FREQ_GATE, "TMU_LB_FREQ_GATE", false},
//      { TMU_LB_FREQ_CTR, "TMU_LB_FREQ_CTR", false},
//      { TMU_LB_GATE_DLY, "TMU_LB_GATE_DLY", false},
//      { TSU_LB_CSR, "TSU_LB_CSR", false},
//      { TSU_LB_STMP, "TSU_LB_STMP", false},
//      { TSU_LB_ADDR, "TSU_LB_ADDR", false},
//      { TSU_LB_MEM, "TSU_LB_MEM", false},
//      { TSU_LB_CAPT_ADDR, "TSU_LB_CAPT_ADDR", false},
//      { TSU_LB_REQ_SMPL, "TSU_LB_REQ_SMPL", false},
//      { TSU_LB_MODE, "TSU_LB_MODE", false},
      { PWR_BLK0, "PWR_BLK0", false},
      { PWR_BLK1, "PWR_BLK1", false},
      { PWR_BLK2, "PWR_BLK2", false},
      { PWR_BLK3, "PWR_BLK3", false},
      { PWR_BLK4, "PWR_BLK4", false},
      { PWR_CUR_FPGA, "PWR_CUR_FPGA", false},
      { PWR_OTHER_FPGA, "PWR_OTHER_FPGA", false},
      { TOTAL_CALCULATED_POWER, "TOTAL_CALCULATED_POWER", false},
      { PWR_LIMIT_CODE, "PWR_LIMIT_CODE", false},
      { PWR_LIMIT, "PWR_LIMIT", false},
      { CLL_DAC, "CLL_DAC", false},
      { CLH_DAC, "CLH_DAC", false},
      { EVENTS_SKIPPED, "EVENTS_SKIPPED", false}
    };

    std::cout << "dumpRegisters (Only not updated shadows)" << std::endl;
    VIS72_VI_DIAGS& viDiag(VIS72_VI_DIAGS::GetInstance());
    for (PinMLIter PinItter = pins.Begin(); !PinItter.End(); ++PinItter)
    {
        std::cout << "Pin:" << (*PinItter).GetText() << std::endl;
        for (int i=0; i<(sizeof(registerArray)/sizeof(registerArray[0])); i++)
        {
            if (registerArray[i].AD5560reg)
            {
                //update FPGA-cache with real value of AD5560-register
                viDiag.RegWrite(*PinItter, IntS(READ_HW_REGISTER), IntS(registerArray[i].regAddr)|READ_HW_REGISTER_ADDR_WE);
                TIME.Wait( 50e-6 ); // wait for 50uS
                IntM1D statusValuleIntM = viDiag.RegRead(*PinItter, IntS(FPGA_STATUS));
                TIME.Wait( 50e-6 ); // wait for 50uS
            }
            //start readback
            IntM registerValueIntM = viDiag.RegRead(*PinItter, IntS(registerArray[i].regAddr))[0];
            TIME.Wait( 50e-6 ); /* wait for 50uS */
            int registerValueInt = registerValueIntM[SITE_1];
            
            std::ostringstream descr1("");
            descr1 << registerArray[i].regName;
            descr1 << std::setw(31 - descr1.str().length()) << " ";
            descr1 << std::hex << std::setfill('0');
            descr1 << "(0x" << std::setw(4) << registerArray[i].regAddr << "):";
            descr1 << "0x" << std::setw(8) << registerValueInt;
            std::cout << descr1.str() << std::endl;
        }
    }
    std::cout << "" << std::endl;
}

//    SELECT_PARALLEL = 0,
//    SELECT_SERIAL = 1,
//    SELECT_PER_CALSEGMENT = 2,
//    SELECT_PER_PVM = 3,
//    SELECT_PER_PCL = 4,
//    SELECT_PER_BOARD = 5,
//    SELECT_EVEN_ODD = 6,
//    SELECT_PER_PVM_PER_BOARD = 7,
//    SELECT_INVALID = 99

void vis72_taskbase::cleanUpBoardCalRelays( const UTL::PinML& lastUsedPins, VIS72_DCVTASK_SELECTION_MODE mode )
{
    if(0 == lastUsedPins.GetNumPins())
    {
        return;
    }
    
    int slotNumber = (*UTL_GetInternalPinML(lastUsedPins).Begin()).GetBoardSlot();

    switch( mode )
    {
        case SELECT_SERIAL:

        if(DMMValid())
        {
            DMM().DisconnectDVM( slotNumber );
            std::cout << "disconnect DMM" << std::endl;
        }

        /* Falltrough */
        case SELECT_PER_PCL:
        case SELECT_PER_PVM:
        case SELECT_PER_CALSEGMENT:
        {
            /*always disconnect cal_relay/photo_relay */
            int boardRelays = ( VIS72::VI::REL_PVM_BYPASS | VIS72::VI::REL_CAL_PHOTO );
            boardRelays |= ( VIS72::VI::REL_CON_LS_GND | VIS72::VI::REL_VI_BYPASS );


            int calRelays = ( VIS72::VI::REL_CON_GRP1_SNS | VIS72::VI::REL_CON_GRP2_SNS | VIS72::VI::REL_CON_GRP3_SNS );
            calRelays |= ( VIS72::VI::REL_CON_CAL_SNS | VIS72::VI::REL_CON_CAL_FRC );
            calRelays |= ( VIS72::VI::REL_CON_BHF_SHF | VIS72::VI::REL_CON_BHS_SHS |
                        VIS72::VI::REL_CON_BLF_SLF | VIS72::VI::REL_CON_BLS_SLS |
                        VIS72::VI::REL_CON_BHG_SHG);

            calRelays |=  ( VIS72::VI::REL_CON_RES_500_mOHM | VIS72::VI::REL_CON_RES_1_OHM | VIS72::VI::REL_CON_RES_100_OHM
                      | VIS72::VI::REL_CON_RES_1_KOHM | VIS72::VI::REL_CON_RES_10_KOHM  | VIS72::VI::REL_CON_RES_100_KOHM
                      | VIS72::VI::REL_CON_RES_500_KOHM  | VIS72::VI::REL_CON_CAP | VIS72::VI::REL_CON_RES_HIZ );

            if( lastUsedPins != UTL_VOID )
            {
                SetBoardRelay( lastUsedPins, (VIS72::VI::VIS72_BOARD_RELAYS)( boardRelays ), false );
                SetCalibrationRelay( lastUsedPins, (VIS72::VI::VIS72_CALIBRATION_RELAYS) ( calRelays ), false );
                
                //open-time of the relais-contacts
                TIME.Wait( RELAY_RELEASE_TIME );
            }


            break;
        }
    }
}

/**
 * connects the force of the DMM to the sense of the
 * calbus.
 *
 */
void vis72_taskbase::connectForceDMMtoSenseCalbus( PinML pins )
{
    bool firstRun = true;
    int board_chan_previous(-1);
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    for( utl_IPinMLIter pinIter = ipins.Begin(); !pinIter.End(); ++pinIter)
    {
        int board_chan = (*pinIter).GetBoardChannel(); 
        
        if( ( board_chan != board_chan_previous ) || firstRun )
        {
            int gpmu_slot =  getTHCtlForSlot( board_chan );
            UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "R_VLF_GND", false); // K15l
            UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "R_VLF_BLF", false); // K14
            UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_VLS_BLS_N", false); // K48
            UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "VHS_BHS_N", false); //K9
            UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "VHF_BHF", false); //K11
            UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_BHF_DHF_N", false); // K42
            UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_BLF_DLF_N", false); // K43
            UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_BLS_DLF_N", false); // K41
            UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_BHS_DHF_N", false); // K44

            UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_BLS_DLF_N", true); // K44
            UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_BHS_DHF_N", true); // K41 
            
            firstRun = false;
        }
        
        board_chan_previous = board_chan;
    }
}

void vis72_taskbase::connectBoardCalRelays( const UTL::PinML& oldPins, const UTL::PinML& mypins, VIS72_DCVTASK_SELECTION_MODE mode, VIS72_CALSEGMENT_MODE segmentmode )
{
    bool firstInitDone = false;
    int oldChannelNumber = 0;
    int newChannelNumber = 0;
    int oldSlotNumber = 0;
    int newSlotNumber = 0;
    utl_IPinML imyPins  = UTL_GetInternalPinML(mypins);
    utl_IPinML ioldPins = UTL_GetInternalPinML(oldPins);

    utl_IPinMLIter pinIterOld;
    /* only when there is data in the oldpins, the pinIter can be initialized */
    if( oldPins != UTL_VOID )
    {
        firstInitDone = true;
        pinIterOld = ioldPins.Begin();
        oldSlotNumber =  (*pinIterOld).GetBoardSlot();
        oldChannelNumber = (*pinIterOld).GetBoardChannel();
    }

    utl_IPinMLIter pinIter = imyPins.Begin();
    newSlotNumber = (*pinIter).GetBoardSlot();
    newChannelNumber = (*pinIter).GetBoardChannel();

    switch( mode )
    {
        case SELECT_PARALLEL:
        {
            /* connect all CON_LS_GND relays at once and all 10K resistors
             between the force and sense */
            int boardRelays = VIS72::VI::REL_CON_LS_GND;
            
             if( firstInitDone )
             {
                 /* disconnect at least the CON_DGS relays */
                SetBoardRelay( oldPins, (VIS72::VI::VIS72_BOARD_RELAYS)( boardRelays ), false );
             }
             /* connect CON_DGS relays*/
             SetBoardRelay( mypins, (VIS72::VI::VIS72_BOARD_RELAYS)( boardRelays ), true );
             
             break;
        }

        case SELECT_SERIAL:
        {
            int calRelays = 0;
            int boardRelays = 0;
            /*now connect the relay's again (or for first time ) */
            int oldBoardChannelNumber = oldChannelNumber % 72;
            int newBoardChannelNumber = newChannelNumber % 72;
            int oldCalSegmentNumber = oldBoardChannelNumber / 24;
            int newCalSegmentNumber = newBoardChannelNumber / 24;
            int oldPvmGroupNumberWithinCalSegment = ( ( oldBoardChannelNumber % 24 ) / 8 );
            int newPvmGroupNumberWithinCalSegment = ( ( newBoardChannelNumber % 24 ) / 8 );

            if( false == firstInitDone)
            {
                if( MODE_MV == segmentmode )
                {
                    DMM().ConnectDVMVoltage( newSlotNumber );
                }
                else if( MODE_MI == segmentmode )
                {
                    connectForceDMMtoSenseCalbus( mypins );
                }
            }
            else
            {
                DMM().DisconnectDVM( oldSlotNumber );

                if( segmentmode == MODE_MV )
                {
                    DMM().ConnectDVMVoltage( newSlotNumber );
                }
                else if( segmentmode == MODE_MI )
                {
                    connectForceDMMtoSenseCalbus( mypins );
                }
            }
            /* when there is a new board set firstInitDone to false, because
             for that particular board, the firstinit is not done yet*/
            if( oldSlotNumber != newSlotNumber )
            {
                firstInitDone = false;
            }

            /* disconnect (only when there is ofcourse is an previous pin*/
            if( firstInitDone )
            {
                /* disconnect the relays depending on switching between board, callsegment or PVMgroup */
                if( oldPvmGroupNumberWithinCalSegment != newPvmGroupNumberWithinCalSegment )
                {
                    calRelays |= ( VIS72::VI::REL_CON_GRP1_SNS | VIS72::VI::REL_CON_GRP2_SNS | VIS72::VI::REL_CON_GRP3_SNS );
                }
                if( oldCalSegmentNumber != newCalSegmentNumber )
                {
                    calRelays |= ( VIS72::VI::REL_CON_CAL_SNS | VIS72::VI::REL_CON_CAL_FRC );
                }
                if( oldSlotNumber != newSlotNumber )
                {
                    DMM().DisconnectDVM( oldSlotNumber );
                    calRelays |= ( VIS72::VI::REL_CON_BHF_SHF | VIS72::VI::REL_CON_BHS_SHS |
                                VIS72::VI::REL_CON_BLF_SLF | VIS72::VI::REL_CON_BLS_SLS |
                                VIS72::VI::REL_CON_BHG_SHG);
                }
                /*always disconnect cal_relay/photo_relay */
                boardRelays = ( VIS72::VI::REL_PVM_BYPASS  | VIS72::VI::REL_CAL_PHOTO | VIS72::VI::REL_CON_LS_GND | VIS72::VI::REL_VI_BYPASS );   
                boardRelays |= ( VIS72::VI::REL_CON_LS_GND | VIS72::VI::REL_VI_BYPASS );


                if( 0 != calRelays  ||  0 != boardRelays )
                {
                    SetBoardRelay( oldPins, (VIS72::VI::VIS72_BOARD_RELAYS)( boardRelays ), false );

                    SetCalibrationRelay( oldPins, (VIS72::VI::VIS72_CALIBRATION_RELAYS) ( calRelays ), false );
                    
                    //open-time of the relais-contacts
                    TIME.Wait( RELAY_RELEASE_TIME );
                }
            }

            /* reset mask for the relays */
            calRelays = 0;

            boardRelays = ( /*VIS72::VI::REL_PVM_BYPASS | */ VIS72::VI::REL_CAL_PHOTO );

            /* connect */
            if( ( oldPvmGroupNumberWithinCalSegment != newPvmGroupNumberWithinCalSegment ) || ( false == firstInitDone ) )
            {
                switch( newPvmGroupNumberWithinCalSegment )
                {
                    case 0: { calRelays |=  VIS72::VI::REL_CON_GRP1_SNS; break; }
                    case 1: { calRelays |=  VIS72::VI::REL_CON_GRP2_SNS; break; }
                    case 2: { calRelays |=  VIS72::VI::REL_CON_GRP3_SNS; break; }
                    default:{/* do nothing */ break; }
                }
            }
            if( ( oldCalSegmentNumber != newCalSegmentNumber ) || ( false == firstInitDone ) )
            {
                calRelays |= (  VIS72::VI::REL_CON_CAL_SNS |  VIS72::VI::REL_CON_CAL_FRC );
            }
            if( ( oldSlotNumber != newSlotNumber ) || ( false == firstInitDone ) )
            {

                DMM().ConnectDVMVoltage( newSlotNumber );

                DMM().set_remote();
                DMM().SetInputResistance( 10.0E+09 );

                DMM().set_meter_config(
                        DcvMeter::DCVM_VOLTS_DC,
                        DcvMeter::DCVM_100_V,
                        DcvMeter::DCVM_NULL_RATE,
                        1e-4 );

                calRelays |= ( VIS72::VI::REL_CON_BHF_SHF | VIS72::VI::REL_CON_BHS_SHS |
                            VIS72::VI::REL_CON_BLF_SLF  | VIS72::VI::REL_CON_BLS_SLS  |
                            VIS72::VI::REL_CON_BHG_SHG);
            }

            if( 0 != calRelays || 0 != boardRelays )
            {
                SetCalibrationRelay( mypins, (VIS72::VI::VIS72_CALIBRATION_RELAYS) ( calRelays ), true );
                SetBoardRelay( mypins, (VIS72::VI::VIS72_BOARD_RELAYS)( boardRelays ), true );
                //close-time of the relais-contacts
                TIME.Wait( RELAY_CLOSE_TIME );
            }
            break;
        }
        case SELECT_PER_CALSEGMENT:
        {
            int calRelays = 0;
            int boardRelays = 0;
            /*now connect the relay's again (or for first time ) */
            int oldBoardChannelNumber = oldChannelNumber % 72;
            int newBoardChannelNumber = newChannelNumber % 72;
            int oldCalSegmentNumber = oldBoardChannelNumber / 24;
            int newCalSegmentNumber = newBoardChannelNumber / 24;

            /* when there is done a firstInit then disconnect the relays from the previous pin,
             if necessary */
            if( firstInitDone )
            {
                /* when going to the next calsegment disconnect all the relays of that segment */
                if( oldCalSegmentNumber != newCalSegmentNumber )
                {
                    calRelays |= ( VIS72::VI::REL_CON_CAL_SNS | VIS72::VI::REL_CON_CAL_FRC );
                    calRelays |= ( VIS72::VI::REL_CON_GRP1_SNS | VIS72::VI::REL_CON_GRP2_SNS | VIS72::VI::REL_CON_GRP3_SNS );
                }
                if( oldSlotNumber != newSlotNumber )
                {
                    calRelays |= ( VIS72::VI::REL_CON_BHF_SHF | VIS72::VI::REL_CON_BHS_SHS |
                                VIS72::VI::REL_CON_BLF_SLF | VIS72::VI::REL_CON_BLS_SLS |
                                VIS72::VI::REL_CON_BHG_SHG );
                }
                /*always disconnect cal_relay/photo_relay */
                boardRelays = ( VIS72::VI::REL_PVM_BYPASS | VIS72::VI::REL_CAL_PHOTO | VIS72::VI::REL_CON_LS_GND | VIS72::VI::REL_VI_BYPASS );   
                boardRelays |= ( VIS72::VI::REL_CON_LS_GND | VIS72::VI::REL_VI_BYPASS );

                if( 0 != calRelays  ||  0 != boardRelays )
                {
                    SetBoardRelay( oldPins, (VIS72::VI::VIS72_BOARD_RELAYS)( boardRelays ), false );

                    SetCalibrationRelay( oldPins, (VIS72::VI::VIS72_CALIBRATION_RELAYS) ( calRelays ), false );

                    //open-time of the relais-contacts
                    TIME.Wait( RELAY_RELEASE_TIME );
                }
            }

            /* reset mask for the relays */
            calRelays = 0;
            boardRelays = ( VIS72::VI::REL_PVM_BYPASS | VIS72::VI::REL_CAL_PHOTO );

            /* fill already the calRelays variable with the con_RES_0A switch which is needed for PVM measurements */
            if( MODE_MV == segmentmode )
            {
                calRelays |= VIS72::VI::REL_CON_RES_HIZ;
            }

            /* connect all the con_grp_sns together */
            if( ( oldCalSegmentNumber != newCalSegmentNumber ) || ( false == firstInitDone ) )
            {
                calRelays |= ( VIS72::VI::REL_CON_GRP1_SNS | VIS72::VI::REL_CON_GRP2_SNS | VIS72::VI::REL_CON_GRP3_SNS );
            }

            if( 0 != calRelays || 0 != boardRelays )
            {
                SetCalibrationRelay( mypins, (VIS72::VI::VIS72_CALIBRATION_RELAYS) ( calRelays ), true );
                SetBoardRelay( mypins, (VIS72::VI::VIS72_BOARD_RELAYS)( boardRelays ), true );
                TIME.Wait( RELAY_CLOSE_TIME );    //close-time of the relais-contacts
            }
            break;
        }
        case SELECT_PER_PVM:
        {
            /*always disconnect cal_relay/photo_relay */
            int boardRelays = ( VIS72::VI::REL_PVM_BYPASS | VIS72::VI::REL_CAL_PHOTO );
            boardRelays |= ( VIS72::VI::REL_CON_LS_GND | VIS72::VI::REL_VI_BYPASS );

            /* disconnect (only when there is ofcourse a previous pin*/
            if( firstInitDone )
            {
                SetBoardRelay( oldPins, (VIS72::VI::VIS72_BOARD_RELAYS)( boardRelays ), false );
                //open-time of the relais-contacts
                TIME.Wait( RELAY_RELEASE_TIME );
            }

            boardRelays = ( VIS72::VI::REL_PVM_BYPASS );
            SetBoardRelay( mypins, (VIS72::VI::VIS72_BOARD_RELAYS)( boardRelays ), true );
            //close-time of the relais-contacts
            TIME.Wait( RELAY_CLOSE_TIME );
            break;
        }
    }
}
void vis72_taskbase::connectCalResistor( const UTL::PinML& mypins, VIS72_RESINDEX res )
{
    /*first disconnect all the resistors */
    int calRelays = VIS72::VI::REL_CON_RES_500_mOHM  | VIS72::VI::REL_CON_RES_1_OHM | VIS72::VI::REL_CON_RES_100_OHM |
    VIS72::VI::REL_CON_RES_1_KOHM | VIS72::VI::REL_CON_RES_10_KOHM | VIS72::VI::REL_CON_RES_100_KOHM | VIS72::VI::REL_CON_RES_500_KOHM;
    SetCalibrationRelay( mypins, (VIS72::VI::VIS72_CALIBRATION_RELAYS) ( calRelays ), false );
    
    //open-time of the relais-contacts
    TIME.Wait( RELAY_RELEASE_TIME );

    switch( res )
    {
        case VIS72_RES_500k_OHM:
        {
            calRelays = VIS72::VI::REL_CON_RES_500_KOHM;
            break;
        }
        case VIS72_RES_100k_OHM:
        {
            calRelays = VIS72::VI::REL_CON_RES_100_KOHM;
            break;
        }
        case VIS72_RES_10k_OHM:
        {
            calRelays = VIS72::VI::REL_CON_RES_10_KOHM;
            break;
        }
        case VIS72_RES_1k_OHM:
        {
            calRelays = VIS72::VI::REL_CON_RES_1_KOHM;
            break;
        }
        case VIS72_RES_100_OHM:
        {
            calRelays = VIS72::VI::REL_CON_RES_100_OHM;
            break;
        }
        case VIS72_RES_1_OHM:
        {
            calRelays = VIS72::VI::REL_CON_RES_1_OHM;
            break;
        }
        case VIS72_RES_0_OHM_5:
        {
            calRelays = VIS72::VI::REL_CON_RES_500_mOHM;
            break;
        }
        default:
        {
            calRelays = 0;
            break;
        }
    }
    SetCalibrationRelay( mypins, (VIS72::VI::VIS72_CALIBRATION_RELAYS) ( calRelays ), true );
    //close-time of the relais-contacts
    TIME.Wait( RELAY_CLOSE_TIME );
}

void vis72_taskbase::connectBypass( const UTL::PinML&  pins, bool connect )
{
    if( connect )
    {
        VI_DIAGS().RegWrite( pins, HAWK::SWITCH_CONTROL,  0x00200020 );
    }
    else
    {
        VI_DIAGS().RegWrite( pins, HAWK::SWITCH_CONTROL,  0x00200000 );
    }
}

void vis72_taskbase::connectCbit( const UTL::PinML&  pins, bool connect )
{
    if( connect )
    {
        VI_DIAGS().RegWrite( pins, HAWK::SWITCH_CONTROL,  0x00100010 );
    }
    else
    {
        VI_DIAGS().RegWrite( pins, HAWK::SWITCH_CONTROL,  0x00100000 );
    }   
}


std::string vis72_taskbase::retrieveSerialNumber( )
{   
    utl_IPinMLIter ipinIter = DCVTaskPins().Begin();
    int slot = (*ipinIter).GetBoardSlot();
    LTXC::Core::Instrument *instr( LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot)); 
    std::string serialNum  = instr->getId().serialNum();   
    return serialNum;
}

UTL::PinML vis72_taskbase::GetSlavePins(UTL::PinML inputPins, int gang, bool gangPCL)
{
    UTL::PinML outputPins = UTL_VOID;
            
    for( PinMLIter PinIter = inputPins.Begin(); !PinIter.End(); ++PinIter)
    {
        StringS pinName = (*PinIter).GetName();
        int length = pinName.Length();
        int startNumber = pinName.Find("VI_",0)+3;
        StringS NumberString = pinName.Substring(startNumber, length-startNumber);
        IntS channelNumber = IntS(NumberString);
        StringS pinBase = pinName.Substring(0, startNumber);

        for (int iSlave=1; iSlave<gang ; ++iSlave)
        {
            IntS newChannelNumber = channelNumber + iSlave;
            if (gangPCL && (iSlave > 1))
            {
                /* In case of PCL ganging the second and third slaves are in the
                 * next group of 8
                 */
                newChannelNumber = channelNumber + iSlave + 6;
            }
            std::ostringstream newNumber("");
            newNumber << newChannelNumber;

            outputPins += PinM(pinBase + StringS(newNumber.str().c_str()));
        }
    }
    return outputPins;
}

bool vis72_taskbase::double_equals(double a, double b, double epsilon)
{
    return MATH.Abs(a - b) < epsilon;
}

void vis72_taskbase::dump(UTL::PinML mypins, std::string str, unsigned int address, bool hex)
{
    if( mypins != UTL_VOID )
    {  
        IntM1D data = VI_DIAGS().RegRead(mypins, address);
        std::cout << str << "->" << data;
        int firstVal = data[0][SITE_1];
        bool warningBool = false;

        for (int i=0; i<data.GetSize(); i++)        
        {
            if(hex)
            {
                std::cout << " " << std::hex << data[i] << std::dec;
            }
            else
            {
                std::cout << " " << std::dec << data[i] << std::dec;
            }

            if (data[i] != firstVal)
            {
                warningBool = true;
            }
        }
        if (warningBool)
        {
            std::cout << "!!! Not the same !!!";
        }
        std::cout << std::endl;
    }
}

void vis72_taskbase::FullInitialize()
{
    static UTL_DRIVER_MANAGER *drvMgr = UTL_DRIVER_MANAGER::GetDriverManager();
    PinML const Pins = UTL_GetPinMLFromPgid(DCVTaskPins().GetPgid());
    drvMgr->GetDriver(VIS72::VI::GENERIC_DRIVERNAME)->GetPropertyManager()->WriteProperty(VI_PR_INITIALIZE, Pins, -10);
}
