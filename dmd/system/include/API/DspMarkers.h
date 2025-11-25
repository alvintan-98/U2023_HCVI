#ifndef	_DSPMARKERS_H_
#define	_DSPMARKERS_H_


#include "DspError.h"
#include "DspException.h"

// Forward reference the dsp marker list type - we don't want to actually pull
// in its definition here, just in the implementation file. This is so that
// users of this class are not dependent on dsp header files...
struct mk_list;

//--------------------------------------------------------------------------
// Exception classes that can be thrown by the DspMarkers implementation
//

class DspMarkersCreationException : public DspException
{
  public:
    DspMarkersCreationException(const std::string& errMsg)
      : DspException(
	    (errMsg.empty()) ? std::string("markers creation failed") : errMsg
	)
    {
    }
};

//
//--------------------------------------------------------------------------

//--------------------------------------------------------------------------
// NOTE: The implementation below is temporary until we actually need a
// valid marker implementation.
//--------------------------------------------------------------------------

class DspMarkers
{
  public:

    //========================================================================
    // Marker list creation/destruction methods
    //========================================================================

    DspMarkers();
    DspMarkers(const DspMarkers& markers);
    ~DspMarkers();
  private:
    // A list of markers...
    mutable struct mk_list* m_markers;

    // Constructor creating a DspMarkers object instance based on the dsp
    // marker list passed in...
    DspMarkers(struct mk_list& markers);

    // Free this instance of the associated marker list by deleting it...
    DspError::ErrorType free();

    // Accessor function to retrieve the pointer to the list of markers...
    struct mk_list* getMarkers() const { return (m_markers); }

    friend class DspWaveform;
};

#endif

