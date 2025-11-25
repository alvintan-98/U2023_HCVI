////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright (C) 2003 by LTX,                //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//  LTX reserves all rights, title and interest with respect to copying,          //
//  modification or the distribution of such software programs and associated     //
//  documentation.                                                                //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////

#ifndef _DigitalToolbars_hxx_
#define _DigitalToolbars_hxx_
 
#include <stdio.h>
#include <stdlib.h>

#ifndef _XtIntrinsic_h
#include <X11/Intrinsic.h>
#endif
#include <X11/cursorfont.h>
#include <Xm/ScrollBar.h>
#include <Xm/AtomMgr.h>
#include <X11/Xlib.h>
#include <Xm/Xm.h>
#include <evm_toolbar.hxx>

#ifndef PM_CACHE_HXX
#include <pm_cache.hxx>
#endif

#ifndef  Spreadsheet_H
#endif

#ifndef _undo_hxx_
#endif



// were gonna hide the toolbar setup stuff here, shhhhhhhhh

static const char * back_xpm[] = {
"16 16 2 1 0 0",
" 	s none	m none	c none",
".	s iconColor1	m black	c black",
"                ",
"                ",
"        .       ",
"       ..       ",
"      ...       ",
"     ....       ",
"    .........   ",
"   ..........   ",
"  ...........   ",
"   ..........   ",
"    .........   ",
"     ....       ",
"      ...       ",
"       ..       ",
"        .       ",
"                "};

static const char * blank_xpm[] = {
"16 16 1 1 -1 -1",
" 	s iconColor1	m black	c black",
"                ",
"                ",
"                ",
"                ",
"                ",
"                ",
"                ",
"                ",
"                ",
"                ",
"                ",
"                ",
"                ",
"                ",
"                ",
"                "};

static const char * blankdoc_xpm[] = {
"16 16 3 1",
" 	s None	c None",
"`	c  #000000",
"a	c  #ffffff",
"                ",
"  ````````      ",
"  `aaaaaa``     ",
"  `aaaaaa`a`    ",
"  `aaaaaa````   ",
"  `aaaaaaaaa`   ",
"  `aaaaaaaaa`   ",
"  `aaaaaaaaa`   ",
"  `aaaaaaaaa`   ",
"  `aaaaaaaaa`   ",
"  `aaaaaaaaa`   ",
"  `aaaaaaaaa`   ",
"  `aaaaaaaaa`   ",
"  ```````````   ",
"                ",
"                "};

static const char* comment_xpm[] = { 
"16 16 9 1", 
"  c None", 
"! c #000000", 
"# c #333366", 
"$ c #6600CC", 
"% c #CC9933", 
"& c #CCCC33", 
"' c #5F5F5F", 
"( c #969696", 
") c #FFFFFF", 
"  ' ' ' ' '     ", 
"'''''''''''''   ", 
"')')')')')')'   ", 
"')))))))))))'   ", 
"')))))))))))'  !", 
"')((((((((()' !$", 
"')))))))))))'!$#", 
"')((((((((()!$##", 
"'))))))))))!$##!", 
"')((((((((!!!#! ", 
"'))))))))!&%!!  ", 
"')((((((!&%%!   ", 
"'))))))!!!!!!   ", 
"')((((!(((()'   ", 
"')))))))))))'   ", 
"'''''''''''''   "};
 
static const char * copy_xpm[] = {
"16 16 3 1",
" 	s None	c None",
"`	c  #000000",
"a	c  #ffffff",
"                ",
"``````          ",
"`aaaa``         ",
"`a``a`a`        ",
"`aaaa```````    ",
"`a```a`aaaa``   ",
"`aaaaa`a``a`a`  ",
"`a`````aaaa```` ",
"`aaaaa`a```aaa` ",
"`a`````aaaaaaa` ",
"`aaaaa`a`````a` ",
"```````aaaaaaa` ",
"      `a`````a` ",
"      `aaaaaaa` ",
"      ````````` ",
"                "};

static const char * cut_xpm[] = {
"16 16 3 1 0 0",
" 	s None	c None",
".	c black",
"X	c red",
"                ",
"     .   .      ",
"     .   .      ",
"     .   .      ",
"     .. ..      ",
"      . .       ",
"      ...       ",
"       .        ",
"      XXX       ",
"      X XXX     ",
"    XXX X  X    ",
"   X  X X  X    ",
"   X  X X  X    ",
"   X  X  XX     ",
"    XX          ",
"                "};

