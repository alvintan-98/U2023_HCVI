#ifndef _VERSIONMISMATCH_H_
#define _VERSIONMISMATCH_H_

// For compilers that support precompilation, includes "wx/wx.h".
#include "wx/wxprec.h"

#ifndef WX_PRECOMP
#include "wx/wx.h"
#endif

#if defined(__GNUG__) && !defined(NO_GCC_PRAGMA)
#pragma interface "versionmismatch.h"
#endif

#define SYMBOL_VERSIONMISMATCH_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX
#define SYMBOL_VERSIONMISMATCH_TITLE _("Version mismatch")
#define SYMBOL_VERSIONMISMATCH_SIZE wxSize(400, 300)
#define SYMBOL_VERSIONMISMATCH_POSITION wxDefaultPosition

#ifndef wxCLOSE_BOX
#define wxCLOSE_BOX 0x1000
#endif

/*!
 * Versionmismatch class declaration
 */

class Versionmismatch: public wxDialog
{    
    DECLARE_DYNAMIC_CLASS( Versionmismatch )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    Versionmismatch();
    Versionmismatch( wxWindow* parent, char* szTesterRev, char* szSoftwareRev, wxWindowID id = wxID_ANY, const wxString& caption = SYMBOL_VERSIONMISMATCH_TITLE, const wxPoint& pos = SYMBOL_VERSIONMISMATCH_POSITION, const wxSize& size = SYMBOL_VERSIONMISMATCH_SIZE, signed int style = SYMBOL_VERSIONMISMATCH_STYLE );

    bool Create( wxWindow* parent, char* szTesterRev, char* szSoftwareRev, wxWindowID id = wxID_ANY, const wxString& caption = SYMBOL_VERSIONMISMATCH_TITLE, const wxPoint& pos = SYMBOL_VERSIONMISMATCH_POSITION, const wxSize& size = SYMBOL_VERSIONMISMATCH_SIZE, signed int style = SYMBOL_VERSIONMISMATCH_STYLE );

    ~Versionmismatch();

    void Init();

    void CreateControls(char* szTesterRev, char* szSoftwareRev);

    void OnBtnRestartTester(wxCommandEvent& event);
    void OnBtnExit(wxCommandEvent& event);
};

#endif
    // _VERSIONMISMATCH_H_
