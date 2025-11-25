/******************************************************************************
*
* Copyright (c) 1998, KL GROUP INC.  All Rights Reserved.
* http://www.klg.com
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

#ifndef _worksheet_h
#define _worksheet_h

#define _WORKSHEET_H

#if defined(_WORKSHEET_C) && defined(NDEBUG)
static char sccsid_h[] = "@(#)worksheet.h	3.7	00/03/22	KL Group Inc.";
#endif

#ifdef _NO_PROTO
extern MenuItem worksheet_menu[];
extern void recalc();
extern int parseSum();
extern void clearSums();
extern String getSumString();

#else
extern MenuItem worksheet_menu[];
extern void recalc(void);
extern int parseSum(String string);
extern void clearSums(void);
extern String getSumString(int index, int column);
#endif

#endif
