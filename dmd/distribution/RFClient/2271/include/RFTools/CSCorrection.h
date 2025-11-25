#ifndef CSCorrection_H
#define CSCorrection_H

/*======================================================================*
 |                                                                      |
 | Copyright (C) 2002, Credence Systems Corp.                           |
 | 7899 Lexington Drive, Suite 201                                      |
 | Colorado Springs, CO 80920                                           |
 |                                                                      |
 | All rights reserved.                                                 |
 | The source code contained in this file is a proprietary trade secret |
 | of Credence Systems Corp. No part of this program may be copied,     |
 | transmitted, or duplicated by any means without prior written        |
 | approval of Credence Systems Corp.                                   |
 |                                                                      |
 *======================================================================*/

#include "RFToolsLibrary.h"     // Place before all other Credence header files!
#include "CSTypes.h"
#include "CSDataTree.h"
#include "CSDefs.h"
#include "CSString.h"
#include "CSTokenizer.h"

INTERNAL_USE_FILE

class CSDataTree;

typedef enum
{
    CSC_CORRECT_DC_OFFSET = 1,
    CSC_CORRECT_GAIN = 2,
    CSC_CORRECT_PHASE = 4,
    CSC_CORRECT_ALL = 7
} CorrectionTypes;


typedef enum
{
    CSC_TO_DUT = 1,
    CSC_FROM_DUT = 2
} CorrectionDirection;



// When we are asked to accept a correction (using SetCorrection)
// we will barf if the difference between any 2 phase points exceeds
// this number of degrees.

static const CSFloat32 maxPhaseDegreesBetweenPoints = 179;




/*======================================================================*
 | General purpose correction
 | 
 |  Overall gain is ALWAYS applied, regardless of the mask
 |  There is no extrapolation outside the valid correction region
 |
 *======================================================================*/
