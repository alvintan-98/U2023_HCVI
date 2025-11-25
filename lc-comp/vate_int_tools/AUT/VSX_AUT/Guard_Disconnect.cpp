//==============================================================================
// Guard_Disconnect.cpp (User function)
//
//	void Guard_Disconnect_user_init(test_function& func)
//	void Guard_Disconnect(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Guard_Disconnect.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Guard_Disconnect_user_init(test_function& func)
{
	Guard_Disconnect_params *ours;
	ours = (Guard_Disconnect_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Guard_Disconnect(test_function& func)
{
	// The two lines below must be the first two in the function.
	Guard_Disconnect_params *ours;
	ours = (Guard_Disconnect_params *)func.params;
	
	msDouble meas_v_f(pin.VSX2_F_A, 10);
	msDouble meas_v_mh(pin.VSX2_MH_A, 200);
	msDouble meas_v_ml(pin.VSX2_ML_A, 200);
	msDouble meas_ovi(pin.OVI2_F, 100);
	msDouble meas_ovi_i(pin.OVI2_F, 100); 
	msBool	 vsx_status_a (pin.VSX2_F_A,2);

	hw.vi->disable_alarm_checking();
	vsx_status_a =  VSX_Initialize(pin.VSX2_F_A, pin_group.ALL_FA,pin_group.ALL_MA); //single pin for board init, pins to connect 

	hw.relay->open(pin_group.ALL_CBITS);
	hw.vi->disconnect(pin.OVI2_F);
	hw.vi->disconnect(pin.OVI2_S);
	hw.vi->disconnect(pin.OVI_GND);
		 
	hw.vi->set_bandwidth(pin.VSX2_F_A,1600);
	hw.vi->clear_alarm_status(pin.OVI2_F);
	hw.vi->set_dc(pin.OVI2_F,0.00,2.00,1e-3,1e-3);
    hw.vi->force_v(pin.VSX2_F_A, 0.00, 100);
	 
	hw.vi->connect(pin.VSX2_MH_A);
	hw.vi->connect(pin.VSX2_ML_A);
	hw.vi->connect(pin.VSX2_F_A);	 
	hw.vi->connect(pin.OVI2_F);
	hw.vi->connect(pin.OVI_GND);
	UF.Timer.Delay(3e-3);	//wait time

	hw.relay->close(pin.U105_205); // vsx_2_ml to vsx_2_f_a
	hw.relay->close(pin.U106_206); // vsx_2_mh to vsx_2_g_a
	hw.relay->close(pin.k106_206); // vsx_2_f_a
 	hw.relay->close(pin.k107_207); // OVI_2_F_S
	UF.Timer.Delay(3e-3);	//wait time
 
	hw.vi->measure_voltage(pin.VSX2_F_A, meas_v_f, 1e-3,100);	 //verify HF is 0
	hw.vi->measure_voltage(pin.VSX2_MH_A, meas_v_mh, 1e-3,100); //verify gaurd is 0
    hw.vi->measure_voltage(pin.VSX2_ML_A, meas_v_ml, 1e-3,100); //verify HF connection 
	hw.vi->measure_voltage(pin.OVI2_F,meas_ovi,1e-3);
	hw.vi->set_dc(pin.OVI2_F,-3.00,5.00,-500e-6,1e-3); // force 500uA
    hw.vi->force_v(pin.VSX2_F_A, 1.00, 100);

	UF.Timer.Delay(3e-3);	//wait time
    hw.vi->measure_diff_voltage(pin.VSX2_ML_A,pin.VSX2_MH_A,meas_v_ml,10,ours->delay);// differential force to guard
    smartDatalog(meas_v_ml, POWER_UNIT, 1, pin.VSX2_ML_A) ;

	hw.vi->force_v(pin.VSX2_F_A, 0.00, 100);
	hw.VSX->set_guard_disconnect_mode(alias.Slot_17_VSX,0x0A,VSX_GM_GROUNDED);
    hw.vi->disconnect(pin.VSX2_F_A);
	UF.Timer.Delay(3e-3);
	
    // hw.vi->measure_diff_voltage(pin.VSX2_ML_A,pin.VSX2_MH_A,meas_v_ml,10,ours->delay);// debug
    hw.vi->measure_voltage(pin.OVI2_F,meas_ovi,1e-3); 
	smartDatalog(meas_ovi, POWER_UNIT, 2, pin.OVI2_F) ;
 
	hw.vi->connect(pin.VSX2_F_A);
    UF.Timer.Delay(3e-3);	//wait time
	hw.VSX->set_guard_disconnect_mode(alias.Slot_17_VSX,0x0A,VSX_GM_FLOATING);
	hw.vi->disconnect(pin.VSX2_F_A);
	UF.Timer.Delay(3e-3);	//wait time
	 
	hw.vi->measure_voltage(pin.OVI2_F,meas_ovi,1e-3); 
	smartDatalog(meas_ovi, POWER_UNIT, 3, pin.OVI2_F) ;
  
	hw.vi->set_dc(pin.OVI2_F,0.00,5.00,500e-6,1e-3);
    hw.vi->force_v(pin.VSX2_F_A, 0.00, 100);
    UF.Timer.Delay(3e-3);	//wait time

	hw.vi->disconnect(pin.OVI2_F);
	hw.vi->disconnect(pin.OVI2_S);
	hw.vi->disconnect(pin.OVI_GND);
	hw.vi->enable_alarm_checking();

	HVSX_EOT(pin_group.ALL_FB,pin_group.ALL_MB,pin_group.ALL_CBITS);  //end of test
}