static const char * find_xpm[] = {
"16 16 3 1 -1 -1",
" 	s none	m none	c none",
".	s iconColor1	m black	c black",
"X	s iconColor6	m white	c yellow",
"                ",
"                ",
"   ...   ...    ",
"   .X.   .X.    ",
"   ...   ...    ",
"  ..... .....   ",
"  .X... .X...   ",
" .............  ",
"..X...X..X..... ",
"..X...X..X..... ",
"..X......X..... ",
"....... ....... ",
".X...     .X... ",
".X...     .X... ",
".....     ..... ",
"                "};

static const char * forward_xpm[] = {
"16 16 2 1 0 0",
" 	s none	m none	c none",
".	s iconColor1	m black	c black",
"                ",
"                ",
"      .         ",
"      ..        ",
"      ...       ",
"      ....      ",
"  .........     ",
"  ..........    ",
"  ...........   ",
"  ..........    ",
"  .........     ",
"      ....      ",
"      ...       ",
"      ..        ",
"      .         ",
"                "};

static const char * func_xpm[] = {
"16 16 3 1 0 0",
" 	s none	m none	c none",
".	s iconColor1	m black	c black",
"X	c #999999999999",
"    ...X        ",
"   .....X       ",
"  ..X  ..       ",
"  ..X           ",
"  ..X           ",
"   ..X          ",
"   ...X         ",
"    ..X         ",
"  ....X..X      ",
" ........X      ",
" ..X....X..X ..X",
"    ..XX ..X ..X",
"    ..X    ..X  ",
"    ..X    ..X  ",
".X....X  ..X ..X",
" ....X   ..X ..X"};

static const char * open_xpm[] = {
"16 16 6 1",
" 	s None	c None",
"`	c  #000000",
"a	c  #ffff9b",
"b	c  #ad8800",
"c	c  #ffffff",
"d	c  #0000ff",
"                ",
"         ddd    ",
"        d   d d ",
"             dd ",
" ```        ddd ",
"`ccc```````     ",
"`aaaaaaaaa`     ",
"`aaaaaaaaa`     ",
"`aaaa```````````",
"`aaa`bbbbbbbbb` ",
"`aa`bbbbbbbbb`  ",
"`a`bbbbbbbbb`   ",
"``bbbbbbbbb`    ",
"```````````     ",
"                ",
"                "};

static const char * paste_xpm[] = {
"16 16 6 1",
" 	s None	c None",
"`	c  #000000",
"a	c  #c6c6c6",
"b	c  #848484",
"c	c  #ffffff",
"d	c  #debd9c",
"     ````       ",
" `````cc`````   ",
"`ddd`cccc`ddd`  ",
"`db`aaaaaa`bd`  ",
"`db````````bd`  ",
"`dddddddddddd`  ",
"`dddddddddddd`  ",
"`ddddd````````  ",
"`ddddd`ccccc``  ",
"`ddddd`c```c`c` ",
"`ddddd`ccccc``` ",
"`ddddd`c```ccc` ",
"`ddddd`ccccccc` ",
"`ddddd`c`````c` ",
" ``````ccccccc` ",
"      ````````` "};

static const char * printer_xpm[] = {
"16 16 4 1",
" 	s None	c None",
"`	c  #000000",
"a	c  #ffff9c",
"b	c  #ffffff",
"                ",
"      ````````` ",
"      `bbbbbbb` ",
"      `b````bb` ",
"     `bbbbbbb`  ",
"     `b````bb```",
"    `bbbbbbb`aa`",
"  ```````````a``",
" `aaaaaaaaaaa`b`",
"````````````````",
"`aaaaaaaaaaaaaa`",
"`aaaaaaaa```aaa`",
"`aaaaaaaaaaaaaa`",
" `````````````a`",
"  `aaaaaaaaa`a` ",
"  ````````````  "};

static const char * redo_xpm[] = {
"16 16 3 1 0 0",
" 	s none	m none	c none",
".	c #FFFF00000000",
"X	s iconColor3	m black	c red",
"                ",
"                ",
"      ....      ",
"    ........    ",
"   ...    ...   ",
"   ..      ..   ",
"  ..        ..  ",
"  ..        ..  ",
"  ..        ..  ",
"  ..     X  ..  ",
"   ..    . ..   ",
"   ..    ....   ",
"         ...    ",
"         ....X  ",
"                ",
"                "};

