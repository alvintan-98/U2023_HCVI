//==============================================================================
// QFVI_DPA_test.cpp (User function)
//
//	void QFVI_DPA_test_user_init(test_function& func)
//	void QFVI_DPA_test(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "QFVI_DPA_test.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void QFVI_DPA_test_user_init(test_function& func)
{
	QFVI_DPA_test_params *ours;
	ours = (QFVI_DPA_test_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void QFVI_DPA_test(test_function& func)
{
	// The two lines below must be the first two in the function.
	QFVI_DPA_test_params *ours;
	ours = (QFVI_DPA_test_params *)func.params;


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

	//goto next_step;
	//next_step:

	//////////config 1////////////////////////////////////////////////////////////////
	hw.QFVI->initialize(alias.QFVI_2);	// independent CASE_C1
	hw.CBITS->initialize(alias.CBITS_23);
	hw.relay->close(pin_group.group_config1);		// provides CBITS connections appropriate for config1
	UF.Timer.Delay(5e-3);

	//hw.vi->configure(pin_group.group_qfvi_all, 60, 5); // independent CASE_C1
	hw.vi->disable_alarm_checking();
	hw.vi->clear_alarm_status();
	hw.vi->set_power_region(pin_group.group_qfvi_all, -25, 25);	// Balanced Rails min/max -25V 25V
	hw.vi->connect(pin_group.group_qfvi_all);
	UF.Timer.Delay(10e-3);

	////////////////////////////////////////
	// Config1 C1_P1
	// Case 0.1 - FV VRange Change, no delay
	////////////////////////////////////////
	sprintf(file_name, "Case_C1P1_FV_VRange_Change_delay_0_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	theScope.open_session();
	UF.Timer.Delay(5e-3);

	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);
	hw.vi->set_bandwidth(pin.qfvi_ch1_force_h, 80e3); //Bandwidth 80kHz
	hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 50e-3, -25, 25); // Irange 50mA
	hw.vi->gate_on(pin.qfvi_ch1_force_h);
///////////////////I_Clamp_test////////////////////////////////////
	//hw.vi->force_i(pin.qfvi_ch1_force_h, 5e-3, 5.0e-3, -25, 25);
	//UF.Timer.Delay(5e-3);
	//hw.vi->force_v(pin.qfvi_ch1_force_h, 5.0, 5.0, -15.0e-3, 1.0e-3);
/////////////////////////end////////////////////////////////////////
	hw.vi->measure_voltage(pin.qfvi_ch1_force_h, res, 100e-6, 5.0); //MV Vrange 5V
//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.49, 2.5, 50e-3, 50e-3);	//Clamps Imin/Imax 50mA
	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.51, 5.0, 50e-3, 50e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.49, 2.5, 50e-3, 50e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.51, 5.0, 50e-3, 50e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.49, 2.5, 50e-3, 50e-3);
//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 2.5, -50e-3, 50e-3); // default
	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -25, 25);		 // default
	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
		goto ERROR_RET;
	theScope.display_screen_text(1, "");	

	////////////////////////////////////////
	// Config1	C1_P1
	// Case 0.2- FV VRange Change, delay 500 uSec
	////////////////////////////////////////
	sprintf(file_name, "Case_C1P1_FV_VRange_Change_delay_500_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);

//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.49, 2.5, 50e-3, 50e-3);	//Clamps Imin/Imax 50mA
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.51, 5.0, 50e-3, 50e-3);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.49, 2.5, 50e-3, 50e-3);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.51, 5.0, 50e-3, 50e-3);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.49, 2.5, 50e-3, 50e-3);
//generating waveforms ////////////////////////////////////////////////////////////////////
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 2.5, 50e-3, 50e-3); // default
	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -25, 25);        // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	



	////////////////////////////////////////
	// Config1 C1_P1A
	// Case 0.1 - FV VRange Change, no delay
	////////////////////////////////////////
	sprintf(file_name, "Case_C1P1A_FV_VRange_Change_delay_0_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	theScope.open_session();
	UF.Timer.Delay(5e-3);

	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	
	hw.vi->set_bandwidth(pin.qfvi_ch1_force_h, 5e3); //Bandwidth 5kHz
	UF.Timer.Delay(5e-3);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 50e-3, -25, 25); // Irange 50mA
	hw.vi->gate_on(pin.qfvi_ch1_force_h);
///////////////////I_Clamp_test////////////////////////////////////
	//hw.vi->force_i(pin.qfvi_ch1_force_h, 5e-3, 5.0e-3, -25, 25);
	//UF.Timer.Delay(5e-3);
	//hw.vi->force_v(pin.qfvi_ch1_force_h, 5.0, 5.0, -15.0e-3, 1.0e-3);
/////////////////////////end////////////////////////////////////////
	hw.vi->measure_voltage(pin.qfvi_ch1_force_h, res, 100e-6, 5.0); //MV Vrange 5V
//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.49, 2.5, 50e-3, 50e-3);	//Clamps Imin/Imax 50mA
	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.51, 5.0, 50e-3, 50e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.49, 2.5, 50e-3, 50e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.51, 5.0, 50e-3, 50e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.49, 2.5, 50e-3, 50e-3);
//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 2.5, 50e-3, 50e-3); // default
	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -25, 25);		 // default
	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
		goto ERROR_RET;
	theScope.display_screen_text(1, "");	

	////////////////////////////////////////
	// Config1	C1_P1A
	// Case 0.2- FV VRange Change, delay 500 uSec
	////////////////////////////////////////
	sprintf(file_name, "Case_C1P1A_FV_VRange_Change_delay_500_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);

//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.49, 2.5, 50e-3, 50e-3);	//Clamps Imin/Imax 50mA
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.51, 5.0, 50e-3, 50e-3);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.49, 2.5, 50e-3, 50e-3);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.51, 5.0, 50e-3, 50e-3);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.49, 2.5, 50e-3, 50e-3);
//generating waveforms ////////////////////////////////////////////////////////////////////
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 2.5, -50e-3, 50e-3); // default
	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -25, 25);        // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");





	////////////////////////////////////////
	// Config 1 - C1_P2
	// Case 1.1 - FV IRange Change, no delay
	////////////////////////////////////////
	sprintf(file_name, "Case_C1P2_FV_IRange_Change_delay_500_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);
	
	UF.Timer.Delay(5e-3);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	

	hw.vi->set_bandwidth(pin.qfvi_ch1_force_h, 5.0e3); //Bandwidth 5kHz
	UF.Timer.Delay(5e-3);
	hw.vi->measure_voltage(pin.qfvi_ch1_force_h, res, 100e-6, 1.0); //MV Vrange 1V
//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0.1, 2.5, 500e-6, 500e-6);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0.1, 2.5, 5.0, 5.0);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0.1, 2.5, 500e-6, 500e-6);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0.1, 2.5, 5.0, 5.0);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0.1, 2.5, 500e-6, 500e-6);
//generating waveforms ////////////////////////////////////////////////////////////////////
	UF.Timer.Delay(500e-6);

	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 2.5, -4.68e-6, 4.68e-6); // default
	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -25, 25);        // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))

		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	

	////////////////////////////////////////
	// Config 1 - C1_P2
	// Case 1.2 - FV IRange Change, delay 500 uSec
	////////////////////////////////////////
	sprintf(file_name, "Case_C1P2_FV_IRange_Change_delay_5_mS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);
	
	UF.Timer.Delay(5e-3);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);


//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0.1, 2.5, 500e-6, 500e-6);
	UF.Timer.Delay(5e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0.1, 2.5, 5.0, 5.0);
	UF.Timer.Delay(5e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0.1, 2.5, 500e-6, 500e-6);
	UF.Timer.Delay(5e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0.1, 2.5, 5.0, 5.0);
	UF.Timer.Delay(5e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0.1, 2.5, 500e-6, 500e-6);
//generating waveforms ////////////////////////////////////////////////////////////////////
	UF.Timer.Delay(5e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 2.5, -4.68e-6, 4.68e-6); // default
	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -25, 25);        // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	




	////////////////////////////////////////
	// Config 1 - C1_P3
	// Case 2.1 - FV_with_IClamp, no delay
	////////////////////////////////////////
	sprintf(file_name, "Case_C1P3_FV_with_IClamp_delay_0_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(5e-3);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	

	hw.vi->set_bandwidth(pin.qfvi_ch1_force_h, 80.0e3); //Bandwidth 80kHz
	UF.Timer.Delay(5e-3);
	hw.vi->measure_voltage(pin.qfvi_ch1_force_h, res, 100e-6, 10.0); //MV Vrange 10V

//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, 4.5, 10.0, 5.0e-3, 5.0e-3);	
	hw.vi->force_v(pin.qfvi_ch1_force_h, 9.0, 10.0, 5.0e-3, 5.0e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 4.5, 10.0, 5.0e-3, 5.0e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 9.0, 10.0, 5.0e-3, 5.0e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 4.5, 10.0, 5.0e-3, 5.0e-3);
//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 2.5, -4.68e-6, 4.68e-6); // default
	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -25, 25);        // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	

	////////////////////////////////////////
	// Config 1 - C1_P3
	// Case 2.2 - FV_with_IClamp, delay 500 uSec
	////////////////////////////////////////
	sprintf(file_name, "Case_C1P3_FV_with_IClamp_delay_500_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(5e-3);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);


//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, 4.5, 10.0, 5.0e-3, 5.0e-3);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 9.0, 10.0, 5.0e-3, 5.0e-3);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 4.5, 10.0, 5.0e-3, 5.0e-3);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 9.0, 10.0, 5.0e-3, 5.0e-3);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 4.5, 10.0, 5.0e-3, 5.0e-3);
//generating waveforms ////////////////////////////////////////////////////////////////////
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 2.5, -4.68e-6, 4.68e-6); // default
	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -25, 25);        // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	




	////////////////////////////////////////
	// Config 1 - C1_P4
	// Case 3.1 - FV Rails Change, waiting_for_rails_ready
	////////////////////////////////////////
	sprintf(file_name, "Case_C1P4_FV_Rails_Change_waiting_for_rails_ready");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(5e-3);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);
	hw.vi->set_power_region(pin.qfvi_ch1_force_h, -1, 60);	//Positive
	hw.vi->is_instrument_ready(pin.qfvi_ch1_force_h, 20e-3, msb_status);
	hw.vi->set_bandwidth(pin.qfvi_ch1_force_h, 80.0e3); //Bandwidth 80kHz
	hw.vi->measure_voltage(pin.qfvi_ch1_force_h, res, 100e-6, 5.0); //MV Vrange 5V
	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.0, 2.5, 50.0e-3, 50.0e-3);
//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->set_power_region(pin.qfvi_ch1_force_h, 0, 2);
	hw.vi->is_instrument_ready(pin.qfvi_ch1_force_h, 20e-3, msb_status);
	hw.vi->set_power_region(pin.qfvi_ch1_force_h, 0, 60);
	hw.vi->is_instrument_ready(pin.qfvi_ch1_force_h, 20e-3, msb_status);
	hw.vi->set_power_region(pin.qfvi_ch1_force_h, 0, 2);
	hw.vi->is_instrument_ready(pin.qfvi_ch1_force_h, 20e-3, msb_status);
	hw.vi->set_power_region(pin.qfvi_ch1_force_h, 0, 60);
	hw.vi->is_instrument_ready(pin.qfvi_ch1_force_h, 20e-3, msb_status);
	hw.vi->set_power_region(pin.qfvi_ch1_force_h, 0, 2);
	hw.vi->is_instrument_ready(pin.qfvi_ch1_force_h, 20e-3, msb_status);
//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->set_power_region(pin.qfvi_ch1_force_h, -1, 60);
	hw.vi->is_instrument_ready(pin.qfvi_ch1_force_h, 20e-3, msb_status);
	UF.Timer.Delay(5e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 2.5, -4.68e-6, 4.68e-6); // default
	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -1, 25);        // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	

