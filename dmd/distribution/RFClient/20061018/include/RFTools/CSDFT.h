
#ifndef CSDFT_H
#define CSDFT_H

 /*======================================================*
  |                                                      |
  | Copyright (C) 2001, Credence Systems Corp.           |
  | 7899 Lexington Drive, Suite 201                      |
  | Colorado Springs, CO 80920                           |
  |                                                      |
  | All rights reserved.                                 |
  | The source code contained in this file is a          |
  | proprietary trade secret of Credence Systems Corp.   |
  | No part of this program may be copied,               |
  | transmitted, or duplicated by any means without      |
  | prior written approval of Credence Systems Corp.     |
  |                                                      |
  *======================================================*/

 /*=======================================================*
  | Purpose:
  |     A set of general purpose, and specific DFTs
  |
  | Description:
  |     Currently, there is a general DFT (forward/reverse),
  |     as well as forward only on real values, and a 
  |     forward real valued input, where the desired
  |     frequency is the samplerate/4
  |
  | Usage:
  |     This is a static class, that is not instantiated.
  |     All routines are static
  |
  *=======================================================*/

#include "RFToolsLibrary.h"     // Place before all other Credence header files!

INTERNAL_USE_FILE

typedef enum {
    DFT_DIRECTION_FORWARD = 1,
    DFT_DIRECTION_INVERSE = 2
} DFTDirection;

class RFTOOLS_LINKSPEC CSDFT
{

public:

/*============================================================*
    This routine performs forward and inverse DFT's on a 
    complex-valued sequence. 
 *============================================================*/
    static void Inline(
        int numPoints,          // [in]  The number of points in the pData array. This need not be a power of 2.
        const float* pData,     // [in]  The input data is complex stored in a float array. The organization is:
		                        //          pData[0]=re[0]
		    		            //          pData[1]=im[0]
		    		            //          pData[2]=re[1]
		    		            //          pData[3]=im[1]
		    		            //          pData[4]=re[2]
		    		            //          pData[5]=im[2], ...
	                            //          The length of the array pointed to by pData should be numPoints*2.
        const float* pWindow,   // [in]  Optional pointer to a windowing function. If pWindow==0 then no window 
	                            //          is applied, otherwise the windowing function is applied to the complex 
	                            //          input data. The length of the array pointed to by pWindow should be numPoints.
	    DFTDirection direction, // [in]  DFT_DIRECTION_FORWARD or DFT_DIRECTION_INVERSE (defined in dft.h)
        double freq,            // [in]  Frequency (Hz) where DFT is to be computed. (For inverse DFT this is the time (sec)).
        double sampleRate,      // [in]  Samples per second of the data in the pData array. (For inverse DFT this is the frequency spacing (Hz)).
	    float& realResult,      // [out] Real part of DFT result
        float& imagResult       // [out] Imaginary part of DFT result
    );

/*============================================================*
    This routine performs a forward DFT on a real-valued sequence. 
 *============================================================*/
    static void RealForwardInline(
        int numPoints,          // [in] The number of points in the pData array. This need not be a power of 2.
        const float* pData,     // [in] Pointer to the input data. The organization is
		                        //         pData[0]=td_value[0]
		                        //         pData[1]=td_value[1]
		                        //         pData[2]=td_value[2], ...
	                            //         The length of the array pointed to by pData should be numPoints.
        const float* pWindow,   // [in] Optional pointer to a windowing function. If pWindow==0 then no window 
	                            //         is applied, otherwise the windowing function is applied to the
	                            //         input data. The length of the array pointed to by pWindow should be numPoints.
	    double freq,            // [in] Frequency (Hz) where DFT is to be computed.
        double sampleRate,      // [in] Samples per second of the data in the pData array.
        float& realResult,      // [out] Real part of DFT result
        float& ImagResult       // [out] Imaginary part of DFT result
    );

/*============================================================*
    This routine performs a forward DFT on a real-valued sequence. 
    The frequency being requested is fs/4, one-quarter the sample rate.
 *============================================================*/
    static void RealForwardFS4Inline(
        int numPoints,      // [in] The number of points in the pData array. This need not be a power of 2.
        const float* pData,       // [in] Pointer to the input data. The organization is
		                    //         pData[0]=td_value[0]
		                    //         pData[1]=td_value[1]
		                    //         pData[2]=td_value[2], ...
	                        //         The length of the array pointed to by pData should be numPoints.
        const float* pWindow,     // [in] Optional pointer to a windowing function. If pWindow==0 then no window 
	                        //         is applied, otherwise the windowing function is applied to the
	                        //         input data. The length of the array pointed to by pWindow should be numPoints.
	    float& realResult, // [out] Real part of DFT result
        float& imagResult  // [out] Imaginary part of DFT result
    );

private:

};

#endif   // ifndef CSDFT_H

