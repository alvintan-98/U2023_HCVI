
#ifndef ICONSUPPORTH
#include <IconSupport.h>
#endif
#ifndef EWOBJECTFINDER_H
#include <ewObjectFinder.h>
#endif
#ifndef UTILITY_H
  #include <utility.h>
#endif

int ev_type2mini ( ev_type objtype, stgcore::Privacy privacy )
{  
  switch ( objtype )
    {
    case EV_MASK : return privacy == stgcore::Privacy::Private ? MINI_16x16_LOCK : MINI_MASK;    
    case EV_LEVELS: return privacy == stgcore::Privacy::Private ? MINI_16x16_LOCK : MINI_LEVELS; 
    case EV_PIN_STATE : return MINI_PINSTATE;  
    case EV_MSD_OBJ: return MINI_MSD;      
    case EV_MEMORY_BITMAP : return MINI_MEMBIT;  
    case EV_TI_PATTERN : return privacy == stgcore::Privacy::Private ? MINI_16x16_LOCK : MINI_PAT;      
    case EV_PIN_GROUP: return MINI_PINGROUP; 
    case EV_EXPR_OBJECT: return MINI_EXPR;    
    case EV_LOADBOARD : return MINI_ADAPTER;  
    case EV_AXIS : return privacy == stgcore::Privacy::Private ? MINI_16x16_LOCK : MINI_AXIS;     
    case EV_CALIBRATION : return MINI_CAL;      
    case EV_LOG : return MINI_LOG;      
    case EV_PIN : return MINI_PIN;      
    case EV_PIN_TYPE : return MINI_PINTYPE;  
    case EV_PLOT : return MINI_PLOT; 
    case EV_SHMOO: return privacy == stgcore::Privacy::Private ? MINI_16x16_LOCK : MINI_PLOT; 
    case EV_ETEST : return privacy == stgcore::Privacy::Private ? MINI_16x16_LOCK : MINI_TEST;     
    case EV_CTEST : return privacy == stgcore::Privacy::Private ? MINI_16x16_LOCK : MINI_CTEST;     
    case EV_UTEST : return privacy == stgcore::Privacy::Private ? MINI_16x16_LOCK : MINI_TEST;     
    case EV_SPEC : return privacy == stgcore::Privacy::Private ? MINI_16x16_LOCK : MINI_SPEC;       
    case EV_UWAVEFORM_TABLE : return privacy == stgcore::Privacy::Private ? MINI_16x16_LOCK : MINI_WAV;     
    case EV_ALIAS_MAP : return privacy == stgcore::Privacy::Private ? MINI_16x16_LOCK : MINI_ALIASMAP;
    case EV_FORMAT_SET : return MINI_FORMAT_SET; 
    case EV_BIN : return MINI_BIN;
    case EV_BIN_MAP : return MINI_BINMAP;
    case EV_NEW_FLOW : return MINI_FLOW;
    case EV_TEST_OPTIONS : return privacy == stgcore::Privacy::Private ? MINI_16x16_LOCK : MINI_OPVAR;
    case EV_SUBFLOW : return privacy == stgcore::Privacy::Private ? MINI_16x16_LOCK : MINI_SUBFLOW;
    case EV_SHARED_SUBFLOW : return privacy == stgcore::Privacy::Private ? MINI_16x16_LOCK : MINI_SUBFLOWI;
  	case EV_EXTERNAL_REF : return privacy == stgcore::Privacy::Private ? MINI_16x16_LOCK : MINI_EXTREF;
  	case EV_PAT_SETUP: return privacy == stgcore::Privacy::Private ? MINI_16x16_LOCK : MINI_PATSETUP;
  	case EV_SYNC_REFERENCE: return MINI_SYNC_REF;
    case EV_FUNCTION_CALL: return privacy == stgcore::Privacy::Private ? MINI_16x16_LOCK : MINI_FUNCCALL;
    case EV_MID_FUNC_DESCRIPTOR:return MINI_EXEC;
    case EV_MID_TM_FAMILY: return MINI_EXEC;
    case EV_APPL_LIB: return privacy == stgcore::Privacy::Private ? MINI_16x16_LOCK : MINI_APPLIB;
    case EV_IMM_MODE: return MINI_IMMMODE;
    case EV_MARGIN: return privacy == stgcore::Privacy::Private ? MINI_16x16_LOCK : MINI_MARGIN;
    case EV_BREAKPOINT: return MINI_BREAKPOINT;
    case EV_MEMORY_DESCRIPTOR: return MINI_MEMORY_DESC;
    case EV_WAFER_DESCRIPTOR: return MINI_WAFER;
    case EV_WFCAPTURE: return MINI_CAPTURE;
    case EV_WFC_TABLE: return MINI_WFDATALOG;
    case EV_PATTERN_DEBUG: return MINI_PAT_DEBUG;
    case EV_GDT: return MINI_GDT;
    case EV_PARAM: return MINI_PARAM;
    case EV_LIMIT_STRUCT: return privacy == stgcore::Privacy::Private ? MINI_16x16_LOCK : MINI_LIMITTABLE;
    case EV_LIMIT_TABLE: return privacy == stgcore::Privacy::Private ? MINI_16x16_LOCK : MINI_LIMITTABLE;
    case EV_SERMAP: return MINI_SERMAP;
    case EV_TESTGROUP : return privacy == stgcore::Privacy::Private ? MINI_16x16_LOCK : MINI_TEST;    
    case EV_CTESTGROUP : return privacy == stgcore::Privacy::Private ? MINI_16x16_LOCK : MINI_CTEST;    
    case EV_SHARED_FLOWNODE : return privacy == stgcore::Privacy::Private ? MINI_16x16_LOCK : MINI_OBJECT;
    case EV_DEVICE_SETUP : return privacy == stgcore::Privacy::Private ? MINI_16x16_LOCK : MINI_DEVICE_SETUP;
    case EV_NOTHING :
    default :
      return MINI_OBJECT; 
    }
}

const char **mini2xpm( int minival )
{
  switch ( minival )
    {
    case MINI_MASK : return cell_mask_xpm;
    case MINI_MARGIN : return cell_margin_xpm;
    case MINI_LEVELS : return cell_levels_xpm;

    // 146644 MEM 02-12-2013 for UDIG removed  MINI_PSEQ 

    case MINI_PINSTATE : return cell_pinstate_xpm;

    // 146644 MEM 02-12-2013 removed cell_uflow_xpm;  
    // 146644 MEM 02-12-2013 removed cellcad_bm;
    case MINI_MSD : return  cell_msd_xpm;
    case MINI_PATSETUP: return cell_pat_setup_xpm;
    case MINI_OBJECT : return  cell_object_xpm;
    case MINI_MEMBIT : return cell_membit_xpm;
    case MINI_PAT : return cell_pat_xpm;
    case MINI_PINGROUP: return  cell_pingroup_xpm;
    case MINI_EXPR : return cell_expression_xpm;
    case MINI_ADAPTER : return cell_adapter_xpm;
    case MINI_AXIS : return cell_axis_xpm;
    case MINI_CAL : return cell_cal_xpm;
    case MINI_LOG : return cell_log_xpm;
    case MINI_PIN  : return cell_pin_xpm;
    case MINI_PINTYPE : return cell_pintype_xpm;
    case MINI_PLOT : return cell_plot_xpm;
    case MINI_TEST : return cell_test_xpm;
    case MINI_INH_TEST : return inh_test;
    case MINI_LOCKED_TEST: return cell_locked_test_xpm;
    case MINI_LOCKED_FUNCCALL: return cell_locked_func_call;
    case MINI_LOCKED_INH_TEST: return locked_inh_test;
    case MINI_SPEC  : return cell_spec_xpm;
    // 146644 MEM 02-12-2013 for UDIG removed  MINI_THREAD 
    // 146644 MEM 02-12-2013 removed  MINI_TRIGGER 
    case MINI_WAV : return cell_wav_xpm;
    case MINI_ALIASMAP : return cell_aliasmap_xpm;
    case MINI_FORMAT_SET: return format_set_xpm; // 147751 MEM 2013-04-22
    case MINI_BIN  : return cell_bin_xpm;
    case MINI_BINMAP : return cell_binmap_xpm;
    case MINI_FLOW : return cell_flow_xpm;
    case MINI_OPVAR : return cell_opvar_xpm;
    // 146644 MEM 02-12-2013 for UDIG removed MINI_PATTERNMAP
    case MINI_SUBFLOW : return cell_subflow_xpm;
    case MINI_SUBFLOWI : return cell_subflowi_xpm;
    case MINI_EXTREF : return cell_extref_xpm;
    case MINI_ENUM : return enum_list_xpm;
    case MINI_CPP : return cpp_xpm;
	  case MINI_BOOLEAN : return boolean_xpm; 
	  case MINI_SYNC_REF: return cell_sync_ref_xpm;
    case MINI_FUNCCALL: return cell_funccall_xpm;
    case MINI_EXEC: return cell_exec_xpm;
    case MINI_APPLIB: return cell_applib_xpm;
    case MINI_DIRTY_APPLIB: return dirty_applib_xpm;
    case MINI_IMMMODE: return cell_immmode_xpm;
    case MINI_DIRTY_IMMMODE: return dirty_immmode_xpm;

    // 146644 MEM 02-12-2013 for UDIG removed  MINI_TIME_SET 

    case MINI_BREAKPOINT: return breakpoint_xpm;

    // 146644 MEM 02-12-2013 for UDIG removed  MINI_PAT_GROUP

    case MINI_MEMORY_DESC: return memory_xpm;
    case MINI_WAFER: return wafer_xpm;
      // 146644 MEM 02-12-2013 removed MINI_ECONTEXT
    case MINI_CAPTURE: return icosetup_xpm;
    case MINI_WFDATALOG: return icodlog_xpm;
    case MINI_PAT_DEBUG: return pat_debug_xpm;
    case MINI_GDT: return gdt_xpm;

    // 146644 MEM 02-12-2013 for UDIG removed MINI_SIGNAL_HDR
    // 
    // 146644 MEM 02-12-2013 removed MINI_HARDWARE
    // 
    case MINI_PARAM: return param_xpm;
    case MINI_LIMITTABLE: return limittable_xpm;
    case MINI_GLOBAL_PATH: return search_path_xpm;
    case MINI_SERMAP: return sermap_xpm;
    case MINI_CTEST: return ctest_xpm;
    case MINI_LOCKED_CTEST: return locked_ctest_xpm;
    case MINI_EYE: return eye_xpm;
    case MINI_12x12_LOCK: return lock_12x12_xpm;
    case MINI_UNLOCK: return unlock_xpm;
    case MINI_EMPTY: return empty_xpm;
    case MINI_16x16_LOCK: return lock_16x16_xpm;
    case MINI_DEVICE_SETUP: return DEVICE_SETUP_xpm;
	default :
      return cell_object_xpm;
    }
}