//	////////////////////////////////////////
//	// Config 1 - C1_P4
//	// Case 3.2 - FV Rails Change, with delay
//	////////////////////////////////////////
//	sprintf(file_name, "Case_C1P4_FV_Rails_Change_delay_500_uS");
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
//	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.0, 2.5, 50.0e-3, 50.0e-3);
////generating waveforms ////////////////////////////////////////////////////////////////////
//	hw.vi->set_power_region(pin.qfvi_ch1_force_h, 0, 2);
//	UF.Timer.Delay(500e-6);
//	hw.vi->set_power_region(pin.qfvi_ch1_force_h, 0, 60);
//	UF.Timer.Delay(500e-6);
//	hw.vi->set_power_region(pin.qfvi_ch1_force_h, 0, 2);
//	UF.Timer.Delay(500e-6);
//	hw.vi->set_power_region(pin.qfvi_ch1_force_h, 0, 60);
//	UF.Timer.Delay(500e-6);
//	hw.vi->set_power_region(pin.qfvi_ch1_force_h, 0, 2);
////generating waveforms ////////////////////////////////////////////////////////////////////
//	UF.Timer.Delay(500e-6);
//	hw.vi->set_power_region(pin.qfvi_ch1_force_h, -1, 60);
//	UF.Timer.Delay(5e-3);
//	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 2.5, -4.68e-6, 4.68e-6); // default
//	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -1, 25);        // default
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
	// Config 1 - C1_P5
	// Case 4.1 - FI Irange Change, no delay
	////////////////////////////////////////
	sprintf(file_name, "Case_C1P5_FI_Irange_Change_delay_0_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	
	UF.Timer.Delay(5e-3);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);
	hw.vi->set_power_region(pin.qfvi_ch1_force_h, -25, 25);	//Balanced
	hw.vi->is_instrument_ready(pin.qfvi_ch1_force_h, 20e-3, msb_status);
	hw.vi->set_bandwidth(pin.qfvi_ch1_force_h, 80.0e3); //Bandwidth 80kHz
	hw.vi->measure_voltage(pin.qfvi_ch1_force_h, res, 100e-6, 10.0); //MV Vrange 10V

//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_i(pin.qfvi_ch1_force_h, 4.95e-3, 5.0e-3, -10, 10); //VClamps -/+ 10V
	hw.vi->force_i(pin.qfvi_ch1_force_h, 5.05e-3, 50.0e-3, -10, 10);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 4.95e-3, 5.0e-3, -10, 10); 
	hw.vi->force_i(pin.qfvi_ch1_force_h, 5.05e-3, 50.0e-3, -10, 10);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 4.95e-3, 5.0e-3, -10, 10); 
//generating waveforms ////////////////////////////////////////////////////////////////////

	//hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 2.5, -4.68e-6, 4.68e-6); // default
	hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -25, 25);        // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	

	////////////////////////////////////////
	// Config 1 - C1_P5
	// Case 4.2 - FI Irange Change, delay 500 uSec
	////////////////////////////////////////
	sprintf(file_name, "Case_C1P5_FI_Irange_Change_delay_500_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(5e-3);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);


//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_i(pin.qfvi_ch1_force_h, 4.95e-3, 5.0e-3, -10, 10); //VClamps -/+ 10V
	UF.Timer.Delay(500e-6);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 5.05e-3, 50.0e-3, -10, 10);
	UF.Timer.Delay(500e-6);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 4.95e-3, 5.0e-3, -10, 10); 
	UF.Timer.Delay(500e-6);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 5.05e-3, 50.0e-3, -10, 10);
	UF.Timer.Delay(500e-6);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 4.95e-3, 5.0e-3, -10, 10); 
//generating waveforms ////////////////////////////////////////////////////////////////////
	UF.Timer.Delay(500e-6);
	//hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 2.5, -4.68e-6, 4.68e-6); // default
	hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -25, 25);        // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	



	////////////////////////////////////////
	// Config 1 - C1_P6
	// Case 5.1 - FI with Vclamp, no delay
	////////////////////////////////////////
	sprintf(file_name, "Case_C1P6_FI_with_Vclamp_delay_0_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(5e-3);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);

//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_i(pin.qfvi_ch1_force_h, 2.0e-3, 5.0e-3, -3, 3); //VClamps -/+ 3V
	hw.vi->force_i(pin.qfvi_ch1_force_h, 5.0e-3, 5.0e-3, -3, 3);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 2.0e-3, 5.0e-3, -3, 3); 
	hw.vi->force_i(pin.qfvi_ch1_force_h, 5.0e-3, 5.0e-3, -3, 3);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 2.0e-3, 5.0e-3, -3, 3); 
//generating waveforms ////////////////////////////////////////////////////////////////////

	//hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 2.5, -4.68e-6, 4.68e-6); // default
	hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -25, 25);        // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	

	////////////////////////////////////////
	// Config 1 - C1_P6
	// Case 5.2 - FI with Vclamp, delay 500 uSec
	////////////////////////////////////////
	sprintf(file_name, "Case_C1P6_FI_with_Vclamp_delay_500_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(5e-3);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);

//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_i(pin.qfvi_ch1_force_h, 2.0e-3, 5.0e-3, -3, 3); //VClamps -/+ 3V
	UF.Timer.Delay(500e-6);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 5.0e-3, 5.0e-3, -3, 3);
	UF.Timer.Delay(500e-6);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 2.0e-3, 5.0e-3, -3, 3); 
	UF.Timer.Delay(500e-6);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 5.0e-3, 5.0e-3, -3, 3);
	UF.Timer.Delay(500e-6);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 2.0e-3, 5.0e-3, -3, 3); 
//generating waveforms ////////////////////////////////////////////////////////////////////
	UF.Timer.Delay(500e-6);
	//hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 2.5, -4.68e-6, 4.68e-6); // default
	hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -25, 25);        // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	



	////////////////////////////////////////
	// Config 1 - C1_P7
	// Case 6.1 - Bandwidth Range Change, no delay
	////////////////////////////////////////
	sprintf(file_name, "Case_C1P7_Bandwidth_Range_Change_delay_0_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(1e-3);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.49, 2.5, 50e-3, 50e-3);	//Clamps Imin/Imax 50mA
	hw.vi->measure_voltage(pin.qfvi_ch1_force_h, res, 100e-6, 5.0); //MV Vrange 5V
//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->set_bandwidth(pin.qfvi_ch1_force_h, 5.0e3); //Bandwidth 5kHz
	hw.vi->set_bandwidth(pin.qfvi_ch1_force_h, 20.0e3); //Bandwidth 20kHz
	hw.vi->set_bandwidth(pin.qfvi_ch1_force_h, 40.0e3); //Bandwidth 40kHz
	hw.vi->set_bandwidth(pin.qfvi_ch1_force_h, 80.0e3); //Bandwidth 80kHz
	hw.vi->set_bandwidth(pin.qfvi_ch1_force_h, 160.0e3); //Bandwidth 160kHz
//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 2.5, -4.68e-6, 4.68e-6); // default
	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -25, 25);        // default
	hw.vi->set_bandwidth(pin.qfvi_ch1_force_h, 80.0e3); //Bandwidth 80kHz

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	

	////////////////////////////////////////
	// Config 1 - C1_P7
	// Case 6.2 - Bandwidth Range Change, delay 500 uSec
	////////////////////////////////////////
	sprintf(file_name, "Case_C1P7_Bandwidth_Range_Change_delay_500_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(1e-3);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);

	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.49, 2.5, 50e-3, 50e-3);	//Clamps Imin/Imax 50mA
	hw.vi->measure_voltage(pin.qfvi_ch1_force_h, res, 100e-6, 5.0); //MV Vrange 5V
//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->set_bandwidth(pin.qfvi_ch1_force_h, 5.0e3); //Bandwidth 5kHz
	UF.Timer.Delay(500e-6);
	hw.vi->set_bandwidth(pin.qfvi_ch1_force_h, 20.0e3); //Bandwidth 20kHz
	UF.Timer.Delay(500e-6);
	hw.vi->set_bandwidth(pin.qfvi_ch1_force_h, 40.0e3); //Bandwidth 40kHz
	UF.Timer.Delay(500e-6);
	hw.vi->set_bandwidth(pin.qfvi_ch1_force_h, 80.0e3); //Bandwidth 80kHz
	UF.Timer.Delay(500e-6);
	hw.vi->set_bandwidth(pin.qfvi_ch1_force_h, 160.0e3); //Bandwidth 160kHz
//generating waveforms ////////////////////////////////////////////////////////////////////
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 2.5, -4.68e-6, 4.68e-6); // default
	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -25, 25);        // default
	hw.vi->set_bandwidth(pin.qfvi_ch1_force_h, 80.0e3); //Bandwidth 80kHz

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	

//next_step:
	hw.QFVI->initialize(alias.QFVI_2);
	hw.CBITS->initialize(alias.CBITS_23);
	/////////////////////////////////////////////////




//////////config 2////////////////////////////////////////////////////////////////
	hw.relay->close(pin_group.group_config2);		// provides CBITS connections appropriate for config2
	UF.Timer.Delay(1e-3);

	hw.vi->configure(pin.qfvi_ch1_force_h, 240, 5); // 240 volt, 5 amper
	hw.vi->disable_alarm_checking();
	hw.vi->clear_alarm_status(pin.qfvi_ch1_force_h);
	hw.vi->connect(pin_group.group_qfvi_ch1);
	UF.Timer.Delay(5e-3);
	hw.vi->set_power_region(pin.qfvi_ch1_force_h, -1, 60);
	hw.vi->is_instrument_ready(pin.qfvi_ch1_force_h, 20e-3, msb_status);
	//hw.vi->set_power_region_automatic(pin.qfvi_ch1_force_h);
	hw.vi->set_bandwidth(pin.qfvi_ch1_force_h, 80e3);
	UF.Timer.Delay(10e-3);

	////////////////////////////////////////
	// Config 2 - C2_P1
	// Case 0.1 - FV Vrange Change, no delay
	////////////////////////////////////////
	sprintf(file_name, "Case_C2P1_FV_Vrange_Change_delay_0_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(5e-3);

	theScope.open_session();

	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 50e-3, -0.25, 15); // Irange 50mA
	hw.vi->gate_on(pin.qfvi_ch1_force_h);
	hw.vi->measure_voltage(pin.qfvi_ch1_force_h, res, 100e-6, 20.0); //MV Vrange 60V	
//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, 9.96, 10, 50e-3, 50e-3);	//Clamps Imin/Imax 50mA
	hw.vi->force_v(pin.qfvi_ch1_force_h, 10.04, 20, 50e-3, 50e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 9.96, 10, 50e-3, 50e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 10.04, 20, 50e-3, 50e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 9.96, 10, 50e-3, 50e-3);
//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 10, -50e-3, 50e-3); // default
	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -1, 25);		 // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
		goto ERROR_RET;
	theScope.display_screen_text(1, "");	

	////////////////////////////////////////
	// Config 2- C2_P1
	// Case 0.2- FV Vrange Change, delay 500 uSec
	////////////////////////////////////////
	sprintf(file_name, "Case_C2P1_FV_Vrange_Change_delay_500_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);
	
//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, 9.96, 10, 50e-3, 50e-3);	//Clamps Imin/Imax 50mA
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 10.04, 20, 50e-3, 50e-3);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 9.96, 10, 50e-3, 50e-3);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 10.04, 20, 50e-3, 50e-3);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 9.96, 10, 50e-3, 50e-3);
//generating waveforms ////////////////////////////////////////////////////////////////////	
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 10, -50e-3, 50e-3); // default
	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -1, 15);        // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	



	////////////////////////////////////////
	// Config 2 - C2_P1A
	// Case 0.1 - FV Vrange Change, no delay
	////////////////////////////////////////
	sprintf(file_name, "Case_C2P1A_FV_Vrange_Change_delay_0_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(5e-3);

	theScope.open_session();

	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	

	hw.vi->set_bandwidth(pin.qfvi_ch1_force_h, 5e3);	//Bandwidth 5kHz
	UF.Timer.Delay(5e-3);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 50e-3, -0.25, 15); // Irange 50mA
	hw.vi->gate_on(pin.qfvi_ch1_force_h);
	hw.vi->measure_voltage(pin.qfvi_ch1_force_h, res, 100e-6, 20.0); //MV Vrange 60V	
//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, 9.96, 10, 50e-3, 50e-3);	//Clamps Imin/Imax 50mA
	hw.vi->force_v(pin.qfvi_ch1_force_h, 10.04, 20, 50e-3, 50e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 9.96, 10, 50e-3, 50e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 10.04, 20, 50e-3, 50e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 9.96, 10, 50e-3, 50e-3);
