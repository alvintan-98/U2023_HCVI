/*
  Confidential and Proprietary.  Copyright 2013 by LTXC
  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States.
  All Rights Reserved.

  LTX reserves all rights, title and interest with respect to copying,
  modification or the distribution of such software programs and associated
  documentation.

  Description:  This file contains the implementation of timing exceptions for PatSetup
*/
#include <PatSetup.hxx>

//#include "UnisonInclude.h"
#include "vector"
#include "UTLErrorHandlerSA.hxx"
#include "UnisonErrors.h"
#include "UNO_WaveformTable.h"
#include "BasicVarInterface.h"
#include <sstream>
#include <stdexcept>
#undef TC
#include <boost/assign/list_of.hpp>
using namespace boost::assign;

using namespace std;
using namespace UTL;

//
// utility function, convert FloatM to ev_multi_float for loaded sites
static ev_multi_float convertFloatM (UTL::FloatM value)
{
  static ev_multi_float envVal = 0.0;
  if (value.GetDataConfig() == SV_SCALAR_S)
  {
      envVal = value.GetScalarValue();
  }
  else
  {
      ev_SiteIterator Iter (EV_CURTP -> GetLoadedSites ());
      for (ev_SiteNumber site = Iter.Start (); !Iter.Done (); site = Iter.Next ())
          envVal[site] = value[(UTL::SITE)site];
  }

  return envVal;
}

#if defined (PHASE_EXEC_LIB)
//
// utility function, get value from an expression and assign to FloatM for loaded sites
static UTL::FloatM getFloatM (Expr* ee)
{
    UTL::FloatM rval;
    double sameSiteVal = TR_NO_FLOAT;
    bool allSitesSame = true;
    if (ee && (ee->GetFundementalType() == EXPR_REAL) || (ee->GetFundementalType() == EXPR_ANY_REAL))
        ExprToBasicVar(*ee, (BasicVar&)rval, EV_CURTP->GetLoadedSites(), NULL, false);

    return rval;
}
#endif // PHASE_EXEC_LIB

//
// Clear the exceptions from the table
void TimingExceptionsTable::
ResetExceptions()
{
    periodExceptionsTable.clear();
    markerExceptionsTable.clear();
}

//
// singleton get/create function
TimingExceptionsTable*  TimingExceptionsTable::Instance()
{
    if (!instance)
        instance = new TimingExceptionsTable();
    return (instance);
}

//
// Modify period and add the exception to the table
void TimingExceptionsTable::
SetPeriodException(EVO_PatSetup* setup, Expr *ee, const FloatM& value)
{
    m_patSetup = setup;
    periodExceptionsTable[ee] = FloatS(value.GetScalarValue());
    ExecuteException (ee, value);
}

//
// Jam the replacement values into all of the period expressions in the table
void TimingExceptionsTable::
JamPeriodExceptions()
{
    typedef pair<Expr * const, FloatS> iter_type;
    for(iter_type & iter : periodExceptionsTable)
    {
        iter.first->Jam(iter.second.GetScalarValue());
    }
}

//
// UnJam the replacement values from the period expressions
void TimingExceptionsTable::
UnJamPeriodExceptions()
{
    typedef pair<Expr * const, FloatS> iter_type;
    for(iter_type & iter : periodExceptionsTable)
    {
        iter.first->UnJam();
    }
}

//
// Modify marker timing expression and add the substitution to the table
void TimingExceptionsTable::
SetMarkerException(EVO_PatSetup* setup, Expr *ee, const PinML& pins, const FloatM& value)
{
    m_patSetup = setup;
    //
    // First search for existing exceptions against this expression
    map<Expr *, vector<pair<PinML, FloatM> > >::iterator iter = markerExceptionsTable.find(ee);
    if (iter != markerExceptionsTable.end())
    {
        // Note: if the user is modifying the same expression with the same pin list over and over
        // (e.g. they are doing a search), this list could be excessively long. That's not an issue
        // until we need to play back the list for some reason (e.g. after a plot). It that becomes
        // a thing, we might want to update entries in the table if they are an exact match
        vector<pair<PinML, FloatM> >& exceptionsVec = iter->second;
        exceptionsVec.push_back(make_pair(pins, value)); // Add it to the list
    }
    else
    {
        markerExceptionsTable[ee].push_back(make_pair(pins, value));
    }
    ExecuteException (ee, value, pins);
}

