//-----------------------------------------------------------------------------
//
//  Module : dctm_ck_DCMsr.cxx
//  Purpose: DC Measure Tests for dctm_ck
//
//-----------------------------------------------------------------------------

// IMPORT LIBRARIES ************************************************************

#include "dctm_ck.h"  
#include "DcvPmu.h"
#include "PhxXAdapterUtils.h"
#include "system/diag/SYSTEMDiag.h"

extern bool g_sysPhx;

using namespace DCV;
using UTL::SYSTEMDIAG;
using UTL::SEQ;

// Large Arrays
static double gs_highMeterArray[65536];
static double gs_lowMeterArray[65536];
static double gs_sourceValRet[65536];            //returns the value of the source during meter read
static double gs_meterValue[65536];       
static double gs_meterCMRR[65536];
static double gs_dataArrayLowFreq[256][2][4][4];
static double gs_plotArray[65536][16];
static double gs_dataArray[65536][2][4][4];   //65536 Meter,Range,Channel

//------------------------------------------------------------------------------
// Method: 			Differential_DCMeasureCMRR
// Description:		Checks the input Common mode rejection (DC) 
// Preconditions:	Board Init
// Inputs:          
// Return:          Pass/Fail
// Notes:
//------------------------------------------------------------------------------
bool dctm_ck::Differential_DCMeasureCMRR()
{

    DiagCriteriaFlt dlogF; 
//    DiagCriteriaFlt dlogI;
    bool rtnBool = true;  // AND the dlogBool result with this for each parameter
    bool dlgBool = false; // true=pass from dlogF or dlogI between function
//    bool passBool = false; // pass/fail test result
    int parameterRangeNum = 1;
//    int parameterRangeMax = 4;
    EV_String rangeString = "";
//    UINT oviChannel;

    unsigned long long meterRelaysPosInputOnBoard =  
    DCTM_CONN_RELAY_DMHD_DMHP   |
    DCTM_CONN_RELAY_DMHP_DMLP   |
    DCTM_CONN_RELAY_DMLD_DMLP   |
    DCTM_CONN_RELAY_HPMH_DMHD   |
    DCTM_CONN_RELAY_BRD_AB_HPMH |
    DCTM_CONN_RELAY_BRD_CAL_HPMH |
    DCTM_CONN_RELAY_BRD_CAL_HPML;
    ///| DCTM_CONN_RELAY_BRD_AB1_AB12;
    
    if(!g_sysPhx){
      meterRelaysPosInputOnBoard |= DCTM_CONN_RELAY_BRD_AB1_AB12;
    }

    unsigned long long meterRelaysPosInputHclb =  
    DCTM_CONN_RELAY_DMHD_DMHP   |
    DCTM_CONN_RELAY_DMHP_DMLP   |
    DCTM_CONN_RELAY_DMLD_DMLP   |
    DCTM_CONN_RELAY_BMH_DMHD; 
    unsigned long long meterRelaysPosInput;

  
    //read meter paraneters
    unsigned int sampleSize=65536;                //TODO num of samples. the loop time is not really affected by this.
    int sampleWait;              //amount of time to wait for sampling to end ???
//    double gs_highMeterArray[65536];
//    double gs_lowMeterArray[65536];
//    double gs_sourceValRet[65536];            //returns the value of the source during meter read
//    double gs_meterValue[65536];       
//    double gs_meterCMRR[65536];
    double averageMeterCMRR;

    bool meterOverRange = false;
    bool overrange[4]; 
    char mtrErrStr[1024];
    const char* overLoadStr[4] = {"High+", "High-", "Low+", "Low-"};



    double highMeterPos;//meter reading with PmuV = 10V
    double lowMeterPos;                                                 
    double highMeterNeg;//meter reading with PmuV = -10V
    double lowMeterNeg;

    //gain of meter calculated with inputs at +/- 10V
    double highMeterCMRR;
    double lowMeterCMRR;
    //dLog parameters
    double  cmrrLowerLimit;           //CMRR lower Limit
    double  cmrrUpperLimit;           //CMRR upper Limit
    double  cmrrTarget;              //CMRR  target
    const double cmrrLimitArray[] = {0.000562,0.002812,0.005623,0.309};             //


    //Pmu parameters
//    const int pmuInitSettleTime = 30;           //Pmu Init settle time 30mS
    const int pmuSettleTime = 10;               //Pmu Voltage out settle time 30mS?
    double forceV=0;                            //Pmu voltage

    double beforeDelay; 
    double betweenDelay;
    unsigned int noToAverage;
    unsigned int noOfAverages; 

    //set the values that CMRR is going to check at
    // Due to offset error of Pmu of  approx 10mV use 10mV for 20mV range
    //                                 20mV,100mV ,200mV,11V 
    double rangeValueArray[] = {0.02,0.10,0.20,11.0};
//    const double testArrayValues[] = {0.010,0.090,0.180,10};
    EV_String rangeStringArray[] = {"20mV Range","100mV Range","200mV Range","11V Range"};
    EV_String parameterString = "";
    EV_String debugString="";
    char breakString[MAX_BREAK_STRING_LEN]= "";    // used with BreakWhenRequested()

//    unsigned int sync_line_val;

    pDlog->DefineTest( (char*)"Differential_DCMeasureCMRR",  (char*)"912-1123-00F00", Test_SlotNum, Test_ChanNum, (char*)"_CHX", (char*)"_CH");

    if ( IsUserSelectedTest() )
    {

        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();
           
        pDlog->DataLogTestTitle();
        pDlog->DefineParameter( "CMRR TEST", 0, 0, "dB", between, 0, 0,"Init", "TBD");
        pDctmDriver->SetDefault(Test_SlotNum, Test_ChanNum,DCTM_STAGE_DC);     

        /********        Set up the Pmu          *******/    
        switch ( ConnectionMode )
        {
            case BACKPLANE_MODE:
            case BACKPLANEHCLB_MODE:
               //oviChannel = OVI_CHAN7;
               meterRelaysPosInput = meterRelaysPosInputHclb;
               break;
            case ONBOARD_MODE:
            default:
               //oviChannel = OVI_CHAN1;
               meterRelaysPosInput = meterRelaysPosInputOnBoard;
               break;
        }
int pmu_chan = g_pmu->get_pmu_info()->first_channel_num;

        //pOviDriver->SetVoltage(OviSlot, oviChannel, 0, 0.005, -0.005);
g_pmu->force( Test_SlotNum, pmu_chan, 0.0, 16.0, 0.005, 0.005, DcvPmu::ForceVoltage);

        if ( ConnectionMode == ONBOARD_MODE )
        {
            if(g_sysPhx){
              g_pmu->close_relay_cal_bus(Test_SlotNum, pmu_chan);
              SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_BLF_N", false); //open K27
              SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_GND_N", true); //close K8
              
              PhxXAdapterUtils::controlXAdapterAbusRelays(Test_SlotNum, false, false, false, false);
            }
            else{
              //pOviDriver->ConnectAnalog(OviSlot, oviChannel, OVI_LOCAL);
              g_pmu->close_relay_analog_bus_hi(Test_SlotNum, pmu_chan, 1); // close analog bus relay
              ///g_pmu->close_relay_analog_bus_hi( Test_SlotNum, pmu_chan, 1);
	    }        
        }
        else
        {
            if(g_sysPhx){
              g_pmu->close_relay_cal_bus(Test_SlotNum, pmu_chan);
              SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_BLF_N", false); //open K27
              SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_GND_N", true); //close K8
            }
            else{
              //pOviDriver->Connect(OviSlot, oviChannel, OVI_LOCAL);
              g_pmu->connect_force(Test_SlotNum, pmu_chan);  // LOCAL
	    }  
        }

        //pOviDriver->ConnectLocalGroundSense (OviSlot, VI_RELAY_CLOSE); 
g_pmu->close_local_ground_sense( Test_SlotNum);

        pDlog->BreakWhenSelected( "Pmu Connected to Analog Bus" );
        //enable OVI Vout
        //pOviDriver->GateOn(OviSlot, oviChannel);
		//	pDctmDriver->WaitWithSlotWrite(1000 * pmuSettleTime, Test_SlotNum);
g_pmu->gate_on( Test_SlotNum, pmu_chan);
		pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

        //Connect the meter inputs to the Pmu
        pDctmDriver->ConnectDC(Test_SlotNum,Test_ChanNum,meterRelaysPosInput);
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->connect_hclb_DCLoadBus(Test_SlotNum, Test_ChanNum);

        pDlog->BreakWhenSelected( "Pos Meter Inputs Connected to OVI Channel 1" );

		pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

        //Calculate and report CMRR for each Meter Range
        for (unsigned int rangeIndex = 0; rangeIndex < DCTM_DMSR_RANGE_NUM; rangeIndex++)
        {
            // Only execute selected ranges
            if(IsUserSelectedRange(rangeIndex+1)==false) continue;

            //set the data log target and limits
            cmrrTarget = 0;                                             //Set the min CMRR
            cmrrLowerLimit = -1 *  cmrrLimitArray[rangeIndex];          //Set some upper limit
            cmrrUpperLimit = cmrrLimitArray[rangeIndex];                //Set target in the middle

            parameterString =("CMRR,High,Meter,DC");

            rangeString = "DM_RH";
            parameterRangeNum=rangeIndex+1;
            pDlog->DefineParameter( rangeString, parameterRangeNum, cmrrTarget, "V/V", between, cmrrLowerLimit, cmrrUpperLimit,parameterString, "TBD");

            /********           Set Up the meter,sample data     *********/
            pDctmDriver->SetDCMsrRange(Test_SlotNum, Test_ChanNum, rangeValueArray[rangeIndex]);
			pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

            rangeString=rangeStringArray[rangeIndex];
            sprintf(breakString,"DC Meter range set to %d",rangeIndex +1);
            pDlog->BreakWhenSelected( breakString );
  
            //set the Pmu voltage
            forceV =10;
            //pOviDriver->SetVoltage(OviSlot, oviChannel, forceV, 0.005, -0.005);
g_pmu->force( Test_SlotNum, pmu_chan, forceV, 16.0, 0.005, 0.005, DcvPmu::ForceVoltage);

            //hardware debug info
            debugString ="";        
            switch (Test_ChanNum)
            {
                case 1:debugString.concatSprintf( "OVI Voltage Set to %f\nTPDM1001,TPDM1002=TBD\nTPDM1003,TPDM1004=TBD\nTPDM1005,TPDM1006=TBD\nTPDM1007,TPDM1008=TBD",forceV );break;
                case 2:debugString.concatSprintf( "OVI Voltage Set to %f\nTPDM2001,TPDM2002=TBD\nTPDM2003,TPDM1004=TBD\nTPDM2005,TPDM2006=TBD\nTPDM2007,TPDM2008=TBD",forceV );break;
                case 3:debugString.concatSprintf( "OVI Voltage Set to %f\nTPDM3001,TPDM3002=TBD\nTPDM3003,TPDM1004=TBD\nTPDM3005,TPDM3006=TBD\nTPDM3007,TPDM3008=TBD",forceV );break;
                case 4:debugString.concatSprintf( "OVI Voltage Set to %f\nTPDM4001,TPDM4002=TBD\nTPDM4003,TPDM1004=TBD\nTPDM4005,TPDM4006=TBD\nTPDM4007,TPDM4008=TBD",forceV );break;
            }                                      
            pDlog->BreakWhenSelected(debugString);

            //set the meter sampling parameters and get samples
            beforeDelay = 0; 
            noToAverage =40;
            noOfAverages = 1024;
            betweenDelay = 49;
            sampleSize = noOfAverages;
            sampleWait =(int)(betweenDelay * sampleSize);
            beforeDelay = beforeDelay * 1e-6;
            betweenDelay = betweenDelay * 1e-6; 

            pDctmDriver->SetDCMsrCapture (Test_SlotNum, Test_ChanNum, noOfAverages,DCTM_DMSR_CAPTURE_MODE_AVERAGE,noToAverage,beforeDelay);
            pDctmDriver->StartDCMsr(Test_SlotNum, Test_ChanNum, SYNCBUS_LINE_DISABLED,noOfAverages,betweenDelay);
            pDctmDriver->WaitWithSlotWrite(200, Test_SlotNum);/* wait for ovi to settle  ovi spec is 200uS to .2%*/
            pDctmDriver->GenerateDCSelfTestTriggers(Test_SlotNum,Test_ChanNum);
			pDctmDriver->WaitWithSlotWrite(1000 * 60, Test_SlotNum);
            //Read The data
            pDctmDriver->ReadDCMsrCapture(Test_SlotNum, Test_ChanNum,&gs_highMeterArray[0],&gs_lowMeterArray[0],&gs_sourceValRet[0],0.6,&overrange[0]);
            for (short flag = 0 ; flag < 4 ; flag++)
                if (overrange[flag])
                {  
                   sprintf( mtrErrStr,"Fail: Meter Over Range, %s,Slot %i, Chan %i, Test %s,  Parameter %s \n", overLoadStr[flag],Test_SlotNum, Test_ChanNum, Test_Name.getSafeString(), Parameter_Name.getSafeString() );
                   dlogF.printf(mtrErrStr);
                   rtnBool=true;    
                   meterOverRange = true;
                }
 
            //Get the averages
            highMeterPos=ArrayAverage(gs_highMeterArray,(int)sampleSize);
            lowMeterPos=ArrayAverage(gs_lowMeterArray,(int)sampleSize);
            sprintf(breakString,"Array data read back.\n OVI set to  %lfV. \n Low Meter = %lfV \n High Meter = %lfV",forceV,lowMeterPos,highMeterPos); 
            pDlog->BreakWhenSelected( breakString );

            /********           Get the meter negetive gain parameters        *********/
            //set the ovi voltage and sample the data
            forceV = -10;//-testArrayValues[rangeIndex];
            if(g_sysPhx){
              g_pmu->close_relay_cal_bus(Test_SlotNum, pmu_chan);
              SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_BLF_N", false); //open K27
              SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_GND_N", true); //close K8
            }
            else{
              g_pmu->connect_force(Test_SlotNum, pmu_chan);  // LOCAL
	    }                                            
            //pOviDriver->SetVoltage(OviSlot, oviChannel, forceV, 0.005, -0.005);
g_pmu->force( Test_SlotNum, pmu_chan, forceV, -16.0, 0.005, 0.005, DcvPmu::ForceVoltage);


            pDctmDriver->SetDCMsrCapture (Test_SlotNum, Test_ChanNum, noOfAverages,DCTM_DMSR_CAPTURE_MODE_AVERAGE,noToAverage,beforeDelay); //need to set average to 2, 1 not working. Delay = 0
            pDctmDriver->StartDCMsr(Test_SlotNum, Test_ChanNum, SYNCBUS_LINE_DISABLED,noOfAverages,betweenDelay);//     SYNCBUS_LINE_DISABLED,sampleSize      ,0.000002
            pDctmDriver->WaitWithSlotWrite(200, Test_SlotNum);
            pDctmDriver->GenerateDCSelfTestTriggers(Test_SlotNum,Test_ChanNum);

            pDctmDriver->ReadDCMsrCapture(Test_SlotNum, Test_ChanNum,&gs_highMeterArray[0],&gs_lowMeterArray[0],&gs_sourceValRet[0],0.6,&overrange[0]);
            for (short flag = 0 ; flag < 4 ; flag++)
                if (overrange[flag])
                {  
                   sprintf( mtrErrStr,"Fail: Meter Over Range, %s,Slot %i, Chan %i, Test %s,  Parameter %s \n", overLoadStr[flag],Test_SlotNum, Test_ChanNum, Test_Name.getSafeString(), Parameter_Name.getSafeString() );
                   dlogF.printf(mtrErrStr);
                   rtnBool=true;    
                   meterOverRange = true;
                }

            //Get the averlowMeterArray[n]ages
            highMeterNeg=ArrayAverage(&gs_highMeterArray[0],(int)sampleSize);
            lowMeterNeg=ArrayAverage(&gs_lowMeterArray[0],(int)sampleSize);
            sprintf(breakString,"Array data read back negetive.\n OVI set to  %lfV. \n Low Meter = %lfV \n High Meter = %lfV",forceV,lowMeterNeg,highMeterNeg); 
            pDlog->BreakWhenSelected( breakString );

            //calculate the CMRR
            highMeterCMRR = (highMeterPos - highMeterNeg)/(2*fabs(forceV));
            lowMeterCMRR = (lowMeterPos - lowMeterNeg)/(2*fabs(forceV));

            sprintf(breakString,"Calculated CMRRs ,High Meter = %f mV/V , Low Meter = %f mV/V",highMeterCMRR,lowMeterCMRR); 
            pDlog->BreakWhenSelected( breakString );

            //********************           Calculate the CMRR of the meters combined
            //Meter Sampling parameters          
            pDctmDriver->SetDCMsrCapture (Test_SlotNum, Test_ChanNum, noOfAverages,DCTM_DMSR_CAPTURE_MODE_AVERAGE,noToAverage,beforeDelay);
            pDctmDriver->StartDCMsr(Test_SlotNum, Test_ChanNum, SYNCBUS_LINE_DISABLED,noOfAverages,betweenDelay);
            //pOviDriver->WaitWithSlotWrite(200, Test_SlotNum);// wait for ovi to settle  ovi spec is 200uS to .2%
            pDctmDriver->WaitWithSlotWrite(200, Test_SlotNum);   // wait for ovi to settle  ovi spec is 200uS to .2%
            pDctmDriver->GenerateDCSelfTestTriggers(Test_SlotNum,Test_ChanNum);
            StiIDriver::WaitWithSlotWrite(sampleWait, Test_SlotNum);
            //Read The data
            pDctmDriver->ReadDCMsrCapture(Test_SlotNum, Test_ChanNum,&gs_highMeterArray[0],&gs_lowMeterArray[0],&gs_sourceValRet[0],0.6,&overrange[0]);
            for (short flag = 0 ; flag < 4 ; flag++)
                if (overrange[flag])
                {  
                   sprintf( mtrErrStr,"Fail: Meter Over Range, %s,Slot %i, Chan %i, Test %s,  Parameter %s \n", overLoadStr[flag],Test_SlotNum, Test_ChanNum, Test_Name.getSafeString(), Parameter_Name.getSafeString() );
                   dlogF.printf(mtrErrStr);
                   rtnBool=true;    
                   meterOverRange = true;
                }

            //Calculate the CMRR for the combined meter
            for ( unsigned int i = 0;  i < sampleSize;  i++ )
            {
                gs_meterValue[i] = gs_highMeterArray[i]-gs_lowMeterArray[i];
                gs_meterCMRR[i] = gs_meterValue[i]/(2*10)/1000;
            }
            averageMeterCMRR = ArrayAverage(&gs_meterCMRR[0],(int)sampleSize);
            sprintf(breakString,"Returned meter value = %fV ,Calculated CMRR = %fdB",gs_meterValue[0],averageMeterCMRR); 
            pDlog->BreakWhenSelected( breakString );

 
            //High Meter CMRR-------------------1----------------------
            //Log The high meter Parameter
            rangeString = "DM_RH";
            parameterString =("CMRR,High,Meter,DC");
            pDlog->DefineParameter( rangeString, parameterRangeNum, cmrrTarget, "V/V", between, cmrrLowerLimit, cmrrUpperLimit,parameterString, "DiagSignalName1");

            dlgBool = pDlog->DataLogParameterAndBreakOnFail( highMeterCMRR, EngNotFormat, 4, DCV::DLOG_SCALE_AUTO);
            rtnBool &= dlgBool;

            // Low Meter CMRR-------------------2----------------------
            //Log the Low meter parameter
            rangeString = "DM_RL";
            parameterString =("CMRR,Low,Meter,DC");
            pDlog->DefineParameter( rangeString, parameterRangeNum, cmrrTarget, "V/V", between, cmrrLowerLimit, cmrrUpperLimit,parameterString, "DiagSignalName1");
            dlgBool = pDlog->DataLogParameterAndBreakOnFail( lowMeterCMRR, EngNotFormat, 4, DCV::DLOG_SCALE_AUTO);
            rtnBool &= dlgBool;

            //Combined Meter CMRR-------------------3----------------------
            rangeString = "DM_RC";    
            parameterString =("CMRR,Meter,DC");
            pDlog->DefineParameter( rangeString, parameterRangeNum, cmrrTarget, "V/V", between, cmrrLowerLimit, cmrrUpperLimit,parameterString, "DiagSignalName1");
            dlgBool = pDlog->DataLogParameterAndBreakOnFail( averageMeterCMRR, EngNotFormat, 4, DCV::DLOG_SCALE_AUTO);
            rtnBool &= dlgBool;
       // Check each time through the loop to determine if the user has pressed Reset
            if ( HasUserRequestedReset()==true ) break;
        }
        //Gate off the OVI
        //pOviDriver->GateOff(OviSlot, oviChannel);
g_pmu->gate_off( Test_SlotNum, pmu_chan);
		pDctmDriver->WaitWithSlotWrite(1000 * pmuSettleTime, Test_SlotNum);

        if (meterOverRange == true)
        {
             pDlog->DefineParameter("DM_OR", 0, false, passfail, "Meter Over Range","TBD");
             dlgBool = pDlog->DataLogParameterAndBreakOnFail(meterOverRange);
             rtnBool &= dlgBool;
        }

        pDlog->DataLogTestEnd(rtnBool);

        // Return the Board to the Init Condition
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();

        pDctmDriver->SetDefault(Test_SlotNum, Test_ChanNum,DCTM_STAGE_DC);
        //pOviDriver->BoardInit(OviSlot);
g_pmu->init(Test_SlotNum); 
		pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);
  
    } // end if( IsUserSelectedTest() )

    return( rtnBool );
} // dctm_ck::Differential_DCMeasureCMRR() */

