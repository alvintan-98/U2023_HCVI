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

extern "C" TESTAPP_API void CELL_Pout_sweep_QB() 
{   // 
//{ TestScape Parameters Auto Generated
	double vdd = GetParmFloat ("VDD");
//} TestScape Parameters

// Start writing your test function here.

 
const ARRAY_SIZE = 1024;
const ARRAY_SIZE2 = 512;
const SAMPLE_RATE = 4.9152 MHz;
const LO_OFFSET = 1.0992 MHz;
const MODULATION_FREQ = 19.2 KHz;
const LOOP_RUNS = 50;
const LO_OFFSET2 = 1.1015 MHz;
const SAMPLE_RATE2 = 512 KHz;
const SAMPLE_RATE3 = 614.4 KHz;
const RES_BW = SAMPLE_RATE/ARRAY_SIZE;
const RES_BW2 = SAMPLE_RATE2/ARRAY_SIZE;
const RES_BW3 = SAMPLE_RATE3/ARRAY_SIZE;
const RES_BW4 = SAMPLE_RATE3/ARRAY_SIZE/2;


    double scale;
    float if_factor;
    float TCXO_power = -10 dBm;
    float mcell_pout;
    float vcntl_increment;
    float vcntl_voltage,maxPout;
    float time_array[ARRAY_SIZE];
	float dummy,rms_val;
    float freq_array[ARRAY_SIZE/2+1];
    float time_array2[ARRAY_SIZE2],freq_array2[ARRAY_SIZE2/2+1];
    float spur_freq_array[ARRAY_SIZE/2+1];
    float spur_time_array2[ARRAY_SIZE],spur_freq_array2[ARRAY_SIZE/2+1];
    float gain_slope[20],gain[21],gain_delta[20];
    float carrier_sup, sb_sup,comp_sup;
    short car_bin,lsb_bin,usb_bin;

    float midBandPower,lowEdgePower,highEdgePower;
    float gainFlatnessLow,gainFlatnessHigh;
    float mgain_slope,maxCellSlope;
    float mref_spur_hi,mref_spur_lo;
    float m_Rx_ref_spur_hi,m_Rx_ref_spur_lo;
    float m_quarter_ref_spur_hi,m_quarter_ref_spur_lo;
    float m_Rx_quarter_ref_spur_hi,m_Rx_quarter_ref_spur_lo;
    float mForceValues,mPercentFS;
    float mMeasureValues;
    char buf[256];    
    short i, k, count;
	BOOL use_dsp_bin;
    float repeatibilityData[LOOP_RUNS], b[4];

	CString testName;
 
    BOOL pattern_running;
  
    car_bin = short(fabs(LO_OFFSET - Round(LO_OFFSET/SAMPLE_RATE3)*SAMPLE_RATE3)/RES_BW3)+1;
    usb_bin = short(fabs((LO_OFFSET-MODULATION_FREQ) - Round((LO_OFFSET-MODULATION_FREQ)/SAMPLE_RATE3)*SAMPLE_RATE3)/RES_BW4)+1;
    lsb_bin = short(fabs((LO_OFFSET+MODULATION_FREQ) - Round((LO_OFFSET+MODULATION_FREQ)/SAMPLE_RATE3)*SAMPLE_RATE3)/RES_BW4)+1;

	rf16->SetManualBandwidth(LO_OFFSET,SAMPLE_RATE3,RF16_1MHZ_BPF,lsb_bin,ARRAY_SIZE2);
	rf16->MeasureQBoxSetup(CELL_PORT,QBOX_THRU,-89.0,CELL_CARRIER_FREQ,RF16_3KHZ_BW);
   
    ArraySet(cell_pout,21,0.0);
    vcntl_voltage = 0.0;
    vcntl_increment = vdd * 0.05;
           
    Set_registers("cell_ps");
    ddp->SetUserPinControl("TX_ON",DDP_DATA_HIGH);

	vi->Connect("VCNTL",VI_REMOTE);
	vi->SetVoltage("VCNTL",0.0,300 mA,-300 mA);

   	ddp->PatternCurrent(tester->GetFilePath("Patterns\\SINE_19200Hz.do",buf));

	ddp->BurstEnableAt("Start_SINE1");
    pattern_running = ddp->BurstInProgress();

    count = MAX_POUT_TARGETS;  // find smallest target first   
 
    vcntl_voltage = 0.0;
 	vi->SetVoltage("VCNTL",vcntl_voltage,5 mA,-5 mA);
 	tester->WaitmSec(2);
	rf16->MeasureQBoxSetup(CELL_PORT,QBOX_THRU,-84.0,CELL_CARRIER_FREQ, RF16_3KHZ_BW);
    use_dsp_bin = true;
	for( i = 0; i < 20; i++)
	{    
        if (i < 12)
		{
			rf16->MeasureQBoxSetup(CELL_PORT,QBOX_THRU,-90.0 + float(i * 6),CELL_CARRIER_FREQ,RF16_3KHZ_BW);
		}
        else if (i < 15)
		{
			rf16->MeasureQBoxSetup(CELL_PORT,QBOX_THRU,+10 dBm,CELL_CARRIER_FREQ,RF16_3KHZ_BW);
			tester->WaitmSec(2);
		}
		else
        {
			rf16->MeasureQBoxSetup(CELL_PORT,QBOX_THRU,-70.0 + float(i * 5),CELL_CARRIER_FREQ - 19.2 KHz,RF16_3KHZ_BW);
        }
        vcntl_voltage = float(i)*vcntl_increment;    
   		vi->SetVoltage("VCNTL",vcntl_voltage,5 mA,-5 mA);
    	tester->WaitmSec(2);
   
        scale = rf16->GetQBoxMeasureCalFactor();
		if_factor = rf16->GetCalFactor(RF16_PORT8);
     
		cell_pout[i] = rf16->MeasureQBox(time_array);

		if (use_dsp_bin)
		{
			gain[i] = cell_pout[i];
            mcell_pout = gain[i];  // use single bin technique for 1st measurement
      
		}
		else
		{
		//	rms_val = Rms(time_array2 - ave(time_array2 )) + 0.01 nV;
         	float tmpArray[ARRAY_SIZE2];
			float  ave = Mean (ARRAY_SIZE2, time_array2);
 	//	    ArraySubtraction(ARRAY_SIZE2,time_array2,ave,tmpArray);
			rms_val = Rms(ARRAY_SIZE2,tmpArray) + 0.01 nV;
            //dummy   = volts_to_dbm (rms_val, 50.); 
		    dummy   = VoltsTodBm (rms_val, 50.0f,false); 
			gain[i] = dummy+float(scale)+if_factor;
            mcell_pout = gain[i];// cell_pout[site_under_test,i]
             
		}
		float loLim,hiLim;
		if (i == 0)
		{
			loLim = -150 dBm;
			hiLim = -80 dBm;
		}
		else if (i == 1) 
		{
			loLim = -150 dBm;
			hiLim = -20 dBm;
		}
		else if (i == 2)
		{
			loLim = -150 dBm;
			hiLim = 20 dBm;
		}
		else if (i == 3) 
		{
			loLim = -130 dBm;
			hiLim = 20 dBm;
		}
		else if (i == 4) 
		{
			loLim = -125 dBm;
			hiLim = 20 dBm;
		}
		else if( i == 17 || (i == 18) || (i == 19))
		{
			loLim = -120 dBm;
			hiLim = 25 dBm;
		}
		else if (i == 20)
		{
			loLim = 10 dBm;
			hiLim = 25 dBm;
		}
		else
		{
			loLim = -120 dBm;
			hiLim = 20 dBm;
		}
    	testName.Format("CELL_cw_Pout%d", (i-1)*5);
		tester->DLog(AUTONUM,testName,mcell_pout,loLim,hiLim,U_dBm);
	   
    }

    for(i = MAX_POUT_TARGETS; i >= 0; i--)
	{
		maxPout = cell_pout[20]; 
        for( k = 0; k < 21; k++)
		{
			if (cell_pout_targets[i]+6.0 > maxPout)
			{
				cell_vctrl_hi[i] = vdd;
			}
			else if (cell_pout[k] >= cell_pout_targets[i]+6.0 dB)
			{
				if(k < 21)
				{
					cell_vctrl_hi[i] = float(k)*vcntl_increment;
				}
				else
                {
					cell_vctrl_hi[i] = vdd;
				}
				break;
			}
			       
			if( i == MAX_POUT_TARGETS)
			{
			    cell_vctrl_lo[i] = 0.0;
            }
			else if( cell_pout[k] <= cell_pout_targets[i]-6.0 dB)
			{
				cell_vctrl_lo[i] = float(k-1)*vcntl_increment;
            }                
		}
	}	       
    
	for( i = 0; i >= 0; i--)
	{
		maxPout = cell_pout[20]; 
		for(k = 0; k < 21; k++)
		{
			if (fm_pout_targets[i]+3.0 > maxPout)
			{
               fm_vctrl_hi[ i] = vdd;
			}
            else if( cell_pout[k] >= fm_pout_targets[i]+3.0 dB)
			{
				fm_vctrl_hi[ i] = float(k)*vcntl_increment;
                break;
            }
			 
            if( cell_pout[k] <= fm_pout_targets[i]-3.0 dB)
			{
               fm_vctrl_lo[ i] = float(k-1)*vcntl_increment;
			}
		}
	}

// Find fm servo targets now and measure suppression for -20dBm case 
        
    car_bin = short(abs(LO_OFFSET - Round(LO_OFFSET/SAMPLE_RATE3)*SAMPLE_RATE3)/RES_BW3)+1;
    usb_bin  = short(abs((LO_OFFSET-MODULATION_FREQ) - Round((LO_OFFSET-MODULATION_FREQ)/SAMPLE_RATE3)*SAMPLE_RATE3)/RES_BW3)+1;
    lsb_bin  = short(abs((LO_OFFSET+MODULATION_FREQ) - Round((LO_OFFSET+MODULATION_FREQ)/SAMPLE_RATE3)*SAMPLE_RATE3)/RES_BW3)+1;
 
    for (i = 0 ; i < 1 ; i++)
	{
		rf16->SetManualBandwidth(LO_OFFSET,SAMPLE_RATE3,RF16_1MHZ_BPF,lsb_bin,ARRAY_SIZE);
		rf16->MeasureQBoxSetup(CELL_PORT,QBOX_THRU,fm_pout_targets[i]+10.0,CELL_CARRIER_FREQ ,RF16_USER_BW);
		Search_Setup(SLOPE_SEARCH,fm_vctrl_hi[i],fm_vctrl_lo[i],double(fm_pout_targets[i]),double(fm_pout_target_tolerance[i]),16,+1,LastValidForceValues[3][i]);

		while (!SearchDone)
		{
			vi->SetVoltage("VCNTL",ForceValues[ThisIteration],5 mA,-5 mA);
			tester->WaitmSec(5);       
			MeasureValues[ThisIteration][0] = rf16->MeasureQBox(time_array);
			SearchEval(MeasureValues[ThisIteration][0]);
		}

		mMeasureValues = MeasureValues[ThisIteration][0];
		mForceValues = ForceValues[ThisIteration];
		mPercentFS =  (mForceValues/2.85 V)*100.0;
		rated_pout_vcntrl[3][i] = ForceValues[ThisIteration];
		if ( ThisIteration < 16)
		{
			LastValidForceValues[3][i] = ForceValues[ThisIteration];
		}
		iterationsPerSearch[3][0] = ThisIteration;
		tester->DLog("VCNTL FM_rated_out",mForceValues);
 		tester->DLog("VCNTL FM_rated_out %",mPercentFS);
 		tester->DLog(AUTONUM,"Pout FM_rated_out",mMeasureValues,fm_pout_targets[i]-fm_pout_target_tolerance[i],fm_pout_targets[i]+fm_pout_target_tolerance[i],U_dBm);   

	}

// only need CW suppression measurement for FM case at -20dBm output

    if (false)
	{
        Pwrfft (ARRAY_SIZE, TRUE, time_array2 ,freq_array2);

        for( k = 1; k < ARRAY_SIZE/2+1; k++)
		{
            freq_array2[k] = 10.0*log10(freq_array2[k]+1.0e-15);
        }
        freq_array2[0] = freq_array2[1];
    }
    
/*    Pwrfft (ARRAY_SIZE, TRUE, time_array ,freq_array);

    carrier_sup = 10.0*log10((freq_array[lsb_bin]/(freq_array[car_bin]+1.0e-10)) + 1.0e-10);
    sb_sup = 10.0*log10((freq_array[lsb_bin]/(freq_array[usb_bin]+1.0e-10)) + 1.0e-10);
    comp_sup = 10.0*log10((freq_array[car_bin]+freq_array[usb_bin])/freq_array[lsb_bin]);
   
   	tester->DLog("FM Carrier Supp",carrier_sup);
   	tester->DLog("FM Image Supp",sb_sup);
   	tester->DLog("FM Composite Supp",comp_sup);
 */

// Measure IF calfactor delta for modulated measurements
    if( measure_if_gain_response)
	{    

		rf16->SetManualBandwidth(1.0752 MHz,4.0*4.9152 MHz,RF16_5MHZLPF,57,ARRAY_SIZE); // high side lo creates spectral inversion at IF
		rf16->MeasureQBoxSetup(CELL_PORT,QBOX_THRU,20.0,CELL_CARRIER_FREQ ,RF16_USER_BW);
        tester->WaitmSec(15);       
        IF_gain_data[0] = rf16->MeasureQBox(spur_time_array2);
	
		rf16->SetManualBandwidth(2.0*1.0752 MHz,4.0*4.9152 MHz,RF16_5MHZLPF,113,ARRAY_SIZE); // high side lo creates spectral inversion at IF
		rf16->MeasureQBoxSetup(CELL_PORT,QBOX_THRU,20.0,CELL_CARRIER_FREQ ,RF16_USER_BW);
        tester->WaitmSec(15);       
        IF_gain_data[1] = rf16->MeasureQBox(spur_time_array2);
        IF_gain_delta[0] = IF_gain_data[1] -IF_gain_data[0];
    }

    // Reference Spurs  here
        // want a 600Hz res bw for repeatibility

    car_bin = short(fabs(LO_OFFSET2 - floor(LO_OFFSET2/SAMPLE_RATE2)*SAMPLE_RATE2)/RES_BW2+0.5)+1;
    usb_bin = short(fabs((LO_OFFSET2+48 KHz) - floor((LO_OFFSET2+48 KHz)/SAMPLE_RATE2)*SAMPLE_RATE2)/RES_BW2+0.5)+1;
    lsb_bin = short(fabs((LO_OFFSET2-48 KHz) - floor((LO_OFFSET2-48 KHz)/SAMPLE_RATE2)*SAMPLE_RATE2)/RES_BW2+0.5)+1;
    
    rf16->SetManualBandwidth(LO_OFFSET2,SAMPLE_RATE2,RF16_1MHZ_BPF,car_bin,ARRAY_SIZE); // high side lo creates spectral inversion at IF
	rf16->MeasureQBoxSetup(CELL_PORT,QBOX_THRU,0.0,CELL_CARRIER_FREQ ,RF16_USER_BW);
   
 
	ddp->SetCPUFlag(DDP_CPU_FLAG_C1);
   	pattern_running = ddp->BurstInProgress();
    while (pattern_running )
	{
  		pattern_running = ddp->BurstInProgress();
    }

    vcntl_voltage = 19.0*vcntl_increment;    
    vi->SetVoltage("VCNTL",vcntl_voltage,5 mA,-5 mA);
    tester->WaitmSec(10);       
  	ddp->PatternCurrent(tester->GetFilePath("Patterns\\DC_high_180.do",buf));
 
	ddp->BurstEnableAt("Start_SINE1");
    pattern_running = ddp->BurstInProgress();
  
    dummy = rf16->MeasureQBox(spur_time_array2);
    if (false)
	{
        Pwrfft (ARRAY_SIZE, TRUE, spur_time_array2 ,spur_freq_array2);

        for( k = 1 ; k < ARRAY_SIZE/2; k++)
		{
			spur_freq_array2[k] = 10.0*log10(spur_freq_array2[k]+1.0e-15);
        }
		spur_freq_array2[0] = spur_freq_array2[1];
    }

    Pwrfft (ARRAY_SIZE, TRUE, spur_time_array2 ,spur_freq_array2);
    mref_spur_hi = 10.0*log10(spur_freq_array2[car_bin]/spur_freq_array2[usb_bin]);
    mref_spur_lo = 10.0*log10(spur_freq_array2[car_bin]/spur_freq_array2[lsb_bin]);

	tester->DLog("CELL Reference Spur +48KHz",mref_spur_hi);
 	tester->DLog("CELL Reference Spur -48KHz",mref_spur_lo);
       
        
    // Measure 1/4 reference Spurs here

    rf16->SetManualBandwidth(LO_OFFSET2,SAMPLE_RATE2,RF16_1MHZ_BPF,car_bin,ARRAY_SIZE); // high side lo creates spectral inversion at IF
	rf16->MeasureQBoxSetup(CELL_PORT,QBOX_THRU,6.0,CELL_CARRIER_FREQ + 90 KHz ,RF16_USER_BW);
    ddp->SetCPUFlag(DDP_CPU_FLAG_C1);
   	pattern_running = ddp->BurstInProgress();
    while (pattern_running )
	{
  		pattern_running = ddp->BurstInProgress();
    }


    Set_registers("cell_qspur_2");
    
 	ddp->PatternCurrent(tester->GetFilePath("Patterns\\DC_high_180.do",buf));
 	ddp->BurstEnableAt("Start_SINE1");
    pattern_running = ddp->BurstInProgress();
	tester->WaitmSec(10);
    dummy = rf16->MeasureQBox(spur_time_array2);

    if (false)
	{
	    Pwrfft (ARRAY_SIZE, TRUE, spur_time_array2 ,spur_freq_array2);
	    for( k = 1 ; k < ARRAY_SIZE/2; k++)
		{
			spur_freq_array2[k] = 10.0*log10(spur_freq_array2[k]+1.0e-15);
        }
		spur_freq_array2[0] = spur_freq_array2[1];
    }

    Pwrfft (ARRAY_SIZE, TRUE, spur_time_array2 ,spur_freq_array2);
    m_quarter_ref_spur_hi = 10.0*log10(spur_freq_array2[car_bin]/spur_freq_array2[usb_bin]);
    m_quarter_ref_spur_lo = 10.0*log10(spur_freq_array2[car_bin]/spur_freq_array2[lsb_bin]);
 
	tester->DLog("CELL QTR Reference Spur +48KHz",m_quarter_ref_spur_hi);
   	tester->DLog("CELL QTR Reference Spur -48KHz",m_quarter_ref_spur_lo);
   
    // Measure Cell Rx Spurs Here

	rf16->MeasureQBoxSetup(CELL_PORT,QBOX_THRU,6.0,881.52 MHz,RF16_USER_BW);
    ddp->SetCPUFlag(DDP_CPU_FLAG_C1);
   	pattern_running = ddp->BurstInProgress();
    while (pattern_running )
	{
  		pattern_running = ddp->BurstInProgress();
    }
 
		
    //open ovi chan 11 cbit
    vi->SetCBits(SLOT20,3,VI_RELAY_OPEN);
    ddp->SetUserPinControl("VCO_DB_Enable",DDP_DATA_HIGH);
	 //open ovi chan [3,4] cbit
    vi->SetCBits(SLOT2,3,VI_RELAY_OPEN);
	vi->SetCBits(SLOT2,4,VI_RELAY_OPEN);

    Set_registers("cell_rxspurs");


    car_bin = Round(abs(LO_OFFSET2 - Round(LO_OFFSET2/SAMPLE_RATE2)*SAMPLE_RATE2)/RES_BW2)+1;
    usb_bin = Round(abs((LO_OFFSET2+240 KHz) - Round((LO_OFFSET2+240 KHz)/SAMPLE_RATE2)*SAMPLE_RATE2)/RES_BW2)+1;
    lsb_bin = Round(abs((LO_OFFSET2-240 KHz) - Round((LO_OFFSET2-240 KHz)/SAMPLE_RATE2)*SAMPLE_RATE2)/RES_BW2)+1;
   	tester->WaitmSec(10);
    dummy = rf16->MeasureQBox(spur_time_array2);

    if (false)
	{
	    Pwrfft (ARRAY_SIZE, TRUE, spur_time_array2 ,spur_freq_array2);
        for( k = 1 ; k < ARRAY_SIZE/2; k++)
		{
			spur_freq_array2[k] = 10.0*log10(spur_freq_array2[k]+1.0e-15);
        }
		spur_freq_array2[0] = spur_freq_array2[1];
    }

    Pwrfft (ARRAY_SIZE, TRUE, spur_time_array2 ,spur_freq_array2);
    m_Rx_ref_spur_hi = 10.0*log10(spur_freq_array2[car_bin]/spur_freq_array2[usb_bin]);
    m_Rx_ref_spur_lo = 10.0*log10(spur_freq_array2[car_bin]/spur_freq_array2[lsb_bin]);
    
    tester->DLog("CELL Rx Reference Spur +240KHz",m_Rx_ref_spur_hi);
   	tester->DLog("CELL Rx Reference Spur -240KHz",m_Rx_ref_spur_lo);

    // Measure Cell Rx 1/4 Spurs Here
	
	rf16->MeasureQBoxSetup(CELL_PORT,QBOX_THRU,6.0,881.58 MHz ,RF16_USER_BW);

    ddp->SetCPUFlag(DDP_CPU_FLAG_C1);
   	pattern_running = ddp->BurstInProgress();
    while (pattern_running )
	{
  		pattern_running = ddp->BurstInProgress();
    }

    Set_registers("cell_qtrrxspurs");
    tester->WaitmSec(5);

    car_bin = Round(abs(LO_OFFSET2 - Round(LO_OFFSET2/SAMPLE_RATE2)*SAMPLE_RATE2)/RES_BW2)+1;
    usb_bin = Round(abs((LO_OFFSET2+60 KHz) - Round((LO_OFFSET2+60 KHz)/SAMPLE_RATE2)*SAMPLE_RATE2)/RES_BW2)+1;
    lsb_bin = Round(abs((LO_OFFSET2-60 KHz) - Round((LO_OFFSET2-60 KHz)/SAMPLE_RATE2)*SAMPLE_RATE2)/RES_BW2)+1;
    dummy = rf16->MeasureQBox(spur_time_array2);

    if (false)
	{
	    Pwrfft (ARRAY_SIZE, TRUE, spur_time_array2 ,spur_freq_array2);
        for( k = 1 ; k < ARRAY_SIZE/2; k++)
		{
			spur_freq_array2[k] = 10.0*log10(spur_freq_array2[k]+1.0e-15);
        }
		spur_freq_array2[0] = spur_freq_array2[1];
    }
	
    
    Pwrfft (ARRAY_SIZE, TRUE, spur_time_array2 ,spur_freq_array2);
    m_Rx_quarter_ref_spur_hi = 10.0*log10(spur_freq_array[car_bin]/spur_freq_array[lsb_bin]);
    m_Rx_quarter_ref_spur_lo = 10.0*log10(spur_freq_array[car_bin]/spur_freq_array[usb_bin]);
    
    tester->DLog("CELL Rx Quarter Reference Spur +60KHz",m_Rx_quarter_ref_spur_hi);
   	tester->DLog("CELL Rx Quarter Reference Spur -60KHz",m_Rx_quarter_ref_spur_lo);
 
    // Measure Gain Flatness Here

   	rf16->MeasureQBoxSetup(CELL_PORT,QBOX_THRU,25.0,CELL_CARRIER_FREQ  - 19.2 KHz ,RF16_USER_BW);

    ddp->SetCPUFlag(DDP_CPU_FLAG_C1);
   	pattern_running = ddp->BurstInProgress();
    while (pattern_running )
	{
  		pattern_running = ddp->BurstInProgress();
    }
	
    Set_registers("cell_ps_1");  
	
   	ddp->PatternCurrent(tester->GetFilePath("Patterns\\SINE_19200Hz.do",buf));
 	ddp->BurstEnableAt("Start_SINE1");
    pattern_running = ddp->BurstInProgress();
	tester->WaitmSec(10);
    midBandPower = rf16->MeasureQBox(spur_time_array2);
	
   rf16->MeasureQBoxSetup(CELL_PORT,QBOX_THRU,25.0,CELL_CARRIER_FREQ - 12.48 MHz - 19.2 KHz ,RF16_USER_BW);

    ddp->SetCPUFlag(DDP_CPU_FLAG_C1);
   	pattern_running = ddp->BurstInProgress();
    while (pattern_running )
	{
  		pattern_running = ddp->BurstInProgress();
    }
    Set_registers("cell_gf1");  
         
   	ddp->PatternCurrent(tester->GetFilePath("Patterns\\SINE_19200Hz.do",buf));
 	ddp->BurstEnableAt("Start_SINE1");
    pattern_running = ddp->BurstInProgress();
	tester->WaitmSec(2);
    lowEdgePower = rf16->MeasureQBox(spur_time_array2);
 
   rf16->MeasureQBoxSetup(CELL_PORT,QBOX_THRU,25.0,CELL_CARRIER_FREQ + 12.48 MHz - 19.2 KHz ,RF16_USER_BW);

    ddp->SetCPUFlag(DDP_CPU_FLAG_C1);
   	pattern_running = ddp->BurstInProgress();
    while (pattern_running )
	{
  		pattern_running = ddp->BurstInProgress();
    }
  
    Set_registers("cell_gf2");  
 
   	ddp->PatternCurrent(tester->GetFilePath("Patterns\\SINE_19200Hz.do",buf));
 	ddp->BurstEnableAt("Start_SINE1");
    pattern_running = ddp->BurstInProgress();
	tester->WaitmSec(2);
    highEdgePower = rf16->MeasureQBox(spur_time_array2);
 
    ddp->SetCPUFlag(DDP_CPU_FLAG_C1);
   	pattern_running = ddp->BurstInProgress();
    while (pattern_running )
	{
  		pattern_running = ddp->BurstInProgress();
    }
  

    Set_registers("cell_gf3");  
  
	gainFlatnessLow = abs(midBandPower - lowEdgePower);         
    gainFlatnessHigh = abs(midBandPower - highEdgePower);        
   	tester->DLog("CELL Gain Flatness Low Band Edge",gainFlatnessLow);
  	tester->DLog("CELL Gain Flatness High Band Edge",gainFlatnessHigh);
          
    for(i = 0 ; i < 20; i++)
	{    
        gain_slope[i] = (gain[i+1] - gain[i]) * 20.0;
        mgain_slope = gain_slope[i];
    }
 	testName = "CELL_GainSlope" + (i*5);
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
    maxCellSlope = b[0];
   	tester->DLog("CELLMaxGainSlope",maxCellSlope);
 
	ddp->SetCPUFlag(DDP_CPU_FLAG_C1);
   	pattern_running = ddp->BurstInProgress();
    while (pattern_running )
	{
  		pattern_running = ddp->BurstInProgress();
    }
   
}

