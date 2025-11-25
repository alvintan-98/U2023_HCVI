//==============================================================================
// CASE_C2_Neg.cpp (User function)
//
//	void CASE_C2_Neg_user_init(test_function& func)
//	void CASE_C2_Neg(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "CASE_C2_Neg.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void CASE_C2_Neg_user_init(test_function& func)
{
	CASE_C2_Neg_params *ours;
	ours = (CASE_C2_Neg_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void CASE_C2_Neg(test_function& func)
{
	// The two lines below must be the first two in the function.
	CASE_C2_Neg_params *ours;
	ours = (CASE_C2_Neg_params *)func.params;

	char file_name[128];
	char set_filename[128];
	char png_filename[128];
	char info_board[128];
	char info_line1[128];
	
	memset(file_name, 0, sizeof(file_name));
	memset(set_filename, 0, sizeof(set_filename));
	memset(png_filename, 0, sizeof(png_filename));
	memset(info_board, 0, sizeof(info_board));
	memset(info_line1, 0, sizeof(info_line1));
	
	sprintf(info_board, "%s", "QFVI"); 

	msDouble res(pin.qfvi_ch1_force_h);
	msBool msb_status(pin.qfvi_ch1_force_h);
	theScope.open_session();

	hw.QFVI->initialize(alias.QFVI_2);
	hw.CBITS->initialize(alias.CBITS_23);

	//////////config 2////////////////////////////////////////////////////////////////
	hw.relay->close(pin_group.group_config2);		// provides CBITS connections appropriate for config2
	UF.Timer.Delay(1e-3);

	hw.vi->configure(pin.qfvi_ch1_force_h, 240, 5); // 240 volt, 5 amper
	hw.vi->disable_alarm_checking();
	hw.vi->clear_alarm_status(pin.qfvi_ch1_force_h);
	hw.vi->connect(pin_group.group_qfvi_ch1);
	UF.Timer.Delay(5e-3);
	hw.vi->set_power_region(pin.qfvi_ch1_force_h, -60, 1);
	hw.vi->is_instrument_ready(pin.qfvi_ch1_force_h, 20e-3, msb_status);
	//hw.vi->set_power_region_automatic(pin.qfvi_ch1_force_h);
	hw.vi->set_bandwidth(pin.qfvi_ch1_force_h, 80e3);
	UF.Timer.Delay(10e-3);

	////////////////////////////////////////
	// Config 2 - C2_N1
	// Case 0.1 - FV Vrange Change, no delay
	////////////////////////////////////////
	sprintf(file_name, "Case_C2N1_FV_Vrange_Change_delay_0_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(5e-3);

	theScope.open_session();

	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 50e-3, -15, 0.25); // Irange 50mA
	hw.vi->gate_on(pin.qfvi_ch1_force_h);
	hw.vi->measure_voltage(pin.qfvi_ch1_force_h, res, 100e-6, 60.0); //MV Vrange 60V	
//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, -9.96, 10, -50e-3, -50e-3);	//Clamps Imin/Imax 50mA
	hw.vi->force_v(pin.qfvi_ch1_force_h, -10.04, 20, -50e-3, -50e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, -9.96, 10, -50e-3, -50e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, -10.04, 20, -50e-3, -50e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, -9.96, 10, -50e-3, -50e-3);
//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 10, -50e-3, -50e-3); // default
	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -25, 1);		 // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
		goto ERROR_RET;
	theScope.display_screen_text(1, "");	

	////////////////////////////////////////
	// Config 2- C2_N1
	// Case 0.2- FV Vrange Change, delay 500 uSec
	////////////////////////////////////////
	sprintf(file_name, "Case_C2N1_FV_Vrange_Change_delay_500_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);

//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, -9.96, 10, -50e-3, -50e-3);	//Clamps Imin/Imax 50mA
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, -10.04, 20, -50e-3, -50e-3);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, -9.96, 10, -50e-3, -50e-3);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, -10.04, 20, -50e-3, -50e-3);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, -9.96, 10, -50e-3, -50e-3);
//generating waveforms ////////////////////////////////////////////////////////////////////
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 10, -50e-3, -50e-3); // default
	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -25, 1);        // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");



	////////////////////////////////////////
	// Config 2 - C2_N1A
	// Case 0.1 - FV Vrange Change, no delay
	////////////////////////////////////////
	sprintf(file_name, "Case_C2N1A_FV_Vrange_Change_delay_0_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(5e-3);

	theScope.open_session();

	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);

	hw.vi->set_bandwidth(pin.qfvi_ch1_force_h, 5e3);
	UF.Timer.Delay(5e-3);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 50e-3, -15, 0.25); // Irange 50mA
	hw.vi->gate_on(pin.qfvi_ch1_force_h);
	hw.vi->measure_voltage(pin.qfvi_ch1_force_h, res, 100e-6, 20.0); //MV Vrange 60V	
