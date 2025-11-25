//==============================================================================
// VSX_DPA.cpp (User function)
//
//	void VSX_DPA_user_init(test_function& func)
//	void VSX_DPA(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "VSX_DPA.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void VSX_DPA_user_init(test_function& func)
{
	VSX_DPA_params *ours;
	ours = (VSX_DPA_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void VSX_DPA(test_function& func)
{
	// The two lines below must be the first two in the function.
	VSX_DPA_params *ours;
	ours = (VSX_DPA_params *)func.params;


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

	msDouble meas_i_res(pin.vsx_force_ch1_a);
	msBool ready_status(pin.vsx_force_ch1_a);

	sprintf(info_board, "%s", "VXS");
	theScope.open_session();

	//hw.VXS->initialize(alias.VXS_4);
	hw.CBITS->initialize(alias.CBITS_23);
	hw.vi->disable_alarm_checking();
	hw.vi->clear_alarm_status();
	hw.vi->is_instrument_ready(pin.vsx_force_ch1_a, 3, ready_status);
	hw.relay->close(pin.cbits_1);			// close K1 relay 
	hw.vi->connect(pin.vsx_force_ch1_a);


	goto next_step;
	//next_step:


////FV_1250_Step_Resp_No_load_200Hz
	sprintf(file_name, "FV_1250_Step_Resp_No_load_200Hz");
	sprintf(set_filename, "C:\\DPA\\SETUP\\VXS_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\VXS_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

//	theScope.open_session();
	UF.Timer.Delay(5e-3);

	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-1);

	// Initial Condition
		hw.vi->set_bandwidth(pin.vsx_force_ch1_a, 200);
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 125);
		hw.vi->measure_current(pin.vsx_force_ch1_a, meas_i_res, 1e-3, 20e-6);
		UF.Timer.Delay(10e-3);
	// State_1
		hw.vi->force_v(pin.vsx_force_ch1_a, 1250, 1250);
		UF.Timer.Delay(10e-3);
	// State_2
		hw.vi->force_v(pin.vsx_force_ch1_a, 1150, 1250);
		UF.Timer.Delay(10e-3);
	// State_3
		hw.vi->force_v(pin.vsx_force_ch1_a, 1250, 1250);
		UF.Timer.Delay(10e-3);
	// State_4
		hw.vi->force_v(pin.vsx_force_ch1_a, 100, 1250);
		UF.Timer.Delay(20e-3);
	// State_5
		hw.vi->force_v(pin.vsx_force_ch1_a, 1100, 1250);
		UF.Timer.Delay(10e-3);
	// End Condition
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 1250);
		UF.Timer.Delay(40e-3);

	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);
	if (!theScope.hardcopy(png_filename))
		goto ERROR_RET;
	theScope.display_screen_text(1, "");

////FV_1250_Step_Resp_No_load_400Hz
	sprintf(file_name, "FV_1250_Step_Resp_No_load_400Hz");
	sprintf(set_filename, "C:\\DPA\\SETUP\\VXS_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\VXS_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	//theScope.open_session();
	UF.Timer.Delay(5e-3);

	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-1);

	// Initial Condition
		hw.vi->set_bandwidth(pin.vsx_force_ch1_a, 400);
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 125);
		hw.vi->measure_current(pin.vsx_force_ch1_a, meas_i_res, 1e-3, 20e-6);
		UF.Timer.Delay(10e-3);
	// State_1
		hw.vi->force_v(pin.vsx_force_ch1_a, 1250, 1250);
		UF.Timer.Delay(10e-3);
	// State_2
		hw.vi->force_v(pin.vsx_force_ch1_a, 1150, 1250);
		UF.Timer.Delay(10e-3);
	// State_3
		hw.vi->force_v(pin.vsx_force_ch1_a, 1250, 1250);
		UF.Timer.Delay(10e-3);
	// State_4
		hw.vi->force_v(pin.vsx_force_ch1_a, 100, 1250);
		UF.Timer.Delay(20e-3);
	// State_5
		hw.vi->force_v(pin.vsx_force_ch1_a, 1100, 1250);
		UF.Timer.Delay(10e-3);
	// End Condition
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 1250);
		UF.Timer.Delay(40e-3);
	
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);
	if (!theScope.hardcopy(png_filename))
		goto ERROR_RET;
	theScope.display_screen_text(1, "");

////FV_1250_Step_Resp_No_load_800Hz
	sprintf(file_name, "FV_1250_Step_Resp_No_load_800Hz");
	sprintf(set_filename, "C:\\DPA\\SETUP\\VXS_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\VXS_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	//theScope.open_session();
	UF.Timer.Delay(5e-3);

	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-1);

	// Initial Condition
		hw.vi->set_bandwidth(pin.vsx_force_ch1_a, 800);
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 125);
		hw.vi->measure_current(pin.vsx_force_ch1_a, meas_i_res, 1e-3, 20e-6);
		UF.Timer.Delay(10e-3);
	// State_1
		hw.vi->force_v(pin.vsx_force_ch1_a, 1250, 1250);
		UF.Timer.Delay(10e-3);
	// State_2
		hw.vi->force_v(pin.vsx_force_ch1_a, 1150, 1250);
		UF.Timer.Delay(10e-3);
	// State_3
		hw.vi->force_v(pin.vsx_force_ch1_a, 1250, 1250);
		UF.Timer.Delay(10e-3);
	// State_4
		hw.vi->force_v(pin.vsx_force_ch1_a, 100, 1250);
		UF.Timer.Delay(20e-3);
	// State_5
		hw.vi->force_v(pin.vsx_force_ch1_a, 1100, 1250);
		UF.Timer.Delay(10e-3);
	// End Condition
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 1250);
		UF.Timer.Delay(40e-3);

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);
	if (!theScope.hardcopy(png_filename))
		goto ERROR_RET;
	theScope.display_screen_text(1, "");

////FV_1250_Step_Resp_No_load_1600Hz
	sprintf(file_name, "FV_1250_Step_Resp_No_load_1600Hz");
	sprintf(set_filename, "C:\\DPA\\SETUP\\VXS_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\VXS_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	//theScope.open_session();
	UF.Timer.Delay(5e-3);

	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-1);

	// Initial Condition
		hw.vi->set_bandwidth(pin.vsx_force_ch1_a, 1600);
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 125);
		hw.vi->measure_current(pin.vsx_force_ch1_a, meas_i_res, 1e-3, 20e-6);
		UF.Timer.Delay(10e-3);
	// State_1
		hw.vi->force_v(pin.vsx_force_ch1_a, 1250, 1250);
		UF.Timer.Delay(10e-3);
	// State_2
		hw.vi->force_v(pin.vsx_force_ch1_a, 1150, 1250);
		UF.Timer.Delay(10e-3);
	// State_3
		hw.vi->force_v(pin.vsx_force_ch1_a, 1250, 1250);
		UF.Timer.Delay(10e-3);
	// State_4
		hw.vi->force_v(pin.vsx_force_ch1_a, 100, 1250);
		UF.Timer.Delay(20e-3);
	// State_5
		hw.vi->force_v(pin.vsx_force_ch1_a, 1100, 1250);
		UF.Timer.Delay(10e-3);
	// End Condition
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 1250);
		UF.Timer.Delay(40e-3);

	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);
	if (!theScope.hardcopy(png_filename))
		goto ERROR_RET;
	theScope.display_screen_text(1, "");




