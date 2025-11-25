#ifndef	_DSPWAVEFORM_H_
#define	_DSPWAVEFORM_H_
 
#include <string>
#include <vector>
 
#include "DspError.h"
#include "DspException.h"
#include "DspObservable.h"
#include "DspUtil.h"
#include <cstring>

class DspMarkers;

// Forward reference the dsp waveform type - we don't want to actually pull
// in its definition here, just in the implementation file. This is so that
// users of this class are not dependent on 'C' dsp header files.
struct waveform;


/**
 *  Exception classes that can be thrown by the DspWaveform implementation
 */
class DspWaveformCreationException : public DspException
{
  public:
    DspWaveformCreationException(const std::string& errMsg)
      : DspException(
	    (errMsg.empty()) ? std::string("waveform creation failed") : errMsg
	)
    {
    }
};

//
//--------------------------------------------------------------------------

/**
 * \page detaileddescription Detailed Description
 * The functions described in this section are for the DSP Library API's that
 * contain C++ wrappers. Each of these wrappers has an underlying 'c' function
 * that is fully documented in the file:
 * @see file:///usr/dmd/current/system/doc/manuals/pdfs/DSP_Lib.pdf for details of each underlying 'c' coded DSP function 
 * \section waveformterminology Waveform Elements
 * All DSP waveforms contain the following common elements:
 * \n     1. scale factor - The sampling interval between sample points.
 * \n     2. offset factor - The number representing the time from the 
 *           coordinate system origin to the first data element.
 * \n     3. array size - The number of samples in the data array.
 * \section waveformtargetparam Waveform Target Parameter Description 
 * In all of the DspWaveform methods that specify a waveform target parameter
 * there are three options that can be chosen:
 * \n
 * \n     1. The waveform associated with this instance will be updated
 *           so that the results of the operation becomes the new data for
 *           the waveform. This is specified by either not passing a
 *           target waveform argument or specifying the DspWaveform**
 *           argument to be NULL.
 * \n   
 * \n     2. The class implementation can be made to create a waveform of
 *           the correct type and size to contain the results of the
 *           operation being performed. The pointer to this DspWaveform
 *           instance is written to the DspWaveform* pointer that is
 *           owned by the caller. This operating mode is specified by
 *           passing a valid pointer to a DspWaveform* pointer variable
 *           whose value has been set to NULL.
 * \n   
 * \n     3. The class implementation will return the results of the
 *           operation on this class instance's waveform in a target
 *           waveform that has been created previously by the caller and is
 *           owned by the caller. This operating mode is specified by
 *           passing a valid pointer to a DspWaveform* pointer variable
 *           whose value has been set to a valid DspWaveform* pointer.
 * \n
 * \n NOTE: The comment block for the methods will specify if the method
 *  implementation does not currently allow for specification of the target
 *  to itself.
 * \section typicalexample Typical Example 
 *  An example of how to use the DspWaveform class is shown below. In this
 *  example a sine wave is assumed to have been captured into an array of doubles.
 *  This array is used to construct a DspWaveform and then the scfMeas method is 
 *  applied to it in order to measure the amplitude, offset, frequency and phase of
 *  the sine wave.
 * \code
double sin_arr[1024]; // Should contain sine-like waveform data
DspWaveform* sineWf1 = new DspWaveform( );
sineWf1->create(1024, 	// # of samples in waveform
	DspWaveform::wftRRect,	// Real rectangular waveform type
	sin_arr,	// array containing sine-like waveform data
	"sineWf1"); 	// DspWaveform name

double scf_ampl, scf_offset, scf_freq, scf_phase;
DspError::ErrorType err;
if ((err = sineWf1->scfMeas(
	1.0e-3,
	1.0e-3,
	0.0,
	scf_ampl,
	scf_offset,
	scf_freq,
	scf_phase)) != 0)
   std::cout << DspError::getErrorDesc(err) << std::endl;
\endcode
 */

/**
 *  The DspWaveform class defines the methods for DSP waveform analysis
 *  \n
 *  @see \ref detaileddescription
 */
class DspWaveform : public DspObservable
{
  public:
   /**
    * Define the waveform types that can be created.
    */
    enum WaveformType {
	wftRRect = 0,		// 1 double component
	wftCRect,		// 2 double components (REAL,IMAGINARY)
	wftPolar,		// 2 double components (MAGNITUDE,PHASE)
	wftRLong,		// 1 integer component
    };

   /**
    * Define the component types that can be addressed.
    */
    enum WaveformComponent {
	wfcAll = -1,		// an alias for specifying all components
	wfcValue = 0,		// value component for rrect,rlong
	wfcReal = 2,		// real component for crect
	wfcImag = 3,		// imaginary component for crect
	wfcMag = 4,		// magnitude component for polar
	wfcPhase = 5		// phase component for polar
    };

   /**
    * Define the different change flags that can be signaled to observers.
    */
    enum Changed {
	changedAll = -1,	// all waveform attributes have changed
	changedNone = DspChanged::changedNone, // no waveform attributes have changed
	changedType = 1,	// waveform type has changed
	changedData,		// waveform data has changed
	changedName,		// waveform name has changed
	changedXUnits,		// waveform x units has changed
	changedYUnits,		// waveform y units has changed
	changedPhaseUnits,	// waveform phase units has changed
	changedXScale,		// waveform scale in x has changed
	changedXOffset,		// waveform offset in x has changed
	changedMarkerList	// waveform marker list has changed
    };

   /**
    * Define the various boolean operations that may be performed on a waveform.
    */
    enum BooleanOp {
	boXor = 997,		// apply bitmask using xor semantics
	boOr = 998,		// apply bitmask using or semantics
	boAnd = 999		// apply bitmask using and semantics
    };

