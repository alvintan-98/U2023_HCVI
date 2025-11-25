// Singleton which controls the datalog MaxLines counter
// (lines == total of passing+failing datalogs)
////////////////////////////////////////////////////////////

#ifndef DiagMaxLineFilter_hxx
#define DiagMaxLineFilter_hxx

namespace DCV {

class DiagMaxLineFilter
{
	DiagMaxLineFilter();

	static unsigned int   m_count;          // Number of datalogs so far
	static bool           m_terminated;     // Terminate message has been output

public:
	// create() initializes the static members,
	// if they have not already been initialized since the  most recent "kill()".
	// Returns NULL since all methods are static.
	static DiagMaxLineFilter* create();

	static void kill();
	~DiagMaxLineFilter() {}

	static void reset();

	// Returns true if this measurement should be datalogged.
	// Call this exactly once per measurement.
	static bool outputLineOk();

};

}; // end namespace DCV

#endif

