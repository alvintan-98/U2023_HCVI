/*************************************************************************
* (c) Copyright 2002-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#include <stdlib.h>
#include <WFCapture.hxx>
#include <algorithm>
using namespace std;

const int16_t LEVEL_INT_MULTIPLIER = 1000;


/* ***************************************************************************** */

EVW_WFC_Waveform::
EVW_WFC_Waveform (EV_Pgid pin) : Pin (pin)
{
}

/* ***************************************************************************** */

EVW_WFC_Waveform::
~EVW_WFC_Waveform ()
{
}

void capture_event::
init() {
    time = -1;
    max_true_level = -1;
    min_false_level = -1;
}

bool capture_event::
sameTime (const capture_event& other) const
{
    return (fabs(time - other.time) < 1e-12);
}

bool capture_event::
operator== (const capture_event& other) const
{
    return (time == other.time && max_true_level == other.max_true_level && min_false_level == other.min_false_level);
}

bool capture_event::
operator!= (const capture_event& other) const
{
    return (!operator==(other));
}

bool capture_event::
operator< (const capture_event& other) const
{
    if (time != other.time)
        return (time < other.time);
    else if (max_true_level != other.max_true_level)
        return (max_true_level < other.max_true_level);
    else if (min_false_level != other.min_false_level)
        return (min_false_level < other.min_false_level);
    return false;
}

//
// Combine events which have the same time stamp but different compare levels.
bool capture_event::
combineEvent (const capture_event& other)
{
    if (!sameTime(other))
        return false;

    if (min_false_level == -1)
        min_false_level = other.min_false_level;
    else if (other.min_false_level != -1)
        min_false_level = std::min(min_false_level, other.min_false_level);

    if (max_true_level == -1)
        max_true_level = other.max_true_level;
    else if (other.max_true_level != -1)
        max_true_level = std::max(max_true_level, other.max_true_level);

    return true;
}

ostream& operator<< (ostream& out, const capture_event &e)
{
    cout << "(" << e.time << ", min_false=" << e.min_false_level << ", max_true=" << e.max_true_level << ")";
    return out;
}

//
// We start with a vector of events that can include multiple events for each time
// offset with different levels. We want to combine these events to determine the 
// proper level for each time.

