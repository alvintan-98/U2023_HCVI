//==============================================================================
// All_codes.cpp (User function)
// 
//    void All_codes_user_init(test_function& func)
//    void All_codes(test_function& func)
//
//==============================================================================

// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "asl.h"
#include "All_codes.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void All_codes_user_init(test_function& func)
{
	All_codes_params *ours;
    ours = (All_codes_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void All_codes(test_function& func)
{
    // The two lines below must be the first two in the function.
    All_codes_params *ours;
    ours = (All_codes_params *)func.params;

	float tt_result=0;
	CMicroTimer stopWatch;
	DWORD msElapsed = 0;
	stopWatch.Start();

	short i;
	float ref_dac_code;
	float vmeas, vmeas1, scale_factor, lsb_value;
	float vcom_meas, vref_meas;
//	char str[20];
	float code_values[256],inl[256],dnl[256];
//	float temp;
	float zero, full;
	float zero_err = 0, fs_err = 0;
	float calc_lsb;
//	float prev_value;
	float max_tue = 0.0, min_tue = 0.0, tue_value = 0.0;
	float max_tue_code= 0, min_tue_code = 0, max_dnl_code = 0, min_dnl_code = 0;
	float dut_dnl = 0.0,dnl_max = 0.0, dnl_min = 0.0;

	FILE *fp1;

// open the file and set up headers
//	if((fp1=fopen("c:\\asl_nt\\users\\lists\\Adc0838\\Datalog\\inl_dnl.txt","w"))==NULL)
//	if((fp1=fopen("C:\\visualATE_63\\Users\\Lists\\ADC0838\\DataLog\\inl_dnl.txt","w"))==NULL)
if((fp1=fopen("C:\\visualATE\\Asl_71\\Users\\Lists\\ADC0838\\DataLog\\inl_dnl.txt","w"))==NULL)
	{
	 printf("Can't open plots.txt\n");
	 }
	fputs("TUE - DNL PLOT FOR ADC0838\n",fp1);
	fputs("CODE \t",fp1);      // tab delimiter (\t) required
	fputs("TUE (Lsb's)\t",fp1); // for plots
	fputs("DNL (Lsb's)\n",fp1); 



// system init
	system_init();
// set up ddd
//	ddd_7->ddd_set_clock_freq(500e3);
	ddd_7->ddd_set_clock_freq(500.0e3);		//work on aslx

	ddd_7->ddd_set_hi_level(ours->logic_high);
	ddd_7->ddd_set_lo_level(ours->logic_low);
	ddd_7->ddd_set_voltage_ref(2.0);

	ddd_7->ddd_set_no_delay();
	

// power up
	dvi_9->set_voltage(DVI_CHANNEL_0, ours->vcc);
	dvi_11->set_voltage(DVI_CHANNEL_0, ours->v_plus);
	dvi_11->set_voltage(DVI_CHANNEL_1, ours->vcc);  // supply parallel conv
	dvi_13->set_voltage(DVI_CHANNEL_0, ours->vref);
	delay(2);
// setup dcc logic in & outs
	dcc_12->close_switch(MODE_DUAL);
	dcc_12->close_switch(SW_REF_CON_A);
	dcc_12->close_switch(SW_REF_CON_B);
	dcc_12->open_switch(DRIVES_0_7_OFF); // turn off drives 0_7
	dcc_12->close_switch(CON_IN_DATA);  // connects D0-7 to mag comps
	dcc_12->set_ref_a(ours->logic_high);	  	// input voltage level
	dcc_12->set_ref_b(ours->logic_low);  		// input lo voltage level
	dcc_12->drive(0x0800);
	wait.delay_10_us(5);
// dcc servo setup
	dcc_12->open_switch(SERVO_REF_POS);
	dcc_12->select_servo_trig(CODE_LESS_LATCHED);
	dcc_12->set_servo_hi(ours->servo_gain);
	dcc_12->set_servo_lo(ours->servo_gain);
// set dcc meas adc
	dcc_12->select_adc_range(VOLT_10_RANGE);
	dcc_12->select_adc_mux(FILTER_OUT);
// cal servo ref via servo out
	dcc_12->set_servo_ref(0x8000);


	delay(5);
	vmeas = dcc_12->measure_average(ours->samples);
	dcc_12->set_servo_ref(0x0000);
	delay(5);
	vmeas1 = dcc_12->measure_average(ours->samples);
	dcc_12->close_relay(CON_SERVO);
	lsb_value = ours->vref / 256.0;
	scale_factor = (vmeas - vmeas1) / 32768.0;
// set dvi meas
	dvi_9->set_voltage(DVI_CHANNEL_1, ours->vref);
	dvi_9->set_current(DVI_CHANNEL_1, (float)1e-6);
	dvi_9->set_meas_mode(DVI_CHANNEL_1, DVI_MEASURE_VOLTAGE);
	dvi_9->open_relay(CONN_FORCE1);
	delay(2);
	mux_14->close_relay(MUX_7_3); 	//dvi9 sense
	mux_14->close_relay(MUX_BANK_7_8);
// find ref and com values with dvi(user connects com input to gnd)
	mux_14->close_relay(MUX_8_3); 	//vref
	delay(5);
	vref_meas = dvi_9->measure_average(ours->samples);
	mux_14->open_relay(MUX_8_3); 	//vref
	delay(2);
	mux_14->close_relay(MUX_8_4); 	//vcom
	delay(5);
	vcom_meas = dvi_9->measure_average(ours->samples);
	mux_14->open_relay(MUX_8_4); 	//vcom
	delay(2);
// calc lsb value
	calc_lsb = (vref_meas - vcom_meas) / 256.0;
	if(calc_lsb < 0.001)	calc_lsb = (float)0.001;  //prevent /by 0
// start test

		convert_sgl(0);

		ref_dac_code = ((0.5 * lsb_value) - vmeas1) / scale_factor;
		if(ref_dac_code < 0.0)	   ref_dac_code = 1;
		dcc_12->set_servo_ref((unsigned short)ref_dac_code);
		dcc_12->set_servo_code(1);
		dcc_12->open_switch(ZERO_SERVO);               // start servo
		delay(1);
	// find code transitions
		for(i = 0; i < 255; i++)
			{
			ref_dac_code = (((i + 0.5) * lsb_value) - vmeas1) / scale_factor;
			if(ref_dac_code < 0.0)	   ref_dac_code = 1;
			dcc_12->set_servo_ref((unsigned short)ref_dac_code);
			dcc_12->set_servo_code(i + 1);
			wait.delay_10_us(ours->code_delay);
			code_values[i] = dvi_9->measure_average(ours->samples);
			}
	// calculate TUE
		for(i = 0; i < 255; i++)
			{
			tue_value = (code_values[i] - (calc_lsb * (i + 0.5)) - vcom_meas) / calc_lsb;
			inl[i] = tue_value;
			
			if(tue_value > max_tue)
				{
				max_tue = tue_value;
				max_tue_code = (float)i;
				}
			else if(tue_value < min_tue)
				{
				min_tue = tue_value;
				min_tue_code = (float)i;
				}

			if(i>0)
				dnl[i] = inl[i]-inl[i-1];

			else
				dnl[i] = 0.0;

		if(dnl[i] > dnl_max)
				{
				dnl_max = dnl[i];
				max_dnl_code = (float)i;
				}
			else if(dnl[i] < dnl_min)
				{
				dnl_min = dnl[i];
				min_dnl_code = (float)i;
				}


				 fprintf(fp1,"%d\t",i);
				 fprintf(fp1,"%-3.5lf\t",inl[i]);
				 fprintf(fp1,"%-3.5lf\n",dnl[i]);

			}

			fclose(fp1);


	// cal fs and zero errors
		zero = (code_values[0]  - (calc_lsb * 0.5)  - vcom_meas) / calc_lsb;
		full =  (code_values[254] + (calc_lsb * 1.5) - vref_meas) / calc_lsb;
		if(fabs(zero) > zero_err) zero_err = zero;
		if(fabs(full) > fs_err) fs_err = full;
		dcc_12->close_switch(ZERO_SERVO);               // start servo
		
// power down
	dcc_12->set_servo_ref(0);
	ddd_7->ddd_disconnect_drivers();
	mux_14->open_relay(MUX_7_3); 	//dvi9 sense
	delay(2);
	power_down();
// datalog
	func.dlog->power = POWER_UNIT;
	func.dlog->set_test_no(1);
	func.dlog->test_val(max_tue);
	if(func.dlog->tests[0].passed_fail == FAILED_TEST)
		func.dlog->set_bin(ours->fail_bin);
	if(func.dlog->tests[0].display_results)     // check for datalog on
		func.dlog->display_results();
	func.dlog->set_test_no(2);
	func.dlog->test_val(max_tue_code);
	if(func.dlog->tests[1].passed_fail == FAILED_TEST)
		func.dlog->set_bin(ours->fail_bin);
	if(func.dlog->tests[1].display_results)     // check for datalog on
		func.dlog->display_results();
	func.dlog->set_test_no(3);
	func.dlog->test_val(min_tue);
	if(func.dlog->tests[2].passed_fail == FAILED_TEST)
		func.dlog->set_bin(ours->fail_bin);
	if(func.dlog->tests[2].display_results)     // check for datalog on
		func.dlog->display_results();
	func.dlog->set_test_no(4);
	func.dlog->test_val(min_tue_code);
	if(func.dlog->tests[3].passed_fail == FAILED_TEST)
		func.dlog->set_bin(ours->fail_bin);
	if(func.dlog->tests[3].display_results)     // check for datalog on
		func.dlog->display_results();

// WC dnl
	func.dlog->set_test_no(5);
	func.dlog->test_val(dnl_max);
	if(func.dlog->tests[4].passed_fail == FAILED_TEST)
		func.dlog->set_bin(ours->fail_bin);
	if(func.dlog->tests[4].display_results)     // check for datalog on
		func.dlog->display_results();
	func.dlog->set_test_no(6);
	func.dlog->test_val(max_dnl_code);
	if(func.dlog->tests[5].passed_fail == FAILED_TEST)
		func.dlog->set_bin(ours->fail_bin);
	if(func.dlog->tests[5].display_results)     // check for datalog on
		func.dlog->display_results();

	func.dlog->set_test_no(7);
	func.dlog->test_val(dnl_min);
	if(func.dlog->tests[6].passed_fail == FAILED_TEST)
		func.dlog->set_bin(ours->fail_bin);
	if(func.dlog->tests[6].display_results)     // check for datalog on
		func.dlog->display_results();
	func.dlog->set_test_no(8);
	func.dlog->test_val(min_dnl_code);
	if(func.dlog->tests[7].passed_fail == FAILED_TEST)
		func.dlog->set_bin(ours->fail_bin);
	if(func.dlog->tests[7].display_results)     // check for datalog on
		func.dlog->display_results();

// FS and Zero error
	func.dlog->set_test_no(9);
	func.dlog->test_val(zero_err);
	if(func.dlog->tests[8].passed_fail == FAILED_TEST)
		func.dlog->set_bin(ours->fail_bin);
	if(func.dlog->tests[8].display_results)     // check for datalog on
		func.dlog->display_results();
	func.dlog->set_test_no(10);
	func.dlog->test_val(fs_err);
	if(func.dlog->tests[9].passed_fail == FAILED_TEST)
		func.dlog->set_bin(ours->fail_bin);
	if(func.dlog->tests[9].display_results)     // check for datalog on
		func.dlog->display_results();

	msElapsed = stopWatch.GetElapsedTime();
	tt_result= msElapsed *1e-3;

	func.dlog->power = POWER_UNIT;
	func.dlog->set_test_no(11);
	func.dlog->test_val(tt_result);
	if(func.dlog->tests[10].passed_fail == FAILED_TEST)
		func.dlog->set_bin(ours->fail_bin);
	if(func.dlog->tests[10].display_results)     // check for datalog on
		func.dlog->display_results();

}
