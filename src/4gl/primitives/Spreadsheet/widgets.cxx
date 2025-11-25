////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2001 by LTX,                 //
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
// Written by Mark Edel
//
//    This module follows programming conventions which I would prefer were
//    kept intact (at least as long as I am maintaining it).  Please see
//    spreadsheet.cxx for the details.  -- Mark
//
// This file contains code for the spreadsheet widget's built-in widget-like
// interactors, the toggle button, the drop-down list and the spin box. Part of
// class  _SpreadsheetRec declared in spreadsheetP.hxx.
//
// 2007/07/09 VG tristate toggle button

#include <stdio.h>
#include <string>
#include <vector>
#include <algorithm>

#include <X11/keysym.h>
#include <Xm/XmP.h>
#include <Xm/DrawP.h>
#include <Xm/List.h>
#include <Xm/Frame.h>
#include <Xm/ScrolledW.h>
#include <X11/ShellP.h> //... can this be eliminated?
#include "spreadsheetP.hxx"

using namespace std;


// Size for toggle buttons in cells
const int TOGGLE_BTN_MAX_HEIGHT = 14;
const int TOGGLE_SHADOW_THICKNESS = 2;

// Combo box & spin icons cover rightmost edge of cell up to width:
const int COMBO_ICON_WIDTH = 11;
const int SPIN_ICON_WIDTH = 15;

// Time in milliseconds to recognize as a menu-post click vs. a drag (there
// should be some Xm constant for this, but I can't find it).
const int CLICK_TIME = 300;

// Number of visible items in Type Ahead text box list 
const int TA_TEXT_BOX_LIST_VIS_ITEMS = 4;

static char firstCharOfXmString(XmString xmStr);
static void getRange(int& begin, int& end, string inputStr, vector<string> validValues);
static void updateList(string cellStr, SHStyleData style, Widget list, _SpreadsheetRec *w, Boolean allItems = False);
static bool compareNocase(string first, string second);
inline int max(int a, int b) { return a >= b ? a : b; }
inline int min(int a, int b) { return a <= b ? a : b; }

// Bitmap for toggle button check mark
// #include "check.bm" --   Val inlined all the bitmaps because of ST_MAKE's
//  	    	    	    inability to deal with .bm files.
#define check_width 14
#define check_height 14
// c++0x and higher do not allow narrowing conversion (from int to char) in {}
// cast to char explicitly instead
static char check_bits[] = {
   char(0x00), char(0x00), char(0x00), char(0x00), char(0x00), char(0x00), char(0x00), char(0x04), char(0x00), char(0x07), char(0x80), char(0x03),
   char(0xc8), char(0x01), char(0xf8), char(0x00), char(0x78), char(0x00), char(0x70), char(0x00), char(0x30), char(0x00), char(0x00), char(0x00),
   char(0x00), char(0x00), char(0x00), char(0x00)};

//
// Draw the interior of a toggle button cell
//
void  _SpreadsheetRec::drawToggleButton(int row, int col)
{
    int left, top, right, bottom, topClip, leftClip, rightClip, bottomClip;
    if (!locateCell(row, col, &left, &top, &right, &bottom, &leftClip, &topClip,
	    &rightClip, &bottomClip))
	return;
    
    int cellMargin = m_highlightWidth;// + getMarginWidth();
    int centerX = (left + right) / 2;
    int centerY = (top + bottom) / 2;
    int toggleSize = min(min(TOGGLE_BTN_MAX_HEIGHT,
	    bottom - top - 2*cellMargin), right - left - 2*cellMargin);
    int toggleTop = centerY - toggleSize/2;
    int toggleLeft = centerX - toggleSize/2;
    int toggleBottom = centerY + toggleSize/2;
    int toggleRight = centerX + toggleSize/2;
    int innerLeft = min(toggleLeft + TOGGLE_SHADOW_THICKNESS, centerX);
    int innerRight = max(toggleRight - TOGGLE_SHADOW_THICKNESS, centerX);
    int innerTop = min(toggleTop + TOGGLE_SHADOW_THICKNESS, centerY);
    int innerBottom = max(toggleBottom - TOGGLE_SHADOW_THICKNESS, centerY);
    if (toggleTop >= toggleBottom || toggleLeft > toggleRight)
	return;
    
    // Find out whether the toggle button should be drawn on or off
    char *string = getCellText(row, col, False, False);
    Boolean istristate = ( strcasecmp(string, "tri") == 0 );  // check for this string too 7-9-07 VG
    Boolean isOn = toggleOnString(string);
    delete [] string;
    if (row == m_entryRow && col == m_entryCol && m_entryControlPressed &&
	    m_entryControlArmed)
	isOn = !isOn;

    
    // Draw shadows.  Draw them inverted if depressed (the button, that is,
    // not you or the widget).
    SHStyleData style;
    getStyle(row, col, &style);
    Display *display = XtDisplay(this);
    Window window = XtWindow(this);
    XSetForeground(display, m_gc,
	    isOn ? style.bottomShadowColor : style.topShadowColor);
    XSetForeground(display, m_gc1,
	    isOn ? style.topShadowColor : style.bottomShadowColor);
    _XmDrawShadows(display, window, m_gc, m_gc1, toggleLeft, toggleTop,
	    toggleRight - toggleLeft, toggleBottom - toggleTop,
	    TOGGLE_SHADOW_THICKNESS, 0);
    
    // Draw contents, the tristate exception....7-9-07 VG
    if (istristate) // now to make a good lookin tristate button...
      { 
	XSetForeground(display, m_gc, style.bottomShadowColor );
	XSetForeground(display, m_gc1, style.topShadowColor );
	_XmDrawShadows(display, window, m_gc, m_gc1, toggleLeft, toggleTop,
		       toggleRight - toggleLeft, toggleBottom - toggleTop,
		       TOGGLE_SHADOW_THICKNESS, 0);

	//	XSetForeground(display, m_gc, style.controlColor );
 	XSetForeground(display, m_gc, style.topShadowColor );
	XFillRectangle(display, window, m_gc, innerLeft, innerTop,
			 innerRight - innerLeft, innerBottom - innerTop);
       }
    else // Draw contents, either blank or with a checkmark
      {
	if (isOn) {
	  static Pixmap checkPM = 0;
	  if (checkPM == 0)
	    checkPM = XCreateBitmapFromData(display,
					    DefaultRootWindow(display),
					    check_bits, check_width,
					    check_height);
	  XSetForeground(display, m_gc, style.foreground);
	  XSetBackground(display, m_gc, style.controlColor);
	  int innerWidth = innerRight - innerLeft;
	  int innerHeight = innerBottom - innerTop;
	  XCopyPlane(display, checkPM, window, m_gc, (check_width - innerWidth)/2,
		     (check_height - innerHeight)/2, innerWidth, innerHeight,
		     innerLeft, innerTop, 1);
	} else {
	  XSetForeground(display, m_gc, style.controlColor);
	  XFillRectangle(display, window, m_gc, innerLeft, innerTop,
			 innerRight - innerLeft, innerBottom - innerTop);
	}
      }
    // Draw cell background.  Drawing background includes responsibility for
    // showing selection
    Pixel bgColor = isSelected(row, col, &style) ? m_selectPixel :
	    style.background;
    int minX = max(left + cellMargin, leftClip);
    int minY = max(top + cellMargin, topClip);
    int maxX = min(right - cellMargin, rightClip);
    int maxY = min(bottom - cellMargin, bottomClip);
    clipAroundRect(display, m_gc, minX, minY, maxX, maxY,
	    toggleLeft, toggleTop, toggleRight, toggleBottom);
    XSetForeground(display, m_gc, bgColor);
    XFillRectangle(display, window, m_gc, minX, minY, maxX-minX, maxY-minY);
}

