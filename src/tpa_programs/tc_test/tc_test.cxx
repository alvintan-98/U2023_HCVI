/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

	Module: tc_main	Test module for the TC & TPA communications.

	Created: Don Organ - July 5, 1989

	Purpose: To test the software involved in the TC to TPA
		communication.

	History:
	   3-26-93  vas  Revised for Delta Series

 ***************************************************************************/

#include <stdio.h>
#include <sys/types.h>
#include <sysent.h>
#include <time.h>
#include <sys/mman.h>
#include <sys/file.h>
#include <sys/ioctl.h>
#include <shmem_struct.h>
#include <tpa.h>
#include <tpa_ioctl.h>
#include <fifo.h>
#include <reg_arrays.h>
#include <primitives.h>
#include <reg_sim.h>
#include <statement_id.h>
#include <reg_arrays.h>
#include <param_interchange.h>
#include <car.h>
#include <TestProg.hxx>
#include <rtm.hxx>
#include <symtab.hxx>
#include <rtls_stubs.h>
#include <rtus_stubs.h>
#include <rtts_stubs.h>
#include <rtls_bit_codes.h>
#include <server_vector.h>
#include <ev_bft.h>

/* MMC 3/7/94 - add for unistd */
#ifdef mmcok4xy
#include <unistd.h>
#endif
/* MMC */

#define MY_VERSION "8.3"

/**** LOCAL STATIC DECLARATIONS *******/
static void     DoCAR(int tpa_num);
static void     TestBFT();
static void     RunCAR(int tpa_num, int pin, int num, tr_float_t * writes);
static void     LoadCAR(int pin, tr_float_t * writes);

int ev_i_am_ghost = 1;


#define  SYNC_TIME_SAMPLES 100000	/* # of synchronous TPA-RPC to
					 * average  to yield time measurement */
#define ASYNC_TIME_SAMPLES 500000	/* # of asynchronous TPA-RPC to
					 * average  to yield time measurement */


static int      tpa_num = 0;

/*-------------------------------------------
	tr_main()
  -------------------------------------------*/
