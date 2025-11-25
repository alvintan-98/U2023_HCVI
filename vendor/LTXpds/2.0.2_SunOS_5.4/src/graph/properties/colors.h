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

#ifndef __XRT_PP_COLORS_H
#define __XRT_PP_COLORS_H

#if defined(XRT_PP_COLORS) && defined(NDEBUG)
static char	sccsid_h[] = "@(#)colors.h	4.2	00/03/21	KL Group Inc.";
#endif

typedef struct {
	int		 red;
	int		 green;
	int		 blue;
	char	*name;
} XrtColorEntry;

extern int				xrt_num_colors;
#define	UNNAMED_STRING	"(unnamed)"

#ifndef _NO_PROTO
extern Pixel	xrt_pp_string_to_pixel(Widget, char *);
extern char *	xrt_pp_name_to_rgb_string(XrtInventory *, char *);
extern char *	xrt_pp_rgb_string_to_name(XrtInventory *, char *);
extern char **	xrt_pp_create_color_strings();
extern int		xrt_pp_get_color_index(XrtInventory *, XrtColorStruct *,
									   Boolean);
extern void		xrt_pp_init_color_table(XrtInventory *pInventory);
#else
extern Pixel	xrt_pp_string_to_pixel();
extern char *	xrt_pp_name_to_rgb_string();
extern char *	xrt_pp_rgb_string_to_name();
extern char **	xrt_pp_create_color_strings();
extern int		xrt_pp_get_color_index();
extern void		xrt_pp_init_color_table();
#endif

#endif /* __XRT_PP_COLORS_H */