//
// Iterate over the marker exceptions table and jam the values into their exceptions
void TimingExceptionsTable::
JamMarkerExceptions(PinM pin)
{
    //
    // look for the requested exception in the table
    for(const auto & expr_exception : markerExceptionsTable)
    {
        const vector<pair<PinML, FloatM> >& exceptionsVec = expr_exception.second;
        // iterate over the exceptions in reverse order, so the last exception defines the
        // value that is jammed.
        for (vector<pair<PinML, FloatM> >::const_reverse_iterator iter = exceptionsVec.rbegin(); iter != exceptionsVec.rend(); iter++)
        {
            // if the exception contains the pin we are looking for
            // return the exception value
            if (iter->first.Find(pin) != -1)
            {
                if (iter->second.GetDataConfig() == SV_SCALAR_S)
                    expr_exception.first->Jam(iter->second.GetScalarValue());
                else
                    expr_exception.first->Jam(convertFloatM(iter->second), EV_CURTP->GetLoadedSites());
                break; // exit for loop once we find the last exception for this pin
            }
        }
    }
}

//
// Remove Jammed values from the expressions in the table
void TimingExceptionsTable::
UnJamMarkerExceptions(PinM pin)
{
    //
    // look for the requested pin in the table
    for(const auto & expr_exception : markerExceptionsTable)
    {
        const vector<pair<PinML, FloatM> >& exceptionsVec = expr_exception.second;
        // iterate over the exceptions in reverse order
        for (vector<pair<PinML, FloatM> >::const_reverse_iterator iter = exceptionsVec.rbegin(); iter != exceptionsVec.rend(); iter++)
        {
            // if the exception contains the pin we are looking for
            // return the exception value
            if (iter->first.Find(pin) != -1)
                expr_exception.first->UnJam();
        }
    }
}

//
// Jam substitute value into the expression and execute
// a reduced MCL (with pin filter if one is supplied).
void TimingExceptionsTable::
ExecuteException (Expr* ee, FloatM value, PinML pins)
{
#if defined (PHASE_EXEC_LIB)
    // mark for reduce
    if (!m_patSetup) return; // should never happen
    EV_Mcl &mcl = m_patSetup->GetReducedMcl(ee, pins);

    // jam expression
    ee->GetValue ();           // make sure expression is evaluated
    int numPins = pins.GetNumPins();
    TimingExceptionsTable::Instance()->JamPeriodExceptions(); // jam period exceptions
    for (int pinIdx = 0; pinIdx < numPins; pinIdx++)
        TimingExceptionsTable::Instance()->JamMarkerExceptions (pins[pinIdx]); // jam marker exceptions
    
    mcl.Execute();             // execute mcl
    
    // unjam expression
    TimingExceptionsTable::Instance()->UnJamPeriodExceptions(); // unjam period exceptions
    for (int pinIdx = 0; pinIdx < numPins; pinIdx++)
        TimingExceptionsTable::Instance()->UnJamMarkerExceptions (pins[pinIdx]); // unjam marker exceptions
#endif
}

//
// Execute the exceptions in the table. This is for restoring the modified timing after
// MCL execution.
void TimingExceptionsTable::
ReplayExceptions()
{    
    // iterate over period exceptions
    for(const auto & periodException : periodExceptionsTable)
    {
        Expr* ee = periodException.first;
        const UTL::FloatM value = periodException.second;
        ExecuteException (ee, value);
    }
    // iterate over marker exceptions
    for(const auto & markerExceptionList : markerExceptionsTable)
    {
        Expr* ee = markerExceptionList.first;
        for(const auto & markerException : markerExceptionList.second)
        {
            const UTL::FloatM& value = markerException.second;
            const UTL::PinML& pins = markerException.first;
            ExecuteException (ee, value, pins);
        }
    }
}

TimingExceptionsTable* TimingExceptionsTable::instance = NULL; // instantiate singleton pointer

