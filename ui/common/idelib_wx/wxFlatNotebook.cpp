///////////////////////////////////////////////////////////////////////////////
// Name:		wxFlatNotebook.cpp 
// Purpose:     generic implementation of flat style notebook class.
// Author:      Eran Ifrah <eranif@bezeqint.net>
// Modified by: Priyank Bolia <soft@priyank.in>
// Created:     30/12/2005
// Modified:    01/01/2006
// Copyright:   Eran Ifrah (c)
// Licence:     wxWindows license <http://www.wxwidgets.org/licence3.txt>
//              LTXC all-in-one-file version 2.2a 8/31/2011 VG
//              Add aui like close X 2.2b 9/14/2011 VG
//              Add user status areas for CCT 139715, version 2.2c, VG
///////////////////////////////////////////////////////////////////////////////

#include <stdlib.h>
#include <algorithm>
#include "wx/imaglist.h"
#include "wx/log.h"
#include "wx/notebook.h"
#include "wx/sizer.h"
#include <wx/checkbox.h>
#include <wx/image.h>
#include <wx/listbox.h>
#include <wx/listctrl.h>
#include <wx/radiobox.h>
#include <wx/tipwin.h>
#include <wx/tooltip.h>

#include <wxFlatNotebook.h>
#include "cosmlib/numeric/Random.h"
#include "crash_handler/CrashHandler.h"
 
#define VAL_FIXH 1
#define VAL_FIXV 2

#ifdef DEVELOPMENT
# define FNB_LOG_MSG( msg ) { wxString logmsg; logmsg << msg; wxLogMessage( logmsg ); }
#else
# define FNB_LOG_MSG( msg ) { wxString logmsg; logmsg << msg; }
#endif

#ifdef DEVELOPMENT
#include <map>
wxString WhereToString( int where )
{
	static std::map<int, wxString> whereMap;
	static bool first = true;

	if( first )
	{
		whereMap[wxFNB_TAB] = wxT("wxFNB_TAB");
		whereMap[wxFNB_X] = wxT("wxFNB_X");
		whereMap[wxFNB_TAB_X] = wxT("wxFNB_TAB_X");
		whereMap[wxFNB_USER1] = wxT("wxFNB_USER1"); // left user static text area  VG
		whereMap[wxFNB_USER2] = wxT("wxFNB_USER2"); // right user static text area  VG
		whereMap[wxFNB_LEFT_ARROW] = wxT("wxFNB_LEFT_ARROW");
		whereMap[wxFNB_RIGHT_ARROW] = wxT("wxFNB_RIGHT_ARROW");
		whereMap[wxFNB_DROP_DOWN_ARROW] = wxT("wxFNB_DROP_DOWN_ARROW");
		whereMap[wxFNB_NOWHERE] = wxT("wxFNB_NOWHERE");
		first = false;
	}
	return whereMap[where];
}
#endif 

#include <wx/arrimpl.cpp>

IMPLEMENT_DYNAMIC_CLASS(wxFlatNotebookEvent, wxNotifyEvent)
DEFINE_EVENT_TYPE(wxEVT_COMMAND_FLATNOTEBOOK_PAGE_CHANGED)
DEFINE_EVENT_TYPE(wxEVT_COMMAND_FLATNOTEBOOK_PAGE_CHANGING)
DEFINE_EVENT_TYPE(wxEVT_COMMAND_FLATNOTEBOOK_PAGE_CLOSING)
DEFINE_EVENT_TYPE(wxEVT_COMMAND_FLATNOTEBOOK_CONTEXT_MENU)
DEFINE_EVENT_TYPE(wxEVT_COMMAND_FLATNOTEBOOK_PAGE_CLOSED)

IMPLEMENT_DYNAMIC_CLASS(wxFlatNotebook, wxPanel)

WX_DEFINE_OBJARRAY(wxFlatNotebookImageList);
WX_DEFINE_OBJARRAY(wxPageInfoArray)
WX_DEFINE_OBJARRAY(wxWindowPtrArray)

BEGIN_EVENT_TABLE(wxFlatNotebook, wxPanel)
EVT_NAVIGATION_KEY(wxFlatNotebook::OnNavigationKey)
END_EVENT_TABLE()

// captured sources
//
// source file fnb_resources.cpp  
///////////////////////////////////////////////////////////////////////////////
//
// XPM Images required by this control
//
///////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
// Images used by the control
////////////////////////////////////////////////////////////

/* XPM */
const char *signpost_xpm[] = {
/* columns rows colors chars-per-pixel */
"16 16 104 2",
"   c Black",
"M  c #3FB524",
"3  c #4CBAFF",
"{  c #004C00",
"1  c #006BE9",
"P  c #007200",
"!  c #0065DD",
"-  c #003FE5",
"Q  c #0056BC",
"*  c #0062E4",
"t  c #0945A7",
"7  c #2BBF1F",
"W  c #0050B8",
")  c #D59700",
"L  c #0E8508",
"A  c #0047B0",
"u  c #3D93E5",
"x  c #0044AD",
":  c #46C733",
"(  c #B18800",
"X  c #E3C247",
"O. c #D69B00",
"E  c #0041B1",
"`  c #824400",
"|  c #C59200",
".. c #7B4000",
"*. c #763C00",
"G  c #056ED4",
"f  c #088806",
"[  c #005100",
"p  c #006DDF",
"g  c #007700",
"U  c #6D6A00",
"<  c #4A4357",
"Z  c #0038B7",
"%  c #E1B024",
"K  c #16A40B",
" . c #986500",
"h  c #007100",
"e  c #002C9F",
"J  c #018101",
"C  c #4A3D58",
";  c #009400",
"v  c #078BF0",
"$. c #AC6F00",
"F  c #0055BC",
"s  c #36B01A",
"D  c #0052B8",
",  c #138E00",
"=  c #0058D3",
"5  c #47A9FF",
"~  c #006500",
"S  c #004CB2",
"n  c #047F02",
"T  c #572E17",
"m  c #37BA1A",
"X. c #D89D00",
"}  c #E49C00",
"6  c #0084FF",
"+  c #D3990C",
"l  c #0040A6",
"a  c #008200",
"_  c #9C6700",
"d  c #86EA4D",
"O  c #DCC042",
"#  c #C7C334",
"&. c #835000",
"B  c #007900",
"k  c #0037A9",
"#. c #7B3F00",
"y  c #3879CB",
"%. c #A26F00",
"N  c #007300",
".  c #D0A000",
"&  c #626651",
"j  c #594855",
"'  c #0031B3",
"q  c #007000",
"2  c #31AAFF",
"Y  c #A96700",
"]  c #0034C6",
"R  c #0028A7",
"@. c #9B6800",
"o  c #EAD96A",
"V  c #006700",
"4  c #4CACFB",
"9  c #9EFF63",
"^  c #006400",
"o. c #7A4000",
"b  c #0080E5",
"z  c #0045AC",
">  c #66DD42",
"I  c #005E00",
"c  c #125EBE",
"H  c #0080F5",
"w  c #584955",
"8  c #8BF35A",
"@  c #8E9300",
"/  c #005800",
"+. c #CA9700",
"i  c #0071DE",
"0  c #2DA51D",
"$  c #FFDE65",
"r  c #003098",
/* pixels */
"                                ",
"                                ",
"        . X o O +               ",
"        @ # $ % & * = -         ",
"      ; : > , < 1 2 3 4 5 6     ",
"    7 8 9 0 q w e r t y u i p   ",
"  a s d f g h j k l z x c v b   ",
"  n m M N B V C Z A S D F G H   ",
"  J K L P I U Y T R E W Q !     ",
"  h ~ ^ / ( ) _ `     ' ]       ",
"      [ { } |  ...              ",
"          X.|  .o.              ",
"          O.+.@.#.              ",
"          $.%.&.*.              ",
"                                ",
"                                "
};
const unsigned char signpost_alpha[]={
0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
0,   0,   0,   0,   7, 174, 240, 238, 148,   0,   0,   0,   0,   0,   0,   0,
0,   0,   0,   0,  43, 254, 255, 255, 253, 104,  48,   4,   0,   0,   0,   0,
0,   0,   0,  60, 221, 255, 255, 255, 254, 254, 254, 244, 193,  51,   0,   0,
0,   0, 126, 252, 255, 255, 255, 255, 255, 255, 254, 254, 254, 224,  20,   0,
0,  33, 252, 254, 255, 255, 255, 255, 255, 255, 255, 255, 255, 254, 183,   0,
0, 137, 255, 254, 255, 255, 255, 255, 255, 255, 255, 255, 255, 254, 128,   0,
0, 211, 254, 254, 255, 255, 255, 255, 246, 147, 216, 254, 225,  81,   0,   0,
0,  20, 162, 246, 234, 248, 255, 255, 238,   0,   0,  29,  11,   0,   0,   0,
0,   0,   0,  11,  20, 231, 255, 255, 235,   0,   0,   0,   0,   0,   0,   0,
0,   0,   0,   0,   0, 223, 255, 255, 233,   0,   0,   0,   0,   0,   0,   0,
0,   0,   0,   0,   0, 214, 255, 255, 231,   0,   0,   0,   0,   0,   0,   0,
0,   0,   0,   0,   0, 137, 240, 236, 131,   0,   0,   0,   0,   0,   0,   0,
0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0 }; 

/* XPM */
const char *left_arrow_disabled_xpm[] = {
/* width height num_colors chars_per_pixel */
"    16    16        8            1",
/* colors */
"` c #008080",
". c #555555",
"# c #000000",
"a c #000000",
"b c #000000",
"c c #000000",
"d c #000000",
"e c #000000",
/* pixels */
"````````````````",
"````````````````",
"````````````````",
"````````.```````",
"```````..```````",
"``````.`.```````",
"`````.``.```````",
"````.```.```````",
"`````.``.```````",
"``````.`.```````",
"```````..```````",
"````````.```````",
"````````````````",
"````````````````",
"````````````````",
"````````````````"
};

/* XPM */
const char *x_button_pressed_xpm[] = {
/* width height num_colors chars_per_pixel */
"16 16 4 1",
" 	c None",
".	c #008080",
"+	c #000000",
"@	c #9E9EDE",
"................",
"................",
"................",
"....+++++++++...",
"...+@@@@@@@@@+..",
"...+@@+@@@+@@+..",
"...+@+++@+++@+..",
"...+@@+++++@@+..",
"...+@@@+++@@@+..",
"...+@@+++++@@+..",
"...+@+++@+++@+..",
"...+@@+@@@+@@+..",
"...+@@@@@@@@@+..",
"....+++++++++...",
"................",
"................"};
 

/* XPM */
const char *tab_x_button_pressed_xpm[] = {
/* width height num_colors chars_per_pixel */
"16 16 3 1",
" 	c None",
".	c #008080",
"+	c #000000",
"................",
"................",
"................",
"....+++++++++...",
"...+.........+..",
"...+..+...+..+..",
"...+.+++.+++.+..",
"...+..+++++..+..",
"...+...+++...+..",
"...+..+++++..+..",
"...+.+++.+++.+..",
"...+..+...+..+..",
"...+.........+..",
"....+++++++++...",
"................",
"................"};
 

/* XPM */
const char *left_arrow_xpm[] = {
/* width height num_colors chars_per_pixel */
"    16    16        8            1",
/* colors */
"` c #008080",
". c #555555",
"# c #000000",
"a c #000000",
"b c #000000",
"c c #000000",
"d c #000000",
"e c #000000",
/* pixels */
"````````````````",
"````````````````",
"````````````````",
"````````.```````",
"```````..```````",
"``````...```````",
"`````....```````",
"````.....```````",
"`````....```````",
"``````...```````",
"```````..```````",
"````````.```````",
"````````````````",
"````````````````",
"````````````````",
"````````````````"
};

/* XPM */
const char *x_button_hilite_xpm[] = {
/* width height num_colors chars_per_pixel */
"16 16 4 1",
" 	c None",
".	c #008080",
"+	c #000000",
"@	c #C9DAFB",
"................",
"................",
"....+++++++++...",
"...+@@@@@@@@@+..",
"...+@@+@@@+@@+..",
"...+@+++@+++@+..",
"...+@@+++++@@+..",
"...+@@@+++@@@+..",
"...+@@+++++@@+..",
"...+@+++@+++@+..",
"...+@@+@@@+@@+..",
"...+@@@@@@@@@+..",
"....+++++++++...",
"................",
"................",
"................"};
 

/* XPM */
const char *x_button_xpm[] = {
/* width height num_colors chars_per_pixel */
"16 16 3 1",
" 	c None",
".	c #008080",
"+	c #555555",
"................",
"................",
"....+++++++++...",
"...+.........+..",
"...+..+...+..+..",
"...+.+++.+++.+..",
"...+..+++++..+..",
"...+...+++...+..",
"...+..+++++..+..",
"...+.+++.+++.+..",
"...+..+...+..+..",
"...+.........+..",
"....+++++++++...",
"................",
"................",
"................"};
 

/* XPM */
const char *left_arrow_pressed_xpm[] = {
/* width height num_colors chars_per_pixel */
"    16    16        8            1",
/* colors */
"` c #008080",
". c #4766e0",
"# c #9e9ede",
"a c #000000",
"b c #000000",
"c c #000000",
"d c #000000",
"e c #000000",
/* pixels */
"````````````````",
"`..............`",
"`.############.`",
"`.############.`",
"`.#######a####.`",
"`.######aa####.`",
"`.#####aaa####.`",
"`.####aaaa####.`",
"`.###aaaaa####.`",
"`.####aaaa####.`",
"`.#####aaa####.`",
"`.######aa####.`",
"`.#######a####.`",
"`..............`",
"````````````````",
"````````````````"
};

/* XPM */
const char *left_arrow_hilite_xpm[] = {
/* width height num_colors chars_per_pixel */
"    16    16        8            1",
/* colors */
"` c #008080",
". c #4766e0",
"# c #c9dafb",
"a c #000000",
"b c #000000",
"c c #000000",
"d c #000000",
"e c #000000",
/* pixels */
"````````````````",
"`..............`",
"`.############.`",
"`.######a#####.`",
"`.#####aa#####.`",
"`.####aaa#####.`",
"`.###aaaa#####.`",
"`.##aaaaa#####.`",
"`.###aaaa#####.`",
"`.####aaa#####.`",
"`.#####aa#####.`",
"`.######a#####.`",
"`.############.`",
"`..............`",
"````````````````",
"````````````````"
};

/* XPM */
const char *right_arrow_disabled_xpm[] = {
/* width height num_colors chars_per_pixel */
"    16    16        8            1",
/* colors */
"` c #008080",
". c #555555",
"# c #000000",
"a c #000000",
"b c #000000",
"c c #000000",
"d c #000000",
"e c #000000",
/* pixels */
"````````````````",
"````````````````",
"````````````````",
"```````.````````",
"```````..```````",
"```````.`.``````",
"```````.``.`````",
"```````.```.````",
"```````.``.`````",
"```````.`.``````",
"```````..```````",
"```````.````````",
"````````````````",
"````````````````",
"````````````````",
"````````````````"
};

/* XPM */
const char *right_arrow_hilite_xpm[] = {
/* width height num_colors chars_per_pixel */
"    16    16        8            1",
/* colors */
"` c #008080",
". c #4766e0",
"# c #c9dafb",
"a c #000000",
"b c #000000",
"c c #000000",
"d c #000000",
"e c #000000",
/* pixels */
"````````````````",
"`..............`",
"`.############.`",
"`.####a#######.`",
"`.####aa######.`",
"`.####aaa#####.`",
"`.####aaaa####.`",
"`.####aaaaa###.`",
"`.####aaaa####.`",
"`.####aaa#####.`",
"`.####aa######.`",
"`.####a#######.`",
"`.############.`",
"`..............`",
"````````````````",
"````````````````"
};

/* XPM */
const char *right_arrow_pressed_xpm[] = {
/* width height num_colors chars_per_pixel */
"    16    16        8            1",
/* colors */
"` c #008080",
". c #4766e0",
"# c #9e9ede",
"a c #000000",
"b c #000000",
"c c #000000",
"d c #000000",
"e c #000000",
/* pixels */
"````````````````",
"`..............`",
"`.############.`",
"`.############.`",
"`.#####a######.`",
"`.#####aa#####.`",
"`.#####aaa####.`",
"`.#####aaaa###.`",
"`.#####aaaaa##.`",
"`.#####aaaa###.`",
"`.#####aaa####.`",
"`.#####aa#####.`",
"`.#####a######.`",
"`..............`",
"````````````````",
"````````````````"
};


/* XPM */
const char *right_arrow_xpm[] = {
/* width height num_colors chars_per_pixel */
"    16    16        8            1",
/* colors */
"` c #008080",
". c #555555",
"# c #000000",
"a c #000000",
"b c #000000",
"c c #000000",
"d c #000000",
"e c #000000",
/* pixels */
"````````````````",
"````````````````",
"````````````````",
"```````.````````",
"```````..```````",
"```````...``````",
"```````....`````",
"```````.....````",
"```````....`````",
"```````...``````",
"```````..```````",
"```````.````````",
"````````````````",
"````````````````",
"````````````````",
"````````````````"
};

// Arrow down bitmaps
/* XPM */
const char *down_arrow_hilite_xpm[] = {
/* width height num_colors chars_per_pixel */
"    16    16        8            1",
/* colors */
"` c #008080",
". c #4766e0",
"# c #c9dafb",
"a c #000000",
"b c #000000",
"c c #000000",
"d c #000000",
"e c #000000",
/* pixels */
"````````````````",
"``.............`",
"``.###########.`",
"``.###########.`",
"``.###########.`",
"``.#aaaaaaaaa#.`",
"``.##aaaaaaa##.`",
"``.###aaaaa###.`",
"``.####aaa####.`",
"``.#####a#####.`",
"``.###########.`",
"``.###########.`",
"``.###########.`",
"``.............`",
"````````````````",
"````````````````"
};

/* XPM */
const char *down_arrow_pressed_xpm[] = {
/* width height num_colors chars_per_pixel */
"    16    16        8            1",
/* colors */
"` c #008080",
". c #4766e0",
"# c #9e9ede",
"a c #000000",
"b c #000000",
"c c #000000",
"d c #000000",
"e c #000000",
/* pixels */
"````````````````",
"``.............`",
"``.###########.`",
"``.###########.`",
"``.###########.`",
"``.###########.`",
"``.###########.`",
"``.#aaaaaaaaa#.`",
"``.##aaaaaaa##.`",
"``.###aaaaa###.`",
"``.####aaa####.`",
"``.#####a#####.`",
"``.###########.`",
"``.............`",
"````````````````",
"````````````````"
};


/* XPM */
const char *down_arrow_xpm[] = {
/* width height num_colors chars_per_pixel */
"    16    16        8            1",
/* colors */
"` c #008080",
". c #000000",
"# c #000000",
"a c #000000",
"b c #000000",
"c c #000000",
"d c #000000",
"e c #000000",
/* pixels */
"````````````````",
"````````````````",
"````````````````",
"````````````````",
"````````````````",
"````````````````",
"````.........```",
"`````.......````",
"``````.....`````",
"```````...``````",
"````````.```````",
"````````````````",
"````````````````",
"````````````````",
"````````````````",
"````````````````"
};	

// Arrow down bitmaps
const int tab_x_size = 9;

// arrow_down_blue.xpm 16x16
const unsigned char arrow_down_blue_alpha[]={
  0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0, 
  0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0, 
  0,   0,   0,   0,   0, 246, 250, 250, 248, 246, 245,   0,   0,   0,   0,   0, 
  0,   0,   0,   0,   0, 255, 255, 255, 255, 255, 255,   0,   0,   0,   0,   0, 
  0,   0,   0,   0,   0, 255, 255, 255, 255, 255, 255,   0,   0,   0,   0,   0, 
  0,   0,   0,   0,   0, 255, 255, 255, 255, 255, 255,   0,   0,   0,   0,   0, 
  0,   0,   0,   0,   0, 255, 255, 255, 255, 255, 255,   0,   0,   0,   0,   0, 
  0,   2,  11,  11,   0, 255, 255, 255, 255, 255, 255,   0,  11,  11,   2,   0, 
  0,   7, 190, 254, 254, 255, 255, 255, 255, 255, 255, 254, 254, 186,   5,   0, 
  0,   0,  15, 209, 255, 255, 255, 255, 255, 255, 255, 255, 206,  13,   0,   0, 
  0,   0,   0,  28, 226, 255, 255, 255, 255, 255, 255, 223,  25,   0,   0,   0, 
  0,   0,   0,   0,  43, 238, 255, 255, 255, 255, 236,  40,   0,   0,   0,   0, 
  0,   0,   0,   0,   0,  62, 247, 255, 255, 245,  58,   0,   0,   0,   0,   0, 
  0,   0,   0,   0,   0,   0,  86, 253, 252,  82,   0,   0,   0,   0,   0,   0, 
  0,   0,   0,   0,   0,   0,   0, 112, 107,   0,   0,   0,   0,   0,   0,   0, 
  0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0, 
};
/* XPM */
const char *arrow_down_blue_xpm[] = {
/* columns rows colors chars-per-pixel */
"16 16 99 2",
"a  c #3E8FDC",
"   c Black",
"+. c #0068E2",
"Y  c #77B5F4",
"#  c #206BC4",
" . c #0065E7",
"I  c #0F68CE",
",  c #1C7AD3",
":  c #217ED9",
"`  c #0F62C4",
"o. c #377FCB",
"U  c #89C2FA",
"N  c #0050B8",
"u  c #84BBF1",
"d  c #004DB4",
"(  c #7DBAF7",
"&  c #338BE0",
"c  c #539DE8",
"E  c #62A9EE",
"X. c #3A7DC4",
"[  c #2E84DF",
"!  c #0053E1",
"M  c #0D56B4",
"k  c #1F6FCA",
"@  c #003BA2",
"D  c #60A6EB",
"o  c #0345AC",
"w  c #1054AA",
"A  c #8DC4F8",
"x  c #8DC1F2",
"e  c #000087",
".. c #006AEC",
"b  c #4893DD",
"g  c #00008E",
"V  c #0067E5",
"*  c #177BD5",
"O. c #0067EA",
"]  c #0064E8",
"9  c #3C8EE0",
"%  c #4B9AE4",
"'  c #0061E1",
"<  c #074DA7",
"~  c #0064EC",
"s  c #1155AA",
">  c #217DD8",
"G  c #559FE9",
"F  c #5AA3EA",
"3  c #3086DD",
"X  c #074AAF",
"^  c #1C73D5",
"W  c #508CC5",
"P  c #005BE7",
"|  c #1C6DC6",
"5  c #2982D6",
"/  c #91C9FE",
"l  c #3077CB",
"=  c #034AA7",
"Q  c #065ABF",
"Z  c #8AC5FD",
"+  c #0347AC",
"-  c #246CC4",
"p  c #4594E4",
"J  c #4084C2",
"L  c #0043D9",
"K  c #0454BA",
"q  c #3488D9",
"@. c #0069E0",
"}  c #79A7D3",
"H  c #52A0EB",
"j  c #005AC2",
"m  c #115AB4",
"y  c #2F78CE",
"f  c #0057C0",
"1  c #2A71C9",
"2  c #70AFEC",
"8  c #7AB7EF",
"h  c #005AD6",
"C  c #0D66CA",
"6  c #0A50A9",
"v  c #4E9AE6",
"_  c #6498C9",
"r  c #0054DD",
"4  c #2E85DB",
"{  c #9BD0FF",
"O  c #0546A9",
"T  c #6CAFF0",
"R  c #67ABF0",
".  c #0042AA",
")  c #76B7F7",
"i  c #4796E4",
";  c #60A7E7",
"B  c #003FAF",
"t  c #0048D1",
"n  c #246BBA",
"7  c #2E76CC",
"$  c #7EBCF0",
"z  c #5696DD",
"S  c #79B5F0",
"0  c #398EE0",
/* pixels */
"                                ",
"                                ",
"          . X o O + @           ",
"          # $ % & * =           ",
"          - ; : > , <           ",
"          1 2 3 4 5 6           ",
"          7 8 9 0 q w           ",
"  e r t   y u i p a s   d f g   ",
"  h j k l z x c v b n m M N B   ",
"    V C Z A S D F G H J K L     ",
"      P I U Y T R E W Q !       ",
"        ~ ^ / ( ) _ ` '         ",
"          ] [ { } |  .          ",
"            ..X.o.O.            ",
"              +.@.              ",
"                                "
};
// arrow_up_blue.xpm 16x16
const unsigned char arrow_up_blue_alpha[]={
  0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0, 
  0,   0,   0,   0,   0,   0,   0,  95, 110,   0,   0,   0,   0,   0,   0,   0, 
  0,   0,   0,   0,   0,   0,  72, 250, 252,  85,   0,   0,   0,   0,   0,   0, 
  0,   0,   0,   0,   0,  51, 242, 255, 255, 247,  62,   0,   0,   0,   0,   0, 
  0,   0,   0,   0,  35, 232, 255, 255, 255, 255, 238,  44,   0,   0,   0,   0, 
  0,   0,   0,  21, 218, 255, 255, 255, 255, 255, 255, 226,  28,   0,   0,   0, 
  0,   0,  11, 200, 255, 255, 255, 255, 255, 255, 255, 255, 210,  16,   0,   0, 
  0,   4, 180, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 192,   7,   0, 
  0,   0,   0,   0,   0, 255, 255, 255, 255, 255, 255,   0,   0,   0,   0,   0, 
  0,   0,   0,   0,   0, 255, 255, 255, 255, 255, 255,   0,   0,   0,   0,   0, 
  0,   0,   0,   0,   0, 255, 255, 255, 255, 255, 255,   0,   0,   0,   0,   0, 
  0,   0,   0,   0,   0, 255, 255, 255, 255, 255, 255,   0,   0,   0,   0,   0, 
  0,   0,   0,   0,   0, 255, 255, 255, 255, 255, 255,   0,   0,   0,   0,   0, 
  0,   0,   0,   0,   0, 241, 244, 245, 243, 241, 239,   0,   0,   0,   0,   0, 
  0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0, 
  0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0, 
};
/* XPM */
const char *arrow_up_blue_xpm[] = {
/* columns rows colors chars-per-pixel */
"16 16 93 2",
"   c Black",
"n  c #2262AB",
"@  c #006BED",
"!  c #237ED9",
"#  c #006BF2",
"G  c #81BAF0",
"(  c #4B9EE8",
"/  c #1B67C2",
":  c #BFE1FF",
"{  c #0444A8",
"B  c #005CD7",
"2  c #005CDF",
"N  c #0050B8",
")  c #1F81DC",
"D  c #145AAC",
"I  c #73B2EC",
"T  c #2983D9",
">  c #7DBAF5",
"O  c #4998EA",
"z  c #3F8ADB",
"9  c #62A9EC",
"5  c #B6DAFD",
"h  c #004DD2",
"s  c #519DE5",
"t  c #B4DAFE",
"L  c #1057AD",
"C  c #8FC1F3",
"4  c #0768CF",
"<  c #79B7F5",
"a  c #549EE7",
"*  c #257DDA",
"J  c #398DDF",
"R  c #0E54A9",
",  c #72B3F4",
"%  c #C6E4FF",
";  c #1471D3",
"$  c #2881DE",
"i  c #61A7EB",
"m  c #115BB5",
"u  c #66ABEF",
"Q  c #2681D9",
"c  c #559FE8",
"3  c #0061EC",
"-  c #0061ED",
"K  c #358ADC",
"k  c #1C70CD",
"r  c #0666CD",
"`  c #1378D5",
"Y  c #2E86DD",
"[  c #054AAF",
"W  c #67A9E8",
"^  c #084EA6",
"q  c #0B61C7",
"f  c #065AC3",
" . c #003AA0",
"H  c #3B8FE1",
"8  c #65A9ED",
"y  c #94C7F8",
"v  c #4F9CE6",
"6  c #7EBAF5",
".  c #006FE6",
"_  c #197DDB",
"F  c #2773CB",
"}  c #0141A0",
"E  c #1D68C5",
"o  c #006FF1",
"&  c #9CCFFF",
"j  c #0060C2",
"|  c #013EA0",
"0  c #61A9EF",
"=  c #0066E9",
"7  c #6BAEEF",
"S  c #4191E0",
"w  c #0060DD",
"l  c #2373CE",
"+  c #509DEC",
"U  c #3088DD",
"M  c #0F5DBC",
"p  c #5AA2E9",
"A  c #4495E4",
"'  c #054CA7",
"~  c #1F7CD5",
"b  c #4996E0",
"1  c #156ED0",
"d  c #51A1EC",
"Z  c #4796E4",
"e  c #004EE0",
"V  c #2975CC",
"g  c #0048D5",
"P  c #226EC8",
"x  c #6DB0EE",
"X  c #006BE1",
"]  c #0143A8",
/* pixels */
"                                ",
"              . X               ",
"            o O + @             ",
"          # $ % & * =           ",
"        - ; : > , < 1 2         ",
"      3 4 5 6 7 8 9 0 q w       ",
"    e r t y u i p a s d f g     ",
"  h j k l z x c v b n m M N B   ",
"          V C Z A S D           ",
"          F G H J K L           ",
"          P I U Y T R           ",
"          E W Q ! ~ ^           ",
"          / ( ) _ ` '           ",
"          ] [ { } |  .          ",
"                                ",
"                                "
};


