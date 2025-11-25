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

/* File pwrbd_ioctl.h */

/* HISTORY:
    10/23/92 -mpb- Created.
     7/26/93 -mpb- Changed C++ comments to C type.
*/

struct pwrbdioarg {
	pid_t	pid;
	void	*proc_ref;
};

#define PWRBDIOCPUSHSIG _IOW('a',1,u_int)  /* Enable sig */
#define PWRBDIOCPOPSIG _IOW('a',2,u_int)  /* Disable sig */
#define PWRBDIOCCLEANSIG _IOW('a',3,u_int)  /* Empty the queue */
/* Send SIGCONT signal to all process, remove it if it does not exist */
#define PWRBDIOCCKSIG _IOW('a',4,u_int)
