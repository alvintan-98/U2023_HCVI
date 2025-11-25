//==============================================================================
// Current_Limiter.cpp (User function)
//
//	void Current_Limiter_user_init(test_function& func)
//	void Current_Limiter(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Current_Limiter.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Current_Limiter_user_init(test_function& func)
{
	Current_Limiter_params *ours;
	ours = (Current_Limiter_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Current_Limiter(test_function& func)
{
	// The two lines below must be the first two in the function.
	Current_Limiter_params *ours;
	ours = (Current_Limiter_params *)func.params;

	int test_no = 1;
	double i;
	int j = 0;
	double result_mV; 
	double result_mI;

	msDouble meas_v_hf(pin.VSX1_F_B, 1);
	msDouble meas_v_hi(pin.VSX2_F_B, 2);
	msDouble meas_v_lo(pin.VSX2_F_B, 2);
	msDouble meas_i   (pin.VSX1_F_B, 2);

	msDouble vh_array(pin.VSX1_F_B,(int)((ours->end_v - ours->start_v) / ours->step_size)+1); // calculate array size
	msDouble vl_array(pin.VSX2_F_B,(int)((ours->end_v - ours->start_v) / ours->step_size)+1); // calculate array size
	msDouble i_array(pin.VSX1_F_B,(int)((ours->end_v - ours->start_v) / ours->step_size)+1) ;
	msBool   vsx_status(pin.VSX1_F_B,1);

    vsx_status =  VSX_Initialize(pin.VSX1_F_B, pin_group.ALL_FB,pin_group.ALL_MB); //single pin for board init, pins to connect 
	
	UF.Timer.Delay(10e-3);
	hw.vi->set_bandwidth(pin.VSX1_F_B, 1600);


	for( i = ours->start_v; i <= ours->end_v; i += ours->step_size)
	{
		hw.vi->force_v(pin.VSX1_F_B, i, ours->end_v);
		UF.Timer.Delay(ours->delay_time);
		hw.vi->measure_voltage(pin.VSX1_F_B, meas_v_hf, ours->meas_delay);
		hw.vi->measure_current(pin.VSX1_F_B, meas_i, ours->meas_delay);
        hw.vi->measure_diff_voltage(pin.VSX1_F_B,pin.VSX2_F_B,meas_v_hi,1250,ours->meas_delay);
	

	    START_SERIALIZATION
			meas_v_hi.get_avg(SiteI,pin.VSX1_F_B,&result_mV); 
			vl_array.set_site_pin_sample_value(SiteI,pin.VSX2_F_B,j,result_mV);
	    	meas_v_hf.get_avg(SiteI,pin.VSX1_F_B,&result_mV); 
			vh_array.set_site_pin_sample_value(SiteI,pin.VSX1_F_B,j,result_mV);
			meas_i.get_avg(SiteI,pin.VSX1_F_B,&result_mI);
			i_array.set_site_pin_sample_value(SiteI,pin.VSX1_F_B,j,result_mI);
		END_SERIALIZATION
		j++;
	}
		UF.Timer.Delay(1e-3);
		hw.vi->force_v(pin_group.ALL_FB,50.0, 100.0);
		hw.vi->measure_voltage(pin.VSX1_F_B, meas_v_hf, 1e-3,i); // sanity check
		hw.vi->measure_voltage(pin.VSX2_F_B, meas_v_hi, 1e-3,i);


		HVSX_EOT(pin_group.ALL_FB,pin_group.ALL_MB,pin_group.ALL_CBITS);

	smartDatalog(meas_v_hi, POWER_UNIT, test_no, pin.VSX2_F_B);
/*	smartDatalog(meas_v_lo, POWER_UNIT, ++test_no, pin.VSX2_F_B);
	smartDatalog(meas_i, POWER_UNIT, ++test_no, pin.VSX1_F_B);
*/
	






}
