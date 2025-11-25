/*M*
//
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of a license agreement or
//  nondisclosure agreement with Intel Corporation and may not be copied
//  or disclosed except in accordance with the terms of that agreement.
//        Copyright (c) 1999-2000 Intel Corporation. All Rights Reserved.
//
//  Purpose: Declarations of the required functions
//   
*M*/


/***********************************************************/
/* Only copy the function prototype of all the             */
/* functions you want from the release include files       */
/***********************************************************/
#ifdef __USERLIST__
    NSPAPI(void, nspcFftNip, (const SCplx *inSamps, SCplx *outSamps, int order, int flags))
    NSPAPI(NSPStatus, nspGetErrStatus, (void))
    NSPAPI(SCplx*, nspcMalloc, (int length))
    NSPAPI(const NSPLibVersion *, nspGetLibVersion, (void))
    NSPAPI(void, nspFree, (void* ptr))
    NSPAPI(void,nspcToneInit,(float  rfreq, float  phase, float mag, NSPCToneState* statePtr))
    NSPAPI(void,nspcbTone,(NSPCToneState* statePtr, SCplx*  samps, int sampsLen))
    NSPAPI(float,  nspcNorm,(const SCplx *srcA, const SCplx *srcB, int n, int flag))
    NSPAPI(void,nspcFft,     (SCplx  *samps, int order, int flags))
#endif /* __USERLIST__ */