//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, -9.96, 10, -50e-3, -50e-3);	//Clamps Imin/Imax 50mA
	hw.vi->force_v(pin.qfvi_ch1_force_h, -10.04, 20, -50e-3, -50e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, -9.96, 10, -50e-3, -50e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, -10.04, 20, -50e-3, -50e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, -9.96, 10, -50e-3, -50e-3);
//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 10, -50e-3, -50e-3); // default
	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -25, 1);		 // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
		goto ERROR_RET;
	theScope.display_screen_text(1, "");	

	////////////////////////////////////////
	// Config 2- C2_N1A
	// Case 0.2- FV Vrange Change, delay 500 uSec
	////////////////////////////////////////
	sprintf(file_name, "Case_C2N1A_FV_Vrange_Change_delay_500_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);

//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, -9.96, 10, -50e-3, -50e-3);	//Clamps Imin/Imax 50mA
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, -10.04, 20, -50e-3, -50e-3);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, -9.96, 10, -50e-3, -50e-3);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, -10.04, 20, -50e-3, -50e-3);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, -9.96, 10, -50e-3, -50e-3);
//generating waveforms ////////////////////////////////////////////////////////////////////
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 10, -50e-3, -50e-3); // default
	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -25, 1);        // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	




	////////////////////////////////////////
	// Config 2 - C2_N2
	// Case 1.1 - FV IRange Change, no delay
	////////////////////////////////////////
	sprintf(file_name, "Case_C2N2_FV_IRange_Change_delay_500_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(5e-3);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	hw.vi->set_bandwidth(pin.qfvi_ch1_force_h, 5.0e3); //Bandwidth 5kHz
	UF.Timer.Delay(5e-3);
	hw.vi->measure_voltage(pin.qfvi_ch1_force_h, res, 100e-6, 4.0); //MV Vrange 1V
//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, -0.4, 10.0, -500e-6, -500e-6);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, -0.4, 10.0, -5.0, -5.0);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, -0.4, 10.0, -500e-6, -500e-6);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, -0.4, 10.0, -5.0, -5.0);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, -0.4, 10.0, -500e-6, -500e-6);
//generating waveforms ////////////////////////////////////////////////////////////////////
	UF.Timer.Delay(500e-6);

	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 10.0, -500e-6, -500e-6); // default
	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -25, 1);        // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))

		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	

	////////////////////////////////////////
	// Config 2 - C2_N2
	// Case 1.2 - FV IRange Change, delay 500 uSec
	////////////////////////////////////////
	sprintf(file_name, "Case_C2N2_FV_IRange_Change_delay_5_mS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(5e-3);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);
//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, -0.4, 10.0, -500e-6, -500e-6);
	UF.Timer.Delay(5e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, -0.4, 10.0, -5.0, -5.0);
	UF.Timer.Delay(5e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, -0.4, 10.0, -500e-6, -500e-6);
	UF.Timer.Delay(5e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, -0.4, 10.0, -5.0, -5.0);
	UF.Timer.Delay(5e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, -0.4, 10.0, -500e-6, -500e-6);
//generating waveforms ////////////////////////////////////////////////////////////////////
	UF.Timer.Delay(5e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 10.0, -500e-6, -500e-6); // default
	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -25, 1);        // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	




	////////////////////////////////////////
	// Config 2 - C2_N3
	// Case 2.1 - FV_with_IClamp, no delay
	////////////////////////////////////////
	sprintf(file_name, "Case_C2N3_FV_with_IClamp_delay_0_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(5e-3);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);
	hw.vi->set_bandwidth(pin.qfvi_ch1_force_h, 80.0e3); //Bandwidth 80kHz
	hw.vi->measure_voltage(pin.qfvi_ch1_force_h, res, 100e-6, 40.0); //MV Vrange 25V

//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, -15.0, 40.0, -5.0e-3, -5.0e-3);	
	hw.vi->force_v(pin.qfvi_ch1_force_h, -30.0, 40.0, -5.0e-3, -5.0e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, -15.0, 40.0, -5.0e-3, -5.0e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, -30.0, 40.0, -5.0e-3, -5.0e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, -15.0, 40.0, -5.0e-3, -5.0e-3);
//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 40.0, -5.0e-3, 5.0e-3); // default
	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -25, 1);        // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	

	////////////////////////////////////////
	// Config 2 - C2_N3
	// Case 2.2 - FV_with_IClamp, delay 500 uSec
	////////////////////////////////////////
	sprintf(file_name, "Case_C2N3_FV_with_IClamp_delay_500_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(5e-3);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);

//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, -15.0, 40.0, -5.0e-3, -5.0e-3);
	UF.Timer.Delay(2e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, -30.0, 40.0, -5.0e-3, -5.0e-3);
	UF.Timer.Delay(2e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, -15.0, 40.0, -5.0e-3, -5.0e-3);
	UF.Timer.Delay(2e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, -30.0, 40.0, -5.0e-3, -5.0e-3);
	UF.Timer.Delay(2e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, -15.0, 40.0, -5.0e-3, -5.0e-3);
//generating waveforms ////////////////////////////////////////////////////////////////////
	UF.Timer.Delay(2e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 40.0, -5.0e-3, 5.0e-3); // default
	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -25, 1);        // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	



	////////////////////////////////////////
	// Config 2 - C2_N4
	// Case 3.1 - FV Rails Change, no delay
	////////////////////////////////////////
	sprintf(file_name, "Case_C2N4_FV_Rails_Change_delay_0_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(5e-3);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);

	hw.vi->measure_voltage(pin.qfvi_ch1_force_h, res, 100e-6, 20.0); //MV Vrange 5V
	hw.vi->force_v(pin.qfvi_ch1_force_h, -8.0, 10.0, -50.0e-3, -50.0e-3);
//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->set_power_region(pin.qfvi_ch1_force_h, -2, 0);
	hw.vi->is_instrument_ready(pin.qfvi_ch1_force_h, 20e-3, msb_status);
	hw.vi->set_power_region(pin.qfvi_ch1_force_h, -60, 0);
	hw.vi->is_instrument_ready(pin.qfvi_ch1_force_h, 20e-3, msb_status);
	hw.vi->set_power_region(pin.qfvi_ch1_force_h, -2, 0);
	hw.vi->is_instrument_ready(pin.qfvi_ch1_force_h, 20e-3, msb_status);
	hw.vi->set_power_region(pin.qfvi_ch1_force_h, -60, 0);
	hw.vi->is_instrument_ready(pin.qfvi_ch1_force_h, 20e-3, msb_status);
	hw.vi->set_power_region(pin.qfvi_ch1_force_h, -2, 0);
	hw.vi->is_instrument_ready(pin.qfvi_ch1_force_h, 20e-3, msb_status);
//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->set_power_region(pin.qfvi_ch1_force_h, -60, 1);
	hw.vi->is_instrument_ready(pin.qfvi_ch1_force_h, 20e-3, msb_status);
	UF.Timer.Delay(5e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 10.0, -50.0e-3, 50.0e-3); // default
	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -25, 1);        // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	

