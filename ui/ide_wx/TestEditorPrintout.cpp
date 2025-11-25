/////////////////////////////////////////////////////////////////////////////
// Name:        TestEditorPrintout.cxx
// Purpose:     wxPrintout derived class for the Test Editor
// Author:      Pete Reiter
// Licence:	wxWindows Licence
/////////////////////////////////////////////////////////////////////////////
#include <IdeFrame.h>
#include "TestEditorPrintout.h"

IMPLEMENT_ABSTRACT_CLASS(TestEditorPrintout, wxPrintout)

TestEditorPrintout::TestEditorPrintout(const wxString& title):wxPrintout(title), m_printSetupStartPage(-1), m_printSetupEndPage(-1), 
							      m_printTestBlocksStartPage(-1), m_printTestBlocksEndPage(-1), 
							      m_printPortDefinitionsStartPage(-1), m_printPortDefinitionsEndPage(-1),
							      m_headerHeight(30), m_footerHeight(30), m_pageNumberHeight(30)
{
	m_panel=NULL;
	SetStyle(wxGP_DEFAULT);

	m_minPage=1;
	m_maxPage=1;
	m_selPageFrom=1;
	m_selPageTo=1;
	m_screenScale=1.0;
	m_userScale=1.0;
}

TestEditorPrintout::TestEditorPrintout(TestWindow* panelCtrl,int style,const wxString& title, wxString header_arg, wxString footer_arg):
                                                              wxPrintout(title), m_printSetupStartPage(-1), m_printSetupEndPage(-1), 
							      m_printTestBlocksStartPage(-1), m_printTestBlocksEndPage(-1), 
							      m_printPortDefinitionsStartPage(-1), m_printPortDefinitionsEndPage(-1),
							      m_header(header_arg), m_footer (footer_arg), m_headerHeight(30), m_footerHeight(30),
							      m_pageNumberHeight(30)
{
	m_panel=panelCtrl;
	SetStyle(style);

	m_minPage=1;
	m_maxPage=1;
	m_selPageFrom=1;
	m_selPageTo=1;
	m_screenScale=1.0;
	m_userScale=1.0;
}


void TestEditorPrintout::SetStyle(int style){
	m_style=style;

	m_showCl=false;
	m_showRl=false;
	m_showClAlways=false;
	m_showRlAlways=false;
	m_printSetupObjects=false;
	m_printTestBlocks=false;
	m_printPortDefinitions=false;
	m_pageNumber=false;
	
	if(m_style & wxGP_DEFAULT){
		m_showCl=true;
		m_showRl=true;
		m_showClAlways=true;
		m_showRlAlways=true;
		m_printSetupObjects=true;
		m_printTestBlocks=true;
		m_printPortDefinitions=true;
		m_pageNumber=true;

		return;
	}
	if(m_style & wxGP_SHOW_CL)
		m_showCl=true;
	if(m_style & wxGP_SHOW_RL)
		m_showRl=true;
	if(m_style & wxGP_SHOW_CL_ALWAYS)
		m_showClAlways=true;
	if(m_style & wxGP_SHOW_RL_ALWAYS)
		m_showRlAlways=true;

	
}


bool TestEditorPrintout::OnPrintPage(int page){
    CalculatePagination();	

    return DrawPage(GetDC(),page);
}

bool TestEditorPrintout::HasPage(int page){
	return true;
}

void TestEditorPrintout::GetPageInfo(int *minPage,int *maxPage,int *selPageFrom,int *selPageTo){
    CalculatePagination();
    *minPage=m_minPage;
    *maxPage=m_maxPage;
    *selPageFrom=m_selPageFrom;
    *selPageTo=m_selPageTo;
}

//
// printout a single page
bool TestEditorPrintout::DrawPage(wxDC *dc,int page)
{
    PrintHeaderFooter(dc, page); // header, footer and page number

    if (m_printSetupObjects && page >= m_printSetupStartPage && page <= m_printSetupEndPage)
    {
// 145634 vsargsya 2013_11_07
		PrintSheetPage(dc, m_origin, page - m_printSetupStartPage, m_panel->get_setup_sheet());
    }
    if (m_printTestBlocks && page >= m_printTestBlocksStartPage && page <= m_printTestBlocksEndPage)
    {
	PrintSheetPage(dc, m_origin, page - m_printTestBlocksStartPage, m_panel->get_blocks_grid());
    }
    if (m_printPortDefinitions && page >= m_printPortDefinitionsStartPage && page <= m_printPortDefinitionsEndPage)
    {
	PrintSheetPage(dc, m_origin, page - m_printPortDefinitionsStartPage, m_panel->get_port_grid());
    }
    return true;
}

