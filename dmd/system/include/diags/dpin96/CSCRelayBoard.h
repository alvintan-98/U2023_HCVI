#pragma once
// CSCRelayBoard.h
// April 29, 2008 Kurt Bunce
// 
// Support routines for the Relay Load Board.
// 
#if !defined( __CSC_RELAY_BOARD_H__ )
#define __CSC_RELAY_BOARD_H__

#include "DPIN96CardImp.h"
#include <set>
#include <vector>
#include <map>
#include "DIBUCardImp.h"
#include "dcTaskBase.h"

#define U32 csc::UINT32 
#define RELAY_BOARD_NR_GROUPS 16

namespace CSC
{
    using namespace Services::Dibu;
    namespace Diag
    {
class CSCRelayBoard
{
    DIBUCardImp *pDibu;
    int m_ch_slot, m_ref_slot;
    bool m_tdr;
    static bool m_pwr_on;
    // void slot (CSCDPIN96CardImp *pDp);
    void setCbitsForDriveCompareVernier ( U32 chan, unsigned long long b49_b51 );
    void setCbitsForSignalToSignalTDR ( U32 chan, unsigned long long b49_b51, bool loopBack = true  );
    void setStartBitAndNoOfBits ( U32 chan, unsigned int numberOfbitsPerBrd );
    void channel (U32 ch);
    bool giveUp (teDcAnswer &answer, CTaskBase *pBase, teDcAnswerChoice choice);
public:
    // CSCRelayBoard (DIBUCardImp *pDib, int slot);
    CSCRelayBoard (DIBUCardImp *pDib, CSCDPIN96CardImp *pDp = NULL, bool tdr = false);
    static void getParam(CTaskBase *pBase);
    void power (DIBUCardImp *pDib, bool on);
    bool present(void);
    teDcAnswer promptPresent(CTaskBase *pBase, teDcAnswerChoice choice);
    // void channel (U32 ch, int slot);

    void connectDriveDeskew( U32 chan );
    void connectVernierCal( U32 chan );
    void connectCompareDeskew ( U32 chan );
    void connectTDR ( U32 chan, bool loopBack = true );
    void connectChanToChan ( U32 chan );

    void slot(int sl);
    void ref_slot(int sl);
    double delay(U32 ch);
    double C2Cdelay(U32 ch);
    static void groupVpl (U32 *vplist, U32 group, U32 *sourceVpl);
    static U32 otherEnd (U32 ch);
};

    } // namespace Diag
} // namespace CSC

#endif // __CSC_RELAY_BOARD_H__
