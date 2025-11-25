/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

UINT GetSlot(void);
extern float wave1[];
extern float wave2[];

typedef struct 
{
	char *name;
	UINT length;
} LoadStruct;

extern const LoadStruct WAVE_LIST[16];