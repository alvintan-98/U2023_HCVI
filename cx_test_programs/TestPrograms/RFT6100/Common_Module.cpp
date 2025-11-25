/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include "stdafx.h"
#include "TestExecApi.h"
#include "RFT6100.h"
// *************************************************************************************
//
//	5-12-03	cak	Common Module
//
// *************************************************************************************


static float test_results[MAX_TESTS][MAX_RUNS+1]; // first collumn contains testnumber
        
static float awg_ov[21];       
static float awg_pk[21];
static float dut_rin[21];
static float v_offset[21];
static float cell_pout_cal[21][2];
static float pcsa_pout_cal[21][2];
static float pcsb_pout_cal[21][2];
    
                            // row index 1 = CELL, 2 = PCSA, 3 = PCSB, 4 = FM, 5= IMT
float rated_pout_vcntrl[5][MAX_POUT_TARGETS];  // actual control voltages for the rate pout searches


int device_number,test_index;
float vctrl_current[1];  // need this to measure the bias current error of vctrl voltage
float vctrl_rin=2000.0;
float timer;
float run_time,my_timer;
float qcw_store[4096], icw_store[4096], qcdma_store[4096], icdma_store[4096];
float wcdma_pout_targets[MAX_POUT_TARGETS],wcdma_vctrl[MAX_POUT_TARGETS];
float pcsa_pout_targets[MAX_POUT_TARGETS],pcsa_vctrl_hi[MAX_POUT_TARGETS],pcsa_vctrl_lo[MAX_POUT_TARGETS];
float pcsb_pout_targets[MAX_POUT_TARGETS],pcsb_vctrl_hi[MAX_POUT_TARGETS],pcsb_vctrl_lo[MAX_POUT_TARGETS]; 
float pcs_pout_targets[MAX_POUT_TARGETS],pcs_vctrl[MAX_POUT_TARGETS][2]; // remember control voltages for each target PCSA and PCSB
float cell_pout_targets[MAX_POUT_TARGETS],cell_vctrl_hi[MAX_POUT_TARGETS],cell_vctrl_lo[MAX_POUT_TARGETS]; 
float fm_pout_targets[MAX_POUT_TARGETS],fm_vctrl_hi[MAX_POUT_TARGETS],fm_vctrl_lo[MAX_POUT_TARGETS]; 
BOOL  log_amp_cal_flag_cell[MAX_POUT_TARGETS],log_amp_cal_flag_pcs_a[MAX_POUT_TARGETS],log_amp_cal_flag_pcs_b[MAX_POUT_TARGETS],log_amp_cal_flag_wcdma[MAX_POUT_TARGETS];
float cell_pout[21];
float pcsa_pout[21];
float pcsb_pout[21];
float fm_pout_target_tolerance [MAX_POUT_TARGETS];
float cell_pout_target_tolerance [MAX_POUT_TARGETS];
float pcs_pout_target_tolerance  [MAX_POUT_TARGETS];
float imt_pout_target_tolerance  [MAX_POUT_TARGETS];
float total_time;  




/*
// Supplies, OVI
VDD_MSM = 1
VDD_SYNT = 2
VDD_RFTX = 3

ALL_SUPPLIES = [VDD_MSM, VDD_SYNT, VDD_RFTX]

// Device inputs, OVI
VCNTL      = 10
AWG_DC     = 17
AWG_DC2    = 5
OVI_INPUTS = [AWG_DC2, VCNTL, AWG_DC]

// Device outputs, OVI
I_P   = 4
TX_CP = 9
RX_CP = 12
IREF  = 15
ISET  = 16
OVI_OUTPUTS = [RX_CP, TX_CP, IREF, ISET, I_P]

// Digital Channel Definitions
SBI_CLOCK = 1 // Input
SBI_DATA  = 2 // I/O
SBI_STRB  = 3 // Input
LOCK_DET  = 4 // Output
TX_ON     = 5 // Input
TEST_PIN  = 6 // Input

ALL_DIGITAL_PINS = [1..6]
DIG_INPUTS       = [SBI_CLOCK, SBI_DATA, SBI_STRB, TX_ON, TEST_PIN]
DIG_OUTPUTS      = [LOCK_DET]
SBI_PINS         = [SBI_CLOCK, SBI_DATA, SBI_STRB]

// RF Port Asssignments
TCXO = 1
RFLO = 2
CELL = 4
PCSA = 4
PCSB = 6

*/


