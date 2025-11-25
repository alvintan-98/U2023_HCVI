//==============================================================================
// Vadc_Iadc.cpp (User function)
// 
//    void Vadc_Iadc_user_init(test_function& func)
//    void Vadc_Iadc(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Vadc_Iadc.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Vadc_Iadc_user_init(test_function& func)
{
	Vadc_Iadc_params *ours;
    ours = (Vadc_Iadc_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Vadc_Iadc(test_function& func)
{
    // The two lines below must be the first two in the function.
    Vadc_Iadc_params *ours;
    ours = (Vadc_Iadc_params *)func.params;

	CMicroTimer tim;
	tim.Start();

	lzb_18->init();
	lzb_18->set_meas_mode(LZB_OUTPUT_VOLTAGE);
	delay(3);
 
    unsigned short Vadc38mA=0.0, Vadc42mA=0.0, Vadc280mA=0.0, Vadc410mA=0.0;
    unsigned short Iadc38mA=0.0, Iadc42mA=0.0, Iadc280mA=0.0, Iadc410mA=0.0;

 //*************************************************************************

	lzb_18->close_relay(LZB_CONN_GND);
	lzb_18->close_relay(LZB_CONN_OUT);
	lzb_18->close_relay(LZB_MUX_OUT_1);

	lzb_18->close_relay(LZB_MUX_GND_6);
	lzb_18->close_relay(LZB_CONN_CLAMP);// closes clamp relay to mux
	lzb_18->set_meas_mode(LZB_OUTPUT_VOLTAGE);	
    wait.delay_10_us(300);
    lzb_18->set_clamp(13.0f);//set voltage clamp to 13V
    wait.delay_10_us(300);

	lzb_18->set_voltage(ours->VZap_V); 
	delay(ours->Zap_mS);				

	//38mA
	lzb_18->set_current(ours->IZap_mA_38); 
	delay(15);
	Vadc38mA = lzb_18->convert_read_adc();

	lzb_18->set_meas_mode(LZB_OUTPUT_CURRENT);	
	delay(10);
	Iadc38mA = lzb_18->convert_read_adc();

	//42mA
	lzb_18->set_meas_mode(LZB_OUTPUT_VOLTAGE);	
	lzb_18->set_current(ours->IZap_mA_42); 
	delay(15);
	Vadc42mA = lzb_18->convert_read_adc();

	lzb_18->set_meas_mode(LZB_OUTPUT_CURRENT);
	delay(10);
	Iadc42mA = lzb_18->convert_read_adc();

	//280mA
	lzb_18->set_meas_mode(LZB_OUTPUT_VOLTAGE);
	lzb_18->set_current(ours->IZap_mA_280); 
	delay(15);
	Vadc280mA = lzb_18->convert_read_adc();

	lzb_18->set_meas_mode(LZB_OUTPUT_CURRENT);
	delay(10);
	Iadc280mA = lzb_18->convert_read_adc();

	//410mA
	lzb_18->set_meas_mode(LZB_OUTPUT_VOLTAGE);
	lzb_18->set_current(ours->IZap_mA_410); 
	delay(15);
	Vadc410mA = lzb_18->convert_read_adc();

	lzb_18->set_meas_mode(LZB_OUTPUT_CURRENT);
	delay(10);
	Iadc410mA = lzb_18->convert_read_adc();


	lzb_18->set_voltage(0.0);
	lzb_18->set_current(1e-3);
	delay(10);

	lzb_18->open_relay(LZB_CONN_GND);
	lzb_18->open_relay(LZB_CONN_OUT);
	lzb_18->open_relay(LZB_MUX_OUT_1);
	lzb_18->open_relay(LZB_MUX_OUT_4);
	lzb_18->open_relay(LZB_MUX_GND_6); 
	lzb_18->open_relay(LZB_CONN_CLAMP);
	delay(5); 

	lzb_18->init();

//***********Datalog***************************

 do_dlog(func, 0, (float)Vadc38mA*50/65535, ours->fail_bin, NULL, POWER_UNIT);
 do_dlog(func, 1, (float)Iadc38mA*0.4/65535, ours->fail_bin, NULL, POWER_MILLI);
 do_dlog(func, 2, (float)Vadc42mA*50/65535, ours->fail_bin, NULL, POWER_UNIT);
 do_dlog(func, 3, (float)Iadc42mA*4/65535, ours->fail_bin, NULL, POWER_MILLI);
 do_dlog(func, 4, (float)Vadc280mA*50/65535, ours->fail_bin, NULL, POWER_UNIT);
 do_dlog(func, 5, (float)Iadc280mA*4/65535, ours->fail_bin, NULL, POWER_MILLI);
 do_dlog(func, 6, (float)Vadc410mA*50/65535, ours->fail_bin, NULL, POWER_UNIT);
 do_dlog(func, 7, (float)Iadc410mA*40/65535, ours->fail_bin, NULL, POWER_MILLI);

 float TT = tim.GetElapsedTime();
 do_dlog(func, 8, TT/10e5, ours->fail_bin, NULL, POWER_MILLI);

}