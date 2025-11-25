
//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CSCDPIN96LoggingTdrEngine.cpp $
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
// 08/08/08 KB: Created.
// 

#include "CSCDPIN96LoggingTdrEngine.h"

using namespace CSC::Diag;

static void edge_string 
    (const int level,std::stringstream &str, CSCDPIN96TdrEngine::TdrEdgeDir dir, RtTgEdge drv, RtTgEdge cmp)
{
    const char *names[] = {"T1", "T2", "T3", "T4"};
	switch (level)
	{
		case 0:
			str <<"\tFwd\t";
		break;
		case 1:
			str <<"\tReflected\t";
		break;
		default:
		break;
	}
    switch (dir)
    {
    case CSCDPIN96TdrEngine::TdrRisingEdge:
        str << "\tRising\t";
    break;
    case CSCDPIN96TdrEngine::TdrFallingEdge:
        str << "\tFalling\t";
    break;
    }
    str << names[drv] << '\t' << names[cmp];
}
void CSCDPIN96LoggingTdrEngine::DataLog
    (U32 *vplist, double *vallist, TdrEdgeDir dir, RtTgEdge drv, RtTgEdge cmp)
{
    std::stringstream str;
    
    str << m_prefix;
    edge_string ((int)m_currentLevel, str, dir, drv, cmp);
    m_logger.log(m_tid + (m_currentLevel * 1000) + ((int)dir * 100) + ((int)drv * 10) + (int)cmp, str, vplist, vallist);
}
void CSCDPIN96MultiSlotLoggingTdrEngine::DataLog
    (U32 *vplist, double *vallist, TdrEdgeDir dir, RtTgEdge drv, RtTgEdge cmp)
{
    std::stringstream str;
    
    str << m_prefix;
    edge_string (-1, str, dir, drv, cmp);
    m_logger.log((dir * 100) + (drv + 1) * 10 + (1 + cmp), str, vplist, vallist);
}
teDiagResult CSCDPIN96LoggingTdrEngine::result (teDiagResult prev)
{
    return m_logger.result(prev);
}
CSCDPIN96LoggingTdrEngine::CSCDPIN96LoggingTdrEngine 
    (CSCDPIN96CardImp *pDpin, CSCDynamicFormatLogic *pBase, 
        double tLim1, double tLim2, char *prefix, int TestId) :
    CSCDPIN96TdrEngine(pDpin), m_logger(pBase, tLim1, tLim2, const_cast<char *> ("nSec"))
{
    m_prefix = prefix;
    m_tid = TestId;
}
CSCDPIN96LoggingTdrEngine::~CSCDPIN96LoggingTdrEngine (void)
{
}
CSCDPIN96MultiSlotLoggingTdrEngine::CSCDPIN96MultiSlotLoggingTdrEngine 
    (CTaskBase *base, Dpin96TimingTestBaseClass *tt_base, CSCDPIN96CardImp *pDpin, 
        double tLim1, double tLim2, char *prefix) :
    CSCDPIN96TdrEngine(pDpin), m_logger(base, tt_base, tLim1, tLim2, const_cast<char *> ("nSec"))
{
    m_prefix = prefix;
}
CSCDPIN96MultiSlotLoggingTdrEngine::~CSCDPIN96MultiSlotLoggingTdrEngine (void)
{
}