void TestEditorPrintout::OnPreparePrinting()
{
    CalculatePagination();
    return;
}


//
// set the userscale and margins, then determine how many pages are in our printout
// and what is on each page.
void TestEditorPrintout::CalculatePagination() {
    const wxPageSetupData *pageSetupData = NULL;
    if (m_panel)
    {
	ewView *view = m_panel->GetView();
	if (view)
	{   // get page setup data from the doc manager
	    pageSetupData = view->GetDocumentManager()->GetPageSetupData();
	}
    }
    m_maxPage = 0;

    MapScreenSizeToPageMargins (*pageSetupData);                 // set the userscale and margins
    wxRect pageRect = GetLogicalPageMarginsRect(*pageSetupData); // get the drawable page area
    ;
    m_maxWidth = pageRect.width;
    m_maxHeight = pageRect.height;
    //
    // allocate space for header
    if (!m_header.IsEmpty())                
    {
	m_origin.x = 0;
	m_origin.y = m_headerHeight;
	m_maxHeight -= m_headerHeight;
    }
    //
    // allocate space for footer
    if (!m_footer.IsEmpty())
    {
	m_maxHeight -= m_footerHeight;
    }
    //
    // allocate space for page number
    if (m_pageNumber)
	m_maxHeight -= m_pageNumberHeight;
    //
    // allocate 1 page for setup objects
    if (m_printSetupObjects)
    {
// 145634 vsargsya 2013_11_07
		wxArrayInt rowsPerPage;
		wxArrayInt colsPerPage;
		UnisonSheet *blocks = m_panel->get_setup_sheet();
		CalcSheetPagination(NULL, blocks, rowsPerPage, colsPerPage);
		m_printSetupStartPage = m_maxPage + 1;
		m_printSetupEndPage = m_printSetupStartPage + rowsPerPage.GetCount() * colsPerPage.GetCount() - 1;
		m_maxPage = m_printSetupEndPage;
    }
    //
    // calculate pages needed for the test blocks
    if (m_printTestBlocks)
    {
	wxArrayInt rowsPerPage;
	wxArrayInt colsPerPage;
	UnisonSheet *blocks = m_panel->get_blocks_grid();
	CalcSheetPagination(NULL, blocks, rowsPerPage, colsPerPage);
	m_printTestBlocksStartPage = m_maxPage + 1;
	m_printTestBlocksEndPage = m_printTestBlocksStartPage + rowsPerPage.GetCount() * colsPerPage.GetCount() - 1;
	m_maxPage = m_printTestBlocksEndPage;
    }
    //
    // calculate pages needed for the port definitions
    if (m_printPortDefinitions)
    {
	wxArrayInt rowsPerPage;
	wxArrayInt colsPerPage;

	CalcSheetPagination(NULL, m_panel->get_port_grid(), rowsPerPage, colsPerPage);
	m_printPortDefinitionsStartPage = m_maxPage + 1;
	m_printPortDefinitionsEndPage = m_printPortDefinitionsStartPage + rowsPerPage.GetCount() * colsPerPage.GetCount() - 1;
	m_maxPage = m_printPortDefinitionsEndPage;
    }
}

void TestEditorPrintout::AddRowBrake(int row){
	m_rowBrakes.Add(row);
}

bool TestEditorPrintout::IsColBrake(int col){
	for(int i=0;i<m_colBrakes.Count();i++){
		if(col==m_colBrakes.Item(i))
			return true;
	}
	return false;
}
bool TestEditorPrintout::IsRowBrake(int row){
	for(int i=0;i<m_rowBrakes.Count();i++){
		if(row==m_rowBrakes.Item(i))
			return true;
	}
	return false;
}


void TestEditorPrintout::DrawTextInRectangle(wxDC& dc,wxString& str,wxRect& rect,wxFont& font,int horizAlign,int vertAlign,int textOrientation){
	
	wxCoord w,h;
	dc.DrawRectangle(rect.x,rect.y,rect.width,rect.height);
	
	dc.SetFont(font);
	
	wxArrayString lines;
	
	wxArrayString naturalLines;
	StringToLines(str,naturalLines);
	
	rect.x+=2;
	rect.width-=2;
	for(int i=0;i<naturalLines.Count();i++){
		wxArrayString wrappedLines=GetTextLines(dc,naturalLines.Item(i),font,rect);
		for(int j=0;j<wrappedLines.Count();j++)
			lines.Add(wrappedLines.Item(j));
	}
	
	DrawTextRectangle(dc,lines,rect,horizAlign,vertAlign,textOrientation);
	
}