int
tr_main(int argc, char *argv[])
{

	int             ii;

	int             mask = 0;
	ev_Car         *TestCAR;
/* MMC 3/7/94 - cast from pid_t to int */
#ifdef mmcok4xy
	int		TestNumber = (int)getpid();
#else
	int		TestNumber = getpid();
#endif
/* MMC */

	fprintf(stderr, "Starting in tr_main()\n");
	mask = tr_sp->s_tpa;
	tpa_num = 0;

	while (mask & 1) {
		SharedMemory::lock shmLock;	/* get TC semaphore */
		ev_tpa_pause(tpa_num);	/* reset the TPA */
		ev_tpa_resume(tpa_num);
		TR_SwitchTestProgram(-1);	/* New test program */

		fprintf(stderr, "Doing a simple loop back test. TPA NUMBER = %d\n", tpa_num);
		tr_tpa_cxt_init(tpa_num, tr_sp->tpa_map[tpa_num], current_test_program->GetProgNumber(), 0);
		tr_tpa_cxt_set(current_test_program->GetProgNumber());

		for (ii = 0; ii < 10; ii++) {
			fprintf(stderr, "Basic time test - most of the numbers should be the same :%d:\n", time((time_t *) 0));
			fprintf(stderr, "Main loop: %d, return value: %d\n", ii, tpa_echo(tpa_num, 100 + ii, 1, 1));
		}

		fprintf(stderr, "Testing pause and resume: Nothing should come out \n");
		EV_BREAK(EV_CAL_DEBUG, BIT_1, NO_BREAK_FUNCTION);
		ev_tpa_pause(tpa_num);
		for (ii = 0; ii < 10; ii++) {
			tpa_echo(tpa_num, 100 + ii, 0, 1);
		}

		TestCAR = ev_alloc_micro_packet(tpa_num, 10, &ii);

		fprintf(stderr, "                        : Things should come out now\n");
		EV_BREAK(EV_CAL_DEBUG, BIT_1, NO_BREAK_FUNCTION);
		ev_tpa_resume(tpa_num);
		for (ii = 0; ii < 10; ii++) {
			tpa_echo(tpa_num, 100 + ii, 0, 1);
		}
		EV_BREAK(EV_CAL_DEBUG, BIT_1, NO_BREAK_FUNCTION);

		EV_BREAK(EV_CAL_DEBUG, BIT_23, 
			(fprintf(stderr,"Doing a test to see if it quits!\n\n"),
				tr_tpa_quit(tpa_num)) );

		EV_BREAK(EV_CAL_DEBUG, BIT_1, NO_BREAK_FUNCTION);

		EV_BREAK(EV_CAL_DEBUG, BIT_4, DoCAR(tpa_num));

		TestBFT();
		DoCAR(tpa_num);

		{
			SharedMemory::lock shmLock;
			read_int(TTMODE,0);
			read_int(TTAMODE,0);
			read_int(TLMODE,0);
			read_int(TLAMODE,0);
			read_int(TTBID,0);
			read_int(TLBID,0);
			write_int(TTAMODE, 0, 0xC000);
			read_int(TTMODE,0);
			read_int(TTAMODE,0);
			write_int(TTAMODE, 0, 0);
			read_int(TTMODE,0);
			read_int(TTAMODE,0);

			/* just a delay */
			tr_float_t Time = (tr_float_t) 0;
			for(int cnt = 0; cnt < 100; cnt++) {
				ev_ss_close();
				write_float(TTDLY, 0, Time);
				ev_ss_close();
				Time = Time + 0.00001; /* 10 us */
			}
			Time = 0.0;
			for(cnt = 0; cnt < 100; cnt++) {
				ev_ss_close();
				write_float(TTSDLY, 0, Time);
				read_int(TLAMODE, 0);
				Time = Time + 0.001; /* 1 ms */
				write_int(TTWDLY, 0, 0);
				ev_ss_close();
			}
		}


		EV_BREAK(EV_CAL_DEBUG, BIT_1, NO_BREAK_FUNCTION);
		/* Do some time measurements. */
		{
			int             loop;
			int             cnt;
			time_t          start, stop;
			float           average;

			fprintf(stderr, "Starting a timing loop of %d asynchronous calls.\n", ASYNC_TIME_SAMPLES);
			start = time((time_t *) 0);
			for (loop = 0; loop < ASYNC_TIME_SAMPLES;) {
				if ((loop % 64000) == 0)
					fprintf(stderr, "%d\n", loop);
				tpa_echo(tpa_num, ++loop, 0, (loop & 0xffff) == 0);
				tpa_echo(tpa_num, ++loop, 0, (loop & 0xffff) == 0);
				tpa_echo(tpa_num, ++loop, 0, (loop & 0xffff) == 0);
				tpa_echo(tpa_num, ++loop, 0, (loop & 0xffff) == 0);
				tpa_echo(tpa_num, ++loop, 0, (loop & 0xffff) == 0);
				tpa_echo(tpa_num, ++loop, 0, (loop & 0xffff) == 0);
				tpa_echo(tpa_num, ++loop, 0, (loop & 0xffff) == 0);
				tpa_echo(tpa_num, ++loop, 0, (loop & 0xffff) == 0);
				tpa_echo(tpa_num, ++loop, 0, (loop & 0xffff) == 0);
				tpa_echo(tpa_num, ++loop, 0, (loop & 0xffff) == 0);
			}	/* for loop */
			cnt = tpa_echo(tpa_num, loop, 1, 1);
			if (cnt != loop)
				fprintf(stderr, "ERROR! %d != %d (%s %d)\n", 
					loop, cnt, EV_NS(__FILE__), __LINE__);
			stop = time((time_t *) 0);
			average = (float) (stop - start) / (float) loop;
			fprintf(stderr, "Asynchronous Average = %sS\n", EV_NS(feng(average, 3)));
		}



		{
			int             loop;
			int             cnt;
			time_t          start, stop;
			float           average;

			start = time((time_t *) 0);
			fprintf(stderr, "Starting a timing loop of %d synchronous calls.\n", SYNC_TIME_SAMPLES);
			for (loop = 0; loop < SYNC_TIME_SAMPLES;) {
				cnt = tpa_echo(tpa_num, ++loop, 1, (loop & 0xfff) == 0);
				cnt = tpa_echo(tpa_num, ++loop, 1, (loop & 0xfff) == 0);
				cnt = tpa_echo(tpa_num, ++loop, 1, (loop & 0xfff) == 0);
				cnt = tpa_echo(tpa_num, ++loop, 1, (loop & 0xfff) == 0);
				cnt = tpa_echo(tpa_num, ++loop, 1, (loop & 0xfff) == 0);
				cnt = tpa_echo(tpa_num, ++loop, 1, (loop & 0xfff) == 0);
				cnt = tpa_echo(tpa_num, ++loop, 1, (loop & 0xfff) == 0);
				cnt = tpa_echo(tpa_num, ++loop, 1, (loop & 0xfff) == 0);
				cnt = tpa_echo(tpa_num, ++loop, 1, (loop & 0xfff) == 0);
				cnt = tpa_echo(tpa_num, ++loop, 1, (loop & 0xfff) == 0);
				if (cnt != loop)
					fprintf(stderr, "ERROR! %d != %d (%s %d)\n", 
					     loop, cnt, EV_NS(__FILE__), __LINE__);
			}	/* for loop */
			stop = time((time_t *) 0);
			average = (float) (stop - start) / (float) loop;
			fprintf(stderr, "Synchronous Average = %sS\n", EV_NS(feng(average, 3)));
		}
		tpa_num++;
		mask = mask >> 1;

	}

}