   /**
    * Define values for left and right directions - used for shifting in
    * either direction or for searching in some functions.
    */
    enum Direction {
	dirLeft = 0,		// go left
	dirRight = 1		// go right
    };

   /**
    * The types of conversions that may be done during waveform encode or
    * decode.
    */
    enum EncodeDecodeConversion {
	edcNaturalBinary = 0,
	edcOnesComp,		// One's complement coding
	edcCompOnesComp,	// Complement one's complement number
	edcModOnesComp,		// Modified one's complement number
	edcTwosComp,		// Two's complement
	edcCompTwosComp,	// Complemented two's complement coding
	edcSignMag,		// Sign magnitude number
	edcCompSignMag,		// Complemented sign magnitude number
	edcModSignMag,		// Modified sign magnitude number
	edcOffsetBinary,	// Offset binary number
	edcCompOffsetBinary,	// Complement offset binary number
	edcBcdCode,		// Binary-coded-decimal coding
	edcGrayCode,		// Gray coding
	edcMuLaw,		// Mu-Law coding
	edcALaw			// A-Law coding
    };

   /**
    * The type of histogram to produce when creating a histogram from the
    * data points of a waveform.
    */  
    enum HistogramType {
	htNormal = 1,
	htWeighted
    };

   /**
    * Windowing function types used for functions such as 'taper'.
    */
    enum WindowingFunction {
	wfRectangular = 0,
	wfTriangular,
	wfHanning,
	wfHamming,
	wfBlackman,
	wfFlatTop
    };

   /**
    * PulseFractionalLevels
    */
	struct PulseFractionalLevels
	{
		double proximal;
		double mesial;
		double distal;

		PulseFractionalLevels()
			:proximal(0),mesial(0),distal(0)
		{
		}

		PulseFractionalLevels(double* arr)
			:proximal(*(arr+0)),mesial(*(arr+1)),distal(*(arr+2))
		{
		}

		operator double*()
		{
			double* pDoubles = new double[sizeof(PulseFractionalLevels) / sizeof(double)];
			*(pDoubles+0) = proximal;
			*(pDoubles+1) = mesial;
			*(pDoubles+2) = distal;

			return pDoubles;
		}
	};

   /**
    * Params for pls_calc and pls_meas wrappers.
    */
	struct PulseParams
	{
		double pulseAmplitude;
		double risetime;
		double risingProximaltime;
		double risingMesialtime;
		double risingDistaltime;
		double falltime;
		double fallingDistaltime;
		double fallingMesialtime;
		double fallingProximaltime;
		double dutyFactor;
		double periodOrPulseWidth;

		PulseParams()
			:pulseAmplitude(0), 
			risetime(0),
			risingProximaltime(0),
			risingMesialtime(0),
			risingDistaltime(0),
			falltime(0),
			fallingDistaltime(0),
			fallingMesialtime(0),
			fallingProximaltime(0),
			dutyFactor(0),
			periodOrPulseWidth(0)
		{
		}

		PulseParams(double* arr)
			:pulseAmplitude(*(arr+0)),
			risetime(*(arr+1)),
			risingProximaltime(*(arr+2)),
			risingMesialtime(*(arr+3)),
			risingDistaltime(*(arr+4)),
			falltime(*(arr+5)),
			fallingDistaltime(*(arr+6)),
			fallingMesialtime(*(arr+7)),
			fallingProximaltime(*(arr+8)),
			dutyFactor(*(arr+9)),
			periodOrPulseWidth(*(arr+10))
		{
		}
	};
	
	/**
    * Params for pls_ftime and pls_rtime wrappers.
    */
	struct PulseFtimeRtimeParams
	{
		double risetime;
		double risingProximaltime;
		double risingMesialtime;
		double risingDistaltime;
	

		PulseFtimeRtimeParams()
			:risetime(0),
			risingProximaltime(0),
			risingMesialtime(0),
			risingDistaltime(0)
		{
		}

		PulseFtimeRtimeParams(double* arr)
			:risetime(*(arr+0)),
			risingProximaltime(*(arr + 1)),
			risingMesialtime(*(arr + 2)),
			risingDistaltime(*(arr + 3))
		{
		}
	};
	
    //========================================================================
    // Waveform creation/destruction methods
    //========================================================================

   /**
    * Default constructor - constructs an instance that has no associated
    * waveform and no associated markers.
    */
    DspWaveform();

   /**
    * Constructor that will create a waveform from the content of an
    * AWAV formatted file. Any markers associated with the waveform will also
    * be read and owned by the instance (ie: its lifetime determined by
    * this DspWaveform instance's lifetime).
    */
    DspWaveform(
	// An absolute or relative pathname to an AWAV formatted file.
	const std::string& awavFilePathName
    );

   /**
    * Constructor that will create a waveform of the specified attributes. The
    * DspMarkers instance, if not NULL, will be owned by this DspWaveform
    * instance (ie: its lifetime determined by this DspWaveform instance's
    * lifetime).
    */
    DspWaveform(
	unsigned int wfPoints,		// # points in the waveform
	WaveformType wfType,		// waveform data type
	const std::string& wfName,	// name associated with the waveform
	bool wfInit = true,		// true: to initialize waveform points to 0
	DspMarkers* wfMarkers = NULL	// markers associated with the waveform
    );

   /**
    * Constructor that will create a waveform of the specified attributes and
    * initialize it from the integer data array passed by the caller. Note that
    * the waveform type is implicitly assumed to be wftRLong since integer
    * data is being passed.
    *
    * NOTE: The array passed to the instance is considered to be owned by
    * the caller but used by the DspWaveform instance for the life of the
    * instance. The caller should not delete the array passed here until the
    * DspWaveform instance is destoyed or the free method has been called
    * on the instance.
    */
    DspWaveform(
	unsigned int wfPoints,		// # points in the waveform
	const std::string& wfName,	// name associated with the waveform
	int* wfData,			// array of initial integer waveform data
	DspMarkers* wfMarkers = NULL	// markers associated with the waveform
    );