//////////////////////////////////////////////////////////////////////////////////////////////////
//
// End of XPM Images
//
//////////////////////////////////////////////////////////////////////////////////////////////////
// end fnb_resources.cpp  
//
// source file fnb_customize_dlg.cpp  
///////////////////////////////////////////////////////////////////////////

wxFNBCustomizeDialog::wxFNBCustomizeDialog( wxWindow* parent, signed int options, int id, wxString title, wxPoint pos, wxSize size, int style ) 
: wxDialog( parent, id, title, pos, size, style )
, m_options(options)
{
	wxBoxSizer* mainSizer;
	mainSizer = new wxBoxSizer( wxVERTICAL );
	SetSizer( mainSizer );

	mainSizer->Add( CreateOptionsPage(), 1, +wxEXPAND | wxALL, 5 );

	m_staticline2 = new wxStaticLine( this, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
	mainSizer->Add( m_staticline2, 0, +wxALL|wxEXPAND, 5 );

	wxBoxSizer* btnSizer;
	btnSizer = new wxBoxSizer( wxHORIZONTAL );

	m_close = new wxButton( this, wxID_ANY, wxT("&Close"), wxDefaultPosition, wxDefaultSize, 0 );
	btnSizer->Add( m_close, 0, wxALL, 5 );

	mainSizer->Add( btnSizer, 0, wxALIGN_CENTER, 5 );

	this->Layout();
	GetSizer()->Fit(this);

	ConnectEvents();
}

void wxFNBCustomizeDialog::ConnectEvents()
{
	m_close->Connect(wxID_ANY, wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler(wxFNBCustomizeDialog::OnClose), NULL, this);

	// Connect all checkbox & radiobox controls to the same handler
	if( m_styles ){
		m_styles->Connect(wxID_ANY, wxEVT_COMMAND_RADIOBOX_SELECTED, wxCommandEventHandler(wxFNBCustomizeDialog::OnStyle), NULL, this);
	}

	m_navigationStyle->Connect(wxID_ANY, wxEVT_COMMAND_RADIOBOX_SELECTED, wxCommandEventHandler(wxFNBCustomizeDialog::OnStyle), NULL, this);
	if( m_tabVPosition ){
		m_tabVPosition->Connect(wxID_ANY, wxEVT_COMMAND_RADIOBOX_SELECTED, wxCommandEventHandler(wxFNBCustomizeDialog::OnStyle), NULL, this);
	}

	m_tabBorder->Connect(wxID_ANY, wxEVT_COMMAND_CHECKBOX_CLICKED, wxCommandEventHandler(wxFNBCustomizeDialog::OnStyle), NULL, this);
	m_hideCloseButton->Connect(wxID_ANY, wxEVT_COMMAND_CHECKBOX_CLICKED, wxCommandEventHandler(wxFNBCustomizeDialog::OnStyle), NULL, this);
	m_mouseMiddleCloseTab->Connect(wxID_ANY, wxEVT_COMMAND_CHECKBOX_CLICKED, wxCommandEventHandler(wxFNBCustomizeDialog::OnStyle), NULL, this);
	m_xButtonOnTab->Connect(wxID_ANY, wxEVT_COMMAND_CHECKBOX_CLICKED, wxCommandEventHandler(wxFNBCustomizeDialog::OnStyle), NULL, this);
	m_dlbClickCloseTab->Connect(wxID_ANY, wxEVT_COMMAND_CHECKBOX_CLICKED, wxCommandEventHandler(wxFNBCustomizeDialog::OnStyle), NULL, this);
	m_smartTabbing->Connect(wxID_ANY, wxEVT_COMMAND_CHECKBOX_CLICKED, wxCommandEventHandler(wxFNBCustomizeDialog::OnStyle), NULL, this);

	if( m_allowDragAndDrop ){
		m_allowDragAndDrop->Connect(wxID_ANY, wxEVT_COMMAND_CHECKBOX_CLICKED, wxCommandEventHandler(wxFNBCustomizeDialog::OnStyle), NULL, this);
	}

	if( m_foreignDnD ){
		m_foreignDnD->Connect(wxID_ANY, wxEVT_COMMAND_CHECKBOX_CLICKED, wxCommandEventHandler(wxFNBCustomizeDialog::OnStyle), NULL, this);
	}

	m_gradient->Connect(wxID_ANY, wxEVT_COMMAND_CHECKBOX_CLICKED, wxCommandEventHandler(wxFNBCustomizeDialog::OnStyle), NULL, this);
	m_colorfulTab->Connect(wxID_ANY, wxEVT_COMMAND_CHECKBOX_CLICKED, wxCommandEventHandler(wxFNBCustomizeDialog::OnStyle), NULL, this);
}

wxPanel *wxFNBCustomizeDialog::CreateOptionsPage()
{
	wxPageContainer *pc = static_cast<wxPageContainer*>(GetParent());

	wxPanel *page = new wxPanel(this);
	wxBoxSizer* mainSizer;
	mainSizer = new wxBoxSizer( wxVERTICAL );
	page->SetSizer( mainSizer );

	wxString m_stylesChoices[] = { wxT("Default"), wxT("Visual Studio 8.0"), wxT("Visual Studio 7.10"), wxT("Fancy Tabs"), wxT("Firefox 2") };
	int m_stylesNChoices = sizeof( m_stylesChoices ) / sizeof( wxString );

	// Set the selected tabs' style
	int selection = 0;
	bool enableGrad = false, enableColorTab = false;

	if (pc->HasFlag(wxFNB_FF2) ){
		selection = 4;
		enableGrad = true; enableColorTab = false;
	} else if( pc->HasFlag(wxFNB_VC71) ){
		selection = 2;
		enableGrad = false; enableColorTab = false;
	}else if( pc->HasFlag(wxFNB_VC8) ){
		selection = 1;
		enableGrad = true; enableColorTab = true;
	}else if( pc->HasFlag(wxFNB_FANCY_TABS) ){
		selection = 3;
		enableGrad = false; enableColorTab = false;
	}else {
		selection = 0;
		enableGrad = false; enableColorTab = false;
	}

	// can we customize the tab's style?
	if( m_options & wxFNB_CUSTOM_TAB_LOOK ){
		m_styles = new wxRadioBox( page, wxID_ANY, wxT("Visual Style:"), wxDefaultPosition, wxDefaultSize, m_stylesNChoices, m_stylesChoices, 3, wxRA_SPECIFY_COLS );
		m_styles->SetSelection(selection);
		mainSizer->Add( m_styles, 0, +wxALL|wxEXPAND, 5 );
	}else{
		m_styles = NULL;
	}

	// can we customize the tab's orientation?
	if( m_options & wxFNB_CUSTOM_ORIENTATION ){
		wxString m_tabVPositionChoices[] = { wxT("Upper Tabs"), wxT("Bottom Tabs") };
		int m_tabVPositionNChoices = sizeof( m_tabVPositionChoices ) / sizeof( wxString );
		m_tabVPosition = new wxRadioBox( page, wxID_ANY, wxT("Tab Positioning:"), wxDefaultPosition, wxDefaultSize, m_tabVPositionNChoices, m_tabVPositionChoices, 2, wxRA_SPECIFY_COLS );
		m_tabVPosition->SetSelection(pc->HasFlag(wxFNB_BOTTOM) ? 1 : 0);
		mainSizer->Add( m_tabVPosition, 0, +wxALL|wxEXPAND, 5 );
	}else{
		m_tabVPosition = NULL;
	}

	// there is no harm in showing this always
	wxString navigationStyle [] = { wxT("Rotation Arrows"), wxT("Drop Down Tab List"), wxT("None") };
	int nChoices = sizeof( navigationStyle ) / sizeof( wxString );
	m_navigationStyle = new wxRadioBox( page, wxID_ANY, wxT("Navigation Style:"), wxDefaultPosition, wxDefaultSize, nChoices, navigationStyle, 3, wxRA_SPECIFY_COLS );

	if(pc->HasFlag(wxFNB_DROPDOWN_TABS_LIST)){
		m_navigationStyle->SetSelection(1);
	} else if(pc->HasFlag(wxFNB_NO_NAV_BUTTONS) && !pc->HasFlag(wxFNB_DROPDOWN_TABS_LIST)){
		m_navigationStyle->SetSelection(2);
	} else {
		m_navigationStyle->SetSelection(0);
	}

	mainSizer->Add( m_navigationStyle, 0, +wxALL|wxEXPAND, 5 );

	wxStaticBoxSizer* sbSizer2;
	sbSizer2 = new wxStaticBoxSizer( new wxStaticBox( page, -1, wxT("General:") ), wxVERTICAL );

	wxGridSizer* gSizer1;
	gSizer1 = new wxGridSizer( 3, 2, 0, 0 );

	m_tabBorder = new wxCheckBox( page, wxID_ANY, wxT("Draw Thin Border Around Tab Area"), wxDefaultPosition, wxDefaultSize, 0 );
	m_tabBorder->SetValue(pc->HasFlag(wxFNB_TABS_BORDER_SIMPLE));
	gSizer1->Add( m_tabBorder, 0, wxALL, 5 );

	// do we allow customizing close button options? ( in all forms: dclick, middle click, on tab and right side)
	m_hideCloseButton = new wxCheckBox( page, wxID_ANY, wxT("Hide Close Button"), wxDefaultPosition, wxDefaultSize, 0 );
	m_hideCloseButton->SetValue(pc->HasFlag(wxFNB_NO_X_BUTTON));
	m_hideCloseButton->Enable(m_options & wxFNB_CUSTOM_CLOSE_BUTTON ? true : false);
	gSizer1->Add( m_hideCloseButton, 0, wxALL, 5 );

	m_mouseMiddleCloseTab = new wxCheckBox( page, wxID_ANY, wxT("Mouse Middle Button Closes Tab"), wxDefaultPosition, wxDefaultSize, 0 );
	m_mouseMiddleCloseTab->SetValue(pc->HasFlag(wxFNB_MOUSE_MIDDLE_CLOSES_TABS));
	m_mouseMiddleCloseTab->Enable(m_options & wxFNB_CUSTOM_CLOSE_BUTTON ? true : false);
	gSizer1->Add( m_mouseMiddleCloseTab, 0, wxALL, 5 );

	m_xButtonOnTab = new wxCheckBox( page, wxID_ANY, wxT("Place Close Button On Active Tab"), wxDefaultPosition, wxDefaultSize, 0 );
	m_xButtonOnTab->SetValue(pc->HasFlag(wxFNB_X_ON_TAB));
	m_xButtonOnTab->Enable(m_options & wxFNB_CUSTOM_CLOSE_BUTTON ? true : false);
	gSizer1->Add( m_xButtonOnTab, 0, wxALL, 5 );

	m_dlbClickCloseTab = new wxCheckBox( page, wxID_ANY, wxT("Double Click Closes Tab"), wxDefaultPosition, wxDefaultSize, 0 );
	m_dlbClickCloseTab->SetValue(pc->HasFlag(wxFNB_DCLICK_CLOSES_TABS));
	m_dlbClickCloseTab->Enable(m_options & wxFNB_CUSTOM_CLOSE_BUTTON ? true : false);
	gSizer1->Add( m_dlbClickCloseTab, 0, wxALL, 5 );

	m_smartTabbing = new wxCheckBox( page, wxID_ANY, wxT("Enable Smart Tabbing"), wxDefaultPosition, wxDefaultSize, 0 );
	m_smartTabbing->SetValue(pc->HasFlag(wxFNB_SMART_TABS));
	gSizer1->Add( m_smartTabbing, 0, wxALL, 5 );

	sbSizer2->Add( gSizer1, 0, wxEXPAND, 5 );

	mainSizer->Add( sbSizer2, 0, +wxALL|wxEXPAND, 5 );

	if(m_options & wxFNB_CUSTOM_LOCAL_DRAG){
		wxStaticBoxSizer* sbSizer4;
		sbSizer4 = new wxStaticBoxSizer( new wxStaticBox( page, -1, wxT("Drag And Drop:") ), wxHORIZONTAL );
		m_allowDragAndDrop = new wxCheckBox( page, wxID_ANY, wxT("Enable Drag And Drop"), wxDefaultPosition, wxDefaultSize, 0 );
		m_allowDragAndDrop->SetValue(!pc->HasFlag(wxFNB_NODRAG));

		sbSizer4->Add( m_allowDragAndDrop, 0, wxALL, 5 );

		m_foreignDnD = new wxCheckBox( page, wxID_ANY, wxT("Allow Drag And Drop from other notebooks"), wxDefaultPosition, wxDefaultSize, 0 );
		m_foreignDnD->SetValue(pc->HasFlag(wxFNB_ALLOW_FOREIGN_DND));
		m_foreignDnD->Enable(m_allowDragAndDrop->IsChecked() && m_options & wxFNB_CUSTOM_FOREIGN_DRAG);
		sbSizer4->Add( m_foreignDnD, 0, wxALL, 5 );
		mainSizer->Add( sbSizer4, 0, +wxALL|wxEXPAND, 5 );

	}else{
		m_allowDragAndDrop = NULL;
		m_foreignDnD = NULL;
	}

	wxStaticBoxSizer* sbSizer5;
	sbSizer5 = new wxStaticBoxSizer( new wxStaticBox( page, -1, wxT("Effects:") ), wxHORIZONTAL );

	m_gradient = new wxCheckBox( page, wxID_ANY, wxT("Use Gradient painting for tabs area"), wxDefaultPosition, wxDefaultSize, 0 );
	m_gradient->SetValue(pc->HasFlag(wxFNB_BACKGROUND_GRADIENT));
	sbSizer5->Add( m_gradient, 0, wxALL, 5 );

	m_colorfulTab = new wxCheckBox( page, wxID_ANY, wxT("Set Random Colour for Tabs"), wxDefaultPosition, wxDefaultSize, 0 );
	m_colorfulTab->SetValue(pc->HasFlag(wxFNB_COLORFUL_TABS));
	sbSizer5->Add( m_colorfulTab, 0, wxALL, 5 );

	mainSizer->Add( sbSizer5, 0, +wxALL|wxEXPAND, 5 );
	m_colorfulTab->Enable(enableColorTab);
	m_gradient->Enable(enableGrad);
	page->Layout();
	return page;
}

//---------------------------------------------------------
// Event handlers
//---------------------------------------------------------

void wxFNBCustomizeDialog::OnClose(wxCommandEvent &event)
{
	wxUnusedVar(event);
	EndModal(wxID_OK);
}

void wxFNBCustomizeDialog::OnStyle(wxCommandEvent &event)
{
	wxObject *obj = event.GetEventObject();
	wxPageContainer *pc = static_cast<wxPageContainer*>(GetParent());

	wxFlatNotebook *bookWin = static_cast<wxFlatNotebook*>( pc->GetParent() );
	signed int style = bookWin->GetWindowStyleFlag();

	// Handle tab style
	if( obj == m_styles ){
		style &= ~(wxFNB_VC71);
		style &= ~(wxFNB_VC8);
		style &= ~(wxFNB_FF2);
		style &= ~(wxFNB_FANCY_TABS);

		if(event.GetSelection() == 1){	// vc8
			// remove bottom flag if exist
			style |= wxFNB_VC8;
			m_gradient->Enable(true);
			m_colorfulTab->Enable(true);
		} else if(event.GetSelection() == 2){	//vc71
			style |= wxFNB_VC71;
			m_gradient->Enable(false);
			m_colorfulTab->Enable(false);
		} else if(event.GetSelection() == 3){	// fancy
			style |= wxFNB_FANCY_TABS;
			m_gradient->Enable(false);
			m_colorfulTab->Enable(false);
		} else if(event.GetSelection() == 4){	// ff2
			style |= wxFNB_FF2;
			m_gradient->Enable(true);
			m_colorfulTab->Enable(false);
		} else {
			// by default this two options are not available
			m_gradient->Enable(false);
			m_colorfulTab->Enable(false);
		}
	}

	// Handle tab postioninig
	if( obj == m_tabVPosition ){
		if(event.GetSelection() == 0){	// Top
			// remove bottom flag if exist
			style &= ~(wxFNB_BOTTOM);
		} else {
			style |= wxFNB_BOTTOM;
		}
	}

	// Handle navigation style
	if( obj == m_navigationStyle ){
		if(event.GetSelection() == 0){	// Arrows
			style &= ~wxFNB_DROPDOWN_TABS_LIST;
			style &= ~wxFNB_NO_NAV_BUTTONS;
		} else if(event.GetSelection() == 1){ // list
			style |= wxFNB_NO_NAV_BUTTONS;
			style |= wxFNB_DROPDOWN_TABS_LIST;
		} else {
			// none
			style |= wxFNB_NO_NAV_BUTTONS;
			style &= ~wxFNB_DROPDOWN_TABS_LIST;
		}
	}

	// Simple tab border around tab area
	if(obj == m_tabBorder){
		if(event.IsChecked()){
			style |= wxFNB_TABS_BORDER_SIMPLE;
		} else {
			style &= ~(wxFNB_TABS_BORDER_SIMPLE);
		}
	}

	// Hide close button
	if(obj == m_hideCloseButton){
		if(event.IsChecked()){
			style |= wxFNB_NO_X_BUTTON;
		} else {
			style &= ~(wxFNB_NO_X_BUTTON);
		}
	}

	if(obj == m_mouseMiddleCloseTab){
		if(event.IsChecked()){
			style |= wxFNB_MOUSE_MIDDLE_CLOSES_TABS;
		} else {
			style &= ~(wxFNB_MOUSE_MIDDLE_CLOSES_TABS);
		}
	}

	if(obj == m_xButtonOnTab){
		if(event.IsChecked()){
			style |= wxFNB_X_ON_TAB;
		} else {
			style &= ~(wxFNB_X_ON_TAB);
		}
	}

	if(obj == m_dlbClickCloseTab){
		if(event.IsChecked()){
			style |= wxFNB_DCLICK_CLOSES_TABS;
		} else {
			style &= ~(wxFNB_DCLICK_CLOSES_TABS);
		}
	}

	if(obj == m_smartTabbing){
		if(event.IsChecked()){
			style |= wxFNB_SMART_TABS;
		} else {
			style &= ~(wxFNB_SMART_TABS);
		}
	}
	
	if(obj == m_allowDragAndDrop){
		if(event.IsChecked()){
			m_foreignDnD->Enable(m_options & wxFNB_CUSTOM_FOREIGN_DRAG ? true : false);
			style &= ~wxFNB_NODRAG;
		} else {
			m_foreignDnD->Enable(false);
			style |= wxFNB_NODRAG;
		}
	}

	if(obj == m_foreignDnD){
		if(event.IsChecked()){
			style |= wxFNB_ALLOW_FOREIGN_DND;
		} else {
			style &= ~wxFNB_ALLOW_FOREIGN_DND;
		}
	}

	if(obj == m_gradient){
		if(event.IsChecked()){
			style |= wxFNB_BACKGROUND_GRADIENT;
		} else {
			style &= ~wxFNB_BACKGROUND_GRADIENT;
		}
	}

	if(obj == m_colorfulTab){
		if(event.IsChecked()){
			style |= wxFNB_COLORFUL_TABS;
		} else {
			style &= ~wxFNB_COLORFUL_TABS;
		}
	}

	bookWin->SetWindowStyleFlag(style);
	bookWin->Refresh();
}
// end fnb_customize_dlg.cpp  
//

//
// source file renderer.cpp
#ifdef DEVELOPMENT
# define FNB_LOG_MSG( msg ) { wxString logmsg; logmsg << msg; wxLogMessage( logmsg ); }
#else
# define FNB_LOG_MSG( msg ) { wxString logmsg; logmsg << msg; }
#endif

//-----------------------------------------------------------------------------
// Util functions
//-----------------------------------------------------------------------------

static void DrawButton(wxDC& dc, 
			const wxRect& rect, 
			const bool &focus, 
			const bool &upperTabs)
{
	// Define the rounded rectangle base on the given rect
	// we need an array of 9 points for it
  //	wxPoint regPts[9];

	// Define the middle points
	wxPoint leftPt, rightPt;
	if( focus ){
		if( upperTabs ){
			leftPt = wxPoint(rect.x, rect.y + (rect.height / 10)*8 );
			rightPt = wxPoint(rect.x + rect.width - 2, rect.y + (rect.height / 10)*8);
		} else {
			leftPt = wxPoint(rect.x, rect.y + (rect.height / 10)*5 );
			rightPt = wxPoint(rect.x + rect.width - 2, rect.y + (rect.height / 10)*5);
		}
	} else {
		leftPt = wxPoint(rect.x, rect.y + (rect.height / 2) );
		rightPt = wxPoint(rect.x + rect.width - 2, rect.y + (rect.height / 2));
	}

	// Define the top region
	wxRect top(rect.GetLeftTop(), rightPt);
	wxRect bottom(leftPt, rect.GetBottomRight());

	wxColour topStartColor(wxT("WHITE"));

	if( !focus ){
		topStartColor = wxFNBRenderer::LightColour(wxSystemSettings::GetColour(wxSYS_COLOUR_3DFACE), 50);
	}

	wxColour topEndColor( wxSystemSettings::GetColour(wxSYS_COLOUR_3DFACE));
	wxColour bottomStartColor(topEndColor);
	wxColour bottomEndColor(topEndColor);

	// Incase we use bottom tabs, switch the colors
	if( upperTabs ){
		if( focus ){
			wxFNBRenderer::PaintStraightGradientBox(dc, top, topStartColor, topEndColor);
			wxFNBRenderer::PaintStraightGradientBox(dc, bottom, bottomStartColor, bottomEndColor);
		} else {
			wxFNBRenderer::PaintStraightGradientBox(dc, top, topEndColor , topStartColor);
			wxFNBRenderer::PaintStraightGradientBox(dc, bottom, bottomStartColor, bottomEndColor);
		}
	} else {
		if( focus ){
			wxFNBRenderer::PaintStraightGradientBox(dc, bottom, topEndColor, bottomEndColor);
			wxFNBRenderer::PaintStraightGradientBox(dc, top,topStartColor,  topStartColor);
		} else {
			wxFNBRenderer::PaintStraightGradientBox(dc, bottom, bottomStartColor, bottomEndColor);
			wxFNBRenderer::PaintStraightGradientBox(dc, top, topEndColor, topStartColor);
		}
	}
	
	dc.SetBrush( *wxTRANSPARENT_BRUSH );
}

wxFNBRenderer::wxFNBRenderer()
: m_tabXBgBmp(16, 16)
, m_xBgBmp(16, 14)
, m_leftBgBmp(16, 14)
, m_rightBgBmp(16, 14),
  m_asset_0(0), // left user area width  139715 VG
  m_asset_1(0), // right user area width  139715 VG
  m_asset_2(0), // < button width
  m_asset_3(0), // > button width
  m_asset_4(0), // x close button width
  m_asset_5(0)  // dropdown button width
{
}

wxFNBRenderer::~wxFNBRenderer()
{
}

// service to set asset widths 139715 VG
void wxFNBRenderer::SetAssetWidth ( int asset, int width )  // VG
{
  if (asset == FNRA_USER1 ) m_asset_0 = width; 
  else if (asset == FNRA_USER2 ) m_asset_1 = width; 
  else if (asset == FNRA_LEFT ) m_asset_2 = width; 
  else if (asset == FNRA_RIGHT ) m_asset_3 = width; 
  else if (asset == FNRA_CLOSE ) m_asset_4 = width; 
  else if (asset == FNRA_MENU ) m_asset_5 = width; 
}

// service to use asset width array 139715 VG
int wxFNBRenderer::GetAssetPos (int asset, wxWindow *pageContainer)   
{
  wxPageContainer *pc = static_cast<wxPageContainer*>( pageContainer );
  signed int style = pc->GetParent()->GetWindowStyleFlag();
  //wxRect rect = pc->GetClientRect(); // is this the entire width of the area?
  
  if (asset == FNRA_MENU) return m_asset_5;
  else if (asset == FNRA_CLOSE) return m_asset_4 + m_asset_5; 
  else if (asset == FNRA_RIGHT) return m_asset_3 + m_asset_4 + m_asset_5; 
  else if (asset == FNRA_LEFT) return m_asset_2 + m_asset_3 + m_asset_4 + m_asset_5; 
  else if (asset == FNRA_USER2) return m_asset_1 + m_asset_2 + m_asset_3 + m_asset_4 + m_asset_5;
  else if (asset == FNRA_USER1) return m_asset_0 + m_asset_1 + m_asset_2 + m_asset_3 + m_asset_4 + m_asset_5;
  return 0;
}

#ifdef UNUSED_IDE_LIB_CODE
// service to use asset width array 139715 VG
int wxFNBRenderer::GetAssetWidth ( int asset ) 
{
  if (asset == FNRA_USER1)      return m_asset_0; 
  else if (asset == FNRA_USER2) return m_asset_1; 
  else if (asset == FNRA_LEFT) return m_asset_2; 
  else if (asset == FNRA_RIGHT) return m_asset_3; 
  else if (asset == FNRA_CLOSE) return m_asset_4; 
  else if (asset == FNRA_MENU) return m_asset_5; 
  return 0;
}
#endif // UNUSED_IDE_LIB_CODE

int wxFNBRenderer::GetUser1AreaPos(wxWindow* pageContainer)  // 139715 VG
{
  wxPageContainer *pc = static_cast<wxPageContainer*>( pageContainer );
  signed int style = pc->GetParent()->GetWindowStyleFlag();
  wxRect rect = pc->GetClientRect();
  int clientWidth = rect.width;
  
  //     printf ( "GetUserAreaPos() = %d as %d of cw%d\n", GetAssetPos( FNRA_USER, pc), clientWidth - GetAssetPos( FNRA_USER, pc), clientWidth );
  return clientWidth - GetAssetPos( FNRA_USER1, pc);  // VG 
}

int wxFNBRenderer::GetUser2AreaPos(wxWindow* pageContainer)  // 139715 VG
{
  wxPageContainer *pc = static_cast<wxPageContainer*>( pageContainer );
  signed int style = pc->GetParent()->GetWindowStyleFlag();
  wxRect rect = pc->GetClientRect();
  int clientWidth = rect.width;
  
  //     printf ( "GetUserAreaPos() = %d as %d of cw%d\n", GetAssetPos( FNRA_USER, pc), clientWidth - GetAssetPos( FNRA_USER, pc), clientWidth );
  return clientWidth - GetAssetPos( FNRA_USER2, pc);  // VG 
}

int wxFNBRenderer::GetLeftButtonPos(wxWindow* pageContainer)
{
  wxPageContainer *pc = static_cast<wxPageContainer*>( pageContainer );
  signed int style = pc->GetParent()->GetWindowStyleFlag();
  wxRect rect = pc->GetClientRect();
  int clientWidth = rect.width;
  // 	printf ( "GetLeftButtonPos() = %d as %d of cw%d\n", GetAssetPos( FNRA_LEFT, pc), clientWidth - GetAssetPos(FNRA_LEFT , pc), clientWidth);
  return clientWidth - GetAssetPos(FNRA_LEFT, pc);  // VG 
}

int wxFNBRenderer::GetRightButtonPos(wxWindow* pageContainer)
{
  wxPageContainer *pc = static_cast<wxPageContainer*>( pageContainer );
  signed int style = pc->GetParent()->GetWindowStyleFlag();
  wxRect rect = pc->GetClientRect();
  int clientWidth = rect.width;
  
  // 	printf ( "GetRightButtonPos() = %d as %d of cw%d\n", GetAssetPos( FNRA_RIGHT, pc), clientWidth - GetAssetPos( FNRA_RIGHT, pc), clientWidth );
  return clientWidth - GetAssetPos(FNRA_RIGHT, pc);  // VG   
}

int wxFNBRenderer::GetDropArrowButtonPos(wxWindow *pageContainer)
{
  wxPageContainer *pc = static_cast<wxPageContainer*>( pageContainer );
  wxRect rect = pc->GetClientRect();
  int clientWidth = rect.width;
  
  //  printf ( "GetDropArrowButtonPos() = %d as %d of cw%d\n", GetAssetPos( FNRA_MENU, pc), clientWidth - GetAssetPos( FNRA_MENU, pc), clientWidth );
  return clientWidth - GetAssetPos(FNRA_MENU, pc);  // VG 
}

int wxFNBRenderer::GetXPos(wxWindow* pageContainer)
{
  wxPageContainer *pc = static_cast<wxPageContainer*>( pageContainer );
  signed int style = pc->GetParent()->GetWindowStyleFlag();
  wxRect rect = pc->GetClientRect();
  int clientWidth = rect.width;
  
  //  printf ( "GetXPos() = %d as %d of cw%d\n", GetAssetPos( FNRA_CLOSE, pc), clientWidth - GetAssetPos( FNRA_CLOSE, pc), clientWidth );
  return clientWidth - GetAssetPos(FNRA_CLOSE, pc);  // VG 
}

#define USERTEXTPLUS 20 

int wxFNBRenderer::GetButtonsAreaLength(wxWindow* pageContainer)
{
  wxPageContainer *pc = static_cast<wxPageContainer*>( pageContainer );
  signed int style = pc->GetParent()->GetWindowStyleFlag();
  
  // add up all the assets in this area:
  
  if (style & wxFNB_VG_USER1_AREA ) 
    {
      // get the string width in the current font
      wxMemoryDC mdc;
      
      int ww=0, hh=0;
      mdc.GetTextExtent( pc->GetUser1String(), &ww, &hh);
      
      SetAssetWidth ( FNRA_USER1, ww + USERTEXTPLUS );  // give the text some margin, 20 pixels 
    }
  else SetAssetWidth (FNRA_USER1, 0);

  if (style & wxFNB_VG_USER2_AREA ) 
    {
      // get the string width in the current font
      wxMemoryDC mdc;
      int ww=0, hh=0;
      mdc.GetTextExtent( pc->GetUser2String(), &ww, &hh);
      
      SetAssetWidth ( FNRA_USER2, ww + USERTEXTPLUS );  // give the text some margin, 20 pixels 
    }
  else SetAssetWidth (FNRA_USER2, 0);
  
  if (style & wxFNB_NO_NAV_BUTTONS )
    {
      SetAssetWidth (FNRA_LEFT, 0);
      SetAssetWidth (FNRA_RIGHT, 0);
    }
  else
    {
      SetAssetWidth (FNRA_LEFT, 22);
      SetAssetWidth (FNRA_RIGHT, 22);
    }
  
  if (style & wxFNB_DROPDOWN_TABS_LIST) SetAssetWidth (FNRA_MENU, 22);
  else SetAssetWidth (FNRA_MENU, 0);
  
  if (style & wxFNB_NO_X_BUTTON ) SetAssetWidth (FNRA_CLOSE, 0);
  else SetAssetWidth (FNRA_CLOSE, 22);
  
  
  //  printf ( "GetButtonsAreaLength() = %d as %d,%d,%d,%d,%d\n",
  // 	  m_asset_0 + m_asset_1 + m_asset_2 + m_asset_3 + m_asset_4,
  // 	  m_asset_0,m_asset_1,m_asset_2,m_asset_3,m_asset_4 
  //   );
  
  return m_asset_0 + m_asset_1 + m_asset_2 + m_asset_3 + m_asset_4 + m_asset_5; // get the largest size 
}

void wxFNBRenderer::DrawLeftArrow(wxWindow* pageContainer, wxDC& dc)
{
	wxPageContainer *pc = static_cast<wxPageContainer*>( pageContainer );
	signed int style = pc->GetParent()->GetWindowStyleFlag();
	if(style & wxFNB_NO_NAV_BUTTONS)
		return;

	// Make sure that there are pages in the container
	if(pc->GetPageInfoVector().empty())
		return;

	// Set the bitmap according to the button status
	wxBitmap arrowBmp;
	switch(pc->m_nLeftButtonStatus)
	{
	case wxFNB_BTN_HOVER:
		arrowBmp = wxBitmap(left_arrow_hilite_xpm);
		break;
	case wxFNB_BTN_PRESSED:
		arrowBmp = wxBitmap(left_arrow_pressed_xpm);
		break;
	case wxFNB_BTN_NONE:
	default:
		arrowBmp = wxBitmap(left_arrow_xpm);
		break;
	}

	if(pc->m_nFrom == 0)
	{
		// Handle disabled arrow
		arrowBmp = wxBitmap(left_arrow_disabled_xpm);
	}

	arrowBmp.SetMask(new wxMask(arrowBmp, MASK_COLOR));

	// Erase old bitmap
	int posx = GetLeftButtonPos( pc );
	dc.DrawBitmap(m_leftBgBmp, posx, 6);

	// Draw the new bitmap
	dc.DrawBitmap(arrowBmp, posx, 6, true);
}

void wxFNBRenderer::DrawRightArrow(wxWindow* pageContainer, wxDC& dc)
{
	wxPageContainer *pc = static_cast<wxPageContainer*>( pageContainer );
	signed int style = pc->GetParent()->GetWindowStyleFlag();
	if(style & wxFNB_NO_NAV_BUTTONS)
		return;

	// Make sure that there are pages in the container
	if(pc->GetPageInfoVector().empty())
		return;

	// Set the bitmap according to the button status
	wxBitmap arrowBmp;
	switch(pc->m_nRightButtonStatus)
	{
	case wxFNB_BTN_HOVER:
		arrowBmp = wxBitmap(right_arrow_hilite_xpm);
		break;
	case wxFNB_BTN_PRESSED:
		arrowBmp = wxBitmap(right_arrow_pressed_xpm);
		break;
	case wxFNB_BTN_NONE:
	default:
		arrowBmp = wxBitmap(right_arrow_xpm);
		break;
	}


	// Check if the right most tab is visible, if it is
	// don't rotate right anymore
	if(pc->GetPageInfoVector()[pc->GetPageInfoVector().GetCount()-1].GetPosition() != wxPoint(-1, -1))
	{
		arrowBmp = wxBitmap(right_arrow_disabled_xpm);
	}

	arrowBmp.SetMask(new wxMask(arrowBmp, MASK_COLOR));

	// erase old bitmap
	int posx = GetRightButtonPos( pc ) ;
	dc.DrawBitmap(m_rightBgBmp, posx, 6);

	// Draw the new bitmap
	dc.DrawBitmap(arrowBmp, posx, 6, true);
}

void wxFNBRenderer::DrawDropDownArrow(wxWindow* pageContainer, wxDC& dc)
{
	wxPageContainer *pc = static_cast<wxPageContainer*>( pageContainer );
	// Check if this style is enabled
	signed int style = pc->GetParent()->GetWindowStyleFlag();
	if(! (style & wxFNB_DROPDOWN_TABS_LIST) )
		return;

	// Make sure that there are pages in the container
	if(pc->GetPageInfoVector().empty())
		return;

	// Set the bitmap according to the button status
	wxBitmap xbmp;
	
	switch(pc->m_nArrowDownButtonStatus)
	{
	case wxFNB_BTN_HOVER:
		xbmp = wxBitmap(down_arrow_hilite_xpm);
		break;
	case wxFNB_BTN_PRESSED:
		xbmp = wxBitmap(down_arrow_pressed_xpm);
		break;
	case wxFNB_BTN_NONE:
	default:
		xbmp = wxBitmap(down_arrow_xpm);
		break;
	}

	xbmp.SetMask(new wxMask(xbmp, MASK_COLOR));
	// erase old bitmap
	int posx = GetDropArrowButtonPos( pc );
	dc.DrawBitmap(m_rightBgBmp, posx, 6);

	// Draw the new bitmap
	dc.DrawBitmap(xbmp, posx, 6, true);
}

void wxFNBRenderer::DrawX(wxWindow* pageContainer, wxDC& dc)
{
	wxPageContainer *pc = static_cast<wxPageContainer*>( pageContainer );
	// Check if this style is enabled
	signed int style = pc->GetParent()->GetWindowStyleFlag();
	if(style & wxFNB_NO_X_BUTTON)
		return;

	// Make sure that there are pages in the container
	if(pc->GetPageInfoVector().empty())
		return;

	// Set the bitmap according to the button status
	wxBitmap xbmp;
	switch(pc->m_nXButtonStatus)
	{
	case wxFNB_BTN_HOVER:
		xbmp = wxBitmap(x_button_hilite_xpm);
		break;
	case wxFNB_BTN_PRESSED:
		xbmp = wxBitmap(x_button_pressed_xpm);
		break;
	case wxFNB_BTN_NONE:
	default:
		xbmp = wxBitmap(x_button_xpm);
		break;
	}

	xbmp.SetMask(new wxMask(xbmp, MASK_COLOR));
	// erase old bitmap
	int posx = GetXPos( pc );
	dc.DrawBitmap(m_xBgBmp, posx, 6);

	// Draw the new bitmap
	dc.DrawBitmap(xbmp, posx, 6, true);
}

/// draws user area text, with custom width, and colors 139715 VG
void wxFNBRenderer::DrawUser1Area(wxWindow* pageContainer, wxDC& dc)
{
    wxPageContainer *pc = static_cast<wxPageContainer*>( pageContainer );
    // Check if this style is enabled
    signed int style = pc->GetParent()->GetWindowStyleFlag();
    if ( !(style & wxFNB_VG_USER1_AREA) )
        return;
  
    wxRect rect = pc->GetClientRect();
    
     //  starting position
    int posx = GetUser1AreaPos( pc );

    wxFont normalFont = wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT);
    wxFont oldFont = dc.GetFont();
    dc.SetFont(normalFont);

 
    // compute width with current font
    int width=0, height=0; 
    dc.GetTextExtent( pc->GetUser1String(), &width, &height);

    // printf ( "DrawUserArea() pos = %d, text = w%d x h%d\n", posx, width, height );
 
    wxPen savedPen = dc.GetPen();
    wxBrush savedBrush = dc.GetBrush();

    // set bg color from pageContainer  
    wxPen pen ( pc->GetUser1Background() );
    dc.SetPen(pen);
    
    wxBrush brush ( pc->GetUser1Background() );
    dc.SetBrush(brush);
    
    // draw rectangle, rounded if necessary
    dc.DrawRectangle( posx, 6, width + USERTEXTPLUS, rect.height-9 );
     
    // set fg color from pageContainer 
    pen.SetColour ( pc->GetUser1Foreground() );
    // Draw the string from pageContainer 
    dc.DrawText( pc->GetUser1String(), posx+10, 9 );

    /// Restore the pen and brush
    dc.SetPen( savedPen );
    dc.SetBrush( savedBrush );
    dc.SetFont(oldFont);
}

