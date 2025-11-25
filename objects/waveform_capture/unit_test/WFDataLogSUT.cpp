////////////////////////////////////////////////////////////////////////////////
//
// Author:  Peter Reiter
// Module:  WFDataLogSUT.cpp
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxSutMacros.h>
#include "WFDataLog.hxx"
//
// Stuff a EVW_WFDataLog object with some data, then save and restore it and check the contents.
TEST(WFDataLogFile)
{
    EVW_WFDataLog* wfdlog = new (BASE_SHMINFO) EVW_WFDataLog();
    int streamNumber = 0;
    enum Streams {
        HeaderStream,
        DriveStream,
        CompareStream,
        ResponseStream,
        ScopeStream,
        NumStreams
    };
    EV_Pgid pgids[] = { 0, 0, 0, 0, 0 };
    EVW_WFCStreamType Stypes[] = { EVW_WFCHeader, EVW_WFCDrive, EVW_WFCCompare, EVW_WFCResponse, EVW_WFCAnalogWaveform };

    wfdlog -> AddStreams (NumStreams, pgids, Stypes, NULL, NULL, FALSE);

    EVW_WFStreamHdl HeaderHandle = wfdlog -> GetStream (pgids[HeaderStream], EVW_WFCHeader);
    wfdlog -> SetHeaderHandle (HeaderHandle, HeaderHandle);
    wfdlog->ShowStream (HeaderStream, HeaderHandle, TRUE);
    EVW_WFStreamHdl DriveHandle = wfdlog -> GetStream (pgids[DriveStream], EVW_WFCDrive);
    wfdlog->ShowStream (DriveStream, DriveHandle, TRUE);
    EVW_WFStreamHdl CompareHandle = wfdlog -> GetStream (pgids[CompareStream], EVW_WFCCompare);
    wfdlog->ShowStream (CompareStream, CompareHandle, TRUE);
    EVW_WFStreamHdl ResponseHandle = wfdlog -> GetStream (pgids[ResponseStream], EVW_WFCResponse);
    wfdlog->ShowStream (ResponseStream, ResponseHandle, TRUE);
    EVW_WFStreamHdl ScopeHandle = wfdlog -> GetStream (pgids[ScopeStream], EVW_WFCAnalogWaveform);
    wfdlog->ShowStream (ScopeStream, ScopeHandle, TRUE);

    // setup header stream
    struct HeaderData
    {
        boolean pass;
        int scanBit;
        const char *patName;
        int patOffset;
    } headerData[] = { 
        { TRUE,  0, "Pattern1", 0 },
        { FALSE, 1, "Pattern1", 1 },
        { TRUE,  1, "Pattern2", 2 },
        { FALSE, 0, "Pattern2", 3 },
        { TRUE,  0, "Pattern3", 4 },
    };
    const int numCycles = sizeof(headerData)/sizeof(HeaderData);
    float periods[numCycles] = { 
        100e-9, 200e-9, 300e-9, 400e-9, 500e-9
    };
    double cycleStarts[numCycles];
    double offset = 0;
    for (int cycle = 0; cycle < numCycles; offset += periods[cycle++])
        cycleStarts[cycle] = offset;

    wfdlog -> ProcessStream (HeaderHandle);   // cache the stream handle, events now directed to this stream
    wfdlog -> PreSetNumOfEvents (numCycles);          // 5 cycles
    for (unsigned int cycle = 0; cycle < numCycles; cycle++)
    {
        EVW_WFEventHdl evt_hdl = wfdlog -> PostEvent (cycleStarts[cycle], periods[cycle], cycle+1, headerData[cycle].pass);
        wfdlog->SetHeaderCycleActivePattern(evt_hdl, EVW_WF_GENERIC );
        wfdlog->SetHeaderCyclePatternLV(evt_hdl, headerData[cycle].patName, EVW_WF_CPM );
        wfdlog->SetHeaderCycleOffset(evt_hdl, headerData[cycle].patOffset, EVW_WF_CPM);
        wfdlog->SetHeaderCycleScanBit(evt_hdl, headerData[cycle].scanBit);
    }
    //
    // setup drive stream with an RZ format in each cycle
    wfdlog -> ProcessStream (DriveHandle);   // cache the stream handle
    wfdlog -> PreSetNumOfEvents (numCycles*2);          // 5 cycles
    for (int cycle = 0; cycle < numCycles; cycle++)
    {
        wfdlog->PostEvent (cycleStarts[cycle]+.25*periods[cycle], UTL_DR_H, TRUE);
        wfdlog->PostEvent (cycleStarts[cycle]+.75*periods[cycle], UTL_DR_L, TRUE);
    }

    //
    // setup compare stream with a compare high in each cycle
    wfdlog -> ProcessStream (CompareHandle);   // cache the stream handle
    wfdlog -> PreSetNumOfEvents (numCycles);          // 5 cycles
    for (int cycle = 0; cycle < numCycles; cycle++)
    {
        wfdlog->PostEvent (cycleStarts[cycle]+.5*periods[cycle], UTL_CP_H, TRUE);
    }

    //
    // setup response stream that mirrors the drive stream
    wfdlog -> ProcessStream (ResponseHandle);   // cache the stream handle
    wfdlog -> PreSetNumOfEvents (numCycles*4+1);          // 5 cycles

    wfdlog->PostEvent (0.0, UTL_DR_L, TRUE); // initial low event
    for (int cycle = 0; cycle < numCycles; cycle++)
    {
        wfdlog->PostEvent (cycleStarts[cycle]+.25*periods[cycle]-5e-9, UTL_DR_OFF, TRUE); // to tristate
        wfdlog->PostEvent (cycleStarts[cycle]+.25*periods[cycle], UTL_DR_H, TRUE); // to high
        wfdlog->PostEvent (cycleStarts[cycle]+.75*periods[cycle]-5e-9, UTL_DR_OFF, TRUE); // to tristate
        wfdlog->PostEvent (cycleStarts[cycle]+.75*periods[cycle], UTL_DR_L, TRUE); // to low
    }


    //
    // setup response stream that mirrors the drive stream
    wfdlog -> ProcessStream (ScopeHandle);   // cache the stream handle

    vector<EVW_WFCEventData> events;
    EVW_WFCEventData event;
    event.SetTime(-3.0);
    event.SetLevel(1.0);
    events.push_back(event);
    event.SetTime(-2.0);
    event.SetLevel(0.0);
    events.push_back(event);
    event.SetTime(-1.0);
    event.SetLevel(2.0);
    events.push_back(event);
    event.SetTime(0);
    event.SetLevel(0);
    events.push_back(event);
    for (int cycle = 0; cycle < numCycles; cycle++)
    {
        event.SetTime(cycleStarts[cycle]+.25*periods[cycle]-5e-9);
        event.SetLevel(1);
        events.push_back(event);
        event.SetTime(cycleStarts[cycle]+.25*periods[cycle]);
        event.SetLevel(2);
        events.push_back(event);
        event.SetTime(cycleStarts[cycle]+.75*periods[cycle]-5e-9);
        event.SetLevel(1);
        events.push_back(event);
        event.SetTime(cycleStarts[cycle]+.75*periods[cycle]);
        event.SetLevel(0);
        events.push_back(event);
    }
    wfdlog -> PreSetNumOfEvents (events.size());          // 5 cycles
    wfdlog->PostEvent(&(events.front()), events.size(), TRUE);


    // save our dlog to a file
    string name("mydlog"), file("WFCaptureDataLogCache"), path(".");
    wfdlog->SaveToCache("WFCaptureDataLogCache", ".");

    // Now delete the original dlog and replace it with a new dlog that is
    // read in from the file. 
    delete wfdlog;
    wfdlog = new(BASE_SHMINFO) EVW_WFDataLog ( (char*)name.c_str(), (char*)file.c_str(), (char*)path.c_str() );
    //
    // Verify the header stream
    EVW_WFStreamHdl VerifyHeaderHandle = wfdlog -> GetStream (pgids[HeaderStream], EVW_WFCHeader);
    wfdlog -> ProcessStream (VerifyHeaderHandle);   // cache the stream handle
    
    CHECK_EQUAL (EVW_WFCHeader, wfdlog->GetType());
    int verifyNumCycles = wfdlog->NumCycles();
    CHECK_EQUAL (numCycles, verifyNumCycles);

    int numEvents;
    EVW_WFCEventData *verifyEvents = wfdlog->GetEvents(numEvents);
    CHECK_EQUAL (numCycles, numEvents);

    double cycleStart = 0;
    for (unsigned int cycle = 0; cycle < min(numCycles, verifyNumCycles); cycle++)
    {
        CHECK_EQUAL (cycleStart, verifyEvents[cycle].GetTime());
        cycleStart += periods[cycle];
        CHECK_EQUAL (periods[cycle], verifyEvents[cycle].GetPeriod());
        CHECK_EQUAL (cycle+1, verifyEvents[cycle].GetCycleCount());
        CHECK_EQUAL ((headerData[cycle].pass == FALSE), wfdlog -> IsHeaderCycleFail(cycle));
        CHECK_EQUAL (EVW_WF_GENERIC, wfdlog -> GetHeaderCycleActivePattern(cycle));
        CHECK_EQUAL (std::string(headerData[cycle].patName), std::string(wfdlog -> GetHeaderCyclePatternByName(cycle, EVW_WF_CPM)));
        CHECK_EQUAL (headerData[cycle].scanBit, wfdlog -> GetHeaderCycleScanBit(cycle));

    }
    //
    // Verify drive stream
    wfdlog -> ProcessStream (DriveHandle);   // cache the stream handle
    CHECK_EQUAL (EVW_WFCDrive, wfdlog->GetType());
    int numDriveEvents;
    int expectNumDriveEvents = numCycles*2;
    EVW_WFCEventData *verifyDriveEvents = wfdlog->GetEvents(numDriveEvents);
    CHECK_EQUAL (expectNumDriveEvents, numDriveEvents);

    for (int cycle = 0; cycle < numCycles ; cycle++)
    {
        int eventIdx = cycle*2;
        CHECK_EQUAL (cycleStarts[cycle]+.25*periods[cycle], verifyDriveEvents[eventIdx].GetTime());
        CHECK_EQUAL (UTL_DR_H, verifyDriveEvents[eventIdx].GetStateType());
        CHECK_EQUAL (cycleStarts[cycle]+.75*periods[cycle], verifyDriveEvents[eventIdx+1].GetTime());
        CHECK_EQUAL (UTL_DR_L, verifyDriveEvents[eventIdx+1].GetStateType());
    }
    //
    // verify compare stream
    wfdlog -> ProcessStream (CompareHandle);   // cache the stream handle
    CHECK_EQUAL (EVW_WFCCompare, wfdlog->GetType());
    int numCompareEvents;
    int expectNumCompareEvents = numCycles;
    EVW_WFCEventData *verifyCompareEvents = wfdlog->GetEvents(numCompareEvents);
    CHECK_EQUAL (expectNumCompareEvents, numCompareEvents);

    for (int cycle = 0; cycle < numCycles ; cycle++)
    {
        int eventIdx = cycle;
        CHECK_EQUAL (cycleStarts[cycle]+.5*periods[cycle], verifyCompareEvents[eventIdx].GetTime());
        CHECK_EQUAL (UTL_CP_H, verifyCompareEvents[eventIdx].GetStateType());
    }
    //
    // verify response stream
    wfdlog -> ProcessStream (ResponseHandle);   // cache the stream handle
    CHECK_EQUAL (EVW_WFCResponse, wfdlog->GetType());
    int numResponseEvents;
    int expectNumResponseEvents = numCycles*4+1;
    EVW_WFCEventData *verifyResponseEvents = wfdlog->GetEvents(numResponseEvents);
    CHECK_EQUAL (expectNumResponseEvents, numResponseEvents);

    CHECK_EQUAL (0, verifyResponseEvents[0].GetTime());
    CHECK_EQUAL (UTL_DR_L, verifyResponseEvents[0].GetStateType());
    for (int cycle = 0; cycle < numCycles; cycle++)
    {
        int eventIdx = cycle*4;

        CHECK_EQUAL (cycleStarts[cycle]+.25*periods[cycle]-5e-9, verifyResponseEvents[eventIdx+1].GetTime());
        CHECK_EQUAL (UTL_DR_OFF, verifyResponseEvents[eventIdx+1].GetStateType());
        CHECK_EQUAL (cycleStarts[cycle]+.25*periods[cycle], verifyResponseEvents[eventIdx+2].GetTime());
        CHECK_EQUAL (UTL_DR_H, verifyResponseEvents[eventIdx+2].GetStateType());
        CHECK_EQUAL (cycleStarts[cycle]+.75*periods[cycle]-5e-9, verifyResponseEvents[eventIdx+3].GetTime());
        CHECK_EQUAL (UTL_DR_OFF, verifyResponseEvents[eventIdx+3].GetStateType());
        CHECK_EQUAL (cycleStarts[cycle]+.75*periods[cycle], verifyResponseEvents[eventIdx+4].GetTime());
        CHECK_EQUAL (UTL_DR_L, verifyResponseEvents[eventIdx+4].GetStateType());
    }
    //
    // verify scope stream
    wfdlog -> ProcessStream (ScopeHandle);   // cache the stream handle
    CHECK_EQUAL (EVW_WFCAnalogWaveform, wfdlog->GetType());
    int numScopeEvents;
    int expectNumScopeEvents = numCycles*4+4;
    EVW_WFCEventData *verifyScopeEvents = wfdlog->GetEvents(numScopeEvents);
    CHECK_EQUAL (expectNumScopeEvents, numScopeEvents);

    CHECK_EQUAL (-3, verifyScopeEvents[0].GetTime());
    CHECK_EQUAL (1.0, verifyScopeEvents[0].GetLevel());
    CHECK_EQUAL (-2, verifyScopeEvents[1].GetTime());
    CHECK_EQUAL (0.0, verifyScopeEvents[1].GetLevel());
    CHECK_EQUAL (-1, verifyScopeEvents[2].GetTime());
    CHECK_EQUAL (2.0, verifyScopeEvents[2].GetLevel());
    CHECK_EQUAL (0, verifyScopeEvents[3].GetTime());
    CHECK_EQUAL (0, verifyScopeEvents[3].GetLevel());
    for (int cycle = 0; cycle < numCycles; cycle++)
    {
        int eventIdx = cycle*4;

        CHECK_EQUAL (cycleStarts[cycle]+.25*periods[cycle]-5e-9, verifyScopeEvents[eventIdx+4].GetTime());
        CHECK_EQUAL (1, verifyScopeEvents[eventIdx+4].GetLevel());
        CHECK_EQUAL (cycleStarts[cycle]+.25*periods[cycle], verifyScopeEvents[eventIdx+5].GetTime());
        CHECK_EQUAL (2, verifyScopeEvents[eventIdx+5].GetLevel());
        CHECK_EQUAL (cycleStarts[cycle]+.75*periods[cycle]-5e-9, verifyScopeEvents[eventIdx+6].GetTime());
        CHECK_EQUAL (1, verifyScopeEvents[eventIdx+6].GetLevel());
        CHECK_EQUAL (cycleStarts[cycle]+.75*periods[cycle], verifyScopeEvents[eventIdx+7].GetTime());
        CHECK_EQUAL (0, verifyScopeEvents[eventIdx+7].GetLevel());
    }
    //    wfdlog->DebugDump (stdout, 1, "");

    // free memory
    delete wfdlog;
    wfdlog = NULL;
}

// *****************************************************************************

SIMPLE_RUN_ALL();


