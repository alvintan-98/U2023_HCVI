#ifndef cgemGUIid_h_included
#define cgemGUIid_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       cgemGUIid.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        6/4/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    ID.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           6/4/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

const int ID_TEXT                       = 10000;
const int ID_LINE                       = 10001;
const int ID_STATIC_COMMSTATE           = 10002;
const int ID_BITMAP_COMMSTATE           = 10003;
const int ID_STATIC_SPOOLSTATE          = 10004;
const int ID_BITMAP_SPOOLSTATE          = 10005;
const int ID_STATIC_CONTROLSTATE        = 10006;
const int ID_BITMAP_CONTROLSTATE        = 10007;
const int ID_STATIC_PROCESSSTATE        = 10008;
const int ID_BITMAP_PROCESSSTATE        = 10009;
const int ID_BUTTON_LINK                = 10010;
const int ID_BUTTON_CONTROL             = 10011;
const int ID_BUTTON_CONTROL_OFFON       = 10012;
const int ID_TEXT_TEXTFROMHOST          = 10013;
const int ID_BUTTON_TEXTACK             = 10014;
const int ID_BUTTON_TEXTCLEAR           = 10015;
const int ID_BITMAP_ARAMSSTATE          = 10016;
const int ID_STATIC_ARAMSSTATE          = 10017;
const int ID_BUTTON_CHANGE_ARAMS_STATE  = 10018;
const int ID_BUTTON_PAUSE_LOG           = 10019;
const int ID_BUTTON_CLEAR_LOG           = 10020;
const int ID_LISTCTRL_LOG               = 10021;

const int ID_TEXT_EQUIPDATE             = 10022;
const int ID_TEXT_EQUIPTIME             = 10023;
const int ID_TEXT_GEMDATETIME           = 10024;
const int ID_BUTTON_GET_DATETIME        = 10025;

const int ID_TEXT_DOWNLOAD_PP           = 10026;
const int ID_BUTTON_DOWNLOAD_PP         = 10027;
const int ID_LISTBOX_PPID               = 10028;
const int ID_BUTTON_NEW_PP              = 10029;
const int ID_BUTTON_EDIT_PP             = 10030;
const int ID_BUTTON_DELETE_PP           = 10031;
const int ID_BUTTON_UPLOAD_PP           = 10032;

const int ID_TEXT_PP_NAME               = 10033;
const int ID_TEXT_PP_CONTENT            = 10034;

const int ID_TEXT_DOWNLOAD_DS           = 10035;
const int ID_BUTTON_DOWNLOAD_DS         = 10036;
const int ID_BUTTON_RESET_DS            = 10037;
const int ID_LISTBOX_DS                 = 10038;
const int ID_BUTTON_UPDATE_DS_DIR       = 10039;
const int ID_BUTTON_DELETE_DS           = 10040;
const int ID_BUTTON_UPLOAD_DS           = 10041;

const int ID_LISTCTRL_VARS              = 10042;
const int ID_RADIOBUTTON_EC             = 10043;
const int ID_RADIOBUTTON_SV             = 10044;
const int ID_RADIOBUTTON_DV             = 10045;
const int ID_RADIOBUTTON_AL             = 10046;
const int ID_RADIOBUTTON_CE             = 10047;
const int ID_BUTTON_UPDATE_VARS         = 10048;

const int ID_LISTBOX_ALARMS             = 10049;
const int ID_BUTTON_CLEAR_ALARM         = 10050;

const int ID_TEXT_MSG                   = 10051;
const int ID_BUTTON_SEND_MSG            = 10052;

