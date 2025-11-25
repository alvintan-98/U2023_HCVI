//
// Revision History:
//
//  96-10-07    tomb    Resolve compilation messages reported by insight of
//                      insure++ 3.0 (SPR 9376).
// 96-04-04     inna    SPR 8587 - fixed compiler's warning messages.
// 24-Jen-95    dano    Added ';' after while() statements for 95q4 compiler.
// 10-Feb-95    alb     see PURIFY
// 15-Nov-94    alb     Added methods for listing and printing definitions
// 08-Nov-94    alb     Added second signature for lookupDefinition -- passed
//                      a keysym
// 03-Nov-94    alb     Added support for storing and retrieving definitions
// 10-20-93 Alski Added isKeyValid member and fixed keyToXKey such that vendors
//                that provide a keysym string for XK_VoidSymbol will not mess
//                up the translation.
// 10-25-93 Alski Added some new keys.
//

#include <ctype.h>
#include <stdarg.h>
#include <string.h>
#include <stdlib.h>

#include "include/keydef.hxx"

// Get the key definitions we want.
#define XK_MISCELLANY
#define XK_LATIN1
#include <X11/keysymdef.h>

// Key Def Modifiers
#define MOD_NONE		""
#define MOD_SHIFT		"Shift"
#define MOD_CTRL		"Ctrl"
#define MOD_SHIFTCTRL	"Shift Ctrl"
#define MOD_MOD1		"Mod1"

// Event Strings
#define EV_KEY			"<Key>"
#define EV_KEYUP		"<KeyUp>"
#define EV_BTN1PRESS	"<Btn1Down>,<Btn1Up>"
#define EV_BTN2PRESS	"<Btn2Down>,<Btn2Up>"
#define EV_BTN3PRESS	"<Btn3Down>,<Btn3Up>"
#define EV_BTN1UP		"<Btn1Up>"
#define EV_BTN2UP		"<Btn2Up>"
#define EV_BTN3UP		"<Btn3Up>"

// The following table index must be maintained if any entries are
// added or removed from this table.  It is the index of the first entry
// corresponding to the key 'A'.  It is also assumed that the 0th entry
// in the table corresponds to the function key F1.

#define ALPHA_START_INDEX  87

