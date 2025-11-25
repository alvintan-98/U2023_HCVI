#if 0 // Find out where this is called and replace with MUTEX code


//-----------------------------------------------------------------------------
/*
 * (c) Copyright 2003 Credence Systems Corporation, Inc.
 * This computer program includes Confidential, Proprietary Information
 * and is a trade secret of Credence Systems Corporation. All use, disclosure, and/or
 * reproduction is prohibited unless authorized in writing by an officer
 * of Credence Systems Corporation. All Rights Reserved.
*/
//-----------------------------------------------------------------------------
#ifdef _WINDOWS
// Make sure we have the afx versions now.
#include "stdafx.h"
#endif


#include "Lock.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


//-----------------------------------------------------------------------------
/*!
 *  The constructor acquires the lock.
 */
//-----------------------------------------------------------------------------
Lock::Lock(LockObject& lockObject)
: m_LockObject(lockObject),
  m_OwnLockObject(true)
{
	m_LockObject.Lock();
}

//-----------------------------------------------------------------------------
/*!
 *  The destructor releases the lock.
 */
//-----------------------------------------------------------------------------
Lock::~Lock()
{
	Unlock();
}

//-----------------------------------------------------------------------------
/*!
 *  Release the lock. The normal way of using is this class is just to declare
 *  it as a local variable, so that the lock will be released when the variable
 *  foes out of scope. This method allows the lock to be released earlier if
 *  necessary.
 */
//-----------------------------------------------------------------------------
void Lock::Unlock()
{
	if (m_OwnLockObject)
	{
		m_LockObject.Unlock();
		m_OwnLockObject = false;
	}
}

#endif