    /**
    * Constructor that will create a waveform of the specified attributes and
    * initialized from the integer vector passed by the caller. Note that
    * the waveform type is implicitly assumed to be wftRLong since integer
    * data is being passed. This method differs from the constructor above
    * in that it accepts an STL vector instead of a C array.
    *
    * NOTE: The vector passed to the instance is considered to be owned by
    * the caller but used by the DspWaveform instance for the life of the
    * instance. The caller should not delete the vector passed here until the
    * DspWaveform instance is destroyed or the free method has been called
    * on the instance.
    */
   DspWaveform(
	const std::string& wfName,	// name associated with the waveform
	std::vector<int>& wfData,	// vector of initial integer waveform data
	DspMarkers* wfMarkers = NULL	// markers associated with the waveform
    );

   /**
    * Constructor that will create a waveform of the specified attributes and
    * initialized from the double data array passed by the caller. Note that
    * the waveform type cannot be specified as wftRLong since the array data
    * being passed is double data.
    *
    * NOTE: The array passed to the instance is considered to be owned by
    * the caller but used by the DspWaveform instance for the life of the
    * instance. The caller should not delete the array passed here until the
    * DspWaveform instance is destroyed or the free method has been called
    * on the instance.
    */
    DspWaveform(
	unsigned int wfPoints,		// # points in the waveform
	WaveformType wfType,		// type of the points of the waveform
	const std::string& wfName,	// name associated with the waveform
	double* wfData,			// array of initial double waveform data
	DspMarkers* wfMarkers = NULL	// markers associated with the waveform
    );

    /**
    * Constructor that will create a waveform of the specified attributes and
    * initialized from the double data vector passed by the caller. Note that
    * the waveform type cannot be specified as wftRLong since the vector data
    * being passed is double data. This method differs from the constructor
    * above in that it accepts an STL vector instead of a C array.
    *
    * NOTE: The vector passed to the instance is considered to be owned by
    * the caller but used by the DspWaveform instance for the life of the
    * instance. The caller should not delete the vector passed here until the
    * DspWaveform instance is destructed or the free method has been called
    * on the instance!
    */
   DspWaveform(
	WaveformType wfType,		// type of the points of the waveform
	const std::string& wfName,	// name associated with the waveform
	std::vector<double>& wfData,	// vector of intial double waveform data
	DspMarkers* wfMarkers = NULL	// markers associated with the waveform
    );

   /**
    * Copy constructor - implements a "deep" copy of the DspWaveform instance
    * passed as the argument.
    */
    DspWaveform(
	// A read only reference to the DspWaveform instance to copy.
	const DspWaveform& right
    );

   /**
    * Destructor.
    */
    virtual ~DspWaveform();
	
   /**
    * Create a dsp waveform with the specified attributes. This dsp waveform
    * will be associated with this objects instance.
    */
    DspError::ErrorType create(
	unsigned int wfPoints,		// # points in the waveform
	WaveformType wfType,		// type of the points of the waveform
	const std::string& wfName,	// name associated with the waveform
	bool wfInit = true		// true: init waveform points to 0
    );

   /**
    * Create a dsp waveform with the specified attributes using the data
    * array parameter. Since the data is composed of doubles, the waveform
    * type must also be specified since there are several waveform types that
    * utilize double data. The caller must ensure that the lifetime of the
    * data array is at least as long as the lifetime of this instance's use of
    * the data. This dsp waveform will be associated with this objects
    * instance.
    */
    DspError::ErrorType create(
	unsigned int wfPoints,		// # points in the waveform
	WaveformType wfType,		// type of the points of the waveform
	double* wfData,			// array of intial waveform data
	const std::string& wfName	// name associated with the waveform
    );

    /**
    * Create a dsp waveform with the specified attributes using the data
    * array paremeter. Since the data is composed of integers, the waveform
    * type is assumed to be wftRLong. The caller must ensure that the
    * lifetime of the data array is at least as long as the lifetime of this
    * instance's use of the data. This dsp waveform will be associated with
    * this objects instance.
    */
   DspError::ErrorType create(
	unsigned int wfPoints,		// # points in the waveform
	int* wfData,			// array of initial waveform data
	const std::string& wfName	// name associated with the waveform
    );

   /**
    * An operator that allows assignment of one DspWaveform instance to
    * another. The "copy" is deep.
    */
    DspWaveform& operator= (
	// A read only reference to a DspWaveform instance to be copied to
	// this DspWaveform instance.
	const DspWaveform& right
    );

   /**
    * Free the dsp waveform previously associated with this instance.
    * Afterwards, this instance will not be bound to a valid DspWaveform
    * instance. Any DspMarkers object associated with this waveform
    * instance will also be deleted.
    */
    DspError::ErrorType free();

    /**
    * Retrieve the waveform's unique id.
    */
   unsigned int getuid() const
    {
	return (m_uid);
    }

    /**
    * Retrieve the waveform's change count.
    */
   unsigned short getChangeCount() const
    {
	return (m_changeCount);
    }

    /**
    * Update the change counter for the waveform. Normally this is not needed,
    * but if the client gets a pointer to the waveform data and modifies it
    * independently, the client should call this method after it is done with 
    * making modifications.
    */
   void setChanged()
    {
	m_changeCount++;
    }

    //========================================================================
    // Waveform attribute set/get methods
    //========================================================================

