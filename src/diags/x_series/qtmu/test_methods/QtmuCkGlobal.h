//---------------------------------------------------------------------------------------------------------------------
// QtmuCkGlobal.h
//---------------------------------------------------------------------------------------------------------------------
// Revision History:
//
// 2006-05-22 cheil Created.
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
// GLOBAL VARIABLES
//---------------------------------------------------------------------------------------------------------------------
#include "Qtmu/QtmuBoard.h"

bool ForceAll = false;

bool tmu_present[QTMU_RIDER_CARDS_PER_BOARD];
bool DirectPathConnectivity[QTMU_TOTAL_INPUTS_PER_BOARD+1];
//Filters are referenced 1..3 so add 1
bool FilteredPathConnectivity[QTMU_TOTAL_INPUTS_PER_BOARD+1][QTMU_FILTERED_PATHS_PER_CHANNEL+1][QTMU_FILTERS_PER_CHANNEL];