void Set_registers(char * pattern_start_label)
{

    BOOL pattern_running;
	char buf[256];
	ddp->PatternCurrent(tester->GetFilePath("Patterns\\ziftic_reg.do",buf));
 	ddp->SetPatternPinControl("SBI_PINS",DDP_DATA_HIGH);

	ddp->BurstEnableAt(pattern_start_label);

  	pattern_running = ddp->BurstInProgress();
    while (pattern_running )
	{
  		pattern_running = ddp->BurstInProgress();
    }

}


void Write_register(short reg, short data)
{


   BOOL pattern_running;
   
   unsigned short Sdata[1];
   char buf[256];         


	Sdata[0] = reg << 8;
	Sdata[0] = Sdata[0] | data;
	ddp->PatternCurrent(tester->GetFilePath("Patterns\\ziftic_reg.do",buf));

	ddp->SendLoad("SendArray",Sdata);
	ddp->SendEnable("SendArray");

	ddp->SetPatternPinControl("SBI_PINS",DDP_DATA_HIGH);
	ddp->SetPatternPinControl("SBI_PINS",DDP_DRIVER_ON);

	ddp->BurstEnableAt("wr_register");

	pattern_running = ddp->BurstInProgress();
	while (pattern_running )
	{
		pattern_running = ddp->BurstInProgress();
	}

     
}


double Measure_Leakage_Current(float vdd, char * pin_under_test)
{
	double result;

 	ddp->PMUSetMeasureI(pin_under_test,DDP_I_RANGE_10UA, 0 V);
    ddp->PinRelay(pin_under_test,DDP_PMU_CONNECT,DDP_RELAY_CLOSE);
	ddp->PMUSetMeasureI(pin_under_test,DDP_I_RANGE_10UA, 0.5*vdd);
  	tester->WaitmSec(3);
	ddp->PMUMeasure(pin_under_test,&result);
	ddp->PMUSetMeasureI(pin_under_test,DDP_I_RANGE_10UA, 0 V);
    ddp->PinRelay(pin_under_test,DDP_PMU_CONNECT,DDP_RELAY_OPEN);
    ddp->PinRelay(pin_under_test,DDP_DUT_CONNECT,DDP_RELAY_CLOSE);
	
    return result;
}


double Measure_RF_Freq(double freq_to_meas, char *digitizer_chan, QBOX_PORT rf_port)
{

	double freq;
    float freq_array[128];
    float time_array[128];
    float  dummy;
    float b[4];
    
	rf16->MeasureQBoxSetup(rf_port, QBOX_THRU ,0 dBm,freq_to_meas,RF16_3KHZ_BW);
	tester->WaitmSec(5);
	dummy = rf16->MeasureQBox(NULL);

	dig->ReadWaveform(digitizer_chan,0,128,time_array);

	mathLib->Rfft(time_array,freq_array,128);

   Pwrfft (128, TRUE, time_array ,freq_array);

   ArrayExtrema(freq_array,2,64,b); //b[2] has the max index
   if(dummy > -60 dBm)
   {
	   freq = (freq_to_meas) + ( 30 KHz * (double(b[2]) - 37.0) );
   }
   else
   {
	   freq = 0.0;  
   }
 
   return freq;
}

