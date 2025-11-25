/*
  Confidential and Proprietary.  Copyright 2006 by LTX, San Jose, California.
  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States.
  All Rights Reserved.

  LTX reserves all rights, title and interest with respect to copying,
  modification or the distribution of such software programs and associated
  documentation.

  Description:  This file contains the implementation for the PatternSetup class
  Created:      10/18/06 Henk Zantman
  Header:       /vobs/src/include/PatSetup.hxx

*/

#ifndef PAT_SETUP_HXX
#endif

#include <TIPattern.hxx>
#include <PatternGroup.hxx>
#include <WFTData.hxx>
#include <Profiler/Region_Timer.hxx>
#include <TriggerRefId.hxx>
#include <PatternMap.hxx>
#include "UTL_GenBurstExec.h"
#include "TestProg_Stage3.hxx"
#include <set>
#include <stdexcept>
#include <sstream>
#include <UTLErrorHandler.hxx>
#include <DLLFileStatus.hxx> // for resolvingPath
#include <filestuff.h>       // for dir_part
#include <UNO_WaveformTable.h>
#undef TC

// DevelopmentTool (for SendChangedEvent)
#include "EventsAPI.h"

using namespace std;

extern EVX_DIGITAL_CRATE_TYPE evC_TesterType;  /* Digital Hardware Type */
extern int ev_i_am_utlrt;
extern bool LtxUnitTestProgram;
bool EVO_PatSetup::m_inPatternClearFlag = false;
std::map<int,EVO_PinGroupExpr*> *EVO_PatSetup::pinFilterMap = NULL;   // Map of pgid->pin filter pointers created to jam into MCLs

/* *************************************************************************************************************** */
/* *************************************************************************************************************** */
EVO_PatSetup::
EVO_PatSetup () :
    EV_DigitalBase (EV_PAT_SETUP),
    ObjStatus (EV_PS_InitializeDirty),
    PatternList (this),
    PinModes (this),
    Clocking (this),
    Cpgid(),
    PatternMap(),
    PatSetupPgid (),
    Wftids(BASE_TYPED_SHMINFO, 1,0),
    SliceWftids(BASE_TYPED_SHMINFO, 0),
    MasterCellList (),
    SSMcl (),
    ActiveBurstExec (),
    TimingResolver (NULL),
    ArtProgram(FALSE),
    ConfigArray (BASE_SHARED_SHMINFO, sizeof (ev_SegmentConfig)),
    m_ExecArray(BASE_SHARED_SHMINFO),
    PatternBursts(BASE_SHARED_SHMINFO),
    m_AliasMapTC(EVG_PWT_CHANGE),       // clear the EVG_PWT_CHANGE global flag when any of these counters get bumped
    m_ClockingTC(EVG_PWT_CHANGE),
    m_PinModesTC(EVG_PWT_CHANGE),
    m_PatternListTC(EVG_PWT_CHANGE),
    m_WFTRefsTC(EVG_PWT_CHANGE),
    m_PinListTC(EVG_PWT_CHANGE),
    m_SyncRefsTC(EVG_PWT_CHANGE),
    m_ExecPrep_Stage1TC(EVG_PWT_CHANGE),
    m_ExecPrep_Stage1bTC(EVG_PWT_CHANGE),    
    m_ExecPrep_Stage2TC(EVG_PWT_CHANGE),
    m_PatternLoadTC(EVG_PWT_CHANGE),
    reducedMclMap(NULL)
{
    CreateLocalExprs ();
    SSMcl.AddChild (MasterCellList);
    EV_Mcl::HWSpecificInit (SSMcl); // Set the hardware specific attribute on the MCL
    PatSetupPgid.Allocate ();	// Allocate Pgid for the PatSetup object.
    SetupDependencies();
}


/* *************************************************************************************************************** */
EVO_PatSetup::
EVO_PatSetup (const char *name, const char *namespace_arg) :
    m_namespace(namespace_arg, BASE_SHARED_SHMINFO),
    EV_DigitalBase (name, EV_PAT_SETUP),
    ObjStatus (EV_PS_InitializeDirty),
    PatternList (this),
    PinModes (this),
    Clocking (this),
    Cpgid(),
    PatSetupPgid (),
    Wftids(BASE_TYPED_SHMINFO, 1,0),
    SliceWftids(BASE_TYPED_SHMINFO, 0),
    MasterCellList (),
    SSMcl (),
    ActiveBurstExec (),
    TimingResolver (NULL),
    ArtProgram(FALSE),
    ConfigArray (BASE_SHARED_SHMINFO, sizeof (ev_SegmentConfig)),
    m_ExecArray(BASE_SHARED_SHMINFO),
    PatternBursts(BASE_SHARED_SHMINFO),
    m_AliasMapTC(EVG_PWT_CHANGE),       // clear the EVG_PWT_CHANGE global flag when any of these counters get bumped
    m_ClockingTC(EVG_PWT_CHANGE),
    m_PinModesTC(EVG_PWT_CHANGE),
    m_PatternListTC(EVG_PWT_CHANGE),
    m_WFTRefsTC(EVG_PWT_CHANGE),
    m_PinListTC(EVG_PWT_CHANGE),
    m_SyncRefsTC(EVG_PWT_CHANGE),
    m_ExecPrep_Stage1TC(EVG_PWT_CHANGE),
    m_ExecPrep_Stage1bTC(EVG_PWT_CHANGE),    
    m_ExecPrep_Stage2TC(EVG_PWT_CHANGE),
    m_PatternLoadTC(EVG_PWT_CHANGE),
    m_pwtResolverTT(NULL),
    reducedMclMap(NULL)
{
    CreateLocalExprs ();
    SSMcl.AddChild (MasterCellList);
    EV_Mcl::HWSpecificInit (SSMcl); // Set the hardware specific attribute on the MCL
    PatSetupPgid.Allocate ();	// Allocate Pgid for the PatSetup object.
    const char *namespace_name = UTL_FaultIfNull(GetNamespace(), __FILE__, __LINE__);
    string pm_name = string (namespace_name) + "__pm";
    PatternMap = (EVO_PatternMap *)TR_FindSymbol (pm_name.c_str(), EV_PATTERN_MAP);
    if (PatternMap.IsNull())
        PatternMap = new (BASE_SHMINFO)EVO_PatternMap (pm_name.c_str());
    PatternMap->AddAncestor(this);

    // create the pattern group object for this PatSetup object. The
    // name of the object will be <Namespace>__pg.
    string pg_name = string(namespace_name) + "__pg";
    Cpgid.Allocate(pg_name.c_str(), BASE_SYMBOL_SHMINFO, TRUE);

    CheckNullReplace(TRUE); // TRUE -> only process unique ancestors
				// Register with PatternGroup
    EVP_PatternGroup* pg = Cpgid.GetPatternGroup();
    if (pg != NULL)
	pg -> RegisterPatSetup(this);
    SetupDependencies();
}


/* *************************************************************************************************************** */
EVO_PatSetup::
EVO_PatSetup (const EVO_PatSetup &other) :
    EV_DigitalBase (other),
    m_namespace(other.m_namespace, BASE_SHARED_SHMINFO),
    ObjStatus (EV_PS_InitializeDirty),
    PatternList (this),
    PatternMap (other.PatternMap),
    PinModes (other.PinModes, this),
    Clocking (other.Clocking, this),
    Cpgid(other.Cpgid),
    PatSetupPgid (),
    Wftids(BASE_TYPED_SHMINFO, 1,0),
    SliceWftids(BASE_TYPED_SHMINFO, 0),
    MasterCellList (),
    SSMcl (),
    ActiveBurstExec (),
    TimingResolver (NULL),
    ArtProgram(other.ArtProgram),
    ConfigArray (BASE_SHARED_SHMINFO, sizeof (ev_SegmentConfig)),
    m_ExecArray(BASE_SHARED_SHMINFO),
    PatternBursts(BASE_SHARED_SHMINFO),
    m_AliasMapTC(EVG_PWT_CHANGE),       // clear the EVG_PWT_CHANGE global flag when any of these counters get bumped
    m_ClockingTC(EVG_PWT_CHANGE),
    m_PinModesTC(EVG_PWT_CHANGE),
    m_PatternListTC(EVG_PWT_CHANGE),
    m_WFTRefsTC(EVG_PWT_CHANGE),
    m_PinListTC(EVG_PWT_CHANGE),
    m_SyncRefsTC(EVG_PWT_CHANGE),
    m_ExecPrep_Stage1TC(EVG_PWT_CHANGE),
    m_ExecPrep_Stage1bTC(EVG_PWT_CHANGE),    
    m_ExecPrep_Stage2TC(EVG_PWT_CHANGE),
    m_PatternLoadTC(EVG_PWT_CHANGE),
    m_pwtResolverTT(NULL),
    reducedMclMap(NULL)
{
    CreateLocalExprs ();
    SSMcl.AddChild (MasterCellList);
    EV_Mcl::HWSpecificInit (SSMcl); // Set the hardware specific attribute on the MCL
    CheckNullReplace(TRUE); // TRUE -> only process unique ancestors
    PatSetupPgid.Allocate ();	// Allocate Pgid for the PatSetup object.
    PatSetupPgid += other.PatSetupPgid;	// Add other PatSetup pins
    GetPatternMap()->AddAncestor(this);
				// Register with PatternGroup
    EVP_PatternGroup* pg = Cpgid.GetPatternGroup();
    if (pg != NULL)
	pg -> RegisterPatSetup(this);

    SetupDependencies();
}


void EVO_PatSetup::RemoveFromDependents()
{
    int numRows   = GetNumPatternListRows();
    int numBursts = GetNumPatternBursts();
    if (numRows <= 0 && numBursts <= 0)
        return;

    // get other patsetups in the same namespace
    typedef vector<const EVO_PatSetup *> PatSetups;
    PatSetups psetups = GetNamespacePatSetups(true);
    if (psetups.size() == 0) // no other patsetup
        return;

    // remove pattern lists inhertied from me
    for (int idx = 0; idx < numRows; ++idx) {
        EV_PatternListRow *row = PatternList.GetPatternListRow(idx, FALSE);
        if (!row || row->IsInherited())
            continue;

        const char *patternName = row->GetObjectName();
        if (!patternName || !*patternName)
            continue;

        // get the list of patsetups which inherit this row
        vector<EVO_PatSetup *> dependents;
        for (PatSetups::iterator itr = psetups.begin(); itr != psetups.end(); ++itr) {
            if ((*itr)->InheritsPattern(row))
                dependents.push_back(const_cast<EVO_PatSetup *>(*itr));
        }

        // remove the row from dependents
        for (vector<EVO_PatSetup *>::iterator itr = dependents.begin();
             itr != dependents.end(); ++itr) {
            (*itr)->RemoveInheritedPattern(row);
            (*itr)->DoNotify(EVP_PS_PatL_Row_Deleted);
        }
    }

    // remove pattern bursts inhertied from me
    for (int idx = 0; idx < numBursts; ++idx) {
        EV_PatternBurst *burst = PatternBursts[idx].dref();
        if (!burst || burst->IsInherited())
            continue;

        string burstName = burst->GetName();
        if (burstName.empty())
            continue;

        // get the list of patsetups which inherit this burst
        vector<EVO_PatSetup *> dependents;
        for (PatSetups::iterator itr = psetups.begin(); itr != psetups.end(); ++itr) {
            if ((*itr)->InheritsBurst(burstName))
                dependents.push_back(const_cast<EVO_PatSetup *>(*itr));
        }

        // remove the burst from dependents
        for (vector<EVO_PatSetup *>::iterator itr = dependents.begin();
             itr != dependents.end(); ++itr)
            (*itr)->RemoveInheritedBurst(burstName);
    }
}

//
// Check to see whether the bursts/patterns are used elsewhere and query the user if so
bool EVO_PatSetup::
DestroyPatSetup()
{
    vector<string> inheritedPatterns;
    bool rval = true;
    ostringstream message;
    try
    {
        //
        // Check patterns to see whether any are inherited by other pattern setups
        int numRows = GetNumPatternListRows ();
        int numPatternsPrinted = 0;
        for (int row_index = 0; row_index < numRows; row_index++)
        {
            vector<string> patSetups;
            if (PatternList.GetDependantPatSetups(row_index, patSetups))
            {
                if (numPatternsPrinted == 0)
                {
                    message << "PatternSetup: " << EV_NS(GetName()) << " contains the following patterns which ";
                    message << "are inherited by other PatternSetups:" << endl;
                }
                // limit the output to 4 patterns' worth of dependencies
                if (++numPatternsPrinted > 4)
                {
                    message << "..." << endl;
                    break;
                }
                else
                {
                    message << GetPatternListRowObjectName(row_index) << " is inherited by ";
                    for (int ps_index = 0; ps_index < patSetups.size(); ps_index++)
                        message << ((ps_index == 0) ? "" : ", ") << patSetups[ps_index];
                    message << endl;
                }
            }
        }
        int numBursts = GetNumPatternBursts ();
        int numBurstsPrinted = 0;
        for (int row_index = 0; row_index < numBursts; row_index++)
        {
            vector<string> patSetups;
            if (GetPatternBurst(row_index)->GetDependantPatSetups(patSetups))
            {
                if (numBurstsPrinted == 0)
                {
                    message << "PatternSetup: " << EV_NS(GetName()) << " contains the following bursts which ";
                    message << "are inherited by other PatternSetups:" << endl;
                }
                // limit the output to 4 patterns' worth of dependencies
                if (++numBurstsPrinted > 4)
                {
                    message << "..." << endl;
                    break;
                }
                else
                {
                    message << GetPatternBurstName(row_index) << " is inherited by ";
                    for (int ps_index = 0; ps_index < patSetups.size(); ps_index++)
                        message << ((ps_index == 0) ? "" : ", ") << patSetups[ps_index];
                    message << endl;
                }
            }
        }

        //
        // we found some dependancies, query the user whether to continue;
        if (numPatternsPrinted > 0 || numBurstsPrinted > 0)
        {
            message << "If you continue, " <<  EV_NS(GetName()) << " will be deleted and references to the patterns ";
            message << "and bursts will be removed from the other PatternSetups." << endl;
            message << "Are you sure you want to delete " <<  EV_NS(GetName()) << "?" << endl;
            rval = (UTL_ReportError(UTL_ERR_GENERIC_YES_NO_DIALOG, message.str().c_str(), 0, __FILE__, __LINE__) == UTL_ERR_DIALOG_ANSWER_YES);
        }
        if (rval)
            Destruct(); // self destruct
    }
    catch ( const runtime_error &e ) {
        ostringstream errMsg;
        errMsg << __PRETTY_FUNCTION__ << " " << e.what();
        UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), 0, __FILE__, __LINE__);
        rval = FALSE;
    }

    EV_CURTP->UpdateDerivedPrivacy();
    return (rval);
}

void EVO_PatSetup::
SetupDependencies()
{
    // ExecPrep_Stage1 depends on all of the input transaction counters
    m_ExecPrep_Stage1TT.AddTransactionCounter(&m_AliasMapTC);
    m_ExecPrep_Stage1TT.AddTransactionCounter(&m_ClockingTC);
    m_ExecPrep_Stage1TT.AddTransactionCounter(&m_PinModesTC);
    m_ExecPrep_Stage1TT.AddTransactionCounter(&m_PatternListTC);
    m_ExecPrep_Stage1TT.AddTransactionCounter(&m_WFTRefsTC);
    m_ExecPrep_Stage1TT.AddTransactionCounter(&m_PinListTC);
    m_ExecPrep_Stage1TT.AddTransactionCounter(&m_ExecPrep_Stage1TC);

    m_ExecPrep_Stage1bTT.AddTransactionCounter(&m_AliasMapTC);
    m_ExecPrep_Stage1bTT.AddTransactionCounter(&m_ClockingTC);
    m_ExecPrep_Stage1bTT.AddTransactionCounter(&m_PinModesTC);
    m_ExecPrep_Stage1bTT.AddTransactionCounter(&m_PatternListTC);
    m_ExecPrep_Stage1bTT.AddTransactionCounter(&m_WFTRefsTC);
    m_ExecPrep_Stage1bTT.AddTransactionCounter(&m_PinListTC);
    m_ExecPrep_Stage1bTT.AddTransactionCounter(&m_ExecPrep_Stage1TC);
    m_ExecPrep_Stage1bTT.AddTransactionCounter(&m_ExecPrep_Stage1bTC);

    m_ExecPrep_Stage2TT.AddTransactionCounter(&m_AliasMapTC);
    m_ExecPrep_Stage2TT.AddTransactionCounter(&m_ClockingTC);
    m_ExecPrep_Stage2TT.AddTransactionCounter(&m_PinModesTC);
    m_ExecPrep_Stage2TT.AddTransactionCounter(&m_PatternListTC);
    m_ExecPrep_Stage2TT.AddTransactionCounter(&m_WFTRefsTC);
    m_ExecPrep_Stage2TT.AddTransactionCounter(&m_PinListTC);
    m_ExecPrep_Stage2TT.AddTransactionCounter(&m_ExecPrep_Stage1TC);
    m_ExecPrep_Stage2TT.AddTransactionCounter(&m_ExecPrep_Stage1bTC);    
    m_ExecPrep_Stage2TT.AddTransactionCounter(&m_ExecPrep_Stage2TC);

    m_UpdateSyncrefsTT.AddTransactionCounter(&m_SyncRefsTC);
    m_UpdateSyncrefsTT.AddTransactionCounter(&m_PatternListTC);

    m_UpdateWFTIDsTT.AddTransactionCounter(&m_PatternListTC);
    m_UpdateWFTIDsTT.AddTransactionCounter(&m_WFTRefsTC);

    m_SyncPinModePinsTT.AddTransactionCounter(&m_PatternListTC);

    m_LoadPatternsTT.AddTransactionCounter(&m_PatternListTC);
    m_LoadPatternsTT.AddTransactionCounter(&m_PatternLoadTC);

    m_HWMSFlagTT.AddTransactionCounter(&m_HWMSFlagTC);
    m_HWMSFlagTT.AddTransactionCounter(&m_PatternListTC);
}

//-------------------------------------------------------------------------------------------------------------------
// Check to see whether the waveform compile is valid and up to date
//-------------------------------------------------------------------------------------------------------------------
bool EVO_PatSetup::
ValidWaveformCompile() const
{
    return (m_ExecPrep_Stage2TT.IsCurrent());
}

/* *************************************************************************************************************** */
int EVO_PatSetup::
GetNumPatternListRows () const
{
    return PatternList.GetNumRows();
}


/* *************************************************************************************************************** */
boolean EVO_PatSetup::
InsertPatternListRow (int row_index)
{
    boolean ret = FALSE;
    try
    {
        ret = PatternList.InsertRow (row_index);
    if ( ret == TRUE ) {
       DoNotify(EVP_PS_PatL_Row_Added);
    }
    }
    catch ( const runtime_error &e ) {
        ostringstream errMsg;
        errMsg << __PRETTY_FUNCTION__ << " " << e.what();
        UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), 0, __FILE__, __LINE__);
        ret = FALSE;
     }
    return ret;
}


/* *************************************************************************************************************** */
boolean EVO_PatSetup::
DeletePatternListRow (int row_index)
{
    boolean ret = FALSE;
    try
    {
        ret = PatternList.RemoveRow (row_index);
        TR_DEBUG3 (PAT_SETUP, BIT_4, 0, "%s %s incrementing %s", GetName(), __PRETTY_FUNCTION__, "m_PatternListTC");
        m_PatternListTC++;
        SyncPatSetup();
        if ( ret == TRUE ) {
           DoNotify(EVP_PS_PatL_Row_Deleted);
        }
    }
    catch ( const runtime_error &e ) {
        ostringstream errMsg;
        errMsg << __PRETTY_FUNCTION__ << " " << e.what();
        UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), 0, __FILE__, __LINE__);
        ret = FALSE;
    }
    return ret;
}

bool EVO_PatSetup::
SetPatternListRow (const BaseSymbol &obj, int row_index, const char *filename, const char *srcPath, const char *binaryPath)
{

    bool status = false;
    try
    {
        const char *name = obj.GetName();
        std::string errMsg;
        if (!CheckNameExclusivity (name, "SetPatternListRow", errMsg))
            UTL_ReportError (UTL_ERR_GENERIC_WARNING, errMsg.c_str(), 0, __FILE__, __LINE__);
        else
        {
        status = PatternList.SetRow (obj, row_index, TRUE, filename, srcPath, binaryPath);
        if (status)
        {
            TR_DEBUG3 (PAT_SETUP, BIT_4, 0, "%s %s incrementing %s", GetName(), __PRETTY_FUNCTION__, "m_PatternListTC");
          m_PatternListTC++;
          SyncPatSetup();
          DoNotify(EVP_PS_PatL_Changed);
        }
    }
    }
    catch ( const runtime_error &e ) {
        ostringstream errMsg;
        errMsg << __PRETTY_FUNCTION__ << " " << e.what();
        UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), 0, __FILE__, __LINE__);
        status = false;
    }
    return status;
}

//
// setup the row as inherited
bool EVO_PatSetup::
SetPatternListRow(int row_index, const char *parent_pattern, bool check_dependency)
{
    bool status = false;
    try
    {
        status = PatternList.SetRow(row_index, parent_pattern, check_dependency);
        if (status)
        {
            TR_DEBUG3 (PAT_SETUP, BIT_4, 0, "%s %s incrementing %s", GetName(), __PRETTY_FUNCTION__, "m_PatternListTC");
            m_PatternListTC++;
            SyncPatSetup();
            DoNotify(EVP_PS_PatL_Changed);
        }
    }
    catch (const runtime_error& e)
    {
        ostringstream errMsg;
        errMsg << __PRETTY_FUNCTION__ << " " << e.what();
        UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), 0, __FILE__, __LINE__);
        status = false;
    }
    return (status);
}

// true if the row is inherited
bool EVO_PatSetup::
PatternListRowIsInherited(int row_index) const
{
    bool rval = false;
    try
    {
        const EV_PatternListRow *row = PatternList.GetPatternListRow(row_index);
        if (row)
            rval = row->IsInherited();
    }
    catch (const runtime_error& e)
    {
        ostringstream errMsg;
        errMsg << __PRETTY_FUNCTION__ << " " << e.what();
        UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), 0, __FILE__, __LINE__);
        rval = false;
    }
    return (rval);
}

// get the parent patsetup for the inherited row
const char* EVO_PatSetup::
PatternListRowGetInheritedParent(int row_index) const
{
    const char *rval = NULL;
    try
    {
        const EV_PatternListRow *row = PatternList.GetPatternListRow(row_index);
        if (row)
            rval = row->GetInheritedParent();
    }
    catch (const runtime_error& e)
    {
        ostringstream errMsg;
        errMsg << __PRETTY_FUNCTION__ << " " << e.what();
        UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), 0, __FILE__, __LINE__);
        rval = NULL;
    }
    return (rval);
}

void EVO_PatSetup::
RemoveInheritedPattern (const EV_PatternListRow* ancestorRow)
{
    PatternList.RemoveInheritedPattern (ancestorRow);
    TR_DEBUG3 (PAT_SETUP, BIT_4, 0, "%s %s incrementing %s", GetName(), __PRETTY_FUNCTION__, "m_PatternListTC");
    m_PatternListTC++;
    SyncPatSetup();
}

bool EVO_PatSetup::
SetPatternListSubRow(int row_index, int sub_row_index, const char *filename,
                     const char *srcPath, const char *binaryPath)
{
    bool rval = false;
    try
    {
        EV_PatternListRow *row = const_cast<EV_PatternListRow *>(PatternList.GetPatternListRow(row_index));
        if (row)
            rval = row->SetSubRow(sub_row_index, filename, srcPath, binaryPath);
    }
    catch (const runtime_error& e)
    {
        ostringstream errMsg;
        errMsg << __PRETTY_FUNCTION__ << " " << e.what();
        UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), 0, __FILE__, __LINE__);
        rval = false;
    }
    return (rval);
}

int EVO_PatSetup::
GetNumPatternListSubRows(int row_index) const
{
    int rval = -1;
    try
    {
        const EV_PatternListRow *row = PatternList.GetPatternListRow(row_index);
        if (row)
            rval = row->GetNumSubRows();
    }
    catch (const runtime_error& e)
    {
        ostringstream errMsg;
        errMsg << __PRETTY_FUNCTION__ << " " << e.what();
        UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), 0, __FILE__, __LINE__);
        rval = -1;
    }
    return (rval);
}

// true if the pattern name or file paths contain expressions
bool EVO_PatSetup::
PatternListRowHasExpressions(int row_index) const
{
    bool rval = false;
    try
    {
        const EV_PatternListRow *row = PatternList.GetPatternListRow(row_index);
        rval = (row ? row->HasExpressions() : false);
    }
    catch (const runtime_error& e)
    {
        ostringstream errMsg;
        errMsg << __PRETTY_FUNCTION__ << " " << e.what();
        UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), 0, __FILE__, __LINE__);
        rval = false;
    }
    return (rval);
}

