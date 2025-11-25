//******************************************************************************
//
//  Module : DvmChcdDutIOTest.cpp
//  Purpose: Source file for DvmChcd DutIoTest, used in both dctm_ck and connect_ck
//  Notes:
//
//******************************************************************************

#ifdef    WIN32
#include "StdAfx.h"
#endif /* WIN32 */

#include "Pca9501.h"
#include "memory.h"
#include "DvmChannelCard.h"     

static const int METER_BOX_GPIB_ADDR = 24;

static int g_SlotNum;
static int g_ChanNum;
static DvmChcd*  pDvmChcd;



