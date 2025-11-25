/*
 * labbrick_client.c
 *
 *  Created on: Apr 19, 2011
 *      Author: ael
 */


#include "labbrick.h"
#include <stdio.h>
#include <unistd.h>

int main()
{
	double frequency = 0.0;
	LabBrick_initialize_labbricks();
	LabBrick_SetFreq(1448, 9.0e9);
	LabBrick_SetLevel(1448, -7.5);
	unsigned freq_index = 0;
	for (freq_index = 0; freq_index < 200; freq_index++)
	{
		frequency = 5.0e9 + (20.0e6 * freq_index);
		LabBrick_SetFreq(1448, frequency);
		usleep(100*1000);
	}
	LabBrick_close_bricks();
	return 0;
}

void LabBrick_initialize_labbricks()
{
	labbrick_pipe = popen("/u/alonks/RF32/ExternalSource/LMS090/test","w");
	usleep(5*1000*1000);
	fflush(labbrick_pipe);
	usleep(1000*1000);
	return;
}

void LabBrick_close_bricks()
{
	fprintf(labbrick_pipe, "q \n");
	fflush(labbrick_pipe);
	fclose(labbrick_pipe);
	return;
}

void LabBrick_SetFreq(unsigned serialnum, double freq)
{
	fprintf(labbrick_pipe, "f, %u, %f\n", serialnum, freq);
	fflush(labbrick_pipe);
	usleep(1000);
	return;
}

void LabBrick_SetLevel(unsigned serialnum, double level)
{
	fprintf(labbrick_pipe, "l, %u, %f\n", serialnum, level);
	fflush(labbrick_pipe);
	usleep(1000);
	return;
}
