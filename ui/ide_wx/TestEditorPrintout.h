/////////////////////////////////////////////////////////////////////////////
// Name:        TestEditorPrintout.h
// Purpose:     wxPrintout derived class for the Test Editor
// Author:      Pete Reiter
// Licence:	wxWindows Licence
/////////////////////////////////////////////////////////////////////////////
#ifndef _TESTEDITORPRINTOUT_H_
#define _TESTEDITORPRINTOUT_H_

#include <wx/wx.h>
#include <wx/print.h>
#include <wx/dynarray.h>
#ifndef LTX_CONTROLS_HXX
#include <ltxControls.h>
#include "include/spreadsheet.hxx"
#endif

#ifndef UNISON_FRAMEWORK_H
#endif

#ifndef TESTEDITOR_H
#include "TestEditor.h"
#endif
#include <wx/dc.h>
#include <wx/tokenzr.h>
#include <wx/textfile.h>

#define wxGP_SHOW_NONE		0x0000 //never show row or column labels
#define wxGP_SHOW_CL		0x0001 //show column labels on first page/s
#define wxGP_SHOW_RL		0x0002 //show row labels on first page/s
#define wxGP_SHOW_CL_ALWAYS     0x0004 //show column labels	on all pages
#define wxGP_SHOW_RL_ALWAYS     0x0008 //show row labels on all pages
#define wxGP_DEFAULT		0x0010 //default, shows all labels on all the pages.

class TestWindow;

class TestEditorPrintout:public wxPrintout {
protected:
    TestWindow* m_panel;      // parent test object we are printing
    int m_style;              // bitmask of print options

    int m_minPage;            // first page of printout
    int m_maxPage;            // last page of printout
    int m_selPageFrom;        // first page selected for printing
    int m_selPageTo;          // last page selected for printing
    int m_maxWidth;           // width of drawable area (minus area for margins, header, footer, page number)
    int m_maxHeight;          // height of drawable area (minus area for margins, header, footer, page number)
    wxArrayInt m_rowsPerPage; // array of rows where new pages start
    wxArrayInt m_colsPerPage; // array of columns where new pages start
    float m_screenScale;      // scale factor to match page to screen
    float m_userScale;        // optional user scale factor
    float m_overallScale;     // screenScale * userScale

    //styles

    bool m_showCl;               // flag to show column headers only on the first page
    bool m_showRl;               // flag to show row headers only on the first page
    bool m_showClAlways;         // flag to always show column headers
    bool m_showRlAlways;         // flag to always show row headers
    bool m_printSetupObjects;    // flag to print setup objects
    bool m_printTestBlocks;      // flag to print test blocks
    bool m_printPortDefinitions; // flag to print port definitions

    int m_printSetupStartPage;            // first page of setup objects on printout
    int m_printSetupEndPage;              // last page of setup objects on printout
    int m_printTestBlocksStartPage;       // first page of test blocks on printout
    int m_printTestBlocksEndPage;         // last page of test blocks on printout
    int m_printPortDefinitionsStartPage;  // first page of port definitions on printout
    int m_printPortDefinitionsEndPage;    // last page of port definitions on printout

    wxString m_header;         // header string
    wxString m_footer;         // footer string
    int m_headerHeight;        // pixels allocated to header
    int m_footerHeight;        // pixels allocated to footer
    int m_pageNumberHeight;    // pixels allocated to page number
    wxPoint m_origin;          // upper left corner of the drawable area, taking margins and header into account
    bool m_pageNumber;         // flag to print page numbers or not

    //cols and rows brakes;

    wxArrayInt m_colBrakes;    // columns where the user can suggest a page break
    wxArrayInt m_rowBrakes;    // rows where the user can suggest a page break

public:
	TestEditorPrintout(const wxString& title = wxT("TestEditorPrintout"));
	TestEditorPrintout(TestWindow* gridCtrl,int style=wxGP_DEFAULT,const wxString& title = wxT("TestEditorPrintout"), 
			   wxString header = _T(""), wxString footer = _T(""));

	void SetStyle(int style);
	void AddRowBrake(int row);
	bool IsColBrake(int col);
	bool IsRowBrake(int row);

	virtual bool OnPrintPage(int page);
	virtual bool HasPage(int page);
	virtual void GetPageInfo(int *minPage,int *maxPage,int *selPageFrom,int *selPageTo);
	virtual bool DrawPage(wxDC *dc,int page);

	virtual void SetHeader (wxString header_arg) { m_header = header_arg; };
	virtual const wxString &GetHeader() const { return m_header; };

	virtual void SetFooter (wxString footer_arg) { m_footer = footer_arg; };
	virtual const wxString &GetFooter() const { return m_footer; };
	
	
protected:
	virtual void OnPreparePrinting();
	void CalculatePagination();
	void PrintHeaderFooter(wxDC *dc, int page);
protected:
	static void DrawTextInRectangle(wxDC& dc,wxString& str,wxRect& rect,wxFont& font,int horizAlign=wxALIGN_LEFT,int vertAlign=wxALIGN_TOP,int textOrientation=wxHORIZONTAL );
	static void DrawTextRectangle(wxDC& dc,const wxArrayString& lines,const wxRect& rect,int horizAlign=wxALIGN_LEFT,int vertAlign=wxALIGN_TOP,int textOrientation=wxHORIZONTAL );
	static void GetTextBoxSize(wxDC& dc,const wxArrayString& lines,signed int *width, signed int *height );
	static void StringToLines(const wxString& value, wxArrayString& lines );
	static wxArrayString GetTextLines(wxDC& dc,const wxString& data,wxFont& font,const wxRect& rect);
	bool CalcSheetPagination(wxDC *dc, UnisonSheet *sheet, wxArrayInt &rowsPerPage, wxArrayInt &colsPerPage);

	bool PrintSheetPage(wxDC *dc, wxPoint origin, int page, UnisonSheet *sheet);
 private:
	DECLARE_ABSTRACT_CLASS(TestEditorPrintout)
};


#endif // _TESTEDITORPRINTOUT_H_
