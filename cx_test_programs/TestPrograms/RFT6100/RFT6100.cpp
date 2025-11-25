/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

// =========================================================================
// New/Empty test program file.
// 
// Use this file as the starting point for creating Device Test program.
// ========================================================================= 

#include "stdafx.h"
#include "TestExecApi.h"
#include "RFT6100.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

DWORD procId;			// needed to connect to the plotter

extern "C" TESTAPP_API void InitializeSystem(StiDeviceTestObject* testExecutive)
{   // Executed once when this Program is loaded.
    testExec = testExecutive;   // Do not remove this line.
	procId = GetCurrentProcessId();		// needed to connect to the plotter
    tester = new StiTesterApi(*testExec, *sba); // API
	char buf[256];
int k;
  short oviSlot[8] =  {2,20,3,19,4,18,5,17};

  Load_CDMA_IQ_JM();
    
	// These variables are initialized to utilize the log-amp to servo modulated output power
    ArraySet(cdma_volt_per_db[0][0], 3*2*MAX_TARGETS,0.0);
    ArraySet(wcdma_volt_per_db[0][0],3*2*MAX_TARGETS,0.0);

    servo_using_log_amp = true;

    ArraySet(log_amp_cal_flag_cell,MAX_POUT_TARGETS,false);
    ArraySet(log_amp_cal_flag_pcs_a,MAX_POUT_TARGETS,false);
    ArraySet(log_amp_cal_flag_pcs_b,MAX_POUT_TARGETS,false);
    ArraySet(log_amp_cal_flag_wcdma,MAX_POUT_TARGETS,false);   

    log_amp_calibrated_cell  = false;
    log_amp_calibrated_pcs_a = false;
    log_amp_calibrated_pcs_b = false;
    log_amp_calibrated_wcdma = false;

// These variables are initialized for the target power servos 
    pcs_pout_targets[0] =  10.0;
    pcs_pout_target_tolerance[0] = 0.15 dB;
    pcs_pout_targets[1] =   0.0;
    pcs_pout_target_tolerance[1] = 0.15 dB;
    pcs_pout_targets[2] = -30.0;
    pcs_pout_target_tolerance[2] = 0.5 dB;
    pcs_pout_targets[3] = -78.0;
    pcs_pout_target_tolerance[3] = 1.0 dB;

    pcsa_pout_targets[0] =  10.0;
    pcsa_pout_targets[1] =   0.0;
    pcsa_pout_targets[2] = -30.0;
    pcsa_pout_targets[3] = -78.0;

    pcsb_pout_targets[0] =  10.0;
    pcsb_pout_targets[1] =   0.0;
    pcsb_pout_targets[2] = -30.0;
    pcsb_pout_targets[3] = -78.0;

    cell_pout_targets[0] =  8.0;
    cell_pout_target_tolerance[0] = 0.15 dB;
    cell_pout_targets[1] =   0.0;
    cell_pout_target_tolerance[1] = 0.15 dB;
    cell_pout_targets[2] = -20.0;
    cell_pout_target_tolerance[2] = 0.5 dB;
    cell_pout_targets[3] = -80.0;
    cell_pout_target_tolerance[3] = 1.0 dB;

    fm_pout_targets[0] =  10.0;
    fm_pout_target_tolerance[0] = 0.15 dB;
    fm_pout_targets[1] =   -20.0;
    fm_pout_target_tolerance[1] = 0.15 dB;

    LastValidForceValues[0][0] = -9999.0;  // dummy value
// These if trees assign the slot and channel based on the ovi number as I understand it today you may want to check this 
    log_amp_ovi_number = 8;
    
    if( (log_amp_ovi_number > 0 ) & (log_amp_ovi_number < 65))
	{
      //mrl  oviSlot =  <:2,20,3,19,4,18,5,17:> 
        k = 1+  (log_amp_ovi_number-1)/8;
        log_amp_ovi_slot = oviSlot[k];
        if( (log_amp_ovi_number%8) > 0)
		{
            log_amp_ovi_channel = 2^((log_amp_ovi_number%8)-1);
        }
		else
        {
			log_amp_ovi_channel = 128;
        }
    }
	else
    {  
		log_amp_ovi_slot = 0;
        log_amp_ovi_channel = 0;
    }    
    measure_if_gain_response = true ;  

    device_number = 1;
    loop_run = false;

	
	
	
	TraceMessage("  Loading Patterns..." );   
 
	ddp->PatternLoad(tester->GetFilePath("Patterns\\ziftic_reg.do",buf));
	ddp->PatternLoad(tester->GetFilePath("Patterns\\SINE_615KHz.do",buf));
	ddp->PatternLoad(tester->GetFilePath("Patterns\\SINE_192KHz.do",buf));
	ddp->PatternLoad(tester->GetFilePath("Patterns\\SINE_19200Hz.do",buf));
	ddp->PatternLoad(tester->GetFilePath("Patterns\\SINE_100KHz.do",buf));
	ddp->PatternLoad(tester->GetFilePath("Patterns\\SINE_19200Hz_reduced.do",buf));
	ddp->PatternLoad(tester->GetFilePath("Patterns\\SINE_100KHz_reduced.do",buf));
	ddp->PatternLoad(tester->GetFilePath("Patterns\\DC_high_180.do",buf));
	ddp->PatternLoad(tester->GetFilePath("Patterns\\CDMA.do",buf));
	ddp->PatternLoad(tester->GetFilePath("Patterns\\CDMA_Qualcomm.do",buf));
	TraceMessage (" Done Loading Patterns." );  

	ddp->PatternCurrent(tester->GetFilePath("Patterns\\ziftic_reg.do",buf));
 	ddp->MasterClock(DDP_INTERNAL_CLOCK,78.6432 MHz);
	ddp->C0Clock("timing1",2);
	ddp->T0Clock("timing1",4);
	ddp->PatternCurrent(tester->GetFilePath("Patterns\\SINE_100KHz.do",buf));
 	ddp->C0Clock("timing2",2);
	ddp->T0Clock("timing2",2);
	ddp->ClockSelect("ALL_DIGITAL_PINS",DDP_T0);

	//mrl Generate_window (window_rfp    , BLACKMAN_3_TERM)
	Reset_device();
}

