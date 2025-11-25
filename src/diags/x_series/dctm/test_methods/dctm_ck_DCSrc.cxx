//-----------------------------------------------------------------------------
//
//  Module : dctm_ck_DCSrc.cxx
//  Purpose: DC Source Tests for dctm_ck
//
//-----------------------------------------------------------------------------

// IMPORT LIBRARIES ************************************************************

#include "system/diag/SYSTEMDiag.h"
#include "dctm_ck.h"  
#include "DcvPmu.h"
#include "DcvSync.h"
#include "DcvMeter.h"
#include "PhxXAdapterUtils.h"
#include "include/ArrayMath.hxx"

extern bool g_sysPhx;

using namespace DCV;
using UTL::SYSTEMDIAG;
using namespace UTL;

// Large Arrays File Scope
static double gs_highMeterArray[65536];
static double gs_lowMeterArray[65536];
static double gs_sourceValRet[65536];                //returns the value of the source during meter read
static double gs_dataArrayLowFreqSrc[256][4][4]; 
static double gs_dataArraySrc[65536][4][4];
static double gs_plotArray[65536][16];



//------------------------------------------------------------------------------
// Method: 			Ranges_DCSourceCoarseDac
// Description:		
// Preconditions:   SetDefault()
//                  Test_ChanNum
//                  Test_SlotNum
//                  UserSelected_Enable_DCSourceCoarseDac
// Inputs:
// Return:
// Notes:
//------------------------------------------------------------------------------
bool dctm_ck::Ranges_DCSourceCoarseDac()
{
    DiagCriteriaFlt dlogF;
    DiagCriteriaFlt dlogI;
    bool rtnBool = true;                             // AND the dlogBool result with this for each parameter 
    bool dlgBool = false;                            // true=pass from dlogF or dlogI between function
//    bool passBool = false;                           // pass/fail test result
    int parameterRangeNum = 1;
    int parameterRangeMax = 4;
//    double offsetV = 0.0;                               // Offset DAC voltage
    double measureOviV;                                 // measured OVI voltage
    double measureOviV1;                                // measured OVI voltage
    double measureOviV2;                                // measured OVI voltage
    EV_String rangeString = "";
    EV_String descriptionString = "";                   // Parameter description used in pDlog->DefineParameter()
    EV_String breakString = "";                         // Break information used in pDlog->BreakWhenSelected()
    double tolerance;                                   // tolerance = OVI_measure_acurracy + 5ppm of FSRV
    //UINT oviChannel;
    UINT pmuChannel;

    // Connections for connecting the OVI to DC Source Differential Outputs
    static unsigned long long dctmSrcTestRelaysOnBoard = 
    DCTM_CONN_RELAY_DSDZ_GND     |
    DCTM_CONN_RELAY_DSHF_DSHS    |
    DCTM_CONN_RELAY_DSLF_DSLS    |
    DCTM_CONN_RELAY_BRD_HPML_GND |
    DCTM_CONN_RELAY_BRD_34401_FH |
    DCTM_CONN_RELAY_BRD_34401_FL;

    static unsigned long long dctmSrcHiRelaysOnBoard = 
    DCTM_CONN_RELAY_BRD_CAL_HPMH |
    DCTM_CONN_RELAY_HPMH_DSHS;

    static unsigned long long dctmSrcLoRelaysOnBoard = 
    DCTM_CONN_RELAY_BRD_CAL_HPMH |
    DCTM_CONN_RELAY_HPMH_DMHD    |
    DCTM_CONN_RELAY_DSLS_DMHD;

    static unsigned long long dctmSrcTestRelaysHclb = 
    DCTM_CONN_RELAY_DSDZ_BDZ     |
    DCTM_CONN_RELAY_DSDZ_GND     |
    DCTM_CONN_RELAY_DSHF_DSHS    |
    DCTM_CONN_RELAY_DSLF_DSLS;

    static unsigned long long dctmSrcHiRelaysHclb = 
    DCTM_CONN_RELAY_DSHS_BHS;

    static unsigned long long dctmSrcLoRelaysHclb = 
    DCTM_CONN_RELAY_DSLS_BLS;

    unsigned long long dctmSrcTestRelays, dctmSrcHiRelays, dctmSrcLoRelays;

    //static double srcRange[4] = { 1.375, 2.75, 5.5, 11.0 };
    //static double srcTarget[4] = { 2.81625, 5.6325, 11.265, 22.53 };

    static double srcRange[4] = { 1.125, 2.375, 4.75, 9.5 };
    static double srcTarget[4] = { 2.44125, 4.8825, 9.765, 19.53 };
    // Setup local variables for the DcvPmu
    const DcvPmu::PmuInfo *pmu_info = g_pmu->get_pmu_info();
    UINT PMU_CHAN1 = pmu_info->first_channel_num;

    pDlog->DefineTest( (char*)"Ranges_DCSourceCoarseDac",  (char*)"912-1123-00F00", Test_SlotNum, Test_ChanNum, (char*)"_CHX", (char*)"_CH");

    if ( IsUserSelectedTest() )
    {
        pDlog->DataLogTestTitle();
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();
		//Connect DVM
		g_dcv_meter->ConnectDVMVoltage(Test_SlotNum);


        // Intialize for the board being tested
        //pOviDriver->BoardInit(OviSlot);
        g_pmu->init(Test_SlotNum);
        //pSbaDriver->BoardInit(SbaSlot);
        pDctmDriver->SetDCDefault( Test_SlotNum, Test_ChanNum );
		pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);

        switch ( ConnectionMode )
        {
            case BACKPLANE_MODE:
            case BACKPLANEHCLB_MODE:
               //oviChannel = OVI_CHAN7;
               pmuChannel = PMU_CHAN1;
               dctmSrcTestRelays = dctmSrcTestRelaysHclb;
               dctmSrcHiRelays = dctmSrcHiRelaysHclb;
               dctmSrcLoRelays = dctmSrcLoRelaysHclb;
               break;
            case ONBOARD_MODE:
            default:
               //oviChannel = OVI_CHAN1;
               pmuChannel = PMU_CHAN1;
               dctmSrcTestRelays = dctmSrcTestRelaysOnBoard;
               dctmSrcHiRelays = dctmSrcHiRelaysOnBoard;
               dctmSrcLoRelays = dctmSrcLoRelaysOnBoard;
               break;
        }

        // Close Test Path relays
		if (g_sysPhx && BACKPLANE_MODE != ConnectionMode && BACKPLANEHCLB_MODE != ConnectionMode) {
			pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, dctmSrcTestRelays & ~(DCTM_CONN_RELAY_BRD_34401_FH | DCTM_CONN_RELAY_BRD_34401_FL));
			PhxXAdapterUtils::controlXAdapterCalRelays(Test_SlotNum,
					true, // force_hi
					false, // sense_hi
					true, // force_low
					false, // sense_low
					false // guard_hi
					);
		} else {
			pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, dctmSrcTestRelays);
		}

        if ( ConnectionMode == BACKPLANEHCLB_MODE )
        {
            pConnections->connect_hclb_DCLoadBus(Test_SlotNum, Test_ChanNum);
            pConnections->connect_hclb_MeasureDZPath(Test_SlotNum, Test_ChanNum);
        }
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Set DC source to coarse DAC and Full Differential Mode
        pDctmDriver->SetDCSrcDiffMode(Test_SlotNum, Test_ChanNum, DCTM_DSRC_DIFF_MODE_FULL);
        pDctmDriver->SetDCSrcOffsetToGround (Test_SlotNum, Test_ChanNum);

        // select coarse/fine DAC data from fpga register B0 or B1
        pDctmDriver->WriteRegister(Test_SlotNum, Test_ChanNum, (unsigned short)0xAB, (unsigned short)0x8000);

        // Sets the stable source output to 0.0 volts
        pDctmDriver->SetDCSrcDAC (Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_COARSE, 0x8000);
        pDctmDriver->SetDCSrcDAC (Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_FINE, 0x8000);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // set dc source common mode offset
        //pDctmDriver->SetDCSrcOffset (Test_SlotNum, Test_ChanNum, 0.0);

        // Connect OVI Ch1 Force and Sense to Cal Bus
        if ( ConnectionMode == ONBOARD_MODE )
            //pOviDriver->SetRelays(OviSlot, oviChannel, OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);
            g_pmu->close_relay_cal_bus(Test_SlotNum, pmuChannel);
        else
        {
            //pOviDriver->Connect(OviSlot, oviChannel, OVI_LOCAL);
            g_pmu->connect_force(Test_SlotNum, pmuChannel);
        }
        //pOviDriver->ConnectLocalGroundSense(OviSlot, OVI_RELAY_CLOSE);
        g_pmu->close_local_ground_sense(Test_SlotNum);
		pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

        // Set pmu test current to 0.0mA with +/-12.0V clamp
        //pOviDriver->SetCurrent(OviSlot, oviChannel, 0.0 mA, 12.0, -12.0, OVI_RANGE_5MA);
        g_pmu->force(Test_SlotNum, pmuChannel, 12.0, 12.0, 0.0e-3, 5.0e-3, DcvPmu::ForceCurrent);
        //pOviDriver->GateOn(OviSlot, oviChannel);
        g_pmu->gate_on(Test_SlotNum, pmuChannel);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // TODO: maybe create an array of range names for dlog purposes
        for ( parameterRangeNum=1; parameterRangeNum<=parameterRangeMax; parameterRangeNum++)
        {
            // Only execute selected ranges
            if ( IsUserSelectedRange( parameterRangeNum )==false ) continue;

            // Sets the stable source range in volts
            pDctmDriver->SetDCSrcRange (Test_SlotNum, Test_ChanNum, srcRange[parameterRangeNum-1]);

            // tolerance = OVI_measure_acurracy + 0.5ppm of FSRV
            tolerance = 2 * (0.008 + 0.0005 * srcTarget[parameterRangeNum-1]) + 0.001 * srcTarget[parameterRangeNum-1];

            // Define Flt Parameter -------------------1----------------------
            //pDlog->DefineParameter( "DS_PDC", parameterRangeNum, srcTargetPos[parameterRangeNum-1], "V", between, srcTargetPos[parameterRangeNum-1] - 0.2, srcTargetPos[parameterRangeNum-1] + 0.2, "Pos,RngV,DC,Src,Diff,Coarse", "TBD");
            pDlog->DefineParameter( "DS_PDC", parameterRangeNum, srcTarget[parameterRangeNum-1], "V", between, srcTarget[parameterRangeNum-1] - tolerance, srcTarget[parameterRangeNum-1] + tolerance, "Pos,RngV,DC,Src,Diff,Coarse", "TBD");

            // Connect OVI Ch1 to DC Source High 
            if ( ( ConnectionMode == BACKPLANE_MODE ) || ( ConnectionMode == BACKPLANEHCLB_MODE ) )
            {
                   //pOviDriver->GateOff(OviSlot, oviChannel);  // off OVI_CHAN8
                   g_pmu->gate_off(Test_SlotNum, pmuChannel);
                   pmuChannel = PMU_CHAN1;
                   //pOviDriver->Connect(OviSlot, oviChannel, OVI_LOCAL);
                   g_pmu->connect_force(Test_SlotNum, pmuChannel);
                   //pOviDriver->ConnectLocalGroundSense(OviSlot, OVI_RELAY_CLOSE);
                   g_pmu->close_local_ground_sense(Test_SlotNum);
					pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
                   // Set pmu test current to 0.0mA with +/-12.0V clamp
                   //pOviDriver->SetCurrent(OviSlot, oviChannel, 0.0 mA, 12.0, -12.0, OVI_RANGE_5MA);
                   g_pmu->force(Test_SlotNum, pmuChannel, 12.0, 12.0, 0.0e-3, 5.0e-3, DcvPmu::ForceCurrent);
                   //pOviDriver->GateOn(OviSlot, oviChannel);
                   g_pmu->gate_on(Test_SlotNum, pmuChannel);
					pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
            }
            pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, dctmSrcHiRelays);
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

            // Set DC source output of coarse DAC
            pDctmDriver->SetDCSrcDAC (Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_COARSE, 0xEEF4);
            pDctmDriver->SetDCSrcDAC (Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_FINE, 0x8000);
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

            // Measure DC Source High Voltage
            //measureOviV1 = pOviDriver->MeasureAverageVoltage(OviSlot, oviChannel, 100);
            g_pmu->set_measure_mode_voltage(Test_SlotNum, pmuChannel, 16.0);
            g_pmu->measure_average(Test_SlotNum, pmuChannel, 100, SAMPLE_PERIOD_MINIMUM, &measureOviV1);

            // select coarse/fine DAC data from signal generator
            //pDctmDriver->WriteRegister(Test_SlotNum, Test_ChanNum, (unsigned short)0xAB, (unsigned short)0xC000);

            // Set DC source output of coarse DAC back to 0.0V
            pDctmDriver->SetDCSrcDAC (Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_COARSE, 0x8000);
            pDctmDriver->SetDCSrcDAC (Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_FINE, 0x8000);
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

            // Disconect OVI Ch1 from DC Source High
            pDctmDriver->DisconnectDC( Test_SlotNum, Test_ChanNum, dctmSrcHiRelays);
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

            // Connect OVI Ch1 to DC Source Low 
            if ( ( ConnectionMode == BACKPLANE_MODE ) || ( ConnectionMode == BACKPLANEHCLB_MODE ) )
            {
                   //pOviDriver->GateOff(OviSlot, oviChannel);  // off OVI_CHAN7
                   g_pmu->gate_off(Test_SlotNum, pmuChannel);
                   //oviChannel = OVI_CHAN8;
                   pmuChannel = PMU_CHAN1;
                   //pOviDriver->Connect(OviSlot, oviChannel, OVI_LOCAL);
                   g_pmu->connect_force(Test_SlotNum, pmuChannel);
                   //pOviDriver->ConnectLocalGroundSense(OviSlot, OVI_RELAY_CLOSE);
                   g_pmu->close_local_ground_sense(Test_SlotNum);
					pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
                   // Set Ovi test current to 0.0mA with +/-12.0V clamp
                   //pOviDriver->SetCurrent(OviSlot, oviChannel, 0.0 mA, 12.0, -12.0, OVI_RANGE_5MA);
                   g_pmu->force(Test_SlotNum, pmuChannel, 12.0, 12.0, 0.0e-3, 5.0e-3, DcvPmu::ForceCurrent);
                   //pOviDriver->GateOn(OviSlot, oviChannel);
                   g_pmu->gate_on(Test_SlotNum, pmuChannel);
					pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
            }
            pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, dctmSrcLoRelays);
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

            // Set DC source output of coarse DAC
            pDctmDriver->SetDCSrcDAC (Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_COARSE, 0xEEF4);
            pDctmDriver->SetDCSrcDAC (Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_FINE, 0x8000);
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

            // Measure DC Source Low Voltage
            //measureOviV2 = pOviDriver->MeasureAverageVoltage(OviSlot, oviChannel, 100);
            g_pmu->set_measure_mode_voltage(Test_SlotNum, pmuChannel, 16.0);
            g_pmu->measure_average(Test_SlotNum, pmuChannel, 100, SAMPLE_PERIOD_MINIMUM, &measureOviV2);

            // Calculate the measured voltage difference
            measureOviV = measureOviV1 - measureOviV2;

            breakString = "";
            breakString.concatSprintf( "Coarse DAC in Full Differential mode set to %fV full scale value.\n", srcTarget[parameterRangeNum-1] );
            breakString.concatSprintf( " OVI measument %f, Test limit %fV +/- 0.1V.\n", measureOviV, srcTarget[parameterRangeNum-1] );
            breakString.concatSprintf( " OVI Ch1, DSHF measument %fV.\n", measureOviV1 );
            breakString.concatSprintf( " OVI Ch1, DSLF measument %fV.\n", measureOviV2 );
            pDlog->BreakWhenSelected( breakString.getSafeString() );

            // Set DC source output of coarse DAC back to 0.0V
            pDctmDriver->SetDCSrcDAC (Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_COARSE, 0x8000);
            pDctmDriver->SetDCSrcDAC (Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_FINE, 0x8000);
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

            // Disconect OVI Ch1 from DC Source Low
            pDctmDriver->DisconnectDC( Test_SlotNum, Test_ChanNum, dctmSrcLoRelays);
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

            // Dlog Parameter
            dlgBool = pDlog->DataLogParameterAndBreakOnFail( measureOviV, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            rtnBool &= dlgBool;

            // Define Flt Parameter -------------------2----------------------
            pDlog->DefineParameter( "DS_ZDC", parameterRangeNum, 0.0, "V", between, -tolerance, tolerance, "Zero,RngV,DC,Src,Diff,Coarse", "TBD");


            // Connect OVI Ch1 to DC Source High 
            if ( ( ConnectionMode == BACKPLANE_MODE ) || ( ConnectionMode == BACKPLANEHCLB_MODE ) )
            {
                   //pOviDriver->GateOff(OviSlot, oviChannel);  // off OVI_CHAN8
                   g_pmu->gate_off(Test_SlotNum, pmuChannel);
                   //oviChannel = OVI_CHAN7;
                   pmuChannel = PMU_CHAN1;
                   //pOviDriver->Connect(OviSlot, oviChannel, OVI_LOCAL);
                   g_pmu->connect_force(Test_SlotNum, pmuChannel);
                   //pOviDriver->ConnectLocalGroundSense(OviSlot, OVI_RELAY_CLOSE);
                   g_pmu->close_local_ground_sense(Test_SlotNum);
					pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
                   // Set Ovi test current to 0.0mA with +/-12.0V clamp
                   //pOviDriver->SetCurrent(OviSlot, oviChannel, 0.0 mA, 12.0, -12.0, OVI_RANGE_5MA);
                   g_pmu->force(Test_SlotNum, pmuChannel, 12.0, 12.0, 0.0e-3, 5.0e-3, DcvPmu::ForceCurrent);
                   //pOviDriver->GateOn(OviSlot, oviChannel);
                   g_pmu->gate_on(Test_SlotNum, pmuChannel);
					pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
            }
            pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, dctmSrcHiRelays);
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

            // Measure DC Source High Voltage
            //measureOviV1 = pOviDriver->MeasureAverageVoltage(OviSlot, oviChannel, 100);
            g_pmu->set_measure_mode_voltage(Test_SlotNum, pmuChannel, 16.0);
            g_pmu->measure_average(Test_SlotNum, pmuChannel, 100, SAMPLE_PERIOD_MINIMUM, &measureOviV1);

            // Disconect OVI Ch1 from DC Source High
            pDctmDriver->DisconnectDC( Test_SlotNum, Test_ChanNum, dctmSrcHiRelays);
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

            // Connect OVI Ch1 to DC Source Low 
            if ( ( ConnectionMode == BACKPLANE_MODE ) || ( ConnectionMode == BACKPLANEHCLB_MODE ) )
            {
                   //pOviDriver->GateOff(OviSlot, oviChannel);  // off OVI_CHAN7
                   g_pmu->gate_off(Test_SlotNum, pmuChannel);
                   //oviChannel = OVI_CHAN8;
                   pmuChannel = PMU_CHAN1;
                   //pOviDriver->Connect(OviSlot, oviChannel, OVI_LOCAL);
                   g_pmu->connect_force(Test_SlotNum, pmuChannel);
                   //pOviDriver->ConnectLocalGroundSense(OviSlot, OVI_RELAY_CLOSE);
                   g_pmu->close_local_ground_sense(Test_SlotNum);
					pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
                   // Set Ovi test current to 0.0mA with +/-12.0V clamp
                   //pOviDriver->SetCurrent(OviSlot, oviChannel, 0.0 mA, 12.0, -12.0, OVI_RANGE_5MA);
                   g_pmu->force(Test_SlotNum, pmuChannel, 12.0, 12.0, 0.0e-3, 5.0e-3, DcvPmu::ForceCurrent);
                   //pOviDriver->GateOn(OviSlot, oviChannel);
                   g_pmu->gate_on(Test_SlotNum, pmuChannel);
					pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
            }
            pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, dctmSrcLoRelays);
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

            // Measure DC Source Low Voltage
            //measureOviV2 = pOviDriver->MeasureAverageVoltage(OviSlot, oviChannel, 100);
            g_pmu->set_measure_mode_voltage(Test_SlotNum, pmuChannel, 16.0);
            g_pmu->measure_average(Test_SlotNum, pmuChannel, 100, SAMPLE_PERIOD_MINIMUM, &measureOviV2);

            // Calculate the measured voltage difference
            measureOviV = measureOviV1 - measureOviV2;

            breakString = "";
            breakString.concatSprintf( "Coarse DAC in Full Differential mode set to 0.0V mid scale value.\n" );
            breakString.concatSprintf( " OVI measument %f, Test limit 0.0V +/- 0.1V.\n", measureOviV);
            breakString.concatSprintf( " OVI Ch1, DSHF measument %fV.\n", measureOviV1 );
            breakString.concatSprintf( " OVI Ch1, DSLF measument %fV.\n", measureOviV2 );
            pDlog->BreakWhenSelected( breakString.getSafeString() );

            // Set DC source output of coarse DAC back to 0.0V
            pDctmDriver->SetDCSrcDAC (Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_COARSE, 0x8000);
            pDctmDriver->SetDCSrcDAC (Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_FINE, 0x8000);
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

            // Disconect OVI Ch1 from DC Source Low
            pDctmDriver->DisconnectDC( Test_SlotNum, Test_ChanNum, dctmSrcLoRelays);
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

            // Dlog Parameter
            dlgBool = pDlog->DataLogParameterAndBreakOnFail( measureOviV, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            rtnBool &= dlgBool;

            // Define Flt Parameter -------------------3----------------------
            pDlog->DefineParameter( "DS_NDC", parameterRangeNum, -srcTarget[parameterRangeNum-1], "V", between, -srcTarget[parameterRangeNum-1] - tolerance, -srcTarget[parameterRangeNum-1] + tolerance, "Neg,RngV,DC,Src,Diff,Coarse", "TBD");

            // Connect OVI Ch1 to DC Source High 
            if ( ( ConnectionMode == BACKPLANE_MODE ) || ( ConnectionMode == BACKPLANEHCLB_MODE ) )
            {
                   //pOviDriver->GateOff(OviSlot, oviChannel);  // off OVI_CHAN8
                   g_pmu->gate_off(Test_SlotNum, pmuChannel);
                   //oviChannel = OVI_CHAN7;
                   pmuChannel = PMU_CHAN1;
                   //pOviDriver->Connect(OviSlot, oviChannel, OVI_LOCAL);
                   g_pmu->connect_force(Test_SlotNum, pmuChannel);
                   //pOviDriver->ConnectLocalGroundSense(OviSlot, OVI_RELAY_CLOSE);
                   g_pmu->close_local_ground_sense(Test_SlotNum);
					pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
                   // Set Ovi test current to 0.0mA with +/-12.0V clamp
                   //pOviDriver->SetCurrent(OviSlot, oviChannel, 0.0 mA, 12.0, -12.0, OVI_RANGE_5MA);
                   g_pmu->force(Test_SlotNum, pmuChannel, 12.0, 12.0, 0.0e-3, 5.0e-3, DcvPmu::ForceCurrent);
                   //pOviDriver->GateOn(OviSlot, oviChannel);
                   g_pmu->gate_on(Test_SlotNum, pmuChannel);
					pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
            }
            pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, dctmSrcHiRelays);
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

            // Set DC source output of coarse DAC
            pDctmDriver->SetDCSrcDAC (Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_COARSE, 0x110B);
            pDctmDriver->SetDCSrcDAC (Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_FINE, 0x8000);
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

            // Measure DC Source High Voltage
            //measureOviV1 = pOviDriver->MeasureAverageVoltage(OviSlot, oviChannel, 100);
            g_pmu->set_measure_mode_voltage(Test_SlotNum, pmuChannel, 16.0);
            g_pmu->measure_average(Test_SlotNum, pmuChannel, 100, SAMPLE_PERIOD_MINIMUM, &measureOviV1);

            // Set DC source output of coarse DAC back to 0.0V
            pDctmDriver->SetDCSrcDAC (Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_COARSE, 0x8000);
            pDctmDriver->SetDCSrcDAC (Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_FINE, 0x8000);
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

            // Disconect OVI Ch1 from DC Source High
            pDctmDriver->DisconnectDC( Test_SlotNum, Test_ChanNum, dctmSrcHiRelays);
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

            // Connect OVI Ch1 to DC Source Low 
            if ( ( ConnectionMode == BACKPLANE_MODE ) || ( ConnectionMode == BACKPLANEHCLB_MODE ) )
            {
                   //pOviDriver->GateOff(OviSlot, oviChannel);  // off OVI_CHAN7
                   g_pmu->gate_off(Test_SlotNum, pmuChannel);
                   //oviChannel = OVI_CHAN8;
                   pmuChannel = PMU_CHAN1;
                   //pOviDriver->Connect(OviSlot, oviChannel, OVI_LOCAL);
                   g_pmu->connect_force(Test_SlotNum, pmuChannel);
                   //pOviDriver->ConnectLocalGroundSense(OviSlot, OVI_RELAY_CLOSE);
                   g_pmu->close_local_ground_sense(Test_SlotNum);
					pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
                   // Set Ovi test current to 0.0mA with +/-12.0V clamp
                   //pOviDriver->SetCurrent(OviSlot, oviChannel, 0.0 mA, 12.0, -12.0, OVI_RANGE_5MA);
                   g_pmu->force(Test_SlotNum, pmuChannel, 12.0, 12.0, 0.0e-3, 5.0e-3, DcvPmu::ForceCurrent);
                   //pOviDriver->GateOn(OviSlot, oviChannel);
                   g_pmu->gate_on(Test_SlotNum, pmuChannel);
					pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
            }
            pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, dctmSrcLoRelays);
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

            // Set DC source output of coarse DAC
            pDctmDriver->SetDCSrcDAC (Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_COARSE, 0x110B);
            pDctmDriver->SetDCSrcDAC (Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_FINE, 0x8000);
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

            // Measure DC Source Low Voltage
            //measureOviV2 = pOviDriver->MeasureAverageVoltage(OviSlot, oviChannel, 100);
            g_pmu->set_measure_mode_voltage(Test_SlotNum, pmuChannel, 16.0);
            g_pmu->measure_average(Test_SlotNum, pmuChannel, 100, SAMPLE_PERIOD_MINIMUM, &measureOviV2);

            // Calculate the measured voltage difference
            measureOviV = measureOviV1 - measureOviV2;

            breakString = "";
            breakString.concatSprintf( "Coarse DAC in Full Differential mode set to %fV full scale value.\n", -srcTarget[parameterRangeNum-1] );
            breakString.concatSprintf( " OVI measument %f, Test limit %fV +/- 0.1V.\n", measureOviV, -srcTarget[parameterRangeNum-1] );
            breakString.concatSprintf( " OVI Ch1, DSHF measument %fV.\n", measureOviV1 );
            breakString.concatSprintf( " OVI Ch1, DSLF measument %fV.\n", measureOviV2 );
            pDlog->BreakWhenSelected( breakString.getSafeString() );

            // Set DC source output of coarse DAC back to 0.0V
            pDctmDriver->SetDCSrcDAC (Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_COARSE, 0x8000);
            pDctmDriver->SetDCSrcDAC (Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_FINE, 0x8000);
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

            // Disconect OVI Ch1 from DC Source Low
            pDctmDriver->DisconnectDC( Test_SlotNum, Test_ChanNum, dctmSrcLoRelays);
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

            // Dlog Parameter
            dlgBool = pDlog->DataLogParameterAndBreakOnFail( measureOviV, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            rtnBool &= dlgBool;

            // Check each time through the loop to determine if the user has pressed Reset
            if ( HasUserRequestedReset()==true ) break;
        }// for parameterRangeNum

        pDlog->DataLogTestEnd(rtnBool);

        // Remove the test current
        //pOviDriver->GateOff(OviSlot, oviChannel);
        g_pmu->gate_off(Test_SlotNum, pmuChannel);

        // Return the Board to the Init Condition
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();
        pDctmDriver->SetDCDefault( Test_SlotNum, Test_ChanNum );
        //pOviDriver->BoardInit(OviSlot);
        g_pmu->init(Test_SlotNum);
        //pSbaDriver->BoardInit(SbaSlot);
		pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);
		//Disconnect DVM
		g_dcv_meter->DisconnectDVM(Test_SlotNum);

    } // end if( IsUserSelectedTest() )

    return( rtnBool );
} // dctm_ck::Ranges_DCSourceCoarseDac() */

