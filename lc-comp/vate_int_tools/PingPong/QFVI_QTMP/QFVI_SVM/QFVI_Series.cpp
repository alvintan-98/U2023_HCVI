//==============================================================================
// QFVI_Series.cpp (User function)
//
//	void QFVI_Series_user_init(test_function& func)
//	void QFVI_Series(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "QFVI_Series.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void QFVI_Series_user_init(test_function& func)
{
	QFVI_Series_params *ours;
	ours = (QFVI_Series_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void QFVI_Series(test_function& func)
{
	// The two lines below must be the first two in the function.
	QFVI_Series_params *ours;
	ours = (QFVI_Series_params *)func.params;

////////////////////////////QFVI_Series//////////////////////////////////

    int index, Qfvi_ch1, Qfvi_ch2, Qfvi_ch3, Qfvi_ch4;
	int NumSamples = 10;
	//QFVI_CHANNEL_e ch;
	double bandwidth = 80e3;
	double SampleRate = 5.0e-6;
	double credit = 0; 
	double time = 0;
	char name[256];
	char t_name[256];

	#define LOAD_RESTANCE 44
           
    #define CASE1_TARGET 220 //V
    #define LOW_LIMIT_CASE1 (CASE1_TARGET * 0.998) - (240 * 0.002)
    #define HIGH_LIMIT_CASE1 (CASE1_TARGET * 1.002) + (240 * 0.002)
    
    #define CASE1I_TARGET 5 //A
    #define LOW_LIMIT_CASE1_I 4.85 //A
    #define HIGH_LIMIT_CASE1_I 5.15 //A 
    
    #define CASE2_TARGET 165 //V
    #define LOW_LIMIT_CASE2 (CASE2_TARGET * 0.998) - (180 * 0.002)
    #define HIGH_LIMIT_CASE2 (CASE2_TARGET * 1.002) + (180 * 0.002) 
        
    #define CASE3_TARGET 110 //V
    #define LOW_LIMIT_CASE3 (CASE3_TARGET * 0.998) - (120 * 0.002) - ((LOAD_RESTANCE*0.01)*5) //5A 
    #define HIGH_LIMIT_CASE3 (CASE3_TARGET * 1.002) + (120 * 0.002) + ((LOAD_RESTANCE*0.01)*5) //5A 
    
    #define CASE4_TARGET 55 //V
    #define LOW_LIMIT_CASE4 (CASE4_TARGET * 0.998) - (60 * 0.002)
    #define HIGH_LIMIT_CASE4 (CASE4_TARGET * 1.002) + (60 * 0.002)

    //dlog_text("Qfvi Series Test")
    index = 1;
	hw.CBITS->initialize(alias.CBITS_23);
	//hw.QFVI->initialize(alias.QFVI_F3_L14);
	hw.vi->disable_alarm_checking();
                              
	Qfvi_ch1  = pin.QFVI_CH1_HF;
	Qfvi_ch2  = pin.QFVI_CH2_HF;
    Qfvi_ch3  = pin.QFVI_CH3_HF;
    Qfvi_ch4  = pin.QFVI_CH4_HF;
    msDouble v_chan1(Qfvi_ch1, NumSamples);//
	msDouble v_chan3(Qfvi_ch3, NumSamples);
	msDouble v_chan4(Qfvi_ch4, NumSamples);
	msDouble i_chan1(Qfvi_ch1, NumSamples);
	msDouble i_chan3(Qfvi_ch3, NumSamples);
	msDouble i_chan4(Qfvi_ch4, NumSamples);
	msDouble v_ch1_ch3(pin_group.QFVI3_CH1_CH3, NumSamples);
	msDouble i_ch1_ch3(pin_group.QFVI3_CH1_CH3, NumSamples);
	msDouble i_ch1_ch4(pin_group.QFVI3_CH1_CH4, NumSamples);



	//CASE 1 : Ch 1 Master; Ch 2, 3, 4 Slaves
	//Closing relays to make configuration possible 
	hw.vi->disconnect(pin.DVI_CH0_F);
	hw.vi->disconnect(pin.DVI_CH0_S);
 	hw.vi->connect(pin_group.QFVI3_ALL_pins);
//	hw.relay->close(pin_group.CBITS_S4i1);
	hw.relay->close(pin.CBIT3); //close ovi chan CBIT3 cbit 
    hw.relay->close(pin.CBIT5); //close ovi chan CBIT5 cbit 
    hw.relay->close(pin.CBIT6); //close ovi chan CBIT6 cbit -- debug  
	hw.relay->close(pin.CBIT7); //connect ch1 & ch
   // UF.Timer.Delay(0.002); //wait(2ms)
    
	hw.vi->configure(Qfvi_ch1, 240, 5); //set qfvi Qfvi_ch1 to ganged vmax 240V imax 5A 
	hw.vi->disable_alarm_checking();
	hw.vi->clear_alarm_status(Qfvi_ch1);//py
	hw.vi->set_power_region(Qfvi_ch1, -4, 240); //py set qfvi Qfvi_ch1 rails to min -1V max 240V
	
    msBool status(Qfvi_ch1);
	hw.vi->is_instrument_ready(Qfvi_ch1, 100e-3, status); //wait for qfvi Qfvi_ch1 rails ready
	if (status == 0)
	{
		UF.Common.GetPinName(Qfvi_ch1, 11, name);
		sprintf(t_name, " %s: instrument is not ready Series 240V",name);
		UF.Common.InfoMessage(t_name);
	}
	else
	{

		hw.vi->set_bandwidth(Qfvi_ch1, bandwidth); //set qfvi Qfvi_ch1 bandwidth to 80KHz

		//hw.vi->force_i(Qfvi_ch1, 0.0, 5.0, -1, 240);
		hw.vi->force_i(Qfvi_ch1, 0.0, 5.0, -1, 60); //AA
		hw.vi->force_v(Qfvi_ch1, 0.0, 240.0, -5.0, 5.0); //set qfvi Qfvi_ch1 irange to r5a iclamps to imax 5a imin -5a
		//set qfvi Qfvi_ch1 to measure v max 240V         
		hw.vi->clear_alarm_status(Qfvi_ch1); //clear qfvi Qfvi_ch1 alarms
		//gate qfvi Qfvi_ch1 on    
		//hw.vi->gate_on(Qfvi_ch1);//py
		UF.Timer.Delay(6.5e-3); //wait(6.5ms)//PY
		while (credit + 1e-9 < 1 && time < 80e-3)
		{
			time += 100e-6;
			UF.Timer.Delay(0.0001);
			hw.QFVI->get_gate_credit(alias.QFVI_F3_L14, QFVI_CH_1, credit); //wait for qfvi Qfvi_ch pulse ready;
		}
		if (credit + 1e-9 < 1)
		{
			UF.Common.GetPinName(Qfvi_ch1, 11, name);
			sprintf(t_name, " %s: timed out while waiting for credit Series 240V",name);
			UF.Common.InfoMessage(t_name);
		}
		else
		{
			hw.QFVI->set_sample_period(alias.QFVI_F3_L14, QFVI_CH_1, SampleRate);
			hw.vi->clear_alarm_status(Qfvi_ch1);
			hw.vi->force_v(Qfvi_ch1, CASE1_TARGET, 240, -5.0, 5.0); //set qfvi Qfvi_ch1 to fv CASE1_TARGET
			hw.vi->gate_on(Qfvi_ch1);
			//UF.Timer.Delay(6.5e-3); //wait(6.5ms)
			hw.vi->clear_alarm_status(Qfvi_ch1);
			hw.vi->measure_voltage(Qfvi_ch1, v_chan1, 0.0065, 240); ////py240.0measure qfvi Qfvi_ch1 for 10 samples every 5.1us averaged into v_chan1                
			hw.vi->clear_alarm_status(Qfvi_ch1);

			hw.vi->measure_current(Qfvi_ch1, i_chan1,0.0000001 ); //500e-6 measure qfvi Qfvi_ch1 for 10 samples every 5.1us averaged into i_chan1     
			hw.vi->force_v(Qfvi_ch1, 0.0, 240, -5, 5); //set qfvi Qfvi_ch1 to fv 0.0
			UF.Timer.Delay(0.0025); //wait(2.5ms)//py
			hw.vi->gate_off(Qfvi_ch1); //gate qfvi Qfvi_ch1 off
			hw.vi->clear_alarm_status(Qfvi_ch1);

			UF.DataLog.SetSubtestLimitMinMaxDouble(index, 1, 1, LOW_LIMIT_CASE1, HIGH_LIMIT_CASE1);
			UF.DataLog.smartDatalog(v_chan1, POWER_UNIT, index++, Qfvi_ch1);

			UF.DataLog.SetSubtestLimitMinMaxDouble(index, 1, 1, LOW_LIMIT_CASE1_I, HIGH_LIMIT_CASE1_I);
			UF.DataLog.smartDatalog(i_chan1, POWER_UNIT, index, Qfvi_ch1);
		        
			hw.relay->open(pin.CBIT6); //open ovi chan CBIT6 cbit -- debug
		}
		index = 3;
		//CASE 2 : Ch 1 Master; Ch 2, 3 Slaves 
		//Closing relays to make configuration possible 
		hw.relay->open(pin.CBIT5); //open ovi chan CBIT5 cbit 
		hw.relay->close(pin.CBIT4); //close ovi chan CBIT4 cbit
		UF.Timer.Delay(0.002); //wait(2ms) 

		hw.vi->configure(Qfvi_ch1, 180, 5); //set qfvi Qfvi_ch1 to ganged vmax 180V imax 5A
		hw.vi->disable_alarm_checking();
		hw.vi->clear_alarm_status(Qfvi_ch1);//py
		hw.vi->set_power_region(Qfvi_ch1, -1, 180); //set qfvi Qfvi_ch1 rails to min -1V max 180V
		hw.vi->set_bandwidth(Qfvi_ch1, bandwidth); //set qfvi Qfvi_ch1 bandwidth to 80KHz
		hw.vi->force_v(Qfvi_ch1, 0.0, 180.0, -5, 5); //set qfvi Qfvi_ch1 irange to r5a iclamps to imax 5a imin -5a
		UF.Timer.Delay(0.002); //wait(2ms)
	         
		//set qfvi Qfvi_ch1 to measure v max 180V 
		hw.vi->clear_alarm_status(Qfvi_ch1); //clear qfvi Qfvi_ch1 alarms
		//gate qfvi Qfvi_ch1 on
		//hw.vi->gate_on(Qfvi_ch1);
		credit = 0;
		time = 0;
		while (credit + 1e-9 < 1 && time < 80e-3)
		{
			time += 100e-6;
			UF.Timer.Delay(0.0001);
			hw.QFVI->get_gate_credit(alias.QFVI_F3_L14, QFVI_CH_1, credit); //wait for qfvi Qfvi_ch pulse ready;
		}
		if (credit + 1e-9 < 1)
		{
			UF.Common.GetPinName(Qfvi_ch1, 11, name);
			sprintf(t_name, " %s: timed out while waiting for credit Series 180V",name);
			UF.Common.InfoMessage(t_name);
		}
		else
		{
			hw.QFVI->set_sample_period(alias.QFVI_F3_L14, QFVI_CH_1, SampleRate);

			hw.vi->force_v(Qfvi_ch1, CASE2_TARGET, 180, -5.0, 5.0); //set qfvi Qfvi_ch1 to fv CASE2_TARGET
			hw.vi->gate_on(Qfvi_ch1);
			//UF.Timer.Delay(5.5e-3); //wait(6.5ms)               

			hw.vi->measure_voltage(Qfvi_ch1, v_chan1, 5.5e-3, 180.0); //120e-6measure qfvi Qfvi_ch1 for 10 samples every 5.1us averaged into v_chan1    
			//set qfvi Qfvi_ch1 to measure i                         
			//wait(100us)
			hw.QFVI->set_sample_period(alias.QFVI_F3_L14, QFVI_CH_1, SampleRate);
			hw.vi->measure_current(Qfvi_ch1, i_chan1, 120e-6); //measure qfvi Qfvi_ch1 for 10 samples every 5.1us averaged into i_chan1     
			hw.vi->force_v(Qfvi_ch1, 0.0, 180, -5, 5); //set qfvi Qfvi_ch1 to fv 0.0
			//UF.Timer.Delay(0.0025); //wait(2.5ms)
			hw.vi->gate_off(Qfvi_ch1); //gate qfvi Qfvi_ch1 off
		       
			UF.DataLog.SetSubtestLimitMinMaxDouble(index, 1, 1, LOW_LIMIT_CASE2, HIGH_LIMIT_CASE2);
			UF.DataLog.smartDatalog(v_chan1, POWER_UNIT, index++, Qfvi_ch1);
			
			UF.DataLog.SetSubtestLimitMinMaxDouble(index, 1, 1, LOW_LIMIT_CASE1_I, HIGH_LIMIT_CASE1_I);
			UF.DataLog.smartDatalog(i_chan1, POWER_UNIT, index, Qfvi_ch1);
		}
		index = 5;
		//CASE 3 : Ch 1 Master; Ch 2 Slave AND Ch 3 Master; Ch 4 Slave
		//Closing relays to make configuration possible 
		hw.relay->open(pin.CBIT3); //open ovi chan CBIT3 cbit 
		hw.relay->open(pin.CBIT4); //open ovi chan CBIT4 cbit 
		hw.relay->close(pin.CBIT2); //close ovi chan CBIT2 cbit 
		hw.relay->close(pin.CBIT5); //close ovi chan CBIT5 cbit

		UF.Timer.Delay(0.002); //wait(2ms) 
		hw.vi->configure(pin_group.QFVI3_CH1_CH3, 120.0, 5.0);
		hw.vi->disable_alarm_checking();
		hw.vi->clear_alarm_status(pin_group.QFVI3_CH1_CH3);//py
		hw.vi->set_power_region(pin_group.QFVI3_CH1_CH3, -2.0, 120.0);//set qfvi <:Qfvi_ch1,Qfvi_ch3:> rails to min -1V max 120V
		hw.vi->set_bandwidth(pin_group.QFVI3_CH1_CH3, bandwidth);//set qfvi <:Qfvi_ch1,Qfvi_ch3:> bandwidth to 80KHz

		hw.vi->force_v(pin_group.QFVI3_CH1_CH3, 0.0, 120.0, -5.0, 5.0);//set qfvi <:Qfvi_ch1,Qfvi_ch3:> irange to 5a iclamps to imax 5a imin -5a
		UF.Timer.Delay(0.002); //wait(2ms)
	
		//set qfvi <:Qfvi_ch1,Qfvi_ch3:> to measure v max 120V    
		//set qfvi <:Qfvi_ch1,Qfvi_ch3:> to measure i -- debug
		hw.vi->clear_alarm_status(pin_group.QFVI3_CH1_CH3);//clear qfvi <:Qfvi_ch1, Qfvi_ch3:> alarms
		//gate qfvi <:Qfvi_ch1, Qfvi_ch3:> on
	   // hw.vi->gate_on(pin_group.QFVI3_CH1_CH3);//py

		credit = 0;
		time = 0;
		while (credit + 1e-9 < 1 && time < 80e-3)
		{
			time += 100e-6;
			UF.Timer.Delay(0.0001);
			hw.QFVI->get_gate_credit(alias.QFVI_F3_L14, QFVI_CH_1, credit); //wait for qfvi Qfvi_ch pulse ready;
		}
		if (credit + 1e-9 < 1)
		{
			UF.Common.GetPinName(Qfvi_ch1, 11, name);
			sprintf(t_name, " %s: timed out while waiting for credit CH1 Series 120V",name);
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
				hw.QFVI->get_gate_credit(alias.QFVI_F3_L14, QFVI_CH_3, credit); //wait for qfvi Qfvi_ch pulse ready;
			}
			if (credit + 1e-9 < 1)
			{
				UF.Common.GetPinName(Qfvi_ch3, 11, name);
				sprintf(t_name, " %s: timed out while waiting for credit CH3 Series 120V",name);
				UF.Common.InfoMessage(t_name);
			}
			else
			{
				hw.QFVI->set_sample_period(alias.QFVI_F3_L14, QFVI_CH_1 | QFVI_CH_3, SampleRate);
				hw.vi->force_v(pin_group.QFVI3_CH1_CH3, CASE3_TARGET, 120, -5, 5); //set qfvi <:Qfvi_ch1,Qfvi_ch3:> to fv CASE3_TARGET
				//hw.vi->force_v(pin_group.QFVI3_CH1_CH3, 1.0, 120, -5, 5); //set qfvi <:Qfvi_ch1,Qfvi_ch3:> to fv CASE3_TARGET

				hw.vi->gate_on(pin_group.QFVI3_CH1_CH3);//py
				hw.vi->clear_alarm_status(pin_group.QFVI3_CH1_CH3);//py
				//UF.Timer.Delay(0.0065); //py wait(6.5ms)			                    
				hw.vi->measure_voltage(pin_group.QFVI3_CH1_CH3, v_ch1_ch3, 0.0065, 120.0); //py120e-6measure qfvi Qfvi_ch1/3 for 10 samples every 5.1us averaged into v_chan1
				//set qfvi <:Qfvi_ch1, Qfvi_ch3:> to measure i                            
				//wait(100us)
				//UF.Timer.Delay(0.1);//py
				hw.vi->clear_alarm_status(pin_group.QFVI3_CH1_CH3);//py
				hw.vi->measure_current(pin_group.QFVI3_CH1_CH3, i_ch1_ch3,0.0000001 ); //py120e-6measure qfvi Qfvi_ch1/3 for 10 samples every 5.1us averaged into i_chan1    
				
				hw.vi->force_v(pin_group.QFVI3_CH1_CH3, 0.0, 120.0, -5.0, 5.0);//set qfvi <:Qfvi_ch1,Qfvi_ch3:> to fv 0.0
				//UF.Timer.Delay(0.0025); //py wait(2.5ms)
				hw.vi->gate_off(pin_group.QFVI3_CH1_CH3); //gate qfvi <:Qfvi_ch1,Qfvi_ch3:> off
				
				SetSubtestLimitMinMaxDouble(index, 1, 1, LOW_LIMIT_CASE3, HIGH_LIMIT_CASE3);
				smartDatalog(v_ch1_ch3, POWER_UNIT, index++, Qfvi_ch1);    
			    
				SetSubtestLimitMinMaxDouble(index, 1, 1, LOW_LIMIT_CASE1_I, HIGH_LIMIT_CASE1_I);
				smartDatalog(i_ch1_ch3, POWER_UNIT, index++, Qfvi_ch1);
			    
				SetSubtestLimitMinMaxDouble(index, 1, 1, LOW_LIMIT_CASE3, HIGH_LIMIT_CASE3);
				smartDatalog(v_ch1_ch3, POWER_UNIT, index++, Qfvi_ch3);
			    
				SetSubtestLimitMinMaxDouble(index, 1, 1, LOW_LIMIT_CASE1_I, HIGH_LIMIT_CASE1_I);
				smartDatalog(i_ch1_ch3, POWER_UNIT, index, Qfvi_ch3);
			}
		}
	
		index = 9; 
		msBool status4(Qfvi_ch4);
		//CASE 4 : Ch 1 Master; Ch 2, 3 Slaves -- Ch 4 alone
		//Closing relays to make configuration possible 
	
		hw.relay->open(pin.CBIT2); //open ovi chan CBIT2 cbit 
		hw.relay->open(pin.CBIT5); //open ovi chan CBIT5 cbit 
		hw.relay->close(pin.CBIT3); //close ovi chan CBIT3 cbit 
		hw.relay->close(pin.CBIT4); //close ovi chan CBIT4 cbit 
		hw.vi->configure(Qfvi_ch1, 180, 5); //set qfvi Qfvi_ch1 to ganged vmax 180V imax 5A
		hw.vi->configure(Qfvi_ch4, 60, 5); //set qfvi Qfvi_ch1 to ganged vmax 180V imax 5A
		hw.vi->disable_alarm_checking();
		hw.vi->clear_alarm_status(Qfvi_ch1);//py
		hw.vi->clear_alarm_status(Qfvi_ch4);//py

		hw.vi->set_power_region(Qfvi_ch1, -3, 180); //py set qfvi Qfvi_ch1 rails to min -1V max 180V
		hw.vi->set_power_region(Qfvi_ch4, -1, 60); //set qfvi Qfvi_ch4 rails to min -1V max 60V 
		hw.vi->set_bandwidth(pin_group.QFVI3_CH1_CH4, bandwidth); //set qfvi <:Qfvi_ch1,Qfvi_ch4:> bandwidth to 80KHz
		hw.vi->force_v(Qfvi_ch1, 0.0, 180.0, -5, 5); //set qfvi Qfvi_ch1 irange to r5a iclamps to imax 5a imin -5a
		hw.vi->force_v(Qfvi_ch4, 0.0, 60.0, -5, 5); //set qfvi Qfvi_ch4 irange to r5a iclamps to imax 5a imin -5a
		//UF.Timer.Delay(0.002); //wait(2ms)
		hw.vi->clear_alarm_status(Qfvi_ch1);//py
		hw.vi->is_instrument_ready(Qfvi_ch4, 80e-3, status4);
		if (status4 == 0)
		{
			UF.Common.GetPinName(Qfvi_ch4, 12, name);
			sprintf(t_name, " %s: QFVI_Series: instrument is not ready",name);
			UF.Common.InfoMessage(t_name);
		}
		else
		{

			//set qfvi Qfvi_ch1 to measure v max 180V
			//set qfvi Qfvi_ch4 to measure v max 60V    
			//gate qfvi <:Qfvi_ch1,Qfvi_ch4:> on
			//hw.vi->gate_on(pin_group.QFVI3_CH1_CH4);
			UF.Timer.Delay(0.002);
			credit = 0;
			time = 0;
			while (credit + 1e-9 < 1 && time < 80e-3)
			{
				time += 100e-6;
				UF.Timer.Delay(0.0001);
				hw.QFVI->get_gate_credit(alias.QFVI_F3_L14, QFVI_CH_1, credit); //wait for qfvi Qfvi_ch pulse ready;
			}
			if (credit + 1e-9 < 1)
			{
				UF.Common.GetPinName(Qfvi_ch1, 11, name);
				sprintf(t_name, " %s: QFVI_Series: timed out while waiting for credit",name);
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
					hw.QFVI->get_gate_credit(alias.QFVI_F3_L14, QFVI_CH_4, credit); //wait for qfvi Qfvi_ch pulse ready;
				}
				if (credit + 1e-9 < 1)
				{
					UF.Common.GetPinName(Qfvi_ch4, 11, name);
					sprintf(t_name, " %s: QFVI_Series: timed out while waiting for credit",name);
					UF.Common.InfoMessage(t_name);
				}   
				else
				{
					hw.QFVI->set_sample_period(alias.QFVI_F3_L14, QFVI_CH_1 | QFVI_CH_4, SampleRate);
					hw.vi->force_v(Qfvi_ch1, CASE2_TARGET, 180, -5, 5); //set qfvi Qfvi_ch1 to fv CASE2_TARGET
					hw.vi->force_v(Qfvi_ch4, CASE4_TARGET, 60, -5, 5); //set qfvi Qfvi_ch4 to fv CASE4_TARGET
					hw.vi->clear_alarm_status(pin_group.QFVI3_CH1_CH4);//py
					//UF.Timer.Delay(0.0025); //py wait(2.5ms)                   
					hw.vi->gate_on(pin_group.QFVI3_CH1_CH4);
					hw.vi->clear_alarm_status(pin_group.QFVI3_CH1_CH4);//py
					hw.vi->measure_voltage(Qfvi_ch1, v_chan1, 0.0025, 180.0); //100e-6measure qfvi Qfvi_ch1 for 10 samples every 5.1us averaged into v_chan1
					hw.vi->measure_voltage(Qfvi_ch4, v_chan4, 100e-6, 60.0); //measure qfvi Qfvi_ch4 for 10 samples every 5.1us averaged into v_chan4
				    hw.vi->clear_alarm_status(pin_group.QFVI3_CH1_CH4);//py
					//set qfvi <:Qfvi_ch1,Qfvi_ch4:> to measure i                            
					//wait(100us)
					hw.vi->measure_current(pin_group.QFVI3_CH1_CH4, i_ch1_ch4, 100e-6); //measure qfvi Qfvi_ch1 for 10 samples every 5.1us averaged into i_chan1     
					
					hw.vi->force_v(Qfvi_ch1, 0.0, 180, -5, 5); //set qfvi <:Qfvi_ch1,Qfvi_ch4:> to fv 0.0
					hw.vi->force_v(Qfvi_ch4, 0.0, 60, -5, 5); //
					//UF.Timer.Delay(0.0025); //wait(2.5ms)

					hw.vi->gate_off(pin_group.QFVI3_CH1_CH4); //gate qfvi <:Qfvi_ch1,Qfvi_ch4:> off
		
					SetSubtestLimitMinMaxDouble(index, 1, 1, LOW_LIMIT_CASE2, HIGH_LIMIT_CASE2);
					smartDatalog(v_chan1, POWER_UNIT, index++, Qfvi_ch1);   
				    
					SetSubtestLimitMinMaxDouble(index, 1, 1, LOW_LIMIT_CASE1_I, HIGH_LIMIT_CASE1_I);
					smartDatalog(i_ch1_ch4, POWER_UNIT, index++, Qfvi_ch1);
				    
					SetSubtestLimitMinMaxDouble(index, 1, 1, LOW_LIMIT_CASE4, HIGH_LIMIT_CASE4);
					smartDatalog(v_chan4, POWER_UNIT, index++, Qfvi_ch4);
				    
					SetSubtestLimitMinMaxDouble(index, 1, 1, LOW_LIMIT_CASE1_I, HIGH_LIMIT_CASE1_I);
					smartDatalog(i_ch1_ch4, POWER_UNIT, index++, Qfvi_ch4);
				    
					hw.relay->open(pin.CBIT3); //open ovi chan CBIT3 cbit 
					hw.relay->open(pin.CBIT4); //open ovi chan CBIT4 cbit
					UF.Timer.Delay(0.002); //wait(2ms) 
				}
			}
		}
	}

    hw.relay->open(pin.CBIT3); 
    hw.relay->open(pin.CBIT5); 
    hw.relay->open(pin.CBIT6); 
	hw.relay->open(pin.CBIT7);

	hw.vi->configure(pin_group.QFVI3_CH1_CH4, 60, 5); //set qfvi vmax 60V imax 5A
	hw.vi->disable_alarm_checking();
	hw.vi->clear_alarm_status(pin_group.QFVI3_ALL_pins);
	hw.vi->set_power_region(pin_group.QFVI3_ALL_pins, -1.0, 60.0);//set qfvi <:Qfvi_ch1,Qfvi_ch3:> rails to min -1V max 120V

	// Turn Off QFVI Slot3_14
	hw.vi->force_v(pin.QFVI_CH1_HF, 0.0, 60.0, -5e-6, 5e-6); //set qfvi Qfvi_ch to fv 0.0v max r60v;
	hw.vi->force_v(pin.QFVI_CH2_HF, 0.0, 60.0, -5e-6, 5e-6); //set qfvi Qfvi_ch to fv 0.0v max r60v;
	hw.vi->force_v(pin.QFVI_CH3_HF, 0.0, 60.0, -5e-6, 5e-6); //set qfvi Qfvi_ch to fv 0.0v max r60v;
	hw.vi->force_v(pin.QFVI_CH4_HF, 0.0, 60.0, -5e-6, 5e-6); //set qfvi Qfvi_ch to fv 0.0v max r60v;

////////////////////////////QFVI_Series//////////////////////////////////
}