//
// Handle mouse clicks, drags, and button up events, for the spreadsheet's
// built-in toggle button style.
//
Boolean _SpreadsheetRec::toggleButtonMouseEvent(int row, int col, XEvent *event)
{
    // Determine if the x and y coordinates of the event are inside the
    // area of the button itself
    int left, top, right, bottom, tClip, lClip, rClip, bClip;
    locateCell(row, col, &left, &top, &right, &bottom,
	    &lClip, &tClip, &rClip, &bClip);
    XButtonEvent *e = (XButtonEvent *)event;
    int centerX = (left + right) / 2;
    int centerY = (top + bottom) / 2;
    Boolean inButton = e->x >= centerX - TOGGLE_BTN_MAX_HEIGHT/2 &&
	    e->x <= centerX + TOGGLE_BTN_MAX_HEIGHT/2 &&
	    e->y >= centerY - TOGGLE_BTN_MAX_HEIGHT/2 &&
	    e->y <= centerY + TOGGLE_BTN_MAX_HEIGHT/2;

    // If the event is a button press, only take the event if it's inside
    // the button itself, and then mark it as armed, but don't set anything
    if (event->type == ButtonPress) {
	if (!inButton)
	    return False;
	m_entryControlPressed = True;
	m_entryControlArmed = True;
	drawCell(row, col);
	return True;
    }

    // If the event is a button release, clear the activation indicator and
    // either complete the toggle action or abort it by doing nothing.
    if (event->type == ButtonRelease) {
	if (!m_entryControlPressed)
	    return False;
	if (inButton) {
	    char *string = getCellText(row, col, True, True);
	    setCellText(row, col, toggleOnString(string) ? "off" : "on", True,
		    SH_TEXT_ENTRY, 0, "Toggle");
	    updateEntryTextWidget();
	    delete [] string;
	}
	m_entryControlPressed = False;
	m_entryControlArmed = False;
	drawCell(row, col);
	return True;
    }
	
    // If the event is a motion notify, check if the mouse has moved into or
    // out of the button, and update the activation accordingly.
    if (event->type == MotionNotify) {
	if (!m_entryControlPressed)
	    return False;
	if (m_entryControlArmed != inButton) {
	    m_entryControlArmed = inButton;
	    drawCell(row, col);
	}
	return True;
    }
    
    // some other button event type
    return False;
}

//
// Handle mouse clicks, drags, and button up events, for the spreadsheet's
// built-in spin box style.
//
Boolean _SpreadsheetRec::spinBoxMouseEvent(int row, int col, XEvent *event)
{
    // Decide if the button event is inside of the spin button
    int left, top, right, bottom, tClip, lClip, rClip, bClip;
    locateCell(row, col, &left, &top, &right, &bottom,
	    &lClip, &tClip, &rClip, &bClip);
    XButtonEvent *e = (XButtonEvent *)event;
    Boolean inButton = e->y >= top && e->y <= bottom && e->x <= right &&
	    e->x >= right - spinBoxIconWidth(row, col) - m_highlightWidth - 1;
    
    // If the event is a button press, only take the event if it's inside
    // the button itself, and then mark it as armed, but don't spin yet
    if (event->type == ButtonPress) {
	if (!inButton)
	    return False;
	m_entryControlArmed = True;
	m_entryControlPressed = True;
	drawCell(row, col);
	return True;
    }
    
    // If the event is a button release, clear the activation indicator and
    // either spin or abort by doing nothing.
    if (event->type == ButtonRelease) {
	if (!m_entryControlPressed)
	    return False;
	if (inButton)
	    spinSpinBox(row, col);
	m_entryControlPressed = False;
	m_entryControlArmed = False;
	drawCell(row, col);
	return True;
    }
    
    // If the event is a motion notify, check if the mouse has moved into or
    // out of the button, and update the activation accordingly.
    if (event->type == MotionNotify) {
	if (!m_entryControlPressed)
	    return False;
	if (m_entryControlArmed != inButton) {
	    m_entryControlArmed = inButton;
	    drawCell(row, col);
	}
	return True;
    }

    // Some other event type
    return False;
}

void _SpreadsheetRec::toggleButtonKeyEvent(XEvent *event)
{
    if (event->type != KeyPress)
	return;
    KeySym keysym = XLookupKeysym((XKeyEvent *)event, 0);
    if (keysym == ' ')
	toggleToggleButton(m_entryRow, m_entryCol);
}

void _SpreadsheetRec::toggleToggleButton(int row, int col)
{
    char *string = getCellText(row, col, True, True);
    setCellText(row, col, toggleOnString(string) ? "off" : "on", True,
	    SH_TEXT_ENTRY, 0, "Toggle");
    delete [] string;
    updateEntryTextWidget();
    drawCell(row, col);
}

//
// Called when the user presses a key in a focused combo box cell
//
void _SpreadsheetRec::comboBoxKeyEvent(XEvent *event)
{
    if (event->type != KeyPress)
	return;
    
    // Find out what key the user pressed
    KeySym keysym;
    char charString[5];
    int nChars = XLookupString((XKeyEvent *)event, charString,
	    sizeof(charString), &keysym, NULL);

    // If a space pop up/down. 
    if (keysym == ' ') {
	if (m_comboBoxData == NULL)
    	    popUpComboBoxList(m_entryRow, m_entryCol, event);
	else
	    popDownComboBoxList(False);
	return;
    }
    
    // If it's a printable ascii character, pop up the list and traverse
    if (nChars == 1 && charString[0] >= 0x021 && charString[0] <= 0x07e &&
	    m_comboBoxData == NULL) {
	popUpComboBoxList(m_entryRow, m_entryCol, event);
	comboBoxListKeyEvent((XKeyEvent *)event, True);
    }
}

//
// Called when the user presses a key in a focused TypeAhead text box cell
//
void _SpreadsheetRec::taTextBoxKeyEvent(XEvent *event)
{
    // Find out what key the user pressed
    KeySym keysym;
    char charString[5];
    int nChars = XLookupString((XKeyEvent *)event, charString,
	    sizeof(charString), &keysym, NULL);

    if (keysym == ' ') 
	    return;

    if (keysym == XK_Escape)
    {
        popDownTATextBoxList(False);
    }
    
    // If it's a printable ascii character, pop up the list and traverse
    if (nChars == 1 && charString[0] >= 0x021 && charString[0] <= 0x07e &&
	    m_taTextBoxData == NULL) {	
    popUpTATextBoxList(m_entryRow, m_entryCol, event, True);
    }// Else in case of entereing not first symbol when the list is already created
    else if (nChars == 1 && charString[0] >= 0x021 && charString[0] <= 0x07e &&
             m_taTextBoxData != NULL) {
        SHStyleData style;
        getStyle(m_entryRow, m_entryCol, &style);
        string cellStr = getCellText(m_entryRow, m_entryCol, False, False);       
        m_taTextBoxData->hideList = True;

        Boolean allItems = False;
        if(m_entryPos == 1)
            allItems = True;
        updateList(cellStr, style, m_taTextBoxData->list, this, allItems);
        }
}

