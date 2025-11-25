#include "DspWaveform.h"
#include "DspMarkers.h"
#include <string>
#include <vector>
#include "DspObservableMacros.h"
extern "C" {
    #include "tekspd.h"
};
#include <limits.h>


//***********************************************************************
// CAVEAT EMPTOR
//***********************************************************************
// The preliminary logic implemented here does no or only rudimentary
// management of zoned waveforms. That means that if you zone a waveform,
// creating one or more subsequent waveforms, it is the responsibility of
// the user of these interface classes to manage the lifetimes of the parent
// and subsequent waveforms such that correct reclamation (ordering, etc)
// is conducted. A parent with unfreed subsequent waveforms cannot be freed
// by the dsp library, yet the current state of this interface allows the
// destruction of the parent.
//
// These issues will be revisited and corrected in a not too distant
// reconsideration of the logic implemented here.
//***********************************************************************

// A macro for checking for a non-null waveform and returning an error if
// the waveform is null...
#define	WF_NULL_CHECK(wf) \
    if (!wf) { \
	return ( \
	    DspError::makeErrorCode(DspError::Fatal,DspError::WaveformNull) \
	); \
    }


unsigned int DspWaveform::m_serial = 0;


DspWaveform::DspWaveform()
  : m_wf(NULL), m_markers(NULL), m_uid(m_serial++), m_changeCount(0)
{
    m_this = this;
}

DspWaveform::DspWaveform(const std::string& awavFilePathName)
  : m_wf(NULL), m_markers(NULL), m_uid(m_serial++), m_changeCount(0)
{
    m_this = this;

    // Try to create a waveform from the content of the specified AWAV
    // file...
    if (!DSP_SUCCESS(readAwavFile(awavFilePathName))) {
	throw(
	    DspWaveformCreationException(
		"DspWaveform::DspWaveform: AWAV file read failed"
	    )
	);
    }
}

DspWaveform::DspWaveform(
    unsigned int wfPoints, WaveformType wfType, const std::string& wfName,
    bool wfInit, DspMarkers* wfMarkers
)
  : m_wf(NULL), m_markers(wfMarkers), m_uid(m_serial++), m_changeCount(0)
{
    m_this = this;

    // Try to create a waveform with the specified attributes. If we fail then
    // we'll just throw an exception...
    if (!DSP_SUCCESS(create(wfPoints,wfType,wfName,wfInit))) {
	throw(
	    DspWaveformCreationException(
		"DspWaveform::DspWaveform: create failed"
	    )
	);
    }
}

DspWaveform::DspWaveform(
    unsigned int wfPoints, const std::string& wfName, int* wfData,
    DspMarkers* wfMarkers
) : m_wf(NULL), m_markers(wfMarkers), m_uid(m_serial++), m_changeCount(0)
{
    m_this = this;

    // Try to create a waveform with the specified attributes. If we fail then
    // we'll just throw an exception...
    if (!DSP_SUCCESS(create(wfPoints,wfData,wfName))) {
	throw(
	    DspWaveformCreationException(
		"DspWaveform::DspWaveform: create failed"
	    )
	);
    }
}

DspWaveform::DspWaveform(
    const std::string& wfName, std::vector<int>& wfData, DspMarkers* wfMarkers
)
  : m_wf(NULL), m_markers(wfMarkers), m_uid(m_serial++), m_changeCount(0)
{
    m_this = this;

    // Try to create a waveform with the specified attributes. If we fail then
    // we'll just throw an exception...
    if (!DSP_SUCCESS(create(wfData.size(),&wfData[0],wfName))) {
	throw(
	    DspWaveformCreationException(
		"DspWaveform::DspWaveform: create failed"
	    )
	);
    }
}

DspWaveform::DspWaveform(
    unsigned int wfPoints, WaveformType wfType, const std::string& wfName,
    double* wfData, DspMarkers* wfMarkers
)
  : m_wf(NULL), m_markers(wfMarkers), m_uid(m_serial++), m_changeCount(0)
{
    m_this = this;

    // Try to create a waveform with the specified attributes. If we fail then
    // we'll just throw an exception...
    if (!DSP_SUCCESS(create(wfPoints,wfType,wfData,wfName))) {
	throw(
	    DspWaveformCreationException(
		"DspWaveform::DspWaveform: create failed"
	    )
	);
    }
}