bool EVO_PatSetup::
InsertPatternListSubRow(int row_index, int sub_row_index)
{
    bool rval = false;
    try
    {
        EV_PatternListRow *row = const_cast<EV_PatternListRow *>(PatternList.GetPatternListRow(row_index));
        rval = (row) ? row->InsertSubRow(sub_row_index) : false;
    }
    catch (const runtime_error& e)
    {
        ostringstream errMsg;
        errMsg << __PRETTY_FUNCTION__ << " " << e.what();
        UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), 0, __FILE__, __LINE__);
        rval = false;
    }
    return (rval);
}

bool EVO_PatSetup::
DeletePatternListSubRow(int row_index, int sub_row_index)
{
    bool rval = false;
    try
    {
        EV_PatternListRow *row = const_cast<EV_PatternListRow *>(PatternList.GetPatternListRow(row_index));
        rval = (row) ? row->DeleteSubRow(sub_row_index) : false;
    }
    catch (const runtime_error& e)
    {
        ostringstream errMsg;
        errMsg << __PRETTY_FUNCTION__ << " " << e.what();
        UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), 0, __FILE__, __LINE__);
        rval = false;
    }
    return (rval);
}

const BaseSymbol* EVO_PatSetup::
GetPatternListRowObject(int row_index) const
{
    const BaseSymbol *rval = NULL;
    try
    {
        rval = PatternList.GetRowObject(row_index);
    }
    catch (const runtime_error& e)
    {
//        ostringstream errMsg;
//        errMsg << __PRETTY_FUNCTION__ << " " << e.what();
//        UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), 0, __FILE__, __LINE__);
        rval = NULL;
    }
    return (rval);
}

int EVO_PatSetup::
FindPatternListRowObject(const BaseSymbol *sym) const
{
    int rval = -1;
    try
    {
        rval = PatternList.FindRowObject(sym);
    }
    catch (const runtime_error& e)
    {
        ostringstream errMsg;
        errMsg << __PRETTY_FUNCTION__ << " " << e.what();
        UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), 0, __FILE__, __LINE__);
        rval = false;
    }
    return (rval);
}

const char* EVO_PatSetup::
GetPatternListRowObjectName(int row_index) const
{
    const char *rval = NULL;
    try
    {
        rval = PatternList.GetRowObjectName(row_index);
    }
    catch (const runtime_error& e)
    {
//        ostringstream errMsg;
//        errMsg << __PRETTY_FUNCTION__ << " " << e.what();
//        UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), 0, __FILE__, __LINE__);
    }
    return (rval);
}

bool EVO_PatSetup::
SetPatternListRowSourceFile(int row_index, int sub_row_index, const char *filename)
{
    bool rval = true;
    try
    {
        EV_PatternListRow *row = const_cast<EV_PatternListRow *>(PatternList.GetPatternListRow(row_index));
        if (row)
            row->SetPatternFileName(sub_row_index, filename);
        else
            rval = false;
    }
    catch (const runtime_error& e)
    {
        ostringstream errMsg;
        errMsg << __PRETTY_FUNCTION__ << " " << e.what();
        UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), 0, __FILE__, __LINE__);
        rval = false;
    }
    return (rval);
}

bool EVO_PatSetup::
SetPatternListRowSourcePath(int row_index, int sub_row_index, const char *srcPath)
{
    bool rval = true;
    try
    {
        EV_PatternListRow *row = const_cast<EV_PatternListRow *>(PatternList.GetPatternListRow(row_index));
        if (row)
            row->SetPatternSourcePath(sub_row_index, srcPath);
        else
            rval = false;
    }
    catch (const runtime_error& e)
    {
        ostringstream errMsg;
        errMsg << __PRETTY_FUNCTION__ << " " << e.what();
        UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), 0, __FILE__, __LINE__);
        rval = false;
    }
    return (rval);
}

bool EVO_PatSetup::
SetPatternListRowBinaryPath(int row_index, int sub_row_index, const char *binaryPath)
{
    bool rval = true;
    try
    {
        EV_PatternListRow *row = const_cast<EV_PatternListRow *>(PatternList.GetPatternListRow(row_index));
        if (row)
            row->SetPatternBinaryPath(sub_row_index, binaryPath);
        else
            rval = false;
    }
    catch (const runtime_error& e)
    {
        ostringstream errMsg;
        errMsg << __PRETTY_FUNCTION__ << " " << e.what();
        UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), 0, __FILE__, __LINE__);
        rval = false;
    }
    return (rval);
}

const char* EVO_PatSetup::
GetPatternListRowSourceFile(int row_index, int sub_row_index, ev_ExprDisplayMode mode) const
{
    const char *rval = NULL;
    try
    {
        const EV_PatternListRow *row = PatternList.GetPatternListRow(row_index);
        rval = (row ? row->GetPatternFileName(sub_row_index, mode) : NULL);
    }
    catch (const runtime_error& e)
    {
        ostringstream errMsg;
        errMsg << __PRETTY_FUNCTION__ << " " << e.what();
        UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), 0, __FILE__, __LINE__);
        rval = NULL;
    }
    return (rval);
}

const char* EVO_PatSetup::
GetPatternListRowSourcePath(int row_index, int sub_row_index, bool substituteDefault, ev_ExprDisplayMode mode) const
{
    const char *rval = NULL;
    try
    {
        const EV_PatternListRow *row = PatternList.GetPatternListRow(row_index);
        rval = (row ? row->GetPatternSourcePath(sub_row_index, substituteDefault, mode) : NULL);
    }
    catch (const runtime_error& e)
    {
        ostringstream errMsg;
        errMsg << __PRETTY_FUNCTION__ << " " << e.what();
        UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), 0, __FILE__, __LINE__);
        rval = NULL;
    }
    return (rval);
}

const char* EVO_PatSetup::
GetPatternListRowBinaryPath(int row_index, int sub_row_index, bool substituteDefault, ev_ExprDisplayMode mode) const
{
    const char *rval = NULL;
    try
    {
        const EV_PatternListRow *row = PatternList.GetPatternListRow(row_index);
        rval = (row ? row->GetPatternBinaryPath(sub_row_index, substituteDefault, mode) : NULL);
    }
    catch (const runtime_error& e)
    {
        ostringstream errMsg;
        errMsg << __PRETTY_FUNCTION__ << " " << e.what();
        UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), 0, __FILE__, __LINE__);
        rval = NULL;
    }
    return (rval);
}


/* *************************************************************************************************************** */
const char* EVO_PatSetup::
GetPatternListRowTag(int main_row) const
{
    const char *rval = NULL;
    try
    {
        rval = PatternList.GetRowTag(main_row, -1);
    }
    catch (const runtime_error& e)
    {
        ostringstream errMsg;
        errMsg << __PRETTY_FUNCTION__ << " " << e.what();
        UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), 0, __FILE__, __LINE__);
        rval = NULL;
    }
    return (rval);
}

unsigned int EVO_PatSetup::
GetPatternListRowStatus (int main_row) const
{
    unsigned int rval = 0;
    try
    {
        rval = PatternList.GetRowStatus(main_row);
    }
    catch (const runtime_error& e)
    {
        ostringstream errMsg;
        errMsg << __PRETTY_FUNCTION__ << " " << e.what();
        UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), 0, __FILE__, __LINE__);
    }
    return (rval);
}

std::string EVO_PatSetup::
GetPatternListRowStatusMessage (int main_row) const
{
    std::string rval = "";
    try
    {
        rval = PatternList.GetRowStatusMessage(main_row);
    }
    catch (const runtime_error& e)
    {
        ostringstream errMsg;
        errMsg << __PRETTY_FUNCTION__ << " " << e.what();
        UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), 0, __FILE__, __LINE__);
    }
    return (rval);

}

/* *************************************************************************************************************** */
int EVO_PatSetup::
GetPatternListRowIndex(const char *pattern_row_name) const
{
    int rval = -1;
    try
    {
        rval = PatternList.GetRowIndex(pattern_row_name);
    }
    catch (const runtime_error& e)
    {
        ostringstream errMsg;
        errMsg << __PRETTY_FUNCTION__ << " " << e.what();
        UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), 0, __FILE__, __LINE__);
        rval = -1;
    }
    return (rval);
}

/* *************************************************************************************************************** */

boolean EVO_PatSetup::
SetPatternListRowReloadFlag(int row_index)
{
    boolean status = FALSE;
    try
    {
        int num_pat = GetNumPatternListRows();
        for (int row = 0; row < num_pat; row++)
            if (row_index == row || row_index == -1)
                status |= PatternList.SetPatternListRowReloadFlag(row);

        if (status == TRUE)
            DoNotify(EVP_PS_PatL_Changed);

    }
    catch (const runtime_error& e)
    {
        ostringstream errMsg;
        errMsg << __PRETTY_FUNCTION__ << " " << e.what();
        UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), 0, __FILE__, __LINE__);
        status = FALSE;
    }
    return (status);
}

/* *************************************************************************************************************** */

boolean EVO_PatSetup::
ResetPatternListRowReloadFlag(int row_index)
{
    boolean status = FALSE;
    try
    {
        int num_pat = GetNumPatternListRows();
        for (int row = 0; row < num_pat; row++)
            if (row_index == row || row_index == -1)
                status |= PatternList.ResetPatternListRowReloadFlag(row);

        if (status == TRUE)
            DoNotify(EVP_PS_PatL_Changed);
    }
    catch (const runtime_error& e)
    {
        ostringstream errMsg;
        errMsg << __PRETTY_FUNCTION__ << " " << e.what();
        UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), 0, __FILE__, __LINE__);
        status = FALSE;
    }
    return status;
}

// true if this patsetup inherits the given row
bool EVO_PatSetup::
InheritsPattern (const EV_PatternListRow* ancestorRow) const
{
    return PatternList.InheritsPattern(ancestorRow);
}

/* *************************************************************************************************************** */

bool EVO_PatSetup::ResyncAllPatterns(bool force, std::string &msg)
{
  // SPR 158743
  //msg = "\nMarking patterns for reload:\n";
  msg = "\nMarking patterns for revert:\n";
    std::string save = msg;

    // get pattern map
    EVO_PatternMap *patMap = GetPatternMap();
    if (!patMap) {
        msg += "Error: Failed to mark any patterns\n";
        return false;
    }

    int numMapRows = patMap->GetNumRows();
    std::vector<bool> saveRemapFlags(numMapRows, false);

    // set remap flag for patterns in my pattern list
    int numRows = PatternList.GetNumRows();
    for (int rowIndex = 0; rowIndex < numRows; ++rowIndex) {
        // find the row index of the pattern in the pattern map
        int mapRow = patMap->FindPattern(PatternList.GetRowObjectName(rowIndex));
        if (mapRow < 0)
            continue;

        saveRemapFlags[mapRow] = true;         // mark as in my list
        if (patMap->RemapRequested(mapRow)) // flag is already set
            continue;

        if (force) // force resync
            patMap->RequestRemap(mapRow);
        else       // resync as needed: set flag if has a newer .upf file
            patMap->UpdateRemapFlagForTimeStamp(mapRow);
    }

    // save & clear remap flag for patterns not in my pattern list
    for (int idx = 0; idx < numMapRows; ++idx) {
        // if in mylist, don't save to not overwrite during restore
        if (saveRemapFlags[idx])
            saveRemapFlags[idx] = false;
        // if not in my list and the remap flag is set, save & clear
        else if (patMap->RemapRequested(idx)) {
            saveRemapFlags[idx] = true;
            patMap->ClearRemapFlag(idx);
        }
    }

    // resync and return true if no errors
    bool ret = (patMap->CheckAndBindPatterns(true, msg) == 0);

    // restore remap flags
    for (int idx = 0; idx < numMapRows; ++idx) {
        if (saveRemapFlags[idx])
            patMap->RequestRemap(idx);
    }

    msg += (msg == save ? "Nothing to mark\n" : "Done marking\n");

    return ret;
}

bool EVO_PatSetup::ResyncPattern(int rowIndex, std::string &msg)
{
    bool ret = ResyncPattern(rowIndex);

    const char *name = GetPatternListRowObjectName(rowIndex);
    std::ostringstream strm;
    if (ret)
      // SPR 158743
      // "reload" is changed to "revert"
        strm << "\nMarked " << (name ? name : "") << " for revert successfully\n";
    else
        strm << "\nError: Failed to mark "  << (name ? name : "") << " for revert\n";
    msg = strm.str();

    return ret;
}

bool EVO_PatSetup::ResyncPattern(int rowIndex)
{
    // get pattern map
    EVO_PatternMap *patMap = GetPatternMap();
    if (!patMap)
        return false;

    // find the row index of the pattern in the pattern map
    int mapRow = patMap->FindPattern(PatternList.GetRowObjectName(rowIndex));
    if (mapRow < 0)
        return false;

    // save current remap flags
    int numMapRows = patMap->GetNumRows();
    std::vector<bool> saveRemapFlags(numMapRows, false);
    for (int idx = 0; idx < numMapRows; ++idx) {
        if (idx != mapRow) // skip the requested row not to overwrite during restore
            saveRemapFlags[idx] = patMap->RemapRequested(idx);
    }

    // set remap flag only for the requested row
    patMap->ClearAllPatternsRemapFlags();
    patMap->RequestRemap(mapRow);

    // resync and return true if no errors
    bool ret = (patMap->CheckAndBindPatterns(true) == 0);

    // restore remap flags
    for (int idx = 0; idx < numMapRows; ++idx) {
        if (saveRemapFlags[idx])
            patMap->RequestRemap(idx);
    }

    return ret;
}

bool EVO_PatSetup::CreatePattern(int rowIndex, const char *name, const char *patType,
                                 const char *templatePat)
{
    // check if name is valid to create
    if (!name || !ValidPatternName(name, "CreatePattern"))
        return false;

    std::ostringstream strm;

    // check the template pattern
    if (!templatePat || !*templatePat) {
        strm << "Cannot create a pattern " << name << " due to missing template pattern name";
        tr_error_handler(ERR_EVERROR, PAT_SETUP, ERR_TR, "ERROR_1_STR",
                         0, __FILE__, __LINE__, strm.str().c_str());
        return false;
    }
    if (!TR_FindSymbol(templatePat, EV_TI_PATTERN)) {
        strm << "Cannot create a pattern " << name << " due to the invalid template pattern "
             << templatePat;
        tr_error_handler(ERR_EVERROR, PAT_SETUP, ERR_TR, "ERROR_1_STR",
                         0, __FILE__, __LINE__, strm.str().c_str());
        return false;
    }

    // create a pattern using the template pattern
    if (!EVO_TIPattern::CreatePattern(templatePat, patType, name))
        return false;

    // insert the new pattern to the pattern list
    return InsertNewPattern(rowIndex, name, false);
}


static string convertStringSafe (const char* s) { return (s ? string(s) : string()); }

bool EVO_PatSetup::CreatePattern(int rowIndex, const char *name, const char *patType,
                                 const char *pins, const char *aliasMap,
                                 const char *digitalType)
{
    // check if name is valid to create
    if (!name || !ValidPatternName(name, "CreatePattern"))
        return false;

    string nameS = convertStringSafe(name);
    string patTypeS = convertStringSafe(patType);
    string pinsS = convertStringSafe(pins);
    string aliasMapS = convertStringSafe(aliasMap);
    string digitalTypeS = convertStringSafe(digitalType);
    // check for missing arguments
    std::ostringstream strm;
    const char *arg = 0;
    if      (patTypeS.empty())     arg = "Pattern Type";
    else if (pinsS.empty())        arg = "Pin List";
    else if (digitalTypeS.empty()) arg = "Digital Type";
    if (arg) {
        strm << "Cannot create a pattern " << name << " due to missing " << arg;
        tr_error_handler(ERR_EVERROR, PAT_SETUP, ERR_TR, "ERROR_1_STR",
                         0, __FILE__, __LINE__, strm.str().c_str());
        return false;
    }

    // check for missing default paths
    string srcPath = convertStringSafe(GetDefaultSourcePath());
    string binPath = convertStringSafe(GetDefaultBinaryPath());
    if      (srcPath.empty()) arg = "Default Source Path";
    else if (binPath.empty()) arg = "Default Binary Path";
    if (arg) {
        strm << "Cannot create a pattern " << name << " due to missing " << arg;
        tr_error_handler(ERR_EVERROR, PAT_SETUP, ERR_TR, "ERROR_1_STR",
                         0, __FILE__, __LINE__, strm.str().c_str());
        return false;
    }

    // create a pattern using used provided values
    if (!EVO_TIPattern::CreateNewPattern(patTypeS, nameS, srcPath, binPath,
                                         convertStringSafe(GetNamespace()), pinsS, aliasMapS, digitalTypeS))
        return false;

    // insert the new pattern to the pattern list
    return InsertNewPattern(rowIndex, name, true);
}

bool EVO_PatSetup::GetNewPatternDefaults(std::string &patType, std::string &pins,
                                         std::string &aliasMap, std::string &digitalType) const
{
    patType.clear();
    pins.clear();
    aliasMap.clear();
    digitalType.clear();

    const EVP_PatternGroup *pg = Cpgid.GetPatternGroup();
    if (!pg)
      return false;

    // find the first pattern in the namespace
    int              num   = pg->GetNumDependents();
    const PatternLV *first = 0;
    for (int idx = 0; idx < num; ++idx) {
      first = pg->GetDependent(idx);
      if (first)
        break;
    }

    // get the defaults from the first pattern
    if (first) {
        const char *pType = first->GetUserPatternTypeName();
        if (pType) patType = pType;

        const char *aMap = first->GetDefaultAliasMapName();
        if (aMap) aliasMap = aMap;

        const char *dType = first->GetDefaultPinUsageDigitalType();
        if (dType) digitalType = dType;

        const EVP_PinSupportData *pinData = first->GetPinSupportData();
        const char               *pinlist = (pinData ? pinData->GetDefaultPinList() : 0);
        if (pinlist) pins = pinlist;

        return true;
    }

    return false;
}

bool EVO_PatSetup::AddPattern(int rowIndex, const char *path, const char *srcfile)
{
    if (!srcfile)
        return false;

    // check file extension
    std::string filename = srcfile;
    const char *srcExt   = PatternLV::GetSrcExtS();
    size_t      ext      = filename.rfind(srcExt);
    if (ext == std::string::npos || ext != filename.size() - strlen(srcExt)) {
        std::ostringstream strm;
        strm << "Cannot add a pattern source file " << srcfile
             << " due to an invalid file extension. Should be " << srcExt;
        tr_error_handler(ERR_EVERROR, PAT_SETUP, ERR_TR, "ERROR_1_STR",
                         0, __FILE__, __LINE__, strm.str().c_str());
        return false;
    }

    filename.erase(ext); // remove extension
    const char *name = filename.c_str();

    // check if name is valid to create
    if (!ValidPatternName(name, "AddPattern"))
        return false;

    // create a null pattern
    BaseSymbol *pat = new(BASE_SHMINFO) EVO_NullSymbol(name, EV_TI_PATTERN);

    // insert the new pattern to the pattern list
    if (pat && PatternList.InsertRow(rowIndex))
    {
        std::string relPath = ConvertAbsolutePathToRelativePath(path);
        const char *dfltPath = GetDefaultSourcePath();
        if (relPath.empty() || dfltPath && strcmp(dfltPath, relPath.c_str()) == 0)
            PatternList.SetRow(*pat, rowIndex, true, name); // use default path
        else
            PatternList.SetRow(*pat, rowIndex, true, name, relPath.c_str());

        DoNotify(EVP_PS_PatL_Row_Added);
        return (true);
    }
    return (false);
}

std::string EVO_PatSetup::GetPatBuilder(bool force)
{
    const char *builder = tr_find_file(getenv("PATH"), "patBuilder");
    if (!builder)
        return "";

    int tcid;
    {
    SharedMemory::lock shmLock;
    tcid = tr_sp->tcid;
    }

    std::ostringstream strm;
    strm << builder << " +C" << tcid << " -patsetup " << GetName();
    if (force)
        strm << " -force";

    return strm.str();
}

const char *EVO_PatSetup::GetFirstAliasMap()
{
    // get all aliasMaps
    int numAliasMaps = TR_GetNumOfNames(EV_ALIAS_MAP);
    BaseSymbol *objects[numAliasMaps];
    numAliasMaps = EV_GetObjectPtrList(objects, numAliasMaps, EV_ALIAS_MAP);

    // find the first one with a pattern ancestor
    for (int idx = 0; idx < numAliasMaps; ++idx) {
        BaseSymbol *obj = objects[idx];
        if (obj) {
            int num = obj->NumAncestors();
            for (int ancIdx = 0; ancIdx < num; ++ancIdx) {
                BaseStatusObj *anc = obj->GetAncestor(ancIdx);
                if (anc && anc->GetType() == EV_TI_PATTERN)
                    return obj->GetName();
            }
        }
    }

    return 0;
}

bool EVO_PatSetup::ValidPatternName(const char *name, const char *func)
{
    std::string errMsg;
    if (!CheckNameExclusivity(name, func, errMsg)) {
        tr_error_handler(ERR_EVERROR, PAT_SETUP, ERR_TR, "ERROR_1_STR",
                         0, __FILE__, __LINE__, errMsg.c_str());
        return false;
    }

    BaseSymbol *pat = TR_FindSymbol(name);
    if (pat != NULL && pat->GetType() != EV_NULL_SYMBOL) {
        std::ostringstream strm;
        strm << "Cannot create a pattern " << name << " due to a duplicate object name";
        tr_error_handler(ERR_EVERROR, PAT_SETUP, ERR_TR, "ERROR_1_STR",
                         0, __FILE__, __LINE__, strm.str().c_str());
        return false;
    }

    bool err = false;
    if (name[0] != '_' && !isalpha(name[0]))
        err = true;
    else {
        int len = strlen(name);
        for (int idx = 1; idx < len; ++idx) {
            char ch = name[idx];
            if (ch != '_' && !isalpha(ch) && !isdigit(ch)) {
                err = true;
                break;
            }
        }
    }

    if (err) {
        std::ostringstream strm;
        strm << "Invalid pattern name '" << name << "'. Name rule is [_a-zA-Z]([_a-zA-Z0-9])*";
        tr_error_handler(ERR_EVERROR, PAT_SETUP, ERR_TR, "ERROR_1_STR",
                         0, __FILE__, __LINE__, strm.str().c_str());
        return false;
    }


    return true;
}

const EVO_TIPattern *EVO_PatSetup::FindFirstPattern(bool searchNamespace) const
{
    // search pattern list
    int numRows = PatternList.GetNumRows();
    for (int idx = 0; idx < numRows; ++idx) {
        const BaseSymbol *obj = PatternList.GetRowObject(idx);
        if (obj && obj->GetType() == EV_TI_PATTERN)
            return static_cast<const EVO_TIPattern *>(obj);
    }

    // search the namespace
    if (searchNamespace) {
        EVP_PatternGroup *pg = Cpgid.GetPatternGroup();
        int numPSetups = (pg ? pg->GetNumPatSetups() : 0);
        for (int idx = 0; idx < numPSetups; ++idx) {
            const EVO_PatSetup *psetup = pg->GetPatSetup(idx);
            if (psetup && psetup != this) { // skip me
                const EVO_TIPattern *pat = psetup->FindFirstPattern(false);
                if (pat)
                    return pat;
            }
        }
    }

    return 0;
}

bool EVO_PatSetup::InsertNewPattern(int rowIndex, const char *name, bool useDefault)
{
    BaseSymbol *pat = TR_FindSymbol(name, EV_TI_PATTERN);
    if (!pat || !PatternList.InsertRow(rowIndex))
        return false;

    // set load from file
    const char *loadfrom = GetAioLoadFromFile();
    if (!loadfrom || !*loadfrom)
        loadfrom = GetAIODefaultFullFilename();
    pat->PutAioLoadFromFile(loadfrom);

    // insert the new pattern to the pattern list
    if (useDefault) // use default paths
        PatternList.SetRow(*pat, rowIndex, true, name);
    else {
        const char *dfltSrc = GetDefaultSourcePath();
        const char *srcPath = pat->GetAioPathName();
        if (dfltSrc && srcPath && strcmp(dfltSrc, srcPath) == 0)
            srcPath = 0;

        const char *dfltBin = GetDefaultBinaryPath();
        const char *binPath = pat->GetAioPathEvc();
        if (dfltBin && binPath && strcmp(dfltBin, binPath) == 0)
            binPath = 0;

        PatternList.SetRow(*pat, rowIndex, true, name, srcPath, binPath);
    }

    DoNotify(EVP_PS_PatL_Row_Added);
    return true;
}


