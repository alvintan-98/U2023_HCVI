// TextEdit.h: interface for the CSCTextEdit class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_TEXTEDIT_H__AB8F5541_A815_4179_BF09_E4FF12C1B2EC__INCLUDED_)
#define AFX_TEXTEDIT_H__AB8F5541_A815_4179_BF09_E4FF12C1B2EC__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef __WXMSW__
#include "TextCtrlB.h"
#else
#include <wx/textctrl.h>
#endif

#include <list>
#include "BuCommon.h"
#include "wx/string.h"

class wxMDIChildFrame;
class CSCScriptFile;

#ifndef __WXMSW__
namespace bu
{
#endif

    class CSCTextEdit:public wxTextCtrl
    {
      public:
        CSCTextEdit(wxMDIChildFrame * frame, const wxPoint & pos,
                    const wxSize & size, long style);
         ~CSCTextEdit();

      private:
        static wxColor m_ScriptClr[3];

      public:
        //event handler
        void OnTextChange(wxCommandEvent & event);
        void OnChar(wxKeyEvent & event);
#ifndef __WXMSW__
        void WriteText(const wxString & text);
        void CSCScrollToCursor();
#endif
      private:
        int m_iUserChar;
      public:

        long ReplaceRdData(CSCBuCommon::ReplaceDataList & lstReplaceData,
                           long lStopLn,
                           CSCBuCommon::EDataRadix iReadDataRadix);

        static long ReplaceRdDataBM(CSCScriptFile *pScriptFile,
                           long lStopLn,
                           CSCBuCommon::EDataRadix iReadDataRadix, bool& bMeetExp);


        void CurrentXY(wxTextCoord *x, wxTextCoord *y) const
        {
            PositionToXY(GetInsertionPoint(), x, y);
        };

        void AppendWizardCmd(wxString strCmd);

        long GetLines()
        {
            return m_lLines;
        };

        long *m_pLinePos;
        long m_lTextLen;


      private:
        long m_lLines;

          DECLARE_EVENT_TABLE()
    };

#ifndef __WXMSW__
}                               //end of namespace
#endif

#endif // !defined(AFX_TEXTEDIT_H__AB8F5541_A815_4179_BF09_E4FF12C1B2EC__INCLUDED_)
