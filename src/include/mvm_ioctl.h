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
 */

#ifdef __STDC__
#define MVM_WRITE               _IOW('v',1,int)   /* Write to the LM/SIG register */
#define MVM_GPCS                _IOW('v',2,signed int)  /* Write to the LM/SIG register */
#else
#define	MVM_WRITE		_IOW(v,1,int)	/* Write to the LM/SIG register */
#define	MVM_GPCS		_IOW(v,2,signed int)	/* Write to the LM/SIG register */
#endif
