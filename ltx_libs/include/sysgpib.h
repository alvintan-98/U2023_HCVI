/*
 * include/sysgpib.h
 *
 *      System gpib commands and constants.
 *      Needs include/global_opcodes.h
 */

/* Opcodes */
#define SGP_INIT                (TM_MAX_GLOBAL_OP + 1)
#define SGP_EN_REMOTE           (TM_MAX_GLOBAL_OP + 2)
#define SGP_DIS_REMOTE          (TM_MAX_GLOBAL_OP + 3)
#define SGP_TALK                (TM_MAX_GLOBAL_OP + 4)
#define SGP_TALK_SAP            (TM_MAX_GLOBAL_OP + 5)
#define SGP_LISTEN              (TM_MAX_GLOBAL_OP + 6)
#define SGP_TIMEOUT             (TM_MAX_GLOBAL_OP + 7)
#define SGP_TRIGGER             (TM_MAX_GLOBAL_OP + 8)
#define SGP_DEV_CLR             (TM_MAX_GLOBAL_OP + 9)
#define SGP_SEL_DEV_CLR         (TM_MAX_GLOBAL_OP + 10)
#define SGP_UNT_UNL             (TM_MAX_GLOBAL_OP + 11)
#define SGP_POLL                (TM_MAX_GLOBAL_OP + 12)
#define SGP_SRQ                 (TM_MAX_GLOBAL_OP + 13)
#define SGP_STATUS_PAGE         (TM_MAX_GLOBAL_OP + 14)
#define SGP_TEST                (TM_MAX_GLOBAL_OP + 15)
#define SGP_TALK_STD            (TM_MAX_GLOBAL_OP + 16)
#define SGP_MAX_OPCODE          (TM_MAX_GLOBAL_OP + 16)

             
/* Constants */
#define SEND_NO_END             0
#define SEND_END                1

#define FOR_DEFAULT             0
#define FOR_END                 1
#define FOR_STRING              2
#define FOR_COUNT               3

#define DEV_SINGLE              0
#define DEV_LIST                1
#define DEV_NO_LIST             (DEV_SINGLE)
#define DEV_ALL                 2       /* Get rid of this! */

#define SGP_EOL                 255  /* Indicates the end of a list of devices */
#define MAX_GPIB_DEVICES        31
#define GP_IMMED                0
