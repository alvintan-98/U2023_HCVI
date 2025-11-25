////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2002 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Author:      Mylene Marquez (MEM)
// Module:      colorselect.cxx
// Created:     7 26, 2002
//
//    This module follows programming conventions which I would prefer were
//    kept intact (at least as long as I am maintaining it).
//
//    1) Variable names
//       * Global variables, including (static) module globals, begin with
//     a capital letter
//   * Member variables begin with m_
//   * Local variables begin with a lowercase letter
//   * Constants are all-caps
//
//    2) Function names
//   * Global functions and public member functions begin with a capital
//     letter
//   * module-local functions and private and protected member functions
//         begin with a lowercase letter
//
//    3) Comments
//       * Normal (//-style) comments apply to contiguous (no empty lines)
//     code or complete code block below them
//   * Floating comments (no-contiguous code) apply generally to more
//     than the first commented code section below them
//   * Extended comments (blank // comment lines before and after) apply
//     to entire routine or line groups until next extended comment
//
// This file contains the code necessary to support envision color preferences.
// It is separated into 4 pieces: 1) general support code 2) ColorPalette class
// code 3) ColorSelectionForm code 4) ColorEditor code
///////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ***********************************************
// X Includes

#include <Xm/DialogS.h>
#include <Xm/SelectioB.h>
#include <Xm/List.h>
#include <Xm/Text.h>
#include <Xm/Label.h>
#include <Xm/TextF.h>
#include <Xm/Form.h>
#include <Xm/PushB.h>
#include <Xm/ScrolledW.h>
#include <Xm/SSpinB.h>

// C Includes
// Envision Includes

// IMPORT -- LOCAL LIBRARIES **************************************************
#ifndef  COLOR_SELECT
#include <colorselect.hxx>
#endif

// CONSTANT DECLARATION *******************************************************

inline int LOW_BYTE(int a) {return 0x00ff & a;};

// MODULE DATA STRUCTURES DECLARATIONS ****************************************

// GLOBAL DECLARATIONS ********************************************************
// ColorEditor
Widget   colorShell      = NULL;
Widget   colorEditorForm = NULL;
Widget   colorBox   = NULL;
Widget   blueLabel  = NULL;
Widget   greenLabel = NULL;
Widget   redLabel   = NULL;
Widget   sampleLabel1    = NULL;
Widget   standardLabel1  = NULL;
Widget   blueSpinBox  = NULL;
Widget   greenSpinBox = NULL;
Widget   redSpinBox   = NULL;
Widget   colorEditorSampleArea = NULL;
Widget   spreadsheetCEditor    = NULL;

// ColorSelectionForm
Widget   customLabel    = NULL;
Widget   standardLabel  = NULL;
Widget   colorSampleArea    = NULL;
Widget   screenElementList  = NULL;
Widget   sampleColorLabel   = NULL;
Widget   screenColorLabel   = NULL;
Widget   customizeButton    = NULL;
Widget   spreadsheetCustColor = NULL;
Widget   spreadsheetStndColor = NULL;
Widget   screenElementsSWindow  = NULL;
Widget   colorSelectionForm     = NULL;

ColorPalette * stdColors = NULL;
ColorPalette * custColors = NULL;
ColorPalette * custColorEditor = NULL;

XrdbInterface *xRdbColorSection = NULL;
XrdbInterface *tempXrdb = NULL;

Pixel   defaultPixel;
Pixel   black;
Pixel   white;

// PROTOTYPES *****************************************************************
extern XtPointer BX_CONVERT(Widget, const char *, const char *, int, Boolean *);


/*************************************************************************************
*************************************************************************************/

/*
 * FUNCTION:    CalcForeground
 * PURPOSE:     Convenience funtion to guess at an appropriate foreground
 *              color given the pixel of the target color.
 */
Pixel CalcForeground(Widget window, Pixel pix)
{
    XColor colorDef;
    int max = 0x00AA;

    if (colorSelectionForm == NULL) {
        black = BlackPixelOfScreen(DefaultScreenOfDisplay(XtDisplay(window)));
        white= WhitePixelOfScreen(DefaultScreenOfDisplay(XtDisplay(window)));
    }
    Pixel foreground = white;

    memset(&colorDef, 0, sizeof(XColor));
    colorDef.pixel = pix;
    colorDef.flags = DoRed|DoGreen|DoBlue;

    XQueryColor( XtDisplay(window),
              DefaultColormapOfScreen(XtScreen(window)),
              &colorDef);

    // determine the intensity
    if  ((( colorDef.red * 0.3 ) + ( colorDef.green * .6 ) + ( colorDef.blue * .11 )) >  32000 ) {
        foreground = black;
    }
    return foreground;
}


