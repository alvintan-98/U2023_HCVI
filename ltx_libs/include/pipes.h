/*  PIPES.H  --   Used for communication between parent and child 
 *                processes through unnamed pipes.
 * 
 *  Copyright 1996, LTX Corporation, Westwood, MA
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~
 *
 *  96-11-14   willr   Created 
 */


#ifndef PIPES_H
#define PIPES_H

/* Prototypes */

int SpawnProgram(char *pgmname, char **args, int *PipeR, int *PipeW);

int ReadPipe(int PipeID, void *Buffer, int Length);

int WritePipe(int PipeID, void *Buffer, int Length);

#endif