//
// Get the number of PatternBursts using the pattern in this pattern list row. This value is displayed by
// PatternSetupTool
int EVO_PatSetup::
GetPatternListRowBurstUsage (int row_index)
{
    int rval = 0;
    try
    {
        const BaseSymbol* symb = GetPatternListRowObject(row_index);
        if (!symb)
            return -1;
        int numBursts = GetNumPatternBursts ();
        for (int burst_idx = 0; burst_idx < numBursts; burst_idx++)
            if (GetPatternBurst(burst_idx)->UsesPattern(*symb))
                rval++;
    }
    catch ( const runtime_error &e ) {
        ostringstream errMsg;
        errMsg << __PRETTY_FUNCTION__ << " " << e.what();
        UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), 0, __FILE__, __LINE__);
        rval = false;
    }
    return rval;
}

/* *************************************************************************************************************** */

EVP_OverrideMode EVO_PatSetup::
GetPatternListRowReloadFlag (int row_index) const
{
    EVP_OverrideMode returnFlag = EVP_NoState;
    if (row_index == -1) {
        int numRows = GetNumPatternListRows ();
        for ( int irow = 0; irow < numRows; irow++)
           returnFlag = EVP_OverrideMode(returnFlag | PatternList.GetPatternListRowReloadFlag (irow));
    }
    else {
        returnFlag = PatternList.GetPatternListRowReloadFlag (row_index);
    }

    return returnFlag;
}

//
// Internal only helper functions
int EVO_PatSetup::
GetPatternBurstIdx (const char *pattern_burst_name) const
{
    if (pattern_burst_name)
        for (int idx = 0; idx < PatternBursts.LargestDefined()+1; idx++)
        {
            const char *burst_name = GetPatternBurst(idx)->GetName();
            if (burst_name && strcmp (pattern_burst_name, burst_name) == 0)
                return idx;
        }
    return -1;
}

int EVO_PatSetup::
GetPatternBurstIdx (const EV_PatternBurst *burst) const
{
    if (burst)
        for (int idx = 0; idx < PatternBursts.LargestDefined()+1; idx++)
            if (burst == GetPatternBurst(idx))
                return idx;
    return -1;
}

/* *************************************************************************************************************** */
EV_PatternBurst *EVO_PatSetup::
GetPatternBurst (int idx)
{
    if (idx >= 0 && idx < PatternBursts.LargestDefined()+1 && !PatternBursts[idx].IsNull())
        return PatternBursts[idx].dref();
    else
        throw runtime_error ("no such pattern burst");
}

const EV_PatternBurst *EVO_PatSetup::
GetPatternBurst (int idx) const
{
    if (idx >= 0 && idx < PatternBursts.LargestDefined()+1 && !PatternBursts[idx].IsNull())
        return PatternBursts[idx].dref();
    else
        throw runtime_error ("no such pattern burst");
}

/* *************************************************************************************************************** */
// Pattern Burst APIs
/* *************************************************************************************************************** */
void EVO_PatSetup::
AddPatternBurst (const char *burst_name,      // This API is used by ObjectProcessor
                 const char *PatternRow,
                 const char *StopCount,
                 const char *IgnoreCount)
{
    // Search for existing pattern burst of this name
    std::string errMsg;
    if (!CheckNameExclusivity (burst_name, "AddPatternBurst", errMsg))
        UTL_ReportError (UTL_ERR_GENERIC_WARNING, errMsg.c_str(), 0, __FILE__, __LINE__);
    else
    {
        // Create new pattern burst
        int burst_idx = PatternBursts.LargestDefined()+1;
        PatternBursts[burst_idx] = new (BASE_SHARED_SHMINFO) EV_PatternBurst(burst_name, this, PatternRow, StopCount, IgnoreCount);
    }
}

// This API is used by ObjectProcessor, to set up an inherited pattern burst
void EVO_PatSetup::
AddPatternBurst (const char *burst_name)
{
    // Search for existing pattern burst of this name
     int burst_idx = GetPatternBurstIdx(burst_name);
     if (burst_idx == -1)
     {
         // Create new pattern burst
         burst_idx = PatternBursts.LargestDefined()+1;
         PatternBursts[burst_idx] = new (BASE_SHARED_SHMINFO) EV_PatternBurst(NULL, this);
         SetPatternBurst (burst_idx, burst_name, false); // setup the burst as inherited
     }
}

/* *************************************************************************************************************** */
void EVO_PatSetup::
SetPatternBurstRow (const char *burst_name,   // This API is used by ObjectProcessor
                    int row_idx,
                    const char *row_name,
                    const BaseSymbol &pattern,
                    const char *action,
                    const char *start_label,
                    const char *end_label)
{
    try
    {
        GetPatternBurst(GetPatternBurstIdx(burst_name))->SetRow (row_idx, row_name, action, pattern, start_label, end_label);
    }
    catch ( const runtime_error &e ) {
        ostringstream errMsg;
        errMsg << __PRETTY_FUNCTION__ << " " << e.what();
        UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), 0, __FILE__, __LINE__);
    }
}

int EVO_PatSetup::
GetNumPatternBursts () const
{
    return PatternBursts.LargestDefined()+1;
}

// inserts a placeholder object at burst_idx
bool EVO_PatSetup::
InsertPatternBurst (int burst_idx)
{
    PatternBursts.Skootch (burst_idx);
    PatternBursts[burst_idx] = new (BASE_SHARED_SHMINFO) EV_PatternBurst(NULL, this);

    LTXC::UBI::Events::SendChangedEvent(this);

    return (PatternBursts[burst_idx].IsNull() == false);
}

// removes the object at burst_idx, compresses remaining rows if doSqueeze
bool EVO_PatSetup::
RemovePatternBurst (int burst_idx, bool doSqueeze)
{
    EV_PatternBurst* burst = PatternBursts[burst_idx].dref();
    //
    // If this burst is not inherited, check for burst in other pattern setups which inherit it. We
    // want to warn the user that they will be going away and then delete the inherited bursts.
    if (burst && !burst->IsInherited())
    {
        string burstName = EV_NS(burst->GetName());
        // Check for pat setups which inherit this burst
        vector<EVO_PatSetup*> dependentPatSetups; // list of patsetups which inherit this burst
        vector<const EVO_PatSetup*> pat_setups = GetNamespacePatSetups (true);
        if (!burstName.empty())
        {
            for(const EVO_PatSetup* ps : pat_setups)
                if (ps->InheritsBurst(burstName))
                    dependentPatSetups.push_back(const_cast<EVO_PatSetup*>(ps));
        }
        // we have pat setups which inherit this burst, check with the user whether to continue with deleting
        if (dependentPatSetups.size() > 0)
        {
            ostringstream errMsg;
            errMsg << "You are attempting to delete a pattern burst which is inherited in other PatternSetup objects. If you continue, the inherited bursts will also be removed. The following PatternSetup objects inherit this row: ";
            bool first = true;
            for(const EVO_PatSetup* dependentSetup : dependentPatSetups)
            {
                if (!first)
                    errMsg << ", ";
                else
                    first = false;
                errMsg << dependentSetup->GetName();
            }
            errMsg << ". This operation cannot be undone. Do you wish to continue?";
            if (UTL_ReportError (UTL_ERR_GENERIC_YES_NO_DIALOG, errMsg.str().c_str(), 0, __FILE__, __LINE__) == UTL_ERR_DIALOG_ANSWER_NO)
                return false;

            for(EVO_PatSetup* dependentSetup : dependentPatSetups)
                dependentSetup->RemoveInheritedBurst (burstName);
        }
        delete PatternBursts[burst_idx].dref();
        PatternBursts[burst_idx].Zap();
    }
    if (doSqueeze)
        PatternBursts.Squeeze (burst_idx);
    else
        PatternBursts[burst_idx] = new (BASE_SHARED_SHMINFO) EV_PatternBurst(NULL, this);

    LTXC::UBI::Events::SendChangedEvent(this);

    return true;
}

bool EVO_PatSetup::CheckNameExclusivity (const char *name, std::string funcName, std::string &errMsg)
{
    bool rval = true;
    ostringstream errMsgStr;
    if (GetPatternMap()->FindPattern(name) != -1)
    {
        errMsgStr << "The namespace " << EV_NS(GetNamespace()) << " already contains a pattern named: " << name;
        errMsg = errMsgStr.str();
        rval = false;
    }
    else if (GetPatternMap()->GetPatternBurstByName(name) != NULL)
    {
        errMsgStr << "The namespace " << EV_NS(GetNamespace()) << " already contains a burst named: " << name;
        errMsg = errMsgStr.str();
        rval = false;
    }
    return rval;
}

// set the name field of the pattern burst row, cannot be used to create new rows, use In
bool EVO_PatSetup::
SetPatternBurstName (int burst_idx, const char *burst_name)
{
    bool rval = false;
    try
    {
        std::string errMsg;
        if (!CheckNameExclusivity (burst_name, "SetPatternBurstName", errMsg))
            UTL_ReportError (UTL_ERR_GENERIC_WARNING, errMsg.c_str(), 0, __FILE__, __LINE__);
        else if (EV_CheckNameSyntax (burst_name))
        {
            GetPatternBurst(burst_idx)->SetName(burst_name);
            IncTransactionCount();
            rval = true;
            LTXC::UBI::Events::SendChangedEvent(this);
        }
    }
    catch ( const runtime_error &e ) {
        ostringstream errMsg;
        errMsg << __PRETTY_FUNCTION__ << " " << e.what();
        UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), 0, __FILE__, __LINE__);
        rval = false;
    }
    return rval;
}

bool EVO_PatSetup::
SetPatternBurst (int burst_idx, const char *parent_burst, bool check_dependency) // setup the burst as inherited
{
    bool rval = true;
    try
    {
        if (parent_burst)
        {
            if (GetBurstIdxByName(parent_burst) == -1)
            {
                GetPatternBurst(burst_idx)->SetBurst(parent_burst, check_dependency);
                LTXC::UBI::Events::SendChangedEvent(this);
            }
            else
            {
                ostringstream errMsg;
                errMsg << "SetPatternBurst: " << GetName() << " already contains a burst named " << parent_burst;
                UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), 0, __FILE__, __LINE__);
            }
        }
    }
    catch ( const runtime_error &e ) {
        ostringstream errMsg;
        errMsg << __PRETTY_FUNCTION__ << " " << e.what();
        UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), 0, __FILE__, __LINE__);
        rval = false;
    }
    return rval;
}

const char *EVO_PatSetup::
GetPatternBurstName(int burst_idx) const
{
    const char *rval = NULL;
    try
    {
        rval = GetPatternBurst(burst_idx)->GetName();
    }
    catch ( const runtime_error &e ) {
        ostringstream errMsg;
        errMsg << __PRETTY_FUNCTION__ << " " << e.what();
        UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), 0, __FILE__, __LINE__);
    }
    return rval;
}

bool EVO_PatSetup::
GetPatternBurstHardwareMultisiteFlag(int burst_idx) const
{
    bool rval = false;
    try
    {
       rval = GetPatternBurst(burst_idx)->GetHardwareMultisiteFlag();
    }
    catch (const runtime_error& e)
    {
        ostringstream errMsg;
        errMsg << __PRETTY_FUNCTION__ << " " << e.what();
        UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), 0, __FILE__, __LINE__);
    }
    return (rval);
}

bool EVO_PatSetup::
PatternBurstIsInherited(int burst_idx) const
{
    bool rval = false;
    try
    {
        rval = GetPatternBurst(burst_idx)->IsInherited();
    }
    catch ( const runtime_error &e ) {
        ostringstream errMsg;
        errMsg << __PRETTY_FUNCTION__ << " " << e.what();
        UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), 0, __FILE__, __LINE__);
    }
    return rval;
}

//
// get parent patsetup for the inherited burst
const char* EVO_PatSetup::
PatternBurstGetInheritedParent(int burst_index) const
{
    const char *rval = NULL;
    try
    {
        rval = GetPatternBurst(burst_index)->GetInheritedParent();
    }
    catch (const runtime_error& e)
    {
        ostringstream errMsg;
        errMsg << __PRETTY_FUNCTION__ << " " << e.what();
        UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), 0, __FILE__, __LINE__);
    }
    return (rval);
}

int EVO_PatSetup::
GetPatternBurstNumRows(int burst_idx) const
{
    int rval = -1;
    try
    {
        rval = GetPatternBurst(burst_idx)->GetNumRows();
    }
    catch ( const runtime_error &e ) {
        ostringstream errMsg;
        errMsg << __PRETTY_FUNCTION__ << " " << e.what();
        UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), 0, __FILE__, __LINE__);
    }
    return rval;
}

int EVO_PatSetup::
GetPatternBurstNumExecutableRows(int burst_idx) const
{
    int rval = -1;
    try
    {
        rval = GetPatternBurst(burst_idx)->GetNumExecutableRows();
    }
    catch ( const runtime_error &e ) {
        ostringstream errMsg;
        errMsg << __PRETTY_FUNCTION__ << " " << e.what();
        UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), 0, __FILE__, __LINE__);
    }
    return rval;
}

// insert a placeholder object at burst_row_idx
bool EVO_PatSetup::
InsertPatternBurstRow (int burst_idx, int burst_row_idx)
{
    bool rval = true;
    try
    {
        rval = GetPatternBurst(burst_idx)->InsertRow(burst_row_idx);
        LTXC::UBI::Events::SendChangedEvent(this);
    }
    catch ( const runtime_error &e ) {
        ostringstream errMsg;
        errMsg << __PRETTY_FUNCTION__ << " " << e.what();
        UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), 0, __FILE__, __LINE__);
        rval = false;
    }
    return rval;
}

// remove a row at burst_row_idx
bool EVO_PatSetup::
RemovePatternBurstRow (int burst_idx, int burst_row_idx, bool doSqueeze)
{
    bool rval = true;
    try
    {
        rval = GetPatternBurst(burst_idx)->RemoveRow(burst_row_idx, doSqueeze);
        LTXC::UBI::Events::SendChangedEvent(this);
    }
    catch ( const runtime_error &e ) {
        ostringstream errMsg;
        errMsg << __PRETTY_FUNCTION__ << " " << e.what();
        UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), 0, __FILE__, __LINE__);
        rval = false;
    }
    return rval;
}

const char *EVO_PatSetup::
GetPatternBurstRowName(int burst_idx, int burst_row_idx) const
{
    const char *rval = NULL;
    try
    {
        rval = GetPatternBurst(burst_idx)->GetRowName(burst_row_idx);
    }
    catch ( const runtime_error &e ) {
        ostringstream errMsg;
        errMsg << __PRETTY_FUNCTION__ << " " << e.what();
        UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), 0, __FILE__, __LINE__);
    }
    return rval;
}

void EVO_PatSetup::
SetPatternBurstRowName (int burst_idx, int burst_row_idx, const char *row_name)
{
    try
     {
         return GetPatternBurst(burst_idx)->SetRowName(burst_row_idx, row_name);
     }
    catch ( const runtime_error &e ) {
        ostringstream errMsg;
        errMsg << __PRETTY_FUNCTION__ << " " << e.what();
        UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), 0, __FILE__, __LINE__);
    }

}

const char *EVO_PatSetup::
GetPatternBurstRowPatternName(int burst_idx, int burst_row_idx) const
{
    const char *rval = NULL;
    try
    {
        rval = GetPatternBurst(burst_idx)->GetRowPatternName(burst_row_idx);
    }
    catch ( const runtime_error &e ) {
        ostringstream errMsg;
        errMsg << __PRETTY_FUNCTION__ << " " << e.what();
        UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), 0, __FILE__, __LINE__);
    }
    return rval;
}

void EVO_PatSetup::
SetPatternBurstRowPatternName(int burst_idx, int burst_row_idx, const char *pattern_name)
{
    try
     {
         GetPatternBurst(burst_idx)->SetRowPattern(burst_row_idx, pattern_name);
         LTXC::UBI::Events::SendChangedEvent(this);
     }
    catch ( const runtime_error &e ) {
        ostringstream errMsg;
        errMsg << __PRETTY_FUNCTION__ << " " << e.what();
        UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), 0, __FILE__, __LINE__);
    }
}

const char *EVO_PatSetup::GetPatternBurstRowStartLabel(int burst_idx, int row_idx, ev_ExprDisplayMode mode) const
{
    const char *rval = NULL;
    try
    {
        rval = GetPatternBurst(burst_idx)->GetRowStartLabel(row_idx, mode);
    }
    catch ( const runtime_error &e ) {
        ostringstream errMsg;
        errMsg << __PRETTY_FUNCTION__ << " " << e.what();
        UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), 0, __FILE__, __LINE__);
    }
    return rval;
}

void EVO_PatSetup::SetPatternBurstRowStartLabel (int burst_idx, int row_idx, const char *value)
{
     try
     {
         GetPatternBurst(burst_idx)->SetRowStartLabel(row_idx, value);
         LTXC::UBI::Events::SendChangedEvent(this);
     }
     catch ( const runtime_error &e ) {
         ostringstream errMsg;
         errMsg << __PRETTY_FUNCTION__ << " " << e.what();
         UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), 0, __FILE__, __LINE__);
     }
}
const char *EVO_PatSetup::GetPatternBurstRowEndLabel(int burst_idx, int row_idx, ev_ExprDisplayMode mode) const
{
    const char *rval = NULL;
    try
    {
        rval = GetPatternBurst(burst_idx)->GetRowEndLabel(row_idx, mode);
    }
    catch ( const runtime_error &e ) {
        ostringstream errMsg;
        errMsg << __PRETTY_FUNCTION__ << " " << e.what();
        UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), 0, __FILE__, __LINE__);
    }
    return rval;
}
void EVO_PatSetup::SetPatternBurstRowEndLabel (int burst_idx, int row_idx, const char *value)
{
      try
      {
          GetPatternBurst(burst_idx)->SetRowEndLabel(row_idx, value);
          LTXC::UBI::Events::SendChangedEvent(this);
      }
      catch ( const runtime_error &e ) {
          ostringstream errMsg;
          errMsg << __PRETTY_FUNCTION__ << " " << e.what();
          UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), 0, __FILE__, __LINE__);
      }
}
const char *EVO_PatSetup::GetPatternBurstRowAction(int burst_idx, int row_idx, ev_ExprDisplayMode mode) const
{
    const char *rval = NULL;
    try
    {
        rval = GetPatternBurst(burst_idx)->GetRowAction(row_idx, mode);
    }
    catch ( const runtime_error &e ) {
        ostringstream errMsg;
        errMsg << __PRETTY_FUNCTION__ << " " << e.what();
        UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), 0, __FILE__, __LINE__);
    }
    return rval;
}
//
UTL::BURST_ACTION EVO_PatSetup::GetPatternBurstRowAction(int burst_idx, int row_idx) const
{
    UTL::BURST_ACTION rval = UTL::ACTION_ERROR;
    try
    {
  	rval = GetPatternBurst(burst_idx)->GetRowAction(row_idx);
    }
    catch ( const runtime_error &e ) {
        ostringstream errMsg;
        errMsg << __PRETTY_FUNCTION__ << " " << e.what();
        UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), 0, __FILE__, __LINE__);
    }
    return rval;
}
void EVO_PatSetup::SetPatternBurstRowAction(int burst_idx, int row_idx, const char *value)
{
      try
      {
          GetPatternBurst(burst_idx)->SetRowAction(row_idx, value);
          LTXC::UBI::Events::SendChangedEvent(this);
      }
      catch ( const runtime_error &e ) {
          ostringstream errMsg;
          errMsg << __PRETTY_FUNCTION__ << " " << e.what();
          UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), 0, __FILE__, __LINE__);
      }
}

const char *EVO_PatSetup::GetPatternBurstRowTag(int burst_idx, int row_idx) const
{
    const char *rval = NULL;
    try
    {
        rval = GetPatternBurst(burst_idx)->GetRowTag(row_idx);
    }
    catch ( const runtime_error &e ) {
        ostringstream errMsg;
        errMsg << __PRETTY_FUNCTION__ << " " << e.what();
        UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), 0, __FILE__, __LINE__);
    }
    return rval;
}

const char *EVO_PatSetup::GetPatternBurstRowExecutableTag(int burst_idx, int row_idx) const
{
    const char *rval = NULL;
    try
    {
        rval = GetPatternBurst(burst_idx)->GetRowExecutableTag(row_idx);
    }
    catch ( const runtime_error &e ) {
        ostringstream errMsg;
        errMsg << __PRETTY_FUNCTION__ << " " << e.what();
        UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), 0, __FILE__, __LINE__);
    }
    return rval;
}

unsigned int EVO_PatSetup::GetPatternBurstRowStatusFlags(int burst_idx, int burst_row_idx) const    // return flags showing tool status
{
    unsigned int rval = 0;
    try
    {
        rval = GetPatternBurst(burst_idx)->GetRowToolStatusFlags(burst_row_idx);
    }
    catch (const runtime_error& e)
    {
        ostringstream errMsg;
        errMsg << __PRETTY_FUNCTION__ << " " << e.what();
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg.str().c_str(), 0, __FILE__, __LINE__);
    }
    return rval;
}

const char* EVO_PatSetup::GetPatternBurstRowStatusMessage(int burst_idx, int burst_row_idx) const // return status row message
{
    const char *rval = NULL;
    try
    {
        rval = GetPatternBurst(burst_idx)->GetRowToolStatusMessage(burst_row_idx);
    }
    catch (const runtime_error& e)
    {
        ostringstream errMsg;
        errMsg << __PRETTY_FUNCTION__ << " " << e.what();
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg.str().c_str(), 0, __FILE__, __LINE__);
    }
    return (rval);
}

const char *EVO_PatSetup::GetPatternBurstSingleRowExecution(int burst_idx, ev_ExprDisplayMode mode) const
{
    const char *rval = NULL;
    try
    {
        rval = GetPatternBurst(burst_idx)->GetSingleRowExecution(mode);
    }
    catch ( const runtime_error &e ) {
        ostringstream errMsg;
        errMsg << __PRETTY_FUNCTION__ << " " << e.what();
        UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), 0, __FILE__, __LINE__);
    }
    return rval;
}

void EVO_PatSetup::SetPatternBurstSingleRowExecution (int burst_idx, const char *value)
{
     try
     {
         GetPatternBurst(burst_idx)->SetSingleRowExecution(value);
         LTXC::UBI::Events::SendChangedEvent(this);
     }
     catch ( const runtime_error &e ) {
         ostringstream errMsg;
         errMsg << __PRETTY_FUNCTION__ << " " << e.what();
         UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), 0, __FILE__, __LINE__);
     }
}
const char *EVO_PatSetup::GetPatternBurstStopCount(int burst_idx, ev_ExprDisplayMode mode) const
{
    const char *rval = NULL;
    try
    {
        rval = GetPatternBurst(burst_idx)->GetStopCount(mode);
    }
    catch ( const runtime_error &e ) {
        ostringstream errMsg;
        errMsg << __PRETTY_FUNCTION__ << " " << e.what();
        UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), 0, __FILE__, __LINE__);
    }
    return rval;
}

void EVO_PatSetup::SetPatternBurstStopCount (int burst_idx, const char *value)
{
      try
      {
          GetPatternBurst(burst_idx)->SetStopCount(value);
          LTXC::UBI::Events::SendChangedEvent(this);
      }
      catch ( const runtime_error &e ) {
          ostringstream errMsg;
          errMsg << __PRETTY_FUNCTION__ << " " << e.what();
          UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), 0, __FILE__, __LINE__);
      }
}
const char *EVO_PatSetup::GetPatternBurstIgnoreCount(int burst_idx, ev_ExprDisplayMode mode) const
{
    const char *rval = NULL;
    try
    {
        rval = GetPatternBurst(burst_idx)->GetIgnoreCount(mode);
    }
    catch ( const runtime_error &e ) {
        ostringstream errMsg;
        errMsg << __PRETTY_FUNCTION__ << " " << e.what();
        UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), 0, __FILE__, __LINE__);
    }
    return rval;
}


void EVO_PatSetup::SetPatternBurstIgnoreCount (int burst_idx, const char *value)
{
       try
       {
           GetPatternBurst(burst_idx)->SetIgnoreCount(value);
           LTXC::UBI::Events::SendChangedEvent(this);
       }
       catch ( const runtime_error &e ) {
           ostringstream errMsg;
           errMsg << __PRETTY_FUNCTION__ << " " << e.what();
           UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), 0, __FILE__, __LINE__);
       }
}

int EVO_PatSetup::
GetBurstIdxByName(std::string burstName) const
{
    int numBursts = GetNumPatternBursts ();
    for (int burst_idx = 0; burst_idx < numBursts; burst_idx++)
    {
        if (burstName == EV_NS(GetPatternBurst(burst_idx)->GetName()))
            return burst_idx;
    }
    return -1;
}

//
// true if this patsetup inherits the given row
bool EVO_PatSetup::
InheritsBurst (string burst_name) const
{

    if (!burst_name.empty())
    {
        int row_idx = GetBurstIdxByName(burst_name);
        if (row_idx != -1)
        {
            const EV_PatternBurst* burst = GetPatternBurst (row_idx);
            if (burst && burst->IsInherited())
                return true;
        }
    }
    return false;
}

