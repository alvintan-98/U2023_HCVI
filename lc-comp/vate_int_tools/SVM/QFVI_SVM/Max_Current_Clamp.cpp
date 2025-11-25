//==============================================================================
// Max_Current_Clamp.cpp (User function)
//
//	void Max_Current_Clamp_user_init(test_function& func)
//	void Max_Current_Clamp(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Max_Current_Clamp.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Max_Current_Clamp_user_init(test_function& func)
{
	Max_Current_Clamp_params *ours;
	ours = (Max_Current_Clamp_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Max_Current_Clamp(test_function& func)
{
	// The two lines below must be the first two in the function.
	Max_Current_Clamp_params *ours;
	ours = (Max_Current_Clamp_params *)func.params;

///////////////////Max_Current_Clamp//////////////////////////////////
    
	// 102 percent of current measuring range
	#define Min_acpt_curr_5A 5.1
	#define Min_acpt_curr_500mA 510e-3
	#define Min_acpt_curr_50mA 51e-3
	#define Min_acpt_curr_5mA 5.1e-3
	#define Min_acpt_curr_500uA 510e-6
	#define Min_acpt_curr_50uA 51e-6
	#define Min_acpt_curr_5uA 5.1e-6
    
	// 107 percent of current measuring range
	#define Max_acpt_curr_5A 5.35
	#define Max_acpt_curr_500mA 535e-3
	#define Max_acpt_curr_50mA 53.5e-3
	#define Max_acpt_curr_5mA 5.35e-3
	#define Max_acpt_curr_500uA 535e-6
	#define Max_acpt_curr_50uA 53.5e-6
	#define Max_acpt_curr_5uA 5.35e-6
	#define RUN_SEQ TRUE
	#define NUM_Test_Chans 4

    int index, Qfvi_ch, Qfvi_ch_connect;
	int NumSamples = 10;
	QFVI_CHANNEL_e ch;
	double bandwidth = 80e3;
	double SampleRate = 5.0e-6;
	double MeasDelay = 200e-6;
	double credit = 0; 
	double time = 0;
	char name[256];
	char t_name[256];
	char PlotTName[64], PlotSTName[32];
	boolean StoreResults = false; // true;
 
	hw.QFVI->initialize(alias.QFVI_F3_L14);
	hw.vi->disable_alarm_checking();
	hw.relay->close(pin.CBIT31);
	UF.Timer.Delay(2.0e-3);

	for(int i = 1; i <= NUM_Test_Chans; i++)
	{
		if(i == 1)
		{
			ch = QFVI_CH_1;
			//hw.QFVI->set_sample_period(alias.QFVI_F3_L14, ch, SampleRate); // 15.1
			//hw.QFVI->enable_measure_filter(alias.QFVI_F3_L14,ch);
			hw.relay->close(pin.CBIT20);				//Connect QFVI Chan to Res Bus
		    Qfvi_ch = pin.QFVI_CH1_HF;
			Qfvi_ch_connect  = pin_group.QFVI_CHAN1;	// Qfvi_ch  
		    index = 1;
	    }
	    else if(i == 2)
	    {
			ch = QFVI_CH_2;
		    hw.relay->close(pin.CBIT21);
			Qfvi_ch = pin.QFVI_CH2_HF;
		    Qfvi_ch_connect  = pin_group.QFVI_CHAN2;
		    index = 8;
	    }
	    else if(i == 3)
	    {
			ch = QFVI_CH_3;
		    hw.relay->close(pin.CBIT22); 
			Qfvi_ch = pin.QFVI_CH3_HF;
		    Qfvi_ch_connect  = pin_group.QFVI_CHAN3;
		    index = 15;
	    }
	    else
	    {
			ch = QFVI_CH_4;
		    hw.relay->close(pin.CBIT23); 
			Qfvi_ch = pin.QFVI_CH4_HF;
		    Qfvi_ch_connect  = pin_group.QFVI_CHAN4;
		    index = 22;
	    }

	    hw.vi->set_power_region(Qfvi_ch, -1, 60);						//set qfvi Qfvi_ch rails to min -1V max 60V;
		hw.QFVI->set_sample_period(alias.QFVI_F3_L14, ch, SampleRate); 
		hw.QFVI->enable_measure_filter(alias.QFVI_F3_L14,ch);
		hw.vi->connect(Qfvi_ch_connect);								//connect qfvi Qfvi_ch remote; 
		UF.Timer.Delay(0.002);				//wait(2ms);
	    //hw.vi->force_i(Qfvi_ch, 5e-6, 5e-6, -1.0, 60.0); //set qfvi Qfvi_ch vrange to r60v vclamps to vmax 60v vmin -1v;irange to r5ua
		hw.vi->set_dc(Qfvi_ch, 0.0, 60.0, 5.0e-6, 5.0e-6);//gate qfvi Qfvi_ch on;iclamps to imax 5ua imin -5ua;
		hw.vi->set_bandwidth(Qfvi_ch, bandwidth); //set qfvi Qfvi_ch bandwidth to 80KHz;
		
	    //wait for qfvi Qfvi_ch pulse ready;
		while (credit + 1e-9 < 1.0  && time < 80e-3)
		{
			time += 100e-6;
			UF.Timer.Delay(0.0001);
			hw.QFVI->get_gate_credit(alias.QFVI_F3_L14, ch, credit); 
		}
		if (credit + 1e-9 < 1.0)
		{
			UF.Common.GetPinName(Qfvi_ch, 11, name);
			sprintf(t_name, " %s: timed out while waiting for credit",name);
			UF.Common.InfoMessage(t_name);
			continue;
		}

	// check 5uA clamp range for 102%
		msDouble max_clamp_5ua(Qfvi_ch, NumSamples);
		hw.vi->force_v(Qfvi_ch, 60.0, 60.0, -5.0e-6, 5.0e-6);//set qfvi Qfvi_ch to fv 60.0v max r60v; irange to r5ua iclamps to imax 5ua imin -5ua;
		//set qfvi Qfvi_ch to measure i; //wait(200us);
		hw.vi->measure_current(Qfvi_ch, max_clamp_5ua, MeasDelay); //measure qfvi Qfvi_ch for 10 samples every 5.1us averaged into max_clamp_5ua;
		smartDatalog(max_clamp_5ua, POWER_MICRO, index, Qfvi_ch);
	   
	//check 50uA clamp range for 102%
		msDouble max_clamp_50ua(Qfvi_ch, NumSamples);
	    hw.vi->force_v(Qfvi_ch, 60.0, 60.0, -50e-6, 50e-6); //set qfvi Qfvi_ch irange to r50ua iclamps to imax 50ua imin -50ua
	   	//wait(200us)
	    hw.vi->measure_current(Qfvi_ch, max_clamp_50ua, MeasDelay); //measure qfvi Qfvi_ch for 10 samples every 5.1us averaged into max_clamp_50ua
		smartDatalog(max_clamp_50ua, POWER_MICRO, ++index, Qfvi_ch);
	
	//check 500uA clamp range for 102%
		msDouble max_clamp_500ua(Qfvi_ch, NumSamples);
	    hw.vi->force_v(Qfvi_ch, 60.0, 60.0, -500e-6, 500e-6); //set qfvi Qfvi_ch irange to r500ua iclamps to imax 500ua imin -500ua
	    //wait(200us)
	    hw.vi->measure_current(Qfvi_ch, max_clamp_500ua, MeasDelay); //measure qfvi Qfvi_ch for 10 samples every 5.1us averaged into max_clamp_500ua
		smartDatalog(max_clamp_500ua, POWER_MICRO, ++index, Qfvi_ch);

	//check 5mA clamp range for 102%
		msDouble max_clamp_5ma(Qfvi_ch, NumSamples);
	    hw.vi->force_v(Qfvi_ch, 60.0, 60.0, -5e-3, 5e-3); //set qfvi Qfvi_ch irange to r5ma iclamps to imax 5ma imin -5ma
		//wait(200us)
	    hw.vi->measure_current(Qfvi_ch, max_clamp_5ma, MeasDelay); //measure qfvi Qfvi_ch for 10 samples every 5.1us averaged into max_clamp_5ma
		smartDatalog(max_clamp_5ma, POWER_MILLI, ++index, Qfvi_ch);

	//check 50mA clamp range for 102%
		msDouble max_clamp_50ma(Qfvi_ch, NumSamples);
	    hw.vi->force_v(Qfvi_ch, 60.0, 60.0, -50e-3, 50e-3);//set qfvi Qfvi_ch irange to r50ma iclamps to imax 50ma imin -50ma
	     //wait(800us)
	    hw.vi->measure_current(Qfvi_ch, max_clamp_50ma, MeasDelay); //measure qfvi Qfvi_ch for 10 samples every 5.1us averaged into max_clamp_50ma
		smartDatalog(max_clamp_50ma, POWER_MILLI, ++index, Qfvi_ch);

	//check 500mA clamp range for 102%
		msDouble max_clamp_500ma(Qfvi_ch, NumSamples);
		//wait for qfvi Qfvi_ch pulse ready;
		credit = 0;
		time = 0;
		while (credit + 1e-9 < 1.0  && time < 80e-3)
		{
			time += 100e-6;
			UF.Timer.Delay(0.0001);
			hw.QFVI->get_gate_credit(alias.QFVI_F3_L14, ch, credit); 
		}
		if (credit + 1e-9 < 1.0)
		{
			UF.Common.GetPinName(Qfvi_ch, 11, name);
			sprintf(t_name, " %s: timed out while waiting for credit",name);
			UF.Common.InfoMessage(t_name);
			continue;   
		}   
	    hw.vi->force_v(Qfvi_ch, 60.0, 60.0, -500e-3, 500e-3); //set qfvi Qfvi_ch irange to r500ma iclamps to imax 500ma imin -500ma
	    //wait(200us)
	    hw.vi->measure_current(Qfvi_ch, max_clamp_500ma, MeasDelay); //measure qfvi Qfvi_ch for 10 samples every 5.1us averaged into max_clamp_500ma
		smartDatalog(max_clamp_500ma, POWER_MILLI, ++index, Qfvi_ch);

	//check 5A clamp range for 102%
		msDouble max_clamp_5a(Qfvi_ch, 10);	// NumSamples
	    hw.vi->force_v(Qfvi_ch, 0.0, 60.0, -0.5, 0.5); //set qfvi Qfvi_ch to fv 0.0v max r60v
	    UF.Timer.Delay(200e-6); //wait(200us)
	    //hw.vi->force_i(Qfvi_ch, 5, 5, -1.0, 60.0);  
		hw.vi->set_dc(Qfvi_ch, 0.0, 60.0, 5, 5); //set qfvi Qfvi_ch irange to r5a iclamps to imax 5a imin -5a
	    UF.Timer.Delay(200e-6); //wait(200us)
	    //Load_Max_Current_Clamp_Seq(Qfvi_ch);
		//wait for qfvi Qfvi_ch pulse ready;
		credit = 0;
		time = 0;
		while (credit + 1e-9 < 1.0  && time < 80e-3)
		{
			time += 100e-6;
			UF.Timer.Delay(0.0001);
			hw.QFVI->get_gate_credit(alias.QFVI_F3_L14, ch, credit); 
		}   
		if (credit + 1e-9 < 1.0)
		{
			UF.Common.GetGroupName(Qfvi_ch, 11, name);
			strcat(name, " timed out while waiting for credit");
			UF.Common.InfoMessage(name);
			continue;   
		}   
	    
	    if (RUN_SEQ)
	    {
			hw.QFVI->set_sample_period(alias.QFVI_F3_L14, ch, SampleRate);
		    hw.vi->force_v(Qfvi_ch, 60.0, 60.0, -5, 5); //set qfvi Qfvi_ch to fv 60.0v
			//set qfvi Qfvi_ch to measure i 
		    //wait for cx time (300us)
			hw.vi->measure_current(Qfvi_ch, max_clamp_5a, 300e-6); //measure qfvi Qfvi_ch for 10 samples every 8.0us 
		    hw.vi->force_v(Qfvi_ch, 0.0, 60.0, -5, 5); //set qfvi Qfvi_ch to fv 0.0v     
	    }
	    else
	    {
		    hw.vi->force_v(Qfvi_ch, 60.0, 60.0, -5, 5); //set qfvi Qfvi_ch to fv 60.0v max r60v
		    //wait for cx time (300us)
		    hw.vi->measure_current(Qfvi_ch, max_clamp_5a, 300e-6); //measure qfvi Qfvi_ch for 10 samples every 5.1us averaged into max_clamp_5a
	    }
	    smartDatalog(max_clamp_5a, POWER_UNIT, ++index, Qfvi_ch);
    
	    hw.vi->force_v(Qfvi_ch, 0.0, 60.0, -5e-6, 5e-6); //set qfvi Qfvi_ch to fv 0.0v max r60v;
	    UF.Timer.Delay(0.002); //wait(2ms);
	    hw.vi->gate_off(Qfvi_ch); //gate qfvi Qfvi_ch off;
	    hw.vi->disconnect(Qfvi_ch_connect); //disconnect qfvi Qfvi_ch;
	    hw.relay->open(pin.CBIT20); //open digital cbit FX_CBIT5;
	    hw.relay->open(pin.CBIT21); //open digital cbit FX_CBIT6;
	    hw.relay->open(pin.CBIT22); //open digital cbit FX_CBIT7;
	    hw.relay->open(pin.CBIT23); //open digital cbit FX_CBIT8;
	    UF.Timer.Delay(0.002); //wait(2ms);

		if (StoreResults)
		{
			//strcpy(PlotTName,"..\\Data_Files\\MaxCurrentClamp\\Max_IClamp_");	// Used for Saving Captured Data to File
			strcpy(PlotTName,"..\\QFVI_SVM\\Data_Files\\MaxCurrentClamp\\Max_IClamp_");	// Used for Saving Captured Data to File

			//strcpy(PlotTName,"Max_IClamp_");	// Used for Saving Captured Data to File
			strcpy(PlotSTName,"5uA");
			strcat(PlotTName, PlotSTName);
			max_clamp_5ua.SaveToFile(PlotTName); // Is there a limit to the string size

			//Meas_curr_neg.SaveToFile(PlotTName_Neg);
			//PlotName = "Pulse_Current_Pos_5A";
			//PlotName = PlotTestName + PlotSubName;
			//PlotTestName = "Pulse_Current_Pos_5A";
			//PlotSubName = "Chan1";

			//msWaveForm msWF1(pin_group.NewGroup0, 5);
			//int i_site = 3;
			// NewPin2 is in NewGroup0
			//msWF1.SaveToFile(i_site, pin.NewPin2, "msWF"); 
			//msWF1.SaveToFile(i_site, pin.NewPin2, "D:\\Temp\\msWF");
			//msWF1.SaveToFile(i_site, pin.NewPin2, "..\\Datalog\\msWF");
			//msWaveForm msWF2(pin.NewPin0, 5);
			//int i_site = 2;
			//msWF2.SaveToFile(i_site, "ms_wf");
			//msWF2.SaveToFile("ms_wf2");
			//msWF2.SaveToFile("D:\\Temp\\ms_wf2");
			//msWF2.SaveToFile("..\\Datalog\\ms_wf2");
			//UF.Common.GetPinName(Qfvi_ch, 11, name);
		}	
	}
	hw.relay->open(pin.CBIT31); //open digital cbit FX_CBIT16;
	UF.Timer.Delay(0.002); //wait(2ms);

/////////////////////////////////end Max_Current_Clamp////////////////////////////////////
}