//next_step:
////FV_1350V_No_load_200Hz
	sprintf(file_name, "FV_1350V_No_load_200Hz");
	sprintf(set_filename, "C:\\DPA\\SETUP\\VXS_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\VXS_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	//theScope.open_session();
	UF.Timer.Delay(5e-3);

	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-1);

	// Initial Condition
		hw.vi->set_bandwidth(pin.vsx_force_ch1_a, 200);
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 125);
		hw.vi->measure_current(pin.vsx_force_ch1_a, meas_i_res, 1e-3, 20e-6);
		UF.Timer.Delay(10e-3);
	// State_1
		hw.vi->force_v(pin.vsx_force_ch1_a, 1350, 1250);
		UF.Timer.Delay(10e-3);
	// State_2
		hw.vi->force_v(pin.vsx_force_ch1_a, 1250, 1250);
		UF.Timer.Delay(10e-3);
	// State_3
		hw.vi->force_v(pin.vsx_force_ch1_a, 1350, 1250);
		UF.Timer.Delay(10e-3);
	// State_4
		hw.vi->force_v(pin.vsx_force_ch1_a, 100, 1250);
		UF.Timer.Delay(20e-3);
	// State_5
		hw.vi->force_v(pin.vsx_force_ch1_a, 1300, 1250);
		UF.Timer.Delay(10e-3);
	// End Condition
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 1250);
		UF.Timer.Delay(40e-3);

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);
	if (!theScope.hardcopy(png_filename))
		goto ERROR_RET;
	theScope.display_screen_text(1, "");

////FV_1350V_No_load_400Hz
	sprintf(file_name, "FV_1350V_No_load_400Hz");
	sprintf(set_filename, "C:\\DPA\\SETUP\\VXS_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\VXS_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	//theScope.open_session();
	UF.Timer.Delay(5e-3);

	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-1);

	// Initial Condition
		hw.vi->set_bandwidth(pin.vsx_force_ch1_a, 400);
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 125);
		hw.vi->measure_current(pin.vsx_force_ch1_a, meas_i_res, 1e-3, 20e-6);
		UF.Timer.Delay(10e-3);
	// State_1
		hw.vi->force_v(pin.vsx_force_ch1_a, 1350, 1250);
		UF.Timer.Delay(10e-3);
	// State_2
		hw.vi->force_v(pin.vsx_force_ch1_a, 1250, 1250);
		UF.Timer.Delay(10e-3);
	// State_3
		hw.vi->force_v(pin.vsx_force_ch1_a, 1350, 1250);
		UF.Timer.Delay(10e-3);
	// State_4
		hw.vi->force_v(pin.vsx_force_ch1_a, 100, 1250);
		UF.Timer.Delay(20e-3);
	// State_5
		hw.vi->force_v(pin.vsx_force_ch1_a, 1300, 1250);
		UF.Timer.Delay(10e-3);
	// End Condition
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 1250);
		UF.Timer.Delay(40e-3);

	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);
	if (!theScope.hardcopy(png_filename))
		goto ERROR_RET;
	theScope.display_screen_text(1, "");

////FV_1350V_No_load_800Hz
	sprintf(file_name, "FV_1350V_No_load_800Hz");
	sprintf(set_filename, "C:\\DPA\\SETUP\\VXS_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\VXS_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	//theScope.open_session();
	UF.Timer.Delay(5e-3);

	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-1);

	// Initial Condition
		hw.vi->set_bandwidth(pin.vsx_force_ch1_a, 800);
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 125);
		hw.vi->measure_current(pin.vsx_force_ch1_a, meas_i_res, 1e-3, 20e-6);
		UF.Timer.Delay(10e-3);
	// State_1
		hw.vi->force_v(pin.vsx_force_ch1_a, 1350, 1250);
		UF.Timer.Delay(10e-3);
	// State_2
		hw.vi->force_v(pin.vsx_force_ch1_a, 1250, 1250);
		UF.Timer.Delay(10e-3);
	// State_3
		hw.vi->force_v(pin.vsx_force_ch1_a, 1350, 1250);
		UF.Timer.Delay(10e-3);
	// State_4
		hw.vi->force_v(pin.vsx_force_ch1_a, 100, 1250);
		UF.Timer.Delay(20e-3);
	// State_5
		hw.vi->force_v(pin.vsx_force_ch1_a, 1300, 1250);
		UF.Timer.Delay(10e-3);
	// End Condition
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 1250);
		UF.Timer.Delay(40e-3);

	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);
	if (!theScope.hardcopy(png_filename))
		goto ERROR_RET;
	theScope.display_screen_text(1, "");

////FV_1350V_No_load_1600Hz
	sprintf(file_name, "FV_1350V_No_load_1600Hz");
	sprintf(set_filename, "C:\\DPA\\SETUP\\VXS_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\VXS_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	//theScope.open_session();
	UF.Timer.Delay(5e-3);

	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-1);

	// Initial Condition
		hw.vi->set_bandwidth(pin.vsx_force_ch1_a, 1600);
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 125);
		hw.vi->measure_current(pin.vsx_force_ch1_a, meas_i_res, 1e-3, 20e-6);
		UF.Timer.Delay(10e-3);
	// State_1
		hw.vi->force_v(pin.vsx_force_ch1_a, 1350, 1250);
		UF.Timer.Delay(10e-3);
	// State_2
		hw.vi->force_v(pin.vsx_force_ch1_a, 1250, 1250);
		UF.Timer.Delay(10e-3);
	// State_3
		hw.vi->force_v(pin.vsx_force_ch1_a, 1350, 1250);
		UF.Timer.Delay(10e-3);
	// State_4
		hw.vi->force_v(pin.vsx_force_ch1_a, 100, 1250);
		UF.Timer.Delay(20e-3);
	// State_5
		hw.vi->force_v(pin.vsx_force_ch1_a, 1300, 1250);
		UF.Timer.Delay(10e-3);
	// End Condition
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 1250);
		UF.Timer.Delay(40e-3);

	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);
	if (!theScope.hardcopy(png_filename))
		goto ERROR_RET;
	theScope.display_screen_text(1, "");




//next_step:
////FV_125_Range_No_load_200Hz
	sprintf(file_name, "FV_125_Range_No_load_200Hz");
	sprintf(set_filename, "C:\\DPA\\SETUP\\VXS_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\VXS_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	//theScope.open_session();
	UF.Timer.Delay(5e-3);

	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-1);

	// Initial Condition
		hw.vi->set_bandwidth(pin.vsx_force_ch1_a, 200);
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 125);
		hw.vi->measure_current(pin.vsx_force_ch1_a, meas_i_res, 1e-3, 20e-6);
		UF.Timer.Delay(10e-3);
	// State_1
		hw.vi->force_v(pin.vsx_force_ch1_a, 135, 125);
		UF.Timer.Delay(10e-3);
	// State_2
		hw.vi->force_v(pin.vsx_force_ch1_a, 125, 125);
		UF.Timer.Delay(10e-3);
	// State_3
		hw.vi->force_v(pin.vsx_force_ch1_a, 135, 125);
		UF.Timer.Delay(10e-3);
	// State_4
		hw.vi->force_v(pin.vsx_force_ch1_a, 10, 125);
		UF.Timer.Delay(20e-3);
	// State_5
		hw.vi->force_v(pin.vsx_force_ch1_a, 130, 125);
		UF.Timer.Delay(10e-3);
	// End Condition
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 125);
		UF.Timer.Delay(40e-3);

	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);
	if (!theScope.hardcopy(png_filename))
		goto ERROR_RET;
	theScope.display_screen_text(1, "");

