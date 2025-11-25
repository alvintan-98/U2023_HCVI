/*
 * labbrick_client.c
 *
 *  Created on: Apr 19, 2011
 *      Author: ael
*/

#include <stdio.h>

static FILE *labbrick_pipe;

void LabBrick_initialize_labbricks();

void LabBrick_close_bricks();

void LabBrick_SetFreq(unsigned serialnum, double freq);

void LabBrick_SetLevel(unsigned serialnum, double level);