//
// Process keystrokes in the combo box popup list.  ignoreSel, if true assumes
// the list was just popped up by the key event, and ignores any key match on
// the first item (since the user hasn't had a chance to see that match, yet).
// Returns true if the event was taken and should not be passed on to other
// event handlers.
//
Boolean _SpreadsheetRec::comboBoxListKeyEvent(XKeyEvent *event,
	Boolean ignoreSel)
{
    // Find out what key the user pressed
    KeySym keysym;
    char charString[5];
    int nChars = XLookupString(event, charString, sizeof(charString),
	    &keysym, NULL);
    
    // Pop down list on Escape or space key
    if (keysym == XK_Escape || keysym == ' ') {
    	popDownComboBoxList(False);
	return True;
    }
    
    // Reject non-printable characters
    if (nChars != 1 || charString[0] < 0x021 || charString[0] > 0x07e)
    	return False;
    
    // Get the items in the list widget, and the current selected position
    int nItems, *posList, posCount;
    XmString *items;
    comboBoxData *cbd = m_comboBoxData;
    XtVaGetValues(cbd->list, XmNitems, &items, XmNitemCount, &nItems, NULL);
    if (!XmListGetSelectedPos(cbd->list, &posList, &posCount))
	return True;
    int selectedPos = posList[0] - 1;
    XtFree((char *)posList);

    // Decide where to start searching the list
    int startPos = firstCharOfXmString(items[selectedPos]) == charString[0] &&
	    !ignoreSel ? (selectedPos + 1) % nItems : 0;
    
    // Search circularly from that point, select the next matching initial char
    int i, selectPos = 0;
    for (i = 0; i < nItems; i++) {
	selectPos = (startPos + i) % nItems;
	if (firstCharOfXmString(items[selectPos]) == charString[0])
	    break;
    }
    if (i == nItems)
	return True;

    // Make the selection, and make sure it will be visible
    XmListSelectPos(cbd->list, selectPos + 1, True);
    int topPos, nVisible;
    XtVaGetValues(cbd->list, XmNtopItemPosition, &topPos,
    	    XmNvisibleItemCount, &nVisible, NULL);
    if (selectPos < topPos)
    	XmListSetPos(cbd->list, selectPos + 1);
    else if (selectPos > topPos + nVisible - 2)
    	XmListSetBottomPos(cbd->list, selectPos + 1);
    return True;
}

//
// Called when the user presses a key in a focused spin box cell
//
void _SpreadsheetRec::spinBoxKeyEvent(XEvent *event)
{
    if (event->type == KeyPress) {
	KeySym keysym = XLookupKeysym((XKeyEvent *)event, 0);
	if (keysym == ' ') {
    	    m_entryControlArmed = True;
	    drawCell(m_entryRow, m_entryCol);
	}
    }
    if (event->type == KeyRelease && m_entryControlArmed) {
    	m_entryControlArmed = False;
	spinSpinBox(m_entryRow, m_entryCol);
	drawCell(m_entryRow, m_entryCol);
    }
}

//
// Calculate a pleasing width for the combo box icon.  This calculation has
// to be shared between mouse processing, text positioning, and drawing
//
int _SpreadsheetRec::comboBoxIconWidth(int row, int col)
{
    int height = m_rowBoundaries[row] - m_rowBoundaries[row-1] -
	    2 * m_highlightWidth;
    int width = m_colBoundaries[col] - m_colBoundaries[col-1] -
	    2 * m_highlightWidth;
    return max(0, min(min(height-2, COMBO_ICON_WIDTH), width/2));
}

//
// Calculate a pleasing width for the combo box icon.  This calculation has
// to be shared between mouse processing, text positioning, and drawing
//
int _SpreadsheetRec::spinBoxIconWidth(int row, int col)
{
    int height = m_rowBoundaries[row] - m_rowBoundaries[row-1] -
	    2 * m_highlightWidth;
    int width = m_colBoundaries[col] - m_colBoundaries[col-1] -
	    2 * m_highlightWidth;
    return max(0, min(min(height-2, SPIN_ICON_WIDTH), width/2));
}

//
// Draw button with down arrow for popping up pull-down list
//
void _SpreadsheetRec::drawComboBoxIcon(int row, int col)
{
    // The icon occupies the rightmost COMBO_ICON_WIDTH pixels of the cell,
    // from top to bottom.
    int left, top, right, bottom, topClip, leftClip, rightClip, bottomClip;
    if (!locateCell(row, col, &left, &top, &right, &bottom, &leftClip, &topClip,
	    &rightClip, &bottomClip))
	return;
    right -= m_highlightWidth;
    top += m_highlightWidth;
    bottom -= m_highlightWidth;
    left = right - comboBoxIconWidth(row, col);
    if (left >= right || top >= bottom)
	return;
    int arrowLeft = left + 1;
    int arrowRight = right - 2;
    int arrowWidth = arrowRight - arrowLeft;
    int centerY = (top + bottom) / 2;
    int centerX = (left + right) / 2;
    int arrowTop = centerY - arrowWidth / 2;
    int arrowBottom = centerY + arrowWidth / 2;
    
    // Fill the icon background
    SHStyleData style;
    getStyle(row, col, &style);
    Display *display = XtDisplay(this);
    Window window = XtWindow(this);
    XSetForeground(display, m_gc, style.controlColor);
    XFillRectangle(display, window, m_gc, left + 1, top + 1,
	    right - left - 2, bottom - top - 2);
    
    // Draw the icon shadows
    clip(display, m_gc, leftClip, topClip, rightClip, bottomClip);
    XSetForeground(display, m_gc, style.topShadowColor);
    XSetForeground(display, m_gc1, style.bottomShadowColor);
    _XmDrawShadows(display, window, m_gc, m_gc1, left, top,
	    right - left, bottom - top, 1, 0);
    
    // Draw arrow shadows.  This is an overdraw, but it's certainly not worth
    // double buffering, and clipping diagonals is most certainly error prone
    XDrawLine(display, window, m_gc, arrowLeft, arrowTop, arrowRight, arrowTop);
    XDrawLine(display, window, m_gc, arrowLeft, arrowTop, centerX, arrowBottom);
    XDrawLine(display, window, m_gc1, centerX, arrowBottom,arrowRight,arrowTop);
    
    // Draw cell background.  Drawing background includes responsibility for
    // showing selection (all for one pixel worth of text border)
    Pixel bgColor = isSelected(row, col, &style) ? m_selectPixel :
	    style.background;
    int minY = max(top, topClip);
    int maxY = min(bottom, bottomClip);
    XSetForeground(display, m_gc, bgColor);
    XFillRectangle(display, window, m_gc, left - getMarginWidth(), minY,
	    getMarginWidth(), maxY-minY);
}

//
// Draw button with down arrow for popping up pull-down list.
//
void _SpreadsheetRec::drawSpinBoxIcon(int row, int col)
{
    // The icon occupies the rightmost SPIN_ICON_WIDTH pixels of the cell,
    // from top to bottom.
    int left, top, right, bottom, topClip, leftClip, rightClip, bottomClip;
    if (!locateCell(row, col, &left, &top, &right, &bottom, &leftClip, &topClip,
	    &rightClip, &bottomClip))
	return;
    right -= m_highlightWidth;
    top += m_highlightWidth;
    bottom -= m_highlightWidth;
    int width = spinBoxIconWidth(row, col);
    int height = bottom - top;
    left = right - width;
    if (left >= right || top >= bottom)
	return;
    int centerY = (top + bottom + 1) / 2 - 1;
    int centerX = (left + right) / 2;
    
    // Fill the background
    SHStyleData style;
    getStyle(row, col, &style);
    Display *display = XtDisplay(this);
    Window window = XtWindow(this);
    clip(display, m_gc, leftClip, topClip, rightClip, bottomClip);
    XSetForeground(display, m_gc, style.controlColor);
    XFillRectangle(display, window, m_gc, left + 1, top + 1,
	    right - left - 2, bottom - top - 2);

    // Draw the icon shadows
    XSetForeground(display, m_gc, style.topShadowColor);
    XSetForeground(display, m_gc1, style.bottomShadowColor);
    if (m_entryControlArmed && row == m_entryRow && col == m_entryCol)
	_XmDrawShadows(display, window, m_gc1, m_gc, left, top,
		right - left, bottom - top, 1, 0);
    else
	_XmDrawShadows(display, window, m_gc, m_gc1, left, top,
		right - left, bottom - top, 1, 0);
    
    // Draw the spin arrows.  Radius of 0 breaks drawing, and unfortunately,
    // zoomed in with default zoom font is right at that threshold, so draw a
    // stand-in for 5 and 6 pixel widths
    int radius = (width - 5) / 2;
    int diameter = 2*radius;
    if (radius <= 0) {
	if (width >= 5) {
	    XDrawLine(display, window, m_gc, centerX-1, centerY-1,
		centerX+1, centerY-1);
	    XDrawLine(display, window, m_gc1, centerX-1, centerY+1,
		centerX+1, centerY+1);
	}
	return;
    }
    XDrawArc(display, window, m_gc1, centerX-radius+1,
		centerY-radius+1, diameter-2, diameter-2, 50*64, 100*64);
    XDrawArc(display, window, m_gc, centerX-radius,
		centerY - radius, diameter, diameter, 50*64, 100*64);
    XDrawLine(display, window, m_gc1, centerX-radius, centerY-1, centerX-1,
	    centerY-1);
    XDrawLine(display, window, m_gc, centerX-radius, centerY-radius,
	    centerX-radius, centerY-1);
    centerY += 1;
    XDrawArc(display, window, m_gc, centerX-radius+1,
		centerY-radius+1, diameter-2, diameter-2, 230*64, 100*64);
    XDrawArc(display, window, m_gc1, centerX-radius,
		centerY - radius, diameter, diameter, 230*64, 100*64);
    XDrawLine(display, window, m_gc, centerX+radius, centerY+1, centerX+1,
	    centerY+1);
    XDrawLine(display, window, m_gc1, centerX+radius, centerY+radius,
	    centerX+radius, centerY+1);
    	    
    // Draw cell background.  Drawing background includes responsibility for
    // showing selection (all for one pixel worth of text border)
    Pixel bgColor = isSelected(row, col, &style) ? m_selectPixel :
	    style.background;
    int minY = max(top, topClip);
    int maxY = min(bottom, bottomClip);
    XSetForeground(display, m_gc, bgColor);
    XFillRectangle(display, window, m_gc, left - getMarginWidth(), minY,
	    getMarginWidth(), maxY-minY);
}