/// draws user area text, with custom width, and colors 139715 VG
void wxFNBRenderer::DrawUser2Area(wxWindow* pageContainer, wxDC& dc)
{
    wxPageContainer *pc = static_cast<wxPageContainer*>( pageContainer );
    // Check if this style is enabled
    signed int style = pc->GetParent()->GetWindowStyleFlag();
    if ( !(style & wxFNB_VG_USER2_AREA) )
        return;
  
    wxRect rect = pc->GetClientRect();
    
     //  starting position
    int posx = GetUser2AreaPos( pc );

    wxFont normalFont = wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT);
    wxFont oldFont = dc.GetFont();
    dc.SetFont(normalFont);

 
    // compute width with current font
    int width=0, height=0; 
    dc.GetTextExtent( pc->GetUser2String(), &width, &height);

    // printf ( "DrawUserArea() pos = %d, text = w%d x h%d\n", posx, width, height );
 
    wxPen savedPen = dc.GetPen();
    wxBrush savedBrush = dc.GetBrush();

    // set bg color from pageContainer  
    wxPen pen ( pc->GetUser2Background() );
    dc.SetPen(pen);
    
    wxBrush brush ( pc->GetUser2Background() );
    dc.SetBrush(brush);
    
    // draw rectangle, rounded if necessary
    dc.DrawRectangle( posx, 6, width + USERTEXTPLUS, rect.height-9 );
     
    // set fg color from pageContainer 
    pen.SetColour ( pc->GetUser2Foreground() );
    // Draw the string from pageContainer 
    dc.DrawText( pc->GetUser2String(), posx+10, 9 );

    /// Restore the pen and brush
    dc.SetPen( savedPen );
    dc.SetBrush( savedBrush );
    dc.SetFont(oldFont);
}


void wxFNBRenderer::PaintStraightGradientBox(wxDC& dc, const wxRect& rect, const wxColour& startColor, const wxColour& endColor, bool  vertical)
{
	int rd, gd, bd, high = 0;
	rd = endColor.Red() - startColor.Red();
	gd = endColor.Green() - startColor.Green();
	bd = endColor.Blue() - startColor.Blue();

	/// Save the current pen and brush
	wxPen savedPen = dc.GetPen();
	wxBrush savedBrush = dc.GetBrush();

	if ( vertical )
		high = rect.GetHeight()-1;
	else
		high = rect.GetWidth()-1;

	if( high < 1 )
		return;

	for (int i = 0; i <= high; ++i)
	{
		int r = startColor.Red() +  ((i*rd*100)/high)/100;
		int g = startColor.Green() + ((i*gd*100)/high)/100;
		int b = startColor.Blue() + ((i*bd*100)/high)/100;

		wxPen p(wxColor(r, g, b));
		dc.SetPen(p);

		if ( vertical )
			dc.DrawLine(rect.x, rect.y+i, rect.x+rect.width, rect.y+i);
		else
			dc.DrawLine(rect.x+i, rect.y, rect.x+i, rect.y+rect.height);
	}

	/// Restore the pen and brush
	dc.SetPen( savedPen );
	dc.SetBrush( savedBrush );
}

void wxFNBRenderer::DrawTabX(wxWindow* pageContainer, wxDC& dc, const wxRect& rect, const int& tabIdx, const int btnStatus)
{
	wxPageContainer *pc = static_cast<wxPageContainer*>( pageContainer );

	if(!pc->HasFlag(wxFNB_X_ON_TAB))
	  return;
	
	// We draw the 'x' on the active tab only
	// FOR NOW eranif...
	if(tabIdx != pc->GetSelection() || tabIdx < 0)
	  return;
	
	// Set the bitmap according to the button status
	wxBitmap xBmp;
	switch(btnStatus)
	{
	case wxFNB_BTN_HOVER:
		xBmp = wxBitmap(x_button_xpm);
		break;
	case wxFNB_BTN_PRESSED:
		xBmp = wxBitmap(tab_x_button_pressed_xpm);
		break;
	case wxFNB_BTN_NONE:
	default:
		xBmp = wxBitmap(x_button_xpm);
		break;
	}

	/// Set the masking
	xBmp.SetMask(new wxMask(xBmp, MASK_COLOR));

	// erase old button
	dc.DrawBitmap(m_tabXBgBmp, rect.x, rect.y);

	// Draw the new bitmap
	dc.DrawBitmap(xBmp, rect.x, rect.y, true);

	// Update the vectpr
	wxRect rr(rect.x, rect.y, 14, 13);
	pc->GetPageInfoVector()[tabIdx].SetXRect( rr );
}

void wxFNBRenderer::GetBitmap(wxDC &dc, const wxRect &rect, wxBitmap &bmp)
{
	wxMemoryDC mem_dc;
	mem_dc.SelectObject(bmp);
	mem_dc.Blit(0, 0, rect.width, rect.height, &dc, rect.x, rect.y);
	mem_dc.SelectObject(wxNullBitmap);
}

wxColor wxFNBRenderer::RandomColor()
{
	int r, g, b;
	r = LTXC::Cosmos::rand_r() % 256; // Random value betweem 0-255
	g = LTXC::Cosmos::rand_r() % 256; // Random value betweem 0-255
	b = LTXC::Cosmos::rand_r() % 256; // Random value betweem 0-255
	return wxColor(r, g, b);
}

wxColor wxFNBRenderer::LightColour(const wxColour& color, int percent)
{
	int rd, gd, bd, high = 0;
	wxColor end_color = wxT("WHITE");
	rd = end_color.Red() - color.Red();
	gd = end_color.Green() - color.Green();
	bd = end_color.Blue() - color.Blue();
	high = 100;

	// We take the percent way of the color from color --> white
	int i = percent;
	int r = color.Red() +  ((i*rd*100)/high)/100;
	int g = color.Green() + ((i*gd*100)/high)/100;
	int b = color.Blue() + ((i*bd*100)/high)/100;
	return wxColor(r, g, b);
}

void wxFNBRenderer::DrawTabsLine(wxWindow* pageContainer, wxDC& dc, wxCoord selTabX1, wxCoord selTabX2)
{
	wxPageContainer *pc = static_cast<wxPageContainer*>( pageContainer );
	wxRect clntRect = pc->GetClientRect();
	wxRect clientRect, clientRect2, clientRect3;
	clientRect3 = wxRect(0, 0, clntRect.width, clntRect.height);

	if( pc->HasFlag(wxFNB_FF2) ){
		wxColour fillColor;
		if( !pc->HasFlag(wxFNB_BOTTOM) ){
			fillColor = wxSystemSettings::GetColour(wxSYS_COLOUR_3DFACE);
		} else {
			fillColor = wxColor(wxT("WHITE"));
		}

		dc.SetPen( wxPen(fillColor) );
		if(pc->HasFlag(wxFNB_BOTTOM)){

			dc.DrawLine(1, 0, clntRect.width-1, 0);
			dc.DrawLine(1, 1, clntRect.width-1, 1);

			dc.SetPen(wxPen(wxSystemSettings::GetColour(wxSYS_COLOUR_BTNSHADOW)));
			dc.DrawLine(1, 2, clntRect.width-1, 2);

			dc.SetPen(wxPen(fillColor));
			dc.DrawLine(selTabX1 + 2, 2, selTabX2 - 1, 2);
		} else {

			dc.DrawLine(1, clntRect.height, clntRect.width-1, clntRect.height);
			dc.DrawLine(1, clntRect.height-1, clntRect.width-1, clntRect.height-1);

			dc.SetPen(wxPen(wxSystemSettings::GetColour(wxSYS_COLOUR_BTNSHADOW)));
			dc.DrawLine(1, clntRect.height-2, clntRect.width-1, clntRect.height-2);

			dc.SetPen(wxPen(wxSystemSettings::GetColour(wxSYS_COLOUR_3DFACE)));
			dc.DrawLine(selTabX1 + 2, clntRect.height-2, selTabX2-1, clntRect.height-2);
		}
	} else {
		if(pc->HasFlag(wxFNB_BOTTOM))
		{
			clientRect = wxRect(0, 2, clntRect.width, clntRect.height - 2);
			clientRect2 = wxRect(0, 1, clntRect.width, clntRect.height - 1);
		}
		else
		{
			clientRect = wxRect(0, 0, clntRect.width, clntRect.height - 2);
			clientRect2 = wxRect(0, 0, clntRect.width, clntRect.height - 1);
		}

		dc.SetBrush(*wxTRANSPARENT_BRUSH);
		dc.SetPen( wxPen(pc->GetSingleLineBorderColor()) );
		dc.DrawRectangle(clientRect2);
		dc.DrawRectangle(clientRect3);

		dc.SetPen(wxPen(wxSystemSettings::GetColour(wxSYS_COLOUR_BTNSHADOW)));
		dc.DrawRectangle(clientRect);

		if( !pc->HasFlag(wxFNB_TABS_BORDER_SIMPLE) )
		{
			dc.SetPen(wxPen( pc->HasFlag( wxFNB_VC71) ? wxColour(247, 243, 233) : pc->m_tabAreaColor));
			dc.DrawLine(0, 0, 0, clientRect.height+1);
			if(pc->HasFlag(wxFNB_BOTTOM))
			{
				dc.DrawLine(0, clientRect.height+1, clientRect.width, clientRect.height+1);
			}
			else
				dc.DrawLine(0, 0, clientRect.width, 0);
			dc.DrawLine(clientRect.width - 1, 0, clientRect.width - 1, clientRect.height+1);
		}
	}
}

