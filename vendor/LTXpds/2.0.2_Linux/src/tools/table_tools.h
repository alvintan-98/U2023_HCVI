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

#ifndef _table_tools_h
#define _table_tools_h

#ifdef TABLE_TOOLS
#ifdef NDEBUG
static char	sccsid_h[] = "@(#)table_tools.h	1.8 00/03/22 KL Group Inc.";
#endif
#endif

#if defined(__cplusplus)
extern "C" {
#endif

#ifdef _NO_PROTO
extern XrtTblCellValues *MtCellValuesAddColumn();
extern XrtTblCellValues *MtCellValuesAddRow();
extern XrtTblCellValues *MtCellValuesDeleteRows();
extern XrtTblCellValues *MtCellValuesDeleteColumns();
extern XrtTblCellValues *MtCellValuesSet();

#else
extern XrtTblCellValues *MtCellValuesAddColumn(XrtTblCellValues *cells,
											   int position, String *values,
											   int num_values);
extern XrtTblCellValues *MtCellValuesAddRow(XrtTblCellValues *cells,
											int position, String *values,
											int num_values);
extern XrtTblCellValues *MtCellValuesDeleteRows(XrtTblCellValues *cells,
												int position, int num_rows);
extern XrtTblCellValues *MtCellValuesDeleteColumns(XrtTblCellValues *cells,
												   int position,
												   int num_columns);
extern XrtTblCellValues *MtCellValuesSet(XrtTblCellValues *destination,
										 XrtTblCellValues *source,
										 int row, int column);
#endif 	/*_NO_PROTO */

#if defined(__cplusplus)
}
#endif

#endif
