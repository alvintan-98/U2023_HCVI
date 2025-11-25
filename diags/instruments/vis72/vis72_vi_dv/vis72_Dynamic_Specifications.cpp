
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
/// \file     vis72_Dynamic_Specifications.cpp
/// \brief    vis72_Dynamic_Specifications is test to determine the timing
///           and settling specifications of the DPS, PCL and clamp for the
///           specifications-document
///
///
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include "vis72_Dynamic_Specifications.h"
#include <fstream>
#include <string>
#include <stdio.h>
#include "Keithley_GPIBSupport.h"
#include "Delta_PSU_EthSupport.h"
#include "VIS72CalData.h"
#include "testerbus/resource/SlotRsrcIter.h"

unsigned const int TRIGGER_PIN = 16;
unsigned const int PWR_PIN = 1;
unsigned const int SWITCH_PIN = 7;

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
LTXC::DCVAPI::DiagStatus vis72_Dynamic_Specifications::RunTask()
{
    bool dlogPassed(true);
    bool retrieveXmlParams( true );
    int XMLPARAM_gmSetting;
    double XMLPARAM_chargeTime;
    bool XMLPARAM_useSwitchPin = false;
    double XMLPARAM_clampCurrent;
    double XMLPARAM_forceV;
    bool notfirstTime = false;
    int XMLPARAM_bandWidth = 1;
    double XMLPARAM_capValue = 0.0;//farad
    
    int collumn,row, test;
    resistorStruct valueStruct;
    UTL::PinML mypins;
    UTL::PinML myTriggerPin = UTL_VOID;
    UTL::PinML mySwitchPin = UTL_VOID;
    UTL::PinML myPwrPin = UTL_VOID;
    
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("COLLUMN", collumn );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("ROW", row );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TEST", test );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("GM_SETTING", XMLPARAM_gmSetting);
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("CHARGE_TIME", XMLPARAM_chargeTime);
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("USE_SWITCH_PIN", XMLPARAM_useSwitchPin);
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("CLAMP_CURRENT", XMLPARAM_clampCurrent);
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("FORCEV", XMLPARAM_forceV);       
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("BANDWIDTHV", XMLPARAM_bandWidth); //1=VI_COMP_MIN_RISE_TIME, 2=VI_COMP_MIN_SETTLING_TIME; 3= VI_COMP_MIN_OVERSHOOT 
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("CAPVALUE", XMLPARAM_capValue ); 

    DLOG::DLogTestTitle("DYNAMIC SPECIFICATIONS", 0, 100 );

    if( false == retrieveXmlParams )
    {
        DCVSelectMode( SELECT_PARALLEL );
        DCVSelectFirstPins( mypins );
        DLOG::DLogFailMessage( (*mypins.Begin()).GetSlotNumber()[ SITE_1 ], 0, 0, "Error while retrieving parameters from XML", "");
        return DCVAPI::DIAGSTATUS_FAIL;
    }
    if (using_sim)
    {
        DLOG::DLogTestMessage( 1, "Test cannot be runned in simulation" );
        return DCVAPI::DIAGSTATUS_PASS;
    }

    ////////////////////////INITIALIZE TRIGGERPIN /////////////////////////////////////
    DCVSelectMode( SELECT_PARALLEL );
    
    DCVSelectFirstPins(mypins);

    //search the right pins for supporting tasks
    utl_IPinML ipins = UTL_GetInternalPinML(mypins);
    utl_IPinMLIter ipinIter = ipins.Begin();
    for( PinMLIter pinIter = mypins.Begin(); !pinIter.End(); ++pinIter, ++ipinIter)
    {
        int channel = (*ipinIter).GetBoardChannel();
        if( channel == TRIGGER_PIN )
        {
            myTriggerPin = *pinIter;
        }
        if( channel == SWITCH_PIN )
        {
            mySwitchPin = *pinIter;
        }
        if( channel == PWR_PIN )
        {
            myPwrPin = *pinIter;
        }
    }
    if( myTriggerPin == UTL_VOID )
    {
        DLOG::DLogFailMessage( (*myTriggerPin.Begin()).GetSlotNumber()[ SITE_1 ], 0, 0, "TRIGGER_PIN is not in the selection, test cannot be runned", "");
        return DCVAPI::DIAGSTATUS_FAIL;
    }
    if( mySwitchPin == UTL_VOID )
    {
        DLOG::DLogFailMessage( (*mySwitchPin.Begin()).GetSlotNumber()[ SITE_1 ], 0, 0, "SWITCH_PIN is not in the selection, test cannot be runned", "");
        return DCVAPI::DIAGSTATUS_FAIL;
    }
    if( myPwrPin == UTL_VOID )
    {
        DLOG::DLogFailMessage( (*mySwitchPin.Begin()).GetSlotNumber()[ SITE_1 ], 0, 0, "PWR_PIN is not in the selection, test cannot be runned", "");
        return DCVAPI::DIAGSTATUS_FAIL;
    }
    //init triggerPin (needed for some test with undefined transients)
    VI.Connect( myTriggerPin, VI_TO_DUT, VI_MODE_REMOTE );
    VI.ConnectDZ( myTriggerPin, VI_MODE_REMOTE );
    VI.Gate(myTriggerPin, VI_GATE_ON);
    VI.ForceV( myTriggerPin, 2.0, 20.0 );
    connectBypass( myTriggerPin, true );
    connectCbit( myTriggerPin, false );  
    
    //init switchPin and pwr_pin (needed for low-current-range in combination with some tests)
    //for some tests (or parts of tests) this pin may not be used.
    if( XMLPARAM_useSwitchPin )
    {
        VI.Connect( mySwitchPin, VI_TO_DUT, VI_MODE_LOCAL ); //changed to local since using gatedriver
        VI.ConnectDZ( mySwitchPin, VI_MODE_LOCAL );
        VI.Gate(mySwitchPin, VI_GATE_ON);
        VI.ForceV( mySwitchPin, 0.0, 20.0 );
        dump( mySwitchPin, "SWITCHPIN_AD5560_DPS_REG1", AD5560_DPS_REG1, true);
        
        VI.Connect( myPwrPin, VI_TO_DUT, VI_MODE_REMOTE );
        VI.ConnectDZ( myPwrPin, VI_MODE_REMOTE );
        VI.Gate(myPwrPin, VI_GATE_ON);
        VI.SetClampsI( myPwrPin, 0.3, -0.1 );
        VI.ForceV( myPwrPin, 5.0, 6.0 ); //directly power-on the IC
    }
    
    LoadBoardSupport().init_VIS72_TESTDIB();

    LoadBoardSupport().connect_MOD_Load( VIS72_TESTDIB_Module_1 , VIS72_TESTDIB_Channel_Select_Mod_All, VIS72_TESTDIB_Gang_Resistor_VariantAll_R_None , VIS72_TESTDIB_Gang_C_None, true, false );
        
    DCVSelectMode( SELECT_SERIAL );
 
    while( DCVSelectNextPins( mypins ))
    {
        
        if( notfirstTime )
        {
            continue;
        }
        //look if mypins is pin TRIGGER_PIN or SWITCH_PIN, if so skip the loop
        PinMLIter pinIter = mypins.Begin();
        int channel = (*UTL_GetInternalPinML(mypins).Begin()).GetBoardChannel();
        if( channel == TRIGGER_PIN )
        {
            myTriggerPin = *pinIter;
            continue;
        }
        if( channel == SWITCH_PIN )
        {
            mySwitchPin = *pinIter;
            continue;
        }
        if( channel == PWR_PIN )
        {
            mySwitchPin = *pinIter;
            continue;
        }
        //set clamps once to the max possible value
        VI.SetClampsI( mypins, 1.0, -0.1 );
        /***********************************************************************/
        /*                         Voltage Change                              */
        /***********************************************************************/
        if( 1  ==  test) 
        {
            /* generate the right settings */
            int compensation = row % 3;
            VI_COMPENSATION_TYPE compType;
            if( 0 == compensation )
            {
                compType = VI_COMP_MIN_RISE_TIME; //0 is fastest option
            }
            else if( 1 == compensation )
            {
                compType = VI_COMP_MIN_OVERSHOOT; //7 is slowest option
            }
            else if( 2 == compensation )
            {
                compType = VI_COMP_MIN_SETTLING_TIME; //3 normal option
            }
            
            //select the right capacitor which belongs to the current row
            VIS72_TESTDIB_Gang_Capacitor cap = VIS72_TESTDIB_Gang_C_None;
            
            switch( row )
            {
                case 1:
                case 2:
                case 3:
                    cap = VIS72_TESTDIB_Gang_C_1nF;
                    break;
                case 4:
                case 5:
                case 6:
                    cap = VIS72_TESTDIB_Gang_C_10nF;
                    break;
                case 7:
                case 8:
                case 9:
                    cap = VIS72_TESTDIB_Gang_C_100nF;
                    break;
                case 10:
                case 11:
                case 12:
                    cap = VIS72_TESTDIB_Gang_C_1uF;
                    break;
                case 13:
                case 14:
                case 15:
                    cap = VIS72_TESTDIB_Gang_C_10uF;
                    break;
                case 16:
                case 17:
                case 18:
                    cap = VIS72_TESTDIB_Gang_C_100uF;
                    break;
                default:
                    cap = VIS72_TESTDIB_Gang_C_None;
                    break;
            }
            
            //select the right current range and voltage jump, which belongs
            //to the colum
            double currentRange;
            double voltageRange;
            double voltageLevelChange;
            switch( collumn )
            {
                case 1: //a
                    currentRange = VIS72::VI::MAX_I_MI6;
                    voltageRange = VIS72::VI::MAX_V_FV0;
                    voltageLevelChange = 2.0;
                    break;
                case 2: //b
                    currentRange = VIS72::VI::MAX_I_MI5;
                    voltageRange = VIS72::VI::MAX_V_FV1;
                    voltageLevelChange = 3.0;
                    break;
                case 3: //c
                    currentRange = VIS72::VI::MAX_I_MI4;
                    voltageRange = VIS72::VI::MAX_V_FV2;
                    voltageLevelChange = 10.0;
                    break;
                case 4: //d
                    currentRange = VIS72::VI::MAX_I_MI3;
                    voltageRange = VIS72::VI::MAX_V_FV2;
                    voltageLevelChange = 10.0;
                    break;
                case 5: //e
                    currentRange = VIS72::VI::MAX_I_MI2;
                    voltageRange = VIS72::VI::MAX_V_FV2;
                    voltageLevelChange = 10.0;
                    break;
                case 6: //f
                    currentRange = VIS72::VI::MAX_I_MI1;
                    voltageRange = VIS72::VI::MAX_V_FV2;
                    voltageLevelChange = 10.0;
                    break;
                case 7: //g
                    currentRange = VIS72::VI::MAX_I_MI0;
                    voltageRange = VIS72::VI::MAX_V_FV2;
                    voltageLevelChange = 10.0;
                    break;
                default:
                    currentRange = VIS72::VI::MAX_I_MI4;
                    voltageRange = VIS72::VI::MAX_V_FV2;
                    voltageLevelChange = 10.0;
                    break;
            }
            
            std::cout << "voltageRange " << voltageRange << std::endl;
            std::cout << "currentRange " << currentRange << std::endl;
            std::cout << "capacitor " << cap << std::endl;
            std::cout << "on non-switchable header, connect capacitor with value: " << LoadBoardSupport().retrieveGangCapValue( cap ) << std::endl;
            //set the loadboard in the right state
            LoadBoardSupport().connect_MOD_Load( VIS72_TESTDIB_Module_4 , VIS72_TESTDIB_Channel_Select_Mod_0, VIS72_TESTDIB_Gang_Resistor_VariantAll_R_None , cap );
            
            //discharge capacitor
            VI.Gate(mypins, VI_GATE_OFF_HIZ);
            /* Disconnect the pins before any setting can be made */
            VI.Disconnect(mypins);
            VI.ForceV( mypins, 0.0, voltageRange );
            VI.SetMeasureIRange( mypins, 25e-3 );
            VI.Connect( mypins, VI_TO_DUT, VI_MODE_REMOTE );
            VI.ConnectDZ( mypins, VI_MODE_REMOTE );
            VI.Gate( mypins, VI_GATE_ON );
            if( currentRange < 20e-3 )
            {
                std::cout << "currentRange " << VI.GetMeasureIRange( mypins ) << std::endl;
                TIME.Wait( ( LoadBoardSupport().retrieveGangCapValue( cap ) * 5e6 ) /  ( 250e-6 / 5e-6 ) );
                std::cout << "dischargeTime " << ( LoadBoardSupport().retrieveGangCapValue( cap ) * 5e6 ) /  ( 250e-6 / 5e-6 ) << std::endl;
            }
            else
            {
                TIME.Wait( 0.2  ); //discharge any capacitance
            }
            
            VI.Gate(mypins, VI_GATE_OFF_HIZ);
            /* Disconnect the pins before any setting can be made */
            VI.Disconnect(mypins);
            
            VI.SetMeasureIRange( mypins, currentRange );
            VI.Connect( mypins, VI_TO_DUT, VI_MODE_REMOTE );
            VI.ConnectDZ( mypins, VI_MODE_REMOTE );
                
            VI.Gate( mypins, VI_GATE_ON );
            VI.SetBandwidthV( mypins, compType, LoadBoardSupport().getGangCapacitorValue( cap ) );
            std::cout << "capacitorValue " << LoadBoardSupport().getGangCapacitorValue( cap ) << std::endl;
            std::cout << "compType " << compType << std::endl;
            
            std::cout << "currentRange " << VI.GetMeasureIRange( mypins ) << std::endl;
            TIME.Wait( 0.2 ); //stable wait, but could be optimized
            //this is the point that the transient is generated
            VI.ForceV( mypins, voltageLevelChange, voltageRange );
            
             if( currentRange < 20e-3 )
            {
                double waitTime = 0.0;
                waitTime = (( LoadBoardSupport().retrieveGangCapValue( cap ) * 5e6 ) /  ( currentRange / 5e-6 ));
                TIME.Wait( waitTime  ); //stable wait, but could be optimized
                std::cout << "waitTime " << waitTime << std::endl;
            }
            else
            {
                TIME.Wait( 0.2 ); //stable wait, but could be optimezed
            }
            
            VI.ForceV( mypins, 0, voltageRange );
            
            TIME.Wait( 0.2 ); //stable wait, but could be optimized
            
            VI.Gate( mypins, VI_GATE_OFF_HIZ );
            VI.Disconnect( mypins );

        }
        /***********************************************************************/
        /*                         Current RANGE Change                        */
        /***********************************************************************/
        else
        if( 2  ==  test) 
        {
            //select the right capacitor which belongs to the current row
            VIS72_TESTDIB_Gang_Capacitor cap = VIS72_TESTDIB_Gang_C_None;

            int mod = row % 4;
            
            if( ( 1 == mod ) || ( 2 == mod ) )
            {
                cap = VIS72_TESTDIB_Gang_C_10uF;
            }
            else if( ( 0 == mod ) || ( 3 == mod ) )
            {
                cap = VIS72_TESTDIB_Gang_C_100uF;
            }
            
            int compensation = row % 2;
            VI_COMPENSATION_TYPE compType;
            if( 0 == compensation )
            {
                compType = VI_COMP_MIN_RISE_TIME;
            }
            else
            if( 1 == compensation )
            {
                compType = VI_COMP_MIN_OVERSHOOT;
            }
            
            double testVoltage;
            double currentRangeFrom;
            double currentRangeTo;
            double voltageRange;
            switch( row )
            {
                case 1:
                case 2:
                case 3:
                case 4:
                    testVoltage         = 10;
                    currentRangeFrom    = VIS72::VI::MAX_I_MI0;
                    currentRangeTo      = VIS72::VI::MAX_I_MI4;
                    voltageRange        = VIS72::VI::MAX_V_FV2;
                    break;
                case 5:
                case 6:
                case 7:
                case 8:
                    testVoltage         = 10;
                    currentRangeFrom    = VIS72::VI::MAX_I_MI4;
                    currentRangeTo      = VIS72::VI::MAX_I_MI0;
                    voltageRange        = VIS72::VI::MAX_V_FV2;
                    break;
                case 9:
                case 10:
                case 11:
                case 12:
                    testVoltage         = 1.25;
                    currentRangeFrom    = VIS72::VI::MAX_I_MI0;
                    currentRangeTo      = VIS72::VI::MAX_I_MI6;
                    voltageRange        = VIS72::VI::MAX_V_FV0;
                    break;
                case 13:
                case 14:
                case 15:
                case 16:
                    testVoltage         = 1.25;
                    currentRangeFrom    = VIS72::VI::MAX_I_MI6;
                    currentRangeTo      = VIS72::VI::MAX_I_MI0;
                    voltageRange        = VIS72::VI::MAX_V_FV0;
                    break;
                case 17:
                case 18:
                case 19:
                case 20:
                    testVoltage         = 3.0;
                    currentRangeFrom    = VIS72::VI::MAX_I_MI4;
                    currentRangeTo      = VIS72::VI::MAX_I_MI5;
                    voltageRange        = VIS72::VI::MAX_V_FV1;
                    break;
                case 21:
                case 22:
                case 23:
                case 24:
                    testVoltage         = 3.0;
                    currentRangeFrom    = VIS72::VI::MAX_I_MI5;
                    currentRangeTo      = VIS72::VI::MAX_I_MI4;
                    voltageRange        = VIS72::VI::MAX_V_FV1;
                    break;
                default:
                    testVoltage         = 10;
                    currentRangeFrom    = VIS72::VI::MAX_I_MI0;
                    currentRangeTo      = VIS72::VI::MAX_I_MI4;
                    voltageRange        = VIS72::VI::MAX_V_FV2;
                    break;
            }

            
            std::cout << "testVoltage " << testVoltage << std::endl;
            std::cout << "currentRangeFrom " << currentRangeFrom << std::endl;
            std::cout << "currentRangeTo " << currentRangeTo << std::endl;
            std::cout << "capacitor " << cap << std::endl;
            
            //set the loadboard in the right state and connect the right capacitor
            LoadBoardSupport().connect_MOD_Load( VIS72_TESTDIB_Module_1 , VIS72_TESTDIB_Channel_Select_Mod_0, VIS72_TESTDIB_Gang_Resistor_VariantAll_R_None , VIS72_TESTDIB_Gang_C_None );
            
            VI.Gate(mypins, VI_GATE_OFF_HIZ);
            /* Disconnect the pins before any setting can be made */
            VI.Disconnect(mypins);
            
            //when the current-rangefrom is smaller then 25e-3, the capacitor of 100uF needs to be filled first.
            //charging of the capacitor is done with the 25mA range
            if( currentRangeFrom < 25e-3 )
            {
                VI.SetMeasureIRange( mypins, 25e-3 );
                VI.ForceV( mypins, testVoltage, 20 );
                VI.Connect( mypins, VI_TO_DUT, VI_MODE_REMOTE );
                VI.ConnectDZ( mypins, VI_MODE_REMOTE );
                VI.Gate( mypins, VI_GATE_ON );  
                TIME.Wait( 0.2 ); //4mS per volt for a 100uF capacitor. so 0.2s is sufficient for 50V
            }
            
            //when the pre-charge is done the first range-change is actual already here.
            //it's always a rangechange within the 20V range
            VI.SetMeasureIRange( mypins, currentRangeFrom );
            VI.SetBandwidthV( mypins, compType,LoadBoardSupport().retrieveGangCapValue( cap ) );
            VI.ForceV( mypins, testVoltage, voltageRange );
            VI.SetMeasureIRange( mypins, currentRangeFrom );
            
            //if precharge not was done, then we need to connect. 
            if( ! (currentRangeFrom < 25e-3 ))
            {
                VI.Connect( mypins, VI_TO_DUT, VI_MODE_REMOTE );
                VI.ConnectDZ( mypins, VI_MODE_REMOTE );
                VI.Gate( mypins, VI_GATE_ON ); 
            }
            if( currentRangeFrom < 250e-3 )
            {
                //wait an additional time, because the range-change to lower range
                //needs some extra time to stabilize
                TIME.Wait( 10 );
            }
                
            TIME.Wait( 0.2 ); //stable wait, but could be optimized
            VI.ClearMeasurements(mypins);
            //do MI measurement
            VI.SetAccuracy(mypins, VI_ACCURACY_LOW);
            TIME.Wait( 0.2 ); //stable wait, but could be optimized
            VI.SetSamplesAverageCount(mypins, 128 );

            TIME.Wait( 0.2 ); //stable wait, but could be optimized

            VI.StartMeasure(mypins, VI_MEASURE_I, VI_MEASURE_SAMPLES);

            TIME.Wait( 0.2 ); //stable wait, but could be optimized

            FloatM1D Result( mypins.GetNumPins() );
            FloatM1D simulatedCurrent( mypins.GetNumPins() );

            const Core::Resource groupRsrc(ipins.GetFilteredTesterBusResource());
            for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
                int slot = sItr.getSlotId();
                VIS72CalData *vis72Caldata = dynamic_cast<VIS72CalData*>(Core::InstrCal::findCalTable(slot));
                if (vis72Caldata == 0)
                    COSMOS_THROW(Cosmos::RuntimeError, "VIS72 VI Calibration", "Cannot obtain cal data instance.");
                vis72Caldata->useDefaults -= VIS72CalData::DPS_MI;
            }

            VI.ReadMeasureAverage ( mypins , Result, simulatedCurrent );
            VI.ClearMeasurements(mypins);

            std::cout << "Result " << Result << std::endl;
            TIME.Wait( 1.0 );
    
            //this is the point where the transient is generated
            //connectCbit( myTriggerPin, true ); 
            VI.ForceV( myTriggerPin, 0.0, 20.0 );
            VI.SetMeasureIRange( mypins, currentRangeTo );
            
            TIME.Wait( 0.2 ); //stable wait, but could be optimized
            
            //empty the capacitor
            VI.ForceV( mypins, 0, voltageRange );
            
            TIME.Wait( 0.2 ); //stable wait, but could be optimized
            
            VI.Gate( mypins, VI_GATE_OFF_HIZ );
            VI.Disconnect( mypins );
            //connectCbit( myTriggerPin, false ); 
            VI.ForceV( myTriggerPin, 2.0, 20.0 );
        }
        /***********************************************************************/
        /*                         Clamp Change                              */
        /***********************************************************************/
        else 
        if( 3 == test ) 
        {
            const double maxCurrentBreadBoard = 2.0; //normally 20mA (all voltages below 25mA are tested on the small board)
            row = row - 1; //because of the difference between indexing for the array and for the table in the document
            std::vector<CURRENT_CLAMP> TRrange;
            getCurrentClampChange( TRrange );
            
            std::cout << "FVrange " << TRrange[row].FV_RANGE << std::endl;
            std::cout << "testVoltage " << TRrange[row].TEST_VOLTAGE << std::endl;
            
            std::cout << "install module " <<  (( MATH.Log( TRrange[row].mod ) /  MATH.Log( 2 )) + 1 )  << std::endl; 
            
            VI.Gate(mypins, VI_GATE_OFF_HIZ);
            /* Disconnect the pins before any setting can be made */
            VI.Disconnect(mypins);
            
            VI.SetMeasureIRange( mypins, TRrange[ row ].MI_RANGE );
            VI.ForceV( mypins, TRrange[ row ].TEST_VOLTAGE, TRrange[ row ].FV_RANGE );
            VI.Connect( mypins, VI_TO_DUT, VI_MODE_REMOTE );
            VI.ConnectDZ( mypins, VI_MODE_REMOTE );
            VI.Gate( mypins, VI_GATE_ON );
        
            //give the low-current-ranges some time to fill the capacitor
            if( TRrange[row].MI_RANGE < maxCurrentBreadBoard )
            {
                double waitTime = 0.0;
                waitTime = (( LoadBoardSupport().retrieveGangCapValue( TRrange[row].cap ) * 5e6 ) /  ( TRrange[row].MI_RANGE / 5e-6 ));
                TIME.Wait( waitTime  ); //stable wait, but could be optimized
                std::cout << "waitTime " << waitTime << std::endl;
            }
            VI.SetBandwidthV( mypins, (TRrange[ row ].compensation ), LoadBoardSupport().getGangCapacitorValue( TRrange[row].cap ) );
            
            //print out the values which needs to be connected when doing the lower-currentranges.
            //because then the test needs to be done with the manual-loadboard
            if( TRrange[ row ].MI_RANGE < maxCurrentBreadBoard )
            {
                LoadBoardSupport().retrieveGangResValue( TRrange[row].mod, TRrange[row].res, valueStruct );
                std::cout << "be sure to switch on the option ""Use switchPin"" in smc+" << std::endl;
                std::cout << "on non-switchable header, connect resistor with value: " <<  valueStruct.resistorValue << std::endl;
                std::cout << "on non-switchable header, connect capacitor with value: " << LoadBoardSupport().retrieveGangCapValue( TRrange[row].cap ) << std::endl;
                std::cout << "on switchable header, connect a short: " << LoadBoardSupport().retrieveGangCapValue( TRrange[row].cap ) << std::endl;
                TIME.Wait( 2.0 ); //set breakpoint here
            }
            
            if( 1 == collumn )
            {  
                //connect the short connection on the module, because the short is used for creating a clamp condition.
                if( TRrange[ row ].MI_RANGE > maxCurrentBreadBoard )
                {
                    //connect the right resistor and capacitor which belongs to this part of the test
                    LoadBoardSupport().connect_MOD_Load( TRrange[row].mod , VIS72_TESTDIB_Channel_Select_Mod_All,TRrange[row].res, TRrange[row].cap );
                    LoadBoardSupport().connect_MOD_Short( false, TRrange[row].mod );
                }
                else
                {
                    VI.ForceV( mySwitchPin, 0, 20.0 ); //force -2.5V in the 20V-range (25mA) (this disconnects the fet)
                }

                TIME.Wait( 0.2 ); //stable wait, but could be optimized
                
                //this is the point where the transient is generated
                connectCbit( myTriggerPin, true ); 
                //connect the short connection on the module, because the short is used for creating a clamp condition.
                if( TRrange[ row ].MI_RANGE > maxCurrentBreadBoard )
                {
                    LoadBoardSupport().connect_MOD_Short( true, TRrange[row].mod );
                }
                else
                {
                    dumpRegisters( mypins );
                    dump(mypins, "AD5560_COMP_REG2 0", AD5560_COMP_REG2, true );
                    VI_DIAGS().RegWrite(mypins, HAWK::AD5560_COMP_REG2, AD5560_COMP_REG2_GM_WE | (XMLPARAM_gmSetting << AD5560_COMP_REG2_GM_OFFSET));
                    dump(mypins, "AD5560_COMP_REG2 1", AD5560_COMP_REG2, true );
            
                    VI.SetClampsI( mypins, XMLPARAM_clampCurrent, -0.05 ); //set clamp to 0.7Amp this gives 1V-0.7A*0.808Ohm=0.565 is bigger then 500mV
                    VI.ForceV( mypins, XMLPARAM_forceV, TRrange[ row ].FV_RANGE );
                    dumpRegisters( mypins );
                    VI.ForceV( mySwitchPin, 5.0, 20.0 ); //force 10V in the 20V-range (25mA) 
                    dump(mypins, "AD5560_COMP_REG2 2", AD5560_COMP_REG2, true );
                }
            }
            else
            if( 2 == collumn )
            {   
                //connect the short connection on the module, because the short is used for creating a clamp condition.
                if( TRrange[ row ].MI_RANGE > maxCurrentBreadBoard )
                {
                    //connect the right resistor and capacitor which belongs to this part of the test
                    LoadBoardSupport().connect_MOD_Load( TRrange[row].mod , VIS72_TESTDIB_Channel_Select_Mod_All,TRrange[row].res, TRrange[row].cap );
                    LoadBoardSupport().connect_MOD_Short( true, TRrange[row].mod );
                }
                else
                {
                    VI.ForceV( mySwitchPin, 5.0, 20.0 ); //force 10V in the 20V-range (25mA) (this closes the fet)
                }
                TIME.Wait( 0.2 ); //stable wait, but could be optimized
                //this is the point where the transient is generated
                connectCbit( myTriggerPin, true ); 
                
                //disconnect the short, so that the only the resistor remains as load
                if( TRrange[ row ].MI_RANGE > maxCurrentBreadBoard )
                {
                    LoadBoardSupport().connect_MOD_Short( false, TRrange[row].mod );
                }
                else
                {
                    VI.ForceV( mySwitchPin, 0, 20.0 ); //force -2.5 in the 20V-range (25mA)(this opens the fet) 
                }
            }
            
            if( TRrange[ row ].MI_RANGE < maxCurrentBreadBoard )
            {    
                double waitTime = 0.0;
                waitTime = (( LoadBoardSupport().retrieveGangCapValue( TRrange[row].cap ) * 5e6 ) /  ( TRrange[row].MI_RANGE / 5e-6 ));
                TIME.Wait( waitTime  ); //stable wait, but could be optimized
            }
            TIME.Wait( 0.2 );//stable wait, but could be optimized
            
            VI.Gate( mypins, VI_GATE_OFF_HIZ );
            VI.Disconnect( mypins );
            connectCbit( myTriggerPin, false ); 
            
            if( TRrange[ row ].MI_RANGE < maxCurrentBreadBoard )
            {
                VI.ForceV( mySwitchPin, 0.0, 20.0 );
            }
        }
        /***********************************************************************/
        /*                         Load Change                                 */
        /***********************************************************************/
        else
        if( 4 == test ) 
        {
            row = row - 1; //because of the difference between indexing for the array and for the table in the document
            std::vector<LOAD_CHANGE> TRrange;
            getDpsFVLoadChange( TRrange );
            VI.SetClampsI( mypins, 1.0, -0.1 );
            std::cout << "FVrange " << TRrange[row].FV_RANGE << std::endl;
            std::cout << "testVoltage " << TRrange[row].TEST_VOLTAGE << std::endl;
            std::cout << "resistor1 " << TRrange[row].res1 << std::endl;
            std::cout << "resistor2 " << TRrange[row].res2 << std::endl;
            std::cout << "install module " <<  (( MATH.Log( TRrange[row].mod ) /  MATH.Log( 2 )) + 1 )  << std::endl; 
            
            VI.Gate(mypins, VI_GATE_OFF_HIZ);
            /* Disconnect the pins before any setting can be made */
            VI.Disconnect(mypins);
            
            VI.SetMeasureIRange( mypins, TRrange[ row ].MI_RANGE );
            VI.SetBandwidthV( mypins, (TRrange[ row ].compensation ), LoadBoardSupport().getGangCapacitorValue( TRrange[row].cap ) );
            
            VI.ForceV( mypins, TRrange[ row ].TEST_VOLTAGE, TRrange[ row ].FV_RANGE );

            VI.Connect( mypins, VI_TO_DUT, VI_MODE_REMOTE );
            VI.ConnectDZ( mypins, VI_MODE_REMOTE );
            VI.Gate( mypins, VI_GATE_ON );
            //install the right capacitor or resistor
            
            if( TRrange[ row ].MI_RANGE > 2000e-3 )
            {
                if( 1 == collumn )
                {
                    LoadBoardSupport().connect_MOD_Load( TRrange[row].mod , VIS72_TESTDIB_Channel_Select_Mod_0, VIS72_TESTDIB_Gang_Resistor_VariantAll_R_None, TRrange[row].cap );
                    TIME.Wait( 5.0 ); //let the dps settle himself before doing a loadchange
                    //this is the point where the transient is generated
                    connectCbit( myTriggerPin, true ); 
                    //connect the right resistor for 100%-load, without disconnecting the capacitor
                    LoadBoardSupport().connect_MOD_Load( TRrange[row].mod , VIS72_TESTDIB_Channel_Select_Mod_0,TRrange[row].res1, TRrange[row].cap, true, true );            
                }
                else
                if( 2 == collumn )
                {
                    LoadBoardSupport().connect_MOD_Load( TRrange[row].mod , VIS72_TESTDIB_Channel_Select_Mod_0,TRrange[row].res1, TRrange[row].cap, true, true );   
                    TIME.Wait( 5.0 ); //let the dps settle himself before doing a loadchange
                    //this is the point where the transient is generated
                    connectCbit( myTriggerPin, true );                 
                    //disconnect the resistors, without disconnecting the capacitor
                    LoadBoardSupport().connect_MOD_Load( TRrange[row].mod , VIS72_TESTDIB_Channel_Select_Mod_0,VIS72_TESTDIB_Gang_Resistor_VariantAll_R_None, TRrange[row].cap, true, true );  
                }
                if( 3 == collumn )
                {
                    LoadBoardSupport().connect_MOD_Load( TRrange[row].mod , VIS72_TESTDIB_Channel_Select_Mod_0, VIS72_TESTDIB_Gang_Resistor_VariantAll_R_None, TRrange[row].cap );
                    TIME.Wait( 5.0 ); //let the dps settle himself before doing a loadchange
                    //this is the point where the transient is generated
                    connectCbit( myTriggerPin, true ); 
                    //connect the right resistor for 10%-load, without disconnecting the capacitor
                    LoadBoardSupport().connect_MOD_Load( TRrange[row].mod , VIS72_TESTDIB_Channel_Select_Mod_0,TRrange[row].res2, TRrange[row].cap, true, true );            
                }
                else
                if( 4 == collumn )
                {
                    LoadBoardSupport().connect_MOD_Load( TRrange[row].mod , VIS72_TESTDIB_Channel_Select_Mod_0,TRrange[row].res2, TRrange[row].cap, true, true );            
                    TIME.Wait( 5.0 ); //let the dps settle himself before doing a loadchange
                    //this is the point where the transient is generated
                    connectCbit( myTriggerPin, true );  
                    //disconnect the resistors, without disconnecting the capacitor
                    LoadBoardSupport().connect_MOD_Load( TRrange[row].mod , VIS72_TESTDIB_Channel_Select_Mod_0,VIS72_TESTDIB_Gang_Resistor_VariantAll_R_None, TRrange[row].cap, true, true );  
                }
            }
            else
            {
                VI_DIAGS().RegWrite(mypins, HAWK::AD5560_COMP_REG2, AD5560_COMP_REG2_GM_WE | (XMLPARAM_gmSetting << AD5560_COMP_REG2_GM_OFFSET));
                //because then the test needs to be done with the manual-loadboard.
                if( 1 == collumn )
                {
                    LoadBoardSupport().retrieveGangResValue( TRrange[row].mod, TRrange[row].res1, valueStruct );
                    std::cout << "on switchable header install resistor with value: " <<  valueStruct.resistorValue << std::endl;
                    std::cout << "on non-switchable header, connect capacitor with value: " << LoadBoardSupport().retrieveGangCapValue( TRrange[row].cap ) << std::endl;
                    TIME.Wait( 2.0 ); //set breakpoint here
                    VI.ForceV( mySwitchPin, 0.0, 20.0 ); //disconnects the resistor
                    TIME.Wait( 0.2 ); //let the dps settle himself before doing a loadchange
                    //this is the point where the transient is generated
                    connectCbit( myTriggerPin, true ); 
                    //connect the right resistor for 100%-load, without disconnecting the capacitor
                    VI.ForceV( mySwitchPin, 5.0, 20.0 ); //connects the resistor         
                }
                else
                if( 2 == collumn )
                {
                    LoadBoardSupport().retrieveGangResValue( TRrange[row].mod, TRrange[row].res1, valueStruct );
                    std::cout << "on switchable header install resistor with value: " <<  valueStruct.resistorValue << std::endl;
                    std::cout << "on non-switchable header, connect capacitor with value: " << LoadBoardSupport().retrieveGangCapValue( TRrange[row].cap ) << std::endl;
                    TIME.Wait( 2.0 ); //set breakpoint here
                    VI.ForceV( mySwitchPin, 5.0, 20.0 ); //connects the resistor
                    TIME.Wait( 0.2 ); //let the dps settle himself before doing a loadchange
                    //this is the point where the transient is generated
                    connectCbit( myTriggerPin, true );                 
                    //disconnect the resistors, without disconnecting the capacitor
                    VI.ForceV( mySwitchPin, 0.0, 20.0 ); //disconnects the resistor 
                }
                if( 3 == collumn )
                {
                    LoadBoardSupport().retrieveGangResValue( TRrange[row].mod, TRrange[row].res2, valueStruct );
                    std::cout << "on switchable header install resistor with value: " <<  valueStruct.resistorValue << std::endl;
                    std::cout << "on non-switchable header, connect capacitor with value: " << LoadBoardSupport().retrieveGangCapValue( TRrange[row].cap ) << std::endl;
                    TIME.Wait( 2.0 ); //set breakpoint here
                    VI.ForceV( mySwitchPin, 0.0, 20.0 ); //disconnects the resistor                    
                    TIME.Wait( 0.2 ); //let the dps settle himself before doing a loadchange
                    //this is the point where the transient is generated
                    connectCbit( myTriggerPin, true ); 
                    //connect the right resistor for 10%-load, without disconnecting the capacitor
                    VI.ForceV( mySwitchPin, 5.0, 20.0 ); //connects the resistor                           
                }
                else
                if( 4 == collumn )
                {        
                    LoadBoardSupport().retrieveGangResValue( TRrange[row].mod, TRrange[row].res2, valueStruct );
                    std::cout << "on switchable header install resistor with value: " <<  valueStruct.resistorValue << std::endl;
                    std::cout << "on non-switchable header, connect capacitor with value: " << LoadBoardSupport().retrieveGangCapValue( TRrange[row].cap ) << std::endl;                    
                    TIME.Wait( 2.0 ); //set breakpoint here
                    VI.ForceV( mySwitchPin, 5.0, 20.0 ); //connects the resistor                       
                    TIME.Wait( 0.2 ); //let the dps settle himself before doing a loadchange
                    //this is the point where the transient is generated
                    connectCbit( myTriggerPin, true );  
                    //disconnect the resistors, without disconnecting the capacitor
                    VI.ForceV( mySwitchPin, 0.0, 20.0 ); //disconnects the resistor                    
                }
            }
        
            
            TIME.Wait( 5.0 ); //stable wait, but could be optimized
            
            VI.Gate( mypins, VI_GATE_OFF_HIZ );
            VI.Disconnect( mypins );
            connectCbit( myTriggerPin, false );
            VI.ForceV( mySwitchPin, 0.0, 20.0 );
        }
        /***********************************************************************/
        /*                         PCL-current Change                                 */
        /***********************************************************************/
        else
        if( 5 == test )
        {
            row = row - 1; //because of the difference between indexing for the array and for the table in the document
            std::vector<PCL_SETTLING> TRrange;
            getPCLCurrentChange( TRrange );
            
            Delta_PSU_EthSupport().initDelta("10.0.100.9" );
            Delta_PSU_EthSupport().setCurrent( 0.05 );
            Delta_PSU_EthSupport().setVoltage( 1.5 );
                    
            std::cout << "SIRange " << TRrange[row].SI_RANGE << std::endl;
            
            std::cout << "remove any module " << std::endl;
            std::cout << "set the delta supply to " << TRrange[row].VLOAD + 0.5 << " V" << std::endl; 
            std::cout << "set the LT1963 board to " << TRrange[row].VLOAD << " V " << std::endl;
            std::cout << "connect a capacitor of " << TRrange[row].cap << " F " << std::endl;
             
            LoadBoardSupport().connect_PCL_Load( VIS72_TESTDIB_Channel_Select_PCL_All, TRrange[row].res );
            
            if( TRrange[row].VLOAD > 0 )
            {
                LoadBoardSupport().connect_PowerSupply_to_Pcl( VIS72_TESTDIB_POWERSUPPLY_PCL_Mode_HIFtoLoad_LOFtoGND );
                LoadBoardSupport().connect_Breaker( true);
            }
            else
            {
                LoadBoardSupport().connect_PowerSupply_to_Pcl( VIS72_TESTDIB_POWERSUPPLY_PCL_Mode_HIFtoGND_LOFtoLoad );
                LoadBoardSupport().connect_Breaker( true);
            }
            
            VI.Gate(mypins, VI_GATE_OFF_HIZ);
            /* Disconnect the pins before any setting can be made */
            VI.Disconnect(mypins);
            
            VI.SetConfig( mypins, TRrange[ row ].FV_RANGE, TRrange[ row ].SI_RANGE );
            
            VI.Connect( mypins, VI_TO_DUT, VI_MODE_REMOTE );
            VI.ConnectDZ( mypins, VI_MODE_REMOTE );
            VI.Gate( mypins, VI_GATE_ON );
            
            if( 1 == collumn)
            {
                VI.ForceI( mypins, TRrange[ row ].current_1, TRrange[ row ].SI_RANGE );
                
                TIME.Wait( 0.2 );//stable wait, but could be optimized
                
                connectCbit( myTriggerPin, true ); 
                
                VI.ForceI( mypins, TRrange[ row ].current_2, TRrange[ row ].SI_RANGE );

            }
            else
            if( 2 == collumn )
            {
                VI.ForceI( mypins, TRrange[ row ].current_2, TRrange[ row ].SI_RANGE );
                
                TIME.Wait( 0.2 ); //stable wait, but could be optimized
                
                connectCbit( myTriggerPin, true ); 
                
                VI.ForceI( mypins, TRrange[ row ].current_1, TRrange[ row ].SI_RANGE );
            }
            
            TIME.Wait( 0.2 ); //stable wait, but could be optimized
            
            VI.Gate( mypins, VI_GATE_OFF_HIZ );
            VI.Disconnect( mypins );
            connectCbit( myTriggerPin, false ); 
            Delta_PSU_EthSupport().DeinitDelta();
        }
        /***********************************************************************/
        /*                         PCL-DUT turn on/off                         */
        /***********************************************************************/
        else
        if( 6 == test )
        {    
            row = row - 1; //because of the difference between indexing for the array and for the table in the document
            std::vector<PCL_SETTLING> TRrange;
            getPCLDutOnOff( TRrange );
            
            std::cout << "SIRange " << TRrange[row].SI_RANGE << std::endl;
            
            std::cout << "remove any module " << std::endl;
            std::cout << "set the delta supply to " << TRrange[row].VLOAD + 0.5 << " V" << std::endl; 
            std::cout << "set the MIC2950 board to " << TRrange[row].VLOAD << " V " << std::endl;
            std::cout << "connect a capacitor of " << TRrange[row].cap << " F " << std::endl;
            
            Keithley_GPIBSupport().setVoltage( TRrange[row].VLOAD );
             
            LoadBoardSupport().connect_PCL_Load( VIS72_TESTDIB_Channel_Select_PCL_0, VIS72_TESTDIB_PCL_R_0R25 );
            
            if( TRrange[row].VLOAD > 0 )
            {
                LoadBoardSupport().connect_PowerSupply_to_Pcl( VIS72_TESTDIB_POWERSUPPLY_PCL_Mode_HIFtoLoad_LOFtoGND );
                LoadBoardSupport().connect_Breaker( true);
            }
            else
            {
                LoadBoardSupport().connect_PowerSupply_to_Pcl( VIS72_TESTDIB_POWERSUPPLY_PCL_Mode_HIFtoGND_LOFtoLoad );
                LoadBoardSupport().connect_Breaker( true);
            }
            
            VI.Gate(mypins, VI_GATE_OFF_HIZ);
            /* Disconnect the pins before any setting can be made */
            VI.Disconnect(mypins);
            
            VI.SetConfig( mypins, TRrange[ row ].FV_RANGE, TRrange[ row ].SI_RANGE );
            
            std::cout << "current " << TRrange[ row ].current_2 << std::endl;
            std::cout << "Range " << TRrange[ row ].SI_RANGE << std::endl;
            
            VI.Connect( mypins, VI_TO_DUT, VI_MODE_REMOTE );
            VI.ConnectDZ( mypins, VI_MODE_REMOTE );
            VI.Gate( mypins, VI_GATE_ON );
            VI.ForceI( mypins, TRrange[ row ].current_2, TRrange[ row ].SI_RANGE );

            if( 1 == collumn)
            {
                LoadBoardSupport().connect_Breaker( true);
                TIME.Wait( 0.2 ); //stable wait, but could be optimized
                connectCbit( myTriggerPin, true ); 
                LoadBoardSupport().connect_Breaker( false);

            }
            else
            if( 2 == collumn )
            {
                LoadBoardSupport().connect_Breaker( false);
                TIME.Wait( 0.2 ); //stable wait, but could be optimized
                connectCbit( myTriggerPin, true ); 
                LoadBoardSupport().connect_Breaker( true );
            }
            
            TIME.Wait( 0.2 ); //stable wait, but could be optimized
            
            VI.Gate( mypins, VI_GATE_OFF_HIZ );
            VI.Disconnect( mypins );
            connectCbit( myTriggerPin, false ); 
        }
        /***********************************************************************/
        /*                         PCL-DUT Voltage-step                        */
        /***********************************************************************/
        else
        if( 7 == test )
        {
            Delta_PSU_EthSupport().initDelta("10.0.100.9" );
            Delta_PSU_EthSupport().setCurrent( 0.05 );
            Delta_PSU_EthSupport().setVoltage( 0.0 );
            
            row = row - 1; //because of the difference between indexing for the array and for the table in the document
            std::vector<PCL_SETTLING> TRrange;
            getPCLDutOnOff( TRrange );
            
            std::cout << "SIRange " << TRrange[row].SI_RANGE << std::endl;
            
            std::cout << "remove any module " << std::endl;
            std::cout << "set the delta supply to " << TRrange[row].VLOAD + 0.5 << " V" << std::endl; 
            std::cout << "set the MIC2950 board to " << TRrange[row].VLOAD << " V " << std::endl;
            std::cout << "connect a capacitor of " << TRrange[row].cap << " F " << std::endl;
             
            LoadBoardSupport().connect_PCL_Load( VIS72_TESTDIB_Channel_Select_PCL_All, VIS72_TESTDIB_PCL_R_0R25 );
            
            if( TRrange[row].VLOAD > 0 )
            {
                LoadBoardSupport().connect_PowerSupply_to_Pcl( VIS72_TESTDIB_POWERSUPPLY_PCL_Mode_HIFtoLoad_LOFtoGND );
                LoadBoardSupport().connect_Breaker( true);
            }
            else
            {
                LoadBoardSupport().connect_PowerSupply_to_Pcl( VIS72_TESTDIB_POWERSUPPLY_PCL_Mode_HIFtoGND_LOFtoLoad );
                LoadBoardSupport().connect_Breaker( true);
            }
            
            VI.Gate(mypins, VI_GATE_OFF_HIZ);
            /* Disconnect the pins before any setting can be made */
            VI.Disconnect(mypins);
            
            VI.SetConfig( mypins, TRrange[ row ].FV_RANGE, TRrange[ row ].SI_RANGE );
            
            VI.Connect( mypins, VI_TO_DUT, VI_MODE_REMOTE );
            VI.ConnectDZ( mypins, VI_MODE_REMOTE );
            VI.Gate( mypins, VI_GATE_ON );
            VI.ForceI( mypins, TRrange[ row ].current_2, TRrange[ row ].SI_RANGE );
            
            if( 1 == collumn)
            {
                Delta_PSU_EthSupport().setVoltage( 0.0 );
                TIME.Wait( 5.0 ); //stable wait, but could be optimized
                connectCbit( myTriggerPin, true ); 
                Delta_PSU_EthSupport().setVoltage( 1.5 );

            }
            else
            if( 2 == collumn )
            {
                Delta_PSU_EthSupport().setVoltage( 1.5 );
                TIME.Wait( 5.0 ); //stable wait, but could be optimized
                connectCbit( myTriggerPin, true ); 
                Delta_PSU_EthSupport().setVoltage( 0.0 );
            }
            
            TIME.Wait( 5.0 ); //stable wait, but could be optimized
            
            VI.Gate( mypins, VI_GATE_OFF_HIZ );
            VI.Disconnect( mypins );
            connectCbit( myTriggerPin, false ); 
            Delta_PSU_EthSupport().DeinitDelta();
        }
        /***********************************************************************/
        /*                         PCL-DUT Current-range-change                */
        /***********************************************************************/
        else
        if( 8 == test )
        {
            row = row - 1; //because of the difference between indexing for the array and for the table in the document
            std::vector<PCL_CURRENT_RANGE> TRrange;
            getPCLCurrentRangeChange( TRrange );
            
            std::cout << "connect a capacitor of " << TRrange[row].cap << " F " << std::endl;
            
            VI.Gate(mypins, VI_GATE_OFF_HIZ);
            /* Disconnect the pins before any setting can be made */
            VI.Disconnect(mypins);
            
            if( 1 == collumn)
            {
                VI.SetConfig( mypins, TRrange[row].FV_RANGE_1, TRrange[row].SI_RANGE_1 );
                VI.ForceI( mypins, TRrange[row].current_1, TRrange[row].SI_RANGE_1);
            }
            else
            if( 2 == collumn )
            {
                VI.SetConfig( mypins, TRrange[row].FV_RANGE_2, TRrange[row].SI_RANGE_2 ); 
                VI.ForceI( mypins, TRrange[row].current_2, TRrange[row].SI_RANGE_2);
            }
            

            VI.Connect( mypins, VI_TO_DUT, VI_MODE_REMOTE );
            VI.ConnectDZ( mypins, VI_MODE_REMOTE );
            VI.Gate( mypins, VI_GATE_ON );
   
            //TIME.Wait( 0.1 ); //stable wait, but could be optimized
            
            //now generate the transient
            if( 1 == collumn)
            {
                VI.ForceI( mypins, TRrange[row].current_2, TRrange[row].SI_RANGE_2);
                connectCbit( myTriggerPin, true ); 
            }
            else
            if( 2 == collumn )
            {
                VI.ForceI( mypins, TRrange[row].current_1, TRrange[row].SI_RANGE_1);
                connectCbit( myTriggerPin, true ); 
            }
            
            TIME.Wait( 2.0 ); 
            VI.Gate( mypins, VI_GATE_OFF_HIZ );
            VI.Disconnect( mypins );
            connectCbit( myTriggerPin, false ); 
        }
        /***********************************************************************/
        /*                         Temporary_test                              */
        /***********************************************************************/
        else
        if( 9 == test )
        {
            LoadBoardSupport().connect_PCL_Load( VIS72_TESTDIB_Channel_Select_PCL_None, VIS72_TESTDIB_PCL_R_0R25 );
            LoadBoardSupport().connect_PowerSupply_to_Pcl( VIS72_TESTDIB_POWERSUPPLY_PCL_Mode_HIFtoLoad_LOFtoGND );
            LoadBoardSupport().connect_DMM_to_Pcl( VIS72_TESTDIB_PCL_R_0R25, VIS72_TESTDIB_DMM_PCL_DCVoltage_Meas );
            LoadBoardSupport().connect_Breaker( true);
            LoadBoardSupport().connect_Breaker( false);
            LoadBoardSupport().connect_Breaker( true);
        }
        /***********************************************************************/
        /*                         Load_test GM=1 and GM=2                     */
        /***********************************************************************/
        else
        if( 10 == test )
        {
            row = row - 1; //because of the difference between indexing for the array and for the table in the document
            std::vector<LOAD_CHANGE> TRrange;
            getDpsFVLoadChange( TRrange );
            
            std::cout << "FVrange " << TRrange[row].FV_RANGE << std::endl;
            std::cout << "testVoltage " << TRrange[row].TEST_VOLTAGE << std::endl;
            std::cout << "resistor1 " << TRrange[row].res1 << std::endl;
            std::cout << "resistor2 " << TRrange[row].res2 << std::endl;
            std::cout << "install module " <<  (( MATH.Log( TRrange[row].mod ) /  MATH.Log( 2 )) + 1 )  << std::endl; 
            
            VI.Gate(mypins, VI_GATE_OFF_HIZ);
            /* Disconnect the pins before any setting can be made */
            VI.Disconnect(mypins);
            
            VI.SetConfig( mypins, TRrange[ row ].FV_RANGE, TRrange[ row ].MI_RANGE );
            
            VI.ForceV( mypins, TRrange[ row ].TEST_VOLTAGE, TRrange[ row ].FV_RANGE );
            
            VI.Connect( mypins, VI_TO_DUT, VI_MODE_REMOTE );
            VI.ConnectDZ( mypins, VI_MODE_REMOTE );
            VI.Gate( mypins, VI_GATE_ON );
            VI_DIAGS().RegWrite(mypins, HAWK::AD5560_COMP_REG2, AD5560_COMP_REG2_GM_WE | (XMLPARAM_gmSetting << AD5560_COMP_REG2_GM_OFFSET));

            //install the right capacitor or resistor
            
            if( 1 == collumn )
            {
                LoadBoardSupport().connect_MOD_Load( TRrange[row].mod , VIS72_TESTDIB_Channel_Select_Mod_All, VIS72_TESTDIB_Gang_Resistor_VariantAll_R_None, TRrange[row].cap );
            }
            
            if( 1 == collumn )
            {
                LoadBoardSupport().connect_MOD_Load( TRrange[row].mod , VIS72_TESTDIB_Channel_Select_Mod_All, VIS72_TESTDIB_Gang_Resistor_VariantAll_R_None, TRrange[row].cap );
                TIME.Wait( 0.2 ); //let the dps settle himself before doing a loadchange
                //this is the point where the transient is generated
                connectCbit( myTriggerPin, true ); 
                //connect the right resistor for 100%-load, without disconnecting the capacitor
                LoadBoardSupport().connect_MOD_Load( TRrange[row].mod , VIS72_TESTDIB_Channel_Select_Mod_All,TRrange[row].res1, TRrange[row].cap, true, true );            
            }
            else
            if( 2 == collumn )
            {
                LoadBoardSupport().connect_MOD_Load( TRrange[row].mod , VIS72_TESTDIB_Channel_Select_Mod_All,TRrange[row].res1, TRrange[row].cap, true, true );   
                TIME.Wait( 0.2 ); //let the dps settle himself before doing a loadchange
                //this is the point where the transient is generated
                connectCbit( myTriggerPin, true );                 
                //disconnect the resistors, without disconnecting the capacitor
                LoadBoardSupport().connect_MOD_Load( TRrange[row].mod , VIS72_TESTDIB_Channel_Select_Mod_All,VIS72_TESTDIB_Gang_Resistor_VariantAll_R_None, TRrange[row].cap, true, true );  
            }
            if( 3 == collumn )
            {
                LoadBoardSupport().connect_MOD_Load( TRrange[row].mod , VIS72_TESTDIB_Channel_Select_Mod_All, VIS72_TESTDIB_Gang_Resistor_VariantAll_R_None, TRrange[row].cap );
                TIME.Wait( 0.2 ); //let the dps settle himself before doing a loadchange
                //this is the point where the transient is generated
                connectCbit( myTriggerPin, true ); 
                //connect the right resistor for 10%-load, without disconnecting the capacitor
                LoadBoardSupport().connect_MOD_Load( TRrange[row].mod , VIS72_TESTDIB_Channel_Select_Mod_All,TRrange[row].res2, TRrange[row].cap, true, true );            
            }
            else
            if( 4 == collumn )
            {
                LoadBoardSupport().connect_MOD_Load( TRrange[row].mod , VIS72_TESTDIB_Channel_Select_Mod_All,TRrange[row].res2, TRrange[row].cap, true, true );            
                TIME.Wait( 0.2 ); //let the dps settle himself before doing a loadchange
                //this is the point where the transient is generated
                connectCbit( myTriggerPin, true );  
                //disconnect the resistors, without disconnecting the capacitor
                LoadBoardSupport().connect_MOD_Load( TRrange[row].mod , VIS72_TESTDIB_Channel_Select_Mod_All,VIS72_TESTDIB_Gang_Resistor_VariantAll_R_None, TRrange[row].cap, true, true );  
            }
            
            TIME.Wait( 0.2 ); //stable wait, but could be optimized
            
            VI.Gate( mypins, VI_GATE_OFF_HIZ );
            VI.Disconnect( mypins );
            connectCbit( myTriggerPin, false );  
        }
        /***********************************************************************/
        /*                         Voltage Change 5uA                          */
        /***********************************************************************/
        if( 11  ==  test) 
        {
            /* generate the right settings */
            int compensation = row % 3;
            VI_COMPENSATION_TYPE compType;
            if( 0 == compensation )
            {
                compType = VI_COMP_MIN_RISE_TIME; //0 is fastest option
            }
            else if( 1 == compensation )
            {
                compType = VI_COMP_MIN_OVERSHOOT; //7 is slowest option
            }
            else if( 2 == compensation )
            {
                compType = VI_COMP_MIN_SETTLING_TIME; //3 normal option
            }
            
            //select the right capacitor which belongs to the current row
            VIS72_TESTDIB_Gang_Capacitor cap = VIS72_TESTDIB_Gang_C_None;
  
            switch( row )
            {
                case 1:
                case 2:
                case 3:
                    cap = VIS72_TESTDIB_Gang_C_10nF;
                    break;
                case 4:
                case 5:
                case 6:
                    cap = VIS72_TESTDIB_Gang_C_100nF;
                    break;
                case 7:
                case 8:
                case 9:
                    cap = VIS72_TESTDIB_Gang_C_1nF; //1nF is replaced temporary by 470nF on hardware_module_1
                    //so when the loadboard switches on the 1nF, a 470nF is switched on
                    break;
                case 10:
                case 11:
                case 12:
                    cap = VIS72_TESTDIB_Gang_C_1uF;
                    break;
                case 13:
                case 14:
                case 15:
                    cap = VIS72_TESTDIB_Gang_C_10uF;
                    break;
                case 16:
                case 17:
                case 18:
                    cap = VIS72_TESTDIB_Gang_C_100uF;
                    break;
                default:
                    cap = VIS72_TESTDIB_Gang_C_None;
                    break;
            }
            
            //select the right current range and voltage jump, which belongs
            //to the colum
            double currentRange;
            double voltageRange;
            double voltageLevelChange;
            double bandWidthSettingCap = 0;
            switch( collumn )
            {
                case 1: //a
                case 2: //b
                case 3: //c
                case 4: //d
                case 5: //e
                case 6: //f
                {
                    std::cout << "NOT valid for this test" << std::endl;
                    break;
                }

                case 7: //g
                    currentRange = VIS72::VI::MAX_I_MI0;
                    voltageRange = VIS72::VI::MAX_V_FV2;
                    voltageLevelChange = 10.0;
                    bandWidthSettingCap = 40e-9;
                    break;
                case 8: //h
                    currentRange = VIS72::VI::MAX_I_MI0;
                    voltageRange = VIS72::VI::MAX_V_FV2;
                    voltageLevelChange = 10.0;
                    bandWidthSettingCap = 100e-9;
                    break;
                case 9: //i
                    currentRange = VIS72::VI::MAX_I_MI0;
                    voltageRange = VIS72::VI::MAX_V_FV2;
                    voltageLevelChange = 10.0;
                    bandWidthSettingCap = 600e-9;
                    break;
                case 10: //j
                    currentRange = VIS72::VI::MAX_I_MI0;
                    voltageRange = VIS72::VI::MAX_V_FV2;
                    voltageLevelChange = 10.0;
                    bandWidthSettingCap = 2e-6;
                    break;
                case 11: //k
                    currentRange = VIS72::VI::MAX_I_MI0;
                    voltageRange = VIS72::VI::MAX_V_FV2;
                    voltageLevelChange = 10.0;
                    bandWidthSettingCap = 10e-6;
                    break;
                default:
                    currentRange = VIS72::VI::MAX_I_MI4;
                    voltageRange = VIS72::VI::MAX_V_FV2;
                    voltageLevelChange = 10.0;
                    bandWidthSettingCap = 0.0;
                    std::cout << "not a valid option is given" << std::endl;
                    break;
            }
            
            std::cout << "voltageRange " << voltageRange << std::endl;
            std::cout << "currentRange " << currentRange << std::endl;
            std::cout << "capacitor " << cap << std::endl;
            //set the loadboard in the right state
            LoadBoardSupport().connect_MOD_Load( VIS72_TESTDIB_Module_1 , VIS72_TESTDIB_Channel_Select_Mod_All, VIS72_TESTDIB_Gang_Resistor_VariantAll_R_None , cap );
            
            VI.Gate(mypins, VI_GATE_OFF_HIZ);
            /* Disconnect the pins before any setting can be made */
            VI.Disconnect(mypins);
            VI.SetMeasureIRange( mypins, 25e-3 );
            VI.ForceV( mypins, 0, voltageRange );
            VI.Connect( mypins, VI_TO_DUT, VI_MODE_REMOTE );
            VI.ConnectDZ( mypins, VI_MODE_REMOTE );
            VI.Gate( mypins, VI_GATE_ON );
            VI.SetBandwidthV( mypins, compType, bandWidthSettingCap );
            TIME.Wait( 0.2 ); //stable wait, but could be optimized
            //this is the point that the transient is generated
            VI.ForceV( mypins, voltageLevelChange, voltageRange );
            TIME.Wait( XMLPARAM_chargeTime ); //stable wait, but could be optimized
            VI.SetMeasureIRange( mypins, currentRange ); //switch to the necessary range
            TIME.Wait( 0.5 ); //wait for 0.5 seconds
            VI.SetMeasureIRange( mypins, 25e-3 ); //to quickly emptying the caps >= 470nf
            VI.ForceV( mypins, 0, voltageRange );
            
            TIME.Wait( 0.2 ); //stable wait, but could be optimized
            VI.Gate( mypins, VI_GATE_OFF_HIZ );
            VI.Disconnect( mypins );

        }
        /***********************************************************************/
        /*                         Load Change IDDQ                            */
        /***********************************************************************/
        else
        if( 12 == test ) 
        {
            row = row - 1; //because of the difference between indexing for the array and for the table in the document
            std::vector<VIS72_IDDQ_WITH_GANG> TRrange;
            getIddqChange( TRrange );
            std::cout << "FVrange " << TRrange[row].FV_RANGE_1 << std::endl;
            std::cout << "CurrentRangeHigh " << TRrange[row].MI_RANGE_1 << std::endl;
            std::cout << "CurrentRangeLow " << TRrange[row].MI_RANGE_2 << std::endl;
            std::cout << "testVoltage " << TRrange[row].TEST_VOLTAGE << std::endl;
            std::cout << "resistor1 " << TRrange[row].res << std::endl;
            std::cout << "install module " <<  (( MATH.Log( TRrange[row].mod ) /  MATH.Log( 2 )) + 1 )  << std::endl; 
            
            VI.Gate(mypins, VI_GATE_OFF_HIZ);
            /* Disconnect the pins before any setting can be made */
            VI.Disconnect(mypins);
            
            PinML mySlavePins = GetSlavePins(mypins, TRrange[row].gang );
            VI.SetConfigIndependent(mySlavePins);
            VI.SetConfigIndependent(mypins);
            std::cout << "slavePins " << mySlavePins << std::endl;
            
            VI.SetConfig(mypins, TRrange[row].FV_RANGE_1, TRrange[row].MI_RANGE_1 );
            VI.SetClampsI( mypins, TRrange[row].MI_RANGE_1, TRrange[row].MI_RANGE_1_MIN );
            VI.SetMeasureIRange( mypins, TRrange[ row ].MI_RANGE_1 );
            VI.SetBandwidthV( mypins, (TRrange[ row ].compensation ), 10e-6 ); //10uF is default switched on
            
            LoadBoardSupport().connect_MOD_Load( TRrange[row].mod , VIS72_TESTDIB_Channel_Select_Mod_All, TRrange[row].res, VIS72_TESTDIB_Gang_C_10uF  );
            
            VI.ForceV( mypins, TRrange[ row ].TEST_VOLTAGE, TRrange[ row ].FV_RANGE_1 );
            VI.Connect( mypins, VI_TO_DUT, VI_MODE_REMOTE );
            VI.ConnectDZ( mypins, VI_MODE_REMOTE );
            VI.Gate( mypins, VI_GATE_ON );
            //install the right capacitor or resistor
            TIME.Wait( 5.0 );
            if( 1 == collumn )
            {
                connectCbit( myTriggerPin, true ); 
                VI.SetMeasureIRange( mypins, TRrange[row].MI_RANGE_2 );
                TIME.Wait( 1.0 );
            }
            else
            if( 2 == collumn )
            {
                VI.SetMeasureIRange( mypins, TRrange[row].MI_RANGE_2 );
                TIME.Wait( 1.0 );
                connectCbit( myTriggerPin, true );
                VI.SetMeasureIRange( mypins, TRrange[row].MI_RANGE_1 );
                TIME.Wait( 1.0 );
            }
            TIME.Wait( 1.0 ); //stable wait, but could be optimized
            
            VI.Gate( mypins, VI_GATE_OFF_HIZ );
            VI.Disconnect( mypins );
            connectCbit( myTriggerPin, false );
            VI.ForceV( mySwitchPin, 0.0, 20.0 );
        }
        /***********************************************************************/
        /*                         GM=1 or 2 test with ganging                 */
        /***********************************************************************/
        else
        if( 13 == test ) 
        {   
            VI.Gate(mypins, VI_GATE_OFF_HIZ);
            /* Disconnect the pins before any setting can be made */
            VI.Disconnect(mypins);
            
            //get slavePins
            PinML mySlavePins = GetSlavePins(mypins, 16);
            VI.SetConfigIndependent(mypins);
            VI.SetConfigIndependent(mySlavePins);
            std::cout << "slavePins " << mySlavePins << std::endl;

            LoadBoardSupport().connect_MOD_Load( VIS72_TESTDIB_Module_1 , VIS72_TESTDIB_Channel_Select_Mod_All, VIS72_TESTDIB_Gang_Resistor_Variant1_R_0R077, VIS72_TESTDIB_Gang_C_None  );
            VI.SetConfig(mypins, 2.5, 16.0 );
            VI.SetClampsI( mypins, XMLPARAM_clampCurrent, -1.6 );
            VI.SetMeasureIRange( mypins, 16.0 );
            VI.ForceV( mypins, XMLPARAM_forceV, 2.5 );
            VI.Connect( mypins, VI_TO_DUT, VI_MODE_REMOTE );
            VI.ConnectDZ( mypins, VI_MODE_REMOTE );
            dump(mypins, "AD5560_COMP_REG2 1", AD5560_COMP_REG2, true );
            VI_DIAGS().RegWrite(mypins, HAWK::AD5560_COMP_REG2, AD5560_COMP_REG2_GM_WE | (XMLPARAM_gmSetting << AD5560_COMP_REG2_GM_OFFSET));
            dump(mypins, "AD5560_COMP_REG2 2", AD5560_COMP_REG2, true );
            
            VI.Gate( mypins, VI_GATE_ON );

            VI.Gate( mypins, VI_GATE_OFF_HIZ );
            VI.Disconnect( mypins );
            notfirstTime = true;
        }
        /***********************************************************************/
        /*                   Test to see all kinds of clamping situation in 1A */
        /***********************************************************************/
        else 
        if(14 == test)
        {
            row = row - 1; //because of the difference between indexing for the array and for the table in the document
            std::vector<CLAMP_OSCILLATION> TRrange;
            getOscillationClamp( TRrange );
            
            std::cout << "vOut " << TRrange[row].vOut << std::endl;
            std::cout << "Iclamp " << TRrange[row].iClamp << std::endl;
            std::cout << "Rshort " << TRrange[row].rShort << std::endl;
            std::cout << "number_test " << row+1 << std::endl;
            std::cout << "GM-setting " << XMLPARAM_gmSetting << std::endl;
            std::cout << "bandwidthV" << XMLPARAM_bandWidth << std::endl;
            
            VI.Gate(mypins, VI_GATE_OFF_HIZ);
            /* Disconnect the pins before any setting can be made */
            VI.Disconnect(mypins);
            
            VI.SetMeasureIRange( mypins, 1.0 );
            //VI.SetClampsI( mypins, TRrange[row].iClamp, -0.05 );
            VI.ForceV( mypins, 0.0, 2.5 );

            
            VI_DIAGS().RegWrite(mypins, HAWK::AD5560_COMP_REG2, AD5560_COMP_REG2_GM_WE | (XMLPARAM_gmSetting << AD5560_COMP_REG2_GM_OFFSET));
            if( 1 == XMLPARAM_bandWidth )
            {
                VI_DIAGS().RegWrite(mypins, HAWK::AD5560_COMP_REG2, AD5560_COMP_REG2_CC1_WE );
                VI_DIAGS().RegWrite(mypins, HAWK::AD5560_COMP_REG2, AD5560_COMP_REG2_CC2_WE );
                VI_DIAGS().RegWrite(mypins, HAWK::AD5560_COMP_REG2, AD5560_COMP_REG2_CC3_WE );
            }
            if( 2 == XMLPARAM_bandWidth )
            {
                VI_DIAGS().RegWrite(mypins, HAWK::AD5560_COMP_REG2, AD5560_COMP_REG2_CC1_WE | AD5560_COMP_REG2_CC1 );
                VI_DIAGS().RegWrite(mypins, HAWK::AD5560_COMP_REG2, AD5560_COMP_REG2_CC2_WE | AD5560_COMP_REG2_CC2 );
                VI_DIAGS().RegWrite(mypins, HAWK::AD5560_COMP_REG2, AD5560_COMP_REG2_CC3_WE | AD5560_COMP_REG2_CC3 );
            }
            
            //fill in the right GM setting, normally for 1.0A range this is 1
            dump(mypins, "AD5560_COMP_REG2 0", AD5560_COMP_REG2, true );
            //VI_DIAGS().RegWrite(mypins, HAWK::AD5560_COMP_REG2, AD5560_COMP_REG2_GM_WE | (XMLPARAM_gmSetting << AD5560_COMP_REG2_GM_OFFSET));
            //dump(mypins, "AD5560_COMP_REG2 1", AD5560_COMP_REG2, true );

            VI.Connect( mypins, VI_TO_DUT, VI_MODE_REMOTE );
            VI.ConnectDZ( mypins, VI_MODE_REMOTE );
            VI.Gate( mypins, VI_GATE_ON );
            VI.ForceV( mypins, 2.5, 2.5 );
            //todo store the oscillation here by means of the scope-picture.
            
            VI.Gate( mypins, VI_GATE_OFF_HIZ );
            VI.Disconnect( mypins );
            
        }
    }
    
    notfirstTime = false;

    return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;

}