#if defined (PHASE_EXEC_LIB)
//
// find the named row in the named waveform table and return pair<rowIdx,subRowIdx>. Return <rowIdx,-1> for a main
// row and <-1,-1> for not found
static const pair<int, int> FindWaveformTableRow (const UNO_WaveformTable* waveform, const string &rowName)
{
    static pair<int,int> notFound(-1,-1);
    if (!waveform) return notFound;

    int numRow = waveform->GetNumMainRows();
    //
    // just check all of the main rows first
    for (int rowIdx = 0; rowIdx < numRow; rowIdx++)
    {
        const UNO_WaveformRow *row = waveform->GetRow(rowIdx);
        if (row && rowName == row->GetRowName()) 
            return make_pair(rowIdx, -1);
    } 
    //
    // we're still here, now check the sub-rows
    for (int rowIdx = 0; rowIdx < numRow; rowIdx++)
    {
        int numSubRows = waveform->GetNumSubRows(rowIdx);
        for (int subRowIdx = 0; subRowIdx < numSubRows; subRowIdx++)
        {
            const UNO_WaveformRow *sub_row = waveform->GetRow(rowIdx, subRowIdx);
            if (sub_row && rowName == sub_row->GetRowName()) 
                return make_pair(rowIdx, subRowIdx);
        }
    }
    return notFound;
}


// utility function, take the marker expression name (should be in the form waveformtablename.row.direction.edge)
// and get the PinML associated with the row
static bool parseTimingExpr (string exprName, Expr* ee, PinML &pins)
{
    bool rval = true;

    vector<string> fields;
    string remainingString = exprName;
    ostringstream errMsg;

    for (size_t dotLoc = remainingString.find('.'); 
         dotLoc != remainingString.npos; dotLoc = remainingString.find('.'))
    {
        fields.push_back(remainingString.substr(0, dotLoc));
        remainingString = remainingString.substr(dotLoc+1);
    }
    fields.push_back(remainingString);
    //
    // Get the waveform table that contains the expression
    UNO_WaveformTable* waveform = static_cast<UNO_WaveformTable*>(TR_FindSymbol(fields[0].c_str(), EV_UWAVEFORM_TABLE));
    if (!waveform)
    {
        errMsg << "WaveformTable " << fields[0] << " was not found.";
        throw runtime_error (errMsg.str());
    }

    // 
    // Now find the row that contains the expression
    static pair<int,int> notFound(-1,-1);
    pair<int,int> waveformTableRow = FindWaveformTableRow (waveform, fields[1]);
    if (waveformTableRow == notFound)
    {
        errMsg << "Named waveform row " << fields[0] << "." << fields[1] << " was not found.";
        throw runtime_error (errMsg.str());
    }

    // Get the pin list from the row.
    int rowIdx = waveformTableRow.first;
    int subRowIdx = waveformTableRow.second;
    const UNO_WaveformRow *row = waveform->GetRow(rowIdx, subRowIdx);                
    pins =  UTL_GetPinMLFromPgid(row->GetPgid());
    if (!pins.Valid())
    {
        errMsg << "Waveform row " << fields[0] << "." << fields[1] << " does not have a valid pin list.";
        throw runtime_error (errMsg.str());
    }

    //
    // Now find the cell that contains the expression
    evPS_CellStatus status = EV_PS_CELL_VIRGIN;
    UNO_WaveformRow::WS_Component section = UNO_WaveformRow::WSC_FIRST_FMT;
    int edgeIdx = 0;
    bool found = false;
    if (subRowIdx == -1)
        const_cast<UNO_WaveformRow*>(row)->ChkHomogeneousStatus();

    for (int sectionIdx = UNO_WaveformRow::WSC_FIRST_FMT; (found == false) && (sectionIdx < UNO_WaveformRow::WSC_LAST_FMT); sectionIdx++)
    {
        section = (UNO_WaveformRow::WS_Component)sectionIdx;
        if (!row->HasSection(section))
            continue;
        
        int numEdges = row->GetNumMarkerEvents(section);
        for (edgeIdx = 0;  (found == false) && (edgeIdx < numEdges); edgeIdx++)
        {
            if (row->GetTimingExpr(section, edgeIdx, &status) == ee)
            {
                found = true;
                break;
            }
        }
        if (found) break;
    }
    if (!found)
    {
        errMsg << "Expression " << exprName << " was not found in waveform table" << fields[0];
        throw runtime_error (errMsg.str());
    }

    //
    // if this is a main row and the sub-rows are not homogeneous, we need
    // to remove the pins from any sub-rows that differ from the main row.
    if (subRowIdx == -1 && status & EV_PS_CELL_NONHOMOGENEOUS)
    {
        int numSubRows = waveform->GetNumSubRows(rowIdx);
        for (int lsubRowIdx = 0; lsubRowIdx < numSubRows; lsubRowIdx++)
        {
            const UNO_WaveformRow *subRow = waveform->GetRow(rowIdx, lsubRowIdx);
            if (subRow->GetTimingExpr(section, edgeIdx, &status) != ee)
            {
                pins -=  UTL_GetPinMLFromPgid(subRow->GetPgid());
            }
        }
    }
            
    return rval;
}