//	////////////////////////////////////////
//	// Config 2 - C2_N4
//	// Case 3.2 - FV Rails Change, delay 500 uSec
//	////////////////////////////////////////
//	sprintf(file_name, "Case_C2N4_FV_Rails_Change_delay_500_uS");
//	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
//	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
//	sprintf(info_line1, "%s -- %s", info_board, file_name);
//
//	UF.Timer.Delay(5e-3);
//	
//	if (!theScope.recall_setup(set_filename, 2000))
//	goto ERROR_RET;	
//	theScope.display_screen_text(1, info_line1);	
//	UF.Timer.Delay(5e-3);
//
//	hw.vi->force_v(pin.qfvi_ch1_force_h, -8.0, 10.0, -50.0e-3, -50.0e-3);
////generating waveforms ////////////////////////////////////////////////////////////////////
//	hw.vi->set_power_region(pin.qfvi_ch1_force_h, -2, 0);
//	UF.Timer.Delay(500e-6);
//	hw.vi->set_power_region(pin.qfvi_ch1_force_h, -60, 0);
//	UF.Timer.Delay(500e-6);
//	hw.vi->set_power_region(pin.qfvi_ch1_force_h, -2, 0);
//	UF.Timer.Delay(500e-6);
//	hw.vi->set_power_region(pin.qfvi_ch1_force_h, -60, 0);
//	UF.Timer.Delay(500e-6);
//	hw.vi->set_power_region(pin.qfvi_ch1_force_h, -2, 0);
////generating waveforms ////////////////////////////////////////////////////////////////////
//	UF.Timer.Delay(500e-6);
//	hw.vi->set_power_region(pin.qfvi_ch1_force_h, -60, 1);
//	UF.Timer.Delay(5e-3);
//	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 10.0, -50.0e-3, 50.0e-3); // default
//	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -25, 1);        // default
//
//	UF.Timer.Delay(200e-3);		
//	if (!theScope.write("ACQuire:STATE STOP"))
//		return ;
//	UF.Timer.Delay(200e-3);
//
//	if (!theScope.hardcopy(png_filename))
//	goto ERROR_RET;
//	theScope.display_screen_text(1, "");



	////////////////////////////////////////
	// Config 2 - C2_N5
	// Case 4.1 - FI Irange Change, no delay
	////////////////////////////////////////
	hw.vi->set_power_region(pin.qfvi_ch1_force_h, -120, 4);
	hw.vi->is_instrument_ready(pin.qfvi_ch1_force_h, 20e-3, msb_status);

	sprintf(file_name, "Case_C2N5_FI_Irange_Change_delay_0_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(5e-3);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);

	hw.vi->measure_voltage(pin.qfvi_ch1_force_h, res, 100e-6, 40.0); //MV Vrange 40V

//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_i(pin.qfvi_ch1_force_h, -4.95e-3, 5.0e-3, -40, 1); //VClamps + 1V - 30V
	hw.vi->force_i(pin.qfvi_ch1_force_h, -5.05e-3, 50.0e-3, -40, 1);
	hw.vi->force_i(pin.qfvi_ch1_force_h, -4.95e-3, 5.0e-3, -40, 1); 
	hw.vi->force_i(pin.qfvi_ch1_force_h, -5.05e-3, 50.0e-3, -40, 1);
	hw.vi->force_i(pin.qfvi_ch1_force_h, -4.95e-3, 5.0e-3, -40, 1); 
//generating waveforms ////////////////////////////////////////////////////////////////////

	//hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 2.5, -4.68e-6, 4.68e-6); // default
	hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-3, -40, 1);        // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	

	////////////////////////////////////////
	// Config 2 - C2_N5
	// Case 4.2 - FI Irange Change, delay 500 uSec
	////////////////////////////////////////
	sprintf(file_name, "Case_C2N5_FI_Irange_Change_delay_500_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(5e-3);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);

//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_i(pin.qfvi_ch1_force_h, -4.95e-3, 5.0e-3, -40, 1); //VClamps + 1V - 40V
	UF.Timer.Delay(500e-6);
	hw.vi->force_i(pin.qfvi_ch1_force_h, -5.05e-3, 50.0e-3, -40, 1);
	UF.Timer.Delay(500e-6);
	hw.vi->force_i(pin.qfvi_ch1_force_h, -4.95e-3, 5.0e-3, -40, 1); 
	UF.Timer.Delay(500e-6);
	hw.vi->force_i(pin.qfvi_ch1_force_h, -5.05e-3, 50.0e-3, -40, 1);
	UF.Timer.Delay(500e-6);
	hw.vi->force_i(pin.qfvi_ch1_force_h, -4.95e-3, 5.0e-3, -40, 1); 
//generating waveforms ////////////////////////////////////////////////////////////////////
	UF.Timer.Delay(500e-6);
	//hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 2.5, -4.68e-6, 4.68e-6); // default
	hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-3, -40, 1);        // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	

	////////////////////////////////////////
	// Config 2 - C2_N6
	// Case 5.1 - FI with Vclamp, no delay
	////////////////////////////////////////
	sprintf(file_name, "Case_C2N6_FI_with_Vclamp_delay_0_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	hw.vi->set_power_region(pin.qfvi_ch1_force_h, -60, 4);
	hw.vi->is_instrument_ready(pin.qfvi_ch1_force_h, 20e-3, msb_status);
	UF.Timer.Delay(5e-3);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);

