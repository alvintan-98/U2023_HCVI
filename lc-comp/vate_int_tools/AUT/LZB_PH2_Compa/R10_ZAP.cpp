//==============================================================================
// R10_ZAP.cpp (User function)
// 
//    void R10_ZAP_user_init(test_function& func)
//    void R10_ZAP(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "R10_ZAP.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void R10_ZAP_user_init(test_function& func)
{
	R10_ZAP_params *ours;
    ours = (R10_ZAP_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void R10_ZAP(test_function& func)
{
    // The two lines below must be the first two in the function.
    R10_ZAP_params *ours;
    ours = (R10_ZAP_params *)func.params;
	 

	CMicroTimer tim;
	tim.Start();

	lzb_18->init();
	lzb_18->set_meas_mode(LZB_OUTPUT_VOLTAGE);
	delay(3);
 
    float Vlzb38mA=0.0, Vlzb42mA=0.0, Vlzb280mA=0.0, Vlzb410mA=0.0;
    float Ilzb38mA=0.0, Ilzb42mA=0.0, Ilzb280mA=0.0, Ilzb410mA=0.0;

 //*************************************************************************
 // alternating channel 1 and 4
	lzb_18->close_relay(LZB_CONN_GND);
	lzb_18->close_relay(LZB_CONN_OUT);
	lzb_18->close_relay(LZB_MUX_OUT_1);

	lzb_18->close_relay(LZB_MUX_GND_6);
	lzb_18->open_relay(LZB_CONN_CLAMP);//open clamp relay to mux
    wait.delay_10_us(200);

	lzb_18->set_meas_mode(LZB_OUTPUT_VOLTAGE);	
    lzb_18->set_clamp(13.0f);//set voltage clamp to 13V
    delay(1);// jp was 1

	// charge check 
	lzb_18->set_meas_mode(LZB_CAP_VOLTAGE);
    delay(1);// jp was 1
	Vlzb38mA = lzb_18->measure(); 
	if (Vlzb38mA < 48) {
		printf(" ***** LZB Cap is uncharged \n");
		abort();
	}
	// end charge check	
	
	lzb_18->set_meas_mode(LZB_OUTPUT_VOLTAGE);	
	delay(1);
	lzb_18->set_voltage(ours->VZap_V); 
	delay(ours->Zap_mS);				

	//38mA
	lzb_18->set_current(ours->IZap_mA_38); 
	delay(20);// was 10 jp
	Vlzb38mA = lzb_18->measure(); 

	lzb_18->set_meas_mode(LZB_OUTPUT_CURRENT);	
	delay(10);
	Ilzb38mA = lzb_18->measure(); 


	//42mA
	// switch to different Channel
	lzb_18->set_current(1e-3); 
	lzb_18->open_relay(LZB_MUX_OUT_4);
	lzb_18->close_relay(LZB_MUX_OUT_1);
	delay(1);

	lzb_18->set_meas_mode(LZB_OUTPUT_VOLTAGE);	
	lzb_18->set_current(ours->IZap_mA_42); 
	delay(10);
	Vlzb42mA = lzb_18->measure(); 
	lzb_18->set_meas_mode(LZB_OUTPUT_CURRENT);
	delay(10);
	Ilzb42mA = lzb_18->measure(); 

	//280mA
	// switch to different Channel
	lzb_18->set_current(1e-3); 
	lzb_18->open_relay(LZB_MUX_OUT_1);
	lzb_18->close_relay(LZB_MUX_OUT_4);
	delay(1);

	lzb_18->set_meas_mode(LZB_OUTPUT_VOLTAGE);
	lzb_18->set_current(ours->IZap_mA_280); 
	delay(10);
	Vlzb280mA = lzb_18->measure(); 
	lzb_18->set_meas_mode(LZB_OUTPUT_CURRENT);
	delay(10);
	Ilzb280mA = lzb_18->measure(); 

	//410mA
	// switch to different Channel
	lzb_18->set_current(1e-3); 
	lzb_18->open_relay(LZB_MUX_OUT_4);
	lzb_18->close_relay(LZB_MUX_OUT_1);
	delay(1);

	lzb_18->set_meas_mode(LZB_OUTPUT_VOLTAGE);
	lzb_18->set_current(ours->IZap_mA_410); 
	delay(10);
	Vlzb410mA = lzb_18->measure();

	lzb_18->set_meas_mode(LZB_OUTPUT_CURRENT);
	delay(10);
	Ilzb410mA = lzb_18->measure();

	lzb_18->set_current(10e-3); 
	lzb_18->set_voltage(0.0);
	delay(2);

	lzb_18->open_relay(LZB_CONN_GND);
	lzb_18->open_relay(LZB_CONN_OUT);
	lzb_18->open_relay(LZB_MUX_OUT_1);
	lzb_18->open_relay(LZB_MUX_OUT_4);
	lzb_18->open_relay(LZB_MUX_GND_6); 
	lzb_18->open_relay(LZB_CONN_CLAMP);
	delay(1); 

	lzb_18->init();
	delay(1); 

//***********Datalog***************************

 do_dlog(func, 0, Vlzb38mA, ours->fail_bin, NULL, POWER_UNIT);
 do_dlog(func, 1, Ilzb38mA, ours->fail_bin, NULL, POWER_MILLI);
 do_dlog(func, 2, Vlzb42mA, ours->fail_bin, NULL, POWER_UNIT);
 do_dlog(func, 3, Ilzb42mA, ours->fail_bin, NULL, POWER_MILLI);
 do_dlog(func, 4, Vlzb280mA, ours->fail_bin, NULL, POWER_UNIT);
 do_dlog(func, 5, Ilzb280mA, ours->fail_bin, NULL, POWER_MILLI);
 do_dlog(func, 6, Vlzb410mA, ours->fail_bin, NULL, POWER_UNIT);
 do_dlog(func, 7, Ilzb410mA, ours->fail_bin, NULL, POWER_MILLI);

 float TT = tim.GetElapsedTime();
 do_dlog(func, 8, TT/10e5, ours->fail_bin, NULL, POWER_MILLI);

}
