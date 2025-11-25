/******************************************************************************
*
* Copyright (c) 2000, KL GROUP INC.  All Rights Reserved.
* http://www.klgroup.com
*
* This software is the confidential and proprietary information of KL
* Group, Inc. ("Confidential Information").  You shall not disclose such
* Confidential Information and shall use it only in accordance with the
* terms of the license agreement you entered into with KL Group.
*
* KL GROUP MAKES NO REPRESENTATIONS OR WARRANTIES ABOUT THE SUITABILITY
* OF THE SOFTWARE, EITHER EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED
* TO THE IMPLIED WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR
* PURPOSE, OR NON-INFRINGEMENT. KL GROUP SHALL NOT BE LIABLE FOR ANY
* DAMAGES SUFFERED BY LICENSEE AS A RESULT OF USING, MODIFYING OR
* DISTRIBUTING THIS SOFTWARE OR ITS DERIVATIVES.
*
******************************************************************************/

#ifndef __XRT_GRAPH_INV_H
#define __XRT_GRAPH_INV_H

#if defined(XRT_INV_EXP) && defined(NDEBUG)
static char	sccsid_h2[] = "@(#)XrtGraphInv.h	4.2	00/03/21	KL Group Inc.";
#endif

#if defined(__cplusplus)
extern "C" {
#endif

#ifndef _NO_PROTO
extern	Boolean	XrtGenerateCode(Widget, char *, Boolean, char *);
extern	Boolean	XrtSaveGraphToFile(Widget, char *, char *);
extern	Boolean XrtLoadGraphFromFile(Widget, char *, char *);
#else
extern	Boolean	XrtGenerateCode();
extern	Boolean	XrtSaveGraphToFile();
extern	Boolean XrtLoadGraphFromFile();
#endif

#if defined(__cplusplus)
}
#endif

#endif /* __XRT_GRAPH_INV_H */
