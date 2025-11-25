#ifndef __EV_NFS_H
#define __EV_NFS_H

/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

	Module: %P%

	Contains items required to interact specifically with NFS stuff

 ***************************************************************************/

#include <string.h>
#include <primitives.h>

/* the mount point under which NSF partitions are put */
#define EV_MOUNT_POINT	"/net/\0"

/* the node data path under the apollo mount partition */
#define EV_NODE_DATA	"/opt/ltx/sys/node_data/tester/"

/* the Lock file name that exists on the apollo side if */
/* it is OK for envision to attach to the tester */
/*  - If file exists, then it is OK to attach. */
/*  - If cannot find file, then it is not OK to attach */

#define EV_HARDWARE_FILE	"Allow_enVision"

/* ************************************************************************ */
/*   to get where the NFS mount point of the Apollo system                  */

void EV_NFS_APOLLO ( char *buf, int len, char *append_str = NULL);


#endif					/* ifndef __EV_NFS_H */
