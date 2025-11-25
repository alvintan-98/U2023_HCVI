//==============================================================================
// QFVI_Parallel.cpp (User function)
//
//	void QFVI_Parallel_user_init(test_function& func)
//	void QFVI_Parallel(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "QFVI_Parallel.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void QFVI_Parallel_user_init(test_function& func)
{
	QFVI_Parallel_params *ours;
	ours = (QFVI_Parallel_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void QFVI_Parallel(test_function& func)
{
	// The two lines below must be the first two in the function.
	QFVI_Parallel_params *ours;
	ours = (QFVI_Parallel_params *)func.params;

////////////////////////////QFVI_Parallel//////////////////////////////////

    int index;
	int NumSamples = 10;
	//QFVI_CHANNEL_e ch;
	double bandwidth = 80e3;
	double SampleRate = 5.0e-6;
	double credit = 0; 
	double time = 0;
	char name[256];
	char t_name[256];
	char PlotTName[64], PlotSTName[32];
	boolean StoreResults = true; // true;
	bool execute_me = false;

	#define LOAD_RESTANCE 23.8
        
    #define CASE1_TARGET 5 //A 
    #define LOW_LIMIT_CASE1 (CASE1_TARGET * 0.997) - (5.0 * 0.002) //--9.98A
    #define HIGH_LIMIT_CASE1 (CASE1_TARGET * 1.003) + (5.0 * 0.022) //--10.02A
    
    #define CASE_V1_TARGET 120.0 //V 
    #define V_limit_low (CASE_V1_TARGET * 0.998) - (120.0 * 0.002) - ((LOAD_RESTANCE*0.01)*5)
    #define V_limit_high (CASE_V1_TARGET * 1.002) + (120.0 * 0.002) + ((LOAD_RESTANCE*0.01)*5)  
    
    #define CASE_V2_TARGET 60.0 //V
    #define V_limit_low2 (CASE_V2_TARGET * 0.998) - (60.0 * 0.002) - ((LOAD_RESTANCE*0.01)*5) 
    #define V_limit_high2 (CASE_V2_TARGET * 1.002) + (60.0 * 0.002) + ((LOAD_RESTANCE*0.01)*5)  

    #define CASE3_TARGET 7.5 //A 
    #define LOW_LIMIT_CASE3 (CASE3_TARGET * 0.997) - (15.0 * 0.002)  //--14.97A
    #define HIGH_LIMIT_CASE3 (CASE3_TARGET * 1.003) + (15.0 * 0.002) //--15.03A
    
    #define CASE4_TARGET 10.0 //A
    #define LOW_LIMIT_CASE4 (CASE4_TARGET * 0.997) - (20.0 * 0.002) //--19.96A
    #define HIGH_LIMIT_CASE4 (CASE4_TARGET * 1.003) + (20.0 * 0.002) //--20.04A
    
    #define CASE5_TARGET 2.5 //A
    #define LOW_LIMIT_CASE5 (CASE5_TARGET * 0.997) - (5.0 * 0.002)  //--4.99A
    #define HIGH_LIMIT_CASE5 (CASE5_TARGET * 1.003) + (5.0 * 0.002) //--5.01A

    //dlog_text("Qfvi Parallel Test")
    UF.Timer.Delay(0.2); //wait(200ms)
	msDouble v_chan1(pin.QFVI4_CH1_HF, NumSamples);
	msDouble i_chan1(pin.QFVI4_CH1_HF, NumSamples);
	msDouble i_chan3(pin.QFVI4_CH3_HF, NumSamples);
	msDouble i_chan4(pin.QFVI4_CH4_HF, NumSamples);

	index = 1;
	//hw.CBITS->initialize(alias.CBITS_23);
	//hw.QFVI->initialize(alias.QFVI_F4_L13);
	hw.vi->disable_alarm_checking();
	hw.vi->connect(pin_group.QFVI4_ALL_pins);
    UF.Timer.Delay(0.2); //wait(200ms)

	hw.QFVI->set_sample_period(alias.QFVI_F4_L13, QFVI_CH_1, SampleRate);
	hw.QFVI->enable_measure_filter(alias.QFVI_F4_L13,QFVI_CH_1);
	hw.QFVI->enable_measure_filter(alias.QFVI_F4_L13,QFVI_CH_2);
	//hw.QFVI->disable_measure_filter(alias.QFVI_F4_L13,QFVI_CH_1);
	//hw.QFVI->disable_measure_filter(alias.QFVI_F4_L13,QFVI_CH_2);
	hw.QFVI->set_sample_period(alias.QFVI_F4_L13, QFVI_CH_3, SampleRate);
	hw.QFVI->enable_measure_filter(alias.QFVI_F4_L13,QFVI_CH_3);
	//hw.QFVI->disable_measure_filter(alias.QFVI_F4_L13,QFVI_CH_3);
	hw.QFVI->set_sample_period(alias.QFVI_F4_L13, QFVI_CH_4, SampleRate);
 	hw.QFVI->enable_measure_filter(alias.QFVI_F4_L13,QFVI_CH_4);
 	//hw.QFVI->disable_measure_filter(alias.QFVI_F4_L13,QFVI_CH_4);


// ---------------------------------------------------------------------------------------------------
//CASE 1 : Ch 5 Master; Ch 6 Slave in parallel OR Ch 7 Master; Ch 8 Slave in parallel
// ---------------------------------------------------------------------------------------------------
	//Closing relays to make configuration possible 
	
    hw.relay->close(pin.CBIT15); //	Load R = 12 Ohms
    UF.Timer.Delay(0.002); //wait(2ms)
    
    hw.vi->configure(pin_group.QFVI4_CH1_CH3, 60, 10); //set qfvi <:Qfvi_ch5,Qfvi_ch7:> to ganged vmax 60V imax 10A    
	hw.vi->disable_alarm_checking();
	hw.vi->clear_alarm_status(pin_group.QFVI4_CH1_CH3);
    hw.vi->set_power_region(pin_group.QFVI4_CH1_CH3, -1, 60); //set qfvi <:Qfvi_ch5,Qfvi_ch7:> rails to min -1V max 60V
	hw.vi->force_i(pin_group.QFVI4_CH1_CH3, 0.0, 10.0, 0, 60);
	hw.vi->set_bandwidth(pin.QFVI4_CH1_HF, bandwidth); //set qfvi <:Qfvi_ch5,Qfvi_ch7:> bandwidth to 80KHz
	hw.vi->set_bandwidth(pin.QFVI4_CH3_HF, bandwidth); 
 
	UF.Timer.Delay(0.002);
	hw.vi->set_dc(pin_group.QFVI4_CH1_CH3, 0.0, 60.0, 10, 10); //set qfvi <:Qfvi_ch5,Qfvi_ch7:> vrange to r60v vclamps to vmax 60v vmin 0v 
	hw.vi->gate_off( pin_group.QFVI4_CH1_CH3);       
	
    //set qfvi <:Qfvi_ch5,Qfvi_ch7:> to measure i             
    //gate qfvi <:Qfvi_ch5,Qfvi_ch7:> on
   // UF.Timer.Delay(0.001); //wait(1ms)    
    
    while (credit + 1e-9 < 1 && time < 80e-3)
	{
		time += 100e-6;
		UF.Timer.Delay(0.0001);
		hw.QFVI->get_gate_credit(alias.QFVI_F4_L13, QFVI_CH_1, credit); //wait for qfvi pin.QFVI4_CH1_HF pulse ready;
	}
	if (credit + 1e-9 < 1)
	{
		UF.Common.GetPinName(pin.QFVI4_CH1_HF, 12, name);
		sprintf(t_name, " %s: timed out while waiting for credit Parallel 10A",name);
		UF.Common.InfoMessage(t_name);
	}
	else
	{
		credit = 0;
		time = 0;
		while (credit + 1e-9 < 1 && time < 80e-3)
		{
			time += 100e-6;
			UF.Timer.Delay(0.0001);
			hw.QFVI->get_gate_credit(alias.QFVI_F4_L13, QFVI_CH_3, credit); //wait for qfvi pin.QFVI4_CH3_HF pulse ready;
		}
		if (credit + 1e-9 < 1)
		{
			UF.Common.GetPinName(pin.QFVI4_CH3_HF, 12, name);
			sprintf(t_name, " %s: timed out while waiting for credit",name);
			UF.Common.InfoMessage(t_name);
		}
		else
		{
			// Dummy Measure to setup instrument
			hw.vi->measure_current(pin.QFVI4_CH1_HF, i_chan1, 0.0026); //measure qfvi Qfvi_ch5 for 10 samples every 5.1us averaged into i_chan5 
			hw.vi->measure_current(pin.QFVI4_CH3_HF, i_chan3, 0); //120e-6measure qfvi Qfvi_ch7 for 10 samples every 5.1us averaged into i_chan7 

			hw.vi->force_i(pin_group.QFVI4_CH1_CH3, CASE1_TARGET, 10.0, 0, 60); //set qfvi <:Qfvi_ch5,Qfvi_ch7:> to fi CASE1_TARGET

			hw.vi->clear_alarm_status(pin_group.QFVI4_CH1_CH3);
			hw.vi->gate_on( pin_group.QFVI4_CH1_CH3);  
			UF.Timer.Delay(0.0025); //wait(2.5ms)

			//hw.vi->measure_current(pin.QFVI4_CH1_HF, i_chan1, 0.0026); //measure qfvi Qfvi_ch5 for 10 samples every 5.1us averaged into i_chan5 
			hw.vi->measure_current(pin.QFVI4_CH1_HF, i_chan1, 0.002); //measure qfvi Qfvi_ch5 for 10 samples every 5.1us averaged into i_chan5 
			hw.vi->measure_current(pin.QFVI4_CH3_HF, i_chan3, 0.00); //120e-6measure qfvi Qfvi_ch7 for 10 samples every 5.1us averaged into i_chan7 

			//hw.vi->measure_current(pin.QFVI4_CH3_HF, i_chan3, 0.0); //120e-6measure qfvi Qfvi_ch7 for 10 samples every 5.1us averaged into i_chan7 
			//hw.vi->measure_current(pin.QFVI4_CH1_HF, i_chan1, 0.0); //measure qfvi Qfvi_ch5 for 10 samples every 5.1us averaged into i_chan5 

			hw.vi->force_i(pin_group.QFVI4_CH1_CH3, 0.0, 10.0, 0, 60); //set qfvi <:Qfvi_ch5,Qfvi_ch7:> to fi 0.0ma
			hw.vi->gate_off(pin_group.QFVI4_CH1_CH3); //gate qfvi <:Qfvi_ch5,Qfvi_ch7:> off
			UF.Timer.Delay(0.001); //wait(1ms)
					               
			UF.DataLog.SetSubtestLimitMinMaxDouble(index, 1, 1, LOW_LIMIT_CASE1, HIGH_LIMIT_CASE1);
			UF.DataLog.smartDatalog(i_chan1, POWER_UNIT, index++, pin.QFVI4_CH1_HF); 

			UF.DataLog.SetSubtestLimitMinMaxDouble(index, 1, 1, LOW_LIMIT_CASE1, HIGH_LIMIT_CASE1);
			UF.DataLog.smartDatalog(i_chan3, POWER_UNIT, index++, pin.QFVI4_CH3_HF);

			if (StoreResults)
			{
				strcpy(PlotTName,"..\\QFVI_SVM\\Data_Files\\Parallel\\PL1_");	// Used for Saving Captured Data to File	
				strcpy(PlotSTName,"60v_10A");
				strcat(PlotTName, PlotSTName);
				i_chan1.SaveToFile(PlotTName);
				strcpy(PlotTName,"..\\QFVI_SVM\\Data_Files\\Parallel\\PL3_");	
				strcpy(PlotSTName,"60v_10A");
				strcat(PlotTName, PlotSTName);
				i_chan3.SaveToFile(PlotTName);
			}
		}
	}

// ---------------------------------------------------------------------------------------------------
//CASE 2 : Ch 5 Master; Ch 6,7 Slaves in parallel
// ---------------------------------------------------------------------------------------------------
	index = 3;
	hw.relay->open(pin.CBIT15); //	Load R = 8 Ohms
    hw.relay->close(pin.CBIT14); //close digital cbit FX_CBIT2
    hw.relay->close(pin.CBIT13); //close digital cbit FX_CBIT1
    hw.relay->close(pin.CBIT10); //close ovi chan CBIT7 cbit
    //UF.Timer.Delay(0.002); //wait(2ms)
    hw.vi->configure(pin.QFVI4_CH1_HF, 60, 15); //set qfvi Qfvi_ch5 to ganged vmax 60V imax 15A   
	hw.vi->disable_alarm_checking();
	hw.vi->clear_alarm_status(pin.QFVI4_CH1_HF);
	hw.vi->gate_off(pin.QFVI4_CH1_HF);
	hw.vi->set_power_region(pin.QFVI4_CH1_HF, -1, 60);
	hw.vi->set_bandwidth(pin.QFVI4_CH1_HF, bandwidth); //set qfvi <:Qfvi_ch5,Qfvi_ch7:> bandwidth to 80KHz
	hw.vi->force_i(pin.QFVI4_CH1_HF, 0.0, 15, 0, 60); //set qfvi Qfvi_ch5 irange to r5a iclamps to imax 15a imin 0a
	hw.vi->force_v(pin.QFVI4_CH1_HF, 0.0, 60.0, 0, 15); //set qfvi Qfvi_ch5 vrange to r60v vclamps to vmax 60v vmin 0v             
	UF.Timer.Delay(0.002);
    //set qfvi Qfvi_ch5 to measure i          
	//hw.vi->gate_on(pin.QFVI4_CH1_HF); //gate qfvi Qfvi_ch5 on py
    credit = 0;
	time = 0;
    while (credit + 1e-9 < 1 && time < 80e-3)
	{
		time += 100e-6;
		UF.Timer.Delay(0.0001);
		hw.QFVI->get_gate_credit(alias.QFVI_F4_L13, QFVI_CH_1, credit); //wait for qfvi pin.QFVI4_CH1_HF pulse ready;
	}
	if (credit + 1e-9 < 1)
	{
		UF.Common.GetPinName(pin.QFVI4_CH1_HF, 12, name);
		sprintf(t_name, " %s: timed out while waiting for credit Parallel 15A",name);
		UF.Common.InfoMessage(t_name);
	}
	else
	{    
		// Dummy Measure to setup instrument
		hw.vi->measure_current(pin.QFVI4_CH1_HF, i_chan1, 0.0026); //measure qfvi Qfvi_ch5 for 10 samples every 5.1us averaged into i_chan5 
		
		hw.vi->force_i(pin.QFVI4_CH1_HF, CASE3_TARGET, 15.0, 0, 60); //set qfvi Qfvi_ch5 to fi CASE3_TARGET
		hw.vi->gate_on(pin.QFVI4_CH1_HF); //gate qfvi Qfvi_ch5 on
		UF.Timer.Delay(0.0025); //wait(2.5ms)
		//hw.vi->measure_current(pin.QFVI4_CH1_HF, i_chan1, 0.0026); //measure qfvi Qfvi_ch5 for 10 samples every 5.1us averaged into i_chan5 
		hw.vi->measure_current(pin.QFVI4_CH1_HF, i_chan1, 0.001); //measure qfvi Qfvi_ch5 for 10 samples every 5.1us averaged into i_chan5 
		//hw.vi->force_i(pin.QFVI4_CH1_HF, 0.0, 15.0, 0, 60); //set qfvi Qfvi_ch5 to fi 0.0ma
		hw.vi->force_v(pin.QFVI4_CH1_HF, 0.0, 60.0, 0, 15); //set qfvi Qfvi_ch5 vrange to r60v vclamps to vmax 60v vmin 0v             
 
		UF.Timer.Delay(0.002); //wait(1ms)
		hw.vi->gate_off(pin.QFVI4_CH1_HF); //gate qfvi Qfvi_ch5 off

		UF.DataLog.SetSubtestLimitMinMaxDouble(index, 1, 1, LOW_LIMIT_CASE3, HIGH_LIMIT_CASE3);
		UF.DataLog.smartDatalog(i_chan1, POWER_UNIT, index++, pin.QFVI4_CH1_HF);

		if (StoreResults)
		{
			strcpy(PlotTName,"..\\QFVI_SVM\\Data_Files\\Parallel\\PL1_");	
			strcpy(PlotSTName,"60v_15A");
			strcat(PlotTName, PlotSTName);
			i_chan1.SaveToFile(PlotTName);
		}
	}

// ---------------------------------------------------------------------------------------------------
//CASE 3 : Ch 5 Master; Ch 6,7,8 Slaves in parallel    
// ---------------------------------------------------------------------------------------------------
	index = 4;
	hw.relay->open(pin.CBIT13); //	Load R = 6 Ohms
    hw.relay->open(pin.CBIT14); //open digital cbit FX_CBIT2
    hw.relay->close(pin.CBIT15); //close digital cbit FX_CBIT3
   /// UF.Timer.Delay(0.002); //wait(2ms)
  
	hw.vi->configure(pin.QFVI4_CH1_HF, 60, 5); //set qfvi Qfvi_ch5 to independent -- makes all channels independent
    hw.vi->configure(pin.QFVI4_CH1_HF, 60, 20); //set qfvi Qfvi_ch5 to ganged vmax 60V imax 20A 
	hw.vi->disable_alarm_checking();
	hw.vi->set_power_region(pin.QFVI4_CH1_HF, -1, 60);
	hw.vi->clear_alarm_status(pin.QFVI4_CH1_HF);
    hw.vi->force_i(pin.QFVI4_CH1_HF, 0.0, 5, 0, 60); //set qfvi Qfvi_ch5 irange to r5a iclamps to imax 20a imin 0a
	hw.vi->set_bandwidth(pin.QFVI4_CH1_HF, bandwidth); //set qfvi Qfvi_ch5 bandwidth to 80KHz  
    hw.vi->force_v(pin.QFVI4_CH1_HF, 0.0, 60.0, 0, 20); //set qfvi Qfvi_ch5 vrange to r60v vclamps to vmax 60v vmin 0v             
 
    //set qfvi Qfvi_ch5 to measure i    
	//hw.vi->gate_on(pin.QFVI4_CH1_HF); //gate qfvi Qfvi_ch5 on py
	hw.vi->gate_off(pin.QFVI4_CH1_HF);
    UF.Timer.Delay(0.002);
    credit = 0;
	time = 0;
    while (credit + 1e-9 < 1 && time < 80e-3)
	{
		time += 100e-6;
		UF.Timer.Delay(0.0001);
		hw.QFVI->get_gate_credit(alias.QFVI_F4_L13, QFVI_CH_1, credit); //wait for qfvi pin.QFVI4_CH1_HF pulse ready;
	}
	if (credit + 1e-9 < 1)
	{
		UF.Common.GetPinName(pin.QFVI4_CH1_HF, 12, name);
		sprintf(t_name, " %s: timed out while waiting for credit Parallel 20A",name);
		UF.Common.InfoMessage(t_name);
	}
	else
	{    
		// Dummy Measure to setup instrument
		hw.vi->measure_current(pin.QFVI4_CH1_HF, i_chan1, 0.0026); //measure qfvi Qfvi_ch5 for 10 samples every 5.1us averaged into i_chan5

		hw.vi->force_i(pin.QFVI4_CH1_HF, CASE4_TARGET, 20.0, 0, 60); //set qfvi Qfvi_ch5 to fi CASE4_TARGET
		hw.vi->gate_on(pin.QFVI4_CH1_HF);
		UF.Timer.Delay(0.0025); //wait(2.5ms)
		//hw.vi->measure_current(pin.QFVI4_CH1_HF, i_chan1, 0.0026); //measure qfvi Qfvi_ch5 for 10 samples every 5.1us averaged into i_chan5
		hw.vi->measure_current(pin.QFVI4_CH1_HF, i_chan1, 0.001); //measure qfvi Qfvi_ch5 for 10 samples every 5.1us averaged into i_chan5
	    
		hw.vi->force_i(pin.QFVI4_CH1_HF, 0.0, 20.0, 0, 60); //set qfvi Qfvi_ch5 to fi 0.0ma
		UF.Timer.Delay(0.001); //wait(1ms)
		hw.vi->gate_off(pin.QFVI4_CH1_HF); //gate qfvi Qfvi_ch5 off

		//UF.DataLog.SetSubtestLimitMinMaxDouble(index, 1, 1, LOW_LIMIT_CASE4, HIGH_LIMIT_CASE4);
		UF.DataLog.SetSubtestLimitMinMaxDouble(index, 1, 1, LOW_LIMIT_CASE4, 10.125);
		UF.DataLog.smartDatalog(i_chan1, POWER_UNIT, index++, pin.QFVI4_CH1_HF);

		if (StoreResults)
		{
			strcpy(PlotTName,"..\\QFVI_SVM\\Data_Files\\Parallel\\PL1_");	
			strcpy(PlotSTName,"60v_20A");
			strcat(PlotTName, PlotSTName);
			i_chan1.SaveToFile(PlotTName);
		}
	}

// ---------------------------------------------------------------------------------------------------
//CASE 4 : Ch 5 Master; Ch 6,7 Slaves in parallel - Ch 8 Alone    
// ---------------------------------------------------------------------------------------------------
	index = 5;
	hw.relay->open(pin.CBIT15); //	Load R1 = 6 Ohms
    hw.relay->close(pin.CBIT14); 
    hw.relay->close(pin.CBIT13); 
    hw.relay->close(pin.CBIT12); //Load R1 = 24 Ohms
    //UF.Timer.Delay(0.002); //wait(2ms)
 
    hw.vi->configure(pin.QFVI4_CH1_HF, 60, 5); //set qfvi Qfvi_ch5 to independent -- makes all channels independent
 	hw.vi->configure(pin.QFVI4_CH1_HF, 60, 15); //set qfvi Qfvi_ch5 to ganged vmax 60V imax 15A  
	hw.vi->disable_alarm_checking();
	hw.vi->set_power_region(pin.QFVI4_CH1_HF, -1, 60);
	hw.vi->set_power_region(pin.QFVI4_CH4_HF, -1, 60);
	hw.vi->clear_alarm_status(pin.QFVI4_CH1_HF);
    hw.vi->force_i(pin.QFVI4_CH1_HF, 0.0, 15, 0, 60); //set qfvi Qfvi_ch5 irange to r5a iclamps to imax 15a imin 0a     
    hw.vi->force_i(pin.QFVI4_CH4_HF, 0.0, 5, 0, 60); //set qfvi Qfvi_ch8 irange to r5a iclamps to imax 5a imin 0a 
	hw.vi->set_bandwidth(pin.QFVI4_CH1_HF, bandwidth); //set qfvi <:Qfvi_ch5,Qfvi_ch8:> bandwidth to 80KHz
	hw.vi->set_bandwidth(pin.QFVI4_CH4_HF, bandwidth);
    hw.vi->force_v(pin.QFVI4_CH1_HF, 0.0, 60.0, 0, 15); //set qfvi <:Qfvi_ch5,Qfvi_ch8:> vrange to r60v vclamps to vmax 60v vmin 0v 
	hw.vi->force_v(pin.QFVI4_CH4_HF, 0.0, 60.0, 0, 5);
     //set qfvi <:Qfvi_ch5,Qfvi_ch8:> to measure i    
	 // hw.vi->gate_on(pin.QFVI4_CH1_HF); //gate qfvi <:Qfvi_ch5,Qfvi_ch8:> on py
	//hw.vi->gate_on(pin.QFVI4_CH4_HF); //py

    credit = 0;
	time = 0;
    while (credit + 1e-9 < 1 && time < 80e-3)
	{
		time += 100e-6;
		UF.Timer.Delay(0.0001);
		hw.QFVI->get_gate_credit(alias.QFVI_F4_L13, QFVI_CH_1, credit); //wait for qfvi pin.QFVI4_CH1_HF; pulse ready;
	}
	if (credit + 1e-9 < 1)
	{
		UF.Common.GetPinName(pin.QFVI4_CH1_HF, 12, name);
		sprintf(t_name, " %s: timed out while waiting for credit Parallel 15 - 5A",name);
		UF.Common.InfoMessage(t_name);
	}
	else
	{
		credit = 0;
		time = 0;
		while (credit + 1e-9 < 1 && time < 80e-3)
		{
			time += 100e-6;
			UF.Timer.Delay(0.0001);
			hw.QFVI->get_gate_credit(alias.QFVI_F4_L13, QFVI_CH_4, credit); //wait for qfvi pin.QFVI4_CH4_HF pulse ready;
		}
		if (credit + 1e-9 < 1)
		{
			UF.Common.GetPinName(pin.QFVI4_CH4_HF, 12, name);
			sprintf(t_name, " %s: timed out while waiting for credit Parallel 4 5A",name);
			UF.Common.InfoMessage(t_name);
		}
		else
		{    
			// Dummy Measure to setup instrument
		    hw.vi->measure_current(pin.QFVI4_CH1_HF, i_chan1, 0.0026); //measure qfvi Qfvi_ch5 for 10 samples every 5.1us averaged into i_chan5                    
			hw.vi->measure_current(pin.QFVI4_CH4_HF, i_chan4, 0); //measure qfvi Qfvi_ch8 for 10 samples every 5.1us averaged into i_chan8

			hw.vi->force_i(pin.QFVI4_CH1_HF, CASE3_TARGET, 15.0, 0, 60); //set qfvi Qfvi_ch5 to fi CASE3_TARGET
			hw.vi->force_i(pin.QFVI4_CH4_HF, CASE5_TARGET, 5.0, 0, 60); //set qfvi Qfvi_ch8 to fi CASE5_TARGET
			hw.vi->gate_on(pin.QFVI4_CH1_HF); //gate qfvi <:Qfvi_ch5,Qfvi_ch8:> on
			hw.vi->gate_on(pin.QFVI4_CH4_HF);
			UF.Timer.Delay(0.0025); //wait(2.5ms)
		    //hw.vi->measure_current(pin.QFVI4_CH1_HF, i_chan1, 0.0026); //measure qfvi Qfvi_ch5 for 10 samples every 5.1us averaged into i_chan5                    
		    hw.vi->measure_current(pin.QFVI4_CH1_HF, i_chan1, 0.001); //measure qfvi Qfvi_ch5 for 10 samples every 5.1us averaged into i_chan5                    
			hw.vi->measure_current(pin.QFVI4_CH4_HF, i_chan4, 10e-6); //measure qfvi Qfvi_ch8 for 10 samples every 5.1us averaged into i_chan8

			hw.vi->force_i(pin.QFVI4_CH1_HF, 0.0, 15.0, 0, 60); //set qfvi <:Qfvi_ch5,Qfvi_ch8:> to fi 0.0ma
			hw.vi->force_i(pin.QFVI4_CH4_HF, 0.0, 5.0, 0, 60);
			//UF.Timer.Delay(0.001); //wait(1ms)
 
			hw.vi->force_v(pin.QFVI4_CH1_HF, 0.0, 60.0, 0, 0.5); //set qfvi <:Qfvi_ch5,Qfvi_ch8:> vrange to r60v vclamps to vmax 60v vmin 0v 
			hw.vi->force_v(pin.QFVI4_CH4_HF, 0.0, 60.0, 0, 0.5); //set qfvi <:Qfvi_ch5,Qfvi_ch8:> vrange to r60v vclamps to vmax 60v vmin 0v 

			hw.vi->gate_off(pin.QFVI4_CH1_HF); //gate qfvi <:Qfvi_ch5,Qfvi_ch8:> off
			hw.vi->gate_off(pin.QFVI4_CH4_HF);

			//UF.DataLog.SetSubtestLimitMinMaxDouble(index, 1, 1, LOW_LIMIT_CASE3, HIGH_LIMIT_CASE3);
			UF.DataLog.SetSubtestLimitMinMaxDouble(index, 1, 1, LOW_LIMIT_CASE3, 7.6);
			UF.DataLog.smartDatalog(i_chan1, POWER_UNIT, index++, pin.QFVI4_CH1_HF);   
			
			UF.DataLog.SetSubtestLimitMinMaxDouble(index, 1, 1, LOW_LIMIT_CASE5, 2.6);
			UF.DataLog.smartDatalog(i_chan4, POWER_UNIT, index++, pin.QFVI4_CH4_HF);

			if (StoreResults)
			{
				strcpy(PlotTName,"..\\QFVI_SVM\\Data_Files\\Parallel\\PLA_");	
				strcpy(PlotSTName,"60v_15A");
				strcat(PlotTName, PlotSTName);
				i_chan1.SaveToFile(PlotTName);
				strcpy(PlotTName,"..\\QFVI_SVM\\Data_Files\\Parallel\\PLSA_");	
				strcpy(PlotSTName,"60v_5A");
				strcat(PlotTName, PlotSTName);
				i_chan4.SaveToFile(PlotTName);

			}
		}
	}
//execute_me = true;
//if (execute_me)
//{
// ---------------------------------------------------------------------------------------------------
//CASE 5 : Ch 5 Master; Ch 6 Slave in parallel IN SERIES WITH Ch 7 Master; Ch 8 Slave in parallel
// ---------------------------------------------------------------------------------------------------
	index = 7;
    hw.relay->open(pin.CBIT10); //Load R = 24 Ohms
    hw.relay->open(pin.CBIT12); //open digital cbit FX_CBIT4
    hw.relay->open(pin.CBIT13); //open digital cbit FX_CBIT1
    hw.relay->close(pin.CBIT11); //close ovi chan CBIT8 cbit
    hw.relay->close(pin.CBIT15); //close digital cbit FX_CBIT3
    hw.relay->close(pin.CBIT39); //close ovi chan CBIT15 cbit
    hw.relay->close(pin.CBIT40); //close ovi chan CBIT16 cbit
    hw.relay->close(pin.CBIT14); //close digital cbit FX_CBIT2

    UF.Timer.Delay(0.001); //wait(2ms)             

    //hw.vi->configure(pin.QFVI4_CH1_HF, 60, 5); //set qfvi Qfvi_ch5 to independent -- makes all channels independent
    hw.vi->configure(pin.QFVI4_CH1_HF, 120, 10); //set qfvi Qfvi_ch5 to ganged vmax 120V imax 10A 
	hw.vi->disable_alarm_checking();
	hw.vi->set_power_region(pin.QFVI4_CH1_HF, -2, 120);
	hw.vi->clear_alarm_status(pin.QFVI4_CH1_HF);
	hw.vi->set_bandwidth(pin.QFVI4_CH1_HF, bandwidth); //set qfvi <:Qfvi_ch5:> bandwidth to 80KHz  
	hw.vi->set_dc(pin.QFVI4_CH1_HF, 0.0, 120.0, 10, 10); //set qfvi Qfvi_ch5 vrange to 120v vclamps to vmax 120v vmin -1v          
	hw.vi->gate_off( pin.QFVI4_CH1_HF);      
	//hw.vi->disconnect(pin_group.QFVI4_CHAN1);	// For debug

    //Force Voltage MEASURE CURRENT & MEASURE VOLTAGE -----------------
	UF.Timer.Delay(0.001);
    credit = 0;
	time = 0;
    while (credit + 1e-9 < 1 && time < 80e-3)
	{
		time += 100e-6;
		UF.Timer.Delay(0.0001);
		hw.QFVI->get_gate_credit(alias.QFVI_F4_L13, QFVI_CH_1, credit); //wait for qfvi pin.QFVI4_CH1_HF pulse ready;
	}
	if (credit + 1e-9 < 1)
	{
		UF.Common.GetPinName(pin.QFVI4_CH1_HF, 12, name);
		sprintf(t_name, " %s: timed out while waiting for credit Parallel 10A 2",name);
		UF.Common.InfoMessage(t_name);
	}
	else
	{    
		// Dummy Measure to setup instrument
		hw.vi->measure_current(pin.QFVI4_CH1_HF, i_chan1, 0.0025); //measure qfvi Qfvi_ch5 for 10 samples every 5.1us averaged into i_chan5                    
		//hw.vi->measure_current(pin.QFVI4_CH4_HF, i_chan4, 0); //measure qfvi Qfvi_ch8 for 10 samples every 5.1us averaged into i_chan8
		//set qfvi Qfvi_ch5 to force v measure i 
		hw.vi->force_v(pin.QFVI4_CH1_HF, 120.0, 120.0, -10, 10); //set qfvi Qfvi_ch5 to fv 120v
		//hw.vi->force_v(pin.QFVI4_CH1_HF, 20.0, 120.0, -10, 10); //set qfvi Qfvi_ch5 to fv 120v
		hw.vi->gate_on(pin.QFVI4_CH1_HF);
		//gate qfvi Qfvi_ch5 on
		////UF.Timer.Delay(0.00045); //wait(450us)
		UF.Timer.Delay(0.001); //wait(2ms)
		//hw.vi->measure_voltage(pin.QFVI4_CH1_HF, v_chan1,0.002,120 ); //120e-6measure qfvi Qfvi_ch5 for 10 samples every 5.1us averaged into v_chan5
		hw.vi->measure_current(pin.QFVI4_CH1_HF, i_chan1, 0.002); //measure qfvi Qfvi_ch5 for 10 samples every 5.1us averaged into i_chan5

		//set qfvi Qfvi_ch5 to measure v max 120v
		UF.Timer.Delay(0.00004); //wait(40us)
		hw.vi->measure_voltage(pin.QFVI4_CH1_HF, v_chan1,0,120 ); //120e-6measure qfvi Qfvi_ch5 for 10 samples every 5.1us averaged into v_chan5
	                
		hw.vi->force_v(pin.QFVI4_CH1_HF, 0.0, 120.0, -10, 10); //set qfvi Qfvi_ch5 to fv 0.0v
	//	UF.Timer.Delay(0.001); //wait(1ms)
	    hw.vi->gate_off(pin.QFVI4_CH1_HF);
		UF.DataLog.SetSubtestLimitMinMaxDouble(index, 1, 1, V_limit_low, V_limit_high);
		UF.DataLog.smartDatalog(v_chan1, POWER_UNIT, index++, pin.QFVI4_CH1_HF);     
		
		//UF.DataLog.SetSubtestLimitMinMaxDouble(index, 1, 1, (V_limit_low)/(LOAD_RESTANCE*1.025), (V_limit_high)/(LOAD_RESTANCE*0.99));
		UF.DataLog.SetSubtestLimitMinMaxDouble(index, 1, 1, 4.825, (V_limit_high)/(LOAD_RESTANCE*0.99));
		UF.DataLog.smartDatalog(i_chan1, POWER_UNIT, index++, pin.QFVI4_CH1_HF);

		if (StoreResults)
		{
			strcpy(PlotTName,"..\\QFVI_SVM\\Data_Files\\Parallel\\PL_");
			strcpy(PlotSTName,"120v_10A");
			strcat(PlotTName, PlotSTName);
			i_chan1.SaveToFile(PlotTName);
		}
	}

execute_me = false;
if (execute_me)
{
	index = 9;
	UF.Timer.Delay(80e-3); //wait(20ms) -- debug
	hw.vi->clear_alarm_status(pin.QFVI4_CH1_HF);
	
    //Force Current MEASURE CURRENT & MEASURE VOLTAGE -----------------
    credit = 0;
	time = 0;
    while (credit + 1e-9 < 1 && time < 80e-3)
	{
		time += 100e-6;
		UF.Timer.Delay(0.0001);
		hw.QFVI->get_gate_credit(alias.QFVI_F4_L13, QFVI_CH_1, credit); //wait for qfvi pin.QFVI4_CH1_HF pulse ready;
	}
	if (credit + 1e-9 < 1)
	{
		UF.Common.GetPinName(pin.QFVI4_CH1_HF, 12, name);
		sprintf(t_name, " %s: timed out while waiting for credit Parallel 1",name);
		UF.Common.InfoMessage(t_name);
	}
	else
	{    
		//set qfvi Qfvi_ch5 to force i measure i            
		//UF.Timer.Delay(0.00004); //wait(40us)
		//hw.vi->force_i(pin.QFVI4_CH1_HF, 2.5, 10.0, -2, 120); //set qfvi Qfvi_ch5 to fi 2.5
		hw.vi->force_i(pin.QFVI4_CH1_HF, 2.5, 10.0, -1, 60); //set qfvi Qfvi_ch5 to fi 2.5 //AA
		//hw.vi->force_i(pin.QFVI4_CH1_HF, 0.25, 10.0, -2, 120); //set qfvi Qfvi_ch5 to fi 2.5

		hw.vi->gate_on(pin.QFVI4_CH1_HF);
		//UF.Timer.Delay(0.004); //wait(4ms)
		hw.vi->measure_current(pin.QFVI4_CH1_HF, i_chan1, 0.0043); //measure qfvi Qfvi_ch5 for 10 samples every 5.1us  into i_chan5
		//set qfvi Qfvi_ch5 to measure v max 120v
		//UF.Timer.Delay(0.00004); //wait(40us)
		hw.vi->measure_voltage(pin.QFVI4_CH1_HF, v_chan1, 0, 120); //120e-6measure qfvi Qfvi_ch5 for 10 samples every 5.1us  into v_chan5
	    
		//hw.vi->force_i(pin.QFVI4_CH1_HF, 0.0, 10.0, -1, 120); //set qfvi Qfvi_ch5 to fi 0.0ma
		hw.vi->force_i(pin.QFVI4_CH1_HF, 0.0, 10.0, -1, 60); //set qfvi Qfvi_ch5 to fi 0.0ma //AA

		//UF.Timer.Delay(0.001); //wait(1ms)
		hw.vi->gate_off(pin.QFVI4_CH1_HF); //gate qfvi Qfvi_ch5 off
		hw.relay->open(pin.CBIT15); //open digital cbit FX_CBIT3
		hw.relay->open(pin.CBIT14); //open digital cbit FX_CBIT2
		hw.relay->open(pin.CBIT11); //open ovi chan CBIT8 cbit
		UF.Timer.Delay(0.002); //wait(2ms)

		UF.DataLog.SetSubtestLimitMinMaxDouble(index, 1, 1, V_limit_low2, V_limit_high2);
		UF.DataLog.smartDatalog(v_chan1, POWER_UNIT, index++, pin.QFVI4_CH1_HF);	            

		UF.DataLog.SetSubtestLimitMinMaxDouble(index, 1, 1, LOW_LIMIT_CASE5*0.90, HIGH_LIMIT_CASE5);
		UF.DataLog.smartDatalog(i_chan1, POWER_UNIT, index++, pin.QFVI4_CH1_HF);   
		
		//UF.DataLog.SetSubtestLimitMinMaxDouble(index, 1, 1, V_limit_low2, V_limit_high2);
		//UF.DataLog.smartDatalog(v_chan1, POWER_UNIT, index++, pin.QFVI4_CH1_HF);
	}               
}
else
{
		index = 9;
		//UF.DataLog.SetSubtestLimitMinMaxDouble(index, 1, 1, LOW_LIMIT_CASE5, HIGH_LIMIT_CASE5);
		//UF.DataLog.smartDatalog(i_chan1, POWER_UNIT, index++, pin.QFVI4_CH1_HF);   
		
		//UF.DataLog.SetSubtestLimitMinMaxDouble(index, 1, 1, V_limit_low2, V_limit_high2);
		//UF.DataLog.smartDatalog(v_chan1, POWER_UNIT, index++, pin.QFVI4_CH1_HF);

}
	//hw.vi->set_dc(pin_group.QFVI4_ALL_pins, 0.0, 60.0, 1, 1); //set qfvi <:Qfvi_ch5,Qfvi_ch7:> vrange to r60v vclamps to vmax 60v vmin 0v 
	UF.Timer.Delay(0.0001);
	hw.vi->gate_off( pin.QFVI4_CH1_HF);
	//hw.vi->gate_off( pin.QFVI4_CH4_HF);

	//hw.vi->disconnect(pin_group.QFVI4_ALL_pins);
	hw.vi->configure(pin.QFVI4_CH1_HF, 60, 5); //set qfvi Qfvi_ch5 to independent -- makes all channels independent
	hw.vi->disable_alarm_checking();
	hw.vi->clear_alarm_status(pin_group.QFVI4_ALL_pins);
	hw.vi->set_power_region(pin.QFVI4_CH1_HF, -1, 60);
	//hw.vi->clear_alarm_status(pin.QFVI4_CH1_HF);

	//hw.vi->set_dc(pin.QFVI4_CH1_HF, 0.0, 60.0, 5, 5); //set qfvi <:Qfvi_ch5,Qfvi_ch7:> vrange to r60v vclamps to vmax 60v vmin 0v 
	//hw.vi->set_dc(pin.QFVI4_CH1_HF, 0.0, 60.0, 5, 5); //set qfvi <:Qfvi_ch5,Qfvi_ch7:> vrange to r60v vclamps to vmax 60v vmin 0v 
	//hw.vi->set_dc(pin.QFVI4_CH3_HF, 0.0, 60.0, 5, 5); //set qfvi <:Qfvi_ch5,Qfvi_ch7:> vrange to r60v vclamps to vmax 60v vmin 0v 
	//hw.vi->set_dc(pin.QFVI4_CH4_HF, 0.0, 60.0, 5, 5); //set qfvi <:Qfvi_ch5,Qfvi_ch7:> vrange to r60v vclamps to vmax 60v vmin 0v 
// Causes alarm

	//hw.vi->set_dc(pin_group.QFVI4_ALL_pins, 0.0, 60.0, 5, 5); //set qfvi <:Qfvi_ch5,Qfvi_ch7:> vrange to r60v vclamps to vmax 60v vmin 0v 
	hw.vi->disconnect(pin_group.QFVI4_ALL_pins);

	hw.relay->open(pin.CBIT10); //open ovi chan CBIT7 cbit
    hw.relay->open(pin.CBIT12); //open digital cbit FX_CBIT4
    hw.relay->open(pin.CBIT13); //open digital cbit FX_CBIT1	hw.relay->open(pin.CBIT39); //open ovi chan CBIT15 cbit
    hw.relay->open(pin.CBIT40); //open ovi chan CBIT16 cbit
    hw.relay->open(pin.CBIT15); //open digital cbit FX_CBIT3 
    hw.relay->open(pin.CBIT14); //open digital cbit FX_CBIT2
    hw.relay->open(pin.CBIT11); //open ovi chan CBIT8 cbit
UF.Timer.Delay(0.002); //wait(2ms)
////////////////////////////end QFVI_Parallel//////////////////////////////////
}