DspWaveform::DspWaveform(
    WaveformType wfType, const std::string& wfName, std::vector<double>& wfData,
    DspMarkers* wfMarkers
)
  : m_wf(NULL), m_markers(wfMarkers), m_uid(m_serial++), m_changeCount(0)
{
    m_this = this;

    // Try to create a waveform with the specified attributes. If we fail then
    // we'll just throw an exception...
    if (!DSP_SUCCESS(create(wfData.size(),wfType,&wfData[0],wfName))) {
	throw(
	    DspWaveformCreationException(
		"DspWaveform::DspWaveform: create failed"
	    )
	);
    }
}

DspWaveform::DspWaveform(const DspWaveform& right)
  : m_wf(NULL), m_markers(NULL), m_uid(m_serial++), m_changeCount(0)
{
    m_this = this;
    *this = right; // allow operator= to handle it!
}

DspWaveform::DspWaveform(struct waveform* wf)
  : m_wf(NULL), m_markers(NULL), m_uid(m_serial++), m_changeCount(0)
{
    m_this = this;
    *this = wf;	// allow operator= to handle it!
}

DspWaveform::~DspWaveform()
{
    // Free up any dsp waveform associated with this instance...
    free();
}


DspError::ErrorType DspWaveform::create(
    unsigned int wfPoints, WaveformType wfType, const std::string& wfName,
    bool wfInit
)
{
    DspError::ErrorType rc = DspError::makeErrorCode(DspError::Fatal);

    // Validate the waveform size. This is necessary because our clients
    // specify the number of points as an unsigned int while the dsp library
    // accepts the number of points as a signed integer value. We can't ask
    // for more than the library can deliver. In doing this validation we will
    // assume that the size of an int can only be equal or greater than the
    // size of an unsigned int (this wasn't the case for compilers 10 years
    // ago).
    if (static_cast<unsigned int>(wfPoints) <= INT_MAX) {

	// Is our instance currently associated with a DSP waveform? If so,
	// free the waveform...
	free();

	// We call different dsp functions depending on whether or not the
	// waveform array is to be initialized or not...
	rc = static_cast<DspError::ErrorType>(
	    (wfInit) ?
		create_wf(
		    wfPoints,wfType,const_cast<char*>(wfName.c_str()),&m_wf
		)
		:
		create_uninit_wf(
		    wfPoints,wfType,const_cast<char*>(wfName.c_str()),&m_wf
		)
	);
    }

    return (rc);
}

DspError::ErrorType DspWaveform::create(
    unsigned int wfPoints, WaveformType wfType, double* wfData,
    const std::string& wfName
)
{
    DspError::ErrorType rc = DspError::makeErrorCode(DspError::Fatal);

    // Validate the data pointer passed in.
    //
    // Validate the waveform size. This is necessary because our clients
    // specify the number of points as an unsigned int while the dsp library
    // accepts the number of points as a signed integer value. We can't ask
    // for more than the library can deliver. In doing this validation we will
    // assume that the size of an int can only be equal or greater than the
    // size of an unsigned int (this wasn't the case for compilers 10 years
    // ago).
    //
    // Validate waveform type (must not be wftRLong).
    //
    if (
	wfData &&
	(static_cast<unsigned int>(wfPoints) <= INT_MAX) &&
	(wfType != wftRLong)
    ) {

	// Is our instance currently associated with a DSP waveform? If so,
	// free the waveform...
	free();

	// We call different dsp functions depending on whether or not the
	// waveform array is to be initialized or not...
	rc = static_cast<DspError::ErrorType>(
	    arr_to_wf(
		wfData,wfPoints,wfType,const_cast<char*>(wfName.c_str()),&m_wf
	    )
	);
    }

    return (rc);
}

