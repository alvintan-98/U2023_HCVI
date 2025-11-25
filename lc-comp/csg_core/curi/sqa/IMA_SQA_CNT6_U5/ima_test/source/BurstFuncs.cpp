#include <Unison.h>
#include "stdio.h"
#include "stdlib.h"
using namespace std;

static PatternBurst ActiveBurst;

TMResultM ExecBurst()
{
    return DIGITAL.TestPattern(ActiveBurst.GetName(), false);
}

TMResultM BasicBurst(const StringS BurstName, const BoolS EnableDlog)
{
	ActiveBurst = BurstName;
	if (ActiveBurst.Valid()) {
		CallbackFunction CB(ExecBurst);		// Queue callback into system
		TMResultM Result = DIGITAL.TestPattern(BurstName, EnableDlog);
        for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
            if (*s1 % ((rand() % 5) + 1) == 0) {
                Result[*s1] = TM_FAIL;
            }
            else {
                Result[*s1] = TM_PASS;
            }
        }
							// process my breakpoint
		static const char *BPName = "AfterBurst";
		DLOG.Functional(UTL_VOID, Result);
		if (RunTimeCache::BreakpointActive(BPName)) {
			StringS UserStr = "After PatternBurst ";
			UserStr += BurstName;
			if (ActiveBurst.GetNumberOfPatterns() > 0) {
				Pattern Pat = ActiveBurst.GetPattern(0);
				if (Pat.Valid()) {
					UserStr += " (";
					UserStr += Pat.GetName();
					UserStr += ")";
				}
			}
			UserStr += " Results: ";
			int cnt = 0;
			for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
				char buff[8192];
				if (cnt++ > 0)
					UserStr += ", ";
				sprintf(buff, "SITE_%d = %s", *s1, (Result[*s1] == TM_PASS) ? "TM_PASS" : "TM_FAIL");
				UserStr += buff;
			}
			RunTimeCache::Breakpoint(BPName, UserStr);
		}
		return Result;
	}
	return TM_PARAM_FAIL;
}
