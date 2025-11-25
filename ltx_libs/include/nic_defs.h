// nic_defs.h -- Structures and defines for the NIC subsystem.
//
// Revision History:
//    1-Aug-94      dano     Added DEBUG_ARGS_SIZE.
//    9-May-94      dano     Added dnif to logDest enumeration.
//    1-Apr-94      dano     Created.

#ifndef NIC_DEFS_H
#define NIC_DEFS_H

#define MAX_LOG_FILE_SIZE 40000
typedef enum { debugOnly, fileAndDebug, fileCritical, dnif } logDest; // Destination type for debug messages.

typedef enum { msg_relay, msg_cmd, msg_data } sendOp;

#define DEBUG_ARGS_SIZE 255
#endif // NIC_DEFS_H
