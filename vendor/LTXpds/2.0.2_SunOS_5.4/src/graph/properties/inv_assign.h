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

#ifndef __XRT_INV_ASSIGN_H
#define __XRT_INV_ASSIGN_H

#if defined(XRT_INV_ASSIGN) && defined(NDEBUG)
static char	sccsid_h[] = "@(#)inv_assign.h	4.4	00/03/21	KL Group Inc.";
#endif

#ifndef _NO_PROTO
extern void	xrt_inv_assign_resource(XrtInventory *, XrtInvProp *, int, XrtTextHandle);
extern void xrt_inv_assign_all(XrtInventory *);
#else
extern void	xrt_inv_assign_resource();
extern void xrt_inv_assign_all();
#endif

#endif /* __XRT_INV_ASSIGN_H */
