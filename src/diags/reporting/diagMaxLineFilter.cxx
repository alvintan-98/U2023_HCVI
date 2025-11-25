// DiagMaxLineFilter
//   Decides when to stop logging (total pass+fail)
//
// Counts datalog lines which have been printed
// since the counter was reset (i.e. by a Title)
//
// inc() returns true when it is time for the caller to print a message

#include "diagMaxLineFilter.hxx"
#include "DcvDlogControl.h"

using namespace DCV;

// static members
unsigned int   DiagMaxLineFilter::m_count;          // Number of datalogs so far
bool           DiagMaxLineFilter::m_terminated;     // Terminate message has been output

// constructor

DiagMaxLineFilter::DiagMaxLineFilter()
{
}

// static void create()

DiagMaxLineFilter* DiagMaxLineFilter::create()
{
	return 0;
}

// static void kill()

void DiagMaxLineFilter::kill()
{
	m_count       = 0;
	m_terminated  = false;
}

// static bool outputLineOk()

bool DiagMaxLineFilter::outputLineOk()
{
	int maxCount = DcvDlogControl::GetMaxLinesPerTitle();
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

void DiagMaxLineFilter::reset()
{
   m_count = 0;
   m_terminated = false;
}
