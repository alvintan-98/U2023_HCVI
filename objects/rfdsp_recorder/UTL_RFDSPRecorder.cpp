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
//              11/9/22   JM   Initial implementation rmancuso_U1909_SPR_188416
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/4gl/class/UTLObjects/UTL_RFDSPRecorder.cxx
//
////////////////////////////////////////////////////////////////////////////////

#include "UTL_RFDSPRecorder.h"
#include "TestProg.hxx"
#include <iostream>
#include <sstream>
#include <fstream>
#include <string>         
#include <vector>       
#include <sys/stat.h>
#include <dirent.h>
#include <errno.h>
#include <unistd.h>
#include <fcntl.h>
#ifndef EV_STRING_HXX
#endif
#ifndef CFG_PROFILE_HXX
#endif

using namespace std;

/////////////////////////////////////
// UTL_RFDSPRecord Class
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDSPRecord::UTL_RFDSPRecord
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
UTL_RFDSPRecord::UTL_RFDSPRecord(double sampleRate, double converterRate, unsigned decADC, unsigned decFPGA, const std::string &type)
:   BaseSharedObject(),
    _sampleRate(sampleRate), 
    _converterRate(converterRate), 
    _decADC(decADC),
    _decFPGA(decFPGA), 
    _msrType(type.c_str(), BASE_SHMINFO),
    _testID(),
    _suggestionText(),
    _resyncNeeded(false),
    _instrumentSlot(0)
{
}

UTL_RFDSPRecord::UTL_RFDSPRecord()
:   BaseSharedObject(),
    _sampleRate(0.0),
    _converterRate(0.0),
    _decADC(0),
    _decFPGA(0),
    _msrType("USER", BASE_SHMINFO),
    _testID(),
    _suggestionText(),
    _resyncNeeded(false),
    _instrumentSlot(0)
{
}

