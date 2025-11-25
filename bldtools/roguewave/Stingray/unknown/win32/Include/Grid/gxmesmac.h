 // This is a part of the Objective Grid C++ Library.
// Copyright (C) 1999, 2002 Rogue Wave Software Inc.
// All rights reserved.
//
// This source code is only intended as a supplement to
// the Objective Grid Classes Reference and related
// electronic documentation provided with the library.
// See these sources for detailed information regarding
// the Objective Grid product.
//
// Author: Stefan Hoenig
//

// gxmesmac.h : Declarations for the Currency Control
//
//
// The source code for this control has been copied
// from Objective Toolkit.
//

// [VC7] Modified runtime and dyncreate macros for VC7.

#ifndef _GXMESMACROS_H
#define _GXMESMACROS_H

#define CCERUNTIME_CLASS(class_name) ((CRuntimeClass*)(&class_name::class##class_name))

// [VC7] Acually the same for AFXDLL and Lib versions, so put outside the ifdef.
#define CCEIMPLEMENT_DYNCREATE(class_name, base_class_name, act_base) \
	CObject* PASCAL class_name::CreateObject() \
		{ return new class_name; } \
	CCEIMPLEMENT_RUNTIMECLASS(class_name, base_class_name, 0xFFFF, \
		class_name::CreateObject, act_base) \

#ifdef _AFXDLL // AFXDLL
#if (_MFC_VER >= 0x0700) // VC7
#define CCEIMPLEMENT_RUNTIMECLASS(class_name, base_class_name, wSchema, pfnNew, act_base) \
	CRuntimeClass* PASCAL class_name::GetThisClass() \
		{ return CCERUNTIME_CLASS(class_name); } \
	const AFX_DATADEF CRuntimeClass class_name::class##class_name = { \
		#class_name, sizeof(class class_name), wSchema, pfnNew, \
			&act_base::GetThisClass, NULL }; \
	CRuntimeClass* class_name::GetRuntimeClass() const \
		{ return RUNTIME_CLASS(class_name); } \

#else // VC6
#define CCEIMPLEMENT_RUNTIMECLASS(class_name, base_class_name, wSchema, pfnNew, act_base) \
	CRuntimeClass* PASCAL class_name::_GetBaseClass() \
		{ return CCERUNTIME_CLASS(act_base); } \
	const AFX_DATADEF CRuntimeClass class_name::class##class_name = { \
		#class_name, sizeof(class class_name), wSchema, pfnNew, \
			&class_name::_GetBaseClass, NULL }; \
	CRuntimeClass* class_name::GetRuntimeClass() const \
		{ return RUNTIME_CLASS(class_name); } \

#endif

#else // LIB
#define CCEIMPLEMENT_RUNTIMECLASS(class_name, base_class_name, wSchema, pfnNew, act_base) \
	const AFX_DATADEF CRuntimeClass class_name::class##class_name = { \
		#class_name, sizeof(class class_name), wSchema, pfnNew, \
			RUNTIME_CLASS(act_base), NULL }; \
	CRuntimeClass* class_name::GetRuntimeClass() const \
		{ return RUNTIME_CLASS(class_name); } \

#endif