////FV_125V_Range_No_load_400Hz
	sprintf(file_name, "FV_125_Range_No_load_400Hz");
	sprintf(set_filename, "C:\\DPA\\SETUP\\VXS_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\VXS_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	//theScope.open_session();
	UF.Timer.Delay(5e-3);

	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-1);

	// Initial Condition
		hw.vi->set_bandwidth(pin.vsx_force_ch1_a, 400);
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 125);
		hw.vi->measure_current(pin.vsx_force_ch1_a, meas_i_res, 1e-3, 20e-6);
		UF.Timer.Delay(10e-3);
	// State_1
		hw.vi->force_v(pin.vsx_force_ch1_a, 135, 125);
		UF.Timer.Delay(10e-3);
	// State_2
		hw.vi->force_v(pin.vsx_force_ch1_a, 125, 125);
		UF.Timer.Delay(10e-3);
	// State_3
		hw.vi->force_v(pin.vsx_force_ch1_a, 135, 125);
		UF.Timer.Delay(10e-3);
	// State_4
		hw.vi->force_v(pin.vsx_force_ch1_a, 10, 125);
		UF.Timer.Delay(20e-3);
	// State_5
		hw.vi->force_v(pin.vsx_force_ch1_a, 130, 125);
		UF.Timer.Delay(10e-3);
	// End Condition
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 125);
		UF.Timer.Delay(40e-3);

	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);
	if (!theScope.hardcopy(png_filename))
		goto ERROR_RET;
	theScope.display_screen_text(1, "");

////FV_125V_Range_No_load_800Hz
	sprintf(file_name, "FV_125_Range_No_load_800Hz");
	sprintf(set_filename, "C:\\DPA\\SETUP\\VXS_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\VXS_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	//theScope.open_session();
	UF.Timer.Delay(5e-3);

	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-1);

	// Initial Condition
		hw.vi->set_bandwidth(pin.vsx_force_ch1_a, 800);
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 125);
		hw.vi->measure_current(pin.vsx_force_ch1_a, meas_i_res, 1e-3, 20e-6);
		UF.Timer.Delay(10e-3);
	// State_1
		hw.vi->force_v(pin.vsx_force_ch1_a, 135, 125);
		UF.Timer.Delay(10e-3);
	// State_2
		hw.vi->force_v(pin.vsx_force_ch1_a, 125, 125);
		UF.Timer.Delay(10e-3);
	// State_3
		hw.vi->force_v(pin.vsx_force_ch1_a, 135, 125);
		UF.Timer.Delay(10e-3);
	// State_4
		hw.vi->force_v(pin.vsx_force_ch1_a, 10, 125);
		UF.Timer.Delay(20e-3);
	// State_5
		hw.vi->force_v(pin.vsx_force_ch1_a, 130, 125);
		UF.Timer.Delay(10e-3);
	// End Condition
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 125);
		UF.Timer.Delay(40e-3);

	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);
	if (!theScope.hardcopy(png_filename))
		goto ERROR_RET;
	theScope.display_screen_text(1, "");

////FV_125V_Range_No_load_1600Hz
	sprintf(file_name, "FV_125_Range_No_load_1600Hz");
	sprintf(set_filename, "C:\\DPA\\SETUP\\VXS_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\VXS_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	//theScope.open_session();
	UF.Timer.Delay(5e-3);

	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-1);

	// Initial Condition
		hw.vi->set_bandwidth(pin.vsx_force_ch1_a, 1600);
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 125);
		hw.vi->measure_current(pin.vsx_force_ch1_a, meas_i_res, 1e-3, 20e-6);
		UF.Timer.Delay(10e-3);
	// State_1
		hw.vi->force_v(pin.vsx_force_ch1_a, 135, 125);
		UF.Timer.Delay(10e-3);
	// State_2
		hw.vi->force_v(pin.vsx_force_ch1_a, 125, 125);
		UF.Timer.Delay(10e-3);
	// State_3
		hw.vi->force_v(pin.vsx_force_ch1_a, 135, 125);
		UF.Timer.Delay(10e-3);
	// State_4
		hw.vi->force_v(pin.vsx_force_ch1_a, 10, 125);
		UF.Timer.Delay(20e-3);
	// State_5
		hw.vi->force_v(pin.vsx_force_ch1_a, 130, 125);
		UF.Timer.Delay(10e-3);
	// End Condition
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 125);
		UF.Timer.Delay(40e-3);

	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);
	if (!theScope.hardcopy(png_filename))
		goto ERROR_RET;
	theScope.display_screen_text(1, "");




//next_step:
//FV_25V_10mA_Range_Dyn_5mA_10mA_1600Hz
	sprintf(file_name, "FV_25V_10mA_Range_Dyn_5mA_10mA_1600Hz");
	sprintf(set_filename, "C:\\DPA\\SETUP\\VXS_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\VXS_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	//theScope.open_session();
	UF.Timer.Delay(5e-3);

	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(1);

	// Initial Condition
		//hw.relay->close(pin.cbits_29);	// red path
		hw.relay->close(pin.cbits_11);		// green path
		hw.relay->close(pin.cbits_30);		// green path
		hw.relay->close(pin.cbits_31);
		hw.relay->close(pin.cbits_47);
		hw.relay->close(pin.cbits_48);
		hw.vi->connect(pin.dvi_force_ch1);
		hw.vi->connect(pin.dvi_sense_ch1);
		hw.vi->set_bandwidth(pin.vsx_force_ch1_a, 200);
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 125);
		hw.vi->measure_current(pin.vsx_force_ch1_a, meas_i_res, 2e-3, 20e-6);
		set_edvt_lb_isink(0);
		UF.Timer.Delay(10e-3);
	// State_1
		hw.vi->set_bandwidth(pin.vsx_force_ch1_a, 1600);
		hw.vi->force_v(pin.vsx_force_ch1_a, 25, 125);
		hw.vi->measure_current(pin.vsx_force_ch1_a, meas_i_res, 2e-3, 10e-3);
		set_edvt_lb_isink(0);
		UF.Timer.Delay(5e-3);
	// State_2
		set_edvt_lb_isink(5e-3);
		UF.Timer.Delay(10e-3);
	// State_3
		set_edvt_lb_isink(0);
		UF.Timer.Delay(5e-3);
	// State_4
		set_edvt_lb_isink(10e-3);
		//hw.vi->measure_current(pin.vsx_force_ch1_a, meas_i_res, 2e-3, 10e-3);
		UF.Timer.Delay(10e-3);
	// State_5
		set_edvt_lb_isink(0e-3);
		UF.Timer.Delay(5e-3);
	// End Condition
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 125);
		UF.Timer.Delay(5e-3);

	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);
	if (!theScope.hardcopy(png_filename))
		goto ERROR_RET;
	theScope.display_screen_text(1, "");