    /**
    * A casting operator that provides access to the underlying DspWaveform
    * associated with this DspWaveform instance.
    */
   operator struct waveform*()
    {
	return (m_wf);
    }
   /**
    * Get a pointer to the waveform data. This pointer points to double
    * data if the waveform type is of type wftRRect, wftCRect, or wftPolar.
    * Otherwise, a null pointer is returned.
    */
    double* getDoubleDataPtr();
   /**
    * Get the value of a component of one element of the waveform data associated
    * with this instance. The data is always returned as a double value even
    * if the waveform is of type wftRLong.
    */
    DspError::ErrorType getData(
	// The index of the waveform point being queried.
	int nIndex,
	// The component of the point to query.
	WaveformComponent component,
	// A reference to the double memory location that will receive the
	// component value.
	double& value
    ) const; 

   /**
    * Set the value of a component of one element of the waveform data associated
    * with this instance. The double data passed in is converted to integer data
    * if the waveform is of type wftRLong.
    */
    DspError::ErrorType setData(
	// The index to the waveform point being set.
	int nIndex,
	// The component of the point to set.
	WaveformComponent component,
	// The new component value.
	double value
    ); 

    /**
    * Get the name associated with the waveform.
    */
   std::string getName() const;

   /**
    * Set the name to be associated with the waveform.
    */
   std::string setName(
	// The new waveform name.
	const std::string& wfName
    );

   /**
    * Return the waveform type.
    */
    WaveformType getType() const;

   /**
    * Return the number of waveform data array elements.
    */
    int getElementCount() const;
   /**
    * Return the number of waveform data array points.
    */
    int getPointCount() const;

   /**
    * Get the x units of the waveform.
    */
    std::string getXUnits() const;
   /**
    * Getthe y units of the waveform.
    */
    std::string getYUnits() const;

    /**
     * Multipy the data points in this instance's waveform by a constant,
     * returning the results as updated values in the target waveform.
     * @param constValue double constant
     * @param ppTarget : \ref waveformtargetparam
     * @return DspError::ErrorType
     *     
     * @see \ref typicalexample
     */
    DspError::ErrorType mult(double constValue, DspWaveform** ppTarget = NULL);
	
    /**
     * Divide the data points in this instance's waveform by a constant,
     * returning the results as updated values in the target waveform.
     * @param constValue double constant
     * @param ppTarget : \ref waveformtargetparam
     * @return DspError::ErrorType
     *     
     * @see \ref typicalexample
     */
   DspError::ErrorType div(double constValue, DspWaveform** ppTarget = NULL);

    /**
     * Clip a component of the waveform data to not exceed a constant value. If
     * the component is specified as wfcAll then all components of the waveform
     * will be clipped.
     *
     * The target waveform will be this waveform instance if ppTarget == NULL.
     * If this instance is not the target, then the target waveform must be of
     * the same waveform type as this instance except that it is permissible to
     * promote a wftRLong waveform to a wftRRect waveform.
     * @see file:///usr/dmd/current/system/doc/manuals/pdfs/DSP_Lib.pdf <b>wc_clip</b> for details of this function
     * @param clipValue the clipping constant
     * @param component the waveform component to process
     * @param ppTarget : \ref waveformtargetparam
     * @return DspError::ErrorType
     *     
     * @see \ref typicalexample
     */
   DspError::ErrorType clip(
	double clipValue, WaveformComponent component,
	DspWaveform** ppTarget = NULL
    );


    /**
     * Clip a component of the waveform data to be between 2 constant values. If
     * the component is specified as wfcAll then all components of the waveform
     * will be clipped.
     *
     * The target waveform will be this waveform instance if ppTarget == NULL.
     * If this instance is not the target, then the target waveform must be of
     * the same waveform type as this instance except that it is permissible to
     * promote a wftRLong waveform to a wftRRect waveform.
     * @param clipValueLo the lower clipping constant
     * @param clipValueHi the upper clipping constant
     * @param component the waveform component to process
     * @param ppTarget : \ref waveformtargetparam
     * @return DspError::ErrorType
     *     
     * @see \ref typicalexample
     */
    DspError::ErrorType biClip(
	double clipValueLo, double clipValueHi, WaveformComponent component,
	DspWaveform** ppTarget = NULL
    );

    /**
     * Multipy the components of this instance's waveform by the components of
     * the multiplying waveform, returning the results as updated values in the
     * target waveform.
     * @param wfMult multiplying waveform
     * @param ppTarget : \ref waveformtargetparam
     * @return DspError::ErrorType
     *     
     * @see \ref typicalexample
     */
    DspError::ErrorType mult(
	DspWaveform& wfMult, DspWaveform** ppTarget = NULL
    );
	
    /**
     * Clip the components of this instance's waveform by the components of
     * the clipping waveform, returning the results as updated values in the
     * target waveform.
     * @see file:///usr/dmd/current/system/doc/manuals/pdfs/DSP_Lib.pdf <b>wf_clip</b> for details of this function
     * @param wfClip clipping waveform
     * @param component the waveform component to process
     * @param ppTarget : \ref waveformtargetparam
     * @return DspError::ErrorType
     *     
     * @see \ref typicalexample
     */
   DspError::ErrorType clip(
	DspWaveform& wfClip, WaveformComponent component,
	DspWaveform** ppTarget = NULL
    );

    /**
     * Clip the components of this instance's waveform by the components of
     * the lower and upper clipping waveforms, returning the results as updated
     * values in the target waveform.
     * @param wfClipLo the lower clipping waveform
     * @param wfClipHi the upper clipping waveform
     * @param component the waveform component to process
     * @param ppTarget : \ref waveformtargetparam
     * @return DspError::ErrorType
     *     
     * @see \ref typicalexample
     */
   DspError::ErrorType biClip(
	DspWaveform& wfClipLo, DspWaveform& wfClipHi,
	WaveformComponent component, DspWaveform** ppTarget = NULL
    );
   

