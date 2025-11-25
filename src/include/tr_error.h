
/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

        Module:  tr_error.h

        Created: Mon Aug  9 13:22:26 PDT 1993  Bob Quinn

        Purpose: This is an include file for callbacks-c.cxx and
                 enVisionInit.cxx

        Coding and Maintenance Information:
            See tr_error.doc

        History:
        bq  8/9/93  initial version under motif.
        yux 9/8/00  errorTool improvement
 ***************************************************************************/

#ifndef TR_ERROR_H
#define TR_ERROR_H
#include "X11/Intrinsic.h"
#include <include/ltx_std.h>
#include <mtplib/error_msg_support.h>

#define ADV_PRIORITY 4
#define CONTI_PRIORITY 3
#define SEVERE_PRIORITY 2
#define FATAL_PRIORITY 1



//indicate an message is expanded
#define EXPAND_INDICATOR "<<"
//indicate an message is contracted
#define CONTRACT_INDICATOR ">>"
//full indicators to make them more unique (avoid confusing with << && >> operators in error message)
#define FULL_EXPAND EXPAND_INDICATOR" __"
#define FULL_CONTRACT CONTRACT_INDICATOR" __"
#define FILL_CHAR '_'
#define SEP_CHAR ':'
#define HEADER_LEN 50
#define SEPARATOR "_____________________________________________"

#define ODBUF 32
#define LINENOBUF 10

#define ABORT_KEY_UC XK_Q
#define ABORT_KEY_LC XK_q

typedef struct
{
    WORD dest;
    char severity[ODBUF];
    char toolname[ODBUF];
    char timestamp[ODBUF];
    char module[ODBUF];
    char file[SCCSBUF];
    char lineno[LINENOBUF];
    char message[MSGBUF];
} MSG1;


typedef struct msg_node {
           MSG1 msg;
           struct msg_node *next;
} MSGNODE;

typedef struct msg_header {
           MSGNODE *head;
           MSGNODE *tail;
           int priority;
           int button;
} MSGHEAD;


struct msgid_node {
    int dest;
    struct msgid_node *next;
};

//define an enum about error time
typedef enum error_time {
    LoadTime = 0,
    RunTime,
    EditTime } Error_Time;

typedef enum {
    ERROR_ACK_NONE = 0,
    ERROR_ACK_ALL = 1,
    ERROR_ACK_TOOL
} ErrorAckMode;

Widget FindTopShell(Widget start);
void setup_ltx_logo_bitmap();
void setup_hand_bitmap();
void setup_allother_bitmaps();
void enVisionInit(Widget w, Widget shell, XtAppContext context);
void iconify_tool();
void deiconify_tool();
void set_indicator_values();
void setup_production_mode();
Boolean get_bell_state();
void set_bell_state(Boolean state);
char *get_indicator_action();
void set_indicator_action(const char *action);
void init_list();
int get_level_value();
void set_level_value(int level);
//void set_level();
void save_msg(WORD dest, struct msgrec *msgp);
void cleanupqueue(int sig);
void show_msg();
void show_cur_list();
void set_text_field(const char *message);
void addto_text_field(char *);
char *get_text_field();
void set_error_info(const char *time, const char *tool, const char *file, const char *module, const char *lineno);
void get_current_key(char *tool, char *file, char *lineno);
void update_keys(int);
void set_message_label(const char *color, const char *label);
void save_error(char *filename, char *msg);
char *get_message_label();
char *get_error_info_time();
char *get_error_info_tool();
char *get_error_info_file();
char *get_error_info_module();
char *get_error_info_lineno();
void set_button_label(int button_number);
void clear_button_label();

void yes_cb_r(ErrorAckMode ack_mode = ERROR_ACK_ALL);
void no_cb_r(ErrorAckMode ack_mode = ERROR_ACK_ALL);
void reset_cb_r(ErrorAckMode ack_mode = ERROR_ACK_ALL);
void reset1_cb_r(ErrorAckMode ack_mode = ERROR_ACK_ALL);
void cont_cb_r(ErrorAckMode ack_mode = ERROR_ACK_ALL);
void cont1_cb_r(ErrorAckMode ack_mode = ERROR_ACK_ALL);
void abort_cb_r(ErrorAckMode ack_mode = ERROR_ACK_ALL);
void ack_cb_r(ErrorAckMode ack_mode = ERROR_ACK_ALL);
void clear_cb_r();

void stack_traceback_cb_r();	/* Intended for customer/users. */


void blank_display();
void display_blank_msg();
void display_msg(char *message);
void display_errorlog();
void edit_file(char *filename);

typedef struct {
   XtIntervalId id;
   XtAppContext app;
   Widget shell_id;
} TimeOutClientData;

void check_for_errors(XtPointer server, int* sid, XtInputId* id);
void state_notification_proc(XtPointer, int *sid, XtInputId*);

void enVision_print_utility ( Widget parent, Window window_to_print, char* program );
void help_ontool();
void help_index();
void help_version();
void manage_indicatorDialog();
void manage_levelDialog();
void manage_FileSelectionDialog(Widget w);
void SetIconTitle(Widget w, char *prog_name, int tcid_number, int test_number);
void saveFileSelectionBox_callback(Widget, XtPointer, XtPointer);
void fold_file(char *);
void reset_tool_cursor();
void set_watch_cursor();
void set_message_icon(const char *error);

void display_saved_errorlog();
void display_current_error();

int  expand_message(char *errorlog, int from, int to);
void expand_all(char *errorlog);
void contract_message(int from, int to);
void contract_all();

void goto_previous_error(char *, char *, int, int);
void goto_next_error(char *, char *, int, int);

void get_error_time();
void print_tpad(void *, char *);

//temporarily put these two here, final version should be in util
const char *error_svnprintf(char s[], const char *format, char fill, int len, ...);
const char *error_strrstr(const char *src, const char *pat);

void set_wait_timeout(XtPointer, XtIntervalId *);
int check_abort_event_or_timeout(int* timeout);

// sbadalya 142915 02-06-2015
void updateEditMenuItems();

#endif

