#ifndef RELEASE_PATH_HXX
#define RELEASE_PATH_HXX

#include <sys/param.h>
#include "include/ltx_std.h"

extern char* DefaultSWReleasePath;              // default is /opt/ltx/ltx_os
extern char DefaultSWReleaseName[MAXNAMELEN];

extern void resolve_release_path();

//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif

