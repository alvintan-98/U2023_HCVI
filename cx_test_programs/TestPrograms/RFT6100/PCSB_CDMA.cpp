// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "StdAfx.h"
#include "TestExecApi.h"
#include "RFT6100.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern "C" TESTAPP_API void PCSB_CDMA() 
{   // 
//{ TestScape Parameters Auto Generated
    double vdd = GetParmFloat ("VDD");
	double pout_target = GetParmFloat ("pout_target");
    BOOL measure_pmax_pmin = GetParmBool ("measure_pmax_pmin");
 //} TestScape Parameters

// Start writing your test function here.
    float TCXO_power = -10 dBm;
    float vcntl_increment;
    float vcntl_voltage, vcntrl_target;
    double target[3];
	char buf[256];
    float channel_power_dbc[4];
    float pcsb_pmax_logamp,pcsb_pmax_dig,noise_pwr_dbm_per_hz;   
    short k,target_index;
    BOOL  measure_acpr ,pattern_running;   
    CString idd_comments[5];
    STI_UNITS idd_unit[5];
    
    float mForceValues,mPercentFS;
    float mMeasureValues;
    float acpr1, acpr2, acpr3, acpr4, noise_pwr_dbm_per_hzm;
    double supply_results[5], total_current;
    double supply_ul[5], supply_ll[5];
    
    for( k = 0; k < MAX_POUT_TARGETS; k++)
	{
        if( floor(pout_target+0.5) == floor(pcsa_pout_targets[k]+0.5))
		{
            vcntrl_target = (pcsb_vctrl_hi[k]*0.75);
			target_index = k;
            break;
        }
    }

    idd_unit[0] = U_uA;
    idd_unit[1] = U_mA;
    idd_unit[2] = U_mA;
    idd_unit[3] = U_mA;
    idd_unit[4] = U_mA;
    
    
    if( target_index == 0)
	{    
      
		supply_ll[0] = 10 uA;
        supply_ll[1] = 2.6 mA;
        supply_ll[2] = 7 mA;
        supply_ll[3] = 10 mA;
        supply_ll[4] = 23 mA;
    
        supply_ul[0] = 100.0 uA;
        supply_ul[1] = 8.6 mA;
        supply_ul[2] = 17.0 mA;
        supply_ul[3] = 30.0 mA;
        supply_ul[4] = 50.0 mA;
       
    }    
    else if( target_index == 1)
	{
    
		supply_ll[0] = 10 uA;
        supply_ll[1] = 2.6 mA;
        supply_ll[2] = 7 mA;
        supply_ll[3] = 10 mA;
        supply_ll[4] = 10 mA;
    
        supply_ul[0] = 100.0 uA;
        supply_ul[1] = 8.6 mA;
        supply_ul[2] = 17.0 mA;
        supply_ul[3] = 30.0 mA;
        supply_ul[4] = 30.0 mA;
         
    }    
    else if( target_index == 2)
	{

        supply_ll[0] = 10 uA;
        supply_ll[1] = 2.6 mA;
        supply_ll[2] = 7 mA;
        supply_ll[3] = 8 mA;
        supply_ll[4] = 5 mA;
    
        supply_ul[0] = 100.0 uA;
        supply_ul[1] = 8.6 mA;
        supply_ul[2] = 17.0 mA;
        supply_ul[3] = 28.0 mA;
        supply_ul[4] = 20.0 mA;   
	}
    
    
    measure_acpr = false;
    vcntl_voltage = 0.0;
    vcntl_increment = vdd * 0.05;
           
    vi->SetVoltage("ALL_SUPPLIES",vdd,100 mA,-100 mA);
    vi->SetVoltage("VDD_MSM",vdd,10 mA,-10 mA);

    Set_registers("pcsa_ps"); 
	ddp->SetUserPinControl("TX_ON",DDP_DATA_HIGH);
 
	vi->Connect("VCNTL",VI_REMOTE);
	vi->SetVoltage("VCNTL",0.0,300 mA,-300 mA);


    ddp->PatternCurrent(tester->GetFilePath("Patterns\\CDMA.do",buf));
	ddp->BurstEnableAt("Start_CDMA");

    
   if((Round(pout_target) == Round(pcsa_pout_targets[0]+0.5)) || (floor(pout_target+0.5) == Round(pcsa_pout_targets[1])))
	{
        measure_acpr = true;
	}
    
    if( !log_amp_calibrated_pcs_b || ! servo_using_log_amp)
	{
        if( servo_using_log_amp )
		{  // need to widen window of first search to obtain transfer function of log amp
            Search_Setup(BINARY_SEARCH,pcsb_vctrl_hi[1,target_index],pcsb_vctrl_lo[1,target_index]/1.414,double(pcsb_pout_targets[target_index]),double(pcs_pout_target_tolerance[target_index]),16,+1,LastValidForceValues[3][target_index]);
        }
		else
        {
			Search_Setup(BINARY_SEARCH,pcsb_vctrl_hi[1,target_index],pcsb_vctrl_lo[1,target_index],double(pcsb_pout_targets[target_index]),double(pcs_pout_target_tolerance[target_index]),16,+1,LastValidForceValues[3][target_index]);        
        }
	}
    else
    {
		// log amp has a transfer function and we need to convert the target value and tolerance to equivalent dc measurements
        target[2] = double(pcsb_pout_targets[target_index])*cdma_volt_per_db[2][2][target_index] + cdma_volt_per_db[2][1][target_index];
        target[1] = target[2] - (cdma_volt_per_db[3][2][target_index])*double(pcs_pout_target_tolerance[target_index]);
        target[3] = target[2] + cdma_volt_per_db[3][2][target_index]*double(pcs_pout_target_tolerance[target_index]);
        Search_Setup(SLOPE_SEARCH,pcsb_vctrl_hi[1,target_index],pcsb_vctrl_lo[1,target_index],target[2],abs(cdma_volt_per_db[3][2][target_index])*double(pcs_pout_target_tolerance[target_index]),16,+1,LastValidForceValues[3][target_index]);
    }
	
	    
    while(! SearchDone)// set up new control voltage here    
	{
       	vi->SetVoltage("VCNTL",ForceValues [ThisIteration],5 mA,-5 mA);
		tester->WaitmSec(2);       
        Qbox_Measure_Modulated_Power(PCSB_PORT, pcsb_pout_targets[target_index]+6.0,PCS_CARRIER_FREQ,&MeasureValues[ThisIteration][1],&MeasureValues[ThisIteration][2]);
        if(! log_amp_calibrated_pcs_a || ! servo_using_log_amp)
		{               
            SearchEval(MeasureValues[ThisIteration][1]);
            mMeasureValues = MeasureValues[ThisIteration][1];
            if(SearchDone && servo_using_log_amp && ThisIteration>2)
			{
                log_amp_cal_flag_pcs_a[target_index] = true;             
                // use search data to derive a linear fit for the last 3 data points 
                // This technique uses least squares technique for fitting the data and essentially cramers rule to solve a 2x2 system of equations
                Calculate_Logamp_Transfer_Function(PCSB_PORT,target_index);

            }
		}
        else
        {
			SearchEval(MeasureValues[ThisIteration][2]);
            mMeasureValues = float((double(MeasureValues[ThisIteration][2]) - cdma_volt_per_db[3][1][target_index])/cdma_volt_per_db[3][2][target_index]);        
        }
	}
    mForceValues = ForceValues[ThisIteration];
    mPercentFS = (mForceValues/2.85 V)*100.0;
    rated_pout_vcntrl[2][target_index] = ForceValues[ThisIteration];
    if( ThisIteration < 16)
	{
        LastValidForceValues[3][target_index] = ForceValues[ThisIteration];
    }
    iterationsPerSearch[3][target_index] = ThisIteration;
    
    if(target_index == 0)
	{
        tester->DLog("VCNTL PCSB_rated_out",mForceValues);
		tester->DLog(AUTONUM,"VCNTL PCSB_rated_out %",mPercentFS,50.0, 100.0,U_PERCENT);
		tester->DLog(AUTONUM,"Pout PCSB_rated_out",mMeasureValues,pout_target-pcs_pout_target_tolerance[target_index],  pout_target+pcs_pout_target_tolerance[target_index],U_dBm);
   }
	else if ( target_index ==1)
	{
        tester->DLog("VCNTL PCSB_rated_out",mForceValues);
		tester->DLog(AUTONUM,"VCNTL PCSB_rated_out %",mPercentFS,50.0, 90.0,U_PERCENT);
		tester->DLog(AUTONUM,"Pout PCSB_rated_out",mMeasureValues,pout_target-pcs_pout_target_tolerance[target_index],  pout_target+pcs_pout_target_tolerance[target_index],U_dBm);
    }
	else if (target_index == 2)
	{
         tester->DLog("VCNTL PCSB_rated_out",mForceValues);
		tester->DLog(AUTONUM,"VCNTL PCSB_rated_out %",mPercentFS,50.0, 80.0,U_PERCENT);
		tester->DLog(AUTONUM,"Pout PCSB_rated_out",mMeasureValues,pout_target-pcs_pout_target_tolerance[target_index],  pout_target+pcs_pout_target_tolerance[target_index],U_dBm);
    }

   	ddp->SetCPUFlag(DDP_CPU_FLAG_C1);
   	pattern_running = ddp->BurstInProgress();
    while (pattern_running )
	{
  		pattern_running = ddp->BurstInProgress();
    }

  	ddp->PatternCurrent(tester->GetFilePath("Patterns\\CDMA_Qualcomm.do",buf));
 	ddp->BurstEnableAt("Start_CDMA");
   	pattern_running = ddp->BurstInProgress();  
	if( measure_acpr)
	{
		Qbox_Measure_Adj_Channel_Power(PCSB_PORT , pcsb_pout_targets[target_index] ,PCS_CARRIER_FREQ, channel_power_dbc);    
		acpr1 = channel_power_dbc[0];
		acpr2 = channel_power_dbc[1];
		acpr3 = channel_power_dbc[2];
		acpr4 = channel_power_dbc[3];
    
		if( target_index == 0)
		{
			tester->DLog(AUTONUM,"PCSB ACPR1 Lower",acpr3,33.32,70.0,U_dBc);
			tester->DLog(AUTONUM,"PCSB ACPR1 Upper",acpr2,34.29,70.0,U_dBc);
			tester->DLog(AUTONUM,"PCSB ACPR2 Lower",acpr4,48.61,70.0,U_dBc);
			tester->DLog(AUTONUM,"PCSB ACPR2 Upper",acpr1,47.97,70.0,U_dBc);
		}
		else if (target_index == 1)
		{
			tester->DLog(AUTONUM,"PCSB ACPR1 Lower",acpr3,34.57,70.0,U_dBc);
			tester->DLog(AUTONUM,"PCSB ACPR1 Upper",acpr2,34.75,70.0,U_dBc);
			tester->DLog(AUTONUM,"PCSB ACPR2 Lower",acpr4,48.31,70.0,U_dBc);
			tester->DLog(AUTONUM,"PCSB ACPR2 Upper",acpr1,48.24,70.0,U_dBc);
		}
        
	 }
	ddp->SetCPUFlag(DDP_CPU_FLAG_C1);
	pattern_running = ddp->BurstInProgress();
	while (pattern_running )
	{
  		pattern_running = ddp->BurstInProgress();
	}
    ddp->PatternCurrent(tester->GetFilePath("Patterns\\CDMA.do",buf));
	ddp->BurstEnableAt("Start_CDMA");

	if (target_index == 0)
	{
		vi->SetVoltage("VCNTL",0.95*vdd,5 mA,-5 mA);
		tester->WaitmSec(2);       
		if (servo_using_log_amp)
		{
			servo_using_log_amp = false;
		     Qbox_Measure_Modulated_Power(PCSB_PORT,16.0,PCS_CARRIER_FREQ,&pcsb_pmax_dig,&pcsb_pmax_logamp);
			 servo_using_log_amp = true;
		}
		else
		{
			Qbox_Measure_Modulated_Power(PCSB_PORT,16.0,PCS_CARRIER_FREQ,&pcsb_pmax_dig,&pcsb_pmax_logamp);
		}         
		 tester->DLog("PCSB Max Modulated Power",pcsb_pmax_dig);
	
		vi->SetVoltage("VCNTL",mForceValues,5 mA,-5 mA);
		tester->WaitmSec(2);       
       


        Qbox_Measure_Rx_Channel_Noise(PCSB_PORT, PCS_CARRIER_FREQ,PCS_RX_NOISE_OFFSET,&noise_pwr_dbm_per_hz);
        noise_pwr_dbm_per_hzm = noise_pwr_dbm_per_hz;
   		tester->DLog("PCSA RX Noise",noise_pwr_dbm_per_hzm);

	}
    
   	ddp->SetCPUFlag(DDP_CPU_FLAG_C1);
   	pattern_running = ddp->BurstInProgress();
	while (pattern_running )
	{
  		pattern_running = ddp->BurstInProgress();
	}
        
    vi->SetVoltage("VDD_MSM", vdd,1 mA ,-1 mA);
    vi->SetVoltage("VCNTL",mForceValues,5 mA,-5 mA);
 //   open ovi chan 11 cbit
    vi->SetCBits(SLOT20,3,VI_RELAY_OPEN);
 	ddp->SetRef("SBI_DATA",DDP_IOH, 0 mA);
	ddp->SetRef("SBI_DATA",DDP_IOL, 0 mA);
    Set_registers("pcsb_idd_setup");
	pattern_running = ddp->BurstInProgress();
	while (pattern_running )
	{
  		pattern_running = ddp->BurstInProgress();
	}
    ddp->PatternCurrent(tester->GetFilePath("Patterns\\CDMA.do",buf));
 	ddp->BurstEnableAt("Start_CDMA");
	tester->WaitmSec(5); 
	
	ViMeasureAverageCurrent("ALL_SUPPLIES", 20,5.1e-6, supply_results);

	PinGroupDLogLimits("Current","ALL_SUPPLIES", supply_results,supply_ll,supply_ul, idd_unit);


	total_current = 0;
	for (int i = 0 ; i < 5 ; i++)
	{
		total_current += supply_results[i];
	}

    if (Round(pout_target) == 10)
	{
		tester->DLog(AUTONUM,"IDD PCSB SUM 10dBm",total_current,60.0 mA,93.0 mA,U_mA);
    }
	else if (Round(pout_target) == 0)
	{
 		tester->DLog(AUTONUM,"IDD PCSB SUM 0dBm",total_current,40.0 mA,70.0 mA,U_mA);
    }
	else if (Round(pout_target) == -30)
	{
  		tester->DLog(AUTONUM,"IDD PCSB SUM m30dBm",total_current,30.0 mA,60.0 mA,U_mA);
    }
	
	vi->SetVoltage("VDD_MSM", vdd,10 mA ,-10 mA);

  	ddp->SetCPUFlag(DDP_CPU_FLAG_C1);
   	pattern_running = ddp->BurstInProgress();
	while (pattern_running )
	{
  		pattern_running = ddp->BurstInProgress();
	}

}

 