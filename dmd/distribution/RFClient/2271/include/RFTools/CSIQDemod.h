
# ifndef CSIQDEMOD_H
# define CSIQDEMOD_H

/*============================================================================*
 |                                                                            |
 | Copyright (C) 2001, Credence Systems Corporation                           |
 | 7899 Lexington Drive, Suite 201                                            |
 | Colorado Springs, CO 80920                                                 |
 |                                                                            |
 | All rights reserved. The source code contained in this file is a           |
 | proprietary trade secret of Credence. No part of this program may be       |
 | copied, transmitted, or duplicated by any means without prior written      |
 | approval of Credence.                                                      |
 |                                                                            |
 *============================================================================*/


/*============================================================================*
 | Description: This class IQ demodulates a modulated dignal into I and Q
 |              waveforms.
 |
 *============================================================================*/

#include "RFToolsLibrary.h"     // Place before all other Credence header files!
#include "CSTypes.h"
#include "CSStatus.h"


// Values for the optional parameter rejection_dB for IQDemodDecimBy2:
// Since IQ demodulation is quite often used for various time domain
// measurements (like EVM), 40 dB of mixing image rejection is usually 
// sufficient. 40 dB of image rejection means that the error in the 
// time domain will be less than 0.1 dB.
// The mixing image will always be at least 40 dB smaller than the signal.
// If the result of IQ demodulation will have its spectrum computed,
// then the 80 dB should probably be specified. 
// The FIR filter which is applied for 40 dB rejection takes about half 
// the processing time that the 80 dB rejection filter does.
static const CSUInt32 IQDEMOD_40DB_REJECTION = 0;
static const CSUInt32 IQDEMOD_80DB_REJECTION = 1;
static const CSUInt32 IQDEMOD_MAX_FILTERS = 2;
static const CSUInt32 numTaps80dB=39;

INTERNAL_USE_FILE

class RFTOOLS_LINKSPEC CSIQDemod
{

public:

/*============================================================*
    GetFilterString
 *============================================================*/
    static const CSChar* GetFilterString(
        CSUInt32 filter
    );

/*============================================================*
    IQ demodulate a modulated signal into I and Q waveforms.
    Decimate the output by a factor of 2. The input sample
    rate must be 65 Msps and with a decimation by 2, the 
    sample rate will be 32.5 Msps on the I and Q outputs.
    An FIR filter removes the mixing images. The filter is 
    designed to pass 10 MHz and reject 16 MHz.
 *============================================================*/
    static void DecimateBy2
    (
        const CSFloat32 *pIn,       // [in] pointer to the input array
        CSUInt32 numIn,             // [in] number of points in the input array
        CSFloat32*& pIOut,          // [out] pointer to the I output array
        CSFloat32*& pQOut,          // [out] pointer to the output array
                                    //  these should be the addresses of CSFloat32*'s
                                    //  on return these point to the output data
                                    //  the caller is responsible for cleaning up this memory
        CSUInt32& numOut,           // [out] number of points in the I and Q output arrays
                                    //  this should be the address of a CSUInt32
        CSUInt32 rejection_dB=IQDEMOD_40DB_REJECTION    // [in] optional parameter specifying
                                    //  the amount of image rejection (see note above)
    );

/*============================================================*
    IQ demodulate a modulated signal into I and Q waveforms.
    No decimation is performed. No filtering to remove mixing
    images is performed. The number of output points is the
    same as the number of input points.
 *============================================================*/
    static void NoFilterNoDecimate
    (
        const CSFloat32 *pIn,       // [in] pointer to the input array
        CSUInt32 numIn,             // [in] number of points in the input array
        CSFloat64 inSampleRate_sps, // [in] sample rate of the input array in samples
                                    //  per second
        CSFloat64 carrierFreq_Hz,   // [in] carrier frequency in Hz on which the 
                                    //  modulation exists, this frequency will be converted
                                    //  to DC
        CSFloat32*& pIOut,          // [out] pointer to the I output array
        CSFloat32*& pQOut           // [out] pointer to the output array
                                    //  these should be the addresses of CSFloat32*'s
                                    //  on return these point to the output data
                                    //  the caller is responsible for cleaning up this memory
    );

}; // class CSIQDemod


# endif // CSIQDEMOD_H