//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 10, -50e-3, 50e-3); // default
	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -1, 25);		 // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
		goto ERROR_RET;
	theScope.display_screen_text(1, "");	

	////////////////////////////////////////
	// Config 2- C2_P1A
	// Case 0.2- FV Vrange Change, delay 500 uSec
	////////////////////////////////////////
	sprintf(file_name, "Case_C2P1A_FV_Vrange_Change_delay_500_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);
	
//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, 9.96, 10, 50e-3, 50e-3);	//Clamps Imin/Imax 50mA
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 10.04, 20, 50e-3, 50e-3);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 9.96, 10, 50e-3, 50e-3);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 10.04, 20, 50e-3, 50e-3);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 9.96, 10, 50e-3, 50e-3);
//generating waveforms ////////////////////////////////////////////////////////////////////	
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 10, -50e-3, 50e-3); // default
	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -1, 15);        // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");




	////////////////////////////////////////
	// Config 2 - C2_P2
	// Case 1.1 - FV IRange Change, no delay
	////////////////////////////////////////
	sprintf(file_name, "Case_C2P2_FV_IRange_Change_delay_500_uS");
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
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0.4, 10.0, 500e-6, 500e-6);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0.4, 10.0, 5.0, 5.0);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0.4, 10.0, 500e-6, 500e-6);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0.4, 10.0, 5.0, 5.0);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0.4, 10.0, 500e-6, 500e-6);
//generating waveforms ////////////////////////////////////////////////////////////////////
	UF.Timer.Delay(500e-6);

	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 10.0, -500e-6, 500e-6); // default
	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -1, 15);        // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))

		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	

	////////////////////////////////////////
	// Config 2 - C2_P2
	// Case 1.2 - FV IRange Change, delay 500 uSec
	////////////////////////////////////////
	sprintf(file_name, "Case_C2P2_FV_IRange_Change_delay_5_mS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(5e-3);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);
//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0.4, 10.0, 500e-6, 500e-6);
	UF.Timer.Delay(5e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0.4, 10.0, 5.0, 5.0);
	UF.Timer.Delay(5e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0.4, 10.0, 500e-6, 500e-6);
	UF.Timer.Delay(5e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0.4, 10.0, 5.0, 5.0);
	UF.Timer.Delay(5e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0.4, 10.0, 500e-6, 500e-6);
//generating waveforms ////////////////////////////////////////////////////////////////////
	UF.Timer.Delay(5e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 10.0, -500e-6, 500e-6); // default
	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -1, 15);        // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	




	////////////////////////////////////////
	// Config 2 - C2_P3
	// Case 2.1 - FV_with_IClamp, no delay
	////////////////////////////////////////
	sprintf(file_name, "Case_C2P3_FV_with_IClamp_delay_0_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(5e-3);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	

	hw.vi->set_bandwidth(pin.qfvi_ch1_force_h, 80.0e3); //Bandwidth 80kHz
	UF.Timer.Delay(5e-3);
	hw.vi->measure_voltage(pin.qfvi_ch1_force_h, res, 100e-6, 40.0); //MV Vrange 40V

//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, 15.0, 40.0, 5.0e-3, 5.0e-3);	
	hw.vi->force_v(pin.qfvi_ch1_force_h, 30.0, 40.0, 5.0e-3, 5.0e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 15.0, 40.0, 5.0e-3, 5.0e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 30.0, 40.0, 5.0e-3, 5.0e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 15.0, 40.0, 5.0e-3, 5.0e-3);
//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 40.0, -5.0e-3, 5.0e-3); // default
	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -1, 15);        // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	

	////////////////////////////////////////
	// Config 2 - C2_P3
	// Case 2.2 - FV_with_IClamp, delay 500 uSec
	////////////////////////////////////////
	sprintf(file_name, "Case_C2P3_FV_with_IClamp_delay_500_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(5e-3);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);

//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, 15.0, 40.0, 5.0e-3, 5.0e-3);
	UF.Timer.Delay(2e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 30.0, 40.0, 5.0e-3, 5.0e-3);
	UF.Timer.Delay(2e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 15.0, 40.0, 5.0e-3, 5.0e-3);
	UF.Timer.Delay(2e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 30.0, 40.0, 5.0e-3, 5.0e-3);
	UF.Timer.Delay(2e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 15.0, 40.0, 5.0e-3, 5.0e-3);
//generating waveforms ////////////////////////////////////////////////////////////////////
	UF.Timer.Delay(2e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 40.0, -5.0e-3, 5.0e-3); // default
	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -1, 15);        // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	



	////////////////////////////////////////
	// Config 2 - C2_P4
	// Case 3.1 - FV Rails Change, no delay
	////////////////////////////////////////
	sprintf(file_name, "Case_C2P4_FV_Rails_Change_waiting_for_rails_ready");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(5e-3);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);

	hw.vi->measure_voltage(pin.qfvi_ch1_force_h, res, 100e-6, 20.0); //MV Vrange 5V
	hw.vi->force_v(pin.qfvi_ch1_force_h, 8.0, 10.0, 50.0e-3, 50.0e-3);
//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->set_power_region(pin.qfvi_ch1_force_h, 0, 2);
	hw.vi->is_instrument_ready(pin.qfvi_ch1_force_h, 20e-3, msb_status);
	hw.vi->set_power_region(pin.qfvi_ch1_force_h, 0, 60);
	hw.vi->is_instrument_ready(pin.qfvi_ch1_force_h, 20e-3, msb_status);
	hw.vi->set_power_region(pin.qfvi_ch1_force_h, 0, 2);
	hw.vi->is_instrument_ready(pin.qfvi_ch1_force_h, 20e-3, msb_status);
	hw.vi->set_power_region(pin.qfvi_ch1_force_h, 0, 60);
	hw.vi->is_instrument_ready(pin.qfvi_ch1_force_h, 20e-3, msb_status);
	hw.vi->set_power_region(pin.qfvi_ch1_force_h, 0, 2);
	hw.vi->is_instrument_ready(pin.qfvi_ch1_force_h, 20e-3, msb_status);
//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->set_power_region(pin.qfvi_ch1_force_h, -1, 60);
	hw.vi->is_instrument_ready(pin.qfvi_ch1_force_h, 20e-3, msb_status);
	UF.Timer.Delay(5e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 10.0, -50.0e-3, 50.0e-3); // default
	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -1, 15);        // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	

//	////////////////////////////////////////
//	// Config 2 - C2_P4
//	// Case 3.2 - FV Rails Change, delay 500 uSec
//	////////////////////////////////////////
//	sprintf(file_name, "Case_C2P4_FV_Rails_Change_delay_500_uS");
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
//	hw.vi->force_v(pin.qfvi_ch1_force_h, 8.0, 10.0, 50.0e-3, 50.0e-3);
////generating waveforms ////////////////////////////////////////////////////////////////////
//	hw.vi->set_power_region(pin.qfvi_ch1_force_h, 0, 2);
//	UF.Timer.Delay(500e-6);
//	hw.vi->set_power_region(pin.qfvi_ch1_force_h, 0, 60);
//	UF.Timer.Delay(500e-6);
//	hw.vi->set_power_region(pin.qfvi_ch1_force_h, 0, 2);
//	UF.Timer.Delay(500e-6);
//	hw.vi->set_power_region(pin.qfvi_ch1_force_h, 0, 60);
//	UF.Timer.Delay(500e-6);
//	hw.vi->set_power_region(pin.qfvi_ch1_force_h, 0, 2);
////generating waveforms ////////////////////////////////////////////////////////////////////
//	UF.Timer.Delay(500e-6);
//	hw.vi->set_power_region(pin.qfvi_ch1_force_h, -1, 60);
//	UF.Timer.Delay(5e-3);
//	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 10.0, -50.0e-3, 50.0e-3); // default
//	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -1, 25);        // default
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
	// Config 2 - C2_P5
	// Case 4.1 - FI Irange Change, no delay
	////////////////////////////////////////
	hw.vi->set_power_region(pin.qfvi_ch1_force_h, -4, 120);
	hw.vi->is_instrument_ready(pin.qfvi_ch1_force_h, 20e-3, msb_status);

	sprintf(file_name, "Case_C2P5_FI_Irange_Change_delay_0_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(5e-3);

	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;
	theScope.display_screen_text(1, info_line1);
	UF.Timer.Delay(5e-3);

	hw.vi->measure_voltage(pin.qfvi_ch1_force_h, res, 100e-6, 40.0);

//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_i(pin.qfvi_ch1_force_h, 4.95e-3, 5.0e-3, -1, 40); //VClamps - 1V + 40V
	hw.vi->force_i(pin.qfvi_ch1_force_h, 5.05e-3, 50.0e-3, -1, 40);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 4.95e-3, 5.0e-3, -1, 40); 
	hw.vi->force_i(pin.qfvi_ch1_force_h, 5.05e-3, 50.0e-3, -1, 40);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 4.95e-3, 5.0e-3, -1, 40);
//generating waveforms ////////////////////////////////////////////////////////////////////

	//hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 2.5, -4.68e-6, 4.68e-6); // default
	hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-3, -1, 40);        // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	

	////////////////////////////////////////
	// Config 2 - C2_P5
	// Case 4.2 - FI Irange Change, delay 500 uSec
	////////////////////////////////////////
	sprintf(file_name, "Case_C2P5_FI_Irange_Change_delay_500_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(5e-3);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);

//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_i(pin.qfvi_ch1_force_h, 4.95e-3, 5.0e-3, -1, 40); //VClamps - 1V + 40V
	UF.Timer.Delay(500e-6);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 5.05e-3, 50.0e-3, -1, 40);
	UF.Timer.Delay(500e-6);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 4.95e-3, 5.0e-3, -1, 40); 
	UF.Timer.Delay(500e-6);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 5.05e-3, 50.0e-3, -1, 40);
	UF.Timer.Delay(500e-6);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 4.95e-3, 5.0e-3, -1, 40); 
//generating waveforms ////////////////////////////////////////////////////////////////////
	UF.Timer.Delay(500e-6);
	//hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 2.5, -4.68e-6, 4.68e-6); // default
	hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -1, 40);        // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	



	////////////////////////////////////////
	// Config 2 - C2_P6
	// Case 5.1 - FI with Vclamp, no delay
	////////////////////////////////////////
	sprintf(file_name, "Case_C2P6_FI_with_Vclamp_delay_0_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	hw.vi->set_power_region(pin.qfvi_ch1_force_h, -4, 60);
	hw.vi->is_instrument_ready(pin.qfvi_ch1_force_h, 20e-3, msb_status);
	UF.Timer.Delay(5e-3);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;
	theScope.display_screen_text(1, info_line1);
	UF.Timer.Delay(5e-3);

//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_i(pin.qfvi_ch1_force_h, 2.0e-3, 5.0e-3, -1, 12); //VClamps -1V + 12V
	hw.vi->force_i(pin.qfvi_ch1_force_h, 5.0e-3, 5.0e-3, -1, 12);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 2.0e-3, 5.0e-3, -1, 12);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 5.0e-3, 5.0e-3, -1, 12);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 2.0e-3, 5.0e-3, -1, 12);
//generating waveforms ////////////////////////////////////////////////////////////////////

	//hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 2.5, -4.68e-6, 4.68e-6); // default
	hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -1, 12);        // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	

	////////////////////////////////////////
	// Config 2 - C2_P6
	// Case 5.2 - FI with Vclamp, delay 500 uSec
	////////////////////////////////////////
	sprintf(file_name, "Case_C2P6_FI_with_Vclamp_delay_500_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(5e-3);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);

//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_i(pin.qfvi_ch1_force_h, 2.0e-3, 5.0e-3, -1, 12); //VClamps -1V + 10V
	UF.Timer.Delay(500e-6);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 5.0e-3, 5.0e-3, -1, 12);
	UF.Timer.Delay(500e-6);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 2.0e-3, 5.0e-3, -1, 12); 
	UF.Timer.Delay(500e-6);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 5.0e-3, 5.0e-3, -1, 12);
	UF.Timer.Delay(500e-6);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 2.0e-3, 5.0e-3, -1, 12); 
//generating waveforms ////////////////////////////////////////////////////////////////////
	UF.Timer.Delay(500e-6);
	//hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 2.5, -4.68e-6, 4.68e-6); // default
	hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -1, 12);           // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	

//next_step:
	hw.QFVI->initialize(alias.QFVI_2);
	hw.CBITS->initialize(alias.CBITS_23);
/////////////end config 2///////////////////////////////////////////////////////////////



//////////config 3////////////////////////////////////////////////////////////////
	hw.relay->close(pin_group.group_config3);		// provides CBITS connections appropriate for config3
	UF.Timer.Delay(1e-3);

	hw.vi->configure(pin.qfvi_ch1_force_h, 60, 20); // 60 volt, 20 amper
	hw.vi->disable_alarm_checking();
	hw.vi->clear_alarm_status(pin.qfvi_ch1_force_h);
	hw.vi->connect(pin_group.group_qfvi_ch1);
	UF.Timer.Delay(5e-3);
	hw.vi->set_power_region(pin.qfvi_ch1_force_h, -1, 60);
	hw.vi->is_instrument_ready(pin.qfvi_ch1_force_h, 20e-3, msb_status);
	UF.Timer.Delay(10e-3);
	hw.vi->set_bandwidth(pin.qfvi_ch1_force_h, 80e3);

	////////////////////////////////////////
	// Config 3 - C3_P1
	// Case 0.1 - FV Vrange Change, no delay
	////////////////////////////////////////
	sprintf(file_name, "Case_C3P1_FV_Vrange_Change_delay_0_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(5e-3);

	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);

	hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 50e-3, -1, 60); // Irange 50mA
	hw.vi->gate_on(pin.qfvi_ch1_force_h);
	hw.vi->measure_voltage(pin.qfvi_ch1_force_h, res, 100e-6, 5.0); //MV Vrange 5V	