UTL_RFDSPRecord::UTL_RFDSPRecord(const UTL_RFDSPRecord &obj)  
  : BaseSharedObject(),
    _sampleRate(obj.getSampleRate()), 
    _converterRate(obj.getConverterRate()), 
    _decADC(obj.getDecimationADC()),
    _decFPGA(obj.getDecimationFPGA()), 
    _msrType(obj.getMeasureType(), BASE_SHARED_SHMINFO),
    _testID(obj._testID, BASE_SHARED_SHMINFO),
    _resyncNeeded(obj.getResyncNeeded()),
    _groupNumber(obj.getGroupNumber()),
    _suggestionText(obj._suggestionText, BASE_SHARED_SHMINFO),
    _instrumentSlot(obj.getInstrumentSlot())
{
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDSPRecord::~UTL_RFDSPRecord
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
UTL_RFDSPRecord::~UTL_RFDSPRecord()
{
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDSPRecord::setDecimationADC
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDSPRecord::setDecimationADC(unsigned adcDec)
{
    _decADC = adcDec;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDSPRecord::setDecimationFPGA
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDSPRecord::setDecimationFPGA(unsigned fpgaDec)
{
    _decFPGA = fpgaDec;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDSPRecord::setGroupNumber
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDSPRecord::setGroupNumber(unsigned groupNum)
{
    _groupNumber = groupNum;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDSPRecord::setConverterRate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDSPRecord::setConverterRate(double converterRate)
{
    _converterRate = converterRate;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDSPRecord::setSampleRate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDSPRecord::setSampleRate(double sampleRate)
{
    _sampleRate = sampleRate;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDSPRecord::setMeasureType
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDSPRecord::setMeasureType (const char *type)
{
    _msrType.strcpy(type, BASE_SHARED_SHMINFO);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDSPRecord::setTestID
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDSPRecord::setTestID (const char *testID)
{
    _testID.strcpy(testID, BASE_SHARED_SHMINFO);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDSPRecord::setSuggestionText
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDSPRecord::setSuggestionText(const char *text)
{
    _suggestionText.strcpy(text, BASE_SHARED_SHMINFO);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDSPRecord::setResyncNeeded
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDSPRecord::setResyncNeeded(bool resync)
{
    _resyncNeeded = resync;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDSPRecord::setInstrumentSlot
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDSPRecord::setInstrumentSlot(unsigned slot)
{
    _instrumentSlot = slot;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDSPRecord::debugDump
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDSPRecord::debugDump(FILE *fp, int indent)
{
    fprintf (fp , "%.2f      %.2f      %d      %d   %d   %s      %s     %s    %d",
     _sampleRate, _converterRate, _decADC, _decFPGA, _groupNumber,
     getMeasureType(), getTestID(), _resyncNeeded? "True" : "False",_instrumentSlot);
}

/////////////////////////////////////
// UTL_RFDSPRecordList Class
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDSPRecordList::UTL_RFDSPRecordList
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
UTL_RFDSPRecordList::UTL_RFDSPRecordList()
    : BaseSharedObject(),
    _recordArray(BASE_SHARED_SHMINFO, 1, 100)
{
    _recordingFlag = false;
    _numRecords = 0;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDSPRecordList::~UTL_RFDSPRecordList
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
UTL_RFDSPRecordList::~UTL_RFDSPRecordList()
{
    cleanUp();
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDSPRecordList::GetInstance
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
UTL_RFDSPRecordList* UTL_RFDSPRecordList::GetInstance()
{
    return EV_CURTP->GetRFDSPRecordListObject();
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDSPRecordList::cleanUp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDSPRecordList::cleanUp()
{
    for ( int idx = 0; idx < _numRecords; idx++ )
    {
        UTL_RFDSPRecord *recData = _recordArray[idx].dref();
        if (recData) {
            delete recData;
            recData = NULL;
        }
    }
    _recordArray.Zap();
    _numRecords = 0;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDSPRecordList::amIRecording
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_RFDSPRecordList::amIRecording()
{
    return _recordingFlag;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDSPRecordList::terminateRecording
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDSPRecordList::terminateRecording()
{
    _recordingFlag = false;
    cleanUp();
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDSPRecordList::prepareToRecord
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDSPRecordList::prepareToRecord()
{
    cleanUp();
    _recordingFlag = true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDSPRecordList::addRFDSPRecord
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDSPRecordList::addRFDSPRecord(double sampleRate, 
                                         double converterRate, 
                                         unsigned decADC, 
                                         unsigned decFPGA, 
                                         const string &msrType, 
                                         const string &testID, 
                                         bool resyncNeeded, 
                                         const string &suggestionText,
                                         unsigned groupNumber,
                                         unsigned instrumentSlot)
{   
    //only add record if recording
    if (!amIRecording())
        return;
        
    EV_String msg("Error in addRFDSPRecord()\n");

    UTL_RFDSPRecord *newRec = new(BASE_SHARED_SHMINFO) UTL_RFDSPRecord(); 
    if (newRec) 
    {
        newRec->setSampleRate(sampleRate);
        newRec->setConverterRate(converterRate);
        newRec->setDecimationADC(decADC);
        newRec->setDecimationFPGA(decFPGA);
        newRec->setMeasureType(msrType.c_str());
        newRec->setTestID(testID.c_str());     
        newRec->setResyncNeeded(resyncNeeded);
        newRec->setSuggestionText(suggestionText.c_str());
        newRec->setGroupNumber(groupNumber);
        newRec->setInstrumentSlot(instrumentSlot);

        //increase array size if needed, then populate new record in array
        if (_numRecords >= _recordArray.GetSize()) 
            _recordArray.PreSizeExact(_numRecords + 100);

         _recordArray[_numRecords++] = newRec;
    }
    else 
    {
        // error: unable to allocate data
        msg.concatSprintf("Unable to allocate memory for UTL_RFDSPRecord object\n");
        tr_error_handler (EVERROR, DEVICE_SUPPORT, ERR_TR,
                         "ERROR_1_STR",
                         0, __FILE__, __LINE__, msg.getString());
    }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDSPRecordList::saveRFDSPRecordFile
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_RFDSPRecordList::saveRFDSPRecordFile(const char *fileName)
{
    bool status = false;
    EV_String msg("Error in saveRFDSPRecordFile()\n");

    if (fileName && fileName[0] != '\0')
    {
        FILE *fp = fopen(fileName, "w+");
        if (!fp) 
        {
            // errro create file
            msg.concatSprintf("Error, File %s can not be opened\n", fileName);
            tr_error_handler (EVERROR, DEVICE_SUPPORT, ERR_TR,
                              "ERROR_1_STR",
                              0, __FILE__, __LINE__, msg.getString());

            return status;
        }
        //csv headers
        fprintf(fp, "SampleRate,ConverterRate,decADC,decFPGA,SyncGroup,MsrType,TestID,resyncNeeded?,slot");
        
        //csv line for each record
        for ( int i = 0; i < _numRecords; i++ )
        {
            UTL_RFDSPRecord *rec = _recordArray[i].dref();
            if (rec) 
            {

                fprintf (fp , "%.2f,%.2f,%d,%d,%d,%s,%s,%s,%d",
                         rec->getSampleRate(), rec->getConverterRate(), rec->getDecimationADC(), 
                         rec->getDecimationFPGA(), rec->getGroupNumber(),
                         rec->getMeasureType(), rec->getTestID(), rec->getResyncNeeded()? "true" : "false",rec->getInstrumentSlot());
            }
        }
        status = true;
        fclose(fp);
    } 
    else 
    {
        // error: empty filename
         msg.concatSprintf("Invalid Save, FileName is Empty\n");
         tr_error_handler (EVERROR, DEVICE_SUPPORT, ERR_TR,
                              "ERROR_1_STR",
                              0, __FILE__, __LINE__, msg.getString());

    }
    return status;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDSPRecordList::GetRFDSPRecord
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
UTL_RFDSPRecord *UTL_RFDSPRecordList::GetRFDSPRecord(int index)
{
    if (index >= 0 && index < _numRecords)
        return _recordArray[index].dref();
    return NULL;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDSPRecordList::debugDump
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDSPRecordList::debugDump(FILE *fp, int indent)
{
    fprintf(fp, "Sample Rate   Converter Rate    decADC  decFPGA   MsrType    Test ID    Resync?    Slot");
    fprintf(fp, "===========   ==============    ======  =======  =========  =========  =========   ====");
    
    for ( int i = 0; i < _numRecords; i++) {
        UTL_RFDSPRecord *rec = _recordArray[i].dref();
        rec->DebugDump(fp, indent);
    }
}