// Utility function, take the expression name and look up the expression pointer
static Expr* getExpr (const char *exprName)
{
    ostringstream errMsg;
    Expr* rval = BaseSymbol::ExprLookup(exprName);
    if (!rval)
    {
        errMsg << "expression named " << EV_NS(exprName) << " was not found.";
        throw runtime_error (errMsg.str());
    }
    return rval;
}
#endif // PHASE_EXEC_LIB

//
// Get a pin group expression from the cache, or create one if needed.
EVO_PinGroupExpr *EVO_PatSetup::GetPinFilterExpr (PinML pins)
{
    EVO_PinGroupExpr *pinFilter = NULL;
#if defined (PHASE_EXEC_LIB)
    //
    // construct pin filter expression if needed
    if (pins.Valid())
    {
        int pgid = UTL_GetPgidFromPinML(pins);
        if (pinFilterMap == NULL)
            pinFilterMap = new map<int,EVO_PinGroupExpr*>;
        //
        // Check the map to see whether we created this pin filter already
        map<int,EVO_PinGroupExpr*>::iterator pinFilterMapIter = pinFilterMap->lower_bound(pgid);
        if (pinFilterMapIter != pinFilterMap->end() && pinFilterMapIter->first == pgid)
        {   // found it, use this one
            pinFilter = pinFilterMapIter->second;
        }
        else
        {
            pinFilter = new (BASE_SHARED_SHMINFO) EVO_PinGroupExpr(NULL);
            pinFilter->Jam(pgid);
            pinFilterMap->insert (pinFilterMapIter, make_pair(pgid, pinFilter));
        }
    }
#endif
    return pinFilter;
}

//
// Retrieve a reduced Mcl from the cache, or create a new one
EV_Mcl &EVO_PatSetup::GetReducedMcl (Expr* ee, PinML pins)
{
    static EV_Mcl dummy_rval;
#if defined (PHASE_EXEC_LIB)
    int pgid = UTL_GetPgidFromPinML(pins);
    bool pinsValid = pins.Valid();

    if (!ee) throw runtime_error ("null expression.");
    //
    // construct mclMap if needed
    if (reducedMclMap == NULL)
        reducedMclMap = new map<pair<Expr*, int>, EV_Mcl*>();
    //
    // cached of Mcls indexed by the expression and the pin list
    EV_Mcl *newMcl = NULL;
    pair<Expr*, int> key = make_pair(ee, pgid);
    map<pair<Expr*, int>, EV_Mcl*>::iterator reducedMclIter = reducedMclMap->lower_bound(key);
    //
    // Check the cache for the mcl
    if (reducedMclIter != reducedMclMap->end() && reducedMclIter->first == key)         // key was found, return the reduced Mcl
    {
        newMcl = (reducedMclIter->second);
    }
    else   // MCL was not in the cache, create one
    {
        newMcl = new (BASE_SHARED_SHMINFO) EV_Mcl(); // create Mcl
        reducedMclMap->insert (reducedMclIter, make_pair (key, newMcl));  // store the new reduced Mcl in the cache
        newMcl->AddChild(GetSSMcl());         // make SSMcl a child
    }
    if (!newMcl) throw runtime_error ("error creating Mcl");
    //
    // See if the rcelllist needs to be rebuilt
    if (newMcl->NeedsReduce())                  // if the reduced flag is not set
    {
        newMcl->ReadyForReduce();               // clear any existing rcelllist
        EVO_PinGroupExpr *pinFilter = GetPinFilterExpr (pins);
        if (pinFilter)                          // if a pin group was specified
            newMcl->AddRPinFilter(pinFilter);   // add the mcl entry which asserts a pin filter

        ee->MarkForReduce ();                   // mark the expression on which the reduced MCL will be based
        newMcl->Reduce (REDUCE_MARK);           // copy mcl entries dependent on the expression to the rcelllist
        ee -> UnmarkForReduce ();               // unmark the expression

        if (pinFilter)
            newMcl->RemoveRPinFilter();             // add mcl entry which removes pin filter
        newMcl->CloseReduce();                  // flag the MCL as reduced
    }
    return *newMcl;
#endif
    return dummy_rval;
}