/*************************************************************************************
**************************************************************************************
**************************************************************************************
**************************************************************************************

             C O L O R P A L E T T E ------------ S t a r t s   H e r e !

**************************************************************************************
**************************************************************************************
**************************************************************************************
*************************************************************************************/

/*
 * FUNCTION:    ColorPalette
 * PURPOSE:     Constructor
 */
ColorPalette::ColorPalette( Widget sheet, XrdbInterface* xrdbInterface,
                            const char * filter, int rows, int cols,
                            XtCallbackProc notifyCallback ) :
SpreadsheetInterface(),
m_NotifyCallback(notifyCallback),
m_MaxRow(rows),
m_MaxCol(cols)
{
    int irow = 0, icol = 0, minColumnWidth = 0, minRowHeight = 0;
    int numerator = 0;
    Dimension width = 17, height = 17;
    int highlightWidth = 0, marginWidth = 0, separatorWidth = 0;

    // create a multidemensional array to hold various cell properties
    // currently, only bit 1 is used to indicate if a cell is the default
    // of the requested resource.
    m_Flag = new unsigned int*[m_MaxRow*sizeof(*m_Flag)];
    for( irow = 0; irow < m_MaxRow; irow++ ) {

        m_Flag [irow] = new unsigned int[m_MaxCol*sizeof(**m_Flag)];
    }
    clearFlags();

    // save a pointer to the xrdbinterface. Remember: this is not ours to
    // destroy.
    m_Xrdb  =  xrdbInterface;

    // copy the filter to use. This will be used to locate our specific
    // resources.
    m_Filter = SHStrDup(filter);

    SetDimensions( m_MaxRow, m_MaxCol );
    SetColHeading( SH_NO_HEADING );
    SetRowHeading( SH_NO_HEADING );

    // associate the spreadsheet interface (this object) with the sheet
    // widget
    XtVaSetValues ( sheet, spreadsheetNinterface, this,
                    spreadsheetNhighlightWidth, 3,
                    NULL );

    XtVaGetValues( sheet, XmNwidth, &width, XmNheight, &height,
                   spreadsheetNhighlightWidth, &highlightWidth,
                   spreadsheetNmarginWidth, &marginWidth,
                   spreadsheetNseparatorWidth, &separatorWidth, NULL );

    // calculations are determined as follows:
    // For each column, there are 2 highlightWidths, 2 marginWidths, 1 separatorWidth
    // Additionally, there is 1 hightlightWidth, 1 marginWidth, and 1 separtorWidth
    // for the outer edges of the widget. These combine to reduce the space for the
    // columns. The numerator represents the total space remaining that can be
    // devided for the columns.
    numerator =  width
                  - ((m_MaxCol - 2) *
                       ((2*highlightWidth) + (2*marginWidth) + separatorWidth))
                  - 2 * ( highlightWidth + marginWidth + separatorWidth);

    minColumnWidth = numerator / m_MaxCol;

    // For each row, there are 2 highlightWidths, 2 marginWidths, 1 separatorWidth
    // Additionally, there is 1 hightlightWidth, 1 marginWidth, and 1 separtorWidth
    // for the outer edges of the widget. These combine to reduce the space for the
    // rows. The numerator represents the total space remaining that can be
    // devided for the rows.
    numerator = height - highlightWidth - marginWidth + (2 * (m_MaxRow - 2))
                        - (m_MaxRow *
                            ((2*highlightWidth) + (2*marginWidth) + separatorWidth)) ;

    minRowHeight = numerator / m_MaxRow;

    SetColMinWidth(minColumnWidth, True, 0, m_MaxCol, True, True);
    SetRowHeight( minRowHeight, True, 0, m_MaxRow, True, True);
    DisableResizeDragging( True, True );

}

/*
 * FUNCTION:    ~ColorPalette
 * PURPOSE:     Destructor
 */
ColorPalette::~ColorPalette()
{
    int irow = 0;
    if (m_Flag != NULL) {
        for ( irow = 0; irow < m_MaxRow; irow++ ) {
            if (m_Flag [irow] != NULL) delete [] m_Flag[irow];
        }
        delete [] m_Flag;
    }
    if (m_Filter != NULL) {
        delete [] m_Filter;
    }
}