void TestEditorPrintout::DrawTextRectangle(wxDC& dc,const wxArrayString& lines,const wxRect& rect,int horizAlign,int vertAlign,int textOrientation ){

    signed int textWidth, textHeight;
    signed int lineWidth, lineHeight;
    int nLines;

    dc.SetClippingRegion( rect );

    nLines = lines.GetCount();
    if( nLines > 0 )
    {
        int l;
        float x = 0.0, y = 0.0;

        if( textOrientation == wxHORIZONTAL )
            GetTextBoxSize(dc, lines, &textWidth, &textHeight);
        else
            GetTextBoxSize( dc, lines, &textHeight, &textWidth );

        switch( vertAlign )
        {
        case wxALIGN_BOTTOM:
            if( textOrientation == wxHORIZONTAL )
                y = rect.y + (rect.height - textHeight - 1);
            else
                x = rect.x + rect.width - textWidth;
            break;

        case wxALIGN_CENTRE:
            if( textOrientation == wxHORIZONTAL )
                y = rect.y + ((rect.height - textHeight)/2);
            else
                x = rect.x + ((rect.width - textWidth)/2);
            break;

        case wxALIGN_TOP:
        default:
            if( textOrientation == wxHORIZONTAL )
                y = rect.y + 1;
            else
                x = rect.x + 1;
            break;
        }

        // Align each line of a multi-line label
        for( l = 0; l < nLines; l++ )
        {
            dc.GetTextExtent(lines[l], &lineWidth, &lineHeight);

            switch( horizAlign )
            {
            case wxALIGN_RIGHT:
                if( textOrientation == wxHORIZONTAL )
                    x = rect.x + (rect.width - lineWidth - 1);
                else
                    y = rect.y + lineWidth + 1;
                break;

            case wxALIGN_CENTRE:
                if( textOrientation == wxHORIZONTAL )
                    x = rect.x + ((rect.width - lineWidth)/2);
                else
                    y = rect.y + rect.height - ((rect.height - lineWidth)/2);
                break;

            case wxALIGN_LEFT:
            default:
                if( textOrientation == wxHORIZONTAL )
                    x = rect.x + 1;
                else
                    y = rect.y + rect.height - 1;
                break;
            }

            if( textOrientation == wxHORIZONTAL )
            {
                dc.DrawText( lines[l], (int)x, (int)y );
                y += lineHeight;
            }
            else
            {
                dc.DrawRotatedText( lines[l], (int)x, (int)y, 90.0 );
                x += lineHeight;
            }
        }
    }
    dc.DestroyClippingRegion();
}



void TestEditorPrintout::GetTextBoxSize( wxDC& dc,const wxArrayString& lines,signed int *width, signed int *height )
{
    signed int w = 0;
    signed int h = 0;
    signed int lineW, lineH;

    size_t i;
    for ( i = 0;  i < lines.GetCount();  i++ )
    {
        dc.GetTextExtent( lines[i], &lineW, &lineH );
        w = wxMax( w, lineW );
        h += lineH;
    }

    *width = w;
    *height = h;
}

void TestEditorPrintout::StringToLines( const wxString& value, wxArrayString& lines )
{
    int startPos = 0;
    int pos;
    wxString eol = wxTextFile::GetEOL( wxTextFileType_Unix );
    wxString tVal = wxTextFile::Translate( value, wxTextFileType_Unix );

    while ( startPos < (int)tVal.Length() )
    {
        pos = tVal.Mid(startPos).Find( eol );
        if ( pos < 0 )
        {
            break;
        }
        else if ( pos == 0 )
        {
            lines.Add( wxEmptyString );
        }
        else
        {
            lines.Add( value.Mid(startPos, pos) );
        }
        startPos += pos+1;
    }
    if ( startPos < (int)value.Length() )
    {
        lines.Add( value.Mid( startPos ) );
    }
}

wxArrayString TestEditorPrintout::GetTextLines(wxDC& dc,const wxString& data,wxFont& font,const wxRect& rect){

	wxArrayString lines;
    
	wxCoord x = 0, y = 0, curr_x = 0;
    wxCoord max_x = rect.GetWidth();

    dc.SetFont(font);
    wxStringTokenizer tk(data , _T(" \n\t\r"));
    wxString thisline = wxEmptyString;

    while ( tk.HasMoreTokens() )
    {
        wxString tok = tk.GetNextToken();
        //FIXME: this causes us to print an extra unnecesary
        //       space at the end of the line. But it
        //       is invisible , simplifies the size calculation
        //       and ensures tokens are separated in the display
        tok += _T(" ");

        dc.GetTextExtent(tok, &x, &y);
        if ( curr_x + x > max_x)
        {
            lines.Add( wxString(thisline) );
            thisline = tok;
            curr_x=x;
        }
        else
        {
            thisline+= tok;
            curr_x += x;
        }
    }
    //Add last line
    lines.Add( wxString(thisline) );

    return lines;
}