//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_i(pin.qfvi_ch1_force_h, -2.0e-3, 5.0e-3, -12, 1); //VClamps +1V - 10V
	hw.vi->force_i(pin.qfvi_ch1_force_h, -5.0e-3, 5.0e-3, -12, 1);
	hw.vi->force_i(pin.qfvi_ch1_force_h, -2.0e-3, 5.0e-3, -12, 1); 
	hw.vi->force_i(pin.qfvi_ch1_force_h, -5.0e-3, 5.0e-3, -12, 1);
	hw.vi->force_i(pin.qfvi_ch1_force_h, -2.0e-3, 5.0e-3, -12, 1); 
//generating waveforms ////////////////////////////////////////////////////////////////////

	//hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 2.5, -4.68e-6, 4.68e-6); // default
	hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -12, 1);        // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	

	////////////////////////////////////////
	// Config 2 - C1_N6
	// Case 5.2 - FI with Vclamp, delay 500 uSec
	////////////////////////////////////////
	sprintf(file_name, "Case_C2N6_FI_with_Vclamp_delay_500_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(5e-3);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);


//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_i(pin.qfvi_ch1_force_h, -2.0e-3, 5.0e-3, -12, 1); //VClamps +1V - 10V
	UF.Timer.Delay(500e-6);
	hw.vi->force_i(pin.qfvi_ch1_force_h, -5.0e-3, 5.0e-3, -12, 1);
	UF.Timer.Delay(500e-6);
	hw.vi->force_i(pin.qfvi_ch1_force_h, -2.0e-3, 5.0e-3, -12, 1); 
	UF.Timer.Delay(500e-6);
	hw.vi->force_i(pin.qfvi_ch1_force_h, -5.0e-3, 5.0e-3, -12, 1);
	UF.Timer.Delay(500e-6);
	hw.vi->force_i(pin.qfvi_ch1_force_h, -2.0e-3, 5.0e-3, -12, 1); 
//generating waveforms ////////////////////////////////////////////////////////////////////
	UF.Timer.Delay(500e-6);
	//hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 2.5, -4.68e-6, 4.68e-6); // default
	hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-3, -12, 1);        // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	

	hw.QFVI->initialize(alias.QFVI_2);
	hw.CBITS->initialize(alias.CBITS_23);
/////////////end config 2///////////////////////////////////////////////////////////////
		return;

	/////////////////////////////////////////////////
ERROR_RET:

	ViChar err_buf[256];
	memset(err_buf, 0, 256);
	ViStatus status = theScope.get_last_error(err_buf, 255);
	hw.QFVI->initialize(alias.QFVI_2);
}
