// CSCDtsTdrTrial.h
// Kurt Bunce Aug 11, 2008
// 
// A simple SMC task to try out the TDR engine
// 
#ifndef CSC_DTS_TDR_TRIAL_H
#define CSC_DTS_TDR_TRIAL_H

#include "CSCDynamicFormatLogic.h"
#include "map"
#include <string>
#include "string"

namespace CSC
{
    namespace Diag
    {
        namespace Dpin96
        {
            class CSCDtsTdrTrial: public CSCDynamicFormatLogic
            {
                virtual int runTask(void);
                virtual void registerTask(void);
                teDiagResult Test(void);
                teDiagResult TryIt(void);
            public:
                CSCDtsTdrTrial(void);
                virtual ~CSCDtsTdrTrial(void);
            };

        } // namespace Dpin96
    } // namespace Diag
} // namespace CSC
#endif // CSC_DTS_TDR_TRIAL_H
