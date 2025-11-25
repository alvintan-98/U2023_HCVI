///////////////////////////////////////////////////////////////////////////////
// Name:        wx/aui/dockguide.h
// Purpose:     wxaui: wx advanced user interface - docking window manager
// Author:      Benjamin I. Williams
// Modified by: jjn
// Created:     2008-09-25
// Copyright:   (C) Copyright 2005-2006, Kirix Corporation, All Rights Reserved
// Licence:     wxWindows Library Licence, Version 3.1
///////////////////////////////////////////////////////////////////////////////

#ifndef _WX_DOCKGUIDE_H_
#define _WX_DOCKGUIDE_H_

// ----------------------------------------------------------------------------
// headers
// ----------------------------------------------------------------------------

#include "wx/defs.h"

#if wxUSE_AUI

#include "wx/aui/auidefs.h"

#include "wx/image.h"
#include "wx/dcclient.h"
#include "wx/frame.h"

// ----------------------------------------------------------------------------
// constants
// ----------------------------------------------------------------------------

static wxColour colourTargetBorder(180, 180, 180);
static wxColour colourTargetShade(206, 206, 206);
static wxColour colourTargetBackground(224, 224, 224);
static wxColour colourIconBorder(82, 65, 156);
static wxColour colourIconBackground(255, 255, 255);
static wxColour colourIconDockingPart1(215, 228, 243);
static wxColour colourIconDockingPart2(180, 201, 225);
static wxColour colourIconShadow(198, 198, 198);
static wxColour colourIconArrow(77, 79, 170);
static wxColour colourHintBackground(0, 64, 255);
static int guideSize = 29;

class WXDLLIMPEXP_AUI wxAuiDockingGuideWindow: public wxWindow
{
public:
    wxAuiDockingGuideWindow();
#ifndef SWIG
    wxAuiDockingGuideWindow(wxWindow* parent, wxRect& rect, int direction, bool center);
#endif
    virtual ~wxAuiDockingGuideWindow() {}
	virtual bool Create(wxWindow* parent, wxRect& rect, int direction, bool center);
    void SetValid(bool vaild);
    bool IsValid();

protected:
    virtual void DrawBackground(wxDC& dc);
    virtual void DrawIcon(wxDC& dc);
    virtual void DrawArrow(wxDC& dc);

    void DrawDottedLine(wxDC& dc, wxPoint point, int length, bool vertical);
    void OnEraseBackground(wxEraseEvent& event);
    void OnPaint(wxPaintEvent& event);

private:
    int m_direction;
    bool m_center;
    bool m_vaild;

#ifndef SWIG
    DECLARE_DYNAMIC_CLASS(wxAuiDockingGuideWindow)
    DECLARE_EVENT_TABLE()
#endif
};

class WXDLLIMPEXP_AUI wxAuiDockingGuide: public wxFrame
{
public:
	virtual ~wxAuiDockingGuide() {}
	virtual int HitTest(int x, int y) = 0;
	virtual void ValidateNotebookDocking(bool valid) = 0;
};

class WXDLLIMPEXP_AUI wxAuiSingleDockingGuide: public wxAuiDockingGuide
{
public:
    wxAuiSingleDockingGuide();
#ifndef SWIG
    wxAuiSingleDockingGuide(wxWindow* parent, int direction);
#endif
    virtual ~wxAuiSingleDockingGuide() {}
	virtual bool Create(wxWindow* parent, int direction);
	virtual int HitTest(int x, int y);
	virtual void ValidateNotebookDocking(bool valid);

protected:
    void OnEraseBackground(wxEraseEvent& event);
    void OnPaint(wxPaintEvent& event);

private:
	wxAuiDockingGuideWindow* target;
    int m_direction;

#ifndef SWIG
    DECLARE_DYNAMIC_CLASS(wxAuiSingleDockingGuide)
    DECLARE_EVENT_TABLE()
#endif
};

class WXDLLIMPEXP_AUI wxAuiCenterDockingGuide: public wxAuiDockingGuide
{
public:
	wxAuiCenterDockingGuide();
#ifndef SWIG
    wxAuiCenterDockingGuide(wxWindow* parent);
#endif
    virtual ~wxAuiCenterDockingGuide() {}
	virtual bool Create(wxWindow* parent);
	virtual int HitTest(int x, int y);
	virtual void ValidateNotebookDocking(bool valid);

protected:
    void OnEraseBackground(wxEraseEvent& event);
    void OnPaint(wxPaintEvent& event);

private:
	wxAuiDockingGuideWindow* targetLeft;
	wxAuiDockingGuideWindow* targetTop;
	wxAuiDockingGuideWindow* targetRight;
	wxAuiDockingGuideWindow* targetBottom;
	wxAuiDockingGuideWindow* targetCenter;

#ifndef SWIG
    DECLARE_DYNAMIC_CLASS(wxAuiCenterDockingGuide)
    DECLARE_EVENT_TABLE()
#endif
};

class WXDLLIMPEXP_AUI wxAuiDockingHintWindow : public wxFrame
{
public:
    wxAuiDockingHintWindow();
#ifndef SWIG
    wxAuiDockingHintWindow(wxWindow* parent);
#endif
    virtual ~wxAuiDockingHintWindow() {}
	virtual bool Create(wxWindow* parent);
    void SetBlindMode(bool blindMode);

protected:
    void MakeVenetianBlinds();
    void OnSize(wxSizeEvent& event);

private:
    bool m_blindMode;

#ifndef SWIG
    DECLARE_DYNAMIC_CLASS(wxAuiDockingHintWindow)
    DECLARE_EVENT_TABLE()
#endif
};

#endif // wxUSE_AUI
#endif //_WX_DOCKGUIDE_H_