// xbitmaps from /vobs/src/4gl_tools/utest_motif/toobars.cxx 

/* XPM */
const char *expr_on[]={
"95 20 6 1",
"b c #000000",
"d c #0033cc",
"a c #303030",
". c none",
"c c #ffffcc",
"# c #ffffff",
"...............................................................................................",
"...............................................................................................",
"...............................................................................................",
"...............................................................................................",
"..##########a..................................................................................",
"..#ccccccccca....bbbbbb........................bb.bb.....bbbbbbb...............................",
"..#ccccccccca....bbbbbbb.......................bb.bb.....bbbbbbb...............................",
"..#cccccccdca....bb...bb..bbbb...bbbb...bb..bb.bbbbbb....bb.....bb..bb.bbbbbb..bbbb............",
"..#cdccccddca....bb...bb.bbbbbb.bbbbbb..bb..bb.bb.bb.....bbbbbb..bbbb..bbbbbbb.bbbb............",
"..#cddccddcca....bbbbbb..bb..bb.bbb.....bb..bb.bb.bb.....bbbbbb..bbbb..bb...bb.bb..............",
"..#ccddcddcca....bbbbbbb.bbbbbb..bbbb...bb..bb.bb.bb.....bb.......bb...bb...bb.bb..............",
"..#cccddcccca....bb...bb.bb........bbb..bb..bb.bb.bb.....bb......bbbb..bb...bb.bb..............",
"..#ccccdcccca....bb...bb.bbbbbb.bbbbbb..bbbbbb.bb.bb.....bbbbbbb.bbbb..bbbbbbb.bb...bb.bb.bb...",
"..#ccccccccca....bb...bb..bbbb...bbbb....bbbbb.bb.bbb....bbbbbbbbb..bb.bbbbbb..bb...bb.bb.bb...",
"..#aaaaaaaaaa..........................................................bb......................",
".......................................................................bb......................",
"...............................................................................................",
"...............................................................................................",
"...............................................................................................",
"..............................................................................................."};

/* XPM */
const char *expr_off[]={
"95 20 4 1",
"b c #000000",
"a c #303030",
". c none",
"# c #ffffff",
"...............................................................................................",
"...............................................................................................",
"...............................................................................................",
"...............................................................................................",
"...............................................................................................",
"...##########a...bbbbbb........................bb.bb.....bbbbbbb...............................",
"...#.........a...bbbbbbb.......................bb.bb.....bbbbbbb...............................",
"...#.........a...bb...bb..bbbb...bbbb...bb..bb.bbbbbb....bb.....bb..bb.bbbbbb..bbbb............",
"...#.........a...bb...bb.bbbbbb.bbbbbb..bb..bb.bb.bb.....bbbbbb..bbbb..bbbbbbb.bbbb............",
"...#.........a...bbbbbb..bb..bb.bbb.....bb..bb.bb.bb.....bbbbbb..bbbb..bb...bb.bb..............",
"...#.........a...bbbbbbb.bbbbbb..bbbb...bb..bb.bb.bb.....bb.......bb...bb...bb.bb..............",
"...#.........a...bb...bb.bb........bbb..bb..bb.bb.bb.....bb......bbbb..bb...bb.bb..............",
"...#.........a...bb...bb.bbbbbb.bbbbbb..bbbbbb.bb.bb.....bbbbbbb.bbbb..bbbbbbb.bb...bb.bb.bb...",
"...#aaaaaaaaaa...bb...bb..bbbb...bbbb....bbbbb.bb.bbb....bbbbbbbbb..bb.bbbbbb..bb...bb.bb.bb...",
".......................................................................bb......................",
".......................................................................bb......................",
"...............................................................................................",
"...............................................................................................",
"...............................................................................................",
"..............................................................................................."};



const char *error_result_expr[]={
"95 20 2 1",
"# c #000000",
". c #ff0000",
"...............................................................................................",
"...............................................................................................",
"...............................................................................................",
"...............................................................................................",
"...............................................................................................",
"..####...####....######........................##.##.....#######...............................",
".##..##.##..##...#######.......................##.##.....#######...............................",
".....##.....##...##...##..####...####...##..##.######....##.....##..##.######..####............",
"....##.....##....##...##.######.######..##..##.##.##.....######..####..#######.####............",
"...##.....##.....######..##..##.###.....##..##.##.##.....######..####..##...##.##..............",
"...##.....##.....#######.######..####...##..##.##.##.....##.......##...##...##.##..............",
".................##...##.##........###..##..##.##.##.....##......####..##...##.##..............",
"...##.....##.....##...##.######.######..######.##.##.....#######.####..#######.##...##.##.##...",
"...##.....##.....##...##..####...####....#####.##.###....#########..##.######..##...##.##.##...",
".......................................................................##......................",
".......................................................................##......................",
"...............................................................................................",
"...............................................................................................",
"...............................................................................................",
"..............................................................................................."};


const char *expr_no_flow[]={
"95 20 4 1",
"b c #000000",
"a c #303030",
". c #909090",
"# c #ffffff",
"...............................................................................................",
"...............................................................................................",
"...............................................................................................",
"...............................................................................................",
"...............................................................................................",
"...##########a...bbbbbb........................bb.bb.....bbbbbbb...............................",
"...#.........a...bbbbbbb.......................bb.bb.....bbbbbbb...............................",
"...#.........a...bb...bb..bbbb...bbbb...bb..bb.bbbbbb....bb.....bb..bb.bbbbbb..bbbb............",
"...#.........a...bb...bb.bbbbbb.bbbbbb..bb..bb.bb.bb.....bbbbbb..bbbb..bbbbbbb.bbbb............",
"...#.........a...bbbbbb..bb..bb.bbb.....bb..bb.bb.bb.....bbbbbb..bbbb..bb...bb.bb..............",
"...#.........a...bbbbbbb.bbbbbb..bbbb...bb..bb.bb.bb.....bb.......bb...bb...bb.bb..............",
"...#.........a...bb...bb.bb........bbb..bb..bb.bb.bb.....bb......bbbb..bb...bb.bb..............",
"...#.........a...bb...bb.bbbbbb.bbbbbb..bbbbbb.bb.bb.....bbbbbbb.bbbb..bbbbbbb.bb...bb.bb.bb...",
"...#aaaaaaaaaa...bb...bb..bbbb...bbbb....bbbbb.bb.bbb....bbbbbbbbb..bb.bbbbbb..bb...bb.bb.bb...",
".......................................................................bb......................",
".......................................................................bb......................",
"...............................................................................................",
"...............................................................................................",
"...............................................................................................",
"..............................................................................................."};


// xbitmaps from /vobs/src/4gl_tools/utest_motif/enVisionInit.cxx 
//
//xx  adapter_board_pix 	GCM_BLACK,		GCM_WHITE
const char *cell_adapter_xpm[]={
"16 16 2 1",
". c #000000",
"# c #00ff00",
"................",
"................",
"................",
"................",
"................",
".#............#.",
".##############.",
".##############.",
"..##.######.##..",
"..#...####...#..",
"...#.#....#.#...",
"....#......#....",
"................",
"................",
"................",
"................"};

//xx  axis_object_pix 	fg=GCM_WHITE		bg=ICON_BLUE_COLOR
const char *cell_axis_xpm[]={
"16 16 2 1",
"# c #008080",
". c #ffffff",
".......#........",
".....#####......",
".....#####......",
"......###.......",
"......###.......",
"......###.......",
"......###.......",
".......#........",
".......#........",
".######.##......",
".#####...####...",
"..####....#####.",
".####.....#####.",
"...##.....####..",
"...........##.#.",
"................"};


//x  calibration_pix 	GCM_BLACK,		GCM_WHITE
const char *cell_cal_xpm[]={
"16 16 3 1",
"# c None",
"a c #000000",
". c #ffffff",
".###############",
"################",
"################",
"################",
"################",
"################",
"###aaa##aa##a###",
"##a#####aa##a###",
"##a####a#aa#a###",
"###aaa#a##a#aaa#",
"################",
"################",
"################",
"################",
"################",
"################"};

//xx  levels_object_pix 	ICON_GREY_COLOR,	ICON_YELLOW_COLOR
const char *cell_levels_xpm[]={
"16 16 3 1",
". c #646464",
"a c #ffff00",
"# c #ffffff",
"................",
"..#..#..#..#..#.",
"................",
"....aaaaaaaa....",
"..#.aaaaaaaa..#.",
"....aa....aa....",
"....aa....aa....",
"..#.aa..#.aa..#.",
"....aa....aa....",
"....aa....aa....",
"..#.aa..#.aa..#.",
".aaaaa....aaaaa.",
".aaaaa....aaaaa.",
"..#..#..#..#..#.",
"................",
"................"};


//x  log_pix 		GCM_BLACK,		GCM_WHITE
const char *cell_log_xpm[]={
"16 16 2 1",
"# c None",
". c #000000",
".############...",
"..#.######.##...",
"..############..",
"...#.#######.#..",
"...############.",
"...#.###.###..#.",
"...#.##.#.#.###.",
"...#.##.#.#.###.",
"...#.##.#.#.#.#.",
"...#..##.###.##.",
"..#############.",
"..#############.",
"..##.#######.##.",
"..#############.",
".##.#######.##..",
".############..."};

//xx  mask_object_pix 	GCM_WHITE,		GCM_BLACK
const char *cell_mask_xpm[]={
"16 16 2 1",
"# c #000000",
". c #ffffff",
"................",
"................",
"................",
"................",
".#..............",
".####.......###.",
".#######.#######",
".##..###########",
".##..#####...##.",
".##.######...##.",
"..####..###.##..",
"...##....#####..",
"..........##....",
"................",
"................",
"................"};

//x  mem_bitmap_pix 	GCM_BLACK,		ICON_MAUVE_COLOR
const char *cell_membit_xpm[]={
"16 16 2 1",
"# c None",
". c #000000",
"...###...###...#",
"...###...###...#",
"...###...###...#",
"###...###...####",
"###...###...####",
"###...###...####",
"...###...###...#",
"...###...###...#",
"...###...###...#",
"###...###...####",
"###...###...####",
"###...###...####",
"...###...###...#",
"...###...###...#",
"...###...###...#",
"################"};

