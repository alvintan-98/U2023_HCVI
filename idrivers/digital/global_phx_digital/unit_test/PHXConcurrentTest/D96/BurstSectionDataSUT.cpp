#include <unit_test/LtxSutMacros.h>


#include <UnisonDriver.h>
#include <RunTimeData.hxx>

#include <time.h>
#include "burst_section_data.h"

int SetSectionData[]  = { 0, 1, 2, 4, 5, 3 };
int ReadSectionData[] = { 1, 2, 4, 5, 3, 2, 1, 5, 4, 0};

bool BurstStarted[]    = {  true,  true,  true,  true, false,  true };
bool BurstDone[]       = { false, false, false, false,  true, false };
bool timeoutOccurred[] = { false, false, false,  true,  true, false };
bool resultValid[]     = {  true, false,  true, false,  true, false };

// default values
bool BurstStartedDefault = false;
bool BurstDoneDefault = false;
bool timeoutOccurredDefault = false;
bool resultValidDefault = false;
UTLBurstExecSupport burstSupport;


TEST(BurstSupportData)
{
    std::cout << "Start of  tests" << std::endl;
    // check defaults, set initial data
    std::cout << "Check defaults then set data" << std::endl;
    {
        D96::BURST_SECTION_DATA *bsd = D96::BURST_SECTION_DATA::GetInstance();

        CHECK( bsd->burstStarted() == BurstStartedDefault );
        CHECK( bsd->burstDone() == BurstDoneDefault );
        CHECK( bsd->timeoutOccurred() == timeoutOccurredDefault );
        CHECK( bsd->resultValid() == resultValidDefault );
        CHECK( bsd->burstSupport() != 0 );  // ensure it is not null
        burstSupport = bsd->burstSupport();
    }
    for (int ii = 0; ii < sizeof(SetSectionData)/sizeof(int); ii++ ) {

        int activeSectionNum = SetSectionData[ii];
        ev_RunTime.SetActiveSection(activeSectionNum);

        D96::BURST_SECTION_DATA *bsd = D96::BURST_SECTION_DATA::GetInstance();

        CHECK( bsd->burstStarted() == BurstStartedDefault );
        CHECK( bsd->burstDone() == BurstDoneDefault );
        CHECK( bsd->timeoutOccurred() == timeoutOccurredDefault );
        CHECK( bsd->resultValid() == resultValidDefault );
        CHECK( bsd->burstSupport() != 0 );  // ensure it is not null
        if ( ii > 0 ) {
            CHECK( bsd->burstSupport() == burstSupport );  // ensure it is not null
        }

        bsd->burstStarted( BurstStarted[activeSectionNum] );
        bsd->burstDone( BurstDone[activeSectionNum] );
        bsd->timeoutOccurred( timeoutOccurred[activeSectionNum] );
        bsd->resultValid( resultValid[activeSectionNum] );
    }

    // verify data set above
    std::cout << "verify data set above" << std::endl;

    for (int ii = 0; ii < sizeof(ReadSectionData)/sizeof(int); ii++) {

        int activeSectionNum = ReadSectionData[ii];
        ev_RunTime.SetActiveSection(activeSectionNum);

        D96::BURST_SECTION_DATA *bsd = D96::BURST_SECTION_DATA::GetInstance();

        CHECK( bsd->burstStarted() == BurstStarted[activeSectionNum] );
        CHECK( bsd->burstDone() == BurstDone[activeSectionNum] );
        CHECK( bsd->timeoutOccurred() == timeoutOccurred[activeSectionNum] );
        CHECK( bsd->resultValid() == resultValid[activeSectionNum] );
    }

    //interleaved reads/writes at different locations
    std::cout << "interleaved read/write at different locations" << std::endl;

    for (int ii = 0; ii < sizeof(SetSectionData)/sizeof(int); ii++) {

        int activeSectionNum = SetSectionData[ii];
        ev_RunTime.SetActiveSection(activeSectionNum);

        D96::BURST_SECTION_DATA *bsd = D96::BURST_SECTION_DATA::GetInstance();

        CHECK( bsd->burstStarted() == BurstStarted[activeSectionNum] );
        CHECK( bsd->burstDone() == BurstDone[activeSectionNum] );
        CHECK( bsd->timeoutOccurred() == timeoutOccurred[activeSectionNum] );
        CHECK( bsd->resultValid() == resultValid[activeSectionNum] );

        bsd->burstStarted( BurstStarted[ReadSectionData[activeSectionNum]] );
        bsd->burstDone( BurstDone[ReadSectionData[activeSectionNum]] );
        bsd->timeoutOccurred( timeoutOccurred[ReadSectionData[activeSectionNum]] );
        bsd->resultValid( resultValid[ReadSectionData[activeSectionNum]] );
    }
    std::cout << "verify data writen above in a different order" << std::endl;

    for (int ii = 0; ii < sizeof(SetSectionData)/sizeof(int); ii++) {

        int activeSectionNum = ReadSectionData[ii];
        ev_RunTime.SetActiveSection(activeSectionNum);

        D96::BURST_SECTION_DATA *bsd1 = D96::BURST_SECTION_DATA::GetInstance();

        int data = ReadSectionData[ activeSectionNum ];
        CHECK( bsd1->burstStarted() == BurstStarted[data] );
        CHECK( bsd1->burstDone() == BurstDone[data] );
        CHECK( bsd1->timeoutOccurred() == timeoutOccurred[data] );
        CHECK( bsd1->resultValid() == resultValid[data] );
    }
    std::cout << "End of test" << std::endl;
} 


SIMPLE_RUN_ALL()


