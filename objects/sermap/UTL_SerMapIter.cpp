
////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation   2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Denise Nguyen
// Module:      /vobs/objects/sermap/UTL_SerMapITer.cpp
// Created:     Friday July 02, 2010
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              07/02/10       Initial implementation, dnguyen_RF32_130315
//
////////////////////////////////////////////////////////////////////////////////

#include <UTL_SerMapIter.h>
#include <TestProg.hxx>

using namespace UTL;

utl_SerMapIter::utl_SerMapIter(const char *name) 
  : reverseMode(false),
    currentLoopValue(-1),
    serMap(name)
{
    savedActiveSites = ActiveSites;
    serMapObj = GetSerMapObject(); 
    if (serMapObj) {
        serMapObj->BuildLoopInfo(serMapObj->loopSet);
    }
}


utl_SerMapIter::utl_SerMapIter(const utl_SerMap &ot, bool rev)
  : reverseMode(rev), 
    currentLoopValue(-1),
    serMap(ot)
{
    savedActiveSites = ActiveSites;
    serMapObj = GetSerMapObject(); 
    if (serMapObj) {
        serMapObj->BuildLoopInfo(serMapObj->loopSet);
    }

}

utl_SerMapIter::utl_SerMapIter(const utl_SerMapIter &ot)
  : reverseMode(ot.reverseMode), 
    currentLoopValue(ot.currentLoopValue),
    savedActiveSites(ot.savedActiveSites),
    loopIter(ot.loopIter),
    rloopIter(ot.rloopIter),
    serMap(ot.serMap)
{
    serMapObj = GetSerMapObject();
}

utl_SerMapIter &utl_SerMapIter::operator=(const utl_SerMapIter &ot)
{
    reverseMode = ot.reverseMode;
    currentLoopValue = ot.currentLoopValue;
    savedActiveSites = ot.savedActiveSites;
    loopIter = ot.loopIter;
    rloopIter = ot.rloopIter;
    serMap = ot.serMap;
    serMapObj = ot.serMapObj;
    return *this;
}


void utl_SerMapIter::Begin()
{
    reverseMode = false;
    savedActiveSites = ActiveSites;
    loopIter = serMapObj->loopSet.begin();
    bool status = ActivateIterDataForCurrentLoop();
    if (status == false)
        Next();
    serMapObj->SetSerMapIterName(serMapObj->GetName());
    serMapObj->SetSerMapIterMaxLoopIndex(serMapObj->iteratorData.size());
}


void utl_SerMapIter::RBegin()
{
    reverseMode = true;
    savedActiveSites = ActiveSites;
    rloopIter = serMapObj->loopSet.rbegin();
    bool status = ActivateIterDataForCurrentLoop();
    if (status == false)
        Prev();
    serMapObj->SetSerMapIterName(serMapObj->GetName());
    serMapObj->SetSerMapIterMaxLoopIndex(serMapObj->iteratorData.size());
}

bool utl_SerMapIter::End() const
{   
    bool atEnd = false;
    if (reverseMode) {
        if (rloopIter == serMapObj->loopSet.rend())
            atEnd = true;
    } else {
        if (loopIter == serMapObj->loopSet.end())
            atEnd = true;
    }
    if (atEnd == true) {
        if (savedActiveSites.GetNumSites() > 0)
            RunTime.SetActiveSites(savedActiveSites);

        utl_IPinML::UnsetFilter(true);
        serMapObj->SetSerMapIter(NULL);
        serMapObj->SetSerMapIterName(NULL);
        serMapObj->SetSerMapIterCurrentLoopIndex(-1);
        serMapObj->SetSerMapIterMaxLoopIndex(-1);
    }
    return atEnd;
}


FloatM utl_SerMapIter::GetExpressionFloatMValue (const char *exprName) // get expression
{
    return serMap.GetExpressionFloatMValue(exprName, currentLoopValue);
}



