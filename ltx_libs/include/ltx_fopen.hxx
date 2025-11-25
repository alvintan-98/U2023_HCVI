//
// Revision History
// ~~~~~~~~~~~~~~~~
// 06-06-94    alski    D-Day's 50th and created.
//

#ifndef _LTX_FOPEN_HXX_
#define _LTX_FOPEN_HXX_

#include <pwd.h>
#include "include/sts.hxx"

extern FILE *ltx_fopen(TEXT *szFilePath, const char *szMode, STS &sts);
extern TEXT *ltx_getHomeDir (passwd& password);

#endif // _LTX_FOPEN_HXX_