//
// Handle mouse clicks, drags, and button up events, for the spreadsheet's
// built-in combo box style.
//
Boolean _SpreadsheetRec::comboBoxMouseEvent(int row, int col, XEvent *event)
{
    // Reject anything but a left button press inside of the combo button.
    XButtonEvent *e = (XButtonEvent *)event;
    if (e->type != ButtonPress || e->button != Button1)
	return False;
    int left, top, right, bottom, tClip, lClip, rClip, bClip;
    locateCell(row, col, &left, &top, &right, &bottom,
	    &lClip, &tClip, &rClip, &bClip);
    if (e->x < right - comboBoxIconWidth(row, col) - m_highlightWidth - 1)
	return False;

    // Post the drop down list
    popUpComboBoxList(row, col, event);
    return True;
}

void _SpreadsheetRec::spinSpinBox(int row, int col)
{
    SHStyleData style;
    getStyle(row, col, &style);
    m_io->GenerateChoices(row-1, col-1, &style);
    int nChoices = style.nChoices;
    char **choiceList = style.choiceList;
    if (nChoices == 0)
	return;
    
    // Look up the displayed string in the list
    char *currentString = getCellText(row, col, False, True);
    int index;
    for (index = 0; index < nChoices; index++)
	if (!strcmp(choiceList[index], currentString))
	    break;
    delete [] currentString;
    
    // Spin to the next choice
    index++;
    if (index >= nChoices)
	index = 0;
    
    // Enter the choice in the cell
    setCellText(row, col, choiceList[index], False, SH_TEXT_ENTRY);
    if (row == m_entryRow && col == m_entryCol)
	m_entryPos = CELL_SELECT;
    drawCell(row, col);
    updateEntryTextWidget();
}