// Here's a little sample waveform for reference. 
// * = True, e.g. the comparator was switched on at that level at that point in time
// . = False, e.g. the comparator was switched off at that level at that point in time
// 
// time     0  1  2  3  4  5  6  7  8  9 10 11 12 13 14 15 16
// level4   .  .  .  .  .  .  .  .  .  .  .  .  .  .  .  .  . 
// level3   .  .  .  .  *  .  .  .  .  .  .  .  *  .  .  .  . 
// level2   .  .  .  *  *  *  .  .  .  .  .  *  *  *  .  .  . 
// level1   .  .  *  *  *  *  *  .  .  .  *  *  *  *  *  .  . 
// level0   .  *  *  *  *  *  *  *  .  *  *  *  *  *  *  *  . 
//
// Our events will look like (time, level, state), e.g. (0, 0, F), (0, 1, F), (0, 2, F), (0, 3, F), (1, 0, T), (1, 1, F), etc.
//
// There will be no events for the highest level. The calling functions add one extra level on top. This represents the state
// when the comparator was true at the highest compare level. For example, if the user specified a scope range of 0-4V, we
// program the comparator levels at 0V, 1V, 2V, 3V. If the comparator comes back true at 3V, we specify the level of
// that sample as 4V. But the drivers will never report an event at 4V because the compare levels were never programmed to 4V.
void EVW_WFC_Waveform::
CombineLevelsEvents (vector<capture_event> &outputEvents)
{
    const uint64_t levelStateInit = 0x5555; // magic number indicating uninitialized value
    // build lookup tables of the voltage levels and their indices.
    map<int, int16_t> levelToIndexMap;
    vector<int16_t> indexToLevelVec;  
    int numLevels = levelsSeen.size();
    for (set<int>::const_iterator levelsSeenIter = levelsSeen.begin(); levelsSeenIter != levelsSeen.end(); levelsSeenIter++)
    {
        indexToLevelVec.push_back(*levelsSeenIter);
        levelToIndexMap[*levelsSeenIter] = indexToLevelVec.size()-1;
    }
    // sort the input list, this will sort by time first, then levels. So after this sort
    // we can assume that events at the same time will be consecutive ordered from lowest to highest level.
    // The sort order is determined by the operator< for capture_event.
    std::sort(captureEvents.begin(), captureEvents.end());

    // initialize the output list
    outputEvents.clear();

    capture_event event;
    //
    // iterate over the input list
    for (vector<capture_event>::iterator eventIter = captureEvents.begin(); eventIter != captureEvents.end(); )
    {
        if (event.time < 0)
            event = *eventIter;
        else
            event.combineEvent(*eventIter);

        eventIter++; // advance to next event
        //
        // if we have reached the end of the list, or if the next event is at a different
        // time, then build an event for this time.
        bool isDifferentTime = true;
        bool isLastEvent = (eventIter == captureEvents.end());
        if (!isLastEvent)
            isDifferentTime = (fabs(eventIter->time - event.time) > 1e-12); // avoid floating point errors
        if (isLastEvent || isDifferentTime)
        {
            // see if the true and false levels are reverse. This shouldn't really happen if the drivers are reporting valid input
            if (event.min_false_level != -1 && event.max_true_level != -1 && event.min_false_level < event.max_true_level)
                event.min_false_level = (event.min_false_level + event.max_true_level) / 2;

            // get the index for this event's level
            int levelIndex = (event.min_false_level != -1) ? levelToIndexMap[event.min_false_level] : (levelToIndexMap[event.max_true_level]+1);

            // The output event.
            capture_event newEvent(event.time, -1, indexToLevelVec[levelIndex]);
            //
            // no need to add this event if it is the same as the previous event
            // unless it is the last event.
            capture_event previousEvent;
            if (!outputEvents.empty())
                previousEvent = outputEvents.back();

            if ((previousEvent.min_false_level != newEvent.min_false_level) || isLastEvent) // is different or the last event
            { 
                // if we have skipped some ticks (due to event compression), add the last skipped event back in.
                // This is so scope mode displays the transition at the last tick of the old level instead of the first one.
                if ((!outputEvents.empty()) && (previousEvent.time < (newEvent.time - (1.1 * m_resolution))))
                    outputEvents.push_back(capture_event((newEvent.time - m_resolution), -1, previousEvent.min_false_level));

                outputEvents.push_back(newEvent);  // add our new event
            }
            event.init();
        }
    }
}

void EVW_WFC_Waveform::
ReportWF(int pf_mask, double resolution, const std::vector<TimeStatePair>& transitionTimeStatePairs)
{
    double startTime = 0;
    if (TR_DEBUG (WF_CAPTURE, BIT_20, FALSE)) {
        startTime = ev_GetTime();
    }
    m_resolution = resolution;
    // pre-allocate space to save some time
    int newSize = captureEvents.size() + transitionTimeStatePairs.size();
    try
    {
        captureEvents.reserve(newSize);
    }
    catch (std::bad_alloc& ba)
    {
        ostringstream errMsg;
        errMsg << "WFCapture waveform generation memory allocation failure.";
        UTL_ReportError (UTL_ERR_INTERNAL, errMsg.str().c_str());
    }
    for(const TimeStatePair& timeStatePair : transitionTimeStatePairs)
    {
        capture_event event;
        event.time =  timeStatePair.first;
        // state of the sample (0=float, 1=high, 2=low). If only 1 comparator was used (1=high, 0=low)
        if (pf_mask == 3)
        {
            switch (timeStatePair.second)
            {
            case 0: // note: case 3 only happens if the user programmed VOL > VOH
            case 3: event.max_true_level = 0; event.min_false_level = 1; break;  // float: higher than low compare, lower than high compare
            case 1: event.max_true_level = 1;  break;  // high: higher than high compare
            case 2: event.min_false_level = 0; break; // low: lower than low compare
            }
        }
        else if (pf_mask == 1)
        {
            if  (timeStatePair.second == 1)
                event.max_true_level = 0;
            else
                event.min_false_level = 0;
        }
        captureEvents.push_back (event);
    }

    std::sort(captureEvents.begin(), captureEvents.end());
    if (TR_DEBUG (WF_CAPTURE, BIT_20, FALSE)) {
        cout << __PRETTY_FUNCTION__ << " elapsed time=" << (ev_GetTime()-startTime) 
             << " pf_mask=" << pf_mask <<  "resolution=" << resolution << endl;
        cout << "pin=" << Pin.GetName() << " input array="; 

        for(const TimeStatePair &timeStatePair : transitionTimeStatePairs)
            printf("wf[%.1f]=%d, ", timeStatePair.first*1e9, timeStatePair.second);
        cout << endl;
    }
}

