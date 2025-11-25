/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

	Module: /tmp_mnt/net/ausp3/bl8/sar/rtm/s.ev_nfs.cxx

 ***************************************************************************/
#include <stdio.h>
#include <tr_typedefs.h>
#include <ev_nfs.h>

#ifndef LINUX
#include <sys/systeminfo.h>
#endif

/* ********************************************************************** */
/* to get where the NFS mount point of the Apollo system                  */

void EV_NFS_APOLLO ( char *buf, int len, char *append_str) 
{       /* buf is the char buffer in which to put path   */ 
	/* len is the size of buf.                       */
	/* append_str is added to the end of the mount   */

	char *MountPoint = getenv("EV_MOUNT_POINT");
	int cnt;
	if (MountPoint == NULL) { /* not defined by the user, so form our own */
		strcpy(buf,EV_MOUNT_POINT);     
	} else {
		strcpy(buf,MountPoint);
	}
	cnt = strlen(buf);
/* MMC 3/7/94 - replace gethostname with sysinfo */
#ifndef LINUX
	if (sysinfo(SI_HOSTNAME, &(buf[cnt]), (len) - cnt) == -1) { 
#else
	if (gethostname(&(buf[cnt]), (len) - cnt) == -1) { 
#endif
/* MMC */
		EV_ASSERT0(TRUE,"EV_NFS_APOLLO() Failed! cannot get hostname"); 
	} 
	strcpy(&(buf[strlen(buf)]),"_DSP\0"); 
	cnt = strlen(buf);
	EV_ASSERT2(cnt<len,"EV_NFS_APOLLO() Failed! buffer too small (%d < %d)",
		len, cnt);
	if (append_str != (char *) NULL) {	/* something to append */
		strcpy(&(buf[cnt]),append_str); 
		cnt = strlen(buf);
		EV_ASSERT2(cnt<len,"EV_NFS_APOLLO() Failed! buffer too small (%d < %d)",
			len, cnt);
	}
}


