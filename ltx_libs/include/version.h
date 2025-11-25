#ifndef VERSION_H
#define VERSION_H 

/* Version.h - Release, version, and revision information for the 
 *             entire system. 
 * 
 *      The release and version number are the same for all programs. 
 *	The revision text is set to a base-level (blx) for in-house tracking
 *	prior to a release, then set to zero at release time of a new version.
 *	All subsystems with the same release and version number should be
 *	compatible.
 *
 *      A routine in Util will return text for the current release in the
 *      form 'srR.V.R'. The routine is TEXT *sr_text (revision).
 *
 *      Revision History:
 *          12/07/91    SKIP    Added DP_REVISION (ASNI TASK FORCE)
 *          11/06/91    pk      TASK FORCE ANSI (add prototypes), and
 *                              PVI_REVISION
 */ 
 
#include "include/ltx_std.h"
 
/* System wide information */

#define RELEASE_NO  10
#define VERSION_NO  2

/* Shell should always be the same as the highest revision.
 *
 *	XXX_REVISION is treated as text, so must be quoted.
 */
#define LSH_REVISION        "0.v1"

/* Network Programs */

#define EDITOR_REVISION     LSH_REVISION
#define BROWSER_REVISION    LSH_REVISION
#define DCP_REVISION        LSH_REVISION
#define NCP_REVISION        LSH_REVISION
#define TCM_REVISION        LSH_REVISION
#define DLIST_REVISION      LSH_REVISION
#define TCP_REVISION        LSH_REVISION
#define MONIT_REVISION      LSH_REVISION
#define PLOT_REVISION       LSH_REVISION

/* Dsp80 Code */
                 
#define DLOG_REVISION       LSH_REVISION
#define DSPIF_REVISION      LSH_REVISION 
#define DEVIF_REVISION      LSH_REVISION 
#define NETVAR_REVISION     LSH_REVISION 
#define NETCMD_REVISION     LSH_REVISION 
#define TCIF_REVISION       LSH_REVISION 
#define DNIF_REVISION       LSH_REVISION
#define MONIT_SVR_REVISION  LSH_REVISION

/* TC */

#define TC_REVISION         LSH_REVISION

/* drivers */

#define AP_REVISION         LSH_REVISION
#define PH_REVISION         LSH_REVISION
#define MS_REVISION         LSH_REVISION
#define DPS_REVISION        LSH_REVISION
#define TMU_REVISION        LSH_REVISION
#define PVI_REVISION        LSH_REVISION
#define PPS_REVISION        LSH_REVISION

/* tools */
                              
#define MINIBUG_REVISION    LSH_REVISION
#define MBUG_REVISION       LSH_REVISION
#define LTXMON_REVISION     LSH_REVISION

#ifdef _LTX_CXX
extern "C" 
    {
#endif

#ifndef EXCLUDE_PROTOTYPES
        /* Place prototypes objects here */
extern    TEXT *build_time;
extern    TEXT *build_path;
extern    TEXT *revision;
extern    WORD version;

#endif /* EXCLUDE_PROTOTYPES */

#ifdef _LTX_CXX
    }
#endif

#endif