//------------------------------------------------------------------------------
// Method: 			Ranges_DCSourceFineDac
// Description:		Checks the DC Source fine DAC and trim part of the circuit
// Preconditions:   SetDefault()
//                  Test_ChanNum
//                  Test_SlotNum
//                  UserSelected_Enable_DCSourceFineDac
// Inputs:
// Return:
// Notes:
//------------------------------------------------------------------------------
bool dctm_ck::Ranges_DCSourceFineDac()
{
    DiagCriteriaFlt dlogF;
    DiagCriteriaFlt dlogI;
    bool rtnBool = true;                             // AND the dlogBool result with this for each parameter
    bool dlgBool = false;                            // true=pass from dlogF or dlogI between function
//    bool passBool = false;                           // pass/fail test result
    int parameterRangeNum = 4;
//    int parameterRangeMax = 4;
//    double offsetV = 0.0;                               // Offset DAC voltage
    double measureOviV;                                 // measured OVI voltage
    double measureOviV1;                                // measured OVI voltage
    double measureOviV2;                                // measured OVI voltage
    EV_String rangeString = "";
    EV_String descriptionString = "";                   // Parameter description used in pDlog->DefineParameter()
    EV_String breakString = "";                         // Break information used in pDlog->BreakWhenSelected()
    double tolerance;                                   // tolerance = OVI_measure_acurracy + 5ppm of FSRV
    //UINT oviChannel;
    UINT pmuChannel;

    // Connections for connecting the OVI to DC Source Differential Outputs
    static unsigned long long dctmSrcTestRelaysOnBoard = 
    DCTM_CONN_RELAY_DSDZ_GND     |
    DCTM_CONN_RELAY_DSHF_DSHS    |
    DCTM_CONN_RELAY_DSLF_DSLS    |
    DCTM_CONN_RELAY_BRD_HPML_GND |
    DCTM_CONN_RELAY_BRD_34401_FH |
    DCTM_CONN_RELAY_BRD_34401_FL;

    static unsigned long long dctmSrcHiRelaysOnBoard = 
    DCTM_CONN_RELAY_BRD_CAL_HPMH |
    DCTM_CONN_RELAY_HPMH_DSHS;

    static unsigned long long dctmSrcLoRelaysOnBoard = 
    DCTM_CONN_RELAY_BRD_CAL_HPMH |
    DCTM_CONN_RELAY_HPMH_DMHD    |
    DCTM_CONN_RELAY_DSLS_DMHD;

    static unsigned long long dctmSrcTestRelaysHclb = 
    DCTM_CONN_RELAY_DSDZ_BDZ     |
    DCTM_CONN_RELAY_DSDZ_GND     |
    DCTM_CONN_RELAY_DSHF_DSHS    |
    DCTM_CONN_RELAY_DSLF_DSLS;

    static unsigned long long dctmSrcHiRelaysHclb = 
    DCTM_CONN_RELAY_DSHS_BHS;

    static unsigned long long dctmSrcLoRelaysHclb = 
    DCTM_CONN_RELAY_DSLS_BLS;

    unsigned long long dctmSrcTestRelays, dctmSrcHiRelays, dctmSrcLoRelays;

    static double srcRange = 11.0;
    static double srcFineTarget = 0.09083; // 4.096V * 2.75K/124K

    // tolerance = (OVI_measure_acurracy = +/-0.05% of range +/-0.05% of measured value) +/-0.1% of target
    tolerance = 0.008 + 0.0005 * srcFineTarget + 0.001 * srcFineTarget;

    int posFsvDacCode = 0xFFFF;     // 16 bit DAC code for positive full scale voltage
    int midSvDacCode = 0x8000;      // 16 bit DAC code for mid scale voltage
    int negFsvDacCode  = 0x0000;    // 16 bit DAC code for negative full scale voltage

    // Setup local variables for the DcvPmu
    const DcvPmu::PmuInfo *pmu_info = g_pmu->get_pmu_info();
    UINT PMU_CHAN1 = pmu_info->first_channel_num;

    pDlog->DefineTest( (char*)"Ranges_DCSourceFineDac",  (char*)"912-1123-00F00", Test_SlotNum, Test_ChanNum, (char*)"_CHX", (char*)"_CH");

    if ( IsUserSelectedTest() )
    {
        pDlog->DataLogTestTitle();
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();
		//Connect DVM
		g_dcv_meter->ConnectDVMVoltage(Test_SlotNum);

        // Intialize for the board being tested
        //pOviDriver->BoardInit(OviSlot);
        g_pmu->init(Test_SlotNum);
        //pSbaDriver->BoardInit(SbaSlot);
        pDctmDriver->SetDCDefault( Test_SlotNum, Test_ChanNum );
		pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);

        // Close Test Path relays
        switch ( ConnectionMode )
        {
            case BACKPLANE_MODE:
            case BACKPLANEHCLB_MODE:
               //oviChannel = OVI_CHAN7;
               pmuChannel = PMU_CHAN1;
               dctmSrcTestRelays = dctmSrcTestRelaysHclb;
               dctmSrcHiRelays = dctmSrcHiRelaysHclb;
               dctmSrcLoRelays = dctmSrcLoRelaysHclb;
               break;
            case ONBOARD_MODE:
            default:
               //oviChannel = OVI_CHAN1;
               pmuChannel = PMU_CHAN1;
               dctmSrcTestRelays = dctmSrcTestRelaysOnBoard;
               dctmSrcHiRelays = dctmSrcHiRelaysOnBoard;
               dctmSrcLoRelays = dctmSrcLoRelaysOnBoard;
               break;
        }
		if (g_sysPhx && BACKPLANE_MODE !=  ConnectionMode && BACKPLANEHCLB_MODE !=  ConnectionMode) {
			pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, dctmSrcTestRelays & ~(DCTM_CONN_RELAY_BRD_34401_FH | DCTM_CONN_RELAY_BRD_34401_FL));
			PhxXAdapterUtils::controlXAdapterCalRelays(Test_SlotNum,
					true, // force_hi
					false, // sense_hi
					true, // force_low
					false, // sense_low
					false // guard_hi
					);
		} else {
			pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, dctmSrcTestRelays);
		}

        if ( ConnectionMode == BACKPLANEHCLB_MODE )
        {
            pConnections->connect_hclb_DCLoadBus(Test_SlotNum, Test_ChanNum);
            pConnections->connect_hclb_MeasureDZPath(Test_SlotNum, Test_ChanNum);
        }
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Set DC source to fine DAC and Full Differential Mode
        pDctmDriver->SetDCSrcDiffMode(Test_SlotNum, Test_ChanNum, DCTM_DSRC_DIFF_MODE_FULL);
        pDctmDriver->SetDCSrcOffsetToGround (Test_SlotNum, Test_ChanNum);

        // select coarse/fine DAC data from fpga register B0 or B1
        pDctmDriver->WriteRegister(Test_SlotNum, Test_ChanNum, (unsigned short)0xAB, (unsigned short)0x8000);

        // Sets the stable source output to 0.0 volts
        pDctmDriver->SetDCSrcDAC (Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_COARSE, midSvDacCode);
        pDctmDriver->SetDCSrcDAC (Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_FINE, midSvDacCode);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Connect OVI Ch1 Force and Sense to Cal Bus
        if ( ConnectionMode == ONBOARD_MODE )
            //pOviDriver->SetRelays(OviSlot, oviChannel, OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);
            g_pmu->close_relay_cal_bus(Test_SlotNum, pmuChannel);
        else
        {
            //pOviDriver->Connect(OviSlot, oviChannel, OVI_LOCAL);
            g_pmu->connect_force(Test_SlotNum, pmuChannel);
        }
        //pOviDriver->ConnectLocalGroundSense(OviSlot, OVI_RELAY_CLOSE);
        g_pmu->close_local_ground_sense(Test_SlotNum);
		pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

        // Set Ovi test current to 0.0mA with +/-12.0V clamp
        //pOviDriver->SetCurrent(OviSlot, oviChannel, 0.0 mA, 12.0, -12.0, OVI_RANGE_5MA);
        g_pmu->force(Test_SlotNum, pmuChannel, 12.0, 12.0, 0.0e-3, 5.0e-3, DcvPmu::ForceCurrent);
        //pOviDriver->GateOn(OviSlot, oviChannel);
        g_pmu->gate_on(Test_SlotNum, pmuChannel);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Sets the stable source range in volts
        pDctmDriver->SetDCSrcRange (Test_SlotNum, Test_ChanNum, srcRange);

        // Define Flt Parameter -------------------1----------------------
        pDlog->DefineParameter( "DS_PDF", parameterRangeNum, srcFineTarget, "V", between, srcFineTarget - tolerance, srcFineTarget + tolerance, "Pos,RngV,DC,Src,Diff,Fine", "DSHF, DSLF");

        // Connect OVI Ch1 to DC Source High 
        pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, dctmSrcHiRelays);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Set DC source output of fine DAC
        pDctmDriver->SetDCSrcDAC (Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_FINE, posFsvDacCode);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Measure DC Source High Voltage
        //measureOviV1 = pOviDriver->MeasureAverageVoltage(OviSlot, oviChannel, 100);
        g_pmu->set_measure_mode_voltage(Test_SlotNum, pmuChannel, 16.0);
        g_pmu->measure_average(Test_SlotNum, pmuChannel, 100, SAMPLE_PERIOD_MINIMUM, &measureOviV1);

        // Set DC source output of fine DAC back to 0.0V
        pDctmDriver->SetDCSrcDAC (Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_FINE, midSvDacCode);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Disconect OVI Ch1 from DC Source High
        pDctmDriver->DisconnectDC( Test_SlotNum, Test_ChanNum, dctmSrcHiRelays);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        if ( ( ConnectionMode == BACKPLANE_MODE ) || ( ConnectionMode == BACKPLANEHCLB_MODE ) )
        {
                   //pOviDriver->GateOff(OviSlot, oviChannel);  // off OVI_CHAN7]
                   g_pmu->gate_off(Test_SlotNum, pmuChannel);
                   //oviChannel = OVI_CHAN8;
                   pmuChannel = PMU_CHAN1;
                   //pOviDriver->Connect(OviSlot, oviChannel, OVI_LOCAL);
                   g_pmu->connect_force(Test_SlotNum, pmuChannel);
                   //pOviDriver->ConnectLocalGroundSense(OviSlot, OVI_RELAY_CLOSE);
                   g_pmu->close_local_ground_sense(Test_SlotNum);
					pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
                   // Set Ovi test current to 0.0mA with +/-12.0V clamp
                   //pOviDriver->SetCurrent(OviSlot, oviChannel, 0.0 mA, 12.0, -12.0, OVI_RANGE_5MA);
                   g_pmu->force(Test_SlotNum, pmuChannel, 12.0, 12.0, 0.0e-3, 5.0e-3, DcvPmu::ForceCurrent);
                   //pOviDriver->GateOn(OviSlot, oviChannel);
                   g_pmu->gate_on(Test_SlotNum, pmuChannel);
					pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
        }

        // Connect OVI Ch1 to DC Source Low 
        pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, dctmSrcLoRelays);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Set DC source output of fine DAC
        pDctmDriver->SetDCSrcDAC (Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_FINE, posFsvDacCode);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Measure DC Source Low Voltage
        //measureOviV2 = pOviDriver->MeasureAverageVoltage(OviSlot, oviChannel, 100);
        g_pmu->set_measure_mode_voltage(Test_SlotNum, pmuChannel, 16.0);
        g_pmu->measure_average(Test_SlotNum, pmuChannel, 100, SAMPLE_PERIOD_MINIMUM, &measureOviV2);

        // Calculate the measured voltage difference
        measureOviV = measureOviV1 - measureOviV2;

        // Dlog Parameter
        dlgBool = pDlog->DataLogParameterAndBreakOnFail( measureOviV, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
        rtnBool &= dlgBool;

        breakString = ""; 
        breakString.concatSprintf( "Fine DAC in Full Differential mode set to %fV full scale value.\n", srcFineTarget );
        breakString.concatSprintf( " OVI measument %f, Test limit %fV +/- %fV.\n", measureOviV, srcFineTarget, tolerance );
        breakString.concatSprintf( " OVI Ch1, DSHF measument %fV.\n", measureOviV1 );
        breakString.concatSprintf( " OVI Ch1, DSLF measument %fV.\n", measureOviV2 );
        pDlog->BreakWhenSelected( breakString.getSafeString() );

        // Set DC source output of fine DAC back to 0.0V
        pDctmDriver->SetDCSrcDAC (Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_FINE, midSvDacCode);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Disconect OVI Ch1 from DC Source Low
        pDctmDriver->DisconnectDC( Test_SlotNum, Test_ChanNum, dctmSrcLoRelays);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Define Flt Parameter -------------------2----------------------
        pDlog->DefineParameter( "DS_ZDF", parameterRangeNum, 0.0, "V", between, -tolerance, tolerance, "Zero,RngV,DC,Src,Diff,Fine", "DSHF, DSLF");

        if ( (ConnectionMode == BACKPLANE_MODE ) || ( ConnectionMode == BACKPLANEHCLB_MODE ) )
        {
                   //pOviDriver->GateOff(OviSlot, oviChannel);  // off OVI_CHAN8
                   g_pmu->gate_off(Test_SlotNum, pmuChannel);
                   //oviChannel = OVI_CHAN7;
                   pmuChannel = PMU_CHAN1;
                   //pOviDriver->Connect(OviSlot, oviChannel, OVI_LOCAL);
                   g_pmu->connect_force(Test_SlotNum, pmuChannel);
                   //pOviDriver->ConnectLocalGroundSense(OviSlot, OVI_RELAY_CLOSE);
                   g_pmu->close_local_ground_sense(Test_SlotNum);
					pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
                   // Set Ovi test current to 0.0mA with +/-12.0V clamp
                   //pOviDriver->SetCurrent(OviSlot, oviChannel, 0.0 mA, 12.0, -12.0, OVI_RANGE_5MA);
                   g_pmu->force(Test_SlotNum, pmuChannel, 12.0, 12.0, 0.0e-3, 5.0e-3, DcvPmu::ForceCurrent);
                   //pOviDriver->GateOn(OviSlot, oviChannel);
                   g_pmu->gate_on(Test_SlotNum, pmuChannel);
					pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
        }

        // Connect OVI Ch1 to DC Source High 
        pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, dctmSrcHiRelays);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Measure DC Source High Voltage
        //measureOviV1 = pOviDriver->MeasureAverageVoltage(OviSlot, oviChannel, 100);
        g_pmu->set_measure_mode_voltage(Test_SlotNum, pmuChannel, 16.0);
        g_pmu->measure_average(Test_SlotNum, pmuChannel, 100, SAMPLE_PERIOD_MINIMUM, &measureOviV1);

        // Disconect OVI Ch1 from DC Source High
        pDctmDriver->DisconnectDC( Test_SlotNum, Test_ChanNum, dctmSrcHiRelays);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Connect OVI Ch1 to DC Source Low 
        if ( ( ConnectionMode == BACKPLANE_MODE ) || ( ConnectionMode == BACKPLANEHCLB_MODE ) )
        {
                   //pOviDriver->GateOff(OviSlot, oviChannel);  // off OVI_CHAN7
                   g_pmu->gate_off(Test_SlotNum, pmuChannel);
                   //oviChannel = OVI_CHAN8;
                   pmuChannel = PMU_CHAN1;
                   //pOviDriver->Connect(OviSlot, oviChannel, OVI_LOCAL);
                   g_pmu->connect_force(Test_SlotNum, pmuChannel);
                   //pOviDriver->ConnectLocalGroundSense(OviSlot, OVI_RELAY_CLOSE);
                   g_pmu->close_local_ground_sense(Test_SlotNum);
					pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
                   // Set Ovi test current to 0.0mA with +/-12.0V clamp
                   //pOviDriver->SetCurrent(OviSlot, oviChannel, 0.0 mA, 12.0, -12.0, OVI_RANGE_5MA);
                   g_pmu->force(Test_SlotNum, pmuChannel, 12.0, 12.0, 0.0e-3, 5.0e-3, DcvPmu::ForceCurrent);
                   //pOviDriver->GateOn(OviSlot, oviChannel);
                   g_pmu->gate_on(Test_SlotNum, pmuChannel);
					pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
        }
        pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, dctmSrcLoRelays);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Measure DC Source Low Voltage
        //measureOviV2 = pOviDriver->MeasureAverageVoltage(OviSlot, oviChannel, 100);
        g_pmu->set_measure_mode_voltage(Test_SlotNum, pmuChannel, 16.0);
        g_pmu->measure_average(Test_SlotNum, pmuChannel, 100, SAMPLE_PERIOD_MINIMUM, &measureOviV2);

        // Calculate the measured voltage difference
        measureOviV = measureOviV1 - measureOviV2;

        // Dlog Parameter
        dlgBool = pDlog->DataLogParameterAndBreakOnFail( measureOviV, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
        rtnBool &= dlgBool;

        breakString = "";
        breakString.concatSprintf( "Fine DAC in Full Differential mode set to 0.0V mid scale value.\n" );
        breakString.concatSprintf( " OVI measument %f, Test limit 0.0V +/- %fV.\n", measureOviV, tolerance);
        breakString.concatSprintf( " OVI Ch1, DSHF measument %fV.\n", measureOviV1 );
        breakString.concatSprintf( " OVI Ch1, DSLF measument %fV.\n", measureOviV2 );
        pDlog->BreakWhenSelected( breakString.getSafeString() );

        // Set DC source output of fine DAC back to 0.0V
        pDctmDriver->SetDCSrcDAC (Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_FINE, midSvDacCode);
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Disconect OVI Ch1 from DC Source Low
        pDctmDriver->DisconnectDC( Test_SlotNum, Test_ChanNum, dctmSrcLoRelays);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Define Flt Parameter -------------------3----------------------
        pDlog->DefineParameter( "DS_NDF", parameterRangeNum, -srcFineTarget, "V", between, -srcFineTarget - tolerance, -srcFineTarget + tolerance, "Neg,RngV,DC,Src,Diff,Fine", "DSHF, DSLF");

        // Connect OVI Ch1 to DC Source High 
        if ( ( ConnectionMode == BACKPLANE_MODE ) || ( ConnectionMode == BACKPLANEHCLB_MODE ) )
        {
                   //pOviDriver->GateOff(OviSlot, oviChannel);  // off OVI_CHAN8
                   g_pmu->gate_off(Test_SlotNum, pmuChannel);
                   //oviChannel = OVI_CHAN7;
                   pmuChannel = PMU_CHAN1;
                   //pOviDriver->Connect(OviSlot, oviChannel, OVI_LOCAL);
                   g_pmu->connect_force(Test_SlotNum, pmuChannel);
                   //pOviDriver->ConnectLocalGroundSense(OviSlot, OVI_RELAY_CLOSE);
                   g_pmu->close_local_ground_sense(Test_SlotNum);
					pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
                   // Set Ovi test current to 0.0mA with +/-12.0V clamp
                   //pOviDriver->SetCurrent(OviSlot, oviChannel, 0.0 mA, 12.0, -12.0, OVI_RANGE_5MA);
                   g_pmu->force(Test_SlotNum, pmuChannel, 12.0, 12.0, 0.0e-3, 5.0e-3, DcvPmu::ForceCurrent);
                   //pOviDriver->GateOn(OviSlot, oviChannel);
                   g_pmu->gate_on(Test_SlotNum, pmuChannel);
					pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
        }
        pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, dctmSrcHiRelays);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Set DC source output of fine DAC
        pDctmDriver->SetDCSrcDAC (Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_FINE, negFsvDacCode);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Measure DC Source High Voltage
        //measureOviV1 = pOviDriver->MeasureAverageVoltage(OviSlot, oviChannel, 100);
        g_pmu->set_measure_mode_voltage(Test_SlotNum, pmuChannel, 16.0);
        g_pmu->measure_average(Test_SlotNum, pmuChannel, 100, SAMPLE_PERIOD_MINIMUM, &measureOviV1);

        // Set DC source output of coarse DAC back to 0.0V
        pDctmDriver->SetDCSrcDAC (Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_FINE, midSvDacCode);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Disconect OVI Ch1 from DC Source High
        pDctmDriver->DisconnectDC( Test_SlotNum, Test_ChanNum, dctmSrcHiRelays);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Connect OVI Ch1 to DC Source Low 
        if ( ( ConnectionMode == BACKPLANE_MODE ) || ( ConnectionMode == BACKPLANEHCLB_MODE ) )
        {
                   //pOviDriver->GateOff(OviSlot, oviChannel);  // off OVI_CHAN7
                   g_pmu->gate_off(Test_SlotNum, pmuChannel);
                   //oviChannel = OVI_CHAN8;
                   pmuChannel = PMU_CHAN1;
                   //pOviDriver->Connect(OviSlot, oviChannel, OVI_LOCAL);
                   g_pmu->connect_force(Test_SlotNum, pmuChannel);
                   //pOviDriver->ConnectLocalGroundSense(OviSlot, OVI_RELAY_CLOSE);
                   g_pmu->close_local_ground_sense(Test_SlotNum);
					pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
                   // Set Ovi test current to 0.0mA with +/-12.0V clamp
                   //pOviDriver->SetCurrent(OviSlot, oviChannel, 0.0 mA, 12.0, -12.0, OVI_RANGE_5MA);
                   g_pmu->force(Test_SlotNum, pmuChannel, 12.0, 12.0, 0.0e-3, 5.0e-3, DcvPmu::ForceCurrent);
                   //pOviDriver->GateOn(OviSlot, oviChannel);
                   g_pmu->gate_on(Test_SlotNum, pmuChannel);
					pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
        }
        pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, dctmSrcLoRelays);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Set DC source output of fine DAC
        pDctmDriver->SetDCSrcDAC (Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_FINE, negFsvDacCode);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Measure DC Source Low Voltage
        //measureOviV2 = pOviDriver->MeasureAverageVoltage(OviSlot, oviChannel, 100);
        g_pmu->set_measure_mode_voltage(Test_SlotNum, pmuChannel, 16.0);
        g_pmu->measure_average(Test_SlotNum, pmuChannel, 100, SAMPLE_PERIOD_MINIMUM, &measureOviV2);

        // Calculate the measured voltage difference
        measureOviV = measureOviV1 - measureOviV2;

        // Dlog Parameter
        dlgBool = pDlog->DataLogParameterAndBreakOnFail( measureOviV, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
        rtnBool &= dlgBool;

        breakString = "";
        breakString.concatSprintf( "Fine DAC in Full Differential mode set to %fV full scale value.\n", -srcFineTarget );
        breakString.concatSprintf( " OVI measument %f, Test limit %fV +/- %fV.\n", measureOviV, -srcFineTarget, tolerance );
        breakString.concatSprintf( " OVI Ch1, DSHF measument %fV.\n", measureOviV1 );
        breakString.concatSprintf( " OVI Ch1, DSLF measument %fV.\n", measureOviV2 );
        pDlog->BreakWhenSelected( breakString.getSafeString() );

        // Set DC source output of fine DAC back to 0.0V
        pDctmDriver->SetDCSrcDAC (Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_FINE, midSvDacCode);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Disconect OVI Ch1 from DC Source Low
        pDctmDriver->DisconnectDC( Test_SlotNum, Test_ChanNum, dctmSrcLoRelays);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        pDlog->DataLogTestEnd(rtnBool);

        // Remove the test current
        //pOviDriver->GateOff(OviSlot, oviChannel);
        g_pmu->gate_off(Test_SlotNum, pmuChannel);

        // Return the Board to the Init Condition
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();
        pDctmDriver->SetDCDefault( Test_SlotNum, Test_ChanNum );
        //pOviDriver->BoardInit(OviSlot);
        g_pmu->init(Test_SlotNum);
        //pSbaDriver->BoardInit(SbaSlot);
		pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);
		//Disconnect DVM
		g_dcv_meter->DisconnectDVM(Test_SlotNum);
    } // end if( IsUserSelectedTest() )

    return( rtnBool );
} // dctm_ck::Ranges_DCSourceFineDac() */

//------------------------------------------------------------------------------
// Method: 			Ranges_DCSourceCommonModeDac
// Description:		
// Preconditions:   SetDefault()
//                  Test_ChanNum
//                  Test_SlotNum
//                  UserSelected_Enable_DCSourceCommonModeDac
// Inputs:
// Return:
// Notes:
//------------------------------------------------------------------------------
bool dctm_ck::Ranges_DCSourceCommonModeDac()
{
    DiagCriteriaFlt dlogF;
    DiagCriteriaFlt dlogI;
    bool rtnBool = true;                             // AND the dlogBool result with this for each parameter
    bool dlgBool = false;                            // true=pass from dlogF or dlogI between function
//    bool passBool = false;                           // pass/fail test result
    int parameterRangeNum = 1;
    double measureOviV;                                 // measured OVI voltage
    double measureOviV2;                                // measured OVI voltage
    double measureOviV1;                                // measured OVI voltage
    EV_String rangeString = "";
    EV_String descriptionString = "";                   // Parameter description used in pDlog->DefineParameter()
    EV_String breakString = "";                         // Break information used in pDlog->BreakWhenSelected()
    //UINT oviChannel, oviChannel1;
    UINT pmuChannel;

    // Connections for connecting the OVI to DC Source Differential Outputs
    unsigned long long commonModeTestRelaysOnBoard =
    DCTM_CONN_RELAY_DSDZ_GND     |
    DCTM_CONN_RELAY_DSHF_DSHS    |
    DCTM_CONN_RELAY_DSLF_DSLS    |
    DCTM_CONN_RELAY_HPMH_DSHS    |
    DCTM_CONN_RELAY_HPML_DSLS    |
    DCTM_CONN_RELAY_BRD_CAL_HPMH |
    DCTM_CONN_RELAY_BRD_CAL_HPML |
    DCTM_CONN_RELAY_BRD_34401_FH |
    DCTM_CONN_RELAY_BRD_34401_FL;

    unsigned long long commonModeTestRelaysHclb =
    DCTM_CONN_RELAY_DSDZ_GND     |
    DCTM_CONN_RELAY_DSHF_DSHS    |
    DCTM_CONN_RELAY_DSLF_DSLS    |
    DCTM_CONN_RELAY_DSHS_BHS     |
    DCTM_CONN_RELAY_DSLS_BLS;

    unsigned long long commonModeTestRelays;

    // Setup local variables for the DcvPmu
    const DcvPmu::PmuInfo *pmu_info = g_pmu->get_pmu_info();
    UINT PMU_CHAN1 = pmu_info->first_channel_num;
    

    pDlog->DefineTest( (char*)"Ranges_DCSourceCommonModeDac",  (char*)"912-1123-00F00", Test_SlotNum, Test_ChanNum, (char*)"_CHX", (char*)"_CH");

    if ( IsUserSelectedTest() )
    {
        pDlog->DataLogTestTitle();

        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();
		//Connect DVM
		g_dcv_meter->ConnectDVMVoltage(Test_SlotNum);

        // Intialize for the board being tested
        //pOviDriver->BoardInit(OviSlot);
        g_pmu->init(Test_SlotNum);
        //pSbaDriver->BoardInit(SbaSlot);
        pDctmDriver->SetDCDefault( Test_SlotNum, Test_ChanNum );
		pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);

        // Close Test Path relays
        switch ( ConnectionMode )
        {
            case BACKPLANE_MODE:
            case BACKPLANEHCLB_MODE:
               //oviChannel = OVI_CHAN7;
               //oviChannel1 = OVI_CHAN8;
               pmuChannel = PMU_CHAN1;
               commonModeTestRelays = commonModeTestRelaysHclb;
               break;
            case ONBOARD_MODE:
            default:
               //oviChannel = OVI_CHAN1;
               //oviChannel1 = OVI_CHAN2;
               pmuChannel = PMU_CHAN1;
               commonModeTestRelays = commonModeTestRelaysOnBoard;
               break;
        }        
		if (g_sysPhx && BACKPLANE_MODE !=  ConnectionMode && BACKPLANEHCLB_MODE !=  ConnectionMode) {
			pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, commonModeTestRelays & ~(DCTM_CONN_RELAY_BRD_34401_FH | DCTM_CONN_RELAY_BRD_34401_FL));
			PhxXAdapterUtils::controlXAdapterCalRelays(Test_SlotNum,
					true, // force_hi
					false, // sense_hi
					true, // force_low
					false, // sense_low
					false // guard_hi
					);
		} else {
			pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, commonModeTestRelays);
		}

        if ( ConnectionMode == BACKPLANEHCLB_MODE )
        {
            pConnections->connect_hclb_DCLoadBus(Test_SlotNum, Test_ChanNum);
            //pConnections->connect_hclb_MeasureDZPath(Test_SlotNum, Test_ChanNum);
        }

        // Set DC source to coarse DAC

        // Set DC source to coarse DAC and Full Differential Mode
        pDctmDriver->SetDCSrcDiffMode(Test_SlotNum, Test_ChanNum, DCTM_DSRC_DIFF_MODE_FULL);

        // set dc source common mode offset
        pDctmDriver->SetDCSrcOffset (Test_SlotNum, Test_ChanNum, 0.0);

        // Set up OVI for differential measurements
        // Connections for connecting the OVI Ch1 force and sense to CAL_FORCE_LO and OVI Ch2 force and sense to CAL_FORCE_HI
        //SsbaAbus1Abus2CalForceLo(SbaSlot,  true);
        //SsbaAbus3Abus4CalForceHi(SbaSlot,  true);

        // Connect to Analog Bus
        if ( ConnectionMode == ONBOARD_MODE )
        {
            if (g_sysPhx){
            
              g_pmu->close_relay_cal_bus(Test_SlotNum, pmuChannel);
              SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_BLF_N", false); //open K27
              SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_GND_N", true); //close K8
            }
            else{
              //pOviDriver->ConnectAnalog(OviSlot, oviChannel, OVI_REMOTE);
              //pOviDriver->ConnectAnalog(OviSlot, oviChannel1, OVI_REMOTE);
              g_pmu->close_relay_analog_bus_hi(Test_SlotNum, pmuChannel, 1); // close all analog bus relays
            }
        }
        else {
            if (g_sysPhx){
            
              g_pmu->close_relay_cal_bus(Test_SlotNum, pmuChannel);
              SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_BLF_N", false); //open K27
              SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_GND_N", true); //close K8
            }
            else{
              //pOviDriver->Connect(OviSlot, oviChannel, OVI_REMOTE);
              //pOviDriver->Connect(OviSlot, oviChannel1, OVI_REMOTE);
              g_pmu->connect_channel(Test_SlotNum, pmuChannel);
            }
        }
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Set Ovi test current to 0.0mA with +/-11.5V clamp
        //pOviDriver->SetCurrent(OviSlot, oviChannel, 0.0 mA, 12.0, -12.0, OVI_RANGE_5MA);
        g_pmu->force(Test_SlotNum, pmuChannel, 12.0, 12.0, 0.0e-3, 5.0e-3, DcvPmu::ForceCurrent);
        //pOviDriver->SetCurrent(OviSlot, oviChannel1, 0.0 mA, 12.0, -12.0, OVI_RANGE_5MA);

        // Define Flt Parameter -------------------1----------------------
        pDlog->DefineParameter( "DS_PO", parameterRangeNum, 9.5, "V", between, 9.4, 9.6, "Pos,RngV,DC,Src,CM Offset", "TBD");

        // Sets the stable source offset in volts
        //pDctmDriver->SetDCSrcDAC (Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_CM_OFFSET, 0x0080);

        // Set DC source output of Offset DAC
        pDctmDriver->SetDCSrcOffset(Test_SlotNum, Test_ChanNum, 9.5 );

		// Connect DSHF to analog bus 
		if (!g_sysPhx) {
			pDctmDriver->ConnectDC(Test_SlotNum, 1, (DCTM_CONN_RELAY_BRD_AB1_HPMH | DCTM_CONN_RELAY_BRD_AB1_AB12 | DCTM_CONN_RELAY_BRD_34401_FH | DCTM_CONN_RELAY_BRD_34401_FL));
		} else {
			///pDctmDriver->ConnectDC(Test_SlotNum, 1, (DCTM_CONN_RELAY_BRD_AB1_HPMH | DCTM_CONN_RELAY_BRD_AB1_AB12));
			pDctmDriver->ConnectDC(Test_SlotNum, 1, DCTM_CONN_RELAY_BRD_AB1_HPMH);
			PhxXAdapterUtils::controlXAdapterCalRelays(Test_SlotNum,
					true, // force_hi
					false, // sense_hi
					true, // force_low
					false, // sense_low
					false // guard_hi
					);
		}
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Apply the test current
        g_pmu->gate_on(Test_SlotNum, pmuChannel);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Measure Voltage
        g_pmu->set_measure_mode_voltage(Test_SlotNum, pmuChannel, 16.0);
        g_pmu->measure_average(Test_SlotNum, pmuChannel, 100, SAMPLE_PERIOD_MINIMUM, &measureOviV1);

        // Remove the test current
        g_pmu->gate_off(Test_SlotNum, pmuChannel);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Disconnect DSHF and connect DSLF to analog bus
        //Keep AB1_HPMH closed to connect to CalBus HF insted of ABus HF in Phoenix systems
        if(!g_sysPhx)
          pDctmDriver->DisconnectDC(Test_SlotNum, 1, DCTM_CONN_RELAY_BRD_AB1_HPMH);
        pDctmDriver->ConnectDC(Test_SlotNum, 1, (DCTM_CONN_RELAY_BRD_AB2_HPML | DCTM_CONN_RELAY_BRD_AB1_AB2));
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Apply the test current
        g_pmu->gate_on(Test_SlotNum, pmuChannel);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Measure Voltage
        g_pmu->measure_average(Test_SlotNum, pmuChannel, 100, SAMPLE_PERIOD_MINIMUM, &measureOviV2);

        // Calculate out results
        measureOviV = (measureOviV2 + measureOviV1)/2;

        // Remove the test current
        g_pmu->gate_off(Test_SlotNum, pmuChannel);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        breakString = "";
        breakString.concatSprintf( "Offset DAC set to %fV full scale value.\n", 11.0 );
        breakString.concatSprintf( " OVI measument %f, Test limit %fV +/- 0.1V.\n", measureOviV, 11.0 );
        breakString.concatSprintf( " OVI Ch2 DSHF measument %f.\n", measureOviV2 );
        breakString.concatSprintf( " OVI Ch1 DSLF measument %f.\n", measureOviV1 );
        pDlog->BreakWhenSelected( breakString.getSafeString() );

        // Dlog Parameter
        dlgBool = pDlog->DataLogParameterAndBreakOnFail( measureOviV, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
        rtnBool &= dlgBool;

        // Define Flt Parameter -------------------2----------------------
        pDlog->DefineParameter( "DS_ZO", parameterRangeNum, 0.0, "V", between, -0.1, 0.1, "Zero,RngV,DC,Src,CM Offset", "TBD");

        // Sets the stable source output in volts
        //pDctmDriver->SetDCSrcDAC (Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_CM_OFFSET, midSvDacCode);

        // Set DC source output of Offset DAC
        pDctmDriver->SetDCSrcOffset(Test_SlotNum, Test_ChanNum, 0.0 );

        // Disconnect DSLF and connect DSHF to analog bus
        pDctmDriver->DisconnectDC(Test_SlotNum, 1, (DCTM_CONN_RELAY_BRD_AB2_HPML | DCTM_CONN_RELAY_BRD_AB1_AB2));
        pDctmDriver->ConnectDC(Test_SlotNum, 1, DCTM_CONN_RELAY_BRD_AB1_HPMH);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Apply the test current
        g_pmu->gate_on(Test_SlotNum, pmuChannel);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Measure Voltage
        g_pmu->measure_average(Test_SlotNum, pmuChannel, 100, SAMPLE_PERIOD_MINIMUM, &measureOviV1);

        // Remove the test current
        g_pmu->gate_off(Test_SlotNum, pmuChannel);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Disconnect DSHF and connect DSLF to analog bus
        //Keep AB1_HPMH closed to connect to CalBus HF insted of ABus HF in Phoenix systems
        if(!g_sysPhx)
          pDctmDriver->DisconnectDC(Test_SlotNum, 1, DCTM_CONN_RELAY_BRD_AB1_HPMH);
        pDctmDriver->ConnectDC(Test_SlotNum, 1, (DCTM_CONN_RELAY_BRD_AB2_HPML | DCTM_CONN_RELAY_BRD_AB1_AB2));
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Apply the test current
        g_pmu->gate_on(Test_SlotNum, pmuChannel);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        //measureOviV2 = pOviDriver->MeasureAverageVoltage(OviSlot, oviChannel1, 100);
        g_pmu->measure_average(Test_SlotNum, pmuChannel, 100, SAMPLE_PERIOD_MINIMUM, &measureOviV2);

        // Remove the test current
        g_pmu->gate_off(Test_SlotNum, pmuChannel);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // calculate out results
        measureOviV = (measureOviV2 + measureOviV1)/2;

        breakString = "";
        breakString.concatSprintf( "Offset DAC set to %fV mid scale value.\n", 0.0 );
        breakString.concatSprintf( " OVI measument %f, Test limit %fV +/- 0.1V.\n", measureOviV, 0.0 );
        breakString.concatSprintf( " OVI Ch2 DSHF measument %f.\n", measureOviV2 );
        breakString.concatSprintf( " OVI Ch1 DSLF measument %f.\n", measureOviV1 );
        pDlog->BreakWhenSelected( breakString.getSafeString() );

        // Dlog Parameter
        dlgBool = pDlog->DataLogParameterAndBreakOnFail( measureOviV, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
        rtnBool &= dlgBool;

        // Define Flt Parameter -------------------3----------------------
        pDlog->DefineParameter( "DS_NO", parameterRangeNum, -9.5, "V", between, -9.6, -9.4, "Neg,RngV,DC,Src,CM Offset", "TBD");

        // Sets the stable source output in volts
        //pDctmDriver->SetDCSrcDAC (Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_CM_OFFSET, 0xFF00);

        // Set DC source output of Offset DAC
        pDctmDriver->SetDCSrcOffset(Test_SlotNum, Test_ChanNum, -9.5 );

        // Disconnect DSLF and connect DSHF to analog bus
        pDctmDriver->DisconnectDC(Test_SlotNum, 1, (DCTM_CONN_RELAY_BRD_AB2_HPML | DCTM_CONN_RELAY_BRD_AB1_AB2));
        pDctmDriver->ConnectDC(Test_SlotNum, 1, DCTM_CONN_RELAY_BRD_AB1_HPMH);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Apply the test current
        g_pmu->gate_on(Test_SlotNum, pmuChannel);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Measure Voltage
        g_pmu->measure_average(Test_SlotNum, pmuChannel, 100, SAMPLE_PERIOD_MINIMUM, &measureOviV1);

        // Remove the test current
        g_pmu->gate_off(Test_SlotNum, pmuChannel);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Disconnect DSHF and connect DSLF to analog bus
        //Keep AB1_HPMH closed to connect to CalBus HF insted of ABus HF in Phoenix systems
        if(!g_sysPhx)
          pDctmDriver->DisconnectDC(Test_SlotNum, 1, DCTM_CONN_RELAY_BRD_AB1_HPMH);
        pDctmDriver->ConnectDC(Test_SlotNum, 1, (DCTM_CONN_RELAY_BRD_AB2_HPML | DCTM_CONN_RELAY_BRD_AB1_AB2));
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Apply the test current
        g_pmu->gate_on(Test_SlotNum, pmuChannel);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        //measureOviV2 = pOviDriver->MeasureAverageVoltage(OviSlot, oviChannel1, 100);
        g_pmu->measure_average(Test_SlotNum, pmuChannel, 100, SAMPLE_PERIOD_MINIMUM, &measureOviV2);

        // Remove the test current
        g_pmu->gate_off(Test_SlotNum, pmuChannel);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Calculate out results
        measureOviV = (measureOviV2 + measureOviV1)/2;

        breakString = "";
        breakString.concatSprintf( "Offset DAC set to %fV mid scale value.\n", -11.0 );
        breakString.concatSprintf( " OVI measument %f, Test limit %fV +/- 0.1V.\n", measureOviV, -11.0 );
        breakString.concatSprintf( " OVI Ch2 DSHF measument %f.\n", measureOviV2 );
        breakString.concatSprintf( " OVI Ch1 DSLF measument %f.\n", measureOviV1 );
        pDlog->BreakWhenSelected( breakString.getSafeString() );

        // Sets the stable source offset back to 0.0 volts
        pDctmDriver->SetDCSrcOffset (Test_SlotNum, Test_ChanNum, 0.0);

        // Dlog Parameter
        dlgBool = pDlog->DataLogParameterAndBreakOnFail( measureOviV, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
        rtnBool &= dlgBool;

        pDlog->DataLogTestEnd(rtnBool);

        // Return the Board to the Init Condition
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();
        pDctmDriver->SetDCDefault( Test_SlotNum, Test_ChanNum );
        //pOviDriver->BoardInit(OviSlot);
        g_pmu->init(Test_SlotNum);
        //pSbaDriver->BoardInit(SbaSlot);
        pDctmDriver->BoardInit( Test_SlotNum );
		pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);
		//Disconnect DVM
		g_dcv_meter->DisconnectDVM(Test_SlotNum);
    } // end if( IsUserSelectedTest() )

    return( rtnBool );
} // dctm_ck::Ranges_DCSourceCommonModeDac() */