extern "C" TESTAPP_API void InitializeTest() 
{   // Executed before RunTest.
  
   

}

extern "C" TESTAPP_API void RunTest() 
{   // Main Test Program Start 
    // Start writing your test program here.
}

extern "C" TESTAPP_API BOOL EndTest() 
{   // Executed when RunTest ends

	Power_down();
	return TRUE;
}

extern "C" TESTAPP_API void UnLoadTest() 
{   // Executed when this Program is unloaded.
    delete tester;
}

void Load_CDMA_IQ_JM(void)
{
	char buf[256];
	int i;
	float pk,pk_pwr,avg_pwr;
	float cdma_i[CDMA_IQ_SOURCE_DATA_SIZE], cdma_q[CDMA_IQ_SOURCE_DATA_SIZE];
	float phase_plot[CDMA_IQ_SOURCE_DATA_SIZE][2];
	float pwr;

	tester->GetFilePath("cdma_i.txt",buf);
	Get_array (buf, CDMA_IQ_SOURCE_DATA_SIZE, cdma_i);
 	tester->GetFilePath("cdma_q.txt",buf);
	Get_array (buf, CDMA_IQ_SOURCE_DATA_SIZE, cdma_q);
	pwr = 0;
  
	avg_pwr = sqrt(Rms(CDMA_IQ_SOURCE_DATA_SIZE,cdma_i)*Rms(CDMA_IQ_SOURCE_DATA_SIZE,cdma_i)+Rms(CDMA_IQ_SOURCE_DATA_SIZE,cdma_q)*Rms(CDMA_IQ_SOURCE_DATA_SIZE,cdma_q));

   avg_pwr = pwr /CDMA_IQ_SOURCE_DATA_SIZE;

   pk_pwr = -1.0 ;     

   for(i = 0; i < CDMA_IQ_SOURCE_DATA_SIZE; i++)
   {
      pk = (cdma_i[i]*cdma_i[i]+cdma_q[i]*cdma_q[i]);
      if (pk > pk_pwr)
	  {
         pk_pwr = sqrt(pk);
	  }
   }  
   
   crest_factor = 20*log10(pk_pwr/avg_pwr); 
   if ( false )
   {
      for( i = 0; i <CDMA_IQ_SOURCE_DATA_SIZE; i++)
	  {
		  phase_plot[i][1] = cdma_i[i];
          phase_plot[i][2] = cdma_q[i];
      }
   } 
   
}

