/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#ifndef _JNIWAVEFORM_H_2E49D605_A96A_405a_A9D8_B8339BBF3F26_INCLUDED_
#define _JNIWAVEFORM_H_2E49D605_A96A_405a_A9D8_B8339BBF3F26_INCLUDED_

/*
 * This file contains the declaration of the JNI waveform class.
 */

#include <assert.h>
#include "StdAfx.h"
//#include <tekspd.h>
#include <jni.h>
#include "globals.h"
#include "JNIException.h"
#include "JNICubic.h"
#include "JNIString.h"

/*
 * The JNI waveform class.
 *
 * Description:
 *
 *  An instance of this class represents an intermediary object between a
 *  waveform in the JVM and a waveform used by the DSP utility library. It is a
 *  transient object. That is, its lifetime is expected to last only as long as
 *  it takes inside a JNI layer function that needs it. This is important
 *  because the destructor copies header information that the DSP utility
 *  library may have changed, into the corresponding waveform in the JVM. If
 *  the JNI waveform object is not destroyed, then the information in the Java
 *  waveform is not updated.
 */


class CJNIWaveform
{
private:

	//
	// Typedefs...
	//

	typedef enum WAVEFORM_FIELDS
	{
		ASIZE_FIELD = 0,
		TYPE_FIELD,
		FLAGS_FIELD,
		APTR_FIELD,
		NAME_FIELD,
		XUNITS_FIELD,
		YUNITS_FIELD,
		PHUNITS_FIELD,
		XSCALE_FIELD,
		XOFFSET_FIELD,
		PREV_FIELD,
		SUBCNT_FIELD,
		MARKERLIST_FIELD,
		NUMFIELDS           // Last enum is also number of fields
	} WAVEFORM_FIELDS, *PWAVEFORM_FIELDS;

	typedef struct _WAVEFORM_FIELD
	{
		jfieldID    fieldID;
		const char* name;
		const char* descriptor;
	} WAVEFORM_FIELD, *PWAVEFORM_FIELD;

	//
	// Class member variables.
	//
	static WAVEFORM_FIELD m_WaveformFields[];

	//
    // Instance member variables.
	//

    WavePtr_t   m_pDSPWaveform;
    jobject     m_javaWaveform;
    JNIEnv*     m_pJNIEnv;
    jobject     m_pPointsArray;
    int         m_nSize;
    mk_list*    m_pMarkerList;
    void*       m_pDSPData;
    CJNIString* m_pXUnits;
    CJNIString* m_pYUnits;
    CJNIString* m_pPHUnits;

    //
	// Instance methods.
	//

public:
    // Class member variables.

    // Class methods.
    static bool InitJNIIdentifiers(JNIEnv* jenv);
    static jobjectArray NewJavaWaveformArray(JNIEnv* jenv, CJNIWaveform** ppJNIWaveforms, __int32 nCount);

    // Instance member variables.

    // Instance methods.

    // The default constructor.
    CJNIWaveform()
    {
        InitWaveform();
    }
    // Other constructors.
    CJNIWaveform(JNIEnv* jenv);
    CJNIWaveform(JNIEnv* jenv, jobject javaWaveform);
    ~CJNIWaveform();

    void    InitWaveform()
    {
    }

    // Convert to a jobject reference.
    operator jobject() { return m_javaWaveform; }

    void    CheckDSPError(ERRORTYPE error);
    void    SetJavaWaveformData(void);
    jobject NewJavaWaveform(void);
    void    SetWaveformData(void);
    void    ReleaseWaveformData(void);
    jstring GetStringData(WAVEFORM_FIELDS field);
    void    SetWaveformUnits(WAVEFORM_FIELDS field);
    void    SetStringObjectField(WAVEFORM_FIELDS field, char* szStr);
    void    ReleaseNativeMemory(void);
    jobject GetJavaWaveformObject(void);
    WavePtr_t   GetDSPWaveformPtr(void);
    void    SetDSPWaveformPtr(WavePtr_t pWaveform);

