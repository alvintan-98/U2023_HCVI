#pragma once

#include <set>

#include <WFDataLog.hxx>

typedef std::pair<double, char> TimeStatePair;

class capture_event
{
public:
    double time;   // time offset of the event, in count of user resolution steps
    int16_t max_true_level;
    int16_t min_false_level;

    capture_event () : time(-1), max_true_level(-1), min_false_level(-1) {};
    capture_event (double timeArg, int trueLevelArg, int falseLevelArg) : time(timeArg), max_true_level(trueLevelArg), min_false_level(falseLevelArg) {}
    void init();
    bool sameTime (const capture_event& other) const;
    bool operator== (const capture_event& other) const;
    bool operator!= (const capture_event& other) const;
    bool operator< (const capture_event& other) const;
    //
    // Combine events which have the same time stamp but different compare levels.
    bool combineEvent (const capture_event& other);
};

class EVW_WFC_Waveform {
    private:
        EV_Pgid Pin;
        double m_resolution;
        std::set<int> levelsSeen;
        std::vector< capture_event > captureEvents;
        void CombineLevelsEvents (vector<capture_event> &outputEvents);

    public:
	EVW_WFC_Waveform (EV_Pgid pin);
	~EVW_WFC_Waveform ();

        void ReportWF(int pf_mask, double resolution, const std::vector<TimeStatePair>& transitionTimeStatePairs);
        void ReportWF(int pf_mask, double resolution, double low_level, double high_level, const std::vector<TimeStatePair>& transSampleStatePairs);
        void GenResponseWF(EVW_WFDataLog *dl, double duration);
        void GenScopeWF(EVW_WFDataLog *dl, double duration);

        const std::vector< capture_event >& GetCaptureEvents() { return captureEvents; }
        const std::set<int>& GetLevelsSeen() { return levelsSeen; }
        double GetResolution() { return m_resolution; }
        EV_Pgid GetPin() { return Pin; }
        void DebugDump(FILE *file = stderr, unsigned int indent = 0) const;
};