void vis72_Dynamic_Specifications::getCurrentClampChange( std::vector<CURRENT_CLAMP> &ranges )
{
    ranges.push_back( CURRENT_CLAMP( VIS72::VI::MAX_I_MI0,          VIS72::VI::MIN_I_MI0,       VIS72::VI::MAX_V_FV2,   4.5,    VIS72_TESTDIB_Gang_Resistor_Variant4_R_None,    VIS72_TESTDIB_Module_4, VIS72_TESTDIB_Gang_C_100nF,     VI_COMP_MIN_OVERSHOOT   ) );
    ranges.push_back( CURRENT_CLAMP( VIS72::VI::MAX_I_MI0,          VIS72::VI::MIN_I_MI0,       VIS72::VI::MAX_V_FV2,   4.5,    VIS72_TESTDIB_Gang_Resistor_Variant4_R_None,    VIS72_TESTDIB_Module_4, VIS72_TESTDIB_Gang_C_100nF,     VI_COMP_MIN_RISE_TIME   ) );
    ranges.push_back( CURRENT_CLAMP( VIS72::VI::MAX_I_MI0,          VIS72::VI::MIN_I_MI0,       VIS72::VI::MAX_V_FV2,   4.5,    VIS72_TESTDIB_Gang_Resistor_Variant4_R_None,    VIS72_TESTDIB_Module_4, VIS72_TESTDIB_Gang_C_1uF,       VI_COMP_MIN_OVERSHOOT   ) );
    ranges.push_back( CURRENT_CLAMP( VIS72::VI::MAX_I_MI0,          VIS72::VI::MIN_I_MI0,       VIS72::VI::MAX_V_FV2,   4.5,    VIS72_TESTDIB_Gang_Resistor_Variant4_R_None,    VIS72_TESTDIB_Module_4, VIS72_TESTDIB_Gang_C_1uF,       VI_COMP_MIN_RISE_TIME   ) );
    
    ranges.push_back( CURRENT_CLAMP( VIS72::VI::MAX_I_MI1,          VIS72::VI::MIN_I_MI1,       VIS72::VI::MAX_V_FV2,   5.6,    VIS72_TESTDIB_Gang_Resistor_Variant4_R_390K_A,  VIS72_TESTDIB_Module_4, VIS72_TESTDIB_Gang_C_100nF,     VI_COMP_MIN_OVERSHOOT   ) );
    ranges.push_back( CURRENT_CLAMP( VIS72::VI::MAX_I_MI1,          VIS72::VI::MIN_I_MI1,       VIS72::VI::MAX_V_FV2,   5.6,    VIS72_TESTDIB_Gang_Resistor_Variant4_R_390K_A,  VIS72_TESTDIB_Module_4, VIS72_TESTDIB_Gang_C_100nF,     VI_COMP_MIN_RISE_TIME   ) );
    ranges.push_back( CURRENT_CLAMP( VIS72::VI::MAX_I_MI1,          VIS72::VI::MIN_I_MI1,       VIS72::VI::MAX_V_FV2,   5.6,    VIS72_TESTDIB_Gang_Resistor_Variant4_R_390K_A,  VIS72_TESTDIB_Module_4, VIS72_TESTDIB_Gang_C_1uF,       VI_COMP_MIN_OVERSHOOT   ) );
    ranges.push_back( CURRENT_CLAMP( VIS72::VI::MAX_I_MI1,          VIS72::VI::MIN_I_MI1,       VIS72::VI::MAX_V_FV2,   5.6,    VIS72_TESTDIB_Gang_Resistor_Variant4_R_390K_A,  VIS72_TESTDIB_Module_4, VIS72_TESTDIB_Gang_C_1uF,       VI_COMP_MIN_RISE_TIME   ) );
    
    ranges.push_back( CURRENT_CLAMP( VIS72::VI::MAX_I_MI2,          VIS72::VI::MIN_I_MI2,       VIS72::VI::MAX_V_FV2,   8.0,    VIS72_TESTDIB_Gang_Resistor_Variant4_R_39K_A,   VIS72_TESTDIB_Module_4, VIS72_TESTDIB_Gang_C_100nF,     VI_COMP_MIN_OVERSHOOT   ) );
    ranges.push_back( CURRENT_CLAMP( VIS72::VI::MAX_I_MI2,          VIS72::VI::MIN_I_MI2,       VIS72::VI::MAX_V_FV2,   8.0,    VIS72_TESTDIB_Gang_Resistor_Variant4_R_39K_A,   VIS72_TESTDIB_Module_4, VIS72_TESTDIB_Gang_C_100nF,     VI_COMP_MIN_RISE_TIME   ) );
    ranges.push_back( CURRENT_CLAMP( VIS72::VI::MAX_I_MI2,          VIS72::VI::MIN_I_MI2,       VIS72::VI::MAX_V_FV2,   8.0,    VIS72_TESTDIB_Gang_Resistor_Variant4_R_39K_A,   VIS72_TESTDIB_Module_4, VIS72_TESTDIB_Gang_C_1uF,       VI_COMP_MIN_OVERSHOOT   ) );
    ranges.push_back( CURRENT_CLAMP( VIS72::VI::MAX_I_MI2,          VIS72::VI::MIN_I_MI2,       VIS72::VI::MAX_V_FV2,   8.0,    VIS72_TESTDIB_Gang_Resistor_Variant4_R_39K_A,   VIS72_TESTDIB_Module_4, VIS72_TESTDIB_Gang_C_1uF,       VI_COMP_MIN_RISE_TIME   ) );
    
    ranges.push_back( CURRENT_CLAMP( VIS72::VI::MAX_I_MI3,          VIS72::VI::MIN_I_MI3,       VIS72::VI::MAX_V_FV2,   8.0,    VIS72_TESTDIB_Gang_Resistor_Variant4_R_3K9_B,   VIS72_TESTDIB_Module_4, VIS72_TESTDIB_Gang_C_100nF,     VI_COMP_MIN_OVERSHOOT   ) );
    ranges.push_back( CURRENT_CLAMP( VIS72::VI::MAX_I_MI3,          VIS72::VI::MIN_I_MI3,       VIS72::VI::MAX_V_FV2,   8.0,    VIS72_TESTDIB_Gang_Resistor_Variant4_R_3K9_B,   VIS72_TESTDIB_Module_4, VIS72_TESTDIB_Gang_C_100nF,     VI_COMP_MIN_RISE_TIME   ) );
    ranges.push_back( CURRENT_CLAMP( VIS72::VI::MAX_I_MI3,          VIS72::VI::MIN_I_MI3,       VIS72::VI::MAX_V_FV2,   8.0,    VIS72_TESTDIB_Gang_Resistor_Variant4_R_3K9_B,   VIS72_TESTDIB_Module_4, VIS72_TESTDIB_Gang_C_1uF,       VI_COMP_MIN_OVERSHOOT   ) );
    ranges.push_back( CURRENT_CLAMP( VIS72::VI::MAX_I_MI3,          VIS72::VI::MIN_I_MI3,       VIS72::VI::MAX_V_FV2,   8.0,    VIS72_TESTDIB_Gang_Resistor_Variant4_R_3K9_B,   VIS72_TESTDIB_Module_4, VIS72_TESTDIB_Gang_C_1uF,       VI_COMP_MIN_RISE_TIME   ) );
    
    ranges.push_back( CURRENT_CLAMP( VIS72::VI::MAX_I_MI4,          VIS72::VI::MIN_I_MI4,       VIS72::VI::MAX_V_FV2,   8.0,    VIS72_TESTDIB_Gang_Resistor_Variant3_R_400R,    VIS72_TESTDIB_Module_3, VIS72_TESTDIB_Gang_C_100nF,     VI_COMP_MIN_OVERSHOOT   ) );
    ranges.push_back( CURRENT_CLAMP( VIS72::VI::MAX_I_MI4,          VIS72::VI::MIN_I_MI4,       VIS72::VI::MAX_V_FV2,   8.0,    VIS72_TESTDIB_Gang_Resistor_Variant3_R_400R,    VIS72_TESTDIB_Module_3, VIS72_TESTDIB_Gang_C_100nF,     VI_COMP_MIN_RISE_TIME   ) );
    ranges.push_back( CURRENT_CLAMP( VIS72::VI::MAX_I_MI4,          VIS72::VI::MIN_I_MI4,       VIS72::VI::MAX_V_FV2,   8.0,    VIS72_TESTDIB_Gang_Resistor_Variant3_R_400R,    VIS72_TESTDIB_Module_3, VIS72_TESTDIB_Gang_C_1uF,       VI_COMP_MIN_OVERSHOOT   ) );
    ranges.push_back( CURRENT_CLAMP( VIS72::VI::MAX_I_MI4,          VIS72::VI::MIN_I_MI4,       VIS72::VI::MAX_V_FV2,   8.0,    VIS72_TESTDIB_Gang_Resistor_Variant3_R_400R,    VIS72_TESTDIB_Module_3, VIS72_TESTDIB_Gang_C_1uF,       VI_COMP_MIN_RISE_TIME   ) );

    ranges.push_back( CURRENT_CLAMP( VIS72::VI::MAX_I_MI4,          VIS72::VI::MIN_I_MI4,       VIS72::VI::MAX_V_FV2,   -1.0,   VIS72_TESTDIB_Gang_Resistor_Variant5_R_50R,   VIS72_TESTDIB_Module_5, VIS72_TESTDIB_Gang_C_100nF,       VI_COMP_MIN_OVERSHOOT   ) );
    ranges.push_back( CURRENT_CLAMP( VIS72::VI::MAX_I_MI4,          VIS72::VI::MIN_I_MI4,       VIS72::VI::MAX_V_FV2,   -1.0,   VIS72_TESTDIB_Gang_Resistor_Variant5_R_50R,   VIS72_TESTDIB_Module_5, VIS72_TESTDIB_Gang_C_100nF,       VI_COMP_MIN_RISE_TIME   ) );
    ranges.push_back( CURRENT_CLAMP( VIS72::VI::MAX_I_MI4,          VIS72::VI::MIN_I_MI4,       VIS72::VI::MAX_V_FV2,   -1.0,   VIS72_TESTDIB_Gang_Resistor_Variant5_R_50R,   VIS72_TESTDIB_Module_5, VIS72_TESTDIB_Gang_C_1uF,         VI_COMP_MIN_OVERSHOOT   ) );
    ranges.push_back( CURRENT_CLAMP( VIS72::VI::MAX_I_MI4,          VIS72::VI::MIN_I_MI4,       VIS72::VI::MAX_V_FV2,   -1.0,   VIS72_TESTDIB_Gang_Resistor_Variant5_R_50R,   VIS72_TESTDIB_Module_5, VIS72_TESTDIB_Gang_C_1uF,         VI_COMP_MIN_RISE_TIME   ) );
    
    ranges.push_back( CURRENT_CLAMP( VIS72::VI::MAX_I_MI5,          VIS72::VI::MIN_I_MI5,       VIS72::VI::MAX_V_FV1,   2.4,    VIS72_TESTDIB_Gang_Resistor_Variant2_R_5R88,  VIS72_TESTDIB_Module_2, VIS72_TESTDIB_Gang_C_100nF,       VI_COMP_MIN_OVERSHOOT   ) );
    ranges.push_back( CURRENT_CLAMP( VIS72::VI::MAX_I_MI5,          VIS72::VI::MIN_I_MI5,       VIS72::VI::MAX_V_FV1,   2.4,    VIS72_TESTDIB_Gang_Resistor_Variant2_R_5R88,  VIS72_TESTDIB_Module_2, VIS72_TESTDIB_Gang_C_100nF,       VI_COMP_MIN_RISE_TIME   ) );
    ranges.push_back( CURRENT_CLAMP( VIS72::VI::MAX_I_MI5,          VIS72::VI::MIN_I_MI5,       VIS72::VI::MAX_V_FV1,   2.4,    VIS72_TESTDIB_Gang_Resistor_Variant2_R_5R88,  VIS72_TESTDIB_Module_2, VIS72_TESTDIB_Gang_C_1uF,         VI_COMP_MIN_OVERSHOOT   ) );
    ranges.push_back( CURRENT_CLAMP( VIS72::VI::MAX_I_MI5,          VIS72::VI::MIN_I_MI5,       VIS72::VI::MAX_V_FV1,   2.4,    VIS72_TESTDIB_Gang_Resistor_Variant2_R_5R88,  VIS72_TESTDIB_Module_2, VIS72_TESTDIB_Gang_C_1uF,         VI_COMP_MIN_RISE_TIME   ) );
    
    ranges.push_back( CURRENT_CLAMP( VIS72::VI::MAX_I_MI5,          VIS72::VI::MIN_I_MI5,       VIS72::VI::MAX_V_FV1,   -1.0,   VIS72_TESTDIB_Gang_Resistor_Variant7_R_12R5,   VIS72_TESTDIB_Module_7, VIS72_TESTDIB_Gang_C_100nF,      VI_COMP_MIN_OVERSHOOT   ) );
    ranges.push_back( CURRENT_CLAMP( VIS72::VI::MAX_I_MI5,          VIS72::VI::MIN_I_MI5,       VIS72::VI::MAX_V_FV1,   -1.0,   VIS72_TESTDIB_Gang_Resistor_Variant7_R_12R5,   VIS72_TESTDIB_Module_7, VIS72_TESTDIB_Gang_C_100nF,      VI_COMP_MIN_RISE_TIME   ) );
    ranges.push_back( CURRENT_CLAMP( VIS72::VI::MAX_I_MI5,          VIS72::VI::MIN_I_MI5,       VIS72::VI::MAX_V_FV1,   -1.0,   VIS72_TESTDIB_Gang_Resistor_Variant7_R_12R5,   VIS72_TESTDIB_Module_7, VIS72_TESTDIB_Gang_C_1uF,        VI_COMP_MIN_OVERSHOOT   ) );
    ranges.push_back( CURRENT_CLAMP( VIS72::VI::MAX_I_MI5,          VIS72::VI::MIN_I_MI5,       VIS72::VI::MAX_V_FV1,   -1.0,   VIS72_TESTDIB_Gang_Resistor_Variant7_R_12R5,   VIS72_TESTDIB_Module_7, VIS72_TESTDIB_Gang_C_1uF,        VI_COMP_MIN_RISE_TIME   ) );
    
    ranges.push_back( CURRENT_CLAMP( VIS72::VI::MAX_I_MI6,          VIS72::VI::MIN_I_MI6,       VIS72::VI::MAX_V_FV0,   1.0,    VIS72_TESTDIB_Gang_Resistor_Variant1_R_1R5,   VIS72_TESTDIB_Module_1, VIS72_TESTDIB_Gang_C_100nF,       VI_COMP_MIN_OVERSHOOT   ) );
    ranges.push_back( CURRENT_CLAMP( VIS72::VI::MAX_I_MI6,          VIS72::VI::MIN_I_MI6,       VIS72::VI::MAX_V_FV0,   1.0,    VIS72_TESTDIB_Gang_Resistor_Variant1_R_1R5,   VIS72_TESTDIB_Module_1, VIS72_TESTDIB_Gang_C_100nF,       VI_COMP_MIN_RISE_TIME   ) );
    ranges.push_back( CURRENT_CLAMP( VIS72::VI::MAX_I_MI6,          VIS72::VI::MIN_I_MI6,       VIS72::VI::MAX_V_FV0,   1.0,    VIS72_TESTDIB_Gang_Resistor_Variant1_R_1R5,   VIS72_TESTDIB_Module_1, VIS72_TESTDIB_Gang_C_1uF,         VI_COMP_MIN_OVERSHOOT   ) );
    ranges.push_back( CURRENT_CLAMP( VIS72::VI::MAX_I_MI6,          VIS72::VI::MIN_I_MI6,       VIS72::VI::MAX_V_FV0,   1.0,    VIS72_TESTDIB_Gang_Resistor_Variant1_R_1R5,   VIS72_TESTDIB_Module_1, VIS72_TESTDIB_Gang_C_1uF,         VI_COMP_MIN_RISE_TIME   ) );
    
    ranges.push_back( CURRENT_CLAMP( VIS72::VI::MAX_I_MI6,          VIS72::VI::MIN_I_MI6,       VIS72::VI::MAX_V_FV0,   -1.0,   VIS72_TESTDIB_Gang_Resistor_Variant7_R_12R5,    VIS72_TESTDIB_Module_7, VIS72_TESTDIB_Gang_C_100nF,     VI_COMP_MIN_OVERSHOOT   ) );
    ranges.push_back( CURRENT_CLAMP( VIS72::VI::MAX_I_MI6,          VIS72::VI::MIN_I_MI6,       VIS72::VI::MAX_V_FV0,   -1.0,   VIS72_TESTDIB_Gang_Resistor_Variant7_R_12R5,    VIS72_TESTDIB_Module_7, VIS72_TESTDIB_Gang_C_100nF,     VI_COMP_MIN_RISE_TIME   ) );
    ranges.push_back( CURRENT_CLAMP( VIS72::VI::MAX_I_MI6,          VIS72::VI::MIN_I_MI6,       VIS72::VI::MAX_V_FV0,   -1.0,   VIS72_TESTDIB_Gang_Resistor_Variant7_R_12R5,    VIS72_TESTDIB_Module_7, VIS72_TESTDIB_Gang_C_1uF,       VI_COMP_MIN_OVERSHOOT   ) );
    ranges.push_back( CURRENT_CLAMP( VIS72::VI::MAX_I_MI6,          VIS72::VI::MIN_I_MI6,       VIS72::VI::MAX_V_FV0,   -1.0,   VIS72_TESTDIB_Gang_Resistor_Variant7_R_12R5,    VIS72_TESTDIB_Module_7, VIS72_TESTDIB_Gang_C_1uF,       VI_COMP_MIN_RISE_TIME   ) );
}