    // Methods that deal with marker lists
    mk_list*    CreateMarkerList(void);
    void    SetMarkerList(mk_list* pMarkerList);
    mk_list*    GetMarkerList(void);
    void    ReleaseMarkerList(void);

    jobject NewJavaMarkerList(mk_list* pMarkerList);
    void    SetJavaMarkerList(jobject javaMarkerList);
    jobject NewJavaMarker(mk_list* pMarkerList, mk_node* pMarkerNode);
    jobject NewJavaMarkerData(mk_data_node* pDataNode);
    void    AddJavaMarker(jobject javaMarkerList, jobject javaMarker);
    void    AddJavaMarkerData(jobject javaMarker, jobject javaMarkerData);
    jobject GetJavaMarkerList(void);
    void    IterateJavaMarkerList(jobject jobjMarkerList);
    void    SetJavaMarkerData(mk_list* pMarkerList);

    // Methods that add a constant to a waveform.
    void    Add(double  dConstant);
    void    Add(double dConstant, CJNIWaveform& JNIWaveformOut);

    // Methods that add one waveform to another (possibly the same) waveform.
    void    Add(void);
    void    Add(CJNIWaveform& JNIWaveformOut);
    void    Add(CJNIWaveform& JNIWaveformIn2, CJNIWaveform& JNIWaveformOut);

    // Methods that subtract a constant from a waveform.
    void    Subtract(double dConstant);
    void    Subtract(double dConstant, CJNIWaveform& JNIWaveformOut);

    // Methods that subtract one waveform from anther (possibly the same) waveform.
    void    Subtract(void);
    void    Subtract(CJNIWaveform& JNIWaveformOut);
    void    Subtract(CJNIWaveform& JNIWaveformIn2, CJNIWaveform& JNIWaveformOut);

    // Methods that multiply a constant to a waveform.
    void    Multiply(double dConstant);
    void    Multiply(double dConstant, CJNIWaveform& JNIWaveformOut);

    // Methods that multiply one waveform to another (possibly the same) waveform.
    void    Multiply(void);
    void    Multiply(CJNIWaveform& JNIWaveformOut);
    void    Multiply(CJNIWaveform& JNIWaveformIn2, CJNIWaveform& JNIWaveformOut);

    // Methods that divide a waveform by a constant.
    void    Divide(double dConstant);
    void    Divide(double dConstant, CJNIWaveform& JNIWaveformOut);

    // Methods that divide one waveform by another (possibly the same) waveform.
    void    Divide(void);
    void    Divide(CJNIWaveform& JNIWaveformOut);
    void    Divide(CJNIWaveform& JNIWaveformIn2, CJNIWaveform& JNIWaveformOut);

    // Methods that invert a waveform (divide a constant by a waveform).
    void    Invert(double dConstant);
    void    Invert(double dConstant, CJNIWaveform& JNIWaveformOut);

    // Methods that clip a waveform by a constant value.
    void    Clip(double dConstant, __int32 nComponent);
    void    Clip(double dConstant, CJNIWaveform& JNIWaveformOut, __int32 nComponent);

    // Methods that clip one waveform by another (possibly the same) waveform.
    void    Clip(__int32 nComponent);
    void    Clip(CJNIWaveform& JNIWaveformOut, __int32 nComponent);
    void    Clip(CJNIWaveform& waveformClip, CJNIWaveform& waveformOut, __int32 nComponent);

    // Methods that clip a waveform to be between 2 constants
    void    BiClip(double dLower, double dUpper, __int32 nComponent);
    void    BiClip(double dLower, double dUpper, CJNIWaveform& JNIWaveformOut, __int32 nComponent);