////FV_25V_10mA_Range_Dyn_15mA_20mA_1600Hz
	sprintf(file_name, "FV_25V_10mA_Range_Dyn_15mA_20mA_1600Hz");
	sprintf(set_filename, "C:\\DPA\\SETUP\\VXS_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\VXS_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	//theScope.open_session();
	UF.Timer.Delay(5e-3);

	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(1);

	// Initial Condition
		hw.vi->set_bandwidth(pin.vsx_force_ch1_a, 200);
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 125);
		hw.vi->measure_current(pin.vsx_force_ch1_a, meas_i_res, 1e-3, 20e-6);
		set_edvt_lb_isink(0);
		UF.Timer.Delay(10e-3);
	// State_1
		hw.vi->set_bandwidth(pin.vsx_force_ch1_a, 1600);
		hw.vi->force_v(pin.vsx_force_ch1_a, 25, 125);
		hw.vi->measure_current(pin.vsx_force_ch1_a, meas_i_res, 2e-3, 10e-3);
		set_edvt_lb_isink(0);
		UF.Timer.Delay(5e-3);
	// State_2
		set_edvt_lb_isink(15e-3);
		UF.Timer.Delay(10e-3);
	// State_3
		set_edvt_lb_isink(0);
		UF.Timer.Delay(5e-3);
	// State_4
		set_edvt_lb_isink(20e-3);
		UF.Timer.Delay(10e-3);
	// State_5
		set_edvt_lb_isink(0e-3);
		UF.Timer.Delay(5e-3);
	// End Condition
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 125);
		UF.Timer.Delay(5e-3);

	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);
	if (!theScope.hardcopy(png_filename))
		goto ERROR_RET;
	theScope.display_screen_text(1, "");

////FV_25V_10mA_Range_Dyn_25mA_30mA_1600Hz
	sprintf(file_name, "FV_25V_10mA_Range_Dyn_25mA_30mA_1600Hz");
	sprintf(set_filename, "C:\\DPA\\SETUP\\VXS_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\VXS_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	//theScope.open_session();
	UF.Timer.Delay(5e-3);

	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(1);

	// Initial Condition
		hw.vi->set_bandwidth(pin.vsx_force_ch1_a, 200);
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 125);
		hw.vi->measure_current(pin.vsx_force_ch1_a, meas_i_res, 1e-3, 20e-6);
		set_edvt_lb_isink(0);
		UF.Timer.Delay(10e-3);
	// State_1
		hw.vi->set_bandwidth(pin.vsx_force_ch1_a, 1600);
		hw.vi->force_v(pin.vsx_force_ch1_a, 25, 125);
		hw.vi->measure_current(pin.vsx_force_ch1_a, meas_i_res, 2e-3, 10e-3);
		set_edvt_lb_isink(0);
		UF.Timer.Delay(5e-3);
	// State_2
		set_edvt_lb_isink(25e-3);
		UF.Timer.Delay(10e-3);
	// State_3
		set_edvt_lb_isink(0);
		UF.Timer.Delay(5e-3);
	// State_3
		set_edvt_lb_isink(30e-3);
		UF.Timer.Delay(10e-3);
	// State_4
		set_edvt_lb_isink(0e-3);
		UF.Timer.Delay(5e-3);
	// End Condition
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 125);
		UF.Timer.Delay(5e-3);

	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);
	if (!theScope.hardcopy(png_filename))
		goto ERROR_RET;
	theScope.display_screen_text(1, "");

////FV_25V_10mA_Range_Dyn_35mA_40mA_1600Hz
	sprintf(file_name, "FV_25V_10mA_Range_Dyn_35mA_40mA_1600Hz");
	sprintf(set_filename, "C:\\DPA\\SETUP\\VXS_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\VXS_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	//theScope.open_session();
	UF.Timer.Delay(5e-3);

	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(1);

	// Initial Condition
		hw.vi->set_bandwidth(pin.vsx_force_ch1_a, 200);
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 125);
		hw.vi->measure_current(pin.vsx_force_ch1_a, meas_i_res, 1e-3, 20e-6);
		set_edvt_lb_isink(0);
		UF.Timer.Delay(10e-3);
	// State_1
		hw.vi->set_bandwidth(pin.vsx_force_ch1_a, 1600);
		hw.vi->force_v(pin.vsx_force_ch1_a, 25, 125);
		hw.vi->measure_current(pin.vsx_force_ch1_a, meas_i_res, 2e-3, 10e-3);
		set_edvt_lb_isink(0);
		UF.Timer.Delay(5e-3);
	// State_2
		set_edvt_lb_isink(35e-3);
		UF.Timer.Delay(10e-3);
	// State_3
		set_edvt_lb_isink(0);
		UF.Timer.Delay(5e-3);
	// State_4
		set_edvt_lb_isink(40e-3);
		UF.Timer.Delay(10e-3);
	// State_5
		set_edvt_lb_isink(0e-3);
		UF.Timer.Delay(5e-3);
	// End Condition
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 125);
		UF.Timer.Delay(5e-3);

	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);
	if (!theScope.hardcopy(png_filename))
		goto ERROR_RET;
	theScope.display_screen_text(1, "");

		//hw.relay->close(pin.cbits_29);	// red path
		hw.relay->open(pin.cbits_11);		// green path
		hw.relay->open(pin.cbits_30);		// green path
		hw.relay->open(pin.cbits_31);
		hw.relay->open(pin.cbits_47);
		hw.relay->open(pin.cbits_48);



//next_step:
//FV_1200V_10mA_Range_Dyn_5mA_10mA_1600Hz
	sprintf(file_name, "FV_1200V_10mA_Range_Dyn_5mA_10mA_1600Hz");
	sprintf(set_filename, "C:\\DPA\\SETUP\\VXS_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\VXS_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	//theScope.open_session();
	UF.Timer.Delay(5e-3);

	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(1);

	// Initial Condition
		//hw.relay->close(pin.cbits_29);	// red path
		hw.relay->close(pin.cbits_11);		// green path
		hw.relay->close(pin.cbits_30);		// green path
		hw.relay->close(pin.cbits_31);
		hw.relay->close(pin.cbits_47);
		hw.relay->close(pin.cbits_48);
		hw.vi->set_bandwidth(pin.vsx_force_ch1_a, 200);
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 125);
		hw.vi->measure_current(pin.vsx_force_ch1_a, meas_i_res, 1e-3, 20e-6);
		set_edvt_lb_isink(0);
		UF.Timer.Delay(10e-3);
	// State_1
		hw.vi->set_bandwidth(pin.vsx_force_ch1_a, 1600);
		hw.vi->force_v(pin.vsx_force_ch1_a, 1200, 1250);
		hw.vi->measure_current(pin.vsx_force_ch1_a, meas_i_res, 2e-3, 10e-3);
		set_edvt_lb_isink(0);
		UF.Timer.Delay(5e-3);
	// State_2
		set_edvt_lb_isink(5e-3);
		UF.Timer.Delay(10e-3);
	// State_3
		set_edvt_lb_isink(0);
		UF.Timer.Delay(5e-3);
	// State_4
		set_edvt_lb_isink(10e-3);
		UF.Timer.Delay(10e-3);
	// State_5
		set_edvt_lb_isink(0e-3);
		UF.Timer.Delay(5e-3);
	// End Condition
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 1250);
		UF.Timer.Delay(5e-3);

	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);
	if (!theScope.hardcopy(png_filename))
		goto ERROR_RET;
	theScope.display_screen_text(1, "");

