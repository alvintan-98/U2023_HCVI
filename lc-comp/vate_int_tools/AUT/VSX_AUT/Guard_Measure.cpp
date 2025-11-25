//==============================================================================
// Guard_Measure.cpp (User function)
//
//	void Guard_Measure_user_init(test_function& func)
//	void Guard_Measure(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Guard_Measure.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Guard_Measure_user_init(test_function& func)
{
	Guard_Measure_params *ours;
	ours = (Guard_Measure_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Guard_Measure(test_function& func)
{
	// The two lines below must be the first two in the function.
	Guard_Measure_params *ours;
	ours = (Guard_Measure_params *)func.params;

	msDouble meas_v_f(pin.VSX2_F_A, 10);
	msDouble meas_v_hi(pin.VSX2_MH_A, 10);
	double result_mV_F;
	double result_mV_Hi;
	msDouble Delta(pin.VSX2_F_A);
	msBool	 vsx_status_a (pin.VSX2_F_A,2);

	vsx_status_a =  VSX_Initialize(pin.VSX1_F_A, pin_group.ALL_FA,pin_group.ALL_MA); //single pin for board init, pins to connect 
     
	UF.Timer.Delay(ours->delay);
	hw.relay->close(pin.U106_206);
	hw.vi->connect(pin.VSX2_F_A);
	hw.vi->connect(pin.VSX2_MH_A);
    hw.vi->set_bandwidth(pin.VSX2_F_A,1600);
	UF.Timer.Delay(ours->delay);	
	hw.vi->force_v(pin.VSX2_F_A, ours->ForceV_1250, ours->ForceV_1250);

	UF.Timer.Delay(ours->delay);
	hw.vi->measure_voltage(pin.VSX2_F_A, meas_v_f, 1e-3,ours->ForceV_1250);
	hw.vi->measure_voltage(pin.VSX2_MH_A, meas_v_hi, 1e-3,ours->ForceV_1250);
	START_SERIALIZATION
		meas_v_f.get_avg(SiteI,pin.VSX2_F_A,&result_mV_F); 
		meas_v_hi.get_avg(SiteI,pin.VSX2_MH_A,&result_mV_Hi); 
	END_SERIALIZATION
			
  	Delta = (result_mV_F - result_mV_Hi) ;
	smartDatalog(meas_v_f, POWER_UNIT, 1, pin.VSX2_F_A) ;
	smartDatalog(meas_v_hi, POWER_UNIT, 2, pin.VSX2_MH_A) ;
	smartDatalog(Delta, POWER_UNIT, 3, pin.VSX2_F_A) ;

	hw.vi->force_v(pin.VSX2_F_A, ours->ForceV_650, ours->ForceV_650);
	UF.Timer.Delay(ours->delay);
	hw.vi->measure_voltage(pin.VSX2_F_A, meas_v_f, 1e-3,ours->ForceV_650);
	hw.vi->measure_voltage(pin.VSX2_MH_A, meas_v_hi, 1e-3,ours->ForceV_650);
	START_SERIALIZATION
		meas_v_f.get_avg(SiteI,pin.VSX2_F_A,&result_mV_F); 
		meas_v_hi.get_avg(SiteI,pin.VSX2_MH_A,&result_mV_Hi); 
    END_SERIALIZATION
			
	Delta = (result_mV_F - result_mV_Hi) ;
	smartDatalog(meas_v_f, POWER_UNIT, 4, pin.VSX2_F_A) ;
	smartDatalog(meas_v_hi, POWER_UNIT, 5, pin.VSX2_MH_A) ;
	smartDatalog(Delta, POWER_UNIT, 6, pin.VSX2_F_A) ;

	hw.vi->force_v(pin.VSX2_F_A, ours->ForceV_250, ours->ForceV_250);
	UF.Timer.Delay(ours->delay);
	hw.vi->measure_voltage(pin.VSX2_F_A, meas_v_f, 1e-3,ours->ForceV_250);
	hw.vi->measure_voltage(pin.VSX2_MH_A, meas_v_hi, 1e-3,ours->ForceV_250);
	START_SERIALIZATION
		meas_v_f.get_avg(SiteI,pin.VSX2_F_A,&result_mV_F); 
		meas_v_hi.get_avg(SiteI,pin.VSX2_MH_A,&result_mV_Hi); 
	END_SERIALIZATION
			
	Delta = (result_mV_F - result_mV_Hi) ;
	smartDatalog(meas_v_f, POWER_UNIT, 7, pin.VSX2_F_A) ;
	smartDatalog(meas_v_hi, POWER_UNIT, 8, pin.VSX2_MH_A) ;
	smartDatalog(Delta, POWER_UNIT, 9, pin.VSX2_F_A) ;

	hw.vi->force_v(pin.VSX2_F_A, ours->ForceV_125, ours->ForceV_125);
	UF.Timer.Delay(ours->delay);
	hw.vi->measure_voltage(pin.VSX2_F_A, meas_v_f, 1e-3,ours->ForceV_125);
	hw.vi->measure_voltage(pin.VSX2_MH_A, meas_v_hi, 1e-3,ours->ForceV_125);
	START_SERIALIZATION
		meas_v_f.get_avg(SiteI,pin.VSX2_F_A,&result_mV_F); 
		meas_v_hi.get_avg(SiteI,pin.VSX2_MH_A,&result_mV_Hi); 
	END_SERIALIZATION
			
	hw.vi->force_v(pin.VSX2_F_A,0.0, 100.0);
    UF.Timer.Delay(ours->delay);
	hw.relay->open(pin_group.ALL_CBITS);
	UF.Timer.Delay(ours->delay*0.2);

	Delta = (result_mV_F - result_mV_Hi) ;
	smartDatalog(meas_v_f, POWER_UNIT, 10, pin.VSX2_F_A) ;
	smartDatalog(meas_v_hi, POWER_UNIT, 11, pin.VSX2_MH_A) ;
	smartDatalog(Delta, POWER_UNIT, 12, pin.VSX2_F_A) ;

	HVSX_EOT(pin_group.ALL_FA,pin_group.ALL_MA,pin_group.ALL_CBITS);  //end of test
}
