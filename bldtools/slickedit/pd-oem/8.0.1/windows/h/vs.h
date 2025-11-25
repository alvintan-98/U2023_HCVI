#ifndef VS_H
#define VS_H
#include <vsutf8.h>

#define VSMAXFILENAME  1024
#define VSMAXSERVERNAME  256
#define VSMAXNAME        256
#define VSMAXEVENTNAME   64
#define VSMAXEMULATION   64
#define VSMAXCURWORD     1024
#define VSMAXMESSAGE     1024
#define VSMAXMESSAGELINE 1024
#define VSMAXMENUSTRING  VSMAXMESSAGELINE
#define VSMAXNAMEINFO    1024
#define VSMAXBOOKMARKLINEDATA  1024
#define VSMAXBOOKMARKNAME 256
#define VSMAXDOCUMENTNAME 1024
#define VSMAXEXTENSION    256
#define VSMAXLEXERNAME    256
#define VSMAXMODENAME     256
#define VSMAXBEGINENDPAIRS 1024
#define VSMAXWORDCHARS    300
#define VSMAXENCODING     100
// Maximum length of a composite character.
// Used by vsGetText where Len=-2
#define VSMAXUTF32ARRAYLEN      32

#define VSOI_MDI_FORM          1
#define VSOI_FORM              2
#define VSOI_TEXT_BOX          3
#define VSOI_CHECK_BOX         4
#define VSOI_COMMAND_BUTTON    5
#define VSOI_RADIO_BUTTON      6
#define VSOI_FRAME             7
#define VSOI_LABEL             8
#define VSOI_LIST_BOX          9
#define VSOI_HSCROLL_BAR       10
#define VSOI_VSCROLL_BAR       11
#define VSOI_COMBO_BOX         12
#define VSOI_HTHELP            13
#define VSOI_PICTURE_BOX       14
#define VSOI_IMAGE             15
#define VSOI_GAUGE             16
#define VSOI_SPIN              17
#define VSOI_MENU              18
#define VSOI_MENU_ITEM         19
#define VSOI_TREE_VIEW         20
#define VSOI_SSTAB             21
#define VSOI_DESKTOP           22
#define VSOI_SSTAB_CONTAINER   23
#define VSOI_EDITOR            24

#define VSSC_SIZE         0xF000
#define VSSC_MOVE         0xF010
#define VSSC_MINIMIZE     0xF020
#define VSSC_MAXIMIZE     0xF030
#define VSSC_NEXTWINDOW   0xF040
#define VSSC_PREVWINDOW   0xF050
#define VSSC_CLOSE        0xF060
#define VSSC_RESTORE      0xF120

// RefreshFlags
#define VSREFRESH_BUFTEXT    0x0001   /* Buffer refresh flag */
#define VSREFRESH_BUFNAME    0x0002   /* Buffer refresh flag */
#define VSREFRESH_MODENAME   0x0004   /* Buffer refresh flag */
#define VSREFRESH_READONLY   0x0008   /* Buffer refresh flag */
#define VSREFRESH_LINE       0x0010
#define VSREFRESH_COL        0x0020
#define VSREFRESH_INSERTMODE 0x10000
#define VSREFRESH_RECORDING  0x20000

// Picture with lowest order is displayed on top
#define VSPIC_ORDER_BPM                 100

#define VSPIC_ORDER_PLUS                500
#define VSPIC_ORDER_MINUS               501

#define VSSTATUSFLAG_READONLY    0x0001
#define VSSTATUSFLAG_INSERTMODE  0x0002
#define VSSTATUSFLAG_RECORDING   0x0004

// Breakpoint line number changed because lines were inserted or deleted
#define VSBPMREFRESH_LINENUMBERS_CHANGED      0x1
// Breakpoint was deleted because lines were deleted
#define VSBPMREFRESH_BREAKPOINTS_AUTO_DELETED 0x2

// Picture line number changed because lines were inserted or deleted
#define VSPICREFRESH_LINENUMBERS_CHANGED      0x1
// Picture was removed because lines were deleted
#define VSPICREFRESH_REMOVE                   0x2

#define VSNULLSEEK      0x7fffffffl


   typedef struct {
      long PointSeekPos;
      long PointDownCount;
      long ScrollTop;
      long ScrollDown;
      int ScrollLeftEdge;
      int RLine;
      int Line;
      int col;
      int HexNibble;
      int CursorY;
      int LeftEdge;
      int junk1;
      char buffer[150-4*sizeof(long)-8*sizeof(int)];
   } VSSAVEPOS;

typedef void (VSAPI *VSPFNCALLBACK_AR_BUF_TEXT_CHANGED)(int buf_id,int wid,long StartMod,long EndMod);
typedef void (VSAPI *VSPFNCALLBACK_AR_APP_DELETE_BUFFER)(int buf_id);
typedef void (VSAPI *VSPFNCALLBACK_AR_BUF_LINES_INSERTED)(int buf_id,int AfterLineNum,int Noflines);
typedef void (VSAPI *VSPFNCALLBACK_AR_BUF_LINES_INSERTED2)(int buf_id,int AfterLineNum,int Noflines,int SplitLineCase);
typedef void (VSAPI *VSPFNCALLBACK_AR_BUF_LINES_DELETED)(int buf_id,int FirstLineNum,int Noflines);
typedef void (VSAPI *VSPFNCALLBACK_AR_BUF_LINES_DELETED2)(int buf_id,int FirstLineNum,int Noflines,int JoinLineCase);
typedef void (VSAPI *VSPFNCALLBACK_AR_APP_SELECT_MODE)(int wid,const char *pszExtension);

typedef void (VSAPI *VSPFNCALLBACK_AR_BUF_DELETE_TEXT)(int buf_id,long StartOffset,long EndOffset);
typedef void (VSAPI *VSPFNCALLBACK_AR_BUF_INSERT_TEXT)(int buf_id,long Offset,long NofBytes);
typedef void (VSAPI *VSPFNCALLBACK_AR_BUF_REPLACE_TEXT)(int buf_id,long Offset,long InsertNofBytes,long DeleteNofBytes);

typedef void (VSAPI *VSPFNUPDATEEDITORSTATUS)(
                  int wid,int RefreshFlags,
                  int linenum,int col,
                  const char *pModeName,int ModeNameLen,
                  int StatusFlags,
                  int reserved);



EXTERN_C_BEGIN
#define VSP_CANCEL              0   /* boolean*/
#define VSP_DEFAULT             1   /* boolean*/
#define VSP_ENABLED             2   /* boolean*/
#define VSP_FONTBOLD            3   /* boolean*/
#define VSP_FONTITALIC          4   /* boolean*/
#define VSP_FONTSIZE            5   /* string*/
#define VSP_FONTSTRIKETHRU      6   /* boolean*/
/* #define                       7 */
#define VSP_FONTUNDERLINE       8   /* boolean*/
#define VSP_MAXBUTTON           9   /* boolean*/
#define VSP_MINBUTTON           10  /* boolean*/
#define VSP_VISIBLE             11  /* boolean*/
#define VSP_TABSTOP             12  /* boolean*/
#define VSP_CONTROLBOX          13  /* boolean*/
/* #define                       14 */ /* boolean*/
#define VSP_STYLE               15   /* int */
#define VSP_BORDERSTYLE         16   /* int */
#define VSP_DRAWSTYLE           17   /* int */
#define VSP_SCROLLBARS          18   /* int */
   #define VSSB_NONE         0
   #define VSSB_HORIZONTAL   1
   #define VSSB_VERTICAL     2
   #define VSSB_BOTH         3

#define VSP_MULTISELECT         19   /* int */
#define VSP_INITSTYLE           20   /* int */
#define VSP_FONT_CHARSET        21   /* byte */
#define VSP_ALIGNMENT           22   /* int */
#define VSP_WINDOWSTATE         23   /* string. */
#define VSP_MOUSEPOINTER        24   /* int */
#define VSP_INITINFO            25   /* int */
#define VSP_VALIDATEINFO        26   /* int */
#define VSP_EVENTTAB            27   /* int */
#define VSP_NAME                28   /* string */
#define VSP_CAPTION             29   /* string */
#define VSP_FONTNAME            30   /* string. */
#define VSP_BACKCOLOR           31   /* int */
/* #define                         32 *//* int */
#define VSP_DRAWMODE            33   /* int */
#define VSP_DRAWWIDTH           34   /* int */
#define VSP_FORECOLOR           35   /* int */
#define VSP_HEIGHT              36   /* int */
#define VSP_INTERVAL            37   /* int */
#define VSP_TABINDEX            38   /* int */
#define VSP_WIDTH               39   /* int */
#define VSP_X                   40   /* int */
#define VSP_Y                   41   /* int */
#define VSP_VALUE               42   /* int */
#define VSP_INFROMLEFT          43   /* int */
#define VSP_DOWNFROMTOP         44   /* int */
#define VSP_INFROMRIGHT         45   /* int */
#define VSP_UPFROMBOTTOM        46   /* int */
#define VSP_SCALEMODE           47   /* int */
#define VSP_X1                  48   /* int */
#define VSP_Y1                  49   /* int */
#define VSP_X2                  50   /* int */
#define VSP_Y2                  51   /* int */
#define VSP_TEXT                52   /* string */
#define VSP_PICPOINTSCALE       53   /* int */
#define VSP_AFTERPICINDENTX     54   /* int */
#define VSP_PICSPACEY           55   /* int */
#define VSP_PICINDENTX          56   /* int */
#define VSP_PICTURE             57   /* int */
#define VSP_CBACTIVE            58   /* int */
#define VSP_STRETCH             59   /* boolean */
#define VSP_FONTPRINTER         60   /* boolean */
#define VSP_AUTOSIZE            61   /* boolean */
#define VSP_CBPICTURE           62   /* int */
#define VSP_CBLISTBOX           63   /* int */
#define VSP_CBTEXTBOX           64   /* int */
#define VSP_CB                  65   /* int */
#define VSP_OBJECT              66   /* int */
#define VSP_CHILD               67   /* int */
#define VSP_NEXT                68   /* int */
#define VSP_CLIPCONTROLS        69   /* boolean */
#define VSP_WORDWRAP            70   /* boolean */
#define VSP_ADEFAULT            71   /* boolean */
#define VSP_EDIT                72   /* boolean */
#define VSP_SELECTED            73   /* boolean */
#define VSP_OBJECTMODIFY        74   /* boolean */
#define VSP_FILLSTYLE           75   /* int */
#define VSP_EVENTTAB2           76   /* int */
#define VSP_MIN                 77   /* int */
#define VSP_MAX                 78   /* int */
#define VSP_LARGECHANGE         79   /* int */
#define VSP_SMALLCHANGE         80   /* int */
#define VSP_DELAY               81   /* int */
#define VSP_CBEXTENDEDUI        82   /* boolean */
#define VSP_NOFSTATES           83   /* int */
#define VSP_ACTIVEFORM          84   /* int */
#define VSP_TEMPLATE            85   /* int */
#define VSP_COMPLETION          86   /* string */
#define VSP_MAXCLICK            87   /* int */
#define VSP_NOFSELECTED         88   /* int */
#define VSP_AUTOSELECT          89   /* boolean */
#define VSP_INCREMENT           90   /* int */
#define VSP_PREV                91   /* int */
#define VSP_COMMAND             92   /* string */
#define VSP_MESSAGE             93   /* string */
#define VSP_CATEGORIES          94   /* string */
#define VSP_CHECKED             95   /* boolean */


#define VSP_TILEID               100  /* int */
#define VSP_WINDOWFLAGS          101  /* int */
   #define VSWINDOWFLAG_HIDDEN  0x1
   #define VSWINDOWFLAG_OVERRIDE_CURLINE_RECT 0x4
   #define VSWINDOWFLAG_CURLINE_RECT 0x8
   #define VSWINDOWFLAG_OVERRIDE_CURLINE_COLOR 0x10
   #define VSWINDOWFLAG_CURLINE_COLOR 0x20
#define VSP_VSBBYTEDIVS          102  /* int */
#define VSP_WINDOWID             103  /* int */
#define VSP_LEFTEDGE             104  /* int */
#define VSP_CURSORX              105  /* int */
#define VSP_CURSORY              106  /* int */
#define VSP_LINE                 107  /* int */
#define VSP_NOFLINES             108  /* int */
#define VSP_COL                  109  /* int */
#define VSP_BUFNAME              110  /* string */
#define VSP_MODIFY               111  /* int */
#define VSP_BUFID                112  /* int */
#define VSP_MARGINS              113  /* string */
#define VSP_TABS                 114  /* string */
#define VSP_MODENAME             115  /* string */
#define VSP_BUFWIDTH             116  /* int */
#define VSP_WORDWRAPSTYLE        117  /* int */
   #define VSWWS_STRIP_SPACES  1
   #define VSWWS_WORD_WRAP     2
   #define VSWWS_JUSTIFY       4
   #define VSWWS_ONESPACE      8

#define VSP_SHOWTABS             118  /* int */
#define VSP_INDENTWITHTABS       119  /* boolean */
#define VSP_BUFFLAGS             120  /* int */
#define VSP_NEWLINE              121  /* string */
#define VSP_UNDOSTEPS            122  /* int */
#define VSP_INDEX                123  /* int */
#define VSP_BUFSIZE              124  /* int */
#define VSP_CHARHEIGHT           125  /* int */
#define VSP_CHARWIDTH            126  /* int */
#define VSP_VSBMAX               127  /* int */
#define VSP_HSBMAX               128  /* int */
#define VSP_FONTHEIGHT           129  /* int */
#define VSP_FONTWIDTH            130  /* int */
#define VSP_CLIENTHEIGHT         131  /* int */
#define VSP_CLIENTWIDTH          132  /* int */
#define VSP_OLDX                 133  /* int */
#define VSP_OLDY                 134  /* int */
#define VSP_OLDWIDTH             135  /* int */
#define VSP_OLDHEIGHT            136  /* int */
#define VSP_ONEVENT              137  /* int */
#define VSP_SELLENGTH            138  /* int */
#define VSP_SELSTART             139  /* int */
#define VSP_CURRENTX             140  /* int */
#define VSP_CURRENTY             141  /* int */
#define VSP_PARENT               142  /* int */
#define VSP_MDICHILD             143  /* int */
#define VSP_WINDENTX             144  /* int */
#define VSP_FIXEDFONT            145  /* int */
#define VSP_RELLINE              146  /* int */
#define VSP_SCROLLLEFTEDGE       147  /* int */
#define VSP_DISPLAYXLAT          148  /* string */
#define VSP_UNDOVISIBLE          149  /* int */
#define VSP_MODAL                150  /* int */
#define VSP_NOFWINDOWS           151  /* int */
#define VSP_USER                 152  /* string */
#define VSP_USER2                153  /* string */
#define VSP_NOSELECTCOLOR        154  /* boolean */
#define VSP_VIEWID               155  /* int */
#define VSP_INDENTSTYLE          156  /* int */
   #define VSINDENTSTYLE_NONE        0
   #define VSINDENTSTYLE_AUTO        1
   #define VSINDENTSTYLE_SMART       2

#define VSP_MODEEVENTTAB         157  /* int */
#define VSP_XYSCALEMODE          158  /* int */
#define VSP_XYPARENT             159  /* int */
#define VSP_BUTTONBAR            160  /* int */
#define VSP_ISBUTTONBAR          161  /* int */
#define VSP_MENUHANDLE           163  /* int */
#define VSP_FILEDATE             164  /* string */
#define VSP_REDRAW               165  /* boolean */
#define VSP_WORDCHARS            166  /* string */
#define VSP_LEXERNAME            167  /* string */
#define VSP_BUSER                168  /* string */
#define VSP_COLORFLAGS           169  /* int */
   #define VSCOLORFLAG_LANGUAGE    0x1
   #define VSCOLORFLAG_MODIFY      0x2
   #define VSCOLORFLAG_CLINE       0x4
#define VSP_HWND                 170  /* long */
#define VSP_HWNDFRAME            171  /* long */



#define VSP_BINARY              172   /* boolean */
#define VSP_SHOWEOF             173   /* boolean */
//#define I_SHOWNLCHARS         174
#define VSP_READONLYMODE       175    /* boolean */
#define VSP_HEXNIBBLE          176    /* boolean */
#define VSP_HEXMODE            177    /* boolean */
#define VSP_HEXFIELD           178    /* int */
#define VSP_HEXNOFCOLS         179    // int
#define VSP_HEXTOPPAGE         180    // int
#define VSP_NOFHIDDEN          181    // int
#define VSP_LINENUMBERSLEN     182    // int
#define VSP_READONLYSETBYUSER  183    // boolean

#define VSP_WINDENT_Y          184    // int
#define VSP_NOFSELDISPBITMAPS  185    // int
#define VSP_LINESTYLE          186    // int
#define VSP_LEVELINDENT        187    // int
#define VSP_SPACEY             188    // int
#define VSP_EXPANDPICTURE      189    // int
#define VSP_COLLAPSEPICTURE    190    // int
#define VSP_SHOWROOT           191    // int
//#define VSP_CHECKLISTBOX       192    not supported


//#define VSP_PASSWORD            198   not supported
#define VSP_READONLY            199   // boolean
#define VSP_SHOWSPECIALCHARS    200   // int
#define VSP_MOUSEACTIVATE       201   // int
#define VSP_MODIFYFLAGS         202   // int
#define VSP_OLDLINENUMBER       203   // int
#define VSP_NOFNOSAVE           204   // int
#define VSP_CAPTIONCLICK        205   // boolean
#define VSP_RLINE               206   // int
#define VSP_RNOFLINES           207   // int


// SSTab properties
#define VSP_ACTIVETAB           208   // int
#define VSP_ORIENTATION         209   // int
#define VSP_TABSPERROW          210   // int
#define VSP_MULTIROW            211   // boolean
#define VSP_NOFTABS             212   // int
#define VSP_ACTIVEORDER         213   // int
#define VSP_ACTIVECAPTION       214   // int
#define VSP_ACTIVEPICTURE       215   // int
#define VSP_ACTIVEHELP          216   // string
#define VSP_RBUFSIZE            217   // int
#define VSP_ACTIVEENABLED       218   // boolean
#define VSP_PICTUREONLY         219   // boolean
#define VSP_SOURCERECORDING     220   // boolean
#define VSP_CONSERVERESOURCE    221   // boolean
#define VSP_PADDINGX            222   // int
#define VSP_PADDINGY            223   // int
#define VSP_FIRSTACTIVETAB      224   // int
#define VSP_ALLOWSAVE           225   // boolean
#define VSP_DEBUGMODE           226   // boolean
#define VSP_SPLITID             227   // int
#define VSP_SPLITORDER          228   // int
#define VSP_UTF8                229      // int
#define VSP_EMBEDDEDLEXERNAME   230      // string
#define VSP_SYNTAXINDENT        231      // int
#define VSP_DOCUMENTNAME        232      // string
#define VSP_EXTENSION           233      // string
#define VSP_LANGCASESENSITIVE   234      // boolean
#define VSP_SWAPCOLORS          235      // boolean
#define VSP_TOOLBARBORDER       236      // int

#define VSP_PROTECTREADONLYMODE 237      // int
   #define VSPROTECTREADONLYMODE_OPTIONAL 0
   #define VSPROTECTREADONLYMODE_ALWAYS   1
   #define VSPROTECTREADONLYMODE_NEVER    2

#define VSP_GRABBAR             238
#define VSP_EMBEDDED            239
   #define VSEMBEDDED_BOTH      0
   #define VSEMBEDDED_IGNORE    1
   #define VSEMBEDDED_ONLY      2

#define VSP_AUTOSELECTEXTENSION 240
#define VSP_MAXLINELENGTH       241
//#define VSP_CHECKMAXLINELENGTHONSAVE  242
#define VSP_TRUNCATELENGTH      243
#define VSP_GRABBARLOCATION     244
#define VSP_ACTIVETOOLTIP       245
#define VSP_LCBUFFLAGS          246
   #define VSLCBUFFLAG_READWRITE     0x1  /* prefix area on/off*/
   #define VSLCBUFFLAG_LINENUMBERS   0x2  /* Line numbers on/off */
#define VSP_LCCOL               247
   //#define VSLCFLAG_LEADINGZEROS  0x4
#define VSP_LCHASCURSOR         248        // int
#define VSP_LCINDENTX           249        // int
#define VSP_ENQNAME             250        // string
#define VSP_BOUNDSSTART         251        // int
#define VSP_BOUNDSEND           252        // int
#define VSP_CAPS                253        // int
#define VSP_LINE_HEIGHT         254        // int
#define VSP_ENCODING            256        // int
#define I_ENCODING_SET_BY_USER 257         // int
#define I_XLAT                258          // boolean
#define I_RAWPOS              259          // string
#define I_ENCODING_TRANSLATION_ERROR 260   // int
#define I_ACTIVECAPTIONCOLOR  261          // int


/* Completion arguments */
    /* "!" indicates last argument. */
#define VSARG_MORE     "*"      /* Indicate more arguments. */
#define VSARG_WORD     "w"      /* Match what was typed. */
#define VSARG_FILE     "f:18"   /* Match one file. 18=FILE_CASE_MATCH|AUTO_DIR_MATCH*/
#define VSARG_MULTI_FILE  VSARG_FILE"*"
#define VSARG_BUFFER     "b:2"    /* Match buffer. */
#define VSARG_COMMAND    "c"
#define VSARG_PICTURE    "_pic"
#define VSARG_FORM       "_form"
#define VSARG_OBJECT     "_object"
#define VSARG_MODULE     "m"
#define VSARG_PC         "pc"     /* look for procedure or command . */
                      /* look Slick-C tag cmd,proc,form */
#define VSARG_MACROTAG   "mt:8"   /* Any find-proc item. 8=REMOVE_DUPS_MATCH */
#define VSARG_MACRO      "k"      /* Recorded macro command. */
#define VSTYPE_ARG_PCB   "pcbt"   /* list proc,command, and built-in types. */
#define VSARG_VAR        "v"      /* look for variable. Global vars not included.*/
#define VSARG_ENV        "e"      /* look for environment variables. */
#define VSARG_MENU       "_menu"
#define VSARG_HELP       "h:37" /* (TERMINATE_MATCH|ONE_ARG_MATCH|NO_SORT_MATCH) */
   /* Match tag used by push-tag command. */
#define VSARG_TAG        "tag:37" /* (REMOVE_DUPS_MATCH|NO_SORT_MATCH|TERMINATE_MATCH) */



/*
   NOTE:

   VSARG2_MARK,VSARG2_NOEXIT_SCROLL,
   VSARG2_READ_ONLY, VSARG2_ICON are now
   ignored if the command does not require an
   editor control.

       VSARG2_REQUIRES_EDITORCTL
                or
       VSARG2_REQUIRES_MDI_EDITORCTL

   This is different than versions <= 3.0
*/
#define VSARG2_NCW      0      // Ignored. Here for backward compatibility.
                               // Previously: Command allowed when there are no MDI child windows.
#define VSARG2_CMDLINE  0x4    // Command supports the command line.
                               // VSARG2_CMDLINE allows a fundamental mode
                               // key binding to be inherited by the command line
#define VSARG2_MARK     0x8    // ON_SELECT event should pass control on
                               // to this command and not deselect text first.
                               // Ignored if command does not require an editor control
#define VSARG2_LINEHEX   0x20  // Do not reset p_hex_nibble and p_hex_field
#define VSARG2_QUOTE     0x40  // Indicates that this command must be quoted when
                               // called during macro recording.  Needed only if
                               // command name is an invalid identifier or
                               // keyword.
#define VSARG2_LASTKEY  0x80   // Command requires last_event value to be set
                               // when called during macro recording.
