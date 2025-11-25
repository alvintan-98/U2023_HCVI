//==============================================================================
// Parallel_ZAP.cpp (User function)
// 
//    void Parallel_ZAP_user_init(test_function& func)
//    void Parallel_ZAP(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Parallel_ZAP.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Parallel_ZAP_user_init(test_function& func)
{
	Parallel_ZAP_params *ours;
    ours = (Parallel_ZAP_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Parallel_ZAP(test_function& func)
{
    // The two lines below must be the first two in the function.
    Parallel_ZAP_params *ours;
    ours = (Parallel_ZAP_params *)func.params;


	CMicroTimer tim;
	tim.Start();

	lzb_18->init();
	lzb_18->set_meas_mode(LZB_OUTPUT_VOLTAGE);
	delay(3);
 
    float Vlzb38mA=0.0, Vlzb42mA=0.0, Vlzb280mA=0.0, Vlzb410mA=0.0;
    float Ilzb38mA=0.0, Ilzb42mA=0.0, Ilzb280mA=0.0, Ilzb410mA=0.0;

 //*************************************************************************

	lzb_18->close_relay(LZB_CONN_GND);
	lzb_18->close_relay(LZB_CONN_OUT);
	lzb_18->close_relay(LZB_MUX_OUT_1);
	lzb_18->close_relay(LZB_MUX_OUT_4); // second channel
	lzb_18->close_relay(LZB_MUX_GND_6);
	lzb_18->close_relay(LZB_CONN_CLAMP);// closes clamp relay ours->Vzap < clamp
    wait.delay_10_us(200);

	lzb_18->set_meas_mode(LZB_OUTPUT_VOLTAGE);	
    delay(1);
	lzb_18->set_clamp(13.0f);//set voltage clamp to 13V
	lzb_18->set_voltage(ours->VZap_V); 
	delay(ours->Zap_mS);				

	//38mA
	lzb_18->set_current(ours->IZap_mA_38); 
	delay(10);
	Vlzb38mA = lzb_18->measure(); 

	lzb_18->set_meas_mode(LZB_OUTPUT_CURRENT);	
	delay(10);
	Ilzb38mA = lzb_18->measure(); 

	//42mA
	lzb_18->set_meas_mode(LZB_OUTPUT_VOLTAGE);	
	lzb_18->set_current(ours->IZap_mA_42); 
	delay(10);
	Vlzb42mA = lzb_18->measure(); 

	lzb_18->set_meas_mode(LZB_OUTPUT_CURRENT);
	delay(10);
	Ilzb42mA = lzb_18->measure(); 

	//280mA
	lzb_18->set_meas_mode(LZB_OUTPUT_VOLTAGE);
	lzb_18->set_current(ours->IZap_mA_280); 
	delay(10);
	Vlzb280mA = lzb_18->measure(); 

	lzb_18->set_meas_mode(LZB_OUTPUT_CURRENT);
	delay(10);
	Ilzb280mA = lzb_18->measure(); 

	//410mA
	lzb_18->set_meas_mode(LZB_OUTPUT_VOLTAGE);
	lzb_18->set_current(ours->IZap_mA_410); 
	delay(15);
	Vlzb410mA = lzb_18->measure();

	lzb_18->set_meas_mode(LZB_OUTPUT_CURRENT);
	delay(10);
	Ilzb410mA = lzb_18->measure();


	lzb_18->set_voltage(0.0);
	lzb_18->set_current(10.0e-3f);
	delay(10);

	lzb_18->open_relay(LZB_CONN_GND);
	lzb_18->open_relay(LZB_CONN_OUT);
	lzb_18->open_relay(LZB_MUX_OUT_1);
	lzb_18->open_relay(LZB_MUX_OUT_4);
	lzb_18->open_relay(LZB_MUX_GND_6); 
	lzb_18->open_relay(LZB_CONN_CLAMP);
	delay(1); 

	lzb_18->init();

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

