/* editor.h - general constants 
 * Revision History:
 * ~~~~~~~~~~~~~~~~
 *  00-03-21    alam    Added INVOKE_TOOL
 *  99-10-11    wbm     LTXun6170: Added SAVE_PGM_AS
 *  98-05-15    pjo     Added MACRO_BROWSER
 *  97-06-21    alam    Added MACRO_* and TWIZ_PASTE constants
 *  97-05-06    bobg    Added comment that EB_MODIFIED is no longer used.
 *  97-01-22    tomb    Added "_exit_cmdlog" internal command (SPR 9762).
 *  97-01-22    tomb    Added "_quit_cmdlog" internal command (SPR 9761).
 *  96-10-09    bobg    Added DUP_LINE_CMD.
 *  09-Jan-96   dano    Added PURE_PRINT.
 *  30-Dec-94   alb     changed  edbuff.pos from COUNT to LCOUNT, 
 *                      rearranged members in this struct
 *  21-Oct-94   alb     added EB_KEEP flag
 *  14-Sep-94   alb     added TAB_SPACE
 *  07-15-94    Ken     Added BATCH_CMD as a cmd validity check
 *      alski   04/18/94    Added the internal commands MODIFY_LINE_CMD,
 *                          DELETE_LINES_CMD, and INSERT_LINE_CMD.
 *      alski   12/13/93    Added the AUTOINDENT command. Adjusted MAX_COMMAND.
 *      JHP     12/20/91    Added new INPUT types to support command logging
 *      Ruth    11/14/91    ANSI TASK FORCE
 *      EYM     10/21/91    Put MAX_LINE_SIZE constant in separate file max_line_size.h
 *      JHP     07/22/91    changed EDBUFF.banner_text to .arg_text
 *      EYM     02/22/91    Modified for ansi c aand c++
 *      JRH     05/08/89    Move event defines to input.h
 *      JRH     11-30-88    Change event defines.
 *      JRH     11-25-88    Remove MENU define.
 *      JTM     05-JUL-88   Made all edit buffers contain a pinfo pointer 
 */                                                     
  
#ifndef EDITOR_H
#define EDITOR_H
#include "ltx_std.h"

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

#include <util/ltx_trans_path.h>
#include "include/max_line_size.h"
 
/* Line error values 
 */ 
#define OK          1 
#define ERROR       2 
#define WARNING     3
#define UNKNOWN     4

/* lines to remember on the screen 
 */
#define TOP_SCREEN      0
#define BOTTOM_SCREEN   1
#define CURRENT_LINE    2
#define NEW_DISP_LINE   3 
#define MARK_LINE       4
 
/* GPR Window names 
 */
#define COMMW 0 
#define MAINW 1

/* Max number of banners allowable on-screen */
#define MAX_BANNERS     20

/* types of things that can be deleted/undeleted 
 */
#define UDL_LINE        1       /* last item deleted was a line */ 
#define UDL_WORD        2       /* last item deleted was a word */ 
#define UDL_CH          3       /* last item deleted was a char */

/* general types 
 */
typedef TEXT LINEB[MAX_LINE_SIZE]; /* line buffer */ 
 
/* Input Types
 */
#define NO_EVENT        0
#define USER_CMD        1
#define NEW_WINDOW      2
#define LOCATOR         3
#define USER_CH         4
#define USER_CMD_POS    5       /* position of user command (cmd logging only) */
#define USER_CMD_STR    6       /* user command (cmd logging only) */
#define USER_INT        7
#define USER_STR        8
#define USER_CANCEL     9
#define SD_EVENT        10

/* Command Validity 
 */ 
#define RUNNING_    0x0001          /* command is valid only after startup */
#define STARTUP     0x0002          /* command is valid only in startup */
#define MODIFY      0x0004          /* command will modify something */
#define BATCH_CMD   0x0008          /* stdin command during batch compilation */

/* Key Commands 
 */ 