//------------------------------------------------------------------------------
// Method: 			Differential_DCMeasureFilters
// Description:		
// Preconditions:	
// Inputs:
// Return:
// Notes:
//------------------------------------------------------------------------------
bool dctm_ck::Differential_DCMeasureFilters()
{

    DiagCriteriaFlt dlogF;
//    DiagCriteriaFlt dlogI;
    bool rtnBool = true;  // AND the dlogBool result with this for each parameter
    bool dlgBool = false; // true=pass from dlogF or dlogI between function
//    bool passBool = false; // pass/fail test result 
    int parameterRangeNum = 1;
//    int parameterRangeMax = 4;
    EV_String rangeString = "";

    //read meter paraneters
    const int sampleSize =50;              //TODO num of samples.  max 64K total.
    int sampleWait=sampleSize+10;            //amonut of time to wait for sampling to end
//    double gs_highMeterArray[sampleSize];
//    double gs_lowMeterArray[sampleSize];
//    double gs_sourceValRet[sampleSize];         //returns the value of the source during meter read
//    double highMeterAverage = 0;             //calculated average of the meter values
//    double lowMeterAverage = 0;              //calculated average of the meter values

    bool meterOverRange = false;
    bool overrange[4] = {false,false,false,false}; 
    char mtrErrStr[1024];
    const char* overLoadStr[4] = {"High+", "High-", "Low+", "Low-"};


    //attenuation in dB
    //reporting parameters
    double filterAttenuationLowerLimit= 0.5;         ///   50uV Temp TBD
    double filterAttenuationUpperLimit= 1.0;          //   50uV Temp TBD
    const double filterAttenuationTarget= 0.75;            //   50uV Temp TBD

    const int numofSpikes = 10;
    double    hiMeterDelta[numofSpikes]; 
    double    loMeterDelta[numofSpikes];
    double    hiMeterDeltaAverageOn;
    double    lowMeterDeltaAverageOn;
    double    hiMeterDeltaAverageOff;
    double    lowMeterDeltaAverageOff;
    double    lowFilterAttenuation;
    double    highFilterAttenuation;
    double beforeDelay; 
    double betweenDelay;
    unsigned int average;
    unsigned int noofPoints;
    int rangeIndex; 
     

    //Set the relay variable
    unsigned long long relayConnection =  
        DCTM_CONN_RELAY_DMHP_DMLP   |
        DCTM_CONN_RELAY_DSLS_DMLP   |
        DCTM_CONN_RELAY_DSHF_DSHS   |
        DCTM_CONN_RELAY_DSLF_DSLS   |
        DCTM_CONN_RELAY_DMHD_DMLD   |
        DCTM_CONN_RELAY_DSHS_DMLD   |

        DCTM_CONN_RELAY_BRD_CAL_HPMH |
        DCTM_CONN_RELAY_BRD_CAL_HPML |

        DCTM_CONN_RELAY_DSDZ_GND;

    unsigned long long relayConnectionHclb =  
        DCTM_CONN_RELAY_DMHP_DMLP   |
        DCTM_CONN_RELAY_DSHF_DSHS   |
        DCTM_CONN_RELAY_DSLF_DSLS   |
        DCTM_CONN_RELAY_BMH_DMHD   |
        DCTM_CONN_RELAY_BML_DMLD   |
        DCTM_CONN_RELAY_DSHS_BHS   |
        DCTM_CONN_RELAY_DSLS_BLS   |
        DCTM_CONN_RELAY_DSDZ_GND;

                                                                          
    const char *rangeStringArray[] = {"20mV Range","100mV Range","200mV Range","11V Range"};                                                                      
    char breakString[MAX_BREAK_STRING_LEN] = "";    // used with BreakWhenRequested()
  
    pDlog->DefineTest(  (char*)"Differential_DCMeasureFilters",  (char*)"912-1123-00F00", Test_SlotNum, Test_ChanNum, (char*)"_CHX", (char*)"_CH");

    if ( IsUserSelectedTest() )
    {
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();
        pDctmDriver->SetDefault(Test_SlotNum, Test_ChanNum,DCTM_STAGE_DC);
        //only work on 11V range+
        rangeIndex =3;
        //initalise arrays
        for (  int i = 0;  i < sampleSize;  i++ )
        {
            gs_highMeterArray[i]=0;
            gs_lowMeterArray[i]=0;
        }
        pDlog->DataLogTestTitle();
        //set the relays connect to stable source
        switch ( ConnectionMode )
        {
            case BACKPLANE_MODE:
            case BACKPLANEHCLB_MODE:
                pDctmDriver->ConnectDC(Test_SlotNum,Test_ChanNum,relayConnectionHclb);
                break;
            case ONBOARD_MODE:
            default:
                pDctmDriver->ConnectDC(Test_SlotNum,Test_ChanNum,relayConnection);
                break;
        }

        parameterRangeNum=rangeIndex+1;
        // High Meter Filter attenuation -------------------1----------------------
        pDlog->DefineParameter( "DM_FH", parameterRangeNum, filterAttenuationTarget, "V/V", between, filterAttenuationLowerLimit, filterAttenuationUpperLimit,"Filter,Atten,High,Meter,DC", "TBD");

        //Set the DC meter range
        pDctmDriver->SetDCMsrRange (Test_SlotNum, Test_ChanNum,11.0);
        //The 200K filter is off by default turn it on.
        pDctmDriver->SetDCMsrFilter(Test_SlotNum, Test_ChanNum, DCTM_DMSR_FILTER_LOWPASS_200KHZ);

         //meter sampling parameters
        beforeDelay = 0; 
        average =sampleSize;
        betweenDelay =(average+beforeDelay)*1.04;
        noofPoints =1;
        beforeDelay = beforeDelay * 1e-6;
        betweenDelay = betweenDelay * 1e-6;

        //Source setup
        pDctmDriver->SetDCSrcRange(Test_SlotNum, Test_ChanNum,11.0);
        //meter setup 

        //Clear the sequencer and start sequence record
        //pSbaDriver->ClearSequencer(); 
tester->ClearSequencer();                                          // clear sequencer memory
        //pSbaDriver->StartSequenceRecording("DigitizePulseFromOvi");     // begin record the sequence
tester->StartSequenceRecording("DigitizePulseFromOvi");     
        pDctmDriver->SetDCMsrCapture (Test_SlotNum, Test_ChanNum, noofPoints, DCTM_DMSR_CAPTURE_MODE_ACQUIRE,average,beforeDelay); //need to set average to 2, 1 not working. Delay = 0
        pDctmDriver->StartDCMsr(Test_SlotNum, Test_ChanNum, SYNCBUS_LINE_DISABLED,noofPoints,betweenDelay);
		tester->SequenceWait( 10 * 1.0e-6 );

        pDctmDriver->GenerateDCSelfTestTriggers(Test_SlotNum,Test_ChanNum);
		tester->SequenceWait( 10 * 1.0e-6 );
        //Generate  IMPULSES
        pDctmDriver->SetDCSrcOutput (Test_SlotNum, Test_ChanNum, 10.0);
        pDctmDriver->SetDCSrcOutput (Test_SlotNum, Test_ChanNum, 0.0);
        //pSbaDriver->EndSequenceRecording(); 
tester->EndSequenceRecording();
        //end of sequencer record    
 
        snprintf(breakString, sizeof(breakString), "Before sequence of 10V pulses.\n The 200Khz Filter is ON.\n The Meter Measure Range is set to %s ", rangeStringArray[rangeIndex]);
        pDlog->BreakWhenSelected(breakString);

        for (  int n=0 ; n<numofSpikes; n++)
        { 
            //start the sequencer
            //pSbaDriver->StartSequence("DigitizePulseFromOvi");
tester->StartSequence("DigitizePulseFromOvi");
            //pSbaDriver->WaitForSequencer();
unsigned int errCode = tester->WaitForSequencer();
            pDctmDriver->WaitWithSlotWrite(sampleWait, Test_SlotNum);
            //End Sequencer
        
// Check for sequencer time-out    
if (errCode != 1) 
{
    char errStr[256] = "";
    sprintf( errStr, "Sequencer timeout or other Sequencer error, error code = %i", static_cast<int>(errCode) );
    tester->DLogTestMessage(1, errStr );

    // Clean up if sequence did not finish
    tester->AbortSequence();
}

            //Read Back the data
			overrange[0]=false; overrange[1]=false; overrange[2]=false; overrange[3]=false;
            pDctmDriver->ReadDCMsrCapture(Test_SlotNum, Test_ChanNum,&gs_highMeterArray[0],&gs_lowMeterArray[0],&gs_sourceValRet[0],0.001,&overrange[0]);
/*
// debug -----------------------------------
			if ( n==1) // plot only once
			{
				pPlot->SaveData("/tmp/MsrHiFltONCapture.dat",gs_highMeterArray,sampleSize);// save for plotting
				pPlot->SaveData("/tmp/MsrLoFltONCapture.dat",gs_lowMeterArray,sampleSize);

//				bool PlotData( bool enablePlot, const char* dataFileName, const char* graphTitle, const char* xLabel, double xMin, double xMax, bool xlogscale, const char* yLabel, double yMin, double yMax, bool ylogscale, const char* dataTitle, bool withlines=true, bool withpoints=false, int xticNum = 0,double xticMin=0.0,double xticMax=0.0 );
				pPlot->PlotData( true,"/tmp/MsrHiFltONCapture.dat", "200Khz Filter Hi ON MsrCaptures", "Points",1, sampleSize, false, "Volts", -11.0,+11.0, false, "Hi" );
				pPlot->PlotData( true,"/tmp/MsrLoFltONCapture.dat", "200Khz Filter Lo ON MsrCaptures", "Points",1, sampleSize, false, "Volts", -11.0,+11.0, false, "Lo" );
			}
// debug -----------------------------------
*/
                       for (short flag = 0 ; flag < 4 ; flag++)
                          if (overrange[flag])
                          {  
                             sprintf( mtrErrStr,"Fail: Meter Over Range, %s,Slot %i, Chan %i, Test %s,  Parameter %s \n", overLoadStr[flag],Test_SlotNum, Test_ChanNum, Test_Name.getSafeString(), Parameter_Name.getSafeString() );
                             dlogF.printf(mtrErrStr);
                             rtnBool=false;    
                             meterOverRange = true;
                          }

            hiMeterDelta[n] = ArrayPeak_to_Peak(&gs_highMeterArray[0],sampleSize);
            loMeterDelta[n] = ArrayPeak_to_Peak(&gs_lowMeterArray[0],sampleSize);
        } 
  
        hiMeterDeltaAverageOn=ArrayAverage(&hiMeterDelta[0],numofSpikes);
        lowMeterDeltaAverageOn=ArrayAverage(&loMeterDelta[0],numofSpikes);


        snprintf(breakString, sizeof(breakString), "End of pulse sequence with Filter ON.\n Average Voltage: High Meter = %f Vp, Low Meter = %f Vp ", hiMeterDeltaAverageOn, lowMeterDeltaAverageOn);
        pDlog->BreakWhenSelected(breakString);

        //The 200K filter is on by default turn it off.
        pDctmDriver->SetDCMsrFilter(Test_SlotNum, Test_ChanNum, DCTM_DMSR_FILTER_BYPASS);
        //source setup
        pDctmDriver->SetDCSrcRange(Test_SlotNum, Test_ChanNum,11.0);
        //meter setup 
 
 
   
        //Clear the sequencer and start sequence record

            //pSbaDriver->ClearSequencer();                                   // clear sequencer memory
tester->ClearSequencer();                                                                             //
            //pSbaDriver->StartSequenceRecording("DigitizePulseFromOvi");     // begin record the sequence
tester->StartSequenceRecording("DigitizePulseFromOvi"); 
            pDctmDriver->SetDCMsrCapture (Test_SlotNum, Test_ChanNum, noofPoints, DCTM_DMSR_CAPTURE_MODE_ACQUIRE,average,beforeDelay); //need to set average to 2, 1 not working. Delay = 0
            pDctmDriver->StartDCMsr(Test_SlotNum, Test_ChanNum, SYNCBUS_LINE_DISABLED,noofPoints,betweenDelay);
			tester->SequenceWait( 10 * 1.0e-6 );
            pDctmDriver->GenerateDCSelfTestTriggers(Test_SlotNum,Test_ChanNum);
			tester->SequenceWait( 10 * 1.0e-6 );
            //Generate  IMPULSES
            pDctmDriver->SetDCSrcOutput (Test_SlotNum, Test_ChanNum, 10.0);
            pDctmDriver->SetDCSrcOutput (Test_SlotNum, Test_ChanNum, 0.0);
            //pSbaDriver->EndSequenceRecording();
tester->EndSequenceRecording();             
            //end of sequencer record    

            snprintf(breakString, sizeof(breakString), "Before sequence of 10V pulses.\n The 200Khz Filter is OFF.\n The Meter Measure Range is set to %s ", rangeStringArray[rangeIndex]);
            pDlog->BreakWhenSelected(breakString);

        for ( int n=0 ; n<numofSpikes; n++)
        {
            //start the sequencer
            //pSbaDriver->StartSequence("DigitizePulseFromOvi");
tester->StartSequence("DigitizePulseFromOvi");
            //pSbaDriver->WaitForSequencer();
unsigned int errCode = tester->WaitForSequencer();
            StiIDriver::WaitWithSlotWrite(sampleWait, Test_SlotNum);
            //End Sequencer 
            
// Check for sequencer time-out    
if (errCode != 1) 
{
    char errStr[256] = "";
    sprintf( errStr, "Sequencer timeout or other Sequencer error, error code = %i", static_cast<int>(errCode) );
    tester->DLogTestMessage(1, errStr );

    // Clean up if sequence did not finish
    tester->AbortSequence();
}               
               
            //Read Back the data
			overrange[0]=false; overrange[1]=false; overrange[2]=false; overrange[3]=false;
            pDctmDriver->ReadDCMsrCapture(Test_SlotNum, Test_ChanNum,&gs_highMeterArray[0],&gs_lowMeterArray[0],&gs_sourceValRet[0],0.001,&overrange[0]);
/*
// debug -----------------------------------
			if ( n==1) // plot only once
			{
				pPlot->SaveData("/tmp/MsrHiFltOFFCapture.dat",gs_highMeterArray,sampleSize);// save for plotting
				pPlot->SaveData("/tmp/MsrLoFltOFFCapture.dat",gs_lowMeterArray,sampleSize);

//				bool PlotData( bool enablePlot, const char* dataFileName, const char* graphTitle, const char* xLabel, double xMin, double xMax, bool xlogscale, const char* yLabel, double yMin, double yMax, bool ylogscale, const char* dataTitle, bool withlines=true, bool withpoints=false, int xticNum = 0,double xticMin=0.0,double xticMax=0.0 );
				pPlot->PlotData( true,"/tmp/MsrHiFltOFFCapture.dat", "200Khz Filter Hi OFF MsrCaptures", "Points",1, sampleSize, false, "Volts", -11.0,+11.0, false, "Hi" );
				pPlot->PlotData( true,"/tmp/MsrLoFltOFFCapture.dat", "200Khz Filter Lo OFF MsrCaptures", "Points",1, sampleSize, false, "Volts", -11.0,+11.0, false, "Lo" );
			}
// debug -----------------------------------
*/

			for (short flag = 0 ; flag < 4 ; flag++)
                if (overrange[flag])
                {  
                   sprintf( mtrErrStr,"Fail: Meter Over Range, %s,Slot %i, Chan %i, Test %s,  Parameter %s \n", overLoadStr[flag],Test_SlotNum, Test_ChanNum, Test_Name.getSafeString(), Parameter_Name.getSafeString() );
                   dlogF.printf(mtrErrStr);
                   rtnBool=false;    
                   meterOverRange = true;
                }
            hiMeterDelta[n] = ArrayPeak_to_Peak(&gs_highMeterArray[0],sampleSize);
            loMeterDelta[n] = ArrayPeak_to_Peak(&gs_lowMeterArray[0],sampleSize);
        }
        hiMeterDeltaAverageOff=ArrayAverage(&hiMeterDelta[0],numofSpikes);
        lowMeterDeltaAverageOff=ArrayAverage(&loMeterDelta[0],numofSpikes);

   
        //calculate the filter attenuation in dB
        highFilterAttenuation =hiMeterDeltaAverageOn/hiMeterDeltaAverageOff;
        lowFilterAttenuation = lowMeterDeltaAverageOn/lowMeterDeltaAverageOff;

        snprintf(breakString, sizeof(breakString), "End of pulse sequence with Filter OFF.\n Average Voltage: High Meter = %fVp, Low Meter = %fVp\n Calculated Attenuation=AverageON/AverageOFF: High Meter = %fVp, Low Meter = %fVp\n ", 
                 hiMeterDeltaAverageOff, lowMeterDeltaAverageOff, highFilterAttenuation, lowFilterAttenuation);
        pDlog->BreakWhenSelected(breakString);

        //Log the data High Meter
        dlgBool = pDlog->DataLogParameterAndBreakOnFail( highFilterAttenuation, EngNotFormat, 4, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
        rtnBool &= dlgBool;

        // low Meter Filter attenuation-------------------2----------------------
        pDlog->DefineParameter( "DM_FL", parameterRangeNum, filterAttenuationTarget, "V/V", between,  filterAttenuationLowerLimit, filterAttenuationUpperLimit,"Filter,Atten,Low,Meter,DC", "TBD");
        // Dlog Parameter
        dlgBool = pDlog->DataLogParameterAndBreakOnFail( lowFilterAttenuation , EngNotFormat, 4, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
        rtnBool &= dlgBool;

        if (meterOverRange == true)
        {
             pDlog->DefineParameter("DM_OR", 0, false, passfail, "Meter Over Range","TBD");
             dlgBool = pDlog->DataLogParameterAndBreakOnFail(meterOverRange);
             rtnBool &= dlgBool;
        }    

        pDlog->DataLogTestEnd(rtnBool);
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();
        pDctmDriver->SetDefault(Test_SlotNum, Test_ChanNum,DCTM_STAGE_DC);
        // Return the Board to the Init Condition
    } // end if( IsUserSelectedTest() )


    return( rtnBool );
} // dctm_ck::Differential_DCMeasureFilters() */

//------------------------------------------------------------------------------
// Method: 			Differential_DCMeasureTrigger
// Description:		Test Each of the Sync lines at a different OVI Voltage
// Preconditions:	OVI Present
// Inputs:
// Return:
// Notes:
//------------------------------------------------------------------------------
bool dctm_ck::Differential_DCMeasureTrigger()
{

    DiagCriteriaFlt dlogF;
//    DiagCriteriaFlt dlogI;
    bool rtnBool = true;  // AND the dlogBool result with this for each parameter
    bool dlgBool = false; // true=pass from dlogF or dlogI between function
//    bool passBool = false; // pass/fail test result
    int parameterRangeNum = 1;
//    int parameterRangeMax = 4;
    EV_String rangeString = "";

    //Set the relay variables
    //for use with OVI voltage source
    unsigned long long meterRelaysOnBoard =  
    DCTM_CONN_RELAY_DMHD_DMLD   |
    DCTM_CONN_RELAY_DMHP_DMLP   |
    DCTM_CONN_RELAY_DMLP_GND    |
    DCTM_CONN_RELAY_HPMH_DMHD   |
    DCTM_CONN_RELAY_BRD_CAL_HPMH |
    DCTM_CONN_RELAY_BRD_CAL_HPML |
    DCTM_CONN_RELAY_BRD_AB_HPMH ;
    ///| DCTM_CONN_RELAY_BRD_AB1_AB12;
    if(!g_sysPhx)
      meterRelaysOnBoard |= DCTM_CONN_RELAY_BRD_AB1_AB12;

    unsigned long long meterRelaysHclb =  
    DCTM_CONN_RELAY_DMHD_DMLD   |
    DCTM_CONN_RELAY_DMHP_DMLP   |
    DCTM_CONN_RELAY_DMLP_GND    |
    DCTM_CONN_RELAY_BMH_DMHD;
    unsigned long long meterRelays;


    //read meter paraneters
    int sampleSize = 100;          //TODO num of samples.
    int sampleWait=sampleSize+100;        //amount of time to wait for sampling to end ??
//    double gs_highMeterArray[10000];
//    double gs_lowMeterArray[10000];
//    double gs_sourceValRet[10000];                  //returns the value of the source during meter read
    double highMeterAverage = 0;
    double lowMeterAverage = 0;

    bool meterOverRange = false;
    bool overrange[4]; 
    char mtrErrStr[1024];
    const char* overLoadStr[4] = {"High+", "High-", "Low+", "Low-"};

    //dLog parameters
//    double  upperLimitTolmV = 0.030;      //5mV tolerence
//    double  lowerLimitTolmV = 0.030;      //5mV tolerence
    double  meterLowerLimit;              //dlog lower limit
    double  meterUpperLimit;              //dlog upper limit
    double  meterTarget;                  //dlog target
     EV_String parameterString="";
    //OVI parameters
//    const int pmuInitSettleTime = 30;     //Ovi Init settle time 30mS
//    const int pmuSettleTime = 30;         //OVI Voltage out settle time 30mS?
    double forceV=0;                      //OVI voltage

    double oviPulseWidth = 1000;      // set pulse width = 1ms
    double oviPulseVolts = 4;
    double highMeterPulseCount=0;
    double lowMeterPulseCount=0;

    //set the DataLogger limits and target
    double pulseLowerLimit = 975;     //set a 10% window on 1ms pulse
    double pulseUpperLimit = 985;      //set a 10% window on 1ms pulse
    double pulseTarget = 980;               //set target
    //set the number of samples
    const int pulseTestSampleSize = 4000;             //set samplesize to 2000 = 2ms
    //sampling parameters
    double beforeDelay; 
    double betweenDelay;
    unsigned int average;
    unsigned int noofAverages;

    //bools for checking sampling rate
    bool startCount = false;
    bool inCount = false;
    bool outCount =false;

    pDlog->DefineTest( (char*)"Differential_DCMeasureTrigger",  (char*)"912-1123-00F00", Test_SlotNum, Test_ChanNum, (char*)"_CHX", (char*)"_CH");

    if ( IsUserSelectedTest() )
    {
        //initalise arrays
        for ( int i = 0;  i < sampleSize;  i++ )
        {
            gs_highMeterArray[i]=0;
            gs_lowMeterArray[i]=0;
        }
        
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();

        pDlog->DataLogTestTitle();
        //Init the boards
        //pSbaDriver->SyncBusInit(SbaSlot); // TODO: ??????????  NOT SURE IF INIT IS NEEDED 


        pDctmDriver->SetDefault(Test_SlotNum, Test_ChanNum,DCTM_STAGE_DC);

            /********        Set up the OVI          *******/    
        //OVI Source
        //set the analog bus connection To SSBA
        switch ( ConnectionMode )
        {
            case BACKPLANE_MODE:
            case BACKPLANEHCLB_MODE:
               meterRelays = meterRelaysHclb;
               break;
            case ONBOARD_MODE:
            default:
               meterRelays = meterRelaysOnBoard;
               break;
        }
int pmu_chan = g_pmu->get_pmu_info()->first_channel_num;
		
    	if ( ConnectionMode == ONBOARD_MODE )
        {
            if (g_sysPhx){

              g_pmu->close_relay_cal_bus(Test_SlotNum, pmu_chan);
              SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_BLF_N", false); //open K27
              SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_GND_N", true); //close K8

              PhxXAdapterUtils::controlXAdapterAbusRelays(Test_SlotNum, false, false, false, false);
              PhxXAdapterUtils::controlXAdapterCalRelays(Test_SlotNum, true);
            }
            else{
              //pOviDriver->ConnectAnalog(OviSlot, oviChannel, OVI_LOCAL);
              g_pmu->connect_force(Test_SlotNum, pmu_chan);  // LOCAL
              g_pmu->close_relay_analog_bus_hi( Test_SlotNum, pmu_chan, 1);
              PhxXAdapterUtils::controlXAdapterAbusRelays(Test_SlotNum, true,true, true, true);
            }
        }
        else
        {
            if (g_sysPhx){

              g_pmu->close_relay_cal_bus(Test_SlotNum, pmu_chan);
              SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_BLF_N", false); //open K27
              SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_GND_N", true); //close K8
            }
            else{
              //pOviDriver->Connect(OviSlot, oviChannel, OVI_LOCAL);
              g_pmu->connect_force(Test_SlotNum, pmu_chan);  // LOCAL
            }
        }

        //pOviDriver->ConnectLocalGroundSense (OviSlot, VI_RELAY_CLOSE); 
g_pmu->close_local_ground_sense( Test_SlotNum);

        //initalise the Pmu= 0 volts
        forceV = 0;
        //pOviDriver->SetVoltage(OviSlot, oviChannel, forceV, 0.0004, -0.0004);
g_pmu->force( Test_SlotNum, pmu_chan, forceV, 16.0, 0.0004, 0.005, DcvPmu::ForceVoltage);


        //enable OVI Vout
        //pOviDriver->GateOn(OviSlot, oviChannel);
g_pmu->gate_on( Test_SlotNum, pmu_chan);
if(g_sysPhx)
	pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
else
	pDctmDriver->WaitmSec(10);

        //set the relays
        pDctmDriver->ConnectDC(Test_SlotNum,Test_ChanNum,meterRelays);
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->connect_hclb_DCLoadBus(Test_SlotNum, Test_ChanNum);

		if(g_sysPhx)
		{
			SYSTEMDIAG.SetRelay(thctl_slot, "VHF_BHF", true); // K11
			SYSTEMDIAG.SetRelay(thctl_slot, "O_VLS_VLF_N", true); // K12
			SYSTEMDIAG.SetRelay(thctl_slot, "R_VLF_BLF", true); // K14
			SYSTEMDIAG.SetRelay(thctl_slot, "R_VLF_GND", true); // K15
		}

        rangeString ="";
        rangeString.concatSprintf("The Positive Inputs to the Meter are Set to %f",forceV );
        pDlog->BreakWhenSelected(rangeString);       
        //set DCTM measure range
        pDctmDriver->SetDCMsrRange (Test_SlotNum, Test_ChanNum, 11.0);
		if(g_sysPhx)
		{		
			PhxXAdapterUtils::PhxWriteReg(0x204, Test_SlotNum, 0, 0x3000000);
			PhxXAdapterUtils::PhxWriteReg(0x130, Test_SlotNum, 1, 0xaaaaaaaa);
		}
        //for sync line = 0 to 7
        for (unsigned int sync_line_val = 0; sync_line_val < 8; sync_line_val++)
        {
            //set the ovi voltage
            forceV = forceV+1;
            parameterRangeNum = sync_line_val+1;
            //set the dlog pass fail criteria
            meterLowerLimit = 0.9*forceV;         
            meterUpperLimit = 1.1* forceV;          
            meterTarget = forceV;                     
            parameterString = "";
            parameterString.concatSprintf( "Syncline %d,High,Meter,DC,Trigger", sync_line_val );
            pDlog->DefineParameter( "DM_TH", parameterRangeNum, meterTarget, "V", between, meterLowerLimit, meterUpperLimit,parameterString, "TBD");

            /********           Get data          *********/
            //pOviDriver->SetVoltage(OviSlot, oviChannel, forceV, 0.005, -0.005);
g_pmu->force( Test_SlotNum, pmu_chan, forceV, 16.0, 0.005, 0.005, DcvPmu::ForceVoltage);

            rangeString ="";
            rangeString.concatSprintf( " OVI Voltage is set to %fV\n SyncLine = SYNCBUS_LINE_%d", forceV,sync_line_val );
            pDlog->BreakWhenSelected( rangeString );

            //Meter Sampling parameters            
            beforeDelay = 0; 
            betweenDelay =4;
            average =2;
            beforeDelay = beforeDelay * 1e-6;
            betweenDelay = betweenDelay * 1e-6;

            //Set the meter up
            pDctmDriver->SetDCMsrCapture (Test_SlotNum, Test_ChanNum, sampleSize,DCTM_DMSR_CAPTURE_MODE_AVERAGE ,average,beforeDelay); //need to set average to 2, 1 not working. Delay = 0
            pDctmDriver->StartDCMsr(Test_SlotNum, Test_ChanNum, (SYNCBUS_LINE)(sync_line_val));//     SYNCBUS_LINE_DISABLED,sampleSize      ,0.00000

			if(g_sysPhx)
				pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
			else
				pDctmDriver->WaitmSec(1);


			for ( int i = 0;  i < sampleSize;  i++ )
            {   
                //pSbaDriver->SyncBusCPUTrigger(SbaSlot,(SYNCBUS_LINE)(sync_line_val) );  
				if(!g_sysPhx){
					tester->TriggerSyncBus( Test_SlotNum, (SYNCBUS_LINE)(sync_line_val) );
				}else{
					PhxXAdapterUtils::generateEvant(Test_SlotNum,(0x1 << sync_line_val));
				}
				if(g_sysPhx)
					pDctmDriver->WaitWithSlotWrite(10, Test_SlotNum);
				else
					pDctmDriver->WaitmSec(0.01);

            }

//			pDctmDriver -> WriteRegister(Test_SlotNum, (unsigned short) 0x80,(unsigned short) 0x2a);//Stop Measure
             /* wait for sampling to comlete */
			if(g_sysPhx)
				pDctmDriver->WaitWithSlotWrite(sampleWait, Test_SlotNum);
			else
				pDctmDriver->WaitmSec(sampleWait * 0.001);


            pDctmDriver->ReadDCMsrCapture(Test_SlotNum, Test_ChanNum,&gs_highMeterArray[0],&gs_lowMeterArray[0],&gs_sourceValRet[0],0.001,&overrange[0]);
            for (short flag = 0 ; flag < 4 ; flag++)
                if (overrange[flag])
                {  
                   sprintf( mtrErrStr,"Fail: Meter Over Range, %s,Slot %i, Chan %i, Test %s,  Parameter %s \n", overLoadStr[flag],Test_SlotNum, Test_ChanNum, Test_Name.getSafeString(), Parameter_Name.getSafeString() );
                   dlogF.printf(mtrErrStr);
                   rtnBool=true;    
                   meterOverRange = true;
                }
            rangeString ="";
            rangeString.concatSprintf( " Data Read Back SyncLine\n High Meter Array[0] = %fV \n Low Meter Array[0] = %fV", gs_highMeterArray[0],gs_lowMeterArray[0] );
            pDlog->BreakWhenSelected( rangeString );

            /********           Process Data   *********/
            //Get the Average
            highMeterAverage =ArrayAverage(&gs_highMeterArray[0],sampleSize);
            lowMeterAverage =ArrayAverage(&gs_lowMeterArray[0],sampleSize);
            
            /********        Log the  Data        ********/
            // High Meter  -------------------1----------------------
            // Dlog Parameter
            dlgBool = pDlog->DataLogParameterAndBreakOnFail( highMeterAverage, EngNotFormat, 4, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            rtnBool &= dlgBool; 

            // Low Meter  -------------------2----------------------
            parameterString = "";
            parameterString.concatSprintf( "Syncline %d,Low,Meter,DC,Trigger", sync_line_val );   
            pDlog->DefineParameter( "DM_TL", parameterRangeNum, meterTarget, "V", between, meterLowerLimit, meterUpperLimit,parameterString, "TBD");
            // Dlog Parameter
            dlgBool = pDlog->DataLogParameterAndBreakOnFail( lowMeterAverage, EngNotFormat, 4, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            rtnBool &= dlgBool;
           // Check each time through the loop to determine if the user has pressed Reset
            if ( HasUserRequestedReset()==true ) break;
        }//End syncline For



/******************************************************************************************/
/****** Check the sampling frequency using the sequencer to  generate a pulse on     *****/
/****** the ovi and counting the number of DCTM meter samples within the pulse       *****/
/******************************************************************************************/
        //Setup the dLog Parameters
        pDlog->DefineParameter( "DM_SH", 0, pulseTarget, "S", between, pulseLowerLimit, pulseUpperLimit,"Sampling,DC,Meter,High", "TBD");
        //initalise the Ovi to 0V
        forceV=0.00;
        //pOviDriver->SetVoltage(OviSlot, oviChannel, forceV, 0.005, -0.005);
g_pmu->force( Test_SlotNum, pmu_chan, forceV, 16.0, 0.005, 0.005, DcvPmu::ForceVoltage);

        rangeString ="";
        pDctmDriver->SetDCMsrRange (Test_SlotNum, Test_ChanNum, 11.0);
        rangeString.concatSprintf( "Before Sequencer Record: OVI Voltage is set to %fV ", forceV);
        pDlog->BreakWhenSelected( rangeString );
		if(g_sysPhx)
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
		else
			pDctmDriver->WaitmSec(1);



        //set the sampling parameters
        beforeDelay =0;     
        average =2000;
        noofAverages=1;
        betweenDelay = average+beforeDelay+100;
        beforeDelay = beforeDelay * 1e-6;  
        betweenDelay = betweenDelay * 1e-6;
        sampleSize=noofAverages*average;
        sampleWait=sampleSize+100;

        pDctmDriver->SetDCMsrCapture (Test_SlotNum, Test_ChanNum, noofAverages, DCTM_DMSR_CAPTURE_MODE_ACQUIRE,average,beforeDelay);
        pDctmDriver->StartDCMsr(Test_SlotNum, Test_ChanNum, SYNCBUS_LINE_DISABLED,noofAverages,betweenDelay);//noofaverages here is no of triggers

        /**************           Start of sequencer record       **************/
        //Clear the sequencer and start sequence record
        //pSbaDriver->ClearSequencer();
        tester->ClearSequencer();
        //pSbaDriver->StartSequenceRecording("DigitizePulseFromOvi");
        tester->StartSequenceRecording("DigitizePulseFromOvi");
        pDctmDriver->GenerateDCSelfTestTriggers(Test_SlotNum,Test_ChanNum);
        //give a little lead time before Pulse
        //pDctmDriver->WaitWithSlotWrite(100, Test_SlotNum);
        tester->SequenceWait(1.0e-4);
        //Heres the Pulse
        //pOviDriver->SetVoltage(OviSlot, oviChannel, oviPulseVolts, 0.005, -0.005);
        g_pmu->force( Test_SlotNum, pmu_chan, oviPulseVolts, 16.0, 0.005, 0.005, DcvPmu::ForceVoltage);

        //pDctmDriver->WaitWithSlotWrite((UINT)oviPulseWidth, Test_SlotNum);
        // THCTL driver on PHX systems has more settling delay than Xseries.
        // This will compensate to make the actual pulse width the same.
        if (g_sysPhx)
          WaitWithSlotWrite((UINT) (879), Test_SlotNum);
        else
          tester->SequenceWait((UINT)oviPulseWidth*1.0e-6);
        //pOviDriver->SetVoltage(OviSlot, oviChannel, 0.0, 0.005, -0.005);
        g_pmu->force( Test_SlotNum, pmu_chan, 0.0, 16.0, 0.005, 0.005, DcvPmu::ForceVoltage);

        //pSbaDriver->EndSequenceRecording(); 
        tester->EndSequenceRecording();
        //end of sequencer record
        /**************          end  of sequencer record       ****************/
  
        //start the sequencer
        //pSbaDriver->StartSequence("DigitizePulseFromOvi");
tester->StartSequence("DigitizePulseFromOvi");
        //pSbaDriver->WaitForSequencer();
unsigned int errCode = tester->WaitForSequencer();
		if(g_sysPhx)
			pDctmDriver->WaitWithSlotWrite(sampleWait, Test_SlotNum); //wait for sampling to complete
		else
			pDctmDriver->WaitmSec(sampleWait * 0.001);


        pDctmDriver->StopDCMsr(Test_SlotNum, Test_ChanNum);
        
// Check for sequencer time-out    
if (errCode != 1) 
{
    char errStr[256] = "";
    sprintf( errStr, "Sequencer timeout or other Sequencer error, error code = %i", static_cast<int>(errCode) );
    tester->DLogTestMessage(1, errStr );

    // Clean up if sequence did not finish
    tester->AbortSequence();
}  

        pDctmDriver->ReadDCMsrCapture(Test_SlotNum, Test_ChanNum,&gs_highMeterArray[0],&gs_lowMeterArray[0],&gs_sourceValRet[0],0.003,&overrange[0]);
        for (short flag = 0 ; flag < 4 ; flag++)
            if (overrange[flag])
            {  
               sprintf( mtrErrStr,"Fail: Meter Over Range, %s,Slot %i, Chan %i, Test %s,  Parameter %s \n", overLoadStr[flag],Test_SlotNum, Test_ChanNum, Test_Name.getSafeString(), Parameter_Name.getSafeString() );
               dlogF.printf(mtrErrStr);
               rtnBool=true;    
               meterOverRange = true;
            }

        rangeString="";
        rangeString.concatSprintf("Data Read Back Sampling.\n High Meter Array[0] = %fV \n Low Meter Array[0] = %fV", gs_highMeterArray[0],gs_lowMeterArray[0] );

        //******* Proess Data *******
        highMeterPulseCount =0;
        startCount = false;
        inCount = false;
        outCount =false;
        //count how long the pulse is high (>75% of Pulse voltage)
        for (  int i = 0;  i < pulseTestSampleSize;  i++ )
        {//get the pulse widths 
           //the following is required due to the slewing of the analog electronics
            if (gs_highMeterArray[i] > 0.05 * oviPulseVolts) startCount = true;
            //The count below includes the wait in the data before the pulse occurs and accounts for the slewing
            if (highMeterPulseCount > 200) inCount =true;               
            if ((inCount == true) && (gs_highMeterArray[i] < 0.95 * oviPulseVolts)) outCount = true;
            if ((startCount == true) && (outCount == false)) highMeterPulseCount++;
        }
       //initalise the counts 
        lowMeterPulseCount =0;
        startCount = false;
        inCount = false;
        outCount =false;
        //count how long the pulse is high (>75% of Pulse voltage)
        for ( int i = 0;  i < pulseTestSampleSize;  i++ )
        {//get the pulse widths 
           //the following is required due to the slewing of the analog electronics
            if (gs_lowMeterArray[i] > 0.05 * oviPulseVolts) startCount = true;
            //The count below includes the wait in the data before the pulse occurs and accounts for the slewing
            if (lowMeterPulseCount > 200) inCount =true;
            if ((inCount == true) && (gs_lowMeterArray[i]< 0.95 * oviPulseVolts)) outCount = true;
            if ((startCount == true) && (outCount == false)) lowMeterPulseCount++;
        }
  
        //set the DataLogger limits and target
    if(!g_sysPhx) {
          pulseLowerLimit = 976*1e-6;     //set a window on 1ms pulse
          pulseUpperLimit=986*1e-6;      //set a window on 1ms pulse
          pulseTarget=981*1e-6;          //set target
    } else {
          // SPR 175246:  Use the same limits spread for DMDx/DxV as in
          // previous releases, but the target pulse width now matches
          // Xseries, and the pulse width from THCTL / VTREF has been tuned to
          // generate that pulse width.  The Limits for Xseries are +/- 5
          // usec, and for DMDx/ DxV, the limits are +/- 25 usec.  We do not
          // know why the pulse width varies more on DMDx; the looser limits
          // were introduced in the Osprey project.
          pulseLowerLimit = 956*1e-6;     //set a window on 1ms pulse
          pulseUpperLimit=1006*1e-6;    //set a window on 1ms pulse
          pulseTarget=981*1e-6;          //set target
    }

        // High Meter  -------------------1----------------------
        // Dlog Parameter
        pDlog->DefineParameter( "DM_SH", 0, pulseTarget, "S", between, pulseLowerLimit, pulseUpperLimit,"Sampling,DC,Meter,High", "TBD");
        dlgBool = pDlog->DataLogParameterAndBreakOnFail( highMeterPulseCount*1e-6, EngNotFormat, 4, DCV::DLOG_SCALE_MICRO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
        rtnBool &= dlgBool;

        // Low Meter  -------------------2----------------------
        pDlog->DefineParameter( "DM_SL",0, pulseTarget, "S", between, pulseLowerLimit, pulseUpperLimit,"Sampling,DC,Meter,Low", "TBD");
        // Dlog Parameter
        dlgBool = pDlog->DataLogParameterAndBreakOnFail( lowMeterPulseCount*1e-6, EngNotFormat, 4, DCV::DLOG_SCALE_MICRO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
        rtnBool &= dlgBool; 

        if (meterOverRange == true)
        {
             pDlog->DefineParameter("DM_OR", 0, false, passfail, "Meter Over Range","TBD");
             dlgBool = pDlog->DataLogParameterAndBreakOnFail(meterOverRange);
             rtnBool &= dlgBool;
        }
        pDlog->DataLogTestEnd(rtnBool);

        //reset the OVI
        //pOviDriver->SetVoltage(OviSlot, oviChannel, 0.0, 0.005, -0.005);
g_pmu->force( Test_SlotNum, pmu_chan, 0.0, 16.0, 0.005, 0.005, DcvPmu::ForceVoltage);

        //pOviDriver->GateOff(OviSlot, oviChannel);
g_pmu->gate_off( Test_SlotNum, pmu_chan);
g_pmu->init(Test_SlotNum);
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();
        pDctmDriver->SetDefault(Test_SlotNum, Test_ChanNum,DCTM_STAGE_DC);
        
        // Reconnect THCTL to SyncBus
        if(g_sysPhx)
        {
            PhxXAdapterUtils::PhxWriteReg(0x204, Test_SlotNum, 0, 0x02000000);
            PhxXAdapterUtils::PhxWriteReg(0x130, Test_SlotNum, 1, 0x88888888);
        }
        
        } // end if( IsUserSelectedTest() )

    return( rtnBool );

} // dctm_ck::Differential_DCMeasureTrigger() */

//------------------------------------------------------------------------------
// Method: 			Differential_DCMeasureLinearity
// Description:		This test checks the Accuracy of the A/D converter at several voltages.
// Preconditions:	OVI Present 
// Inputs:          None
// Return:          Pass/Fail
// Notes:This test cannot check the linearity of the Converter due to the inaccuracy
//       of the OVI source. 
//------------------------------------------------------------------------------
bool dctm_ck::Differential_DCMeasureLinearity()
{

    DiagCriteriaFlt dlogF;
//    DiagCriteriaFlt dlogI;
    bool rtnBool = true;  // AND the dlogBool result with this for each parameter
    bool dlgBool = false; // true=pass from dlogF or dlogI between function
//    bool passBool = false; // pass/fail test result
//    int parameterRangeNum = 1;
//    int parameterRangeMax = 4;
    EV_String rangeString = "";

    //Set the relay variable
    unsigned long long meterRelaysOnBoard =  
    DCTM_CONN_RELAY_DMHD_DMLD   |
    DCTM_CONN_RELAY_DMHP_DMLP   |
    DCTM_CONN_RELAY_DMLP_GND    |
    DCTM_CONN_RELAY_HPMH_DMHD   |
    DCTM_CONN_RELAY_BRD_CAL_HPMH |
    DCTM_CONN_RELAY_BRD_CAL_HPML |
    DCTM_CONN_RELAY_BRD_AB_HPMH ;
    ///| DCTM_CONN_RELAY_BRD_AB1_AB12;
    if(!g_sysPhx)
      meterRelaysOnBoard |= DCTM_CONN_RELAY_BRD_AB1_AB12;

    // For HCLB
    unsigned long long meterRelaysHclb =  
    DCTM_CONN_RELAY_DMHD_DMLD   |
    DCTM_CONN_RELAY_DMHP_DMLP   |
    DCTM_CONN_RELAY_DMLP_GND    |
    DCTM_CONN_RELAY_BMH_DMHD    |
    DCTM_CONN_RELAY_BML_DMLD;
    unsigned long long meterRelays;


    //read meter paraneters
    const int sampleSize = 100;                //TODO num of samples. the loop time is not really affected by this.
    int sampleWait=sampleSize+100;              //amout of time to wait for sampling to end ??
//    double gs_highMeterArray[sampleSize];
//    double gs_lowMeterArray[sampleSize];
//    double gs_sourceValRet[sampleSize];                     //returns the value of the source during meter read
    double highMeterAverage = 0;
    double lowMeterAverage = 0;

    bool overrange[4]; 
    char mtrErrStr[1024];
    const char* overLoadStr[4] = {"High+", "High-", "Low+", "Low-"};


    //OVI parameters
//    const int pmuInitSettleTime = 30;        //OVI Init settle time 30mS
    const int pmuSettleTime = 30;             //OVI Voltage out settle time 30mS?
    double forceV=0;                            //OVI voltage
    //set the values that linearity is going to be checked at. 11V range
    const double testArrayValues[] = {-11.0,-10.0,-8.0,-6.0,-4.0,-2.0,0,2.0,4.0,6.0,8.0,10.0,11.0};
    const int testArraySize = 13; //number of points to check
    double beforeDelay = 0; 
    double betweenDelay = 70;
    unsigned int average =64;


    pDlog->DefineTest( (char*)"Differential_DCMeasureLinearity",  (char*)"912-1123-00F00", Test_SlotNum, Test_ChanNum, (char*)"_CHX", (char*)"_CH");
    if ( IsUserSelectedTest() )
    {
	//Disconnect all relays on HCLB
        if ( ConnectionMode == BACKPLANEHCLB_MODE ) 
	    pConnections->disconnect_hclb_AllBus();

        pDctmDriver->SetDefault(Test_SlotNum, Test_ChanNum,DCTM_STAGE_DC);
        //initalise arrays
        for ( int i = 0;  i < sampleSize;  i++ )
        {
            gs_highMeterArray[i]=0;
            gs_lowMeterArray[i]=0;
        }

        pDlog->DataLogTestTitle();
        pDlog->DefineParameter( "DM_LH", 0,forceV, "V", between, forceV-0.04, forceV+0.04,"Linearity,DC,High,Meter", "TBD");


        /********        Set up the OVI          *******/    
        //Init the OVI Board
        forceV = 0;
        //pOviDriver->ConnectLocalGroundSense (OviSlot, VI_RELAY_CLOSE);
g_pmu->close_local_ground_sense( Test_SlotNum);

        if(g_sysPhx){
          PhxXAdapterUtils::controlXAdapterAbusRelays(Test_SlotNum, false, false, false, false);
          PhxXAdapterUtils::controlXAdapterCalRelays(Test_SlotNum, true);
        }
        else{ 
          PhxXAdapterUtils::controlXAdapterAbusRelays(Test_SlotNum, true,true, true, true);
        }

        switch ( ConnectionMode )
        {
            case BACKPLANE_MODE:
            case BACKPLANEHCLB_MODE:
               meterRelays = meterRelaysHclb;
               break;
            case ONBOARD_MODE:
            default:
               meterRelays = meterRelaysOnBoard;
               break;
        }

        //pOviDriver->SetVoltage(OviSlot, oviChannel, forceV, 0.0004, -0.0004);
int pmu_chan = g_pmu->get_pmu_info()->first_channel_num;
		
g_pmu->force( Test_SlotNum, pmu_chan, forceV, (forceV < 0)?-16.0:16.0, 0.0004, 0.005, DcvPmu::ForceVoltage);        

/*
        if ( ConnectionMode == ONBOARD_MODE )
        {
            //pOviDriver->ConnectAnalog(OviSlot, oviChannel, OVI_LOCAL);
g_pmu->connect_force(Test_SlotNum, pmu_chan);  // LOCAL
g_pmu->close_relay_analog_bus_hi( Test_SlotNum, pmu_chan, 1);
        }
        else
        {
            //pOviDriver->Connect(OviSlot, oviChannel, VI_LOCAL);
g_pmu->connect_force(Test_SlotNum, pmu_chan);  // LOCAL
        }
g_pmu->close_relay_analog_bus_hi( Test_SlotNum, pmu_chan, 1);
*/

        if(g_sysPhx){
          g_pmu->close_relay_cal_bus(Test_SlotNum, pmu_chan);
          SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_BLF_N", false); //open K27
          SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_GND_N", true); //close K8
        }
        else{ 
          g_pmu->connect_force(Test_SlotNum, pmu_chan);  // LOCAL
          g_pmu->close_relay_analog_bus_hi( Test_SlotNum, pmu_chan, 1);
        }
	//Enable OVI Vout
        //pOviDriver->GateOn(OviSlot, oviChannel); 
g_pmu->gate_on( Test_SlotNum, pmu_chan);
		pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

        pDlog->BreakWhenSelected( "OVI Voltage set to 0V");

        /********       Set up the DC Meter     *********/
        //set the Meter relays
        pDctmDriver->ConnectDC(Test_SlotNum,Test_ChanNum,meterRelays);
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->connect_hclb_DCLoadBus(Test_SlotNum, Test_ChanNum);

        pDlog->BreakWhenSelected( "Ovi Channel 1 connected to Pos Meter Inputs,Neg Inputs Grounded" );

        //set DCTM measure range
        pDctmDriver->SetDCMsrRange (Test_SlotNum, Test_ChanNum, 11.0);
        pDlog->BreakWhenSelected( "The Meter Range is set to 11V" );
        //Setup the data capture Trigger  
//        pDctmDriver->StartDCMsr(Test_SlotNum, Test_ChanNum, SYNCBUS_LINE_1);

        //for ovi voltage = test_array_value[0..testArraySize]
        for ( int test_step = 0; test_step < testArraySize; test_step++)
        {
            //set the ovi voltage
            forceV = testArrayValues[test_step]; 
            pDlog->DefineParameter( "DM_LH", test_step+1,forceV, "V", between, forceV-0.04, forceV+0.04,"Linearity,DC,High,Meter", "TBD");
            
            //pOviDriver->SetVoltage(OviSlot, oviChannel, forceV, 0.0004, -0.0004);
			//	pDctmDriver->WaitWithSlotWrite(1000 * 5, Test_SlotNum); /* wait for ovi to settle  ovi spec is 200uS to .2%*/
g_pmu->gate_off( Test_SlotNum, pmu_chan);
g_pmu->force( Test_SlotNum, pmu_chan, forceV, (forceV < 0)?-16.0:16.0, 0.0004, 0.001, DcvPmu::ForceVoltage);
g_pmu->gate_on( Test_SlotNum, pmu_chan);
			pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

            beforeDelay = 0; 
            betweenDelay = 4;
            average =2;
            sampleWait = (int)(betweenDelay*sampleSize);
            beforeDelay = beforeDelay * 1e-6;
            betweenDelay = betweenDelay * 1e-6;

            pDctmDriver->SetDCMsrCapture (Test_SlotNum, Test_ChanNum, sampleSize, DCTM_DMSR_CAPTURE_MODE_AVERAGE,average,beforeDelay); //need to set average to 2, 1 not working. Delay = 0
            pDctmDriver->StartDCMsr(Test_SlotNum, Test_ChanNum, SYNCBUS_LINE_DISABLED,sampleSize,betweenDelay);//     SYNCBUS_LINE_DISABLED,sampleSize      ,0.000002
            pDctmDriver->GenerateDCSelfTestTriggers(Test_SlotNum,Test_ChanNum);
            pDctmDriver->WaitWithSlotWrite(sampleWait, Test_SlotNum);
            pDctmDriver->ReadDCMsrCapture(Test_SlotNum, Test_ChanNum,&gs_highMeterArray[0],&gs_lowMeterArray[0],&gs_sourceValRet[0],0.0003,&overrange[0]);
            for (short flag = 0 ; flag < 4 ; flag++)
                if (overrange[flag])
                {  
                   sprintf( mtrErrStr,"Fail: Meter Over Range, %s,Slot %i, Chan %i, Test %s,  Parameter %s \n", overLoadStr[flag],Test_SlotNum, Test_ChanNum, Test_Name.getSafeString(), Parameter_Name.getSafeString() );
                   dlogF.printf(mtrErrStr);
                   rtnBool=true;    
                }
  
            rangeString="";
            rangeString.concatSprintf( " Data Read Back Linearity\n OVI Set to %lfV\n High Meter Array[0] = %lfV \n Low Meter Array[0] = %lfV",forceV,gs_highMeterArray[0],gs_lowMeterArray[0] ); 
            pDlog->BreakWhenSelected( rangeString );

            /********           Process Data   *********/
            //Get the Average
            highMeterAverage = ArrayAverage(&gs_highMeterArray[0],sampleSize);
            lowMeterAverage = ArrayAverage(&gs_lowMeterArray[0],sampleSize);

            // High Meter  -------------------1----------------------
            // Dlog Parameter
            dlgBool = pDlog->DataLogParameterAndBreakOnFail( highMeterAverage, EngNotFormat, 4, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            rtnBool &= dlgBool;

            // High Meter  -------------------2----------------------
            // Dlog Parameter
            pDlog->DefineParameter( "DM_LL", test_step+1,forceV, "V", between, forceV-0.04, forceV+0.04,"Linearity,DC,Low,Meter", "TBD");
            dlgBool = pDlog->DataLogParameterAndBreakOnFail( lowMeterAverage, EngNotFormat, 4, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            rtnBool &= dlgBool;

        }//end for loop
        //Gate off the OVI
        //pOviDriver->GateOff(OviSlot, oviChannel);
g_pmu->gate_off( Test_SlotNum, pmu_chan);

        //pOviDriver->BoardInit(OviSlot);
		//	pDctmDriver->WaitWithSlotWrite(1000 * pmuSettleTime, Test_SlotNum);
g_pmu->init(Test_SlotNum); 
		pDctmDriver->WaitWithSlotWrite(1000 * pmuSettleTime, Test_SlotNum);

        if ( ConnectionMode == BACKPLANEHCLB_MODE )
	    pConnections->disconnect_hclb_AllBus();
        pDctmDriver->SetDefault(Test_SlotNum, Test_ChanNum,DCTM_STAGE_DC);
        pDlog->DataLogTestEnd(rtnBool);

    } // end if( IsUserSelectedTest() )

    return( rtnBool );
} // dctm_ck::Differential_DCMeasureLinearity() */

 

//------------------------------------------------------------------------------
// Method: 			Differential_DCMeasureClampedInputs
// Description:		Tests the clamped inputs.Checks within limits first and the 
//                  checks each input at a valid clamp voltage.The tests checks
//                  (DMHD) and then (DMHD & DMHP) and then  (DMHD & DMHP & DMLD) and 
//                  finally (DMHD & DMHP & DMLD DMLP);
// Preconditions:	
// Inputs:
// Return:
// Notes:
//------------------------------------------------------------------------------
bool dctm_ck::Differential_DCMeasureClampedInputs()
{

    DiagCriteriaFlt dlogF;
//    DiagCriteriaFlt dlogI;
    bool rtnBool = true;  // AND the dlogBool result with this for each parameter
    bool dlgBool = false; // true=pass from dlogF or dlogI between function
//    bool passBool = false; // pass/fail test result
    int parameterRangeNum = 0;
//    int parameterRangeMax = 4;
    EV_String rangeString = "";
    char breakString[MAX_BREAK_STRING_LEN] = "";    // used with BreakWhenRequested()

    //Set the relay variable
    unsigned long long testDMHDRelays =  
    DCTM_CONN_RELAY_BRD_AB1_AB12|
    DCTM_CONN_RELAY_BRD_AB_HPMH |

        DCTM_CONN_RELAY_BRD_CAL_HPMH |
        DCTM_CONN_RELAY_BRD_CAL_HPML |

    DCTM_CONN_RELAY_HPMH_DMHD   |
    DCTM_CONN_RELAY_DMLD_DMLP   |
    DCTM_CONN_RELAY_DMHP_DMLP   |
    DCTM_CONN_RELAY_DMLP_GND;

    //Set the relay variable
    unsigned long long testDMHPRelays =  
    DCTM_CONN_RELAY_BRD_AB1_AB12|
    DCTM_CONN_RELAY_BRD_AB_HPMH |

        DCTM_CONN_RELAY_BRD_CAL_HPMH |
        DCTM_CONN_RELAY_BRD_CAL_HPML |

    DCTM_CONN_RELAY_HPMH_DMHD   |
    DCTM_CONN_RELAY_DMHD_DMHP   |
    DCTM_CONN_RELAY_DMLD_DMLP   |
    DCTM_CONN_RELAY_DMLP_GND;
  
    //Set the relay variable   
    unsigned long long testDMLPRelays =  
    DCTM_CONN_RELAY_BRD_AB1_AB12|
    DCTM_CONN_RELAY_BRD_AB_HPMH |

        DCTM_CONN_RELAY_BRD_CAL_HPMH |
        DCTM_CONN_RELAY_BRD_CAL_HPML |

    DCTM_CONN_RELAY_HPMH_DMHD   |
    DCTM_CONN_RELAY_DMHD_DMHP   |
    DCTM_CONN_RELAY_DMHD_DMLD   |
    DCTM_CONN_RELAY_DMLP_GND;

    //Set the relay variable
    unsigned long long testDMLDRelays =  
    DCTM_CONN_RELAY_BRD_AB1_AB12|
    DCTM_CONN_RELAY_BRD_AB_HPMH |

        DCTM_CONN_RELAY_BRD_CAL_HPMH |
        DCTM_CONN_RELAY_BRD_CAL_HPML |

    DCTM_CONN_RELAY_HPMH_DMHD   |
    DCTM_CONN_RELAY_DMHD_DMHP   |
    DCTM_CONN_RELAY_DMHP_DMLP   |
    DCTM_CONN_RELAY_DMLD_DMLP;      

    unsigned long long relayConfigTestArray[]= {testDMHDRelays,testDMHPRelays,testDMLPRelays,testDMLDRelays};
    unsigned long long meterRelays;
    
    //Set the relay variable
    unsigned long long testDMHDRelaysHclb =  
    DCTM_CONN_RELAY_BMH_DMHD    |
    DCTM_CONN_RELAY_DMLD_DMLP   |
    DCTM_CONN_RELAY_DMHP_DMLP   |
    DCTM_CONN_RELAY_DMLP_GND;

    //Set the relay variable
    unsigned long long testDMHPRelaysHclb =  
    DCTM_CONN_RELAY_BMH_DMHD    |
    DCTM_CONN_RELAY_DMHD_DMHP   |
    DCTM_CONN_RELAY_DMLD_DMLP   |
    DCTM_CONN_RELAY_DMLP_GND;
  
    //Set the relay variable   
    unsigned long long testDMLPRelaysHclb =  
    DCTM_CONN_RELAY_BMH_DMHD    |
    DCTM_CONN_RELAY_DMHD_DMHP   |
    DCTM_CONN_RELAY_DMHD_DMLD   |
    DCTM_CONN_RELAY_DMLP_GND;

    //Set the relay variable
    unsigned long long testDMLDRelaysHclb =  
    DCTM_CONN_RELAY_BMH_DMHD   |
    DCTM_CONN_RELAY_DMHD_DMHP   |
    DCTM_CONN_RELAY_DMHP_DMLP   |
    DCTM_CONN_RELAY_DMLD_DMLP; 
    unsigned long long relayConfigTestArrayHclb[]= {testDMHDRelaysHclb,testDMHPRelaysHclb,testDMLPRelaysHclb,testDMLDRelaysHclb};
    int inputIndex =4;

    //dLog parameters
//    double clampUpperLimitI;
//    double clamplowerLimitI;

    const int pmuInitSettleTime = 50;    //Ovi Init settle time 30mS
    const int pmuSettleTime = 10;         //OVI Voltage out settle time 30mS?
    double forceV=0.0;                      //OVI voltage
    double forceI=0.0;
    double pmuCurrentMeas=0.0;                //Measured current at OVI output
    double pmuVoltageMeas=0.0;                //Measured current at OVI output
    //OVI voltages used to clamp the inputs
//    double    oviHiClampPos;
//    double    oviLowClampPos;
//    double    oviHiClampNeg;
//    double    oviLowClampNeg;
//    double    oviPosTestVoltage;
//    double    oviNegTestVoltage;
//    double    voltage;

    pDlog->DefineTest( (char*)"Differential_DCMeasureClampedInputs", (char*)"912-1123-00F00", Test_SlotNum, Test_ChanNum, (char*)"_CHX", (char*)"_CH");

    if ( IsUserSelectedTest() )
    {
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();

        pDlog->DataLogTestTitle( );

        pDctmDriver->SetDefault(Test_SlotNum, Test_ChanNum,DCTM_STAGE_DC);

        //pOviDriver->BoardInit(OviSlot);
g_pmu->init(Test_SlotNum); 
int pmu_chan = g_pmu->get_pmu_info()->first_channel_num;

        //soft init on all channels
        pDctmDriver->WaitWithSlotWrite(pmuInitSettleTime, Test_SlotNum);

        if ( ConnectionMode == ONBOARD_MODE )
        {
            //pOviDriver->ConnectAnalog(OviSlot, oviChannel, OVI_LOCAL);
g_pmu->connect_force(Test_SlotNum, pmu_chan);  // LOCAL
g_pmu->close_relay_analog_bus_hi( Test_SlotNum, pmu_chan, 1);
        }
        else
        {
            //pOviDriver->Connect(OviSlot, oviChannel, OVI_LOCAL);
g_pmu->connect_force(Test_SlotNum, pmu_chan);  // LOCAL
        }
        //pOviDriver->ConnectLocalGroundSense (OviSlot, VI_RELAY_CLOSE); 
g_pmu->close_local_ground_sense( Test_SlotNum);

        //pOviDriver->GateOn(OviSlot, oviChannel);
g_pmu->gate_on( Test_SlotNum, pmu_chan);
		pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

        /********  Set up the DC Meter     *********/
        //set DCTM measure range
        pDctmDriver->SetDCMsrRange (Test_SlotNum, Test_ChanNum, 11.0);
        pDlog->BreakWhenSelected( (char*)"Meter Measure set to 11V Range" );
        //Check the under voltage condition for each relay combination
        for ( int i = 0;  i < inputIndex;  i++ )
        {
            parameterRangeNum = i+1;
            //set the relays
            if ( ConnectionMode == ONBOARD_MODE )
                meterRelays = relayConfigTestArray[i];
            else
                meterRelays = relayConfigTestArrayHclb[i];
            pDctmDriver->ConnectDC(Test_SlotNum,Test_ChanNum,meterRelays);
            if ( ConnectionMode == BACKPLANEHCLB_MODE )
                pConnections->connect_hclb_DCLoadBus(Test_SlotNum, Test_ChanNum);
            // Positive clamp  1-------------------Test Clamps within range at OVI = 11.5 volts ----------------------
            pDlog->DefineParameter( (char*)"DM_CLP", parameterRangeNum, 5.0e-6, (char*)"A", between, -15.0e-6, 15.0e-6,(char*)"InRange,Pos,Clamp Test,DC,Mtr", (char*)"TBD");
            forceV = 11.0;
            //pOviDriver->SetVoltage(OviSlot, oviChannel, forceV, 0.000005, -0.000005);
g_pmu->force( Test_SlotNum, pmu_chan, forceV, 16.0, 0.000005, 0.000005, DcvPmu::ForceVoltage);

			pDctmDriver->WaitWithSlotWrite(1000 * pmuSettleTime, Test_SlotNum);
            sprintf(breakString,"OVI set to %fV",forceV); 
            pDlog->BreakWhenSelected(breakString);

            //make the current measurement
            //pmuCurrentMeas = pOviDriver->MeasureCurrent (OviSlot, oviChannel);
g_pmu->set_measure_mode_current( Test_SlotNum, pmu_chan, 0.000005);
g_pmu->measure(Test_SlotNum, pmu_chan, &pmuCurrentMeas);

            sprintf(breakString,"OVI current measured at 11V= %fuA", pmuCurrentMeas); 
            pDlog->BreakWhenSelected( breakString );
            // Dlog Parameter
            dlgBool = pDlog->DataLogParameterAndBreakOnFail( pmuCurrentMeas, EngNotFormat, 6, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            rtnBool &= dlgBool;
    
            // Negetive clamp  2-------------------Test Clamps within range at OVI = -11 volts----------------------
            pDlog->DefineParameter( "DM_CLN", parameterRangeNum, -5.0e-6, "A", between, -15.0e-6, 15.0e-6,"InRange,Neg,Clamp Test,DC,Mtr", "TBD");
            forceV = -11.0;
            //pOviDriver->SetVoltage(OviSlot, oviChannel, forceV, 0.000005, -0.000005);
g_pmu->force( Test_SlotNum, pmu_chan, forceV, 16.0, 0.000005, 0.000005, DcvPmu::ForceVoltage);
    
			pDctmDriver->WaitWithSlotWrite(1000 * pmuSettleTime, Test_SlotNum);
    
            //  Make current measurement
            //pmuCurrentMeas = pOviDriver->MeasureCurrent (OviSlot, oviChannel);
g_pmu->set_measure_mode_current( Test_SlotNum, pmu_chan, 0.000005);
g_pmu->measure(Test_SlotNum, pmu_chan, &pmuCurrentMeas);

            sprintf(breakString,"OVI current measured at -11V = %fuA", pmuCurrentMeas); 
            pDlog->BreakWhenSelected( breakString );
            // Dlog Parameter
            dlgBool = pDlog->DataLogParameterAndBreakOnFail( pmuCurrentMeas, EngNotFormat, 6, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            rtnBool &= dlgBool;
            //pOviDriver->SetVoltage(OviSlot, oviChannel, 0, 0.005, -0.005);
g_pmu->force( Test_SlotNum, pmu_chan, forceV, 16.0, 0.005, 0.005, DcvPmu::ForceVoltage);

            pDctmDriver->DisconnectDC(Test_SlotNum,Test_ChanNum,meterRelays);
            if ( ConnectionMode == BACKPLANEHCLB_MODE )
                pConnections->disconnect_hclb_DCLoadBus(Test_SlotNum, Test_ChanNum);
        }
 

        //Check the overvoltage Condition
        for ( int i = 0;  i < inputIndex;  i++ )
        {
            parameterRangeNum = i+1;
            if ( ConnectionMode == ONBOARD_MODE )
                meterRelays = relayConfigTestArray[i];
            else
                meterRelays = relayConfigTestArrayHclb[i];
            pDctmDriver->ConnectDC(Test_SlotNum,Test_ChanNum, meterRelays);
            if ( ConnectionMode == BACKPLANEHCLB_MODE )
                pConnections->connect_hclb_DCLoadBus(Test_SlotNum, Test_ChanNum);
   
/*******************************************************************/
/*************       Use Current to test the Clamps     **********/ 
/*******************************************************************/
            // Positive clamp  3-------------------Test Clamps outside range at OVI = 200uA per input----------------------
            pDlog->DefineParameter( "DM_CHP", parameterRangeNum, 13.5, "V", between,13.0, 14.5,"OutRange,Pos,Clamp Test,DC,Mtr", "TBD");
            forceI = 0.000400*(i+1);  // was 600 for 1.2K input resistor,new resistor = 2.54K
            //pOviDriver->SetCurrent(OviSlot, oviChannel, forceI, 16, -16, OVI_RANGE_5MA);
g_pmu->force( Test_SlotNum, pmu_chan, 16.0, 16.0, forceI, 5.0e-3, DcvPmu::ForceCurrent);

			pDctmDriver->WaitWithSlotWrite(1000 * pmuSettleTime, Test_SlotNum);
            sprintf(breakString,"OVI set to %lf A", forceI); 
            pDlog->BreakWhenSelected(breakString);
            //  Make current measurement
            //pmuVoltageMeas = pOviDriver->MeasureVoltage (OviSlot, oviChannel);
g_pmu->set_measure_mode_voltage( Test_SlotNum, pmu_chan, 16.0);
g_pmu->measure(Test_SlotNum, pmu_chan, &pmuVoltageMeas);

            sprintf(breakString,"OVI Voltage measured at %lf A = %lfV",forceI, pmuVoltageMeas); 
            pDlog->BreakWhenSelected( breakString );
            // Dlog Parameter
            dlgBool = pDlog->DataLogParameterAndBreakOnFail( pmuVoltageMeas, EngNotFormat, 4, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            rtnBool &= dlgBool;

            // Positive clamp  4-------------------Test Clamps outside range at OVI = -200uA per input----------------------
            pDlog->DefineParameter( "DM_CHN", parameterRangeNum,  -13.5, "V", between,-14.5,-13.0,"OutRange,Neg,Clamp Test,DC,Mtr", "TBD");
            forceI = -0.000400*(i+1);// was 600 for 1.2K input resistor,new resistor = 2.54K
            //pOviDriver->SetCurrent(OviSlot, oviChannel, forceI, 16, -16, OVI_RANGE_5MA);
g_pmu->force( Test_SlotNum, pmu_chan, 16.0, 16.0, forceI, 5.0e-3, DcvPmu::ForceCurrent);
			pDctmDriver->WaitWithSlotWrite(1000 * pmuSettleTime, Test_SlotNum);
            sprintf(breakString,"OVI set to %lf A", forceI); 
            pDlog->BreakWhenSelected(breakString);
            //  Make current measurement
            //pmuVoltageMeas = pOviDriver->MeasureVoltage (OviSlot, oviChannel);
g_pmu->set_measure_mode_voltage( Test_SlotNum, pmu_chan, 16.0);
g_pmu->measure(Test_SlotNum, pmu_chan, &pmuVoltageMeas);

            sprintf(breakString,"OVI Voltage measured at %lf A = %lfV",forceI, pmuVoltageMeas); 
            pDlog->BreakWhenSelected( breakString );
            // Dlog Parameter
            dlgBool = pDlog->DataLogParameterAndBreakOnFail( pmuVoltageMeas, EngNotFormat, 4, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            rtnBool &= dlgBool;
//End of test clamps using current
            pDctmDriver->DisconnectDC(Test_SlotNum,Test_ChanNum,meterRelays);
            if ( ConnectionMode == BACKPLANEHCLB_MODE )
                pConnections->disconnect_hclb_DCLoadBus(Test_SlotNum, Test_ChanNum);
        }
        pDlog->DataLogTestEnd(rtnBool);

        //Gate off the OVI and Init the OVI
        //pOviDriver->SetVoltage(OviSlot, oviChannel, 0, 0.005, -0.005);
g_pmu->force( Test_SlotNum, pmu_chan, forceV, 16.0, 0.005, 0.005, DcvPmu::ForceVoltage);

        //pOviDriver->GateOff(OviSlot, oviChannel);
g_pmu->gate_off( Test_SlotNum, pmu_chan);

        //pOviDriver->BoardInit(OviSlot);
g_pmu->init(Test_SlotNum); 
		pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);

        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();
        pDctmDriver->SetDefault(Test_SlotNum, Test_ChanNum,DCTM_STAGE_DC);
    } // end if( IsUserSelectedTest() )

    return( rtnBool );
} // dctm_ck::Differential_DCMeasureClampedInputs() */

 
//------------------------------------------------------------------------------
// Method: 			Differential_DCMeasureNoise
// Description:		
// Preconditions:	
// Inputs:
// Return:
// Notes:
//------------------------------------------------------------------------------
bool dctm_ck::Differential_DCMeasureNoise()
{

    DiagCriteriaFlt dlogF;
//    DiagCriteriaFlt dlogI;
    bool rtnBool = true;                 // AND the dlogBool result with this for each parameter
    bool dlgBool = false;                // true=pass from dlogF or dlogI between function
//    bool passBool = false;               // pass/fail test result
    int parameterRangeNum = 1;
//    int parameterRangeMax = 4;
    EV_String rangeString = "";


    //Set the relay variables
    unsigned long long relay_gnd_meter_inputs =DCTM_CONN_DC_MSR_INIT;
    unsigned long long relay_gnd_meter_inputsHclb =
        DCTM_CONN_RELAY_DMHP_DMLP   |
        DCTM_CONN_RELAY_DMLP_GND    |
        DCTM_CONN_RELAY_DSDZ_BDZ    |
        DCTM_CONN_RELAY_BMH_DMHD    |
        DCTM_CONN_RELAY_BML_DMLD;

    //read meter paraneters
    int sampleSize = 65536;            
//    double gs_highMeterArray[65536];
//    double gs_lowMeterArray[65536];
//    double gs_sourceValRet[65536];       //returns the value of the source during meter read
    double highMeterAverage = 0;
    double lowMeterAverage = 0;
    double meterOffset=0;

    bool meterOverRange = false;
    bool overrange[4]; 
    char mtrErrStr[1024];
    const char* overLoadStr[4] = {"High+", "High-", "Low+", "Low-"};

    //noise calculation variables 
    double highMeterRMSNoise =0;
    double lowMeterRMSNoise =0;  
    double highMeterPKNoise =0;
    double lowMeterPKNoise =0;
    //reporting parameters
    double meterNoiseUpperLimit= 0;     //   50uV Temp TBD
    double meterNoiseLowerLimit= 0;     //   50uV Temp TBD
    const double meterNoiseTarget= 0;    //   50uV Temp TBD
    double meterOffsetUpperLimit= 0;    //   1 mV Temp TBD
    double meterOffsetLowerLimit= 0;    //   1 mV Temp TBD
    const double meterOffsetTarget= 0;   //   0 mV Temp TBD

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

    //Set the noise Limits             range          20mv,   100mV,  200mV,     11V
    //Hydra meter Specs  sheet values                 27uV ,   29uV,  31uV       157uV
    const double meterNoiseLowerLimitArray[] = {-0.000015,-0.000016,-0.000018,-0.000300};  
    const double meterNoiseUpperLimitArray[] = {0.000015,0.000016,0.000018,0.000300}; 

    const double meterOffsetLowerLimitArray[]= {-0.000194,-0.000493,-0.000690,-0.0117};
    const double meterOffsetUpperLimitArray[]= {0.000194,0.000493,0.000690,0.0117};

    //set up string array for reporting
    char* rangeStringArray[4] = {(char*)"20mV Range",(char*)"100mV Range",(char*)"200mV Range",(char*)"11V Range"};
    double rangeValueArray[4] = {0.02,0.099,0.199,10.0};
    EV_String parameterString="";

    pDlog->DefineTest( (char*)"Differential_DCMeasureNoise",  (char*)"912-1123-00F00", Test_SlotNum, Test_ChanNum, (char*)"_CHX", (char*)"_CH");
    if ( IsUserSelectedTest() )
    {

        //Init the SBA Syncbus
        //pSbaDriver->SyncBusInit(SbaSlot);  // TODO: ??????????  NOT SURE IF INIT IS NEEDED 

        StiIDriver::WaitWithSlotWrite(50, Test_SlotNum);
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();
        pDctmDriver->SetDefault(Test_SlotNum, Test_ChanNum,DCTM_STAGE_DC);

        StiIDriver::WaitWithSlotWrite(50, Test_SlotNum);
        //turn  on the low pass filter
        pDctmDriver->SetDCMsrFilter(Test_SlotNum, Test_ChanNum, DCTM_DMSR_FILTER_LOWPASS_200KHZ);
        pDlog->BreakWhenSelected("200Khz Filter On");

        for (  int i = 0;  i < sampleSize;  i++ )
        {
            gs_highMeterArray[i]=0;
            gs_lowMeterArray[i]=0;
        }   
        for ( unsigned int i = 10;  i < 20;  i++ )
            gs_lowMeterArray[i]=6;

        pDlog->DataLogTestTitle(); 

        pDlog->BreakWhenSelected( "The Inputs to the DC Meter are Grounded" );
        /********   Set up the sampling parameters     *********/
        //for meter ranges = 20mv,100mv,200mv,11V
        for (unsigned int rangeIndex = 0; rangeIndex < DCTM_DMSR_RANGE_NUM; rangeIndex++)
        {


            //set the relays
            switch ( ConnectionMode ) 
            {
                case BACKPLANE_MODE:
                case BACKPLANEHCLB_MODE:
                    pDctmDriver->ConnectDC(Test_SlotNum,Test_ChanNum,relay_gnd_meter_inputsHclb);
                    pConnections->connect_hclb_DCMeasureGndBus(Test_SlotNum,Test_ChanNum);
                    StiIDriver::WaitWithSlotWrite(200, Test_SlotNum);  // 130 ~ 200uS
                    break;
                case ONBOARD_MODE:
                default:
                    pDctmDriver->ConnectDC(Test_SlotNum,Test_ChanNum,relay_gnd_meter_inputs);
                    break;
            }


            // Only execute selected ranges
            if (IsUserSelectedRange(rangeIndex+1)==false) continue;
            //get the upper and lower limits for reporting 
            meterNoiseLowerLimit =  meterNoiseLowerLimitArray[rangeIndex];
            meterNoiseUpperLimit =  meterNoiseUpperLimitArray[rangeIndex];
            meterOffsetLowerLimit =  meterOffsetLowerLimitArray[rangeIndex];
            meterOffsetUpperLimit =  meterOffsetUpperLimitArray[rangeIndex];
            parameterString ="Noise,RMS,High,DC,Meter"; 
            parameterRangeNum=rangeIndex+1;
            pDlog->DefineParameter( "DM_NH", parameterRangeNum, meterNoiseTarget, "V", between, meterNoiseLowerLimit, meterNoiseUpperLimit,parameterString, "DiagSignalName1");

            //set DCTM measure range
            pDctmDriver->SetDCMsrRange (Test_SlotNum, Test_ChanNum, rangeValueArray[rangeIndex]);
            rangeString = "The Meter Measure Range is set to ";
            rangeString.concatSprintf( rangeStringArray[rangeIndex]);
            pDlog->BreakWhenSelected(rangeString);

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
            pDctmDriver->StartDCMsr(Test_SlotNum, Test_ChanNum, SYNCBUS_LINE_DISABLED,noofAverages,betweenDelay);//noofaverages here is no of triggers       
            StiIDriver::WaitWithSlotWrite(100, Test_SlotNum);
            pDctmDriver->GenerateDCSelfTestTriggers(Test_SlotNum,Test_ChanNum);

            pDctmDriver->ReadDCMsrCapture(Test_SlotNum, Test_ChanNum,&gs_highMeterArray[0],&gs_lowMeterArray[0],&gs_sourceValRet[0],0.1,&overrange[0]);
            for (short flag = 0 ; flag < 4 ; flag++)
                if (overrange[flag])
                {
                    sprintf( mtrErrStr,"Fail: Meter Over Range, %s,Slot %i, Chan %i, Test %s,  Parameter %s \n", overLoadStr[flag],Test_SlotNum, Test_ChanNum, Test_Name.getSafeString(), Parameter_Name.getSafeString() );
                    dlogF.printf(mtrErrStr); 
                    meterOverRange = true;
                }
            rangeString="";
            rangeString.concatSprintf( " Data Read Back (Range %d)\n High Meter Array[0] = %lfV \n Low Meter Array[0] = %lfV",rangeIndex+1,gs_highMeterArray[0],gs_lowMeterArray[0] );
            pDlog->BreakWhenSelected(rangeString);


/*
//Mike Collins 06/18/2008
//this code calculates the noise using an ftt. on the Meter 11v range the charge pump ocillation 
//in the op-amp somtimes shows up within the 200Khz bandwidth which will cause large Cpks, 
//otherwise seems to reduce the noise to well within spec
//fft noise calculation

            float floatArray[sampleSize];
            float retFloatArray[sampleSize];
            double offset;
            double FFTNoiseHighMeter=0;
            double FFTNoiseLowMeter=0;
            //set the noise test band
            int startNoiseFreq=10;//hz
            int stopNoiseFreq=200000;//hz
            int startNoiseFreqBin=int((double)startNoiseFreq/(980000.0/(double)sampleSize));
            int stopNoiseFreqBin=int(double(stopNoiseFreq)/(980000.0/double(sampleSize)));
            EVM_SineCosinePair FFTCosineSine[sampleSize];
            EVM_SineCosineMag  FFTCosineSineMag[sampleSize];

            //calculate highmeter noise
            for (unsigned int n = 0;n < sampleSize; n++)
                floatArray[n]=float(gs_highMeterArray[n]); 
            //remove DC
            offset = EVM_AveArray(floatArray,sampleSize);
            for (unsigned int n = 0;n < sampleSize; n++)
                floatArray[n]=float(gs_highMeterArray[n] - offset); 

            EVM_FFT (FFTCosineSine, floatArray, sampleSize);
            FFTNoiseHighMeter=0;
            for (unsigned int n = startNoiseFreqBin;n < stopNoiseFreqBin; n++)
                FFTNoiseHighMeter= FFTNoiseHighMeter + ((FFTCosineSine[n].Cosine/(sqrt(2.0)*double(sampleSize))) * (FFTCosineSine[n].Cosine/(sqrt(2.0)*double(sampleSize))) 
                                      + (FFTCosineSine[n].Sine/(sqrt(2.0)*double(sampleSize))) * (FFTCosineSine[n].Sine/(sqrt(2.0)*double(sampleSize))));
            FFTNoiseHighMeter= sqrt(FFTNoiseHighMeter);


            //calculate lowmeter noise
            for (unsigned int n = 0;n < sampleSize; n++)
                floatArray[n]=float(gs_lowMeterArray[n]); 
            //remove DC
            offset = EVM_AveArray(floatArray,sampleSize);
            for (unsigned int n = 0;n < sampleSize; n++)
                floatArray[n]=float(gs_lowMeterArray[n] - offset); 

            EVM_FFT (FFTCosineSine, floatArray, sampleSize);
            FFTNoiseLowMeter=0;
            for (unsigned int n = startNoiseFreqBin;n < stopNoiseFreqBin; n++)
                FFTNoiseLowMeter= FFTNoiseLowMeter + ((FFTCosineSine[n].Cosine/(sqrt(2.0)*double(sampleSize))) * (FFTCosineSine[n].Cosine/(sqrt(2.0)*double(sampleSize))) 
                                      + (FFTCosineSine[n].Sine/(sqrt(2.0)*double(sampleSize))) * (FFTCosineSine[n].Sine/(sqrt(2.0)*double(sampleSize))));
            FFTNoiseLowMeter= sqrt(FFTNoiseLowMeter);


            printf("high Meter fft Noise = %f\n",FFTNoiseHighMeter*1000000);
            printf("low Meter fft Noise = %f\n",FFTNoiseLowMeter*1000000);
//end of fft noise calc
*/
            //**********            for GNU plot     ************************
            if (EnableNoisePlots == true)
            {
                sampleFreq = 980000;
                numOfPlots =8;
                sprintf(plotTitle, "Meter Noise. Board S/N : %d. %s. Sampling Rate:%dHz. # of Samples:%d", DctmBoardSerialNumber,rangeStringArray[rangeIndex],sampleFreq,sampleSize);
                plotNames[0]=(char*) "Ch 1 Hi Meter"; 
                plotNames[1]= (char*)"Ch 1 Lo Meter"; 
                plotNames[2]= (char*)"Ch 2 Hi Meter"; 
                plotNames[3]= (char*)"Ch 2 Lo Meter";
                plotNames[4]= (char*)"Ch 3 Hi Meter"; 
                plotNames[5]= (char*)"Ch 3 Lo Meter";
                plotNames[6]= (char*)"Ch 4 Hi Meter"; 
                plotNames[7]= (char*)"Ch 4 Lo Meter";    

                for ( int n = 0;  n < sampleSize ;  n++ )
                {
                    gs_dataArray[n][0][rangeIndex][Test_ChanNum-1] =gs_highMeterArray[n];
                    gs_dataArray[n][1][rangeIndex][Test_ChanNum-1] =gs_lowMeterArray[n]; 
                }
                //20 mV Range
                if ((UserSelected_ChannelNums == 0) && (Test_ChanNum ==4) && (rangeIndex == 0))
                {
                    for (  int n = 0;  n < sampleSize ;  n++ ) 
                        for ( int m = 0;  m < 4 ;  m++ )
                        {
                            gs_plotArray[n][m*2] = gs_dataArray[n][0][0][m];
                            gs_plotArray[n][m*2+1] = gs_dataArray[n][1][0][m];
                        }
                    sprintf(plotTitle, "Meter Noise. Board S/N : %d. %s. Sampling Rate:%dHz. # of Samples:%d", DctmBoardSerialNumber,rangeStringArray[rangeIndex],sampleFreq,sampleSize);
                    pPlot->PlotFFTData(true,true,fileName,plotTitle,plotNames,gs_plotArray,numOfPlots,sampleSize,sampleFreq);
                } 
                //100 mV Range
                if ((UserSelected_ChannelNums == 0) && (Test_ChanNum ==4) && (rangeIndex == 1))
                {
                    for (  int n = 0;  n < sampleSize ;  n++ )
                        for (  int m = 0;  m < 4 ;  m++ )
                        {
                            gs_plotArray[n][m*2] = gs_dataArray[n][0][1][m];
                            gs_plotArray[n][m*2+1] = gs_dataArray[n][1][1][m];
                        }
                    sprintf(plotTitle, "Meter Noise. Board S/N : %d. %s. Sampling Rate:%dHz. # of Samples:%d", DctmBoardSerialNumber,rangeStringArray[rangeIndex],sampleFreq,sampleSize);
                    pPlot->PlotFFTData(true,true,fileName,plotTitle,plotNames,gs_plotArray,numOfPlots,sampleSize,sampleFreq);
                }
                //200 mV Range
                if ((UserSelected_ChannelNums == 0) && (Test_ChanNum ==4) && (rangeIndex == 2))
                {
                    for (  int n = 0;  n < sampleSize ;  n++ )
                        for (  int m = 0;  m < 4 ;  m++ )
                        {
                            gs_plotArray[n][m*2] = gs_dataArray[n][0][2][m];
                            gs_plotArray[n][m*2+1] = gs_dataArray[n][1][2][m];
                        }
                    sprintf(plotTitle, "Meter Noise. Board S/N : %d. %s. Sampling Rate:%dHz. # of Samples:%d", DctmBoardSerialNumber,rangeStringArray[rangeIndex],sampleFreq,sampleSize);
                    pPlot->PlotFFTData(true,true,fileName,plotTitle,plotNames,gs_plotArray,numOfPlots,sampleSize,sampleFreq);
                }
                //11V Range
                if ((UserSelected_ChannelNums == 0) && (Test_ChanNum ==4) && (rangeIndex == 3))
                {
                    for (  int n = 0;  n < sampleSize ;  n++ )
                        for (  int m = 0;  m < 4 ;  m++ )
                        {
                            gs_plotArray[n][m*2] = gs_dataArray[n][0][3][m];
                            gs_plotArray[n][m*2+1] = gs_dataArray[n][1][3][m];
                        }
                    sprintf(plotTitle, "Meter Noise. Board S/N : %d. %s. Sampling Rate:%dHz. # of Samples:%d", DctmBoardSerialNumber,rangeStringArray[rangeIndex],sampleFreq,sampleSize);
                    pPlot->PlotFFTData(true,true,fileName,plotTitle,plotNames,gs_plotArray,numOfPlots,sampleSize,sampleFreq);
                }

            }//end if plot mode

            //get the peak to peak noise
            highMeterPKNoise = ArrayPeak_to_Peak(&gs_highMeterArray[0],sampleSize);
            lowMeterPKNoise = ArrayPeak_to_Peak(&gs_lowMeterArray[0],sampleSize);
            rangeString="";
            rangeString.concatSprintf( " Peak Noise (Range %d)\n High Meter Peak Noise = %lfV \n Low Meter Peak Noise = %lfV",rangeIndex+1,highMeterPKNoise,lowMeterPKNoise );
            pDlog->BreakWhenSelected(rangeString);

            //remove the DC from array and return average and ac arrays
            highMeterAverage=ArrayRemoveDC(&gs_highMeterArray[0],sampleSize);
            lowMeterAverage=ArrayRemoveDC(&gs_lowMeterArray[0],sampleSize);
            rangeString="";
            rangeString.concatSprintf( " Average (Range %d)\n High Meter Average = %lfV \n Low Meter Average = %lfV",rangeIndex+1,highMeterAverage,lowMeterAverage );
            pDlog->BreakWhenSelected(rangeString);

            //get the rms noise
            highMeterRMSNoise=ArrayRMS(&gs_highMeterArray[0],sampleSize);
            lowMeterRMSNoise=ArrayRMS(&gs_lowMeterArray[0],sampleSize);
            rangeString="";
            rangeString.concatSprintf( " RMS Noise (Range %d)\n High Meter RMS Noise = %lfV \n High Meter RMS Noise = %lfV",rangeIndex+1,highMeterRMSNoise,lowMeterRMSNoise );
            pDlog->BreakWhenSelected(rangeString);


            // High Meter Noise -------------------1----------------------
            // Dlog the data
            dlgBool = pDlog->DataLogParameterAndBreakOnFail( highMeterRMSNoise, EngNotFormat, 6, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            rtnBool &= dlgBool;

            // Low Metre Noise -------------------2----------------------
            //Prepare the Name
            parameterString = "Noise,RMS,Low,DC,Meter"; 
            pDlog->DefineParameter( "DM_NL", parameterRangeNum, meterNoiseTarget, "V", between, meterNoiseLowerLimit, meterNoiseUpperLimit,parameterString, "DiagSignalName1");
            // Dlog Parameter
            dlgBool = pDlog->DataLogParameterAndBreakOnFail( lowMeterRMSNoise, EngNotFormat, 6, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            rtnBool &= dlgBool;

            // Low Metre Noise -------------------3----------------------
            //Prepare the Name
            parameterString = "Offset,High,DC,Meter"; 
            pDlog->DefineParameter( "DM_OH", parameterRangeNum, meterOffsetTarget, "V", between, meterOffsetLowerLimit, meterOffsetUpperLimit,parameterString, "DiagSignalName1");
            // Dlog Parameter
            dlgBool = pDlog->DataLogParameterAndBreakOnFail( highMeterAverage, EngNotFormat, 6, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat

            rtnBool &= dlgBool;


            // Low Meter Offset -------------------4----------------------
            //Prepare the Name
            parameterString = "Offset,Low,DC,Meter"; 
            pDlog->DefineParameter( "DM_OL", parameterRangeNum, meterOffsetTarget, "V", between, meterOffsetLowerLimit, meterOffsetUpperLimit,parameterString, "DiagSignalName1");
            // Dlog Parameter
            dlgBool = pDlog->DataLogParameterAndBreakOnFail( lowMeterAverage, EngNotFormat, 6, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat

            rtnBool &= dlgBool;

            //from meter spec sheet
            meterOffset = highMeterAverage+lowMeterAverage;
            // Low Meter Offset -------------------5----------------------
            //Prepare the Name
            parameterString = "Offset,DC,Meter"; 
            pDlog->DefineParameter( "DM_O", parameterRangeNum, meterOffsetTarget, "V", between, meterOffsetLowerLimit*2.0, meterOffsetUpperLimit*2.0,parameterString, "DiagSignalName1");
            // Dlog Parameter
            dlgBool = pDlog->DataLogParameterAndBreakOnFail( meterOffset, EngNotFormat, 6, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat

            rtnBool &= dlgBool;



            /****************************************************************************/
            /*****************          Low frequency noise      ************************/
            /****************************************************************************/
            if (EnableLowFrequencyNoiseTest == true)
            {
                //set the sampling parameters 
                beforeDelay =10;    
                average =48990;      
                noofAverages=256;     
                betweenDelay = (average+beforeDelay)*1.04;
                sampleSize=noofAverages;
                beforeDelay = beforeDelay * 1e-6;  
                betweenDelay = betweenDelay * 1e-6;

                pDctmDriver->SetDCMsrCapture (Test_SlotNum, Test_ChanNum, noofAverages, DCTM_DMSR_CAPTURE_MODE_AVERAGE,average,beforeDelay);    
                pDctmDriver->StartDCMsr(Test_SlotNum, Test_ChanNum, SYNCBUS_LINE_DISABLED,noofAverages,betweenDelay);//noofaverages here is no of triggers       
                StiIDriver::WaitWithSlotWrite(100, Test_SlotNum);
                pDctmDriver->GenerateDCSelfTestTriggers(Test_SlotNum,Test_ChanNum);

                pDctmDriver->ReadDCMsrCapture(Test_SlotNum, Test_ChanNum,&gs_highMeterArray[0],&gs_lowMeterArray[0],&gs_sourceValRet[0],15,&overrange[0]);
                for (short flag = 0 ; flag < 4 ; flag++)
                    if (overrange[flag])
                    {
                        sprintf( mtrErrStr,"Fail: Meter Over Range, %s,Slot %i, Chan %i, Test %s,  Parameter %s \n", overLoadStr[flag],Test_SlotNum, Test_ChanNum, Test_Name.getSafeString(), Parameter_Name.getSafeString() );
                        dlogF.printf(mtrErrStr);                          
                        meterOverRange = true;
                    }

                rangeString="";
                rangeString.concatSprintf( " Data Read Back (Range %d)\n High Meter Array[0] = %lfV \n Low Meter Array[0] = %lfV",rangeIndex+1,gs_highMeterArray[0],gs_lowMeterArray[0] );
                pDlog->BreakWhenSelected(rangeString);
                //**********            for GNU plot     ************************
                if (EnableNoisePlots == true)
                {
                    sampleFreq = 20;  
                    numOfPlots =8;
                    pDctmDriver -> ReadEEPromHeader(Test_SlotNum, eeprom);
                    eeprom.GetSerialNumber();
                    sprintf(plotTitle, "Meter Noise.Board S/N : %d. %s. Sampling Rate:%dHz. # of Samples:%d", DctmBoardSerialNumber,rangeStringArray[rangeIndex],sampleFreq,sampleSize);

                    plotNames[0]= (char*)"Ch 1 Hi Meter"; 
                    plotNames[1]= (char*)"Ch 1 Lo Meter"; 
                    plotNames[2]= (char*)"Ch 2 Hi Meter"; 
                    plotNames[3]= (char*)"Ch 2 Lo Meter";
                    plotNames[4]= (char*)"Ch 3 Hi Meter"; 
                    plotNames[5]= (char*)"Ch 3 Lo Meter";
                    plotNames[6]= (char*)"Ch 4 Hi Meter"; 
                    plotNames[7]= (char*)"Ch 4 Lo Meter";    

                    for (  int n = 0;  n < sampleSize ;  n++ )
                    {
                        gs_dataArrayLowFreq[n][0][rangeIndex][Test_ChanNum-1] =gs_highMeterArray[n];
                        gs_dataArrayLowFreq[n][1][rangeIndex][Test_ChanNum-1] =gs_lowMeterArray[n]; 
                    }

                    //20 mV Range
                    if ((UserSelected_ChannelNums == 0) && (Test_ChanNum ==4) && (rangeIndex == 0))
                    {
                        for (  int n = 0;  n < sampleSize ;  n++ )
                            for (  int m = 0;  m < 4 ;  m++ )
                            {
                                gs_plotArray[n][m*2] = gs_dataArrayLowFreq[n][0][0][m];
                                gs_plotArray[n][m*2+1] = gs_dataArrayLowFreq[n][1][0][m];
                            }
                        sprintf(plotTitle, "Meter Noise. Board S/N : %d. %s. Sampling Rate:%dHz. # of Samples:%d", DctmBoardSerialNumber,rangeStringArray[rangeIndex],sampleFreq,sampleSize);
                        pPlot->PlotFFTData(true,true,fileName,plotTitle,plotNames,gs_plotArray,numOfPlots,sampleSize,sampleFreq);
                    }
                    //100 mV Range
                    if ((UserSelected_ChannelNums == 0) && (Test_ChanNum ==4) && (rangeIndex == 1))
                    {
                        for (  int n = 0;  n < sampleSize ;  n++ )
                            for (  int m = 0;  m < 4 ;  m++ )
                            {
                                gs_plotArray[n][m*2] = gs_dataArrayLowFreq[n][0][1][m];
                                gs_plotArray[n][m*2+1] = gs_dataArrayLowFreq[n][1][1][m];
                            }
                        sprintf(plotTitle, "Meter Noise. Board S/N : %d. %s. Sampling Rate:%dHz. # of Samples:%d", DctmBoardSerialNumber,rangeStringArray[rangeIndex],sampleFreq,sampleSize);
                        pPlot->PlotFFTData(true,true,fileName,plotTitle,plotNames,gs_plotArray,numOfPlots,sampleSize,sampleFreq);
                    }
                    //200 mV Range
                    if ((UserSelected_ChannelNums == 0) && (Test_ChanNum ==4) && (rangeIndex == 2))
                    {
                        for (  int n = 0;  n < sampleSize ;  n++ )
                            for (  int m = 0;  m < 4 ;  m++ )
                            {
                                gs_plotArray[n][m*2] = gs_dataArrayLowFreq[n][0][2][m];
                                gs_plotArray[n][m*2+1] = gs_dataArrayLowFreq[n][1][2][m];
                            }
                        sprintf(plotTitle, "Meter Noise. Board S/N : %d. %s. Sampling Rate:%dHz. # of Samples:%d", DctmBoardSerialNumber,rangeStringArray[rangeIndex],sampleFreq,sampleSize);
                        pPlot->PlotFFTData(true,true,fileName,plotTitle,plotNames,gs_plotArray,numOfPlots,sampleSize,sampleFreq);
                    }
                    //11V Range
                    if ((UserSelected_ChannelNums == 0) && (Test_ChanNum ==4) && (rangeIndex == 3))
                    {
                        for (  int n = 0;  n < sampleSize ;  n++ )
                            for (  int m = 0;  m < 4 ;  m++ )
                            {
                                gs_plotArray[n][m*2] = gs_dataArrayLowFreq[n][0][3][m];
                                gs_plotArray[n][m*2+1] = gs_dataArrayLowFreq[n][1][3][m];
                            }
                        sprintf(plotTitle, "Meter Noise. Board S/N : %d. %s. Sampling Rate:%dHz. # of Samples:%d", DctmBoardSerialNumber,rangeStringArray[rangeIndex],sampleFreq,sampleSize);
                        pPlot->PlotFFTData(true,true,fileName,plotTitle,plotNames,gs_plotArray,numOfPlots,sampleSize,sampleFreq);
                    }
                }//end of enabled plot


                //get the peak to peak noise
                highMeterPKNoise = ArrayPeak_to_Peak(&gs_highMeterArray[0],sampleSize);
                lowMeterPKNoise = ArrayPeak_to_Peak(&gs_lowMeterArray[0],sampleSize);
                rangeString="";
                rangeString.concatSprintf( " Peak Noise (Range %d)\n High Meter Peak Noise = %lfV \n Low Meter Peak Noise = %lfV",rangeIndex+1,highMeterPKNoise,lowMeterPKNoise );
                pDlog->BreakWhenSelected(rangeString);

                //remove the DC from array and return average and ac arrays
                highMeterAverage=ArrayRemoveDC(&gs_highMeterArray[0],sampleSize);
                lowMeterAverage=ArrayRemoveDC(&gs_lowMeterArray[0],sampleSize);
                rangeString="";
                rangeString.concatSprintf( " Average (Range %d)\n High Meter Average = %lfV \n Low Meter Average = %lfV",rangeIndex+1,highMeterAverage,lowMeterAverage );
                pDlog->BreakWhenSelected(rangeString);

                //get the rms noise
                highMeterRMSNoise=ArrayRMS(&gs_highMeterArray[0],sampleSize);
                lowMeterRMSNoise=ArrayRMS(&gs_lowMeterArray[0],sampleSize);
                rangeString="";
                rangeString.concatSprintf( " RMS Noise (Range %d)\n High Meter RMS Noise = %lfV \n High Meter RMS Noise = %lfV",rangeIndex+1,highMeterRMSNoise,lowMeterRMSNoise );
                pDlog->BreakWhenSelected(rangeString);


                if (rangeIndex < 3)
                {
                    meterNoiseLowerLimit = -0.000015;
                    meterNoiseUpperLimit = 0.000015;
                }
                else
                {
                    meterNoiseLowerLimit = -0.000090;
                    meterNoiseUpperLimit = 0.000090;
                }


                // High Meter Low Frequency Noise -------------------6----------------------
                //Prepare the Name
                parameterString = "Noise,RMS,Low Freq,High,DC,Meter"; 
                pDlog->DefineParameter( "DMNHFL", parameterRangeNum, meterNoiseTarget, "V", between, meterNoiseLowerLimit, meterNoiseUpperLimit,parameterString, "DiagSignalName1");
                // Dlog the data
                dlgBool = pDlog->DataLogParameterAndBreakOnFail( highMeterRMSNoise, EngNotFormat, 6, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat

                rtnBool &= dlgBool;


                // Low Metre Low Frequency Noise -------------------7----------------------
                //Prepare the Name
                parameterString = "Noise,RMS,Low Freq,Low,DC,Meter"; 
                pDlog->DefineParameter( "DMNLFL", parameterRangeNum, meterNoiseTarget, "V", between, meterNoiseLowerLimit, meterNoiseUpperLimit,parameterString, "DiagSignalName1");
                // Dlog Parameter
                dlgBool = pDlog->DataLogParameterAndBreakOnFail( lowMeterRMSNoise, EngNotFormat, 6, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat

                rtnBool &= dlgBool;



                // High Meter Low Frequency Peak to Peak Noise -------------------8----------------------
                //Prepare the Name
                parameterString = "Noise,RMS,Low Freq Pk-PK,High,DC,Meter"; 
                pDlog->DefineParameter( "DMNHPL", parameterRangeNum, meterNoiseTarget, "V", between, meterNoiseLowerLimit, meterNoiseUpperLimit,parameterString, "DiagSignalName1");
                // Dlog the data
                dlgBool = pDlog->DataLogParameterAndBreakOnFail( highMeterPKNoise, EngNotFormat, 6, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat

                rtnBool &= dlgBool;


                // Low Metre Low Frequency Peak to Peak Noise -------------------9----------------------
                //Prepare the Name
                parameterString = "Noise,RMS,Low Freq Pk-PK,Low,DC,Meter"; 
                pDlog->DefineParameter( "DMNLPL", parameterRangeNum, meterNoiseTarget, "V", between, meterNoiseLowerLimit, meterNoiseUpperLimit,parameterString, "DiagSignalName1");
                // Dlog Parameter
                dlgBool = pDlog->DataLogParameterAndBreakOnFail( lowMeterPKNoise, EngNotFormat, 6, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat

                rtnBool &= dlgBool;




            } //End of low frequency test
            // Check each time through the loop to determine if the user has pressed Reset
            if ( HasUserRequestedReset()==true ) break;
            pDctmDriver->SetDefault(Test_SlotNum, Test_ChanNum,DCTM_STAGE_DC);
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
        pDctmDriver->SetDefault(Test_SlotNum, Test_ChanNum,DCTM_STAGE_DC);
    } // end if( IsUserSelectedTest() )

    return( rtnBool );
} // dctm_ck::Differential_DCMeasureNoise() */


//------------------------------------------------------------------------------
// Method: 			Differential_DCMeasureRanges
// Description:		Check the Gains in each range
// Preconditions:	Boardinit
// Inputs:          None
// Return:          Pass/Fail
// Notes: This test is limited by the OVI.In the 20mv range the meter is tested 
// with OVI voltage = 10mV to allow for a 10mV offset in the OVI voltage.
// The offeset at each range is calculated at OVI = 0V and subtracted from reading
//------------------------------------------------------------------------------
bool dctm_ck::Differential_DCMeasureRanges()
{
  
    DiagCriteriaFlt dlogF;
//   DiagCriteriaFlt dlogI;
    bool rtnBool = true;                 // AND the dlogBool result with this for each parameter
    bool dlgBool = false;                // true=pass from dlogF or dlogI between function
//    bool passBool = false;               // pass/fail test result
//    int parameterRangeNum = 1;
//    int parameterRangeMax = 4;
    EV_String rangeString = "";

    //Set the relay variables
    //for use with OVI voltage source
    unsigned long long meterRelaysOnBoard =  
    DCTM_CONN_RELAY_DMHD_DMLD   |
    DCTM_CONN_RELAY_DMHP_DMLP   |
    DCTM_CONN_RELAY_DMLP_GND    |
    DCTM_CONN_RELAY_HPMH_DMHD   |
    DCTM_CONN_RELAY_BRD_CAL_HPMH |
    DCTM_CONN_RELAY_BRD_CAL_HPML |
    DCTM_CONN_RELAY_BRD_AB_HPMH ;
    ///| DCTM_CONN_RELAY_BRD_AB1_AB12;
    if(!g_sysPhx)
      meterRelaysOnBoard |= DCTM_CONN_RELAY_BRD_AB1_AB12;

    unsigned long long meterRelaysHclb =  
    DCTM_CONN_RELAY_DMHD_DMLD   |
    DCTM_CONN_RELAY_DMHP_DMLP   |
    DCTM_CONN_RELAY_DMLP_GND    |
    DCTM_CONN_RELAY_BMH_DMHD;
    unsigned long long meterRelays;
    
    double lowMeterRngSelect =1;
    double highMeterRngSelect =1;
    //read meter paraneters
    int sampleSize = 10;            //TODO num of samples. the loop time is not really affected by this.
    double sampleWait;          //amout of time to wait for sampling to end (S)
//    double gs_highMeterArray[100000];
//    double gs_lowMeterArray[100000];
//    double gs_sourceValRet[100000];              //returns the value of the source during meter read

    double highMeterNegAverage;
    double highMeterPosAverage;
    double lowMeterNegAverage;
    double lowMeterPosAverage;


    double highMeterRangeGain  = 0;
    double lowMeterRangeGain  = 0;
    //OVI parameters
//    const int pmuInitSettleTime = 30;           //OVI Init settle time 30mS
    const int pmuSettleTime = 20;               //OVI Voltage out settle time 30mS?
    double forceV=0;                            //OVI voltagebeforeDelay = 0; 

    bool meterOverRange = false;
    bool overrange[4]; 
    char mtrErrStr[1024];
    const char* overLoadStr[4] = {"High+", "High-", "Low+", "Low-"};

    EV_String parameterString="";

    const double rangeValueArray[] = {0.02,0.10,0.20,11.0};
    EV_String rangeStringArray[] = {"20mV Range","100mV Range","200mV Range","11V Range"};
    const double testArrayValues[] = {0.005,0.090,0.180,10.0};

//Test_ChanNum = Test_ChanNum-1;


    pDlog->DefineTest(  (char*)"Differential_DCMeasureRanges",  (char*)"912-1123-00F00", Test_SlotNum, Test_ChanNum, (char*)"_CHX", (char*)"_CH");
    if ( IsUserSelectedTest() )
    {
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();

        pDctmDriver->SetDefault(Test_SlotNum, Test_ChanNum,DCTM_STAGE_DC);
        //initalise arrays
        for (  int i = 0;  i < sampleSize;  i++ )
        {
            gs_highMeterArray[i]=30.0;
            gs_lowMeterArray[i]=0.0;  
        }
        pDlog->DataLogTestTitle();


        /*********        Set up the OVI          *******/    
        //pOviDriver->BoardInit(OviSlot);
g_pmu->init(Test_SlotNum); 
int pmu_chan = g_pmu->get_pmu_info()->first_channel_num;

		pDctmDriver->WaitWithSlotWrite(1000 * pmuSettleTime, Test_SlotNum);
        //set the analog bus connection To SSBA
        switch ( ConnectionMode )
        {
            case BACKPLANE_MODE:
            case BACKPLANEHCLB_MODE:
               meterRelays = meterRelaysHclb;
               break;
            case ONBOARD_MODE:
            default:
               meterRelays = meterRelaysOnBoard;
               break;
        }
        
        if(g_sysPhx){
          g_pmu->close_relay_cal_bus(Test_SlotNum, pmu_chan);
          SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_BLF_N", false); //open K27
          SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_GND_N", true); //close K8
        }
        else{
          //pOviDriver->ConnectAnalog(OviSlot, oviChannel, OVI_LOCAL);
          g_pmu->connect_force(Test_SlotNum, pmu_chan);  // LOCAL 
        }
        
        if ( ConnectionMode == ONBOARD_MODE )
        {
            if(g_sysPhx){
              PhxXAdapterUtils::controlXAdapterAbusRelays(Test_SlotNum, false, false, false, false);
              PhxXAdapterUtils::controlXAdapterCalRelays(Test_SlotNum, true);
            }
            else{
              g_pmu->close_relay_analog_bus_hi( Test_SlotNum, pmu_chan, 1);
              PhxXAdapterUtils::controlXAdapterAbusRelays(Test_SlotNum, true,true, true, true);
              // cout << "DEBUG>>>>>>>ConnectionMode=" <<  ConnectionMode << endl; 
            }
           
        }
        
        //pOviDriver->ConnectLocalGroundSense (OviSlot, VI_RELAY_CLOSE); 
g_pmu->close_local_ground_sense( Test_SlotNum);

        pDlog->BreakWhenSelected( "OVI Connected to Analog Bus" );

        pDctmDriver->SetDCMsrRange (Test_SlotNum, Test_ChanNum, 11.0);
        forceV = 0.0;
        //pOviDriver->SetVoltage(OviSlot, oviChannel, forceV, 0.005, -0.005);

g_pmu->force( Test_SlotNum, pmu_chan, forceV, 16.0, 0.005, 0.005, DcvPmu::ForceVoltage);

        //enable OVI Vout
        //pOviDriver->GateOn(OviSlot, oviChannel);
g_pmu->gate_on( Test_SlotNum, pmu_chan);
		pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

        pDlog->BreakWhenSelected("OVI Voltage = 0V");  
              
        //set the relay    
        pDctmDriver->ConnectDC(Test_SlotNum,Test_ChanNum,meterRelays);
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->connect_hclb_DCLoadBus(Test_SlotNum, Test_ChanNum);
        pDlog->BreakWhenSelected( "Pos Meter Inputs Connected to OVI Channel 1" );
		pDctmDriver->WaitWithSlotWrite(1000 * pmuSettleTime, Test_SlotNum);

        /********   Set up the meter     *********/
        //set the DCTM meter capture mode
        //for meter ranges = 20mv,100mv,200mv,11V
        for (unsigned int rangeIndex = 0; rangeIndex < DCTM_DMSR_RANGE_NUM; rangeIndex++)
        {
            // Only execute selected ranges
            if(IsUserSelectedRange(rangeIndex+1)==false) continue;
            //get the upper and lower limits for reporting 
            pDlog->DefineParameter( "Test Range", rangeIndex+1, 1.0, "", between,0.90, 1.10,"Gain,Range Test,DC,Mtr,High", "TBD");
            //set DCTM measure range
 
           pDctmDriver->SetDCMsrRange (Test_SlotNum, Test_ChanNum, rangeValueArray[rangeIndex]);

            rangeString = "The Meter Measure Range is set to ";
            rangeString.concatSprintf( rangeStringArray[rangeIndex],"\n TPDM1002,TPDM1011 = TBD");
            pDlog->BreakWhenSelected(rangeString);

            /****************************************************************************************************/
            /**** This checks that the correct range was selected and that the over range flags are working. ****/
            /****************************************************************************************************/
            switch (rangeIndex)
            {
                case 0:forceV =0.040; break;
                case 1:forceV =0.150; break;
                case 2:forceV =-0.300; break;
                case 3:forceV =14.0; break;
                default: forceV = 0.040; break;
            }

            if(g_sysPhx){
              g_pmu->close_relay_cal_bus(Test_SlotNum, pmu_chan);
              SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_BLF_N", false); //open K27
              SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_GND_N", true); //close K8
              
              PhxXAdapterUtils::controlXAdapterAbusRelays(Test_SlotNum, false, false, false, false);
              PhxXAdapterUtils::controlXAdapterCalRelays(Test_SlotNum, true);
            }
            else{
              g_pmu->close_relay_analog_bus_hi( Test_SlotNum, pmu_chan, 1);
              PhxXAdapterUtils::controlXAdapterAbusRelays(Test_SlotNum, true,true, true, true); 
            }


            //pOviDriver->SetVoltage(OviSlot, oviChannel,forceV, 0.005, -0.005);
g_pmu->gate_off( Test_SlotNum, pmu_chan);
g_pmu->force( Test_SlotNum, pmu_chan, forceV, 16.0, 0.005, 0.005, DcvPmu::ForceVoltage);
g_pmu->gate_on( Test_SlotNum, pmu_chan);

			pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
            rangeString="";
            rangeString.concatSprintf("OVI Voltage = %fV",forceV);
            pDlog->BreakWhenSelected( rangeString );


            double beforeDelay = 0; 
            double betweenDelay = 75;
            unsigned int average =64;
            sampleWait = 2e-6*(int)(betweenDelay*sampleSize);
            beforeDelay = beforeDelay * 1e-6;
            betweenDelay = betweenDelay * 1e-6;

            //meter over range test
            // Use selftest triggers to get data;
            pDctmDriver->SetDCMsrCapture (Test_SlotNum, Test_ChanNum, sampleSize, DCTM_DMSR_CAPTURE_MODE_AVERAGE,average,beforeDelay);
            pDctmDriver->StartDCMsr(Test_SlotNum, Test_ChanNum, SYNCBUS_LINE_DISABLED,sampleSize,betweenDelay);
            pDctmDriver->WaitWithSlotWrite(100, Test_SlotNum);
            pDctmDriver->GenerateDCSelfTestTriggers(Test_SlotNum,Test_ChanNum);
            pDctmDriver->ReadDCMsrCapture(Test_SlotNum, Test_ChanNum,&gs_highMeterArray[0],&gs_lowMeterArray[0],&gs_sourceValRet[0],sampleWait,&overrange[0]);
            lowMeterRngSelect =0;
            highMeterRngSelect =0;

            for (short flag = 0 ; flag < 4 ; flag++)
                if (overrange[flag])
                {
                	if(flag>1)
                    lowMeterRngSelect =1;
                	else
                    highMeterRngSelect =1;
                }

            highMeterNegAverage = ArrayAverage(&gs_highMeterArray[0],sampleSize); 
            lowMeterNegAverage = ArrayAverage(&gs_lowMeterArray[0],sampleSize); 
            rangeString="";
            rangeString.concatSprintf( " Meters Overloaded \n OVI Set to %lfV\n High Meter Neg Value = %lfV \n Low Meter Neg Value = %lfV",forceV,highMeterNegAverage,lowMeterNegAverage );
            pDlog->BreakWhenSelected( rangeString );

            forceV = testArrayValues[rangeIndex];   //const double testArrayValues[] = {0.005,0.090,0.180,10.0};
            /********         Get negetive values            *********/
            //Set the OVI voltage to -90% of range
            //pOviDriver->SetVoltage(OviSlot, oviChannel, -forceV, 0.005, -0.005);
g_pmu->gate_off( Test_SlotNum, pmu_chan);
g_pmu->force( Test_SlotNum, pmu_chan, -forceV, (forceV == 10)?-forceV:forceV, 0.005, 0.005, DcvPmu::ForceVoltage);
g_pmu->gate_on( Test_SlotNum, pmu_chan);

			pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
            rangeString="";
            rangeString.concatSprintf("OVI Voltage = %fV",-forceV);
            pDlog->BreakWhenSelected( rangeString );

            //set the sampling parameters
            beforeDelay = 0; 
            average =64;
            betweenDelay = (beforeDelay+average)*1.04;
            sampleWait = 2e-6*(int)(betweenDelay*sampleSize*1.04);
            beforeDelay = beforeDelay * 1e-6;
            betweenDelay = betweenDelay * 1e-6;
            pDctmDriver->SetDCMsrCapture (Test_SlotNum, Test_ChanNum, sampleSize, DCTM_DMSR_CAPTURE_MODE_AVERAGE,average,beforeDelay);
            pDctmDriver->StartDCMsr(Test_SlotNum, Test_ChanNum, SYNCBUS_LINE_DISABLED,sampleSize,betweenDelay);

            pDctmDriver->GenerateDCSelfTestTriggers(Test_SlotNum,Test_ChanNum);

            pDctmDriver->ReadDCMsrCapture(Test_SlotNum, Test_ChanNum,&gs_highMeterArray[0],&gs_lowMeterArray[0],&gs_sourceValRet[0],sampleWait,&overrange[0]);
            for (short flag = 0 ; flag < 4 ; flag++)
                if (overrange[flag])
                {
                    sprintf( mtrErrStr,"Fail: test Meter Over Range, %s,Slot %i, Chan %i, Test %s,  Parameter %s \n", overLoadStr[flag],Test_SlotNum, Test_ChanNum, Test_Name.getSafeString(), Parameter_Name.getSafeString() );
                    dlogF.printf(mtrErrStr);
                    rtnBool=true;    
                    meterOverRange = true;
                }

            rangeString="";
            rangeString.concatSprintf( " Data Read Back (Offset)\n OVI Set to %lfV\n High Meter Array[0] = %lfV \n Low Meter Array[0] = %lfV",-forceV,gs_highMeterArray[0],gs_lowMeterArray[0] );

            /********           Process Data   *********/
            // Get the Average 
            highMeterNegAverage = ArrayAverage(&gs_highMeterArray[0],sampleSize); 
            lowMeterNegAverage = ArrayAverage(&gs_lowMeterArray[0],sampleSize); 
            rangeString="";
            rangeString.concatSprintf( " Offsets \n OVI Set to %lfV\n High Meter Neg Value = %lfV \n Low Meter Neg Value = %lfV",forceV,highMeterNegAverage,lowMeterNegAverage );
            pDlog->BreakWhenSelected( rangeString );

            //Set the OVI voltage
            //pOviDriver->SetVoltage(OviSlot, oviChannel, forceV, 0.005, -0.005);
g_pmu->gate_off( Test_SlotNum, pmu_chan);
g_pmu->force( Test_SlotNum, pmu_chan, forceV, 16.0, 0.005, 0.005, DcvPmu::ForceVoltage);
g_pmu->gate_on( Test_SlotNum, pmu_chan);

			pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
            rangeString="";
            rangeString.concatSprintf("OVI Voltage = %fV", forceV);
            pDlog->BreakWhenSelected( rangeString );

            // Pulse appropriate CPU Trigger Register Bit
            pDctmDriver->SetDCMsrCapture (Test_SlotNum, Test_ChanNum, sampleSize,DCTM_DMSR_CAPTURE_MODE_AVERAGE, average,beforeDelay); //need to set average to 2, 1 not working. Delay = 0
            pDctmDriver->StartDCMsr(Test_SlotNum, Test_ChanNum, SYNCBUS_LINE_DISABLED,sampleSize,betweenDelay);//     SYNCBUS_LINE_DISABLED,sampleSize      ,0.000002
            pDctmDriver->GenerateDCSelfTestTriggers(Test_SlotNum,Test_ChanNum);

            pDctmDriver->ReadDCMsrCapture(Test_SlotNum, Test_ChanNum,&gs_highMeterArray[0],&gs_lowMeterArray[0],&gs_sourceValRet[0],sampleWait,&overrange[0]);
            for (short flag = 0 ; flag < 4 ; flag++)
                if (overrange[flag])
                {  
                   sprintf( mtrErrStr,"Fail: Meter Over Range, %s,Slot %i, Chan %i, Test %s,  Parameter %s \n", overLoadStr[flag],Test_SlotNum, Test_ChanNum, Test_Name.getSafeString(), Parameter_Name.getSafeString() );
                   dlogF.printf(mtrErrStr);
                   rtnBool=true;    
                   meterOverRange = true;
                }

            rangeString="";
            rangeString.concatSprintf( " Data Read Back (Range)\n OVI Set to %lfV\n High Meter Array[0] = %lfV \n Low Meter Array[0] = %lfV",forceV,gs_highMeterArray[0],gs_lowMeterArray[0] );
            pDlog->BreakWhenSelected( rangeString );

            /********           Process Data   *********/
            // Get the Average 
            highMeterPosAverage = ArrayAverage(&gs_highMeterArray[0],sampleSize); 
            lowMeterPosAverage = ArrayAverage(&gs_lowMeterArray[0],sampleSize);

            //Calculate the range gains. Subtract the offset.
            highMeterRangeGain  = (highMeterPosAverage-highMeterNegAverage)/(2*forceV);
            lowMeterRangeGain  = (lowMeterPosAverage-lowMeterNegAverage)/(2*forceV);
            rangeString="";
            rangeString.concatSprintf("Gains(Range %d)\n High Meter Gain = %f \n Low Meter Gain = %f",rangeIndex, highMeterRangeGain,lowMeterRangeGain);
            pDlog->BreakWhenSelected( rangeString );

            // High Meter Range Gain -------------------1----------------------
            // Dlog the data
            pDlog->DefineParameter( "DM_GH", rangeIndex+1, 1.0, "", between,0.90, 1.10,"Gain,Range Test,DC,Mtr,High", "TBD");
            dlgBool = pDlog->DataLogParameterAndBreakOnFail( highMeterRangeGain, EngNotFormat, 4, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            rtnBool &= dlgBool;

            // Low Meter Range Gain -------------------2----------------------
            //Prepare the Name
            pDlog->DefineParameter( "DM_GL", rangeIndex+1, 1.0, "", between,0.90, 1.10,"Gain,Range Test,DC,Mtr,Low", "TBD");
            // Dlog Parameter
            dlgBool = pDlog->DataLogParameterAndBreakOnFail( lowMeterRangeGain, EngNotFormat, 4, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            rtnBool &= dlgBool;


            // Low Meter Range Selection -------------------3----------------------
            pDlog->DefineParameter( "DM_SH", rangeIndex+1, 1.0, "", between,0.90, 1.10,"Selection,Range Test,DC,Mtr,High", "TBD");
            // Dlog Parameter
            dlgBool = pDlog->DataLogParameterAndBreakOnFail( highMeterRngSelect, EngNotFormat, 4, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            rtnBool &= dlgBool;

 
            // Low Meter Range Selection -------------------4----------------------
            pDlog->DefineParameter( "DM_SL", rangeIndex+1, 1.0, "", between,0.90, 1.10,"Selection,Range Test,DC,Mtr,Low", "TBD");
            // Dlog Parameter
            dlgBool = pDlog->DataLogParameterAndBreakOnFail( lowMeterRngSelect, EngNotFormat, 4, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            rtnBool &= dlgBool;

            // Check each time through the loop to determine if the user has pressed Reset
            if ( HasUserRequestedReset()==true ) break;
        }  //end for DC measure ranges

  
        if (meterOverRange == true)
        {
             pDlog->DefineParameter("DM_OR", 0, false, passfail, "Meter Over Range","TBD");
             dlgBool = pDlog->DataLogParameterAndBreakOnFail(meterOverRange);
             rtnBool &= dlgBool;
        }
        pDlog->DataLogTestEnd(rtnBool);
        //end added by mike collins
        
        // Return the Board to the Init Condition
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();
        pDctmDriver->SetDefault(Test_SlotNum, Test_ChanNum,DCTM_STAGE_DC);
        //pOviDriver->BoardInit(OviSlot);
g_pmu->init(Test_SlotNum); 
		pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);


    } // end if( IsUserSelectedTest() )

    return( rtnBool );
} // dctm_ck::Differential_DCMeasureRanges() */



