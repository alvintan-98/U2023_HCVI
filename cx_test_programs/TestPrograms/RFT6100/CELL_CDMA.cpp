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

extern "C" TESTAPP_API void CELL_CDMA() 
{   // 
//{ TestScape Parameters Auto Generated
	double vdd = GetParmFloat ("VDD");
    double pout_target = GetParmFloat ("pout_target");
    BOOL measure_pmax_pmin = GetParmBool ("measure_pmax_pmin");
 //} TestScape Parameters

// Start writing your test function here.

    float TCXO_power = -10 dBm;
    float cell_pmax_dig,cell_pmax_logamp;  
    float vcntl_increment;
    float vcntl_voltage, vcntrl_target;
    double target[3];

    float channel_power_dbc[4];
    float noise_pwr_dbm_per_hz;   
    short k,target_index;
    BOOL  measure_acpr, pattern_running;    
    CString idd_comments[5];
    STI_UNITS idd_unit[5];
    
    float mForceValues,mPercentFS;
    float mMeasureValues;
    float acpr1, acpr2, acpr3, acpr4, cell_pmax_digm, noise_pwr_dbm_per_hzm;
    double supply_results[5], total_current;
    double supply_ul[5], supply_ll[5];
    char buf[256];


    for( k = 0; k < MAX_POUT_TARGETS; k++)
	{
        if( Round(pout_target) == Round(cell_pout_targets[k]))
		{
			vcntrl_target = (cell_vctrl_hi[k]*0.75);
            target_index = k;
            break;
        }
    }

    idd_comments[0] = "IDDD Current";
    idd_comments[1] = "IDDRXPLL Current";
    idd_comments[2] = "IDDTXPLL Current";
    idd_comments[3] = "IDDA Current";
    idd_comments[4] = "IDDRF Current";
    
    idd_unit[0] = U_uA;
    idd_unit[1] = U_uA;
    idd_unit[2] = U_uA;
    idd_unit[3] = U_uA;
    idd_unit[4] = U_uA;
    
    if(target_index == 0)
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
        
    else if(target_index == 1)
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
    else if ( target_index == 2)
	{
    
		supply_ll[0] = 0.0;
        supply_ll[1] = 2 mA;
        supply_ll[2] = 8 mA;
        supply_ll[3] = 9 mA;
        supply_ll[4] = 5 mA;
    
        supply_ul[0] = 100.0 uA;
        supply_ul[1] = 8 mA;
        supply_ul[2] = 17.0 mA;
        supply_ul[3] = 30.0 mA;
        supply_ul[4] = 20.0 mA;

	}
   
	vi->SetVoltage("ALL_SUPPLIES",vdd,100 mA,-100 mA);
 	vi->SetVoltage("VDD_MSM",vdd,10 mA,-10 mA);
    measure_acpr = false;
    vcntl_voltage = 0.0;
    vcntl_increment = vdd * 0.05;
           
  
    Set_registers("cell_ps");  
    ddp->SetUserPinControl("TX_ON",DDP_DATA_HIGH);
  
   	vi->Connect("VCNTL",VI_REMOTE);
	vi->SetVoltage("VCNTL",0.0,300 mA,-300 mA);

   	ddp->PatternCurrent(tester->GetFilePath("Patterns\\CDMA.do",buf));
 	ddp->BurstEnableAt("Start_CDMA");
  
	pattern_running = ddp->BurstInProgress();
    if( (Round(pout_target) == Round(cell_pout_targets[0])) || (Round(pout_target) == Round(cell_pout_targets[1])))
	{
        measure_acpr = true;
    }
        
    if(!log_amp_calibrated_cell || !servo_using_log_amp)
	{
        if( servo_using_log_amp)
		{  // need to widen window of first search to obtain transfer function of log amp
            Search_Setup(BINARY_SEARCH,cell_vctrl_hi[1,target_index],cell_vctrl_lo[1,target_index]/1.414,double(cell_pout_targets[target_index]),double(cell_pout_target_tolerance[target_index]),16,+1,LastValidForceValues[1][target_index]);
        }
		else
        {
			Search_Setup(BINARY_SEARCH,cell_vctrl_hi[1,target_index],cell_vctrl_lo[1,target_index],double(cell_pout_targets[target_index]),double(cell_pout_target_tolerance[target_index]),16,+1,LastValidForceValues[1][target_index]);        
        }
    }
	else
    {
		// log amp has a transfer function and we need to convert the target value and tolerance to equivalent dc measurements
        target[2] = double(cell_pout_targets[target_index])*cdma_volt_per_db[1][2][target_index] + cdma_volt_per_db[1][1][target_index];
        target[1] = target[2] - (cdma_volt_per_db[1][2][target_index])*double(cell_pout_target_tolerance[target_index]);
        target[3] = target[2] + cdma_volt_per_db[1][2][target_index]*double(cell_pout_target_tolerance[target_index]);
        Search_Setup(SLOPE_SEARCH,cell_vctrl_hi[target_index],cell_vctrl_lo[target_index],target[2],abs(cdma_volt_per_db[1][2][target_index])*double(cell_pout_target_tolerance[target_index]),16,+1,LastValidForceValues[1][target_index]);
    }
    
    while(! SearchDone)
	{
	// set up new control voltage here    
        vi->SetVoltage("VCNTL",ForceValues [ThisIteration], 5 mA,-5 mA);
        tester->WaitmSec(2);
        
        Qbox_Measure_Modulated_Power(CELL_PORT, cell_pout_targets[target_index]+8.0,CELL_CARRIER_FREQ,&MeasureValues[ThisIteration][1],&MeasureValues[ThisIteration][2]);        
        if( !log_amp_calibrated_cell || !servo_using_log_amp)
		{               
            SearchEval(MeasureValues[ThisIteration][1]);
            mMeasureValues = MeasureValues[ThisIteration][1];
            if( SearchDone && servo_using_log_amp && (ThisIteration>2))
			{
                log_amp_cal_flag_cell[target_index] = true;   
                Calculate_Logamp_Transfer_Function(CELL_PORT,target_index);     
            }
        }
		else
        {
			SearchEval(MeasureValues[ThisIteration][2]);
            mMeasureValues = float((double(MeasureValues[ThisIteration][2]) - cdma_volt_per_db[1][1][target_index])/cdma_volt_per_db[1][2][target_index]);        
        }
    }
    mForceValues = ForceValues[ThisIteration];
    mPercentFS =  (mForceValues/2.85 V)*100.0;
    if (ThisIteration < 16)
	{
        LastValidForceValues[1][target_index] = ForceValues[ThisIteration];
    }
    rated_pout_vcntrl[1][target_index] = ForceValues[ThisIteration];
    iterationsPerSearch[1][target_index] = ThisIteration;
   
    if( target_index == 0)
	{
		tester->DLog("CELL_rated_out",mForceValues);
		tester->DLog(AUTONUM,"CELL_rated_out %",mPercentFS,60.0,100.00,U_PERCENT);
 		tester->DLog(AUTONUM,"Pout CELL_rated_out",mMeasureValues,cell_pout_targets[target_index]-cell_pout_target_tolerance[target_index],cell_pout_targets[target_index]+cell_pout_target_tolerance[target_index],U_dBm);
    }
	else if( target_index == 1)
	{
		tester->DLog("CELL_rated_out",mForceValues);
		tester->DLog(AUTONUM,"CELL_rated_out %",mPercentFS,50.0,95.00,U_PERCENT);
 		tester->DLog(AUTONUM,"Pout CELL_rated_out",mMeasureValues,cell_pout_targets[target_index]-cell_pout_target_tolerance[target_index],cell_pout_targets[target_index]+cell_pout_target_tolerance[target_index],U_dBm);
    }
	else if( target_index == 2)
	{
  		tester->DLog("CELL_rated_out",mForceValues);
		tester->DLog(AUTONUM,"CELL_rated_out %",mPercentFS,25.0,80.00,U_PERCENT);
 		tester->DLog(AUTONUM,"Pout CELL_rated_out",mMeasureValues,cell_pout_targets[target_index]-cell_pout_target_tolerance[target_index],cell_pout_targets[target_index]+cell_pout_target_tolerance[target_index],U_dBm);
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
 
 
if (measure_acpr)
{
    Qbox_Measure_Adj_Channel_Power(CELL_PORT , cell_pout_targets[target_index] ,CELL_CARRIER_FREQ, channel_power_dbc);    
    acpr1 = channel_power_dbc[0];
    acpr2 = channel_power_dbc[1];
    acpr3 = channel_power_dbc[2];
    acpr4 = channel_power_dbc[3];
    
    if (target_index == 0)
	{
		tester->DLog(AUTONUM,"CELL ACPR1 Lower",acpr3,33.97 ,70.00,U_dBc);
		tester->DLog(AUTONUM,"CELL ACPR1 Upper",acpr2,33.82 ,70.00,U_dBc);
		tester->DLog(AUTONUM,"CELL ACPR2 Lower",acpr4,47.39 ,70.00,U_dBc);
		tester->DLog(AUTONUM,"CELL ACPR2 Upper",acpr1,47.63 ,70.00,U_dBc);
    }
	else if (target_index == 1)
	{
  		tester->DLog(AUTONUM,"CELL ACPR1 Lower",acpr3,34.00 ,70.00,U_dBc);
		tester->DLog(AUTONUM,"CELL ACPR1 Upper",acpr2,34.00 ,70.00,U_dBc);
		tester->DLog(AUTONUM,"CELL ACPR2 Lower",acpr4,47.4 ,70.00,U_dBc);
		tester->DLog(AUTONUM,"CELL ACPR2 Upper",acpr1,47.45 ,70.00,U_dBc);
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
   	pattern_running = ddp->BurstInProgress();
 
if (target_index == 0)
{
// Setup for max modulated power measurement
    vi->SetVoltage("VCNTL", 0.95*vdd,5 mA ,-5 mA);
    tester->WaitmSec(2);
    if( servo_using_log_amp)
	{
         servo_using_log_amp = false;
         Qbox_Measure_Modulated_Power(CELL_PORT,cell_pout_targets[1]+8.0,CELL_CARRIER_FREQ,&cell_pmax_dig,&cell_pmax_logamp);
         servo_using_log_amp = true;
         cell_pmax_digm = cell_pmax_dig;

	}
	else
    {
	     Qbox_Measure_Modulated_Power(CELL_PORT,cell_pout_targets[1]+8.0,CELL_CARRIER_FREQ,&cell_pmax_dig,&cell_pmax_logamp);
         cell_pmax_digm = cell_pmax_dig;
    }         
    cell_pmax_digm = cell_pmax_dig;
	tester->DLog("CELL Max Modulated Power",cell_pmax_digm);

    vi->SetVoltage("VCNTL", mForceValues,5 mA ,-5 mA);
    tester->WaitmSec(2);

	Qbox_Measure_Rx_Channel_Noise(CELL_PORT, CELL_CARRIER_FREQ,CELL_RX_NOISE_OFFSET,&noise_pwr_dbm_per_hz);    
    noise_pwr_dbm_per_hzm = noise_pwr_dbm_per_hz;
 	tester->DLog("CELL RX Noise",noise_pwr_dbm_per_hzm);

	ddp->SetCPUFlag(DDP_CPU_FLAG_C1);
   	pattern_running = ddp->BurstInProgress();
    while (pattern_running )
	{
  		pattern_running = ddp->BurstInProgress();
    }
   
      vi->SetVoltage("VCNTL", rated_pout_vcntrl[4][1],5 mA ,-5 mA);
    tester->WaitmSec(2);
       
  	ddp->PatternCurrent(tester->GetFilePath("Patterns\\SINE_19200Hz.do",buf));
 	ddp->BurstEnableAt("Start_SINE1");
	pattern_running = ddp->BurstInProgress();

    Qbox_Measure_Rx_Channel_Noise(CELL_PORT, CELL_CARRIER_FREQ,CELL_RX_NOISE_OFFSET,&noise_pwr_dbm_per_hz);    
    noise_pwr_dbm_per_hzm = noise_pwr_dbm_per_hz;
  	tester->DLog("FM RX Noise",noise_pwr_dbm_per_hzm);

}

   	ddp->SetCPUFlag(DDP_CPU_FLAG_C1);
   	pattern_running = ddp->BurstInProgress();
    while (pattern_running )
	{
  		pattern_running = ddp->BurstInProgress();
    }
        
    vi->SetVoltage("VDD_MSM", vdd,1 mA ,-1 mA);
    vi->SetVoltage("VCNTL", mForceValues,5 mA ,-5 mA);
    tester->WaitmSec(2);

 //	open ovi chan 11 cbit
    vi->SetCBits(SLOT20,3,VI_RELAY_OPEN);
	ddp->SetRef("SBI_DATA",DDP_IOH,0 mA);
  	ddp->SetRef("SBI_DATA",DDP_IOL,0 mA);
    Set_registers("cell_idd_setup");

  	ddp->PatternCurrent(tester->GetFilePath("Patterns\\CDMA.do",buf));
 	ddp->BurstEnableAt("Start_CDMA");
    tester->WaitmSec(5);
 
  	ViMeasureAverageCurrent("ALL_SUPPLIES",20,5.05e-6,supply_results);
    PinGroupDLogLimits("CELL Supply Current","ALL_SUPPLIES", supply_results,supply_ll,supply_ul,idd_unit);

	 for (int i = 0 ; i < 5; i++)
	 {
        total_current = supply_results[i];
	 }

	 if( target_index == 0)
	{
    	tester->DLog(AUTONUM,"IDD CELL SUM 8dBm",total_current,50.0,80.0,U_MA);
    }
	else if (target_index == 1)
	{
     	tester->DLog(AUTONUM,"IDD CELL SUM 0dBm",total_current,42.0,68.0,U_MA);
    }
	else if( target_index == 2)
	{
     	tester->DLog(AUTONUM,"IDD CELL SUM m20dBm",total_current,33.0,60.0,U_MA);
    }

    vi->SetVoltage("VDD_MSM", vdd,10 mA ,-10 mA);
	ddp->SetCPUFlag(DDP_CPU_FLAG_C1);
   	pattern_running = ddp->BurstInProgress();
    while (pattern_running )
	{
  		pattern_running = ddp->BurstInProgress();
    }

}

