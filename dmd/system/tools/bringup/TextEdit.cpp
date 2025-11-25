// TextEdit.cpp: implementation of the CSCTextEdit class.
//
//////////////////////////////////////////////////////////////////////

// For compilers that support precompilation, includes "wx/wx.h".
#include "wx/wxprec.h"


#ifdef __BORLANDC__
#pragma hdrstop
#endif

#if !wxUSE_DOC_VIEW_ARCHITECTURE
#error You must set wxUSE_DOC_VIEW_ARCHITECTURE to 1 in setup.h!
#endif

#include "wx/mdi.h"
#include "wx/docview.h"
#include "wx/docmdi.h"

#ifdef BU_WXWIN_2_8
#include "wx/log.h"
#endif

#ifndef __WXMSW__
//CSC//
//#include "wx/gtk/private.h"
#include "Private.h"
//
#include <gdk/gdkkeysyms.h>
#include "wx/fontutil.h"
#endif

#include "Script.h"
#include "TextEdit.h"
#include "wx/string.h"

#include "BringupApp.h"//for batch mode
#include <wx/thread.h>
#include <iostream>

#include <wx/textfile.h>

#ifndef __WXMSW__
namespace bu
{
#endif

    wxColor CSCTextEdit::m_ScriptClr[3] =
        { wxColour(0, 255, 0), wxColour(255, 0, 0), wxColour(0, 0, 0) };

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
/* *INDENT-OFF* */ 
BEGIN_EVENT_TABLE(CSCTextEdit, wxTextCtrl)    
    EVT_TEXT(-1, CSCTextEdit::OnTextChange)
    EVT_CHAR(CSCTextEdit::OnChar)
END_EVENT_TABLE()
 /* *INDENT-ON* */

// Define a constructor for my text subwindow
    CSCTextEdit::CSCTextEdit(wxMDIChildFrame * frame, const wxPoint & pos,
                             const wxSize & size,
                             long style):wxTextCtrl(frame, -1, _T(""), pos,
                                                    size, style),
        m_iUserChar(0), m_pLinePos(NULL)
    {
        //SetDefaultStyle(*wxBLACK);  
        SetFont(wxFont(12, wxTELETYPE, wxNORMAL, wxNORMAL, FALSE, "Courier"));
        //SetFont(wxFont("Courier 12"));
    }

