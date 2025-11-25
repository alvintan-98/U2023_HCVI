/*  paths.c - translates file names into platform independent full pathnames
 * 
 *      Copyright 1995, LTX Corporation
 *
 *  Note:  This code was originally copied from functions supplied by
 *  Keith McCasland and used in the dataVision software.  There are two
 *  points to make:
 *  1) If you fix a bug here you may want to report it to the dataVision
 *     team, they may want to fix it in their code
 *  2) A bit, but not a whole lot, of work was done on this code to make 
 *     it conform to the style used in the Synchro system.
 *
 *  Due to time constraints no effort was put into trying to document the
 *  individual functions in this code.  A good example of how to use these
 *  routines is in the file src_lib/cex/showpath.cxx .
 */  

/*          
 *  Revision History
 *  ----------------
 *  97-09-03    sherryl SPR 10761 - changes to resolve_tilde, see function
 *                           header for details
 *  96-11-21    sherryl SPR 9484 - copy_full_path_mount: not auto mount point don't try
 *                          to convert to Apollo style
 *  96-11-12    sherryl SPR 9484 - copy_full_path_mount: if on Apollo and 
 *                          name is not found, looks for //node
 *  96-11-01    keithm/sherryl SPR 9484 - changed way auto mounts handled for Apollo.
 *  96-09-17    keithm/sherryl SPR 7249/9235 added global_path_not_auto,
 *                  copy_global_path_not_auto, get_canonical_keep_auto_mounts
 *  96-02-08    dpt     Changed is_valid_map() to deallocate outkey, outval.
 *  96-02-05    dpt     Changed resolve_tilde to handle ~/foo when user is root and also 
 *                      handle ~root/foo to not generate name "//foo". - SPR8081
 *  95-11-02    sherryl SPR 7338 - changed track_down_nfs_node_full() to check on Apollo
 *                          if there is still //, if there is then the remote node
 *                          is taken to be the //<nodename> and remote path is the
 *                          rest of the string.
 *  95-10-03    sherryl/keithm fixed problem with automount point nfs_user on apollos
 *  95-05-11    sherryl/keithm spr 7382, changed entry_is_auto_mount_point to account for
 *                          problems with the bogus local /home automount point eclipsing
 *                          the /home on a remote node where the file truly is
 *  95-05-11    sherryl/keithm Fixed bug in copy_full_path() when Apollo->Apollo but 
 *                          local node not running NFS automounter.
 *                      Changed TRACK_PATHS macro to track_paths variable.
 *  95-05-02    sherryl/keithm Fixed bug in copy_full_path() when Apollo->Apollo but 
 *                          remote node not running NFS automounter.
 *  95-04-10    sherryl Jumpstarted from code supplied by dataVision(keithm).
 */

#include "ltx_trans_path.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#include "include/paths.h"

#include <ctype.h>
#include <pwd.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

#include <sys/socket.h>
#include <netdb.h>

#include <string_view>

#ifdef LINUX_TARGET
#include <net-snmp/net-snmp-config.h>
#endif

/* The following global variable is used to control the printing of debugging msgs
 * For now programs that want to use it should declare it "extern" and set it to 1.
 * When the next release of 5.0 opens up this should be changed, but right now it is
 * too close to the release of 5.0. sherryl 95-05-12
 */
int track_paths = 0;

// The following definition of BOOL_DEFINE removes the following  compiler 
// warning in Solaris 2.3:
// /usr/include/rpcsvc/yp_prot.h:95: warning: abstract declarator used as declaration

#ifdef __GNUC__
#   ifdef __cplusplus
#       ifndef BOOL_DEFINED
            // typedef unsigned int bool;  // this was the offending line in yp_prot.h
#          define	BOOL_DEFINED
#       endif
#   endif
#endif
            
#if !defined(LINUX_TARGET)
#include <sys/param.h>
#include <mtab.h>
#include <rpc/xdr.h>
#include <rpc/auth.h>
#include <rpc/clnt.h>
#include <netinet/in.h>
#endif

#ifdef LINUX_TARGET
#include <mntent.h>
#endif

#include <rpcsvc/yp_prot.h>

  // The definitions in the include file rpcsvc/ypclnt.h does not match what is 
  // expected and documented in Solaris 2.3.  It is possible that this is fixed in
  // 2.4.  If it is, see commented code "//broke at  2.3" in map_connected() below.
    struct our_ypall_callback {
        int (*foreach)(int , char *, int , char *, int , char *);       /* Return non-0 to stop getting
                     *  called */
        char *data;         /* Opaque pointer for use of callback
                     *   function */
    };

static char MountDir[MAXPATHLEN + 1];
static char RemoteNode[256];
static char RemotePath[MAXPATHLEN + 1];
static char accessible_path[MAXPATHLEN + 1];
static int  MountAll;
static int  AnyMounted;
static int keep_tmp_mnt = 0;
static int is_valid_map(char* map_name);  // spr 7335

static char *check_nfs_node(char *path);
static int entry_is_auto_host_mount_point(MNTENT_PTR entry);
static int entry_is_auto_mount_point(MNTENT_PTR entry);
static int map_connected(char* node_path, char* map, char* mount_dir);
static void resolve_shorter_path(char *in, char *out);
static int comprehensive_resolution(char *in, char *out);
static MNTENT_PTR find_auto_hosts_entry(mntent& actual_entry);
static int process_map_entry(int   instatus,
                             char* inkey,
                             int   inkeylen,
                             char* inval,
                             int   invallen,
                             char* indata);

static int node_is_local(char* given_node);

/***************************************************************/
/*-h-  static void unalias_node(char* node)
 */
static void unalias_node(char* node)
{
    /* convert a (possibly) aliased node name to primary name */
        char buf_host[1024];
        int rc, err;
        struct hostent hbuf;
        struct hostent *hostent_ptr;

		rc = gethostbyname_r(node, &hbuf, buf_host, 1024, &hostent_ptr, &err);

        if (0 != rc || NULL == hostent_ptr)
        {
            perror("unalias_node : gethostbyname_r");
        }
        else
        {
	if (hostent_ptr &&
	    hostent_ptr->h_name) {
		strcpy(node,hostent_ptr->h_name);
	    }
	}
}
/***************************************************************/
/*-h-  char *canonical_path(char *name)
 *  see paths.h for description
 */
