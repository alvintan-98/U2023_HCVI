//==============================================================================
// V_GT_CL.cpp (User function)
// 
//    void V_GT_CL_user_init(test_function& func)
//    void V_GT_CL(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "V_GT_CL.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void V_GT_CL_user_init(test_function& func)
{
	V_GT_CL_params *ours;
    ours = (V_GT_CL_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void V_GT_CL(test_function& func)
{
    // The two lines below must be the first two in the function.
    V_GT_CL_params *ours;
    ours = (V_GT_CL_params *)func.params;

	 
 	CMicroTimer tim;
	tim.Start();

	lzb_18->init();
	lzb_18->set_meas_mode(LZB_OUTPUT_VOLTAGE);
	delay(3);
 
    float Vlzb20V=0.0, Ilzb10mA=0.0;

 //*************************************************************************

	lzb_18->close_relay(LZB_CONN_GND);
	lzb_18->close_relay(LZB_CONN_OUT);
	lzb_18->open_relay(LZB_MUX_OUT_1);// open
	lzb_18->close_relay(LZB_MUX_GND_6);
	lzb_18->close_relay(LZB_CONN_CLAMP);// closes clamp relay to mux
    wait.delay_10_us(200);

	lzb_18->set_meas_mode(LZB_OUTPUT_VOLTAGE);	
    delay(1);

	lzb_18->set_voltage(ours->VZap_V); 
	delay(ours->Zap_mS);				


	//with Clamp = 14V,  vi= 20V /10mA 
    lzb_18->set_clamp(14.0f);//set clamp to 14V
	lzb_18->set_current(ours->Ilzb_10mA); 
	delay(10);
	Vlzb20V = lzb_18->measure(); 

	lzb_18->set_meas_mode(LZB_OUTPUT_CURRENT);	
	delay(10);
	Ilzb10mA = lzb_18->measure(); 

	//***********Datalog***************************
	 do_dlog(func, 0, Vlzb20V, ours->fail_bin, NULL, POWER_UNIT);
	 do_dlog(func, 1, Ilzb10mA, ours->fail_bin, NULL, POWER_MILLI);

	// with No Clamp 20 V /10mA 
	lzb_18->set_meas_mode(LZB_OUTPUT_VOLTAGE);	
    delay(1);
	lzb_18->open_relay(LZB_CONN_CLAMP);// no clamp
	lzb_18->set_current(ours->Ilzb_10mA); 
	delay(10);
	Vlzb20V = lzb_18->measure(); 

	lzb_18->set_meas_mode(LZB_OUTPUT_CURRENT);	
	delay(1);
	Ilzb10mA = lzb_18->measure(); 

	//***********Datalog***************************
	do_dlog(func, 2, Vlzb20V, ours->fail_bin, NULL, POWER_UNIT);
	do_dlog(func, 3, Ilzb10mA, ours->fail_bin, NULL, POWER_MILLI);

	lzb_18->set_meas_mode(LZB_OUTPUT_VOLTAGE);	
    delay(1);

	lzb_18->set_current(10e-3);
	lzb_18->set_voltage(0.0);
	delay(1);

	lzb_18->open_relay(LZB_CONN_GND);
	lzb_18->open_relay(LZB_CONN_OUT);
	lzb_18->open_relay(LZB_MUX_OUT_1);
	lzb_18->open_relay(LZB_MUX_OUT_4);
	lzb_18->open_relay(LZB_MUX_GND_6); 
	lzb_18->open_relay(LZB_CONN_CLAMP);

	lzb_18->init();
	delay(2); 
	float TT = tim.GetElapsedTime();
	do_dlog(func, 4, TT/10e5, ours->fail_bin, NULL, POWER_MILLI);

}
