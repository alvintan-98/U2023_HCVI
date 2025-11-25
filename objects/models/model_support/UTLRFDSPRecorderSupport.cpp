#include <stdio.h>
#ifndef UTL_RFDSPREC_H
#include "UTL_RFDSPRecorder.h"
#endif

#include <string>
#include <iostream>

//for UTL_ProgramContext and ContextStackIterator
#include <contextStack.hxx>
#include <UTLErrorHandler.hxx>


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTLRFDSPRecorderSupport::GetRFDSPRecord
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
UTLRFDSPRecorderSupport::UTLRFDSPRecordStruct *UTLRFDSPRecorderSupport::GetRFDSPRecord(int index)
{
    UTL_RFDSPRecordList *recList = UTL_RFDSPRecordList::GetInstance();
    if (recList) {
        UTL_RFDSPRecord *myRec = recList->GetRFDSPRecord(index);
        if (myRec) {
            UTLRFDSPRecordStruct *myStruct = new UTLRFDSPRecordStruct(myRec->getSampleRate(),
				                                                      myRec->getConverterRate(),
                                                                      myRec->getDecimationADC(),
                                                                      myRec->getDecimationFPGA(),
                                                                      myRec->getMeasureType(),
                                                                      myRec->getTestID(),
                                                                      myRec->getResyncNeeded(),
                                                                      myRec->getGroupNumber(),
                                                                      myRec->getSuggestionText(),
                                                                      myRec->getInstrumentSlot());
            return myStruct;
        }
    }
    return NULL;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTLRFDSPRecorderSupport::addRFDSPRecord
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTLRFDSPRecorderSupport::addRFDSPRecord(double sampleRate, double converterRate, unsigned decADC, unsigned decFPGA, const std::string msrType, const std::string testID, bool resyncNeeded, const std::string suggestionText, unsigned groupNo, unsigned instrumentSlot)
{
    UTL_RFDSPRecordList *recList = UTL_RFDSPRecordList::GetInstance();

    // will only add record if recordingFlag is true
    if (recList)
        recList->addRFDSPRecord(sampleRate, converterRate, decADC, decFPGA, msrType, testID, resyncNeeded, suggestionText, groupNo, instrumentSlot);

    return;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTLRFDSPRecorderSupport::DebugDump
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTLRFDSPRecorderSupport::DebugDump(FILE *fp, int indent)
{
    UTL_RFDSPRecordList *recList = UTL_RFDSPRecordList::GetInstance();
    if (recList) 
        recList->DebugDump(fp, indent);
    return;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTLRFDSPRecorderSupport::IsRecording
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTLRFDSPRecorderSupport::IsRecording()
{
    UTL_RFDSPRecordList *recList = UTL_RFDSPRecordList::GetInstance();
    return recList && recList->amIRecording();  
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTLRFDSPRecorderSupport::GetProgramContextString
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
std::string UTLRFDSPRecorderSupport::GetProgramContextString()
{
   UTL_ProgramContext ProgramContextList;
   ContextStackIterator iter;

   for(BaseSymbol* node = iter.startLoop(); node; node = iter.nextEntry())
   {
       ProgramContextList.AppendSymbol( node );
   }

   return ProgramContextList.GetContextString();
}