void vis72_Dynamic_Specifications::getDpsFVLoadChange( std::vector<LOAD_CHANGE> &ranges )
{
    ranges.push_back( LOAD_CHANGE( VIS72::VI::MAX_I_MI0,          VIS72::VI::MIN_I_MI0,       VIS72::VI::MAX_V_FV2,   7.50,    VIS72_TESTDIB_Gang_Resistor_Variant4_R_1M95,   VIS72_TESTDIB_Gang_Resistor_Variant4_R_20M,     VIS72_TESTDIB_Module_4, VIS72_TESTDIB_Gang_C_100nF,     VI_COMP_MIN_OVERSHOOT   ) );
    ranges.push_back( LOAD_CHANGE( VIS72::VI::MAX_I_MI0,          VIS72::VI::MIN_I_MI0,       VIS72::VI::MAX_V_FV2,   7.50,    VIS72_TESTDIB_Gang_Resistor_Variant4_R_1M95,   VIS72_TESTDIB_Gang_Resistor_Variant4_R_20M,     VIS72_TESTDIB_Module_4, VIS72_TESTDIB_Gang_C_100nF,     VI_COMP_MIN_RISE_TIME   ) );
    ranges.push_back( LOAD_CHANGE( VIS72::VI::MAX_I_MI0,          VIS72::VI::MIN_I_MI0,       VIS72::VI::MAX_V_FV2,   7.50,    VIS72_TESTDIB_Gang_Resistor_Variant4_R_1M95,   VIS72_TESTDIB_Gang_Resistor_Variant4_R_20M,     VIS72_TESTDIB_Module_4, VIS72_TESTDIB_Gang_C_1uF,       VI_COMP_MIN_OVERSHOOT   ) );
    ranges.push_back( LOAD_CHANGE( VIS72::VI::MAX_I_MI0,          VIS72::VI::MIN_I_MI0,       VIS72::VI::MAX_V_FV2,   7.50,    VIS72_TESTDIB_Gang_Resistor_Variant4_R_1M95,   VIS72_TESTDIB_Gang_Resistor_Variant4_R_20M,     VIS72_TESTDIB_Module_4, VIS72_TESTDIB_Gang_C_1uF,       VI_COMP_MIN_RISE_TIME   ) );
    
    ranges.push_back( LOAD_CHANGE( VIS72::VI::MAX_I_MI1,          VIS72::VI::MIN_I_MI1,       VIS72::VI::MAX_V_FV2,   9.00,    VIS72_TESTDIB_Gang_Resistor_Variant4_R_390K_A, VIS72_TESTDIB_Gang_Resistor_Variant4_R_3M9_A,   VIS72_TESTDIB_Module_4, VIS72_TESTDIB_Gang_C_100nF,     VI_COMP_MIN_OVERSHOOT   ) );
    ranges.push_back( LOAD_CHANGE( VIS72::VI::MAX_I_MI1,          VIS72::VI::MIN_I_MI1,       VIS72::VI::MAX_V_FV2,   9.00,    VIS72_TESTDIB_Gang_Resistor_Variant4_R_390K_A, VIS72_TESTDIB_Gang_Resistor_Variant4_R_3M9_A,   VIS72_TESTDIB_Module_4, VIS72_TESTDIB_Gang_C_100nF,     VI_COMP_MIN_RISE_TIME   ) );
    ranges.push_back( LOAD_CHANGE( VIS72::VI::MAX_I_MI1,          VIS72::VI::MIN_I_MI1,       VIS72::VI::MAX_V_FV2,   9.00,    VIS72_TESTDIB_Gang_Resistor_Variant4_R_390K_A, VIS72_TESTDIB_Gang_Resistor_Variant4_R_3M9_A,   VIS72_TESTDIB_Module_4, VIS72_TESTDIB_Gang_C_1uF,       VI_COMP_MIN_OVERSHOOT   ) );
    ranges.push_back( LOAD_CHANGE( VIS72::VI::MAX_I_MI1,          VIS72::VI::MIN_I_MI1,       VIS72::VI::MAX_V_FV2,   9.00,    VIS72_TESTDIB_Gang_Resistor_Variant4_R_390K_A, VIS72_TESTDIB_Gang_Resistor_Variant4_R_3M9_A,   VIS72_TESTDIB_Module_4, VIS72_TESTDIB_Gang_C_1uF,       VI_COMP_MIN_RISE_TIME   ) );
    
    ranges.push_back( LOAD_CHANGE( VIS72::VI::MAX_I_MI2,          VIS72::VI::MIN_I_MI2,       VIS72::VI::MAX_V_FV2,   9.00,    VIS72_TESTDIB_Gang_Resistor_Variant4_R_39K_A,  VIS72_TESTDIB_Gang_Resistor_Variant4_R_390K_A,  VIS72_TESTDIB_Module_4, VIS72_TESTDIB_Gang_C_100nF,     VI_COMP_MIN_OVERSHOOT   ) );
    ranges.push_back( LOAD_CHANGE( VIS72::VI::MAX_I_MI2,          VIS72::VI::MIN_I_MI2,       VIS72::VI::MAX_V_FV2,   9.00,    VIS72_TESTDIB_Gang_Resistor_Variant4_R_39K_A,  VIS72_TESTDIB_Gang_Resistor_Variant4_R_390K_A,  VIS72_TESTDIB_Module_4, VIS72_TESTDIB_Gang_C_100nF,     VI_COMP_MIN_RISE_TIME   ) );
    ranges.push_back( LOAD_CHANGE( VIS72::VI::MAX_I_MI2,          VIS72::VI::MIN_I_MI2,       VIS72::VI::MAX_V_FV2,   9.00,    VIS72_TESTDIB_Gang_Resistor_Variant4_R_39K_A,  VIS72_TESTDIB_Gang_Resistor_Variant4_R_390K_A,  VIS72_TESTDIB_Module_4, VIS72_TESTDIB_Gang_C_1uF,       VI_COMP_MIN_OVERSHOOT   ) );
    ranges.push_back( LOAD_CHANGE( VIS72::VI::MAX_I_MI2,          VIS72::VI::MIN_I_MI2,       VIS72::VI::MAX_V_FV2,   9.00,    VIS72_TESTDIB_Gang_Resistor_Variant4_R_39K_A,  VIS72_TESTDIB_Gang_Resistor_Variant4_R_390K_A,  VIS72_TESTDIB_Module_4, VIS72_TESTDIB_Gang_C_1uF,       VI_COMP_MIN_RISE_TIME   ) );

    ranges.push_back( LOAD_CHANGE( VIS72::VI::MAX_I_MI3,          VIS72::VI::MIN_I_MI3,       VIS72::VI::MAX_V_FV2,   9.00,    VIS72_TESTDIB_Gang_Resistor_Variant4_R_3K9_B,  VIS72_TESTDIB_Gang_Resistor_Variant4_R_39K_A,   VIS72_TESTDIB_Module_4, VIS72_TESTDIB_Gang_C_1uF,       VI_COMP_MIN_OVERSHOOT   ) );
    ranges.push_back( LOAD_CHANGE( VIS72::VI::MAX_I_MI3,          VIS72::VI::MIN_I_MI3,       VIS72::VI::MAX_V_FV2,   9.00,    VIS72_TESTDIB_Gang_Resistor_Variant4_R_3K9_B,  VIS72_TESTDIB_Gang_Resistor_Variant4_R_39K_A,   VIS72_TESTDIB_Module_4, VIS72_TESTDIB_Gang_C_1uF,       VI_COMP_MIN_RISE_TIME   ) );
    ranges.push_back( LOAD_CHANGE( VIS72::VI::MAX_I_MI3,          VIS72::VI::MIN_I_MI3,       VIS72::VI::MAX_V_FV2,   9.00,    VIS72_TESTDIB_Gang_Resistor_Variant4_R_3K9_B,  VIS72_TESTDIB_Gang_Resistor_Variant4_R_39K_A,   VIS72_TESTDIB_Module_4, VIS72_TESTDIB_Gang_C_10uF,      VI_COMP_MIN_OVERSHOOT   ) );
    ranges.push_back( LOAD_CHANGE( VIS72::VI::MAX_I_MI3,          VIS72::VI::MIN_I_MI3,       VIS72::VI::MAX_V_FV2,   9.00,    VIS72_TESTDIB_Gang_Resistor_Variant4_R_3K9_B,  VIS72_TESTDIB_Gang_Resistor_Variant4_R_39K_A,   VIS72_TESTDIB_Module_4, VIS72_TESTDIB_Gang_C_10uF,      VI_COMP_MIN_RISE_TIME   ) );

    ranges.push_back( LOAD_CHANGE( VIS72::VI::MAX_I_MI4,          VIS72::VI::MIN_I_MI4,       VIS72::VI::MAX_V_FV2,   9.5,    VIS72_TESTDIB_Gang_Resistor_Variant3_R_400R,   VIS72_TESTDIB_Gang_Resistor_Variant3_R_3K9,   VIS72_TESTDIB_Module_3, VIS72_TESTDIB_Gang_C_1uF,       VI_COMP_MIN_OVERSHOOT   ) );
    ranges.push_back( LOAD_CHANGE( VIS72::VI::MAX_I_MI4,          VIS72::VI::MIN_I_MI4,       VIS72::VI::MAX_V_FV2,   9.5,    VIS72_TESTDIB_Gang_Resistor_Variant3_R_400R,   VIS72_TESTDIB_Gang_Resistor_Variant3_R_3K9,   VIS72_TESTDIB_Module_3, VIS72_TESTDIB_Gang_C_1uF,       VI_COMP_MIN_RISE_TIME   ) );
    ranges.push_back( LOAD_CHANGE( VIS72::VI::MAX_I_MI4,          VIS72::VI::MIN_I_MI4,       VIS72::VI::MAX_V_FV2,   9.5,    VIS72_TESTDIB_Gang_Resistor_Variant3_R_400R,   VIS72_TESTDIB_Gang_Resistor_Variant3_R_3K9,   VIS72_TESTDIB_Module_3, VIS72_TESTDIB_Gang_C_10uF,      VI_COMP_MIN_OVERSHOOT   ) );
    ranges.push_back( LOAD_CHANGE( VIS72::VI::MAX_I_MI4,          VIS72::VI::MIN_I_MI4,       VIS72::VI::MAX_V_FV2,   9.5,    VIS72_TESTDIB_Gang_Resistor_Variant3_R_400R,   VIS72_TESTDIB_Gang_Resistor_Variant3_R_3K9,   VIS72_TESTDIB_Module_3, VIS72_TESTDIB_Gang_C_10uF,      VI_COMP_MIN_RISE_TIME   ) );
    
    ranges.push_back( LOAD_CHANGE( VIS72::VI::MAX_I_MI5,          VIS72::VI::MIN_I_MI5,       VIS72::VI::MAX_V_FV1,   2.9,    VIS72_TESTDIB_Gang_Resistor_Variant2_R_5R88,    VIS72_TESTDIB_Gang_Resistor_Variant2_R_60R,     VIS72_TESTDIB_Module_2, VIS72_TESTDIB_Gang_C_10uF,      VI_COMP_MIN_OVERSHOOT   ) );
    ranges.push_back( LOAD_CHANGE( VIS72::VI::MAX_I_MI5,          VIS72::VI::MIN_I_MI5,       VIS72::VI::MAX_V_FV1,   2.9,    VIS72_TESTDIB_Gang_Resistor_Variant2_R_5R88,    VIS72_TESTDIB_Gang_Resistor_Variant2_R_60R,     VIS72_TESTDIB_Module_2, VIS72_TESTDIB_Gang_C_10uF,      VI_COMP_MIN_RISE_TIME   ) );
    ranges.push_back( LOAD_CHANGE( VIS72::VI::MAX_I_MI5,          VIS72::VI::MIN_I_MI5,       VIS72::VI::MAX_V_FV1,   2.9,    VIS72_TESTDIB_Gang_Resistor_Variant2_R_5R88,    VIS72_TESTDIB_Gang_Resistor_Variant2_R_60R,     VIS72_TESTDIB_Module_2, VIS72_TESTDIB_Gang_C_100uF,     VI_COMP_MIN_OVERSHOOT   ) );
    ranges.push_back( LOAD_CHANGE( VIS72::VI::MAX_I_MI5,          VIS72::VI::MIN_I_MI5,       VIS72::VI::MAX_V_FV1,   2.9,    VIS72_TESTDIB_Gang_Resistor_Variant2_R_5R88,    VIS72_TESTDIB_Gang_Resistor_Variant2_R_60R,     VIS72_TESTDIB_Module_2, VIS72_TESTDIB_Gang_C_100uF,     VI_COMP_MIN_RISE_TIME   ) );
    
    ranges.push_back( LOAD_CHANGE( VIS72::VI::MAX_I_MI6,          VIS72::VI::MIN_I_MI6,       VIS72::VI::MAX_V_FV0,   1.5,    VIS72_TESTDIB_Gang_Resistor_Variant1_R_1R5,     VIS72_TESTDIB_Gang_Resistor_Variant1_R_12R,     VIS72_TESTDIB_Module_1, VIS72_TESTDIB_Gang_C_10uF,      VI_COMP_MIN_OVERSHOOT   ) );
    ranges.push_back( LOAD_CHANGE( VIS72::VI::MAX_I_MI6,          VIS72::VI::MIN_I_MI6,       VIS72::VI::MAX_V_FV0,   1.5,    VIS72_TESTDIB_Gang_Resistor_Variant1_R_1R5,     VIS72_TESTDIB_Gang_Resistor_Variant1_R_12R,     VIS72_TESTDIB_Module_1, VIS72_TESTDIB_Gang_C_10uF,      VI_COMP_MIN_RISE_TIME   ) );
    ranges.push_back( LOAD_CHANGE( VIS72::VI::MAX_I_MI6,          VIS72::VI::MIN_I_MI6,       VIS72::VI::MAX_V_FV0,   1.5,    VIS72_TESTDIB_Gang_Resistor_Variant1_R_1R5,     VIS72_TESTDIB_Gang_Resistor_Variant1_R_12R,     VIS72_TESTDIB_Module_1, VIS72_TESTDIB_Gang_C_100uF,     VI_COMP_MIN_OVERSHOOT   ) );
    ranges.push_back( LOAD_CHANGE( VIS72::VI::MAX_I_MI6,          VIS72::VI::MIN_I_MI6,       VIS72::VI::MAX_V_FV0,   1.5,    VIS72_TESTDIB_Gang_Resistor_Variant1_R_1R5,     VIS72_TESTDIB_Gang_Resistor_Variant1_R_12R,     VIS72_TESTDIB_Module_1, VIS72_TESTDIB_Gang_C_100uF,     VI_COMP_MIN_RISE_TIME   ) );
    
    ranges.push_back( LOAD_CHANGE( VIS72::VI::MAX_I_MI5,          VIS72::VI::MIN_I_MI5,       VIS72::VI::MAX_V_FV1,   -1.25,   VIS72_TESTDIB_Gang_Resistor_Variant7_R_12R5,    VIS72_TESTDIB_Gang_Resistor_Variant7_R_120R,    VIS72_TESTDIB_Module_7, VIS72_TESTDIB_Gang_C_1uF,      VI_COMP_MIN_OVERSHOOT   ) );
    ranges.push_back( LOAD_CHANGE( VIS72::VI::MAX_I_MI5,          VIS72::VI::MIN_I_MI5,       VIS72::VI::MAX_V_FV1,   -1.25,   VIS72_TESTDIB_Gang_Resistor_Variant7_R_12R5,    VIS72_TESTDIB_Gang_Resistor_Variant7_R_120R,    VIS72_TESTDIB_Module_7, VIS72_TESTDIB_Gang_C_1uF,      VI_COMP_MIN_RISE_TIME   ) );
    ranges.push_back( LOAD_CHANGE( VIS72::VI::MAX_I_MI5,          VIS72::VI::MIN_I_MI5,       VIS72::VI::MAX_V_FV1,   -1.25,   VIS72_TESTDIB_Gang_Resistor_Variant7_R_12R5,    VIS72_TESTDIB_Gang_Resistor_Variant7_R_120R,    VIS72_TESTDIB_Module_7, VIS72_TESTDIB_Gang_C_10uF,     VI_COMP_MIN_OVERSHOOT   ) );
    ranges.push_back( LOAD_CHANGE( VIS72::VI::MAX_I_MI5,          VIS72::VI::MIN_I_MI5,       VIS72::VI::MAX_V_FV1,   -1.25,   VIS72_TESTDIB_Gang_Resistor_Variant7_R_12R5,    VIS72_TESTDIB_Gang_Resistor_Variant7_R_120R,    VIS72_TESTDIB_Module_7, VIS72_TESTDIB_Gang_C_10uF,     VI_COMP_MIN_RISE_TIME   ) );
    
    ranges.push_back( LOAD_CHANGE( VIS72::VI::MAX_I_MI6,          VIS72::VI::MIN_I_MI6,       VIS72::VI::MAX_V_FV0,   -1.25,   VIS72_TESTDIB_Gang_Resistor_Variant7_R_12R5,    VIS72_TESTDIB_Gang_Resistor_Variant7_R_120R,    VIS72_TESTDIB_Module_7, VIS72_TESTDIB_Gang_C_1uF,      VI_COMP_MIN_OVERSHOOT   ) );
    ranges.push_back( LOAD_CHANGE( VIS72::VI::MAX_I_MI6,          VIS72::VI::MIN_I_MI6,       VIS72::VI::MAX_V_FV0,   -1.25,   VIS72_TESTDIB_Gang_Resistor_Variant7_R_12R5,    VIS72_TESTDIB_Gang_Resistor_Variant7_R_120R,    VIS72_TESTDIB_Module_7, VIS72_TESTDIB_Gang_C_1uF,      VI_COMP_MIN_RISE_TIME   ) );
    ranges.push_back( LOAD_CHANGE( VIS72::VI::MAX_I_MI6,          VIS72::VI::MIN_I_MI6,       VIS72::VI::MAX_V_FV0,   -1.25,   VIS72_TESTDIB_Gang_Resistor_Variant7_R_12R5,    VIS72_TESTDIB_Gang_Resistor_Variant7_R_120R,    VIS72_TESTDIB_Module_7, VIS72_TESTDIB_Gang_C_10uF,     VI_COMP_MIN_OVERSHOOT   ) );
    ranges.push_back( LOAD_CHANGE( VIS72::VI::MAX_I_MI6,          VIS72::VI::MIN_I_MI6,       VIS72::VI::MAX_V_FV0,   -1.25,   VIS72_TESTDIB_Gang_Resistor_Variant7_R_12R5,    VIS72_TESTDIB_Gang_Resistor_Variant7_R_120R,    VIS72_TESTDIB_Module_7, VIS72_TESTDIB_Gang_C_10uF,     VI_COMP_MIN_RISE_TIME   ) );
}