//
// Modify the value of a WaveformSet period
void EVO_PatSetup::AdjustPeriod(const UTL::StringS& periodExprName, const UTL::FloatM& value) 
{
#if defined (PHASE_EXEC_LIB)
    try
    {
        ostringstream errMsg;

        // Check for all sites same value
        if (value.GetDataConfig() != SV_SCALAR_S)
        {
            errMsg << "The given value: " << value.GetText() << " was not the same on all sites.";
            throw runtime_error (errMsg.str());
        }
        // 
        // get expression pointer
        Expr* ee = getExpr((const char*)periodExprName);
        TimingExceptionsTable::Instance()->SetPeriodException (this, ee, value);
    }
    catch (runtime_error &e)
    {
        ostringstream errMsg;
        errMsg << "AdjustPeriod: " << e.what();
        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errMsg.str().c_str(), NULL, __FILE__, __LINE__);
    }
#endif
}

//
// AdjustPeriod and AdjustFrequency do the same thing, the value will determine whether it is interpreted
// as a Period or a Frequency.
void EVO_PatSetup::AdjustFrequency(const UTL::StringS& periodExprName, const UTL::FloatM& value) 
{ 
#if defined (PHASE_EXEC_LIB)
    AdjustPeriod(periodExprName, value);
#endif
}

//
// Get the value of a WaveformSet period. If the value has
// been modified, it will return the modified value, otherwise
// it will return the original programmed value.
UTL::FloatM EVO_PatSetup::GetPeriod(const UTL::StringS& periodExprName) const 
{ 
    UTL::FloatM rval;
#if defined (PHASE_EXEC_LIB)
    try
    {
        // get expression pointer
        Expr *ee = NULL;
        std::string name = EV_NS((const char*)periodExprName);
        name += "Per"; // get the period specific derived expression
        ee = getExpr(name.c_str());
        if (ee)
        {
            TimingExceptionsTable::Instance()->JamPeriodExceptions();   
            rval = getFloatM(ee);
            TimingExceptionsTable::Instance()->UnJamPeriodExceptions();   
        }
    }
    catch (runtime_error &e)
    {
        ostringstream errMsg;
        errMsg << "GetPeriod: " << e.what();
        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errMsg.str().c_str(), NULL, __FILE__, __LINE__);
    }
#endif
    return rval;
}

UTL::FloatM EVO_PatSetup::GetFrequency(const UTL::StringS& periodExprName) const 
{ 
    UTL::FloatM rval;
#if defined (PHASE_EXEC_LIB)
    try
    {
        std::string name = EV_NS((const char*)periodExprName);
        name += "Freq"; // get the frequency specific derived expression
        Expr* ee = getExpr(name.c_str());
        TimingExceptionsTable::Instance()->JamPeriodExceptions();   
        rval = getFloatM(ee);
        TimingExceptionsTable::Instance()->UnJamPeriodExceptions();   
    }
    catch (runtime_error &e)
    {
        ostringstream errMsg;
        errMsg << "GetFrequency: " << e.what();
        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errMsg.str().c_str(), NULL, __FILE__, __LINE__);
    }