const int ID_TEXT_ARAMS_STATE           = 10053;
const int ID_TEXT_ARAMS_TEXT            = 10054;
const int ID_TEXTA_ARAMS_PREV_STATE     = 10055;
const int ID_TEXT_ARAMS_INFO            = 10056;
const int ID_TEXT_SYMPTOMID             = 10057;
const int ID_TEXT_SYMPTOM_TEXT          = 10058;
const int ID_TEXT_DT_ALARM              = 10059;
const int ID_TEXT_DT_ALARM_TEXT         = 10060;
const int ID_TEXT_DT_DATA               = 10061;
const int ID_TEXT_LAST_PD               = 10062;
const int ID_TEXT_PD_TIME               = 10063;
const int ID_TEXT_CYCLE_CNT             = 10064;
const int ID_TEXT_PRD_STATE             = 10065;
const int ID_TEXT_EQP_MODEL             = 10066;
const int ID_TEXT_EQP_SERNUM            = 10067;
const int ID_TEXT_EQP_NAME              = 10068;

const int ID_NOTEBOOK_ARAMS             = 10069;

const int ID_TEXT_ACCUM_RESET           = 10070;
const int ID_TEXT_ARAMS_LAST_CHANGE     = 10071;
const int ID_TEXT_PRD_TIME              = 10072;
const int ID_TEXT_SBY_TIME              = 10073;
const int ID_TEXT_ENG_TIME              = 10074;
const int ID_TEXT_SDT_TIME              = 10075;
const int ID_TEXT_UDT_TIME              = 10076;
const int ID_TEXT_NST_TIME              = 10077;
const int ID_TEXT_DTx100_TIME           = 10078;
const int ID_TEXT_DTx200_TIME           = 10079;
const int ID_TEXT_DTx600_TIME           = 10080;
const int ID_TEXT_UDT5300_TIME          = 10081;
const int ID_TEXT_UDT5400_TIME          = 10082;
const int ID_TEXT_INT_PRD               = 10083;
const int ID_TEXT_DT_EVENTS             = 10084;
const int ID_TEXT_EQP_INT               = 10085;
const int ID_TEXT_TOTAL_FAILURES        = 10086;
const int ID_TEXT_EQP_FAILURES          = 10087;
const int ID_BUTTON_RESET_ACCUM         = 10088;
const int ID_BUTTON_UPDATE_ACCUM        = 10089;

const int ID_LISTCTRL_RAM               = 10090;
const int ID_BUTTON_UPDATE_RAM          = 10091;

const int ID_RB_ENG_INT_DIS             = 10092;
const int ID_RB_ENG_INT_ENA             = 10093;
const int ID_RB_ENG_REC_DIS             = 10094;
const int ID_RB_ENG_REC_ENA             = 10095;
const int ID_RB_PRD_REC_DIS             = 10096;
const int ID_RB_PRD_REC_ENA             = 10097;
const int ID_RB_SBY_REC_DIS             = 10098;
const int ID_RB_SBY_REC_ENA             = 10099;
const int ID_RB_POWERUP_SBY             = 10100;
const int ID_RB_POWERUP_UDT             = 10101;
const int ID_RB_SUBST_SEL_DIS           = 10102;
const int ID_RB_SUBST_SEL_ENA           = 10103;

const int ID_RB_COMM_DIS                = 10104;
const int ID_RB_COMM_ENA                = 10105;
const int ID_RB_CTRL_ONL                = 10106;
const int ID_RB_CTRL_OFF                = 10107;
const int ID_RB_OFFS_EQP_OFF            = 10108;
const int ID_RB_OFFS_ATT_ONL            = 10109;
const int ID_RB_OFFS_HOST_OFF           = 10110;
const int ID_RB_ONS_ONL_REM             = 10111;
const int ID_RB_ONS_ONL_LOC             = 10112;
const int ID_RB_ONFS_EQP_OFF            = 10113;
const int ID_RB_ONFS_HOST_OFF           = 10114;
const int ID_TEXT_ESTAB_COMM            = 10115;
const int ID_TEXT_LIM_DELAY             = 10116;
const int ID_TEXT_POLL_DELAY            = 10117;

const int ID_NOTEBOOK_OPT               = 10118;

const int ID_RB_SPOOL_USE               = 10119;
const int ID_RB_SPOOL_DIS               = 10120;
const int ID_TEXT_MAX_SPOOL_TRANS       = 10121;
const int ID_CHECKBOX_OVR_SPOOL         = 10122;
const int ID_CHECKBOX_WBIT_S6           = 10123;
const int ID_CHECKBOX_ANNO_REP          = 10124;
const int ID_CHECKBOX_WBIT_S5           = 10125;
const int ID_RB_12BYTE                  = 10126;
const int ID_RB_16BYTE                  = 10127;

