#include "include/tm_arch.h"
#include "include/ltx_std.h"
#include  <stdio.h>
__attribute__((weak)) TEXT *copyrightInfo () {
  TEXT *copyrightInfoMsg = (TEXT *) "\n \
                       Copyright (c)  1990-2025\n \
                          LTX Corporation\n \
                        ALL RIGHTS RESERVED\n \
This software is protected by the Copyright law as an unpublished work.\n \
\n \
This software is proprietary, trade secret and confidential information \n \
of LTX Corporation and may be disclosed and used only as authorized in a \n \
license agreement authorizing and controlling such use and disclosure.\n \
\n \
       The information contained herein is subject to change without \n \
       notice, and should not be construed as a commitment by LTX.\n \
\n \
          No part of this material may be reproduced, copied, \n \
          or released without the written permission of LTX.\n \
\n \
                       RESTRICTED RIGHTS LEGEND\n \
Use, duplication or disclosure by the U.S. Government is subject to restrictions as set \n \
forth in subparagraph (c)(1)(ii) of the Rights in Technical Data and Computer Software \n \
clause at DFARS 252.227-7013 or subparagraphs (c)(1) and (2) of the Commercial Computer\n \
Software-Restricted Rights clause at 48 CFR 52.227-19, as applicable.\n \
\n \
                            LTX Corporation\n \
                     LTX Park at University Avenue\n \
                   Westwood, Massachusetts 02090-2306";
  return(copyrightInfoMsg);
}


static TEXT *rev_date = (TEXT *) "Wed Jun 11 03:53:40 +08 2025";
static TEXT *rev_info = (TEXT *) "LATEST ....build.0611";
static TEXT *rev_os = (TEXT *) "Linux";
static TEXT *rev_arch = (TEXT *) "";
static TEXT *full_rev_info = (TEXT *) "\n \
   LTX UNISON SOFTWARE: LATEST ....build.0611\n \
\n \
                BUILD DATE: Wed Jun 11 03:53:40 +08 2025\n \
                  BUILT AS: /vobs/ltx_libs/xclasslib/com/xmsg/xmsg\n \
                BUILD HOST: mypenbld04-al91\n \
                  BUILD OS: Linux\n";


__attribute__((weak)) TEXT *buildInfo () {
  return(full_rev_info);
}

__attribute__((weak)) TEXT *shortBuildInfo () {
  return(rev_info);
}

__attribute__((weak)) TEXT *buildOS () {
  return(rev_os);
}

__attribute__((weak)) TEXT *buildArch () {
  return(rev_arch);
}
