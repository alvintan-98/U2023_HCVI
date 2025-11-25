/* glb_sts.h - contains status codes and messages from Global Driver
 */
/*
 *             Copyright 1986, LTX Corporation, Westwood, MA
 */
/* Assumes:
 *
 *  "include/status.h"
 */

#define GLB_BAD_OPCODE      (GLB_STS + 0x0001)
#define GLB_BAD_OPCODE_M    "Invalid Global Opcode (intnl/global driver)"

#define GLB_BAD_TM_LIST     (GLB_STS + 0x0002)
#define GLB_BAD_TM_LIST_M   "Illegal TM List (intnl/global driver)"

#define GLB_NO_TM_LIST      (GLB_STS + 0x0003)
#define GLB_NO_TM_LIST_M    "Missing TM List (intnl/global driver)"

#define GLB_BAD_APK_SIZE    (GLB_STS + 0x0004)
#define GLB_BAD_APK_SIZE_M  "Invalid Action Packet Size (intnl/global driver)"
