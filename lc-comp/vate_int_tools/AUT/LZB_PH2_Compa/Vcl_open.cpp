//==============================================================================
// Vcl_open.cpp (User function)
// 
//    void Vcl_open_user_init(test_function& func)
//    void Vcl_open(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Vcl_open.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Vcl_open_user_init(test_function& func)
{
	Vcl_open_params *ours;
    ours = (Vcl_open_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Vcl_open(test_function& func)
{
    // The two lines below must be the first two in the function.
    Vcl_open_params *ours;
    ours = (Vcl_open_params *)func.params;



	// This function verifies the clamp to determine
	// 1- the open circuit conditions of simulating a blown link
	// 2- open test: the measured V/I values when V is set to > or < the set clamp value
	// 3- the clamp current sinking capability. Scope for glitches during Debug


	CMicroTimer tim;
	tim.Start();

    lzb_18->init();
	delay(2);
 
    float Vclamp38mA=0.0, Vclamp42mA=0.0, Vclamp280mA=0.0, Vclamp410mA=0.0;
    float Iclamp38mA=0.0, Iclamp42mA=0.0, Iclamp280mA=0.0, Iclamp410mA=0.0;

 //*************************************************************************

	// 1- open test: the measured value when voltage is programmed to exceed the set clamp value

	lzb_18->close_relay(LZB_CONN_GND);
	lzb_18->close_relay(LZB_CONN_OUT);
	lzb_18->open_relay(LZB_MUX_OUT_1);// open
	lzb_18->close_relay(LZB_MUX_GND_6);
	lzb_18->close_relay(LZB_CONN_CLAMP);// closes clamp relay to mux
    wait.delay_10_us(200);
    lzb_18->set_clamp(0.0f);//set voltage clamp to 0V

	lzb_18->set_voltage(ours->VZap_V); // initially at 0
	delay(ours->Zap_mS);				

	// --------------- Vclamp = 0 Tests ---------------------
	//38mA Vclamp =0
	lzb_18->set_meas_mode(LZB_OUTPUT_VOLTAGE);
	delay(1);
	lzb_18->set_current(ours->IZap_mA_38); 
	delay(10);
	Vclamp38mA = lzb_18->measure(); 
	lzb_18->set_meas_mode(LZB_OUTPUT_CURRENT);	
	delay(2);
	Iclamp38mA = lzb_18->measure(); 

	//42mA
	lzb_18->set_meas_mode(LZB_OUTPUT_VOLTAGE);	
	lzb_18->set_current(ours->IZap_mA_42); 
	delay(15);
	Vclamp42mA = lzb_18->measure(); 
	lzb_18->set_meas_mode(LZB_OUTPUT_CURRENT);
	delay(10);
	Iclamp42mA = lzb_18->measure(); 

	//280mA
	lzb_18->set_meas_mode(LZB_OUTPUT_VOLTAGE);
	lzb_18->set_current(ours->IZap_mA_280); 
	delay(15);
	Vclamp280mA = lzb_18->measure(); 
	lzb_18->set_meas_mode(LZB_OUTPUT_CURRENT);
	delay(10);
	Iclamp280mA = lzb_18->measure(); 

	//410mA
	lzb_18->set_meas_mode(LZB_OUTPUT_VOLTAGE);
	lzb_18->set_current(ours->IZap_mA_410); 
	delay(15);
	Vclamp410mA = lzb_18->measure();

	lzb_18->set_meas_mode(LZB_OUTPUT_CURRENT);
	delay(10);
	Iclamp410mA = lzb_18->measure();

	//***********Datalog Vclamp =  0 ***************************
	do_dlog(func, 0, Vclamp38mA, ours->fail_bin, NULL, POWER_UNIT);
	do_dlog(func, 1, Iclamp38mA, ours->fail_bin, NULL, POWER_MILLI);
	do_dlog(func, 2, Vclamp42mA, ours->fail_bin, NULL, POWER_UNIT);
	do_dlog(func, 3, Iclamp42mA, ours->fail_bin, NULL, POWER_MILLI);
	do_dlog(func, 4, Vclamp280mA, ours->fail_bin, NULL, POWER_UNIT);
	do_dlog(func, 5, Iclamp280mA, ours->fail_bin, NULL, POWER_MILLI);
	do_dlog(func, 6, Vclamp410mA, ours->fail_bin, NULL, POWER_UNIT);
	do_dlog(func, 7, Iclamp410mA, ours->fail_bin, NULL, POWER_MILLI);


	// --------------- Vclamp = 7 Tests ---------------------

    lzb_18->set_clamp(7);//set voltage clamp to 7
    wait.delay_10_us(300);

	//38mA Vclamp =7
	lzb_18->set_meas_mode(LZB_OUTPUT_VOLTAGE);
	delay(10);
	lzb_18->set_current(ours->IZap_mA_38); 
	delay(15);
	Vclamp38mA = lzb_18->measure(); 
	lzb_18->set_meas_mode(LZB_OUTPUT_CURRENT);	
	delay(10);
	Iclamp38mA = lzb_18->measure(); 

	//42mA
	lzb_18->set_meas_mode(LZB_OUTPUT_VOLTAGE);	
	lzb_18->set_current(ours->IZap_mA_42); 
	delay(15);
	Vclamp42mA = lzb_18->measure(); 
	lzb_18->set_meas_mode(LZB_OUTPUT_CURRENT);
	delay(10);
	Iclamp42mA = lzb_18->measure(); 

	//280mA
	lzb_18->set_meas_mode(LZB_OUTPUT_VOLTAGE);
	lzb_18->set_current(ours->IZap_mA_280); 
	delay(15);
	Vclamp280mA = lzb_18->measure(); 
	lzb_18->set_meas_mode(LZB_OUTPUT_CURRENT);
	delay(10);
	Iclamp280mA = lzb_18->measure(); 

	//410mA
	lzb_18->set_meas_mode(LZB_OUTPUT_VOLTAGE);
	lzb_18->set_current(ours->IZap_mA_410); 
	delay(15);
	Vclamp410mA = lzb_18->measure();

	lzb_18->set_meas_mode(LZB_OUTPUT_CURRENT);
	delay(10);
	Iclamp410mA = lzb_18->measure();

	//***********Datalog Vclamp =  7V ***************************
	do_dlog(func, 8, Vclamp38mA, ours->fail_bin, NULL, POWER_UNIT);
	do_dlog(func, 9, Iclamp38mA, ours->fail_bin, NULL, POWER_MILLI);
	do_dlog(func, 10, Vclamp42mA, ours->fail_bin, NULL, POWER_UNIT);
	do_dlog(func, 11, Iclamp42mA, ours->fail_bin, NULL, POWER_MILLI);
	do_dlog(func, 12, Vclamp280mA, ours->fail_bin, NULL, POWER_UNIT);
	do_dlog(func, 13, Iclamp280mA, ours->fail_bin, NULL, POWER_MILLI);
	do_dlog(func, 14, Vclamp410mA, ours->fail_bin, NULL, POWER_UNIT);
	do_dlog(func, 15, Iclamp410mA, ours->fail_bin, NULL, POWER_MILLI);


	// --------------- Vclamp = 14 Tests ---------------------

    lzb_18->set_clamp(14); // set voltage clamp to 14
    wait.delay_10_us(300);

	//38mA Vclamp =14
	lzb_18->set_meas_mode(LZB_OUTPUT_VOLTAGE);
	delay(10);
	lzb_18->set_current(ours->IZap_mA_38); 
	delay(15);
	Vclamp38mA = lzb_18->measure(); 
	lzb_18->set_meas_mode(LZB_OUTPUT_CURRENT);	
	delay(10);
	Iclamp38mA = lzb_18->measure(); 

	//42mA
	lzb_18->set_meas_mode(LZB_OUTPUT_VOLTAGE);	
	lzb_18->set_current(ours->IZap_mA_42); 
	delay(15);
	Vclamp42mA = lzb_18->measure(); 
	lzb_18->set_meas_mode(LZB_OUTPUT_CURRENT);
	delay(10);
	Iclamp42mA = lzb_18->measure(); 

	//280mA
	lzb_18->set_meas_mode(LZB_OUTPUT_VOLTAGE);
	lzb_18->set_current(ours->IZap_mA_280); 
	delay(15);
	Vclamp280mA = lzb_18->measure(); 
	lzb_18->set_meas_mode(LZB_OUTPUT_CURRENT);
	delay(10);
	Iclamp280mA = lzb_18->measure(); 

	//410mA
	lzb_18->set_meas_mode(LZB_OUTPUT_VOLTAGE);
	lzb_18->set_current(ours->IZap_mA_410); 
	delay(15);
	Vclamp410mA = lzb_18->measure();

	lzb_18->set_meas_mode(LZB_OUTPUT_CURRENT);
	delay(10);
	Iclamp410mA = lzb_18->measure();

	lzb_18->set_current(10.0e-3); 
	lzb_18->set_voltage(0.0);
	delay(2);

	lzb_18->open_relay(LZB_CONN_GND);
	lzb_18->open_relay(LZB_CONN_OUT);
	lzb_18->open_relay(LZB_MUX_OUT_1);
	lzb_18->open_relay(LZB_MUX_OUT_4);
	lzb_18->open_relay(LZB_MUX_GND_6); 
	lzb_18->open_relay(LZB_CONN_CLAMP);

	lzb_18->init();
	delay(1); 
	//***********Datalog Vclamp =  14 ***************************
	do_dlog(func, 16, Vclamp38mA, ours->fail_bin, NULL, POWER_UNIT);
	do_dlog(func, 17, Iclamp38mA, ours->fail_bin, NULL, POWER_MILLI);
	do_dlog(func, 18, Vclamp42mA, ours->fail_bin, NULL, POWER_UNIT);
	do_dlog(func, 19, Iclamp42mA, ours->fail_bin, NULL, POWER_MILLI);
	do_dlog(func, 20, Vclamp280mA, ours->fail_bin, NULL, POWER_UNIT);
	do_dlog(func, 21, Iclamp280mA, ours->fail_bin, NULL, POWER_MILLI);
	do_dlog(func, 22, Vclamp410mA, ours->fail_bin, NULL, POWER_UNIT);
	do_dlog(func, 23, Iclamp410mA, ours->fail_bin, NULL, POWER_MILLI);
 
	float TT = tim.GetElapsedTime();
	do_dlog(func, 24, TT/10e5, ours->fail_bin, NULL, POWER_MILLI);


}