    // Methods that clip a waveform to not exceed 2 other waveforms.
    void    BiClip(__int32 nComponent);
    void    BiClip(CJNIWaveform& JNIWaveformOut, __int32 nComponent);
    void    BiClip(CJNIWaveform& JNIWaveformLower, CJNIWaveform& JNIWaveformUpper,
                   CJNIWaveform& JNIWaveformOut, __int32 nComponent);

    // Methods that shift a waveform a given number of bits in a given direction.
    void    Shift(__int32 nDirection, __int32 nNumBits);
    void    Shift(__int32 nDirection, __int32 nNumBits, CJNIWaveform& JNIWaveformOut);

    // Methods that perform a boolean operation on a waveform.
    void    Boolean(__int32 nOperation, __int32 nMask);
    void    Boolean(__int32 nOperation, __int32 nMask, CJNIWaveform& JINWaveformOut);

    // Methods that perform a boolean operation on one waveform using another (possibly
    // the same) waveform.
    void    Boolean(__int32 nOperation);
    void    Boolean(__int32 nOperation, CJNIWaveform& JNIWaveformIn2);
    void    Boolean(__int32 nOperation, CJNIWaveform& JINWaveformIn2, CJNIWaveform& JNIWaveformOut);

    // Methods that normalize a waveform.
    void    Normalize(void);
    void    Normalize(CJNIWaveform& JNIWaveformOut);

    // Methods that perform an absolute value operation on a waveform.
    void    Absolute(void);
    void    Absolute(CJNIWaveform& JNIWaveformOut);

    // Methods for reading waveform files.
    void    ReadWaveformFile(char* pszFilename, WAVEFORM_FILETYPES nFileType,
                             __int32 nInType = 0, __int32 nSoOften = 0, __int32 nFirst = 0);

    // Methods for writing waveforms to persistent storage.
    void    WriteWaveformToFile(char* pszFilename, bool bAscii, WAVEFORM_FILETYPES nFileType);
    void    WriteAWGWaveformToFile(char* pszFilename, __int32 nVersion, double dMinVal, double dMaxVal,
                                   __int64 nlMinCode, __int64 nlMaxCode);
    void    WriteSWAVWaveformToFile(char* pszFilename, bool bParallelOutput, __int32 nNumBits,
                                    double dScale, double dOffset, __int32 nInterleaveBitOrder,
                                    __int32 nEncodeType);

    // Methods for providing statistical analysis of waveforms.
    void    MinMaxIdxMeas(__int32 nComponent, __int32 nStart, __int32 nStop, double* pdaValues,
                          __int32* piaLocations);
    void    MinMaxMeas(__int32 nComponent, double* pdaValues, __int32* piaLocations);

	// Methods that do waveform comparisions.
	bool lt(CJNIWaveform& jniWfTwo);
	bool gt(CJNIWaveform& jniWfTwo);
	bool eq(CJNIWaveform& jniWfTwo, double delta);
	bool inEnvelope(CJNIWaveform& jniWfLower, CJNIWaveform& jniWfUpper);

	// Methods that work on ramped waveforms.
	void bestFit(CJNIWaveform* pjniWfInl, CJNIWaveform* pjniWfDnl, double* pDblArray);
	void segmentedRamp(
		CJNIWaveform& jniWfOut, __int32 nSegs, __int32 nConst, bool bFirstConst,
		__int32 ahilo, __int32 segSize
	);

    // Methods that have to do with waveform integrations.
    double	Area(__int32 nFirst, __int32 nLast);
    void    IntegrateSimpson(void);
    void    IntegrateSimpson(CJNIWaveform& JNIWaveformOut);
    void    IntegrateTrapezoidal(void);
    void    IntegrateTrapezoidal(CJNIWaveform& JNIWaveformOut);

	// A singleton - measure the magnitude of a time-domain waveform...
	double* magMeas(CJNIWaveform* pjniWfFilt, __int32 nCount, __int32* pnBinArray);