DspError::ErrorType DspWaveform::create(
    unsigned int wfPoints, int* wfData, const std::string& wfName
)
{
    DspError::ErrorType rc = DspError::makeErrorCode(DspError::Fatal);

    // Validate the data pointer passed in.
    //
    // Validate the waveform size. This is necessary because our clients
    // specify the number of points as an unsigned int while the dsp library
    // accepts the number of points as a signed integer value. We can't ask
    // for more than the library can deliver. In doing this validation we will
    // assume that the size of an int can only be equal or greater than the
    // size of an unsigned int (this wasn't the case for compilers 10 years
    // ago).
    //
    if (wfData && (static_cast<unsigned int>(wfPoints) <= INT_MAX)) {

	// Is our instance currently associated with a DSP waveform? If so,
	// free the waveform...
	free();

	// We call different dsp functions depending on whether or not the
	// waveform array is to be initialized or not...
	rc = static_cast<DspError::ErrorType>(
	    arr_to_wf(
		reinterpret_cast<double*>(wfData),wfPoints,wftRLong,
		const_cast<char*>(wfName.c_str()),&m_wf
	    )
	);
    }

    return (rc);
}

DspWaveform& DspWaveform::operator= (const DspWaveform& right)
{
    if (this==&right) return *this;
    // Free up any previously associated waveform...
	
    free();

    //
    // Perform a "deep" copy of the DspWaveform instance to assign from into
    // this instance's data...
    //

    // Create a new name for the waveform...
    std::string wfNameNew(right.getName() + "_copy");

    // Let dsp do the actual cloning...
    if (
	copy_wf(
	    right.m_wf,const_cast<char*>(wfNameNew.c_str()),&m_wf

	) > WARN
    ) { // dsp failed copy - throw an exception...

	throw(

	    DspWaveformCreationException(
		"DspWaveform::DspWaveform: operator= failed"
	    )
	);
    }

    // Clone any marker list also. This operation could throw an exception so
    // clean up any waveform cloned above too if that happens...
    if (right.m_markers) {
	try {
	    m_markers = new DspMarkers(*right.m_markers);

	}
	catch (DspMarkersCreationException&) {

	    free_wf(m_wf);
	    throw;
	}
    }

    return (*this);
}

DspWaveform& DspWaveform::operator= (struct waveform* wf)
{
    // Free up any previously associated waveform...
    free();

    // Assign dsp waveform to this instance...
    m_wf = wf;

    return (*this);
}

DspError::ErrorType DspWaveform::free()
{
    DspError::ErrorType rc = DspError::makeErrorCode(DspError::Success);

    // A waveform to free up?
    if (m_wf) { // yep...

	// Call the dsp function to free up the dsp waveform...
        rc = static_cast<DspError::ErrorType>(free_wf(m_wf));

	// Indicate no associated dsp waveform...
	m_wf = NULL;
    }

    // A marker list to free up?
    delete m_markers;
    m_markers = NULL;

    return (rc);
}

double* DspWaveform::getDoubleDataPtr()
{
    return (
	(m_wf && (wave_type(m_wf) != RLONG)) ?
	    reinterpret_cast<double*>(arr_ptr(m_wf))
	    :
	    NULL
    );
}

DspError::ErrorType DspWaveform::getData(
    int nIndex, WaveformComponent component, double& value
) const
{
    WF_NULL_CHECK(m_wf);
    return (
	static_cast<DspError::ErrorType>(read_num(m_wf,component,nIndex,&value))
    );
} 

DspError::ErrorType DspWaveform::setData(
    int nIndex, WaveformComponent component, double value
)
{
    WF_NULL_CHECK(m_wf);
    DspError::ErrorType rc = static_cast<DspError::ErrorType>(
	write_num(value,component,nIndex,m_wf)
    );
    DSP_NOTIFY_FLAG_COND(rc,changedData);
    return (rc);
} 

std::string DspWaveform::getName() const
{
    return ((m_wf) ? wave_name(m_wf) : "");
}

std::string DspWaveform::setName(const std::string& wfName)
{
    std::string oldName;

    if (m_wf) {
	oldName = wave_name(m_wf);
	wf_set_name(m_wf,const_cast<char*>(wfName.c_str()));
	DSP_NOTIFY_FLAG(changedName);
    }

    return (oldName);
}

