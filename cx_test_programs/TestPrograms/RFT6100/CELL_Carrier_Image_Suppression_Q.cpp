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

extern "C" TESTAPP_API void CELL_Carrier_Image_Suppression_Q() 
{   // 
//{ TestScape Parameters Auto Generated
	double vdd = GetParmFloat ("VDD");
    double pout_target = GetParmFloat ("pout_target");
    double vcntl_start = GetParmFloat ("vcntl_start");
 //} TestScape Parameters

// Start writing your test function here.
 
const ARRAY_SIZE = 2048;
const SAMPLE_RATE = 614.4 KHz;
const LO_OFFSET = 1.0995 MHz;
const MODULATION_FREQ = 19.2 KHz;
const RES_BW = SAMPLE_RATE/ARRAY_SIZE;

    double scale;
    float if_factor;
    float TCXO_power = -10 dBm; 
    float carrier_sup, sb_sup,comp_sup;
     
    CString idd_comments[5];
    STI_UNITS idd_unit[5];
    
    float freq_array[ARRAY_SIZE/2+1];
    float time_array[ARRAY_SIZE];
    float level,fundamental_power;
    float LoPower,harmPower[2];
    int k,i;
    int target_index;
    short tone_bin,car_bin,lsb_bin,usb_bin;
    BOOL pattern_running;    
    float mForceValues,mPercentFS;
    float mMeasureValues;
    double supply_results[5], total_current;
    float idd_rf1, idd_rf2,result;
    double supply_ul[5], supply_ll[5];
    float mLoLeakage,m2harmRejection,m3harmRejection, min_power;    
	char buf[256];

  	car_bin = short(abs(LO_OFFSET - Round(LO_OFFSET/SAMPLE_RATE)*SAMPLE_RATE)/RES_BW)+1;
    usb_bin  = short(abs((LO_OFFSET-MODULATION_FREQ) - Round((LO_OFFSET-MODULATION_FREQ)/SAMPLE_RATE)*SAMPLE_RATE)/RES_BW)+1;
    lsb_bin  = short(abs((LO_OFFSET+MODULATION_FREQ) - Round((LO_OFFSET+MODULATION_FREQ)/SAMPLE_RATE)*SAMPLE_RATE)/RES_BW)+1;
    tone_bin = lsb_bin-1;

    for( k = 0; k < MAX_POUT_TARGETS; k++)
	{
        if( Round(pout_target) == Round(cell_pout_targets[k]))
		{
            target_index = k;
            break;
        }
    }
    
  
    if( target_index == 0)
	{    
      
        supply_ll[0] = 0.0;
        supply_ll[1] = 2 mA;
        supply_ll[2] = 8 mA;
        supply_ll[3] = 10 mA;
        supply_ll[4] = 20 mA;
    
        supply_ul[0] = 100.0 uA;
        supply_ul[1] = 8 mA;
        supply_ul[2] = 17.0 mA;
        supply_ul[3] = 30.0 mA;
        supply_ul[4] = 50.0 mA;

    }    
    else if( target_index == 1)
	{
    
	    supply_ll[0] = 0.0;
        supply_ll[1] = 2 mA;
        supply_ll[2] = 8 mA;
        supply_ll[3] = 10 mA;
        supply_ll[4] = 10 mA;
    
        supply_ul[0] = 100.0 uA;
        supply_ul[1] = 8 mA;
        supply_ul[2] = 17.0 mA;
        supply_ul[3] = 30.0 mA;
        supply_ul[4] = 30.0 mA;
  
    }    
    else if( target_index == 2)
	{
    
      
        supply_ll[0] = 0.0;
		supply_ll[1] = 2 mA;
        supply_ll[2] = 8 mA;
        supply_ll[4] = 9 mA;
        supply_ll[4] = 5 mA;
    
        supply_ul[0] = 100.0 uA;
        supply_ul[1] = 8 mA;
        supply_ul[2] = 17.0 mA;
        supply_ul[3] = 30.0 mA;
        supply_ul[4] = 20.0 mA;
 
	}
    else if( target_index == 4)
	{
		supply_ll[0] = 0.0;
        supply_ll[1] = 2 mA;
        supply_ll[2] = 8 mA;
        supply_ll[3] = 10 mA;
        supply_ll[4] = 1 mA;
    
        supply_ul[0] = 100.0 uA;
        supply_ul[1] = 8 mA;
        supply_ul[2] = 17.0 mA;
        supply_ul[3] = 30.0 mA;
        supply_ul[4] = 8.0 mA;
   
	}
    
        
    vi->SetVoltage("ALL_SUPPLIES",vdd,100 mA,-100 mA);
    vi->SetVoltage("VDD_MSM",vdd,100 mA,-100 mA);
    
    ArrayZero(time_array,ARRAY_SIZE);          
    Set_registers("cell_ps");
	       
    ddp->SetUserPinControl("TX_ON",DDP_DATA_HIGH);
 
	vi->Connect("VCNTL",VI_REMOTE);
	vi->SetVoltage("VCNTL",0.0,300 mA,-300 mA);

    rf16->SetManualBandwidth(LO_OFFSET,SAMPLE_RATE,RF16_1MHZ_BPF,tone_bin,ARRAY_SIZE); // high side lo creates spectral inversion at IF
    
    level = pout_target + 16.0;
	rf16->MeasureQBoxSetup(CELL_PORT,QBOX_THRU,level,CELL_CARRIER_FREQ ,RF16_USER_BW);

    if (target_index == MAX_POUT_TARGETS-1)
	{
       	ddp->PatternCurrent(tester->GetFilePath("Patterns\\SINE_19200Hz_reduced.do",buf));
	  	ddp->BurstEnableAt("Start_SINE1");
      
        
        Search_Setup(BINARY_SEARCH,cell_vctrl_hi[1,target_index],cell_vctrl_lo[1,target_index],double(pout_target),double(cell_pout_target_tolerance[target_index]),16,+1,LastValidForceValues[1][target_index]);
        while(! SearchDone)
		{
            vi->SetVoltage("VCNTL",ForceValues[ThisIteration],5 mA,-5 mA);
		
			tester->WaitmSec(2);       
            MeasureValues[ThisIteration][1] = rf16->MeasureQBox(time_array);
            if( false)
			{
                dig->Start("Dgtzr",0,1024);
                dig->ReadWaveform("DGtzr",0,1024,time_array);
     			Pwrfft (1024, TRUE, freq_array ,freq_array);

                for( k = 1; k < 513; k++)
				{
                    freq_array[k] = 10.0*log10(freq_array[k]+1.0e-15);
                }
                freq_array[0] = freq_array[1];
            }
            SearchEval(MeasureValues[ThisIteration][1]);
        }

        mMeasureValues = MeasureValues[ThisIteration][1];
        mForceValues = ForceValues[ThisIteration];
        mPercentFS =  (mForceValues/2.85 V)*100.0;
        rated_pout_vcntrl[1][target_index] = ForceValues[ThisIteration];
        iterationsPerSearch[1][target_index] = ThisIteration;
        if (ThisIteration < 16)
		{
            LastValidForceValues[1][target_index] = ForceValues[ThisIteration];  // remember good measurements for next search
        }
        
    	tester->DLog("VCNTL CELL_rated_out",mForceValues);
		tester->DLog("VCNTL CELL_rated_out %",mPercentFS);
 		tester->DLog(AUTONUM,"Pout CELL_rated_out",mMeasureValues,pout_target-cell_pout_target_tolerance[target_index],pout_target+cell_pout_target_tolerance[target_index],U_dBm);
            
        rf16->MeasureQBoxSetup(CELL_PORT,QBOX_THRU,level,CELL_CARRIER_FREQ - 19.2 KHz ,RF16_3KHZ_BW);
        vi->SetVoltage("VCNTL",0.03*2.85 V,5 mA,-5 mA);
		tester->WaitmSec(2);       
        min_power = rf16->MeasureQBox(time_array);
 		tester->DLog("CELL Pout at 3% Vctrl",min_power);


  // IddMinPoutDelta Test. This is the new test added
        vi->SetVoltage("ALL_SUPPLIES",2.95 V,100 mA,-100 mA);
        vi->SetVoltage("VDD_RFBIAS",2.95 V,5 mA,-5 mA);
		tester->WaitmSec(5);       
        idd_rf1 = vi->MeasureAverageCurrent("VDD_RFBIAS",10,5.1e-6);
	    vi->SetVoltage("ALL_SUPPLIES",3.15 V,100 mA,-100 mA);
        vi->SetVoltage("VDD_RFBIAS",3.15 V,5 mA,-5 mA);
		tester->WaitmSec(5);       
        idd_rf2 = vi->MeasureAverageCurrent("VDD_RFBIAS",10,5.1e-6);
        result = idd_rf2 - idd_rf1;
 		tester->DLog("IddMinpoutDelta",result);
        vi->SetVoltage("ALL_SUPPLIES",vdd,100 mA,-100 mA);

	}
    else
	{
        ddp->PatternCurrent(tester->GetFilePath("Patterns\\SINE_19200Hz.do",buf));
	  	ddp->BurstEnableAt("Start_SINE1");
            
        vi->SetVoltage("VCNTL",rated_pout_vcntrl[1][target_index],5 mA,-5 mA);
       	pattern_running = ddp->BurstInProgress();
		while (pattern_running )
		{
  			pattern_running = ddp->BurstInProgress();
		}
	    tester->WaitmSec(5);       
        fundamental_power = rf16->MeasureQBox(time_array);
        
    }        
  
    if ( target_index > 0 ) // Don't need to do Carrier/Image Suppression for 8dBm
	{

		Pwrfft (1024, TRUE, time_array ,freq_array);

		carrier_sup = 10.0*log10((freq_array[lsb_bin]/(freq_array[car_bin]+1.0e-10)) + 1.0e-10);
		sb_sup = 10.0*log10((freq_array[lsb_bin]/(freq_array[usb_bin]+1.0e-10)) + 1.0e-10);
		comp_sup = 10.0*log10((freq_array[car_bin]+freq_array[usb_bin])/freq_array[lsb_bin]);
  
    
		if( target_index == 4)
		{
			tester->DLog(AUTONUM,"CELL Carrier Supp",carrier_sup,-100.0 , -8.4,U_dB);
			tester->DLog(AUTONUM,"CELL Image Supp",sb_sup,-100.0 , -13.7,U_dB);
			tester->DLog(AUTONUM,"CELL Composite Supp",comp_sup,-100.0 , -10.0,U_dB);
		}
		else
		{
			tester->DLog(AUTONUM,"CELL Carrier Supp",carrier_sup,-100.0 , -29.0,U_dB);
			tester->DLog(AUTONUM,"CELL Image Supp",sb_sup,-100.0 , -29.0,U_dB);
			tester->DLog(AUTONUM,"CELL Composite Supp",comp_sup,-100.0 , -30.0,U_dB);
	   }
    }

    if (target_index == 1)
	{
		rf16->MeasureQBoxSetup(CELL_PORT,QBOX_THRU,level,1338.432 MHz ,RF16_3KHZ_BW);
		tester->WaitmSec(10);       
        scale = rf16->GetQBoxMeasureCalFactor();
		if_factor = rf16->GetCalFactor(RF16_PORT8);
        LoPower = rf16->MeasureQBox(time_array);

        mLoLeakage = cell_pout_targets[target_index] - LoPower;
     	tester->DLog(AUTONUM,"CELL LO Leakage",mLoLeakage,-100.0 , -30.0,U_dB);
  
   		rf16->MeasureQBoxSetup(CELL_PORT,QBOX_THRU,level,2.0*(CELL_CARRIER_FREQ - 19.2 KHz) ,RF16_3KHZ_BW);
		tester->WaitmSec(10);       
        harmPower[0] = rf16->MeasureQBox(time_array);

 	 	rf16->MeasureQBoxSetup(CELL_PORT,QBOX_THRU,level,3.0*(CELL_CARRIER_FREQ - 19.2 KHz) ,RF16_3KHZ_BW);
		tester->WaitmSec(10);       
	    harmPower[1] = rf16->MeasureQBox(time_array);
    
        m2harmRejection = fundamental_power - harmPower[0];  
        m3harmRejection = fundamental_power - harmPower[1];  
    	tester->DLog("CELL 2nd Harmonic Rejection",m2harmRejection);
		tester->DLog("CELL 3rd Harmonic Rejection",m3harmRejection);
       
    }

    ddp->SetCPUFlag(DDP_CPU_FLAG_C1);
   	pattern_running = ddp->BurstInProgress();
    while (pattern_running )
	{
  		pattern_running = ddp->BurstInProgress();
    }

   
    if( target_index == 4)
	{
         
        vi->SetVoltage(SLOT1, 1,vdd,1 mA,-1 mA);
		vi->SetVoltage("VCNTL",mForceValues,5 mA,-5 mA);

        //open ovi chan 11 cbit
        vi->SetCBits(SLOT20,3,VI_RELAY_OPEN);
		ddp->SetRef("SBI_DATA",DDP_IOH, 0 mA);
		ddp->SetRef("SBI_DATA",DDP_IOL, 0 mA);
        Set_registers("cell_idd_setup");
    
        ddp->PatternCurrent(tester->GetFilePath("Patterns\\SINE_19200Hz_reduced.do",buf));
	 	ddp->BurstEnableAt("Start_SINE1");
		tester->WaitmSec(5); 
		
		vi->MeasureAverageCurrent("ALL_SUPPLIES",20,5.1e-6);
            
        idd_unit[0] = U_uA;
        idd_unit[1] = U_mA;
        idd_unit[2] = U_mA;
        idd_unit[3] = U_mA;
        idd_unit[4] = U_mA;


		PinGroupDLogLimits("Supply Current","ALL_SUPPLIES", supply_results,supply_ll,supply_ul, idd_unit);
		total_current = 0;
		for ( i = 0; i < 5; i ++)
		{
			total_current += supply_results[i];
		}
		tester->DLog("IDD CELL SUM m80dBm",total_current);
		
		vi->SetVoltage(SLOT1, 1,vdd,10 mA,-10 mA);
	
		ddp->SetCPUFlag(DDP_CPU_FLAG_C1);
   		pattern_running = ddp->BurstInProgress();
		while (pattern_running )
		{
  			pattern_running = ddp->BurstInProgress();
		}
	       
    }        

}