char *canonical_path(char *name)
{
    char* cp;
    static char  return_name[CANONICAL_LEN]; // see copy_global_path() for size
    cp = full_path_mount(name);
    if (strstr(cp,"//"))
        {
        strcpy(return_name, cp);
        cp = full_path_mount(return_name);
        }

    strcpy (return_name, global_path_not_auto(cp));
    return (return_name);
}

/***************************************************************/
/*-h-  char *full_path_mount(char *name)
 *  see paths.h for description
 */
char *full_path_mount(char *name)
{
    /* returns a pointer to statically stored expansion of name */
    /* leading /tmp_mnt not returned on BSD systems.            */
    /* Does auto mount as required to resolve name.             */
    static char FullPathName[MAXPATHLEN + 1];

    copy_full_path_mount(name, FullPathName);
    return (FullPathName);
}

/***************************************************************/
/*-h-  char *node_relative_path(char *name)
 *  see paths.h for description
 */
char *node_relative_path(char *name)
{
    char* cp;
    static char  return_name[CANONICAL_LEN]; // see copy_global_path() for size
    cp = full_path_mount(name);
    if (strstr(cp,"//"))
        {
        strcpy(return_name, cp);
        cp = full_path_mount(return_name);
        }

    strcpy (return_name, global_path(cp));
    return (return_name);
}


/***************************************************************/
/*-h-  int copy_full_path_mount(char *name, char *FullPathName)
 *
 *
 */
int copy_full_path_mount(char *name, char *FullPathName)
    /* returns 0 if name not found, FullPathName still expanded, */
    /* else returns 1 with FullPathName as fully expanded path.  */
    /* FullPathName MUST point to a string MAXPATHLEN+1 long.    */
    /* Does auto mount as required to resolve name.              */
{


    int found;

    found = copy_full_path(name, FullPathName);
    if (name_has_node(FullPathName)) {
        if (do_auto_connect(name,0)) {
            found = copy_full_path(name, FullPathName);
        }
    }

    if (track_paths) {
        printf("copy_full_path_mount name found: %s, %s\n", found ? "YES" : "NO", FullPathName);
    }


    return found;
}
/***************************************************************/
/*-h-  char *global_path(char *name)
 *
 *
 */
char *global_path(char *name)
{
    /* returns a pointer to statically stored conversion of name. */
    /* converted form is host:path                                */
    /* always succeeds                                            */
    static char FullPathName[CANONICAL_LEN];

    copy_global_path(name, FullPathName);
    return (FullPathName);
}
/***************************************************************/
/*-h-  char *global_path_not_auto(char *name)
 *
 *
 */
char *global_path_not_auto(char *name)
{
    /* returns a pointer to statically stored conversion of name. */
    /* converted form is host:path                                */
    /* always succeeds                                            */
    /* For auto mounts, converted form stays /auto_mount_point/...*/
    static char FullPathName[CANONICAL_LEN];

    copy_global_path_not_auto(name, FullPathName);
    return (FullPathName);
}
/***************************************************************/
/*-h-  void copy_global_path(char *name, char *GlobalPathName)
 *
 *
 */
void copy_global_path(char *name, char *GlobalPathName)
{
    /* stores in GlobalPathName the given "name" as host:path */
    /* always succeeds, garbage names will be returned as     */
    /* localhost:name.                                        */
    /* GlobalPathName MUST point to a string MAXPATHLEN+258 long,  */
    /* MAXPATHLEN for path, 256 for node, 1 for colon, 1 for null. */
    char *node = NULL;
    char* path = NULL;

    track_down_nfs_node(name, &node, &path);
    sprintf (GlobalPathName,"%s:%s",node,path);
}
/***************************************************************/
/*-h-  void copy_global_path_not_auto(char *name, char *GlobalPathName)
 *
 *
 */
void copy_global_path_not_auto(char *name, char *GlobalPathName)
{
    /* stores in GlobalPathName the given "name" as host:path */
    /* always succeeds, garbage names will be returned as     */
    /* localhost:name.                                        */
    /* GlobalPathName MUST point to a string MAXPATHLEN+258 long,  */
    /* MAXPATHLEN for path, 256 for node, 1 for colon, 1 for null. */
    char* node = NULL;
    char* path = NULL;

    get_canonical_keep_auto_mounts(name, &node, &path);
    if (*node)
        sprintf (GlobalPathName,"%s:%s",node,path);
    else
        strcpy (GlobalPathName,path);
}
/******************************************************************************/
/*-h-  void track_down_nfs_node(char *nfs_path,
 *
 *
 */
void track_down_nfs_node(char *nfs_path,
                 char **remote_node, char **remote_path)
/* Given an nfs pathname, returns a pointer to the name */
/* of the node on which file actually resides and a     */
/* pointer to the path on that remote node.             */
/* Always works, even for local files.                  */
/* Also works for directories etc.                      */
/* The routine to convert the other way (find_nfs_connection) */
/* does not always work but after calling this routine, if    */
/* the resulting remote_node:remote_path is passed to         */
/* find_nfs_connection it WILL work.                          */
/* Even works when given a path to a non-existent entity,  */
/* in which case it determines where the entity WOULD go   */
/* if it were to be created (e.g. touched etc.).           */
{
    static char FullNfsPath[CANONICAL_LEN];
	static char* TheNodePart;

	TheNodePart = given_node_name(nfs_path);
	if (!(*TheNodePart)) {
		copy_full_path1(nfs_path, FullNfsPath);
	}
	else
	if (node_is_local(TheNodePart)) {
		copy_full_path1(nfs_path, FullNfsPath);
	}
	else {
		*remote_node = TheNodePart;
		*remote_path = nfs_path + strlen(*remote_node) + 1;
		unalias_node(*remote_node);
		return;
	}
    track_down_nfs_node_full(FullNfsPath, remote_node, remote_path);
}
/******************************************************************************/
/*-h-  void get_canonical_keep_auto_mounts(char *nfs_path,
 *
 *
 */
void get_canonical_keep_auto_mounts(char *nfs_path,
			     char **remote_node, char **remote_path)