/***** GOT this stuff from car.ttc *****/

/*-------------------------------------------
        Global Data
  -------------------------------------------*/

static int32    regs[] = {EVp_VIL, EVp_VIH, EVp_VOL, EVp_VOH, EVp_IOH, EVp_IOL, EVp_VREF};
static tr_float_t dummy[] = {0.0, 0.5, 0.0, 0.0, -1.0e-3, 4.0e-5, 0.0};
static int      pins[] = {1, 8, 9, 5, 3, 19, 11, 0};
tr_float_t      reads[9];
int32           trans_num;
static int      bft_nums[] = {10, 2, 100, 23, 0, 0, 0, 0};
static int      CurBFT = 0;
static ev_cal_type ev_cal_vals[200];

static int      Tss_nums[] = {3, 4, 0, -1};

#ifdef MM
static reg_names names[8] = {
	FTDT1, FTDT2, FTDT3, FTDT4,
RECT1, RECT2, CGDELA, CGWIDA};
#endif

#define MICRO_SIZE	9	/* data plus header */

ev_Car         *TestCAR;

static void
LoadCAR(int pin, tr_float_t * writes)
{
	int             count;
	TestCAR[1].car.resource = EVp_SETBFT;
	TestCAR[1].car.instance = 0;
	TestCAR[1].car.value = bft_nums[CurBFT];	/* set the thing to
							 * standard cal */
	TestCAR[1].car.range = 0.0;
	CurBFT = (CurBFT + 1) & 0x7;

	for (count = 2; count < MICRO_SIZE; count++) {
		TestCAR[count].car.resource = regs[count - 1];
		TestCAR[count].car.range = 0;
		if (pin > 0 || (count + 1) == MICRO_SIZE) {
			TestCAR[count].car.instance = pin;
			TestCAR[count].car.value = writes[count - 1];
			EV_BREAK(EV_CAL_DEBUG, BIT_2,
			    fprintf(stderr, "(%4x) PUT in 0x%08x 0x%08x \n",
				    count, pin, writes[count - 1]));
		} else {
			TestCAR[count].car.instance = -1 * pin;
			TestCAR[count].car.value = dummy[count - 1];
			EV_BREAK(EV_CAL_DEBUG, BIT_2,
			    fprintf(stderr, "(%4x) PUT in 0x%08x 0x%08x \n",
				    count, -1 * pin, writes[count - 1]));
		}
		TestCAR[0].header.last_written = count;
	}
	if (pin < 0) {
		levels(-1 * pin, writes[0], writes[1], writes[2],
		       writes[3], writes[4], TR_NO_FLOAT, writes[5],
		       TR_NO_FLOAT, writes[6], __FILE__, __LINE__, TRUE);
		tr_tpa_quit(-1);
	}
	EV_BREAK(EV_CAL_DEBUG, BIT_2,
		 fprintf(stderr, "Loaded 0x%08x packets \n",
			 TestCAR[0].header.last_written));
}


