/*************************************************************
** This is a part of the Objective Edit C++ class library.  **
** Copyright (C) 1999, 2002 Rogue Wave Software Inc.        **
** All rights reserved.                                     **
**                                                          **
** This source code is only intended as a supplement to the **
** Objective Edit Class Reference and related               **
** electronic documentation provided with the library.      **
** See these sources for detailed information regarding the **
** Objective Edit class library.                            **
*************************************************************/

#ifndef ___SECEDITINC_H__
#define ___SECEDITINC_H__

// Objective Edit Extension DLL
// Initialize declaration context
#ifdef _SECEDITDLL
	#undef AFX_DATA
	#define AFX_DATA SECEDIT_DATAEXT
#endif // _SECEDITDLL

// _SECEditInc.h
// This header file contains includes for classes used
// across Objective Edit and is not designed to be included
// in your projects

// MFC Std files
#include <AfxOle.h>
#include <AfxConv.h>
#include <AfxTempl.h>
#include <AfxAdv.h>

// CRuntime
#include <math.h>

// OE Macros and defines
#ifndef USES_CONVERSION_T
	#ifdef _UNICODE
		#define USES_CONVERSION_T USES_CONVERSION
	#else
		#define USES_CONVERSION_T
	#endif // _UNICODE
#endif	// USES_CONVERSION_T

extern AFX_DATA const BOOL SECEDIT_SCREEN_TO_TRUE;
extern AFX_DATA const BOOL SECEDIT_TRUE_TO_SCREEN;

// Forward Declarations for some OE classes
class SECEdit;
class SECEditViewport;
class SECEditController;
class SECEditLineCol;
class SECEditLineColPair;
class SECEditCommand;
class SECEditCompositeCommand;
class SECEditBlockBuffer;
class ISECEditBuffer;
class ISECEditPresentationModel;
class _SEC_FIND_REPLACE_STATE;

#ifdef _MBCS
	extern AFX_DATA const BOOL _secDBCS;
#else
	#define _secDBCS FALSE
#endif

//#define _SECEDIT_DEBUG_VERBOSE

// Special OE Debugging
// If _SECEDIT_DEBUG_VERBOSE is define for debug builds
// of the library, then there will be more trace
// messages displayed when debugging the library
#ifdef _SECEDIT_DEBUG_VERBOSE
	#define OETRACE0 TRACE0
	#define OETRACE1 TRACE1
	#define OETRACE2 TRACE2
	#define OETRACE3 TRACE3
#else
	#define OETRACE0(x)
	#define OETRACE1(x, y)
	#define OETRACE2(x, z, y)
	#define OETRACE3(x, y, z, zz)
#endif

//////////////////////////////////////////////////////////////////////////////////////
// OE Resource ranges:
// Low range:  22500 - 22999 (Bitmaps, Cursors, Icons, Strings, Multiple, Dlgs, Menus)
// High Range: 45000 - 45499 (Command IDs and Menu Prompt Strings)
// Bitmaps, Cursors, icons, Multiple    22500 - 22574
// General String Resources             22575 - 22699
// Dialogs                              22700 - 22724
// Distinct menus                       22725 - 22749
// Future expansion in the low range    22750 - 22999
// High range 45000 - 45499
// Commands and menu prompts            45000 - 45249
// Reserved for future                  45250 - 45499
//////////////////////////////////////////////////////////////////////////////////////

// Command handlers and update handlers for
// the Item Data flags
// 45250 - 45346
#define ID_SECEDIT_TOGGLE_ITEMDATA_FLAG        45250
#define ID_SECEDIT_TOGGLE_ITEMDATA_FLAG_END    (ID_SECEDIT_TOGGLE_ITEMDATA_FLAG + 32)

#define ID_SECEDIT_NEXT_ITEMDATA_FLAG          (45250 + (33 * 1)) // 45283
#define ID_SECEDIT_NEXT_ITEMDATA_FLAG_END      (ID_SECEDIT_NEXT_ITEMDATA_FLAG + 32)

#define ID_SECEDIT_PREVIOUS_ITEMDATA_FLAG      (45250 + (33 * 2)) // 45316
#define ID_SECEDIT_PREVIOUS_ITEMDATA_FLAG_END  (ID_SECEDIT_PREVIOUS_ITEMDATA_FLAG + 32)