/* Given an nfs pathname, returns a pointer to the name */
/* of the node on which file actually resides and a     */
/* pointer to the path on that remote node.				*/
/* This is same as "track_down_nfs_node" EXCEPT that if */
/* path is auto-mounted, returns no node.               */
{
	static char FullNfsPath[MAXPATHLEN + 258] = "";
	static char NoNode[] = "";
	static char* TheNodePart;

	TheNodePart = given_node_name(nfs_path);
	if (!(*TheNodePart)) {
		copy_full_path1(nfs_path, FullNfsPath);
	}
	else {
		*remote_node = TheNodePart;
		*remote_path = nfs_path + strlen(*remote_node) + 1;
		unalias_node(*remote_node);
		return;
	}
	if (beyond_auto_mount_point(FullNfsPath)) {
		*remote_path = FullNfsPath;
		*remote_node = NoNode;
		return;
	}
	track_down_nfs_node_full(FullNfsPath, remote_node, remote_path);
}
/******************************************************************************/
/*-h-  int track_down_nfs_node_full(char *FullNfsPath,
 *
 *
 */
int track_down_nfs_node_full(char *FullNfsPath,
                      char **remote_node, char **remote_path)
{
    char *cp;
    char *cp2;

    if ((cp2 = find_another_local_connection(FullNfsPath,NULL,0)))
        FullNfsPath = cp2;
    cp = check_nfs_node(FullNfsPath);
    if (cp) {
        *remote_node = RemoteNode;
        *remote_path = RemotePath;
        return 1;
    }
    *remote_node = given_node_name(FullNfsPath);
    if (**remote_node) {
        *remote_path = FullNfsPath + strlen(*remote_node) + 1;
		unalias_node(*remote_node);
        return 1;
    }
            *remote_node = const_cast<char *>(name_of_local_node());
            *remote_path = FullNfsPath;
            return 1;
}
/******************************************************************************/
/*-h-  char* find_another_local_connection(char *, char** , int )
 *
 *
 */
char* find_another_local_connection(char *,
                                char** , int )
{
    return NULL;
}
/******************************************************************************/
/*-h-  static char *check_nfs_node(char *path)
 *
 *
 */
static char *check_nfs_node(char *path)
{
/* builds RemoteNode and RemotePath, returns pointer to     */
/* RemoteNode on success else returns NULL.                 */
/* Scans mount table for entries which are a subset or      */
/* exact match of path, using the entry which best fits     */
/* (i.e. the longest matching entry).                       */
/* RemoteNode is (of course) the mounted remote node,       */
/* RemotePath is the given path with the portion that       */
/* matched replaced with the mount directory on the remote. */

    char *cpa;
    char *cpb;
    char *cp;
    int len;
    char remote_dir[MAXPATHLEN + 1] = "";
    int local_dir_len = 0;
    char *path_trail=NULL;

#ifdef LINUX_TARGET

    FILE *fp;
    struct mntent *entry;
    
    if (!(fp = ltxhome_fopen(ETC_MNTTAB, "r")))/* Open /etc/mtab, current mounts */
        return NULL;

    char Buf[1024];
    struct mntent mntBuf;

    entry = getmntent_r(fp, &mntBuf, Buf, 1024);
    while (entry) {
        /* Fetched another entry from /etc/mtab */
        if (entry_is_nfs(entry)) {
            /* entry is an NFS entry */
            len = strlen(entry->mnt_dir);
            if ((strncmp(entry->mnt_dir, path, len) == 0) &&
                (len >= local_dir_len)) {
                cp = path + len;
                if (((*cp) == '/') || !*cp) {
                    /* start of given path matches NFS mount point */
                    /* (better than any previously found)          */
                    path_trail = cp;
                    local_dir_len = len;
                    strcpy(remote_dir, entry->mnt_fsname);
                }
            }
        }
        entry = getmntent_r(fp, &mntBuf, Buf, 1024);
    }
    fclose(fp);

#else

    FILE *fp;
    struct mnttab entry;
    if (!(fp = ltxhome_fopen(MNTTAB, "r")))
        return NULL;

    while (!getmntent(fp, &entry)) {
        /* Fetched another entry from /etc/mnttab */
        if (entry_is_nfs(&entry)) {
            /* entry is an NFS entry */
            len = strlen(entry.mnt_mountp);
            if ((strncmp(entry.mnt_mountp, path, len) == 0) &&
                (len >= local_dir_len)) {
                cp = path + len;
                if (((*cp) == '/') || !*cp) {
                    /* start of given path matches NFS mount point */
                    /* (better than any previously found)          */
                    path_trail = cp;
                    local_dir_len = len;
                    strcpy(remote_dir, entry.mnt_special);
                }
            }
        }
    }
    fclose(fp);

#endif


    if (!local_dir_len)
        return NULL;

    cpa = RemoteNode;
    cpb = remote_dir;
    /* Copy from remote_dir to RemoteNode up to but excluding colon */
    while ((*cpb) && ((*cpb) != ':')) {
        *cpa = *cpb;
        cpa++;
        cpb++;
    }
    *cpa = 0; /* NULL terminate remote node */
    if ((*cpb) == ':') {
        cpb++;
        if ((strcmp(cpb, "/") == 0) && (*path_trail == '/')) {
            strcpy(RemotePath, path_trail);
        }
        else {
            sprintf(RemotePath, "%s%s", cpb, path_trail);
        }
    }
    return RemoteNode;
}
/******************************************************************************/
/*-h-  int entry_is_nfs(MNTENT_PTR entry)
 *
 *
 */
int entry_is_nfs(MNTENT_PTR entry)
{
    return std::string_view(entry->mnt_type ?: "").starts_with("nfs");
}
/******************************************************************************/
/*-h-  static int entry_is_auto_mount_point(MNTENT_PTR entry)
 *
 *
 */
static int entry_is_auto_mount_point(MNTENT_PTR entry)
{
/* Returns true if entry is any kind of auto mount */
	int ret;
	char map_name[1024];
	char* cp;
	char* cp1;
	int len;

	ret = ((strcmp(entry->mnt_type,"ignore")==0) &&
		     strstr(entry->mnt_opts,"map="));
    if (ret && !entry_is_auto_host_mount_point(entry)) {
        cp = strstr(entry->mnt_opts,"map=") + strlen("map=");
        cp1 = strchr(cp,',');
        if (cp1) {
            len = cp1-cp;
            strncpy(map_name,cp,len);
            map_name[len] = 0;
        }
        else {
            strcpy(map_name,cp);
        }
        ret = is_valid_map(map_name);
    }
    return ret;
}


