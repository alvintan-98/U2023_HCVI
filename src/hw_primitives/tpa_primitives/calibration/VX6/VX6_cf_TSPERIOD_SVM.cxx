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
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1993. All rights reserved.

	Module: cf_TSPERIOD_SVM.cxx

	Created: Uttam Kumar Gupta

	Purpose: Calibration handlers for TSPERIOD_SVM

	Example:

	Performance:

	Bugs:

	Limitations & Side effects:

	Coding and Maintenance Information:

	History:
        02-17-05 ukg Created

 ***************************************************************************/
#include <tr_typedefs.h>
#include <reg_arrays.h>
#include <tester_config.h>
#include <standard_cal.h>
#include <tpa.h>
#include <primitives.h>
#include <reg_exceptions.h>
#include <tpa_context.h>
#include <ev_bft.h>

/* ***************************************************************************** */

int32 wr_cal_TSPERIOD_SVM (reg_names, int32 /*pin*/, tr_float_t value, int32 /*timeset*/)
{
    /* The PeriodOffset of four base periods should always resolve to a binary value of 128 */
    int32 binary_val = ((int32) ((value + (ev_conf.GetPeriodLSB () / 2)) * ev_conf.GetPeriodMulti ())) - 128;
    if (binary_val < 0)
	binary_val = 0;
    return binary_val;
}

/* ***************************************************************************** */

tr_float_t rd_cal_TSPERIOD_SVM (reg_names, int32 /*pin*/, int32 value, int32 /*timeset*/)
{
    return (((tr_float_t) (value + 128)) / ev_conf.GetPeriodMulti());
}

/* ***************************************************************************** */

int32 ld_cal_TSPERIOD_SVM (struct ev_cal_table_t *, int32 , int32 )
{
    return (0);
}