//xx  msd_object_pix 	ICON_YELLOW_COLOR,	GCM_BLACK
const char *cell_msd_xpm[]={
"16 16 2 1",
"# c #000000",
". c #ffff00",
"................",
"................",
"................",
"................",
".#...#..##.##...",
".##.##.#...#.#..",
".#.#.#.#...#..#.",
".#.#.#..#..#..#.",
".#...#..#..#..#.",
".#...#...#.#..#.",
".#...#...#.#.#..",
".#...#.##..##...",
"................",
"................",
"................",
"................"};

//xx  pat_object_pix 	GCM_BLACK,		GCM_WHITE
const char *cell_pat_xpm[]={
"16 16 2 1",
"# c None",
". c #000000",
"................",
"..#....##.......",
".##...#..#......",
"..#...#..#......",
"..#...#..#......",
"..#...#..#......",
"..#....##.......",
"................",
".#..#.#.........",
".#..#.#.........",
".####.#.........",
".#..#.#.........",
".#..#.####......",
"................",
"................",
"................"};


const char *memory_xpm[]={
"16 15 30 1",
"# c #000000",
"e c #232323",
"v c #313131",
"y c #363636",
"j c #373737",
"z c #383838",
"o c #3a3a3a",
"q c #404040",
"c c #6c6c6c",
"t c #797979",
"d c #7a7a7a",
"h c #7d7d7d",
"u c #878787",
"i c #8a8a8a",
"g c #b7b7b7",
"w c #b8b8b8",
"s c #bababa",
"f c #bbbbbb",
"k c #bdbdbd",
"m c #c1c1c1",
"r c #c4c4c4",
"p c #cecece",
"n c #cfcfcf",
"l c #d3d3d3",
"A c #e0e0e0",
"x c #e6e6e6",
"b c #f4f4f4",
"a c #f9f9f9",
"B c #fefefe",
". c #ffffff",
"................",
"................",
"#.#.............",
"#.#..a####b.....",
".#..###cdef.....",
"#.#..g#hijk.####",
"#.#..l#hijm....#",
".....n#hio##..#.",
".....p#hiq##.#..",
"#.#..p#hijr.#...",
"#.#..l#hijk.####",
".#..###hijk.....",
".#...s#tuvw.....",
".#...x#yzoA.....",
".......BB......."};

const char * wafer_xpm[]={
"16 16 4 1",
". c None",
"a c #000000",
"b c #dcdcdc",
"# c #ffffff",
"................",
".....#aa#a......",
"....a#aa#aa.....",
"...#########....",
"..#aa#aa#aa#a...",
".a#aa#aa#aa#aa..",
".#############..",
".aa#bb#aa#aa#a..",
".aa#bb#aa#aa#a..",
".#############..",
"..#aa#aa#aa#a...",
"...aa#aa#aa#....",
"....#######.....",
".....aa#aa......",
"................",
"................"};

const char *breakpoint_xpm[]={
"16 16 151 2",
"au c #ffffff",
"as c #525252",
"am c #6f6f6f",
"at c #cdcdcd",
"ap c #eaeaea",
"an c #fdfdfd",
"ao c #ffffff",
"ai c #adadad",
"al c #656565",
"ar c #9b9b9b",
"aq c #a2a2a2",
".7 c #090909",
"#j c #0e0e0e",
"#U c #101010",
"#. c #111111",
".2 c #151515",
".w c #1a1a1a",
"#s c #212121",
".Q c #262626",
".H c #272727",
"#K c #2b2b2b",
".p c #2c2c2c",
"a. c #2d2d2d",
"#C c #323232",
"#W c #333333",
"#Y c #363636",
"#Q c #3a3a3a",
"#G c #3c3c3c",
"#z c #3d3d3d",
"#A c #424242",
"#8 c #454545",
"#d c #464646",
"#5 c #484848",
"#O c #4a4a4a",
"#R c #565656",
".Z c #575757",
".Y c #595959",
"#F c #5b5b5b",
"#k c #5c5c5c",
"ab c #5f5f5f",
"ac c #606060",
"ah c #626262",
".N c #646464",
"#e c #656565",
".F c #666666",
"#9 c #676767",
"aa c #686868",
"#u c #696969",
".D c #6a6a6a",
".O c #6b6b6b",
"a# c #6c6c6c",
"#6 c #6d6d6d",
"#P c #6e6e6e",
"#N c #6f6f6f",
".A c #707070",
"#Z c #727272",
".z c #737373",
".d c #757575",
".u c #787878",
".q c #797979",
".K c #7a7a7a",
"#t c #7b7b7b",
"ag c #7c7c7c",
"#X c #7d7d7d",
".n c #7f7f7f",
".m c #808080",
".l c #818181",
".J c #838383",
".t c #848484",
".j c #858585",
"#g c #868686",
".I c #878787",
"#v c #888888",
".s c #8a8a8a",
".y c #8b8b8b",
"Qt c #8c8c8c",
".c c #8d8d8d",
"## c #8e8e8e",
".4 c #8f8f8f",
"#T c #909090",
"#M c #939393",
"#x c #949494",
".k c #959595",
"af c #969696",
".B c #979797",
"#7 c #989898",
".L c #9a9a9a",
".v c #9b9b9b",
".i c #9c9c9c",
"ae c #9d9d9d",
"#4 c #9e9e9e",
"#H c #9f9f9f",
".a c #a0a0a0",
".# c #a1a1a1",
"#B c #a2a2a2",
".h c #a3a3a3",
"#0 c #a4a4a4",
".P c #a5a5a5",
".6 c #a7a7a7",
".g c #a8a8a8",
"#I c #a9a9a9",
"aj c #aaaaaa",
"#D c #ababab",
"#2 c #acacac",
".G c #adadad",
"ak c #aeaeae",
".5 c #afafaf",
".o c #b0b0b0",
"#a c #b1b1b1",
"#E c #b2b2b2",
"#1 c #b3b3b3",
"#L c #b4b4b4",
"#y c #b5b5b5",
"ad c #b7b7b7",
".b c #b9b9b9",
"#S c #bbbbbb",
".x c #bebebe",
"#V c #c0c0c0",
".r c #c2c2c2",
"#q c #c3c3c3",
"#3 c #c4c4c4",
"#J c #c5c5c5",
".0 c #c6c6c6",
"#b c #c7c7c7",
"#p c #c8c8c8",
"#l c #c9c9c9",
".X c #cbcbcb",
"#o c #cccccc",
".V c #cecece",
".W c #d0d0d0",
"#f c #d1d1d1",
".f c #d2d2d2",
".1 c #d3d3d3",
".T c #d6d6d6",
".8 c #d9d9d9",
".S c #dadada",
"#c c #dedede",
"#w c #e0e0e0",
"#m c #e1e1e1",
".U c #e2e2e2",
".C c #e3e3e3",
".R c #e9e9e9",
".e c #eaeaea",
"#r c #ededed",
"#i c #eeeeee",
".E c #efefef",
"#h c #f1f1f1",
".9 c #f5f5f5",
".M c #fafafa",
"#n c #fdfdfd",
".3 c #ffffff",
"Qt.#.a.#.#.#.b.c.d.e.f.g.a.h.i.j",
".d.k.l.m.m.n.h.o.p.q.r.s.t.u.v.w",
".l.x.y.z.d.A.B.C.u.D.E.j.j.F.G.H",
".I.#.J.K.K.K.L.g.M.N.r.l.I.O.P.Q",
".m.R.S.T.U.V.W.X.Y.Z.M.0.1.C.S.2",
".K.3.i.4.5.n.6.x.7.8.g.N.s.9.e#.",
".n.3.h###a.j#b#c#d#e#f#gQt#h#i#j",
"#k#l#m.9.3.3#n#o#p.H#q#p#r.3.X#s",
".V#l#t.B#u#v#w#x#y#z.U#A#B.z#C.z",
".3.3.k.m#k.v#D.8#v.O#E#F.s.N#G.A",
".3.3#H.5#I.b#J.z#K.b#L.o#M#N#O#P",
".3.3#v.d#Q#R#S#T#U#V#u#W#X#W#Y#Z",
".3.3#0.B#I#1#2.k#U#y#3#S#4#I#5#6",
".3.3Qt#7#F.t.i.A.d#Q.V#8.P#9a.a#",
".3.3##aaab#9ac#Badaeafag.Aah.zai",
".3.3#yajakalamanaoanapaqarasatau"};

// 146644 MEM 02-12-2013 for UDIG removed  cell_pseq_xpm[]

//xx  pin_groups_pix 	GCM_BLACK,		GCM_WHITE
const char *cell_pingroup_xpm[]={
"16 16 2 1",
". c #000000",
"# c #ffff00",
"................",
".........####...",
".......###...#..",
"......###..#.#..",
".....####.#.#.#.",
".########..#..#.",
".####.###.#.#.#.",
".####.###..#..#.",
".####.###.#.#.#.",
".########..#..#.",
".....####.#.#.#.",
"......###..#..#.",
"........##...#..",
"..........###...",
"................",
"................"};

//x  pin_pix 		GCM_BLACK,		ICON_YELLOW_COLOR
const char *cell_pin_xpm[]={
"16 16 2 1",
". c None",
"# c #000000",
"................",
".........####...",
".......###...#..",
"......###..#.#..",
".....####.#.#.#.",
".########..#..#.",
".####.###.#.#.#.",
".####.###..#..#.",
".####.###.#.#.#.",
".########..#..#.",
".....####.#.#.#.",
"......###..#.#..",
"........##...#..",
"..........###...",
"................",
"................"};

//xx  pin_type_pix 	GCM_BLACK,		GCM_WHITE
const char *cell_pintype_xpm[]={
"16 16 2 1",
"# c #000000",
". c #00ffff",
"................",
".##############.",
".##############.",
".##..........##.",
".##..........##.",
".##...####...##.",
".##..##..##..##.",
".##..#....#..##.",
".##..#....#..##.",
".##..##..##..##.",
".##...####...##.",
".##..........##.",
".##..........##.",
".##############.",
".##############.",
"................"};



