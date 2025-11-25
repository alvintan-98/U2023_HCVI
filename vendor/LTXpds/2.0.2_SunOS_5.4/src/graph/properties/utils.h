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

#ifndef __XRT_PP_UTILS_H
#define __XRT_PP_UTILS_H

#if defined(XRT_PP_UTILS) && defined(NDEBUG)
static char	sccsid_h[] = "@(#)utils.h	4.2	00/03/21	KL Group Inc.";
#endif

#ifndef _NO_PROTO
extern char *		xrt_pp_stringlist_to_string(char **);
extern char **		xrt_pp_string_to_stringlist(char *);
extern Boolean		xrt_pp_create_pixmap_from_xpm(XrtInventory *, String *,
												  Pixmap *, Pixmap *);
extern XmString		xrt_pp_stringlist_to_xmstring(char **);
extern char *		xrt_pp_xmstring_to_string(XmString);
#else
extern char *		xrt_pp_stringlist_to_string();
extern char **		xrt_pp_string_to_stringlist();
extern Boolean		xrt_pp_create_pixmap_from_xpm();
extern XmString		xrt_pp_stringlist_to_xmstring();
extern char *		xrt_pp_xmstring_to_string();
#endif

#endif /* __XRT_PP_UTILS_H */