#define VSARG2_MACRO     0x100      // This is a recorded macro command. Used for completion.
#define VSARG2_HELP      0          // Ignored. Here for backward compatibility.
#define VSARG2_HELPSALL  0          // Ignored. Here for backward compatibility.
#define VSARG2_TEXT_BOX  0x800      // Command supports any text box control.
                                    // VSARG2_TEXT_BOX allows a fundamental mode
                                    // key binding to be inherited by a text box
#define VSARG2_NOEXIT_SCROLL 0x1000 // Do not exit scroll caused by using scroll bars.
                                    // Ignored if command does not require an editor control
#define VSARG2_EDITORCTL   0x2000   // Command allowed in editor control.
                                    // VSARG2_EDITORCTL allows a fundamental mode
                                    // key binding to be inherited by a non-MDI editor control
#define VSARG2_NOUNDOS     0x4000   // Do not automatically call _undo('s').
                                    // Require macro to call _undo('s') to
                                    // start a new level of undo.
// Command allowed when editor control is in strict read only mode
// Ignored if command does not require an editor control
#define VSARG2_READ_ONLY   0x10
// Command allowed when editor control window is iconized
// Ignored if command does not require an editor control
#define VSARG2_ICON        0x2


// Command requires any editor control
#define VSARG2_REQUIRES_EDITORCTL       (VSARG2_REQUIRES_MDI_EDITORCTL|VSARG2_EDITORCTL)
#define VSARG2_REQUIRES_MDI_EDITORCTL   0x00010000 // Command requires mdi editor control


#define VSARG2_REQUIRES_AB_SELECTION    0x00020000 // Command requires selection in active buffer
#define VSARG2_REQUIRES_BLOCK_SELECTION 0x00040000 // Command requires block/column selection in any buffer
#define VSARG2_REQUIRES_CLIPBOARD       0x00080000 // Command requires editorctl clipboard
#define VSARG2_REQUIRES_FILEMAN_MODE    0x00100000 // Command requires active buffer to be in fileman mode
#define VSARG2_REQUIRES_TAGGING         0x00200000 // Command requires <ext>_proc_search/find-tag support
//#define VSARG2_REQUIRES_                0x00400000

#define VSARG2_REQUIRES_SELECTION       0x00800000 // Command requires a selection in any buffer
#define VSARG2_REQUIRES_MDI             0x00008000 // Command requires mdi interface may be because
                                                   // it opens a new file or uses _mdi object.

#define VSARG2_REQUIRES_PROJECT_SUPPORT 0x02000000 // Command requires project support
#define VSARG2_REQUIRES_MINMAXRESTOREICONIZE_WINDOW  0x04000000  // Command requires min/max/restore/iconize window support
#define VSARG2_REQUIRES_TILED_WINDOWING    0x08000000            // Command requires tiled windowing
#define VSARG2_REQUIRES_GUIBUILDER_SUPPORT 0x10000000            // Command requires gui builder support

#define VSARG2_EXECUTE_FROM_MENU_ONLY      0x80000000  // This command can only be executed from a menu.
                                                       // This flag is in a way redundant since you can get the same
                                                       // effect with more control by writing an _OnUpdate.  However, it
                                                       // takes much less time to just add this attribute to a command.

#define VSARG2_REQUIRES  (VSARG2_REQUIRES_TAGGING|VSARG2_REQUIRES_MDI_EDITORCTL|VSARG2_REQUIRES_AB_SELECTION|VSARG2_REQUIRES_BLOCK_SELECTION|VSARG2_REQUIRES_CLIPBOARD|VSARG2_REQUIRES_FILEMAN_MODE|VSARG2_REQUIRES_SELECTION|VSARG2_REQUIRES_MDI|VSARG2_REQUIRES_PROJECT_SUPPORT|VSARG2_REQUIRES_MINMAXRESTOREICONIZE_WINDOW|VSARG2_REQUIRES_TILED_WINDOWING|VSARG2_REQUIRES_GUIBUILDER_SUPPORT)

/* vsNameType flags. */

#define VSWWS_STRIP_SPACES     1
#define VSWWS_WORD_WRAP        2
#define VSWWS_JUSTIFY          4

#define VSSHOWSPECIALCHARS_NLCHARS  0x01
#define VSSHOWSPECIALCHARS_TABS     0x02
#define VSSHOWSPECIALCHARS_SPACES   0x04
#define VSSHOWSPECIALCHARS_EOF      0x08
#define VSSHOWSPECIALCHARS_ALL      0xff

#define VSBUF_RETRIEVE     0

#define VSVIEW_HIDDEN -9

// p_buf_flags
#define VSBUFFLAG_HIDDEN        0x1  /* NEXT_BUFFER won't switch to this buffer */
#define VSBUFFLAG_THROW_AWAY_CHANGES 0x2  /* Allow quit without prompting on modified buffer */
#define VSBUFFLAG_KEEP_ON_QUIT 0x4  /* Don't delete buffer on QUIT.  */
#define VSBUFFLAG_REVERT_ON_THROW_AWAY 0x10
#define VSBUFFLAG_PROMPT_REPLACE 0x20
#define VSBUFFLAG_DELETE_BUFFER_ON_CLOSE 0x40   /* Indicates whether a list box/ */

// Predefined object handles

#define VSWID_DESKTOP       1
#define VSWID_APP           2
#define VSWID_MDI           3
#define VSWID_CMDLINE       4
#define VSWID_HIDDEN        5
#define VSWID_STATUS        6

#include <slickc.h>
#define VSSELECT_INCLUSIVE     0x1
#define VSSELECT_NONINCLUSIVE  0x2
#define VSSELECT_CURSOREXTENDS 0x4
#define VSSELECT_BEGINEND      0x8
#define VSSELECT_PERSISTENT    0x10


#define VSSELECT_LINE   1
#define VSSELECT_CHAR   2
#define VSSELECT_BLOCK  4
// Only supported by vsSetSelectType
#define VSSELECT_NONINCLUSIVEBLOCK 8

#define VSOPTION_WARNING_ARRAY_SIZE    1
#define VSOPTION_WARNING_STRING_LENGTH 2
#define VSOPTION_VERTICAL_LINE_COL     3
#define VSOPTION_WEAK_ERRORS           4
#define VSOPTION_MAXIMIZE_FIRST_MDICHILD  5
#define VSOPTION_MAXTABCOL             6
#define VSOPTION_CURSOR_BLINK          7
#define VSOPTION_DISPLAY_TEMP_CURSOR   8
#define VSOPTION_LEFT_MARGIN           9
#define VSOPTION_DISPLAY_TOP_OF_FILE   10
#define VSOPTION_HORIZONTAL_SCROLL_BAR 11
#define VSOPTION_VERTICAL_SCROLL_BAR   12
#define VSOPTION_HIDE_MOUSE            13
#define VSOPTION_ALT_ACTIVATES_MENU    14
#define VSOPTION_DRAW_BOX_AROUND_CURRENT_LINE 15
#define VSOPTION_MAX_MENU_FILENAME_LEN 16
#define VSOPTION_PROTECT_READONLY_MODE 17
#define VSOPTION_PROCESS_BUFFER_CR_ERASE_LINE 18
#define VSOPTION_ENABLE_FONT_FLAGS     19
#define VSOPTION_APIFLAGS              20
#define VSOPTION_HAVECMDLINE           21
#define VSOPTION_QUIET                 22
#define VSOPTION_SHOWTOOLTIPS          23
#define VSOPTION_TOOLTIPDELAY          24
#define VSOPTION_HAVEMESSAGELINE       25
#define VSOPTION_HAVEGETMESSAGELINE    26
#define VSOPTION_MACRO_SOURCE_LEVEL    27
#define VSOPTION_VSAPI_SOURCE_LEVEL    28
#define VSOPTION_APPLY_LOCAL_STATE_FILE_CHANGES 29
#define VSOPTION_EMBEDDED              30   /* Option dropped. See VSP_EMBEDDED property */
#define VSOPTION_DISPLAYVERSIONMESSAGE 31
#define VSOPTION_CXDRAGMIN             32
#define VSOPTION_CYDRAGMIN             33
#define VSOPTION_DRAGDELAY             34
#define VSOPTION_MDI_SHOW_WINDOW_FLAGS 35//4:26pm 4/20/1998
                                         //Dan added for to support hiding mdi
                                         //on startup
#define VSOPTION_SEARCHDEFAULTFLAGS           36
   #define VSSEARCHDEFAULTFLAG_INIT_HISTORY      0x1
   #define VSSEARCHDEFAULTFLAG_INIT_CURWORD      0x2
   #define VSSEARCHDEFAULTFLAG_INIT_SELECTION    0x4
   // INIT_SELECTION can be on with HISTORY or CURWORD
   #define VSSEARCHDEFAULTFLAGC_INIT_MASK        (0x1|0x2)

   #define VSSEARCHDEFAULTFLAG_IGNORE_CASE       0x20
   #define VSSEARCHDEFAULTFLAG_WRAP_AT_BEGIN_END 0x40
   #define VSSEARCHDEFAULTFLAG_RESTORE_CURSOR_AFTER_REPLACE 0x80
   #define VSSEARCHDEFAULTFLAG_LEAVE_SELECTED    0x100
   #define VSSEARCHDEFAULTFLAG_RE                0x200

   #define VSSEARCHDEFAULTFLAG_RE_SYNTAX_UNIX           0x000
   #define VSSEARCHDEFAULTFLAG_RE_SYNTAX_SLICKEDIT      0x800
   #define VSSEARCHDEFAULTFLAG_RE_SYNTAX_BRIEF          0x1000
   #define VSSEARCHDEFAULTFLAGC_RE_SYNTAX_MASK         (0x000|0x800|0x1000)
#define VSOPTION_MAX_STACK_DUMP_LINE_LENGTH 37
#define VSOPTION_MAX_STACK_DUMP_ARGUMENT_NOFLINES 38
#define VSOPTION_NEXTWINDOWSTYLE                  39
#define VSOPTION_CODEHELP_FLAGS        40
// Default line command flags
// Needed for implementing a prefix area for ISPF
// emulation.  See VSLCFLAG_???
#define VSOPTION_LINE_NUMBERS_LEN      41  /* Initial value for VSP_LINENUMBERSLEN when buffer is created. */
#define VSOPTION_LCREADWRITE           42  /* If non-zero and buffer is writeable, VSLCFLAG_READWRITE is added to VSP_LCFLAGS when buffer is created. */
#define VSOPTION_LCREADONLY            43  /* If non-zero and buffer is read only, VSLCFLAG_READWRITE is added to VSP_LCFLAGS when buffer is created. */
#define VSOPTION_LCMAXNOFLINECOMMANDS  44
#define VSOPTION_RIGHT_CONTROL_IS_ENTER 45 /* obsolete */
#define VSOPTION_DOUBLE_CLICK_TIME     46
#define VSOPTION_LCNOCOLON             47
#define VSOPTION_PACKFLAGS1            48  /* Reserved for SlickEdit Inc. - 32-bit int of license flags */
#define VSOPTION_PACKFLAGS2            49  /* Reserved for SlickEdit Inc. - 32-bit int of license flags */
#define VSOPTION_UTF8_SUPPORT          50
#define VSOPTION_UNICODE_CALLS_AVAILABLE  51
#define VSOPTION_OPTIMIZE_UNICODE_FIXED_FONTS 52
#define VSOPTION_JAWS_MODE             53
#define VSOPTION_JGUI_SOCKET 54

#define VSOPTIONZ_PAST_EOF               1000

#define VSOPTIONZ_SPECIAL_CHAR_XLAT_TAB  1001
   #define VSSPECIALCHAR_EOLCH1  0
   #define VSSPECIALCHAR_EOLCH2  1
   #define VSSPECIALCHAR_TAB     2
   #define VSSPECIALCHAR_SPACE   3
   #define VSSPECIALCHAR_VIRTUALSPACE 4
   #define VSSPECIALCHAR_EOF     5

   #define VSSPECIALCHAR_MAX     20

#define VSOPTIONZ_APPLICATION_NAME       1002
#define VSOPTIONZ_SUPPORTED_TOOLBARS_LIST  1003
/* #define VSOPTION_LINE_NUMBERS_LEN      3 */



#define VPJ_SHOWONMENU_HIDEIFNOCMDLINE  'HideIfNoCmdLine'
#define VPJ_SHOWONMENU_NEVER  'Never'
#define VPJ_SHOWONMENU_ALWAYS  'Always'

#define VPJTAG_PROJECT "Project"
#define VPJTAG_MACRO   "Macro"
#define VPJTAG_CONFIG  "Config"
#define VPJTAG_FILES   "Files"
#define VPJTAG_DEPENDENCIES "Dependencies"
#define VPJTAG_DEPENDENCY "Dependency"
#define VPJTAG_EXECMACRO    "ExecMacro"
#define VPJTAG_APPTYPETARGETS    "AppTypeTargets"
#define VPJTAG_APPTYPETARGET    "AppTypeTarget"
#define VPJTAG_TARGET    "Target"
#define VPJTAG_FOLDER    "Folder"
#define VPJTAG_F "F"
#define VPJTAG_MENU    "Menu"

#define VPJX_PROJECT  "/"VPJTAG_PROJECT
#define VPJX_MACRO    VPJX_PROJECT"/"VPJTAG_MACRO
#define VPJX_CONFIG   VPJX_PROJECT"/"VPJTAG_CONFIG
#define VPJX_FILES    VPJX_PROJECT"/"VPJTAG_FILES
#define VPJX_DEPENDENCIES VPJX_PROJECT"/"VPJTAG_DEPENDENCIES
#define VPJX_DEPENDENCY VPJX_DEPENDENCIES"/"VPJTAG_DEPENDENCY
#define VPJX_EXECMACRO VPJX_MACRO"/"VPJTAG_EXECMACRO
#define VPJX_APPTYPETARGETS VPJX_CONFIG"/"VPJTAG_APPTYPETARGETS
#define VPJX_APPTYPETARGET VPJX_APPTYPETARGETS"/"VPJTAG_APPTYPETARGET


#define VPWTAG_WORKSPACE "Workspace"
#define VPWTAG_PROJECTS "Projects"
#define VPWTAG_PROJECT "Project"
#define VPWTAG_ENVIRONMENT "Environment"
#define VPWTAG_SET         "Set"

#define VPWX_WORKSPACE "/"VPWTAG_WORKSPACE
#define VPWX_PROJECTS  VPWX_WORKSPACE"/"VPWTAG_PROJECTS
#define VPWX_PROJECT   VPWX_PROJECTS"/"VPWTAG_PROJECT
#define VPWX_ENVIRONMENT  VPWX_WORKSPACE"/"VPWTAG_ENVIRONMENT
#define VPWX_SET          VPWX_ENVIRONMENT"/"VPWTAG_SET


#define VPTTAG_TEMPLATES  "Templates"
#define VPTTAG_TEMPLATE  "Template"

#define VPTX_TEMPLATES "/"VPTTAG_TEMPLATES
#define VPTX_TEMPLATE  VPTX_TEMPLATES"/"VPTTAG_TEMPLATE

int VSAPI vsLoadFiles(int wid,const char *pszCmdline);
int VSAPI vsGetText(int wid,int Nofbytes,long seekpos,char *pszBuf);
int VSAPI vsGetLine(int wid,char *pszBuf,int BufLen);
int VSAPI vsGetLineRaw(int wid,char *pszBuf,int BufLen);
int VSAPI vsDeleteLine(int wid);
void VSAPI vsInsertLine(int wid,const char *pBuf,int BufLen VSDEFAULT(-1));
void VSAPI vsInsertLineRaw(int wid,const char *pBuf,int BufLen VSDEFAULT(-1));
int VSAPI vsReplaceLine(int wid,const char *pBuf,int BufLen VSDEFAULT(-1));
int VSAPI vsReplaceLineRaw(int wid,const char *pBuf,int BufLen VSDEFAULT(-1));
void VSAPI vsMessage(const char *psz);
void VSAPI vsStickyMessage(const char *psz);
void VSAPI vsTop(int wid);
void VSAPI vsBottom(int wid);
int VSAPI vsDown(int wid,int Noflines);
int VSAPI vsUp(int wid,int Noflines);
int VSAPI vsRight(int wid);
int VSAPI vsLeft(int wid);
int VSAPI vsActivateView(int view_id);
int VSAPI vsTruncQLineLength(int wid,int *pEntireLineLen VSDEFAULT(0),int reserved VSDEFAULT(0 /*IncludeNLChars*/));
int VSAPI vsQLineLength(int wid,int IncludeNLChars);
int VSAPI vsAllocSelection(int AllocBookmark VSDEFAULT(0));
int VSAPI vsFreeSelection(int markid);

int VSAPI vsDeselect(int wid, int markid VSDEFAULT(-1));
int VSAPI vsSelectLine(int wid,int markid VSDEFAULT(-1),int SelectFlags VSDEFAULT(0));
int VSAPI vsSelectChar(int wid,int markid VSDEFAULT(-1),int SelectFlags VSDEFAULT(0));
int VSAPI vsSelectBlock(int wid,int markid VSDEFAULT(-1),int SelectFlags VSDEFAULT(0));
void VSAPI vsCopyToCursor(int wid,int markid VSDEFAULT(-1),int MustBeMinusOne VSDEFAULT(-1));
// pszOptions--> Start an undo step/Record Macro Source/Do refresh/Async shell
// This default options are great for Menu Items and Tool bar
// buttons.  Don't use SMD options in the middle of a macro.
long VSAPI vsExecute(int wid,const char *pszCommand,const char *pszOptions VSDEFAULT("SMDA"));


#define VSFONTLISTFLAG_SCREEN_FONTS  0x1
#define VSFONTLISTFLAG_PRINTER_FONTS 0x2
#define VSFONTLISTFLAG_FIXED_ONLY    0x4
#define VSFONTLISTFLAG_OUPUT_WIDTHxHEIGHT   0x8
#define VSFONTLISTFLAG_OUTPUT_CHARSET  0x10

// List font names or font sizes (pszFontName!=0)
int VSAPI vsFontList(void (VSAPI *pfnCallback)(const char *psz),int flags VSDEFAULT(VSFONTLISTFLAG_SCREEN_FONTS),const char *pszFontName VSDEFAULT(0));
int VSAPI vsFontIsScalable(int flags,const char *pszFontName,void *reserved VSDEFAULT(0));
#define VSFONTTYPE_RASTER    0x001
#define VSFONTTYPE_DEVICE    0x002
#define VSFONTTYPE_TRUETYPE  0x004   // Windows only
#define VSFONTTYPE_FIXED     0x008   // Fixed pitch font
#define VSFONTTYPE_OUTLINE   0x100
#define VSFONTTYPE_KERNING   0x200   // OS/2 only
int VSAPI vsFontQType(int flags,const char *pszFontName,void *reserved VSDEFAULT(0));
int VSAPI vsFontQDefaultCharSet(int flags,const char *pszFontName,const char *pszFontSize);

int VSAPI vsTestEvent(int wid VSDEFAULT(0),char *pszOptions VSDEFAULT(0));
// Some new exported VSAPI calls in 4.0

char **VSAPI vsTagListTagFiles(int reserved VSDEFAULT(0),char *pszExt VSDEFAULT(0),int includeSlickC VSDEFAULT(1));
void VSAPI vsTagSetExtTagFiles(const char *pszExt,char **ppList,int append VSDEFAULT(0));

#define VSCFGMODIFY_ALLCFGFILES  0x001 // For backward compatibility.
                              // New macros should use the constants below.
#define VSCFGMODIFY_DEFVAR    0x002  // Set macro variable with prefix "def_"
#define VSCFGMODIFY_DEFDATA   0x004  // Set symbol with prefix "def_"
#define VSCFGMODIFY_OPTION    0x008  // color, scroll style, insert state or
                                     // any option which the list_config
                                     // command generates source for.
#define VSCFGMODIFY_RESOURCE     0x010  // FORM, BITMAP, MENU, BUTTON BAR, TOOL BAR
#define VSCFGMODIFY_SYSRESOURCE  0x020  // FORM, BITMAP, MENU, BUTTON BAR, TOOL BAR
#define VSCFGMODIFY_LOADMACRO  0x040  // vusermacs is screened out of this.
                                      // Must write state file if user load
#define VSCFGMODIFY_LOADDLL    0x080  // Must write state file if user loads
                                      // a DLL.
#define VSCFGMODIFY_KEYS       0x100  // Modify keys
#define VSCFGMODIFY_USERMACS   0x200  // vusrmacs was loaded.
#define VSCFGMODIFY_MUSTSAVESTATE  (VSCFGMODIFY_LOADMACRO|VSCFGMODIFY_LOADDLL)
#define VSCFGMODIFY_DELRESOURCE  0x400 // Sometimes must write state file
                                       // when resource is deleted.
                                       // This should be used with
                                       // VSCFGMODIFY_RESOURCE or
                                       // VSCFGMODIFY_SYSRESOURCE
void VSAPI vsSetConfigModify(int addFlags);
void VSAPI vsSearchInitSkipped(int reserved VSDEFAULT(0));
char * VSAPI vsSearchQSkipped();
int VSAPI vsSearchQNofSkipped();
int VSAPI vsCheckLineLengths(int wid,int AllowedLineLen,char *pszLineNumbers VSDEFAULT(0),int MaxLineNumbersLen VSDEFAULT(0),int FromCursor VSDEFAULT(0),int *pMaxLineLen VSDEFAULT(0),int CountTrailingBlanks VSDEFAULT(0),int reserved2 VSDEFAULT(0));
int VSAPI vsQIntVar(VSPSZ pszVarName,int DefaultValue);
int VSAPI vsMDIReorder(int wid,int NextWid,int after VSDEFAULT(0));

int VSAPI vsQvcadd_enabled(int editorctl_wid);
int VSAPI vsQvccheckin_enabled(int editorctl_wid);
int VSAPI vsQvccheckout_enabled(int editorctl_wid);
int VSAPI vsQvcdiff_enabled(int editorctl_wid);
int VSAPI vsQvcget_enabled(int editorctl_wid);
int VSAPI vsQvchistory_enabled(int editorctl_wid);
int VSAPI vsQvclock_enabled(int editorctl_wid);
int VSAPI vsQvcmanager_enabled(int editorctl_wid);
int VSAPI vsQvcproperties_enabled(int editorctl_wid);
int VSAPI vsQvcremove_enabled(int editorctl_wid);
int VSAPI vsQvcunlock_enabled(int editorctl_wid);

#define VSTBREFRESHBY_READ_ONLY                  1
#define VSTBREFRESHBY_UNDO                       2
#define VSTBREFRESHBY_REDO                       3
#define VSTBREFRESHBY_SELECTION                  4
#define VSTBREFRESHBY_CREATEDESTROY_MDICHILD     5
#define VSTBREFRESHBY_MDICHILD_WINDOW_STATE      6
#define VSTBREFRESHBY_ADDREMOVE_BOOKMARK         7
#define VSTBREFRESHBY_STARTSTOP_MACRO_RECORDING  8

#define VSTBREFRESHBY_PROJECT                    9
#define VSTBREFRESHBY_INTERNAL_CLIPBOARDS        10
#define VSTBREFRESHBY_SWITCHBUF                  11
#define VSTBREFRESHBY_APPLICATION_GOT_FOCUS      12
#define VSTBREFRESHBY_DEBUGGING                  13

// Start your own values here or just use this one
#define VSTBREFRESHBY_USER                       1000

int VSAPI vstbQRefreshBy();
void VSAPI vstbSetRefreshBy(int tbRefreshBy);

