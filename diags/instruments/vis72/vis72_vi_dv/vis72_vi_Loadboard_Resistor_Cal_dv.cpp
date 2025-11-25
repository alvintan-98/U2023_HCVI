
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
/// \file     vis72_vi_Loadboard_Resistor_Cal_dv.cpp
/// \brief    vis72_vi_Loadboard_Resistor_Cal_dv is used to calibrate the 
///           resistors of the loadboard.
///
///
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <fstream>
#include "LoadBoardSupport.h"
#include "vis72_vi_Loadboard_Resistor_Cal_dv.h"
#include "Keithley_GPIBSupport.h"
#include "DMMDiag.h"

const double DNP    = 100e6;
const double NONE   = 200e6;
const double ERROR  = 300e6;

using namespace LTXC;
using namespace LTXC::PHX_VIS72;
using namespace LTXC::DCVAPI;
/**
 * RunTask is the "meat" of the vis72 diagnostic task.  This is where measurements are made,
 * and results are datalogged.
 *
 * @return single PASS/FAIL result of the task
 */
LTXC::DCVAPI::DiagStatus vis72_vi_Loadboard_Resistor_Cal_dv::RunTask()
{
    /* Variable, which is return value for RunTask, default true, false when test failed */
    bool dlogPassed(true);
    bool retrieveXmlParams( true );
    
    std::ofstream outFile;

    int     XMLPARAM_tnStart = 0;
    int     XMLPARAM_tnEnd = 0;
    int     XMLPARAM_module;
    int     XMLPARAM_testIndex = 0;
    UTL::PinML mypins = UTL_VOID;
    
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_START",XMLPARAM_tnStart );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_END",XMLPARAM_tnEnd );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("MODULE",XMLPARAM_module );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TEST_INDEX",XMLPARAM_testIndex );
    
    DLOG::DLogTestTitle("LoadBoard Resistor Cal", XMLPARAM_tnStart, XMLPARAM_tnEnd );
    
    DCVSelectMode( SELECT_PARALLEL );
    DCVSelectFirstPins( mypins );

    /* terminate the test immediately because one or more XML parameters were incorrect */
    if( false == retrieveXmlParams )
    {
        DLOG::DLogFailMessage( (*mypins.Begin()).GetSlotNumber()[ SITE_1 ], 0, 0, "Error while retrieving parameters from XML", "");
        return DCVAPI::DIAGSTATUS_FAIL;
    }
    if (using_sim)
    {
        DLOG::DLogTestMessage( 1, "Test cannot be runned in simulation" );
        return DCVAPI::DIAGSTATUS_PASS;
    }
    
    // Initialize the DMM
    Init_DMM();
    
    //VIS72_DCVMETER dmm = DCVMETER_3458A;
    //dmm = getDMMAvailable();

    DMM().set_remote();
    DMM().SetInputResistance( 10.0E+09 );

    /* init of the loadboard, and cbit-pins */
    LoadBoardSupport().init_VIS72_TESTDIB();

    /* init of keithley 2400 */
    Keithley_GPIBSupport().initKeithley2400();
    TIME.Wait( 0.5 ); //settling time for the Keithley


    Keithley_GPIBSupport().setModeForceCurrent( KEITHLEY_1_A, 20.0 );
    Keithley_GPIBSupport::setOutputOn( );
    
    /*variables used throughout the different tests */
    double Currentvalue = 0;
    double MVvalue = 0;
    double RESvalue = 0;
    resistorStruct y;
    
    if ( 0 == XMLPARAM_testIndex )
    {
        /*
          ____    _    _       __  __ ___                 _     _
         / ___|  / \  | |     |  \/  |_ _|  _ __ ___  ___(_)___| |_ ___  _ __ ___
        | |     / _ \ | |     | |\/| || |  | '__/ _ \/ __| / __| __/ _ \| '__/ __|
        | |___ / ___ \| |___  | |  | || |  | | |  __/\__ \ \__ \ || (_) | |  \__ \
         \____/_/   \_\_____| |_|  |_|___| |_|  \___||___/_|___/\__\___/|_|  |___/

       */

        outFile.open( "MIResistance.csv" );

        outFile << "MI resistors, " << std::endl;
        outFile << "Ideal,Real" << std::endl;

        for( int res = 0x1; res <= 0x20000; res = res << 1 )
        {
            LoadBoardSupport().retrieveMiResValue( static_cast<VIS72_TESTDIB_MI_Resistor>(res), y );

            if( NONE == y.resistorValue  || DNP == y.resistorValue )
            {
                outFile << y.resistorValue << ",";
                outFile << y.resistorValue << "," << std::endl;
                break;
            }
            else
            if (false)  /*( y.resistorValue <= 100 )*/
            {
                /* configure DMM into current measurement. and switch on the Keithley and force 1A */
                DMM().set_meter_config(
                    DcvMeter::DCVM_CURRENT_DC,
                    DcvMeter::DCVM_1_I,
                    DcvMeter::DCVM_NULL_RATE,
                    1e-6 );

                Keithley_GPIBSupport().setModeForceCurrent( KEITHLEY_1_A, 20.0 );

                LoadBoardSupport().connect_DMM_to_MI( static_cast<VIS72_TESTDIB_MI_Resistor>(res), VIS72_TESTDIB_DMM_MI_Low_Resistance_Meas );
                Keithley_GPIBSupport().setCurrent( y.current );
                Keithley_GPIBSupport().setOutputOn();

                TIME.Wait( 0.2 ); //settling time for the Keithley, could be improved

                DMM().make_meter_measurement( Currentvalue, res );

                DMM().set_meter_config(
                        DcvMeter::DCVM_VOLTS_DC,
                        DcvMeter::DCVM_10_V,
                        DcvMeter::DCVM_NULL_RATE,
                        1e-6 );

                TIME.Wait( 0.2 ); //settling time for the DMM-setup, could be improved

                DMM().make_meter_measurement( MVvalue, 100 );

                Keithley_GPIBSupport().setOutputOff();
                /* calculate resistance and add this to the resistance csv file */
                double resistance = MVvalue / Currentvalue;

                if( 100 == MVvalue )
                {
                    resistance = y.resistorValue;
                }

                outFile << y.resistorValue << ",";
                outFile << resistance << "," << std::endl;
            }
            else
            {

                LoadBoardSupport().connect_DMM_to_MI( static_cast<VIS72_TESTDIB_MI_Resistor>(res), VIS72_TESTDIB_DMM_MI_4_Wire_Resistance );

                TIME.Wait( 0.5 ); //stable wait, but could be optimized
                double resistance = MeasureLoadboardResistors( y.resistorValue );
                DLOG::DLog( 7, 1, 1, 10.0, 10.0, 9.0, 11.0, DLOG::DLOG_SCALE_AUTO, DLOG::DLOG_UNIT_INT, "measure the voltage" );
                std::cout << "resistance measured by DMM " << resistance << std::endl;

                outFile << y.resistorValue << ",";
                outFile << resistance << "," << std::endl;
            }
        }

        outFile.close();
    }
    else
    if ( 1 == XMLPARAM_testIndex )
    {

    /*
       ____    _    _       ____   ____ _                   _     _
      / ___|  / \  | |     |  _ \ / ___| |    _ __ ___  ___(_)___| |_ ___  _ __ ___
     | |     / _ \ | |     | |_) | |   | |   | '__/ _ \/ __| / __| __/ _ \| '__/ __|
     | |___ / ___ \| |___  |  __/| |___| |___| | |  __/\__ \ \__ \ || (_) | |  \__ \
      \____/_/   \_\_____| |_|    \____|_____|_|  \___||___/_|___/\__\___/|_|  |___/

    */
        outFile.open( "PCLResistance.csv" );

        outFile << "PCL resistors, " << std::endl;
        outFile << "Ideal,Real" << std::endl;

        for( int res = 0x2; res <= 0x10000; res = res << 1 )
        {
            LoadBoardSupport().retrievePclResValue( static_cast<VIS72_TESTDIB_PCL_Resistor>(res), y );

            if( NONE == y.resistorValue  || DNP == y.resistorValue )
            {
                outFile << y.resistorValue << ",";
                outFile << y.resistorValue << "," << std::endl;
                break;
            }

            if( false ) /* ( y.resistorValue <= 100 ) */
            {
                /* configure DMM into current measurement. and switch on the Keithley and force 1A */
                DMM().set_meter_config(
                    DcvMeter::DCVM_CURRENT_DC,
                    DcvMeter::DCVM_1_I,
                    DcvMeter::DCVM_NULL_RATE,
                    1e-6 );

                Keithley_GPIBSupport().setModeForceCurrent( KEITHLEY_1_A, 20.0 );

                LoadBoardSupport().connect_DMM_to_Pcl( static_cast<VIS72_TESTDIB_PCL_Resistor>(res), VIS72_TESTDIB_DMM_PCL_Low_Resistance_Meas );
                Keithley_GPIBSupport().setCurrent( y.current );
                Keithley_GPIBSupport().setOutputOn();

                TIME.Wait( 0.2 ); //Keithley settling time

                DMM().make_meter_measurement( Currentvalue, res );

                DMM().set_meter_config(
                        DcvMeter::DCVM_VOLTS_DC,
                        DcvMeter::DCVM_10_V,
                        DcvMeter::DCVM_NULL_RATE,
                        1e-6 );

                TIME.Wait( 0.2 ); //Keithley settling time

                DMM().make_meter_measurement( MVvalue, 100 );

                Keithley_GPIBSupport().setOutputOff();
                /* calculate resistance and add this to the resistance csv file */
                double resistance = MVvalue / Currentvalue;

                if( 100 == MVvalue )
                {
                    resistance = y.resistorValue;
                }

                outFile << y.resistorValue << ",";
                outFile << resistance << "," << std::endl;
            }
            else
            {
                LoadBoardSupport().connect_DMM_to_Pcl( static_cast<VIS72_TESTDIB_PCL_Resistor>(res), VIS72_TESTDIB_DMM_PCL_4_Wire_Resistance );
                TIME.Wait( 0.5 ); //stable time, but could be optimized

                double resistance = MeasureLoadboardResistors( y.resistorValue );
                std::cout << "resistance measured by DMM " << resistance << std::endl;

                outFile << y.resistorValue << ",";
                outFile << resistance << "," << std::endl;
            }
        }
        outFile.close();
    }
    else
    if ( 2 == XMLPARAM_testIndex )
    {

    /*
       ____    _    _       ___ ____ _                   _     _
      / ___|  / \  | |     |_ _/ ___| |    _ __ ___  ___(_)___| |_ ___  _ __ ___
     | |     / _ \ | |      | | |   | |   | '__/ _ \/ __| / __| __/ _ \| '__/ __|
     | |___ / ___ \| |___   | | |___| |___| | |  __/\__ \ \__ \ || (_) | |  \__ \
      \____/_/   \_\_____| |___\____|_____|_|  \___||___/_|___/\__\___/|_|  |___/

    */
        outFile.open( "ICLResistance.csv" );

        int chanIndex = 0;
        for( int chan = 0x1; chan <= 0x080; chan = chan << 1 )
        {
            outFile << "ICL resistors, chan: " << chanIndex << "," << std::endl;
            outFile << "Ideal,Real" << std::endl;
            chanIndex++;

            for( int res = 0x1; res <= 0x010; res = res << 1 )
            {
                LoadBoardSupport().retrieveIclResValue( static_cast<VIS72_TESTDIB_ICL_Resistor>(res), y );

                if( NONE == y.resistorValue  || DNP == y.resistorValue )
                {
                    outFile << y.resistorValue << ",";
                    outFile << RESvalue << "," << std::endl;
                    break;
                }

                if( y.resistorValue <= 100 )
                {
                    /* configure DMM into current measurement. and switch on the Keithley and force 1A */
                    DMM().set_meter_config(
                        DcvMeter::DCVM_CURRENT_DC,
                        DcvMeter::DCVM_1_I,
                        DcvMeter::DCVM_NULL_RATE,
                        1e-6 );

                    Keithley_GPIBSupport().setModeForceCurrent( KEITHLEY_1_A, 20.0 );

                    LoadBoardSupport().connect_DMM_to_Icl( static_cast<VIS72_TESTDIB_Channel_Select_ICL>(chan), static_cast<VIS72_TESTDIB_ICL_Resistor>(res), VIS72_TESTDIB_DMM_ICL_Low_Resistance_Meas );
                    Keithley_GPIBSupport().setCurrent( y.current );
                    Keithley_GPIBSupport().setOutputOn();

                    TIME.Wait( 0.2 ); //Keithley settling time

                    DMM().make_meter_measurement( Currentvalue, res );

                    DMM().set_meter_config(
                            DcvMeter::DCVM_VOLTS_DC,
                            DcvMeter::DCVM_10_V,
                            DcvMeter::DCVM_NULL_RATE,
                            1e-6 );

                    TIME.Wait( 0.2 ); //stable wait, but could be optimized

                    DMM().make_meter_measurement( MVvalue, 100 );

                    Keithley_GPIBSupport().setOutputOff();
                    /* calculate resistance and add this to the resistance csv file */
                    double resistance = MVvalue / Currentvalue;

                    if( 100 == MVvalue )
                    {
                        resistance = y.resistorValue;
                    }

                    outFile << y.resistorValue << ",";
                    outFile << resistance << "," << std::endl;
                }
                else
                {
                    LoadBoardSupport().connect_DMM_to_Icl( static_cast<VIS72_TESTDIB_Channel_Select_ICL>(chan), static_cast<VIS72_TESTDIB_ICL_Resistor>(res), VIS72_TESTDIB_DMM_ICL_4_Wire_Resistance );
                    TIME.Wait( 0.2 ); //stable wait, but could be optimized

                    DMM().make_meter_measurement( RESvalue, y.resistorValue );
                    outFile << y.resistorValue << ",";
                    outFile << RESvalue << "," << std::endl;
                }
            }
            outFile << std::endl;
        }
        outFile.close();
    }
    else
    if ( 3 == XMLPARAM_testIndex )
    {
    /*
       ____    _    _        ____    _    _   _  ____               _     _
      / ___|  / \  | |      / ___|  / \  | \ | |/ ___|_ __ ___  ___(_)___| |_ ___  _ __ ___
     | |     / _ \ | |     | |  _  / _ \ |  \| | |  _| '__/ _ \/ __| / __| __/ _ \| '__/ __|
     | |___ / ___ \| |___  | |_| |/ ___ \| |\  | |_| | | |  __/\__ \ \__ \ || (_) | |  \__ \
      \____/_/   \_\_____|  \____/_/   \_\_| \_|\____|_|  \___||___/_|___/\__\___/|_|  |___/
    */
        outFile.open( "GANGResistance.csv" );

        int counter = 0;
        std::vector<VIS72_GANG_MODULE_VARIANTS> mod;
        LoadBoardSupport().getGangModuleVariant( mod );

        DLOG::DLogTestMessage( 1, "Use the ""break on task"" option in combination with the breaktool within SMC+" );

        for( std::vector<VIS72_GANG_MODULE_VARIANTS>::iterator it = mod.begin(); it != mod.end(); ++it )
        {
            if( counter != XMLPARAM_module)
            {
                counter++;
                continue;
            }
            else
            {
                counter++;
            }
            outFile << "Gang resistors, Module: " << (*it).modIndex << "," << std::endl;
            outFile << "Ideal,Real" << std::endl;
            std::cout << "place module " << (*it).modIndex << std::endl;
            if( (*it).modIndex > 4 )
            {
                std::cout << "Swap the HIF/HIS of the DMM to the LOF/LOS of the board, and the LOF/LOS of the DMM to the HIF/HIS of the board" << std::endl;
            }
            else
            {
                std::cout << "Connect the HIF/HIS of the DMM to the HIF/HIS of the board and the LOF/LOS of the DMM to the LOF/LOS of the board" << std::endl;
            }

            dlogPassed &= DLOG::DLog( 0, 0, 0, 1, 1, 1, 1, DLOG::DLOG_SCALE_AUTO, DLOG::DLOG_UNIT_INT, "" );

            if( (*it).modIndex != LoadBoardSupport().retreiveGangModuleVariant() )
            {
                DLOG::DLogFailMessage( (*mypins.Begin()).GetSlotNumber()[ SITE_1 ], 0, 0, "Wrong module is installed", "");
                return DCVAPI::DIAGSTATUS_FAIL;
            }  

            for( int res = 0x1; res <= 0x1000; res = res << 1 )
            {
                LoadBoardSupport().retrieveGangResValue( (*it).var, static_cast<VIS72_TESTDIB_Gang_Resistor>(res), y );

                std::cout << "var " << std::hex << (*it).var << std::endl;
                std::cout << "resistorValue " << y.resistorValue << std::endl;

                if( NONE == y.resistorValue  || DNP == y.resistorValue )
                {
                    outFile << y.resistorValue << ",";
                    outFile << RESvalue << "," << std::endl;
                    continue;
                }

                if (false) /*( y.resistorValue <= 100 )*/
                {
                    /* configure DMM into current measurement. and switch on the Keithley and force 1A */
                    DMM().set_meter_config(
                        DcvMeter::DCVM_CURRENT_DC,
                        DcvMeter::DCVM_1_I,
                        DcvMeter::DCVM_NULL_RATE,
                        1e-6 );

                    Keithley_GPIBSupport().setModeForceCurrent( KEITHLEY_1_A, 20.0 );

                    LoadBoardSupport().connect_DMM_to_Module( (*it).var, static_cast<VIS72_TESTDIB_Gang_Resistor>(res), VIS72_TESTDIB_DMM_MOD_Low_Resistance_Meas );
                    Keithley_GPIBSupport().setCurrent( y.current );
                    Keithley_GPIBSupport().setOutputOn();

                    TIME.Wait( 0.2 ); //stable wait, but could be optimized

                    DMM().make_meter_measurement( Currentvalue, res );

                    DMM().set_meter_config(
                            DcvMeter::DCVM_VOLTS_DC,
                            DcvMeter::DCVM_10_V,
                            DcvMeter::DCVM_NULL_RATE,
                            1e-6 );

                    TIME.Wait( 0.2 ); //stable wait, but could be optimized

                    DMM().make_meter_measurement( MVvalue, 100 );

                    Keithley_GPIBSupport().setOutputOff();
                    /* calculate resistance and add this to the resistance csv file */
                    double resistance = MVvalue / Currentvalue;

                    if( 100 == MVvalue )
                    {
                        resistance = y.resistorValue;
                    }

                    outFile << y.resistorValue << ",";
                    outFile << resistance << "," << std::endl;
                }
                else
                {
                    LoadBoardSupport().connect_DMM_to_Module( (*it).var, static_cast<VIS72_TESTDIB_Gang_Resistor>(res), VIS72_TESTDIB_DMM_MOD_4_Wire_Resistance );

                    TIME.Wait( 0.5 ); //stable wait, but could be optimized

                    double resistance = MeasureLoadboardResistors( y.resistorValue );
                    std::cout << "resistance measured by DMM " << resistance << std::endl;

                    outFile << y.resistorValue << ",";
                    outFile << resistance << "," << std::endl;
                }
            }
            outFile << std::endl;
            /* place the next module in place */
        }
        outFile.close();
    }

    return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

