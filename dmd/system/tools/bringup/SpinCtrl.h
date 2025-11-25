
#ifndef INCLUDED_SPINCTRL
#define INCLUDED_SPINCTRL

#include <wx/spinctrl.h>

class CSCSpinCtrl:public wxSpinCtrl
{
  public:

    CSCSpinCtrl(wxWindow * pParent, wxWindowID id = -1,
                const wxString & value = wxEmptyString, const wxPoint & pos =
                wxDefaultPosition, const wxSize & size =
                wxDefaultSize, long style = wxSP_ARROW_KEYS, int min =
                0, int max = 0xffff, int initial = 0, const wxString & name =
                _T("CSCSpinCtrl"))
  :    wxSpinCtrl(pParent, id, value, pos, size, style, min, max, initial,
                   name) {
    }

    void OnChar(wxKeyEvent & event);


  private:
    DECLARE_EVENT_TABLE()

};


#endif //INCLUDED_SPINCTRL
