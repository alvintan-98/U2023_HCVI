////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) COHU   2022
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Joao Mendes (jsmendes)
// Module:      UTL_RFDSPRecorder.cpp
// Created:     11/9/22
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              11/9/22   JM   Initial implementation jsmendes_U1909_SPR_188847
//______________________________________________________________________________
//
////////////////////////////////////////////////////////////////////////////////

#include <unistd.h>
#include <unit_test/LtxSutMacros.h>
#include <UTL_RFDSPRecorder.h>
#include <stdio.h>
#include <sys/types.h>
#include <dirent.h>
#include <sys/stat.h>
using namespace std;


TEST (Recording)
{
    UTL_RFDSPRecordList *recList = UTL_RFDSPRecordList::GetInstance();
    
    //terminate recording, should wipe out list and turn recording off
    recList->terminateRecording();
    
    //recording is OFF, should not add new entry
    recList->addRFDSPRecord(8.192e6, 2097.15e6, 16, 16, "USER", "MyTestID1", false, "suggestion", 0, 9);
    
    CHECK_EQUAL(0, recList->getNumRecords());
    CHECK_EQUAL(false, recList->amIRecording());
    
    //turn recording on
    recList->prepareToRecord();
    
    //recording is ON, should add new entries
    recList->addRFDSPRecord(8.192e6, 2097.15e6, 16, 16, "USER", "MyTestID1", false, "suggestion", 0, 9);
    recList->addRFDSPRecord(10.24e6, 1966.08e6, 12, 16, "USER", "MyTestID1", false, "suggestion", 1, 9);
    
    CHECK_EQUAL(2, recList->getNumRecords());
    CHECK_EQUAL(true, recList->amIRecording());
    
    //terminate recording, should wipe out list
    recList->terminateRecording();
    
    CHECK_EQUAL(0, recList->getNumRecords());
    CHECK_EQUAL(false, recList->amIRecording());
}

TEST (RecordGettersAndSetters)
{
    UTL_RFDSPRecordList *recList = UTL_RFDSPRecordList::GetInstance();
    
    //turn recording on
    recList->prepareToRecord();
    
    //should be empty record list
    CHECK_EQUAL(0, recList->getNumRecords());
    
    //a sample record
    double sampleRate = 10.24e6;
    double converterRate = 1966.08e6;
    double decADC = 12;
    double decFPGA = 16;
    string msrType = "USER";
    string testID = "TestID1";
    bool resyncNeeded = false;
    string suggestionText = "suggestion";
    unsigned groupNo = 0;
    unsigned instrumentSlot = 9;

    //add to record list
    recList->addRFDSPRecord(sampleRate, converterRate, decADC, decFPGA, msrType, testID, resyncNeeded, suggestionText, groupNo, instrumentSlot);   

    CHECK_EQUAL(1, recList->getNumRecords());
    
    UTL_RFDSPRecord* myRec = recList->GetRFDSPRecord(0);
    
    // UTL_RFDSPRecord getters
    CHECK_EQUAL(sampleRate,     myRec->getSampleRate());
    CHECK_EQUAL(converterRate,  myRec->getConverterRate());
    CHECK_EQUAL(decADC,         myRec->getDecimationADC());
    CHECK_EQUAL(decFPGA,        myRec->getDecimationFPGA());
    CHECK_EQUAL(msrType,        myRec->getMeasureType());
    CHECK_EQUAL(testID,         myRec->getTestID());
    CHECK_EQUAL(resyncNeeded,   myRec->getResyncNeeded());
    CHECK_EQUAL(suggestionText, myRec->getSuggestionText());
    CHECK_EQUAL(instrumentSlot, myRec->getInstrumentSlot());
    
    // UTL_RFDSPRecord setters
    myRec->setSampleRate(sampleRate + 1e6);
    myRec->setConverterRate(converterRate + 1e6);
    myRec->setDecimationADC(decADC + 2);
    myRec->setDecimationFPGA(decFPGA + 2);
    myRec->setMeasureType("CW");
    myRec->setTestID("TestID1_updated");
    myRec->setResyncNeeded(true);
    myRec->setSuggestionText("suggestion_updated");
    myRec->setInstrumentSlot(instrumentSlot+1);
    
    //check that values were updated
    CHECK_EQUAL(sampleRate + 1e6,     myRec->getSampleRate());
    CHECK_EQUAL(converterRate + 1e6,  myRec->getConverterRate());
    CHECK_EQUAL(decADC + 2,           myRec->getDecimationADC());
    CHECK_EQUAL(decFPGA + 2,          myRec->getDecimationFPGA());
    CHECK_EQUAL("CW",                 myRec->getMeasureType());
    CHECK_EQUAL("TestID1_updated",    myRec->getTestID());
    CHECK_EQUAL(true,                 myRec->getResyncNeeded());
    CHECK_EQUAL("suggestion_updated", myRec->getSuggestionText());
    CHECK_EQUAL(instrumentSlot+1,     myRec->getInstrumentSlot());
    
    recList->terminateRecording();

    CHECK_EQUAL(0, recList->getNumRecords());
}


SIMPLE_RUN_ALL()
                                                      

