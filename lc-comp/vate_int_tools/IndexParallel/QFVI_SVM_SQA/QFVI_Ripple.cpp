//==============================================================================
// QFVI_Ripple.cpp (User function)
//
//	void QFVI_Ripple_user_init(test_function& func)
//	void QFVI_Ripple(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "QFVI_Ripple.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void QFVI_Ripple_user_init(test_function& func)
{
	QFVI_Ripple_params *ours;
	ours = (QFVI_Ripple_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void QFVI_Ripple(test_function& func)
{
	// The two lines below must be the first two in the function.
	QFVI_Ripple_params *ours;
	ours = (QFVI_Ripple_params *)func.params;

////////////////////////////QFVI_Ripple//////////////////////////////////

    int index, i, Qfvi_ch1, Qfvi_ch4;
	int NumSamples = 10;
	double bandwidth = 80e3;
	double SampleRate = 5.0e-6;
	double Force_ripple, Res_ripple, low_limit_offset, high_limit_offset;
	double credit = 0; 
	double time = 0;
	char name[256];
	char t_name[256];
        
/*	#define LOW_LIMIT_CASE1 0.997 //V
    #define HIGH_LIMIT_CASE1 1.003
        
    #define LOW_LIMIT_CASE2 238
    #define HIGH_LIMIT_CASE2 242
        
    #define LOW_LIMIT_CASE3 248
    #define HIGH_LIMIT_CASE3 252 */
    
    #define START_RAMP -2.0
    #define END_RAMP 2.0
    #define NUM_STEPS 20              

    #define VOUT 0.0 
	//hw.CBITS->initialize(alias.CBITS_23);
    hw.relay->close(pin.CBIT6); //close ovi chan CBIT6 cbit 
	UF.Timer.Delay(0.002); //wait(2ms)

    //dlog_text("Qfvi Series Test")
    index = 1; 
	//hw.QFVI->initialize(alias.QFVI_F3_L14);
	hw.DVI->initialize(alias.DVI_9);
	hw.vi->disable_alarm_checking();
                              
	Qfvi_ch1  = pin.QFVI_CH1_HF;
	Qfvi_ch4  = pin.QFVI_CH4_HF;
	     
	hw.vi->connect(pin_group.DVI_CHAN1); //connect ovi chan Ovi_ch1 remote
   
    UF.Timer.Delay(0.001); //wait(1ms)
	hw.vi->set_dc(pin.DVI_CH1_F, 0.0, 5.0, 100e-3, 100e-3); //set ovi chan Ovi_ch1 to fv 0.0v measure i max 100ma clamp imax 100.0ma imin -100.0ma

    Res_ripple = (END_RAMP - START_RAMP)/NUM_STEPS; 
    Force_ripple = START_RAMP;

    hw.vi->set_power_region(Qfvi_ch4, -1, 60); //set qfvi Qfvi_ch4 rails to min -1V max 60V
    msBool status(Qfvi_ch4);
	hw.vi->is_instrument_ready(Qfvi_ch4, 100e-3, status); //wait for qfvi Qfvi_ch4 rails ready
	if (status == 0)
	{
		UF.Common.GetPinName(Qfvi_ch4, 11, name);
		sprintf(t_name, " %s: instrument is not ready",name);
		UF.Common.InfoMessage(t_name);
	}
	else
	{
		hw.vi->set_bandwidth(Qfvi_ch4, bandwidth); //set qfvi Qfvi_ch4 bandwidth to 80KHz
		hw.vi->set_dc(Qfvi_ch4, 0.0, 60.0, 5, 5); //set qfvi Qfvi_ch4 irange to r5a iclamps to imax 5.0 imin -5.0
	         
		hw.vi->connect(pin_group.QFVI_CHAN4); //connect qfvi Qfvi_ch4 remote   
		//set qfvi Qfvi_ch4 to measure v max 60V         
		//gate qfvi Qfvi_ch4 on    

		hw.vi->connect_modulation(pin.QFVI_CH4_HF); //connect qfvi Qfvi_ch4 ripple bus to dut bus

		while (credit + 1e-9 < 1 && time < 80e-3)
		{
			time += 100e-6;
			UF.Timer.Delay(0.0001);
			hw.QFVI->get_gate_credit(alias.QFVI_F3_L14, QFVI_CH_4, credit); //wait for qfvi Qfvi_ch pulse ready;
		}
		if (credit + 1e-9 < 1)
		{
			UF.Common.GetPinName(Qfvi_ch4, 11, name);
			sprintf(t_name, " %s: timed out while waiting for credit",name);
			UF.Common.InfoMessage(t_name);
		}
		else
		{
			hw.vi->force_v(Qfvi_ch4, VOUT, 10, -5, 5); //set qfvi Qfvi_ch4 to fv VOUT max 10V

			hw.QFVI->set_sample_period(alias.QFVI_F3_L14, QFVI_CH_4, SampleRate);
			msDouble qfvi_out_ripple(Qfvi_ch4, NumSamples);
			for(i = 1; i <= NUM_STEPS+1; i++)
			{
				//if (i == 1 || i == 13 || i == 26 || i == 39 || i == 51)
				//{
					hw.vi->set_dc(pin.DVI_CH1_F, Force_ripple, 5, 100e-3, 100e-3); //set ovi chan Ovi_ch1 to fv Force_ripple measure i max 100ma clamp imax 100.0ma imin -100.0ma
					//UF.Timer.Delay(0.0005); //wait(500us)
					hw.vi->measure_voltage(Qfvi_ch4, qfvi_out_ripple, 500e-6); //measure qfvi Qfvi_ch4 for 10 samples every 5.1us averaged into qfvi_out_ripple
					//Ramp_ripple[1,i] = qfvi_out_ripple[1];
	        

					/*Explaination of errors in limits -------------------------
					-- Output of the QFVI voltage minus the forced ripple voltage = (VOUT - Force_ripple) 
					-- QFVI Ripple Offest Error = +/- (2mV + (0.0002*(VOUT - Force_ripple))) 
					-- QFVI Force & Measure Value Error = +/- (0.002*(VOUT)
					-- QFVI Force & Measure Range Error = +/- (0.002*60)
					-- OVI Force Value Error = +/- ((0.0005 * Force_ripple) 
					-- OVI Force Range Error = +/- (0.0005 * 16V)
					-- QFVI Ripple Input Gain Error +/- (0.003 * Force_ripple)*/


					low_limit_offset = (VOUT - Force_ripple) - (2e-3 + (0.0002*(VOUT - Force_ripple))) - ((0.002*(VOUT))+(0.002*60)) - ((0.0005 * Force_ripple) + (0.0005 * 16)) - (0.003 * Force_ripple);
					high_limit_offset = (VOUT - Force_ripple) + (2e-3 + (0.0002*(VOUT - Force_ripple))) + ((0.002*(VOUT))+(0.002*60)) + ((0.0005 * Force_ripple) + (0.0005 * 16)) + (0.003 * Force_ripple);
	        
					UF.DataLog.SetSubtestLimitMinMaxDouble(index, 1, 1, low_limit_offset, high_limit_offset);
					UF.DataLog.smartDatalog(qfvi_out_ripple, POWER_UNIT, index++, Qfvi_ch4);
				//}
				Force_ripple = -2.0 + (i * Res_ripple);
			}    
		}
		hw.vi->force_v(Qfvi_ch4, 0.0, 60.0, -5, 5); //set qfvi Qfvi_ch4 to fv 0.0
		UF.Timer.Delay(0.001); //wait(1ms)      
		hw.vi->gate_off(Qfvi_ch4); //gate qfvi Qfvi_ch4 off
		hw.vi->disconnect(pin_group.QFVI_CHAN4); //disconnect qfvi Qfvi_ch4    
	}
	hw.vi->set_dc(pin.DVI_CH1_F, 0.0, 5, 100e-3, 100e-3); //set ovi chan Ovi_ch1 to fv 0.0v measure i max 100ma clamp imax 100.0ma imin -100.0ma
	UF.Timer.Delay(0.001); //wait(1ms)
	hw.vi->disconnect(pin_group.DVI_CHAN1); //disconnect ovi chan Ovi_ch1
	hw.vi->disconnect_modulation(pin.QFVI_CH4_HF); //disconnect qfvi Qfvi_ch4 ripple bus
      
	hw.relay->open(pin.CBIT6); //open ovi chan CBIT6 cbit 
	UF.Timer.Delay(0.002); //wait(2ms)
////////////////////////////end QFVI_Ripple//////////////////////////////////
}
