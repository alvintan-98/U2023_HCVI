
#ifndef Waveform_H
#define Waveform_H

/*======================================================================*
 |                                                                      |
 | Copyright (C) 2001, Credence Systems Corp.                           |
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

#include "RFAPILibrary.h"     // Place before all other Credence header files!
#include "RFTools/CSString.h"
#include "RFTools/CSTkzTables.h"
#include "RFTools/CSCorrection.h"

class CSTokenizerFile;

/*============================================================*
    Customer tokenizer tables for AWAV format
 *============================================================*/

class RFAPI_LINKSPEC TokenizerTableAWAV : public CSTableBase
{
public:
    TokenizerTableAWAV();
};


class RFAPI_LINKSPEC Waveform
{

public:

/*============================================================*
    Constructor
 *============================================================*/
    Waveform
    (
        const CSChar* name = ""
    );

/*============================================================*
    Destructor
 *============================================================*/
    ~Waveform();



/*============================================================*
    SetHwSampleRateAndDepth
    Since we have IQ/AWG boards with different sample rates and
    memory depths, call this to set the actual hardware parameters
    so resampling and other checks can be done properly for the
    hardware being used.
    Call this as soon as you can (preferably before loading
    a waveform file or setting a sinewave).
 *============================================================*/
    void SetHwSampleRateAndDepth
    (
        CSFloat64 hwSampleRate_Hz, // sample rate of the hardware
        CSUInt32  hwSampleDepth    // sample memory depth for the hardware
    );



/*============================================================*
    This returns the crest factor of the waveform.
    This is valid after the wave has been loaded using
    any load function (even client side).
    The crest factor is calculated by the following formula:
    (max (i,q) vector magnitude found) / (average of all (i,q) magnitudes)
 *============================================================*/
    CSFloat32 GetCrestFactor() const
    {
        return m_crestFactor;
    }



/*============================================================*
    Load IQ data from a file but don't actually store the
    file in memory.
    This is used to parse a file and gather statistics
    like min, max, number samples.
    This does not use any of the customization members like
    sample rate or memory depth.
    Throws: CSStatus*
 *============================================================*/
void ClientSideLoad
(
    const CSString&  filename   // [in] name of the waveform file
);



/*============================================================*
    Load IQ data from a file
    This function throws CSStatus* exceptions
 *============================================================*/
    void Load
    (
        const CSString&  filename   // [in] name of the waveform file
    );


/*============================================================*
    Load IQ data from a file
    This function throws CSStatus* exceptions
 *============================================================*/
    void LoadWithoutResample
    (
        const CSString&  filename   // [in] name of the waveform file
    );


/*============================================================*
    overwrite current IQ data from data in arrays.
    This function throws CSStatus* exceptions
 *============================================================*/
void OverwriteData
(
    const CSFloat32 *iData,    // [in] I data (copied)
    const CSFloat32 *qData,    // [in] Q data (copied)
    CSBoolean recalculateCrestFactor = false // non-zero if you want to recalc crest factor
);


/*============================================================*
    Load IQ data from arrays.
    This function throws CSStatus* exceptions
 *============================================================*/
void Load
(
    const CSString& filename,  // [in] name of the waveform file
    CSUInt32 nPoints,          // [in] number of points in each array
    CSFloat64 sampleRateHz,    // [in] sample rate of data
    const CSFloat32 *iData,    // [in] I data (copied)
    const CSFloat32 *qData     // [in] Q data (copied)
);


/*============================================================*
    save to a file
    This function throws CSStatus* exceptions
 *============================================================*/
    void Save
    (
        const CSString& filename    // [in] name of file to save to
    );

/*============================================================*
    Get IQ Data File Name
 *============================================================*/    
    const CSString& GetName() const;

/*============================================================*
    Get pointer to I data array (input to IQ board)
 *============================================================*/
    const CSFloat32* GetIData() const;

/*============================================================*
    Get pointer to Q data array (input to IQ board)
 *============================================================*/
    const CSFloat32* GetQData() const;

/*============================================================*
    Get number of sample points of input IQ data 
    (This is the number of sample points in the IQ data file)
 *============================================================*/
    CSUInt32 GetNPoints() const;

/*============================================================*
    Get IQ sample rate of the input IQ data 
    (This is the sample rate computed from IQ data file)
 *============================================================*/
    CSFloat64 GetSampleRate() const;

