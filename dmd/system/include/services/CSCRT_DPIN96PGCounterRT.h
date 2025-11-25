/**
 *  Copyright(C) Credence Systems Corporation 2006
 *  All rights reserved.
 *  
 *  DPIN96PGCounter- low level RT library functions.
 *
 *  @author Charles Ko
 *  @version 
 *
 *  **********************************************************************
 *   Revision History
 *
 *   Date       Revision	Author		Description
 *   --------------------------------------------------------------------
 *   5/8/2006	0.1		    cko		    created	
 *
 *  **********************************************************************
 */

#ifndef CSCRT_PG_COUNTER_DPIN96_H
#define CSCRT_PG_COUNTER_DPIN96_H


#include "CSCRT_DPIN96ReaderWriterRT.h"
#include "CSCAPGCounterGroupBase.h"
#include "CSCAPGMiscCountersBase.h"

#include <iostream>

class DPIN96PGCounterRT : public DPIN96MiscServicesRT {

public:                 

    DPIN96PGCounterRT(DPIN96ReaderWriterRT* pReaderWriter );

    ~DPIN96PGCounterRT();

    STATUS loadAPGCounterGroups(CSCAPGCounterGroupBlockBase &apgCounterGrpBlk );

    STATUS loadAPGCounterGroupA(const CSCAPGCounterGroupSetBase &src);
    STATUS loadAPGCounterGroupB(const CSCAPGCounterGroupSetBase &src);
    STATUS loadAPGCounterGroupC(const CSCAPGCounterGroupSetBase &src);
    STATUS loadAPGCounterGroupD(const CSCAPGCounterGroupSetBase &src);
    STATUS loadAPGCounterGroupE(const CSCAPGCounterGroupSetBase &src);
    STATUS loadAPGCounterGroupF(const CSCAPGCounterGroupSetBase &src);

    STATUS loadAPGMiscCounters( CSCAPGMiscCountersGroupBase &miscCounter );

    STATUS setRepeatCount(csc::UINT32 omni_num, csc::UINT32 repValue);

    STATUS setLoopCount0(csc::UINT32 omni_num, csc::UINT32 lpCountVal);
    STATUS setLoopCount1(csc::UINT32 omni_num, csc::UINT32 lpCountVal);
    STATUS setLoopCount2(csc::UINT32 omni_num, csc::UINT32 lpCountVal);
    STATUS setLoopCount3(csc::UINT32 omni_num, csc::UINT32 lpCountVal);

    STATUS getLoopCount0(csc::UINT32 omni, csc::UINT32 &loopVal);
    STATUS getLoopCount1(csc::UINT32 omni, csc::UINT32 &loopVal);
    STATUS getLoopCount2(csc::UINT32 omni, csc::UINT32 &loopVal);
    STATUS getLoopCount3(csc::UINT32 omni, csc::UINT32 &loopVal);
    STATUS getCounterGroupA(csc::UINT32 omni, csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x);
    STATUS getCounterGroupB(csc::UINT32 omni, csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x);
    STATUS getCounterGroupC(csc::UINT32 omni, csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x);
    STATUS getCounterGroupD(csc::UINT32 omni, csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x);
    STATUS getCounterGroupE(csc::UINT32 omni, csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x);
    STATUS getCounterGroupF(csc::UINT32 omni, csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x);
    STATUS setCounterGroupCounter(csc::UINT32 omni, CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 z, csc::UINT32 y, csc::UINT32 x) ;
    STATUS getCounterGroupIdx(csc::UINT32 omni, CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x) ;
    STATUS setCounterGroupIdx(csc::UINT32 omni, CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 z, csc::UINT32 y, csc::UINT32 x) ;
    STATUS getCounterGroupCmp(csc::UINT32 omni, CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x) ;
    STATUS setCounterGroupCmp(csc::UINT32 omni, CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 z, csc::UINT32 y, csc::UINT32 x) ;
    STATUS getCounterGroupMsk(csc::UINT32 omni, CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 &z, csc::UINT32 & y, csc::UINT32 &x) ;
    STATUS setCounterGroupMsk(csc::UINT32 omni, CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 z, csc::UINT32 y, csc::UINT32 x) ;
    STATUS getCounterGroupPre(csc::UINT32 omni, CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x) ;
    STATUS setCounterGroupPre(csc::UINT32 omni, CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 z, csc::UINT32 y, csc::UINT32 x) ;

    STATUS setCycMode(csc::UINT32 omni_num, csc::UINT32 countVal );
    STATUS setCycCmp(csc::UINT32 omni_num, csc::UINT32 countVal );
    STATUS setCycCmpStopEn(csc::UINT32 omni_num, csc::UINT32 countVal );

    STATUS setCycCntr(csc::UINT32 omni_num, csc::UINT32 countVal );
    STATUS getCycCntr(csc::UINT32 omni_num, csc::UINT32 &countVal );

    STATUS setRefreshCountMode(csc::UINT32 omni_num, csc::UINT32 countVal );
    STATUS setRefreshCountAdd(csc::UINT32 omni_num, csc::UINT32 countVal );
    STATUS setRefreshCountPre(csc::UINT32 omni_num, csc::UINT32 countVal );

private:

    // cpy constructor
    DPIN96PGCounterRT( DPIN96PGCounterRT & src);

    // assignment operator
    DPIN96PGCounterRT& operator = (DPIN96PGCounterRT & src);

    DPIN96ReaderWriterRT* m_pReaderWriter;
};

#endif
