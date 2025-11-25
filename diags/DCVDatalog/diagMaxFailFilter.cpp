// DiagMaxFailFilter
//   Decides when to stop logging fails.
//
// Counts datalog lines which have been printed
// since the counter was reset (i.e. by a Title)
//
// inc() returns true when it is time for the caller to print a message

#include "diagMaxFailFilter.hxx"
#include "DcvDlogControl.h"

using namespace DCV;

// static members
unsigned int   DiagMaxFailFilter::m_count;          // Number of datalogs so far
bool           DiagMaxFailFilter::m_terminated;     // Terminate message has been output

// constructor

DiagMaxFailFilter::DiagMaxFailFilter()
{
}


// static bool outputLineOk()

bool DiagMaxFailFilter::outputLineOk()
{
	int maxCount = DcvDlogControl::GetMaxFailsPerTitle();
    if (maxCount <= 0) {
		// max limit is disabled
		return true;
	}
	// Avoid incrementing after the limit has been reached
	unsigned int exceededCount = maxCount + 1;
    if (m_count < exceededCount) {
		m_count++;
	}
	return (m_count <= maxCount);
}


// static void reset()

void DiagMaxFailFilter::reset()
{
   m_count = 0;
   m_terminated = false;
}