/***************************************************************/
/*-h-  int copy_full_path1(char *name, char *FullPathName)
 *
 *
 */
int copy_full_path1(char *name, char *FullPathName)
{
    /* same as copy_full_path except that leading /tmp_mnt      */
    /* in resulting FullPathName is kept intact on BSD systems. */
    int ret;

    keep_tmp_mnt = 1;
    ret = copy_full_path(name,FullPathName);
    keep_tmp_mnt = 0;
    return ret;
}

/***************************************************************/
/*-h-  static int node_is_local(char* given_node)
 *
 *
 */
static int node_is_local(char* given_node)
{
/* Returns 1 if given node name "given_node" is the primary */
/* name of current node.                                    */
/* Returns 2 if given node name is a secondary (alias) name */
/* for the current node.                                    */
/* Returns 0 if given node name is not the current node.    */

#ifndef MAXALIASES
#define MAXALIASES 35
#endif

  static char other_local_node_names[MAXALIASES][MAXHOSTNAMELEN+1];
  static int num_other_local_node_names = 0;
  static const char *primary_local_node_name = 0;
  int i;

    /* get list of names for current node if first time here */
    if (!primary_local_node_name) {
        primary_local_node_name = name_of_local_node();

        char buf_host[1024];
        int rc, err;
        struct hostent hbuf;
        struct hostent *local_hostent;

		rc = gethostbyname_r(primary_local_node_name, &hbuf, buf_host, 1024, &local_hostent, &err);

        if (0 != rc || NULL == local_hostent)
        {
            perror("node_is_local : gethostbyname_r");
            return 0;
        }

        if (local_hostent && 
            local_hostent->h_aliases) {
            while ( (*local_hostent->h_aliases) &&
                    (num_other_local_node_names < MAXALIASES) ) {
                strcpy (other_local_node_names[num_other_local_node_names],
                        *local_hostent->h_aliases);
                num_other_local_node_names++;
                local_hostent->h_aliases++;
            }
        }
    }
    if (strcmp(given_node,primary_local_node_name)==0) {
        return 1;
    }
    for (i=0; i<num_other_local_node_names; i++) {
        if (strcmp(given_node,other_local_node_names[i])==0) {
            return 2;
        }
    }
    return 0;
}

/***************************************************************/
/*-h-  int copy_full_path(char *name, char *FullPathName)
 *
 *
 */
int copy_full_path(char *name, char *FullPathName)
{
    /* returns 0 if name not found, FullPathName still expanded, */
    /* else returns 1 with FullPathName as fully expanded path.  */
    /* FullPathName MUST point to a string MAXPATHLEN+1 long.    */

    static char tildeBuff[MAXPATHLEN + 1];
    char netname[MAXPATHLEN + 1];
    char nethost[MAXPATHLEN + 1];
    char nethost_resolved[MAXPATHLEN + 1];
    int len;
    int ret;
    char *cp;
    char *cp1;
    char *slash;
    char *TheNodePart;

    *FullPathName = 0;
    *accessible_path = 0;

    if (!(*name)) {
        return 0;
    }

    if (track_paths) {
        printf("copy_full_path called for '%s'\n",name);
    }

    /* Convert to NFS connection if in form host:path */
    TheNodePart = given_node_name(name);
    if (*TheNodePart) {
        /* if (strcmp(TheNodePart, name_of_local_node()) == 0) { */
      if (node_is_local(TheNodePart)) {
            /* Skip LocalNode: portion */
            name += strlen(TheNodePart) + 1;
        }
        else {
            /* Find an existing NFS connection */
            cp1 = find_nfs_connection(name);
            if (cp1) {
                name = cp1;
            }
            else {
                /* No existing NFS connection */
                /* If auto mount of hosts is implemented, */
                /* convert name to that mount point and call ourselves. */
                if (auto_host_mount_point()) {
                    snprintf(nethost, sizeof(nethost), "%s/%s",
                        auto_host_mount_point(),
                        TheNodePart);
                    snprintf(netname, sizeof(netname), "%s/%s",
                        nethost,
                        TheNodePart + strlen(TheNodePart) + 1);
                    if (!realpath(nethost, nethost_resolved)) {
                        *accessible_path = 0;
                        strcpy(FullPathName, name);
                        return 0;
                    }
                    else {
                        return copy_full_path(netname, FullPathName);
                    }
                }
                /* No existing NFS connection */
                /* and auto mount of hosts is not implemented. */
                /* We dont try other auto mounts here, */
                /* return the original given name. */
                *accessible_path = 0;
                strcpy(FullPathName, name);
                return 0;
            }
        }
    }
    else
    if (strncmp(name, "//", 2) == 0) {
            /* looks like an apollo name */
            /* Convert to form host:path and call ourselves which */
            /* will then do code in preceding section which may   */
            /* convert to form /net/host/path and call ourselves  */
            /* again which will fall into code after this section.*/
            cp = name + 2;  /* skip the // */
            if ((slash = strchr(cp, '/'))) {
                len = slash - cp;
                if (len > 1) {
                    strncpy(netname, cp, len);
                    cp += len;
                    cp1 = netname + len;
                    strcpy(cp1, ":");
                    strcat(cp1, cp);
                    ret = copy_full_path(netname, FullPathName);
                    /* If found, return, otherwise return the original name that */
                    /* includes the // */
                    if (ret) {
                        return ret;
                    }
                    else {
                        strcpy(FullPathName, name);
                        return 1;
                    }    

                }
                /* Else three slashes in a row, just fall through */
            }
            else {
                /* Just //node */
                sprintf(netname, "%s:/", cp);
                return copy_full_path(netname, FullPathName);
            }
    }

    /* We are now dealing with a name in a format which   */
    /* open and fopen understand (except for ~).          */

    resolve_tilde(name,tildeBuff);
    cp1 = tildeBuff;

    /* We are now dealing with a name in a format which       */
    /* unix understands (open, fopen, realpath, access, etc.) */

    /* For BSD, remove leading /tmp_mnt so that realpath will */
    /* do the mount if required.                              */
    if (strstr(cp1,"/tmp_mnt") == cp1) {
        cp1 += strlen("/tmp_mnt");
    }

    /* Return realpath of name by calling comprehensive_resolution   */
    /* which will trim the name back until realpath works and then   */
    /* cat back on the trimmed part.                                 */
    ret = comprehensive_resolution(cp1, FullPathName);

    /* For BSD, now remove leading /tmp_mnt from result unless our   */
    /* global flag indicates we want the actual result.              */

    if ( !keep_tmp_mnt && (strstr(FullPathName,"/tmp_mnt") == FullPathName) ) {
        cp = FullPathName + strlen("/tmp_mnt");
        strcpy (FullPathName,cp);
    }
    return ret;
}
/****************************************************************************/
/*-h-  void resolve_tilde(char* name, char* tildeBuff)
 *
 *  97-09-03 sherryl  Note that the following code was sent by Keith McCasland
 *                    who wrote the original code before going to SSI. This
 *                    version takes care of a problem when the network is fouled
 *                    up and cannot find the user's home directory. 
 */
