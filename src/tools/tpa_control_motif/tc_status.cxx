#include <tpa_control.hxx>
#include <Xm/TextF.h>
#include <server_load_util.hxx>
#include <stdlib.h>

extern void delay_none_callback(Widget, XtPointer, XtPointer);

void
get_status()
{
	if (WarningMessageManaged) { /* if warning is up, don't do anything */
		return;
	}
	DEBUG_PRINT(stderr,"get_status()\n");
	if (old_current_tpa_num != current_tpa_num) {
		if (old_current_tpa_num != -1) close_hardware_drivers(old_current_tpa_num);
		old_current_tpa_num = current_tpa_num;
		drivers_valid = 0;
		if (current_tpa_num != -1) {
			drivers_valid = (OpenDriver(current_tpa_num) != -1); 
		}
		boot_prom_retry_cnt = 0;
	}
	if (drivers_valid && boot_prom_retry_cnt <= 3) { /* do the following hardware stuff only if the drivers are there */
		/* look for bootprom */
		int bp_ret = boot_prom_is_alive(current_tpa_num);
		if (bp_ret == -1) { /* boot prom is not alive, try again */
			DEBUG_PRINT(stderr,"get_status: bootprom not responding... trying again\n");
			boot_prom_retry_cnt++;
			if (boot_prom_retry_cnt > 3) { /* bootprom failed 3 times in a row */
				/* turn off auto updating */
				delay_none_callback(bootprom_info_box, NULL, NULL);
				ErrorMessage("BootProm not responding");
			} else {
				/* spawn_evReset(); */
				boot_prom_reset(current_tpa_num);
				WarningMessage("TPA CPU not responding... Resetting...", 
					(Current_TPA_type == FORCE88K_TPA ? 20 : 7));
			}
		} else boot_prom_retry_cnt = 0;
		boot_prom_valid = (bp_ret != -1);
		
		if (boot_prom_valid) { /* if bootprom is valid, then look for tpa_server running */
			/* wait until bootprom is not busy */
			while(boot_prom_state(current_tpa_num) == 1);/* boot_prom_state() returns 1 if bootprom is busy */
			/* boot_prom_state returns 0 if running */
			tpa_server_valid = (boot_prom_state(current_tpa_num) == 0);
		}
			
	}
}

void
update_status(Widget /* widget */, XtPointer /* client_data */, XEvent * /* event */)
{
	DEBUG_PRINT(stderr,"update_status()... WarningMessageManaged = %d BusErrorCnt = %d\n", 
			WarningMessageManaged, BusErrorCnt);
	if (AppShell == NULL || WarningMessageManaged) { /* if warning is up, don't do anything */
		return;
	}
	DEBUG_PRINT(stderr,"		drivers_valid=%d boot_prom_valid=%d(%d) tpa_server_valid=%d(%d)\n", 
			drivers_valid, boot_prom_valid,old_boot_prom_valid, 
			tpa_server_valid,old_tpa_server_valid);
	Arg args[2];
	XmString xmstr[3];
	xmstr[0] = XmStringCreateLtoR("Not Running", XmSTRING_DEFAULT_CHARSET);
	xmstr[1] = XmStringCreateLtoR("Running", XmSTRING_DEFAULT_CHARSET);

	/* Get the running status first */
	if (boot_prom_valid != old_boot_prom_valid) {
		XtSetArg(args[0], XmNlabelString, xmstr[(boot_prom_valid? 1 : 0)]);
		XtSetValues(boot_prom_running, args, 1);
		if (Current_TPA_type == MVM166_TPA) {
			xmstr[2] = XmStringCreateLtoR("MVME166 BootProm", XmSTRING_DEFAULT_CHARSET);
		} else {
			xmstr[2] = XmStringCreateLtoR("88K BootProm", XmSTRING_DEFAULT_CHARSET);
		}
		XtSetArg(args[0], XmNlabelString, xmstr[2]);
		XtSetValues(boot_prom_text, args, 1);
		XmStringFree(xmstr[2]);
		old_boot_prom_valid = boot_prom_valid;
	}
	if (tpa_server_valid != old_tpa_server_valid) {
		XtSetArg(args[0], XmNlabelString, xmstr[(tpa_server_valid? 1 : 0)]);
		XtSetValues(tpa_server_running, args, 1);
		old_tpa_server_valid = tpa_server_valid;
	}
	if (TTY_Xterm.still_alive() != old_tty_term_valid) {
		old_tty_term_valid = TTY_Xterm.still_alive();
		XtSetArg(args[0], XmNlabelString, xmstr[(old_tty_term_valid? 1 : 0)]);
		XtSetValues(tty_term_running, args, 1);
		XmStringFree( xmstr[0] );
		XmStringFree( xmstr[1] );
		xmstr[0] = XmStringCreateLtoR("Start TTY", XmSTRING_DEFAULT_CHARSET);
		xmstr[1] = XmStringCreateLtoR("Stop TTY", XmSTRING_DEFAULT_CHARSET);
		XtSetArg(args[0], XmNlabelString, xmstr[(old_tty_term_valid? 1 : 0)]);
		XtSetValues(start_tty_button, args, 1);
	}

	XmStringFree( xmstr[0] );
	XmStringFree( xmstr[1] );

	/* Now disable/enable buttons based on the status */
	XtSetArg(args[0], XmNsensitive, (drivers_valid ? TRUE : FALSE));
	XtSetValues(connect_radio, args, 1);
	XtSetArg(args[0], XmNsensitive, (drivers_valid && boot_prom_valid ? TRUE : FALSE));
	XtSetValues(reset_button, args, 1);
	XtSetArg(args[0], XmNsensitive, 
		((drivers_valid && boot_prom_valid && binary_file_valid && !tpa_server_valid)? TRUE : FALSE));
	XtSetValues(load_run_button, args, 1);

		
	XFlush(XtDisplay(AppShell));
}

void
update_binary_file(char *str)
{
	int ret = set_fullname(str);
	if (ret) {
		FILE *fp = fopen(current_filename,"r");
		if (fp == NULL) {
			ErrorMessage("cannot open tpa server binary file");
			binary_file_valid = 0;
		} else {
			DEBUG_PRINT(stderr,"update_binary_file(%s) : %s\n", 
					str, current_filename);
			if (!(Current_TPA_type == MVM166_TPA ?
				valid_bs3_file(fp, TmpBuf) : valid_cfe_file(fp, TmpBuf))) {
				ErrorMessage(TmpBuf);
				binary_file_valid = 0;
			} else {
				binary_file_valid = 1;
			}
			Arg args[2];
			XmString xmstr = XmStringCreateLtoR(TmpBuf, XmSTRING_DEFAULT_CHARSET);
			XtSetArg(args[0], XmNlabelString, xmstr);
			XtSetValues(XmMessageBoxGetChild( tpa_server_box, XmDIALOG_MESSAGE_LABEL), args, 1);
			XmStringFree(xmstr);
		}
	}
 
	XmTextFieldSetString(binary_down_file_text, current_filename);
}

int
update_tty(char *tty, int verbose)
{
        char *ret_str = TTY_Xterm.SetTTY(tty, verbose);
	if (ret_str != NULL) {
		strcpy(tpa_tty_ports[current_tpa_num],ret_str);
	        if (tty_dev_text != NULL) {
			XmTextReplace(tty_dev_text, (XmTextPosition) 0, XmTextGetLastPosition(tty_dev_text), 
				tpa_tty_ports[current_tpa_num]);
		}
		return 0;
	} else return -1;
}
