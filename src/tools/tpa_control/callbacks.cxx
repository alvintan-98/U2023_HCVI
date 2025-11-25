
#include <tpa_control_include.hxx>
#include <tpa.h>


#ifndef __DATE__
#define __DATE__ MYDATE
#endif

#ifndef __TIME__
#define __TIME__ MYDATE
#endif


void wm_popup_close ( dlg_obj dialog ) // 9-9-92 VG
{
  dlg_long status;
  dlg_set_null ( dialog, dlg_popup_hide, &status );
}



static long delay_sec_array[6] = {
	5, 15, 30, 60, 300, -1 
};

void
set_delay_time( dlg_long index )
{
	DEBUG_PRINT(stderr,"set_delay_time : index = %d %d\n",index,delay_sec_array[index]);
	if (delay_time != delay_sec_array[index]) {
		delay_time = delay_sec_array[index];
		SET_DLG_LONG(delay_arbiter, dlg_radio_arbiter_current_child_index,index);
	}
}
	

void
file_entry( dlg_asciz_dsc *name, dlg_long len)
{
	DEBUG_PRINT(stderr,"file_entry : name = %s len = %d \n",name->stringP, len);
	if (strlen(name->stringP) > 0) {
		set_current_filename(name->stringP);
		show_caution();
		current_filename_default = 0;
	}
	fill_hardware_status();
}





void
find_file(dlg_string name)
{
	DEBUG_PRINT(stderr,"find_file : name = %s\n",name);
	set_current_filename(name);
	current_filename_default = 0;
	show_caution();
	fill_hardware_status();
}


void
load_only_server()
{
	DEBUG_PRINT(stderr,"load_only_server\n");

	tpa_control_load_error = FALSE;
	valid_load_file(current_filename);
	if (file_valid[HARDWARE_VALID] && file_valid[BOOT_PROM_VALID] && 
	    file_valid[FILE_VALID] && !file_valid[SERVER_VALID]) {
		if (load_tpa_server((unsigned long) tpa_addr)) {
			DEBUG_PRINT(stderr,"load_only_server: Loaded\n");
		} else {
			DEBUG_PRINT(stderr,"load_only_server: Can not load\n");
			tpa_control_load_error = TRUE;
			tpa_control_error = CANNOT_LOAD_FILE;
			file_valid[SERVER_VALID] = FALSE;
		}
	} else tpa_control_load_error = TRUE;
	show_caution();
	fill_hardware_status();
}


void
do_load_and_run()
{
	DEBUG_PRINT(stderr,"do_load_and_run\n");

	tpa_control_load_error = FALSE;
	valid_load_file(current_filename);
	if (file_valid[HARDWARE_VALID] && file_valid[BOOT_PROM_VALID] && 
	    file_valid[FILE_VALID] && !file_valid[SERVER_VALID]) {
		file_valid[SERVER_VALID] = TRUE;
		if (load_tpa_server((unsigned long) tpa_addr)) {
			if (OpenDriver(current_tpa_num) != -1) {
				boot_prom_go_program(current_tpa_num);
			}
			sleep(5);
		} else {
			tpa_control_load_error = TRUE;
			tpa_control_error = CANNOT_LOAD_FILE;
			file_valid[SERVER_VALID] = FALSE;
		}
	} else tpa_control_load_error = TRUE;
	show_caution();
	fill_hardware_status();
}

void
do_reset_board()
{
	int Sleep_cnt = 0;
	fprintf(stderr,"Resetting the ");
	if (evTPA_Type(current_tpa_num) == FORCE88K_TPA) {
		fprintf(stderr,"Force 88K board\n");
	} else {
		fprintf(stderr,"Motorola 68K board\n");
	}
	if (file_valid[HARDWARE_VALID] && file_valid[BOOT_PROM_VALID]) {
		file_valid[BOOT_PROM_VALID] = FALSE;
		if (OpenDriver(current_tpa_num) != -1) {
			boot_prom_reset(current_tpa_num);
			if (evTPA_Type(current_tpa_num) == FORCE88K_TPA) {
				sleep(EV_TPA_CONTROL_DELAY);
			} else sleep(5);
			while(boot_prom_state(current_tpa_num) == 0 && Sleep_cnt < 10){ 
				/* while still not there, and we waited <10 times */
				sleep(EV_TPA_CONTROL_DELAY);
				Sleep_cnt++;
			}
		}
			
	}
	fill_hardware_status();
}


void
stop_boot_prom()
{
	DEBUG_PRINT(stderr,"stop_boot_prom\n");
	if (file_valid[HARDWARE_VALID] && file_valid[BOOT_PROM_VALID]) {
		if (OpenDriver(current_tpa_num) != -1) {
			boot_prom_stop(current_tpa_num);
		}
		sleep(EV_TPA_CONTROL_DELAY);
	}
	fill_hardware_status();
}



void
do_display_init()
{

	char current_window_name[256];
	sprintf(current_window_name,
		"enVision %s : (%s) @Trillium %s %s\n", 
		EV_NS(program_name),EV_NS(TARGET_NAME),EV_NS(__DATE__),EV_NS(__TIME__));
	DEBUG_PRINT(stderr,"do_display_init: %s\n",current_window_name);
	SET_DLG_STR(mainWindow, dlg_window_window_name, current_window_name);
}


void
pause_server()
{
	if (file_valid[HARDWARE_VALID] && file_valid[BOOT_PROM_VALID] && file_valid[SERVER_VALID]) {
	        unsigned long ptr;
		if (OpenDriver(current_tpa_num) != -1) {
			ev_tpa_pause(current_tpa_num);
		}
	}
}


void
tpa_quit_server()
{
	if (file_valid[HARDWARE_VALID] && file_valid[BOOT_PROM_VALID] && file_valid[SERVER_VALID]) {
	        unsigned long ptr;
		if (OpenDriver(current_tpa_num) != -1) {
			ev_tpa_exit(current_tpa_num);
		}
	}
}



void
test_clock_boot_prom()
{
	if (file_valid[HARDWARE_VALID] && file_valid[BOOT_PROM_VALID]) {
		if (evTPA_Type(current_tpa_num) == FORCE88K_TPA) {
			boot_prom_test_clk(current_tpa_num);
		}
	}
}

