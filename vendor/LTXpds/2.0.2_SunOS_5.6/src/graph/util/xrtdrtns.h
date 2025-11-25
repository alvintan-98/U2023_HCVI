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

#ifdef MOTIF
/*-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-
 * 
 *  ANSI & K&R C function prototypes for XrtData utility routines;
 *  these are also defined in XrtGraph.h, and are only provided here
 *	for convenience.
 *
 *-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-
*/
#endif
#ifdef WINDOWS
/*-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-
 * 
 *  ANSI & K&R C function prototypes for XrtData utility routines;
 *  these are also defined in xrtgf.h, and are only provided here
 *	for convenience.
 *
 *-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-
*/
#endif

#if defined( XRT_DATA_RTNS) && defined(NDEBUG)
static char	sccsid_h[] = "@(#)xrtdrtns.h	4.2	00/03/21	KL Group Inc.";
#endif

#ifdef _NO_PROTO
extern int			 	XrtArrDataAppendPts();
extern int				XrtArrDataRemovePts();
extern int           	XrtArrDataShiftPts();
extern XrtDataHandle	XrtDataConcat();
extern XrtDataHandle	XrtDataCopy();
extern XrtDataHandle	XrtDataExtractSet();
extern int			 	XrtDataRemoveSet();
extern int			 	XrtDataSort();
extern XrtDataHandle	XrtDataTranspose();
extern int			 	XrtGenDataAppendPt();
extern int			 	XrtGenDataRemovePt();
extern int           	XrtGenDataShiftPts();
#else
#ifdef WINDOWS
XRTEXP(int)          	XrtArrDataAppendPts(XrtDataHandle, double, XrtFloat *);
XRTEXP(int)			 	XrtArrDataRemovePts(XrtDataHandle, int);
XRTEXP(int)          	XrtArrDataShiftPts(XrtDataHandle, int, int, int);
XRTEXP(int)         	XrtDataAddSets(XrtDataHandle, int, int);
XRTEXP(XrtDataHandle)	XrtDataConcat(XrtDataHandle, XrtDataHandle);
XRTEXP(XrtDataHandle)	XrtDataCopy(XrtDataHandle);
XRTEXP(XrtDataHandle)	XrtDataExtractSet(XrtDataHandle, int);
XRTEXP(int)			 	XrtDataRemoveSet(XrtDataHandle, int);
XRTEXP(int)			 	XrtDataSort(XrtDataHandle);
XRTEXP(XrtDataHandle)	XrtDataTranspose(XrtDataHandle);
XRTEXP(int)			 	XrtGenDataAppendPt(XrtDataHandle, int, double, double);
XRTEXP(int)			 	XrtGenDataRemovePt(XrtDataHandle, int, int);
XRTEXP(int)          	XrtGenDataShiftPts(XrtDataHandle, int, int, int, int);
#endif
#ifdef MOTIF
extern int           	XrtArrDataAppendPts(XrtDataHandle, double, XrtFloat *);
extern int			 	XrtArrDataRemovePts(XrtDataHandle, int);
extern int           	XrtArrDataShiftPts(XrtDataHandle, int, int, int);
extern XrtDataHandle	XrtDataConcat(XrtDataHandle, XrtDataHandle);
extern XrtDataHandle	XrtDataCopy(XrtDataHandle);
extern XrtDataHandle	XrtDataExtractSet(XrtDataHandle, int);
extern int				XrtDataRemoveSet(XrtDataHandle, int);
extern int			 	XrtDataSort(XrtDataHandle);
extern XrtDataHandle	XrtDataTranspose(XrtDataHandle);
extern int			 	XrtGenDataAppendPt(XrtDataHandle, int, double, double);
extern int			 	XrtGenDataRemovePt(XrtDataHandle, int, int);
extern int           	XrtGenDataShiftPts(XrtDataHandle, int, int, int, int);
#endif
#endif
