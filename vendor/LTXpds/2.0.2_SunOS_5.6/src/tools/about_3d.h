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

/*-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-
 *
 *  Include file for the Xrt/3d about dialog.  
 *
 *-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-
*/

#ifndef ABOUT_XRT3D_H
#define ABOUT_XRT3D_H

#ifdef ABOUT_XRT3D
#ifdef NDEBUG
static char sccsid_h[] = "@(#)about_3d.h	4.13 00/03/22 KL Group Inc.";
#endif
#endif

#if defined(__cplusplus)
extern "C" {
#endif

#ifndef _NO_PROTO
void MtShowXrt3dAboutDialog(Widget parent, Xrt3dData *data, Xrt3dType type,
							char *title, char **msg); 
void MtShowXrt3dDefaultAboutDialog(Widget parent);
#else
void MtShowXrt3dAboutDialog();
void MtShowXrt3dDefaultAboutDialog();
#endif

#if defined(__cplusplus)
}
#endif

#endif /* ABOUT_XRT3D_H */