/*
 * FUNCTION:    SelectionChange
 * PURPOSE:     This comes from the spreadsheet widget when the selection has
 *              changed. When this occurs, we unselect. Otherwise the color of
 *              the selection interfers with our display.
 *
 * NOTE:        We don't set the cells to read only or no select otherwise, we'd
 *              not be able to select the values!
 */
void ColorPalette::SelectionChange()
{
   // Unselect();
}

/*
 * FUNCTION:    get_flat_index
 * PURPOSE:     Convenience function to calculate the resource string index.
 */
int ColorPalette::get_flat_index(int row, int col)
{
    return  row*m_MaxCol + col;
}

/*
 * FUNCTION:    break_flat_index
 * PURPOSE:     Convenience function to decode the row and column values from
 *              the resource string index value.
 */
void ColorPalette::break_flat_index(int flat_index, int& row, int& col)
{
     if (flat_index > m_MaxCol * m_MaxRow) {
         row = -1;
         col = -1;
     }
     else {
         row = flat_index / m_MaxCol; // how many complete rows will fit into
                                      // the index?
         col = flat_index % m_MaxCol; // what remains?
     }
}

/*
 * FUNCTION:    GetIndex
 * PURPOSE:     Convenience function to find the internal list index value
 *              given some arbitrary row and column. We actually calculate
 *              the resource string index and use that to find the internal
 *              list index.
 */
int ColorPalette::GetIndex(int row, int col)
{
    if ( row > m_MaxRow || col > m_MaxCol || row < 0 || col < 0 )
      return -1;
    char keyString[MAX_XRDB_LENGTH];
    memset(keyString, 0, MAX_XRDB_LENGTH);
    sprintf(keyString, "%s.colorname.%d", m_Filter,get_flat_index(row,col));
    return m_Xrdb->FindResourceEntry(keyString);
}

/*
 * FUNCTION:    GetColor
 * PURPOSE:     Convenience function to find the color string given some
 *              arbitrary row and col
 */
const char * ColorPalette::GetColor ( int row, int col )
{
  const char *tmp = "#FFFFFF";
  int index = GetIndex(row, col);
  if (index >= 0) {
      tmp = m_Xrdb->GetValueString(index);
      if (tmp == NULL) {
          tmp = "#FFFFFF";
      }
  }
  return tmp;
}

/*
 * FUNCTION:    GetPixel
 * PURPOSE:     Convenience function to find the pixel given some
 *              arbitrary row and col
 */
Pixel ColorPalette::GetPixel ( int row, int col )
{
  return GetPixel(GetIndex(row, col));
}


/*
 * FUNCTION:    GetPixel
 * PURPOSE:     Convenience function to find the pixel given some
 *              arbitrary row and col
 */
Pixel ColorPalette::GetPixel ( int index )
{
  Pixel tmp_pix = defaultPixel;

  if (m_Xrdb->GetResourceType(index) == xrdb_RTYPE_PIXEL) {
      XrdbValueBlob* tmp_Blob = m_Xrdb->GetValue(index);
      if (tmp_Blob != NULL) {
          Pixel *pix = (Pixel*)tmp_Blob->GetValue();
          if (pix != NULL) {
              tmp_pix = *pix;
          }
      }
  }
  return tmp_pix;
}
/*
 * FUNCTION:    SetColor
 * PURPOSE:     Convenience function to set the color string given some
 *              arbitrary row and col
 *
 *              The ColorPalette deals with the native datatypes
 */
void ColorPalette::SetColor ( int row, int col, Pixel pixel, const char *color )
{
  int index = GetIndex(row, col);
  if (index >= 0) {
      XrdbValuePixel* resolvedValue = new XrdbValuePixel(pixel);
      m_Xrdb->SetValueString(index, xrdb_RTYPE_PIXEL, color, resolvedValue);
    }
}

/*
 * FUNCTION:    GetColorInt
 * PURPOSE:     Convenience function to set the color integer given some
 *              arbitrary row and col
 */
int ColorPalette::GetColorInt ( int row, int col )
{
    char buf[80];
    int color = -1;

    if ( row > m_MaxRow || col > m_MaxCol || row < 0 || col < 0 )
        return -1;

    sprintf((char*)&buf[0], "%s",GetColor(row, col));
    sscanf(buf, "%*[#]%x", (unsigned int*)&color);   //SPR 161389
    return color;
}

/*
 * FUNCTION:    FetchCellStyle
 * PURPOSE:     Called from the spreadsheet, we feed our background
 *              color to it.
 */
