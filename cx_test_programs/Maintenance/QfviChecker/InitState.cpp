/*************************************************************************\
* (c) Copyright 2007-2012 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//******************************************************************************
//
//  Module : InitState.cxx
//  Purpose: Source file for InitState
//
// Revision History:
//   20110622 SPR 135749 vkurkchi
//            test_method to testscape refactor
//   20110623 SPR 134812 Armen Khachatryan 
//      Qfvi convert from DiagCriteria to tester->DLog
//******************************************************************************

#include "StdAfx.h"

#ifdef WIN32
#include "LbSupport.h"        // For DcvLoadboardInterface
#endif

// Global array used to save and restore the state
CCV_STATE g_calState[OEM_TOTAL_SLOTS+2];

//------------------------------------------------------------------------------
CCV_STATE InitState( UINT Slot )
{
  int  meterInitialized = 1; // Default for simulation
  bool FactoryTest;
  bool BenchTest;
  bool FactoryCalNominal;

  FactoryTest = Get_FactoryTestMode();
  BenchTest = Get_FactoryBenchTestMode();
  FactoryCalNominal = Get_FactoryCalNominal();

  // Initialize global pointer
  StiQfvi *qfvi = (StiQfvi*) GetIDriverPointer(TH_SLOT_QFVI);

  TESTHEAD_SLOT_TYPE this_type;

	// Save the cal state of all boards, to be restored later

    this_type = StiIDriver::GetBoardType(Slot);
    if (this_type == TH_SLOT_QFVI)
	{
		StiQfviBoard *qfviBoard = (StiQfviBoard *) qfvi->GetBoard(Slot);
		if (qfviBoard)
		{
			g_calState[Slot] = qfviBoard->GetCalibrated();
		}
	}

#ifdef WIN32
	// On ASLx, we want to allow the UILB or UCLB and exclude all others.
	DcvLoadboardList lbList;
	lbList.push_back( LB_ASLX_UILB ); // 974-1275
	lbList.push_back( LB_ASLX_UCLB ); // 974-1276
	// Asks for the loadboard, if not already installed.
	// Filters the list; does not ask for round boards on square heads.
	bool loadboardOK = DcvLoadboardInterface::AskForLoadboard(lbList);
	if ( !loadboardOK) {
		tester->DLogFailMessage(Slot,0,0, "Test Requires", "UCLB or UILB loadboard");
		return CCV_ABORTED;
	}
	bool chickletOK = DcvLoadboardInterface::IsChickletCompatible(Slot);
	if (!chickletOK) {
		tester->DLogFailMessage(Slot,0,0, "Test Requires", "Qfvi chicklet");
		return CCV_ABORTED;
	}
#endif

	// If the specified Slot is a valid slot number,
	// and that slot contains a Qfvi, initialize it.
	// Otherwise, initialize all Qfvi's in all slots

    if (this_type == TH_SLOT_QFVI)
	{
		// Initialize the board
		qfvi->BoardInit(Slot);
	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, Slot);

		StiQfviBoard *qfviBoard = (StiQfviBoard *) qfvi->GetBoard(Slot);
		if (qfviBoard)
		{
			if (FactoryTest && BenchTest && (!FactoryCalNominal))
			{
				//printf("FactoryMode: Slot %d Init QFVI Board and restore Cal Factors\n",Slot);
				qfviBoard->SetCalibrated(g_calState[Slot]);
			}
			else
			{
				//printf("FactoryMode: Slot %d Init QFVI Board and load Nominal Cal Factors\n",Slot);
				qfviBoard->SetCalibrated(CCV_NOT_RUN);
			}
		}

	}

    /*  Check for System DVM Present and set to measure from the Rear terminals */

    if (FactoryTest && BenchTest)
        {

            if (EVt_CONNECTED_TO_TESTER)
                meterInitialized = InitializeDcvMeter();

            if (meterInitialized == -1)
                 tester->DLogTestMessage(1, "DVM Front Terminals Connected should be Rear");

        }

    return CCV_PASSED;

} // InitState(Slot)*/

