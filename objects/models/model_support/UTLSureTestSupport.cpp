// ***************************************************************************** 
// UTLBurstSupport.cpp
// Model support library functions and classes
// ***************************************************************************** 
#include "RunTimeData.hxx"
#include "TIPattern.hxx"
#include "PatSetup.hxx"
#include "UTLSureTestSupport.h"
#include "UTLPropertyManager.h"

#include <map>
#include <vector>
#include <stdio.h>
#include <algorithm>

using namespace UTL; 
using namespace std;

// ***************************************************************************** 
// *****************************************************************************


bool PatternContainsCpuInst(const EVO_TIPattern* tipat)
{
    bool containsCpuInst = false;
    int numDonains = tipat->GetNumDomains();
    for (int domainIndex = 0; domainIndex < numDonains && containsCpuInst == false; domainIndex++) {
        PatternLV* patlv = tipat->GetGenericPatternLVI(domainIndex);
        containsCpuInst |= patlv->ContainsMicroInstr(1, UTL_GENERIC_START_LOOP_CPU);
        if (containsCpuInst == false)
            containsCpuInst |= patlv->ContainsMicroInstr(1, UTL_GENERIC_REPEAT_CPU);
    }
    return containsCpuInst;
}



bool UTLSureTestSupport::
ContainsCpuMicroInstruction(const StringS& name)

{
    bool containsCpuMicro = false;
    bool pattern = false;
    
    // figure out if the name is pattern of borst
    const char* nameStr = (const char*)name;
    if (nameStr == NULL) return containsCpuMicro;

    char* copiedStr = strdup(nameStr);
    // check to see if the name contains a label search for a .
    char*dotPtr = (char*) rindex(copiedStr, '.');
    if (dotPtr) {
        *dotPtr = '\0';
    }

    const EVO_TIPattern* tipat = (EVO_TIPattern*) TR_FindSymbol (copiedStr, EV_TI_PATTERN);
    if (tipat) 
        containsCpuMicro = PatternContainsCpuInst(tipat);
    else {
        EVO_PatSetup* active_ps =  EV_CURTP -> GetActivePatSetup();
        if (active_ps != NULL) {
            int numBursts = active_ps->PatternBursts.LargestDefined() +1;
            for (int burstIndex = 0; burstIndex < numBursts; burstIndex++) {
                EV_PatternBurst* burst = active_ps->PatternBursts[burstIndex].dref();
                if (burst != NULL) {
                    const char* burstName = burst->GetName();
                    if (burstName && strcmp(burstName, copiedStr) == 0) {
                        int numRows = burst->GetNumRows();
                        for (int rowIndex = 0; rowIndex < numRows && containsCpuMicro == false; rowIndex++) {
                            const BaseSymbol* tipat = burst->GetRowPattern(rowIndex);
                            if (tipat != NULL && tipat->GetType() == EV_TI_PATTERN)
                                containsCpuMicro = PatternContainsCpuInst((const EVO_TIPattern*)tipat);
                        }
                    }
                }
            }
        }
    }

    free(copiedStr);
    return containsCpuMicro;
}




