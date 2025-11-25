/////////////////////////////////////////////////////////////////////////////
//@doc CODConnection
//@module OdConnection.h | Interface of the <c CODConnection> class.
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
// <nl>Created: 1/98
// 
/////////////////////////////////////////////////////////////////////////////
#pragma once
#ifndef __ODCONNECTION_H__
#define __ODCONNECTION_H__

#ifndef __EVENT_H__
#include <foundation\events\Event.h>
#endif

#ifndef __EVENTQUEUE_H__
#include <foundation\events\EventQueue.h>
#endif

typedef sfl::CEventQueueEntry EventQueueEntry;

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

class CODSymbolComponent;  // forward reference for CODConnectionMap

/////////////////////////////////////////////////////////////////////////////
// CODConnection
//
//@class A connection binds together two ports and establishes a bridge
// between two symbols. Each port is owned by a symbol. Each connection
// has pointers to two ports. One port is referred to as the source port
// and the other port is referred to as the target port. The symbol that
// owns the source port is referred to as the source symbol. The symbol
// that owns the target port is referred to as the target symbol. The
// names source and target do not imply a direction; they are only used
// to distguish between the two ports on the connection.
//
// Events can be passed between the two symbols through a connection.
// The connection acts as an event router and event queue. The class
// <c CODConnectionEvent> is queued up on the connection by one of the
// two symbols when the symbol moves or is deleted. This communication
// mechanism is what allows connected symbols and links to follow one
// another when one or the other moves.
//
//@base public | CObject
//
//@xref <c CODPortComponent>
//
class CODConnection : public CObject, public sfl::IEventRouter, public sfl::IEventQueue
{
	DECLARE_SERIAL(CODConnection)

// Construction/Destruction
public:
	//@cmember
	/* Constructor. */
	CODConnection(CODPortComponent *pSourcePort = NULL, CODPortComponent* pTargetPort = NULL);
	//@cmember
	/* Destructor. */
	virtual ~CODConnection();

// Attributes
protected:

	//@cmember
	/* Reference count value. */
	ULONG m_ulRefCount;

	//@cmember
	/* The port on the source component the link is connected to. */
	CODPortComponent* m_pSourcePort;
	//@cmember
	/* The port on the target component the link is connected to. */
	CODPortComponent* m_pTargetPort;

	//@cmember
	/* Maximum size of connection event queue. */
	static int m_nMaxEvents;
	//@cmember
	/* List of queued events. */
	CList<EventQueueEntry,EventQueueEntry&> m_eventQueue;

public:

	/////////////////////////////////////////////////////////////////////////
	// IODObject interface

	BEGIN_GUID_MAP(CODConnection)
		GUID_ENTRY(sfl::IEventRouter)
		GUID_ENTRY(sfl::IEventQueue)
	END_GUID_MAP

	//@cmember
	/* Retrieve a pointer to an interface supported by this object. */
	HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid, void ** ppvObject);
	//@cmember
	/* Add a reference to this object. */
	ULONG STDMETHODCALLTYPE AddRef();
	//@cmember
	/* Release a reference to this object. */
	ULONG STDMETHODCALLTYPE Release();

	//////////////////////////////////////////////////////////////////////
	// IEventRouter interface

	//@cmember
	/* Routes event objects to event listeners. */
	virtual bool RouteEvent(sfl::IEvent* pIEvent);
	//@cmember
	/* Add an event listener to the controller. */
	virtual bool AddListener(sfl::IEventListener* pIListener);
	//@cmember
	/* Remove an event listener from the controller. */
	virtual bool RemoveListener(sfl::IEventListener* pIListener);

	//////////////////////////////////////////////////////////////////////
	// IEventQueue interface

	//@cmember
	/* Place an event in the queue and assign it a priority. */
	virtual bool QueueEvent(sfl::IEvent* pIEvent, const UINT nPriority);
	//@cmember
	/* Remove next event from the queue and send it to an event router. */
	virtual bool DispatchEvent(sfl::IEventRouter* pIEventRouter);
	//@cmember
	/* Remove all events from the queue without dispatching them. */
	virtual void ClearAllEvents();

	//@cmember
	/* Set maximum size of connection event queue. */
	void SetMaxEvents(const int nEventCount);

	//@cmember
	/* Breaks the connection between the two ports. */
	void Break();

	//@cmember
	/* Gets a pointer to the port at the source end of the connection. */
	CODPortComponent* GetSourcePort() const;
	//@cmember
	/* Sets the port at the source end of the connection. */
	void SetSourcePort(CODPortComponent *pSourcePort);

	//@cmember
	/* Gets a pointer to the port at the target end of the connection. */
	CODPortComponent* GetTargetPort() const;
	//@cmember
	/* Gets a pointer to the port at the target end of the connection. */
	void SetTargetPort(CODPortComponent* pTargetPort);

	//@cmember
	/* Compares the location of both ports. */
	BOOL ComparePortLocations() const;

	//@cmember
	/* Determines if the dependent symbol should follow the given port. */
	virtual BOOL ConnectionFollows(CODPortComponent* pPort) const;
	//@cmember
	/* Determines if the dependent symbol should follow the source port. */
	virtual BOOL FollowsSource() const;
	//@cmember
	/* Determines if the dependent symbol should follow the target port. */
	virtual BOOL FollowsTarget() const;