DspWaveform::WaveformType DspWaveform::getType() const
{
    return (static_cast<WaveformType>((m_wf) ? wave_type(m_wf) : RRECT));
}

int DspWaveform::getElementCount() const
{
    return (
	(m_wf) ?
	    (
		wave_size(m_wf) <<
		(
		    (
			(wave_type(m_wf) == RLONG) || (wave_type(m_wf) == RRECT)
		    ) ? 0 : 1
		)
	    )
	    :
	    0
    );
}

int DspWaveform::getPointCount() const
{
    return ((m_wf) ? wave_size(m_wf) : 0);
}

std::string DspWaveform::getXUnits() const
{
    return ((m_wf) ? x_units(m_wf) : "");
}

std::string DspWaveform::getYUnits() const
{
    return ((m_wf) ? y_units(m_wf) : "");
}


DspError::ErrorType DspWaveform::setTarget(
    DspWaveform**& ppTarget, unsigned int wfPoints, WaveformType wfType,
    const std::string& wfName, bool wfInit
)
{
    WF_NULL_CHECK(m_wf);
    DspError::ErrorType rc = DspError::makeErrorCode(DspError::Success);

    // We have 3 major cases:
    //
    // 1. ppTarget == NULL
    //        The target waveform is this instance's waveform. There are two
    //        possible subcases:
    //
    //            a. This waveform can be operated on in-place. This is
    //               indicated when wfPoints == 0. Just set ppTarget = &m_this.
    //
    //            b. This waveform cannot be operated on in-place and the
    //               operation requires a temporary target. This is indicated
    //               when wfPoints != 0. NOTE: We do not support this case at
    //               current time and will return an error for this situation.
    //
    // 2. ppTarget != NULL and *ppTarget == NULL
    //        The target waveform is not this instance's waveform but we need
    //        to create the target waveform. We will do the following:
    //            a. Create a new waveform of specified type,size, and name.
    //            b. Assign -> to newly created waveform to *ppTarget.
    //
    // 3. ppTarget != NULL and *ppTarget != NULL
    //        The target waveform is not this instance's waveform and the
    //        target waveform is already specified. There is nothing for us
    //        to do.

    if (!ppTarget) 
    { // Case 1...
	    if (wfPoints == 0) 
	    { // operate in-place to this instance waveform...
	        ppTarget = &m_this;
	    }
	    else { // use temporary - not currently supported...
	        rc = DspError::makeErrorCode(DspError::Fatal);
	    }
    }
    else if (!*ppTarget) { // Case 2...
	    try {
	        if (wfPoints == 0) 
	        { // we use the attrs of the instance waveform...
		        wfPoints = getPointCount();
		        wfType = getType();
	        }
	        *ppTarget = new DspWaveform(wfPoints,wfType,wfName,wfInit);
	    }
	    catch (DspWaveformCreationException&) 
	    {
	        rc = DspError::makeErrorCode(DspError::Fatal);
	    }
    }

    return (rc);
}

DspError::ErrorType DspWaveform::mult(double constValue, DspWaveform** ppTarget)
{
    DspError::ErrorType rc;

    if (DSP_SUCCESS(rc = setTarget(ppTarget))) {
	rc = static_cast<DspError::ErrorType>(
	    wc_mult(m_wf,constValue,(*ppTarget)->m_wf)
	);
	DSP_NOTIFY_FLAG_OBJ_COND(rc,*ppTarget,changedData);
    }

    return (rc);
}

DspError::ErrorType DspWaveform::div(double constValue, DspWaveform** ppTarget)
{
    DspError::ErrorType rc;

    if (DSP_SUCCESS(rc = setTarget(ppTarget))) {
	rc = static_cast<DspError::ErrorType>(
	    wc_div(m_wf,constValue,(*ppTarget)->m_wf)
	);
	DSP_NOTIFY_FLAG_OBJ_COND(rc,*ppTarget,changedData);
    }

    return (rc);
}

