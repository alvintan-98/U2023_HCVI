//*****************************************************************************
//
//  Revision Information:
//
//  $Revision:		1 $
//  $Date:			02.12.03  16:06 $
//  $Author:		David Melikyan $
//
//*****************************************************************************
//
//  $Workfile:		ControlState.h $
//
//-----------------------------------------------------------------------------
//
//  Copyright(c) Credence Systems Armenia, 2003
//
//  Version:        1
//
//  Date:           19/08/03
//
//  Author:			David Melikyan
//
//  Description:    declaration of the CControlState class
//-----------------------------------------------------------------------------
#include <pthread.h>

enum STATES{ NOT_CONNECTED, NOT_SELECTED, SELECTED};

class CControlState  
{
public:
/**
*  Gets the the value of m_state.
*  The possible values of m_state are:
*  NOT_CONNECTED, NOT_SELECTED, SELECTED.
*
*  @return the value of m_state.
*/
	STATES GetState(bool bUseLock = true);
/**
*  Sets the the value of m_state.
*  Here are the possible values for m_state:
*  NOT_CONNECTED, NOT_SELECTED, SELECTED.
*
*  @param state state, which gonna set the m_state.
*/
	void SetState(STATES state, bool bUseLock = true);
	CControlState();
	virtual ~CControlState();

private:
	STATES          m_state;
    pthread_mutex_t m_StateMutex;
};