/*
   Specify the VSBMFLAG_SHOWNAME if you want the bookmark
   name displayed at the left edge of the edit window.  Note
   that the user can select not to show any bookmark names
   on the left edge.
*/
#define VSBMFLAG_SHOWNAME     0x1
/*
   VSBMFLAG_STANDARD has the following effects:
     * bookmark is diplayed in bookmark list
     * next_bookmark and prev_bookmark will traverse this bookmark.
*/
#define VSBMFLAG_STANDARD     0x2

/*
   This flag is used by the push_bookmark command.  PUSHED bookmarks
   are mainly useful for tagging where the bookmarks are very temporary.
   By convention, PUSHED bookmarks do not appear on the left edge
   or in the bookmarks dialog and are ignored by all commands excepted
   the pop_bookmark command.  Don't specify the VSBMFLAG_SHOWNAME or
   VSBMFLAG_STANDARD flags when using this flag.

   In case you were wondering, tag boookmarks are named to simplify
   save and restoring bookmarks.
*/
#define VSBMFLAG_PUSHED       0x4

void VSAPI vsBookmarkRestore(int wid,int vsbmflags VSDEFAULT(-1));
void VSAPI vsBookmarkRemove(int i,int free_markid VSDEFAULT(1));
int VSAPI vsBookmarkAdd(const char *pszBookmarkName,
                         int markid,
                         int vsbmflags VSDEFAULT(VSBMFLAG_SHOWNAME|VSBMFLAG_STANDARD),
                         int RealLineNumber VSDEFAULT(-1),
                         int col VSDEFAULT(0),
                         long BeginLineROffset VSDEFAULT(0),
                         char *pszLineData VSDEFAULT(0),
                         char *pszFilename VSDEFAULT(0),
                         char *pszDocumentName VSDEFAULT(0)
                         );
int VSAPI vsBookmarkGetInfo(int i,
                            char *pszBookmarkName VSDEFAULT(0),   // VSMAXBOOKMARKNAME
                            int *pmarkid VSDEFAULT(0),
                            int *pvsbmflags VSDEFAULT(0),
                            int *pbuf_id VSDEFAULT(0),
                            int determineLineNumber VSDEFAULT(1),
                            int *pRealLineNumber VSDEFAULT(0),
                            int *pCol VSDEFAULT(0),
                            long *pBeginLineROffset VSDEFAULT(0),
                            char *pszLineData VSDEFAULT(0),   //VSMAXBOOKMARKLINEDATA
                            char *pszFilename VSDEFAULT(0),     //VSMAXFILENAME
                            char *pszDocumentName VSDEFAULT(0) //VSMAXDOCUMENTNAME
                            );
int VSAPI vsBookmarkFind(const char *pszBookmarkName,int vsbmflags VSDEFAULT(VSBMFLAG_STANDARD));
int VSAPI vsBookmarkQCount();

int vsQReadOnly(int wid);
void VSAPI vsPostCall(int index,char *pBuf,int BufLen VSDEFAULT(-1));
int VSAPI vsUndo(int wid, char option /* URSC*/);
void VSAPI vsDragDropInit();
void VSAPI vsShowCursor(int wid,int onoff);
// Some new exported VSAPI calls in 3.0

void VSAPI vsResetModifiedLineFlags(int wid,int Reserved VSDEFAULT(0));
void VSAPI vsExit(int status);
void VSAPI vsMiniHTMLSetDefaultFixedFont(char *pszFontName,int charset);
void VSAPI vsMiniHTMLSetDefaultFixedFontSize(int size /* 0..7 */,int PointSizeX10);
void VSAPI vsMiniHTMLSetDefaultProportionalFont(char *pszFontName,int charset);
void VSAPI vsMiniHTMLSetDefaultProportionalFontSize(int size /* 0..7 */,int PointSizeX10);
//char * VSAPI vsMiniHTMLQFixedFont();
//int VSAPI vsMiniHTMLQFixedFontSize(int size /* 0..7 */);
//char * VSAPI vsMiniHTMLQProportionalFont();
//int VSAPI vsMiniHTMLQProportionalFontSize(int size /* 0..7 */);
/*
   vsGetMessage returns the message corresponding the error code
   rc. Error codes are listed in rc.h.
*/
char *VSAPI vsGetMessage(int rc,char *pszMessage,int MaxMsgLen,int *pMaxMsgLen VSDEFAULT(0));
char * VSAPI vsGetMessage2(int errorcode);
void VSAPI vsMessageSetParamB(int index,const char *pBuf,int BufLen);
void VSAPI vsMessageSetParamZ(int index,const char *psz);
void VSAPI vsMessageSetParamI(int index,int i);
void VSAPI vsMessageSetVersion(int rc,const char *pszMessage);
void VSAPI vsMessageInitAutoUpdate(const char *pszPath,const char *pszMsgFilename,
                   const char *pszBinaryMsgFilename,
                   const char *pszDefinesFilename,
                   const char *pszMessageCategories,
                   const char *pszDefinesMessageCategories);
void VSAPI vsMessageForceAutoUpdate(const char *pszFilename VSDEFAULT(0));
void VSAPI vsMessageFindExePath(char *pszExePath,  // MAXFILENAME
                                const char *arg0);
/*
   vsGetMessageLine returns what is currently being displayed
   on the message line (or message area).
*/
char *VSAPI vsGetMessageLine(char *pszMessage,int MaxMessageLen,int *pMaxMessageLen VSDEFAULT(0));
int VSAPI vsUpdatePicture(const char *pszFilename,int reserved VSDEFAULT(0));
void VSAPI vsBufCreateTempView(int buf_id,int *pTempViewId,int *pOrigViewId);
void VSAPI vsBufDeleteTempView(int TempViewId,int OrigViewId);
char * VSAPI vsBufGetDocumentName(int buf_id,char *pszDocumentName,int MaxDocumentName,int *pMaxDocumentNameLen VSDEFAULT(0),int defaultToBufferName VSDEFAULT(1));
char * VSAPI vsBufGetName(int buf_id,char *pszBufName,int MaxBufName,int *pMaxBufNameLen VSDEFAULT(0));
#define VSNBFLAG_FIND_HIDDEN  0x1
#define VSNBFLAG_NO_UPDATE_BUFFER_VIEW  0x2
#define VSNBFLAG_NO_REFRESH  0x4

void VSAPI vsNextBuffer(int wid,int nbflags);
void VSAPI vsPrevBuffer(int wid,int nbflags);

#define VSPRINTFLAG_LEFT_HEADER     0
#define VSPRINTFLAG_RIGHT_HEADER    1
#define VSPRINTFLAG_CENTER_HEADER   2
#define VSPRINTFLAG_LEFT_FOOTER     (0<<2)
#define VSPRINTFLAG_RIGHT_FOOTER    (1<<2)
#define VSPRINTFLAG_CENTER_FOOTER   (2<<2)
#define VSPRINTFLAG_TWO_UP          0x10  /* Two columns */
#define VSPRINTFLAG_COLOR           0x20  /* Print color i.e. red green */
#define VSPRINTFLAG_FONTATTRS       0x40  /* Print color coding i.e. bold, italics, etc.*/

typedef struct {
   char szFontName[256];
   int FontSizeX10;         // Pointer size x 10
   int FontFlags;           // VSFONTFLAG_???
   int FontCharSet;         // VSCHARSET_???
   /*
     WARNING: If you set header/footer strings below, make sure you set
     bits 0..3 of the PrintFlags to 0.

         PrintFlags=PrintFlags & ~0xF;

   */
   char szLeftHeader[256];
   char szLeftFooter[256];
   char szCenterHeader[256];
   char szCenterFooter[256];
   char szRightHeader[256];
   char szRightFooter[256];
   // tw stands for twips.  1024 twips is one inch on the printed paper
   int twLeftMargin;   // Left margin between outer edge of paper and printed text
   int twRightMargin;  // Right margin between outer edge of paper and printed text
   int twTopMargin;    // Top margin between outer edge of paper and printed text
   int twBottomMargin; // Bottom margin between outer edge of paper and printed text
   int twAfterHeader;  // This is the space in twips between the header and the first line on the page.
   int twBeforeFooter; // This is the space in twips between the last line on a page and the footer.
   int twSpaceBetween; // This text specifies the width in pixels between columns.
   int PrintFlags;     // VSPRINTFLAGS_???
   int LinenumsEvery;  // Print line numbers every NNN lines.  0 for no line numbers.
} VSPRINTCONFIG;
void VSAPI vsPrintGetConfig(VSPRINTCONFIG *pconfig,int version VSDEFAULT(0));
void VSAPI vsPrintSetConfig(const VSPRINTCONFIG *pconfig,int version VSDEFAULT(0));

#define VSEXTENSIONOPTIONS_VERSION 3
typedef struct {
   char szRefersToExtension[VSMAXEXTENSION];
   char szLexerName[VSMAXLEXERNAME];
#define VSCOLORFLAG_LANGUAGE    0x1
#define VSCOLORFLAG_MODIFY      0x2
#define VSCOLORFLAG_CURRENT_LINE  0x4
   int ColorFlags;
   int LeftMargin;     // 1..
   int RightMargin;    // 1..
   int NewParagraphMargin; // 1..
   int WordWrapStyle;  // see VSWWS_??? flags
   int IndentWithTabs;  // Boolean
   int DisplayLineNumbers;  // Boolean
   int SyntaxExpansion;  // Boolean.  Ignored for fundamental extension
   // We allocated static data for this
   // which you may copy but you may not free
   char *pszTabs;  // String of tab stops
   char szModeName[VSMAXMODENAME];
   char szBeginEndPairs[VSMAXBEGINENDPAIRS];
   char szAliasFilename[VSMAXFILENAME];
   char szEventTableName[VSMAXNAME];
   char szWordChars[VSMAXWORDCHARS];
   int IndentStyle; // see VSINDENTSTYLE_???
   int SyntaxIndent;  // Number of characters to indent.   Ignored for fundamental extension
   // version=1
   int TruncateLength;
   char szEncoding[VSMAXENCODING];
   char szDTD[VSMAXFILENAME];  // This can be a .vtg or .dtd filename
   // version=2
   int UseFileAssociation;
   char szOpenApplication[VSMAXFILENAME*2 /*Commmand Line */];
   // version=3
   char szInheritsFromExtension[VSMAXEXTENSION];
} VSEXTENSIONOPTIONS;
void VSAPI vsUpdateExistingBufferExtensionOptions(const char *pszExtension,const char *pszReserved VSDEFAULT(0),int reserved VSDEFAULT(0));
void VSAPI vsSetDefaultExtensionReferTo(const char *pszExtension,const char *pszReferTo);
void VSAPI vsSetDefaultExtensionInheritsFrom(const char *pszExtension,const char *pszParentExt);
void VSAPI vsSetDefaultExtensionOptions(const char *pszExtension,const VSEXTENSIONOPTIONS *pExtensionOptions,int reserved VSDEFAULT(0),int version VSDEFAULT(VSEXTENSIONOPTIONS_VERSION));
int VSAPI vsGetDefaultExtensionOptions(const char *pszExtension,VSEXTENSIONOPTIONS *pExtensionOptions,int version VSDEFAULT(VSEXTENSIONOPTIONS_VERSION));
void VSAPI vsDeleteExtensionOptions(const char *pszExtension);

#define VSCHARSET_ANSI  0
#define VSCHARSET_DEFAULT 1

#define VSCHARSET_SYMBOL          2
#define VSCHARSET_SHIFTJIS        128
#define VSCHARSET_HANGEUL         129
#define VSCHARSET_GB2312          134
#define VSCHARSET_CHINESEBIG5     136
#define VSCHARSET_OEM             255
//WINVER >= 0x0400)
#define VSCHARSET_JOHAB           130
#define VSCHARSET_HEBREW          177
#define VSCHARSET_ARABIC          178
#define VSCHARSET_GREEK           161
#define VSCHARSET_TURKISH         162
#define VSCHARSET_THAI            222
#define VSCHARSET_EASTEUROPE      238
#define VSCHARSET_RUSSIAN         204

#define VSCHARSET_MAC             77
#define VSCHARSET_BALTIC          186



int VSAPI vsGetDefaultFont(int field,char *pszFontName,int MaxFontName,
                           int *pFontSizex10,
                           int *pFontFlags,int *pCharSet VSDEFAULT(0));
int VSAPI vsSetDefaultFont(int field,char *pszFontName,
                           int FontSizex10,int FontFlags,int CharSet VSDEFAULT(VSCHARSET_DEFAULT));
int VSAPI vsMenuQInfo(int menu_handle,char option VSDEFAULT('C'));
int VSAPI vsMenuDelete(int menu_handle,int position);
int VSAPI vsMenuDestroy(int menu_handle);
int VSAPI vsMenuFind(int menu_handle,const char *pszCommand,int *pmenu_handle,int *pposition,char by_category);
int VSAPI vsMenuGetState(int menu_handle,char *pszFindCommand,
                         int *pflags,char by_category,
                         char *pszItemText VSDEFAULT(0),
                         int MaxItemTextLen VSDEFAULT(0),
                         char *pszCommand VSDEFAULT(0),
                         int MaxCommandLen VSDEFAULT(0),
                         char *pszCategory VSDEFAULT(0),
                         int MaxCategoryLen VSDEFAULT(0),
                         char *pszHelpCommand VSDEFAULT(0),
                         int MaxHelpCommandLen VSDEFAULT(0),
                         char *pszHelpString VSDEFAULT(0),
                         int MaxHelpStringLen VSDEFAULT(0),
                         int *pMaxItemTextLen VSDEFAULT(0),
                         int *pMaxCommandLen VSDEFAULT(0),
                         int *pMaxCategoryLen VSDEFAULT(0),
                         int *pMaxHelpCommandLen VSDEFAULT(0),
                         int *pMaxHelpStringLen VSDEFAULT(0)
                         );
int VSAPI vsMenuInsert(int menu_handle,int position,int flags,
                       const char *pszItemText,const char *pszCommand,
                       const char *pszCategory,
                       const char *pszHelpCommand,
                       const char *pszHelpString);
int VSAPI vsMenuLoad(int wid,int index,char menu_option);
int VSAPI vsMenuSet(int wid,int menu_handle);
int VSAPI vsMenuSetState(int menu_handle,const char *pszFindCommand,
                         int flags,char by_category,
                         const char *pszItemText VSDEFAULT(0),
                         const char *pszCommand VSDEFAULT(0),const char *pszCategory VSDEFAULT(0),
                         const char *pszHelpCommand VSDEFAULT(0),const char *pszHelpString VSDEFAULT(0));
#define VSMF_CHECKED         1
#define VSMF_UNCHECKED       2
#define VSMF_GRAYED          4
#define VSMF_ENABLED         8
#define VSMF_SUBMENU         16

#define VSVPM_LEFTBUTTON   0x0000
#define VSVPM_RIGHTBUTTON  0x0002
#define VSVPM_LEFTALIGN    0x0000
#define VSVPM_CENTERALIGN  0x0004
#define VSVPM_RIGHTALIGN   0x0008
int VSAPI vsMenuShow(int wid,int menu_handle,int vpm_flags,int x,int y);

void VSAPI vsDeleteAll(int wid);
void VSAPI vsSavePos2(int wid,int *pmarkid);
void VSAPI vsRestorePos2(int wid,int markid);
void VSAPI vsRestorePos(int wid,const VSSAVEPOS *pbuf);
void VSAPI vsSavePos(int wid,VSSAVEPOS *pbuf,int reserved VSDEFAULT(0));
int VSAPI vsCommandReplaceQNofChanges();
int VSAPI vsCommandReplace(int wid,const char *pszFindString,const char *pszReplaceString,const char *pszOptions VSDEFAULT(""));
int VSAPI vsCommandFind(int wid,const char *pszFindString,const char *pszOptions VSDEFAULT(""));
int VSAPI vsCommandSave(int wid,const char *pszOutputFilename VSDEFAULT(0), const char *pszOptions VSDEFAULT(0));
void VSAPI vsCommandName(int wid,const char *pszFilename);
void VSAPI vsSelectEditMode(int wid,const char *pszExt VSDEFAULT(0),int reserved VSDEFAULT(0));
int VSAPI vsQLastIndex(char option  /* K W C P */);
void VSAPI vsSetLastIndex(char option  /* K W C P */,int index);
int VSAPI vsQPrevIndex(char option  /* C P */);
void VSAPI vsSetPrevIndex(char option  /* C P */,int index);
int VSAPI vsQLastEvent(int NewLastEvent VSDEFAULT(VS_NULL_KEY),int version VSDEFAULT(0));
int VSAPI vsMouQLastX(int wid VSDEFAULT(0),char option VSDEFAULT('D'));
int VSAPI vsMouQLastY(int wid VSDEFAULT(0),char option VSDEFAULT('D'));
int VSAPI vsCurWord(int wid,char *pszWord,int MaxWordLen,
              int *pPhyiscalStartCol VSDEFAULT(0),
              int option VSDEFAULT(0) /* 1 from cursor, 2- end prev word*/,
              int *pMaxWordLen VSDEFAULT(0));
int VSAPI vsMouCurWord(int wid,int x,int y,
                 int XYAreInScreenCoordinates,
                 int MaybeReturnSelectedText,
                 char *pszWord,int MaxWordLen,
                 int *pPhyiscalStartCol VSDEFAULT(0),
                 int option VSDEFAULT(0) /* 1 from cursor, 2- end prev word*/,
                 int *pMaxWordLen VSDEFAULT(0));
int vsMouQPointer(int wid,int mou_x,int mou_y,int XYAreInScreenCoordinates,int markid,int DefaultMousePointer);
int VSAPI vsNameInfoArg2(int index);
int VSAPI vsCreateTempView(int *pTempViewId,int *pOrigViewId VSDEFAULT(0),const char *pszReserved VSDEFAULT(0));
void VSAPI vsDeleteTempView(int TempViewId,int doDeleteBuffer VSDEFAULT(1));
int VSAPI vsOpenTempView(const char *pszFilename,int *pTempViewId,int *pOrigViewId VSDEFAULT(0),const char *pszLoadOption VSDEFAULT(0),const char *pszReserved VSDEFAULT(0));

int VSAPI vsQDefaultEventTab();
  #define VSMB_ICONMASK         0x000000F0
  #define VSMB_MODEMASK         0x00003000

  #define VSMB_OK               0x00000000
  #define VSMB_OKCANCEL         0x00000001
  #define VSMB_ABORTRETRYIGNORE 0x00000002   /* Not supported on UNIX*/
  #define VSMB_YESNOCANCEL      0x00000003
  #define VSMB_YESNO            0x00000004
  #define VSMB_RETRYCANCEL      0x00000005   /* Not supported on UNIX*/
  #define VSMB_ICONHAND         0x00000010
  #define VSMB_ICONQUESTION     0x00000020
  #define VSMB_ICONEXCLAMATION  0x00000030
  #define VSMB_ICONINFORMATION  0x00000040
  #define VSMB_ICONSTOP         VSMB_ICONHAND
  #define VSMB_ICONNONE         VSMB_ICONMASK
  #define VSMB_DEFBUTTON1       0x00000000
  #define VSMB_DEFBUTTON2       0x00000100
  #define VSMB_DEFBUTTON3       0x00000200

  // VSMB_APPLMODAL is assumed if VSMB_SYSTEMMODAL is not given.
  #define VSMB_SYSTEMMODAL      0x00001000  /* Not supported on UNIX or OS/2 */
  #define VSMB_APPLMODAL        0x00002000  /* Windows TASKMODAL */

  #define VSIDOK     1
  #define VSIDCANCEL 2
  #define VSIDABORT  3
  #define VSIDRETRY  4
  #define VSIDIGNORE 5
  #define VSIDYES    6
  #define VSIDNO     7

int VSAPI vsMessageBox(const char *pszMessage,const char *pszTitle VSDEFAULT(0),int vsmb_flags VSDEFAULT(VSMB_OK));
int VSAPI vsQhide_all_comments_enabled(int wid);
int VSAPI vsQhide_code_block_enabled(int wid);
int VSAPI vsQTaggingSupported(int wid, VSPSZ ext VSDEFAULT(0));
int VSAPI vsIsEditorCtl(int wid,int allowHiddenWindow VSDEFAULT(1));


#define VSCLEXFLAG_OTHER        0x1
/* #define    VSCLEXFLAG_ERROR     =  0x2 */
#define VSCLEXFLAG_KEYWORD      0x4
#define VSCLEXFLAG_NUMBER       0x8
#define VSCLEXFLAG_STRING       0x10
#define VSCLEXFLAG_COMMENT      0x20
#define VSCLEXFLAG_PPKEYWORD    0x40
#define VSCLEXFLAG_LINENUM      0x80
#define VSCLEXFLAG_SYMBOL1      0x100
#define VSCLEXFLAG_SYMBOL2      0x200
#define VSCLEXFLAG_SYMBOL3      0x400
#define VSCLEXFLAG_SYMBOL4      0x800
#define VSCLEXFLAG_FUNCTION     0x1000
#define VSCLEXFLAG_NOSAVE       0x2000
#define VSCLEXFLAG_ATTRIBUTE    0x4000
#define VSCLEXFLAG_UNKNOWNXMLELEMENT  0x8000
#define VSCLEXFLAG_XHTMLELEMENTINXSL 0x10000
// WARNING: Don't add more flags unless
// you fix search flags.
#define VSCLEXFLAG_ALLFLAGS     0x1ffff

int VSAPI vsClexFind(int wid,int clexflags,char option VSDEFAULT('O'),
                     int direction VSDEFAULT(1));

int VSAPI vsQMFNextOccurrenceEnabled(int reserved VSDEFAULT(1));
int VSAPI vsQRefNextOccurrenceEnabled(int reserved VSDEFAULT(1));
int VSAPI vsQNextOccurrenceEnabled();
int VSAPI vsQmflast_enabled();
int VSAPI vsConcurProcessQRunning();
int VSAPI vsConcurProcessQReadRunning();
int VSAPI vsConcurProcessQCol(int wid);
int VSAPI vsConcurProcessIsThisBuffer(int wid);
int VSAPI vsClipboardQNofInternal(void);
// GetProjectName is the old name.  The new name is vsProjectQName
char * VSAPI vsGetProjectName(char *pszFilename,int MaxFilenameLen,int *pMaxFilenameLen VSDEFAULT(0));

char * VSAPI vsWorkspaceQName(char *pszFilename,int MaxFilenameLen,int *pMaxFilenameLen VSDEFAULT(0));
char **VSAPI vsWorkspaceListProjects(int *pNofProjects,int *pActiveProject VSDEFAULT(0));
char *VSAPI vsProjectQName(char *pszFilename,int MaxFilenameLen,int *pMaxFilenameLen VSDEFAULT(0));
char **VSAPI vsProjectListConfigs(int *pNofConfigs,int *pActiveConfig VSDEFAULT(0),int reserved VSDEFAULT(0), int *preserved VSDEFAULT(0));
char *VSAPI vsFileRelative(char *pszDestFilename,const char *pszSourceFilename,const char *pszToDir VSDEFAULT(0),int AddDotDots VSDEFAULT(1));
char *VSAPI vsFileAbsoluteTo(char *pszDestFilename,const char *pszSourceFilename,const char *pszToDir  VSDEFAULT(0));
char *VSAPI vsFileAbsolute(char *pszDestFilename,const char *pszSourceFilename, void *preserved VSDEFAULT(0));
/**
 * Resolve link for pszSourceFilename. UNIX only. If filename does not exist, then
 * "" is returned. If filename is not a link, then original filename is returned.
 * If filename is not an absolute path, then it is assumed relative to current
 * directory.
 * 
 * @param pszSourceFilename Filename to resolve link for
 * 
 * @return Resolved link filename.
 */