//
// Figure out how a Unison Sheet breaks up into pages
bool TestEditorPrintout::CalcSheetPagination(wxDC *dc, UnisonSheet *sheet, wxArrayInt &rowsPerPage, wxArrayInt &colsPerPage)
{

    //
    // Set title lines as suggested pagination points
    m_rowBrakes.Clear();
    for (int row = 0; row < sheet->GetNumberRows(); row++)
    {	
	wxString cellString = sheet->GetCellValue(wxSheetCoords(row,0));
	if (cellString == _T("Block Title")) // PAR help - is this really a good way to figure out which rows are title rows?
	    AddRowBrake(row);
    }

    //Calculate pages per columns
    colsPerPage.Clear();
    colsPerPage.Add(0);
    signed int widthCount=0;

    if(m_showRl || m_showRlAlways)
	widthCount=sheet->GetRowLabelWidth();

    for(int i=0;i<sheet->GetNumberCols();i++){
	widthCount+=sheet->GetColWidth(i);
	if(widthCount>=m_maxWidth||(colsPerPage.Last()!=i && IsColBrake(i))){
	    colsPerPage.Add(i);
	    if(m_showRlAlways)
		widthCount=sheet->GetRowLabelWidth() + sheet->GetColWidth(i);
	    else
		widthCount=sheet->GetColWidth(i);
	}
    }

    // Calculate pages per rows
    rowsPerPage.Clear();
    rowsPerPage.Add(0);
    signed int heightCount=0;

    if(m_showCl || m_showClAlways)
	heightCount=sheet->GetColLabelHeight();

    for(int i=0; i < sheet->GetNumberRows(); i++) {
	bool break_page = false;
	heightCount += sheet->GetRowHeight(i);
	//
	// is this row a suggested breaking point for a page?
	if (rowsPerPage.Last() !=i && IsRowBrake(i))
	{
	    int nextHeightCount = heightCount;
	    //
	    // see if the next row break will fit on this page
	    for (int ii = i + 1; ii < sheet -> GetNumberRows(); ii++)
	    {
		if (IsRowBrake(ii)) // made it, it will fit, don't break here
		    break;
		else
		{
		    nextHeightCount += sheet->GetRowHeight(ii);
		    if (nextHeightCount >= m_maxHeight)
		    {
			// won't fit, break page here
			break_page = true;
			break;
		    }
		}
	    }
	}
	if (heightCount >= m_maxHeight) // if this row will not fit on the page, break here
	    break_page = true;

	if (break_page)
	{
	    rowsPerPage.Add(i); // mark current row as the first row of a new page
	    if(m_showClAlways)
		heightCount=sheet->GetColLabelHeight() + sheet->GetRowHeight(i);
	    else
		heightCount=sheet->GetRowHeight(i);
	}
    }
    return true;
}