    CSFloat32 GetIMin() const;
    CSFloat32 GetIMax() const;
    CSFloat32 GetQMin() const;
    CSFloat32 GetQMax() const;

/*============================================================*
    Scale both I and Q by an arbitrary factor
    This function throws CSStatus* exceptions
 *============================================================*/
    void Scale
    (
        CSFloat32 scaleFactor
    );

/*============================================================*
    Make the waveform full scale
    Throws: CSStatus*
 *============================================================*/
    void MakeFullScale();

/*============================================================*
    Limit the wave to 1.0 (so make it smaller but not larger).
    Throws: CSStatus*
 *============================================================*/
    void LimitToFullScale();

/*============================================================*
    Find the mins and maxes
 *============================================================*/
    void FindMinMax();



/*============================================================*
    Correct an AWG waveform
    Note that Magnitude and phase correction are interpolated
    The correction mask bits are from CSCorrection.h:
    CSC_CORRECT_DC_OFFSET
    CSC_CORRECT_GAIN
    CSC_CORRECT_PHASE
    CSC_CORRECT_ALL
    Throws: CSStatus*
 *============================================================*/
void CorrectWaveform
(
    CSCorrection* pICorrection,  // [in] corrections for I
    CSCorrection* pQCorrection,  // [in] corrections for Q
    CSFloat32     iScaleFactor,  // [in] always apply this
    CSFloat32     qScaleFactor,  // [in] always apply this
    CSUInt32      correctionMask
);


/*============================================================*
    Correct an AWG waveform
    Note that Magnitude and phase correction are interpolated
    The correction mask bits are from CSCorrection.h:
    CSC_CORRECT_DC_OFFSET
    CSC_CORRECT_GAIN
    CSC_CORRECT_PHASE
    CSC_CORRECT_ALL
    Throws: CSStatus*
 *============================================================*/
    void CorrectWaveform
    (
        CSCorrection* pICorrection,     // [in] corrections for I
        CSCorrection* pQCorrection,     // [in] corrections for Q
        CSFloat32     scaleFactor,      // [in] always apply this
        CSUInt32      correctionMask
    );


/*============================================================*
    Set the waveform to contain sine waves described by the
    given parameters
 *============================================================*/
    void SetSineWave
    (
        CSFloat64   IFrequency_Hz,  // [in] frequency of I
        CSFloat32   IMagnitude,     // [in] magnitude of I
        CSFloat32   IPhase_deg,     // [in] phase of I
        CSFloat32   IDCOffset,      // [in] DC offset of I
        CSFloat64   QFrequency_Hz,  // [in] frequency of Q
        CSFloat32   QMagnitude,     // [in] magnitude of Q
        CSFloat32   QPhase_deg,     // [in] phase of Q
        CSFloat32   QDCOffset,      // [in] DC offset of Q
        CSBoolean mustBeEvenNumPoints = false // [in] request to make even # points
    );

/*============================================================*
    Set the waveform to contain sine waves described by the
    given parameters.
    This signature takes only one frequency and applies it to
    both I and Q.
    NOTE:  this is the prefered signature!!!!!
 *============================================================*/
    void SetSineWave
    (
        CSFloat64   Frequency_Hz,   // [in] frequency of I and Q
        CSFloat32   IMagnitude,     // [in] magnitude of I
        CSFloat32   IPhase_deg,     // [in] phase of I
        CSFloat32   IDCOffset,      // [in] DC offset of I
        CSFloat32   QMagnitude,     // [in] magnitude of Q
        CSFloat32   QPhase_deg,     // [in] phase of Q
        CSFloat32   QDCOffset,      // [in] DC offset of Q
        CSBoolean mustBeEvenNumPoints = false // [in] request to make even # points
    );

/*============================================================*
    Create the filename
    Format the name based on the sine wave arguments
 *============================================================*/
    static void SetSineWaveFilename
    (
        CSChar*     pNameBuffer,    // [out] where to stick the name
        CSFloat64   IFrequency_Hz,  // [in] frequency of I
        CSFloat32   IMagnitude,     // [in] magnitude of I
        CSFloat32   IPhase_deg,     // [in] phase of I
        CSFloat32   IDCOffset,      // [in] DC offset of I
        CSFloat64   QFrequency_Hz,  // [in] frequency of Q
        CSFloat32   QMagnitude,     // [in] magnitude of Q
        CSFloat32   QPhase_deg,     // [in] phase of Q
        CSFloat32   QDCOffset       // [in] DC offset of Q
    );

/*============================================================*
    Get the values from a formatted filename (the data member)
 *============================================================*/
    void GetSineWaveValues
    (
        CSFloat64&  IFrequency_Hz,  // [out] frequency of I
        CSFloat32&  IMagnitude,     // [out] magnitude of I
        CSFloat32&  IPhase_deg,     // [out] phase of I
        CSFloat32&  IDCOffset,      // [out] DC offset of I
        CSFloat64&  QFrequency_Hz,  // [out] frequency of Q
        CSFloat32&  QMagnitude,     // [out] magnitude of Q
        CSFloat32&  QPhase_deg,     // [out] phase of Q
        CSFloat32&  QDCOffset       // [out] DC offset of Q
    );

/*============================================================*
    Get the values from a given formatted filename
 *============================================================*/
    static void GetSineWaveValues
    (
        const CSChar* pNameBuffer,  // [in] where to get the name
        CSFloat64&  IFrequency_Hz,  // [out] frequency of I
        CSFloat32&  IMagnitude,     // [out] magnitude of I
        CSFloat32&  IPhase_deg,     // [out] phase of I
        CSFloat32&  IDCOffset,      // [out] DC offset of I
        CSFloat64&  QFrequency_Hz,  // [out] frequency of Q
        CSFloat32&  QMagnitude,     // [out] magnitude of Q
        CSFloat32&  QPhase_deg,     // [out] phase of Q
        CSFloat32&  QDCOffset       // [out] DC offset of Q
    );


/*============================================================*
    Create the filename
    This is a static routine to format the name
    based on the sine wave arguments
 *============================================================*/
    static void SetGainRangeSineWaveFileName
    (
        CSChar*     pNameBuffer,    // [out] where to stick the name
        CSFloat64   IFrequency_Hz,  // [in] frequency of I
        CSFloat32   IMagnitude,     // [in] magnitude of I
        CSFloat32   IPhase_deg,     // [in] phase of I
        CSFloat32   IDCOffset,      // [in] DC offset of I
        CSFloat64   QFrequency_Hz,  // [in] frequency of Q
        CSFloat32   QMagnitude,     // [in] magnitude of Q
        CSFloat32   QPhase_deg,     // [in] phase of Q
        CSFloat32   QDCOffset,      // [in] DC offset of Q
        CSUInt32    gainRange       // [in] btb gain range
    );


/*============================================================*
    Get the values from a given formatted filename
 *============================================================*/
    static void GetGainRangeSineWaveValues
    (
        const CSChar* pNameBuffer,  // [in] where to get the name
        CSFloat64&  IFrequency_Hz,  // [out] frequency of I
        CSFloat32&  IMagnitude,     // [out] magnitude of I
        CSFloat32&  IPhase_deg,     // [out] phase of I
        CSFloat32&  IDCOffset,      // [out] DC offset of I
        CSFloat64&  QFrequency_Hz,  // [out] frequency of Q
        CSFloat32&  QMagnitude,     // [out] magnitude of Q
        CSFloat32&  QPhase_deg,     // [out] phase of Q
        CSFloat32&  QDCOffset,      // [out] DC offset of Q
        CSUInt32&   gainRange       //  out  btb gain range
    );


/*============================================================*
    Create the waveform
 *============================================================*/
    void SetGainRangeSineWave
    (
        CSFloat64   IFrequency_Hz,  // [in] frequency of I
        CSFloat32   IMagnitude,     // [in] magnitude of I
        CSFloat32   IPhase_deg,     // [in] phase of I
        CSFloat32   IDCOffset,      // [in] DC offset of I
        CSFloat64   QFrequency_Hz,  // [in] frequency of Q
        CSFloat32   QMagnitude,     // [in] magnitude of Q
        CSFloat32   QPhase_deg,     // [in] phase of Q
        CSFloat32   QDCOffset,      // [in] DC offset of Q
        CSUInt32    gainRange,      // [in] btb gain range
        CSBoolean mustBeEvenNumPoints // [in] request to make even # points
    );


/*============================================================*
    Get the preferred length of a generated wave
 *============================================================*/
    static CSUInt32 ComputeWaveformLength
    (
        CSFloat64 frequency,                 // [in] frequency of wave
        CSBoolean mustBeEvenNumPoints = false // [in] request to make even # points
    );

/*============================================================*
    Get the resample factor
    indexNew = indexOrig * m_resampleFactor;
 *============================================================*/
    CSFloat32 GetResampleFactor() const;


/*============================================================*
    Get the values from a given formatted filename
    The filename begins in either '#' or '&'
    They are parsed the same way either way.
    The format should be "& %ld %lf %lf %lf" where the order is
    MultipleOfKhz, (integer, which may also be CSWaveGen_IqCal_Negative_DC)
    iScaleFactor, (double <= 1.0)
    qScaleFactor, (double <= 1.0)
    qPhaseDegrees (double)
 *============================================================*/
    static void GetIqCalWaveValues
    (
        const CSChar* pNameBuffer,  // [in] where to get the name
        CSUInt32&  multipleOfKhz,
        CSFloat32& iScaleFactor,
        CSFloat32& qScaleFactor,
        CSFloat32& qPhaseDegrees
    );


/*============================================================*
    Set the waveform to contain the iq cal wave described by the name.
    The format should be "& %ld %lf %lf %lf" where the order is
    MultipleOfKhz, (integer, which may also be CSWaveGen_IqCal_Negative_DC)
    iScaleFactor, (double)
    qScaleFactor, (double)
    qPhaseDegrees (double)
 *============================================================*/
    void MakeIqCalWave
    (
        const CSChar* pNameBuffer,
        CSBoolean mustBeEvenNumPoints // [in] request to make even # points
    );


/*============================================================*
    Get the values from a given formatted filename
    The filename begins in '#'
    The format should be "# %d %d %d %d %d %d"
    where the order of parameters is
    doDC,
    doQ,
    bonusKhz,
    startKhz,
    deltaKhz,
    numFreqs
 *============================================================*/
    static void GetMultitoneWaveValues
    (
        const CSChar* pNameBuffer,  // [in] where to get the name
        int& doDC,          // zero if not used, negative if negative desired
        int& doQ,           // zero for no Q, positive for sin, negative for cos
        CSUInt32& bonusKhz, // zero if not used
        CSUInt32& startKhz,
        CSUInt32& deltaKhz,
        CSUInt32& numFreqs  // not including bonusKhz
    );


/*============================================================*
    Set the waveform to contain the multitone wave described by the name.
    See GetMultitoneWaveValues for the string format spec.
 *============================================================*/
    void MakeMultitoneWave
    (
        const CSChar* pNameBuffer,
        CSBoolean mustBeEvenNumPoints // [in] request to make even # points
    );


/*============================================================*
    Save the waveform to a file using the sample_rate_hz format
 *============================================================*/
    void SaveInSampleRateFormat
    (
        const CSChar *filename
    );