UnsignedM utl_SerMapIter::GetExpressionUnsignedMValue (const char *exprName)
{
    return serMap.GetExpressionUnsignedMValue(exprName, currentLoopValue);
}



IntM utl_SerMapIter::GetExpressionIntMValue (const char *exprName)
{
    return serMap.GetExpressionIntMValue(exprName, currentLoopValue);
}

void utl_SerMapIter::Next()
{

    if (!serMapObj)  
        return;
    if ((currentLoopValue < 1) || (currentLoopValue > serMapObj->iteratorData.size()))
        return;
    bool status = false;
    // Loop until we find the loop number defined with active sites
    do {
        LoopDataPtr loopData = serMapObj->iteratorData.at(currentLoopValue -1);
        if (loopData->ActivePins.GetNumPins())
            utl_IPinML::UnsetFilter();
        if (reverseMode) rloopIter--;   
        else loopIter++;
        status = ActivateIterDataForCurrentLoop();
    } while ( status == false );
    
}

void utl_SerMapIter::Prev()
{
    if (!serMapObj)  
        return;
    if ((currentLoopValue < 1) || (currentLoopValue > serMapObj->iteratorData.size()))
        return;
    bool status = false;  
    // Loop until we found a loop number define with sites are active
    do {
        LoopDataPtr loopData = serMapObj->iteratorData.at(currentLoopValue -1);
        if (loopData->ActivePins.GetNumPins())
            utl_IPinML::UnsetFilter();
        if (reverseMode) rloopIter++;   
        else loopIter--;
        status = ActivateIterDataForCurrentLoop();
    } while ( status == false );
}


void utl_SerMapIter::RestoreContext()
{
    if (savedActiveSites.GetNumSites() > 0)
        RunTime.SetActiveSites(savedActiveSites);

    utl_IPinML::UnsetFilter(true);
    if (serMapObj)
    {
        serMapObj->SetSerMapIter(NULL);
        serMapObj->SetSerMapIterName(NULL);
        serMapObj->SetSerMapIterCurrentLoopIndex(-1);
        serMapObj->SetSerMapIterMaxLoopIndex(-1);
    }
}


bool utl_SerMapIter::ActivateIterDataForCurrentLoop() {

    bool status = true;
    if (!serMapObj) return status;
    if (reverseMode && (rloopIter == serMapObj->loopSet.rend())) return status;
    if (!reverseMode && (loopIter == serMapObj->loopSet.end())) return status;
    currentLoopValue = (reverseMode == true) ? *rloopIter : *loopIter;
    if (currentLoopValue < 1 || currentLoopValue > serMapObj->iteratorData.size()) return status;
    int loopIndex = currentLoopValue - 1;

    LoopDataPtr loopData = serMapObj->iteratorData.at(loopIndex);
    UTL::Sites sites =  loopData->ActiveSites & savedActiveSites;
    if (sites.GetNumSites() <= 0)
        return false;

    status = RunTime.SetActiveSites(sites);
    if (status &&  loopData->ActivePins.GetNumPins())
        utl_IPinML::SetPinFilter(loopData->PinFilter);
    
    serMapObj->SetSerMapIterCurrentLoopIndex(currentLoopValue);
    return status;
}     

UTL_SerMap *utl_SerMapIter::GetSerMapObject()
{
    UTL_SerMap *retSerMap = serMap.GetSerMap(); 
    if (retSerMap && (retSerMap->GetType() == UTL_SerMap::REFERENCE)) {
        const char *refName = retSerMap->GetReferenceStr(ev_ShowValue);
        Loadboard *lb = static_cast<Loadboard *>(EV_CURTP->GetActiveLoadboard());
        if (refName && (refName[0] != '\0') && lb) {
            retSerMap = lb->GetSerMap(refName);
            serMap = refName;
        }
    }
    return retSerMap;
}

void utl_SerMapIter::SetSerMapIter(UTL::SerMapIter *it)
{
    if (serMapObj)
        serMapObj->SetSerMapIter(it);
}