    CSCTextEdit::~CSCTextEdit() {
        if (m_pLinePos) {
            delete[]m_pLinePos;
        }
    }

// Returns the text offset for lLn 
    long CSCTextEdit::ReplaceRdData(CSCBuCommon::
                                    ReplaceDataList & lstReplaceData,
                                    long lStopLn,
                                    CSCBuCommon::EDataRadix iReadDataRadix)
    {      
        long lStopOffset = 0;
        long lTxtOffset = 0;

        lstReplaceData.sort();

        CSCBuCommon::ReplaceDataList::iterator itr;
        for (itr = lstReplaceData.begin(); itr != lstReplaceData.end(); itr++) {
            //CSCBuCommon::ReplaceData& pReplaceData = *itr;
            wxString sRdData(itr->m_eEqualSign ==
                             CSCBuCommon::SHOW_EQUAL ? " = " : " ");
            sRdData +=
                (CSCBuCommon::
                 Uint2Str(itr->m_uiRegData,
                          iReadDataRadix ==
                          CSCBuCommon::DATA_NO_X_HEX ? CSCBuCommon::
                          DATA_NO_X_HEX : (itr->m_iRadix ==
                                           CSCBuCommon::
                                           DATA_AUTO ? iReadDataRadix : itr->
                                           m_iRadix)));

            //long lPosFrom = itr->m_lPosFrom;
            //long lPosTo = itr->m_lPosTo;

            Remove(itr->m_lPosFrom + lTxtOffset, itr->m_lPosTo + lTxtOffset);
            SetInsertionPoint(itr->m_lPosFrom + lTxtOffset);

            lTxtOffset =
                lTxtOffset - (itr->m_lPosTo - itr->m_lPosFrom) +
                sRdData.Len();
            if (itr->m_lPosLine < lStopLn) {
                lStopOffset = lTxtOffset;
            }

            SetDefaultStyle(m_ScriptClr[itr->m_eExpect]);
            WriteText(sRdData);
            SetDefaultStyle(*wxBLACK);

        }

        lstReplaceData.clear();
        return lStopOffset;
    }


// Returns the text offset for lLn 
    long CSCTextEdit::ReplaceRdDataBM(CSCScriptFile *pScriptFile,
                                    long lStopLn,
                                    CSCBuCommon::EDataRadix iReadDataRadix,
                                    bool& bMeetExp)
    {            
      CSCBuCommon::ReplaceDataList  lstReplaceData = pScriptFile->getReplaceDataList();
      
      bMeetExp = true;
      bool bSaveChanges = wxGetApp().SaveChanges();

        long lStopOffset = 0;
        long lTxtOffset = 0;
        long lInsertionPoint = 0;

        lstReplaceData.sort();
/**/
        int iBuffOffset = 0;
        wxArrayString arrsRdData; 
        CSCBuCommon::ReplaceDataList::iterator itr;
        for (itr = lstReplaceData.begin(); itr != lstReplaceData.end(); itr++) {

          wxString sRdData(itr->m_eEqualSign ==
                             CSCBuCommon::SHOW_EQUAL ? " = " : " ");
            sRdData +=
                (CSCBuCommon::
                 Uint2Str(itr->m_uiRegData,
                          iReadDataRadix ==
                          CSCBuCommon::DATA_NO_X_HEX ? CSCBuCommon::
                          DATA_NO_X_HEX : (itr->m_iRadix ==
                                           CSCBuCommon::
                                           DATA_AUTO ? iReadDataRadix : itr->
                                           m_iRadix)));
            arrsRdData.Add(sRdData);
            int iCurrDiff = sRdData.Len() - (itr->m_lPosTo - itr->m_lPosFrom);
            if(iCurrDiff>0)
            iBuffOffset += iCurrDiff;

        }

        pScriptFile->CalcBMBuffSize(iBuffOffset);
/**/

        int i = 0;
        for (itr = lstReplaceData.begin(); itr != lstReplaceData.end(); itr++, i++) {
            
            wxString sRdData = arrsRdData[i]; 
            
            long lPosFrom = itr->m_lPosFrom;
            long lPosTo = itr->m_lPosTo;
                          
            if(bSaveChanges)
            {
              pScriptFile->Remove(lPosFrom + lTxtOffset, lPosTo + lTxtOffset);
              lInsertionPoint = lPosFrom + lTxtOffset;
            }


            lTxtOffset =
                lTxtOffset - (lPosTo - lPosFrom) +
                sRdData.Len();
            if (itr->m_lPosLine < lStopLn) {
                lStopOffset = lTxtOffset;
            }

            
            if(bSaveChanges)
            {
              pScriptFile->WriteText(lInsertionPoint, sRdData);
            }

            if(CSCBuCommon::NOT_MEET_EXPECT == itr->m_eExpect)            
            {  
              bMeetExp = false;
            }

        }
       
        if(bSaveChanges)
        {
          pScriptFile->SaveBMChanges();
        }

        lstReplaceData.clear();
        return lStopOffset;
        
       
    }


#ifndef __WXMSW__
    static void wxGtkTextInsert(GtkWidget * text,
                                GtkTextBuffer * text_buffer,
                                const wxTextAttr & attr, wxCharBuffer buffer)
    {
        PangoFontDescription *font_description = attr.HasFont()
            ? attr.GetFont().GetNativeFontInfo()->description : NULL;

        const GdkColor *colFg =
            attr.HasTextColour()? attr.GetTextColour().GetColor()
            : NULL;

        const GdkColor *colBg = attr.HasBackgroundColour()
            ? attr.GetBackgroundColour().GetColor()
            : NULL;

        GtkTextIter start, end;
        GtkTextMark *mark;

        // iterators are invalidated by any mutation that affects 'indexable' buffer contents,
        // so we save current position in a mark
        // we need a mark of left gravity, so we cannot use
        // mark = gtk_text_buffer_get_insert (text_buffer)

        gtk_text_buffer_get_iter_at_mark(text_buffer, &start,
                                         gtk_text_buffer_get_insert
                                         (text_buffer));
        mark =
            gtk_text_buffer_create_mark(text_buffer, NULL, &start,
                                        TRUE /*left gravity */ );

        gtk_text_buffer_insert_at_cursor(text_buffer, buffer, strlen(buffer));

        gtk_text_buffer_get_iter_at_mark(text_buffer, &end,
                                         gtk_text_buffer_get_insert
                                         (text_buffer));
        gtk_text_buffer_get_iter_at_mark(text_buffer, &start, mark);

        GtkTextTag *tag;

        tag =
            gtk_text_buffer_create_tag(text_buffer, NULL, "font-desc",
                                       font_description, "foreground-gdk",
                                       colFg, "background-gdk", colBg, NULL);
        gtk_text_buffer_apply_tag(text_buffer, tag, &start, &end);
    }
#endif