static const char * ev_savegeo_xpm[] = {
"16 16 6 1 0 0",
" 	s iconColor1	m black	c black",
".	s none	m none	c none",
"X	s iconGray1	m white	c #dededededede",
"o	s iconGray8	m black	c #212121212121",
"O	s iconColor5	m black	c blue",
"+	s iconColor2	m white	c white",
"    ........    ",
" XXX........XXX ",
" X .......... X ",
" X.ooooooooo .X ",
"...oOOOOOOOOo...",
"...oOOOOOOOOo...",
"...oOOOOOOOOo...",
"...o++++++++o...",
"...o++++++++o...",
"...o++++++++o...",
"...o++++++++o...",
"...o++++++++o...",
" X.oooooooooo.X ",
" X .......... X ",
" XXX........XXX ",
"    ........    "};

static const char * ev_simulator_xpm[] = {
"25 25 8 1 0 0",
" 	s none	m none	c none",
".	s iconGray8	m black	c #212121212121",
"X	c #dfdfdfdfcece",
"o	s iconGray2	m white	c #bdbdbdbdbdbd",
"O	s iconColor1	m black	c black",
"+	c #B3B3E1E1B3B3",
"@	c #B3B3C3C3E1E1",
"#	s iconColor2	m white	c white",
" ..                   .. ",
".XX.                 .XX.",
".XoX.................XoX.",
".XXXXXXXXXXXXXXXXXXXXXXX.",
" .XXXXXXO++OOO+OOOXXXXX. ",
"  .XXXXO+O+O+++O+XXXXX.  ",
"  .XXXXO+O+OO++OO+XXXX.  ",
"  .XXX+O+O+O+++O+++XXX.  ",
"  .XX+++O++O+++O++++XX.  ",
"  .X+++++++++++++++++X.  ",
"  .X+++++++@@@+++++++X.  ",
"  .X++++++@#@#@++++++X.  ",
"  .X++++++@@#@@++++++X.  ",
"  .X++++++@#@#@++++++X.  ",
"  .X+++++++@@@+++++++X.  ",
"  .X+++++++++++++++++X.  ",
"  .XX+O++O+O++O+OOO+XX.  ",
"  .XXXO++O+OO+O+O++XXX.  ",
"  .XXXO++O+O+OO+OOXXXX.  ",
"  .XXXOX+O+O++O+OXXXXX.  ",
"  .XXXOOXO+O++O+OOOXXX.  ",
" .XXXXXXXXXXXXXXXXXXXXX. ",
".XoXX...............XXoX.",
".XXX.               .XXX.",
" ...                 ... "};

static const char * sysenums_xpm[] = {
"16 16 5 1 0 0",
" 	s none	m none	c none",
".	s iconColor1	m black	c black",
"X	s iconColor7	m white	c cyan",
"o	s iconColor8	m black	c magenta",
"O	s iconColor2	m white	c white",
"   .............",
"  .XXXXXXXXXXX..",
" .XXXXXXXXXXX.o.",
".............oo.",
".OOOOOOOOOOO.oo.",
".OOO.OOOOOOO.oo.",
".OOO.OOOOOOO.oo.",
".OOO.OO....O.oo.",
".OOO.OOOOOOO.oo.",
".OOOOOOOOOOO.oo.",
".OO..OOOOOOO.oo.",
".OOOO.O....O.oo.",
".OOO.OOOOOOO.oo.",
".OO...OOOOOO.o. ",
".OOOOOOOOOOO..  ",
".............   "};

static const char * sysexpr_xpm[] = {
"16 16 5 1 0 0",
" 	s none	m none	c none",
".	s iconColor1	m black	c black",
"X	s iconColor5	m black	c blue",
"o	s iconColor3	m black	c red",
"O	s iconColor6	m white	c yellow",
"    ............",
"   .XXXXXXXXXX..",
"  .XXXXXXXXXX.o.",
" .XXXXXXXXXX.oo.",
"............ooo.",
".OOOOOOOOOO.ooo.",
".OO.......O.ooo.",
".OO.OOOOOOO.ooo.",
".OO.O.OOO.O.ooo.",
"..O.OO.O.OO.ooo.",
"..O.OOO.OOO.ooo.",
"..O.OO.O.OO.ooo.",
".O..O.OOO.O.oo. ",
".O..OOOOOOO.o.  ",
".OOOOOOOOOO..   ",
"............    "};