char *VSAPI vsFileReadLink(const char *pszSourceFilename);
char * VSAPI vsGetEmulation(char *pszResult,int MaxResult,int *pMaxResultLen VSDEFAULT(0));
void VSAPI vsguiUpdateStatusFont();
int VSAPI vsFileExists(VSPSZ pszFilename);

void VSAPI vsMacroStartRecording(int wid);
void VSAPI vsMacroEndRecording();
int VSAPI  vsMacroQRecording();
int VSAPI  vsMacroQRunning();
void VSAPI vsMacroSetRunning(int value);
int VSAPI  vsMacroQRecordSource();
void VSAPI vsMacroSetRecordSource(int value);
int VSAPI vsMacroQDefining();
int VSAPI vsMacroQDefined();
char *VSAPI vsMacroGetFilename(char *pszFilename,int MaxFilenameLen,int *pMaxFilenameLen VSDEFAULT(0));

void VSAPI vsResetIdle(int reserved VSDEFAULT(-1));
long VSAPI vsQIdle();

#define VSEDITORNAME_INVOCATION_NAME          1
#define VSEDITORNAME_EXE_PATH                 2
#define VSEDITORNAME_STATE_FILENAME           3
#define VSEDITORNAME_AUTORESTORE_FILENAME     4
#define VSEDITORNAME_DDE_SERVER_NAME          5
#define VSEDITORNAME_APPLICATION_NAME         6
char *VSAPI vsGetEditorName(int option,char *pszName,int MaxNameLen,int *pMaxNameLen VSDEFAULT(0));

int VSAPI vsQTextWidth(int wid,const char *pText,int TextLen);
#define VSBUFMATCH_HIDDEN  0x1
#define VSBUFMATCH_EXACT   0x2
#define VSBUFMATCH_VERBOSE   0x4  /* Used by Slick-C only */
#define VSBUFMATCH_EXACT2  0x8    /* Used by Slick-C only, same as VSBUFMATCH_EXACT */
#define VSBUFMATCH_BUFNAMEONLY 0x10
#define VSBUFMATCH_DOCUMENTNAMEONLY 0x20
typedef struct {
   int BufID;
   int ModifyFlags;
   int ReadOnly;
   int BufFlags;
   //char szBufName[1024];
   char szBufName[512];
   char szDocumentName[512];
   char szModeName[128];
} VSBUFMATCHINFO;

int VSAPI vsBufMatch(const char *pszBufName, int *pIndex VSDEFAULT(0), int BufMatchFlags VSDEFAULT(0),
                     VSBUFMATCHINFO *pBufMatchInfo VSDEFAULT(0),int Reserved VSDEFAULT(0));

int VSAPI vsColWidthGet(int wid,int i,int *pwidth);
int VSAPI vsColWidthSet(int wid,int i,int width);
int VSAPI vsColWidthClear(int wid);

#define VSTREE_ROOT_INDEX     0

#define VSTREE_ADD_BEFORE     0x1 /* Add a node before sibling in order */
#define VSTREE_ADD_AS_CHILD   0x2
//These sort flags cannot be used in combination with each other
#define VSTREE_ADD_SORTED_CS       0x4
#define VSTREE_ADD_SORTED_CI       0x8
#define VSTREE_ADD_SORTED_FILENAME 0x10

#define VSTREENODE_HIDDEN   0x1
#define VSTREENODE_BOLD     0x4
#define VSTREENODE_ALTCOLOR 0x8

#define VSLTF_OUTPUT_LINE_NUMBERS   0x0001   // [OBSOLETE] output only line numbers
#define VSLTF_PROCS                 0x0002   // [OBSOLETE] List proctree (def_proctree_flags) only
#define VSLTF_TREE_OUTPUT           0x0004   // [OBSOLETE] Output to a tree control
#define VSLTF_TREE_OUTPUT_HIDDEN    0x0008   // [OBSOLETE] Output to tree control hidden
#define VSLTF_LIST_OUTPUT           0x0010   // [OBSOLETE] Output to list control
#define VSLTF_SKIP_OUT_OF_SCOPE     0x0020   // Skip locals that are out of scope
#define VSLTF_SET_TAG_CONTEXT       0x0040   // Set tagging context at cursor position
#define VSLTF_SET_TAG_MATCHES       0x0080   // [OBSOLETE] Insert tags into match set
#define VSLTF_LIST_OCCURRENCES      0x0100   // Insert references into tags database
#define VSLTF_START_LOCALS_IN_CODE  0x0200   // Parse locals without first parsing header
#define VSLTF_READ_FROM_STRING      0x0400   // [6.0] arg(3)=buffer, arg(6)=buffer_len

int VSAPI vsTreeSetUserInfo(int wid,int iHandle,VSHVAR hvar);
void VSAPI vsRecycleObjects(int onoff);
int VSAPI vsTreeAddItem(int wid,int  iRelativeIndex,const char *pszCaption,int  iFlags,
                        int  iCollapsedBMIndex,int  iExpandedBMIndex,
                        int  iState,int iNodeFlags VSDEFAULT(0));
int VSAPI vsTreeGetFirstChildIndex(int wid,int  iRelativeIndex);
int VSAPI vsHaveClipboard();
int VSAPI vsQUndoStatus(int wid,char undo_option VSDEFAULT('U' /* U or R*/));
int VSAPI vsHaveSelection(int wid,int reserved VSDEFAULT(0));
int VSAPI vsEndSelectCompare(int wid,int markid VSDEFAULT(-1));
int VSAPI vsBeginSelectCompare(int wid,int markid VSDEFAULT(-1));
int VSAPI vsGetSelectedText(int wid,char *pszBuf,int BufLen,int markid VSDEFAULT(-1),int flags VSDEFAULT(-1),const char *pEOLChars VSDEFAULT(0),int EOLCharsLen VSDEFAULT(-1));
int VSAPI vsQSelectedTextLength(int wid,int markid VSDEFAULT(-1),int flags VSDEFAULT(-1),const char *pEOLChars VSDEFAULT(0),int EOLCharsLen VSDEFAULT(-1));
int VSAPI vsBeginSelect(int wid,int markid VSDEFAULT(-1),int LockSelection VSDEFAULT(1));
int VSAPI vsEndSelect(int wid,int markid VSDEFAULT(-1),int LockSelection VSDEFAULT(1));
int VSAPI vsGetSelInfo(int wid,int markid,int *pfirstcol,int *plastcol VSDEFAULT(0),int *pbuf_id VSDEFAULT(0),char *pszBufName VSDEFAULT(0),int MaxBufName VSDEFAULT(0),int *pMaxBufNameLen VSDEFAULT(0));
int VSAPI vsBufEdit(const char *pszFilename,const char * pszLoadOptions VSDEFAULT(""),int IgnoreNotFound VSDEFAULT(1),const char * pszLoadOptions2 VSDEFAULT(""),int quiet VSDEFAULT(0));

int VSAPI vsBufCreate(const char *pszTempOption VSDEFAULT("+t"),const char *pszLoadOptions VSDEFAULT(0),int reserved1 VSDEFAULT(0),long reserved2 VSDEFAULT(0));
void VSAPI vsBufDelete(int buf_id);
int VSAPI vsQLineNumberFromReal(int wid,int RealLineNumber);
int VSAPI vsQLineNumberFromOld(int wid,int OldLineNumber);
int VSAPI vsQRealLineNumberFromLine(int wid,int LineNumber);
int VSAPI vsQOldLineNumberFromLine(int wid,int LineNumber);
char *VSAPI vsEvalExp(char *pszResult /* 80 bytes*/,const char *pszSource, int base VSDEFAULT(10),void *preserved VSDEFAULT(0));

typedef int VSCALLBACK;

// pfn is VSPFNUPDATEEDITORSTATUS
#define VSCALLBACK_WIN_UPDATE_EDITOR_STATUS 0
 //void (VSAPI *pfnGotFocus)(int wid);
#define VSCALLBACK_WIN_GOTFOCUS             1
//void (VSAPI *pfnLostFocus)(int wid);
#define VSCALLBACK_WIN_LOSTFOCUS            2
// pfn is &VSCMDLINE_FUNCTIONS
#define VSCALLBACK_WIN_CMDLINE_FUNCTIONS    3
// void (VSAPI *pfnMessage)(int wid,const char *pszMsg,int Immediate);
#define VSCALLBACK_WIN_MESSAGE              4
// void (VSAPI *pfnGetMessage)(int wid,char *pszMsg,int MaxStringLen);
#define VSCALLBACK_WIN_GET_MESSAGE          5
// int (VSAPI *pfnQueryEndSession)();
#define VSCALLBACK_APP_QUERY_END_SESSION    6
// void (VSAPI *pfnMenuAddFileHistory)(const char *pszFilename);
#define VSCALLBACK_APP_MENU_ADD_FILE_HISTORY 7
// void (VSAPI *pfnMenuAddWorkspaceHistory)(const char *pszFilename);
#define VSCALLBACK_APP_MENU_ADD_WORKSPACE_HISTORY 8
#define VSCALLBACK_APP_MENU_ADD_PROJECT_HISTORY VSCALLBACK_APP_MENU_ADD_WORKSPACE_HISTORY
// void (VSAPI *pfnPopupMenu)(const char *pszMenuName,int menu_handle);
#define VSCALLBACK_APP_POPUP_MENU            9
// void (VSAPI *pfnAddBuffer)(int buf_id,const char *pszBufName,int buf_flags);
#define VSCALLBACK_APP_ADD_BUFFER            10
// void (VSAPI *pfnRenameBuffer)(int buf_id,const char *pszOldBufName,const char *pszNewBufName,int buf_flags);
#define VSCALLBACK_APP_RENAME_BUFFER         11
// int (VSAPI *pfnQNofDebugBitmaps)(int buf_id);
//#define VSCALLBACK_BUF_QNOFDEBUGBITMAPS      12
//// int (VSAPI *pfnQDebugBitmap)(int buf_id,int LineNum,int RealLineNum,int OldLineNum,int wid);
#define VSCALLBACK_BUF_QDEBUGBITMAP          13
// int (VSAPI *pfnSetLineColor)(int buf_id,int wid, int linenum,int LineFlags,
//       VSCOLORINDEX *pColor,int ColorLen,char *pTempLine,int reserved);
#define VSCALLBACK_BUF_SET_LINE_COLOR        14
// void (VSAPI *pfnSetLineColorDiff)(int buf_id,int linenum,VSCOLORINDEX *pColor,int ColorLen);
#define VSCALLBACK_BUF_SET_LINE_COLOR_DIFF   15
// void (VSAPI *pfnSetLineColorAfterDiff)(int buf_id,int linenum,VSCOLORINDEX *pColor,int ColorLen);
#define VSCALLBACK_BUF_SET_LINE_COLOR_DIFF_AFTER  16
// int (VSAPI *pfnReadOnlyError)(int KeyPressed);
#define VSCALLBACK_APP_READ_ONLY_ERROR       17
// void (VSAPI *pfnKeyOrMouseEventRead)(int event);
#define VSCALLBACK_APP_KEY_OR_MOUSE_EVENT_READ 18
// int (VSAPI *pfnQDefaultBitmap)(int wid,int LineNum,int RealLineNum,int OldLineNum,int reserved);
#define VSCALLBACK_APP_BPMQ_DEFAULT_BITMAP   19
// int (VSAPI *pfnMessageBox)(const char *pszMessage,const char *pszTitle,int vsmb_flags);
#define VSCALLBACK_APP_MESSAGEBOX            20
// int (VSAPI *pfnDebugBitmapClick)(int wid,int flags,int NofClicks);
//#define VSCALLBACK_APP_DEBUG_BITMAP_CLICK    21
// void (VSAPI *pfnModalWait)(int BeginEnd,int parent_wid,int reserved,void *preserved);
#define VSCALLBACK_APP_MODAL_WAIT            22
//void (VSAPI *pfnDispatchMessage)(int BeginEnd,MSG *pmsg);
#define VSCALLBACK_APP_DISPATCH_MESSAGE      23
//void (VSAPI *pfnTagFileRefresh)();
#define VSCALLBACK_APP_TAG_FILE_REFRESH      24
//void (VSAPI *pfnTagFileAddRemove)(VSPSZ pszTagFilename,VSPSZ pszOption);
#define VSCALLBACK_APP_TAG_FILE_ADD_REMOVE   25
//void (VSAPI *pfnTagFileModified)(VSPSZ pszTagFilename);
#define VSCALLBACK_APP_TAG_FILE_MODIFIED     26
//void (VSAPI *pfnMFFindActivateToolbarAndSearchTab)();
#define VSCALLBACK_APP_MFFIND_ACTIVATE_TOOLBAR_AND_SEARCH_TAB   27
//int (VSAPI *pfnMFFindIsToolbarVisible)();
#define VSCALLBACK_APP_MFFIND_IS_TOOOLBAR_VISIBLE 28
//int (VSAPI *pfnMFFindQEditorCtlWID)();
#define VSCALLBACK_APP_MFFIND_QEDITOR_CTL_WID 29
//void (VSAPI *pfnMFFindCloseToolbar)();
#define VSCALLBACK_APP_MFFIND_CLOSE_TOOLBAR   30
// void (VSAPI *pfnPopupMenu2)(const char *pszMenuName,int vtpm_flags,int x,int y);
#define VSCALLBACK_APP_POPUP_MENU2            31
// void (VSAPI *pfnDeleteWindow)(int wid,int modal)
#define VSCALLBACK_APP_DELETE_WINDOW          32
// void (VSAPI * vspfnRefreshBreakPoints)(int BPMRefreshFlags);
#define VSCALLBACK_APP_REFRESH_BREAKPOINTS    33
// void (VSAPI * vspfnBreakPointLinedDeleted)(int BreakPointIndex, int flags, void *puserdata);
#define VSCALLBACK_APP_BREAKPOINT_LINE_DELETED     34
// void (VSAPI *pfnRenameDocument)(int buf_id,const char *pszOldDocName,const char *pszNewDocName,int buf_flags);
#define VSCALLBACK_APP_RENAME_DOCUMENT        35
// int (VSAPI * vspfnDiffMultiFile)(char *pszFilename1,char *pszFilename2,int state);
#define VSCALLBACK_APP_DIFF_MULTIFILE         36
// int (VSAPI * vspfnDifftags)(char *pszTagname,int state);
#define VSCALLBACK_APP_DIFF_TAGS              37
// int (VSAPI * vspfnDiffSave)(int iViewId,int iFileId,char *pszTitle);
#define VSCALLBACK_APP_DIFF_SAVE              38

void VSAPI vsCallbackSet(int id,VSCALLBACK vscallback,void *pfn);
/*
   vsCallbackActivate forces immediate update of
   callbacks for the following:

     VSCALLBACK_WIN_CMDLINE_FUNCTIONS
     VSCALLBACK_WIN_MESSAGE
     VSCALLBACK_WIN_GET_MESSAGE

   VSE's implementation of the above editor control callbacks
   require global callback data.  vsExecute updates the
   global callback data.  However if you use vsCallIndex
   you might want to activate the callbacks.
*/
void VSAPI vsCallbackActivate(int wid);
typedef int VSCALLBACK_AR;
// void (VSAPI *pfnInsertLine)(int buf_id,int AfterLineNum,int Noflines)
#define VSCALLBACK_AR_BUF_LINES_INSERTED  0
// void (VSAPI *pfnDeleteLine)(int buf_id,int FirstLinenum,int Noflines)
#define VSCALLBACK_AR_BUF_LINES_DELETED   1
// void (VSAPI *pfnDeleteBuffer)(int buf_id);
#define VSCALLBACK_AR_APP_DELETE_BUFFER   2
// void (VSAPI *pfnTextChange)(int buf_id,int wid, long StartMod,long EndMod);
#define VSCALLBACK_AR_BUF_TEXT_CHANGE     3
// void (VSAPI *pfnSelectMode)(int buf_id,int wid,const char *pszExtension);
#define VSCALLBACK_AR_APP_SELECT_MODE     4

// void (VSAPI *pfnDeleteText)(int buf_id,long StartOffset,long EndOffset)
#define VSCALLBACK_AR_BUF_DELETE_TEXT   5

// void (VSAPI *pfnInsertText)(int buf_id,long StartOffset,long NofBytes)
#define VSCALLBACK_AR_BUF_INSERT_TEXT   6

// void (VSAPI *pfnReplaceText)(int buf_id,long StartOffset,long InsertNofBytes,long DeleteNofBytes)
#define VSCALLBACK_AR_BUF_REPLACE_TEXT   7


// void (VSAPI *pfnInsertLine)(int buf_id,int AfterLineNum,int Noflines,int SplitLineCase)
#define VSCALLBACK_AR_BUF_LINES_INSERTED2  8

// void (VSAPI *pfnDeleteLine)(int buf_id,int FirstLinenum,int Noflines,int JoinLineCase)
#define VSCALLBACK_AR_BUF_LINES_DELETED2   9

int VSAPI vsCallbackAdd(int id,
                         VSCALLBACK_AR vscallback,
                         void *pfn,
                         int reserved1 VSDEFAULT(0),
                         int reserved2 VSDEFAULT(0));
int VSAPI vsCallbackRemove(int id,VSCALLBACK_AR vscallback,void *pfn);


void VSAPI vsWinSetData(int wid,void *pdata);
void *VSAPI vsWinQData(int wid);

void VSAPI vsBufSetData(int buf_id,void *pdata);
void *VSAPI vsBufQData(int buf_id);
#define VSCOLORINDEX unsigned char

VSCOLORINDEX VSAPI vsAllocColor(int wid);
void VSAPI vsFreeColor(int wid,VSCOLORINDEX ColorIndex);
void VSAPI vsSetTextColor(int wid,VSCOLORINDEX *pColor,int ColorLen);
void VSAPI vsGetTextColor(int wid,VSCOLORINDEX *pColor,int ColorLen);
//int VSAPI vsClexFind(int wid,int clex_flags, const char *options="O");


int VSAPI vsIsWindowValid(int wid);
int VSAPI vsLastWindowID();
void VSAPI vsMoveWindow(int wid,int x,int y,int width,int height,char state VSDEFAULT(0),int reserved VSDEFAULT(1));

//#define VSCFG_MENU              (-1)
#define VSCFG_DIALOG                (-2)
#define VSCFG_HEX_SOURCE_WINDOW     (-5)
#define VSCFG_UNICODE_SOURCE_WINDOW (-6)
#define VSCFG_FILE_MANAGER_WINDOW   (-7)

#define VSCFG_SELECTION          1
#define VSCFG_WINDOW_TEXT        2
#define VSCFG_CLINE              3
#define VSCFG_SELECTED_CLINE     4
#define VSCFG_MESSAGE            5
#define VSCFG_STATUS             6
#define VSCFG_CMDLINE            7
#define VSCFG_CURSOR             8
//VSCFG_CMDLINE_SELECT   = 9
//VSCFG_LIST_BOX_SELECT  = 10
//VSCFG_LIST_BOX         = 11
//VSCFG_ERROR
#define VSCFG_MODIFIED_LINE       13
#define VSCFG_INSERTED_LINE       14
/* color not yet configurable for VSCFG_FUNCTION_HELP*/
#define VSCFG_FUNCTION_HELP       15
#define VSCFG_FUNCTION_HELP_FIXED 16
#define VSCFG_KEYWORD             17
#define VSCFG_LINENUM             18
#define VSCFG_NUMBER              19
#define VSCFG_STRING              20
#define VSCFG_COMMENT             21
#define VSCFG_PPKEYWORD           22
#define VSCFG_SYMBOL1             23
#define VSCFG_SYMBOL2             24
#define VSCFG_SYMBOL3             25
#define VSCFG_SYMBOL4             26
#define VSCFG_IMAGINARY_LINE      27
#define VSCFG_NOSAVE_LINE         27
#define VSCFG_FUNCTION            28
#define VSCFG_FILENAME            30
#define VSCFG_HILIGHT             31
#define VSCFG_ATTRIBUTE           32

#define  VSFONTFLAG_BOLD    0x1
#define  VSFONTFLAG_ITALIC  0x2
#define  VSFONTFLAG_STRIKE_THRU 0x4
#define  VSFONTFLAG_UNDERLINE   0x8
#define  VSFONTFLAG_PRINTER     0x200

int VSAPI vsSetDefaultColor(int cfgfield,int FGColor,int SetFGColor,
                             int BGColor VSDEFAULT(0),int SetBGColor VSDEFAULT(0),
                             int FontFlag VSDEFAULT(0),int SetFontFlag VSDEFAULT(0));
int VSAPI vsGetDefaultColor(int cfgfield,int *pFGColor,int *pBGColor,
                             int *pFontFlag);
int VSAPI vsQueryEndSession();
char *VSAPI vsGetDefaultOptionZ(int option,char *pszResult,int MaxResult,int *pMaxResultLen VSDEFAULT(0));
int VSAPI vsSetDefaultOptionZ(int option,const char *pszResult);

#define VSCODEHELPFLAG_AUTO_FUNCTION_HELP   0x1
#define VSCODEHELPFLAG_AUTO_LIST_MEMBERS    0x2
// When on, pressing space bar during list members always
// inserts a space.
#define VSCODEHELPFLAG_SPACE_INSERTS_SPACE  0x4
// When on, selecting an item in during list members which
// requires an open paren,'<', or additional characters,
// automatically inserts the additinal characters.
#define VSCODEHELPFLAG_INSERT_OPEN_PAREN  0x8
// When on, pressing space during list members completes
// the word.
#define VSCODEHELPFLAG_SPACE_COMPLETION   0x10
// Get comments while doing list help
#define VSCODEHELPFLAG_DISPLAY_MEMBER_COMMENTS 0x20
// Get comments with doing function help (not implemented)
#define VSCODEHELPFLAG_DISPLAY_FUNCTION_COMMENTS 0x40
// Disable auto syntax help on space key
#define VSCODEHELPFLAG_AUTO_SYNTAX_HELP 0x80
// Replace identifier after cursor, not just before
#define VSCODEHELPFLAG_REPLACE_IDENTIFIER  0x100

int VSAPI vsQDefaultOption(int option);
int VSAPI vsSetDefaultOption(int option,int value);

void VSAPI vsBufName2Caption(int wid,char *pszCaption,int MaxCaptionLen,char state,int *pMaxCaptionLen VSDEFAULT(0));
void VSAPI vsSetFocus(int wid);
void VSAPI vsSetFocus2(int wid);

// IF GUI header files have been included
#if defined(VSAPI_H) || defined(SYSAPI_H)
   #if VSUNIX || (defined(UNIX) && UNIX)
      #define VSSYSHWND void *
   #else
      #define VSSYSHWND HWND
   #endif
   // Create an mdi instance and set VSP_HWNDFRAME and VSP_HWND properties
   // Currently we only support one MDI frame.
   int VSAPI vsRegisterWindow(VSSYSHWND hwndframe,VSSYSHWND hwndclient,int oi VSDEFAULT(VSOI_FORM));
   void VSAPI vsUnregisterWindow(int wid);
   void VSAPI vsMDIRegisterStatusWindow(int mdi_wid,VSSYSHWND hwndframe,VSSYSHWND hwnd);
   int VSAPI vsMDICreate(VSSYSHWND hwndframe,VSSYSHWND hwnd,VSSYSHWND reserved);
   int VSAPI vsMDICreate_internal(VSSYSHWND hwndframe,VSSYSHWND hwnd,VSSYSHWND hwndmdiclient);