#define ID_SECEDIT_DELETE_ALL_ITEMDATA_FLAG     (45250 + (33 * 3)) // 45349
#define ID_SECEDIT_DELETE_ALL_ITEMDATA_FLAG_END (ID_SECEDIT_DELETE_ALL_ITEMDATA_FLAG + 32)

/* Resources for Accelerators to Toggle Breakpoints, and Bookmarks
#define ID_SECEDIT_BREAKPOINT_TOGGLE    45266
#define ID_SECEDIT_BOOKMARK_TOGGLE      45267
#define ID_SECEDIT_BOOKMARK_NEXT        45300
#define ID_SECEDIT_BOOKMARK_PREVIOUS    45333
#define ID_SECEDIT_BOOKMARK_DELETE_ALL  45366
*/

// User Range
// 0 - 15

// OE Reserved range 16 - 31
#define ID_SECEDIT_ITEMDATA_BREAKPOINT      16
#define ID_SECEDIT_ITEMDATA_BOOKMARK        17
#define ID_SECEDIT_ITEMDATA_LINE_MODIFIED   18
#define ID_SECEDIT_ITEMDATA_HIGHLIGHT		19

// MISC Defines
#define SECEDIT_SUCCESS TRUE

//@doc SECEditSelectionType
//@enum SECEditSelectionType | Selection types
//@xref <mf SECEditSelection::SetSelection> 
// <mf SECEditSelection::GetSelectionType> <mf SECEditController::GetSelectionType>
enum SECEditSelectionType
{
	secST_NoSelect,					//@emem No current selection.
	secST_StreamSelect,				//@emem Stream selection type.
	secST_LineSelect,				//@emem Line selection type.
	secST_ColumnSelect,				//@emem Column selection type.
	secST_ColumnSelectInProgress	//@emem Column selection in progress.
};

//@doc SECEditKeywordType
//@enum SECEditKeywordType | Special keyword types
//@xref <mf SECEditLangConfig::GetSpecialKeywords>
enum SECEditKeywordType
{
	secKT_SingleLine,				//@emem Single-line token-based keyword
	secKT_MultiLine,				//@emem Multi-line token-based keyword
	secKT_All						//@emem All token-based keywords
};

//@doc SECEditKWChars
//@enum SECEditKWChars | Keyword characters types
//@xref <mf SECEditLangConfig::IsKWCharacter> <mf SECEditLangConfig::SetKWCharacters>
enum SECEditKWChars
{
	secKW_StartChars,				//@emem Special characters that can start keywords
	secKW_MiddleChars,				//@emem Special characters that can be found within keywords
	secKW_EndChars,					//@emem Special characters that can be appended to keywords
	secKW_Delimiters,				//@emem Delimiter characters
	secKW_Operators					//@emem Operators
};

//@doc SECEditCharType
//@enum SECEditCharType | Character types
//@xref <mf SECEdit::GetCharType>
enum SECEditCharType
{
	secCT_Whitespace,				//@emem Whitspace character
	secCT_Delimiter,				//@emem Delimiter character
	secCT_NonDelimiter				//@emem Non-delimiter character.
};

// Color settings
#define SECEDIT_DEFAULT_TEXT_CG   _T("Text")
#define SECEDIT_TEXT_SELECTION_CG _T("Text Selection")
#define SECEDIT_NUMBER_CG         _T("Number")
#define SECEDIT_OPERATOR_CG       _T("Operator")

#define SECEDIT_DEF_GROUPS     4

#define SECEDIT_DEF_GROUP_NAMES {SECEDIT_DEFAULT_TEXT_CG, \
								 SECEDIT_TEXT_SELECTION_CG, \
								 SECEDIT_NUMBER_CG, \
								 SECEDIT_OPERATOR_CG}

#define SECEDIT_DEFAULT_TEXT   0
#define SECEDIT_TEXT_SELECTION 1
#define SECEDIT_NUMBER         2
#define SECEDIT_OPERATOR       3

// Flag that indicated a keyword match is really a special
// comment type
// it is unsigned short MAX unsigned short
#define SECEDIT_ALPHA_SPECIAL_KEYWORD USHRT_MAX

#define SECEDIT_SCROLL_TIMER           45000
#define SECEDIT_SCROLL_TIMER_INTERVAL  100


/////////////////////////////////////////////////////////////////////////////
// Objective Edit Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA

#endif //___SECEDITINC_H__
