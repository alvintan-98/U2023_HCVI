//-----------------------------------------------------------------------------
//
//  Module : dctm_ck_ACMsr.cxx
//  Purpose: AC Measure Tests for dctm_ck class
//
//-----------------------------------------------------------------------------

// IMPORT LIBRARIES ************************************************************

#include "fftw/dspFunctions.h"
#include "dctm_ck.h"  
#include "DcvPmu.h"
#include "DcvSync.h"
#include "PhxXAdapterUtils.h"

extern bool g_sysPhx;

using namespace DCV;

// Large Arrays
static double gs_dataArray[500000];
static double gs_FFTNoiseArray[250000];
static double gs_FFTNoiseArrayBW[250000];
static double gs_timeDataArray[65536];

// File Scope 
static      const unsigned int                 fMaxtimeDataLen = 2000000;
//static      double                              fTimeDataArray[ fMaxtimeDataLen ];
static      const unsigned int                 fMaxfreqDataLen = fMaxtimeDataLen/2; 
//static      double                              fFreqMagDataArray[ fMaxfreqDataLen ];
//static      double                              fFreqPhaseDataArray[ fMaxfreqDataLen ];
static      const  unsigned int                fMaxFFTAvgNum = 16;
static      double                              fFreqMagAvgDataArray[ fMaxfreqDataLen ][ fMaxFFTAvgNum ];


//------------------------------------------------------------------------------
// Method: 			ACMeter_Ranges()
// Description:		Checks The noise spectrum of the source and 
//                  meter with the DUT Grounded
// Preconditions:	
// Inputs:
// Return:          Pass/Fail
// Notes:
//-----------------------------------------------------------------------------
bool dctm_ck::ACMeter_Ranges()
{ 
    bool rtnBool = true;
    DCV::DiagCriteriaFlt dlogF;
    DCV::DiagCriteriaFlt dlogI;
    // AND the dlogBool result with this for each parameter
//    bool dlgBool = false; // true=pass from dlogF or dlogI between function
//    bool passBool = false; // pass/fail test result
    int parameterRangeNum = 1;
    int parameterRangeMax = 3;
    EV_String rangeString = "";
//    char readingDescription[DCTM_INFO_STRING_LEN] = "";
//    char breakDescription[DCTM_INFO_STRING_LEN] = "";
//    char breakString[DCTM_INFO_STRING_LEN];

    double meterArrayValues[3]={0.11,1.1,11.0};          //meter gain ranges
    bool MeterOverRange = false;
//    bool isOK = false;

    int sampleSize=16384;
//    double gs_dataArray[16384];
    double gain,m1,m2;

    double testvoltage=1;
    double Period=1000;                //period of waveform in uS
    double NumofPeriods=10;             //number of periods to play
    int Waveform=1;                     // 0 =sineWave,1=Squarewave ,2 = triangle,3 =impulse 4= noise 5 = DC
//    UINT OviChan=1;
    UINT oviChannel=1;

    // Perform the test on Test_Slot and Test_Chan is test is selected
    Test_Name = "ACMeter_Ranges";
    pDlog->DefineTest( (char*)"ACMeter_Ranges", (char*)"912-1123-00F00", Test_SlotNum, Test_ChanNum, (char*)"_CHX", (char*)"_CH" );
    // Only execute selected tests
    if ( IsUserSelectedTest() && actm_present==1 /* && ConnectionMode==DCTM_DCV_CONNECTION_MODE_ONBOARD */ )

    {
        pDlog->DataLogTestTitle();
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
        {
            pConnections->disconnect_hclb_AllBus();
        }   
        //TODO Move to connection class
        pConnections->DisconnectACAll();
        pConnections->DisconnectDCAll();
        pDctmDriver->DisconnectAC(Test_SlotNum, Test_ChanNum,DCTM_AC_CONN_MASK);

       pDctmDriver->SetACMsrConfiguration(Test_SlotNum, Test_ChanNum,DCTM_AMSR_CONFIG_DIFF);

       pDctmDriver->SetACSrcConfiguration (Test_SlotNum, Test_ChanNum, DCTM_ASRC_CONFIG_DIFF);

        switch ( ConnectionMode )
        {
            case BACKPLANE_MODE:
            case BACKPLANEHCLB_MODE:
                oviChannel = OVI_CHAN5;
                pConnections->ConnectAC(Test_SlotNum, Test_ChanNum,DCTM_CONNECTION_AM_CK_RANGES12);
                pConnections->ConnectDC(Test_SlotNum, Test_ChanNum,DCTM_CONNECTION_DM_CK_SRC_TO_DUT);
                break;
            case ONBOARD_MODE:
            default:
                oviChannel = OVI_CHAN1;
                pConnections->ConnectAC(Test_SlotNum, Test_ChanNum,DCTM_CONNECTION_AM_CK_RANGES12);
                pConnections->ConnectDC(Test_SlotNum, Test_ChanNum,DCTM_CONNECTION_DM_CK_SRC_TO_ABUS);
                break;
        }

        for ( parameterRangeNum=1; parameterRangeNum<=parameterRangeMax; parameterRangeNum++)
        {
            if ( IsUserSelectedRange( parameterRangeNum )==false ) continue;
            {
                // --------1----------Meter Range Checks     ---------------------
                pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_AM_DCOLH, parameterRangeNum, 0 );
                pDctmDriver->SetACMsrRange (Test_SlotNum, Test_ChanNum,meterArrayValues[parameterRangeNum-1]);

                //Test the ranges are really changing by overloading the meter
                if ( parameterRangeNum < 3)
                {
                    testvoltage = 10.0;
                    Waveform=5;//Test using DC
                    //Positive side
                    MeterOverRange=SetDCTMWaveformAndGetACMeasureArray(Waveform,oviChannel,Period, NumofPeriods,testvoltage, sampleSize, &gs_dataArray[0], SYNCBUS_LINE_1,0);
                    pDlog->BreakWhenSelected("OVERLOAD Positive DCTM Connected to AC meter and set to %.4fV DC\n",testvoltage );
                
                   if (MeterOverRange == false)
                       rtnBool &= pDlog->DataLogParameterAndBreakOnFail( 1.0, FloatFormat, 1);
                   else
                   {
                       rtnBool &= pDlog->DataLogParameterAndBreakOnFail( 0.0, FloatFormat, 1);
                       MeterOverRange=false;
                   }
                   pDctmDriver->SetDCSrcOutput(Test_SlotNum, Test_ChanNum,0.0);
                }//end of test overload
   
                testvoltage = meterArrayValues[parameterRangeNum-1];//*.95;
                Waveform=5;//Test using DC
                //Positive side
                MeterOverRange=SetDCTMWaveformAndGetACMeasureArray(Waveform,oviChannel,Period, NumofPeriods,testvoltage, sampleSize, &gs_dataArray[0], SYNCBUS_LINE_1,0);
                m1 = ArrayAverage(&gs_dataArray[0],sampleSize);
                pDlog->BreakWhenSelected("DCTM Connected to AC meter(Full Diff) and set to %.4fV DC\nMeasured Voltage = %.4fV DC\nMeasured voltage is double due to differential Force Voltage",testvoltage,m1 );

                pDlog->DataLogReadingAndBreakOnFail(m1, "m1", 2.0*testvoltage,0.1*testvoltage, "M1 Positive Side", 4 );
                pDctmDriver->SetDCSrcOutput(Test_SlotNum, Test_ChanNum,0.0);

                pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_AM_DCOLL, parameterRangeNum, 0 );
                //Test the ranges are really changing by overloading the meter negetive
                if ( parameterRangeNum < 3)
                {
                    testvoltage = -10.0;
                    Waveform=5;//Test using DC
                    //Positive side
                    MeterOverRange=SetDCTMWaveformAndGetACMeasureArray(Waveform,oviChannel,Period, NumofPeriods,testvoltage, sampleSize, &gs_dataArray[0], SYNCBUS_LINE_1,0);
                    pDlog->BreakWhenSelected("OVERLOAD Negetive DCTM Connected to AC meter and set to %.4fV DC\n",testvoltage );
                
                    if (MeterOverRange == false)
                        rtnBool &= pDlog->DataLogParameterAndBreakOnFail( 1.0, FloatFormat, 1);
                    else                                          
                    {
                       rtnBool &= pDlog->DataLogParameterAndBreakOnFail( 0.0, FloatFormat, 1);
                       MeterOverRange=false;
                    }
                    pDctmDriver->SetDCSrcOutput(Test_SlotNum, Test_ChanNum,0.0);
                }
                
                testvoltage = meterArrayValues[parameterRangeNum-1];
                //Negetive Side
                MeterOverRange=SetDCTMWaveformAndGetACMeasureArray(Waveform,oviChannel,Period, NumofPeriods,-testvoltage, sampleSize, &gs_dataArray[0], SYNCBUS_LINE_1,0);
                m2 = ArrayAverage(&gs_dataArray[0],sampleSize);
                pDlog->BreakWhenSelected("DCTM Connected to AC meter (Full Diff) and set to %.4fV DC\nMeasured Voltage = %.4fV DC\nMeasured voltage is double due to differential Force Voltage",-testvoltage,m2 );
                pDlog->DataLogReadingAndBreakOnFail(m2, "m2", -2.0*testvoltage,-0.1*testvoltage, "M2 Negetive Side", 4 );

                //Gain. source is 2*testvoltage. meter is diff so meter out is 2 X meter in.=> meterout = 4X source voltage
                gain = (m1-m2)/(4.0*testvoltage);
                pDlog->DataLogReadingAndBreakOnFail(gain, "Gain", 1,0.1, " = (m1-m2)/(4.0*testvoltage)", 4 );

                pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_AM_DCRNG, parameterRangeNum, 0 );
                rtnBool &= pDlog->DataLogParameterAndBreakOnFail( gain, FloatFormat, 5);

                pDctmDriver->SetDCSrcOutput(Test_SlotNum, Test_ChanNum,0.0);

                //Test using sine wave
                Waveform=0;
                pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_AM_ACRNG, parameterRangeNum, 0 );

                // Alert user to set up scope to trigger on a 1kHz sinewave. Sinewave lasts 10 cycles.
                pDlog->BreakWhenSelected("BEFORE 10 cycle 1kHz sinwave.\n  To view waveform, connect scope to AC Meter input and set to trigger.\n  DCTM will be connected to AC meter (Full Diff) and set to a 10 cycle 1kHz sinewave %.4fV AC Pk\n",testvoltage );
                MeterOverRange=SetDCTMWaveformAndGetACMeasureArray(Waveform,oviChannel,Period, NumofPeriods,testvoltage, sampleSize, &gs_dataArray[0], SYNCBUS_LINE_1,0);
                //Gain. source is 2*testvoltage. meter is diff so meter out is 2 X meter in.=> meterout = 4X source voltage
                double pk2pk = ArrayPeak_to_Peak(&gs_dataArray[0],sampleSize);

                gain =  pk2pk/(4.0*testvoltage);

                pDlog->DataLogReadingAndBreakOnFail(pk2pk, "ac pk-pk V", 4.0*testvoltage,0.4*testvoltage, "PK-PK Voltage", 4 );
                rtnBool &=  pDlog->DataLogParameterAndBreakOnFail( gain, FloatFormat, 5);    

                //*****************************************************************************************
                //*******************           FFT and Plot Options             **************************
                //*****************************************************************************************
                //Todo use Magfft and plot options
                bool plotEnable = Plot_AC_Meter_Ranges;
                if (plotEnable ==true)
                {
                    char plotDescription[DCTM_INFO_STRING_LEN] = "";
                    pPlot->SaveData( (char*)"/tmp/ACRangeCk.dat", &gs_dataArray[0],sampleSize );
                    sprintf(  plotDescription, "AC Meter Range Check, Slot %i, Chan %i, Range %i", Test_SlotNum, Test_ChanNum, parameterRangeNum);
                    pPlot->PlotData( true,"/tmp/ACRangeCk.dat", plotDescription, "Points",1, sampleSize, false, "Volts", -testvoltage*4.0,testvoltage*4.0, false, "Meter voltage" );
                }
                pDlog->BreakWhenSelected("AFTER 10 cycle 1kHz sinwave.\n  DCTM Connected to AC meter (Full Diff) and set to %.4fV AC Pk\n  Measured Voltage = %.4fV AC PK-PK\n  Measured voltage is 4X Force Voltage due to Connection",testvoltage,pk2pk );

            }//end if user selected range
        }//end parameter range number
        if (MeterOverRange==true)
        {
            pDlog->DefineParameter((char*)"AM_OR", 5,false,passfail,(char*)"AC Meter Over Range",(char*)"TBD");
            rtnBool &=  pDlog->DataLogParameterAndBreakOnFail(MeterOverRange);
        }
        pDlog->DataLogTestEnd(rtnBool);
    }// end if( IsUserSelectedTest() )
    if ( ConnectionMode == BACKPLANEHCLB_MODE )
    {
        pConnections->disconnect_hclb_AllBus();
    }
    pConnections->DisconnectDCAll();
    pConnections->DisconnectACAll();
    return( rtnBool );  
}

/*
//------------------------------------------------------------------------------
// Method: 			ACMeter_Clamp()
// Description:		Checks The input clamps of the meter 
//                  
// Preconditions:	
// Inputs:
// Return:          Pass/Fail
// Notes:
//-----------------------------------------------------------------------------
//Not possible to test clamps at present
//Need 20V Source to test the 17V clamps
bool dctm_ck::ACMeter_Clamp() 

{
    return TRUE;
}
*/