static const char * ev_tester_xpm[] = {
"25 25 10 1 0 0",
" 	s none	m none	c none",
".	s iconGray8	m black	c #212121212121",
"X	c #DFDFDFDFCECE",
"o	c #050577770505",
"O	s iconColor1	m black	c black",
"+	c #AAAAEEEEAAAA",
"@	c #AAAAEEEEAAAA",
"#	c #050566660505",
"$	c #77777777E1E1",
"%	s iconColor2	m white	c white",
" ...                 ... ",
".XXX.   ooooooooo   .XXX.",
".XOXX.oo+++++++++oo.XXOX.",
".XXXXo+++O++O++O+++oXXXX.",
".XXXo+++O+O+OO+O++++oXXX.",
" .Xo++++O+O+O+OO+++++oX. ",
"  o+O+++O@O+O++O++++O+o  ",
"  oO+O++@O@+O@+O+++O+Oo  ",
" o++O+++@+@###@@++++O++o ",
" o+O+O++@+#$$$#@+++O+O+o ",
" o++O++++#$%$%$#++++O++o ",
" o+O+O+++#$$%$$#+++O+O+o ",
" o++O++++#$%$%$#++++O++o ",
" o+O+O++++#$$$#++++O@O+o ",
" o++O+@++@@###@+@@@+O++o ",
" o+O+@O++O+O@@O+OOO@+Oo  ",
"  o+O+O++O+OO@O+O@++O+o  ",
"  o+++O++O+O+OO+OO+++o.  ",
"  .o++O@+O+O++O+O@@++o.  ",
"  .Xo+OO+O+O++O+OOO+oX.  ",
" .XXXoo++++++++++++oXXX. ",
".XXXXXXo++++++++++oXXXXX.",
".XOXXX..o+++++++oo.XXXOX.",
".XXXX.   ooooooo   .XXXX.",
" ....               .... "};

static const char* uenums_xpm[] = {
"16 16 4 1",
"  c None",
"! c #000000",
"# c #FFBC79",
"$ c #FFFFFF",
"                ",
"  !!!           ",
" !$$$!          ",
"!$$$$$!    !    ",
"!$$$$$!    !  !!",
"!$$$$$!    !    ",
" !$$$!     !    ",
"  !!!           ",
"!!!!!!!!        ",
"!######!  !!    ",
"!######!    ! !!",
"!######!   !    ",
"!######!  !!!   ",
"!######!        ",
"!######!        ",
"!!!!!!!!        "};

static const char* ufunc_xpm[] = {
"16 16 4 1",
"  c None",
"! c #000000",
"# c #FFB591",
"$ c #FFFFFF",
"           !!   ",
"  !!!     !  !  ",
" !$$$!   !      ",
"!$$$$$!  !      ",
"!$$$$$!   !     ",
"!$$$$$!   !     ",
" !$$$!     !    ",
"  !!!      !    ",
"!!!!!!!! !!!!!  ",
"!######!   !    ",
"!######!   !    ",
"!######!   !    ",
"!######!   ! ! !",
"!######!   !  ! ",
"!######! ! ! ! !",
"!!!!!!!!  !     "};

static const char * undo_xpm[] = {
"16 16 2 1 0 0",
" 	s none	m none	c none",
".	s iconColor5	m black	c blue",
"                ",
"                ",
"      ....      ",
"    ........    ",
"   ...    ...   ",
"   ..      ..   ",
"  ..        ..  ",
"  ..        ..  ",
"  ..        ..  ",
"  ..  .     ..  ",
"   .. .         ",
"   ....         ",
"    ...         ",
"  .....         ",
"                ",
"                "};

static const char * zoomin_xpm[] = {
"16 16 3 1 0 0",
" 	s none	m none	c none",
".	s iconColor1	m black	c black",
"X	s iconColor2	m white	c white",
"                ",
"    ....        ",
"  ..XXXX..      ",
"  .XX..XX.      ",
" .XXX..XXX.     ",
" .X......X.     ",
" .X......X.     ",
" .XXX..XXX.     ",
"  .XX..XX.      ",
"  ..XXXX..      ",
"    ....  ..    ",
"          ...   ",
"           ...  ",
"            ... ",
"             .. ",
"                "};

static const char * zoomout_xpm[] = {
"16 16 3 1 0 0",
" 	s none	m none	c none",
".	s iconColor1	m black	c black",
"X	s iconColor2	m white	c white",
"                ",
"    ....        ",
"  ..XXXX..      ",
"  .XXXXXX.      ",
" .XXXXXXXX.     ",
" .X......X.     ",
" .X......X.     ",
" .XXXXXXXX.     ",
"  .XXXXXX.      ",
"  ..XXXX..      ",
"    ....  ..    ",
"          ...   ",
"           ...  ",
"            ... ",
"             .. ",
"                "};