static KeyTransType keyTransTab [] = {
//	Apollo Key		X Modifier String		X Event String		X Key Sym
//	----------		-----------------		--------------		---------
{	"F1",			MOD_NONE,					EV_KEY,				XK_F1},
{	"F2",			MOD_NONE,					EV_KEY,				XK_F2},
{	"F3",			MOD_NONE,					EV_KEY,				XK_F3},
{	"F4",			MOD_NONE,					EV_KEY,				XK_F4},
{	"F5",			MOD_NONE,					EV_KEY,				XK_F5},
{	"F6",			MOD_NONE,					EV_KEY,				XK_F6},
{	"F7",			MOD_NONE,					EV_KEY,				XK_F7},
{	"F8",			MOD_NONE,					EV_KEY,				XK_F8},
{	"F9",			MOD_NONE,					EV_KEY,				XK_F9},
{	"F10",			MOD_NONE,					EV_KEY,				XK_F10},
{	"F11",			MOD_NONE,					EV_KEY,				XK_F11},
{	"F12",			MOD_NONE,					EV_KEY,				XK_F12},
	
{	"F1S",			MOD_SHIFT,					EV_KEY,				XK_F1},
{	"F2S",			MOD_SHIFT,					EV_KEY,				XK_F2},
{	"F3S",			MOD_SHIFT,					EV_KEY,				XK_F3},
{	"F4S",			MOD_SHIFT,					EV_KEY,				XK_F4},
{	"F5S",			MOD_SHIFT,					EV_KEY,				XK_F5},
{	"F6S",			MOD_SHIFT,					EV_KEY,				XK_F6},
{	"F7S",			MOD_SHIFT,					EV_KEY,				XK_F7},
{	"F8S",			MOD_SHIFT,					EV_KEY,				XK_F8},
{	"F9S",			MOD_SHIFT,					EV_KEY,				XK_F9},
{	"F10S",			MOD_SHIFT,					EV_KEY,				XK_F10},
{	"F11S",			MOD_SHIFT,					EV_KEY,				XK_F11},
{	"F12S",			MOD_SHIFT,					EV_KEY,				XK_F12},
	
{	"^F1",			MOD_CTRL,					EV_KEY,				XK_F1},
{	"^F2",			MOD_CTRL,					EV_KEY,				XK_F2},
{	"^F3",			MOD_CTRL,					EV_KEY,				XK_F3},
{	"^F4",			MOD_CTRL,					EV_KEY,				XK_F4},
{	"^F5",			MOD_CTRL,					EV_KEY,				XK_F5},
{	"^F6",			MOD_CTRL,					EV_KEY,				XK_F6},
{	"^F7",			MOD_CTRL,					EV_KEY,				XK_F7},
{	"^F8",			MOD_CTRL,					EV_KEY,				XK_F8},
{	"^F9",			MOD_CTRL,					EV_KEY,				XK_F9},
{	"^F10",			MOD_CTRL,					EV_KEY,				XK_F10},
{	"^F11",			MOD_CTRL,					EV_KEY,				XK_F11},
{	"^F12",			MOD_CTRL,					EV_KEY,				XK_F12},

{	"F1A",			MOD_MOD1,					EV_KEY,				XK_F1},
{	"F2A",			MOD_MOD1,					EV_KEY,				XK_F2},
{	"F3A",			MOD_MOD1,					EV_KEY,				XK_F3},
{	"F4A",			MOD_MOD1,					EV_KEY,				XK_F4},
{	"F5A",			MOD_MOD1,					EV_KEY,				XK_F5},
{	"F6A",			MOD_MOD1,					EV_KEY,				XK_F6},
{	"F7A",			MOD_MOD1,					EV_KEY,				XK_F7},
{	"F8A",			MOD_MOD1,					EV_KEY,				XK_F8},
{	"F9A",			MOD_MOD1,					EV_KEY,				XK_F9},
{	"F10A",			MOD_MOD1,					EV_KEY,				XK_F10},
{	"F11A",			MOD_MOD1,					EV_KEY,				XK_F11},
{	"F12A",			MOD_MOD1,					EV_KEY,				XK_F12},
	
{	"^F1S",			MOD_SHIFTCTRL,				EV_KEY,				XK_F1},
{	"^F2S",			MOD_SHIFTCTRL,				EV_KEY,				XK_F2},
{	"^F3S",			MOD_SHIFTCTRL,				EV_KEY,				XK_F3},
{	"^F4S",			MOD_SHIFTCTRL,				EV_KEY,				XK_F4},
{	"^F5S",			MOD_SHIFTCTRL,				EV_KEY,				XK_F5},
{	"^F6S",			MOD_SHIFTCTRL,				EV_KEY,				XK_F6},
{	"^F7S",			MOD_SHIFTCTRL,				EV_KEY,				XK_F7},
{	"^F8S",			MOD_SHIFTCTRL,				EV_KEY,				XK_F8},
{	"^F9S",			MOD_SHIFTCTRL,				EV_KEY,				XK_F9},
{	"^F10S",		MOD_SHIFTCTRL,				EV_KEY,				XK_F10},
{	"^F11S",		MOD_SHIFTCTRL,				EV_KEY,				XK_F11},
{	"^F12S",		MOD_SHIFTCTRL,				EV_KEY,				XK_F12},
		
{	"F1U",			MOD_NONE,					EV_KEYUP,			XK_F1},
{	"F2U",			MOD_NONE,					EV_KEYUP,			XK_F2},
{	"F3U",			MOD_NONE,					EV_KEYUP,			XK_F3},
{	"F4U",			MOD_NONE,					EV_KEYUP,			XK_F4},
{	"F5U",			MOD_NONE,					EV_KEYUP,			XK_F5},
{	"F6U",			MOD_NONE,					EV_KEYUP,			XK_F6},
{	"F7U",			MOD_NONE,					EV_KEYUP,			XK_F7},
{	"F8U",			MOD_NONE,					EV_KEYUP,			XK_F8},
{	"F9U",			MOD_NONE,					EV_KEYUP,			XK_F9},
{	"F10U",			MOD_NONE,					EV_KEYUP,			XK_F10},
{	"F11U",			MOD_NONE,					EV_KEYUP,			XK_F11},
{	"F12U",			MOD_NONE,					EV_KEYUP,			XK_F12},

{	"M1",			MOD_NONE,					EV_BTN1PRESS,		XK_VoidSymbol},
{	"M2",			MOD_NONE,					EV_BTN2PRESS,		XK_VoidSymbol},
{	"M3",			MOD_NONE,					EV_BTN3PRESS,		XK_VoidSymbol},
{	"M1S",			MOD_SHIFT,					EV_BTN1PRESS,		XK_VoidSymbol},
{	"M2S",			MOD_SHIFT,					EV_BTN2PRESS,		XK_VoidSymbol},
{	"M3S",			MOD_SHIFT,					EV_BTN3PRESS,       XK_VoidSymbol},
{	"^M1",			MOD_CTRL,					EV_BTN1PRESS,		XK_VoidSymbol},
{	"^M2",			MOD_CTRL,					EV_BTN2PRESS,		XK_VoidSymbol},
{	"^M3",			MOD_CTRL,					EV_BTN3PRESS,		XK_VoidSymbol},
{	"M1A",			MOD_MOD1,					EV_BTN1PRESS,		XK_VoidSymbol},
{	"M2A",			MOD_MOD1,					EV_BTN2PRESS,		XK_VoidSymbol},
{	"M3A",			MOD_MOD1,					EV_BTN3PRESS,		XK_VoidSymbol},
{	"M1U",			MOD_NONE,					EV_BTN1UP,			XK_VoidSymbol},
{	"M2U",			MOD_NONE,					EV_BTN2UP,			XK_VoidSymbol},
{	"M3U",			MOD_NONE,					EV_BTN3UP,			XK_VoidSymbol},

{	"A",			MOD_NONE,					EV_KEY,				XK_A},
{	"B",			MOD_NONE,					EV_KEY,				XK_B},
{	"C",			MOD_NONE,					EV_KEY,				XK_C},
{	"D",			MOD_NONE,					EV_KEY,				XK_D},
{	"E",			MOD_NONE,					EV_KEY,				XK_E},
{	"F",			MOD_NONE,					EV_KEY,				XK_F},
{	"G",			MOD_NONE,					EV_KEY,				XK_G},
{	"H",			MOD_NONE,					EV_KEY,				XK_H},
{	"I",			MOD_NONE,					EV_KEY,				XK_I},
{	"J",			MOD_NONE,					EV_KEY,				XK_J},
{	"K",			MOD_NONE,					EV_KEY,				XK_K},
{	"L",			MOD_NONE,					EV_KEY,				XK_L},
{	"M",			MOD_NONE,					EV_KEY,				XK_M},
{	"N",			MOD_NONE,					EV_KEY,				XK_N},
{	"O",			MOD_NONE,					EV_KEY,				XK_O},
{	"P",			MOD_NONE,					EV_KEY,				XK_P},
{	"Q",			MOD_NONE,					EV_KEY,				XK_Q},
{	"R",			MOD_NONE,					EV_KEY,				XK_R},
{	"S",			MOD_NONE,					EV_KEY,				XK_S},
{	"T",			MOD_NONE,					EV_KEY,				XK_T},
{	"U",			MOD_NONE,					EV_KEY,				XK_U},
{	"V",			MOD_NONE,					EV_KEY,				XK_V},
{	"W",			MOD_NONE,					EV_KEY,				XK_W},
{	"X",			MOD_NONE,					EV_KEY,				XK_X},
{	"Y",			MOD_NONE,					EV_KEY,				XK_Y},
{	"Z",			MOD_NONE,					EV_KEY,				XK_Z},

{	"AA",			MOD_MOD1,					EV_KEY,				XK_A},
{	"BA",			MOD_MOD1,					EV_KEY,				XK_B},
{	"CA",			MOD_MOD1,					EV_KEY,				XK_C},
{	"DA",			MOD_MOD1,					EV_KEY,				XK_D},
{	"EA",			MOD_MOD1,					EV_KEY,				XK_E},
{	"FA",			MOD_MOD1,					EV_KEY,				XK_F},
{	"GA",			MOD_MOD1,					EV_KEY,				XK_G},
{	"HA",			MOD_MOD1,					EV_KEY,				XK_H},
{	"IA",			MOD_MOD1,					EV_KEY,				XK_I},
{	"JA",			MOD_MOD1,					EV_KEY,				XK_J},
{	"KA",			MOD_MOD1,					EV_KEY,				XK_K},
{	"LA",			MOD_MOD1,					EV_KEY,				XK_L},
{	"MA",			MOD_MOD1,					EV_KEY,				XK_M},
{	"NA",			MOD_MOD1,					EV_KEY,				XK_N},
{	"OA",			MOD_MOD1,					EV_KEY,				XK_O},
{	"PA",			MOD_MOD1,					EV_KEY,				XK_P},
{	"QA",			MOD_MOD1,					EV_KEY,				XK_Q},
{	"RA",			MOD_MOD1,					EV_KEY,				XK_R},
{	"SA",			MOD_MOD1,					EV_KEY,				XK_S},
{	"TA",			MOD_MOD1,					EV_KEY,				XK_T},
{	"UA",			MOD_MOD1,					EV_KEY,				XK_U},
{	"VA",			MOD_MOD1,					EV_KEY,				XK_V},
{	"WA",			MOD_MOD1,					EV_KEY,				XK_W},
{	"XA",			MOD_MOD1,					EV_KEY,				XK_X},
{	"YA",			MOD_MOD1,					EV_KEY,				XK_Y},
{	"ZA",			MOD_MOD1,					EV_KEY,				XK_Z},

{	"AS",			MOD_SHIFT,					EV_KEY,				XK_A},
{	"BS",			MOD_SHIFT,					EV_KEY,				XK_B},
{	"CS",			MOD_SHIFT,					EV_KEY,				XK_C},
{	"DS",			MOD_SHIFT,					EV_KEY,				XK_D},
{	"ES",			MOD_SHIFT,					EV_KEY,				XK_E},
{	"FS",			MOD_SHIFT,					EV_KEY,				XK_F},
{	"GS",			MOD_SHIFT,					EV_KEY,				XK_G},
{	"HS",			MOD_SHIFT,					EV_KEY,				XK_H},
{	"IS",			MOD_SHIFT,					EV_KEY,				XK_I},
{	"JS",			MOD_SHIFT,					EV_KEY,				XK_J},
{	"KS",			MOD_SHIFT,					EV_KEY,				XK_K},
{	"LS",			MOD_SHIFT,					EV_KEY,				XK_L},
{	"MS",			MOD_SHIFT,					EV_KEY,				XK_M},
{	"NS",			MOD_SHIFT,					EV_KEY,				XK_N},
{	"OS",			MOD_SHIFT,					EV_KEY,				XK_O},
{	"PS",			MOD_SHIFT,					EV_KEY,				XK_P},
{	"QS",			MOD_SHIFT,					EV_KEY,				XK_Q},
{	"RS",			MOD_SHIFT,					EV_KEY,				XK_R},
{	"SS",			MOD_SHIFT,					EV_KEY,				XK_S},
{	"TS",			MOD_SHIFT,					EV_KEY,				XK_T},
{	"US",			MOD_SHIFT,					EV_KEY,				XK_U},
{	"VS",			MOD_SHIFT,					EV_KEY,				XK_V},
{	"WS",			MOD_SHIFT,					EV_KEY,				XK_W},
{	"XS",			MOD_SHIFT,					EV_KEY,				XK_X},
{	"YS",			MOD_SHIFT,					EV_KEY,				XK_Y},
{	"ZS",			MOD_SHIFT,					EV_KEY,				XK_Z},

{	"^A",			MOD_CTRL,					EV_KEY,				XK_A},
{	"^B",			MOD_CTRL,					EV_KEY,				XK_B},
{	"^C",			MOD_CTRL,					EV_KEY,				XK_C},
{	"^D",			MOD_CTRL,					EV_KEY,				XK_D},
{	"^E",			MOD_CTRL,					EV_KEY,				XK_E},
{	"^F",			MOD_CTRL,					EV_KEY,				XK_F},
{	"^G",			MOD_CTRL,					EV_KEY,				XK_G},
{	"^H",			MOD_CTRL,					EV_KEY,				XK_H},
{	"^I",			MOD_CTRL,					EV_KEY,				XK_I},
{	"^J",			MOD_CTRL,					EV_KEY,				XK_J},
{	"^K",			MOD_CTRL,					EV_KEY,				XK_K},
{	"^L",			MOD_CTRL,					EV_KEY,				XK_L},
{	"^M",			MOD_CTRL,					EV_KEY,				XK_M},
{	"^N",			MOD_CTRL,					EV_KEY,				XK_N},
{	"^O",			MOD_CTRL,					EV_KEY,				XK_O},
{	"^P",			MOD_CTRL,					EV_KEY,				XK_P},
{	"^Q",			MOD_CTRL,					EV_KEY,				XK_Q},
{	"^R",			MOD_CTRL,					EV_KEY,				XK_R},
{	"^S",			MOD_CTRL,					EV_KEY,				XK_S},
{	"^T",			MOD_CTRL,					EV_KEY,				XK_T},
{	"^U",			MOD_CTRL,					EV_KEY,				XK_U},
{	"^V",			MOD_CTRL,					EV_KEY,				XK_V},
{	"^W",			MOD_CTRL,					EV_KEY,				XK_W},
{	"^X",			MOD_CTRL,					EV_KEY,				XK_X},
{	"^Y",			MOD_CTRL,					EV_KEY,				XK_Y},
{	"^Z",			MOD_CTRL,					EV_KEY,				XK_Z},

{	"MARK",			MOD_NONE,					EV_KEY,				XK_Select},
{	"^MARK",		MOD_CTRL,					EV_KEY,				XK_Select},
{	"MARKS",		MOD_SHIFT,					EV_KEY,				XK_Select},

{	"CHAR_DEL",		MOD_NONE,					EV_KEY,				XK_Delete},
{	"^CHAR_DEL",	MOD_CTRL,					EV_KEY,				XK_Delete},
{	"CHAR_DELS",	MOD_SHIFT,					EV_KEY,				XK_Delete},

{	"UP_ARROW",		MOD_NONE,					EV_KEY,				XK_Up},
{	"^UP_ARROW",	MOD_CTRL,					EV_KEY,				XK_Up},
{	"UP_ARROWS",	MOD_SHIFT,					EV_KEY,				XK_Up},

{	"DOWN_ARROW",	MOD_NONE,					EV_KEY,				XK_Down},
{	"^DOWN_ARROW",	MOD_CTRL,					EV_KEY,				XK_Down},
{	"DOWN_ARROWS",	MOD_SHIFT,					EV_KEY,				XK_Down},

{	"LEFT_ARROW",	MOD_NONE,					EV_KEY,				XK_Left},
{	"^LEFT_ARROW",	MOD_CTRL,					EV_KEY,				XK_Left},
{	"LEFT_ARROWS",	MOD_SHIFT,					EV_KEY,				XK_Left},

{	"RIGHT_ARROW",	MOD_NONE,					EV_KEY,				XK_Right},
{	"^RIGHT_ARROW",	MOD_CTRL,					EV_KEY,				XK_Right},
{	"RIGHT_ARROWS",	MOD_SHIFT,					EV_KEY,				XK_Right},

{	"TAB",			MOD_NONE,					EV_KEY,				XK_Tab},
{	"^TAB",			MOD_CTRL,					EV_KEY,				XK_Tab},
{	"TABS",			MOD_SHIFT,					EV_KEY,				XK_Tab},

{	"PAGE_DOWN",	MOD_NONE,					EV_KEY,				XK_Next},
{	"^PAGE_DOWN",	MOD_CTRL,					EV_KEY,				XK_Next},
{	"PAGE_DOWNS",	MOD_SHIFT,					EV_KEY,				XK_Next},

{	"PAGE_UP",		MOD_NONE,					EV_KEY,				XK_Prior},
{	"^PAGE_UP",		MOD_CTRL,					EV_KEY,				XK_Prior},
{	"PAGE_UPS",		MOD_SHIFT,					EV_KEY,				XK_Prior},

{	"HOME",			MOD_NONE,					EV_KEY,				XK_Home},
{	"^HOME",		MOD_CTRL,					EV_KEY,				XK_Home},
{	"HOMES",		MOD_SHIFT,					EV_KEY,				XK_Home},

{	"END",			MOD_NONE,					EV_KEY,				XK_End},
{	"^END",			MOD_CTRL,					EV_KEY,				XK_End},
{	"ENDS",			MOD_SHIFT,					EV_KEY,				XK_End},

{	"UNDO",			MOD_NONE,					EV_KEY,				XK_Undo},
{	"^UNDO",		MOD_CTRL,					EV_KEY,				XK_Undo},
{	"UNDOS",		MOD_SHIFT,					EV_KEY,				XK_Undo},

{	"BREAK",		MOD_NONE,					EV_KEY,				XK_Break},
{	"^BREAK",		MOD_CTRL,					EV_KEY,				XK_Break},
{	"BREAKS",		MOD_SHIFT,					EV_KEY,				XK_Break},

{	"HELP",			MOD_NONE,					EV_KEY,				XK_Help},
{	"^HELP",		MOD_CTRL,					EV_KEY,				XK_Help},
{	"HELPS",		MOD_SHIFT,					EV_KEY,				XK_Help},

{	"CANCEL",		MOD_NONE,					EV_KEY,				XK_Cancel},
{	"^CANCEL",		MOD_CTRL,					EV_KEY,				XK_Cancel},
{	"CANCELS",		MOD_SHIFT,					EV_KEY,				XK_Cancel},

{	"FIND",			MOD_NONE,					EV_KEY,				XK_Find},
{	"^FIND",		MOD_CTRL,					EV_KEY,				XK_Find},
{	"FINDS",		MOD_SHIFT,					EV_KEY,				XK_Find},
};

