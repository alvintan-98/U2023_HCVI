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
//  $Workfile:		ControlState.cpp $
//
//-----------------------------------------------------------------------------
//
//  Copyright(c) Credence Systems Armenia, 2003
//
//  Version:        1
//
//  Date:           26/05/03
//
//  Author:			David Melikyan
//
//  Description:    implementation of the CControlState class, which is
//                  actually a part of HSMS library
//-----------------------------------------------------------------------------

#include "ControlState.h"

#include <stdio.h>
#include <errno.h>

#define DiagnoseMutexProblem(X,Y) X

#if 0
int DiagnoseMutexProblem(int result, const char* szDescr)
{
    return result;

    const char* szResult = "";
    if (result == 0)
    {
        szResult = "OK";
    }
    else if (result == EINVAL)
    {
        szResult = "EINVAL";
    }
    else if (result == EDEADLK)
    {
        szResult = "EDEADLK";
    }

    fprintf(stderr, "\n#### CGEM #### %s Result is %d  %s\n", szDescr, result, szResult);

    return result;
}
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////////////
//  CControlState::CControlState()
//
//  Description:        Constructor of CControlState class
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
CControlState::CControlState()
{
	m_state = NOT_CONNECTED;
    pthread_mutex_init(&m_StateMutex, NULL);
}

///////////////////////////////////////////////////////////////////////////////
//  CControlState::~CControlState()
//
//  Description:        Destructor of CControlState class
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
CControlState::~CControlState()
{
    pthread_mutex_destroy(&m_StateMutex);
}

///////////////////////////////////////////////////////////////////////////////
//  void CControlState::SetState(STATES state)
//
//  Description:        Sets the the m_state of CControlState class
//
//  Arguments:  IN      STATES state - state, which gonna set the m_state
//
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
void CControlState::SetState(STATES state, bool bUseLock)
{
    if(bUseLock)
    {
        if(0 == pthread_mutex_lock(&m_StateMutex))
        {
            m_state = state;
            pthread_mutex_unlock(&m_StateMutex);
        }
    }
    else
    {
        m_state = state;
    }
}

///////////////////////////////////////////////////////////////////////////////
//  STATES CControlState::GetState()
//
//  Description:        Gets the the value m_state of CControlState class
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       The value of m_state
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
STATES CControlState::GetState(bool bUseLock)
{
    STATES state = NOT_CONNECTED;
    if(bUseLock)
    {
        if(0 == pthread_mutex_lock(&m_StateMutex))
        {
            state = m_state;
            pthread_mutex_unlock(&m_StateMutex);
        }
    }
    else
    {
        state = m_state;
    }

	return state;
}
