#ifndef _UNLOADDLG_H_
#define _UNLOADDLG_H_

// For compilers that support precompilation, includes "wx/wx.h".
#include "wx/wxprec.h"

#ifndef WX_PRECOMP
#include "wx/wx.h"
#endif

#if defined(__GNUG__) && !defined(NO_GCC_PRAGMA)
#pragma interface "unloaddlg.h"
#endif

/*!
 * Includes
 */
/*!
 * Forward declarations
 */
/*!
 * Control identifiers
 */

#define SYMBOL_UNLOADDLG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxDIALOG_MODAL
#define SYMBOL_UNLOADDLG_TITLE _("Warning")
#define SYMBOL_UNLOADDLG_SIZE wxSize(400, 300)
#define SYMBOL_UNLOADDLG_POSITION wxDefaultPosition

/*!
 * Compatibility
 */

#ifndef wxCLOSE_BOX
#define wxCLOSE_BOX 0x1000
#endif

/*!
 * UnloadDlg class declaration
 */

class UnloadDlg: public wxDialog
{    
    DECLARE_DYNAMIC_CLASS( UnloadDlg )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    UnloadDlg();
    UnloadDlg( wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& caption = SYMBOL_UNLOADDLG_TITLE, const wxPoint& pos = SYMBOL_UNLOADDLG_POSITION, const wxSize& size = SYMBOL_UNLOADDLG_SIZE, signed int style = SYMBOL_UNLOADDLG_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& caption = SYMBOL_UNLOADDLG_TITLE, const wxPoint& pos = SYMBOL_UNLOADDLG_POSITION, const wxSize& size = SYMBOL_UNLOADDLG_SIZE, signed int style = SYMBOL_UNLOADDLG_STYLE );

    /// Destructor
    ~UnloadDlg();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    void OnBtnContinue(wxCommandEvent& event);
    void OnBtnExit(wxCommandEvent& event);
};

#endif
    // _UNLOADDLG_H_