DspError::ErrorType DspWaveform::clip(
    double clipValue, WaveformComponent component, DspWaveform** ppTarget
)
{
    DspError::ErrorType rc;

    if (DSP_SUCCESS(rc = setTarget(ppTarget))) {

	// Caller wants all components clipped?
	if (component == wfcAll) { // yes...

	    // Depending on what type of waveform we are...
	    WaveformType wft = getType();
	    switch (wft) {
		case wftRLong:
		case wftRRect: {
		    component = wfcValue;
		    break;
		}
		default: {
		    component = (wft == wftCRect) ? wfcReal : wfcMag;
		    rc = static_cast<DspError::ErrorType>(
			wc_clip(m_wf,clipValue,component,(*ppTarget)->m_wf)
		    );

		    // switch to other component;
		    component = static_cast<WaveformComponent>(component ^ 1);

		    break;
		}
	    }
	}

	// Clip any remaining component...
	if (DSP_SUCCESS(rc)) {
	    rc = static_cast<DspError::ErrorType>(
		wc_clip(m_wf,clipValue,component,(*ppTarget)->m_wf)
	    );
	    DSP_NOTIFY_FLAG_OBJ_COND(rc,*ppTarget,changedData);
	}
    }
		
    return (rc);
}

DspError::ErrorType DspWaveform::biClip(
    double clipValueLo, double clipValueHi, WaveformComponent component,
    DspWaveform** ppTarget
)
{
    DspError::ErrorType rc;

    if (DSP_SUCCESS(rc = setTarget(ppTarget))) {

	// Caller wants all components clipped?
	if (component == wfcAll) { // yes...

	    // Depending on what type of waveform we are...
	    WaveformType wft = getType();
	    switch (wft) {
		case wftRLong:
		case wftRRect: {
		    component = wfcValue;
		    break;
		}
		default: {
		    component = (wft == wftCRect) ? wfcReal : wfcMag;
		    rc = static_cast<DspError::ErrorType>(
			wc_bi_clip(
			    m_wf,clipValueLo,clipValueHi,component,
			    (*ppTarget)->m_wf
			)
		    );

		    // switch to other component;
		    component = static_cast<WaveformComponent>(component ^ 1);

		    break;
		}
	    }
	}

	// Clip any remaining component...
	if (DSP_SUCCESS(rc)) {
	    rc = static_cast<DspError::ErrorType>(
		wc_bi_clip(
		    m_wf,clipValueLo,clipValueHi,component,(*ppTarget)->m_wf
		)
	    );
	    DSP_NOTIFY_FLAG_OBJ_COND(rc,*ppTarget,changedData);
	}
    }
		
    return (rc);
}

DspError::ErrorType DspWaveform::mult(
    DspWaveform& wfMult, DspWaveform** ppTarget
)
{
    DspError::ErrorType rc;

    if (DSP_SUCCESS(rc = setTarget(ppTarget))) {
	rc = static_cast<DspError::ErrorType>(
	    wf_mult(m_wf,wfMult.m_wf,(*ppTarget)->m_wf)
	);
	DSP_NOTIFY_FLAGS_OBJ_COND(rc,*ppTarget,changedData,changedYUnits);
    }

    return (rc);
}

DspError::ErrorType DspWaveform::clip(
    DspWaveform& wfClip, WaveformComponent component, DspWaveform** ppTarget
)
{
    DspError::ErrorType rc;

    if (DSP_SUCCESS(rc = setTarget(ppTarget))) {

	// Caller wants all components clipped?
	if (component == wfcAll) { // yes...

	    // Depending on what type of waveform we are...
	    WaveformType wft = getType();
	    switch (wft) {
		case wftRLong:
		case wftRRect: {
		    component = wfcValue;
		    break;
		}
		default: {
		    component = (wft == wftCRect) ? wfcReal : wfcMag;
		    rc = static_cast<DspError::ErrorType>(
			wf_clip(m_wf,wfClip.m_wf,component,(*ppTarget)->m_wf)
		    );

		    // switch to other component;
		    component = static_cast<WaveformComponent>(component ^ 1);

		    break;
		}
	    }
	}

	// Clip any remaining component...
	if (DSP_SUCCESS(rc)) {
	    rc = static_cast<DspError::ErrorType>(
		wf_clip(m_wf,wfClip.m_wf,component,(*ppTarget)->m_wf)
	    );
	    DSP_NOTIFY_FLAG_OBJ_COND(rc,*ppTarget,changedData);
	}
    }
		
    return (rc);
}