void vis72_Dynamic_Specifications::getIddqChange( std::vector<VIS72_IDDQ_WITH_GANG> &ranges )
{
    ranges.push_back( VIS72_IDDQ_WITH_GANG( VIS72::VI::MAX_I_MI6 * 2,  VIS72::VI::MIN_I_MI6 * 2,   VIS72::VI::MAX_I_MI0, VIS72::VI::MAX_V_FV0, 2.5,    2,     VIS72_TESTDIB_Gang_Resistor_Variant4_R_1M95,    VIS72_TESTDIB_Module_4, VI_COMP_MIN_OVERSHOOT   ));
    ranges.push_back( VIS72_IDDQ_WITH_GANG( VIS72::VI::MAX_I_MI6 * 2,  VIS72::VI::MIN_I_MI6 * 2,   VIS72::VI::MAX_I_MI0, VIS72::VI::MAX_V_FV0, 2.5,    2,     VIS72_TESTDIB_Gang_Resistor_Variant4_R_1M95,    VIS72_TESTDIB_Module_4, VI_COMP_MIN_RISE_TIME   ));
    ranges.push_back( VIS72_IDDQ_WITH_GANG( VIS72::VI::MAX_I_MI6 * 4,  VIS72::VI::MIN_I_MI6 * 4,   VIS72::VI::MAX_I_MI0, VIS72::VI::MAX_V_FV0, 2.5,    4,     VIS72_TESTDIB_Gang_Resistor_Variant4_R_1M95,    VIS72_TESTDIB_Module_4, VI_COMP_MIN_OVERSHOOT   ));
    ranges.push_back( VIS72_IDDQ_WITH_GANG( VIS72::VI::MAX_I_MI6 * 4,  VIS72::VI::MIN_I_MI6 * 4,   VIS72::VI::MAX_I_MI0, VIS72::VI::MAX_V_FV0, 2.5,    4,     VIS72_TESTDIB_Gang_Resistor_Variant4_R_1M95,    VIS72_TESTDIB_Module_4, VI_COMP_MIN_RISE_TIME   ));
    ranges.push_back( VIS72_IDDQ_WITH_GANG( VIS72::VI::MAX_I_MI6 * 8,  VIS72::VI::MIN_I_MI6 * 8,   VIS72::VI::MAX_I_MI0, VIS72::VI::MAX_V_FV0, 2.5,    8,     VIS72_TESTDIB_Gang_Resistor_Variant4_R_1M95,    VIS72_TESTDIB_Module_4, VI_COMP_MIN_OVERSHOOT   ));
    ranges.push_back( VIS72_IDDQ_WITH_GANG( VIS72::VI::MAX_I_MI6 * 8,  VIS72::VI::MIN_I_MI6 * 8,   VIS72::VI::MAX_I_MI0, VIS72::VI::MAX_V_FV0, 2.5,    8,     VIS72_TESTDIB_Gang_Resistor_Variant4_R_1M95,    VIS72_TESTDIB_Module_4, VI_COMP_MIN_RISE_TIME   ));
    ranges.push_back( VIS72_IDDQ_WITH_GANG( VIS72::VI::MAX_I_MI6 * 16, VIS72::VI::MIN_I_MI6 * 16,  VIS72::VI::MAX_I_MI0, VIS72::VI::MAX_V_FV0, 2.5,    16,    VIS72_TESTDIB_Gang_Resistor_Variant4_R_1M95,    VIS72_TESTDIB_Module_4, VI_COMP_MIN_OVERSHOOT   ));
    ranges.push_back( VIS72_IDDQ_WITH_GANG( VIS72::VI::MAX_I_MI6 * 16, VIS72::VI::MIN_I_MI6 * 16,  VIS72::VI::MAX_I_MI0, VIS72::VI::MAX_V_FV0, 2.5,    16,    VIS72_TESTDIB_Gang_Resistor_Variant4_R_1M95,    VIS72_TESTDIB_Module_4, VI_COMP_MIN_RISE_TIME   ));

    ranges.push_back( VIS72_IDDQ_WITH_GANG( VIS72::VI::MAX_I_MI5 * 16, VIS72::VI::MIN_I_MI5 * 16,  VIS72::VI::MAX_I_MI0, VIS72::VI::MAX_V_FV1, 6.0,    16,    VIS72_TESTDIB_Gang_Resistor_Variant4_R_3M9_B,   VIS72_TESTDIB_Module_4, VI_COMP_MIN_OVERSHOOT   ));
    ranges.push_back( VIS72_IDDQ_WITH_GANG( VIS72::VI::MAX_I_MI5 * 16, VIS72::VI::MIN_I_MI5 * 16,  VIS72::VI::MAX_I_MI0, VIS72::VI::MAX_V_FV1, 6.0,    16,    VIS72_TESTDIB_Gang_Resistor_Variant4_R_3M9_B,   VIS72_TESTDIB_Module_4, VI_COMP_MIN_RISE_TIME   ));

    ////////////////////////////////////////// MIN
    ranges.push_back( VIS72_IDDQ_WITH_GANG( VIS72::VI::MAX_I_MI4 * 2,  VIS72::VI::MIN_I_MI4 * 2,   VIS72::VI::MAX_I_MI0, VIS72::VI::MAX_V_FV2, 20,     2,     VIS72_TESTDIB_Gang_Resistor_Variant4_R_20M,     VIS72_TESTDIB_Module_4, VI_COMP_MIN_OVERSHOOT   ));
    ranges.push_back( VIS72_IDDQ_WITH_GANG( VIS72::VI::MAX_I_MI4 * 2,  VIS72::VI::MIN_I_MI4 * 2,   VIS72::VI::MAX_I_MI0, VIS72::VI::MAX_V_FV2, 20,     2,     VIS72_TESTDIB_Gang_Resistor_Variant4_R_20M,     VIS72_TESTDIB_Module_4, VI_COMP_MIN_RISE_TIME   ));
    ranges.push_back( VIS72_IDDQ_WITH_GANG( VIS72::VI::MAX_I_MI4 * 4,  VIS72::VI::MIN_I_MI4 * 4,   VIS72::VI::MAX_I_MI0, VIS72::VI::MAX_V_FV2, 20,     4,     VIS72_TESTDIB_Gang_Resistor_Variant4_R_20M,     VIS72_TESTDIB_Module_4, VI_COMP_MIN_OVERSHOOT   ));
    ranges.push_back( VIS72_IDDQ_WITH_GANG( VIS72::VI::MAX_I_MI4 * 4,  VIS72::VI::MIN_I_MI4 * 4,   VIS72::VI::MAX_I_MI0, VIS72::VI::MAX_V_FV2, 20,     4,     VIS72_TESTDIB_Gang_Resistor_Variant4_R_20M,     VIS72_TESTDIB_Module_4, VI_COMP_MIN_RISE_TIME   ));
    ranges.push_back( VIS72_IDDQ_WITH_GANG( VIS72::VI::MAX_I_MI4 * 8,  VIS72::VI::MIN_I_MI4 * 8,   VIS72::VI::MAX_I_MI0, VIS72::VI::MAX_V_FV2, 20,     8,     VIS72_TESTDIB_Gang_Resistor_Variant4_R_20M,     VIS72_TESTDIB_Module_4, VI_COMP_MIN_OVERSHOOT   ));
    ranges.push_back( VIS72_IDDQ_WITH_GANG( VIS72::VI::MAX_I_MI4 * 8,  VIS72::VI::MIN_I_MI4 * 8,   VIS72::VI::MAX_I_MI0, VIS72::VI::MAX_V_FV2, 20,     8,     VIS72_TESTDIB_Gang_Resistor_Variant4_R_20M,     VIS72_TESTDIB_Module_4, VI_COMP_MIN_RISE_TIME   ));
    ranges.push_back( VIS72_IDDQ_WITH_GANG( VIS72::VI::MAX_I_MI4 * 16, VIS72::VI::MIN_I_MI4 * 16,  VIS72::VI::MAX_I_MI0, VIS72::VI::MAX_V_FV2, 20,     16,    VIS72_TESTDIB_Gang_Resistor_Variant4_R_20M,     VIS72_TESTDIB_Module_4, VI_COMP_MIN_OVERSHOOT   ));
    ranges.push_back( VIS72_IDDQ_WITH_GANG( VIS72::VI::MAX_I_MI4 * 16, VIS72::VI::MIN_I_MI4 * 16,  VIS72::VI::MAX_I_MI0, VIS72::VI::MAX_V_FV2, 20,     16,    VIS72_TESTDIB_Gang_Resistor_Variant4_R_20M,     VIS72_TESTDIB_Module_4, VI_COMP_MIN_RISE_TIME   ));
    ////////////////////////////////////////// MIN
    ranges.push_back( VIS72_IDDQ_WITH_GANG( VIS72::VI::MAX_I_MI6 * 16, VIS72::VI::MIN_I_MI6 * 16,  VIS72::VI::MAX_I_MI0, VIS72::VI::MAX_V_FV0, 2.5,    16,    VIS72_TESTDIB_Gang_Resistor_Variant4_R_1M95,    VIS72_TESTDIB_Module_4, VI_COMP_MIN_OVERSHOOT   ));
    ranges.push_back( VIS72_IDDQ_WITH_GANG( VIS72::VI::MAX_I_MI6 * 16, VIS72::VI::MIN_I_MI6 * 16,  VIS72::VI::MAX_I_MI0, VIS72::VI::MAX_V_FV0, 2.5,    16,    VIS72_TESTDIB_Gang_Resistor_Variant4_R_1M95,    VIS72_TESTDIB_Module_4, VI_COMP_MIN_RISE_TIME   ));
    ranges.push_back( VIS72_IDDQ_WITH_GANG( VIS72::VI::MAX_I_MI6 * 16, VIS72::VI::MIN_I_MI6 * 16,  VIS72::VI::MAX_I_MI1, VIS72::VI::MAX_V_FV0, 2.5,    16,    VIS72_TESTDIB_Gang_Resistor_Variant4_R_390K_B,  VIS72_TESTDIB_Module_4, VI_COMP_MIN_OVERSHOOT   ));
    ranges.push_back( VIS72_IDDQ_WITH_GANG( VIS72::VI::MAX_I_MI6 * 16, VIS72::VI::MIN_I_MI6 * 16,  VIS72::VI::MAX_I_MI1, VIS72::VI::MAX_V_FV0, 2.5,    16,    VIS72_TESTDIB_Gang_Resistor_Variant4_R_390K_B,  VIS72_TESTDIB_Module_4, VI_COMP_MIN_RISE_TIME   ));
    ranges.push_back( VIS72_IDDQ_WITH_GANG( VIS72::VI::MAX_I_MI6 * 16, VIS72::VI::MIN_I_MI6 * 16,  VIS72::VI::MAX_I_MI2, VIS72::VI::MAX_V_FV0, 2.5,    16,    VIS72_TESTDIB_Gang_Resistor_Variant4_R_39K,     VIS72_TESTDIB_Module_4, VI_COMP_MIN_OVERSHOOT   ));
    ranges.push_back( VIS72_IDDQ_WITH_GANG( VIS72::VI::MAX_I_MI6 * 16, VIS72::VI::MIN_I_MI6 * 16,  VIS72::VI::MAX_I_MI2, VIS72::VI::MAX_V_FV0, 2.5,    16,    VIS72_TESTDIB_Gang_Resistor_Variant4_R_39K,     VIS72_TESTDIB_Module_4, VI_COMP_MIN_RISE_TIME   ));
    ranges.push_back( VIS72_IDDQ_WITH_GANG( VIS72::VI::MAX_I_MI6 * 16, VIS72::VI::MIN_I_MI6 * 16,  VIS72::VI::MAX_I_MI3, VIS72::VI::MAX_V_FV0, 2.5,    16,    VIS72_TESTDIB_Gang_Resistor_Variant4_R_3K9_B,   VIS72_TESTDIB_Module_4, VI_COMP_MIN_OVERSHOOT   ));
    ranges.push_back( VIS72_IDDQ_WITH_GANG( VIS72::VI::MAX_I_MI6 * 16, VIS72::VI::MIN_I_MI6 * 16,  VIS72::VI::MAX_I_MI3, VIS72::VI::MAX_V_FV0, 2.5,    16,    VIS72_TESTDIB_Gang_Resistor_Variant4_R_3K9_B,   VIS72_TESTDIB_Module_4, VI_COMP_MIN_RISE_TIME   ));
    ranges.push_back( VIS72_IDDQ_WITH_GANG( VIS72::VI::MAX_I_MI6 * 16, VIS72::VI::MIN_I_MI6 * 16,  VIS72::VI::MAX_I_MI4, VIS72::VI::MAX_V_FV0, 2.5,    16,    VIS72_TESTDIB_Gang_Resistor_Variant4_R_3K9_B,   VIS72_TESTDIB_Module_4, VI_COMP_MIN_OVERSHOOT   ));
    ranges.push_back( VIS72_IDDQ_WITH_GANG( VIS72::VI::MAX_I_MI6 * 16, VIS72::VI::MIN_I_MI6 * 16,  VIS72::VI::MAX_I_MI4, VIS72::VI::MAX_V_FV0, 2.5,    16,    VIS72_TESTDIB_Gang_Resistor_Variant4_R_3K9_B,   VIS72_TESTDIB_Module_4, VI_COMP_MIN_RISE_TIME   ));
}