    // Methods that have to do with waveform averaging.
    void    Average(__int32 nNumAverages, CJNIWaveform& JNIWaveformOut);
    void    StepAverage(double dStart, double dWindow, double dStep, CJNIWaveform& JNIWaveformOut);
    void    StepAverageDeinterleave(double dStart, double dWindow, double dStep,
                                    __int32 nInterleaveFactor, CJNIWaveform** JNIWaveformsOut);

    // Methods that have to do with producing various FIR filters.
    void    BandPassNew(double dSampleFreq, double dLowFreq, double dHighFreq, __int32 nLen,
                        char* pszHName, char* pszExtName, CJNIWaveform& JNIWaveformExt, double* pdDev);
    void    BandStopNew(double dSampleFreq, double dLowFreq, double dHighFreq, __int32 nLen,
                        char* pszHName, char* pszExtName, CJNIWaveform& JNIWaveformExt, double* pdDev);
    void    HighPassNew(double dSampleFreq, double dPassFreq, __int32 nLength, char* pszHname,
                        char* pszExtName, CJNIWaveform& JNIWaveformExt, double* pdDev);
    void    LowPassNew(double dSampleFreq, double dPassFreq, __int32 nLength, char* pszHName,
                       char* pszExtName, CJNIWaveform& JNIWaveformExt, double* pdDev);
    void    CWeightNew(double dSampleInterval, __int32 nLen, char* pszName);
    void    PWeightNew(double dSampleInterval, __int32 nLen, char* pszName);

	// Methods which do conversion between rect & polar waveforms
	void polar2crect( CJNIWaveform & rectWaveform );
	void crect2polar( CJNIWaveform & polarWaveform );

	// Raises a waveform to a constant power
	void power( CJNIWaveform & wfOut, double exponent );

	// Methods that get means and standard deviation statistics...
	void meanStdMeas(double* pResults, __int32 nComponent);
	void meanStdIdxMeas(
		double* pResults, __int32 nComponent, __int32 nStart, __int32 nStop
	);

	// A singleton - measure the median of one component of a waveform...
	double medianMeas(__int32 nComponent);

	//	Rampmeas functions
    void    DNLRamp(CJNIWaveform& JNIWaveformDNL, __int32 nNumBits, double* pdDNLErr, __int32* pnDNLLoc);
    double  GainErrorRamp(__int32 nNumBits, __int32 nNumSamples, __int32 nCount, double dRampMag, double dVRef);
    void    INLRamp(CJNIWaveform** ppJNIWaveformsSeg, CJNIWaveform** ppJNIWaveformsWeight,
                    CJNIWaveform& JNIWaveformIl, CJNIWaveform& JNIWaveformINL, __int32 nNumSegs,
                    __int32 nNumBits, double* pdINLErr, __int32* pnINLLoc);
    void    INLDNLRampMeas(__int32 nNumSegs, CJNIWaveform** ppJNIWaveformsSeg, __int32 nNumBits, __int32 nCount,
                           double dRampMag, double dVRef, double dAWGVos, CJNIWaveform** ppJNIWaveformsOut,
                           double* pdError);
	double offsetErrorRamp( CJNIWaveform& il_wf, unsigned __int32 numBits, unsigned __int32 numSamples,
								   double rampMag, double vref, double awg_vos );
    void    Segments(CJNIWaveform** ppJNIWaveformsSeg, __int32 nNumSegs, __int32 nNumBits);

	//	Offshoot / Undershoot measure functions
	double osMeas( __int32 comp, double deltat, double zone, bool rising, __int32* location );
	double usMeas( __int32 comp, double deltat, double zone, bool rising, __int32* location );

    // Methods that have do to with performing circular convolution.
    void    CConv(void);
    void    CConv(CJNIWaveform& JNIWaveformFilter);
    void    CConv(CJNIWaveform& JNIWaveformFilter, CJNIWaveform& JNIWaveformOut);

    // Methods that deal with window a waveform with a chebyshev window.
    void    Chebyshev(__int32 nComp, double dFraction, double dTWidth, double dRipple,
                      CJNIWaveform& JNIWaveformOut);

