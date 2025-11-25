#ifndef NoteEstabComm_h_included
#define NoteEstabComm_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       NoteEstabComm.h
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
//  Description:    Base class for Establish Communications notification
//					classes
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
* Base class for Establish Communications notification classes
* Communications are established as a result of successful S1F13:S1F14 
* transaction. Communications are not established if there is no 
* successful S1F13:S1F14 transaction performed or the HSMS link is 
* terminated
*/
class NoteEstabComm  
{
public:

    /**
    * Notifies user application about link state change between HSMS passive
    * and active entities. 
    *
    * @param    iHandle integer that identifies uniquely
    *           the HostCntl object, which notifies the user application
    *
    * @param    bIsConnected true if communications are established,
    *           false otherwise
    *
    * @param    pszMDLN zero terminated string represents equipment model type, 
    *           6 bytes max
    *
    * @param    pszSoftRev zero terminated string represents equipment 
    *           software revision code, 6 bytes max
    */
	virtual void notify(int iHandle, bool bIsConnected,
        const char* pszMDLN, const char* pszSoftRev) = 0;

    /**
    * Structure used to notify application
    */
	struct prm
	{
		int iHandle;
		bool bIsConnected;
        const char* pszMDLN;
        const char* pszSoftRev;
	};
};

#endif // #ifndef NoteEstabComm_h_included
