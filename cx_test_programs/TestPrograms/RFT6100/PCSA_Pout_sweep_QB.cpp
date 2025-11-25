// ////////////////////////////////////////////////////////////////////////-
// TestScape test function file.
// ////////////////////////////////////////////////////////////////////////- 

#include "StdAfx.h"
#include "TestExecApi.h"
#include "RFT6100.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern "C" TESTAPP_API void PCSA_Pout_sweep_QB() 
{   // 
//{ TestScape Parameters Auto Generated
		double vdd = GetParmFloat ("VDD");
//} TestScape Parameters

// Start writing your test function here.
const ARRAY_SIZE = 1024;
const ARRAY_SIZE2 = 512;
const SAMPLE_RATE = 409.6 KHz;
const SAMPLE_RATE2 = 640.0 KHz;
const MODULATION_FREQ = 100.0 KHz;
const LOOP_RUNS = 50;
const LO_OFFSET = 1.1 MHz;
const LO_OFFSET2 = 1.099375 MHz;
const RES_BW = SAMPLE_RATE/ARRAY_SIZE;
const RES_BW2 = SAMPLE_RATE/ARRAY_SIZE2;
const RES_BW3 = SAMPLE_RATE2/ARRAY_SIZE;




    double scale;
    float  if_factor;
    float TCXO_power = -10 dBm;
     float mpcsa_pout;
    float vcntl_increment;
    float vcntl_voltage;
    float time_array[ARRAY_SIZE],freq_array[ARRAY_SIZE/2+1],dummy;
    float time_array2[ARRAY_SIZE],freq_array2[ARRAY_SIZE/2+1];
    float spur_time_array[ARRAY_SIZE],spur_freq_array[ARRAY_SIZE/2+1];
    float qrtr_spur_time_array[ARRAY_SIZE];
    float qrtr_spur_freq_array[ARRAY_SIZE/2];
    float mgain_slope, maxPCSASlope;

    float midBandPower,lowEdgePower,highEdgePower;
    float gainFlatnessLow,gainFlatnessHigh;
    float mref_spur_hi,mref_spur_lo;
    float m_quarter_ref_spur_hi,m_quarter_ref_spur_lo;
        
    short i, k, count,car_bin,usb_bin,lsb_bin;
	char buf[256];
    BOOL pattern_running;
    float b[4];
    float gain_slope[20],gain[21], gain_delta [20],rms_val;
    BOOL use_dsp_bin;

  
    ArraySet(pcsa_pout,21,0.0);
    vcntl_voltage = 0.0;
    vcntl_increment = vdd * 0.05;
   
    Set_registers("pcsa_ps");
	car_bin = short(fabs(LO_OFFSET - Round(LO_OFFSET/SAMPLE_RATE)*SAMPLE_RATE)/RES_BW2)+1;
    usb_bin = short(fabs((LO_OFFSET-MODULATION_FREQ) - Round((LO_OFFSET-MODULATION_FREQ)/SAMPLE_RATE)*SAMPLE_RATE)/RES_BW2)+1;
    lsb_bin = short(fabs((LO_OFFSET+MODULATION_FREQ) - Round((LO_OFFSET+MODULATION_FREQ)/SAMPLE_RATE)*SAMPLE_RATE)/RES_BW2)+1;
    rf16->SetManualBandwidth(LO_OFFSET, SAMPLE_RATE,  RF16_1MHZ_BPF,ARRAY_SIZE2,lsb_bin);   
    rf16->MeasureQBoxSetup(PCSA_PORT,QBOX_THRU,-69.0 ,PCS_CARRIER_FREQ - 100 KHz,RF16_3KHZ_BW);
    ddp->SetUserPinControl("TX_ON",DDP_DATA_HIGH);

  	vi->Connect("VCNTL",VI_REMOTE);
	vi->SetVoltage("VCNTL",0.0,300 mA,-300 mA);
    
  	ddp->PatternCurrent(tester->GetFilePath("Patterns\\SINE_100KHz.do",buf));
  	ddp->BurstEnableAt("Start_SINE1");
    pattern_running = ddp->BurstInProgress();

    count = MAX_POUT_TARGETS;  // find smallest target first
	use_dsp_bin = true;
    for( i = 0; i < 20; i++)
	{    
		if ( i == 8)
		{
 			rf16->MeasureQBoxSetup(PCSA_PORT,QBOX_THRU,-75.0 + float(i * 6),PCS_CARRIER_FREQ - 100 KHz,RF16_3KHZ_BW);
		}
		if (i < 14)
		{
			rf16->MeasureQBoxSetup(PCSA_PORT,QBOX_THRU,0.0 dBm,PCS_CARRIER_FREQ - 100 KHz,RF16_3KHZ_BW);
			tester->WaitmSec(2);
		}
        else
        {
			rf16->MeasureQBoxSetup(PCSA_PORT,QBOX_THRU,20.0 dBm,PCS_CARRIER_FREQ - 100 KHz,RF16_3KHZ_BW);
        }
        vcntl_voltage = float(i)*vcntl_increment;    
   		vi->SetVoltage("VCNTL",vcntl_voltage,5 mA,-5 mA);
    	tester->WaitmSec(2);
   
        scale = rf16->GetQBoxMeasureCalFactor();
		if_factor = rf16->GetCalFactor(RF16_PORT8);
		if (use_dsp_bin)
		{
   			pcsa_pout[i] = rf16->MeasureQBox(time_array2);
            gain[i] = pcsa_pout[i];// carrier leakage is approximately desired tone level
		}
		else
        {
			pcsa_pout[i] = rf16->MeasureQBox(time_array2);
     	    float tmpArray[ARRAY_SIZE2];
			float  ave = Mean (ARRAY_SIZE2, time_array2);
 	//	    ArraySubtraction(ARRAY_SIZE2,time_array2,ave,tmpArray);
			rms_val = Rms(ARRAY_SIZE2,tmpArray) + 0.01 nV;
            //dummy   = volts_to_dbm (rms_val, 50.); 
		    dummy   = VoltsTodBm (rms_val, 50.0f,false); 
			gain[i] = dummy+float(scale)+if_factor;
            mpcsa_pout = gain[i];       
        }
		
	
      	CString testName;
		testName = "CELL_cw_Pout" + ((i-1)*5);
		if (i == 0) 
	   {
		   tester->DLog(AUTONUM,testName,mpcsa_pout,-150,-80,U_dBm);
       }
	   else if (i == 1) 
	   {
 		   tester->DLog(AUTONUM,testName,mpcsa_pout,-150,-20,U_dBm);
       }
	   else if (i == 2) 
	   {
 		   tester->DLog(AUTONUM,testName,mpcsa_pout,-150,20,U_dBm);
       }
	   else if (i == 3) 
	   {
 		   tester->DLog(AUTONUM,testName,mpcsa_pout,-130,20,U_dBm);
       }
	   else if (i == 4) 
	   {
 		   tester->DLog(AUTONUM,testName,mpcsa_pout,-125,20,U_dBm);
       }
	   else if( i == 17 || (i == 18) || (i == 19))
       {
		   tester->DLog(AUTONUM,testName,mpcsa_pout,-120,25,U_dBm);
	   }
	   else if (i == 20)
       {
		   tester->DLog(AUTONUM,testName,mpcsa_pout,10,25,U_dBm);
       }
	   else
       {
		   tester->DLog(AUTONUM,testName,mpcsa_pout,-120,20,U_dBm);
	   } 
       
    }
  
    // Reference Spurs  here
           
    car_bin = short(fabs(LO_OFFSET2 - Round(LO_OFFSET2/SAMPLE_RATE2)*SAMPLE_RATE2)/RES_BW3)+1;
    usb_bin = short(fabs((LO_OFFSET2+160 KHz) - Round((LO_OFFSET2+160 KHz)/SAMPLE_RATE2)*SAMPLE_RATE2)/RES_BW3)+1;
    lsb_bin = short(fabs((LO_OFFSET2-160 KHz) - Round((LO_OFFSET2-160 KHz)/SAMPLE_RATE2)*SAMPLE_RATE2)/RES_BW3)+1;

 
	rf16->SetManualBandwidth(LO_OFFSET2,SAMPLE_RATE2,RF16_1MHZ_BPF,car_bin,ARRAY_SIZE);
	rf16->MeasureQBoxSetup(PCSA_PORT,QBOX_THRU, 25.0,PCS_CARRIER_FREQ ,RF16_USER_BW);
 
    ddp->SetCPUFlag(DDP_CPU_FLAG_C1);
   	pattern_running = ddp->BurstInProgress();
    while (pattern_running )
	{
  		pattern_running = ddp->BurstInProgress();
    }

    vcntl_voltage = 19.0*vcntl_increment;    
    vi->SetVoltage("VCNTL",vcntl_voltage,5 mA,-5 mA);
    tester->WaitmSec(2);       
  	ddp->PatternCurrent(tester->GetFilePath("Patterns\\DC_high_180.do",buf));
 
	ddp->BurstEnableAt("Start_SINE1");
    pattern_running = ddp->BurstInProgress();
  
    dummy = rf16->MeasureQBox(time_array);
    if (false)
	{
		Pwrfft (ARRAY_SIZE, TRUE, spur_time_array ,spur_freq_array);
        for( k = 1 ; k < ARRAY_SIZE/2; k++)
		{
			spur_freq_array[k] = 10.0*log10(spur_freq_array[k]+1.0e-15);
        }
		spur_freq_array[0] = spur_freq_array[1];
    }

	Pwrfft (ARRAY_SIZE, TRUE, time_array ,freq_array);
    mref_spur_hi = 10.0*log10(freq_array[car_bin]/freq_array[lsb_bin]);
    mref_spur_lo = 10.0*log10(freq_array[car_bin]/freq_array[usb_bin]);
        
    tester->DLog("PCSA Reference Spur +192KHz",mref_spur_hi);
   	tester->DLog("PCSA Reference Spur -192KHz",mref_spur_lo);
      
    // Measure 1/4 reference Spurs here
    usb_bin = short(fabs((LO_OFFSET2+40 KHz) - Round((LO_OFFSET2+40 KHz)/SAMPLE_RATE2)*SAMPLE_RATE2)/RES_BW3)+1;
    lsb_bin = short(fabs((LO_OFFSET2-40 KHz) - Round((LO_OFFSET2-40 Hz)/SAMPLE_RATE2)*SAMPLE_RATE2)/RES_BW3)+1;

	rf16->MeasureQBoxSetup(PCSA_PORT,QBOX_THRU,25.0 ,PCS_CARRIER_FREQ + 5050 KHz ,RF16_USER_BW);
    ddp->SetCPUFlag(DDP_CPU_FLAG_C1);
   	pattern_running = ddp->BurstInProgress();
    while (pattern_running )
	{
  		pattern_running = ddp->BurstInProgress();
    }


    Set_registers("pcsa_qspur");
    
 	ddp->PatternCurrent(tester->GetFilePath("Patterns\\DC_high_180.do",buf));
 	ddp->BurstEnableAt("Start_SINE1");
    pattern_running = ddp->BurstInProgress();
	tester->WaitmSec(10);
    dummy = rf16->MeasureQBox(qrtr_spur_time_array);

    if (false)
	{
		Pwrfft (ARRAY_SIZE, TRUE, qrtr_spur_time_array ,qrtr_spur_freq_array);
        for( k = 1 ; k < ARRAY_SIZE/2; k++)
		{
			qrtr_spur_time_array[k] = 10.0*log10(qrtr_spur_time_array[k]+1.0e-15);
        }
		qrtr_spur_time_array[0] = qrtr_spur_time_array[1];
    }

	Pwrfft (ARRAY_SIZE, TRUE, qrtr_spur_time_array ,qrtr_spur_freq_array);
    m_quarter_ref_spur_hi = 10.0*log10(qrtr_spur_time_array[car_bin]/qrtr_spur_time_array[lsb_bin]);
    m_quarter_ref_spur_lo = 10.0*log10(qrtr_spur_time_array[car_bin]/qrtr_spur_time_array[usb_bin]);
    
    tester->DLog("PCSA QTR Reference Spur +40KHz",m_quarter_ref_spur_hi);
   	tester->DLog("PCSA QTR Reference Spur -40KHz",m_quarter_ref_spur_lo);

    // Measure Gain Flatness Here

    ddp->SetCPUFlag(DDP_CPU_FLAG_C1);
   	pattern_running = ddp->BurstInProgress();
    while (pattern_running )
	{
  		pattern_running = ddp->BurstInProgress();
    }
	
	
   	ddp->PatternCurrent(tester->GetFilePath("Patterns\\SINE_19200Hz.do",buf));
 	ddp->BurstEnableAt("Start_SINE1");
    pattern_running = ddp->BurstInProgress();
 
	midBandPower = pcsa_pout[21];  // already measured
  	
    rf16->MeasureQBoxSetup(PCSA_PORT,QBOX_THRU,25.0,PCS_CARRIER_FREQ - 25.0 MHz - 100.0 KHz ,RF16_USER_BW);
    Set_registers("pcsa_gf1");  

 	ddp->PatternCurrent(tester->GetFilePath("Patterns\\SINE_100KHz.do",buf));
 	ddp->BurstEnableAt("Start_SINE1");
    pattern_running = ddp->BurstInProgress();
 

	tester->WaitmSec(10);
    lowEdgePower = rf16->MeasureQBox(spur_time_array);
 
	rf16->MeasureQBoxSetup(PCSA_PORT,QBOX_THRU,25.0,PCS_CARRIER_FREQ + 35.0 MHz - 100 KHz ,RF16_USER_BW);

    ddp->SetCPUFlag(DDP_CPU_FLAG_C1);
   	pattern_running = ddp->BurstInProgress();
    while (pattern_running )
	{
  		pattern_running = ddp->BurstInProgress();
    }
  
    Set_registers("pcsa_gf2");  
 
   	ddp->PatternCurrent(tester->GetFilePath("Patterns\\SINE_100KHz.do",buf));
 	ddp->BurstEnableAt("Start_SINE1");
    pattern_running = ddp->BurstInProgress();
	tester->WaitmSec(2);
    highEdgePower = rf16->MeasureQBox(spur_time_array);
 
    ddp->SetCPUFlag(DDP_CPU_FLAG_C1);
   	pattern_running = ddp->BurstInProgress();
    while (pattern_running )
	{
  		pattern_running = ddp->BurstInProgress();
    }
  

    Set_registers("pcsa_gf3");  
 
	ddp->PatternCurrent(tester->GetFilePath("Patterns\\SINE_100KHz.do",buf));
 	ddp->BurstEnableAt("Start_SINE1");
 
	gainFlatnessLow = abs(midBandPower - lowEdgePower);         
    gainFlatnessHigh = abs(midBandPower - highEdgePower);        
    tester->DLog("PCSA Gain Flatness Low Band Edge",gainFlatnessLow);
   	tester->DLog("PCSA Gain Flatness High Band Edge",gainFlatnessHigh);
   
          
    for(i = 0 ; i < 20; i++)
	{    
		gain_slope[i] = (gain[i+1]-gain[i])*20.0;
        mgain_slope = gain_slope[i];
    }
    CString testName;
	testName = "PCSA_GainSlope" + (i*5);

    if( i < 2)
	{
		tester->DLog(AUTONUM,testName,mgain_slope,-1000.0,1000.0,U_NULL);
    }
	else if (( i >= 2) && ( i <= 14))
	{
		tester->DLog(AUTONUM,testName,mgain_slope,10.0,200.0,U_NULL);
    }
	else
	{
		tester->DLog(AUTONUM,testName,mgain_slope,3.0,200.0,U_NULL);
    } 

	ArrayExtrema (20, gain_slope ,b);
    maxPCSASlope = b[0];
   	tester->DLog("PCSAMaxGainSlope",maxPCSASlope);
	
	ddp->SetCPUFlag(DDP_CPU_FLAG_C1);
   	pattern_running = ddp->BurstInProgress();
	while (pattern_running )
	{
  		pattern_running = ddp->BurstInProgress();
	}
  

}