    /**
     * Normalize (scale) the data of this instance's waveform so that all data
     * values are in the range of 0 to 1.0 returning the results as updated
     * values in the target waveform.
     *
     * @param ppTarget : \ref waveformtargetparam
     * @arg Operation to self DISALLOWED if self is a wftRLong waveform.
     * @return DspError::ErrorType
     *     
     * @see \ref typicalexample
     */
    DspError::ErrorType norm(DspWaveform** ppTarget = NULL);
	
    /**
     * Write this instance's waveform data to a file in AWAV format.
     * @param awavFilePathName string of the file name to open including any .awav extension
     * @param isAscii (TRUE by default) if TRUE writes the information in AWAV format in ASCII.
     * If FALSE writes the information in a waveform data structure out to a file in AWAV format.

     * @return DspError::ErrorType
     *     
     * @see \ref typicalexample
     */
    DspError::ErrorType writeAwavFile(
	const std::string& awavFilePathName, bool isAscii = true
    ) const;

    /**
     * Read an AWAV formatted file and initialize this instance with
     * the waveform data from that file.
     *
     * NOTE: If there are markers defined in the awav file they will be read
     * in and a DspMarkers instance will be created. This waveform instance
     * will not reclaim the DspMarkers instance when destroyed. The
     * responsibility for reclamation of the DspMarkers instance is left to
     * a higher level entity.
     * @param awavFilePathName file path name
     * @return DspError::ErrorType
     *     
     * @see \ref typicalexample
     */
    DspError::ErrorType readAwavFile(const std::string& awavFilePathName);
	

    /**
     * Calculate the noise, SNR, SDR & SNDR of this instance's waveform. You
     * may specify NULL for the pointer for an argument if you do not need
     * that particular information.
     * @see file:///usr/dmd/current/system/doc/manuals/pdfs/DSP_Lib.pdf <b>ratios_meas</b> for details of this function     
     * @param numHarmonics the number of harmonics to be included in distortion
     * @arg if -1, all unaliased harmonics are included in distortion
     * @arg if 0, no harmonics are included in distortion
     * @param rmsNoise RMS noise will be stored (dB)
     * @param SNR signal to noise ratio will be stored (dB)
     * @param SDR signal to distortion ratio will be stored (dB)
     * @param SNDR signal to noise + distortion ratio will be stored (dB)
     * @param magFund magnitude of the fundamental will be stored
     * @param dcOffset DC offset will be stored
     * @return DspError::ErrorType
     *     
     * @see \ref typicalexample
     */
    DspError::ErrorType ratiosMeas(
	int numHarmonics, double* rmsNoise, double* SNR, double* SDR,
	double* SNDR, double* magFund, double* dcOffset
    ) const;
	

    /**
     * Calculate the Fast Fourier Transform of this instance's time-domain
     * waveform, returning the result in the target frequencey-domain waveform.
     * If this instance's data size is not a power of two, a Discrete Transform
     * is performed. Notice that the FFT result is half the peak voltage of this
     * instance's waveform.
     * @see file:///usr/dmd/current/system/doc/manuals/pdfs/DSP_Lib.pdf <b>fft</b> for details of this function  
     *
     * @param ppTarget output waveform
     * @arg Operation to self DISALLOWED
     * @return DspError::ErrorType
     *     
     * @see \ref typicalexample
     */
    DspError::ErrorType fft(DspWaveform** ppTarget);

    /**
     * Calculate the inverse Fast Fourier Transform of this instance's 
     * frequency-domain waveform, returning the result in the target time-domain 
     * waveform. If this instance's data size is an integral multiple of two,
     * the Fast Fourier Transform is used.  Otherwise the Discete Fourier
     * Transform is used. Notice that the IFFT result is double the peak voltage of this
     * instance's waveform.
     * @see file:///usr/dmd/current/system/doc/manuals/pdfs/DSP_Lib.pdf <b>ifft</b> for details of this function  
     *
     * @param bOdd show odd or even length time-domain of output waveform 
     * is desired for CRECT to RRECT transform. 
     * Will not affect for CRECT to CRECT transform
     * @param ppTarget output waveform
     * @arg Operation to self DISALLOWED
     * @return DspError::ErrorType
     *     
     * @see \ref typicalexample
     */
    DspError::ErrorType ifft(bool bOdd, DspWaveform** ppTarget);

    /**
     * Convert this instance's waveform data in wftCRect format to an
     * output waveform in wftPolar format. The formulas used are as follows:
     * \n polarMag = sqrt(rectReal<SUP>2</SUP> + rectImag<SUP>2</SUP>)
     * \n polarPhase = atan2(rectImag, rectReal)
     * @see file:///usr/dmd/current/system/doc/manuals/pdfs/DSP_Lib.pdf <b>polar</b> for details of this function  
     *
     * @param ppTarget output waveform
     * @arg Operation to self DISALLOWED
     * @return DspError::ErrorType
     *     
     * @see \ref typicalexample
     */
    DspError::ErrorType crect2polar(DspWaveform** ppTarget);

    /**
     * Convert this instance's waveform data in wftPolar format to an
     * output waveform in wftCRect format.  The formulas used are as follows:
     * \n rectReal = polarMag * cos(polarPhase)
     * \n rectImag = polarMag * sin(polarPhase)
     * @see file:///usr/dmd/current/system/doc/manuals/pdfs/DSP_Lib.pdf <b>rectang</b> for details of this function  
     *
     * @param ppTarget output waveform
     * @arg Operation to self DISALLOWED
     * @return DspError::ErrorType
     *     
     * @see \ref typicalexample
     */
    DspError::ErrorType polar2crect(DspWaveform** ppTarget);

    /**
     * Find the mean, standard deviation, variance, and rms value of this
     * instance's waveform. You may specify NULL for the pointer for an 
     * argument if you do not need that particular information.
     * @see file:///usr/dmd/current/system/doc/manuals/pdfs/DSP_Lib.pdf <b>mean_std_meas</b> for details of this function  
     * 
     * @param component the waveform component to measure
     * @param mean will be stored the mean of instance waveform
     * @param std will be stored the standard deviation of instance waveform
     * @param var will be stored the variance of instance waveform
     * @param rms will be stored the root-mean-square of instance waveform
     * @return DspError::ErrorType
     *     
     * @see \ref typicalexample
     */
    DspError::ErrorType meanStdMeas(
	WaveformComponent component, double* mean, double* std, double* var,
	double* rms
    ) const;

    /**
     * Find the mean, standard deviation, variance, and rms value of a subset of
     * the data of this instance's waveform. You may specify NULL for the
     * pointer for an argument if you do not need that particular information.
     * @see file:///usr/dmd/current/system/doc/manuals/pdfs/DSP_Lib.pdf <b>mean_std_idx_meas</b> for details of this function  
     *
     * @param component the waveform component to measure
     * @param start the index from which to start measuring the statistics
     * @param stop the index at which to stop measuring the statistics
     * @param mean will be stored the mean of instance waveform segment
     * @param std will be stored the standard deviation of instance waveform segment
     * @param var will be stored the variance of instance waveform segment
     * @param rms will be stored the root-mean-square of instance waveform segment
     * @return DspError::ErrorType
     *     
     * @see \ref typicalexample
     */
    DspError::ErrorType meanStdIdxMeas(
	WaveformComponent component, int start, int stop, double* mean,
	double* std, double* var, double* rms
    ) const;

    /**
     * Find the min,max values (and their locations) of this instance's
     * waveform. You may specify NULL for the pointer for an argument if you
     * do not need that particular information.
     * @see file:///usr/dmd/current/system/doc/manuals/pdfs/DSP_Lib.pdf <b>min_max_meas</b> for details of this function  
     *
     * @param component the waveform component to measure
     * @param minVal the largest value of instance waveform
     * @param maxVal the smallest value of instance waveform
     * @param minLoc the first index where maxVal occured
     * @param maxLoc the first index where minVal occured
     * @return DspError::ErrorType
     *     
     * @see \ref typicalexample
     */
    DspError::ErrorType minMaxMeas(
	WaveformComponent component, double* minVal, double* maxVal,
	int* minLoc, int* maxLoc
    ) const;

    /**
     * Find the min,max values (and their locations) of a subset of
     * the data of this instance's waveform. You may specify NULL for a
     * pointer for an argument if you do not need that particular information.
     * @see file:///usr/dmd/current/system/doc/manuals/pdfs/DSP_Lib.pdf <b>min_max_idx_meas</b> for details of this function  
     *
     * @param component the waveform component to measure
     * @param start the index to start the search from
     * @param stop the ending index
     * @param minVal the largest value of instance waveform segment
     * @param maxVal the smallest value of instance waveform segment
     * @param minLoc the first index where minVal is occured
     * @param maxLoc the first index where maxVal is occured
     * @return DspError::ErrorType
     *     
     * @see \ref typicalexample
     */
    DspError::ErrorType minMaxIdxMeas(
	WaveformComponent component, int start, int stop,
	double* minVal, double* maxVal, int* minLoc, int* maxLoc
    ) const;


/////////       New wrappers start       ///////    
/////////       First priopity          ///////

    /**
     * Calculates group delay and frequency response from a step response input.
     * It takes a single step from the DUT output along with a single step from
     * the source-to-digitizer path without the DUT (i.e., input-to-output shorted).
     * It converts each step into an impulse using differentiation. From this point,
     * it performs frequency domain analysis to get amplitude and phase information.
     * Both the amplitude and phase are corrected for any input amplitude and 
     * phase response.
     * @n NOTE: Both the output waverform and the reference waveform must be
     * single-step waveforms (i.e., not a complete pulse, only one edge).
     * @see file:///usr/dmd/current/system/doc/manuals/pdfs/DSP_Lib.pdf <b>group_delay</b> for details of this function  
     * @param outWf step waveform of the DUT output
     * @param refWf step waveform of the DUT input
     * @param bwLimit bandwidth limit to apply to the frequency domain data. Use
     * 0.0 to apply no bandwidth limit.
     * @param grpDlyWfName the name of the following Group Delay waveform
     * @param grpDlyWf Group Delay waveform with a bandwidth limit of bwLimit,
     * in terms of seconds.
     * @param freqResWfName the name of the following Frequency Response waveform
     * @param freqResWf Frequency Response waveform in terms of dB, referenced to 0 dB.
     * @return DspError::ErrorType
     *     
     * @see \ref typicalexample
     */
friend    DspError::ErrorType groupDelay(
    DspWaveform& outWf, 
    DspWaveform& refWf,
    double bwLimit,
    const std::string& grpDlyWfName,
    DspWaveform*& grpDlyWf,
    const std::string& freqResWfName,
    DspWaveform*& freqResWf
    );
    
    /**
     * Compute differential and integral nonlinearity of an ADC using a linear histogram.
     * Given an array of histogram segments, this function combines the specified
     * number of segments waveform segments into a linear histogram waveform. It
     * calculates the differential and integral nonlinearity waveforms. Finally, it computes
     * the offset (i.e., zero scale) and gain (i.e., full scale) errors using the linear
     * histogram waveform.
     * @see file:///usr/dmd/current/system/doc/manuals/pdfs/DSP_Lib.pdf <b>inl_dnl_ramp_meas</b> for details of this function  
     * @param nbrSegs the number of waveforms in linWf.
     * @param linWf a vector of RLONG waveforms made up of the captured linear
     * ramp segments. 
     * @arg CONDITION All of these waveforms must be the same length
     * @param nbrBits the number of bits of the ADC that produced linWf.
     * @param count  the number of times each ramp was sampled.
     * @param rampMag the magnitude of the ramp segments used to stimulate the ADC
     * @param vref the reference voltage of the ADC (+ref to -ref)
     * @param awgVos the starting voltage of the AWG ramp
     * @param retHistWf a waveform made up of the waveform segments in the linWf array.
     * @param retDnlWf the differential nonlinearity error for all codes
     * @param retInlWf  the integral nonlinearity error for all codes
     * @param retOffsetError the returned offset (i.e., "zero scale") error 
     * @param retGainError the returned gain (i.e., "full scale") error
     * @return DspError::ErrorType
     *     
     * @see \ref typicalexample
     */
friend    DspError::ErrorType inlDnlRampMeas(
    unsigned int nbrSegs,
    const std::vector<DspWaveform>&	linWf, 
    unsigned int nbrBits,
    unsigned int count,
    double rampMag,
    double vref,
    double awgVos,
    DspWaveform& retHistWf,
    DspWaveform& retDnlWf,
    DspWaveform& retInlWf,
    double& retOffsetError,
    double& retGainError
    );


