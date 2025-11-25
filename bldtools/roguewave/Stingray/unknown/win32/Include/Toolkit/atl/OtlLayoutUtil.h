// OtlLayoutUtil.h
// Copyright © 1999, 2002 Rogue Wave Software Inc.  
// All Rights Reserved

#ifndef __OTLLAYOUTUTIL_H__
#define __OTLLAYOUTUTIL_H__

#ifndef __OTLBASE_H__
	#error otllayoututil.h requires otlbase.h to be included first
#endif

#include <Toolkit\atl\otlwindownode.h>

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

namespace StingrayOTL
{

/////////////////////////////////////////////////////////////////////////////
// COtlLayoutFactory

class COtlLayoutFactory
{
public:


	BOOL AutoPopulateNodeWnd( COtlLayoutNode* pParentNode,
										HWND hwndParent)
	{
		OTLASSERT(::IsWindow(hwndParent));
		if(!pParentNode) return FALSE;
		// iterate through the children, allocating and adding as we go
		HWND hwndChild = ::GetWindow(hwndParent, GW_CHILD);
		while(hwndChild) 
		{
			COtlWindowNode* pNode = CreateNodeWnd( hwndChild, hwndParent);
			if( pNode )
				pParentNode->AddChild(pNode);
			hwndChild = ::GetNextWindow(hwndChild, GW_HWNDNEXT);
		}
		return TRUE;											
	}


	COtlWindowNode* CreateNodeWnd(	HWND hwndAttach, 
									HWND hwndParent,
									COtlLayoutNode* pParentNode=NULL) 
	{
		COtlWindowNode* pNode = new COtlWindowNode;
		if(!pNode) return pNode;

		// now, try to autoset and attach. If failure, dealloc and return NULL for failure.
		// (note: autoset must be done first for proper intialization order).
		if( (!OnAutoSetNode(pNode)) || (!pNode->AttachWnd(hwndAttach, hwndParent)) ) 
		{
			delete pNode;
			return NULL;
		}

		// Must perform add after attach phase 
		if(pParentNode) 
		{
			if(!pParentNode->AddChild(pNode)) 
			{
				delete pNode;
				return NULL;
			}
		}
		
		return pNode;
	}

	COtlWindowNode* CreateNodeWnd(	const int nIDAttachWnd, 
									HWND hwndParent,
									COtlLayoutNode* pParentNode=NULL )
	{
		OTLASSERT(hwndParent);
		HWND hwndAttach = ::GetDlgItem(hwndParent, nIDAttachWnd);
		// invalid control ID
		OTLASSERT(hwndAttach);
		if(!hwndAttach)
			return NULL;
		return CreateNodeWnd(hwndAttach, hwndParent, pParentNode);
	}

	BOOL OnAutoSetNode(COtlLayoutNode* pNode) { return TRUE; }

	int CreateNodeWndArray(	const UINT* lpuIDs,int nIDCount,
							HWND hwndParent,
							COtlLayoutNode* pParentNode )
	{
		// Verify valid memory buffer
		if(!lpuIDs) return -1;
			// Iterate through and add all command ids in the array
		int nAddCount=0;
		UINT uWndID;
		COtlWindowNode* pNodeWnd;
		for(int nID=0;nID < nIDCount; ++nID) 
		{
			uWndID = *lpuIDs++;
			pNodeWnd = CreateNodeWnd(uWndID,hwndParent,pParentNode);
			if(pNodeWnd) 
			{
				++nAddCount;
			}
		}
		return nAddCount;
	}


	COtlLayoutNode* CreateNode(COtlLayoutNode* pParentNode=NULL)
	{
		COtlLayoutNode* pNode = new COtlLayoutNode;
		if( pNode && pParentNode)
		{
			if(!pParentNode->AddChild(pNode)) 
			{
				delete pNode;
				pNode=(COtlLayoutNode *)NULL;
			}
		}
		return pNode;
	}


};

};	// namespace StingrayOTL

#endif // __OTLLAYOUTUTIL_H__