//
// Remove bursts which inherit from the given burst
void EVO_PatSetup::
RemoveInheritedBurst (string burst_name)
{
    int burst_idx = GetBurstIdxByName(burst_name);
    if (burst_idx != -1)
    {
        delete PatternBursts[burst_idx].dref();
        PatternBursts[burst_idx].Zap();
        PatternBursts.Squeeze (burst_idx);
    }
}

/* *************************************************************************************************************** */

void EVO_PatSetup::
SetHardwareMultisiteFlag (int row_index, bool hwms_flag)
{
    PatternList.SetHardwareMultisiteFlag (row_index, hwms_flag);

    TR_DEBUG3 (PAT_SETUP, BIT_4, 0, "%s %s incrementing %s", GetName(), __PRETTY_FUNCTION__, "m_ExecPrep_Stage1TC");
    m_ExecPrep_Stage1TC++; // flag waveform compiler dirty
} // EVO_PatSetup::SetHardwareMultisiteFlag

/* *************************************************************************************************************** */

bool EVO_PatSetup::
GetHardwareMultisiteFlag (int row_index) const
{
    if (row_index == -1)
        // this flag is set up in SetupSegmentConfig ()
        return (ObjStatus & EV_PS_HardwareMultisite);
    else
        return (PatternList.GetHardwareMultisiteFlag (row_index));
} // EVO_PatSetup::GetHardwareMultisiteFlag


// *****************************************************************************

struct ev_enum_setup_t {
    const char *Name;
    int Value;
};

static ev_enum_setup_t EV_BurstActions[] = {
    {	"Execute",	UTL::ACTION_ENTER_EXIT	},
    {	"Bypass",	UTL::ACTION_NOACTION	},
    {	"Ref",		UTL::ACTION_REFERENCE	}
};

void EVO_PatSetup::
InitializeEnums()
{
    int EnumIndex = ev_EnumCreateType("Burst:", EV_DIM(EV_BurstActions), SystemDefined);
    tr_assert (EnumIndex >= 0);
    for (int ii = 0; ii < EV_DIM(EV_BurstActions); ii++)
	ev_EnumAddElement (EnumIndex, EV_BurstActions[ii].Name, EV_BurstActions[ii].Value);
    EVM_PinModes::InitializeEnum();
}

/* *************************************************************************************************************** */
//-------------------------------------------------------------------------------------------------------------------
// GetPinModesControl returns a pointer to the PinModes container object.
//-------------------------------------------------------------------------------------------------------------------
EVM_PinModes *EVO_PatSetup::
GetPinModesControl ()
{
    return (&PinModes);
}

/* *************************************************************************************************************** */
//-------------------------------------------------------------------------------------------------------------------
// GetPinModesControl returns a const pointer to the PinModes container object.
//-------------------------------------------------------------------------------------------------------------------
const EVM_PinModes *EVO_PatSetup::
GetPinModesControl () const
{
    return (&PinModes);
}

std::string EVO_PatSetup::
ConvertAbsolutePathToRelativePath(std::string path) const
{
    std::string relPath = path;
    if (!path.empty() && path[0] == '/') { // make a relative path
         const char *loadPath = GetAioLoadFromFile();
         loadPath = (!loadPath || !*loadPath ? GetAIODefaultPath() : dir_part(loadPath));
         EV_RefString rel = resolvingPath(loadPath, path.c_str());
         relPath = (rel.isEmpty() ? "." : rel.getString());
    }
    return relPath;
}

/* *************************************************************************************************************** */
//-------------------------------------------------------------------------------------------------------------------
// GetNumPinModesRows returns the number of rows in the PinModes object.
//-------------------------------------------------------------------------------------------------------------------
int EVO_PatSetup::
GetNumPinModesRows () const
{
    return (PinModes.NumRows ());
}

/* *************************************************************************************************************** */
//-------------------------------------------------------------------------------------------------------------------
// find row containing at least one pin of Pgid passed in. Start search from row_index and update row_index with results. Returns true if found.
//-------------------------------------------------------------------------------------------------------------------
bool EVO_PatSetup::
FindPinModesRow (int pgid, int &row_index) const
{
    return (PinModes.FindRow (pgid, row_index, TRUE) != NULL);
}


//-------------------------------------------------------------------------------------------------------------------
// This is basically the same as FindPinModesSubRow, but will return sub_row_index=-1 if the sub row
// values are entirely inherited from the parent row.
bool EVO_PatSetup::
FindPinModesRow (int pgid, int& row_index, int& sub_row_index) const
{
    const EVM_PinModesRow *row = PinModes.FindPinModesRow (pgid);
    int parent_row_index = row ? row->GetParentRowIndex() : -1;
    row_index = row ? row->GetRowIndex() : -1;
    sub_row_index = -1;
    if (parent_row_index != -1)
    {
        sub_row_index = row_index;
        row_index = parent_row_index;
    }
    return (row != NULL);
}

/* *************************************************************************************************************** */
//-------------------------------------------------------------------------------------------------------------------
// find row containing at least one pin of Pgid passed in. Start search from row_index, sub_row_index and update row_index, sub_row_index with results. Returns true if found.
//-------------------------------------------------------------------------------------------------------------------
bool EVO_PatSetup::
FindPinModesSubRow (int pgid, int &row_index, int &sub_row_index, boolean SearchForward) const
{
    return (PinModes.FindSubRow (pgid, row_index, sub_row_index, SearchForward) != NULL);
}

/* *************************************************************************************************************** */
//-------------------------------------------------------------------------------------------------------------------
// PinModesContainsPinGroup returns TRUE incase the addressed row contains a pin group, or pin group expression; it
// returns FALSE otherwise
//-------------------------------------------------------------------------------------------------------------------
boolean EVO_PatSetup::
PinModesContainsPinGroup (int row_index) const
{
    return (PinModes.ContainsPinGroup (row_index));
}

/* *************************************************************************************************************** */
//-------------------------------------------------------------------------------------------------------------------
// GetNumPinModesSubRows returns the number of sub-rows in the PinModeRow object identified by 'row_index'.
//-------------------------------------------------------------------------------------------------------------------
int EVO_PatSetup::
GetNumPinModesSubRows (int row_index) const
{
    return (PinModes.NumSubRows (row_index));
}

/* *************************************************************************************************************** */
//-------------------------------------------------------------------------------------------------------------------
// InsertPinModesRow will insert a row in the PinModes object at 'row_index'.
// This method returns TRUE for a successfull operation, otherwise FALSE.
//-------------------------------------------------------------------------------------------------------------------
void EVO_PatSetup::
InsertPinModesRow (int row_index)
{
    PinModes.InsertRow (row_index);
    DoNotify(EVP_PS_PinM_Row_Added);
}

/* *************************************************************************************************************** */
//-------------------------------------------------------------------------------------------------------------------
// AppendPinModesRow will append a row in the PinModes object after 'row_index'.
// This method returns TRUE for a successfull operation, otherwise FALSE.
//-------------------------------------------------------------------------------------------------------------------
void EVO_PatSetup::
AppendPinModesRow (int row_index)
{
    PinModes.AppendRow (row_index);
    DoNotify(EVP_PS_PinM_Row_Added);
}

/* *************************************************************************************************************** */
//-------------------------------------------------------------------------------------------------------------------
// DeletePinModesRow will delete a row from the PinModes object at 'row_index'.
// This method returns TRUE for a successfull operation, otherwise FALSE.
//-------------------------------------------------------------------------------------------------------------------
void EVO_PatSetup::
DeletePinModesRow (int row_index)
{
    PinModes.DeleteRow (row_index);
    DoNotify(EVP_PS_PinM_Row_Deleted);

    LTXC::UBI::Events::SendChangedEvent(this);
}

/* *************************************************************************************************************** */
//-------------------------------------------------------------------------------------------------------------------
// GetPinModesRow returns a const PinModesRow object at 'sub_row_index' of the 'row_index'.
// Note: Use 'sub_row_index' to get PinModesRow of individual pins for rows created with PinGroup pins.
//       Passing sub_row_index == -1 (default parameter) would return the PinModesRow at 'row_index'.
// This method returns pointer to the PinModesRow object for a successfull operation, otherwise NULL.
//-------------------------------------------------------------------------------------------------------------------
const EVM_PinModesRow *EVO_PatSetup::
GetPinModesRow (int row_index, int sub_row_index) const
{
    return (PinModes.GetRow (row_index, sub_row_index));
}

/* *************************************************************************************************************** */
//-------------------------------------------------------------------------------------------------------------------
// GetPinModesRow returns a non-const PinModesRow object at 'sub_row_index' of the 'row_index'.
// Note: Use 'sub_row_index' to get PinModesRow of individual pins for rows created with PinGroup pins.
//       Passing sub_row_index == -1 (default parameter) would return the PinModesRow at 'row_index'.
// This method returns pointer to the PinModesRow object for a successfull operation, otherwise NULL.
//-------------------------------------------------------------------------------------------------------------------
EVM_PinModesRow *EVO_PatSetup::
GetPinModesRow (int row_index, int sub_row_index)
{
    return (PinModes.GetRow (row_index, sub_row_index));
}

/* *************************************************************************************************************** */
//-------------------------------------------------------------------------------------------------------------------
// ObtainPinModesRow returns a non-const PinModesRow object at 'sub_row_index' of the 'row_index'.
// Note: Use 'sub_row_index' to get PinModesRow of individual pins for rows created with PinGroup pins.
//       Passing sub_row_index == -1 (default parameter) would return the PinModesRow at 'row_index'.
//       If PinModesRow is not available at 'row_index', new one is created.
//       But if PinModesRow is not avaialble at 'sub_row_index', it would return NULL.
// This method returns pointer to the PinModesRow object for a successfull operation, otherwise NULL.
//-------------------------------------------------------------------------------------------------------------------
EVM_PinModesRow *EVO_PatSetup::
ObtainPinModesRow (int row_index, int sub_row_index)
{
    return (PinModes.ObtainRow (row_index, sub_row_index));
}

/* *************************************************************************************************************** */
//-------------------------------------------------------------------------------------------------------------------
// SetPinModesRowCell allows to set the various attribute of PinModesRow identified by 'row_index' and 'sub_row_index'.
// Note: Use 'sub_row_index' to set PinModesRow of individual pins for rows created with PinGroup pins.
//       Passing sub_row_index == -1 would cause attribute of the PinModesRow at 'row_index' being changed.
// This method returns TRUE for a successfull operation, otherwise FALSE.
//-------------------------------------------------------------------------------------------------------------------
boolean EVO_PatSetup::
SetPinModesRowCell(int row_index, int sub_row_index, evPM_pin_modes_col column, const char *user_string)
{
    boolean status = (PinModes.SetRowCell(row_index, sub_row_index, column, user_string));
    if (status == TRUE)
    {
        if (column == EV_PM_BUSPIN)
        {
            if (sub_row_index == -1) {
	    const EVM_PinModesRow *row = PinModes.GetRow(row_index, sub_row_index);
            if (row)
            {
		EV_Pgid rowpgid = row->GetPgid();
		PatSetupPgid += rowpgid;
		SetStatus(EV_PS_SegmentOutOfDate);
	    }
	}

            TR_DEBUG3 (PAT_SETUP, BIT_4, 0, "%s %s incrementing %s", GetName(), __PRETTY_FUNCTION__, "m_WFTRefsTC");
            m_WFTRefsTC++; // if pin list changes we need to set the default aliases again
            DoNotify(EVP_PS_PinM_Row_Added);
	}
        DoNotify(EVP_PS_PinM_Changed);

        LTXC::UBI::Events::SendChangedEvent(this);
    }
    TR_DEBUG3 (PAT_SETUP, BIT_4, 0, "%s %s incrementing %s", GetName(), __PRETTY_FUNCTION__, "m_PinModesTC");
    m_PinModesTC++;
    return (status);
}

/* *************************************************************************************************************** */
//-------------------------------------------------------------------------------------------------------------------
// GetPinModesRowCellChar returns the various attribute of PinModesRow identified by 'row_index' and 'sub_row_index'.
// Note: Use 'sub_row_index' to get PinModesRow of individual pins for rows created with PinGroup pins.
//       Passing sub_row_index == -1 would return attribute of the PinModesRow at 'row_index'.
// This method returns user defined attribute in string format in case of a successfull operation, otherwise NULL.
// It will set Cell status when the passed in status argument, statusPtr, is not equal to NULL.
//-------------------------------------------------------------------------------------------------------------------
const char *EVO_PatSetup::
GetPinModesRowCellChar (int row_index, int sub_row_index, evPM_pin_modes_col column, evPS_CellStatus *statusPtr) const
{
    return (PinModes.GetRowCellChar (row_index, sub_row_index, column, statusPtr));
}

/* *************************************************************************************************************** */
//-------------------------------------------------------------------------------------------------------------------
// GetPinModesRowCellCharWithoutPrefix returns the various attribute (without prefix) of PinModesRow identified by 'row_index' and 'sub_row_index'.
// Note: Use 'sub_row_index' to get PinModesRow of individual pins for rows created with PinGroup pins.
//       Passing sub_row_index == -1 would return attribute of the PinModesRow at 'row_index'.
// This method returns user defined attribute in string format in case of a successfull operation, otherwise NULL.
// It will set Cell status when the passed in status argument, statusPtr, is not equal to NULL.
//-------------------------------------------------------------------------------------------------------------------
const char *EVO_PatSetup::
GetPinModesRowCellCharWithoutPrefix (int row_index, int sub_row_index, evPM_pin_modes_col column, evPS_CellStatus *statusPtr) const
{
    return (PinModes.GetRowCellCharWithoutPrefix (row_index, sub_row_index, column, statusPtr));
}

// returns the string contents of the cell
const char *EVO_PatSetup::
GetPinModesRowCell (int row_index, int sub_row_index, evPM_pin_modes_col column, ev_ExprDisplayMode mode) const
{
    return (PinModes.GetRowCell (row_index, sub_row_index, column, mode));
}

/* ************************************************************************************ */

//----------------------------------------------------------------------------------------
bool EVO_PatSetup::GetPinModesInstrModes(int rowIdx, int subrowIdx, PMStrArray &modes) const
{
    return PinModes.GetInstrModeArray(rowIdx, subrowIdx, modes);
}

//----------------------------------------------------------------------------------------
bool EVO_PatSetup::GetPinModesInstrModeFieldTooltips(PMStrArray &tooltips) const
{
    return PinModes.GetInstrModeFieldTooltips(tooltips);
}

//----------------------------------------------------------------------------------------
bool EVO_PatSetup::GetPinModesInstrModeValOptions(int modeIdx, PMStrArray &options) const
{
    return PinModes.GetInstrModeValOptions(modeIdx, options);
}

//----------------------------------------------------------------------------------------
bool EVO_PatSetup::GetPinModesInstrModeValTooltips(int modeIdx, PMStrArray &tooltips) const
{
    return PinModes.GetInstrModeValTooltips(modeIdx, tooltips);
}

bool EVO_PatSetup::
HasAnyPrimaryPeriodDefined() const
{
    return (Clocking.HasAnyPrimaryPeriodDefined());
}

/* *************************************************************************************************************** */
//-------------------------------------------------------------------------------------------------------------------
// Use SetAutoComputeBasePeriod method to set/reset the BasePeriod computation to auto-compute.
// When set to auto-compute, all the PrimaryPeriod selections are cleared.
//-------------------------------------------------------------------------------------------------------------------
void EVO_PatSetup::
SetAutoComputeBasePeriod (bool val)
{
    Clocking.SetAutoComputeBasePeriod (val);
    DoNotify(EVP_PS_AutoBase_Changed);
}

/* *************************************************************************************************************** */
//-------------------------------------------------------------------------------------------------------------------
// GetAutoComputeBasePeriod returns the current setting of AutoComputeBasePeriod.
//-------------------------------------------------------------------------------------------------------------------
bool EVO_PatSetup::
GetAutoComputeBasePeriod () const
{
    return (Clocking.GetAutoComputeBasePeriod ());
}

/* *************************************************************************************************************** */
//-------------------------------------------------------------------------------------------------------------------
// Use SetClockingDisplayMode method to set/reset the Period/Freqeuncy display selection.
// If 'val = false', it sets to Frequency mode (default setting).
// If 'val = true',  it sets to Period    mode.
// This selection controls the read-only fields on the Clocking panel display.
//-------------------------------------------------------------------------------------------------------------------
void EVO_PatSetup::
SetClockingDisplayMode (bool val)
{
    Clocking.SetDisplayMode (val);
    DoNotify(EVP_PS_Display_Changed);
    LTXC::UBI::Events::SendChangedEvent(this);
}

/* *************************************************************************************************************** */
//-------------------------------------------------------------------------------------------------------------------
// GetClockingDisplayMode returns the current display setting of Frequency (false) or Period (true).
//-------------------------------------------------------------------------------------------------------------------
bool EVO_PatSetup::
GetClockingDisplayMode () const
{
    return (Clocking.IsDisplayModePeriod ());
}

// returns the number of WaveformRefs in the Clocking object
int EVO_PatSetup::GetNumWaveformRefs () const
{
    return (Clocking.GetNumWaveformRefs ());
}

// set WaveformRef object with name 'wf_name' at 'wf_index' location.
void EVO_PatSetup::SetWaveformRef (int wf_index, const char *wf_name)
{
    int         num   = Clocking.GetNumWaveformRefs();
    const char *wfRef = Clocking.GetWaveformRef(wf_index);

    Clocking.SetWaveformRef (wf_index, wf_name);
    Clocking.AddDefaultWaveformTable(wf_index);

    TR_DEBUG3 (PAT_SETUP, BIT_4, 0, "%s %s incrementing %s", GetName(), __PRETTY_FUNCTION__, "m_ClockingTC");
    m_ClockingTC++;
    DoNotify(EVP_PS_Clocking_Changed);

    if (wfRef && *wfRef && Clocking.GetNumWaveformRefs() == num)
        NotifyTestOfChange(PSETUP_TIMESET_ROW_CHANGED);
    else
        NotifyTestOfChange(PSETUP_TIMESET_TABLE_CHANGED, wf_index, RowAdded);

    LTXC::UBI::Events::SendChangedEvent(this);
}

// get WaveformRef name 'wf_index' location.
const char *EVO_PatSetup::GetWaveformRef (int wf_index)
{
    return Clocking.GetWaveformRef (wf_index);
}

// insert a place holder for adding WaveformRef object at 'wf_index'.
bool EVO_PatSetup::InsertWaveformRef (int wf_index)
{
    bool rval = Clocking.InsertWaveformRef (wf_index);
    if ( rval ) {
        DoNotify(EVP_PS_Clocking_Added);
        NotifyTestOfChange(PSETUP_TIMESET_TABLE_CHANGED, wf_index, RowInserted);
        LTXC::UBI::Events::SendChangedEvent(this);
    }
    return rval;
}

// delete the WaveformRef row at the 'wf_index'.
bool EVO_PatSetup::RemoveWaveformRef (int wf_index, bool doSqueeze)
{
    bool rval = Clocking.RemoveWaveformRef (wf_index, doSqueeze);
    if ( rval )
    {
        DoNotify(EVP_PS_Clocking_Deleted);
        LTXC::UBI::Events::SendChangedEvent(this);
    }

    return rval;
}

// return the period expr, affected by the display mode (frequency / period)
const char *EVO_PatSetup::GetWaveformRefCellString (int wf_index, Clocking::Clock clock, EV_TS_DisplayFields field, ev_ExprDisplayMode mode) const
{
    const char *return_value = NULL;
    const Expr *ee = NULL;
     switch (field) {
         case EV_TS_USER_NAME:  return_value = Clocking.GetLastWaveformTable(wf_index); break;
         case EV_TS_USER:   ee = Clocking.GetClockUserExpr (clock, wf_index); break;
         case EV_TS_ACTUAL: ee = (Clocking.IsDisplayModeFreq ()) ?
             Clocking.GetClockActualFreqExpr (clock, wf_index) : Clocking.GetClockActualPeriodExpr (clock, wf_index); break;
         case EV_TS_ERROR:  ee = (Clocking.IsDisplayModeFreq ()) ?
             Clocking.GetClockErrorFreqExpr (clock, wf_index) : Clocking.GetClockErrorPeriodExpr (clock, wf_index); break;
         default: break;
     }
     if (return_value == NULL && ee != NULL)
         return_value = ee->DisplayCell(mode);
     return (return_value);
}

// set the User Value with 'user_value' for WaveformRef object at 'wf_index'.
bool EVO_PatSetup::SetWaveformRefClockUserString (int wf_index, Clocking::Clock clock, const char *user_value)
{
    bool rval = Clocking.SetClockUserString (clock, wf_index, user_value);
    if ( rval ) {
        DoNotify(EVP_PS_Clocking_Changed);
    }
    return rval;
}

bool EVO_PatSetup::SetDisableCompression (int wf_index, bool mode)
{
    bool rval = Clocking.SetDisableCompression(wf_index, mode);
    if (rval) {
		m_ClockingTC++;
        DoNotify(EVP_PS_Clocking_Changed);
	}
    return rval;
}

bool EVO_PatSetup::GetDisableCompression (int wf_index) const
{
    return Clocking.GetDisableCompression(wf_index);
}

const Expr *EVO_PatSetup::GetWaveformRefExpr(int wfIndex, Clocking::Clock clock,
                                             EV_TS_DisplayFields field, bool displayFreq) const
{
    switch (field) {
        case EV_TS_USER:
          return Clocking.GetClockUserExpr(clock, wfIndex);

        case EV_TS_ACTUAL:
          return (displayFreq ? Clocking.GetClockActualFreqExpr(clock, wfIndex)
                              : Clocking.GetClockActualPeriodExpr(clock, wfIndex));

        case EV_TS_ERROR:
          return (displayFreq ? Clocking.GetClockErrorFreqExpr(clock, wfIndex)
                              : Clocking.GetClockErrorPeriodExpr(clock, wfIndex));
    }

    return 0;
}

/* *************************************************************************************************************** */
//-------------------------------------------------------------------------------------------------------------------
// GetClockingControl returns a pointer to the Clocking container object.
//-------------------------------------------------------------------------------------------------------------------
EV_Clocking *EVO_PatSetup::
GetClockingControl ()
{
    return (&Clocking);
}

/* *************************************************************************************************************** */
//-------------------------------------------------------------------------------------------------------------------
// GetClockingControl returns a const pointer to the Clocking container object.
//-------------------------------------------------------------------------------------------------------------------
const EV_Clocking *EVO_PatSetup::
GetClockingControl () const
{
    return (&Clocking);
}

/* *************************************************************************************************************** */
//-------------------------------------------------------------------------------------------------------------------
// GetNumTimeSets returns the number of TimeSets in the Clocking object.
//-------------------------------------------------------------------------------------------------------------------
int EVO_PatSetup::
GetNumTimeSets () const
{
    return (Clocking.GetNumWaveformRefs ());
}

/* *************************************************************************************************************** */
//-------------------------------------------------------------------------------------------------------------------
// Methods to Set the PrimaryPeriod selection for given TimeSet object identified by 'ts_index'.
// Note: When any PrimaryPeriod is set, it resets the AutoBasePeriod selection.
//-------------------------------------------------------------------------------------------------------------------
void EVO_PatSetup::
SetClockPrimaryPeriod (Clocking::Clock clock, int ts_index, bool PP)
{
    TR_DEBUG3 (PAT_SETUP, BIT_4, 0, "%s %s incrementing %s", GetName(), __PRETTY_FUNCTION__, "m_ClockingTC");
    m_ClockingTC++;
    Clocking.SetClockPrimaryPeriod (clock, ts_index, PP);
    DoNotify(EVP_PS_Clocking_Changed);
}

bool EVO_PatSetup::
GetClockPrimaryPeriod (Clocking::Clock clock, int ts_index) const
{
    return (Clocking.GetClockPrimaryPeriod (clock, ts_index));
}

// return the number of waveform tables on row wf_index
int EVO_PatSetup::GetNumWaveformTables (int wf_index) const
{
    return (Clocking.GetNumWaveformTables (wf_index));
}

// set the waveform table at index table_index, on row wf_index
bool EVO_PatSetup::SetWaveformTable (int wf_index, int table_index, const char *wf_table_name)
{
    TR_DEBUG3 (PAT_SETUP, BIT_4, 0, "%s %s incrementing %s", GetName(), __PRETTY_FUNCTION__, "m_ClockingTC");
    m_ClockingTC++;
    bool ret = Clocking.SetWaveformTable (wf_index, table_index, wf_table_name);
    if (ret)
        NotifyTestOfChange(PSETUP_TIMESET_TABLE_CHANGED, wf_index, RowAdded);

    return ret;
}