//
//
void EVW_WFC_Waveform::
GenResponseWF(EVW_WFDataLog *LocDL, double duration)
{
    double startTime = 0;
    if (TR_DEBUG (WF_CAPTURE, BIT_20, FALSE)) {
        startTime = ev_GetTime();
    }
    // Level 0 -> low state, Level 1 -> float state (off is a proxy for float), Level 2 -> high state
    UTL_StateType evW_WFC_trans_table1[] = {    UTL_DR_L,    UTL_DR_OFF,    UTL_DR_H };
    //
    // Combine events from different levels into 1 stream
    vector<capture_event> outputEvents;
    const int16_t trilevel_vec[] = {0, 1, 2};
    levelsSeen.insert(trilevel_vec, trilevel_vec+3);
    CombineLevelsEvents (outputEvents);

    vector<EVW_WFCEventData> Events; // array that is going to be posted to LocDL
    //
    // if our events don't start at 0, insert a don't care event at 0
    if ((outputEvents.size() == 0) || outputEvents.front().time > m_resolution)
        Events.push_back(EVW_WFCEventData(short (UTL_XCARE), 0.0));
    //
    // Insert events from our event array
    for(capture_event & event : outputEvents)
    {
        UTL_StateType state = evW_WFC_trans_table1[event.min_false_level];
        Events.push_back(EVW_WFCEventData(state, event.time));
    }
    //
    // if our events end before duration, insert dont care events to fill
    double lastTime = Events.back().GetTime();
    short lastState = Events.back().GetStateType();
    if ((duration - lastTime) > m_resolution)
    {
        Events.push_back (EVW_WFCEventData(lastState, duration));
    }
    LocDL -> PostEvent (&Events.front(), Events.size(), FALSE);
    LocDL -> SetResolution(m_resolution);

    captureEvents.clear(); // free up memory, this array can get huge

    if (TR_DEBUG (WF_CAPTURE, BIT_20, FALSE)) {
        cout << __PRETTY_FUNCTION__ << " elapsed time=" << (ev_GetTime()-startTime)*1e3 << "mS duration=" << duration << endl;
        cout << "pin=" << Pin.GetName();
        for(capture_event & event : outputEvents)
        {
            cout << event << ", ";
        }
        cout << endl;
        cout << "output dlog stream=";
        for(EVW_WFCEventData & oevent : Events)
        {
            cout << oevent.GetStateType() << "@" << oevent.GetTime() << ", "; 
        }
        cout << endl;
    }
}


