/////////////////////////////////////////////////////////////////////////////
//@doc
//@module OdGuids.h | This module contains GUID declarations for
// Objective Views interfaces. If initguid.h is included before
// this file, the GUIDs are defined.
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
// <nl>Created: 8/98
// 
/////////////////////////////////////////////////////////////////////////////

// {0BC88DA0-295D-11d2-B329-006008AFE059}
DEFINE_GUID(IID_IODGraph, 
0xbc88da0, 0x295d, 0x11d2, 0xb3, 0x29, 0x0, 0x60, 0x8, 0xaf, 0xe0, 0x59);
class __declspec(uuid("0BC88DA0-295D-11d2-B329-006008AFE059")) IODGraph;

// {0BC88DA1-295D-11d2-B329-006008AFE059}
DEFINE_GUID(IID_IODNode, 
0xbc88da1, 0x295d, 0x11d2, 0xb3, 0x29, 0x0, 0x60, 0x8, 0xaf, 0xe0, 0x59);
class __declspec(uuid("0BC88DA1-295D-11d2-B329-006008AFE059")) IODNode;

// {0BC88DA3-295D-11d2-B329-006008AFE059}
DEFINE_GUID(IID_IODEdge, 
0xbc88da3, 0x295d, 0x11d2, 0xb3, 0x29, 0x0, 0x60, 0x8, 0xaf, 0xe0, 0x59);
class __declspec(uuid("0BC88DA3-295D-11d2-B329-006008AFE059")) IODEdge;

// {F2610FA0-295C-11d2-B329-006008AFE059}
DEFINE_GUID(IID_IODPropertyContainer, 
0xf2610fa0, 0x295c, 0x11d2, 0xb3, 0x29, 0x0, 0x60, 0x8, 0xaf, 0xe0, 0x59);
class __declspec(uuid("F2610FA0-295C-11d2-B329-006008AFE059")) IODPropertyContainer;

// {54400811-77FA-11d2-B3A7-006008AFE059}
DEFINE_GUID(IID_IODPoints, 
0x54400811, 0x77fa, 0x11d2, 0xb3, 0xa7, 0x0, 0x60, 0x8, 0xaf, 0xe0, 0x59);
class __declspec(uuid("54400811-77FA-11d2-B3A7-006008AFE059")) IODPoints;

// {54400812-77FA-11d2-B3A7-006008AFE059}
DEFINE_GUID(IID_IODVertices, 
0x54400812, 0x77fa, 0x11d2, 0xb3, 0xa7, 0x0, 0x60, 0x8, 0xaf, 0xe0, 0x59);
class __declspec(uuid("54400812-77FA-11d2-B3A7-006008AFE059")) IODVertices;

// {7879ED00-77FA-11d2-B3A7-006008AFE059}
DEFINE_GUID(IID_IODLinkShape, 
0x7879ed00, 0x77fa, 0x11d2, 0xb3, 0xa7, 0x0, 0x60, 0x8, 0xaf, 0xe0, 0x59);
class __declspec(uuid("7879ED00-77FA-11d2-B3A7-006008AFE059")) IODLinkShape;

// {3D80F541-D51B-11d2-8CAB-0010A4F36466}
DEFINE_GUID(IID_IODConnectionEvent, 
0x3d80f541, 0xd51b, 0x11d2, 0x8c, 0xab, 0x0, 0x10, 0xa4, 0xf3, 0x64, 0x66);
class __declspec(uuid("3D80F541-D51B-11d2-8CAB-0010A4F36466")) IODConnectionEvent;

// {969527E1-D426-11d2-8CAA-0010A4F36466}
DEFINE_GUID(IID_IODConnectionEventListener, 
0x969527e1, 0xd426, 0x11d2, 0x8c, 0xaa, 0x0, 0x10, 0xa4, 0xf3, 0x64, 0x66);
class __declspec(uuid("969527E1-D426-11d2-8CAA-0010A4F36466")) IODConnectionEventListener;

// {D95F4310-E935-11d2-B37F-006008AFB3D7}
DEFINE_GUID(IID_IODScriptModel, 
0xd95f4310, 0xe935, 0x11d2, 0xb3, 0x7f, 0x0, 0x60, 0x8, 0xaf, 0xb3, 0xd7);
interface __declspec(uuid("D95F4310-E935-11d2-B37F-006008AFB3D7")) IODScriptModel;

// {09256A00-F1E8-11d2-B37F-006008AFB3D7}
DEFINE_GUID(IID_IODCodeEditor, 
0x9256a00, 0xf1e8, 0x11d2, 0xb3, 0x7f, 0x0, 0x60, 0x8, 0xaf, 0xb3, 0xd7);
interface __declspec(uuid("09256A00-F1E8-11d2-B37F-006008AFB3D7")) IODCodeEditor;

// {09256A01-F1E8-11d2-B37F-006008AFB3D7}
DEFINE_GUID(IID_IODEventBar, 
0x9256a01, 0xf1e8, 0x11d2, 0xb3, 0x7f, 0x0, 0x60, 0x8, 0xaf, 0xb3, 0xd7);
interface __declspec(uuid("09256A01-F1E8-11d2-B37F-006008AFB3D7")) IODEventBar;

// {56185E10-F1EC-11d2-B37F-006008AFB3D7}
DEFINE_GUID(IID_IODWindowNotifySink, 
0x56185e10, 0xf1ec, 0x11d2, 0xb3, 0x7f, 0x0, 0x60, 0x8, 0xaf, 0xb3, 0xd7);
interface __declspec(uuid("56185E10-F1EC-11d2-B37F-006008AFB3D7")) IODWindowNotifySink;

// {56185E11-F1EC-11d2-B37F-006008AFB3D7}
DEFINE_GUID(IID_IODPopNotifySink, 
0x56185e11, 0xf1ec, 0x11d2, 0xb3, 0x7f, 0x0, 0x60, 0x8, 0xaf, 0xb3, 0xd7);
interface __declspec(uuid("56185E11-F1EC-11d2-B37F-006008AFB3D7")) IODPopNotifySink;

// {56185E12-F1EC-11d2-B37F-006008AFB3D7}
DEFINE_GUID(IID_IODColorChangeSink, 
0x56185e12, 0xf1ec, 0x11d2, 0xb3, 0x7f, 0x0, 0x60, 0x8, 0xaf, 0xb3, 0xd7);
interface __declspec(uuid("56185E12-F1EC-11d2-B37F-006008AFB3D7")) IODColorChangeSink;

// {56185E13-F1EC-11d2-B37F-006008AFB3D7}
DEFINE_GUID(IID_IODEnumChangeSink, 
0x56185e13, 0xf1ec, 0x11d2, 0xb3, 0x7f, 0x0, 0x60, 0x8, 0xaf, 0xb3, 0xd7);
interface __declspec(uuid("56185E13-F1EC-11d2-B37F-006008AFB3D7")) IODEnumChangeSink;

// {47809E40-F2B8-11d2-B380-006008AFB3D7}
DEFINE_GUID(IID_IODScriptLanguage, 
0x47809e40, 0xf2b8, 0x11d2, 0xb3, 0x80, 0x0, 0x60, 0x8, 0xaf, 0xb3, 0xd7);
interface __declspec(uuid("47809E40-F2B8-11d2-B380-006008AFB3D7")) IODScriptLanguage;



