//==============================================================================
// VSX_Demo.cpp (User function)
//
//	void VSX_Demo_user_init(test_function& func)
//	void VSX_Demo(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "VSX_Demo.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void VSX_Demo_user_init(test_function& func)
{
	VSX_Demo_params *ours;
	ours = (VSX_Demo_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void VSX_Demo(test_function& func)
{
	// The two lines below must be the first two in the function.
	VSX_Demo_params *ours;
	ours = (VSX_Demo_params *)func.params;
	//ours ->generate_ramp_end

	int test_no = 1;
	double i;
	int j = 0;
	double result_mV; 
	double result_mI;
	//msDouble meas_v_hi(pin.VSX1_MH_A, (int)(ours->generate_ramp_start - ours->generate_ramp_end / ours->Ramp_step_size));	msDouble meas_v_hi(pin.VSX1_MH_A, (int)(ours->generate_ramp_start - ours->generate_ramp_end / ours->Ramp_step_size));
	
	msDouble meas_v_hf(pin.VSX1_F_A, 100);
	msDouble meas_v_hi(pin.VSX1_MH_A, 2);
	msDouble meas_v_lo(pin.VSX1_ML_A, 2);
	msDouble meas_i   (pin.VSX1_F_A, 2);
	msBool	 vsx_status_a (pin.VSX1_F_A,1);

	msDouble vh_array(pin.VSX1_F_A,(int)((ours->generate_ramp_end - ours->generate_ramp_start) / ours->ramp_step_size)+1); // calculate array size
	msDouble vl_array(pin.VSX1_ML_A,(int)((ours->generate_ramp_end - ours->generate_ramp_start) / ours->ramp_step_size)+1); // calculate array size
	msDouble i_array(pin.VSX1_F_A,(int)((ours->generate_ramp_end - ours->generate_ramp_start) / ours->ramp_step_size)+1);

    vsx_status_a =  VSX_Initialize(pin.VSX1_F_A, pin_group.ALL_FA,pin_group.ALL_MA); //single pin for board init, pins to connect 
	hw.vi->set_bandwidth(pin_group.ALL_FA, 1600);

	for( i = ours->generate_ramp_start; i <= ours->generate_ramp_end; i += ours->ramp_step_size)
  	  {
		hw.vi->force_v(pin.VSX1_F_A, i, ours->force_vrange);
		UF.Timer.Delay(ours->step_delay);

		hw.vi->measure_voltage(pin.VSX1_F_A, meas_v_hf, ours->meas_delay);
    	hw.vi->measure_voltage(pin.VSX1_ML_A, meas_v_lo,ours->meas_delay);
		hw.vi->measure_current(pin.VSX1_F_A, meas_i,ours->meas_delay,2e-3);

		START_SERIALIZATION
	    	meas_v_hf.get_avg(SiteI,pin.VSX1_F_A,&result_mV); 
			vh_array.set_site_pin_sample_value(SiteI,pin.VSX1_F_A,j,result_mV);
			meas_v_lo.get_avg(SiteI,pin.VSX1_ML_A,&result_mV); 
			vl_array.set_site_pin_sample_value(SiteI,pin.VSX1_ML_A,j,result_mV);
			meas_i.get_avg(SiteI,pin.VSX1_F_A,&result_mI);
			i_array.set_site_pin_sample_value(SiteI,pin.VSX1_F_A,j,result_mI);
		END_SERIALIZATION
			j++;
	}
		UF.Timer.Delay(1e-3);
		HVSX_EOT(pin_group.ALL_FA,pin_group.ALL_MA,pin_group.ALL_CBITS);// sets all outs to 0v, disconnects all Force and Measure


	smartDatalog(meas_v_hi, POWER_UNIT, test_no, pin.VSX1_MH_A);
	smartDatalog(meas_v_lo, POWER_UNIT, ++test_no, pin.VSX1_ML_A);
	smartDatalog(meas_i, POWER_UNIT, ++test_no, pin.VSX1_F_A);

}