void resolve_tilde(const char *name, char* tildeBuff)
{
	const char *in_name = name;
	unsigned int	   len;
	const char  *slash;
	char   login_name[9];

    char buf_passw[1024];
    int rc;
    struct passwd password;
	struct passwd *pwd;
	static char user_home[MAXPATHLEN + 1] = "";

	/* Fetch user's home directory if we haven't already. */
	if (!*user_home) {
        char buf_passw1[1024];
        int rc;
        struct passwd password1;
        struct passwd *pwd1;

        rc = getpwuid_r(getuid(), &password1, buf_passw1, 1024, &pwd1);

        if (pwd1 == NULL)
        {
            if (rc != 0)
                errno = rc;
        }
        if (pwd1 && pwd1->pw_dir)
            {
            strcpy(user_home, pwd1->pw_dir);
            //call this to cleanup stuff (e.g. close the opened passwd file)
            //endpwent();
            }
	}

	*tildeBuff = '\0';
	if (*name == '~') {
		/* Convert leading ~ info */
		/* handle cases of 1. just ~      */
		/*                 2. ~/...       */
		/*                 3. just ~user  */
		/*                 4. ~user/...   */
		name++;
		slash = strchr(name, '/');
		if (slash == NULL)
			len = strlen(name); /* cases 1 and 3 */
		else
			len = slash - name; /* cases 2 and 4 */
		if (len == 0) {
			if (*user_home)
				strcpy(tildeBuff, user_home);  /* cases 1 and 2 */
			else {
				strcpy(tildeBuff, in_name);
				return; /* Error - unknown user (ME!) */
			}
		}
		else {
			strncpy(login_name, name, len); /* cases 3 and 4 */
			login_name[len] = '\0';
			name += len;
			rc = getpwnam_r(login_name, &password, buf_passw, 1024, &pwd);
			if (pwd && pwd->pw_dir)
                            {
                            strcpy(tildeBuff, pwd->pw_dir);
                            //call this to cleanup stuff (e.g. close the opened passwd file)
                            //endpwent();
                            }
			else
                            {
                            strcpy(tildeBuff, in_name);
                            return; /* Error - unknown user (login_name) */
                            }
		}
	}
	len = strlen(tildeBuff); 
	if (len) {
		if ( (tildeBuff[len-1] == '/') && 
			 (*name == '/') ) {
			name++; /* Don't cat two slashes together */
		}
	} 
	strcat(tildeBuff, name);
}

/****************************************************************************/
/*-h-  static int comprehensive_resolution(char *in, char *out)
 *
 *
 */
static int comprehensive_resolution(char *in, char *out)
{
    char* cp1;
    char* cp2;

    if (track_paths) {
        printf("comprehensive_resolution requested on \"%s\"\n", in);
    }

    /* Discard any leading auto host mount connection which has any */
    /* kind of auto mount connection immediately following, i.e     */
    /* /net/node1/net/node2/blah is just /net/node2/blah            */
    if ((cp1 = beyond_host_auto_mount_point(in))) {
        if ((cp2 = beyond_auto_mount_point(cp1))) {
            return comprehensive_resolution(cp1,out);
        }
    }
    if (!realpath(in, out)) {
        resolve_shorter_path(in, out);
        return 0;
    }
    /* Fix bug where if current working directory is / */
    /* and given path has no leading slash, 2 leading  */
    /* slashes are returned from realpath.             */
    if ((out[0] == '/') && (out[1] == '/')) {
        if (track_paths) {
            printf("comprehensive_resolution for \"%s\", just fixed \"%s\"", in, out);
        }
        realpath(out, accessible_path);
        strcpy(out, accessible_path);
        if (track_paths) {
            printf("to be \"%s\"\n", out);
        }
    } else
        strcpy(accessible_path, out);

    if (track_paths) {
        printf("comprehensive_resolution for \"%s\", returning \"%s\",\n", in, out);
        printf("with accessible_path set to \"%s\"\n", out);
    }

    return 1;
}
/****************************************************************************/
/*-h-  static void resolve_shorter_path(char *in, char *out)
 *
 *
 */