void vis72_Dynamic_Specifications::getPCLCurrentChange( std::vector<PCL_SETTLING> &ranges )
{
    ranges.push_back( PCL_SETTLING( VIS72::VI::MIN_I_FI0,  MAX_V_FI0,   2.0,    VIS72_TESTDIB_PCL_R_0R25,     10e-6,  -100e-3, -700e-3  )); 
    ranges.push_back( PCL_SETTLING( VIS72::VI::MIN_I_FI0,  MAX_V_FI0,   2.0,    VIS72_TESTDIB_PCL_R_0R25,     100e-6, -100e-3, -700e-3  ));
    ranges.push_back( PCL_SETTLING( VIS72::VI::MIN_I_FI1,  MAX_V_FI1,   5.0,    VIS72_TESTDIB_PCL_R_0R25,    10e-6,  -20e-3,  -150e-3  )); 
    ranges.push_back( PCL_SETTLING( VIS72::VI::MIN_I_FI1,  MAX_V_FI1,   5.0,    VIS72_TESTDIB_PCL_R_0R25,    100e-6, -20e-3,  -150e-3  )); 
    ranges.push_back( PCL_SETTLING( VIS72::VI::MIN_I_FI2,  MIN_V_FI2,  -1.5,    VIS72_TESTDIB_PCL_R_0R25,     10e-6,  +20e-3,  +150e-3  ));
    ranges.push_back( PCL_SETTLING( VIS72::VI::MIN_I_FI2,  MIN_V_FI2,  -1.5,    VIS72_TESTDIB_PCL_R_0R25,     100e-6, +20e-3,  +150e-3  ));
}

