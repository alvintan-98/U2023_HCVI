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
/// \file     Keithley_GPIBSupport.cpp
/// \brief    Keithley_GPIBSupport provides api-calls to communicate with 
///           the Keithley 2400 by GPIB
///
/////////////////////////////////////////////////////////////////////////////////////

#include <sstream>
#include <string.h>
#include <fstream>
#include <iostream>
#include <stdlib.h>
#include "Unison.h"
#include "cosmlib/time/MicroSecDelay.h"

#include "Keithley_GPIBSupport.h"

using namespace LTXC::Cosmos;

/**
 * Constructor
 */
Keithley_GPIBSupport::Keithley_GPIBSupport()
{

}

/**
 * Destructor
 */
Keithley_GPIBSupport::~Keithley_GPIBSupport()
{

}

/**
 * Initialize the Keithley to be able to communicate with it
 *
 * This init function assumes that address 11 is used as
 * GPIB address.
 *
 * @return returns true if init was succesfull otherwise false
 */
void Keithley_GPIBSupport::initKeithley2400()
{
    /* default address of the Keithley 2400*/
    GPIB.Detect( 11);
    GPIB.Initialize( 11, GPIB_EOS_DEFAULT, '\0' );
    std::cout << "GPIB " << GPIB.GetEosChar( 11 ) <<  std::endl;
    GPIB.Talk( 11, "*RST" );
    MicroSecDelay::wait(100000); // wait 100ms
    GPIB.DeviceClear( 11 );
    GPIB.Talk( 11, "*CLS" );
    GPIB.Talk( 11, ":OUTP:SMODE HIMP" );
    GPIB.Talk( 11, ":SYSTem:BEEPer:STATe 0" );
    GPIB.Talk( 11, ":OUTP OFF" );

}
/**
 * sets the mode of the Keithley to force current
 *
 * @param currentRange in which Keithley should work.
 * @param voltageLimit, rounded down to the nearest supported level
 *
 */
bool Keithley_GPIBSupport::setModeForceCurrent( KEITHLEY_CURRENT_RANGES range,  double voltageClamp )
{
    bool succes = true;

    GPIB.Talk( 11, ":SOUR:FUNC CURR" );

    GPIB.Talk( 11, ":SOUR:CURR 0.0" );

    GPIB.Talk( 11, ":SENS:FUNC 'VOLT'" );
    GPIB.Talk( 11, ":SENS:VOLT:RANG:AUTO ON" );
    GPIB.Talk( 11, ":FORM:ELEM VOLT" );


    switch( range )
    {
        case KEITHLEY_1_uA:
        {
            GPIB.Talk( 11, ":SOUR:CURR:RANG 1e-6" );
            GPIB.Talk( 11, ":SENS:CURR:RANG 1e-6" );
            break;
        }
        case KEITHLEY_10_uA:
        {
            GPIB.Talk( 11, ":SOUR:CURR:RANG 10e-6" );
            GPIB.Talk( 11, ":SENS:CURR:RANG 10e-6" );
            break;
        }
        case KEITHLEY_100_uA:
        {
            GPIB.Talk( 11, ":SOUR:CURR:RANG 100e-6" );
            GPIB.Talk( 11, ":SENS:CURR:RANG 100e-6" );
            break;
        }
        case KEITHLEY_1_mA:
        {
            GPIB.Talk( 11, ":SOUR:CURR:RANG 1e-3" );
            GPIB.Talk( 11, ":SENS:CURR:RANG 1e-3" );
            break;
        }
        case KEITHLEY_10_mA:
        {
            GPIB.Talk( 11, ":SOUR:CURR:RANG 10e-3" );
            GPIB.Talk( 11, ":SENS:CURR:RANG 10e-3" );
            break;
        }
        case KEITHLEY_100_mA:
        {
            GPIB.Talk( 11, ":SOUR:CURR:RANG 100e-3" );
            GPIB.Talk( 11, ":SENS:CURR:RANG 100e-3" );
            break;
        }
        case KEITHLEY_1_A:
        {
            GPIB.Talk( 11, ":SOUR:CURR:RANG 1" );
            GPIB.Talk( 11, ":SENS:CURR:RANG 1" );
            break;
        }
        default:
        {
            succes = false;
            return succes;
            break;
        }
    }

    /* set the protection clamp current*/
    std::ostringstream cmd("");
    cmd << ":SENS:VOLT:PROT " << voltageClamp;

    GPIB.Talk( 11, cmd.str().c_str() );

    return succes;
}

/**
 * sets the mode of the Keithley to force voltage
 *
 * @param VoltageRange in which Keithley should work.
 * @param Max current which may flow
 *
 */
bool Keithley_GPIBSupport::setModeForceVoltage( KEITHLEY_VOLTAGE_RANGES range,  double currentClamp, bool fourWire )
{
    bool succes = true;

    GPIB.Talk( 11, ":SOUR:FUNC VOLT" );

    GPIB.Talk( 11, ":SOUR:VOLT 0.0" );

    GPIB.Talk( 11, ":SENS:FUNC 'CURR'" );
    GPIB.Talk( 11, ":SENS:CURR:RANG:AUTO ON" );
    GPIB.Talk( 11, ":FORM:ELEM CURR" );


    switch( range )
    {
        case KEITHLEY_200_MV:
        {
            GPIB.Talk( 11, ":SOUR:VOLT:RANG 200e-3" );
            break;
        }
        case KEITHLEY_2_V:
        {
            GPIB.Talk( 11, ":SOUR:VOLT:RANG 2" );
            break;
        }
        case KEITHLEY_20_V:
        {
            GPIB.Talk( 11, ":SOUR:VOLT:RANG 20" );
            break;
        }
        case KEITHLEY_200_V:
        {
            GPIB.Talk( 11, ":SOUR:VOLT:RANG 200" );
            break;
        }
        default:
        {
            succes = false;
            return succes;
            break;
        }
    }

    /* set the protection clamp current*/
    std::ostringstream cmd("");
    cmd << ":SENS:CURR:PROT " << currentClamp;

    GPIB.Talk( 11, cmd.str().c_str() );
    
    cmd.str("");
    cmd << ":SENS:CURR:RANG " << currentClamp;
    GPIB.Talk( 11, cmd.str().c_str() );
    
    if( fourWire )
    {
        GPIB.Talk( 11, ":SYST:RSEN ON" );
    }
    else
    {
        GPIB.Talk( 11, ":SYST:RSEN OFF" );  
    }
    

    return succes;
}

void Keithley_GPIBSupport::setOutputOn( )
{
     GPIB.Talk( 11, ":OUTP ON" );
}

void Keithley_GPIBSupport::setOutputOff( )
{
     GPIB.Talk( 11, ":OUTP OFF" );
}

void Keithley_GPIBSupport::setVoltage( double setVoltage )
{
    /* set the voltage */
    /* set the protection clamp current*/
    std::ostringstream cmd("");
    cmd << ":SOUR:VOLT " << setVoltage;

    GPIB.Talk( 11, cmd.str().c_str() );
}

void Keithley_GPIBSupport::setCurrent( double setCurrent )
{
    /* set the current */

    /* clamp the value if it is bigger then supported by Keithley */
    if( setCurrent > 1.05 )
    {
        setCurrent = 1.05;
    }

    std::ostringstream cmd("");
    cmd << ":SOUR:CURR " << setCurrent;

    GPIB.Talk( 11, cmd.str().c_str() );

    GPIB.Talk( 11, ":READ?" );
    StringS currentS = GPIB.Listen(11);
    /*flush readed string */
    currentS = "";
}

