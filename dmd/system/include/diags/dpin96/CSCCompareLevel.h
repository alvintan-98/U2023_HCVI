//
//  CSCCompareLevel.h
//  Kurt Bunce May 9, 2008
//
//  We want to be able to run comparator levels in different modes.  A
//  paramaterter in the xml file selects whetehter both comparators are set to
//  the same voltage or one is set out of the way.  With both active, the
//  slowest one defines our timing.  legal values for the parameter or one or
//  two.  The release version will force one active comparator.
//

#if !defined( __CSC_COMPARE_LEVEL_H__ )
#define __CSC_COMPARE_LEVEL_H__

#include <set>
#include <vector>
#include <map>
#include "DPIN96Type.h"
#include <iostream>
#include "dcTaskBase.h"

#define U32 csc::UINT32

namespace CSC
{
    namespace Diag
    {
        class CSCCompareLevel
        {
            static bool compare_outway;
            double m_vmid;
        protected:
            CSCCompareLevel (double vmid);
            virtual void setlvls (U32 ch, double voh, double vol) = 0;
        public:
            void format_levels (U32 ch, U32 fmt);
            static void getParams (CTaskBase *tbase, const char *key, int active = 0);
            static void compare_mode (bool dual);
            virtual ~CSCCompareLevel() {}
        };
        class CSCCompareLevel_single : public CSCCompareLevel
        {
            CSCDPIN96CardImp *m_pImp;
        protected:
            virtual void setlvls (U32 ch, double voh, double vol);
        public:
            CSCCompareLevel_single 
                (CSCDPIN96CardImp *pImp, double vmid);
        };
        class CSCCompareLevel_multi : public CSCCompareLevel
        {
            CSCDPIN96Type *m_pImp;
        protected:
            virtual void setlvls (U32 ch, double voh, double vol);
        public:
            CSCCompareLevel_multi 
                (CSCDPIN96Type *pImp, double vmid);
        };
    }
}
#endif // __CSC_COMPARE_LEVEL_H__