void Read_register_2(short reg , float * acout,float * ctout)
{

 
   BOOL pattern_running;
   unsigned short Sdata[1];
   unsigned short ctoutw, acoutw, reg_data;
   char buf[256];         
   
    ddp->SetUserPinControl("TX_ON",DDP_DATA_LOW);
    Sdata[1] = reg;
	ddp->PatternCurrent(tester->GetFilePath("Patterns\\ziftic_reg.do",buf));

	ddp->SendLoad("SendArray2",Sdata);
	ddp->SendEnable("SendArray2");

	ddp->AcquireEnable("RecArray","SBI_DATA");

  	ddp->SetPatternPinControl("SBI_PINS",DDP_DATA_HIGH);

	ddp->BurstEnableAt("rd_register");
 
   	pattern_running = ddp->BurstInProgress();
	while (pattern_running )
	{
		pattern_running = ddp->BurstInProgress();
	}
	ddp->AcquireRead("RecArray",&reg_data,"SBI_DATA");
    ddp->SetUserPinControl("TX_ON",DDP_DATA_HIGH);

    ctoutw = reg_data & 0x1F;
    acoutw=  reg_data & 0x07;
    *ctout = float(ctoutw);
    *acout = float(acoutw);
}

void Calculate_Logamp_Transfer_Function(QBOX_PORT dutSitePort,int target_index)
{
	// use search data to derive a linear fit for the last 3 data points 
    // This technique uses least squares technique for fitting the data and essentially cramers rule to solve a 2x2 system of equations
    
	AT_A[0][0] = 3.0;
	AT_A[0][1] = double(MeasureValues[ThisIteration-2][1]+MeasureValues[ThisIteration-1][1]+MeasureValues[ThisIteration][1]);
	AT_A[1][0] = double(MeasureValues[ThisIteration-2][1]+MeasureValues[ThisIteration-1][1]+MeasureValues[ThisIteration][1]);
	AT_A[1][1] = double(MeasureValues[ThisIteration-2][1]*MeasureValues[ThisIteration-2][1]+MeasureValues[ThisIteration-1][1]*MeasureValues[ThisIteration-1][1]+MeasureValues[ThisIteration][1]*MeasureValues[ThisIteration][1]);        
	AT_Y[0] = double(MeasureValues[ThisIteration-2][2]+MeasureValues[ThisIteration-1][2]+MeasureValues[ThisIteration][2]);
	AT_Y[1] = double(MeasureValues[ThisIteration-2][1]*MeasureValues[ThisIteration-2][2]+MeasureValues[ThisIteration-1][1]*MeasureValues[ThisIteration-1][2]+MeasureValues[ThisIteration][1]*MeasureValues[ThisIteration][2]);        
	det_AT_A = AT_A[0][0]*AT_A[1][1] - AT_A[0][1]*AT_A[1][0];
	det_slope_matrix = AT_Y[0]*AT_A[1][1] - AT_A[0][1]*AT_Y[1];
	det_intercept_matrix = AT_A[0][0]*AT_Y[1] - AT_Y[0]*AT_A[2][0];


	cdma_volt_per_db[1][2][target_index] = det_intercept_matrix/det_AT_A;
	cdma_volt_per_db[1][1][target_index] = det_slope_matrix/det_AT_A;


	if (dutSitePort == CELL_PORT)
	{
		cdma_volt_per_db[0][1][target_index] = det_intercept_matrix/det_AT_A;
		cdma_volt_per_db[0][0][target_index] = det_slope_matrix/det_AT_A;
	}
	else if (dutSitePort == PCSA_PORT)
	{
		cdma_volt_per_db[1][1][target_index] = det_intercept_matrix/det_AT_A;
		cdma_volt_per_db[1][0][target_index] = det_slope_matrix/det_AT_A;
	}
	else if (dutSitePort == PCSB_PORT)
	{
		cdma_volt_per_db[2][1][target_index] = det_intercept_matrix/det_AT_A;
		cdma_volt_per_db[2][0][target_index] = det_slope_matrix/det_AT_A;
	}


}

