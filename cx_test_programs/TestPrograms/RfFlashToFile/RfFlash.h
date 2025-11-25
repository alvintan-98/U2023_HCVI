/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

//------------------------------------------------------------------------------
// Read/Write a generic flash page.
// Read does not check validity of data, and cannot "fail".
// Page writes are verified by read the page back and comparing.
// Users of Dut Site Flash pages should create their own verification scheme (i.e. checksum).
//------------------------------------------------------------------------------
#include "GIDrivers.h"

extern STISTATUS ReadDutFlashPage (UINT chip, UINT page, unsigned char* pageData);
extern STISTATUS WriteDutFlashPage(UINT chip, UINT page, unsigned char* pageData);
