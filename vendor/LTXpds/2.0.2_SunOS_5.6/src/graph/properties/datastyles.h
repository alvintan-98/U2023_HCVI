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

#ifndef __XRT_PP_DATASTYLES_H
#define __XRT_PP_DATASTYLES_H

#if defined(XRT_PP_DATASTYLES_C) && defined(NDEBUG)
static char	sccsid_h[] = "@(#)datastyles.h	4.2	00/03/21	KL Group Inc.";
#endif

#define XRT_NDEF_DSTYLES	8

#ifndef _NO_PROTO
extern int 				xrt_pp_count_datastyles(XrtDataStyle **);
extern char **			xrt_pp_make_datastyle_labels(XrtInventory *);
extern XrtDataStyle *	xrt_pp_get_nth_dstyle(XrtInventory *, int);
#else
extern int				xrt_pp_count_datastyles();
extern char **			xrt_pp_make_datastyle_labels();
extern XrtDataStyle *	xrt_pp_get_nth_dstyle();
#endif

#endif /* __XRT_PP_DATASTYLES_H */
