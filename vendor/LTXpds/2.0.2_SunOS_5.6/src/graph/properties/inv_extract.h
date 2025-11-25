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

#ifndef __XRT_INV_EXTRACT_H
#define __XRT_INV_EXTRACT_H

#if defined(XRT_INV_EXTRACT) && defined(NDEBUG)
static char	sccsid_h[] = "@(#)inv_extract.h	4.4	00/03/21	KL Group Inc.";
#endif

#ifndef _NO_PROTO

extern void	xrt_inv_extract_data_handle(Widget, Data *);
extern void	xrt_inv_extract_resource(Widget, XrtTextHandle,
									 XrtInventory *,
									 XrtTextInventory *,
									 XrtInvProp *);
extern void xrt_inv_extract_all(Widget, XrtInventory *);
#else
extern void	xrt_inv_extract_resource();
extern void xrt_inv_extract_all();
#endif

#endif /* __XRT_INV_EXTRACT_H */
