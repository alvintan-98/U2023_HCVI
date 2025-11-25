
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
/// \file     vis72_vi_PCL_Open_Voltage_vrf.cpp
/// \brief
///
///
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include "vis72_vi_PCL_Open_Voltage_vrf.h"
//#include "diagSupportLib.h"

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
LTXC::DCVAPI::DiagStatus vis72_vi_PCL_Open_Voltage_vrf::RunTask()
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
    
    DLOG::DLogTestTitle("PCL Open Voltage Vrf", XMLPARAM_tnStart, XMLPARAM_tnEnd );
  
    DCVSelectMode( SELECT_PARALLEL );
    DCVSelectFirstPins( mypins );

    if( false == retrieveXmlParams )
    {
        DLOG::DLogFailMessage( (*mypins.Begin()).GetSlotNumber()[ SITE_1 ], 0, 0, "Error while retrieving parameters from XML", "");
        return DCVAPI::DIAGSTATUS_FAIL;
    }

    std::vector<VIS72_FI_RANGES> FIRange;
    getPCLRangesandAveraging( FIRange );

    /* declare and ( initialize ) variables for this test */
    UTL::PinML oldpins = UTL_VOID;
    VIS72_DCVMETER dmmUsedDuringCalibration = DCVMETER_3458A;
    int testIdStepSize = 0;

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

    /* Because of power limitations we cannot test more than 9 PCL channels in parallel. If we select per PVM, we never select more than 9 PCLs*/
    DCVSelectMode( SELECT_PER_PVM );

    while( DCVSelectNextPins( mypins ))
    {
        int testIdDefault = calculateDefaultTestIdOffset( dmmUsedDuringCalibration, XMLPARAM_diagType );

        int testIdPCL = 0;
        int testIdDPS = 0;

        for( std::vector<VIS72_FI_RANGES>::iterator it = FIRange.begin(); it != FIRange.end(); ++it, testIdDefault += 20000 )
        {
                       
            VI.Gate(mypins, VI_GATE_OFF_HIZ);
            /* Disconnect the pins before any setting can be made */
            VI.Disconnect(mypins);

            /* for this test also the CON_LS_GND should be connected */
            int boardRelays = ( VIS72::VI::REL_CON_LS_GND  );
            SetBoardRelay( mypins, (VIS72::VI::VIS72_BOARD_RELAYS) ( boardRelays ), true );
            TIME.Wait( RELAY_CLOSE_TIME ); //close time of the board-relays
            
            /* calculate the midRange */
            double pclCurrent = (*it).CURRENT / 2;

            VI.ForceI( mypins, pclCurrent, (*it).CURRENT );

            TIME.Wait( 0.01 ); //stable wait, but could be optimized

            // Set the DPS MI Gain setting (0x2)
            // Disable FIND_GND bit
            VI_DIAGS().RegWrite(
                    mypins, 
                    HAWK::AD5560_SYS_CTRL, 
                    (0x2 << HAWK::AD5560_SYS_CTRL_GAIN_OFFSET)  | 
                    HAWK::AD5560_SYS_CTRL_GAIN_WE_OFFSET        |
                    HAWK::AD5560_SYS_CTRL_FINGND_WE             );
            
            // Inhibit AD5560 and set range
            VI_DIAGS().RegWrite(
                    mypins, 
                    AD5560_DPS_REG1, 
                    VIS72::VI::AD5560::AD5560_DPS_REG1_CMP_I | 
                    AD5560_DPS_REG1_CMP_WE );
            VI_DIAGS().RegWrite(
                    mypins, 
                    HAWK::AD5560_DPS_REG1, 
                    HAWK::AD5560_DPS_REG1_SW_INH            |   // Gate On
                    (0x4 << HAWK::AD5560_DPS_REG1_I_OFFSET) |   // IR 25mA
                    (0x9 << HAWK::AD5560_DPS_REG1_ME_OFFSET)|   // MI Mode, Enable MeasOut
                    HAWK::AD5560_DPS_REG1_SW_INH_WE         |   
                    HAWK::AD5560_DPS_REG1_I_WE              |
                    HAWK::AD5560_DPS_REG1_ME_WE             );

            // Enable AD5560 internal 10k resistor
            VI_DIAGS().RegWrite(
                    mypins, 
                    AD5560_DPS_REG2, 
                    AD5560_DPS_REG2_INT10K      |
                    AD5560_DPS_REG2_INT10K_WE   );
            
            TIME.Wait( 0.01 ); //stable wait, but could be optimized

            VI.Connect( mypins, VI_TO_DUT, VI_MODE_LOCAL );
            TIME.Wait( 0.01 ); //stable wait, but could be optimized

            VI.Gate( mypins, VI_GATE_ON );
           
            // Inhibit AD5560 and set range
            VI_DIAGS().RegWrite(
                    mypins, 
                    HAWK::AD5560_DPS_REG1, 
                    (0x4 << HAWK::AD5560_DPS_REG1_I_OFFSET) |   // IR 25mA
                    (0x9 << HAWK::AD5560_DPS_REG1_ME_OFFSET)|   // MI Mode, Enable MeasOut
                    HAWK::AD5560_DPS_REG1_SW_INH_WE         |   
                    HAWK::AD5560_DPS_REG1_I_WE              |
                    HAWK::AD5560_DPS_REG1_ME_WE             );
            
            // allow some time for voltage to recover
            TIME.Wait( 0.05 ); //stable wait, but could be optimized

            double mvExpect = 0.125;
            double miExpect = 0.000;    // no load, so no current

            //TODO check if the expected voltages are correct
            /* check in which range we are */
            if( (*it).CURRENT  <  0  )
            {
                mvExpect = -0.125;
            }
            else
            {
                mvExpect = 0.125;
            }
            
            if (FPGA_STATUS_PCL_ALM == (FPGA_STATUS_PCL_ALM & VI_DIAGS().RegRead(mypins, FPGA_STATUS)))
            {
                std::cout << "PCL alarms" << std::endl;
                
                // Clear alarms
                VI_DIAGS().RegWrite(
                    mypins, 
                    HAWK::PCL_STATUS, 
                    HAWK::PCL_STATUS_ALM        |
                    HAWK::PCL_STATUS_PCL_OVLD   |
                    HAWK::PCL_STATUS_ALM_WE     |
                    HAWK::PCL_STATUS_PCL_OVLD_WE  );
            }
            
            /*
             *       ____  ____  ____    __  ____     __
             *      |  _ \|  _ \/ ___|  |  \/  \ \   / /
             *      | | | | |_) \___ \  | |\/| |\ \ / /
             *      | |_| |  __/ ___) | | |  | | \ V /
             *      |____/|_|   |____/  |_|  |_|  \_/
             *
             * Do PCL open voltage measurement with DPS MV. The open voltage is not very accurate, 
             * because both the reference and the amplifier are built with standard resistors, a 
             * highly accurate voltage cannot be expected. About 1% accuracy would be the limit.
             */
            
            VI.SetAccuracy(
                mypins,
                VI_ACCURACY_LOW);

            VI.SetMeasureVRange( mypins, 20.0 );

            VI.SetSamplesAverageCount(mypins, 128 );

            TIME.Wait( 0.01 ); //stable wait, but could be optimized
            
            VI.StartMeasure(mypins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
             
            TIME.Wait( 0.01 ); //stable wait, but could be optimized

            FloatM1D dpsMVOpen( mypins.GetNumPins() );

            VI.ReadMeasureAverage(mypins, dpsMVOpen, mvExpect );
            
            /* because it is only one run over every range, the last argument is set to 0 */
            testIdDPS = calculateTestIdDps( testIdDefault, /*testIdStepSize*/ 1,  0, false, true );

            //double accuracyLimit = calculateAccuracyLimitDps( );
            double accuracyLimit = 0.080;        // 1% of the 8V range (if we are lucky to get that accurate)
            
            cmd << "DPS MV measure PCL open clamp voltage " << "Range " << (*it).CURRENT << " A" ;
            /* log multiPins results */
            dlogPassed &= logMultiPinsResult(
                    mypins,
                    testIdDPS,
                    dpsMVOpen,
                    mvExpect,
                    ( accuracyLimit ),
                    DLOG::DLOG_SCALE_AUTO,
                    DLOG::DLOG_UNIT_VOLT,
                    cmd );
            
            VI.ClearMeasurements(mypins);

            if (FPGA_STATUS_PCL_ALM == (FPGA_STATUS_PCL_ALM & VI_DIAGS().RegRead(mypins, FPGA_STATUS)))
            {
                std::cout << "PCL alarms" << std::endl;
                
                // Clear alarms
                VI_DIAGS().RegWrite(
                    mypins, 
                    HAWK::PCL_STATUS, 
                    HAWK::PCL_STATUS_ALM        |
                    HAWK::PCL_STATUS_PCL_OVLD   |
                    HAWK::PCL_STATUS_ALM_WE     |
                    HAWK::PCL_STATUS_PCL_OVLD_WE  );
            }

            /*
             ____  ____  ____    __  __ ___
            |  _ \|  _ \/ ___|  |  \/  |_ _|
            | | | | |_) \___ \  | |\/| || |
            | |_| |  __/ ___) | | |  | || |
            |____/|_|   |____/  |_|  |_|___|

            */

            /* sample averaging set to 128 no oversampling */
            VI_DIAGS().RegWrite(
                    mypins, 
                    DPS_MEASURE_CONFIG, 
                    (0x7 << HAWK::DPS_MEASURE_CONFIG_AVG_COUNT_OFFSET)  |
                    DPS_MEASURE_CONFIG_AVG_COUNT_WE                     );

            /* Power up Force Amplifier, MEASOUT gain = 1.0, MI gain to 20 */
            VI_DIAGS().RegWrite(
                    mypins, 
                    HAWK::AD5560_SYS_CTRL, 
                    (0x2 << HAWK::AD5560_SYS_CTRL_GAIN_OFFSET)  | 
                    HAWK::AD5560_SYS_CTRL_GAIN_WE_OFFSET        |
                    HAWK::AD5560_SYS_CTRL_FINGND_WE             );
            
            VI_DIAGS().RegWrite(
                    mypins, 
                    HAWK::AD5560_DPS_REG1, 
                    (0x9 << HAWK::AD5560_DPS_REG1_ME_OFFSET)|   // MI Mode, Enable MeasOut
                    HAWK::AD5560_DPS_REG1_ME_WE             );
            
            // Trigger a DPS measurement
            VI_DIAGS().RegWrite(
                            mypins, 
                            HAWK::START_MEASUREMENT, 
                            HAWK::START_MEASUREMENT_DPS     |
                            HAWK::START_MEASUREMENT_DPS_WE  );

            VI.Wait( mypins );

            FloatM1D DPSMIResultsM1D( mypins.GetNumPins() );

            VI.ReadMeasureAverage ( mypins , DPSMIResultsM1D, 0 );

            double accuracyLimitDPSmeasurement = calculateAccuracyLimitFIPcl( (*it), miExpect, mvExpect, 1 );

            /* because it is only one run over every range, the last argument is set to 0 */
            testIdDPS = calculateTestIdDps( testIdDefault, /*testIdStepSize*/ 1,  0, true, true );

            cmd << "DPS MI measure DPS Current which flows into the PCL " << "Range " << (*it).CURRENT << " A";
            /* log multiPins results */
            dlogPassed &= logMultiPinsResult(
                            mypins,
                            testIdDPS,
                            DPSMIResultsM1D,
                            miExpect, /* calculate the opposite current of what the PCL should see */
                            accuracyLimitDPSmeasurement,
                            DLOG::DLOG_SCALE_AUTO,
                            DLOG::DLOG_UNIT_AMP,
                            cmd );
            
            VI.ClearMeasurements( mypins );

            if (FPGA_STATUS_PCL_ALM == (FPGA_STATUS_PCL_ALM & VI_DIAGS().RegRead(mypins, FPGA_STATUS)))
            {
                std::cout << "PCL alarms" << std::endl;
                
                // Clear alarms
                VI_DIAGS().RegWrite(
                    mypins, 
                    HAWK::PCL_STATUS, 
                    HAWK::PCL_STATUS_ALM        |
                    HAWK::PCL_STATUS_PCL_OVLD   |
                    HAWK::PCL_STATUS_ALM_WE     |
                    HAWK::PCL_STATUS_PCL_OVLD_WE  );
            }

            /*
             ____   ____ _       __  __ ___
            |  _ \ / ___| |     |  \/  |_ _|
            | |_) | |   | |     | |\/| || |
            |  __/| |___| |___  | |  | || |
            |_|    \____|_____| |_|  |_|___|

            */
            // setup PCL
            VI.SetAccuracy(mypins, VI_ACCURACY_LOW);
            VI.SetMeasureIRange(mypins, (*it).CURRENT );
            VI.SetSamplesAverageCount(mypins, 128 );

            FloatM1D measuredCurrentM1D( mypins.GetNumPins() );
            double currentPCL = 0.0;

            VI.StartMeasure(mypins, VI_MEASURE_I, VI_MEASURE_SAMPLES);

            VI.Wait( mypins );

            VI.ReadMeasureAverage( mypins, measuredCurrentM1D, currentPCL );

            double accuracyLimitDPSMI = calculateAccuracyLimitMIPcl( *it, currentPCL, mvExpect, 1 );

            /* because it is only one run over every range, the last argument is set to 0 */
            /*calculate the right testId */
            testIdPCL = calculateTestIdPCL( testIdDefault, /*testIdStepSize*/ 1,  0, true );

            cmd << "PCL MI measure PCL current" << "Range " << (*it).CURRENT << " A" ;
            /* log multiPins results */
            dlogPassed &= logMultiPinsResult(
                        mypins,
                        testIdPCL,
                        measuredCurrentM1D,
                        miExpect,
                        accuracyLimitDPSMI ,
                        DLOG::DLOG_SCALE_AUTO,
                        DLOG::DLOG_UNIT_AMP,
                        cmd );

            VI.ClearMeasurements( mypins );

            SetBoardRelay( mypins, (VIS72::VI::VIS72_BOARD_RELAYS) ( boardRelays ), false );
        }   
        VI.Gate(mypins, VI_GATE_OFF_HIZ);
        /* Disconnect the pins in the selection after measurement */
        VI.Disconnect(mypins);

        /* switch of the DPS driver */
        VI_DIAGS().RegWrite(
                    mypins, 
                    HAWK::AD5560_DPS_REG1, 
                    0x0                                     |   // Gate Off
                    HAWK::AD5560_DPS_REG1_SW_INH_WE         );

    }  /* while ( DCVSelectNextPins(mypins) ) */

    return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}