//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.49, 2.5, 50e-3, 50e-3);	//Clamps Imin/Imax 50mA
	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.51, 5, 50e-3, 50e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.49, 2.5, 50e-3, 50e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.51, 5, 50e-3, 50e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.49, 2.5, 50e-3, 50e-3);
//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 2.5, -50e-3, 50e-3); // default
	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -1, 25);		 // default
	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
		goto ERROR_RET;
	theScope.display_screen_text(1, "");	

	////////////////////////////////////////
	// Config 3 - C3_P1
	// Case 0.2 - FV Vrange Change, delay 500 uSec
	////////////////////////////////////////
	sprintf(file_name, "Case_C3P1_FV_Vrange_Change_delay_500_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(1e-3);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);

//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.49, 2.5, 50e-3, 50e-3);	//Clamps Imin/Imax 50mA
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.51, 5, 50e-3, 50e-3);
	UF.Timer.Delay(500e-6);	
	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.49, 2.5, 50e-3, 50e-3);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.51, 5, 50e-3, 50e-3);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.49, 2.5, 50e-3, 50e-3);
//generating waveforms ////////////////////////////////////////////////////////////////////
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 2.5, -4.68e-6, 4.68e-6); // default
	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -1, 25);		 // default
	UF.Timer.Delay(200e-3);		

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");



	////////////////////////////////////////
	// Config 3 - C3_P1A
	// Case 0.1 - FV Vrange Change, no delay
	////////////////////////////////////////
	sprintf(file_name, "Case_C3P1A_FV_Vrange_Change_delay_0_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(5e-3);

	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);

	hw.vi->set_bandwidth(pin.qfvi_ch1_force_h, 5e3);
	UF.Timer.Delay(5e-3);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 50e-3, -1, 60); // Irange 50mA
	hw.vi->gate_on(pin.qfvi_ch1_force_h);
	hw.vi->measure_voltage(pin.qfvi_ch1_force_h, res, 100e-6, 5.0); //MV Vrange 5V	
//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.49, 2.5, 50e-3, 50e-3);	//Clamps Imin/Imax 50mA
	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.51, 5, 50e-3, 50e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.49, 2.5, 50e-3, 50e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.51, 5, 50e-3, 50e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.49, 2.5, 50e-3, 50e-3);
//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 2.5, -4.68e-6, 4.68e-6); // default
	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -1, 25);		 // default
	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
		goto ERROR_RET;
	theScope.display_screen_text(1, "");	

	////////////////////////////////////////
	// Config 3 - C3_P1A
	// Case 0.2 - FV Vrange Change, delay 500 uSec
	////////////////////////////////////////
	sprintf(file_name, "Case_C3P1A_FV_Vrange_Change_delay_500_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(1e-3);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);

//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.49, 2.5, 50e-3, 50e-3);	//Clamps Imin/Imax 50mA
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.51, 5, 50e-3, 50e-3);
	UF.Timer.Delay(500e-6);	
	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.49, 2.5, 50e-3, 50e-3);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.51, 5, 50e-3, 50e-3);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.49, 2.5, 50e-3, 50e-3);
//generating waveforms ////////////////////////////////////////////////////////////////////
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 2.5, -4.68e-6, 4.68e-6); // default
	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -1, 25);		 // default
	UF.Timer.Delay(200e-3);		

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	




	////////////////////////////////////////
	// Config 3 - C3_P2
	// Case 1.1 - FV IRange Change, no delay
	////////////////////////////////////////
	sprintf(file_name, "Case_C3P2_FV_IRange_Change_delay_500_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(5e-3);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	

	hw.vi->set_bandwidth(pin.qfvi_ch1_force_h, 5.0e3); //Bandwidth 5kHz
	UF.Timer.Delay(5e-3);
	hw.vi->measure_voltage(pin.qfvi_ch1_force_h, res, 100e-6, 1.0); //MV Vrange 1V
//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0.1, 2.5, 500e-6, 500e-6);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0.1, 2.5, 20.0, 20.0);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0.1, 2.5, 500e-6, 500e-6);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0.1, 2.5, 20.0, 20.0);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0.1, 2.5, 500e-6, 500e-6);
//generating waveforms ////////////////////////////////////////////////////////////////////
	UF.Timer.Delay(500e-6);

	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 2.5, -500e-6, 500e-6); // default
	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -1, 25);        // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))

		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	



	////////////////////////////////////////
	// Config 3 - C3_P2
	// Case 1.2 - FV IRange Change, delay 500 uSec
	////////////////////////////////////////
	sprintf(file_name, "Case_C3P2_FV_IRange_Change_delay_5_mS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(5e-3);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);

	hw.vi->force_v(pin.qfvi_ch1_force_h, 0.1, 2.5, 500e-6, 500e-6);
	UF.Timer.Delay(5e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0.1, 2.5, 20.0, 20.0);
	UF.Timer.Delay(5e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0.1, 2.5, 500e-6, 500e-6);
	UF.Timer.Delay(5e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0.1, 2.5, 20.0, 20.0);
	UF.Timer.Delay(5e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0.1, 2.5, 500e-6, 500e-6);
//generating waveforms ////////////////////////////////////////////////////////////////////
	UF.Timer.Delay(5e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 2.5, -4.68e-6, 4.68e-6); // default
	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -1, 25);        // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	



	////////////////////////////////////////
	// Config 3 - C3_P3
	// Case 2.1 - FV_with_IClamp, no delay
	////////////////////////////////////////
	sprintf(file_name, "Case_C3P3_FV_with_IClamp_delay_0_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(5e-3);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	

	hw.vi->set_bandwidth(pin.qfvi_ch1_force_h, 80.0e3); //Bandwidth 80kHz
	UF.Timer.Delay(5e-3);
	hw.vi->measure_voltage(pin.qfvi_ch1_force_h, res, 100e-6, 25.0); //MV Vrange 25V

//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, 15, 25.0, 50.0e-3, 50.0e-3);	
	hw.vi->force_v(pin.qfvi_ch1_force_h, 24, 25.0, 50.0e-3, 50.0e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 15, 25.0, 50.0e-3, 50.0e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 24, 25.0, 50.0e-3, 50.0e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 15, 25.0, 50.0e-3, 50.0e-3);
//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 25.0, -50.0e-3, 50.0e-3); // default
	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -1, 25);        // default
	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	

	////////////////////////////////////////
	// Config 3 - C3_P3
	// Case 2.2 - FV_with_IClamp, delay 500 uSec
	////////////////////////////////////////

	sprintf(file_name, "Case_C3P3_FV_with_IClamp_delay_500_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(5e-3);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);

//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, 15, 25, 50.0e-3, 50.0e-3);
	UF.Timer.Delay(2e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 24, 25, 50.0e-3, 50.0e-3);
	UF.Timer.Delay(2e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 15, 25, 50.0e-3, 50.0e-3);
	UF.Timer.Delay(2e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 24, 25, 50.0e-3, 50.0e-3);
	UF.Timer.Delay(2e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 15, 25, 50.0e-3, 50.0e-3);
//generating waveforms ////////////////////////////////////////////////////////////////////
	UF.Timer.Delay(2e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 25, -50.0e-3, 50.0e-3); // default
	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -1, 25);        // default
	UF.Timer.Delay(200e-3);	

	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	



	////////////////////////////////////////
	// Config 3 - C3_P4
	// Case 3.1 - FV Rails Change, no delay
	////////////////////////////////////////
	sprintf(file_name, "Case_C3P4_FV_Rails_Change_waiting_for_rails_ready");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(5e-3);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);
	hw.vi->set_power_region(pin.qfvi_ch1_force_h, -1, 60);
	hw.vi->is_instrument_ready(pin.qfvi_ch1_force_h, 20e-3, msb_status);
	hw.vi->measure_voltage(pin.qfvi_ch1_force_h, res, 100e-6, 5.0); //MV Vrange 5V
	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.0, 2.5, 50.0e-3, 50.0e-3);
//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->set_power_region(pin.qfvi_ch1_force_h, 0, 2);
	hw.vi->is_instrument_ready(pin.qfvi_ch1_force_h, 20e-3, msb_status);
	hw.vi->set_power_region(pin.qfvi_ch1_force_h, 0, 60);
	hw.vi->is_instrument_ready(pin.qfvi_ch1_force_h, 20e-3, msb_status);
	hw.vi->set_power_region(pin.qfvi_ch1_force_h, 0, 2);
	hw.vi->is_instrument_ready(pin.qfvi_ch1_force_h, 20e-3, msb_status);
	hw.vi->set_power_region(pin.qfvi_ch1_force_h, 0, 60);
	hw.vi->is_instrument_ready(pin.qfvi_ch1_force_h, 20e-3, msb_status);
	hw.vi->set_power_region(pin.qfvi_ch1_force_h, 0, 2);
	hw.vi->is_instrument_ready(pin.qfvi_ch1_force_h, 20e-3, msb_status);
//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->set_power_region(pin.qfvi_ch1_force_h, -1, 60);
	hw.vi->is_instrument_ready(pin.qfvi_ch1_force_h, 20e-3, msb_status);
	UF.Timer.Delay(5e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 2.5, -4.68e-6, 4.68e-6); // default
	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -1, 25);        // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	

//	////////////////////////////////////////
//	// Config 3 - C3_P4
//	// Case 3.2 - FV Rails Change, delay 500 uSec
//	////////////////////////////////////////
//	sprintf(file_name, "Case_C3P4_FV_Rails_Change_delay_500_uS");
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
//	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.0, 2.5, 50.0e-3, 50.0e-3);
////generating waveforms ////////////////////////////////////////////////////////////////////
//	hw.vi->set_power_region(pin.qfvi_ch1_force_h, 0, 2);
//	UF.Timer.Delay(500e-6);
//	hw.vi->set_power_region(pin.qfvi_ch1_force_h, 0, 60);
//	UF.Timer.Delay(500e-6);
//	hw.vi->set_power_region(pin.qfvi_ch1_force_h, 0, 2);
//	UF.Timer.Delay(500e-6);
//	hw.vi->set_power_region(pin.qfvi_ch1_force_h, 0, 60);
//	UF.Timer.Delay(500e-6);
//	hw.vi->set_power_region(pin.qfvi_ch1_force_h, 0, 2);
////generating waveforms ////////////////////////////////////////////////////////////////////
//	UF.Timer.Delay(500e-6);
//	hw.vi->set_power_region(pin.qfvi_ch1_force_h, -1, 60);
//	UF.Timer.Delay(5e-3);
//	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 2.5, -4.68e-6, 4.68e-6); // default
//	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -1, 25);        // default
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
	// Config 3 - C3_P5
	// Case 4.1 - FI Irange Change, no delay
	////////////////////////////////////////
	sprintf(file_name, "Case_C3P5_FI_Irange_Change_delay_0_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(5e-3);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);
	hw.vi->set_power_region(pin.qfvi_ch1_force_h, -1, 60);	//Positive
	hw.vi->is_instrument_ready(pin.qfvi_ch1_force_h, 20e-3, msb_status);
	hw.vi->set_bandwidth(pin.qfvi_ch1_force_h, 80.0e3); //Bandwidth 80kHz
	UF.Timer.Delay(5e-3);
	hw.vi->measure_voltage(pin.qfvi_ch1_force_h, res, 100e-6, 25.0); //MV Vrange 25V

//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_i(pin.qfvi_ch1_force_h, 19.8e-3, 20.0e-3, -1, 30); //VClamps -1V + 30V
	hw.vi->force_i(pin.qfvi_ch1_force_h, 20.2e-3, 200.0e-3, -1, 30);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 19.8e-3, 20.0e-3, -1, 30); 
	hw.vi->force_i(pin.qfvi_ch1_force_h, 20.2e-3, 200.0e-3, -1, 30);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 19.8e-3, 20.0e-3, -1, 30); 
//generating waveforms ////////////////////////////////////////////////////////////////////

	//hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 2.5, -4.68e-6, 4.68e-6); // default
	hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 20.0e-6, -1, 30);        // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	

	////////////////////////////////////////
	// Config 3 - C3_P5
	// Case 4.2 - FI Irange Change, delay 500 uSec
	////////////////////////////////////////
	sprintf(file_name, "Case_C3P5_FI_Irange_Change_delay_500_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(5e-3);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);

//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_i(pin.qfvi_ch1_force_h, 19.8e-3, 20.0e-3, -1, 30); //VClamps -1V + 30V
	UF.Timer.Delay(500e-6);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 20.2e-3, 200.0e-3, -1, 30);
	UF.Timer.Delay(500e-6);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 19.8e-3, 20.0e-3, -1, 30);
	UF.Timer.Delay(500e-6);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 20.2e-3, 200.0e-3, -1, 30);
	UF.Timer.Delay(500e-6);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 19.8e-3, 20.0e-3, -1, 30); 