//
// Pull down combo box list.  Creates list widget in a popup shell
//
void _SpreadsheetRec::popUpComboBoxList(int row, int col, XEvent *event)
{
    // Compose the choice list beginning from the cell style
    SHStyleData style;
    getStyle(row, col, &style);
    m_io->GenerateChoices(row-1, col-1, &style);
    int nChoices = style.nChoices;
    char **choiceList = style.choiceList;
    if (nChoices == 0)
	return;

    // Make an XmString list out of it for the list widget
    // 122182 there appears to be a bug in the XmStringCreateSimple 
    //  that it cant create a valid XmString from a "", and in most
    //  cases, no one cares except popup menus, where it hangs it. 
    XmString *choiceListXm = new XmString[nChoices];
    int i;
    for (i = 0; i < nChoices; i++)
      {
	if (choiceList[i] == NULL ) // shouldnt EVER happen... no evidence it has.
	  choiceListXm[i] = XmStringCreateSimple((char *)" "); 
	else if (choiceList[i] && strlen(choiceList[i]) == 0 ) // to fix 122182
	  choiceListXm[i] = XmStringCreateSimple((char *)" "); 
	else // default fill action
	  choiceListXm[i] = XmStringCreateSimple(choiceList[i]);
      }
    
    // Create a data structure for holding all of the information we need
    // for managing the popup
    comboBoxData *cbd = new comboBoxData;
    cbd->row = row;
    cbd->col = col;
    cbd->firstBtnDownSerial = event->xany.serial;
    cbd->listSelectionNeedsStart = event->type == ButtonPress;
    cbd->postTime = event->xbutton.time;
    m_comboBoxData = cbd;
    
    // Tell spreadsheet to maintain focused appearance while drop-down list
    // is popped up
    m_highlightUnfocused = True;
    
    // Create the shell
    Arg args[20];
    int n = 0;
    XtSetArg(args[n], XtNoverrideRedirect, True); n++;
    XtSetArg(args[n], XtNallowShellResize, True); n++;
    XtSetArg(args[n], XtNsaveUnder, True); n++;
    cbd->shell = XtCreatePopupShell("comboBoxShell", 
    	    topLevelShellWidgetClass, (Widget)this, args, n);
    XtInsertEventHandler(cbd->shell, ButtonPressMask | ButtonReleaseMask, True,
	    shellEH, this, XtListHead);

    // Tuning parameters for drop down list appearance.   Lining up the list
    // directly under the cell looks surprisingly unasthetic and makes it hard
    // to see as something distinct from the spreadsheet (even when it's colored
    // differently), because the list is drawn on top of the spreadsheet grid. 
    // I settled on having it hang over the left and right grid lines and giving
    // the list a hefty margin so the text in the list lines up with the text in
    // the cell.  I also give it 2 pixel black and white shadows to make it both
    // stand out and somewhat resemble a Motif menu. (MWE)
    const int LIST_MARGIN = 4;
    const int LIST_SHADOWS = 2;
    const int SCROLL_BAR_SHADOWS = 1;
    
    // Create the list, hardcoding all of the spacing resources so we can
    // (relatively) safely calculate the size given the list contents.  Add
    // all of the sick event handlers to the point where it might have been
    // easier to reimplement the list widget than to make it work here.
    Pixel black = BlackPixelOfScreen(DefaultScreenOfDisplay(XtDisplay(this)));
    Pixel white = WhitePixelOfScreen(DefaultScreenOfDisplay(XtDisplay(this)));
    Widget frame = XtVaCreateManagedWidget("comboBoxFrame", xmFrameWidgetClass,
	    cbd->shell, XmNshadowThickness, LIST_SHADOWS, XmNtopShadowColor,
	    white, XmNbottomShadowColor, black,  NULL);
    XmFontList font = XmFontListCreate(style.font, XmSTRING_DEFAULT_CHARSET);
    n = 0;
    XtSetArg(args[n], XmNfontList, font); n++;
    XtSetArg(args[n], XmNitemCount, nChoices); n++;
    XtSetArg(args[n], XmNitems, choiceListXm); n++;
    XtSetArg(args[n], XmNvisibleItemCount, nChoices); n++;
    XtSetArg(args[n], XmNspacing, 0); n++;
    XtSetArg(args[n], XmNselectionPolicy, XmBROWSE_SELECT); n++;
    XtSetArg(args[n], XmNlistSizePolicy, XmRESIZE_IF_POSSIBLE); n++;
    XtSetArg(args[n], XmNlistSpacing, 0); n++;
    XtSetArg(args[n], XmNhighlightThickness, 0); n++;
    XtSetArg(args[n], XmNlistMarginHeight, LIST_MARGIN); n++;
    XtSetArg(args[n], XmNlistMarginWidth, LIST_MARGIN); n++;
    cbd->list = XmCreateScrolledList(frame, (String)"comboBoxList", args, n);
    XtManageChild(cbd->list);

    // remove binding that initiates motif drag and drop 4-14-04 VG
    // 87634 08-11-2004 MEM updated this code for VG so that M2 AND M1
    // don't do the dnd (previous fix was in 85509)
    static XtTranslations no_dnd = NULL;
    static const char *dtranslations = 
      "<Btn2Down>: \n"
      "~c ~s ~m ~a <Btn1Down>: ListBeginSelect()\n"   // undo CDE integration that adds dnd 
      "c ~s ~m ~a <Btn1Down>: ListBeginToggle()\n";   // to M1 XmList operations, 6/3/04 VG

    no_dnd = XtParseTranslationTable(dtranslations); 
    XtOverrideTranslations( cbd->list, no_dnd );
    XmDropSiteUnregister(cbd->list); //and turn off motif dnd drop site 4-13-04 VG

    for (i = 0; i < nChoices; i++)
	XmStringFree(choiceListXm[i]);
    delete [] choiceListXm;
    XmFontListFree(font);
    XtVaSetValues(cbd->list, XmNbackground, m_background,
	    XmNshadowThickness, 0, NULL);

    // XmListSelectPos(cbd->list, 1, False);

    // change the blind selection of the 1st entry in the list to 
    // instead lookup the cell's current value and attempt to install 
    // that as the selected entry in the list, otherwise don't select
    // anything in the list.  2-13-03 VG
    // XmListSelectPos(cbd->list, 1, False);
    char *celltext = getCellText( row, col, False, False );
    if (celltext)
      {
	XmString cellvalue = XmStringCreateSimple( celltext );
	XmListSelectItem ( cbd->list, cellvalue, False ); 
	XmStringFree( cellvalue );
	delete [] celltext;
      }

    XtAddCallback(cbd->list, XmNdefaultActionCallback, listSelectCB, this);
    XtInsertEventHandler(cbd->list, FocusChangeMask | EnterWindowMask |
	    KeyPressMask, True, listEH, this, XtListHead);
    Widget vScrollBar, hScrollBar;
    XtVaGetValues(XtParent(cbd->list), XmNhorizontalScrollBar, &hScrollBar,
	    XmNverticalScrollBar, &vScrollBar, NULL);
    XtInsertEventHandler(vScrollBar, EnterWindowMask | LeaveWindowMask |
	    ButtonPressMask | ButtonReleaseMask, True, scrollBarEH, this,
	    XtListHead);
    int sbWidth = COMBO_ICON_WIDTH;
    XtVaSetValues(vScrollBar, XmNwidth, sbWidth,
		XmNshadowThickness, SCROLL_BAR_SHADOWS, NULL);
    Display *display = XtDisplay(this);
    XtInsertEventHandler(hScrollBar, EnterWindowMask | LeaveWindowMask |
	    ButtonPressMask | ButtonReleaseMask, True, scrollBarEH, this,
	    XtListHead);
    XtVaSetValues(hScrollBar, XmNheight, sbWidth,
		XmNshadowThickness, SCROLL_BAR_SHADOWS, NULL);

    // Locate the cell in root window coordinates for positioning the popup
    Position rootX, rootY;
    XtTranslateCoords((Widget)this, 0, 0,  &rootX, &rootY);
    int left, top, right, bottom, tClip, lClip, rClip, bClip;
    locateCell(row, col, &left, &top, &right, &bottom,
	    &lClip, &tClip, &rClip, &bClip);
    left += rootX;
    right += rootX;
    top += rootY;
    bottom += rootY;

    // Size and position the popup under the cell.  Unfortunately, this
    // involves calculating exactly how big the list will appear.  All of the
    // appropriate size resources are hardcoded and matched and there are no
    // fudge factors.  This still doesn't gurantee that it will always work
    // with future incarnations of the list widget.
    int maxWidth = 0;
    for (int c = 0; c < nChoices; c++) {
	int len = strlen(choiceList[c]);
	maxWidth = max(maxWidth, XTextWidth(style.font, choiceList[c], len));
    }
    int cellMargin = m_highlightWidth + getMarginWidth();
    int shellWidth = right - left +
	    2 * (LIST_SHADOWS + LIST_MARGIN - cellMargin);
    int displayWidth = DisplayWidth(display, DefaultScreen(display));
    shellWidth = min(shellWidth, displayWidth);
    int shellX = max(0, left - LIST_SHADOWS - LIST_MARGIN + cellMargin);
    Boolean hasHScrollBar = shellWidth < maxWidth + 2*LIST_MARGIN +
	    2*LIST_SHADOWS;
    if (shellX + shellWidth > displayWidth)
	shellX = displayWidth - shellWidth;
    int lineHeight = style.font->ascent + style.font->descent;
    int shellHeight = lineHeight * min(m_comboMaxVis, nChoices) +
	    2*LIST_MARGIN + 2*LIST_SHADOWS + (hasHScrollBar ? sbWidth : 0);
    int shellY = bottom - getMarginWidth();
    int displayHeight = DisplayHeight(display, DefaultScreen(display));
    if (shellY + shellHeight > displayHeight) {
	if (top - shellHeight >= 0)
	    shellY = top - shellHeight;
	else if (top > displayHeight - shellY) {
	    shellY = 0;
	    shellHeight = top;
	} else
	    shellHeight = displayHeight - shellY;
    }
    XtVaSetValues(cbd->shell, XmNx, shellX, XmNy, shellY,
	    XmNwidth, shellWidth, XmNheight, shellHeight, NULL);

    // Pop it up and grab both pointer and the keyboard
    XtRealizeWidget(cbd->shell);
    XtPopupSpringLoaded(cbd->shell);
    XtGrabPointer(cbd->shell, True, ButtonPressMask | ButtonReleaseMask,
	    GrabModeAsync, GrabModeAsync, None, XmGetMenuCursor(display),
	    CurrentTime);
    XtGrabKeyboard(cbd->list, False, GrabModeAsync, GrabModeAsync, CurrentTime);
    
    // The grab is occasionally canceled for a contorted reason having to do
    // with scroll bar mouse tracking (see scrollBarEH).  This is to keep the
    // cursor from reverting during those periods.
    XDefineCursor(display, XtWindow(cbd->shell), XmGetMenuCursor(display));
}

