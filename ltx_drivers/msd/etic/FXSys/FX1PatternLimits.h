#ifndef FX1PATTERNLIMITS_H
#define FX1PATTERNLIMITS_H

#define MSD_CPM_SIZE (4*1024)
#define MSD_DPM_SIZE (64*1024*1024)

#define MSD_MAX_PIN_COUNT 512
#define MSD_MAX_TSET_COUNT 64

// Timing set index reserved for repeating previous timing set (T=-)
#define MSD_PREV_TSET_INDEX 63 
#define MSD_PREV_TSET_NAME "="

const unsigned long FX1_NUM_AVAILABLE_TSETS = MSD_MAX_TSET_COUNT - 1;

const unsigned long FX1_CPM_SIZE = MSD_CPM_SIZE;
const unsigned long FX1_KA_RESERVED_SIZE = 1;
const unsigned long FX1_USER_AVAILABLE_CPM = MSD_CPM_SIZE - FX1_KA_RESERVED_SIZE;

const unsigned long FX1_USER_AVAILABLE_DPM = MSD_DPM_SIZE;

const unsigned long FX1_MAX_DPM_REPEAT_COUNT = 2046;           /* Number of repeats is (2 to the 11th) - 1 */
const unsigned long FX1_MAX_CPM_REPEAT_COUNT = 0xFFFF;

#endif // FX1PATTERNLIMITS_H