//generating waveforms ////////////////////////////////////////////////////////////////////
	UF.Timer.Delay(500e-6);
	//hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 2.5, -4.68e-6, 4.68e-6); // default
	hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 20.0e-6, -1, 30);        // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	



	////////////////////////////////////////
	// Config 3 - C3_P6
	// Case 5.1 - FI with Vclamp, no delay
	////////////////////////////////////////
	sprintf(file_name, "Case_C3P6_FI_with_Vclamp_delay_0_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(5e-3);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);

//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_i(pin.qfvi_ch1_force_h, 20.0e-3, 200.0e-3, -1, 10); //VClamps -1V + 10V
	hw.vi->force_i(pin.qfvi_ch1_force_h, 40.0e-3, 200.0e-3, -1, 10);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 20.0e-3, 200.0e-3, -1, 10); 
	hw.vi->force_i(pin.qfvi_ch1_force_h, 40.0e-3, 200.0e-3, -1, 10);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 20.0e-3, 200.0e-3, -1, 10); 
//generating waveforms ////////////////////////////////////////////////////////////////////

	//hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 2.5, -4.68e-6, 4.68e-6); // default
	hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 200.0e-3, -1, 10);        // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	


	////////////////////////////////////////
	// Config 3 - C3_P6
	// Case 5.2 - FI with Vclamp, delay 500 uSec
	////////////////////////////////////////
	sprintf(file_name, "Case_C3P6_FI_with_Vclamp_delay_500_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(5e-3);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);

//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_i(pin.qfvi_ch1_force_h, 20.0e-3, 200.0e-3, -1, 10); //VClamps -1V + 10V
	UF.Timer.Delay(500e-6);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 40.0e-3, 200.0e-3, -1, 10);
	UF.Timer.Delay(500e-6);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 20.0e-3, 200.0e-3, -1, 10); 
	UF.Timer.Delay(500e-6);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 40.0e-3, 200.0e-3, -1, 10);
	UF.Timer.Delay(500e-6);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 20.0e-3, 200.0e-3, -1, 10); 
//generating waveforms ////////////////////////////////////////////////////////////////////
	UF.Timer.Delay(500e-6);
	//hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 2.5, -4.68e-6, 4.68e-6); // default
	hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 200.0e-3, -1, 10);        // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	


//next_step:
	hw.QFVI->initialize(alias.QFVI_2);
	hw.CBITS->initialize(alias.CBITS_23);
///////////end config 3///////////////////////////////////////////////////////////////



//////////config 4////////////////////////////////////////////////////////////////
	hw.relay->close(pin_group.group_config4);		// provides CBITS connections appropriate for config4
	UF.Timer.Delay(1e-3);

	hw.vi->configure(pin.qfvi_ch1_force_h, 120, 5); // 120 volt, 5 amper
	hw.vi->disable_alarm_checking();
	hw.vi->clear_alarm_status(pin.qfvi_ch1_force_h);
	hw.vi->connect(pin_group.group_qfvi_ch1);
	UF.Timer.Delay(5e-3);
	hw.vi->set_power_region(pin.qfvi_ch1_force_h, -1, 60);
	hw.vi->is_instrument_ready(pin.qfvi_ch1_force_h, 20e-3, msb_status);
	//hw.vi->set_power_region_automatic(pin.qfvi_ch1_force_h);
	hw.vi->set_bandwidth(pin.qfvi_ch1_force_h, 80e3);
	UF.Timer.Delay(5e-3);

	////////////////////////////////////////
	// Config 4 - C4_P1
	// Case 0.1 - FV Vrange Change, no delay
	////////////////////////////////////////
	sprintf(file_name, "Case_C4P1_FV_Vrange_Change_delay_0_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(5e-3);
	theScope.open_session();

	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 50e-3, -0.5, 30); // Irange 50mA
	hw.vi->gate_on(pin.qfvi_ch1_force_h);
	hw.vi->measure_voltage(pin.qfvi_ch1_force_h, res, 100e-6, 10.0); //MV Vrange 60V	
//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, 4.98, 5, 50e-3, 50e-3);	//Clamps Imin/Imax 50mA
	hw.vi->force_v(pin.qfvi_ch1_force_h, 5.02, 10, 50e-3, 50e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 4.98, 5, 50e-3, 50e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 5.02, 10, 50e-3, 50e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 4.98, 5, 50e-3, 50e-3);
//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 5, -50e-3, 50e-3); // default
	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -1, 25);		 // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
		goto ERROR_RET;
	theScope.display_screen_text(1, "");	

	////////////////////////////////////////
	// Config 4 - C4_P1
	// Case 0.2 - FV Vrange Change, delay 500 uSec
	////////////////////////////////////////
	sprintf(file_name, "Case_C4P1_FV_Vrange_Change_delay_500_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);

//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, 4.98, 5, 50e-3, 50e-3);	//Clamps Imin/Imax 50mA
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 5.02, 10, 50e-3, 50e-3);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 4.98, 5, 50e-3, 50e-3);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 5.02, 10, 50e-3, 50e-3);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 4.98, 5, 50e-3, 50e-3);
//generating waveforms ////////////////////////////////////////////////////////////////////
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 5, -50e-3, 50e-3); // default
	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -1, 25);        // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");



	////////////////////////////////////////
	// Config 4 - C4_P1A
	// Case 0.1 - FV Vrange Change, no delay
	////////////////////////////////////////
	sprintf(file_name, "Case_C4P1A_FV_Vrange_Change_delay_0_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	hw.vi->set_bandwidth(pin.qfvi_ch1_force_h, 5e3);
	UF.Timer.Delay(5e-3);

	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 50e-3, -0.5, 30); // Irange 50mA
	hw.vi->gate_on(pin.qfvi_ch1_force_h);
	hw.vi->measure_voltage(pin.qfvi_ch1_force_h, res, 100e-6, 10.0); //MV Vrange 60V	
//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, 4.98, 5, 50e-3, 50e-3);	//Clamps Imin/Imax 50mA
	hw.vi->force_v(pin.qfvi_ch1_force_h, 5.02, 10, 50e-3, 50e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 4.98, 5, 50e-3, 50e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 5.02, 10, 50e-3, 50e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 4.98, 5, 50e-3, 50e-3);
//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 5, -50e-3, 50e-3); // default
	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -1, 25);		 // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
		goto ERROR_RET;
	theScope.display_screen_text(1, "");	

	////////////////////////////////////////
	// Config 4 - C4_P1A
	// Case 0.2 - FV Vrange Change, delay 500 uSec
	////////////////////////////////////////
	sprintf(file_name, "Case_C4P1A_FV_Vrange_Change_delay_500_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);

//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, 4.98, 5, 50e-3, 50e-3);	//Clamps Imin/Imax 50mA
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 5.02, 10, 50e-3, 50e-3);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 4.98, 5, 50e-3, 50e-3);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 5.02, 10, 50e-3, 50e-3);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 4.98, 5, 50e-3, 50e-3);
//generating waveforms ////////////////////////////////////////////////////////////////////
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 5, -50e-3, 50e-3); // default
	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -1, 25);        // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	



	////////////////////////////////////////
	// Config 4 - C4_P2
	// Case 1.1 - FV IRange Change, delay 500uS
	////////////////////////////////////////
	sprintf(file_name, "Case_C4P2_FV_IRange_Change_delay_500_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(5e-3);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);
	hw.vi->set_bandwidth(pin.qfvi_ch1_force_h, 5.0e3); //Bandwidth 5kHz
	hw.vi->measure_voltage(pin.qfvi_ch1_force_h, res, 100e-6, 2.0); //MV Vrange 1V
//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0.2, 5, 500e-6, 500e-6);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0.2, 5, 5.0, 5.0);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0.2, 5, 500e-6, 500e-6);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0.2, 5, 5.0, 5.0);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0.2, 5, 500e-6, 500e-6);
//generating waveforms ////////////////////////////////////////////////////////////////////
	UF.Timer.Delay(500e-6);

	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 5, -500e-6, 500e-6); // default
	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -1, 25);        // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))

		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	



	////////////////////////////////////////
	// Config 4 - C4_P2
	// Case 1.2 - FV IRange Change, delay 5 mSec
	////////////////////////////////////////
	sprintf(file_name, "Case_C4P2_FV_IRange_Change_delay_5_mS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(5e-3);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);
//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0.2, 5, 500e-6, 500e-6);
	UF.Timer.Delay(5e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0.2, 5, 5.0, 5.0);
	UF.Timer.Delay(5e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0.2, 5, 500e-6, 500e-6);
	UF.Timer.Delay(5e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0.2, 5, 5.0, 5.0);
	UF.Timer.Delay(5e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0.2, 5, 500e-6, 500e-6);
//generating waveforms ////////////////////////////////////////////////////////////////////
	UF.Timer.Delay(5e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 5, -500e-6, 500e-6); // default
	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -1, 25);        // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	




	////////////////////////////////////////
	// Config 4 - C4_P3
	// Case 2.1 - FV_with_IClamp, no delay
	////////////////////////////////////////
	sprintf(file_name, "Case_C4P3_FV_with_IClamp_delay_0_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(5e-3);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	hw.vi->set_bandwidth(pin.qfvi_ch1_force_h, 80.0e3); //Bandwidth 80kHz
	UF.Timer.Delay(5e-3);
	hw.vi->measure_voltage(pin.qfvi_ch1_force_h, res, 100e-6, 20.0); //MV Vrange 25V

//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, 9, 20.0, 5.0e-3, 5.0e-3);	
	hw.vi->force_v(pin.qfvi_ch1_force_h, 18, 20.0, 5.0e-3, 5.0e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 9, 20.0, 5.0e-3, 5.0e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 18, 20.0, 5.0e-3, 5.0e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 9, 20.0, 5.0e-3, 5.0e-3);
//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 20.0, -4.68e-6, 4.68e-6); // default
	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -1, 25);        // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	

	////////////////////////////////////////
	// Config 4 - C4_P3
	// Case 2.2 - FV_with_IClamp, delay 500 uSec
	////////////////////////////////////////
	sprintf(file_name, "Case_C4P3_FV_with_IClamp_delay_500_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(5e-3);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);

//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, 9, 20, 5.0e-3, 5.0e-3);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 18, 20, 5.0e-3, 5.0e-3);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 9, 20, 5.0e-3, 5.0e-3);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 18, 20, 5.0e-3, 5.0e-3);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 9, 20, 5.0e-3, 5.0e-3);
//generating waveforms ////////////////////////////////////////////////////////////////////
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 20, -5.0e-3, 5.0e-3); // default
	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -1, 25);        // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	




	////////////////////////////////////////
	// Config 4 - C4_P4
	// Case 3.1 - FV Rails Change, no delay
	////////////////////////////////////////
	sprintf(file_name, "Case_C4P4_FV_Rails_Change_waiting_for_rails_ready");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(5e-3);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);
	hw.vi->set_power_region(pin.qfvi_ch1_force_h, -1, 60);
	hw.vi->is_instrument_ready(pin.qfvi_ch1_force_h, 20e-3, msb_status);
	hw.vi->set_bandwidth(pin.qfvi_ch1_force_h, 80.0e3); //Bandwidth 80kHz
	hw.vi->measure_voltage(pin.qfvi_ch1_force_h, res, 100e-6, 10.0); //MV Vrange 5V
	hw.vi->force_v(pin.qfvi_ch1_force_h, 4.0, 5.0, 50.0e-3, 50.0e-3);
//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->set_power_region(pin.qfvi_ch1_force_h, 0, 2);
	hw.vi->is_instrument_ready(pin.qfvi_ch1_force_h, 20e-3, msb_status);
	hw.vi->set_power_region(pin.qfvi_ch1_force_h, 0, 60);
	hw.vi->is_instrument_ready(pin.qfvi_ch1_force_h, 20e-3, msb_status);
	hw.vi->set_power_region(pin.qfvi_ch1_force_h, 0, 2);
	hw.vi->is_instrument_ready(pin.qfvi_ch1_force_h, 20e-3, msb_status);
	hw.vi->set_power_region(pin.qfvi_ch1_force_h, 0, 60);
	hw.vi->is_instrument_ready(pin.qfvi_ch1_force_h, 20e-3, msb_status);
	hw.vi->set_power_region(pin.qfvi_ch1_force_h, 0, 2);
	hw.vi->is_instrument_ready(pin.qfvi_ch1_force_h, 20e-3, msb_status);
//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->set_power_region(pin.qfvi_ch1_force_h, -1, 60);
	hw.vi->is_instrument_ready(pin.qfvi_ch1_force_h, 20e-3, msb_status);
	UF.Timer.Delay(5e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 5.0, -50.0e-3, 50.0e-3); // default
	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -1, 25);        // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	

