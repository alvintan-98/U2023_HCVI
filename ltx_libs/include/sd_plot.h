/* sd_plot.h - structures for status display plotter.
 */
/* 
 *          Copyright 1987, LTX Corporation
 */
/*  Revision: 
 *  03/10/94    alb     Modified for R5.0: removed now-unused members
 *              05/08/89    JRH     - add user definable labels for Semicon.
 *              06/20/88    JRH     - original file.
 */
    
#include <util/ltx_trans_path.h>
#include "include/plot.h"
#define MAX_LABEL_LEN   32

 
typedef struct sd_dt    SD_DT;

typedef struct  src_array
    {
    SYMBOL_LIST *x_arr1;
    SYMBOL_LIST *y_arr2;
    } SRC_ARRAY;

struct sd_dt
    {
    SD_DT   *next;
    WORD    source;
    union /* hard to track the code; seems no endian issue */
        {
        SRC_ARRAY   data;
        TEXT        str[MAX_LABEL_LEN + 1];
        } typ;
    };

struct sdplot
    {
    PLOT_ID     pid;      
    SD_DT       title;
    BOOL        graphs[PLOT_MAX_GRAPHS + 1];      // added 5.0
//    SD_DT       subtitle;      -- plotter
//    SD_DT       xaxis;         -- plotter
//    SD_DT       yaxis;         -- plotter
//    SD_DT       labels;        -- apparently unused
//    SD_DT       graphs;        -- apparently unused
//    WORD        grid;          -- plotter
//    FLOAT       scale_mult;    -- plotter
//    FLOAT       scale_offset;  -- plotter
//    FLOAT       unit_scale;    -- plotter
//    TEXT        x_unit_txt[10];-- plotter
//    TEXT        y_unit_txt[10];-- plotter
    };
