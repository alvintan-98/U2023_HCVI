
/*************************************************************************\
 * (c) Copyright 2012-2025, Cohu, Inc.                                     *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
 *   writing by Cohu, you have no license to use or exploit this           *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of Cohu, Inc.              *
 *   All Rights Reserved.                                                  *
 \*************************************************************************/

/////////////////////////////////////////////////////////////////////////////////////
/// \file     vis72_vi_PVM_Thermal_Sensor_dv.cpp
/// \brief
///
///
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include "vis72_vi_PVM_Thermal_Sensor_dv.h"

#include "instrument_generic/i2c/I2cTempLM75.h"
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"

using namespace LTXC;
using namespace LTXC::DCVAPI;
using namespace LTXC::Core;

/**
 * RunTask is the "meat" of the vis72 diagnostic task.  This is where measurements are made,
 * and results are datalogged.
 *
 * @return single PASS/FAIL result of the task
 */
LTXC::DCVAPI::DiagStatus vis72_vi_PVM_Thermal_Sensor_dv::RunTask()
{
    /* Variable, which is return value for RunTask, default true, false when test failed */
    bool dlogPassed(true);
    bool retrieveXmlParams( true );
    
    /* Parameters which are retrieved from the XML file */
    int     XMLPARAM_tnStart;
    int     XMLPARAM_tnEnd;
    int     XMLPARAM_diagType; //0=Customer Verification, 1=Factory Verification, 2=Characterization
    UTL::PinML mypins;
    
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_START",XMLPARAM_tnStart );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_END",XMLPARAM_tnEnd );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("DIAG_TYPE",XMLPARAM_diagType );
    
    DLOG::DLogTestTitle("PVM Thermal Sensor Chk", XMLPARAM_tnStart, XMLPARAM_tnEnd );
    
    DCVSelectMode( SELECT_PARALLEL );
    DCVSelectFirstPins( mypins );

    if( false == retrieveXmlParams )
    {
        DLOG::DLogFailMessage( (*mypins.Begin()).GetSlotNumber()[ SITE_1 ], 0, 0, "Error while retrieving parameters from XML", "");
        return DCVAPI::DIAGSTATUS_FAIL;
    }
    /* declare and ( initialize ) variables for this test */
    VIS72_DCVMETER dmmUsedDuringCalibration = DCVMETER_3458A;

    if( ( 0 > XMLPARAM_diagType) ||  ( 10 < XMLPARAM_diagType ) )
    {
        dlogPassed = false;
        DLOG::DLogFailMessage( (*mypins.Begin()).GetSlotNumber()[ SITE_1 ], 0, 0, "Diagtype is out of range { 0.0 - 10.0 } ", "");
    }
    /* terminate the test immediately because one or more XML parameters were incorrect */
    if( false == dlogPassed )
    {
        return DCVAPI::DIAGSTATUS_FAIL;
    }

    /*
      ___ ____   ____
     |_ _|___ \ / ___|
      | |  __) | |
      | | / __/| |___
     |___|_____|\____|

     */

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());

    DCVSelectMode( SELECT_SERIAL );

    int testIdDefault = calculateDefaultTestIdOffset( dmmUsedDuringCalibration, XMLPARAM_diagType);

    while( DCVSelectNextPins( mypins ) )
    {
        utl_IPinMLIter pinIter = UTL_GetInternalPinML(mypins).Begin();
        int slot    = (*pinIter).GetBoardSlot();
        int channel = (*pinIter).GetBoardChannel();

        double tempHot = 30; 
        double tempCold = 20; 
        
        if(!using_sim)
        {
            tempHot = getTempPvm(mypins,0);
            tempCold = getTempPvm(mypins,1);
        }

        int testId = calculateTestIdPvm( testIdDefault, 1, 0, false );

        /* Datalog here: */
        dlogPassed &= DLOG::DLog(testId, slot , channel,
            tempHot,
            30, /*expected results 30 degree */
            0,80,   // lower & upper limits
            DLOG::DLOG_SCALE_NONE,
            DLOG::DLOG_UNIT_DEGREE,
            "Hot temperature sensor");

        /*offset for cold temperature-measurement*/
        testId += 100;

        /* Datalog here: */
        dlogPassed &= DLOG::DLog(testId, slot , channel,
            tempCold,
            20, /*expected results 20 degree */
            0,80,   // lower & upper limits
            DLOG::DLOG_SCALE_NONE,
            DLOG::DLOG_UNIT_DEGREE,
            "Cold temperature sensor");
    }
    return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

/* Returns the temperature for the PVM of the first pin of the pinML.
 * The sensor number determines if the Hot(0) or the Cold(1) sensor is used.
 */
double vis72_vi_PVM_Thermal_Sensor_dv::getTempPvm(UTL::PinML mypins, int sensorNr)
{
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    int channel = (*UTL_GetInternalPinML(mypins).Begin()).GetBoardChannel();
    int sensorBase = (channel/24)*2 + 2; // Calculate sensor base.

    utl_IPinML int_pins = UTL_GetInternalPinML(mypins);
    Core::Resource resource(int_pins.GetFilteredTesterBusResource());

    const Core::Instrument &tmpInstr = resource.getInstrument();

    // Use I2C bus / id# to properly select the wanted TempSensor.
    // Create temporary temp sensor to read the temp.
    Core::I2C_Bus &i2c(tmpInstr.getBus().getI2cBus("CpiB1"));
    Core::I2C_LM75TempSensor _lm75(sensorNr, "PVM", i2c, sensorBase + sensorNr);

    return _lm75.readTemp(hwc);
}