const char *cell_margin_xpm[]={
"16 16 73 2",
".f c #000000",
".J c #030303",
".w c #040404",
".m c #0d0d0d",
"#. c #121212",
".8 c #1a1a1a",
".b c #1b1b1b",
".u c #1d1d1d",
".9 c #1f1f1f",
".p c #232323",
".F c #2b2b2b",
"#b c #2c2c2c",
".R c #3a3a3a",
".U c #3e3e3e",
".Q c #414141",
".z c #444444",
".l c #454545",
".6 c #484848",
".k c #4a4a4a",
".D c #4d4d4d",
".W c #4f4f4f",
".V c #505050",
".Y c #515151",
".K c #525252",
".r c #565656",
".v c #585858",
".X c #5a5a5a",
".1 c #5b5b5b",
".t c #5c5c5c",
".Z c #626262",
".s c #656565",
".2 c #6a6a6a",
".N c #6d6d6d",
".7 c #6f6f6f",
".B c #707070",
".C c #747474",
".M c #767676",
".P c #787878",
".I c #7a7a7a",
".g c #7c7c7c",
".O c #7e7e7e",
".H c #7f7f7f",
".A c #808080",
".h c #898989",
".3 c #8a8a8a",
"#c c #8b8b8b",
".S c #969696",
".0 c #9c9c9c",
"## c #9f9f9f",
".a c #a2a2a2",
".G c #a6a6a6",
".j c #a7a7a7",
".i c #a8a8a8",
"#g c #b0b0b0",
".q c #b1b1b1",
".4 c #b3b3b3",
".x c #bfbfbf",
"#a c #c2c2c2",
".y c #cbcbcb",
".e c #cfcfcf",
"#e c #d2d2d2",
"#d c #d3d3d3",
".n c #dcdcdc",
"#f c #e0e0e0",
".o c #e7e7e7",
".L c #e8e8e8",
".# c #ededed",
".T c #eeeeee",
".c c #f4f4f4",
".d c #f5f5f5",
".5 c #f9f9f9",
".E c #fefefe",
"Qt c #ffffff",
"QtQtQtQtQtQtQtQtQtQtQt.#.aQtQtQt",
"QtQtQtQtQtQtQtQtQtQtQt.#.b.cQtQt",
"QtQtQt.d.eQtQtQtQtQtQt.#.f.gQtQt",
"QtQtQt.h.i.j.k.k.k.k.k.l.f.m.nQt",
"QtQt.o.p.i.q.f.f.f.f.f.f.f.f.rQt",
"QtQt.s.t.u.v.f.f.f.f.f.f.f.f.w.x",
"Qt.y.z.A.B.C.f.f.f.f.f.f.f.f.f.D",
".E.k.g.A.A.g.f.f.f.f.f.f.f.f.F.g",
".G.r.A.H.H.I.f.f.f.f.f.f.f.J.K.L",
".M.N.A.H.H.O.P.P.P.P.P.P.Q.R.SQt",
".T.U.A.H.H.g.K.V.V.K.W.X.Y.Z.dQt",
"Qt.0.1.H.H.H.H.A.A.H.2.3.P.4QtQt",
"Qt.5.6.7.8.8.u.9.9.u#.##.r.EQtQt",
"QtQt#a#b#c#d#d#d#d#d#d.T#eQtQtQt",
"QtQt.E.r.iQtQtQtQtQtQtQtQtQtQtQt",
"QtQtQt#f#gQtQtQtQtQtQtQtQtQtQtQt"};

//xx  pinstate_object_pix GCM_BLACK,		ICON_TAN_COLOR
const char *cell_pinstate_xpm[]={
"16 16 2 1",
"# c #000000",
". c #d1b38b",
"..##############",
"..###..#########",
"...##.##########",
"......###..#####",
"....#####.######",
"...##.##.#######",
"...#...#.#######",
"..##.....####..#",
"..#....######.##",
"......##..###.##",
"......##...#.###",
".....##.....####",
".....#.....#.###",
"..........##..##",
".........##....#",
".........#......"};


//x  plot_pix 		GCM_BLACK,		GCM_WHITE
const char *cell_plot_xpm[]={
"16 16 3 1",
"# c None",
"a c #000000",
". c #c3c3c3",
"................",
"###.####.####.##",
"###.####.####.##",
"###.####.####.##",
".......aaa......",
"###.##aa.aa##.##",
"###.##a#a#a##.##",
"###.#a#a.a#a#.##",
"###.#aa#a#aa#.##",
".....a.a.a.a....",
"###.#aa#a#aa#.##",
"###.#a#a.a#a#.##",
"###.a#a#a#a#a.##",
"###a#a#a.a#a#a##",
"###aa#a#a#a#aa##",
"aaaa#a#a.a#a#aaa"};


const char *param_xpm[]={
"16 16 15 1",
"k c #070706",
"i c #11110e",
"m c #27271f",
"h c #3d3d31",
"d c #585846",
"e c #696954",
"c c #7f7f66",
"f c #959577",
"j c #abab89",
"g c #c1c19a",
"# c #d7d7ac",
"l c #ededbe",
". c #f7f7c6",
"b c #ff6633",
"a c #ffffcc",
".##aaaaaaaaaabbb",
"cdedaaaaaaaaaabb",
"cfghaaaaaaaaaaab",
"cdca#.aaaaaaaaaa",
"c#afgiaaaaaaaaaa",
"aaajeka.laaaaaaa",
"aaaeeiach.aaaaaa",
"aaaaaaac#aaaaaaa",
"aaaaaaac#a#.aaaa",
"aaaaaaaaafgiaaaa",
"aaaaaaaaajekaaaa",
"aaaaaaaaaeeiaaaa",
"aaaaaaaaaaa.l.la",
"baaaaaaaaaachieh",
"bbaaaaaaaaac#mam",
"bbbaaaaaaaac#mam"};

//x  spec_pix 		ICON_TAN_COLOR,		GCM_BLACK 
const char *cell_spec_xpm[]={
"16 16 2 1",
"# c #000000",
". c #c0c000",
"................",
"................",
"###############.",
"##########....#.",
"##########....#.",
"##########....#.",
"##########....#.",
"######....#####.",
"######....#####.",
"##########....#.",
"##########....#.",
"######....#####.",
"######....#####.",
"##########....#.",
"##########....#.",
"###############."};

//x  test_pix 		GCM_BLACK,		GCM_WHITE
const char *cell_test_xpm[]={
"16 16 2 1",
". c None",
"# c #000000",
"................",
".......##.......",
"......####......",
".....######.....",
"....########....",
"....########....",
".....######.....",
"......####......",
".......##.......",
"................",
".###.##..##.###.",
"..#..#..#....#..",
"..#..##..#...#..",
"..#..#....#..#..",
"..#..##.##...#..",
"................"};


/* XPM */
const char *inherited_test[]={
"16 16 3 1",
". c None",
"# c #000000",
"a c #68e864",
"................",
".......##.......",
"......####......",
".....######.....",
"....########....",
"....########....",
".....###aaaaaaa.",
"......###aaaaa..",
".......##.aaa...",
"...........a....",
".###.##..##.###.",
"..#..#..#....#..",
"..#..##..#...#..",
"..#..#....#..#..",
"..#..##.##...#..",
"................"};

const char *cell_locked_func_call[]={
"16 16 19 1",
"a c #000000",
"d c #0f0f0f",
"h c #303030",
"m c #404000",
"i c #4f4f4f",
"o c #585858",
"j c #5f5f5f",
"q c #808000",
"f c #808080",
"g c #8f8f8f",
"e c #a0a0a0",
"n c #afafaf",
". c #bfbfbf",
"b c #cfcfcf",
"p c #dcdcdc",
"c c #dfdfdf",
"l c #efefef",
"k c #ffff00",
"# c #ffffff",
"................",
".#############.a",
".########baa##.a",
".#######cdefa#.a",
".#######ga####.a",
".######.ag####.a",
".####aaaaahh##.a",
".######ijhkkh#.a",
".#####lahkmmkh.a",
".#####nakm##mk.a",
".#####aokmmmmkea",
".####paokkkkkkea",
".##paa.okqmmqkea",
".######okkkkkkea",
"........eeeee..a",
"aaaaaaaaaaaaaaaa"};


/* XPM */
const char *inh_test[]={
"16 16 3 1",
". c None",
"# c #000000",
"a c #4df683",
"................",
".......##.......",
"......####......",
".....######.....",
"....########....",
"aaaaaaa#####....",
".aaaaa#####.....",
"..aaa.####......",
"...a...##.......",
"................",
".###.##..##.###.",
"..#..#..#....#..",
"..#..##..#...#..",
"..#..#....#..#..",
"..#..##.##...#..",
"................"};


/* XPM */
const char *locked_inh_test[]={
"16 16 7 1",
". c None",
"# c #000000",
"d c #4ffb9c",
"a c #585858",
"c c #a0a0a0",
"b c #c0c000",
"e c #ffff00",
"................",
".......##..aa...",
"......####abba..",
".....####abaaba.",
"....####aba#.abc",
"ddddddd#aeeeeeec",
".ddddd##aeee#eec",
"..ddd.##aee#eeec",
"...d...#aeeeeeec",
".........aaaaaa.",
".###.##..##.###.",
"..#..#..#....#..",
"..#..##..#...#..",
"..#..#....#..#..",
"..#..##.##...#..",
"................"};


const char *cell_locked_test_xpm[]={
"16 16 7 1",
"c c None",
". c None",
"# c #000000",
"a c #585858",
"d c #a0a0a0",
"b c #c0c000",
"e c #ffff00",
"................",
".......##..aa...",
"......####abba..",
".....####abaaba.",
"....####aba#cabd",
"....####aeeeeeed",
".....###aeee#eed",
"......##aee#eeed",
".......#aeeeeeed",
".......ccaaaaaac",
".###.##..##.###.",
"..#..#..#....#..",
"..#..##..#...#..",
"..#..#....#..#..",
"..#..##.##...#..",
"................"};

// 146644 MEM 02-12-2013 for UDIG removed cell_thread_xpm[]={
// 146644 MEM 02-12-2013 removed cell_trigger_xpm[]=
// 146644 MEM 02-12-2013 removed cell_uflow_xpm[]


//x  wav_object_pix 	GCM_BLACK,		GCM_WHITE
const char *cell_wav_xpm[]={   // 147751 MEM 2013-04-22 changed to the icon used for TimeSets
"16 16 4 1",
"b c #00c000",
". c #00ff00",
"# c #000000",
"a c #ffff00",
"################",
".#.#####.......#",
"###.###.########",
"####.#.##aaaaa##",
"#####.#####a####",
"#####.#####a####",
"#####.#####a####",
"#####.#####a####",
"####.#.##aaaaa##",
"###.###.########",
".#.#####.......#",
"################",
"#######.########",
"#######..#b##b##",
"#######.##b#bb##",
"################"};


