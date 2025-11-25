#include "set"
#include "stdio.h"
#include "vector"
#include "memory.h"
#include "string.h"
#include "ctype.h"
#include "rtm.hxx"
#include "stack"
#include "tester_struct.h"

int32 EVm_GetBaselineInfo()
{
	int32 hw_baseline = ev_ts->UserConfig.GetBaseline();
	return hw_baseline;
}