void EVW_WFC_Waveform::
ReportWF(int pf_mask, double resolution, double low_level, double high_level, const std::vector<TimeStatePair>& transSampleStatePairs)
{
    double startTime = 0;
    if (TR_DEBUG (WF_CAPTURE, BIT_20, FALSE)) {
        startTime = ev_GetTime();
    }
    m_resolution = resolution;
    // pre-allocate space to save some time
    int newSize = captureEvents.size() + transSampleStatePairs.size();
    try
    {
        captureEvents.reserve(newSize);
    }
    catch (std::bad_alloc& ba)
    {
        ostringstream errMsg;
        errMsg << "WFCapture waveform generation memory allocation failure.";
        UTL_ReportError (UTL_ERR_INTERNAL, errMsg.str().c_str());
    }
    // convert doubles to ints by multiplying by 1000, rounding them to 1 mV and converting to
    // ints so that we don't have to worry about floating point errors
    int16_t low_level_int = low_level * LEVEL_INT_MULTIPLIER;
    int16_t high_level_int = high_level * LEVEL_INT_MULTIPLIER;
    levelsSeen.insert (low_level_int);
    if (pf_mask == 3)
        levelsSeen.insert (high_level_int);

    auto captureEventsIter = captureEvents.begin();
    auto captureEventsEndIter = captureEvents.end();

    for(const TimeStatePair& timeStatePair : transSampleStatePairs)
    {
        capture_event event;
        event.time =  timeStatePair.first;
        // state of the sample (0=float, 1=high, 2=low). If only 1 comparator was used (1=high, 0=low)
        if (pf_mask == 3)
        {
            switch (timeStatePair.second)
            {
            case 0: event.max_true_level = low_level_int; event.min_false_level = high_level_int; break;  // float: higher than low compare, lower than high compare
            case 1: event.max_true_level = high_level_int;  break;  // high: higher than high compare
            case 2: event.min_false_level = low_level_int; break; // low: lower than low compare
            }
        }
        else if (pf_mask == 1)
        {
            if  (timeStatePair.second == 1)
                event.max_true_level = low_level_int;
            else
                event.min_false_level = low_level_int;
        }

        double compareTime = event.time - 1e-12; // compare to 1pS less to avoid floating point issues
        // look for an existing event at the same time
        while (captureEventsIter != captureEventsEndIter && captureEventsIter->time < compareTime)
            ++captureEventsIter;

        // There is already an event at this time, combine with the existing event
        if (captureEventsIter != captureEventsEndIter && captureEventsIter->sameTime(event))
            captureEventsIter->combineEvent(event);
        else // newEvent
            captureEvents.push_back(event);
    }
    // keep the list sorted
    std::sort(captureEvents.begin(), captureEvents.end());

    if (TR_DEBUG (WF_CAPTURE, BIT_20, FALSE)) {
        cout << __PRETTY_FUNCTION__ << " elapsed time=" << (ev_GetTime()-startTime)*1e3 << "mS pf_mask=" << pf_mask << endl;
        cout << " resolution=" << m_resolution << " low_level=" << low_level << " high_level=" << high_level << endl;
        cout << "pin=" << Pin.GetName() << " input array="; 

        for(const TimeStatePair &timeStatePair : transSampleStatePairs)
            printf("wf[%.1f]=%d, ", timeStatePair.first*1e9, timeStatePair.second);
        cout << endl;
    }
}