// format set // 147751 MEM 2013-04-22
const char *format_set_xpm[]={
"16 16 4 1",
". c #000000",
"# c #808000",
"b c #c0c000",
"a c #ffff00",
"................",
".....#aaaaaaa#..",
".....a.......a..",
"....#aaaaaaaaa..",
"....ab.......ba.",
"...#a.........b#",
"aaaa....a.a....a",
".........a......",
".........a......",
".........a......",
"aa.aa.aa.a.aa.aa",
".........a......",
".........a......",
".........a......",
"........a.a.....",
"................"};
// aliasmap
const  char *cell_aliasmap_xpm[]={
"16 16 3 1",
". c None",
"# c #000000",
"a c #585858",
"................",
"....##...aaaa...",
"...#..#..a..a...",
"...####..a..a...",
"...#..#.aa..aa..",
"................",
"....##..a.......",
"...#..#.a.......",
"...#..#..a......",
"....##...aaaaa..",
"................",
"....#....aaaaa..",
"....#....a......",
"....#...a.......",
"....#...a.......",
"................"};


// bin
const char *cell_bin_xpm[]={
"16 16 3 1",
". c None",
"# c #000000",
"a c #a0a0a0",
"................",
"................",
"................",
"................",
".##############.",
".##############.",
".##############.",
"..############a.",
"..############a.",
"..############a.",
"...##########a..",
"...##########a..",
"....aaaaaaaaa...",
"................",
"................",
"................"};

// binmap
const char *cell_binmap_xpm[]={
"16 16 3 1",
". c None",
"# c #000000",
"a c #808080",
"................",
"..####..a.a.a...",
"..####...a.a.a..",
"...##...........",
"................",
"................",
"..####..a.a.a...",
"..####...a.a.a..",
"...##...........",
"................",
"................",
"..####..a.a.a...",
"..####...a.a.a..",
"...##...........",
"................",
"................"};

// flow 
const  char *cell_flow_xpm[]={
"16 16 3 1",
". c None",
"# c #000000",
"a c #dcdcdc",
"................",
".....#####......",
".....#####......",
"......a#........",
".......#........",
"......###.......",
".....#####......",
".#############..",
".#...#####...#..",
".#....###....#..",
".#.....#.....#..",
".#.....#.....#..",
"###...###...###.",
"###...###...###.",
".#.....#.....#..",
"................"};

// opvar 
const  char *cell_opvar_xpm[]={
"16 16 3 1",
"# c None",
"a c #008080",
". c #dcdcdc",
"################",
"################",
"################",
"#####aa##aaa####",
"####a##a#a##a###",
"####a##a#aaa####",
"####a##a#a######",
"#####aa##a######",
"################",
"#a##a##aa##aa###",
"#a##a#a##a#a#a##",
"##aa##aaaa#aa###",
"##aa##a##a#a#a##",
"################",
"################",
"################"};

// 146644 MEM 02-12-2013 for UDIG removed cell_patternmap_xpm[]


// subflow
const char *cell_subflow_xpm[]={
"16 16 3 1",
". c None",
"a c #000000",
"# c #808080",
"................",
".....#####......",
".....#####......",
".......#........",
".......a........",
"......aaa.......",
".....aaaaa......",
"..##aaaaaaa###..",
"..#..aaaaa...#..",
"..#...aaa....#..",
"..#....a.....#..",
"..#....#.....#..",
".###..###...###.",
".###..###...###.",
"..#....#.....#..",
"................"};

// subflowinstance
const char *cell_subflowi_xpm[]={
"16 16 3 1",
". c None",
"a c #800080",
"# c #808080",
"................",
".....#####......",
".....#####......",
".......#........",
".......a........",
"......aaa.......",
".....aaaaa......",
"..##aaaaaaa###..",
"..#..aaaaa...#..",
"..#...aaa....#..",
"..#....a.....#..",
"..#....#.....#..",
".###..###...###.",
".###..###...###.",
"..#....#.....#..",
"................"};


const char * cell_sync_ref_xpm[]={
"16 16 6 1",
"d c #000000",
"# c #0000c0",
"c c #008000",
"b c #c00000",
". c #dcdcdc",
"a c #ffffff",
"..#a#....bab....",
".##a##..bbabb...",
"###a###bbbabbb..",
"aaaa###aaaabbb..",
"#######bbbbbbb..",
".#####..bbbbb...",
"..###....bbb....",
"...cac....dad...",
"..ccacc..ddadd..",
".cccacccdddaddd.",
".aaaacccaaaaddd.",
".cccccccddddddd.",
"..ccccc..ddddd..",
"...ccc....ddd...",
"................",
"................"};


const char *cell_funccall_xpm[] = {
"16 16 14 1",
"a c #000000",
"e c #0f0f0f",
"k c #2f2f2f",
"h c #4f4f4f",
"g c #5f5f5f",
"c c #7f7f7f",
"f c #8f8f8f",
"j c #afafaf",
". c #bfbfbf",
"b c #cfcfcf",
"l c #dcdcdc",
"d c #dfdfdf",
"i c #efefef",
"# c #ffffff",
"................",
".#############.a",
".########bac##.a",
".#######debac#.a",
".#######fg####.a",
".######.af####.a",
".####aaaaaaa##.a",
".######hg#####.a",
".#####iad#####.a",
".#####jk######.a",
".#####g.######.a",
".####lg#######.a",
".##lag.#######.a",
".#############.a",
"...............a",
"aaaaaaaaaaaaaaaa"};

const char *cell_pat_setup_xpm[] = {
"16 16 3 1",
". c #dcdcdc",
"a c #0000c0",
"# c #c000c0",
".###.....###.###",
".#.#.....#.#.#.#",
"##.#######.###.#",
"................",
".###.###.....###",
".#.#.#.#.....#.#",
"##.###.#######.#",
"................",
"..aa....aa....aa",
".a..a..a..a..a..",
"a....aa....aa...",
"................",
"a..aa..aa..aa..a",
".aa..aa..aa..aa.",
"................",
"................"};


const char *cell_extref_xpm[]={
"16 16 2 1",
". c None",
"# c #000000",
"................",
"................",
".......###......",
".......####.....",
".###########....",
".############...",
".#############..",
".##############.",
".##############.",
".#############..",
".############...",
".###########....",
".......####.....",
".......###......",
"................",
"................"};




const char *cell_expression_xpm[]={
"16 16 3 1",
". c None",
"# c #000000",
"a c #a0a0a0",
"................",
"................",
"................",
"................",
"........###.....",
".......#...#....",
"......#.aaa#....",
"......#.###.a...",
"......#a....a...",
".......#.aa#....",
"........###.....",
".......a....a...",
"........aaaa....",
"................",
"................",
"................"};
 
 
const char *cell_object_xpm[]={
"16 16 5 1",
". c None",
"# c #000000",
"a c #585858",
"c c #808080",
"b c #c0ffff",
"................",
"................",
"................",
"......######....",
".....a#bbba#....",
".....##bbb##....",
"....######b#....",
"....#bcbb#b#....",
"....#bcbb#b#....",
"....#bccc###....",
"....#cbbb#a.....",
"....#cbbb##.....",
"....######......",
"................",
"................",
"................"};





// xpms from /vobs/src/4gl_tools/utest_motif/enVisionInit.cxx 

const char * enum_list_xpm[] = {
/* width height ncolors cpp [x_hot y_hot] */
    "16 16 4 1 0 0",
/* colors */
    "       s iconColor1    m black c black",
    ".      s iconColor7    m white c cyan",
    "X      s iconColor2    m white c white",
    "O	s none	m none	c none",
/* pixels */
    "                ",
    " .............. ",
    "                ",
    " XXXXXXXXXXXXXX ",
    " XX .XXXXXXXXXX ",
    " XX.       XXXX ",
    " XXXXXXXXXXXXXX ",
    " XX .XXXXXXXXXX ",
    " XX.       XXXX ",
    " XXXXXXXXXXXXXX ",
    " XX .XXXXXXXXXX ",
    " XX.       XXXX ",
    " XXXXXXXXXXXXXX ",
    " XX        XXXX ",
    "                ",
    "OOOOOOOOOOOOOOOO"};
 
const char * cpp_xpm[] = {
/* width height ncolors cpp [x_hot y_hot] */
    "16 16 4 1 -1 -1",
/* colors */
    " 	s none	m none	c none",
    ".	s iconColor1	m black	c black",
    "X	s iconColor2	m white	c white",
    "o	s iconGray3	m white	c #adadadadadad",
/* pixels */
    " .............. ",
    "..XXXXXXXXXXXX..",
    ".XXXXXXXXXXXXXX.",
    ".XXXXXXXXXXXXXX.",
    ".Xo..oXXXXXXXXX.",
    ".X.XX.XX.XXX.XX.",
    ".X.XXXXX.XXX.XX.",
    ".X.XXXX...X...X.",
    ".X.XXXXX.XXX.XX.",
    ".X.XXXXX.XXX.XX.",
    ".X.XX.XXXXXXXXX.",
    ".Xo..oXXXXXXXXX.",
    ".XXXXXXXXXXXXXX.",
    "..XXXXXXXXXXXX..",
    " .............. ",
    "                "};

const char * boolean_xpm[] = {
/* width height ncolors cpp [x_hot y_hot] */
    "16 16 5 1 0 0",
/* colors */
    " 	s iconColor2	m black	c #2a2a2a2a2a2a",
    ".	s iconGray1	m white	c #eeeeeeeeeeee",
    "X	s iconColor1	m black	c black",
    "o	s iconGray1	m white	c white",
    "O	s none	m none	c none",
/* pixels */
    "                ",
    " ..............X",
    " .XXXXX........X",
    " ...X.....oX...X",
    " ...X....oX....X",
    " ...X...oX.....X",
    " ...X..oX......X",
    " .....oX..XXX..X",
    " ....oX...X....X",
    " ...oX....XXX..X",
    " ..oX.....X....X",
    " ..X......X....X",
    " .........X....X",
    " ..............X",
    "XXXXXXXXXXXXXXXX",
    "OOOOOOOOOOOOOOOO"};

// 146644 MEM 02-12-2013 removed cellcad_bm;

const char *sheet_tree_close[]={
	"13 16 3 1",
	". c None",
	"a c #000000",
	"# c #a0a0a0",
	".............",
	".............",
	".############",
	".#..........#",
	".#....aa....#",
	".#....aa....#",
	".#....aa....#",
	".#.aaaaaaaa.#",
	".#.aaaaaaaa.#",
	".#....aa....#",
	".#....aa....#",
	".#....aa....#",
	".#..........#",
	".############",
	".............",
	"............."};

