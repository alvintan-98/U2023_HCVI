
/*
**   C S C o n v o l u t i o n . h
*/


/*============================================================================*
 |                                                                            |
 |  Copyright (C) 2005, Credence Systems Corporation                          |
 |  7899 Lexington, Suite 104                                                 |
 |  Colorado Springs, CO 80920                                                |
 |                                                                            |
 |  All rights reserved. The source code contained in this file is a          |
 |  proprietary trade secret of Credence. No part of this program may be      |
 |  copied, transmitted, or duplicated by any means without prior written     |
 |  approval of Credence.                                                     |
 |                                                                            |
 *============================================================================*/


# ifndef CSConvolution_H
# define CSConvolution_H


#include "RFToolsLibrary.h" // Place before all other Credence header files!
#include "CSTypes.h"



/*
** The CSConvolution class provides functions that perform convolution of an
** input signal with an impulse response. Some functions work on floats
** (CSFloat32) while other functions work on doubles (CSFloat64). All functions
** are static, so there is no need (or ability) to create a CSConvolution
** object. Description of convolution is beyond the scope of this comment.
** Chapters 5 and 6 of Steven W. Smith's "The Scientist and Engineer's Guide to
** Digital Signal Processing" (http://www.dspguide.com/) are execllent
** resources for those seeking a more complete understanding of convolution.
*/

class RFTOOLS_LINKSPEC CSConvolution
{

//   C o n s t r u c t o r s

private:

    /*
    ** The constructor is private. This prevents any objects of this type from
    ** being constructed. All (both) of the methods are static, and an object
    ** does not need to be created.
    */

    CSConvolution( )
    {
    }



//   D e s t r u c t o r

public:

    /*
    ** Even though no objects of this type will ever be constructed (and
    ** therefore the DEstructor will never be called), we have a public
    ** destructor anyway. It should never be called, but even it it is, it
    ** won't hurt anything.
    */

    ~CSConvolution( )
    {
    }



//   P u b l i c   S t a t i c   F u n c t i o n s

public:

    /*
    ** This static function convolves a signal with an impulse response.
    **
    ** This function takes two arrays of floats as inputs. The first array is
    ** the signal being convolved. The second array is the impulse response.
    ** The user must also specify the size of each of these two arrays.
    **
    ** The impulse response (array of floats) will typically be a filter. Other
    ** common terms for the impulse response are "convolution kernel", "filter
    ** kernel", "kernel",and "point spread function".
    **
    ** The signal being convolved (array of floats) will typically be a time
    ** domain. The signal may at times be a frequency domain.
    **
    ** This function returns an array of floats as output. The array returned
    ** will be the signal convolved with the impulse response. The size of the
    ** output array will be the combined sizes of the two input arrays minus
    ** one. Since the caller knows the size of the two input arrays, it is left
    ** as an exercise for the caller to "know" the size of the output array
    ** ( |signal| + |impulse response| - 1 ).
    **
    ** The array returned by this function is owned by, and must be deleted by
    ** the caller.
    **
    ** Note: The math involved in convolving the signal with the impulse
    **       response will work the same if the signal and impulse response are
    **       reversed. The choice of having the signal as the first parameter
    **       and the impulse response as the second parameter is purely
    **       arbitrary and the caller can pass these in either order with no
    **       difference in output values or speed.
    */

    static CSFloat32* Convolve
    (
        const CSFloat32* signal,
              CSUInt32   signalSize,
        const CSFloat32* impulseResponse,
              CSUInt32   impulseResponseSize
    ) ;



    /*
    ** This static function convolves a signal with an impulse response.
    **
    ** This function takes two arrays of doubles as inputs. The first array is
    ** the signal being convolved. The second array is the impulse response.
    ** The user must also specify the size of each of these two arrays.
    **
    ** The impulse response (array of doubles) will typically be a filter.
    ** Other common terms for the impulse response are "convolution kernel",
    ** "filter kernel", "kernel",and "point spread function".
    **
    ** The signal being convolved (array of doubles) will typically be a time
    ** domain. The signal may at times be a frequency domain.
    **
    ** This function returns an array of doubles as output. The array returned
    ** will be the signal convolved with the impulse response. The size of the
    ** output array will be the combined sizes of the two input arrays minus
    ** one. Since the caller knows the size of the two input arrays, it is left
    ** as an exercise for the caller to "know" the size of the output array
    ** ( |signal| + |impulse response| - 1 ).
    **
    ** The array returned by this function is owned by, and must be deleted by
    ** the caller.
    **
    ** Note: The math involved in convolving the signal with the impulse
    **       response will work the same if the signal and impulse response are
    **       reversed. The choice of having the signal as the first parameter
    **       and the impulse response as the second parameter is purely
    **       arbitrary and the caller can pass these in either order with no
    **       difference in output values or speed.
    */

