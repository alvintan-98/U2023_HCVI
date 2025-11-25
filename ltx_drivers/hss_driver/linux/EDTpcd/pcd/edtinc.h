
#ifndef _EDTINC_H_
#define _EDTINC_H_

/**
 * @file
 * This file includes all necessary EDT headers, so user applications
 * only need to include this one file.
 */

#ifdef __cplusplus

extern "C" {

#endif


/* #ifdef NO_FS*/
#ifdef VXWORKS
#define MAXPATH 32
#else
#define MAXPATH 256
#endif

#include <sys/types.h>
#include <errno.h>
#include <sys/stat.h>
#include <sys/user.h>
#include <limits.h>
#include <unistd.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <pthread.h>
#include <sys/time.h>
#include <signal.h>
#include <linux/ioctl.h>
#include <stdio.h>


#include "libedt.h"

#ifdef P53B
#include "p53b.h"
#include "p53bio.h"
#ifdef _KERNEL
#include "p53b_reg.h"
#endif
#endif


#ifdef P16D
#include "p16d.h"
#endif

#ifndef _KERNEL

#include <time.h> 

#include "edt_error.h"

#ifdef PDV
#include "libpdv.h"
#include "libdvu.h"
#include "initcam.h"
#endif /* PDV */

#ifdef PCD
#endif

#ifdef UCD
#include "edtusb.h"
#endif


#endif /* _KERNEL */



#ifdef __cplusplus

}

#endif

#endif /* _EDTINC_H */