////FV_1200V_10mA_Range_Dyn_15mA_20mA_1600Hz
	sprintf(file_name, "FV_1200V_10mA_Range_Dyn_15mA_20mA_1600Hz");
	sprintf(set_filename, "C:\\DPA\\SETUP\\VXS_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\VXS_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	//theScope.open_session();
	UF.Timer.Delay(5e-3);

	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(1);

	// Initial Condition
		hw.vi->set_bandwidth(pin.vsx_force_ch1_a, 200);
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 125);
		hw.vi->measure_current(pin.vsx_force_ch1_a, meas_i_res, 1e-3, 20e-6);
		set_edvt_lb_isink(0);
		UF.Timer.Delay(10e-3);
	// State_1
		hw.vi->set_bandwidth(pin.vsx_force_ch1_a, 1600);
		hw.vi->force_v(pin.vsx_force_ch1_a, 1200, 1250);
		hw.vi->measure_current(pin.vsx_force_ch1_a, meas_i_res, 2e-3, 10e-3);
		set_edvt_lb_isink(0);
		UF.Timer.Delay(5e-3);
	// State_2
		set_edvt_lb_isink(15e-3);
		UF.Timer.Delay(10e-3);
	// State_3
		set_edvt_lb_isink(0);
		UF.Timer.Delay(5e-3);
	// State_4
		set_edvt_lb_isink(20e-3);
		UF.Timer.Delay(10e-3);
	// State_5
		set_edvt_lb_isink(0e-3);
		UF.Timer.Delay(5e-3);
	// End Condition
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 1250);
		UF.Timer.Delay(5e-3);

	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);
	if (!theScope.hardcopy(png_filename))
		goto ERROR_RET;
	theScope.display_screen_text(1, "");

////FV_1200V_10mA_Range_Dyn_25mA_30mA_1600Hz
	sprintf(file_name, "FV_1200V_10mA_Range_Dyn_25mA_30mA_1600Hz");
	sprintf(set_filename, "C:\\DPA\\SETUP\\VXS_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\VXS_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	//theScope.open_session();
	UF.Timer.Delay(5e-3);

	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(1);

	// Initial Condition
		hw.vi->set_bandwidth(pin.vsx_force_ch1_a, 200);
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 125);
		hw.vi->measure_current(pin.vsx_force_ch1_a, meas_i_res, 1e-3, 20e-6);
		set_edvt_lb_isink(0);
		UF.Timer.Delay(10e-3);
	// State_1
		hw.vi->set_bandwidth(pin.vsx_force_ch1_a, 1600);
		hw.vi->force_v(pin.vsx_force_ch1_a, 1200, 1250);
		hw.vi->measure_current(pin.vsx_force_ch1_a, meas_i_res, 2e-3, 10e-3);
		set_edvt_lb_isink(0);
		UF.Timer.Delay(5e-3);
	// State_2
		set_edvt_lb_isink(25e-3);
		UF.Timer.Delay(10e-3);
	// State_3
		set_edvt_lb_isink(0);
		UF.Timer.Delay(5e-3);
	// State_3
		set_edvt_lb_isink(30e-3);
		UF.Timer.Delay(10e-3);
	// State_4
		set_edvt_lb_isink(0e-3);
		UF.Timer.Delay(5e-3);
	// End Condition
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 1250);
		UF.Timer.Delay(5e-3);

	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);
	if (!theScope.hardcopy(png_filename))
		goto ERROR_RET;
	theScope.display_screen_text(1, "");

////FV_1200V_10mA_Range_Dyn_35mA_40mA_1600Hz
	sprintf(file_name, "FV_1200V_10mA_Range_Dyn_35mA_40mA_1600Hz");
	sprintf(set_filename, "C:\\DPA\\SETUP\\VXS_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\VXS_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	//theScope.open_session();
	UF.Timer.Delay(5e-3);

	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(1);

	// Initial Condition
		hw.vi->set_bandwidth(pin.vsx_force_ch1_a, 200);
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 125);
		hw.vi->measure_current(pin.vsx_force_ch1_a, meas_i_res, 1e-3, 20e-6);
		set_edvt_lb_isink(0);
		UF.Timer.Delay(10e-3);
	// State_1
		hw.vi->set_bandwidth(pin.vsx_force_ch1_a, 1600);
		hw.vi->force_v(pin.vsx_force_ch1_a, 1200, 1250);
		hw.vi->measure_current(pin.vsx_force_ch1_a, meas_i_res, 2e-3, 10e-3);
		set_edvt_lb_isink(0);
		UF.Timer.Delay(5e-3);
	// State_2
		set_edvt_lb_isink(35e-3);
		UF.Timer.Delay(10e-3);
	// State_3
		set_edvt_lb_isink(0);
		//hw.vi->measure_current(pin.vsx_force_ch1_a, meas_i_res, 100e-6, 10e-3);
		UF.Timer.Delay(5e-3);
	// State_4
		set_edvt_lb_isink(40e-3);
		UF.Timer.Delay(10e-3);
	// State_5
		set_edvt_lb_isink(0e-3);
		UF.Timer.Delay(5e-3);
	// End Condition
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 1250);
		UF.Timer.Delay(5e-3);

	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);
	if (!theScope.hardcopy(png_filename))
		goto ERROR_RET;
	theScope.display_screen_text(1, "");





//next_step:
//FV_200uA_Range_Dyn_190uA_10mA_1600Hz
	sprintf(file_name, "FV_200uA_Range_Dyn_190uA_10mA_1600Hz");
	sprintf(set_filename, "C:\\DPA\\SETUP\\VXS_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\VXS_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	//theScope.open_session();
	UF.Timer.Delay(5e-3);

	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(1);

	// Initial Condition
		hw.vi->set_bandwidth(pin.vsx_force_ch1_a, 200);
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 125);
		hw.vi->measure_current(pin.vsx_force_ch1_a, meas_i_res, 1e-3, 20e-6);
		set_edvt_lb_isink(0);
		UF.Timer.Delay(10e-3);
	// State_1
		hw.vi->set_bandwidth(pin.vsx_force_ch1_a, 1600);
		hw.vi->force_v(pin.vsx_force_ch1_a, 25, 125);
		hw.vi->measure_current(pin.vsx_force_ch1_a, meas_i_res, 2e-3, 200e-6);
		set_edvt_lb_isink(0);
		UF.Timer.Delay(5e-3);
	// State_2
		set_edvt_lb_isink(190e-6);
		UF.Timer.Delay(5e-3);
	// State_3
		set_edvt_lb_isink(0);
		UF.Timer.Delay(5e-3);
	// State_4
		set_edvt_lb_isink(10e-3);
		UF.Timer.Delay(5e-3);
	// State_5
		set_edvt_lb_isink(0e-3);
		UF.Timer.Delay(5e-3);
	// End Condition
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 125);
		UF.Timer.Delay(5e-3);

	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);
	if (!theScope.hardcopy(png_filename))
		goto ERROR_RET;
	theScope.display_screen_text(1, "");

		//hw.relay->open(pin.cbits_29);		// red path
		hw.relay->open(pin.cbits_11);		// green path
		hw.relay->open(pin.cbits_30);		// green path
		hw.relay->open(pin.cbits_31);
		hw.relay->open(pin.cbits_47);
		hw.relay->open(pin.cbits_48);
		hw.vi->disconnect(pin.dvi_force_ch1);
		hw.vi->disconnect(pin.dvi_sense_ch1);



