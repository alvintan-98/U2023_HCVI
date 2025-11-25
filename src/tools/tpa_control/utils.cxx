
#include <stdlib.h>
#include <signal.h>
#include <stdlib.h>
#include "tpa_control_include.hxx"

static int ResetVMEBusCount = 20; 	/* In order to prevent repeated resets, we stop the cycle at 20 */

void
connect_to_hardware()
{
	DEBUG_PRINT(stderr,"connect_to_hardware: tpa_num = %d\n",current_tpa_num);
	SET_DLG_LONG (tpa_connect_arbiter, dlg_radio_arbiter_current_child_index, current_tpa_num + 1);
	file_valid[HARDWARE_VALID] = 0;
	if (VALID_TPA_NUM(current_tpa_num) && (file_valid[HARDWARE_VALID] = (OpenDriver(current_tpa_num) != -1))) {
		fill_hardware_status();
	} else {
		close_hardware_drivers(current_tpa_num);
		fill_hardware_status();
	}
}


void 
enable_reset_button(int flag)
{
	DEBUG_PRINT(stderr,"flag = %d file_valid[BOOT_PROM_VALID] = %d (%d) \n", flag,  file_valid[BOOT_PROM_VALID], (flag && file_valid[BOOT_PROM_VALID]));
	if (flag && file_valid[BOOT_PROM_VALID]) {
		dlg_set_bool  ( reset_button, dlg_obj_disable, dlg_false, &status);
	} else {
		dlg_set_bool  ( reset_button, dlg_obj_disable, dlg_true, &status);
	}
}

void 
enable_run_button(int flag)
{
	DEBUG_PRINT(stderr,"enable_run_button: flag = %d file_valid[%d]=%d\n",flag, FILE_VALID,file_valid[FILE_VALID]);
	if (flag && file_valid[BOOT_PROM_VALID]) {
		DEBUG_PRINT(stderr,"enable_run_button: file_valid[SERVER_VALID] = %d\n",file_valid[SERVER_VALID]);
		if (file_valid[FILE_VALID] && VALID_TPA_NUM(current_tpa_num) && !file_valid[SERVER_VALID])  {
			dlg_set_bool  ( run_button, dlg_obj_disable, dlg_false, &status);
			return;
		}
	} 
	dlg_set_bool  ( run_button, dlg_obj_disable, dlg_true, &status);
}


void
set_current_filename(char *name)
{
	tpa_control_error = 0;
	char *fullname = get_current_filename(name);
	if (fullname == NULL) {
		tpa_control_error = CANNOT_FIND_FILE;
		return;
	}
	DEBUG_PRINT(stderr,"set_current_filename = %s (default = %d)\n", current_filename, current_filename_default);
	SET_DLG_STR(file_entry_text, dlg_text_value, current_filename);
	fill_binary_file_info();
	enable_run_button(TRUE);
}



static char bootsccs_line[PATH_MAX];

void
fill_hardware_status()
{
	char *ret;
	file_valid[BOOT_PROM_VALID] = FALSE;
	file_valid[SERVER_VALID] = FALSE;
	DEBUG_PRINT(stderr,"fill_hardware_status: %d %d \n",VALID_TPA_NUM(current_tpa_num), file_valid[HARDWARE_VALID]);
	if (VALID_TPA_NUM(current_tpa_num) && file_valid[HARDWARE_VALID]) {
	    int bootprom_ret = boot_prom_is_alive(current_tpa_num);
	    if (bootprom_ret == -1) { /* something is wrong .. Reset the VMEbus */
		if ( ResetVMEBusCount ) { /* if we have not reset too many times */
			system("evResetVME");

			ResetVMEBusCount--;
			/* Try the bus again */
			bootprom_ret = boot_prom_is_alive(current_tpa_num);
		}
	    }
	    if (bootprom_ret != -1) {
		file_valid[BOOT_PROM_VALID] = TRUE;
		SET_DLG_STR(boot_prom_type_title, dlg_title_label_string, 
				(evTPA_Type(current_tpa_num) == FORCE88K_TPA? "88K BootProm":
				(evTPA_Type(current_tpa_num) == MVM166_TPA? "MVM166 BootProm" :
				"UNKNOWN")));
		SET_DLG_STR(boot_prom_status_title, dlg_title_label_string, "Running");
		if ((ret = boot_prom_sccs(current_tpa_num)) != NULL) {
			memcpy(bootsccs_line, ret, strlen(ret)+1);
			SET_DLG_STR(boot_prom_sccs_title, dlg_title_label_string, bootsccs_line);
		}
		int state_ret = 0;
		while((state_ret = boot_prom_state(current_tpa_num)) == 1);
		if (state_ret == 0 ) {
			file_valid[SERVER_VALID] = TRUE;
			SET_DLG_STR(tpa_server_status_title, dlg_title_label_string, "Running");
			if (server_magic((unsigned long) tpa_addr)) {
				SET_DLG_STR(server_sccs_title, dlg_title_label_string, server_sccs((unsigned long) tpa_addr));
				server_update_fifo((unsigned long) tpa_addr);
			}
		}
	    }
	} 
	if (!file_valid[BOOT_PROM_VALID]) {
		SET_DLG_STR(boot_prom_status_title, dlg_title_label_string, "Not Running");
		SET_DLG_STR(boot_prom_sccs_title, dlg_title_label_string, "No Boot Prom");
		set_delay_time(3);	/* increase the delay time */
	}
	if (!file_valid[SERVER_VALID]) {
		SET_DLG_STR(tpa_server_status_title, dlg_title_label_string, "Not Running");
		SET_DLG_STR(server_sccs_title, dlg_title_label_string, "No Valid TPA Server");
	}
	enable_run_button(TRUE);
	enable_reset_button(TRUE);
}



char *
get_current_filename(char *name)
{
	char *fullname;
	DEBUG_PRINT(stderr,"get_current_filename: %s \n",name);
	if ((fullname = ev_get_file_list(name,"",FALSE)) == NULL) {
		DEBUG_PRINT(stderr,"file %s not in current directory look for it in PATH\n",name);
		if ((fullname = ev_get_file_list(name, getenv("PATH"), FALSE)) == NULL) {
			DEBUG_PRINT(stderr,"file %s not found\n",name);
			return NULL;
		}
	}
	strcpy(current_filename, fullname);
	return(fullname);
}

static dlg_asciz_dsc array_buf[10];
static char Line[PATH_MAX*2];
void
fill_binary_file_info()
{
	
	valid_load_file(current_filename, Line);
	int Current = 0;
	int Index = 0;
	DEBUG_PRINT(stderr,"fill_binary_file_info: %s %d strlen = %d\n", Line, Index, strlen(Line));
	for (int cnt = 0; cnt < strlen(Line); cnt++) {
		if (Line[cnt] == '\n' || Line[cnt] == '\0') { /* end of a line */
			array_buf[Index].max = cnt - Current;
			if (array_buf[Index].stringP != NULL) {
				delete array_buf[Index].stringP;
			}
			array_buf[Index].stringP = new char[(cnt-Current) + 2];
			strncpy(array_buf[Index++].stringP, &(Line[Current]), (cnt-Current));
			Current = cnt+1;
		}
		if (Line[cnt] == '\0') break;
	}
	DEBUG_PRINT(stderr,"fill_binary_file_info: %s %d\n", Line, Index);
	dlg_replace_asciz_array(server_file_info_list, dlg_list_box_items, 0, Index, dlg_true, array_buf, &status);
}
