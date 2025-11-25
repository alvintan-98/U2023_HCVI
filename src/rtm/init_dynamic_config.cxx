/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.

    File: init_dynamic_config.cxx

    Created:  Mark Deome,  Date 9-5-90

    Purpose: Attachment and initialization of dynamic config shared memory segment.

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
	3-25-93   vas   Revised for Delta Series
       12-17-96   vas   Revised for Delta NT (SPR LTXtr08407).

   ***************************************************************************** */
#include <stdio.h>
#include <stdlib.h>
#include <reg_arrays.h>
#include <dynamic_config.h>
#include <primitives.h>
#include <BaseSharedObject.hxx>
#include <string.h>

inline const char *Indent (int indent) {
    return BaseSharedObject::Indent (indent);
};

void evD_config_struct::
Init ()
{
    int ii = 0;
    for (ii = 0; ii < MAX_DPS; ii++)
	dps_type[ii] = 0;
    for (ii = 0; ii < MAX_PMU; ii++) {
	pmu_limit_lo[ii] = 0.0;
	pmu_limit_hi[ii] = 0.0;
	pmu_force_index[ii] = 0;
    }
    for (ii = 0; ii < MAX_PINS; ii++) {
	dvl_level[ii] = 0.0;
	dvh_level[ii] = 0.5;
    }
    level_i_index = 0;

    InitCompositeDps();
    InitCompositeCps();
    InitCompositePowerVI();
    ManagedPower = 0;
};				       /* evD_config_struct::Init() */


void evD_config_struct::
InitCompositeDps() 
{
    for (int ii = 0; ii < EV_DIM(CompositeDps); ii++)
	CompositeDps[ii] = 1;
}

void evD_config_struct::
InitCompositeCps() 
{
    for (int ii = 0; ii < EV_DIM(CompositeCps); ii++)
	CompositeCps[ii] = 1;
}

void evD_config_struct::
InitCompositePowerVI() 
{
    for (int ii = 0; ii < EV_DIM(CompositePowerVI); ii++)
	CompositePowerVI[ii] = 1;
}

void evD_config_struct::
DebugDump (FILE * fout, unsigned int indent, const char *) const
{
    fprintf (fout, "%sevD_config_struct::DebugDump() this=%0*tx\n", EV_NS(Indent (indent)), int(sizeof(this)<<1), (uintptr_t)this);//32_to_64 porting
	int ii = 0;
	for (ii = 0; ii < MAX_DPS; ii++)
	    fprintf (fout, "%sdps_type[%d]=%d\n", EV_NS(Indent (indent + 1)), ii, dps_type[ii]);

	for (ii = 0; ii < MAX_PMU; ii++) {
	    fprintf (fout, "%sPmu[%d]\tlimit_lo=%g\tlimit_hi=%g\tforce_index=%d\n", EV_NS(Indent (indent + 1)), ii, pmu_limit_lo[ii], pmu_limit_hi[ii], pmu_force_index[ii]);
	}

	for (ii = 0; ii < MAX_PINS; ii++) {
	    fprintf (fout, "%sPin %3d: DVL=%g\tDVH=%g\n", EV_NS(Indent (indent + 1)), ii, dvl_level[ii], dvh_level[ii]);
	}
	fprintf (fout, "%slevel_i_index=%d\n", EV_NS(Indent (indent + 1)), level_i_index);
    fprintf (fout, "%sT1Retrigger = %sS, T2Retrigger = %sS, T2toT1Retrigger = %sS\n", 
                EV_NS(Indent (indent)), EV_NS(feng (T1Retrigger, 0)), EV_NS(feng (T2Retrigger, 0)), EV_NS(feng (T2toT1Retrigger, 0)));
    fprintf (fout, "%sT2toT1Nominal = %sS, MinPulseWidth = %sS, MarkerLSB = %sS\n", 
                EV_NS(Indent (indent)), EV_NS(feng (T2toT1Nominal, 0)), EV_NS(feng (MinPulseWidth, 0)), EV_NS(feng (MarkerLSB, 0)));
    fprintf (fout, "%sPeriodLSB = %sS\n", 
                EV_NS(Indent (indent)), EV_NS(feng (PeriodLSB, 0)));
    fprintf (fout, "%sLimTSPERIODLo = %sS, LimTSPERIODHi = %sS\n", 
                EV_NS(Indent (indent)), EV_NS(feng (LimTSPERIODLo, 0)), EV_NS(feng (LimTSPERIODHi, 0)));
    for (int ii = 0; ii < EV_DIM(CompositeDps); ii++)
	fprintf (fout, "%sCompositeDps[%d] = %d\n", EV_NS(Indent (indent)), ii, CompositeDps[ii]);

    fprintf (fout, "%sEnd of evD_config_struct::DebugDump() this=%0*tx\n", EV_NS(Indent (indent)), int(sizeof(this)<<1), (uintptr_t)this);//32_to_64 porting
};				       /* DebugDump() */