//------------------------------------------------------------------------------
// Method: 			ACMeter_InputImpedance()
// Description:		Checks the DUT connectiosn input impedence
// Preconditions:	
// Inputs:
// Return:          Pass/Fail
// Notes:
//------------------------------------------------------------------------------
bool dctm_ck::ACMeter_InputImpedance()
{
    bool rtnBool = true;
    DCV::DiagCriteriaFlt dlogF;
    DCV::DiagCriteriaFlt dlogI;
    
//    bool dlgBool = false; // true=pass from dlogF or dlogI between function
//    bool passBool = false; // pass/fail test result
//    int parameterRangeNum = 1;
//    int parameterRangeMax = 3;
    EV_String rangeString = "";
//    char readingDescription[DCTM_INFO_STRING_LEN] = "";
//    char breakDescription[DCTM_INFO_STRING_LEN] = "";
//    char breakString[DCTM_INFO_STRING_LEN];
    double oviCurrentMeas;
    double testvoltage = 7.0;
//    UINT oviChannel;
    signed int DCTM_Samples =1000;
//    double gs_dataArray[1000];
    bool overrange[4];
    bool MeterOverRange=false;
    STISTATUS stiStat = STISTATUS_OK;

//    unsigned long long  acImpedenceconnections12DUTLow = 
//            DCTM_AC_CONN_CONFIG_MSR_SE_NEG_LOCAL    |
//            DCTM_AC_CONN_ML_AB13                    |
//            DCTM_AC_CONN_BRD_AB1                    ;

//    unsigned long long  dcImpedenceconnections12DUTLow = 
//            DCTM_CONN_RELAY_BRD_AB1_AB12;

//    unsigned long long  acclampconnections12DUTHigh = 
//            DCTM_AC_CONN_CONFIG_MSR_SE_POS_LOCAL    |
//            DCTM_AC_CONN_BRD_AB12                   |
//            DCTM_AC_CONN_BRD_AB1                    |
//            DCTM_AC_CONN_MH_AB24                    ;

    Test_Name = "ACMeter_InputImpedance";
    pDlog->DefineTest( (char*)"ACMeter_InputImpedance", (char*)"912-1123-00F00", Test_SlotNum, Test_ChanNum, (char*)"_CHX", (char*)"_CH" );
    // Only execute selected tests
    if ( IsUserSelectedTest() && actm_present==1 )
    {
        pDlog->DataLogTestTitle();
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();
        //Input Impedence  1-------------------Test Input Impedance using OVI ----------------------
        pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_AM_IDP, 1, 0 );

        pDctmDriver->SetDefault(Test_SlotNum, Test_ChanNum);
        pDctmDriver->DisconnectAC(Test_SlotNum, Test_ChanNum,DCTM_AC_CONN_MASK);

        //pOviDriver->BoardInit(OviSlot);
g_pmu->init(Test_SlotNum); 
int pmu_chan = g_pmu->get_pmu_info()->first_channel_num;
		pDctmDriver->WaitWithSlotWrite(1000 * 30, Test_SlotNum);

        switch ( ConnectionMode )
        {
            case BACKPLANE_MODE:
            case BACKPLANEHCLB_MODE:
                pConnections->ConnectAC(Test_SlotNum, Test_ChanNum,DCTM_CONNECTION_AM_CK_INPUTIMPEDANCE_LO12);
                //pOviDriver->Connect(OviSlot, OviChan, OVI_LOCAL);
g_pmu->connect_force(Test_SlotNum, pmu_chan);  // LOCAL   ?????????????????????????????????????????????????????????????
                break;
            case ONBOARD_MODE:
            default:
                if (Test_ChanNum<=2)
                {
                   pConnections->ConnectAC(Test_SlotNum, Test_ChanNum,DCTM_CONNECTION_AM_CK_INPUTIMPEDANCE_LO12);
                   pConnections->ConnectDC(Test_SlotNum, Test_ChanNum,DCTM_CONNECTION_DM_CK_CONNECT_ABUS12);
               }
               else
               {      
                   pConnections->ConnectDC(Test_SlotNum, Test_ChanNum,DCTM_CONNECTION_DM_CK_CONNECT_ABUS34);
                   pConnections->ConnectAC(Test_SlotNum, Test_ChanNum,DCTM_CONNECTION_AM_CK_INPUTIMPEDANCE_LO34);
               }
               //pOviDriver->ConnectAnalog(OviSlot, OviChan, OVI_LOCAL);
g_pmu->connect_force(Test_SlotNum, pmu_chan);  // LOCAL
               break;
        }
        //pOviDriver->ConnectLocalGroundSense (OviSlot, VI_RELAY_CLOSE);
g_pmu->close_local_ground_sense( Test_SlotNum);
        
        pDlog->BreakWhenSelected("This Test uses the OVI to force a voltage into the AC Meter and\nmeasures the resulting current\nFor Cpk analysis the data is reported as mhos (1/ohmes)");

        //setup acmeasure
        pDctmDriver->SetACMsrRange (Test_SlotNum,Test_ChanNum,testvoltage);
        pDctmDriver->SetACMsrCapture( Test_SlotNum, Test_ChanNum, DCTM_Samples );
        pDctmDriver->SetACMsrSampleRate (Test_SlotNum,DCTM_AMSR_SAMPLE_RATE_MAX);

        //pOviDriver->SetVoltage(OviSlot, OviChan, testvoltage, 0.000005, -0.000005);
        //pOviDriver->GateOn(OviSlot, OviChan);
g_pmu->force( Test_SlotNum, pmu_chan, testvoltage, 16.0, 0.000005, 0.000005, DcvPmu::ForceVoltage);
g_pmu->gate_on( Test_SlotNum, pmu_chan);

		pDctmDriver->WaitWithSlotWrite(1000 * 50, Test_SlotNum);
        pDctmDriver->StartACMsr (Test_SlotNum, Test_ChanNum, SYNCBUS_LINE_DISABLED);
		pDctmDriver->WaitWithSlotWrite(1000 * 5, Test_SlotNum);
        stiStat=pDctmDriver->ReadACMsrCapture (Test_SlotNum, Test_ChanNum, gs_dataArray,1.0,&overrange[0]);

        if ( stiStat==STISTATUS_WARNING)
            { 
                dlogF.printf("Fail: STISTATUS_WARNING");
                rtnBool=false;
            }
       else if( stiStat==STISTATUS_ERROR)
            {
                dlogF.printf("Fail: STISTATUS_ERROR");
                rtnBool=false;
            }
       if (overrange[0] || overrange[1])
            {
                MeterOverRange = true;
                dlogF.printf("**** ERROR:AC Meter Over Range ****\n");
                rtnBool = true;
            }
        //make the current measurements and log them
g_pmu->set_measure_mode_current( Test_SlotNum, pmu_chan, 5.0e-3);
       oviCurrentMeas =0.0;
       double measI = 0.0;
       for ( int x =0; x< 64; x++) 
       {
           //oviCurrentMeas = oviCurrentMeas + pOviDriver->MeasureAverageCurrent (OviSlot, OviChan, 100);
g_pmu->measure(Test_SlotNum, pmu_chan, &measI);
oviCurrentMeas += measI;
       }
       oviCurrentMeas =oviCurrentMeas/64;

        pDlog->BreakWhenSelected("Test Positive Clamps\nOVI+ Connected to AC meter DUT High input and set to %fV DC\nCurrent Measured = %f uA\n",testvoltage,oviCurrentMeas*1000000 );

        rtnBool &= pDlog->DataLogParameterAndBreakOnFail( fabs(oviCurrentMeas/testvoltage), EngNotFormat, 4, DCV::DLOG_SCALE_AUTO); 
        //pOviDriver->SetVoltage(OviSlot, OviChan, 0.0, 0.000005, -0.000005);
g_pmu->force( Test_SlotNum, pmu_chan, 0.0, 16.0, 0.000005, 0.000005, DcvPmu::ForceVoltage);

        //********  DUT HIGH input Impedence
        pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_AM_IDN, 1, 0 ); 

        switch ( ConnectionMode )
        {
            case BACKPLANE_MODE:
            case BACKPLANEHCLB_MODE:
                pConnections->DisconnectAC(Test_SlotNum, Test_ChanNum,DCTM_CONNECTION_AM_CK_INPUTIMPEDANCE_LO12);
                pConnections->ConnectAC(Test_SlotNum, Test_ChanNum,DCTM_CONNECTION_AM_CK_INPUTIMPEDANCE_HI12);
                break;
            case ONBOARD_MODE:
            default:
                if (Test_ChanNum<=2)
                {    
                    pConnections->DisconnectAC(Test_SlotNum, Test_ChanNum,DCTM_CONNECTION_AM_CK_INPUTIMPEDANCE_LO12);
                    pConnections->ConnectAC(Test_SlotNum, Test_ChanNum,DCTM_CONNECTION_AM_CK_INPUTIMPEDANCE_HI12);
                }
                else
                {
                    pConnections->DisconnectAC(Test_SlotNum, Test_ChanNum,DCTM_CONNECTION_AM_CK_INPUTIMPEDANCE_LO34);
                    pConnections->ConnectAC(Test_SlotNum, Test_ChanNum,DCTM_CONNECTION_AM_CK_INPUTIMPEDANCE_HI34);
                }
                break;
        }
 
        //pOviDriver->SetVoltage(OviSlot, OviChan,testvoltage, 0.000005, -0.000005);
g_pmu->force( Test_SlotNum, pmu_chan, testvoltage, 16.0, 0.000005, 0.000005, DcvPmu::ForceVoltage);
g_pmu->gate_on( Test_SlotNum, pmu_chan);

        pDctmDriver->SetACMsrCapture( Test_SlotNum, Test_ChanNum, DCTM_Samples );
        pDctmDriver->SetACMsrSampleRate (Test_SlotNum,DCTM_AMSR_SAMPLE_RATE_MAX);
		pDctmDriver->WaitWithSlotWrite(1000 * 50, Test_SlotNum);
        pDctmDriver->StartACMsr (Test_SlotNum, Test_ChanNum, SYNCBUS_LINE_DISABLED);

        stiStat=pDctmDriver->ReadACMsrCapture (Test_SlotNum, Test_ChanNum, gs_dataArray,1.0,&overrange[0]);
        if ( stiStat==STISTATUS_WARNING)
        {
            dlogF.printf("Fail: STISTATUS_WARNING");
            rtnBool=false;
        }
        else if ( stiStat==STISTATUS_ERROR)
        {
            dlogF.printf("Fail: STISTATUS_ERROR");
            rtnBool=false;
        }
        if (overrange[0] || overrange[1])
        {
            MeterOverRange = true;
            dlogF.printf("**** ERROR:AC Meter Over Range ****\n");
            rtnBool = true;
        }
       oviCurrentMeas =0;
       measI = 0.0;
       for ( int x =0; x< 64; x++)
       {
           //oviCurrentMeas = oviCurrentMeas + pOviDriver->MeasureAverageCurrent (OviSlot, OviChan, 100);
g_pmu->measure(Test_SlotNum, pmu_chan, &measI);
oviCurrentMeas += measI;
       }
       oviCurrentMeas =oviCurrentMeas/64;


        pDlog->BreakWhenSelected("Test Negetive Clamps\nOVI+ Connected to AC meter DUT High input and set to %fV DC\nCurrent Measured = %f uA\n",testvoltage,oviCurrentMeas*1000000  );
        rtnBool &= pDlog->DataLogParameterAndBreakOnFail( fabs(oviCurrentMeas/testvoltage), EngNotFormat, 4, DCV::DLOG_SCALE_AUTO);

        if (MeterOverRange==true)
        {
            pDlog->DefineParameter((char*)"AM_OR",Test_ChanNum ,false,passfail,(char*)"AC Meter Over Range",(char*)"TBD");
            rtnBool &=  pDlog->DataLogParameterAndBreakOnFail(MeterOverRange);
        }

        //pOviDriver->SetVoltage(OviSlot, OviChan, 0.0, 0.000005, -0.000005);
g_pmu->force( Test_SlotNum, pmu_chan, 0.0, 16.0, 0.000005, 0.000005, DcvPmu::ForceVoltage);        
        //pOviDriver->BoardInit(OviSlot);
g_pmu->init(Test_SlotNum); 
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();
        pDctmDriver->SetDefault(Test_SlotNum);
        pDlog->DataLogTestEnd(rtnBool);
    }//end if user selected test

    return( rtnBool );
}



