/* info.h  - Contains definitions  of constants used in the "info" command
 *
 */
/*
 *  97-06-25    alam    Added INFO_TEST_MACRO
 *  24-Jun-96   tiru    Added INFO_MODULE enum to INFO_ACTIONS.
 *  12-Aug-91   HCM     Added LTX_BIF_HELP path and changed LTX_TM_HELP,
 *                      LTX_KEYWORD_HELP and LTX_OPERATOR_HELP.
 *  05/08/89    JRH     Added defines for plot worksheet.
 *  03-Oct-88   JTM     Added info actions for digital formats appearing in
 *                      vectors
 *  15-Jun-88   JFS     File created.
 */

#include "include/ltx_names.h"

typedef enum
    {    
    INFO_NULL     = 0,
    INFO_VARIABLE,
    INFO_CONST,
    INFO_BIF,
    INFO_SBIF,
    INFO_PROC,
    INFO_FUNC,
    INFO_PARM,
    INFO_REFPARM,
    INFO_OPERATOR,
    INFO_TM,
    INFO_KEYWORD,              
    INFO_FORMAT,
    INFO_PATTERN,
    INFO_MODULE,
    INFO_TEST_MACRO,
    INFO_METHOD_ARG_MODIFIER,
    INFO_IN_SELECTION
    } INFO_ACTIONS;

#define VAR_DESC_CHOICE 0
#define VAR_EXAM_CHOICE 1
#define VAR_SET_CHOICE  2
#define VAR_ADD_CHOICE  3
#define VAR_DEL_CHOICE  4
                 
#define PAT_GET_PATTERN 0

#define UFP_GET_ROUTINE 0
#define UFP_SHORT_DESC  1
#define UFP_LONG_DESC   2
#define UFP_LIST_LOCALS 3

#define ARRAY_TEXT      0
#define ARRAY_GRAPH     1
#define ARRAY_WORKSHEET 2

typedef enum
    {
    HELP_NULL = 0,
    HELP_FILE,
    HELP_FILE_TEMP,
    HELP_MENU,
    HELP_NO_HELP
    } HELP_ACTIONS;

#define LTX_UFP_HELP_DIR        "/tmp" 

/*LTX_FAST_HELP, LTX_TM_HELP, LTX_KEYWORD_HELP, LTX_OPERATOR_HELP, LTX_BIF_HELP
 *are declared in ltx_names.h*/
