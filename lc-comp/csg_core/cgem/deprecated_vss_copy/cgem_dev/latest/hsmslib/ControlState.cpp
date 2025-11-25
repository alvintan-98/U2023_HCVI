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
void CControlState::SetState(STATES state)
{
	m_state = state;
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
STATES CControlState::GetState()
{
	return m_state;
}
