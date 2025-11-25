// This is a part of the Objective Grid Pro C++ Library.
// Copyright (C) 1999, 2002 Rogue Wave Software Inc.
// All rights reserved.
//
// This source code is only intended as a supplement to
// the Objective Grid Classes Reference and related
// electronic documentation provided with the library.
// See these sources for detailed information regarding
// the Objective Grid product.
//
// Author: Daniel Jebaraj
//

#ifndef _GX_EXMAN_H__
#define _GX_EXMAN_H__

#if _MFC_VER >= 0x0400 

// helper class for managing captive objects
// CGXCaptiveManagerNoRef
template <class T>
class CGXCaptiveManagerNoRef
{
public:
	CGXCaptiveManagerNoRef();
	virtual ~CGXCaptiveManagerNoRef();

	T* CreateObject();
	void RecycleObject(T* pObject);
	
	CList<T*, T*&>* GetList()
	{return &m_pLstT;};



//implementation
protected:
	CList<T*, T*&> m_pLstT;
	
// clean up
	void CleanObjects();
};


template <class T>
CGXCaptiveManagerNoRef<T>::CGXCaptiveManagerNoRef()
{
 //
}

template <class T>
CGXCaptiveManagerNoRef<T>::~CGXCaptiveManagerNoRef()
{
	CleanObjects();
}

template <class T>
T* CGXCaptiveManagerNoRef<T>::CreateObject()
{
	if(GetList()->IsEmpty())
	{
		T* p = new T;
		return p;
	}
	else
		return GetList()->RemoveTail();
}
	
template <class T>
void CGXCaptiveManagerNoRef<T>::RecycleObject(T* pObject)
{
	// check to see if the element is already in the list
	ASSERT(GetList()->Find(pObject) == NULL);	

	GetList()->AddTail(pObject);
}
	
// clean up
template <class T>
void CGXCaptiveManagerNoRef<T>::CleanObjects()
{
	// iterate through the list and call delete
	CList<T*, T*&>* pList = GetList();

	TRACE1("The number of objects in CGXCaptiveManager is: %i\n", pList->GetCount());

	ASSERT(pList!=NULL);

	POSITION pos = pList->GetHeadPosition();
	
	T* pObject = NULL;

	while (pos != NULL)
	{	
		pObject = pList->GetNext(pos);
	
		if(pObject != NULL)
			delete pObject;
	}	

	pList->RemoveAll();
}



#endif //_MFC_VER >= 0x0400 

#endif //_GX_EXMAN_H__