int wxFNBRenderer::CalcTabWidth(wxWindow *pageContainer, int tabIdx, int tabHeight)
{
	wxPageContainer *pc = static_cast<wxPageContainer*>( pageContainer );
	int tabWidth, shapePoints(0), width, pom;
	wxMemoryDC dc;

	// bitmap must be set before it can be used for anything
	wxBitmap bmp(10, 10);
	dc.SelectObject(bmp);

	wxFont normalFont = wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT);
	wxFont boldFont(normalFont);
	boldFont.SetWeight(wxFONTWEIGHT_BOLD);

	if( pc->IsDefaultTabs() )
		shapePoints = (int)(tabHeight*tan((double)pc->GetPageInfoVector()[tabIdx].GetTabAngle()/180.0*M_PI));

	if(pc->GetSelection() == tabIdx)
		dc.SetFont(boldFont);
	else
		dc.SetFont(normalFont);
	dc.GetTextExtent(pc->GetPageText(tabIdx), &width, &pom);

	// Set a minimum size to a tab
	if(width < 20)
		width = 20;

	tabWidth = ((wxFlatNotebook *)pc->m_pParent)->GetPadding() * 2 + width;

	/// Style to add a small 'x' button on the top right
	/// of the tab
	  if( (pc->HasFlag(wxFNB_X_ON_TAB) && tabIdx == pc->GetSelection()) ) 
	{
		int spacer = 9;
		if( pc->HasFlag(wxFNB_VC8) )
			spacer = 4;

		tabWidth += ((wxFlatNotebook *)pc->m_pParent)->GetPadding() + spacer;
	}

	if( pc->IsDefaultTabs() )
		// Default style
		tabWidth += 2 * shapePoints;

	bool hasImage = (pc->m_ImageList != NULL && pc->GetPageInfoVector()[tabIdx].GetImageIndex() != -1);

	// For VC71 style, we only add the icon size (16 pixels)
	if(hasImage)
	{
		if( ! pc->IsDefaultTabs() )
			tabWidth += (16 + ((wxFlatNotebook*)pc->m_pParent)->GetPadding());
		else
			// Default style
			tabWidth += (16 + ((wxFlatNotebook*)pc->m_pParent)->GetPadding()) + shapePoints / 2;
	}
	return tabWidth;
}

void wxFNBRenderer::NumberTabsCanFit(wxWindow *pageContainer, std::vector<wxRect> &vTabInfo, int from)
{
	wxPageContainer *pc = static_cast<wxPageContainer*>( pageContainer );
	int tabHeight, clientWidth;
	
	wxRect rect = pc->GetClientRect();
	clientWidth = rect.width;

	/// Empty results
	vTabInfo.clear();

	tabHeight = CalcTabHeight( pageContainer );

	// The drawing starts from posx
	int posx = ((wxFlatNotebook *)pc->m_pParent)->GetPadding();
	
	if( from < 0 )
		from = pc->m_nFrom;

	for(int i = from; i<(int)pc->GetPageInfoVector().GetCount(); i++)
	{
		int tabWidth = CalcTabWidth( pageContainer, i, tabHeight );
		if(posx + tabWidth + GetButtonsAreaLength( pc ) >= clientWidth)
			break;

		/// Add a result to the returned vector
		wxRect tabRect(posx, VERTICAL_BORDER_PADDING, tabWidth , tabHeight);
		vTabInfo.push_back(tabRect);

		/// Advance posx
		posx += tabWidth + wxFNB_HEIGHT_SPACER;
	}
}

void wxFNBRenderer::DrawDragHint(wxWindow *pageContainer, int tabIdx)
{
	wxUnusedVar( pageContainer );
	wxUnusedVar( tabIdx );
}

int wxFNBRenderer::CalcTabHeight(wxWindow *pageContainer)
{
	int tabHeight;
	wxMemoryDC dc;
	wxUnusedVar( pageContainer );

	wxBitmap bmp(10, 10);
	dc.SelectObject(bmp);

	// For GTK it seems that we must do this steps in order
	// for the tabs will get the proper height on initialization
	// on MSW, preforming these steps yields wierd results
	wxFont normalFont = wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT);
	wxFont boldFont = normalFont;
	boldFont.SetWeight(wxFONTWEIGHT_BOLD);
#ifdef __WXGTK__
	dc.SetFont( boldFont );
#endif

	static int height(-1);
	static int width(-1);

	if( height == -1 && width == -1 )
	{
		wxString stam = wxT("Tp");	// Temp data to get the text height;
		dc.GetTextExtent(stam, &width, &height);
	}

	tabHeight = height + wxFNB_HEIGHT_SPACER; // We use 8 pixels as padding
#ifdef __WXGTK__
	// On GTK the tabs are should be larger
	tabHeight += 6;
#endif
	return tabHeight;
}

void wxFNBRenderer::DrawTabs(wxWindow *pageContainer, wxDC &dc, wxEvent &event)
{
	wxPageContainer *pc = static_cast<wxPageContainer*>( pageContainer );
#ifndef __WXMAC__
	// Works well on MSW & GTK, however this lines should be skipped on MAC
	if(pc->GetPageInfoVector().empty() || pc->m_nFrom >= (int)pc->GetPageInfoVector().GetCount())
	{
		pc->Hide();
		event.Skip();
		return;
	}
#endif

	// Get the text hight
	int tabHeight = CalcTabHeight(pageContainer);
	signed int style = pc->GetParent()->GetWindowStyleFlag();
	
	// Calculate the number of rows required for drawing the tabs
	wxRect rect = pc->GetClientRect();
	int clientWidth = rect.width;

	// Set the maximum client size
#ifdef __WXMAC__
	pc->SetSizeHints(wxSize(GetButtonsAreaLength( pc ), tabHeight));
#endif
	wxPen borderPen = wxPen(wxSystemSettings::GetColour(wxSYS_COLOUR_BTNSHADOW));

	wxBrush backBrush;
	if(style & wxFNB_VC71)
		backBrush = wxBrush(wxColour(247, 243, 233));
	else
		backBrush = wxBrush(pc->m_tabAreaColor);

	wxBrush noselBrush = wxBrush(wxSystemSettings::GetColour(wxSYS_COLOUR_BTNFACE));
	wxBrush selBrush = wxBrush(pc->m_activeTabColor);

	wxSize size = pc->GetSize();

	// Background
    dc.SetTextBackground((style & wxFNB_VC71 ? wxColour(247, 243, 233) : pc->GetBackgroundColour()));
	dc.SetTextForeground(pc->m_activeTextColor);
	dc.SetBrush(backBrush);

	// If border style is set, set the pen to be border pen
	if(pc->HasFlag(wxFNB_TABS_BORDER_SIMPLE))
		dc.SetPen(borderPen);
	else
	{
		wxColor colr = pc->HasFlag( wxFNB_VC71 ) ? wxColour(247, 243, 233) : pc->GetBackgroundColour();
		dc.SetPen( wxPen(colr) );
	}

	if( pc->HasFlag(wxFNB_FF2) ){
		int lightFactor = pc->HasFlag(wxFNB_BACKGROUND_GRADIENT) ? 70 : 0;
		PaintStraightGradientBox(dc, pc->GetClientRect(), pc->m_tabAreaColor, LightColour(pc->m_tabAreaColor, lightFactor));
		dc.SetBrush( *wxTRANSPARENT_BRUSH );
		dc.DrawRectangle(0, 0, size.x, size.y);
	} else {
		dc.DrawRectangle(0, 0, size.x, size.y);
	}

	// Take 3 bitmaps for the background for the buttons
	{
		wxMemoryDC mem_dc;
		wxRect rect;

		//---------------------------------------
		// X button
		//---------------------------------------
		rect = wxRect(GetXPos( pc ), 6, 16, 14);
		mem_dc.SelectObject(m_xBgBmp);
		mem_dc.Blit(0, 0, rect.width, rect.height, &dc, rect.x, rect.y);
		mem_dc.SelectObject(wxNullBitmap);

		//---------------------------------------
		// Right button
		//---------------------------------------
		rect = wxRect(GetRightButtonPos( pc ), 6, 16, 14);
		mem_dc.SelectObject(m_rightBgBmp);
		mem_dc.Blit(0, 0, rect.width, rect.height, &dc, rect.x, rect.y);
		mem_dc.SelectObject(wxNullBitmap);

		//---------------------------------------
		// Left button
		//---------------------------------------
		rect = wxRect(GetLeftButtonPos( pc ), 6, 16, 14);
		mem_dc.SelectObject(m_leftBgBmp);
		mem_dc.Blit(0, 0, rect.width, rect.height, &dc, rect.x, rect.y);
		mem_dc.SelectObject(wxNullBitmap);
	}

	// We always draw the bottom/upper line of the tabs
	// regradless the style
	dc.SetPen(borderPen);

	if( pc->HasFlag(wxFNB_FF2) == false ){
		DrawTabsLine(pc, dc);
	}

	// Restore the pen
	dc.SetPen(borderPen);

	if(pc->HasFlag( wxFNB_VC71 ))
	{
		int greyLineYVal  = pc->HasFlag( wxFNB_BOTTOM ) ? 0 : size.y - 2;
		int whiteLineYVal = pc->HasFlag( wxFNB_BOTTOM ) ? 3 : size.y - 3;

		wxPen pen = wxPen(wxSystemSettings::GetColour(wxSYS_COLOUR_3DFACE));
		dc.SetPen(pen);

		// Draw thik grey line between the windows area and
		// the tab area
		int num = 0;
		for(; num<3; num++)
			dc.DrawLine(0, greyLineYVal + num, size.x, greyLineYVal + num);

		wxPen wbPen = pc->HasFlag(wxFNB_BOTTOM) ? *wxBLACK_PEN : *wxWHITE_PEN;
		dc.SetPen( wbPen );
		dc.DrawLine(1, whiteLineYVal, size.x - 1, whiteLineYVal);

		// Restore the pen
		dc.SetPen(borderPen);
	}

#ifdef __WXMAC__
	// On MAC, Add these lines so the tab background gets painted
	if(pc->GetPageInfoVector().empty() || pc->m_nFrom >= (int)pc->GetPageInfoVector().GetCount())
	{
		pc->Hide();
		return;
	}
#endif

	// Draw labels
	wxFont normalFont = wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT);
	wxFont boldFont = normalFont;
	boldFont.SetWeight(wxFONTWEIGHT_BOLD);
	dc.SetFont(boldFont);

	int posx = ((wxFlatNotebook *)pc->m_pParent)->GetPadding();
	int i = 0;

	// Update all the tabs from 0 to 'pc->m_nFrom' to be non visible
	for(i=0; i<pc->m_nFrom; i++)
	{
		pc->GetPageInfoVector()[i].SetPosition(wxPoint(-1, -1));
		pc->GetPageInfoVector()[i].GetRegion().Clear();
	}

	//----------------------------------------------------------
	// Go over and draw the visible tabs
	//----------------------------------------------------------
	wxCoord x1(-1), x2(-1);
	for(i=pc->m_nFrom; i<(int)pc->GetPageInfoVector().GetCount(); i++)
	{
		dc.SetPen(borderPen);
		if( !pc->HasFlag(wxFNB_FF2) ){
			dc.SetBrush((i==pc->GetSelection()) ? selBrush : noselBrush);
		}

		// Now set the font to the correct font
		dc.SetFont((i==pc->GetSelection()) ? boldFont : normalFont);

		// Add the padding to the tab width
		// Tab width:
		// +-----------------------------------------------------------+
		// | PADDING | IMG | IMG_PADDING | TEXT | PADDING | x |PADDING |
		// +-----------------------------------------------------------+
		int tabWidth = CalcTabWidth(pageContainer, i, tabHeight);

		// Check if we can draw more
		if(posx + tabWidth + GetButtonsAreaLength( pc ) >= clientWidth)
			break;

		// By default we clean the tab region
		pc->GetPageInfoVector()[i].GetRegion().Clear();

		// Clean the 'x' buttn on the tab.
		// A 'Clean' rectanlge, is a rectangle with width or height
		// with values lower than or equal to 0
		pc->GetPageInfoVector()[i].GetXRect().SetSize(wxSize(-1, -1));

		// Draw the tab (border, text, image & 'x' on tab)
		DrawTab(pc, dc, posx, i, tabWidth, tabHeight, pc->m_nTabXButtonStatus);
		
		if(pc->GetSelection() == i){
			x1 = posx;
			x2 = posx + tabWidth + 2;
		}

		// Restore the text forground
		dc.SetTextForeground(pc->m_activeTextColor);

		// Update the tab position & size
		int posy = pc->HasFlag(wxFNB_BOTTOM) ? 0 : VERTICAL_BORDER_PADDING;

		pc->GetPageInfoVector()[i].SetPosition(wxPoint(posx, posy));
		pc->GetPageInfoVector()[i].SetSize(wxSize(tabWidth, tabHeight));
		posx += tabWidth;
	}

	// Update all tabs that can not fit into the screen as non-visible
	for(; i<(int)pc->GetPageInfoVector().GetCount(); i++)
	{
		pc->GetPageInfoVector()[i].SetPosition(wxPoint(-1, -1));
		pc->GetPageInfoVector()[i].GetRegion().Clear();
	}

	// Draw the left/right/close buttons
	// Left arrow
	DrawUser1Area(pc, dc); // VG
	DrawUser2Area(pc, dc); // VG
	DrawLeftArrow(pc, dc);
	DrawRightArrow(pc, dc);
	DrawX(pc, dc);
	DrawDropDownArrow(pc, dc);

	if( pc->HasFlag(wxFNB_FF2) ){
		DrawTabsLine(pc, dc, x1, x2);
	}
}

//------------------------------------------
// Renderer manager
//------------------------------------------
wxFNBRendererMgr::wxFNBRendererMgr()
{
	// register renderers
	m_renderers[-1] = wxFNBRendererPtr(new wxFNBRendererDefault());
	m_renderers[wxFNB_VC71] = wxFNBRendererPtr(new wxFNBRendererVC71());
	m_renderers[wxFNB_FANCY_TABS] = wxFNBRendererPtr(new wxFNBRendererFancy());
	m_renderers[wxFNB_VC8] = wxFNBRendererPtr(new wxFNBRendererVC8());
	m_renderers[wxFNB_FF2] = wxFNBRendererPtr(new wxFNBRendererFirefox2());
}

wxFNBRendererMgr::~wxFNBRendererMgr()
{
}

wxFNBRendererPtr wxFNBRendererMgr::GetRenderer(signed int style)
{
	// Do the ugly switch/case
	if( style & wxFNB_VC71 )
		return m_renderers[wxFNB_VC71];

	if( style & wxFNB_FANCY_TABS )
		return m_renderers[wxFNB_FANCY_TABS];

	if( style & wxFNB_VC8 )
		return m_renderers[wxFNB_VC8];

	if( style & wxFNB_FF2 )
		return m_renderers[wxFNB_FF2];

	// the default is to return the default renderer
	return m_renderers[-1];
}

//------------------------------------------
// Default renderer 
//------------------------------------------

void wxFNBRendererDefault::DrawTab(wxWindow* pageContainer, wxDC &dc, const int &posx, const int &tabIdx, const int &tabWidth, const int &tabHeight, const int btnStatus)
{
		// Default style
	wxPen borderPen = wxPen(wxSystemSettings::GetColour(wxSYS_COLOUR_BTNSHADOW));
	wxPageContainer *pc = static_cast<wxPageContainer*>( pageContainer );

	wxPoint tabPoints[7];
	tabPoints[0].x = posx;
	tabPoints[0].y = pc->HasFlag(wxFNB_BOTTOM) ? 2 : tabHeight - 2;

	tabPoints[1].x = (int)(posx+(tabHeight-2)*tan((double)(pc->GetPageInfoVector())[tabIdx].GetTabAngle()/180.0*M_PI));
	tabPoints[1].y = pc->HasFlag(wxFNB_BOTTOM) ? tabHeight - (VERTICAL_BORDER_PADDING+2) : (VERTICAL_BORDER_PADDING+2);

	tabPoints[2].x = tabPoints[1].x+2;
	tabPoints[2].y = pc->HasFlag(wxFNB_BOTTOM) ? tabHeight - VERTICAL_BORDER_PADDING : VERTICAL_BORDER_PADDING;

	tabPoints[3].x = (int)(posx+tabWidth-(tabHeight-2)*tan((double)(pc->GetPageInfoVector())[tabIdx].GetTabAngle()/180.0*M_PI))-2;
	tabPoints[3].y = pc->HasFlag(wxFNB_BOTTOM) ? tabHeight - VERTICAL_BORDER_PADDING : VERTICAL_BORDER_PADDING;

	tabPoints[4].x = tabPoints[3].x+2;
	tabPoints[4].y = pc->HasFlag(wxFNB_BOTTOM) ? tabHeight - (VERTICAL_BORDER_PADDING+2) : (VERTICAL_BORDER_PADDING+2);

	tabPoints[5].x = (int)(tabPoints[4].x+(tabHeight-2)*tan((double)(pc->GetPageInfoVector())[tabIdx].GetTabAngle()/180.0*M_PI));
	tabPoints[5].y = pc->HasFlag(wxFNB_BOTTOM) ? 2 : tabHeight - 2;

	tabPoints[6].x = tabPoints[0].x;
	tabPoints[6].y = tabPoints[0].y;

	if(tabIdx == pc->GetSelection())
	{
		// Draw the tab as rounded rectangle
		dc.DrawPolygon(7, tabPoints);
	}
	else
	{
		if(tabIdx != pc->GetSelection() - 1)
		{
			// Draw a vertical line to the right of the text
			int pt1x, pt1y, pt2x, pt2y;
			pt1x = tabPoints[5].x;
			pt1y = pc->HasFlag(wxFNB_BOTTOM) ? 4 : tabHeight - 6;
			pt2x = tabPoints[5].x;
			pt2y = pc->HasFlag(wxFNB_BOTTOM) ? tabHeight - 4 : 4 ;
			dc.DrawLine(pt1x, pt1y, pt2x, pt2y);
		}
	}

	if(tabIdx == pc->GetSelection())
	{
		wxPen savePen = dc.GetPen();
		wxPen whitePen = wxPen(*wxWHITE);
		whitePen.SetWidth(1);
		dc.SetPen(whitePen);

		wxPoint secPt = wxPoint(tabPoints[5].x + 1, tabPoints[5].y);
		dc.DrawLine(tabPoints[0], secPt);

		// Restore the pen
		dc.SetPen(savePen);
	}

	// -----------------------------------
	// Text and image drawing
	// -----------------------------------

	// Text drawing offset from the left border of the
	// rectangle
	int textOffset;

	// The width of the images are 16 pixels
	int padding = static_cast<wxFlatNotebook*>( pc->GetParent() )->GetPadding();
	int shapePoints = (int)(tabHeight * tan((double)pc->GetPageInfoVector()[tabIdx].GetTabAngle()/180.0*M_PI));
	bool hasImage = pc->GetPageInfoVector()[tabIdx].GetImageIndex() != -1;

#ifdef __WXMSW__
	int imageYCoord = pc->HasFlag(wxFNB_BOTTOM) ? 6 : 8;
#else 
	int imageYCoord = pc->HasFlag(wxFNB_BOTTOM) ? 6 : 10;
#endif

	hasImage ? textOffset = padding * 2 + 16 + shapePoints / 2 : textOffset = padding + shapePoints / 2 ;
	textOffset += 2;

	if(tabIdx != pc->GetSelection())
	{
		// Set the text background to be like the vertical lines
		dc.SetTextForeground( pc->GetNonoActiveTextColor() );
	}

	if(hasImage)
	{
		int imageXOffset = textOffset - 16 - padding;
		dc.DrawBitmap((*pc->GetImageList())[pc->GetPageInfoVector()[tabIdx].GetImageIndex()],
			posx + imageXOffset, imageYCoord, true);
	}

	dc.DrawText(pc->GetPageText(tabIdx), posx + textOffset, imageYCoord);

	// draw 'x' on tab (if enabled)
	if( (pc->HasFlag(wxFNB_X_ON_TAB) && tabIdx == pc->GetSelection()) )
	{
		int textWidth, textHeight;
		dc.GetTextExtent(pc->GetPageText(tabIdx), &textWidth, &textHeight);
		int tabCloseButtonXCoord = posx + textOffset + textWidth + 1 + VAL_FIXH;

		// take a bitmap from the position of the 'x' button (the x on tab button)
		// this bitmap will be used later to delete old buttons
		int tabCloseButtonYCoord = imageYCoord + VAL_FIXV;  
		wxRect x_rect(tabCloseButtonXCoord, tabCloseButtonYCoord, 16, 16);
		GetBitmap(dc, x_rect, m_tabXBgBmp);

		// Draw the tab
		DrawTabX(pc, dc, x_rect, tabIdx, btnStatus);			
	}
}

//------------------------------------------
// Firefox2 renderer 
//------------------------------------------
void wxFNBRendererFirefox2::DrawTab(wxWindow* pageContainer, wxDC &dc, const int &posx, const int &tabIdx, const int &tabWidth, const int &tabHeight, const int btnStatus)
{
		// Default style
	wxPen borderPen = wxPen(wxSystemSettings::GetColour(wxSYS_COLOUR_BTNSHADOW));
	wxPageContainer *pc = static_cast<wxPageContainer*>( pageContainer );

	wxPoint tabPoints[7];
	tabPoints[0].x = posx + 2;
	tabPoints[0].y = pc->HasFlag(wxFNB_BOTTOM) ? 2 : tabHeight - 2;

	tabPoints[1].x = tabPoints[0].x;
	tabPoints[1].y = pc->HasFlag(wxFNB_BOTTOM) ? tabHeight - (VERTICAL_BORDER_PADDING+2) : (VERTICAL_BORDER_PADDING+2);

	tabPoints[2].x = tabPoints[1].x+2;
	tabPoints[2].y = pc->HasFlag(wxFNB_BOTTOM) ? tabHeight - VERTICAL_BORDER_PADDING : VERTICAL_BORDER_PADDING;

	tabPoints[3].x = posx +tabWidth - 2;
	tabPoints[3].y = pc->HasFlag(wxFNB_BOTTOM) ? tabHeight - VERTICAL_BORDER_PADDING : VERTICAL_BORDER_PADDING;

	tabPoints[4].x = tabPoints[3].x+2;
	tabPoints[4].y = pc->HasFlag(wxFNB_BOTTOM) ? tabHeight - (VERTICAL_BORDER_PADDING+2) : (VERTICAL_BORDER_PADDING+2);

	tabPoints[5].x = tabPoints[4].x;
	tabPoints[5].y = pc->HasFlag(wxFNB_BOTTOM) ? 2 : tabHeight - 2;

	tabPoints[6].x = tabPoints[0].x;
	tabPoints[6].y = tabPoints[0].y;

	//------------------------------------
	// Paint the tab with gradient
	//------------------------------------
	wxRect rr(tabPoints[2], tabPoints[5]);
	DrawButton( dc, 
				rr, 
				pc->GetSelection() == tabIdx , 
				!pc->HasFlag(wxFNB_BOTTOM));

	dc.SetBrush( *wxTRANSPARENT_BRUSH );
	dc.SetPen( borderPen );

	// Draw the tab as rounded rectangle
	dc.DrawPolygon(7, tabPoints);

	// -----------------------------------
	// Text and image drawing
	// -----------------------------------

	// Text drawing offset from the left border of the
	// rectangle
	int textOffset;

	// The width of the images are 16 pixels
	int padding = static_cast<wxFlatNotebook*>( pc->GetParent() )->GetPadding();
	int shapePoints = (int)(tabHeight * tan((double)pc->GetPageInfoVector()[tabIdx].GetTabAngle()/180.0*M_PI));
	bool hasImage = pc->GetPageInfoVector()[tabIdx].GetImageIndex() != -1;

#ifdef __WXMSW__
	int imageYCoord = pc->HasFlag(wxFNB_BOTTOM) ? 6 : 8;
#else 
	int imageYCoord = pc->HasFlag(wxFNB_BOTTOM) ? 6 : 10;
#endif

	hasImage ? textOffset = padding * 2 + 16 + shapePoints / 2 : textOffset = padding + shapePoints / 2 ;
	textOffset += 2;

	if(tabIdx != pc->GetSelection())
	{
		// Set the text background to be like the vertical lines
		dc.SetTextForeground( pc->GetNonoActiveTextColor() );
	}

	if(hasImage)
	{
		int imageXOffset = textOffset - 16 - padding;
		dc.DrawBitmap((*pc->GetImageList())[pc->GetPageInfoVector()[tabIdx].GetImageIndex()],
			posx + imageXOffset, imageYCoord, true);
	}

	dc.DrawText(pc->GetPageText(tabIdx), posx + textOffset, imageYCoord);

	// draw 'x' on tab (if enabled)
	if( (pc->HasFlag(wxFNB_X_ON_TAB) && tabIdx == pc->GetSelection()) )
	{
		int textWidth, textHeight;
		dc.GetTextExtent(pc->GetPageText(tabIdx), &textWidth, &textHeight);
		int tabCloseButtonXCoord = posx + textOffset + textWidth + 1 + VAL_FIXH;

		// take a bitmap from the position of the 'x' button (the x on tab button)
		// this bitmap will be used later to delete old buttons
		int tabCloseButtonYCoord = imageYCoord + VAL_FIXV;
		wxRect x_rect(tabCloseButtonXCoord, tabCloseButtonYCoord, 16, 16);
		GetBitmap(dc, x_rect, m_tabXBgBmp);

		// Draw the tab
		DrawTabX(pc, dc, x_rect, tabIdx, btnStatus);			
	}
}
//------------------------------------------------------------------
// Visual studio 7.1 
//------------------------------------------------------------------