#define KEYDEF_NUMKEYTRANS XtNumber (keyTransTab)

static XtActionsRec actions [1];

 KeyDefManager::KeyDefManager (XtAppContext appContext,
										  String szActionName,
										  XtActionProc actionCallback)
{
	szAction = (String)NULL;
	setupAction (appContext, szActionName, actionCallback); 
    number_function_keys = 0;
    number_alpha_keys = 0;
}

 KeyDefManager::KeyDefManager (VOID)
{
	szAction = NULL;
}

 KeyDefManager::~KeyDefManager ()
{
	// Free the action name.
	XtFree (szAction);
        //free the keydef table
        KeyDefinition *kds = keyDefTable.iterate();
        if (kds)
            {
            KeyDefinition **allKeyDef = new KeyDefinition * [number_function_keys +            
                                                            number_alpha_keys + 1];
            for (LCOUNT i = 0; i < number_function_keys + number_alpha_keys + 1;
                 i++)
                *(allKeyDef + i) = NULL;
            for (LCOUNT j = 0;
                 kds;
                 kds = keyDefTable.next(), j++)
                *(allKeyDef + j) = kds;
        
            freeKeyDefList(allKeyDef);
            }
}

Boolean KeyDefManager::setupAction (XtAppContext appContext,
									String szActionName,
									XtActionProc actionCallback)
{	
	// Make sure it's not already in use.
	if (szAction != NULL)
		{
			return (FALSE);
		}
	
	// Copy the action name. 
    // PURIFY: was no room for terminator -- use XtNewString
	// szAction = XtMalloc (strlen (szActionName));
	szAction = (TEXT *)XtNewString(szActionName);
	strcpy (szAction, szActionName);
	
	// Setup the action.
    actions [0].string = szActionName;
    actions [0].proc = (XtActionProc) actionCallback;
    XtAppAddActions (appContext,  actions, 1);
	
	return (True);
}


