

#include <tpa_control.hxx>
#include <Xm/List.h>
#include <sysent.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

static char *old_current_file;
static int ReadOnlyTty = 0;
static char ProgramMessageBuf[2048];

extern void reset_callback(Widget, XtPointer, XtPointer);


static void
SetupLabels(char *message, char *button)
{
	Arg args[2];
	XmString xmstr[2];
	xmstr[0] = XmStringCreateLtoR(message, XmSTRING_DEFAULT_CHARSET);
	xmstr[1] = XmStringCreateLtoR(button, XmSTRING_DEFAULT_CHARSET);
	XtSetArg(args[0], XmNlabelString, xmstr[0]);
	XtSetValues(program_label_string, args, 1);
	XtSetArg(args[0], XmNlabelString, xmstr[1]);
	XtSetValues(XmSelectionBoxGetChild(program_bootprom_box, XmDIALOG_OK_BUTTON), args, 1);
	XmStringFree(xmstr[0]);
	XmStringFree(xmstr[1]);
}

void
SetupReprogramBootProm()
{
	if (!drivers_valid) {
		ErrorMessage("Must be on actual hardware to do this");
		EndReprogramBootProm();
		return;
	}
	if (Current_TPA_type != MVM166_TPA) {
		ErrorMessage("Must be a MVME166 TPA CPU to reprogram BootProm");
		EndReprogramBootProm();
		return;
	}
	set_timer(0);
	switch(program_action) { /* progress in stages, as the user answers question, the display will change */
	    case 0	:
		old_current_file = (char *) new char[strlen(current_filename)+2];
		strcpy(old_current_file, current_filename);

		set_fullname("BootProm.s3");
		DEBUG_PRINT(stderr,"SetupReprogramBootProm() %s\n", current_filename);
		XmTextSetString(XmSelectionBoxGetChild( program_bootprom_box, XmDIALOG_VALUE_TEXT), current_filename);

		SetupLabels(
			"This action reprograms the BootProm firmware in the TPA CPU\n\nAre you sure you want to do this?", 
			"Yes");
	        break;

	    case 1	:
		DEBUG_PRINT(stderr,"SetupReprogramBootProm() Stage %d\n", program_action);
		sprintf(ProgramMessageBuf,"The current BootProm is\n%s\n%s\n", 
			EV_NS(boot_prom_sccs(current_tpa_num)),
			EV_NS("Please make sure the BootProm you are loading is of a later revision"));
		SetupLabels(ProgramMessageBuf,"Continue");
	        break;

	    case 2	:
		DEBUG_PRINT(stderr,"SetupReprogramBootProm() Stage %d\n", program_action);
		sprintf(ProgramMessageBuf,"%s\n%s\n%s\n%s", 
			EV_NS("This will take ~7 minutes to finish."),
			EV_NS("Please do not interrupt the reprogramming process."),
			EV_NS("Turning off power or resetting the TPA CPU will erase all on board programmable firmware"),
			EV_NS("If this happens, the board must be returned to the plant for initial programming"));
		SetupLabels(ProgramMessageBuf,"Continue");
	        break;

	    case 3	:
		DEBUG_PRINT(stderr,"SetupReprogramBootProm() Stage %d\n", program_action);
		SetupLabels(
			"Resetting the TPA CPU to make sure it is in the correct state",
			"Continue");
		reset_callback(NULL, NULL, NULL);
	        break;

	    case 4	:
	    case 5	:
		DEBUG_PRINT(stderr,"SetupReprogramBootProm() Stage %d\n", program_action);
		get_status();
		if (drivers_valid && boot_prom_valid && !tpa_server_valid) {
			program_action++;	
			SetupReprogramBootProm();
		} else {
			sprintf(ProgramMessageBuf,"%s\n%s\n\n%s\n", 
				EV_NS("TPA CPU is still not in the correct state..."),
				EV_NS("Resetting again..."),
				EV_NS("Click Continue when done to proceed to the next step"));
			SetupLabels(ProgramMessageBuf, "Continue");
			spawn_evReset();
			WarningMessage("Resetting again...",(Current_TPA_type == FORCE88K_TPA ? 20 : 5));
		}
	        break;

	    case 6	:
		DEBUG_PRINT(stderr,"SetupReprogramBootProm() Stage %d\n", program_action);
		if (TTY_Xterm.still_alive()) {
			sprintf(ProgramMessageBuf,"%s\n%s", 
				EV_NS("Stopping your tty_term... "),
				EV_NS("Need to take over the serial console for reprogramming"));
			SetupLabels(ProgramMessageBuf,"Continue");
			TTY_Xterm.Stop();
			program_action--;	/* try again */
		} else {
			sprintf(ProgramMessageBuf,"%s", 
				EV_NS("Starting a ReadOnly tty_term to monitor the Programming Process. "));
			SetupLabels(ProgramMessageBuf,"Continue");
			ReadOnlyTty = 1;
			TTY_Xterm.Start(1);	/* start the tty_term with the readonly flag */
		}
	        break;

	    case 7	:
		DEBUG_PRINT(stderr,"SetupReprogramBootProm() Stage %d\n", program_action);
		if (drivers_valid && boot_prom_valid && !tpa_server_valid) {
			sprintf(ProgramMessageBuf,"%s\n%s\n%s\n%s\n\n%s", 
				EV_NS("Three things will happen here:"),
				EV_NS(" 1. The BootProm.s3 listed below will be downloaded to the TPA CPU"),
				EV_NS(" 2. The TPA CPU will be instructed to program that into its Flash EPROM"),
				EV_NS(" 3. The board will reset"),
				EV_NS("This will take up to 4 min to complete. The tool will not respond for that period"));
			SetupLabels(ProgramMessageBuf,"REPROGRAM");
			DEBUG_PRINT(stderr,"Open port %s\n", tpa_tty_ports[current_tpa_num]);
			int serial = open(tpa_tty_ports[current_tpa_num], O_WRONLY);
			if (serial == -1 ) { /* cannot open the serial port */
				perror("open: tty -");
				ErrorMessage("Cannot Open serial port");
				EndReprogramBootProm();
			} else {
				boot_prom_stop(current_tpa_num);
				/* load the bootprom */
				TmpBuf[0] = (char) 13;
				TmpBuf[1] = (char) 0;
				sleep(1);
				if (write(serial, TmpBuf, strlen(TmpBuf)) == -1) perror("write");
	
				if (!load_tpa_server((unsigned long) tpa_addr)) { /* load the binary file */
					ErrorMessage("Cannot load the BootProm binary file");
					EndReprogramBootProm();
					break;
				}
				/* tell the TPA CPU to run the bootprom */
				int cnt = 0;
				TmpBuf[cnt++] = 'g';
				TmpBuf[cnt++] = ' ';
				TmpBuf[cnt++] = '1';
				TmpBuf[cnt++] = '0';
				TmpBuf[cnt++] = '0';
				TmpBuf[cnt++] = '0';
				TmpBuf[cnt++] = '0';
				TmpBuf[cnt++] = (char) 13;
				TmpBuf[cnt++] = (char) 10;
				TmpBuf[cnt++] = (char) 0;
				if (write(serial, TmpBuf, strlen(TmpBuf)+1) == -1) perror("write");
				sleep(1);
				/* just wait */
				WarningMessage("Reprogramming BootProm", 240);
				SetupLabels(ProgramMessageBuf,"Continue");
			}
		} else {
			ErrorMessage("Something is not right with the TPA CPU.\nIt will not stay in expected reset mode");
			EndReprogramBootProm();
		}
		break;

	    case 8	:
		DEBUG_PRINT(stderr,"SetupReprogramBootProm() Stage %d\n", program_action);
		sprintf(ProgramMessageBuf,"Reprogramming is succesful\n  The BootProm is now:\n%s\n", 
			EV_NS(boot_prom_sccs(current_tpa_num)));
		SetupLabels(ProgramMessageBuf,"End");
		TTY_Xterm.Stop();
	        break;

	    default :
		EndReprogramBootProm();
		break;
	}
}


void
EndReprogramBootProm()
{

	if (ReadOnlyTty) {
		TTY_Xterm.Stop();
	}
	set_fullname(old_current_file);
	program_action = 0;
	delete old_current_file;
	set_timer((int) 1000);
	XtUnmanageChild(program_bootprom_box);
}
