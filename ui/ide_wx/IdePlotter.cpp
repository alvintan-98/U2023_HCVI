/////////////////////////////////////////////////////////////////////////////
// Name:        IdePlotter.cpp
// Purpose:     Data Analysis and Display viewing component
// Author:      Val Greene
// Licence:	LTXC Licence
/////////////////////////////////////////////////////////////////////////////
#ifndef IDEAPPLICATION_H
#include "IdeApplication.h"
#endif

#ifndef IDEFRAME_H
#endif
 
#ifndef IDEPLOTTER_H
#endif

#ifndef DAHANDLE_H
#endif

#ifndef ICONSUPPORTH
#endif

#ifndef DEVICE_HXX
#include <Device.hxx>
#endif

#include "IdeApplicationSerialize.h"

#include <wx/clipbrd.h>
#include <wx/dataobj.h>
#include <wx/arrimpl.cpp>
#include <wx/datetime.h>

#include "cosmlib/numeric/Random.h"
// 144051 vsargsya 2013-05-17
#include <wx/wfstream.h>
#include "crash_handler/CrashHandler.h"
#include "common/idelib_wx/IconSupport.h"

const char* svTypeName ( SV_TYPE foo ); // helper from IdeDebugService.cpp
const char* svConfigName ( SV_CONFIG cfg );

bool GetSiteVar (BasicVar &var, UTL::SITE site, BasicVar &siteVar);
bool GetSVSiteInfo (BasicVar &var, const UTL::SITE *&sites, int &nsites);


/* XPM */
static const char *daad_all_xpm[]={
  "12 12 6 1",
  ". c #000000",
  "a c #1f1f1f",
  "b c #333333",
  "d c #5c5c5c",
  "c c #999999",
  "# c #ffffff",
  "............",
  "............",
  "..########..",
  "..abbbbbba..",
  "..#######c..",
  "..#######c..",
  "..#######c..",
  "..#######c..",
  "..#######c..",
  "..#ccccccd..",
  "............",
  "............"};

/* XPM */
static const char *daad_grid_xpm[]={
  "12 12 5 1",
  ". c #000000",
  "a c #585858",
  "c c #5c5c5c",
  "# c #808080",
  "b c #999999",
  "............",
  "..#######...",
  ".#aaaaaaab..",
  ".#aaaaaaab..",
  ".#aaaaaaab..",
  ".#aaaaaaab..",
  ".#aaaaaaab..",
  ".#aaaaaaab..",
  ".#aaaaaccb..",
  "..bbbbbbb...",
  "............",
  "............"};


/* XPM */
static const char *daad_x_xpm[]={
  "12 12 8 1",
  ". c #000000",
  "a c #141414",
  "d c #1f1f1f",
  "c c #292929",
  "f c #333333",
  "b c #585858",
  "e c #d6d6d6",
  "# c #ffffff",
  "............",
  ".##a....a##.",
  ".b##....##c.",
  "..d##..##d..",
  "....###e....",
  "....f##f....",
  "....####....",
  "...##dd##...",
  ".a##....##a.",
  ".##d....d##.",
  "............",
  "............"};

/* XPM */
static const char *daad_freeze_xpm[]={
"12 12 8 1",
". c #000000",
"f c #585858",
"d c #808000",
"c c #a0a0a0",
"a c #c3c3c3",
"b c #dcdcdc",
"e c #ffff00",
"# c #ffffff",
"............",
"....###a....",
"...#....a...",
"...#....b...",
"...#....c...",
"...#....c...",
"...deeeed...",
"...de..ed...",
"...de..ed...",
"...ddffdd...",
"...dddddd...",
"............"};


/* XPM */
static const char *daad_add_xpm[]={
  "16 16 2 1",
  ". c None",
  "# c #00c000",
  "................",
  "......####......",
  "......####......",
  "......####......",
  "......####......",
  "......####......",
  ".##############.",
  ".##############.",
  ".##############.",
  ".##############.",
  "......####......",
  "......####......",
  "......####......",
  "......####......",
  "......####......",
  "................"};

/* XPM */
static const char *daad_save_xpm[]={
  "16 16 7 1",
  ". c None",
  "e c #000000",
  "a c #004040",
  "c c #008080",
  "b c #00c0c0",
  "f c #00ffff",
  "d c #ffffff",
  "................",
  "..aaaaaaaaaaaa..",
  ".bcccccccccccca.",
  ".bcddddddddddca.",
  ".bcddddddddddca.",
  ".bcddddddddddca.",
  ".bcddddddddddca.",
  ".bcddddddddddca.",
  ".bcddddddddddca.",
  ".bcccccccccccca.",
  ".bcccccccccccca.",
  ".bcccddddddccca.",
  ".bcccdeedddcca..",
  ".bcccdeedddcca..",
  "..bffddddddaa...",
  "................"};
 
/* XPM */
static const char *daad_clear_xpm[]={
  "16 16 4 1",
  ". c None",
  "b c #800000",
  "a c #c00000",
  "c c #ff0000",
  "................",
  "................",
  "..ab........ca..",
  "..aab......caa..",
  "...aab....caa...",
  "....aab..caa....",
  ".....aaaaaa.....",
  "......aaaa......",
  "......aaaa......",
  ".....caaaab.....",
  "....caa..aab....",
  "...caa....aab...",
  "..caa......aab..",
  "..aa........aa..",
  "................",
  "................"};
 
/* XPM */
static const char *daad_fly_xpm[]={
  "12 12 2 1",
  ". c #000000",
  "# c #ffffff",
  "............",
  "............",
  "............",
  "............",
  ".#########..",
  "..#######...",
  "...#####....",
  "....###.....",
  ".....#......",
  "............",
  "............",
  "............"};

/* XPM */
static const char *daad_newplot_xpm[]={
  "16 16 8 1",
  ". c None",
  "a c #004040",
  "# c #008000",
  "d c #008080",
  "c c #00c0c0",
  "b c #00ff00",
  "e c #c0ffc0",
  "f c #c0ffff",
  "..........###...",
  "..aaaaaaaa#b#a..",
  ".cdddddd###b###.",
  ".cdddddd#bbebb#.",
  ".cdddffd###b###.",
  ".cddffffdd#b#da.",
  ".cdffdffdd###fa.",
  ".cffdddffddddfa.",
  ".cfddddffdddffa.",
  ".cddddddffddffa.",
  ".cdddddddffffda.",
  ".cddddddddffdda.",
  ".cdddddddddddda.",
  ".cdddddddddddda.",
  "..cccccccccccc..",
  "................"};

/* XPM */
static const char *daad_newtext_xpm[]={
  "16 16 9 1",
  "e c None",
  ". c None",
  "g c #000000",
  "# c #008000",
  "b c #00ff00",
  "a c #808000",
  "c c #c0c000",
  "f c #c0ffc0",
  "d c #ffffc0",
  "..........###...",
  "..aaaaaaaa#b#a..",
  ".cdddddd###b###.",
  "ecdddddd#bbfbb#.",
  "ecdggdgd###b###.",
  "ecddgdggdd#b#da.",
  "ecdddddddd###da.",
  "ecdddddddddddda.",
  "ecdggdgddggdgda.",
  "ecdgdddgdgddgda.",
  "ecdddddddddddda.",
  "ecdddddddddddda.",
  "ecdggdgdggdgdda.",
  ".cdddddddddddda.",
  "..cccccccccccc..",
  "................"};


/* XPM */
static const char *icon_closer_xpm[]={
/* columns rows colors chars-per-pixel */
"18 16 12 1",
"  c black",
". c #636371719494",
"X c #84848E8EA5A5",
"o c #CECED3D3DEDE",
"O c #E7E7E7E7F7F7",
"+ c #E7E7EBEBF7F7",
"@ c #E7E7EBEBFFFF",
"# c #E7E7EFEFFFFF",
"$ c #EFEFEFEFFFFF",
"% c #EFEFF3F3FFFF",
"& c #FFFFFBFBFFFF",
"* c None",
/* pixels */
"**XXXXXXXXXXXXXX**",
"*X&&&&&&&&&&&&&&X*",
"X&OOO++++@@@@@##oX",
"X&OO++++@@@@@##$oX",
"X&O+++.@@@.@##$$oX",
"X&+++...@...#$$$oX",
"X&+++@.....#$$$$oX",
"X&++@@@...#$$$$$oX",
"X&@@@@.....$$$$$oX",
"X&@@@...$...$$$%oX",
"X&@@@#.$$$.$$$%%oX",
"X&@@##$$$$$$$%%%oX",
"X&@##$$$$$$$%%%%oX",
"X&##$$$$$$$%%%%%oX",
"*XooooooooooooooX*",
"**XXXXXXXXXXXXXX**"
};


/* XPM */
static const char *icon_clear_xpm[]={ 
/* columns rows colors chars-per-pixel */
"18 16 86 1",
"  c black",
". c #6E6E6D6D6F6F",
"X c #6F6F6F6F7171",
"o c #777776767878",
"O c #636371719494",
"+ c #5A5A7676C5C5",
"@ c #6B6B7676C4C4",
"# c #62627D7DD1D1",
"$ c #73738080C0C0",
"% c #79798686C1C1",
"& c #7B7B8888C4C4",
"* c #84848E8EA5A5",
"= c #89899292AEAE",
"- c #8C8C9595ABAB",
"; c #8D8D9494AAAA",
": c #8E8E9595ABAB",
"> c #85859393BCBC",
", c #89899494B0B0",
"< c #92929898ADAD",
"1 c #94949B9BAFAF",
"2 c #97979E9EB7B7",
"3 c #9797A0A0BBBB",
"4 c #9D9DA2A2B2B2",
"5 c #A0A0A5A5B2B2",
"6 c #AEAEB3B3BEBE",
"7 c #82828C8CC0C0",
"8 c #87879B9BCDCD",
"9 c #89899A9AC4C4",
"0 c #8D8D9898C6C6",
"q c #86869B9BDEDE",
"w c #92929898C2C2",
"e c #93939B9BCCCC",
"r c #98989D9DC3C3",
"t c #9A9A9E9EC3C3",
"y c #9B9B9F9FC2C2",
"u c #9898A1A1C0C0",
"i c #9292A0A0DEDE",
"p c #8A8AA0A0E6E6",
"a c #8F8FA5A5E3E3",
"s c #9393A2A2E0E0",
"d c #9D9DB3B3E6E6",
"f c #B7B7BDBDD1D1",
"g c #BABABEBED6D6",
"h c #B4B4C5C5FDFD",
"j c #CDCDBCBCCECE",
"k c #C0C0C1C1D6D6",
"l c #C1C1C3C3D6D6",
"z c #C2C2C6C6DCDC",
"x c #C4C4C5C5DADA",
"c c #CECED3D3DEDE",
"v c #D7D7C2C2C8C8",
"b c #D2D2C1C1D2D2",
"n c #D7D7C6C6D7D7",
"m c #D7D7C6C6D8D8",
"M c #D7D7C7C7D9D9",
"N c #D8D8C7C7D8D8",
"B c #DFDFCACAD0D0",
"V c #DFDFCCCCD7D7",
"C c #D9D9C8C8DADA",
"Z c #D9D9C9C9DADA",
"A c #DADAC8C8DDDD",
"S c #DCDCCACADBDB",
"D c #DFDFCCCCD9D9",
"F c #D3D3D6D6EAEA",
"G c #D6D6DADAE5E5",
"H c #D9D9D9D9EAEA",
"J c #DADADCDCE9E9",
"K c #DFDFDFDFEFEF",
"L c #EBEBCFCFD8D8",
"P c #E5E5C7C7E6E6",
"I c #E4E4D3D3E6E6",
"U c #E7E7D6D6E8E8",
"Y c #E8E8D7D7E9E9",
"T c #EEEEDEDEEFEF",
"R c #E1E1E1E1F1F1",
"E c #E7E7E7E7F7F7",
"W c #E7E7EBEBF7F7",
"Q c #E7E7EBEBFFFF",
"! c #E7E7EFEFFFFF",
"~ c #EDEDEDEDFDFD",
"^ c #EFEFEFEFFFFF",
"/ c #EFEFF3F3FFFF",
"( c #F3F3E2E2F4F4",
") c #FDFDF4F4FDFD",
"_ c #FFFFFBFBFFFF",
"` c None",
/* pixels */
"``**************``",
"`*______________*`",
"*_EEEWWWWQygQQ!!c*",
"*_EEWWWWzehiy!!^c*",
"*_EWWQQyadO8q&g^c*",
"*_WWW30pOOOOO+@Rc*",
"*_WW4JaOOOOOOOO^c*",
"*_G5))S>OOOOOO$Yc*",
"*_.))PNL6OOOO%x^c*",
"*_X)(UnjLuOO>F^/c*",
"*_o)InNmv9#w~^//c*",
"*_f1TNbmD,,/^///c*",
"*_!!:AUU:k^^////c*",
"*_!!F2<;^^^/////c*",
"`*cccccccccccccc*`",
"``**************``"
};
 

/* XPM */
static const char *icon_maximize_xpm[]={ 
/* columns rows colors chars-per-pixel */
"18 16 12 1",
"  c black",
". c #636371719494",
"X c #84848E8EA5A5",
"o c #CECED3D3DEDE",
"O c #E7E7E7E7F7F7",
"+ c #E7E7EBEBF7F7",
"@ c #E7E7EBEBFFFF",
"# c #E7E7EFEFFFFF",
"$ c #EFEFEFEFFFFF",
"% c #EFEFF3F3FFFF",
"& c #FFFFFBFBFFFF",
"* c None",
/* pixels */
"**XXXXXXXXXXXXXX**",
"*X&&&&&&&&&&&&&&X*",
"X&OOO++++@@@@@##oX",
"X&OO++++@@@@@##$oX",
"X&O++.......##$$oX",
"X&+++.......#$$$oX",
"X&+++.......$$$$oX",
"X&++@.@@@##.$$$$oX",
"X&@@@.@##$$.$$$$oX",
"X&@@@.##$$$.$$$%oX",
"X&@@@.......$$%%oX",
"X&@@##$$$$$$$%%%oX",
"X&@##$$$$$$$%%%%oX",
"X&##$$$$$$$%%%%%oX",
"*XooooooooooooooX*",
"**XXXXXXXXXXXXXX**"
};


/* XPM */
static const char *icon_unmaximize_xpm[]={ 
/* columns rows colors chars-per-pixel */
"18 16 16 1",
"  c #636371719494",
". c #84848E8EA5A5",
"X c #8C8C9696ADAD",
"o c #8C8C9696B5B5",
"O c #8C8C9A9AB5B5",
"+ c #94949A9AB5B5",
"@ c #CECED3D3DEDE",
"# c #E7E7E7E7F7F7",
"$ c #E7E7EBEBF7F7",
"% c #E7E7EBEBFFFF",
"& c #E7E7EFEFFFFF",
"* c #EFEFEFEFFFFF",
"= c #EFEFF3F3FFFF",
"- c #FFFFFBFBFFFF",
"; c gray100",
": c None",
/* pixels */
"::..............::",
":.--------------.:",
".-###$$$$%%%%%&&@.",
".-##$$$Xooooo&&*@.",
".-#$$$$%%%%%O&**@.",
".-$$$      &O***@.",
".-$$$      &+***@.",
".-$$%      *+***@.",
".-%%% %&&* *+***@.",
".-%%% &&** ****=@.",
".-%%%      ***==@.",
".-%%&&*******===@.",
".-%&&*******====@.",
".-&&*******=====@.",
":.@@@@@@@@@@@@@@.:",
"::..............::"
};


/* XPM */
static const char *icon_settings_xpm[]={ 
/* columns rows colors chars-per-pixel */
"18 16 39 1",
"  c black",
". c #636371719494",
"X c #7B7B8787A7A7",
"o c #7D7D8989A8A8",
"O c #7E7E8A8AA8A8",
"+ c #7E7E8A8AAAAA",
"@ c #84848E8EA5A5",
"# c #81818C8CACAC",
"$ c #82828D8DACAC",
"% c #84848F8FAEAE",
"& c #84849090AEAE",
"* c #85859191AEAE",
"= c #86869090AEAE",
"- c #8A8A9595B2B2",
"; c #8B8B9696B3B3",
": c #9696A0A0BDBD",
"> c #9C9CA6A6C3C3",
", c #A3A3ACACC8C8",
"< c #A5A5B0B0C9C9",
"1 c #A9A9B0B0C9C9",
"2 c #B2B2BDBDD4D4",
"3 c #B6B6BEBED2D2",
"4 c #B7B7BDBDD4D4",
"5 c #C2C2C9C9DBDB",
"6 c #C5C5C9C9DFDF",
"7 c #C5C5CCCCDFDF",
"8 c #CECED3D3DEDE",
"9 c #CDCDD3D3E3E3",
"0 c #CDCDD3D3EAEA",
"q c #D3D3D6D6EAEA",
"w c #DADADFDFF4F4",
"e c #E7E7E7E7F7F7",
"r c #E7E7EBEBF7F7",
"t c #E7E7EBEBFFFF",
"y c #E7E7EFEFFFFF",
"u c #EFEFEFEFFFFF",
"i c #EFEFF3F3FFFF",
"p c #FFFFFBFBFFFF",
"a c None",
/* pixels */
"aa@@@@@@@@@@@@@@aa",
"a@pppppppppppppp@a",
"@peee;.*3ttt0X..8@",
"@peerr.o:tt0$...8@",
"@po5rw,.ot0#...$8@",
"@poo.,>.ot%...$q8@",
"@p5o....+t*..$qu8@",
"@pr9oo+....**quu8@",
"@pttttt<...1uuuu8@",
"@ptttty<...16uui8@",
"@pttty2.6u...6ii8@",
"@ptty2.4uu6...7i8@",
"@ptt2.4uuuu6...i8@",
"@pyy.4uuuuui7..;8@",
"a@88888888888888@a",
"aa@@@@@@@@@@@@@@aa"
};

 
/* XPM */
static const char *icon_minimize_xpm[]={ 
/* columns rows colors chars-per-pixel */
"18 16 12 1",
"  c black",
". c #636371719494",
"X c #84848E8EA5A5",
"o c #CECED3D3DEDE",
"O c #E7E7E7E7F7F7",
"+ c #E7E7EBEBF7F7",
"@ c #E7E7EBEBFFFF",
"# c #E7E7EFEFFFFF",
"$ c #EFEFEFEFFFFF",
"% c #EFEFF3F3FFFF",
"& c #FFFFFBFBFFFF",
"* c None",
/* pixels */
"**XXXXXXXXXXXXXX**",
"*X&&&&&&&&&&&&&&X*",
"X&OOO++++@@@@@##oX",
"X&OO++++@@@@@##$oX",
"X&O++++@@@@@##$$oX",
"X&++++@@@@@##$$$oX",
"X&+++@@@@@##$$$$oX",
"X&++@@@@@##$$$$$oX",
"X&@@@.......$$$$oX",
"X&@@@.......$$$%oX",
"X&@@@.......$$%%oX",
"X&@@##$$$$$$$%%%oX",
"X&@##$$$$$$$%%%%oX",
"X&##$$$$$$$%%%%%oX",
"*XooooooooooooooX*",
"**XXXXXXXXXXXXXX**"
}; 


/* XPM */
static const char *icon_locked_xpm[]={ 
/* columns rows colors chars-per-pixel */
"18 16 36 1",
"  c black",
". c #494952526565",
"X c #4C4C54546464",
"o c #4D4D54546464",
"O c #4F4F5A5A7373",
"+ c #4F4F5A5A7474",
"@ c #787852525757",
"# c #7A7A53535656",
"$ c #626270709292",
"% c #878752525252",
"& c #989854545151",
"* c #898967677676",
"= c #96966D6D6E6E",
"- c #96966E6E6E6E",
"; c #ABAB64645D5D",
": c #ABAB65655D5D",
"> c #A1A177777777",
", c #B2B26B6B6464",
"< c #C2C27A7A7171",
"1 c #C9C982827878",
"2 c #84848E8EA5A5",
"3 c #AAAA81818282",
"4 c #B5B58B8B8C8C",
"5 c #BBBB83838080",
"6 c #C4C48C8C8A8A",
"7 c #E5E59E9E9696",
"8 c #E5E59F9F9898",
"9 c #E5E59E9E9A9A",
"0 c #E5E5A0A09A9A",
"q c #E5E5ADADAEAE",
"w c #E5E5B0B0AEAE",
"e c #EBEBBFBFC2C2",
"r c #CECED3D3DEDE",
"t c #EBEBC2C2C2C2",
"y c #FFFFFBFBFFFF",
"u c None",
/* pixels */
"uu22222222222222uu",
"u2yyyyyyyyyyyyyy2u",
"2y8887<+**+5qqqqr2",
"2y8871$$.X$$6qqtr2",
"2y877&*3qq4*%qttr2",
"2y777$@qqqq#$tetr2",
"2y777*Xqqqqo*eeer2",
"2y778*XqqqqX*eeer2",
"2y8,**********>tr2",
"2y8:**********-tr2",
"2y9:**********-tr2",
"2y9:**********-tr2",
"2y8:**********-tr2",
"2y8:**********-tr2",
"u2rrrrrrrrrrrrrr2u",
"uu22222222222222uu"
};


/* XPM */
static const char *icon_unlocked_xpm[]={ 
/* columns rows colors chars-per-pixel */
"18 16 31 1",
"  c black",
". c #494952526565",
"X c #4C4C54546464",
"o c #4D4D54546464",
"O c #4D4D58586E6E",
"+ c #4F4F5A5A7373",
"@ c #4F4F5A5A7474",
"# c #626270709292",
"$ c #727277778686",
"% c #727279798686",
"& c #757579798686",
"* c #75757A7A8686",
"= c #7B7B82829393",
"- c #818185859393",
"; c #858587879393",
": c #84848E8EA5A5",
"> c #8A8A9595B3B3",
", c #92929696A3A3",
"< c #A1A1A4A4ADAD",
"1 c #A1A1A4A4B2B2",
"2 c #AFAFB3B3BCBC",
"3 c #AFAFB3B3C2C2",
"4 c #CECED3D3DEDE",
"5 c #E7E7E7E7F7F7",
"6 c #E7E7EBEBF7F7",
"7 c #E7E7EBEBFFFF",
"8 c #E7E7EFEFFFFF",
"9 c #EFEFEFEFFFFF",
"0 c #EFEFF3F3FFFF",
"q c #FFFFFBFBFFFF",
"w c None",
/* pixels */
"ww::::::::::::::ww",
"w:qqqqqqqqqqqqqq:w",
":q5556<+##@177884:",
":q5562##.X##38894:",
":q566O#,771#.8994:",
":q666#.7777X#9994:",
":q666>=7778X#9994:",
":q667777788X#9994:",
":q7-##########;94:",
":q7$##########&04:",
":q7$##########&04:",
":q8%##########&04:",
":q7$##########&04:",
":q8%##########*04:",
"w:44444444444444:w",
"ww::::::::::::::ww"
};
 

/* XPM */
static const char *icon_plot_xpm[]={ 
/* columns rows colors chars-per-pixel */
"18 16 23 1",
"  c black",
". c #636371719494",
"X c #71717D7D9E9E",
"o c #7D7D8989A8A8",
"O c #7D7D8989A9A9",
"+ c #7D7D8A8AA9A9",
"@ c #7F7F8A8AA9A9",
"# c #84848E8EA5A5",
"$ c #94949D9DB9B9",
"% c #A5A5AEAEC5C5",
"& c #A5A5AEAEC9C9",
"* c #A5A5B0B0C9C9",
"= c #A9A9B0B0C9C9",
"- c #A9A9B2B2C9C9",
"; c #CECED3D3DEDE",
": c #E7E7E7E7F7F7",
"> c #E7E7EBEBF7F7",
", c #E7E7EBEBFFFF",
"< c #E7E7EFEFFFFF",
"1 c #EFEFEFEFFFFF",
"2 c #EFEFF3F3FFFF",
"3 c #FFFFFBFBFFFF",
"4 c None",
/* pixels */
"44##############44",
"4#33333333333333#4",
"#3:::>>>>,,,,<<<;#",
"#3:o.o>>,,,,O.o1;#",
"#3:.%.,,,,,,.&.1;#",
"#3>.%.,,,,,<.=.1;#",
"#3>.%.,,,,<<.=.1;#",
"#3>.&.,...<1.=.1;#",
"#3,.&.<.&.11.=.1;#",
"#3,.&.<.=.o1X=.2;#",
"#3,.&.2.=$.XX=.2;#",
"#3,.&...======.2;#",
"#3..&=======--.2;#",
"#3<<111111122222;#",
"4#;;;;;;;;;;;;;;#4",
"44##############44"
};


/* XPM HTML ICON */
static const char *icon_present_xpm[]={ 
/* columns rows colors chars-per-pixel */
"18 16 48 1",
"  c black",
". c #636371719494",
"X c #75758282A2A2",
"o c #76768282A2A2",
"O c #7D7D8989A8A8",
"+ c #7D7D8A8AA9A9",
"@ c #7F7F8A8AA9A9",
"# c #84848E8EA5A5",
"$ c #86869292AEAE",
"% c #86869292B1B1",
"& c #86869393B1B1",
"* c #88889393B1B1",
"= c #8F8F9A9AB8B8",
"- c #92929B9BB8B8",
"; c #9898A2A2BFBF",
": c #9C9CA5A5BBBB",
"> c #A1A1AAAAC6C6",
", c #A1A1ACACC6C6",
"< c #A4A4ACACC6C6",
"1 c #A9A9B2B2C9C9",
"2 c #A9A9B2B2CDCD",
"3 c #A9A9B4B4CDCD",
"4 c #AEAEB4B4CDCD",
"5 c #B6B6BBBBCDCD",
"6 c #BBBBC5C5DBDB",
"7 c #C0C0C6C6D4D4",
"8 c #C4C4CACADDDD",
"9 c #CECED3D3DEDE",
"0 c #C4C4CACAE2E2",
"q c #C4C4CDCDE2E2",
"w c #CACACDCDE2E2",
"e c #CACAD0D0E2E2",
"r c #D3D3D6D6EAEA",
"t c #D5D5DBDBF1F1",
"y c #D5D5DEDEF1F1",
"u c #DCDCDEDEF1F1",
"i c #DCDCE2E2F1F1",
"p c #DEDEE7E7F8F8",
"a c #E7E7E7E7F7F7",
"s c #E6E6E7E7F8F8",
"d c #E7E7EBEBF7F7",
"f c #E7E7EBEBFFFF",
"g c #E7E7EFEFFFFF",
"h c #EAEAE9E9F1F1",
"j c #EFEFEFEFFFFF",
"k c #EFEFF3F3FFFF",
"l c #FFFFFBFBFFFF",
"z c None",
/* pixels */
"zz##############zz",
"z#llllllllllllll#z",
"#laaaddddfffffgg9#",
"#laaddddfffffggj9#",
"#laddfffffffggjj9#",
"#5$$$2%%2=f63***:#",
"#h1O8%20t>,ouwO47#",
"#l8$f%..;p.<jj*w9#",
"#lq&f%0ggwo@jj*w9#",
"#l0&f%O&4or-4j*e9#",
"#lftftqwurjsujik9#",
"#lffggjjjjjjjkkk9#",
"#lfggjjjjjjjkkkk9#",
"#lggjjjjjjjkkkkk9#",
"z#99999999999999#z",
"zz##############zz"
};
 

/* XPM */
static const char *icon_sheet_xpm[]={ 
/* columns rows colors chars-per-pixel */
"18 16 43 1",
"  c black",
". c #636371719494",
"X c #7D7D8989A8A8",
"o c #7D7D8989A9A9",
"O c #7D7D8A8AA9A9",
"+ c #84848E8EA5A5",
"@ c #88889393B0B0",
"# c #88889393B2B2",
"$ c #88889494B2B2",
"% c #8A8A9494B2B2",
"& c #8A8A9595B2B2",
"* c #8A8A9595B4B4",
"= c #8A8A9797B4B4",
"- c #8D8D9797B4B4",
"; c #9898A2A2BCBC",
": c #9898A2A2BFBF",
"> c #9898A3A3BFBF",
", c #9B9BA3A3BFBF",
"< c #B7B7B2B2AAAA",
"1 c #B7B7B3B3AAAA",
"2 c #8484A3A3D9D9",
"3 c #9292B1B1E4E4",
"4 c #9292B2B2E4E4",
"5 c #A6A6AFAFCBCB",
"6 c #A5A5B0B0C9C9",
"7 c #A6A6B1B1CBCB",
"8 c #A9A9B0B0C9C9",
"9 c #A9A9B2B2C9C9",
"0 c #BABAC4C4DADA",
"q c #BEBEC3C3DADA",
"w c #B3B3CFCFFFFF",
"e c #C2C2BDBDB2B2",
"r c #C8C8C2C2B6B6",
"t c #C8C8C2C2B9B9",
"y c #CECED3D3DEDE",
"u c #E7E7E7E7F7F7",
"i c #E7E7EBEBF7F7",
"p c #E7E7EBEBFFFF",
"a c #E7E7EFEFFFFF",
"s c #EFEFEFEFFFFF",
"d c #EFEFF3F3FFFF",
"f c #FFFFFBFBFFFF",
"g c None",
/* pixels */
"gg++++++++++++++gg",
"g+ffffffffffffff+g",
"+fu<.<.........ay+",
"+fuXXeXXXXXXXXXsy+",
"+furrt******=#$sy+",
"+fi;;;:::::;6;;sy+",
"+fi@@@#**$$$%$*sy+",
"+fi@pp#p5a5s8s@sy+",
"+fp2222808q888%sy+",
"+fp2ww4a8s8s8s%dy+",
"+fp24448888888%dy+",
"+fp$aa8d8s8s8d%dy+",
"+fp$$%%%%%%%%%%dy+",
"+fa588888889999dy+",
"g+yyyyyyyyyyyyyy+g",
"gg++++++++++++++gg"
};

 
/* XPM */
static const char *icon_sheet_disabled_xpm[]={ 
/* columns rows colors chars-per-pixel */
"18 16 38 1",
"  c black",
". c #9999A5A5BEBE",
"X c #AEAEB7B7CCCC",
"o c #B3B3BABACACA",
"O c #B6B6BEBED1D1",
"+ c #B6B6BEBED2D2",
"@ c #B7B7BEBED2D2",
"# c #B7B7BFBFD2D2",
"$ c #B7B7BFBFD3D3",
"% c #B7B7C0C0D3D3",
"& c #B9B9C0C0D3D3",
"* c #B3B3C8C8EAEA",
"= c #BDBDD2D2F0F0",
"- c #C1C1C8C8D8D8",
"; c #C1C1C8C8DADA",
": c #C3C3C8C8DADA",
"> c #D5D5D2D2CDCD",
", c #D5D5D3D3CDCD",
"< c #DCDCD9D9D2D2",
"1 c #CACAD1D1E0E0",
"2 c #CACAD0D0E2E2",
"3 c #CACAD2D2E2E2",
"4 c #CCCCD1D1E0E0",
"5 c #CCCCD2D2E0E0",
"6 c #D7D7DDDDEAEA",
"7 c #DADADDDDEAEA",
"8 c #D3D3E4E4FFFF",
"9 c #E0E0DCDCD5D5",
"0 c #E0E0DCDCD7D7",
"q c #E3E3E6E6EDED",
"w c #F2F2F2F2FBFB",
"e c #F2F2F4F4FBFB",
"r c #F2F2F4F4FFFF",
"t c #F2F2F6F6FFFF",
"y c #F6F6F6F6FFFF",
"u c #F6F6F8F8FFFF",
"i c #FFFFFDFDFFFF",
"p c None",
/* pixels */
"ppoooooooooooooopp",
"poiiiiiiiiiiiiiiop",
"oiw>.>.........rqo",
"oiwXX<XXXXXXXXXyqo",
"oiw999$$$$$$%%%yqo",
"oie---;-;;;;--:yqo",
"oieOOOO$$OOO###yqo",
"oieOrr$r2r4y4y#yqo",
"oir****2646444#yqo",
"oir*88=r4y4y4y#yqo",
"oir*===4444445#yqo",
"oirOtt4y4y4y4y&yqo",
"oirOO###&o%%&%%yqo",
"oit244444555555yqo",
"poqqqqqqqqqqqqqqop",
"ppoooooooooooooopp"
};

/* XPM */
static const char *tb_ws_xpm[]={ 
"102 12 171 2",
".s c #000000",
".# c #00c000",
"#i c #010101",
"#9 c #020202",
".w c #030303",
".v c #040404",
"as c #050505",
"#X c #060606",
"ae c #070707",
"ag c #080808",
"aA c #090909",
"#O c #0a0a0a",
"#s c #0b0b0b",
"#T c #0c0c0c",
".O c #0e0e0e",
"#y c #0f0f0f",
"ah c #101010",
"#I c #111111",
"ao c #121212",
"aj c #131313",
"at c #151515",
"aF c #161616",
".L c #171717",
".F c #181818",
"#R c #191919",
"aJ c #1a1a1a",
"ac c #1b1b1b",
"#Z c #1c1c1c",
"#w c #1d1d1d",
".N c #1e1e1e",
"af c #1f1f1f",
"#0 c #222222",
"#o c #232323",
".C c #242424",
"#E c #262626",
"aw c #272727",
"ad c #282828",
"#a c #2a2a2a",
"#c c #2b2b2b",
"#j c #2c2c2c",
"#8 c #2e2e2e",
"aL c #2f2f2f",
"#G c #303030",
"#m c #323232",
"#J c #333333",
"#6 c #343434",
".i c #353535",
"#2 c #373737",
"aC c #3a3a3a",
"#u c #3b3b3b",
"#d c #3c3c3c",
"#z c #3d3d3d",
"#l c #3f3f3f",
".E c #404040",
"#r c #414141",
"av c #434343",
"al c #444444",
"#e c #464646",
"aG c #474747",
"#5 c #4a4a4a",
"#g c #4b4b4b",
".A c #4c4c4c",
"az c #4d4d4d",
"ab c #4f4f4f",
".J c #505050",
".m c #525252",
".y c #535353",
"#C c #545454",
"aq c #555555",
".p c #565656",
"aD c #575757",
"#x c #5a5a5a",
"ai c #5c5c5c",
"aa c #5d5d5d",
"#v c #616161",
"#1 c #626262",
"aB c #636363",
".x c #656565",
"aI c #676767",
"ax c #696969",
"#4 c #6c6c6c",
".j c #6d6d6d",
"#K c #6e6e6e",
".M c #707070",
".g c #717171",
".f c #737373",
".I c #767676",
".T c #777777",
"#A c #787878",
"#3 c #797979",
"ak c #7a7a7a",
"#p c #7b7b7b",
"#t c #7d7d7d",
".1 c #7f7f7f",
".Q c #808080",
".D c #818181",
".9 c #828282",
".Y c #838383",
".6 c #848484",
"#q c #868686",
"#n c #898989",
"#D c #8a8a8a",
".h c #8b8b8b",
".4 c #8c8c8c",
"#f c #8d8d8d",
"aK c #909090",
".S c #919191",
".W c #939393",
"#V c #979797",
".H c #989898",
"#b c #999999",
"ar c #9a9a9a",
".2 c #9b9b9b",
".8 c #9c9c9c",
"#Y c #9d9d9d",
"#M c #9e9e9e",
".K c #a0a0a0",
"#W c #a1a1a1",
"an c #a2a2a2",
".7 c #a3a3a3",
".n c #a4a4a4",
".k c #a5a5a5",
"## c #a7a7a7",
"#N c #a8a8a8",
"a. c #a9a9a9",
"#P c #aaaaaa",
".d c #acacac",
".U c #adadad",
"#k c #afafaf",
"#B c #b1b1b1",
".z c #b5b5b5",
"aE c #b6b6b6",
"#Q c #b8b8b8",
".b c #b9b9b9",
"#F c #bcbcbc",
"ap c #bebebe",
".5 c #bfbfbf",
".B c #c1c1c1",
".0 c #c2c2c2",
"#7 c #c3c3c3",
"a# c #c5c5c5",
"am c #c6c6c6",
"aN c #c7c7c7",
"ay c #c8c8c8",
"aH c #c9c9c9",
".X c #cacaca",
"#U c #cbcbcb",
"aO c #cccccc",
"#H c #cdcdcd",
"#S c #cecece",
".a c #cfcfcf",
".r c #d0d0d0",
".u c #d3d3d3",
"aM c #d4d4d4",
".3 c #d6d6d6",
".Z c #d7d7d7",
"#h c #d8d8d8",
".q c #d9d9d9",
"au c #dadada",
".t c #dbdbdb",
"#L c #dcdcdc",
".V c #dddddd",
".R c #dedede",
"#. c #dfdfdf",
".c c #e0e0e0",
".G c #e1e1e1",
".P c #e2e2e2",
".e c #e3e3e3",
".l c #e4e4e4",
".o c #e5e5e5",
"Qt c #e6e6e6",
"QtQtQtQtQtQt.#.#.#.#QtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQt.a.bQtQtQtQtQt.a.bQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQt.c.d.eQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQt",
"QtQtQtQtQtQt.#.#.#.#QtQtQtQtQtQtQtQtQt.f.gQtQtQtQtQtQtQt.h.iQtQtQtQtQt.h.iQtQtQtQt.j.kQtQt.l.m.nQtQt.o.p.qQtQtQtQtQtQtQtQtQtQt.r.s.tQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQt",
"QtQtQtQtQtQt.#.#.#.#QtQtQtQtQtQtQtQt.u.v.w.uQtQtQtQtQtQt.h.iQtQtQtQtQt.h.iQtQtQtQt.x.yQtQt.z.s.AQtQt.B.CQtQtQtQtQtQtQtQtQtQtQt.r.s.tQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQt",
"QtQtQtQtQtQt.#.#.#.#QtQtQtQtQtQtQtQt.D.E.F.DQtQtQt.G.H.I.J.iQtQt.G.H.I.J.iQtQtQtQt.K.L.oQt.M.N.O.PQt.Q.xQt.R.S.T.UQtQt.V.W.X.Y.r.s.t.o.H.ZQt.0.1.I.2Qt.V.W.3.Y.4.GQt.5.6.I.7.oQtQt.P.8.I.9.XQt#..W.T##.oQtQt",
"QtQt.#.#.#.#.#.#.#.#.#.#.#.#QtQtQtQt#a#b.j#cQtQt.e#d#e#f#g.iQt.e#d#e#f#g.iQtQtQtQt#h#i.0Qt#j.8.s#kQt#l.k.G#m#g#n#o#pQt.r.s#d.f.r.s.t#q#r.o.X#s#p.4#tQt.r.s#u#v#w#xQt.J.Q.6#y.8Qt.e#z#a.D#A#B.G.i#C#D#E.9QtQt",
"QtQt.#.#.#.#.#.#.#.#.#.#.#.#QtQtQt.b#y.R.0.s#FQt.k#y#.Qt.h.iQt.k#y#.Qt.h.iQtQtQtQtQt#G#q#H#I.P#J#K#L#y.V#M#I.GQt#N#O.c.r.s#PQt.r.s#Q#R#SQt.U#T#UQtQtQt.r.s#VQt.n.v#LQtQtQt.m.MQt#W#X.uQtQtQt#Y#Z.lQt#Y#0QtQt",
"QtQt.#.#.#.#.#.#.#.#.#.#.#.#QtQtQt#1#2#Y#Y#R.xQt#3#JQtQt.h.iQt#3#JQtQt.h.iQtQtQtQtQt#4#5#D.mQt.I#j.n.EQt.T#6QtQt.a.s#7.r.s.tQt.r.s#8.QQtQt.G#e#9#da.Qt.r.s.tQt#U.sa##Baaabac#KQt.TadQtQtQtQt.Taeafaf.LagQtQt",
"QtQt.#.#.#.#.#.#.#.#.#.#.#.#QtQt#.ah.paiai.Eaj.Gak#8QtQt#q.iQtak#8QtQt#q.iQtQtQtQtQt##ahal#VQt#Q.s.A.DQt.Q#8QtQtam.s#H.r.s.tQt.r.s.D.N.3QtQtQt.B#4.w.B.r.s.tQt.B.sanaoapQtaq#KQt.Q#ZQtQtQtQt.6#8QtQtQtQtQtQt",
"QtQtQtQtQtQt.#.#.#.#QtQtQtQtQtQtar#jQtQtQt.3#X.Ka..v.X#U#w.iQta..v.X#U#w.iQtQtQtQtQt#L.vas.ZQt.lat.s.0Qt#F#X#UQt.Q.C.o.r.s.tQt.r.sau.mav.l.3.cQt.eat.k.r.s.tQt#A#8.Yaw.o#.#uaxQt.B#i#MQt.o#Lay#X.dQtQt.GQtQt",
"QtQtQtQtQtQt.#.#.#.#QtQtQtQtQtQtav.DQtQtQtQt.J#5.oazaAacaB.iQt.oazaAacaB.iQtQtQtQtQtQt#2aCQtQtQtaDac.oQtQt#t.F#2.NaEQt.r.s.tQt.r.s.tau#0.f#PaFaC.CaG.c.r.s#j.i.CapaH.Faf#8aIaoa.Qt#D#s.CaJaKQtaraFaL#J#aQtQt",
"QtQtQtQtQtQt.#.#.#.#QtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQt#H.VQtQtQtQtQt#H.VQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQt.t.X.lQtQtQtQtQtQtQtQtQtQtQtQtQt.cayaMQtQt.r.saNaO.oQtQt.c.X.eQtaO.cQtQt.Ray.tQtQtQt.e.X.a.oQtQt",
"QtQtQtQtQtQt.#.#.#.#QtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQt.r.s.tQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQt"};


/* XPM */
static const char *tb_add_xpm[]={ 
"16 16 2 1",
". c None",
"# c #00c000",
"................",
"......####......",
"......####......",
"......####......",
"......####......",
"......####......",
".##############.",
".##############.",
".##############.",
".##############.",
"......####......",
"......####......",
"......####......",
"......####......",
"......####......",
"................"};

/* XPM */
static const char *tb_setup_xpm[]={ 
"16 16 6 1",
"a c None",
". c None",
"# c #000000",
"d c #808080",
"c c #a0a0a0",
"b c #ffffff",
"................",
".....#####a.....",
".....#bbbb####..",
"....a#bbbbbbbb#.",
"...a#bbbbbbbbb#.",
"...a#bbbbbbbbb#.",
".aaa#bbbbbbbb#c.",
".aa#bbbbbbbbb#c.",
".aa#bbbddbbbb#c.",
".aa#bbd###bb#cc.",
".a#bbbd###bb#c..",
"..#bbd###bbb#c..",
".#bbdd###bb#cc..",
"..######bbb#c...",
"..cccc#####cc...",
"................"};

/* XPM */
static const char *tb_data_xpm[]={ 
"16 16 6 1",
"a c None",
". c None",
"# c #000000",
"d c #808080",
"c c #a0a0a0",
"b c #c0ffff",
"................",
".....#####a.....",
".....#bbbb####..",
"....a#bbbbbbbb#.",
"...a#bbbbbbbbb#.",
"...a#bbbbbbbbb#.",
".aaa#bbbbbbbb#c.",
".aa#bbbbbbbbb#c.",
".aa#bbbddbbbb#c.",
".aa#bbd###bb#cc.",
".a#bbbd###bb#c..",
"..#bbd###bbb#c..",
".#bbdd###bb#cc..",
"..######bbb#c...",
"..cccc#####cc...",
"................"};

/* XPM */
static const char *tb_load_xpm[]={ 
"16 16 7 1",
"# c None",
". c None",
"a c #000000",
"e c #808000",
"d c #c0c000",
"c c #ffff00",
"b c #ffffc0",
"................",
"..#aaaaa#####...",
".#abbbbba#######",
".abbbbbccaaaaa##",
".abbbccccccccca#",
".abbcccccccccca#",
".abccccccccccca#",
".abccccccccccda#",
".abccccccccccda#",
".abcccccccccdda.",
".accccccccccdda.",
".acccccccccddda.",
".acccccccddddda.",
".acccccddddddea#",
"..aaaaaaaaaaaa#.",
".......######..."};

/* XPM */
static const char *tb_clear_xpm[]={ 
"16 16 5 1",
"# c None",
". c None",
"a c #000000",
"c c #ffff00",
"b c #ffffc0",
"........#.......",
"..########aaa...",
".#######aaba####",
"#######abbb#####",
".#####abbca#####",
".#####abca##aaa#",
".####abbcaaabca#",
"####abbcabbbba##",
"###abbcccacca###",
"###acaaaaaca####",
".###a###aca#####",
".######aca#####.",
".######aa######.",
".#####aa########",
"..###aa########.",
"......#######..."};

/* XPM */
static const char *tb_film_xpm[]={ 
"16 12 26 1",
". c None",
"# c #000000",
"v c #001010",
"u c #003030",
"f c #004040",
"s c #008080",
"r c #00a0a0",
"o c #00c0c0",
"n c #00cfcf",
"k c #00dfdf",
"q c #00efef",
"j c #00ffff",
"e c #2a3740",
"m c #2af6ff",
"d c #304040",
"t c #54edff",
"x c #616161",
"p c #7ee4ff",
"a c #7f7f7f",
"i c #a8dcff",
"l c #aee4ff",
"h c #b4edff",
"g c #c0ffff",
"c c #d2d2d2",
"w c #f0f0f0",
"b c #ffffff",
".##############.",
".#aa##aa##aa##a.",
".#bc##bc##bc##b.",
".#ddddeff#dddee.",
".#ggghijk#gghii.",
".#gllimno#gliim.",
".#ppjqqor#ippjj.",
".#jkkoosf#tjjjj.",
".#fuuuuvv#fffff.",
".#bw##bw##bw##b.",
".#ax##ax##ax##a.",
".##############."};


static const char *tb_vsite_xpm[]={ 
"16 16 6 1",
". c None",
"# c #000000",
"c c #00c000",
"d c #808080",
"a c #c0ffff",
"b c #ffffff",
"................",
".##############.",
".#aaaaaaaaaaaaa.",
".#a##b##cdcdccc.",
".#a##b##ccddcdc.",
".#abbbbbccccccc.",
".#abbb##ccdcccc.",
".#abbb##ccdddcc.",
".#abbbbbccccccc.",
".#abbb##cddcccc.",
".#abbb##cddddcc.",
".#abbbbbccccccc.",
".#abbb##cdccdcc.",
".#abbb##cccddcc.",
".##############.",
"................"};
 
/* XPM */
static const char *tb_print_xpm[]={ 
"16 16 14 1",
"# c None",
". c None",
"h c #000000",
"g c #008080",
"j c #00c0c0",
"a c #303030",
"d c #808080",
"i c #a0a0a0",
"f c #c0ffff",
"c c #c3c3c3",
"k c #dcdcdc",
"l c #ff0000",
"e c #ffff00",
"b c #ffffff",
"................",
"...#aaaaaaaa....",
".###abbbbbba....",
".###abbbbbba###.",
".###abbbbbba###.",
".###abbbbbba###.",
".#aacbbbbbbcaa#.",
".adeffffffggcda.",
".hdeffggggggidh.",
".hdejgggggggidh.",
".hicjjjjjggkidh.",
".hicllcckkkkidh.",
".hiccccccciiidh.",
".hiiiiiiiiidddh.",
"..hhhhhhhhhhhh..",
"................"};


/* XPM */
static const char *tb_default_xpm[]={ 
"16 16 4 1",
". c None",
"# c #000000",
"b c #585858",
"a c #a0a0a0",
"................",
"................",
"................",
"..############..",
"..############..",
"..a##########b..",
"..a##########b..",
"...a########b...",
"...a########b...",
"....a######b....",
".....a####b.....",
".....a####b.....",
"......a##b......",
".......##.......",
"................",
"................"};

/* XPM */
static const char *thumb_closer_xpm[]={
"10 10 4 1",
"# c #800000",
". c #c00000",
"a c #ff0000",
"b c #ffffff",
".#########",
".aaaaaaaa#",
".abbaabba#",
".abbbbbba#",
".aabbbbaa#",
".aabbbbaa#",
".abbbbbba#",
".abbaabba#",
".aaaaaaaa#",
".........#"};
 

#define BMSIZE 64 // default thumb size
#define SBHEIGHT 26 // height of the #%$%@ scrollbar in the list, reported in its size.
#define LTXC_CURSOR_DND 0x0200 //adding more cursor modes to wxSheet 


wxListItemAttr warn_attr (*wxBLACK, *wxLIGHT_GREY, wxNullFont );
wxListItemAttr err_attr (*wxBLACK, *wxRED, wxNullFont );
extern wxListItemAttr reg_attr;

WX_DEFINE_OBJARRAY(rect_array);
WX_DEFINE_OBJARRAY( panel_array );
WX_DEFINE_OBJARRAY( icon_array );
WX_DEFINE_OBJARRAY( atlas_array );

class IdePlotView;
class daadPanel;
class wsPanel;
class filmPanel;
class flexiPanel;
class flexiDesktop;
class PLPlotwindow;
class RicherText;
class flexiTitle;
class flexiFooter;
class flexiToolbar;


IMPLEMENT_DYNAMIC_CLASS( IdePlotView, ewView )
  BEGIN_EVENT_TABLE( IdePlotView, ewView)
END_EVENT_TABLE ()

BEGIN_EVENT_TABLE ( daadPanel, UnisonPanel )
  EVT_TIMER( wxID_ANY, daadPanel::OnTimer)
END_EVENT_TABLE ()

BEGIN_EVENT_TABLE ( wsPanel, wxPanel )
END_EVENT_TABLE ()

BEGIN_EVENT_TABLE ( filmPanel, wxPanel )
  EVT_BUTTON ( wxID_ANY, filmPanel::OnToolbarCommand )
END_EVENT_TABLE ()

BEGIN_EVENT_TABLE ( flexiPanel, wxPanel )
  EVT_RIGHT_DOWN( flexiPanel::rightClick)
// 144051 vsargsya 2013-07-03
  EVT_MENU_RANGE ( PLOT_POPUP2_2, PLOT_POPUP2_10, flexiPanel::OnCommand )
  EVT_SCROLL ( flexiPanel::OnWindowScroll ) // 181881
END_EVENT_TABLE ()

BEGIN_EVENT_TABLE ( flexiDesktop, wxScrolledWindow )
  EVT_SIZE( flexiDesktop::OnSize )
  EVT_CHILD_FOCUS( flexiDesktop::OnChildFocus)
  EVT_SET_FOCUS( flexiDesktop::OnFocus)
  EVT_KILL_FOCUS( flexiDesktop::OnFocus)
  EVT_RIGHT_DOWN( flexiDesktop::rightClick)
  EVT_MOUSE_EVENTS ( flexiDesktop::OnMouse )  // to resize panes

  EVT_MENU_RANGE ( PLOT_POPUP3_1, PLOT_POPUP3_3, flexiDesktop::OnCommand )
  EVT_IDLE( flexiDesktop::OnIdle)
END_EVENT_TABLE ()


IMPLEMENT_CLASS (proxyObjectIcon, wxEvtHandler)
BEGIN_EVENT_TABLE( proxyObjectIcon, wxEvtHandler )
  EVT_COMMAND (IDE_PLOT_RENDER_COMPLETE, wxEVT_COMMAND_TEXT_UPDATED, proxyObjectIcon::OnRenderComplete)
  EVT_COMMAND (IDE_PLOT_RENDER_PROGRESS, wxEVT_COMMAND_TEXT_UPDATED, proxyObjectIcon::OnRenderComplete)
END_EVENT_TABLE ()

IMPLEMENT_CLASS( FilmstripCtrl, wxSheet )

BEGIN_EVENT_TABLE( FilmstripCtrl, wxSheet )
  EVT_MOUSEWHEEL ( FilmstripCtrl::OnMouseWheel )
  EVT_MENU_RANGE ( IDE_FILM_TB0, IDE_FILM_TB9, FilmstripCtrl::OnCommand ) 
  EVT_TIMER ( wxID_ANY, FilmstripCtrl::OnTipTimer )
  EVT_SHEET_CELL_LEFT_DCLICK(wxID_ANY, FilmstripCtrl::DoSheetDoubleClickEvent )
  EVT_IDLE( FilmstripCtrl::OnIdle)
END_EVENT_TABLE ()

// hnalband: SPR140377
BEGIN_EVENT_TABLE ( CursorStatusPanel, wxPanel )
    EVT_MENU ( IDE_CUR_STATUS_SETPRE,  CursorStatusPanel::OnCommand )
    EVT_RADIOBUTTON ( IDE_CUR_STATUS_SNAP_RBT, CursorStatusPanel::OnRadioButton )
    EVT_RADIOBUTTON ( IDE_CUR_STATUS_PLACE_RBT, CursorStatusPanel::OnRadioButton )
    EVT_GRID_CELL_CHANGE (CursorStatusPanel::OnGridCellChange )

    EVT_CHILD_FOCUS( CursorStatusPanel::OnChildFocus)
    EVT_SET_FOCUS( CursorStatusPanel::OnFocus)
    EVT_KILL_FOCUS( CursorStatusPanel::OnFocus)
    EVT_IDLE( CursorStatusPanel::OnIdle)
END_EVENT_TABLE ()
 
// hnalband: SPR140377
DEFINE_LOCAL_EVENT_TYPE(wxEVT_MY_MOUSEMOVE)
DEFINE_LOCAL_EVENT_TYPE(wxEVT_MY_LEAVEWINDOW)
 
BEGIN_EVENT_TABLE ( ToolTipGrid, wxGrid )
    EVT_COMMAND  ( wxID_ANY, wxEVT_MY_MOUSEMOVE,	ToolTipGrid::OnMouseMove )
    EVT_COMMAND  ( wxID_ANY, wxEVT_MY_LEAVEWINDOW,	ToolTipGrid::OnMouseLeave )
    EVT_TIMER ( wxID_ANY, ToolTipGrid::OnTipTimer )
    EVT_SIZE ( ToolTipGrid::OnSize )
END_EVENT_TABLE () 

// hnalband: SPR140377
BEGIN_EVENT_TABLE ( PrecisionDialog, wxDialog )
END_EVENT_TABLE () 
 
BEGIN_EVENT_TABLE( RicherText, wxHtmlWindow )
END_EVENT_TABLE ()

 
BEGIN_EVENT_TABLE( flexiTitle, wxPanel)
  EVT_LEFT_DOWN( flexiTitle::mouseDown)
  EVT_MOTION( flexiTitle::mouseMoved) 
  EVT_LEAVE_WINDOW( flexiTitle::mouseLeftWindow)
  EVT_LEFT_UP( flexiTitle::mouseReleased)
  EVT_LEFT_DCLICK( flexiTitle::mouseDown ) 
/*
   EVT_KEY_DOWN( flexiTitle::keyPressed)
  EVT_KEY_UP( flexiTitle::keyReleased)
  EVT_MOUSEWHEEL( flexiTitle::mouseWheelMoved)
*/
  EVT_PAINT( flexiTitle::paintEvent) // catch paint events
  EVT_SIZE( flexiTitle::OnSize ) // do geo-location caching
  EVT_MENU_RANGE ( IDE_PLOT_FLY_ARG0, IDE_PLOT_FLY_ARG9, flexiTitle ::OnFlyCommand ) // handle fly menu
  EVT_RIGHT_DOWN( flexiTitle::rightClick )      
  EVT_MENU_RANGE ( PLOT_POPUP2_1, PLOT_POPUP2_8, flexiTitle::OnCommand )
END_EVENT_TABLE()

BEGIN_EVENT_TABLE( PLPlotwindow, wxWindow )
  EVT_CHAR( PLPlotwindow::OnChar)
  EVT_IDLE( PLPlotwindow::OnIdle)
  EVT_MOUSE_EVENTS( PLPlotwindow::OnMouse ) 
  EVT_MOUSEWHEEL ( PLPlotwindow::OnMouseWheel ) // mouse wheel to zoom in/out
  EVT_LEFT_DCLICK( PLPlotwindow::OnMouse ) // doubleclick to zoom in
  EVT_MENU_RANGE ( PLOT_POPUP2_1, PLOT_POPUP2_18,  PLPlotwindow::OnCommand ) // hnalband: SPR140377 - changed from PLOT_POPUP2_15 to PLOT_POPUP2_18.
  EVT_COMMAND (IDE_PLOT_RENDER_COMPLETE, wxEVT_COMMAND_TEXT_UPDATED, PLPlotwindow::OnRenderComplete)
  EVT_COMMAND (IDE_PLOT_RENDER_PROGRESS, wxEVT_COMMAND_TEXT_UPDATED, PLPlotwindow::OnRenderComplete)
  EVT_SIZE ( PLPlotwindow::OnSize )
  EVT_PAINT( PLPlotwindow::OnPaint )
  EVT_ERASE_BACKGROUND( PLPlotwindow::OnErase ) 

  // hnalband: SPR140377
  EVT_KEY_DOWN(PLPlotwindow::OnKeyDown) // Added EVT_KEY_DOWN event.
  EVT_KEY_UP(PLPlotwindow::OnKeyUp) // Added EVT_KEY_UP event.
  EVT_SET_FOCUS ( PLPlotwindow::OnFocus ) // Added EVT_SET_FOCUS event.
  EVT_KILL_FOCUS ( PLPlotwindow::OnKillFocus ) // Added EVT_KILL_FOCUS event.
END_EVENT_TABLE()

BEGIN_EVENT_TABLE( flexiFooter, wxPanel )
  EVT_BUTTON(wxID_ANY, flexiFooter::OnCommand )
  EVT_TIMER( wxID_ANY, flexiFooter::OnTimer)
END_EVENT_TABLE ()

BEGIN_EVENT_TABLE( flexiToolbar, wxPanel )
  EVT_LEFT_DOWN( flexiToolbar::mouseDown)
  EVT_MOTION( flexiToolbar::mouseMoved) 
  EVT_LEAVE_WINDOW( flexiToolbar::mouseLeftWindow)
  EVT_LEFT_UP( flexiToolbar::mouseReleased)
  EVT_PAINT( flexiToolbar::paintEvent) // catch paint events
  EVT_SIZE( flexiToolbar::OnSize ) // do geo-location caching
  EVT_RIGHT_DOWN( flexiToolbar::rightClick) // popup menu
  EVT_MENU_RANGE ( PLOT_POPUP1_1, PLOT_POPUP1_7, flexiToolbar::OnCommand )
END_EVENT_TABLE ()

BEGIN_EVENT_TABLE( flexiNotebook, wxFlatNotebook )
  EVT_FLATNOTEBOOK_PAGE_CHANGING ( -1, flexiNotebook::OnPageChanging )
  EVT_FLATNOTEBOOK_PAGE_CHANGED ( -1, flexiNotebook::OnPageChanged )
  EVT_FLATNOTEBOOK_PAGE_CLOSING ( -1, flexiNotebook::OnPageClosing )
  EVT_FLATNOTEBOOK_PAGE_CLOSED( -1, flexiNotebook::OnPageClosed ) 
  EVT_MENU_RANGE ( PLOT_POPUP4_1, PLOT_POPUP4_4, flexiNotebook::OnCommand )
  EVT_CONTEXT_MENU( flexiNotebook::OnContextMenu ) // this one does work.
END_EVENT_TABLE ()






// =========================================================
//
//  plot_element --  user specified variables to watch 
//
// =========================================================

plot_element::plot_element ( const wxString &name, int notifyHandle, DAHandleDataRequirements type, const wxString &file, int line, int position, int args )
  : m_var (NULL),        // variable definition
    m_usage_handle(-1),  // used when accessing the DAHandle
    m_thumb_handle(-1),  // used when accessing the DAHandle thumb data
    m_config_handle(-1),  // what type of plot, text configuration attrs
    m_config()  // DAPlotDataConfig struct -- no constructor  
{
  m_var = DAHandle::ObtainDAHandle( (const char *)name.c_str(), (const char *)file.c_str(), line, position);
  m_receivesUpdates = m_var->IsInList();
  if ( m_var )
    {
      m_usage_handle = m_var->AddDependency ( notifyHandle, type);
      
      IdeApplication *app = (IdeApplication *)wxTheApp;
      plot_proxy_object *ppo = app->GetPlotFromHandle( notifyHandle  ); 
      if (ppo)
	{
	  if ( ppo->GetPType () == PTOBJ_PLOT ) 
	    m_thumb_handle = m_var->AddDependency( notifyHandle, DHPlotThumbData );
	  else if ( ppo->GetPType () == PTOBJ_TEXT ) 
	    m_thumb_handle = m_var->AddDependency( notifyHandle, DHTabularThumbData );
	  else if ( ppo->GetPType () == PTOBJ_HTML ) 
	    m_thumb_handle = m_var->AddDependency( notifyHandle, DHTabularThumbData );
	}
      else
	m_thumb_handle = m_var->AddDependency ( notifyHandle, DHFullData );
      
      m_var->GenerateRequest ( m_usage_handle, false); // request a refresh of this data
    }
  if (args > -1) // the user wants a specific type of plot
    {
      if ( args == IDE_STC_ADD_TEXT ) m_config.Type =(PLOT_DISPLAY_TYPE)DEFAULT_PLOT_TYPE; // do nothing
      else if (args == IDE_STC_TEXT_CMD0 ) m_config.Type = (PLOT_DISPLAY_TYPE)DECIMAL_RADIX;
      else if (args == IDE_STC_TEXT_CMD1 ) m_config.Type = (PLOT_DISPLAY_TYPE)HEX_RADIX;
      else if (args == IDE_STC_TEXT_CMD2 ) //Hexadecimal !z:2
	{
	  m_config.Type = (PLOT_DISPLAY_TYPE)HEX_RADIX;
	  m_config.Width = 2;
	}
      else if (args == IDE_STC_TEXT_CMD3 ) //Hexadecimal !z:4
	{
	  m_config.Type = (PLOT_DISPLAY_TYPE)HEX_RADIX;
	  m_config.Width = 4;
	}
      else if (args == IDE_STC_TEXT_CMD4 ) //Hexadecimal !z:6
	{
	  m_config.Type = (PLOT_DISPLAY_TYPE)HEX_RADIX;
	  m_config.Width = 6;
	}
      else if (args == IDE_STC_TEXT_CMD5 ) //Hexadecimal !z:8
	{
	  m_config.Type = (PLOT_DISPLAY_TYPE)HEX_RADIX;
	  m_config.Width = 8;
	}
      else if (args == IDE_STC_TEXT_CMD6 ) m_config.Type = (PLOT_DISPLAY_TYPE)BINARY_RADIX;
      else if (args == IDE_STC_TEXT_CMD7 ) // Binary : 8
	{
	  m_config.Type = (PLOT_DISPLAY_TYPE) BINARY_RADIX;
	  m_config.Width = 2;
	}
      else if (args == IDE_STC_TEXT_CMD8 ) // Binary :16
	{
	  m_config.Type = (PLOT_DISPLAY_TYPE) BINARY_RADIX;
	  m_config.Width = 4;
	}
      else if (args == IDE_STC_TEXT_CMD9 ) // Binary !z: 8
	{
	  m_config.Type = (PLOT_DISPLAY_TYPE) BINARY_RADIX;
	  m_config.Width = 2;
	}
      else if (args == IDE_STC_TEXT_CMD10 ) // Binary !z:16
	{
	  m_config.Type = (PLOT_DISPLAY_TYPE) BINARY_RADIX;
	  m_config.Width = 4;
	}
      else if (args == IDE_STC_TEXT_CMD11 ) // Binary !z:24
	{
	  m_config.Type = (PLOT_DISPLAY_TYPE) BINARY_RADIX;
	  m_config.Width = 6;
	}
      else if (args == IDE_STC_TEXT_CMD12 ) // Binary !z:32
	{
	  m_config.Type = (PLOT_DISPLAY_TYPE) BINARY_RADIX;
	  m_config.Width = 8;
	}
      else if (args == IDE_STC_TEXT_CMD13 ) m_config.Type = (PLOT_DISPLAY_TYPE)SCIENTIFIC_FORMAT;
      else if (args == IDE_STC_TEXT_CMD14 ) m_config.Type = (PLOT_DISPLAY_TYPE)ENGINEERING_FORMAT;
      else
	m_config.Type = (PLOT_DISPLAY_TYPE)args;
    }
} 

plot_element::plot_element ( DAHandle *var, int notifyHandle, DAHandleDataRequirements type, int args ) 
  :  m_var (var),       // variable definition
     m_usage_handle(-1), // used when accessing the DAHandle
     m_thumb_handle(-1), // used when accessing the DAHandle thumb data
     m_config_handle(-1), // what type of plot, text configuration attrs
     m_config()  // DAPlotDataConfig struct -- no constructor  
{
  if ( var )
    {
      m_receivesUpdates = m_var->IsInList();
      m_usage_handle = m_var->AddDependency (notifyHandle, type);
      IdeApplication *app = (IdeApplication *)wxTheApp;
      plot_proxy_object *ppo = app->GetPlotFromHandle( notifyHandle ); 
      if (ppo)
	{
	  if ( ppo->GetPType() == PTOBJ_PLOT ) 
	    m_thumb_handle = m_var->AddDependency( notifyHandle, DHPlotThumbData );
	  else if ( ppo->GetPType() == PTOBJ_TEXT ) 
	    m_var->AddDependency( notifyHandle, DHTabularThumbData );
	  else if ( ppo->GetPType() == PTOBJ_HTML ) 
	    m_thumb_handle = m_var->AddDependency( notifyHandle, DHTabularThumbData );
	}
      else
	m_thumb_handle = m_var->AddDependency ( notifyHandle, DHFullData );

      m_var->GenerateRequest ( m_usage_handle, false); // request a refresh of this data
    }
  if (args > -1) // the user wants a specific type of plot
    {
      m_config.Type = (PLOT_DISPLAY_TYPE)args;
    }
}

plot_element::plot_element(const plot_element &other, int notifyHandle, DAHandleDataRequirements type)
:  m_var (other.m_var),       // variable definition
m_usage_handle(-1), // used when accessing the DAHandle
m_thumb_handle(-1), // used when accessing the DAHandle thumb data
m_config_handle(-1), // what type of plot, text configuration attrs
m_config(other.m_config)
{
    m_receivesUpdates = m_var->IsInList();
    m_usage_handle = m_var->AddDependency (notifyHandle, type);
    IdeApplication *app = (IdeApplication *)wxTheApp;
    plot_proxy_object *ppo = app->GetPlotFromHandle( notifyHandle ); 
    if (ppo)
    {
        if ( ppo->GetPType() == PTOBJ_PLOT )
            m_thumb_handle = m_var->AddDependency( notifyHandle, DHPlotThumbData );
        else if ( ppo->GetPType() == PTOBJ_TEXT )
            m_var->AddDependency( notifyHandle, DHTabularThumbData );
        else if ( ppo->GetPType() == PTOBJ_HTML )
            m_thumb_handle = m_var->AddDependency( notifyHandle, DHTabularThumbData );
    }
    else
        m_thumb_handle = m_var->AddDependency ( notifyHandle, DHFullData );

    m_var->GenerateRequest ( m_usage_handle, false); // request a refresh of this data
}

plot_element::~plot_element()
{ 
    // m_var will be automatically deleted if these are the last references
    if (m_var)
    {
        if (m_usage_handle != -1)
            m_var->RemoveDependency (m_usage_handle);
        if (m_thumb_handle != -1)
            m_var->RemoveDependency (m_thumb_handle);
    }
}

DAHandle *plot_element::GetVar() const
{
    return m_var;
}

UTL::BasicVar plot_element::GetData ()
{
    BasicVar rval;
    return (m_var && m_var->GetData(m_usage_handle, rval)) ? rval : UTL_VOID;
}

//
// modify the basic var, also sends a message to utlrt to modify the copy in the
// test program.
void plot_element::SetData (UTL::BasicVar var)
{
    if (m_var)
    {
        m_var->SetData (var);
        m_var->GenerateSetRequest();
    }
}

bool plot_element::HasValidData ()
{
    return (m_var && m_var->HasValidData(m_usage_handle));
}

wxString &plot_element::getName() const // 144051 vsargsya 2013-07-03
{
  static wxString zzz = "NoName";
  if (m_var)
    zzz= m_var->GetVariableName().c_str();;
  return zzz;
}

SyntaxHandle plot_element::getSyntaxHandle()
{
    SyntaxHandle zzz(-1, 0);
    if (m_var)
        zzz = m_var->GetPlotSyntaxHandle();
    return zzz;
}


void plot_element::SetThumbDependency (int notifyHandle, DAHandleDataRequirements type)
{
  if (m_var)
    m_var->SetDependency (m_thumb_handle, notifyHandle, type);
}

void plot_element::setLocked ( bool sc )
{
    if (m_var)
    {
        if (sc)
            m_var->Freeze(m_usage_handle);
        else
            m_var->Unfreeze(m_usage_handle);
    }
}

bool plot_element::getLocked()
{
    return (m_var) ? m_var->IsFrozen(m_usage_handle) : false;
}


void plot_element::DebugDump ( const wxString &mess )
{
  wxLogMessage( wxT("plot_element::DebugDump() 0x%tX  %s "),
		(uintptr_t)this, mess.c_str() );     
  wxLogMessage( wxT("  DAHandle %s=%s "),
		(const char *)getName().c_str(), (const char *)GetData().GetText() );
  wxLogMessage( wxT("  usage_handle=%d, thumb_handle=%d"),
		m_usage_handle, m_thumb_handle );
  wxLogMessage( wxT("  locked %d, config %d"),
		getLocked(), m_config_handle  );
}



















// ================================================================
//
//  flexiTitle -- a more flexible header for plots and tabulars
//
// ================================================================
#define ICON_DEL    0
#define ICON_FULL   1
#define ICON_ICON   2 // right side icons
#define ICON_CONFIG 3   // left side icons
#define ICON_PLOT   4 
#define ICON_LOCK   5 
#define ICON_CLEAR  6 
#define ICON_HOT    7  // title and hot select area

#define BMW 18 // bitmap width
#define SMO 0  // small icon offset  1 for small, 0 for bigger
  
flexiTitle::flexiTitle(wxWindow* parent) :
  wxPanel( parent, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxTAB_TRAVERSAL, "flexiTitle"),
  m_objhandle(-1),           // handle to the data object
  m_objtrans(0),             // transaction count for object
  m_config(icon_settings_xpm),// config flyout menu
  m_plot(icon_plot_xpm),     // toggle primary/secondary icon button  
  m_lock(icon_locked_xpm),   // lock icon button
  m_clear(icon_clear_xpm ),  // clear plot icon button
  m_icon(icon_minimize_xpm ),// minimize icon button
  m_all(icon_maximize_xpm ), // maximize icon button
  m_fulled(icon_unmaximize_xpm), // unmaximize icon button
  m_del(icon_closer_xpm ),   // delete plot icon button
  m_label(),                 // label for control
  m_tip(""),                 // main tooltip for control
  m_locations(),             // atrray of hit boxes
  m_drag_pos(),              // for DND
  m_unlock(icon_unlocked_xpm), // lock icon button
  m_freeze (false),           // local lock state 
  m_sheet(icon_sheet_xpm),    // icon sheet 
  m_presnt(icon_sheet_disabled_xpm), // for html show a faded sheet (can't switch views)
  m_view(CO_EMPTY),           // what editor icon to show
  m_full(false),              // full screened state
  m_sheet_active (false),     // spreadsheet state
  m_html_active(false)        // html active
{
}

flexiTitle::~flexiTitle()
{
#if 0
  m_objhandle = -1;
  m_config.UnRef();
  m_plot.UnRef();
  m_lock.UnRef();
  m_clear.UnRef();
  m_icon.UnRef();
  m_all.UnRef();
  m_del.UnRef();
  m_unlock.UnRef();
  m_sheet.UnRef();
  m_presnt.UnRef();
  m_fulled.UnRef();
#endif
}

flexiPanel *flexiTitle::SeekPanel()  // returns parent flexiPanel
{
  wxWindow *seeker = wxWindow::FindWindowById ( GetId() );  
  while (seeker)
    {
      if ( seeker && seeker->GetName() && seeker->GetName().Cmp("flexiPanel") == 0 ) // found it
	return (flexiPanel *)seeker;
      seeker = seeker->GetParent();
    }
  return NULL;
}

wxWindow *flexiTitle::SeekByName( const wxString &name )  // find relative panels
{
  wxWindow *seeker = wxWindow::FindWindowById ( GetId() ); // start at the button....
  while (seeker)
    {
      if ( seeker && seeker->GetName() && seeker->GetName().Cmp(name ) == 0 ) 
	return seeker;
      seeker = seeker->GetParent();
    }
  return NULL;
}


void flexiTitle::paintEvent(wxPaintEvent & evt) 
{
  wxPaintDC dc(this);
  render(dc);
}


void flexiTitle::render(wxDC& dc)
{
  wxSize current = GetClientSize();  // how big of an area we have

  // fill in background color -- might be active...
  dc.SetBrush( GetBackgroundColour() ); 
  dc.SetPen( wxPen( GetBackgroundColour() ) );
  dc.DrawRoundedRectangle( 0,0, current.GetWidth(), current.GetHeight(), 5 );
  
  // draw the bitmaps
  int bm_y = current.GetHeight() - m_del.GetHeight()+SMO+SMO; // how much margin 
  if ( bm_y < 0 ) // no margin 
    bm_y = 0; // draw them 0 relative
  else
    bm_y /= 2; // draw them offset down some
  
  dc.DrawBitmap( m_del,     m_locations[ICON_DEL].x+SMO, bm_y+SMO, true);
  if (GetFull()) 
    dc.DrawBitmap( m_fulled, m_locations[ICON_FULL].x+SMO, bm_y+SMO, true);
  else
    dc.DrawBitmap( m_all,     m_locations[ICON_FULL].x+SMO, bm_y+SMO, true);
  dc.DrawBitmap( m_icon,    m_locations[ICON_ICON].x+SMO, bm_y+SMO, true);
  dc.DrawBitmap( m_clear,   m_locations[ICON_CLEAR].x+SMO, bm_y+SMO, true);
  if (GetLock())
    dc.DrawBitmap( m_lock,  m_locations[ICON_LOCK].x+SMO, bm_y+SMO, true);
  else
    dc.DrawBitmap( m_unlock, m_locations[ICON_LOCK].x+SMO, bm_y+SMO, true);
  
  switch (GetView())
    {
    case CO_TEXT_PRESENT : // text mode, presentation viewer
      dc.DrawBitmap( m_presnt, m_locations[ICON_PLOT].x+SMO, bm_y+SMO, true);
      break;
    case CO_PLOT_SHEET : // plot mode, data sheet
      dc.DrawBitmap( m_plot, m_locations[ICON_PLOT].x+SMO, bm_y+SMO, true);
      break;
    case CO_PLOT_PLOT : // plot mode, plot viewer
      dc.DrawBitmap( m_sheet, m_locations[ICON_PLOT].x+SMO, bm_y+SMO, true);
      break;     
    case CO_TEXT_SHEET : // text mode, data sheet (Can't switch to plot view)
      dc.DrawBitmap( m_presnt, m_locations[ICON_PLOT].x+SMO, bm_y+SMO, true);  // Show the grayed-out spreadsheet icon
      break;     
    case CO_EMPTY : // empty
     default:
      dc.DrawBitmap( m_plot, m_locations[ICON_PLOT].x+SMO, bm_y+SMO, true);
      break;
    }
  dc.DrawBitmap( m_config,  m_locations[ICON_CONFIG].x+SMO, bm_y+SMO, true);
 
  // text range is 0..bm_x
  
  wxSize tsz = dc.GetTextExtent( GetLabel() ); // get the text dimensions  

  int t_y = current.GetHeight() - tsz.GetHeight(); // how much margin 
  if ( t_y < 0 ) t_y = 0; // no margin draw them 0 relative
  else t_y /= 2; // draw them offset down some

  int t_x = m_locations[ICON_HOT].width - tsz.GetWidth(); // how much margin 
  if ( t_x < 0 ) t_x = 0; // no margin draw them 0 relative
  else t_x /= 2; // draw them offset down some
  t_x +=  m_locations[ICON_HOT].x; // add real origin

  // if the text is too big, shorten it? clip it?
  wxDCClipper ralph( dc, m_locations[ICON_HOT] ); // clip

  dc.SetBrush(*wxBLACK_BRUSH);
  dc.SetPen( *wxBLACK_PEN );
  dc.DrawText( GetLabel(), t_x, t_y );
}

int flexiTitle::GetPTObject() const
{
  return m_objhandle;
}

void flexiTitle::SetPTObject ( int handle )
{
  m_objhandle = handle;
  m_objtrans = 0; 
  if( handle == NO_PTOBJ_HANDLE ) 
    {
      // SetHot(false);
      // SetLabel( "empty" );
      // MainToolTip( "empty" );
      // SetToolTip( "empty" );
      // paintNow();
    }
  else
    {
      IdeApplication *app = (IdeApplication *)wxTheApp;
      plot_proxy_object *ppo = app->GetPlotFromHandle( handle ); 
      if (ppo)
	{
	  SetLabel( ppo->GetName() );
	  SetLock( ppo->GetLocked() );
	}
    }
}

void flexiTitle::SetView ( int val )  // tell it a story about icons
{
  m_view = val;
}

int flexiTitle::GetView() const 
{
  return m_view;
}

bool flexiTitle::GetFull() const 
{
  return m_full;
}

void flexiTitle::SetFull ( bool val ) 
{
  m_full = val;
}

void flexiTitle::SetLabel(const wxString& label) 
{
  m_label = label;
}

wxString flexiTitle::GetLabel() const
{
  return m_label;
}

void flexiTitle::MainToolTip( const wxString &str ) 
{
  m_tip = str;
}

/// Sizes the visible window to this window
void flexiTitle::OnSize(wxSizeEvent &event)
{
  const int end_padding = 2;	// Start and end padding
  const int mid_padding = 2;	// Between the icons

  wxSize sz = GetClientSize(); // get the new size
  m_locations.Clear(); // zap it

  // compute the locations
  int bm_x1 = sz.GetWidth() - BMW - end_padding; // geo-locate the icons
  m_locations.Add ( wxRect ( bm_x1, 0, BMW, sz.GetHeight() ) ); // ICON_DEL
  bm_x1 -= BMW + mid_padding;
  m_locations.Add ( wxRect ( bm_x1, 0, BMW, sz.GetHeight() ) ); // ICON_FULL 
  bm_x1 -= BMW + mid_padding;
  m_locations.Add ( wxRect ( bm_x1, 0, BMW, sz.GetHeight() ) ); // ICON_ICON 
 
  int bm_x2 = end_padding;
  m_locations.Add ( wxRect ( bm_x2, 0, BMW, sz.GetHeight() ) ); // ICON_CLEAR 
  bm_x2 += BMW + mid_padding;
  m_locations.Add ( wxRect ( bm_x2, 0, BMW, sz.GetHeight() ) ); // ICON_LOCK 
  bm_x2 += BMW + mid_padding;
  m_locations.Add ( wxRect ( bm_x2, 0, BMW, sz.GetHeight() ) ); // ICON_PLOT
  bm_x2 += BMW + mid_padding;
  m_locations.Add ( wxRect ( bm_x2, 0, BMW, sz.GetHeight() ) ); // ICON_CONFIG
  bm_x2 += BMW + mid_padding;

  m_locations.Add ( wxRect ( bm_x2, 0, bm_x1-bm_x2, sz.GetHeight()) );  // ICON_HOT
   
  event.Skip();
}

// use the location array to figure out where the target
// point is
int flexiTitle::HitTest(const wxPoint& point ) const
{
  static int nnx = 0;
  for ( nnx=0; nnx<m_locations.GetCount(); nnx++)
    {
      if ( m_locations[nnx].Contains(point) ) return nnx;
    }
  return -1; // nothing hit :(
}

void flexiTitle::mouseMoved(wxMouseEvent& event)
{
  wxPoint pos( event.GetPosition() );     
  //wxSize current = GetClientSize();  

  // wxLogMessage( wxT("flexiTitle::mouseMoved(%d) %d,%d"), 
  //event.GetId(), event.GetPosition().x, event.GetPosition().y );
  
  // check mouse move for DND
  if ( event.LeftIsDown() )  // we have qualification 1 for DND
    {
      if ( abs ( event.GetPosition().x - m_drag_pos.x ) > 8
	   || abs ( event.GetPosition().y - m_drag_pos.y ) > 8 )  // phase 2 for DND
	{
	  // wxLogMessage( wxT("flexiTitle::mouseMoved(%d) %d,%d init DND "),
	  //   event.GetId(), event.GetPosition().x, event.GetPosition().y );
	  
	  // get to flexiDesktop to call PrepareForDrop
	  flexiDesktop *fdt = ( flexiDesktop *)SeekByName("flexiDesktop");
	  flexiPanel *myentry = SeekPanel();
	  int mee = -1;
	  if (fdt && myentry)
	    {
	      mee = fdt->GetSlotFromPanel(myentry);
	      fdt->PrepareForDrop( mee );
	    }

	  wxString myStr = wxString::Format ( "SLOT: %d", mee ); // encode slot number for drag operation

	  wxTextDataObject myData ( myStr );
	  wxDropSource dragSource(this);
	  dragSource.SetData(myData);
  
	  wxDragResult dragresult = dragSource.DoDragDrop(wxDrag_CopyOnly); // we "sit" here during a drag.

// 	  switch ( dragresult )
// 	    {
// 	    case wxDragError: wxLogMessage( wxT("title DoDragDrop result=wxDragError ")  ); break;
// 	    case wxDragNone : wxLogMessage( wxT("title DoDragDrop result=wxDragNone ")  ); break;
// 	    case wxDragCopy : wxLogMessage( wxT("title DoDragDrop result=wxDragCopy ")  ); break;
// 	    case wxDragMove : wxLogMessage( wxT("title DoDragDrop result=wxDragMove ")  ); break;
// 	    case wxDragCancel : wxLogMessage( wxT("title DoDragDrop result=wxDragCancel ")  ); break;
// 	    default : wxLogMessage( wxT(" title DoDragDrop result=unknown") ); break;
// 	    }

	}
    }
  
  // see if we are over the icons, if so, change the tooltipper
  int ficon = HitTest(pos);
  
  if ( ficon == ICON_LOCK )        // freeze
    {
      if (GetLock()) SetToolTip ("Unlock current data");
      else SetToolTip ("Lock current data");
    }
  else if ( ficon == ICON_CONFIG ) // config
    SetToolTip ("Settings");
  else if ( ficon == ICON_PLOT )   // plot, spreadsheet icon
    {
      if (GetHtmlActive() && GetSpreadsheetActive()) SetToolTip ("Spreadsheet view only");
      else if (GetHtmlActive()) SetToolTip ("HTML view only");
      else if (GetSpreadsheetActive()) SetToolTip ("View plot");
      else SetToolTip("View spreadsheet");
    }
  else if ( ficon == ICON_CLEAR )  // clear
    {
	  if (GetSpreadsheetActive()) SetToolTip ("Clear text data");
	  else SetToolTip ("Clear plot");
    }
  else if ( ficon == ICON_ICON )   // icon
    SetToolTip ("Minimize to filmstrip");
  else if ( ficon == ICON_FULL )   // full
    {
      if (GetFull()) SetToolTip ("Unmaximize");
      else SetToolTip ("Maximize");
    }
  else if (ficon == ICON_DEL )     // delete
    SetToolTip ("Delete plot");
  else if (ficon == ICON_HOT )     // hot
    SetToolTip ( m_tip );
  else
    event.Skip();
}

void flexiTitle::mouseDown(wxMouseEvent& event)
{
  IdeApplication *app = (IdeApplication *)wxTheApp;
  wxPoint pos( event.GetPosition() );     
  
  // wxLogMessage( wxT("flexiTitle::mouseDown(%d) %d,%d"),
  //    event.GetId(), event.GetPosition().x, event.GetPosition().y );
   
  daadPanel *daad = NULL;
  flexiPanel *myentry = NULL;
  //flexiDesktop *fdt = NULL;
  plot_proxy_object *myobject = NULL;
  bool lockedws = false;
  IdePlotDocument *pdoc = NULL;
  wxWindow *seeker = wxWindow::FindWindowById ( event.GetId() ); // start at the button....
  while (seeker)
    {
      if ( seeker && seeker->GetName() && seeker->GetName().Cmp("wsPanel") == 0 ) // found it daad child
	daad = (daadPanel *)seeker->GetParent();  // daad name changes, get one of its children...
      if ( seeker && seeker->GetName() && seeker->GetName().Cmp("flexiPanel") == 0 ) // found it
  	myentry = (flexiPanel *)seeker;
    //   if ( seeker && seeker->GetName() && seeker->GetName().Cmp("flexiDesktop") == 0 ) // found it
	//fdt = ( flexiDesktop *)seeker;
      seeker = seeker->GetParent();
    }
 
  if (daad) // if we can get to the document, we can drop this pointer in...
    {
      pdoc = (IdePlotDocument *)daad->GetewView()->GetDocument();
    }
  
  // do focus to editor if not there already
  if (myentry)
    {
      myentry->FocusHotEditor();
      myobject = myentry->GetPTObject(); // which plot_proxy_object
       if (app && myobject)
	 lockedws = app->PlotInLockedWs (myobject->GetHandle());
    }
    
  // we double clicked. Toggle window maximize.
  if ( event.ButtonDClick() )
    {
      //  wxLogMessage( wxT("flexiTitle::mouseDown(%d) %d,%d clicked full"), event.GetId(), pos.x, pos.y  );
      if (daad && myentry)
	{
	  flexiDesktop *hdt = daad->GetHotDesktop(); // get the ws
	  if (hdt)
	    {
	      int mee = hdt->GetSlotFromPanel(myentry);
	      if ((mee > -1) && (HitTest(pos) == ICON_HOT))
		{
		  if ( hdt->getFullScreen() == -1 ) // nothing is full screened
		    hdt->fullScreenEntry(mee);  // make this entry full screen
		  else 
		    hdt->clearFullScreen(); // clear full screen

                  hdt->prepareLocations ( false );
                  hdt->layoutLocations();
		}
	    }
	}
    }

  m_drag_pos = event.GetPosition(); // capture this for a DND operation  
  int ficon = HitTest(pos); 
  
  if ( ficon == ICON_PLOT ) // toggle primary and secondary editors  
    {
      if (myentry)
	{
	  myentry->ShowEditor ( !myentry->ShowingEditor() );  // show the plot
	}
    }
  else if ( ficon == ICON_FULL ) // full screen this editor
    {
      //  wxLogMessage( wxT("flexiTitle::mouseDown(%d) %d,%d clicked full"), event.GetId(), pos.x, pos.y  );
      if (daad && myentry)
	{
	  flexiDesktop *hdt = daad->GetHotDesktop(); // get the ws
	  if (hdt)
	    {
	      int mee = hdt->GetSlotFromPanel(myentry);
	      if (mee> -1)
		{
		  if ( hdt->getFullScreen() == -1 ) // nothing is full screened
		  {
		    hdt->fullScreenEntry(mee);  // make this entry full screen
		    SetFull(true);
		  }
		  else
		  {
		    hdt->clearFullScreen(); // clear full screen
		    SetFull(false);
		  }

                  hdt->prepareLocations ( false );
                  hdt->layoutLocations();
		}
	    }
	}
    }
  else if ( ficon == ICON_CONFIG ) // bring up configuration popup menu
    {
      if (myentry) 
	{
 	  if ( myentry->GetContent() > CO_PLOT_PLOT )
	    invoke_text_dialog( myobject, daad, myentry );
	  else 
	    invoke_plot_dialog( myobject, daad, myentry );
	}
    }
  else if ( ficon == ICON_LOCK ) // freeze current variables in plot
    {
      if ( lockedws && pdoc)
	{
	  IdePlotView *viewx = (IdePlotView*) pdoc->GetFirstView();
	  if (viewx)
	    {
	      viewx->SetPlotStatus("Action not allowed in a Locked Workspace", 2 );
	    }
	  return;
	} 

      if ( pdoc && myobject) 
	{
	  pdoc->FreezeUserObject ( myobject->GetHandle() );
	}
    }
  else if ( ficon == ICON_CLEAR ) // clears all variables from plot
    {
      if ( lockedws && pdoc)
	{
	  IdePlotView *viewx = (IdePlotView*) pdoc->GetFirstView();
	  if (viewx)
	    {
	      viewx->SetPlotStatus("Action not allowed in a Locked Workspace", 2 );
	    }
	  return;
	} 
      // wxLogMessage( wxT("flexiTitle::mouseDown(%d) %d,%d clicked clear"), event.GetId(), pos.x, pos.y );
      if ( myentry && pdoc && myobject )
	{
	  myentry->ZapAtlas(); // clear session var atlas
          pdoc->ClearUserObject ( myobject->GetHandle() );
      }
  }
  else if ( ficon == ICON_ICON ) // iconize, really remove plot from workspace
    {
      if ( lockedws && pdoc)
	{
	  IdePlotView *viewx = (IdePlotView*) pdoc->GetFirstView();
	  if (viewx)
	    {
	      viewx->SetPlotStatus("Action not allowed in a Locked Workspace", 2 );
	    }
	  return;
	} 
      // wxLogMessage( wxT("flexiTitle::mouseDown(%d) %d,%d clicked icon"), event.GetId(), pos.x, pos.y  );
      if (daad && myentry && pdoc)
	{
	  flexiDesktop *hdt = daad->GetHotDesktop(); // get the visible ws
	  if (hdt)
	    {
	      workspace_proxy_object *wpo = hdt->GetWorkspace();
	      if (wpo) 
		{
		  int mee = hdt->GetSlotFromPanel(myentry); // what desktop location ?
                  hdt->RemoveSlot( mee ); // clear the ui
                  pdoc->RemovePlotInWorkspace ( wpo->GetHandle(), mee, false ); // update the objects, push ui
		}
	    }
	}     
    }
  else if ( ficon == ICON_DEL ) // delete object use app service
    {
      if ( lockedws && pdoc)
	{
	  IdePlotView *viewx = (IdePlotView*) pdoc->GetFirstView();
	  if (viewx)
	    {
	      viewx->SetPlotStatus("Action not allowed in a Locked Workspace", 2 );
	    }
	  return;
	} 
      // wxLogMessage( wxT("flexiTitle::mouseDown(%d) %d,%d clicked delete"), event.GetId(), pos.x, pos.y );
      if (daad && myentry && pdoc)
	{
	  // CrashHandler action
      std::string crashLog ("User deleted plot: ");
      crashLog += m_label.c_str();
	  stgcore::CommUtils::CrashHandler::getInstance()->addAction(crashLog);
      
	  flexiDesktop *hdt = daad->GetHotDesktop(); // get the ws
	  if (hdt)
	    {
	      workspace_proxy_object *wpo = hdt->GetWorkspace();
	      if (wpo) 
		{
		  int mee = hdt->GetSlotFromPanel(myentry);// get ptobject slot
                  hdt->RemoveSlot( mee ); // clear the ui
		  pdoc->RemovePlotInWorkspace ( wpo->GetHandle(), mee, true ); // update the objects
 		}
	    }
	}
    }
  else if ( ficon == ICON_HOT ) // hnalband: SPR140377: Clicking on individual plot title bar will set focus to plot such that the CTRL overlay works.
    {
    }
  else
    event.Skip();

  // If the user clicked on an icon, update the titlebar  RM 1/14/2012
  if (ficon != -1)
    Refresh();//paintNow();	
}
 
void flexiTitle::mouseReleased(wxMouseEvent& event)
{
  // wxLogMessage( wxT("flexiTitle::mouseReleased(%d) %d,%d"), event.GetId(), event.GetPosition().x, event.GetPosition().y );
  m_drag_pos = wxPoint(-1,-1); // for DND support

  IdeApplication *app = (IdeApplication *)wxTheApp;
  wxPoint pos( event.GetPosition() );     
  
  // wxLogMessage( wxT("flexiTitle::mouseDown(%d) %d,%d"), event.GetId(), event.GetPosition().x, event.GetPosition().y );
 
  daadPanel *daad = NULL;
  flexiPanel *myentry = NULL;
  //flexiDesktop *fdt = NULL;
  wxWindow *seeker = wxWindow::FindWindowById ( event.GetId() ); // start at the button....
  while (seeker)
    {
      if ( seeker && seeker->GetName() && seeker->GetName().Cmp("wsPanel") == 0 ) // found it daad child
	daad = (daadPanel *)seeker->GetParent();  // daad name changes, get one of its children...
      if ( seeker && seeker->GetName() && seeker->GetName().Cmp("flexiPanel") == 0 ) // found it
  	myentry = (flexiPanel *)seeker;
    //   if ( seeker && seeker->GetName() && seeker->GetName().Cmp("flexiDesktop") == 0 ) // found it
	//fdt = ( flexiDesktop *)seeker;
      seeker = seeker->GetParent();
    }
  
  int ficon = HitTest(pos); 

  // do (only) the hot set here so we dont have to set the hot state for a drag operation
 
  if ( ficon == ICON_HOT )  // change hot
    {
      //wxLogMessage( wxT("flexiTitle::mouseDown(%d) %d,%d clicked active"), event.GetId(), pos.x, pos.y );
      if (daad && myentry)
	{
	  flexiDesktop *visws = daad->GetHotDesktop(); // get the ws
	  if (visws)
	    {
	      workspace_proxy_object *wpo = visws->GetWorkspace();
	      if (wpo) 
		{
		  plot_proxy_object *pto = myentry->GetPTObject();
		  if ( pto )
		    {
		      if (pto->GetPType() == PTOBJ_PLOT ) wpo->SetHotPlot(pto);
		      else if (pto->GetPType() == PTOBJ_TEXT ) wpo->SetHotText(pto);
		      else if ( pto->GetPType() == PTOBJ_HTML ) { } // do nothing?
		      else 
			{
			  wpo->SetHotText ( pto );
			  wpo->SetHotPlot ( pto );
			}
		    }
		}
	      visws->refreshViews();
	    }
	}
    }
  else
    event.Skip();

  event.Skip();
}
 
void flexiTitle::mouseLeftWindow(wxMouseEvent& event)
{
  // wxLogMessage( wxT("flexiTitle::mouseLeftWindow(%d) %d,%d"), event.GetId(), event.GetPosition().x, event.GetPosition().y );
  event.Skip();
}


void flexiTitle::rightClick(wxMouseEvent& event)
{
  wxPoint pos( event.GetPosition() );
  wxMenu menu;
  menu.Append( PLOT_POPUP2_1, "Rename..." );
  menu.Append( PLOT_POPUP2_2, "Configure...");
  menu.Append( PLOT_POPUP2_3, "Toggle Editor" );
  menu.Append( PLOT_POPUP2_4, "Lock Data" );
  menu.Append( PLOT_POPUP2_5, "Clear Data" );
  menu.Append( PLOT_POPUP2_6, "Hide plot" );
  menu.Append( PLOT_POPUP2_7, "Full Screen");
  menu.Append( PLOT_POPUP2_8, "Delete plot" );
  PopupMenu(&menu, pos.x, pos.y);
}

void flexiTitle::OnCommand ( wxCommandEvent &event ) 
{
  IdeApplication *app = (IdeApplication *)wxTheApp;
  daadPanel *daad = NULL;
  flexiPanel *myentry = NULL;
  //flexiDesktop *fdt = NULL;
  wxWindow *seeker = wxWindow::FindWindowById ( GetId() ); // start at the button....
  while (seeker)
    {
      if ( seeker && seeker->GetName() && seeker->GetName().Cmp("wsPanel") == 0 ) // found it daad child
	daad = (daadPanel *)seeker->GetParent();  // daad name changes, get one of its children...
      if ( seeker && seeker->GetName() && seeker->GetName().Cmp("flexiPanel") == 0 ) // found it
  	myentry = (flexiPanel *)seeker;
    //   if ( seeker && seeker->GetName() && seeker->GetName().Cmp("flexiDesktop") == 0 ) // found it
	//fdt = ( flexiDesktop *)seeker;
      seeker = seeker->GetParent();
    }
 
  switch (event.GetId())
    {
    case PLOT_POPUP2_1: // "Rename..."
      {
	if (myentry)
	  {
	    wxString objname = "Untitled";
	    if (myentry->GetPTObject())
	      objname = myentry->GetPTObject()->GetName();
	    wxString newname = ::wxGetTextFromUser( "Rename Plot",
						    "Enter new name",
						    objname,
						    this,
						    wxDefaultCoord, 
						    wxDefaultCoord, 
						    true);
	    if (!newname.IsEmpty())
	      {
		if (daad) // if we can get to the document, we can drop this pointer in...
		  {
		    IdePlotDocument *pdoc = (IdePlotDocument *)daad->GetewView()->GetDocument();
		    if (pdoc && myentry && myentry->GetPTObject())
		      pdoc->RenamePlot( myentry->GetPTObject()->GetHandle(), newname );
		  }
	      }
	  }
      }
      break;
    case PLOT_POPUP2_2: // "Configure..."
      {
	if (myentry )
 	  if ( myentry->GetContent() > CO_PLOT_PLOT )
	    invoke_text_dialog( myentry->GetPTObject(), daad, myentry );
	  else 
	    invoke_plot_dialog( myentry->GetPTObject(), daad, myentry );
      }
      break;
     case PLOT_POPUP2_3: // "Toggle Promary Editor"
      {
	if (myentry)
	  myentry->ShowEditor ( !myentry->ShowingEditor() );  // show the plot
      }
      break;
    case PLOT_POPUP2_4: // "Lock Data"
      {
	if (myentry && daad) 
	  {
	    plot_proxy_object *myobject = myentry->GetPTObject(); // which plot_proxy_object
	    if (daad) // if we can get to the document, we can drop this pointer in...
	      {
		IdePlotDocument *pdoc = (IdePlotDocument *)daad->GetewView()->GetDocument();
		if (pdoc && myobject)
		  pdoc->FreezeUserObject ( myobject->GetHandle() );
	      }
	  }
      }
      break;
    case PLOT_POPUP2_5: // "Clear Data" in plot
      {
	if (daad && myentry)
	  {
	    if ( myentry->GetPTObject() ) 
	      {
		app->ClearVarsFromPlotHandle ( myentry->GetPTObject()->GetHandle() );
		flexiDesktop *hdt = daad->GetHotDesktop(); // get the ws
		if (hdt)
		  {
		    hdt->refreshViews();  // look at object see if we need to refresh data
		  }
	      }
	  }
      }
      break;
     case PLOT_POPUP2_6: // Hide "Icon" plot
      {
	if (daad && myentry)
	  {
	    IdePlotDocument *doc = (IdePlotDocument *) daad->GetewView()->GetDocument();
	    flexiDesktop *hdt = daad->GetHotDesktop(); // get the visible ws
	    if (hdt && doc)
	      {
		workspace_proxy_object *wpo = hdt->GetWorkspace();
		if (wpo) 
		  {
		    int mee = hdt->GetSlotFromPanel(myentry); // what desktop location ?
		    if ( myentry->GetPTObject())   // is there an object under it ?
		      hdt->RemoveSlot( mee ); // clear the ui
		    doc->RemovePlotInWorkspace ( wpo->GetHandle(), mee, false ); // update the objects, push ui
		  }
	      }
	  }     
      }
      break;
    case PLOT_POPUP2_7: // "Fullscreen"
      {
	if (daad && myentry)
	  {
	    flexiDesktop *hdt = daad->GetHotDesktop(); // get the ws
	    if (hdt)
	      {
		int mee = hdt->GetSlotFromPanel(myentry);
		if (mee> -1)
		  {
		    if ( hdt->getFullScreen() == -1 ) // nothing is full screened
		      hdt->fullScreenEntry(mee);  // make this entry full screen
		    else 
		      hdt->clearFullScreen(); // clear full screen

                    hdt->prepareLocations ( false );
                    hdt->layoutLocations();
		  }
	      }
	  }
      }
      break;
    case PLOT_POPUP2_8: // "Delete" plot
      {
	if (daad && myentry)
	  {
	    IdePlotDocument *doc = (IdePlotDocument *) daad->GetewView()->GetDocument();
	    flexiDesktop *hdt = daad->GetHotDesktop(); // get the ws
	    if (hdt && doc)
	      {
		workspace_proxy_object *wpo = hdt->GetWorkspace();
		if (wpo) 
		  {
		    int mee = hdt->GetSlotFromPanel(myentry);// get ptobject slot
		    if ( myentry->GetPTObject()) 
                        hdt->RemoveSlot( mee ); // clear the ui
		    doc->RemovePlotInWorkspace ( wpo->GetHandle(), mee, true ); // update the objects
		  }
	      }
	  }
      }
      break;
    }
}


void flexiTitle::SetLock ( bool value ) 
{
  m_freeze = value;
}

bool flexiTitle::GetLock() const 
{
  return m_freeze;
}

void flexiTitle::SetHot ( bool ena )
{
  if ( ena )  // do some coloring
    {
      SetBackgroundColour( HIGHLIGHT_COLOR );
    }
  else 
    {
      wxColor def_color = GetParent()->GetBackgroundColour();
      SetBackgroundColour( def_color );
    }
}

 
void flexiTitle::OnFlyCommand ( wxCommandEvent &event ) 
{
  event.Skip();
}


void flexiTitle::refreshView()   // look at object see if we need to refresh data
{
  IdeApplication *app = (IdeApplication *)wxTheApp;
  plot_proxy_object *obj = app->GetPlotFromHandle( GetPTObject() );

  if ( obj && m_objtrans != obj->GetTitleTransaction() )
    { 
      SetLabel( obj->GetName() );
      SetLock( obj->GetLocked() || (!obj->GetReceivesUpdates() && obj->NumVars() > 0) );
      
      // put in a tooltip of the varnames
      wxString l_title = "";
      l_title.Append ( obj->GetName() );
      l_title.Append ( "\n" );
      
      int nn = 0, num = obj->NumVars();
      for ( nn = 0; nn<num; nn++)
	{
	  l_title.Append ( "Variable: " );
	  l_title.Append ( obj->GetVariableName(nn) );
	  if (nn<num-1) l_title.Append ("\n");
	}
      MainToolTip( l_title );
      SetToolTip( l_title );
      m_objtrans = obj->GetTitleTransaction();
    }
  else if (obj == NULL ) 
    {
      SetLabel( "" );
      MainToolTip( "" );
      SetToolTip( "" );
      SetLock(false);
      m_objtrans = 0;
    }
}

void flexiTitle::DebugDump ( const wxString &mess )
{
  wxLogMessage( wxT("flexiTitle::DebugDump() `%s` 0x%tX %s "), m_label.c_str(), (uintptr_t)this, mess.c_str() );
  wxLogMessage( wxT("   object handle=%d "), 
		GetPTObject() );
  wxLogMessage( wxT("   tip=%s"), m_tip.c_str() );
  /*  dont need this spam
      int nnx = 0;
      for ( nnx=0; nnx<m_locations.GetCount(); nnx++)
      {
      wxLogMessage( wxT("   loc[%d] = %d,%d %dx%d"), nnx,
      m_locations[nnx].x,
      m_locations[nnx].y,
      m_locations[nnx].width,
      m_locations[nnx].height );
      }
  */
}

 
// =========================================================
//
// iconRendererRefData - custom bitmap renderer with special Val things...
//
// =========================================================
IMPLEMENT_DYNAMIC_CLASS( iconRendererRefData, wxSheetCellBitmapRendererRefData )
#define MARGIN 2

iconRendererRefData:: iconRendererRefData(const wxBitmap& bitmap, int align)
  : wxSheetCellBitmapRendererRefData ( bitmap, align ),
    m_closer(thumb_closer_xpm),
    is_in_workspace(true)
{
}

void iconRendererRefData::Draw(wxSheet& sheet,
		    const wxSheetCellAttr& attr,
		    wxDC& dc, 
		    const wxRect& rect_,
		    const wxSheetCoords& coords,
		    bool isSelected ) 
{
  wxSheetCellRendererRefData::Draw(sheet, attr, dc, rect_, coords, isSelected);
  
  wxRect rect(rect_); // copy the cells area
  
  if (is_in_workspace)  // hilight icons in active workspace
    {
      wxPen penc = dc.GetPen(); //cache current values
      wxBrush brushc = dc.GetBrush();
      dc.SetBrush( HIGHLIGHT_COLOR );   // set new values
      dc.SetPen  ( HIGHLIGHT_COLOR );
      dc.DrawRectangle(rect.x, rect.y, rect.width, rect.height );  // draw
      dc.SetBrush( brushc ); // restore old values
      dc.SetPen( penc );
    }

  wxSize bmpSize;
  if (m_bitmap.Ok())  // seed the bmpSize to the current used bitmap extents
    {
      bmpSize.x = m_bitmap.GetWidth();
      bmpSize.y = m_bitmap.GetHeight();
    }
  
    // use some internal function to determine the txtSize extents...
  wxSize txtSize(wxSheetCellStringRendererRefData::GetBestSize(sheet, attr, dc, coords));   
  
  if ((txtSize.x == 0) && (bmpSize.x == 0)) // both have 0 extents, bail
    return;
  
  int margin = 2;
  
  if ((txtSize.x == 0) || (bmpSize.x == 0)) // if one or the other has no extents, there
    margin = 0;                             // wont need to be any margin, otherwise use 2 pixels.
  
  int txt_align = attr.GetAlignment();  // get text alignment directive out of attr
  int bmp_align = m_align;   // get bitmap alignment out of renderer
  wxRect bmpRect(wxPoint(0,0), bmpSize); // make a rectangle for the bitmap, using extents
  wxRect txtRect(wxPoint(0,0), txtSize); // make a rectangle for the text, using extents
  if (txtSize.x > 0)    // if there is text,
    txtRect.Inflate(1); // Increases the size of the rectangle.

  rect.Inflate(-1); // decrease the size of the main rect ( for the select box?)

  ReallyAlignBmpTextRects( rect, bmp_align, txt_align, margin, bmpRect, txtRect ); // do layout

  rect.Inflate(1); // make the main rect original size again
  
  if ((txtRect.width > 0) && (txtRect.height > 0)) // if there is text, render it
    wxSheetCellStringRendererRefData::DoDraw(sheet, attr, dc, txtRect, coords, isSelected);
  
  if (m_bitmap.Ok() && (bmpRect.width > 0) && (bmpRect.height > 0)) // if there is a bmp, render it
    {
      dc.SetClippingRegion(rect);
      bmpRect.SetPosition(wxSheet::AlignInRect(m_align, bmpRect, bmpSize));
      dc.DrawBitmap(m_bitmap, bmpRect.x, bmpRect.y, true);
      dc.DestroyClippingRegion();
    }
  
  //the VG closer box...
  dc.DrawBitmap( m_closer, rect.x+(rect.width-13), rect.y+3, true);
}

// Takes the input bounding rect, and the alignment for the bitmap and text
//   The size of the bmpRect and textRect must match the size of the items
//     but the position is unused.
//   Fills the bmpRect and textRect with 
//     suitable values to best fit within the given rect
   	
// fyi - we are using wxSHEET_BMPREN_BMPBELOW
// BMP Enumeration values:
//     wxSHEET_BMPREN_BMPLEFT  = bmp to left of text
//     wxSHEET_BMPREN_BMPRIGHT = bmp to right of text
//     wxSHEET_BMPREN_BMPABOVE = bmp above text
//     wxSHEET_BMPREN_BMPBELOW = bmp below text
//     wxSHEET_BMPREN_BMPEXPAND = bmp aligned within extra space
//                                  hijack this as a directive to center bmp below text?

void iconRendererRefData::ReallyAlignBmpTextRects(const wxRect& rect, // total area
						  int bmp_align,      // where to place bitmap
						  int text_align,     // where to place text
						  int margin,         // how much margin to use
						  wxRect& bmpRect,    // resulting bmp rect
						  wxRect& txtRect)    // resulting text rect
{
  bool txt1st = (( bmp_align & wxSHEET_BMPREN_BMPRIGHT) != 0)  // bmp to right of text (false)
    || ((bmp_align & wxSHEET_BMPREN_BMPBELOW) != 0);           // or bmp below text(true) 
  
  bool expand1st = (!txt1st && ((bmp_align & wxSHEET_BMPREN_BMPEXPAND) != 0)) // not true
    || ( txt1st && ((bmp_align & wxSHEET_BMPREN_BMPEXPAND) == 0));
  
  wxSize size1(txt1st ? txtRect.GetSize() : bmpRect.GetSize());
  wxSize size2(txt1st ? bmpRect.GetSize() : txtRect.GetSize());
  wxRect rect1(rect);
  wxRect rect2(rect);
  
  if ((( bmp_align & wxSHEET_BMPREN_BMPABOVE) != 0)    // bmp above text (false)
      || ((bmp_align & wxSHEET_BMPREN_BMPBELOW) != 0)) // or bmp below text(true)  
    {
      // too tall
      if (size1.y + size2.y + margin > rect.height)
        {
	  rect1.height = size1.y + 1;
	  // only push second to bottom if it doesn't fall off
	  if (size2.y < rect.height)
            {
	      rect2.y = rect.GetBottom() - size2.y - 1;
	      rect2.height = size2.y;
            }
        }
      else // fits within rect
        {
	  // 1st will take any extra area, else pin to edge
	  if (expand1st) // when we get to this fork in the road, take it
            {            // size1,rect1 should be the txt, size2,rect2 = bmp
	      rect1.height -= size2.y + margin;
	      rect2.y = rect1.GetBottom() + margin + 1;
	      rect2.height = size2.y + 1;
	      // VG need to center rect2 here...
	      int center = (rect.width - bmpRect.width) / 2;
	      rect2.x += center; // do it
	      rect2.y -= 2; // and move it up some
            }
	  else
            {
	      rect1.height = size1.y + 1;
	      rect2.y = rect1.GetBottom() + margin + 1;
	      rect2.height = rect.GetBottom() - rect2.y + 1;
            }
        }
    }
  else // RIGHT or LEFT
    {
      // too wide
      if (size1.x + size2.x + margin > rect.width)
        {
	  rect1.width = size1.x + 1;
	  // only push second to right if it doesn't fall off
	  if (size2.x < rect.width)
            {
	      rect2.x = rect.GetRight() - size2.x - 1;
	      rect2.width = size2.x;
            }
        }
      else // fits within rect
        {
	  // 1st will take any extra area, else pin to edge
	  if (expand1st)
            {
	      rect1.width -= size2.x + margin;
	      rect2.x = rect1.GetRight() + margin + 1;
	      rect2.width = size2.x + 1;
            }
	  else
            {
	      rect1.width = size1.x + 1;
	      rect2.x = rect1.GetRight() + margin + 1;
	      rect2.width = rect.GetRight() - rect2.x + 1;
            }
        }
    }

  txtRect = txt1st ? rect1 : rect2;
  bmpRect = txt1st ? rect2 : rect1;
}

bool iconRendererRefData::Copy(const iconRendererRefData& other) 
{ 
  SetBitmap(other.GetBitmap()); 
  return wxSheetCellStringRendererRefData::Copy(other);
}
 

void iconRendererRefData::SetIsInWorkspace( bool val ) 
{
  is_in_workspace = val;
}


















// simp drag and drop handling -- wuach out for tooltips!
bool thumbTextDropTarget::OnDropText ( wxCoord xx, wxCoord yy, const wxString &str ) 
{
  int is_slot = false;
  wxString nstr;
  long slot = -1;
  long handle = -1;

  if ( str.Find("SLOT") != wxNOT_FOUND ) // found SLOT, decode following slot number
    {
      is_slot = true;
      nstr = str.AfterLast(':' );
      nstr.ToLong ( &slot );
    }
  else if ( str.Find("OBJECT") != wxNOT_FOUND ) // found OBJECT, decode objects handle
    {
      is_slot = false;
      nstr = str.AfterLast(':' );
      nstr.ToLong ( &handle );
    }

//   wxLogMessage( wxT("thumbTextDropTarget::OnDropText (%d,%d) str = %s "), xx, yy, str.c_str() );
//   wxLogMessage( wxT("thumbTextDropTarget::OnDropText() the owner is %s, %s, slot[%d], handle[%d]"),
//     		m_owner? m_owner->GetName().c_str():"NULL",
//     		is_slot?"Slot Action":"Object Action", slot, handle );
  
  workspace_proxy_object *myws = NULL;
  IdeApplication *app = (IdeApplication *)wxTheApp;
  flexiDesktop *fdt = dynamic_cast< flexiDesktop*>(m_owner);
  if (fdt)
    {
      myws = fdt->GetWorkspace();
 
      IdePlotDocument *pdoc = (IdePlotDocument *)fdt->GetewView()->GetDocument();
      int hit = fdt->HitTest ( xx, yy );
//  fprintf (stderr,"thumbTextDropTarget::OnDropText() flexiDesktop hit=%d from %d, wslocked=%d\n",
// 	  hit, fdt->GetDragSlot(), myws->IsLockedWs() );
      if (is_slot) 
	{
 	  if ( pdoc )

	    {
              fdt->SwapSlots(fdt->GetDragSlot(), hit);
              pdoc->SwapPlotsInWorkspace ( fdt->GetWorkspace()->GetHandle(), fdt->GetDragSlot(), hit );
	    }
	}
      else // add to workspace, unless its a empty place
	{
          pdoc->AddPlotToWorkspace ( fdt->GetWorkspace()->GetHandle(), handle, -1, false );
	}
    }
  else  // its a plot,text,sheet, we'll have to go up the parent chain to get to the flexiPanel, flexiDesktop 
    {
      flexiPanel *myentry = NULL;
      wxWindow *seeker = wxWindow::FindWindowById ( m_owner->GetId() ); // start at the button....
      while (seeker)
	{
	  if ( seeker && seeker->GetName() && seeker->GetName().Cmp("flexiDesktop") == 0 ) // found it
	    fdt = ( flexiDesktop *)seeker;
	  if ( seeker && seeker->GetName() && seeker->GetName().Cmp("flexiPanel") == 0 ) // found it
	    myentry = (flexiPanel *)seeker;
	  seeker = seeker->GetParent();
	}

//  fprintf( stderr,"thumbTextDropTarget::OnDropText()!fdt Owner %s %s, slot[%d], handle[%d] %X %X\n",
//     		    m_owner? m_owner->GetName().c_str():"NULL",
// 	is_slot?"SLOT action":"OBJECT action", slot, handle, fdt, myentry );
      
      if ( fdt && myentry )
	{
	  myws = fdt->GetWorkspace();
	  IdePlotDocument *pdoc = (IdePlotDocument *)fdt->GetewView()->GetDocument();
 	  int mee = fdt->GetSlotFromPanel(myentry);
          if (mee == -1)
          {
              wxLogMessage ("Drop target was -1");
              return false;
          }

//  fprintf (stderr, "thumbTextDropTarget::OnDropText() owner %s doc=%X mee=%d\n",
//      		    m_owner? m_owner->GetName().c_str():"NULL",  pdoc, mee );

	  if (is_slot) // do a desktop slot swap
	    { 
              fdt->SwapSlots(fdt->GetDragSlot(), mee);
	      if (pdoc) pdoc->SwapPlotsInWorkspace ( fdt->GetWorkspace()->GetHandle(), fdt->GetDragSlot(), mee ); 
	    }
	  else // add to workspace, then desktop
	    {
	      if (myws && myws->IsLockedWs())
		{
		  return false; // no drops on locked ws 
		  //  if (pdoc) pdoc->AddPlotToWorkspace ( fdt->GetWorkspace()->GetHandle(), handle, -1, false );
		}
	      else  // as per concept
              {
                  fdt->SetSlotHandle (mee, handle);
                  if (pdoc) pdoc->SetPlotInWorkspace ( fdt->GetWorkspace()->GetHandle(), handle, mee );
              }
	    }
	}
    }
  return true;
}






//=======================================================================
//
// class proxyObjectIcon 
//
//=======================================================================
proxyObjectIcon::proxyObjectIcon ( FilmstripCtrl *parent, int handle ) 
  :
    m_parent(parent),
    m_object_handle(handle), // proxy object handle
    m_objtrans (-1), // object transaction count
    m_renderBitmap (128, 128), // render plots onto this bitmap
    m_bufferBitmap(64, 64),
    m_bitmap(64, 64), // generated bitmap
    m_renderer(true)
{
    // clear the existing bitmap
    wxMemoryDC tempDC(m_bitmap);
    tempDC.SetBackground(*wxWHITE_BRUSH);
    tempDC.Clear();
    m_bufferBitmap = m_bitmap; // clear this one, too
    m_dc = new wxMemoryDC;
    m_dc->SelectObject(m_renderBitmap);
    m_pls = new wxPLplotstream ((wxDC*)m_dc, m_renderBitmap.GetHeight(), m_renderBitmap.GetWidth());
    m_renderer.SetStream(m_pls);
    m_renderer.SetSize(m_renderBitmap.GetWidth(), m_renderBitmap.GetHeight());
    // some of these are being created BEFORE the FilmstripCtrl is done being created, and its view is not yet set
    if (m_parent->GetParent()) // so go get the view from the parent filmPanel, where there is a valid view 
      {
	if ( ((filmPanel*)m_parent->GetParent())->GetewView())
	  {
	    m_renderer.SetSiteSource( ((filmPanel*)m_parent->GetParent())->GetewView()->GetSiteData() );
	  }
      }
}

proxyObjectIcon::~proxyObjectIcon ()
{
  if (m_pls) // if you dont remove these, the handles dont get reused!
    {
      //       PLINT strm = 0;
      //       m_pls->gstrm (&strm);
      //       fprintf ( stderr, "~proxyObjectIcon () plplotstream handle = %d\n", strm );
      //       if (strm > 0)
      delete m_pls;
      m_pls = NULL;
    }
  
  m_object_handle = -1;
//  m_bitmap.UnRef();
//  if (m_buffer)
//      free (m_buffer);
}

wxBitmap proxyObjectIcon::GetBitmap() 
{
  return m_bitmap;
}

int proxyObjectIcon::GetObjHandle() const
{
  return m_object_handle;
}

int proxyObjectIcon::GetObjTrans() const
{
  return m_objtrans;
}


void proxyObjectIcon::SetObjTrans ( signed int trc )
{ 
  m_objtrans = trc;
}

bool proxyObjectIcon::UpdateBitmap(bool forceRender)
{
    bool rval = false;
    IdeApplication *app = (IdeApplication *)wxTheApp;
    plot_proxy_object *ppo = (app) ? app->GetPlotFromHandle( GetObjHandle() ) : NULL; 
    if ( ppo && (forceRender || GetObjTrans() != ppo->GetThumbnailTransaction()))  // object has new data
    {
        // render the thumbnail. This may be a complete render, or the plot renderer may have
        // queued up a bunch of plplot commands. If the render completed, update the transaction
        // count and return true which will flag the calling function to update the filmstrip
        if ((rval = RenderThumbnail()))
            SetObjTrans ( ppo->GetThumbnailTransaction() ); // and get the transaction count
        }
    return rval;
}

//
// The plot renderer calls this function when the render is completed, so that we know to
// update the transaction count and copy the bitmap into the filmstrip.
void proxyObjectIcon::OnRenderComplete ( wxCommandEvent &event ) 
{
    if (event.GetId() == IDE_PLOT_RENDER_COMPLETE)
    {
    wxImage myimg = m_renderBitmap.ConvertToImage();
        m_bufferBitmap = wxBitmap( myimg.Scale( 64, 64, wxIMAGE_QUALITY_HIGH ) ); // scale it down to icon size
        m_bitmap = m_bufferBitmap;
        m_parent->RefreshIcon(m_object_handle); // display the bitmap on the filmstrip
    }
    //
    // update the onscreen progress indicator
    else if (event.GetId() == IDE_PLOT_RENDER_PROGRESS)
    {
        m_bitmap = m_bufferBitmap;
        wxMemoryDC dc (m_bitmap);
        int width = 52;
        int height = 4;
        int x = 6;
        int y = 30;
        dc.SetPen(wxPen(wxT("black"), 1, wxSOLID));
        dc.SetBrush (*wxTRANSPARENT_BRUSH);
        dc.DrawRectangle (x, y, width, height);
        dc.SetPen(*wxTRANSPARENT_PEN);
        dc.SetBrush(wxBrush( ZOOM_COLOR, wxSOLID ));
        dc.SetLogicalFunction(wxAND);
        dc.DrawRectangle (x+1, y+1, (width-2) * event.GetInt() / 100, height-2);
        m_parent->RefreshIcon(m_object_handle);
    }
}

bool proxyObjectIcon::ProcessRenderQueue ()
{
  bool rval = false;
  //
  // check the transaction count and the needs redraw flag
  IdeApplication *app = (IdeApplication *)wxTheApp;
  plot_proxy_object *ppo = (app) ? app->GetPlotFromHandle( GetObjHandle() ) : NULL;
  bool isPlot = ( ppo && ppo->GetPType() == PTOBJ_PLOT );
  signed int thumbtrans = (ppo) ? ppo->GetThumbnailTransaction() : -1;
  bool bitmapChanged = false;

  if (isPlot)
  {
      // If needs redraw is set, start the render.
      // If the transaction counts don't match and we aren't already in mid-render
      // start a render.
      m_renderer.CheckForSitesChange();
      if (m_renderer.NeedsRedraw() || m_objtrans != thumbtrans)
      {
          bitmapChanged = UpdateBitmap(true);
          rval = true;
      }
  }
  else if (m_objtrans != thumbtrans)
  {
      bitmapChanged = UpdateBitmap();
      rval = true;
  }
  // if the calls above resulted in an update to the bitmap, 
  // display the new bitmap on the filmstrip
  if (bitmapChanged)
        m_parent->RefreshIcon(m_object_handle);
 
  return rval;
}

// =========================================================
//
// FilmstripCtrl  -- a derived wxSheet  
//
// =========================================================
 
FilmstripCtrl::FilmstripCtrl( wxWindow* parent, wxWindow* filmPanelParent, wxWindowID id, 
			      const wxPoint& pos, 
			      const wxSize& size,
			      signed int style )  
  : wxSheet(filmPanelParent, id, pos, size, style ), 
    m_ewview(NULL),
    m_filmpanel(NULL),
    m_tipper(NULL),   // Mylenes tooltips from test editor
    m_tip_timer(NULL), 
    m_current_tip(wxEmptyString),
    m_current_rect(),
    m_show_tool_tips(true),
    m_tip_delay(500), // was 1000
    m_dragresult(wxDragNone),
    m_objects(),  // array of object handles
    m_pics(),
    m_objtrans(0)
{ 
  // create space in the sheet
  CreateGrid( 0, 0 );
  AppendRows(2);
  AppendCols(1);

  // remove the labels on the columns and rows...
   
  EnableDragRowSize (false);
  EnableDragColSize (false); 
  SetColLabelHeight(0);
  SetRowLabelWidth(0);

  //wxSize filsz = GetSize();
  SetRowHeight(0, BMSIZE + 23);
  SetRowHeight(1, 20);

  // sync to object
  ComposeFromObject();

  //ask the parent control for the view and assign it here
  m_ewview = ((filmPanel*)filmPanelParent)->GetewView(); 

}



FilmstripCtrl::~FilmstripCtrl() 
{ 
  killTipTimer();
  m_ewview = NULL;
  m_filmpanel = NULL;
  m_tipper = NULL;
  m_tip_timer = NULL;
}

wxColour FilmstripCtrl::GetGroupColour(int groupnum)
{
  if ( groupnum % 4 == 1 ) return wxColour ( 0xD0, 0x60, 0x60 );  
  else if ( groupnum % 4 == 2 ) return wxColour ( 0x60, 0xD0, 0x60 );  
  else if ( groupnum % 4 == 3 ) return wxColour ( 0x60, 0x60, 0xD0 );  
  return wxColour ( 0xD0, 0xD0, 0xD0 ); 
}

int FilmstripCtrl::GetIndexFromHandle ( int handle )
{
  static int nn = 0;
  for ( nn=0; nn< m_objects.GetCount(); nn++ )
    {
      if ( m_objects[nn] == handle )
	return nn;
    } 	  
  return -1;
}

int FilmstripCtrl::GetHandleFromIndex ( int indx ) 
{
  if ( indx >= 0 && indx < m_objects.GetCount() )
    return m_objects[indx];
  return -1;
}

//
// create icon objects which do not exist yet. The actual update of the
// icons is handled during the OnIdle events.
void FilmstripCtrl::UpdateIcons(bool forceRender)
{
    //
    // delete icons which are no longer in m_objects
    std::map<int,proxyObjectIcon*>::iterator m_picsIter = m_pics.begin();
    while (m_picsIter != m_pics.end())
    {
        int handle = m_picsIter->first;
        proxyObjectIcon *icon = m_picsIter->second;
        m_picsIter++; // Note: increment iterator before removing the entry from the map
        if (GetIndexFromHandle(handle) == -1)
        {
            m_pics.erase(handle);
            if (icon)
                delete icon;
        }
    }
    //
    // add new icons which are missing from the map
  proxyObjectIcon* poi = NULL;
    for ( int nn = 0; nn<m_objects.GetCount(); nn++ ) // get the plot handles
    {
      poi = GetObjectIcon( m_objects[nn] );
        if (!poi)// not present, create and initialze it
	{
            poi = new proxyObjectIcon ( this, m_objects[nn] );
            m_pics[m_objects[nn]] = poi;
        }
        RefreshIcon(m_objects[nn]);
    }
}   

//
// This function is typically called from the proxyObjectIcon class to
// display its bitmap on the FilmstripCtrl
void FilmstripCtrl::RefreshIcon (int obj_handle)
{
    int nn = GetIndexFromHandle (obj_handle);
    if (nn != -1)
    {
        proxyObjectIcon *icon = GetObjectIcon(obj_handle);
        if (icon)
        {
            wxSheetCellRenderer bmpxRenderer( new iconRendererRefData ( icon->GetBitmap(), wxSHEET_AttrAlignTop|wxSHEET_AttrAlignLeft|wxSHEET_BMPREN_BMPBELOW)); 
            SetAttrRenderer(wxSheetCoords(0,nn), bmpxRenderer);
            
          // Tag the icon as part of the current (hot) workspace or not  RM 2/15/2012
          iconRendererRefData *myref = dynamic_cast<iconRendererRefData*>( bmpxRenderer.GetRefData() );
          if ( myref )
          {
            IdeApplication *app = (IdeApplication *)wxTheApp;
            workspace_proxy_object *wpo = app->GetWorkspaceFromHandle(app->GetHotWorkspaceHandle());
            if (wpo == NULL || !wpo->GetProxyByHandle( obj_handle ))
              myref->SetIsInWorkspace(false);
            else
              myref->SetIsInWorkspace(true);
          }
       }
    }
}

proxyObjectIcon* FilmstripCtrl::GetObjectIcon( int obj_handle )
{
    return (m_pics.count(obj_handle) != 0) ? m_pics[obj_handle] : NULL;
}

// default way to sort objects, by group number.
static bool filmsort (plot_proxy_object *ii, plot_proxy_object *jj)
{ 
  return ( ii->GetGroupHandle() < jj->GetGroupHandle() ); 
}

 
int FilmstripCtrl::ComposeFromObject()
{
    BeginBatch();
    IdeApplication *app = (IdeApplication *)wxTheApp;
    if (app && m_objtrans != app->GetFilmTransaction()) // something changed, rebuild everything
    {
        int np = (app) ? app->NumPlots() : 0; // need to sort by group handle ( and name )
// fprintf(stderr, "FilmstripCtrl::ComposeFromObject rebuilding: objtrans=%ld, filmtrans=%ld, %d plots\n",
//   m_objtrans, app->GetFilmTransaction(), np );

        vector <plot_proxy_object *>plots; // array of plot/tabular objects 133179
        for (  int nn = 0; nn<np; nn++ )      // get a copy of the plots
        {
            plot_proxy_object *plt = app->GetPlotFromIndex(nn);
            if ( plt && !app->PlotInLockedWs(plt->GetHandle()) )
                plots.push_back ( plt );
        }

        sort( plots.begin(), plots.end(), filmsort ); // and sort them

        m_objects.Empty(); //Clear(); // wipe the list, we'll recreate it.

        int ic = GetNumberCols();
        int ir = GetNumberRows();  // affix rows in sheet
        // fprintf(stderr, "FilmstripCtrl %d rows, %d cols, %d(%d) plots  \n", ir, ic, np, plots.size());
        np = plots.size(); // only do non-null plots, locked ws can have NULLs

        DeleteCols(0, ic);
        AppendCols(np);
        ic = GetNumberCols(); 

        for ( int nn = 0; nn<np; nn++ ) // make the index and handle array for ui operations
            if ( plots[nn] )
                m_objects.Add ( plots[nn]->GetHandle() );

        UpdateIcons(true); // update icons if necessary

        // put the plot names into the columns for row 0
        wxFont fn = GetFont(); // make the font smaller!!
        int ps = fn.GetPointSize(); // SHOULD be the system font size 
        fn.SetPointSize( ps - 3 );

        wxSheetCoords coord;
        coord.SetRow(0);
        for ( int nn = 0; nn< np; nn++ ) // get a copy of the plots
        {
            if ( plots[nn] )
            {
                coord.SetCol(nn);
                SetAttrFont ( coord, fn,  wxSHEET_AttrCell );  // teenie font
                SetCellValue ( coord, plots[nn]->GetName() );
                SetAttrReadOnly( coord, true ); 
                GetGridCellAttr ( coord ).SetOverflowMarker (false);  // turn off stupid triangle

                // and condition the group row also
                SetCellValue ( wxSheetCoords(1,nn), plots[nn]->GetGroup() );
                SetAttrAlignment( wxSheetCoords(1,nn), wxSHEET_AttrAlignCenterHoriz | wxSHEET_AttrAlignCenterVert ); // text alignment
                SetAttrFont ( wxSheetCoords(1, nn), fn, wxSHEET_AttrCell );  // teenie font     
                SetAttrReadOnly( wxSheetCoords(1, nn), true ); 
            }
        } 

        // calc the group span transitions for row 1
        int w_group = 0, w_index = 0, w_groupc = 0;
        wxSheetCoords dist;
        coord.SetRow(1);
        dist.SetRow(1);
        if ( np > 0 )
        {
            int nn = 0;
            w_index = 0; // get start of group index
            if ( plots[nn] )
                w_group = plots[nn]->GetGroupHandle(); // get 1st group handle

            while ( nn < np ) // get a copy of the plots
            {
                if ( plots[nn] && plots[nn]->GetGroupHandle() != w_group ) // found transition, encode span 
                {
                    coord.SetCol( w_index ); // set origin coordinate
                    dist.SetCol( nn-w_index ); // set number of columns in span
                    SetCellSpan ( coord, dist ); // and deploy 
                    SetAttrBackgroundColour( wxSheetCoords(1, w_index), GetGroupColour(w_groupc) ); // and color
                    w_group = plots[nn]->GetGroupHandle(); // get new start
                    w_index = nn;
                    w_groupc++;
                }
                nn++;  // and count it off
            }
            // and close loop for the last group
            coord.SetCol( w_index );     // set origin coordinate
            dist.SetCol( nn-w_index );   // set number of columns in span
            SetCellSpan ( coord, dist ); // and deploy 
            SetAttrBackgroundColour( wxSheetCoords(1, w_index), GetGroupColour(w_group) ); // and color
        }
        m_objtrans = app->GetFilmTransaction();
    }
    else // just update the icons
    {
//        UpdateIcons(); // update icons if necessary
    }
    EndBatch();

    return 0;
}

// magic event handler to make the mouse scroll
// sideways instead of up/down 
// has some issues... 
// wont scroll completely to end, like the SB does... not fixed, but does action correctly
// wont scroll completely to 0, like the sb does... fixed
void FilmstripCtrl::OnMouseWheel( wxMouseEvent& event )
{
  wxWindow *win = (wxWindow*)event.GetEventObject();
  if (win == m_gridWin)  //  if ((win == m_colLabelWin) || (win == m_gridWin))
    {
        if ( GetNumberCols() > 0 ) // dont scroll if no content
        {
	  wxPoint origin( GetGridOrigin());
	  wxSize size( GetGridWindow()->GetClientSize());
	  int dx = event.GetWheelRotation() < 0 ? 1 : -1;
	  int rx = origin.x + (dx * size.GetWidth()/3);
	  if ( rx < 0 ) rx = 0; // cap it
	  SetGridOrigin( rx, origin.y, true, true );	  
        }
    }
  event.Skip();
}
 

void FilmstripCtrl::DoSheetDoubleClickEvent(wxSheetEvent& event)  // to close plots 
{
  //  wxLogMessage( wxT("FilmstripCtrl::DoSheetDoubleClickEvent() %d, %d "), 
  //     event.GetCoords().GetRow(),event.GetCoords().GetCol() );
  // printf ( "FilmstripCtrl::DoSheetDoubleClickEvent() at %d,%d\n", event.GetCoords().GetRow(),event.GetCoords().GetCol() );
  IdeApplication *app = (IdeApplication *)wxTheApp;
  IdePlotDocument *pdoc = NULL;
    
  if ( GetewView() )
    {
      pdoc = (IdePlotDocument *) GetewView()->GetDocument();     
    }

  if ( HasMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL) )
    {
      // printf ( "FilmstripCtrl::DoSheetDoubleClickEvent() at %d,%d AddPlotToWorkspace\n", event.GetCoords().GetRow(),event.GetCoords().GetCol() );
      // add plot to workspace 
      if ( event.GetCoords().GetRow() == 0 && pdoc )
	{
	  int handle = GetHandleFromIndex( event.GetCoords().GetCol() );
#if CLONE_PLOT_ACTION
          plot_proxy_object *plot = app->GetPlotFromHandle ( handle );
          //
          // if the plot is already in a workspace, make a copy of it and
          // add the copy to the workspace instead
          if (app->GetWorkspaceHandleFromPlotHandle (handle) != -1)
          {
              plot = (plot) ? app->CopyPlot (plot) : NULL;
              handle = (plot) ? plot->GetHandle() : -1;
          }
#endif
	  int wsh = app->GetHotWorkspaceHandle();
	  if ( app->IsLockedWs(wsh) ) // do not accept a locked ws to host new plots
	    {
#ifdef NOFAULT_ON_LOCKEDWS
	      wsh = app->GetOtherWorkspaceHandle(); // find a good host or create one
#else
	      IdePlotView *viewx = (IdePlotView*) pdoc->GetFirstView();
	      if (viewx)
		{
		  viewx->SetPlotStatus("Can not add plots to a Locked Workspace", 2 );
		  return;
		}
#endif
	    }
	  
	  if (wsh == -1) // there is no hot workspace, make one
	    {
	      workspace_proxy_object *wpo = app->ObtainWorkspace( "Workspace" );
	      app->SetHotWorkspace ( wpo );
	      wsh = wpo->GetHandle();
	    } 
          if (handle != -1)
 	  pdoc->AddPlotToWorkspace ( wsh, handle, -1, false );
	}      
    }
#if 0 // move to be a single click 5-17-11
  else if( HasMouseCursorMode(LTX_CURSOR_HAND))
    {
      // delete a plot
      if ( event.GetCoords().GetRow() == 0 && pdoc )
	{
	  int handle = GetHandleFromIndex( event.GetCoords().GetCol() );
	  pdoc->RemovePlotInFilmstrip ( handle );
	}
    }
#endif
  else
    event.Skip(true);
}


void FilmstripCtrl::SetMouseCursorMode(int mode, wxWindow *win)
{
  wxCHECK_RET(win, wxT("Invalid window"));

  m_mouseCursorMode = mode;

  if (win == m_gridWin)
    {
      if (m_gridWin->m_mouseCursor == mode)
	return;

      m_gridWin->m_mouseCursor = mode;
    }
  else if (win == m_cornerLabelWin)
    {
      if (m_cornerLabelWin->m_mouseCursor == mode)
	return;

      m_cornerLabelWin->m_mouseCursor = mode;
    }
  else if (win == m_rowLabelWin)
    {
      if (m_rowLabelWin->m_mouseCursor == mode)
	return;

      m_rowLabelWin->m_mouseCursor = mode;
    }
  else if (win == m_colLabelWin)
    {
      if (m_colLabelWin->m_mouseCursor == mode)
	return;

      m_colLabelWin->m_mouseCursor = mode;
    }
  else if (win == this)
    {
      if (m_mouseCursor == mode)
	return;

      m_mouseCursor = mode;
    }

  switch ( mode )
    {
    case LTXC_CURSOR_DND :  // drag and drop specialization
      {
	static wxCursor dndCursor(wxCURSOR_LEFT_BUTTON);  //fake it for now
	win->SetCursor( dndCursor );    // later we'll stuff in a plot thumbnail...
      }
      break;
    case LTX_CURSOR_HAND:
      {	
	static wxCursor handCursor(wxCURSOR_HAND);
	win->SetCursor( handCursor );
      }
      break;
    case WXSHEET_CURSOR_RESIZE_ROW :
    case WXSHEET_CURSOR_SPLIT_HORIZONTAL :
      {
	win->SetCursor( GetSheetRefData()->m_rowResizeCursor );
	break;
      }
    case WXSHEET_CURSOR_RESIZE_COL :
    case WXSHEET_CURSOR_SPLIT_VERTICAL :
      {
	win->SetCursor( GetSheetRefData()->m_colResizeCursor );
	break;
      }
    default:
      win->SetCursor( *wxSTANDARD_CURSOR );
    }
}

void FilmstripCtrl::ProcessGridCellMouseEvent( wxMouseEvent& event )
{
  int x = 0, y = 0;
  m_mousePos = event.GetPosition();
  CalcUnscrolledPosition( m_mousePos.x, m_mousePos.y, &x, &y );
  wxSheetCoords coords( XYToGridCell( x, y ));
  wxRect cellRect = CellToRect(coords); //logical rectangle
  bool overDeleteIcon = (x > (cellRect.GetRight() - 10) && x < cellRect.GetRight() &&
                         y > cellRect.GetTop() && y < (cellRect.GetTop() + 10)) ;


  //wxPrintf("Mouse %d %d, %d %d\n", x, y, m_mousePos.x, m_mousePos.y);
  // VZ: if we do this, the mode is reset to WXSHEET_CURSOR_SELECT_CELL
  //     immediately after it becomes WXSHEET_CURSOR_RESIZE_ROW/COL under wxGTK
	
    //////////////////////////////////////////////////////////////////////////////////
    /////////////////      E N T E R I N G   A N D   L E A V I N G  //////////////////
    //////////////////////////////////////////////////////////////////////////////////
    if ( event.Entering() || event.Leaving() )
      {
#ifdef REMOVE_MTIPS
	if(event.Leaving())
	  {
	    UpdateToolTipHandler(event, true );
	  }
#endif
	if ( !HasMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL) )
	  SetMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL, m_gridWin);
        //m_gridWin->SetCursor( *wxSTANDARD_CURSOR );
        return;
      }
      //////////////////////////////////////////////////////////////////////////////////
      ///////////////////////////////// D R A G G I N G ////////////////////////////////
      //////////////////////////////////////////////////////////////////////////////////
      if ( event.Dragging() && event.LeftIsDown() )
	{
	  //wxLogDebug("pos(%d, %d) coords(%d, %d)", pos.x, pos.y, coords.GetRow(), coords.GetCol());

	  // Don't start doing anything until the mouse has been dragged at
	  // least 3 pixels in any direction...
	  if (!m_isDragging)
	    {
	      SetCaptureWindow(m_gridWin);

	      if (m_startDragPos == wxDefaultPosition)
		{
		  m_startDragPos = m_mousePos;
		  return;
		}
	      if ((abs(m_startDragPos.x - m_mousePos.x) < 4) &&
		  (abs(m_startDragPos.y - m_mousePos.y) < 4))
                return;
	    }

	  //bool can_scroll = true;
	  m_isDragging = true;
	  if ( HasMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL) )
	    {
	      // Hide the edit control, so it won't interfer with drag-shrinking.
	      if ( IsCellEditControlShown() )
                DisableCellEditControl(true);

#if NOW_DO_LTXC_DND
	      if ( ContainsGridCell(GetSelectingAnchor()) && ContainsGridCell(coords) &&
		   !HasSelectionMode(wxSHEET_SelectNone) )
		{
		  if (HasSelectionMode(wxSHEET_SelectSingle))
                    HighlightSelectingBlock( GetSelectingAnchor(), GetSelectingAnchor());
		  else
                    HighlightSelectingBlock( GetSelectingAnchor(), coords );
		}
#else
	      SetMouseCursorMode( LTXC_CURSOR_DND, m_gridWin );
 	      // we have to disable the popping up of tooltips 
	      // during a drag operation because it locks up the
	      // x server. since I can not figure out how to
	      // get drag status while its happening, I will use
	      // the m_dragresult variable to gate the tooltips
	      // while the drag is in progress.
 
	      killTipTimer();
	      StopMouseTimer(); // try these to calm the drag
	      SetCaptureWindow(NULL); // try these to calm the drag
	      
	      daadPanel *daad = GetFilmPanel()->GetDaad();
	      if ( daad )
		{
		  flexiDesktop *hdt = daad->GetHotDesktop(); // get the active visual ws ...
		  if (hdt == NULL) 
		    {
		      //wxLogMessage( wxT("FilmstripCtrl can not find hot desktop ")  );
		      daad->GetewView()->SetPlotStatus ( "There are no workspaces" );
		      SetMouseCursorMode( WXSHEET_CURSOR_SELECT_CELL, m_gridWin );
		      return;
 		    }
		  if (hdt)
		    hdt->PrepareForDrop ( 1 ); // tell it to prepare for a drop, pass in the obj handle

 		}
 
	      m_dragresult = wxDragCopy;  // start drag

	      // encode object handle in drag operation
              int handle = GetHandleFromIndex( coords.GetCol());
              if (handle == -1)
                  return;
	      wxString myStr = wxString::Format ( "OBJECT:%d", handle );
	      wxTextDataObject myData ( myStr );
	      wxDropSource dragSource(this);
	      dragSource.SetData(myData);

  	      m_dragresult = dragSource.DoDragDrop(wxDrag_CopyOnly); // we "sit" here during a drag.
	      switch ( m_dragresult )
		{
		case wxDragCopy : 
		  {
		    // wxLogMessage( wxT("DoDragDrop result=wxDragCopy ")  );
		  } 
		  break;
		case wxDragMove :
		  {
		    // wxLogMessage( wxT("DoDragDrop result=wxDragMove ")  ); 
		  }
		  break;
		case wxDragCancel : 
		  break;
		case wxDragError: 
		case wxDragNone : 
 		  {
		    // wxLogMessage( wxT("DoDragDrop result= %d "), m_dragresult ); 
		    if (daad) 
		      {
			daad->GetewView()->SetPlotStatus ( "The drag operation was not successful." );
		      }
		    SetMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL, m_gridWin);  // set cursor back
		  }
		  break;
		}

	      m_dragresult = wxDragNone; // and let tooltips happen again
	      // wxLogMessage( wxT("DoDragDrop set result=wxDragNone ")  );
  
#endif
	    }
	  else if ( HasMouseCursorMode(WXSHEET_CURSOR_RESIZE_ROW) )
	    {
	      int row_top    = GetRowTop(m_dragRowOrCol);
	      int min_height = GetMinimalRowHeight(m_dragRowOrCol);
	      y = wxMax( y, row_top + min_height );
	      //can_scroll = false; // y != m_dragLastPos;

	      if (SendCellSizeEvent(wxEVT_SHEET_ROW_SIZING, wxSheetCoords(m_dragRowOrCol, -1),
				    y-row_top, &event) != EVT_VETOED)
		{
		  DrawRowColResizingMarker( y );
		}
	    }
	  else if ( HasMouseCursorMode(WXSHEET_CURSOR_RESIZE_COL) )
	    {
	      int col_left  = GetColLeft(m_dragRowOrCol);
	      int min_width = GetMinimalColWidth(m_dragRowOrCol);
	      x = wxMax( x, col_left + min_width );
	      //can_scroll = false; // x != m_dragLastPos;
	      if (SendCellSizeEvent(wxEVT_SHEET_COL_SIZING, wxSheetCoords(-1, m_dragRowOrCol),
				    x-col_left, &event) != EVT_VETOED)
		{
		  DrawRowColResizingMarker( x );
		}
	    }

#ifdef REMOVE_MTIPS
	  if (can_scroll &&
	      !wxRECT_CONTAINS(wxRect(wxPoint(0,0), m_gridWin->GetClientSize()), m_mousePos))
	    {
	      if (!m_mouseTimer)
                StartMouseTimer();
	    }
	  else
            StopMouseTimer();
#endif
	  return;
	}

#ifdef REMOVE_MTIPS
      StopMouseTimer();
#endif
      SetCaptureWindow(NULL);
      m_isDragging = false;
      m_startDragPos = wxDefaultPosition;



      //////////////////////////////////////////////////////////////////////////////////
      //////////////////////        L E F T   D O W N         //////////////////////////
      //////////////////////////////////////////////////////////////////////////////////
      if ( event.LeftDown() && ContainsGridCell(coords) )
	{

	      if ( coords.GetRow() == 0 )
		{
              // check to see if we are over the red X
              if (overDeleteIcon)
                { // delete plot with single click
		  IdePlotDocument *pdoc = NULL;
		  if ( GetewView() ) pdoc = (IdePlotDocument *) GetewView()->GetDocument();     
		  if (pdoc )
		    {
		      int handle = GetHandleFromIndex( coords.GetCol() );
		     
		      daadPanel *daad = GetFilmPanel()->GetDaad();  // clear the WSes
		      if ( daad )
			{
			  flexiDesktop *wsx = NULL;
			  int nn = 0, wmax = daad->NumDesktops();
			  for ( nn=0; nn<wmax; nn++ )
			    { 
			      wsx = daad->GetDesktop( nn ); 
			      if(wsx )
				wsx->RemovingHandle(handle);
			    }
			}
		      pdoc->RemovePlotInFilmstrip ( handle );
		      SetMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL, m_gridWin);
		    }
		  return;
		}
	    }




	  if ( SendEvent(wxEVT_SHEET_CELL_LEFT_DOWN, coords, &event) == EVT_SKIPPED)
	    {
	      if ( !event.ControlDown() && HasSelection() )
		{
		  wxSheetBlock block(0, 0, GetNumberRows(), GetNumberCols());

		  if (!HasSelectionMode(wxSHEET_SelectNone) &&
		      SendRangeSelectEvent(wxEVT_SHEET_RANGE_SELECTING,
					   block, false, false, &event) != EVT_VETOED)
		    {
		      ClearSelection(true);
		    }
		}

	      if ( event.ShiftDown() )
		{
		  wxSheetBlock block(GetGridCursorCell(), coords);
		  block = FixSelectionBlock(block);

		  if (!HasSelectionMode(wxSHEET_SelectNone|wxSHEET_SelectSingle) &&
		      SendRangeSelectEvent(wxEVT_SHEET_RANGE_SELECTING,
					   block, true, true, &event) != EVT_VETOED)
		    {
		      SelectBlock(block, event.ControlDown(), true);
		    }
		}
	      else if ( m_dragRowOrCol < 0 ) //(XToEdgeOfGridCol(x) < 0) && (YToEdgeOfGridRow(y) < 0) )
		{
		  if (IsCellEditControlCreated())
                    DisableCellEditControl(true);

		  MakeCellVisible( coords );

		  if ( !ContainsGridCell(GetSelectingAnchor()) )
                    SetSelectingAnchor(coords);

		  wxSheetBlock block(coords, 1, 1);
		  block = FixSelectionBlock(block);

		  if ( event.ControlDown() )
		    {
		      // toggle cell selection
		      int sel = IsCellSelected(coords);
		      if (!HasSelectionMode(wxSHEET_SelectNone) &&
			  SendRangeSelectEvent(wxEVT_SHEET_RANGE_SELECTING,
					       block, !sel, !sel, &event) != EVT_VETOED)
			{
			  if (HasSelectionMode(wxSHEET_SelectRows) ||
			      HasSelectionMode(wxSHEET_SelectCols))
			    {
			      if (sel)
                                DeselectBlock(block, true);
			      else
                                SelectBlock(block, true, true);
			    }
			  else if (HasSelectionMode(wxSHEET_SelectSingle))
                            SelectCell(coords, false, true);
			  else
                            ToggleCellSelection(coords, !sel, true);

			  SetSelectingBlock(wxNullSheetBlock);
			}
		    }
		  else
		    {
		      if (GetGridCursorCell() == coords)
                        m_waitForSlowClick = true;

		      SetGridCursorCell( coords );
		      // FIXME weird? Always highlight a whole row/col when not in select cells?
		      // wxGrid does this, I'm not sure it makes sense?
		      if ( !HasSelectionMode(wxSHEET_SelectNone|wxSHEET_SelectCells|wxSHEET_SelectSingle) &&
			   SendRangeSelectEvent(wxEVT_SHEET_RANGE_SELECTING,
						block, true, false, &event) != EVT_VETOED)
                        HighlightSelectingBlock( block );
		    }
		}
	    }
	}

      //////////////////////////////////////////////////////////////////////////////////
      /////////////////////    L E F T    D O U B L E   C L I C K      /////////////////
      //////////////////////////////////////////////////////////////////////////////////
      else if ( event.LeftDClick() && ContainsGridCell(coords) )
	{
	  int row = YToEdgeOfGridRow(y);
	  int col = XToEdgeOfGridCol(x);
	  if ( row < 0 && col < 0  &&
	       (SendEvent(wxEVT_SHEET_CELL_LEFT_DCLICK, coords, &event) == EVT_SKIPPED))
	    {
	      if ((coords == GetGridCursorCell()) && CanEnableCellControl(GetGridCursorCell()))
		{
		  ClearSelection(true);
		  EnableCellEditControl(GetGridCursorCell());
		  if ( IsCellEditControlCreated() )
		    GetSheetRefData()->m_cellEditor.StartingClick(event);

		  m_waitForSlowClick = false;
		}
	    }
	  else if(row >= 0 && col < 0)
	    {
	      // adjust row height depending on label text
	      if (CanDragRowSize())
		AutoSizeRowLabelHeight( row );

	      SetMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL, m_gridWin);
	      m_dragLastPos  = -1;
	    }
	  else if(col >= 0 && row < 0)
	    {
	      // adjust col width depending on label text
	      if (CanDragColSize())
		{	
		  AutoSizeCol( col, false );
		  SendCellSizeEvent( wxEVT_SHEET_COL_SIZED, wxSheetCoords(-1, m_dragRowOrCol),
				     GetColWidth(m_dragRowOrCol), &event );
		}

	      SetMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL, m_gridWin);
	      m_dragLastPos  = -1;
	    }
	}
      //////////////////////////////////////////////////////////////////////////////////
      //////////////////////////       L E F T    U P       ////////////////////////////
      //////////////////////////////////////////////////////////////////////////////////
      else if ( event.LeftUp() )
	{
#ifdef REMOVE_MTIPS
	  StopMouseTimer();
#endif
	  SetCaptureWindow(NULL);

	  if ( HasMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL) )
	    {
	      if ((coords == GetGridCursorCell()) && m_waitForSlowClick &&
		  CanEnableCellControl(GetGridCursorCell()))
		{
		  ClearSelection(true);
		  EnableCellEditControl(GetGridCursorCell());
		  if ( IsCellEditControlCreated() )
                    GetSheetRefData()->m_cellEditor.StartingClick(event);

		  m_waitForSlowClick = false;
		}
	      else if ( !GetSelectingBlock().IsEmpty() )
		{
		  if (!HasSelectionMode(wxSHEET_SelectNone) &&
		      SendRangeSelectEvent(wxEVT_SHEET_RANGE_SELECTING,
					   GetSelectingBlock(), true, true, &event) != EVT_VETOED)
		    {
		      SelectBlock(GetSelectingBlock(), true, true);
		      SetSelectingBlock(wxNullSheetBlock);
		    }
		}
	    }
	  else if ( HasMouseCursorMode(WXSHEET_CURSOR_RESIZE_ROW) )
	    {
	      // Note: send event *after* doing default processing in this case
	      if (DoEndDragResizeRowCol())
                SendCellSizeEvent( wxEVT_SHEET_ROW_SIZED, wxSheetCoords(m_dragRowOrCol, -1),
                                   GetRowHeight(m_dragRowOrCol), &event );

	      SetMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL, m_gridWin);
	    }
	  else if ( HasMouseCursorMode(WXSHEET_CURSOR_RESIZE_COL) )
	    {
	      // Note: send event *after* doing default processing in this case
	      if (DoEndDragResizeRowCol())
                SendCellSizeEvent( wxEVT_SHEET_COL_SIZED, wxSheetCoords(-1, m_dragRowOrCol),
                                   GetColWidth(m_dragRowOrCol), &event );

	      SetMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL, m_gridWin);
	    }

	  // Show edit control, if it has been hidden for drag-shrinking.
	  if (IsCellEditControlCreated() && !IsCellEditControlShown())
            ShowCellEditControl();

	  if (!m_keySelecting)
            SetSelectingAnchor(wxNullSheetCoords);

	  m_dragLastPos = -1;

	  // send after default processing, they can use own evt handler
	  SendEvent(wxEVT_SHEET_CELL_LEFT_UP, coords, &event);
	}
      //////////////////////////////////////////////////////////////////////////////////
      //////////////////////////     R I G H T    D O W N   ////////////////////////////
      //////////////////////////////////////////////////////////////////////////////////
      else if ( event.RightDown() && ContainsGridCell(coords) )
	{
	  if (IsCellEditControlCreated())
            DisableCellEditControl(true);

	  if (SendEvent(wxEVT_SHEET_CELL_RIGHT_DOWN, coords, &event) == EVT_SKIPPED)
	    {
	      // no default action at the moment

	      // coords is where the CONTEXT menu was popped up, not where the cursor cell is.
          
	      wxSheetSelection * sel = GetSelection();
	      if(!IsCellSelected(coords))
		{
		  SelectCell( coords, true );
		}


	    }
	}
      //////////////////////////////////////////////////////////////////////////////////
      ////////////////////    R I G H T   D O U B L E   C L I C K      /////////////////
      //////////////////////////////////////////////////////////////////////////////////
      else if ( event.RightDClick() && ContainsGridCell(coords) )
	{
	  if (IsCellEditControlCreated())
            DisableCellEditControl(true);

	  if (SendEvent(wxEVT_SHEET_CELL_RIGHT_DCLICK, coords, &event) == EVT_SKIPPED)
	    {
	      // no default action at the moment
	    }
	}
      //////////////////////////////////////////////////////////////////////////////////
      //////////////////////////      R I G H T    U P      ////////////////////////////
      //////////////////////////////////////////////////////////////////////////////////
      else if ( event.RightUp() && ContainsGridCell(coords) )
	{
	  if (IsCellEditControlCreated())
            DisableCellEditControl(true);

	  if (SendEvent(wxEVT_SHEET_CELL_RIGHT_UP, coords, &event) == EVT_SKIPPED)
	    {
	      // no default action at the moment
	    }
	}
      //////////////////////////////////////////////////////////////////////////////////
      ////////////////////////////       M O V I N G      //////////////////////////////
      //////////////////////////////////////////////////////////////////////////////////
      else if ( event.Moving() && !event.IsButton() )
	{
	  if ( (coords.GetRow() < 0) || (coords.GetCol() < 0) )
	    {
	      // out of grid cell area
	      SetMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL, m_gridWin);
	      return;
	    }

	  m_dragRowOrCol = -1;
	  // if this is not by an edge, then dragRow and dragCol will be -1
	  int dragRow = YToEdgeOfGridRow( y );
	  int dragCol = XToEdgeOfGridCol( x );
	  if( dragRow < 0 && dragCol < 0 )
	    {
	      /// I'm trying to get to what is the hotspot and set the cursor to the hand
	      // we're not near abt edge, so we must be in a cell
	      if(coords.GetRow() >= 0 && coords.GetCol() >= 0)
		{
		  wxSheetTable* table = GetTable();
		  if(table)
		    {
		      wxSheetCellAttr attr = table->GetAttr(coords,wxSHEET_AttrAny);
		      if(attr != wxNullSheetCellAttr)
			{
			    if (overDeleteIcon)
			    {
			      SetMouseCursorMode(LTX_CURSOR_HAND, m_gridWin);
			    }
			  else 
			    {
			      SetMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL, m_gridWin);
			    }
			}
		      else 
			{
			  SetMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL, m_gridWin);
			}
		    }
		}
#ifdef REMOVE_MTIPS
	      UpdateToolTipHandler(event, GetMouseCursorMode() != WXSHEET_CURSOR_SELECT_CELL);
#endif
	    }
	  else
	    {
	      // check if this is inside a spanned cell, if so don't drag
	      if ( (dragRow >= 0) || (dragCol >= 0) )
		{
		  const wxSheetBlock cellBlock(GetCellBlock(coords));
		  if (!cellBlock.IsOneCell() &&
		      ((dragRow != cellBlock.GetBottom()) || (dragCol != cellBlock.GetRight())))
		    dragRow = dragCol = -1;
		}

	      // Dragging on the corner of a cell to resize in both
	      // directions is not implemented yet...
	      if ( (dragRow >= 0) && (dragCol >= 0) )
		{
		  SetMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL, m_gridWin);
		}
	      else if ( dragRow >= 0 )
		{
		  m_dragRowOrCol = dragRow;

		  if ( HasMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL) )
		    {
		      if ( CanDragRowSize() && CanDragGridSize() &&
			   (SendCellSizeEvent(wxEVT_SHEET_ROW_SIZE, wxSheetCoords(m_dragRowOrCol, -1),
					      GetRowHeight(m_dragRowOrCol), &event) != EVT_VETOED) )
			{
			  SetMouseCursorMode(WXSHEET_CURSOR_RESIZE_ROW, m_gridWin);

			  SetCaptureWindow(m_gridWin);
			}
		      else
			m_dragRowOrCol = -1;
		    }

		  //if ( dragCol >= 0 )
		  //   m_dragRowOrCol = dragCol;
		}
	      else if ( dragCol >= 0 )
		{
		  m_dragRowOrCol = dragCol;

		  if ( HasMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL) )
		    {
		      if ( CanDragColSize() && CanDragGridSize() &&
			   (SendCellSizeEvent(wxEVT_SHEET_COL_SIZE, wxSheetCoords(-1, m_dragRowOrCol),
					      GetColWidth(m_dragRowOrCol), &event) != EVT_VETOED) )
			{
			  SetMouseCursorMode(WXSHEET_CURSOR_RESIZE_COL, m_gridWin);
			  SetCaptureWindow(m_gridWin);
			}
		      else
			m_dragRowOrCol = -1;
		    }
		}

	      // Neither on a row or col edge
	      if ( (m_dragRowOrCol < 0) && !HasMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL) )
		{
		  SetMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL, m_gridWin);
		}
	    }
	}
}
 
void FilmstripCtrl::killTipTimer()
{

//   fprintf ( stderr,"FilmstripCtrl::killTipTimer() %x %x %s\n", 
// 	    m_tipper,
// 	    m_tip_timer, 
// 	    m_tip_timer?( m_tip_timer->IsRunning()?"running":"stopped" ): "no");

  if(m_tipper)
    {
      m_tipper->SetTipWindowPtr(NULL);
      m_tipper->Close();
    }
  m_tipper = NULL;
  
  if(m_tip_timer)
    {
      //     if(m_tip_timer->IsRunning())  // we dont care if its running...
      m_tip_timer->Stop();
      delete m_tip_timer;
      m_tip_timer = NULL;
    }
}

#ifdef REMOVE_MTIPS 
void FilmstripCtrl::startTipTimer(const wxString& tip, wxRect& cellRect)
{
//   fprintf ( stderr,"FilmstripCtrl::startTipTimer (%s) %x %s\n", 
// 	    tip.c_str(),
// 	    m_tip_timer, 
// 	    m_tip_timer?( m_tip_timer->IsRunning()?"running":"stopped" ): "NULL");


  m_current_tip = tip;
  
  m_current_rect = cellRect;
  
  m_current_rect.Offset(6,6);  // VG Special, move the tip down a little
 
  if(!m_tip_timer)
    m_tip_timer = new wxTimer(this, wxID_ANY);
  
  if(!m_tip_timer->IsRunning())
    m_tip_timer->Start(m_tip_delay, true); // one shot
}
#endif

void FilmstripCtrl::OnTipTimer( wxTimerEvent &WXUNUSED(event) )
{
#ifdef REMOVE_MTIPS 
  if(m_tipper)
    {
      m_tipper->SetTipWindowPtr(NULL);
      m_tipper->Close();
    }
  m_tipper = NULL;
  //   if(IsCellEditControlCreated() || IsCellEditControlShown())
  //     {
  //       return;
  //     }
  m_tipper = new wxTipWindow(this, m_current_tip, 100, &m_tipper, &m_current_rect);
#endif
}

#ifdef REMOVE_MTIPS 
void FilmstripCtrl::UpdateToolTipHandler(wxMouseEvent& event, bool killTimer)
{
  int x=0, y=0;
  wxPoint mousePos = event.GetPosition();
  CalcUnscrolledPosition( mousePos.x, mousePos.y, &x, &y );
  wxSheetCoords coords(XYToGridCell( x, y ));
  
  // wxLogMessage( "UpdateToolTipHandler(%d) timer=%X m_dragresult = %d", killTimer, m_tip_timer, m_dragresult );
  //   fprintf ( stderr, "UpdateToolTipHandler(%d) m_dragresult=%d (wxDragNone=%d)\n", 
  // 	    killTimer, m_dragresult, wxDragNone);
  
  if(killTimer)
    {
      killTipTimer();
    }
  else if( m_show_tool_tips )
    {
      if ( m_dragresult != wxDragNone )  // Note to Mylene=========================================
	{                                // Dont bring up any tooltips while dragging and dropping! 
	  //   fprintf ( stderr, "UpdateToolTipHandler(%d) m_dragresult=%d killing timer\n", killTimer, m_dragresult );
	  killTipTimer();                // it locks up the X server!
	  return;                        // =======================================================
	}



      static int last_Row = -1, last_Col = -1;
      wxSize cellSize = GetCellSize(coords);
      
      int eventX = event.GetX();
      int eventY = event.GetY();  
      ClientToScreen(&eventX, &eventY);
      
      wxRect cellRect(eventX, eventY, cellSize.GetHeight(), cellSize.GetWidth());
      
      int cache_row = coords.GetRow(), cache_col = coords.GetCol();
      wxString tip = wxString::Format( "ToolTip for Row %d, Col %d\nis not programmed.", cache_row, cache_col );
       if (cache_row == 0)
	 {
	   IdeApplication *app = (IdeApplication *)wxTheApp;   // get (fake) info from app
	   if ( app )
	     {
	       plot_proxy_object *plot = app->GetPlotFromIndex( cache_col ); 
	       if (plot)
		 {
		   tip = plot->GetName();
		   int nn=0, nv = plot->NumVars();
		   if ( nv > 0 )
		     tip.Append ( "\n");
 		   for ( nn=0; nn<nv; nn++ )
		     {
		        tip.Append ( "Variable : ");
			tip.Append ( plot->GetVariableName(nn) );
			if (nn < nv-1) tip.Append ( "\n");
		     }
		 }
	     }
	 }

        
      // now they move again so pop it up again.
      if(last_Row != coords.GetRow() || last_Col != coords.GetCol() ||
	 (( m_tip_timer == NULL || !m_tip_timer->IsRunning()) && m_tipper == NULL))
	{
	  killTipTimer();
	  if(!tip.IsEmpty())
	    {
	      //   fprintf ( stderr, "UpdateToolTipHandler(%d) m_dragresult=%d starting timer\n",killTimer, m_dragresult );
	      startTipTimer(tip, cellRect);
	    }
	}
      last_Row = coords.GetRow();
      last_Col = coords.GetCol();
      // if the tip timer went NULL, then restart it. This happens when 
      // we've dismissed the timer for some reason
    }
}
#endif

void FilmstripCtrl::DebugDump ( const wxString &mess )
{
  wxLogMessage( wxT("FilmstripCtrl::DebugDump() 0x%tX %s "), (uintptr_t)this, mess.c_str() );
}
 
void FilmstripCtrl::OnCommand (wxCommandEvent &event )  
{
  int nsel = 0;
  //IdePlotDocument *pdoc = NULL;
  IdeApplication *app = (IdeApplication *)wxTheApp;
  /*if ( GetewView() )
    {
      pdoc = (IdePlotDocument *) GetewView()->GetDocument();     
    }*/
  
  event.Skip();
}

void FilmstripCtrl::OnIdle ( wxIdleEvent &event ) 
{
    //
    // service the render queue on all in-progress plots
    if (PlotRenderer::ProcessRenderQueue())
         event.RequestMore(); 

    for (std::map<int,proxyObjectIcon*>::iterator m_picsIter = m_pics.begin(); m_picsIter != m_pics.end(); m_picsIter++)
      {
        proxyObjectIcon *icon = m_picsIter->second;
        if (icon && icon->ProcessRenderQueue())
        {
            event.RequestMore();
            break;
        }
      }
}

void FilmstripCtrl::ScrollToStart() 
{
  SetGridOrigin( 0, 0, true, true );	  
}

void FilmstripCtrl::ScrollToEnd()
{
  wxPoint origin( GetGridOrigin());
  wxSize size( GetGridWindow()->GetClientSize());
  int rx = origin.x + size.x;
  SetGridOrigin( rx, 0, true, true );	  
}

void FilmstripCtrl::TagIconsInWorkspace ( int workspace_handle ) 
{
  // walk the list of plots, and fix states as necessary
  IdeApplication *app = (IdeApplication *)wxTheApp;
  wxSheetTable* table = GetTable();
  wxSheetCoords coords(0,0);
  int nn = 0, numc = GetNumberCols();
  int handle = -1;

  workspace_proxy_object *wpo = app->GetWorkspaceFromHandle( workspace_handle ); 
  if ( table )
    {
      for ( nn=0; nn<numc; nn++ )
	{
	  coords.SetCol( nn ); 
	  handle = GetHandleFromIndex (nn);
	  wxSheetCellAttr attr = table->GetAttr(coords,wxSHEET_AttrAny);
	  if(attr != wxNullSheetCellAttr && attr.HasRenderer())
	    {
	      wxSheetCellRenderer ren = attr.GetRenderer( this, coords );
	      //wxRect cellRect = CellToRect(coords); //logical rectangle
	      iconRendererRefData *myref = dynamic_cast<iconRendererRefData*>( ren.GetRefData() );
 	      
	      // wxLogMessage( wxT("TagIconsInWorkspace(%d %X) handle %d, renderer name = %s, myref=%X"),
	      //    workspace_handle, wpo, handle, ren.GetClassInfo()->GetClassName(), myref );
	      
	      if ( myref )
		{
		  if ( wpo == NULL )
		    {
		      myref->SetIsInWorkspace(false);
		    }
		  else // merge states
		    {
		      if ( wpo->GetProxyByHandle( handle ) )
			myref->SetIsInWorkspace(true);
		      else
			myref->SetIsInWorkspace(false);
		    }
		}
	    }
	}
      Refresh();
    }
}

// hnalband: SPR140377
// =========================================================
//
// ToolTipGrid -- a grid with wxEVT_MOTION, wxEVT_LEAVE_WINDOW mouse events 
// and enabled tooltips for some cells.
//
// =========================================================
ToolTipGrid::ToolTipGrid(wxWindow *parent, const wxWindowID id, const wxPoint& pos, const wxSize& size, signed int style) :
    wxGrid(parent, id, pos, size, style),
    tipWnd(NULL), 
    tipTimer(NULL), 
    currentTip(wxEmptyString),
    currentRect(),
    showToolTips(true),
    tipDelay(500)
{
	GetGridWindow()->Connect(GetGridWindow()->GetId(), wxEVT_MOTION,
        (wxObjectEventFunction) (wxEventFunction) (wxMouseEventFunction)
        &ToolTipGrid::GridEventConnector); 

	GetGridWindow()->Connect(GetGridWindow()->GetId(), wxEVT_LEAVE_WINDOW,
        (wxObjectEventFunction) (wxEventFunction) (wxMouseEventFunction)
        &ToolTipGrid::GridEventConnector);
}

ToolTipGrid::~ToolTipGrid()
{
    KillTipTimer();
}

void ToolTipGrid::GridEventConnector(wxMouseEvent&   event)
{
	if (event.Moving())
	{
		wxCommandEvent event2( wxEVT_MY_MOUSEMOVE,   GetId());
		ProcessEvent(event2);
	}
	else if (event.Leaving())
	{
		wxCommandEvent event2( wxEVT_MY_LEAVEWINDOW, GetId());
	 	ProcessEvent(event2);
	}
}

void ToolTipGrid::OnMouseMove(wxCommandEvent& event)
{
    int x, y;  
    wxPoint mousePos = ScreenToClient(wxGetMousePosition());
    CalcUnscrolledPosition(mousePos.x, mousePos.y, &x, &y);

    wxGridCellCoords coords;
    XYToCell(x, y, coords);

    if( showToolTips )
    {
        static int lastRow = -1, lastCol = -1;
        wxRect cellRect = CellToRect(coords);
        int cacheRow = YToRow(y - GetGridColLabelWindow()->GetSize().GetHeight());
        int cacheCol = XToCol(x - GetGridRowLabelWindow()->GetSize().GetWidth());
        
        wxString plotName = "", traceName = "";
        int selectedSite;
        wxString tip;//

        if ((cacheCol == 1 || cacheCol == 2) && cacheRow >= 0)
        {
            if (!GetCellValue(cacheRow, cacheCol).IsEmpty())
            {
                ((CursorStatusPanel*)GetParent())->GetTooltipInfo(cacheCol, selectedSite, plotName, traceName);

                tip.Append("Plot: ");
                tip.Append(plotName);
                tip.Append("\nTrace: ");
                tip.Append(traceName);
                if (((CursorStatusPanel*)GetParent())->IsSnapToPointMode() && selectedSite != -1) 
                {
                    tip.Append(wxString::Format("\nSite: %d", selectedSite)); 
                }
                // now they move again so pop it up again.
                if(lastRow != cacheRow || lastCol != cacheCol ||
                   (( tipTimer == NULL || !tipTimer->IsRunning()) && tipWnd == NULL))
                {
                    KillTipTimer();
                    if(!tip.IsEmpty())
                    {
                        StartTipTimer(tip, cellRect);
                    }   
                }
            }
        }
        else
            if (cacheCol == 3 && cacheRow >=0)
            {
                if (!GetCellValue(cacheRow, cacheCol).IsEmpty())
                {
                    PLFLT cellValue = atof(GetCellValue(cacheRow, cacheCol));
                    if (cellValue != 0)
                        tip.Append(wxString::Format("1/Delta: %e", 1 /cellValue));
                    // now they move again so pop it up again.
                    if(lastRow != cacheRow || lastCol != cacheCol ||
                       (( tipTimer == NULL || !tipTimer->IsRunning()) && tipWnd == NULL))
                    {
                        KillTipTimer();
                        if(!tip.IsEmpty())
                        {
                            StartTipTimer(tip, cellRect);
                        }   
                    }
                }
            }

        lastRow = cacheRow;
        lastCol = cacheCol;
        // if the tip timer went NULL, then restart it. This happens when 
        // we've dismissed the timer for some reason 
         
    }
}

void ToolTipGrid::OnMouseLeave(wxCommandEvent& WXUNUSED(event))
{
    KillTipTimer();
}

void ToolTipGrid::KillTipTimer()
{
    if(tipWnd)
    {
        tipWnd->SetTipWindowPtr(NULL);
        tipWnd->Close();
    }
    tipWnd = NULL;

    if(tipTimer)
    {
        tipTimer->Stop();
        delete tipTimer;
        tipTimer = NULL;
    }
}

void ToolTipGrid::StartTipTimer(const wxString& tip, wxRect& cellRect)
{
    currentTip = tip;
    currentRect = cellRect;
    currentRect.Offset(6,6);

    if(!tipTimer)
        tipTimer = new wxTimer(this, wxID_ANY);

    if(!tipTimer->IsRunning())
        tipTimer->Start(tipDelay, true); // one shot
}

void ToolTipGrid::OnTipTimer( wxTimerEvent &WXUNUSED(event) )
{
    if(tipWnd)
    {
        tipWnd->SetTipWindowPtr(NULL);
        tipWnd->Close();
    }

    tipWnd = NULL;
    tipWnd = new wxTipWindow(this, currentTip, 100, &tipWnd, &currentRect);
}

void ToolTipGrid::OnSize(wxSizeEvent &event)
{
   int totalWidth = GetSize().GetWidth() - GetRowLabelSize();
   SetDefaultColSize(totalWidth / GetNumberCols(), true);
}

// hnalband: SPR140377
// =========================================================
//
// CursorStatusPanel -- a panel that shows info about added 
// cursors. 
//
// =========================================================
CursorStatusPanel::CursorStatusPanel(wxWindow* parent) :
    wxPanel( parent, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxTAB_TRAVERSAL, "CursorStatusPanel"),
  precision(DEFAULT_PRECISION), activePlotWndId(0), plotName(""), traceName(""), cursorOneSite(-1), cursorTwoSite(-1),
  needChildFocus(false) // the AUI manager needs to be told that a child got focus
{
    wxBoxSizer* hBox = new(std::nothrow) wxBoxSizer(wxHORIZONTAL);
    wxBoxSizer* vBox = new(std::nothrow) wxBoxSizer(wxVERTICAL);
    statusGrid = new(std::nothrow) ToolTipGrid(this, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxWANTS_CHARS);
    statusBar = new(std::nothrow) wxStatusBar(this, wxID_ANY, wxFULL_REPAINT_ON_RESIZE);

    preDlg = new PrecisionDialog(this, precision);

    if (vBox && hBox && statusGrid && statusBar) 
    {
        snapToPoint = new(std::nothrow) wxRadioButton(this, IDE_CUR_STATUS_SNAP_RBT, "Snap to data");
        placeAnywhere = new(std::nothrow) wxRadioButton(this, IDE_CUR_STATUS_PLACE_RBT, "Place anywhere");

        if (snapToPoint && placeAnywhere)
        {
            placeAnywhere->SetValue(true);

            hBox->Add(snapToPoint, 0, wxLEFT, 10);
            hBox->Add(placeAnywhere, 0, wxRIGHT, 10);
        }

        activePlotName = new(std::nothrow) wxStaticText(this, wxID_ANY, "", wxDefaultPosition, wxDefaultSize, wxALIGN_CENTRE);

        if (activePlotName)
        {
            hBox->Add(activePlotName, 1, +wxEXPAND | wxALIGN_CENTER_VERTICAL);
        }

        statusGrid->CreateGrid(2, 4);
        statusGrid->SetColLabelValue(0, "Mouse");
        statusGrid->SetColLabelValue(1, "Cursor 1");
        statusGrid->SetColLabelValue(2, "Cursor 2");
        statusGrid->SetColLabelValue(3, "Delta");
        statusGrid->SetRowLabelValue(0, "X");
        statusGrid->SetRowLabelValue(1, "Y");      
        
        statusGrid->SetReadOnly(0, 0);
        statusGrid->SetReadOnly(1, 0);
        statusGrid->SetReadOnly(0, 1);
        statusGrid->SetReadOnly(1, 1);
        statusGrid->SetReadOnly(0, 2);
        statusGrid->SetReadOnly(1, 2);
        statusGrid->SetReadOnly(0, 3);
        statusGrid->SetReadOnly(1, 3);

        statusGrid->DisableDragRowSize();
        statusGrid->SetDefaultCellAlignment(wxALIGN_RIGHT, wxALIGN_TOP);

        Connect(statusGrid->GetId(), wxEVT_GRID_CELL_RIGHT_CLICK, wxGridEventHandler(CursorStatusPanel::OnCellRightDown));

        statusBar->SetStatusText("Cursors -- hold down <CTRL> and press M1 to place.");
        
        vBox->Add(hBox, 0, +wxEXPAND | wxALIGN_CENTER_VERTICAL);
        vBox->Add(statusGrid, 0, wxEXPAND);
        vBox->Add(statusBar, 0, wxEXPAND);

        vBox->Fit( this ); 
        SetSizerAndFit( vBox );  
    }
}

CursorStatusPanel::~CursorStatusPanel()
{
    snapToPoint = NULL;
    placeAnywhere = NULL;
    statusGrid = NULL;
    statusBar = NULL;
    preDlg = NULL;
    activePlotName = NULL;
}

void CursorStatusPanel::SetGridCellState(int row, int col, bool isReadOnly)
{
    statusGrid->SetReadOnly(row, col, isReadOnly); 
}

void CursorStatusPanel::SetGridCellValue(int row, int col, const wxString& str)
{
    statusGrid->SetCellValue(row, col, str);
}

void CursorStatusPanel::SetRadioButtonsState(bool newMode)
{
    if (newMode)
    {
        placeAnywhere->SetValue(true);
    }
    else
    {
        snapToPoint->SetValue(true);
    }
}

void CursorStatusPanel::SetStatusBarText(wxString text)
{
    statusBar->SetStatusText(text);
}

void CursorStatusPanel::SetActiveWindowId(int wndId)
{
    activePlotWndId = wndId;
}

void CursorStatusPanel::SetActivePlotName(wxString plotName)
{
    activePlotName->SetLabel(plotName);
}

void CursorStatusPanel::SetTooltipInfo(int cursorNumber, int selectedSite, wxString plot, wxString trace)
{
    plotName = plot;
    traceName = trace;

    if (cursorNumber == 1)
        cursorOneSite = selectedSite;
    else
        cursorTwoSite = selectedSite;    
}

void CursorStatusPanel::GetTooltipInfo(int cursorNumber, int& selectedSite, wxString& plot, wxString& trace)
{
    plot = plotName;
    trace = traceName;
    if (cursorNumber == 1)
        selectedSite = cursorOneSite;
    else
        selectedSite = cursorTwoSite;
}

void CursorStatusPanel::OnCellRightDown(wxGridEvent& ev)
{
    wxPoint point = ev.GetPosition();
    ShowContextMenu(point);
}

void CursorStatusPanel::ShowContextMenu(const wxPoint& pos)
{
  wxMenu menu;
  menu.Append( IDE_CUR_STATUS_SETPRE, ("Set Precision..."));
  PopupMenu(&menu, pos.x, pos.y);
}

void CursorStatusPanel::OnCommand (wxCommandEvent &ev ) // commands
{
    if (activePlotWndId != 0)
    {
        wxWindow* activeWnd = FindWindowById(activePlotWndId);
        if(activeWnd != NULL && activeWnd->GetName().Cmp("PLPlotwindow") == 0 && activeWnd->IsShown())
        {
            PLPlotwindow* plotWnd = (PLPlotwindow*)activeWnd;

            if ( ev.GetId() == IDE_CUR_STATUS_SETPRE )
            {
              SharedMemory::reverse_lock reverseShmLock;
              if(preDlg->ShowModal() == wxID_OK)
              {
                  int newPrecision = preDlg->GetPrecSpinValue();
                  if(precision != newPrecision) // if precision value is changed
                  {
                      precision = newPrecision;
                      plotWnd->SetPrecision(precision);
                      plotWnd->RefreshCursorStatuses();
                  }
              }
            }
        }
    }
}

void CursorStatusPanel::OnRadioButton(wxCommandEvent& ev)
{    
    if (activePlotWndId != 0)
    {
        wxWindow* activeWnd = FindWindowById(activePlotWndId);
        if(activeWnd != NULL && activeWnd->GetName().Cmp("PLPlotwindow") == 0 && activeWnd->IsShown())
        {
            PLPlotwindow* plotWnd = (PLPlotwindow*)activeWnd;
            switch (ev.GetId())
            {
                case IDE_CUR_STATUS_SNAP_RBT:
                    plotWnd->SnapToPoint();
                    break;
                case IDE_CUR_STATUS_PLACE_RBT:
                    plotWnd->PlaceAnywhere();
                    break;
            }
        }
    }
}

void CursorStatusPanel::OnGridCellChange(wxGridEvent& ev)
{
    if (activePlotWndId != 0)
    {
        wxWindow* activeWnd = FindWindowById(activePlotWndId);
        if(activeWnd != NULL && activeWnd->GetName().Cmp("PLPlotwindow") == 0 && activeWnd->IsShown())
        {
            PLPlotwindow* plotWnd = (PLPlotwindow*)activeWnd;

            int index, cursorNumber;
            if (ev.GetRow() == 0)
            {
                if (ev.GetCol() == 1)
                    index = 1;
                else
                    index = 3;
            }
            else
            {
                if (ev.GetCol() == 1)
                    index = 2;            
                else
                    index = 4;
            }
            cursorNumber = index < 3 ? 1 : 2; // index 1 and 2 are for cursorOne, 3 and 4 for cursorTwo.

            wxString cellInitialText = plotWnd->GetCursorValue(index);
            wxString cellNewText = statusGrid->GetCellValue(ev.GetRow(), ev.GetCol());
            wxString unit = plotWnd->GetCursorUnit(index);
            wxString valueStr;
            PLFLT value;

            size_t s = cellNewText.find_first_not_of(" \n\r\t");
            size_t e = cellNewText.find_last_not_of(" \n\r\t");
            if ((string::npos == s) || (string::npos == e))
            {
                plotWnd->DeleteCursor(cursorNumber);
                if(cursorNumber == 1)
                {
                    statusGrid->SetReadOnly(0, 1);
                    statusGrid->SetReadOnly(1, 1);
                }
                else
                {
                    statusGrid->SetReadOnly(0, 2);
                    statusGrid->SetReadOnly(1, 2);
                }
                return;
            }
            else
                valueStr = cellNewText.substr(s, e -s + 1);

            size_t unitPos;
            if(!unit.IsEmpty())
            {
                unitPos = valueStr.find(unit);
                if (unitPos != string::npos)
                    valueStr = valueStr.substr(0, unitPos - 1);
            }
            char* pEnd;
            value = strtod(valueStr, &pEnd);
            if (value != 0.0)
            {
                if(*pEnd == '\0') 
                {
                    switch (index)
                    {
                    case 1:
                    case 3:
                        plotWnd->UnscaleValue(value, PL_X_AXIS);
                        plotWnd->ChangeCursorsPos(0, 0, value, INFINITY, cursorNumber);
                        break;
                    case 2:
                    case 4:
                        plotWnd->UnscaleValue(value, PL_Y_AXIS);
                        plotWnd->ChangeCursorsPos(0, 0, INFINITY, value, cursorNumber);
                        break;
                    }
                }
                else
                    statusGrid->SetCellValue(ev.GetRow(), ev.GetCol(), cellInitialText);
            }
            else
            {
                if ((valueStr == "0" || valueStr == "0.0") && *pEnd == '\0')
                {
                    switch (index)
                    {
                    case 1:
                    case 3:
                        plotWnd->ChangeCursorsPos(0, 0, value, INFINITY, cursorNumber);
                        break;
                    case 2:
                    case 4:
                        plotWnd->ChangeCursorsPos(0, 0, INFINITY, value, cursorNumber);
                        break;
                    }
                }
                else
                    statusGrid->SetCellValue(ev.GetRow(), ev.GetCol(), cellInitialText);
            }
        }
    }
}

// Needed to avoid event soak/lag
void CursorStatusPanel::OnChildFocus(wxChildFocusEvent& event)
{
    // This takes a while, so process it in an OnIdle callback
    needChildFocus = true;
}

void CursorStatusPanel::OnIdle ( wxIdleEvent &event )
{
    if (needChildFocus)
    {
        // Tell the aui manager a child has focus
        UnisonAuiChildFocusEvent(this);
        needChildFocus = false;
    }
}

// Needed to avoid event soak/lag
void CursorStatusPanel::OnFocus(wxFocusEvent& event)
{
  if(this != this->FindFocus())
  {
      // So we can redraw the correct sash
      Refresh();
  }
}

// hnalband: SPR140377: PrecisionDialog class implementation
PrecisionDialog::PrecisionDialog(wxWindow* parent, int value):
    wxDialog(parent, wxID_ANY, "Set Precision...")
{
    wxBoxSizer* vBox = new(std::nothrow) wxBoxSizer(wxVERTICAL);
    wxBoxSizer* hBox1 = new(std::nothrow) wxBoxSizer(wxHORIZONTAL);
    wxBoxSizer* hBox2 = new(std::nothrow) wxBoxSizer(wxHORIZONTAL);

    precisionSpin = new(std::nothrow) wxSpinCtrl(this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxSize(60, -1), 0, 0, 100, value);
    okButton = new(std::nothrow) wxButton(this, wxID_OK, "OK", wxDefaultPosition, wxSize(60, -1), 0);
    cancelButton = new(std::nothrow) wxButton(this, wxID_CANCEL, "Cancel", wxDefaultPosition, wxSize(60, -1), 0);

    if (vBox && hBox1 && hBox2) 
    {
        if (precisionSpin && okButton && cancelButton)
        {
            okButton->SetDefault();
            hBox1->Add(precisionSpin, 0, +wxALIGN_CENTER|wxALL, 5);
            hBox2->Add(okButton, 0, +wxALIGN_CENTER|wxALL, 0);
            hBox2->Add(20, 20, 0, +wxALIGN_CENTER|wxALL, 0);
            hBox2->Add(cancelButton, 0, +wxALIGN_CENTER|wxALL, 0);
        }

        vBox->Add(hBox1, 0, +wxALIGN_CENTER|wxALL, 0);
        vBox->Add(hBox2, 0, +wxALIGN_CENTER|wxALL, 5);

        vBox->Fit( this ); 
    
        SetSizerAndFit( vBox );  
    }
}


PrecisionDialog::~PrecisionDialog()
{
    precisionSpin = NULL;
    okButton = NULL;
    cancelButton = NULL;
}



// =========================================================
//
// filmPanel -- a panel that can be oriented all 4 directions,
// has a builtin toolbar, and resizes elegantly. 
//
// =========================================================
 
filmPanel::filmPanel (IdePlotView *iview,
		      wxWindow* parent, 
		      wxWindowID id, 
		      const wxPoint& pos, 
		      const wxSize& size, 
		      signed int style, 
		      const wxString& name ) 
  :
  wxPanel ( parent,id,pos,size,style,name),
  m_ewview(iview),
  m_filmstrip(NULL),
  curStatus(NULL),  // hnalband: SPR140377
  m_end_left (NULL),  // scroll to min button
  m_end_right (NULL), // scroll to max button
  m_daad(NULL)
{
  wxBoxSizer *topsizer = new wxBoxSizer( wxHORIZONTAL ); 

  wxSplitterWindow* splitter = new wxSplitterWindow(this, wxID_ANY);
  splitter->SetSashGravity(1.0);
  splitter->SetMinimumPaneSize(120);
  topsizer->Add(splitter, 1, wxEXPAND, 0);//wxSizerFlags(1).Expand());

  wxPanel* leftPanel = new wxPanel(splitter, wxID_ANY);

  wxBoxSizer* leftSizer = new wxBoxSizer( wxHORIZONTAL );

  // Warning -- the arrow button heights determine the height of this panel.
  int button_height = BMSIZE+10+23+SBHEIGHT;

  m_end_left = new wxButton( leftPanel, -1, "<",  wxDefaultPosition, wxSize(16,button_height ),
			    0, wxDefaultValidator, "< button");
 
  // let the filmstrip id be auto generated
  m_filmstrip = new FilmstripCtrl ( leftPanel,
                    this, 
				    -1, 
				    wxDefaultPosition, 
				    wxDefaultSize,
 				    wxWANTS_CHARS | wxSheet::SB_HORIZ_ALWAYS );
  m_filmstrip->SetewView(iview);
  m_filmstrip->SetFilmPanel(this);

  m_end_right = new wxButton(leftPanel, -1, ">",  wxDefaultPosition, wxSize(16,button_height),
			     0, wxDefaultValidator, "> button");

  leftSizer->Add( m_end_left, 0, 0 ); 
  leftSizer->Add( m_filmstrip, 1, wxEXPAND | wxFIXED_MINSIZE | wxLEFT| wxRIGHT, 1 ); // wxFIXED_MINSIZE magic 3-23-09  
  leftSizer->Add( m_end_right, 0, 0 ); 

  leftPanel->SetSizer(leftSizer);

  wxPanel* rightPanel = new wxPanel(splitter, wxID_ANY);
  wxBoxSizer* rightSizer = new wxBoxSizer( wxHORIZONTAL );
  // hnalband: SPR140377 - Create CursorStatusPanel
  curStatus = new CursorStatusPanel(rightPanel);

  rightSizer->Add( curStatus, 1, wxEXPAND); // hnalband: SPR140377
  rightPanel->SetSizer(rightSizer);

  splitter->SplitVertically(leftPanel, rightPanel);

  topsizer->Fit( this ); 
  SetSizerAndFit( topsizer );  
  Show();
}

filmPanel::~filmPanel () 
{
  m_ewview = NULL;
  m_filmstrip= NULL;
  curStatus = NULL; // hnalband: SPR140377
  m_end_left= NULL;
  m_end_right= NULL;
  m_daad= NULL;
}
 
// event handler for toolbar commands
void filmPanel::OnToolbarCommand ( wxCommandEvent &event )
{
  //  wxLogMessage( wxT("filmPanel::OnToolbarCommand (%d) "), event.GetId() );
  wxButton *mybutton = dynamic_cast<wxButton*>((wxWindow*)event.GetEventObject());  // get button
  if (mybutton) 
    {
      // get label
      // wxLogMessage( wxT("filmPanel::OnToolbarCommand (%d) button label = %s "), event.GetId(),
      // mybutton->GetLabel().c_str()  );
      
      FilmstripCtrl *fs = GetFilmstrip();
      
      // decide which way to scroll the filmstrip
      if ( mybutton->GetLabel().Cmp("<") == 0 ) 
	{
	  if ( fs )
	    fs->ScrollToStart();
	}
      else
	{
	  if ( fs )
	    fs->ScrollToEnd();
	}
    }  
  //and dont Skip() here
} 


void filmPanel::DebugDump (const wxString &mess )
{
      wxLogMessage( wxT("FilmstripCtrl::DebugDump() 0x%tX %s"), (uintptr_t)this, mess.c_str() );
      wxLogMessage( wxT("  m_ewview=0x%tX "), (uintptr_t)m_ewview );
      wxLogMessage( wxT("  m_filmstrip=0x%tX "), (uintptr_t)m_filmstrip );
 
}



 





































#define FREEK_BORDER 1

// =========================================================
//
//  flexiPanel  -- a plots, text and html items in a workspace
//
// =========================================================
  
flexiPanel::flexiPanel (IdePlotView *iview,
			flexiDesktop* parent, 
			wxWindowID id, 
			const wxPoint& pos, 
			const wxSize& size, 
			signed int style, 
			const wxString& name)  
  :
  wxPanel ( parent,id,pos,size,style,name),
  m_ewview(iview),     // pointer to the host ewView 
  m_object(NULL),      // pointer to the data object that contains the variables 
  m_content(CO_EMPTY), // what type of editor(s) is in the flexiPanel
  m_toolbar(NULL),     // a toolbar for entries ( not installed)
  m_header(NULL),      // replacement for titleToolbar
  m_plot(NULL),        // used the plot version of an entry 
  m_presentation(NULL), // presentation text mode
  m_svgrid(NULL),      // wxsheet to show text values
  m_table(NULL),       // sheet data source
  m_errorButton(NULL), // button to display errors
  m_is_used(false)     // used by user
  
{
  wxBoxSizer *topsizer = new wxBoxSizer(wxVERTICAL); 

  m_header = new flexiTitle( this ); 
  topsizer->Add( m_header, 0, +wxEXPAND | wxTOP | wxLEFT | wxRIGHT, FREEK_BORDER );
  
  m_errorButton = new wxButton(this, -1, "This plot contains errors. Mouseover for details", wxDefaultPosition, wxDefaultSize, wxBORDER_NONE);
  if (m_errorButton) topsizer->Add( m_errorButton, wxSizerFlags().Border(wxALL,0).Center() );
  if (m_errorButton) m_errorButton->Hide();

  wxPanel *flypanel = new wxPanel ( this, -1, wxDefaultPosition, wxDefaultSize, 0, "flyPanel" );
  if (flypanel)
    {

      wxBoxSizer *flysizer = new wxBoxSizer( wxHORIZONTAL ); 

      // can we defer this creation to when we need it ???
      m_plot = new PLPlotwindow( flypanel, // wxWindow* parent
				 -1, //	wxWindowID id
				 wxDefaultPosition, // const wxPoint& pos
				 wxDefaultSize,  // const wxSize& size
				 wxWANTS_CHARS, // long style, int pl_style
				 //  wxPLPLOT_BACKEND_DC //use the standard wxDC backend (always available)
				 wxPLPLOT_BACKEND_GC   //use the wxGraphicsContext backend (if available)
				 | wxPLPLOT_DRAW_TEXT  //use wxWidgets routines to draw text
				 // wxPLPLOT_USE_HERSHEY_SYMBOLS // use hershey symbols to draw symbols
				 );
      m_plot->Hide();
      m_table = new TextTable( m_ewview, NULL ); 
      m_svgrid = new TextSheet( flypanel, wxID_ANY, wxDefaultPosition, wxDefaultSize);
      m_svgrid->SetTable( m_table, true ); 
      m_svgrid->Hide();
 
      m_presentation = new RicherText( flypanel );  
      m_presentation->Hide();

      flypanel->Connect( wxID_ANY, wxEVT_RIGHT_DOWN, wxMouseEventHandler( flexiPanel::rightClick ) );
      m_svgrid->Connect( wxID_ANY, wxEVT_RIGHT_DOWN, wxMouseEventHandler( flexiPanel::rightClick ) );
      m_presentation->Connect( wxID_ANY, wxEVT_RIGHT_DOWN, wxMouseEventHandler( flexiPanel::rightClick ) );

      if (m_presentation) flysizer->Add( m_presentation, wxSizerFlags().Border(wxALL,0).Expand().Proportion(3) );
      if (m_svgrid) flysizer->Add( m_svgrid, wxSizerFlags().Border(wxALL,0).Expand().Proportion(3) );
      if (m_plot) flysizer->Add( m_plot, wxSizerFlags().Border(wxALL,0).Expand().Proportion(3) );

      flypanel->SetSizerAndFit( flysizer ); 
    }
  
  if (m_toolbar) topsizer->Add( m_toolbar, 0, wxEXPAND ); // wxFIXED_MINSIZE magic 3-23-09  
  topsizer->Add( flypanel, 3, +wxEXPAND | wxBOTTOM | wxLEFT | wxRIGHT, FREEK_BORDER );
  SetSizerAndFit( topsizer );  
  Show();

  //  fprintf ( stderr,"flexiPanel 0x%X ctor, plplot = 0x%X\n", this,  m_plot );
}

flexiPanel::~flexiPanel()
{
}

void flexiPanel::rightClick(wxMouseEvent& event)
{
  wxPoint pos( event.GetPosition() );
  wxMenu menu;
  menu.Append( PLOT_POPUP2_3, "Import Binary...");

// 144051 vsargsya 2013-05-17
  wxMenu *submenu = new wxMenu;

// 144051 vsargsya 2013-07-03
  wxMenu *subsubmenu = new wxMenu;
  subsubmenu->Append( PLOT_POPUP2_2, "Binary..." );
  subsubmenu->Append( PLOT_POPUP2_9, "CSV..." );
  subsubmenu->Append( PLOT_POPUP2_7, "AWAV..." );
  submenu->AppendSubMenu(subsubmenu, "Plot Data" );

  subsubmenu = new wxMenu;
  subsubmenu->Append( PLOT_POPUP2_6, "Binary..." );
  subsubmenu->Append( PLOT_POPUP2_10,"CSV..." );
  subsubmenu->Append( PLOT_POPUP2_8, "AWAV..." );
  submenu->AppendSubMenu(subsubmenu, "Workspace Data" );

  menu.AppendSubMenu(submenu, "Export" );

  PopupMenu(&menu, pos.x, pos.y);
}


void flexiPanel::UpdateErrorDisplay()
{
    if (m_errorButton)
    {
        if (m_errors.empty())
        {
            m_errorButton->SetToolTip("");
            if (m_errorButton->IsShown())
            {
                m_errorButton->Hide();
                GetSizer()->Layout();  
            }
        }
        else
        {
            string tooltip;
            for (vector<string>::iterator m_errorsIter = m_errors.begin(); m_errorsIter != m_errors.end(); m_errorsIter++)
            {
                if (!tooltip.empty())
                    tooltip += '\n';
                tooltip += *m_errorsIter;
            }
            m_errorButton->SetToolTip(tooltip.c_str());
            if (!m_errorButton->IsShown())
            {
                m_errorButton->Show();
                GetSizer()->Layout();  
            }
        }
    }
}

void flexiPanel::AddError (string error, bool updateDisplay)
{
    if (m_errors.size() < 20)
    {
        m_errors.push_back (error);
        if (updateDisplay)
            UpdateErrorDisplay();
    }
    else if (m_errors.size() == 20)
    {
        m_errors.push_back ("...additional errors have been truncated.");
        if (updateDisplay)
            UpdateErrorDisplay();
    }
}

void flexiPanel::ClearErrors (bool updateDisplay)
{
    if (!m_errors.empty())
    {
        m_errors.clear();
        if (updateDisplay)
            UpdateErrorDisplay();
    }
}

void flexiPanel::Clean() // clear out old information, prep for being reused.
{
  SetUsed (false);
  SetToolTip ("");
  SetClientData(  (void*)0 );
  SetPTObject ( NULL );
  ClearErrors();
  FullScreen(false);
  if (m_presentation) m_presentation->SetPTObject ( NULL );
  if (m_plot) m_plot->Clean ();   
  if (m_table) m_table->SetPTObject ( NULL );
  if (m_header) m_header->SetPTObject ( -1 ); 
  if (m_svgrid) m_svgrid->Hide();
  if (m_header) m_header->Hide();
  if (m_presentation) m_presentation->Hide();
  if (m_plot) m_plot->Hide();  
}

void flexiPanel::ZapAtlas( void *elem_ptr )  // clear the text atlas
{
  if (m_table) 
    m_table->ZapAtlas( elem_ptr );
}

void flexiPanel::OnWindowScroll (wxScrollEvent &event)
{
    // Need to eat the window scroll event so it doesn't scroll other windows like the STC 181881
    event.Skip(false);
}

void flexiPanel::OnCommand (wxCommandEvent &event )
{
  flexiDesktop *fdt = dynamic_cast<flexiDesktop *>(GetParent());
  IdePlotDocument *doc = (IdePlotDocument *) GetewView()->GetDocument();
  int slot = (fdt) ? fdt->GetSlotFromPanel (this) : -1;
  workspace_proxy_object *ws = (fdt) ? fdt->GetWorkspace() : NULL;
  int ws_handle = (ws) ? ws->GetHandle() : -1;

  switch (event.GetId())
    {
// 144051 vsargsya 2013-05-17
    case PLOT_POPUP2_2 : // Save current plot to file, i.e. export
      {
        wxCommandEvent event( wxEVT_COMMAND_MENU_SELECTED, EXPORT_BINARY_MENU_ID );
        if (doc)
             doc->SetPlotToExport(ws_handle, slot);
        GetEventHandler()->AddPendingEvent( event ); // Send it
      }
      break;
    case PLOT_POPUP2_3 : // load from file, i.e. import
      {
	wxCommandEvent event( wxEVT_COMMAND_MENU_SELECTED, IMPORT_MENU_ID );
        if (doc)
             doc->SetPlotToExport(ws_handle, slot);
        GetEventHandler()->AddPendingEvent( event ); // Send it
      }
      break;
    case PLOT_POPUP2_6 : // Save current workspace to file
      {
        wxCommandEvent event( wxEVT_COMMAND_MENU_SELECTED, EXPORT_BINARY_MENU_ID );
        if (doc)
             doc->SetPlotToExport(ws_handle, -1);
        GetEventHandler()->AddPendingEvent( event ); // Send it
      }
      break;
	  case PLOT_POPUP2_7 : // Save current plot to awav file, i.e. export
		{
		  wxCommandEvent event( wxEVT_COMMAND_MENU_SELECTED, EXPORT_AWAV_MENU_ID );
		  if (doc)
			   doc->SetPlotToExport(ws_handle, slot);
		  GetEventHandler()->AddPendingEvent( event ); // Send it
		}
		break;
	  case PLOT_POPUP2_8 : // Save current workspace to awav file
		{
		  wxCommandEvent event( wxEVT_COMMAND_MENU_SELECTED, EXPORT_AWAV_MENU_ID );
		  if (doc)
			   doc->SetPlotToExport(ws_handle, -1);
		  GetEventHandler()->AddPendingEvent( event ); // Send it
		}
		break;
// 144051 vsargsya 2013-07-03
	  case PLOT_POPUP2_9 : // Save current plot to csv file, i.e. export
		{
		  wxCommandEvent event( wxEVT_COMMAND_MENU_SELECTED, EXPORT_CSV_MENU_ID );
		  if (doc)
			   doc->SetPlotToExport(ws_handle, slot);
		  GetEventHandler()->AddPendingEvent( event ); // Send it
		}
		break;
	  case PLOT_POPUP2_10 : // Save current workspace to csv file
		{
		  wxCommandEvent event( wxEVT_COMMAND_MENU_SELECTED, EXPORT_CSV_MENU_ID );
        if (doc)
             doc->SetPlotToExport(ws_handle, -1);
        GetEventHandler()->AddPendingEvent( event ); // Send it
      }
      break;
    }
}
 
void flexiPanel::ViewExpandAll() 
{
  if (m_table)
    {
      m_table->ViewExpandAll();
      Update(); 
    }
}

void flexiPanel::ViewCollapseAll() 
{
  if (m_table)
    {
      m_table->ViewCollapseAll();
      Update(); 
    }
}

void flexiPanel::ShowEditor ( bool primary ) // true for primary viewer, false for 2nd editor
{
  if ( m_object && m_object->GetPType() == PTOBJ_PLOT ) // only let a plot change
    {
      if (m_plot) m_plot->Show ( primary );      // switch in the right control
      if (m_svgrid)m_svgrid->Show ( !primary );
      if (primary)
	{ 
	  SetContent( CO_PLOT_PLOT );
	  if (m_plot) m_plot->Refresh ();
      // Store the state in flexiTitle variables (for tooltips)
      if (m_header) 
      {
         m_header->SetSpreadsheetActive(false);
         m_header->SetHtmlActive(false);
      }
	}
      else
	{
	  SetContent ( CO_PLOT_SHEET );
	  if (m_svgrid) m_svgrid->Refresh ();
      // Store the state in flexiTitle variables (for tooltips)
      if (m_header) 
      {
         m_header->SetSpreadsheetActive(true);
         m_header->SetHtmlActive(false);
      }
	  
	}
     }
  else if ( m_object && m_object->GetPType() == PTOBJ_TEXT ) // sheet has no secondary editor
    {
      SetContent( CO_TEXT_SHEET );
      if (m_svgrid)
	{
	  m_svgrid->Show ( true );
	  m_svgrid->Refresh ();
      // Store the state in flexiTitle variables (for tooltips)
      if (m_header) 
      {
         m_header->SetSpreadsheetActive(true);  // Spreadsheet + HTML = spreadsheet that won't switch to a plot
         m_header->SetHtmlActive(true);
      }
	}
    }
  else if ( m_object && m_object->GetPType() == PTOBJ_HTML ) //  has no secondary editor
    {
      SetContent( CO_TEXT_PRESENT );
      if (m_presentation)
	{
	  m_presentation->Show ( true ); 
	  m_presentation->Refresh ();
      // Store the state in flexiTitle variables (for tooltips)
      if (m_header) 
      {
         m_header->SetSpreadsheetActive(false);
         m_header->SetHtmlActive(true);
      }
	}
    }
  GetSizer()->Layout();  
  refreshView();  // kick it to make it show the text properly
  Update();
  //  Refresh();
}

int flexiPanel::ShowingEditor() const 
{  
  if ( m_object && m_object->GetPType() == PTOBJ_PLOT ) // only let a plot change
    {
      if ( m_content == CO_PLOT_PLOT ) return true;
      return false;
    }
  else if ( m_object && m_object->GetPType() == PTOBJ_TEXT )
    {
      return true;
    }  
  else if ( m_object && m_object->GetPType() == PTOBJ_HTML )
    {
      return true;
    }  
  return false;
}

int flexiPanel::GetContent() const 
{ 
  return m_content; 
}

void flexiPanel::SetContent( int val ) 
{
  m_content = val; 
  if (m_header) m_header->SetView (val );
}

void flexiPanel::PrepareForContent() 
{
  if (m_header) m_header->Show();
  if (m_object)
    {
      if ( m_object->GetPType() == PTOBJ_EMPTY )
	{
	  SetContent (CO_EMPTY);
	  if (m_plot) m_plot->Hide(); 
	  if (m_svgrid) m_svgrid->Hide();
	  if (m_presentation) m_presentation->Hide();
	}
      else if ( m_object->GetPType() == PTOBJ_PLOT )
	{
	  SetContent ( CO_PLOT_PLOT ); // primary viewer
	  if (m_plot) m_plot->Show(); 
	  if (m_svgrid) m_svgrid->Hide();
	  if (m_presentation) m_presentation->Hide();
      // Store the state in flexiTitle variables (for tooltips)
      if (m_header) 
      {
         m_header->SetSpreadsheetActive(false);
         m_header->SetHtmlActive(false);
      }
  	}
      else if ( m_object->GetPType() == PTOBJ_TEXT )
	{
	  SetContent ( CO_TEXT_SHEET ); // primary viewer
	  if (m_svgrid) m_svgrid->Show();
	  if (m_presentation) m_presentation->Hide ();
 	  if (m_plot) m_plot->Hide(); 
      // Store the state in flexiTitle variables (for tooltips)
      if (m_header) 
      {
         m_header->SetSpreadsheetActive(true);  // Spreadsheet + HTML = spreadsheet that won't switch to a plot
         m_header->SetHtmlActive(true);
      }
	}
      else if ( m_object->GetPType() == PTOBJ_HTML )
	{
	  SetContent ( CO_TEXT_PRESENT ); // primary viewer
	  if (m_presentation) m_presentation->Show ();
	  if (m_svgrid) m_svgrid->Hide();
	  if (m_plot) m_plot->Hide(); 
      // Store the state in flexiTitle variables (for tooltips)
      if (m_header) 
      {
         m_header->SetSpreadsheetActive(false);
         m_header->SetHtmlActive(true);
      }
	}
    }
  else 
    {
      SetContent (CO_EMPTY);
      if (m_plot) m_plot->Hide(); 
      if (m_svgrid) m_svgrid->Hide();
      if (m_presentation) m_presentation->Hide();
    }
}


void flexiPanel::SetPTObject ( plot_proxy_object *obj )
{
  m_object = obj;
  if (m_header) 
    m_header->SetPTObject(obj?obj->GetHandle():-1);
  
  IdeApplication *app = (IdeApplication *)wxTheApp;
  
  PrepareForContent();
  
  if (obj)
    { 
      if ( obj->GetPType() == PTOBJ_PLOT )
	{
	  if (m_plot) m_plot->SetPTObject(obj);
	  if (m_table) m_table->SetPTObject(obj);
	} 
      else if ( obj->GetPType() == PTOBJ_TEXT )
	{
	  if (m_table) m_table->SetPTObject(obj);
  	}
      else if ( obj->GetPType() == PTOBJ_HTML )
	{
	  if (m_presentation) m_presentation->SetPTObject(obj);
  	}
      
//      GetSizer()->Layout();  
      
      flexiDesktop *fdt = dynamic_cast<flexiDesktop *>(GetParent());
      if (fdt)
	{
	  workspace_proxy_object *wpo = fdt->GetWorkspace();
	  if (wpo && m_header)
	    {
	      plot_proxy_object *aplot = wpo->GetHotPlot(); 
	      plot_proxy_object *atext = wpo->GetHotText(); 
	      if ( m_object == aplot && aplot ) m_header->SetHot(true);
	      else if ( m_object == atext && atext ) m_header->SetHot(true);
	      else m_header->SetHot(false);
	    }
	}
      refreshView();
    }
}

plot_proxy_object *flexiPanel::GetPTObject() const
{
  return m_object;
}

void flexiPanel::refreshView()
{
//   if (m_object)
//     fprintf ( stderr,"flexiPanel::refreshView() %X plot=%X text=%X, obj=%X ptype=%d content=%d %s\n", 
// 	      this, m_plot, m_presentation,
// 	      m_object, m_object? m_object->GetPType():-1, m_content, 
// 	      m_object?m_object->GetName().c_str():"NULL");
  
  IdeApplication *app = (IdeApplication *)wxTheApp;
  if ( m_object )
    { 
      if (m_object->GetPType() != PTOBJ_EMPTY && m_content == CO_EMPTY)
	{ // need to distribute object pointer to internal controls
	  SetPTObject( m_object ); // PrepareForContent();
	}

      if ( m_object->GetPType() == PTOBJ_PLOT && m_content == CO_PLOT_PLOT )
	{
	  if (m_plot) m_plot->refreshView(); 
	}
      else if ( m_object->GetPType() == PTOBJ_PLOT && m_content == CO_PLOT_SHEET )
	{
	  if (m_table) m_table->refreshView(); 
	}
       else if ( m_object->GetPType() == PTOBJ_TEXT && m_content == CO_TEXT_SHEET )
	{
	  if (m_table) m_table->refreshView(); 
	}
      else if ( m_object->GetPType() == PTOBJ_HTML && m_content == CO_TEXT_PRESENT )
	{
	  if (m_presentation) m_presentation->refreshView ();
	}
//       else
// 	fprintf ( stderr,"flexiPanel::refreshView() %X plot=%X text=%X, obj=%X ptype=%d content=%d %s\n",
// 		  this, m_plot, m_presentation,
// 		  m_object, m_object? m_object->GetPType():-1, m_content,
// 		  m_object?m_object->GetName().c_str():"NULL");
    }
  
  flexiDesktop *fdt = dynamic_cast<flexiDesktop *>(GetParent());
  if (fdt)
    {
      workspace_proxy_object *wpo = fdt->GetWorkspace();
      if ( wpo && m_header )
	{
	  plot_proxy_object *aplot = wpo->GetHotPlot(); 
	  plot_proxy_object *atext = wpo->GetHotText(); 
	  if ( m_object == aplot && aplot ) m_header->SetHot(true);
	  else if ( m_object == atext && atext ) m_header->SetHot(true);
	  else m_header->SetHot(false);
	}
    }

  if(m_header) m_header->refreshView();

}

void flexiPanel::PrepareForDrop ()  // goes and finds the viewers and pressure drops them
{
  if (m_plot && m_plot->IsShown() )
    m_plot->SetDropTarget ( new thumbTextDropTarget( m_plot ) );
  else 
    if (m_svgrid && m_svgrid->IsShown() )
     m_svgrid->SetDropTarget ( new thumbTextDropTarget( m_svgrid ) );
  else if (m_presentation && m_presentation->IsShown() )
     m_presentation->SetDropTarget ( new thumbTextDropTarget(m_presentation ) );
  else
    SetDropTarget ( new thumbTextDropTarget( this ) );
}



void flexiPanel::FullScreen ( bool isfs )  // delegate full screening down into titlebar
{
  if (m_header)
    {
      m_header->SetFull( isfs ); 
      m_header->refreshView(); 
    }
}


void flexiPanel::DebugDump (  const wxString &mess  )
{
  wxLogMessage( wxT("flexiPanel::DebugDump() 0x%tX  %s"), (uintptr_t)this, mess.c_str() );
  wxLogMessage( wxT("   m_ewview =0x%tX "), (uintptr_t)m_ewview );
  wxLogMessage( wxT("   m_table=0x%tX "), (uintptr_t)m_table );
  wxLogMessage( wxT("   m_svgrid=0x%tX "), (uintptr_t)m_svgrid );
  wxLogMessage( wxT("   m_presentation=0x%tX "), (uintptr_t)m_presentation );
  //m_presentation->DebugDump();
  wxLogMessage( wxT("   m_content=%d "), m_content  );
  wxLogMessage( wxT("   m_object=0x%tX, handle=%d, `%s` : "), 
		(uintptr_t)m_object, m_object?m_object->GetHandle():-1, m_object?m_object->GetName().c_str():"(NULL)" );
  if(m_object)
    m_object->DebugDump("from flexipanel");
  
  wxLogMessage( wxT("   m_header=0x%tX :"), (uintptr_t)m_header );
  if(m_header) m_header->DebugDump("from flexipanel");
  wxLogMessage( wxT("   m_plot=0x%tX :"), (uintptr_t)m_plot );
  if (m_plot) m_plot->DebugDump("from flexipanel");
} 


// sets the kbd focus and makes hot the used editor
void flexiPanel::FocusHotEditor()
{
  workspace_proxy_object *wpo = NULL;
  wxWindow *mywin = NULL;
  wxWindow *fwin = wxWindow::FindFocus(); // who has the focus...

  int got = GetContent(); // find the editor's window
  int myhandle = -1, hot_handle = -1;
  if ( GetPTObject() ) 
    myhandle = GetPTObject()->GetHandle(); 

  flexiDesktop *fdt = dynamic_cast<flexiDesktop *>(GetParent());
  if (fdt) wpo = fdt->GetWorkspace();
  if (!wpo) return;
  
  if ( got == CO_PLOT_PLOT )
    {  
      hot_handle = wpo->GetHotPlotHandle();
      mywin = get_plot();
      if (myhandle != hot_handle) 
	wpo->SetHotPlotHandle(myhandle, false);
    }
  else if ( got == CO_PLOT_SHEET )
    {
      hot_handle = wpo->GetHotPlotHandle();
      mywin = get_text();
      if (myhandle != hot_handle) 
	wpo->SetHotPlotHandle(myhandle, false);
    }
  else if ( got == CO_TEXT_SHEET )
    {
      hot_handle = wpo->GetHotTextHandle();
      mywin = get_text();
      if (myhandle != hot_handle) 
	wpo->SetHotTextHandle(myhandle, false);
    }
  else if ( got == CO_TEXT_PRESENT ) 
    {
      mywin = get_presentation(); 
    }
  
  if ( mywin != NULL && fwin != mywin ) // if its not us
    {
      mywin->SetFocus(); // make it us if we qualify
      if (fdt) // need to update (both) panels...
	{
	  flexiPanel *fpx = NULL;
	  fpx = fdt->GetEntryFromHandle(myhandle);
	  if (fpx) fpx->refreshView();  
	  fpx = fdt->GetEntryFromHandle(hot_handle);
	  if (fpx) fpx->refreshView();  	 
	}
    }
}  


void flexiPanel::ForwardBack( bool goforward )
{  // if it has an active html, deliver this directive
  int got = GetContent(); // find the editor's window
  if ( got == CO_TEXT_PRESENT ) 
    {
      RicherText *rt = get_presentation(); 
      if (rt) 
	{
	  rt->ForwardBack( goforward );
	}
    }
}






#define BTW 16     // bitmap toolbar width 
#define BTM 8      // bitmap toolbar margin
//#define TB_WS    0  // add ws ( mine for now... )
#define TB_ADD   0  // Add to Grid
#define TB_PRINT 1  // Print
#define TB_DEFAULTS 2 // Defaults
#define TB_VSITE 3  // Sites
#define TB_CLEAR 4  // Clear
#define TB_TEXT  5  // ...other area

// =========================================================
//
// flexiToolbar -- the toolbar for workspaces
//
// =========================================================
flexiToolbar::flexiToolbar(wxWindow* parent) :
  wxPanel( parent, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxTAB_TRAVERSAL, "flexiToolbar"),
  //  m_ws(tb_ws_xpm), // add ws icon 
  m_add(tb_add_xpm), // add plot icon 
  m_print(tb_print_xpm), // save setup icon 
  m_defaults(tb_default_xpm), // save data icon 
  m_clear(tb_clear_xpm), // clear ws icon  
  m_vsites(tb_vsite_xpm), // view sites icon  
  m_locations(), // array of hit boxes
  m_labels(),  // text for icons 
  m_sitectrl(NULL) // site control
{
   SetBackgroundColour( *wxLIGHT_GREY );
   //   m_labels.Add("Add Workspace");
   m_labels.Add("Add Plot  ");  // With some whitespace to avoid crowding
   m_labels.Add("Print");
   m_labels.Add("Defaults");
   m_labels.Add("Sites"); // view sites dialog
   m_labels.Add("Clear Workspace");
 
   FlexiDataSource *fds = NULL;
   wsPanel *wsp = (wsPanel*)parent;
   if (wsp)
     {
       IdePlotView *ipv = wsp->GetewView();
       if (ipv)
	 fds = ipv->GetSiteData();
     }
   m_sitectrl = new LTXCSiteControl(this, -1,fds, //SiteDataSource* data_source, 
				      wxPoint(0,0), wxWANTS_CHARS, "LTXCSiteControl");
}

flexiToolbar::~flexiToolbar()
{
  //  m_ws.UnRef();
//  m_add.UnRef();
//  m_print.UnRef();
//  m_defaults.UnRef();
//  m_clear.UnRef();
//  m_vsites.UnRef();
}

void flexiToolbar::paintEvent(wxPaintEvent & evt) 
{
  wxPaintDC dc(this);
  render(dc);
}


void flexiToolbar::render(wxDC& dc)
{
  wxSize current = GetClientSize();  // how big of an area we have

  // fill in background color -- might be active...
  dc.SetBrush( GetBackgroundColour() ); 
  dc.SetPen( wxPen( GetBackgroundColour() ) );
  dc.DrawRoundedRectangle( 0,0, current.GetWidth(), current.GetHeight(), 5 );
  
  // draw the bitmaps
  int bm_y = current.GetHeight() - m_add.GetHeight(); // how much margin 
  if ( bm_y < 0 ) // no margin 
    bm_y = 0; // draw them 0 relative
  else
    bm_y /= 2; // draw them offset down some

  if (m_locations.GetCount() > 0 ) 
    {
//       dc.DrawBitmap( m_ws,   m_locations[TB_WS].x, bm_y, true);
//       dc.DrawText( m_labels[TB_WS], m_locations[TB_WS].x + BTW + 2, bm_y ); 
      dc.DrawBitmap( m_add,  m_locations[TB_ADD].x, bm_y, true);
      dc.DrawText( m_labels[TB_ADD], m_locations[TB_ADD].x + BTW + 2, bm_y ); 
      dc.DrawBitmap( m_print, m_locations[TB_PRINT].x, bm_y, true);
      dc.DrawText( m_labels[TB_PRINT], m_locations[TB_PRINT].x + BTW + 2, bm_y ); 
      dc.DrawBitmap( m_defaults, m_locations[TB_DEFAULTS].x, bm_y, true);
      dc.DrawText( m_labels[TB_DEFAULTS], m_locations[TB_DEFAULTS].x + BTW + 2, bm_y ); 

      //   dc.DrawBitmap( m_vsites, m_locations[TB_VSITE].x, bm_y, true);
      //   dc.DrawText( m_labels[TB_VSITE], m_locations[TB_VSITE].x + BTW + 2, bm_y ); 

      m_sitectrl->Move ( wxPoint ( m_locations[TB_VSITE].x, 0) );

      dc.DrawBitmap( m_clear, m_locations[TB_CLEAR].x, bm_y, true);
      dc.DrawText( m_labels[TB_CLEAR], m_locations[TB_CLEAR].x + BTW + 2, bm_y ); 
    }
  // text range is 0..bm_x  if needed

}
/// Sizes the visible window to this window
void flexiToolbar::OnSize(wxSizeEvent &event)
{
  wxSize sz = GetClientSize(); // get the new size
  m_locations.Clear(); // zap it

  wxClientDC dc(this);

  // compute the locations
  int bm_x1 = BTM; // geo-locate the icons, start with some margin
  int totalw = 0;
  wxSize tsz; // dc.GetTextExtent( m_labels[TB_WS] ); 

  totalw = tsz.GetWidth() + BTW + 2;
//   m_locations.Add ( wxRect ( bm_x1, 0, totalw, sz.GetHeight() ) ); // TB_WS
//   bm_x1 += totalw+BTM;
  tsz = dc.GetTextExtent( m_labels[TB_ADD] ); 
  totalw = tsz.GetWidth() + BTW + 2;
  m_locations.Add ( wxRect ( bm_x1, 0, totalw, sz.GetHeight() ) ); // TB_ADD
  bm_x1 +=  totalw+BTM; 
  tsz = dc.GetTextExtent( m_labels[TB_PRINT] ); 
  totalw = tsz.GetWidth() + BTW + 2;
  m_locations.Add ( wxRect ( bm_x1, 0, totalw, sz.GetHeight() ) ); // TB_PRINT  
  bm_x1 += totalw+BTM;
  tsz = dc.GetTextExtent( m_labels[TB_DEFAULTS] ); 
  totalw = tsz.GetWidth() + BTW + 2;
  m_locations.Add ( wxRect ( bm_x1, 0, totalw, sz.GetHeight() ) ); // TB_DEFAULTS 
  bm_x1 += totalw+BTM;
  if (m_sitectrl) tsz = m_sitectrl->GetClientSize();
  else tsz = dc.GetTextExtent( m_labels[TB_VSITE] ); 
  totalw = tsz.GetWidth() + 2;
  m_locations.Add ( wxRect ( bm_x1, 0, totalw, sz.GetHeight() ) ); // TB_VSITE  

  tsz = dc.GetTextExtent( m_labels[TB_CLEAR] ); 
  totalw = tsz.GetWidth() + BTW + 2;
  int bm_x2 = sz.GetWidth() - BTW - BTM - tsz.GetWidth(); // geo-locate the icons
  m_locations.Add ( wxRect ( bm_x2, 0, totalw, sz.GetHeight() ) ); // ICON_CLEAR 
 
  event.Skip();
}

int flexiToolbar::HitTest(const wxPoint& point ) const 
{
  static int nnx = 0;
  for ( nnx=0; nnx<m_locations.GetCount(); nnx++)
    {
      if ( m_locations[nnx].Contains(point) ) return nnx;
    }
  return -1; // nothing hit :(
}

void flexiToolbar::mouseMoved(wxMouseEvent& event) 
{
  wxPoint pos( event.GetPosition() );     

  // see if we are over the icons, if so, change the tooltipper
  int ficon = HitTest(pos);

  if ( ficon == TB_ADD )   
    SetToolTip ("Add blank spot to current Workspace" );
  else if ( ficon == TB_PRINT ) 
    SetToolTip ("Print Workspace" );
  else if ( ficon == TB_DEFAULTS )
    SetToolTip ("Set Defaults" );
  else if ( ficon == TB_VSITE )
    SetToolTip ( "" );
  else if ( ficon == TB_CLEAR )
    SetToolTip ("Minimize all plots" );
  else
    {
      SetToolTip ( "Workspace" );
      event.Skip(false);
    }
}

void flexiToolbar::mouseDown(wxMouseEvent& event)
{
  wxPoint pos( event.GetPosition() );  

  IdeApplication *app = (IdeApplication *)wxTheApp;
  IdePlotDocument *pdoc = NULL; // pointer to host document
  IdePlotView *viewx = NULL; // pointer to the host ewView 
  wsPanel *wspanel = NULL;

  wxWindow *seeker = wxWindow::FindWindowById ( event.GetId() ); // start at the button....
  while (seeker)
    {
//       if ( seeker && seeker->GetName() )
// 	  wxLogMessage( wxT("flexiToolbar seekin %s"), seeker->GetName().c_str()  );
 
      if ( seeker && seeker->GetName() && seeker->GetName().Cmp("wsPanel") == 0 ) // found it
  	 wspanel = ( wsPanel *)seeker;
       seeker = seeker->GetParent();
    }

   if ( wspanel )
    {
      viewx = wspanel->GetewView(); // pointer to the host ewView 
      if (viewx) 
        pdoc = (IdePlotDocument *)viewx->GetDocument();
    }
   
  int ficon = HitTest(pos); 
  if ( ficon == TB_ADD ) 
    {
      // wxLogMessage( wxT("flexiToolbar clicked TB_ADD")  );
      if (pdoc)
	{
	  workspace_proxy_object *hwpo = app->GetHotWorkspace();
	  
	  if ( hwpo && app->IsLockedWs( hwpo->GetHandle() ) ) // do not accept a locked ws to host new plots
#ifdef NOFAULT_ON_LOCKEDWS
	    {
	      hwpo = app->GetOtherWorkspace(); // find a good host or create one
	    }
#else
	  {
	    IdePlotView *viewx = (IdePlotView*) pdoc->GetFirstView();
	    if (viewx)
	      {
		viewx->SetPlotStatus("Can not add plots to a Locked Workspace", 2 );
		return;
	      }
	  }
#endif
	  
	  if (hwpo == NULL) // get one
	    {
 	      hwpo = app->ObtainWorkspace( "Workspace" );
	    }
	 
	  wxString MyName = "NewPlot";
	  hwpo->AutoNamePlot ( MyName );
	  plot_proxy_object *x1 = app->NewPlot ( PTOBJ_EMPTY, MyName );
	  if ( x1 )  // add empty plot into active ws
	    {
	      int plot_handle = x1->GetHandle();
	      pdoc->AddPlotToWorkspace ( hwpo->GetHandle(), plot_handle, -1, true );
	    }
	}
    }  
//   else if ( ficon == TB_WS ) 
//     {
//       if (pdoc)
// 	{
//  	  workspace_proxy_object *wpo = app->ObtainWorkspace( "Workspace" );
// 	  if (wpo)
// 	    {
// 	      app->SetHotWorkspace(wpo);
// 	      pdoc->UpdateAllViews();
// 	    }
// 	}      
//     }  
  else if ( ficon == TB_PRINT ) 
    {
      // bring up docview print 
      wxCommandEvent event( wxEVT_COMMAND_MENU_SELECTED, wxID_PRINT );
      event.SetEventObject( this );
      GetEventHandler()->ProcessEvent( event ); // Send it
    }  
  else if ( ficon == TB_DEFAULTS )
    {
      if (viewx)
	{
	  daadPanel *daad = viewx->GetEditor();
	  if (daad)
	    {
	      invoke_defaults_dialog( daad );  // must be daad panel!
	    }
	}
    }  
  else if ( ficon == TB_VSITE )
    {
    }  
  else if ( ficon == TB_CLEAR )
    {
      if (pdoc)
	{
	  if ( app->IsLockedWs( app->GetHotWorkspaceHandle()) )  // support for locked workspaces
	    {
	      IdePlotView *viewx = (IdePlotView*) pdoc->GetFirstView();
	      if (viewx)
		{
		  viewx->SetPlotStatus("Can not clear a Locked Workspace", 2 );
		  return;
		}
	    }
	  else
	  pdoc->ClearWorkspace( app->GetHotWorkspaceHandle() ); 
	}
    }  
  else 
    event.Skip(); 
}

void flexiToolbar::mouseReleased(wxMouseEvent& event)
{ 
  event.Skip();
}


void flexiToolbar::rightClick(wxMouseEvent& event)
{
  wxPoint pos( event.GetPosition() );
  wxMenu menu;
  menu.Append( PLOT_POPUP1_1, "Add Workspace" );
  menu.Append( PLOT_POPUP1_2, "Add Plot to Workspace");
  menu.Append( PLOT_POPUP1_3, "Print...");
  menu.Append( PLOT_POPUP1_4, "Defaults" );
  menu.Append( PLOT_POPUP1_7, "Clear Workspace" );
  PopupMenu(&menu, pos.x, pos.y);
}


void flexiToolbar::mouseLeftWindow(wxMouseEvent& event)
{
}


void flexiToolbar::DebugDump ( const wxString &  )
{
}

void flexiToolbar::OnCommand (wxCommandEvent &event )
{
  //  wxLogMessage( wxT("flexiToolbar::OnCommand(%d) "), event.GetId() );
  IdeApplication *app = (IdeApplication *)wxTheApp;
  IdePlotDocument *pdoc = NULL; // pointer to host document
  IdePlotView *viewx = NULL; // pointer to the host ewView 
  wsPanel *wspanel = NULL;

  wxWindow *seeker = wxWindow::FindWindowById ( GetId() );  
  while (seeker)
    {
      if ( seeker && seeker->GetName() && seeker->GetName().Cmp("wsPanel") == 0 ) // found it
  	 wspanel = ( wsPanel *)seeker;
       seeker = seeker->GetParent();
    }

   if ( wspanel )
    {
      viewx = wspanel->GetewView(); // pointer to the host ewView 
      if (viewx) 
        pdoc = (IdePlotDocument *)viewx->GetDocument();
    }


  switch ( event.GetId() )
    {
    case PLOT_POPUP1_1: // "Add Workspace" 
      {
	if (pdoc)
	  {
	    workspace_proxy_object *wpo = app->ObtainWorkspace( "Workspace" );
	    if (wpo)
	      {
		app->SetHotWorkspace(wpo);
		pdoc->UpdateAllViews();
	      }
	  }      
      }
      break;
    case PLOT_POPUP1_2: // "Add Plot to Workspace" 
      {
	if (pdoc)
	  {
	    workspace_proxy_object *hwpo = app->GetHotWorkspace();
	    if ( hwpo && app->IsLockedWs(hwpo->GetHandle() ) ) // do not accept a locked ws to host new plots
	      {
		hwpo = app->GetOtherWorkspace(); // find a good host or create one
	      }
	    if (hwpo == NULL) // get one
	      {
		hwpo = app->ObtainWorkspace( "Workspace" );
	      }
	    
	    wxString MyName ="NewPlot";
	    hwpo->AutoNamePlot ( MyName );
	    plot_proxy_object *x1 = app->NewPlot ( PTOBJ_EMPTY, MyName );
	    if ( x1 )  // add empty plot into active ws
	      {
		int plot_handle = x1->GetHandle();
		pdoc->AddPlotToWorkspace ( hwpo->GetHandle(), plot_handle, -1, true );
	      }
	  }
      }
      break;
    case PLOT_POPUP1_3: // print
      {
	// call docview print...
	wxCommandEvent event( wxEVT_COMMAND_MENU_SELECTED, wxID_PRINT );
	event.SetEventObject( this );
	GetEventHandler()->AddPendingEvent( event ); // Send it
      }
      break;
    case PLOT_POPUP1_4: // defaults
      {
	if (viewx)
	  {
	    daadPanel *daad = viewx->GetEditor();
	    if (daad)
	      {
		invoke_defaults_dialog( daad );
	      }
	  }
      }
      break;
    case PLOT_POPUP1_7: // "Clear Workspace" 
      {
	if (pdoc)
	  pdoc->ClearWorkspace( app->GetHotWorkspaceHandle() ); 
      }
      break;
    }
}























// =========================================================
//
// flexiFooter  -- the footer control for workspaces
//
// =========================================================
flexiFooter::flexiFooter(wxWindow* parent) :
  wxPanel( parent, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxTAB_TRAVERSAL, "flexiFooter"),
  m_statustracker(NULL),   // text area ... either a string or a control
  m_xtracker(NULL),  // x tracker ... either a string or a control
  m_ytracker(NULL),   // y tracker ... either a string or a control
  m_toggle(NULL),     // hide filmstrip button
  m_addws(NULL),       // add workspace button 
  m_film(tb_film_xpm), // hide filmstrip icon
  m_messTimer(this, -1),  // message timer 
  m_filmstrip_minimized(false) // keep track of filmstrip state
{
  SetBackgroundColour( *wxLIGHT_GREY );

  wxBoxSizer *flysizer = new wxBoxSizer( wxHORIZONTAL ); 
   
  m_statustracker = new wxStaticText ( this, -1, "This is the plot status area." );
  m_statustracker->SetBackgroundColour( *wxWHITE );
  m_xtracker = new wxStaticText ( this, -1, "X:0000000.000" );
  m_xtracker->SetBackgroundColour( *wxWHITE );
  m_ytracker = new wxStaticText ( this, -1, " Y:0000000.000" );
  m_xtracker->SetBackgroundColour( *wxWHITE );
  m_toggle = new wxBitmapButton( this, -1, m_film, wxDefaultPosition, wxDefaultSize,
				 wxBU_AUTODRAW,wxDefaultValidator, "FilmToggle" );
  wxBitmap aws(tb_ws_xpm);
  m_addws = new wxBitmapButton( this, -1, aws, wxDefaultPosition, wxDefaultSize,
				wxBU_AUTODRAW,wxDefaultValidator, "AddWorkspace" );
  wxStaticText *empty = new wxStaticText(this, -1, "");

  flysizer->Add( m_addws,         wxSizerFlags().Border(wxLEFT |wxRIGHT,2));
  flysizer->Add( m_statustracker, wxSizerFlags().Border(wxLEFT |wxRIGHT,2).Expand().Proportion(1) ); // can expand
  flysizer->Add( m_xtracker,      wxSizerFlags().Border(wxLEFT |wxRIGHT,4));
  flysizer->Add( empty,           wxSizerFlags().Border(wxLEFT |wxRIGHT,4)); // 162808
  flysizer->Add( m_ytracker,      wxSizerFlags().Border(wxLEFT |wxRIGHT,4));
  flysizer->Add( m_toggle,        wxSizerFlags().Border(wxLEFT |wxRIGHT,1));
  SetSizerAndFit( flysizer );
  
  // Tooltips
  m_addws-> SetToolTip(wxT("Add a new tab"));
  if (m_filmstrip_minimized)
    m_toggle->SetToolTip(wxT("Show filmstrip"));
  else
    m_toggle->SetToolTip(wxT("Hide filmstrip"));

  xLength = m_xtracker->GetLabel().Len();	//Length of X SPR143708
  yLength = m_ytracker->GetLabel().Len();	//Length of Y SPR143708
}

flexiFooter::~flexiFooter()
{
  m_statustracker=NULL;
  m_xtracker=NULL;
  m_ytracker=NULL;
  m_toggle=NULL;
//  m_film.UnRef();
}

void flexiFooter::SetStatusTrackerText ( const wxString &str )
{
  m_statustracker->SetLabel(str);
//  GetParent()->GetSizer()->Layout();
}

void flexiFooter::SetStatusTrackerColor ( const wxColour &cc )
{
  m_statustracker->GetParent()->SetBackgroundColour( cc );
  //  m_statustracker->SetBackgroundColour( cc );
   m_statustracker->Update();
}

void flexiFooter::SetXTrackerText ( const wxString &str )
{
   xLength = m_xtracker->GetLabel().Len();	//Length of X before changing SPR143708
   m_xtracker->SetLabel("X:" + str + "  " );	
   if (m_xtracker->GetLabel().Len() + yLength > GetLengthText()) {	//Resize the GetSizer SPR143708
	   GetParent()->GetSizer()->Layout(); //-- catch up on the Y...
   }
}

void flexiFooter::SetYTrackerText ( const wxString &str )
{
   yLength = m_ytracker->GetLabel().Len();        //Length of X before changing SPR143708
   m_ytracker->SetLabel(" Y:" + str + "  " );
   if (m_ytracker->GetLabel().Len() + xLength > GetLengthText()) {      //Resize the GetSizer SPR143708
	   GetParent()->GetSizer()->Layout();
   }
}


void flexiFooter::SetMessageTimeout ( int timex ) 
{
  m_messTimer.Start( timex, true); // one shot
}

void flexiFooter::OnTimer ( wxTimerEvent & ) 
{
  wxWindow *pa = GetParent();
  SetStatusTrackerText("");
//  GetParent()->GetSizer()->Layout();
  if (pa)
    SetStatusTrackerColor ( pa->GetBackgroundColour() );
}

void flexiFooter::OnCommand (wxCommandEvent &event )
{
  //  wxLogMessage( wxT("flexiToolbar::OnCommand(%d) "), event.GetId() );
  IdeApplication *app = (IdeApplication *)wxTheApp;
  IdePlotDocument *pdoc = NULL; // pointer to host document
  IdePlotView *viewx = NULL; // pointer to the host ewView 
  wsPanel *wspanel = NULL;
  wxString name;

  wxWindow *seeker = wxWindow::FindWindowById ( event.GetId() );  

  if (seeker)
    name = seeker->GetName();

  while (seeker)
    {
      if ( seeker && seeker->GetName() && seeker->GetName().Cmp("wsPanel") == 0 ) // found it
	wspanel = ( wsPanel *)seeker;
      seeker = seeker->GetParent();
    }
  
  if ( wspanel )
    {
      viewx = wspanel->GetewView(); // pointer to the host ewView 
      if (viewx) 
        pdoc = (IdePlotDocument *)viewx->GetDocument();
    }
  
  if ( name.Cmp("FilmToggle") == 0 ) //toggle filmstrip
    {
      if (viewx) 
        {
          viewx->ToggleFilmstrip();
          // Update tooltip
          m_filmstrip_minimized = !m_filmstrip_minimized;
          if (m_filmstrip_minimized)
            m_toggle->SetToolTip(wxT("Show filmstrip"));
          else
            m_toggle->SetToolTip(wxT("Hide filmstrip"));
        }
    }
  else if ( name.Cmp("AddWorkspace") == 0 ) // add ws	
    {
      
      if (pdoc)
	{
	  workspace_proxy_object *wpo = app->ObtainWorkspace( "Workspace" );
	  if (wpo)
	    {
	      app->SetHotWorkspace(wpo);
	      pdoc->UpdateAllViews();
	    }
	}      
    }
}


















// =========================================================
//
//  flexiDesktop  -- the workspace panel
//
// =========================================================

flexiDesktop::flexiDesktop( IdePlotView *iview,
				wxWindow* parent,
				wxWindowID id,
				const wxPoint& pos,
				const wxSize& size,
				signed int style,
				const wxString& name )
  : wxScrolledWindow(parent,id,pos,size,style,name),
    m_ewview (iview),  // pointer to the host ewView 
    m_objtrans(0),     // transaction count for object
    m_object_handle(-1),
    m_wspanel(NULL),   // pointer to parent container
    m_slots(),         // array of entrys that are displayed
    m_locations(),     // geographical flexiPanel placement
    m_custom(),        // geographical entrypanel placement
    m_cnum(0),         // number custom locations requested
    m_full_index (-1), // full screen a contained entry or -1 for off
    m_drag_slot(-1),   // for DND reordering
    m_cached_config(-1), // which configuration for num of panels is being used
    m_lcr(),            // values for rects
    m_needChildFocus(false), // the AUI manager needs to be told that a child got focus
    // hnalband: SPR140377
    activePlotWndId(0) // Id of plot window which is processing mouse events (can be not focused).    
{
}

flexiDesktop::~flexiDesktop()
{
    // destroying flexiPanels seems to cause random crashes. We might have to
    // comment this out.
    while (m_slots.size() > 0)
    {
        m_slots.back()->Destroy();
        m_slots.pop_back();
    }
    m_ewview = NULL; 
    m_wspanel = NULL; 
}

// needed to avoid event soak/lag
void flexiDesktop::OnChildFocus(wxChildFocusEvent& event)
{
    // this takes a while, so process it in an OnIdle callback
    m_needChildFocus = true;
}

void flexiDesktop::OnIdle ( wxIdleEvent &event )
{
    if (m_needChildFocus)
    {
        // MEM 2009-03-17 tell the aui manager a child has focus
        UnisonAuiChildFocusEvent(this);
        m_needChildFocus = false;
    }
}

// needed to avoid event soak/lag
void flexiDesktop::OnFocus(wxFocusEvent& event)
{
 // fprintf(stderr,"UnisonBarButton::OnFocus focus event"));
  if(this != this->FindFocus())
  {
    // MEM 2009-03-17 So we can redraw the correct sash
    Refresh();
  }
}
 
void flexiDesktop::SetWorkspace (workspace_proxy_object *ws) 
{
    m_object_handle = (ws) ? ws->GetHandle() : -1;
  m_objtrans = 0;
  ComposeFromObject();
}

workspace_proxy_object *flexiDesktop::GetWorkspace()
{
    IdeApplication *app = (IdeApplication *)wxTheApp;
    return(app) ? app->GetWorkspaceFromHandle(m_object_handle) : NULL;
}

int flexiDesktop::ComposeFromObject()  // regets all information from proxy objects
{
    workspace_proxy_object *ws = GetWorkspace();
    if ( ws )  // look into ws object, what do we see?
    {
        // look at transaction count to see if we need to update
        if ( m_objtrans < ws->GetTransaction() )
        {
            if ( getFullScreen() > -1 ) clearFullScreen();  // stop fs wonkyness

            // delete flexiPanels if they aren't already showing the right plot
            int nn=0, np = ws->NumProxy();   
            while (nn < m_slots.size())
            {
                if (nn >= np || GetSlotHandle(nn) != ws->GetProxyHandle(nn))
                    RemoveSlot(nn);
                else
                    nn++;
            }

            if (np==0) //fix up the layout some
                SetLocationDefaults(1);

            // Create flexiPanels as needed
            for ( nn=0; nn<np; nn++)  
            {
                if (nn >= m_slots.size())
                    AddHandle (ws->GetProxyHandle(nn));

                if ( ws->IsLockedWs() ) // we have a locked workspace
                {
                     wxRect custom = ws->GetCustom(nn);
                     if (custom != wxRect(0, 0, 0, 0))
                         SetCustomLayout ( nn, custom );
                 }

            }
            prepareLocations ();
            layoutLocations(); 
            m_objtrans = ws->GetTransaction();
        }
        else // nothing changed, just iterate through the slots and update them
        {
            for ( int nn=0; nn<m_slots.size(); nn++)
                if ( m_slots[nn] )
                    m_slots[nn]->refreshView();
        }
    }
    else // clear out everything
    {
        if ( getFullScreen() > -1 ) m_full_index = -1;  // stop fs wonkyness
        while (m_slots.size())
            RemoveSlot(0);
        prepareLocations (); 
        layoutLocations(); 
    }
    return 0;
}

void flexiDesktop::AddHandle ( int handle ) // add into a frame
{
  if (m_slots.size() >= MAX_WS_PTOBJS)
      return;

  IdeApplication *app = (IdeApplication *)wxTheApp;
  plot_proxy_object *obj = app->GetPlotFromHandle( handle );

  flexiPanel *newPanel = NULL; 
  
  if (!m_unused_slots.empty())
  {
      newPanel = m_unused_slots.back();
      m_unused_slots.pop_back();
  }
  else
      newPanel = new flexiPanel ( GetewView(), this, wxID_ANY, wxDefaultPosition, wxDefaultSize);

  newPanel->SetPTObject( obj );
  newPanel->refreshView();
  newPanel->Show();
  m_slots.push_back (newPanel);
}

void flexiDesktop::SetSlotHandle ( int slotnum, int objhandle )
{
    if (slotnum >= m_slots.size())
        AddHandle(objhandle);
    else
    {
        IdeApplication *app = (IdeApplication *)wxTheApp;
        plot_proxy_object *obj = app->GetPlotFromHandle( objhandle );

        m_slots[slotnum]->Clean();
        m_slots[slotnum]->SetPTObject( obj );
        m_slots[slotnum]->refreshView();
        m_slots[slotnum]->Show();
        if (getFullScreen() == slotnum)
            fullScreenEntry(slotnum);
    }
}

//swap two slot positions, may be valid to valid,
// valid to none, but not none to valid.
void flexiDesktop::SwapSlots ( int slot1, int slot2 ) 
{
    if (slot1 >= 0 && slot1 < m_slots.size() && slot2 >= 0 && slot2 < m_slots.size())
        swap(m_slots[slot1], m_slots[slot2]);
} 



// fyi we arent precluding duplicates...
// so this will get the 1st instance
int flexiDesktop::GetSlotFromHandle ( int objhandle ) 
{
  static int nn = 0;
  for ( nn=0; nn<m_slots.size(); nn++)
    {
      if ( GetSlotHandle(nn) == objhandle )
	return nn;
    }
  return -1;
}

int flexiDesktop::GetSlotFromPanel ( flexiPanel* ep ) 
{
    for (int idx = 0; idx < m_slots.size(); idx++)
        if (m_slots[idx] == ep)
            return idx;
  return -1;
}


int flexiDesktop::GetSlotHandle( int slot )
{
  if ( slot>= 0 && slot<m_slots.size() )
    {
      if ( m_slots[slot] 
	   && m_slots[slot]->GetPTObject() )
	return m_slots[slot]->GetPTObject()->GetHandle();
    }
  return -1;
}

flexiPanel* flexiDesktop::GetEntryFromHandle( int objhandle )
{
  int slot = GetSlotFromHandle( objhandle );
  return GetEntryFromSlot(slot);
}

flexiPanel* flexiDesktop::GetEntryFromSlot( int slot ) 
{
  if ( slot >= 0 
       && slot < m_slots.size() 
       && !m_slots.empty() )
    return m_slots[slot];
  return NULL;
}

void flexiDesktop::RemoveSlot ( int slot )
{
    if (slot >= 0 && slot < m_slots.size() && m_slots[slot])
    {
        m_slots[slot]->Clean();                   // clear out the slot
        m_slots[slot]->Hide();
        m_unused_slots.push_back(m_slots[slot]); // put the slot into the recycle bin
        m_slots.erase(m_slots.begin()+slot);     // remove the slot from the slots list
        if (slot == getFullScreen())
            clearFullScreen();
    }
}

// find and get rid of the entry for this object handle
void flexiDesktop::RemovingHandle ( int objhandle ) 
{
  int nn=0;
  while (nn < m_slots.size())
  {
      if ( m_slots[nn] 
            && m_slots[nn]->GetPTObject() 
            && m_slots[nn]->GetPTObject()->GetHandle() == objhandle )
          RemoveSlot(nn);
      else
          nn++;
  }
}

// find and get rid of the element everywhere
void flexiDesktop::RemovingElement ( void *elem_ptr ) 
{
  int nn=0;
  for ( nn=0; nn<m_slots.size(); nn++) // seek and hide 
    {
      if ( m_slots[nn] && m_slots[nn]->GetPTObject() )
	{
 	  m_slots[nn]->ZapAtlas(elem_ptr); // clear out deleted plot elements
	}
   } 
}

void flexiDesktop::PrepareForDrop ( int drag_slot )  // goes and finds the viewers and pressure drops them
{
    workspace_proxy_object *ws = GetWorkspace();
    if (ws && ws->IsLockedWs()) return; // locked WS is not a valid drop target

    m_drag_slot = drag_slot;  // capture the starting slot
    int nn=0;
    for ( nn=0; nn<m_slots.size(); nn++) // tag all the editors as drop sites
    {
        if ( m_slots[nn] )
            m_slots[nn]->PrepareForDrop (); 
    }
    SetDropTarget ( new thumbTextDropTarget( this ) );  // and tag the desktop as a drop site
}

 
void flexiDesktop::refreshViews()
{
  int nn=0;
  for ( nn=0; nn<m_slots.size(); nn++)
    {
      if ( m_slots[nn] ) 
 	m_slots[nn]->refreshView();
    }
}


void flexiDesktop::SetLocationDefaults( int config )  // installs defaults for a n slot panel configuration.
{
  if ( config == 0 ) return;  // we are only interested in non-zero to non-zero changes


  if ( m_cached_config == config ) return; // were already cached and maybe changed by user 

  m_cached_config = config;

  if (!m_lcr.IsEmpty()) 
    m_lcr.Clear();
  
  switch ( config )
    {
    case 0:
    case 1:
      {
	m_lcr.Add ( wxRect ( 0, 0,100,100) );
      }
      break;
    case 2: 
      {
	m_lcr.Add ( wxRect ( 0, 0,50,100) );
	m_lcr.Add ( wxRect (50, 0,50,100) );
      }
      break;  
    case 3:  
      {
	m_lcr.Add ( wxRect ( 0, 0, 50,50) );
	m_lcr.Add ( wxRect (50, 0, 50,50) );
	m_lcr.Add ( wxRect ( 0,50,100,50) );
      }
      break; 
    case 4:  
      {
	m_lcr.Add ( wxRect ( 0, 0,50,50) );
	m_lcr.Add ( wxRect (50, 0,50,50) );
	m_lcr.Add ( wxRect ( 0,50,50,50) );
	m_lcr.Add ( wxRect (50,50,50,50) );
      }
      break; 
    case 5: 
      { 
	m_lcr.Add ( wxRect ( 0, 0,33,50) );
	m_lcr.Add ( wxRect (33, 0,33,50) );
	m_lcr.Add ( wxRect ( 0,50,50,50) );
	m_lcr.Add ( wxRect (50,50,50,50) );
	m_lcr.Add ( wxRect (66, 0,34,50) );
      }
      break;  
    case 6:  
      { 
	m_lcr.Add ( wxRect ( 0, 0,33,50) );
	m_lcr.Add ( wxRect (33, 0,33,50) );
	m_lcr.Add ( wxRect ( 0,50,33,50) );
	m_lcr.Add ( wxRect (33,50,33,50) );
	m_lcr.Add ( wxRect (66, 0,34,50) );
	m_lcr.Add ( wxRect (66,50,34,50) );
      }
      break;
    case 7: 
      { 
	m_lcr.Add ( wxRect ( 0, 0, 33,33) );
	m_lcr.Add ( wxRect (33, 0, 33,33) );
	m_lcr.Add ( wxRect ( 0,33, 33,33) );
	m_lcr.Add ( wxRect (33,33, 33,33) );
	m_lcr.Add ( wxRect (66, 0, 34,33) );
	m_lcr.Add ( wxRect (66,33, 34,33) );
	m_lcr.Add ( wxRect ( 0,66,100,33) );
      }
      break;
    case 8: 
      { 
	m_lcr.Add ( wxRect ( 0, 0,33,33) );
	m_lcr.Add ( wxRect (33, 0,33,33) );
	m_lcr.Add ( wxRect ( 0,33,33,33) );
	m_lcr.Add ( wxRect (33,33,33,33) );
	m_lcr.Add ( wxRect (66, 0,34,33) );
	m_lcr.Add ( wxRect (66,33,34,33) );
	m_lcr.Add ( wxRect ( 0,66,50,33) );
	m_lcr.Add ( wxRect (50,66,50,33) );
      }
      break;
    case 9: 
      { 
	m_lcr.Add ( wxRect ( 0, 0,33,33));
	m_lcr.Add ( wxRect (33, 0,33,33) );
	m_lcr.Add ( wxRect ( 0,33,33,33) );
	m_lcr.Add ( wxRect (33,33,33,33) );
	m_lcr.Add ( wxRect (66, 0,34,33) );
	m_lcr.Add ( wxRect (66,33,34,33) );
	m_lcr.Add ( wxRect ( 0,66,33,33) );
	m_lcr.Add ( wxRect (33,66,33,33) );
	m_lcr.Add ( wxRect (66,66,34,33) );
      }
      break;
    default : 
      break;
    }
}






void flexiDesktop::fullScreenEntry( int num )  // full screening support
{
  m_full_index = num;
  
  // go thru the list and hide the non-full screeners
  int nn=0;
  for ( nn=0; nn<m_slots.size(); nn++)
    {
      if ( m_slots[nn] && nn != num ) m_slots[nn]->Hide();
      if ( m_slots[nn] ) m_slots[nn]->FullScreen ( nn == num ); // tell the icons
    }
}

void flexiDesktop::clearFullScreen()
{
  int nn=0;
      
  // go thru the list and show the non-full screeners
  for ( nn=0; nn<m_slots.size(); nn++)
    {
      if ( m_slots[nn] ) 
	{
	  m_slots[nn]->Show(true);
          m_slots[m_full_index]->FullScreen (false);
 	}
    }
  m_full_index = -1;
}

int flexiDesktop::getFullScreen() const 
{
  return m_full_index;  // full screen a contained entry or -1 for off
}

int flexiDesktop::HitTest ( int xx, int yy )  // used for DND drop
{
  static int nn=0;
  for ( nn=0; nn<m_locations.GetCount(); nn++ )
    {
      if ( m_locations[nn].Contains(xx,yy) ) // in this rectangle
	return nn; // return slot
    }
  return -1;
}

void flexiDesktop::SetCustomLayout ( int slot, wxRect layout ) 
{
    m_custom[slot] = layout;
    m_cnum = m_custom.size();
}

  
// to calc positions and widths
int flexiDesktop::vsz ( int total, int percent ) 
{
  double onepercent = (double)total / 100.0;  //how big 1% is
  
  if ( percent >= 0 && percent < 101 ) // check the input
    {
      return (int)( onepercent * (double)percent ); // good
    }
  return ( total ); // failed, return total
}


#define FMARGIN 3 //2

void flexiDesktop::prepareLocations ( bool update ) // prepare layout geometry
{
  wxSize gotsize = GetClientSize(); // get the current visible area
  int nn = 0;
  int ww = gotsize.GetWidth();
  int hh = gotsize.GetHeight();
  int num = ( getFullScreen() > -1 ) ? 1 : m_slots.size();

  if (!m_locations.IsEmpty()) 
    m_locations.Clear();

  SetLocationDefaults(num); // put in the m_lcr defaults

  if ( getFullScreen() > -1 )
    {
      m_locations.Add ( wxRect ( vsz(ww,0), vsz(hh,0), vsz(ww,100)-FMARGIN, vsz(hh,100)-FMARGIN ) );
      Refresh();
      return;
    }

  if ( num == 0 && m_lcr.IsEmpty() ) return; // dont crash

  workspace_proxy_object *ws = GetWorkspace();
  if (ws && ws->IsLockedWs()) num = -1;  // locked ws custom mode

  switch ( num )
    {
    case -1: // custom configuration 
      {
          for (int nn = 0; nn < m_slots.size(); nn++)
	  {
              if (m_custom.count(nn))
                  m_locations.Add ( wxRect ( vsz(ww, m_custom[nn].GetX()), 
                                             vsz(hh, m_custom[nn].GetY()),
                                             vsz(ww, m_custom[nn].GetWidth())-FMARGIN, 
                                             vsz(hh, m_custom[nn].GetHeight())-FMARGIN ) );
	  }
      }
      break;
    case 0: // 0,1 full screen  --    X,    Y,         width,  height          
    case 1:
      {
	m_locations.Add ( wxRect ( vsz(ww,m_lcr[0].GetX()), vsz(hh,m_lcr[0].GetY()),
				   vsz(ww,m_lcr[0].GetWidth()), vsz(hh,m_lcr[0].GetHeight()) ) );
      }
      break;
    case 2: 
      {
	m_locations.Add ( wxRect ( vsz(ww,m_lcr[0].GetX()), vsz(hh,m_lcr[0].GetY()),
				   vsz(ww,m_lcr[0].GetWidth())-FMARGIN, vsz(hh,m_lcr[0].GetHeight()) ) );
	m_locations.Add ( wxRect ( vsz(ww,m_lcr[1].GetX()), vsz(hh,m_lcr[1].GetY()),
				   vsz(ww,m_lcr[1].GetWidth() ), vsz(hh,m_lcr[1].GetHeight() ) ) );
      }
      break;  
    case 3:  
      {
	m_locations.Add ( wxRect ( vsz(ww,m_lcr[0].GetX()), vsz(hh,m_lcr[0].GetY()),
				   vsz(ww,m_lcr[0].GetWidth())-FMARGIN, vsz(hh,m_lcr[0].GetHeight())-FMARGIN ) );
	m_locations.Add ( wxRect ( vsz(ww,m_lcr[1].GetX()), vsz(hh,m_lcr[1].GetY()),
				   vsz(ww,m_lcr[1].GetWidth() ), vsz(hh,m_lcr[1].GetHeight())-FMARGIN ) );
	m_locations.Add ( wxRect ( vsz(ww,m_lcr[2].GetX()), vsz(hh,m_lcr[2].GetY()),
				   vsz(ww,m_lcr[2].GetWidth() ), vsz(hh,m_lcr[2].GetHeight() ) ) );
        }
      break; 
    case 4:  
      {
	m_locations.Add ( wxRect ( vsz(ww,m_lcr[0].GetX()), vsz(hh,m_lcr[0].GetY()),
				   vsz(ww,m_lcr[0].GetWidth())-FMARGIN, vsz(hh,m_lcr[0].GetHeight())-FMARGIN ) );
	m_locations.Add ( wxRect ( vsz(ww,m_lcr[1].GetX()), vsz(hh,m_lcr[1].GetY()),
				   vsz(ww,m_lcr[1].GetWidth() ), vsz(hh,m_lcr[1].GetHeight() ) -FMARGIN) );
	m_locations.Add ( wxRect ( vsz(ww,m_lcr[2].GetX()), vsz(hh,m_lcr[2].GetY()),
				   vsz(ww,m_lcr[2].GetWidth())-FMARGIN, vsz(hh,m_lcr[2].GetHeight() ) ) );
	m_locations.Add ( wxRect ( vsz(ww,m_lcr[3].GetX()), vsz(hh,m_lcr[3].GetY()),
				   vsz(ww,m_lcr[3].GetWidth() ), vsz(hh,m_lcr[3].GetHeight() ) ) );
       }
      break; 
    case 5: 
      { 
	m_locations.Add ( wxRect ( vsz(ww,m_lcr[0].GetX()), vsz(hh,m_lcr[0].GetY()),
				   vsz(ww,m_lcr[0].GetWidth())-FMARGIN, vsz(hh,m_lcr[0].GetHeight())-FMARGIN ) );
	m_locations.Add ( wxRect ( vsz(ww,m_lcr[1].GetX()), vsz(hh,m_lcr[1].GetY()),
				   vsz(ww,m_lcr[1].GetWidth())-FMARGIN, vsz(hh,m_lcr[1].GetHeight())-FMARGIN ) );
	m_locations.Add ( wxRect ( vsz(ww,m_lcr[2].GetX()), vsz(hh,m_lcr[2].GetY()),
				   vsz(ww,m_lcr[2].GetWidth())-FMARGIN, vsz(hh,m_lcr[2].GetHeight() ) ) );
	m_locations.Add ( wxRect ( vsz(ww,m_lcr[3].GetX()), vsz(hh,m_lcr[3].GetY()),
				   vsz(ww,m_lcr[3].GetWidth()), vsz(hh,m_lcr[3].GetHeight() ) ) );
	m_locations.Add ( wxRect ( vsz(ww,m_lcr[4].GetX()), vsz(hh,m_lcr[4].GetY()),
				   vsz(ww,m_lcr[4].GetWidth()), vsz(hh,m_lcr[4].GetHeight())-FMARGIN ) );
       }
      break;  
    case 6:  
      {
	m_locations.Add ( wxRect ( vsz(ww,m_lcr[0].GetX()), vsz(hh,m_lcr[0].GetY()),
				   vsz(ww,m_lcr[0].GetWidth())-FMARGIN, vsz(hh,m_lcr[0].GetHeight())-FMARGIN ) );
	m_locations.Add ( wxRect ( vsz(ww,m_lcr[1].GetX()), vsz(hh,m_lcr[1].GetY()),
				   vsz(ww,m_lcr[1].GetWidth())-FMARGIN, vsz(hh,m_lcr[1].GetHeight())-FMARGIN ) );
	m_locations.Add ( wxRect ( vsz(ww,m_lcr[2].GetX()), vsz(hh,m_lcr[2].GetY()),
				   vsz(ww,m_lcr[2].GetWidth())-FMARGIN, vsz(hh,m_lcr[2].GetHeight() ) ) );
	m_locations.Add ( wxRect ( vsz(ww,m_lcr[3].GetX()), vsz(hh,m_lcr[3].GetY()),
				   vsz(ww,m_lcr[3].GetWidth())-FMARGIN, vsz(hh,m_lcr[3].GetHeight() ) ) );
	m_locations.Add ( wxRect ( vsz(ww,m_lcr[4].GetX()), vsz(hh,m_lcr[4].GetY()),
				   vsz(ww,m_lcr[4].GetWidth()), vsz(hh,m_lcr[4].GetHeight())-FMARGIN ) );
 	m_locations.Add ( wxRect ( vsz(ww,m_lcr[5].GetX()), vsz(hh,m_lcr[5].GetY()),
				   vsz(ww,m_lcr[5].GetWidth()), vsz(hh,m_lcr[5].GetHeight() ) ) );
      }
      break;
    case 7: 
      { 
	m_locations.Add ( wxRect ( vsz(ww,m_lcr[0].GetX()), vsz(hh,m_lcr[0].GetY()),
				   vsz(ww,m_lcr[0].GetWidth())-FMARGIN, vsz(hh,m_lcr[0].GetHeight())-FMARGIN ) );
	m_locations.Add ( wxRect ( vsz(ww,m_lcr[1].GetX()), vsz(hh,m_lcr[1].GetY()),
				   vsz(ww,m_lcr[1].GetWidth())-FMARGIN, vsz(hh,m_lcr[1].GetHeight())-FMARGIN ) );
	m_locations.Add ( wxRect ( vsz(ww,m_lcr[2].GetX()), vsz(hh,m_lcr[2].GetY()),
				   vsz(ww,m_lcr[2].GetWidth())-FMARGIN, vsz(hh,m_lcr[2].GetHeight())-FMARGIN ) );
	m_locations.Add ( wxRect ( vsz(ww,m_lcr[3].GetX()), vsz(hh,m_lcr[3].GetY()),
				   vsz(ww,m_lcr[3].GetWidth())-FMARGIN, vsz(hh,m_lcr[3].GetHeight())-FMARGIN ) );
	m_locations.Add ( wxRect ( vsz(ww,m_lcr[4].GetX()), vsz(hh,m_lcr[4].GetY()),
				   vsz(ww,m_lcr[4].GetWidth()), vsz(hh,m_lcr[4].GetHeight())-FMARGIN ) );
 	m_locations.Add ( wxRect ( vsz(ww,m_lcr[5].GetX()), vsz(hh,m_lcr[5].GetY()),
				   vsz(ww,m_lcr[5].GetWidth()), vsz(hh,m_lcr[5].GetHeight())-FMARGIN ) );
 	m_locations.Add ( wxRect ( vsz(ww,m_lcr[6].GetX()), vsz(hh,m_lcr[6].GetY()),
				   vsz(ww,m_lcr[6].GetWidth()), vsz(hh,m_lcr[6].GetHeight()) ) );
      }
      break;
    case 8: 
      { 
	m_locations.Add ( wxRect ( vsz(ww,m_lcr[0].GetX()), vsz(hh,m_lcr[0].GetY()),
				   vsz(ww,m_lcr[0].GetWidth())-FMARGIN, vsz(hh,m_lcr[0].GetHeight())-FMARGIN ) );
	m_locations.Add ( wxRect ( vsz(ww,m_lcr[1].GetX()), vsz(hh,m_lcr[1].GetY()),
				   vsz(ww,m_lcr[1].GetWidth())-FMARGIN, vsz(hh,m_lcr[1].GetHeight())-FMARGIN ) );
	m_locations.Add ( wxRect ( vsz(ww,m_lcr[2].GetX()), vsz(hh,m_lcr[2].GetY()),
				   vsz(ww,m_lcr[2].GetWidth())-FMARGIN, vsz(hh,m_lcr[2].GetHeight())-FMARGIN ) );
	m_locations.Add ( wxRect ( vsz(ww,m_lcr[3].GetX()), vsz(hh,m_lcr[3].GetY()),
				   vsz(ww,m_lcr[3].GetWidth())-FMARGIN, vsz(hh,m_lcr[3].GetHeight())-FMARGIN ) );
	m_locations.Add ( wxRect ( vsz(ww,m_lcr[4].GetX()), vsz(hh,m_lcr[4].GetY()),
				   vsz(ww,m_lcr[4].GetWidth()), vsz(hh,m_lcr[4].GetHeight())-FMARGIN ) );
 	m_locations.Add ( wxRect ( vsz(ww,m_lcr[5].GetX()), vsz(hh,m_lcr[5].GetY()),
				   vsz(ww,m_lcr[5].GetWidth()), vsz(hh,m_lcr[5].GetHeight())-FMARGIN ) );
 	m_locations.Add ( wxRect ( vsz(ww,m_lcr[6].GetX()), vsz(hh,m_lcr[6].GetY()),
				   vsz(ww,m_lcr[6].GetWidth())-FMARGIN, vsz(hh,m_lcr[6].GetHeight()) ) );
 	m_locations.Add ( wxRect ( vsz(ww,m_lcr[7].GetX()), vsz(hh,m_lcr[7].GetY()),
				   vsz(ww,m_lcr[7].GetWidth()), vsz(hh,m_lcr[7].GetHeight()) ) );
       }
      break;
    default : 
    case 9: 
      { 
	m_locations.Add ( wxRect ( vsz(ww,m_lcr[0].GetX()), vsz(hh,m_lcr[0].GetY()),
				   vsz(ww,m_lcr[0].GetWidth())-FMARGIN, vsz(hh,m_lcr[0].GetHeight())-FMARGIN ) );
	m_locations.Add ( wxRect ( vsz(ww,m_lcr[1].GetX()), vsz(hh,m_lcr[1].GetY()),
				   vsz(ww,m_lcr[1].GetWidth())-FMARGIN, vsz(hh,m_lcr[1].GetHeight())-FMARGIN ) );
	m_locations.Add ( wxRect ( vsz(ww,m_lcr[2].GetX()), vsz(hh,m_lcr[2].GetY()),
				   vsz(ww,m_lcr[2].GetWidth())-FMARGIN, vsz(hh,m_lcr[2].GetHeight())-FMARGIN ) );
	m_locations.Add ( wxRect ( vsz(ww,m_lcr[3].GetX()), vsz(hh,m_lcr[3].GetY()),
				   vsz(ww,m_lcr[3].GetWidth())-FMARGIN, vsz(hh,m_lcr[3].GetHeight())-FMARGIN ) );
	m_locations.Add ( wxRect ( vsz(ww,m_lcr[4].GetX()), vsz(hh,m_lcr[4].GetY()),
				   vsz(ww,m_lcr[4].GetWidth()), vsz(hh,m_lcr[4].GetHeight())-FMARGIN ) );
 	m_locations.Add ( wxRect ( vsz(ww,m_lcr[5].GetX()), vsz(hh,m_lcr[5].GetY()),
				   vsz(ww,m_lcr[5].GetWidth()), vsz(hh,m_lcr[5].GetHeight())-FMARGIN ) );
 	m_locations.Add ( wxRect ( vsz(ww,m_lcr[6].GetX()), vsz(hh,m_lcr[6].GetY()),
				   vsz(ww,m_lcr[6].GetWidth())-FMARGIN, vsz(hh,m_lcr[6].GetHeight()) ) );
 	m_locations.Add ( wxRect ( vsz(ww,m_lcr[7].GetX()), vsz(hh,m_lcr[7].GetY()),
				   vsz(ww,m_lcr[7].GetWidth())-FMARGIN, vsz(hh,m_lcr[7].GetHeight()) ) );
 	m_locations.Add ( wxRect ( vsz(ww,m_lcr[8].GetX()), vsz(hh,m_lcr[8].GetY()),
				   vsz(ww,m_lcr[8].GetWidth()), vsz(hh,m_lcr[8].GetHeight()) ) );
       }
      break;
    }
  if ( update ) Refresh();
}

void flexiDesktop::layoutLocations()  // do layout of number of visible pictures, unhide them
{ 
//   wxLogMessage( wxT("flexiDesktop::layoutLocations() %X locations=%d, fullscreen=%d slots=%d"),
// 		this,	m_locations.GetCount(), getFullScreen(), m_slots.size() ); 
  int nn=0;
  if ( getFullScreen() > -1 )
    {
       if (getFullScreen() < m_slots.size() && m_slots[getFullScreen()] ) 
	{
	  m_slots[getFullScreen()]->SetSize( m_locations[0].GetWidth(), m_locations[0].GetHeight() );
	  m_slots[getFullScreen()]->GetSizer()->Layout();
	  m_slots[getFullScreen()]->Move( m_locations[0].GetX(), m_locations[0].GetY() );
	  m_slots[getFullScreen()]->Show(true); 
	  m_slots[getFullScreen()]->Refresh();
	}
      return;
    }
  
  for ( nn=0; nn<m_slots.size(); nn++)
    { 
      if ( !m_slots.empty() 
	   && m_slots[nn] 
	   && m_slots[nn]->GetPTObject() 
 	   && nn < m_locations.GetCount() )
	{
	  m_slots[nn]->SetSize( m_locations[nn].GetWidth(), m_locations[nn].GetHeight() );
	  m_slots[nn]->GetSizer()->Layout(); // try this
	  m_slots[nn]->Move( m_locations[nn].GetX(), m_locations[nn].GetY() ); // move the flexiPanels
	  m_slots[nn]->Show(true);      // unhide the bm buttons
	  m_slots[nn]->Refresh();       // refresh flexiPanels
	}
    }
}

/// Sizes the visible window to this window
void flexiDesktop::OnSize(wxSizeEvent &event)
{
  prepareLocations ( false );
  layoutLocations();
  event.Skip();
}


int bigger ( int v1, int v2 )
{
  if(v1==-1) return v2;
  if(v2==-1) return v1;
  return v1 > v2 ? v1 : v2;
}

int smaller ( int v1, int v2 )
{
  if(v1==-1) return v2;
  if(v2==-1) return v1;
  return v1 < v2 ? v1 : v2;
}

int limited ( int low, int high, int value )
{
  if ( value < low ) return low;
  if ( value > high ) return high;
  return value;
}

int cx1=-1, cy1=-1, cx2=-1, cy2=-1;     // current positions
int lx1=-1, ly1=-1, lx2=-1, ly2=-1;     // limit positions
int oa =0, ox=-1, oy=-1, ow=-1, oh=-1;  // motion tracking
  
void flexiDesktop::OnMouse( wxMouseEvent &event )
{
// wxLogMessage( wxT("flexiDesktop::OnMouse() mouse at %d,%d"), event.GetPosition().x, event.GetPosition().y );

IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);   // disable feature for now. 6/20/2011 VG
if ( frame->GetClientMessageDebug() & 0x100 ) // 257
{
      
  // do a hit test on locations on x 4 locations +- FMARGIN 
  int hit1=-1, hit2=-1, hit3=-1, hit4=-1;
  int nn=0;
  for ( nn=0; nn<m_locations.GetCount(); nn++)
    {
      if ( m_locations[nn].Contains ( event.GetPosition().x-FMARGIN, event.GetPosition().y-FMARGIN ) ) hit1 = nn;
      if ( m_locations[nn].Contains ( event.GetPosition().x-FMARGIN, event.GetPosition().y+FMARGIN ) ) hit2 = nn;
      if ( m_locations[nn].Contains ( event.GetPosition().x+FMARGIN, event.GetPosition().y-FMARGIN ) ) hit3 = nn;
      if ( m_locations[nn].Contains ( event.GetPosition().x+FMARGIN, event.GetPosition().y+FMARGIN ) ) hit4 = nn;
    }
  
  if ( event.ButtonDown( wxMOUSE_BTN_LEFT ) ) // start a resize procedure
    {
      wxSize sz = GetSize(); 
      // if ( event.GetPosition().y+FMARGIN > sz.GetWidth() 
      // ||  event.GetPosition().x+FMARGIN > sz.GetHeight() ) return; // dont handle these cases
      
      cx1=-1; cy1=-1; cx2=-1; cy2=-1; // current positions
      lx1=-1; ly1=-1; lx2=-1; ly2=-1; // current limits
      oa=0; ox=-1; oy=-1; ow=-1; oh=-1; // operational values
      
      int num = 0;
      if ( hit1 > -1 ) // decompile what went on...
	{
	  int where = 0; // get distances from mouse
	  int lx = abs ( (event.GetPosition().x-FMARGIN) - m_locations[hit1].GetLeft() );  
	  int rx = abs ( (event.GetPosition().x-FMARGIN) - m_locations[hit1].GetRight() );
	  int ty = abs ( (event.GetPosition().y-FMARGIN) - m_locations[hit1].GetTop() );
	  int by = abs ( (event.GetPosition().y-FMARGIN) - m_locations[hit1].GetBottom() );
	  if( lx <= FMARGIN+FMARGIN) where += VLEFT; // left bit
	  if( rx <= FMARGIN+FMARGIN) where += VRIGT; // right bit
	  if( ty <= FMARGIN+FMARGIN) where += VTOPP; // top bit
	  if( by <= FMARGIN+FMARGIN) where += VBOTM; // bottom bit
	  oa |= where;
	  if ( where & VLEFT ) // left
	    {
	      cx1 = smaller( cx1, m_locations[hit1].GetLeft());
	      cy1 = 0; //cy1 = smaller( cy1, m_locations[hit1].GetTop());
	      cx2 = bigger( cx2, m_locations[hit1].GetLeft());
	      cy2 = sz.GetHeight(); //cy2 = bigger( cy2, m_locations[hit1].GetBottom());
	      // the limit lx1 is the right side
	      lx2 = bigger( lx2, m_locations[hit1].GetRight());
	      ly1 = smaller( ly1, m_locations[hit1].GetTop());
	      ly2 = bigger( ly1, m_locations[hit1].GetBottom());
 	    }
	  else if (where & VRIGT ) // right
	    {
	      cx1 = smaller( cx1, m_locations[hit1].GetRight());
	      cy1 = 0; //cy1 = smaller( cy1, m_locations[hit1].GetTop());
	      cx2 = bigger( cx2, m_locations[hit1].GetRight());
	      cy2 = sz.GetHeight(); //cy2 = bigger( cy2, m_locations[hit1].GetBottom());
	      // the limit lx2 is the left side
	      lx1 = smaller( lx1, m_locations[hit1].GetLeft());
	      ly1 = smaller( ly1, m_locations[hit1].GetTop());
	      ly2 = bigger( ly1, m_locations[hit1].GetBottom());
 	    }
	  else if (where & VTOPP ) // top
	    {
	      cx1 = 0; //cx1 = smaller( cx1, m_locations[hit1].GetLeft());
	      cy1 = smaller( cy1, m_locations[hit1].GetTop());
	      cx2 = sz.GetWidth(); //cx2 = bigger( cx2, m_locations[hit1].GetRight());
	      cy2 = bigger( cy2, m_locations[hit1].GetTop());
	      // the limit ly2 is the bottom side
 	      lx1 = smaller( lx1, m_locations[hit1].GetLeft());
	      lx2 = bigger( lx2, m_locations[hit1].GetRight());
	      ly2 = bigger( ly2, m_locations[hit1].GetBottom());
 	    }
	  else if ( where & VBOTM ) // bottom
	    {
	      cx1 = 0; //cx1 = smaller(cx1, m_locations[hit1].GetLeft());
	      cy1 = smaller(cy1, m_locations[hit1].GetBottom());
	      cx2 = sz.GetWidth(); //cx2 = bigger(cx2, m_locations[hit1].GetRight());
	      cy2 = bigger(cy2, m_locations[hit1].GetBottom());
	      // the limit ly1 is the top side
 	      lx1 = smaller( lx1, m_locations[hit1].GetLeft());
	      lx2 = bigger( lx2, m_locations[hit1].GetRight());
 	      ly2 = bigger( ly2, m_locations[hit1].GetBottom());
 	    }
	  num++;
	}
      if ( hit2 > -1 ) 
	{
	  int where = 0; // get distances from mouse
	  int lx = abs ( (event.GetPosition().x-FMARGIN ) - m_locations[hit2].GetLeft() );  
	  int rx = abs ( (event.GetPosition().x-FMARGIN ) - m_locations[hit2].GetRight() );
	  int ty = abs ( (event.GetPosition().y-FMARGIN ) - m_locations[hit2].GetTop() );
	  int by = abs ( (event.GetPosition().y-FMARGIN ) - m_locations[hit2].GetBottom() );
	  if( lx <= FMARGIN+FMARGIN) where += 0x01; // left bit
	  if( rx <= FMARGIN+FMARGIN) where += 0x02; // right bit
	  if( ty <= FMARGIN+FMARGIN) where += 0x04; // top bit
	  if( by <= FMARGIN+FMARGIN) where += 0x08; // bottom bit
	  oa |= where;

	  if ( where & VLEFT ) // left
	    {
	      cx1 = smaller( cx1, m_locations[hit2].GetLeft());
	      cy1 = 0; //cy1 = smaller( cy1, m_locations[hit2].GetTop());
	      cx2 = bigger( cx2, m_locations[hit2].GetLeft());
	      cy2 = sz.GetHeight(); //cy2 = bigger( cy2, m_locations[hit2].GetBottom());
	      // the limit lx1 is the right side
	      lx2 = bigger( lx2, m_locations[hit2].GetRight());
	      ly1 = smaller( ly1, m_locations[hit2].GetTop());
	      ly2 = bigger( ly1, m_locations[hit2].GetBottom());
 	    }
	  else if (where & VRIGT ) // right
	    {
	      cx1 = smaller( cx1, m_locations[hit2].GetRight());
	      cy1 = 0; //cy1 = smaller( cy1, m_locations[hit2].GetTop());
	      cx2 = bigger( cx2, m_locations[hit2].GetRight());
	      cy2 = sz.GetHeight(); //cy2 = bigger( cy2, m_locations[hit2].GetBottom());
	      // the limit lx2 is the left side
	      lx1 = smaller( lx1, m_locations[hit2].GetLeft());
	      ly1 = smaller( ly1, m_locations[hit2].GetTop());
	      ly2 = bigger( ly1, m_locations[hit2].GetBottom());
 	    }
	  else if (where & VTOPP ) // top
	    {
	      cx1 = 0; //cx1 = smaller( cx1, m_locations[hit2].GetLeft());
	      cy1 = smaller( cy1, m_locations[hit2].GetTop());
	      cx2 = sz.GetWidth(); //cx2 = bigger( cx2, m_locations[hit2].GetRight());
	      cy2 = bigger( cy2, m_locations[hit2].GetTop());
	      // the limit ly2 is the bottom side
 	      lx1 = smaller( lx1, m_locations[hit2].GetLeft());
	      lx2 = bigger( lx2, m_locations[hit2].GetRight());
	      ly2 = bigger( ly2, m_locations[hit2].GetBottom());
 	    }
	  else if ( where & VBOTM ) // bottom
	    {
	      cx1 = 0; //cx1 = smaller(cx1, m_locations[hit2].GetLeft());
	      cy1 = smaller(cy1, m_locations[hit2].GetBottom());
	      cx2 = sz.GetWidth(); //cx2 = bigger(cx2, m_locations[hit2].GetRight());
	      cy2 = bigger(cy2, m_locations[hit2].GetBottom());
	      // the limit ly1 is the top side
 	      lx1 = smaller( lx1, m_locations[hit2].GetLeft());
	      lx2 = bigger( lx2, m_locations[hit2].GetRight());
 	      ly2 = bigger( ly2, m_locations[hit2].GetBottom());
 	    }
	  num++; 
 	}
      if ( hit3 > -1 ) 
	{
	  int where = 0; // get distances from mouse
	  int lx = abs ( (event.GetPosition().x+FMARGIN ) - m_locations[hit3].GetLeft() );  
	  int rx = abs ( (event.GetPosition().x+FMARGIN ) - m_locations[hit3].GetRight() );
	  int ty = abs ( (event.GetPosition().y-FMARGIN ) - m_locations[hit3].GetTop() );
	  int by = abs ( (event.GetPosition().y-FMARGIN ) - m_locations[hit3].GetBottom() );
	  if( lx <= FMARGIN+FMARGIN) where += 0x01; // left bit
	  if( rx <= FMARGIN+FMARGIN) where += 0x02; // right bit
	  if( ty <= FMARGIN+FMARGIN) where += 0x04; // top bit
	  if( by <= FMARGIN+FMARGIN) where += 0x08; // bottom bit
	  oa |= where;
	  if ( where & VLEFT ) // left
	    {
	      cx1 = smaller( cx1, m_locations[hit3].GetLeft());
	      cy1 = 0; //cy1 = smaller( cy1, m_locations[hit3].GetTop());
	      cx2 = bigger( cx2, m_locations[hit3].GetLeft());
	      cy2 = sz.GetHeight(); //cy2 = bigger( cy2, m_locations[hit3].GetBottom());
	      // the limit lx1 is the right side
	      lx2 = bigger( lx2, m_locations[hit3].GetRight());
	      ly1 = smaller( ly1, m_locations[hit3].GetTop());
	      ly2 = bigger( ly1, m_locations[hit3].GetBottom());
 	    }
	  else if (where & VRIGT ) // right
	    {
	      cx1 = smaller( cx1, m_locations[hit3].GetRight());
	      cy1 = 0; //cy1 = smaller( cy1, m_locations[hit3].GetTop());
	      cx2 = bigger( cx2, m_locations[hit3].GetRight());
	      cy2 = sz.GetHeight(); //cy2 = bigger( cy2, m_locations[hit3].GetBottom());
	      // the limit lx2 is the left side
	      lx1 = smaller( lx1, m_locations[hit3].GetLeft());
	      ly1 = smaller( ly1, m_locations[hit3].GetTop());
	      ly2 = bigger( ly1, m_locations[hit3].GetBottom());
 	    }
	  else if (where & VTOPP ) // top
	    {
	      cx1 = 0; //cx1 = smaller( cx1, m_locations[hit3].GetLeft());
	      cy1 = smaller( cy1, m_locations[hit3].GetTop());
	      cx2 = sz.GetWidth(); //cx2 = bigger( cx2, m_locations[hit3].GetRight());
	      cy2 = bigger( cy2, m_locations[hit3].GetTop());
	      // the limit ly2 is the bottom side
 	      lx1 = smaller( lx1, m_locations[hit3].GetLeft());
	      lx2 = bigger( lx2, m_locations[hit3].GetRight());
	      ly2 = bigger( ly2, m_locations[hit3].GetBottom());
 	    }
	  else if ( where & VBOTM ) // bottom
	    {
	      cx1 = 0; //cx1 = smaller(cx1, m_locations[hit3].GetLeft());
	      cy1 = smaller(cy1, m_locations[hit3].GetBottom());
	      cx2 = sz.GetWidth(); //cx2 = bigger(cx2, m_locations[hit3].GetRight());
	      cy2 = bigger(cy2, m_locations[hit3].GetBottom());
	      // the limit ly1 is the top side
 	      lx1 = smaller( lx1, m_locations[hit3].GetLeft());
	      lx2 = bigger( lx2, m_locations[hit3].GetRight());
 	      ly2 = bigger( ly2, m_locations[hit3].GetBottom());
 	    }
	  num++; 
	}
      if ( hit4 > -1 )  
	{
	  int where = 0; // get distances from mouse
	  int lx = abs ( (event.GetPosition().x+FMARGIN ) - m_locations[hit4].GetLeft() );  
	  int rx = abs ( (event.GetPosition().x+FMARGIN ) - m_locations[hit4].GetRight() );
	  int ty = abs ( (event.GetPosition().y+FMARGIN ) - m_locations[hit4].GetTop() );
	  int by = abs ( (event.GetPosition().y+FMARGIN ) - m_locations[hit4].GetBottom() );
	  if( lx <= FMARGIN+FMARGIN) where += 0x01; // left bit
	  if( rx <= FMARGIN+FMARGIN) where += 0x02; // right bit
	  if( ty <= FMARGIN+FMARGIN) where += 0x04; // top bit
	  if( by <= FMARGIN+FMARGIN) where += 0x08; // bottom bit
	  oa |= where;
	  if ( where & VLEFT ) // left
	    {
	      cx1 = smaller( cx1, m_locations[hit4].GetLeft());
	      cy1 = 0;  //cy1 = smaller( cy1, m_locations[hit4].GetTop());
	      cx2 = bigger( cx2, m_locations[hit4].GetLeft());
	      cy2 = sz.GetHeight(); //cy2 = bigger( cy2, m_locations[hit4].GetBottom());
	      // the limit lx1 is the right side
	      lx2 = bigger( lx2, m_locations[hit4].GetRight());
	      ly1 = smaller( ly1, m_locations[hit4].GetTop());
	      ly2 = bigger( ly1, m_locations[hit4].GetBottom());
 	    }
	  else if (where & VRIGT ) // right
	    {
	      cx1 = smaller( cx1, m_locations[hit4].GetRight());
	      cy1 = 0; //cy1 = smaller( cy1, m_locations[hit4].GetTop());
	      cx2 = bigger( cx2, m_locations[hit4].GetRight());
	      cy2 = sz.GetHeight(); //cy2 = bigger( cy2, m_locations[hit4].GetBottom());
	      // the limit lx2 is the left side
	      lx1 = smaller( lx1, m_locations[hit4].GetLeft());
	      ly1 = smaller( ly1, m_locations[hit4].GetTop());
	      ly2 = bigger( ly1, m_locations[hit4].GetBottom());
 	    }
	  else if (where & VTOPP ) // top
	    {
	      cx1 = 0; //cx1 = smaller( cx1, m_locations[hit4].GetLeft());
	      cy1 = smaller( cy1, m_locations[hit4].GetTop());
	      cx2 = sz.GetWidth(); //cx2 = bigger( cx2, m_locations[hit4].GetRight());
	      cy2 = bigger( cy2, m_locations[hit4].GetTop());
	      // the limit ly2 is the bottom side
 	      lx1 = smaller( lx1, m_locations[hit4].GetLeft());
	      lx2 = bigger( lx2, m_locations[hit4].GetRight());
	      ly2 = bigger( ly2, m_locations[hit4].GetBottom());
 	    }
	  else if ( where & VBOTM ) // bottom
	    {
	      cx1 = 0; //cx1 = smaller(cx1, m_locations[hit4].GetLeft());
	      cy1 = smaller(cy1, m_locations[hit4].GetBottom());
	      cx2 = sz.GetWidth(); //cx2 = bigger(cx2, m_locations[hit4].GetRight());
	      cy2 = bigger(cy2, m_locations[hit4].GetBottom());
	      // the limit ly1 is the top side
 	      lx1 = smaller( lx1, m_locations[hit4].GetLeft());
	      lx2 = bigger( lx2, m_locations[hit4].GetRight());
 	      ly2 = bigger( ly2, m_locations[hit4].GetBottom());
 	    }
	  num++; 
	}

      if ( oa > 0 )
	{
	  wxPoint pt = GetScreenPosition(); 
	  wxScreenDC dc; // wxClientDC, wxWindowDC dc; wxScreenDC does work, but have to add client offset
	  dc.SetBrush( *wxWHITE );
	  dc.SetPen(*wxWHITE_PEN);
	  dc.SetLogicalFunction(wxXOR);
	  
	  ow = cx2-cx1;
	  oh = cy2-cy1;
      
	  if ( (oa & VLEFT) || (oa & VRIGT) )  // the sash should move "L" or  "R"
	    {
	      ox = limited( lx1, lx2, event.GetPosition().x );
	      oy = ly1; 
	      // dc.DrawRectangle( ox+pt.x, oy+pt.y, ow, oh );
	      dc.DrawRectangle( ox+pt.x, pt.y, MARGIN+MARGIN, sz.GetHeight() );  
	    }
	  else if ( (oa & VTOPP) || (oa & VBOTM) ) //the sash should move "T" or "B
	    {
	      ox = lx1;
	      oy = limited( ly1, ly2, event.GetPosition().y );
	      //  dc.DrawRectangle( ox+pt.x, oy+pt.y,  ow, oh );
	      dc.DrawRectangle(  pt.x, oy+pt.y, sz.GetWidth(), MARGIN+MARGIN ); 
	    }
	  ::wxSetCursor ( wxCursor (wxCURSOR_SIZING));
	}       
    }
  else if ( event.Dragging() ) //we have a live one...
    {
      if ( oa > 0 )
	{
	  wxSize sz = GetSize(); 
 	  wxPoint pt = GetScreenPosition(); 
	  wxScreenDC dc;
	  dc.SetBrush( *wxWHITE );
	  dc.SetPen(*wxWHITE_PEN);
	  dc.SetLogicalFunction(wxXOR);
 	  
	  // calc new ox,oy based on limits and draw
	  if ( (oa & VLEFT) || (oa & VRIGT) )  // the sash should move "LR"
	    {
	      dc.DrawRectangle( ox+pt.x, pt.y, MARGIN+MARGIN, sz.GetHeight() ); // draw old to erase it
	      ox = limited( lx1, lx2, event.GetPosition().x );
	      oy = ly1; 
	      dc.DrawRectangle( ox+pt.x, pt.y, MARGIN+MARGIN, sz.GetHeight () );  //ow, oh);
	    }
 	  else if ( (oa & VTOPP) || (oa & VBOTM) ) //the sash should move "TB"
	    {
	      dc.DrawRectangle( pt.x, oy+pt.y, sz.GetWidth(), MARGIN+MARGIN ); // draw old to erase it
	      ox = lx1;
	      oy = limited( ly1, ly2, event.GetPosition().y );
	      dc.DrawRectangle( pt.x, oy+pt.y, sz.GetWidth(), MARGIN+MARGIN ) ; // ow, oh);
	    }
 	}
    }
  else if ( event.ButtonUp( wxMOUSE_BTN_LEFT ) ) // end resize procedure
    {
      if ( oa > 0 )
	{
	  wxSize sz = GetSize(); 
	  wxPoint pt = GetScreenPosition(); 
	  wxScreenDC dc;
	  dc.SetBrush( *wxWHITE );
	  dc.SetPen(*wxWHITE_PEN);
	  dc.SetLogicalFunction(wxXOR); // erase the last
	  // draw xor ox,oy rect
	  if ( (oa & VLEFT) || (oa & VRIGT) )  // the sash should move "LR"
	    {
	      dc.DrawRectangle( ox+pt.x, pt.y, MARGIN+MARGIN, sz.GetHeight() ); // draw old to erase it
 	    }
 	  else if ( (oa & VTOPP) || (oa & VBOTM) ) //the sash should move "TB"
	    {
	      dc.DrawRectangle( pt.x, oy+pt.y, sz.GetWidth(), MARGIN+MARGIN ); // draw old to erase it
 	    }
	}

      ::wxSetCursor (wxNullCursor );

      SetCursor( wxNullCursor ); // reset cursor

      wxSize sz = GetSize();  //how big this thing is

      // calculate the current position in terms of percentage
      float newwf = (float)event.GetPosition().x / (float)sz.GetWidth();
      float newhf = (float)event.GetPosition().y / (float)sz.GetHeight();     
      int newpixel = 0;

      // do the math to insert new values into m_locations[n1,n2]
      if ( (oa & VLEFT) || (oa & VRIGT) )  // moved LR
	{
	  newpixel = (int)( (float)sz.GetWidth() * newwf );
	  // walk thru m_locations looking for the old value on the LR axis
	  // and fix the appropiate rectangles. FYI the wxRect can seek side
	  // values, but doesnt have one call that will be able to fix them.
	  // the R sides need to include the MARGIN so we can resize them
	  // then do a layoutLocations() to have the changes take effect.
 	  
 	  for ( nn=0; nn<m_locations.GetCount(); nn++)
	    {
	      if ( m_locations[nn].GetLeft() == cx1 || m_locations[nn].GetLeft() == cx2 )
		{
		  // if we match L@cx2, then we need move the rect.x (new&cx1) and recompute the rect.width
		  if (newpixel > cx2) //we are shrinking the rect
		    {
		      int new_x = newpixel+MARGIN;
		      m_locations[nn].x = new_x;
		      int new_width = m_locations[nn].GetWidth() - (newpixel - cx2) - MARGIN;
		      m_locations[nn].width = new_width;
		    }
		  else  // we are growing the rect
		    {
		      int new_x = newpixel+MARGIN;
		      m_locations[nn].x = new_x;
		      int new_width = (cx2-newpixel) + m_locations[nn].GetWidth() - MARGIN;
		      m_locations[nn].width = new_width;
		    }
		}
	      if ( m_locations[nn].GetRight() == cx1 || m_locations[nn].GetRight() == cx2 )
		{
		  // if we match R@cx1, then we need move the rect.x (new&cx1+MARGIN) and recompute the rect.width
		  if (newpixel>cx1) // we are growing the rect
		    {		      
		      int new_width = m_locations[nn].GetWidth() + (newpixel - cx1) - MARGIN;
		      m_locations[nn].width = new_width;
		    }
		  else  //we are shrinking the rect  
		    {
		      int new_width = m_locations[nn].GetWidth() - (cx1 - newpixel) - MARGIN;
		      m_locations[nn].width = new_width;
		    }
		}
 	    }
  	}
      else if ( (oa & VTOPP) || (oa & VBOTM) ) // moved TB
	{
	  newpixel = (int)( (float)sz.GetHeight() * newhf);	  
 	  for ( nn=0; nn<m_locations.GetCount(); nn++)
	    {
	      if ( m_locations[nn].GetTop() == cy1 || m_locations[nn].GetTop() == cy2 )
		{
		  // if we match T, then we need move the rect.y and recompute the rect.height
		  if (newpixel > cx2) //we are shrinking the rect
		    {
		      int new_y = newpixel+MARGIN;
		      m_locations[nn].y = new_y;
		      int new_height = m_locations[nn].GetHeight() - (newpixel - cy2);
		      m_locations[nn].height = new_height- MARGIN;
		    }
		  else  // we are growing the rect
		    {
		      int new_y = newpixel+MARGIN;
		      m_locations[nn].y = new_y; 
		      int new_height = (cy2-newpixel) + m_locations[nn].GetHeight();
		      m_locations[nn].height = new_height - MARGIN;
		    }
		}
	      if (  m_locations[nn].GetBottom() == cy1 || m_locations[nn].GetBottom() == cy2 )
		{
		  // if we match B, then we need to recompute the rect.height
		  if (newpixel>cy1) // we are growing the rect
		    {		      
		      int new_height = m_locations[nn].GetHeight() + (newpixel - cy1) ;
		      m_locations[nn].height = new_height - MARGIN;
		    }
		  else  //we are shrinking the rect  
		    {
		      int new_height = m_locations[nn].GetHeight() - (cy1 - newpixel) ;
		      m_locations[nn].height = new_height - MARGIN;
		    }
		}
 	    }
   	}
      layoutLocations();
      
      oa = 0; // turn off the madness
      cx1=-1; cy1=-1;  cx2=-1; cy2=-1; // current positions
      lx1=-1; ly1=-1; lx2=-1; ly2=-1; // current limits
      ox=-1; oy=-1; ow=-1; oh=-1;
    }
  else if ( event.Moving() ) // change cursor over a resize area
    {
      if ( hit1 > -1 || hit2 > -1 || hit3 > -1 || hit4 > -1 || oa > 0 )
 	{
	  SetCursor( wxCursor(wxCURSOR_SIZING) );
 	}
      else
	{
	  SetCursor( wxNullCursor ); // reset cursor
	}
    }
}
  event.Skip();
}

void flexiDesktop::DebugDump ( const wxString &mess )
{
  wxLogMessage( wxT("flexiDesktop::DebugDump() 0x%tX full=%d  %s"), (uintptr_t)this, m_full_index, mess.c_str() );
  wxLogMessage( wxT("   m_ewview=0x%tX"), (uintptr_t)m_ewview );
  wxLogMessage( wxT("   cnum=%d full_index=%d,drag_slot=%d"), m_cnum, m_full_index, m_drag_slot);
  int nnx = 0;
  for ( nnx=0; nnx<m_slots.size(); nnx++)
    {
      if (m_slots[nnx])
	wxLogMessage( wxT("    m_slot[%d] = 0x%tX, obj=0x%tX, handle = %d `%s`"),
		      nnx, 
		      (uintptr_t)(m_slots[nnx]),
		      (uintptr_t)(m_slots[nnx]->GetPTObject()),
		      m_slots[nnx]->GetPTObject()?m_slots[nnx]->GetPTObject()->GetHandle() :-1,
		      m_slots[nnx]->GetPTObject()?m_slots[nnx]->GetPTObject()->GetName().c_str():"NULL" );
    }
  
  for ( nnx=0; nnx<m_locations.GetCount(); nnx++)
    {
      wxLogMessage( wxT("    m_locations[%d] %d,%d %dx%d"), 
		    nnx,
		    m_locations[nnx].x,
		    m_locations[nnx].y,
		    m_locations[nnx].width,
		    m_locations[nnx].height );
  }
  for ( map<int,wxRect>::iterator m_customIter = m_custom.begin(); m_customIter != m_custom.end(); m_customIter++)
    {
      wxLogMessage( wxT("    custom[%d] %d,%d %dx%d"),
		    nnx,
		    m_customIter->second.x,
		    m_customIter->second.y,
		    m_customIter->second.width,
		    m_customIter->second.height );
    } 
}

void flexiDesktop::rightClick(wxMouseEvent& event)
{
  wxPoint pos( event.GetPosition() );
  wxMenu menu;
  menu.Append( PLOT_POPUP3_1, "Rename Workspace..." );
   PopupMenu(&menu, pos.x, pos.y);
}

void flexiDesktop::ForwardBack( bool goforward )  
{ // find and forward ALL html controls this directive 
  int nn=0;
  for ( nn=0; nn<m_slots.size(); nn++)
    {
      if ( m_slots[nn] ) 
 	m_slots[nn]->ForwardBack(goforward);
    }
}


void flexiDesktop::OnCommand (wxCommandEvent &event )
{
  IdeApplication *app = (IdeApplication *)wxTheApp;
  IdePlotView *viewx = GetewView();
  IdePlotDocument *pdoc = (IdePlotDocument *)viewx->GetDocument();
	    
  switch ( event.GetId())
    {
    case PLOT_POPUP3_1: // Rename Workspace...
      {
	wxString wsname = "Untitled";
	workspace_proxy_object *hotws = app->GetHotWorkspace();
	if (hotws)
	  {
	  wsname = hotws->GetName();
	wxString newname = ::wxGetTextFromUser( "Rename Workspace",
						"Enter new name",
						wsname,
						this,
						wxDefaultCoord, 
						wxDefaultCoord, 
						true);
	if (!newname.IsEmpty())
	  {
 	    if (pdoc && hotws )
	      {
		pdoc->RenameWorkspace( hotws->GetHandle(), newname );
		  }
	      }
	  }
      }
      break;
     }
}























// =========================================================
//
// flexiNotebook 
//
// =========================================================

flexiNotebook::flexiNotebook( IdePlotView *vw, wxWindow* parent ) 
  : wxFlatNotebook( parent, wxID_ANY, wxDefaultPosition, wxDefaultSize,
		    wxFNB_BOTTOM | wxFNB_VC8 | wxFNB_SMART_TABS | wxFNB_X_ON_TAB | 
		    wxFNB_MOUSE_MIDDLE_CLOSES_TABS | wxFNB_NODRAG ,
		    wxT("flexiNotebook")),
    m_ewview(vw),   // pointer to the host ewView 
    m_wspanel(NULL),// pointer to parent container
    m_objtrans(0)
{
  ComposeFromObject(); // sync up to objects in app...

  // Define M3 tab menu
  wxMenu *mymenu = new wxMenu;
  mymenu->Append( PLOT_POPUP4_1, "Rename Workspace..." );
  mymenu->AppendSeparator();
  mymenu->Append( PLOT_POPUP4_2, "Close" );
  mymenu->Append( PLOT_POPUP4_3, "Close Others" );
  mymenu->Append( PLOT_POPUP4_4, "Close All" );
   
  SetRightClickMenu( mymenu );
}

flexiNotebook::~flexiNotebook()
{
  m_ewview = NULL;
  m_wspanel = NULL;
}

int flexiNotebook::ComposeFromObject()   // regets all information from proxy objects
{
  IdeApplication *app = (IdeApplication *)wxTheApp;
    //
    // something changed
    if (m_objtrans != app->GetNotebookTransaction())
    {
        //
        // search for pages from workspaces that have been deleted
        int num_pages = GetPageCount();
        for ( int page_idx=0; page_idx < num_pages; page_idx++)
        {
            flexiDesktop *pagex = dynamic_cast<flexiDesktop *>(GetPage(page_idx));
            workspace_proxy_object *ws = (pagex) ? pagex->GetWorkspace() : NULL;
            int ws_handle = (ws) ? ws->GetHandle() : -1;
            int ws_index = (ws && ws_handle != -1) ? app->GetWorkspaceIndexFromHandle(ws_handle) : -1;
            if (ws_index == -1)
	    {
                if (pagex)
	            pagex->SetWorkspace ( NULL ); // clear out
                DeletePage(page_idx);
	    }
	}
        //
        // search for workspaces that do not yet have pages
        int num_ws = app->NumWorkspaces();
        for ( int ws_idx=0; ws_idx < num_ws; ws_idx++)
        {
            workspace_proxy_object *wsx = app->GetWorkspaceFromIndex( ws_idx );
            int ws_handle = (wsx) ? wsx->GetHandle() : -1;
            int page = (ws_handle != -1) ? GetPageFromWorkspaceHandle(ws_handle) : -1;
            if (wsx && page == -1)
            {
                flexiDesktop *first = new flexiDesktop ( GetewView(), this );
                first->SetWsPanel ( GetWsPanel() );
                first->SetWorkspace (wsx);
                AddPage(first, wsx->GetName());
            }
        }
        m_objtrans = app->GetNotebookTransaction();
    }
    int num_ws = app->NumWorkspaces();
    for ( int nn=0; nn < num_ws; nn++) // sync to workspaces
    {
        flexiDesktop *first = dynamic_cast<flexiDesktop *>(GetPage(nn));  // check flexidesktop
        if (first)
            first->ComposeFromObject();
    }
    if ( GetPageCount() > 0 )
    {
        if ( app->GetHotWorkspaceHandle() == -1 )  // nobody is hot, select page 0, 
        {
            // if it has a workspace, make it hot too.
            SetSelection( 0 ); // set the selected page to the 1st workspace
            flexiDesktop *first = (flexiDesktop *) GetCurrentPage(); // get the page
            if ( first )
            {
                app->SetHotWorkspace ( first->GetWorkspace() );
            }
        }
        else
        {
            int page = GetPageFromWorkspaceHandle(app->GetHotWorkspaceHandle());
            if (GetSelection() != page)
            {
                // we have a hot workspace, select the page that matches it
                SetSelection( page );
            }
        }

    }
  return 0;
}

int flexiNotebook::GetPageWorkspaceHandle( int page ) 
{
  flexiDesktop *pagews = (flexiDesktop *)GetPage(page); // get the page
  if (pagews)
    {
      workspace_proxy_object *wpo = pagews->GetWorkspace();
      if (wpo) 
	{
	  return wpo->GetHandle();
	}
    } 
  return -1;
}

int flexiNotebook::GetPageFromWorkspaceHandle( int handle ) //find the page index with the wpo handle
{
  static int nn = 0; 
  for ( nn=0; nn<GetPageCount(); nn++)
    if ( GetPageWorkspaceHandle(nn) == handle )
      return nn;  
  return -1;
}



void flexiNotebook::OnPageChanging(wxFlatNotebookEvent &event )
{
  // if we are pressing the "+" tab, veto and create a new ws tab
 
//   fprintf (stderr,"flexiNotebook::OnPageChanging() sel=%d, old=%d, numpage=%d\n", 
//       		event.GetSelection(),
// 		event.GetOldSelection(),
//        		GetPageCount() );
  
  // Sets the value of current selection, param s - index of currently selected page
  //   void event.SetSelection(int s) { sel = s; }
  // Sets the value of previous selection, param s - index of previously selected page
  //   void event.SetOldSelection(int s) { oldsel = s; }
  // Returns the index of currently selected page
  //   int  event.GetSelection() { return (int)sel; }
  // Returns the index of previously selected page
  //   int  event.GetOldSelection() { return (int)oldsel; }

  // Returns the total number of pages in the notebook.
  //	int  GetPageCount() const;
  //  Returns the page text
  //	wxString GetPageText(size_t page);
  event.Skip();
}


void flexiNotebook::OnPageChanged(wxFlatNotebookEvent &event) 
{
//   fprintf( stderr,"flexiNotebook::OnPageChanged() sel=%d, old=%d,  numpage=%d\n", 
// 		event.GetSelection(),
//        		event.GetOldSelection(),
// 		GetPageCount() );
  
  IdeApplication *app = (IdeApplication *)wxTheApp;
  int target_handle = GetPageWorkspaceHandle(event.GetSelection());
  app->SetHotWorkspaceHandle( target_handle );
  wsPanel *wsp = GetWsPanel();
  if ( wsp )
    {
      daadPanel *daad = wsp->GetDaad();
      if (daad)
	{
	  FilmstripCtrl *film = daad->GetFilmstrip();
	  if (film)
	    {
	      film->TagIconsInWorkspace (target_handle);
	    }
	}
    }

  // make sure all the flexipanels are displaying the most
  // current information
  flexiDesktop *fdt = (flexiDesktop *)GetPage(event.GetSelection() ); // get the page
  if (fdt)
    {
      fdt->refreshViews(); 
    }
}

void flexiNotebook::OnPageClosing(wxFlatNotebookEvent &event)
{
//   fprintf (stderr,"flexiNotebook::OnPageClosing() sel=%d, old=%d, numpage=%d\n", 
// 	   event.GetSelection(),
// 	   event.GetOldSelection(),
// 	   GetPageCount() );
  
  IdePlotDocument *pdoc = (IdePlotDocument *)GetewView()->GetDocument();
  if (pdoc)
    {
      int target_handle = GetPageWorkspaceHandle(event.GetSelection());
      pdoc->RemoveWorkspace(target_handle, false);
    }
}

void flexiNotebook::OnPageClosed(wxFlatNotebookEvent &event)
{
//   fprintf(stderr,"flexiNotebook::OnPageClosed() sel=%d, old=%d, numpage=%d\n", 
// 	  event.GetSelection(),
// 	  event.GetOldSelection(),
// 	  GetPageCount() );
  
  IdePlotDocument *pdoc = (IdePlotDocument *)GetewView()->GetDocument();
  if (pdoc)
    pdoc->UpdateAllViews(); // update notebookie 
  else
    event.Skip();
}


 void flexiNotebook::OnContextMenu( wxContextMenuEvent &event)
{
  //  fprintf (stderr,"flexiNotebook::OnContextMenu () \n" );
}



void flexiNotebook::OnCommand (wxCommandEvent &event )  // event handler for toolbar commands
{
  IdeApplication  *app  = (IdeApplication *)wxTheApp;
  IdePlotDocument *pdoc = (IdePlotDocument *)GetewView()->GetDocument();

  switch ( event.GetId() )
    {
    case PLOT_POPUP4_1 : // Rename (active) workspace
      {
      wxString wsname = "Untitled";
      workspace_proxy_object *hotws = app->GetHotWorkspace();
      if (hotws)
        {
        wsname = hotws->GetName();
        wxString newname = ::wxGetTextFromUser( "Rename Workspace",
						"Enter new name",
						wsname,
						this,
						wxDefaultCoord, 
						wxDefaultCoord, 
						true);
        if (!newname.IsEmpty())
          {
          if ( pdoc && hotws )
            {
            pdoc->RenameWorkspace( hotws->GetHandle(), newname );
	        }
          } 
        }
      }
      break;
    case PLOT_POPUP4_2: // "Close" 
      {
        DeletePage(GetSelection());
      }
      break;
    case PLOT_POPUP4_3: // "Close Others"
      {
         int page_idx=0;
         int num_pages = GetPageCount();
         
         workspace_proxy_object *wpo_keep = app->GetWorkspaceFromIndex(GetSelection());

         while (num_pages > 1)
         {
           workspace_proxy_object *wpo = app->GetWorkspaceFromIndex(page_idx);
           if (wpo)
           {
             if (wpo_keep->GetHandle() != wpo->GetHandle())
             {
               DeletePage(page_idx, true);
               page_idx = 0; // Reset the page index because the pages will move after deletion
               num_pages--;
             }
             else
               page_idx++;
           }
         }
      }
      break;
    case PLOT_POPUP4_4: // "Close All" 
      {
         int pages = GetPageCount();
         
         // Count backwards so pages don't shift
         for (int i=pages-1; i>=0; --i)
         {
           DeletePage((size_t)i);
         }
      }
      break;
    }
}
















// =========================================================
//
// wsPanel -- a panel has a builtin toolbar, and resizes elegantly. 
//
// =========================================================

 
wsPanel::wsPanel (IdePlotView *iview,
		  wxWindow* parent, 
		  wxWindowID id, 
		  const wxPoint& pos, 
		  const wxSize& size, 
		  signed int style, 
		  const wxString& name ) 
  :
  wxPanel ( parent,id,pos,size,style,name),
  m_toolbar (NULL),
  m_notebook (NULL),
  m_footer (NULL),
  m_ewview(iview),
  m_daad(NULL)
{
  wxBoxSizer *topsizer = new wxBoxSizer( wxVERTICAL); 
  
  // let the toolbar id be auto generated
  m_toolbar = new flexiToolbar ( this ); 
  if( m_toolbar )
    { 
      topsizer->Add( m_toolbar, 0, wxEXPAND );
    }
  
  m_notebook = new flexiNotebook ( m_ewview, this );
   if (m_notebook)
    {
      m_notebook->SetWsPanel(this);
      topsizer->Add( m_notebook, 1, +wxBOTTOM | wxEXPAND | wxFIXED_MINSIZE, 2 ); // wxFIXED_MINSIZE magic 3-23-09
    }

  m_footer = new flexiFooter ( this ); 
  if( m_footer )
    { 
      topsizer->Add( m_footer, 0, wxEXPAND );
    }
  
  topsizer->Fit( this ); 
  SetSizerAndFit( topsizer );  
  Show();
}

wsPanel::~wsPanel () 
{
  m_toolbar=NULL;
  m_notebook=NULL;
  m_footer=NULL;
  m_ewview=NULL;
  m_daad=NULL;
}




void wsPanel::DebugDump ( const wxString &mess )
{
  wxLogMessage( wxT("wsPanel::DebugDump() 0x%tX %s"), (uintptr_t)this, mess.c_str() );
  wxLogMessage( wxT("   m_toolbar=0x%tX"), (uintptr_t)m_toolbar );
  wxLogMessage( wxT("   m_notebook =0x%tX"), (uintptr_t)m_notebook  );
  wxLogMessage( wxT("   m_footer =0x%tX"), (uintptr_t)m_footer  );
  wxLogMessage( wxT("   m_ewview=0x%tX"), (uintptr_t)m_ewview );
  wxLogMessage( wxT("   m_daad =0x%tX"), (uintptr_t)m_daad  );      
}



















 





// =========================================================
//
//  daadPanel  -- the main panel
//
// =========================================================


daadPanel::daadPanel (IdePlotView *iview,
		      wxWindow* parent, 
		      wxWindowID id, 
		      const wxPoint& pos, 
		      const wxSize& size, 
		      signed int style, 
		      const wxString &name,
		      int orient )
  :  UnisonPanel( iview, parent, id, pos, size, style, name ),
     m_film(NULL),  // list of thumbs
     m_ws(NULL),  // group mode visualization
     m_winLeft(NULL), 
     m_ewview(iview),
     m_orientation(orient),
     m_defaults(),    // DAPlotDefaults = defaults for new plots
     m_sitesTimer(this, -1) // timer to compress multiple site changes
{
  wxBoxSizer *topsizer = NULL;
     
  if ( m_orientation == 0 )  // ws on top, film on bottom
    {
      topsizer = new wxBoxSizer( wxVERTICAL ); 
      m_film = new filmPanel( iview,
			      this, 
			      ID_FILMSTRIP, 
			      wxDefaultPosition, 
			      wxDefaultSize );
      m_ws = new wsPanel ( iview,
			   this, 
			   ID_GROUPVIEW,
			   wxDefaultPosition, 
			   wxDefaultSize,
			   wxLB_BOTTOM );
      topsizer->Add( m_ws, wxSizerFlags(1).Expand() );
      topsizer->Add( m_film, wxSizerFlags(0).Expand() );
    }
  else if ( m_orientation == 1 )  // ws on bottom, film on top
    {
      topsizer = new wxBoxSizer( wxVERTICAL ); 
      m_film = new filmPanel( iview,
			      this, 
			      ID_FILMSTRIP, 
			      wxDefaultPosition, 
			      wxDefaultSize );
      m_ws = new wsPanel ( iview,
			   this, 
			   ID_GROUPVIEW,
			   wxDefaultPosition, 
			   wxDefaultSize,
			   wxLB_BOTTOM );
      topsizer->Add( m_film, wxSizerFlags(0).Expand() );
      topsizer->Add( m_ws, wxSizerFlags(1).Expand() );
    }
#ifdef GO_HORIZONTAL  // we cant support this...
  else if ( m_orientation == 2 )  // ws on left, film on right 
    {
      topsizer = new wxBoxSizer( wxHORIZONTAL ); 
      m_film = new filmPanel( iview,
			      this, 
			      ID_FILMSTRIP, 
			      wxDefaultPosition, 
			      wxDefaultSize );
      m_ws = new wsPanel ( iview,
			   this, 
			   ID_GROUPVIEW,
			   wxDefaultPosition, 
			   wxDefaultSize,
			   wxLB_BOTTOM );
      topsizer->Add( m_ws, wxSizerFlags(1).Expand() );
      topsizer->Add( m_film, wxSizerFlags(1).Expand() );
     }
  else if ( m_orientation == 3 )  // ws on right, film on left 
    {
      topsizer = new wxBoxSizer( wxHORIZONTAL ); 
      m_film = new filmPanel( iview,
			      this, 
			      ID_FILMSTRIP, 
			      wxDefaultPosition, 
			      wxDefaultSize );
      m_ws = new wsPanel ( iview,
			   this, 
			   ID_GROUPVIEW,
			   wxDefaultPosition, 
			   wxDefaultSize,
			   wxLB_BOTTOM );
      topsizer->Add( m_film, wxSizerFlags(1).Expand() );
      topsizer->Add( m_ws, wxSizerFlags(1).Expand() );
     }
#endif

  if (m_film) m_film->SetDaad(this);
  if (m_ws) m_ws->SetDaad(this);
  
  if (topsizer) SetSizerAndFit( topsizer );
}

daadPanel::~daadPanel()
{
  m_film = NULL;
  m_ws = NULL;
  m_winLeft = NULL;
  m_ewview = NULL;
}

DAPlotDefaults &daadPanel::GetDefaults ()
{
  return m_defaults;
}

void daadPanel::SetDefaults (DAPlotDefaults defs)
{
  m_defaults = defs;
}

void daadPanel::DebugDump ( const wxString &mess )
{
  wxLogMessage( wxT("daadPanel::DebugDump() 0x%tX  %s"), (uintptr_t)this, mess.c_str() );
  wxLogMessage( wxT("   m_film=0x%tX"), (uintptr_t)m_film );
  wxLogMessage( wxT("   m_ws=0x%tX"), (uintptr_t)m_ws );
  wxLogMessage( wxT("   m_ewview=0x%tX"), (uintptr_t)m_ewview );
  wxLogMessage( wxT("   m_orientation=%d"),m_orientation );
}
 

// get the active/hot/viewed workspace
flexiDesktop *daadPanel::GetHotDesktop() 
{
  flexiNotebook *fnb = GetNotebook();
  if (fnb) 
    {
      return (flexiDesktop *)fnb->GetCurrentPage();
    }

  return NULL;
}

// get a specific workspace
flexiDesktop *daadPanel::GetDesktop( int nn ) 
{
  flexiNotebook *fnb = GetNotebook();
  if (fnb) 
    {
      return (flexiDesktop *)fnb->GetPage(nn);
    }
  return NULL;
}

int daadPanel::NumDesktops()
{
  flexiNotebook *fnb = GetNotebook();
  if (fnb) 
    {
      return fnb->GetPageCount();
    }
  return 0;
}


// start the update for sites timer
// started with 200, was okish
void daadPanel::UpdateForSites() 
{
  //  cout <<  "daadPanel::UpdateForSites request, timer running = " << m_sitesTimer.IsRunning() <<  endl;
  m_sitesTimer.Start(400, wxTIMER_ONE_SHOT ); // one shot
}

void daadPanel::OnTimer ( wxTimerEvent &event ) // event handler for sites timer
{
  // do update finally 
  IdeApplication *app = (IdeApplication *)wxTheApp;
  IdePlotDocument *pdoc = NULL; // pointer to host document
  IdePlotView *viewx = GetewView(); // pointer to the host ewView 
  if (viewx) 
    pdoc = (IdePlotDocument *)viewx->GetDocument();
  if ( app && pdoc )
    {
      //      cout <<  "         daadPanel::OnTimer() updates for site change(s)" << endl;
      pdoc->UpdateAllViews(); // and update everyone
    }
}





// data module for site display
 
FlexiDataSource::FlexiDataSource(int num_sites, 
				 SiteDataSource::CONTROL_USE_MODE use_mode,
				 IdePlotView *myview )
  : SiteDataSource(num_sites,use_mode),
    m_site_state_array(),
    m_parent( myview )
{
  for(int ii = 0; ii < num_sites; ii++)
    {
      m_site_state_array.Add(SiteDataSource::SITE_NOT_DEFINED ); //SITE_STATE_2);
    }
  
  SetAllSame(true);
}

void FlexiDataSource::SetNumberOfSites(int num_sites, bool checkAllSame)
{
  if(_num_sites > num_sites)
    {
      m_site_state_array.Empty();
      _num_sites = 0;
    }
  for(int ii = _num_sites; ii < num_sites; ii++)
    {
      m_site_state_array.Add(SiteDataSource::SITE_NOT_DEFINED );
    }
  _num_sites = num_sites;
  
  if(checkAllSame)
    {
      CheckAllSame(true);
    }
}




void FlexiDataSource::SetSiteUnloaded( SITE site1 )
{
    int indx = site1 - 1;
    if ( indx >= 0 )
      m_site_state_array[indx] = SiteDataSource::SITE_NOT_DEFINED; //139768 initial condition wz SITE_STATE_0;
}

void FlexiDataSource::SetUnloaded(int num_unloaded) // not used?
{
  if(num_unloaded <= 0)
    {
      // clear the nonactive
      for(int ii = 0; ii < _num_sites; ii++)
	{
	  if (m_site_state_array[ii] == SiteDataSource::SITE_STATE_0)
	    m_site_state_array[ii] = SiteDataSource::SITE_STATE_2;
	}
      CheckAllSame(true);
      return;
    }
  if(num_unloaded >= _num_sites)
    {
      for(int ii = 0; ii < _num_sites; ii++)
	{
	  m_site_state_array[ii] = SiteDataSource::SITE_STATE_0;
	}
      CheckAllSame(true);
      return;
    }
  
  for(int ii = 0; ii < _num_sites; ii++)
    {
      if (m_site_state_array[ii] == SiteDataSource::SITE_STATE_0)
	m_site_state_array[ii] = SiteDataSource::SITE_STATE_2;
    }
  
  // spread out some unloadeds
  for(int ii = 0; ii < num_unloaded; ii++)
    {
      int site = -1;
      while(site < 0 || site >= _num_sites - 1)
	{
	  site = 0xFF & LTXC::Cosmos::rand_r();
	}
      m_site_state_array[site] = SiteDataSource::SITE_STATE_0;
      site = -1;
    }
  
  CheckAllSame(true);
}

SiteDataSource::SITE_STATE FlexiDataSource::GetSiteState(int site)
{
  if(site >=0 && site < GetNumberSites())
    {
      return (SiteDataSource::SITE_STATE)m_site_state_array[site];
    }
  return SiteDataSource::SITE_NOT_DEFINED;
}

void FlexiDataSource::SetChecked(int site0, bool checkIt, bool checkAllSame )
{
  // cout << "FlexiDataSource::SetChecked(" << site0 << ", " << checkIt << ", " << checkAllSame << ")" << endl;

  // if(SiteIsDefined(site0) && !IsReadOnly())  // just do it 139768
    {
      if(checkIt)
	{
	  m_site_state_array[site0] = SiteDataSource::SITE_STATE_2;
	}
      else 
	{
	  m_site_state_array[site0] = SiteDataSource::SITE_STATE_1;
	}
      if(checkAllSame)
	{
	  CheckAllSame(true);
	}
      StateChanged();
    }

//   int nn = 0;
//     cout << "SetChecked ds numsites is " << GetNumberSites() << endl;
//     for (nn=0; nn< GetNumberSites(); nn++ )
//       {
// 	cout << "SetChecked ds site[" << nn << "] state = " << GetSiteState(nn) << endl;
//       }

    UpdateForSites(); //forward the message to start the update for sites timer

} 


int FlexiDataSource::GetNthSite ( int index )  // returns viewable sites in order
{

  //  cout << "FlexiDataSource::GetNthSite(" << index << ")" << endl;

  int count = -1;
  int validsite = -1;
  //  for ( int nn=1; nn< m_site_state_array.GetCount(); nn++)
  for ( int nn=0; nn< m_site_state_array.GetCount(); nn++)
    {
      //    cout << "FlexiDataSource::GetNthSite() array [" << nn << "] state = " << m_site_state_array[nn] << endl;

      if ( m_site_state_array[nn] == SiteDataSource::SITE_STATE_2 ) // count valid sites
	{
	  validsite = nn+1; 
	  count++;
	}
      if ( index-1 == count )
	{
	  //	  cout << "FlexiDataSource::GetNthSite(" << index << ") returns " << validsite << endl;	  
	  return validsite;
	}
    }
  return -1;
}



bool FlexiDataSource::GetPlotSite ( SITE site1 )  // application api that is SITE relative
{
//   cout << "FlexiDataSource::GetPlotSite (" << site1 << " )  m_s = " 
//        <<  m_site_state_array[(int)site1-1]
//        << " g_s = " <<  GetSiteState( (int)site1 - 1 )
//        << endl;
  
  return GetSiteState( (int)site1 - 1) == SiteDataSource::SITE_STATE_2; 
}

void FlexiDataSource::SetSiteActive ( SITE site1 ) 
{
  //  cout << "FlexiDataSource::SetSiteActive  (" << site1 <<  " )" << endl;
  int indx = site1 - 1;
  if ( indx >= 0 )
    m_site_state_array[indx] = SiteDataSource::SITE_STATE_2;
}

void FlexiDataSource::UpdateForSites() //forward the message to start the update for sites timer
{
  //  cout << "FlexiDataSource::UpdateForSites() m_parent = " << m_parent <<  endl;
  if (m_parent) 
    m_parent->UpdateForSites(); //forward the message to start the update for sites timer
}

//
// return state of all sites as a vector of bools. Note: vector is indexed starting at 1
std::vector<bool> FlexiDataSource::GetSitesActive()
{
    std::vector<bool> rval;
    rval.push_back(false); // put in an extra element at 0 to make the site values start at 1
    for ( int nn=0; nn< m_site_state_array.GetCount(); nn++)
        rval.push_back (m_site_state_array[nn] == SiteDataSource::SITE_STATE_2);
    return rval;
}

void FlexiDataSource::DebugDump ( const char *where ) 
{
  cout << "FlexiDataSource::DebugDump( " << where << ")" << endl;
  int nn = 0, nums = GetNumberSites();
  cout << "GetNumberSites = " << GetNumberSites() << endl;
  for (nn=0; nn<GetNumberSites(); nn++ )
    {
      cout << "array[" << nn << "] state = " << GetSiteState(nn) <<  
	"     site[" << nn+1 << "] enable = " << GetPlotSite((SITE)(nn+1)) << endl;
    }
  cout << "FlexiDataSource::DebugDump( " << where << ") end" << endl;
}






// =========================================================
//
//   IdePlotView -- the service view
//
// =========================================================


IdePlotView::IdePlotView(): ewView(),
			    m_parent(NULL),
			    m_panel(NULL),
			    m_sitedata(NULL)
{
  Connect( wxID_ANY, wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler( IdePlotView::OnCommand ) );
  m_sitedata = new FlexiDataSource( 1, SiteDataSource::CONTROL_USED_FOR_VIEWABLE, this);

  {
    SharedMemory::lock shmLock;
    
    // seed the datasource with active sites as per spr?
    int nn = 0, nums = EV_CURTP->GetActiveSites().GetMaxSite();
    
    Loadboard *lb = (Loadboard*)EV_CURTP->GetActiveLoadboard();
    if (lb && lb->GetMaxSite() > nums )
      nums = lb->GetMaxSite();  //VG 139768 

    //    cout << "max active site is " << nums << endl;
    m_sitedata->SetNumberOfSites( nums, false );
    for (nn=1; nn<= nums; nn++ )
      {
	bool sens = EV_CURTP->GetSelectedSites().IsSiteSet(nn);
	bool senl = EV_CURTP->GetLoadedSites().IsSiteSet(nn); //VG check both 139768 
 	if ( senl && sens )
	  {
	    bool sena = EV_CURTP->GetActiveSites().IsSiteSet(nn);
	    if ( sena )
	      {
		m_sitedata->SetSiteActive ((SITE)nn);
	      }
	  }
        else
          m_sitedata->SetSiteUnloaded ((SITE)nn);
      }
      m_sitedata->CheckAllSame(true);  // m_sitedata->DebugDump( "IdePlotView ctor" );
  }
}

IdePlotView::~IdePlotView() 
{
  m_parent = NULL;
  m_panel = NULL;
}

exIdHandles IdePlotView::GetMenuHandles()
{
  exIdHandles viewMenuHandles;
  bool amCurrentView = GetDocument() == GetDocumentManager()->GetCurrentDocument(); 
  bool canExecGhost = UnisonCanExecGhost();
  bool compileInProcess = UnisonCompileInProcess();
  
  if (amCurrentView)
    {
      viewMenuHandles.Add(wxID_PRINT_SETUP);
      viewMenuHandles.Add(wxID_PREVIEW);
      viewMenuHandles.Add(wxID_PRINT);
      viewMenuHandles.Add(COPY_PRIMARY_MENU_ID);
      viewMenuHandles.Add(EXPORT_MENU_ID);  // plot 3.2.3.1
// 144051 vsargsya 2013-05-17
	  viewMenuHandles.Add(EXPORT_AWAV_MENU_ID);  
// 144051 vsargsya 2013-07-03
	  viewMenuHandles.Add(EXPORT_CSV_MENU_ID);  
	  viewMenuHandles.Add(EXPORT_BINARY_MENU_ID);  

      viewMenuHandles.Add(IMPORT_MENU_ID); // plot 3.2.3.1
      viewMenuHandles.Add(FORWARD_MENU_ID); // 137493 
      viewMenuHandles.Add(BACK_MENU_ID);  // 137493 
      if (canExecGhost && !compileInProcess)
        {
	  viewMenuHandles.Add(CUT_MENU_ID);
	  if (wxTheClipboard->IsSupported( wxDF_TEXT ))viewMenuHandles.Add(PASTE_MENU_ID);
        }
    }
  viewMenuHandles.Add(CLOSE_ALL_MENU_ID);
  return(viewMenuHandles);
}

exIdHandles IdePlotView::GetToolbarHandles()
{
  exIdHandles viewMenuHandles;
  bool amCurrentView = GetDocument() == GetDocumentManager()->GetCurrentDocument(); 
  bool canExecGhost = UnisonCanExecGhost();
  bool compileInProcess = UnisonCompileInProcess();
  
  if (amCurrentView)
    {
      viewMenuHandles.Add(wxID_PRINT);
      viewMenuHandles.Add(COPY_PRIMARY_MENU_ID);
      if (canExecGhost && !compileInProcess)
        {
	  viewMenuHandles.Add(CUT_MENU_ID);
	  if (wxTheClipboard->IsSupported( wxDF_TEXT ))viewMenuHandles.Add(PASTE_MENU_ID);
        }
    }
  if (GetDocumentManager()->GetEwdvDebug() & EWDV_DEBUG_07)
    {
      wxLogMessage(wxT(" IdePlotView::GetToolbarHandles %s %s"),
		   amCurrentView? "am current view" : "",
		   canExecGhost ? "can exec ghost" : "");
    }
  return(viewMenuHandles);
}


void IdePlotView::OnUpdate( ewView *sender, wxObject *hint )
{
  IdeApplication *app = (IdeApplication *)wxTheApp;
  IdePlotDocument *docx = (IdePlotDocument*)GetDocument(); // get the doc...
  daadPanel *daad = (daadPanel *)GetEditor(); // get a ui component
  if ( docx && daad )
    {
      // look thru the object update reasons to see what to do
      
      FilmstripCtrl *film = daad->GetFilmstrip(); // look at filmstrip+plotproxies
      if ( film )
	{
	  // evaluate if we need to update ....
	  // by checking the update reason flags on the ppos

	  wxPoint originpos ( film->GetGridOrigin() ); // get current scroll position
 	  film->ComposeFromObject();                   // regenerate the list 
	  film->TagIconsInWorkspace ( app->GetHotWorkspaceHandle() );
	  film->SetGridOrigin( originpos.x, originpos.y, true, false ); // rescroll to old-ish posi
	}

      flexiNotebook *nbook = daad->GetNotebook(); // go thru the workspaces
      if ( nbook )
	{
	  nbook->ComposeFromObject(); 
 	}
    }
}

void IdePlotView::UpdateForSites()  //forward the message to start the update for sites timer
{
  daadPanel *daad = (daadPanel *)GetEditor(); // get a ui component
  //  cout << "IdePlotView::UpdateForSites() daad = "  << daad <<  endl;
  if ( daad )
    {
      daad->UpdateForSites(); //forward the message to start the update for sites timer
    }
}

bool IdePlotView::OnClose(bool deleteWindow )
{
  if (!GetDocument()->Close())
    return(false);

  Activate(false);

  if (deleteWindow)
    {
      // tell the aui to remove the page this view occupies
      wxAuiNotebook* ctrl = (wxAuiNotebook*)m_panel->GetParent();
      if (ctrl && GetWindow() != NULL)
        {
	  int page = ctrl->GetPageIndex(m_panel);
	  if ( page >= 0 )
            {
	      ctrl->DeletePage(page);
	      SetWindow(NULL);
	      return(true);
            }
        }
    }
  return(true);
}
 

void IdePlotView::ChangeAuiTitle( const wxString &str ) ///< for aui gui changes
{
  // lookup just wtf this things is...
  wxAuiNotebook* ctrl = (wxAuiNotebook*)m_panel->GetParent();
  if (ctrl && GetWindow() != NULL )
    {
      int page = ctrl->GetPageIndex(m_panel);
      if ( page >= 0 )
        {
	  ctrl->SetPageText ( page, str);
        }
    }
}

void IdePlotView::ChangeAuiBitmap( ewViewIcons whichicon ) ///< for aui gui changes
{
  wxAuiNotebook* ctrl = (wxAuiNotebook*)m_panel->GetParent();
  if (ctrl && GetWindow() != NULL )
    {
      int page = ctrl->GetPageIndex(m_panel);
      if ( page >= 0 )
        {
	  wxBitmap m_bitmap = wxNullBitmap;
	  switch (  whichicon )
            {
            case EwIconObject : m_bitmap = wxBitmap( mini2xpm(MINI_PLOT) );
            default : break;
            }
	  if ( !m_bitmap.IsOk() )
	    m_bitmap = wxArtProvider::GetBitmap( wxART_MISSING_IMAGE );
	  ctrl->SetPageBitmap  ( page, m_bitmap );
        }
    }
}

void IdePlotView::OnCommand (wxCommandEvent &event )
{
//   fprintf (stderr, "IdePlotView::OnCommand (%d) type=%d (i=%d, e=%d cms=%d)\n",
// 	   event.GetId(), event.GetEventType(),
// 	   IMPORT_MENU_ID, EXPORT_MENU_ID, wxEVT_COMMAND_MENU_SELECTED );
  
  if ( event.GetId() == IMPORT_MENU_ID )  // handle locally, no import feature in docview
    {
      ImportFile();
    }
// 144051 vsargsya 2013-07-03
  else if ( event.GetId() == EXPORT_AWAV_MENU_ID || 
			event.GetId() == EXPORT_CSV_MENU_ID || 
			event.GetId() == EXPORT_BINARY_MENU_ID )
    {
	  IdePlotDocument *docx = (IdePlotDocument*)GetDocument(); // get the doc...
	  if (docx)
			{
				EExportType exportType = ET_UNKNOWN;
				switch (event.GetId())
				{
				case EXPORT_BINARY_MENU_ID:	exportType = ET_BINARY; break;
				case EXPORT_CSV_MENU_ID:		exportType = ET_CSV; 		break;
				case EXPORT_AWAV_MENU_ID:		exportType = ET_AWAV; 	break;
				}
				docx->ExportDocument(exportType);
			}
    }
  else if ( event.GetId() == FORWARD_MENU_ID ) // 137493
    {
      ViewForwardBack(true);
    }
  else if ( event.GetId() == BACK_MENU_ID ) // 137493
    {
      ViewForwardBack(false);
    }
  else if ( event.GetId() == EXPAND_ALL_ID ) 
    {
      ViewExpandAll(); 
    }
  else if ( event.GetId() == COLLAPSE_ALL_ID ) 
    {
      ViewCollapseAll(); 
    }
  else if ( event.GetId() == wxID_PRINT || event.GetId() == wxID_PREVIEW || event.GetId() == wxID_PRINT_SETUP )
    {
      event.Skip(); // print events get handled by the doc manager
    }
}


void IdePlotView::ViewForwardBack( bool goforward )  //137493 
{
  IdeApplication *app = (IdeApplication *)wxTheApp;
  daadPanel *daad = (daadPanel *)GetEditor(); // get a ui component
  if ( daad && app )
    {
      workspace_proxy_object *hws = app->GetHotWorkspace();  
      flexiDesktop *fdt = daad->GetHotDesktop(); // get hot desktop
      if ( fdt )
	{
	  fdt->ForwardBack( goforward ); // tell ALL html controls the same thing 
	}                                // because there is no "hot" html ctrl :(
    }
}

void IdePlotView::ViewExpandAll() 
{
  IdeApplication *app = (IdeApplication *)wxTheApp;
  daadPanel *daad = (daadPanel *)GetEditor(); // get a ui component
  if ( daad && app )
    {
      int hottext = -1;
      workspace_proxy_object *hws = app->GetHotWorkspace();  
      if ( hws ) //get hot text handle 
        hottext = hws->GetHotTextHandle();      
      flexiDesktop *fdt = daad->GetHotDesktop(); // get hot desktop
      if ( fdt )
	{
	  flexiPanel *fip = fdt->GetEntryFromHandle( hottext );
	  if (fip)
	    fip->ViewExpandAll();
	}
    }
}

void IdePlotView::ViewCollapseAll() 
{
  IdeApplication *app = (IdeApplication *)wxTheApp;
  daadPanel *daad = (daadPanel *)GetEditor(); // get a ui component
  if ( daad && app )
    {
      int hottext = -1;
      workspace_proxy_object *hws = app->GetHotWorkspace();  
      if ( hws ) //get hot text handle 
        hottext = hws->GetHotTextHandle();      
      flexiDesktop *fdt = daad->GetHotDesktop(); // get hot desktop
      if ( fdt )
	{
	  flexiPanel *fip = fdt->GetEntryFromHandle( hottext );
	  if (fip)
	    fip->ViewCollapseAll();
	}
    }
}


void IdePlotView::OnDraw(wxDC *) { }  // needed because it is abstract in view class


bool IdePlotView::OnCreate(ewDocument *doc, signed int flags)
{
  bool addpageselect = false;
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  if (frame && frame->GetSettings())
    addpageselect = frame->GetSettings()->GetBool("/Aui/AddPageSelect");

  wxAuiNotebook *editorfarm = (wxAuiNotebook *)wxWindow::FindWindowById( IDE_EDITORFARM); //IDE_BROWSERFARM); 
  if (editorfarm && doc )
    {
      m_panel = new daadPanel ( this, editorfarm, -1, 
				wxDefaultPosition, wxDefaultSize, 
				0, "daadPanel", 0 );
      if (m_panel)
        {
	  SetWindow(m_panel);
	  ((daadPanel*)m_panel)->SetewView (this); // let the gui downstream tal to the document and objects
	  wxString title;
	  doc->GetPrintableName(title);
	  editorfarm->AddPage( m_panel, title, addpageselect ); 
	  ChangeAuiBitmap( EwIconObject );
	  return(true); // success
        }
    }
  return(false); // didnt work
}

void IdePlotView::DebugDump ( const wxString &mess )
{
  wxLogMessage( wxT("IdePlotView::DebugDump() 0x%tX %s"), (uintptr_t)this, mess.c_str() );
  wxLogMessage( wxT("   m_panel=0x%tX"), (uintptr_t)m_panel  );
}

void IdePlotView::ToggleFilmstrip()
{
  daadPanel *daad = (daadPanel *)GetEditor(); // get a ui component
  if (daad )
    {
      filmPanel *fp = daad->GetFilmPanel();
      if (fp) 
	{
	  if ( fp->IsShown() ) // the film assembly is shown, hide it
	    {
	      fp->Hide();
	    }
	  else // the film assembly is hidden, show it
	    {
	      fp->Show();
	    }
	  daad->GetSizer()->Layout();  
	}
    }
}



void IdePlotView::SetPlotStatus ( const wxString &str, int bkg_color ) 
{
  daadPanel *daad = (daadPanel *)GetEditor(); // get a ui component
  if (daad )
    {
      wsPanel *wsp = daad->GetWsPanel();
      if (wsp)
	{
	  flexiFooter *fif = wsp->GetFooter();
	  if (fif)
	    {
	      switch (bkg_color) 
		{
		case 1 :
		  fif->SetStatusTrackerColor ( *wxRED );
		  fif->SetMessageTimeout(PTO_ERROR);
		  break;
		case 2 :
		  fif->SetStatusTrackerColor ( wxColour("yellow") );
		  fif->SetMessageTimeout(PTO_WARNING);
		  break;
		case 3 :
		  fif->SetStatusTrackerColor ( *wxGREEN );
		  fif->SetMessageTimeout(PTO_GOOD);
		  break;
		default :
		  fif->SetStatusTrackerColor ( wsp->GetBackgroundColour() );
		  fif->SetMessageTimeout(PTO_GENERAL);
		  break;
		}
	      fif->SetStatusTrackerText ( str );
	    }
	}
    }
}


void IdePlotView::SetPlotTrackers ( const wxString &strx, const wxString &stry )
{
  daadPanel *daad = (daadPanel *)GetEditor(); // get a ui component
  if (daad )
    {
      wsPanel *wsp = daad->GetWsPanel();
      if (wsp)
	{
	  flexiFooter *fif = wsp->GetFooter();
	  if (fif)
	    {
	      fif->SetXTrackerText ( strx );
	      fif->SetYTrackerText ( stry );
	    }
	}
    }
}


void IdePlotView::ImportFile() // override missing DocView functionality
{
  IdePlotDocument *docx = (IdePlotDocument*)GetDocument(); // get the doc...
  ewDocTemplate *docTemplate = (docx) ? docx->GetDocumentTemplate() : NULL;
  if ( docx && docTemplate )
  {
    // Get user's last directory
    wxString lastDirectory = wxEmptyString;
    IdeFrame *frame = ( IdeFrame *)wxWindow::FindWindowById ( IDE_IDEFRAME );
    if (frame) 
      lastDirectory = frame->GetLastDirectory();
    else
      lastDirectory = docTemplate->GetDirectory();
    
    // Set the file filter to both single plot and workspace
    docTemplate->SetFileFilter("*.upw;*.upl");

    // 2009-09-16 MEM changed from wxFileSelector so that we don't have the gtk problem
    wxGenericFileDialog dfile( GetEditor(), 
                 wxT("Import"), 
                 lastDirectory, 
                 wxEmptyString, //wxFileNameFromPath(GetFilename()), 
                 docTemplate->GetFileFilter(), 
                 wxFD_OPEN,
                 wxDefaultPosition);
  
    wxString tmp = wxEmptyString;
    SharedMemory::reverse_lock reverseShmLock;
    if (dfile.ShowModal() == wxID_OK)
    {
      tmp = dfile.GetPath();

      // Save the user's last directory
      if (frame) frame->SetLastDirectory(dfile.GetDirectory());
    }

    if (!tmp.empty())  // user didnt select a file, so its a cancel.
      docx->ImportDocument(tmp);// attempt to import file 

    docx->ClearPlotToExport();           // reset for the next save
  }
}






// =========================================================
//
//   IdePlotDocument -- the service view
//
// =========================================================

const wxString DefaultFileName ("UnisonPlotWorkspace");
IMPLEMENT_DYNAMIC_CLASS( IdePlotDocument, ewDocument)

  IdePlotDocument::IdePlotDocument()
    : ewDocument (), ws_handle(-1), slot(-1)
{
    SetFilename(DefaultFileName);
}

IdePlotDocument::~IdePlotDocument()
{
}

bool IdePlotDocument::OnSaveDocument(const wxString& filename)
{
  // doesnt need to implement save 
  return(true);
}

bool IdePlotDocument::OnOpenDocument(const wxString& filename)
{
  SetFilename(filename, true);
  return true;
}

void IdePlotDocument::SetPlotToExport ( int ws_handle_arg, int slot_arg ) 
{ 
    ws_handle = ws_handle_arg;
    slot = slot_arg;
};

void IdePlotDocument::GetPlotToExport( int &ws_handle_arg, int &slot_arg ) const
{
    ws_handle_arg = ws_handle;
    slot_arg = slot;
};

void IdePlotDocument::ClearPlotToExport() { ws_handle = -1; slot = -1; };

// 144051 vsargsya 2013-05-17 
bool IdePlotDocument::ExportDocument(EExportType exportType)
{
  IdeApplication *app = (IdeApplication *)wxTheApp;
  wxString fileFilter;
  int export_ws = -1, export_slot = -1;
	wxString filepath;
    
  GetPlotToExport(export_ws, export_slot);
    
	if (exportType == ET_BINARY)
	{
  if (export_slot == -1 && export_ws != -1)    // Export one workspace
  {
			fileFilter = "UPW files (*.upw)|*.upw";
    workspace_proxy_object *ws = app ? app->GetWorkspaceFromHandle(export_ws) : NULL;
    if (ws)
    {
      wxString fileSeedName = ws->GetName();
      fileSeedName.Replace(" ", "_");        // Replace whitespace with '_'
				SetFilename(fileSeedName);
    }
		} else if (export_ws != -1)                    // Export one plot
		{
			fileFilter = "UPL files (*.upl)|*.upl";
			workspace_proxy_object *ws = app ? app->GetWorkspaceFromHandle(export_ws) : NULL;
			plot_proxy_object *plot = ws ? ws->GetProxy(export_slot) : NULL;
			if (plot) SetFilename(plot->GetName());
		} else                                         // Export all workspaces
		{
			fileFilter = "UPW files (*.upw)|*.upw";
			SetFilename(DefaultFileName);
  }

  ewDocTemplate *docTemplate = GetDocumentTemplate();
  if (docTemplate)
			docTemplate->SetFileFilter(fileFilter /* + "|CSV files (*.csv)|*.csv" */);
	}
	if (PromptExport(exportType, filepath))
		OnExportDocument(filepath, exportType);

  ClearPlotToExport();  // reset for the next save, do this here and not in OnExportDocument because
                        // that function will not be called if the user hits Cancel
  return true;
}

bool IdePlotDocument::PromptExport(EExportType& exportType, wxString& filepath )
{
	ewDocTemplate *docTemplate = GetDocumentTemplate();
	if (!docTemplate) 
		return false;

	/// Get directory path
	wxString directoryName = wxEmptyString;
	UnisonFrame *frame = UnisonGetFrame();

	if (frame) directoryName = frame->GetLastDirectory();

// 144051 vsargsya 2013-07-03
	if (exportType == ET_BINARY )
	{
		/// build a list of extensons we can export to here
		wxString filter = docTemplate->GetFileFilter();

		// 2009-09-16 MEM changed from wxFileSelector so that we don't have the gtk problem
		wxGenericFileDialog dfile(GetDocumentWindow(), wxT("Export"), directoryName,
								  wxFileNameFromPath(GetFilename()),
								  filter, wxFD_SAVE | wxFD_OVERWRITE_PROMPT,  wxDefaultPosition);

    {
      SharedMemory::reverse_lock reverseShmLock;
  		if (dfile.ShowModal() != wxID_OK) return false;     // User canceled
    }

		filepath = dfile.GetPath();

		exportType = static_cast<EExportType>(dfile.GetFilterIndex());

		// Save the user's last directory
		if (frame) 
			frame->SetLastDirectory(dfile.GetDirectory());
	}
	else
	{
		wxDirDialog dirDlg(GetDocumentWindow(), wxT("Export directory -- files will be saved here"), directoryName);

    {
      SharedMemory::reverse_lock reverseShmLock;
  		if (dirDlg.ShowModal() != wxID_OK) return false;     // User canceled
    }

		filepath = dirDlg.GetPath();

		// Save the user's last directory
		if (frame) 
			frame->SetLastDirectory(filepath);
	} 
	return true; // were good.
}

// 144051 vsargsya 2013-05-17
bool IdePlotDocument::OnExportDocument(const wxString filename, EExportType exportType)
{
	IdePlotView *viewx = (IdePlotView *)GetFirstView();
	IdeApplication *app = (IdeApplication *)wxTheApp;
	IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);

  if (viewx && app)
    {
// 144051 vsargsya 2013-07-03
		FlexiDataSource *sitedata = viewx->GetSiteData();
		int sites = sitedata->GetNumberSites();
		vector<SITE> plotSites;
		for (int i=0; i < sites ; i++ )
		{
			if( sitedata->GetPlotSite((SITE)(i+1)) )
				plotSites.push_back((SITE)(i+1));
		}


      // if this export call came from the right-click menu on a single plot, that
      // code set a field for us to know what plot to export. If the File->Export...
      // menu selection got us here, then the field will be -1. So if the field is -1
      // we save everything, if it's set to a valid plot handle then we save only that plot
      int export_ws = -1, export_slot = -1;

// 144051 vsargsya 2013-07-03
		wxString message;
		wxFFileOutputStream *csvfile = NULL;
		wxTextOutputStream *csv = NULL;

      GetPlotToExport(export_ws, export_slot);

      if (export_slot == -1 && export_ws != -1)
      {
          workspace_proxy_object *ws = app ? app->GetWorkspaceFromHandle(export_ws) : NULL;
          if (ws)
			{
				switch (exportType)
				{
				case ET_BINARY:
					SaveToZip(*app, filename, ws);       // save one workspace
					break;
				case ET_CSV:
					SaveToCsv(filename, plotSites, ws, message);     // save one workspace to CSV file
					break;
				case ET_AWAV:
					SaveToAwave(filename, ws, message);   // save one workspace to AWAVE files
					break;
				}
			}
		} else if (export_ws != -1)
		{
			workspace_proxy_object *ws = app ? app->GetWorkspaceFromHandle(export_ws) : NULL;
			plot_proxy_object *plot = ws ? ws->GetProxy(export_slot) : NULL;
			if (plot)
			{
				switch (exportType)
				{
				case ET_BINARY:
					SaveToZip(*app, filename, plot);         // save one plot
					break;
				case ET_CSV:
					SaveToCsv(filename, plotSites, ws, plot, message);  // save one plot to CSV file
					break;
				case ET_AWAV:
					SaveToAwave(filename, plot, message);    // save one plot to AWAVE files
					break;
				}
			}
		} else
		{
			switch (exportType)
			{
			case ET_BINARY:
          SaveToZip(*app, filename);            // save everything
				break;
			case ET_CSV:
				SaveToCsv(filename, plotSites, *app, message);     // save everything to CSV file
				break;
			case ET_AWAV:
				SaveToAwave(filename, *app, message);   // save everything to AWAVE files
				break;
			}
		}
		if (!message.IsEmpty())
		{
			message = "The types of following variable are not supported for " + 
					wxString(exportType == ET_CSV ? "CSV" : "AWAV") + " exporting:\n\n" + message +
					wxString(exportType == ET_CSV ? 
							"\n\nCSV export is supported only for 1D and 2D arrays of Boolean, Float, Integer and Unsigned types." : 
							"\n\nAWAV export is supported only for 1D arrays of Float and Unsigned types.");
			wxMessageBox(message, wxT("Export Warning"), wxOK | wxICON_WARNING, frame);
		}
		viewx->SetPlotStatus(wxString::Format("Saved to %s: %s", exportType == ET_AWAV ? "directory" : "file", filename.c_str()), 0);
		delete csv;
  }
  return true;
}

bool IdePlotDocument::ImportDocument(const wxString& filename)  //plot 3.2.3.1 load file
{
    IdePlotView *viewx = ( IdePlotView*)GetFirstView();
    IdeApplication *app = (IdeApplication *)wxTheApp;
    if (!viewx || !app)
        return false;

    //
    // Load the given file into a data structure
    LoadZipDataStruct data = LoadFromZip(filename);
    if (!data.Valid)
    {
        viewx->SetPlotStatus ( wxString::Format ("File: %s, was not a valid plot file", 
                                                 filename.c_str()), 2 );
        return false;
    }
    std::map<int, DAHandle*> dahandleMap;        // map from the file's handle to DAHandle
    std::map<int, plot_proxy_object*> daplotMap; // map from the file's handle to plot_proxy_objects
    //
    // Iterate over the SV data from the file and create DAHandle for each
    for (std::map<int,SVSerializeData>::iterator DataIter = data.Data.begin(); 
          DataIter != data.Data.end(); DataIter++)
    {
        SVSerializeData &sv = DataIter->second;
        // Note: this DAHandle is NOT in the list for updates from utlrt
        DAHandle* dahandle = new DAHandle(sv.Name, sv.File, sv.Line, sv.Position);
        dahandle->SetData (sv.Data);       // store data from the file in the DAHandle
        dahandleMap[sv.Handle] = dahandle; // add it to the map
    }
    //
    // Iterate over the list of plots from the file and create plot_proxy_objects for each
    for (std::map<int,PlotSerializeData>::iterator PlotIter = data.Plots.begin(); 
          PlotIter != data.Plots.end(); PlotIter++)
    {
        PlotSerializeData &plot = PlotIter->second;
        // Create a new plot in the app
        plot_proxy_object *plot_obj = app->NewPlot ( plot.Type, plot.Name.c_str() );
        plot_obj->SetConfig (plot.Config);
        plot_obj->SetGroup (plot.Group.c_str());
        // set up the axes with config data from the file
        int idx = 0;
        for (std::vector<DAPlotAxisConfig>::iterator axisConfigIter = plot.XAxisConfigs.begin(); 
              axisConfigIter != plot.XAxisConfigs.end(); axisConfigIter++)
            plot_obj->SetAxisConfig (X_PLOT_AXIS, idx++, *axisConfigIter);
        idx = 0;
        for (std::vector<DAPlotAxisConfig>::iterator axisConfigIter = plot.YAxisConfigs.begin(); 
              axisConfigIter != plot.YAxisConfigs.end(); axisConfigIter++)
            plot_obj->SetAxisConfig (Y_PLOT_AXIS, idx++, *axisConfigIter);
        idx = 0;
        for (std::vector<DAPlotAxisConfig>::iterator axisConfigIter = plot.ZAxisConfigs.begin(); 
              axisConfigIter != plot.ZAxisConfigs.end(); axisConfigIter++)
            plot_obj->SetAxisConfig (Z_PLOT_AXIS, idx++, *axisConfigIter);
        //
        // The file has its own set of handles for the datasets in the plots.
        // Use the file's handles to index the map we created earlier and get the
        // DAHandle objects that we created. Add the DAHandle objects to the plot
        for (std::vector<VarStruct>::iterator varIter = plot.VarList.begin(); 
              varIter != plot.VarList.end(); varIter++)
        {
            if (varIter->ValidData && dahandleMap.count(varIter->Handle))
            {
                DAHandle *handle = dahandleMap[varIter->Handle];
                plot_obj->AddVar (handle);
                idx = plot_obj->NumVars() - 1;
                plot_obj->SetElementConfig (idx, varIter->Config); 
            }
        }
        daplotMap[plot.Handle] = plot_obj; // store a pointer to the plot object in the plot map
    }
    //
    // iterate over the list of workspaces from the file and create workspace proxy objects for each
    for (std::map<int,WorkspaceSerializeData>::iterator WSIter = data.Workspaces.begin(); 
          WSIter != data.Workspaces.end(); WSIter++)
    {
        WorkspaceSerializeData &ws = WSIter->second;
        workspace_proxy_object *workspace = new workspace_proxy_object( ws.Name.c_str() );
        if (!workspace)
            continue;

        app->PushWorkspace ( workspace );
        workspace->SetLockedWs ( ws.Locked );
        //
        // The file has its own set of handles for the plots in the workspace.
        // Use the file's handles to index the map we created earlier and get the
        // plot_proxy_objects that we created. Add the plot_proxy_objects to the workspace
        std::vector<Rect>::iterator RectListIter = ws.RectList.begin();
        for (std::vector<size_t>::iterator PlotListIter = ws.PlotList.begin(); 
              PlotListIter != ws.PlotList.end(); PlotListIter++)
        {
            plot_proxy_object *plot = (daplotMap.count(*PlotListIter)) ? 
                daplotMap[*PlotListIter] : NULL;
            if (!plot)
                continue;
            if (ws.Locked && RectListIter != ws.RectList.end())
            {
                wxRect location( wxPoint (RectListIter->X, RectListIter->Y), wxSize(RectListIter->Width, RectListIter->Height));
                workspace->AddProxy ( plot, location );
                RectListIter++;
            }
            else
                workspace->AddProxy ( plot );
        }

    }
    //
    // if the user used the "Load from file" option on the plot window and they
    // loaded a file containing only one plot, then replace the old plot with the new.
    int import_ws = -1, import_slot = -1;
    GetPlotToExport(import_ws, import_slot);
    if (import_ws != -1 && (data.Plots.size() == 1) && (data.Workspaces.size() == 0))
    {
        workspace_proxy_object *ws = app->GetWorkspaceFromHandle (import_ws);
        plot_proxy_object *plot = daplotMap.begin()->second;
        if (ws && plot && import_slot != -1)
        {
            plot_proxy_object *old_plot = ws->GetProxy(import_slot);
            int old_plot_handle = ws->GetProxyHandle(import_slot);
            bool isHot = (ws->GetHotPlotHandle() == old_plot_handle);
            ws->SetProxy (import_slot, plot, isHot);
            // if the plot we replaced was empty, just remove it.
            if (old_plot && old_plot->GetPType() == PTOBJ_EMPTY)
	      app->RemovePlotHandle (import_ws, old_plot_handle);
        }
    }
    viewx->SetPlotStatus ( wxString::Format ("Loaded file: %s", filename.c_str()), 0 );
    UpdateAllViews(); // refresh the display
    return true;
}


bool IdePlotDocument::IsModified(void) const
{
  // object are fuuny about modified, they only need
  // to note this for undo...
  return(false);
}

void IdePlotDocument::Modify(bool mod)
{
  ewDocument::Modify(mod);
}

void IdePlotDocument::AddUserPlot( const wxString &name, const wxString &file, int line, int position, int args ) 
{
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  if (frame) 
    {
      IdeDebugDocument *debugdoc = (IdeDebugDocument*)frame->GetDocManager()->FindDocument("DebugService", ewDOCVIEW_SERVICE ); 
      if ( debugdoc && debugdoc->GetProcI()->get_status() != EVM_DebuggerTargetStopped ) 
	{
	  IdePlotView *viewx = ( IdePlotView*)GetFirstView();
	  if (viewx)
	    {
	      viewx->SetPlotStatus ( "Can not plot a variable unless at a source breakpoint", 2 );
	    }
	  return;
	}
    }

  IdeApplication *app = (IdeApplication *)wxTheApp;
  workspace_proxy_object *hotws = app->GetHotWorkspace();

  if ( hotws == NULL ) // if there is no hot workspace, find one or create one.
    {
      if ( app->GetHotWorkspace() == NULL ) // we arent done yet
	{
	  wxString MyName ="Workspace";
	  hotws = app->ObtainWorkspace(MyName); // create it
	  app->SetHotWorkspace ( hotws ); // and set it active
	}
    }

  if ( hotws && app->IsLockedWs( hotws->GetHandle() ) ) // do not accept a locked ws to host new plots
    {
      hotws = app->GetOtherWorkspace(); // find a good host or create one
    }


  // If it still failed, return (Klockwork code fix) 7/25/2018 RM
  if (hotws == NULL)
    return;    

  // Go around the typical key processing code for popup/context
  // menus and detect manuall if the control key is down as a 
  // way to effect the addition of a new plot for a variable.
  bool ctrlstate = ::wxGetKeyState(WXK_CONTROL); 

  // we now have a workspace object (hotws) to work with ...
  plot_proxy_object *hotplot = NULL;

  if (ctrlstate == false) 
    {
      hotplot = hotws->GetHotPlot();  
      if ( hotplot == NULL ) // we dont have a plot to use
	{
	  int nn = 0;  
	  plot_proxy_object *ppo = NULL;
	  for ( nn=0; nn<hotws->NumProxy(); nn++ ) // find the last plot in the ws 
	    {
	      ppo = hotws->GetProxy(nn);
	      if (ppo && ppo->GetPType() == PTOBJ_PLOT )
		hotplot = ppo;
	    }
	  if ( hotws->GetHotPlot() == NULL && hotplot ) 
	    hotws->SetHotPlot( hotplot ); // make it hotter 
	  
	  if (hotplot == NULL) // nope, didnt find one 
	    {
	      for ( nn=0; nn<hotws->NumProxy(); nn++ ) // find and morph an empty
		{
		  ppo = hotws->GetProxy(nn);
		  if (ppo && ppo->GetPType() == PTOBJ_EMPTY )
		    hotplot = ppo;
		}
	      
	      if (hotplot) // we found an empty, promote it
		{
		  if ( hotplot->GetPType() == PTOBJ_EMPTY )
		    {
		      hotplot->PromoteType ( PTOBJ_PLOT );  // and forward config intent
		    }	 
		  if ( hotws->GetHotPlot() != hotplot ) // make/keep it hot 
		    hotws->SetHotPlot( hotplot );
		  if ( hotws->GetHotText() == hotplot ) // if it had the hot text, give it up
		    hotws->SetHotText( NULL );
		}
	    }
	  if ( hotplot == NULL ) //uncle, we didnt find one, just create one.
	    {
	      wxString MyName = name + "_plot";
	      hotws->AutoNamePlot ( MyName );
	      hotplot = app->NewPlot( PTOBJ_PLOT, MyName );  // and forward config intent
	      if ( app->AddWorkspacePlot ( hotws->GetHandle(), hotplot->GetHandle() ) == NO_PTOBJ_HANDLE )
		{
		  IdePlotView *viewx = (IdePlotView*)GetFirstView();
		  if (viewx)
		    {
		      viewx->SetPlotStatus ( "The maximum number of plots have been added to " + hotws->GetName(), 2 );
		    }
		  return;      
		}
	      hotws->SetHotPlot ( hotplot );  // and set it active
	    }
	}
      else // existing hot plot
	{
	  if ( hotplot->GetPType() == PTOBJ_EMPTY ) // do a promote on this plot object, it was empty
	    {
	      hotplot->PromoteType( PTOBJ_PLOT ); // and forward config intent
	      if ( hotws->GetHotPlot() != hotplot ) // make/keep it hot 
		hotws->SetHotPlot( hotplot );
	      if ( hotws->GetHotText() == hotplot ) // if it had the hot text, give it up
		hotws->SetHotText( NULL );
	    }
	}
    }
  else // make a new plot because the ctrl key was down
    {
      wxString MyName = name + "_plot";
      hotws->AutoNamePlot ( MyName );
      hotplot = app->NewPlot( PTOBJ_PLOT, MyName );  // and forward config intent
      if ( app->AddWorkspacePlot ( hotws->GetHandle(), hotplot->GetHandle() ) == NO_PTOBJ_HANDLE )
	{
	  IdePlotView *viewx = (IdePlotView*)GetFirstView();
	  if (viewx)
	    {
	      viewx->SetPlotStatus ( "The maximum number of plots have been added to "+ hotws->GetName(), 2 );
	    }
	  return;      
	}
      hotws->SetHotPlot ( hotplot );  // and set it active
    }
 

  // now we have a plot (hotplot) to work with
  hotplot->AddVar ( name.c_str(), file.c_str(), line, position, args ); 
  IdePlotView *viewx = ( IdePlotView*)GetFirstView();
  if (viewx)
    {
      viewx->SetPlotStatus ( "Add Variable " + name + " in plot " + hotplot->GetName() + " for " + hotws->GetName() );
    }
 
  //  hotws->DebugDump(0);
  
  UpdateAllViews();// update workspace  

}

void IdePlotDocument::AddUserText ( const wxString &name, const wxString &file, int line, int position, int args ) 
{
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  if (frame) 
    {
      IdeDebugDocument *debugdoc = (IdeDebugDocument*)frame->GetDocManager()->FindDocument("DebugService", ewDOCVIEW_SERVICE ); 
      if ( debugdoc && debugdoc->GetProcI()->get_status() != EVM_DebuggerTargetStopped ) 
	{
 	  IdePlotView *viewx = ( IdePlotView*)GetFirstView();
	  if (viewx)
	    {
	      viewx->SetPlotStatus ( "Can not examine a variable unless at a source breakppoint", 2 );
	    }
	  return;
	}
    }

  IdeApplication *app = (IdeApplication *)wxTheApp;
  workspace_proxy_object *hotws = app->GetHotWorkspace();
  if (hotws == NULL) // if there is no hot workspace, find one or create one.
    {
      if ( app->GetHotWorkspace() == NULL ) // we arent done yet
	{
	  wxString MyName ="Workspace";
	  hotws = app->ObtainWorkspace(MyName); // create it
	  app->SetHotWorkspace ( hotws ); // and set it active
	}
    }

  if ( hotws && app->IsLockedWs( hotws->GetHandle() ) ) // do not accept a locked ws to host new plots
    {
      hotws = app->GetOtherWorkspace(); // find a good host or create one
    }

  // If it still failed, return (Klockwork code fix) 7/25/2018 RM
  if (hotws == NULL)
    return;
    
  // Go around the typical key processing code for popup/context
  // menus and detect manuall if the control key is down as a 
  // way to effect the addition of a new plot for a variable.
  bool ctrlstate = ::wxGetKeyState(WXK_CONTROL); 
  
  // we now have a workspace object (hotws) to work with ...
  plot_proxy_object *hottext = NULL;

  if (ctrlstate == false) 
    {
      hottext = hotws->GetHotText();
      if (hottext == NULL) // we dont have a plot to use
	{
	  int nn = 0;  
	  plot_proxy_object *ppo = NULL;
	  for ( nn=0; nn<hotws->NumProxy(); nn++ ) // find the last plot in the ws 
	    {
	      ppo = hotws->GetProxy(nn);
	      if ( ppo && ppo->GetPType() == PTOBJ_TEXT )
		hottext = ppo;
	    }
	  if ( hotws->GetHotPlot() == NULL && hottext ) 
	    hotws->SetHotText( hottext ); // make it hotter 
	  
	  if ( hottext == NULL)
	    {
	      for ( nn=0; nn<hotws->NumProxy(); nn++ ) // find and morph an empty
		{
		  ppo = hotws->GetProxy(nn);
		  if (ppo && ppo->GetPType() == PTOBJ_EMPTY )
		    hottext = ppo;
		}
	      if (hottext)
		{
		  if ( hottext->GetPType() == PTOBJ_EMPTY )
		    hottext->PromoteType(PTOBJ_TEXT );
		  if ( hotws->GetHotPlot() == hottext ) // if it had the hot plot, give it up 
		    hotws->SetHotPlot( NULL );
		  if ( hotws->GetHotText() == hottext ) // make/keep it hot  
		    hotws->SetHotText( hottext );
		}
	    }
	  
	  if (hottext == NULL) // still didnt find one 
	    {
	      wxString MyName = name + "_text";
	      hotws->AutoNamePlot ( MyName );
	      hottext = app->NewPlot ( PTOBJ_TEXT, MyName );
	      if (app->AddWorkspacePlot ( hotws->GetHandle(), hottext->GetHandle()) == NO_PTOBJ_HANDLE )
		{
		  IdePlotView *viewx = (IdePlotView*)GetFirstView();
		  if (viewx)
		    {
		      viewx->SetPlotStatus ( "The maximum number of plots have been added to "+ hotws->GetName(), 2 );
		    }
		  return;      
		}
	      hotws->SetHotText ( hottext );  // and set it active
	    }
	  else // found one, make it hot.
	    hotws->SetHotText( hottext );
	}
      else // existing hot text
	{
	  if ( hottext->GetPType() == PTOBJ_EMPTY ) // do a promote on this plot object, it was empty
	    hottext->PromoteType(PTOBJ_TEXT );
	  if ( hotws->GetHotPlot() == hottext ) // if it had the hot plot, give it up 
	    hotws->SetHotPlot( NULL );
	  if ( hotws->GetHotText() == hottext ) // make/keep it hot  
	    hotws->SetHotText( hottext );
	}
    }
  else // make a new plot becasue the ctrl key was down
    {
      wxString MyName = name + "_text";
      hotws->AutoNamePlot ( MyName );
      hottext = app->NewPlot ( PTOBJ_TEXT, MyName );
      if (app->AddWorkspacePlot ( hotws->GetHandle(), hottext->GetHandle()) == NO_PTOBJ_HANDLE )
	{
	  IdePlotView *viewx = (IdePlotView*)GetFirstView();
	  if (viewx)
	    {
	      viewx->SetPlotStatus ( "The maximum number of plots have been added to " + hotws->GetName(), 2 );
	    }
	  return;      
	}
      hotws->SetHotText ( hottext );  // and set it active
    }
  
  // now we have a plot (hotplot) to work with
  hottext->AddVar ( name.c_str(), file.c_str(), line, position, args );
  IdePlotView *viewx = ( IdePlotView*)GetFirstView();
  if (viewx)
    {
      viewx->SetPlotStatus ( "Add Variable  " + name + " in text " + hottext->GetName() + " for " + hotws->GetName() );
    }

  // hotws->DebugDump(0);
  
  UpdateAllViews(); // update workspace
}

 
  


// adds a plot into the workspace, can also place at a specific slot 
void IdePlotDocument::AddPlotToWorkspace ( int ws_handle, int plot_handle, int slot, bool sethot )
{
  IdeApplication *app = (IdeApplication *)wxTheApp;
  workspace_proxy_object *wpo = app->GetWorkspaceFromHandle( ws_handle ); 
  plot_proxy_object *ppo = app->GetPlotFromHandle( plot_handle ); 
  if (wpo && ppo) 
    {
      if ( slot > -1 )  // place plot into a specific slot
	{
	  app->SetWorkspacePlot ( wpo->GetHandle(), ppo->GetHandle(), slot ); 
 	}
      else // else its an add operation
	{
	  if (app->AddWorkspacePlot ( wpo->GetHandle(), ppo->GetHandle() ) == NO_PTOBJ_HANDLE )
	    {
	      IdePlotView *viewx = (IdePlotView*)GetFirstView();
	      if (viewx)
		{
		  viewx->SetPlotStatus ( "The maximum number of plots have been added to " + wpo->GetName(), 2 );
		}
	      return;      
	    }
	}
      if (sethot)  //what kind of plot is it
	{
	  if ( ppo->GetPType() == PTOBJ_PLOT || ppo->GetPType() == PTOBJ_EMPTY )
	    wpo->SetHotPlotHandle ( ppo->GetHandle() );
	  if ( ppo->GetPType() == PTOBJ_TEXT || ppo->GetPType() == PTOBJ_EMPTY )
	    wpo->SetHotTextHandle ( ppo->GetHandle() );
	}
      UpdateAllViews(); // update workspace
    }
}


// sets a plot into a slot
void IdePlotDocument::SetPlotInWorkspace ( int ws_handle, int plot_handle, int slot ) 
{
  IdeApplication *app = (IdeApplication *)wxTheApp;
  workspace_proxy_object *wpo = app->GetWorkspaceFromHandle( ws_handle ); 
  plot_proxy_object *ppo = app->GetPlotFromHandle( plot_handle ); 
  if (wpo && ppo) 
    {
      app->SetWorkspacePlot ( wpo->GetHandle(), ppo->GetHandle(), slot ); 
      UpdateAllViews(); // update workspace
    }
}

//workspace operation, swap plots
void IdePlotDocument::SwapPlotsInWorkspace ( int ws_handle, int slot1, int slot2 ) 
{
  IdeApplication *app = (IdeApplication *)wxTheApp;
  workspace_proxy_object *wpo = app->GetWorkspaceFromHandle( ws_handle ); 
  if ( wpo ) // swap slots
    {
      plot_proxy_object *p1 = wpo->GetProxy( slot1 );
      plot_proxy_object *p2 = wpo->GetProxy( slot2 );
      app->SetWorkspacePlot ( wpo->GetHandle(), p2?p2->GetHandle():-1, slot1 ); 
      app->SetWorkspacePlot ( wpo->GetHandle(), p1?p1->GetHandle():-1, slot2 ); 
      UpdateAllViews(); // update workspace
    }
}

void IdePlotDocument::RemovePlotInWorkspace ( int ws_handle, int slot, bool and_delete ) 
{
  IdeApplication *app = (IdeApplication *)wxTheApp;
  workspace_proxy_object *wpo = app->GetWorkspaceFromHandle( ws_handle ); 
  if ( wpo )
    {
      plot_proxy_object *ppo = wpo->GetProxy( slot ); 
      if (ppo)
	{
	  int handle = ppo->GetHandle();
	  if ( and_delete ) // deletes the plot from the workspace(s) and filmstrip
	    {
              // send a message to utlrt to remove the plot from Syntax mode
	      app->RemovePlotHandle ( wpo->GetHandle(),  handle, true ); // and dump the plot
	    }
	  else  // it just removes the plot from the workspace 
	    {
	      app->ClearWorkspaceSlot( wpo->GetHandle(), slot, true );  // make it delete the hole
	    }
	  UpdateAllViews(); // update filmstrip, workspaces
	}
    }
}

void IdePlotDocument::RemovePlotInFilmstrip ( int plot_handle )
{
  IdeApplication *app = (IdeApplication *)wxTheApp;
  app->RemovePlotHandle (-1,  plot_handle, true ); // remove from all workspaces and dump the plot
  UpdateAllViews(); // update filmstrip, workspaces
}

void IdePlotDocument::FreezeUserObject( int plot_handle, bool update )  
{
  IdeApplication *app = (IdeApplication *)wxTheApp;
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  
  plot_proxy_object *ppo = app->GetPlotFromHandle( plot_handle ); 
  if ( ppo && ppo->GetReceivesUpdates() ) // GetReceivesUpdates == false means 
                                          // data was loaded from file, disable freeze
    {
      bool currentlock = ppo->GetLocked(); // toggle state
      ppo->SetLocked ( !currentlock );
    }
  if (update)
    {
      UpdateAllViews(); // update filmstrip, workspaces
    }  
}

void IdePlotDocument::ClearUserObject( int plot_handle, bool update )  
{
  IdeApplication *app = (IdeApplication *)wxTheApp;
  app->ClearVarsFromPlotHandle ( plot_handle );
   
  if (update)
    {
      UpdateAllViews(); // update filmstrip, workspaces
    }
}

void IdePlotDocument::DebugDump ( const wxString &mess )
{
  wxLogMessage( wxT("IdePlotDocument::DebugDump() 0x%tX %s"), (uintptr_t)this, mess.c_str() );
}



void IdePlotDocument::RemoveWorkspace ( int ws_handle, bool update )
{
  IdeApplication *app = (IdeApplication *)wxTheApp;
  app->RemoveWorkspaceHandle (ws_handle);
  if (update) UpdateAllViews(); // update filmstrip, workspaces
}



void IdePlotDocument::ClearWorkspace ( int ws_handle ) 
{
  IdeApplication *app = (IdeApplication *)wxTheApp;
  app->ClearWorkspace(ws_handle);
  UpdateAllViews(); // update filmstrip, workspaces
}


void IdePlotDocument::RenamePlot ( int handle, const wxString &name )
{
  IdeApplication *app = (IdeApplication *)wxTheApp;
  plot_proxy_object *ppo = app->GetPlotFromHandle( handle ); 
  if ( ppo )
    {
      ppo->SetName (name, 1); // 1== user is doing this, dont mess with autonaming
      UpdateAllViews(); // update filmstrip, workspaces
    }
} 

void IdePlotDocument::RenameWorkspace ( int handle, const wxString &name ) 
{
  IdeApplication *app = (IdeApplication *)wxTheApp;
  workspace_proxy_object *wpo = app->GetWorkspaceFromHandle( handle ); 
  if (wpo) 
    {
      wpo->SetName (name);

      // exception required, the tab does not change its name in response 
      // unless other key events occur, so we'll do it here.
      IdePlotView *viewx = ( IdePlotView*)GetFirstView(); 
      if (viewx)
	{
	  daadPanel *daad = viewx->GetEditor();
	  if (daad)
	    {
	      wsPanel *wsp = daad->GetWsPanel();
	      if (wsp) 
		{
		  flexiNotebook *fnb = wsp->GetNotebook();
		  if (fnb)
		    {
		      int hotpage =  fnb->GetPageFromWorkspaceHandle( handle );
		      fnb->SetPageText( hotpage, name );
		    }
		}
	    }
	}

      UpdateAllViews(); // update filmstrip, workspaces
    }
}


bool IdePlotDocument::OnClientMessage(void * client_obj_ptr, 
				      int16 message1, 
				      int16 message2,
				      int16 message3, 
				      int16 message4, 
				      int16 message5)
{
  bool wasHandled = true;
  switch (message1)
    {
    case EV_SELECTED_SITE_CHANGE : // 139768
    case EV_LOADED_SITE_CHANGE : // 139768
    case EV_DISPLAY_SITE_CHANGE :
      {
	IdePlotView *viewx = ( IdePlotView*)GetFirstView(); 
	if (viewx)
	  {
	    FlexiDataSource *fds = viewx->GetSiteData(); // pointer to site data object
	    if (fds)
	      {
		SharedMemory::lock shmLock;
		int nn = 0, maxsites = 0;
		Loadboard *lb = (Loadboard*)EV_CURTP->GetActiveLoadboard();
		if (lb) maxsites = lb->GetMaxSite();
		BaseSymbol * objPtr = (BaseSymbol *)client_obj_ptr;
 		int nums = EV_CURTP->GetActiveSites().GetMaxSite();
		if (nums>maxsites) maxsites = nums;
		if (EV_CURTP->GetLoadedSites().GetMaxSite() > maxsites)
		  maxsites = EV_CURTP->GetLoadedSites().GetMaxSite();
		for (nn=1; nn<= maxsites; nn++ )
		  {
		    int v1 = fds->GetSiteState(nn-1); //GetSiteState() is 0 relative...
		    bool sena = EV_CURTP->GetSelectedSites().IsSiteSet(nn);  // site relative
		    bool senl = EV_CURTP->GetLoadedSites().IsSiteSet(nn); //VG check both 139768 
		    if ( ! (senl && sena) )
		      fds->SetSiteUnloaded ((SITE)nn); //SetSiteUnloaded takes a 1 relative site, and subtracts 1.
		    else
		      {
			if ( v1 == SiteDataSource::SITE_NOT_DEFINED ) //if turned off, turn back on.
			  fds->SetChecked (nn-1, true, false);  // SetChecked is 0 relative
		      }
		  }
		fds->CheckAllSame(true);
	      }
	  }
      }
      break;
    default : 
      wasHandled = false;
      break;
      //         cout << "OnClientMessage:" << client_obj_ptr << " [1]=" << message1;
      //         cout << " [2]=" << message2;
      //         cout << " [3]=" << message3 << " [4]=" << message4 << " [5]=" << message5;
      //         cout << endl;
      //         cout << "MESSAGE NOT HANDLED" << endl;
      //         wasHandled = false;
    } // end switch    switch (message1)
  return wasHandled;
}













///////////////////////////////////////////////////////////////////
//
// IdePlotPrintout - Printing support
//
///////////////////////////////////////////////////////////////////


IMPLEMENT_ABSTRACT_CLASS (IdePlotPrintout, UnisonPrintout)


wxPrintout *IdePlotView::OnCreatePrintout()
{
  IdeApplication *app = (IdeApplication *)wxTheApp;
  daadPanel* daad = ( daadPanel*)this->GetEditor();
  wxString Name = "Data Analysis";
  if (daad )
    {
      wxImage screenshot = app->TakeScreenshot( m_panel ); // take the picture now...
      if (screenshot.IsOk()) 
	{
	  wxString titl = "Printing";
	  wxString headr = "LTX Credence Corporation";
	  wxString footr = wxDateTime::UNow().FormatISODate();
	  footr.append ("  ");
	  footr.append (wxDateTime::UNow().FormatISOTime());
	  IdePlotPrintout *rval = new IdePlotPrintout( daad,
						       titl,
						       headr,
						       footr, 
						       screenshot );
	  return(rval);
	}
      else 
	wxLogMessage(wxT("IdePlotView::OnCreatePrintout() screenshot was not ok "));
    }
  return NULL;
}

 

IdePlotPrintout::IdePlotPrintout( daadPanel* panelCtrl,
				  const wxString& title, 
				  wxString header_arg, 
				  wxString footer_arg,
				  const wxImage &imag )
  : UnisonPrintout( panelCtrl->GetewView()->GetDocumentManager(), title, header_arg, footer_arg ),
    m_panel(panelCtrl),
    m_drawRect(), 
    m_minPage(1),
    m_maxPage(1),
    mypage_bitmap(imag) 
{
  // get font for header/footer
  int fontSize = 11;
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  if (frame)
    fontSize = frame->GetSettings()->GetLong("/TextEditor/FontSize");
  wxFont headerFont = wxFont(fontSize, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_LIGHT);
  SetFont (headerFont);
}

bool IdePlotPrintout::OnPrintPage(int page)
{
  return DrawPage( GetDC(), page );
}

bool IdePlotPrintout::HasPage(int page)
{
  return(page >= m_minPage && page <= m_maxPage);
}

void IdePlotPrintout::GetPageInfo(int *minPage, int *maxPage, int *selPageFrom, int *selPageTo)
{
  *minPage = m_minPage;
  *maxPage = m_maxPage;
  *selPageFrom = m_minPage;
  *selPageTo = m_maxPage;
}
//
// Return a wxRect representing the drawable area of the page minus  
// the space used by the header, footer and page number.
wxRect IdePlotPrintout::GetDrawRect ()
{
  SetScale();
  //calc header,footer,pagenum heights!
  int width = m_pageRect.GetWidth();
  int height = m_pageRect.GetHeight() - m_headerHeight - m_footerHeight - m_pageNumberHeight;
  int xx = m_pageRect.GetLeft();
  int yy = m_pageRect.GetTop() + m_headerHeight;
  return wxRect(xx, yy, width, height);
}

//
// Print the header and footer to the DC
// modifies 
void IdePlotPrintout::PrintHeaderFooter(int page)
{
  SetScale();

  wxDC *dc = GetDC();
  if (!dc) return;

  int countHeight = 0;
  int fontSize = 11;
  wxCoord width, height, descent, yLoc;
  
  wxFont origFont = dc->GetFont();
  dc->SetFont(m_font);
  
  if (!m_header.IsEmpty())
    {
      dc->GetTextExtent( m_header, &width, &height, &descent);  
      m_headerHeight = height+descent;  // use this later
      dc->DrawText (m_header, 0, 0); // margin is already figured into the origin  
                     // of the device context, so we don't have to worry about it.
    }
  
  if ( page >= 0 )
    {
      wxString pageNumber = wxString::Format ("Page %d", page);
      dc->GetTextExtent(pageNumber, &width, &height, &descent);   // find the width of the page number
      m_pageNumberHeight = height+descent;          // use this later
      yLoc = m_pageRect.GetBottom() - height - descent; // calculate the y location of the page number
      dc->DrawText (pageNumber, (m_pageRect.GetWidth() - width) / 2, yLoc); // center the page number
      countHeight = m_pageRect.GetBottom() - m_pageNumberHeight;
    }
  
  if (!m_footer.IsEmpty())
    {
      dc->GetTextExtent(m_footer, &width, &height, &descent); // get the height of the footer expression
      m_footerHeight = height+descent;          // use this later
      yLoc = countHeight - height - descent;    // position footer at the bottom of the height allocated to it.
      dc->DrawText (m_footer, 0, yLoc);         //  minus the height required to print the footer itself
    }
  
  dc->SetFont (origFont);
}

// Guaranteed to be before any other functions are called
void IdePlotPrintout::SetScale()
{
  wxPageSetupData *psd = new wxPageSetupDialogData;
  if ( psd )
    {
      psd->SetMarginTopLeft (wxPoint(10,10));     // init margins to half a centimeter
      psd->SetMarginBottomRight (wxPoint(10,10));
      MapScreenSizeToPageMargins (*psd);                 // set the userscale and margins
      m_pageRect = GetLogicalPageMarginsRect(*psd);      // get the drawable page area
    }
}

//
// printout a single page
bool IdePlotPrintout::DrawPage( wxDC *dc, int page)
{
  CalculatePagination();
  PrintHeaderFooter(page); // header, footer and page number

  if ( mypage_bitmap.Ok() )
    {
      // auto portrait it... find out if its wide or tall...
      int target_height = m_drawRect.height-m_footerHeight;
      int target_width = m_drawRect.width;
      if ( mypage_bitmap.GetWidth() > mypage_bitmap.GetHeight() ) // wide load, make it tall
	{
	  wxImage yes90 = mypage_bitmap.Rotate90(); // flip it over so the wide part is the long way
	  // and fit it
	  
	  // we may need to do a better job at preserving the aspect ratio here,
	  // instead of just using the available space... more math prolly.
	  double dscale=0.0, sx = (double)(1.00 * (double)target_width/(double) yes90.GetWidth() );
	  double sy = (double)(1.00 * (double)target_height/(double) yes90.GetHeight() );
	  dscale = (sx < sy)?sx:sy;
	  int xsz = (int)(dscale*(double) yes90.GetWidth() );
	  int ysz = (int)(dscale*(double) yes90.GetHeight() );
	  if (yes90.IsOk())
	    {
	      // yes90 = yes90.Scale ( target_width, target_height, wxIMAGE_QUALITY_HIGH); // boom
	      yes90 = yes90.Scale ( xsz, ysz, wxIMAGE_QUALITY_HIGH); // boom
	      wxBitmap foo1 ( yes90 ); // conver the image to a bitmap
	      if ( foo1.Ok() )
		{
		  int xoff = (target_width - yes90.GetWidth() ) /2;
		  dc->DrawBitmap( foo1, xoff, m_headerHeight );
		}
	    }
	}
      else // its tall.
	{
	  // we may need to do a better job at preserving the aspect ratio...
	  double dscale=0.0, sx = (double)(1.00 * (double)target_width/(double)mypage_bitmap.GetWidth() );
	  double sy = (double)(1.00 * (double)target_height/(double)mypage_bitmap.GetHeight() );
	  dscale = (sx < sy)?sx:sy;
	  int xsz = (int)(dscale*(double)mypage_bitmap.GetWidth() );
	  int ysz = (int)(dscale*(double)mypage_bitmap.GetHeight() );
 	  
	  // wxImage yes91 = mypage_bitmap.Scale (target_width, target_height, wxIMAGE_QUALITY_HIGH);
	  wxImage yes91 = mypage_bitmap.Scale (xsz, ysz, wxIMAGE_QUALITY_HIGH);
	  wxBitmap foo2 ( yes91 ); // conver the image to a bitmap
	  if ( foo2.Ok() )
	    {
	      int xoff = (target_width - yes91.GetWidth() ) /2;
	      dc->DrawBitmap( foo2, xoff, m_headerHeight );
	    }
	}
    }
  else 
    wxLogMessage(wxT("IdePlotPrintout::DrawPage() screenshot was not ok "));
  
  return false;
}

//
// Determine how many pages are in our printout.
void IdePlotPrintout::CalculatePagination()
{
  // get the drawable area of the screen after headers and footers
  m_drawRect = GetDrawRect();
}

void IdePlotPrintout::OnPreparePrinting()
{
  CalculatePagination();
}


 