static void resolve_shorter_path(char *in, char *out)
{

    /* THIS ROUTINE ASSUMES realpath HAS BEEN CALLED WITH in AND out */

    char part1[MAXPATHLEN];
    char full_part1[MAXPATHLEN];
    char *part2;
    char *cp;
    char *cp1;
    int i;

    if (track_paths) {
        printf("resolve_shorter_path requested on \"%s\" (out=%s)\n", in, out);
    }
    strcpy(part1, in);
    cp1 = part1;
    cp = part1;
    while ((cp = strchr(cp, '/'))) {
        cp++;
        cp1 = cp;
    }
    /* cp1 now points to string after last slash */
    if (cp1 == part1) {
        /* There is no shorter path to resolve (no slashes), leave out alone */
        /* THIS ROUTINE ASSUMES realpath HAS BEEN CALLED WITH in AND out */
        if (track_paths) {
            printf("resolve_shorter_path for \"%s\", NO SHORTER PATH (no slashes), out is \"%s\"\n", in, out);
        }
        strcpy(part1, out);
        cp1 = part1;
        cp = part1;
        while ((cp = strchr(cp, '/'))) {
            cp++;
            cp1 = cp;
        }
        if (cp1 == part1) {
            if (track_paths) {
                printf("\"%s\" ALSO NO SHORTER PATH (no slashes), returning that,\n", out);
                printf("after accessible_path set to \"%s\"\n", out);
            }
            strcpy(accessible_path, out);
            return;
        }
        else {
            if (track_paths) {
                printf("but \"%s\" had slashes, continuing...\n", out);
            }
        }
    }
    part2 = cp1;
    cp1--;
    /* cp1 now points to last slash */
    *cp1 = 0;
    /* part1 is path up to last slash */
    /* part2 is path after last slash */
    /* answer is expanded part1 followed by slash and part2 */
    if (*part1) {
        comprehensive_resolution(part1, full_part1);
        if (((i = strlen(full_part1))) && (full_part1[i - 1] == '/')) {
            sprintf(out, "%s%s", full_part1, part2);
            if (track_paths) {
                printf("resolve_shorter_path for \"%s\", returning \"%s\" (%s+%s)\n",
                   in, out, full_part1, part2);
            }
        }
        else {
            sprintf(out, "%s/%s", full_part1, part2);
            if (track_paths) {
                printf("resolve_shorter_path for \"%s\", returning \"%s\" (%s+/+%s)\n",
                   in, out, full_part1, part2);
            }
        }
    }
    else {
        sprintf(out, "/%s", part2);
        if (track_paths) {
            printf("resolve_shorter_path for \"%s\", returning \"%s\" (just / + %s),\n",
               in, out, part2);
            printf("after accessible_path set to \"/\"\n");
        }
        strcpy(accessible_path, "/");
    }
}
/****************************************************************************/
/*-h-  char *given_node_name(char *path)
 *
 *
 */
char *given_node_name(char *path)
{
    static char node[257];
    char *colon;

    if (name_has_node(path)) {
        strncpy(node, path, 256);
        node[256] = '\0';
        if ((colon = strchr(node, ':'))) {
            *colon = 0;
        }
        else {
            *node = 0;
        }
    }
    else {
        *node = 0;
    }
    return node;
}
/****************************************************************************/
/*-h-  char *name_of_local_node(void)
 *
 *
 */
const char *name_of_local_node()
{
#if defined(LINUX_TARGET)
    static char name[256];
    static const char *unknown = "unknownhost";
    if (!gethostname (name, 256))
        return(name);
    else
        return(unknown);
#else
    static struct utsname name;

    uname(&name);
    return name.nodename;
#endif
}
/******************************************************************************/
/*-h-  int do_auto_connect(char* node_path, int mount_all)
 *
 *
 */
int do_auto_connect(char* node_path, int mount_all)
{
    MountAll = mount_all;

/* #define TRACK_AUTO_CONNECT */
#ifdef TRACK_AUTO_CONNECT
    printf ("do_auto_connect: node_path \"%s\", mount_all %d\n",
                                node_path, mount_all);
#endif

#ifdef LINUX_TARGET
    FILE *fp;
    char* cp;
    struct mntent *entry;
    
    if (!(fp = ltxhome_fopen(ETC_MNTTAB, "r")))/* Open /etc/mtab, current mounts */
        return 0;

    char Buf[1024];
    struct mntent mntBuf;

    entry = getmntent_r(fp, &mntBuf, Buf, 1024);
    while (entry) {
        if ((strcmp(entry->mnt_type,"ignore")==0)  &&
             (cp = strstr(entry->mnt_opts,"map=")) &&
             !strstr(entry->mnt_opts,"map=-hosts") ) {
                if (map_connected(node_path,cp,entry->mnt_dir)) {
                    if (!MountAll) {
                        fclose(fp);
                        return 1;
                    }
                }
        }
        entry = getmntent_r(fp, &mntBuf, Buf, 1024);
    }
    fclose(fp);
#else
    FILE *fp;
    static struct mnttab entry;
    if (!(fp = ltxhome_fopen(MNTTAB, "r")))
        return 0;

    while (!getmntent(fp, &entry)) {
        if ((strcmp(entry.mnt_fstype,"autofs")==0) &&
            (strcmp(entry.mnt_special,"-hosts")!=0) ) {
                if (map_connected(node_path,entry.mnt_special,
                                            entry.mnt_mountp)) {
                    if (!MountAll) {
                        fclose(fp);
                        return 1;
                    }
                }
        }
    }
    fclose(fp);
#endif

    return 0; /* failed */
}
/******************************************************************************/
/*-h-  char *find_nfs_connection(char *path)
 *
 *
 */
char *find_nfs_connection(char *path)
/* Given a Node:pathname, return a local nfs pathname.    */
/* Returns NULL if there is no known pathname from this   */
/* node to the specified remote file (but could be wrong  */
/* if an automount would connect but the automount is not */
/* a current mount)                                       */
/* */
{
    static char answer[MAXPATHLEN + 1];
    char *cp;
    int len;

#ifdef LINUX_TARGET
    struct mntent *entry;
    FILE *fp;

    if (!(fp = ltxhome_fopen(ETC_MNTTAB, "r")))/* Open /etc/mtab, current mounts */
        return NULL;

    char Buf[1024];
    struct mntent mntBuf;

    entry = getmntent_r(fp, &mntBuf, Buf, 1024);
    while (entry) {
        /* Fetched another entry from /etc/mtab */
        if (entry_is_nfs(entry)) {
            /* entry is an NFS entry */
            len = strlen(entry->mnt_fsname);
            if (strncmp(entry->mnt_fsname, path, len) == 0) {
                /* start of given path matches NFS mounted dir */
                if (entry->mnt_fsname[len-1] == '/')
                    /* top level mounts have trailing /, others don't. */
                    len--;
                cp = path + len;
                if (((*cp) == '/') || !*cp) {
                    /* Next char of given path after matching portion is a slash. */
                    /* This entry has the NFS path */
                    sprintf(answer, "%s%s", entry->mnt_dir, cp);
                    fclose(fp);
                    return answer;
                }
            }
        }
        entry = getmntent_r(fp, &mntBuf, Buf, 1024);
    }
    fclose(fp);
#else
    FILE *fp;
    struct mnttab entry;
    if (!(fp = ltxhome_fopen(MNTTAB, "r")))
        return NULL;

    while (!getmntent(fp, &entry)) {
        /* Fetched another entry from /etc/mnttab */
        if (entry_is_nfs(&entry)) {
            /* entry is an NFS entry */
            len = strlen(entry.mnt_special);
            if (strncmp(entry.mnt_special, path, len) == 0) {
                /* start of given path matches NFS mounted dir */
                if (entry.mnt_special[len-1] == '/')
                    /* top level mounts have trailing /, others don't. */
                    len--;
                cp = path + len;
                if (((*cp) == '/') || !*cp) {
                    /* Next char of given path after matching portion is a slash. */
                    /* This entry has the NFS path */
                    sprintf(answer, "%s%s", entry.mnt_mountp, cp);
                    fclose(fp);
                    return answer;
                }
            }
        }
    }
    fclose(fp);
#endif

    return NULL;
}
/******************************************************************************/
/*-h-  char* auto_host_mount_point(void)
 *
 *
 */
