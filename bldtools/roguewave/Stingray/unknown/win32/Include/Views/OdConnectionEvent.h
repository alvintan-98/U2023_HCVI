/////////////////////////////////////////////////////////////////////////////
//@doc CODConnectionEvent
//@module OdConnectionEvent.h | Connection event class.
// 
// Objective Views<tm>
// <nl>Copyright (C) 1999, 2002 Rogue Wave Software Inc.               
// 
// This source code is only intended as a supplement to the Objective 
// Views User's Guide and related electronic documentation provided with 
// the library. See these sources for detailed information regarding the 
// Objective Views product.
// 
// Author: Jeff Boenig
// <nl>Created: 2/99
// 
/////////////////////////////////////////////////////////////////////////////
#pragma once
#ifndef __ODCONNECTIONEVENT_H__
#define __ODCONNECTIONEVENT_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

#ifndef __EVENT_H__
#include <foundation/events/Event.h>
#endif

#ifndef __EVENTLISTENER_H__
#include <foundation/events/EventListener.h>
#endif

#include <foundation/sflguids.h>

#define OD_CONNECTION_MOVE     0   // Indicates that the connection has moved
#define OD_CONNECTION_REMOVE   1   // Indicates that the connection has been removed

/////////////////////////////////////////////////////////////////////////////
//@doc IODConnectionEvent
//
//@class IODConnectionEvent | Interface to connection events. Connection
// events are used to notify symbols of changes that occur on connections.
// These events are routed though <c CODConnection> objects from one symbol
// to another. For example, when a symbol moves it queues up connection move
// events to all of its connections that are affected by the move. The
// connection event contains a pointer to the port that caused the event
// and an integer notification code. The notification code can be either
// OD_CONNECTION_MOVE or OD_CONNECTION_REMOVE. Custom notification codes
// can be added as well.
//
//@base public | IEvent
//
//@xref <c CODConnectionEvent>
//
class __declspec(uuid("3D80F541-D51B-11d2-8CAB-0010A4F36466"))
IODConnectionEvent : public sfl::IEvent
{
public:
	//@cmember
	/* Return a pointer to the port associated with this connection event. */
	virtual CODPortComponent* GetPort() = 0;

	//@cmember
	/* Return the notification code associated with this connection event. */
	virtual int GetNotifyCode() const = 0;
};

/////////////////////////////////////////////////////////////////////////////
//@doc CODConnectionEvent
//
//@class CODConnectionEvent | This class implements the
// <c IODConnectionEvent> interface. It contains a reference count member
// variable, a pointer to a port, and an integer notification code.
//
//@base public | IODConnectionEvent
//
//@xref <c IODConnectionEvent>
//
class CODConnectionEvent : public IODConnectionEvent
{
// Constructor/destructor
public:

	//@cmember
	/* Construct a connection event given a port and notification code. */
	CODConnectionEvent(CODPortComponent* pPort, const int nNotifyCode);

	//@cmember
	/* Destroy a connection event. */
	virtual ~CODConnectionEvent();

// Attributes
protected:
	//@cmember
	/* Reference count. */
	unsigned long m_ulRefCount;
	//@cmember
	/* Pointer to port on which the event occurred. */
	CODPortComponent* m_pPort;
	//@cmember
	/* Notification code indicating what occurred on the connection. */
	int m_nNotifyCode;

// Operations
public:

	BEGIN_GUID_MAP(CODConnectionEvent)
		GUID_ENTRY(sfl::IQueryGuid)
		GUID_ENTRY(sfl::IRefCount)
		GUID_ENTRY(sfl::IEvent)
		GUID_ENTRY(IODConnectionEvent)
	END_GUID_MAP

	//@cmember
	/* Add a reference to this object. */
	ULONG STDMETHODCALLTYPE AddRef();

	//@cmember
	/* Release a reference to this object. */
	ULONG STDMETHODCALLTYPE Release();

	//@cmember
	/* Dispatches the event to the given event listener. */
	virtual bool Dispatch(sfl::IQueryGuid* pIListener);

	//@cmember
	/* Return a pointer to the port associated with this connection event. */
	virtual CODPortComponent* GetPort();

	//@cmember
	/* Return the notification code associated with this connection event. */
	virtual int GetNotifyCode() const;
};

/////////////////////////////////////////////////////////////////////////////
//@doc IODConnectionEventListener
//
//@class IODConnectionEventListener | Interface to handle connection events.
// Connection event listeners map connection events onto virtual member
// functions for handling.
//
//@base public | IEventListener
//
//@xref <c CODSymbolComponent>
//
class __declspec(uuid("969527E1-D426-11d2-8CAA-0010A4F36466"))
IODConnectionEventListener : public sfl::IEventListener
{
public:
	//@cmember
	/* Called by the framework when a given connection is moving. */
	virtual BOOL OnConnectionMove(CODConnection* pConnection) = 0;
	//@cmember
	/* Called by the framework when the dependent on the given connection is removed. */
	virtual BOOL OnRemoveDependent(CODConnection* pConnection) = 0;
};

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODCONNECTIONEVENT_H__

/////////////////////////////////////////////////////////////////////////////
