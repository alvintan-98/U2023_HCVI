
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
/// \file     vis72_DPS_IClamp_recovery_dv.cpp
/// \brief    vis72_DPS_IClamp_recovery_dv is a transient tests captures the 
///           transients when a clamp-condition is applied or removed.
///
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include "vis72_DPS_IClamp_recovery_dv.h"
#include <fstream>
#include <string>
#include <stdio.h>
#include "TDS7154B_control.h"

unsigned const int  GPIB_ADDRESS = 7;
unsigned const int  TRIGGER_PIN = 17;

using namespace LTXC;
using namespace LTXC::DCVAPI;
using namespace VIS72::VI;
using namespace LTXC::PHX_VIS72;
using namespace LTXC::PHX_VIS72::SEG1;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;

//getDpsIclampRecoveryTransient
/**
 * RunTask is the "meat" of the vis72 diagnostic task.  This is where measurements are made,
 * and results are datalogged.
 *
 * @return single PASS/FAIL result of the task
 */
LTXC::DCVAPI::DiagStatus vis72_DPS_IClamp_recovery_dv::RunTask()
{
    /* Variable, which is return value for RunTask, default true, false when test failed */
    bool dlogPassed(true);
    bool retrieveXmlParams( true );
    int XMLPARAM_tnStart = 0;
    int XMLPARAM_tnEnd = 0;
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_START",XMLPARAM_tnStart );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_END",XMLPARAM_tnEnd );
    UTL::PinML mypins = UTL_VOID;
    
    DLOG::DLogTestTitle("DPS IClamp recovery", XMLPARAM_tnStart, XMLPARAM_tnEnd );
    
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

    DLOG::DLogTestMessage( 1, "Use the \"break on task\" option in combination with the breaktool within SMC+" );
    
    // string variable which is the name of the folder for all the picture results
    std::string timeStamp = TDS7154B_control().retrieveTimeStamp();
    std::string serialNumber = retrieveSerialNumber();

    // string variable which is the name of the folder for all the picture results
    std::string testName = "ICLMP";
    std::string FolderNameString = serialNumber + "/" + timeStamp + "/" + testName;
    
    /*variables which are needed for this test */
    std::ostringstream fileName;
    std::vector<VIS72_TRANSIENT_RANGES_WITH_GANG_LOAD> TRrange;
    LoadBoardSupport().getDpsIclampRecoveryTransient( TRrange );
    
    //with the compensation-settings below the transients are tested
    std::vector<VI_COMPENSATION_TYPE> compensationOptions;
    LoadBoardSupport().getCompensationSettings( compensationOptions );
    
    UTL::PinML myTriggerPin = UTL_VOID;

 /*****************initialize, scoop and loadBoard ****************************/
    LoadBoardSupport().init_VIS72_TESTDIB();
    /*setup scoop*/
    TDS7154B_control().setup_scoop();
    //specific settings

    GPIB.Talk( GPIB_ADDRESS,"HORIZONTAL:MAIN:SCALE 40e-6" );
    
    /*generate the generic folder structure*/
    TDS7154B_control().generateGenericFolderStructure( timeStamp, serialNumber );
    
    std::cout << "be sure the right pins are given in the selection in SMC+, otherwise ganging don't work !!" << std::endl;
    std::cout << "this test is implemented with the following calculation: (channelnumber modulo 16)" << std::endl;
    std::cout << "be sure the right channels are connected to J1 and J2, Channel 37 for example " << std::endl;
    std::cout << "is calculated as 5 and should be on J1, ch25 is number MI_channel_9 on J2" << std::endl;
    std::cout << "connect CH2 on the coax connection of the load-modules" << std::endl;
 /*****************initialize the trigger pin *********************************/

    DCVSelectMode( SELECT_PARALLEL );
    
    DCVSelectFirstPins(mypins);

    utl_IPinML ipins = UTL_GetInternalPinML(mypins);
    utl_IPinMLIter ipinIter = ipins.Begin();
    for( PinMLIter pinIter = mypins.Begin(); !pinIter.End(); ++pinIter, ++ipinIter)
    {
        //we don't use the PVM, so all measurements need to be made sequential
        int channel = (*ipinIter).GetBoardChannel();
        if( channel == TRIGGER_PIN )
        {
            myTriggerPin = *pinIter;
            break;
        }
    }
    if( myTriggerPin == UTL_VOID )
    {
        DLOG::DLogFailMessage( (*myTriggerPin.Begin()).GetSlotNumber()[ SITE_1 ], 0, 0, "TRIGGER_PIN is not in the selection, test cannot be runned", "");
        return DCVAPI::DIAGSTATUS_FAIL;
    }
    
    VI.Connect( myTriggerPin, VI_TO_DUT, VI_MODE_REMOTE );
    VI.ConnectDZ( myTriggerPin, VI_MODE_REMOTE );
    VI.Gate(myTriggerPin, VI_GATE_ON);
    VI.ForceV( myTriggerPin, 2.0, 20.0 );
    
    DCVSelectMode( SELECT_SERIAL );
   
    //open a csv-file for the measurements
    std::ofstream outFile;
    outFile.open( (testName + "_" + serialNumber + "_" + timeStamp + ".csv").c_str() );

    outFile << "channel,pictureName,peak_to_peak_value,rise_time " << std::endl;
    
    while( DCVSelectNextPins(mypins) )
    {
        //look if mypins is pin TRIGGER_PIN, if so skip the loop
        PinMLIter pinIter = mypins.Begin();
        IntM channelM = (*UTL_GetInternalPinML(mypins).Begin()).GetBoardChannel();
        if( channelM == TRIGGER_PIN )
        {
            myTriggerPin = *pinIter;
            continue;
        }
        int channelNr = channelM[SITE_1];
        TDS7154B_control().generateFolderStructureIclampRecovery( FolderNameString, channelNr, TRrange );

        DLOG::DLog( 0, 0, 0, 1, 1, 1, 1, DLOG::DLOG_SCALE_AUTO, DLOG::DLOG_UNIT_INT, "tst" );
        /* switch on the bypass of the triggerPin and disable the cbit*/  
        connectBypass( myTriggerPin, true );
        connectCbit( myTriggerPin, false );  
        
        VIS72_TESTDIB_Module_Variant previousModule = VIS72_TESTDIB_Mod_None;
        
        for( std::vector<VIS72_TRANSIENT_RANGES_WITH_GANG_LOAD>::iterator it = TRrange.begin(); it != TRrange.end(); ++it )
        {
            if( previousModule != (*it).mod )
            {
               if(!LoadBoardSupport().installGangModule( (*it).mod, *it ))
               {
                   DLOG::DLogFailMessage( (*myTriggerPin.Begin()).GetSlotNumber()[ SITE_1 ], 0, 0, "Wrong module is installed", "");
               }

               // connect already the resistor which belongs to this range
                LoadBoardSupport().connect_MOD_Load( (*it).mod ,  
                                                    VIS72_TESTDIB_Channel_Select_Mod_All,
                                                     (*it).res1, 
                                                     VIS72_TESTDIB_Gang_C_None );
                previousModule = (*it).mod;
            }  // else { do nothing } 

            std::ostringstream command;
            command << "CH2:SCAle " <<  MATH.Abs(((*it).TEST_VOLTAGE / 3.0 ));
            GPIB.Talk( GPIB_ADDRESS, command.str().c_str() );

            VI.Gate( mypins, VI_GATE_OFF_HIZ );
            VI.Disconnect( mypins );
            PinML mySlavePins = GetSlavePins(mypins, (*it).gang , false );
            VI.SetConfigIndependent(mySlavePins);
            VI.SetConfigIndependent(mypins);
            VI.SetAccuracy(mypins, VI_ACCURACY_LOW);
            VI.SetConfig( mypins, (*it).FV_RANGE, (*it).MI_RANGE );
            VI.SetMeasureIRange(mypins, (*it).MI_RANGE);
            VI.Connect( mypins, VI_TO_DUT, VI_MODE_REMOTE );
            VI.ConnectDZ( mypins, VI_MODE_REMOTE );
            VI.Gate( mypins, VI_GATE_ON );
            
            for( std::vector<VI_COMPENSATION_TYPE>::iterator comp = compensationOptions.begin(); comp != compensationOptions.end(); ++comp )
            {
                
                VI.SetBandwidthV( mypins, (*comp), 0.0 ); //no bypass capacitor connected
                //when ganging, be sure the GM settings is set to 1.
                if( (*it).gang > 1 )
                {
                    VI_DIAGS().RegWrite( mypins, AD5560_COMP_REG2, (3 << AD5560_COMP_REG2_GM_WE_OFFSET) | (1 << AD5560_COMP_REG2_GM_OFFSET) ); 
                }
                //always keep CC1 connected otherwise this affects the FV-value
                VI.ForceV( mypins, 0, (*it).FV_RANGE );
                VI.SetClampsI(mypins, (*it).MI_RANGE, (*it).CURRENT_LOW );
                VI.ForceV( mypins, (*it).TEST_VOLTAGE, (*it).FV_RANGE );

                /************************************************************************************/
                /*                  from no clamp to short/clamp                                    */
                /************************************************************************************/
                if( double_equals( (*it).CURRENT_LOW, 5e-6 ))
                {
                    GPIB.Talk( GPIB_ADDRESS,"HORIZONTAL:MAIN:SCALE 1000e-6" );
                }
                else if( double_equals( (*it).CURRENT_LOW, 25e-6 ))
                {
                    GPIB.Talk( GPIB_ADDRESS,"HORIZONTAL:MAIN:SCALE 200e-6" );
                }
                else
                {
                    GPIB.Talk( GPIB_ADDRESS,"HORIZONTAL:MAIN:SCALE 40e-6" );
                }
                
                if( (*it).TEST_VOLTAGE > 0 )
                {
                    GPIB.Talk( GPIB_ADDRESS, "CH2:POSITION 0");
                    GPIB.Talk( GPIB_ADDRESS,"MEASUREMENT:MEAS2:TYPE FALL");
                }
                else
                {
                    GPIB.Talk( GPIB_ADDRESS, "CH2:POSITION -3");
                    GPIB.Talk( GPIB_ADDRESS,"MEASUREMENT:MEAS2:TYPE RISE");
                }
                TDS7154B_control().armTrigger();
                /*generate event for triggering */
                connectCbit( myTriggerPin, true );
                //connect the resistor which shorts the dps channel
                LoadBoardSupport().connect_MOD_Short( true, (*it).mod );
                /*capture picture */
                fileName.str("");
                fileName <<  serialNumber << "_" << channelNr <<  "FVRNG_" << (*it).FV_RANGE << "V_TV_" << (*it).TEST_VOLTAGE << "_RLno_to_" << (*it).resistorName1 << "CLno_" << (*it).name << "_c" << (*comp);
                std::ostringstream folderName;
                folderName.str("");
                folderName << FolderNameString << "/" << channelNr << "/" << (*it).name << "no_clamp_to_clamp";
                TDS7154B_control().capture_screenshot( fileName, folderName );
                //open CBIT for the next run
                connectCbit( myTriggerPin, false );
                //store the measurement values
                outFile << channelNr << "," << fileName.str() << ".png,"  <<  TDS7154B_control().retrieveMeasurementValue(1)  << "," << TDS7154B_control().retrieveMeasurementValue(2)  << std::endl;

                /************************************************************************************/
                /*                  from short/clamp to no clamp                                    */
                /************************************************************************************/
                if( (*it).TEST_VOLTAGE > 0 )
                {
                    GPIB.Talk( GPIB_ADDRESS, "CH2:POSITION -3");
                    GPIB.Talk( GPIB_ADDRESS,"MEASUREMENT:MEAS2:TYPE RISE");
                }
                else
                {
                    GPIB.Talk( GPIB_ADDRESS, "CH2:POSITION 0");
                    GPIB.Talk( GPIB_ADDRESS,"MEASUREMENT:MEAS2:TYPE FALL");
                }

                TDS7154B_control().armTrigger();
                /*generate event for triggering */
                connectCbit( myTriggerPin, true );
                //disConnect the resistor which shorts the dps channel
                LoadBoardSupport().connect_MOD_Short( false, (*it).mod );
                /*capture picture */
                fileName.str("");
                fileName <<  serialNumber << "_" << channelNr <<  "FVRNG_" << (*it).FV_RANGE << "V_TV_" << (*it).TEST_VOLTAGE << "_RL_" << (*it).resistorName1 << "_to_no" << "CLno_" << (*it).name << "_c" << (*comp);
                //folderName;
                folderName.str("");
                folderName << FolderNameString << "/" << channelNr << "/" << (*it).name << "clamp_to_no_clamp";
                TDS7154B_control().capture_screenshot( fileName, folderName );
                //open CBIT for the next run
                connectCbit( myTriggerPin, false );
                //store the measurement values
                outFile << channelNr << "," << fileName.str() << ".png,"  <<  TDS7154B_control().retrieveMeasurementValue(1)  << "," << TDS7154B_control().retrieveMeasurementValue(2)  << std::endl;
            }  //for( int cdut = 0; cdut < 1; ++cdut )
        } // for( std::vector<VIS72_TRANSIENT_RANGES_WITH_GANG_LOAD>::iterator it = TRrange.begin(); it != TRrange.end(); ++it )
        /*gate-off and disconnect */
        VI.Gate( mypins, VI_GATE_OFF_HIZ);
        VI.Disconnect(mypins);
    } //while( DCVSelectNextPins(mypins) )
    
    outFile.close();
    
    /************ De-initialize the myTriggerPin */
    connectBypass( myTriggerPin, false );
    connectCbit( myTriggerPin, false );
    
    VI.Gate(myTriggerPin, VI_GATE_OFF_HIZ);
    VI.Disconnect( myTriggerPin );
    
    return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}