#define  VSBDS_NONE   0
#define  VSBDS_FIXED_SINGLE  1
   int VSAPI vsCreateEditorCtl(int wid,VSSYSHWND hwndparent,int x,int y,int width,int height,
                               int BorderStyle VSDEFAULT(VSBDS_FIXED_SINGLE),
                               int visible VSDEFAULT(1),
                               int buf_id VSDEFAULT(-1),void *pdata VSDEFAULT(0),int mdi_wid VSDEFAULT(0),int reserved1 VSDEFAULT(0),long reserved2 VSDEFAULT(0));
   void VSAPI vsDestroyEditorCtl(int wid,long reserved VSDEFAULT(0));
   /**
    * Create a SWT form. An SWT form is used as an intermediary between an OEM
    * window and the editor control. Even though the name is "SWT", derived
    * from SWT used by Eclipse, it can be used to interface between any
    * supported OS and the editor control.
    * 
    * @param hwndparent native parent window. This is HWND for Windows, Widget for Motif, Window for X11.
    * @param x
    * @param y
    * @param width
    * @param height
    * @param visible
    * @param preserved
    * @param reserved1
    * 
    * @return 
    */
   int VSAPI vsCreateSWTForm(VSSYSHWND hwndparent,int x,int y,
                               int width,int height,
                               int BorderStyle VSDEFAULT(VSBDS_NONE),
                               int visible VSDEFAULT(1),
                               void *preserved VSDEFAULT(0),
                               int reserved1 VSDEFAULT(0));
   /**
    * Destroy an SWT form.
    * 
    * @param wid       form ID
    * @param reserved  reserved
    */
   void VSAPI vsDestroySWTForm(int wid,long reserved VSDEFAULT(0));
/**
 * Execute the command bound to the specified event (key) if one exists.
 *
 * @param wid    Window id of window that should perform the command for the specified key
 * @param event  Key or key combination to use to find the command bound to that key.  The values
 *               come from vskeys.h
 * @param checkCtrlAlt
 *               Flag: 1 to also check for CONTROL and/or ALT modifier keys being pressed before the key is executed, 0 to ignore the modifier keys
 *
 * @return 0 if no command for the specified key or key sequence.  <> if command found
 */
int VSAPI vsMaybeExecuteKey(int wid, int event, int checkCtrlAlt);

/**
 *
 * Returns command index of command bound to the specified event (key)
 *
 * @param wid   Window id of window that is the context for the key.  This is
 *              important because some key bindings are "document mode" dependent
 * @param event The key or key sequence we want to find the bound command for.  Values come from
 *              vskeys.h
 *
 * @return 0 if no command is bound to this key, otherwise it returns the command index
 *
 **/
int VSAPI vsCommandIndexForKey(int wid, int event);


   #if VSUNIX
      int VSAPI vsXDispatchXEvent(XEvent * pevent);
      void VSAPI vsXRegisterKeysToIgnore(unsigned int startKey,unsigned int endKey
                                         ,unsigned int shift
                                         ,unsigned int control
                                         ,unsigned int alt
                                         ,unsigned int anyKey VSDEFAULT(1));
      void VSAPI vsXRegisterX11Dispatcher(int (*xdispatcher)(XEvent * event));
      void VSAPI vsXIdleProcessing();
      void VSAPI vsKillFocus(int wid);
      // Register a function to allocate a pixel given an RGB tripple.
      // The function must have the following functionality:
      //
      //    colorAllocProc returns a pixel given the RGB values.
      //    colorAllocProc also returns the actual RGB values of the
      //    returning pixel. This is needed in case an approximation
      //    is used for "closest".
      //
      //    If closest is 1, colorAllocProc MUST allocate a pixel. If an
      //    exact match is not found, return an existing pixel with a closest
      //    matching RGB value. When closest is 1, colorAllocProc always
      //    return 0 to indicate a success completion.
      //
      //    When closest is 0, the proc should return 0 for success
      //    pixel allocation and !0 for error.
      void vsXRegisterColorAllocProc(int (*colorAllocProc)(unsigned long rrggbb, // 0x00RRGGBB
                                                           int closest,
                                                           unsigned long * returnPixel,
                                                           unsigned long * returnActualRGB // 0x00RRGGBB
                                                           )
                                     );
      // Register a function to free a pixel previously allocated by
      // calling colorAllocProc.
      // The function must have the following functionality:
      //
      //    colorDeallocProc should return 0 for success and !0 for error.
      void vsXRegisterColorDeallocProc(int (*colorDeallocProc)(unsigned long pixel));
      // Register a function to set the mouse pointer shape for the shell
      // container that holds the editor control. All other shells created
      // by the editor control will not be affected.
      // Function param:
      //    cursor must be either an X window cursor or
      //           0 to clear the cursor (ie. XUndefineCursor())
      void vsXRegisterResetCursorProc(void (*resetCursorProc)(int editorID, // editor control ID
                                                              Cursor cursor)
                                      );
      // Set the foreground and background color of the specified editor control.
      // These colors affect the colors of dialogs created by the editor control.
      // Color coding colors are not affected.
      //
      // NOTE: For now, the changes are global and not per editor control.
      //       Pass 0 for editorID. Call before calling vsCreateEditorCtl().
      void vsXSetEditorColors(int editorID,
                              unsigned long bgRGB, // 0x00RRGGBB
                              unsigned long fgRGB  // 0x00RRGGBB
                              );
      // Set the foreground and background scrollbar colors for the specified
      // editor control.
      //
      // NOTE: For now, the changes are global and not per editor control.
      //       Pass 0 for editorID. Call before calling vsCreateEditorCtl().
      void vsXSetScrollBarColors(int editorID,
                                 unsigned long bgRGB, // 0x00RRGGBB
                                 unsigned long fgRGB,
                                 unsigned long troughRGB,
                                 unsigned long seRGB,
                                 unsigned long tsRGB,
                                 unsigned long bsRGB
                                 );
      // Set the scrollbar size attributes the specified editor control.
      //
      // NOTE: For now, the changes are global and not per editor control.
      //       Pass 0 for editorID. Call before calling vsCreateEditorCtl().
      void vsXSetScrollBarSizes(int editorID,
                                unsigned int bodyWidth,
                                unsigned int shadowThickness, // 1 or 2
                                unsigned int highlightThickness, // unsused
                                unsigned int borderWidth // unused
                                );
      // Register a shadow color calculating procedure.
      //
      // The proc performs the following:
      //    Given the background RGB color value, calculates the matching
      //    foreground, top shadow, bottom shadow, and select/recessed RGB color
      //    values.
      void vsXRegisterQueryShadowColors(void (*proc)(unsigned long bgRGB,   // base color 0x00RRGGBB
                                                     unsigned long * fgRGB, // return best foreground color for max contrast
                                                     unsigned long * tsRGB, // return top shadow
                                                     unsigned long * bsRGB, // return bottom shadow
                                                     unsigned long * seRGB  // return select/recessed color
                                                     )
                                        );
      // Check to see if the specified X window is a descendant of some
      // editor control. If so, return the editor control's ID.
      // Retn: editor control ID,
      //       0 for X window not descendant of any editor control
      int vsXWindowToEditorID(Window xw);
      // Register a callback to receive all X events that gets pulled off
      // the X event queue by the editor control.
      //
      // The proc return value has the following meaning.
      // Retn: 1 to indicate that the event has been used by the callback
      //         and that the editor control should ignore it. Please note
      //         that certain event like BUTTONRELEASE should not be
      //         consumed because it may cause the editor control to lose
      //         its state.
      //       0 to indicate that the event should be processed normally
      //         by the editor control
      void vsXRegisterTightLoopPeekProc(int (* proc)(XEvent * event));
      // Register a function to get, peek, and check for pending X event.
      //
      // The proc parameters are:
      //    display  ==> X connection
      //    mode     ==> 0 -- Check to see if there is at least one pending X event.
      //                      Return 1 to indicate event pending, 0 for none pending.
      //                 1 -- Get the next X event. If none, block and wait until one is available.
      //                      Return 0.
      //                 2 -- Peek the next X event. If none, block and wait until one is available.
      //                      Return 0.
      //                 3 -- Put the specified X event back onto its queue.
      //    event    ==> Returning X event for "get" and "peek" modes
      void vsXRegisterXGetEvent(int (*proc)(Display * display, int mode, XEvent * event));
   #endif

#endif

#if WIN32
   void VSAPI vsDropFiles(unsigned int wparam);
#elif defined(OS2386APP)
   void VSAPI vsDropFiles(void *wparam);
#else
   #define vsDropFiles(a)
#endif
#define VSBBSIDE_LEFT    1
#define VSBBSIDE_TOP     2
#define VSBBSIDE_RIGHT   3
#define VSBBSIDE_BOTTOM  4
int VSAPI vsQButtonBar(int wid,int bbside);
void VSAPI vsMDISetActiveChild(int wid);
int VSAPI vsSetFocusToModalDialog();
int VSAPI vsAppHasFocus();
void VSAPI vsGetServerName(char *pszServerName,int MaxServerNameLen,int *pMaxServerNameLen VSDEFAULT(0));
EXTERN_C_END


typedef struct {
   /*

       PARAMETERS
          wid       Editor control window handle returned from
                    vsCreateEditorCtl.  This may be 0.
                    You can use this to determine the command
                    line instance, if you have different
                    command lines for each editor control.

       REMARKS
          Forces the command line paint messages to update
   */
   void (VSAPI *pfnCmdLineUpdateWindow)(int wid);
   /*

       PARAMETERS
          wid       Editor control window handle returned from
                    vsCreateEditorCtl.  This may be 0.
                    You can use this to determine the command
                    line instance, if you have different
                    command lines for each editor control.

       REMARKS
          Sets focus to the command line.
   */
   void (VSAPI *pfnCmdLineSetFocus)(int wid,int Reserved);
   /*

       PARAMETERS
          wid       Editor control window handle returned from
                    vsCreateEditorCtl.  This may be 0.
                    You can use this to determine the command
                    line instance, if you have different
                    command lines for each editor control.

       RETURN
          Returns editor control window handle.  This function
          is clearly needed when the "wid" parameter is 0.
          We also call this function when "wid" is not 0 in
          which case you should just return "wid".
   */
   int (VSAPI *pfnCmdLineQEditorCtl)(int wid);
   /*

       PARAMETERS
          wid       Editor control window handle returned from
                    vsCreateEditorCtl.  This may be 0.
                    You can use this to determine the command
                    line instance, if you have different
                    command lines for each editor control.

       REMARKS
          Moves the cursor one character to the left.
   */
   void (VSAPI *pfnCmdLineLeft)(int wid);
   /*

       PARAMETERS
          wid       Editor control window handle returned from
                    vsCreateEditorCtl.  This may be 0.
                    You can use this to determine the command
                    line instance, if you have different
                    command lines for each editor control.

       REMARKS
          Moves the cursor one character to the right.
   */
   void (VSAPI *pfnCmdLineRight)(int wid);
   /*

       PARAMETERS
          wid       Editor control window handle returned from
                    vsCreateEditorCtl.  This may be 0.
                    You can use this to determine the command
                    line instance, if you have different
                    command lines for each editor control.

       REMARKS
          (Like Backspace) Deletes the previous character.
   */
   void (VSAPI *pfnCmdLineRubout)(int wid);
   /*

       PARAMETERS
          wid       Editor control window handle returned from
                    vsCreateEditorCtl.  This may be 0.
                    You can use this to determine the command
                    line instance, if you have different
                    command lines for each editor control.

       REMARKS
          (Like the Del key) Deletes the character under the
          cursor.
   */
   void (VSAPI *pfnCmdLineDeleteChar)(int wid);
   /*

       PARAMETERS
          wid       Editor control window handle returned from
                    vsCreateEditorCtl.  This may be 0.
                    You can use this to determine the command
                    line instance, if you have different
                    command lines for each editor control.
          StartCol  Start column of selection. 1 specifies
                    first character.  Do nothing if
                    less than 1.
          EndCol    End column of selection. 1 specifies
                    first character.  Do nothing if
                    less than 1.

       REMARKS
          Sets the cursor and the selection.
          If StartCol==EndCol, just place the cursor.
          If EndCol<StartCol then the cursor is placed
          at the left of the selection.
   */
   void (VSAPI *pfnCmdLineSetSel)(int wid,int StartCol,int EndCol);
   /*

       PARAMETERS
          wid       Editor control window handle returned from
                    vsCreateEditorCtl.  This may be 0.
                    You can use this to determine the command
                    line instance, if you have different
                    command lines for each editor control.
          pStartCol  Set to start column of selection or
                     cursor position if their is no selection.
                     1 specifies first character.
          pEndCol    Set to End column of selection or
                     cursor position if their is no selection.
                     1 specifies first character.
   */
   void (VSAPI *pfnCmdLineGetSel)(int wid,int *pStartCol,int *pEndCol);
   /*

       PARAMETERS
          wid       Editor control window handle returned from
                    vsCreateEditorCtl.  This may be 0.
                    You can use this to determine the command
                    line instance, if you have different
                    command lines for each editor control.
          pPrompt   Prompt to be displayed before command line.
          PromptLen  Number of characters in prompt.

       REMARKS
          Sets the prompt displayed before the command line.
   */
   void (VSAPI *pfnCmdLineSetPrompt)(int wid,const char *pPrompt,int PromptLen);
   /*

       PARAMETERS
          wid       Editor control window handle returned from
                    vsCreateEditorCtl.  This may be 0.
                    You can use this to determine the command
                    line instance, if you have different
                    command lines for each editor control.
          pBuf      New text for command line.
          BufLen    Number of characters pBuf.

       REMARKS
          Sets the text displayed on the command line.
   */
   void (VSAPI *pfnCmdLineSetText)(int wid,const char *Buf,int BufLen);
   /*

       PARAMETERS
          wid       Editor control window handle returned from
                    vsCreateEditorCtl.  This may be 0.
                    You can use this to determine the command
                    line instance, if you have different
                    command lines for each editor control.
          pBuf      New text for command line.
          BufLen    Number of characters pBuf.

       REMARKS
          Inserts or replaces characters as if the user typed them from
          the keyboard.  This should replace the characters if
          currently in replace mode.
   */
   void (VSAPI *pfnCmdLineKeyin)(int wid,const char *pBuf,int BufLen);
   /*

       PARAMETERS
          wid       Editor control window handle returned from
                    vsCreateEditorCtl.  This may be 0.
                    You can use this to determine the command
                    line instance, if you have different
                    command lines for each editor control.
          pBuf        Set to command line text
          MaxBufLen   Number of characters allocated to pBuf.
          pMaxBufLen  If not 0, this is set to the number of
                      characters required by pBuf.

       REMARKS
          Retrieves the text on the command line.
   */
   void (VSAPI *pfnCmdLineGetText)(int wid,char *pBuf,int MaxBufLen,int *pMaxBufLen);
   /*

       PARAMETERS
          wid       Editor control window handle returned from
                    vsCreateEditorCtl.  This may be 0.
                    You can use this to determine the command
                    line instance, if you have different
                    command lines for each editor control.
          pBuf        Set to command line prompt
          MaxBufLen   Number of characters allocated to pBuf.
          pMaxBufLen  If not 0, this is set to the number of
                      characters required by pBuf.

       REMARKS
          Retrieves the text on the command line prompt.
   */
   void (VSAPI *pfnCmdLineGetPrompt)(int wid,char *pBuf,int MaxBufLen,int *pMaxBufLen);
   /*

       PARAMETERS
          wid       Editor control window handle returned from
                    vsCreateEditorCtl.  This may be 0.
                    You can use this to determine the command
                    line instance, if you have different
                    command lines for each editor control.

       RETURN
          Returns the current insert/replace mode state.
   */
   int (VSAPI *pfnCmdLineQInsertState)(int wid);
   /*

       PARAMETERS
          wid       Editor control window handle returned from
                    vsCreateEditorCtl.  This may be 0.
                    You can use this to determine the command
                    line instance, if you have different
                    command lines for each editor control.
          OnOff     New instert/replace mode state.

       REMARKS
          Sets the insert/replace mode state.  When in
          replace mode characters of replaced as the
          user types.
   */
   void (VSAPI *pfnCmdLineSetInsertState)(int wid,int OnOff);
   /*

       PARAMETERS
          wid       Editor control window handle returned from
                    vsCreateEditorCtl.  This may be 0.
                    You can use this to determine the command
                    line instance, if you have different
                    command lines for each editor control.
          visible   New visible state of command line.

       REMARKS
          Determines whether command line and prompt are visible.
   */
   void (VSAPI *pfnCmdLineSetVisible)(int wid,int visible);
   void (VSAPI *pfnjunk2)();
   void (VSAPI *pfnjunk3)();
   void (VSAPI *pfnjunk4)();
   void (VSAPI *pfnjunk5)();
   void (VSAPI *pfnjunk6)();
   void (VSAPI *pfnjunk7)();
   void (VSAPI *pfnjunk8)();
   void (VSAPI *pfnjunk9)();
   void (VSAPI *pfnjunk10)();
} VSCMDLINE_FUNCTIONS;