void wxFNBRendererVC71::DrawTab(wxWindow* pageContainer, wxDC &dc, const int &posx, const int &tabIdx, const int &tabWidth, const int &tabHeight, const int btnStatus)
{
		// Visual studio 7.1 style
	wxPen borderPen = wxPen(wxSystemSettings::GetColour(wxSYS_COLOUR_BTNSHADOW));
	wxPageContainer *pc = static_cast<wxPageContainer*>( pageContainer );

	dc.SetPen((tabIdx == pc->GetSelection()) ? wxPen(wxSystemSettings::GetColour(wxSYS_COLOUR_3DFACE)) : borderPen);
    dc.SetBrush(((tabIdx == pc->GetSelection()) ? wxBrush(wxSystemSettings::GetColour(wxSYS_COLOUR_3DFACE)) : wxBrush(wxColour(247, 243, 233))));

	if(tabIdx == pc->GetSelection())
	{
		int posy = pc->HasFlag(wxFNB_BOTTOM) ? 0 : VERTICAL_BORDER_PADDING;
		int tabH = pc->HasFlag(wxFNB_BOTTOM) ? tabHeight - 5 : tabHeight - 3;

		dc.DrawRectangle(posx, posy, tabWidth, tabH);

		// Draw a black line on the left side of the
		// rectangle
		wxPen pen = wxPen(*wxBLACK);
		dc.SetPen(pen);

		int blackLineY1 = VERTICAL_BORDER_PADDING;
		int blackLineY2 = tabH;
		dc.DrawLine(posx + tabWidth, blackLineY1, posx + tabWidth, blackLineY2);

		// To give the tab more 3D look we do the following
		// Incase the tab is on top,
		// Draw a thik white line on topof the rectangle
		// Otherwise, draw a thin (1 pixel) black line at the bottom

		pen = wxPen(pc->HasFlag(wxFNB_BOTTOM) ? *wxBLACK : *wxWHITE);
		dc.SetPen(pen);
		int whiteLinePosY = pc->HasFlag(wxFNB_BOTTOM) ? blackLineY2 : VERTICAL_BORDER_PADDING ;
		dc.DrawLine(posx , whiteLinePosY, posx + tabWidth + 1, whiteLinePosY);

		// Draw a white vertical line to the left of the tab
		dc.SetPen( *wxWHITE_PEN );
		if( !pc->HasFlag(wxFNB_BOTTOM) ) blackLineY2 += 1;
		dc.DrawLine(posx, blackLineY1, posx, blackLineY2);
	}
	else
	{
		// We dont draw a rectangle for non selected tabs, but only
		// vertical line on the left

		int blackLineY1 = pc->HasFlag(wxFNB_BOTTOM) ? VERTICAL_BORDER_PADDING + 2 : VERTICAL_BORDER_PADDING + 1;
		int blackLineY2 = pc->GetSize().y - 5 ;
		dc.DrawLine(posx + tabWidth, blackLineY1, posx + tabWidth, blackLineY2);
	}

	// -----------------------------------
	// Text and image drawing
	// -----------------------------------

	// Text drawing offset from the left border of the
	// rectangle
	int textOffset;

	// The width of the images are 16 pixels
	int padding = static_cast<wxFlatNotebook*>( pc->GetParent() )->GetPadding();
	bool hasImage = pc->GetPageInfoVector()[tabIdx].GetImageIndex() != -1;
	int imageYCoord = pc->HasFlag(wxFNB_BOTTOM) ? 5 : 8;
	
	hasImage ? textOffset = padding * 2 + 16 : textOffset = padding;

	if(tabIdx != pc->GetSelection())
	{
		// Set the text background to be like the vertical lines
		dc.SetTextForeground(pc->GetNonoActiveTextColor());
	}

	if(hasImage)
	{
		int imageXOffset = textOffset - 16 - padding;
		dc.DrawBitmap((*pc->GetImageList())[pc->GetPageInfoVector()[tabIdx].GetImageIndex()],
			posx + imageXOffset, imageYCoord, true);
	}

	dc.DrawText(pc->GetPageText(tabIdx), posx + textOffset, imageYCoord);
	
	// draw 'x' on tab (if enabled)
	if((pc->HasFlag(wxFNB_X_ON_TAB) && tabIdx == pc->GetSelection()) )
	{
		int textWidth, textHeight;
		dc.GetTextExtent(pc->GetPageText(tabIdx), &textWidth, &textHeight);
		int tabCloseButtonXCoord = posx + textOffset + textWidth + 1 + VAL_FIXH;

		// take a bitmap from the position of the 'x' button (the x on tab button)
		// this bitmap will be used later to delete old buttons
		int tabCloseButtonYCoord = imageYCoord + VAL_FIXV;
		wxRect x_rect(tabCloseButtonXCoord, tabCloseButtonYCoord, 16, 16);
		GetBitmap(dc, x_rect, m_tabXBgBmp);

		// Draw the tab
		DrawTabX(pc, dc, x_rect, tabIdx, btnStatus);			
	}
}

//------------------------------------------------------------------
// Fancy style
//------------------------------------------------------------------

void wxFNBRendererFancy::DrawTab(wxWindow* pageContainer, wxDC &dc, const int &posx, const int &tabIdx, const int &tabWidth, const int &tabHeight, const int btnStatus)
{
		// Fancy tabs - like with VC71 but with the following differences:
	// - The Selected tab is colored with gradient color
	wxPen borderPen = wxPen(wxSystemSettings::GetColour(wxSYS_COLOUR_BTNSHADOW));
	wxPageContainer *pc = static_cast<wxPageContainer*>( pageContainer );

	wxPen pen = (tabIdx == pc->GetSelection()) ? wxPen( pc->GetBorderColour() ) : wxPen(wxSystemSettings::GetColour(wxSYS_COLOUR_3DFACE));

	if(tabIdx == pc->GetSelection())
	{
		int posy = pc->HasFlag(wxFNB_BOTTOM) ? 2 : VERTICAL_BORDER_PADDING;
		int th = tabHeight - 5;

		wxRect rect(posx, posy, tabWidth, th);

		wxColour col2 = (pc->HasFlag( wxFNB_BOTTOM ) ) ? pc->GetGradientColourTo() : pc->GetGradientColourFrom();
		wxColour col1 = (pc->HasFlag( wxFNB_BOTTOM ) ) ? pc->GetGradientColourFrom() : pc->GetGradientColourTo();

		PaintStraightGradientBox(dc, rect, col1, col2);
		dc.SetBrush(*wxTRANSPARENT_BRUSH);
		dc.SetPen(pen);
		dc.DrawRectangle(rect);

		// erase the bottom/top line of the rectangle
		dc.SetPen( wxPen( pc->GetGradientColourFrom() ) );
		if(pc->HasFlag(wxFNB_BOTTOM))
            dc.DrawLine(rect.x, 2, rect.x + rect.width, 2);
		else
			dc.DrawLine(rect.x, rect.y + rect.height - 1, rect.x + rect.width, rect.y + rect.height - 1);
	}
	else
	{
		// We dont draw a rectangle for non selected tabs, but only
		// vertical line on the left
		dc.SetPen(borderPen);
		dc.DrawLine(posx + tabWidth, VERTICAL_BORDER_PADDING + 3, posx + tabWidth, tabHeight - 4);
	}

	// -----------------------------------
	// Text and image drawing
	// -----------------------------------

	// Text drawing offset from the left border of the
	// rectangle
	int textOffset;

	// The width of the images are 16 pixels
	int padding = static_cast<wxFlatNotebook*>( pc->GetParent() )->GetPadding();
	bool hasImage = pc->GetPageInfoVector()[tabIdx].GetImageIndex() != -1;
#ifdef __WXMSW__
	int imageYCoord = pc->HasFlag(wxFNB_BOTTOM) ? 6 : 8;
#else 
	int imageYCoord = pc->HasFlag(wxFNB_BOTTOM) ? 6 : 10;
#endif

	hasImage ? textOffset = padding * 2 + 16 : textOffset = padding ;

	if(tabIdx != pc->GetSelection())
	{
		// Set the text background to be like the vertical lines
		dc.SetTextForeground(pc->GetNonoActiveTextColor());
	}

	if(hasImage)
	{
		int imageXOffset = textOffset - 16 - padding;
		dc.DrawBitmap((*pc->GetImageList())[pc->GetPageInfoVector()[tabIdx].GetImageIndex()],
			posx + imageXOffset, imageYCoord, true);
	}

	dc.DrawText(pc->GetPageText(tabIdx), posx + textOffset, imageYCoord);
	
	// draw 'x' on tab (if enabled)
	if(pc->HasFlag(wxFNB_X_ON_TAB) && tabIdx == pc->GetSelection() )
	{
		int textWidth, textHeight;
		dc.GetTextExtent(pc->GetPageText(tabIdx), &textWidth, &textHeight);
		int tabCloseButtonXCoord = posx + textOffset + textWidth + 1 + VAL_FIXH;

		// take a bitmap from the position of the 'x' button (the x on tab button)
		// this bitmap will be used later to delete old buttons
		int tabCloseButtonYCoord = imageYCoord + VAL_FIXV;
		wxRect x_rect(tabCloseButtonXCoord, tabCloseButtonYCoord, 16, 16);
		GetBitmap(dc, x_rect, m_tabXBgBmp);

		// Draw the tab
		DrawTabX(pc, dc, x_rect, tabIdx, btnStatus);			
	}
}

//------------------------------------------------------------------
// Visual studio 2005 (VS8)
//------------------------------------------------------------------
void wxFNBRendererVC8::DrawTabs(wxWindow *pageContainer, wxDC &dc, wxEvent &event)
{
	wxPageContainer *pc = static_cast<wxPageContainer*>( pageContainer );

#ifndef __WXMAC__ 
	// Works well on MSW & GTK, however this lines should be skipped on MAC
	if(pc->GetPageInfoVector().empty() || pc->m_nFrom >= (int)pc->GetPageInfoVector().GetCount())
	{
		pc->Hide();
		event.Skip();
		return;
	}
#endif

	// Get the text hight
	int tabHeight = CalcTabHeight( pageContainer );

	// Set the font for measuring the tab height
	wxFont normalFont = wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT);
	wxFont boldFont = normalFont;
	boldFont.SetWeight(wxFONTWEIGHT_BOLD);

	// Calculate the number of rows required for drawing the tabs
	//wxRect rect = pc->GetClientRect();

	// Set the maximum client size
#ifdef __WXMAC__
	pc->SetSizeHints(wxSize(GetButtonsAreaLength( pc ), tabHeight));
#endif 
	wxPen borderPen = wxPen(wxSystemSettings::GetColour(wxSYS_COLOUR_BTNSHADOW));

	/// Create brushes
	wxBrush backBrush;
	backBrush = wxBrush(pc->m_tabAreaColor);
	wxBrush noselBrush = wxBrush(wxSystemSettings::GetColour(wxSYS_COLOUR_BTNFACE));
	wxBrush selBrush = wxBrush(pc->m_activeTabColor);
	wxSize size = pc->GetSize();

	// Background
	dc.SetTextBackground(pc->GetBackgroundColour());
	dc.SetTextForeground(pc->m_activeTextColor);
	
	// If border style is set, set the pen to be border pen
	if( pc->HasFlag(wxFNB_TABS_BORDER_SIMPLE) )
		dc.SetPen(borderPen);
	else
		dc.SetPen(*wxTRANSPARENT_PEN);

	int lightFactor = pc->HasFlag(wxFNB_BACKGROUND_GRADIENT) ? 70 : 0;
	/// For VC8 style, we color the tab area in gradient coloring
	PaintStraightGradientBox(dc, pc->GetClientRect(), pc->m_tabAreaColor, LightColour(pc->m_tabAreaColor, lightFactor));

	dc.SetBrush(*wxTRANSPARENT_BRUSH);
	dc.DrawRectangle(0, 0, size.x, size.y);

	// Take 3 bitmaps for the background for the buttons
	{
		wxMemoryDC mem_dc;
		wxRect rect;
		
		//---------------------------------------
		// X button
		//---------------------------------------
		rect = wxRect(GetXPos( pc ), 6, 16, 14);
		mem_dc.SelectObject(m_xBgBmp);
		mem_dc.Blit(0, 0, rect.width, rect.height, &dc, rect.x, rect.y);
		mem_dc.SelectObject(wxNullBitmap);

		//---------------------------------------
		// Right button
		//---------------------------------------
		rect = wxRect(GetRightButtonPos( pc ), 6, 16, 14);
		mem_dc.SelectObject(m_rightBgBmp);
		mem_dc.Blit(0, 0, rect.width, rect.height, &dc, rect.x, rect.y);
		mem_dc.SelectObject(wxNullBitmap);

		//---------------------------------------
		// Left button
		//---------------------------------------
		rect = wxRect(GetLeftButtonPos( pc ), 6, 16, 14);
		mem_dc.SelectObject(m_leftBgBmp);
		mem_dc.Blit(0, 0, rect.width, rect.height, &dc, rect.x, rect.y);
		mem_dc.SelectObject(wxNullBitmap);
	}

	// We always draw the bottom/upper line of the tabs
	// regradless the style
	dc.SetPen(borderPen);
	DrawTabsLine(pc, dc);

	// Restore the pen
	dc.SetPen(borderPen);

	// Draw labels
	dc.SetFont(boldFont);
	int posx;
	int i = 0, cur = 0;

	// Update all the tabs from 0 to 'pc->m_nFrom' to be non visible
	for(i=0; i<pc->m_nFrom; i++)
	{
		pc->GetPageInfoVector()[i].SetPosition(wxPoint(-1, -1));
		pc->GetPageInfoVector()[i].GetRegion().Clear();
	}

	// Draw the visible tabs, in VC8 style, we draw them from right to left
	std::vector<wxRect> vTabsInfo;
	NumberTabsCanFit(pc, vTabsInfo);
	int activeTabPosx(0);
	int activeTabWidth(0);
	int	activeTabHeight(0);

	for(cur=(int)vTabsInfo.size() - 1; cur>=0; cur--) 
	{
		/// 'i' points to the index of the currently drawn tab
		/// in pc->GetPageInfoVector() vector
		i = pc->m_nFrom + cur;
		dc.SetPen(borderPen);
		dc.SetBrush((i==pc->GetSelection()) ? selBrush : noselBrush);

		// Now set the font to the correct font
		dc.SetFont((i==pc->GetSelection()) ? boldFont : normalFont);

		// Add the padding to the tab width
		// Tab width:
		// +-----------------------------------------------------------+
		// | PADDING | IMG | IMG_PADDING | TEXT | PADDING | x |PADDING |
		// +-----------------------------------------------------------+

		int tabWidth = CalcTabWidth( pageContainer, i, tabHeight );
		posx = vTabsInfo[cur].x;

		// By default we clean the tab region
		// incase we use the VC8 style which requires
		// the region, it will be filled by the function
		// drawVc8Tab
		pc->GetPageInfoVector()[i].GetRegion().Clear();
		
		// Clean the 'x' buttn on the tab 
		// 'Clean' rectanlge is a rectangle with width or height
		// with values lower than or equal to 0
		pc->GetPageInfoVector()[i].GetXRect().SetSize(wxSize(-1, -1));

		// Draw the tab
		// Incase we are drawing the active tab
		// we need to redraw so it will appear on top
		// of all other tabs

		// when using the vc8 style, we keep the position of the active tab so we will draw it again later
		if( i == pc->GetSelection() && pc->HasFlag( wxFNB_VC8 ) )
		{
			activeTabPosx = posx;
			activeTabWidth = tabWidth;
			activeTabHeight = tabHeight;
		}
		else
		{
			DrawTab(pc, dc, posx, i, tabWidth, tabHeight, pc->m_nTabXButtonStatus);
		}

		// Restore the text forground
		dc.SetTextForeground(pc->m_activeTextColor);

		// Update the tab position & size
		pc->GetPageInfoVector()[i].SetPosition(wxPoint(posx, VERTICAL_BORDER_PADDING));
		pc->GetPageInfoVector()[i].SetSize(wxSize(tabWidth, tabHeight));
	}

	// Incase we are in VC8 style, redraw the active tab (incase it is visible)
	if(pc->GetSelection() >= pc->m_nFrom && pc->GetSelection()< pc->m_nFrom + (int)vTabsInfo.size() )
	{
		DrawTab(pc, dc, activeTabPosx, pc->GetSelection(), activeTabWidth, activeTabHeight, pc->m_nTabXButtonStatus);
	}

	// Update all tabs that can not fit into the screen as non-visible
	int xx;
	for(xx = pc->m_nFrom + (int)vTabsInfo.size(); xx<(int)pc->GetPageInfoVector().size(); xx++)
	{
		pc->GetPageInfoVector()[xx].SetPosition(wxPoint(-1, -1));
		pc->GetPageInfoVector()[xx].GetRegion().Clear();
	}

	// Draw the left/right/close buttons 
	// Left arrow
	DrawUser1Area(pc, dc); // VG
	DrawUser2Area(pc, dc); // VG
	DrawLeftArrow(pc, dc);
	DrawRightArrow(pc, dc);
	DrawX(pc, dc);
	DrawDropDownArrow(pc, dc);
}

void wxFNBRendererVC8::DrawTab(wxWindow* pageContainer, wxDC &dc, const int &posx, const int &tabIdx, const int &tabWidth, const int &tabHeight, const int btnStatus)
{
	// Fancy tabs - like with VC71 but with the following differences:
	// - The Selected tab is colored with gradient color
	wxPageContainer *pc = static_cast<wxPageContainer*>( pageContainer );
	wxPen borderPen = wxPen( pc->GetBorderColour() );
	wxPoint tabPoints[8];

	// If we draw the first tab or the active tab, 
	// we draw a full tab, else we draw a truncated tab
	//
	//             X(2)                  X(3)
	//        X(1)                            X(4)
	//                                          
	//                                           X(5)
	//                                           
	// X(0),(7)                                  X(6)
	//
	//

	tabPoints[0].x = pc->HasFlag( wxFNB_BOTTOM ) ? posx : posx + m_factor;
	tabPoints[0].y = pc->HasFlag( wxFNB_BOTTOM ) ? 2 : tabHeight - 3;

	tabPoints[1].x = tabPoints[0].x + tabHeight - VERTICAL_BORDER_PADDING - 3 - m_factor;
	tabPoints[1].y = pc->HasFlag( wxFNB_BOTTOM ) ? tabHeight  - (VERTICAL_BORDER_PADDING+2) : (VERTICAL_BORDER_PADDING+2);

	tabPoints[2].x = tabPoints[1].x + 4;
	tabPoints[2].y = pc->HasFlag( wxFNB_BOTTOM ) ? tabHeight  - VERTICAL_BORDER_PADDING : VERTICAL_BORDER_PADDING;

	tabPoints[3].x = tabPoints[2].x + tabWidth - 2;
	tabPoints[3].y = pc->HasFlag( wxFNB_BOTTOM ) ? tabHeight  - VERTICAL_BORDER_PADDING : VERTICAL_BORDER_PADDING;

	tabPoints[4].x = tabPoints[3].x + 1;
	tabPoints[4].y = pc->HasFlag( wxFNB_BOTTOM ) ? tabPoints[3].y - 1 : tabPoints[3].y + 1;

	tabPoints[5].x = tabPoints[4].x + 1;
	tabPoints[5].y = pc->HasFlag( wxFNB_BOTTOM ) ? (tabPoints[4].y - 1 ): tabPoints[4].y + 1;

	tabPoints[6].x = tabPoints[2].x + tabWidth;
	tabPoints[6].y = tabPoints[0].y;

	tabPoints[7].x = tabPoints[0].x;
	tabPoints[7].y = tabPoints[0].y;

	pc->GetPageInfoVector()[tabIdx].SetRegion(8, tabPoints);

	// Draw the polygon
	wxBrush br = dc.GetBrush();
	dc.SetBrush(wxBrush(tabIdx == pc->GetSelection() ? pc->GetActiveTabColour() : pc->GetGradientColourTo() ));
	dc.SetPen(wxPen(tabIdx == pc->GetSelection() ? wxSystemSettings::GetColour(wxSYS_COLOUR_BTNSHADOW) : pc->GetBorderColour()));
	dc.DrawPolygon(8, tabPoints);

	// Restore the brush
	dc.SetBrush(br);

	wxRect rect = pc->GetClientRect();

	if(tabIdx != pc->GetSelection() && !pc->HasFlag( wxFNB_BOTTOM ))
	{
		// Top default tabs
		dc.SetPen(wxPen( pc->GetBorderColour() ));
		int lineY = rect.height;
		wxPen curPen = dc.GetPen();
		curPen.SetWidth(1);
		dc.SetPen(curPen);
		dc.DrawLine(posx, lineY, posx+rect.width, lineY);
	}

	// Incase we are drawing the selected tab, we draw the border of it as well
	// but without the bottom (upper line incase of wxBOTTOM)
	if(tabIdx == pc->GetSelection())
	{
		wxPen borderPen = wxPen(wxSystemSettings::GetColour(wxSYS_COLOUR_BTNSHADOW));
		wxBrush brush(*wxTRANSPARENT_BRUSH);
		dc.SetPen(borderPen);
		dc.SetBrush(brush);
		dc.DrawPolygon(8, tabPoints);

		// Delete the bottom line (or the upper one, incase we use wxBOTTOM) 
		dc.SetPen(wxPen(wxT("WHITE")));
		dc.DrawLine(tabPoints[0], tabPoints[6]);
	}


	FillVC8GradientColor(pc, dc, tabPoints, tabIdx == pc->GetSelection(), tabIdx);

	// Draw a thin line to the right of the non-selected tab
	if(tabIdx != pc->GetSelection())
	{
		dc.SetPen(wxPen(wxSystemSettings::GetColour(wxSYS_COLOUR_3DFACE)));
		dc.DrawLine(tabPoints[4].x-1, tabPoints[4].y, tabPoints[5].x-1, tabPoints[5].y);
		dc.DrawLine(tabPoints[5].x-1, tabPoints[5].y, tabPoints[6].x-1, tabPoints[6].y);
	}

	// Text drawing offset from the left border of the 
	// rectangle
	int textOffset;

	// The width of the images are 16 pixels
	int vc8ShapeLen = tabHeight - VERTICAL_BORDER_PADDING - 2;
	if( pc->TabHasImage( tabIdx ) )
		textOffset = ((wxFlatNotebook *)pc->m_pParent)->GetPadding() * 2 + 16 + vc8ShapeLen; 
	else
		textOffset = ((wxFlatNotebook *)pc->m_pParent)->GetPadding() + vc8ShapeLen;

	// Draw the image for the tab if any
#ifdef __WXMSW__
	int imageYCoord = pc->HasFlag(wxFNB_BOTTOM) ? 6 : 8;
#else 
	int imageYCoord = pc->HasFlag(wxFNB_BOTTOM) ? 6 : 10;
#endif

	if( pc->TabHasImage( tabIdx ) )
	{
		int imageXOffset = textOffset - 16 - ((wxFlatNotebook *)pc->m_pParent)->GetPadding();
		dc.DrawBitmap((*pc->GetImageList())[pc->GetPageInfoVector()[tabIdx].GetImageIndex()], 
			posx + imageXOffset, imageYCoord, true);
	}

	wxFont boldFont = wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT);
		
	// if selected tab, draw text in bold
	if( tabIdx == pc->GetSelection() )
	{
		boldFont.SetWeight(wxFONTWEIGHT_BOLD);
	}

	dc.SetFont( boldFont );
	dc.DrawText(pc->GetPageText(tabIdx), posx + textOffset, imageYCoord);
	
	// draw 'x' on tab (if enabled)
	if(pc->HasFlag(wxFNB_X_ON_TAB) && tabIdx == pc->GetSelection() )
	{
		int textWidth, textHeight;
		dc.GetTextExtent(pc->GetPageText(tabIdx), &textWidth, &textHeight);
		int tabCloseButtonXCoord = posx + textOffset + textWidth + 1 + VAL_FIXH;

		// take a bitmap from the position of the 'x' button (the x on tab button)
		// this bitmap will be used later to delete old buttons
		int tabCloseButtonYCoord = imageYCoord + VAL_FIXV;
		wxRect x_rect(tabCloseButtonXCoord, tabCloseButtonYCoord, 16, 16);
		GetBitmap(dc, x_rect, m_tabXBgBmp);
		wxBitmap bmp( 16, 16 );

		// Draw the tab
		DrawTabX(pc, dc, x_rect, tabIdx, btnStatus);			
	}
}

void wxFNBRendererVC8::FillVC8GradientColor(wxWindow* pageContainer, wxDC &dc, const wxPoint tabPoints[], const bool bSelectedTab, const int tabIdx)
{
	// calculate gradient coefficients
	wxPageContainer *pc = static_cast<wxPageContainer*>( pageContainer );

	if( m_first )
	{
		m_first = false;
		pc->m_colorTo   = LightColour(wxSystemSettings::GetColour(wxSYS_COLOUR_3DFACE), 0); 
		pc->m_colorFrom = LightColour(wxSystemSettings::GetColour(wxSYS_COLOUR_3DFACE), 60);
	}
	wxColour col2 = pc->HasFlag( wxFNB_BOTTOM ) ? pc->GetGradientColourTo() : pc->GetGradientColourFrom();
	wxColour col1 = pc->HasFlag( wxFNB_BOTTOM ) ? pc->GetGradientColourFrom() : pc->GetGradientColourTo();

	// If colorful tabs style is set, override the tab color
	if(pc->HasFlag(wxFNB_COLORFUL_TABS))
	{
		if( !pc->GetPageInfoVector()[tabIdx].GetColor().Ok() )
		{
			// First time, generate color, and keep it in the vector
			wxColor tabColor(RandomColor());
			pc->GetPageInfoVector()[tabIdx].SetColor(tabColor);
		}

		if( pc->HasFlag(wxFNB_BOTTOM) )
		{
			col2 = LightColour( pc->GetPageInfoVector()[tabIdx].GetColor() , 50 );
			col1 = LightColour( pc->GetPageInfoVector()[tabIdx].GetColor() , 80 );
		}
		else
		{
			col1 = LightColour( pc->GetPageInfoVector()[tabIdx].GetColor() , 50 );
			col2 = LightColour( pc->GetPageInfoVector()[tabIdx].GetColor() , 80 );
		}
	}

	int size = abs(tabPoints[2].y - tabPoints[0].y) - 1;

	double rstep = double((col2.Red() -   col1.Red())) / double(size), rf = 0,
		gstep = double((col2.Green() - col1.Green())) / double(size), gf = 0,
		bstep = double((col2.Blue() -  col1.Blue())) / double(size), bf = 0;

	wxColour currCol;
	int y = tabPoints[0].y; 

	// If we are drawing the selected tab, we need also to draw a line 
	// from 0->tabPoints[0].x and tabPoints[6].x -> end, we achieve this
	// by drawing the rectangle with transparent brush
	// the line under the selected tab will be deleted by the drwaing loop
	if( bSelectedTab )
		DrawTabsLine(pc, dc);

	while( true )
	{
		if(pc->HasFlag( wxFNB_BOTTOM ))
		{
			if(y > tabPoints[0].y + size)
				break;
		}
		else
		{
			if(y < tabPoints[0].y - size)
				break;
		}

		currCol.Set(
			(unsigned char)(col1.Red() + rf),
			(unsigned char)(col1.Green() + gf),
			(unsigned char)(col1.Blue() + bf)
			);

		dc.SetPen(bSelectedTab ? wxPen(pc->m_activeTabColor) : wxPen(currCol));
		int startX = GetStartX(tabPoints, y, pc->GetParent()->GetWindowStyleFlag()) ;
		int endX   = GetEndX(tabPoints, y, pc->GetParent()->GetWindowStyleFlag());
		dc.DrawLine(startX, y, endX, y);

		// Draw the border using the 'edge' point
		dc.SetPen(wxPen(bSelectedTab ? wxSystemSettings::GetColour(wxSYS_COLOUR_BTNSHADOW) : pc->m_colorBorder));
		
		dc.DrawPoint(startX, y);
		dc.DrawPoint(endX, y);
		
		// Progress the color 
		rf += rstep; gf += gstep; bf += bstep;

		pc->HasFlag( wxFNB_BOTTOM ) ? y++ : y--;
	}
}

