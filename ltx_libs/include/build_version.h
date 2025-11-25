/* build_version.h
 *
 * Prototype headers for functions created by:
 *      dev_tools/buildInfo.ksh
 *
 * Revision History
 *
 *  20-Oct-94  wendy Added version.h because it is still used by buildInfo.ksh
 *                   and needs to be in the inc list for the sub systems.
 *  20-Sep-94  swt   Added CopyrightInfo and dateBuildInfo
 *  12-Sep-94  swt   Created
 *
 */

#include "include/version.h" 

TEXT *buildVersion(void);
TEXT *buildInfo(void);
TEXT *buildOS(void);
TEXT *buildArch(void);
TEXT *shortBuildInfo(void);
TEXT *dateBuildInfo(void);