    // Some wrappers get vector type arguments.
    // The wrappers erase all elements from the output vectors and return null-size 
    // vectors if dsp functions are finished unsuccessfully.  
    
    /**
     * Deinterleave a source waveform into one or more destination waveforms.
     * @see file:///usr/dmd/current/system/doc/manuals/pdfs/DSP_Lib.pdf <b>deinterleave_wf_to_wf</b> for details of this function  
     * @param interleaveFactor the number of destination waveforms to be produced.
     * @arg 1 - this function becomes a copy of this instance's waveform
     * @arg > 1 - will create interleaveFactor number of waveforms in outWfs
     * @param outWfType output waveform type (RLONG or RRECT only)
     * @param outWfNames output waveform basename. An integer, beginning with
     * zero will be appended to the end of this name for each output waveform
     * created.
     * @arg - NULL to name them "deInterleave0", "deInterleave1" etc.   
     * @param outWfs interleaveFactor output waveforms. Each waveform is this 
     * instance's size divided by the interleaveFactor.
     * @return DspError::ErrorType
     *     
     * @see \ref typicalexample
     */
    DspError::ErrorType deinterleaveWf2Wf(
    int interleaveFactor,
    WaveformType outWfType,
    const std::string& outWfNames,
    std::vector<DspWaveform*>& outWfs
    );


    /**
     * Interleave one or more source waveforms into one destination DspWaveform whose
     * instance is created and returned by this function.
     * @see file:///usr/dmd/current/system/doc/manuals/pdfs/DSP_Lib.pdf <b>interleave_wf_to_wf</b> for details of this function       
     * @param interleaveFactor the number of source waveforms in the inWfs vector, to 
     * produce the returned DspWaveform.
     * @arg 1 - this function becomes a copy of the input waveform 
     * @arg > 1 - will create one waveform from multiple input waveforms.
     * @param inWfs input waveforms 
     * @arg CONDITION must be the same size and a mixture of RLONG's and RRECT's.
     * @param outWfType output waveform type (RLONG or RRECT)
     * @param outWfName output waveform name 
     * @return DspError::ErrorType
     *     
     * @see \ref typicalexample
     */
    DspError::ErrorType interleaveWf2Wf(
    int interleaveFactor,
    const std::vector<const DspWaveform*>&	inWfs, 
    WaveformType outWfType,
    const std::string& outWfName
    );    
    
    /**
     * Extract magnitude and phase from time-domain waveform.
     * @see file:///usr/dmd/current/system/doc/manuals/pdfs/DSP_Lib.pdf <b>mag_meas</b> for details of this function       
     * @param filter the digital filter waveform
     * @arg RRECT - represents a time-domain filter of arbitrary length
     * @arg CRECT or POLAR - represents a frequency-domain version of the time-domain
     * filter, and (size of filter) = ((size of this instance waveform)/2)+1.
     * @arg NULL - no filtering is performed.
     * @param count The number of elements (magnitude and/or phase) that are to be returned.
     * @arg CONDITION <= 120 - if both magArray and phaseArray are to be returned.
     * @arg CONDITION <= 240 - if only one of magArray or phaseArray are to be returned.
     * @param binArray An array of integers that represents the indices of the
     * frequency domain bins. The magnitude and phase information for these bins is returned.
     * @param magArray An array of doubles to be filled with the magnitudes
     * @param phaseArray An array of doubles to be filled with the phases
     * @return DspError::ErrorType
     *     
     * @see \ref typicalexample
     */
   DspError::ErrorType magMeas(
    DspWaveform& filter,
    int count,
    const std::vector<int>&	binArray, 
    std::vector<double>&	magArray, 
    std::vector<double>&	phaseArray
    ) const;
    
     /**
      * This routine calculates the median value (50th percentile) of the comp 
      * component of this instance's waveform. The median is defined as the number
      * such that the number of values >= median is the same as the number of 
      * values <=median. With an even-length waveform, the two middle elements may
      * not be identical. In this case, the median is defined as the average of the
      * two middle elements. For example, 2 is the median of (1,2,9), and 1.5 is 
      * the median of (1,2).
      * @see file:///usr/dmd/current/system/doc/manuals/pdfs/DSP_Lib.pdf <b>median_meas</b> for details of this function       
      * @param comp the waveform component to find the median of
      * @arg VALUE - for RRECT instance
      * @arg REAL or IMAG - for CRECT instance
      * @arg MAX or POLAR - for PLOAR instance
      * @param median the resulting median value of this instance's waveform
      * @return DspError::ErrorType
     *     
     * @see \ref typicalexample
     */
   DspError::ErrorType medianMeas(
    int comp, 
    double& median
    ) const;
    