class RFTOOLS_LINKSPEC CSCorrection
{

public:


/*======================================================================*
    Constructor
 *======================================================================*/
    CSCorrection();

/*======================================================================*
    Copy Constructor
 *======================================================================*/
    CSCorrection(const CSCorrection* const cx);

/*======================================================================*
    Destructor
 *======================================================================*/
    ~CSCorrection();



#include "CSCorrectionInl.h"



/*======================================================================*
    Do frequency domain correction with the options specified
    by the correction mask.
    This gracefully ignores all correction flags except CSC_CORRECT_DC_OFFSET.
    The overall gain is applied to all elements.
    Overall gain is ALWAYS applied, regardless of the mask
    If parameter dataIsComplex is true, the input data is complex
    and is arranged real,imag,real,imag,... and both real and imag
    will be corrected.
    If phase correction is requested in the mask, data must be complex
    and an exception is thrown if data is not.
 *======================================================================*/
    void CorrectFD
    (
        CSUInt32   correctMask,     // [in] mask of desired corrections
        CSUInt32   nElements,       // [in] number of elements in the FD vector
        CSFloat32* pFDData,         // [in, out] FD vector to correct (may be complex)
        CSFloat64  startFrequency,  // [in] starting frequency of the input data
        CSFloat64  deltaFrequency,  // [in] delta frequency
        CSFloat32  overallGain,     // [in] additional gain to apply to all elements
        CSBoolean  dataIsComplex    // [in] true if pFDData is real,imag,real,imag
    ) const;

/*======================================================================*
    Do time domain correction with the options specified
    by the correction mask.
    The overall gain is applied to all elements.
    Overall gain is ALWAYS applied, regardless of the mask
    The correction direction specifies whether this waveform is being
    corrected on its way to the dut (CSC_TO_DUT) or from the dut.
    This is important because DC offset corrrection is done either
    first or last depending upon this flag.  The direction is
    ignored if not doing DC offset correction.
 *======================================================================*/
    void CorrectTD
    (
        CorrectionDirection dir,  // [in] going to DUT or from DUT
        CSUInt32   correctMask,   // [in] mask of desired corrections
        CSUInt32   nSamples,      // [in] number of points in the TD waveform
        CSFloat64  sampleRateHz,  // [in] sample rate of the TD data (Hz)
        CSFloat32* pTDData,       // [in, out] TD samples
        CSFloat32  overallGain    // [in] additional gain to apply to all elements
    ) const;


/*======================================================================*
    Get the starting (first) frequency in the correction vector
 *======================================================================*/
    CSFloat64 GetStartFrequency();

/*======================================================================*
    Get the Delta frequency in the correction vector
 *======================================================================*/
    CSFloat64 GetDeltaFrequency();

/*======================================================================*
    Get the name
 *======================================================================*/
    const char* GetName() const;

/*======================================================================*
    Get the number of frequencies in the correction vector
 *======================================================================*/
    CSUInt32 GetNumFrequencies();

/*======================================================================*
    Get the stop (last) frequency in the correction vector
 *======================================================================*/
    CSFloat64 GetStopFrequency();

/*======================================================================*
    Load the correction values from a data tree
 *======================================================================*/
    void Load
    (
        const CSDataTree* pTree           // [in] data tree to load from
    );

/*======================================================================*
    Load the correction values from a tokenizer
 *======================================================================*/
    void Load
    (
        CSTokenizer& tkz  // [in, out] the tokenizer file we are loading from
    );

/*======================================================================*
    Save the correction values to a data tree
 *======================================================================*/
    void Save
    (
        CSDataTree* pTree           // [in] data tree to load to
    );

/*======================================================================*
    unwrap phase so that the phase is a line rather than a saw tooth.
 *======================================================================*/
    static void UnwrapPhase
    (
        CSUInt32    nPoints,            // [in] number of points in the following vector
        CSFloat32*  pPhases
    );

/*======================================================================*
    unwrap phase so that the phase is a line rather than a saw tooth.
 *======================================================================*/
    static void UnwrapPhase
    (
        CSUInt32    nPoints,            // [in] number of points in the following vector
        CSFloat64*  pPhases
    );

/*======================================================================*
    take data at one start, delta, numpoints and do what it takes
    to produce it in another start, delta, and numpoints.
    This uses extrapolation using the slope of the two outside points
    to give a better extrapolation.
    It does linear interpolation.
 *======================================================================*/
    static void ExtrapolateAndShift
    (
        CSFloat32 *data,      // the data (large enough for newNumPoints)
        CSFloat64 origStartFreq,
        CSFloat64 origDeltaFreq,
        CSUInt32  origNumPoints,
        CSFloat64 newStartFreq,
        CSFloat64 newDeltaFreq,
        CSUInt32  newNumPoints
    );

/*======================================================================*
    Set the correction vector, and all associated values
 *======================================================================*/
    void SetCorrection
    (
        CSFloat64   startFrequency,       // [in] starting freq
        CSFloat64   deltaFrequency,       // [in] delta freq of new data
        CSFloat32   DCOffsetCorrection,   // [in] add this to perform correction
        CSUInt32    nPoints,              // [in] number of points in the following two vectors
        const CSFloat32* pGainCorrection, // [in] pointer to gain data (copied)
        const CSFloat32* pPhaseCorrection // [in] pointer to phase data (can be NULL) (copied)
    );

/*======================================================================*
    Set the correction vector, and all associated values
 *======================================================================*/
    void SetCorrection
    (
        const CSCorrection* const cx
    );


/*======================================================================*
    Set the name
 *======================================================================*/
    void SetName
    (
        const CSChar* name
    );



/*======================================================================*
    Apply an FFT low pass filter to the data to smooth it.
    This works best if you pad the data before and after with the same
    value as the first and last data points (respectively).
    The passBand parameter is a number <= 1.0 which requests where the
    3dB point of the filter resides.
    1.0 means pass all frequencies.
    0.5 means that data that changes in 4 samples' time will experience
    a 3dB attenuation.
 *======================================================================*/
    static void FftLowPass
    (
        int nPoints,
        CSFloat32 passBand, // pass band is this portion of sample rate
        CSFloat32 *data
    );



/*======================================================================*
    Apply an FFT low pass filter to the data to smooth it.
    This works best if you pad the data before and after with the same
    value as the first and last data points (respectively).
    The passBand parameter is a number <= 1.0 which requests where the
    3dB point of the filter resides.
    1.0 means pass all frequencies.
    0.5 means that data that changes in 4 samples' time will experience
    a 3dB attenuation.
 *======================================================================*/
    static void FftLowPass
    (
        int nPoints,
        CSFloat32 passBand,
        CSFloat64 *data
    );



/*======================================================================*
    Apply an FFT low pass filter to the data to smooth it.
    This creates a temporary array, copies the data to this array,
    pads the temp array before and after in an attempt to
    allow the fft filter to handle end cases better, calls FftLowPass(),
    then copies the data back to the original data array.
 *======================================================================*/
    static void PadAndFftLowPass
    (
        int nPoints,
        CSFloat32 passBand,  // pass band is this portion of sample rate
        CSFloat32 lowEndPadValue, // we'll pad before data with this
        CSFloat32 highEndPadValue, // we'll pad after data with this
        CSFloat32 *data
    );



/*======================================================================*
    Apply an FFT low pass filter to the data to smooth it.
    This creates a temporary array, copies the data to this array,
    pads the temp array before and after in an attempt to
    allow the fft filter to handle end cases better, calls FftLowPass(),
    then copies the data back to the original data array.
 *======================================================================*/
    static void PadAndFftLowPass
    (
        int nPoints,
        CSFloat32 passBand,  // pass band is this portion of sample rate
        CSFloat64 lowEndPadValue, // we'll pad before data with this
        CSFloat64 highEndPadValue, // we'll pad after data with this
        CSFloat64 *data
    );



/*======================================================================*
    copy the dc offsets from one structure to another.
 *======================================================================*/
    void CopyDcOffset
    (
        const CSCorrection *source
    );