/* ***************************************************************************** */
/* Methods for RegSend/Cap 32-bit mode DVM pattern exec error checking.
 * ***************************************************************************** */

void evD_config_struct::
SetRegSendEnable (intptr_t RegSendHandle, int16 NumBds, int16 *RegSendBdArr, bool *RegSendBitMode)
{
    //RegSendHandle; NumBds; RegSendBdArr; RegSendBitMode;
    if ((NumBds > 0) && (NumBds <= MAX_CPM_BOARDS) && (RegSendBdArr != NULL) && (RegSendBitMode != NULL)) {
	for (int i = 0; i < NumBds; i++) {
	    int bd_idx = RegSendBdArr [i];
	    if ((bd_idx >= 0) && (bd_idx < MAX_CPM_BOARDS)) {
		RegSend32BitMode [bd_idx] = RegSendBitMode [i];
		RegSendHandleArr [bd_idx] = RegSendHandle;
	    }
	}
    }
}
/* ***************************************************************************** */

void evD_config_struct::
ClearRegSendEnable (intptr_t RegSendHandle, int16 NumBds, int16 *RegSendBdArr)
{
    //RegSendHandle; // to avoid compilation warning/error message
    //NumBds;        // to avoid compilation warning/error message
    //RegSendBdArr;  // to avoid compilation warning/error message
    if ((NumBds > 0) && (NumBds <= MAX_CPM_BOARDS) && (RegSendBdArr != NULL)) {  // Clear only given board data
	for (int i = 0; i < NumBds; i++) {
	    int bd_idx = RegSendBdArr [i];
	    if ((bd_idx >= 0) && (bd_idx < MAX_CPM_BOARDS) && (RegSendHandle == RegSendHandleArr [bd_idx])) { // Only clear when the handles are same.
		RegSend32BitMode [bd_idx] = false; // 16-bit mode as default
		RegSendHandleArr [bd_idx] = 0;     // Default value
	    }
	}
    }
}

/* ***************************************************************************** */

void evD_config_struct::
ClearAllRegSendEnable ()
{
    for (int i = 0; i < MAX_CPM_BOARDS; i++) {  // Clear all board data
	RegSend32BitMode [i] = false; // 16-bit mode as default
	RegSendHandleArr [i] = 0;     // Default value
    }
}

/* ***************************************************************************** */

void evD_config_struct::
SetRegCapEnable    (intptr_t RegCapHandle, int16 NumBds, int16 *RegCapBdArr, bool *RegCapBitMode)
{
    //RegCapHandle;  // to avoid compilation warning/error message
    //NumBds;        // to avoid compilation warning/error message
    //RegCapBdArr;   // to avoid compilation warning/error message
    //RegCapBitMode; // to avoid compilation warning/error message
    if ((NumBds > 0) && (NumBds <= MAX_CPM_BOARDS) && (RegCapBdArr != NULL) && (RegCapBitMode != NULL)) {
	for (int i = 0; i < NumBds; i++) {
	    int bd_idx = RegCapBdArr [i];
	    if ((bd_idx >= 0) && (bd_idx < MAX_CPM_BOARDS)) {
		RegCap32BitMode [bd_idx] = RegCapBitMode [i];
		RegCapHandleArr [bd_idx] = RegCapHandle;
	    }
	}
    }
}
/* ***************************************************************************** */

void evD_config_struct::
ClearRegCapEnable (intptr_t RegCapHandle, int16 NumBds, int16 *RegCapBdArr)
{
    //RegCapHandle; // to avoid compilation warning/error message
    //NumBds;       // to avoid compilation warning/error message
    //RegCapBdArr;  // to avoid compilation warning/error message
    if ((NumBds > 0) && (NumBds <= MAX_CPM_BOARDS) && (RegCapBdArr != NULL)) {  // Clear only given board data
	for (int i = 0; i < NumBds; i++) {
	    int bd_idx = RegCapBdArr [i];
	    if ((bd_idx >= 0) && (bd_idx < MAX_CPM_BOARDS) && (RegCapHandle == RegCapHandleArr [bd_idx])) { // Only clear when the handles are same.
		RegCap32BitMode [bd_idx] = false; // 16-bit mode as default
		RegCapHandleArr [bd_idx] = 0;     // Default value
	    }
	}
    }
}

/* ***************************************************************************** */

void evD_config_struct::
ClearAllRegCapEnable ()
{
    for (int i = 0; i < MAX_CPM_BOARDS; i++) {  // Clear all board data
	RegCap32BitMode [i] = false; // 16-bit mode as default
	RegCapHandleArr [i] = 0;     // Default value
    }
}

/* ***************************************************************************** */