    // Methods that deal with cubic spline curve fitting and interpolations.
    void		ClampSplineInterpolate(__int32 nComp, CJNIWaveform& JNIWaveformOut);
    CJNICubic*  ClampedSpline(__int32 nComp);
    CJNICubic*  LinearSpline(__int32 nComp);
    CJNICubic*  NaturalSpline(__int32 nComp);
	void		naturalSplineInterp( CJNIWaveform& JNIWaveformOut, __int32 comp );
    jobject		naturalSpline(__int32 nComp, CUBIC** poly );
	void		xyInterp( __int32 numPoints, CJNIWaveform& wfX, CJNIWaveform& wfY, char* name );

	//	Serial / Parallel conversion methods
	void	paralleltoSerial( __int32 wfCount, CJNIWaveform** parallel, __int32 frame, bool lsbFirst,
				__int32 position, __int32 wfType, char* name );
	void	serialToParallelNew( __int32 numSamples, __int32 frame, bool lsbFirst, __int32 position,
				__int32 wfCount, __int32 wfType, char* name, CJNIWaveform** parallel );

	//	Pulse<*> methods which calculate various pulse - related data (pulse.cpp / JNIWaveformPulse.cpp)
	void	pulseAmplitude( __int32 comp, double lead, double trail, double ref, __int32 nAverage,
				double* centerlevel, double* referencelevel );
	double	pulseAverage( __int32 comp, __int32 lead, __int32 center, __int32 trail, __int32 nAverage,
				__int32 eoaa );
	void	pulseCalc( __int32 comp, double beg, double end, double top, double bottom, __int32 n,
				double* tlevel, double* params );
	double	pulseDutyFactor( __int32 comp, double beg, double end, __int32 numSamples );
	void	pulseEdge( __int32 comp, double beg, double end, __int32 n, double* outArray );
	void	pulseFallTime( __int32 comp, double beg, double end, double top, double bottom, __int32 n,
				double* tlevel, double* outArray );
	double	pulseFrequency( __int32 comp, double beg, double end, __int32 numSamples );
	void	pulseHistogram( __int32 comp, double beg, double end, __int32 hist, __int32 nBins, double* outArray );
	void	pulseMeasure( __int32 comp, double beg, double end, __int32 hist, __int32 n, double* tlevel,
				double* outArray );
	void	pulseNegativePeak( __int32 comp, double beg, double end, double* outArray );
	void	pulsePeakFind( __int32 comp, double beg, double end, double relAmp, double fract, double* outArray );
	double	pulsePeriod( __int32 comp, double beg, double end, __int32 numSamples );
	void	pulsePositivePeak( __int32 comp, double beg, double end, double* outArray );
	void	pulsePulseAmplitude( __int32 comp, double beg, double end, __int32 nAverage, __int32 n,
				double* outArray );
	void	pulseRiseTime( __int32 comp, double beg, double end, double top, double bottom, __int32 n,
				double* tlevel, double* outArray );

    // Waveform concatenation.
    void    Concat(CJNIWaveform& JNIWaveformIn2, char* pszName, CJNIWaveform& JNIWaveformOut);

    // Methods to take the cosine of a waveform.
    void    Cos(void);
    void    Cos(CJNIWaveform& JNIWaveformOut);

    // Methods that find waveform crossing points.
    double* Cross(__int32 nComp, __int32 nStart, __int32 nDir, double dLevel, __int32 nNumCross,
                  __int32 nNum, __int32 nEOAA);
    void    Cross(__int32 nComp, __int32 nStart, __int32 nDir, double dLevel, __int32 nNumCross,
                  __int32 nNum, __int32 nEOAA, char* pszName, CJNIWaveform& JNIWaveformOut);

    // Singleton method to decimate (collapse) a waveform.
    void    Decimate(__int32 nDecFactor, CJNIWaveform& JNIWaveformOut);

