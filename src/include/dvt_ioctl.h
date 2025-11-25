/*

    Copyright (c) 1985 - 1993 LTX Corporation
        ALL RIGHTS RESERVED

This software is protected by the copyright law as an unpublished work.

This software is proprietary, trade secret and confidential information of
LTX Corporation and may be disclosed and used only as authorized in a 
license agreement authorizing and controlling such use and disclosure.

            RESTRICTED RIGHTS LEGEND

Use, duplication or disclosure by the U.S. Government is subject to
restrictions as set forth in subparagraph (c)(1)(ii) of the Rights in
Technical Data and Computer Software clause at DFARS 252.227-7013 or
subparagraphs (c)(1) and (2) of the Commercial Computer Software --
Restricted Rights clause at 48 CFR 52.227-19, as applicable.

             LTX Corporation
             LTX Park @ University Avenue
             Westwood, Massachusetts 02090-2306

Printed in the United States of America


*/
/*
 * "@(#) 11/29/93 8.2 dvt_ioctl.h Trillium";
 */

#include <stdio.h>
#include "sys/types.h"

#ifdef __STDC__         /* Added for C++3.0 compatability */
#define DVTOFFSET               _IOR('a',1,signed int)  /* get offset of memory */
#define DVTSYNCCPU              _IOR('a',2,signed int)  /* sync memory for cpu */
#define DVTSYNCDEV              _IOR('a',3,signed int)  /* sync memory for device */
#define DVTREADMEM              _IOR('a',4,signed int)  /* read from memor */
#define DVTWRITEMEM             _IOR('a',5,signed int)  /* write to memory */
#else
#define	DVTOFFSET		_IOR(a,1,signed int)	/* get offset of memory */
#endif

struct dvt_args {
	off_t offset;
	u_int length;
	caddr_t ptr;
};

