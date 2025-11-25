/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
#ifdef WIN32
#include "resource.h"
DRIVER_API BOOL CheckDutSite(void);
#else
DRIVER_API int DutSiteCheck(int slot, VERIFY_TYPE type, unsigned long * abort_flag);
#endif