DspError::ErrorType DspWaveform::biClip(
    DspWaveform& wfClipLo, DspWaveform& wfClipHi,
    WaveformComponent component, DspWaveform** ppTarget
)
{
    DspError::ErrorType rc;

    if (DSP_SUCCESS(rc = setTarget(ppTarget))) {

	// Caller wants all components clipped?
	if (component == wfcAll) { // yes...

	    // Depending on what type of waveform we are...
	    WaveformType wft = getType();
	    switch (wft) {
		case wftRLong:
		case wftRRect: {
		    component = wfcValue;
		    break;
		}
		default: {
		    component = (wft == wftCRect) ? wfcReal : wfcMag;
		    rc = static_cast<DspError::ErrorType>(
			wf_bi_clip(
			    m_wf,wfClipLo.m_wf,wfClipHi.m_wf,component,
			    (*ppTarget)->m_wf
			)
		    );

		    // switch to other component;
		    component = static_cast<WaveformComponent>(component ^ 1);

		    break;
		}
	    }
	}

	// Clip any remaining component...
	if (DSP_SUCCESS(rc)) {
	    rc = static_cast<DspError::ErrorType>(
		wf_bi_clip(
		    m_wf,wfClipLo.m_wf,wfClipHi.m_wf,component,(*ppTarget)->m_wf
		)
	    );
	    DSP_NOTIFY_FLAG_OBJ_COND(rc,*ppTarget,changedData);
	}
    }
		
    return (rc);
}

DspError::ErrorType DspWaveform::norm(DspWaveform** ppTarget)
{
    DspError::ErrorType rc;

    if (DSP_SUCCESS(rc = setTarget(ppTarget))) {
	rc = static_cast<DspError::ErrorType>(wf_norm(m_wf,(*ppTarget)->m_wf));
	DSP_NOTIFY_FLAG_OBJ_COND(rc,*ppTarget,changedData);
    }

    return (rc);
}

DspError::ErrorType DspWaveform::writeAwavFile(
    const std::string& awavFilePathName, bool isAscii
) const
{
    return (
	static_cast<DspError::ErrorType>(
	    (isAscii) ?
		wf_to_afile(
		    m_wf,const_cast<char*>(awavFilePathName.c_str()),
		    ((m_markers) ? (m_markers->getMarkers()) : NULL)
		)
		:
		wf_to_file(
		    m_wf,const_cast<char*>(awavFilePathName.c_str()),
		    ((m_markers) ? (m_markers->getMarkers()) : NULL)
		)
	)
    );
}

DspError::ErrorType DspWaveform::readAwavFile(
    const std::string& awavFilePathName
)
{
    // The new waveform and marker lists will be stored in the following
    // locals...
    struct waveform* wfNew = NULL;
    struct mk_list* mkList = NULL;

    // Read the file...
    DspError::ErrorType rc = static_cast<DspError::ErrorType>(
	file_to_wf(
	    const_cast<char*>(awavFilePathName.c_str()),&wfNew,&mkList
	)
    );
    if (DSP_SUCCESS(rc)) { // we read the awav file successfully...

	// Free up any current waveform associated with this instance...
	free();

	// Make the just read in waveform this instance's waveform...
	m_wf = wfNew;

	// If there was a marker list, create a DspMarker instance to
	// encapsulate it and associate it with this instance...
	if (mkList) {
	    m_markers = new DspMarkers(*mkList);
	}

	// Do observer notification - everything has changed...
	DSP_NOTIFY_FLAG(changedAll);
    }

    return (rc);
}

DspError::ErrorType DspWaveform::ratiosMeas(
    int numHarmonics, double* rmsNoise, double* SNR, double* SDR,
    double* SNDR, double* magFund, double* dcOffset
) const
{
    return (
	static_cast<DspError::ErrorType>(
	    ratios_meas(
		m_wf,numHarmonics,rmsNoise,SNR,SDR,SNDR,magFund,dcOffset
	    )
	)
    );
}