//
// Print one page of a UnisonSheet
bool TestEditorPrintout::PrintSheetPage(wxDC *dc, wxPoint origin, int page, UnisonSheet *sheet) // page is 0 referenced
{
    wxArrayInt rowsPerPage;
    wxArrayInt colsPerPage;

    CalcSheetPagination(dc, sheet, rowsPerPage, colsPerPage);

    int columnPages=colsPerPage.Count();	
    int rowPages=rowsPerPage.Count();
	
    int colIndex,rowIndex;

    colIndex=page % columnPages;
    rowIndex=page / columnPages;
	
    int toCol;
    if(colIndex==colsPerPage.Count()-1)
	toCol=sheet->GetNumberCols();
    else
	toCol=colsPerPage.Item(colIndex+1);
    int toRow;
    if(rowIndex==rowsPerPage.Count()-1)
	toRow=sheet->GetNumberRows();
    else
	toRow=rowsPerPage.Item(rowIndex+1);

    int countWidth=0;
    int countHeight=0;
    int cellInitialH=origin.y;
    int cellInitialW=origin.x;
	
    //draw column headers if requested //
    if((m_showCl && rowIndex==0)||m_showClAlways){
	if((m_showRl && colIndex==0)||m_showRlAlways){
	    dc->DrawRectangle(countWidth,cellInitialH,sheet->GetRowLabelWidth(),sheet->GetColLabelHeight());
	    countWidth+=sheet->GetRowLabelWidth();
	}
	for(int i=colsPerPage.Item(colIndex);i<toCol;i++){
	    wxFont cellFont = sheet->GetAttrFont(wxSheetCoords(0,i));
	    cellFont.SetWeight (wxFONTWEIGHT_BOLD);
	    wxString cellString = sheet->GetColLabelValue(i);
	    wxRect cellRect(countWidth,cellInitialH,sheet->GetColWidth(i),sheet->GetColLabelHeight());
	    DrawTextInRectangle(*dc,cellString,cellRect,cellFont,wxALIGN_CENTER, wxALIGN_CENTER);
	    countWidth+=sheet->GetColWidth(i);
	}
	cellInitialH += sheet->GetColLabelHeight();
		
    }
    //////////////////////////////////////
	
    //draw row headers if requested //
    countHeight=cellInitialH;
    if((m_showRl && colIndex==0)||m_showRlAlways){
	for(int i=rowsPerPage.Item(rowIndex);i<toRow;i++){
	    wxFont cellFont = sheet->GetAttrFont(wxSheetCoords(i,0));
	    cellFont.SetWeight (wxFONTWEIGHT_BOLD);
	    wxString cellString = sheet->GetRowLabelValue(i);
	    wxRect cellRect(cellInitialW,countHeight,sheet->GetRowLabelWidth(),sheet->GetRowHeight(i));
	    DrawTextInRectangle(*dc,cellString,cellRect,cellFont,wxALIGN_CENTER,wxALIGN_CENTER);
	    countHeight+=sheet->GetRowHeight(i);
	}
	cellInitialW=sheet->GetRowLabelWidth();
    }
    ////////////////////////////////

    // Draw cell content //
	
    countHeight=cellInitialH;
    for(int j=rowsPerPage.Item(rowIndex);j<toRow;j++){
	countWidth=cellInitialW;
	for(int k=colsPerPage.Item(colIndex);k<toCol;k++){
 	    wxBrush bgBrush(sheet->GetAttrBackgroundColour(wxSheetCoords(j,k)));
 	    dc->SetBrush(bgBrush);
	    wxFont cellFont = sheet->GetAttrFont(wxSheetCoords(j,k));
	    cellFont.SetWeight (wxFONTWEIGHT_NORMAL);
	    wxString cellString = sheet->GetCellValue(wxSheetCoords(j,k));
	    wxRect cellRect(countWidth,countHeight,sheet->GetColWidth(k),sheet->GetRowHeight(j));
	    DrawTextInRectangle(*dc,cellString,cellRect,cellFont);
	    countWidth+=sheet->GetColWidth(k);
			
	}
	countHeight+=sheet->GetRowHeight(j);

    }
    return true;
}

void TestEditorPrintout::PrintHeaderFooter(wxDC *dc, int page)
{
    int countHeight = 0;
    int fontSize = 11;
    wxCoord width, height, descent, yLoc;
    //
    // scale the point size.
    IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
    if (frame)
	fontSize = frame->GetSettings()->GetLong("/TextEditor/FontSize");

    wxFont origFont = dc->GetFont(), headerFont(fontSize, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_LIGHT);

    dc->SetFont(headerFont);

    if (!m_header.IsEmpty())
    {
	dc->DrawText (m_header, 0, 0); // margin is already figured into the origin of the device context, so we don't have 
	countHeight += m_headerHeight; //  to worry about it.
    }
    countHeight += m_maxHeight;
    if (!m_footer.IsEmpty())
    {
	dc->GetTextExtent(m_footer, &width, &height, &descent); // get the height of the footer expression
	yLoc = countHeight + m_footerHeight - height - descent; // position footer at the bottom of the height allocated to it.
	dc->DrawText (m_footer, 0, yLoc);                       //  minus the height required to print the footer itself
	countHeight += m_footerHeight;
    }
    if (m_pageNumber)
    {
	wxString pageNumber = wxString::Format ("Page %d", page);
	yLoc = countHeight + m_pageNumberHeight - height - descent; // calculate the y location of the page number
	dc->GetTextExtent(pageNumber, &width, &height);            // find the width of the page number
	dc->DrawText (pageNumber, (m_maxWidth - width) / 2, yLoc); // center the page number
	countHeight += m_pageNumberHeight;
    }
    dc->SetFont (origFont);
}
