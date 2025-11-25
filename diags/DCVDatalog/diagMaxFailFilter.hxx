// Singleton which controls the datalog MaxFail counter
// (fails == failing datalogs)
////////////////////////////////////////////////////////////

#ifndef DiagMaxFailFilter_hxx
#define DiagMaxFailFilter_hxx

namespace DCV {

class DiagMaxFailFilter
{
	DiagMaxFailFilter();

	static unsigned int   m_count;          // Number of datalogs so far
	static bool           m_terminated;     // Terminate message has been output

public:


	~DiagMaxFailFilter() {}

	static void reset();

	// Returns true if this measurement should be datalogged.
	// Call this exactly once per failing measurement.
	static bool outputLineOk();

};

}; // end namespace DCV

#endif