    void CorrectGainComplexFDNoChecks
    (
        CSUInt32   nElements,       // [in] number of elements in the FD vector
        CSFloat32* pFDData,         // [in, out] FD vector to correct (may be complex)
        CSFloat64  startFrequency,  // [in] starting frequency of the input data
        CSFloat64  deltaFrequency,  // [in] delta frequency
        CSFloat32  overallGain      // [in] additional gain to apply to all elements
    ) const;


/*======================================================================*
    scale the gain correction values using a callback function
    This calls the callback for each of the gain points.
 *======================================================================*/
    void ScaleGains
    (
        const CSCorrection* const cx
    );




/*======================================================================*
    Use the phase correction values from another cs correction structure.
 *======================================================================*/
    void InheritPhase
    (
        const CSCorrection* const cx
    );


private: // -----------------------------------------------------------------------

    CSString    m_name;

    CSFloat64   m_firstCorrectionFreq;
    CSFloat64   m_lastCorrectionFreq;
    CSFloat64   m_deltaCorrectionFreq;

// correction values

    CSFloat32   m_DCOffsetCorrection;

    CSUInt32    m_numCorrectionFreqs;
    CSUInt32    m_numCorrectionFreqsMinusOne;
    CSFloat32*  m_pGainCorrection;
    CSFloat32*  m_pPhaseCorrection;
    CSFloat32   m_lowEndPhaseSlopeDegPerHz;
    CSFloat32   m_highEndPhaseSlopeDegPerHz;


    void CorrectGainRealFD
    (
        CSUInt32   nElements,       // [in] number of elements in the FD vector
        CSFloat32* pFDData,         // [in, out] FD vector to correct
        CSFloat64  startFrequency,  // [in] starting frequency of the input data
        CSFloat64  deltaFrequency,  // [in] delta frequency
        CSFloat32  overallGain      // [in] additional gain to apply to all elements
    ) const;


    void CorrectGainComplexFD
    (
        CSUInt32   nElements,       // [in] number of elements in the FD vector
        CSFloat32* pFDData,         // [in, out] FD vector to correct (may be complex)
        CSFloat64  startFrequency,  // [in] starting frequency of the input data
        CSFloat64  deltaFrequency,  // [in] delta frequency
        CSFloat32  overallGain      // [in] additional gain to apply to all elements
    ) const;


    void CorrectPhaseComplexFD
    (
        CSUInt32   nElements,       // [in] number of elements in the FD vector
        CSFloat32* pFDData,         // [in, out] FD vector to correct (may be complex)
        CSFloat64  startFrequency,  // [in] starting frequency of the input data
        CSFloat64  deltaFrequency,  // [in] delta frequency
        CSFloat32  overallGain      // [in] additional gain to apply to all elements
    ) const;


    void CorrectGainAndPhaseComplexFD
    (
        CSUInt32   nElements,       // [in] number of elements in the FD vector
        CSFloat32* pFDData,         // [in, out] FD vector to correct (may be complex)
        CSFloat64  startFrequency,  // [in] starting frequency of the input data
        CSFloat64  deltaFrequency,  // [in] delta frequency
        CSFloat32  overallGain      // [in] additional gain to apply to all elements
    ) const;


};


#endif // CSCorrection_H