//	////////////////////////////////////////
//	// Config 4 - C4_P4
//	// Case 3.2 - FV Rails Change, delay 500 uSec
//	////////////////////////////////////////
//	sprintf(file_name, "Case_C4P4_FV_Rails_Change_delay_500_uS");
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
//	hw.vi->force_v(pin.qfvi_ch1_force_h, 4.0, 5.0, 50.0e-3, 50.0e-3);
////generating waveforms ////////////////////////////////////////////////////////////////////
//	hw.vi->set_power_region(pin.qfvi_ch1_force_h, 0, 2);
//	UF.Timer.Delay(500e-6);
//	hw.vi->set_power_region(pin.qfvi_ch1_force_h, 0, 60);
//	UF.Timer.Delay(500e-6);
//	hw.vi->set_power_region(pin.qfvi_ch1_force_h, 0, 2);
//	UF.Timer.Delay(500e-6);
//	hw.vi->set_power_region(pin.qfvi_ch1_force_h, 0, 60);
//	UF.Timer.Delay(500e-6);
//	hw.vi->set_power_region(pin.qfvi_ch1_force_h, 0, 2);
////generating waveforms ////////////////////////////////////////////////////////////////////
//	UF.Timer.Delay(500e-6);
//	hw.vi->set_power_region(pin.qfvi_ch1_force_h, -1, 60);
//	UF.Timer.Delay(5e-3);
//	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 5.0, -50.0e-3, 50.0e-3); // default
//	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -1, 25);        // default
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
	// Config 4 - C4_P5
	// Case 4.1 - FI Irange Change, no delay
	////////////////////////////////////////
	sprintf(file_name, "Case_C4P5_FI_Irange_Change_delay_0_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(5e-3);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);
	hw.vi->set_power_region(pin.qfvi_ch1_force_h, -2, 60);	//Positive
	hw.vi->is_instrument_ready(pin.qfvi_ch1_force_h, 20e-3, msb_status);
	hw.vi->set_bandwidth(pin.qfvi_ch1_force_h, 80.0e3); //Bandwidth 80kHz
	hw.vi->measure_voltage(pin.qfvi_ch1_force_h, res, 100e-6, 20.0); //MV Vrange 40V

//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_i(pin.qfvi_ch1_force_h, 4.95e-3, 5.0e-3, -1, 20); //VClamps -1V + 20V
	hw.vi->force_i(pin.qfvi_ch1_force_h, 5.05e-3, 50.0e-3, -1, 20);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 4.95e-3, 5.0e-3, -1, 20); 
	hw.vi->force_i(pin.qfvi_ch1_force_h, 5.05e-3, 50.0e-3, -1, 20);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 4.95e-3, 5.0e-3, -1, 20); 
//generating waveforms ////////////////////////////////////////////////////////////////////

	//hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 2.5, -4.68e-6, 4.68e-6); // default
	hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-3, -1, 20);
	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	

	////////////////////////////////////////
	// Config 4 - C4_P5
	// Case 4.2 - FI Irange Change, delay 500 uSec
	////////////////////////////////////////
	sprintf(file_name, "Case_C4P5_FI_Irange_Change_delay_500_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(5e-3);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);


//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_i(pin.qfvi_ch1_force_h, 4.95e-3, 5.0e-3, -1, 20); //VClamps -1V + 30V
	UF.Timer.Delay(500e-6);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 5.05e-3, 50.0e-3, -1, 20);
	UF.Timer.Delay(500e-6);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 4.95e-3, 5.0e-3, -1, 20); 
	UF.Timer.Delay(500e-6);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 5.05e-3, 50.0e-3, -1, 20);
	UF.Timer.Delay(500e-6);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 4.95e-3, 5.0e-3, -1, 20); 
//generating waveforms ////////////////////////////////////////////////////////////////////
	UF.Timer.Delay(500e-6);
	//hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 2.5, -4.68e-6, 4.68e-6); // default
	hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-3, -1, 20);        // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	





	////////////////////////////////////////
	// Config 4 - C4_P6
	// Case 5.1 - FI with Vclamp, no delay
	////////////////////////////////////////
	sprintf(file_name, "Case_C4P6_FI_with_Vclamp_delay_0_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	hw.vi->set_power_region(pin.qfvi_ch1_force_h, -2, 60);
	hw.vi->is_instrument_ready(pin.qfvi_ch1_force_h, 20e-3, msb_status);
	UF.Timer.Delay(5e-3);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);

//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_i(pin.qfvi_ch1_force_h, 2.0e-3, 5.0e-3, -1, 6); //VClamps -1V + 6V
	hw.vi->force_i(pin.qfvi_ch1_force_h, 5.0e-3, 5.0e-3, -1, 6);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 2.0e-3, 5.0e-3, -1, 6); 
	hw.vi->force_i(pin.qfvi_ch1_force_h, 5.0e-3, 5.0e-3, -1, 6);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 2.0e-3, 5.0e-3, -1, 6); 
//generating waveforms ////////////////////////////////////////////////////////////////////

	//hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 2.5, -4.68e-6, 4.68e-6); // default
	hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-3, -1, 6);        // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	

	////////////////////////////////////////
	// Config 4 - C4_P6
	// Case 5.2 - FI with Vclamp, delay 500 uSec
	////////////////////////////////////////
	sprintf(file_name, "Case_C4P6_FI_with_Vclamp_delay_500_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(5e-3);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);

//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_i(pin.qfvi_ch1_force_h, 2.0e-3, 5.0e-3, -1, 6); //VClamps -1V + 6V
	UF.Timer.Delay(500e-6);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 5.0e-3, 5.0e-3, -1, 6);
	UF.Timer.Delay(500e-6);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 2.0e-3, 5.0e-3, -1, 6); 
	UF.Timer.Delay(500e-6);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 5.0e-3, 5.0e-3, -1, 6);
	UF.Timer.Delay(500e-6);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 2.0e-3, 5.0e-3, -1, 6); 
//generating waveforms ////////////////////////////////////////////////////////////////////
	UF.Timer.Delay(500e-6);
	//hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 2.5, -4.68e-6, 4.68e-6); // default
	hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 2.0e-3, -1, 6);        // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	

//next_step:
	hw.QFVI->initialize(alias.QFVI_2);
	hw.CBITS->initialize(alias.CBITS_23);
//////////end config 4////////////////////////////////////////////////////////////////



//////////config 5////////////////////////////////////////////////////////////////
	hw.relay->close(pin_group.group_config5);		// provides CBITS connections appropriate for config5
	UF.Timer.Delay(1e-3);

	hw.vi->configure(pin.qfvi_ch1_force_h, 60, 10); // 60 volt, 10 amper
	hw.vi->disable_alarm_checking();
	hw.vi->clear_alarm_status(pin.qfvi_ch1_force_h);
	hw.vi->connect(pin_group.group_qfvi_ch1);
	UF.Timer.Delay(5e-3);
	hw.vi->set_power_region(pin.qfvi_ch1_force_h, -1, 60);
	hw.vi->is_instrument_ready(pin.qfvi_ch1_force_h, 20e-3, msb_status);
	hw.vi->set_bandwidth(pin.qfvi_ch1_force_h, 80e3);
	UF.Timer.Delay(5e-3);

	////////////////////////////////////////
	// Config 5 - C5_P1
	// Case 0.1 - FV Vrange Change, no delay
	////////////////////////////////////////
	sprintf(file_name, "Case_C5P1_FV_Vrange_Change_delay_0_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);
	UF.Timer.Delay(5e-3);

	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);

	hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 50e-3, -1, 60); // Irange 50mA
	hw.vi->gate_on(pin.qfvi_ch1_force_h);
	hw.vi->measure_voltage(pin.qfvi_ch1_force_h, res, 100e-6, 5.0); //MV Vrange 5V	
//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.49, 2.5, 50e-3, 50e-3);	//Clamps Imin/Imax 50mA
	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.51, 5, 50e-3, 50e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.49, 2.5, 50e-3, 50e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.51, 5, 50e-3, 50e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.49, 2.5, 50e-3, 50e-3);
//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 2.5, -50e-3, 50e-3); // default
	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -1, 25);		 // default
	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
		goto ERROR_RET;
	theScope.display_screen_text(1, "");	

	////////////////////////////////////////
	// Config 5 - C5_P1
	// Case 0.2 - FV Vrange Change, delay 500 uSec
	////////////////////////////////////////
	sprintf(file_name, "Case_C5P1_FV_Vrange_Change_delay_500_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(1e-3);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);

//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.49, 2.5, 50e-3, 50e-3);	//Clamps Imin/Imax 50mA
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.51, 5, 50e-3, 50e-3);
	UF.Timer.Delay(500e-6);	
	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.49, 2.5, 50e-3, 50e-3);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.51, 5, 50e-3, 50e-3);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.49, 2.5, 50e-3, 50e-3);
//generating waveforms ////////////////////////////////////////////////////////////////////
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 2.5, -4.68e-6, 4.68e-6); // default
	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -1, 25);		 // default
	UF.Timer.Delay(200e-3);		

	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");


	////////////////////////////////////////
	// Config 5 - C5_P1A
	// Case 0.1 - FV Vrange Change, no delay
	////////////////////////////////////////
	sprintf(file_name, "Case_C5P1A_FV_Vrange_Change_delay_0_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);
	hw.vi->set_bandwidth(pin.qfvi_ch1_force_h, 5e3);
	UF.Timer.Delay(5e-3);

	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);

	hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 50e-3, -1, 60); // Irange 50mA
	hw.vi->gate_on(pin.qfvi_ch1_force_h);
	hw.vi->measure_voltage(pin.qfvi_ch1_force_h, res, 100e-6, 5.0); //MV Vrange 5V	
//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.49, 2.5, 50e-3, 50e-3);	//Clamps Imin/Imax 50mA
	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.51, 5, 50e-3, 50e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.49, 2.5, 50e-3, 50e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.51, 5, 50e-3, 50e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.49, 2.5, 50e-3, 50e-3);
//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 2.5, -50e-3, 50e-3); // default
	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -1, 25);		 // default
	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
		goto ERROR_RET;
	theScope.display_screen_text(1, "");	

	////////////////////////////////////////
	// Config 5 - C5_P1A
	// Case 0.2 - FV Vrange Change, delay 500 uSec
	////////////////////////////////////////
	sprintf(file_name, "Case_C5P1A_FV_Vrange_Change_delay_500_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(1e-3);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);

//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.49, 2.5, 50e-3, 50e-3);	//Clamps Imin/Imax 50mA
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.51, 5, 50e-3, 50e-3);
	UF.Timer.Delay(500e-6);	
	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.49, 2.5, 50e-3, 50e-3);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.51, 5, 50e-3, 50e-3);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.49, 2.5, 50e-3, 50e-3);