#endif
    return rval;
}

//
// Modify the timing value of an edge within a WaveformSet
void EVO_PatSetup::AdjustTiming(const UTL::PinML& pins, const UTL::StringS& markerExprName, const UTL::FloatM& value) 
{ 
#if defined (PHASE_EXEC_LIB)
    try
    {
        // get expression pointer
        Expr* ee = getExpr((const char*)markerExprName);

        PinML rowPins;
        if (parseTimingExpr ((const char *)markerExprName, ee, rowPins))
        {
            if (!pins.Valid() || !(pins <= rowPins))
            {
                ostringstream errMsg;
                errMsg << "The given pinlist: " << pins.GetText() << " must be equal to or a subset of the pins in the waveform table row"
                       << " for expression " << (const char *)markerExprName << " which was " << rowPins.GetText();
                throw runtime_error (errMsg.str());
            }
        }
        TimingExceptionsTable::Instance()->SetMarkerException (this, ee, pins, value);
    }
    catch (runtime_error &e)
    {
        ostringstream errMsg;
        errMsg << "AdjustTiming: " << e.what();
        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errMsg.str().c_str(), NULL, __FILE__, __LINE__);
    }
#endif
}


//
// Modify the timing value of an edge within a WaveformSet
void EVO_PatSetup::AdjustTiming(const UTL::PinML& pins, const UTL::StringS& markerExprName, const UTL::FloatM1D& value) 
{ 
#if defined (PHASE_EXEC_LIB)
    try
    {
        // get expression pointer
        Expr* ee = getExpr((const char*)markerExprName);

        if (value.GetSize() != pins.GetNumPins())
        {
                ostringstream errMsg;
                errMsg << "The size of the value array: " << value.GetSize() << " did not match the size of the pin group: " 
                       << pins.GetNumPins() << " for the pin group: " << pins.GetText();
                throw runtime_error (errMsg.str());
        }
        PinML rowPins;
        if (parseTimingExpr ((const char *)markerExprName, ee, rowPins))
        {
            if (!pins.Valid() || !(pins <= rowPins))
            {
                ostringstream errMsg;
                errMsg << "The given pinlist: " << pins.GetText() << " must be equal to or a subset of the pins in the waveform table row"
                       << " for expression " << (const char *)markerExprName << " which was " << rowPins.GetText();
                throw runtime_error (errMsg.str());
            }
        }
        for (int pinIdx = 0; pinIdx < pins.GetNumPins(); pinIdx++)
        {
            AdjustTiming (pins[pinIdx], markerExprName, value[pinIdx]);
        }
    }
    catch (runtime_error &e)
    {
        ostringstream errMsg;
        errMsg << "AdjustTiming: " << e.what();
        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errMsg.str().c_str(), NULL, __FILE__, __LINE__);
    }
#endif
}

//
// Get the timing value of an edge within a WaveformSet
UTL::FloatM1D EVO_PatSetup::GetTiming(const UTL::PinML& pins, const UTL::StringS& markerExprName) const 
{ 
    UTL::FloatM1D rval;
#if defined (PHASE_EXEC_LIB)
    try
    {
        // get expression pointer
        Expr* ee = getExpr((const char*)markerExprName);
        //
        // iterate over the pins within the input pin list
        int numPins = pins.GetNumPins();
        rval.Resize(numPins);
        TimingExceptionsTable::Instance()->JamPeriodExceptions(); // jam period exceptions
        for (int pinIdx = 0; pinIdx < numPins; pinIdx++)
        {
            TimingExceptionsTable::Instance()->JamMarkerExceptions (pins[pinIdx]);
            rval.Slice(pinIdx,pinIdx) = getFloatM(ee);
            TimingExceptionsTable::Instance()->UnJamMarkerExceptions (pins[pinIdx]);
        }
        TimingExceptionsTable::Instance()->UnJamPeriodExceptions(); // unjam period exceptions
    }
    catch (runtime_error &e)
    {
        ostringstream errMsg;
        errMsg << "GetTiming: " << e.what();
        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errMsg.str().c_str(), NULL, __FILE__, __LINE__);
    }
#endif
    return rval;
}

