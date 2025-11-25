/*
 *  include/tc_opcodes.h   --  Global Driver Opcodes and Flags.
 *
 *      Needs "include/global_opcodes.h"
 */

/* Opcodes:
 */       
#define TC_GLB_EOAP                  TM_EOAP
#define TC_GLB_SEND_ALL             (TM_MAX_GLOBAL_OP +  1)
#define TC_GLB_TM_LIST              (TM_MAX_GLOBAL_OP +  2)
#define TC_GLB_TM_ID_LST            (TM_MAX_GLOBAL_OP +  3)
#define TC_GLB_TM_SET               (TM_MAX_GLOBAL_OP +  4)
#define TC_GLB_TM_ID_SET            (TM_MAX_GLOBAL_OP +  5)
#define TC_GLB_APK_PKT              (TM_MAX_GLOBAL_OP +  6)
#define TC_GLB_ARRAY_PKT            (TM_MAX_GLOBAL_OP +  7)
#define TC_GLB_LIST_PKT             (TM_MAX_GLOBAL_OP +  8)
#define TC_GLB_SET_PKT              (TM_MAX_GLOBAL_OP +  9)
#define TC_GLB_STR_PKT              (TM_MAX_GLOBAL_OP + 10)
#define TC_GLB_SEND_COOK            (TM_MAX_GLOBAL_OP + 11)
#define TC_GLB_SEND_CK_WAIT         (TM_MAX_GLOBAL_OP + 12)
#define TC_GLB_PM_WAIT              (TM_MAX_GLOBAL_OP + 13)
#define TC_GLB_TM_LST_VAL           (TM_MAX_GLOBAL_OP + 14)
#define TC_GLB_TMID_LST_VAL         (TM_MAX_GLOBAL_OP + 15)
#define TC_GLB_TM_SET_VAL           (TM_MAX_GLOBAL_OP + 16)
#define TC_GLB_TMID_SET_VAL         (TM_MAX_GLOBAL_OP + 17)
#define TC_GLB_IDEE_SET             (TM_MAX_GLOBAL_OP + 18)
#define TC_GLB_IDEE_READ            (TM_MAX_GLOBAL_OP + 19)
#define TC_GLB_MAX_OP               (TM_MAX_GLOBAL_OP + 19)



/* Constants used for ID EEPROM action packets:
 */
#define IDEE_SWAPBLK                1
#define IDEE_SKT_ADPTR              2
#define IDEE_TH                     3
#define IDEE_CRATE                  4
#define IDEE_STRING                 5
#define IDEE_SAP_STR                6
#define IDEE_VALUE                  7

#define IDEE_DONE                   8
#define IDEE_ID                     9
#define IDEE_REV                   10
#define IDEE_VAR                   11
#define IDEE_SNUM                  12
#define IDEE_USER_ID               13
#define IDEE_USER_REV              14
#define IDEE_USER_VAR              15