//------------------------------------------------------------------------------
// Method: 			Ranges_DCSourcePsuedoDiffOutput
// Description:		
// Preconditions:   SetDefault()
//                  Test_ChanNum
//                  Test_SlotNum
//                  UserSelected_Enable_DCSourcePsuedoDiffOutput
// Inputs:
// Return:
// Notes:
//------------------------------------------------------------------------------
bool dctm_ck::Ranges_DCSourcePsuedoDiffOutput()
{
    DiagCriteriaFlt dlogF;
    DiagCriteriaFlt dlogI;
    bool rtnBool = true;                             // AND the dlogBool result with this for each parameter
    bool dlgBool = false;                            // true=pass from dlogF or dlogI between function
//    bool passBool = false;                           // pass/fail test result
    int parameterRangeNum = 1;
//    int parameterRangeMax = 4;
    double measureOviV;                                 // measured OVI voltage
//    double measureOviV1;                                // measured OVI voltage
//    double measureOviV2;                                // measured OVI voltage
    EV_String rangeString = "";
    EV_String descriptionString = "";                   // Parameter description used in pDlog->DefineParameter()
    EV_String breakString = "";                         // Break information used in pDlog->pDlog->BreakWhenSelected()
    double tolerance;                                   // tolerance = OVI_measure_acurracy + 5ppm of FSRV
    double offsetHiV = 5.0;                             // Common Mode Source Offset voltage
    double offsetLoV = -5.0;                            // Common Mode Source Offset voltage
    double outputHiV = 1.0;                             // Source Output voltage
    double outputLoV = -1.0;                            // Source Output voltage
    //UINT oviChannel;
    UINT pmuChannel;

    // Setup local variables for the DcvPmu
    const DcvPmu::PmuInfo *pmu_info = g_pmu->get_pmu_info();
    UINT PMU_CHAN1 = pmu_info->first_channel_num;

    // Connections for connecting the OVI to DC Source Differential Outputs
    static unsigned long long dctmSrcTestRelaysOnBoard = 
        DCTM_CONN_RELAY_DSDZ_GND     |
        DCTM_CONN_RELAY_DSHF_DSHS    |
        DCTM_CONN_RELAY_DSLF_DSLS    |
        DCTM_CONN_RELAY_HPML_DMLD    |
        DCTM_CONN_RELAY_BRD_34401_FH |
        DCTM_CONN_RELAY_BRD_34401_FL;
        static unsigned long long srcHiMeasureRelaysOnBoard =
        DCTM_CONN_RELAY_BRD_HPML_GND |
        DCTM_CONN_RELAY_BRD_CAL_HPMH |
        DCTM_CONN_RELAY_HPMH_DSHS    ;
        static unsigned long long srcLoMeasureRelaysOnBoard =
        DCTM_CONN_RELAY_BRD_HPML_GND |
        DCTM_CONN_RELAY_BRD_CAL_HPMH |
        DCTM_CONN_RELAY_HPMH_DMHD    |
        DCTM_CONN_RELAY_DSLS_DMHD    ;

    static unsigned long long dctmSrcTestRelaysHclb = 
        DCTM_CONN_RELAY_DSDZ_GND     |
        DCTM_CONN_RELAY_DSHF_DSHS    |
        DCTM_CONN_RELAY_DSLF_DSLS; 

    static unsigned long long srcHiMeasureRelaysHclb = 
        DCTM_CONN_RELAY_DSHS_BHS     |
        DCTM_CONN_RELAY_DSHF_BHF;

    static unsigned long long srcLoMeasureRelaysHclb = 
        DCTM_CONN_RELAY_DSLS_BLS     |
        DCTM_CONN_RELAY_DSLF_BLF;


unsigned long long dctmSrcTestRelays, srcHiMeasureRelays, srcLoMeasureRelays;

//        static double srcRange[4] = { 1.375, 2.75, 5.5, 11.0 };
//        static double srcTarget[4] = { 2.81625, 5.6325, 11.265, 22.53 };
        static double srcPosHiHFTarget = 6.0;
        static double srcPosLoHFTarget = 4.0;
        static double srcNegHiHFTarget = -4.0;
        static double srcNegLoHFTarget = -6.0;
        static double srcPosHiLFTarget = 5.0;
        static double srcPosLoLFTarget = 5.0;
        static double srcNegHiLFTarget = -5.0;
        static double srcNegLoLFTarget = -5.0;

        pDlog->DefineTest( (char*)"Ranges_DCSourcePsuedoDiffOutput",  (char*)"912-1123-00F00", Test_SlotNum, Test_ChanNum, (char*)"_CHX", (char*)"_CH");

        if ( IsUserSelectedTest() )
        {
            pDlog->DataLogTestTitle();

            if ( ConnectionMode == BACKPLANEHCLB_MODE )
                pConnections->disconnect_hclb_AllBus();
			//Connect DVM
			g_dcv_meter->ConnectDVMVoltage(Test_SlotNum);
            // Intialize for the board being tested
            //pOviDriver->BoardInit(OviSlot);
            g_pmu->init(Test_SlotNum);
            //pSbaDriver->BoardInit(SbaSlot);
            pDctmDriver->SetDCDefault( Test_SlotNum, Test_ChanNum );
			pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);

            // Close Test Path relays
            switch ( ConnectionMode )
            {
               case BACKPLANE_MODE:
               case BACKPLANEHCLB_MODE:
                   //oviChannel = OVI_CHAN7;
                   pmuChannel = PMU_CHAN1;
                   dctmSrcTestRelays = dctmSrcTestRelaysHclb;
                   srcHiMeasureRelays = srcHiMeasureRelaysHclb;
                   srcLoMeasureRelays = srcLoMeasureRelaysHclb;
                   break;
               case ONBOARD_MODE:
               default:
                   //oviChannel = OVI_CHAN1;
                   pmuChannel = PMU_CHAN1;
                   dctmSrcTestRelays = dctmSrcTestRelaysOnBoard;
                   srcHiMeasureRelays = srcHiMeasureRelaysOnBoard;
                   srcLoMeasureRelays = srcLoMeasureRelaysOnBoard;
                   break;
            }
			if (g_sysPhx && BACKPLANE_MODE !=  ConnectionMode && BACKPLANEHCLB_MODE !=  ConnectionMode) {
				pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, dctmSrcTestRelays & ~(DCTM_CONN_RELAY_BRD_34401_FH | DCTM_CONN_RELAY_BRD_34401_FL));
				PhxXAdapterUtils::controlXAdapterCalRelays(Test_SlotNum,
						true, // force_hi
						false, // sense_hi
						true, // force_low
						false, // sense_low
						false // guard_hi
						);
			} else {
				pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, dctmSrcTestRelays);
			}
            if ( ConnectionMode == BACKPLANEHCLB_MODE )
            {
                pConnections->connect_hclb_DCLoadBus(Test_SlotNum, Test_ChanNum);
            }
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

            // Set DC source to coarse DAC and Differential Mode
            pDctmDriver->SetDCSrcDiffMode(Test_SlotNum, Test_ChanNum, DCTM_DSRC_DIFF_MODE_PSEUDO);

            // set dc source common mode offset
            pDctmDriver->SetDCSrcOffset (Test_SlotNum, Test_ChanNum, 0.0);

            // Sets the stable source output to 0.0 volts
            pDctmDriver->SetDCSrcOutput(Test_SlotNum, Test_ChanNum, 0.0);
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Connect OVI Ch1 Force and Sense to Cal Bus
        if ( ConnectionMode == ONBOARD_MODE )
            //pOviDriver->SetRelays(OviSlot, oviChannel, OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);
            g_pmu->close_relay_cal_bus(Test_SlotNum, pmuChannel);
        else
        {
            //pOviDriver->Connect(OviSlot, oviChannel, OVI_LOCAL);
            g_pmu->connect_force(Test_SlotNum, pmuChannel);
        }
        //pOviDriver->ConnectLocalGroundSense(OviSlot, OVI_RELAY_CLOSE);
        g_pmu->close_local_ground_sense(Test_SlotNum);
		pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

        // Set Ovi test current to 0.0mA with +/-12.0V clamp
        //pOviDriver->SetCurrent(OviSlot, oviChannel, 0.0 mA, 12.0, -12.0, OVI_RANGE_5MA);
        g_pmu->force(Test_SlotNum, pmuChannel, 12.0, 12.0, 0.0e-3, 5.0e-3, DcvPmu::ForceCurrent);
        //pOviDriver->GateOn(OviSlot, oviChannel);
        g_pmu->gate_on(Test_SlotNum, pmuChannel);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Sets the stable source range in volts
        pDctmDriver->SetDCSrcRange (Test_SlotNum, Test_ChanNum, 11.0);

        // tolerance = OVI_measure_acurracy + 0.5ppm of FSRV
        tolerance = 2 * (0.012 + 0.0005 * fabs(srcPosHiHFTarget + srcNegLoHFTarget) );

        ////////////////////// DC Source HF measurements /////////////////////////

        // Connect OVI Ch1 to DC Source High 
        pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, srcHiMeasureRelays);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // set dc source common mode offset
        pDctmDriver->SetDCSrcOffset (Test_SlotNum, Test_ChanNum, offsetHiV);

        // Sets the stable source output to 0.0 volts
        pDctmDriver->SetDCSrcOutput(Test_SlotNum, Test_ChanNum, outputHiV);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Define Flt Parameter -------------------1----------------------
        pDlog->DefineParameter( "DS_PPHHF", parameterRangeNum, srcPosHiHFTarget, "V", between, srcPosHiHFTarget - tolerance, srcPosHiHFTarget + tolerance, "Pos,RngV,DC,Src,Pseudo,Hi,HF", "TBD");

        // Measure DC Source High Voltage
        //measureOviV = pOviDriver->MeasureAverageVoltage(OviSlot, oviChannel, 100);
        g_pmu->set_measure_mode_voltage(Test_SlotNum, pmuChannel, 16.0);
        g_pmu->measure_average(Test_SlotNum, pmuChannel, 100, SAMPLE_PERIOD_MINIMUM, &measureOviV);

        breakString = "";
        breakString.concatSprintf( "Course DAC in Pseudo Differential mode set to %fV full scale value.\n", outputHiV );
        breakString.concatSprintf( "Offset DAC set to %fV full scale value.\n", offsetHiV );
        breakString.concatSprintf( " OVI measument %f, Test limit %fV +/- %fV.\n", measureOviV, srcPosHiHFTarget, tolerance );
        breakString.concatSprintf( " OVI Ch1, DSHF measument %fV.\n", measureOviV );
        pDlog->BreakWhenSelected( breakString.getSafeString() );

        // Dlog Parameter
        dlgBool = pDlog->DataLogParameterAndBreakOnFail( measureOviV, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
        rtnBool &= dlgBool;

        // Sets the stable source output to 0.0 volts
        pDctmDriver->SetDCSrcOutput(Test_SlotNum, Test_ChanNum, outputLoV);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Define Flt Parameter -------------------2----------------------
        pDlog->DefineParameter( "DS_PPLHF", parameterRangeNum, srcPosLoHFTarget, "V", between, srcPosLoHFTarget - tolerance, srcPosLoHFTarget + tolerance, "Pos,RngV,DC,Src,Pseudo,Lo,HF", "TBD");

        // Measure DC Source High Voltage
        //measureOviV = pOviDriver->MeasureAverageVoltage(OviSlot, oviChannel, 100);
        g_pmu->set_measure_mode_voltage(Test_SlotNum, pmuChannel, 16.0);
        g_pmu->measure_average(Test_SlotNum, pmuChannel, 100, SAMPLE_PERIOD_MINIMUM, &measureOviV);

        breakString = "";
        breakString.concatSprintf( "Course DAC in Pseudo Differential mode set to %fV full scale value.\n", outputLoV );
        breakString.concatSprintf( "Offset DAC set to %fV full scale value.\n", offsetHiV );
        breakString.concatSprintf( " OVI measument %f, Test limit %fV +/- %fV.\n", measureOviV, srcPosLoHFTarget, tolerance );
        breakString.concatSprintf( " OVI Ch1, DSHF measument %fV.\n", measureOviV );
        pDlog->BreakWhenSelected( breakString.getSafeString() );

        // Dlog Parameter
        dlgBool = pDlog->DataLogParameterAndBreakOnFail( measureOviV, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
        rtnBool &= dlgBool;

        // set dc source common mode offset
        pDctmDriver->SetDCSrcOffset (Test_SlotNum, Test_ChanNum, offsetLoV);

        // Sets the stable source output to 0.0 volts
        pDctmDriver->SetDCSrcOutput(Test_SlotNum, Test_ChanNum, outputHiV);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Define Flt Parameter -------------------3----------------------
        pDlog->DefineParameter( "DS_NPHHF", parameterRangeNum, srcNegHiHFTarget, "V", between, srcNegHiHFTarget - tolerance, srcNegHiHFTarget + tolerance, "Neg,RngV,DC,Src,Pseudo,Hi,HF", "TBD");

        // Measure DC Source High Voltage
        //measureOviV = pOviDriver->MeasureAverageVoltage(OviSlot, oviChannel, 100);
        g_pmu->set_measure_mode_voltage(Test_SlotNum, pmuChannel, 16.0);
        g_pmu->measure_average(Test_SlotNum, pmuChannel, 100, SAMPLE_PERIOD_MINIMUM, &measureOviV);

        breakString = "";
        breakString.concatSprintf( "Course DAC in Pseudo Differential mode set to %fV full scale value.\n", outputHiV );
        breakString.concatSprintf( "Offset DAC set to %fV full scale value.\n", offsetLoV );
        breakString.concatSprintf( " OVI measument %f, Test limit %fV +/- %fV.\n", measureOviV, srcNegHiHFTarget, tolerance );
        breakString.concatSprintf( " OVI Ch1, DSHF measument %fV.\n", measureOviV );
        pDlog->BreakWhenSelected( breakString.getSafeString() );

        // Dlog Parameter
        dlgBool = pDlog->DataLogParameterAndBreakOnFail( measureOviV, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
        rtnBool &= dlgBool;

        // Sets the stable source output to 0.0 volts
        pDctmDriver->SetDCSrcOutput(Test_SlotNum, Test_ChanNum, outputLoV);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Define Flt Parameter -------------------4----------------------
        pDlog->DefineParameter( "DS_NPLHF", parameterRangeNum, srcNegLoHFTarget, "V", between, srcNegLoHFTarget - tolerance, srcNegLoHFTarget + tolerance, "Neg,RngV,DC,Src,Pseudo,Lo,HF", "TBD");

        // Measure DC Source High Voltage
        //measureOviV = pOviDriver->MeasureAverageVoltage(OviSlot, oviChannel, 100);
        g_pmu->set_measure_mode_voltage(Test_SlotNum, pmuChannel, 16.0);
        g_pmu->measure_average(Test_SlotNum, pmuChannel, 100, SAMPLE_PERIOD_MINIMUM, &measureOviV);

        breakString = "";
        breakString.concatSprintf( "Course DAC in Pseudo Differential mode set to %fV full scale value.\n", outputLoV );
        breakString.concatSprintf( "Offset DAC set to %fV full scale value.\n", offsetLoV );
        breakString.concatSprintf( " OVI measument %f, Test limit %fV +/- %fV.\n", measureOviV, srcNegLoHFTarget, tolerance );
        breakString.concatSprintf( " OVI Ch1, DSHF measument %fV.\n", measureOviV );
        pDlog->BreakWhenSelected( breakString.getSafeString() );

        // Dlog Parameter
        dlgBool = pDlog->DataLogParameterAndBreakOnFail( measureOviV, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
        rtnBool &= dlgBool;

        // set dc source common mode offset
        pDctmDriver->SetDCSrcOffset (Test_SlotNum, Test_ChanNum, 0.0);

        // Sets the stable source output to 0.0 volts
        pDctmDriver->SetDCSrcOutput(Test_SlotNum, Test_ChanNum, 0.0);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Disconect OVI Ch1 from DC Source High
        pDctmDriver->DisconnectDC( Test_SlotNum, Test_ChanNum, srcHiMeasureRelays);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        ////////////////////// end DC Source HF measurements /////////////////////////

        ////////////////////// DC Source LF measurements /////////////////////////

        // Connect OVI Ch1 to DC Source Low 
        if ( ( ConnectionMode == BACKPLANE_MODE ) || ( ConnectionMode == BACKPLANEHCLB_MODE ) )
        {
            //pOviDriver->GateOff(OviSlot, oviChannel);  // off OVI_CHAN7
            g_pmu->gate_off(Test_SlotNum, pmuChannel);
            //oviChannel = OVI_CHAN8;
            pmuChannel = PMU_CHAN1;
            //pOviDriver->Connect(OviSlot, oviChannel, OVI_LOCAL);
            g_pmu->connect_force(Test_SlotNum, pmuChannel);
            //pOviDriver->ConnectLocalGroundSense(OviSlot, OVI_RELAY_CLOSE);
            g_pmu->close_local_ground_sense(Test_SlotNum);
			pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
            // Set Ovi test current to 0.0mA with +/-12.0V clamp
            //pOviDriver->SetCurrent(OviSlot, oviChannel, 0.0 mA, 12.0, -12.0, OVI_RANGE_5MA);
            g_pmu->force(Test_SlotNum, pmuChannel, 12.0, 12.0, 0.0e-3, 5.0e-3, DcvPmu::ForceCurrent);
            //pOviDriver->GateOn(OviSlot, oviChannel);
            g_pmu->gate_on(Test_SlotNum, pmuChannel);
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
        }
        pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, srcLoMeasureRelays);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // set dc source common mode offset
        pDctmDriver->SetDCSrcOffset (Test_SlotNum, Test_ChanNum, offsetHiV);

        // Sets the stable source output to 0.0 volts
        pDctmDriver->SetDCSrcOutput(Test_SlotNum, Test_ChanNum, outputHiV);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Define Flt Parameter -------------------5----------------------
        pDlog->DefineParameter( "DS_PPHLF", parameterRangeNum, srcPosHiLFTarget, "V", between, srcPosHiLFTarget - tolerance, srcPosHiLFTarget + tolerance, "Pos,RngV,DC,Src,Pseudo,Hi,LF", "TBD");

        // Measure DC Source High Voltage
        //measureOviV = pOviDriver->MeasureAverageVoltage(OviSlot, oviChannel, 100);
        g_pmu->set_measure_mode_voltage(Test_SlotNum, pmuChannel, 16.0);
        g_pmu->measure_average(Test_SlotNum, pmuChannel, 100, SAMPLE_PERIOD_MINIMUM, &measureOviV);

        breakString = "";
        breakString.concatSprintf( "Course DAC in Pseudo Differential mode set to %fV full scale value.\n", outputHiV );
        breakString.concatSprintf( "Offset DAC set to %fV full scale value.\n", offsetHiV );
        breakString.concatSprintf( " OVI measument %f, Test limit %fV +/- %fV.\n", measureOviV, srcPosHiLFTarget, tolerance );
        breakString.concatSprintf( " OVI Ch1, DSLF measument %fV.\n", measureOviV );
        pDlog->BreakWhenSelected( breakString.getSafeString() );

        // Dlog Parameter
        dlgBool = pDlog->DataLogParameterAndBreakOnFail( measureOviV, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
        rtnBool &= dlgBool;

        // Sets the stable source output to 0.0 volts
        pDctmDriver->SetDCSrcOutput(Test_SlotNum, Test_ChanNum, outputLoV);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Define Flt Parameter -------------------6----------------------
        pDlog->DefineParameter( "DS_PPLLF", parameterRangeNum, srcPosLoLFTarget, "V", between, srcPosLoLFTarget - tolerance, srcPosLoLFTarget + tolerance, "Pos,RngV,DC,Src,Pseudo,Lo,LF", "TBD");

        // Measure DC Source High Voltage
        //measureOviV = pOviDriver->MeasureAverageVoltage(OviSlot, oviChannel, 100);
        g_pmu->set_measure_mode_voltage(Test_SlotNum, pmuChannel, 16.0);
        g_pmu->measure_average(Test_SlotNum, pmuChannel, 100, SAMPLE_PERIOD_MINIMUM, &measureOviV);

        breakString = "";
        breakString.concatSprintf( "Course DAC in Pseudo Differential mode set to %fV full scale value.\n", outputLoV );
        breakString.concatSprintf( "Offset DAC set to %fV full scale value.\n", offsetHiV );
        breakString.concatSprintf( " OVI measument %f, Test limit %fV +/- %fV.\n", measureOviV, srcPosLoLFTarget, tolerance );
        breakString.concatSprintf( " OVI Ch1, DSLF measument %fV.\n", measureOviV );
        pDlog->BreakWhenSelected( breakString.getSafeString() );

        // Dlog Parameter
        dlgBool = pDlog->DataLogParameterAndBreakOnFail( measureOviV, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
        rtnBool &= dlgBool;

        // set dc source common mode offset
        pDctmDriver->SetDCSrcOffset (Test_SlotNum, Test_ChanNum, offsetLoV);

        // Sets the stable source output to 0.0 volts
        pDctmDriver->SetDCSrcOutput(Test_SlotNum, Test_ChanNum, outputHiV);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Define Flt Parameter -------------------7----------------------
        pDlog->DefineParameter( "DS_NPHLF", parameterRangeNum, srcNegHiLFTarget, "V", between, srcNegHiLFTarget - tolerance, srcNegHiLFTarget + tolerance, "Neg,RngV,DC,Src,Pseudo,Hi,LF", "TBD");

        // Measure DC Source High Voltage
        //measureOviV = pOviDriver->MeasureAverageVoltage(OviSlot, oviChannel, 100);
        g_pmu->set_measure_mode_voltage(Test_SlotNum, pmuChannel, 16.0);
        g_pmu->measure_average(Test_SlotNum, pmuChannel, 100, SAMPLE_PERIOD_MINIMUM, &measureOviV);

        breakString = "";
        breakString.concatSprintf( "Course DAC in Pseudo Differential mode set to %fV full scale value.\n", outputHiV );
        breakString.concatSprintf( "Offset DAC set to %fV full scale value.\n", offsetLoV );
        breakString.concatSprintf( " OVI measument %f, Test limit %fV +/- %fV.\n", measureOviV, srcNegHiLFTarget, tolerance );
        breakString.concatSprintf( " OVI Ch1, DSLF measument %fV.\n", measureOviV );
        pDlog->BreakWhenSelected( breakString.getSafeString() );

        // Dlog Parameter
        dlgBool = pDlog->DataLogParameterAndBreakOnFail( measureOviV, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
        rtnBool &= dlgBool;

        // Sets the stable source output to 0.0 volts
        pDctmDriver->SetDCSrcOutput(Test_SlotNum, Test_ChanNum, outputLoV);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Define Flt Parameter -------------------8----------------------
        pDlog->DefineParameter( "DS_NPLLF", parameterRangeNum, srcNegLoLFTarget, "V", between, srcNegLoLFTarget - tolerance, srcNegLoLFTarget + tolerance, "Neg,RngV,DC,Src,Pseudo,Lo,LF", "TBD");

        // Measure DC Source High Voltage
        //measureOviV = pOviDriver->MeasureAverageVoltage(OviSlot, oviChannel, 100);
        g_pmu->set_measure_mode_voltage(Test_SlotNum, pmuChannel, 16.0);
        g_pmu->measure_average(Test_SlotNum, pmuChannel, 100, SAMPLE_PERIOD_MINIMUM, &measureOviV);

        breakString = "";
        breakString.concatSprintf( "Course DAC in Pseudo Differential mode set to %fV full scale value.\n", outputLoV );
        breakString.concatSprintf( "Offset DAC set to %fV full scale value.\n", offsetLoV );
        breakString.concatSprintf( " OVI measument %f, Test limit %fV +/- %fV.\n", measureOviV, srcNegLoLFTarget, tolerance );
        breakString.concatSprintf( " OVI Ch1, DSLF measument %fV.\n", measureOviV );
        pDlog->BreakWhenSelected( breakString.getSafeString() );

        // Dlog Parameter
        dlgBool = pDlog->DataLogParameterAndBreakOnFail( measureOviV, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
        rtnBool &= dlgBool;

        // set dc source common mode offset
        pDctmDriver->SetDCSrcOffset (Test_SlotNum, Test_ChanNum, 0.0);

        // Sets the stable source output to 0.0 volts
        pDctmDriver->SetDCSrcOutput(Test_SlotNum, Test_ChanNum, 0.0);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Disconect OVI Ch1 from DC Source High
        pDctmDriver->DisconnectDC( Test_SlotNum, Test_ChanNum, srcLoMeasureRelays);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Disconect Test Path relays
		if (g_sysPhx && BACKPLANE_MODE !=  ConnectionMode && BACKPLANEHCLB_MODE !=  ConnectionMode) {
			pDctmDriver->DisconnectDC( Test_SlotNum, Test_ChanNum, dctmSrcTestRelays & ~(DCTM_CONN_RELAY_BRD_34401_FH | DCTM_CONN_RELAY_BRD_34401_FL));
			PhxXAdapterUtils::controlXAdapterCalRelays(Test_SlotNum,
					false, // force_hi
					false, // sense_hi
					true, // force_low
					false, // sense_low
					false // guard_hi
					);
		} else {
			pDctmDriver->DisconnectDC( Test_SlotNum, Test_ChanNum, dctmSrcTestRelays);
		}

		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        ////////////////////// end DC Source LF measurements /////////////////////////


        pDlog->DataLogTestEnd(rtnBool);

        // Remove the test current
        //pOviDriver->GateOff(OviSlot, oviChannel);
        g_pmu->gate_off(Test_SlotNum, pmuChannel);

        // Return the Board to the Init Condition
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();
        pDctmDriver->SetDCDefault( Test_SlotNum, Test_ChanNum );
        //pOviDriver->BoardInit(OviSlot);
        g_pmu->init(Test_SlotNum);
        //pSbaDriver->BoardInit(SbaSlot);
		pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);
		//Disconnect DVM
		g_dcv_meter->DisconnectDVM(Test_SlotNum);

    } // end if( IsUserSelectedTest() )

    return( rtnBool );
} // dctm_ck::Ranges_DCSourcePsuedoDiffOutput() */

//------------------------------------------------------------------------------
// Method: 			Ranges_DCSourceFullDiffOutput
// Description:		
// Preconditions:   SetDefault()
//                  Test_ChanNum
//                  Test_SlotNum
//                  UserSelected_Enable_DCSourceFullDiffOutput
// Inputs:
// Return:
// Notes:
//------------------------------------------------------------------------------
bool dctm_ck::Ranges_DCSourceFullDiffOutput()
{
    DiagCriteriaFlt dlogF;
    DiagCriteriaFlt dlogI;
    bool rtnBool = true;                             // AND the dlogBool result with this for each parameter
    bool dlgBool = false;                            // true=pass from dlogF or dlogI between function
//    bool passBool = false;                           // pass/fail test result
    int parameterRangeNum = 1;
//    int parameterRangeMax = 4;
    double measureOviV;                                 // measured OVI voltage
//    double measureOviV1;                                // measured OVI voltage
//    double measureOviV2;                                // measured OVI voltage
    EV_String rangeString = "";
    EV_String descriptionString = "";                   // Parameter description used in pDlog->DefineParameter()
    EV_String breakString = "";                         // Break information used in pDlog->pDlog->BreakWhenSelected()
    double tolerance;                                   // tolerance = OVI_measure_acurracy + 5ppm of FSRV
    double offsetHiV = 5.0;                             // Common Mode Source Offset voltage
    double offsetLoV = -5.0;                            // Common Mode Source Offset voltage
    double outputHiV = 1.0;                             // Source Output voltage
    double outputLoV = -1.0;                            // Source Output voltage
    //UINT oviChannel;
    UINT pmuChannel;

    // Setup local variables for the DcvPmu
    const DcvPmu::PmuInfo *pmu_info = g_pmu->get_pmu_info();
    UINT PMU_CHAN1 = pmu_info->first_channel_num;

    // Connections for connecting the OVI to DC Source Differential Outputs
    static unsigned long long dctmSrcTestRelaysOnBoard = 
    DCTM_CONN_RELAY_DSDZ_GND     |
    DCTM_CONN_RELAY_DSHF_DSHS    |
    DCTM_CONN_RELAY_DSLF_DSLS    |
    DCTM_CONN_RELAY_HPML_DMLD    |
    DCTM_CONN_RELAY_BRD_34401_FH |
    DCTM_CONN_RELAY_BRD_34401_FL;

    static unsigned long long srcHiMeasureRelaysOnBoard = 
    DCTM_CONN_RELAY_BRD_CAL_HPMH |
    DCTM_CONN_RELAY_HPMH_DSHS;

    static unsigned long long srcLoMeasureRelaysOnBoard = 
    DCTM_CONN_RELAY_BRD_CAL_HPMH |
    DCTM_CONN_RELAY_HPMH_DMHD    |
    DCTM_CONN_RELAY_DSLS_DMHD;

    static unsigned long long dctmSrcTestRelaysHclb = 
    DCTM_CONN_RELAY_DSDZ_GND     |
    DCTM_CONN_RELAY_DSHF_DSHS    |
    DCTM_CONN_RELAY_DSLF_DSLS;

    static unsigned long long srcHiMeasureRelaysHclb = 
    DCTM_CONN_RELAY_DSHS_BHS     |
    DCTM_CONN_RELAY_DSHF_BHF;

    static unsigned long long srcLoMeasureRelaysHclb = 
    DCTM_CONN_RELAY_DSLS_BLS     |
    DCTM_CONN_RELAY_DSLF_BLF;

    unsigned long long dctmSrcTestRelays, srcHiMeasureRelays, srcLoMeasureRelays;

//    static double srcRange[4] = { 1.375, 2.75, 5.5, 11.0 };
//    static double srcTarget[4] = { 2.81625, 5.6325, 11.265, 22.53 };
    static double srcPosHiHFTarget = 6.0;
    static double srcPosLoHFTarget = 4.0;
    static double srcNegHiHFTarget = -4.0;
    static double srcNegLoHFTarget = -6.0;
    static double srcPosHiLFTarget = 4.0;
    static double srcPosLoLFTarget = 6.0;
    static double srcNegHiLFTarget = -6.0;
    static double srcNegLoLFTarget = -4.0;

    pDlog->DefineTest( (char*)"Ranges_DCSourceFullDiffOutput",  (char*)"912-1123-00F00", Test_SlotNum, Test_ChanNum, (char*)"_CHX", (char*)"_CH");

    if ( IsUserSelectedTest() )
    {
        pDlog->DataLogTestTitle();
 
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();
		//Connect DVM
		g_dcv_meter->ConnectDVMVoltage(Test_SlotNum);
        // Intialize for the board being tested
        //pOviDriver->BoardInit(OviSlot);
        g_pmu->init(Test_SlotNum);
        //pSbaDriver->BoardInit(SbaSlot);
        pDctmDriver->SetDCDefault( Test_SlotNum, Test_ChanNum );
		pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);

        // Close Test Path relays
        switch ( ConnectionMode )
        {
               case BACKPLANE_MODE:
               case BACKPLANEHCLB_MODE:
                   //oviChannel = OVI_CHAN7;
                   pmuChannel = PMU_CHAN1;
                   dctmSrcTestRelays = dctmSrcTestRelaysHclb;
                   srcHiMeasureRelays = srcHiMeasureRelaysHclb;
                   srcLoMeasureRelays = srcLoMeasureRelaysHclb;
                   break;
               case ONBOARD_MODE:
               default:
                   //oviChannel = OVI_CHAN1;
                   pmuChannel = PMU_CHAN1;
                   dctmSrcTestRelays = dctmSrcTestRelaysOnBoard;
                   srcHiMeasureRelays = srcHiMeasureRelaysOnBoard;
                   srcLoMeasureRelays = srcLoMeasureRelaysOnBoard;
                   break;
        }
		if (g_sysPhx && BACKPLANE_MODE !=  ConnectionMode && BACKPLANEHCLB_MODE !=  ConnectionMode) {
			pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, dctmSrcTestRelays & ~(DCTM_CONN_RELAY_BRD_34401_FH | DCTM_CONN_RELAY_BRD_34401_FL));
			PhxXAdapterUtils::controlXAdapterCalRelays(Test_SlotNum,
					true, // force_hi
					false, // sense_hi
					true, // force_low
					false, // sense_low
					false // guard_hi
					);
		} else {
			pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, dctmSrcTestRelays);
		}

        if ( ConnectionMode == BACKPLANEHCLB_MODE )
        {
            pConnections->connect_hclb_DCLoadBus(Test_SlotNum, Test_ChanNum);
        }
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Set DC source to coarse DAC and Differential Mode
        pDctmDriver->SetDCSrcDiffMode(Test_SlotNum, Test_ChanNum, DCTM_DSRC_DIFF_MODE_FULL);

        // set dc source common mode offset
        pDctmDriver->SetDCSrcOffset (Test_SlotNum, Test_ChanNum, 0.0);

        // Sets the stable source output to 0.0 volts
        pDctmDriver->SetDCSrcOutput(Test_SlotNum, Test_ChanNum, 0.0);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Connect OVI Ch1 Force and Sense to Cal Bus
        if ( ConnectionMode == ONBOARD_MODE )
            //pOviDriver->SetRelays(OviSlot, oviChannel, OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);
            g_pmu->close_relay_cal_bus(Test_SlotNum, pmuChannel);
        else
            //pOviDriver->Connect(OviSlot, oviChannel, OVI_LOCAL);
            g_pmu->connect_force(Test_SlotNum, pmuChannel);
        //pOviDriver->ConnectLocalGroundSense(OviSlot, OVI_RELAY_CLOSE);
        g_pmu->close_local_ground_sense(Test_SlotNum);
		pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

        // Set Ovi test current to 0.0mA with +/-12.0V clamp
        //pOviDriver->SetCurrent(OviSlot, oviChannel, 0.0 mA, 12.0, -12.0, OVI_RANGE_5MA);
        g_pmu->force(Test_SlotNum, pmuChannel, 12.0, 12.0, 0.0e-3, 5.0e-3, DcvPmu::ForceCurrent);
        //pOviDriver->GateOn(OviSlot, oviChannel);
        g_pmu->gate_on(Test_SlotNum, pmuChannel);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Sets the stable source range in volts
        pDctmDriver->SetDCSrcRange (Test_SlotNum, Test_ChanNum, 11.0);

        // tolerance = OVI_measure_acurracy + 0.5ppm of FSRV
        tolerance = 2 * (0.012 + 0.0005 * fabs(srcPosHiHFTarget + srcNegLoHFTarget) );

        ////////////////////// DC Source HF measurements /////////////////////////

        // Connect OVI Ch1 to DC Source High 
        pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, srcHiMeasureRelays);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // set dc source common mode offset
        pDctmDriver->SetDCSrcOffset (Test_SlotNum, Test_ChanNum, offsetHiV);

        // Sets the stable source output to 0.0 volts
        pDctmDriver->SetDCSrcOutput(Test_SlotNum, Test_ChanNum, outputHiV);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Define Flt Parameter -------------------1----------------------
        pDlog->DefineParameter( "DS_PDHHF", parameterRangeNum, srcPosHiHFTarget, "V", between, srcPosHiHFTarget - tolerance, srcPosHiHFTarget + tolerance, "Pos,RngV,DC,Src,Diff,Hi,HF", "TBD");

        // Measure DC Source High Voltage
        //measureOviV = pOviDriver->MeasureAverageVoltage(OviSlot, oviChannel, 100);
        g_pmu->set_measure_mode_voltage(Test_SlotNum, pmuChannel, 16.0);
        g_pmu->measure_average(Test_SlotNum, pmuChannel, 100, SAMPLE_PERIOD_MINIMUM, &measureOviV);

        breakString = "";
        breakString.concatSprintf( "Course DAC in Full Differential mode set to %fV full scale value.\n", outputHiV );
        breakString.concatSprintf( "Offset DAC set to %fV full scale value.\n", offsetHiV );
        breakString.concatSprintf( " OVI measument %f, Test limit %fV +/- %fV.\n", measureOviV, srcPosHiHFTarget, tolerance );
        breakString.concatSprintf( " OVI Ch1, DSHF measument %fV.\n", measureOviV );
        pDlog->BreakWhenSelected( breakString.getSafeString() );

        // Dlog Parameter
        dlgBool = pDlog->DataLogParameterAndBreakOnFail( measureOviV, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
        rtnBool &= dlgBool;

        // Sets the stable source output to 0.0 volts
        pDctmDriver->SetDCSrcOutput(Test_SlotNum, Test_ChanNum, outputLoV);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Define Flt Parameter -------------------2----------------------
        pDlog->DefineParameter( "DS_PDLHF", parameterRangeNum, srcPosLoHFTarget, "V", between, srcPosLoHFTarget - tolerance, srcPosLoHFTarget + tolerance, "Pos,RngV,DC,Src,Diff,Lo,HF", "TBD");

        // Measure DC Source High Voltage
        //measureOviV = pOviDriver->MeasureAverageVoltage(OviSlot, oviChannel, 100);
        g_pmu->set_measure_mode_voltage(Test_SlotNum, pmuChannel, 16.0);
        g_pmu->measure_average(Test_SlotNum, pmuChannel, 100, SAMPLE_PERIOD_MINIMUM, &measureOviV);

        breakString = "";
        breakString.concatSprintf( "Course DAC in Full Differential mode set to %fV full scale value.\n", outputLoV );
        breakString.concatSprintf( "Offset DAC set to %fV full scale value.\n", offsetHiV );
        breakString.concatSprintf( " OVI measument %f, Test limit %fV +/- %fV.\n", measureOviV, srcPosLoHFTarget, tolerance );
        breakString.concatSprintf( " OVI Ch1, DSHF measument %fV.\n", measureOviV );
        pDlog->BreakWhenSelected( breakString.getSafeString() );

        // Dlog Parameter
        dlgBool = pDlog->DataLogParameterAndBreakOnFail( measureOviV, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
        rtnBool &= dlgBool;

        // set dc source common mode offset
        pDctmDriver->SetDCSrcOffset (Test_SlotNum, Test_ChanNum, offsetLoV);

        // Sets the stable source output to 0.0 volts
        pDctmDriver->SetDCSrcOutput(Test_SlotNum, Test_ChanNum, outputHiV);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Define Flt Parameter -------------------3----------------------
        pDlog->DefineParameter( "DS_NDHHF", parameterRangeNum, srcNegHiHFTarget, "V", between, srcNegHiHFTarget - tolerance, srcNegHiHFTarget + tolerance, "Neg,RngV,DC,Src,Diff,Hi,HF", "TBD");

        // Measure DC Source High Voltage
        //measureOviV = pOviDriver->MeasureAverageVoltage(OviSlot, oviChannel, 100);
        g_pmu->set_measure_mode_voltage(Test_SlotNum, pmuChannel, 16.0);
        g_pmu->measure_average(Test_SlotNum, pmuChannel, 100, SAMPLE_PERIOD_MINIMUM, &measureOviV);

        breakString = "";
        breakString.concatSprintf( "Course DAC in Full Differential mode set to %fV full scale value.\n", outputHiV );
        breakString.concatSprintf( "Offset DAC set to %fV full scale value.\n", offsetLoV );
        breakString.concatSprintf( " OVI measument %f, Test limit %fV +/- %fV.\n", measureOviV, srcNegHiHFTarget, tolerance );
        breakString.concatSprintf( " OVI Ch1, DSHF measument %fV.\n", measureOviV );
        pDlog->BreakWhenSelected( breakString.getSafeString() );

        // Dlog Parameter
        dlgBool = pDlog->DataLogParameterAndBreakOnFail( measureOviV, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
        rtnBool &= dlgBool;

        // Sets the stable source output to 0.0 volts
        pDctmDriver->SetDCSrcOutput(Test_SlotNum, Test_ChanNum, outputLoV);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Define Flt Parameter -------------------4----------------------
        pDlog->DefineParameter( "DS_NDLHF", parameterRangeNum, srcNegLoHFTarget, "V", between, srcNegLoHFTarget - tolerance, srcNegLoHFTarget + tolerance, "Neg,RngV,DC,Src,Diff,Lo,HF", "TBD");

        // Measure DC Source High Voltage
        //measureOviV = pOviDriver->MeasureAverageVoltage(OviSlot, oviChannel, 100);
        g_pmu->set_measure_mode_voltage(Test_SlotNum, pmuChannel, 16.0);
        g_pmu->measure_average(Test_SlotNum, pmuChannel, 100, SAMPLE_PERIOD_MINIMUM, &measureOviV);

        breakString = "";
        breakString.concatSprintf( "Course DAC in Full Differential mode set to %fV full scale value.\n", outputLoV );
        breakString.concatSprintf( "Offset DAC set to %fV full scale value.\n", offsetLoV );
        breakString.concatSprintf( " OVI measument %f, Test limit %fV +/- %fV.\n", measureOviV, srcNegLoHFTarget, tolerance );
        breakString.concatSprintf( " OVI Ch1, DSHF measument %fV.\n", measureOviV );
        pDlog->BreakWhenSelected( breakString.getSafeString() );

        // Dlog Parameter
        dlgBool = pDlog->DataLogParameterAndBreakOnFail( measureOviV, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
        rtnBool &= dlgBool;

        // set dc source common mode offset
        pDctmDriver->SetDCSrcOffset (Test_SlotNum, Test_ChanNum, 0.0);

        // Sets the stable source output to 0.0 volts
        pDctmDriver->SetDCSrcOutput(Test_SlotNum, Test_ChanNum, 0.0);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Disconect OVI Ch1 from DC Source High
        pDctmDriver->DisconnectDC( Test_SlotNum, Test_ChanNum, srcHiMeasureRelays);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        ////////////////////// end DC Source HF measurements /////////////////////////

        ////////////////////// DC Source LF measurements /////////////////////////

        // Connect OVI Ch1 to DC Source Low 
        
        if ( ( ConnectionMode == BACKPLANE_MODE ) || ( ConnectionMode == BACKPLANEHCLB_MODE ) )
        {
            //pOviDriver->GateOff(OviSlot, oviChannel);  // off OVI_CHAN7
            g_pmu->gate_off(Test_SlotNum, pmuChannel);
            //oviChannel = OVI_CHAN8;
            pmuChannel = PMU_CHAN1;
            //pOviDriver->Connect(OviSlot, oviChannel, OVI_LOCAL);
            g_pmu->connect_force(Test_SlotNum, pmuChannel);
            //pOviDriver->ConnectLocalGroundSense(OviSlot, OVI_RELAY_CLOSE);
            g_pmu->close_local_ground_sense(Test_SlotNum);
			pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
            // Set Ovi test current to 0.0mA with +/-12.0V clamp
            //pOviDriver->SetCurrent(OviSlot, oviChannel, 0.0 mA, 12.0, -12.0, OVI_RANGE_5MA);
            g_pmu->force(Test_SlotNum, pmuChannel, 12.0, 12.0, 0.0e-3, 5.0e-3, DcvPmu::ForceCurrent);
            //pOviDriver->GateOn(OviSlot, oviChannel);
            g_pmu->gate_on(Test_SlotNum, pmuChannel);
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
        }

        pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, srcLoMeasureRelays);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // set dc source common mode offset
        pDctmDriver->SetDCSrcOffset (Test_SlotNum, Test_ChanNum, offsetHiV);

        // Sets the stable source output to 0.0 volts
        pDctmDriver->SetDCSrcOutput(Test_SlotNum, Test_ChanNum, outputHiV);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Define Flt Parameter -------------------5----------------------
        pDlog->DefineParameter( "DS_PDHLF", parameterRangeNum, srcPosHiLFTarget, "V", between, srcPosHiLFTarget - tolerance, srcPosHiLFTarget + tolerance, "Pos,RngV,DC,Src,Diff,Hi,LF", "TBD");

        // Measure DC Source High Voltage
        //measureOviV = pOviDriver->MeasureAverageVoltage(OviSlot, oviChannel, 100);
        g_pmu->set_measure_mode_voltage(Test_SlotNum, pmuChannel, 16.0);
        g_pmu->measure_average(Test_SlotNum, pmuChannel, 100, SAMPLE_PERIOD_MINIMUM, &measureOviV);

        breakString = "";
        breakString.concatSprintf( "Course DAC in Full Differential mode set to %fV full scale value.\n", outputHiV );
        breakString.concatSprintf( "Offset DAC set to %fV full scale value.\n", offsetHiV );
        breakString.concatSprintf( " OVI measument %f, Test limit %fV +/- %fV.\n", measureOviV, srcPosHiLFTarget, tolerance );
        breakString.concatSprintf( " OVI Ch1, DSLF measument %fV.\n", measureOviV );
        pDlog->BreakWhenSelected( breakString.getSafeString() );

        // Dlog Parameter
        dlgBool = pDlog->DataLogParameterAndBreakOnFail( measureOviV, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
        rtnBool &= dlgBool;

        // Sets the stable source output to 0.0 volts
        pDctmDriver->SetDCSrcOutput(Test_SlotNum, Test_ChanNum, outputLoV);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Define Flt Parameter -------------------6----------------------
        pDlog->DefineParameter( "DS_PDLLF", parameterRangeNum, srcPosLoLFTarget, "V", between, srcPosLoLFTarget - tolerance, srcPosLoLFTarget + tolerance, "Pos,RngV,DC,Src,Diff,Lo,LF", "TBD");

        // Measure DC Source High Voltage
        //measureOviV = pOviDriver->MeasureAverageVoltage(OviSlot, oviChannel, 100);
        g_pmu->set_measure_mode_voltage(Test_SlotNum, pmuChannel, 16.0);
        g_pmu->measure_average(Test_SlotNum, pmuChannel, 100, SAMPLE_PERIOD_MINIMUM, &measureOviV);

        breakString = "";
        breakString.concatSprintf( "Course DAC in Full Differential mode set to %fV full scale value.\n", outputLoV );
        breakString.concatSprintf( "Offset DAC set to %fV full scale value.\n", offsetHiV );
        breakString.concatSprintf( " OVI measument %f, Test limit %fV +/- %fV.\n", measureOviV, srcPosLoLFTarget, tolerance );
        breakString.concatSprintf( " OVI Ch1, DSLF measument %fV.\n", measureOviV );
        pDlog->BreakWhenSelected( breakString.getSafeString() );

        // Dlog Parameter
        dlgBool = pDlog->DataLogParameterAndBreakOnFail( measureOviV, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
        rtnBool &= dlgBool;

        // set dc source common mode offset
        pDctmDriver->SetDCSrcOffset (Test_SlotNum, Test_ChanNum, offsetLoV);

        // Sets the stable source output to 0.0 volts
        pDctmDriver->SetDCSrcOutput(Test_SlotNum, Test_ChanNum, outputHiV);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Define Flt Parameter -------------------7----------------------
        pDlog->DefineParameter( "DS_NDHLF", parameterRangeNum, srcNegHiLFTarget, "V", between, srcNegHiLFTarget - tolerance, srcNegHiLFTarget + tolerance, "Neg,RngV,DC,Src,Diff,Hi,LF", "TBD");

        // Measure DC Source High Voltage
        //measureOviV = pOviDriver->MeasureAverageVoltage(OviSlot, oviChannel, 100);
        g_pmu->set_measure_mode_voltage(Test_SlotNum, pmuChannel, 16.0);
        g_pmu->measure_average(Test_SlotNum, pmuChannel, 100, SAMPLE_PERIOD_MINIMUM, &measureOviV);

        breakString = "";
        breakString.concatSprintf( "Course DAC in Full Differential mode set to %fV full scale value.\n", outputHiV );
        breakString.concatSprintf( "Offset DAC set to %fV full scale value.\n", offsetLoV );
        breakString.concatSprintf( " OVI measument %f, Test limit %fV +/- %fV.\n", measureOviV, srcNegHiLFTarget, tolerance );
        breakString.concatSprintf( " OVI Ch1, DSLF measument %fV.\n", measureOviV );
        pDlog->BreakWhenSelected( breakString.getSafeString() );

        // Dlog Parameter
        dlgBool = pDlog->DataLogParameterAndBreakOnFail( measureOviV, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
        rtnBool &= dlgBool;

        // Sets the stable source output to 0.0 volts
        pDctmDriver->SetDCSrcOutput(Test_SlotNum, Test_ChanNum, outputLoV);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Define Flt Parameter -------------------8----------------------
        pDlog->DefineParameter( "DS_NDLLF", parameterRangeNum, srcNegLoLFTarget, "V", between, srcNegLoLFTarget - tolerance, srcNegLoLFTarget + tolerance, "Neg,RngV,DC,Src,Diff,Lo,LF", "TBD");

        // Measure DC Source High Voltage
        //measureOviV = pOviDriver->MeasureAverageVoltage(OviSlot, oviChannel, 100);
        g_pmu->set_measure_mode_voltage(Test_SlotNum, pmuChannel, 16.0);
        g_pmu->measure_average(Test_SlotNum, pmuChannel, 100, SAMPLE_PERIOD_MINIMUM, &measureOviV);

        breakString = "";
        breakString.concatSprintf( "Course DAC in Full Differential mode set to %fV full scale value.\n", outputLoV );
        breakString.concatSprintf( "Offset DAC set to %fV full scale value.\n", offsetLoV );
        breakString.concatSprintf( " OVI measument %f, Test limit %fV +/- %fV.\n", measureOviV, srcNegLoLFTarget, tolerance );
        breakString.concatSprintf( " OVI Ch1, DSLF measument %fV.\n", measureOviV );
        pDlog->BreakWhenSelected( breakString.getSafeString() );

        // Dlog Parameter
        dlgBool = pDlog->DataLogParameterAndBreakOnFail( measureOviV, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
        rtnBool &= dlgBool;

        // set dc source common mode offset
        pDctmDriver->SetDCSrcOffset (Test_SlotNum, Test_ChanNum, 0.0);

        // Sets the stable source output to 0.0 volts
        pDctmDriver->SetDCSrcOutput(Test_SlotNum, Test_ChanNum, 0.0);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Disconect OVI Ch1 from DC Source High
        pDctmDriver->DisconnectDC( Test_SlotNum, Test_ChanNum, srcLoMeasureRelays);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Disconect Test Path relays
		if (g_sysPhx && BACKPLANE_MODE !=  ConnectionMode && BACKPLANEHCLB_MODE !=  ConnectionMode) {
			pDctmDriver->DisconnectDC( Test_SlotNum, Test_ChanNum, dctmSrcTestRelays & ~(DCTM_CONN_RELAY_BRD_34401_FH | DCTM_CONN_RELAY_BRD_34401_FL));
			PhxXAdapterUtils::controlXAdapterCalRelays(Test_SlotNum,
					false, // force_hi
					false, // sense_hi
					false, // force_low
					false, // sense_low
					false // guard_hi
					);
		} else {
			pDctmDriver->DisconnectDC( Test_SlotNum, Test_ChanNum, dctmSrcTestRelays);
		}

		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        ////////////////////// end DC Source LF measurements /////////////////////////


        pDlog->DataLogTestEnd(rtnBool);

        // Remove the test current
        //pOviDriver->GateOff(OviSlot, oviChannel);
        g_pmu->gate_off(Test_SlotNum, pmuChannel);

        // Return the Board to the Init Condition
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();
        pDctmDriver->SetDCDefault( Test_SlotNum, Test_ChanNum );
        //pOviDriver->BoardInit(OviSlot);
        g_pmu->init(Test_SlotNum);
        //pSbaDriver->BoardInit(SbaSlot);
		pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);
		//Disconnect DVM
		g_dcv_meter->DisconnectDVM(Test_SlotNum);

    } // end if( IsUserSelectedTest() )

    return( rtnBool );
} // dctm_ck::Ranges_DCSourceFullDiffOutput() */

//------------------------------------------------------------------------------
// Method: 			Differential_DCSourceCMRRDac
// Description:		
// Preconditions:   SetDefault()
//                  Test_ChanNum
//                  Test_SlotNum
//                  UserSelected_Enable_DCSourceCMRRDac
// Inputs:
// Return:
// Notes:
//------------------------------------------------------------------------------
bool dctm_ck::Differential_DCSourceCMRRDac()
{
    DiagCriteriaFlt dlogF;
    DiagCriteriaFlt dlogI;
    bool rtnBool = true;  // AND the dlogBool result with this for each parameter
    bool dlgBool = false; // true=pass from dlogF or dlogI between function
//    bool passBool = false; // pass/fail test result
    int parameterRangeNum = 0;
    double measureV;                                       // measured OVI voltage
    EV_String descriptionString = "";                   // Parameter description used in pDlog->DefineParameter()
    EV_String breakString = "";                         // Break information used in pDlog->BreakWhenSelected()

    // Connections for testing the CMRR DAC
    unsigned long long commonModeTestRelays = 
    DCTM_CONN_RELAY_DSDZ_GND;

    double targetHiV = 6.6;
    double targetLoV = 4.4;
    double tolerance = 0.33;    // set to 5% of targetHiV


    pDlog->DefineTest( (char*)"Differential_DCSourceCMRRDac",  (char*)"912-1123-00F00", Test_SlotNum, Test_ChanNum, (char*)"_CHX", (char*)"_CH");

    if ( IsUserSelectedTest() )
    {
        pDlog->DataLogTestTitle();
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();

        // Intialize for the board being tested
        pDctmDriver->SetDCDefault( Test_SlotNum, Test_ChanNum );
		pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);

        // Close Test Path relays
        switch ( ConnectionMode ) 
        {
            case BACKPLANE_MODE:
            case BACKPLANEHCLB_MODE:
                pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONN_RELAY_DSDZ_BDZ );
                break;
            case ONBOARD_MODE:
            default:
                pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, commonModeTestRelays);
                break;
        }
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Set DC source to coarse DAC
        pDctmDriver->SetDCSrcDiffMode(Test_SlotNum, Test_ChanNum, DCTM_DSRC_DIFF_MODE_FULL);

        // set dc source common mode offset
        pDctmDriver->SetDCSrcOffset (Test_SlotNum, Test_ChanNum, 0.0);

        // Define Flt Parameter -------------------1----------------------
        pDlog->DefineParameter( "DS_PHCMR", parameterRangeNum, targetHiV, "V", between, targetHiV - tolerance, targetHiV + tolerance, "Pos,Hi,RngV,DC,Src,CMRR", "SRC_CM_CAL_HF_COND");

        // Sets the stable source common mode offset in volts
        pDctmDriver->SetDCSrcOffset (Test_SlotNum, Test_ChanNum, 11.0);

        // Sets the stable source CMRR DAC to maximum
        pDctmDriver->SetDCSrcDAC (Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_CM_RR, 0x0FFF);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Measure Voltage
        pDctmDriver->GetMonitor(Test_SlotNum, Test_ChanNum, DCTM_MONITOR_DSRC_CM_CAL_DAC, &measureV);
        breakString = "";
        breakString.concatSprintf( "Offset DAC set to +11.0V, CMRR DAC set to 0x0FFF.\n" );
        breakString.concatSprintf( " Internal Monitor measument %fV, Test limit %fV +/- %fV.\n", measureV, targetHiV, tolerance );
        pDlog->BreakWhenSelected( breakString.getSafeString() );

        // Dlog Parameter
        dlgBool = pDlog->DataLogParameterAndBreakOnFail( measureV, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
        rtnBool &= dlgBool;

        // Define Flt Parameter -------------------3----------------------
        pDlog->DefineParameter( "DS_PLCMR", parameterRangeNum, targetLoV, "V", between, targetLoV - tolerance, targetLoV + tolerance, "Pos,Lo,RngV,DC,Src,CMRR", "SRC_CM_CAL_HF_COND");

        // Sets the stable source common mode offset in volts
        pDctmDriver->SetDCSrcOffset (Test_SlotNum, Test_ChanNum, 11.0);

        // Sets the stable source CMRR DAC to maximum
        pDctmDriver->SetDCSrcDAC (Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_CM_RR, 0x0000);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Measure Voltage
        pDctmDriver->GetMonitor(Test_SlotNum, Test_ChanNum, DCTM_MONITOR_DSRC_CM_CAL_DAC, &measureV);
        breakString = "";
        breakString.concatSprintf( "Offset DAC set to +11.0V, CMRR DAC set to 0x0000.\n" );
        breakString.concatSprintf( " Internal Monitor measument %fV, Test limit %fV +/- %fV.\n", measureV, targetLoV, tolerance );
        pDlog->BreakWhenSelected( breakString.getSafeString() );

        // Dlog Parameter
        dlgBool = pDlog->DataLogParameterAndBreakOnFail( measureV, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
        rtnBool &= dlgBool;

        // Define Flt Parameter -------------------3----------------------
        pDlog->DefineParameter( "DS_NHCMR", parameterRangeNum, -targetHiV, "V", between, -targetHiV - tolerance, -targetHiV + tolerance, "Neg,Hi,RngV,DC,Src,CMRR", "SRC_CM_CAL_HF_COND");

        // Sets the stable source common mode offset in volts
        pDctmDriver->SetDCSrcOffset (Test_SlotNum, Test_ChanNum, -11.0);

        // Sets the stable source CMRR DAC to maximum
        pDctmDriver->SetDCSrcDAC (Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_CM_RR, 0x0FFF);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Measure Voltage
        pDctmDriver->GetMonitor(Test_SlotNum, Test_ChanNum, DCTM_MONITOR_DSRC_CM_CAL_DAC, &measureV);
        breakString = "";
        breakString.concatSprintf( "Offset DAC set to -11.0V, CMRR DAC set to 0x0FFF.\n" );
        breakString.concatSprintf( " Internal Monitor measument %fV, Test limit %fV +/- %fV.\n", measureV, -targetHiV, tolerance );
        pDlog->BreakWhenSelected( breakString.getSafeString() );

        // Dlog Parameter
        dlgBool = pDlog->DataLogParameterAndBreakOnFail( measureV, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
        rtnBool &= dlgBool;

        // Define Flt Parameter -------------------3----------------------
        pDlog->DefineParameter( "DS_NLCMR", parameterRangeNum, -targetLoV, "V", between, -targetLoV - tolerance, -targetLoV + tolerance, "Neg,Lo,RngV,DC,Src,CMRR", "SRC_CM_CAL_HF_COND");

        // Sets the stable source common mode offset in volts
        pDctmDriver->SetDCSrcOffset (Test_SlotNum, Test_ChanNum, -11.0);

        // Sets the stable source CMRR DAC to maximum
        pDctmDriver->SetDCSrcDAC (Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_CM_RR, 0x0000);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Measure Voltage
        pDctmDriver->GetMonitor(Test_SlotNum, Test_ChanNum, DCTM_MONITOR_DSRC_CM_CAL_DAC, &measureV);
        breakString = "";
        breakString.concatSprintf( "Offset DAC set to -11.0V, CMRR DAC set to 0x0000.\n" );
        breakString.concatSprintf( " Internal Monitor measument %fV, Test limit %fV +/- %fV.\n", measureV, -targetLoV, tolerance );
        pDlog->BreakWhenSelected( breakString.getSafeString() );
 
        // Dlog Parameter
        dlgBool = pDlog->DataLogParameterAndBreakOnFail( measureV, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
        rtnBool &= dlgBool;

        pDlog->DataLogTestEnd(rtnBool);
     
        // Return the Board to the Init Condition
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();
        pDctmDriver->SetDCDefault( Test_SlotNum, Test_ChanNum );
		pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);
 
    } // end if( IsUserSelectedTest() )
  
    return( rtnBool );
} // dctm_ck::Differential_DCSourceCMRRDac() */

//------------------------------------------------------------------------------
// Method: 			Differential_DCSourceDigitalRamp
// Description:		
// Preconditions:   SetDefault()
//                  Test_ChanNum
//                  Test_SlotNum
//                  UserSelected_Enable_DCSourceDigitalRamp
// Inputs:
// Return:
// Notes:
//------------------------------------------------------------------------------
bool dctm_ck::Differential_DCSourceDigitalRamp()
{       
    DiagCriteriaFlt dlogF;
    DiagCriteriaFlt dlogI;
    bool rtnBool = true;                             // AND the dlogBool result with this for each parameter
    bool dlgBool = false;                            // true=pass from dlogF or dlogI between function
//    bool passBool = false;                           // pass/fail test result
    EV_String descriptionString = "";                   // Parameter description used in pDlog->DefineParameter()
    EV_String breakString = "";                         // Break information used in pDlog->BreakWhenSelected()
    int stepNum = 0;
    int maxStepNum = 21;                                // maximum number of steps in ramp
    int maxCycleNum = 1;                                // maximum number of cycles in triangle ramp
    double stepV = 0.5;                                 // source step voltage
    double startV = -5.0;                               // source start voltage
    double measureOviV, measureOviV1;                   // measured OVI voltage
    double targetV = 0.0;                               // target voltage
    double tolerance;                                   // tolerance voltage
    int rampSlope;                                      // ramp slope +1=ascending, -1=descending
    int dctmWaveform;                                   // Ramp or Triangle waveform
    int waveformCycle;                                  // a single ramp in either direction = 1 waveformCycle
    //UINT oviChannel, oviChannel1;
    UINT pmuChannel;
    int parameterRangeNum = 4;

    // Setup local variables for the DcvPmu
    const DcvPmu::PmuInfo *pmu_info = g_pmu->get_pmu_info();
    UINT PMU_CHAN1 = pmu_info->first_channel_num;
    
    // Connections for connecting the OVI to DC Source Differential Outputs
    unsigned long long dctmSrcTestRelaysOnBoard =
    DCTM_CONN_RELAY_DSDZ_GND     |
    DCTM_CONN_RELAY_DSHF_DSHS    |
    DCTM_CONN_RELAY_DSLF_DSLS    |
    DCTM_CONN_RELAY_HPMH_DSHS    |
    DCTM_CONN_RELAY_HPML_DSLS    |
    DCTM_CONN_RELAY_BRD_CAL_HPMH |
    DCTM_CONN_RELAY_BRD_CAL_HPML |
    DCTM_CONN_RELAY_BRD_34401_FH |
    DCTM_CONN_RELAY_BRD_34401_FL;

    unsigned long long dctmSrcTestRelaysHclb =
    DCTM_CONN_RELAY_DSDZ_GND     |
    DCTM_CONN_RELAY_DSHF_DSHS    |
    DCTM_CONN_RELAY_DSLF_DSLS    |
    DCTM_CONN_RELAY_DSHS_BHS     |
    DCTM_CONN_RELAY_DSLS_BLS;
    unsigned long long dctmSrcTestRelays;


    pDlog->DefineTest( (char*)"Differential_DCSourceDigitalRamp",  (char*)"912-1123-00F00", Test_SlotNum, Test_ChanNum, (char*)"_CHX", (char*)"_CH");

    if ( IsUserSelectedTest() )
    {
        pDlog->DataLogTestTitle();
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();
		//Connect DVM
		g_dcv_meter->ConnectDVMVoltage(Test_SlotNum);

        // Set up OVI for differential measurements
        // Connections for connecting the OVI Ch1 force and sense to CAL_FORCE_LO and OVI Ch2 force and sense to CAL_FORCE_HI
        //if ( ConnectionMode == ONBOARD_MODE )
        //{
        //    SsbaAbus1Abus2CalForceLo(SbaSlot,  true);
        //    SsbaAbus3Abus4CalForceHi(SbaSlot,  true);
        //}

        // Connect to Analog Bus
        switch ( ConnectionMode )
        {
            case BACKPLANE_MODE:
            case BACKPLANEHCLB_MODE:
               //oviChannel = OVI_CHAN8;
               //oviChannel1 = OVI_CHAN7;
               pmuChannel = PMU_CHAN1;
               dctmSrcTestRelays = dctmSrcTestRelaysHclb;
               break;
            case ONBOARD_MODE:
            default:
               //oviChannel = OVI_CHAN1;
               //oviChannel1 = OVI_CHAN2;
               pmuChannel = PMU_CHAN1;
               dctmSrcTestRelays = dctmSrcTestRelaysOnBoard;
               break;
        }

        if ( ConnectionMode == ONBOARD_MODE )
        {			
	    if(g_sysPhx){
              g_pmu->close_relay_cal_bus(Test_SlotNum, pmuChannel);
              SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_BLF_N", false); //open K27
              SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_GND_N", true); //close K8

              PhxXAdapterUtils::controlXAdapterAbusRelays(Test_SlotNum, false,false,false,false);
              PhxXAdapterUtils::controlXAdapterCalRelays(Test_SlotNum, true);
	    }
	    else{
              //pOviDriver->ConnectAnalog(OviSlot, oviChannel, OVI_LOCAL);
              //pOviDriver->ConnectAnalog(OviSlot, oviChannel1, OVI_LOCAL);
              //g_pmu->disconnect_force(Test_SlotNum, pmuChannel);           // opens all relays and sets in local mode
              //g_pmu->disconnect_force(Test_SlotNum, pmuChannel1);
              g_pmu->close_relay_analog_bus_hi(Test_SlotNum, pmuChannel, 1); // close all analog bus relays
              PhxXAdapterUtils::controlXAdapterAbusRelays(Test_SlotNum, true,true, true, true);
	    }
        }
        else 
        {
            if(g_sysPhx){
              g_pmu->close_relay_cal_bus(Test_SlotNum, pmuChannel);
              SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_BLF_N", false); //open K27
              SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_GND_N", true); //close K8
	    }
	    else{
              //pOviDriver->Connect(OviSlot, oviChannel, OVI_LOCAL);
              //pOviDriver->Connect(OviSlot, oviChannel1, OVI_LOCAL);
              g_pmu->connect_force(Test_SlotNum, pmuChannel);
	    }
        }
        // Set up channel 1 to rought the dc voltages to analog bus 1
		if (!g_sysPhx) {
			pDctmDriver->ConnectDC(Test_SlotNum, 1, (DCTM_CONN_RELAY_BRD_AB1_AB12 | DCTM_CONN_RELAY_BRD_34401_FH | DCTM_CONN_RELAY_BRD_34401_FL));
		} else {
			///pDctmDriver->ConnectDC(Test_SlotNum, 1, (DCTM_CONN_RELAY_BRD_AB1_AB12));
			PhxXAdapterUtils::controlXAdapterCalRelays(Test_SlotNum,
					true, // force_hi
					false, // sense_hi
					true, // force_low
					false, // sense_low
					false // guard_hi
					);
		}
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Close DCTM Test Path relays
		if (g_sysPhx && BACKPLANE_MODE !=  ConnectionMode && BACKPLANEHCLB_MODE !=  ConnectionMode) {
			pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, dctmSrcTestRelays & ~(DCTM_CONN_RELAY_BRD_34401_FH | DCTM_CONN_RELAY_BRD_34401_FL));
			PhxXAdapterUtils::controlXAdapterCalRelays(Test_SlotNum,
					true, // force_hi
					false, // sense_hi
					true, // force_low
					false, // sense_low
					false // guard_hi
					);
		} else {
			pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, dctmSrcTestRelays);
		}

        if ( ConnectionMode == BACKPLANEHCLB_MODE )
        {
            pConnections->connect_hclb_DCLoadBus(Test_SlotNum, Test_ChanNum);
        }

        // Set DC source to coarse DAC
        pDctmDriver->SetDCSrcDiffMode(Test_SlotNum, Test_ChanNum, DCTM_DSRC_DIFF_MODE_FULL);
        pDctmDriver->SetDCSrcOffsetToGround (Test_SlotNum, Test_ChanNum);

        // Set Ovi test current to 0.0mA with +/-12V clamp
        //pOviDriver->SetCurrent(OviSlot, oviChannel, 0.0 mA, 12, -12, OVI_RANGE_5MA);
        g_pmu->force(Test_SlotNum, pmuChannel, 12.0, 12.0, 0.0e-3, 5.0e-3, DcvPmu::ForceCurrent);
        //pOviDriver->SetCurrent(OviSlot, oviChannel1, 0.0 mA, 12, -12, OVI_RANGE_5MA);

        // Apply the test current
        //pOviDriver->GateOn(OviSlot, oviChannel);
        //g_pmu->gate_on(Test_SlotNum, pmuChannel);
        //pOviDriver->GateOn(OviSlot, oviChannel1);
		//	pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

        // Sets the stable source range in volts
        pDctmDriver->SetDCSrcRange(Test_SlotNum, Test_ChanNum, 11.0);
		if(g_sysPhx)
		{		
			PhxXAdapterUtils::PhxWriteReg(0x204, Test_SlotNum, 0, 0x3000000);
			PhxXAdapterUtils::PhxWriteReg(0x130, Test_SlotNum, 1, 0xaaaaaaaa);
			//pDctmDriver -> WriteRegister(Test_SlotNum, (unsigned short) 0x6c,(unsigned short) 0x200);
		}
        for (dctmWaveform = DCTM_DSRC_WAVEFORM_RAMP, maxCycleNum = 1; dctmWaveform <= DCTM_DSRC_WAVEFORM_TRIANGLE; dctmWaveform++, maxCycleNum+=2)
        {
            // initialize 
            stepNum = 0;
            rampSlope = -1; // initialize to negative for positive start

            // Set dc source signal generator
            pDctmDriver->SetDCSrcSignalGenerator (Test_SlotNum, Test_ChanNum, (DCTM_DSRC_WAVEFORM) dctmWaveform, startV, maxStepNum-1, stepV);

            // Start dc source
            pDctmDriver->StartDCSrc (Test_SlotNum, Test_ChanNum, SYNCBUS_LINE_1);
            pDctmDriver->WaitWithSlotWrite(400, Test_SlotNum);

            targetV =  2 * startV;
            tolerance = 2 * (0.008 + 0.0005 * fabs(targetV) ) + 0.001 * targetV;

            // Define Flt Parameter -------------------START----------------------
            if( dctmWaveform==DCTM_DSRC_WAVEFORM_RAMP)
                pDlog->DefineParameter( "DS_RSTP", parameterRangeNum, targetV, between, targetV - tolerance, targetV + tolerance, (char*)"V", (char*)"TBD", (char*)"Step%i,Ramp,DC,Src", stepNum );
            else
                pDlog->DefineParameter( "DS_TSTP", parameterRangeNum, targetV, between, targetV - tolerance, targetV + tolerance, (char*)"V", (char*)"TBD", (char*)"Step%i,Trangle,DC,Src", stepNum );

            // Connect DSHF to analog bus
            pDctmDriver->DisconnectDC(Test_SlotNum, 1, (DCTM_CONN_RELAY_BRD_AB2_HPML | DCTM_CONN_RELAY_BRD_AB1_AB2));
            pDctmDriver->ConnectDC(Test_SlotNum, 1, DCTM_CONN_RELAY_BRD_AB1_HPMH);
			if(g_sysPhx)
				pDctmDriver -> WriteRegister(Test_SlotNum, (unsigned short) 0x6c,(unsigned short) 0x200);
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

            // Apply the test current
            g_pmu->gate_on(Test_SlotNum, pmuChannel);
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

            // Measure Voltage
            //measureOviV = pOviDriver->MeasureAverageDifferential(OviSlot, oviChannel1, oviChannel, 100);
            g_pmu->set_measure_mode_voltage(Test_SlotNum, pmuChannel, 16.0);
            g_pmu->measure_average(Test_SlotNum, pmuChannel, 100, SAMPLE_PERIOD_MINIMUM, &measureOviV);

            // Remove the test current
            g_pmu->gate_off(Test_SlotNum, pmuChannel);
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

            // Disconnect DSHF and connect DSLF to analog bus
            //Keep AB1_HPMH closed to connect to CalBus HF insted of ABus HF in Phoenix systems
            if(!g_sysPhx)
              pDctmDriver->DisconnectDC(Test_SlotNum, 1, DCTM_CONN_RELAY_BRD_AB1_HPMH);
            pDctmDriver->ConnectDC(Test_SlotNum, 1, (DCTM_CONN_RELAY_BRD_AB2_HPML | DCTM_CONN_RELAY_BRD_AB1_AB2));
			if(g_sysPhx)
				pDctmDriver -> WriteRegister(Test_SlotNum, (unsigned short) 0x6c,(unsigned short) 0x300);
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

            // Apply the test current
            g_pmu->gate_on(Test_SlotNum, pmuChannel);
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

            g_pmu->measure_average(Test_SlotNum, pmuChannel, 100, SAMPLE_PERIOD_MINIMUM, &measureOviV1);

            // Remove the test current
            g_pmu->gate_off(Test_SlotNum, pmuChannel);
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

            // Calculate out the results
            measureOviV = measureOviV - measureOviV1;
            pDctmDriver->WaitWithSlotWrite(400, Test_SlotNum);

            // Dlog Parameter
            dlgBool = pDlog->DataLogParameterAndBreakOnFail( measureOviV, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            rtnBool &= dlgBool;

            breakString = "";
            breakString.concatSprintf( "DC Src Ramp start at %fV on sync bus trigger line.\n", startV, SYNCBUS_LINE_1 + 1 );
            breakString.concatSprintf( "DC Src %fV measured with Ovi, target = %fV.\n", measureOviV, targetV);
            pDlog->BreakWhenSelected( breakString.getSafeString() );

            // Ramp waveform:    Walk up the ramp or down the ramp for one cycle only
            // Trangle waveform: Walk up the ramp(one cycle) and down the ramp (another cycle) for maxCycleNum cycles
            for (waveformCycle = 1; waveformCycle <= maxCycleNum; waveformCycle++)
            {
                // toggle the slope used for the triangle wave 
                rampSlope = -rampSlope;

                for (stepNum = 1; stepNum < maxStepNum ; stepNum++)
                {
                    // Target voltage is 2 * voltage for differential measurement
                    // tolerance = OVI_measure_acurracy + 0.5ppm of target voltage
                    targetV +=  2 * (rampSlope * stepV);
                    tolerance = 2 * (0.008 + 0.0005 * fabs(targetV) ) + 0.001 * targetV;

                    // Define Flt Parameter -------------------STEP----------------------
                    if( dctmWaveform==DCTM_DSRC_WAVEFORM_RAMP)
                        pDlog->DefineParameter( "DS_RSTP", parameterRangeNum, targetV, between, targetV - tolerance, targetV + tolerance, (char*)"V", (char*)"TBD", (char*)"Step%i,Ramp,DC,Src", stepNum );
                    else
                        pDlog->DefineParameter( "DS_TSTP", parameterRangeNum, targetV, between, targetV - tolerance, targetV + tolerance, (char*)"V", (char*)"TBD", (char*)"Step%i,Trangle,DC,Src", stepNum + 10*(waveformCycle-1) );

                    // Disconnect DSLF and connect DSHF to analog bus
                    pDctmDriver->DisconnectDC(Test_SlotNum, 1, (DCTM_CONN_RELAY_BRD_AB2_HPML | DCTM_CONN_RELAY_BRD_AB1_AB2));
                    pDctmDriver->ConnectDC(Test_SlotNum, 1, DCTM_CONN_RELAY_BRD_AB1_HPMH);
					if(g_sysPhx)
						pDctmDriver -> WriteRegister(Test_SlotNum, (unsigned short) 0x6c,(unsigned short) 0x200);
					pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

					// Pulse appropriate CPU Trigger Register Bit
					//pSbaDriver->SyncBusCPUTrigger(SbaSlot, SYNCBUS_LINE_1);
					if(g_sysPhx){
						PhxXAdapterUtils::PhxWriteReg(0xd8, Test_SlotNum, 1, 0x10001);
					} else {
						g_sync->syncBusCPUTrigger(Test_SlotNum, SYNCBUS_LINE_1);
					}
                    pDctmDriver->WaitWithSlotWrite(400, Test_SlotNum);

                    // Apply the test current
                    g_pmu->gate_on(Test_SlotNum, pmuChannel);
					pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

                    // Measure Voltage
                    //pOviDriver->ReadMeasured(OviSlot, &measureOviV);
                    //measureOviV = pOviDriver->MeasureAverageDifferential(OviSlot, oviChannel1, oviChannel, 100);
                    g_pmu->measure_average(Test_SlotNum, pmuChannel, 100, SAMPLE_PERIOD_MINIMUM, &measureOviV);

                    // Remove the test current
                    g_pmu->gate_off(Test_SlotNum, pmuChannel);
					pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

                    // Disconnect DSHF and connect DSLF to analog bus
                    //Keep AB1_HPMH closed to connect to CalBus HF insted of ABus HF in Phoenix systems
                    if(!g_sysPhx)
                      pDctmDriver->DisconnectDC(Test_SlotNum, 1, DCTM_CONN_RELAY_BRD_AB1_HPMH);
                    pDctmDriver->ConnectDC(Test_SlotNum, 1, (DCTM_CONN_RELAY_BRD_AB2_HPML | DCTM_CONN_RELAY_BRD_AB1_AB2));
					if(g_sysPhx)
						pDctmDriver -> WriteRegister(Test_SlotNum, (unsigned short) 0x6c,(unsigned short) 0x300);
					pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

                    // Apply the test current
                    g_pmu->gate_on(Test_SlotNum, pmuChannel);
					pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

                    g_pmu->measure_average(Test_SlotNum, pmuChannel, 100, SAMPLE_PERIOD_MINIMUM, &measureOviV1);

                    // Calculate out results
                    measureOviV = measureOviV - measureOviV1;
                    pDctmDriver->WaitWithSlotWrite(400, Test_SlotNum);

                    // Remove the test current
                    g_pmu->gate_off(Test_SlotNum, pmuChannel);
					pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

                    // Dlog Parameter
                    dlgBool = pDlog->DataLogParameterAndBreakOnFail( measureOviV, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                    rtnBool &= dlgBool;

                    breakString = "";
                    breakString.concatSprintf( "DC Src Ramp start at %fV on sync bus trigger line.\n", startV, SYNCBUS_LINE_1 + 1 );
                    breakString.concatSprintf( "DC Src Ramp step size of %fV, number of steps %d.\n", stepV, maxStepNum );
                    breakString.concatSprintf( "DC Src %fV measured with Ovi, target = %fV, slope = %d.\n", measureOviV, targetV, rampSlope);
                    pDlog->BreakWhenSelected( breakString.getSafeString() );

                } //end for stepNum
            } // end for waveformCycle 
            // Stop dc source
            pDctmDriver->StopDCSrc (Test_SlotNum, Test_ChanNum);
        } // end for dctmWaveform


/*
        // Define Flt Parameter -------------------1----------------------
        pDlog->DefineParameter( "DS_RAMP", stepNum, targetV, "V", between, targetV - tolerance, targetV + tolerance, "Ramp,DC,Src", "TBD" );

        // Measure Voltage
        //pOviDriver->ReadMeasured(OviSlot, &measureOviV);
        //measureOviV = pOviDriver->MeasureAverageDifferential(OviSlot, oviChannel1, oviChannel, 100);
        g_pmu->set_measure_mode_voltage(Test_SlotNum, pmuChannel, 16.0);
        g_pmu->measure_average(Test_SlotNum, pmuChannel, 100, SAMPLE_PERIOD_MINIMUM, &measureOviV);
        g_pmu->set_measure_mode_voltage(Test_SlotNum, pmuChannel1, 16.0);
        g_pmu->measure_average(Test_SlotNum, pmuChannel1, 100, SAMPLE_PERIOD_MINIMUM, &measureOviV1);
        measureOviV = measureOviV1 - measureOviV;
        pDctmDriver->WaitWithSlotWrite(400, Test_SlotNum);

        // Dlog Parameter
        dlgBool = pDlog->DataLogParameterAndBreakOnFail( measureOviV, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
        rtnBool &= dlgBool;

            breakString = "";
            breakString.concatSprintf( "DC Src Ramp start at %fV on sync bus trigger line.\n", startV, SYNCBUS_LINE_1 + 1 );
            breakString.concatSprintf( "DC Src Ramp step size of %fV, number of steps %d.\n", stepV, maxStepNum );
            breakString.concatSprintf( "DC Src %fV measured with Ovi.\n", measureOviV );
            pDlog->BreakWhenSelected( breakString.getSafeString() );
*/
        // Stop dc source
        pDctmDriver->StopDCSrc (Test_SlotNum, Test_ChanNum);

        // Sets the stable source output back to 0.0 volts
        pDctmDriver->SetDCSrcOutput (Test_SlotNum, Test_ChanNum, 0.0);

        // Remove the test current
        //pOviDriver->GateOff(OviSlot, oviChannel);
        //pOviDriver->GateOff(OviSlot, oviChannel1);

        pDlog->DataLogTestEnd(rtnBool);
		if(g_sysPhx)
		//	pDctmDriver -> WriteRegister(Test_SlotNum, (unsigned short) 0x6c,(unsigned short) 0x300);
        // Return the Board to the Init Condition
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();
        pDctmDriver->SetDCDefault( Test_SlotNum, Test_ChanNum );
        //pOviDriver->BoardInit(OviSlot);
        g_pmu->init(Test_SlotNum);
        //pSbaDriver->BoardInit(SbaSlot);
		pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);
		PhxXAdapterUtils::controlXAdapterAbusRelays(Test_SlotNum, false,false, false, false);
		//Disconnect DVM
		g_dcv_meter->DisconnectDVM(Test_SlotNum);
        // Reconnect THCTL to SyncBus
        if(g_sysPhx)
        {
            PhxXAdapterUtils::PhxWriteReg(0x204, Test_SlotNum, 0, 0x02000000);
            PhxXAdapterUtils::PhxWriteReg(0x130, Test_SlotNum, 1, 0x88888888);
        }

    } // end if( IsUserSelectedTest() )

    return( rtnBool );
} // dctm_ck::Differential_DCSourceDigitalRamp() */

//------------------------------------------------------------------------------
// Method: 			Differential_DCSourceTrigger
// Description:		
// Preconditions:   SetDefault()
//                  Test_ChanNum
//                  Test_SlotNum
//                  UserSelected_Enable_DCSourceTrigger
// Inputs:
// Return:
// Notes:
//------------------------------------------------------------------------------
bool dctm_ck::Differential_DCSourceTrigger()
{
    DiagCriteriaFlt dlogF;
    DiagCriteriaFlt dlogI;
    bool rtnBool = true;                             // AND the dlogBool result with this for each parameter
    bool dlgBool = false;                            // true=pass from dlogF or dlogI between function
//    bool passBool = false;                           // pass/fail test result
    EV_String descriptionString = "";                   // Parameter description used in pDlog->DefineParameter()
    EV_String paramString = "";                         // Parameter description used in pDlog->DefineParameter()
    EV_String breakString = "";                         // Break information used in pDlog->BreakWhenSelected()
    int syncBusLineNum = 1;                             // Sync bus line to trigger on
    double stepV = 0.1;                                 // source ramp step voltage
    double startV = 0.0;                                // source ramp start voltage
    double measurePmuV, pmu_measV[2];                   // measured PMU voltage
    double targetV;                                     // target voltage
    double tolerance;                                   // tolerance voltage
    //UINT oviChannel, oviChannel1;
    UINT pmuChannel;
    unsigned int sample_cnt, NUM_SAMPLES = 2;
    double SAMPLE_PERIOD = SAMPLE_PERIOD_MINIMUM;

    // Setup local variables for the DcvPmu
    const DcvPmu::PmuInfo *pmu_info = g_pmu->get_pmu_info();
    UINT PMU_CHAN1 = pmu_info->first_channel_num;
    
    // Connections for connecting the OVI to DC Source Differential Outputs
    unsigned long long dctmSrcTestRelaysOnBoard =
    DCTM_CONN_RELAY_DSDZ_GND     |
    DCTM_CONN_RELAY_DSHF_DSHS    |
    DCTM_CONN_RELAY_DSLF_DSLS    |
    DCTM_CONN_RELAY_HPMH_DSHS    |
    DCTM_CONN_RELAY_HPML_DSLS    |
    DCTM_CONN_RELAY_BRD_CAL_HPMH |
    DCTM_CONN_RELAY_BRD_CAL_HPML |
    DCTM_CONN_RELAY_BRD_34401_FH |
    DCTM_CONN_RELAY_BRD_34401_FL;

    unsigned long long dctmSrcTestRelaysHclb =
    DCTM_CONN_RELAY_DSDZ_GND     |
    DCTM_CONN_RELAY_DSHF_DSHS    |
    DCTM_CONN_RELAY_DSLF_DSLS    |
    DCTM_CONN_RELAY_DSHS_BHS     |
    DCTM_CONN_RELAY_DSLS_BLS;
    unsigned long long dctmSrcTestRelays;


    pDlog->DefineTest( (char*)"Differential_DCSourceTrigger",  (char*)"912-1123-00F00", Test_SlotNum, Test_ChanNum, (char*)"_CHX", (char*)"_CH");

    if ( IsUserSelectedTest() )
    {
        pDlog->DataLogTestTitle();
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();
		//Connect DVM
		g_dcv_meter->ConnectDVMVoltage(Test_SlotNum);
        // Set up OVI for differential measurements
        // Connections for connecting the OVI Ch1 force and sense to CAL_FORCE_LO and OVI Ch2 force and sense to CAL_FORCE_HI
        //if ( ConnectionMode == ONBOARD_MODE )
        //{
        //    SsbaAbus1Abus2CalForceLo(SbaSlot,  true);
        //    SsbaAbus3Abus4CalForceHi(SbaSlot,  true);
        //}

        // Connect to Analog Bus
        switch ( ConnectionMode )
        {
            case BACKPLANE_MODE:
            case BACKPLANEHCLB_MODE:
               //oviChannel = OVI_CHAN8;
               //oviChannel1 = OVI_CHAN7;
               pmuChannel = PMU_CHAN1;
               dctmSrcTestRelays = dctmSrcTestRelaysHclb;
               break;
            case ONBOARD_MODE:
            default:
               //oviChannel = OVI_CHAN1;
               //oviChannel1 = OVI_CHAN2;
               pmuChannel = PMU_CHAN1;
               dctmSrcTestRelays = dctmSrcTestRelaysOnBoard;
               break;
        }
        if ( ConnectionMode == ONBOARD_MODE )
        {
            if(g_sysPhx){

              g_pmu->close_relay_cal_bus(Test_SlotNum, pmuChannel);
              SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_BLF_N", false); //open K27
              SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_GND_N", true); //close K8

              PhxXAdapterUtils::controlXAdapterAbusRelays(Test_SlotNum, false,false,false,false);
              PhxXAdapterUtils::controlXAdapterCalRelays(Test_SlotNum, true);
			}
			else{
              //pOviDriver->ConnectAnalog(OviSlot, oviChannel, OVI_LOCAL);
              //pOviDriver->ConnectAnalog(OviSlot, oviChannel1, OVI_LOCAL);
              //g_pmu->disconnect_force(Test_SlotNum, pmuChannel);           // opens all relays and sets in local mode
              //g_pmu->disconnect_force(Test_SlotNum, pmuChannel1);
              g_pmu->close_relay_analog_bus_hi(Test_SlotNum, pmuChannel, 1); // close all analog bus relays
              PhxXAdapterUtils::controlXAdapterAbusRelays(Test_SlotNum, true,true, true, true);
			}
        }
        else 
        {
            if(g_sysPhx){
            
              g_pmu->close_relay_cal_bus(Test_SlotNum, pmuChannel);
              SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_BLF_N", false); //open K27
              SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_GND_N", true); //close K8
	    }
	    else{
              //pOviDriver->Connect(OviSlot, oviChannel, OVI_LOCAL);
              //pOviDriver->Connect(OviSlot, oviChannel1, OVI_LOCAL);
              g_pmu->connect_force(Test_SlotNum, pmuChannel);
	    }
        }

        // Close DCTM Test Path relays
		if (g_sysPhx && BACKPLANE_MODE !=  ConnectionMode && BACKPLANEHCLB_MODE !=  ConnectionMode) {
			pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, dctmSrcTestRelays & ~(DCTM_CONN_RELAY_BRD_34401_FH | DCTM_CONN_RELAY_BRD_34401_FL));
			PhxXAdapterUtils::controlXAdapterCalRelays(Test_SlotNum,
					true, // force_hi
					false, // sense_hi
					true, // force_low
					false, // sense_low
					false // guard_hi
					);
		} else {
			pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, dctmSrcTestRelays);
		}

        if ( ConnectionMode == BACKPLANEHCLB_MODE )
        {
            pConnections->connect_hclb_DCLoadBus(Test_SlotNum, Test_ChanNum);
        }
        // Set up channel 1 to rought the dc voltages to analog bus 1
		if (!g_sysPhx) {
			pDctmDriver->ConnectDC(Test_SlotNum, 1, (DCTM_CONN_RELAY_BRD_AB1_AB12 | DCTM_CONN_RELAY_BRD_34401_FH | DCTM_CONN_RELAY_BRD_34401_FL));
		} else {
			///pDctmDriver->ConnectDC(Test_SlotNum, 1, (DCTM_CONN_RELAY_BRD_AB1_AB12));
			PhxXAdapterUtils::controlXAdapterCalRelays(Test_SlotNum,
					true, // force_hi
					false, // sense_hi
					true, // force_low
					false, // sense_low
					false // guard_hi
					);
		}
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Set DC source to coarse DAC and Full Differential Mode
        pDctmDriver->SetDCSrcDiffMode(Test_SlotNum, Test_ChanNum, DCTM_DSRC_DIFF_MODE_FULL);
        pDctmDriver->SetDCSrcOffsetToGround (Test_SlotNum, Test_ChanNum);

        // Sets the stable source range in volts
        pDctmDriver->SetDCSrcRange (Test_SlotNum, Test_ChanNum, 11.0);

        // Sets the stable source output back to 0.0 volts
        //pDctmDriver->SetDCSrcOutput (Test_SlotNum, Test_ChanNum, 0.0);

        // Set dc source signal generator
        //pDctmDriver->SetDCSrcSignalGenerator (Test_SlotNum, Test_ChanNum, DCTM_DSRC_WAVEFORM_RAMP, 0.5, 8, 0.5);

        // Start dc source
        //pDctmDriver->StartDCSrc(Test_SlotNum, Test_ChanNum, SYNCBUS_LINE_1);

        // Set Ovi test current to 0.0mA with +/-11.5V clamp
        //pOviDriver->SetCurrent(OviSlot, oviChannel, 0.0 mA, 12, -12, OVI_RANGE_5MA);
        g_pmu->force(Test_SlotNum, pmuChannel, 12.0, 12.0, 0.0e-3, 5.0e-3, DcvPmu::ForceCurrent);
        //pOviDriver->SetCurrent(OviSlot, oviChannel1, 0.0 mA, 12, -12, OVI_RANGE_5MA);

		if(g_sysPhx)
		{
			PhxXAdapterUtils::PhxWriteReg(0x204, Test_SlotNum, 0, 0x3000000);
			PhxXAdapterUtils::PhxWriteReg(0x130, Test_SlotNum, 1, 0xaaaaaaaa);
		}
        for (syncBusLineNum = SYNCBUS_LINE_1, startV = 1.0 ; syncBusLineNum <= SYNCBUS_LINE_8 ; syncBusLineNum++, startV += 1.0)
        {
            // Target voltage is 2 * start voltage for differential measurement
            targetV =  2 * startV;
            // tolerance = OVI_measure_acurracy + 5ppm of target voltage
            tolerance = 2 * (0.08 + 0.0005 * fabs(targetV) ) + 0.005 * targetV;

            // Sets the stable source output back to 0.0 volts
            pDctmDriver->SetDCSrcOutput (Test_SlotNum, Test_ChanNum, 0.0);

            for (int meas_loop = 0; meas_loop < 2; meas_loop++) 
            {
               switch (meas_loop)
               {
               case 0: pDctmDriver->DisconnectDC(Test_SlotNum, 1, (DCTM_CONN_RELAY_BRD_AB2_HPML | DCTM_CONN_RELAY_BRD_AB1_AB2));
                       pDctmDriver->ConnectDC(Test_SlotNum, 1, DCTM_CONN_RELAY_BRD_AB1_HPMH);
						if(g_sysPhx)
							pDctmDriver -> WriteRegister(Test_SlotNum, (unsigned short) 0x6c,(unsigned short) 0x200);
                       break;
               case 1: if(!g_sysPhx){pDctmDriver->DisconnectDC(Test_SlotNum, 1, DCTM_CONN_RELAY_BRD_AB1_HPMH);}//Keep AB1_HPMH closed to connect to CalBus HF insted of ABus HF in Phoenix systems
                       pDctmDriver->ConnectDC(Test_SlotNum, 1, (DCTM_CONN_RELAY_BRD_AB2_HPML | DCTM_CONN_RELAY_BRD_AB1_AB2));
						if(g_sysPhx)
							pDctmDriver -> WriteRegister(Test_SlotNum, (unsigned short) 0x6c,(unsigned short) 0x300);
                       break;
               }
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

            // Start dc source
            // Set dc source signal generator
            pDctmDriver->SetDCSrcSignalGenerator (Test_SlotNum, Test_ChanNum, DCTM_DSRC_WAVEFORM_RAMP, startV, 1, stepV);

            // Start dc source
            pDctmDriver->StartDCSrc(Test_SlotNum, Test_ChanNum, (SYNCBUS_LINE) syncBusLineNum);
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

            //pDctmDriver->StartDCSrc(Test_SlotNum, Test_ChanNum, (SYNCBUS_LINE) syncBusLineNum);
            //pDctmDriver->SetDCSrcTrigger(Test_SlotNum, Test_ChanNum, (SYNCBUS_LINE) syncBusLineNum);

            // Ovi Differential measure set up.
            //pOviDriver->MeasureSetup(OviSlot, oviChannel1, oviChannel, VI_SYNC, 1, SAMPLE_PERIOD_MINIMUM, (SYNCBUS_LINE)(syncBusLineNum));
               //pOviDriver->MeasureSetup(OviSlot, pmuChannel1, pmuChannel, VI_SYNC, NUM_SAMPLES, SAMPLE_PERIOD, (SYNCBUS_LINE)(syncBusLineNum));
               //int g_pmuSlot = OviSlotForCageSlot(Test_SlotNum);
               g_pmu->measure_setup(Test_SlotNum, pmuChannel, 1 /*instance*/, NUM_SAMPLES, SAMPLE_PERIOD, true);

            // Apply the test current
            //pOviDriver->GateOn(OviSlot, oviChannel);
            g_pmu->gate_on(Test_SlotNum, pmuChannel);
            //pOviDriver->GateOn(OviSlot, oviChannel1);
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

            // Pulse appropriate CPU Trigger Register Bit
               for (sample_cnt = 0; sample_cnt < NUM_SAMPLES; sample_cnt++)
               {
                  //pSbaDriver->SyncBusCPUTrigger(SbaSlot,(SYNCBUS_LINE) (syncBusLineNum));
					if(!g_sysPhx)
                  		g_sync->syncBusCPUTrigger(Test_SlotNum, (SYNCBUS_LINE) (syncBusLineNum));
					else
						PhxXAdapterUtils::PhxWriteReg(0xd8, Test_SlotNum, 1, 0x10000|syncBusLineNum);

                  pDctmDriver->WaitWithSlotWrite(100, Test_SlotNum);
               }

            // Define Flt Parameter -------------------1----------------------
            paramString="";
            paramString.concatSprintf("DS_SYNCBUS_LINE_%i", syncBusLineNum+1);
            descriptionString = paramString + ",Trigger,DC,Src";
            pDlog->DefineParameter( paramString.getSafeString(), 0, targetV, "V", between, targetV - tolerance, targetV + tolerance, descriptionString.getSafeString(), "TBD" );

            // Measure Voltage
            //pOviDriver->ReadMeasured(OviSlot, &measureOviV, 1);
               std::vector<double> pmu_data;
               g_pmu->read_measured(Test_SlotNum, pmuChannel, 1 /*instance*/, NUM_SAMPLES, pmu_data);
               pmu_measV[meas_loop] = pmu_data[0];

               breakString = "";
               breakString.concatSprintf( "DC Src set to %fV, sync bus trigger %d, measured %fV with Ovi.\n", startV, syncBusLineNum, measurePmuV );
               pDlog->BreakWhenSelected( breakString.getSafeString() );

               // Remove the test current
               //pOviDriver->GateOff(OviSlot, oviChannel);
               g_pmu->gate_off(Test_SlotNum, pmuChannel);
               //pOviDriver->GateOff(OviSlot, oviChannel1);
				pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
            }

            measurePmuV = pmu_measV[0] - pmu_measV[1];

            // Dlog Parameter
            dlgBool = pDlog->DataLogParameterAndBreakOnFail( measurePmuV, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            rtnBool &= dlgBool;
        } //end for

        pDlog->DataLogTestEnd(rtnBool);

        // Stop dc source
        pDctmDriver->StopDCSrc (Test_SlotNum, Test_ChanNum);

        // Return the Board to the Init Condition
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();
        pDctmDriver->SetDCDefault( Test_SlotNum, Test_ChanNum );
        //pOviDriver->BoardInit(OviSlot);
        g_pmu->init(Test_SlotNum);
        //pSbaDriver->BoardInit(SbaSlot);
		pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);
		PhxXAdapterUtils::controlXAdapterAbusRelays(Test_SlotNum, false,false, false, false);
		//Disconnect DVM
		g_dcv_meter->DisconnectDVM(Test_SlotNum);
        // Reconnect THCTL to SyncBus
        if(g_sysPhx)
        {
            PhxXAdapterUtils::PhxWriteReg(0x204, Test_SlotNum, 0, 0x02000000);
            PhxXAdapterUtils::PhxWriteReg(0x130, Test_SlotNum, 1, 0x88888888);
        }
    } // end if( IsUserSelectedTest() )

    return( rtnBool );
} // dctm_ck::Differential_DCSourceTrigger() */

//------------------------------------------------------------------------------
// Method: 			Differential_DCSourceNoise
// Description:		
// Preconditions:   SetDefault()
//                  Test_ChanNum
//                  Test_SlotNum
//                  UserSelected_Enable_DCSourceNoise
// Inputs:
// Return:
// Notes:
//------------------------------------------------------------------------------
bool dctm_ck::Differential_DCSourceNoise()
{  
 
    DiagCriteriaFlt dlogF;
    DiagCriteriaFlt dlogI;
    bool rtnBool = true;  // AND the dlogBool result with this for each parameter
    bool dlgBool = false; // true=pass from dlogF or dlogI between function
//    bool passBool = false; // pass/fail test result
    int parameterRangeNum = 1;
//    int parameterRangeMax = 4;
    EV_String rangeString = "";


    //Set the relay variables
    //unsigned long long relay_gnd_meter_inputs =DCTM_CONN_DC_MSR_INIT;
    // Connections for connecting the DC Meter to the DC Source Differential Outputs
    static unsigned long long dctmSrcTestRelays = 
    DCTM_CONN_RELAY_DSDZ_GND     |
    DCTM_CONN_RELAY_DSHF_DSHS    |
    DCTM_CONN_RELAY_DSLF_DSLS    |
    DCTM_CONN_RELAY_DSLS_DMHD    |
    DCTM_CONN_RELAY_DSHS_DMHP    |
    DCTM_CONN_RELAY_DMLD_DMLP    |
    DCTM_CONN_RELAY_DMLP_GND;

    static unsigned long long dctmSrcTestRelaysHclb = 
    DCTM_CONN_RELAY_DMHP_DMLP    |
    DCTM_CONN_RELAY_DMLP_GND     |
    DCTM_CONN_RELAY_DSDZ_BDZ     |
    DCTM_CONN_RELAY_BMH_DMHD   |
    DCTM_CONN_RELAY_BML_DMLD   |
    DCTM_CONN_RELAY_DSHS_BHS   |
    DCTM_CONN_RELAY_DSLS_BLS   |
    DCTM_CONN_RELAY_DSHF_BHF   |
    DCTM_CONN_RELAY_DSLF_BLF;

    //read meter paraneters
//    const unsigned int arraySize = 66000;
    unsigned int sampleSize = 65536;            //num of samples. the loop time is not really affected by this.
//    double gs_highMeterArray[65536];
//    double gs_lowMeterArray[65536];
//    double gs_sourceValRet[65536];                //returns the value of the source during meter read

    bool meterOverRange = false;
    bool overrange[4]; 
    char mtrErrStr[1024];
    const char* overLoadStr[4] = {"High+", "High-", "Low+", "Low-"};

    //noise calculation variables 
    double sourceRMSNoise =0;
    double sourcePKNoise =0;
    double sourceAverage = 0;

    //reporting parameters
    double sourceNoiseUpperLimit= 0;     //   50uV Temp TBD
    double sourceNoiseLowerLimit= 0;     //   50uV Temp TBD
    const double sourceNoiseTarget= 0;    //   50uV Temp TBD
//    double sourceOffsetUpperLimit= 0;    //   1 mV Temp TBD
//    double sourceOffsetLowerLimit= 0;    //   1 mV Temp TBD
//    const double sourceOffsetTarget= 0;   //   0 mV Temp TBD

    double beforeDelay; 
    double betweenDelay;
    unsigned int average;
    unsigned int noofAverages;


    signed int sampleFreq;
    unsigned int numOfPlots;
    char fileName[1024] = "/tmp/GnuPlot.dat";
    char* plotNames[16];
    char plotTitle[1024];
    StiFlashHeader eeprom;
//    const char *eepromString;
//    int result;

    //Set the noise Limits             range          20mv,   100mV,  200mV,     11V
    //Hydra meter Specs  sheet values                 27uV ,   29uV,  31uV       157uV
    //const double meterNoiseLowerLimitArray[] = {-0.000027,-0.000029,-0.000031,-0.000157};  
    const double sourceNoiseWBDiffLimitArray[]          = {0.000030,0.000040,0.000070,0.000120};  
    const double sourceNoiseDensityWBDiffLimitArray[]   = {0.000000095,0.000000120,0.000000200,0.000000360}; 
    const double sourceNoiseWBPseudoLimitArray[]        = {0.000020,0.000025,0.000035,0.000060};  
    const double sourceNoiseDensityWBPseudoLimitArray[] = {0.000000065,0.000000075,0.000000110,0.000000180}; 

    const double sourceNoiseLowerLimitArray[] = {-0.0001,-0.0001,-0.0001,-0.0001};  
    const double sourceNoiseUpperLimitArray[] = {0.0001,0.0001,0.0001,0.0001}; 
//    const double sourceOffsetLowerLimitArray[]= {-0.001,-0.001,-0.001,-0.001};
//    const double sourceOffsetUpperLimitArray[]= {0.001,0.001,0.001,0.001};

    //set up string array for reporting
    EV_String rangeStringArray[] = {"1.375V","2.750V","5.500V","11.00V"};


    double rangeValueArray[] = {1.375,2.75,5.5,11.0};
    EV_String parameterString="";
    pDlog->DefineTest( (char*)"Differential_DCSourceNoise",  (char*)"912-1123-00F00", Test_SlotNum, Test_ChanNum, (char*)"_CHX", (char*)"_CH");

    if ( IsUserSelectedTest() )
    {
        pDlog->DataLogTestTitle();
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();

        //Init
        pDctmDriver->SetDCDefault( Test_SlotNum, Test_ChanNum );
		pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

        //turn  on the low pass filter
        pDctmDriver->SetDCMsrFilter(Test_SlotNum, Test_ChanNum, DCTM_DMSR_FILTER_LOWPASS_200KHZ);
   
        pDlog->BreakWhenSelected("filter on"); 

        //set the relays
        switch ( ConnectionMode ) 
        {
            case BACKPLANE_MODE:
            case BACKPLANEHCLB_MODE:
                pDctmDriver->ConnectDC(Test_SlotNum, Test_ChanNum, dctmSrcTestRelaysHclb);
                break;
            case ONBOARD_MODE:
            default:
                pDctmDriver->ConnectDC(Test_SlotNum, Test_ChanNum, dctmSrcTestRelays);
                break;
        }
		pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

        // Set DC source to coarse DAC
        pDctmDriver->SetDCSrcDiffMode(Test_SlotNum, Test_ChanNum, DCTM_DSRC_DIFF_MODE_FULL);

        // Set DC source offset to 0.0V
        pDctmDriver->SetDCSrcOffsetToGround (Test_SlotNum, Test_ChanNum);
        //pDctmDriver->SetDCSrcOffset(Test_SlotNum, Test_ChanNum, 0.0);

        // Set DC source offset to  0.0V
        pDctmDriver->SetDCSrcOutput(Test_SlotNum, Test_ChanNum, 0.0);

        //set DCTM measure range to 20mV
        pDctmDriver->SetDCMsrRange (Test_SlotNum, Test_ChanNum,0.020);
        rangeString = "The Meter Measure Range is set to 0.020mV";
        pDlog->BreakWhenSelected(rangeString);


        /********   Set up the sampling parameters     *********/
        //for meter ranges = 20mv,100mv,200mv,11V
        //for (unsigned int rangeIndex = 0; rangeIndex < DCTM_DMSR_RANGE_NUM; rangeIndex++)
        for (unsigned int rangeIndex = 0; rangeIndex <4; rangeIndex++)
        {
            // Only execute selected ranges
            if (IsUserSelectedRange(rangeIndex+1)==false) continue;

            // Set DC source to coarse DAC
            pDctmDriver->SetDCSrcDiffMode(Test_SlotNum, Test_ChanNum, DCTM_DSRC_DIFF_MODE_FULL);
            // Set the stable source range in volts
            pDctmDriver->SetDCSrcRange (Test_SlotNum, Test_ChanNum, rangeValueArray[rangeIndex]);
            // Set DC source offset to  0.0V
            pDctmDriver->SetDCSrcOutput(Test_SlotNum, Test_ChanNum, 0.0);

            //get the upper and lower limits for reporting 
            sourceNoiseLowerLimit =  sourceNoiseLowerLimitArray[rangeIndex];
            sourceNoiseUpperLimit =  sourceNoiseUpperLimitArray[rangeIndex];

            pDctmDriver->SetDCSrcOutput(Test_SlotNum, Test_ChanNum, 0.0);

            parameterString = "Noise,RMS,DC,Src,";
            parameterString.concatSprintf(rangeStringArray[rangeIndex]);
            parameterString.concatSprintf("FD");


//***************************************************************
//***********    Beginning of fft noise calculatuion ************
//***************************************************************
            //set up the data log
            parameterString = "Noise,FFT,DC,Src,";
            parameterString.concatSprintf(rangeStringArray[rangeIndex]);
            parameterString.concatSprintf("FD");
            parameterRangeNum=rangeIndex+1;
            pDlog->DefineParameter( "DS_NF", parameterRangeNum, sourceNoiseTarget, "V", between, sourceNoiseLowerLimit, sourceNoiseUpperLimit,parameterString, "DiagSignalName1");

            //Acquire Mode
            //set the sampling parameters 
            beforeDelay =0;
            sampleSize =65536;
            average =sampleSize;      
            noofAverages=1;     
            betweenDelay = (average+beforeDelay)*1.04;
            sampleSize=noofAverages*average;
            beforeDelay = beforeDelay * 1e-6;  
            betweenDelay = betweenDelay * 1e-6;

            pDlog->BreakWhenSelected("set FPGA heater control reg to 1B00 ");

            pDctmDriver->SetDCMsrCapture (Test_SlotNum, Test_ChanNum, noofAverages, DCTM_DMSR_CAPTURE_MODE_ACQUIRE,average,beforeDelay);    
            pDctmDriver->StartDCMsr(Test_SlotNum, Test_ChanNum, SYNCBUS_LINE_DISABLED,noofAverages,2.0e-6);//noofaverages here is no of triggers       
            pDctmDriver->WaitWithSlotWrite(100, Test_SlotNum);
            pDctmDriver->GenerateDCSelfTestTriggers(Test_SlotNum,Test_ChanNum);
            pDctmDriver->ReadDCMsrCapture(Test_SlotNum, Test_ChanNum,&gs_highMeterArray[0],&gs_lowMeterArray[0],&gs_sourceValRet[0],1.0,&overrange[0]);
            pDctmDriver->StopDCMsr( Test_SlotNum, Test_ChanNum);
            for (short flag = 0 ; flag < 4 ; flag++)
                if (overrange[flag])
                {  
                   sprintf( mtrErrStr,"Fail: Meter Over Range, %s,Slot %i, Chan %i, Test %s,  Parameter %s \n", overLoadStr[flag],Test_SlotNum, Test_ChanNum, Test_Name.getSafeString(), Parameter_Name.getSafeString() );
                   dlogF.printf(mtrErrStr);
                   rtnBool=true;    
                   meterOverRange = true;
                }
                   
            double floatArray[66000];
            double offset;
            double FFTNoise=0;

            //set the noise test band
            int startNoiseFreq=1;//hz
            int stopNoiseFreq=100000;//hz
            int startNoiseFreqBin=int((double)startNoiseFreq/(980000.0/(double)sampleSize));
            int stopNoiseFreqBin=int(double(stopNoiseFreq)/(980000.0/double(sampleSize)));
            EVM_SineCosinePair FFTCosineSine[66000];
//            EVM_SineCosineMag  FFTCosineSineMag[66000];

            for (unsigned int n = 0;n < sampleSize; n++)
                floatArray[n]=gs_highMeterArray[n]; 
            //remove DC
            offset = EVM_AveArray(floatArray,sampleSize);
            for (unsigned int n = 0;n < sampleSize; n++)
                floatArray[n]=gs_highMeterArray[n] - offset; 

            EVM_FFT (FFTCosineSine, floatArray, sampleSize);
            FFTNoise=0;
            for ( int n = startNoiseFreqBin;n < stopNoiseFreqBin; n++)
                FFTNoise= FFTNoise + ((FFTCosineSine[n].Cosine/(sqrt(2.0)*double(sampleSize))) * (FFTCosineSine[n].Cosine/(sqrt(2.0)*double(sampleSize))) 
                                      + (FFTCosineSine[n].Sine/(sqrt(2.0)*double(sampleSize))) * (FFTCosineSine[n].Sine/(sqrt(2.0)*double(sampleSize))));
            FFTNoise= sqrt(FFTNoise); 

            // Source Noise -------------------1----------------------
            parameterString = "Noise,Diff,WideBand,DC,Src,";
            parameterString.concatSprintf(rangeStringArray[rangeIndex]);
            parameterString.concatSprintf("FD");
            parameterRangeNum=rangeIndex+1;
            pDlog->DefineParameter( "DS_DNW", parameterRangeNum, sourceNoiseTarget, "V", between, -sourceNoiseWBDiffLimitArray[rangeIndex], sourceNoiseWBDiffLimitArray[rangeIndex],parameterString, "DiagSignalName1");
            // Dlog the data
            dlgBool = pDlog->DataLogParameterAndBreakOnFail(FFTNoise, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            rtnBool &= dlgBool;

            // Source Noise Density  -------------------2----------------------
            parameterString = "Noise Density,Diff,WideBandDC,Src,";
            parameterString.concatSprintf(rangeStringArray[rangeIndex]);
            parameterString.concatSprintf("FD");
            parameterRangeNum=rangeIndex+1;
            pDlog->DefineParameter( "DS_DNDW", parameterRangeNum, sourceNoiseTarget, "V", between, -sourceNoiseDensityWBDiffLimitArray[rangeIndex], sourceNoiseDensityWBDiffLimitArray[rangeIndex],parameterString, "DiagSignalName1");
            // Dlog the data
            double noisedensity =FFTNoise/sqrt(fabs(double(stopNoiseFreq)-double(startNoiseFreq)));
            dlgBool = pDlog->DataLogParameterAndBreakOnFail(noisedensity, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            rtnBool &= dlgBool;
            //end of fft noise calculation 


            //rms calculation
            sourceAverage=ArrayRemoveDC(&gs_highMeterArray[0],sampleSize);
            rangeString="";
            rangeString.concatSprintf( " Average (Range %d)\n High Meter Average = %lfV \n",rangeIndex+1,sourceAverage);
            pDlog->BreakWhenSelected(rangeString);

            //get the rms noise
            sourceRMSNoise=ArrayRMS(&gs_highMeterArray[0],sampleSize);
            rangeString="";
            rangeString.concatSprintf( " RMS Noise (Range %d)\n High Meter RMS Noise = %lfV \n High Meter RMS Noise = %lfV",rangeIndex+1,sourceRMSNoise);
            pDlog->BreakWhenSelected(rangeString);

            if (EnableNoisePlots == true)
            {
                //sampleFreq = (int)(1/betweenDelay*0.98);  
                sampleFreq=980000;
                numOfPlots =4;

                sprintf(plotTitle, "Source Noise. Board S/N : %d. %s. Sampling Rate:%ldHz. # of Samples:%d", DctmBoardSerialNumber,&rangeStringArray[rangeIndex],sampleFreq,sampleSize);

                plotNames[0]= (char*)"Ch 1 Source(FD)"; 
                plotNames[1]= (char*)"Ch 2 Source(FD)"; 
                plotNames[2]= (char*)"Ch 3 Source(FD)"; 
                plotNames[3]= (char*)"Ch 4 Source(FD)"; 

                for ( unsigned int n = 0;  n < sampleSize ;  n++ )
                {
                    gs_dataArraySrc[n][rangeIndex][Test_ChanNum-1] =gs_highMeterArray[n];
                }    
                //1.375V Range
                if ((UserSelected_ChannelNums == 0) && (Test_ChanNum ==4) && (rangeIndex == 0))
                {
                    for ( unsigned int n = 0;  n < sampleSize ;  n++ )
                        for ( unsigned int chan = 0;  chan < 4 ;  chan++ )
                            gs_plotArray[n][chan] = gs_dataArraySrc[n][0][chan];
                    sprintf(plotTitle, "Source Noise. Board S/N : %d. %s. Sampling Rate:%ldHz. # of Samples:%d", DctmBoardSerialNumber,"1.375V Range",sampleFreq,sampleSize);
                    pPlot->PlotFFTData(true,true,fileName,plotTitle,plotNames,gs_plotArray,numOfPlots,sampleSize,sampleFreq);
                }
                //2.75V Range
                if ((UserSelected_ChannelNums == 0) && (Test_ChanNum ==4) && (rangeIndex == 1))
                {
                    for ( unsigned int n = 0;  n < sampleSize ;  n++ )
                        for ( unsigned int chan = 0;  chan < 4 ;  chan++ )
                            gs_plotArray[n][chan] = gs_dataArraySrc[n][1][chan];
                    sprintf(plotTitle, "Source Noise. Board S/N : %d. %s. Sampling Rate:%ldHz. # of Samples:%d", DctmBoardSerialNumber,"2.75V Range",sampleFreq,sampleSize);
                    pPlot->PlotFFTData(true,true,fileName,plotTitle,plotNames,gs_plotArray,numOfPlots,sampleSize,sampleFreq);
                }
                //5.5V Range
                if ((UserSelected_ChannelNums == 0) && (Test_ChanNum ==4) && (rangeIndex == 2))
                {
                    for ( unsigned int n = 0;  n < sampleSize ;  n++ )
                        for ( unsigned int chan = 0;  chan < 4 ;  chan++ )
                            gs_plotArray[n][chan] = gs_dataArraySrc[n][2][chan];

                    sprintf(plotTitle, "Source Noise. Board S/N : %d. %s. Sampling Rate:%ldHz. # of Samples:%d", DctmBoardSerialNumber,"5.5V Range",sampleFreq,sampleSize);
                    pPlot->PlotFFTData(true,true,fileName,plotTitle,plotNames,gs_plotArray,numOfPlots,sampleSize,sampleFreq);
                }
                //11V Range
                if ((UserSelected_ChannelNums == 0) && (Test_ChanNum ==4) && (rangeIndex == 3))
                {
                    for ( unsigned int n = 0;  n < sampleSize ;  n++ )
                        for ( unsigned int m = 0;  m < 4 ;  m++ )
                            gs_plotArray[n][m] = gs_dataArraySrc[n][3][m];
                    sprintf(plotTitle, "Source Noise. Board S/N : %d. %s. Sampling Rate:%ldHz. # of Samples:%d", DctmBoardSerialNumber,"11V Range",sampleFreq,sampleSize);
                    pPlot->PlotFFTData(true,true,fileName,plotTitle,plotNames,gs_plotArray,numOfPlots,sampleSize,sampleFreq);
                }
            pDlog->BreakWhenSelected("Check FPGA Heter Reg = 1B00");
            }//end of enabled plot

/****************************************************************************/
/*****************          Pseudo Differential Noise      ******************/
/****************************************************************************/
            parameterString = "Noise,Psuedo,WideBand,Src,";
            parameterString.concatSprintf(rangeStringArray[rangeIndex]);
            parameterString.concatSprintf("PD");
            parameterRangeNum=rangeIndex+1;
            pDlog->DefineParameter( "DS_PNW", parameterRangeNum, sourceNoiseTarget, "V", between, -sourceNoiseWBPseudoLimitArray[rangeIndex], sourceNoiseWBPseudoLimitArray[rangeIndex],parameterString, "DiagSignalName1");
 

            // Set DC source to Pseudo
            pDctmDriver->SetDCSrcDiffMode(Test_SlotNum, Test_ChanNum, DCTM_DSRC_DIFF_MODE_PSEUDO);

            //***************************************************************
            //***********    Beginning of noise calculatuion ************
            //***************************************************************
            //set up the data log
            parameterString = "Noise,FFT,DC,Src,";
            parameterString.concatSprintf(rangeStringArray[rangeIndex]);
            parameterString.concatSprintf("PD");
            parameterRangeNum=rangeIndex+1;
            pDlog->DefineParameter( "DS_NF", parameterRangeNum, sourceNoiseTarget, "V", between, sourceNoiseLowerLimit, sourceNoiseUpperLimit,parameterString, "DiagSignalName1");

            //Acquire Mode
            //set the sampling parameters 
            beforeDelay =0;
            sampleSize =65536;
            average =sampleSize;      
            noofAverages=1;     
            betweenDelay = (average+beforeDelay)*1.04;
            sampleSize=noofAverages*average;
            beforeDelay = beforeDelay * 1e-6;  
            betweenDelay = betweenDelay * 1e-6;

            pDctmDriver->SetDCMsrCapture (Test_SlotNum, Test_ChanNum, noofAverages, DCTM_DMSR_CAPTURE_MODE_ACQUIRE,average,beforeDelay);    
            pDctmDriver->StartDCMsr(Test_SlotNum, Test_ChanNum, SYNCBUS_LINE_DISABLED,noofAverages,2.0e-6);//noofaverages here is no of triggers       
            pDctmDriver->WaitWithSlotWrite(100, Test_SlotNum);
            pDctmDriver->GenerateDCSelfTestTriggers(Test_SlotNum,Test_ChanNum);
            pDctmDriver->ReadDCMsrCapture(Test_SlotNum, Test_ChanNum,&gs_highMeterArray[0],&gs_lowMeterArray[0],&gs_sourceValRet[0],1.0,&overrange[0]);
            pDctmDriver->StopDCMsr( Test_SlotNum, Test_ChanNum);
            for (short flag = 0 ; flag < 4 ; flag++)
                if (overrange[flag])
                {  
                   sprintf( mtrErrStr,"Fail: Meter Over Range, %s,Slot %i, Chan %i, Test %s,  Parameter %s \n", overLoadStr[flag],Test_SlotNum, Test_ChanNum, Test_Name.getSafeString(), Parameter_Name.getSafeString() );
                   dlogF.printf(mtrErrStr);
                   rtnBool=true;    
                   meterOverRange = true;
                }
            for (unsigned int n = 0;n < sampleSize; n++)
                floatArray[n]=gs_highMeterArray[n]; 
            //remove DC
            offset = EVM_AveArray(floatArray,sampleSize);
            for (unsigned int n = 0;n < sampleSize; n++)
                floatArray[n]=gs_highMeterArray[n] -offset; 
            //do fft
            EVM_FFT (FFTCosineSine, floatArray, sampleSize);
            FFTNoise=0;
            for ( int n = startNoiseFreqBin;n < stopNoiseFreqBin; n++)
                FFTNoise= FFTNoise + ((FFTCosineSine[n].Cosine/(sqrt(2.0)*double(sampleSize))) * (FFTCosineSine[n].Cosine/(sqrt(2.0)*double(sampleSize))) 
                                      + (FFTCosineSine[n].Sine/(sqrt(2.0)*double(sampleSize))) * (FFTCosineSine[n].Sine/(sqrt(2.0)*double(sampleSize))));
            FFTNoise= sqrt(FFTNoise);

            // Pseudo Diff Source Noise  Density-------------------3----------------------
            parameterString = "Noise,Psuedo,WideBand,Src,";
            parameterString.concatSprintf(rangeStringArray[rangeIndex]);
            parameterString.concatSprintf("PD");
            parameterRangeNum=rangeIndex+1;
            pDlog->DefineParameter( "DS_PNW", parameterRangeNum, sourceNoiseTarget, "V", between, -sourceNoiseWBPseudoLimitArray[rangeIndex], sourceNoiseWBPseudoLimitArray[rangeIndex],parameterString, "DiagSignalName1");
            dlgBool = pDlog->DataLogParameterAndBreakOnFail(FFTNoise, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            rtnBool &= dlgBool;

            // Pseudo Diff Source Noise  Density-------------------4----------------------
            parameterString = "Noise Density,Psuedo,WideBand,Src,";
            parameterString.concatSprintf(rangeStringArray[rangeIndex]);
            parameterString.concatSprintf("PD");
            parameterRangeNum=rangeIndex+1;
            pDlog->DefineParameter( "DS_PNDW", parameterRangeNum, sourceNoiseTarget, "V", between, -sourceNoiseDensityWBPseudoLimitArray[rangeIndex], sourceNoiseDensityWBPseudoLimitArray[rangeIndex],parameterString, "DiagSignalName1");
            noisedensity =FFTNoise/sqrt(fabs(double(stopNoiseFreq)-double(startNoiseFreq)));
            dlgBool = pDlog->DataLogParameterAndBreakOnFail(noisedensity, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            rtnBool &= dlgBool;


 
/****************************************************************************/
/*****************          Low frequency noise      ************************/
/****************************************************************************/
            if (EnableLowFrequencyNoiseTest == true)
            {
                //set the sampling parameters 
                beforeDelay =10;    
                average =46990;      
                noofAverages=256;     
                betweenDelay = (average+beforeDelay)*1.04;
                sampleSize=noofAverages;
                beforeDelay = beforeDelay * 1e-6;  
                betweenDelay = betweenDelay * 1e-6;

                pDctmDriver->SetDCMsrCapture (Test_SlotNum, Test_ChanNum, noofAverages, DCTM_DMSR_CAPTURE_MODE_AVERAGE,average,beforeDelay);    
                pDctmDriver->StartDCMsr(Test_SlotNum, Test_ChanNum, SYNCBUS_LINE_DISABLED,noofAverages,betweenDelay);//noofaverages here is no of triggers       
				pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
                //and GO
                pDctmDriver->GenerateDCSelfTestTriggers(Test_SlotNum,Test_ChanNum);
                pDctmDriver->ReadDCMsrCapture(Test_SlotNum, Test_ChanNum,&gs_highMeterArray[0],&gs_lowMeterArray[0],&gs_sourceValRet[0],15.00,&overrange[0]);
                pDctmDriver->StopDCMsr( Test_SlotNum, Test_ChanNum);
                for (short flag = 0 ; flag < 4 ; flag++)
                if (overrange[flag])
                {  
                   sprintf( mtrErrStr,"Fail: Meter Over Range, %s,Slot %i, Chan %i, Test %s,  Parameter %s \n", overLoadStr[flag],Test_SlotNum, Test_ChanNum, Test_Name.getSafeString(), Parameter_Name.getSafeString() );
                   dlogF.printf(mtrErrStr);
                   rtnBool=true;    
                   meterOverRange = true;
                }
                rangeString="";
                rangeString.concatSprintf( " Data Read Back (Range %d)\n High Meter Array[0] = %lfV \n Low Meter Array[0] = %lfV",rangeIndex+1,gs_highMeterArray[0],gs_lowMeterArray[0] );
                pDlog->BreakWhenSelected(rangeString);

                //**********            for GNU plot     ************************
                if (EnableNoisePlots == true)
                {
                    sampleFreq = (int)(1/betweenDelay *0.98);  //adjusting for 980K sampling
                    numOfPlots =4;
                    sprintf(plotTitle, "Noise Spectrum. Board S/N : %d. %s. Sampling Rate:%ldHz. # of Samples:%d", DctmBoardSerialNumber,&rangeStringArray[rangeIndex],sampleFreq,sampleSize);

                    plotNames[0]= (char*)"Ch 1 Source(FD)"; 
                    plotNames[1]= (char*)"Ch 2 Source(FD)"; 
                    plotNames[2]= (char*)"Ch 3 Source(FD)"; 
                    plotNames[3]= (char*)"Ch 4 Source(FD)"; 

                    for ( unsigned int n = 0;  n < sampleSize ;  n++ )
                        gs_dataArrayLowFreqSrc[n][rangeIndex][Test_ChanNum-1] =gs_highMeterArray[n];
                    //1.375V Range
                    if ((UserSelected_ChannelNums == 0) && (Test_ChanNum ==4) && (rangeIndex == 0))
                    {
                        for ( unsigned int n = 0;  n < sampleSize ;  n++ )
                            for ( unsigned int chan = 0;  chan < 4 ;  chan++ )
                                gs_plotArray[n][chan] = gs_dataArrayLowFreqSrc[n][0][chan];
                        sprintf(plotTitle, "Source Noise. Board S/N : %d. %s. Sampling Rate:%ldHz. # of Samples:%d", DctmBoardSerialNumber,"Range1",sampleFreq,sampleSize);
                        pPlot->PlotFFTData(true,true,fileName,plotTitle,plotNames,gs_plotArray,numOfPlots,sampleSize,sampleFreq);
                    }
                    //2.75V Range
                    if ((UserSelected_ChannelNums == 0) && (Test_ChanNum ==4) && (rangeIndex == 1))
                    {
                        for ( unsigned int n = 0;  n < sampleSize ;  n++ )
                            for ( unsigned int chan = 0;  chan < 4 ;  chan++ )
                                gs_plotArray[n][chan] = gs_dataArrayLowFreqSrc[n][1][chan];
                        sprintf(plotTitle, "Source Noise. Board S/N : %d. %s. Sampling Rate:%ldHz. # of Samples:%d", DctmBoardSerialNumber,"Range2",sampleFreq,sampleSize);
                        pPlot->PlotFFTData(true,true,fileName,plotTitle,plotNames,gs_plotArray,numOfPlots,sampleSize,sampleFreq);
                    }
                    //5.5V Range
                    if ((UserSelected_ChannelNums == 0) && (Test_ChanNum ==4) && (rangeIndex == 2))
                    {
                        for ( unsigned int n = 0;  n < sampleSize ;  n++ )
                            for ( unsigned int chan = 0;  chan < 4 ;  chan++ )
                                gs_plotArray[n][chan] = gs_dataArrayLowFreqSrc[n][2][chan];

                        sprintf(plotTitle, "Source Noise. Board S/N : %d. %s. Sampling Rate:%ldHz. # of Samples:%d", DctmBoardSerialNumber,"Range3",sampleFreq,sampleSize);
                        pPlot->PlotFFTData(true,true,fileName,plotTitle,plotNames,gs_plotArray,numOfPlots,sampleSize,sampleFreq);
                    }
                    //11V Range
                    if ((UserSelected_ChannelNums == 0) && (Test_ChanNum ==4) && (rangeIndex == 3))
                    {
                        for ( unsigned int n = 0;  n < sampleSize ;  n++ )
                            for ( unsigned int m = 0;  m < 4 ;  m++ )
                                gs_plotArray[n][m] = gs_dataArrayLowFreqSrc[n][3][m];
                        sprintf(plotTitle, "Source Noise. Board S/N : %d. %s. Sampling Rate:%ldHz. # of Samples:%d", DctmBoardSerialNumber,"Range4",sampleFreq,sampleSize);
                        pPlot->PlotFFTData(true,true,fileName,plotTitle,plotNames,gs_plotArray,numOfPlots,sampleSize,sampleFreq);
                    }
                }//end of enabled plot

                //get the peak to peak noise
                sourcePKNoise = ArrayPeak_to_Peak(&gs_highMeterArray[0],sampleSize);
                rangeString="";
                rangeString.concatSprintf( " Peak Noise (Range %d)\n High Meter Peak Noise = %lfV \n",rangeIndex+1,sourcePKNoise );
                pDlog->BreakWhenSelected(rangeString);

                //remove the DC from array and return average and ac arrays
                sourceAverage=ArrayRemoveDC(&gs_highMeterArray[0],sampleSize);
                rangeString="";
                rangeString.concatSprintf( " Average (Range %d)\n High Meter Average = %lfV \n",rangeIndex+1,sourceAverage);
                pDlog->BreakWhenSelected(rangeString);

                //get the rms noise
                sourceRMSNoise=ArrayRMS(&gs_highMeterArray[0],sampleSize);
                rangeString="";
                rangeString.concatSprintf( " RMS Noise (Range %d)\n High Meter RMS Noise = %lfV \n High Meter RMS Noise = %lfV",rangeIndex+1,sourceRMSNoise);
                pDlog->BreakWhenSelected(rangeString);

                sourceNoiseLowerLimit = -0.000100;
                sourceNoiseUpperLimit = 0.000100;
                // Source Low Frequency Noise -------------------3----------------------
                parameterString = "Noise,Pseudo,LF,Src,";
                parameterString.concatSprintf(rangeStringArray[rangeIndex]);
                parameterString.concatSprintf("FD");    
                pDlog->DefineParameter( "DS_PNLF", parameterRangeNum, sourceNoiseTarget, "V", between, sourceNoiseLowerLimit, sourceNoiseUpperLimit,parameterString, "DiagSignalName1");

                // Dlog the data
                dlgBool = pDlog->DataLogParameterAndBreakOnFail( sourceRMSNoise, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                rtnBool &= dlgBool;

            } //End of low frequency test

            // Check each time through the loop to determine if the user has pressed Reset
            if ( HasUserRequestedReset()==true ) break;
        }//end for DC measure ranges

        if (meterOverRange == true)
        {
             pDlog->DefineParameter("DM_OR", 0, false, passfail, "Meter Over Range","TBD");
             dlgBool = pDlog->DataLogParameterAndBreakOnFail(meterOverRange);
             rtnBool &= dlgBool;
        }
        pDlog->DataLogTestEnd(rtnBool);
        //end added by mike collins

        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();
        pDctmDriver->SetDCDefault( Test_SlotNum, Test_ChanNum );
		pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
    } // end if( IsUserSelectedTest() )

    return( rtnBool );
} // dctm_ck::Differential_DCSourceNoise() */

//------------------------------------------------------------------------------
// Method: 			Differential_DCSourceSlewRateSettling
// Description:		
// Preconditions:   SetDefault()
//                  Test_ChanNum
//                  Test_SlotNum
//                  UserSelected_Enable_DCSourceSlewRateSettling
// Inputs:
// Return:
// Notes:
//------------------------------------------------------------------------------
bool dctm_ck::Differential_DCSourceSlewRateSettling()
{
    DiagCriteriaFlt dlogF;
    DiagCriteriaFlt dlogI;
    bool rtnBool = true;  // AND the dlogBool result with this for each parameter
    bool dlgBool = false; // true=pass from dlogF or dlogI between function
//    bool passBool = false; // pass/fail test result
    int parameterRangeNum = 1;
    int parameterRangeMax = 4;
//    double offsetV = 0.0;                               // Offset DAC voltage
    EV_String rangeString = "";
    EV_String descriptionString = "";                   // Parameter description used in pDlog->DefineParameter()
    EV_String breakString = "";                         // Break information used in pDlog->BreakWhenSelected()
    const int sampleSize = 100;                          // TODO num of samples. the loop time is not really affected by this.
    int sampleNum;                                      // sample index number
    double lowMeterArray[sampleSize];                   // returns the value of the source during meter read
    double highMeterArray[sampleSize];                  // returns the value of the source during meter read
    double lowMeterArrayD[sampleSize];                   // returns the value of the source during meter read
    double highMeterArrayD[sampleSize];                  // returns the value of the source during meter read
    double sourceValRet[sampleSize];                    // returns the value of the source during meter read
    double measureV[sampleSize];                        // returns the value of the source during meter read
    double measureZeroV = 0.0;                          // holds the value of the zero measure
    double slewRate;                                    // holds the value of the slew rate in V/us
    double measureDelay =0.0;                           // used to set meter delay in seconds
//    double sourceDelay =10.0;                           // used to set source start trigger delay in us
    double stepV = 1.0;                                 // source step voltage
    double startV = -0.5;                               // source start voltage
    double srcTargetV = stepV - startV;
//    double commonModeSlewRateTarget = 2.4;
//    double commonModeSRTolerance = 1.4;
    double settlingTimeTarget = 12.0;
    double tolerance;                                   // tolerance = 5ppm of FSRV
    double errorBand;                                   // error band = 10ppm of target Voltage
    int lastUnsettledSample = 0;                        // last unsettled sample index number
    double settlingTime;                                // holds the value of the settling time in us

    bool overrange[4]; 
    char mtrErrStr[1024];
    const char* overLoadStr[4] = {"High+", "High-", "Low+", "Low-"};




    // Connections for connecting the OVI to DC Source Differential Outputs
    static unsigned long long dctmSrcTestRelays = 
    DCTM_CONN_RELAY_DSDZ_GND     |
    DCTM_CONN_RELAY_DSHF_DSHS    |
    DCTM_CONN_RELAY_DSLF_DSLS    |
    DCTM_CONN_RELAY_DSLS_DMHD    |
    DCTM_CONN_RELAY_DSHS_DMLD    |
    DCTM_CONN_RELAY_DMHP_DMLP    |
    DCTM_CONN_RELAY_DMLP_GND;

    static unsigned long long dctmSrcTestRelaysHclbLow = 
    DCTM_CONN_RELAY_DMHP_DMLP    |
    DCTM_CONN_RELAY_DMLP_GND     |
    DCTM_CONN_RELAY_DSDZ_BDZ     |
    DCTM_CONN_RELAY_DSHF_DSHS    |
    DCTM_CONN_RELAY_DSLF_DSLS    |
    DCTM_CONN_RELAY_BMH_DMHD   |
 //DCTM_CONN_RELAY_BML_DMLD   |
 //DCTM_CONN_RELAY_DSHS_BHS   |
    DCTM_CONN_RELAY_DSLS_BLS   |
 //DCTM_CONN_RELAY_DSHF_BHF;
    DCTM_CONN_RELAY_DSLF_BLF;

     static unsigned long long dctmSrcTestRelaysHclbHigh = 
    DCTM_CONN_RELAY_DMHP_DMLP    |
    DCTM_CONN_RELAY_DMLP_GND     |
    DCTM_CONN_RELAY_DSDZ_BDZ     |
    DCTM_CONN_RELAY_DSHF_DSHS    |
    DCTM_CONN_RELAY_DSLF_DSLS    |
    //DCTM_CONN_RELAY_BMH_DMHD   |
 DCTM_CONN_RELAY_BML_DMLD   |
 DCTM_CONN_RELAY_DSHS_BHS   |
    //DCTM_CONN_RELAY_DSLS_BLS   |
 DCTM_CONN_RELAY_DSHF_BHF;
    //DCTM_CONN_RELAY_DSLF_BLF;

   


    static double srcSlewRateTarget[4] = { 0.625, 1.25, 2.5, 4.4 };
    static double srcSRTolerance[4] = { 0.4, 0.8, 1.6, 3.2 };
    static double srcRange[4] = { 1.375, 2.75, 5.5, 11.0 };
//    static double srcStart[4] = { -0.5, -1.0, -2.0, -4.0 };
//    static double srcStep[4] = { 1.0, 2.0, 4.0, 8.0 };

    //initalise arrays
    for ( int i = 0;  i < sampleSize;  i++ )
    {
        measureV[i] = 0;
        highMeterArray[i] = i;
        lowMeterArray[i] = 2*i;
    }


    pDlog->DefineTest( (char*)"Differential_DCSourceSlewRateSettling",  (char*)"912-1123-00F00", Test_SlotNum, Test_ChanNum, (char*)"_CHX", (char*)"_CH");

    if ( IsUserSelectedTest() )
    {
        pDlog->DataLogTestTitle();
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();

        // Intialize for the board being tested
        //pSbaDriver->BoardInit(SbaSlot);
        g_sync->syncBusInit(Test_SlotNum);
        pDctmDriver->SetDCDefault( Test_SlotNum, Test_ChanNum );
		if(g_sysPhx)
			pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);
		else
			pDctmDriver->WaitmSec(25);
        // Close Test Path relays
        int iterationNumber = 1, h=0;
        if ( ( ConnectionMode == BACKPLANEHCLB_MODE ) || ( ConnectionMode == BACKPLANEHCLB_MODE ) )
           iterationNumber = 2;
        for ( h=0; h < iterationNumber; h++ )
        {
            switch ( ConnectionMode )
            {
                case BACKPLANE_MODE:
                case BACKPLANEHCLB_MODE:
                    if ( h == 0 )
                    {
                        pDctmDriver->DisconnectDC( Test_SlotNum, Test_ChanNum, dctmSrcTestRelaysHclbLow);
                        pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, dctmSrcTestRelaysHclbHigh);
                    }
                    else
                    {
                        pDctmDriver->DisconnectDC( Test_SlotNum, Test_ChanNum, dctmSrcTestRelaysHclbHigh);
                        pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, dctmSrcTestRelaysHclbLow);
                    }
                    pConnections->connect_hclb_ACLoadBus( Test_SlotNum, Test_ChanNum );
                    break;
                case ONBOARD_MODE:
                default:
                    pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, dctmSrcTestRelays);
                    break;
            }
			if(g_sysPhx)
				pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
			else
				pDctmDriver->WaitmSec(1);

        // Set DC source to coarse DAC
        pDctmDriver->SetDCSrcDiffMode(Test_SlotNum, Test_ChanNum, DCTM_DSRC_DIFF_MODE_FULL);
        // Set DC source offset to  0.0V
        pDctmDriver->SetDCSrcOffset(Test_SlotNum, Test_ChanNum, 0.0);

        // Sets the stable source range in volts
        pDctmDriver->SetDCSrcRange (Test_SlotNum, Test_ChanNum, 11.0);

        // Set DC source offset to  0.0V
        pDctmDriver->SetDCSrcOutput(Test_SlotNum, Test_ChanNum, 0.0);

        //set DCTM measure range
        pDctmDriver->SetDCMsrRange (Test_SlotNum, Test_ChanNum, 11.0);

        //meter setup 
				if(g_sysPhx)
	pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
			else
				pDctmDriver->WaitmSec(10);

        pDctmDriver->SetDCMsrCapture(Test_SlotNum, Test_ChanNum, sampleSize, DCTM_DMSR_CAPTURE_MODE_AVERAGE, 100, measureDelay);
        pDctmDriver->StartDCMsr(Test_SlotNum, Test_ChanNum, SYNCBUS_LINE_DISABLED, sampleSize, 101*1.03e-6);
        pDctmDriver->GenerateDCSelfTestTriggers(Test_SlotNum,Test_ChanNum);

        switch ( ConnectionMode )
        {
            case BACKPLANE_MODE:
            case BACKPLANEHCLB_MODE:
                if ( h == 0 )
                    pDctmDriver->ReadDCMsrCapture(Test_SlotNum, Test_ChanNum,&lowMeterArrayD[0],&highMeterArray[0],&sourceValRet[0],1.0,&overrange[0]);
                else 
                    pDctmDriver->ReadDCMsrCapture(Test_SlotNum, Test_ChanNum,&lowMeterArray[0],&highMeterArrayD[0],&sourceValRet[0],1.0,&overrange[0]);
                break;
            case ONBOARD_MODE:
            default:
                pDctmDriver->ReadDCMsrCapture(Test_SlotNum, Test_ChanNum,&lowMeterArray[0],&highMeterArray[0],&sourceValRet[0],1.0,&overrange[0]);
                break;
        }

				if(g_sysPhx)
        pDctmDriver->WaitWithSlotWrite(1 * 1000, Test_SlotNum);
			else
				pDctmDriver->WaitmSec(1);


        } // for hclb


        for (short flag = 0 ; flag < 4 ; flag++)
            if (overrange[flag])
            {  
               sprintf( mtrErrStr,"Fail: Meter Over Range, %s,Slot %i, Chan %i, Test %s,  Parameter %s \n", overLoadStr[flag],Test_SlotNum, Test_ChanNum, Test_Name.getSafeString(), Parameter_Name.getSafeString() );
               dlogF.printf(mtrErrStr);
               rtnBool=true;    
            }




        // Average zero Volt measurements
        for (sampleNum = 0; sampleNum < sampleSize; sampleNum++)
        {
            measureZeroV += highMeterArray[sampleNum] - lowMeterArray[sampleNum];
        }
        measureZeroV /= sampleSize;
        //dlogF.printf("measureZeroV = %f\n", measureZeroV);

        // Stop the capture
        pDctmDriver->StopDCMsr(Test_SlotNum, Test_ChanNum);

        //initalise arrays
        for ( int i = 0;  i < sampleSize;  i++ )
        {
            measureV[i] = 0;
            highMeterArray[i] = i;
            lowMeterArray[i] = 2*i;
            highMeterArrayD[i] = i;
            lowMeterArrayD[i] = 2*i;
        }

        ///////////////////////////// Stable Source ///////////////////////////////

        // TODO: maybe create an array of range names for dlog purposes
        for ( parameterRangeNum=1; parameterRangeNum<=parameterRangeMax; parameterRangeNum++)
        {
            // Only execute selected ranges
            if ( IsUserSelectedRange( parameterRangeNum )==false ) 
			{
				// set the start and step voltage as we go up in range
				startV = startV * 2;
				stepV = stepV * 2;
				continue;
			}

            for ( h=0; h < iterationNumber; h++ )
            {
              switch ( ConnectionMode )
              {
                  case BACKPLANE_MODE:
                  case BACKPLANEHCLB_MODE:
                      if ( h == 0 )
                      {
                          pDctmDriver->DisconnectDC( Test_SlotNum, Test_ChanNum, dctmSrcTestRelaysHclbLow);
                          pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, dctmSrcTestRelaysHclbHigh);
                      }
                      else
                      {
                          pDctmDriver->DisconnectDC( Test_SlotNum, Test_ChanNum, dctmSrcTestRelaysHclbHigh);
                          pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, dctmSrcTestRelaysHclbLow);
                      }
                      break;
                  case ONBOARD_MODE:
                  default:
                      break;
              }
            // Sets the stable source range in volts
            pDctmDriver->SetDCSrcRange (Test_SlotNum, Test_ChanNum, srcRange[parameterRangeNum-1]);

            // Set dc source signal generator
            pDctmDriver->SetDCSrcSignalGenerator (Test_SlotNum, Test_ChanNum, DCTM_DSRC_WAVEFORM_RAMP, startV, 1, stepV);

            // Start dc source after starting the measure
            pDctmDriver->StartDCSrc (Test_SlotNum, Test_ChanNum, SYNCBUS_LINE_1);

            breakString = "";
            breakString.concatSprintf( "Source in Full Differential mode: Range set to %fV, Start = %fV, Step = %fV.\n", srcRange[parameterRangeNum-1], startV, stepV );
            breakString.concatSprintf( " Before DCTM measument setup.\n" );
            pDlog->BreakWhenSelected( breakString.getSafeString() );

            // meter setup 
				if(g_sysPhx)
			pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
			else
				pDctmDriver->WaitmSec(10);


            pDctmDriver->SetDCMsrCapture (Test_SlotNum, Test_ChanNum, 1, DCTM_DMSR_CAPTURE_MODE_ACQUIRE, sampleSize, 0.0*measureDelay);
            pDctmDriver->StartDCMsr(Test_SlotNum, Test_ChanNum, SYNCBUS_LINE_1);       
 
            // Pulse appropriate CPU Trigger Register Bit
            //pSbaDriver->SyncBusCPUTrigger(SbaSlot, SYNCBUS_LINE_1);
			if(!g_sysPhx){
				g_sync->syncBusCPUTrigger(Test_SlotNum, SYNCBUS_LINE_1);
			}
			else
			{
				PhxXAdapterUtils::PhxWriteReg(0x204, Test_SlotNum, 0, 0x3000000);
				PhxXAdapterUtils::PhxReadReg(0x204, Test_SlotNum, 0); ///dummy read to ensure DCMsr is fully configured before event trigger
				PhxXAdapterUtils::PhxWriteReg(0x130, Test_SlotNum, 1, 0xaaaaaaaa);
				PhxXAdapterUtils::PhxWriteReg(0xd8, Test_SlotNum, 1, 0x10001);
			}


            breakString = "";
            breakString.concatSprintf( "Source in Full Differential mode: Range set to %fV, Start = %fV, Step = %fV.\n", srcRange[parameterRangeNum-1], startV, stepV );
            breakString.concatSprintf( " Before DCTM read capture.\n" );
            pDlog->BreakWhenSelected( breakString.getSafeString() );

            // Read back capture
            switch ( ConnectionMode )
            {
                case BACKPLANE_MODE:
                case BACKPLANEHCLB_MODE:
                    if ( h == 0 )
                       pDctmDriver->ReadDCMsrCapture(Test_SlotNum, Test_ChanNum,&lowMeterArrayD[0],&highMeterArray[0],&sourceValRet[0],1.0,&overrange[0]);
                    else 
                       pDctmDriver->ReadDCMsrCapture(Test_SlotNum, Test_ChanNum,&lowMeterArray[0],&highMeterArrayD[0],&sourceValRet[0],1.0,&overrange[0]);
                    break;
                case ONBOARD_MODE:
                default:
                    pDctmDriver->ReadDCMsrCapture(Test_SlotNum, Test_ChanNum,&lowMeterArray[0],&highMeterArray[0],&sourceValRet[0],1.0,&overrange[0]);
                    break;
            }
				if(g_sysPhx)
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
			else
				pDctmDriver->WaitmSec(1);



            }  // for HCLB



            for (short flag = 0 ; flag < 4 ; flag++)
                if (overrange[flag])
                {  
                   sprintf( mtrErrStr,"Fail: Meter Over Range, %s,Slot %i, Chan %i, Test %s,  Parameter %s \n", overLoadStr[flag],Test_SlotNum, Test_ChanNum, Test_Name.getSafeString(), Parameter_Name.getSafeString() );
                   dlogF.printf(mtrErrStr);
                   rtnBool=true;    
                } 
      
            // calculate target and tolerance
            srcTargetV = 2 * (startV + stepV);
            tolerance = 0.01 * srcRange[parameterRangeNum-1];
            errorBand = 2 * 0.2 * srcTargetV;

            // Get the differential sample measurements
            for (sampleNum = 0; sampleNum < sampleSize; sampleNum++)
            {
                measureV[sampleNum] = highMeterArray[sampleNum] - lowMeterArray[sampleNum] - measureZeroV;

#if 0 //TODO: remove after debug
                // Define Flt Parameter -------------------1----------------------
                pDlog->DefineParameter( "DS_SMPDS", sampleNum + 1, srcTargetV, "V", between, 2*startV - tolerance, 2*stepV + tolerance, "Sample,Voltage,DC,Src,Diff,Source", "TBD");

                // Dlog Parameter
                dlgBool = pDlog->DataLogParameterAndBreakOnFail( measureV[sampleNum], EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                rtnBool &= dlgBool;
#endif

            }

            // Find the slew rate
            for (sampleNum = 0; sampleNum < sampleSize; sampleNum++)
            {
                if ((measureV[sampleNum] > 0.0) && (sampleNum > 0))
                {
                    // Define Flt Parameter -------------------1----------------------
                    pDlog->DefineParameter( "DS_SRDS", parameterRangeNum, srcSlewRateTarget[parameterRangeNum-1], "V/us", between, srcSlewRateTarget[parameterRangeNum-1] - srcSRTolerance[parameterRangeNum-1], srcSlewRateTarget[parameterRangeNum - 1] + srcSRTolerance[parameterRangeNum-1], "Slew,Rate,DC,Src,Diff,Source", "TBD");

                    slewRate = (measureV[sampleNum] - measureV[sampleNum - 1]) / 1.02; // divided by (numberOfSamplesBetweenMeasurements * 1.02) us between pulses

                    // Dlog Parameter
                    dlgBool = pDlog->DataLogParameterAndBreakOnFail( slewRate, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                    rtnBool &= dlgBool;
                    break;

                }
            }

            // Find the slew rate
            for (sampleNum = 0; sampleNum < sampleSize; sampleNum++)
            {
                // Find first settled sample
                if ( (measureV[sampleNum] > (srcTargetV + errorBand/2)) || (measureV[sampleNum] < (srcTargetV - errorBand/2)) )
                {
                    lastUnsettledSample = sampleNum;
                }
            }

            // Define Flt Parameter -------------------2----------------------
            pDlog->DefineParameter( "DS_STDS", parameterRangeNum, settlingTimeTarget*1e-6, "S", between, -(settlingTimeTarget + 0.3)*1e-6, (settlingTimeTarget + 0.3)*1e-6, "Settling,Time,DC,Src,Diff,Source", "TBD");

            if ((measureV[sampleNum] > 0) && (lastUnsettledSample < sampleSize))
            {
                settlingTime = (double)(lastUnsettledSample + 1) / 1.02;
            }
            else
            {
                settlingTime = (double)(lastUnsettledSample / 1.02);
            }

            // Dlog Parameter
            dlgBool = pDlog->DataLogParameterAndBreakOnFail( settlingTime*1e-6, EngNotFormat, 5, DCV::DLOG_SCALE_MICRO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            rtnBool &= dlgBool;

            breakString = "";
            breakString.concatSprintf( "Source in Full Differential mode: Range set to %fV, Start = %V, Step = %fV.\n", srcRange[parameterRangeNum-1], startV, stepV );
            breakString.concatSprintf( " DCTM measument %f, Test limit %fV +/- %fV.\n", measureV[sampleNum], srcTargetV, tolerance );
            pDlog->BreakWhenSelected( breakString.getSafeString() );

            // set the start and step voltage as we go up in range
            startV = startV * 2;
            stepV = stepV * 2;

            // Stop the capture
            pDctmDriver->StopDCSrc(Test_SlotNum, Test_ChanNum);
            pDctmDriver->StopDCMsr(Test_SlotNum, Test_ChanNum);

            
            // Check each time through the loop to determine if the user has pressed Reset
            if ( HasUserRequestedReset()==true ) break;
        }// for parameterRangeNum

        ///////////////////////////// Common-Mode Source ///////////////////////////////
#if 0 // TODO Common Mode
        // initalise arrays
        for ( int i = 0;  i < sampleSize;  i++ )
        {
            measureV[i] = 0;
            highMeterArray[i]=i;
            lowMeterArray[i]=2*i;
        }

        // Set the start and step voltage
        startV = - 5.0 ;
        stepV = 10.0;

        // Set DC source output to  0.0V
        pDctmDriver->SetDCSrcOutput(Test_SlotNum, Test_ChanNum, 0.0);

        // Set DC source offset to startV
        pDctmDriver->SetDCSrcOffset(Test_SlotNum, Test_ChanNum, startV);

        // meter setup 
		pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
        pDctmDriver->SetDCMsrCapture (Test_SlotNum, Test_ChanNum, 1, DCTM_DMSR_CAPTURE_MODE_ACQUIRE, sampleSize, 0.0*measureDelay);
        pDctmDriver->StartDCMsr(Test_SlotNum, Test_ChanNum, SYNCBUS_LINE_1);       

        // Set DC source offset to  0.0V
        pDctmDriver->SetDCSrcOffset(Test_SlotNum, Test_ChanNum, stepV + startV);

        // Pulse appropriate CPU Trigger Register Bit
        //pSbaDriver->SyncBusCPUTrigger(SbaSlot, SYNCBUS_LINE_1);
        g_sync->syncBusCPUTrigger(Test_SlotNum, SYNCBUS_LINE_1);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        breakString = "";
        breakString.concatSprintf( "Common mode source in Full Differential mode: Start = %fV, Step = %fV.\n", startV, stepV );
        breakString.concatSprintf( " Before DCTM read capture.\n" );
        pDlog->BreakWhenSelected( breakString.getSafeString() );

        // Read back capture
        pDctmDriver->ReadDCMsrCapture(Test_SlotNum, Test_ChanNum,&lowMeterArray[0],&highMeterArray[0],&sourceValRet[0],1.0,&overrange[0]);
        for (short flag = 0 ; flag < 4 ; flag++)
            if (overrange[flag])
            {  
               sprintf( mtrErrStr,"Fail: Meter Over Range, %s,Slot %i, Chan %i, Test %s,  Parameter %s \n", overLoadStr[flag],Test_SlotNum, Test_ChanNum, Test_Name.getSafeString(), Parameter_Name.getSafeString() );
               dlogF.printf(mtrErrStr);
               rtnBool=true;    
            }
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // calculate target and tolerance
        srcTargetV = (startV + stepV);
        tolerance = 0.01 * 11.0;
        errorBand = 2*0.10 * srcTargetV;

        // Get the differential sample measurements
        for (sampleNum = 0; sampleNum < sampleSize; sampleNum++)
        {
            measureV[sampleNum] = highMeterArray[sampleNum] - measureZeroV;

#if 0 //TODO: remove after debug
            // Define Flt Parameter -------------------1----------------------
            pDlog->DefineParameter( "DS_SMPDO", sampleNum + 1, srcTargetV, "V", between, 2*startV - tolerance, 2*stepV + tolerance, "Sample,DC,Src,Diff,Offset", "TBD");

            // Dlog Parameter
            dlgBool = pDlog->DataLogParameterAndBreakOnFail( measureV[sampleNum], EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            rtnBool &= dlgBool;
#endif

        }

        // Find the slew rate
        for (sampleNum = 0; sampleNum < sampleSize; sampleNum++)
        {
            if ((measureV[sampleNum] > 0.0) && (sampleNum > 0))
            {
                // Define Flt Parameter -------------------1----------------------
                pDlog->DefineParameter( "DS_SRDO", parameterRangeNum, commonModeSlewRateTarget, "V/us", above, commonModeSlewRateTarget - commonModeSRTolerance, commonModeSlewRateTarget + commonModeSRTolerance, "Slew,Rate,DC,Src,Diff,Offset", "TBD");

                slewRate = (measureV[sampleNum] - measureV[sampleNum - 1]) / 1.02;

                // Dlog Parameter
                dlgBool = pDlog->DataLogParameterAndBreakOnFail( slewRate, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                rtnBool &= dlgBool;
                break;

            }
        }

        // Find the slew rate
        for (sampleNum = 0; sampleNum < sampleSize; sampleNum++)
        {
            // Find first settled sample
            if ( (measureV[sampleNum] > (srcTargetV + errorBand/2)) || (measureV[sampleNum] < (srcTargetV - errorBand/2)) )
            {
                lastUnsettledSample = sampleNum;
            }
        }

        // Define Flt Parameter -------------------2----------------------
        pDlog->DefineParameter( "DS_STDO", parameterRangeNum, settlingTimeTarget, "us", below, settlingTimeTarget - 0.3, settlingTimeTarget + 0.3, "SettlingTime,DC,Src,Diff,Offset", "TBD");

        if ((measureV[sampleNum] > 0) && (lastUnsettledSample < sampleSize))
        {
            settlingTime = (lastUnsettledSample + 1) / 1.02;
        }
        else
        {
            settlingTime = lastUnsettledSample / 1.02;
        }

        // Dlog Parameter
        dlgBool = pDlog->DataLogParameterAndBreakOnFail( settlingTime, FloatFormat, 5); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
        rtnBool &= dlgBool;

        breakString = "";
        breakString.concatSprintf( "Common mode source in Full Differential mode:  Start = %V, Step = %fV.\n", startV, stepV );
        breakString.concatSprintf( " DCTM measument %f, Test limit %fV +/- %fV.\n", measureV[sampleNum], srcTargetV, tolerance );
        pDlog->BreakWhenSelected( breakString.getSafeString() );

        // Stop the capture
        pDctmDriver->StopDCMsr(Test_SlotNum, Test_ChanNum);
#endif // TODO Common Mode

        pDlog->DataLogTestEnd(rtnBool);

        // Return the Board to the Init Condition
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();
        pDctmDriver->SetDCDefault( Test_SlotNum, Test_ChanNum );
        //pSbaDriver->BoardInit(SbaSlot);
        g_sync->syncBusInit(Test_SlotNum);
				if(g_sysPhx)
		pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);
			else
				pDctmDriver->WaitmSec(25);


        // Reconnect THCTL to SyncBus
        if(g_sysPhx)
        {
            PhxXAdapterUtils::PhxWriteReg(0x204, Test_SlotNum, 0, 0x02000000);
            PhxXAdapterUtils::PhxWriteReg(0x130, Test_SlotNum, 1, 0x88888888);
        }
    } // end if( IsUserSelectedTest() )

    return( rtnBool );
} // dctm_ck::Differential_DCSourceSlewRateSettling() */

//------------------------------------------------------------------------------
// Method: 			Differential_DCSourceBuckRefDac
// Description:	    Checks the DC Source Buck Reference DAC part of the circuit	
// Preconditions:   SetDefault()
//                  Test_ChanNum
//                  Test_SlotNum
//                  UserSelected_Enable_DCSourceBuckRefDac
// Inputs:
// Return:
// Notes:
//------------------------------------------------------------------------------
bool dctm_ck::Differential_DCSourceBuckRefDac()
{
    DiagCriteriaFlt dlogF;
    DiagCriteriaFlt dlogI;
    bool rtnBool = true;                             // AND the dlogBool result with this for each parameter
    bool dlgBool = false;                            // true=pass from dlogF or dlogI between function
//    bool passBool = false;                           // pass/fail test result
    int parameterRangeNum = 1;
    int parameterRangeMax = 4;
//    double offsetV = 0.0;                               // Offset DAC voltage
    double measureOviV;                                 // measured OVI voltage
    double measureOviV1;                                // measured OVI voltage
    double measureOviV2;                                // measured OVI voltage
    EV_String rangeString = "";
    EV_String descriptionString = "";                   // Parameter description used in pDlog->DefineParameter()
    EV_String breakString = "";                         // Break information used in pDlog->BreakWhenSelected()
    double tolerance;                                   // tolerance = OVI_measure_acurracy + 5ppm of FSRV
    //UINT oviChannel;
    UINT pmuChannel;

    // Setup local variables for the DcvPmu
    const DcvPmu::PmuInfo *pmu_info = g_pmu->get_pmu_info();
    UINT PMU_CHAN1 = pmu_info->first_channel_num;

    // Connections for connecting the OVI to DC Source Differential Outputs
    static unsigned long long dctmSrcTestRelaysOnBoard = 
    DCTM_CONN_RELAY_DSDZ_GND     |
    DCTM_CONN_RELAY_DSHF_DSHS    |
    DCTM_CONN_RELAY_DSLF_DSLS    |
    //DCTM_CONN_RELAY_HPML_DMLD    |
    //DCTM_CONN_RELAY_DSLS_DMHD    |
    DCTM_CONN_RELAY_BRD_HPML_GND |
    DCTM_CONN_RELAY_BRD_CAL_HPMH |
    DCTM_CONN_RELAY_BRD_CAL_HPML |
    DCTM_CONN_RELAY_BRD_34401_FH |
    DCTM_CONN_RELAY_BRD_34401_FL;

    static unsigned long long dctmSrcHiRelaysOnBoard = 
    //DCTM_CONN_RELAY_BRD_CAL_HPMH |
    DCTM_CONN_RELAY_HPMH_DSHS;

    static unsigned long long dctmSrcLoRelaysOnBoard = 
    //DCTM_CONN_RELAY_BRD_CAL_HPMH |
    DCTM_CONN_RELAY_HPMH_DMHD    |
    DCTM_CONN_RELAY_DSLS_DMHD;

    static unsigned long long dctmSrcTestRelaysHclb = 
    DCTM_CONN_RELAY_DSDZ_GND     |
    DCTM_CONN_RELAY_DSHF_DSHS    |
    DCTM_CONN_RELAY_DSLF_DSLS; 
    
    static unsigned long long dctmSrcHiRelaysHclb = 
    DCTM_CONN_RELAY_DSHS_BHS;

    static unsigned long long dctmSrcLoRelaysHclb = 
    DCTM_CONN_RELAY_DSLS_BLS;

    unsigned long long dctmSrcTestRelays, dctmSrcHiRelays, dctmSrcLoRelays;


    static double srcRange[4] = { 1.375, 2.75, 5.5, 11.0 };
    static double srcPosTarget[4] = { 1.408, 2.816, 5.633, 11.265 };
    static double srcNegTarget[4] = { -1.408, -2.816, -5.633, -11.265 };
//    static double srcFineTarget = 0.104;
    int posFsvDacCode = 0xFFFF;     // 16 bit DAC code for positive full scale voltage
    int midSvDacCode = 0x8000;      // 16 bit DAC code for mid scale voltage
    int negFsvDacCode  = 0x0000;    // 16 bit DAC code for negative full scale voltage



    pDlog->DefineTest( (char*)"Differential_DCSourceBuckRefDac",  (char*)"912-1123-00F00", Test_SlotNum, Test_ChanNum, (char*)"_CHX", (char*)"_CH");

    if ( IsUserSelectedTest() )
    {
        pDlog->DataLogTestTitle();
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();
		//Connect DVM
		g_dcv_meter->ConnectDVMVoltage(Test_SlotNum);
        // Intialize for the board being tested
        //pOviDriver->BoardInit(OviSlot);
        g_pmu->init(Test_SlotNum);
        //pSbaDriver->BoardInit(SbaSlot);
        pDctmDriver->SetDCDefault( Test_SlotNum, Test_ChanNum );
		pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);

        // Close Test Path relays
        switch ( ConnectionMode )
        {
            case BACKPLANE_MODE:
            case BACKPLANEHCLB_MODE:
               //oviChannel = OVI_CHAN7;
               pmuChannel = PMU_CHAN1;
               dctmSrcTestRelays = dctmSrcTestRelaysHclb;
               dctmSrcHiRelays = dctmSrcHiRelaysHclb;
               dctmSrcLoRelays = dctmSrcLoRelaysHclb;
               break;
            case ONBOARD_MODE:
            default:
               //oviChannel = OVI_CHAN1;
               pmuChannel = PMU_CHAN1;
               dctmSrcTestRelays = dctmSrcTestRelaysOnBoard;
               dctmSrcHiRelays = dctmSrcHiRelaysOnBoard;
               dctmSrcLoRelays = dctmSrcLoRelaysOnBoard;
               break;
        }
		if (g_sysPhx && BACKPLANE_MODE !=  ConnectionMode && BACKPLANEHCLB_MODE !=  ConnectionMode) {
			pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, dctmSrcTestRelays & ~(DCTM_CONN_RELAY_BRD_34401_FH | DCTM_CONN_RELAY_BRD_34401_FL));
			PhxXAdapterUtils::controlXAdapterCalRelays(Test_SlotNum,
					true, // force_hi
					false, // sense_hi
					true, // force_low
					false, // sense_low
					false // guard_hi
					);
		} else {
			pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, dctmSrcTestRelays);
		}
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
        {
            pConnections->connect_hclb_DCLoadBus(Test_SlotNum, Test_ChanNum);
        }
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Set DC source to Buck DAC and Full Differential Mode
        pDctmDriver->SetDCSrcBuckRefMode(Test_SlotNum, Test_ChanNum, DCTM_DSRC_BUCK_REF_MODE_ON);
        pDctmDriver->SetDCSrcDiffMode(Test_SlotNum, Test_ChanNum, DCTM_DSRC_DIFF_MODE_FULL);
        pDctmDriver->SetDCSrcOffsetToGround (Test_SlotNum, Test_ChanNum);

        // select coarse/fine DAC data from fpga register B0 or B1
        pDctmDriver->WriteRegister(Test_SlotNum, Test_ChanNum, (unsigned short)0xAB, (unsigned short)0x8000);

        // Sets the stable source output to 0.0 volts
        pDctmDriver->SetDCSrcDAC( Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_COARSE, midSvDacCode/2);
        pDctmDriver->SetDCSrcDAC( Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_FINE, midSvDacCode);
        pDctmDriver->SetDCSrcBuckRefDAC( Test_SlotNum, midSvDacCode);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Connect OVI Ch1 Force and Sense to Cal Bus
        if ( ConnectionMode == ONBOARD_MODE )
            //pOviDriver->SetRelays(OviSlot, oviChannel, OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);
            g_pmu->close_relay_cal_bus(Test_SlotNum, pmuChannel);
        else 
            //pOviDriver->Connect(OviSlot, oviChannel, OVI_LOCAL);
            g_pmu->connect_force(Test_SlotNum, pmuChannel);
        //pOviDriver->ConnectLocalGroundSense(OviSlot, OVI_RELAY_CLOSE);
        g_pmu->close_local_ground_sense(Test_SlotNum);
		pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

        // Set Ovi test current to 0.0mA with +/-12.0V clamp
        //pOviDriver->SetCurrent(OviSlot, oviChannel, 0.0 mA, 12.0, -12.0, OVI_RANGE_5MA);
        g_pmu->force(Test_SlotNum, pmuChannel, 12.0, 12.0, 0.0e-3, 5.0e-3, DcvPmu::ForceCurrent);
        //pOviDriver->GateOn(OviSlot, oviChannel);
        g_pmu->gate_on(Test_SlotNum, pmuChannel);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // TODO: maybe create an array of range names for dlog purposes
        for ( parameterRangeNum=1; parameterRangeNum<=parameterRangeMax; parameterRangeNum++)
        {
            // Only execute selected ranges
            if ( IsUserSelectedRange( parameterRangeNum )==false ) continue;

            // Sets the stable source range in volts
            pDctmDriver->SetDCSrcRange (Test_SlotNum, Test_ChanNum, srcRange[parameterRangeNum-1]);

            // tolerance = OVI_measure_acurracy + 0.5ppm of FSRV
            tolerance = 2 * (0.008 + 0.0005 * srcPosTarget[parameterRangeNum-1]) + 0.001 * srcPosTarget[parameterRangeNum-1];

            // Define Flt Parameter -------------------1----------------------
            pDlog->DefineParameter( "DS_PDBR", parameterRangeNum, srcPosTarget[parameterRangeNum-1], "V", between, srcPosTarget[parameterRangeNum-1] - tolerance, srcPosTarget[parameterRangeNum-1] + tolerance, "Pos,RngV,DC,Src,Diff,BuckRef", "TBD");

            // Connect OVI Ch1 to DC Source High 
            if ( ( ConnectionMode == BACKPLANE_MODE ) || ( ConnectionMode == BACKPLANEHCLB_MODE ) )
            {
                   //pOviDriver->GateOff(OviSlot, oviChannel);  // off OVI_CHAN8
                   g_pmu->gate_off(Test_SlotNum, pmuChannel);
                   //oviChannel = OVI_CHAN7;
                   pmuChannel = PMU_CHAN1;
                   //pOviDriver->Connect(OviSlot, oviChannel, OVI_LOCAL);
                   g_pmu->connect_force(Test_SlotNum, pmuChannel);
                   //pOviDriver->ConnectLocalGroundSense(OviSlot, OVI_RELAY_CLOSE);
                   g_pmu->close_local_ground_sense(Test_SlotNum);
					pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
                   // Set Ovi test current to 0.0mA with +/-12.0V clamp
                   //pOviDriver->SetCurrent(OviSlot, oviChannel, 0.0 mA, 12.0, -12.0, OVI_RANGE_5MA);
                   g_pmu->force(Test_SlotNum, pmuChannel, 12.0, 12.0, 0.0e-3, 5.0e-3, DcvPmu::ForceCurrent);
                   //pOviDriver->GateOn(OviSlot, oviChannel);
                   g_pmu->gate_on(Test_SlotNum, pmuChannel);
					pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
            }
            pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, dctmSrcHiRelays);
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

            // Set DC source output of Buck DAC
            pDctmDriver->SetDCSrcBuckRefDAC( Test_SlotNum, negFsvDacCode);
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

            // Measure DC Source High Voltage
            //measureOviV1 = pOviDriver->MeasureAverageVoltage(OviSlot, oviChannel, 100);
            g_pmu->set_measure_mode_voltage(Test_SlotNum, pmuChannel, 16.0);
            g_pmu->measure_average(Test_SlotNum, pmuChannel, 100, SAMPLE_PERIOD_MINIMUM, &measureOviV1);

            // Set DC source output of Buck DAC back to 0.0V
            pDctmDriver->SetDCSrcBuckRefDAC( Test_SlotNum, midSvDacCode);
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

            // Disconect OVI Ch1 from DC Source High
            pDctmDriver->DisconnectDC( Test_SlotNum, Test_ChanNum, dctmSrcHiRelays);
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

            // Connect OVI Ch1 to DC Source Low 
            if ( ( ConnectionMode == BACKPLANE_MODE ) || ( ConnectionMode == BACKPLANEHCLB_MODE ) )
            {
                   //pOviDriver->GateOff(OviSlot, oviChannel);  // off OVI_CHAN7
                   g_pmu->gate_off(Test_SlotNum, pmuChannel);
                   //oviChannel = OVI_CHAN8;
                   pmuChannel = PMU_CHAN1;
                   //pOviDriver->Connect(OviSlot, oviChannel, OVI_LOCAL);
                   g_pmu->connect_force(Test_SlotNum, pmuChannel);
                   //pOviDriver->ConnectLocalGroundSense(OviSlot, OVI_RELAY_CLOSE);
                   g_pmu->close_local_ground_sense(Test_SlotNum);
					pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
                   // Set Ovi test current to 0.0mA with +/-12.0V clamp
                   //pOviDriver->SetCurrent(OviSlot, oviChannel, 0.0 mA, 12.0, -12.0, OVI_RANGE_5MA);
                   g_pmu->force(Test_SlotNum, pmuChannel, 12.0, 12.0, 0.0e-3, 5.0e-3, DcvPmu::ForceCurrent);
                   //pOviDriver->GateOn(OviSlot, oviChannel);
                   g_pmu->gate_on(Test_SlotNum, pmuChannel);
					pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
            }
            pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, dctmSrcLoRelays);
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

            // Set DC source output of Buck DAC
            pDctmDriver->SetDCSrcBuckRefDAC( Test_SlotNum, negFsvDacCode);
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

            // Measure DC Source Low Voltage
            //measureOviV2 = pOviDriver->MeasureAverageVoltage(OviSlot, oviChannel, 100);
            g_pmu->set_measure_mode_voltage(Test_SlotNum, pmuChannel, 16.0);
            g_pmu->measure_average(Test_SlotNum, pmuChannel, 100, SAMPLE_PERIOD_MINIMUM, &measureOviV2);

            // Calculate the measured voltage difference
            measureOviV = measureOviV1 - measureOviV2;

            breakString = "";
            breakString.concatSprintf( "BuckRef DAC in Full Differential mode set to %fV full scale value.\n", srcPosTarget[parameterRangeNum-1] );
            breakString.concatSprintf( " OVI measument %f, Test limit %fV +/- %fV.\n", measureOviV, srcPosTarget[parameterRangeNum-1], tolerance );
            breakString.concatSprintf( " OVI Ch1, DSHF measument %fV.\n", measureOviV1 );
            breakString.concatSprintf( " OVI Ch1, DSLF measument %fV.\n", measureOviV2 );
            pDlog->BreakWhenSelected( breakString.getSafeString() );

            // Set DC source output of Buck DAC back to 0.0V
            pDctmDriver->SetDCSrcBuckRefDAC( Test_SlotNum, midSvDacCode);
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

            // Disconect OVI Ch1 from DC Source Low
            pDctmDriver->DisconnectDC( Test_SlotNum, Test_ChanNum, dctmSrcLoRelays);
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

            // Dlog Parameter
            dlgBool = pDlog->DataLogParameterAndBreakOnFail( measureOviV, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            rtnBool &= dlgBool;

            // Define Flt Parameter -------------------2----------------------
            pDlog->DefineParameter( "DS_ZDBR", parameterRangeNum, 0.0, "V", between, -tolerance, tolerance, "Zero,RngV,DC,Src,Diff,BuckRef", "TBD");

            // Connect OVI Ch1 to DC Source High 
            if ( ( ConnectionMode == BACKPLANE_MODE ) || ( ConnectionMode == BACKPLANEHCLB_MODE ) )
            {
                   //pOviDriver->GateOff(OviSlot, oviChannel);  // off OVI_CHAN8
                   g_pmu->gate_off(Test_SlotNum, pmuChannel);
                   //oviChannel = OVI_CHAN7;
                   pmuChannel = PMU_CHAN1;
                   //pOviDriver->Connect(OviSlot, oviChannel, OVI_LOCAL);
                   g_pmu->connect_force(Test_SlotNum, pmuChannel);
                   //pOviDriver->ConnectLocalGroundSense(OviSlot, OVI_RELAY_CLOSE);
                   g_pmu->close_local_ground_sense(Test_SlotNum);
					pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
                   // Set Ovi test current to 0.0mA with +/-12.0V clamp
                   //pOviDriver->SetCurrent(OviSlot, oviChannel, 0.0 mA, 12.0, -12.0, OVI_RANGE_5MA);
                   g_pmu->force(Test_SlotNum, pmuChannel, 12.0, 12.0, 0.0e-3, 5.0e-3, DcvPmu::ForceCurrent);
                   //pOviDriver->GateOn(OviSlot, oviChannel);
                   g_pmu->gate_on(Test_SlotNum, pmuChannel);
					pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
            }
            pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, dctmSrcHiRelays);
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

            // Measure DC Source High Voltage
            //measureOviV1 = pOviDriver->MeasureAverageVoltage(OviSlot, oviChannel, 100);
            g_pmu->set_measure_mode_voltage(Test_SlotNum, pmuChannel, 16.0);
            g_pmu->measure_average(Test_SlotNum, pmuChannel, 100, SAMPLE_PERIOD_MINIMUM, &measureOviV1);

            // Disconect OVI Ch1 from DC Source High
            pDctmDriver->DisconnectDC( Test_SlotNum, Test_ChanNum, dctmSrcHiRelays);
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

            // Connect OVI Ch1 to DC Source Low 
            if ( ( ConnectionMode == BACKPLANE_MODE ) || ( ConnectionMode == BACKPLANEHCLB_MODE ) )
            {
                   //pOviDriver->GateOff(OviSlot, oviChannel);  // off OVI_CHAN7
                   g_pmu->gate_off(Test_SlotNum, pmuChannel);
                   //oviChannel = OVI_CHAN8;
                   pmuChannel = PMU_CHAN1;
                   //pOviDriver->Connect(OviSlot, oviChannel, OVI_LOCAL);
                   g_pmu->connect_force(Test_SlotNum, pmuChannel);
					pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
                   //pOviDriver->ConnectLocalGroundSense(OviSlot, OVI_RELAY_CLOSE);
                   g_pmu->close_local_ground_sense(Test_SlotNum);
                   // Set Ovi test current to 0.0mA with +/-12.0V clamp
                   //pOviDriver->SetCurrent(OviSlot, oviChannel, 0.0 mA, 12.0, -12.0, OVI_RANGE_5MA);
                   g_pmu->force(Test_SlotNum, pmuChannel, 12.0, 12.0, 0.0e-3, 5.0e-3, DcvPmu::ForceCurrent);
                   //pOviDriver->GateOn(OviSlot, oviChannel);
                   g_pmu->gate_on(Test_SlotNum, pmuChannel);
					pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
            }
            pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, dctmSrcLoRelays);
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

            // Measure DC Source Low Voltage
            //measureOviV2 = pOviDriver->MeasureAverageVoltage(OviSlot, oviChannel, 100);
            g_pmu->set_measure_mode_voltage(Test_SlotNum, pmuChannel, 16.0);
            g_pmu->measure_average(Test_SlotNum, pmuChannel, 100, SAMPLE_PERIOD_MINIMUM, &measureOviV2);

            // Calculate the measured voltage difference
            measureOviV = measureOviV1 - measureOviV2;

            breakString = "";
            breakString.concatSprintf( "BuckRef DAC in Full Differential mode set to 0.0V mid scale value.\n" );
            breakString.concatSprintf( " OVI measument %f, Test limit 0.0V +/- %fV.\n", measureOviV, tolerance);
            breakString.concatSprintf( " OVI Ch1, DSHF measument %fV.\n", measureOviV1 );
            breakString.concatSprintf( " OVI Ch1, DSLF measument %fV.\n", measureOviV2 );
            pDlog->BreakWhenSelected( breakString.getSafeString() );

            // Set DC source output of Buck DAC back to 0.0V
            pDctmDriver->SetDCSrcBuckRefDAC( Test_SlotNum, midSvDacCode);
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

            // Disconect OVI Ch1 from DC Source Low
            pDctmDriver->DisconnectDC( Test_SlotNum, Test_ChanNum, dctmSrcLoRelays);
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

            // Dlog Parameter
            dlgBool = pDlog->DataLogParameterAndBreakOnFail( measureOviV, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            rtnBool &= dlgBool;

            // Define Flt Parameter -------------------3----------------------
            pDlog->DefineParameter( "DS_NDBR", parameterRangeNum, srcNegTarget[parameterRangeNum-1], "V", between, srcNegTarget[parameterRangeNum-1] - tolerance, srcNegTarget[parameterRangeNum-1] + tolerance, "Neg,RngV,DC,Src,Diff,BuckRef", "TBD");

            // Connect OVI Ch1 to DC Source High 
            if ( ( ConnectionMode == BACKPLANE_MODE ) || ( ConnectionMode == BACKPLANEHCLB_MODE ) )
            {
                   //pOviDriver->GateOff(OviSlot, oviChannel);  // off OVI_CHAN8
                   g_pmu->gate_off(Test_SlotNum, pmuChannel);
                   //oviChannel = OVI_CHAN7;
                   pmuChannel = PMU_CHAN1;
                   //pOviDriver->Connect(OviSlot, oviChannel, OVI_LOCAL);
                   g_pmu->connect_force(Test_SlotNum, pmuChannel);
                   //pOviDriver->ConnectLocalGroundSense(OviSlot, OVI_RELAY_CLOSE);
                   g_pmu->close_local_ground_sense(Test_SlotNum);
					pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
                   // Set Ovi test current to 0.0mA with +/-12.0V clamp
                   //pOviDriver->SetCurrent(OviSlot, oviChannel, 0.0 mA, 12.0, -12.0, OVI_RANGE_5MA);
                   g_pmu->force(Test_SlotNum, pmuChannel, 12.0, 12.0, 0.0e-3, 5.0e-3, DcvPmu::ForceCurrent);
                   //pOviDriver->GateOn(OviSlot, oviChannel);
                   g_pmu->gate_on(Test_SlotNum, pmuChannel);
					pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
            }
            pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, dctmSrcHiRelays);
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

            // Set DC source output of Buck DAC
            pDctmDriver->SetDCSrcBuckRefDAC( Test_SlotNum, posFsvDacCode);
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

            // Measure DC Source High Voltage
            //measureOviV1 = pOviDriver->MeasureAverageVoltage(OviSlot, oviChannel, 100);
            g_pmu->set_measure_mode_voltage(Test_SlotNum, pmuChannel, 16.0);
            g_pmu->measure_average(Test_SlotNum, pmuChannel, 100, SAMPLE_PERIOD_MINIMUM, &measureOviV1);

            // Set DC source output of coarse DAC back to 0.0V
            pDctmDriver->SetDCSrcBuckRefDAC( Test_SlotNum, midSvDacCode);
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

            // Disconect OVI Ch1 from DC Source High
            pDctmDriver->DisconnectDC( Test_SlotNum, Test_ChanNum, dctmSrcHiRelays);
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

            // Connect OVI Ch1 to DC Source Low 
            if ( ( ConnectionMode == BACKPLANE_MODE ) || ( ConnectionMode == BACKPLANEHCLB_MODE ) )
            {
                   //pOviDriver->GateOff(OviSlot, oviChannel);  // off OVI_CHAN7
                   g_pmu->gate_off(Test_SlotNum, pmuChannel);
                   //oviChannel = OVI_CHAN8;
                   pmuChannel = PMU_CHAN1;
                   //pOviDriver->Connect(OviSlot, oviChannel, OVI_LOCAL);
                   g_pmu->connect_force(Test_SlotNum, pmuChannel);
                   //pOviDriver->ConnectLocalGroundSense(OviSlot, OVI_RELAY_CLOSE);
                   g_pmu->close_local_ground_sense(Test_SlotNum);
					pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
                   // Set Ovi test current to 0.0mA with +/-12.0V clamp
                   //pOviDriver->SetCurrent(OviSlot, oviChannel, 0.0 mA, 12.0, -12.0, OVI_RANGE_5MA);
                   g_pmu->force(Test_SlotNum, pmuChannel, 12.0, 12.0, 0.0e-3, 5.0e-3, DcvPmu::ForceCurrent);
                   //pOviDriver->GateOn(OviSlot, oviChannel);
                   g_pmu->gate_on(Test_SlotNum, pmuChannel);
					pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
            }
            pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, dctmSrcLoRelays);
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

            // Set DC source output of Buck DAC
            pDctmDriver->SetDCSrcBuckRefDAC( Test_SlotNum, posFsvDacCode);
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

            // Measure DC Source Low Voltage
            //measureOviV2 = pOviDriver->MeasureAverageVoltage(OviSlot, oviChannel, 100);
            g_pmu->set_measure_mode_voltage(Test_SlotNum, pmuChannel, 16.0);
            g_pmu->measure_average(Test_SlotNum, pmuChannel, 100, SAMPLE_PERIOD_MINIMUM, &measureOviV2);

            // Calculate the measured voltage difference
            measureOviV = measureOviV1 - measureOviV2;

            breakString = "";
            breakString.concatSprintf( "BuckRef DAC in Full Differential mode set to %fV full scale value.\n", srcNegTarget[parameterRangeNum-1] );
            breakString.concatSprintf( " OVI measument %f, Test limit %fV +/- %fV.\n", measureOviV, srcNegTarget[parameterRangeNum-1], tolerance );
            breakString.concatSprintf( " OVI Ch1, DSHF measument %fV.\n", measureOviV1 );
            breakString.concatSprintf( " OVI Ch1, DSLF measument %fV.\n", measureOviV2 );
            pDlog->BreakWhenSelected( breakString.getSafeString() );

            // Set DC source output of Buck DAC back to 0.0V
            pDctmDriver->SetDCSrcBuckRefDAC( Test_SlotNum, midSvDacCode);
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

            // Disconect OVI Ch1 from DC Source Low
            pDctmDriver->DisconnectDC( Test_SlotNum, Test_ChanNum, dctmSrcLoRelays);
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

            // Dlog Parameter
            dlgBool = pDlog->DataLogParameterAndBreakOnFail( measureOviV, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            rtnBool &= dlgBool;

            // Check each time through the loop to determine if the user has pressed Reset
            if ( HasUserRequestedReset()==true ) break;
        }// for parameterRangeNum

        pDlog->DataLogTestEnd(rtnBool);

        // Remove the test current
        //pOviDriver->GateOff(OviSlot, oviChannel);
        g_pmu->gate_off(Test_SlotNum, pmuChannel);

        // Set DC source to Buck DAC and Full Differential Mode
        pDctmDriver->SetDCSrcBuckRefMode(Test_SlotNum, Test_ChanNum, DCTM_DSRC_BUCK_REF_MODE_OFF);

        // Return the Board to the Init Condition
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();
        pDctmDriver->SetDCDefault( Test_SlotNum, Test_ChanNum );
        //pOviDriver->BoardInit(OviSlot);
        g_pmu->init(Test_SlotNum);
        //pSbaDriver->BoardInit(SbaSlot);
		pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);
		//Disconnect DVM
		g_dcv_meter->DisconnectDVM(Test_SlotNum);

    } // end if( IsUserSelectedTest() )

    return( rtnBool );
} // dctm_ck::Differential_DCSourceBuckRefDac() */




