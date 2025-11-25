//==============================================================================
// V_Supp_Mode.cpp (User function)
//
//	void V_Supp_Mode_user_init(test_function& func)
//	void V_Supp_Mode(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "V_Supp_Mode.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void V_Supp_Mode_user_init(test_function& func)
{
	V_Supp_Mode_params *ours;
	ours = (V_Supp_Mode_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void V_Supp_Mode(test_function& func)
{
	// The two lines below must be the first two in the function.
	V_Supp_Mode_params *ours;
	ours = (V_Supp_Mode_params *)func.params;

/////////////////////////////V_Supp_Mode//////////////////////////////////
//Test to see if 1.5 Amps can be achieved through 4 different voltages in balanced, unipolar, and bipolar modes

    int i, j, index, Qfvi_ch, Qfvi_ch_connect;
	int NumSamples = 100;
	double SampleRate = 5.0e-6;	
	double bandwidth = 80e3;
	double force_voltage;
	QFVI_CHANNEL_e ch;
	double credit = 0;
	double time = 0;
	double offtime = 80e-3, WaitTime = 100e-3;
	double Rload, LLimit, ULimit;
	char name[256];
	char t_name[256];
	char PlotTName[64], PlotSTName[32];
	boolean StoreResults = false;

	#define NUM_STEP 4			// 4 Voltage Levels per Range
	#define NUM_Test_Chans 4	// 4 Channels per Board
	#define Num_Tests 12  
    #define Fv_V1 5.7 // 5.7 // Volts  
    #define Fv_V2 9.0 //10.5
    #define Fv_V3 12.0 //15.75
    #define Fv_V4 20.0 //25
    #define Fv_V5 45.4 //59.4
    #define Fv_V6 -5.7 //-5.7
    #define Fv_V7 -9.0 //-10.5
    #define Fv_V8 -20.0 //-25
    #define Fv_V9 -45.4 //-59.4

    //dlog_text("Voltage Supply Mode")
	//hw.CBITS->initialize(alias.CBITS_23);
	//hw.QFVI->initialize(alias.QFVI_F3_L14);
	hw.vi->disable_alarm_checking();
    
//write data to a array
	double Fv_Step_balanced[NUM_STEP] = {Fv_V1, Fv_V2, Fv_V3, Fv_V4}; //awrite(Fv_Step_balanced, Fv_V1, Fv_V2, Fv_V3, Fv_V4) 
	double Fv_Step_unipolar[NUM_STEP] = {Fv_V1, Fv_V2, Fv_V4, Fv_V5}; //awrite(Fv_Step_unipolar, Fv_V1, Fv_V2, Fv_V4, Fv_V5)
	double Fv_Step_bipolar[NUM_STEP] = {Fv_V6, Fv_V7, Fv_V8, Fv_V9}; //awrite(Fv_Step_bipolar, Fv_V6, Fv_V7, Fv_V8, Fv_V9);
	               
	for(j = 1; j <= NUM_Test_Chans; j++) // Num_Test_Chans
	//for(j = 1; j <= 1; j++) // Num_Test_Chans
	{	
		hw.relay->close(pin.CBIT31); //close digital cbit FX_CBIT16
	    if (j == 1)
		{
			ch = QFVI_CH_1;
			hw.relay->close(pin.CBIT20);				//Connect QFVI Chan to Res Bus
		    Qfvi_ch = pin.QFVI_CH1_HF;
			Qfvi_ch_connect  = pin_group.QFVI_CHAN1;	//Qfvi_ch
		}
 	    else if (j == 2)
		{
			ch = QFVI_CH_2;
		    hw.relay->close(pin.CBIT21); 
			Qfvi_ch = pin.QFVI_CH2_HF;
		    Qfvi_ch_connect  = pin_group.QFVI_CHAN2;

		}
		else if (j == 3)
		{
			ch = QFVI_CH_3;
			hw.relay->close(pin.CBIT22); 
			Qfvi_ch = pin.QFVI_CH3_HF;
		    Qfvi_ch_connect  = pin_group.QFVI_CHAN3;
		}
		else
		{
			ch = QFVI_CH_4;
			hw.relay->close(pin.CBIT23); 
			Qfvi_ch = pin.QFVI_CH4_HF;
		    Qfvi_ch_connect  = pin_group.QFVI_CHAN4;
		}                   
        index = ((j-1)* Num_Tests) + 1;	// Set index for datalog

		hw.vi->set_power_region(Qfvi_ch, -25, 25); //set qfvi Qfvi_ch rails to min -25V max 25V
		UF.Timer.Delay(0.002); //wait(2ms)
 		hw.QFVI->set_sample_period(alias.QFVI_F3_L14, ch, SampleRate);
		hw.QFVI->enable_measure_filter(alias.QFVI_F3_L14,ch);

		hw.vi->connect(Qfvi_ch_connect); //connect qfvi Qfvi_ch remote
		UF.Timer.Delay(0.002); //wait(2ms)
		hw.vi->force_i(Qfvi_ch, 0.0, 5, -25.0, 25.0); //set qfvi Qfvi_ch vrange vclamps to vmax 25v vmin -25v 
		hw.vi->set_bandwidth(Qfvi_ch, bandwidth); //set qfvi Qfvi_ch bandwidth to 80KHz
		//hw.QFVI->set_sample_period(alias.QFVI_F3_L14, ch, SampleRate);
		hw.vi->set_dc(Qfvi_ch, 0.0, 60.0, 5, 5); //set qfvi Qfvi_ch irange to r5a iclamps to imax 5a imin -5a
		//hw.vi->gate_on(Qfvi_ch); //gate qfvi Qfvi_ch on

	//check balanced mode
		//hw.vi->set_power_region(Qfvi_ch, -25, 25); //set qfvi Qfvi_ch rails to min -25V max 25V
		msBool status(Qfvi_ch);
		hw.vi->is_instrument_ready(Qfvi_ch, 80e-3, status); //wait for qfvi Qfvi_ch rails ready
		if(status == 0)
		{
			UF.Common.GetPinName(Qfvi_ch, 11, name);
			sprintf(t_name, " %s: timed out while waiting for rails ready",name);
			UF.Common.InfoMessage(t_name);			
			continue;
		}		
		hw.vi->set_power_region_automatic(Qfvi_ch); //set qfvi Qfvi_ch rails to auto 
		msDouble i_balanced(Qfvi_ch, NumSamples);
    
		for(i = 1; i <= NUM_STEP; i++)
		{
			if (i == 1) //3.8 ohms  -- 5.7V
			{
				strcpy(PlotTName,"..\\Data_Files\\Auto_Mode\\Auto_Balanced_V1_");
				hw.relay->close(pin.CBIT27); //close digital cbit FX_CBIT12
				hw.relay->close(pin.CBIT28); //close digital cbit FX_CBIT13
				hw.relay->close(pin.CBIT29); //close digital cbit FX_CBIT14
				Rload = 3.8;
			}
			else if (i == 2) //7.0 ohms --10.5V
			{
				strcpy(PlotTName,"..\\Data_Files\\Auto_Mode\\Auto_Balanced_V2_");
				hw.relay->close(pin.CBIT26); //close digital cbit FX_CBIT11
				hw.relay->close(pin.CBIT28); //close digital cbit FX_CBIT13
				hw.relay->close(pin.CBIT29); //close digital cbit FX_CBIT14
				hw.relay->close(pin.CBIT30); //close digital cbit FX_CBIT15
				Rload = 7.0;
			}
			else if (i == 3) //10.5 ohms 15.75V
			{
				strcpy(PlotTName,"..\\Data_Files\\Auto_Mode\\Auto_Balanced_V3_");
				hw.relay->close(pin.CBIT26); //close digital cbit FX_CBIT11
				hw.relay->close(pin.CBIT27); //close digital cbit FX_CBIT12
				hw.relay->close(pin.CBIT28); //close digital cbit FX_CBIT13
				hw.relay->close(pin.CBIT38); //close ovi chan CBIT14 cbit
				Rload = 10.5;
			}
			else //17.0 ohms -- 25.5V
			{
				strcpy(PlotTName,"..\\Data_Files\\Auto_Mode\\Auto_Balanced_V4_");
				hw.relay->close(pin.CBIT25); //close digital cbit FX_CBIT10
				hw.relay->close(pin.CBIT27); //close digital cbit FX_CBIT12
				hw.relay->close(pin.CBIT38); //close ovi chan CBIT14 cbit
				hw.relay->close(pin.CBIT29); //close digital cbit FX_CBIT14
				hw.relay->close(pin.CBIT30); //close digital cbit FX_CBIT15
				Rload = 17.0;
			}       
			UF.Timer.Delay(0.002); //wait(2ms)
			force_voltage = Fv_Step_balanced[i - 1];
			credit = 0;
			credit = QFVICreditReport(alias.QFVI_F3_L14, ch, Qfvi_ch, 1.0, offtime);

			UF.Timer.Delay(WaitTime); //wait(9ms)    			
			//hw.vi->force_v(Qfvi_ch, force_voltage, 25.0, -5, 5); //set qfvi Qfvi_ch to fv force_voltage max r25v
			//hw.vi->set_dc(Qfvi_ch, force_voltage, 1.5); //set qfvi Qfvi_ch irange to r5a iclamps to imax 5a imin -5a
			hw.vi->set_dc(Qfvi_ch, force_voltage, 25.0, 1.5, 5.0); //set qfvi Qfvi_ch irange to r5a iclamps to imax 5a imin -5a
			UF.Timer.Delay(WaitTime);
 
			hw.vi->measure_current(Qfvi_ch, i_balanced, 200e-6); //measure qfvi Qfvi_ch
			hw.vi->force_v(Qfvi_ch, 0.0, 25.0, -5, 5); //set qfvi Qfvi_ch to fv 0.0v max r25v
			UF.Timer.Delay(0.001);

			hw.relay->open(pin.CBIT25); //open digital cbit FX_CBIT10
			hw.relay->open(pin.CBIT26); //open digital cbit FX_CBIT11
			hw.relay->open(pin.CBIT27); //open digital cbit FX_CBIT12
			hw.relay->open(pin.CBIT28); //open digital cbit FX_CBIT13
			hw.relay->open(pin.CBIT29); //open digital cbit FX_CBIT14
			hw.relay->open(pin.CBIT30); //open digital cbit FX_CBIT15          
			hw.relay->open(pin.CBIT38); //open ovi chan CBIT14 cbit
			UF.Timer.Delay(0.011); //wait(2ms)

			// Routine for Saving Captured Data for Analysis
			if (StoreResults)
			{			
				strcpy(PlotSTName,"Chan");
				strcat(PlotTName, PlotSTName);
				i_balanced.SaveToFile(PlotTName);
			}

			LLimit = force_voltage / Rload * 0.9;
			ULimit = force_voltage / Rload * 1.1;
			SetSubtestLimitMinMaxDouble(index, 1, 1, LLimit, ULimit);
			smartDatalog(i_balanced, POWER_UNIT, index, Qfvi_ch);
			++index;
		} //end of force voltage ramp       
        UF.Timer.Delay(0.02); //wait(20ms)  -- debug 

	//check unipolar mode positive
		hw.vi->set_power_region(Qfvi_ch, -1, 60); //set qfvi Qfvi_ch rails to min -1V max 60V
		hw.vi->is_instrument_ready(Qfvi_ch, 100e-3, status); //wait for qfvi Qfvi_ch rails ready
		if(status == 0)
		{
			UF.Common.GetPinName(Qfvi_ch, 11, name);
			sprintf(t_name, " %s: timed out while waiting for rails ready",name);
			UF.Common.InfoMessage(t_name);			
			continue;
		}
		hw.vi->set_power_region_automatic(Qfvi_ch); //set qfvi Qfvi_ch rails to auto  
		hw.vi->force_i(Qfvi_ch, 0.0, 5, -1.0, 60.0); //set qfvi Qfvi_ch vrange to r60v vclamps to vmax 60v vmin -1v
		hw.vi->force_v(Qfvi_ch, 0.0, 60.0, -5, 5); //set qfvi Qfvi_ch irange to r5a iclamps to imax 5a imin -5a
		UF.Timer.Delay(0.001); //wait(1ms)
		msDouble i_unipolar(Qfvi_ch, NumSamples);
    
		for(i = 1; i <= NUM_STEP; i++)
		{
			if (i == 1) //3.8 ohms  -- 5.7V
			{
				hw.relay->close(pin.CBIT27); //close digital cbit FX_CBIT12
				hw.relay->close(pin.CBIT28); //close digital cbit FX_CBIT13
				hw.relay->close(pin.CBIT29); //close digital cbit FX_CBIT14
				Rload = 3.8;
			}
			else if (i == 2) //7.0 ohms --10.5V
			{
				hw.relay->close(pin.CBIT26); //close digital cbit FX_CBIT11
				hw.relay->close(pin.CBIT28); //close digital cbit FX_CBIT13
				hw.relay->close(pin.CBIT29); //close digital cbit FX_CBIT14
				hw.relay->close(pin.CBIT30); //close digital cbit FX_CBIT15
				Rload = 7.0;
			}
			else if (i == 3) //17.0 ohms -- 25.5V
			{
				hw.relay->close(pin.CBIT25); //close digital cbit FX_CBIT10
				hw.relay->close(pin.CBIT27); //close digital cbit FX_CBIT12
				hw.relay->close(pin.CBIT38); //close ovi chan CBIT14 cbit
				hw.relay->close(pin.CBIT29); //close digital cbit FX_CBIT14
				hw.relay->close(pin.CBIT30); //close digital cbit FX_CBIT15
				Rload = 17.0;
			}
			else //39.6 ohms -- 59.4V
			{
				hw.relay->open(pin.CBIT31); //open digital cbit FX_CBIT16
				hw.relay->close(pin.CBIT32); //close ovi chan CBIT9 cbit
				Rload = 39.6;
			}
			UF.Timer.Delay(0.002); //wait(2ms)

			force_voltage = Fv_Step_unipolar[i - 1];
			credit = 0;
			credit = QFVICreditReport(alias.QFVI_F3_L14, ch, Qfvi_ch, 1.0, offtime);
			//hw.vi->force_v(Qfvi_ch, force_voltage, 60.0, -5, 5); //set qfvi Qfvi_ch to fv force_voltage max r60v  
			//hw.vi->set_dc(Qfvi_ch, force_voltage, 60.0, -5, 5);
			hw.vi->set_dc(Qfvi_ch, force_voltage, 60.0, 1.5, 5.0); //set qfvi Qfvi_ch irange to r5a iclamps to imax 5a imin -5a
			UF.Timer.Delay(WaitTime); 
        
			hw.vi->measure_current(Qfvi_ch, i_unipolar, 200e-6); //measure qfvi Qfvi_ch for 10 samples every 5.1us averaged into i_unipolar
			hw.vi->force_v(Qfvi_ch, 0.0, 60.0, -5, 5); //set qfvi Qfvi_ch to fv 0.0v max r60v
			UF.Timer.Delay(0.001); //wait(1ms)
           
			hw.relay->open(pin.CBIT25); //open digital cbit FX_CBIT10
			hw.relay->open(pin.CBIT26); //open digital cbit FX_CBIT11
			hw.relay->open(pin.CBIT27); //open digital cbit FX_CBIT12
			hw.relay->open(pin.CBIT28); //open digital cbit FX_CBIT13
			hw.relay->open(pin.CBIT29); //open digital cbit FX_CBIT14
			hw.relay->open(pin.CBIT30); //open digital cbit FX_CBIT15
			hw.relay->open(pin.CBIT32); //open ovi chan CBIT9 cbit
			hw.relay->open(pin.CBIT38); //open ovi chan CBIT14 cbit
			UF.Timer.Delay(0.012); //wait(2ms)

			LLimit = force_voltage / Rload * 0.9;
			ULimit = force_voltage / Rload * 1.1;
			SetSubtestLimitMinMaxDouble(index, 1, 1, LLimit, ULimit);
			smartDatalog(i_unipolar, POWER_UNIT, index, Qfvi_ch);
			++index;
		}        	
		UF.Timer.Delay(0.02); //wait(20ms)  -- debug

	//check unipolar mode negative
		//hw.relay->close(pin.CBIT16); //close digital cbit FX_CBIT16
		hw.vi->set_power_region(Qfvi_ch, -60, 1); //set qfvi Qfvi_ch rails to min -60V max 1V
		hw.vi->is_instrument_ready(Qfvi_ch, 100e-3, status); //wait for qfvi Qfvi_ch rails ready
		hw.vi->set_power_region_automatic(Qfvi_ch); //set qfvi Qfvi_ch rails to auto  
		hw.vi->force_i(Qfvi_ch, 0.0, 5, -60.0, 1.0); //set qfvi Qfvi_ch vrange to r60v vclamps to vmax 1v vmin -60v
		hw.vi->set_dc(Qfvi_ch, 0.0, 60.0, 5, 5); //set qfvi Qfvi_ch irange to r5a iclamps to imax 5a imin -5a
		msDouble i_bipolar(Qfvi_ch, NumSamples);
    
		for(i = 1; i <= NUM_STEP; i++)
		{
			if (i == 1) //3.8 ohms  -- 5.7V
			{
				hw.relay->close(pin.CBIT31); //opened above w/ case 4
				hw.relay->close(pin.CBIT27); //close digital cbit FX_CBIT12
				hw.relay->close(pin.CBIT28); //close digital cbit FX_CBIT13
				hw.relay->close(pin.CBIT29); //close digital cbit FX_CBIT14
				Rload = 3.8;
			}
			else if (i == 2) //7.0 ohms --10.5V
			{
				hw.relay->close(pin.CBIT26); //close digital cbit FX_CBIT11
				hw.relay->close(pin.CBIT28); //close digital cbit FX_CBIT13
				hw.relay->close(pin.CBIT29); //close digital cbit FX_CBIT14
				hw.relay->close(pin.CBIT30); //close digital cbit FX_CBIT15
				Rload = 7.0;
			}
			else if (i == 3) //17.0 ohms -- 25.5V
			{
				hw.relay->close(pin.CBIT25); //close digital cbit FX_CBIT10
				hw.relay->close(pin.CBIT27); //close digital cbit FX_CBIT12
				hw.relay->close(pin.CBIT38); //close ovi chan CBIT14 cbit
				hw.relay->close(pin.CBIT29); //close digital cbit FX_CBIT14
				hw.relay->close(pin.CBIT30); //close digital cbit FX_CBIT15
				Rload = 17.0;
			}
			else //39.6 ohms -- 59.4V
			{
				hw.relay->open(pin.CBIT31); //open digital cbit FX_CBIT16 
				hw.relay->close(pin.CBIT32); //close ovi chan CBIT9 cbit
				Rload = 39.6;
			}
			UF.Timer.Delay(0.002); //wait(2ms)

			force_voltage = Fv_Step_bipolar[i - 1];
			credit = 0;
			credit = QFVICreditReport(alias.QFVI_F3_L14, ch, Qfvi_ch, 1.0, offtime);

			//hw.vi->force_v(Qfvi_ch, force_voltage, 60.0, -5, 5); //set qfvi Qfvi_ch to fv force_voltage max r60v 
			//hw.vi->set_dc(Qfvi_ch, force_voltage, 60.0, -5, 5); //set qfvi Qfvi_ch irange to r5a iclamps to imax 5a imin -5a
			hw.vi->set_dc(Qfvi_ch, force_voltage, 60.0, 1.5, 5.0); //set qfvi Qfvi_ch irange to r5a iclamps to imax 5a imin -5a
			UF.Timer.Delay(WaitTime); //wait(9ms)
        
			hw.vi->measure_current(Qfvi_ch, i_bipolar, 200e-6); //measure qfvi Qfvi_ch for 10 samples every 5.1us averaged into i_bipolar        
			hw.vi->force_v(Qfvi_ch, 0.0, 60.0, -5, 5); //set qfvi Qfvi_ch to fv 0.0v max r60v
			UF.Timer.Delay(0.001); //wait(1ms)

			hw.relay->open(pin.CBIT25); //open digital cbit FX_CBIT10
			hw.relay->open(pin.CBIT26); //open digital cbit FX_CBIT11
			hw.relay->open(pin.CBIT27); //open digital cbit FX_CBIT12
			hw.relay->open(pin.CBIT28); //open digital cbit FX_CBIT13
			hw.relay->open(pin.CBIT29); //open digital cbit FX_CBIT14
			hw.relay->open(pin.CBIT30); //open digital cbit FX_CBIT15
			hw.relay->open(pin.CBIT32); //open ovi chan CBIT9 cbit
			hw.relay->open(pin.CBIT38); //open ovi chan CBIT14 cbit
			UF.Timer.Delay(0.012); //wait(2ms)

			LLimit = force_voltage / Rload * 1.1;
			ULimit = force_voltage / Rload * 0.9;
			SetSubtestLimitMinMaxDouble(index, 1, 1, LLimit, ULimit);

			smartDatalog(i_bipolar, POWER_UNIT, index, Qfvi_ch);
			++index;
		}
 
		hw.vi->gate_off(Qfvi_ch); //gate qfvi Qfvi_ch off
		hw.vi->disconnect(Qfvi_ch_connect); //disconnect qfvi Qfvi_ch

		hw.relay->open(pin.CBIT20); //open digital cbit FX_CBIT5
		hw.relay->open(pin.CBIT21); //open digital cbit FX_CBIT6
		hw.relay->open(pin.CBIT22); //open digital cbit FX_CBIT7
		hw.relay->open(pin.CBIT23); //open digital cbit FX_CBIT8
		UF.Timer.Delay(0.002); //wait(2ms)
	}
/////////////////////////////end V_Supp_Mode//////////////////////////////////
}