double vis72_vi_Loadboard_Resistor_Cal_dv::MeasureLoadboardResistors( double res )
{
        double meas_res;
        int resolution;
        double settleTime;
      
        DcvMeter::Measure_Range dmm_range = DcvMeter::DCVM_1M_OHM;


        if( res < 10 )
        {
            dmm_range = DcvMeter::DCVM_10_OHM;
            resolution = 1;
            settleTime = 0.1;
        }
        else
        if( res < 100 )
        {
            dmm_range = DcvMeter::DCVM_100_OHM;
            resolution = 1;
            settleTime = 0.1;
        }
        else
        if( res < 1000 )
        {
            dmm_range = DcvMeter::DCVM_1K_OHM;
            resolution = 1;
            settleTime = 0.1;
        }
        else
        if( res < 10e3 )
        {
            dmm_range = DcvMeter::DCVM_10K_OHM;
            resolution = 1;
            settleTime = 0.1;
        }
        else
        if( res < 100e3 )
        {
            dmm_range = DcvMeter::DCVM_100K_OHM;
            resolution = 1;
            settleTime = 2;
        }
        else
        if( res < 1e6 )
        {
            dmm_range = DcvMeter::DCVM_1M_OHM;
            resolution = 1;
            settleTime = 5;
        }
        else
        if( res < 100e6 )
        {
            dmm_range = DcvMeter::DCVM_1M_OHM;
            resolution = 1;
            settleTime = 10;
        }

        DMM().set_remote();
        DMM().SetInputResistance( 10.0E+09 );
        //  1.  Configure DMM in 4W-resistor mode
        DMM().ConnectDVMResistance(0, true);

        DMM().set_meter_config(
                DcvMeter::DCVM_FOUR_RES,
                dmm_range,
                DcvMeter::DCVM_NULL_RATE,
                resolution );


        if( res > 1e6   &&   res < 10e6 )
        {
            PinM pinDMM1 = "DMM3458A_1"; 

            DMMDIAG.Initialize(pinDMM1); 

            DMMDIAG.SetMeasureRange( pinDMM1, 10e6 );
            DMMDIAG.SetMeasureResolution( pinDMM1, 1 );
            DMMDIAG.SetMeasureRate( pinDMM1, DMM_RATE_SLOW );
            DMMDIAG.SetMeasureSamples( pinDMM1, 1024 );
        }
        else
        if( res > 10e6  &&  res < 100e6 )
        {
            PinM pinDMM1 = "DMM3458A_1"; 

            DMMDIAG.Initialize(pinDMM1); 

            DMMDIAG.SetMeasureRange( pinDMM1, 100e6 );
            DMMDIAG.SetMeasureResolution( pinDMM1, 1 );
            DMMDIAG.SetMeasureRate( pinDMM1, DMM_RATE_SLOW );
            DMMDIAG.SetMeasureSamples( pinDMM1, 1024 );
        }
        else
        {
            PinM pinDMM1 = "DMM3458A_1"; 
            DMMDIAG.SetMeasureRate( pinDMM1, DMM_RATE_SLOW );
            DMMDIAG.SetMeasureSamples( pinDMM1, 1024 );
            
        }
        
        
        
        TIME.Wait( settleTime ); //settletime depends on the resistor.
        //the higher the value, the more settle-time is needed.

        //   3. Measure resistor value
        DMM().make_meter_measurement(meas_res, res );

        //   5. Disconnect DMM
        DMM().DisconnectDVM(0);

        return meas_res;
}