    void CSCTextEdit::AppendWizardCmd(wxString strCmd)
    {
        long lLastPos = GetLastPosition();

        if (lLastPos) {
            SetSelection(lLastPos - 1, lLastPos);
            if (GetStringSelection() != "\n") {
                strCmd = "\n" + strCmd;
            }
        }
        AppendText(strCmd);
        SetSelection(lLastPos, lLastPos + 1);
    }

    void CSCTextEdit::OnTextChange(wxCommandEvent & event)
    {
        if (m_iUserChar >= WXK_SPACE && m_iUserChar < WXK_DELETE) {
            long lInsPoint = GetInsertionPoint();
            long start = lInsPoint > 0 ? lInsPoint - 1 : 0;

            SetStyle(start, lInsPoint, GetDefaultStyle());
            //event.Skip();
            m_iUserChar = 0;
        }
    }

    void CSCTextEdit::OnChar(wxKeyEvent & event)
    {

        m_iUserChar = event.GetKeyCode();
        event.Skip();
    }
#ifndef __WXMSW__

#ifndef BU_WXWIN_2_8

    void CSCTextEdit::WriteText(const wxString & text)
    {
        wxCHECK_RET(m_text != NULL, wxT("invalid text ctrl"));

        if (text.empty())
            return;

        if (m_windowStyle & wxTE_MULTILINE) {
#ifdef __WXGTK20__

#if wxUSE_UNICODE
            wxCharBuffer buffer(wxConvUTF8.cWX2MB(text));
#else
            wxCharBuffer buffer(wxConvUTF8.cWC2MB(wxConvLocal.cWX2WC(text)));
#endif
            GtkTextBuffer *text_buffer =
                gtk_text_view_get_buffer(GTK_TEXT_VIEW(m_text));

            // TODO: Call whatever is needed to delete the selection.
            wxGtkTextInsert(m_text, text_buffer, m_defaultStyle, buffer);


            // Scroll to cursor.
            //GtkTextIter iter;
            //   gtk_text_buffer_get_iter_at_mark( text_buffer, &iter,  gtk_text_buffer_get_insert( text_buffer ) );
            //  gtk_text_view_scroll_to_iter( GTK_TEXT_VIEW(m_text), &iter, 0.0, FALSE, 0.0, 1.0 );

#else // GTK 1.x
            // After cursor movements, gtk_text_get_point() is wrong by one.
            gtk_text_set_point(GTK_TEXT(m_text), GET_EDITABLE_POS(m_text));

            // always use m_defaultStyle, even if it is empty as otherwise
            // resetting the style and appending some more text wouldn't work: if
            // we don't specify the style explicitly, the old style would be used
            gtk_editable_delete_selection(GTK_EDITABLE(m_text));
            wxGtkTextInsert(m_text, m_defaultStyle, text.c_str(), text.Len());

            // Bring editable's cursor back uptodate.
            SET_EDITABLE_POS(m_text, gtk_text_get_point(GTK_TEXT(m_text)));
#endif // GTK 1.x/2.0
        } else                  // single line
        {
            // First remove the selection if there is one
            gtk_editable_delete_selection(GTK_EDITABLE(m_text));

            // This moves the cursor pos to behind the inserted text.
            gint len = GET_EDITABLE_POS(m_text);

#ifdef __WXGTK20__

#if wxUSE_UNICODE
            wxCharBuffer buffer(wxConvUTF8.cWX2MB(text));
#else
            wxCharBuffer buffer(wxConvUTF8.cWC2MB(wxConvLocal.cWX2WC(text)));
#endif
            gtk_editable_insert_text(GTK_EDITABLE(m_text), buffer,
                                     strlen(buffer), &len);


#else
            gtk_editable_insert_text(GTK_EDITABLE(m_text), text.c_str(),
                                     text.Len(), &len);
#endif

            // Bring entry's cursor uptodate.
            gtk_entry_set_position(GTK_ENTRY(m_text), len);
        }

        SetModified();
    }
#else
void CSCTextEdit::WriteText( const wxString &text )
{
    wxCHECK_RET( m_text != NULL, wxT("invalid text ctrl") );

    if ( text.empty() )
        return;

    // check if we have a specific style for the current position
    wxFontEncoding enc = wxFONTENCODING_SYSTEM;
    wxTextAttr style;
    if ( GetStyle(GetInsertionPoint(), style) && style.HasFont() )
    {
        enc = style.GetFont().GetEncoding();
    }

    if ( enc == wxFONTENCODING_SYSTEM )
        enc = GetTextEncoding();

    const wxCharBuffer buffer(wxGTK_CONV_ENC(text, enc));
    if ( !buffer )
    {
        // we must log an error here as losing the text like this can be a
        // serious problem (e.g. imagine the document edited by user being
        // empty instead of containing the correct text)
        wxLogWarning(_("Failed to insert text in the control."));
        return;
    }

    // we're changing the text programmatically
    DontMarkDirtyOnNextChange();

    if ( IsMultiLine() )
    {
        // First remove the selection if there is one
        // TODO:  Is there an easier GTK specific way to do this?
        long from, to;
        GetSelection(&from, &to);
        if (from != to)
            Remove(from, to);

        // Insert the text
        wxGtkTextInsert( m_text, m_buffer, m_defaultStyle, buffer );

        GtkAdjustment *adj = gtk_scrolled_window_get_vadjustment( GTK_SCROLLED_WINDOW(m_widget) );
        // Scroll to cursor, but only if scrollbar thumb is at the very bottom
        // won't work when frozen, text view is not using m_buffer then
        if (!IsFrozen() && wxIsSameDouble(adj->value, adj->upper - adj->page_size))
        {
            gtk_text_view_scroll_to_mark( GTK_TEXT_VIEW(m_text),
                    gtk_text_buffer_get_insert( m_buffer ), 0.0, FALSE, 0.0, 1.0 );
        }
    }
    else // single line
    {
        // First remove the selection if there is one
        gtk_editable_delete_selection( GTK_EDITABLE(m_text) );

        // This moves the cursor pos to behind the inserted text.
        gint len = gtk_editable_get_position(GTK_EDITABLE(m_text));

        gtk_editable_insert_text( GTK_EDITABLE(m_text), buffer, strlen(buffer), &len );

        // Bring entry's cursor uptodate.
        gtk_editable_set_position( GTK_EDITABLE(m_text), len );
    }
    SetModified(true);
}
#endif


    void CSCTextEdit::CSCScrollToCursor()
    {

        wxCHECK_RET(m_text != NULL, wxT("invalid text ctrl"));

        if (m_windowStyle & wxTE_MULTILINE) {

            GtkTextBuffer *text_buffer =
                gtk_text_view_get_buffer(GTK_TEXT_VIEW(m_text));

            // Scroll to cursor.
            GtkTextIter iter;

            gtk_text_buffer_get_iter_at_mark(text_buffer, &iter,
                                             gtk_text_buffer_get_insert
                                             (text_buffer));
            gtk_text_view_scroll_to_iter(GTK_TEXT_VIEW(m_text), &iter, 0.0,
                                         FALSE, 0.0, 1.0);
        }
    }

#endif

#ifndef __WXMSW__
}                               //end of namespace
#endif