next_step:
//FV_FVRange_Change_200Hz
	sprintf(file_name, "FV_FVRange_Change_200Hz");
	sprintf(set_filename, "C:\\DPA\\SETUP\\VXS_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\VXS_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	//theScope.open_session();
	UF.Timer.Delay(5e-3);

	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(5e-3);

	// Initial Condition
		hw.vi->set_bandwidth(pin.vsx_force_ch1_a, 200);
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 125);
		hw.vi->measure_current(pin.vsx_force_ch1_a, meas_i_res, 2e-3, 20e-6);
		UF.Timer.Delay(10e-3);
	// State_1
		hw.vi->force_v(pin.vsx_force_ch1_a, 124, 125);
		UF.Timer.Delay(10e-3);
	// State_2
		hw.vi->force_v(pin.vsx_force_ch1_a, 126, 1250);
		UF.Timer.Delay(5e-3);
	// State_3
		hw.vi->force_v(pin.vsx_force_ch1_a, 124, 125);
		UF.Timer.Delay(5e-3);
	// State_4
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 125);
		UF.Timer.Delay(5e-3);
	// State_5
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 125);
		UF.Timer.Delay(5e-3);
	// End Condition
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 125);
		UF.Timer.Delay(5e-3);

	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);
	if (!theScope.hardcopy(png_filename))
		goto ERROR_RET;
	theScope.display_screen_text(1, "");

//FV_FVRange_Change_400Hz
	sprintf(file_name, "FV_FVRange_Change_400Hz");
	sprintf(set_filename, "C:\\DPA\\SETUP\\VXS_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\VXS_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	//theScope.open_session();
	UF.Timer.Delay(5e-3);

	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(1);

	// Initial Condition
		hw.vi->set_bandwidth(pin.vsx_force_ch1_a, 400);
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 125);
		hw.vi->measure_current(pin.vsx_force_ch1_a, meas_i_res, 2e-3, 20e-6);
		UF.Timer.Delay(10e-3);
	// State_1
		hw.vi->force_v(pin.vsx_force_ch1_a, 124, 125);
		UF.Timer.Delay(10e-3);
	// State_2
		hw.vi->force_v(pin.vsx_force_ch1_a, 126, 1250);
		UF.Timer.Delay(5e-3);
	// State_3
		hw.vi->force_v(pin.vsx_force_ch1_a, 124, 125);
		UF.Timer.Delay(5e-3);
	// State_4
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 125);
		UF.Timer.Delay(5e-3);
	// State_5
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 125);
		UF.Timer.Delay(5e-3);
	// End Condition
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 125);
		UF.Timer.Delay(5e-3);

	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);
	if (!theScope.hardcopy(png_filename))
		goto ERROR_RET;
	theScope.display_screen_text(1, "");

//FV_FVRange_Change_800Hz
	sprintf(file_name, "FV_FVRange_Change_800Hz");
	sprintf(set_filename, "C:\\DPA\\SETUP\\VXS_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\VXS_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	//theScope.open_session();
	UF.Timer.Delay(5e-3);

	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(1);

	// Initial Condition
		hw.vi->set_bandwidth(pin.vsx_force_ch1_a, 800);
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 125);
		hw.vi->measure_current(pin.vsx_force_ch1_a, meas_i_res, 2e-3, 20e-6);
		UF.Timer.Delay(10e-3);
	// State_1
		hw.vi->force_v(pin.vsx_force_ch1_a, 124, 125);
		UF.Timer.Delay(10e-3);
	// State_2
		hw.vi->force_v(pin.vsx_force_ch1_a, 126, 1250);
		UF.Timer.Delay(5e-3);
	// State_3
		hw.vi->force_v(pin.vsx_force_ch1_a, 124, 125);
		UF.Timer.Delay(5e-3);
	// State_4
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 125);
		UF.Timer.Delay(5e-3);
	// State_5
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 125);
		UF.Timer.Delay(5e-3);
	// End Condition
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 125);
		UF.Timer.Delay(5e-3);

	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);
	if (!theScope.hardcopy(png_filename))
		goto ERROR_RET;
	theScope.display_screen_text(1, "");

//FV_FVRange_Change_1600Hz
	sprintf(file_name, "FV_FVRange_Change_1600Hz");
	sprintf(set_filename, "C:\\DPA\\SETUP\\VXS_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\VXS_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	//theScope.open_session();
	UF.Timer.Delay(5e-3);

	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(1);

	// Initial Condition
		hw.vi->set_bandwidth(pin.vsx_force_ch1_a, 1600);
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 125);
		hw.vi->measure_current(pin.vsx_force_ch1_a, meas_i_res, 2e-3, 20e-6);
		UF.Timer.Delay(10e-3);
	// State_1
		hw.vi->force_v(pin.vsx_force_ch1_a, 124, 125);
		UF.Timer.Delay(10e-3);
	// State_2
		hw.vi->force_v(pin.vsx_force_ch1_a, 126, 1250);
		UF.Timer.Delay(5e-3);
	// State_3
		hw.vi->force_v(pin.vsx_force_ch1_a, 124, 125);
		UF.Timer.Delay(5e-3);
	// State_4
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 125);
		UF.Timer.Delay(5e-3);
	// State_5
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 125);
		UF.Timer.Delay(5e-3);
	// End Condition
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 125);
		UF.Timer.Delay(5e-3);

	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);
	if (!theScope.hardcopy(png_filename))
		goto ERROR_RET;
	theScope.display_screen_text(1, "");