static void
RunCAR(int tpa_num, int pin, int num, tr_float_t * writes)
{
	int             count;
	char            Wrote[20];
	char            Read[20];

	TestCAR = ev_alloc_micro_packet(tpa_num, MICRO_SIZE, &trans_num);
	fprintf(stderr, "allocated car_array : header.size 	= %d\n", TestCAR[0].header.size);
	fprintf(stderr, "                      header.magic 	= %x\n", TestCAR[0].header.magic);


	LoadCAR(pin, writes);
	if (pin > EV_GROUP_START) {
		int             cnt = 0;
		while ((pin = pins[cnt++]) != 0) {
			if (pin < 0) {
				get_levels(-1 * pin, &reads[0],
					   &reads[1], &reads[2],
					   &reads[3], &reads[4],
					   &reads[7], &reads[5],
					   &reads[8], &reads[6], __FILE__, __LINE__, TRUE);
			} else {
				get_levels(pin, &reads[0],
					   &reads[1], &reads[2],
					   &reads[3], &reads[4],
					   &reads[7], &reads[5],
					   &reads[8], &reads[6], __FILE__, __LINE__, TRUE);
			}
			EV_BREAK(EV_CAL_DEBUG, BIT_2,
				 fprintf(stderr, "IOL range=%10.5e IOH range=%10.5e\n",
					 reads[7], reads[8]));
			for (count = 0; count < MICRO_SIZE - 2; count++) {
				sprintf(Wrote, "%5.2e", writes[count]);
				sprintf(Read, "%5.2e", reads[count]);

				if (strcmp(Wrote, Read)) {
					fprintf(stderr, "ERROR: ");
					fprintf(stderr, "resource(%4d):  wrote %10.5e - read %10.5e\n",
						regs[count], writes[count], reads[count]);
					fprintf(stderr, "%s %s\n", EV_NS(Wrote), EV_NS(Read));
				}
				EV_BREAK(EV_CAL_DEBUG, BIT_2,
					 fprintf(stderr, "resource(%4d):  wrote %10.5e - read %10.5e\n",
				 regs[count], writes[count], reads[count]));
			}
		}
	} else {
		if (pin < 0) {
			get_levels(-1 * pin, &reads[0],
				   &reads[1], &reads[2],
				   &reads[3], &reads[4],
				   &reads[7], &reads[5],
			    &reads[8], &reads[6], __FILE__, __LINE__, TRUE);
		} else {
			get_levels(pin, &reads[0],
				   &reads[1], &reads[2],
				   &reads[3], &reads[4],
				   &reads[7], &reads[5],
			    &reads[8], &reads[6], __FILE__, __LINE__, TRUE);
		}
		EV_BREAK(EV_CAL_DEBUG, BIT_2,
		  fprintf(stderr, "IOL range = %10.5e IOH range = %10.5e\n",
			  reads[7], reads[8]));
		for (count = 0; count < MICRO_SIZE - 2; count++) {
			sprintf(Wrote, "%5.2e", writes[count]);
			sprintf(Read, "%5.2e", reads[count]);

			if (strcmp(Wrote, Read)) {
				fprintf(stderr, "ERROR: ");
				fprintf(stderr, "resource(%4d):  wrote %10.5e - read %10.5e\n",
				  regs[count], writes[count], reads[count]);
				fprintf(stderr, "%s %s\n", EV_NS(Wrote), EV_NS(Read));
			}
			EV_BREAK(EV_CAL_DEBUG, BIT_2,
				 fprintf(stderr, "resource(%4d):  wrote %10.5e - read %10.5e\n",
				 regs[count], writes[count], reads[count]));
		}
	}
}


