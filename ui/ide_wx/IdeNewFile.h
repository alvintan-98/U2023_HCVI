//
// Copyright (C) LTXC 2012
//               ALL RIGHTS RESERVED
//
// Module: NewFile.h
// Created: Mar 15, 2012
// Description:
//  New File dialog
// 
#pragma once
#include <string>
#ifndef SHEET_WORKS_HXX
#include <Sheetworks.h>
#include "mtplib/expr_fundemental_type.hxx"
#include "mtplib/ev_ExprDisplayMode.hxx"
#include "include/expr.hxx"
#include "include/pointer_base.hxx"
#include "mtplib/ev_type.h"
#endif
#include <ltxControls.h>
#include "include/pointer_base.hxx"
#include "include/spreadsheet.hxx"
#include "include/expr.hxx"
#include "mtplib/ev_ExprDisplayMode.hxx"
#include "mtplib/expr_fundemental_type.hxx"
#include "include/CacheTable.hxx"
#include "mtplib/ev_type.h"
#include <CodeTemplates.h>
#include <wx/dialog.h>
#include <wx/listbox.h>
#include <wx/tipwin.h>

class VariablesSheet;
class VariablesTable : public LTXSheetCacheTable 
{
private:
    CodeTemplate  m_templ;
    CodeTemplateInstantiation m_variables;
    VariablesSheet *m_sheet;

public:
    VariablesTable();
    virtual ~VariablesTable();
    int GetNumberRows();
    int GetNumberCols();
    void SetValue( const wxSheetCoords&, const wxString& ); 
    wxString GetValue( const wxSheetCoords& coords );
    void makeCell( int grid_row, int grid_col );
    void FlushCache();
    void ApplyColumnWidths();
    void Rebuild(bool redrawTable = true);
    void SetTemplate (CodeTemplate templ);
    CodeTemplate GetTemplate() { return m_templ; }
    CodeTemplateInstantiation GetVariables() { return m_variables; }
    void SetSheet (VariablesSheet *sheet) { m_sheet = sheet; }
    VariablesSheet *GetSheet() { return m_sheet; }
};

class VariablesSheet : public UnisonSheet
{
    DECLARE_CLASS(VariablesSheet)
    DECLARE_EVENT_TABLE()

protected:
    wxTipWindow * tipper;
    wxTimer * m_tip_timer;
    wxString m_current_tip;
    wxRect m_current_rect;
    bool m_show_tool_tips;
    int m_tip_delay;

    void killTipTimer();
    void startTipTimer(const  wxString& tip, wxRect& cellRect);
    void OnTipTimer( wxTimerEvent &WXUNUSED(event) );

public:
    VariablesSheet(wxWindow *parent, wxWindowID id,
                   const wxPoint& pos = wxDefaultPosition,
                   const wxSize& size = wxDefaultSize,
                   signed int style = wxWANTS_CHARS,
                   const wxString& name = wxT("VariablesSheet")); // constructor
    virtual ~VariablesSheet(); // destructor

    // because i will call this VERY often, I want it in the test sheet.
    virtual bool GetShowToolTips()
    {
        return m_show_tool_tips;
    }
    virtual void SetShowToolTips(bool setit)
    {
        m_show_tool_tips = setit;
    }
    virtual void SetTipDelay(int delay)
    {
        m_tip_delay = delay;
    }
    // event handlers
    virtual void DoSheetDoubleClickEvent(wxSheetEvent& event);
    void UpdateToolTipHandler(wxMouseEvent& , bool );
    void OnSize(wxSizeEvent &event);
};

class CodeTemplateList : public UnisonListCtrl
{
    DECLARE_CLASS(CodeTemplateList)
    DECLARE_EVENT_TABLE()

private:
    std::vector<CodeTemplate> m_templates;

public:

    // ctor, dtors
    CodeTemplateList (wxWindow *parent, const wxWindowID id);
    virtual ~CodeTemplateList(); ///< destructor

    // value added additions
    virtual void ClearList(); ///< clears the list
    virtual void DoRefresh(); ///< gets fresh template list

    // event handlers
    void OnListSelected(wxListEvent& event);  
    void OnSize(wxSizeEvent &event);
};

class FilesList : public UnisonListCtrl
{
    DECLARE_CLASS(FilesList)
    DECLARE_EVENT_TABLE()

    signed int listItem;
    wxImageList *m_imagelist;
    wxPoint m_clickPos;

public:
    FilesList(wxWindow* parent, wxWindowID id);
    ~FilesList();
    void EditItem();
    void OnMouseClick (wxMouseEvent& event);
    void OnListSelected(wxListEvent& event);  
    void OnListboxActivated(wxListEvent& event);
    void OnListboxRightClick(wxListEvent& event);
    void OnMenu(wxCommandEvent& event);
    void OnSize(wxSizeEvent &event);
};


class NewFileDialog : public wxDialog
{
protected:
    CodeTemplateList *templateList;
    VariablesSheet *variables;
    VariablesTable *variablesTable;
    FilesList *m_filesList;
    wxTextCtrl *m_applibName;

public:
    NewFileDialog(wxWindow *parent,
                  const wxString& message,
                  const wxString& caption,
                  const wxString& type_value = wxEmptyString,                     
                  const wxPoint& pos = wxDefaultPosition);

    ~NewFileDialog();
    void UpdateFiles();
    void SetTemplate (CodeTemplate templ);
    CodeTemplate GetTemplate()
    {
        return variablesTable->GetTemplate();
    }
    CodeTemplateInstantiation GetVariables()
    {
        return variablesTable->GetVariables();
    }
    void OnOK(wxCommandEvent& event);
    void OnApplLib(wxCommandEvent& event);

private:
    DECLARE_EVENT_TABLE()
    DECLARE_DYNAMIC_CLASS(NewFileDialog)
    DECLARE_NO_COPY_CLASS(NewFileDialog)
};