//------------------------------------------------------------------------------
// Method: 			ACMeter_AlternateClocking()
// Description:		Checks the meter sampling rate
//                  This test generates a 20ms pulse on the DCTM DC using the sequencher 
//                  and counts the number of msr samples that are within that pulse.Tested 
//                  at differant measure sampling rates.
//                  11/10/09 added test SPR 127142 to catch VCO and DDS errors
// Preconditions:	
// Inputs:
// Return:          Pass/Fail
// Notes:
//------------------------------------------------------------------------------
bool dctm_ck::ACMeter_AlternateClocking()
{
    bool rtnBool = true;
    DCV::DiagCriteriaFlt dlogF;
    DCV::DiagCriteriaFlt dlogI;
  
//    bool dlgBool = false; // true=pass from dlogF or dlogI between function
//    bool passBool = false; // pass/fail test result
    int parameterRangeNum = 1;
//    int parameterRangeMax = 3;
    EV_String rangeString = "";
//    char readingDescription[DCTM_INFO_STRING_LEN] = "";
//    char breakDescription[DCTM_INFO_STRING_LEN] = "";
//    char breakString[DCTM_INFO_STRING_LEN];
//    double noiseRMS;
//    double offset;
//    double Highlimit,Lowlimit;
//    double meterArrayValues[3]={0.08,0.8,8.0};          //meter gain ranges

    bool MeterOverRange = false;
//    bool isOK = false;
//    int connectionType =0;          //diff or Pseudo Diff
//    int connectionTypeMax =5;
//    unsigned long long connections;
    int sampleSize=65536;
//    double gs_dataArray[100001];

    bool overrange[4];

    double testvoltage=1;
//    const int numOfHarmonics =9;
//    double harmonicAmplitudesV[9] = {0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0};
//    double harmonicPhasesDeg[9] = {0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0 };
//    int Test_Source_RngNum = 1;
//    double mtrSamplingFreq = 1.0e6;
//    double frequency =1.0e3;
//    int Waveform=2;//Square;
//    double Period=1000;                //1Khz (period of waveform in uS)
//    double NumofPeriods=1; 
//    UINT OviChan=OVI_CHAN1;
    double TestFrequency;
    STISTATUS stiStat = STISTATUS_OK;
//    SYNCBUS_LINE syncline = SYNCBUS_LINE_1;
    int pulseCount =0;

    // Perform the test on Test_Slot and Test_Chan is test is selected
    Test_Name = "ACMeter_AlternateClocking";
    pDlog->DefineTest( (char*)"ACMeter_AlternateClocking", (char*)"912-1123-00F00", Test_SlotNum, Test_ChanNum, (char*)"_CHX", (char*)"_CH" );
    // Only execute selected tests
    if ( IsUserSelectedTest() && actm_present==1  )
    {
        pDlog->DataLogTestTitle();
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();
         // --------1----------Meter Sampling frequency tests     ---------------------
       
        pDctmDriver->SetDefault(Test_SlotNum);
        pDctmDriver->DisconnectAC(Test_SlotNum, Test_ChanNum,DCTM_AC_CONN_MASK);
        switch ( ConnectionMode )
        {
            case BACKPLANE_MODE:
            case BACKPLANEHCLB_MODE:
                pConnections->ConnectDC(Test_SlotNum, Test_ChanNum,DCTM_CONNECTION_DM_CK_SRC_TO_DUT);
                break;
            case ONBOARD_MODE:
            default:
                pConnections->ConnectDC(Test_SlotNum, Test_ChanNum,DCTM_CONNECTION_DM_CK_SRC_TO_ABUS_INT);
                break;
        }
        pConnections->ConnectAC(Test_SlotNum, Test_ChanNum,DCTM_CONNECTION_AM_CK_ALTERNATECLOCKING);
        pDctmDriver->SetACMsrRange (Test_SlotNum, Test_ChanNum,8.0);
        pDctmDriver->SetDCSrcRange (Test_SlotNum, Test_ChanNum,1.375);

        testvoltage = 1.0;
        //**************           Start of sequencer record       *************
        //pSbaDriver->ClearSequencer();
        tester->ClearSequencer();                                             // clear sequencer memory
        //pSbaDriver->StartSequenceRecording("Pulse");
        tester->StartSequenceRecording("Pulse");                              // begin record the sequence
		tester->SequenceWait( 10000 * 1.0e-6 );

        pDctmDriver->SetDCSrcOutput(Test_SlotNum, Test_ChanNum,testvoltage);
		tester->SequenceWait( 20000 * 1.0e-6 );
        pDctmDriver->SetDCSrcOutput(Test_SlotNum, Test_ChanNum,0.0);
        //pSbaDriver->EndSequenceRecording(); 
        tester->EndSequenceRecording();                                       // end record the sequence

 
      for ( unsigned int i = 0;  i < 12;  i++ )
      { 
        if (i<11)//use meter clock
        {
                TestFrequency = 0.5e6+(50e3*i);
                pDctmDriver->SetACMsrClock (Test_SlotNum, Test_ChanNum, DCTM_AMSR_CLOCK_MEASURE);
                pDctmDriver->SetACMsrSampleRate (Test_SlotNum,TestFrequency);
                        }
        else//use source clock
        {       
                TestFrequency = 768000; 
                pDctmDriver->SetACMsrClock (Test_SlotNum, Test_ChanNum, DCTM_AMSR_CLOCK_SOURCE);
                pDctmDriver->StartACSrc (Test_SlotNum, Test_ChanNum);
        }

        pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_AM_SAMPFREQ, 1, int(TestFrequency) ); // example using Spec Class 

        pDlog->BreakWhenSelected("DC Source Connected to AC Meter.\nSampling rate = %.1f.\nTrigger Scope to catch %.1fV 20ms Pulse\n",TestFrequency,testvoltage);

        pDctmDriver->SetACMsrCapture( Test_SlotNum, Test_ChanNum, sampleSize );
		pDctmDriver->WaitWithSlotWrite(1000 * 100, Test_SlotNum);
        pDctmDriver->StartACMsr (Test_SlotNum, Test_ChanNum);

        //pSbaDriver->StartSequence("Pulse");
        tester->StartSequence("Pulse");
        //pSbaDriver->WaitForSequencer();
        tester->WaitForSequencer();
        stiStat = pDctmDriver->ReadACMsrCapture (Test_SlotNum, Test_ChanNum, gs_dataArray,1.0,&overrange[0]);
        if (overrange[0] || overrange[1])
        {
            MeterOverRange = true;
            dlogF.printf("**** ERROR:AC Meter Over Range ****\n");
            rtnBool = true;
        }
        if ( stiStat==STISTATUS_WARNING)
        {
            dlogF.printf("Fail: STISTATUS_WARNING");
            rtnBool=true;
        }
 
        //******* Process Data *******
        pulseCount =0;
        bool startCount = false;
        bool inCount = false;
        bool outCount =false;
        //count how long the pulse is high (>75% of Pulse voltage)
        for ( int i = 0;  i < sampleSize;  i++ )
        {//get the pulse widths 
           //the following is required due to the slewing of the analog electronics
            if (gs_dataArray[i] > 0.05 * testvoltage) startCount = true;
            //The count below includes the wait in the data before the pulse occurs and accounts for slewing
            if (pulseCount > 200) inCount =true;               
            if ((inCount == true) && (gs_dataArray[i] < 0.95 * testvoltage)) outCount = true;
            if ((startCount == true) && (outCount == false)) pulseCount++;
        }

        pDlog->BreakWhenSelected("Number of samples in a 20ms pulse Sampled @ %.1fHz = %d\n", TestFrequency,pulseCount);

        double pulseCountNorm = (pulseCount/20000.0)/(TestFrequency/1e6);
        rtnBool &= pDlog->DataLogParameterAndBreakOnFail( pulseCountNorm, EngNotFormat, 8, DCV::DLOG_SCALE_AUTO);

    }

    bool plotEnable = Plot_AC_Meter_AlternateClocking;
    if (plotEnable ==true)
    {
        char plotDescription[DCTM_INFO_STRING_LEN] = "";
        pPlot->SaveData( (char*)"/tmp/ACRangeCk.dat", &gs_dataArray[0],sampleSize );
        sprintf(  plotDescription, "AC Meter Sample Rate Check, 20ms Pulse, Slot %i, Chan %i, Range %i", Test_SlotNum, Test_ChanNum, parameterRangeNum);
        pPlot->PlotData( true,"/tmp/ACRangeCk.dat", plotDescription, "Points",1, sampleSize, false, "Volts", -testvoltage,testvoltage*4.0, false, "Meter voltage" );
    }



      //*******************************************************************************
      //*********      Check The AC measure clock using DC square        **************
      //*********     wave and FFT on AC measure data.   SPR 127142      **************
      //*******************************************************************************
        double startV = -1.0;
        unsigned int steps = 1;
        double step =2.0;
        double frequency = 50.050050050050050050e3;
        double period =(1.0/frequency);             //-30e-9; //todo 30 nano sec adjustment when josue fixes driver
//        unsigned int triggers =1;
        double sampleFrequency = 10.0/9.99e-6/2.0;// * 1.000001;   //num of points / pulse width / 2 
        unsigned int samples =100000;
        double magArray[100001];
        unsigned int fundamentalbin = 5000;


        pDctmDriver->StopDCSrc (Test_SlotNum, Test_ChanNum);
        //setup the square wave
        pDctmDriver->SetDCSrcSignalGenerator (Test_SlotNum, Test_ChanNum, DCTM_DSRC_WAVEFORM_TRIANGLE,startV, steps,step);
        pDctmDriver->StartDCSrc (Test_SlotNum, Test_ChanNum,SYNCBUS_LINE_DISABLED,0xFFFFFFFF, period);  //run forever
		pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
        pDctmDriver->GenerateDCSelfTestTriggers(Test_SlotNum, Test_ChanNum);
        
        //set up the measure 
        pDctmDriver->SetACMsrClock (Test_SlotNum, Test_ChanNum, DCTM_AMSR_CLOCK_MEASURE);
        pDctmDriver->SetACMsrSampleRate (Test_SlotNum,sampleFrequency);
        pDctmDriver->SetACMsrCapture( Test_SlotNum, Test_ChanNum, samples );
		pDctmDriver->WaitWithSlotWrite(1000 * 3000, Test_SlotNum);
        
        pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_AM_FREQCLK, 1, 0 ); //example using Spec Class {1,1.0e-6,10.0e-9,30.0e-6}
        //start the measure
        pDctmDriver->StartACMsr (Test_SlotNum, Test_ChanNum);
        //read the data and check status
        stiStat = pDctmDriver->ReadACMsrCapture (Test_SlotNum, Test_ChanNum, gs_dataArray,1.0,&overrange[0]);           
        if (overrange[0] || overrange[1])
        {
            MeterOverRange = true;
            dlogF.printf("**** ERROR:AC Meter Over Range ****\n");
            rtnBool = true;
        }
        if ( stiStat==STISTATUS_WARNING)
        {
            dlogF.printf("Fail: STISTATUS_WARNING");
            rtnBool=true;
        }
        //do the analysis
        Magfft (samples, false, gs_dataArray , magArray);

        double fundamental =magArray[ fundamentalbin]/fabs(step);
        double binBelow = magArray[ fundamentalbin-1]/fabs(step);
        double binAbove =magArray[ fundamentalbin+1]/fabs(step);

        //datalog Fundamental
        rtnBool &= pDlog->DataLogParameterAndBreakOnFail( fundamental, EngNotFormat, 4, DCV::DLOG_SCALE_AUTO);
        //datalog one bin below Fundamental
        pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_AM_FREQCLK1, 1, 0 ); 
        rtnBool &= pDlog->DataLogParameterAndBreakOnFail( binBelow, EngNotFormat, 4, DCV::DLOG_SCALE_AUTO);
        //datalog one bin above Fundamental
        pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_AM_FREQCLK2, 1, 0 );  
        rtnBool &= pDlog->DataLogParameterAndBreakOnFail( binAbove, EngNotFormat, 4, DCV::DLOG_SCALE_AUTO);

        pDlog->BreakWhenSelected("DC Source forcing 2V 25K Square Wave into AC Meter");
 
        //*****************************************************************************************
        //*******************           FFT and Plot Options             **************************
        //*****************************************************************************************
        plotEnable = Plot_AC_Meter_AlternateClocking;
        if (plotEnable ==true)
        {


            char plotDescription[DCTM_INFO_STRING_LEN] = "";
            pPlot->SaveData( (char*)"/tmp/ACRangeCk.dat", &gs_dataArray[0],100 );
            sprintf(  plotDescription, "AC Meter Sample  Rate Check Square Wave, Slot %i, Chan %i, Range %i", Test_SlotNum, Test_ChanNum, parameterRangeNum);
            pPlot->PlotData( true,"/tmp/ACRangeCk.dat", plotDescription, "Points",1, 100, false, "Volts", step*2.0,-step*2.0, false, "Meter voltage" );


            double plotarray[100];
            for ( unsigned int i = 0;  i < 100;  i++ )
                plotarray[i] =  magArray [4950+i];
            //plotDescription[DCTM_INFO_STRING_LEN] = "";
            pPlot->SaveData( (char*)"/tmp/ACRangeCk.dat", &plotarray[0],100 );
            sprintf(  plotDescription, "AC Meter Sample Rate Check FFT, Slot %i, Chan %i, Range %i", Test_SlotNum, Test_ChanNum, parameterRangeNum);
            pPlot->PlotData( true,"/tmp/ACRangeCk.dat", plotDescription, "Points",1, 100, false, "Volts", 1e-8,step*2, true, "AC Meter Voltage" );
        }

 
        if (MeterOverRange==true)
        {
            pDlog->DefineParameter((char*)"AM_OR", 5,false,passfail,(char*)"Meter Over Range",(char*)"TBD");
            rtnBool &=  pDlog->DataLogParameterAndBreakOnFail(MeterOverRange);
        }
        pDctmDriver->StopACSrc (Test_SlotNum, Test_ChanNum);
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();
        pDctmDriver->SetDefault(Test_SlotNum);
        pDlog->DataLogTestEnd(rtnBool);

    }// end if( IsUserSelectedTest() )

    return( rtnBool );
}


