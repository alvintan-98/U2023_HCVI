#pragma once

/**********************************************************************************
* Description:
*  This class is used to buffer data during concurrent testing.
*  The section number (sectionNum) indicates which section (concurrent test) has
*  requested the services of the driver.
*
*  This class resizes its data vectors if the sectionNum is greater than what
*  has been seen before.
*  There is no function to reduce the size of the vectors.
*  If a large number of concurrent tests are expected, then the booleans could be
*  bitmapped into into one vector instead of individual ones.
*
*  This is a singleton class
*  Separate read and write accessors are provided for the data as the subscripted
*  instance is a temporary and a reference cannot be passed.
*
* Usage:
*  ... Section 1 starting
*  BURST_SECTION_DATA* bsd = BURST_SECTION_DATA::GetInstance();
*  bsd->burstDone( false );
*  ... Section 2 starting
*  BURST_SECTION_DATA* bsd = BURST_SECTION_DATA::GetInstance();
*  bsd->burstDone( false );
*  ... Section 2 ending
*  BURST_SECTION_DATA* bsd = BURST_SECTION_DATA::GetInstance();
*  bsd->burstDone( true );
*  ... Section 1 ending
*  BURST_SECTION_DATA* bsd = BURST_SECTION_DATA::GetInstance();
*  bsd->burstDone( true );
* ...
* Dependancies:
*  This class contains an explicit call to get the sectionNum value from the runtime
*  It might be desireable to replace this with a mutable call -- either by construction
*  or by an explicit call to extablish this linkage (makes testing easier and reduces
*  linkage of this class.)
**********************************************************************************/

#include "UTLBurstSupport.h"

// linkage to runtime
class UTLBurstExecSupport;
//
namespace MP_BSD {
class BURST_SECTION_DATA
{
public:
static BURST_SECTION_DATA *GetInstance();

bool burstStarted( void )
{
    return _burstStarted[_sectionNum];
}

bool burstDone( void )
{
    return _burstDone[_sectionNum];
}

bool timeoutOccurred( void )
{
    return _timeoutOccurred[_sectionNum];
}

bool resultValid( void )
{
    return _resultValid[_sectionNum];
}

bool needToCacheFails( void )
{
    return _needToCacheFails[_sectionNum];
}

unsigned int &savedBurstId( void )
{
    return _savedBurstId[_sectionNum];
}

UTLBurstExecSupport &burstSupport( void )
{
    return _burstSupport[_sectionNum];
}

UTL::DigitalCollectModeS &savedCollectMode( void )
{
    return _savedCollectMode[_sectionNum];
}

UTL::IntS &savedCollectSize( void )
{
    return _savedCollectSize[_sectionNum];
}

UTL::PatternSetup &savedSetup( void )
{
    return _savedSetup[_sectionNum];
}
UTL::PatternBurst &savedBurst( void )
{
    return _savedBurst[_sectionNum];
}

void burstStarted( bool started)
{
    _burstStarted[_sectionNum] = started;
}

void burstDone( bool done )
{
    _burstDone[_sectionNum] = done;
}

void timeoutOccurred( bool flag )
{
    _timeoutOccurred[_sectionNum] = flag;
}

void resultValid( bool flag )
{
    _resultValid[_sectionNum] = flag;
}

void needToCacheFails( bool flag )
{
    _needToCacheFails[_sectionNum] = flag;
}

void init() {
    _burstDone[_sectionNum] = false;
    _burstStarted[_sectionNum] = false;
    _resultValid[_sectionNum] = false;
    _timeoutOccurred[_sectionNum] = false;
    _needToCacheFails[_sectionNum] = false;
}

private:
    int _sectionNum;
    int _maxSectionNum;

    typedef std::vector<UTL::PinML> ListPinML;

    std::vector<bool> _burstStarted;
    std::vector<bool> _burstDone;
    std::vector<bool> _timeoutOccurred;
    std::vector<bool> _resultValid;
    std::vector<bool> _needToCacheFails;
    std::vector<unsigned int> _savedBurstId;
    std::vector<UTLBurstExecSupport> _burstSupport;
    std::vector<UTL::DigitalCollectModeS> _savedCollectMode;
    std::vector<UTL::IntS> _savedCollectSize;
    std::vector<UTL::PatternSetup> _savedSetup;
    std::vector<UTL::PatternBurst> _savedBurst;

// constructors, destructors, and copy operator
BURST_SECTION_DATA() :
        _sectionNum(0),
        _maxSectionNum(-1)
                {};
~BURST_SECTION_DATA();
BURST_SECTION_DATA( BURST_SECTION_DATA& );
BURST_SECTION_DATA& operator=( BURST_SECTION_DATA& );
};
} // namespace MP