char* auto_host_mount_point(void)
{
    static char answer[256] = "";
    MNTENT_PTR entry;

    if (*answer)
        return answer;

    struct mntent actual_entry;
    entry = find_auto_hosts_entry(actual_entry);
    if (entry) {
        strcpy (answer,entry->mnt_dir);
        return answer;
    }
    return NULL;
    
}
/***************************************************************************/
/*-h-  static MNTENT_PTR find_auto_hosts_entry(void)
 *
 *
 */
static MNTENT_PTR find_auto_hosts_entry(mntent& actual_entry)
{

#ifdef LINUX_TARGET
    struct mntent *entry;
    FILE *fp;

    if (!(fp = ltxhome_fopen(ETC_MNTTAB, "r")))/* Open /etc/mtab, current mounts */
        return NULL;

    char Buf[1024];
    struct mntent mntBuf;

    entry = getmntent_r(fp, &mntBuf, Buf, 1024);
    while (entry) {
        if (entry_is_auto_host_mount_point(entry)) {
                memcpy((char*)&actual_entry,(char*)entry,sizeof(actual_entry));
                fclose(fp);
                return &actual_entry;
        }
        entry = getmntent_r(fp, &mntBuf, Buf, 1024);
    }
    fclose(fp);
#else
    static struct mnttab entry;
    FILE *fp;
    if (!(fp = ltxhome_fopen(MNTTAB, "r")))
        return 0;

    while (!getmntent(fp, &entry)) {
        if (entry_is_auto_host_mount_point(&entry)) {
                fclose(fp);
                return &entry;
        }
    }
    fclose(fp);
#endif
    return NULL;
}
/****************************************************************************/
/*-h-  int name_has_node(char *name)
 *
 *
 */
int name_has_node(char *name)
{
    char *colon;
    char *slash;
    if ((colon = strchr(name, ':'))) {
        if ((slash = strchr(name, '/'))) {
            if ((slash - colon) > 0) {
                return 1;   /* Name has a colon then a
                         * slash, return true */
            }
            else {
                return 0;   /* Name has a slash then a
                         * colon, return false */
            }
        }
        else {
            return 1;   /* Name has a colon and no slash,
                     * return true */
        }
    }
    else {
        return 0;   /* Name has no colon, return false */
    }
}
/***************************************************************************/
/*-h-  char* beyond_auto_mount_point(char* in)
 *
 *  Given an nfs path name in "in", that is a name NOT in node:path
 *  format, returns a pointer which points past any leading auto mount
 *  portion in the given path. For example, If "in" points to
 *  "/user/username/dir1/dir2/file", and /user is an auto mount
 *  point, returns a pointer which skips past the "/user" and the
 *  dir automounted (username), resulting in a pointer to
 *  "/dir1/dir2/file". Returns NULL if given path does not start
 *  with an auto mount point. This routine often used as a YES/NO
 *  check on path starting with an auto mount point. Note that auto
 *  host mounts are handled here same as any other auto mount point.
 *  To check ONLY for auto host mount points, use
 *  "beyond_host_auto_mount_point".
 */
char* beyond_auto_mount_point(char* in)
{
    char* cp;
    int len_auto_mount_point;

#ifdef LINUX_TARGET
    struct mntent *entry;
    
    FILE *fp;

    if (!(fp = ltxhome_fopen(ETC_MNTTAB, "r")))/* Open /etc/mtab, current mounts */
        return NULL;

    char Buf[1024];
    struct mntent mntBuf;

    entry = getmntent_r(fp, &mntBuf, Buf, 1024);
    while (entry) {
        if (entry_is_auto_mount_point(entry)) {
                len_auto_mount_point = strlen(entry->mnt_dir);
                if ((strncmp(in,
                        entry->mnt_dir,
                        len_auto_mount_point)==0) &&
                    (in[len_auto_mount_point] == '/'))
                {
                        cp = in + len_auto_mount_point + 1;
                        while (*cp && (*cp != '/'))
                            cp++; /* skip to next slash */
                        while (*cp && (*cp == '/'))
                            cp++; /* skip to next non-slash */
                        cp--;
                        fclose(fp);
                        return cp;
                }
        }
        entry = getmntent_r(fp, &mntBuf, Buf, 1024);
    }
    fclose(fp);
#else
    FILE *fp;
    static struct mnttab entry;
    if (!(fp = ltxhome_fopen(MNTTAB, "r")))
        return 0;

    while (!getmntent(fp, &entry)) {
        if (entry_is_auto_mount_point(&entry)) {
                len_auto_mount_point = strlen(entry.mnt_mountp);
                if ((strncmp(in,
                        entry.mnt_mountp,
                        len_auto_mount_point)==0) &&
                    (in[len_auto_mount_point] == '/'))
                    {
                        cp = in + len_auto_mount_point + 1;
                        while (*cp && (*cp != '/'))
                            cp++; /* skip to next slash */
                        while (*cp && (*cp == '/'))
                            cp++; /* skip to next non-slash */
                        cp--;
                        fclose(fp);
                        return cp;
                    }
        }
    }
    fclose(fp);
#endif

    return NULL;
}
/**********************************************************************/
/*-h-  char* beyond_host_auto_mount_point(char* in)
 *  Given an nfs path name in "in", that is a name NOT in node:path
 *  format, returns a pointer which points past any leading auto host
 *  mount portion in the given path. For example, If "in" points to
 *  "/net/nodename/dir1/dir2/file", and /net is an auto host mount
 *  point, returns a pointer which skips past the "/net" and the
 *  host automounted (nodename), resulting in a pointer to
 *  "/dir1/dir2/file". Returns NULL if given path does not start
 *  with an auto host mount point. This routine often used as a YES/NO
 *  check on path starting with an auto host mount point. Only checks
 *  for auto host mounts, to check for all flavors of auto mount points,
 *  use "beyond_auto_mount_point".
 */