//------------------------------------------------------------------------------
// Method: 			ACMeter_SyncBus()
// Description:		Checks Each syncbus line is functioning
// Preconditions:	
// Inputs:
// Return:          Pass/Fail
// Notes:
//-----------------------------------------------------------------------------
bool dctm_ck::ACMeter_SyncBus()
{
    bool rtnBool = true;
    DCV::DiagCriteriaFlt dlogF;
    DCV::DiagCriteriaFlt dlogI; 
    // AND the dlogBool result with this for each parameter
//    bool passBool = false; // pass/fail test result
//    int parameterRangeNum = 1;
//    int parameterRangeMax = 3;
    EV_String rangeString = "";
//    char readingDescription[DCTM_INFO_STRING_LEN] = "";
//    char breakDescription[DCTM_INFO_STRING_LEN] = "";
//    char breakString[DCTM_INFO_STRING_LEN];
 
    STISTATUS stiStat = STISTATUS_OK;
    bool overrange[4];
    bool MeterOverRange = false;

//    unsigned long long connections;
    int sampleSize=1000;
//    double gs_dataArray[1000];
//    double lowMeterArray[1000];
//    double sourceValRet[1000];
    double measuredVal;
    double testvoltage=1;


    Test_Name = "ACMeter_SyncBus";
    pDlog->DefineTest( (char*)"ACMeter_SyncBus", (char*)"912-1123-00F00", Test_SlotNum, Test_ChanNum, (char*)"_CHX", (char*)"_CH" );
    // Only execute selected tests
    if ( IsUserSelectedTest() && actm_present==1 /* && ConnectionMode==DCTM_DCV_CONNECTION_MODE_ONBOARD */ )
    {
        pDlog->DataLogTestTitle();
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();
        pDctmDriver->SetDefault(Test_SlotNum);
        pDctmDriver->DisconnectAC(Test_SlotNum, Test_ChanNum,DCTM_AC_CONN_MASK);
        pDctmDriver->SetACMsrConfiguration(Test_SlotNum, Test_ChanNum, DCTM_AMSR_CONFIG_DIFF);
        switch ( ConnectionMode )
        {
            case BACKPLANE_MODE:
            case BACKPLANEHCLB_MODE:
                pConnections->ConnectDC(Test_SlotNum, Test_ChanNum,DCTM_CONNECTION_DM_CK_SRC_TO_DUT);
                break;
            case ONBOARD_MODE:
            default:
                pConnections->ConnectDC(Test_SlotNum, Test_ChanNum,DCTM_CONNECTION_DM_CK_SRC_TO_ABUS);
                break;
        }

        pDlog->BreakWhenSelected("AC Meter SyncLine Test.\nAC Meter Connected to DC Source\nIterate thru the 8 synclines and trigger an AC measure.\nEach Syncline will be tested at a differant voltage.\nAC Meter Range 3.\nDC Source range 4.");

        pConnections->ConnectAC(Test_SlotNum, Test_ChanNum,DCTM_CONNECTION_AM_CK_SYNCBUS);
        pDctmDriver->SetDCSrcRange(Test_SlotNum, Test_ChanNum,11.0);
        pDctmDriver->SetDCSrcOutput(Test_SlotNum, Test_ChanNum,0.0);
        pDctmDriver->SetDCSrcOffset(Test_SlotNum, Test_ChanNum,0.0); 
        pDctmDriver->SetACMsrRange (Test_SlotNum, Test_ChanNum,11.0);

		if(g_sysPhx)
		{		
			PhxXAdapterUtils::PhxWriteReg(0x204, Test_SlotNum, 0, 0x3000000);
			PhxXAdapterUtils::PhxWriteReg(0x130, Test_SlotNum, 1, 0xaaaaaaaa);
		}
        for ( int syncline=0; syncline< 8; syncline++)
        {

                // Create parameter identifier strings
                char paramSufix[100]="";
                char descriptPrefix[200]="";
                snprintf( paramSufix, sizeof(paramSufix), "%i", syncline+1);
                snprintf( descriptPrefix, sizeof(descriptPrefix), "SyncBus%i,", syncline+1);

                // --------1----------Meter Syncline Checks     ---------------------
                pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_AM_SB,0, paramSufix,descriptPrefix); 
                testvoltage = (double)((syncline+1.0)/2.0);

                pDctmDriver->SetDCSrcOutput(Test_SlotNum, Test_ChanNum,-testvoltage);
                //Setup ACTM
                pDctmDriver->SetACMsrCapture( Test_SlotNum, Test_ChanNum, sampleSize );
                pDctmDriver->SetACMsrClock (Test_SlotNum, Test_ChanNum, DCTM_AMSR_CLOCK_MEASURE);
                pDctmDriver->SetACMsrSampleRate (Test_SlotNum,DCTM_AMSR_SAMPLE_RATE_MAX);
				//	pDctmDriver->WaitWithSlotWrite(1000 * 50, Test_SlotNum);
				pDctmDriver->WaitWithSlotWrite(1000 * 50, Test_SlotNum);
                pDctmDriver->StartACMsr (Test_SlotNum, Test_ChanNum, (SYNCBUS_LINE)syncline);   
				//	pDctmDriver->WaitWithSlotWrite(1000 * 50, Test_SlotNum);
				pDctmDriver->WaitWithSlotWrite(1000 * 50, Test_SlotNum);
                //pSbaDriver->SyncBusCPUTrigger(SbaSlot,(SYNCBUS_LINE)syncline);  
				if (g_sysPhx)
					PhxXAdapterUtils::generateEvant(Test_SlotNum,(0x1 << syncline));
				else
                	g_sync->syncBusCPUTrigger(Test_SlotNum, (SYNCBUS_LINE)syncline);
                stiStat=pDctmDriver->ReadACMsrCapture( Test_SlotNum, Test_ChanNum, gs_dataArray,5.0,&overrange[0]);


                if ( stiStat==STISTATUS_WARNING)
                {
                    dlogF.printf("Fail: STISTATUS_WARNING");
                    rtnBool=false;
                }
                else if ( stiStat==STISTATUS_ERROR)
                {
                    dlogF.printf("Fail: STISTATUS_ERROR");
                    rtnBool=false;
                }
                if (overrange[0] || overrange[1])
                {
                    MeterOverRange = true;
                    dlogF.printf("**** ERROR:AC Meter Over Range ****\n");
                    rtnBool = true;
                }


                bool plotEnable = Plot_AC_Meter_SyncBus;
                if (plotEnable ==true)
                {
                    char plotDescription[DCTM_INFO_STRING_LEN] = "";
                    pPlot->SaveData( (char*)"/tmp/ACRangeCk.dat", &gs_dataArray[0],sampleSize );
                    sprintf(  plotDescription, "AC Meter syncline Check, Slot %i, Chan %i, Connection %i", Test_SlotNum, Test_ChanNum, 1);
                    pPlot->PlotData( true,"/tmp/ACRangeCk.dat", plotDescription, "Points",1, sampleSize, false, "Volts", -8.0, +8.0, false, "Meter voltage" );
                }

                //check over range in the meter
                for (short flag = 0 ; flag < 2 ; flag++)
                    if (overrange[flag])
                    {    
                        dlogF.printf("**** ERROR: Meter Over Range ****\n");
                        MeterOverRange=true;
                        rtnBool = true;
                    }

            measuredVal=ArrayAverage(&gs_dataArray[0],sampleSize); 
            pDlog->BreakWhenSelected("Test Voltage = %.4f\nMeasured Voltage = %.4f\nMeasured Voltage is double Test voltage because connection is Differential", -testvoltage,measuredVal);
            pDlog->DataLogReadingAndBreakOnFail( measuredVal, "avg", -2.0*testvoltage, -0.1, "= -(syncline+1)" );
            rtnBool &= pDlog->DataLogParameterAndBreakOnFail(-measuredVal/(2.0*testvoltage), FloatFormat, 5);

        }//end of syncline loop
        if (MeterOverRange==true)
        {
            pDlog->DefineParameter((char*)"AM_OR", 5,false,passfail,(char*)"Meter Over Range",(char*)"TBD");
            rtnBool &=  pDlog->DataLogParameterAndBreakOnFail(MeterOverRange);
        }
        pDlog->DataLogTestEnd(rtnBool);

        // Reconnect THCTL to SyncBus
        if(g_sysPhx)
        {
            PhxXAdapterUtils::PhxWriteReg(0x204, Test_SlotNum, 0, 0x02000000);
            PhxXAdapterUtils::PhxWriteReg(0x130, Test_SlotNum, 1, 0x88888888);
        }
    }// end if( IsUserSelectedTest() )
    pConnections->DisconnectACAll();
    pConnections->DisconnectDCAll();
    return( rtnBool );
}

//------------------------------------------------------------------------------
// Method: 			ACMeter_LowPassFilter()
// Description:		Checks The Low pass filter is functioning
// Preconditions:	
// Inputs:
// Return:          Pass/Fail
// Notes:
//-----------------------------------------------------------------------------
bool dctm_ck::ACMeter_LowPassFilter()
{//  turn filter off
    bool rtnBool = true;
    DCV::DiagCriteriaFlt dlogF;
    DCV::DiagCriteriaFlt dlogI;
    // AND the dlogBool result with this for each parameter
//    bool dlgBool = false; // true=pass from dlogF or dlogI between function
//    bool passBool = false; // pass/fail test result
    int parameterRangeNum = 1;
//    int parameterRangeMax = 3;
    EV_String rangeString = "";
//    char readingDescription[DCTM_INFO_STRING_LEN] = "";
//    char breakDescription[DCTM_INFO_STRING_LEN] = "";
//    char breakString[DCTM_INFO_STRING_LEN];

    bool MeterOverRange = false;
    int sampleSize=1024;

//    double gs_dataArray[1024];
    double filterOn,filterOff;
    double testvoltage;

    double Period=1024;                //period of waveform in uS
    double NumofPeriods=1;             //number of periods to play
    int Waveform=3;                    // 0 =sineWave,1=Squarewave ,2 = triangle,3=impulse,4=noise,5=DC
    UINT OviChan=OVI_CHAN1;
                      

    SYNCBUS_LINE syncline = SYNCBUS_LINE_1;

    Test_Name = "ACMeter_LowPassFilter";
    pDlog->DefineTest( (char*)"ACMeter_LowPassFilter", (char*)"912-1123-00F00", Test_SlotNum, Test_ChanNum, (char*)"_CHX", (char*)"_CH" );
    // Only execute selected tests
    if ( IsUserSelectedTest() && actm_present==1 )
    {


        pDlog->DataLogTestTitle();
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();
        // --------1----------Meter Low Pass Filter  Checks     ---------------------
        pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_AM_FL,0,0); 
        pDctmDriver->SetDefault(Test_SlotNum);
        pDctmDriver->DisconnectAC(Test_SlotNum, Test_ChanNum,DCTM_AC_CONN_MASK);
        switch ( ConnectionMode )
        {
            case BACKPLANE_MODE:
            case BACKPLANEHCLB_MODE:
                OviChan = OVI_CHAN5;
                pConnections->ConnectDC(Test_SlotNum, Test_ChanNum,DCTM_CONNECTION_DM_CK_SRC_TO_DUT);
                break;
            case ONBOARD_MODE:
            default:
                OviChan = OVI_CHAN1;
                pConnections->ConnectDC(Test_SlotNum, Test_ChanNum,DCTM_CONNECTION_DM_CK_SRC_TO_ABUS);
                break;
        }
        pDlog->BreakWhenSelected("AC Mseaure filter\nThis test generates an impulse with the DC Source using the Sequencer\nIt then Compares the amplitude of the impulse with and \nwithout the AC measure Filter\n");

        pConnections->ConnectAC(Test_SlotNum, Test_ChanNum,DCTM_CONNECTION_AM_CK_LOWPASSFILTER);

        pDctmDriver->SetACMsrRange (Test_SlotNum, Test_ChanNum,8.0);
        pDctmDriver->SetDCMsrRange (Test_SlotNum, Test_ChanNum,8.0);
 
        testvoltage = 6.0;
        //Turn Filter On
        pDctmDriver->SetACMsrFilter(Test_SlotNum, Test_ChanNum,DCTM_AMSR_FILTER_LOWPASS_200KHZ);
        pDctmDriver->SetDCMsrFilter(Test_SlotNum, Test_ChanNum, DCTM_DMSR_FILTER_BYPASS);
		//	pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
		pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
        pDlog->BreakWhenSelected("AC Measure filter On\nConnect Scope to Output of AC Measure Filter\nSet Scope to trigger on 0.5V\n");
        Waveform=3;//impulse

        filterOn = 0.0;
        for (short n = 0 ; n < 16 ; n++)
        {
            MeterOverRange=SetDCTMWaveformAndGetACMeasureArray(Waveform,OviChan,Period, NumofPeriods,testvoltage, sampleSize, &gs_dataArray[0], syncline,100);
            filterOn = filterOn +ArrayPeak_to_Peak(&gs_dataArray[0],sampleSize);
        }
        
        pDlog->BreakWhenSelected("AC Mseaure filter Off\nAmp of measured impulse = %.4f",filterOn/16.0);

        //*****************************************************************************************
        //*******************                Plot Options                **************************
        //*****************************************************************************************
        bool plotEnable = Plot_AC_Meter_LowPassFilter;
        if (plotEnable ==true) 
        {
            char plotDescription[DCTM_INFO_STRING_LEN] = "";
            pPlot->SaveData( (char*)"/tmp/ACRangeCk.dat", &gs_dataArray[0],sampleSize );
            sprintf(  plotDescription, "AC Meter Range Check, Slot %i, Chan %i, Range %i", Test_SlotNum, Test_ChanNum, parameterRangeNum);
            pPlot->PlotData( true,"/tmp/ACRangeCk.dat", plotDescription, "Points",1, sampleSize, false, "Volts", -testvoltage,testvoltage, false, "Meter voltage" );
        }
        //Turn Filter off
        pDctmDriver->SetACMsrFilter(Test_SlotNum, Test_ChanNum,DCTM_AMSR_FILTER_BYPASS);
		//	pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
		pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
        pDlog->BreakWhenSelected("AC Mseaure filter Off\nConnect Scope to Output of AC Measure Filter\nSet Scope to trigger on 0.5V\n");

        filterOff = 0.0;
        for (short n = 0 ; n < 16 ; n++)
        {
            MeterOverRange=SetDCTMWaveformAndGetACMeasureArray(Waveform,OviChan,Period, NumofPeriods,testvoltage, sampleSize, &gs_dataArray[0], syncline,100);
            filterOff = filterOff + ArrayPeak_to_Peak(&gs_dataArray[0],sampleSize);
        }

        pDlog->BreakWhenSelected("AC Measure Filter Off\nAmp of measured impulse = %.4f",filterOff/16.0);

        rtnBool &= pDlog->DataLogParameterAndBreakOnFail( filterOn/filterOff, FloatFormat, 5);

        //*****************************************************************************************
        //*******************             Plot Options                     ************************
        //*****************************************************************************************
        if (plotEnable ==true)
        {
            char plotDescription[DCTM_INFO_STRING_LEN] = "";
            pPlot->SaveData( (char*)"/tmp/ACRangeCk.dat", &gs_dataArray[0],sampleSize );
            sprintf(  plotDescription, "AC Meter Range Check, Slot %i, Chan %i, Range %i", Test_SlotNum, Test_ChanNum, parameterRangeNum);
            pPlot->PlotData( true,"/tmp/ACRangeCk.dat", plotDescription, "Points",1, sampleSize, false, "Volts", -testvoltage,testvoltage, false, "Meter voltage" );
        }
        if (MeterOverRange==true)
        {
            pDlog->DefineParameter((char*)"AM_OR", 5,false,passfail,(char*)"Meter Over Range",(char*)"TBD");
            rtnBool &=  pDlog->DataLogParameterAndBreakOnFail(MeterOverRange);
        }

        pDlog->DataLogTestEnd(rtnBool);
    }// end if( IsUserSelectedTest() )
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();
        pDctmDriver->SetDefault(Test_SlotNum);
    return( rtnBool );

}