const int ID_RB_FILELOG_ENA             = 10128;
const int ID_RB_FILELOG_DIS             = 10129;
const int ID_TEXT_MAX_LOG_FILE_SIZE     = 10130;
const int ID_CHECKBOX_OVR_FILE_LOG      = 10131;
const int ID_RB_SCRLOG_ENA              = 10132;
const int ID_RB_SCRLOG_DIS              = 10133;
const int ID_TEXT_MAX_LOG_SCR_LINES     = 10134;
const int ID_CHECKBOX_LOG_SEND_RECEIVE  = 10135;

const int ID_CBO_SUBST_TBL              = 10136;
const int ID_BUTTON_ADD_SUBST_TBL       = 10137;
const int ID_BUTTON_DEL_SUBST_TBL       = 10138;
const int ID_TEXT_SUBST_TBL             = 10139;
const int ID_LISTCTRL_SUBST_TBL_CONTENT = 10140;
const int ID_BUTTON_ADD_ARAMS_SUBST     = 10141;
const int ID_BUTTON_EDIT_ARAMS_SUBST    = 10142;
const int ID_BUTTON_DELETE_ARAMS_SUBST  = 10143;
const int ID_TEXTCTRL_ARAMS_COMMENT     = 10144;
const int ID_CBO_SYMP_TBL               = 10145;
const int ID_BUTTON_ADD_SYMP_TBL        = 10146;
const int ID_BUTTON_DEL_SYMP_TBL        = 10147;
const int ID_TEXT_SYMP_TBL              = 10148;
const int ID_LISTCTRL_SYMP_TBL_CONTENT  = 10149;
const int ID_BUTTON_ADD_ARAMS_SYMP      = 10150;
const int ID_BUTTON_EDIT_ARAMS_SYMP     = 10151;
const int ID_BUTTON_DELETE_ARAMS_SYMP   = 10152;
const int ID_BUTTON_UNSELECT_ARAMS      = 10153;

const int ID_BITMAP_BLUE_LIGHT          = 10154;
const int ID_BITMAP_GREEN_LIGHT         = 10155;
const int ID_BITMAP_GREY_LIGHT          = 10156;
const int ID_BITMAP_LRED_LIGHT          = 10157;
const int ID_BITMAP_RED_LIGHT           = 10158;
const int ID_BITMAP_YELLOW_LIGHT        = 10159;
const int ID_BITMAP_NO_LIGHT            = 10160;

const int ID_PANEL                      = 10161;

const int ID_STATICBITMAP_LOGO          = 10162;
const int ID_LISTCTRL_VERSIONS          = 10163;

const int ID_TEXT_TBL_TYPE              = 10164;
const int ID_TEXT_TBL_ID                = 10165;

const int ID_TEXT_ARAMS_SUBST_CODE      = 10166;
const int ID_TEXT_ARAMS_SUBST_TEXT      = 10167;

const int ID_TEXT_ARAMS_SYMP_ID         = 10168;
const int ID_TEXT_ARAMS_SYMP_INDICATOR  = 10169;
const int ID_TEXT_ARAMS_SYMP_TEXT       = 10170;

DECLARE_LOCAL_EVENT_TYPE(wxEVT_TERM_TEXT, -1)
DECLARE_LOCAL_EVENT_TYPE(wxEVT_UPDATE_PP_LIST, -1)
DECLARE_LOCAL_EVENT_TYPE(wxEVT_UPDATE_DS_LIST, -1)

DECLARE_LOCAL_EVENT_TYPE(wxEVT_LOG_INFO, -1)
DECLARE_LOCAL_EVENT_TYPE(wxEVT_LOG_WARN, -1)
DECLARE_LOCAL_EVENT_TYPE(wxEVT_LOG_ERRR, -1)

#endif // #ifndef cgemGUIid_h_included