int wxFNBRendererVC8::GetStartX(const wxPoint tabPoints[], const int &y, signed int style)
{
	double x1 = 0, x2 = 0, y1 = 0, y2 = 0;

	// We check the 3 points to the left
	bool bBottomStyle = style & wxFNB_BOTTOM ? true : false;
	bool match = false;

	if(bBottomStyle)
	{
		for(int i=0; i<3; i++)
		{	
			if(y >= tabPoints[i].y && y < tabPoints[i+1].y)
			{
				x1 = tabPoints[i].x;
				x2 = tabPoints[i+1].x;
				y1 = tabPoints[i].y;
				y2 = tabPoints[i+1].y;
				match = true;
				break;
			}
		}
	}
	else
	{
		for(int i=0; i<3; i++)
		{	
			if(y <= tabPoints[i].y && y > tabPoints[i+1].y)
			{
				x1 = tabPoints[i].x;
				x2 = tabPoints[i+1].x;
				y1 = tabPoints[i].y;
				y2 = tabPoints[i+1].y;
				match = true;
				break;
			}
		}
	}

	if(!match)
		return tabPoints[2].x;

	// According to the equation y = ax + b => x = (y-b)/a
	// We know the first 2 points

	double a;
	if(x2 == x1) 
		return static_cast<int>( x2 );
	else
		a = (y2 - y1) / (x2 - x1);

	double b = y1 - ((y2 - y1) / (x2 - x1)) * x1;

	if(a == 0) 
		return static_cast<int>( x1 );

	double x = (y - b) / a;
	return static_cast<int>( x );
}

int wxFNBRendererVC8::GetEndX(const wxPoint tabPoints[], const int &y, signed int style)
{
	double x1 = 0, x2 = 0, y1 = 0, y2 = 0;

	// We check the 3 points to the left
	bool bBottomStyle = style & wxFNB_BOTTOM ? true : false;
	bool match = false;

	if(bBottomStyle)
	{
		for(int i=7; i>3; i--)
		{	
			if(y >= tabPoints[i].y && y < tabPoints[i-1].y)
			{
				x1 = tabPoints[i].x;
				x2 = tabPoints[i-1].x;
				y1 = tabPoints[i].y;
				y2 = tabPoints[i-1].y;
				match = true;
				break;
			}
		}
	}
	else
	{
		for(int i=7; i>3; i--)
		{	
			if(y <= tabPoints[i].y && y > tabPoints[i-1].y)
			{
				x1 = tabPoints[i].x;
				x2 = tabPoints[i-1].x;
				y1 = tabPoints[i].y;
				y2 = tabPoints[i-1].y;
				match = true;
				break;
			}
		}
	}

	if(!match)
		return tabPoints[3].x;

	// According to the equation y = ax + b => x = (y-b)/a
	// We know the first 2 points
	double a = (y2 - y1) / (x2 - x1);

	// Vertical line
	if(x1 == x2)
		return (int)x1;

	double b = y1 - ((y2 - y1) / (x2 - x1)) * x1;

	if(a == 0) 
		return (int)x1;

	double x = (y - b) / a;
	return (int)x;
}

void wxFNBRendererVC8::NumberTabsCanFit(wxWindow *pageContainer, std::vector<wxRect> &vTabInfo, int from)
{
	wxPageContainer *pc = static_cast<wxPageContainer*>( pageContainer );
	int tabHeight, clientWidth;
	
	wxRect rect = pc->GetClientRect();
	clientWidth = rect.width;

	/// Empty results
	vTabInfo.clear();

	tabHeight = CalcTabHeight( pageContainer );

	// The drawing starts from posx
	int posx = ((wxFlatNotebook *)pc->m_pParent)->GetPadding();
	
	if( from < 0 )
		from = pc->m_nFrom;

	for(int i = from; i<(int)pc->GetPageInfoVector().GetCount(); i++)
	{
		int vc8glitch = tabHeight + wxFNB_HEIGHT_SPACER;
		int tabWidth = CalcTabWidth( pageContainer, i, tabHeight );
		if(posx + tabWidth + vc8glitch + GetButtonsAreaLength( pc ) >= clientWidth)
			break;

		/// Add a result to the returned vector
		wxRect tabRect(posx, VERTICAL_BORDER_PADDING, tabWidth , tabHeight);
		vTabInfo.push_back(tabRect);

		/// Advance posx
		posx += tabWidth + wxFNB_HEIGHT_SPACER;
	}
}

// end renderer.cpp   
//
//
// source file popup_dlg.cpp  

wxBitmap wxTabNavigatorWindow::m_bmp;

wxTabNavigatorWindow::wxTabNavigatorWindow(wxWindow* parent)
: m_listBox(NULL)
, m_selectedItem(-1)
, m_panel(NULL)
{
	Create(parent);
	GetSizer()->Fit(this);
	GetSizer()->SetSizeHints(this);
	GetSizer()->Layout();
	Centre();
}

#ifdef UNUSED_IDE_LIB_CODE
wxTabNavigatorWindow::wxTabNavigatorWindow()
: wxDialog()
, m_listBox(NULL)
, m_selectedItem(-1)
, m_panel(NULL)
{
}
#endif // UNUSED_IDE_LIB_CODE

wxTabNavigatorWindow::~wxTabNavigatorWindow()
{
}

void wxTabNavigatorWindow::Create(wxWindow* parent)
{
	signed int style = 0;
	if(  !wxDialog::Create(parent, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, style) )
		return;

	wxBoxSizer *sz = new wxBoxSizer( wxVERTICAL );
	SetSizer( sz );

	signed int flags = wxLB_SINGLE | wxNO_BORDER ;
	m_listBox = new wxListBox(this, wxID_ANY, wxDefaultPosition, wxSize(200, 150), 0, NULL, flags);

	static int panelHeight = 0;
	if( panelHeight == 0 )
	{
		wxMemoryDC mem_dc;

		// bitmap must be set before it can be used for anything
		wxBitmap bmp(10, 10);
		mem_dc.SelectObject(bmp);

		wxFont font(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT));
		font.SetWeight( wxBOLD );
		mem_dc.SetFont(font);
		int w;
		mem_dc.GetTextExtent(wxT("Tp"), &w, &panelHeight);
		panelHeight += 4; // Place a spacer of 2 pixels

		// Out signpost bitmap is 24 pixels
		if( panelHeight < 24 )
			panelHeight = 24;
	}

	m_panel = new wxPanel( this, wxID_ANY, wxDefaultPosition, wxSize(200, panelHeight));

	sz->Add( m_panel );
	sz->Add( m_listBox, 1, wxEXPAND );
	
	SetSizer( sz );

	// Connect events to the list box
	m_listBox->Connect(wxID_ANY, wxEVT_KEY_UP, wxKeyEventHandler(wxTabNavigatorWindow::OnKeyUp), NULL, this); 
	m_listBox->Connect(wxID_ANY, wxEVT_NAVIGATION_KEY, wxNavigationKeyEventHandler(wxTabNavigatorWindow::OnNavigationKey), NULL, this); 
	m_listBox->Connect(wxID_ANY, wxEVT_COMMAND_LISTBOX_DOUBLECLICKED, wxCommandEventHandler(wxTabNavigatorWindow::OnItemSelected), NULL, this);
	
	// Connect paint event to the panel
	m_panel->Connect(wxID_ANY, wxEVT_PAINT, wxPaintEventHandler(wxTabNavigatorWindow::OnPanelPaint), NULL, this);
	m_panel->Connect(wxID_ANY, wxEVT_ERASE_BACKGROUND, wxEraseEventHandler(wxTabNavigatorWindow::OnPanelEraseBg), NULL, this);

	SetBackgroundColour( wxSystemSettings::GetColour(wxSYS_COLOUR_3DFACE) );
	m_listBox->SetBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_3DFACE));
	PopulateListControl( static_cast<wxFlatNotebook*>( parent ) );

	// Create the bitmap, only once
	if( !m_bmp.Ok() )
	{
		wxImage img(signpost_xpm);
		img.SetAlpha((unsigned char*)signpost_alpha, true);
		m_bmp =  wxBitmap(img); 
	}
}

void wxTabNavigatorWindow::OnKeyUp(wxKeyEvent &event)
{
	if( event.GetKeyCode() == WXK_CONTROL )
	{
		CloseDialog();
	}
}

void wxTabNavigatorWindow::OnNavigationKey(wxNavigationKeyEvent &event)
{
	signed int selected = m_listBox->GetSelection();
	wxFlatNotebook* bk = static_cast<wxFlatNotebook*>(GetParent());
	signed int maxItems = bk->GetPageCount();
	signed int itemToSelect;
		
	if( event.GetDirection() )
	{
		// Select next page
		if (selected == maxItems - 1)
			itemToSelect = 0;
		else
			itemToSelect = selected + 1;
	}
	else
	{
		// Previous page
		if( selected == 0 )
			itemToSelect = maxItems - 1;
		else
			itemToSelect = selected - 1;
	}

	m_listBox->SetSelection( itemToSelect );
}

void wxTabNavigatorWindow::PopulateListControl(wxFlatNotebook *book)
{
	int selection = book->GetSelection();
	int count     = book->GetPageCount();
	

	m_listBox->Append( book->GetPageText(static_cast<int>(selection)) );
	m_indexMap[0] = selection;

	int itemIdx(1);
	int prevSel = book->GetPreviousSelection();
	if( prevSel != wxNOT_FOUND )
	{
		// Insert the previous selection as second entry 
		m_listBox->Append( book->GetPageText(static_cast<int>(prevSel)) );
		m_indexMap[1] = prevSel;
		itemIdx++;
	}

	for(int c=0; c<count; c++)
	{
		// Skip selected page
		if( c == selection )
			continue;

		// Skip previous selected page as well
		if( c == prevSel )
			continue;

		m_listBox->Append( book->GetPageText(static_cast<int>(c)) );
		m_indexMap[itemIdx] = c;
		itemIdx++;
	}

	// Select the next entry after the current selection
	m_listBox->SetSelection( 0 );
	wxNavigationKeyEvent dummy;
	dummy.SetDirection(true);
	OnNavigationKey(dummy);
}

void wxTabNavigatorWindow::OnItemSelected(wxCommandEvent & event )
{
	wxUnusedVar( event );
	CloseDialog();
}

void wxTabNavigatorWindow::CloseDialog()
{
	wxFlatNotebook* bk = static_cast<wxFlatNotebook*>(GetParent());
	m_selectedItem = m_listBox->GetSelection();
	std::map<int, int>::iterator iter = m_indexMap.find(m_selectedItem);
	if (iter != m_indexMap.end())
		bk->SetSelection( iter->second );
	EndModal( wxID_OK );
}

void wxTabNavigatorWindow::OnPanelPaint(wxPaintEvent &event)
{
	wxUnusedVar(event);
	wxPaintDC dc(m_panel);
	wxRect rect = m_panel->GetClientRect();

	static bool first = true;
	static wxBitmap bmp( rect.width, rect.height );

	if( first )
	{
		first = false;
		wxMemoryDC mem_dc;
		mem_dc.SelectObject( bmp );

		wxColour endColour( wxSystemSettings::GetColour(wxSYS_COLOUR_BTNSHADOW) );
		wxColour startColour( wxFNBRenderer::LightColour(endColour, 50) );
		wxFNBRenderer::PaintStraightGradientBox(mem_dc, rect, startColour, endColour);

		// Draw the caption title and place the bitmap
		wxPoint bmpPt;
		wxPoint txtPt;

		// get the bitmap optimal position, and draw it
		bmpPt.y = (rect.height - m_bmp.GetHeight()) / 2;
		bmpPt.x = 3;
		mem_dc.DrawBitmap( m_bmp, bmpPt, true );

		// get the text position, and draw it
		int fontHeight(0), w(0);
		wxFont font = wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT);
		font.SetWeight( wxBOLD );
		mem_dc.SetFont( font );
		mem_dc.GetTextExtent( wxT("Tp"), &w, &fontHeight );
		
		txtPt.x = bmpPt.x + m_bmp.GetWidth() + 4;
		txtPt.y = (rect.height - fontHeight)/2;
		mem_dc.SetTextForeground( *wxWHITE );
		mem_dc.DrawText( wxT("Opened tabs:"), txtPt );
		mem_dc.SelectObject( wxNullBitmap );
	}

	dc.DrawBitmap( bmp, 0, 0 );
}

void wxTabNavigatorWindow::OnPanelEraseBg(wxEraseEvent &event)
{
	wxUnusedVar(event);
	
}
// end popup_dlg.cpp  
//
// end captured sources 



//-------------------------------------------------------------------
// Provide user with a nice feedback when tab is being dragged
//-------------------------------------------------------------------
bool wxFNBDropSource::GiveFeedback(wxDragResult effect)
{
	wxUnusedVar(effect);
	static_cast<wxPageContainer*>( m_win )->DrawDragHint();
	return false;
}

 
wxFlatNotebook::wxFlatNotebook(wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, signed int style, const wxString& name)
{
	Init();
	Create(parent, id, pos, size, style, name);
}

#ifdef UNUSED_IDE_LIB_CODE
void wxFlatNotebook::CleanUp ()
{
    wxFNBRendererMgrST::Free();
}
#endif // UNUSED_IDE_LIB_CODE

wxFlatNotebook::~wxFlatNotebook(void)
{
}

void wxFlatNotebook::Init()
{
    m_popupWin = NULL;
    m_sendPageChangeEvent = true;
	m_bForceSelection = false;
	m_nPadding = 6;
	m_nFrom = 0;
	m_pages = NULL;
	m_mainSizer = new wxBoxSizer(wxVERTICAL);
	SetSizer(m_mainSizer);
}

bool wxFlatNotebook::Create(wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size,
                             signed int style, const wxString& name)
{
	style |= wxTAB_TRAVERSAL;
	wxPanel::Create(parent, id, pos, size, style, name);

	m_pages = new wxPageContainer(this, wxID_ANY, wxDefaultPosition, wxDefaultSize, style);
	m_pages->m_colorBorder = wxColour(wxSystemSettings::GetColour(wxSYS_COLOUR_BTNSHADOW));

	m_mainSizer = new wxBoxSizer(wxVERTICAL);
	SetSizer(m_mainSizer);

	SetBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_3DFACE));

	// Set default page height
	wxMemoryDC memDc;

	wxBitmap bmp(10, 10);
	memDc.SelectObject(bmp);

	int width, height;


#ifdef __WXGTK__
	// For GTK it seems that we must do this steps in order
	// for the tabs will get the proper height on initialization
	// on MSW, preforming these steps yields wierd results
	wxFont normalFont = wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT);
	wxFont boldFont = normalFont;
	boldFont.SetWeight(wxFONTWEIGHT_BOLD);
	memDc.SetFont( boldFont );
#endif

	wxString stam = wxT("Tp");	// Temp data to get the text height;
	memDc.GetTextExtent(stam, &width, &height);

	int tabHeight = height + wxFNB_HEIGHT_SPACER; // We use 8 pixels as padding
#ifdef __WXGTK__
	// On GTK the tabs are should be larger
	tabHeight += 6;
#endif
	m_pages->SetSizeHints(wxSize(-1, tabHeight));
	
	// Add the tab container to the sizer
	m_mainSizer->Insert(0, m_pages, 0, wxEXPAND);
	m_mainSizer->Layout();

	m_pages->m_nFrom = m_nFrom;
	m_pDropTarget = new wxFNBDropTarget<wxFlatNotebook>(this, &wxFlatNotebook::OnDropTarget);
	SetDropTarget(m_pDropTarget);
	return true;
}

#ifdef UNUSED_IDE_LIB_CODE
void wxFlatNotebook::SetActiveTabTextColour(const wxColour& textColour)
{
	m_pages->m_activeTextColor = textColour;
}
#endif // UNUSED_IDE_LIB_CODE

wxDragResult wxFlatNotebook::OnDropTarget(wxCoord x, wxCoord y, int nTabPage, wxWindow * wnd_oldContainer)
{
	return m_pages->OnDropTarget(x, y, nTabPage, wnd_oldContainer);
}

int wxFlatNotebook::GetPreviousSelection() const
{
	return m_pages->m_iPreviousActivePage;
}

bool wxFlatNotebook::AddPage(wxWindow* window, const wxString& caption, const bool selected, const int imgindex)
{
	return InsertPage(m_windows.GetCount(), window, caption, selected, imgindex);
}

void wxFlatNotebook::SetImageList(wxFlatNotebookImageList * imglist)
{
	m_pages->SetImageList(imglist);
}

wxFlatNotebookImageList * wxFlatNotebook::GetImageList()
{
	return m_pages->GetImageList();
}

bool wxFlatNotebook::InsertPage(size_t index, wxWindow* page, const wxString& text, bool select, const int imgindex)
{
	// sanity check
	if (!page)
		return false;

	// reparent the window to us
	page->Reparent(this);

	if( !m_pages->IsShown() )
		m_pages->Show();

	index = FNB_MIN((unsigned int)index, (unsigned int)m_windows.GetCount());
	// Insert tab
	bool bSelected = select || m_windows.empty();
	int curSel = m_pages->GetSelection();

	if(index <= m_windows.GetCount())
	{
		m_windows.Insert(page, index);
		wxLogTrace(wxTraceMask(), wxT("New page inserted. Index = %i"), index);
	}
	else
	{
		m_windows.Add(page);
		wxLogTrace(wxTraceMask(), wxT("New page appended. Index = %i"), index);
	}

	if( !m_pages->InsertPage(index, page, text, bSelected, imgindex) )
		return false;

	if((int)index <= curSel) curSel++;

	Freeze();

	// Check if a new selection was made
	if(bSelected)
	{
		if(curSel >= 0)
		{
			// Remove the window from the main sizer
			m_mainSizer->Detach(m_windows[curSel]);
			m_windows[curSel]->Hide();
		}
		m_pages->SetSelection(index);
	}
	else
	{
		// Hide the page
		page->Hide();
	}
	m_mainSizer->Layout();
	Thaw();
	Refresh();

	return true;
}

// 141102 03-29-2012 MEM added the ability to turn of notify so we don't get 
// notified when we change the selection programmatically
void wxFlatNotebook::SetSelection(size_t page, bool notify)
{
  bool current_notify_state = m_sendPageChangeEvent;
  m_sendPageChangeEvent = notify;
  SetSelection(page);
  m_sendPageChangeEvent = current_notify_state;
}

void wxFlatNotebook::SetSelection(size_t page)
{
	if(page >= m_windows.GetCount())
		return;

	// Support for disabed tabs
	if(!m_pages->GetEnabled(page) && m_windows.GetCount() > 1 && !m_bForceSelection)
		return;

  // 141102 03-29-2012 MEM moved up so the CHANGED message can use it also
  int oldSelection = GetSelection();
	if( m_sendPageChangeEvent )
	{
		// Allow the user to veto the selection

		wxFlatNotebookEvent event(wxEVT_COMMAND_FLATNOTEBOOK_PAGE_CHANGING, GetId());
		event.SetSelection( (int)page );
		event.SetOldSelection( oldSelection );
		event.SetEventObject( this );
		GetEventHandler()->ProcessEvent(event);

		if( !event.IsAllowed() )
		{
			return;
		}
	}

	int curSel = m_pages->GetSelection();

	// program allows the page change
	Freeze();
	if(curSel >= 0)
	{
		// Remove the window from the main sizer
		m_mainSizer->Detach(m_windows[curSel]);
		m_windows[curSel]->Hide();
	}

	if(m_windowStyle & wxFNB_BOTTOM)
	{
		m_mainSizer->Insert(0, m_windows[page], 1, wxEXPAND);
	}
	else
	{
		// We leave a space of 1 pixel around the window
		m_mainSizer->Add(m_windows[page], 1, wxEXPAND);
	}

	m_windows[page]->Show();
	Thaw();
	m_mainSizer->Layout();

	if( page != (size_t)m_pages->m_iActivePage )
		//there is a real poge changing
		m_pages->m_iPreviousActivePage = m_pages->m_iActivePage;

	m_pages->m_iActivePage = (int)page;
	m_pages->DoSetSelection(page);

	if( m_sendPageChangeEvent )
	{
		// Fire event 'Page Changed'
		wxFlatNotebookEvent event(wxEVT_COMMAND_FLATNOTEBOOK_PAGE_CHANGED, GetId());
		event.SetSelection( (int)page );
		event.SetOldSelection( oldSelection );
    event.SetEventObject( this );
		GetEventHandler()->ProcessEvent(event);
	}
}

void wxFlatNotebook::DeletePage(size_t page, bool notify)
{
	if(page >= m_windows.GetCount())
		return;
    
    // Add it to the crash log events
    std::string crashLog ("Closing tab: "); 
    if (m_pages)
        crashLog += m_pages->GetPageText(page).c_str();
    else
        crashLog += "<error> m_pages is NULL";
        
    stgcore::CommUtils::CrashHandler::getInstance()->addAction(crashLog);

	// Fire a closing event
	if( notify )
	{
		wxFlatNotebookEvent event(wxEVT_COMMAND_FLATNOTEBOOK_PAGE_CLOSING, GetId());
		event.SetSelection((int)page);
		event.SetEventObject(this);
		GetEventHandler()->ProcessEvent(event);


		// The event handler allows it?
		if (!event.IsAllowed())
			return;
	}

	Freeze();

	// Delete the requested page
	wxWindow *pageRemoved = m_windows[page];

	// If the page is the current window, remove it from the sizer
	// as well
	if((int)page == m_pages->GetSelection())
	{
		m_mainSizer->Detach(pageRemoved);
	}

	// Remove it from the array as well
	m_windows.RemoveAt(page);

	// Now we can destroy it; in wxWidgets use Destroy instead of delete
	pageRemoved->Destroy();

	Thaw();

	m_pages->DoDeletePage(page);
	Refresh();

	// Fire a closed event
	if( notify )
	{
		wxFlatNotebookEvent closedEvent(wxEVT_COMMAND_FLATNOTEBOOK_PAGE_CLOSED, GetId());
		closedEvent.SetSelection((int)page);
		closedEvent.SetEventObject(this);
		GetEventHandler()->ProcessEvent(closedEvent);
	}
}

#ifdef UNUSED_IDE_LIB_CODE
bool wxFlatNotebook::DeleteAllPages()
{
	if(m_windows.empty())
		return false;

	Freeze();
	int i = 0;
	for(; i<(int)m_windows.GetCount(); i++)
	{
		delete m_windows[i];
	}

	m_windows.Clear();
	Thaw();

	// Clear the container of the tabs as well
	m_pages->DeleteAllPages();
	return true;
}
#endif // UNUSED_IDE_LIB_CODE

wxWindow* wxFlatNotebook::GetCurrentPage() const
{
	int sel = m_pages->GetSelection();
	if(sel < 0)
		return NULL;

	return m_windows[sel];
}

wxWindow* wxFlatNotebook::GetPage(size_t page) const
{
	if(page >= m_windows.GetCount())
		return NULL;

	return m_windows[page];
}

#ifdef UNUSED_IDE_LIB_CODE
int wxFlatNotebook::GetPageIndex(wxWindow* win) const
{
	for (size_t i = 0; i < m_windows.GetCount(); ++i)
	{
		if (m_windows[i] == win)
			return (int)i;
	}
	return -1;
}
#endif // UNUSED_IDE_LIB_CODE

int wxFlatNotebook::GetSelection() const
{
	return m_pages->GetSelection();
}

void wxFlatNotebook::AdvanceSelection(bool bForward)
{
	m_pages->AdvanceSelection(bForward);
}

int wxFlatNotebook::GetPageCount() const
{
	return (int)m_pages->GetPageCount();
}

void wxFlatNotebook::OnNavigationKey(wxNavigationKeyEvent& event)
{
	if ( event.IsWindowChange() )
	{
		if( HasFlag(wxFNB_SMART_TABS) )
		{
			if( !m_popupWin && GetPageCount() > 0)
			{
				m_popupWin = new wxTabNavigatorWindow( this );
				m_popupWin->ShowModal();
				m_popupWin->Destroy(); 
				SetSelection((size_t)GetSelection());
				m_popupWin = NULL;
			}
			else if( m_popupWin )
			{
				// a dialog is already opened
				m_popupWin->OnNavigationKey( event );
				return;
			}
		}
		else
		{
			// change pages
			AdvanceSelection(event.GetDirection());
		}
	}
	else
	{
		// pass to the parent
		if ( GetParent() )
		{
			event.SetCurrentFocus(this);
			GetParent()->ProcessEvent(event);
		}
	}
}