    // Methods to encode and decode a waveform.
    void    Decode(__int32 nConv, __int32 nOptArg, CJNIWaveform& JNIWaveformOut);
    void    Encode(__int32 nConv, __int32 nOptArg, CJNIWaveform& JNIWaveformOut);

    // Methods to interleave and deinterleave waveforms.
    void    Deinterleave(__int32 nFactor, __int32 nWfType, char* pszWfsName,
                         CJNIWaveform** ppJNIWaveformsOut);
    void    Interleave(CJNIWaveform** JNIWaveformsIn, __int32 nFactor, __int32 nWfType,
                       char* pszWfName);

	// Methods which deal with finding distortion ratios, etc (ratios.cpp/JNIWaveformRatios.cpp)
	void	weightedMax( __int32 numHarmonics, double* outArray );
	void	weightedMaxFilt( CJNIWaveform & wfFilt, __int32 numHarmonics,
									__int32 fundamentalBin, double* outArray );
	void	ratiosMeas( __int32 numHarmonics, double* outArray );
	void	ratiosMeasFilt( CJNIWaveform & wfFilt, __int32 numHarmonics,
				__int32 fundamentalBin, double* outArray );
	double	imdMeas( __int32 count, double f1, double f2 );
	void	ratiosStepMeas( __int32 numHarmonics, double start, double window,
									double step, CJNIWaveform** outArray );
	void	ratiosStepMeasFilt( CJNIWaveform & wfFilt, __int32 numHarmonics, __int32 fundamentalBin,
				double start, double window, double step, CJNIWaveform** outArray );

	//	Methods to reorder the waveform
    void    reorder(__int32 inCycles, __int32 outCycles, double phase);
	void	reorder( CJNIWaveform & wfOut, __int32 inCycles, __int32 outCycles, double phase );

	//	Performs an scf_meas function
	void	scfMeas( double eps_w, double eps_ph, double startFreq, double* outArray );

    // Method to perform differentiation on a waveform.
    void    Differentiate(void);
    void    Differentiate(CJNIWaveform& JNIWaveformOut);

    // Method to perform digital correlation.
    void    DigitalCorrelation(CJNIWaveform& JNIWaveformCorr, __int32 nBitMask, double dOffset,
                               double* pdCorrIDX, __int32* pnStatus);

	// Method to do a "sinc_interp" (sincinterp.cpp/JNIWaveformSincInterp.cpp)
	void	sincInterp( __int32 interpFactor, __int32 filterLen, CJNIWaveform & wfOut );

	// Splices a waveform with another waveform
	void	splice( CJNIWaveform & wfToSpliceWith, CJNIWaveform & wfOut );

	// Splits a waveform into two
	void	split( CJNIWaveform & wfOut1, CJNIWaveform & wfOut2 );

	// Performs a square root operation on a waveform
	void	sqrt( CJNIWaveform & wfOut );

	// Method to do a sr measure
	double srMeas( __int32 component );

    // Singleton method to determine the effective bits of resolution of an ADC
    double  EnobMeas(double dFullScale, double dEPSW, double dEPSPh);

    // Methods to raise a constant to a waveform power.
    void    Exp(double dBase);
    void    Exp(double dBase, CJNIWaveform& JNIWaveformOut);

	// Method to do a step pad calculation
	void	stepPad( double start, double window, double step, CJNIWaveform & wfOut );

	// Method which deals with calculating a taper
	void	Taper( __int32 wd, double fract, CJNIWaveform & wfOut );

	// Method for a teMeas calc
	void	teMeas( __int32 comp, double offset, double threshold, __int32 numCycles, bool rising,
				__int32* numCyclesOut, double* outArray );