//generating waveforms ////////////////////////////////////////////////////////////////////
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 2.5, -4.68e-6, 4.68e-6); // default
	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -1, 25);		 // default
	UF.Timer.Delay(200e-3);		

	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	



	////////////////////////////////////////
	// Config 5 - C5_P2
	// Case 1.1 - FV IRange Change, no delay
	////////////////////////////////////////
	sprintf(file_name, "Case_C5P2_FV_IRange_Change_delay_500_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(5e-3);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);
	hw.vi->set_bandwidth(pin.qfvi_ch1_force_h, 5.0e3); //Bandwidth 5kHz
	hw.vi->measure_voltage(pin.qfvi_ch1_force_h, res, 100e-6, 1.0); //MV Vrange 1V
//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0.1, 2.5, 500e-6, 500e-6);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0.1, 2.5, 10.0, 10.0);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0.1, 2.5, 500e-6, 500e-6);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0.1, 2.5, 10.0, 10.0);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0.1, 2.5, 500e-6, 500e-6);
//generating waveforms ////////////////////////////////////////////////////////////////////
	UF.Timer.Delay(500e-6);

	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 2.5, -500e-6, 500e-6); // default
	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -1, 25);        // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))

		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	

	////////////////////////////////////////
	// Config 5 - C5_P2
	// Case 1.2 - FV IRange Change, delay 500 uSec
	////////////////////////////////////////
	sprintf(file_name, "Case_C5P2_FV_IRange_Change_delay_5_mS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(5e-3);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);
//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0.1, 2.5, 500e-6, 500e-6);
	UF.Timer.Delay(5e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0.1, 2.5, 10.0, 10.0);
	UF.Timer.Delay(5e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0.1, 2.5, 500e-6, 500e-6);
	UF.Timer.Delay(5e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0.1, 2.5, 10.0, 10.0);
	UF.Timer.Delay(5e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0.1, 2.5, 500e-6, 500e-6);
//generating waveforms ////////////////////////////////////////////////////////////////////
	UF.Timer.Delay(5e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 2.5, -500e-6, 500e-6); // default
	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -1, 25);        // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	



	////////////////////////////////////////
	// Config 5 - C5_P3
	// Case 2.1 - FV_with_IClamp, no delay
	////////////////////////////////////////
	sprintf(file_name, "Case_C5P3_FV_with_IClamp_delay_0_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(5e-3);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);
	hw.vi->set_bandwidth(pin.qfvi_ch1_force_h, 80.0e3); //Bandwidth 80kHz
	hw.vi->measure_voltage(pin.qfvi_ch1_force_h, res, 100e-6, 20.0); //MV Vrange 20V

//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, 7, 20.0, 10.0e-3, 10.0e-3);	
	hw.vi->force_v(pin.qfvi_ch1_force_h, 14, 20.0, 10.0e-3, 10.0e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 7, 20.0, 10.0e-3, 10.0e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 14, 20.0, 10.0e-3, 10.0e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 7, 20.0, 10.0e-3, 10.0e-3);
//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 20.0, -10.0e-3, 10.0e-3); // default
	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -1, 25);        // default
	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	

	////////////////////////////////////////
	// Config 5 - C5_P3
	// Case 2.2 - FV_with_IClamp, delay 500 uSec
	////////////////////////////////////////

	sprintf(file_name, "Case_C5P3_FV_with_IClamp_delay_500_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(5e-3);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);

//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, 7, 20.0, 10.0e-3, 10.0e-3);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 14, 20.0, 10.0e-3, 10.0e-3);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 7, 20.0, 10.0e-3, 10.0e-3);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 14, 20.0, 10.0e-3, 10.0e-3);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 7, 20.0, 10.0e-3, 10.0e-3);
//generating waveforms ////////////////////////////////////////////////////////////////////
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 20.0, -10.0e-3, 10.0e-3); // default
	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -1, 25);        // default
	UF.Timer.Delay(200e-3);	

	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	




	////////////////////////////////////////
	// Config 5 - C5_P4
	// Case 3.1 - FV Rails Change, no delay
	////////////////////////////////////////
	sprintf(file_name, "Case_C5P4_FV_Rails_Change_waiting_for_rails_ready");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(5e-3);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);
	hw.vi->set_power_region(pin.qfvi_ch1_force_h, -1, 60);
	hw.vi->is_instrument_ready(pin.qfvi_ch1_force_h, 20e-3, msb_status);
	hw.vi->measure_voltage(pin.qfvi_ch1_force_h, res, 100e-6, 5.0); //MV Vrange 5V
	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.0, 2.5, 100.0e-3, 100.0e-3);
//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->set_power_region(pin.qfvi_ch1_force_h, 0, 2);
	hw.vi->is_instrument_ready(pin.qfvi_ch1_force_h, 20e-3, msb_status);
	hw.vi->set_power_region(pin.qfvi_ch1_force_h, 0, 60);
	hw.vi->is_instrument_ready(pin.qfvi_ch1_force_h, 20e-3, msb_status);
	hw.vi->set_power_region(pin.qfvi_ch1_force_h, 0, 2);
	hw.vi->is_instrument_ready(pin.qfvi_ch1_force_h, 20e-3, msb_status);
	hw.vi->set_power_region(pin.qfvi_ch1_force_h, 0, 60);
	hw.vi->is_instrument_ready(pin.qfvi_ch1_force_h, 20e-3, msb_status);
	hw.vi->set_power_region(pin.qfvi_ch1_force_h, 0, 2);
	hw.vi->is_instrument_ready(pin.qfvi_ch1_force_h, 20e-3, msb_status);
//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->set_power_region(pin.qfvi_ch1_force_h, -1, 60);
	hw.vi->is_instrument_ready(pin.qfvi_ch1_force_h, 20e-3, msb_status);
	UF.Timer.Delay(5e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 2.5, -4.68e-6, 4.68e-6); // default
	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -1, 25);        // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	

//	////////////////////////////////////////
//	// Config 5 - C5_P4
//	// Case 3.2 - FV Rails Change, delay 500 uSec
//	////////////////////////////////////////
//	sprintf(file_name, "Case_C5P4_FV_Rails_Change_delay_500_uS");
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
//	hw.vi->force_v(pin.qfvi_ch1_force_h, 2.0, 2.5, 100.0e-3, 100.0e-3);
////generating waveforms ////////////////////////////////////////////////////////////////////
//	hw.vi->set_power_region(pin.qfvi_ch1_force_h, 0, 2);
//	UF.Timer.Delay(500e-6);
//	hw.vi->set_power_region(pin.qfvi_ch1_force_h, 0, 60);
//	UF.Timer.Delay(500e-6);
//	hw.vi->set_power_region(pin.qfvi_ch1_force_h, 0, 2);
//	UF.Timer.Delay(500e-6);
//	hw.vi->set_power_region(pin.qfvi_ch1_force_h, 0, 60);
//	UF.Timer.Delay(500e-6);
//	hw.vi->set_power_region(pin.qfvi_ch1_force_h, 0, 2);
////generating waveforms ////////////////////////////////////////////////////////////////////
//	UF.Timer.Delay(500e-6);
//	hw.vi->set_power_region(pin.qfvi_ch1_force_h, -1, 60);
//	UF.Timer.Delay(5e-3);
//	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 2.5, -4.68e-6, 4.68e-6); // default
//	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -1, 25);        // default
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
	// Config 5 - C5_P5
	// Case 4.1 - FI Irange Change, no delay
	////////////////////////////////////////
	sprintf(file_name, "Case_C5P5_FI_Irange_Change_delay_0_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(5e-3);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);
	hw.vi->set_power_region(pin.qfvi_ch1_force_h, -1, 60);	//Positive
	hw.vi->is_instrument_ready(pin.qfvi_ch1_force_h, 20e-3, msb_status);
	hw.vi->set_bandwidth(pin.qfvi_ch1_force_h, 80.0e3); //Bandwidth 80kHz
	hw.vi->measure_voltage(pin.qfvi_ch1_force_h, res, 100e-6, 25.0); //MV Vrange 25V

//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_i(pin.qfvi_ch1_force_h, 9.9e-3, 10.0e-3, -1, 30); //VClamps -1V + 30V
	hw.vi->force_i(pin.qfvi_ch1_force_h, 10.1e-3, 100.0e-3, -1, 30);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 9.9e-3, 10.0e-3, -1, 30); 
	hw.vi->force_i(pin.qfvi_ch1_force_h, 10.1e-3, 100.0e-3, -1, 30);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 9.9e-3, 10.0e-3, -1, 30); 
//generating waveforms ////////////////////////////////////////////////////////////////////

	//hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 2.5, -4.68e-6, 4.68e-6); // default
	hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 10.0e-3, -1, 30);        // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	



	////////////////////////////////////////
	// Config 5 - C5_P5
	// Case 4.2 - FI Irange Change, delay 500 uSec
	////////////////////////////////////////
	sprintf(file_name, "Case_C5P5_FI_Irange_Change_delay_500_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(5e-3);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);

//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_i(pin.qfvi_ch1_force_h, 9.9e-3, 10.0e-3, -1, 30); //VClamps -/+ 30V
	UF.Timer.Delay(500e-6);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 10.1e-3, 100.0e-3, -1, 30);
	UF.Timer.Delay(500e-6);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 9.9e-3, 10.0e-3, -1, 30);
	UF.Timer.Delay(500e-6);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 10.1e-3, 100.0e-3, -1, 30);
	UF.Timer.Delay(500e-6);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 9.9e-3, 10.0e-3, -1, 30); 
//generating waveforms ////////////////////////////////////////////////////////////////////
	UF.Timer.Delay(500e-6);
	//hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 2.5, -4.68e-6, 4.68e-6); // default
	hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 10.0e-3, -1, 30);        // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	



	////////////////////////////////////////
	// Config 5 - C5_P6
	// Case 5.1 - FI with Vclamp, no delay
	////////////////////////////////////////
	sprintf(file_name, "Case_C5P6_FI_with_Vclamp_delay_0_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(5e-3);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);

//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_i(pin.qfvi_ch1_force_h, 4.0e-3, 10.0e-3, -1, 3); //VClamps -1V + 10V
	hw.vi->force_i(pin.qfvi_ch1_force_h, 10.0e-3, 10.0e-3, -1, 3);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 4.0e-3, 10.0e-3, -1, 3); 
	hw.vi->force_i(pin.qfvi_ch1_force_h, 10.0e-3, 10.0e-3, -1, 3);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 4.0e-3, 10.0e-3, -1, 3); 
//generating waveforms ////////////////////////////////////////////////////////////////////

	//hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 2.5, -4.68e-6, 4.68e-6); // default
	hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 10.0e-3, -1, 3);        // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	

	////////////////////////////////////////
	// Config 5 - C5_P6
	// Case 5.2 - FI with Vclamp, delay 500 uSec
	////////////////////////////////////////
	sprintf(file_name, "Case_C5P6_FI_with_Vclamp_delay_500_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(5e-3);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);

//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_i(pin.qfvi_ch1_force_h, 4.0e-3, 10.0e-3, -1, 3); //VClamps -1V + 10V
	UF.Timer.Delay(500e-6);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 10.0e-3, 10.0e-3, -1, 3);
	UF.Timer.Delay(500e-6);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 4.0e-3, 10.0e-3, -1, 3); 
	UF.Timer.Delay(500e-6);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 10.0e-3, 10.0e-3, -1, 3);
	UF.Timer.Delay(500e-6);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 4.0e-3, 10.0e-3, -1, 3); 
//generating waveforms ////////////////////////////////////////////////////////////////////
	UF.Timer.Delay(500e-6);
	//hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 2.5, -4.68e-6, 4.68e-6); // default
	hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 10.0e-3, -1, 3);        // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	

//next_step:
	hw.QFVI->initialize(alias.QFVI_2);
	hw.CBITS->initialize(alias.CBITS_23);
//////////end config 5////////////////////////////////////////////////////////////////




//////////config 6////////////////////////////////////////////////////////////////
	hw.relay->close(pin_group.group_config6);		// provides CBITS connections appropriate for config6
	UF.Timer.Delay(1e-3);

	hw.vi->configure(pin.qfvi_ch1_force_h, 120, 10); // 120 volt, 10 amper
	hw.vi->disable_alarm_checking();
	hw.vi->clear_alarm_status(pin.qfvi_ch1_force_h);
	hw.vi->connect(pin_group.group_qfvi_ch1);
	UF.Timer.Delay(5e-3);
	hw.vi->set_power_region(pin.qfvi_ch1_force_h, -2, 60);
	hw.vi->is_instrument_ready(pin.qfvi_ch1_force_h, 20e-3, msb_status);
	hw.vi->set_bandwidth(pin.qfvi_ch1_force_h, 80e3);
	UF.Timer.Delay(10e-3);

	////////////////////////////////////////
	// Config 6 - C6_P1
	// Case 0.1 - FV Vrange Change, no delay
	////////////////////////////////////////
	sprintf(file_name, "Case_C6P1_FV_Vrange_Change_delay_0_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(5e-3);

	theScope.open_session();

	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 100e-3, -1, 30); // Irange 100mA
	hw.vi->gate_on(pin.qfvi_ch1_force_h);
	hw.vi->measure_voltage(pin.qfvi_ch1_force_h, res, 100e-6, 10.0); //MV Vrange 10V	
//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, 4.98, 5, 50e-3, 50e-3);	//Clamps Imin/Imax 50mA
	hw.vi->force_v(pin.qfvi_ch1_force_h, 5.02, 10, 50e-3, 50e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 4.98, 5, 50e-3, 50e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 5.02, 10, 50e-3, 50e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 4.98, 5, 50e-3, 50e-3);
