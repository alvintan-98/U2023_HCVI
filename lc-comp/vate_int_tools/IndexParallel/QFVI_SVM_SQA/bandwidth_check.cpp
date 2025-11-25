//==============================================================================
// Bandwidth_Check.cpp (User function)
//
//	void Bandwidth_Check_user_init(test_function& func)
//	void Bandwidth_Check(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Bandwidth_Check.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Bandwidth_Check_user_init(test_function& func)
{
	Bandwidth_Check_params *ours;
	ours = (Bandwidth_Check_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Bandwidth_Check(test_function& func)
{
	// The two lines below must be the first two in the function.
	Bandwidth_Check_params *ours;
	ours = (Bandwidth_Check_params *)func.params;

////////////////////////////Bandwidth_Check//////////////////////////////////
//test to show QFVI can control the Bandwidth

    int i, index, Qfvi_ch, Qfvi_ch_connect;
    double Llimit_Itest, Ulimit_Itest, hold_off;
	QFVI_CHANNEL_e ch;
	double bandwidth = 80e3;
	double SampleRate = 5.0e-6;
	char name[256];
	char t_name[256];
	char PlotTName[64], PlotSTName[32];
	boolean StoreResults = false;

	#define NUM_MSR_SAMPLES 4095
    
    #define Freq 3
    #define NUM_AVG_SAMPLES 10
	#define NUM_Test_Chans 4
            
    #define START_VOLTAGE 2.0 //V
	#define ACTUAL_RES_VALUE 12.0

    //dlog_text("Bandwidth Test")
	//hw.CBITS->initialize(alias.CBITS_23);
	//hw.QFVI->initialize(alias.QFVI_F3_L14);

	hw.vi->disable_alarm_checking();

    hw.relay->close(pin.CBIT31); //close digital cbit FX_CBIT16
    hw.relay->close(pin.CBIT25); //close digital cbit FX_CBIT10 -- 12ohms
    UF.Timer.Delay(0.002); //wait(2ms)

	for(int m = 1; m <= NUM_Test_Chans; m++)
	{
		if (m == 1)
		{
			ch = QFVI_CH_1;
			hw.relay->close(pin.CBIT20); //close digital cbit FX_CBIT5
			Qfvi_ch = pin.QFVI_CH1_HF;
			Qfvi_ch_connect = pin_group.QFVI_CHAN1;
            index = 1;
		}
        else if (m == 2)
		{

			ch = QFVI_CH_2;
			hw.relay->open(pin.CBIT20);
            hw.relay->close(pin.CBIT21); //close digital cbit FX_CBIT6
            Qfvi_ch = pin.QFVI_CH2_HF;
			Qfvi_ch_connect = pin_group.QFVI_CHAN2;
            index = 4;
		}
        else if (m == 3)
		{
			ch = QFVI_CH_3;
            hw.relay->close(pin.CBIT22); //close digital cbit FX_CBIT7
			hw.relay->open(pin.CBIT21);
            Qfvi_ch = pin.QFVI_CH3_HF;
			Qfvi_ch_connect = pin_group.QFVI_CHAN3;
            index = 7;
		}
        else
		{
			ch = QFVI_CH_4;
            hw.relay->close(pin.CBIT23); //close digital cbit FX_CBIT8
			hw.relay->open(pin.CBIT22);
            Qfvi_ch = pin.QFVI_CH4_HF;
			Qfvi_ch_connect = pin_group.QFVI_CHAN4;
            index = 10;
		}   
		msBool status(Qfvi_ch);
		hw.vi->set_power_region(Qfvi_ch, -25, 25); //set qfvi Qfvi_ch rails to min -25V max 25V
 		hw.QFVI->set_sample_period(alias.QFVI_F3_L14, ch, SampleRate );
		hw.QFVI->enable_measure_filter(alias.QFVI_F3_L14,ch);
		hw.vi->set_bandwidth(Qfvi_ch, bandwidth); //set qfvi Qfvi_ch bandwidth to 80KHz

		//hw.vi->set_dc(Qfvi_ch, 0.0, 60.0, 0.2, 0.5); //set qfvi Qfvi_ch irange to r5a iclamps to imax 5a imin -5a
		hw.vi->force_v(Qfvi_ch, 0.0, 25.0, 0.2, 0.5);//set qfvi Qfvi_ch to fv 60.0v max r60v; 
		hw.vi->clear_alarm_status(Qfvi_ch);

 		hw.vi->is_instrument_ready(Qfvi_ch, 100e-3, status); //wait for qfvi Qfvi_ch rails ready   
		if (status == 0)
		{
			UF.Common.GetPinName(Qfvi_ch, 11, name);
			sprintf(t_name, " %s: timed out while waiting for rails ready",name);
			UF.Common.InfoMessage(t_name);
			continue;
		}
		//hw.vi->force_i(Qfvi_ch, 100e-3, 500e-3, -25.0, 25.0); //set qfvi Qfvi_ch vrange to r60v vclamps to vmax 25v vmin -25v
  //      hw.vi->force_v(Qfvi_ch, 0.0, 5.0, -500e-3, 500e-3); //set qfvi Qfvi_ch to fv 0.0V max 5v irange to 500ma iclamps to imax 500ma imin -500ma
		hw.vi->connect(Qfvi_ch_connect);	//connect qfvi Qfvi_ch remote  
        UF.Timer.Delay(10e-3);				//wait(10ms)

        //Load_pulse_on_volt_Seq(Qfvi_ch, START_VOLTAGE, SAMPLE_RATE, MAX_NUM_MSR_SAMPLES)
		double value;
		msDouble i_meas_array(Qfvi_ch, 200);
		msDouble Avg(Qfvi_ch, NUM_AVG_SAMPLES);//, 10
		
		for(i = 1; i <= Freq; i++)
		{
			if (i == 1)
			{
				strcpy(PlotTName,"..\\Data_Files\\Bandwidth\\Chk_5Khz");				
				hw.vi->set_bandwidth(Qfvi_ch, 5e3); //set qfvi Qfvi_ch bandwidth to 5KHz             
                Llimit_Itest = START_VOLTAGE / ACTUAL_RES_VALUE * 0.15;
                Ulimit_Itest = START_VOLTAGE / ACTUAL_RES_VALUE * 0.5;
				hold_off = 0.0e-6; //3.0
			}
            else if (i == 2)
			{
				strcpy(PlotTName,"..\\Data_Files\\Bandwidth\\Chk_40Khz");				
                hw.vi->set_bandwidth(Qfvi_ch, 40e3); //set qfvi Qfvi_ch bandwidth to 40KHz             
                Llimit_Itest = START_VOLTAGE / ACTUAL_RES_VALUE * 0.65;
                Ulimit_Itest = START_VOLTAGE / ACTUAL_RES_VALUE * 0.975;
				hold_off = 0.0e-6;
			}
            else
			{
				strcpy(PlotTName,"..\\Data_Files\\Bandwidth\\Chk_160Khz");				
                hw.vi->set_bandwidth(Qfvi_ch, 160e3); //set qfvi Qfvi_ch bandwidth to 160KHz             
                Llimit_Itest = START_VOLTAGE / ACTUAL_RES_VALUE * 0.70;
                Ulimit_Itest = START_VOLTAGE / ACTUAL_RES_VALUE * 0.975;
				hold_off = 0.0e-6;
			}
               
 			//hw.QFVI->set_sample_period(alias.QFVI_F3_L14, ch, SAMPLE_RATE );
			UF.Timer.Delay(10e-3);
			hw.vi->setup_gate(Qfvi_ch, START_VOLTAGE, 25.0, 200e-3, 200e-3, 2e-3); //700.0e-6); 
			hw.vi->is_instrument_ready(Qfvi_ch, 80e-3, status);//
			if (status == 0)
			{
				UF.Common.GetPinName(Qfvi_ch, 11, name);
				sprintf(t_name, " %s: Bandwith_Check:instrument is not ready",name);
				UF.Common.InfoMessage(t_name);
				continue;
			}	
			//hw.vi->force_v(Qfvi_ch, START_VOLTAGE, 5.0, -200e-3, 200e-3);
			hw.vi->gate_on(Qfvi_ch);
			hw.vi->measure_current(Qfvi_ch, i_meas_array, hold_off); //measure qfvi Qfvi_ch for Num_Samples samples every float(qfvi_sample_rate) 
			hw.vi->force_v(Qfvi_ch, 0, 5.0, -200e-3, 200e-3);
			UF.Timer.Delay(0.002); //wait(2ms)
			hw.vi->gate_off(Qfvi_ch);
	
            SetSubtestLimitMinMaxDouble(index, 1, 1, Llimit_Itest, Ulimit_Itest);
			for(int j = 0; j < NUM_AVG_SAMPLES; j++)
			{
				i_meas_array.get_site_pin_sample_value(1, Qfvi_ch, j, &value);
				Avg.set_site_pin_sample_value(1, Qfvi_ch, j, value);
			}
			if(i == 3)
				smartDatalog(Avg, POWER_MILLI, index++, Qfvi_ch, DATALOG_MIN);
			else
				smartDatalog(Avg, POWER_MILLI, index++, Qfvi_ch);

			// Routine for Saving Captured Data for Analysis
			if (StoreResults)
			{			
				strcpy(PlotSTName,"Chan");
				strcat(PlotTName, PlotSTName);
				i_meas_array.SaveToFile(PlotTName);
			}
		}
		hw.vi->set_dc(Qfvi_ch, 0, 5.0, 200e-3, 500e-3);
        hw.vi->gate_off(Qfvi_ch); //gate qfvi Qfvi_ch off
        hw.vi->disconnect(Qfvi_ch_connect); //disconnect qfvi Qfvi_ch
        hw.relay->open(pin.CBIT20); //open digital cbit FX_CBIT5
        hw.relay->open(pin.CBIT21); //open digital cbit FX_CBIT6
        hw.relay->open(pin.CBIT22); //open digital cbit FX_CBIT7
        hw.relay->open(pin.CBIT23); //open digital cbit FX_CBIT8
        UF.Timer.Delay(0.002); //wait(2ms)			
	}
	hw.relay->open(pin.CBIT25); //open digital cbit <: FX_CBIT10, FX_CBIT16 :>
	hw.relay->open(pin.CBIT31);
    UF.Timer.Delay(0.002); //wait(2ms)        
////////////////////////////end Bandwidth_Check//////////////////////////////////
}