// insert a place holder for a waveform table at table_index on row wf_index
void EVO_PatSetup::InsertWaveformTable (int wf_index, int table_index)
{
    Clocking.InsertWaveformTable (wf_index, table_index);
    LTXC::UBI::Events::SendChangedEvent(this);
}

// remove the waveform table at table_index on row wf_index
bool EVO_PatSetup::RemoveWaveformTable (int wf_index, int table_index, bool doSqueeze)
{
    bool retVal = Clocking.RemoveWaveformTable (wf_index, table_index, doSqueeze);
    // as for empty wftable retval is false send changeevent anyway
    //if (retVal)
    {
        LTXC::UBI::Events::SendChangedEvent(this);
    }
    return retVal;
}

const char *EVO_PatSetup::GetWaveformTable (int wf_index, int table_index) const
{
    return (Clocking.GetWaveformTable (wf_index, table_index));
}

const char *EVO_PatSetup::GetWaveformTableByPin (int wf_index, EV_Pgid pin) const
{
    return (Clocking.GetWaveformTableByPin (wf_index, pin));
}

const char *EVO_PatSetup::GetWaveformTableByClock (int wf_index, Clocking::Clock clock) const
{
    return (Clocking.GetWaveformTableByClock (wf_index, clock));
}

std::vector<std::string> EVO_PatSetup::GetUniqueWaveformTables() // get all unique waveform table names (in alphabetical order)
{
    std::set<std::string> waveformTableList; // using a set ensures uniqueness and sorts the list
    int numWaveformRef = GetNumWaveformRefs();
    for (int wfRefIdx = 0; wfRefIdx < numWaveformRef; wfRefIdx++)
    {
        int numWaveformTable = GetNumWaveformTables(wfRefIdx);
        for (int wfTableIdx = 0; wfTableIdx < numWaveformTable; wfTableIdx++)
        {
            const char *waveformTable = GetWaveformTable(wfRefIdx, wfTableIdx);
            if (waveformTable)
                waveformTableList.insert(std::string(waveformTable));
        }
    }
    // transform the set into a string upon return.
    return (std::vector<std::string> (waveformTableList.begin(), waveformTableList.end()));
}

std::vector<Clocking::Clock> EVO_PatSetup::GetWaveformRefClocks(int wf_index) const
{
    // return clocks defined with valid values in any wfRef WaveformTables
    std::set<Clocking::Clock> clocks;
    int num = Clocking.GetNumWaveformTables(wf_index);
    for (int idx = 0; idx < num; ++idx) {
        const UNO_WaveformTable *wftable = Clocking.GetWaveformTablePtr(wf_index, idx);
        if (!wftable)
            continue;

        for (int clk = Clocking::T0; clk < Clocking::MaxClock; ++clk) {
            Clocking::Clock type = static_cast<Clocking::Clock>(clk);
            if (wftable->HasPeriodValue(type))
                clocks.insert(type);
        }
    }

    // convert to vector
    return (std::vector<Clocking::Clock>(clocks.begin(), clocks.end()));
}

//-------------------------------------------------------------------------------------------------------------------
// EVO_PatSetup::GetNumInstrumentRows returns the number of Instrument Rows in the Clocking object.
//-------------------------------------------------------------------------------------------------------------------
int EVO_PatSetup::
GetNumInstrumentRows () const
{
    return (Clocking.GetNumInstrumentRows());
}

//-------------------------------------------------------------------------------------------------------------------
// InsertInstrumentRow inserts a new row at the given row_index. This method returns true for a successfull
// operation, otherwise false.
//-------------------------------------------------------------------------------------------------------------------
bool EVO_PatSetup::
InsertInstrumentRow (int row_index)
{
    bool status = false;
    status = Clocking.InsertInstrumentRow (row_index);
    if (status == true) {
       DoNotify(EVP_PS_Clocking_Changed);
    }
    return status;
}

//-------------------------------------------------------------------------------------------------------------------
// RemoveInstrumentRow removes an Instrument row from the container object. Using "doSqueeze == true" will collapse
// the rows, hence deleting the row, and decrementing the number of instrument rows by one.  Using "doSqueeze ==
// false" will clear the row contents but it will not collapse the rows; and the number of instrument rows will not
// change.
// This method returns true for a successfull operation, otherwise false.
//-------------------------------------------------------------------------------------------------------------------
bool EVO_PatSetup::
RemoveInstrumentRow (int row_index, bool doSqueeze)
{
    bool status = false;
    status = Clocking.RemoveInstrumentRow (row_index, doSqueeze);
    if (status == true) {
       DoNotify(EVP_PS_Clocking_Deleted);
    }
    return status;
}

//-------------------------------------------------------------------------------------------------------------------
// SetInstrumentRowCell is a generic method for setting the various fields using s string interface. The method will
// return "true" upon successful addressing; it returns "false" otherwise.
//-------------------------------------------------------------------------------------------------------------------
bool EVO_PatSetup::
SetInstrumentRowCell (int row_index, EV_IR_DataFields cell, const char *string)
{
    bool status = false;
    status = Clocking.SetInstrumentRowCell (row_index, cell, string);
    if (status == true) {
       DoNotify(EVP_PS_Clocking_Changed);
       switch (cell) {
         case EV_IR_T0_USER:
         case EV_IR_PINS:
         case EV_IR_TAG:
           NotifyTestOfChange(PSETUP_INSTR_ROW_CHANGED);
           break;

         default:
           break;
       }
    }
    return status;
}

//-------------------------------------------------------------------------------------------------------------------
// SetInstrumentRowCell is a generic method for setting fiels which support a boolean interface. The method will
// return "true" upon successful addressing; it returns "false" otherwise.
//-------------------------------------------------------------------------------------------------------------------
bool EVO_PatSetup::
SetInstrumentRowCell (int row_index, EV_IR_DataFields cell, bool value)
{
    boolean status = FALSE;
    status = Clocking.SetInstrumentRowCell (row_index, cell, value);
    if (status == true) {
       DoNotify(EVP_PS_Clocking_Changed);
    }
    return status;
}

//-------------------------------------------------------------------------------------------------------------------
// GetInstrumentRowCell is a generic method for obtaining the cell value using s string interface. The method will
// return NULL incase an invalid cell is addressed.
//-------------------------------------------------------------------------------------------------------------------
const char *EVO_PatSetup::
GetInstrumentRowCell (int row_index, EV_IR_DataFields cell) const
{
    EV_IR_DataFields new_cell = cell;
    if (cell == EV_IR_T0_ACTUAL) {
	if (Clocking.IsDisplayModeFreq () == true) {
	    new_cell = EV_IR_T0_ACTUAL_FREQ;
	}
	else {
	    new_cell = EV_IR_T0_ACTUAL_PERIOD;
	}
    }
    if (cell == EV_IR_T0_ERROR) {
	if (Clocking.IsDisplayModeFreq () == true) {
	    new_cell = EV_IR_T0_ERROR_FREQ;
	}
	else {
	    new_cell = EV_IR_T0_ERROR_PERIOD;
	}
    }
    return Clocking.GetInstrumentRowCell (row_index, new_cell);
}

const char *EVO_PatSetup::GetInstrumentRowCellString(int row_index, EV_IR_DataFields cell,
                                                     ev_ExprDisplayMode mode) const
{
    const Expr *expr = GetInstrumentRowCellExpr(row_index, cell);
    return (expr ? expr->DisplayCell(mode) : 0);
}

//-------------------------------------------------------------------------------------------------------------------
// GetInstrumentRowCell is a generic method for obtaining the cell value which support a boolean interface. The
// method will return "false" for invalid cell addressing.
//-------------------------------------------------------------------------------------------------------------------
bool EVO_PatSetup::
GetInstrumentRowCellBool (int row_index, EV_IR_DataFields cell) const
{
    return Clocking.GetInstrumentRowCellBool (row_index, cell);
}

//-------------------------------------------------------------------------------------------------------------------
// GetInstrumentRowCellExpr is a generic method for obtaining the expression pointer of one of the cells.  The
// method will return NULL incase an invalid cell is addressed.
//-------------------------------------------------------------------------------------------------------------------
const Expr *EVO_PatSetup::
GetInstrumentRowCellExpr (int row_index, EV_IR_DataFields cell) const
{
    EV_IR_DataFields new_cell = cell;
    switch (cell) {
      case EV_IR_T0_ACTUAL:
      case EV_IR_T0_ERROR: {
          bool displayFreq = Clocking.IsDisplayModeFreq();
          if (cell == EV_IR_T0_ACTUAL)
	    new_cell = (displayFreq ? EV_IR_T0_ACTUAL_FREQ : EV_IR_T0_ACTUAL_PERIOD);
          else
	    new_cell = (displayFreq ? EV_IR_T0_ERROR_FREQ : EV_IR_T0_ERROR_PERIOD);
          break;
      }

      default:
          break;
    }
    return Clocking.GetInstrumentRowCellExpr (row_index, new_cell);
}

const Expr *EVO_PatSetup::GetInstrumentRowExpr(int rowIndex, EV_IR_DataFields cell,
                                               bool displayFreq) const
{
    EV_IR_DataFields newCell = cell;
    switch (cell) {
      case EV_IR_T0_ACTUAL:
	  newCell = (displayFreq ? EV_IR_T0_ACTUAL_FREQ : EV_IR_T0_ACTUAL_PERIOD);
          break;

      case EV_IR_T0_ERROR:
	  newCell = (displayFreq ? EV_IR_T0_ERROR_FREQ : EV_IR_T0_ERROR_PERIOD);
          break;

      default:
          break;
    }
    return Clocking.GetInstrumentRowCellExpr(rowIndex, newCell);
}

//-------------------------------------------------------------------------------------------------------------------
// ObtainInstrumentRowCellExpr is a generic method for obtaining the expression pointer of one of the cells within
// the instrument clocking panel. This method will generate the expression if the expression does not already exist.
// This is a private member, created for ObjectProcessor program load.
//-------------------------------------------------------------------------------------------------------------------
Expr *EVO_PatSetup::
ObtainInstrumentRowCellExpr (int row_index, EV_IR_DataFields cell)
{
    return Clocking.ObtainInstrumentRowCellExpr (row_index, cell);
}

/* *************************************************************************************************************** */
//-------------------------------------------------------------------------------------------------------------------
// GetNumSyncTimeSets returns the number of SyncTimeSets in the Clocking object.
//-------------------------------------------------------------------------------------------------------------------
int EVO_PatSetup::
GetNumSyncTimeSets () const
{
    return (Clocking.NumSyncTimeSets ());
}

/* *************************************************************************************************************** */
//-------------------------------------------------------------------------------------------------------------------
// Use SetSyncTimeSet to set SyncTimeSet object with name 'sync_ts_name' at 'sync_ts_index' location.
// This method returns true for a successfull operation, otherwise false.
//-------------------------------------------------------------------------------------------------------------------
bool EVO_PatSetup::
SetSyncTimeSet (int sync_ts_index, const char *sync_ts_name)
{
    boolean status = FALSE;
    status = Clocking.SetSyncTimeSetName (sync_ts_index, sync_ts_name);
    TR_DEBUG3 (PAT_SETUP, BIT_4, 0, "%s %s incrementing %s", GetName(), __PRETTY_FUNCTION__, "m_ClockingTC");
    m_ClockingTC++;
    if ( status == TRUE ) {
       DoNotify(EVP_PS_SyncTime_Changed);
       NotifyTestOfChange(PSETUP_SYNCREF_ROW_CHANGED);
    }
    return status;
}

/* *************************************************************************************************************** */
//-------------------------------------------------------------------------------------------------------------------
// Use InsertSyncTimeSet to insert a place holder for adding SyncTimeSet object at 'sync_ts_index'.
// This method returns true for a successfull operation, otherwise false.
//-------------------------------------------------------------------------------------------------------------------
bool EVO_PatSetup::
InsertSyncTimeSet (int sync_ts_index)
{
    bool status = Clocking.InsertSyncTimeSet (sync_ts_index);
    if ( status == TRUE ) {
       DoNotify(EVP_PS_Clocking_Added);
       NotifyTestOfChange(PSETUP_SYNCREF_TABLE_CHANGED, sync_ts_index, RowInserted);
       LTXC::UBI::Events::SendChangedEvent(this);
    }
    return status;
}

/* *************************************************************************************************************** */
//-------------------------------------------------------------------------------------------------------------------
// Use RemoveSyncTimeSet to delete the SyncTimeSet row at the 'sync_ts_index'.
// All other SyncTimeSet objects beyond the 'sync_ts_index' are moved up, as 'sync_ts_index' row is Squeezed out,
// if doSqueeze is TRUE otherwise space remained
//-------------------------------------------------------------------------------------------------------------------
bool EVO_PatSetup::
RemoveSyncTimeSet (int sync_ts_index, bool doSqueeze)
{
    boolean status = FALSE;
    status = Clocking.RemoveSyncTimeSet (sync_ts_index, doSqueeze);
    if ( status == TRUE ) {
       DoNotify(EVP_PS_Clocking_Deleted);
       NotifyTestOfChange(PSETUP_SYNCREF_TABLE_CHANGED, sync_ts_index, RowRemoved);
    }
    return status;
}

/* *************************************************************************************************************** */
//-------------------------------------------------------------------------------------------------------------------
// Methods to Set the A0 PrimaryPeriod selection for given SyncTimeSet object identified by 'sync_ts_index'.
// Note: When any PrimaryPeriod is set, it resets the AutoBasePeriod selection.
//-------------------------------------------------------------------------------------------------------------------
void EVO_PatSetup::
SetA0PrimaryPeriod (int sync_ts_index, bool PP)
{
    Clocking.SetA0PrimaryPeriod (sync_ts_index, PP);
    DoNotify(EVP_PS_SyncTime_Changed);
}

/* *************************************************************************************************************** */
//-------------------------------------------------------------------------------------------------------------------
// Methods to Get the A0 PrimaryPeriod selection for given SyncTimeSet object identified by 'sync_ts_index'.
//-------------------------------------------------------------------------------------------------------------------
bool EVO_PatSetup::
GetA0PrimaryPeriod (int sync_ts_index) const
{
    return (Clocking.GetA0PrimaryPeriod (sync_ts_index));
}

/* *************************************************************************************************************** */
//-------------------------------------------------------------------------------------------------------------------
// GetSyncTimeSetUserExpr returns the UserA0Expr.
// Note: The returned expression is same (irrespective of the DisplayMode set (Period or Frequency))
//-------------------------------------------------------------------------------------------------------------------
void EVO_PatSetup::
GetSyncTimeSetUserExpr (int sync_ts_index, const Expr *&UserA0Expr) const
{
    UserA0Expr = Clocking.GetA0UserExpr (sync_ts_index);
}

/* *************************************************************************************************************** */
//-------------------------------------------------------------------------------------------------------------------
// Use SetSyncTimeSetA0UserString to set the A0 User Value with 'user_value' for SyncTimeSet object at 'sync_ts_index'.
//-------------------------------------------------------------------------------------------------------------------
bool EVO_PatSetup::
SetSyncTimeSetA0UserString (int sync_ts_index, const char *user_value)
{
    boolean status = FALSE;
    status = Clocking.SetA0UserExpr (sync_ts_index, user_value);
    if ( status == TRUE ) {
       DoNotify(EVP_PS_SyncTime_Changed);
       NotifyTestOfChange(PSETUP_SYNCREF_ROW_CHANGED);
    }
    return status;
}

/* *************************************************************************************************************** */
//-------------------------------------------------------------------------------------------------------------------
// Wrapper to return the SyncTimeSetName and UserA0Expr respectively. Returns NULL otherwise.
//-------------------------------------------------------------------------------------------------------------------
const char *EVO_PatSetup::
GetSyncTimeSetCellString (int sync_ts_index, EV_TS_DisplayFields field, ev_ExprDisplayMode mode) const
{
    const char *return_value = NULL;
    switch (field) {
        case EV_TS_USER_NAME:
            return_value = Clocking.GetSyncTimeSetName (sync_ts_index);
            break;

        case EV_TS_USER:
        case EV_TS_ACTUAL:
        case EV_TS_ERROR: {
            const Expr *expr = GetSyncTimeSetExpr(sync_ts_index, field,
                                                  Clocking.IsDisplayModeFreq());
            if (expr)
                return_value = expr->DisplayCell(mode);
            break;
        }

        default: break;
    }
    return (return_value);
}

/* *************************************************************************************************************** */
//-------------------------------------------------------------------------------------------------------------------
// Wrapper to return the ActualA0Expr, ErrorA0Expr and UserA0Expr respectively. Returns NULL otherwise.
// Note: The returned expression could be different based on the DisplayMode set (Period or Frequency)
//-------------------------------------------------------------------------------------------------------------------
const Expr *EVO_PatSetup::GetSyncTimeSetExpr(int syncIndex, EV_TS_DisplayFields field,
                                             bool displayFreq) const
{
    switch (field) {
        case EV_TS_USER:
          return Clocking.GetA0UserExpr(syncIndex);

        case EV_TS_ACTUAL:
          return (displayFreq ? Clocking.GetA0ActualFreqExpr(syncIndex)
                              : Clocking.GetA0ActualPeriodExpr(syncIndex));

        case EV_TS_ERROR:
          return (displayFreq ? Clocking.GetA0ErrorFreqExpr(syncIndex)
                              : Clocking.GetA0ErrorPeriodExpr(syncIndex));
    }

    return 0;
}

const Expr *EVO_PatSetup::GetA0PeriodExpr(int syncIndex) const
{
    return Clocking.GetA0PeriodExpr(syncIndex);
}

const char *EVO_PatSetup::GetSyncTimeSetName(int sync_ts_index) const
{
    return Clocking.GetSyncTimeSetName (sync_ts_index);
}

int EVO_PatSetup::
GetSyncTimeSetIndex (const char *syncName) const
{
    return Clocking.GetSyncTimeSetIndex (syncName);
}

/***********************************************************************************/

bool EVO_PatSetup::HasWaveformRefData(int index) const
{
    return (Clocking.GetTimeSetData(index) != 0);
}

bool EVO_PatSetup::HasInstrumentRowData(int index) const
{
    return (Clocking.GetInstrumentRowData(index) != 0);
}

bool EVO_PatSetup::HasSyncTimeSetData(int index) const
{
    return (Clocking.GetSyncTimeSetData(index) != 0);
}

int EVO_PatSetup::GetBasePeriodParamIndex() const
{
    return Clocking.GetBasePeriodParamIndex();
}

void EVO_PatSetup::NotifyWaveformTableClockChange(EVP_TimeSetEvent  event,
                                                  const BaseSymbol *waveformTbl)
{
    if (event & EVP_TS_C0_Changed) {  // Cn is added or delete from WaveformTable
        int num = Clocking.GetNumWaveformRefs();
        for (int idx = 0; idx < num; ++idx) {
            int numTbls = Clocking.GetNumWaveformTables(idx);
            for (int tidx = 0; tidx < numTbls; ++tidx) {
                if (Clocking.GetWaveformTablePtr(idx, tidx) == waveformTbl) {
                    NotifyTestOfChange(PSETUP_TIMESET_TABLE_CHANGED, idx, RowAdded);
                    break;
                }
            }
        }
    }
    else if (event & EVP_TS_T0_Changed) // clock value changed
        NotifyTestOfChange(PSETUP_TIMESET_ROW_CHANGED);
    else
        return;

    DoNotify(EVP_PS_Clocking_Changed);
}

/* *************************************************************************************************************** */
//-------------------------------------------------------------------------------------------------------------------
// Returns the boards usage for the given site (= 1 to ev_MaxSite)
// If site == 0 or ev_AllSites, it would return the boards usage across all loaded sites.
//-------------------------------------------------------------------------------------------------------------------
const ev_SegmentConfig &EVO_PatSetup::
GetSegmentConfig (ev_SiteNumber site) const
{
    // HACK: To allow to use all installed boads, in case ConcurrentTest is not used
    if ((EV_CURTP -> HasConcurrentTestUsage () == FALSE) && (HasStatus (EV_PS_HardwareMultisite) == false) && (site == ev_AllSites)) {	/* No CCTest object used in test program */
	// Get the segment object which defines the physical boards used
	EV_SegmentObj *segobj = EV_CURTP -> Stage2 () -> GetSegmentObj (EVr_PT_SINGLE_SEGMENT_VSEGID, TRUE);
	if (segobj != NULL) {
	    const ev_SegmentConfig &SegConfig = segobj -> GetSegmentConfig ();
	    return (SegConfig);
	} // if (segobj != NULL)
    } // if ((EV_CURTP -> HasConcurrentTestUsage () == FALSE) && ...)
    if (ValidSite (site) == FALSE) {
	// If site < 1 and > ev_MaxSite, use the index 0 (used for ev_AllSites).
	site = 0;
    }
    EVO_PatSetup *non_const_this = (EVO_PatSetup *)this;
    return ((const ev_SegmentConfig &)(non_const_this -> ConfigArray[site]));
}

/* *************************************************************************************************************** */
void EVO_PatSetup::
NoFunction ()
{
}


/* *************************************************************************************************************** */

