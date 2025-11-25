#pragma once
// - smc_chk_trg.h

#ifndef SMC_CHK_TRG_H
#define SMC_CHK_TRG_H

#include "DIBUCardImp.h"
#include <vector>
#include <map>
#include "DiagDisplayUtil.h"
#include<iostream>
#include <string>
#include <sstream>

#include "cd_pg.h"


class CSCChkTrigger
{
 public:


    CSCChkTrigger(unsigned int      idSlot,
		  LTXC::Core::InstrumentInfo const * instInfo,
		  CTaskBase*        pDCInterface);

    ~CSCChkTrigger( );

    teTaskResult chk_uncond_arm(unsigned int &testID);

    teTaskResult chk_sf_pf(unsigned int &testID);

 private:

    void setupSfSyncMode ( );

    bool canCheckSfPf ( );

    teTaskResult chk_sf(unsigned int testID);

    teTaskResult chk_pf(unsigned int testID);

    int compareAndDisplayOneResult ( unsigned int  expectedValue,
				     unsigned int  readValue,
				     unsigned int  mask,
                     unsigned int  testID,
                     const char*   comment);


    void assignInstructions(UINT iTrigger);

    bool clearRegister();

    bool checkInstructionsDone(UINT iTrigger, unsigned int testID, unsigned int chan);

	bool checkPeToTriggerDone(UINT iTrigger, unsigned int testID, unsigned int chan);

    void enableBKPLtristate(bool bEnable = TRUE);

    void enableTrigger(UINT iTrigger);

    void armTrigger(UINT iTrigger);

    void disarmTrigger(UINT iTrigger);

    void fireOutputTrigger(UINT iTrigger);

    void disableTrigger();

    csc::UINT32 getTestRegisterAddress(){return 0xA00078;};	// We write and read test data here   ( IC_SCOP_TP2  )

    bool dlog_btest(UINT addr, UINT act, UINT exp, unsigned int testID, const char *comment, unsigned int chan);

 private:

    CSCDPIN96CardImp*                 m_pDPIN96;

    CTaskBase*                        m_DCInterface;

    CSC::Diag::DiagDisplayUtil*       m_diagDisplayUtil;

    int                      m_uModule;

    unsigned int                      m_uSlot;

    CSC::Services::Dibu::DIBUCardImp* m_slot9DibuCardImp;

    bool                             m_starBus;

    int                              m_hdrDisplayedFlag;

    csc::UINT32                      m_test_data;

};


#endif // SMC_CHK_TRG_H
