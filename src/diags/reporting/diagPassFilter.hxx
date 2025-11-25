// Controls DCV datalogging for passing measurements
// Combines the Dlist On/Off/FailsOnly control
// with the MaxLineFilter
// All methods are static; no need for new().
////////////////////////////////////////////////////////////

#ifndef DiagPassFilter_hxx
#define DiagPassFilter_hxx

#include "diagMaxLineFilter.hxx"    // for DiagMaxLineFilter

namespace DCV {

class DiagPassFilter
{
	DiagPassFilter();

public:


	~DiagPassFilter() {}

	// Returns true if this measurement should be datalogged.
	// Call this exactly once per failing measurement.
	static bool outputLineOk();


private:
	static DiagMaxLineFilter* maxLineFilt;
};

}; // end namespace DCV

#endif

