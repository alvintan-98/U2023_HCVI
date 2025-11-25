/********************************************************************************
	Boot.cxx

	BootProm's Main routine. After the BootProm initiallizes it sits here
	until an instruction is received.

	Mei-Mei Su
 ********************************************************************************/
#include <stdio.h>
#include <force_trap.h>
#include <BootProm.hxx>
#include <boot_io.h>
#include <tr_typedefs.h>

const char BootPromRelease[] = "8.15";


volatile int  TimerTickFlag = 0;		// used by (usleep()) to check if 
				// programmed time is up.
volatile int  CLK1_Flag = 1;		// 1, if the delay time is up. This is what the delays uses.
char BootBanner[256];		// Banner created by main to be printed and also 
				// sent back to the TC if requested.

volatile int  KeepLooping = 1;		// If flag is set then just loop, otherwise drop
				// out to the native board environment.

volatile int  BusErrorFlag = 0;		// Set to 1, if bus error occured .

volatile int  control_c_flag = 0;

volatile unsigned long go_address = 0;

unsigned long bad_server_vector = 0;

volatile ev_boot_io_struct *ev_boot_io_area;

unsigned long boot_routine_addr;

extern "C" {
int _INCHRW();
};

main()
{
	KeepLooping++;
	ConfigBoard(GetVMESlot());
	sprintf(BootBanner,"++++ TPA BOOT PROM v%s (MOTOROLA 166): Compiled %s %s\n", 
		EV_NS(BootPromRelease), EV_NS(__DATE__), EV_NS(__TIME__));
	SetupCache(0);
	reset_mux();
	boot_routine_addr = (unsigned long) boot_routine;
	while(KeepLooping) {
		if (!control_c_flag) {
			top_of_screen();
			printf("%s", EV_NS(BootBanner));
			unsigned long Num_Sec = SYSTEM_count / 10;
			unsigned long Num_Min = Num_Sec / 60;
			unsigned long Num_Hour = Num_Min / 60;
			printf("\tBoard running for %02d:%02d:%02d\n", 
					Num_Hour, Num_Min - (Num_Hour * 60), Num_Sec - (Num_Min * 60));
			DisplayConfig();
			Num_Sec = SYSTEM_count;
			Num_Sec = 45 + Num_Sec;
			while( !control_c_flag && !go_address && (SYSTEM_count < Num_Sec) ) {
				usleep(10000);
			}
		} else do_control_c();
		if (go_address) {
			YellowLED_On();
			top_of_screen();
			do_call(go_address);
			go_address = 0;
			YellowLED_Off();
		}
	}
}

const char *
EV_NS(const char *str)
{
   return str ? str : "(null)";
}
 
char *
EV_NS(char *str)
{
   return str ? str : "(null)";
}