void vis72_Dynamic_Specifications::getPCLCurrentRangeChange( std::vector<PCL_CURRENT_RANGE> &ranges )
{
    ranges.push_back( PCL_CURRENT_RANGE( VIS72::VI::MIN_I_FI1, VIS72::VI::MIN_I_FI0,  MAX_V_FI1, MAX_V_FI0,   -50e-3,    -500e-3,       10e-6  )); 
    ranges.push_back( PCL_CURRENT_RANGE( VIS72::VI::MIN_I_FI1, VIS72::VI::MIN_I_FI0,  MAX_V_FI1, MAX_V_FI0,   -50e-3,    -500e-3,       100e-6  ));
    ranges.push_back( PCL_CURRENT_RANGE( VIS72::VI::MIN_I_FI1, VIS72::VI::MAX_I_FI2,  MAX_V_FI1, MIN_V_FI2,   -50e-3,    +50e-3,        10e-6  )); 
    ranges.push_back( PCL_CURRENT_RANGE( VIS72::VI::MIN_I_FI1, VIS72::VI::MAX_I_FI2,  MAX_V_FI1, MIN_V_FI2,   -50e-3,    +50e-3,        100e-6  )); 
    ranges.push_back( PCL_CURRENT_RANGE( VIS72::VI::MIN_I_FI0, VIS72::VI::MAX_I_FI2,  MAX_V_FI0, MIN_V_FI2,   -500e-3,    +50e-3,       10e-6  )); 
    ranges.push_back( PCL_CURRENT_RANGE( VIS72::VI::MIN_I_FI0, VIS72::VI::MAX_I_FI2,  MAX_V_FI0, MIN_V_FI2,   -500e-3,    +50e-3,       100e-6  ));
}


