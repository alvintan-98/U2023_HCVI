/* 
 *  dlog_syntax.h -- Prototype include file for dlog_syntax.c
 *
 *  Revision History:
 *  11-09-91    Blitz   Created -- merged original 
 *                                 dlog_syntax.h in here
 */
#ifndef DLOG_SYNTAX_PH 
#define DLOG_SYNTAX_PH 

/* requires dlog.h */

/**** original dlog_syntax.h starts here *******/

/* 
 *          Copyright 1988 - 1990, LTX Corporation
 */
/*
 *  Revision History:  
 *  07-10-90    Alla    - added DLOG_O_ABRT_PRINT_TEXT 'abrt_print'
 *  07-09-90    Alla    - added DLOG_FMT_TEXT 'part/page'
 *  12-12-89    Dick    - added support for quick filter syntax
 *  06-14-89    Dick    - changed limit line syntax to -hi, -lo
 *  06-13-89    Dick    - corrected spelling of seperate -> separate
 *  01-11-89    ajb     - added DLOG 'summary' command
 *  11-26-88    Dick    - added support for dplot_print ...
 *  04-18-88    Dick    - original
 */


/* Textual definitions */
                                   
#define DLOG_DLIST_TEXT         "dlist"
#define DLOG_DPLOT_TEXT         "dplot"
#define DLOG_TITLE_TEXT         "title"
#define DLOG_SUBTITLE_TEXT      "subtitle"
#define DLOG_LABEL_TEXT         "label"
#define DLOG_LEGEND_TEXT        "legend"
#define DLOG_HEADER_TEXT        "header"
#define DLOG_DPLOT_PRINT_TEXT   "dplot_print"
#define DLOG_MATCH_TEXT         "match"
#define DLOG_SUMMARY_TEXT       "summary"
#define DLOG_FILTER_TEXT        "filter"

#define DLOG_IMMED_TEXT     "immed"
#define DLOG_EZSTAT_TEXT    "ezstat"

#define DLOG_PRINTER_TEXT   "printer"
#define DLOG_IO_TEXT        "io"

#define DLOG_NONE_TEXT      "none"
#define DLOG_LONG_TEXT      "long" 
#define DLOG_FMT_TEXT_P     "part/page" 
#define DLOG_FMT_TEXT_C     "continuous"
#define DLOG_SHORT_TEXT     "short"
#define DLOG_DLOG_TEXT      "dlog"
#define DLOG_CDF_TEXT       "cdf"
                                 
#define DLOG_PATTERN_TEXT   "pattern"
#define DLOG_NUMERIC_TEXT   "numeric" 
#define DLOG_BOOLEAN_TEXT   "boolean"

#define DLOG_HISTO_TEXT     "histogram"
#define DLOG_SCATTER_TEXT   "scatter"
#define DLOG_XY_TEXT        "xy"
#define DLOG_WAFER_TEXT     "wafer"

#define DLOG_COMBINE_TEXT   "combine"
#define DLOG_CORRELATE_TEXT "correlate"
#define DLOG_SEPARATE_TEXT  "separate"

#define DLOG_AUTO_TEXT      "auto"

#define DLOG_ALL_TEXT       "all"
#define DLOG_ONLY_TEXT      "only"
#define DLOG_PLUS_ANY_TEXT  "plus_any"
                                       
#define DLOG_O_ALARMS_TEXT      "-alarms "
#define DLOG_O_ALL_TEXT         "-all"
#define DLOG_O_BINS_TEXT        "-bins "
#define DLOG_O_CENTER_TEXT      "-center "
#define DLOG_O_CLOSE_TEXT       "-close"
#define DLOG_O_CSR_TEXT         "-csr"
#define DLOG_O_DEVICES_TEXT     "-devices "
#define DLOG_O_DISABLE_TEXT     "-disable"
#define DLOG_O_DLIST_TEXT       "-dlist"
#define DLOG_O_DLOG_TEXT        "-dlog"
#define DLOG_O_DPLOT_TEXT       "-dplot"
#define DLOG_O_ENABLE_TEXT      "-enable"
#define DLOG_O_EQN_TEXT         "-eqn "
#define DLOG_O_FAILS_TEXT       "-fails "
#define DLOG_O_FINAL_TEXT       "-final"
#define DLOG_O_FORMAT_TEXT      "-format "
#define DLOG_O_GRAPHICAL_TEXT   "-graphical"
#define DLOG_O_MAX_TEXT         "-hi "
#define DLOG_O_INPUT_TEXT       "-input "
#define DLOG_O_KEY_TEXT         "-key "
#define DLOG_O_LINE_TEXT        "-line "
#define DLOG_O_LEFT_TEXT        "-left "
#define DLOG_O_LOT_TEXT         "-lot"
#define DLOG_O_MIN_TEXT         "-lo "
#define DLOG_O_MATCH_TYPE_TEXT  "-match_type "
#define DLOG_O_MODE_TEXT        "-mode "
#define DLOG_O_OFF_TEXT         "-off"
#define DLOG_O_ON_TEXT          "-on"
#define DLOG_O_OPEN_TEXT        "-open"
#define DLOG_O_OUTPUT_TEXT      "-output "
#define DLOG_O_PARTIAL_TEXT     "-partial"
#define DLOG_O_PLOT_TEXT        "-plot " 
#define DLOG_O_PRINTER_TEXT     "-printer " 
#define DLOG_O_REPEAT_TEXT      "-repeat "
#define DLOG_O_REWIND_TEXT      "-rewind"   
#define DLOG_O_ABRT_PRINT_TEXT  "-abrt_print"   
#define DLOG_O_RIGHT_TEXT       "-right "
#define DLOG_O_SAMPLE_TEXT      "-sample "
#define DLOG_O_SKIP_TEXT        "-skip "
#define DLOG_O_STATS_TEXT       "-stats "
#define DLOG_O_SUBLOT_TEXT      "-sublot"
#define DLOG_O_TESTER_TEXT      "-tester "
#define DLOG_O_TESTS_TEXT       "-tests "
#define DLOG_O_TYPE_TEXT        "-type "
#define DLOG_O_VALUE_TEXT       "-value "
#define DLOG_O_X_TEXT           "-x "
#define DLOG_O_Y_TEXT           "-y "
#define DLOG_O_Z_TEXT           "-z "
#define DLOG_O_X_TEST_TEXT      "-x_test "
#define DLOG_O_Y_TEST_TEXT      "-y_test "