//
// Pull down Type Ahead text box list.  Creates list widget in a popup shell
//
void _SpreadsheetRec::popUpTATextBoxList(int row, int col, XEvent *event, Boolean textEntered)
{
    // Compose the choice list beginning from the cell style

    SHStyleData style;
    getStyle(row, col, &style);

    m_io->GenerateChoices(row-1, col-1, &style);
    int nChoices = style.nChoices;
    char **choiceList = style.choiceList;
    if (nChoices == 0)
        return;

    string cellStr = getCellText(row, col, False, False);

    vector<string> initialList(choiceList, choiceList + nChoices);
    sort(initialList.begin(), initialList.end(), compareNocase);

    int rangeBegin, rangeEnd;
    Boolean selectFirst = False;

    getRange(rangeBegin, rangeEnd, cellStr, initialList);        

    if(!textEntered)
    {
        if(m_taTextBoxData != NULL)
        {
            return;
        }
        else
        {
            if(m_entryPos == CELL_SELECT)
            {
                m_entryBuf.SetAll(cellStr.c_str());
                m_entryPos = cellStr.length();
                selectLine();
            }

            if(rangeBegin == -1)
            {
                rangeBegin = 0;
                rangeEnd = initialList.size();    
            }
            else
            {
                if(!cellStr.empty())
                {
                    selectFirst = True;
                }
            }           
        }
    }
    else
    {
        if(rangeBegin == -1)
        {
            return;
        }
        else
        {
            if(m_taTextBoxData != NULL)
            {
                m_taTextBoxData->hideList = True; 
			    updateList(cellStr, style, m_taTextBoxData->list, this);
                return;
            }
            else
            {
                selectFirst = True;
            }
        }
    }
       
    nChoices = rangeEnd - rangeBegin;
    
    // Make an XmString list out of it for the list widget
    // 122182 there appears to be a bug in the XmStringCreateSimple
    //  that it cant create a valid XmString from a "", and in most
    //  cases, no one cares except popup menus, where it hangs it.
    XmString *choiceListXm = new XmString[nChoices];
    int i, j = rangeBegin;
    for (i = 0; i < nChoices; i++, j++)
    {
        if (initialList[j].c_str() == NULL ) // shouldnt EVER happen... no evidence it has.
            choiceListXm[i] = XmStringCreateSimple((char *)" ");
        else 
            if (initialList[j].c_str() != NULL && initialList[j].length() == 0 ) // to fix 122182
               choiceListXm[i] = XmStringCreateSimple((char *)" ");
            else // default fill action
                choiceListXm[i] = XmStringCreateSimple((char*)initialList[j].c_str());
    }

    // Create a data structure for holding all of the information we need
    // for managing the popup
    taTextBoxData *tbd = new taTextBoxData;
    tbd->row = row;
    tbd->col = col;
    tbd->scrollUsed = False;
    tbd->hideList = False;
    m_taTextBoxData = tbd;

    // Tell spreadsheet to maintain focused appearance while drop-down list
    // is popped up
    m_highlightUnfocused = True;

    // Create the shell
    Arg args[20];
    int n = 0;
    XtSetArg(args[n], XtNoverrideRedirect, True); n++;
    XtSetArg(args[n], XtNallowShellResize, True); n++;
    XtSetArg(args[n], XtNsaveUnder, True); n++;
    tbd->shell = XtCreatePopupShell("taTextBoxShell",
                                    topLevelShellWidgetClass, (Widget)this,
                                    args, n);
    XtInsertEventHandler(tbd->shell,
                         FocusChangeMask | ButtonPressMask | ButtonReleaseMask,
                         True, taShellEH, this, XtListHead);

    const int LIST_MARGIN = 4;
    const int LIST_SHADOWS = 2;

    Pixel black = BlackPixelOfScreen(DefaultScreenOfDisplay(XtDisplay(this)));
    Pixel white = WhitePixelOfScreen(DefaultScreenOfDisplay(XtDisplay(this)));
    Widget frame = XtVaCreateManagedWidget("taTextBoxFrame", 
                                           xmFrameWidgetClass, tbd->shell, 
                                           XmNshadowThickness, LIST_SHADOWS,
                                           XmNtopShadowColor, white, 
                                           XmNbottomShadowColor, black,
                                           NULL);
    XmFontList font = XmFontListCreate(style.font, XmSTRING_DEFAULT_CHARSET);
    n = 0;
    XtSetArg(args[n], XmNfontList, font); n++;
    XtSetArg(args[n], XmNitemCount, nChoices); n++;
    XtSetArg(args[n], XmNitems, choiceListXm); n++;
    XtSetArg(args[n], XmNvisibleItemCount, nChoices < TA_TEXT_BOX_LIST_VIS_ITEMS ? nChoices : TA_TEXT_BOX_LIST_VIS_ITEMS); n++;
    XtSetArg(args[n], XmNspacing, 0); n++;
    XtSetArg(args[n], XmNselectionPolicy, XmSINGLE_SELECT); n++;
    XtSetArg(args[n], XmNlistSpacing, 0); n++;
    XtSetArg(args[n], XmNhighlightThickness, 0); n++;
    XtSetArg(args[n], XmNlistMarginHeight, LIST_MARGIN); n++;
    XtSetArg(args[n], XmNlistMarginWidth, LIST_MARGIN); n++;
    tbd->list = XmCreateScrolledList(frame, (String)"taTextBoxList", args, n);
    XtManageChild(tbd->list);

    if(selectFirst)
    {
        XmListSelectPos(tbd->list, 1, False);
    }

    for (i = 0; i < nChoices; i++)
        XmStringFree(choiceListXm[i]);
    delete[] choiceListXm;
    XmFontListFree(font);
    XtVaSetValues(tbd->list,
                  XmNbackground, m_background,
                  XmNshadowThickness, 0,
                  NULL);

    Display *display = XtDisplay(this);

    XtAddCallback(tbd->list, XmNdefaultActionCallback, taListSelectCB, this);

    Widget vScrollBar;
    XtVaGetValues(XtParent(tbd->list),
                  XmNverticalScrollBar, &vScrollBar,
                  NULL);
    XtInsertEventHandler(vScrollBar, 
                         ButtonPressMask |ButtonReleaseMask, 
                         True, taScrollBarEH, this, XtListHead);

    // Size the popup under the cell.
    int maxWidth = 0;
    for (int c = rangeBegin; c < rangeEnd; c++)
    {
        int len = initialList[c].length();
        maxWidth = max(maxWidth, XTextWidth(style.font, initialList[c].c_str(), len));
    }
    
    positioningTATextBoxList((Widget)this, maxWidth, nChoices, style);

    // Pop it up and grab pointer
    XtRealizeWidget(tbd->shell);
    XtPopup(tbd->shell, XtGrabNone);
    XtGrabPointer(tbd->shell, True, ButtonPressMask | ButtonReleaseMask,
                  GrabModeAsync, GrabModeAsync, None, XmGetMenuCursor(display),
                  CurrentTime);
}

//
// To dynamicly posiotion TypeAhead text box popup list
//
void _SpreadsheetRec::positioningTATextBoxList(Widget w, int maxWidth, int nChoices, SHStyleData style)
{
    const int LIST_MARGIN = 4;
    const int LIST_SHADOWS = 2;

    SpreadsheetWidget sw = SpreadsheetWidget(w);
    if (sw->m_io == NULL)
    return;

    Widget vScrollBar;
    XtVaGetValues(XtParent(sw->m_taTextBoxData->list),
                  XmNverticalScrollBar, &vScrollBar,
                  NULL);
    int scrollWidth = 0;
    XtVaGetValues(vScrollBar,
                  XmNwidth,
                  &scrollWidth,
                  NULL);

    Display *display = XtDisplay(sw);

    // Locate the cell in root window coordinates for positioning the popup
    Position rootX, rootY;
    XtTranslateCoords((Widget)sw, 0, 0,  &rootX, &rootY);
    int left, top, right, bottom, tClip, lClip, rClip, bClip;
    sw->locateCell(sw->m_taTextBoxData->row, sw->m_taTextBoxData->col, &left, &top, &right, &bottom,
               &lClip, &tClip, &rClip, &bClip);
    left += rootX;
    right += rootX;
    top += rootY;
    bottom += rootY;

    int cellMargin = sw->m_highlightWidth + sw->getMarginWidth();
    int shellWidth = right - left + 2 * (LIST_SHADOWS + LIST_MARGIN - cellMargin);
    int displayWidth = DisplayWidth(display, DefaultScreen(display));
    maxWidth += 2 * (LIST_SHADOWS + LIST_MARGIN);
    shellWidth = max(shellWidth, maxWidth);
    if(nChoices > TA_TEXT_BOX_LIST_VIS_ITEMS)
    {
        shellWidth += scrollWidth;
    }

    int shellX = max(0, left - LIST_SHADOWS - LIST_MARGIN + cellMargin);
    if (shellX + shellWidth > displayWidth)
        shellX = displayWidth - shellWidth;

    int lineHeight = style.font->ascent + style.font->descent;
    int shellHeight = lineHeight * min(nChoices, TA_TEXT_BOX_LIST_VIS_ITEMS) +
                      2*LIST_MARGIN + 2*LIST_SHADOWS;
    
    int shellY = bottom - sw->getMarginWidth();
    int displayHeight = DisplayHeight(display, DefaultScreen(display));
    if (shellY + shellHeight > displayHeight)
    {
        if (top - shellHeight >= 0)
            shellY = top - shellHeight;
        else
            if (top > displayHeight - shellY)
            {
                shellY = 0;
                shellHeight = top;
            }
            else
                shellHeight = displayHeight - shellY;
    }
    XtVaSetValues(sw->m_taTextBoxData->shell, XmNx, shellX, XmNy, shellY, 
                  XmNwidth, shellWidth, XmNheight, shellHeight, NULL);
}