void Get_array (char * file_name, int size, float *out_array)
{
	//      This procedure is used to put the values of an array into a file 
	//  the root directory.
	
	
    int i;       
    FILE *file_num_1;       
	CString str;
	
	if( (file_num_1  = fopen( file_name, "r" )) != NULL )
    {
		for (i = 0 ; i < size; i++)
		{
			fscanf (file_num_1, "%f", &out_array[i]);
		}
		
		fclose (file_num_1);
		str.Format(" Loaded File : %s",file_name);
		TraceMessage (str);
	}  
    else
	{
		str.Format(" File : %s does not exist ! ",file_name);
		TraceMessage (str);
	}
	
}





void Reset_device(void)
{
 char buf[256];  

// Open relays
	vi->SetCBits("ALL_OVI_CBITS", VI_RELAY_OPEN);

// Set DUT DDP inputs to 0V
   ddp->SetPatternPinControl("DIGITAL_INPUTS",DDP_DATA_LOW);
   ddp->PinRelay("DIGITAL_INPUTS",DDP_DUT_CONNECT,DDP_RELAY_CLOSE);
    
// Set DAC DDPinputs to 0V
    ddp->SetPatternPinControl("ALL_DAC_INPUTS",DDP_DATA_LOW);
    ddp->PinRelay("ALL_DAC_INPUTS",DDP_DUT_CONNECT,DDP_RELAY_CLOSE);
     
// Set VCO DDP inputs to 0V
    ddp->SetPatternPinControl("VCO_DB_INPUTS",DDP_DATA_LOW);
    ddp->PinRelay("VCO_DB_INPUTS",DDP_DUT_CONNECT,DDP_RELAY_CLOSE);
  
// Set DUT OVI inputs to 0V
    vi->GateOn("OVI_INPUTS");
	vi->SetVoltage("OVI_INPUTS", 0 V, 200 mA,-200 mA);
	vi->Connect("OVI_INPUTS",VI_REMOTE);
	  

// Set DUT OVI outputs to HIZ
    vi->GateOn("OVI_OUTPUTS");
	vi->SetCurrent("OVI_OUTPUTS", 0 mA, 4 V,-1 V);
	vi->Connect("OVI_OUTPUTS",VI_REMOTE);
  
// Set DUT DDP outputs to HIZ
    ddp->SetPatternPinControl("DIGITAL_OUTPUTS",DDP_DRIVER_OFF);
    ddp->PinRelay("DIGITAL_OUTPUTS",DDP_DUT_CONNECT,DDP_RELAY_CLOSE);

    
// Set AWG input to 0V    
//    set awg chan [1,2] dc output to 0.0V
//    connect awg chan [1,2] to balanced lpf z2
//    connect awg chan [1,2] to single ended+ lpf z2

// Set DUT supplies to 0V
    vi->GateOn("ALL_SUPPLIES");
	vi->SetVoltage("ALL_SUPPLIES", 0 V, 200 mA,-200 mA);
	vi->Connect("ALL_SUPPLIES",VI_REMOTE);
  
// Set DAC supplies to 0V
    vi->GateOn("DAC_SUPPLY");
	vi->SetVoltage("DAC_SUPPLY", 0 V, 200 mA,-200 mA);
	vi->Connect("DAC_SUPPLY",VI_REMOTE);
   
// Set VCO supplies to 0V
    vi->GateOn("VCO_DB_VDD");
	vi->SetVoltage("VCO_DB_VDD", 0 V, 200 mA,-200 mA);
	vi->Connect("VCO_DB_VDD",VI_REMOTE);
  

// Set RF Sources to a low level
    rf16->Source("TCXO",-100 dBm,19.2 MHz);
    rf16->Source("RF_LO",-100 dBm,1320 MHz);

    ddp->PatternCurrent(tester->GetFilePath("Patterns\\ziftic_reg.do",buf));
     
	ddp->AcquireWaveformMapFor("SBI_DATA","RecArray",1,8,1);
 //   define ddp acquire waveform "RecArray" on chan sbi_data for 1 vectors msb serial mode 8 bits
 
	ddp->SendWaveformMapFor("SBI_DATA","SendArray",1,15,1);		
//	define ddp send waveform "SendArray" on chan sbi_data for 1 vectors msb serial mode 15 bits
	ddp->SendWaveformMapFor("SBI_DATA","SendArray2",1,7,1);		
//	define ddp send waveform "SendArray2" on chan sbi_data for 1 vectors msb serial mode 7 bits
    
}