//next_step:
//I_DutyCycle_Test_6mA
	sprintf(file_name, "I_DutyCycle_Test_6mA");
	sprintf(set_filename, "C:\\DPA\\SETUP\\VXS_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\VXS_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	//theScope.open_session();
	UF.Timer.Delay(5e-3);

	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(1);

	// Initial Condition
		hw.vi->set_bandwidth(pin.vsx_force_ch1_a, 200);
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 125);
		hw.vi->measure_current(pin.vsx_force_ch1_a, meas_i_res, 2e-3, 20e-6);
		hw.relay->close(pin.cbits_29);
		hw.relay->close(pin.cbits_31);
		hw.relay->close(pin.cbits_47);
		hw.relay->close(pin.cbits_48);
		hw.vi->connect(pin.dvi_force_ch1);
		hw.vi->connect(pin.dvi_sense_ch1);
		set_edvt_lb_isink(0);
		UF.Timer.Delay(10e-3);
	// State_1
		hw.vi->force_v(pin.vsx_force_ch1_a, 100, 125);
		set_edvt_lb_isink(0);
		UF.Timer.Delay(5e-3);
	// State_2
		set_edvt_lb_isink(6e-3);
		UF.Timer.Delay(5e-3);
	// State_3
		set_edvt_lb_isink(6e-3);
		UF.Timer.Delay(2);//UF.Timer.Delay(5e-3);
	// State_4
		//set_edvt_lb_isink(6e-3);
		//UF.Timer.Delay(5e-3);
	// State_5
		//set_edvt_lb_isink(6e-3);
		//UF.Timer.Delay(5e-3);
	// End Condition
		set_edvt_lb_isink(0);
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 125);
		UF.Timer.Delay(1);
		hw.vi->clear_alarm_status();
		hw.vi->is_instrument_ready(pin.vsx_force_ch1_a, 3, ready_status);
		UF.Timer.Delay(5e-3);

		UF.Timer.Delay(5);
		if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);
	if (!theScope.hardcopy(png_filename))
		goto ERROR_RET;
	theScope.display_screen_text(1, "");

////I_DutyCycle_Test_15mA
	sprintf(file_name, "I_DutyCycle_Test_15mA");
	sprintf(set_filename, "C:\\DPA\\SETUP\\VXS_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\VXS_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	//theScope.open_session();
	UF.Timer.Delay(5e-3);

	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(1);

	// Initial Condition
		hw.vi->set_bandwidth(pin.vsx_force_ch1_a, 200);
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 125);
		hw.vi->measure_current(pin.vsx_force_ch1_a, meas_i_res, 2e-3, 20e-6);
		//set_edvt_lb_isink(0);
		UF.Timer.Delay(10e-3);
	// State_1
		set_edvt_lb_isink(0);
		hw.vi->force_v(pin.vsx_force_ch1_a, 100, 125);
		UF.Timer.Delay(5e-3);
	// State_2
		set_edvt_lb_isink(15e-3);
		UF.Timer.Delay(5e-3);
	// State_3
		set_edvt_lb_isink(15e-3);
		UF.Timer.Delay(2);
	// State_4
		//set_edvt_lb_isink(15e-3);
		//UF.Timer.Delay(5e-3);
	// State_5
		//set_edvt_lb_isink(0e-3);
		//UF.Timer.Delay(5e-3);
	// End Condition
		set_edvt_lb_isink(0);
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 125);
		UF.Timer.Delay(1);
		hw.vi->clear_alarm_status();
		hw.vi->is_instrument_ready(pin.vsx_force_ch1_a, 3, ready_status);
		UF.Timer.Delay(5e-3);

		UF.Timer.Delay(6);
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);
	if (!theScope.hardcopy(png_filename))
		goto ERROR_RET;
	theScope.display_screen_text(1, "");

		hw.relay->open(pin.cbits_29);
		hw.relay->open(pin.cbits_31);
		hw.relay->open(pin.cbits_47);
		hw.relay->open(pin.cbits_47);
		hw.vi->disconnect(pin.dvi_force_ch1);
		hw.vi->disconnect(pin.dvi_sense_ch1);




//next_step:
//FV_1250_Step_Resp_Cap_Load_330pF
	sprintf(file_name, "FV_1250_Step_Resp_Cap_Load_330pF");
	sprintf(set_filename, "C:\\DPA\\SETUP\\VXS_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\VXS_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	//theScope.open_session();
	UF.Timer.Delay(5e-3);

	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(1);

	// Initial Condition
		hw.relay->close(pin.cbits_42);			// connect C-load pull down switch
		hw.relay->close(pin.cbits_38);			// connect 330pF load
		hw.vi->set_bandwidth(pin.vsx_force_ch1_a, 200);
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 125);
		hw.vi->measure_current(pin.vsx_force_ch1_a, meas_i_res, 2e-3, 20e-6);
		UF.Timer.Delay(10e-3);
	// State_1
		hw.vi->set_bandwidth(pin.vsx_force_ch1_a, 1600);
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 1250);
		UF.Timer.Delay(10e-3);
	// State_2
		hw.vi->force_v(pin.vsx_force_ch1_a, 1250, 1250);
		UF.Timer.Delay(10e-3);
	// State_3
		hw.vi->force_v(pin.vsx_force_ch1_a, 1150, 1250);
		UF.Timer.Delay(10e-3);
	// State_4
		hw.vi->force_v(pin.vsx_force_ch1_a, 100, 1250);
		UF.Timer.Delay(20e-3);
	// State_5
		hw.vi->force_v(pin.vsx_force_ch1_a, 1150, 1250);
		UF.Timer.Delay(10e-3);
	// End Condition
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 125);
		UF.Timer.Delay(40e-3);

	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);
	if (!theScope.hardcopy(png_filename))
		goto ERROR_RET;
	theScope.display_screen_text(1, "");

	hw.relay->open(pin.cbits_38);		// disconnect 330pF load

//FV_1250_Step_Resp_Cap_Load_4700pF
	sprintf(file_name, "FV_1250_Step_Resp_Cap_Load_4700pF");
	sprintf(set_filename, "C:\\DPA\\SETUP\\VXS_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\VXS_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	//theScope.open_session();
	UF.Timer.Delay(5e-3);

	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(1);

	// Initial Condition
		hw.relay->close(pin.cbits_39);			// connect 4700pF load
		hw.vi->set_bandwidth(pin.vsx_force_ch1_a, 200);
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 125);
		hw.vi->measure_current(pin.vsx_force_ch1_a, meas_i_res, 2e-3, 20e-6);
		UF.Timer.Delay(10e-3);
	// State_1
		hw.vi->set_bandwidth(pin.vsx_force_ch1_a, 1600);
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 1250);
		UF.Timer.Delay(10e-3);
	// State_2
		hw.vi->force_v(pin.vsx_force_ch1_a, 1250, 1250);
		UF.Timer.Delay(10e-3);
	// State_3
		hw.vi->force_v(pin.vsx_force_ch1_a, 1150, 1250);
		UF.Timer.Delay(10e-3);
	// State_4
		hw.vi->force_v(pin.vsx_force_ch1_a, 100, 1250);
		UF.Timer.Delay(30e-3);
	// State_5
		hw.vi->force_v(pin.vsx_force_ch1_a, 1150, 1250);
		UF.Timer.Delay(10e-3);
	// End Condition
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 125);
		UF.Timer.Delay(40e-3);

	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);
	if (!theScope.hardcopy(png_filename))
		goto ERROR_RET;
	theScope.display_screen_text(1, "");

	hw.relay->open(pin.cbits_39);		// disconnect 4700pF load