static const char *icosetup_xpm[] = {
"16 15 3 1 0 0",
" 	s iconGray3	m white	c #adadadadadad",
".	s iconColor2	m white	c white",
"X	s iconColor1	m black	c black",
"                ",
"                ",
"................",
".XXXXXXXXXX.XXX.",
"................",
".XXXXXXXXXX.XX..",
"................",
".XXXXXXXXXX.XXX.",
"................",
".XXXXXXXXXX.XX..",
"................",
".XXXXXXXXXX.....",
"................",
".XXXXXXXXXX.....",
"................"};


static const char * icodlog_xpm[] = {
"16 15 4 1 0 0",
" 	s iconColor1	m black	c black",
".	s iconColor4	m white	c green",
"X	s iconColor6	m white	c yellow",
"o	s iconColor2	m white	c white",
"                ",
"      .....     ",
"      .   .     ",
" ......   ....  ",
"                ",
"                ",
"   XXXXXXXXXX   ",
"   X        X   ",
"   XXXXXXXXXX   ",
"                ",
"                ",
" oo   o     oo  ",
" ooo ooo   ooo  ",
"   ooo  oooo    ",
"                "};


static const char * icopat_xpm[] = {
"16 15 4 1 0 0",
" 	s iconColor1	m black	c black",
".	s iconColor4	m white	c green",
"X	s iconColor6	m white	c yellow",
"o	s iconColor2	m white	c white",
"                ",
"                ",
"  XXXXXX     X  ",
" XX    XX   XX  ",
" XX    XX   XX  ",
" XX    XX   XX  ",
" XXXXXXX    XX  ",
" XX         XX  ",
" XX         XX  ",
" XX    XXXXXXX  ",
" XX   XX    XX  ",
" XX   XX    XX  ",
" XX   XX    XX  ",
" X     XXXXXX   ",
"                "};

static const char * icohw_xpm[] = {
"16 15 4 1 0 0",
" 	s iconColor1	m black	c black",
".	s iconColor4	m white	c green",
"X	s iconColor6	m white	c yellow",
"o	s iconColor2	m white	c white",
"XXXXXXXXXXXXXXXX",
"XXXXXXXXXXXXXXXX",
"XX XXXXXXXXXXXXX",
"XX XXXXXXXXXXXXX",
"XX XXXXXXXXXXXXX",
"XX XXXXXXXXXXXXX",
"XX XXXXX XXXXX X",
"XX   XXX XX XX X",
"XX XX XX XX XX X",
"XX XX XX XX XX X",
"XX XX XX X   X X",
"XX XX XX  XXX  X",
"XX XX XXXXXXXXXX",
"XXXXXXXXXXXXXXXX",
"XXXXXXXXXXXXXXXX" };


static const char * icomem_xpm[] = {
"16 15 4 1 0 0",
" 	s iconColor1	m black	c black",
".	s iconColor4	m white	c green",
"X	s iconColor6	m white	c yellow",
"o	s iconColor2	m white	c white",
"................",
"................",
"... ........ ...",
"...  ......  ...",
"...   ....   ...",
"...   ....   ...",
"...  . .. .  ...",
"...  . .. .  ...",
"...  . .. .  ...",
"...  ..  ..  ...",
"...  ......  ...",
"...  ......  ...",
"... ........ ...",
"................",
"................" };



// Add tool bar types. 
enum {
    TB_STANDARD = 0,
    TB_DIGITAL_TOOL,
    TB_EXECUTE,
    TB_PATTERN,
    TB_FORMULA,
    TB_STATUS
};

// Local tool bar status .
enum {
    TB_STANDARD_SHOW = 0, TB_STANDARD_HIDE
};

// Arbitrarily set the max number of toolbars.
#define MAX_TOOLBARS     7
#define SEPARATOR_WIDTH 15

// this datastructure provides one stop shopping for the various
// tool bar buttons. There are several pixmaps and tips that we
// we need to track and keep in sync.
struct ToolBarConfig {
    const char * name;                  // the name that will appear
    const char **pixmap_data; // data for the embedded PIXMAP, for our button when armed
    const char * tip;                   // tip to add to our button
    int          button_type;
    int          id;                    // could be cache id or menu id
    XtCallbackProc activateCallback;    // toolbar item's callback function
};

// variables for the tool bars
extern evm_toolbar *Toolbarx;               // digital tool's toolbar
extern pm_cache *Tb_icons;               // tool bar icons...

extern ToolBarConfig Standard_tb_config[];

extern Widget BackButton;
extern Widget ForwardButton;

#endif

