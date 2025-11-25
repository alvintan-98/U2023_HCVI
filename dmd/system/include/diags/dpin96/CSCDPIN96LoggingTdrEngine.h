
//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CSCDPIN96LoggingTdrEngine.h $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2003 Credence Systems Corporation
//
// Version: 1.0
// 
// Date:	
// Author: 
//
// Description: 
//             
//
// 08/05/08 KB: Created.

#ifndef _CSCDPIN96LOGGINGTDRENGINE_H__
#define _CSCDPIN96LOGGINGTDRENGINE_H__

#include "CSCDPIN96TdrEngine.h"
#include "CSCLimitCheckingLogger.h"

namespace CSC
{
    namespace Diag
    {
        class CSCDPIN96LoggingTdrEngine : public CSCDPIN96TdrEngine
        {
            virtual void DataLog
                (U32 *vplist, double *vallist, TdrEdgeDir dir, RtTgEdge drv, RtTgEdge cmp);
            CSCLimitCheckingLogger m_logger;
            char *m_prefix;
            int m_tid;
        public:
            CSCDPIN96LoggingTdrEngine 
                (CSCDPIN96CardImp *pDpin, CSCDynamicFormatLogic *pBase, 
                    double tLim1, double tLim2, char *prefix = const_cast<char *> (""), int TestId = 0);
            virtual ~CSCDPIN96LoggingTdrEngine(void);
            // if the search result for any channel is not between tLim1 and tLim2,
            // result will return keTR_FAILED.  Otherwise it returns prev
            teDiagResult result (teDiagResult prev = keCalDiagPass);
        };
        class CSCDPIN96MultiSlotLoggingTdrEngine : public CSCDPIN96TdrEngine
        {
            virtual void DataLog
                (U32 *vplist, double *vallist, TdrEdgeDir dir, RtTgEdge drv, RtTgEdge cmp);
            CSCMultiSlotLimitLogger m_logger;
            char *m_prefix;
        public:
            virtual ~CSCDPIN96MultiSlotLoggingTdrEngine(void);
            CSCDPIN96MultiSlotLoggingTdrEngine 
                (CTaskBase *base, Dpin96TimingTestBaseClass *tt_base, CSCDPIN96CardImp *pDpin,  
                    double tLim1, double tLim2, char *prefix = (char *) "");
        };
    } // namespace Diag
} // namespace CSC
#endif // _CSCDPIN96LOGGINGTDRENGINE_H__