    static CSFloat64* Convolve
    (
        const CSFloat64* signal,
              CSUInt32   signalSize,
        const CSFloat64* impulseResponse,
              CSUInt32   impulseResponseSize
    ) ;



    /*
    ** This static function convolves a signal with an impulse response.
    **
    ** This function takes two arrays of floats as inputs. The first array is
    ** the signal being convolved. The second array is the impulse response.
    ** The user must also specify the size of each of these two arrays.
    **
    ** The impulse response (array of floats) will typically be a filter. Other
    ** common terms for the impulse response are "convolution kernel", "filter
    ** kernel", "kernel", and "point spread function".
    **
    ** The signal being convolved (array of floats) will typically be a time
    ** domain. The signal may at times be a frequency domain.
    **
    ** This function returns an array of floats as output. The array returned
    ** will be the signal convolved with the impulse response. The convolution
    ** being returned will not have any "ring" in it. It will only contain
    ** convolution points where the impulse response is fully immersed in the
    ** signal. The size of the output array will be the size of the signal
    ** minus the size of the impulse response plus one. Since the caller knows
    ** the size of the two input arrays, it is left as an exercise for the
    ** caller to "know" the size of the output array ( |signal| - |impulse
    ** response| + 1 ). 
    **
    ** The array returned by this function is owned by, and must be deleted by
    ** the caller.
    **
    ** Note: The math involved in convolving the signal with the impulse
    **       response will work the same if the signal and impulse response are
    **       reversed. The choice of having the signal as the first parameter
    **       and the impulse response as the second parameter is purely
    **       arbitrary and the caller can pass these in either order with no
    **       difference in output values or speed.
    */

    static CSFloat32* Convolve_noRing
    (
        const CSFloat32* signal,
              CSUInt32   signalSize,
        const CSFloat32* impulseResponse,
              CSUInt32   impulseResponseSize
    ) ;



    /*
    ** This static function convolves a signal with an impulse response.
    **
    ** This function takes two arrays of doubles as inputs. The first array is
    ** the signal being convolved. The second array is the impulse response.
    ** The user must also specify the size of each of these two arrays.
    **
    ** The impulse response (array of doubles) will typically be a filter.
    ** Other common terms for the impulse response are "convolution kernel",
    ** "filter kernel", "kernel", and "point spread function".
    **
    ** The signal being convolved (array of doubles) will typically be a time
    ** domain. The signal may at times be a frequency domain.
    **
    ** This function returns an array of doubles as output. The array returned
    ** will be the signal convolved with the impulse response. The convolution
    ** being returned will not have any "ring" in it. It will only contain
    ** convolution points where the impulse response is fully immersed in the
    ** signal. The size of the output array will be the size of the signal
    ** minus the size of the impulse response plus one. Since the caller knows
    ** the size of the two input arrays, it is left as an exercise for the
    ** caller to "know" the size of the output array ( |signal| - |impulse
    ** response| + 1 ). 
    **
    ** The array returned by this function is owned by, and must be deleted by
    ** the caller.
    **
    ** Note: The math involved in convolving the signal with the impulse
    **       response will work the same if the signal and impulse response are
    **       reversed. The choice of having the signal as the first parameter
    **       and the impulse response as the second parameter is purely
    **       arbitrary and the caller can pass these in either order with no
    **       difference in output values or speed.
    */

    static CSFloat64* Convolve_noRing
    (
        const CSFloat64* signal,
              CSUInt32   signalSize,
        const CSFloat64* impulseResponse,
              CSUInt32   impulseResponseSize
    ) ;

} ; // end CSConvolution


# endif // CSConvolution_H