#ifdef UNUSED_IDE_LIB_CODE
bool wxFlatNotebook::GetPageShapeAngle(int page_index, unsigned int * result)
{
	if(page_index < 0 || page_index >= (int)m_pages->m_pagesInfoVec.GetCount()) return false;
	*result = m_pages->m_pagesInfoVec[page_index].GetTabAngle();
	return true;
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
void wxFlatNotebook::SetPageShapeAngle(int page_index, unsigned int angle)
{
	if(page_index < 0 || page_index >= (int)m_pages->m_pagesInfoVec.GetCount()) return;
	if(angle > 15) return;

	m_pages->m_pagesInfoVec[page_index].SetTabAngle(angle);
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
void wxFlatNotebook::SetAllPagesShapeAngle(unsigned int angle)
{
	if(angle > 15) return;
	for(unsigned int i = 0; i < m_pages->m_pagesInfoVec.GetCount(); i++)
	{
		m_pages->m_pagesInfoVec[i].SetTabAngle(angle);
	}
	Refresh();
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
wxSize wxFlatNotebook::GetPageBestSize()
{
	return m_pages->GetClientSize();
}
#endif // UNUSED_IDE_LIB_CODE

bool wxFlatNotebook::SetPageText(size_t page, const wxString& text)
{
	bool bVal = m_pages->SetPageText(page, text);
	m_pages->Refresh();
	return bVal;
}

#ifdef UNUSED_IDE_LIB_CODE
void wxFlatNotebook::SetPadding(const wxSize& padding)
{
	m_nPadding = padding.GetWidth();
}
#endif // UNUSED_IDE_LIB_CODE

void wxFlatNotebook::SetWindowStyleFlag(signed int style)
{
	wxPanel::SetWindowStyleFlag(style);

	if(m_pages)
	{
		// For changing the tab position (i.e. placing them top/bottom)
		// refreshing the tab container is not enough
		m_sendPageChangeEvent = false;
		SetSelection(m_pages->m_iActivePage);
		m_sendPageChangeEvent = true;
	}
}

bool wxFlatNotebook::RemovePage(size_t page, bool notify)
{
	if(page >= m_windows.GetCount())
		return false;

	// Fire a closing event
	if( notify )
	{
		wxFlatNotebookEvent event(wxEVT_COMMAND_FLATNOTEBOOK_PAGE_CLOSING, GetId());
		event.SetSelection((int)page);
		event.SetEventObject(this);
		GetEventHandler()->ProcessEvent(event);

		// The event handler allows it?
		if (!event.IsAllowed())
			return false;
	}

	Freeze();

	// Remove the requested page
	wxWindow *pageRemoved = m_windows[page];

	// If the page is the current window, remove it from the sizer
	// as well
	if((int)page == m_pages->GetSelection())
	{
		m_mainSizer->Detach(pageRemoved);
	}

	// Remove it from the array as well
	m_windows.RemoveAt(page);
	Thaw();

	m_pages->DoDeletePage(page);

	// Fire a closed event
	if( notify )
	{
		wxFlatNotebookEvent closedEvent(wxEVT_COMMAND_FLATNOTEBOOK_PAGE_CLOSED, GetId());
		closedEvent.SetSelection((int)page);
		closedEvent.SetEventObject(this);
		GetEventHandler()->ProcessEvent(closedEvent);
	}
	return true;
}

void wxFlatNotebook::SetRightClickMenu(wxMenu* menu)
{
	m_pages->m_pRightClickMenu = menu;
}

wxString wxFlatNotebook::GetPageText(size_t page)
{
	return m_pages->GetPageText(page);
}

#ifdef UNUSED_IDE_LIB_CODE
void wxFlatNotebook::SetGradientColors(const wxColour& from, const wxColour& to, const wxColour& border)
{
	m_pages->m_colorFrom = from;
	m_pages->m_colorTo   = to;
	m_pages->m_colorBorder = border;
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
void wxFlatNotebook::SetGradientColorFrom(const wxColour& from)
{
	m_pages->m_colorFrom = from;
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
void wxFlatNotebook::SetGradientColorTo(const wxColour& to)
{
	m_pages->m_colorTo   = to;
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
void wxFlatNotebook::SetGradientColorBorder(const wxColour& border)
{
	m_pages->m_colorBorder = border;
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
/// Gets first gradient colour
const wxColour& wxFlatNotebook::GetGradientColorFrom()
{
	return m_pages->m_colorFrom;
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
/// Gets second gradient colour
const wxColour& wxFlatNotebook::GetGradientColorTo()
{
	return m_pages->m_colorTo;
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
/// Gets the tab border colour
const wxColour& wxFlatNotebook::SetGradientColorBorder()
{
	return m_pages->m_colorBorder;
}
#endif // UNUSED_IDE_LIB_CODE

/// Get the active tab text
#ifdef UNUSED_IDE_LIB_CODE
const wxColour& wxFlatNotebook::GetActiveTabTextColour()
{
	return m_pages->m_activeTextColor;
}
#endif // UNUSED_IDE_LIB_CODE

/** user text (if used) this is the user API, which gets delegated 
    to the wxPageContainer class
    \brief Set the user area text and colors
    \param bg is the area's background color
    \param fg is the text color
    \param str is the string that is displayed.
*/
void wxFlatNotebook::SetUser1Text ( const wxColour &bg, const wxColour &fg, const wxString &str )
{
  m_pages->SetUser1Foreground(fg);
  m_pages->SetUser1Background(bg);
  m_pages->SetUser1String(str);
}
void wxFlatNotebook::SetUser2Text ( const wxColour &bg, const wxColour &fg, const wxString &str )
{
  m_pages->SetUser2Foreground(fg);
  m_pages->SetUser2Background(bg);
  m_pages->SetUser2String(str);
}
#ifdef UNUSED_IDE_LIB_CODE
void wxFlatNotebook::UpdateUser1Text ( const wxString &str )
{
  m_pages->SetUser1String(str);
}
void wxFlatNotebook::UpdateUser2Text ( const wxString &str )
{
  m_pages->SetUser2String(str);
}
#endif // UNUSED_IDE_LIB_CODE


void wxFlatNotebook::SetPageImageIndex(size_t page, int imgindex)
{
	m_pages->SetPageImageIndex(page, imgindex);
}

#ifdef UNUSED_IDE_LIB_CODE
int wxFlatNotebook::GetPageImageIndex(size_t page)
{
	return m_pages->GetPageImageIndex(page);
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
bool wxFlatNotebook::GetEnabled(size_t page)
{
	return m_pages->GetEnabled(page);
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
void wxFlatNotebook::Enable(size_t page, bool enabled)
{
	if(page >= m_windows.GetCount())
		return;

	m_windows[page]->Enable(enabled);
	m_pages->Enable(page, enabled);
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
const wxColour& wxFlatNotebook::GetNonActiveTabTextColour()
{
	return m_pages->m_nonActiveTextColor;
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
void wxFlatNotebook::SetNonActiveTabTextColour(const wxColour& color)
{
	m_pages->m_nonActiveTextColor = color;
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
void wxFlatNotebook::SetTabAreaColour(const wxColour& color)
{
	m_pages->m_tabAreaColor = color;
}
#endif // UNUSED_IDE_LIB_CODE

const wxColour& wxFlatNotebook::GetTabAreaColour()
{
	return m_pages->m_tabAreaColor;
}

#ifdef UNUSED_IDE_LIB_CODE
void wxFlatNotebook::SetActiveTabColour(const wxColour& color)
{
	m_pages->m_activeTabColor = color;
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
const wxColour& wxFlatNotebook::GetActiveTabColour()
{
	return m_pages->m_activeTabColor;
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
long wxFlatNotebook::GetCustomizeOptions() const {
	return m_pages->GetCustomizeOptions();
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
void wxFlatNotebook::SetCustomizeOptions(long options) {
	m_pages->SetCustomizeOptions(options);
}
#endif // UNUSED_IDE_LIB_CODE

///////////////////////////////////////////////////////////////////////////////////////////
//
//	wxPageContainer
//
///////////////////////////////////////////////////////////////////////////////////////////

BEGIN_EVENT_TABLE(wxPageContainer, wxPanel)
	EVT_PAINT(wxPageContainer::OnPaint)
	EVT_SIZE(wxPageContainer::OnSize)
	EVT_LEFT_DOWN(wxPageContainer::OnLeftDown)
	EVT_LEFT_UP(wxPageContainer::OnLeftUp)
	EVT_RIGHT_DOWN(wxPageContainer::OnRightDown)
	EVT_MIDDLE_DOWN(wxPageContainer::OnMiddleDown)
	EVT_MOTION(wxPageContainer::OnMouseMove)
	EVT_ERASE_BACKGROUND(wxPageContainer::OnEraseBackground)
	EVT_LEAVE_WINDOW(wxPageContainer::OnMouseLeave)
	EVT_ENTER_WINDOW(wxPageContainer::OnMouseEnterWindow)
	EVT_LEFT_DCLICK(wxPageContainer::OnLeftDClick)
END_EVENT_TABLE()

wxPageContainer::wxPageContainer(wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, signed int style)
: m_ImageList(NULL)
, m_iActivePage(-1)
, m_nFrom(0)
, m_pDropTarget(NULL)
, m_nLeftClickZone(wxFNB_NOWHERE)
, m_iPreviousActivePage(-1)
, m_customizeOptions(wxFNB_CUSTOM_ALL),
  m_user1Fg(),
  m_user1Bg(),
  m_user2Fg(),
  m_user2Bg(),
  m_user1String(), 
  m_user2String() //139715 VG
{
	m_pRightClickMenu = NULL;
	m_nXButtonStatus = wxFNB_BTN_NONE;
	m_nArrowDownButtonStatus = wxFNB_BTN_NONE;
	m_pParent = parent;
	m_nRightButtonStatus = wxFNB_BTN_NONE;
	m_nLeftButtonStatus = wxFNB_BTN_NONE;
	m_nTabXButtonStatus = wxFNB_BTN_NONE;
	m_customMenu = NULL;

	m_colorTo = wxColour(wxSystemSettings::GetColour(wxSYS_COLOUR_ACTIVECAPTION));
	m_colorFrom   = wxColor(*wxWHITE);
	m_activeTabColor = wxColor(*wxWHITE);
	m_activeTextColor = wxColour(wxSystemSettings::GetColour(wxSYS_COLOUR_BTNTEXT));
	m_nonActiveTextColor = wxColour(wxSystemSettings::GetColour(wxSYS_COLOUR_BTNTEXT));
	m_tabAreaColor = wxSystemSettings::GetColour(wxSYS_COLOUR_BTNFACE);

	m_user1Bg = wxColor(*wxWHITE); //139715 VG
	m_user1Fg = wxColour(wxSystemSettings::GetColour(wxSYS_COLOUR_BTNTEXT));
	m_user2Bg = wxColor(*wxWHITE); //139715 VG
	m_user2Fg = wxColour(wxSystemSettings::GetColour(wxSYS_COLOUR_BTNTEXT));

	// Set default page height, this is done according to the system font
	wxMemoryDC memDc;
	wxBitmap bmp(10, 10);
	memDc.SelectObject(bmp);

	int width, height;

#ifdef __WXGTK__
	wxFont normalFont = wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT);
	wxFont boldFont = normalFont;
	boldFont.SetWeight(wxBOLD);
	memDc.SetFont( boldFont );
#endif

	memDc.GetTextExtent(wxT("Tp"), &width, &height);
	int tabHeight = height + wxFNB_HEIGHT_SPACER; // We use 10 pixels as padding

	wxWindow::Create(parent, id, pos, wxSize(size.x, tabHeight), style | wxNO_BORDER | wxNO_FULL_REPAINT_ON_RESIZE);

	m_pDropTarget = new wxFNBDropTarget<wxPageContainer>(this, &wxPageContainer::OnDropTarget);
	SetDropTarget(m_pDropTarget);
}

wxPageContainer::~wxPageContainer(void)
{
	if(m_pRightClickMenu)
	{
		delete m_pRightClickMenu;
		m_pRightClickMenu = NULL;
	}

	if( m_customMenu )
	{
		delete m_customMenu;
		m_customMenu = NULL;
	}
}

void wxPageContainer::OnPaint(wxPaintEvent & event)
{
	wxBufferedPaintDC dc(this);
	wxFNBRendererPtr render = wxFNBRendererMgrST::Get()->GetRenderer( GetParent()->GetWindowStyleFlag() );

	render->DrawTabs(this, dc, event);
}

bool wxPageContainer::AddPage(const wxString& caption, const bool selected, const int imgindex)
{
	if(selected)
	{
		m_iPreviousActivePage = m_iActivePage;
		m_iActivePage = (int)m_pagesInfoVec.GetCount();
	}

	/// Create page info and add it to the vector
	wxPageInfo pageInfo(caption, imgindex);
	m_pagesInfoVec.Add(pageInfo);
	Refresh();
	return true;
}

bool wxPageContainer::InsertPage(size_t index, wxWindow* /*page*/, const wxString& text, bool select, const int imgindex)
{
    std::string crashLog ("Inserting page: ");
    crashLog += text.c_str();
    
    stgcore::CommUtils::CrashHandler::getInstance()->addAction(std::string(crashLog));

	if(select)
	{
		m_iPreviousActivePage = m_iActivePage;
		m_iActivePage = (int)m_pagesInfoVec.GetCount();
	}
	wxPageInfo pgInfo(text, imgindex);
//	pgInfo.SetPosition(wxPoint(1, 1));
	m_pagesInfoVec.Insert(pgInfo, index);
	Refresh();
	return true;
}

void wxPageContainer::OnSize(wxSizeEvent& WXUNUSED(event))
{
	// When resizing the control, try to fit to screen as many tabs as we we can
	signed int style = GetParent()->GetWindowStyleFlag();
	wxFNBRendererPtr render = wxFNBRendererMgrST::Get()->GetRenderer(style);
	std::vector<wxRect> vTabInfo;

	int from = 0;
	int page = GetSelection();
	for(; from<m_nFrom; from++) 
	{
		vTabInfo.clear();
		render->NumberTabsCanFit( this, vTabInfo, from );
		if(page - from >= static_cast<int>( vTabInfo.size() ))
			continue;
		break;
	}
	m_nFrom = from;
	Refresh(); // Call on paint
}

void wxPageContainer::OnMiddleDown(wxMouseEvent& event)
{
	// Test if this style is enabled
	signed int style = GetParent()->GetWindowStyleFlag();
	if(!(style & wxFNB_MOUSE_MIDDLE_CLOSES_TABS))
		return;

	wxPageInfo pgInfo;
	int tabIdx;
	int where = HitTest(event.GetPosition(), pgInfo, tabIdx);
	switch(where)
	{
	case wxFNB_TAB:
		{
            // Need to set the selection first if closing a different
            // page.  Otherwise, bad things happen.  RM 1/28/2012
            if (GetSelection() != tabIdx)
                SetSelection((size_t)tabIdx);
			DeletePage((size_t)tabIdx);
			break;
		}
	default:
		break;
	}   

	event.Skip();
}

void wxPageContainer::OnShowCustomizeDialog(wxCommandEvent &event)
{
	wxUnusedVar(event);
	wxFNBCustomizeDialog *dlg = new wxFNBCustomizeDialog(this, m_customizeOptions);
	dlg->ShowModal();
	dlg->Destroy();
}

void wxPageContainer::OnRightDown(wxMouseEvent& event)
{
	FNB_LOG_MSG(wxT("OnRightDown") << event.GetPosition().x << wxT(",") << event.GetPosition().y );
	wxPageInfo pgInfo;
	int tabIdx;
	int where = HitTest(event.GetPosition(), pgInfo, tabIdx);
	switch(where)
	{
	case wxFNB_NOWHERE:
		{
			// Incase user right clicked on 'anywhere' and style wxFNB_CUSTOM_DLG is set,
			// popup the customize dialog
			signed int style = GetParent()->GetWindowStyleFlag();
			if( style & wxFNB_CUSTOM_DLG ){
				if( !m_customMenu ){
					m_customMenu = new wxMenu();
					wxMenuItem *item = new wxMenuItem(m_customMenu, wxID_ANY, wxT("Properties..."));
					m_customMenu->Append(item);
					Connect( item->GetId(), wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler( wxPageContainer::OnShowCustomizeDialog ));
				}
				PopupMenu(m_customMenu);
			}
		}
		break;

	case wxFNB_TAB:
	case wxFNB_TAB_X:
		{
			if(!m_pagesInfoVec[tabIdx].GetEnabled())
				break;

			// Set the current tab to be active 
			// only if it's not already selected, otherwise there's an unnecessary call to 
			// Refresh() which flickers the whole window.  RM 1/26/2012
			if (GetSelection() != tabIdx)
				SetSelection((size_t)tabIdx);
 			// If the owner has defined a context menu for the tabs,
			// popup the right click menu
			if (m_pRightClickMenu)
				PopupMenu(m_pRightClickMenu);
			else
			{
				// send a message to popup a custom menu
				wxFlatNotebookEvent event(wxEVT_COMMAND_FLATNOTEBOOK_CONTEXT_MENU, GetParent()->GetId());
				event.SetSelection((int)tabIdx);
				event.SetOldSelection((int)m_iActivePage);
				event.SetEventObject(GetParent());
				GetParent()->GetEventHandler()->ProcessEvent(event);
			}
		}
		break;

	default:
		break;
	}
}

void wxPageContainer::OnLeftDown(wxMouseEvent& event)
{
	wxPageInfo pgInfo;
	int tabIdx;

	// Reset buttons status
	m_nXButtonStatus     = wxFNB_BTN_NONE;
	m_nLeftButtonStatus  = wxFNB_BTN_NONE;
	m_nRightButtonStatus = wxFNB_BTN_NONE;
	m_nTabXButtonStatus  = wxFNB_BTN_NONE;
	m_nArrowDownButtonStatus = wxFNB_BTN_NONE;

	m_nLeftClickZone = HitTest(event.GetPosition(), pgInfo, tabIdx);
	switch(m_nLeftClickZone)
	{
	case wxFNB_DROP_DOWN_ARROW:
		m_nArrowDownButtonStatus = wxFNB_BTN_PRESSED;
		Refresh();
		break;
	case wxFNB_LEFT_ARROW:
		m_nLeftButtonStatus = wxFNB_BTN_PRESSED;
		Refresh();
		break;
	case wxFNB_RIGHT_ARROW:
		m_nRightButtonStatus = wxFNB_BTN_PRESSED;
		Refresh();
		break;
	case wxFNB_X:
		m_nXButtonStatus = wxFNB_BTN_PRESSED;
		Refresh();
		break;
	case wxFNB_TAB_X:
		m_nTabXButtonStatus = wxFNB_BTN_PRESSED;
		Refresh();
		break;
	case wxFNB_TAB:
		{
			if(m_iActivePage != tabIdx)
			{
				// Incase the tab is disabled, we dont allow to choose it
				if(!m_pagesInfoVec[tabIdx].GetEnabled())
					break;

				SetSelection(tabIdx);
			}
			break;
		}
	}
}

void wxPageContainer::RotateLeft()
{
	if(m_nFrom == 0)
		return;

	// Make sure that the button was pressed before
	if(m_nLeftButtonStatus != wxFNB_BTN_PRESSED)
		return;

	m_nLeftButtonStatus = wxFNB_BTN_HOVER;

	// We scroll left with bulks of 5
	int scrollLeft = GetNumTabsCanScrollLeft();

	m_nFrom -= scrollLeft;
	if(m_nFrom < 0)
		m_nFrom = 0;

	Refresh();
	return;
}

void wxPageContainer::RotateRight()
{
	if(m_nFrom >= (int)m_pagesInfoVec.GetCount() - 1)
		return;

	// Make sure that the button was pressed before
	if(m_nRightButtonStatus != wxFNB_BTN_PRESSED)
		return;

	m_nRightButtonStatus = wxFNB_BTN_HOVER;

	// Check if the right most tab is visible, if it is
	// don't rotate right anymore
	if(m_pagesInfoVec[m_pagesInfoVec.GetCount()-1].GetPosition() != wxPoint(-1, -1))
		return;

	m_nFrom += 1;
	Refresh();
}

void wxPageContainer::OnLeftUp(wxMouseEvent& event)
{
	wxPageInfo pgInfo;
	int tabIdx;

	// forget the zone that was initially clicked
	m_nLeftClickZone = wxFNB_NOWHERE;

	int where = HitTest(event.GetPosition(), pgInfo, tabIdx);
	switch(where)
	{
	case wxFNB_LEFT_ARROW:
		{
			RotateLeft();
			break;
		}
	case wxFNB_RIGHT_ARROW:
		{
			RotateRight();
			break;
		}
	case wxFNB_X:
		{
			// Make sure that the button was pressed before
			if(m_nXButtonStatus != wxFNB_BTN_PRESSED)
				break;

			m_nXButtonStatus = wxFNB_BTN_HOVER;

			DeletePage((size_t)m_iActivePage);
			break;
		}
	case wxFNB_TAB_X:
		{
			// Make sure that the button was pressed before
			if(m_nTabXButtonStatus != wxFNB_BTN_PRESSED)
				break;

			m_nTabXButtonStatus = wxFNB_BTN_HOVER;

			DeletePage((size_t)m_iActivePage);
			break;
		}
	case wxFNB_DROP_DOWN_ARROW:
		{
			// Make sure that the button was pressed before
			if(m_nArrowDownButtonStatus != wxFNB_BTN_PRESSED)
				break;

			m_nArrowDownButtonStatus = wxFNB_BTN_NONE;

			// Refresh the button status
			wxFNBRendererPtr render = wxFNBRendererMgrST::Get()->GetRenderer( GetParent()->GetWindowStyleFlag() );
			wxClientDC dc(this);
			render->DrawDropDownArrow(this, dc);

			PopupTabsMenu();
			break;
		}
	}
	event.Skip();
}

int wxPageContainer::HitTest(const wxPoint& pt, wxPageInfo& pageInfo, int &tabIdx)
{
	wxFNBRendererPtr render = wxFNBRendererMgrST::Get()->GetRenderer( GetParent()->GetWindowStyleFlag() );
	
	//wxRect rect = GetClientRect();
	signed int style = GetParent()->GetWindowStyleFlag();

	tabIdx = -1;
	if(m_pagesInfoVec.IsEmpty())
	{
		return wxFNB_NOWHERE;
	}

       
    if ( pt.x > ( GetClientRect().GetWidth() - render->GetButtonsAreaLength(this)) ) // we are in the zone
      {	
	if ( pt.x > (GetClientRect().GetWidth() - render->GetAssetPos(5,this))
	     && pt.x < GetClientRect().GetWidth() ) // end slot
	  {
	    return wxFNB_DROP_DOWN_ARROW;
	  }
	else if ( pt.x > (GetClientRect().GetWidth() - render->GetAssetPos(4,this))
		  && pt.x < (GetClientRect().GetWidth() - render->GetAssetPos(5,this)) )
	  {
	    return wxFNB_X;
	  }
	else if ( pt.x > (GetClientRect().GetWidth() - render->GetAssetPos(3,this))
		  && pt.x < (GetClientRect().GetWidth() - render->GetAssetPos(4,this)) ) 
	  {
	    return wxFNB_RIGHT_ARROW;
	  }
	else if ( pt.x > (GetClientRect().GetWidth() - render->GetAssetPos(2,this))
		  && pt.x < (GetClientRect().GetWidth() - render->GetAssetPos(3,this)) ) 
	  {
	    return wxFNB_LEFT_ARROW;
	  }
	else if ( pt.x > (GetClientRect().GetWidth() - render->GetAssetPos(1,this))
		  && pt.x < (GetClientRect().GetWidth() - render->GetAssetPos(2,this)) ) 
	  {
	    return wxFNB_USER2;
	  }
	else if ( pt.x > (GetClientRect().GetWidth() - render->GetAssetPos(0,this))
		  && pt.x < (GetClientRect().GetWidth() - render->GetAssetPos(1,this)) ) 
	  {
	    return wxFNB_USER1;
	  }
      }
    
	// Test whether a left click was made on a tab
	bool bFoundMatch = false;
	for(size_t cur=m_nFrom; cur<m_pagesInfoVec.GetCount(); cur++)
	{
		wxPageInfo pgInfo = m_pagesInfoVec[cur];
		if(pgInfo.GetPosition() == wxPoint(-1, -1))
			continue;

		// check for mouse over tab's x button
		if( (style & wxFNB_X_ON_TAB && (int)cur == GetSelection()) )
		{
			// 'x' button exists on a tab
			if(m_pagesInfoVec[cur].GetXRect().Contains(pt))
			{
				pageInfo = pgInfo;
				tabIdx = (int)cur;
				return wxFNB_TAB_X;
			}
		}

		if(style & wxFNB_VC8)
		{
			if(m_pagesInfoVec[cur].GetRegion().Contains(pt) == wxInRegion)
			{
				if(bFoundMatch || (int)cur == GetSelection())
				{
					pageInfo = pgInfo;
					tabIdx = (int)cur;
					return wxFNB_TAB;
				}
				pageInfo = pgInfo;
				tabIdx = (int)cur;
				bFoundMatch = true;
			}
		}
		else
		{

			wxRect tabRect = wxRect(pgInfo.GetPosition().x, pgInfo.GetPosition().y, 
				pgInfo.GetSize().x, pgInfo.GetSize().y);
			if(tabRect.Contains(pt))
			{
				// We have a match
				pageInfo = pgInfo;
				tabIdx = (int)cur;
				return wxFNB_TAB;
			}
		}
	}

	if(bFoundMatch)
		return wxFNB_TAB;

	// Default
	return wxFNB_NOWHERE;
}

void wxPageContainer::SetSelection(size_t page)
{
	wxFlatNotebook* book = (wxFlatNotebook*)GetParent();
	book->SetSelection(page);
	DoSetSelection(page);
}

void wxPageContainer::DoSetSelection(size_t page)
{
	// Make sure that the selection is visible
	if(page < m_pagesInfoVec.GetCount())
	{
		//! fix for tabfocus
		wxWindow* da_page = ((wxFlatNotebook *)m_pParent)->GetPage(page);
		if ( da_page!=NULL )
			da_page->SetFocus();
	}

	if( !IsTabVisible(page) )
	{
		FNB_LOG_MSG( wxT("Tab ") << (int)page << wxT(" is not visible"));
		FNB_LOG_MSG( wxT("m_nFrom=") << m_nFrom << wxT(", Selection=") << (int)page );

		// Try to remove one tab from start and try again
		if( !CanFitToScreen(page) )
		{
			if( m_nFrom > (int)page )
				m_nFrom = (int)page;
			else
			{
				while( m_nFrom < (int)page )
				{
					m_nFrom++;
					if( CanFitToScreen(page) )
						break;
				}
			}
			FNB_LOG_MSG( wxT("Adjusting m_nFrom to=") << m_nFrom);
		}
	}
	else
	{
		FNB_LOG_MSG( wxT("Tab ") << (int)page << wxT(" is visible"));
	}
	Refresh();
}

void wxPageContainer::DeletePage(size_t page)
{
	wxFlatNotebook* book = (wxFlatNotebook*)GetParent();
	book->DeletePage(page);
	book->Refresh();
}

bool wxPageContainer::IsTabVisible(size_t page)
{
	int iPage = (int)page;
	int iLastVisiblePage = GetLastVisibleTab();

	return iPage <= iLastVisiblePage && iPage >= m_nFrom;
}

void wxPageContainer::DoDeletePage(size_t page)
{
	// Remove the page from the vector
	wxFlatNotebook* book = (wxFlatNotebook*)GetParent();
	m_pagesInfoVec.RemoveAt(page);

	// Armel Asselin's patch
	int newActivePageIndex = m_iActivePage, newPreviousPageIndex = m_iPreviousActivePage;
	// if the "previous page" is after the deleted page, decrement the index
	if (m_iPreviousActivePage > (int)page)
	{
		newPreviousPageIndex = m_iPreviousActivePage-1;
	}
	else if (m_iPreviousActivePage == (int)page)
	{
		newPreviousPageIndex = -1;
	}
	
	// same thing with the active page
	if (m_iActivePage > (int)page || (unsigned)page >= m_pagesInfoVec.Count())
	{
		newActivePageIndex = m_iActivePage-1;
	}
	else if (m_iActivePage == (int)page)
	{
		newActivePageIndex = newPreviousPageIndex;
 	}

	m_iActivePage = newActivePageIndex;
	m_iPreviousActivePage = newPreviousPageIndex;
	if (m_iActivePage == m_iPreviousActivePage)
		m_iPreviousActivePage = -1;

	// The delete page was the last first on the array,
	// but the book still has more pages, so we set the
	// active page to be the first one (0)
	if(m_iActivePage < 0 && !m_pagesInfoVec.empty())
	{
		m_iPreviousActivePage = -1;
		m_iActivePage = 0;
	}

	// Refresh the tabs
	if(m_iActivePage >= 0)
	{
		book->SetForceSelection(true);
		book->SetSelection(m_iActivePage);
		book->SetForceSelection(false);
	}

	if(m_pagesInfoVec.empty())
	{
		// Erase the page container drawings
		wxClientDC dc(this);
		dc.Clear();
	}
}

void wxPageContainer::DeleteAllPages()
{
	m_iActivePage = -1;
	m_iPreviousActivePage = -1;
	m_nFrom = 0;
	m_pagesInfoVec.Clear();

	// Erase the page container drawings
	wxClientDC dc(this);
	dc.Clear();
}

void wxPageContainer::OnMouseMove(wxMouseEvent& event)
{
	if (!m_pagesInfoVec.empty() && IsShown())
	{
		const int xButtonStatus = m_nXButtonStatus;
		const int xTabButtonStatus = m_nTabXButtonStatus;
		const int rightButtonStatus = m_nRightButtonStatus;
		const int leftButtonStatus = m_nLeftButtonStatus;
		const int dropDownButtonStatus = m_nArrowDownButtonStatus;

		signed int style = GetParent()->GetWindowStyleFlag();
 
		m_nXButtonStatus = wxFNB_BTN_NONE;
		m_nRightButtonStatus = wxFNB_BTN_NONE;
		m_nLeftButtonStatus = wxFNB_BTN_NONE;
		m_nTabXButtonStatus = wxFNB_BTN_NONE;
		m_nArrowDownButtonStatus = wxFNB_BTN_NONE;

		wxPageInfo pgInfo;
		int tabIdx;

		int where = HitTest(event.GetPosition(), pgInfo, tabIdx);
		switch ( where )
		{
		case wxFNB_X:
			if (event.LeftIsDown())
			{
				m_nXButtonStatus = (m_nLeftClickZone==wxFNB_X) ? wxFNB_BTN_PRESSED : wxFNB_BTN_NONE;
			}
			else
			{
				m_nXButtonStatus = wxFNB_BTN_HOVER;
			}
			break;
		case wxFNB_DROP_DOWN_ARROW:
			if (event.LeftIsDown())
			{
				m_nArrowDownButtonStatus = (m_nLeftClickZone == wxFNB_DROP_DOWN_ARROW) ? wxFNB_BTN_PRESSED : wxFNB_BTN_NONE;
			}
			else
			{
				m_nArrowDownButtonStatus = wxFNB_BTN_HOVER;
			}
			break;
		case wxFNB_TAB_X:
			if (event.LeftIsDown())
			{
				m_nTabXButtonStatus = (m_nLeftClickZone==wxFNB_TAB_X) ? wxFNB_BTN_PRESSED : wxFNB_BTN_NONE;
			}
			else
			{
				m_nTabXButtonStatus = wxFNB_BTN_HOVER;
			}
			break;
		case wxFNB_RIGHT_ARROW:
			if (event.LeftIsDown())
			{
				m_nRightButtonStatus = (m_nLeftClickZone==wxFNB_RIGHT_ARROW) ? wxFNB_BTN_PRESSED : wxFNB_BTN_NONE;
			}
			else
			{
				m_nRightButtonStatus = wxFNB_BTN_HOVER;
			}
			break;

		case wxFNB_LEFT_ARROW:
			if (event.LeftIsDown())
			{
				m_nLeftButtonStatus = (m_nLeftClickZone==wxFNB_LEFT_ARROW) ? wxFNB_BTN_PRESSED : wxFNB_BTN_NONE;
			}
			else
			{
				m_nLeftButtonStatus = wxFNB_BTN_HOVER;
			}
			break;

		case wxFNB_TAB:
			// Call virtual method for showing tooltip
			ShowTabTooltip(tabIdx);
			if(!GetEnabled((size_t)tabIdx))
			{
				// Set the cursor to be 'No-entry'
				::wxSetCursor(wxCURSOR_NO_ENTRY);
			}

			// Support for drag and drop
			if(event.Dragging() && !(style & wxFNB_NODRAG))
			{
				wxFNBDragInfo draginfo(this, tabIdx);
				wxFNBDragInfoDataObject dataobject(wxDataFormat(wxT("wxFNB")));
				dataobject.SetData(sizeof(wxFNBDragInfo), &draginfo);
				wxFNBDropSource dragSource(this);
				dragSource.SetData(dataobject);
				dragSource.DoDragDrop(wxDrag_DefaultMove);
			}
			break;
		default:
			m_nTabXButtonStatus = wxFNB_BTN_NONE;
			break;
		}

		const bool bRedrawX = m_nXButtonStatus != xButtonStatus;
		const bool bRedrawDropArrow = m_nArrowDownButtonStatus != dropDownButtonStatus;
		const bool bRedrawRight = m_nRightButtonStatus != rightButtonStatus;
		const bool bRedrawLeft = m_nLeftButtonStatus != leftButtonStatus;
		const bool bRedrawTabX = m_nTabXButtonStatus != xTabButtonStatus;
		
		wxFNBRendererPtr render = wxFNBRendererMgrST::Get()->GetRenderer( GetParent()->GetWindowStyleFlag() );

		if (bRedrawX || bRedrawRight || bRedrawLeft || bRedrawTabX || bRedrawDropArrow)
		{
			wxClientDC dc(this);
			if (bRedrawX)
			{
				render->DrawX(this, dc);
			}
			if (bRedrawLeft)
			{
				render->DrawLeftArrow(this, dc);
			}
			if (bRedrawRight)
			{
				render->DrawRightArrow(this, dc);
			}
			if (bRedrawTabX)
			{
				render->DrawTabX(this, dc, pgInfo.GetXRect(), tabIdx, m_nTabXButtonStatus);
			}
			if (bRedrawDropArrow)
			{
				render->DrawDropDownArrow(this, dc);
			}
		}
	}
	event.Skip();
}

int wxPageContainer::GetLastVisibleTab()
{
	int i;
	if( m_nFrom < 0)
		return -1;

	for(i=m_nFrom; i<(int)m_pagesInfoVec.GetCount(); i++)
	{
		if(m_pagesInfoVec[i].GetPosition() == wxPoint(-1, -1))
			break;
	}
	return (i-1);
}

int wxPageContainer::GetNumTabsCanScrollLeft()
{
	if( m_nFrom - 1 >= 0){
		return 1;
	} else {
		return 0;
	}
}

bool wxPageContainer::IsDefaultTabs()
{
	signed int style = GetParent()->GetWindowStyleFlag();
	bool res = (style & wxFNB_VC71) || (style & wxFNB_FANCY_TABS) || (style & wxFNB_VC8);
	return !res;
}

void wxPageContainer::AdvanceSelection(bool bForward)
{
	int nSel = GetSelection();

	if(nSel < 0)
		return;

	int nMax = (int)GetPageCount() - 1;
	if ( bForward )
		SetSelection(nSel == nMax ? 0 : nSel + 1);
	else
		SetSelection(nSel == 0 ? nMax : nSel - 1);
}


void wxPageContainer::OnMouseLeave(wxMouseEvent& event)
{
	m_nLeftButtonStatus = wxFNB_BTN_NONE;
	m_nXButtonStatus = wxFNB_BTN_NONE;
	m_nRightButtonStatus = wxFNB_BTN_NONE;
	m_nTabXButtonStatus = wxFNB_BTN_NONE;
	m_nArrowDownButtonStatus = wxFNB_BTN_NONE;

	signed int style = GetParent()->GetWindowStyleFlag();
	wxFNBRendererPtr render = wxFNBRendererMgrST::Get()->GetRenderer(style);

	wxClientDC dc(this);
	render->DrawX(this, dc);
	render->DrawLeftArrow(this, dc);
	render->DrawRightArrow(this, dc);
	if(GetSelection() != -1 && IsTabVisible((size_t)GetSelection()))
	{
		render->DrawTabX(this, dc, m_pagesInfoVec[GetSelection()].GetXRect(), GetSelection(), m_nTabXButtonStatus);
	}

	event.Skip();
}

void wxPageContainer::OnMouseEnterWindow(wxMouseEvent& event)
{
	m_nLeftButtonStatus = wxFNB_BTN_NONE;
	m_nXButtonStatus = wxFNB_BTN_NONE;
	m_nRightButtonStatus = wxFNB_BTN_NONE;
	m_nLeftClickZone = wxFNB_BTN_NONE;
	m_nArrowDownButtonStatus = wxFNB_BTN_NONE;

	event.Skip();
}

void wxPageContainer::ShowTabTooltip(int tabIdx)
{
	wxWindow *pWindow = ((wxFlatNotebook *)m_pParent)->GetPage(tabIdx);
	if( pWindow )
	{
		wxToolTip *pToolTip = pWindow->GetToolTip();
		if(pToolTip && pToolTip->GetWindow() == pWindow)
			SetToolTip(pToolTip->GetTip());
	}
}

void wxPageContainer::SetPageImageIndex(size_t page, int imgindex)
{
	if(page < m_pagesInfoVec.GetCount())
	{
		m_pagesInfoVec[page].SetImageIndex(imgindex);
		Refresh();
	}
}

int wxPageContainer::GetPageImageIndex(size_t page)
{
	if(page < m_pagesInfoVec.GetCount())
	{
		return m_pagesInfoVec[page].GetImageIndex();
	}
	return -1;
}

wxDragResult wxPageContainer::OnDropTarget(wxCoord x, wxCoord y, int nTabPage, wxWindow * wnd_oldContainer)
{
	// Disable drag'n'drop for disabled tab
	if(!((wxPageContainer *)wnd_oldContainer)->m_pagesInfoVec[nTabPage].GetEnabled())
		return wxDragCancel;

	wxLogTrace(wxTraceMask(), _("Old Page Index = %i"), nTabPage);
	wxPageContainer * oldContainer = (wxPageContainer *)wnd_oldContainer;
	int nIndex = -1;
	wxPageInfo pgInfo;
	int where = HitTest(wxPoint(x, y), pgInfo, nIndex);
	wxLogTrace(wxTraceMask(), _("OnDropTarget: index by HitTest = %i"), nIndex);
	wxFlatNotebook * oldNotebook = (wxFlatNotebook *)oldContainer->GetParent();
	wxFlatNotebook * newNotebook = (wxFlatNotebook *)GetParent();

	if(oldNotebook == newNotebook)
	{
		if(nTabPage >= 0)
		{
			switch(where)
			{
			case wxFNB_TAB:
				MoveTabPage(nTabPage, nIndex);
				break;
			case wxFNB_NOWHERE:
				{
				}
				break;
			default:
				break;
			}
		}
	}
	else if ( GetParent()->GetWindowStyleFlag() & wxFNB_ALLOW_FOREIGN_DND )
	{
#if defined(__WXMSW__) || defined(__WXGTK__)
		if(nTabPage >= 0)
		{
			wxWindow * window = oldNotebook->GetPage(nTabPage);
			if(window)
			{
				wxString caption = oldContainer->GetPageText(nTabPage);

				// Pass the image to the new container
				// incase that the new container (this) does not have image list we dont pass the image
				// to the new notebook
				int newIndx( wxNOT_FOUND );

				if( m_ImageList ) 
				{
					int imageindex = oldContainer->GetPageImageIndex(nTabPage);
					if( imageindex >= 0 )
					{
						wxBitmap bmp( (*oldContainer->GetImageList())[imageindex] );
						m_ImageList->Add( bmp );
						newIndx = static_cast<int>(m_ImageList->GetCount() - 1);
					}
				}
				
				oldNotebook->RemovePage( nTabPage );
				window->Reparent( newNotebook );
				newNotebook->InsertPage(nIndex, window, caption, true, newIndx);
			}
		}
#endif
	}
	return wxDragMove;
}

void wxPageContainer::MoveTabPage(int nMove, int nMoveTo)
{
	if(nMove == nMoveTo)
		return;

	else if(nMoveTo < (int)((wxFlatNotebook *)m_pParent)->GetWindows().GetCount())
		nMoveTo++;

	m_pParent->Freeze();
	// Remove the window from the main sizer
	int nCurSel = ((wxFlatNotebook *)m_pParent)->GetPages()->GetSelection();
	((wxFlatNotebook *)m_pParent)->GetMainSizer()->Detach(((wxFlatNotebook *)m_pParent)->GetWindows().Item(nCurSel));
	((wxFlatNotebook *)m_pParent)->GetWindows().Item(nCurSel)->Hide();

	wxWindow *pWindow = ((wxFlatNotebook *)m_pParent)->GetWindows().Item(nMove);
	((wxFlatNotebook *)m_pParent)->GetWindows().RemoveAt(nMove);
	((wxFlatNotebook *)m_pParent)->GetWindows().Insert(pWindow, nMoveTo-1);

	wxPageInfo pgInfo = m_pagesInfoVec[nMove];

	m_pagesInfoVec.RemoveAt( nMove );
	m_pagesInfoVec.Insert(pgInfo, nMoveTo - 1);

	// Add the page according to the style
	wxBoxSizer* pSizer = ((wxFlatNotebook *)m_pParent)->GetMainSizer();
	signed int style = GetParent()->GetWindowStyleFlag();


	if(style & wxFNB_BOTTOM)
	{
		pSizer->Insert(0, pWindow, 1, wxEXPAND);
	}
	else
	{
		// We leave a space of 1 pixel around the window
		pSizer->Add(pWindow, 1, wxEXPAND);
	}
	pWindow->Show();

	pSizer->Layout();
	m_iActivePage = nMoveTo-1;
	m_iPreviousActivePage = -1;
	DoSetSelection(m_iActivePage);
//	Refresh();
	m_pParent->Thaw();
}

bool wxPageContainer::CanFitToScreen(size_t page)
{
	// Incase the from is greater than page,
	// we need to reset the m_nFrom, so in order
	// to force the caller to do so, we return false
	if(m_nFrom > (int)page)
		return false;

	signed int style = GetParent()->GetWindowStyleFlag();
	wxFNBRendererPtr render = wxFNBRendererMgrST::Get()->GetRenderer(style);
	std::vector<wxRect> vTabInfo;
	render->NumberTabsCanFit( this, vTabInfo );

	if(static_cast<int>(page) - m_nFrom >= static_cast<int>( vTabInfo.size() ))
		return false;
	return true;
}

int wxPageContainer::GetNumOfVisibleTabs()
{
	int i=m_nFrom;
	int counter = 0;
	for(; i<(int)m_pagesInfoVec.GetCount(); i++, ++counter)
	{
		if(m_pagesInfoVec[i].GetPosition() == wxPoint(-1, -1))
			break;
	}
	return counter;
}

bool wxPageContainer::GetEnabled(size_t page)
{
	if(page >= m_pagesInfoVec.GetCount())
		return true;	// Seems strange, but this is the default
	return m_pagesInfoVec[page].GetEnabled();
}

void wxPageContainer::Enable(size_t page, bool enabled)
{
	if(page >= m_pagesInfoVec.GetCount())
		return ;
    m_pagesInfoVec[page].Enable(enabled);
    return;
}

wxColor wxPageContainer::GetSingleLineBorderColor()
{
	if(HasFlag(wxFNB_FANCY_TABS))
		return m_colorFrom;
	return *wxWHITE;
}

bool wxPageContainer::HasFlag(int flag)
{
	signed int style = GetParent()->GetWindowStyleFlag();
	bool res = style & flag ? true : false;
	return res;
}

#ifdef UNUSED_IDE_LIB_CODE
void wxPageContainer::ClearFlag(int flag)
{
	long style = GetParent()->GetWindowStyleFlag();
	style &= ~( flag );
	wxWindowBase::SetWindowStyleFlag(style);
}
#endif // UNUSED_IDE_LIB_CODE

bool wxPageContainer::TabHasImage(int tabIdx)
{
	if(m_ImageList)
		return m_pagesInfoVec[tabIdx].GetImageIndex() != -1;
	return false;
}

void wxPageContainer::OnLeftDClick(wxMouseEvent& event)
{
	wxPageInfo pgInfo;
	int tabIdx;
	int where = HitTest(event.GetPosition(), pgInfo, tabIdx);
	switch(where)
	{
	case wxFNB_RIGHT_ARROW:
		RotateRight();
		break;
	case wxFNB_LEFT_ARROW:
		RotateLeft();
		break;
	case wxFNB_TAB:
		if(HasFlag(wxFNB_DCLICK_CLOSES_TABS))
		{
			DeletePage((size_t)tabIdx);
		}
		break;
	case wxFNB_X:
		{
			OnLeftDown(event);
		}
		break;
	default:
		event.Skip();
		break;
	}
}

void wxPageContainer::PopupTabsMenu()
{
	wxMenu popupMenu;

	for(size_t i=0; i<m_pagesInfoVec.GetCount(); i++)
	{
		wxPageInfo pi = m_pagesInfoVec[i];
		wxMenuItem *item = new wxMenuItem(&popupMenu, static_cast<int>(i), pi.GetCaption(), pi.GetCaption(), wxITEM_NORMAL);

		// This code is commented, since there is an alignment problem with wx2.6.3 & Menus
//		if( TabHasImage(static_cast<int>(i)) )
//			item->SetBitmaps( (*m_ImageList)[pi.GetImageIndex()] );

		popupMenu.Append( item );
	}

	// connect an event handler to our menu
	popupMenu.Connect(wxID_ANY, wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler(wxPageContainer::OnTabMenuSelection), NULL, this);
	PopupMenu( &popupMenu );
}

void wxPageContainer::OnTabMenuSelection(wxCommandEvent &event)
{
	int selection = event.GetId();
	static_cast<wxFlatNotebook*>(m_pParent)->SetSelection( (size_t)selection );
}

// Draw small arrow at the place that the tab will be placed
void wxPageContainer::DrawDragHint()
{
	// get the index of tab that will be replaced with the dragged tab
	wxPageInfo info;
	int tabIdx;
	wxPoint pt = ::wxGetMousePosition();
    wxPoint client_pt = ScreenToClient(pt);
	HitTest(client_pt, info, tabIdx);
	wxFNBRendererMgrST::Get()->GetRenderer( GetParent()->GetWindowStyleFlag() )->DrawDragHint(this, tabIdx);
}

#ifdef UNUSED_IDE_LIB_CODE
void wxPageContainer::SetCustomizeOptions(long options)
{
	m_customizeOptions = options;
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
long wxPageContainer::GetCustomizeOptions() const
{
	return m_customizeOptions;
}
#endif // UNUSED_IDE_LIB_CODE



// source file xh_fnb.cpp
/////////////////////////////////////////////////////////////////////////////
// Name:        xh_fnb.cpp
// Purpose:     XRC resource for wxFlatNotebook
// Author:      Armel Asselin
// Created:     2006/10/30
// RCS-ID:      $Id: $
// Copyright:   (c) 2006 Armel Asselin (copied from Vaclav Slavik xh_notbk)
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////
 
#if wxUSE_XRC

 

IMPLEMENT_DYNAMIC_CLASS(wxFlatNotebookXmlHandler, wxXmlResourceHandler)

wxFlatNotebookXmlHandler::wxFlatNotebookXmlHandler()
: wxXmlResourceHandler(), m_isInside(false), m_notebook(NULL)
{
    XRC_ADD_STYLE(wxFNB_DEFAULT_STYLE);
    XRC_ADD_STYLE(wxFNB_VC71);
    XRC_ADD_STYLE(wxFNB_FANCY_TABS);
    XRC_ADD_STYLE(wxFNB_TABS_BORDER_SIMPLE);
    XRC_ADD_STYLE(wxFNB_NO_X_BUTTON);
    XRC_ADD_STYLE(wxFNB_NO_NAV_BUTTONS);
    XRC_ADD_STYLE(wxFNB_MOUSE_MIDDLE_CLOSES_TABS);
    XRC_ADD_STYLE(wxFNB_BOTTOM);
    XRC_ADD_STYLE(wxFNB_NODRAG);
    XRC_ADD_STYLE(wxFNB_VC8);
    XRC_ADD_STYLE(wxFNB_X_ON_TAB);
    XRC_ADD_STYLE(wxFNB_BACKGROUND_GRADIENT);
    XRC_ADD_STYLE(wxFNB_COLORFUL_TABS);
    XRC_ADD_STYLE(wxFNB_DCLICK_CLOSES_TABS);
    XRC_ADD_STYLE(wxFNB_SMART_TABS);
    XRC_ADD_STYLE(wxFNB_DROPDOWN_TABS_LIST);
    XRC_ADD_STYLE(wxFNB_ALLOW_FOREIGN_DND);

    AddWindowStyles();
}

wxObject *wxFlatNotebookXmlHandler::DoCreateResource()
{
    if (m_class == wxT("notebookpage"))
    {
        wxXmlNode *n = GetParamNode(wxT("object"));

        if ( !n )
            n = GetParamNode(wxT("object_ref"));

        if (n)
        {
            bool old_ins = m_isInside;
            m_isInside = false;
            wxObject *item = CreateResFromNode(n, m_notebook, NULL);
            m_isInside = old_ins;
            wxWindow *wnd = wxDynamicCast(item, wxWindow);

            if (wnd)
            {
                m_notebook->AddPage(wnd, GetText(wxT("label")),
                                         GetBool(wxT("selected")));
                if ( HasParam(wxT("bitmap")) )
                {
                    wxBitmap bmp = GetBitmap(wxT("bitmap"), wxART_OTHER);
                    wxFlatNotebookImageList *imgList = m_notebook->GetImageList();
                    if ( imgList == NULL )
                    {
                        imgList = new wxFlatNotebookImageList ( );
                        m_notebook->SetImageList( imgList );
                    }
                    imgList->Add(bmp);
                    m_notebook->SetPageImageIndex(m_notebook->GetPageCount()-1, (int)imgList->Count()-1 );
                }
            }
            else
                wxLogError(wxT("Error in resource."));
            return wnd;
        }
        else
        {
            wxLogError(wxT("Error in resource: no control within notebook's <page> tag."));
            return NULL;
        }
    }

    else
    {
        XRC_MAKE_INSTANCE(nb, wxFlatNotebook)

        nb->Create(m_parentAsWindow,
                   GetID(),
                   GetPosition(), GetSize(),
                   GetStyle(wxT("style")),
                   GetName());

        SetupWindow(nb);

        wxFlatNotebook *old_par = m_notebook;
        m_notebook = nb;
        bool old_ins = m_isInside;
        m_isInside = true;
        CreateChildren(m_notebook, true/*only this handler*/);
        m_isInside = old_ins;
        m_notebook = old_par;

        return nb;
    }
}

bool wxFlatNotebookXmlHandler::CanHandle(wxXmlNode *node)
{
    return ((!m_isInside && IsOfClass(node, wxT("wxFlatNotebook"))) ||
            (m_isInside && IsOfClass(node, wxT("notebookpage"))));
}

#endif // wxUSE_XRC && wxUSE_NOTEBOOK
// end xh_fnb.cpp