//------------------------------------------------------------------------------
// Method: 			ACMeter_Spectrum()
// Description:		Checks The noise spectrum of the source and 
//                  meter with the DUT Grounded
// Preconditions:	
// Inputs:
// Return:          Pass/Fail
// Notes:
//-----------------------------------------------------------------------------

bool dctm_ck::ACMeter_Spectrum()
{      

    bool rtnBool = true;
    DCV::DiagCriteriaFlt dlogF;
    DCV::DiagCriteriaFlt dlogI;
    // AND the dlogBool result with this for each parameter
//    bool dlgBool = false; // true=pass from dlogF or dlogI between function
//    bool passBool = false; // pass/fail test result
//    int parameterRangeNum = 1;
//    int parameterRangeMax = 3;
    EV_String rangeString = "";
//    char readingDescription[DCTM_INFO_STRING_LEN] = "";
//    char breakDescription[DCTM_INFO_STRING_LEN] = "";
//    char breakString[DCTM_INFO_STRING_LEN];
    double noiseRMS;
    double offset;

    bool overrange[4];
    double meterArrayValues[3]={0.07,0.7,7.0};          //meter gain ranges
//    unsigned int DCTM_Samples;                                    //number of samples to acquire
    bool MeterOverRange = false;
//    bool isOK = false;

//    unsigned long long connections;

    double sampleRate = 1000000;
    int  sampleSize =int(500000/(sampleRate/1000000));

//    double gs_dataArray[500000];
//    double gs_FFTNoiseArray[250000];
//    double gs_FFTNoiseArrayBW[250000];
 
    double FFTNoise=0;
    int startNoiseFreq;//hz
    int stopNoiseFreq;//hz
    double binSize;
    int startNoiseFreqBin;
    int stopNoiseFreqBin;
    int numOfBins;

    const int numOfSpurs =10;
    double spurMagArray[numOfSpurs];
    double spurFreqArray[numOfSpurs];

    STISTATUS stiStat = STISTATUS_OK;
//    SYNCBUS_LINE syncline = SYNCBUS_LINE_1;

    // Perform the test on Test_Slot and Test_Chan is test is selected
    Test_Name = "ACMeter_Spectrum";
    pDlog->DefineTest( (char*)"ACMeter_Spectrum", (char*)"912-1123-00F00", Test_SlotNum, Test_ChanNum, (char*)"_CHX", (char*)"_CH" );
    // Only execute selected tests
    if ( IsUserSelectedTest() && actm_present==1 )
    { 
        pDlog->DataLogTestTitle();
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();
        for (int  rangeNum=1; rangeNum<4; rangeNum++)
        {
            if ( IsUserSelectedRange( rangeNum )==false ) continue;
            {


                pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_AM_NRMS,rangeNum,0 ); // example using Spec Class
                pDctmDriver->SetDefault(Test_SlotNum,Test_ChanNum);
                pDctmDriver->DisconnectAC(Test_SlotNum, Test_ChanNum,DCTM_AC_CONN_MASK);
                // BackplaneHclb : Meter to Hclb Ground.
                pConnections->ConnectAC(Test_SlotNum, Test_ChanNum,DCTM_CONNECTION_AM_CK_SPECTRUM);

                pDctmDriver->SetACMsrRange(Test_SlotNum, Test_ChanNum,meterArrayValues[rangeNum-1]);

                if (DebugACMsrBitMask&4)
                    pDctmDriver->SetACMsrFilter (Test_SlotNum, Test_ChanNum, DCTM_AMSR_FILTER_BYPASS);
                else
                    pDctmDriver->SetACMsrFilter (Test_SlotNum, Test_ChanNum, DCTM_AMSR_FILTER_LOWPASS_200KHZ);

                pDlog->BreakWhenSelected("AC Meter inputs grounded %d\n");
                //setup acmeasure
                pDctmDriver->SetACMsrClock (Test_SlotNum, Test_ChanNum,DCTM_AMSR_CLOCK_MEASURE);

                pDctmDriver->SetACMsrSampleRate (Test_SlotNum,sampleRate);


                pDctmDriver->SetACMsrCapture( Test_SlotNum, Test_ChanNum, sampleSize);
				//	pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
				pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

                pDctmDriver->StartACMsr (Test_SlotNum, Test_ChanNum);

                stiStat = pDctmDriver->ReadACMsrCapture (Test_SlotNum, Test_ChanNum,&gs_dataArray[0],1.000,&overrange[0]);

                if ( stiStat==STISTATUS_WARNING)
                {
                    dlogF.printf("Fail: STISTATUS_WARNING");
                    rtnBool=false;
                }
                else if ( stiStat==STISTATUS_ERROR)
                {
                    dlogF.printf("Fail: STISTATUS_ERROR");
                    rtnBool=false;
                }
                if (overrange[0] || overrange[1])
                {
                    MeterOverRange = true;
                    dlogF.printf("**** ERROR:AC Meter Over Range ****\n");
                    rtnBool = true;
                }
 
                offset = ArrayRemoveDC(&gs_dataArray[0],sampleSize);
                noiseRMS = ArrayRMS(&gs_dataArray[0],sampleSize);

                rtnBool &= pDlog->DataLogParameterAndBreakOnFail( noiseRMS, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO);

                pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_AM_OFF,rangeNum,0 );
                rtnBool &= pDlog->DataLogParameterAndBreakOnFail( offset, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO);

                pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_AM_FFTN,rangeNum,0 );

                Magfft( sampleSize, true, gs_dataArray, gs_FFTNoiseArray );

                // *****************************************************************************************
                // *******************          Set the noise test 40-200k band        ********************
                // *****************************************************************************************
                startNoiseFreq=40;//hz

                if (DebugACMsrBitMask&8)
                    stopNoiseFreq=int(sampleRate/2);//hz
                else
                    stopNoiseFreq=200000;//hz

                binSize = (sampleRate/(double)sampleSize);
                startNoiseFreqBin=int((double)startNoiseFreq/(binSize));
                stopNoiseFreqBin=int(double(stopNoiseFreq)/(binSize));
                numOfBins = stopNoiseFreqBin -startNoiseFreqBin;

                FFTNoise=pACInstrument->SqrtSumSqs( gs_FFTNoiseArray, int(sampleSize/2), int(sampleSize/2)-1, startNoiseFreqBin, stopNoiseFreqBin,false, false, false, true, false, binSize );
                rtnBool &= pDlog->DataLogParameterAndBreakOnFail( FFTNoise, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO);

                pACInstrument->GetSpursMagAndFreqArrays( gs_FFTNoiseArray,int(sampleSize/2), int(sampleSize/2),binSize ,startNoiseFreqBin,stopNoiseFreqBin,numOfSpurs,spurMagArray,spurFreqArray );
                //datalog the spurs
                for ( int x =0; x< numOfSpurs; x++)
                {
                    pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_AM_SPA, rangeNum, x+1 ); 
                    rtnBool &= pDlog->DataLogParameterAndBreakOnFail( spurMagArray[x], EngNotFormat, 5, DCV::DLOG_SCALE_AUTO);
                
                    pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_AM_SPF, rangeNum, x+1 ); 
                    rtnBool &= pDlog->DataLogParameterAndBreakOnFail(spurFreqArray[x], EngNotFormat, 5, DCV::DLOG_SCALE_KILO);
                }

                //plot data
                bool plotEnable = Plot_AC_Meter_Spectrum;
                if (plotEnable ==true)
                {
                    int x=0;
                    for ( int n = startNoiseFreqBin;n < stopNoiseFreqBin; n++)
                    {
                        gs_FFTNoiseArrayBW[x]= gs_FFTNoiseArray[n];
                        x++;
                    }
                    char plotDescription[DCTM_INFO_STRING_LEN] = "";
                    pPlot->SaveData( (char*)"/tmp/ACRangeCk.dat", &gs_FFTNoiseArrayBW[0],numOfBins );
                    if (DebugACMsrBitMask&4)
                        sprintf(  plotDescription, "AC Meter FFT Noise Filter Off(%dHz-%dHz) Check,%.1f SPS , Slot %i, Chan %i, Range %i",startNoiseFreq,stopNoiseFreq, sampleRate ,Test_SlotNum, Test_ChanNum, rangeNum);
                    else
                        sprintf(  plotDescription, "AC Meter FFT Noise (%dHz-%dHz) Check , %.1f SPS ,Slot %i, Chan %i, Range %i",startNoiseFreq,stopNoiseFreq, sampleRate,Test_SlotNum, Test_ChanNum, rangeNum);
                    pPlot->PlotData( true,"/tmp/ACRangeCk.dat", plotDescription, "Hz",0, (double)numOfBins, false, "Volts RMS", 0.000000001,0.00010, true, "Meter voltage",true,false,10,startNoiseFreq,stopNoiseFreq );
                }//end of plot
                // *****************************************************************************************
                // *******************     End of Noise test 40-200k band                  *****************
                // *****************************************************************************************


                // *****************************************************************************************
                // *******************          Noise test 40-22k band                     *****************
                // *****************************************************************************************
                pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_AM_FFTNA,rangeNum,0 ); 
                if (DebugACMsrBitMask&16)
                {
                    startNoiseFreq=0;//hz
                    stopNoiseFreq=1000;//hz
                }
                else
                {
                    startNoiseFreq=40;//hz
                    stopNoiseFreq=22000;//hz
                }
                startNoiseFreqBin=int((double)startNoiseFreq/(binSize));
                stopNoiseFreqBin=int(double(stopNoiseFreq)/(binSize));
                numOfBins = stopNoiseFreqBin -startNoiseFreqBin;

                FFTNoise=pACInstrument->SqrtSumSqs( gs_FFTNoiseArray, int(sampleSize/2), int(sampleSize/2)-1, startNoiseFreqBin, stopNoiseFreqBin,false, false, false, true, false, binSize );
                rtnBool &= pDlog->DataLogParameterAndBreakOnFail( FFTNoise, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO);

                pACInstrument->GetSpursMagAndFreqArrays( gs_FFTNoiseArray,int(sampleSize/2), int(sampleSize/2),binSize ,startNoiseFreqBin,stopNoiseFreqBin,numOfSpurs,spurMagArray,spurFreqArray );
                //datalog the spurs
                for ( int x =0; x< numOfSpurs; x++)
                {
                    pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_AM_SAPA, rangeNum, x+1 ); 
                    rtnBool &= pDlog->DataLogParameterAndBreakOnFail( spurMagArray[x], EngNotFormat, 5, DCV::DLOG_SCALE_AUTO);
                
                    pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_AM_SAPF, rangeNum, x+1 ); 
                    rtnBool &= pDlog->DataLogParameterAndBreakOnFail(spurFreqArray[x], EngNotFormat, 5, DCV::DLOG_SCALE_KILO);
                }

                if (plotEnable ==true)
                {
                    int x=0;
                    for ( int n = startNoiseFreqBin;n < stopNoiseFreqBin; n++)
                    {
                        gs_FFTNoiseArrayBW[x]= gs_FFTNoiseArray[n];
                        x++;
                    }
                    char plotDescription[DCTM_INFO_STRING_LEN] = "";
                    pPlot->SaveData( (char*)"/tmp/ACRangeCk.dat", &gs_FFTNoiseArrayBW[0],numOfBins );
                    if (DebugACMsrBitMask&4)
                        sprintf(  plotDescription, "AC Meter Direct FFT Noise No Filter(%dHz-%dHz) Check,%.1f SPS ,Slot %i, Chan %i, Range %i",startNoiseFreq,stopNoiseFreq, sampleRate,Test_SlotNum, Test_ChanNum, rangeNum);
                    else
                        sprintf(  plotDescription, "AC Meter Direct FFT Noise (%dHz-%dHz) Check, %.1f SPS,Slot %i, Chan %i, Range %i",startNoiseFreq,stopNoiseFreq, sampleRate,Test_SlotNum, Test_ChanNum, rangeNum);
                    pPlot->PlotData( true,"/tmp/ACRangeCk.dat", plotDescription, "Hz",0, (double)numOfBins, false, "Volts RMS", 0.000000001,0.00010, true, "Meter voltage",true,false,10,startNoiseFreq,stopNoiseFreq );
                }
                // *****************************************************************************************
                // *******************           End of Noise test 20-22k band            ******************
                // *****************************************************************************************

                // *****************************************************************************************
                // *******************          Noise test 10-22k band  AWeight         ********************
                // *****************************************************************************************
                  
                pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_AM_NAWG,rangeNum,0 ); 

                if (DebugACMsrBitMask&16)
                {
                    startNoiseFreq=0;//hz
                    stopNoiseFreq=1000;//hz
                }
                else
                {
                    startNoiseFreq=10;//hz
                    stopNoiseFreq=22000;//hz
                }
                startNoiseFreqBin=int((double)startNoiseFreq/(binSize));
                stopNoiseFreqBin=int(double(stopNoiseFreq)/(binSize));

                numOfBins = stopNoiseFreqBin -startNoiseFreqBin;

                FFTNoise=pACInstrument->SqrtSumSqs( gs_FFTNoiseArray, int(sampleSize/2), int(sampleSize/2)-1, startNoiseFreqBin, stopNoiseFreqBin,false, false, false, true, true, binSize );
                rtnBool &= pDlog->DataLogParameterAndBreakOnFail( FFTNoise, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO);
               
                //aweight the array
                int x=0;
                for ( int n = startNoiseFreqBin;n < stopNoiseFreqBin; n++)
                {
                    gs_FFTNoiseArrayBW[x]= gs_FFTNoiseArray[n] * pACInstrument->AWeight((double)n*binSize);
                    x++;
                }
 
                pACInstrument->GetSpursMagAndFreqArrays( gs_FFTNoiseArrayBW,numOfBins, int(sampleSize/2),binSize ,0,numOfBins-1,numOfSpurs,spurMagArray,spurFreqArray );

                //datalog the spurs
                for ( int x =0; x< numOfSpurs; x++)
                {
                    pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_AM_SAWG, rangeNum, x+1 ); 
                    rtnBool &= pDlog->DataLogParameterAndBreakOnFail( spurMagArray[x], EngNotFormat, 5, DCV::DLOG_SCALE_AUTO);
                
                    pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_AM_SFWG, rangeNum, x+1 ); 
                    rtnBool &= pDlog->DataLogParameterAndBreakOnFail(spurFreqArray[x], EngNotFormat, 5, DCV::DLOG_SCALE_KILO);
                }

                if (plotEnable ==true)
                {
                    char plotDescription[DCTM_INFO_STRING_LEN] = "";
                    pPlot->SaveData( (char*)"/tmp/ACRangeCk.dat", &gs_FFTNoiseArrayBW[0],numOfBins );
                    if (DebugACMsrBitMask&4)
                        sprintf(  plotDescription, "AC Meter Direct FFT Noise AWeight No Filter(%dHz-%dHz) Check,%.1f SPS ,Slot %i, Chan %i, Range %i",startNoiseFreq,stopNoiseFreq, sampleRate,Test_SlotNum, Test_ChanNum, rangeNum);
                    else
                        sprintf(  plotDescription, "AC Meter Direct FFT Noise AWeight (%dHz-%dHz) Check, %.1f SPS,Slot %i, Chan %i, Range %i",startNoiseFreq,stopNoiseFreq, sampleRate,Test_SlotNum, Test_ChanNum, rangeNum);
                    pPlot->PlotData( true,"/tmp/ACRangeCk.dat", plotDescription, "Hz",0, (double)numOfBins, false, "Volts RMS", 0.000000001,0.00010, true, "Meter voltage",true,false,10,startNoiseFreq,stopNoiseFreq );
                }
                
                // *****************************************************************************************
                // *******************           End of Noise test 20-22k AWeight band         *************
                // *****************************************************************************************

                if ( HasUserRequestedReset()==true ) break;
                pDctmDriver->SetDefault(Test_SlotNum, Test_ChanNum);

                }//user selected range
            if ( HasUserRequestedReset()==true ) break;
        }//end parameter range number


        if (MeterOverRange==true)
        {
            pDlog->DefineParameter((char*)"AM_OR", 5,false,passfail,(char*)"Meter Over Range",(char*)"TBD");
            rtnBool &=  pDlog->DataLogParameterAndBreakOnFail(MeterOverRange);
        }
        pDlog->DataLogTestEnd(rtnBool);
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();
        pDctmDriver->SetDefault(Test_SlotNum, Test_ChanNum);
        pDctmDriver->StopACSrc(Test_SlotNum, Test_ChanNum); 

        pConnections->DisconnectACAll(); // debug

    }// end if( IsUserSelectedTest() )


    return( rtnBool );

}