//FV_1250_Step_Resp_Cap_Load_0.1uF
	sprintf(file_name, "FV_1250_Step_Resp_Cap_Load_0.1uF");
	sprintf(set_filename, "C:\\DPA\\SETUP\\VXS_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\VXS_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	//theScope.open_session();
	UF.Timer.Delay(5e-3);

	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(1);

	// Initial Condition
		hw.relay->close(pin.cbits_40);			// connect 0.1uF load
		hw.vi->set_bandwidth(pin.vsx_force_ch1_a, 200);
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 125);
		hw.vi->measure_current(pin.vsx_force_ch1_a, meas_i_res, 2e-3, 20e-6);
		UF.Timer.Delay(10e-3);
	// State_1
		hw.vi->set_bandwidth(pin.vsx_force_ch1_a, 1600);
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 1250);
		UF.Timer.Delay(10e-3);
	// State_2
		hw.vi->force_v(pin.vsx_force_ch1_a, 1250, 1250);
		UF.Timer.Delay(20e-3);
	// State_3
		hw.vi->force_v(pin.vsx_force_ch1_a, 1150, 1250);
		UF.Timer.Delay(10e-3);
	// State_4
		hw.vi->force_v(pin.vsx_force_ch1_a, 100, 1250);
		UF.Timer.Delay(50e-3);
	// State_5
		hw.vi->force_v(pin.vsx_force_ch1_a, 1150, 1250);
		UF.Timer.Delay(20e-3);
	// End Condition
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 125);
		UF.Timer.Delay(500e-3);

	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);
	if (!theScope.hardcopy(png_filename))
		goto ERROR_RET;
	theScope.display_screen_text(1, "");

	hw.relay->open(pin.cbits_40);			// disconnect 4700pF load
	hw.relay->open(pin.cbits_42);			// disconnect C-load pull down switch




//next_step:
//Short_Circuit_Step_Resp_330pF
	sprintf(file_name, "Short_Circuit_Step_Resp_330pF");
	sprintf(set_filename, "C:\\DPA\\SETUP\\VXS_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\VXS_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	//theScope.open_session();
	UF.Timer.Delay(5e-3);

	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(1);

	// Initial Condition
		hw.relay->close(pin.cbits_56);
		hw.relay->close(pin.cbits_58);
		hw.vi->set_bandwidth(pin.vsx_force_ch1_a, 200);
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 125);
		hw.vi->measure_current(pin.vsx_force_ch1_a, meas_i_res, 2e-3, 20e-6);
		UF.Timer.Delay(10e-3);
	// State_1
		hw.vi->set_bandwidth(pin.vsx_force_ch1_a, 800);
		hw.relay->close(pin.cbits_38);			// connect 330pF load
		UF.Timer.Delay(1e-3);
	// State_2
		hw.vi->force_v(pin.vsx_force_ch1_a, 1200, 1250);
		UF.Timer.Delay(10e-3);
	// State_3
		hw.relay->open(pin.cbits_58);
		UF.Timer.Delay(10e-3);
	// State_4
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 1250);
		hw.vi->measure_current(pin.vsx_force_ch1_a, meas_i_res, 30e-3, 20e-6);
		UF.Timer.Delay(30e-3);
	// State_5
		hw.relay->open(pin.cbits_38);
		hw.relay->open(pin.cbits_56);
		hw.relay->open(pin.cbits_58);
		UF.Timer.Delay(5e-3);
	// End Condition
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 1250);
		UF.Timer.Delay(5e-3);

	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);
	if (!theScope.hardcopy(png_filename))
		goto ERROR_RET;
	theScope.display_screen_text(1, "");

//Short_Circuit_Step_Resp_4700pF
	sprintf(file_name, "Short_Circuit_Step_Resp_4700pF");
	sprintf(set_filename, "C:\\DPA\\SETUP\\VXS_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\VXS_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	//theScope.open_session();
	UF.Timer.Delay(5e-3);

	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	UF.Timer.Delay(1);

	// Initial Condition
		hw.relay->close(pin.cbits_56);
		hw.relay->close(pin.cbits_58);
		hw.vi->set_bandwidth(pin.vsx_force_ch1_a, 200);
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 125);
		hw.vi->measure_current(pin.vsx_force_ch1_a, meas_i_res, 2e-3, 20e-6);
		UF.Timer.Delay(10e-3);
	// State_1
		hw.vi->set_bandwidth(pin.vsx_force_ch1_a, 800);
		hw.relay->close(pin.cbits_39);			// connect 4700pF load
		UF.Timer.Delay(10e-3);
	// State_2
		hw.vi->force_v(pin.vsx_force_ch1_a, 1200, 1250);
		UF.Timer.Delay(10e-3);
	// State_3
		hw.relay->open(pin.cbits_58);
		UF.Timer.Delay(10e-3);
	// State_4
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 1250);
		hw.vi->measure_current(pin.vsx_force_ch1_a, meas_i_res, 30e-3, 20e-6);
		UF.Timer.Delay(30e-3);
	// State_5
		hw.relay->open(pin.cbits_39);
		hw.relay->open(pin.cbits_56);
		hw.relay->open(pin.cbits_58);
		UF.Timer.Delay(5e-3);
	// End Condition
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 1250);
		UF.Timer.Delay(5e-3);

	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);
	if (!theScope.hardcopy(png_filename))
		goto ERROR_RET;
	theScope.display_screen_text(1, "");

//Short_Circuit_Step_Resp_0.1uF
	sprintf(file_name, "Short_Circuit_Step_Resp_0.1uF");
	sprintf(set_filename, "C:\\DPA\\SETUP\\VXS_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\VXS_image\\%s.png", file_name);
	sprintf(info_line1, "%s -- %s", info_board, file_name);

	//theScope.open_session();
	UF.Timer.Delay(5e-3);

	if (!theScope.recall_setup(set_filename, 2000))
	goto ERROR_RET;
	theScope.display_screen_text(1, info_line1);
	UF.Timer.Delay(1);

	// Initial Condition
		hw.relay->close(pin.cbits_56);
		hw.relay->close(pin.cbits_58);
		hw.vi->set_bandwidth(pin.vsx_force_ch1_a, 200);
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 125);
		hw.vi->measure_current(pin.vsx_force_ch1_a, meas_i_res, 2e-3, 20e-6);
		UF.Timer.Delay(10e-3);
	// State_1
		hw.vi->set_bandwidth(pin.vsx_force_ch1_a, 800);
		hw.relay->close(pin.cbits_40);			// connect 0.1uF load
		UF.Timer.Delay(10e-3);
	// State_2
		hw.vi->force_v(pin.vsx_force_ch1_a, 1200, 1250);
		UF.Timer.Delay(10e-3);
	// State_3
		hw.relay->open(pin.cbits_58);
		UF.Timer.Delay(10e-3);
	// State_4
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 1250);
		hw.vi->measure_current(pin.vsx_force_ch1_a, meas_i_res, 30e-3, 20e-6);
		UF.Timer.Delay(30e-3);
	// State_5
		hw.relay->open(pin.cbits_40);
		hw.relay->open(pin.cbits_56);
		hw.relay->open(pin.cbits_58);
		UF.Timer.Delay(5e-3);
	// End Condition
		hw.vi->force_v(pin.vsx_force_ch1_a, 0, 1250);
		UF.Timer.Delay(5e-3);

	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);
	if (!theScope.hardcopy(png_filename))
		goto ERROR_RET;
	theScope.display_screen_text(1, "");



	return;


ERROR_RET:

	ViChar err_buf[256];
	memset(err_buf, 0, 256);
	ViStatus status = theScope.get_last_error(err_buf, 255);
	//hw.VXS->initialize(alias.VXS_4);
}
