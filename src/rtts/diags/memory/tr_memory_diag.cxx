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

/*********************************************************************************/
/*                                                                               */
/*  Program:   tpa_server.cfe and standalone exec_tool for tpat1 diag.           */
/*  Created:   9/8/92                                                            */
/*  Author:    Todd Kemmerling                                                   */
/*  Module:    tr_memory_diag.cxx                                                */
/*                                                                               */
/*  History:                                                                     */
/*  9/8/92     Created as a fast go/nogo memory test rtts.                       */
/*                                                                               */
/*                                                                               */
/*********************************************************************************/

#include <stdio.h>
#include "rtts_stubs.h"
#include "rtus_stubs.h"
#include "memory_test_types.h"

extern int32 tgen_ram_diagnostic( int32 test_type, int32 instance );


int32 tr_memory_diag(tr_tpa_number, int32 memory, int32 test_type, int32 instance) {

  if (memory == TPAT_TGEN) return tgen_ram_diagnostic(test_type, instance);

  return FALSE;
}