//------------------------------------------------------------------------------
// Method: 			ACMeter_Null_Spectrum()
// Description:		Checks The Meter Null spectrum and offset
// Preconditions:	
// Inputs:
// Return:          Pass/Fail
// Notes:
//-----------------------------------------------------------------------------

bool dctm_ck::ACMeter_Null_Spectrum()

{
    bool rtnBool = true;
    bool measBool = true;    // Used to check the return of the get measure status
    DCV::DiagCriteriaFlt dlogF;
    DCV::DiagCriteriaFlt dlogI;
    // AND the dlogBool result with this for each parameter
//    bool dlgBool = false; // true=pass from dlogF or dlogI between function
//    bool passBool = false; // pass/fail test result
    int parameterRangeNum = 1;
//    int parameterRangeMax = 3;
    EV_String rangeString = "";
//    char readingDescription[DCTM_INFO_STRING_LEN] = "";
//    char breakDescription[DCTM_INFO_STRING_LEN] = "";
//    char breakString[DCTM_INFO_STRING_LEN];
    double noiseRMS;
    double offset;

//    bool overrange[4];
//    double meterArrayValues[3]={0.07,0.7,7.0};          //meter gain ranges
//    unsigned int DCTM_Samples;                                    //number of samples to acquire
//    bool MeterOverRange = false;
//    bool isOK = false;
    DCTM_AMSR_CONFIG frontEndEnum;
    DctmDcvConnectACEnum ACConnection;

    double sampleRate = 1000000;
    int  sampleSize =int(500000/(sampleRate/1000000));

//    double gs_dataArray[500000];
//    double gs_FFTNoiseArray[250000];
//    double gs_FFTNoiseArrayBW[250000];
 
    double FFTNoise=0;
    int startNoiseFreq;//hz
    int stopNoiseFreq;//hz
    double binSize;
    int startNoiseFreqBin;
    int stopNoiseFreqBin;
    int numOfBins;

    const int numOfSpurs =10;
    double spurMagArray[numOfSpurs];
    double spurFreqArray[numOfSpurs];
    int x;



//    STISTATUS stiStat = STISTATUS_OK;
//    SYNCBUS_LINE syncline = SYNCBUS_LINE_1;

    Test_Name = "ACMeter_Null_Spectrum";
    pDlog->DefineTest( (char*)"ACMeter_Null_Spectrum", (char*)"912-1123-00F00", Test_SlotNum, Test_ChanNum, (char*)"_CHX", (char*)"_CH" );
    if ( IsUserSelectedTest() && actm_present==1 && ConnectionMode == DCTM_DCV_CONNECTION_MODE_ONBOARD )
    {             
        pDlog->DataLogTestTitle();
        pDctmDriver->SetDefault(Test_SlotNum, Test_ChanNum);
        // Test all Ranges
        for ( DCTM_AMSR_RANGE rangeEnum=DCTM_AMSR_RANGE_0_16V; rangeEnum<DCTM_AMSR_RANGE_NUM; rangeEnum = DCTM_AMSR_RANGE(rangeEnum+1) )
        {
            parameterRangeNum=(int)rangeEnum+1;
            rangeString = "";
            rangeString.concatSprintf( "Range%d", parameterRangeNum );
            // Only execute selected ranges
            if ( IsUserSelectedRange( parameterRangeNum )==false ) continue;

            for ( DCTM_AMSR_CONN_NULL connEnum = DCTM_AMSR_CONN_NULL_DIFF; connEnum<=DCTM_AMSR_CONN_NULL_DIFF; connEnum = DCTM_AMSR_CONN_NULL(connEnum+1) )
            {
                    switch (connEnum)
                    {
                        case DCTM_AMSR_CONN_NULL_DIFF:
                        frontEndEnum = DCTM_AMSR_CONFIG_DIFF_NULL;
                        ACConnection =  DCTM_CONNECTION_AM_CV_NULL_DIFF_OFFSET;
                        pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_NMD_NRMS,parameterRangeNum,0 ); 
                        break;
                        case DCTM_AMSR_CONN_NULL_SE_POS:
                        frontEndEnum = DCTM_AMSR_CONFIG_SE_POS_NULL;
                        ACConnection =  DCTM_CONNECTION_AM_CV_NULL_SEP_OFFSET;
                        pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_NMD_NRMS,parameterRangeNum,0 ); 
                        break;
                        case DCTM_AMSR_CONN_NULL_SE_NEG://no SEN Cal Factors
                        frontEndEnum = DCTM_AMSR_CONFIG_SE_NEG_NULL;
                        ACConnection =  DCTM_CONNECTION_AM_CV_NULL_SEN_OFFSET;
                        break;
                        default:
                        frontEndEnum = DCTM_AMSR_CONFIG_DIFF_NULL;
                        break;
                    }
					pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
                    pDctmDriver->DisconnectAC(Test_SlotNum, Test_ChanNum,( DCTM_AC_CONN_FH_FHB  | DCTM_AC_CONN_FL_FLB ));
					pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);


                    unsigned long long DisconnectRelays = DCTM_AC_CONN_FH_FHB  | DCTM_AC_CONN_FL_FLB | DCTM_AC_CONN_FL_DUT |DCTM_AC_CONN_FH_DUT;

                    //-------------------------------------------------------------------------------
                    // Perform FFT Averaging - fftAvgNum number of averages
                    //-------------------------------------------------------------------------------
    
//                    int binFreqIdx;
                    int fftIdx = 0;
                    int fftAvgNum = 9;
                    int freqDataLen = sampleSize/2;
    
                    for (fftIdx = 0; fftIdx < fftAvgNum; fftIdx++ )
                    {
                        //take offset measurement
                        measBool = pACInstrument->GetTestMeasureArray( Test_SlotNum, Test_ChanNum, parameterRangeNum,
                                                            frontEndEnum,           
                                                            DCTM_AMSR_FILTER_LOWPASS_200KHZ,
                                                            sampleSize, 
                                                            gs_dataArray, 
                                                            false,
                                                            1.0e6,
                                                            0.01,
                                                            SYNCBUS_LINE_DISABLED,
                                                            ACConnection ,
                                                            1000.0,
                                                            1,
                                                            DisconnectRelays   
                                                          );

                        if(measBool==false) dlogF.printf("Fail: Meter Capture Over Range.\n");

                        rtnBool &= measBool;
    
                        pDlog->BreakWhenSelected("Null Meter Offset connections");
                        offset = ArrayRemoveDC(&gs_dataArray[0],sampleSize);
                        noiseRMS = ArrayRMS(&gs_dataArray[0],sampleSize);
    
                        //do fft
                        Magfft( sampleSize, true, gs_dataArray, gs_FFTNoiseArray );
    
     
                        // Copy array
                        for (int binFreqIdx = 0; binFreqIdx < freqDataLen; binFreqIdx++)
                        {
                            fFreqMagAvgDataArray[binFreqIdx][fftIdx] = gs_FFTNoiseArray[binFreqIdx]; 
                        }
    
                    } // for(int fftIdx
    
                    // Average each frequency bin of every FFT capture together
                    for (int binFreqIdx = 0; binFreqIdx < freqDataLen; binFreqIdx++)
                    {
                        gs_FFTNoiseArray[binFreqIdx]= 0;
                        for (fftIdx = 0; fftIdx < fftAvgNum; fftIdx++ )
                        {
                            gs_FFTNoiseArray[binFreqIdx] += fFreqMagAvgDataArray[binFreqIdx][fftIdx]; 
                        }
    
                        // average the bin
                        gs_FFTNoiseArray[binFreqIdx] /= fftAvgNum; 
                    }
    
                    //-------------------------------------------------------------------------------
                    // End of FFT Averaging 
                    //-------------------------------------------------------------------------------
    
    
                    rtnBool &= pDlog->DataLogParameterAndBreakOnFail( noiseRMS, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO);
    
                    if (connEnum==DCTM_AMSR_CONN_NULL_DIFF)
                        pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_NMD_OFF,parameterRangeNum,0 ); 
                    else
                        pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_NMP_OFF,parameterRangeNum,0 );
    
                    rtnBool &= pDlog->DataLogParameterAndBreakOnFail( offset, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO);

                    //*****************************************************************************************
                    //*******************          Set the noise test 22K-200k band        ********************
                    //*****************************************************************************************
                    if (connEnum==DCTM_AMSR_CONN_NULL_DIFF)
                        pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_NMD_FFTN,parameterRangeNum,0 ); 
                    else
                        pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_NMP_FFTN,parameterRangeNum,0 );
    
                    startNoiseFreq=22000;//hz
                    stopNoiseFreq=200000;//hz
                    binSize = (1000000.0/(double)sampleSize);
                    startNoiseFreqBin=int((double)startNoiseFreq/(binSize));
                    stopNoiseFreqBin=int(double(stopNoiseFreq)/(binSize));
                    numOfBins = stopNoiseFreqBin -startNoiseFreqBin;

                    FFTNoise=pACInstrument->SqrtSumSqs( gs_FFTNoiseArray, int(sampleSize/2), int(sampleSize/2)-1, startNoiseFreqBin, stopNoiseFreqBin,false, false, false, true, false, binSize );
                    rtnBool &= pDlog->DataLogParameterAndBreakOnFail( FFTNoise, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO);
    
                    x=0;
                    for ( int n = startNoiseFreqBin;n < stopNoiseFreqBin; n++)
                    {
                        gs_FFTNoiseArrayBW[x]=gs_FFTNoiseArray[n];
                        x++;
                    }

                    pACInstrument->GetSpursMagAndFreqArrays( gs_FFTNoiseArray,int(sampleSize/2), int(sampleSize/2),binSize ,startNoiseFreqBin,stopNoiseFreqBin,numOfSpurs,spurMagArray,spurFreqArray );

                    for ( int n = 0;n < numOfSpurs; n++)
                    {
                        
                        if (connEnum==DCTM_AMSR_CONN_NULL_DIFF)
                        {
                            pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_NMD_SPA, parameterRangeNum, n+1 ); 
                            rtnBool &= pDlog->DataLogParameterAndBreakOnFail( spurMagArray[n], EngNotFormat, 5, DCV::DLOG_SCALE_AUTO);
                        
                            pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_NMD_SPF, parameterRangeNum, n+1 ); 
                            rtnBool &= pDlog->DataLogParameterAndBreakOnFail(spurFreqArray[n], EngNotFormat, 5, DCV::DLOG_SCALE_KILO);
                        }
                        else
                        {
                            pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_NMP_SPA, parameterRangeNum, n+1 ); 
                            rtnBool &= pDlog->DataLogParameterAndBreakOnFail( spurMagArray[n], EngNotFormat, 5, DCV::DLOG_SCALE_AUTO);
                        
                            pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_NMP_SPF, parameterRangeNum, n+1 ); 
                            rtnBool &= pDlog->DataLogParameterAndBreakOnFail(spurFreqArray[n], EngNotFormat, 5, DCV::DLOG_SCALE_KILO);
                        }
                    }

                    bool plotEnable = Plot_AC_Meter_Spectrum;
                    if (plotEnable ==true)
                    {
                        char plotDescription[DCTM_INFO_STRING_LEN] = "";
                        pPlot->SaveData( (char*)"/tmp/ACRangeCk.dat", &gs_FFTNoiseArrayBW[0],numOfBins );
                        sprintf(  plotDescription, "AC Meter Null FFT Noise (%dHz-%dHz) Check, Slot %i, Chan %i, Range %i",startNoiseFreq,stopNoiseFreq, Test_SlotNum, Test_ChanNum, parameterRangeNum);
                        pPlot->PlotData( true,"/tmp/ACRangeCk.dat", plotDescription, "Hz",0, (double)numOfBins, false, "Volts RMS", 0.000000001,0.0010, true, "Meter voltage",true,false,10,startNoiseFreq,stopNoiseFreq );
                    }
    
    
                    //*****************************************************************************************
                    //*******************       End of Noise test 22K-200K band               *****************
                    //*****************************************************************************************

                    //*****************************************************************************************
                    //*******************          Set the noise test 40-22k band        ********************
                    //*****************************************************************************************

                    if (connEnum==DCTM_AMSR_CONN_NULL_DIFF)
                        pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_NMAD_FFTN,parameterRangeNum,0 ); 
                    else
                        pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_NMAP_FFTN,parameterRangeNum,0 );
     
                    startNoiseFreq=40;//hz
                    stopNoiseFreq=22000;//hz
                    binSize = (1000000.0/(double)sampleSize);
                    startNoiseFreqBin=int((double)startNoiseFreq/(binSize));
                    stopNoiseFreqBin=int(double(stopNoiseFreq)/(binSize));
                    numOfBins = stopNoiseFreqBin -startNoiseFreqBin;

                    FFTNoise=pACInstrument->SqrtSumSqs( gs_FFTNoiseArray, int(sampleSize/2), int(sampleSize/2)-1, startNoiseFreqBin, stopNoiseFreqBin,false, false, false, true, false, binSize );
                    rtnBool &= pDlog->DataLogParameterAndBreakOnFail( FFTNoise, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO);

                    pACInstrument->GetSpursMagAndFreqArrays( gs_FFTNoiseArray,int(sampleSize/2), int(sampleSize/2),binSize ,startNoiseFreqBin,stopNoiseFreqBin,numOfSpurs,spurMagArray,spurFreqArray );

                        
                    for ( int n = 0;n < numOfSpurs; n++)
                    {
                        if (connEnum==DCTM_AMSR_CONN_NULL_DIFF)
                        {
                            pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_NMAD_SPA, parameterRangeNum, n+1 ); 
                            rtnBool &= pDlog->DataLogParameterAndBreakOnFail( spurMagArray[n], EngNotFormat, 5, DCV::DLOG_SCALE_AUTO);
                    
                            pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_NMAD_SPF, parameterRangeNum, n+1 ); 
                            rtnBool &= pDlog->DataLogParameterAndBreakOnFail(spurFreqArray[n], EngNotFormat, 5, DCV::DLOG_SCALE_KILO);
                        }
                        else
                        {
                            pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_NMAP_SPA, parameterRangeNum, n+1 ); 
                            rtnBool &= pDlog->DataLogParameterAndBreakOnFail( spurMagArray[n], EngNotFormat, 5, DCV::DLOG_SCALE_AUTO);
                    
                            pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_NMAP_SPF, parameterRangeNum, n+1 ); 
                            rtnBool &= pDlog->DataLogParameterAndBreakOnFail(spurFreqArray[n], EngNotFormat, 5, DCV::DLOG_SCALE_KILO);
                        }
                    }

                    if (plotEnable ==true)
                    {
                        char plotDescription[DCTM_INFO_STRING_LEN] = "";
                        pPlot->SaveData( (char*)"/tmp/ACRangeCk.dat", &gs_FFTNoiseArrayBW[0],numOfBins );
                        sprintf(  plotDescription, "AC Meter Null FFT Noise (%dHz-%dHz) Check, Slot %i, Chan %i, Range %i",startNoiseFreq,stopNoiseFreq, Test_SlotNum, Test_ChanNum, parameterRangeNum);
                        pPlot->PlotData( true,"/tmp/ACRangeCk.dat", plotDescription, "Hz",0, (double)numOfBins, false, "Volts RMS", 0.000000001,0.0010, true, "Meter voltage",true,false,10,startNoiseFreq,stopNoiseFreq );
                    }
                    //*****************************************************************************************
                    //*******************     End of Noise test 40-22k band        ******************
                    //*****************************************************************************************


                    //*****************************************************************************************
                    //*******************          Noise test 10-22k band  AWeight         ********************
                    //*****************************************************************************************
                  
                    pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_ANM_NAWG,parameterRangeNum,0 ); 
    
                    if (DebugACMsrBitMask&16)
                    {
                        startNoiseFreq=0;//hz
                        stopNoiseFreq=1000;//hz
                    }
                    else
                    {
                        startNoiseFreq=10;//hz
                        stopNoiseFreq=22000;//hz
                    }
                    startNoiseFreqBin=int((double)startNoiseFreq/(binSize));
                    stopNoiseFreqBin=int(double(stopNoiseFreq)/(binSize));
    
                    numOfBins = stopNoiseFreqBin -startNoiseFreqBin;
    
                    FFTNoise=pACInstrument->SqrtSumSqs( gs_FFTNoiseArray, int(sampleSize/2), int(sampleSize/2)-1, startNoiseFreqBin, stopNoiseFreqBin,false, false, false, true, true, binSize );
                    rtnBool &= pDlog->DataLogParameterAndBreakOnFail( FFTNoise, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO);
                   
                    //aweight the array
                    int x=0;
                    for ( int n = startNoiseFreqBin;n < stopNoiseFreqBin; n++)
                    {
                        gs_FFTNoiseArrayBW[x]= gs_FFTNoiseArray[n] * pACInstrument->AWeight((double)n*binSize);
                        x++;
                    }
     
                    pACInstrument->GetSpursMagAndFreqArrays( gs_FFTNoiseArrayBW,numOfBins, int(sampleSize/2),binSize ,0,numOfBins-1,numOfSpurs,spurMagArray,spurFreqArray );
    
                    //datalog the spurs
                    for ( int x =0; x< numOfSpurs; x++)
                    {
                        pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_ANM_SAWG, parameterRangeNum, x+1 ); 
                        rtnBool &= pDlog->DataLogParameterAndBreakOnFail( spurMagArray[x], EngNotFormat, 5, DCV::DLOG_SCALE_AUTO);
                    
                        pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_ANM_SFWG, parameterRangeNum, x+1 ); 
                        rtnBool &= pDlog->DataLogParameterAndBreakOnFail(spurFreqArray[x], EngNotFormat, 5, DCV::DLOG_SCALE_KILO);
                    }
    
                    if (plotEnable ==true)
                    {
                        char plotDescription[DCTM_INFO_STRING_LEN] = "";
                        pPlot->SaveData( (char*)"/tmp/ACRangeCk.dat", &gs_FFTNoiseArrayBW[0],numOfBins );
                        if (DebugACMsrBitMask&4)
                            sprintf(  plotDescription, "AC Meter Null FFT Noise AWeight No Filter(%dHz-%dHz) Check,%.1f SPS ,Slot %i, Chan %i, Range %i",startNoiseFreq,stopNoiseFreq, sampleRate,Test_SlotNum, Test_ChanNum, parameterRangeNum);
                        else
                            sprintf(  plotDescription, "AC Meter Null FFT Noise AWeight (%dHz-%dHz) Check, %.1f SPS,Slot %i, Chan %i, Range %i",startNoiseFreq,stopNoiseFreq, sampleRate,Test_SlotNum, Test_ChanNum, parameterRangeNum);
                        pPlot->PlotData( true,"/tmp/ACRangeCk.dat", plotDescription, "Hz",0, (double)numOfBins, false, "Volts RMS", 0.000000001,0.00010, true, "Meter voltage",true,false,10,startNoiseFreq,stopNoiseFreq );
                    }
                    //*****************************************************************************************
                    //*******************           End of Noise test 20-22k AWeight band         *************
                    //*****************************************************************************************

                if ( HasUserRequestedReset()==true ) break;
            }//for connenum

            if ( HasUserRequestedReset()==true ) break;
        }//for rangenum
        pDlog->DataLogTestEnd(rtnBool);
    }//if ACTM present
    return( rtnBool );
}//end of ACMeter_Null_Spectrum