const char * sheet_tree_private_close[] = {
"25 16 3 1",
" 	c None",
".	c #000000",
"#  c #a0a0a0",
"                         ",
"                         ",
" ############      ...   ",
" #          #     .. ..  ",
" #    ..    #    ..   .. ",
" #    ..    #    .     . ",
" #    ..    #    ..   .. ",
" # ........ #   .........",
" # ........ #   .........",
" #    ..    #   .... ....",
" #    ..    #   .... ....",
" #    ..    #   .... ....",
" #          #   .........",
" ############   .........",
"                         ",
"                         "};

const char *sheet_tree_open[]={
	"13 16 3 1",
	". c None",
	"a c #000000",
	"# c #a0a0a0",
	".............",
	".............",
	".############",
	".#..........#",
	".#..........#",
	".#..........#",
	".#..........#",
	".#.aaaaaaaa.#",
	".#.aaaaaaaa.#",
	".#..........#",
	".#..........#",
	".#..........#",
	".#..........#",
	".############",
	".............",
	"............."};


const char * sheet_tree_private_open[] = {
"25 16 3 1",
" 	c None",
".	c #000000",
"#  c #a0a0a0",
"                         ",
"                         ",
" ############      ...   ",
" #          #     .. ..  ",
" #          #    ..   .. ",
" #          #    .     . ",
" #          #    ..   .. ",
" # ........ #   .........",
" # ........ #   .........",
" #          #   .... ....",
" #          #   .... ....",
" #          #   .... ....",
" #          #   .........",
" ############   .........",
"                         ",
"                         "};

const char *sheet_brk_pend[]={
	"13 16 5 1",
	". c None",
	"b c #303030",
	"c c #c0c000",
	"a c #ffff00",
	"# c #ffffc0",
	"...#aaaaaa...",
	"..#aaaaaaaa..",
	".#aaaaaaaaaa.",
	"#aabbbbbbaaaa",
	"aaabbbbbbbaac",
	"aaabbaaabbaac",
	"aaabbaaabbaac",
	"aaabbbbbbaaac",
	"aaabbbbbbbaac",
	"aaabbaaabbaac",
	"aaabbaaabbaac",
	"aaabbaaabbaac",
	"aaabbbbbbbaac",
	".aabbbbbbaac.",
	"..aaaaaaaac..",
	"...acccccc..."};

const char *sheet_brk_set[]={
	"13 16 5 1",
	". c None",
	"b c #303030",
	"c c #c00000",
	"a c #ff0000",
	"# c #ffc0c0",
	"...#aaaaaa...",
	"..#aaaaaaaa..",
	".#aaaaaaaaaa.",
	"#aabbbbbbaaaa",
	"aaabbbbbbbaac",
	"aaabbaaabbaac",
	"aaabbaaabbaac",
	"aaabbbbbbaaac",
	"aaabbbbbbbaac",
	"aaabbaaabbaac",
	"aaabbaaabbaac",
	"aaabbaaabbaac",
	"aaabbbbbbbaac",
	".aabbbbbbaac.",
	"..aaaaaaaac..",
	"...acccccc..."};

const char *sheet_brk_unset[]={
	"13 16 5 1",
	". c None",
	"b c #303030",
	"c c #808080",
	"a c #a0a0a0",
	"# c #c3c3c3",
	"...#aaaaaa...",
	"..#aaaaaaaa..",
	".#aaaaaaaaaa.",
	"#aabbbbbbaaaa",
	"aaabbbbbbbaac",
	"aaabbaaabbaac",
	"aaabbaaabbaac",
	"aaabbbbbbaaac",
	"aaabbbbbbbaac",
	"aaabbaaabbaac",
	"aaabbaaabbaac",
	"aaabbaaabbaac",
	"aaabbbbbbbaac",
	".aabbbbbbaac.",
	"..aaaaaaaac..",
	"...acccccc..."};