   /**
    * Multiplex this instance's data into an output waveform.
    * @n Some A/D converters store an output signal in two or more output words, for
    * example, storing a 16-bit signal in two, 8-bit words. The unpacked information
    * must be multiplexed to process the signal properly.
    * @n Note: Assumes this instance's waveform contains unpacked data and 
    * multiplexes this data into the output waveform.
    * @n Note: muxWf2Wf() and demuxWf2Wf() are NOT inverses of each another!
    * @see file:///usr/dmd/current/system/doc/manuals/pdfs/DSP_Lib.pdf <b>mux_wf_to_wf</b> for details of this function       
    * @param bitsPerSamp the number of bits used per sample. In other words, out
    * of the 32 bits per data work, how many are valid.
    * @param muxFactor the number of input data samples to be multiplexed into
    * each sample of the output waveform. The output waveform has 
    * (this instance's waveform size/muxFactor) samples. If this is not and integer, 
    * it is rounded to the next higher integer.
    * @param lsbFirst
    * @arg TRUE -  first sample contains least significant bytes.
    * @arg FALSE - first sample contains most significant bytes.
    * @param type output waveform type (RLONG or RRECT)
    * @param name the name of the output waveform
    * @param ppTarget output waveform
    * @arg Operation to self DISALLOWED
    * @return DspError::ErrorType
    *     
    * @see \ref typicalexample
    */
   DspError::ErrorType muxWf2Wf(
	int bitsPerSamp,
	int muxFactor,
	bool lsbFirst,
	int type,
	char *name,
	DspWaveform*& ppTarget
	);
    

/////////       Second priority         ///////


    /**
     * Creates a band pass finite impulse response (FIR) filter and stores the results in
     * the created output DspWaveforms ppTargetH and ppTargetExt and the peak deviation in 'dev'.
     * @see file:///usr/dmd/current/system/doc/manuals/pdfs/DSP_Lib.pdf <b>band_pass</b> for details of this function
     * @param samp_freq the sampling frequency of the waveform(s) to filter. 
     * This is the inverse of the horizonal scale.
     * @param low_freq the beginning of the band of frequencies to pass
     * @param high_freq the end of the band of frequencies to pass
     * @param length the length of the filter to create
     * @arg CONDITION - must be > 2
     * @param hName: the name of the filter waveform. (If NULL, default to "bandPass")
     * @param extName the name of the extremal frequency waveform. (If NULL, default
     * to "bandPassExt")
     * @param ppTargetH output RRECT waveform, contains the filter
     * @param ppTargetExt output RRECT waveform, holds extremal frequencies
     * @param dev the returned epeak deviation from the ideal frequency response
     * @return DspError::ErrorType
     *     
     * @see \ref typicalexample
     */
friend	DspError::ErrorType bandPass (
	double     samp_freq,
	double     low_freq,
	double     high_freq,
	int        length,
	const std::string& hName,
	const std::string& extName,
	DspWaveform*& ppTargetH,
	DspWaveform*& ppTargetExt,
	double&    dev
	);

    /**
     * Creates a band stop finite impulse response (FIR) filter and stores the results
     * in the created output DspWaveforms ppTargetH and ppTargetExt and the peak deviation in 'dev'.
     * @see file:///usr/dmd/current/system/doc/manuals/pdfs/DSP_Lib.pdf <b>band_pass</b> for details of this function
     * @param samp_freq the sampling frequency of the waveform(s) to be filtered
     * @param low_freq the beginning of the band of frequencies to stop
     * @param high_freq the end of the band of frequencies to stop
     * @param length the length of the filter to create
     * @arg CONDITION - must be > 2
     * @param hName: the name of the filter waveform. (If NULL, default to "bandStop")
     * @param extName: the name of the extremal frequency waveform. *If NULL, default
     * to "bandStopExt")
     * @param pTargetH output RRECT waveform, contains the filter
     * @param pTargetExt output RRECT waveform, holds extremal frequencies
     * @param dev the peak deviation from the ideal frequency response
     * @return DspError::ErrorType
     *     
     * @see \ref typicalexample
     */
friend	DspError::ErrorType bandStop (
	double     samp_freq,
	double     low_freq,
	double     high_freq,
	int        length,
	const std::string& hName,
	const std::string& extName,
	DspWaveform*& pTargetH,
	DspWaveform*& pTargetExt,
	double&    dev
	);


protected:
    // Create an instance of this class that is associated with the dsp
    // waveform specified. Any previous waveform and marker list associated
    // with the instance is lost. Assignment of a NULL dsp waveform is allowed
    // and creates a DspWaveform instance associated with no dsp waveform.
    DspWaveform(
	// A dsp waveform to be associated with this DspWaveform instance.
	struct waveform* wf
    );

    // An operator that allows the DspWaveform instance to encapsulate the
    // passed dsp waveform. Any previous waveform and marker list associated
    // with the instance is lost. Assignment of a NULL dsp waveform is allowed
    // and creates a DspWaveform instance associated with no dsp waveform.
    DspWaveform& operator= (
	// A dsp waveform to be associated with this DspWaveform instance.
	struct waveform* right
    );

    // A utility function that has the smarts to know how to setup a target
    // waveform for the operation being performed.
    DspError::ErrorType setTarget(
	DspWaveform**& ppTarget, unsigned int wfPoints = 0,
	WaveformType wfType = wftRRect, const std::string& wfName = "",
	bool wfInit = false
    );

    // The dsp waveform itself - this pointer will never be null except
    // under certain internal controlled circumstances.
    struct waveform* m_wf;

    // The markers associated with this waveform (there may not be any).
    DspMarkers* m_markers;

    // A pointer to our instance.
    DspWaveform* m_this;

    // A unique id for our waveform.
    unsigned int m_uid;

    // A counter that tracks the # of changes made to the waveform.
    mutable unsigned short m_changeCount;

    // A class data item that is used as a serial number for assigning a unique
    // id to each new DspWaveform object created.
    static unsigned int m_serial;
};


#endif // _DSPWAVEFORM_H_