void EVO_PatSetup::
SetAncChange__vtl (BaseStatusObj* descendent, const EVO_Status& des_status, EVO_StatusData* des_data)
{
    Region_Timer rt("void EVO_PatSetup::SetAncChange__vtl", __FILE__, __LINE__, 0);
    TR_DEBUG5(PAT_SETUP, BIT_9, 0,
               "PatSetup(Id()= %s)::SetAncChange__vtl(descendent=%s, des_status(ChangedSubObj=%s,ChangedExpr = %s), des_data= %d)",
              EV_NS(Id()), EV_NS(descendent == NULL ? "NULL" : descendent->Id()),
              EV_NS((des_status.IsChangeBitSet(EVO_Status::ChangedSubObj) == true) ? "T" : "F"),
              EV_NS((des_status.IsChangeBitSet(EVO_Status::ChangedExpr) == true) ? "T" : "F"),
              (des_data == NULL) ? 0 : des_data->GetType());


    EVO_StatusData::StatusDataType type = des_data ? des_data->GetType() : EVO_StatusData::UnknownDataType;
    bool callAnc = true;

    if (des_status.IsChangeBitSet(EVO_Status::ChangedExpr) || des_status.IsChangeBitSet(EVO_Status::ChangedExprEquation))
    {
	/* need to check for expression value change in TimeSet */
        if ((des_data != NULL) && (des_data->GetType() == EVO_StatusData::TimeSetStatusData))
        {
            // Make sure the MCLs get flagged dirty
            GetMcl().SetNeedsEval ();
            GetSSMcl().SetNeedsEval ();
        }
    }
    else if ((des_data != NULL) && des_status.IsChangeBitSet(EVO_Status::ChangedSubObj))
    {
        if (type == EVO_StatusData::TIPatStatusData)
        {
            DoNotify(EVP_PS_PatL_Changed);
        }
        else if (type == EVO_StatusData::WFTableStatusData)
        {
            // Handling for pin modes changes which affect the time set objects
            EVO_WFTableStatusData *wf_data = (EVO_WFTableStatusData *)des_data;

            // make sure it is low speed change event
            if (wf_data->GetWFTableEvent() == EVP_PMLowSpeedChanged)
            // alias map changed, notify tool so that it will refresh the necessary field,
            // e.g. PinModes's alias default char
            TR_DEBUG0(PAT_SETUP, BIT_9, 0,
                   "PatSetup notification for AliasMap Status change          !!!");
            DoNotify(EVP_PS_AliasMap_Changed);
            TR_DEBUG3 (PAT_SETUP, BIT_4, 0, "%s %s incrementing %s", GetName(), __PRETTY_FUNCTION__, "m_AliasMapTC");
            m_AliasMapTC++;
        }
        if (descendent != NULL)
        {
            /*
             * handle forward referencing, by replacing any null object
             * in each row's object column with pattern lv objects
             */
            ev_type obj_type = descendent->GetType();
            const BaseSymbol *base_symbol = NULL;
            EVO_TIPattern *pat = NULL;

            if (type == EVO_StatusData::SubObjChange)
            {
                // check to see if we are overlaying/(destructing/creating) a TIPattern object.
                // This will be the case if the type of the old object is EV_NULL_SYMBOL and
                // the previous type of the old symbol is EV_TI_PATTERN.
                EVO_SubObjChangeData *change_data = (EVO_SubObjChangeData *)des_data;
                const BaseSymbol *oldobj = change_data->GetOldSymbol();
                base_symbol = change_data->GetNewSymbol();
                if (base_symbol != NULL)
                {
                    PatternList.UpdateObject(base_symbol);
                    int numBursts = GetNumPatternBursts();
                    for (int ii = 0; ii < numBursts; ii++)
                        GetPatternBurst(ii)->UpdateObject(base_symbol);
                    TR_DEBUG3 (PAT_SETUP, BIT_4, 0, "%s %s incrementing %s", GetName(), __PRETTY_FUNCTION__, "m_PatternListTC");
                    m_PatternListTC++;
                    SyncPatSetup();
                }
            }
            else if (type == EVO_StatusData::LVPatternStatusData)
            {
                pat = (EVO_TIPattern *)descendent;
                PatternLVStatusData *pat_data = (PatternLVStatusData *)des_data;

                if ((pat_data->GetPatternLVEvent() & EVP_PatLVMarkDirty) == EVP_PatLVMarkDirty)
                {
		  EVP_PatternLVStatus pat_status = pat_data->GetPatternLVStatus();
		  /*
		   * Updating wftref via the pattern tool goes through this notification route.
		   * Note that WFTsOutOfData is a lazy notification model. The wftids are sync'ed
		   * back up only during waveform compile or when users open up the pattern sequence tool.
		   */
                    if (pat_status & EVP_StaleWFRefs) // Update the WFTIDs
                    {
                        TR_DEBUG3 (PAT_SETUP, BIT_4, 0, "%s %s incrementing %s", GetName(), __PRETTY_FUNCTION__, "m_WFTRefsTC");
                        m_WFTRefsTC++;
                    }

                    if (pat_status & EVP_StalePinRefs)
                    {
		      SetStatus(EV_PS_DSPRefsOutOfDate);
                        EV_CURTP->Stage2()->ClearPinReferences(Cpgid);
                    }
                    //
                    // if the pattern has changed, make sure the loaders get flagged dirty
                    if (pat_status & (EVP_PatternStale | EVP_StaleWSVectors))
                    {
                        // this will force a pwt update, including flagging the loaders dirty
                        EV_CURTP -> SetChangeFlags (EVG_PWT_CHANGE);
                        PatternList.UpdateRowStatus(pat);
                        int numBursts = GetNumPatternBursts();
                        for (int ii = 0; ii < numBursts; ii++)
                            GetPatternBurst(ii)->UpdateRowStatus(pat);
                    }
                    //
                    // if the pattern triggers have changed, make sure the loaders are notifies
                    if (pat_status & (EVP_StaleTriggers | EVP_StaleSyncRefNames))
                    {
                        PatternList.UpdateRowStatus(pat, true);
                        int numBursts = GetNumPatternBursts();
                        for (int ii = 0; ii < numBursts; ii++)
                            GetPatternBurst(ii)->UpdateRowStatus(pat, true);
                        TR_DEBUG3 (PAT_SETUP, BIT_4, 0, "%s %s incrementing %s", GetName(), __PRETTY_FUNCTION__, "m_SyncRefsTC");
                        m_SyncRefsTC++; // also flag the patSetup syncRefs dirty to update the clocking panel
                        DoNotify(EVP_PS_Clocking_Added);
                    }
                    SyncPatSetup();
                    m_PatternLoadTC++;
                }
                // Notify the TimingResolver of the changes
                TR_DEBUG3 (PAT_SETUP, BIT_4, 0, "%s %s incrementing %s", GetName(), __PRETTY_FUNCTION__, "m_ExecPrep_Stage1TC");
            }
            else if (type == EVO_StatusData::TimeSetStatusData)
            {
	        TimeSetStatusData *ts_status_data = (TimeSetStatusData *)des_data;
                EVP_TimeSetEvent ts_event = ts_status_data->GetTimeSetEvent();
		// Any change to T0/C0 user strings, cause the BasePeriod to be recomputed
                if ((ts_event & EVP_TS_T0_Changed) != EVP_TSSynced)
                {
                    EV_Clocking *clockingObj = GetClockingControl();
                    if (clockingObj != NULL)
                    {
                        clockingObj->ResolvePeriodExprs();
                        bool has_auto_compute_base_period = clockingObj->GetAutoComputeBasePeriod();
                        bool any_more_pp_defined = clockingObj->HasAnyPrimaryPeriodDefined();
                        clockingObj->ConfigActualBase(((has_auto_compute_base_period == true) ? EVs_AutoConfigMode : ((any_more_pp_defined == true) ? EVs_PrimaryPerMode : EVs_PeriodAddrMode)), TRUE);
		    } // if (clockingObj != NULL)
		} // if ((ts_status_data -> GetTimeSetEvent () & ...))

                // notify ctest for clock change
                if (ts_event & (EVP_TS_T0_Changed | EVP_TS_C0_Changed))
                    NotifyWaveformTableClockChange(ts_event, static_cast<BaseSymbol *>(descendent));
                //
                // Note: this is currently being called even for an expression value change, which is a bit of overkill.
                // It's not an issue for runtime performance, however, so for the meantime leave it alone. If we ever
                // get complaints about the execution of PWT resolve after a simple expression change we can revisit.
                TR_DEBUG3 (PAT_SETUP, BIT_4, 0, "%s %s incrementing %s", GetName(), __PRETTY_FUNCTION__, "m_ClockingTC");
                m_ClockingTC++; // changes to waveformsets
	    } // else if (des_data -> GetType () == EVO_StatusData::TimeSetStatusData)
        } // if ((descendent != NULL) && (des_data != NULL))
    }
    else if (des_status.IsChangeBitSet(EVO_Status::DeletedSubObj))
    {
        // sub-object is deleted, e.g. Clocking's TimeSet object destructed
        if (descendent != NULL)
	{
            ev_type obj_type = descendent->GetType();
            if (obj_type == EV_PATTERN_MAP)
            {
                if (descendent == GetPatternMap())
                    PatternMap.SetNull();

            }
            else if (obj_type == EV_UWAVEFORM_TABLE)
            {
                GetClockingControl()->RemoveWaveformTable((UNO_WaveformTable *)descendent);
                TR_DEBUG3 (PAT_SETUP, BIT_4, 0, "%s %s incrementing %s", GetName(), __PRETTY_FUNCTION__, "m_ClockingTC");
                m_ClockingTC++;
            }
            else {
		if (!EV_CURTP->GetSymbolTable().IsInsideTableDestroy() && des_data != NULL) {
		    if (des_data != NULL) {
			const BaseSymbol* obj = des_data->GetOldSymbol();
			if ((obj != 0) && (obj->GetType() == EV_TI_PATTERN) && (des_data->GetType() == EVO_StatusData::SubObjChange)) {
			    const BaseSymbol *null_sym = ((EVO_SubObjChangeData*)des_data)->GetNewSymbol();
			    PatternList.UpdateObject (null_sym);
			    int numBursts = GetNumPatternBursts();
			    for (int ii = 0; ii < numBursts; ii++)
				GetPatternBurst(ii)->UpdateObject(null_sym);
			}
			m_PatternListTC++;
		    }
		}

		else if (obj_type == EV_TI_PATTERN) {
		    // we are in SymbolTable Destroy need to clear the names the TIPattern object
		    // has been destructed. PatSetup will be destructed later, don't want to try
		    // and update Pattner objects during PatSetup destructor.
		    PatternList.ClearRow(((BaseSymbol*)descendent));
		    int numBursts = GetNumPatternBursts();
		    for (int ii = 0; ii < numBursts; ii++)
			GetPatternBurst(ii)->ClearRow(((BaseSymbol*)descendent));
		    m_PatternListTC++;
		}
	    }
	}

	// To avoid PatSetup delete msg to utest/ctest.
	// Don't know why but BaseStatusObj::SetAncChange__vtl() below notifies
	// ancestors using "this" not "descendent". I.E. they are notified
	// PatSetup(this) is deleted not the descendent such as WaveformTable, ...
	// Changing to BaseStatusObj::SetAncChange__vtl(descendent, ...)
	// doesn't make any difference since it's ignored.
	callAnc = false;
    }
    else if (des_status.IsChangeBitSet(EVO_Status::ChangedPwid))
        m_WFTRefsTC++;

    // Pass the change on to the ancestors. This is needed to notify EVO_FlowNode
    // to unlock the previously failed ParamCheck flag.
    if (callAnc)
    BaseStatusObj::SetAncChange__vtl(this, des_status, des_data);
}

// ---------------------------------------------------------------------------
// Notification from the Clocking object for change in InstrumentRow which
// requires the TimingResolver to mark dirty for regeneration of its Period MCLs.
// ---------------------------------------------------------------------------
void EVO_PatSetup::
NotifyInstrumentRowChange(int row, int type)
{
    // Notify the TimingResolver of the changes
    TR_DEBUG3 (PAT_SETUP, BIT_4, 0, "%s %s incrementing %s", GetName(), __PRETTY_FUNCTION__, "m_ClockingTC");
    m_ClockingTC++;

    if (row >= 0)
        NotifyTestOfChange(PSETUP_INSTR_TABLE_CHANGED, row, type);
} // EVO_PatSetup::NotifyInstrumentRowChange ()

//-------------------------------------------------------------------------------------------------------------------
// Call back from the expression when it changes. Used to update
// the PinModes' EVM_PinModesRow Pins pins if a expression change occurs in
// the PinGroups used in the EVM_PinModesRow's Pins expression.
//-------------------------------------------------------------------------------------------------------------------
void EVO_PatSetup::
SetExprChange__vtl(const EVO_Status& status, const Expr *expr)
{
    if (expr != NULL)
    {
        ExprFundementalType FundementalType = expr->GetFundementalType();
        if (FundementalType != EXPR_PIN)
            return (SetChange(status));

        // There is Pins expression changes, take a look and see if there is a need to
        // update and mark as dirty
        if ((Expr::GetProcessType() == EXPR_PROC_UI) &&
            (status.IsChangeBitSet(EVO_Status::ChangedExprEquation) || status.IsChangeBitSet(EVO_Status::ChangedExprValue)))
        {
            EVM_PinModes *PinModesPtr = GetPinModesControl();
            if (PinModesPtr != NULL)
            {
                int pmrId = expr->GetParentLookupId();  // Get PMRId
                // Check if this expression change is not coming from current parent
                if (pmrId != EV_INVALID_PMRID)
                {

                const char *input_string = expr->GetString();
                // find out which TimeSetRow will be effected by this Pin expression
                int main_row, sub_row;
                    PinModesPtr->FindPinModesRow(pmrId, main_row, sub_row);
                    EVM_PinModesRow *pmRowPTR = PinModesPtr->GetRow(main_row);    // go through main row only`
                    if (pmRowPTR != NULL)
                    {
                        bool istatus = pmRowPTR->SetPins(input_string, true);
		    for (int ii = (int)EV_PM_FIRST; ii < (int)EV_PM_LAST; ii++)
                            PinModesPtr->UpdateAllCellStatus(evPM_pin_modes_col(ii));   // Check homogenous status
                        PinModesPtr->ChangeNotify(EV_PM_BUSPIN);   // this does CheckPinDefinitionDuplication()
                }
                }

            }
        }
    }
    return (SetChange(status));  // Let default do it

}

//-------------------------------------------------------------------------------------------------------------------
// Removes the PatternList row which contains the specified pattern object. This is used when
// the Pattern object has a different AliasMap than the PatSetup object.
//-------------------------------------------------------------------------------------------------------------------
bool EVO_PatSetup::
RemovePatternRow(BaseSymbol* targetobj)
{
    bool removed = false;
    removed = PatternList.RemoveRow(targetobj);
    DoNotify(EVP_PS_PatL_Row_Deleted);
    return removed;
}

bool EVO_PatSetup::
IsLocallyDefined(BaseSymbol* targetobj)
{
    bool locally_defined= false;
    locally_defined = PatternList.IsLocallyDefined(targetobj);
    return locally_defined;
}


/* *************************************************************************************************************** */

EVO_PatSetup *EVO_PatSetup::
GetPatSetup__vtl ()
{
    return (this);
}


/* *************************************************************************************************************** */
//-------------------------------------------------------------------------------------------------------------------
// GetSyncRefTriggerNames gets all Sync reference trigger names of the current test program.
//-------------------------------------------------------------------------------------------------------------------
void EVO_PatSetup::
GetSyncRefTriggerNames(ConstCharPtrArray& syncRefTriggerNames) const
{
    EV_TestProg_Stage2* ptrStage2 = EV_CURTP ->Stage2();

    if ( ptrStage2 != NULL )
        ptrStage2 -> GetTriggerRefNames (syncRefTriggerNames);

}


/* *************************************************************************************************************** */
//-------------------------------------------------------------------------------------------------------------------
// function will fill up aliasNames with current active alias char string from
// current actvie alias map

/* *************************************************************************************************************** */
boolean EVO_PatSetup::
ParseAndLoad__vtl ()
{
    return FALSE;
}


/* *************************************************************************************************************** */

int EVO_PatSetup::
FillBaseSymbols (EV_BaseSymbolList &SymbolArray, boolean patterns_only)
{
    SymbolArray.Zap();

    int num_patternlistRows = PatternList.GetNumRows();
    std::set<const UNO_WaveformTable *> uniqueWaveformTables;

    if (patterns_only == FALSE)
    {
        // waveform tables aren't necessarily unique, so use a set to reduce the list
        int num_wftrefs = Clocking.GetNumWaveformRefs();
        for (int wf_index = 0; wf_index < num_wftrefs; wf_index++)
        {
            int num_waveformTables = Clocking.GetNumWaveformTables(wf_index);
            for (int table_index = 0; table_index < num_waveformTables; table_index++)
                uniqueWaveformTables.insert(Clocking.GetWaveformTablePtr (wf_index, table_index));
        }
    }
    SymbolArray.PreSize(num_patternlistRows + uniqueWaveformTables.size());

    // reset total count
    int current_symbol = 0;

    // get pattern objects
    for (int main_row=0; main_row<num_patternlistRows; main_row++) {
	// Do we care about if RowObject is NULL?
	    const BaseSymbol * object = PatternList.GetRowObject(main_row);
	    if ( object != NULL )
	        SymbolArray[current_symbol++] = (BaseSymbol *) object;
	}

    for(const UNO_WaveformTable *wft : uniqueWaveformTables)
    {
            if (wft != NULL)
                SymbolArray[current_symbol++] = const_cast<UNO_WaveformTable *>(wft);
    }
    SymbolArray.SetTransactionCount (GetTransactionCount());
    return current_symbol;
}

// ---------------------------------------------------------------------------

void EVO_PatSetup::
GetPeriodsForWFTNameIds (int domainId, VIntArray &WFTNameIds, VDoubleArray &WFTNameIdPeriods)
{
    double ratio_multi = 1.0;
    ev_SiteNumber display_site = EV_CURTP -> GetDisplayableSite ();
    if (domainId > 0) {
        EVP_PatternGroup* pg = Cpgid.GetPatternGroup();
        if (pg != NULL) {
	    int domain_index = pg -> GetDomainIndex(domainId);
            if (domain_index >= 0) {
                int period_ratio = pg -> GetPeriodRatio(domain_index);
		int domain_ratio = pg -> GetDomainRatio(domain_index);
                ratio_multi = double(domain_ratio)/double(period_ratio);
            }
        }
    }
    const EV_Clocking *clocking = GetClockingControl ();
    WFTNameIdPeriods.Zap (); // clear the return array, before filling it
    TimingExceptionsTable::Instance()->JamPeriodExceptions();
    int num_wftnameids = WFTNameIds.LargestDefined () + 1;
    for (int ii = 0; ii < num_wftnameids; ii++) {
        const EV_WFTNameId WFTNameId_ii = WFTNameIds[ii];
        int wf_idx = Clocking.GetWaveformIndex (WFTNameId_ii);
        const Expr *t0_expr = Clocking.GetClockUserPeriodExpr (Clocking::T0, wf_idx);
        
        if (t0_expr != NULL) {
            WFTNameIdPeriods[ii] = t0_expr -> GetValue (display_site) * ratio_multi;
        }
    }
    TimingExceptionsTable::Instance()->UnJamPeriodExceptions();
}

bool EVO_PatSetup::
GetPeriodsForWFTNameId (int domainId, const EV_WFTNameId &WFTNameId, VDoubleArray &WFTNameIdPeriods)
{
     bool periodProcessed = false;
    double ratio_multi = 1.0;
    ev_SiteNumber display_site = EV_CURTP -> GetDisplayableSite ();
    if (domainId > 0) {
        EVP_PatternGroup* pg = Cpgid.GetPatternGroup();
        if (pg != NULL) {
	    int domain_index = pg -> GetDomainIndex(domainId);
            if (domain_index >= 0) {
                int period_ratio = pg -> GetPeriodRatio(domain_index);
		int domain_ratio = pg -> GetDomainRatio(domain_index);
                ratio_multi = double(domain_ratio)/double(period_ratio);
            }
        }
    }
     WFTNameIdPeriods.Zap (); // clear the return array, before filling it
     TimingExceptionsTable::Instance()->JamPeriodExceptions();
     int wf_idx = Clocking.GetWaveformIndex (WFTNameId);
     const Expr *t0_expr = Clocking.GetClockUserPeriodExpr (Clocking::T0, wf_idx);
     if (t0_expr != NULL) {
         WFTNameIdPeriods[0] = t0_expr -> GetValue (display_site) * ratio_multi;
         periodProcessed = true;
     }
     TimingExceptionsTable::Instance()->UnJamPeriodExceptions();
     return (periodProcessed);
}

const UNO_AliasMap *EVO_PatSetup::
GetAliasMap (EV_Pgid pin) const // get the alias map for the given pin
{
    EVP_PatternGroup* pg = Cpgid.GetPatternGroup();
    return pg ? pg->GetAliasMap(pin) : NULL;
}

const UNO_AliasMap *EVO_PatSetup::GetDefaultAliasMap() const
{
    // get the default from the first pattern
    const EVO_TIPattern *pat = FindFirstPattern();
    return (pat ? pat->GetDefaultAliasMap() : 0);
}

//-------------------------------------------------------------------------------------------------------------------
// Returns Pgid of the PatSetup object.
// It includes all the pins used by PatSetup object : High Speed (from EV_PatternList) + LowSpeed (from EVM_PinModes)
//-------------------------------------------------------------------------------------------------------------------
EV_Pgid EVO_PatSetup::
GetPatSetupPgid () const
{
    return PatSetupPgid;
}

//-------------------------------------------------------------------------------------------------------------------
// Returns Pgid of the PatSetup object.
// It includes only the pins used by PatSetup patterns, not static pins from the PinMode panel
//-------------------------------------------------------------------------------------------------------------------
EV_Pgid EVO_PatSetup::
GetPatSetupPatternPgid () const
{
  EV_Pgid rval = EV_CURTP->ev_GetCachedPgid();
  EVP_PatternGroup *pg = UTL_FaultIfNull(Cpgid.GetPatternGroup(), __FILE__, __LINE__);
  EV_Pgid groupPins = pg->GetGroupPins();
  //
  // iterate over the pin mode pins and add in only pins which are also in the pattern group pins.
  // we do this to preserve the ordering of the pin mode panel because this ordering will impact the
  // order of the display columns in pattern debug tool.
  int numPinModePins = 0;
  const int *pinModePins = PatSetupPgid.GetPinList(numPinModePins);
  for (int pinIdx = 0; pinIdx < numPinModePins; pinIdx++)
  {
      if (groupPins.ElementOf(pinModePins[pinIdx]))
          rval += pinModePins[pinIdx];
  }
  return rval;
}

//-------------------------------------------------------------------------------------------------------------------
// Returns the WFTid for the specified WFTNameID. Note for MSDI pattern there
// can only be one wftid per wftnameid.
//-------------------------------------------------------------------------------------------------------------------
EV_WFTid EVO_PatSetup::
GetWFTid(EV_WFTNameId target_nameid, int domain_id, int data_ratio) const
{
  EV_WFTid returnid;

  int slice_index = GetSliceIndex(domain_id, data_ratio);
  if ((slice_index >= 0) && (slice_index < SliceWftids.GetSize())) {
      EV_WFTid* wftids = SliceWftids[slice_index].GetArray();
      int num_wftids = SliceWftids[slice_index].LargestDefined() +1;
      for (int wftid_index = 0; wftid_index < num_wftids; wftid_index++) {
      EV_WFTid testid = wftids[wftid_index];
      EV_WFTNameId nameid = testid.GetWFTNameId();
          if (target_nameid == nameid) {
	returnid = testid;
              break;
          }
       }
    }
  return returnid;
}

vector<EV_WFTid> EVO_PatSetup::
GetWFTIds(int domain_id, int data_ratio) const // get the full list of wftids from the patsetup object
{
    int slice_index = GetSliceIndex(domain_id, data_ratio);
    if ((slice_index >= 0) && (slice_index < SliceWftids.GetSize())) {
        EV_WFTid* wftids = SliceWftids[slice_index].GetArray();
        int num_wftids = SliceWftids[slice_index].LargestDefined() +1;
        return (vector<EV_WFTid>(wftids, wftids + num_wftids));
    }
    return vector<EV_WFTid>();
}

//-------------------------------------------------------------------------------------------------------------------
// Update the Wftids data member with the requirements for all the patterns in this
// PatSetup object. Wftids are another incarnation of WFTReq permuted with its exec mode.
// PAR UDIG - this code may need to change because execution modes can be specified per-pin
//-------------------------------------------------------------------------------------------------------------------
void EVO_PatSetup::
UpdateWFTids()
{
    if (m_UpdateWFTIDsTT.IsCurrent() || m_UpdateWFTIDsTT.HasError())
        return;

    TR_DEBUG3 (PAT_SETUP, BIT_4, 0, "%s %s updating %s", GetName(), __PRETTY_FUNCTION__, "m_UpdateWFTIDsTT");
    m_UpdateWFTIDsTT.MakeCurrent();

    // check to see if any of the pattern in the list are shared by more than one PatSetup
    // object.

    int num_valid_pats = 0, pat_row_index = 0;
    int num_pat_rows = GetNumPatternListRows();
    for (pat_row_index = 0; pat_row_index < num_pat_rows; pat_row_index++) {
        EVO_TIPattern *tipat = (EVO_TIPattern *)GetPatternListRowObject(pat_row_index);
        if (tipat != NULL && tipat->GetType() == EV_TI_PATTERN) {
            num_valid_pats++;
        }
    }
    if (num_valid_pats > 0) {                   // Until PatternBind comes along, there are not real Patterns in this object so do nothing
        // create the wftid_arrays from the EV_WFTidReqArray
        int num_clock_slice = Clocking.GetNumSlices();
        if (num_clock_slice < 1) {                    // We can now update this because there is Pattern content in the PatternGroup
            Clocking.ResolvePeriodExprs();
            num_clock_slice = Clocking.GetNumSlices();
        }
        else {                                  // Check to see if it changed since last time
            EVP_PatternGroup* pg = Cpgid.GetPatternGroup();
            if (pg != NULL) {
                bool same_slices = true;
                int num_pg_slice = 0;
                int num_pg_domains = pg -> GetNumDomains();
                for (int di = 0; (di < num_pg_domains) && (same_slices == true); ++di) {
                    int di_domain_id = pg -> GetDomainId(di);
                    int num_domain_data_ratios = pg -> GetNumDataRatios(di);
                    num_pg_slice += num_domain_data_ratios;
                    for (int dri = 0; (dri < num_domain_data_ratios) && (same_slices == true); ++dri) {
                        int dri_dataratio = pg -> GetDataRatio(di, dri);
                        int clock_slice_index = Clocking.FindSliceIndex(di_domain_id, dri_dataratio);
                        if (clock_slice_index == -1) {
                            same_slices = false;
                        }
                    }
                }
                if ((same_slices == false) || (num_clock_slice != num_pg_slice)) {
                    Clocking.ResolvePeriodExprs();
                    num_clock_slice = Clocking.GetNumSlices();
                }
            }
        }
        if (num_clock_slice > 0) {
            // REMOVE the old wftids, the rebuild the list
            Wftids.ClearUsage();
            int ii;
            int num_old_slice = SliceWftids.GetSize();
            for (ii = 0; ii < num_old_slice; ii++)
                SliceWftids[ii].ClearUsage();
            SliceWftids.Zap();

            for (pat_row_index = 0; pat_row_index < num_pat_rows; pat_row_index++) {
                EVO_TIPattern *tipat = (EVO_TIPattern *)GetPatternListRowObject(pat_row_index);
                if (tipat != NULL && tipat->GetType() == EV_TI_PATTERN) {
                    EV_WFTidReqArray *wftreq_array = tipat -> GetGenericWFTReqArray();
                    if (wftreq_array != NULL)
                        Wftids.AddArray(*wftreq_array);
                }
            }
            (void)SliceWftids[num_clock_slice - 1];           // This is a resize
            bool have_content = false;
            //int dummy = 0;
            for (ii = 0; ii < num_clock_slice; ii++) {
                /*if (num_clock_slice > 1)
                    dummy = ii;*/
                if (Wftids.GetWFTidArray(SliceWftids[ii], Clocking.GetDomainId(ii), Clocking.GetDataRatio(ii), (EVO_PatSetup *)this) > 0)
                    have_content = true;
            }
            if (have_content) {
                SyncPatSetupTimesets();    // Sync the TimeSets of PatSetup with the wftids.
            }
        }
    }
}


