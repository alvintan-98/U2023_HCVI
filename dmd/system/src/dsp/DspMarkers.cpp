#include <float.h>
#include "DspMarkers.h"
#include <string>
#include <vector>
extern "C" {
    #include "tekspd.h"
};

DspMarkers::DspMarkers() : m_markers(NULL)
{
    // Initialize an empty marker list...
    if (Mk_createMarkerList(&m_markers) == FATAL) { // bad...
	throw(
	    DspMarkersCreationException(
		"DspMarkers::DspMarkers: construction failed"
	    )
	);
    }
}

DspMarkers::DspMarkers(struct mk_list& markers)
{
    // Associate new marker list with us...
    m_markers = &markers;
}

DspMarkers::DspMarkers(const DspMarkers& markers)
{
    // Create a copy of the marker list associated with the DspMarkers object
    // passed to us...
    if (Mk_copyList(markers.m_markers,&m_markers) == FATAL) { // bad...
	throw(
	    DspMarkersCreationException(
		"DspMarkers::DspMarkers: copy construction failed"
	    )
	);
    }
}

DspMarkers::~DspMarkers()
{
    // Reclaim any list...
    free();
}

DspError::ErrorType DspMarkers::free()
{
    DspError::ErrorType rc = DspError::makeErrorCode(DspError::Success);

    // Reclaim any list...
    if (m_markers) {
	if (
	    DSP_SUCCESS(
		rc = static_cast<DspError::ErrorType>(Mk_deleteList(m_markers))
	    )
	) {
	    m_markers = NULL;
	}
    }

    return (rc);
}

