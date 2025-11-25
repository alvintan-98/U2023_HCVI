//
// Copyright (C) LTX Corporation, Westwood, MA 2004
//               ALL RIGHTS RESERVED
//
// Author: Alexei Goriainov
// Module: EVm_PatternLoadDebug.h
// Created: Apr 21, 2004
// Description:
//		Internal functions used in pattern loader debugging and testing
// History:
//    01-31-2005  agoriain  Initial version

#ifndef EVM_PATTERNLOADDEBUG_H
#define EVM_PATTERNLOADDEBUG_H

#include <Pgid.hxx>
#include "EVm_Include.h"

MSD_ETIC_API MSD_STATUS msd_pattern_list_dump();
MSD_ETIC_API MSD_STATUS msd_timing_set_list_dump();
MSD_ETIC_API MSD_STATUS msd_pattern_labels_dump(const char* patternName);

MSD_ETIC_API MSD_STATUS msd_pattern_dpm_dump(const char* patternName);
MSD_ETIC_API MSD_STATUS msd_pattern_cpm_dump(const char* patternName);
MSD_ETIC_API MSD_STATUS msd_dpm_dump(const EV_Pgid pgid, unsigned int startAddr, unsigned int numVectors);
MSD_ETIC_API MSD_STATUS msd_cpm_dump(const EV_Pgid pgid, unsigned int startAddr, unsigned int numVectors);
MSD_ETIC_API MSD_STATUS msd_dpm_sim_dump(const EV_Pgid pgid, unsigned int startAddr, unsigned int numVectors);
MSD_ETIC_API MSD_STATUS msd_cpm_sim_dump(const EV_Pgid pgid, unsigned int startAddr, unsigned int numVectors);
MSD_ETIC_API MSD_STATUS msd_pgid_dump(const EV_Pgid pgid);
MSD_ETIC_API MSD_STATUS msd_dpm_sim_read_data(reg_names reg, unsigned int startAddr, unsigned int numVectors, char result[]);
MSD_ETIC_API MSD_STATUS msd_read_dpm_vector_data(const EV_Pgid pgid, unsigned int startAddr, unsigned int numVectors, unsigned int* result);

#endif // EVM_PATTERNLOADDEBUG_H
