/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
#pragma once
#include "MSVSDefs.h"
#define METER_BOX 22
#define SSBA_AUTONUM -10000

extern BOOL g_passFlag;
extern UINT GetSlotNumber (void);

extern int InitializeMeter      (void);
extern UINT FindOviBoardInCage  (UINT slot);
