/*COPYRIGHT**
// -------------------------------------------------------------------------
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of the accompanying license
//  agreement or nondisclosure agreement with Intel Corporation and may not
//  be copied or disclosed except in accordance with the terms of that
//  agreement.
//        Copyright (c) 1998-2000 Intel Corporation. All Rights Reserved.
// -------------------------------------------------------------------------
**COPYRIGHT*/

/*
// File    : "_vlzxf.h"
// Author  : Sergej Zheltov
*/

#ifndef __VLZXF_H__
#define __VLZXF_H__

#include "ipl.h"

#ifdef __cplusplus
extern "C" {
#endif  /* __cplusplus      */

void _velzSwap(int *a, int *b);

int  _velzSetPixel(IplImage *img, int x, int y, RGBQUAD *c);
int  _velzGetPixel(IplImage *img, int x, int y, RGBQUAD *c);

int  _velzLine8s(IplImage *img, int x1, int y1, int x2, int y2, RGBQUAD *c);
int  _velzLine4x(IplImage *img, int x1, int y1, int x2, int y2, RGBQUAD *c);

int  _velzGetLine8s(IplImage *img, int x1, int y1, int x2, int y2, RGBQUAD *c);
int  _velzGetLine4x(IplImage *img, int x1, int y1, int x2, int y2, RGBQUAD *c);

int  _velzSetLine8s(IplImage *img, int x1, int y1, int x2, int y2, RGBQUAD *c);
int  _velzSetLine4x(IplImage *img, int x1, int y1, int x2, int y2, RGBQUAD *c);

void _velzScale(RGBQUAD cimg[], double x1, RGBQUAD *cshad, double x2, int N);

int  __inline _velzPointCode(int x, int y, 
                             int xmin, int ymin, int xmax, int ymax);
void _velzLineClip(int *x1, int *y1, int *x2, int *y2, 
                   int xmin, int ymin, int xmax, int ymax);

int  _velzROI2Intersect(IplROI* roi1, IplROI* roi2, IplROI* iroi);
int  _velzROI3Intersect(IplROI* roi1, IplROI* roi2, IplROI* roi3, IplROI* iroi);

int  _velzDetROI(IplImage *ImgA, IplImage *ImgB, IplImage *ImgC, 
                 IplROI *imgsROI);

#ifdef __cplusplus
}       /* extern "C"       */
#endif  /* __cplusplus      */

#endif  /* __VLZXF_H__      */

/* End of file */
