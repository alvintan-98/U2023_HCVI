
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
/// \file     vis72_CrossTalk.cpp
/// \brief    vis72_CrossTalk is used to verify manually if there is crosstalk
///           between the channels
///
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include "vis72_CrossTalk.h"
#include "instruments/vis72/vis72_vi_dv/vis72_Dynamic_Specifications.h"
#include <fstream>
#include <string>
#include <stdio.h>
#include "Delta_PSU_EthSupport.h"

using namespace LTXC;
using namespace LTXC::PHX_VIS72;
using namespace LTXC::DCVAPI;
using namespace LTXC::PHX_VIS72::SEG1;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;
using namespace VIS72::VI;
using namespace VIS72::VI::AD5560;
using namespace VIS72::VI::PCL;


/**
 * RunTask is the "meat" of the vis72 diagnostic task.  This is where measurements are made,
 * and results are datalogged.
 *
 * @return single PASS/FAIL result of the task
 */
LTXC::DCVAPI::DiagStatus vis72_CrossTalk::RunTask()
{

    bool dlogPassed(true);
    bool retrieveXmlParams( true );
    int XMLPARAM_gmSetting;
    int channel_hawk;
    int channel_loadboard;
    int collumn,row, test;
    
    UTL::PinML mypins;
    UTL::PinML myBullyPin = UTL_VOID;
    
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("COLLUMN", collumn );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("ROW", row );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TEST", test );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("GM_SETTING", XMLPARAM_gmSetting);
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("CHANNEL_HAWK", channel_hawk );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("CHANNEL_LOADBOARD", channel_loadboard);
    
    DLOG::DLogTestTitle("CROSS_TALK", 0, 100 );

    if( false == retrieveXmlParams )
    {
        DCVSelectMode( SELECT_PARALLEL );
        DCVSelectFirstPins( mypins );
        DLOG::DLogFailMessage( (*UTL_GetInternalPinML(mypins).Begin()).GetBoardSlot(), 0, 0, "Error while retrieving parameters from XML", "");
        return DCVAPI::DIAGSTATUS_FAIL;
    }
    
    if (using_sim)
    {
        DLOG::DLogTestMessage( 1, "Test cannot be runned in simulation" );
        return DCVAPI::DIAGSTATUS_PASS;
    }

    //////////////////////////////////////////////////////////////////////////////////////
    //        make the 2 selections of pins, one bully and all others victims
    //////////////////////////////////////////////////////////////////////////////////////
    DCVSelectMode( SELECT_PARALLEL );
    DCVSelectFirstPins(mypins);
    
    utl_IPinML ipins = UTL_GetInternalPinML(mypins);
    utl_IPinMLIter ipinIter = ipins.Begin();
    for( PinMLIter pinIter = mypins.Begin(); !pinIter.End(); ++pinIter, ++ipinIter)
    {
        int channel = (*ipinIter).GetBoardChannel();
        if( channel == channel_hawk )
        {
            myBullyPin = *pinIter;
            break;
        }
    }
    if( myBullyPin == UTL_VOID )
    {
        utl_IPinMLIter pinIter(UTL_GetInternalPinML(myBullyPin).Begin());
        DLOG::DLogFailMessage( (*pinIter).GetBoardSlot(), (*pinIter).GetBoardChannel(), 0, "TRIGGER_PIN is not in the selection, test cannot be runned", "");
        return DCVAPI::DIAGSTATUS_FAIL;
    }
    //Inverted selection is all the pins who doesnt connect to any load.
    UTL::PinML victimPins = mypins - myBullyPin;
    
    std::cout << "myBullyPin " << myBullyPin << std::endl;
    
    LoadBoardSupport().init_VIS72_TESTDIB();
    VIS72_TESTDIB_Channel_Select_Module channelLoadSelection = VIS72_TESTDIB_Channel_Select_Mod_None;

    channelLoadSelection = static_cast<VIS72_TESTDIB_Channel_Select_Module>(0x01 << (channel_loadboard));
    std::cout << "channelLoadSelection " << std::hex << channelLoadSelection << std::endl;
    
    LoadBoardSupport().connect_MOD_Load( VIS72_TESTDIB_Module_1 , channelLoadSelection, VIS72_TESTDIB_Gang_Resistor_VariantAll_R_None , VIS72_TESTDIB_Gang_C_None, true, false );
     

    //////////////////////////////////////////////////////////////////////////////////////
    //      put the victims in a very low current range while forcing 10V (local sense)
    //////////////////////////////////////////////////////////////////////////////////////
    VI.SetMeasureIRange( victimPins, 5e-6 );
    VI.Connect( victimPins, VI_TO_DUT, VI_MODE_LOCAL );
    VI.Gate( victimPins, VI_GATE_ON );
    VI.ForceV( victimPins, 10, 20 );
            
    //////////////////////////////////////////////////////////////////////////////////////
    //     set the bully in 1A range, and force a voltage of 2.5V (remote sense))
    //////////////////////////////////////////////////////////////////////////////////////
    VI.Gate(myBullyPin, VI_GATE_OFF_HIZ);
    /* Disconnect the pins before any setting can be made */
    VI.Disconnect(myBullyPin);

    VI.SetConfig(myBullyPin, 2.5 , 1 );

    VI.Connect( myBullyPin, VI_TO_DUT, VI_MODE_REMOTE );
    VI.ConnectDZ( myBullyPin, VI_MODE_REMOTE );
    VI.Gate( myBullyPin, VI_GATE_ON );
    VI.ForceV( myBullyPin, 2.5, 2.5 );
    TIME.Wait( 0.5 ); //stable wait, but could be optimized
    LoadBoardSupport().connect_MOD_Load( VIS72_TESTDIB_Module_1 , channelLoadSelection,VIS72_TESTDIB_Gang_Resistor_Variant1_R_2R5, VIS72_TESTDIB_Gang_C_None, true, true );   
    
    VI.Gate( mypins, VI_GATE_OFF_HIZ );
    VI.Disconnect( mypins );

    return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;

}