void vis72_Dynamic_Specifications::getPCLDutOnOff( std::vector<PCL_SETTLING> &ranges )
{
    ranges.push_back( PCL_SETTLING( VIS72::VI::MIN_I_FI0,  MAX_V_FI0,   2.0,    VIS72_TESTDIB_PCL_R_0R25,     10e-6,  -100e-3, -700e-3  )); 
    ranges.push_back( PCL_SETTLING( VIS72::VI::MIN_I_FI0,  MAX_V_FI0,   2.0,    VIS72_TESTDIB_PCL_R_0R25,     100e-6, -100e-3, -700e-3  ));
    ranges.push_back( PCL_SETTLING( VIS72::VI::MIN_I_FI1,  MAX_V_FI1,   7.0,    VIS72_TESTDIB_PCL_R_0R25,    10e-6,  -20e-3,  -150e-3  )); 
    ranges.push_back( PCL_SETTLING( VIS72::VI::MIN_I_FI1,  MAX_V_FI1,   7.0,    VIS72_TESTDIB_PCL_R_0R25,    100e-6, -20e-3,  -150e-3  )); 
    ranges.push_back( PCL_SETTLING( VIS72::VI::MIN_I_FI2,  MIN_V_FI2,  -1.5,    VIS72_TESTDIB_PCL_R_0R25,     10e-6,  +20e-3,  +150e-3  ));
    ranges.push_back( PCL_SETTLING( VIS72::VI::MIN_I_FI2,  MIN_V_FI2,  -1.5,    VIS72_TESTDIB_PCL_R_0R25,     100e-6, +20e-3,  +150e-3  ));
}

