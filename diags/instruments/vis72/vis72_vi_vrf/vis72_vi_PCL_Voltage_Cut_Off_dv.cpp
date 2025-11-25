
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
/// \file     vis72_vi_PCL_Voltage_Cut_Off_dv.cpp
/// \brief
///
///
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <math.h>
#include "vis72_vi_PCL_Voltage_Cut_Off_dv.h"

using namespace LTXC;
using namespace LTXC::DCVAPI;
using namespace LTXC::PHX_VIS72::SEG1;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;

/**
 * RunTask is the "meat" of the vis72 diagnostic task.  This is where measurements are made,
 * and results are datalogged.
 *
 * @return single PASS/FAIL result of the task
 */
LTXC::DCVAPI::DiagStatus vis72_vi_PCL_Voltage_Cut_Off_dv::RunTask()
{
     /* Variable, which is return value for RunTask, default true, false when test failed */
    bool dlogPassed(true);
    bool retrieveXmlParams( true );
    
    /* Parameters which are retrieved from the XML file */
    int     XMLPARAM_tnStart = 0;
    int     XMLPARAM_tnEnd = 0;
    int     XMLPARAM_diagType; //0=Customer Verification, 1=Factory Verification, 2=Characterization
    UTL::PinML mypins = UTL_VOID;
    
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_START",XMLPARAM_tnStart );         
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_END",XMLPARAM_tnEnd );             
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("DIAG_TYPE",XMLPARAM_diagType );       

    DLOG::DLogTestTitle("PCL Voltage CutOff Vrf", XMLPARAM_tnStart, XMLPARAM_tnEnd);
    
    DCVSelectMode( SELECT_PARALLEL );
    DCVSelectFirstPins( mypins );

    if( false == retrieveXmlParams )
    {
        DLOG::DLogFailMessage( (*mypins.Begin()).GetSlotNumber()[ SITE_1 ], 0, 0, "Error while retrieving parameters from XML", "");
        return DCVAPI::DIAGSTATUS_FAIL;
    }

    
    std::vector<VIS72_FI_RANGES> FIRange;
    getPCLRangesandAveraging( FIRange );

    VIS72_DCVMETER dmmUsedDuringCalibration = DCVMETER_3458A;

    /* declare and ( initialize ) variables for this test */
    int testId = 0;

    //necessary for variable STD_Log comment
    std::ostringstream cmd;

    //check if any of the retrieved parameters are invalid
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

    std::set<int> chansdone;
    
    DCVSelectMode( SELECT_PER_PVM );
    
    testId = XMLPARAM_tnStart;

    /* Main Test Loop */
    while ( DCVSelectNextPins(mypins) )
    {
        PinML skippins;
        utl_IPinML ipins = UTL_GetInternalPinML(mypins);
        utl_IPinMLIter pinIter = ipins.Begin();
        for(int i = 0; i < mypins.GetNumPins(); ++pinIter, ++i)
        {
            PinM pin = mypins[i];
            const int slotnr = (*pinIter).GetBoardSlot();
            const int channr = (*pinIter).GetBoardChannel();
            int ch = (8 * (int)(channr / 8)) + (channr % 2);
            if(chansdone.end() != chansdone.find((slotnr * 1000) + ch))
            {
                skippins += pin;
            }
            else
            {
                chansdone.insert((slotnr * 1000) + ch);
            }
        }
        
        mypins -= skippins;        
        if(0 == mypins.GetNumPins())
        {
            continue;
        }
        
        FloatM1D        PclVCutOff( mypins.GetNumPins() );
        FloatM1D        PclEndIPcl( mypins.GetNumPins() );
        FloatM1D        PclEndIDps( mypins.GetNumPins() );
        
        IntM1D          FinDacCValue ( mypins.GetNumPins() );
        int             finDacCOffset;
        
        double          theForceVoltage;
        double          expectedCutOff;
        double          CutOffStart;
        double          CutOffEnd;
        int             i;
        int             vForceCalculated;
        PinMLIter       PinIter;
        
        int             boardRelays = ( VIS72::VI::REL_CON_LS_GND  );
        
        int testIdDefault = calculateDefaultTestIdOffset( dmmUsedDuringCalibration, XMLPARAM_diagType );
        
        for( std::vector<VIS72_FI_RANGES>::iterator it = FIRange.begin(); it != FIRange.end(); ++it)
        {
            for(int posneg = 0; posneg <= 1; ++posneg)
            {
                double voltageStep   = 0.01;
                double ilimit = 0.005;
                double vlimit = 0.3;
                
                double expectedStartIDps = -(*it).MINIMUM_CURRENT;
                double expectedStartIPcl =  (*it).MINIMUM_CURRENT;

                // New code, loosely based on PCL_FI_MI_MV
                IntM1D t1, t2;

                if(0 == posneg)
                {
                    // setup expected values
                    if( -1.0 == (*it).CURRENT )
                    {
                        expectedCutOff = +2.7;

                        CutOffStart = +1.9;
                        CutOffEnd = +3.5;
                    }
                    else if( -0.2 == (*it).CURRENT )
                    {
                        expectedCutOff = +8.7;

                        CutOffStart = +7.9;
                        CutOffEnd = +9.5;
                    }
                    else if( 0.2 == (*it).CURRENT )
                    {
                        expectedCutOff = +1.0;

                        // in this range the cut-off voltage is not part of the range
                        CutOffStart = +0.0;
                        CutOffEnd = +1.5;
                    }
                }
                else
                {
                    expectedCutOff = -2.7;
                    voltageStep   = -0.01;

                    CutOffStart = -2.0;
                    CutOffEnd = -3.5;
                    
                    expectedStartIDps *= -1.0;
                    expectedStartIPcl *= -1.0;
                }

                //************************************************
                //*  Measure in positive direction               *
                //************************************************

                // for this test also the CON_LS_GND should be connected
                SetBoardRelay( mypins, (VIS72::VI::VIS72_BOARD_RELAYS) ( boardRelays ), true );
                TIME.Wait( RELAY_CLOSE_TIME ); //CLOSE TIME of the relais

                VI.Gate(mypins, VI_GATE_OFF_HIZ);

                // Disconnect the pins before any setting can be made
                VI.Disconnect(mypins);

                // switch of the DPS driver
                VI_DIAGS().RegWrite(
                    mypins, 
                    HAWK::AD5560_DPS_REG1, 
                    0x0                                     |   // Gate Off
                    HAWK::AD5560_DPS_REG1_SW_INH_WE         );

                // Clear PCL alarms
                VI_DIAGS().RegWrite(
                    mypins, 
                    HAWK::PCL_STATUS, 
                    HAWK::PCL_STATUS_ALM        |
                    HAWK::PCL_STATUS_PCL_OVLD   |
                    HAWK::PCL_STATUS_ALM_WE     |
                    HAWK::PCL_STATUS_PCL_OVLD_WE  );

                VI.ForceI( mypins, (*it).MINIMUM_CURRENT, (*it).CURRENT );

                TIME.Wait( 0.01 ); //stable wait, but could be optimized

                // Connect AD5560 internal 10k resistor
                VI_DIAGS().RegWrite(
                    mypins, 
                    AD5560_DPS_REG2, 
                    AD5560_DPS_REG2_INT10K      |
                    AD5560_DPS_REG2_INT10K_WE   );

                // Power-up force amplifier and MEAS_OUT gain x0.2
                VI_DIAGS().RegWrite(
                    mypins, 
                    HAWK::AD5560_SYS_CTRL, 
                    (0x2 << HAWK::AD5560_SYS_CTRL_GAIN_OFFSET)  | 
                    HAWK::AD5560_SYS_CTRL_GAIN_WE_OFFSET        |
                    HAWK::AD5560_SYS_CTRL_FINGND_WE             );

                // Set DPS to 20V/25mA range. We will keep the PCL to the lowest current, because we are only interest in the cut-off voltage
                // and we have to be able to go beyond 8V
                VI_DIAGS().RegWrite(
                    mypins, 
                    HAWK::AD5560_DPS_REG1, 
                    HAWK::AD5560_DPS_REG1_SW_INH            |   // Gate On
                    (0x4 << HAWK::AD5560_DPS_REG1_I_OFFSET) |   // IR 25mA
                    (0x9 << HAWK::AD5560_DPS_REG1_ME_OFFSET)|   // MI Mode, Enable MeasOut
                    HAWK::AD5560_DPS_REG1_SW_INH_WE         |   
                    HAWK::AD5560_DPS_REG1_I_WE              |
                    HAWK::AD5560_DPS_REG1_ME_WE             );

                // Clear PCL alarms
                VI_DIAGS().RegWrite(
                    mypins, 
                    HAWK::PCL_STATUS, 
                    HAWK::PCL_STATUS_ALM        |
                    HAWK::PCL_STATUS_PCL_OVLD   |
                    HAWK::PCL_STATUS_ALM_WE     |
                    HAWK::PCL_STATUS_PCL_OVLD_WE  );

                TIME.Wait( 0.01 ); //stable wait, but could be optimized

                VI.Connect( mypins, VI_TO_DUT, VI_MODE_LOCAL );
                VI.Gate( mypins, VI_GATE_ON );
                TIME.Wait( 0.01 ); //stable wait, but could be optimized

                //
                // change the FV range to go from -3.5V to +19V
                //
                // Read offset values from all selected pins
                FinDacCValue = VI_DIAGS().RegRead(mypins, AD5560_FIN_DAC_C, 0x8F97);

                // calculate how much we have to change the offset
                finDacCOffset = (int)(1.0 / VIS72::VI::DPS_FV_RANGE_20_V_OFFSET_LSB);

                // Calculate the new offset and write the updated offsets to the AD5560 registers
                for (PinIter = mypins.Begin(), i = 0; !PinIter.End(); ++PinIter, ++i)
                {
                    VI_DIAGS().RegWrite(*PinIter, AD5560_FIN_DAC_C, ( FinDacCValue[SITE_1][i] - finDacCOffset) | 0xFFFF0000);
                }

                // Initialize positive cut-off to zero, so we know if one of the clamps didn't trip
                for(i = 0; i < mypins.GetNumPins(); i++)
                {
                    PclVCutOff[ SITE_1 ][i] = 0.0;
                }

                // Program DPS to 0V before connecting the PCL
                vForceCalculated = ( 2.5 + (0.0 + 1.0) ) * (0x10000 / 22.5 );
                VI_DIAGS().RegWrite( mypins, AD5560_FIN_DAC_X1, 0xFFFF0000 | vForceCalculated );
                TIME.Wait( 0.01 ); //stable wait, but could be optimized
                
                // ramp the voltage up manually to prevent early cutoff due to spikes
                if(1.0 < CutOffStart)
                {
                    for(double temp_voltage = 1.0; temp_voltage < CutOffStart; temp_voltage += 1.0)
                    {
                        vForceCalculated = ( 2.5 + (temp_voltage + 1.0) ) * (0x10000 / 22.5 );
                        VI_DIAGS().RegWrite( mypins, AD5560_FIN_DAC_X1, 0xFFFF0000 | vForceCalculated );
                        TIME.Wait( 0.01 ); //stable wait, but could be optimized
                    }
                }
                if(-1.0 > CutOffStart)
                {
                    for(double temp_voltage = -1.0; temp_voltage > CutOffStart; temp_voltage -= 1.0)
                    {
                        vForceCalculated = ( 2.5 + (temp_voltage + 1.0) ) * (0x10000 / 22.5 );
                        VI_DIAGS().RegWrite( mypins, AD5560_FIN_DAC_X1, 0xFFFF0000 | vForceCalculated );
                        TIME.Wait( 0.01 ); //stable wait, but could be optimized
                    }
                }

                // Increase the voltage. If the cut-off voltage is more than 1V away from the max voltage, something is wrong
                for (theForceVoltage = CutOffStart; fabs(theForceVoltage) <= fabs(CutOffEnd); theForceVoltage += voltageStep)
                {
                    // calculate the correct DAC value. We need to add 1V, because the offset was shifted 1V down
                    vForceCalculated = ( 2.5 + (theForceVoltage + 1.0) ) * (0x10000 / 22.5 );

                    VI_DIAGS().RegWrite( mypins, AD5560_FIN_DAC_X1, 0xFFFF0000 | vForceCalculated );

                    TIME.Wait( 0.01 ); //stable wait, but could be optimized
                    
                    // Because not all channels have the alarm at exactly the same level, check the alarms per pin.
                    t1 = VI_DIAGS().RegRead(mypins, PCL_STATUS);
                    for(i = 0; i < mypins.GetNumPins(); i++)
                    {
                        if(0x1 != (t1[i] & 0x1))
                        {   // No alarm on this pin yet, keep tracking the DPS voltage
                            // Because the cut-off voltage is somewhere between this step and the previous one (with 250mV accuracy),
                            // there is no need to do an accurate MV.
                            PclVCutOff[ SITE_1 ][i] = theForceVoltage;
                        }
                    }
                }

                // sample averaging set to 128 no oversampling
                VI_DIAGS().RegWrite(
                    mypins, 
                    DPS_MEASURE_CONFIG, 
                    (0x7 << HAWK::DPS_MEASURE_CONFIG_AVG_COUNT_OFFSET)  |
                    DPS_MEASURE_CONFIG_AVG_COUNT_WE                     );
                
                // Trigger a DPS measurement
                VI_DIAGS().RegWrite(
                                mypins, 
                                HAWK::START_MEASUREMENT, 
                                HAWK::START_MEASUREMENT_DPS     |
                                HAWK::START_MEASUREMENT_DPS_WE  );
                
                VI.ReadMeasureAverage ( mypins , PclEndIDps, 0 );
                
                testId = testIdDefault;

                std::string spn = ((0 == posneg) ? "Positive " : "Negative " );
                cmd << spn << "clamped DPS MI measure DPS Current which flows into the PCL " << "Range " << (*it).CURRENT << " A";
                /* log multiPins results */
                dlogPassed &= logMultiPinsResult(
                        mypins,
                        testId,
                        PclEndIDps,
                        0.0,                          // This is what we programmed
                        ilimit,                          // The actual accuracy is not so important
                        DLOG::DLOG_SCALE_AUTO,
                        DLOG::DLOG_UNIT_AMP,
                        cmd );
                
                VI.ClearMeasurements( mypins );

                VI.SetSamplesAverageCount(mypins, 128 );
                VI.StartMeasure(mypins, VI_MEASURE_I, VI_MEASURE_SAMPLES);
                VI.ReadMeasureAverage( mypins, PclEndIPcl, 0.0 );
                
                ++testId;
                cmd << spn << "clamped PCL MI measure PCL current " << "Range " << (*it).CURRENT << " A";
                dlogPassed &= logMultiPinsResult(
                        mypins,
                        testId,
                        PclEndIPcl,
                        0.0,                          // This is what we programmed
                        ilimit,                          // The actual accuracy is not so important
                        DLOG::DLOG_SCALE_AUTO,
                        DLOG::DLOG_UNIT_AMP,
                        cmd );
                
                VI.ClearMeasurements( mypins );

                ++testId;
                cmd << spn << "PCL cut-off voltage " << "Range " << (*it).CURRENT << " A";
                dlogPassed &= logMultiPinsResult(
                        mypins,
                        testId,
                        PclVCutOff,
                        expectedCutOff,
                        vlimit,
                        DLOG::DLOG_SCALE_AUTO,
                        DLOG::DLOG_UNIT_VOLT,
                        cmd );

                // Restore the old offset and write to the AD5560 registers
                for (PinIter = mypins.Begin(), i = 0; !PinIter.End(); ++PinIter, ++i)
                {
                    VI_DIAGS().RegWrite(*PinIter, AD5560_FIN_DAC_C, FinDacCValue[SITE_1][i] | 0xFFFF0000);
                }

                // Program DPS to 0V before connecting the PCL
                vForceCalculated = ( 2.5 + 0.0 ) * (0x10000 / 22.5 );
                VI_DIAGS().RegWrite( mypins, AD5560_FIN_DAC_X1, 0xFFFF0000 | vForceCalculated );
                TIME.Wait( 0.01 ); //stable wait, but could be optimized

                // Clear PCL alarms
                VI_DIAGS().RegWrite(
                    mypins, 
                    HAWK::PCL_STATUS, 
                    HAWK::PCL_STATUS_ALM        |
                    HAWK::PCL_STATUS_PCL_OVLD   |
                    HAWK::PCL_STATUS_ALM_WE     |
                    HAWK::PCL_STATUS_PCL_OVLD_WE  );

                testIdDefault += 10;
            }
        }  /*  for (TheForceVoltage = (*it) */
        
        // for this test also the CON_LS_GND should be connected
        SetBoardRelay( mypins, (VIS72::VI::VIS72_BOARD_RELAYS) ( boardRelays ), true );
        TIME.Wait( RELAY_CLOSE_TIME ); //Close time of the relais

        VI.Gate(mypins, VI_GATE_OFF_HIZ);

        // Disconnect the pins before any setting can be made
        VI.Disconnect(mypins);
    }  /* while ( DCVSelectNextPins(mypins) ) */

    return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}