/*-h-    KeyDefinition (kname, kdef, comment)
 *      TEXT *kname         -- name of key (f1, ^f1, f1s, etc.)
 *      TEXT *kdef          -- definition (echo 'hello', etc.)
 *      TEXT *comment       -- the comment (from -c "a comment" for example)
 *                             default NULL
 */

KeyDefinition::KeyDefinition (TEXT *kname, TEXT *kdef, TEXT *comment)
    { 
    TEXT *p = kname;
 
    function_key = False;

    keyname = (TEXT *)XtNewString(kname);
    _definition = (TEXT *)XtNewString(kdef);
    _comment = NULL;
    if (comment)
        _comment = (TEXT *)XtNewString(comment); 

    if (*p == '^')
        p++;
    if (*p != 'f' && *p != 'F')
        return;
    p++;
    if (isdigit (*p))
        function_key = True;
    }  

/*-h-   COPY  KeyDefinition (kd)
 *      KeyDefintion *kd          -- KeyDefinition object being copied
 *
 *  Creates a copy of a KeyDefinition object.
 */

KeyDefinition::KeyDefinition (KeyDefinition *kd)
    {
    keyname = (TEXT *)XtNewString(kd->name());
    _definition = (TEXT *)XtNewString(kd->definition());
    _comment = NULL;

    TEXT *c = kd->comment();
    if (c)
        _comment = (TEXT *)XtNewString(c);
    function_key = kd->isFunctionKey();
    }
    


/*-h-   VOID KeyDefinition::print (strm, sts)
 *      STRM &strm        -- output stream object
 *      STS  *sts         -- unused, defaults to sts_die
 *
 *  Prints a definition to a stream.  Class implementation of parent
 *  virtual method.  The gnu compiler will not permit an STS & through
 *  ... . Hence, the sts argument is unused and cannot be passed.  The parameter
 *  needs to be present to satisfy virtual function signature, however.
 */

VOID KeyDefinition::print (STRM &strm, STS &)
    {   
    strm.printf ((TEXT *) "%s\t\"%s\"", keyname, _definition);
    if (_comment)
        strm.printf ((TEXT *) "\t-c \"%s\"\n", _comment);
    else
        strm.printf ((TEXT *) "\n");
    }


/*-h-   VOID freeKeyDefList (klist)
 *      KeyDefinitionList klist       -- a list of key definitions
 *
 *  Frees a key definition list.  Non-member function.
 */

VOID freeKeyDefList(KeyDefinitionList klist)
 {  
    KeyDefinition *kd;

    if(!klist)
      return;
    for(LCOUNT i = 0; (kd = *(klist + i)); i++)
      delete kd;
    delete[] klist;
 }   

