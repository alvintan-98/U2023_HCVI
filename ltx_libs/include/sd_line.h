/* sd_line.h - structures for status display.
 */
/* 
 *          Copyright 1988, LTX Corporation
 */
/*  Revision:  
 *              95-07-13    alb     - adding pinfo*  field to BRK_PT struct
 *              04/21/94    alb     - added members to support scroll control:
 *                                    sdbuf->scroll_sym, last_scroll_position;
 *                                    sd_line_rec->scroll_here
 *              02/04/91    Ruth    - modified for ansi and c++
 *              04/19/89    JRH     - change txt in sd_line_rec struct 
 *                                    to a text pointer.
 *              06/20/88    JRH     - add the plotter to status display.
 */
 
#ifndef SD_LINE_H 
#define SD_LINE_H 

#include <util/ltx_trans_path.h>
#include "include/statpage.h"
#include "include/ll.hxx"

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif



#define     MAX_STAT_BANNERS    5
            
/* status display line structures */

typedef struct sd_line_rec SD_LINE_REC;
struct sd_line_rec
    {                                               
    SD_LINE_REC     *next;              /* pointer to next record       */ 
    SD_LINE_REC     *prev;              /* pointer to previous record   */
    TEXT            *txt;               /* ptr to line text             */
    COUNT           font_id;            /* font for that line           */
    BOOL            underline;          /* line is underlined or not    */
    COUNT           row_no;             /* row number                   */
    BOOL            scroll_here;        /* scroll to position of this line */
    };
       
typedef struct sdplot   SDPLOT;
typedef struct sdbuf    SDBUF;
struct sdbuf
    { 
    SDBUF           *next;              /* pointer to next record       */
    SD_LINE_REC     *sd_line_hdr;       /* start of text list           */
    SD_LINE_REC     *sd_line_tail;      /* end of text list             */
    SD_LINE_REC     *top_line;          /* top line on screen           */
    SD_LINE_REC     *bot_line;          /* bottom line on screen        */
    SD_LINE_REC     *cur_line;          /* current line on screen       */ 
    COUNT           sd_pos;             /* position in line (column)    */
    COUNT           sd_shift;           /* screen shift (left, right)   */
    COUNT           top_line_offset;    /* top of screen offset         */
    COUNT           cur_line_offset;    /* current line offset          */
    HEAD            *group_ptr;         /* group associated with window */ 
    TEXT            name[64];           /* name of group                */
    BOOL            updated;            /* YES if current, NO otherwise */
    COUNT           plot;               /* plot, text or neutral        */
    SDPLOT          *plotbuf;                                              
    STA_TYP         *scroll_sym;        /* display this symbol at top   */ 
    LCOUNT          last_scroll_position; /* last scroll position for group */
    };

/* For the linked list of displayed groups at a breakpoint */
/*typedef struct disp_grp DISP_GRP;
typedef struct disp_grp {
    DISP_GRP       *next;
    SDBUF          *grp;
    };*/

/* The shared breakpoint structure between the editor and the status display */
class BRK_PT : public LL_ENTRY
{
  public:
    STMT            *bs;
    SDBUF           *disp_grp;
    TEXT            *action;
    LCOUNT          pcount;
    LCOUNT          ccount; 
    PROC_INFO       *pinfo;
    BOOL            quiet;
    BOOL            dows;
    
    BRK_PT() : LL_ENTRY()
        {
            bs       = NULL;
            disp_grp = NULL;
            action   = NULL;
            pcount   = 0;
            ccount   = 0;
            pinfo    = NULL;
            quiet    = NO;
            dows     = FALSE;
        }

    ~BRK_PT() {}
};

/* Define BRK_PT_LL link list */
DEFINE_LL (BRK_PT);
    
#ifdef  _LTX_CXX
    }
#endif          

#endif