void EVW_WFC_Waveform::
GenScopeWF(EVW_WFDataLog *LocDL, double duration)
{
    double startTime = 0;
    if (TR_DEBUG (WF_CAPTURE, BIT_20, FALSE)) {
        startTime = ev_GetTime();
    }
    vector<capture_event> outputEvents;
    vector<EVW_WFCEventData> Events; // array that is going to be posted to LocDL
    //
    // There is actually one more level than the highest reported level, because
    // if the high level comparator was true, then the highest level is greater 
    // than that.
    int16_t highLevelSeen = *(levelsSeen.rbegin());
    int16_t low_level_int = *(levelsSeen.begin());
    int numLevels = levelsSeen.size();
    if (numLevels < 2)
        return;
    int16_t level_resolution_int = (highLevelSeen - low_level_int) / (numLevels - 1); 
    int16_t high_level_int = highLevelSeen + level_resolution_int;
    levelsSeen.insert(high_level_int);

    CombineLevelsEvents (outputEvents);

    double lowest_level = (double)low_level_int / LEVEL_INT_MULTIPLIER;
    double highest_level = (double)high_level_int / LEVEL_INT_MULTIPLIER;
    double level_resolution = (double)level_resolution_int / LEVEL_INT_MULTIPLIER;;
    //
    // Insert some special events into the stream
    EVW_WFCEventData resolutionEvent, lowLevelEvent, highLevelEvent;
    resolutionEvent.SetTime (-3.0);
    resolutionEvent.SetLevel (level_resolution);
    Events.push_back(resolutionEvent);
    lowLevelEvent.SetTime (-2.0);
    lowLevelEvent.SetLevel (lowest_level);
    Events.push_back(lowLevelEvent);
    highLevelEvent.SetTime (-1.0);
    highLevelEvent.SetLevel (highest_level);
    Events.push_back(highLevelEvent);
    //
    // if our events don't start at 0, insert an event at 0
    if ((outputEvents.size() > 0) && outputEvents.front().time > m_resolution/2)
    {
        EVW_WFCEventData eventData;
        eventData.SetTime(0);
        eventData.SetLevel((double)outputEvents.front().min_false_level / LEVEL_INT_MULTIPLIER);
        Events.push_back(eventData);
    }
    //
    // Insert events from our event array
    for(capture_event & event : outputEvents)
    {
        EVW_WFCEventData eventData;
        eventData.SetTime(event.time);
        eventData.SetLevel((double)event.min_false_level / LEVEL_INT_MULTIPLIER);
        Events.push_back(eventData);
    }
    //
    // Insert events to cut off the waveform at duration
    double lastTime = Events.back().GetTime();

    if (duration - m_resolution > lastTime)
    {
        EVW_WFCEventData eventData;
        eventData.SetTime(duration);
        eventData.SetLevel(Events.back().GetLevel());
        Events.push_back (eventData);
    }
    LocDL -> PostEvent (&Events.front(), Events.size(), FALSE);
    LocDL -> SetResolution(m_resolution);

    if (TR_DEBUG (WF_CAPTURE, BIT_20, FALSE)) {
        cout << __PRETTY_FUNCTION__ << " elapsed time=" << (ev_GetTime()-startTime)*1e3 << "mS" << endl;
        cout << Pin.GetName() << ": ";
        for(EVW_WFCEventData  & event : Events)
        {
            cout << event.GetLevel() << "@" << event.GetTime() << " , ";
        }
        cout << endl;
    }
    captureEvents.clear(); // free up memory, this array can get huge
}

void EVW_WFC_Waveform::
DebugDump(FILE *file, unsigned int indent) const
{
    fprintf (file, "%sDebugDump for EVW_WFC_Waveform for pin: %s resolution:%sS\n", EV_NS(BaseSharedObject::Indent(indent)), EV_NS(Pin.GetName()), EV_NS(feng(m_resolution, 3)));
    fprintf (file, "%sLevelsSeen {", EV_NS(BaseSharedObject::Indent(indent)));
    for (set<int>::const_iterator levelsSeenIter = levelsSeen.begin(); levelsSeenIter != levelsSeen.end(); levelsSeenIter++)
        fprintf (file, "%d, ", *levelsSeenIter);
    fprintf (file, "}\n");
    fprintf (file, "%sEvents {", EV_NS(BaseSharedObject::Indent(indent)));
    for (vector<capture_event>::const_iterator eventsIter = captureEvents.begin(); eventsIter != captureEvents.end(); eventsIter++)
        fprintf (file, "(%sS, %d, %d), ", EV_NS(feng(eventsIter->time, 3)), eventsIter->max_true_level, eventsIter->min_false_level);
    fprintf (file, "}\n");
}
/* ***************************************************************************** */
/* ***************************************************************************** */
