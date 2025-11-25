/////////////////////////////////////////////////////////////////////////////
// Name:        tt_fdrepdlg.h
// Purpose:     TTFindReplaceDialog class
// Author:      
// Modified by:
// Created:     
// RCS-ID:
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _TT_FDREPDLG_H_
#define _TT_FDREPDLG_H_

// For compilers that support precompilation, includes "wx.h".
#include "wx/wxprec.h"

#include "wx/sizer.h"

#include <wx/button.h>
#include <wx/checkbox.h>
#include <wx/radiobox.h>
#include <wx/stattext.h>
#include <wx/textctrl.h>
#include <wx/combobox.h>
#include <wx/settings.h>
#include <wx/statbox.h>

#include <wx/fdrepdlg.h>

#define HAS_BIT(value, bit) (((value)&(bit)) != 0)

enum TT_FindReplaceFlags
{
  // downward search/replace selected (otherwise - upwards)
  TT_FR_DOWN       = 0x001, //wxFR_DOWN       = 1,

  // whole word search/replace selected
  TT_FR_WHOLEWORD  = 0x002, //wxFR_WHOLEWORD  = 2,

  // case sensitive search/replace selected (otherwise - case insensitive)
  TT_FR_MATCHCASE  = 0x004, //wxFR_MATCHCASE  = 4

  TT_FR_WRAP       = 0x010,//

  TT_FR_REGEXP     = 0x020,

  TT_FR_SELECTEDLINES= 0x080//search in selected lines

};

enum TT_FindReplaceDialogStyles
{
  // replace dialog (otherwise find dialog)
  TT_FR_REPLACEDIALOG = 0x001,//wxFR_REPLACEDIALOG = 1,

  // don't allow changing the search direction
  TT_FR_NOUPDOWN      = 0x002,//wxFR_NOUPDOWN      = 2,

  // don't allow case sensitive searching
  TT_FR_NOMATCHCASE   = 0x004,//wxFR_NOMATCHCASE   = 4,

  // don't allow whole word searching
  TT_FR_NOWHOLEWORD   = 0x008,//wxFR_NOWHOLEWORD   = 8

  // don't allow wrapping
  TT_FR_NOWRAP        = 0x010,

  // don't allow regular expressions searching
  TT_FR_NOREGEXP      = 0x020,

  // don't allow changing the scope, search only in current file
  TT_FR_NOSELECTEDLINES = 0x40
};

// ----------------------------------------------------------------------------
// TTFindReplaceDialog: dialog for searching / replacing text
// ----------------------------------------------------------------------------

class WXDLLEXPORT TTFindReplaceDialog : public wxFindReplaceDialog 
{
public:

  enum Scope{
    current_file = 0,
    selected_lines
  };

  enum Direction{
    forward = 0,
    backward
  };

public:
    TTFindReplaceDialog():wxFindReplaceDialog() { Init(); }

    TTFindReplaceDialog(wxWindow *parent,
                               wxFindReplaceData *data,
                               const wxString& title, bool bReplaceDialog,
                               int style = 0): wxFindReplaceDialog()
    {        
      Init();
      (void)Create(parent, data, title, bReplaceDialog, style);
    }

    bool Create(wxWindow *parent,
                wxFindReplaceData *data,
                const wxString& title,
                bool bReplaceDialog,
               int style = 0);

  void SetFocusOnFind( );
  void InitFindField(wxString strValue);
  void SetScope(Scope scope);
  void SetDirection(Direction dir);
  void SetWrap(bool bWrap);
  void ChangeFindStyle(int style);  

  void SetInfoString(const wxString& info);
  void EnableReplacePart(bool bEnable);
  void EnableReplaceButt(bool bEnable);

  void FindNext();
  void FindPrev();

protected:
  void Init();
  wxSizer *CreateItems2( wxWindow *parent, bool call_fit = TRUE, bool set_sizer = TRUE );
  void UpdateControls();


  void SendEvent(const wxEventType& evtType);
  void Send(wxFindDialogEvent& event);

  void OnFind(wxCommandEvent& event);
  void OnReplace(wxCommandEvent& event);
  void OnReplaceFind(wxCommandEvent& event);
  void OnReplaceAll(wxCommandEvent& event);
  void OnCancel(wxCommandEvent& event);

  void OnUpdateFindUI(wxUpdateUIEvent& event);
  void OnUpdateReplaceUI(wxUpdateUIEvent& event);
#ifdef UNUSED_IDE_LIB_CODE
  void OnUpdateReplaceFindUI(wxUpdateUIEvent& event);
#endif // UNUSED_IDE_LIB_CODE

  void OnClose(wxCommandEvent& event);
  void OnCloseWindow(wxCloseEvent& event);

  void OnSize(wxSizeEvent &event);

private:
  
  int GetFindFlags();

protected:
  enum {  
    ID_TEXT_FIND = 10006,
    ID_COMBO_FIND,
    ID_TEXT_REPLACE,
    ID_COMBO_REPLACE,
    ID_RADIOBOX_DIRECTION,
    ID_RADIOBOX_SCOPE,
    ID_CHECKBOX_CASE,
    ID_CHECKBOX_WRAP,
    ID_CHECKBOX_WHOLE,
    ID_CHECKBOX_REGULAR,
    ID_BUTTON_FIND,
    ID_BUTTON_REPLACE_FIND,
    ID_BUTTON_REPLACE,
    ID_BUTTON_REPLACE_ALL,
    ID_TEXT_NOTIFICATION,
    ID_BUTTON_CLOSE,
  };

protected:
  wxComboBox *m_comboFind,
               *m_comboRepl;

  wxCheckBox *m_chkRegExp,
               *m_chkWrapSearch;

  wxRadioBox *m_radioScope;
  wxStaticText *m_sttInfo;

  wxStaticText *m_sttReplace;
  wxButton *m_btbReplaceFind;
  wxButton *m_btbReplace;
  wxButton *m_btbReplaceAll;

  int m_FindStyle;
  bool m_bReplaceDialog;
  

private:
    DECLARE_DYNAMIC_CLASS(TTFindReplaceDialog)

    DECLARE_EVENT_TABLE()
};

BEGIN_DECLARE_EVENT_TYPES()
    DECLARE_EVENT_TYPE(wxEVT_COMMAND_FIND_REPLACE_FIND, 7777)    
END_DECLARE_EVENT_TYPES()

#define EVT_FIND_REPLACE_FIND(id, fn) \
    wx__DECLARE_EVT1(wxEVT_COMMAND_FIND_REPLACE_FIND, id, wxFindDialogEventHandler(fn))


#endif // _TT_FDREPDLG_H_