#define UP_LINE             1 
#define DOWN_LINE           2
#define RIGHT_CHAR          3 
#define LEFT_CHAR           4
#define DEL_CHAR            5
#define DEL_LINE            6
#define SHIFT_LEFT          7 
#define SHIFT_RIGHT         8
#define UP_PAGE             9 
#define DOWN_PAGE           10 
#define DEL_BACK_CH         11
#define CONT_UP_SCROLL      12 
#define CONT_DOWN_SCROLL    13 
#define FORWARD_WORD        14
#define HELP_CMD            15
#define SAVE                16
#define CHECK               17
#define DEL_WORD            18
#define BACK_WORD           19
#define EXIT                20
#define POP                 21
#define TAB                 22
#define COMMAND_            23
#define STOP_UP_SCROLL      24 
#define STOP_DOWN_SCROLL    25 
#define END_OF_LINE         26 
#define BEGINNING_OF_LINE   27
#define KD_CMD              28 
#define DELAY_CMD           29 
#define INIT_DELAY_CMD      30 
#define WHITE_SPACE_CMD     31 
#define DELIMS_CMD          32 
#define SEARCH_CMD          33
#define SLICE_CMD           34
#define QUIT                35 
#define ENTER_STRING        36 
#define ENTER_RETURN        37
#define REPLACE_CMD         38
#define MARK_CMD            39
#define COPY                40 
#define PASTE               41    
#define CUT                 42    
#define APOLLO_TB           43
#define ECHO_               44
#define KEY                 45
#define SHELL               46
#define BLDT                47
#define CMDF                48 
#define CSP                 49
#define NOOP                50
#define UNDEL               51
#define MOVE_WINDOW         52
#define MAX_BAN_CMD         53
#define BEG_OF_ROUTINE      54
#define END_OF_ROUTINE      55
#define AUTOINDENT          56
#define MODIFY_LINE_CMD     57
#define DELETE_LINES_CMD    58
#define INSERT_LINE_CMD     59 
#define TAB_SPACE           60
#define PURE_PRINT          61
#define DUP_LINE_CMD        62
#define EXIT_CMDLOG         63
#define QUIT_CMDLOG         64
#define MACRO_DELETE        65
#define MACRO_EXPAND        66
#define MACRO_COLLAPSE      67
#define MACRO_CONVERT       68
#define MACRO_RELAUNCH      69
#define MACRO_HELP          70
#define MACRO_COMMENT       71
#define MACRO_UNCOMMENT     72         
#define DUMP_MACRO          73
#define TWIZ_PASTE          74
#define COMMENT_SELECTION   75
#define UNCOMMENT_SELECTION 76
#define MACRO_BROWSER       77
#define SAVE_PGM_AS         78
#define INVOKE_TOOL         79    
#define QUIT_SOCKET         80
#define MAX_COMMAND         81



/* Buffer descriptor for multi-buffers  
 */ 
typedef struct buff_info BUFF_INFO;
typedef struct edbuff EDBUFF;
struct edbuff 
    { 
    EDBUFF      *next; 
    TEXT        *name; 
    TEXT        *arg_text;    /* changed from banner_text to be compatible with X version */
    BUFF_INFO   *binfo;
    LCOUNT       pos; 
    LWORD       last_used;
    COUNT       line; 
    COUNT       banner;
    LINEB       cline; 
    COUNT       cfid;    
    COUNT       screen_shift;
    WORD        flags; 
    };
                                                             

/* Edbuff flags */ 
#define EB_HIDDEN   0x0001      /* buffer should not be displayed */
#define EB_READONLY 0x0002      /* buffer is readonly */
#define EB_MODIFIED 0x0004      /* buffer has been modified (no longer used) */
#define EB_NOWRITE  0x0008      /* buffer cannot be saved */
#define EB_KEEP     0x0010      /* keep buffer name in chooser always */

#ifdef  _LTX_CXX
    }
#endif

#endif /* EDITOR_H */
