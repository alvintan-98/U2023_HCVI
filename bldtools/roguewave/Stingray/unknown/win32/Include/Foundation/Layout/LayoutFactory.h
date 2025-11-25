/////////////////////////////////////////////////////////////////////////////
// LayoutFactory.h : SFL Layout Node Factory
//
// Stingray Foundation Library
// Copyright © 1999, 2002 Rogue Wave Software Inc.
// All rights reserved.
// 
// This source code is only intended as a supplement to the Stingray
// Foundation Library and related electronic documentation provided with
// the library. See these sources for detailed information regarding the
// product.
//
// Author:       Gilberto Araya
// Description:  SFL Layout Manager node factory definition
//


#pragma once

#if !defined(_SFL)
#define _SFL
#endif


#include <foundation\Patterns\Factory.h>
#include <foundation\Layout\LayoutBase.h>

#include <foundation\stwarn.h>

#include <map>

#include <foundation\stwarnp.h>

namespace stingray {
namespace foundation {

//@doc


typedef foundation::ILayoutNode* (*_LayoutNodeCreator)();
typedef void (*_LayoutNodeDestructor)(foundation::ILayoutNode*);
struct LayoutMapEntry
{
	const GUID* pguid;
	_LayoutNodeCreator creator;
	_LayoutNodeDestructor destructor;
};

#define BEGIN_LAYOUT_MAP()	\
	namespace stingray{ namespace foundation {	\
	foundation::LayoutMapEntry __LayoutMap[] = {

#define LAYOUT_MAP_ENTRY(nodeClass)	\
	{&__uuidof(nodeClass), nodeClass::CreateNode, nodeClass::DeleteNode},

#define END_LAYOUT_MAP() \
	{&IID_NULL, 0, 0}};	\
	};};



// Must declare a Layout Map for this symbol to be defined
extern foundation::LayoutMapEntry __LayoutMap[];


//@class CLayoutFactory |
// Helper class responsible for the creation and destruction of the
// layout nodes. Makes use of the layout map to locate the appropiate
// object factory when a node needs to be created.
class CLayoutFactory
{
public:
	CLayoutFactory(): m_pLayoutMap(__LayoutMap) {}
	CLayoutFactory(LayoutMapEntry* pMap): m_pLayoutMap(pMap) {}

public:
	ILayoutNode* CreateLayoutNode(const GUID& guid);
	void DestroyLayoutNode(ILayoutNode* pNode);

protected:
	LayoutMapEntry* m_pLayoutMap;

	LayoutMapEntry* FindEntry(const GUID& guid);
};




};	// namespace stingray::foundation
};	// namespace foundation

