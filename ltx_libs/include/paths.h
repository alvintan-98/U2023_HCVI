/*
 *  paths.h - include file for path expansion functions in util.
 *
 *  IMPORTANT - see note in the file util/paths.c regarding maintenance of this code!
 *  
 *  Revision History
 *  ----------------
 *  96-09-17    keithm/sherryl SPR 7249/9235 added global_path_not_auto,
 *                  copy_global_path_not_auto, get_canonical_keep_auto_mounts
 *  95-04-10    sherryl Jumpstarted from code supplied by dataVision.
 */

#ifndef _PATHS_H
#define _PATHS_H

typedef struct mntent *MNTENT_PTR;

#include <sys/param.h>  // for definition of MAXPATHLEN

const int CANONICAL_LEN = MAXPATHLEN + 258;  /* hold "node" + ":" + "path" + EOS */
const int FULL_PATH_LEN = MAXPATHLEN + 1;    /* hold "path" + EOS */

/* Currently LTX Synchro software calls only the following three functions directly 
 */

/* Return a pathname in the form in which every node in the network can
 * access.  If the path goes through the automount mechanism then it
 * will not contain the "node:" prefix.  If the automount mechanism is
 * not involved the name may be in the form:
 *    node:/dir1/.../dirN[/leafname]
 * This function can handle names that already include the node name.
 * It is assumed that the automouting works the same for all nodes on
 * the network.  If not, this routine will not work.
 * A pointer to a static buffer containing the pathname is returned.
 * A copy should be made before this function is called again.
 * The buffer size must be CANONICAL_SIZE. (see copy_global_path() for why)
 */
char *canonical_path(char *name);

/* Return the pathname in a form that this CPU can use to actually access
 * the file/directory.  The name may or may not include "node:".
 * A pointer to a static buffer containing the pathname is returned.
 * A copy should be made before this function is called again.
 * The buffer size must be FULL_PATH_SIZE to hold the path name and EOS.
 */
char *full_path_mount(char *name);

/* Return a pathname in the form:
 *    node:/dir1/.../dirN[/leafname]
 * This function can handle names that already include the node name.
 * A pointer to a static buffer containing the pathname is returned.
 * A copy should be made before this function is called again.
 * The buffer size must be CANONICAL_SIZE. (see copy_global_path() for why)
 */
char *node_relative_path(char *name);

char *global_path(char *name);
char *global_path_not_auto(char *name);
int copy_full_path(char *name, char* FullPathName);
int copy_full_path1(char *name, char *FullPathName);
int copy_full_path_mount(char *name, char *FullPathName);
void resolve_tilde(const char *name, char* tildeBuff);
void copy_global_path(char *name, char *GlobalPathName);
void copy_global_path_not_auto(char *name, char *GlobalPathName);
void track_down_nfs_node(char *nfs_path, 
                         char **remote_node, char** remote_path);
void get_canonical_keep_auto_mounts(char *nfs_path, 
                         char** remote_node, char** remote_path);
int track_down_nfs_node_full(char *nfs_path, 
                             char **remote_node, char** remote_path);
char* find_another_local_connection(char *path,
                                    char** ignore_list, int ignore_count);
char* given_node_name(char* path);
const char *name_of_local_node();
int name_has_node(char* name);
char *find_nfs_connection(char *path);
int entry_is_nfs(MNTENT_PTR entry);
char* beyond_host_auto_mount_point(char* in);
char* beyond_auto_mount_point(char* in);
char* auto_host_mount_point(void);
int do_auto_connect(char* node_path, int mount_all);

/* Add nothing after this endif */
#endif 
