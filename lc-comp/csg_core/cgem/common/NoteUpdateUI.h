#ifndef NoteUpdateUI_h_included
#define NoteUpdateUI_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       NoteUpdateUI.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           16/4/2004
//
//  Author:         Armen Margaryan
//
//  Description:    Base class for application's UI update notification 
//                  classes
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           16/4/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------


#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

/**
* Base class for application's UI update notification classes
*/
class NoteUpdateUI  
{
public:

    /**
    * Notifies user application that it should update its UI
    *
    * @param    iHandle integer that identifies uniquely
    *           the HostCntl object, which notifies the user application
    */
	virtual void notify(int iHandle) = 0;

    /**
    * Structure used to notify application
    */
	struct prm
	{
		int iHandle;
	};
};

#endif // #ifndef NoteUpdateUI_h_included