/*
    This API version has nothing to do with the editor version.
*/
#define VSAPIVERSION  2
typedef struct {
/*****************Some Required fields********************************/
   /*
       Set this field to VSAPIVERSION.
   */
   int ApiVersion;
   /*
       Windows: (HINSTANCE) Application hinstance.
       OS/2:  (HAB) Initialized presentation manager handle.
       UNIX:  This is an X Display
   */
#if VSUNIX
   Display * hinstance;
#else
   long hinstance;
#endif

   /*
         Path to Visual SlickEdit binaries directory.  This path
         REQUIRES A TRAILING BACKSLASH.
   */
   const char *pszExecutablePath;
   /*
       OEM's should place all invocation options in the
       "Environment" section of the vslick.ini file in a variable
       called VSLICK.  For now, we recommend you set argc and
       argv to 0.  You can use other API's to do things like
       open a file and go to a line.

       Visual SlickEdit uses (argc,argv) for historical reasons.

       Invocation arguments are concatenated as follows before they are
       processed.

          %VSLICK%" "argv[0]" "argv[1]" "argv[2]"...

       Double quotes are placed around argv[i] arguments which have
       spaces.
   */
   int argc;     // Number of null terminated strings in argv
   char **argv;  // Array of null terminated strings
   /*
         REMARKS:
              Specifies a directory to store configuration files.
              OEM's must always specify a configuration directory that
              does not conflict with the configuration directory
              Visual SlickEdit uses for Visual SlickEdit customers.
              Visual SlickEdit will attempt to create this
              directory if it does not exist.

         OEM directory layout
            <OEMproduct>\vslick\win\    Visual SlickEdit binaries
            <OEMproduct>\vslick         Global configuration directory or
                                        single user configuration directory
            <OEMproduct>\vslick\bitmaps  Editor bitmaps
            <OEMproduct>\vslick\macros   Macro pcode and macro source

         Windows,OS/2:
           Single user with one configuration.

               Set this to <OEMproduct>\vslick

           Multiple users where each has their own configurations.


               Set this to <OEMproduct>\vslick\<UserName>

               If your product can not determine a unique user
               name, then require each user to specify a user
               configuration directory. You could have the user
               set an environment variable to a directory.  If
               you do this, make sure your environment variable
               name is unique and not VSLICKCONFIG which is
               used by our stand alone product.


         UNIX:

           Multiple users with multiple configurations.

               Build a directory based on the users HOME directory
               as follows:

                "$HOME/.vslick<OEMProduct>"


    Visual SlickEdit always sets this value to null (only Visual SlickEdit should
    do this) and constructs this directory as follows:

         Windows,OS/2:  The value of the VSLICKCONFIG environment variable
                        is used.  If the VSLICKCONFIG environment
                        variable does not exist, the configuration is
                        stored one directory level up from the editor
                        executable and in the editor executable directory.

         UNIX: If this is 0, the value of the VSLICKCONFIG environment
               variable is used.  If the VSLICKCONFIG environment
               variable does not exist, $HOME/.vslick is used.

   */
   const char *pszConfigDir;
   /*
        Default message box title.
   */
   const char *pszApplicationName;
   /*
       Various API flags indicating additional support you want.
   */

//Indicates that you want us to auto restore MDI Edit windows.
#define VSAPIFLAG_SAVERESTORE_EDIT_WINDOWS  0x1
/*
   Indicates you want to use our toolbars.  OEMs must turn
   this off.
*/
#define VSAPIFLAG_TOOLBAR_DOCKING           0x2
/*
   Indicates you want to use the default Visual SlickEdit
   menu bar.
*/
#define VSAPIFLAG_MDI_MENUS                 0x4
/*
   Indicates that you are using our MDI interface in addition
   to the editor control.
*/
#define VSAPIFLAG_MDI_WINDOW                0x8
/*
   Indicates that the command line color is configurable.

   For now flag is reserved for SlickEdit Inc.
*/
#define VSAPIFLAG_CONFIGURABLE_CMDLINE_COLOR     0x10
/*
   Indicates that the command line font is configurable.

   For now flag is reserved for SlickEdit Inc.
*/
#define VSAPIFLAG_CONFIGURABLE_CMDLINE_FONT      0x20
/*
   Indicates that the status line color is configurable.

   For now flag is reserved for SlickEdit Inc.
*/
#define VSAPIFLAG_CONFIGURABLE_STATUS_COLOR      0x40
/*
   Indicates that the status line font is configurable.

   For now flag is reserved for SlickEdit Inc.
*/
#define VSAPIFLAG_CONFIGURABLE_STATUS_FONT       0x80
/*
   Indicates that the "Alt Menu Hotkeys" menu item
   on the Gerneral Tab should be enabled.

   Don't use this flag unless your menu bar hot keys
   exactly match Visual SlickEdit or you make a custom
   version of "guisetup.e".  Note that
   Visual SlickEdit changes the hot keys when you change
   emulations.

   We do not feel that this option is important enough
   for you to support. A user can manually unbind keys
   for which he or she wants to activate the menu bar.
   This option has NO EFFECT on our default CUA emulation.
*/
#define VSAPIFLAG_CONFIGURABLE_ALT_MENU_HOTKEYS  0x100
/*
   Indicates that the "Alt Menu Hotkeys" menu item
   on the Gerneral Tab should be enabled.

   If your MDI application has not problems support
   next_buffer when our "One File per Window" option
   is off, then you should OR in this flag.
*/
#define VSAPIFLAG_CONFIGURABLE_ONE_FILE_PER_WINDOW  0x200
/*
   Indicates that the "Visual C++ Setup..." menu item
   should be displayed on the configuration menu.

   Also tells VSE to put itself on the msdev toolbar or
   menu bar and perform other tighter integration
   operations.
*/
#define VSAPIFLAG_CONFIGURABLE_VCPP_SETUP           0x400
/*
   When this is on, all open file dialogs show
   extensions.

*/
#define VSAPIFLAG_OVERRIDE_EXPLORER_HIDE_EXTENSIONS 0x800
/*
   When this is on and a VSE dialog box is running, the
   user can edit via keyboard or windows system menu "edit form".

*/
#define VSAPIFLAG_ALLOW_DIALOG_EDITING              0x1000

/*
   Indicates whether access to project commands should
   be allowed.

   Also indicates whether dialog boxes to show VSE projects.
     When off
       * The extension options dialog will disable the
         "Project..." button
       * The Check In and Check Out dialog boxes will disable
         the "Open Project..." and "Edit Project..." buttons.

*/
#define VSAPIFLAG_ALLOW_PROJECT_SUPPORT             0x2000
#define VSAPIFLAG_ALLOW_DIALOG_ACCESS_TO_PROJECTS   VSAPIFLAG_ALLOW_PROJECT_SUPPORT
/*
    Allow working directory to be restored.
*/
#define VSAPIFLAG_SAVERESTORE_CWD                   0x4000

/*
    goto_bookmark is implemented such that it can
    restore bookmarks to deleted editor controls which
    have a non-null VSP_BUFNAME
*/
#define VSAPIFLAG_GOTO_BOOKMARK_RESTORES_BY_FILENAME         0x8000
/*
    goto_bookmark is implemented such that it can
    restore bookmarks to deleted editor controls which
    have a non-null VSP_DOCUMENTNAME.
*/
#define VSAPIFLAG_GOTO_BOOKMARK_RESTORES_BY_DOCUMENTNAME     0x10000
/*
    Indicates whether VSINIT.pszExecutablePath is absolute.
*/
#define VSAPIFLAG_EXECUTABLE_PATH_IS_ABSOLUTE                0x20000
/*
    Indicates whether dialogs should show a system
    menu.  At the moment, this only supports windows.
*/
#define VSAPIFLAG_SHOW_DIALOG_SYSTEM_MENU                    0x40000
#define VSAPIFLAG_DATASET_SUPPORT                            0x80000
#define VSAPIFLAG_UTF8_SUPPORT                              0x100000
#define VSAPIFLAG_UNICODE_MESSAGE_LOOP                      0x200000

/*
    Indicates that we are running in Eclipse/Webphere
*/
#define VSAPIFLAG_ECLIPSE_PLUGIN                             0x400000

/*
   Allow commands related to minimizing, maximizing, restoring,
   and iconizing a window
*/
#define VSAPIFLAG_ALLOW_MINMAXRESTOREICONIZE_WINDOW          0x800000
/*
   Allow commands related to tiled windowing.
*/
#define VSAPIFLAG_ALLOW_TILED_WINDOWING                     0x1000000

/*
   Allow java gui builder commands.
   IMPORTANT:  This flag will be turned off if the
       VSAPIFLAG_UTF8_SUPPORT flag is off because transfering
       data between the gui builder and
*/
#define VSAPIFLAG_ALLOW_JGUI_SUPPORT                        0x2000000

   int APIFlags;
   int APIFlags2;  // Reserved for future use.

   /*
       These fields are reserved for Visual SlickEdit.
   */
   int packFlags1;
   int packFlags2;

   void *Reserved[8];

/*****************Some optional fields********************************/
   /*
        Array of pointers to environment strings where the last pointer
        in the array is null (ppEnv[lastvalid+1]==NULL).

        Windows and OS/2 C++ runtimes.  Set this to _environ variable.

        UNIX C++ runtimes.  Set this to environ variable.
   */

   char **ppEnv;
   /*
        Function to display one line message.  This function must NOT
        create a new window like a message box would.

        PARAMETERS
           wid           This parameter is always 0 which indicates
                         that this function pointer
                         came from vsinit and does not have an
                         associated editor control.  This extra
                         parameter is here so that you can use
                         the same message callback function
                         for specific editor controls.
           pszMsg        Null terminated string to display.
           Immediate     Display message now instead of invalidating
                         the message area so a paint message is
                         received later.
                         UNIX: Be sure to call XFlush to flush display
                         output or a similar function.


   */
   void (VSAPI *pfnMessage)(int wid,const char *pszMsg,int Immediate);
   /*
       Function to retrieve message currently displayed.  During
       auto restore messages get displayed.  However, we restore
       the original message when auto save is done.

       PARAMETERS
          wid            This parameter is always 0 which indicates
                         that this function pointer
                         came from vsinit and does not have an
                         associated editor control.  This extra
                         parameter is here so that you can use
                         the same message callback function
                         for specific editor controls.
          pszMsg         If this is not null this is
                         set to null terminated string
                         containing message.  This can be 0.
          MaxMsgLen      Number of bytes allocated to pszMsg.  No
                         more than this many bytes may be written.
                         pszMsg[MaxStringLen] IS NOT VALID MEMORY.
          pMaxMsgLen     If this not 0, this is set to the number of
                         characters you need to allocate to pszMsg.
   */
   void (VSAPI *pfnGetMessage)(int wid, char *pszMsg,int MaxMsgLen, int *pMaxMsgLen);
   /*
       The pfnExit callback is called to exit the editor.
       Currently only two commands call this function

           safe_exit  -- This is only called for an MDI
                         application which uses our MDI
                         API's.
           fexit      -- This command is NEVER bound to a key
                         or menu.  It is typically only used
                         by the developers of VSE to
                         force an editor exit without
                         saving anything.

       In addition to this call back you may want to
       write a replacement function for the _QueryEndSession
       function using the vsLIBExport or vsDLLExport API.
       The _QueryEndSession function gets called when the
       safe_exit command is executed.  The safe_exit command
       only gets executed for MDI applications which use our
       MDI API's.
   */
   void (VSAPI *pfnExit)(int retcode);
   /*
       This callback is called when you call vsInit.  It occurs
       after all options have been set including after macros
       have been loaded but before any macros have been executed.

       At the time of this API design we were not sure if there
       would be a need for this callback.  None of our sample
       applications use it yet.
   */
   void (VSAPI *pfnAfterOptionsSet)();
   /*
       This field indicates up to what version you will allow your
       customers to get a free upgrade.  Due to the flexability
       of the editor API, a user will likely be able to get
       a new vsapi.dll from our Web site or an OEM web site
       and get free enhancements to the editor control.

       Set this field to a version number without the decimal
       point.  For example, if you don't want your users to
       get anything free after version 3.1, set this version to
       31.  This will allow "3.1a", "3.1b" etc but not "3.2"
       editor DLL.

       UNIX: Since we don't expect to have an DLL version of
       the editor control on UNIX, you can leave this field
       0.

       Clearly this is not a full proof mechanism but it is
       better than nothing.
   */
   int FreeVSEUpgradeUpTo;
   /*
        (Defaults to off) When on, the Visual SlickEdit version
        message is displayed when the editor starts.  In the future,
        this might be changed to display a splash screen but for
        now we like the speed of the current implementation.
   */
   int DisplayVersionMessage;
   /*
       This field is reserved for Visual SlickEdit internal use.
   */
   char *pszSerialNumber;
   /*
       If this is not 0, the editor control will not
       allow files to be saved.
   */
   int Demo;
   /*
        Properly sets focus to an editor control window.

        Visual SlickEdit macros can set focus to any editor
        control window.  This typically occurs after an editor
        command, which requires a command line, is executed.

        If you don't create dialog boxes with an editor
        control, you don't need to implement this function.

        This function is NOT called for MDI children with
        editor controls (see pfnMDIChildEditorCtlSetFocus).



       PARAMETERS
          wid       Editor control window handle returned from
                    vsCreateEditorCtl.
   */
   void (VSAPI *pfnSetFocus)(int wid);
   /*
       This field is reserved for Visual SlickEdit.  OEMs must specify
       0 for now.

       pszServerNamePrefix specifies server name prefix to create
       a unique server name that is used to communicate
       with other instances of Visual SlickEdit and as the DDE
       server name if the  "SupportDDE" field is non-zero.


       Visual SlickEdit reserves "Visual SlickEdit" for this field.
   */
   const char *pszServerNamePrefix;

   /*

       This field is reserved for Visual SlickEdit.  OEMs must specify
       0 for now.

       Windows only, ignored by other platforms.  When true,
       Visual SlickEdit will register itself as a DDE server.
   */
   int SupportDDE;

/*****************MDI fields******************************************/
/*
     OVERVIEW OF MDI INTERFACE
     While our editor control can be used to implement any
     MDI interface, we decided to include callbacks for supporting the
     very popular Windows MDI interface (We're not saying
     you must like it).  In Windows MDI, there is an MDI outerframe
     which contains child windows.


     If you have a Windows style MDI app, this MDI API will save
     you time implementing the following features:

          AutoRestore           Save and restore window/files when
                                application terminates or is invoked.
          Project AutoRestore   Save and restore window/files when
                                a project is closed or opened.
          Listing Buffers       Allows you to choose an editor window
                                or buffer and switch to that window/buffer.
          List modified         Allows you to select buffers to save.

          Multi-file search/replace
          File manager
          Slick-C dialog developement  Opens edit window and
                                       goes to source code for
                                       dialog boxes.
          Tiled windowing       Our tiled windowing works on multiple
                                mdi children.  Splitting a window creates
                                a new mdi child. While this is not
                                common in IDE's, SlickEdit
                                and EMACS users especially like this.

     All the above features require that we know how to switch to another
     window or create another window.  We recommend that you use our MDI
     callbacks if you are implementing an application with multiple
     identical-looking edit windows.

*/


   /*
       PARAMETERS
          mdi_wid           MDI frame window handle returned from
                            vsMDICreate.
          wid               Editor control window handle returned from
                            vsCreateEditorCtl.
          pszCaption        Name for newly created window.
          x,y,width,height  Position and size of new window.  When
                            x==MAXINT then, a default size and
                            position must be used.

         WindowState        Initial window state.
                            One of the following values:

             0             Use your own default for the window state.  VS
                           will maximize a new MDI child if the current
                           mdi child is already maximized.

            'I'           Iconize the window
            'M'           Maximize the window
            'N'           Normalize the window

       REMARKS
            Create a new MDI Child window. Use vsCreateEditorCtl to
            create the editor control within your MDI Child.  You may
            only create one editor control on the mdi child during
            this callback.


       RETURN:
           Return 0 if successful.  If successful, the active window must
           be the editor control.  vsCreateEditorCtl sets the active
           window to the newly created control.  If you change the active
           window during the callback, use
           vsPropSetI(0,VSP_WINDOW_ID,editorctlwid) to set the active
           window.

   */
   int (VSAPI *pfnMDICreateEditWindow)(int mdi_wid,int wid,const char *pszCaption,
                              int x,int y,
                              int width,int height,
                              char WindowState);
   /*
       Destroy the MDI Child window and all controls on it.  You must
       use the vsDestroyEditorCtl function to destroy any editor controls.

       PARAMETERS
          wid               Editor control window handle returned from
                            vsCreateEditorCtl.
   */
   void (VSAPI *pfnMDIDestroyEditWindow)(int wid);
   /*
       (Defaults to off)

       REMARKS
          Sets focus to a editor control window.

       PARAMETERS
          wid               Editor control window handle returned from
                            vsCreateEditorCtl.
   */
   void (VSAPI *pfnMDIChildEditorCtlSetFocus)(int wid);
   /*

       REMARKS:
          This optional callback function is intended for creating
          an MDI frame window at the same location and size it was
          in the last edit session.

          Under UNIX we recommend you return 1 to indicate that
          that the x,y,width, and height were ignored.  It takes
          a lot of code to support all window managers and OS's.
          The same window manager on a different UNIX is NOT
          the same unfortunately.

          You must call the vsMDICreate function to create
          Visual SlickEdit's instance data and set the owner system window
          used when creating some dialog boxes.


       RETURN
          0       If successful
          1       If successful but the mdi width or height was ignored.
          <0      Error

       PARAMETERS:
          x,y,width,height     Windows,OS/2.  Outer window position and
                               size.
                               UNIX:  Depends on OS and Window
                               manager.  These coordinates are retrieved
                               by the pfnMDIGetWindow

         WindowState      one of the following values

             0             Use your own default for the window state.  VS
                           will maximize a new MDI child if the current
                           mdi child is already maximized.

            'I'           Iconize the window
            'M'           Maximize the window
            'N'           Normalize the window


   */
   int (VSAPI *pfnMDICreate)(int x,int y,int width,int height,
                        int icon_x,int icon_y,char WindowState);
   /*
       Set focus to the next MDI window which does not have to
       be an editor window.

       PARAMETERS
          mdi_wid           MDI frame window handle returned from
                            vsMDICreate.
   */
   void (VSAPI *pfnMDINextWindow)(int mdi_wid);
   /*
       Set focus to the previous MDI window which does not have to
       be an editor window.

       PARAMETERS
          mdi_wid           MDI frame window handle returned from
                            vsMDICreate.
   */
   void (VSAPI *pfnMDIPrevWindow)(int mdi_wid);
   /*
      PARAMETERS
          wid               Editor control window handle returned from
                            vsCreateEditorCtl.

      RETURN
         Returns next editor control.  This function must not
         change focus.

   */
   int (VSAPI *pfnMDIQNextEditWindow)(int wid);
   /*
      PARAMETERS
          wid               Editor control window handle returned from
                            vsCreateEditorCtl.

      RETURN
         Returns previous editor control.  This function must not
         change focus.

   */
   int (VSAPI *pfnMDIQPrevEditWindow)(int wid);
   /*
        PARAMETERS
          wid            Editor control window handle returned from
                         vsCreateEditorCtl.  This is set to
                         0 if there are no MDI children with
                         editor controls. You must check for this.
          RefreshFlags   Flags indicating what has changed.
          linenum        Line number. Update only if (RefreshFlags & VSREFRESH_LINE).
                         Not valid if ~(RefreshFlags & VSREFRESH_LINE).
                         If linenum is less than 0, this means VSE
                         does not know the current line
                         number.  This happens (by default) when
                         you load a file larger than 500k than
                         has no color coding defined.
          col            Column. Update only if (RefreshFlags & VSREFRESH_COL).
          pModeName      Mode name. Update only if (RefreshFlags & VSREFRESH_OTHER).
          ModeNameLen    Number of bytes in pModeName.
          StatusFlags    See VSSTATUSFLAG_???? defines.  Update only
                         if (RefreshFlags & CorrespondingRefreshFlag)

        REMARKS
           This callback is useful for an MDI frame window which contains
           clipped MDI children.  This allows you to update the status
           information displayed in the MDI frame window.  Although
           the buffer name is not passed to this function as an
           argument, this callback should check the VSREFRESH_BUFNAME
           flag and get the buffer name via the vsBufName2Caption function.

           If you do not have clipped MDI children, use the
           vsSetCallback function to define a callback for an editor
           control window.
   */
   void (VSAPI *pfnMDIUpdateEditorStatus)(int wid,int RefreshFlags,int linenum,
                                          int col,const char *pModeName,int ModeNameLen,
                                          int StatusFlags,
                                          int reserved1);
   /*
       PARAMETERS
         mdi_wid     MDI frame window handle returned from
                     vsMDICreate.
         bbside      One of the VSBBSIDE_??? constants indicate what side
                     a toolbar is/was docked.
         change      one of the following
                     'A'   Toolbar docked
                     'D'   Docked toolbar deleted
                     'S'   Docked toolbar size changed
       Remarks
         This function should adjust the size of the client area.  This
         callback is only designed for MDI where the children are clipped
         inside.

         Currently this callback may only be used by Visual SlickEdit.

   */
   void (VSAPI *pfnMDIToolBarChange)(int mdi_wid,int bbside,char change);
   /*
       PARAMETERS
         mdi_wid     MDI frame window handle returned from
                     vsMDICreate.
         bbside      One of the VSBBSIDE_??? constants indicate what side
                     a toolbar is/was docked.
         px,py,pwidth,pheight
                     Pointers to window position and size as if the
                     toolbar was not docked.

       Remarks
         Set *px and *py to a position relative to the mdi client area
         for creating a toolbar on this side.  These values may depend
         on whether toolbars are docked on other sides.

         Adjust *pwidth or *pheight for docking on this side. These values
         may depend on whether toolbars are docked on other sides.

         This callback is only designed for MDI where the children are clipped
         inside.

         Currently this callback may only be used by Visual SlickEdit.

         Example pseudo code
             switch (bbside) {
             case VSBBSIDE_TOP:
                // Easy docking side.
                *px=0;*py=0;*pwidth=WidthOfClientArea;
                break;
             case VSBBSIDE_BOTTOM:
                width=*pwidth;
                height=*pheight;
                RECT mdirect;
                GetClientRect(hwndmdiframe,&mdirect);
                int x,y;

                x=WidthOfToolbarOnLeft;
                y=mdirect.bottom-BottomControlsHeight()-height;

                width=mdirect.right-x;
                if (width<0) width=0;

                *px=x;*py=y;
                *pwidth=width;*pheight=height;
                break;
             }



   */
   void (VSAPI *pfnMDIAdjustToolbarWindow)(int mdi_wid,int bbside,int *px,int *py,int *pwidth,int *pheight);
   /*
       REMARKS
          Tiles all mdi children.

       PARAMETERS
          mdi_wid           MDI frame window handle returned from
                            vsMDICreate.
   */
#define VSMDITILE_VERTICAL   0x1
#define VSMDITILE_HORIZONTAL 0x2
   void (VSAPI *pfnMDITileWindows)(int mdi_wid,int TileFlags);
   /*
       REMARKS
          Cascades all mdi children.

      PARAMETERS
         mdi_wid           MDI frame window handle returned from
                           vsMDICreate.
   */
   void (VSAPI *pfnMDICascadeWindows)(int mdi_wid);
   /*
       REMARKS
          Arranges iconized mdi children.

      PARAMETERS
         mdi_wid           MDI frame window handle returned from
                           vsMDICreate.
   */
   void (VSAPI *pfnMDIArrangeIcons)(int mdi_wid);

   /*
        PARAMETERS
          mdi_wid      MDI frame window handle returned from
                       vsMDICreate.
          sc           One of VSSC_??? constants which specify system
                       menu items.  For convenience these exactly match
                       the windows SC_??? constants.

        REMARKS
          Executes a system menu command which operates on the MDI frame
          window.

          This callback is required by the following commands:

             size_mdi
             move_mdi

   */
   void (VSAPI *pfnMDISysMenuCommand)(int mdi_wid,int sc);
   /*
        PARAMETERS
          wid   Editor control window handle returned from
                vsCreateEditorCtl.
          sc    One of VSSC_??? constants which specify system menu items.  For
                convenience these exactly match the windows SC_??? constants.

        REMARKS
          Executes a system menu command which operates on the MDI Child window
          corresponding to this editor control window handle.

          This callback is required by the following commands:

             size_window
             move_window

   */
   void (VSAPI *pfnMDIChildSysMenuCommand)(int wid,int sc);


   /*
        PARAMETERS
          mdi_wid      MDI frame window handle returned from
                       vsMDICreate.
          sc           One of VSSC_??? constants which specify system menu items.  For
                       convenience these exactly match the windows SC_??? constants.
          pszCaption   New menu item caption.

        REMARKS
          Changes the specified menu item in the MDI system menu to the
          caption given.

          This callback is here so that key binding changes in the editor
          match those displayed by the Operating System in the default
          system menu captions.

          UNIX: This callback is probably too difficult to implement for shell
          windows.
   */
   void (VSAPI *pfnMDISysMenuSetCaption)(int mdi_wid,int sc,const char *pszCaption);
   /*
        PARAMETERS
          wid          Editor control window handle returned from
                       vsCreateEditorCtl.
          sc           One of VSSC_??? constants which specify system menu items.  For
                       convenience these exactly match the windows SC_??? constants.
          pszCaption   New menu item caption.

        REMARKS
          Changes the specified menu item in the MDI Child system menu
          to the caption given.

          This callback is here so that key binding changes in the editor
          match those displayed by the Operating System in the default
          system menu captions.
   */
   void (VSAPI *pfnMDIChildSysMenuSetCaption)(int wid,int sc,const char *pszCaption);

   /*
       PARAMETERS
          wid       Editor control window handle returned from
                    vsCreateEditorCtl.

       Return
          'I'   MDI Child frame which belongs to this editor control is iconized.
          'M'   MDI Child frame which belongs to this editor control is maximized.
          'N'   MDI Child frame which belongs to this editor control is normal.

       Remarks
         The following editor commands require this callback

           zoom_window     -  Toggles the state of mdi child

   */
   char (VSAPI *pfnMDIChildQWindowState)(int wid);
   /*
       PARAMETERS
          wid      Editor control window handle returned from
                   vsCreateEditorCtl.
          state    One of the following character constants

             'I'   MDI Child frame which belongs to this editor control is iconized.
             'M'   MDI Child frame which belongs to this editor control is maximized.
             'N'   MDI Child frame which belongs to this editor control is normal.

       Remarks
         The following editor commands require this callback

           zoom_window     -  Toggles the state of mdi child

   */
   void (VSAPI *pfnMDIChildSetWindowState)(int wid,char state);

   /*
       PARAMETERS
          wid     Editor control window handle returned from
                  vsCreateEditorCtl.
          px,py,pwidth,pheight   (Ouput) Pixel coordinates of MDI child frame.

       Remarks
         The following editor commands require this callback

           vsplit_window   -  Reduces the size of the current MDI child
                              to half its horizontal size and creates a new MDI child
                              to the right to fill in the other half.
           hsplit_window   -  Reduces the size of the current MDI child
                              to half its vertical size and creates a new MDI child
                              below to fill in the other half.

   */
   void (VSAPI *pfnMDIChildGetWindow)(int wid,int *px,int *py,int *pwidth,int *pheight,char state);
   /*
       PARAMETERS
          wid      Editor control window handle returned from
                   vsCreateEditorCtl.
          x,y,width,height   Pixel coordinates to place the MDI child frame.

       Remarks
         The following editor commands require this callback

           vsplit_window   -  Reduces the size of the current MDI child
                              to half its horizontal size and creates a new MDI child
                              to the right to fill in the other half.
           hsplit_window   -  Reduces the size of the current MDI child
                              to half its vertical size and creates a new MDI child
                              below to fill in the other half.

   */
   void (VSAPI *pfnMDIChildSetWindow)(int wid,int x,int y,int width,int height,char state);

   /*
       PARAMETERS
          wid          Editor control window handle returned from
                       vsCreateEditorCtl.
          px,py       (Ouput) Pixel coordinates of iconized MDI child.

       REMARKS
         The following editor commands use this callback:

           save_window_config  - Saves MDI frame coordinates in auto-restore file.
           restore             - Attempts to restore MDI frame to original
                              size and position.
           project_close   -  Saves MDI frame coordinates in project file.
           project_open    -  Attempts to restore MDI frame to original
                              size and position.

   */
   void (VSAPI *pfnMDIChildGetIconXY)(int wid,int *px,int *py);
   /*
       PARAMETERS
          wid          Editor control window handle returned from
                       vsCreateEditorCtl.
          x,y          New pixel coordinates of iconized
                       MDI child

       REMARKS
         The following editor commands use this callback:

           save_window_config  - Saves MDI frame coordinates in auto-restore file.
           restore             - Attempts to restore MDI frame to original
                                 size and position.
           project_close   -  Saves MDI frame coordinates in project file.
           project_open    -  Attempts to restore MDI frame to original
                              size and position.

   */
   void (VSAPI *pfnMDIChildSetIconXY)(int wid,int x,int y);
   /*

       PARAMETERS
          mdi_wid           MDI frame window handle returned from
                            vsMDICreate.
       REMARKS
          Places MDI children with same tile id on top of the
          Z order
   */
   void (VSAPI *pfnMDIBringTilesToFront)(int mdi_wid,int TileID);
   /*
       PARAMETERS
          wid               Editor control window handle returned from
                            vsCreateEditorCtl.
       RETURN
          Returns tile id of MDI child containing the editor control
          given.
   */
   int (VSAPI *pfnMDIChildQTileID)(int wid);
   /*
       PARAMETERS
          wid               Editor control window handle returned from
                            vsCreateEditorCtl.
       REMARSK
          Sets tile id of MDI child containing the editor control
          given.
   */
   void (VSAPI *pfnMDIChildSetTileID)(int wid,int TileID);
   /*
       PARAMETERS
          wid               Editor control window handle returned from
                            vsCreateEditorCtl.
          vsp_old           One of the constants VSP_X,VSP_Y, VSP_WIDTH,
                            VSP_HEIGHT
       RETURN
          Returns the corresponding MDI child window attribute
          specified by vsp_old in pixels.

   */
   int (VSAPI *pfnMDIChildQOldWindow)(int wid,int vsp_old);
   /*
       PARAMETERS
          wid               Editor control window handle returned from
                            vsCreateEditorCtl.
       REMARKS
          Sets the corresponding MDI child window attribute specified by
          vsp_old in pixels.
   */
   void (VSAPI *pfnMDIChildSetOldWindow)(int wid,int vsp_old,int value);

   /*
       PARAMETERS
          mdi_wid           MDI frame window handle returned from
                            vsMDICreate.
          px,py,pwidth,pheight   (Ouput) Pixel coordinates of MDI frame.
         state       Reserved for later use.


       UNIX: Under UNIX it is very difficult to implement this function
       for shell windows (non-clipped windows) because Window managers
       handle decorations differently.  The same Window manager on a
       different OS can be different.
   */
   void (VSAPI *pfnMDIGetWindow)(int mdi_wid,int *px,int *py,int *pwidth,int *pheight,char state);
   /*
       PARAMETERS
         mdi_wid     MDI frame window handle
         x,y,width,height   Pixel coordinates to place the MDI frame.
         state       Reserved for later use.

       Remarks
         The following editor commands use this callback:

           save_window_config  - Saves MDI frame coordinates in auto-restore file.
           restore             - Attempts to restore MDI frame to original
                                 size and position.
           project_close   -  Saves MDI frame coordinates in project file.
           project_open    -  Attempts to restore MDI frame to original
                              size and position.

       UNIX: Under UNIX it is very difficult to implement this function
       for shell windows (non-clipped windows) because Window managers
       handle decorations differently.  The same Window manager on a
       different OS can be different.
   */
   void (VSAPI *pfnMDISetWindow)(int mdi_wid,int x,int y,int width,int height,char state);

   /*
       PARAMETERS
         mdi_wid     MDI frame window handle returned from
                     vsMDICreate.
         px,py       On input, x and y coordinates returned from last pfnMDIGetWindow call.
                     On return, adjusted x and y coordinates to be used by
                     auto-restore.

       Remarks
         This callback is only called under UNIX.

         This callback is a work-around we had to use for getting
         our MDI frame auto-restore to work under Silicon Graphics.
         If you were able to get pfnMDISetWindow and pfnMDIGetWindow
         to work perfectly, you don't need to implement this callback.
   */
   void (VSAPI *pfnMDIGetRestoreXY)(int mdi_wid,int *px,int *py);
   /*
       PARAMETERS
         mdi_wid        MDI frame window handle returned from
                        vsMDICreate.
         px,py,pwidth,pheight   (Ouput) For clipped MDI Children, pixel
                                coordinates of MDI client area which
                                should be the largest non-maxmized MDI
                                Child Frame.
                                If you implemented non-clipped MDI Children,
                                this callback must be NULL.

       REMARKS
         Called when splitting a maximized MDI Child by the following
         commands:

           vsplit_window   -  Reduces the size of the current MDI child
                              to half its horizontal size and creates a new MDI child
                              to the right to fill in the other half.
           hsplit_window   -  Reduces the size of the current MDI child
                              to half its vertical size and creates a new MDI child
                              below to fill in the other half.

         Dockable toolbars require this callback to dock and undock.

   */
   void (VSAPI *pfnMDIClientGetWindow)(int mdi_wid,int *px,int *py,int *pwidth,int *pheight);

   /*
       PARAMETERS
          wid               Editor control window handle returned from
                            vsCreateEditorCtl.

       RETURN
          Returns true if this editor control is on the
          active mdi child.  In WIN32 terms this means
          the WM_MDIGETACTIVE returns a child window
          handle which contains this editor control.

   */
   int (VSAPI *pfnMDIEditorCtlIsOnActiveChild)(int wid);

   void *Reserved2[9];

/**********************Command Line callbacks **********************/
   /*
       IMPORTANT: This pointer must point to data that will not disappear.
       Define your command line functions in the global scope.
   */
   VSCMDLINE_FUNCTIONS *pcmdlinefuns;
   /*
       Because the command line is not part of the editor, you will
       need to have your own configuration for command line font.
       We don't think its worth it for you to support changing
       the command line font because very few users use this feature.

       This callback is reserved for Visual SlickEdit.
   */
   void (VSAPI *pfnCmdLineSetFont)(void);

   void *Reserved3[5];
/************************Miscellaneous option callbacks*******************************************/
   /*
       The vs executable has a +/-new option which determines what
       happens when a user invokes another copy of the editor.

       This callback is currenly reserved for Visual SlickEdit's use only.

       Returns non-zero value if command line was passed to existing
       editor instance.
   */
   int (VSAPI *pfnUseCurrentInstance)(const char *pszCmdline);

   /*
       This function is specific to Visual SlickEdit's gui.  We need it because
       the MDI child window procedure is in the DLL.
   */
   void (VSAPI *pfnSetWasOnCmdline)(int WasOnCmdline);
   /*
       Called when vsRefresh is explicitly called to refresh all edit
       windows or when a Visual SlickEdit command terminates.

       Since this function gets called on every keypress, make sure
       your code is fast.

       Visual SlickEdit uses this callback to make sure that the focus
       is on the command line when there are no MDI children left.
   */
   void (VSAPI *pfnRefresh)(void);
   /*
       Because font selection is not portable, this function is reserved
       for Visual SlickEdit.
   */
   void (VSAPI *pfnSetStatusFont)(void *pfont);
   /*
       Because color selection is not portable, this function is reserved
       for Visual SlickEdit.
   */
   void (VSAPI *pfnSetStatusColor)(int fg,int bg);
   /*
       Because color selection is not portable, this function is reserved
       for Visual SlickEdit.
   */
   void (VSAPI *pfnSetMessageColor)(int fg,int bg);
   /*
       Comma delimited list of supported toolbars.  Ex  "Project,Slick-C Stack"
       Specify NULL to support all toolbars.
       Specify "" to support no toolbars
   */
   const char *pszSupportedToolbarsList;
   void *Reserved4[9];
} VSINIT;