//------------------------------------------------------------------------------
// Method: 			ACMeter_CMRR()
// Description:		Checks The Meter CMRR  @ DC 
// Preconditions:	
// Inputs:
// Return:          Pass/Fail
// Notes:
//-----------------------------------------------------------------------------
bool dctm_ck::ACMeter_CMRR()
{
    DCV::DiagCriteriaFlt dlogF;
    bool rtnBool = true;
    bool measBool = true;    // Used to check the return of the get measure status
    int rangeNum =3;
    const unsigned int timeDataArrayLen = 65536;
    double testVoltage =8.0;
//    double gs_timeDataArray[timeDataArrayLen];
//    double TestharmonicAmplitudesV[9] = {0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0};
//    double TestharmonicPhasesDeg[9] = {0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0};
    double r1,r2;


    Test_Name = "ACMeter_CMRR";
    pDlog->DefineTest( (char*)"ACMeter_CMRR", (char*)"912-1123-00F00", Test_SlotNum, Test_ChanNum, (char*)"_CHX", (char*)"_CH" );
    // Only execute selected tests
    if ( IsUserSelectedTest() && actm_present==1 /* && ConnectionMode==DCTM_DCV_CONNECTION_MODE_ONBOARD */ )
    {
        pDlog->DataLogTestTitle();
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();

         // --------1----------Meter Sampling frequency tests     ---------------------
        pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_AM_CMRR, 1, 0 ); // example using Spec Class 

        pDctmDriver->SetDefault(Test_SlotNum,Test_ChanNum);
        pDctmDriver->DisconnectAC(Test_SlotNum, Test_ChanNum,DCTM_AC_CONN_MASK);
        switch ( ConnectionMode )
        {
            case BACKPLANE_MODE:
            case BACKPLANEHCLB_MODE:
                pConnections->ConnectDC(Test_SlotNum, Test_ChanNum,DCTM_CONNECTION_DM_CK_SRC_TO_HI_DUT);
                pConnections->ConnectAC(Test_SlotNum, Test_ChanNum,DCTM_CONNECTION_AM_CK_CMRR12);
                break;
            case ONBOARD_MODE:
            default:
                if (Test_ChanNum < 3)
                {
                   pConnections->ConnectDC(Test_SlotNum, Test_ChanNum,DCTM_CONNECTION_HPMH_to_ABUS12);
                   pConnections->ConnectAC(Test_SlotNum, Test_ChanNum,DCTM_CONNECTION_AM_CK_CMRR12);
                }
                else
                {
                    pConnections->ConnectDC(Test_SlotNum, Test_ChanNum,DCTM_CONNECTION_HPMH_to_ABUS34);
                    pConnections->ConnectAC(Test_SlotNum, Test_ChanNum,DCTM_CONNECTION_AM_CK_CMRR34);
                }
                break;
        }

        pDctmDriver->SetDCSrcRange(Test_SlotNum, Test_ChanNum,11.0);
        pDctmDriver->SetDCSrcOffset(Test_SlotNum, Test_ChanNum,0.0); 
        pDctmDriver->SetDCSrcOutput(Test_SlotNum, Test_ChanNum,testVoltage);

        measBool = pACInstrument-> GetTestMeasureArray(
                                    Test_SlotNum,                              
                                    Test_ChanNum,                             
                                    rangeNum,                                 
                                    DCTM_AMSR_CONFIG_DIFF,                     
                                    DCTM_AMSR_FILTER_LOWPASS_200KHZ,                                  
                                    timeDataArrayLen,                          
                                    &gs_timeDataArray[0],                        
                                    false,                                  
                                    1e6,                                       
                                    0,                                        
                                    SYNCBUS_LINE_DISABLED,                           
                                    DCTM_CONNECTION_A_NUM,                                          
                                    0.0);                                         

        if(measBool==false) dlogF.printf("Fail: Meter Capture Over Range.\n");

        rtnBool &= measBool;

      r1 = ArrayAverage(gs_timeDataArray,timeDataArrayLen);

      pDlog->BreakWhenSelected("Source set to %.2f,Connected to AC Msr direct inputs. Reading r1= %f \n",testVoltage,r1 );

      pDctmDriver->SetDCSrcOutput(Test_SlotNum, Test_ChanNum,-testVoltage);
      measBool = pACInstrument-> GetTestMeasureArray(
                                    Test_SlotNum,                             
                                    Test_ChanNum,                              
                                    rangeNum,                                 
                                    DCTM_AMSR_CONFIG_DIFF,                     
                                    DCTM_AMSR_FILTER_LOWPASS_200KHZ,                                     
                                    timeDataArrayLen,                         
                                    &gs_timeDataArray[0],                        
                                    false,                                     
                                    1e6,                                      
                                    0,                                         
                                    SYNCBUS_LINE_DISABLED,                            
                                    DCTM_CONNECTION_A_NUM,                                            
                                    0.0);                                      

      if(measBool==false) dlogF.printf("Fail: Meter Capture Over Range.\n");

      rtnBool &= measBool;
                                                                                
      pDctmDriver->SetDCSrcOutput(Test_SlotNum, Test_ChanNum,0.0);                                                                   

      r2 = ArrayAverage(gs_timeDataArray,timeDataArrayLen);
      pDlog->BreakWhenSelected("Source set to %.2f,Connected to AC Msr direct inputs. Reading r2 = %f \n",-testVoltage,r1 );

      rtnBool &= pDlog->DataLogParameterAndBreakOnFail( (fabs((r1-r2)/(4*testVoltage)))/ 1e-6, FloatFormat, 5);   // use ppm for examinator

      pDlog->BreakWhenSelected("CMRR Calculation = fabs((r1-r2)/(4*testVoltage))=%f \n",fabs((r1-r2)/(4*testVoltage)));

      pDctmDriver->StopACSrc( Test_SlotNum, Test_ChanNum );
      if ( ConnectionMode == BACKPLANEHCLB_MODE )
          pConnections->disconnect_hclb_AllBus();
      pDctmDriver->SetDefault(Test_SlotNum,Test_ChanNum);
      pDlog->DataLogTestEnd(rtnBool);
    }// End If user selected test
    return( rtnBool );
} 