//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 5, -50e-3, 50e-3); // default
	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -1, 25);		 // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
		goto ERROR_RET;
	theScope.display_screen_text(1, "");	

	////////////////////////////////////////
	// Config 6 - C6_P1
	// Case 0.2- FV Vrange Change, delay 500 uSec
	////////////////////////////////////////
	sprintf(file_name, "Case_C6P1_FV_Vrange_Change_delay_500_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);

//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, 4.98, 5, 50e-3, 50e-3);	//Clamps Imin/Imax 50mA
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 5.02, 10, 50e-3, 50e-3);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 4.98, 5, 50e-3, 50e-3);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 5.02, 10, 50e-3, 50e-3);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 4.98, 5, 50e-3, 50e-3);
//generating waveforms ////////////////////////////////////////////////////////////////////
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 5, -50e-3, 50e-3); // default
	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -1, 25);        // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	




	////////////////////////////////////////
	// Config 6 - C6_P2
	// Case 1.1 - FV IRange Change, no delay
	////////////////////////////////////////
	sprintf(file_name, "Case_C6P2_FV_IRange_Change_delay_500_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(5e-3);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);
	hw.vi->set_bandwidth(pin.qfvi_ch1_force_h, 5.0e3); //Bandwidth 5kHz
	hw.vi->measure_voltage(pin.qfvi_ch1_force_h, res, 100e-6, 2.0); //MV Vrange 2V
//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0.2, 5, 500e-6, 500e-6);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0.2, 5, 10.0, 10.0);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0.2, 5, 500e-6, 500e-6);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0.2, 5, 10.0, 10.0);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0.2, 5, 500e-6, 500e-6);
//generating waveforms ////////////////////////////////////////////////////////////////////
	UF.Timer.Delay(500e-6);

	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 5, -500e-6, 500e-6); // default
	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -1, 25);        // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	




	////////////////////////////////////////
	// Config 6 - C6_P2
	// Case 1.2 - FV IRange Change, delay 500 uSec
	////////////////////////////////////////
	sprintf(file_name, "Case_C6P2_FV_IRange_Change_delay_5_mS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(5e-3);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);
//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0.2, 5, 500e-6, 500e-6);
	UF.Timer.Delay(5e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0.2, 5, 10.0, 10.0);
	UF.Timer.Delay(5e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0.2, 5, 500e-6, 500e-6);
	UF.Timer.Delay(5e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0.2, 5, 10.0, 10.0);
	UF.Timer.Delay(5e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0.2, 5, 500e-6, 500e-6);
//generating waveforms ////////////////////////////////////////////////////////////////////
	UF.Timer.Delay(5e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 5, -500e-6, 500e-6); // default
	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -1, 25);        // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	



	////////////////////////////////////////
	// Config 6 - C6_P3
	// Case 2.1 - FV_with_IClamp, no delay
	////////////////////////////////////////
	sprintf(file_name, "Case_C6P3_FV_with_IClamp_delay_0_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(5e-3);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);
	hw.vi->set_bandwidth(pin.qfvi_ch1_force_h, 80.0e3); //Bandwidth 80kHz
	hw.vi->measure_voltage(pin.qfvi_ch1_force_h, res, 100e-6, 20.0); //MV Vrange 25V

//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, 9, 20, 10.0e-3, 10.0e-3);	
	hw.vi->force_v(pin.qfvi_ch1_force_h, 18, 20, 10.0e-3, 10.0e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 9, 20, 10.0e-3, 10.0e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 18, 20, 10.0e-3, 10.0e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 9, 20, 10.0e-3, 10.0e-3);
//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 20, -10.0e-3, 10.0e-3); // default
	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -1, 25);        // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	

	////////////////////////////////////////
	// Config 6 - C6_P3
	// Case 2.2 - FV_with_IClamp, delay 500 uSec
	////////////////////////////////////////
	sprintf(file_name, "Case_C6P3_FV_with_IClamp_delay_500_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(5e-3);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);

//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_v(pin.qfvi_ch1_force_h, 9, 20, 10.0e-3, 10.0e-3);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 18, 20, 10.0e-3, 10.0e-3);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 9, 20, 10.0e-3, 10.0e-3);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 18, 20, 10.0e-3, 10.0e-3);
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 9, 20, 10.0e-3, 10.0e-3);
//generating waveforms ////////////////////////////////////////////////////////////////////
	UF.Timer.Delay(500e-6);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 20, -10.0e-3, 10.0e-3); // default
	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -1, 25);        // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	



	////////////////////////////////////////
	// Config 6 - C6_P4
	// Case 3.1 - FV Rails Change, no delay
	////////////////////////////////////////
	sprintf(file_name, "Case_C6P4_FV_Rails_Change_waiting_for_rails_ready");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(5e-3);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);
	//hw.vi->set_power_region(pin.qfvi_ch1_force_h, -1, 60);
	//hw.vi->is_instrument_ready(pin.qfvi_ch1_force_h, 20e-3, msb_status);
	hw.vi->measure_voltage(pin.qfvi_ch1_force_h, res, 100e-6, 5.0); //MV Vrange 5V

///////// for glitch investigation
//hw.vi->force_v(pin.qfvi_ch1_force_h, 0.0, 2.5, 5.0e-6, 5.0e-6);
//hw.vi->force_v(pin.qfvi_ch1_force_h, 0.0, 2.5, 5.0e-3, 5.0e-3);
//
//hw.vi->force_v(pin.qfvi_ch1_force_h, 0.0, 2.5, 50.0e-6, 50.0e-6);
//hw.vi->force_v(pin.qfvi_ch1_force_h, 0.0, 2.5, 50.0e-3, 50.0e-3);
//
//hw.vi->force_v(pin.qfvi_ch1_force_h, 0.0, 2.5, 50.0e-6, 50.0e-6);
//hw.vi->force_v(pin.qfvi_ch1_force_h, 0.2, 2.5, 50.0e-3, 50.0e-3);


	hw.vi->force_v(pin.qfvi_ch1_force_h, 4.0, 5.0, 100.0e-3, 100.0e-3);
//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->set_power_region(pin.qfvi_ch1_force_h, 0, 2);
	hw.vi->is_instrument_ready(pin.qfvi_ch1_force_h, 20e-3, msb_status);
	hw.vi->set_power_region(pin.qfvi_ch1_force_h, 0, 60);
	hw.vi->is_instrument_ready(pin.qfvi_ch1_force_h, 20e-3, msb_status);
	hw.vi->set_power_region(pin.qfvi_ch1_force_h, 0, 2);
	hw.vi->is_instrument_ready(pin.qfvi_ch1_force_h, 20e-3, msb_status);
	hw.vi->set_power_region(pin.qfvi_ch1_force_h, 0, 60);
	hw.vi->is_instrument_ready(pin.qfvi_ch1_force_h, 20e-3, msb_status);
	hw.vi->set_power_region(pin.qfvi_ch1_force_h, 0, 2);
	hw.vi->is_instrument_ready(pin.qfvi_ch1_force_h, 20e-3, msb_status);
//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->set_power_region(pin.qfvi_ch1_force_h, -2, 60);
	hw.vi->is_instrument_ready(pin.qfvi_ch1_force_h, 20e-3, msb_status);
	UF.Timer.Delay(5e-3);
	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 5.0, -100.0e-3, 100.0e-3); // default
	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -1, 25);        // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	

//	////////////////////////////////////////
//	// Config 6 - C6_P4
//	// Case 3.2 - FV Rails Change, delay 500 uSec
//	////////////////////////////////////////
//	sprintf(file_name, "Case_C6P4_FV_Rails_Change_delay_500_uS");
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
//	hw.vi->force_v(pin.qfvi_ch1_force_h, 4.0, 5.0, 50.0e-3, 50.0e-3);
////generating waveforms ////////////////////////////////////////////////////////////////////
//	hw.vi->set_power_region(pin.qfvi_ch1_force_h, 0, 2);
//	UF.Timer.Delay(500e-6);
//	hw.vi->set_power_region(pin.qfvi_ch1_force_h, 0, 60);
//	UF.Timer.Delay(500e-6);
//	hw.vi->set_power_region(pin.qfvi_ch1_force_h, 0, 2);
//	UF.Timer.Delay(500e-6);
//	hw.vi->set_power_region(pin.qfvi_ch1_force_h, 0, 60);
//	UF.Timer.Delay(500e-6);
//	hw.vi->set_power_region(pin.qfvi_ch1_force_h, 0, 2);
////generating waveforms ////////////////////////////////////////////////////////////////////
//	UF.Timer.Delay(500e-6);
//	hw.vi->set_power_region(pin.qfvi_ch1_force_h, -2, 60);
//	UF.Timer.Delay(5e-3);
//	hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 5.0, -100.0e-3, 100.0e-3); // default
//	//hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 5.0e-6, -1, 25);        // default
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
	// Config 6 - C6_P5
	// Case 4.1 - FI Irange Change, no delay
	////////////////////////////////////////
	sprintf(file_name, "Case_C6P5_FI_Irange_Change_delay_0_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(5e-3);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);
	hw.vi->set_power_region(pin.qfvi_ch1_force_h, -2, 120);	//Positive
	hw.vi->is_instrument_ready(pin.qfvi_ch1_force_h, 20e-3, msb_status);
	hw.vi->set_bandwidth(pin.qfvi_ch1_force_h, 80.0e3); //Bandwidth 80kHz
	hw.vi->measure_voltage(pin.qfvi_ch1_force_h, res, 100e-6, 20.0); //MV Vrange 20V

//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_i(pin.qfvi_ch1_force_h, 9.9e-3, 10.0e-3, -1, 20); //VClamps -1V + 20V
	hw.vi->force_i(pin.qfvi_ch1_force_h, 10.1e-3, 100.0e-3, -1, 20);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 9.9e-3, 10.0e-3, -1, 20); 
	hw.vi->force_i(pin.qfvi_ch1_force_h, 10.1e-3, 100.0e-3, -1, 20);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 9.9e-3, 10.0e-3, -1, 20); 
//generating waveforms ////////////////////////////////////////////////////////////////////

	//hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 2.5, -4.68e-6, 4.68e-6); // default
	hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 10.0e-3, -1, 20);        // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	

	////////////////////////////////////////
	// Config 6 - C6_P5
	// Case 4.2 - FI Irange Change, delay 500 uSec
	////////////////////////////////////////
	sprintf(file_name, "Case_C6P5_FI_Irange_Change_delay_500_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(5e-3);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);

//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_i(pin.qfvi_ch1_force_h, 9.9e-3, 10.0e-3, -1, 20); //VClamps -1V + 20V
	UF.Timer.Delay(500e-6);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 10.1e-3, 100.0e-3, -1, 20);
	UF.Timer.Delay(500e-6);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 9.9e-3, 10.0e-3, -1, 20); 
	UF.Timer.Delay(500e-6);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 10.1e-3, 100.0e-3, -1, 20);
	UF.Timer.Delay(500e-6);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 9.9e-3, 10.0e-3, -1, 20);
//generating waveforms ////////////////////////////////////////////////////////////////////
	UF.Timer.Delay(500e-6);
	//hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 2.5, -4.68e-6, 4.68e-6); // default
	hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 10.0e-3, -1, 20);        // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	




	////////////////////////////////////////
	// Config 6 - C6_P6
	// Case 5.1 - FI with Vclamp, no delay
	////////////////////////////////////////
	sprintf(file_name, "Case_C6P6_FI_with_Vclamp_delay_0_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(5e-3);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);

//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_i(pin.qfvi_ch1_force_h, 4.0e-3, 10.0e-3, -1, 6); //VClamps +6V
	hw.vi->force_i(pin.qfvi_ch1_force_h, 10.0e-3, 10.0e-3, -1, 6);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 4.0e-3, 10.0e-3, -1, 6); 
	hw.vi->force_i(pin.qfvi_ch1_force_h, 10.0e-3, 10.0e-3, -1, 6);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 4.0e-3, 10.0e-3, -1, 6); 
//generating waveforms ////////////////////////////////////////////////////////////////////

	//hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 2.5, -4.68e-6, 4.68e-6); // default
	hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 10.0e-3, -1, 6);        // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	

	////////////////////////////////////////
	// Config 6 - C6_P6
	// Case 5.2 - FI with Vclamp, delay 500 uSec
	////////////////////////////////////////
	sprintf(file_name, "Case_C6P6_FI_with_Vclamp_delay_500_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\QFVI_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\QFVI_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	UF.Timer.Delay(5e-3);
	
	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);

//generating waveforms ////////////////////////////////////////////////////////////////////
	hw.vi->force_i(pin.qfvi_ch1_force_h, 4.0e-3, 10.0e-3, -1, 6); //VClamps +6V
	UF.Timer.Delay(500e-6);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 10.0e-3, 10.0e-3, -1, 6);
	UF.Timer.Delay(500e-6);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 4.0e-3, 10.0e-3, -1, 6); 
	UF.Timer.Delay(500e-6);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 10.0e-3, 10.0e-3, -1, 6);
	UF.Timer.Delay(500e-6);
	hw.vi->force_i(pin.qfvi_ch1_force_h, 4.0e-3, 10.0e-3, -1, 6); 
//generating waveforms ////////////////////////////////////////////////////////////////////
	UF.Timer.Delay(500e-6);
	//hw.vi->force_v(pin.qfvi_ch1_force_h, 0, 2.5, -4.68e-6, 4.68e-6); // default
	hw.vi->force_i(pin.qfvi_ch1_force_h, 0, 10.0e-3, -1, 6);        // default

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	
	

	hw.QFVI->initialize(alias.QFVI_2);
	hw.CBITS->initialize(alias.CBITS_23);
//////////end config 6////////////////////////////////////////////////////////////////

	return;

	/////////////////////////////////////////////////
ERROR_RET:

	ViChar err_buf[256];
	memset(err_buf, 0, 256);
	ViStatus status = theScope.get_last_error(err_buf, 255);
	hw.QFVI->initialize(alias.QFVI_2);

}
