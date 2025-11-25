//
// Copyright (C) LTX Corporation, Westwood, MA 2005
//               ALL RIGHTS RESERVED
//
// Author: Todor Petrov
// Module: EVm_Init.h
// Created: July 1, 2005
// Description: Initialization routines for the MSD drivers.
//
// History:
//    10-1-2005  tkp   Initial version
//

#ifndef EVM_INIT_H
#define EVM_INIT_H

#include "FX1Stubs/EVm_VXetics.cpp"
#include "/vobs/ltx_drivers/msd/etic/EVm_Levels.h"
#include "/vobs/ltx_drivers/msd/etic/EVm_PatternExec.h"
#include "/vobs/ltx_drivers/msd/etic/EVm_RegSend.h"
#include "/vobs/ltx_drivers/msd/etic/EVm_Init.h"
#include "/vobs/ltx_drivers/msd/etic/EVm_ChanMap.h"
#include "/vobs/ltx_drivers/msd/etic/EVm_Profile.h"
#include "/vobs/ltx_drivers/msd/etic/EVm_WriteReg.h"
#include "/vobs/ltx_drivers/msd/etic/EVm_SyncBus.h"
#include "/vobs/ltx_drivers/msd/etic/EVm_Control.h"
#include "/vobs/src/include/Multi_Boolean.hxx"
#include "/vobs/src/include/GDT_Instrument.hxx"
#include "/vobs/ltx_drivers/msd/etic/EVm_GDT.h"
#include "/vobs/ltx_drivers/msd/etic/EVm_Capture.h"
#include "/vobs/ltx_drivers/msd/etic/EVm_Clocks.h"
#include "/vobs/ltx_drivers/msd/etic/EVm_ReadReg.h"
#include "/vobs/ltx_drivers/msd/etic/EVm_FailProc.h"
#include "/vobs/ltx_drivers/msd/etic/EVm_InstrumentShadow.h"
#include "/vobs/ltx_drivers/msd/etic/EVm_TimeSet.h"
#include "/vobs/src/include/Multi_Int32.hxx"
#include "/vobs/ltx_drivers/msd/etic/EVm_PatternLoad.h"
#include "/vobs/ltx_drivers/msd/etic/EVm_Include.h"
#include "/vobs/ltx_drivers/msd/etic/EVm_TMU.h"

MSD_FX1_ETIC_API(int EVm_InitOnUnload());

#endif