static void
DoCAR(int tpa_num)
{
	static tr_float_t zeros[] = {0.0, 0.5, 0.0, 0.0, -1.0e-3, 3.0e-5, 0.0};
	static tr_float_t val1s[] = {-1.0, 1.0, 2.0, 3.0, -18.0e-3, 1.8e-3, 4.0};
	static tr_float_t val2s[] = {3.3, 4.0, 2.123, -1.535, -236e-6, 18.972e-3, 1.782};

	static int      pin[] = {9, -7, -10, 11, -2, 8, 0};
	int             count;
	int             test_number = 1;

	fprintf(stderr, "Doing some Micro fifo tests ...\n");
	tr_sp->dc_conf_key = 0;	/* cause update of dynamic config */
	SharedMemory::lock shmLock;
	tester_ready();		/* resolve configuration */
	set_pin_map((tr_int_array) NULL, (tr_int_array) NULL, (int *) NULL, EV_MAX_HW_RESOURCES);

	for (count = 0; pin[count] != 0; count++) {
		RunCAR(tpa_num, pin[count], test_number++, zeros);
		RunCAR(tpa_num, pin[count], test_number++, val1s);
		RunCAR(tpa_num, pin[count], test_number++, val2s);
	}

	fprintf(stderr, "Testing loading pin groups...");
	load_pin_group(EV_GROUP_START + 10, pins, 7);	/* load a pin group */
	do {
		RunCAR(tpa_num, EV_GROUP_START + 10, test_number++, zeros);
		RunCAR(tpa_num, EV_GROUP_START + 10, test_number++, val1s);
		RunCAR(tpa_num, EV_GROUP_START + 10, test_number++, val2s);
	} while EV_BREAK
	(EV_CAL_DEBUG, BIT_0, NO_BREAK_FUNCTION);

	EV_BREAK(EV_CAL_DEBUG, BIT_1, RunCAR(tpa_num, EV_GROUP_START + 10, test_number++, zeros));

	EV_BREAK(EV_CAL_DEBUG, BIT_1, NO_BREAK_FUNCTION);

	fprintf(stderr, "Done with micro fifo ... \n");
	tr_tester_start(DISCONN);
	system_reset(RESET_NORM, __FILE__, __LINE__);
}


#
static void
TestBFT()
{
#ifdef MM
	int             cnt;
	int             index;
	int             tss_index;
	int             reg_index = 0;
	ev_cal_type     Val = 1.0e-3;

	for (cnt = 0; bft_nums[cnt] > 0; cnt++) {
		ev_bft_alloc(bft_nums[cnt]);


		int             cal_index = 0;
		for (index = 0; pins[index] > 0; index++) {
			for (reg_index = 0; reg_index < 8; reg_index++) {
				for (tss_index = 0; Tss_nums[tss_index] != -1; tss_index++) {
					ev_bft_stuff(
						     bft_nums[cnt],
						     names[reg_index],
						     pins[index],
						     Tss_nums[tss_index],
						     Val);
					ev_cal_vals[cal_index++] = Val;
					Val = Val + 1.0e-3;
				}
			}
		}
		cal_index = 0;
		for (index = 0; pins[index] > 0; index++) {
			for (reg_index = 0; reg_index < 8; reg_index++) {
				for (tss_index = 0; Tss_nums[tss_index] != -1; tss_index++) {
					Val = ev_bft_get(tpa_num,
							 bft_nums[cnt],
							 names[reg_index],
							 pins[index],
						       Tss_nums[tss_index]);
					EV_BREAK(EV_CAL_DEBUG, BIT_3,
						 fprintf(stderr, "%g %g (%d) %d %d %d %d\n",
							 ev_cal_vals[cal_index], Val, cal_index,
							 bft_nums[cnt],
							 names[reg_index],
							 pins[index],
						      Tss_nums[tss_index]));
					if (ev_cal_vals[cal_index] != Val) {
						fprintf(stderr, "ERROR %g != %g (%d) %d %d %d %d\n",
							ev_cal_vals[cal_index], Val, cal_index,
							bft_nums[cnt],
							names[reg_index],
							pins[index],
							Tss_nums[tss_index]);
						getchar();
						getchar();
						getchar();
						getchar();
						getchar();
					}
					cal_index++;
				}
			}
		}

	}
	for (cnt = 0; bft_nums[cnt] > 0; cnt++) {
		ev_bft_finished(bft_nums[cnt]);
	}
#endif
}