//
// defaultAction (user pressed return) callback handler for the list widget
//
void _SpreadsheetRec::listSelectCB(Widget, XtPointer clientData, XtPointer)
{
    ((SpreadsheetWidget)clientData)->popDownComboBoxList(True);
}

//
// defaultAction (user pressed return) callback handler for the TypeAhead text box list widget
//
void _SpreadsheetRec::taListSelectCB(Widget, XtPointer clientData, XtPointer)
{
    ((SpreadsheetWidget)clientData)->popDownTATextBoxList(True);
}

//
// Event handler for combo box pop-up shell widget.  Processes button presses
// and button releases and generally dictates what happens when the user
// clicks or unclicks while the popup list is displayed.
//
void _SpreadsheetRec::shellEH(Widget, XtPointer clientData, XEvent *event,
	Boolean*)
{
    // For some unimaginable reason, this event handler gets the event
    // which triggered the popup, even though the shell did not even exist
    // yet when it was generated.  Ignore this initial button down event
    SpreadsheetWidget sw = (SpreadsheetWidget)clientData;
    comboBoxData *cbd = sw->m_comboBoxData;
    if (cbd->firstBtnDownSerial == event->xany.serial)
	return;
    
    // Determine if the event occured inside or outside of the popup
    Window window = event->xbutton.window;
    Widget vScrollBar, hScrollBar;
    XtVaGetValues(XtParent(cbd->list), XmNhorizontalScrollBar, &hScrollBar,
	    XmNverticalScrollBar, &vScrollBar, NULL);
    Boolean inList = window == XtWindowOfObject(cbd->list);
    Boolean inScrollBar = hScrollBar && window==XtWindowOfObject(hScrollBar) ||
	    vScrollBar && window == XtWindowOfObject(vScrollBar);
    
    // If this is a button release, check if either the release is inside the
    // list, or the event time is close enough to the original button press
    // which popped up the menu to be a simple click.  In either of these
    // cases, leave the list posted, otherwise pop it down.
    if (event->type == ButtonRelease) {
	if (event->xbutton.time <= cbd->postTime + CLICK_TIME)
	    cbd->listSelectionNeedsStart = False;
	else if (inList)
	    sw->popDownComboBoxList(True);
	else if (!inScrollBar)
	    sw->popDownComboBoxList(False);
	return;
    }

    // Button press.  Pop down if outside of list or scroll bars
    if (!inList && !inScrollBar)
	sw->popDownComboBoxList(False);
}

//
// Event handler for TypeAhead text box pop-up shell widget.
//
void _SpreadsheetRec::taShellEH(Widget, XtPointer clientData, XEvent *event,
	Boolean*)
{
    SpreadsheetWidget sw = (SpreadsheetWidget)clientData;
    taTextBoxData *tbd = sw->m_taTextBoxData;

    // Determine if the event occured inside or outside of the popup
    Window window = event->xbutton.window;

    // Button press. Pop down if outside of scroll bar
    if(window != XtWindowOfObject(tbd->shell))
        sw->popDownTATextBoxList(False);     
}

//
// Event handler for combo box pull down list widget.  Contains weird stuff
// to fake out the list widget into working inside of a popup.  See inside for
// descriptions.
//
void _SpreadsheetRec::listEH(Widget widget, XtPointer clientData, XEvent *event,
    	Boolean *continueDispatch)
{
    SpreadsheetWidget sw = (SpreadsheetWidget)clientData;
    if (event->type == FocusOut) {
	// When the scroll bars are clicked, something (Motif's focus
	// mechanism?) takes away the list's keyboard grab.  Take it back.
	XtGrabKeyboard(widget, False, GrabModeAsync,GrabModeAsync, CurrentTime);
    } else if (event->type == EnterNotify) {
	// If the user presses and holds the mouse button to pop up the list,
	// the list widget needs to be fooled into thinking the mouse was
	// pressed inside the list.  This elaborate hack accomplishes that.
	comboBoxData *cbd = sw->m_comboBoxData;
	if (cbd->listSelectionNeedsStart) {
	    XtCallActionProc(cbd->list, "ListBeginSelect", event, NULL, 0);
	    cbd->listSelectionNeedsStart = False;
	}
    } else if (event->type == KeyPress) {
	// Traverse the list based on keys typed, process escape and space
	if (sw->comboBoxListKeyEvent((XKeyEvent *)event))
	    *continueDispatch = False;
    }
}

//
// Event handler for combo box scrollBars.  All this does is make sure the
// scroll bars continue tracking the mouse when the button is pressed and
// dragged outside of the scroll bar.  To do so, however, requires cancelling
// our shell grab.  Cancelling the shell grab is not so simple because Xt adds
// its own pointer grab on top.  There should be some way to modify the shell
// grab and/or the shell event handler to pass on the pointer motion events,
// but I can't figure it out.  The events end up in some black hole with all
// of my single socks.  The trick I use here is borrowed from the Lesstif
// combo box widget, which seems to have a similar problem with the list (not
// the scroll bars, oddly enough).  It cancels and reestablishes the pointer
// grab whenever the mouse moves into or out of the window, so a button press
// within the scroll bar happens in the ungrabbed state.  To add kluge on top
// of kludge, this interferes with the enter/leave hack I used to prime the
// list widget when the user presses and holds the combo box button and drags
// it in to the list, so I've also had to duplcate the XtCallActionProc hack
// from listEH, here as well.
//
// To sum up all of the above.  This routine is a lot of sickness for very
// little gain (it allows the user's mouse to stray from the scroll bars when
// dragging on them).  If the combo box stops working, the first thing to try
// should be turning this off.
//
void _SpreadsheetRec::scrollBarEH(Widget, XtPointer clientData, XEvent *event,
    	Boolean*)
{
    SpreadsheetWidget sw = (SpreadsheetWidget)clientData;
    static Boolean btnDown = False;
    comboBoxData *cbd = sw->m_comboBoxData;
    if (event->type == ButtonPress)
	btnDown = True;
    else if (event->type == ButtonRelease)
	btnDown = False;
    else if (event->type == EnterNotify) {
	if (!btnDown)
	    XtUngrabPointer(cbd->shell, CurrentTime);
    } else if (event->type == LeaveNotify) {
	if (!btnDown)
	    XtGrabPointer(cbd->shell, True, ButtonPressMask | ButtonReleaseMask,
		    GrabModeAsync, GrabModeAsync, None,
		    XmGetMenuCursor(XtDisplay(sw)), CurrentTime);
	// Exiting to the left means entering the list, which now won't get the
	// EnterNotify event which would otherwise trigger this (see listEH):
	if (cbd->listSelectionNeedsStart && event->xbutton.x <= 0) {
	    XtCallActionProc(cbd->list, "ListBeginSelect", event, NULL, 0);
	    cbd->listSelectionNeedsStart = False;
	}
    }
}

