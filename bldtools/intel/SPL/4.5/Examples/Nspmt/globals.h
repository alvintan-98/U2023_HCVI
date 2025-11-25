
/*
//
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of a license agreement or
//  nondisclosure agreement with Intel Corporation and may not be copied
//  or disclosed except in accordance with the terms of that agreement.
//        Copyright (c) 1998-2000 Intel Corporation. All Rights Reserved.
//
//  VSS
//    $Workfile:: Globals.h                              $
//    $Revision:: 17                                     $
//    $Modtime:: 14.06.98 15:51           $ $Nokeywords: $
//
//
*/


#ifndef __GLOBALS_H__
#define __GLOBALS_H__


#include "StdAfx.h"
#ifndef __AFXWIN_H__
#include "AfxWin.h"
#endif
#ifndef __TESTOBJ_H__
#include "TestObj.h"
#endif



UINT WorkThread(LPVOID param);


void TestFunc(float* src,float* dst,int len);
UINT tstThreadFunc(LPVOID param);

UINT zDftThreadFunc(LPVOID param);
UINT cDftThreadFunc(LPVOID param);
UINT vDftThreadFunc(LPVOID param);

UINT sbAdd3ThreadFunc(LPVOID param);
UINT cbAdd3ThreadFunc(LPVOID param);
UINT dbAdd3ThreadFunc(LPVOID param);
UINT zbAdd3ThreadFunc(LPVOID param);

UINT zFftThreadFunc(LPVOID param);
UINT cFftThreadFunc(LPVOID param);
UINT vFftThreadFunc(LPVOID param);

UINT zrFftThreadFunc(LPVOID param);
UINT crFftThreadFunc(LPVOID param);
UINT vrFftThreadFunc(LPVOID param);

UINT zFftNipThreadFunc(LPVOID param);
UINT cFftNipThreadFunc(LPVOID param);
UINT vFftNipThreadFunc(LPVOID param);

UINT zrFftNipThreadFunc(LPVOID param);
UINT crFftNipThreadFunc(LPVOID param);
UINT vrFftNipThreadFunc(LPVOID param);

UINT dRealFftlThreadFunc(LPVOID param);
UINT sRealFftlThreadFunc(LPVOID param);
UINT wRealFftlThreadFunc(LPVOID param);

UINT dRealFftlNipThreadFunc(LPVOID param);
UINT sRealFftlNipThreadFunc(LPVOID param);
UINT wRealFftlNipThreadFunc(LPVOID param);

UINT dCcsFftlThreadFunc(LPVOID param);
UINT sCcsFftlThreadFunc(LPVOID param);
UINT wCcsFftlThreadFunc(LPVOID param);

UINT dCcsFftlNipThreadFunc(LPVOID param);
UINT sCcsFftlNipThreadFunc(LPVOID param);
UINT wCcsFftlNipThreadFunc(LPVOID param);

UINT dRealFftThreadFunc(LPVOID param);
UINT sRealFftThreadFunc(LPVOID param);
UINT wRealFftThreadFunc(LPVOID param);

UINT dRealFftNipThreadFunc(LPVOID param);
UINT sRealFftNipThreadFunc(LPVOID param);
UINT wRealFftNipThreadFunc(LPVOID param);

UINT dCcsFftThreadFunc(LPVOID param);
UINT sCcsFftThreadFunc(LPVOID param);
UINT wCcsFftThreadFunc(LPVOID param);

UINT dCcsFftNipThreadFunc(LPVOID param);
UINT sCcsFftNipThreadFunc(LPVOID param);
UINT wCcsFftNipThreadFunc(LPVOID param);

UINT dReal2FftThreadFunc(LPVOID param);
UINT sReal2FftThreadFunc(LPVOID param);
UINT wReal2FftThreadFunc(LPVOID param);

UINT dReal2FftNipThreadFunc(LPVOID param);
UINT sReal2FftNipThreadFunc(LPVOID param);
UINT wReal2FftNipThreadFunc(LPVOID param);

UINT dCcs2FftThreadFunc(LPVOID param);
UINT sCcs2FftThreadFunc(LPVOID param);
UINT wCcs2FftThreadFunc(LPVOID param);

UINT dCcs2FftNipThreadFunc(LPVOID param);
UINT sCcs2FftNipThreadFunc(LPVOID param);
UINT wCcs2FftNipThreadFunc(LPVOID param);

UINT dDctThreadFunc(LPVOID param);
UINT sDctThreadFunc(LPVOID param);
UINT wDctThreadFunc(LPVOID param);

UINT dFirThreadFunc(LPVOID param);
UINT sFirThreadFunc(LPVOID param);
UINT wFirThreadFunc(LPVOID param);

UINT dWtDecomposeThreadFunc(LPVOID param);
UINT sWtDecomposeThreadFunc(LPVOID param);
UINT wWtDecomposeThreadFunc(LPVOID param);
UINT dWtReconstructThreadFunc(LPVOID param);
UINT sWtReconstructThreadFunc(LPVOID param);
UINT wWtReconstructThreadFunc(LPVOID param);

UINT zConvThreadFunc(LPVOID param);
UINT cConvThreadFunc(LPVOID param);
UINT dConvThreadFunc(LPVOID param);
UINT sConvThreadFunc(LPVOID param);
UINT wConvThreadFunc(LPVOID param);
UINT zdConvThreadFunc(LPVOID param);
UINT dzConvThreadFunc(LPVOID param);
UINT csConvThreadFunc(LPVOID param);
UINT scConvThreadFunc(LPVOID param);

UINT dConv2DThreadFunc(LPVOID param);
UINT sConv2DThreadFunc(LPVOID param);
UINT wConv2DThreadFunc(LPVOID param);

UINT dFilter2DThreadFunc(LPVOID param);
UINT sFilter2DThreadFunc(LPVOID param);
UINT wFilter2DThreadFunc(LPVOID param);


extern long int g_numExceptions;


#endif // __GLOBALS_H__
