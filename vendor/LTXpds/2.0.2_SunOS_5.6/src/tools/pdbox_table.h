/******************************************************************************
*
* Copyright (c) 2000, KL GROUP INC.  All Rights Reserved.
* http://www.klgroup.com
*
* This file is provided for demonstration and educational uses only.
* Permission to use, copy, modify and distribute this file for
* any purpose and without fee is hereby granted, provided that the
* above copyright notice and this permission notice appear in all
* copies, and that the name of KL Group not be used in advertising
* or publicity pertaining to this material without the specific,
* prior written permission of an authorized representative of
* KL Group.
*
* KL GROUP MAKES NO REPRESENTATIONS OR WARRANTIES ABOUT THE SUITABILITY
* OF THE SOFTWARE, EITHER EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED
* TO THE IMPLIED WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR
* PURPOSE, OR NON-INFRINGEMENT. KL GROUP SHALL NOT BE LIABLE FOR ANY
* DAMAGES SUFFERED BY USERS AS A RESULT OF USING, MODIFYING OR
* DISTRIBUTING THIS SOFTWARE OR ITS DERIVATIVES.
*
******************************************************************************/

#ifndef _pdbox_table_h
#define _pdbox_table_h

#ifdef PDBOX_TABLE
#ifdef NDEBUG
static char sccsid_h[] = "@(#)pdbox_table.h	4.12	00/03/22	KL Group Inc.";
#endif
#endif

#if defined(__cplusplus)
extern "C" {
#endif

#ifdef _NO_PROTO
extern void MtShowTablePrintDialog();
#else
extern void MtShowTablePrintDialog(Widget widget_to_print, char *default_printer,
								char *default_file,
								Boolean (*row_conversion_func)(),
								Boolean (*column_conversion_func)());
#endif

#if defined(__cplusplus)
}
#endif

#endif