DspError::ErrorType DspWaveform::fft(DspWaveform** ppTarget)
{
    DspError::ErrorType rc;

    if (
	DSP_SUCCESS(
	    rc = setTarget(
		ppTarget,
		(
		    (getType() == wftRRect) ?
			getPointCount() : ((getPointCount() >> 1) + 1)
		),
		wftCRect
	    )
	)
    ) {
	rc = static_cast<DspError::ErrorType>(::fft_1(m_wf,(*ppTarget)->m_wf));
	DSP_NOTIFY_FLAGS_OBJ_COND(
	    rc,*ppTarget,changedData,changedXScale,changedXUnits,changedYUnits
	);
    }

    return (rc);
}

DspError::ErrorType DspWaveform::ifft(bool bOdd, DspWaveform** ppTarget)
{
    DspError::ErrorType rc;

    if (
	DSP_SUCCESS(
	    rc = setTarget(
		ppTarget,
		(
		    (getType() == wftRRect) ?
			((getPointCount() << 1) - ((bOdd) ?  1 : 2))
			:
			getPointCount()
		),
		wftCRect
	    )
	)
    ) {
	rc = static_cast<DspError::ErrorType>(::ifft_1(m_wf,(*ppTarget)->m_wf));
	DSP_NOTIFY_FLAGS_OBJ_COND(
	    rc,*ppTarget,changedData,changedXScale,changedXUnits,changedYUnits
	);
    }

    return (rc);
}

DspError::ErrorType DspWaveform::crect2polar(DspWaveform** ppTarget)
{
    DspError::ErrorType rc;

    if (DSP_SUCCESS(rc = setTarget(ppTarget,getPointCount(),wftPolar))) {
	// Call polar() will call ltx driver code instead of Diamond dps library
	// rc = static_cast<DspError::ErrorType>(polar(m_wf,(*ppTarget)->m_wf));
	rc = static_cast<DspError::ErrorType>(polar_1(m_wf,(*ppTarget)->m_wf));
	DSP_NOTIFY_FLAG_OBJ_COND(rc,*ppTarget,changedData);
    }

    return (rc);
}

DspError::ErrorType DspWaveform::polar2crect(DspWaveform** ppTarget)
{
    DspError::ErrorType rc;

    if (DSP_SUCCESS(rc = setTarget(ppTarget,getPointCount(),wftCRect))) {
	rc = static_cast<DspError::ErrorType>(rectang(m_wf,(*ppTarget)->m_wf));
	DSP_NOTIFY_FLAG_OBJ_COND(rc,*ppTarget,changedData);
    }

    return (rc);
}

DspError::ErrorType DspWaveform::meanStdMeas(
    WaveformComponent component, double* mean, double* std, double* var,
    double* rms
) const
{
    return (
	static_cast<DspError::ErrorType>(
	    mean_std_meas(m_wf,component,mean,std,var,rms)
	)
    );
}

DspError::ErrorType DspWaveform::meanStdIdxMeas(
    WaveformComponent component, int start, int stop, double* mean,
    double* std, double* var, double* rms
) const
{
    return (
	static_cast<DspError::ErrorType>(
	    mean_std_idx_meas(m_wf,component,start,stop,mean,std,var,rms)
	)
    );
}

DspError::ErrorType DspWaveform::minMaxMeas(
    WaveformComponent component, double* minVal, double* maxVal,
    int* minLoc, int* maxLoc
) const
{
    return (
	static_cast<DspError::ErrorType>(
	    min_max_meas(m_wf,component,minVal,maxVal,minLoc,maxLoc)
	)
    );
}

DspError::ErrorType DspWaveform::minMaxIdxMeas(
    WaveformComponent component, int start, int stop,
    double* minVal, double* maxVal, int* minLoc, int* maxLoc
) const
{
    return (
	static_cast<DspError::ErrorType>(
	    min_max_idx_meas(
		m_wf,component,start,stop,minVal,maxVal,minLoc,maxLoc
	    )
	)
    );
}


/////////       New wrappers start       ///////
/////////       First priopity          ///////

