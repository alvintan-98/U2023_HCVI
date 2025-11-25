//==============================================================================
// Curr_Clamp_Accuracy.cpp (User function)
//
//	void Curr_Clamp_Accuracy_user_init(test_function& func)
//	void Curr_Clamp_Accuracy(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Curr_Clamp_Accuracy.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Curr_Clamp_Accuracy_user_init(test_function& func)
{
	Curr_Clamp_Accuracy_params *ours;
	ours = (Curr_Clamp_Accuracy_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Curr_Clamp_Accuracy(test_function& func)
{
	// The two lines below must be the first two in the function.
	Curr_Clamp_Accuracy_params *ours;
	ours = (Curr_Clamp_Accuracy_params *)func.params;

///////////////////Curr_Clamp_Accuracy//////////////////////////////////
//test to see whether current clamp accuracy meets specifications
	
	int i, index, Qfvi_ch, Qfvi_ch_connect;
	int NumSamples = 1000;
    double Res_5ua, Res_50ua, Res_500ua, Res_5ma, Res_50ma, Res_500ma, Res_5a;
    double Llimit, Ulimit, Curr_Clamp;
	QFVI_CHANNEL_e ch;
	//VI_GATE_OFF_MODE_e 1;
	double SampleRate = 5.0e-6;
	double bandwidth = 80e3;
	double MeasDelay = 200e-6;
	double credit = 0;
	double time = 0;
	char name[256];
	char t_name[256];
	char PlotTName[64], PlotSTName[32];
	boolean StoreResults = false; // true;


    #define START_5UA_RAMP 0.5e-6    
    #define END_5UA_RAMP 5e-6    
    #define START_50UA_RAMP 5e-6    
    #define END_50UA_RAMP 50e-6    
    #define START_500UA_RAMP 50e-6    
    #define END_500UA_RAMP 500e-6    
    #define START_5MA_RAMP 500e-6    
    #define END_5MA_RAMP 5e-3    
    #define START_50MA_RAMP 5e-3    
    #define END_50MA_RAMP 50e-3    
    #define START_500MA_RAMP 50e-3    
    #define END_500MA_RAMP 500e-3    
    #define START_5A_RAMP 500e-3    
    #define END_5A_RAMP 5

    #define RUN_SEQ TRUE
	#define NUM_STEP 10			// Number of Steps per Range
	#define NUM_Test_Chans 4	// 4 Number of Test Channels
    
	//dlog_text("Clamp Accuracy Test")
	hw.CBITS->initialize(alias.CBITS_23);
	//hw.QFVI->initialize(alias.QFVI_F3_L14);
	hw.vi->disable_alarm_checking();

	Res_5ua = (END_5UA_RAMP - START_5UA_RAMP) / (NUM_STEP-1);
	Res_50ua = (END_50UA_RAMP - START_50UA_RAMP) / (NUM_STEP-1);
	Res_500ua = (END_500UA_RAMP - START_500UA_RAMP) / (NUM_STEP-1);
	Res_5ma = (END_5MA_RAMP - START_5MA_RAMP) / (NUM_STEP-1);
	Res_50ma = (END_50MA_RAMP - START_50MA_RAMP) / (NUM_STEP-1);
	Res_500ma = (END_500MA_RAMP - START_500MA_RAMP) / (NUM_STEP-1);
	Res_5a = (END_5A_RAMP - START_5A_RAMP) / (NUM_STEP-1);

	hw.relay->close(pin.CBIT31); //close digital cbit FX_CBIT16
	hw.relay->close(pin.CBIT26); //close digital cbit FX_CBIT11 -- 5ohms
	hw.relay->close(pin.CBIT27); //close digital cbit FX_CBIT12 -- 2ohms
	hw.relay->close(pin.CBIT28); //close digital cbit FX_CBIT13 -- 1ohm
	UF.Timer.Delay(0.002); //wait(2ms)

	for(int j = 1; j <= NUM_Test_Chans; j++)
	{
		if (j == 1)
		{
			ch = QFVI_CH_1;
			//hw.QFVI->set_sample_period(alias.QFVI_F3_L14, ch, SampleRate);
			hw.relay->close(pin.CBIT20);				//Connect QFVI Chan to Res Bus 
		    Qfvi_ch = pin.QFVI_CH1_HF;
			Qfvi_ch_connect  = pin_group.QFVI_CHAN1;	// Qfvi_ch
			index = 1;
		}
		else if (j == 2)
		{
			ch = QFVI_CH_2;
			hw.relay->close(pin.CBIT21); 
			Qfvi_ch = pin.QFVI_CH2_HF;
		    Qfvi_ch_connect  = pin_group.QFVI_CHAN2;
			index = 71; 
		}  
		else if (j == 3)
		{
			ch = QFVI_CH_3;
			hw.relay->close(pin.CBIT22); 
			Qfvi_ch = pin.QFVI_CH3_HF;
		    Qfvi_ch_connect  = pin_group.QFVI_CHAN3;
			index = 141; 
		}
		else
		{
			ch = QFVI_CH_4;
			hw.relay->close(pin.CBIT23); 
			Qfvi_ch = pin.QFVI_CH4_HF;
		    Qfvi_ch_connect  = pin_group.QFVI_CHAN4;
			index = 211; 
		}
        
		hw.vi->set_power_region(Qfvi_ch, -1, 60);			// set qfvi rails to min -1V max 60V
		hw.QFVI->set_sample_period(alias.QFVI_F3_L14, ch, SampleRate); 
		hw.QFVI->enable_measure_filter(alias.QFVI_F3_L14,ch);
		hw.vi->set_bandwidth(Qfvi_ch, bandwidth);			//set qfvi Qfvi_ch bandwidth to 80KHz

		hw.vi->connect(Qfvi_ch_connect);					// Connect qfvi Qfvi_ch remote 
		UF.Timer.Delay(0.001); //wait(1ms)   
		//hw.vi->force_i(Qfvi_ch, 5e-6, 5e-6, -1.0, 60.0); //set qfvi Qfvi_ch vrange to r60v vclamps to vmax 60v vmin -1v
		//hw.vi->set_bandwidth(Qfvi_ch, bandwidth); //set qfvi Qfvi_ch bandwidth to 80KHz
		hw.vi->force_v(Qfvi_ch, 0.0, 60.0, -5e-6, 5e-6); //set qfvi Qfvi_ch irange to r5ua iclamps to imax 5ua imin -5ua
		
		while (credit + 1e-9 < 1.0  && time < 80e-3)
		{
			time += 100e-6;
			UF.Timer.Delay(0.0001);
			hw.QFVI->get_gate_credit(alias.QFVI_F3_L14, ch, credit); //wait for qfvi Qfvi_ch pulse ready;
		}
		if (credit + 1e-9 < 1.0)
		{
			UF.Common.GetPinName(Qfvi_ch, 11, name);
			sprintf(t_name, " %s: timed out while waiting for credit",name);
			UF.Common.InfoMessage(t_name);
			continue;   
		}   

		hw.vi->set_dc(Qfvi_ch, 60.0, 60.0, 5e-6, 5e-6); //set qfvi Qfvi_ch to fv 60v max r60v//gate qfvi Qfvi_ch on
		UF.Timer.Delay(0.001); //wait(1ms)

	//check accuracy of current clamp for 5ua range
		msDouble i_clamp_5ua(Qfvi_ch, NumSamples);//10 samples
		Curr_Clamp = START_5UA_RAMP;

		for(i = 1; i <= NUM_STEP; i++)
		{		
			hw.vi->set_dc(Qfvi_ch, 60.0, 60.0, Curr_Clamp, 5e-6); 
		//hw.vi->force_v(Qfvi_ch, 60.0, 60.0, -Curr_Clamp, Curr_Clamp); //set qfvi Qfvi_ch irange to r5ua iclamps to imax Curr_Clamp imin -Curr_Clamp
		//UF.Timer.Delay(0.0002); //wait(200us)
			hw.vi->measure_current(Qfvi_ch, i_clamp_5ua, MeasDelay);//set qfvi Qfvi_ch to measure i  

			Llimit = Curr_Clamp - (0.05*Curr_Clamp) - (0.024*(5e-6));
			Ulimit = Curr_Clamp + (0.05*Curr_Clamp) + (0.024*(5e-6));
                          
			Curr_Clamp = Curr_Clamp + Res_5ua;
			SetSubtestLimitMinMaxDouble(index, 1, 1, Llimit, Ulimit);		
			smartDatalog(i_clamp_5ua, POWER_MICRO, index, Qfvi_ch);		
			++index;
			if (StoreResults)
			{
				strcpy(PlotTName,"..\\Data_Files\\CurrentClampAcc\\IClampA_");	// Used for Saving Captured Data to File
				sprintf(PlotSTName, " %4.2f Clamp_5ua",Curr_Clamp*1e6);
				strcat(PlotTName, PlotSTName);
				i_clamp_5ua.SaveToFile(PlotTName); // Is there a limit to the string size
			}
		}

	//check accuracy of current clamp for 50ua range	
		msDouble i_clamp_50ua(Qfvi_ch, NumSamples);
		Curr_Clamp = START_50UA_RAMP;

		for(i = 1; i <= NUM_STEP; i++)
		{
			hw.vi->set_dc(Qfvi_ch, 60.0, 60.0, Curr_Clamp, 50e-6);
		//hw.vi->force_v(Qfvi_ch, 60.0, 60.0, -Curr_Clamp, Curr_Clamp); //set qfvi Qfvi_ch irange to r50ua iclamps to imax Curr_Clamp imin -Curr_Clamp

			hw.vi->measure_current(Qfvi_ch, i_clamp_50ua, MeasDelay); //measure qfvi Qfvi_ch for 10 samples every 5.1us averaged into i_clamp_50ua

			Llimit = Curr_Clamp - (0.05*Curr_Clamp) - (0.024*(50e-6));
			Ulimit = Curr_Clamp + (0.05*Curr_Clamp) + (0.024*(50e-6));

			Curr_Clamp = Curr_Clamp + Res_50ua;        
			SetSubtestLimitMinMaxDouble(index, 1, 1, Llimit, Ulimit);
			smartDatalog(i_clamp_50ua, POWER_MICRO, index, Qfvi_ch);
			++index;         
		}

	//check accuracy of current clamp for 500ua range		
		msDouble i_clamp_500ua(Qfvi_ch, NumSamples);
		Curr_Clamp = START_500UA_RAMP;

		for(i = 1; i <= NUM_STEP; i++)
		{		
			hw.vi->set_dc(Qfvi_ch, 60.0, 60.0, Curr_Clamp, 500e-6);
		//hw.vi->force_v(Qfvi_ch, 60.0, 60.0, -Curr_Clamp, Curr_Clamp); //set qfvi Qfvi_ch irange to r500ua iclamps to imax Curr_Clamp imin -Curr_Clamp

			hw.vi->measure_current(Qfvi_ch, i_clamp_500ua, MeasDelay); //measure qfvi Qfvi_ch for 10 samples every 5.1us averaged into i_clamp_500ua

			Llimit = Curr_Clamp - (0.05*Curr_Clamp) - (0.024*(500e-6));
			Ulimit = Curr_Clamp + (0.05*Curr_Clamp) + (0.024*(500e-6));

			Curr_Clamp = Curr_Clamp + Res_500ua;
			SetSubtestLimitMinMaxDouble(index, 1, 1, Llimit, Ulimit);
			smartDatalog(i_clamp_500ua, POWER_MICRO, index, Qfvi_ch);
			++index;
		}
					
	//check accuracy of current clamp for 5ma range		
		msDouble i_clamp_5ma(Qfvi_ch, NumSamples);
		Curr_Clamp = START_5MA_RAMP;

		for(i = 1; i <= NUM_STEP; i++)
		{
			hw.vi->set_dc(Qfvi_ch, 60.0, 60.0, Curr_Clamp, 5e-3);
		//hw.vi->force_v(Qfvi_ch, 60.0, 60.0, -Curr_Clamp, Curr_Clamp); //set qfvi Qfvi_ch irange to r5ma iclamps to imax Curr_Clamp imin -Curr_Clamp

			hw.vi->measure_current(Qfvi_ch, i_clamp_5ma, MeasDelay); //measure qfvi Qfvi_ch for 10 samples every 5.1us averaged into i_clamp_5ma

			Llimit = Curr_Clamp - (0.05*Curr_Clamp) - (0.024*(5e-3));
			Ulimit = Curr_Clamp + (0.05*Curr_Clamp) + (0.024*(5e-3));

			Curr_Clamp = Curr_Clamp + Res_5ma;
			SetSubtestLimitMinMaxDouble(index, 1, 1, Llimit, Ulimit);
			UF.DataLog.smartDatalog(i_clamp_5ma, POWER_MILLI, index, Qfvi_ch);
			++index;
		}

	//check accuracy of current clamp for 50ma range
		//index = index_store + (NUM_STEP * 4) 
		msDouble i_clamp_50ma(Qfvi_ch, NumSamples);
		Curr_Clamp = START_50MA_RAMP;

		for(i = 1; i <= NUM_STEP; i++)
		{
			hw.vi->set_dc(Qfvi_ch, 60.0, 60.0, Curr_Clamp, 50e-3);
		//hw.vi->force_v(Qfvi_ch, 60.0, 60.0, -Curr_Clamp, Curr_Clamp); //set qfvi Qfvi_ch irange to r50ma iclamps to imax Curr_Clamp imin -Curr_Clamp

			hw.vi->measure_current(Qfvi_ch, i_clamp_50ma, MeasDelay); //measure qfvi Qfvi_ch for 10 samples every 5.1us averaged into i_clamp_50ma

			Llimit = Curr_Clamp - (0.05*Curr_Clamp) - (0.024*(50e-3));
			Ulimit = Curr_Clamp + (0.05*Curr_Clamp) + (0.024*(50e-3));

			Curr_Clamp = Curr_Clamp + Res_50ma;		
			SetSubtestLimitMinMaxDouble(index, 1, 1, Llimit, Ulimit);
			smartDatalog(i_clamp_50ma, POWER_MILLI, index, Qfvi_ch);		
			++index;
		}
	
	//check accuracy of current clamp for 500ma range
		//index = index_store + (NUM_STEP * 5)
		msDouble i_clamp_500ma(Qfvi_ch, NumSamples);
		Curr_Clamp = START_500MA_RAMP;

		for(i = 1; i <= NUM_STEP; i++)
		{
			//hw.vi->set_dc(Qfvi_ch, 60.0, 60.0, Curr_Clamp, 500e-3);
			//hw.vi->measure_current(Qfvi_ch, i_clamp_500ma, MeasDelay); //measure qfvi Qfvi_ch for 10 samples every 5.1us averaged into i_clamp_500ma        

			hw.vi->set_dc(Qfvi_ch, 0.0, 60.0, Curr_Clamp, 5);
			hw.vi->clear_alarm_status(Qfvi_ch);
			//hw.vi->force_v(Qfvi_ch, 0.0, 60.0, -Curr_Clamp, Curr_Clamp); //set qfvi Qfvi_ch irange to r5a iclamps to imax Curr_Clamp imin -Curr_Clamp
		//hw.vi->force_i(Qfvi_ch, 5, 5, -1.0, 60.0);
			UF.Timer.Delay(0.0002); //wait(200us)
			credit = 0;
			time = 0;

			credit = QFVICreditReport(alias.QFVI_F3_L14, ch, Qfvi_ch, 1.0, 200e-3);

			hw.vi->force_v(Qfvi_ch, 60.0, 60.0, -Curr_Clamp, Curr_Clamp); //set qfvi Qfvi_ch to fv 60.0v max r60v
			hw.vi->measure_current(Qfvi_ch, i_clamp_500ma, 500e-6); //measure qfvi Qfvi_ch for 10 samples every 5.1us averaged into i_clamp_5a
			hw.vi->force_v(Qfvi_ch, 0.0, 60.0, -Curr_Clamp, Curr_Clamp); //set qfvi Qfvi_ch to fv 0.0v max r60v

			Llimit = Curr_Clamp - (0.05*Curr_Clamp) - (0.024*(500e-3));
			Ulimit = Curr_Clamp + (0.05*Curr_Clamp) + (0.024*(500e-3));

			Curr_Clamp = Curr_Clamp + Res_500ma;

			SetSubtestLimitMinMaxDouble(index, 1, 1, Llimit, Ulimit);
			smartDatalog(i_clamp_500ma, POWER_MILLI, index, Qfvi_ch);		
			++index;
		}
	
		hw.vi->force_v(Qfvi_ch, 0.0, 60.0, -Curr_Clamp, Curr_Clamp); //set qfvi Qfvi_ch to fv 0.0v max r60v
		UF.Timer.Delay(0.005); //wait(5ms)

	//check accuracy of current clamp for 5a range
		//set qfvi Qfvi_ch to measure i 
		//Load_curr_accuracy_Seq(Qfvi_ch)
		//index = index_store + (NUM_STEP * 6) 
		msDouble i_clamp_5a(Qfvi_ch, 10);
		Curr_Clamp = START_5A_RAMP;
				
		for(i = 1; i <= NUM_STEP; i++)
		{
			hw.vi->set_dc(Qfvi_ch, 0.0, 60.0, Curr_Clamp, 5);
			hw.vi->clear_alarm_status(Qfvi_ch);
			//hw.vi->force_v(Qfvi_ch, 0.0, 60.0, -Curr_Clamp, Curr_Clamp); //set qfvi Qfvi_ch irange to r5a iclamps to imax Curr_Clamp imin -Curr_Clamp
		//hw.vi->force_i(Qfvi_ch, 5, 5, -1.0, 60.0);
			UF.Timer.Delay(0.0002); //wait(200us)
			credit = 0;
			time = 0;

			credit = QFVICreditReport(alias.QFVI_F3_L14, ch, Qfvi_ch, 1.0, 200e-3);

			if (RUN_SEQ)
			{
				//hw.QFVI->set_sample_period(alias.QFVI_F3_L14, (1 << (j-1)), SampleRate);
				//set qfvi Qfvi_ch to measure i         
				hw.vi->force_v(Qfvi_ch, 60.0, 60.0, -Curr_Clamp, Curr_Clamp); //set qfvi Qfvi_ch to fv 60.0v 
				//UF.Timer.Delay(0.0005); //wait for cx time (500us)
				hw.vi->measure_current(Qfvi_ch, i_clamp_5a, 500e-6); //measure qfvi Qfvi_ch for 10 samples every 8.0us 
				hw.vi->force_v(Qfvi_ch, 0.0, 60.0, -Curr_Clamp, Curr_Clamp); //set qfvi Qfvi_ch to fv 0.0v
			}
			else
			{
				hw.vi->force_v(Qfvi_ch, 60.0, 60.0, -Curr_Clamp, Curr_Clamp); //set qfvi Qfvi_ch to fv 60.0v max r60v
				//UF.Timer.Delay(0.0005); //wait(500us)
				hw.vi->measure_current(Qfvi_ch, i_clamp_5a, 500e-6); //measure qfvi Qfvi_ch for 10 samples every 5.1us averaged into i_clamp_5a
				hw.vi->force_v(Qfvi_ch, 0.0, 60.0, -Curr_Clamp, Curr_Clamp); //set qfvi Qfvi_ch to fv 0.0v max r60v
			}
		
			Llimit = Curr_Clamp - (0.05*Curr_Clamp) - (0.024*5);
			Ulimit = Curr_Clamp + (0.05*Curr_Clamp) + (0.024*5);

			Curr_Clamp = Curr_Clamp + 0.25; //Res_5a;
			SetSubtestLimitMinMaxDouble(index, 1, 1, Llimit, Ulimit);
			smartDatalog(i_clamp_5a, POWER_UNIT, index, Qfvi_ch);
			++index; 
			//hw.vi->force_i(Qfvi_ch, 0.0e-6, 5e-6, -1.0, 60.0); //set qfvi Qfvi_ch vrange to r60v vclamps to vmax 60v vmin -1v
		}

		hw.vi->gate_off(Qfvi_ch); //gate qfvi Qfvi_ch off
		hw.vi->disconnect(Qfvi_ch_connect); //disconnect qfvi Qfvi_ch    
		hw.relay->open(pin.CBIT20); //open digital cbit FX_CBIT5
		hw.relay->open(pin.CBIT21); //open digital cbit FX_CBIT6
		hw.relay->open(pin.CBIT22); //open digital cbit FX_CBIT7
		hw.relay->open(pin.CBIT23); //open digital cbit FX_CBIT8
		UF.Timer.Delay(0.002); //wait(2ms)

		if (StoreResults)
		{
			strcpy(PlotTName,"..\\Data_Files\\CurrentClampAcc\\IClampA_");	// Used for Saving Captured Data to File
			//strcpy(PlotTName,"Max_IClamp_");	// Used for Saving Captured Data to File
			strcpy(PlotSTName,"5uA");
			strcat(PlotTName, PlotSTName);
			//i_clamp_5ua.SaveToFile(PlotTName); // Is there a limit to the string size

		}	

	}
    hw.relay->open(pin.CBIT31); //open digital cbit FX_CBIT16
    hw.relay->open(pin.CBIT26); //open digital cbit FX_CBIT11 -- 5ohms
    hw.relay->open(pin.CBIT27); //open digital cbit FX_CBIT12 -- 2ohms
    hw.relay->open(pin.CBIT28); //open digital cbit FX_CBIT13 -- 1ohm
    UF.Timer.Delay(0.002); //wait(2ms)
/////////////////////////////////end Curr_Clamp_Accuracy////////////////////////////////////
}
