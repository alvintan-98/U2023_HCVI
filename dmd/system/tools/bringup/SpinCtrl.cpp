#include "SpinCtrl.h"

/* *INDENT-OFF* */ 
BEGIN_EVENT_TABLE(CSCSpinCtrl, wxSpinCtrl)      
    EVT_CHAR(CSCSpinCtrl::OnChar)    
END_EVENT_TABLE()
 /* *INDENT-ON* */

void
CSCSpinCtrl::OnChar(wxKeyEvent & event)
{
    int iCode = event.GetKeyCode();

    // bool b1 = isdigit(iCode);  
    //bool b2 = iscntrl(iCode);
    //bool b3 = iCode>=WXK_START;

    if (!isdigit(iCode) && !iscntrl(iCode) && iCode < WXK_START) {
        return;
    }
    event.Skip();
}
