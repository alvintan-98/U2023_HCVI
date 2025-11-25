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

#ifndef _GX_EXMAP_H__
#define _GX_EXMAP_H__

template<class T>
struct GXEXCELMAPCREATOR
{
	~GXEXCELMAPCREATOR()
	{
		if(GetHandler())
			delete GetHandler();
	};

	WORD type;
	CRuntimeClass* pRClass;
	T* pHandler;
	DWORD dwSizeComp;

	T* GetHandler()
	{
		if(pHandler == NULL)
			pHandler = (T*)pRClass->CreateObject();

		ASSERT(pHandler != NULL);

		return pHandler;
	};
};

template<class T>
class CGXExcelMap
{
public:
	CGXExcelMap(){};
	virtual ~CGXExcelMap(){};
	
	// will return a handler for the record
	virtual T* LocateHandler(WORD w) = 0;
	virtual void Reset() = 0;
	
	virtual CGXGridCore* GetCore() const = 0;
	virtual void SetCore(CGXGridCore* pCore) = 0;
	
	virtual GXEXCELMAPCREATOR<T>* GetHandlerMapEntries() const = 0;
	virtual DWORD GetEntriesNum() = 0;

	//static GXEXCELMAPCREATOR<T>  _handlerMapEntries[];
};

template<class T>
class CGXExcelMapImpl : public CGXExcelMap<T>
{
public:
	CGXExcelMapImpl(){};
	virtual ~CGXExcelMapImpl(){};
	
	// will return a handler for the record
	virtual T* LocateHandler(WORD w);
	virtual void Reset();
	
	virtual CGXGridCore* GetCore() const
	{return m_pCore;};
	
	virtual void SetCore(CGXGridCore* pCore)
	{m_pCore = pCore;};

	virtual GXEXCELMAPCREATOR<T>* GetHandlerMapEntries() const
	{
		return _handlerMapEntries;
	};
	
	virtual DWORD GetEntriesNum()
	{
		return sizeof(_handlerMapEntries) / sizeof(_handlerMapEntries[0]);
	};

protected:
	static GXEXCELMAPCREATOR<T>  _handlerMapEntries[];
	
	CGXGridCore* m_pCore;
};


template<class T>
T* CGXExcelMapImpl<T>::LocateHandler(WORD w)
{
	GXEXCELMAPCREATOR<T>* pMap = GetHandlerMapEntries();
	
	DWORD dwSize = GetEntriesNum();

	WORD bY(0);
	
	for (DWORD dw = 0; dw < dwSize; dw++)
	{
		if(pMap->dwSizeComp == 1)
		{
			BYTE_CHECK(bY, w);
		}
		else
			bY = w;
		
		//TRACE1("The byte value is %x\n", bY);

		if(bY == pMap->type)
			return pMap->GetHandler();
		else
			pMap++;
	};

	// handler not found
	return NULL;
}

template<class T>
void CGXExcelMapImpl<T>::Reset()
{
	GXEXCELMAPCREATOR<T>* pMap = GetHandlerMapEntries();//&CGXExcelMap<T>::_handlerMapEntries[0];
	
	DWORD dwSize = GetEntriesNum();

	for (DWORD dw = 0; dw < dwSize; dw++)
	{
		pMap->GetHandler()->ResetInternalState();
		pMap++;
	}
}

#endif //_GX_EXMAP_H__