//-------------------------------------------------------------------------------------------------------------------
// Update the Timing panel with the syncref requirements from the patterns
// in this PatSetup object.
//-------------------------------------------------------------------------------------------------------------------
void EVO_PatSetup::
UpdateSyncrefs()
{
    if (m_UpdateSyncrefsTT.IsCurrent())
        return;

    m_UpdateSyncrefsTT.MakeCurrent();
    TR_DEBUG3 (PAT_SETUP, BIT_4, 0, "%s %s updating %s", GetName(), __PRETTY_FUNCTION__, "m_UpdateSyncrefsTT");

  // first create the update the TriggerRefSet based on the contents of the
  // PatternList, then get the syncref names and add them to the clocking panel.
    std::vector<int32_t> syncrefs;
  PatternList.GetTriggerRefSet(syncrefs);

    for(int syncRefId : syncrefs) {
        GlobalTriggerRefId gsyncrefid(syncRefId);
        const char *syncrefname = gsyncrefid.GetTriggerRefName();
      if (syncrefname != NULL)
            Clocking.AddSyncTimeSet(syncrefname);
    }
}

//------------------------------------------------------------------------------------------------------------------
// This method updated the PatSetup Wavform reference with that of WFTids.
// It would add new Waveform reference (if needed), as well as remove the Waveform reference (if not needed any more)
// Note: This method should be called only after Wftids have been updated.
//-------------------------------------------------------------------------------------------------------------------
void EVO_PatSetup::
SyncPatSetupTimesets ()
{
    std::set<std::string> WFTNames;
    int num_slice = SliceWftids.LargestDefined() + 1;
	// Collect the set of WFT names and look for Period Dash
    bool period_dash_used = false;
    for (int si = 0; si < num_slice; si++) {
        int num_wftids = SliceWftids[si].LargestDefined () + 1;
        EV_WFTid *wftids = SliceWftids[si].GetArray ();
        for (int ii = 0; ii < num_wftids; ii++) {
            EV_WFTData *wftdata = wftids[ii].GetData();
            if (wftdata != NULL) {
                const char *wftref = wftdata -> GetName();
                if ((wftref != NULL) && (strlen(wftref) > 0)) {
                    if (strcmp(wftref, EVs_TS_PERIOD_DASH) == 0)
                        period_dash_used = true;
                    else
                        WFTNames.insert(wftref);
                }
            }
        }
    }
    // Process Period Dash flag
    if (period_dash_used)
        SetStatus(EV_PS_PeriodDashUsage);
    else
        ResetStatus(EV_PS_PeriodDashUsage);
        // Sync the clocking panel
    std::set<std::string>::iterator it1;
    bool updates = false;
    for (it1 = WFTNames.begin(); it1 != WFTNames.end(); ++it1) {
        const char *wftref = (*it1).c_str();
        int row = Clocking.GetWaveformRefIndex(wftref);
        if (row < 0) {
            if (Clocking.AddWaveformRef(wftref))
            {
                row = Clocking.GetWaveformRefIndex(wftref);
                if (row >= 0)
                    Clocking.AddDefaultWaveformTable(row);
                updates = true;
            }
        }
    }
    if (updates)
        DoNotify(EVP_PS_Clocking_Added);

    if (WFTNames.size() > 0)
        Clocking.ResolvePeriodExprs();

} // EVO_PatSetup::SyncPatSetupTimesets

// This method surveys the patterns and bursts for HWMS flags and
// caches the result.
void EVO_PatSetup::
SetHWMSFlag ()
{
    if (m_HWMSFlagTT.IsCurrent())
        return;

    m_HWMSFlagTT.MakeCurrent();
    TR_DEBUG3 (PAT_SETUP, BIT_4, 0, "%s %s updating %s", GetName(), __PRETTY_FUNCTION__, "m_HWMSFlagTT");

    // Identify whether setup for HardwareMultisite or not.
    ResetStatus(EV_PS_HardwareMultisite); // by default reset the HWMS flag

    bool lHasHardwareMultisiteUsage = false;

    // Check any pattern row have PerSite flag set
    int num_patlist_rows = PatternList.GetNumRows();
    for (int pat_row_index = 0; ((pat_row_index < num_patlist_rows) && (lHasHardwareMultisiteUsage == false)); ++pat_row_index)
    {
        const EV_PatternListRow *plrPtr = PatternList.GetPatternListRow(pat_row_index);
        if ((plrPtr != NULL) && (plrPtr->GetHardwareMultisiteFlag() == true))
            lHasHardwareMultisiteUsage = true;
    } // for (int pat_row_index = 0; ...)

    // Update the HardwareMultisite (if needed)
    if (lHasHardwareMultisiteUsage == true)
        SetStatus(EV_PS_HardwareMultisite);

    // Evaluate and Cache PerSite flag value for pattern bursts
    int num_bursts_rows = GetNumPatternBursts();
    for (int burst_row_index = 0; burst_row_index < num_bursts_rows; ++burst_row_index)
    {
        EV_PatternBurst *burstPtr = GetPatternBurst(burst_row_index);
        if (burstPtr != NULL)
            burstPtr->EvaluateHardwareMultisiteFlag();
    }
}

//------------------------------------------------------------------------------------------------------------------
// This method syncs the PinModes pin list to that of the Pins the are used in
// the Patterns contained in the PinList of this object.  If pins exist in the
// patterns that are not in the PinMode list, they will be added to the PinModes
// list.
//------------------------------------------------------------------------------------------------------------------
void EVO_PatSetup::
SyncPinModePins()
{
    if (m_SyncPinModePinsTT.MakeCurrent() == false)
        return;

    TR_DEBUG3 (PAT_SETUP, BIT_4, 0, "%s %s updating %s", GetName(), __PRETTY_FUNCTION__, "m_SyncPinModePinsTT");
  EV_Pgid new_pins = EV_CURTP->ev_GetCachedPgid();

    EVP_PatternGroup *pg = Cpgid.GetPatternGroup();
  EV_Pgid group_pins = pg->GetGroupPins();
  new_pins += group_pins;
  new_pins -= PatSetupPgid;

  if (new_pins.Valid())
    {
        int new_pin_index =  PinModes.NumRows();

      int num_new_pins = 0;
        int *new_pinlist = new_pins.GetPinList(num_new_pins);
      for (int pindex = 0; pindex < num_new_pins; pindex++)
	{
	  EV_Pgid pin(new_pinlist[pindex]);
	  if (pin.IsPin())
	    {
                const char *pin_name = pin.GetName();
	      // only enter bonafied pattern objects
                SetPinModesRowCell(new_pin_index, -1, EV_PM_BUSPIN, pin_name);
	      new_pin_index++;
	    }
	}
    }
}


//------------------------------------------------------------------------------------------------------------------
// This method performs various syncs, mostly related to automatically
// filling in pattern setup fields with info from the patterns, pin modes
// etc.
//------------------------------------------------------------------------------------------------------------------
void EVO_PatSetup::
SyncPatSetup ()
{
    Region_Timer rt(__PRETTY_FUNCTION__, __FILE__, __LINE__, 0);
    
    // defer all of this until we have a valid adapterboard
    if (EV_CURTP -> GetAdapterboardValid() == 0) return;

    // The pattern clear phase of PWTResolve translates all of the patterns,
    // which (via SetAncestorChange() invokes this function many more times
    // than is optimal. As a performance improvement, skip executing this function
    // during that phase. I will call this once before the WFCompiler_Stage1 instead.
    if (!m_inPatternClearFlag)
    {
        SetHWMSFlag ();
        SyncPinModePins();
        UpdateWFTids();
        UpdateSyncrefs();
    }
}


// *****************************************************************************
// This method will report an allocated ID representing the UTL_GenBurstExec objects so it can check
// if the shared memory class got deleted out from under it.

bool EVO_PatSetup::
ReportExecID(int &id, const char *name, bool &is_burst)
{
    if ((id >= -1) && (name != NULL) && ((id < 0) || (m_ExecArray[id].dref() == NULL))) {		// -1 means it is called from PHASE_EV_LIB
	std::string Name = name;
	// find the object
	BaseSymbol *symb = TR_FindSymbol(name, EV_TI_PATTERN);	// see if it is a Pattern or Burst
	if (symb != NULL) {					// Pattern, search PatternList
	    int num_rows = PatternList.GetNumRows();
	    for (int ii = 0; ii < num_rows; ii++) {
		EV_PatternListRow *pat_row = PatternList.GetPatternListRow(ii, false);
		if (pat_row != NULL) {
		    EVO_TIPattern *pat = pat_row -> GetTIPat();
		    if ((pat != NULL) && (Name == pat -> GetName())) {
			is_burst = false;
			if (id >= 0) {		// only do this operation when caller is programming us (I.E. not PHASE_EV_LIB)
			    int pos = pat_row -> m_ExecIDs.FindValue(id);
			    if (pos < 0) {
			    	pos = pat_row -> m_ExecIDs.FindEmpty();
			    	pat_row -> m_ExecIDs[pos] = id;
			    	m_ExecArray[id] = *pat_row;
			    }
			}
			else {			// find an ExecId
			    int num = pat_row -> m_ExecIDs.GetSize();
			    for (int zz = 0; zz < num; zz++) {
				int pos_id = pat_row -> m_ExecIDs[zz];
				if ((pos_id >= 0) && (pos_id < m_ExecArray.GetSize()) && (m_ExecArray[pos_id].dref() != NULL)) {
			    	    id = pos_id;
				    break;
				}
			    }
			    if (id < 0)
				return false;		// could not find a valid ID
			}
			return true;
		    }
		}
	    }
	}
	else {							// Burst - search the BurstList
	    int num_bursts = PatternBursts.LargestDefined() + 1;
	    for (int ii = 0; ii < num_bursts; ii++) {
                EV_PatternBurst *burst = PatternBursts[ii].dref();
		if ((burst != NULL) && (Name == burst -> GetName())) {
		    is_burst = true;
		    if (id >= 0) {		// only do this operation when caller is programming us (I.E. not PHASE_EV_LIB)
		    	if (burst -> m_ExecID < 0) {
			    burst -> m_ExecID = id;
			    m_ExecArray[id] = *burst;
			    return true;
		    	}
		    	else if (burst -> m_ExecID == id)
			    return true;
		    }
		    else if ((burst -> m_ExecID >= 0) && (burst -> m_ExecID < m_ExecArray.GetSize()) && (m_ExecArray[burst -> m_ExecID].dref() != NULL)) {
			id = burst -> m_ExecID;
			return true;
		    }
		    break;
		}
	    }
	}
    }
    return false;
}

// This method will clear the back pointer to the specified ExecID which is done by the destructor of
// PatternListRow or PatternBurst.
void EVO_PatSetup::
ClearExecID(int id) const
{
    if ((id >= 0) && (id < m_ExecArray.GetSize()))
	((EVO_PatSetup *)this) -> m_ExecArray.Zap(id);
}

// This method will return false if the entry into m_ExecArray is NULL indicating that the Pattern or PatternBurst
// is no longer valid.
bool EVO_PatSetup::
ExecIDValid(int id) const
{
    if ((this != NULL) && (id >= 0) && (id < m_ExecArray.GetSize()) && (m_ExecArray[id].dref() != NULL))
	return true;
    return false;
}

const BaseSharedObject *EVO_PatSetup::
GetExecObject(int id) const
{
    if ((id >= 0) && (id < m_ExecArray.GetSize()))
	return m_ExecArray[id].dref();
    return NULL;
}

//-------------------------------------------------------------------------------------------------------------------
// Return the MasterCellList (MCL) for the Pattern Setup object
//-------------------------------------------------------------------------------------------------------------------
EV_Mcl &EVO_PatSetup::
GetMcl () const
{
    EVO_PatSetup *non_const_this = (EVO_PatSetup *)this;
    return (non_const_this -> MasterCellList);
}


//-------------------------------------------------------------------------------------------------------------------
// Return the MultiSite MasterCellList (MCL) for the Pattern Setup object
//-------------------------------------------------------------------------------------------------------------------
EV_MultiSSMcl &EVO_PatSetup::
GetSSMcl () const
{
    EVO_PatSetup *non_const_this = (EVO_PatSetup *)this;
    return (non_const_this -> SSMcl);
}

//-------------------------------------------------------------------------------------------------------------------

void EVO_PatSetup::
SetActiveBurstExec (const char *exec_str)
{
    if ((exec_str == NULL) || (strlen(exec_str) < 1))
	ActiveBurstExec.free();
    else
	ActiveBurstExec.strcpy(exec_str, BASE_SHMINFO);
}

// Note: Could return NULL pointer, if ActiveBurstExec is not set.
//       It makes caller only check for pointer, instead of checking both pointer and empty string.
const char *EVO_PatSetup::
GetActiveBurstExec () const
{
     const char *str = ActiveBurstExec.GetString();
     return (str);
}

int EVO_PatSetup::
GetPatSetupId () const
{
    return (GetDigitalId ());
}
int  EVO_PatSetup::
GetActivePatRow ()			// depricate and remove
{
    return -1;
}

void EVO_PatSetup::
SetForcePatternReload (boolean flag)
{
    if (flag == TRUE)
        SetPatternListRowReloadFlag();
    else
        ResetPatternListRowReloadFlag();
}

EVP_OverrideMode EVO_PatSetup::
GetForcePatternReload ()
{
    return GetPatternListRowReloadFlag();
}

evLicenseState EVO_PatSetup::
ValidateLicense__vtl ()
{
    return PatternList.ValidateLicense ();
}

void EVO_PatSetup::
ClearPatterns__vtl ()
{
    SetDigitalContext ();
    m_inPatternClearFlag = true;
    PatternList.ClearPatterns ();
    int numBursts = GetNumPatternBursts ();
    for (int ii = 0; ii < numBursts; ii++)
        GetPatternBurst (ii)->ClearPatterns();
    m_inPatternClearFlag = false;
}

void EVO_PatSetup::
ResyncPatterns ()
{
    PatternList.ResyncPatterns ();
}

void EVO_PatSetup::
EvaluatePatterns__vtl ()
{
    // Save the old ActivePatSetup. Set the current ActivePatSetup to this one
    // and reset it to NULL or old_seq after it.
    EV_DigitalBase *saved_active_digital = EV_CURTP -> GetActiveDigital ();
    EV_CURTP -> SetActiveDigital (this);

    SetDigitalContext ();
    PatternList.EvaluatePatterns ();
    int numBursts = GetNumPatternBursts ();
    for (int ii = 0; ii < numBursts; ii++)
        GetPatternBurst (ii)->EvaluatePatterns();

    EV_CURTP -> SetActiveDigital (saved_active_digital);
}

void EVO_PatSetup::
AllocatePatterns__vtl ()
{
    // Save the old ActivePatSetup. Set the current ActivePatSetup to this one
    // and reset it to NULL or old_seq after it.
    EV_DigitalBase *saved_active_digital = EV_CURTP -> GetActiveDigital ();
    EV_CURTP -> SetActiveDigital (this);

    SetDigitalContext ();
    PatternList.AllocatePatterns ();
    int numBursts = GetNumPatternBursts ();
    for (int ii = 0; ii < numBursts; ii++)
        GetPatternBurst (ii)->AllocatePatterns();

    EV_CURTP -> SetActiveDigital (saved_active_digital);
}



void EVO_PatSetup::
GetMuxPins__vtl(const EV_Pgid& ref_pins, UTL_MuxModeType& mux_mode, EV_Pgid& userFlatPgid)
{
   if (ref_pins.Valid() == false) {
      userFlatPgid = ref_pins;
      return;
   }

   std::set<int> userFlatList;
   int num_pins;
   int *pinlist = ref_pins.GetPinList(num_pins);
   for (int index = 0; index < num_pins; index++) {

      int pgid = pinlist[index];
      userFlatList.insert(pgid);  // set of flattened pgid for setup object.
   }

   // Look for each pin in the patsetup and identify if it is a mux channel or
   // not.  They all better be the same setup!
   // If mux then we need to go get the tester channel for each pin in the
   // set.  If tester channel is even then for Dual it is the parent pin.
   // Add +1 to the tester channel and get the pin name.  Try to add it to the
   // expanded userFlatList.  If it has already been added then we've already checked
   // the mux mode.

   EVM_PinModes *pmPtr = GetPinModesControl();
   int numRows = pmPtr->NumRows();

   UTL_MuxModeType pin_mux_mode = UTL_noMux;
   UTL_MuxModeType save_mux_mode = pin_mux_mode;
   boolean firsttimethru = true;
   map<int,int> mymap;
   map<int,int>::iterator map_it;
   set<int>::iterator it;
   pair<set<int>::iterator,bool> ret;
   for (it=userFlatList.begin(); it != userFlatList.end(); it++) {
      int row_index = 0;
      const EVM_PinModesRow *pmrPtr = pmPtr->FindRow(*it, row_index);
      if (pmrPtr != NULL) {
         pin_mux_mode = (UTL_MuxModeType)pmrPtr->GetMux();

         // Save off a mux mode for each pin
         mymap.insert (make_pair(*it, (int)pin_mux_mode));
         if (firsttimethru) {
            save_mux_mode = pin_mux_mode;
            mux_mode = pin_mux_mode;
            firsttimethru = false;
         }
         else {
            if (save_mux_mode != pin_mux_mode)
               mux_mode = UTL_MuxInvalid;
         }
      }
   }
   // Now see if you have any mux.  If we do then we have to go look at
   // the tester channels in case some of the mux pins were not included.
   if ((mux_mode == (int)UTL_DualMux) || (mux_mode == (int)UTL_QuadMux)) {
      for (map_it=mymap.begin(); map_it != mymap.end(); map_it++) {
         int pin = (*map_it).first;
         EV_Pgid pgid(pin);
         int tester_chan = pgid.GetTCNum();
         int num_channels = 1;
         if (mux_mode == (int)UTL_DualMux)
             num_channels = 2;
         else if (mux_mode == (int)UTL_QuadMux)
             num_channels = 4;
         if ( num_channels > 1) {
            // Find the partner pins
            if ((tester_chan % num_channels) == 0) {  // start with the even channel
               //std::cout << "Parent mux pin name = " << pgid.GetName() << "  Mux channels = " << num_channels << std::endl;
               //std:;cout << "    (int)pin = " << pin << ": tester_channel = " << tester_chan << " mux_mode = " << (int) mux_mode <<  std::endl;
               for (int j = 0; j < num_channels - 1; j++) {
                  // Get the partner pin(s) on the next (num_channels - 1) channels
                  tester_chan += 1;
                  // Now get the EV_Pgid for this partner mux tester channel
                  EV_Pgid lpgid;
                  lpgid.TCToPgid(tester_chan, 1);  // site 1 - is this enough?
                  int pin_Id = lpgid;
                  ret = userFlatList.insert(pin_Id);
                  if (ret.second == TRUE) {
                     // It got added to the list. This means it wasn't fully specified as part of the reference pins
                     // passed in.  So now we have to check it's mux mode also.
                     int row_index = 0;
                     const EVM_PinModesRow *pmrPtr = pmPtr->FindRow(pin_Id, row_index);
                     if (pmrPtr != NULL) {
                        pin_mux_mode = (UTL_MuxModeType)pmrPtr->GetMux();
                        //cout << "    Hidden partner mux pin name  = " << lpgid.GetName() << std::endl;
                        //cout << "        (int)pin = " << pin_Id << ": tester_channel = " << tester_chan << " mux_mode = " << (int) pin_mux_mode <<  std::endl;
                        if (save_mux_mode != pin_mux_mode) {
                            mux_mode = UTL_MuxInvalid;
                        }
                     }
                  }
                  else {
                     //cout << "    Partner mux pin name  = " << lpgid.GetName() << std::endl;
                     //cout << "        (int)pin = " << pin_Id << ": tester_channel = " << tester_chan << " mux_mode = " << (int) pin_mux_mode <<  std::endl;
                  }
               }
            }
         }
      }
   }
   // Just use a temporary pgid for this information.
   EV_Pgid flat_pgid = EV_CURTP -> ev_GetCachedPgid();
   for (set<int>::iterator pinIter=userFlatList.begin(); pinIter != userFlatList.end(); pinIter++) {
      flat_pgid += (*pinIter);
   }
   userFlatPgid = flat_pgid;
}

boolean EVO_PatSetup::
GetSegmentInfo (const UTLDigitalSlice &digSlice, double RefTimeOffset, EV_VSegData &VSegData) const
{
    UTL_BurstManager *bman = UTL_BurstManager::instance();
    if (bman != NULL) {
	UTL_PSBurstManager *bm_setup = bman -> GetActivePatSetup();
	if (bm_setup != NULL) {
	    UTL_PatternBurstExec *burst_exec = bm_setup -> GetActiveExec();
	    if (burst_exec != NULL) {
		int64 refTime = EV_CURTP -> Stage3() -> TimeToTicks(RefTimeOffset);
		return burst_exec -> GetSegmentInfo(digSlice, refTime, VSegData);
	    }
	}
    }
    return FALSE;
}

boolean EVO_PatSetup::
GetSegmentInfo (const UTLDigitalSlice &digSlice, int64 RefTimeOffset, EV_VSegData &VSegData) const
{
    UTL_BurstManager *bman = UTL_BurstManager::instance();
    if (bman != NULL) {
	UTL_PSBurstManager *bm_setup = bman -> GetActivePatSetup();
	if (bm_setup != NULL) {
	    UTL_PatternBurstExec *burst_exec = bm_setup -> GetActiveExec();
	    if (burst_exec != NULL) {
		return burst_exec -> GetSegmentInfo(digSlice, RefTimeOffset, VSegData);
	    }
	}
    }
    return FALSE;
}

boolean EVO_PatSetup::
GetSegmentInfo (const UTLDigitalSlice &digSlice, int CycleOffset, EV_VSegData &VSegData) const
{
    UTL_BurstManager *bman = UTL_BurstManager::instance();
    if (bman != NULL) {
	UTL_PSBurstManager *bm_setup = bman -> GetActivePatSetup();
	if (bm_setup != NULL) {
	    UTL_PatternBurstExec *burst_exec = bm_setup -> GetActiveExec();
	    if (burst_exec != NULL) {
		return burst_exec -> GetSegmentInfo(digSlice, (unsigned int)CycleOffset, VSegData);
	    }
	}
    }
    return FALSE;
}

boolean EVO_PatSetup::
GetSegmentInfo (const UTLDigitalSlice &digSlice, EV_Plid plid, EV_VSegData &VSegData) const
{
    UTL_BurstManager *bman = UTL_BurstManager::instance();
    if (bman != NULL) {
	UTL_PSBurstManager *bm_setup = bman -> GetActivePatSetup();
	if (bm_setup != NULL) {
	    UTL_PatternBurstExec *burst_exec = bm_setup -> GetActiveExec();
	    if (burst_exec != NULL) {
		return burst_exec -> GetSegmentInfo(digSlice, plid, VSegData);
	    }
	}
    }
    return FALSE;
}


boolean EVO_PatSetup::
GetLastCycleInfo (const UTLDigitalSlice &digSlice, EV_VSegData &VSegData) const
{
    boolean stat = FALSE;
    stat = GetSegmentInfo(digSlice, 100.0, VSegData);
    if (VSegData.DataStatus & EVP_BeyondEndOfData && !(VSegData.DataStatus & EVP_SegFatalError)) {
        stat = TRUE;
    }
    return stat;
}


double EVO_PatSetup::
FindStringInField (int domainId, const char* search_string, ev_FindInField field, double RefTimeOffset, int search_forward, int case_sensitive) const
{
    int64 ref_val = EV_CURTP -> Stage3() -> TimeToTicks(RefTimeOffset);
    int64 val = FindStringInField(domainId, search_string, field, ref_val, search_forward, case_sensitive);
    return EV_CURTP -> Stage3() -> TicksToTime(val);
}

int64 EVO_PatSetup::
FindStringInField (int domainId, const char* search_string, ev_FindInField field, int64 RefTimeOffset, int search_forward, int case_sensitive) const
{
    UTL_BurstManager *bman = UTL_BurstManager::instance();
    if (bman != NULL) {
	UTL_PSBurstManager *bm_setup = bman -> GetActivePatSetup();
	if (bm_setup != NULL) {
	    UTL_PatternBurstExec *burst_exec = bm_setup -> GetActiveExec();
	    if (burst_exec != NULL) {
		return burst_exec -> FindStringInField(domainId, search_string, field, RefTimeOffset, search_forward, case_sensitive);
	    }
	}
    }
    return FALSE;
}

boolean EVO_PatSetup::
GetSegmentVectorMap (const UTLDigitalSlice &digSlice, int64 start_tic, int64 end_tic, EV_VSegVectorMap &VectorMap) const
{
    UTL_BurstManager *bman = UTL_BurstManager::instance();
    if (bman != NULL) {
	UTL_PSBurstManager *bm_setup = bman -> GetActivePatSetup();
	if (bm_setup != NULL) {
	    UTL_PatternBurstExec *burst_exec = bm_setup -> GetActiveExec();
	    if (burst_exec != NULL) {
		return burst_exec -> GetSegmentVectorMap(digSlice, start_tic, end_tic, VectorMap);
	    }
	}
    }
    return FALSE;
}

