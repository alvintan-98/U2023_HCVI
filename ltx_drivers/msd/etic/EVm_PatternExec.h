#ifndef EVM_PATTERNEXEC_H
#define EVM_PATTERNEXEC_H
#include "EVm_Include.h"
class EV_Pgid;

MSD_FX1_ETIC_API(MSD_STATUS EVm_CPMDebugBurstEnable(const char* startLabel, const bool extTriggerEnable));


MSD_FX1_ETIC_API(MSD_STATUS EVm_ForceIdle());


MSD_FX1_ETIC_API(MSD_STATUS EVm_SetShadowPatternAborted(bool patternAborted));

//MSD_FX1_ETIC_API(MSD_STATUS EVm_SetContFlag(bool cont_flag)); // deprecated, use set_cont_flag etic
//MSD_FX1_ETIC_API(int        EVm_GetContFlag());               // deprecated, use get_cont_flag etic

#endif // EVM_PATTERNEXEC_H
