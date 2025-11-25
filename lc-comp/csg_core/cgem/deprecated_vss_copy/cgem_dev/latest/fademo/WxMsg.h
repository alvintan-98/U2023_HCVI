#ifndef WxMsg_h_included
#define WxMsg_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       WxMsg.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           26/4/2004
//
//  Author:         Armen Margaryan
//
//  Description:    Represents a message passed to wxWidgets application's
//                  main window from notification callback objects
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           26/4/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------

#include "stdwx.h"

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define UNDEF_MSG_ID -1

#define wxMSG_BASE              0
#define wxMSG_UPDATE_EQUIPLIST  (wxMSG_BASE + 3)
#define wxMSG_UPDATE_LOG        (wxMSG_BASE + 4)
#define wxMSG_UPDATE_EC_VALUE   (wxMSG_BASE + 5)
#define wxMSG_ESTABCOMM         (wxMSG_BASE + 6)
#define wxMSG_SENDRECV          (wxMSG_BASE + 7)
#define wxMSG_EVENTREPORT       (wxMSG_BASE + 8)
#define wxMSG_ALARMREPORT       (wxMSG_BASE + 9) 
#define wxMSG_TERMMSG           (wxMSG_BASE + 10)
#define wxMSG_S9ERRMSG          (wxMSG_BASE + 11)
#define wxMSG_UPDATE_UI         (wxMSG_BASE + 12)

/**
* Represents a message passed to wxWidgets application's
* main window from notification callback objects
*/
class WxMsg  
{
public:

    /**
    * Constructor
    */
    WxMsg();

    /**
    * Copy constructor
    */
    WxMsg(const WxMsg &msg);
    
    /**
    * Destructor
    */
	virtual ~WxMsg();
    
    /**
    * Sets the pointer to user defined data to pass it to the message handler
    * This data should be allocated dynamicaly(on the heap) if the message
    * need to be processed asynchronously and the messsage handler 
    * should delete this data after message processing to 
    * avoid memory leaks
    *
    * @param    pvData pointer to user defined data block (usually
    *           a structure or class)
    */
    void  setData(void* pvData)
    {m_pvData = pvData;}

    /**
    * Gets the pointer to user defined data
    *
    * @return   pointer to user defined data block (usually
    *           a structure or class)
    */
    void* getData(){return m_pvData;}

    /**
    * Sets message ID
    *
    * @param    iID message unique ID 
    */
    void  setID(int iID){m_iID = iID;}

    /**
    * Sets message ID
    *
    * @return   message unique ID 
    */
    int   getID(){return m_iID;}

    /**
    * Clones (gets the copy) of the message
    *
    * @return   pointer to created object of WxMsg class
    */
    virtual WxMsg* clone() const;
    
private:
    int   m_iID;
    void* m_pvData;
};

#endif // #ifndef WxMsg_h_included
