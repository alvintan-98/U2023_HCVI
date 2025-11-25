//-----------------------------------------------------------------------------
//
//  Workfile:       WxMsg.cpp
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
#include "WxMsg.h"


WxMsg::WxMsg()
{
    m_iID = UNDEF_MSG_ID;
    m_pvData = NULL;
}

WxMsg::WxMsg(const WxMsg &msg) 
{
    this->m_iID = msg.m_iID;
    this->m_pvData = msg.m_pvData;
}

WxMsg::~WxMsg()
{

}

WxMsg* WxMsg::clone() const 
{
    return new WxMsg(*this);
}
