////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1998 by LTX,                 //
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
// Pattern Display Widget drawing and measuring routines (see patDispDraw.cxx
// for descriptions of functions and data presented here)
//
#pragma once

#include <limits.h>
#include "patBuf.hxx"
#include "patDisp.hxx"

/// Position types for PDXYToPos
const int CURSOR_POS = 0;
const int CHARACTER_POS = 1;
const int UNCONSTRAINED = 2;
const int UNCONSTRAINED_CURSOR_POS = 2;
const int UNCONSTRAINED_CHARACTER_POS = 3;

// Conversion tables for going between horizontal fields and pattern data fields
extern const int PDToHField[N_PAT_PD_FIELDS+2];  ///< Conversion table pattern data to horizontal
extern const int HToPDField[N_PAT_HORIZ_FIELDS+2]; ///< Conversion table horizontal to pattern data 

/** PDInitStyles, Sets up Colors and fonts for text drawing styles */
void PDInitStyles(PatDispWidget w);

/** PDDrawData(), Draw pattern data while applying several different 
    types of limits  */
void PDDrawData(PatDispWidget w, int rectX=0, int rectY=0,
		int rectWidth=INT_MAX, int rectHeight=INT_MAX, int fromVector=0,
		int toVector=INT_MAX, int inField=PDFV_ALL_FIELDS, int fromChar=0,
		int toChar=INT_MAX);

/** PDDrawTopHeader(), Redisplay the header at the top of the window.  
    If fromChar and toChar are specified, redraws only the signal names
    within the column range.*/
void PDDrawTopHeader(PatDispWidget w, int rectX=0, int rectY=0,
		     int rectWidth=INT_MAX, int rectHeight=INT_MAX,
		     int fromChar=0, int toChar=INT_MAX);

/** PDDrawScrolledData(), Redraw data scrolled vertically by nLines.   
    Uses XCopyArea rather than redrawing whole display if possible */
void PDDrawScrolledData(PatDispWidget w, int oldTopVector, int oldTopLine);

/** PDVectorXToPos(), Translate an X coordinate (column) into a field 
    and character position. If constrainToField is not passed as 
    PDFV_ALL_FIELDS, the position is calculated relative to that field,
    rather than the field which the position is actually within.*/
void PDVectorXToPos(PatDispWidget w, int vector, int column,
		    int posType, int constrainToField, int *pos, int *field=NULL);

/** PDXYToPos(), Translate window coordinates to the nearest (insert cursor
    or character cell) text position, or header column.  In the case of a 
    header, *field returns PDFV_HEADER, vector returns the vector on which 
    the inline header is displayed (or to which the top header refers) and
    *pos returns the header column or -1 if the click is not in a signal
    column.  The function may also return PDFV_NO_FIELD for the field if 
    the position is beyond the end of all data. */
void PDXYToPos(PatDispWidget w, int xPos, int yPos, int posType,
	       int *vector, int *field, int *pos);

/** PDLineToPos(), translate a vector+line+column position into
    a vector+field+character */
int PDLineToPos(PatDispWidget w, int vector, int line, int column, int *field);

/** PDPosToLine(), translate a vector+field+character position
    into a vector+lineNumber+column (column in this case, being 
    pixel-x position) */
int PDPosToLine(PatDispWidget w, int vector, int field, int pos,
		int *column);

/** PDFitLineAtBottom(), Find the top vector and line which place 
    a particular line in the last fully-visible line of the widget */
void PDFitLineAtBottom(PatDispWidget w, int vector, int line,
		       int *topVector, int *topLine);

/** PDHiddenField(), If a horizontal field's width is set to 0, 
    it is considered to be hidden from view.  Hidden fields should
    not be drawn into, and their horizontal dividers should no longer 
    be individually, draggable, though their field boundaries continue
    to track with the visible fields, so that adjacent fields will 
    read them properly. */
int PDHiddenField(PatDispWidget w, int field);


