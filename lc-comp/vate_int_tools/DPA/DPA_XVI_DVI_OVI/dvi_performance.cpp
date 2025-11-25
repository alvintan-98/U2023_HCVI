//==============================================================================
// dvi_performance.cpp (User function)
//
//	void dvi_performance_user_init(test_function& func)
//	void dvi_performance(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "dvi_performance.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void dvi_performance_user_init(test_function& func)
{
	dvi_performance_params *ours;
	ours = (dvi_performance_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void dvi_performance(test_function& func)
{
	// The two lines below must be the first two in the function.
	dvi_performance_params *ours;
	ours = (dvi_performance_params *)func.params;

	char file_name[128];
	char set_filename[128];
	char png_filename[128];
	char info_line1[128];
	char info_line2[128];
	memset(file_name, 0, sizeof(file_name));
	memset(set_filename, 0, sizeof(set_filename));
	memset(png_filename, 0, sizeof(png_filename));
	memset(info_line1, 0, sizeof(info_line1));
	memset(info_line2, 0, sizeof(info_line2));

	hw.OVI->initialize(alias.OVI2_30);
	hw.DVI->initialize(alias.DVI2K_9);
	hw.XVI->initialize(alias.XVI);
	hw.vi->reset();
	hw.vi->disable_alarm_checking();
	hw.vi->connect(pin.DVI_Ch_S);
	hw.vi->connect(pin.DVI_Ch);
	hw.DVI->set_current_range_delay(alias.DVI2K_9, ours->current_range_delay);
	UF.Timer.Delay(50e-3);
	hw.vi->set_dc(pin.DVI_Ch, 0.0, 1.0, 1.5e-6, 2.0e-6);  //reset
	UF.Timer.Delay(50e-3);

	//Case 0, a, 0uS	
	sprintf(file_name, "Case_0.3_and_0.1_step_sequence_a_delay_0_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\DVI2K_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\DVI2K_image\\%s.png", file_name);
	sprintf(info_line1, "%s", file_name);
	
	if (!theScope.recall_setup(set_filename, 3000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	
	UF.Timer.Delay(5e-3);

	hw.vi->set_dc(pin.DVI_Ch, 6.0, 10.0, 1.5e-6, 2.0e-6);  //1
	hw.vi->set_dc(pin.DVI_Ch, 6.0, 10.0, 10.0e-6, 20.0e-6);//2
	hw.vi->set_dc(pin.DVI_Ch, 6.0, 10.0, 1.5e-6, 2.0e-6);  //3
	hw.vi->set_dc(pin.DVI_Ch, 6.0, 10.0, 10.0e-6, 20.0e-6);//4
	hw.vi->set_dc(pin.DVI_Ch, 6.0, 10.0, 1.5e-6, 2.0e-6);  //5
		
	UF.Timer.Delay(200e-6);
	hw.vi->set_dc(pin.DVI_Ch, 0.0, 1.0, 1.5e-6, 2.0e-6);  //reset


	UF.Timer.Delay(200e-3);		
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	

	//Case 0, a, 500uS
	sprintf(file_name, "Case_0.4_and_0.2_step_sequence_a_delay_500_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\DVI2K_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\DVI2K_image\\%s.png", file_name);
	sprintf(info_line1, "%s", file_name);
	
	if (!theScope.recall_setup(set_filename, 3000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	
	UF.Timer.Delay(5e-3);

	hw.vi->set_dc(pin.DVI_Ch, 6.0, 10.0, 1.5e-6, 2.0e-6);  //1
	UF.Timer.Delay(500e-6);
	hw.vi->set_dc(pin.DVI_Ch, 6.0, 10.0, 10.0e-6, 20.0e-6);//2
	UF.Timer.Delay(500e-6);
	hw.vi->set_dc(pin.DVI_Ch, 6.0, 10.0, 1.5e-6, 2.0e-6);  //3
	UF.Timer.Delay(500e-6);
	hw.vi->set_dc(pin.DVI_Ch, 6.0, 10.0, 10.0e-6, 20.0e-6);//4
	UF.Timer.Delay(500e-6);
	hw.vi->set_dc(pin.DVI_Ch, 6.0, 10.0, 1.5e-6, 2.0e-6);  //5

	UF.Timer.Delay(200e-6);
	hw.vi->set_dc(pin.DVI_Ch, 0.0, 1.0, 2.0e-6, 3.0e-6);  //reset

	UF.Timer.Delay(200e-3);
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);


	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	

	//Case 0, b, 0uS
	sprintf(file_name, "Case_0.7_and_0.5_step_sequence_b_delay_0_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\DVI2K_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\DVI2K_image\\%s.png", file_name);
	sprintf(info_line1, "%s", file_name);
	
	if (!theScope.recall_setup(set_filename, 3000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	
	UF.Timer.Delay(5e-3);

	hw.vi->set_dc(pin.DVI_Ch, 6.0, 10.0, 1.5e-6, 20.0e-6);  //1
	hw.vi->set_dc(pin.DVI_Ch, 6.0, 10.0, 10.0e-6, 20.0e-6);//2
	hw.vi->set_dc(pin.DVI_Ch, 6.0, 10.0, 1.5e-6, 20.0e-6);  //3
	hw.vi->set_dc(pin.DVI_Ch, 6.0, 10.0, 10.0e-6, 20.0e-6);//4
	hw.vi->set_dc(pin.DVI_Ch, 6.0, 10.0, 1.5e-6, 20.0e-6);  //5

	UF.Timer.Delay(200e-6);
	hw.vi->set_dc(pin.DVI_Ch, 0.0, 1.0, 1.5e-6, 2.0e-6);  //reset

	UF.Timer.Delay(200e-3);
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);


	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	

	//Case 0, b, 500uS
	sprintf(file_name, "Case_0.8_and_0.6_step_sequence_b_delay_500_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\DVI2K_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\DVI2K_image\\%s.png", file_name);
	sprintf(info_line1, "%s", file_name);
	
	if (!theScope.recall_setup(set_filename, 3000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	
	hw.vi->set_dc(pin.DVI_Ch, 6.0, 10.0, 1.5e-6, 20.0e-6);  //1
	UF.Timer.Delay(500e-6);
	hw.vi->set_dc(pin.DVI_Ch, 6.0, 10.0, 10.0e-6, 20.0e-6);//2
	UF.Timer.Delay(500e-6);
	hw.vi->set_dc(pin.DVI_Ch, 6.0, 10.0, 1.5e-6, 20.0e-6);  //3
	UF.Timer.Delay(500e-6);
	hw.vi->set_dc(pin.DVI_Ch, 6.0, 10.0, 10.0e-6, 20.0e-6);//4
	UF.Timer.Delay(500e-6);
	hw.vi->set_dc(pin.DVI_Ch, 6.0, 10.0, 1.5e-6, 20.0e-6);  //5
	//END Case 0

	UF.Timer.Delay(200e-6);
	hw.vi->set_dc(pin.DVI_Ch, 0.0, 1.0, 1.5e-6, 2.0e-6);  //reset

	UF.Timer.Delay(200e-3);
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	

	//Case 1, a, 0uS
	sprintf(file_name, "Case_1.3_and_1.1_step_sequence_a_delay_0_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\DVI2K_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\DVI2K_image\\%s.png", file_name);
	sprintf(info_line1, "%s", file_name);
	
	if (!theScope.recall_setup(set_filename, 3000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	
	hw.vi->set_dc(pin.DVI_Ch, 6.0, 10.0, 15.0e-6, 20.0e-6);  //1
	hw.vi->set_dc(pin.DVI_Ch, 6.0, 10.0, 100.0e-6, 200.0e-6);//2
	hw.vi->set_dc(pin.DVI_Ch, 6.0, 10.0, 15.0e-6, 20.0e-6);  //3
	hw.vi->set_dc(pin.DVI_Ch, 6.0, 10.0, 100.0e-6, 200.0e-6);//4
	hw.vi->set_dc(pin.DVI_Ch, 6.0, 10.0, 15.0e-6, 20.0e-6);  //5

	UF.Timer.Delay(200e-6);
	hw.vi->set_dc(pin.DVI_Ch, 0.0, 1.0, 1.5e-6, 2.0e-6);  //reset

	UF.Timer.Delay(200e-3);
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	

	//Case 1, a, 500uS
	sprintf(file_name, "Case_1.4_and_1.2_step_sequence_a_delay_500_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\DVI2K_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\DVI2K_image\\%s.png", file_name);
	sprintf(info_line1, "%s", file_name);
	
	if (!theScope.recall_setup(set_filename, 3000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	
	hw.vi->set_dc(pin.DVI_Ch, 6.0, 10.0, 15.0e-6, 20.0e-6);  //1
	UF.Timer.Delay(500e-6);
	hw.vi->set_dc(pin.DVI_Ch, 6.0, 10.0, 100.0e-6, 200.0e-6);//2
	UF.Timer.Delay(500e-6);
	hw.vi->set_dc(pin.DVI_Ch, 6.0, 10.0, 15.0e-6, 20.0e-6);  //3
	UF.Timer.Delay(500e-6);
	hw.vi->set_dc(pin.DVI_Ch, 6.0, 10.0, 100.0e-6, 200.0e-6);//4
	UF.Timer.Delay(500e-6);
	hw.vi->set_dc(pin.DVI_Ch, 6.0, 10.0, 15.0e-6, 20.0e-6);  //5

	UF.Timer.Delay(200e-6);
	hw.vi->set_dc(pin.DVI_Ch, 0.0, 1.0, 1.5e-6, 2.0e-6);  //reset

	UF.Timer.Delay(200e-3);
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	

	//Case 1, b, 0uS
	sprintf(file_name, "Case_1.7_and_1.5_step_sequence_b_delay_0_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\DVI2K_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\DVI2K_image\\%s.png", file_name);
	sprintf(info_line1, "%s", file_name);
	
	if (!theScope.recall_setup(set_filename, 3000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	
	hw.vi->set_dc(pin.DVI_Ch, 6.0, 10.0, 15.0e-6, 200.0e-6);  //1
	hw.vi->set_dc(pin.DVI_Ch, 6.0, 10.0, 100.0e-6, 200.0e-6);//2
	hw.vi->set_dc(pin.DVI_Ch, 6.0, 10.0, 15.0e-6, 200.0e-6);  //3
	hw.vi->set_dc(pin.DVI_Ch, 6.0, 10.0, 100.0e-6, 200.0e-6);//4
	hw.vi->set_dc(pin.DVI_Ch, 6.0, 10.0, 15.0e-6, 200.0e-6);  //5

	UF.Timer.Delay(200e-6);
	hw.vi->set_dc(pin.DVI_Ch, 0.0, 1.0, 1.5e-6, 2.0e-6);  //reset

	UF.Timer.Delay(200e-3);
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	

	//Case 1, b, 500uS
	sprintf(file_name, "Case_1.8_and_1.6_step_sequence_b_delay_500_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\DVI2K_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\DVI2K_image\\%s.png", file_name);
	sprintf(info_line1, "%s", file_name);
	
	if (!theScope.recall_setup(set_filename, 3000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	
	hw.vi->set_dc(pin.DVI_Ch, 6.0, 10.0, 15.0e-6, 200.0e-6);  //1
	UF.Timer.Delay(500e-6);
	hw.vi->set_dc(pin.DVI_Ch, 6.0, 10.0, 100.0e-6, 200.0e-6);//2
	UF.Timer.Delay(500e-6);
	hw.vi->set_dc(pin.DVI_Ch, 6.0, 10.0, 15.0e-6, 200.0e-6);  //3
	UF.Timer.Delay(500e-6);
	hw.vi->set_dc(pin.DVI_Ch, 6.0, 10.0, 100.0e-6, 200.0e-6);//4
	UF.Timer.Delay(500e-6);
	hw.vi->set_dc(pin.DVI_Ch, 6.0, 10.0, 15.0e-6, 200.0e-6);  //5

	//END Case 1
	UF.Timer.Delay(200e-6);
	hw.vi->set_dc(pin.DVI_Ch, 0.0, 1.0, 1.5e-6, 2.0e-6);  //reset

	UF.Timer.Delay(200e-3);
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	

	//Case 2, a, 0uS
	sprintf(file_name, "Case_2.3_and_2.1_step_sequence_a_delay_0_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\DVI2K_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\DVI2K_image\\%s.png", file_name);
	sprintf(info_line1, "%s", file_name);
	
	if (!theScope.recall_setup(set_filename, 3000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	
	hw.vi->set_dc(pin.DVI_Ch, 10.0, 10.0, 150.0e-6, 200.0e-6);  //1
	hw.vi->set_dc(pin.DVI_Ch, 10.0, 10.0, 10.0e-3, 10.0e-3);    //2 ihalf
	hw.vi->set_dc(pin.DVI_Ch, 10.0, 10.0, 150.0e-6, 200.0e-6);  //3
	hw.vi->set_dc(pin.DVI_Ch, 10.0, 10.0, 400.0e-6, 10.0e-3);    //4
	hw.vi->set_dc(pin.DVI_Ch, 10.0, 10.0, 150.0e-6, 200.0e-6);  //5

	UF.Timer.Delay(200e-6);
	hw.vi->set_dc(pin.DVI_Ch, 0.0, 1.0, 1.5e-6, 2.0e-6);  //reset

	UF.Timer.Delay(200e-3);
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	

	//Case 2, a, 500uS
	sprintf(file_name, "Case_2.4_and_2.2_step_sequence_a_delay_500_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\DVI2K_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\DVI2K_image\\%s.png", file_name);
	sprintf(info_line1, "%s", file_name);
	
	if (!theScope.recall_setup(set_filename, 3000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	
	hw.vi->set_dc(pin.DVI_Ch, 10.0, 10.0, 150.0e-6, 200.0e-6);  //1
	UF.Timer.Delay(500e-6);
	hw.vi->set_dc(pin.DVI_Ch, 10.0, 10.0, 10.0e-3, 10.0e-3);//2
	UF.Timer.Delay(500e-6);
	hw.vi->set_dc(pin.DVI_Ch, 10.0, 10.0, 150.0e-6, 200.0e-6);  //3
	UF.Timer.Delay(500e-6);
	hw.vi->set_dc(pin.DVI_Ch, 10.0, 10.0, 400.0e-6, 10.0e-3);//4
	UF.Timer.Delay(500e-6);
	hw.vi->set_dc(pin.DVI_Ch, 10.0, 10.0, 150.0e-6, 200.0e-6);  //5

	UF.Timer.Delay(200e-6);
	hw.vi->set_dc(pin.DVI_Ch, 0.0, 1.0, 1.5e-6, 2.0e-6);  //reset

	UF.Timer.Delay(200e-3);
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	

	//Case 2, b, 0uS
	sprintf(file_name, "Case_2.7_and_2.5_step_sequence_b_delay_0_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\DVI2K_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\DVI2K_image\\%s.png", file_name);
	sprintf(info_line1, "%s", file_name);
	
	if (!theScope.recall_setup(set_filename, 3000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	
	hw.vi->set_dc(pin.DVI_Ch, 10.0, 10.0, 150.0e-6, 10.0e-3);  //1
	hw.vi->set_dc(pin.DVI_Ch, 10.0, 10.0, 10.0e-3, 10.0e-3);   //2
	hw.vi->set_dc(pin.DVI_Ch, 10.0, 10.0, 150.0e-6, 10.0e-3);  //3
	hw.vi->set_dc(pin.DVI_Ch, 10.0, 10.0, 400.0e-6, 10.0e-3);  //4
	hw.vi->set_dc(pin.DVI_Ch, 10.0, 10.0, 150.0e-6, 10.0e-3);  //5

	UF.Timer.Delay(200e-6);
	hw.vi->set_dc(pin.DVI_Ch, 0.0, 1.0, 1.5e-6, 2.0e-6);  //reset

	UF.Timer.Delay(200e-3);
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	

	//Case 2, b, 500uS
	sprintf(file_name, "Case_2.8_and_2.6_step_sequence_b_delay_500_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\DVI2K_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\DVI2K_image\\%s.png", file_name);
	sprintf(info_line1, "%s", file_name);
	
	if (!theScope.recall_setup(set_filename, 3000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	
	hw.vi->set_dc(pin.DVI_Ch, 10.0, 10.0, 150.0e-6, 10.0e-3);  //1
	UF.Timer.Delay(500e-6);
	hw.vi->set_dc(pin.DVI_Ch, 10.0, 10.0, 10.0e-3, 10.0e-3);//2
	UF.Timer.Delay(500e-6);
	hw.vi->set_dc(pin.DVI_Ch, 10.0, 10.0, 150.0e-6, 10.0e-3);  //3
	UF.Timer.Delay(500e-6);
	hw.vi->set_dc(pin.DVI_Ch, 10.0, 10.0, 400.0e-6, 10.0e-3);//4
	UF.Timer.Delay(500e-6);
	hw.vi->set_dc(pin.DVI_Ch, 10.0, 10.0, 150.0e-6, 10.0e-3);  //5
	//END Case 2

	UF.Timer.Delay(200e-6);
	hw.vi->set_dc(pin.DVI_Ch, 0.0, 1.0, 1.5e-6, 2.0e-6);  //reset

	UF.Timer.Delay(200e-3);
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	

	//Case 3, a, 0uS
	sprintf(file_name, "Case_3.3_and_3.1_step_sequence_a_delay_0_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\DVI2K_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\DVI2K_image\\%s.png", file_name);
	sprintf(info_line1, "%s", file_name);
	
	if (!theScope.recall_setup(set_filename, 3000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	
	hw.vi->set_dc(pin.DVI_Ch, 5.0, 5.0, 5.0e-3, 10.0e-3);  //1
	hw.vi->set_dc(pin.DVI_Ch, 5.0, 5.0, 20.0e-3, 200.0e-3);//2
	hw.vi->set_dc(pin.DVI_Ch, 5.0, 5.0, 5.0e-3, 10.0e-3);  //3
	hw.vi->set_dc(pin.DVI_Ch, 5.0, 5.0, 20.0e-3, 200.0e-3);//4
	hw.vi->set_dc(pin.DVI_Ch, 5.0, 5.0, 5.0e-3, 10.0e-3);  //5

	UF.Timer.Delay(200e-6);
	hw.vi->set_dc(pin.DVI_Ch, 0.0, 1.0, 1.5e-6, 2.0e-6);  //reset

	UF.Timer.Delay(200e-3);
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	

	//Case 3, a, 500uS
	sprintf(file_name, "Case_3.4_and_3.2_step_sequence_a_delay_500_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\DVI2K_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\DVI2K_image\\%s.png", file_name);
	sprintf(info_line1, "%s", file_name);
	
	if (!theScope.recall_setup(set_filename, 3000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	
	hw.vi->set_dc(pin.DVI_Ch, 5.0, 5.0, 5.0e-3, 10.0e-3);  //1
	UF.Timer.Delay(500e-6);
	hw.vi->set_dc(pin.DVI_Ch, 5.0, 5.0, 20.0e-3, 200.0e-3);//2
	UF.Timer.Delay(500e-6);
	hw.vi->set_dc(pin.DVI_Ch, 5.0, 5.0, 5.0e-3, 10.0e-3);  //3
	UF.Timer.Delay(500e-6);
	hw.vi->set_dc(pin.DVI_Ch, 5.0, 5.0, 20.0e-3, 200.0e-3);//4
	UF.Timer.Delay(500e-6);
	hw.vi->set_dc(pin.DVI_Ch, 5.0, 5.0, 5.0e-3, 10.0e-3);  //5

	UF.Timer.Delay(200e-6);
	hw.vi->set_dc(pin.DVI_Ch, 0.0, 1.0, 1.5e-6, 2.0e-6);  //reset

	UF.Timer.Delay(200e-3);
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	

	//Case 3, b, 0uS
	sprintf(file_name, "Case_3.7_and_3.5_step_sequence_b_delay_0_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\DVI2K_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\DVI2K_image\\%s.png", file_name);
	sprintf(info_line1, "%s", file_name);
	
	if (!theScope.recall_setup(set_filename, 3000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	
	hw.vi->set_dc(pin.DVI_Ch, 5.0, 5.0, 5.0e-3, 200.0e-3);  //1
	hw.vi->set_dc(pin.DVI_Ch, 5.0, 5.0, 20.0e-3, 200.0e-3);//2
	hw.vi->set_dc(pin.DVI_Ch, 5.0, 5.0, 5.0e-3, 200.0e-3);  //3
	hw.vi->set_dc(pin.DVI_Ch, 5.0, 5.0, 20.0e-3, 200.0e-3);//4
	hw.vi->set_dc(pin.DVI_Ch, 5.0, 5.0, 5.0e-3, 200.0e-3);  //5

	UF.Timer.Delay(200e-6);
	hw.vi->set_dc(pin.DVI_Ch, 0.0, 1.0, 1.5e-6, 2.0e-6);  //reset

	UF.Timer.Delay(200e-3);
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	

	//Case 3, b, 500uS
	sprintf(file_name, "Case_3.8_and_3.6_step_sequence_b_delay_500_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\DVI2K_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\DVI2K_image\\%s.png", file_name);
	sprintf(info_line1, "%s", file_name);
	
	if (!theScope.recall_setup(set_filename, 3000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	
	hw.vi->set_dc(pin.DVI_Ch, 5.0, 5.0, 5.0e-3, 200.0e-3);  //1
	UF.Timer.Delay(500e-6);
	hw.vi->set_dc(pin.DVI_Ch, 5.0, 5.0, 20.0e-3, 200.0e-3);//2
	UF.Timer.Delay(500e-6);
	hw.vi->set_dc(pin.DVI_Ch, 5.0, 5.0, 5.0e-3, 200.0e-3);  //3
	UF.Timer.Delay(500e-6);
	hw.vi->set_dc(pin.DVI_Ch, 5.0, 5.0, 20.0e-3, 200.0e-3);//4
	UF.Timer.Delay(500e-6);
	hw.vi->set_dc(pin.DVI_Ch, 5.0, 5.0, 5.0e-3, 200.0e-3);  //5
	//END Case 3

	UF.Timer.Delay(200e-6);
	hw.vi->set_dc(pin.DVI_Ch, 0.0, 1.0, 1.5e-6, 2.0e-6);  //reset

	UF.Timer.Delay(200e-3);
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	

	//Case 4, a, 0uS
	sprintf(file_name, "Case_4.3_and_4.1_step_sequence_a_delay_0_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\DVI2K_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\DVI2K_image\\%s.png", file_name);
	sprintf(info_line1, "%s", file_name);
	
	if (!theScope.recall_setup(set_filename, 3000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	
	hw.vi->set_dc(pin.DVI_Ch, 10.0, 10.0, 150.0e-6, 200.0e-6);  //1
	hw.vi->set_dc(pin.DVI_Ch, 1.0, 1.0, 150.0e-6, 200.0e-6);//2
	hw.vi->set_dc(pin.DVI_Ch, 10.0, 10.0, 150.0e-6, 200.0e-6);  //3
	hw.vi->set_dc(pin.DVI_Ch, 1.0, 1.0, 150.0e-6, 200.0e-6);//4
	hw.vi->set_dc(pin.DVI_Ch, 10.0, 10.0, 150.0e-6, 200.0e-6);  //5

	UF.Timer.Delay(200e-6);
	hw.vi->set_dc(pin.DVI_Ch, 0.0, 1.0, 1.5e-6, 2.0e-6);  //reset

	UF.Timer.Delay(200e-3);
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	

	//Case 4, a, 500uS
	sprintf(file_name, "Case_4.4_and_4.2_step_sequence_a_delay_500_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\DVI2K_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\DVI2K_image\\%s.png", file_name);
	sprintf(info_line1, "%s", file_name);
	
	if (!theScope.recall_setup(set_filename, 3000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	
	hw.vi->set_dc(pin.DVI_Ch, 10.0, 10.0, 150.0e-6, 200.0e-6);  //1
	UF.Timer.Delay(500e-6);
	hw.vi->set_dc(pin.DVI_Ch, 1.0, 1.0, 150.0e-6, 200.0e-6);//2
	UF.Timer.Delay(500e-6);
	hw.vi->set_dc(pin.DVI_Ch, 10.0, 10.0, 150.0e-6, 200.0e-6);  //3
	UF.Timer.Delay(500e-6);
	hw.vi->set_dc(pin.DVI_Ch, 1.0, 1.0, 150.0e-6, 200.0e-6);//4
	UF.Timer.Delay(500e-6);
	hw.vi->set_dc(pin.DVI_Ch, 10.0, 10.0, 150.0e-6, 200.0e-6);  //5

	UF.Timer.Delay(200e-6);
	hw.vi->set_dc(pin.DVI_Ch, 0.0, 1.0, 1.5e-6, 2.0e-6);  //reset

	UF.Timer.Delay(200e-3);
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	

	//Case 4, b, 0uS
	sprintf(file_name, "Case_4.7_and_4.5_step_sequence_b_delay_0_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\DVI2K_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\DVI2K_image\\%s.png", file_name);
	sprintf(info_line1, "%s", file_name);
	
	if (!theScope.recall_setup(set_filename, 3000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	
	hw.vi->set_dc(pin.DVI_Ch, 10.0, 10.0, 150.0e-6, 200.0e-6);  //1
	hw.vi->set_dc(pin.DVI_Ch, 1.0, 10.0, 150.0e-6, 200.0e-6);//2
	hw.vi->set_dc(pin.DVI_Ch, 10.0, 10.0, 150.0e-6, 200.0e-6);  //3
	hw.vi->set_dc(pin.DVI_Ch, 1.0, 10.0, 150.0e-6, 200.0e-6);//4
	hw.vi->set_dc(pin.DVI_Ch, 10.0, 10.0, 150.0e-6, 200.0e-6);  //5

	UF.Timer.Delay(200e-6);
	hw.vi->set_dc(pin.DVI_Ch, 0.0, 1.0, 1.5e-6, 2.0e-6);  //reset

	UF.Timer.Delay(200e-3);
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
	goto ERROR_RET;
	theScope.display_screen_text(1, "");	

	//Case 4, b, 500uS
	sprintf(file_name, "Case_4.8_and_4.6_step_sequence_b_delay_500_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\DVI2K_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\DVI2K_image\\%s.png", file_name);
	sprintf(info_line1, "%s", file_name);
	
	if (!theScope.recall_setup(set_filename, 3000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	
	hw.vi->set_dc(pin.DVI_Ch, 10.0, 10.0, 150.0e-6, 200.0e-6);  //1
	UF.Timer.Delay(500e-6);
	hw.vi->set_dc(pin.DVI_Ch, 1.0, 10.0, 150.0e-6, 200.0e-6);//2
	UF.Timer.Delay(500e-6);
	hw.vi->set_dc(pin.DVI_Ch, 10.0, 10.0, 150.0e-6, 200.0e-6);  //3
	UF.Timer.Delay(500e-6);
	hw.vi->set_dc(pin.DVI_Ch, 1.0, 10.0, 150.0e-6, 200.0e-6);//4
	UF.Timer.Delay(500e-6);
	hw.vi->set_dc(pin.DVI_Ch, 10.0, 10.0, 150.0e-6, 200.0e-6);  //5
	//END Case 4

	UF.Timer.Delay(200e-6);
	hw.vi->set_dc(pin.DVI_Ch, 0.0, 1.0, 1.5e-6, 2.0e-6);  //reset

	UF.Timer.Delay(200e-3);
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
		goto ERROR_RET;
	theScope.display_screen_text(1, "");	

	//Case 5, a, 0uS
	sprintf(file_name, "Case_5.3_and_5.1_step_sequence_a_delay_0_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\DVI2K_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\DVI2K_image\\%s.png", file_name);
	sprintf(info_line1, "%s", file_name);
	
	if (!theScope.recall_setup(set_filename, 3000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	
	hw.vi->set_dc(pin.DVI_Ch, 3.0, 5.0, 150.0e-6, 200.0e-6);  //1
	hw.vi->set_dc(pin.DVI_Ch, 3.0, 5.0, 400.0e-6, 10.0e-3);//2
	hw.vi->set_dc(pin.DVI_Ch, 3.0, 5.0, 150.0e-6, 200.0e-6);  //3
	hw.vi->set_dc(pin.DVI_Ch, 3.0, 5.0, 400.0e-6, 10.0e-3);//4
	hw.vi->set_dc(pin.DVI_Ch, 3.0, 5.0, 150.0e-6, 200.0e-6);  //5

	UF.Timer.Delay(200e-6);
	hw.vi->set_dc(pin.DVI_Ch, 0.0, 1.0, 1.5e-6, 2.0e-6);  //reset

	UF.Timer.Delay(200e-3);
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
		goto ERROR_RET;
	theScope.display_screen_text(1, "");	

	//Case 5, a, 500uS
	sprintf(file_name, "Case_5.4_and_5.2_step_sequence_a_delay_500_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\DVI2K_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\DVI2K_image\\%s.png", file_name);
	sprintf(info_line1, "%s", file_name);
	
	if (!theScope.recall_setup(set_filename, 3000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	
	hw.vi->set_dc(pin.DVI_Ch, 3.0, 5.0, 150.0e-6, 200.0e-6);  //1
	UF.Timer.Delay(500e-6);
	hw.vi->set_dc(pin.DVI_Ch, 3.0, 5.0, 400.0e-6, 10.0e-3);//2
	UF.Timer.Delay(500e-6);
	hw.vi->set_dc(pin.DVI_Ch, 3.0, 5.0, 150.0e-6, 200.0e-6);  //3
	UF.Timer.Delay(500e-6);
	hw.vi->set_dc(pin.DVI_Ch, 3.0, 5.0, 400.0e-6, 10.0e-3);//4
	UF.Timer.Delay(500e-6);
	hw.vi->set_dc(pin.DVI_Ch, 3.0, 5.0, 150.0e-6, 200.0e-6);  //5

	UF.Timer.Delay(200e-6);
	hw.vi->set_dc(pin.DVI_Ch, 0.0, 1.0, 1.5e-6, 2.0e-6);  //reset

	UF.Timer.Delay(200e-3);
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
		goto ERROR_RET;
	theScope.display_screen_text(1, "");	

	//Case 5, b, 0uS
	sprintf(file_name, "Case_5.7_and_5.5_step_sequence_b_delay_0_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\DVI2K_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\DVI2K_image\\%s.png", file_name);
	sprintf(info_line1, "%s", file_name);
	
	if (!theScope.recall_setup(set_filename, 3000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	
	hw.vi->set_dc(pin.DVI_Ch, 3.0, 5.0, 150.0e-6, 10.0e-3);  //1
	hw.vi->set_dc(pin.DVI_Ch, 3.0, 5.0, 400.0e-6, 10.0e-3);//2
	hw.vi->set_dc(pin.DVI_Ch, 3.0, 5.0, 150.0e-6, 10.0e-3);  //3
	hw.vi->set_dc(pin.DVI_Ch, 3.0, 5.0, 400.0e-6, 10.0e-3);//4
	hw.vi->set_dc(pin.DVI_Ch, 3.0, 5.0, 150.0e-6, 10.0e-3);  //5

	UF.Timer.Delay(200e-6);
	hw.vi->set_dc(pin.DVI_Ch, 0.0, 1.0, 1.5e-6, 2.0e-6);  //reset

	UF.Timer.Delay(200e-3);
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
		goto ERROR_RET;
	theScope.display_screen_text(1, "");	

	//Case 5, b, 500uS
	sprintf(file_name, "Case_5.8_and_5.6_step_sequence_b_delay_500_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\DVI2K_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\DVI2K_image\\%s.png", file_name);
	sprintf(info_line1, "%s", file_name);
	
	if (!theScope.recall_setup(set_filename, 3000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	
	hw.vi->set_dc(pin.DVI_Ch, 3.0, 5.0, 150.0e-6, 10.0e-3);  //1
	UF.Timer.Delay(500e-6);
	hw.vi->set_dc(pin.DVI_Ch, 3.0, 5.0, 400.0e-6, 10.0e-3);//2
	UF.Timer.Delay(500e-6);
	hw.vi->set_dc(pin.DVI_Ch, 3.0, 5.0, 150.0e-6, 10.0e-3);  //3
	UF.Timer.Delay(500e-6);
	hw.vi->set_dc(pin.DVI_Ch, 3.0, 5.0, 400.0e-6, 10.0e-3);//4
	UF.Timer.Delay(500e-6);
	hw.vi->set_dc(pin.DVI_Ch, 3.0, 5.0, 150.0e-6, 10.0e-3);  //5
	//END Case 5

	UF.Timer.Delay(200e-6);
	hw.vi->set_dc(pin.DVI_Ch, 0.0, 1.0, 1.5e-6, 2.0e-6);  //reset

	UF.Timer.Delay(200e-3);
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
		goto ERROR_RET;
	theScope.display_screen_text(1, "");	

	//Case 6, a, 0uS
	sprintf(file_name, "Case_6.3_and_6.1_step_sequence_a_delay_0_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\DVI2K_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\DVI2K_image\\%s.png", file_name);
	sprintf(info_line1, "%s", file_name);
	
	if (!theScope.recall_setup(set_filename, 3000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	
	hw.vi->set_dc(pin.DVI_Ch, 10.0, 10.0, 150.0e-6, 200.0e-6);  //1
	hw.vi->set_dc(pin.DVI_Ch, 1.0, 1.0, 400.0e-6, 10.0e-3);//2
	hw.vi->set_dc(pin.DVI_Ch, 10.0, 10.0, 150.0e-6, 200.0e-6);  //3
	hw.vi->set_dc(pin.DVI_Ch, 1.0, 1.0, 400.0e-6, 10.0e-3);//4
	hw.vi->set_dc(pin.DVI_Ch, 10.0, 10.0, 150.0e-6, 200.0e-6);  //5

	UF.Timer.Delay(200e-6);
	hw.vi->set_dc(pin.DVI_Ch, 0.0, 1.0, 1.5e-6, 2.0e-6);  //reset

	UF.Timer.Delay(200e-3);
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
		goto ERROR_RET;
	theScope.display_screen_text(1, "");	

	//Case 6, a, 500uS
	sprintf(file_name, "Case_6.4_and_6.2_step_sequence_a_delay_500_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\DVI2K_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\DVI2K_image\\%s.png", file_name);
	sprintf(info_line1, "%s", file_name);
	
	if (!theScope.recall_setup(set_filename, 3000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	
	hw.vi->set_dc(pin.DVI_Ch, 10.0, 10.0, 150.0e-6, 200.0e-6);  //1
	UF.Timer.Delay(500e-6);
	hw.vi->set_dc(pin.DVI_Ch, 1.0, 1.0, 400.0e-6, 10.0e-3);//2
	UF.Timer.Delay(500e-6);
	hw.vi->set_dc(pin.DVI_Ch, 10.0, 10.0, 150.0e-6, 200.0e-6);  //3
	UF.Timer.Delay(500e-6);
	hw.vi->set_dc(pin.DVI_Ch, 1.0, 1.0, 400.0e-6, 10.0e-3);//4
	UF.Timer.Delay(500e-6);
	hw.vi->set_dc(pin.DVI_Ch, 10.0, 10.0, 150.0e-6, 200.0e-6);  //5

	UF.Timer.Delay(200e-6);
	hw.vi->set_dc(pin.DVI_Ch, 0.0, 1.0, 1.5e-6, 2.0e-6);  //reset

	UF.Timer.Delay(200e-3);
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
		goto ERROR_RET;
	theScope.display_screen_text(1, "");	

	//Case 6, b, 0uS
	sprintf(file_name, "Case_6.7_and_6.5_step_sequence_b_delay_0_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\DVI2K_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\DVI2K_image\\%s.png", file_name);
	sprintf(info_line1, "%s", file_name);
	
	if (!theScope.recall_setup(set_filename, 3000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	
	hw.vi->set_dc(pin.DVI_Ch, 10.0, 10.0, 150.0e-6, 10.0e-3);  //1
	hw.vi->set_dc(pin.DVI_Ch, 1.0, 10.0, 400.0e-6, 10.0e-3);//2
	hw.vi->set_dc(pin.DVI_Ch, 10.0, 10.0, 150.0e-6, 10.0e-3);  //3
	hw.vi->set_dc(pin.DVI_Ch, 1.0, 10.0, 400.0e-6, 10.0e-3);//4
	hw.vi->set_dc(pin.DVI_Ch, 10.0, 10.0, 150.0e-6, 10.0e-3);  //5

	UF.Timer.Delay(200e-6);
	hw.vi->set_dc(pin.DVI_Ch, 0.0, 1.0, 1.5e-6, 2.0e-6);  //reset

	UF.Timer.Delay(200e-3);
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
		goto ERROR_RET;
	theScope.display_screen_text(1, "");	

	//Case 6, b, 500uS
	sprintf(file_name, "Case_6.8_and_6.6_step_sequence_b_delay_500_uS");
	sprintf(set_filename, "C:\\DPA\\SETUP\\DVI2K_setup\\%s.set", file_name);
	sprintf(png_filename, "C:\\DPA\\IMAGE\\DVI2K_image\\%s.png", file_name);
	sprintf(info_line1, "%s", file_name);
	
	if (!theScope.recall_setup(set_filename, 3000))
	goto ERROR_RET;	
	theScope.display_screen_text(1, info_line1);	
	
	hw.vi->set_dc(pin.DVI_Ch, 10.0, 10.0, 150.0e-6, 10.0e-3);  //1
	UF.Timer.Delay(500e-6);
	hw.vi->set_dc(pin.DVI_Ch, 1.0, 10.0, 400.0e-6, 10.0e-3);//2
	UF.Timer.Delay(500e-6);
	hw.vi->set_dc(pin.DVI_Ch, 10.0, 10.0, 150.0e-6, 10.0e-3);  //3
	UF.Timer.Delay(500e-6);
	hw.vi->set_dc(pin.DVI_Ch, 1.0, 10.0, 400.0e-6, 10.0e-3);//4
	UF.Timer.Delay(500e-6);
	hw.vi->set_dc(pin.DVI_Ch, 10.0, 10.0, 150.0e-6, 10.0e-3);  //5
	//END Case 6

	UF.Timer.Delay(200e-6);
	hw.vi->set_dc(pin.DVI_Ch, 0.0, 1.0, 1.5e-6, 2.0e-6);  //reset

	UF.Timer.Delay(200e-3);
	if (!theScope.write("ACQuire:STATE STOP"))
		return ;
	UF.Timer.Delay(200e-3);

	if (!theScope.hardcopy(png_filename))
		goto ERROR_RET;
	theScope.display_screen_text(1, "");	

	hw.DVI->initialize(alias.DVI2K_9);

ERROR_RET:

	ViChar err_buf[256];
	memset(err_buf, 0, 256);
	ViStatus status = theScope.get_last_error(err_buf, 255);

	
}