#ifdef _AFXDLL // AFXDLL
#if (_MFC_VER >= 0x0700) // VC7
#define CCEBEGIN_MESSAGE_MAP(theClass, baseClass) \
	template<class baseClass>\
	const AFX_MSGMAP* PASCAL theClass##<baseClass>::GetThisMessageMap() \
		{ return &theClass##<baseClass>::messageMap; } \
	template<class baseClass>\
	const AFX_MSGMAP* theClass##<baseClass>::GetMessageMap() const \
		{ return &theClass##<baseClass>::messageMap; } \
	template<class baseClass>\
	AFX_DATADEF const AFX_MSGMAP theClass##<baseClass>::messageMap = \
	{ &baseClass::GetThisMessageMap, &theClass##<baseClass>::_messageEntries[0] }; \
	template<class baseClass>\
	const AFX_MSGMAP_ENTRY theClass##<baseClass>::_messageEntries[] = \
	{ \

#else // VC6
#define CCEBEGIN_MESSAGE_MAP(theClass, baseClass) \
	template<class baseClass>\
	const AFX_MSGMAP* PASCAL theClass##<baseClass>::_GetBaseMessageMap() \
		{ return &baseClass::messageMap; } \
	template<class baseClass>\
	const AFX_MSGMAP* theClass##<baseClass>::GetMessageMap() const \
{ return &theClass##<baseClass>::messageMap; } \
	template<class baseClass>\
	AFX_DATADEF const AFX_MSGMAP theClass##<baseClass>::messageMap = \
	{ &theClass::_GetBaseMessageMap, &theClass##<baseClass>::_messageEntries[0] }; \
	template<class baseClass>\
	const AFX_MSGMAP_ENTRY theClass##<baseClass>::_messageEntries[] = \
	{ \

#endif
#else // LIB
#define CCEBEGIN_MESSAGE_MAP(theClass, baseClass) \
	template<class baseClass>\
	const AFX_MSGMAP* theClass##<baseClass>::GetMessageMap() const\
{ return &theClass##<baseClass>::messageMap; } \
	template<class baseClass>\
	AFX_DATADEF const AFX_MSGMAP theClass##<baseClass>::messageMap = \
	{ &baseClass::messageMap, &theClass##<baseClass>::_messageEntries[0] }; \
	template<class baseClass>\
	const AFX_MSGMAP_ENTRY theClass##<baseClass>::_messageEntries[] = \
	{ \

#endif
// use for intermediate base classes (refer designer code for sample).
#ifdef _DX_USE_DLL_MAP
#ifdef _AFXDLL // AFXDLL
#if (_MFC_VER >= 0x0700) // VC7
#define CCEINTERBEGIN_MESSAGE_MAP(theClass, baseClass, templateClass) \
	template<class templateClass>\
	const AFX_MSGMAP* PASCAL theClass##<templateClass>::GetThisMessageMap() \
		{ return &baseClass::messageMap; } \
	template<class templateClass>\
	const AFX_MSGMAP* theClass##<templateClass>::GetMessageMap() const \
{ return &theClass##<templateClass>::messageMap; } \
	template<class templateClass>\
	AFX_DATADEF const AFX_MSGMAP theClass##<templateClass>::messageMap = \
	{ &theClass::GetThisMessageMap, &theClass##<templateClass>::_messageEntries[0] }; \
	template<class templateClass>\
	const AFX_MSGMAP_ENTRY theClass##<templateClass>::_messageEntries[] = \
	{ \

#else // VC6
#define CCEINTERBEGIN_MESSAGE_MAP(theClass, baseClass, templateClass) \
	template<class templateClass>\
	const AFX_MSGMAP* PASCAL theClass##<templateClass>::_GetBaseMessageMap() \
		{ return &baseClass::messageMap; } \
	template<class templateClass>\
	const AFX_MSGMAP* theClass##<templateClass>::GetMessageMap() const \
{ return &theClass##<templateClass>::messageMap; } \
	template<class templateClass>\
	AFX_DATADEF const AFX_MSGMAP theClass##<templateClass>::messageMap = \
	{ &theClass::_GetBaseMessageMap, &theClass##<templateClass>::_messageEntries[0] }; \
	template<class templateClass>\
	const AFX_MSGMAP_ENTRY theClass##<templateClass>::_messageEntries[] = \
	{ \

#endif
#else // LIB
#define CCEINTERBEGIN_MESSAGE_MAP(theClass, baseClass, templateClass) \
	template<class templateClass>\
	const AFX_MSGMAP* theClass##<templateClass>::GetMessageMap() const \
{ return &theClass##<templateClass>::messageMap; } \
	template<class templateClass>\
	AFX_DATADEF const AFX_MSGMAP theClass##<templateClass>::messageMap = \
	{ &baseClass::messageMap, &theClass##<templateClass>::_messageEntries[0] }; \
	template<class templateClass>\
	const AFX_MSGMAP_ENTRY theClass##<templateClass>::_messageEntries[] = \
	{ \

#endif
#endif //0 excluded

#endif //_GXMESMACROS_H