void Power_down(void)
{

    int i;


// Set all DAC inputs to 0V
   ddp->SetPatternPinControl("ALL_DAC_INPUTS",DDP_DATA_LOW);

// Diable DUT Board VCO
   ddp->SetPatternPinControl("VCO_DB_Enable",DDP_DATA_LOW);
        
// Turn off DAC Supply
	vi->SetVoltage("DAC_VDD1", 0 V, 200 mA,-200 mA);

// Turn off VCO Supply
	vi->SetVoltage("VCO_DB_VDD", 0 V, 200 mA,-200 mA);
        
   rf16->Source("TCXO",-100 dBm,19.2 MHz);
   rf16->Source("RF_LO",-100 dBm,1320 MHz);

// Set inputs to 0V
   ddp->SetPatternPinControl("DIGITAL_INPUTS",DDP_DATA_LOW);

	vi->SetVoltage("OVI_INPUTS", 0 V, 200 mA,-200 mA);
    
// Set outputs to high impedance
	vi->SetCurrent("OVI_OUTPUTS", 0 mA, 4 V,-1 V);
    
    ddp->SetPatternPinControl("DIGITAL_OUTPUTS",DDP_DRIVER_OFF);
    
// Set supplies to 0V
	vi->SetVoltage("ALL_SUPPLIES", 0 V, 200 mA,-200 mA);

// Open relays
 	vi->SetCBits("ALL_OVI_CBITS", VI_RELAY_OPEN);
    
    ddp->SetPatternPinControl("ALL_DIGITAL_PINS",DDP_DRIVER_OFF);
    ddp->SetPatternPinControl("ALL_DAC_INPUTS",DDP_DRIVER_OFF);
   

// Only use successful measurements to validate log amp calibration
	if ((! log_amp_calibrated_cell) || (! log_amp_calibrated_pcs_a) || (! log_amp_calibrated_pcs_b))
	{
		log_amp_calibrated_cell = false;
		log_amp_calibrated_pcs_a = false;        
		log_amp_calibrated_pcs_b = false;       
		for( i = 0; i < 3; i++)
		{
			if (! log_amp_cal_flag_cell[i])
	            log_amp_calibrated_cell = false;
		    else
			    log_amp_calibrated_cell = true;                
			
			if (! log_amp_cal_flag_pcs_a[i])
	            log_amp_calibrated_pcs_a = false;
			else
	            log_amp_calibrated_pcs_a = true;                
		    
	        if (! log_amp_cal_flag_pcs_b[i])
				log_amp_calibrated_pcs_b = false;
			else
	            log_amp_calibrated_pcs_b = true;
			
	                
		}
		measure_if_gain_response = false;  // don't need to calibrate IF gain again
	}    
}



void	ViMeasureAverageCurrent(char * pinGroupName, int count,float sampleRate, double * results)
{
	StiPinMapList& pinMapList = testExec->GetPinMapList();    
 	StiPinGroup& pinGroup = pinMapList.GetPinMapGroup (pinGroupName);

	POSITION pos = pinGroup.GetPinMapNameHeadPos();
	int i = 0;
	CString pinMapName;
	while (pos)
	{
		pinMapName = pinGroup.GetNextPinMap (pos);
		double result =  vi->MeasureAverageCurrent(pinMapName,count,sampleRate);
		results[i++] = result;
	}	
	
	
}



void	ViMeasureAverageVoltage(char * pinGroupName, int count,float sampleRate, double * results)
{
	StiPinMapList& pinMapList = testExec->GetPinMapList();    
 	StiPinGroup& pinGroup = pinMapList.GetPinMapGroup (pinGroupName);

	POSITION pos = pinGroup.GetPinMapNameHeadPos();
	int i = 0;
	CString pinMapName;
	while (pos)
	{
		pinMapName = pinGroup.GetNextPinMap (pos);
		double result =  vi->MeasureAverageVoltage(pinMapName,count,sampleRate);
		results[i++] = result;
	}	
	
	
}


void ViMeasureVoltage(char * pinGroupName, double * results)
{
	StiPinMapList& pinMapList = testExec->GetPinMapList();    
 	StiPinGroup& pinGroup = pinMapList.GetPinMapGroup (pinGroupName);

	POSITION pos = pinGroup.GetPinMapNameHeadPos();
	int i = 0;
	CString pinMapName;
	while (pos)
	{
		pinMapName = pinGroup.GetNextPinMap (pos);
		double result =  vi->MeasureVoltage(pinMapName);
		results[i++] = result;
	}	
	
	
}