//------------------------------------------------------------------------------
// Method: 			ACMeter_InputMode()
// Description:		Checks The Different Input Modes
// Preconditions:	
// Inputs:
// Return:          Pass/Fail
// Notes:
//-----------------------------------------------------------------------------
bool dctm_ck::ACMeter_InputMode()
{
    bool rtnBool = true;

    DCV::DiagCriteriaFlt dlogF;
    DCV::DiagCriteriaFlt dlogI;
   
//    bool dlgBool = false; // true=pass from dlogF or dlogI between function
//    bool passBool = false; // pass/fail test result
//    int parameterRangeNum = 1;
//    int parameterRangeMax = 3;

    EV_String rangeString = "";
//    char readingDescription[DCTM_INFO_STRING_LEN] = "";
//    char breakDescription[DCTM_INFO_STRING_LEN] = "";
//    char breakString[DCTM_INFO_STRING_LEN];

//    double Highlimit,Lowlimit;
//    double meterArrayValues[3]={0.08,0.8,8.0};                     //meter gain ranges
//    unsigned int DCTM_Samples;                                    //number of samples to acquire
    bool MeterOverRange = false;
    bool overrange[4]; 
//    bool isOK = false;
//    int connectionType =0;                                        //diff or Pseudo Diff
//    int connectionTypeMax =5;

//    unsigned long long connections;

    int sampleSize=65536;
//    double gs_dataArray[65536];
    double PeaktoPeak,gain;
    double testvoltage=7.0;

//    int Waveform=3;                                             // 0 =sineWave,1=Squarewave ,3 = triangle,4 =impulse
//    unsigned int ovislot= OviSlot;
//    unsigned int ovichannel=OVI_CHAN1;
    STISTATUS stiStat = STISTATUS_OK;
//    UINT OviChToDutLow=OVI_CHAN1;
//    UINT OviChToDutHigh=OVI_CHAN2;



    const char ModeDescription[9][DCTM_INFO_STRING_LEN] =
    {
        "Differential", 
        "PSEUDO_Differential",
        "SE Positive Local",
        "SE Positive Remote",
        "SE Neg Local",
        "SE_Neg Remote",
        "SE Positive Null",
        "SE Negetive Null", 
        "Differential_Null"
    };

    const double gainArray[9]={4.0,2.0,2.0,2.0,2.0,2.0,20.0,20.0,40.0}; 

//    int Test_Source_RngNum = 1;
//    SYNCBUS_LINE syncline = SYNCBUS_LINE_1;

    // Perform the test on Test_Slot and Test_Chan is test is selected
    Test_Name = "ACMeter_InputMode";
    pDlog->DefineTest( (char*)"ACMeter_InputMode", (char*)"912-1123-00F00", Test_SlotNum, Test_ChanNum, (char*)"_CHX", (char*)"_CH" );
    // Only execute selected tests
    if ( IsUserSelectedTest() && actm_present==1 )
    {
        pDlog->DataLogTestTitle();
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();
        pDctmDriver->SetDefault(Test_SlotNum, Test_ChanNum);

        testvoltage = 1.0;
        pDctmDriver->StopACSrc(Test_SlotNum, Test_ChanNum);   
		//	pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
		pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
        int mode =0;
        for ( int ACConnectMode=DCTM_CONNECTION_AM_CK_DIFF; ACConnectMode<=DCTM_CONNECTION_AM_CK_DIFF_NULL; ACConnectMode++)
        {   
 
            double testfreq = 1.0e2*(mode+1);
            pDctmDriver->StopACSrc(Test_SlotNum, Test_ChanNum); 
            pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_AM_MODEAC,1, mode+1 ); // example using Spec Class
            pDctmDriver->SetDefault(Test_SlotNum,Test_ChanNum);
            pDctmDriver->DisconnectAC(Test_SlotNum, Test_ChanNum,DCTM_AC_CONN_MASK);
            if (ACConnectMode == DCTM_CONNECTION_AM_CK_PSEUDO_DIFF)
                    pDctmDriver->SetACSrcConfiguration(Test_SlotNum, Test_ChanNum,DCTM_ASRC_CONFIG_PSEUDO_DIFF);
            else
                pDctmDriver->SetACSrcConfiguration(Test_SlotNum, Test_ChanNum,DCTM_ASRC_CONFIG_DIFF);
            pConnections->ConnectAC(Test_SlotNum, Test_ChanNum,(DctmDcvConnectACEnum)ACConnectMode);
            switch ( ConnectionMode )
            {
                case BACKPLANE_MODE:
                case BACKPLANEHCLB_MODE:
                    if ( ACConnectMode > DCTM_CONNECTION_AM_CK_SE_NEG_REMOTE ) {
                        pConnections->disconnect_hclb_ACLoadBus(Test_SlotNum, Test_ChanNum);
                        pConnections->connect_hclb_ACMeasureGndBus(Test_SlotNum, Test_ChanNum);
                    }
                    break;
                case ONBOARD_MODE:
                default:
                    break;
            }
            pDctmDriver->SetACSrcRange(Test_SlotNum, Test_ChanNum,5.5);
            pDctmDriver->SetACSrcFundamental(Test_SlotNum, Test_ChanNum, testfreq,testvoltage, 0.0, 0.0);
            pDctmDriver->SetACSrcOffset(Test_SlotNum, Test_ChanNum, 0.0);
            pDctmDriver->StartACSrc (Test_SlotNum, Test_ChanNum);
			//	pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
			pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
           
            //setup acmeasure
            pDctmDriver->SetACMsrRange(Test_SlotNum, Test_ChanNum,11.00);
            pDctmDriver->SetACMsrClock (Test_SlotNum, Test_ChanNum,DCTM_AMSR_CLOCK_MEASURE);
            pDctmDriver->SetACMsrSampleRate (Test_SlotNum,DCTM_AMSR_SAMPLE_RATE_MAX);
            pDctmDriver->SetACMsrCapture( Test_SlotNum, Test_ChanNum, sampleSize );
            pDctmDriver->StartACMsr (Test_SlotNum, Test_ChanNum);

            stiStat = pDctmDriver->ReadACMsrCapture (Test_SlotNum, Test_ChanNum,&gs_dataArray[0],0.075,&overrange[0]);
            if ( stiStat==STISTATUS_WARNING)
            { 
                dlogF.printf("Fail: STISTATUS_WARNING");
                rtnBool=false;
            }
            else if( stiStat==STISTATUS_ERROR)
            {
                dlogF.printf("Fail: STISTATUS_ERROR");
                rtnBool=false;
            }
            if (overrange[0] || overrange[1])
            {
                MeterOverRange = true;
                dlogF.printf("**** ERROR:AC Meter Over Range ****\n");
                rtnBool = true;
            }
      
            PeaktoPeak =ArrayPeak_to_Peak(&gs_dataArray[0],sampleSize);

            pDlog->BreakWhenSelected("AC Source connected to AC Meter\nAC Connection Mode %s\nAC Source set to %.4fV AC\nAC Measured Voltage =%.4f\nGain for this mode = %.4f",ModeDescription[mode],testvoltage,PeaktoPeak,gainArray[mode] );

            rtnBool &= pDlog->DataLogReadingAndBreakOnFail(PeaktoPeak, "meas1",testvoltage*gainArray[mode], testvoltage*gainArray[mode]*0.1,"Vp");
            gain = (PeaktoPeak/testvoltage)/gainArray[mode];

            //*****************************************************************************************
            //*******************           FFT and Plot Options             **************************
            //*****************************************************************************************

            bool plotEnable = Plot_AC_Meter_InputMode;
            if (plotEnable ==true)
            {
                char plotDescription[DCTM_INFO_STRING_LEN] = "";
                pPlot->SaveData( (char*)"/tmp/ACRangeCk.dat", &gs_dataArray[0],sampleSize );
                sprintf(  plotDescription, "AC Meter Input Mode Check, Slot %i, Chan %i, Connection %i", Test_SlotNum, Test_ChanNum, ACConnectMode);
                pPlot->PlotData( true,"/tmp/ACRangeCk.dat", plotDescription, "Points",1, 65536, false, "Volts", -8.0, +8.0, false, "Meter voltage" );
            }

            rtnBool &= pDlog->DataLogParameterAndBreakOnFail( gain, FloatFormat, 5);
            pDctmDriver->StopACSrc(Test_SlotNum, Test_ChanNum);
            mode = mode+1;
        }//end parameter connection type
        if (MeterOverRange==true)
        {
            pDlog->DefineParameter((char*)"AM_OR", 5,false,passfail,(char*)"Meter Over Range",(char*)"TBD");
            rtnBool &= pDlog->DataLogParameterAndBreakOnFail(MeterOverRange);
        }
        pDctmDriver->StopACSrc(Test_SlotNum, Test_ChanNum);   
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();
        pDctmDriver->SetDefault(Test_SlotNum,Test_ChanNum);
        pDlog->DataLogTestEnd(rtnBool);

    }// end if( IsUserSelectedTest() )
    return( rtnBool );
}


