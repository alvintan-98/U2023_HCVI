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
/// \file     vis72_vi_Board_Power_Dissipation_dv.cpp
/// \brief    vis72_vi_Board_Power_Dissipation_dv is a test to determine the
///           temperature of the heatsinks during a full-load of PCL or DPS
///
///
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include "vis72_vi_Board_Power_Dissipation_dv.h"
#include "core/instrument_generic/generic/InstrumentBusSM.h"
#include "core/instrument_generic/generic/Instrument.h"
#include "core/instrument_generic/i2c/I2cGpio.h"
#include <fstream>
#include <utility>
#include <string>
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "Delta_PSU_EthSupport.h"

using namespace LTXC;
using namespace LTXC::PHX_VIS72;
using namespace LTXC::DCVAPI;
using namespace Cosmos;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;
using namespace LTXC::PHX_VIS72::SEG1;
using namespace LTXC::Core;
using namespace UTL;
/**
 * RunTask is the "meat" of the vis72 diagnostic task.  This is where measurements are made,
 * and results are datalogged.
 *
 * @return single PASS/FAIL result of the task
 */
LTXC::DCVAPI::DiagStatus vis72_vi_Board_Power_Dissipation_dv::RunTask()
{
    /* Variable, which is return value for RunTask, default true, false when test failed */
    bool dlogPassed(true);
    bool retrieveXmlParams( true );

    const char* char_FingerboardName = "LTXC_PHX_FINGER_PMVIx";
    const char* alt_FingerboardName  = "LTXC_FB_PMVIx";
    
    /* Parameters which are retrieved from the XML file */
    int     XMLPARAM_tnStart = 0;
    int     XMLPARAM_tnEnd = 0;
    double  XMLPARAM_Accuracy;
    double  XMLPARAM_current;
    int     XMLPARAM_nrRuns = 10;
    int     XMLPARAM_fingerIO = 0x00;
    bool    XMLPARAM_useHawkDib = false;
    bool    XMLPARAM_use_PCL = false;
    int     XMLPARAM_waitTime = 1;
    double  XMLPARAM_Mi_Limit;
    double  XMLPARAM_NominalTemp;
    double  XMLPARAM_Mv_Limit;
    bool    XMLParam_include_cooldownTime;
    int     XMLPARAM_section = 0;
    const char * chan = "10-16,50-55";
    const char * ipAdress = "255.255.255.255";
    
    bool test_evenly_spread_load(false);
    int tn_tempresult_offset = 0;

    
    std::string channelsString("0-71");
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_START",XMLPARAM_tnStart );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_END",XMLPARAM_tnEnd );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("CURRENT", XMLPARAM_current );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("NR_RUNS", XMLPARAM_nrRuns );

    //not standard in XML
    if( false == DiagSupportAPI::GetCharParameter("IP_ADDRESS", ipAdress ) )
    {
        ipAdress = "255.255.255.255"; 
    }
    if( false == DiagSupportAPI::GetCharParameter("WAIT_TIME",XMLPARAM_waitTime) )
    {
        XMLPARAM_waitTime = 2;
    }
    if( false ==  DiagSupportAPI::GetCharParameter("FINGER_IO",XMLPARAM_fingerIO ))
    {
        XMLPARAM_fingerIO = 0x0;
    }
    if( false ==  DiagSupportAPI::GetCharParameter("USE_PCL", XMLPARAM_use_PCL ) )
    {
        XMLPARAM_use_PCL = false;
    }
    if( false ==  DiagSupportAPI::GetCharParameter("USE_HAWK_DIB",XMLPARAM_useHawkDib) )
    {
        XMLPARAM_useHawkDib = false;
    }
    if( false == DiagSupportAPI::GetCharParameter("COOLDOWN",XMLParam_include_cooldownTime ))
    {
        XMLParam_include_cooldownTime = false;
    }
    if( false == DiagSupportAPI::GetCharParameter("SECTION",XMLPARAM_section ))
    {
        XMLPARAM_section = 0;
    }
    
    if(100001 == XMLPARAM_tnStart)
    {
        DLOG::DLogTestTitle("Fullload test evenly spread load", XMLPARAM_tnStart, XMLPARAM_tnEnd );
        test_evenly_spread_load = true;
    }
    else
    {
        switch(XMLPARAM_section)
        {
            case 0:
            default:
                channelsString = "0-23";
                tn_tempresult_offset = 0;
                break;
            case 1:
                channelsString = "24-47";
                tn_tempresult_offset = 1000;
                break;
            case 2:
                channelsString = "48-71";
                tn_tempresult_offset = 2000;
                break;
        }
        
        std::ostringstream buff;
        buff << "Fullload test point load, chan ";
        buff << channelsString;
        DLOG::DLogTestTitle(buff.str().c_str(), XMLPARAM_tnStart, XMLPARAM_tnEnd );
    }
    
    double specLo,specHi;
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("TN_ACCURACY" , XMLPARAM_Accuracy, specLo, specHi, 40, 0.0, 0.0 );
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("NOMINAL_TEMP" ,XMLPARAM_NominalTemp , specLo, specHi, 50, 0.0, 0.0 );
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("ACCURACY_MI" , XMLPARAM_Mi_Limit, specLo, specHi, 40e-3, 0.0, 0.0 );
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("ACCURACY_MV" , XMLPARAM_Mv_Limit, specLo, specHi, 5e-3, 0.0, 0.0 );
    
    std::vector<VIS72_RANGES> DPSRange;
    getDPSRangesandAveraging( DPSRange );

    /* declare and ( initialize ) variables for this test */
    UTL::PinML mypins = UTL_VOID;
    //VIS72_DCVMETER dmmUsedDuringCalibration = DCVMETER_NONE;

    if( false == retrieveXmlParams )
    {
        DLOG::DLogFailMessage( (*mypins.Begin()).GetSlotNumber()[ SITE_1 ], 0, 0, "Error while retrieving parameters from XML", "");
        return DCVAPI::DIAGSTATUS_FAIL;
    }
    
    /* terminate the test immediately because one or more XML parameters were incorrect */
    if( false == dlogPassed )
    {
        return DCVAPI::DIAGSTATUS_FAIL;
    }
    if (using_sim)
    {
        DLOG::DLogTestMessage( 1, "Test cannot be runned in simulation" );
        return DCVAPI::DIAGSTATUS_PASS;
    }

    //dmmUsedDuringCalibration = DCVMETER_34401A1; //for now we assume the least accurate meter is installed.

    //necessary for variable STD_Log comment
    std::ostringstream cmd;

    /********************************************************************************************************/
    /*                                                                                                      */
    /*                                 Fingerboard control                                                  */
    /*                                                                                                      */
    /********************************************************************************************************/
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    
    LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
    bool fingers_all_ok = false;
    
    std::map<int, Core::Instrument*> modules_initialized;
    std::map<int, Core::Instrument*>::iterator module_it;
    Core::Instrument* lbInstr = NULL;
    
    DCVSelectMode( SELECT_PARALLEL_PER_BOARD );
    while( DCVSelectNextPins( mypins ))
    {
        int module;
        int slot = GetSlotNumber( *mypins.Begin() );
        int phCageSlot = translator.systemSlot2physicalCageSlot(slot, module);
        
        module_it = modules_initialized.find(module);
        if(module_it == modules_initialized.end())
        {
            // make sure we initialize the main on this module only once!
            lbInstr = DiagSupportAPI::getMainStreet(module);
            if(NULL != lbInstr)
            {
                modules_initialized.insert(std::make_pair<int, Core::Instrument*>(static_cast<int>(module), static_cast<Core::Instrument*>(lbInstr)));
            }
        }
        else
        {
            // if we already initialized the mainstreet on this module, reuse the stored instrument pointer
            lbInstr = module_it->second;
        }
        
        if(NULL == lbInstr)
        {
            std::ostringstream buff;
            buff << "Failed to get MainStreet information pointer";
            DLOG::DLogFailMessage(slot, 0, 0, buff.str().c_str(), "");
            continue;
        }
    
        std::vector<std::string> fbNameList = {char_FingerboardName, alt_FingerboardName};
        bool finger_ok = DiagSupportAPI::rightFingerBoard(lbInstr, slot, fbNameList);
        fingers_all_ok |= finger_ok;
        
        if(!finger_ok)
        {
            std::ostringstream buff;
            buff << "Finger board does not match what the PMVI FullLoad test expects: ";
            buff << char_FingerboardName << " or " << alt_FingerboardName << " PN 974-1540";
            DLOG::DLogFailMessage(slot, 0, 0, buff.str().c_str(), "");
            continue;
        }
        
        const Core::InstrumentBusSM &busSM =  lbInstr->getBus();

        /* clear the cmd and fill it whit the right data */
        cmd.str("");
        cmd << "slot" << phCageSlot;
        
        Core::I2C_Bus &i2cBus = busSM.getI2cBus( cmd.str() ); 

        const int fingerGpioAddr = 0x30 ;

        Core::I2C_Gpio fngrGpio(i2cBus, fingerGpioAddr);

        fngrGpio.setGpio( hwc, 0x00 );
        Cosmos::MicroSecDelay::wait(100000);//stable wait, but could be optimized

        fngrGpio.setGpio( hwc, 0x0 );
    }
 
    if(!fingers_all_ok)
    {
        return DCVAPI::DIAGSTATUS_FAIL;
    }
    
    UTL::PinML subSelection;
    UTL::PinML subSelection00_23;
    UTL::PinML subSelection24_47;
    UTL::PinML subSelection48_71;
        
    DCVSelectMode(SELECT_PARALLEL);
    while( DCVSelectNextPins(mypins) )
    {
        subSelection.Erase();
        calculateChannels( mypins, subSelection, channelsString );
        
        if(test_evenly_spread_load)
        {
            subSelection00_23.Erase();
            subSelection24_47.Erase();
            subSelection48_71.Erase();

            calculateChannels( mypins, subSelection00_23, "0-23" );
            calculateChannels( mypins, subSelection24_47, "24-47" );
            calculateChannels( mypins, subSelection48_71, "48-71" );
        }

        UTL::PinML invertedSelection = mypins - subSelection;

        VI.ForceV( mypins, 0, 20 );
        VI.SetMeasureIRange( mypins, 5e-6 );
        VI.SetClampsI( mypins, 5e-6, -5e-6 );

        VI.Connect( invertedSelection, VI_TO_DUT, VI_MODE_REMOTE  );
        VI.ConnectDZ( invertedSelection, VI_MODE_REMOTE );
        VI.Connect( subSelection, VI_TO_DUT, VI_MODE_REMOTE );
        VI.ConnectDZ( subSelection, VI_MODE_REMOTE );


        VI.Gate( mypins, VI_GATE_ON );

        for( int i = 0; i < XMLPARAM_nrRuns; ++i)
        {

            FloatS time = TIME.GetTimer();
            if( XMLParam_include_cooldownTime )
            {
                if( i < 900 )
                {
                    VI.Force(subSelection, VI_FORCE_V, 0.68 * XMLPARAM_current, 2.5 , XMLPARAM_current, -0.1 );
                }
                else
                {
                    VI.Force(subSelection, VI_FORCE_V, 0, 20 , 5e-6, -5e-6 );
                }
            }
            else
            {
                VI.Force(subSelection, VI_FORCE_V, 0.68 * XMLPARAM_current, 2.5 , XMLPARAM_current, -0.1 );
            }


            VI.ClearMeasurements(mypins);
            FloatM1D MImeasM1D( subSelection.GetNumPins() );
            FloatM1D measAverageValueForceV( subSelection.GetNumPins() );

            VI.SetAccuracy(subSelection, VI_ACCURACY_LOW);
            VI.SetMeasureVRange( subSelection, 2.5 );
            VI.SetSamplesAverageCount(subSelection, 1024 );

            VI.StartMeasure(subSelection, VI_MEASURE_V, VI_MEASURE_SAMPLES);
             //Wait until Measurement Ready
            VI.Wait(subSelection);

            VI.ReadMeasureAverage(subSelection, measAverageValueForceV, 0.68 * XMLPARAM_current );
            VI.ClearMeasurements(subSelection);

            VI.SetAccuracy(subSelection, VI_ACCURACY_LOW);

            VI.SetSamplesAverageCount(subSelection, 1024 );

            VI.StartMeasure(subSelection, VI_MEASURE_I, VI_MEASURE_SAMPLES);
             //Wait until Measurement Ready
            VI.Wait(subSelection);

            VI.ReadMeasureAverage ( subSelection , MImeasM1D, XMLPARAM_current );
            VI.ClearMeasurements(subSelection);

            std::ostringstream cmd;

            cmd << "Voltage Measurement";
            dlogPassed &= logMultiPinsResult(
                    subSelection,
                    5000 + i,
                    measAverageValueForceV,
                    XMLPARAM_current * 0.68,
                    XMLPARAM_Mv_Limit,
                    DLOG::DLOG_SCALE_AUTO,
                    DLOG::DLOG_UNIT_VOLT,
                    cmd );

            //30mA due to input leakage of the LOS connection, which forces a current
            //trough the 22.1K on the fingerboard, whereby the resulting current
            //can be 30mA higher or lower

            cmd << "Current measurement";
            dlogPassed &= logMultiPinsResult(
                    subSelection,
                    7000 + i,
                    MImeasM1D,
                    XMLPARAM_current,
                    XMLPARAM_Mi_Limit ,
                    DLOG::DLOG_SCALE_AUTO,
                    DLOG::DLOG_UNIT_AMP,
                    cmd );


            //************************************************************************************************
            //do a PVM measurement
            //************************************************************************************************

            VI.SetAccuracy(
                subSelection,
                VI_ACCURACY_HIGH);


            VI.SetSamplesAverageCount(subSelection, 128 );

            VI.StartMeasure(subSelection, VI_MEASURE_V, VI_MEASURE_SAMPLES);

            VI.Wait( subSelection );

            FloatM1D PVMMeasureResultsM1D( subSelection.GetNumPins(), 0.68 * XMLPARAM_current );

            VI.ReadMeasureAverage(subSelection, PVMMeasureResultsM1D, 0 );

            VI.ClearMeasurements( subSelection );

            cmd << "PVM MV voltage ForceV ";
            /* log multiPins results */
            dlogPassed &= logMultiPinsResult(
                    subSelection,
                    9000+i,
                    PVMMeasureResultsM1D,
                    0.68 * XMLPARAM_current,
                    XMLPARAM_Mv_Limit,
                    DLOG::DLOG_SCALE_AUTO,
                    DLOG::DLOG_UNIT_VOLT,
                    cmd );

            //************************************************************************************************
            //Setup the ADC to do the temperature measurement.
            //************************************************************************************************
            IntM1D measResult;
            const float Resolution=(20.0/0x1000000);

            //Set Measurement Buffer Pointer
            VI_DIAGS().RegWrite(subSelection,MEAS_BUF_POINTER, 0x00000000);

            //Write Configuration
            //Sample Period = 12uS, Single Sample, OS=0, Only the measurement is stored
            VI_DIAGS().RegWrite(subSelection,DPS_MEASURE_CONFIG,DPS_MEASURE_CONFIG_SAMPLE_PERIOD_WE |  0x0002 |
                                                          DPS_MEASURE_CONFIG_AVG_COUNT_WE | 0x700 |
                                                          DPS_MEASURE_CONFIG_STORE_ALL_WE);
            VI_DIAGS().RegWrite(subSelection,DPS_ADC_CONFIG,    DPS_ADC_CONFIG_OS_WE);                    //Set OS-Bit to 0

            VI_DIAGS().RegWrite(subSelection,DPS_SETTLING_DELAY, DPS_SETTLING_DELAY_RANGE_WE | DPS_SETTLING_DELAY_RANGE |
                                                           DPS_SETTLING_DELAY_DELAY_WE);
            //Connect MEASOUT to TSense and Enable
            VI_DIAGS().RegWrite(subSelection,AD5560_DPS_REG1, AD5560_DPS_REG1_ME_WE | (0xC << AD5560_DPS_REG1_ME_OFFSET));

            //Settling time AD5560
            LTXC::Cosmos::MicroSecDelay::wait(20000); // wait for 20ms

            //Wait until Measurement Ready
            VI.Wait(subSelection);

            //Start the ADC Measurement
            VI_DIAGS().RegWrite(subSelection,START_MEASUREMENT, START_MEASUREMENT_DPS_WE | START_MEASUREMENT_DPS);
            //Wait until Measurement Ready
            VI.Wait(subSelection);

            //Disconnect MEASOUT
            VI_DIAGS().RegWrite(subSelection,AD5560_DPS_REG1, AD5560_DPS_REG1_ME_WE | (0x0 << AD5560_DPS_REG1_ME_OFFSET));

            if(test_evenly_spread_load)
            {
                // For the evenly spread load we need to split up the pins
                // Because of the airalow over the board the channels on the outside 
                // of the system remain cooler then the channels on the inside of the system
                // For the slots near the edge of the system this is more significant than 
                // the slots in the the middle of the system
                if(0 < subSelection00_23.GetNumPins())
                {
                    FloatM1D measTemperature(subSelection00_23.GetNumPins());
                    measResult = VI_DIAGS().RegRead(subSelection00_23, MEASURED_VALUE, 0x13B645);  //25 Degrees

                    for (int ptr=0; ptr<subSelection00_23.GetNumPins(); ptr++)
                    {
                        //Sign extend
                        if (measResult[SITE_1][ptr] & 0x800000) measResult[SITE_1][ptr]=measResult[SITE_1][ptr] | 0xFF000000;
                        else measResult[SITE_1][ptr]=measResult[SITE_1][ptr] & 0x00FFFFFF;
                        measTemperature[SITE_1][ptr] = (((measResult[SITE_1][ptr] * Resolution) - 1.54)/0.0047) + 25;

                    }

                    dlogPassed &= logMultiPinsResult(
                                                     subSelection00_23,
                                                     11000 + i,
                                                     measTemperature,                     //Measured Temperature
                                                     XMLPARAM_NominalTemp,                      //Nominal Temperature
                                                     ( XMLPARAM_Accuracy ),
                                                     DLOG::DLOG_SCALE_NONE,
                                                     DLOG::DLOG_UNIT_DEGREE,
                                                     "AD5560 DIE temperature");
                }
                
                if(0 < subSelection24_47.GetNumPins())
                {
                    FloatM1D measTemperature(subSelection24_47.GetNumPins());
                    measResult = VI_DIAGS().RegRead(subSelection24_47, MEASURED_VALUE, 0x13B645);  //25 Degrees

                    for (int ptr=0; ptr<subSelection24_47.GetNumPins(); ptr++)
                    {
                        //Sign extend
                        if (measResult[SITE_1][ptr] & 0x800000) measResult[SITE_1][ptr]=measResult[SITE_1][ptr] | 0xFF000000;
                        else measResult[SITE_1][ptr]=measResult[SITE_1][ptr] & 0x00FFFFFF;
                        measTemperature[SITE_1][ptr] = (((measResult[SITE_1][ptr] * Resolution) - 1.54)/0.0047) + 25;

                    }

                    dlogPassed &= logMultiPinsResult(
                                                     subSelection24_47,
                                                     12000 + i,
                                                     measTemperature,                     //Measured Temperature
                                                     XMLPARAM_NominalTemp,                      //Nominal Temperature
                                                     ( XMLPARAM_Accuracy ),
                                                     DLOG::DLOG_SCALE_NONE,
                                                     DLOG::DLOG_UNIT_DEGREE,
                                                     "AD5560 DIE temperature");
                }
                
                if(0 < subSelection48_71.GetNumPins())
                {
                    FloatM1D measTemperature(subSelection48_71.GetNumPins());
                    measResult = VI_DIAGS().RegRead(subSelection48_71, MEASURED_VALUE, 0x13B645);  //25 Degrees

                    for (int ptr=0; ptr<subSelection48_71.GetNumPins(); ptr++)
                    {
                        //Sign extend
                        if (measResult[SITE_1][ptr] & 0x800000) measResult[SITE_1][ptr]=measResult[SITE_1][ptr] | 0xFF000000;
                        else measResult[SITE_1][ptr]=measResult[SITE_1][ptr] & 0x00FFFFFF;
                        measTemperature[SITE_1][ptr] = (((measResult[SITE_1][ptr] * Resolution) - 1.54)/0.0047) + 25;

                    }

                    dlogPassed &= logMultiPinsResult(
                                                     subSelection48_71,
                                                     13000 + i,
                                                     measTemperature,                     //Measured Temperature
                                                     XMLPARAM_NominalTemp,                      //Nominal Temperature
                                                     ( XMLPARAM_Accuracy ),
                                                     DLOG::DLOG_SCALE_NONE,
                                                     DLOG::DLOG_UNIT_DEGREE,
                                                     "AD5560 DIE temperature");
                }
            }
            else
            {
                FloatM1D measTemperature(subSelection.GetNumPins());
                measResult = VI_DIAGS().RegRead(subSelection, MEASURED_VALUE, 0x13B645);  //25 Degrees

                for (int ptr=0; ptr<subSelection.GetNumPins(); ptr++)
                {
                    //Sign extend
                    if (measResult[SITE_1][ptr] & 0x800000) measResult[SITE_1][ptr]=measResult[SITE_1][ptr] | 0xFF000000;
                    else measResult[SITE_1][ptr]=measResult[SITE_1][ptr] & 0x00FFFFFF;
                    measTemperature[SITE_1][ptr] = (((measResult[SITE_1][ptr] * Resolution) - 1.54)/0.0047) + 25;

                }

                dlogPassed &= logMultiPinsResult(
                                                 subSelection,
                                                 11000 + i + tn_tempresult_offset,
                                                 measTemperature,                     //Measured Temperature
                                                 XMLPARAM_NominalTemp,                      //Nominal Temperature
                                                 ( XMLPARAM_Accuracy ),
                                                 DLOG::DLOG_SCALE_NONE,
                                                 DLOG::DLOG_UNIT_DEGREE,
                                                 "AD5560 DIE temperature");
            }


             //Init ADC config
            VI_DIAGS().RegWrite(subSelection,DPS_MEASURE_CONFIG,DPS_MEASURE_CONFIG_SAMPLE_PERIOD_WE |
                                                          DPS_MEASURE_CONFIG_AVG_COUNT_WE |
                                                          //DPS_MEASURE_CONFIG_OS_WE |
                                                          DPS_MEASURE_CONFIG_STORE_ALL_WE);
            VI_DIAGS().RegWrite(subSelection,DPS_ADC_CONFIG,    DPS_ADC_CONFIG_OS_WE | (0 << DPS_ADC_CONFIG_OS_OFFSET) );    //Set OS-Bits

            time = TIME.GetTimer() - time ;
            
            if(time < XMLPARAM_waitTime)
            {
                TIME.Wait( XMLPARAM_waitTime - time );
            }
        }

        VI.Gate( mypins, VI_GATE_OFF_HIZ );
        VI.Disconnect( mypins );
    }
    return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

