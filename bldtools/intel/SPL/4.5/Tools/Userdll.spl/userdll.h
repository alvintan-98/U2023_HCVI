/*M*
//
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of a license agreement or
//  nondisclosure agreement with Intel Corporation and may not be copied
//  or disclosed except in accordance with the terms of that agreement.
//        Copyright (c) 1998-2000 Intel Corporation. All Rights Reserved.
//
//
*M*/


#ifdef __USERNAME__
#define GETNAME(name)   #name
#define GETNAME2(name)  GETNAME(name)

#if defined (WIN32)
#define DLLNAME(px) GETNAME2(CUSTNAME)##GETNAME(px)
#elif defined (linux)
#define DLLNAME(px) "lib"##GETNAME2(CUSTNAME)##GETNAME(px)##".so"
#endif
#endif /* __USERNAME__ */

/***********************************************************/
/* Only copy the function prototype of all the             */
/* functions you want from the release include files       */
/***********************************************************/
#ifdef __USERLIST__
NSPAPI(void,nspvFft,     (WCplx *samps, int order, int flags,
                          int scaleMode, int *scaleFactor))
NSPAPI(void,nspwRealFft, (short *samps, int order, int flags,
                          int scaleMode, int *scaleFactor))
NSPAPI(void,nspcbTone,(NSPCToneState* statePtr, SCplx* samps, int sampsLen))
NSPAPI(void,nspcbZero,   (SCplx  *dst, int n))
NSPAPI(void,nspcToneInit,(float  rfreq, float  phase, float mag,
                          NSPCToneState* statePtr))
NSPAPI(void,nspcFft,     (SCplx  *samps, int order, int flags))
#endif /* __USERLIST__ */