const char *icosetup_xpm[] = {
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


const char * icodlog_xpm[] = {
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

// 146644 MEM 02-12-2013 for UDIG removed signal_hdr_xpm[]=

// 146644 MEM 02-12-2013 removed hardware_xpm[]

const char *gdt_xpm[]={
"16 16 96 2",
"Qt c None",
".T c #525252",
".E c #000000",
"#k c #151515",
".t c #303030",
".0 c #3a3a3a",
".V c #474747",
".9 c #4b4b4b",
".a c #555555",
"#o c #565656",
".u c #585858",
".U c #5a5a5a",
".z c #5c5c5c",
".I c #5f5f5f",
".x c #606060",
".C c #666666",
".v c #676767",
".d c #6a6a6a",
"#s c #6c6c6c",
".G c #6e6e6e",
".H c #6f6f6f",
"#u c #707070",
"#t c #717171",
".c c #747474",
".f c #757575",
".Q c #767676",
"#j c #777777",
".i c #787878",
".q c #797979",
"#w c #7b7b7b",
"#i c #7c7c7c",
".r c #7f7f7f",
".l c #818181",
".s c #838383",
".m c #878787",
"#. c #888888",
".b c #8b8b8b",
".A c #8d8d8d",
".L c #8e8e8e",
".J c #8f8f8f",
".N c #909090",
"#f c #929292",
"#v c #949494",
".P c #969696",
".X c #979797",
".e c #989898",
".O c #999999",
".5 c #9a9a9a",
"#e c #9b9b9b",
".3 c #9c9c9c",
".M c #9e9e9e",
".K c #a0a0a0",
"#h c #a1a1a1",
"#c c #a2a2a2",
"#g c #a6a6a6",
"#y c #a7a7a7",
".7 c #aaaaaa",
"#B c #adadad",
"#q c #aeaeae",
".n c #b2b2b2",
".k c #b3b3b3",
"#C c #b4b4b4",
"#z c #b5b5b5",
"#a c #b6b6b6",
"#l c #b7b7b7",
"#x c #bbbbbb",
".1 c #bcbcbc",
".w c #bebebe",
"#b c #bfbfbf",
"## c #c1c1c1",
".h c #c4c4c4",
".j c #c6c6c6",
".R c #c7c7c7",
"#r c #c9c9c9",
".y c #cbcbcb",
".B c #cdcdcd",
"#d c #cecece",
".6 c #d0d0d0",
".W c #d3d3d3",
"#m c #d7d7d7",
".Z c #dbdbdb",
".4 c #dcdcdc",
".Y c #dedede",
".8 c #dfdfdf",
"#n c #e1e1e1",
".2 c #e6e6e6",
".F c #e8e8e8",
".D c #e9e9e9",
"#A c #ededed",
".S c #eeeeee",
"#D c #f2f2f2",
".g c #f3f3f3",
".p c #f4f4f4",
"#p c #fafafa",
".o c #fcfcfc",
".# c #ffffff",
"Qt.#.#.#.#.#.a.b.#.#.#.#.#.#.#.#",
"Qt.c.c.c.c.c.d.e.f.g.#.#.#.#.#.#",
"Qt.h.h.h.h.h.i.#.j.i.k.l.m.k.n.n",
"Qt.#.o.o.o.o.m.#.p.q.r.l.s.l.l.l",
"Qt.t.u.u.u.u.v.w.x.y.#.#.#.#.#.#",
"Qt.z.#.#.#.#.c.A.#.#.#.#.#.#.b.B",
"Qt.C.D.E.E.E.E.E.E.E.E.o.F.G.H.G",
"Qt.I.J.E.K.L.M.N.O.P.E.Q.q.R.S.T",
"Qt.U.V.E.W.X.Y.O.Z.L.E.0.k.#.y.E",
"Qt.#.1.E.N.2.3.4.5.6.E.7.l.m.8.9",
"Qt.#.k.E.L.J#.###a.B.E#b.##c.l.P",
"Qt#d#e.E#f#g#h#i#j#k.E#l.#.##m#n",
"Qt.d#o.E#p.#.#.L.#.W.E#q.#.#.#.#",
"Qt.##r.E#s#t#u#v#v#w.E#x.#.#.#.#",
"Qt.##y.E.E.E.E.E.E.E.E#z.#.#.#.#",
"Qt.##A.n#B#B#B#B#B#B#C#D.#.#.#.#"};

const char *pat_debug_xpm[]={
"16 16 15 1",
"l c #303030",
"b c #3f3f3f",
"m c #404040",
"h c #4f4f4f",
"g c #505050",
"c c #5f5f5f",
"e c #6f6f6f",
"f c #7f7f7f",
"j c #8f8f8f",
"d c #9f9f9f",
"i c #afafaf",
"a c #bfbfbf",
"k c #dfdfdf",
"# c #efefef",
". c #ffffff",
"................",
"................",
"................",
"#aaaaaaaaaaaaaa#",
"................",
".bcdeabffgfcecf.",
".bdgh#faacicjeb.",
".kkdkiaikiiaikk.",
"..fjjlildffed...",
"..fedcdcjheem...",
"................",
"#aaaaaaaaaaaaaa#",
"................",
"................",
"................",
"................"};

// 146644 MEM 02-12-2013 removed econtext_xpm[]
// 146644 MEM 02-12-2013 for UDIG removed time_set_xpm[] 


const char *sheet_object[]={
	"13 16 5 1",
	". c None",
	"# c #000000",
	"a c #585858",
	"c c #808080",
	"b c #c0ffff",
	".............",
	".............",
	".............",
	"....######...",
	"...a#bbba#...",
	"...##bbb##...",
	"..######b#...",
	"..#bcbb#b#...",
	"..#bcbb#b#...",
	"..#bccc###...",
	"..#cbbb#a....",
	"..#cbbb##....",
	"..######.....",
	".............",
	".............",
	"............."};

const char *cell_applib_xpm[]={
"16 16 6 1",
". c None",
"# c #000000",
"a c #9933cc",
"d c #a8dcff",
"b c #c0c000",
"c c #ffc0c0",
"........#####...",
"....#####aaa#...",
"....#bbb#aaa#...",
"....#bbb#aaa####",
"#####bbb#aaa#cc#",
"#ddd#bbb#aaa#cc#",
"#ddd#bbb#aaa#cc#",
"#ddd#bbb#aaa#cc#",
"#ddd#bbb#aaa#cc#",
"#ddd#bbb#aaa#cc#",
"#ddd#bbb#aaa#cc#",
"#ddd#bbb#aaa#cc#",
"#ddd#bbb#aaa#cc#",
"#ddd#bbb#aaa#cc#",
"#ddd#bbb#aaa#cc#",
"################"};


const char *dirty_applib_xpm[]={
"16 16 8 1",
". c None",
"# c #000000",
"a c #9933cc",
"d c #a8dcff",
"b c #c0c000",
"e c #ff0000",
"c c #ffc0c0",
"f c #ffffff",
"........#####...",
"....#####aaa#...",
"....#bbb#aaa#...",
"....#bbb#aaa####",
"#####bbb#aaa#cc#",
"#ddd#bbb#eeeecc#",
"#ddd#bbbeeeeeec#",
"#ddd#bbeeeffeee#",
"#ddd#beeeeffeeee",
"#ddd#beeeeffeeee",
"#ddd#beeeeffeeee",
"#ddd#beeeeffeeee",
"#ddd#beeeeeeeeee",
"#ddd#bbeeeffeee#",
"#ddd#bbbeeeeeec#",
"#########eeee###"};

const char *cell_immmode_xpm[]={
"16 16 5 1",
". c None",
"# c #000000",
"a c #585858",
"c c #808080",
"b c #c0ffff",
"................",
"................",
"................",
"......######....",
".....a#bbba#....",
".....##bbb##....",
"....######b#....",
"....#bcbb#b#....",
"....#bcbb#b#....",
"....#bccc###....",
"....#cbbb#a.....",
"....#cbbb##.....",
"....######......",
"................",
"................",
"................"};

const char *dirty_immmode_xpm[]={
"16 16 7 1",
". c None",
"# c #000000",
"a c #585858",
"c c #808080",
"b c #c0ffff",
"e c #ff0000",
"f c #ffffff",
"................",
"................",
"................",
"......######....",
".....a#bbba#....",
".....##bbeeee...",
"....####eeeeee..",
"....#bceeeffeee.",
"....#beeeeffeeee",
"....#beeeeffeeee",
"....#ceeeeffeeee",
"....#ceeeeffeeee",
"....##eeeeeeeeee",
".......eeeffeee.",
"........eeeeee..",
".........eeee..."};

const char * cell_exec_xpm[]={
"16 16 16 1",
"c c #11120d",
"d c #2a2b26",
"g c #453c2b",
"b c #4b4d40",
"h c #6f695d",
"n c #7b5e32",
"i c #9b8d72",
"j c #b6a182",
"m c #c2c2ba",
"e c #c4b49d",
"k c #d2bd9e",
"f c #ddd5c8",
"a c #dee0df",
". c #e4e5ea",
"# c #edf1f0",
"l c #f1e2c5",
"...#aa#aa#aa#...",
"#aaa#.abba.#aaa#",
"..#ca#deed##c#a.",
"..cfghijjihgfca#",
"a##beiijjiikb##.",
"#flhjjjkkkkjhlf.",
"biieijjggkkjeiig",
"gmmejknllnlkkffd",
"acdjkeknnllledca",
"#aabkkkflllfh#a.",
"..dmjjllllmemd..",
".chmhdheeidhfhc.",
".agbd#bemb.dbbaa",
"a#aaa#mjjm#.ff.#",
"#aaa###dd#...#aa",
"..a#aaa...#a#a#."};

const char * DEVICE_SETUP_xpm[] = {
"16 16 4 1",
".	c None",
"+	c #000000",
"@	c #6B6161",
"#	c #AD91FF",
"................",
"................",
"..++++++++++++..",
"@@++#++##++#++@@",
"..+###+##+###+..",
"..++########++..",
"@@+++######+++@@",
"..+####++####+..",
"..+####++####+..",
"@@+++######+++@@",
"..++########++..",
"..+###+##+###+..",
"@@++#++##++#++@@",
"..++++++++++++..",
"................",
"................"};

const char *sheet_expr[]={
	"13 16 3 1",
	". c None",
	"# c #000000",
	"a c #a0a0a0",
	".............",
	".............",
	".............",
	".............",
	"......###....",
	".....#...#...",
	"....#.aaa#...",
	"....#.###.a..",
	"....#a....a..",
	".....#.aa#...",
	"......###....",
	".....a....a..",
	"......aaaa...",
	".............",
	".............",
	"............."};

const char *limittable_xpm[]={
	"16 16 9 1",
	". c None",
	"# c #000000",
	"d c #030303",
	"g c #2c2c2c",
	"b c #4d4d4d",
	"a c #525252",
	"c c #686868",
	"f c #8d8d8d",
	"e c #979797",
	"......##........",
	"......##........",
	"......##........",
	".ab...##.....cde",
	".dda..##.....dde",
	".fdde.####..gdb.",
	"..a#d.####.gdg..",
	"#####c.....#####",
	"#####c.....#####",
	"..a#d......fdd..",
	".fdde.####..bdg.",
	".dda..####...gde",
	".ab....##.....f.",
	".......##.......",
	".......##.......",
	".......##......."};


const char *search_path_xpm[]={
"16 16 38 1",
". c None",
"# c #000000",
"G c #00060c",
"p c #00060d",
"j c #003366",
"u c #003972",
"g c #0053a6",
"y c #0059b2",
"h c #0066cc",
"q c #0c6cbf",
"t c #106ccb",
"m c #1871b2",
"i c #1d5ccc",
"n c #2071ca",
"v c #2079d2",
"D c #3083d6",
"F c #408cd9",
"x c #5096dc",
"f c #609366",
"A c #60a0df",
"z c #70a9e2",
"H c #80b3e6",
"s c #90bce9",
"a c #9933cc",
"l c #9caf26",
"I c #9daf26",
"r c #a0c6ec",
"d c #a8dcff",
"C c #b0d0ef",
"e c #b4ba0d",
"b c #c0c000",
"o c #cfafc2",
"J c #d0afc2",
"B c #d0e3f6",
"k c #efbac1",
"E c #f0f6fc",
"c c #ffc0c0",
"w c #ffffff",
"........#####...",
"....#####aaa#...",
"....#bbb#aaa#...",
"....#bbb#aaa####",
"#####bbb#aaa#cc#",
"#ddd#befghhijkc#",
"#ddd#lmhhhhhhno#",
"#dddpqhhhhhrshtp",
"#ddduhhhhhvwxhhu",
"#dddyhhhhhvzhhhy",
"#dddhhhhABwChhhh",
"#dddyhhhDrwAhhhy",
"#ddduhhhvECFhhhu",
"#dddGqhhzwEHhhtG",
"#ddd#ImhhhhhhnJ#",
"######GjghhgjG##"};

const char *sermap_xpm[]={
"16 16 16 1",
"# c #00070c",
"b c #000a1b",
"a c #001129",
"n c #006699",
"j c #143c3e",
"h c #275a75",
"m c #66ccff",
"k c #67b7da",
"i c #6ca9c5",
"f c #6f9fb3",
"g c #84bfca",
"e c #91c8dd",
"l c #b2ffff",
"c c #ccffff",
". c #d7eafb",
"d c #dcfaff",
"................",
"................",
"..#########ab#..",
"..#cb.#b#dabcb..",
"..baed##bcfgb#..",
"..bbhiacbihcc#..",
"..bjciklkiab##..",
"..#.aamnkaa.##..",
"..#b.lnmnd.###..",
"..#.aamnma#d##..",
"..#jchklafdj##..",
"..#fgcbbbdhg##..",
"..bcbc###cbc##..",
"..bb#########b..",
"................",
"................"};


/* XPM */
const char *ctest_xpm[]={
"16 16 122 2",
"#H c #090000",
".Z c #2980aa",
".6 c #2c80ab",
".T c #2c8aae",
"#R c #332e31",
".X c #3598b2",
".0 c #3670a6",
".S c #377692",
".Y c #3c9cb3",
".V c #3daebc",
".U c #3fa6b7",
"#s c #4682b4",
"#I c #474747",
".W c #48b4bc",
"#S c #4b4f4c",
"#q c #4b73ac",
"#j c #4d75aa",
"#a c #547783",
"#t c #558ab6",
"#b c #587182",
"#A c #595b5a",
"#w c #5f7399",
"#x c #606e96",
"#n c #6392b9",
"#l c #648eb0",
".# c #6874b4",
"#G c #696a69",
"#W c #6c6dd9",
"#T c #717371",
"#E c #717373",
"#o c #729abc",
"#m c #7396b3",
"#p c #7397b3",
"#F c #757676",
"#D c #757c7c",
"Qt c #7878e4",
"#f c #788cb4",
"#g c #7987b1",
"#2 c #7e7ebf",
"#k c #81a2be",
"## c #829da6",
".J c #836873",
".9 c #83828a",
"#d c #858787",
".y c #895f69",
"#Y c #898bcc",
".O c #8a8aa3",
".N c #8a8e95",
".M c #8a908e",
"#e c #8a98c2",
"#v c #8b99c1",
"#3 c #8d8ece",
".a c #8d91d2",
".I c #90404b",
"#c c #906d6f",
"#X c #9193d4",
".A c #925b69",
"#u c #989898",
"#V c #9898d9",
"#Z c #9898dc",
"#K c #9a9ddd",
".H c #9c4b5a",
"#. c #9d9dde",
"#y c #9f9f9d",
"#0 c #9f9fe0",
"#1 c #a2a2e3",
".5 c #a2a3e3",
".p c #a3605e",
".c c #a36761",
".m c #a47b7c",
".4 c #a6a4b4",
".l c #a84a48",
".P c #a8a8c2",
"#i c #a8a9e9",
"#M c #a9acab",
"#U c #aaaaa9",
"#N c #aaabae",
".x c #ab5652",
"#r c #ababa8",
".b c #aeaeef",
".B c #b66579",
".C c #b76678",
".w c #b84d51",
".E c #b86678",
".D c #b86778",
".k c #b93e3f",
".G c #b96777",
"#B c #b9b6b9",
".F c #ba6877",
".2 c #bd7f85",
"#Q c #c2c2c1",
".Q c #c5c5df",
".L c #c5cbcb",
"#O c #c6c6c6",
".K c #cacac8",
".t c #cb868e",
".z c #cccccc",
".1 c #ce656f",
".v c #d07e87",
"#P c #d2d2d2",
".r c #d3838c",
"#L c #d6d7d8",
".8 c #d76f79",
".h c #d77a76",
".q c #d97882",
".u c #d97a80",
".g c #d97b7b",
".s c #da717d",
"#z c #dbdbdb",
".d c #dc7c76",
".i c #dc8281",
".7 c #dd6570",
".j c #dd716f",
".3 c #de646f",
".f c #de6766",
".e c #df7b73",
"#J c #e0e2e2",
".n c #e6e5e6",
".R c #ededf3",
"#h c #eeeeee",
"#C c #efeeef",
".o c #ffffff",
"Qt.#.#.#.#.#.#.#.#.#.#.a.b.b.bQt",
".b.c.d.e.f.g.h.i.j.k.l.m.n.o.o.b",
".b.p.q.r.s.t.u.t.v.w.x.y.z.o.o.b",
".b.A.B.C.D.E.E.F.G.H.I.J.K.o.o.b",
".b.L.M.M.M.M.M.M.M.M.N.O.P.Q.R.b",
".b.S.T.U.V.W.X.Y.Z.Z.0.1.2.3.4.5",
".b.S.Z.Z.6.Z.Z.Z.Z.Z.0.7.8.3.9#.",
".b###a#a#a#a#a#a#a#a#b#c#c#c#d#.",
".b#e#f#f#f#f#f#f#f#f#f#f#g#h#h#i",
".b#j#k#l#m#n#k#o#p#n#n#n#q#r.o.b",
".b#q#s#t#s#s#s#s#s#s#s#s#q#u.o.b",
".b#v#w#w#w#w#w#w#w#w#w#w#x#y.o.b",
".b.o#h#h#h#h#h#h#h#h#z#A#B#C.o.b",
".5#D#E#F#F#F#F#F#F#F#G#H#H#I#J.b",
"#K#L#M#N#O#P#P#P#P#P#Q#R#S#T#U#V",
"#W#X#Y#Z#0.b.b.b.b.b.b#1#2#3#1Qt"};

/// CCTEST TODO Need to change locked_ctest_xpm to something that looks locked.
const char *locked_ctest_xpm[]={
"16 16 98 2",
".v c #000000",
"#j c #090000",
".P c #2980aa",
".Q c #2c80ab",
".J c #2c8aae",
"#t c #332e31",
".N c #3598b2",
".I c #377692",
".O c #3c9cb3",
".L c #3daebc",
".K c #3fa6b7",
".4 c #4682b4",
"#k c #474747",
".M c #48b4bc",
"#u c #4b4f4c",
".2 c #4b73ac",
".V c #4d75aa",
".S c #547783",
".5 c #558ab6",
".m c #585858",
"#b c #595b5a",
".8 c #5f7399",
".9 c #606e96",
".Z c #6392b9",
".X c #648eb0",
".# c #6874b4",
"#i c #696a69",
"#y c #6c6dd9",
"#v c #717371",
"#g c #717373",
".0 c #729abc",
".Y c #7396b3",
".1 c #7397b3",
"#h c #757676",
"#f c #757c7c",
"Qt c #7878e4",
".U c #788cb4",
"#E c #7e7ebf",
".W c #81a2be",
".R c #829da6",
"#A c #898bcc",
".F c #8a908e",
".T c #8a98c2",
".7 c #8b99c1",
"#F c #8d8ece",
".a c #8d91d2",
"#z c #9193d4",
".x c #925b69",
".6 c #989898",
"#x c #9898d9",
"#B c #9898dc",
"#m c #9a9ddd",
"#. c #9f9f9d",
"#C c #9f9fe0",
".H c #a0a0a0",
"#D c #a2a2e3",
"#e c #a2a3e3",
".o c #a3605e",
".c c #a36761",
".l c #a84a48",
".G c #a8a8c2",
"#o c #a9acab",
"#w c #aaaaa9",
"#p c #aaabae",
".3 c #ababa8",
".b c #aeaeef",
".y c #b66579",
".z c #b76678",
".B c #b86678",
".A c #b86778",
".k c #b93e3f",
".D c #b96777",
"#c c #b9b6b9",
".C c #ba6877",
"#s c #c2c2c1",
".E c #c5cbcb",
"#q c #c6c6c6",
".s c #cb868e",
".u c #d07e87",
"#r c #d2d2d2",
".q c #d3838c",
"#n c #d6d7d8",
".h c #d77a76",
".p c #d97882",
".t c #d97a80",
".g c #d97b7b",
".r c #da717d",
"#a c #dbdbdb",
".d c #dc7c76",
".i c #dc8281",
".j c #dd716f",
".f c #de6766",
".e c #df7b73",
"#l c #e0e2e2",
"## c #eeeeee",
"#d c #efeeef",
".w c #ffff00",
".n c #ffffff",
"Qt.#.#.#.#.#.#.#.#.#.#.a.b.b.bQt",
".b.c.d.e.f.g.h.i.j.k.l.m.m.n.n.b",
".b.o.p.q.r.s.t.s.u.v.m.w.w.m.n.b",
".b.x.y.z.A.B.B.C.D.m.w.m.m.w.m.b",
".b.E.F.F.F.F.F.F.F.w.m.v.G.m.w.H",
".b.I.J.K.L.M.N.O.P.w.w.w.w.w.w.H",
".b.I.P.P.Q.P.P.P.P.w.w.w.v.w.w.H",
".b.R.S.S.S.S.S.S.S.w.w.v.w.w.w.H",
".b.T.U.U.U.U.U.U.U.w.w.w.w.w.w.H",
".b.V.W.X.Y.Z.W.0.1.Z.Z.Z.2.3.n.b",
".b.2.4.5.4.4.4.4.4.4.4.4.2.6.n.b",
".b.7.8.8.8.8.8.8.8.8.8.8.9#..n.b",
".b.n#################a#b#c#d.n.b",
"#e#f#g#h#h#h#h#h#h#h#i#j#j#k#l.b",
"#m#n#o#p#q#r#r#r#r#r#s#t#u#v#w#x",
"#y#z#A#B#C.b.b.b.b.b.b#D#E#F#DQt"};

// 145634 vsargsya 2013_11_07
const char *open_dialog_xpm[]={
	"16 16 3 1",
	". c #C0C0C0",
	"a c #000000",
	"# c #a0a0a0",
	"################",
	"#..............#",
	"#..............#",
	"#..............#",
	"#..............#",
	"#..............#",
	"#..............#",
	"#..aa,.aa,.aa..#",
	"#..aa,.aa,.aa..#",
	"#..............#",
	"#..............#",
	"#..............#",
	"#..............#",
	"#..............#",
	"#..............#",
	"################"
	};

const char *eye_xpm[]={
"16 16 3 1",
" 	c None",
".	c #000000",
"w	c #ffffff",
"                 ",
"                 ",
"     .......     ",
"    .........    ",
"   ........w..   ",
"  .....ww...w..  ",
" ..w..ww.....w.. ",
"..ww.........ww..",
"..ww.........ww..",
" ..ww.......ww.. ",
"  ..ww.....ww..  ",
"   ..ww...ww..   ",
"    ..wwwww..    ",
"     .......     ",
"                 ",
"                 "};

/* XPM */
const char * lock_12x12_xpm[] = {
"12 12 2 1",
" 	c None",
".	c #000000",
"      ...   ",
"     .. ..  ",
"    ..   .. ",
"    .     . ",
"    ..   .. ",
"   .........",
"   .........",
"   .... ....",
"   .... ....",
"   .... ....",
"   .........",
"   ........."};

/* XPM */
const char * unlock_xpm[] = {
"12 12 2 1",
" 	c None",
".	c #ff0000",
"  ...       ",
" .. ..      ",
"..   ..     ",
".     .     ",
".     .     ",
"   .........",
"   .........",
"   .... ....",
"   .... ....",
"   .... ....",
"   .........",
"   ........."};

/* XPM */
const char * empty_xpm[] = {
"12 12 2 1",
" 	c None",
".	c #000000",
"            ",
"            ",
"            ",
"            ",
"            ",
"            ",
"            ",
"            ",
"            ",
"            ",
"            ",
"            ",};

const char * lock_16x16_xpm[] = {
"16 16 2 1",
" 	c None",
".	c #000000",
"      ....      ",
"     ......     ",
"    ...  ...    ",
"   ...    ...   ",
"   ..      ..   ",
"   ..      ..   ",
"   ..      ..   ",
" .............. ",
" .............. ",
" .....    ..... ",
" .....    ..... ",
" ......  ...... ",
" ......  ...... ",
" ......  ...... ",
" .............. ",
" .............. "};

int FillIconMapStrings(const wxArrayString& evtypeStrs, wxImageList* imagelist, wxArrayInt* iconindex)
{
  wxArrayInt evtypeArray;
  int numStrs = evtypeStrs.GetCount();

  for(int ii = 0; ii < numStrs; ii++)
  {
        wxString temp = evtypeStrs[ii];
        if (temp.Cmp(GetSureTestString().c_str()) != 0)
            evtypeArray.Add(ewGetTypeFromString(temp));
        else
            evtypeArray.Add(EV_MID_TM_FAMILY);
  }
  return FillIconMapTypes(evtypeArray, imagelist, iconindex);
}

/// given a array of ev_types, put the images into the imagelist and create a sparsely filled
// array of indices into the imagelist.
// Adds 'privacy' icon as last index (no matching type)
int FillIconMapTypes(const wxArrayInt& evtypes,  wxImageList* imagelist, wxArrayInt* iconindex)
{
  int numTypes = evtypes.GetCount();
  imagelist->RemoveAll();
  iconindex->Empty();

  for(int ii = 0; ii < numTypes; ii++)
  {
	  ev_type theType = (ev_type)evtypes.Item(ii);

	  // ev_type2mini is guaranteed to return something
	  int mini = ev_type2mini(theType);

	  // mini2xpm is guaranteed to return something
	  imagelist->Add(wxBitmap(mini2xpm (mini)));

	  iconindex->Add(mini); 
  }
  // now add the privacy icon
  ++numTypes;
  imagelist->Add(wxBitmap(mini2xpm(MINI_16x16_LOCK)));
  iconindex->Add(MINI_16x16_LOCK);
  return numTypes;
}

const char ** LTXGetExprBitmapData(ExprFundementalType fund_type)
{
  switch(fund_type)
  {
	case EXPR_BOOLEAN:
	  return (const char**) boolean_xpm;
	case EXPR_ENUM:
	  return (const char**) enum_list_xpm;
	case EXPR_PIN:
	  return (const char**)cell_pin_xpm;
  }
 // wxLogMessage(wxT("LTXGetExprBitmapDataExpr(%d) ExprFundementalType unknown "), fund_type);

  return NULL;
}

const char ** LTXGetObjectBitmapData(ev_type obj_type, stgcore::Privacy privacy)
{
  int mini = ev_type2mini(obj_type, privacy);
  const char ** bitmap = mini2xpm(mini);
  if (bitmap == cell_object_xpm)
  {
//	wxString typeName = ewObjectTypeName(obj_type);
//	wxLogMessage(wxT("LTXGetObjectBitmapData(%d) ev_type (%s) unknown)"), 
//					 obj_type, typeName.c_str());
  }
  return bitmap;
}
