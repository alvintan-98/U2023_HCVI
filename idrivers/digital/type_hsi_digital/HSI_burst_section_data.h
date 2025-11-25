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

#include "HSI_PatternExec.h"
// linkage to runtime
class UTLBurstExecSupport;
//

namespace HSI {

class BURST_SECTION_DATA
{
public:
    static BURST_SECTION_DATA *GetInstance();

    HSI_SiteBool &burstStarted( void )
    {
        return _burstStarted[_sectionNum];
    }

    HSI_SiteBool &burstDone( void )
    {
        return _burstDone[_sectionNum];
    }

    HSI_SiteBool& timeoutOccurred( void )
    {
        return _timeoutOccurred[_sectionNum];
    }

    HSI_SiteBool &resultValid( void )
    {
        return _resultValid[_sectionNum];
    }

    UTL::DigitalCollectModeS &savedCollectMode( void )
    {
        return _savedCollectMode[_sectionNum];
    }

    UTL::IntS &savedCollectSize( void )
    {
        return _savedCollectSize[_sectionNum];
    }

    void burstStarted( bool started)
    {
        _burstStarted[_sectionNum] = started;
    }

    void burstDone( bool done )
    {
        _burstDone[_sectionNum] = done;
    }
    
    void timeoutOccurred(bool flag)
    {
        _timeoutOccurred[_sectionNum] = flag;
    }
    
    void resultValid( bool flag )
    {
        _resultValid[_sectionNum] = flag;
    }
                                                
    void init( bool hwms, bool started ) {
        _burstDone[_sectionNum].SetHWMS(hwms);
        _burstStarted[_sectionNum].SetHWMS(hwms);
        _resultValid[_sectionNum].SetHWMS(hwms);
        _timeoutOccurred[_sectionNum].SetHWMS(hwms);
        _burstDone[_sectionNum] = false;
        _burstStarted[_sectionNum] = started;
        _timeoutOccurred[_sectionNum] = false;
        if (started == false) {
            _resultValid[_sectionNum] = false;
        } 
    }

private:
    int _sectionNum; 
    int _maxSectionNum;

    typedef std::vector<UTL::PinML> ListPinML;
    std::vector<HSI_SiteBool> _burstStarted;
    std::vector<HSI_SiteBool> _burstDone;
    std::vector<HSI_SiteBool> _timeoutOccurred;
    std::vector<HSI_SiteBool> _resultValid;
    std::vector<UTL::DigitalCollectModeS> _savedCollectMode;
    std::vector<UTL::IntS> _savedCollectSize;

    // constructors, destructors, and copy operator
    BURST_SECTION_DATA() : _sectionNum(0), _maxSectionNum(-1) { /* Intentionally left blank */};
    ~BURST_SECTION_DATA();
    BURST_SECTION_DATA( BURST_SECTION_DATA& );
    BURST_SECTION_DATA& operator=( BURST_SECTION_DATA& );
};

} // namespace HSI