EXTERN_C_BEGIN
int VSAPI vsInit(VSINIT *pvsinit);
void VSAPI vsPrepareForTerminate();
void VSAPI vsTerminate();

long VSAPI vsMatchStart(int TaggedExpression VSDEFAULT(-1));
int VSAPI vsMatchCursorLength();
int VSAPI vsMatchLength(int TaggedExpression VSDEFAULT(-1));
void VSAPI vsFillSelection(int wid,int markid VSDEFAULT(-1),unsigned ch VSDEFAULT(' '));
void VSAPI vsShiftSelectionRight(int wid,int markid VSDEFAULT(-1),int Reserved VSDEFAULT(1),unsigned char Reserved2 VSDEFAULT(' '));
void VSAPI vsShiftSelectionLeft(int wid,int markid VSDEFAULT(-1),int Reserved VSDEFAULT(1));
int VSAPI vsSplitLine(int wid,int col VSDEFAULT(0));
int VSAPI vsJoinLine(int wid);
int VSAPI vsJoinLineToCursor(int wid,int reserved VSDEFAULT(0));
void VSAPI vsKeyin(int wid,const char *pBuf,int BufLen);
void VSAPI vsDeleteChar(int wid, int Reserved VSDEFAULT(0));
void VSAPI vsRubout(int wid, int Reserved VSDEFAULT(0));
int VSAPI vsSelectMatch(int wid,int markid VSDEFAULT(-1));
int VSAPI vsSearchReplace(int wid,const char *pReplaceString,int ReplaceStringLen VSDEFAULT(-1),int RepeatSearch VSDEFAULT(0));
int VSAPI vsSearchReplaceRaw(int wid,const char *pReplaceString,int ReplaceStringLen VSDEFAULT(-1),int RepeatSearch VSDEFAULT(0));
int VSAPI vsSaveSearch(void *pvoid VSDEFAULT(0));
void VSAPI vsRestoreSearch(void *pvoid);
void VSAPI vsSetInsertState(int wid,int state,int Reserved VSDEFAULT(0));
int VSAPI vsQInsertState(int wid,int Reserved VSDEFAULT(0));
void VSAPI vsBeginLine(int wid);
void VSAPI vsEndLine(int wid);

#define VSSORT_DESCENDING   0x1
#define VSSORT_IGNORECASE   0x2
#define VSSORT_IGNORECASE_NONLOCALE  0x8
#define VSSORT_NUMBER       0x10
#define VSSORT_FILENAME     0x20
#define VSSORT_FILENAME_NAME_PART   0x40

int VSAPI vsSortSelection(int wid,int markid VSDEFAULT(-1),int SortFlags VSDEFAULT(0));
void VSAPI vsDeleteSelection(int wid,int markid VSDEFAULT(-1),int Reserved VSDEFAULT(-1));
int VSAPI vsDuplicateSelection(int wid,int markid);
void VSAPI vsShowSelection(int wid,int markid);
void VSAPI vsExpandTabsC(int wid,
                   char *pszDest,
                   int *pDestLen,
                   int StartCol,
                   int ColWidth,
                   char Option);
int VSAPI vsTextColC(int wid,int col,char option VSDEFAULT('L'));
int VSAPI vsSetSelectType(int wid,int markid,int type,char option VSDEFAULT('L' /* T L U S*/));
int VSAPI vsQSelectType(int wid,int markid VSDEFAULT( -1),char option VSDEFAULT('T' /* T S P I U W*/));
long VSAPI vsQROffset(int wid);
int VSAPI vsGoToROffset(int wid,long offset);
int VSAPI vsGetRText(int wid,int Nofbytes,long point,char *pszBuf,int *pNofbytesRead VSDEFAULT(0));
void VSAPI vsGoToOldLineNumber(int wid,int OldLineNum,int Reserved VSDEFAULT(1));
void VSAPI vsSetAllOldLineNumbers(int wid,int Reserved VSDEFAULT(1));
int VSAPI vsDeleteText(int wid,int DelLen,char option VSDEFAULT(0));
int VSAPI vsInsertText(int wid,const char *pBuf,int BufLen VSDEFAULT(-1),int Binary VSDEFAULT(0),unsigned char NLCh1 VSDEFAULT('\r'),unsigned char NLCh2 VSDEFAULT('\n'));
int VSAPI vsInsertTextRaw(int wid,const char *pBuf,int BufLen VSDEFAULT(-1),int Binary VSDEFAULT(0),unsigned char NLCh1 VSDEFAULT('\r'),unsigned char NLCh2 VSDEFAULT('\n'));
int VSAPI vsGoToLine(int wid,int LineNumber,int OnlyCountRealLines VSDEFAULT(1),int doCenterScroll VSDEFAULT(1));
int VSAPI vsGoToPoint(int wid,long Point,long DownCount VSDEFAULT(0),int LineNum VSDEFAULT((-1)));
void VSAPI vsQPoint(int wid,long *pPoint,long *pDownCount,char Option VSDEFAULT('P'));
long VSAPI vsQOffset(int wid);

int VSAPI vsSearch(int wid,const char *pSearchString,int SearchStringLen, const char *pszOptions VSDEFAULT(0),const char *pReplaceString VSDEFAULT(0),int ReplaceStringLen VSDEFAULT(0),int *pNofchanges VSDEFAULT(0));
int VSAPI vsSearchRaw(int wid,const char *pSearchString,int SearchStringLen, const char *pszOptions VSDEFAULT(0),const char *pReplaceString VSDEFAULT(0),int ReplaceStringLen VSDEFAULT(0),int *pNofchanges VSDEFAULT(0));
int VSAPI vsRepeatSearch(int wid,const char *pszOptions VSDEFAULT(0),int StartCol VSDEFAULT(0));

#ifndef VSLF_COMMENT_INFO_MASK
   #define VSLFC_VSSELDISPSHIFT      5

   #define VSLF_CURLINEBITMAP  0x00000200
   #define VSLF_MODIFY         0x00000400
   #define VSLF_INSERTED_LINE  0x00000800
   #define VSLF_HIDDEN         0x00001000
   #define VSLF_MINUSBITMAP    0x00002000
   #define VSLF_PLUSBITMAP     0x00004000
   #define VSLF_NEXTLEVEL      0x00008000
   #define VSLF_LEVEL          0x001F8000
   #define VSLF_NOSAVE         0x00200000
   #define VSLF_VIMARK         0x00400000
   #define VSLF_READONLY       0x00800000

   #define vsLevelIndex(bl_flags)  (((bl_flags) & VSLF_LEVEL)>>15)
   #define vsIndex2Level(level)   ((level)<<15)


   /*
       Syntax Color Coding encoding

       The syntax color coding is encoded in the low 8 bits of the 32
       bits of line flags.

          First mlcomment can be nested between 0x1 and 0x7.  7 levels
          Second mlcomment can be nested between 0x9 and 0xF.  7 levels
          Third mlcomment can be nested between 0x11 and 0x17.  7 levels
          fourth mlcomment can not be nested 0x19 and 0x1c.  4 levels
          0x8==VSLF_IN_LINE_COMMENT is a special return value from
            SETLINECOLOR callback which indicates that the last character
            of the line is in a line comment.
          0x1d is multi-line state 0
          0x1e,0x1f   is used for multiline squotes and dquotes
          0xE0  Bits of LexerStateInfo are for the embedded language index.
                This allows up to 7 different embedded languages per
                language.

       Bits for OS/390 Assembler
          Parenthesis nesting between 0x1 and 0x3.  3 levels
          0x8==VSLF_IN_LINE_COMMENT is a special return value from
            SETLINECOLOR callback which indicates that the last character
            of the line is in a line comment.
          bits 100xx In squote
          bits 110xx In line continuation of parameters
          bits 111xx In line continuation of comment


   */
   // Note that LF stands for Line flag.  The H is just to assist with
   // completion purposes.

   // Mask multi-line comments, strings, and embedded languages
   #define VSLF_LEXER_STATE_INFO 0xff

   // Encode embedded language lexer state
   #define vsLFHEmbeddedLanguageInfo(EmbeddedLanguageIndex)  (((EmbeddedLanguageIndex)+1)<<5)
   // Returns index of embedded language.  -1 indicates no embedded language.
   #define vsLFHEmbeddedLangaugeIndex(comment_info)  ((((int)(comment_info) &VSLF_EMBEDDED_LANGUAGE_MASK)>>5)-1)

   // Mask multi-line comments, strings
   #define VSLF_COMMENT_INFO_MASK 0x1f

   #define VSLF_EMBEDDED_LANGUAGE_MASK 0xE0
   #define VSLF_IN_LINE_COMMENT  0x8
   #define VSLF_IN_STATE0       0x1D
   #define VSLF_IN_DQUOTE       0x1E
   #define VSLF_IN_SQUOTE       0x1F

   // only intended for Perl, Bourne Shell, and csh
   #define VSLF_IN_BQUOTE       0x1C

   // Only valid when python style flag is on
   #define VSLF_PYTHON_QUOTE_MASK   0x1F
   #define VSLF_PYTHON_IN_DQTRIPLE  0x18
   #define VSLF_PYTHON_IN_SQTRIPLE  0x1C

   #define VSLF_ASM390_PAREN_NESTING_MASK   0x3
   #define VSLF_ASM390_SQUOTECONT_MASK      0x1C
   #define VSLF_ASM390_IS_SQUOTE            0x10
   #define VSLF_ASM390_IS_LINECONT_PARAM    0x18
   #define VSLF_ASM390_IS_LINECONT_COMMENT  0x1C

   // This can only occur when CICS is embedded in OS/390 assembler
   //#define VSLF_CICS_IS_LINECONT_PARAM      0x18

   // Encode multi-line comment.
   #define vsLFHCommentInfo(nest_level,comment_index) (nest_level|(comment_index<<3))
   // Returns index of multi-line comment we are currently in.  Don't
   // use this macro unless vsLFHInComment returns non-zero value.
   #define vsLFHCommentIndex(LexerStateInfo) (((LexerStateInfo) &0x018)>>3)
   // Returns nesting level of multi-line comment we are currently in.
   // Don't use this macro unless vsLFHInComment returns non-zero value.
   #define vsLFHNestLevel(LexerStateInfo) ((LexerStateInfo) &0x7)
#endif
int VSAPI vsQLineFlags(int wid);
void VSAPI vsSetLineFlags(int wid,int Flags,int Mask VSDEFAULT(0));
void VSAPI vsRefresh(int wid VSDEFAULT(0),char Option VSDEFAULT('A'));
void VSAPI vsQuitView(int wid);
void VSAPI vsDeleteBuffer(int wid);
int VSAPI vsQMaxTabCol();
void VSAPI vsExpandTabs(int wid,
                   char *pszDest,
                   int *pDestLen,
                   const char *pSource,
                   int SrcLen,
                   int StartCol,
                   int ColWidth,
                   char Option);
int VSAPI vsSaveFile(int wid,const char *pszCmdLine);


typedef int (* DiffMFCallback) (const char *pszFilename1, const char *pszFilename2,
                                int iFileStatus);

#define VSDIFF_FILE_STATUS_MATCH     0
#define VSDIFF_FILE_STATUS_PATH1     1
#define VSDIFF_FILE_STATUS_PATH2     2
#define VSDIFF_FILE_STATUS_DIFFERENT 3

#define VSDIFF_TAG_STATUS_MATCH     0
#define VSDIFF_TAG_STATUS_PATH1     1
#define VSDIFF_TAG_STATUS_PATH2     2
#define VSDIFF_TAG_STATUS_DIFFERENT 3
#define VSDIFF_TAG_STATUS_MOVED     4

#define VSDIFF_OPT_BUF1          0x1
#define VSDIFF_OPT_BUF2          0x2
#define VSDIFF_OPT_PRESERVE_BUF1 0x4
#define VSDIFF_OPT_PRESERVE_BUF2 0x8
#define VSDIFF_OPT_QUIET         0x10
#define VSDIFF_OPT_READ_ONLY_1   0x20
#define VSDIFF_OPT_READ_ONLY_2   0x40
#define VSDIFF_OPT_INTERLEAVED   0x80
#define VSDIFF_OPT_MODAL         0x100
#define VSDIFF_OPT_VIEW_ONLY     0x200
#define VSDIFF_OPT_RECURSIVE     0x400
#define VSDIFF_OPT_NOMAP         0x800
#define VSDIFF_OPT_AUTOCLOSE     0x1000
#define VSDIFF_OPT_SHOWALWAYS    0x2000
#define VSDIFF_OPT_DIFFTAGS      0x4000
#define VSDIFF_OPT_COMPARE_ONLY  0x8000

/**
 * Compares two files or two directories.
 * 
 * If comparing two files the names specified by name,
 * buffer id, or view id.
 * 
 * Specify <B>only one of <I>pszFilename1, iBuf1Index, and iView1Index</I></B>.
 * use the defaults for the other two.
 * 
 * Specify <B>only one of <I>pszFilename2, iBuf2Index, and iView2Index</I></B>.
 * use the defaults for the other two.
 * 
 * If comparing two directories, the pszFileName1 and pszFilename2
 * paramaters should be paths, and pszFileSpec should be a space
 * delimited list of filespecs to compare.
 * 
 * pszExcludeFilespecs may be set to a space delimited list of filespecs
 * to avoid.
 * 
 * @param pszFileName1
 *                   Name of a file on disk to compare.  If the file is open,
 *                   this will get the buffer by default
 * @param iBuf1Index Index of buffer to compare, -1 if not using a buffer index
 * @param iView1Index
 *                   View index of file to compare, 0 if not specifying by view
 * @param pszFileName2
 *                   Name of a file on disk to compare.  If the file is open,
 *                   this will get the buffer by default
 * @param iBuf2Index Index of buffer to compare, -1 if not using a buffer index
 * @param iView2Index
 *                   View index of file to compare, 0 if not specifying by view
 * @param iFlags     Diff flags:
 *                   
 *                   Combination of the follwing:
 *                   
 *                   <LI><B>VSDIFF_OPT_BUF1</B>- Specify use the buffer not the file on disk for file 1<BR>
 *                   <LI><B>VSDIFF_OPT_BUF2</B>- Specify use the buffer not the file on disk for file 2<BR>
 *                   <LI><B>VSDIFF_OPT_PRESERVE_BUF1</B>-After diff dialog closes, save buffer 1<BR>
 *                   <LI><B>VSDIFF_OPT_PRESERVE_BUF2</B>-After diff dialog closes, save buffer 2<BR>
 *                   <LI><B>VSDIFF_OPT_QUIET</B>-Do not show message if files match<BR>
 *                   <LI><B>VSDIFF_OPT_READ_ONLY_1</B>-Set file 1 read only in the diff dialog<BR>
 *                   <LI><B>VSDIFF_OPT_READ_ONLY_2</B>-Set file 2 read only in the diff dialog<BR>
 *                   <LI><B>VSDIFF_OPT_INTERLEAVED</B>-Create a buffer with interleaved output<BR>
 *                   <LI><B>VSDIFF_OPT_MODAL</B>-Make diff dialog modal<BR>
 *                   <LI><B>VSDIFF_OPT_VIEW_ONLY</B>-Do not show buttons to copy changes or allow user to type.  Show differences only<BR>
 *                   <LI><B>VSDIFF_OPT_RECURSIVE</B>-Recurse subdirectories.  Use this option when comparing directoreis<BR>
 *                   <LI><B>VSDIFF_OPT_NOMAP</B>-Do not map these paths together in the diff dialog<BR>
 *                   <LI><B>VSDIFF_OPT_AUTOCLOSE</B>-Automatically close diff dialog if "Next" is clicked when there are no more differences<BR>
 *                   <LI><B>VSDIFF_OPT_SHOWALWAYS</B>-Show dialog even if there are no differences<BR>
 *                   <LI><B>VSDIFF_OPT_DIFFTAGS</B>-Diff tags in the files specified<BR>
 * @param pszFileSpec
 *                   Filespec for mutlifile diff.  If you use this, specify paths for pszFileName1 and pszFileName2
 * @param pszExcludeFileSpec
 *                   Filespec for files to exclude from mutlifile diff.
 * @param pszDialogTitle
 *                   Title of diff dialog
 * @param pszFile1Title
 *                   Title of file 1.  Overrides p_buf_name and p_DocumentName for the buffers.
 * @param pszFile2Title
 *                   Title of file 2.  Overrides p_buf_name and p_DocumentName for the buffers.
 * @param pszComment Comment to specify that can be viewed by clicking a button on the diff dialog
 * @param pszCommentButtonCaption
 *                   Caption for button to click to view pszComment
 * @param pszImaginaryLine
 *                   Use this to override "Imaginary Buffer Line"
 * @param pszSaveButton1Caption
 *                   Caption for the "Save File 1" button
 * @param pszSaveButton2Caption
 *                   Caption for the "Save File 2" button
 * @param pszDiffStateFile
 *                   Specify a diff state file to load.
 * 
 * @return 0 if successful
 */
int VSAPI vsDiffFiles(const char *pszFileName1 VSDEFAULT(""),
                      int iBuf1Index VSDEFAULT(-1),
                      int iView1Index VSDEFAULT(0),
                      const char *pszFileName2 VSDEFAULT(""),
                      int iBuf2Index VSDEFAULT(-1),
                      int iView2Index VSDEFAULT(0),
                      int iFlags VSDEFAULT(0),
                      const char *pszFileSpec VSDEFAULT(""),
                      const char *pszExcludeFileSpec VSDEFAULT(""),
                      const char *pszDialogTitle VSDEFAULT(""),
                      const char *pszFile1Title VSDEFAULT(""),
                      const char *pszFile2Title VSDEFAULT(""),
                      const char *pszComment VSDEFAULT(""),
                      const char *pszCommentButtonCaption VSDEFAULT(""),
                      const char *pszImaginaryLine VSDEFAULT(0),
                      const char *pszSaveButton1Caption VSDEFAULT(0),
                      const char *pszSaveButton2Caption VSDEFAULT(0),
                      const char *pszDiffStateFile VSDEFAULT(0));