	// Methods dealing with various waveform measures
	void	tdMeas( __int32 comp1, double trigger1, bool rising1, CJNIWaveform & wfMeas, __int32 comp2,
				double  trigger2, bool rising2, double* delay );
	void	tiMeas( __int32 comp, double offset, double trigger, bool rising, double* index );
	void	trtfMeas( __int32 comp, double highTrigger, double lowTrigger, bool rising, double* rfTime );
	void	tsMeas( __int32 comp, double trigger, double offset, bool rising, double settleTime,
				double deltaT, double zone, double delta, double* result );
	void	twMeas( __int32 comp, double trigger1, bool rising1, double trigger2, bool rising2, double* width );

	// Methods that deal with multiplexing and demultiplexing of waveforms...
	void    demuxNew(__int32 nCount, WAVEFORM** ppWf, __int32* pMasks, __int32 nType, char* pszName);
	void    muxNew(
        __int32 nBitsPerSample, __int32 nMUXFactor, bool bLSBFirst, __int32 nType, char* pszName,
        CJNIWaveform& jniWfOut
	);

    // Methods that deal with non-circular convolution and correlation
    void    FConvolution(void);
    void    FConvolution(CJNIWaveform& JNIWaveform);
    void    FConvolution(CJNIWaveform& JNIWaveformIn2, CJNIWaveform& JNIWaveformOut);

    void    FCorrelation(void);
    void    FCorrelation(CJNIWaveform& JNIWaveform);
    void    FCorrelation(CJNIWaveform& JNIWaveformIn2, CJNIWaveform& JNIWaveformOut);

    // Singleton method to calculate discrete Fourier transform.
    void    FFT(CJNIWaveform& JNIWaveformOut);

    // Methods to convert from time domain waveforms to frequency domain waveforms.
    void    FFTFiltNew(CJNIWaveform& JNIWaveformFilter, CJNIWaveform& JNIWaveformOut);
    void    FreqFiltNew(CJNIWaveform& JNIWaveformFilter, CJNIWaveform& JNIWaveformOut);
    void    FreqNew(CJNIWaveform& JNIWaveformOut);
    void    FreqMagFiltNew(CJNIWaveform& JNIWaveformFilter, CJNIWaveform& JNIWaveformOut);
    void    FreqMagNew(CJNIWaveform& JNIWaveformOut);
    void    LenFFTNew(__int32 nLen, CJNIWaveform& JNIWaveformOut);

	// Methods that calculate the log of a waveform, returning another
    // (possibly the same) waveform.
    void    log(double dBase);
	void	log( double base, CJNIWaveform & wfOut );

	//	Calculates the kaiser waveform based on the input parameters
	void	Kaiser( __int32 comp, double per, double att, CJNIWaveform & wfOut );

	//	Method that does a bunch of calculations
	void	inlDnlSineMeasNew( double fullScale, double actualAmp, __int32 missingCodeThreshold,
				double* err, __int32* missingCodes, CJNIWaveform** wfOutArray );

	//	Method to calculate the inverse Discrete Fourier Transform
	void	Ifft( CJNIWaveform & wfOut );

	//	Converts a Histogram waveform to a different kind of waveform
	void	histogram( __int32 type, bool bZero, CJNIWaveform & wfOut );

    // Method to perform group delay and frequency response from step input.
    void    GroupDelayNew(CJNIWaveform& JNIWaveformRef, double dBWLimit, char* pszGdWfName,
                          CJNIWaveform& JNIWaveformGroupDelay, char* pszFrWfName,
                          CJNIWaveform& JNIWaveformFreqResp);
                          
 // Method for writing waveforms to persistent storage for stil format options
 void    WriteSTILWaveformToFile(char* pszFilename, bool bOutput, __int32 nNumBits,
                                    double dScale, double dOffset, __int32 nInterleaveBitOrder,
                                    __int32 nEncodeType);

private:
	jobject getMarkersIterator (jobject waveform);
	void addMarkerData(mk_list * markerList, jobject marker);
};

#endif // _JNIWAVEFORM_H_2E49D605_A96A_405a_A9D8_B8339BBF3F26_INCLUDED_