    CSBoolean   m_debug;

private:

    CSString    m_name;                // reasonably unique name
    CSFloat64   m_sampleRate_Hz;       // sample rate of IQ data
    CSFloat64   m_actualHwSampleRate_Hz; // sample rate of the hardware
                                         // associated with this waveform.
    CSInt32     m_sampleRateTolerance_Hz;  // tolerance used to determine whether
                                           // a wave file needs
                                           // to be resampled, plus or minus this value
    CSFloat32   m_resampleFactor;      // indexNew = indexOrig * m_resampleFactor;
    CSUInt32    m_nPoints;             // number of input IQ samples
    CSFloat32   m_crestFactor;         // crest factor for the wave
    CSUInt32    m_actualHwSampleDepth; // sample memory depth for the hardware
                                       // associated with this waveform.
    CSFloat32*  m_pI;                  // Input I data array
    CSFloat32*  m_pQ;                  // Input Q data array

    CSFloat32   m_IMin;
    CSFloat32   m_IMax;
    CSFloat32   m_QMin;
    CSFloat32   m_QMax;
    CSFloat32*  m_localI;
    CSFloat32*  m_localQ;

/*============================================================*
    Resample I and Q data
    throws CSStatus*
 *============================================================*/
    void Resample();

/*============================================================*
    DumpTimeData
    Throws: CSStatus*
 *============================================================*/
    static void DumpTimeData
    (
        const CSString& filename,
        const CSString& column1,
        const CSString& column2,
        CSInt32 nDataPoints,
        const CSFloat32* firstArray,
        const CSFloat32* secondArray
    );

/*============================================================*
    DumpTimeData
    Throws: CSStatus*
 *============================================================*/
    static void DumpTimeData
    (
        const CSString& filename,
        const CSString& comment,
        CSInt32 nDataPoints,
        const CSFloat32* firstArray
    );

/*============================================================*
    DumpFreqData
    Throws: CSStatus*
 *============================================================*/
    static void DumpFreqData
    (
        const CSString& filename,
        const CSString& column1,
        const CSString& column2,
        CSInt32 nDataPoints,
        const CSFloat32* firstArray,
        const CSFloat32* secondArray
    );

/*============================================================*
    load file in AWAV format
    Throws: CSStatus*
 *============================================================*/
    void LoadAWAVFile
    (
        CSTokenizerFile& tkz,       // [in]
        CSBoolean parseOnly=false   // [in] if true we don't load up m_pI[]
    );

/*============================================================*
    load file in text format (three columns of numbers)
    Throws: CSStatus*
 *============================================================*/
    void LoadTextFile
    (
        const CSString& filename,   // [in] name of file
        CSTokenizerFile& tkz,       // [in]
        CSBoolean parseOnly=false   // [in] if true we don't load up m_pI[]
    );

/*============================================================*
    load file in text format (sample rate then two columns of numbers)
    Throws: CSStatus*
 *============================================================*/
    void LoadSampleRateFile
    (
        const CSString& filename,   // [in] name of file
        CSTokenizerFile& tkz,       // [in] 
        CSBoolean parseOnly=false   // [in] if true we don't load up m_pI[]
    );

/*============================================================*
    Free memory in member arrays
 *============================================================*/
    void FreeMemory();

};

#endif   // ifndef Waveform_H

