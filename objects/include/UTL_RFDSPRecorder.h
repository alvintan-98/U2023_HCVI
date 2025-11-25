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
//              11/9/22   JM   Initial implementation
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/objects/rfdsp_recorder/UTL_RFDSPRecorder.cpp 
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(UTL_RFDSPREC_H)
#define UTL_RFDSPREC_H
#include <stdio.h>
#include <sm_chrptr.hxx>
#include "pointer_typedefs.hxx"
#include "UTLRFDSPRecorderSupport.h"

#include <vector>

///////////////////////////////////
//Class for single RF DSP Record
class UTL_RFDSPRecord : public BaseSharedObject {

public:

    UTL_RFDSPRecord();
    UTL_RFDSPRecord(const UTL_RFDSPRecord &obj);
    UTL_RFDSPRecord(double sampleRate, double converterRate, unsigned decADC, unsigned decFPGA, const std::string &type);

    ~UTL_RFDSPRecord();

    //setters
    void setConverterRate (double converterRate);
    void setSampleRate    (double sampleRate);
    void setMeasureType   (const char *type);
    void setGroupNumber   (unsigned groupNo);
    void setDecimationADC (unsigned adcDec);
    void setDecimationFPGA(unsigned fpgaDec);
    void setResyncNeeded  (bool resync);
    void setTestID        (const char *testID);
    void setSuggestionText(const char *text);
    void setInstrumentSlot (unsigned slot);

    //getters
    double      getConverterRate()      const { return _converterRate; }
    double      getSampleRate()         const { return _sampleRate; }
    unsigned    getDecimationADC()      const { return _decADC; }
    unsigned    getDecimationFPGA()     const { return _decFPGA; }
    const char* getMeasureType()        const { return _msrType.dref(); }
    unsigned    getGroupNumber()        const { return _groupNumber; }
    bool        getResyncNeeded()       const { return _resyncNeeded; }
    const char* getTestID()             const { return _testID.dref(); }
    const char* getSuggestionText()     const { return _suggestionText.dref(); }
    unsigned    getInstrumentSlot()     const { return _instrumentSlot; }

    // Debug dump the contents
    void debugDump(FILE *the_file, int indent);
    
private:
    double _converterRate;
    double _sampleRate;
    unsigned _decADC;
    unsigned _decFPGA;
    sm_chrptr _msrType;
    unsigned _groupNumber;
    bool _resyncNeeded;
    sm_chrptr _testID;
    sm_chrptr _suggestionText;
    unsigned _instrumentSlot;
};

typedef BaseSharedShm1D<UTL_RFDSPRecord>           UTL_RFDSPRecordArray;
typedef BaseSharedShmP <UTL_RFDSPRecord>           UTL_RFDSPRecordPointer;

///////////////////////////////////
//Class for list of RF DSP Records
class UTL_RFDSPRecordList : public BaseSharedObject {
public:
    UTL_RFDSPRecordList();
    ~UTL_RFDSPRecordList();

    // For backward compatibility
    static UTL_RFDSPRecordList *GetInstance();

    // tell whether or not recording is active
    bool amIRecording();

    // tell recording usage to terminate
    void terminateRecording();

    // clean up cache and prepare to record new data
    // This API will set recordingFlag to true
    void prepareToRecord();

    UTL_RFDSPRecord *GetRFDSPRecord(int index);

    // Record one line of data at a time, when recordingFlag is true
    void addRFDSPRecord(double sampleRate,
                        double converterRate,
                        unsigned decADC,
                        unsigned decFPGA,
                        const std::string &msrType,
                        const std::string &testID,
                        bool resyncNeeded,
                        const std::string &suggestionText,
                        unsigned groupNumber,
                        unsigned intrumentSlot);

    // save the recorded data to a new file
    bool saveRFDSPRecordFile(const char *fileName);

    // Return total number of FF records
    int getNumRecords() { return _numRecords; }

    // Debug dump the contents
    void debugDump(FILE *the_file, int indent);
    
private:

    void cleanUp();

    bool _recordingFlag;
    UTL_RFDSPRecordArray _recordArray;
    int _numRecords;
    
    friend class UTLRFDSPRecorderSupport;
}; 


#endif // UTL_RFDSPREC_H