/**
 * 
 * @return 
 *         Returns true if the last set of files compared with vsDiffFiles
 *         matched
 */
int VSAPI vsDiffLastFilesMatched();


#define VSDIFF_COMP_OPT_EXPAND_TABS            0x01
#define VSDIFF_COMP_OPT_IGNORE_LSPACES         0x02
#define VSDIFF_COMP_OPT_IGNORE_TSPACES         0x04
#define VSDIFF_COMP_OPT_IGNORE_SPACES          0x08
#define VSDIFF_COMP_OPT_IGNORE_CASE            0x10
#define VSDIFF_COMP_OPT_OUTPUT_INTERLEAVED     0x20
#define VSDIFF_COMP_OPT_DONT_COMPARE_EOL_CHARS 0x40

/**
 * Use this function to set the compare options for DIFFzilla.
 * Most options apply to the interface itself, and can be
 * passed in at the time you are comparing the files.  This
 * function is used with the VSDIFF_COMP_OPT_* flags to actually
 * control things like wheter or not to compare spaces in when
 * comparing files.
 * 
 * @param iFlags A combination of VSDIFF_COMP_OPT_* flags
 * 
 * @return 0 if successful
 */
int VSAPI vsDiffSetCompareOptions(int iFlags);

/**
 * Create an editor buffer in a new view view with the data specified in pBuffer
 * 
 * @param pBuffer    Data to put in the new buffer.  This may be 0
 * @param iLen       Length of pBuffer.  If pBuffer is an ASCIIZ buffer, this
 *                   parameter maybe -1.
 * @param piNewViewId
 *                   Address of int variable to store the new view id
 * @param pszLoadFileOptions
 *                   Options to be given to vsLoadFiles when creating the new buffer.
 *                   This is mainly here to be able to specify the "+fu" and
 *                   "+fd" options to specify line ending types.
 * @param pszBufName Name of new editor buffer.
 * @param pszDocName Docname property for new buffer.
 * 
 * @return 0 if succesful
 */
int VSAPI vsCreateViewFromBuffer(const char *pBuffer,int iLen,int *piNewViewId,const char *pszLoadFileOptions="",
                                 const char *pszExt="",const char *pszBufName="",const char *pszDocName="");

/**
 * Get char buffer from view id
 * 
 * @param ppBuffer Address of char * variable to store data in
 * @param piLen    Address of int variable to store length of the data in
 * @param iViewId  View id to store in ppBuffer
 * 
 * @return 0 if successful
 */
int VSAPI vsGetBufferFromView(char **ppBuffer,int *piLen,int iViewId);

#define VSMERGE_OPT_BASE_BUFFER            0x1
#define VSMERGE_OPT_REV1_BUFFER            0x2
#define VSMERGE_OPT_REV2_BUFFER            0x4
#define VSMERGE_OPT_OUTPUT_BUFFER          0x8
#define VSMERGE_OPT_SMART                  0x10
#define VSMERGE_OPT_INTERLEAVED            0x20
#define VSMERGE_OPT_QUIET                  0x40
#define VSMERGE_OPT_CALLERSAVES            0x80
// VSMERGE_OPT_FORCECONFLICT is not currently available
// #define VSMERGE_OPT_FORCECONFLICT          0x100  
#define VSMERGE_OPT_SHOWCHANGES            0x200
#define VSMERGE_OPT_INDIVIDUALCONFLICTUNDO 0x400
#define VSMERGE_OPT_IGNORESPACES           0x800

int VSAPI vsMergeFiles(const char *pszBaseFilename VSDEFAULT(""),
               int iBaseBufferId VSDEFAULT(-1),
               int iBaseViewId VSDEFAULT(0),
               const char *pszRev1Filename VSDEFAULT(""),
               int iRev1BufferId VSDEFAULT(-1),
               int iRev1ViewId VSDEFAULT(0),
               const char *pszRev2Filename VSDEFAULT(""),
               int iRev2BufferId VSDEFAULT(-1),
               int iRev2ViewId VSDEFAULT(0),
               const char *pszOutputFilename VSDEFAULT(""),
               int iOutputBufferId VSDEFAULT(-1),
               int iOutputViewId VSDEFAULT(0),
               int iFlags VSDEFAULT(0),
               const char *pszCopy1Caption VSDEFAULT(""),
               const char *pszCopy2Caption VSDEFAULT(""),
               const char *pszCopy1AllCaption VSDEFAULT(""),
               const char *pszCopy2AllCaption VSDEFAULT(""),
               const char *pszImaginaryLineCaption VSDEFAULT(0)
               );

void vsSetHelpFilename(char *pszFilename);
int VSAPI vsSearchPromptReplace(int wid,const char *pszFindString,const char *pszReplaceString,const char *pszOptions);



VSPSZ VSAPI vsLCQDataAtLine(int wid,int LineNum);

#define VSLCFLAG_ERROR   0x1
#define VSLCFLAG_CHANGE  0x2
#define VSLCFLAG_BOUNDS  0x4
#define VSLCFLAG_MASK    0x8
#define VSLCFLAG_COLS    0x10
#define VSLCFLAG_TABS    0x20

int VSAPI vsLCQFlagsAtLine(int wid,int LineNum);

int VSAPI vsLCSetFlagsAtLine(int wid,int LineNum,int flags,int mask VSDEFAULT(-1));

int VSAPI vsLCQNofLineCommands(int wid);

int VSAPI vsLCQFlagsAtIndex(int wid,int iLineCommand);

int VSAPI vsLCSetFlagsAtIndex(int wid,int iLineCommand,int flags,int mask);

int VSAPI vsTrialNotSerialized();

int VSAPI vsBeginChar(int wid,int doBeginChar VSDEFAULT(1), int *pCharLen VSDEFAULT(0),int beginComposite VSDEFAULT(1),unsigned *pUTF32Array VSDEFAULT(0),int *pUTF32ArrayLen VSDEFAULT(0));

void VSAPI vsBufRefresh(int buf_id,int flags VSDEFAULT(VSREFRESH_BUFTEXT));
void VSAPI vsTrace();  // For internal use.
#define VSFILETYPE_NORMAL_FILE   1
#define VSFILETYPE_DATASET_FILE  2
#define VSFILETYPE_REMOTE_OS390_DATASET_FILE 3
#define VSFILETYPE_REMOTE_OS390_HFS_FILE     4
#define VSFILETYPE_JAR_FILE      5
#define VSFILETYPE_URL_FILE      6
// Returns one of VSFILETYPE_* constants
int VSAPI vsFileQType(VSPSZ pszFilename);

// VSXML
#define VSXML_VALIDATION_SCHEME_WELLFORMEDNESS  0x1
#define VSXML_VALIDATION_SCHEME_VALIDATE        0x2
#define VSXML_VALIDATION_SCHEME_AUTO            VSXML_VALIDATION_SCHEME_WELLFORMEDNESS | VSXML_VALIDATION_SCHEME_VALIDATE


int VSAPI vsXMLOpen(const char *pszFilename,int &status,int OpenFlags, int iEncoding VSDEFAULT(2));
int VSAPI vsXMLGetNumErrors(int iHandle);
int VSAPI vsXMLGetErrorInfo(int iDocHandle, int errIndex, int &line, int& col, char**fn, char**msg);
int VSAPI vsXMLClose(int iHandle);
int VSAPI vsXMLOpenFromControl(int wid,int &status,int flags VSDEFAULT(0),int StartRealSeekPos VSDEFAULT(0),int EndRealSeekPos VSDEFAULT(VSNULLSEEK),void *preserved VSDEFAULT(0));

#define VSXMLCFG_ROOT_INDEX 0

#define VSXMLCFG_NODE_ELEMENT_START          0x1
#define VSXMLCFG_NODE_ELEMENT_START_END      0x2
#define VSXMLCFG_NODE_XML_DECLARATION        0x4
#define VSXMLCFG_NODE_PROCESSING_INSTRUCTION 0x8
#define VSXMLCFG_NODE_COMMENT                0x10
#define VSXMLCFG_NODE_DOCTYPE                0x20
#define VSXMLCFG_NODE_ATTRIBUTE              0x40
#define VSXMLCFG_NODE_PCDATA                 0x80
#define VSXMLCFG_NODE_CDATA                  0x100
#define VSXMLCFG_COPY_CHILDREN               0x200
#define VSXMLCFG_COPY_BEFORE                 VSXMLCFG_ADD_BEFORE
#define VSXMLCFG_COPY_AS_CHILD               VSXMLCFG_ADD_AS_CHILD
//#define VSXMLCFG_NODE_TEXT                    (VSXMLCFG_NODE_PCDATA|VSXMLCFG_NODE_CDATA)

int vsXMLCFGClose(int iHandle);

#define VSXMLCFG_OPEN_ADD_PCDATA  VSXMLCFG_OPEN_ADD_ALL_PCDATA

#define VSXMLCFG_OPEN_ADD_ALL_PCDATA  0x1
#define VSXMLCFG_OPEN_RETURN_TREE_ON_ERROR  0x2
#define VSXMLCFG_OPEN_REFCOUNT              0x4
#define VSXMLCFG_OPEN_ADD_NONWHITESPACE_PCDATA  0x8

int VSAPI vsXMLCFGOpen(const char *pszFilename,int &status,int OpenFlags VSDEFAULT(0),int iEncoding VSDEFAULT(VSENCODING_AUTOXML));
int VSAPI vsXMLCFGOpenFromBuffer(int wid,int &status,int flags VSDEFAULT(0),int StartRealSeekPos VSDEFAULT(0),int EndRealSeekPos VSDEFAULT(VSNULLSEEK),void *preserved VSDEFAULT(0));

#define VSXMLCFG_SAVE_ALL_ON_ONE_LINE              0x1
#define VSXMLCFG_SAVE_ONE_LINE_IF_ONE_ATTR         0x2
#define VSXMLCFG_SAVE_DOS_EOL                      0x4
#define VSXMLCFG_SAVE_UNIX_EOL                     0x8
#define VSXMLCFG_SAVE_SPACE_AROUND_EQUAL           0x10
#define VSXMLCFG_SAVE_CLOSE_BRACE_ON_SEPARATE_LINE 0x20

int VSAPI vsXMLCFGSave(int iHandle,int iIndentAmount,int iFlags,const char *pszAlternateFilename VSDEFAULT(0),
                       int encoding VSDEFAULT(-1),int NodeIndex VSDEFAULT(0), void *preserved VSDEFAULT(0));
int VSAPI vsXMLCFGSaveToBuffer(int wid,int iHandle,int iIndentAmount,int iFlags,int NodeIndex VSDEFAULT(0), void *preserved VSDEFAULT(0));

int VSAPI vsXMLCFGGetFirstChild(int iHandle,int iIndex,int NodeTypeFlags VSDEFAULT(~VSXMLCFG_NODE_ATTRIBUTE));
int VSAPI vsXMLCFGGetLastChild(int iHandle,int iIndex,int NodeTypeFlags VSDEFAULT(~VSXMLCFG_NODE_ATTRIBUTE));
int VSAPI vsXMLCFGGetParent(int iHandle,int iIndex);
int VSAPI vsXMLCFGGetNextAttribute(int iHandle,int iIndex);
char *VSAPI vsXMLCFGGetName(int iHandle,int iIndex,int *pNameLen VSDEFAULT(0));
int VSAPI vsXMLCFGGetType(int iHandle,int iIndex);
char * VSAPI vsXMLCFGGetAttribute(int iHandle,int iIndex,VSPSZ pszRequestedAttr,int *pValueLen VSDEFAULT(0),VSPSZ pszDefaultValue VSDEFAULT(""));
char * VSAPI vsXMLCFGGetValue(int iHandle,int iIndex,int *pValueLen VSDEFAULT(0));
char * VSAPI vsXMLCFGGetPath(int iHandle,VSPSZ pszQueryStr,VSPSZ pszAttrName,int *pAttrValueLen VSDEFAULT(0),VSPSZ pszDefaultValue VSDEFAULT(""));
int VSAPI vsXMLCFGSetName(int iHandle,int iIndex,const char * pszName);
int VSAPI vsXMLCFGSetValue(int iHandle,int NodeIndex,const char *pBuf,int BufLen VSDEFAULT(-1));
int VSAPI vsXMLCFGSetPath(int iHandle,const char *pszQueryStr,const char *pszAttrName VSDEFAULT(0),const char *pValue VSDEFAULT(0),int ValueLen VSDEFAULT(-1),int flags VSDEFAULT(0), int reserved VSDEFAULT(0));
int VSAPI vsXMLCFGGetDepth(int iHandle,int iIndex);
int VSAPI vsXMLCFGGetNumNodes(int iHandle);
int VSAPI vsXMLCFGDelete(int iHandle,int iIndex,int OnlyDeleteChildren VSDEFAULT(0));
#define   VSXMLCFG_ADD_BEFORE          0x1 /* Add a node before sibling in order */
#define   VSXMLCFG_ADD_AS_CHILD        0x2

int VSAPI vsXMLCFGAdd(int iHandle,int iIndex,const char *pNameOrValue,int NameOrValueLen,int NodeType,int iFlags);
#define VSXMLCFG_ADD_ATTR_AT_BEGINNING             0x1
int VSAPI vsXMLCFGAddAttribute(int iHandle,int iIndex,const char *pszAttrName,const char *pAttrValue,int AttrValueLen VSDEFAULT(-1),int iFlags VSDEFAULT(0));
int VSAPI vsXMLCFGSetAttribute(int iHandle,int iIndex,const char * pszAttrName,const char *pAttrValue,int AttrValueLen VSDEFAULT(-1),int iFlags VSDEFAULT(0));
int VSAPI vsXMLCFGDeleteAttribute(int iHandle,int iIndex,const char *pszAttrName);
int VSAPI vsXMLCFGFindChildWithName(int iHandle,int iIndex,VSPSZ pszName,int NodeTypeFlags VSDEFAULT(VSXMLCFG_NODE_ELEMENT_START|VSXMLCFG_NODE_ELEMENT_START_END));
#define VSXMLCFG_FIND_APPEND       0x1
#define VSXMLCFG_FIND_VALUES       0x2
#define VSXMLCFG_FIND_FIRST_NODE   0x4  /* This is for internal use only. */
#define VSXMLCFG_FIND_CREATE       0x8  /* This is for internal use only. */
int VSAPI vsXMLCFGFindSimpleInsert(int wid,int iHandle,const char *pszQueryStr,int NodeIndex VSDEFAULT(VSXMLCFG_ROOT_INDEX));
int VSAPI vsXMLCFGFindSimple(int iHandle,VSPSZ pszQueryStr,int NodeIndex VSDEFAULT(VSXMLCFG_ROOT_INDEX),int reserved VSDEFAULT(0));
int * VSAPI vsXMLCFGFindSimpleArray(int iHandle,VSPSZ pszQueryStr,int NodeIndex,int FindFlags VSDEFAULT(0));
#define VSXMLCFG_CREATE_IF_EXISTS_CLEAR   0
#define VSXMLCFG_CREATE_IF_EXISTS_OPEN    1
#define VSXMLCFG_CREATE_IF_EXISTS_ERROR   2
#define VSXMLCFG_CREATE_IF_EXISTS_CREATE  3

int VSAPI vsXMLCFGCreate(const char *pszFilename,int iEncoding,int iCreateOption= VSXMLCFG_CREATE_IF_EXISTS_CREATE);
int VSAPI vsXMLCFGGetPrevSibling(int iHandle,int iIndex,int NodeTypeFlags VSDEFAULT(VSXMLCFG_NODE_ELEMENT_START|VSXMLCFG_NODE_ELEMENT_START_END));
int VSAPI vsXMLCFGGetNextSibling(int iHandle,int iIndex,int NodeTypeFlags VSDEFAULT(VSXMLCFG_NODE_ELEMENT_START|VSXMLCFG_NODE_ELEMENT_START_END));
int VSAPI vsXMLCFGCopy(int DestHandle,int DestNodeIndex,int SrcHandle,int iSrcNodeIndex,int flags);
VSPSZ VSAPI vsXMLCFGGetFilename(int iHandle);
int VSAPI vsXMLCFGGetModify(int iHandle);
void VSAPI vsXMLCFGSetModify(int iHandle,int Modify);
void VSAPI vsXMLCFGSortOnAttribute(int iHandle,int iParentNode,
                                   const char *pszPrimaryAttrName,
                                   const char *pszPrimaryOptions,
                                   const char *pszPrimaryFolderElementName=0,
                                   const char *pszSecondaryAttrName=0,
                                   const char *pszSecondaryOptions=0,
                                   void *reserved=0);
int VSAPI vsXMLCFGGetNodeFromSeekPos(int iHandle,long lSeekPos);
void VSAPI vsXMLCFGGetSeekPosFromNode(int iHandle,int iIndex,int *piStatus,long *plSeek);

int VSAPI vsPicAdd(int wid,int RealLineNum,int isRealLineNum,int NofLines,int BMIndex,int type,const char *pszMessage VSDEFAULT(0), void *puserdata VSDEFAULT(0), void *reserved VSDEFAULT(0));
int VSAPI vsPicAddMarkId(int wid,int markid,int BMIndex,int type,const char *pszMessage VSDEFAULT(0), void *puserdata VSDEFAULT(0), void *reserved VSDEFAULT(0));
int VSAPI vsPicAddB(const char *pszBufName,int RealLineNum,int isRealLineNum,int NofLines,int BMIndex,int type,const char *pszMessage VSDEFAULT(0), void *puserdata VSDEFAULT(0),const char *pszLineData VSDEFAULT(0), void *reserved VSDEFAULT(0));
int VSAPI vsPicAddMarkIdB(const char *pszBufName,int markid,int BMIndex,int type,const char *pszMessage VSDEFAULT(0), void *puserdata VSDEFAULT(0), const char *pszLineData VSDEFAULT(0), int RealLineNum VSDEFAULT(0), long BeginLineROffset VSDEFAULT(0),int col VSDEFAULT(0), void *reserved VSDEFAULT(0));
int VSAPI vsPicTypeAlloc();
int VSAPI vsPicTypeSetCallbackRefresh(
   int type,
   void (VSAPI * pfnRefreshPics)(int PicRefreshFlags)
   );
int VSAPI vsPicTypeSetCallbackLinesDeleted(
   int type,
   int (VSAPI * pfnPicLinesDeleted)(int PicIndex, int BMIndex,int type,void *puserdata)
   );
int VSAPI vsPicTypeSetCallbackMouseEvent(
   int type,
   int event,
   int (VSAPI * pfnCommand)(int wid,int LineNum, int PicIndex,int BMIndex,int Type, const char *pszMessage, void *puserdata) VSDEFAULT(0)
   );
struct VSPICLISTITEM {
   int PicIndex;
   int LineNum;
   int NofLines;
   int BMIndex;
   int type;
   int MousePointer;
   int RGBBoxColor;
   char *pszMessage;
   void *puserdata;
};
/*
   When on, indicates that this Pic should be removed when the
   area size is zero.
*/
#define VSPICFLAG_AUTO_REMOVE        0x10

/*
   When on, that a box should be draw around the lines contained in this
   area.  You can also have a bitmap displayed on the first line of the selection.
*/
#define VSPICFLAG_DRAW_BOX        0x20

void VSAPI vsPicTypeSetFlags(int type,int PicFlags);

VSPICLISTITEM *VSAPI vsPicFindList(int wid,int LineNum,long LineOffset VSDEFAULT(VSNULLSEEK),int CheckRange VSDEFAULT(0), int reserved1 VSDEFAULT(0));
int VSAPI vsPicGet(int PicIndex,
                   int *pRealLineNum VSDEFAULT(0),
                   int *pLineNum VSDEFAULT(0),
                   int *pNofLines VSDEFAULT(0),
                   void **ppuserdata VSDEFAULT(0),
                   int *pBufID VSDEFAULT(0),
                   char *pszBufName VSDEFAULT(0),
                   int *pBMIndex VSDEFAULT(0),
                   int *ptype VSDEFAULT(0),
                   char **pszMessage VSDEFAULT(0),
                   char *pszLineData VSDEFAULT(0),
                   int *pmarkid VSDEFAULT(0),
                   long *pBeginLineROffset VSDEFAULT(0),
                   int *pcol VSDEFAULT(0),
                   void *preserved2 VSDEFAULT(0)
                   );
int VSAPI vsPicGetOrder(int BMIndex);
int VSAPI vsPicNext(int PicIndex);
void VSAPI vsPicRemove(int PicIndex);
void VSAPI vsPicRemoveAllBMIndex(int BMIndex);
void VSAPI vsPicRemoveAllType(int type);
void VSAPI vsPicRemoveBMIndex(int wid,int BMIndex);
void VSAPI vsPicRemoveType(int wid,int type);
void VSAPI vsPicSetBMIndex(int BreakPointIndex,int BMIndex);
void VSAPI vsPicSetOrder(int BMIndex,int order,int OnlySetIfZero VSDEFAULT(0));
int VSAPI vsPicSetUserData(int BreakPointIndex,void *puserdata);

void VSAPI vsPicSetBoxColor(int PicIndex,int RGBBoxColor);

#define VSMP_FIRST_RESOURCE VSMP_LISTBOXBUTTONSIZE
#define VSMP_LISTBOXBUTTONSIZE 243
#define VSMP_NODROP             244
#define VSMP_ALLOWCOPY          245
#define VSMP_ALLOWDROP          246
#define VSMP_SIZEHORZ           247
#define VSMP_SIZEVERT           248
#define VSMP_LEFTARROW_DROP_TOP 249
#define VSMP_LEFTARROW_DROP_BOTTOM 250
#define VSMP_LEFTARROW_DROP_RIGHT 251
#define VSMP_LEFTARROW_DROP_LEFT 252
#define VSMP_LEFTARROW 253
#define VSMP_RIGHTARROW 254
#define VSMP_MOVETEXT 255
#define VSMP_HAND     256
#define VSMP_LAST_RESOURCE   VSMP_HAND

void VSAPI vsPicSetMousePointer(int PicIndex,int MousePointer);


//      p_ModifyFlags
#define VSMODIFYFLAG_AUTOSAVE_DONE       0x0002
#define VSMODIFYFLAG_DELPHI              0x0004
#define VSMODIFYFLAG_TAGGED              0x0008
#define VSMODIFYFLAG_PROCTREE_UPDATED    0x0010
#define VSMODIFYFLAG_CONTEXT_UPDATED     0x0020
#define VSMODIFYFLAG_LOCALS_UPDATED      0x0040
#define VSMODIFYFLAG_FCTHELP_UPDATED     0x0080
#define VSMODIFYFLAG_TAGWIN_UPDATED      0x0100
#define VSMODIFYFLAG_CONTEXTWIN_UPDATED  0x0200
#define VSMODIFYFLAG_FTP_NEED_TO_SAVE    0x0400
#define VSMODIFYFLAG_AUTOEXT_UPDATED     0x0800
#define VSMODIFYFLAG_PROCTREE_SELECTED   0x1000
#define VSMODIFYFLAG_LC_UPDATED          0x2000
#define VSMODIFYFLAG_XMLTREE_UPDATED     0x4000
// Warning: VSMODIFYFLAG_JGUI_UPDATED is also defined in heap.h
#define VSMODIFYFLAG_JGUI_UPDATED        0x8000  //Indicates that Java GUI Builder has buffer contents

EXTERN_C_END

#endif
