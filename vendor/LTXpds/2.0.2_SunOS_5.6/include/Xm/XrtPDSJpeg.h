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

/** \file XrtPDSJpeg.h
 * Functions to read and write JPEG files.
 * \version 2.6
 * \date 00/03/21
 * \author KL Group Inc.
 *
 * <A HREF="http://www.klgroup.com">http://www.klgroup.com<A>
 */

#ifndef XRTJPEG_H
#define XRTJPEG_H

#if defined(NDEBUG)
static char sccsid_h_XrtPDSJpeg[] = "@(#)XrtPDSJpeg.h	2.6	00/03/21	KL Group Inc.";
#endif

#include "XrtPDSImageObj.h"

/*----------------------------------------------------------------------------
 * Jpeg Image functions
 */

#if defined(__cplusplus)
extern "C" {
#endif


extern Boolean XrtPDSImageCheckJpegName(
#ifndef _NO_PROTO
   String file_name
#endif
);

extern Boolean XrtPDSImageCheckJpegHeader(
#ifndef _NO_PROTO
   char *buffer
#endif
);

extern XrtPDSImage XrtPDSImageCreateFromJpegFile(
#ifndef _NO_PROTO
    Widget w, String file_name
#endif
);

#if !defined(__alpha) && !defined(ultrix)
extern Boolean XrtPDSOutputJpeg(
#ifndef _NO_PROTO
    Widget w, XImage *image, String filename, Boolean color, String msg
#endif
);
#endif

extern XrtPDSImageFuncs *XrtPDSJpegImageUtils;

#if defined(__cplusplus)
}
#endif


#endif /* ifndef XRTJPEG_H */