//
// Event handler for Type Ahead text box scroll bars
//
void _SpreadsheetRec::taScrollBarEH(Widget, XtPointer clientData, XEvent *event,
    	Boolean*)
{
    SpreadsheetWidget sw = (SpreadsheetWidget)clientData;
    sw->m_taTextBoxData->scrollUsed = True;
}

//
// Pop down the currently posted combo box drop down list, either accepting
// or rejecting the current list selection.  In either case, clean up the
// unsightly mess of widgets, grabs, and allocated memory.
//
void _SpreadsheetRec::popDownComboBoxList(Boolean acceptSelection)
{
    if (m_comboBoxData == NULL)
	return;
    
    // Remove temporary hold on unhighlighting entry
    m_highlightUnfocused = False;
    
    // Enter the list selection if requested
    if (acceptSelection) {
	XmString *items = NULL;
	XtVaGetValues(m_comboBoxData->list, XmNselectedItems, &items, NULL);
	
	// 91350 10-28-2004 MEM
	if (items && items[0])
    	{
           char *string = NULL;
    	   XmStringGetLtoR(items[0], XmFONTLIST_DEFAULT_TAG, &string);
    	   setCellText(m_comboBoxData->row, m_comboBoxData->col, string, False,
    			SH_TEXT_ENTRY);
           if (string) 
           {
               XtFree(string);
               string = NULL;
           }
    	   if (m_comboBoxData->row==m_entryRow && m_comboBoxData->col==m_entryCol)
    	      m_entryPos = CELL_SELECT;
    	   drawCell(m_comboBoxData->row, m_comboBoxData->col);
           updateEntryTextWidget();
        }
    }
    
    // Pop down the list and remove all the grabs
    XtPopdown(m_comboBoxData->shell);
    XtUngrabPointer(m_comboBoxData->shell, CurrentTime);
    XtUngrabKeyboard(m_comboBoxData->list, CurrentTime);
    
    // Destroy all the widgets
    XtDestroyWidget(m_comboBoxData->shell);
    
    // Free the combo-box data structure
    delete m_comboBoxData;
    m_comboBoxData = NULL;
}

//
// Pop down the currently posted TypeAhead text box drop down list, either accepting
// or rejecting the current list selection.  In either case, clean up the
// unsightly mess of widgets, grabs, and allocated memory.
//
void _SpreadsheetRec::popDownTATextBoxList(Boolean acceptSelection)
{
   if (m_taTextBoxData == NULL)
       return;

    // Remove temporary hold on unhighlighting entry
    m_highlightUnfocused = False;

    // Enter the list selection if requested
    if (acceptSelection)
    {
        XmString *items = NULL;
        XtVaGetValues(m_taTextBoxData->list, XmNselectedItems, &items, NULL);

        // 91350 10-28-2004 MEM
        if (items && items[0])
        {
            char *str = NULL;
            XmStringGetLtoR(items[0], XmFONTLIST_DEFAULT_TAG, &str);
            m_taTextBoxData->hideList = True;
            setCellText(m_taTextBoxData->row, m_taTextBoxData->col, str, False,
                        SH_TEXT_ENTRY);
            if (str)
            {
                XtFree(str);
                str = NULL;
            }
            if (m_taTextBoxData->row==m_entryRow && m_taTextBoxData->col==m_entryCol)
                m_entryPos = CELL_SELECT;
            drawCell(m_taTextBoxData->row, m_taTextBoxData->col);
            updateEntryTextWidget();           
        }
    }

    // Pop down the list and remove all the grabs
    XtPopdown(m_taTextBoxData->shell);
    XtUngrabPointer(m_taTextBoxData->shell, CurrentTime);
    XtUngrabKeyboard(m_taTextBoxData->list, CurrentTime);

    // Destroy all the widgets
    XtDestroyWidget(m_taTextBoxData->shell);

    // Free the TypeAhead text box data structure
    delete m_taTextBoxData;
    m_taTextBoxData = NULL;
}

//
// Returns the first character of XmString xmStr
//
static char firstCharOfXmString(XmString xmStr)
{
    char *str;
    XmStringGetLtoR(xmStr, XmSTRING_DEFAULT_CHARSET, &str);
    char retVal = str[0];
    XtFree(str);
    return retVal;
}

//
// Updates Type Ahead list items and manages/unmanages the list if necessary
//
static void updateList(string cellStr, SHStyleData style, Widget list, _SpreadsheetRec *w, Boolean allItems)
{
    int nChoices = style.nChoices;
    char **choiceList = style.choiceList;
    if (nChoices == 0)
        return;

    vector<string> initialList(choiceList, choiceList + nChoices);
    sort(initialList.begin(), initialList.end(), compareNocase);
    int rangeBegin, rangeEnd;

    getRange(rangeBegin, rangeEnd, cellStr, initialList);
    if(rangeBegin == -1 && !allItems)
    {
        XmListDeselectAllItems(list);
        return;
    }
    else
    {
        if(rangeBegin == -1 && allItems)
        {
            cellStr = "";
            rangeBegin = 0;
            rangeEnd = initialList.size();
        }

        int maxWidth = 0;
        char* item;
        int itemsCount = rangeEnd - rangeBegin;
        vector<string>::iterator it;

        XmListDeleteAllItems(list);

        for(it = initialList.begin() + rangeBegin; it < initialList.begin() + rangeEnd; ++it)
        {
            item = (char*)it->c_str();
            XmListAddItem(list, XmStringCreateLocalized(item), 0);

            int len = strlen(item);
            maxWidth = max(maxWidth, XTextWidth(style.font, item, len));
        }
        
        if(!XtIsManaged(XtParent(list)))
            XtManageChild(XtParent(list));

        _SpreadsheetRec::positioningTATextBoxList((Widget)w, maxWidth, itemsCount, style);

        if(!cellStr.empty())
        {
            XmListSelectPos(list, 1, False); 
        }
    }
}

//
// Gets the range of valid items from the list
//
static void getRange(int& begin, int& end, string inputStr, vector<string> validValues)
{
    vector<string> upperValidValues(validValues);
    int vectorSize = upperValidValues.size();

    vector<string>::iterator  startPos, endPos;
    startPos  = upperValidValues.begin();
    endPos    = upperValidValues.end();

    transform(inputStr.begin(), inputStr.end(), inputStr.begin(), ::toupper);

    for(int i = 0; i < vectorSize; ++i)
    {
        transform(upperValidValues[i].begin(), upperValidValues[i].end(), upperValidValues[i].begin(), ::toupper);
    }
    vector<string>::iterator  firstSearch, secondSearch;

    pair<vector<string>::iterator, std::vector<string>::iterator> result;
    result = equal_range(startPos, endPos, inputStr);
    firstSearch = result.first;

    int dist = 1;  // distance between two found elements

    if (firstSearch != endPos)
    {
        // ~ is the last character in ASCII table
        std::string newStr = inputStr + "~~~~~~";
        // strat to search from found position
        result = equal_range(firstSearch, endPos, newStr);
        secondSearch = result.first;
        dist = secondSearch - firstSearch;

        if(dist == 0)
        {
            begin = end = -1;
            return;
        }
        if (dist == 1)
        {
            // exact string is found
            begin = firstSearch - startPos;
            end = firstSearch - startPos + 1;
        }
        else
        {
            // there are many strings contain input chars
            begin = firstSearch - startPos;
            end = secondSearch - startPos;
        }
    } // firstSearch != endPos
    else
    {
        begin = end = -1;
    }
}

//
// Case insensitive comparison
//
static bool compareNocase(string first, string second)
{
    int i = 0;
    while((i < first.length()) && (i < second.length()))
    {
        if(toupper(first[i]) < toupper(second[i]))
            return true;
        else
            if(toupper(first[i]) > toupper(second[i]))
                return false;
        ++i;
    }
    if(first.length() < second.length())
        return true;
    else
        return false;
}