DspError::ErrorType DspWaveform::deinterleaveWf2Wf(
    int interleaveFactor,
    WaveformType outWfType,
    const std::string& outWfNames,
    std::vector<DspWaveform*>& outWfs
    )
{
    DspError::ErrorType rc;

    auto_ptrs<waveform*> outWfs2C (new waveform*[interleaveFactor]);
	outWfs2C.zeroize( interleaveFactor );
    
    outWfs.clear();
         
    rc = static_cast<DspError::ErrorType>
        (deinterleave_wf_to_wf(
                m_wf,
                interleaveFactor,
                outWfType, 
                const_cast<char*> (outWfNames.c_str()),
                outWfs2C
                )
        );
        
    if ( DSP_SUCCESS(rc) )
    {
	    for(int i = 0; i < interleaveFactor; ++i)
	    {
		    outWfs.push_back( new DspWaveform(outWfs2C[i]) );
	    }
	}
    
    return (rc);
}

DspError::ErrorType DspWaveform::interleaveWf2Wf(
    int interleaveFactor,
    const std::vector<const DspWaveform*>&	inWfs, 
    WaveformType outWfType,
    const std::string& outWfName
    )
{
    DspError::ErrorType rc;
    
    // interleaveFactor is equal to the number of source waveforms in the vector
    auto_ptrs<waveform*> inWfs2C (new waveform*[interleaveFactor]);
	inWfs2C.zeroize( interleaveFactor );
    
	std::vector<const DspWaveform*>::const_iterator it = inWfs.begin();
	
	for(int	i = 0; it != inWfs.end(); ++it, ++i )
	{
		inWfs2C[i] = (*it)->m_wf;
	}
         
    rc = static_cast<DspError::ErrorType>
        (interleave_wf_to_wf(
                interleaveFactor,
                inWfs2C,
                 outWfType, 
                const_cast<char*> (outWfName.c_str()),
                &m_wf
                )
        );
    
    return (rc);
}

DspError::ErrorType DspWaveform::magMeas(
    DspWaveform& filter,
    int count,
    const std::vector<int>&	binArray, 
    std::vector<double>&	magArray, 
    std::vector<double>&	phaseArray
    ) const
{
    DspError::ErrorType rc;
    
    magArray.clear();
    phaseArray.clear();
    
    int     bin_array[binArray.size()];
    double     mag_array[binArray.size()];
    double     phase_array[binArray.size()];
     
    for(int i = 0; i < count; ++i)
	{
		bin_array[i] = binArray[i];
	}
         
    rc = static_cast<DspError::ErrorType>
        (mag_meas(
                m_wf,
                filter,
                count, 
                bin_array,
                mag_array,
                phase_array
                )
        );

    if ( DSP_SUCCESS(rc) )
    {
        for(int i = 0; i < count; ++i)
	    {
		    magArray.push_back( mag_array[i] );
		    phaseArray.push_back( phase_array[i] );
	    }
	}
    
    return (rc);
}


DspError::ErrorType DspWaveform::medianMeas(
    int comp, 
    double& median
    ) const
{
    return 
    (
	    static_cast<DspError::ErrorType>
	    (
	        median_meas(
	                m_wf, 
	                comp, 
	                &median
	                )
	    )
    );
    
}

DspError::ErrorType DspWaveform::muxWf2Wf(
		int bitsPerSamp,
		int muxFactor,
		bool lsbFirst,
		int type,
		char *name,
		DspWaveform*& pTarget
)
{
    DspError::ErrorType rc;
    
    struct waveform* wf;

	BOOLEAN_t lsbFirstT;
	lsbFirstT = (BOOLEAN_t) lsbFirst;
	
    //if (DSP_SUCCESS(rc = setTarget(ppTarget)))
    //{
		rc = static_cast<DspError::ErrorType>
		(
			mux_wf_to_wf(
	            m_wf,
	            bitsPerSamp,
	            muxFactor,
	            lsbFirstT,
	            type,
	            name,
	            &wf
            )
		);

	//}
	
	if ( DSP_SUCCESS(rc) )
    {
	    pTarget = new DspWaveform(wf);
    }
	
    return (rc);
}