boolean EVO_PatSetup::
GetSegmentErrorData (const UTLDigitalSlice &digSlice, EV_SegErrorData &ErrData) const
{
    UTL_BurstManager *bman = UTL_BurstManager::instance();
    if (bman != NULL) {
	UTL_PSBurstManager *bm_setup = bman -> GetActivePatSetup();
	if (bm_setup != NULL) {
	    UTL_PatternBurstExec *burst_exec = bm_setup -> GetActiveExec();
	    if (burst_exec != NULL) {
		return burst_exec -> GetSegmentErrorData(digSlice, ErrData);
	    }
	}
    }
    return FALSE;
}

//
// Get the min and max period values in terms of pin period (i.e. WFTRef period / dataRatio)
int EVO_PatSetup::
GetSegmentPeriodInfo (const UTLDigitalSlice &digSlice, int64 &MinPer, int64 &MaxPer) const
{
    UTL_BurstManager *bman = UTL_BurstManager::instance();
    if (bman != NULL) {
	UTL_PSBurstManager *bm_setup = bman -> GetActivePatSetup();
	if (bm_setup != NULL) {
	    UTL_PatternBurstExec *burst_exec = bm_setup -> GetActiveExec();
	    if (burst_exec != NULL) {
                return burst_exec -> GetSegmentPeriodInfo(digSlice, MinPer, MaxPer);
	    }
	}
    }
    return FALSE;
}

// ---------------------------------------------------------------------------
//
// API for Multi-Time Domain
int EVO_PatSetup::
GetNumDigitalSlices() const
{
    EVP_PatternGroup* pg = Cpgid.GetPatternGroup();
    if (pg != NULL)
        return pg -> GetNumDigitalSlices();
    return 0;
}

int EVO_PatSetup::
GetNumDomains() const
{
    EVP_PatternGroup* pg = Cpgid.GetPatternGroup();
    if (pg != NULL)
        return pg -> GetNumDomains();
    return 0;
}

int EVO_PatSetup::
GetDomainId(int domain_index) const
{
    EVP_PatternGroup* pg = Cpgid.GetPatternGroup();
    if (pg != NULL)
        return pg -> GetDomainId(domain_index);
    return (domain_index > 0) ? -1 : 0;
}

const char* EVO_PatSetup::
GetDomainName(int domain_index) const
{
    EVP_PatternGroup* pg = Cpgid.GetPatternGroup();
    if (pg != NULL)
	return pg -> GetDomainName(domain_index);
    return "";
}

const char* EVO_PatSetup::
GetDomainGroupName(int domain_index) const
{
    EVP_PatternGroup* pg = Cpgid.GetPatternGroup();
    if (pg != NULL)
	return pg -> GetDomainGroupName(domain_index);
    return "";
}

int EVO_PatSetup::
GetPeriodRatio(int domain_index) const
{
    EVP_PatternGroup* pg = Cpgid.GetPatternGroup();
    if (pg != NULL)
        return pg -> GetPeriodRatio(domain_index);
    return 0;
}

int EVO_PatSetup::
GetDomainRatio(int domain_index) const
{
    EVP_PatternGroup* pg = Cpgid.GetPatternGroup();
    if (pg != NULL)
        return pg -> GetDomainRatio(domain_index);
    return 0;
}

int EVO_PatSetup::
GetNumDataRatio(int domain_index) const
{
    EVP_PatternGroup* pg = Cpgid.GetPatternGroup();
    if (pg != NULL)
        return pg -> GetNumDataRatios(domain_index);
    return 0;
}

int EVO_PatSetup::
GetDataRatio(int domain_index, int domain_data_ratio_index) const
{
    EVP_PatternGroup* pg = Cpgid.GetPatternGroup();
    if (pg != NULL)
        return pg -> GetDataRatio(domain_index, domain_data_ratio_index);
    return 0;
}

int EVO_PatSetup::
GetPinDataRatio (int pgid)
{
    int sliceIndex = Clocking.GetSliceIndexForPin (pgid);
    return (sliceIndex == -1) ? 1 : Clocking.GetDataRatio(sliceIndex);
}

int EVO_PatSetup::
GetSliceIndex(int domain_id, int data_ratio) const
{
    int rval = 0;		// default
    if (Clocking.GetNumSlices() > 0)
        rval = Clocking.FindSliceIndex(domain_id, data_ratio);
    return rval;
}

//
// Get the array of digital slices
const vector<UTLDigitalSlice>& EVO_PatSetup::
GetDigitalSliceArray() const
{
    static vector<UTLDigitalSlice> default_rval;
    EVP_PatternGroup* pg = Cpgid.GetPatternGroup();
    if (pg != NULL)
        return pg -> GetDigitalSliceArray();
    return default_rval;
}

//
// Filter the input Pgid by pins that are actually within the given digital slice.
// if the input pin list is null, return all the pins within the digital slice
EV_Pgid EVO_PatSetup::
GetPinsForSlice (const UTLDigitalSlice &slice, EV_Pgid pgid) const
{
    EVP_PatternGroup* pg = Cpgid.GetPatternGroup();
    vector<int> slicePins;
    if (pg != NULL)
        slicePins = pg -> GetDigitalSlicePins(slice);
    EV_Pgid outputPgid = EV_CURTP->ev_GetCachedPgid(); // get temporary pgid

    if (pgid.Valid())
    {
        // build a set from the digital slice pins for quick lookup
        set<int> slicePinSet(slicePins.begin(), slicePins.end());
        vector<int> filteredPins;                                   // the pin list we are building
        int numPins = pgid.NumPins();
        for (int pin_idx = 0; pin_idx < numPins; pin_idx++)
        {
            int pin = pgid.GetPin(pin_idx);
            if (slicePinSet.count(pin) > 0)
                filteredPins.push_back(pin);
        }
        for(int pinPgid : filteredPins)
            outputPgid += pinPgid;
    }
    else
    {
        for(int pinPgid : slicePins)
            outputPgid += pinPgid;
    }

    return outputPgid;
}

/* *************************************************************************************************************** */

// Helper function to notify registered tools that something
// has changed.
void EVO_PatSetup::
DoNotify (EVP_PatSetupEvent field, EVP_PatSetupEvent subfield)
{
    TR_DEBUG2( PAT_SETUP, BIT_9, 0,
              "PatSetup DoNotify, field is 0x%x, subfield is 0x%x",
              field, subfield);
    Notify(EV_INTERTOOL, (int16) field, (int16) ((subfield != EVP_PSSynced) ? true : false));

    return;
}

void EVO_PatSetup::NotifyTestOfChange(PSetupWhatChanged change, int row, int type) const
{
    for (BSO_AncestorIterator iter(this, EV_UTEST); !iter.Done(); ++iter) {
	EVO_Test *test = (EVO_Test *)(iter.CurrentAncestor());
	if (test)
	    test->PSetupChanged(change, this, row, type);
    }
}

//-------------------------------------------------------------------------------------------------------------------
// Returns true, if any of the specified bits is set in the ObjStatus flags
//-------------------------------------------------------------------------------------------------------------------
bool EVO_PatSetup::
HasStatus (EV_PatSetupFlags bits) const
{
    bool return_value = ((ObjStatus & bits) == EV_PS_Virgin) ? false : true;
    return (return_value);
} // EVO_PatSetup::HasStatus ()



//-------------------------------------------------------------------------------------------------------------------
// Get the namespace to which this EVO_PatSetup belongs, if the namespace is
// not explicitly set, it will be the name of the EVO_PatSetup object.
//-------------------------------------------------------------------------------------------------------------------
const char *EVO_PatSetup::
GetNamespace() const
{
    const char *rval = m_namespace.GetStringSafe();
    if (!rval || strlen(rval) == 0)
        rval = EV_CURTP->GetProgName(); // testprog name is the default namespace name
    if (!rval || strlen(rval) == 0)
        rval = "GlobalNamespace"; // fallback name if there is no testprog name (happens in unit tests)
    return rval;
}

//-------------------------------------------------------------------------------------------------------------------
// Change the namespace to which this EVO_PatSetup belongs. By default this will
// be the namespace with the same name as the PatSetup object itself, but it can
// be changed to allow sharing of patterns across PatSetup objects
//-------------------------------------------------------------------------------------------------------------------
void EVO_PatSetup::
SetNamespace(const char *namespace_arg)
{
    if (namespace_arg == NULL || strcmp (namespace_arg, GetNamespace()) == 0)
        return;

    if (IsNamespaceEditable() == false)
    {
        UTL_ReportError (UTL_ERR_GENERIC_WARNING, "EVO_PatSetup::SetNamespace error: Namespace cannot be changed after the PatSetup object contains patterns", NULL, __FILE__, __LINE__);
        return;
    }

    if (!PatternMap.IsNull())
        GetPatternMap()->DelAncestor(this);

    // Remove the old namespace if it is now empty
    EVP_PatternGroup* pg = Cpgid.GetPatternGroup();
    if (pg != NULL)
    {
        pg->UnregisterPatSetup(this);
        if (pg->GetNumPatSetups() == 0)
        {
            pg->Destruct();
            Cpgid.Deallocate();
            if (!PatternMap.IsNull())
                PatternMap->Destruct();
        }
    }
    m_namespace.strcpy (namespace_arg, BASE_SHARED_SHMINFO);

    // Change the cpgid of the patsetup object to the cpgid of the namespace
    string namespace_name = string(GetNamespace());
    string pg_name = namespace_name + "__pg";
    Cpgid.Allocate(pg_name.c_str(), BASE_SYMBOL_SHMINFO, TRUE);
    string pm_name = namespace_name + "__pm";
    PatternMap = (EVO_PatternMap *)TR_FindSymbol (pm_name.c_str(), EV_PATTERN_MAP);
    if (PatternMap.IsNull())
        PatternMap = new (BASE_SHMINFO)EVO_PatternMap (pm_name.c_str());
	GetPatternMap()->AddAncestor(this);

    pg = Cpgid.GetPatternGroup();
    if (pg != NULL)
        pg -> RegisterPatSetup(this);

   EV_CURTP->UpdateDerivedPrivacy();
}

bool EVO_PatSetup::
IsNamespaceEditable() const
{
    return (GetNumPatternListRows() == 0 && GetNumPatternBursts () == 0);
}

EVO_PatternMap *EVO_PatSetup::
GetPatternMap()
{
    return UTL_FaultIfNull(PatternMap.dref(), __FILE__, __LINE__);
}

const EVO_PatternMap *EVO_PatSetup::
GetPatternMap() const
{
    return UTL_FaultIfNull(PatternMap.dref(), __FILE__, __LINE__);
}

const char *EVO_PatSetup::
GetDefaultSourcePath() const
{
    return PatternList.GetDefaultSourcePath();
}

void EVO_PatSetup::
SetDefaultSourcePath(const char *defaultSourcePath)
{
    if (defaultSourcePath)
        PatternList.SetDefaultSourcePath (ConvertAbsolutePathToRelativePath(defaultSourcePath).c_str());
}

const char *EVO_PatSetup::
GetDefaultBinaryPath() const
{
    return PatternList.GetDefaultBinaryPath();
}

void EVO_PatSetup::
SetDefaultBinaryPath(const char *defaultBinaryPath)
{
    if (defaultBinaryPath)
        PatternList.SetDefaultBinaryPath (ConvertAbsolutePathToRelativePath(defaultBinaryPath).c_str());
}

//-------------------------------------------------------------------------------------------------------------------
// Iterate over Pattern Setup objects and configure the inherited pattern links between them. This has to happen
// before CheckAndBindPatterns so that when the patterns are bound, the object dependencies are already in place
// and the inherited pattern objects are properly updated.
//-------------------------------------------------------------------------------------------------------------------
void EVO_PatSetup::
PatSetupPostLoadConfigureInherited()
{
    // iterate over all pattern setup objects and call CheckAndBindPatterns on the
    // pattern map of each
    int num_of_pat_setups = TR_GetNumOfNames( EV_PAT_SETUP );
    if( num_of_pat_setups <= 0 ) return;
    BaseSymbol** my_pat_setups = new BaseSymbol*[ num_of_pat_setups ];
    memset( my_pat_setups, 0, sizeof( BaseSymbol* ) * num_of_pat_setups );
    int my_total = EV_GetObjectPtrList( my_pat_setups, num_of_pat_setups, EV_PAT_SETUP );
    //
    // First setup the ancestor list for inherited patterns so that check and bind patterns
    // will properly update the forward refs in inherited patterns/bursts
    for (int pat_setup_idx = 0; pat_setup_idx < my_total; pat_setup_idx++)
    {
        EVO_PatSetup* pat_setup = static_cast<EVO_PatSetup*>(my_pat_setups[pat_setup_idx]);
        pat_setup->PostLoadConfigureInherited();
    }
    delete [] my_pat_setups;
}

int EVO_PatSetup::
CheckAndBindPatterns(int final_bind)
{
    if (EV_CURTP->GetLoadWithNoBinaries()) // skip loading
        return 0;

    // iterate over all pattern setup objects and call CheckAndBindPatterns on the
    // pattern map of each
    int num_of_pat_setups = TR_GetNumOfNames( EV_PAT_SETUP );
    if( num_of_pat_setups <= 0 ) return 0;
    BaseSymbol** my_pat_setups = new BaseSymbol*[ num_of_pat_setups ];
    memset( my_pat_setups, 0, sizeof( BaseSymbol* ) * num_of_pat_setups );
    int my_total = EV_GetObjectPtrList( my_pat_setups, num_of_pat_setups, EV_PAT_SETUP );
    //
    // build set of unique pattern maps, so we only do each namespace once
    vector<const EVO_PatternMap *> patternMaps; // set of unique pattern maps
    for (int pat_setup_idx = 0; pat_setup_idx < my_total; pat_setup_idx++)
    {
        EVO_PatSetup* pat_setup = static_cast<EVO_PatSetup*>(my_pat_setups[pat_setup_idx]);
        if (pat_setup)
            patternMaps.push_back(pat_setup->GetPatternMap());
    }
    //
    // CheckAndBindPatterns on each namespace
    int num_errs = 0;
    for(const EVO_PatternMap *patternMap : patternMaps)
        num_errs += const_cast<EVO_PatternMap *>(patternMap)->CheckAndBindPatterns(final_bind);

    //
    // Since SyncPatSetup has been bailing waiting for a valid adapterboard, there is a chance that it
    // needs to be called now.
    for (int pat_setup_idx = 0; pat_setup_idx < my_total; pat_setup_idx++)
    {
        EVO_PatSetup* pat_setup = static_cast<EVO_PatSetup*>(my_pat_setups[pat_setup_idx]);
        if (pat_setup)
            pat_setup->SyncPatSetup();
    }
    delete [] my_pat_setups;
    return num_errs;
}

//
// setup the ancestor list for inherited patterns
void EVO_PatSetup::
PostLoadConfigureInherited()
{
    try
    {
        //
        // PatternList Post Load Config
        PatternList.ConfigureInheritedPatterns();
        //
        // Pattern Burst Post Load Config
        int numBursts = GetNumPatternBursts ();
        for (int ii = 0; ii < numBursts; ii++)
        {
            EV_PatternBurst *burst = GetPatternBurst(ii);
            burst->ConfigureInherited();
            burst->UpdateNumberOfRows();
        }
        m_PatternListTC++; // pattern list may have been changed by ConfigureInheritedPatterns
        SyncPatSetup();
    }
    catch ( const runtime_error &e ) {
        ostringstream errMsg;
        errMsg << __PRETTY_FUNCTION__ << " " << e.what();
        UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), 0, __FILE__, __LINE__);
    }
}

//
// Setup the stuff we were unable to do during object load because inherited patterns and
// bursts may not yet have been loaded.
int EVO_PatSetup::
PostLoadConfiguration()
{
    // iterate over all pattern setup objects and call CheckAndBindPatterns on the
    // pattern map of each
    int num_of_pat_setups = TR_GetNumOfNames( EV_PAT_SETUP );
    if( num_of_pat_setups <= 0 ) return 0;
    BaseSymbol** my_pat_setups = new BaseSymbol*[ num_of_pat_setups ];
    memset( my_pat_setups, 0, sizeof( BaseSymbol* ) * num_of_pat_setups );
    int my_total = EV_GetObjectPtrList( my_pat_setups, num_of_pat_setups, EV_PAT_SETUP );
    int num_errors = 0;
    for (int pat_setup_idx = 0; pat_setup_idx < my_total; pat_setup_idx++)
    {
        EVO_PatSetup* pat_setup = (EVO_PatSetup*)my_pat_setups[pat_setup_idx];
        if (pat_setup)
            num_errors += pat_setup->PostLoadPatSetupConfig();
    }
    delete [] my_pat_setups;
    return num_errors;
}

//
// Processing that needs to happen after all of the objects in the test program are loaded
int EVO_PatSetup::
PostLoadPatSetupConfig()
{
    int num_errors = 0;
    //
    // Clocking Post Load Config
    Clocking.ResolvePeriodExprs();

    //
    // PinModes validation
    PinModes.ValidatePinModesValues();

    return num_errors;
}

//-------------------------------------------------------------------------------------------------------------------
// Namespace Workspace
std::vector<std::string> EVO_PatSetup::
GetNamespacePatternList(bool exclude_local) const
{
    vector<string> rval;
    const EVO_PatternMap* pm = GetPatternMap();
    int numRows = pm->GetNumRows();
    for (int row_idx = 0; row_idx < numRows; row_idx++)
    {
        const char* patternName = pm->GetPatternName(row_idx);
        if (!patternName || !*patternName)
            continue;

        if (exclude_local == false) {
            BaseSymbol *obj = TR_FindSymbol(patternName);
            if (obj && obj->GetType() == EV_NULL_SYMBOL) // exclude NullSymbol
                continue;

            rval.push_back(patternName);
        }
        else if (GetPatternListRowIndex(patternName) == -1)
            rval.push_back(patternName);
    }
    return rval;
}

std::vector<std::string> EVO_PatSetup::
GetNamespacePatternBursts(bool exclude_local) const
{
    vector<string> rval;
    const EVO_PatternMap* pm = GetPatternMap();
    int numRows = pm->GetNumPatternBursts();
    for (int row_idx = 0; row_idx < numRows; row_idx++)
    {
        const char* burstName = pm->GetPatternBurstName(row_idx);
        const EV_PatternBurst* burst = pm->GetPatternBurst (row_idx);
        if (burst && burst->IsInherited())
            continue;
        if (burstName && (exclude_local == false || GetBurstIdxByName(burstName) == -1))
            rval.push_back(burstName);
    }
    return rval;
}
std::vector<const EVO_PatSetup*> EVO_PatSetup::
GetNamespacePatSetups (bool exclude_local) const
{
    std::vector<const EVO_PatSetup*> rval;
    EVP_PatternGroup* pg = Cpgid.GetPatternGroup();
    if (pg != NULL)
    {
        int num_pat_setups = pg->GetNumPatSetups();
        for (int pat_setup_idx = 0; pat_setup_idx < num_pat_setups; pat_setup_idx++)
        {
            const EVO_PatSetup *ps = pg->GetPatSetup(pat_setup_idx);
            if (exclude_local == false || ps != this)
                if (ps)
                    rval.push_back(ps);
        }
    }
    return rval;
}

std::vector<const EV_PatternBurst*> EVO_PatSetup::
GetNamespacePatternBurstPtrs(bool exclude_local) const
{
    std::vector<const EV_PatternBurst*> rval;
    const EVO_PatternMap* pm = GetPatternMap();
    int numBursts = pm ? pm->GetNumPatternBursts() : 0;
    for (int burst_idx = 0; burst_idx < numBursts; burst_idx++)
    {
        const EV_PatternBurst* burst = pm->GetPatternBurst (burst_idx);
        if (burst && burst->IsInherited())
            continue;
        if (burst && (exclude_local == false || burst->GetParent() != this))
            rval.push_back(burst);
    }
    return rval;
}


std::vector<std::string> EVO_PatSetup::GetNamespaceList()
{
    std::vector<std::string> names;

    // get all namespace names
    BaseSymbol *objects[2048];
    int num = EV_GetObjectPtrList(objects, 2048, EV_PATTERN_MAP);
    for (int idx = 0; idx < num; ++idx) {
        EVO_PatternMap *patmap = static_cast<EVO_PatternMap *>(objects[idx]);
        if (patmap)
            names.push_back(patmap->GetNamespace());
    }

    return names;
}

EVO_PatternMap *EVO_PatSetup::FindPatternMap(const std::string &namespaceName)
{
    // find the PatterMap matching the namespace name
    BaseSymbol *objects[2048];
    int num = EV_GetObjectPtrList(objects, 2048, EV_PATTERN_MAP);
    for (int idx = 0; idx < num; ++idx) {
        EVO_PatternMap *patmap = static_cast<EVO_PatternMap *>(objects[idx]);
        if (patmap && patmap->GetNamespace() == namespaceName) // found
            return patmap;
    }
    return 0;
}

std::vector<std::string> EVO_PatSetup::GetNamespacePatternList(const std::string &namespaceName)
{
    std::vector<std::string> names;

    // get pattern names in the given namespace/patmap
    const EVO_PatternMap *patmap = FindPatternMap(namespaceName);
    if (patmap) {
        int numRows = patmap->GetNumRows();
        for (int idx = 0; idx < numRows; ++idx) {
            const char *name = patmap->GetPatternName(idx);
            if (name && *name)
                names.push_back(name);
        }
    }

    return names;
}

std::vector<std::string> EVO_PatSetup::GetNamespacePatternBursts(const std::string &namespaceName)
{
    std::vector<std::string> names;

    // get pattern burst names in the given namespace/patmap
    const EVO_PatternMap *patmap = FindPatternMap(namespaceName);
    if (patmap) {
        int numBursts = patmap->GetNumPatternBursts();
        for (int idx = 0; idx < numBursts; ++idx) {
            const EV_PatternBurst *burst = patmap->GetPatternBurst(idx);
            if (!burst || burst->IsInherited())
                continue;

            const char *name = burst->GetName();
            if (name && *name)
                names.push_back(name);
        }
    }

    return names;
}

std::string EVO_PatSetup::GetActiveBurstNamespace()
{
    UTL_BurstManager   *bman   = UTL_BurstManager::instance();
    UTL_PSBurstManager *active = (bman ? bman->GetActivePatSetup() : 0);
    const EVO_PatSetup *psetup = (active ? active->GetPatSetup() : 0);
    const char         *name   = (psetup ? psetup->GetNamespace() : 0);
    return (name ? name : "");
}

std::vector<std::string> EVO_PatSetup::GetActiveBurstPatternList()
{
    std::vector<std::string> names;
    UTL_BurstManager   *bman      = UTL_BurstManager::instance();
    UTL_PSBurstManager *active    = (bman ? bman->GetActivePatSetup() : 0);
    const EVO_PatSetup *psetup    = (active ? active->GetPatSetup() : 0);
    const char         *burstName = (psetup ? psetup->GetActiveBurstExec() : 0);
    if (!burstName || !*burstName)
        return names;

    int burstIdx = psetup->GetBurstIdxByName(burstName);
    if (burstIdx < 0)
        return names;

    // get pattern names in the active pattern burst
    const EV_PatternBurst *burst = psetup->GetPatternBurst(burstIdx);
    if (burst) {
        int num = burst->GetNumRows();
        for (int idx = 0; idx < num; ++idx) {
            const char *name = burst->GetRowPatternName(idx);
            if (name && *name)
                names.push_back(name);
        }
    }

    return names;
}

EVO_PatSetup *EVO_PatSetup::ClonePatSetup(const char *name) const
{
    // currently the copy constructor doesn't copy pattern list nor pattern bursts
    EVO_PatSetup *psetup = new(BASE_SHMINFO) EVO_PatSetup(*this);

    // inherit pattern list
    int numPats = GetNumPatternListRows();
    for (int idx = 0; idx < numPats; ++idx) {
        const EV_PatternListRow *row = PatternList.GetPatternListRow(idx);
        if (row) { // make a space and inherit
            psetup->InsertPatternListRow(idx);
            psetup->SetPatternListRow(idx, row->GetObjectName(), false);
        }
    }

    // inherit pattern bursts
    int numBursts = GetNumPatternBursts();
    for (int idx = 0; idx < numBursts; ++idx) {
        const EV_PatternBurst *burst = GetPatternBurst(idx);
        if (burst) { // make a space and inherit
            psetup->InsertPatternBurst(idx);
            psetup->SetPatternBurst(idx, burst->GetName(), false);
        }
    }

    if (name)
        psetup->Rename(name);

    return psetup;
}