void ViMeasureCurrent(char * pinGroupName, double * results)
{
	StiPinMapList& pinMapList = testExec->GetPinMapList();    
 	StiPinGroup& pinGroup = pinMapList.GetPinMapGroup (pinGroupName);

	POSITION pos = pinGroup.GetPinMapNameHeadPos();
	int i = 0;
	CString pinMapName;
	while (pos)
	{
		pinMapName = pinGroup.GetNextPinMap (pos);
		double result =  vi->MeasureCurrent(pinMapName);
		results[i++] = result;
	}	
	
	
}

void PinGroupDLog(char * limitName,char * pinGroupName, double * results)
{

	StiPinMapList& pinMapList = testExec->GetPinMapList();    
 	StiPinGroup& pinGroup = pinMapList.GetPinMapGroup (pinGroupName);
    StiLimit& limit =   testExec->GetLimit(limitName);
	double max =   limit.GetMaximum();
	double min =   limit.GetMinimum();
	CString comment = limit.GetComment();
	STI_UNITS units = limit.GetDisplayUnits();
    int bin =   limit.GetFailBin();
	int tNum = limit.GetTestNumber();
	 
	CString testName;
	
	POSITION pos = pinGroup.GetPinMapNameHeadPos();
	int i = 0;
	CString pinMapName;
	while (pos)
	{
		pinMapName = pinGroup.GetNextPinMap (pos);
		testName.Format("%s %s",limitName,pinMapName);
		tester->DLog(tNum,testName,results[i++],min,max,units,comment);
	}	
 
}


void PinGroupDLogDiffLimits(char * limitName,char * pinGroupName, double * results)
{

	StiPinMapList& pinMapList = testExec->GetPinMapList();    
 	StiPinGroup& pinGroup = pinMapList.GetPinMapGroup (pinGroupName);
  //  StiLimit& limit =   testExec->GetLimit(limitName);
//	double max =   limit.GetMaximum();
//	double min =   limit.GetMinimum();
//	CString comment = limit.GetComment();
//STI_UNITS units = limit.GetDisplayUnits();
 //   int bin =   limit.GetFailBin();
//	int tNum = limit.GetTestNumber();
	 
	CString testName;
	
	POSITION pos = pinGroup.GetPinMapNameHeadPos();
	int i = 0;
	CString pinMapName;
	while (pos)
	{
		pinMapName = pinGroup.GetNextPinMap (pos);
		testName.Format("%s %s",limitName,pinMapName);
		tester->DLog(testName,results[i++]);
	}	
 
}
void PinGroupDLogLimits(char * limitName,char * pinGroupName, double * results,double * loLimits,double * hiLimits, STI_UNITS *units)
{

	StiPinMapList& pinMapList = testExec->GetPinMapList();    
 	StiPinGroup& pinGroup = pinMapList.GetPinMapGroup (pinGroupName);
   
	 
	CString testName;
	
	POSITION pos = pinGroup.GetPinMapNameHeadPos();
	int i = 0;
	CString pinMapName;
	while (pos)
	{
		pinMapName = pinGroup.GetNextPinMap (pos);
		testName.Format("%s %s",limitName,pinMapName);
		tester->DLog(AUTONUM,testName,results[i],loLimits[i],hiLimits[i],units[i]);
		i++;
	}	
 
}


void DdpPMUMeasurePinGroup(char * pinGroupName, double * results, float waitTime)
{
	double result;
	StiPinMapList& pinMapList = testExec->GetPinMapList();    
 	StiPinGroup& pinGroup = pinMapList.GetPinMapGroup (pinGroupName);

	POSITION pos = pinGroup.GetPinMapNameHeadPos();
	int i = 0;
	CString pinMapName;
	while (pos)
	{
		pinMapName = pinGroup.GetNextPinMap (pos);
		ddp->PinRelay(pinMapName,DDP_BUS_CONNECT,DDP_RELAY_CLOSE);
		tester->Wait(waitTime);
		ddp->PMUMeasure(pinMapName,&result);
		ddp->PinRelay(pinMapName,DDP_BUS_CONNECT,DDP_RELAY_OPEN);
		results[i++] = result;
	}	
	

}


