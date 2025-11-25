// Controls DCV datalogging for failing measurements
// Combines the Dlist On/Off/FailsOnly control
// with the MaxLineFilter and the MaxFailFilter
// All methods are static; no need for new().
////////////////////////////////////////////////////////////

#ifndef DiagFailFilter_hxx
#define DiagFailFilter_hxx

#include "diagMaxFailFilter.hxx"    // for DiagMaxFailFilter
#include "diagMaxLineFilter.hxx"    // for DiagMaxLineFilter

namespace DCV {

class DiagFailFilter
{
	DiagFailFilter();

public:


	~DiagFailFilter() {}

	// Returns true if this measurement should be datalogged.
	// Call this exactly once per failing measurement.
	static bool outputLineOk();


private:
	static DiagMaxFailFilter* maxFailFilt;
	static DiagMaxLineFilter* maxLineFilt;
};

}; // end namespace DCV

#endif