#define DLOG_PATTERN_SYNTAX     "<pattern> [, <pattern>] ..."
#define DLOG_NUMERIC_SYNTAX     "<num> [..<num>] [, <num> [..<num>]] ..."

/******  original dlog_syntax.h ends here ****************/

#ifdef _LTX_CXX
extern "C" 
    {
#endif

#ifndef EXCLUDE_PROTOTYPES
        /* Place object prototypes here */


#ifdef _LTX_PROTOTYPES
        /* Place full ANSI prototypes here */

extern    TEXT *dqf_filter_syntax 
    (
    WORD        dst,
    DQF_FILTER  *qfilter
                
    );
extern    TEXT *dlist_display_syntax 
    (
    BOOL    display_on

    );
extern    TEXT *dlist_display_syntax 
    (
    BOOL    display_on

    );
extern    TEXT *dlist_input_syntax 
    (
    WORD    type,
    TEXT    *fname

    );
extern    TEXT *dlist_match_syntax 
    (
    TEXT    *key,
    WORD    mtype,
    WORD    etype,
    TEXT    *expr,
    COUNT   repeat,
    COUNT   skip

    );
extern    TEXT *dlist_match_show_syntax(VOID); 
extern    TEXT *dlist_output_syntax 
    (
    LWORD   flags,
    WORD    format,
    TEXT    *fname

    );
extern    TEXT *dlist_output_list_syntax 
    (
    LWORD   flags,
    TEXT    *fname

    );
extern    TEXT *dlist_rewind_syntax ( VOID );
extern    TEXT *dlist_abrt_print_syntax ( VOID );
extern    TEXT *dplot_enable_syntax 
    (
    BOOL    enable_on

    );
extern    TEXT *dplot_input_syntax 
    (
    WORD    type,
    TEXT    *fname

    );
extern    TEXT *dplot_output_syntax 
    (
    WORD    type

    );
extern    TEXT *dplot_plot_syntax 
    (
    WORD    mode,
    WORD    type, 
    TEXT    *x,
    TEXT    *y,
    TEXT    *z

    );
extern    TEXT *dplot_limit_syntax 
    (
    TEXT    *min_limit,
    TEXT    *max_limit

    );
extern    TEXT *dplot_test_syntax 
    (
    TEXT    *x_test,
    TEXT    *y_test

    );
extern    TEXT *dplot_print_syntax 
    (
    BOOL    pr_all,
    TEXT    *test_list,
    WORD    format,
    WORD    output,
    TEXT    *fname

    );
extern    TEXT *dplot_process_syntax 
    (
    BOOL    process_on

    );
extern    TEXT    *dlog_on_off_syntax 
    (
    BOOL    on

    );
extern    TEXT *dlog_summary_syntax 
    (
    WORD    s_type,
    WORD    r_type,
    WORD    o_type,
    TEXT    *filename

    );
extern    TEXT *dlist_equation_syntax 
    (
    TEXT    *eqn

    );
extern    TEXT *dplot_rewind_syntax ( VOID );
#else
        /* _LTX_PROTOTYPES not defined, place old style routine definitions here */

extern    TEXT *dqf_filter_syntax ();
extern    TEXT *dlist_display_syntax ();
extern    TEXT *dlist_display_syntax ();
extern    TEXT *dlist_display_syntax ();
extern    TEXT *dlist_input_syntax ();
extern    TEXT *dlist_match_syntax ();
extern    TEXT *dlist_match_show_syntax ();
extern    TEXT *dlist_output_syntax ();
extern    TEXT *dlist_output_list_syntax ();
extern    TEXT *dlist_rewind_syntax ();
extern    TEXT *dlist_abrt_print_syntax ();
extern    TEXT *dplot_enable_syntax ();
extern    TEXT *dplot_input_syntax ();
extern    TEXT *dplot_output_syntax ();
extern    TEXT *dplot_plot_syntax ();
extern    TEXT *dplot_limit_syntax ();
extern    TEXT *dplot_test_syntax ();
extern    TEXT *dplot_print_syntax ();
extern    TEXT *dplot_process_syntax ();
extern    TEXT *dlog_on_off_syntax ();
extern    TEXT *dlog_summary_syntax ();
extern    TEXT *dlist_equation_syntax ();
extern    TEXT *dplot_rewind_syntax ();

#endif /* _LTX_PROTOTYPES */

#endif /* EXCLUDE_PROTOTYPES */

#ifdef _LTX_CXX
    }
#endif

#endif