char* beyond_host_auto_mount_point(char* in)
{
    char* cp;
    int len_auto_mount_point;

#ifdef LINUX_TARGET
    struct mntent *entry;
    FILE *fp;

    if (!(fp = ltxhome_fopen(ETC_MNTTAB, "r")))/* Open /etc/mtab, current mounts */
        return NULL;

    char Buf[1024];
    struct mntent mntBuf;

    entry = getmntent_r(fp, &mntBuf, Buf, 1024);
    while (entry) {
        if (entry_is_auto_host_mount_point(entry)) {
                len_auto_mount_point = strlen(entry->mnt_dir);
                if ((strncmp(in,
                        entry->mnt_dir,
                        len_auto_mount_point)==0) &&
                    (in[len_auto_mount_point] == '/'))
                {
                        cp = in + len_auto_mount_point + 1;
                        while (*cp && (*cp != '/'))
                            cp++; /* skip to next slash */
                        while (*cp && (*cp == '/'))
                            cp++; /* skip to next non-slash */
                        cp--;
                        fclose(fp);
                        return cp;
                }
        }
        entry = getmntent_r(fp, &mntBuf, Buf, 1024);
    }
    fclose(fp);
#else
    static struct mnttab entry;
    FILE *fp;
    if (!(fp = ltxhome_fopen(MNTTAB, "r")))
        return 0;

    while (!getmntent(fp, &entry)) {
        if (entry_is_auto_host_mount_point(&entry)) {
                len_auto_mount_point = strlen(entry.mnt_mountp);
                if ((strncmp(in,
                        entry.mnt_mountp,
                        len_auto_mount_point)==0) &&
                    (in[len_auto_mount_point] == '/'))
                    {
                        cp = in + len_auto_mount_point + 1;
                        while (*cp && (*cp != '/'))
                            cp++; /* skip to next slash */
                        while (*cp && (*cp == '/'))
                            cp++; /* skip to next non-slash */
                        cp--;
                        fclose(fp);
                        return cp;
                    }
        }
    }
    fclose(fp);
#endif

    return NULL;
}
/******************************************************************************/
/*-h-  static int map_connected(char* node_path, char* map, char* mount_dir)
 *
 *
 */
static int map_connected(char* node_path, char* map, char* mount_dir)
{
    char map_name[256];
    char* cp;
    char* domain_name;
    int ret;
//broke at  2.3    struct ypall_callback callback_info;
    struct our_ypall_callback callback_info;
    char Path[MAXPATHLEN + 257];

    map += 4; /* skip "map=" */
    strcpy (map_name,map);
    strcpy (Path,node_path);
    strcpy (MountDir,mount_dir);
    if ((cp=strchr(map_name,','))) {
        *cp = '\0';
    }
#ifdef TRACK_AUTO_CONNECT
    printf ("MAP_CONNECTED: node_path \"%s\", map \"%s\", mount_dir \"%s\"\n",
            Path, map_name, MountDir); 
#endif
    yp_get_default_domain (&domain_name);
    callback_info.foreach = process_map_entry;
    callback_info.data = Path;
    AnyMounted = 0;
//broke at  2.3    ret = yp_all(domain_name, map_name, &callback_info); 
#ifdef LINUX_TARGET
    ret = yp_all(domain_name, map_name, (struct ypall_callback*)&callback_info); 
#else
    ret = yp_all(domain_name, map_name, &callback_info); 
#endif
    return (AnyMounted);
}
/******************************************************************************/
/*-h-  static int entry_is_auto_host_mount_point(MNTENT_PTR entry)
 *
 *
 */
static int entry_is_auto_host_mount_point(MNTENT_PTR entry)
{
/* Returns true if entry is a host auto mount */
    return ((strcmp(entry->mnt_type,"ignore")==0) &&
             strstr(entry->mnt_opts,"map=-hosts"));
}
/******************************************************************************/
/*-h-  static int process_map_entry(int   instatus,
 *
 *
 */
static int process_map_entry(int   instatus,
                             char* inkey,
                             int   inkeylen,
                             char* inval,
                             int   invallen,
                             char* indata)
{
    char mounted_path[MAXPATHLEN + 1];
    char try_path[MAXPATHLEN + 1];
    char mykey[1025];
    char mydata[1025];
    char* cp;
    char* cp1;
    int len;

    if (instatus != YP_TRUE) {
        return 0;
    }
    if (inkeylen > 1024)
        inkeylen = 1024;
    strncpy(mykey,inkey,inkeylen);
    mykey[inkeylen] = 0;
    if (invallen > 1024)
        invallen = 1024;
    strncpy(mydata,inval,invallen);
    mydata[invallen] = 0;
    cp = cp1 = mydata;
    while (*cp) {
        if (isspace(*cp))
            cp1 = cp+1;
        cp++;
    }
    if (*cp1) {
        cp = strstr(indata,cp1);
        if (cp == indata) {
            len = strlen(cp1);
            if (cp1[len-1] == '/')
                len--; /* ignore any trailing slash in mount point */
            cp = indata + len;
            if (((*cp) == '/') || !*cp) {
                snprintf(try_path, sizeof(try_path), "%s/%s%s", MountDir, mykey, cp);
                if (copy_full_path(try_path,mounted_path)) {
                    AnyMounted = 1;
                    if (MountAll) {
                        return 0;
                    }
                    return 1;
                }
            }
        }
    }
    return 0;
}

// for spr 7335
/******************************************************************************/
/*-h-  static int is_valid_map(char* map_name)
 *
 *  Returns whether or not the automount name found is actually valid.
 */

static int is_valid_map(char* map_name)
{
  char* domain_name;
  int ret;
  char* outkey = 0;
  char* outval = 0;
  int outkeylen = 0;
  int outvallen = 0;

    yp_get_default_domain (&domain_name);
    ret = yp_first(domain_name, map_name, &outkey,&outkeylen,
                                          &outval, &outvallen);
    if (outkeylen && outkey)
        free(outkey);
    if (outvallen && outval)
        free(outval);
    return (ret != YPERR_MAP);
}

