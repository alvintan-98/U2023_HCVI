#ifndef NoteEstabCommWX_h_included
#define NoteEstabCommWX_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       NoteEstabCommWX.h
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
//  Description:    NoteEstabCommWX class notifies wxWidgets application
//					about connect and disconnect of HSMS passive entity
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

#include "NoteEstabComm.h"

/**
* Notifies wxWidgets application about connect and disconnect 
* of HSMS passive entity
*/
class NoteEstabCommWX : public NoteEstabComm  
{
public:
    
    /**
    * Constructor
    */
	NoteEstabCommWX();

    /**
    * Destructor
    */
	virtual ~NoteEstabCommWX();

    /**
    * See NoteEstabComm::notify for more information
    */
	virtual void notify(int iHandle, bool bIsConnected, 
        const char* pszMDLN, const char* pszSoftRev);
};

#endif // #ifndef NoteEstabCommWX_h_included