void vis72_vi_Board_Power_Dissipation_dv::calculateChannels( const UTL::PinML mypins, UTL::PinML &mySelectionPins, std::string channels )
{
    //first clear the total selection
    mySelectionPins.Clear();

    size_t pos1 = 0;
    size_t pos2 = 0;

    std::vector<std::string> fromTo;
    std::vector<std::string> single;

    while((pos2 = channels.find("-", pos2)) != std::string::npos)
    {
        pos1 = channels.rfind(",", pos2);
        fromTo.push_back( channels.substr( pos1 + 1, pos2 - pos1 ));

        pos1 = pos2;
        pos2 = channels.find(",", pos1);
        fromTo.push_back( channels.substr( pos1 + 1, pos2 - ( pos1 + 1 )));
        pos1 = pos2 + 1;
    }

    pos1 = 0;
    pos2 = 0;
    while((pos2 = channels.find(",", pos2)) != std::string::npos )
    {
        std::string tempString = channels.substr( pos1, pos2 - pos1);
        if( tempString.find( "-", 0 ) == std::string::npos )
        {
            single.push_back( channels.substr( pos1, pos2 - pos1 ));
        }
        pos1 = pos2 + 1;
        pos2 += 1;
    }

    //when not found a  , or a - then it is only a single pin or the last pin
    if( (( channels.find(",", pos2)) == std::string::npos ) && (( channels.find("-", pos2)) == std::string::npos ) )
    {
       single.push_back( channels.substr( pos1, pos2 - pos1 ));
    }

    //now convert all the strings to int, if it fails, then it means that there where invalid characters
    std::vector<int> fromToInteger;

    for(std::vector<std::string>::iterator it = fromTo.begin(); it != fromTo.end(); ++it )
    {
        fromToInteger.push_back( atoi( (*it).c_str() ));
    }

    std::vector<int> singleInteger;

    for(std::vector<std::string>::iterator it = single.begin(); it != single.end(); ++it )
    {
        singleInteger.push_back( atoi( (*it).c_str() ));
    }

    BoolS1D mask( 72, false );

    int stateMachineState = 0;
    int fromPoint = 0;
    int tillPoint = 0;
    for(std::vector<int>::iterator it = fromToInteger.begin(); it != fromToInteger.end(); ++it )
    {
        switch( stateMachineState )
        {
            case 0:
            {
                fromPoint = (*it);
                stateMachineState = 1;
                break;
            }
            case 1:
            {
                tillPoint = (*it);

                for(int i = fromPoint; i <= tillPoint; i++)
                {
                    mask[ i ] = true;
                }
                stateMachineState = 0;
                break;
            }
            default:
            {
                std::cout << "stateMachineError" << std::endl;
                break;
            }
        }
    }

    for(std::vector<int>::iterator it = singleInteger.begin(); it != singleInteger.end(); ++it )
    {
        mask[ (*it)] = true;
    }
    
    utl_IPinML ipins = UTL_GetInternalPinML(mypins);
    utl_IPinMLIter ipinIter = ipins.Begin();
    for( PinMLIter pinIter = mypins.Begin(); !pinIter.End(); ++pinIter, ++ipinIter)
    {
        int chan = (*ipinIter).GetBoardChannel();

        if( mask[ chan])
        {
            mySelectionPins += (*pinIter);
        }
    }
}
