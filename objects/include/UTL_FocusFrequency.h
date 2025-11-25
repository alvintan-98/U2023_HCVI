////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation   2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Denise Nguyen (dnguyen)
// Module:      UTL_FocusFrequency.h
// Created:     Friday Sept 23, 2010
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              09/23/10   DN  Initial implementation dnguyen_RF32_131543

//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/objects/focus_frequency/UTL_FocusFrequency.cpp
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(UTL_RFFOCUSFREQ_H)
#define UTL_RFFOCUSFREQ_H
#include <stdio.h>
#include <sm_chrptr.hxx>
#include "pointer_typedefs.hxx"
#include "UTLFocusFrequencySupport.h"

#define MAX_MODE_LEN   128

#define MODE_COL       0
#define PORT_COL       1
#define OPTPORT_COL    2
#define FREQUENCY_COL  3
#define POWER_COL      4
#define STOP_FREQUENCY_COL  5
#define STEP_FREQUENCY_COL  6

static const char *FFListHeader[] = {
    "Port",
    "Optional Port",
    "Frequency",
    "Focus Frequency Mode",
	"Optional Stop Frequency",
	"Optional Step Frequency",
};


class UTL_FocusFreqData : public BaseSharedObject {
private:
    sm_chrptr mode;
    unsigned short port;
    unsigned short optionalPort;
    double frequency;
	double optionalStopFrequency;
    double optionalFrequencyStep;
    double powerLevel;
public:

 
    UTL_FocusFreqData();
    UTL_FocusFreqData(const UTL_FocusFreqData &obj);
    ~UTL_FocusFreqData();

    void SetMode(const char *newMode);
    void SetPort(unsigned short newPort);
    void SetOptionalPort(unsigned short optPort);
    void SetFrequency(double freq);
	void SetStopFrequency(double freq);
	void SetFrequencyStep(double freq);
    void SetPower(double power);

    const char *GetMode() const { return mode.dref(); }
    unsigned short GetPort() const { return port; }
    unsigned short GetOptionalPort() const { return optionalPort; }
    double GetFrequency() const { return frequency; }
	double GetStopFrequency() const { return optionalStopFrequency; }
	double GetFrequencyStep() const { return optionalFrequencyStep; }
    double GetPower() const { return powerLevel; }

    // Debug dump the contents
    void DebugDump(FILE *the_file, int indent);
};

typedef BaseSharedShm1D<UTL_FocusFreqData>           UTL_FocusFreqArray;
typedef BaseSharedShmP <UTL_FocusFreqData>           UTL_FocusFreqPtr;
   

class UTL_FocusFrequencies : public BaseSharedObject {
public:
    UTL_FocusFrequencies();
    ~UTL_FocusFrequencies();

    // For backward compatibility
    static UTL_FocusFrequencies *GetInstance();

    // tell whether or not recording is active
    bool AmIRecording();

    // tell recording usage to terminate
    void TerminateRecording();

    // clean up cache and prepare to record new data
    // This API will set recordingFlag to true
    void PrepareToRecord();
    UTL_FocusFreqData *GetFocusFreqData(int index);

    // Record one line of data at a time, when recordingFlag is true
    void AddFocusFreqData(const char *mode, unsigned short port, double freq, double power);
	void AddFocusFreqData(const char *mode, unsigned short port, double freq, double optionalStopFreq, double power);
	void AddFocusFreqData(const char *mode, unsigned short port, unsigned short optionalPort, double freq, double power);
	void AddFocusFreqData(const char *mode, unsigned short port, unsigned short optionalPort, double freq, double optionalStopFreq, double power);
	void AddFocusFreqData(const char *mode, unsigned short port, unsigned short optionalPort, double freq, double optionalStopFreq, double optionalFreqStep, double power);

    // Read focus frequency data from all FF files then sorted base on mode and return the number of items
    // Set useHMMDefaultFFF = true if HMM is installed to use HMM default frequency list.
    int ReadFocusFreqFiles(FFSortedMode mode, const char* default_file, bool ignoredPower);

    // Read focus frequency data from indicated FF files and add them to the existing ff records; then sorted data base on mode
    // and return total number of items in array, including existing items;  Please note that this read is a continuous
    // read not start fresh like the other read API
    // When cleanupFirst is set to true, the existing ff records are removed first ( this allows reading of the fileName by itself).
    int ReadFocusFreqFiles(FFSortedMode mode, bool ignoredPower, const char *fileName, const bool cleanupFirst =  false);

    // Now save the recorded data to the new file
    bool SaveFocusFreqFile(const char *fileName);

    // Return total number of FF records
    int GetNumberOfFocusFreqData() { return numFFRecords; }

    // Debug dump the contents
    void DebugDump(FILE *the_file, int indent);
    const FFSortedMode &GetSortedMode() const { return sortedMode; }

    // Return the headerStrArray that will be used by GUI
    char **GetHeaderStringArray() { return (char **)FFListHeader; }

    // sort by sortedMode setin ReadFocusFreqFiles, default SORTED_BY_MODE
    void SortFFArray();
    
private: 
    void fillFocusFreqData(std::string columnData, int columnNum, UTL_FocusFreqData* output);
    bool parseFFF(const char *filename, bool ignoredPower);
    bool loadFFFDir(const char *dir, bool ignoredPower);
    // ignore power check ambiguous version
    bool amIExisted(const char *mode, unsigned short port, unsigned short optPort, double freq);
    // check for ambiguousity, including power field
    bool amIExisted(const char *mode, unsigned short port, unsigned short optPort, double freq, double power);
	// check for ambiguousity, including optional fields
	bool amIExisted(const char *mode, unsigned short port, unsigned short optPort, double freq, double optStopFreq, double optFreqStep, double power);
    void cleanUp();
    char *strstrip(char *str);
    int compareMode(const char *src, const char *dest);
    int comparePort(unsigned short src, unsigned short dest);
    int compareFrequency(double src, double dest);
    bool compareFocusFrequencies(const UTL_FocusFreqData *src, const UTL_FocusFreqData *dest);

    bool recordingFlag;
    UTL_FocusFreqArray FocusFreqArr;
    FFSortedMode sortedMode;
    int numFFRecords;
    friend class UTLFocusFrequencySupport;

}; 


#endif // UTL_RFFOCUSFREQ_H