void vis72_Dynamic_Specifications::getOscillationClamp( std::vector<CLAMP_OSCILLATION> &ranges )
{
    ranges.push_back( CLAMP_OSCILLATION( 0.5,	0.1,	0.3 ));
    ranges.push_back( CLAMP_OSCILLATION( 0.5,	0.1,	0.5 ));
    ranges.push_back( CLAMP_OSCILLATION( 0.5,	0.1,	0.8 ));
    ranges.push_back( CLAMP_OSCILLATION( 0.5,	0.1,	1.0 ));
    ranges.push_back( CLAMP_OSCILLATION( 1.0,	0.1,	0.3 ));
    ranges.push_back( CLAMP_OSCILLATION( 1.0,	0.1,	0.5 ));
    ranges.push_back( CLAMP_OSCILLATION( 1.0,	0.1,	0.8 ));
    ranges.push_back( CLAMP_OSCILLATION( 1.0,	0.1,	1.0 ));
    ranges.push_back( CLAMP_OSCILLATION( 1.5,	0.1,	0.3 ));
    ranges.push_back( CLAMP_OSCILLATION( 1.5,	0.1,	0.5 ));
    ranges.push_back( CLAMP_OSCILLATION( 1.5,	0.1,	0.8 ));
    ranges.push_back( CLAMP_OSCILLATION( 1.5,	0.1,	1.0 ));
    ranges.push_back( CLAMP_OSCILLATION( 2.0,	0.1,	0.3 ));
    ranges.push_back( CLAMP_OSCILLATION( 2.0,	0.1,	0.5 ));
    ranges.push_back( CLAMP_OSCILLATION( 2.0,	0.1,	0.8 ));
    ranges.push_back( CLAMP_OSCILLATION( 2.0,	0.1,	1.0 ));
    ranges.push_back( CLAMP_OSCILLATION( 2.5,	0.1,	0.3 ));
    ranges.push_back( CLAMP_OSCILLATION( 2.5,	0.1,	0.5 ));
    ranges.push_back( CLAMP_OSCILLATION( 2.5,	0.1,	0.8 ));
    ranges.push_back( CLAMP_OSCILLATION( 2.5,	0.1,	1.0 ));
    ranges.push_back( CLAMP_OSCILLATION( 0.5,	0.5,	0.3 ));
    ranges.push_back( CLAMP_OSCILLATION( 0.5,	0.5,	0.5 ));
    ranges.push_back( CLAMP_OSCILLATION( 0.5,	0.5,	0.8 ));
    ranges.push_back( CLAMP_OSCILLATION( 1.0,	0.5,	0.3 ));
    ranges.push_back( CLAMP_OSCILLATION( 1.0,	0.5,	0.5 ));
    ranges.push_back( CLAMP_OSCILLATION( 1.0,	0.5,	0.8 ));
    ranges.push_back( CLAMP_OSCILLATION( 1.0,	0.5,	1.0 ));
    ranges.push_back( CLAMP_OSCILLATION( 1.5,	0.5,	0.3 ));
    ranges.push_back( CLAMP_OSCILLATION( 1.5,	0.5,	0.5 ));
    ranges.push_back( CLAMP_OSCILLATION( 1.5,	0.5,	0.8 ));
    ranges.push_back( CLAMP_OSCILLATION( 1.5,	0.5,	1.0 ));
    ranges.push_back( CLAMP_OSCILLATION( 2.0,	0.5,	0.3 ));
    ranges.push_back( CLAMP_OSCILLATION( 2.0,	0.5,	0.5 ));
    ranges.push_back( CLAMP_OSCILLATION( 2.0,	0.5,	0.8 ));
    ranges.push_back( CLAMP_OSCILLATION( 2.0,	0.5,	1.0 ));
    ranges.push_back( CLAMP_OSCILLATION( 2.5,	0.5,	0.3 ));
    ranges.push_back( CLAMP_OSCILLATION( 2.5,	0.5,	0.5 ));
    ranges.push_back( CLAMP_OSCILLATION( 2.5,	0.5,	0.8 ));
    ranges.push_back( CLAMP_OSCILLATION( 2.5,	0.5,	1.0 ));
    ranges.push_back( CLAMP_OSCILLATION( 0.5,	1.0,	0.3 ));
    ranges.push_back( CLAMP_OSCILLATION( 1.0,	1.0,	0.3 ));
    ranges.push_back( CLAMP_OSCILLATION( 1.0,	1.0,	0.5 ));
    ranges.push_back( CLAMP_OSCILLATION( 1.0,	1.0,	0.8 ));
    ranges.push_back( CLAMP_OSCILLATION( 1.5,	1.0,	0.3 ));
    ranges.push_back( CLAMP_OSCILLATION( 1.5,	1.0,	0.5 ));
    ranges.push_back( CLAMP_OSCILLATION( 1.5,	1.0,	0.8 ));
    ranges.push_back( CLAMP_OSCILLATION( 1.5,	1.0,	1.0 ));
    ranges.push_back( CLAMP_OSCILLATION( 2.0,	1.0,	0.3 ));
    ranges.push_back( CLAMP_OSCILLATION( 2.0,	1.0,	0.5 ));
    ranges.push_back( CLAMP_OSCILLATION( 2.0,	1.0,	0.8 ));
    ranges.push_back( CLAMP_OSCILLATION( 2.0,	1.0,	1.0 ));
    ranges.push_back( CLAMP_OSCILLATION( 2.5,	1.0,	0.3 ));
    ranges.push_back( CLAMP_OSCILLATION( 2.5,	1.0,	0.5 ));
    ranges.push_back( CLAMP_OSCILLATION( 2.5,	1.0,	0.8 ));
    ranges.push_back( CLAMP_OSCILLATION( 2.5,	1.0,	1.0 ));
    ranges.push_back( CLAMP_OSCILLATION( 0.5,	1.5,	0.3 ));
    ranges.push_back( CLAMP_OSCILLATION( 1.0,	1.5,	0.3 ));
    ranges.push_back( CLAMP_OSCILLATION( 1.0,	1.5,	0.5 ));
    ranges.push_back( CLAMP_OSCILLATION( 1.5,	1.5,	0.3 ));
    ranges.push_back( CLAMP_OSCILLATION( 1.5,	1.5,	0.5 ));
    ranges.push_back( CLAMP_OSCILLATION( 1.5,	1.5,	0.8 ));
    ranges.push_back( CLAMP_OSCILLATION( 2.0,	1.5,	0.3 ));
    ranges.push_back( CLAMP_OSCILLATION( 2.0,	1.5,	0.5 ));
    ranges.push_back( CLAMP_OSCILLATION( 2.0,	1.5,	0.8 ));
    ranges.push_back( CLAMP_OSCILLATION( 2.0,	1.5,	1.0 ));
    ranges.push_back( CLAMP_OSCILLATION( 2.5,	1.5,	0.3 ));
    ranges.push_back( CLAMP_OSCILLATION( 2.5,	1.5,	0.5 ));
    ranges.push_back( CLAMP_OSCILLATION( 2.5,	1.5,	0.8 ));
    ranges.push_back( CLAMP_OSCILLATION( 2.5,	1.5,	1.0 ));
    ranges.push_back( CLAMP_OSCILLATION( 1.0,	2.0,	0.3 ));
    ranges.push_back( CLAMP_OSCILLATION( 1.5,	2.0,	0.3 ));
    ranges.push_back( CLAMP_OSCILLATION( 1.5,	2.0,	0.5 ));
    ranges.push_back( CLAMP_OSCILLATION( 2.0,	2.0,	0.3 ));
    ranges.push_back( CLAMP_OSCILLATION( 2.0,	2.0,	0.5 ));
    ranges.push_back( CLAMP_OSCILLATION( 2.0,	2.0,	0.8 ));
    ranges.push_back( CLAMP_OSCILLATION( 2.5,	2.0,	0.3 ));
    ranges.push_back( CLAMP_OSCILLATION( 2.5,	2.0,	0.5 ));
    ranges.push_back( CLAMP_OSCILLATION( 2.5,	2.0,	0.8 ));
    ranges.push_back( CLAMP_OSCILLATION( 2.5,	2.0,	1.0 ));
}