// Operations
public:
	//@cmember
	/* Serializes the link component. */
	virtual void Serialize(CArchive& ar);

// Implementation
public:
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif //_DEBUG
};

///////////////////////////////////////////////////////////////////////////
// CODConnection inline methods

//@mfunc Gets the port at the source end of the connection.
//@rdesc A pointer to the source port.
inline CODPortComponent* CODConnection::GetSourcePort() const
{ 
	return m_pSourcePort; 
}

//@mfunc Gets the port at the target end of the connection.
//@rdesc A pointer to the target port.
inline CODPortComponent* CODConnection::GetTargetPort() const
{
	return m_pTargetPort; 
}

///////////////////////////////////////////////////////////////////////////
// CODConnection member variable descriptions

//@mdata CODPortComponent* | CODConnection | m_pSourcePort | The port 
// on the source symbol the link is connected to.
//@mdata CODPortComponent* | CODConnection | m_pTargetPort | The port
// on the target symbol the link is connected to.

///////////////////////////////////////////////////////////////////////////
// Set definitions

//@type CODConnectionSet | A <c CCArray_T> of <c CODConnection> pointers.
typedef sfl::CCArray_T<CODConnection*,CODConnection*> CODConnectionSet;

//@type CODConnectionIterator | An <c Iterator_T> for <c CODConnection> collections.
typedef sfl::Iterator_T<CODConnection*> CODConnectionIterator;

/////////////////////////////////////////////////////////////////////////////
// CODConnectionMap
//
//@class A connection map maintains a mapping between connections and ports.
// It is used during the notification process to ensure that circular
// relationships are not traversed more than once. An entry in the map
// indicates that the given connection has been notified. The key value in
// the map is a <c CODConnection> pointer. The data value in the map is a
// <c CODPortComponent> pointer. The pointer to the port indicates which
// port on the connection has been visited. If the port pointer is NULL,
// then both ports on the connection have been visited.
//
//@base public | CMapPtrToPtr
//
class CODConnectionMap : public CMapPtrToPtr
{
public:
// Construction/Destruction
public:
	//@cmember
	/* Constructor. */
	CODConnectionMap();
	//@cmember
	/* Destructor. */
	virtual ~CODConnectionMap();

	//@cmember
	/* Add a connection/port pair to the map. */
	void AddEntry(CODConnection* pConnection, CODPortComponent* pPort);
	//@cmember
	/* Test to see if the connection/port pair exists in the map. */
	BOOL ContainsEntry(CODConnection* pConnection, CODPortComponent* pPort) const;
	//@cmember
	/* Add all connections in the given set of symbols to the map. */
	void AddSymbols(CODComponentSet* pCompSet);
	//@cmember
	/* Add all connections in the given symbol to the map. */
	void AddSymbol(CODSymbolComponent* pSymbol);
	//@cmember
	/* Retrieve all the symbols that have connection/port in the map. */
	void GetSymbols(CODComponentSet* pCompSet);
};

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODCONNECTION_H__

///////////////////////////////////////////////////////////////////////////