//------------------------------------------------------------------------------
// Method: 			Differential_DCSourceCurrentClamps
// Description:		Checks the Current Clamps on the Source 
// Preconditions:   SetDefault()
//                  Test_ChanNum
//                  Test_SlotNum
//                  UserSelected_Enable_DCSourceCurrentClamps
// Inputs:          
// Return:          Pass/Fail
// Notes:
//------------------------------------------------------------------------------

bool dctm_ck::Differential_DCSourceCurrentClamps()
{
    DiagCriteriaFlt dlogF;
    DiagCriteriaFlt dlogI;
    bool rtnBool = true;  // AND the dlogBool result with this for each parameter
    bool dlgBool = false; // true=pass from dlogF or dlogI between function
//    bool passBool = false; // pass/fail test result
    int parameterRangeNum = 0;
//    int parameterRangeMax = 4;
    EV_String rangeString = "";
//    char breakString[MAX_BREAK_STRING_LEN] = "";    // used with BreakWhenRequested()
    //UINT oviChannel;
    UINT pmuChannel;

//    double measureV;
    double testVoltage;
    double oviCurrentMeas;

    // Setup local variables for the DcvPmu
    const DcvPmu::PmuInfo *pmu_info = g_pmu->get_pmu_info();
    UINT PMU_CHAN1 = pmu_info->first_channel_num;

    unsigned long long ConnectPositiveOnBoard=  
    DCTM_CONN_RELAY_BRD_34401_FH|       //map to hp meter also
    DCTM_CONN_RELAY_BRD_34401_FL|       //map to hp meter also    
    DCTM_CONN_RELAY_BRD_HPML_GND|       //map to hp meter also  
    DCTM_CONN_RELAY_BRD_AB_HPMH |
    DCTM_CONN_RELAY_HPMH_DMHD   |
    DCTM_CONN_RELAY_DSHF_DSHS   |
    DCTM_CONN_RELAY_DSLF_DSLS   |
    DCTM_CONN_RELAY_DSDZ_GND    |
    DCTM_CONN_RELAY_DSHS_DMLD   | 
    DCTM_CONN_RELAY_DMHD_DMLD   |
    DCTM_CONN_RELAY_DMHP_DMLP   |
        DCTM_CONN_RELAY_BRD_CAL_HPMH |
        DCTM_CONN_RELAY_BRD_CAL_HPML |
    DCTM_CONN_RELAY_DMLP_GND;



    ////Set the relay variable for the positive output
    unsigned long long ConnectNegativeOnBoard=  
    DCTM_CONN_RELAY_BRD_34401_FH|       //map to hp meter also
    DCTM_CONN_RELAY_BRD_34401_FL|       //map to hp meter also    
    DCTM_CONN_RELAY_BRD_HPML_GND|       //map to hp meter also  
    DCTM_CONN_RELAY_BRD_AB_HPMH |
    DCTM_CONN_RELAY_HPMH_DMHD   |
    DCTM_CONN_RELAY_DSHF_DSHS   |
    DCTM_CONN_RELAY_DSLF_DSLS   |
    DCTM_CONN_RELAY_DSDZ_GND    |
    DCTM_CONN_RELAY_DSLS_DMHD   |    
    DCTM_CONN_RELAY_DSHS_DMLD   |     
    DCTM_CONN_RELAY_DMHP_DMLP   |
        DCTM_CONN_RELAY_BRD_CAL_HPMH |
        DCTM_CONN_RELAY_BRD_CAL_HPML |
    DCTM_CONN_RELAY_DMLP_GND;
    
    if(!g_sysPhx){
      ConnectPositiveOnBoard |= DCTM_CONN_RELAY_BRD_AB1_AB12;
      ConnectNegativeOnBoard |= DCTM_CONN_RELAY_BRD_AB1_AB12;
    }


    unsigned long long ConnectPositiveHclb=  
    DCTM_CONN_RELAY_DSHS_BHS    |
    DCTM_CONN_RELAY_DSHF_DSHS   |
    DCTM_CONN_RELAY_DSLF_DSLS   |
    DCTM_CONN_RELAY_DSDZ_GND    |
    DCTM_CONN_RELAY_DSHS_DMLD   | 
    DCTM_CONN_RELAY_DMHD_DMLD   |
    DCTM_CONN_RELAY_DMHP_DMLP   |
    DCTM_CONN_RELAY_DMLP_GND;



    ////Set the relay variable for the positive output
    unsigned long long ConnectNegativeHclb=  
    DCTM_CONN_RELAY_DSLS_BLS    |
    DCTM_CONN_RELAY_DSHF_DSHS   |
    DCTM_CONN_RELAY_DSLF_DSLS   |
    DCTM_CONN_RELAY_DSDZ_GND    |
    DCTM_CONN_RELAY_DSLS_DMHD   |    
    DCTM_CONN_RELAY_DSHS_DMLD   |     
    DCTM_CONN_RELAY_DMHP_DMLP   |
    DCTM_CONN_RELAY_DMLP_GND;

    unsigned long long ConnectPositive, ConnectNegative;




    pDlog->DefineTest( (char*)"Differential_DCSourceCurrentClamps",   (char*)"912-1123-00F00", Test_SlotNum, Test_ChanNum, (char*)"_CHX", (char*)"_CH");

    if ( IsUserSelectedTest() )
    {
        pDlog->DataLogTestTitle();

        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();
		//Connect DVM
		g_dcv_meter->ConnectDVMVoltage(Test_SlotNum);
#if 0 //Remove all direct references to the HP3458 meter 
        pMeterManDriver->Configure3458AVoltageDC( METER_BOX_GPIB_ADDR, 10.0 ,false, 1.0, 8 );
#endif
		Set_Meter_Config_Voltage_DC(10.0);

        //reset the DCTM Channel
        pDctmDriver->SetDCDefault( Test_SlotNum, Test_ChanNum );
        /********        reset up the OVI          *******/    
        //pOviDriver->BoardInit(OviSlot);
        g_pmu->init(Test_SlotNum);
		pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

        switch ( ConnectionMode )
        {
            case BACKPLANE_MODE:
            case BACKPLANEHCLB_MODE:
               //oviChannel = OVI_CHAN7;
               pmuChannel = PMU_CHAN1;
               ConnectPositive = ConnectPositiveHclb;
               ConnectNegative = ConnectNegativeHclb;
               break;
            case ONBOARD_MODE:
            default:
               //oviChannel = OVI_CHAN1;
               pmuChannel = PMU_CHAN1;
               ConnectPositive = ConnectPositiveOnBoard;
               ConnectNegative = ConnectNegativeOnBoard;
               break;
        }
        
        if ( ConnectionMode == ONBOARD_MODE ) 
        {
            if(g_sysPhx){
              g_pmu->close_relay_cal_bus(Test_SlotNum, pmuChannel);
              SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_BLF_N", false); //open K27
              SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_GND_N", true); //close K8
              
              PhxXAdapterUtils::controlXAdapterAbusRelays(Test_SlotNum, false, false, false, false);
            }
            else{
              //pOviDriver->ConnectAnalog(OviSlot, oviChannel, VI_REMOTE );
              g_pmu->close_relay_analog_bus_hi(Test_SlotNum, pmuChannel, 1); // close all analog bus relays
              g_pmu->close_relay_analog_bus_lo(Test_SlotNum, pmuChannel, 2);
              PhxXAdapterUtils::controlXAdapterAbusRelays(Test_SlotNum, true,true, true, true);
	    }
        }
        else
        {
            if(g_sysPhx){
              g_pmu->close_relay_cal_bus(Test_SlotNum, pmuChannel);
              SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_BLF_N", false); //open K27
              SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_GND_N", true); //close K8
            }
            else{
              //pOviDriver->Connect(OviSlot, oviChannel, VI_REMOTE );
              g_pmu->connect_channel(Test_SlotNum, pmuChannel);
	    }
        }
        //pOviDriver->SetVoltage(OviSlot, oviChannel, 0, 0.1, -0.1); //set Ovi to 0V 50mA current clamp
        g_pmu->force(Test_SlotNum, pmuChannel, 0.0, 1.0, 100.0e-3, 100.0e-3, DcvPmu::ForceVoltage);
		//	pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
        //pOviDriver->GateOn(OviSlot, oviChannel);
        g_pmu->gate_on(Test_SlotNum, pmuChannel);

        /********  Set up the DC Meter     *********/
        //set DCTM measure range
        pDctmDriver->SetDCMsrRange (Test_SlotNum, Test_ChanNum, 11.0);




        //Setup the Sources =0.full dif,Range = 11
        pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum,0);
        pDctmDriver->SetDCSrcDiffMode(Test_SlotNum, Test_ChanNum, DCTM_DSRC_DIFF_MODE_FULL);
        pDctmDriver->SetDCSrcRange(Test_SlotNum, Test_ChanNum,11.0);

		if (g_sysPhx && BACKPLANE_MODE !=  ConnectionMode && BACKPLANEHCLB_MODE !=  ConnectionMode) {
			pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum,ConnectPositive & ~(DCTM_CONN_RELAY_BRD_34401_FH | DCTM_CONN_RELAY_BRD_34401_FL));
			PhxXAdapterUtils::controlXAdapterCalRelays(Test_SlotNum,
					true, // force_hi
					false, // sense_hi
					true, // force_low
					false, // sense_low
					false // guard_hi
					);
		} else {
			pDctmDriver->ConnectDC(Test_SlotNum,Test_ChanNum,ConnectPositive);
		}

        if ( ConnectionMode == BACKPLANEHCLB_MODE )
        {
            pConnections->connect_hclb_DCLoadBus(Test_SlotNum, Test_ChanNum);
            //pConnections->connect_hclb_MeasureDZPath(Test_SlotNum, Test_ChanNum);
        }
        rangeString = "OVI connected to Stable Source\nSource Offset to 0V,Full Diff,11V Range";
        pDlog->BreakWhenSelected(rangeString);

		if(!g_sysPhx)
        	testVoltage =2.75;
		else
        	testVoltage =-4;

        // Positive clamp  1-------------------Test Clamps positive source output at 2.75 ----------------------
        pDlog->DefineParameter( "DS_CPP", parameterRangeNum+1, -20.0e-3, "A", between, -25.5e-3, -12.5e-3,"Limit,Pos,Clamp Test,DC,Source Pos", "TBD");
        //pOviDriver->SetVoltage(OviSlot, oviChannel, 0, 0.1, -0.1); //set Ovi to 0V 50mA current clamp
        g_pmu->force(Test_SlotNum, pmuChannel, 0.0, 1.0, 100.0e-3, 100.0e-3, DcvPmu::ForceVoltage);
        pDctmDriver->SetDCSrcOutput (Test_SlotNum, Test_ChanNum, testVoltage);
		//	pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
		pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
        //oviCurrentMeas = pOviDriver->MeasureAverageCurrent(OviSlot, oviChannel, 100);
		if (!g_sysPhx)
		{
			g_pmu->set_measure_mode_current(Test_SlotNum, pmuChannel, 100.0e-3);
		} else {
			SYSTEMDIAG.SetRelay(thctl_slot, "R_RLF_BLF", true); // K21
			SYSTEMDIAG.SetRelay(thctl_slot, "R_RHF_BHF", true); // K20
			SYSTEMDIAG.SetRelay(thctl_slot, "S_RES_VMTR_N", true);//
			SYSTEMDIAG.SetRelay(thctl_slot, "R_BLF_GND", true); //K27
			SYSTEMDIAG.SetRelay(thctl_slot, "O_MHF_BHF_N", false); //K5
			SYSTEMDIAG.SetReferenceResistorMux(thctl_slot,REF_RESISTOR_10_OHM);
			g_pmu->set_measure_mode_voltage(Test_SlotNum, pmuChannel, 16.0);
		}

        g_pmu->measure_average(Test_SlotNum, pmuChannel, 100, SAMPLE_PERIOD_MINIMUM, &oviCurrentMeas);
		if (g_sysPhx)
			oviCurrentMeas = oviCurrentMeas/10; 
        dlgBool = pDlog->DataLogParameterAndBreakOnFail( oviCurrentMeas, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
        rtnBool &= dlgBool;

        rangeString = "";
        rangeString.concatSprintf(" Test Clamps positive source output at 2.75V\n Source Set to  %f.\n OVI set to 0V\n OVI current reading = %f\n ",testVoltage,oviCurrentMeas);
        pDlog->BreakWhenSelected(rangeString);





        // Negative clamp  2-------------------Test Clamps positive source output at -2.75 ----------------------
        pDlog->DefineParameter( "DS_CPN", parameterRangeNum+1, 20.0e-3, "A", between, 12.5e-3, 25.5e-3,"Limit,Neg,Clamp Test,DC,Source Pos", "TBD");
        pDctmDriver->SetDCSrcOutput (Test_SlotNum, Test_ChanNum, -testVoltage);
		//	pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
		pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

        //oviCurrentMeas = pOviDriver->MeasureAverageCurrent(OviSlot, oviChannel, 100);
		if (!g_sysPhx)
			g_pmu->set_measure_mode_current(Test_SlotNum, pmuChannel, 100.0e-3);
		else 
			g_pmu->set_measure_mode_voltage(Test_SlotNum, pmuChannel, 16.0);
		g_pmu->measure_average(Test_SlotNum, pmuChannel, 100, SAMPLE_PERIOD_MINIMUM, &oviCurrentMeas);
		if (g_sysPhx)
			oviCurrentMeas = oviCurrentMeas/10; 
        dlgBool = pDlog->DataLogParameterAndBreakOnFail( oviCurrentMeas, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
        rtnBool &= dlgBool;

        rangeString = "";
        rangeString.concatSprintf(" Test Clamps positive source output at -2.75V\n Source Set to  %f.\n OVI set to 0V\n OVI current reading = %f\n ",-testVoltage,oviCurrentMeas);
        pDlog->BreakWhenSelected(rangeString);
		if (g_sysPhx && BACKPLANE_MODE !=  ConnectionMode && BACKPLANEHCLB_MODE !=  ConnectionMode) {
			pDctmDriver->DisconnectDC(Test_SlotNum,Test_ChanNum,ConnectPositive & ~(DCTM_CONN_RELAY_BRD_34401_FH | DCTM_CONN_RELAY_BRD_34401_FL));
			PhxXAdapterUtils::controlXAdapterCalRelays(Test_SlotNum,
					false, // force_hi
					false, // sense_hi
					false, // force_low
					false, // sense_low
					false // guard_hi
					);
		} else {
			pDctmDriver->DisconnectDC(Test_SlotNum,Test_ChanNum,ConnectPositive);
		}

//**************************************************************************
//***********   Test the negetive output of the source   *******************
//**************************************************************************
        pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum,0);
        pDctmDriver->SetDCSrcDiffMode(Test_SlotNum, Test_ChanNum, DCTM_DSRC_DIFF_MODE_FULL);
        pDctmDriver->SetDCSrcRange(Test_SlotNum, Test_ChanNum,11.0);
        if ( ( ConnectionMode == BACKPLANE_MODE ) || ( ConnectionMode == BACKPLANEHCLB_MODE ) )
        {
            //pOviDriver->SetVoltage(OviSlot, oviChannel, 0, 0.005, -0.005);
            g_pmu->force(Test_SlotNum, pmuChannel, 0.0, 1.0, 5.0e-3, 5.0e-3, DcvPmu::ForceVoltage);
            //pOviDriver->GateOff(OviSlot, oviChannel);  // off OVI_CHAN7
            g_pmu->gate_off(Test_SlotNum, pmuChannel);
            //oviChannel = OVI_CHAN8;
            pmuChannel = PMU_CHAN1;
            if(g_sysPhx){
              g_pmu->close_relay_cal_bus(Test_SlotNum, pmuChannel);
              SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_BLF_N", false); //open K27
              SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_GND_N", true); //close K8
            }
            else{
              //pOviDriver->Connect(OviSlot, oviChannel, VI_REMOTE );
              g_pmu->connect_channel(Test_SlotNum, pmuChannel);
	    }
			pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
            //pOviDriver->SetVoltage(OviSlot, oviChannel, 0, 0.1, -0.1); //set Ovi to 0V 50mA current clamp
            g_pmu->force(Test_SlotNum, pmuChannel, 0.0, 1.0, 100.0e-3, 100.0e-3, DcvPmu::ForceVoltage);
            //pOviDriver->GateOn(OviSlot, oviChannel);
            g_pmu->gate_on(Test_SlotNum, pmuChannel);
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
        }

		if (g_sysPhx && BACKPLANE_MODE !=  ConnectionMode && BACKPLANEHCLB_MODE !=  ConnectionMode) {
			pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum,ConnectNegative & ~(DCTM_CONN_RELAY_BRD_34401_FH | DCTM_CONN_RELAY_BRD_34401_FL));
			PhxXAdapterUtils::controlXAdapterCalRelays(Test_SlotNum,
					true, // force_hi
					false, // sense_hi
					true, // force_low
					false, // sense_low
					false // guard_hi
					);
		} else {
			pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum,ConnectNegative);
		}

        // Positive clamp  3-------------------Test Clamps Negative source output at 100mV  ----------------------
        pDlog->DefineParameter( "DS_CNP", parameterRangeNum+1, 20.0e-3, "A", between, 12.5e-3, 25.5e-3,"Limit,Pos,Clamp Test,DC,Source Neg", "TBD");
        pDctmDriver->SetDCSrcOutput (Test_SlotNum, Test_ChanNum, testVoltage);
		//	pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
		pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
        //oviCurrentMeas = pOviDriver->MeasureAverageCurrent(OviSlot, oviChannel, 100);
		if (!g_sysPhx)
			g_pmu->set_measure_mode_current(Test_SlotNum, pmuChannel, 5.0e-3);
		else 
			g_pmu->set_measure_mode_voltage(Test_SlotNum, pmuChannel, 16.0);

        g_pmu->measure_average(Test_SlotNum, pmuChannel, 100, SAMPLE_PERIOD_MINIMUM, &oviCurrentMeas);
		if (g_sysPhx)
			oviCurrentMeas = oviCurrentMeas/10; 
        dlgBool = pDlog->DataLogParameterAndBreakOnFail( oviCurrentMeas, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
        rtnBool &= dlgBool;

        rangeString = "";
        rangeString.concatSprintf(" Test Clamps negetive source output at 2.75V\n Source Set to  %f.\n OVI set to 0V\n OVI current reading = %f\n ",testVoltage,oviCurrentMeas);
        pDlog->BreakWhenSelected(rangeString);




        // Negative clamp  4-------------------Test Clamps Negative source output at -100mV----------------------
        pDlog->DefineParameter( "DS_CNN", parameterRangeNum+1, -20.0e-3, "A", between, -25.5e-3, -12.5e-3,"Limit,Neg,Clamp Test,DC,Source Neg", "TBD");
        pDctmDriver->SetDCSrcOutput (Test_SlotNum, Test_ChanNum, -testVoltage);
		//	pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
		pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
        //oviCurrentMeas = pOviDriver->MeasureAverageCurrent(OviSlot, oviChannel, 100);
		if (!g_sysPhx)
			g_pmu->set_measure_mode_current(Test_SlotNum, pmuChannel, 100.0e-3);
		else
			g_pmu->set_measure_mode_voltage(Test_SlotNum, pmuChannel, 16.0);
        g_pmu->measure_average(Test_SlotNum, pmuChannel, 100, SAMPLE_PERIOD_MINIMUM, &oviCurrentMeas);
		if (g_sysPhx)
			oviCurrentMeas = oviCurrentMeas/10; 
        dlgBool = pDlog->DataLogParameterAndBreakOnFail( oviCurrentMeas, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
        rtnBool &= dlgBool;

        rangeString = "";
        rangeString.concatSprintf(" Test Clamps negetive source output at -2.75V\n Source Set to  %f.\n OVI set to 0V\n OVI current reading = %f\n ",-testVoltage,oviCurrentMeas);
        pDlog->BreakWhenSelected(rangeString);

        //cleanup and leave
		if (!g_sysPhx) {
		} else {
			pDctmDriver->DisconnectDC(Test_SlotNum,Test_ChanNum,ConnectNegative & ~(DCTM_CONN_RELAY_BRD_34401_FH | DCTM_CONN_RELAY_BRD_34401_FL));
			PhxXAdapterUtils::controlXAdapterCalRelays(Test_SlotNum,
					false, // force_hi
					false, // sense_hi
					false, // force_low
					false, // sense_low
					false // guard_hi
					);
		}
		if (g_sysPhx && BACKPLANE_MODE !=  ConnectionMode && BACKPLANEHCLB_MODE !=  ConnectionMode) {
			pDctmDriver->DisconnectDC(Test_SlotNum,Test_ChanNum,ConnectNegative & ~(DCTM_CONN_RELAY_BRD_34401_FH | DCTM_CONN_RELAY_BRD_34401_FL));
			PhxXAdapterUtils::controlXAdapterCalRelays(Test_SlotNum,
					true, // force_hi
					false, // sense_hi
					true, // force_low
					false, // sense_low
					false // guard_hi
					);
		} else {
			pDctmDriver->DisconnectDC(Test_SlotNum,Test_ChanNum,ConnectNegative);
		}


        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();
        pDlog->DataLogTestEnd(rtnBool);

        //Gate off the OVI and Init the OVI
        //pOviDriver->SetVoltage(OviSlot, oviChannel, 0, 0.005, -0.005);
        g_pmu->force(Test_SlotNum, pmuChannel, 0.0, 1.0, 5.0e-3, 5.0e-3, DcvPmu::ForceVoltage);
        //pOviDriver->GateOff(OviSlot, oviChannel);
        g_pmu->gate_off(Test_SlotNum, pmuChannel);
        //pOviDriver->BoardInit(OviSlot);
        g_pmu->init(Test_SlotNum);
        pDctmDriver->SetDCDefault( Test_SlotNum, Test_ChanNum );
		pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
		//Disconnect DVM
		g_dcv_meter->DisconnectDVM(Test_SlotNum);
    } // end if( IsUserSelectedTest() )

 return( rtnBool );
} // dctm_ck::Differential_DCSourceCurrentClamps() */