void ColorPalette::FetchCellStyle( int row, int col, SHStyleData *style)
{
    style->baseStyle = SH_STY_PLAIN;
    if ( row > m_MaxRow || col > m_MaxCol || row < 0 || col < 0 )
      return;
    //style->changeBackground();
    Pixel pix = GetPixel(row, col);
    style->changeBackground(pix);
    style->changeForeground(CalcForeground(XtParent(colorSelectionForm), pix));
    style->setFlags(SH_NO_TEXT_EDIT|SH_NO_SELECT);
    style->changeTextJustify(SH_CENTER_JUSTIFY);
    style->changeTextVertAlign(SH_CENTER_ALIGN);
 //   style->changeTextLocation(  0,  //left
 //                               15, //top
 //                               10, //right
 //                               0); //bottom

}

/*
 * FUNCTION:    clearFlags
 * PURPOSE:     Clear all the flags
 */
void ColorPalette::clearFlags()
{
    int redraw = 0;

    for ( int ii = 0; ii < m_MaxRow; ii++ ) {

        for (int jj = 0; jj < m_MaxCol; jj++) {

            redraw = m_Flag[ii][jj];
            m_Flag[ii][jj] = 0;
            if (redraw) RedrawCell(ii,jj);
        }
    }
}

/*
 * FUNCTION:    FetchCellText
 * PURPOSE:     Called from the spreadsheet, we feed it the letter 'D'
 *              in case this is the items default color.
 */
char * ColorPalette::FetchCellText(int row, int col, Boolean , Boolean )
{
    // if this is the default setting for whoever is selected, then
    // return "D" otherwise, nothing
    if (m_Flag[row][col]) {

        return SHStrDup("*");
    }
    return SHStrDup(" ");
}

/*
 * FUNCTION:    EntryCellChange
 * PURPOSE:     Called from the spreadsheet, we call the palette's notify
 *              callback. First we send it its own copy of the color.
 *
 * NOTE:        The notify callback is responsible for releasing the
 *              memory for the pixel
 */
void ColorPalette::EntryCellChange(int row, int col )
{
    if (m_NotifyCallback != NULL) {

        Pixel *pixel =  new Pixel;
        *pixel = GetPixel(row,col);

        m_NotifyCallback((Widget)this, (XtPointer)pixel, NULL);
    }
}

/*
 * FUNCTION:    SetEntryCell
 * PURPOSE:     If the change is handled by this palette, then we update
 *              everything including what is the current entry cell and
 *              the sample color area.
 *
 * NOTE:        The notify callback is responsible for releasing the
 *              memory for the pixel
 */
void ColorPalette::SetEntryCell(const char * value)
{
// value handled in this palette
   if (strncmp(value, m_Filter, strlen(m_Filter)) == 0) {
       char * format = new char [strlen(value) + 32];
       int flat_index = 0;
       int row = 0, col= 0;

       sprintf(format, "%%*[%s.colorname.]%%d", m_Filter);
       sscanf(value, format, &flat_index);

       break_flat_index(flat_index, row, col);
       ChangeEntryCell(row, col);

       XmProcessTraversal(GetWidget(),XmTRAVERSE_CURRENT);
       RedrawAll();
       delete [] format;
   }
}

/*
 * FUNCTION:    SetDefaultFlag
 * PURPOSE:     Display string selection was changed, so set the default flag
 *              if found in this color palette. Otherwise, all the of this
 *              palette's flags are left cleared.
 */
void ColorPalette::SetDefaultFlag(const char * value)
{
   clearFlags();
     // value handled in this palette
   if (strncmp(value, m_Filter, strlen(m_Filter)) == 0) {
       char * format = new char [strlen(value) + 32];
       int flat_index = 0;
       int row = 0, col= 0;

       sprintf(format, "%%*[%s.colorname.]%%d", m_Filter);
       sscanf(value, format, &flat_index);

       break_flat_index(flat_index, row, col);
       m_Flag[row][col] = 1;
       RedrawCell(row,col);
       delete [] format;
   }
}

/*************************************************************************************
**************************************************************************************
**************************************************************************************
**************************************************************************************

            C O L O R E D I T O R ------------ S t a r t s   H e r e !

**************************************************************************************
**************************************************************************************
**************************************************************************************
*************************************************************************************/
/*************************************************************************************
**************************************************************************************
**************************************************************************************
**************************************************************************************

            C O L O R S E L E C T O R ------------ S t a r t s   H e r e !

**************************************************************************************
**************************************************************************************
**************************************************************************************
*************************************************************************************/

