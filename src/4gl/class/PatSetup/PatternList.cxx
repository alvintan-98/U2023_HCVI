/*
  Confidential and Proprietary.  Copyright 2006 by LTX, San Jose, California.
  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States.
  All Rights Reserved.

  LTX reserves all rights, title and interest with respect to copying,
  modification or the distribution of such software programs and associated
  documentation.

  Description:  This file contains the implementation for the PatternList class
  Created:      10/18/06 Henk Zantman
  Header:       /vobs/src/include/PatSetup.hxx

*/

#ifndef PAT_SETUP_HXX
#include <PatSetup.hxx>
#endif
#include <TIPattern.hxx>
#include <stdexcept>
#include <PatternMap.hxx>
#include <UTLErrorHandler.hxx>
#include <sstream>
#undef TC

using namespace std;

extern int ev_i_am_utlrt;
extern int ev_i_am_object_mgr;
extern bool LtxUnitTestProgram;
/* *************************************************************************************************************** */
/* *************************************************************************************************************** */
EV_PatternListRow::
EV_PatternListRow(const EV_PatternList *parent, int row_index) :
   BaseSharedObject(),
   Parent(*parent),
   RowIndex(row_index),
   m_ExecIDs(BASE_SHARED_SHMINFO, -1),
   ObjStatus(EV_PL_Virgin),
   m_ldr(NULL),
   m_loaderDirty(true),
   m_transactionCount(0),
   m_patternsTC(EVG_PWT_CHANGE),
   m_syncRefsTC(EVG_PWT_CHANGE)
{
}


/* *************************************************************************************************************** */
EV_PatternListRow::
EV_PatternListRow(const EV_PatternListRow& other, const EV_PatternList *parent) :
   BaseSharedObject(),
   Parent(*parent),
   RowIndex(other.RowIndex),
   m_ExecIDs(BASE_SHARED_SHMINFO, -1),
   Objects(other.Objects),
   ObjStatus(other.ObjStatus),
   m_ldr(NULL),
   m_loaderDirty(true),
   m_transactionCount(0),
   m_patternsTC(EVG_PWT_CHANGE),
   m_syncRefsTC(EVG_PWT_CHANGE)
{
}

/* *************************************************************************************************************** */
boolean EV_PatternListRow::
Set(const BaseSymbol& object, boolean add_ancestor, const char *filename, const char *srcPath, const char *binaryPath)
{
    boolean ret = FALSE;
    const EVO_PatSetup *patsetup = GetPatSetup();

    if (object.GetType() == EV_NULL_SYMBOL || object.GetType() == EV_TI_PATTERN)
    {
        const char *patternName = object.GetName();
        const char *oldName = (Objects.dref() ? Objects.dref()->GetName() : NULL);
        // We don't want to zap the row as a result of the pattern being bound, so check whether
        // the name has changed.
        bool patternChanged = (patternName && oldName && strcmp(patternName, oldName) != 0);
        if (patternChanged)
            Zap(); // clear previous contents of row, this will also remove the pattern from the pattern map

        Objects = object;
        ResetStatus(EV_PL_Inherited);
        if (object.GetType() == EV_TI_PATTERN) {
	    EVO_TIPattern& tipat = (EVO_TIPattern&)object;
	    tipat.SetPerSiteExecutionFlag(GetHardwareMultisiteFlag ());
            ResetStatus(EV_PL_NeedsPatternBind);
	}
        else
            SetStatus(EV_PL_NeedsPatternBind);

        if (add_ancestor == TRUE)
            ((BaseSymbol&)object).AddAncestor(patsetup);
        ret = TRUE;
        //
        // Add the pattern to the pattern map object
        EVO_PatternMap *patternMap = GetPatternMap(); // this checks for null
        int pmrow = patternMap->FindPattern(patternName);
        //
        // this pattern is not in the pattern map, add it
        if (pmrow == -1)
            pmrow = patternMap->InsertRow(-1, patternName, patsetup);
        else {
            // update the resolved Pattern object
            PatternMapRow* row = patternMap->GetRow(pmrow);
            if (row && object.GetType() == EV_NULL_SYMBOL)
                // only update the PatternMap when switching to NullSymbol (pattern is being deleted)
                // BindPatterns will call SetResolvedPattern to update the PatternMap when the pattern 
                // is intially created.
                row->SetResolvedPattern(((EVO_TIPattern*)&object), false);
        }
        //
        // fileName, sourcePath and binaryPath could be expression strings,
        // ChangeRowEntry knows how to deal with that.
        if (filename)
            patternMap->ChangeRowEntry(pmrow, EVP_PMFileName, filename);
        else if (patternChanged) // if filename was not specified, assume that it is the same as patternName
            patternMap->ChangeRowEntry(pmrow, EVP_PMFileName, patternName);
        if (srcPath)
            patternMap->ChangeRowEntry(pmrow, EVP_PMEvoPath, srcPath);
        if (binaryPath)
            patternMap->ChangeRowEntry(pmrow, EVP_PMEpfPath, binaryPath);

        m_syncRefsTC++; // reevaluate pattern syncRefs
    }
    return (ret);
}

bool EV_PatternListRow::
Set(const char *parent_pattern, bool check_dependency)
{
    bool rval = true;
    const EVO_PatSetup *patsetup = GetPatSetup();

    // Check for name collision in this patSetup

    Zap(); // clear previous contents of row. Also removes existing pattern from the pattern map
    m_parentPattern.strcpy(parent_pattern, BASE_SHARED_SHMINFO);
    SetStatus(EV_PL_Inherited);
    //
    // throw an exception if the dependent pattern is not in the parent_pat_setup or if
    // parent_pat_setup is not in the namespace
    if (check_dependency)
        GetAncestorRow();                       
    //
    // don't worry about forward refs, those will be done up in EV_PatternList::ConfigureInheritedPatterns()
    BaseSymbol *object = TR_FindSymbol(parent_pattern);
    if (object && object->GetType() == EV_TI_PATTERN) 
        const_cast<BaseSymbol*>(object)->AddAncestor(patsetup);

    m_syncRefsTC++; // reevaluate pattern syncRefs
    return (rval);
}

void EV_PatternListRow::ClearRow()
{
    // clear pattern object for this row, this is used during EVO_SymbolTable::Destroy
    // when cleaning up the program currently for unit tests. Need to remove the pattern
    // pointer, the pattern object is destructing.
    Objects.Zap();
    m_parentPattern.Zap();
}


bool EV_PatternListRow::
IsInherited() const
{
    return (GetStatus() & EV_PL_Inherited);
}

const char * EV_PatternListRow::
GetInheritedParent() const
{
    return (GetAncestorRow()->GetPatSetup()->GetName());
}

const EV_PatternListRow* EV_PatternListRow::
GetAncestorRow() const
{
    const EV_PatternListRow *rval = NULL;
    if (IsInherited())
    {
        std::vector<const EVO_PatSetup*> patSetups = GetPatSetup()->GetNamespacePatSetups (true);
        for(const EVO_PatSetup* ps : patSetups)
        {
            int idx = ps->GetPatternListRowIndex(m_parentPattern.GetStringSafe());
            if (idx >= 0 && !ps->PatternListRowIsInherited(idx))
            {
                rval = ps->GetPatternList()->GetPatternListRow(idx);
                break;
            }
        }
        if (rval == NULL)
        {
            ostringstream errMsg;
            errMsg << " Could not find the pattern:" << EV_NS((const char *)m_parentPattern.dref()) << " in the namespace: " << EV_NS(GetPatSetup()->GetNamespace());
            throw runtime_error(errMsg.str());
//            UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), 0, __FILE__, __LINE__);
        }
    }
    return (UTL_FaultIfNull(rval, __FILE__, __LINE__));
}

/* *************************************************************************************************************** */
const BaseSymbol* EV_PatternListRow::
Get() const
{
    if (IsInherited())
        return (GetAncestorRow()->Get());
    else
        return (Objects.dref());
}

bool EV_PatternListRow::
SetSubRow(int sub_row_index, const char *filename, const char *srcPath, const char *binaryPath)
{
    if (IsInherited())
    {
        UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, "EV_PatternListRow::SetSubRow() is illegal for inherited patterns", NULL, __FILE__, __LINE__);
        return (false);
    }
    EVO_PatternMap *patternMap = GetPatternMap(); // this checks for null
    int pmrow = GetPatternMapRow();
    // fileName, sourcePath and binaryPath could be expression strings,
    // ChangeRowEntry knows how to deal with that.
    if (pmrow >= 0)
    {
        if (filename)
            patternMap->ChangeSubRowEntry(pmrow, EVP_PMFileName, filename, sub_row_index);
        if (srcPath)
            patternMap->ChangeSubRowEntry(pmrow, EVP_PMEvoPath, srcPath, sub_row_index);
        if (binaryPath)
            patternMap->ChangeSubRowEntry(pmrow, EVP_PMEpfPath, binaryPath, sub_row_index);
    }
    return (true);
}

bool EV_PatternListRow::
InsertSubRow(int sub_row_index)
{
    if (IsInherited())
    {
        UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, "EV_PatternListRow::InsertSubRow() is illegal for inherited patterns", NULL, __FILE__, __LINE__);
        return (false);
    }
    return (GetPatternMap()->InsertSubRow(GetPatternMapRow(), sub_row_index) != -1);
}

bool EV_PatternListRow::
DeleteSubRow(int sub_row_index)
{
    if (IsInherited())
    {
        UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, "EV_PatternListRow::DeleteSubRow() is illegal for inherited patterns", NULL, __FILE__, __LINE__);
        return (false);
    }
    if (sub_row_index >= 0)
        GetPatternMap()->DeleteSubRow(GetPatternMapRow(), sub_row_index);
    return (TRUE);
}

int EV_PatternListRow::
GetNumSubRows() const
{
    if (IsInherited())
        return (GetAncestorRow()->GetNumSubRows());
    else
        return (GetPatternMap()->GetNumSubRows(GetPatternMapRow()));
}

bool EV_PatternListRow::
HasExpressions() const
{
    if (IsInherited())
        return (GetAncestorRow()->HasExpressions());
    else
        return (GetPatternMap()->RowEntryContainsExpr(GetPatternMapRow()));
}

/* *************************************************************************************************************** */
const char* EV_PatternListRow::
GetObjectName() const
{
    if (IsInherited())
        return (GetAncestorRow()->GetObjectName());
    else
        return  (Objects.dref() ? Objects.dref()->GetName() : NULL);
}
/* *************************************************************************************************************** */
const char* EV_PatternListRow::
GetTag() const
{
    EV_String buff;
    buff.sprintf("%d", RowIndex);
    if (buff.isEmpty())
        return (NULL);
    else
        return (EV_Buffer::Submit(buff.getString()));
}


/* *************************************************************************************************************** */

boolean EV_PatternListRow::
SetReloadFlag()
{
    boolean retStatus = FALSE;
    if (IsInherited())
    {
        retStatus = const_cast<EV_PatternListRow *>(GetAncestorRow())->SetReloadFlag();
    } else
    {
        int pmrow = GetPatternMapRow();
        if (pmrow >= 0)
        {
            GetPatternMap()->RequestRemap(pmrow);
            retStatus = TRUE;
        }
    }
    return (retStatus);
}

/* *************************************************************************************************************** */

boolean EV_PatternListRow::
ResetReloadFlag()
{
    boolean retStatus = FALSE;
    if (IsInherited())
    {
        retStatus = const_cast<EV_PatternListRow *>(GetAncestorRow())->ResetReloadFlag();
    } else
    {
        int pmrow = GetPatternMapRow();
        if (pmrow >= 0)
        {
            GetPatternMap()->ClearRemapFlag(pmrow);
            retStatus = TRUE;
        }
    }
    return (retStatus);
}

/* *************************************************************************************************************** */

boolean EV_PatternListRow::
GetReloadFlag() const
{
    boolean retStatus = FALSE;

    if (IsInherited())
    {
        retStatus = GetAncestorRow()->GetReloadFlag();
    } else
    {
        int pmrow = GetPatternMapRow();
        if (pmrow >= 0)
            retStatus = GetPatternMap()->RemapRequested(pmrow);
    }
    return (retStatus);
}

/* *************************************************************************************************************** */

void EV_PatternListRow::
SetHardwareMultisiteFlag(bool hwms_flag)
{
    if (IsInherited())
    {        
        UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, "EV_PatternListRow::SetHardwareMultisiteFlag () is illegal for inherited patterns", NULL, __FILE__, __LINE__);    
    }
    else
    {
	EVO_TIPattern* tipat = GetTIPat();
	if (tipat)
	    tipat->SetPerSiteExecutionFlag(hwms_flag);
	   
        if (hwms_flag == true)
            SetStatus(EV_PL_HardwareMultisite);
        else
            ResetStatus(EV_PL_HardwareMultisite);
        
        GetPatSetup()->m_HWMSFlagTC++;
        GetPatSetup()->SetStatus(EV_PS_SegmentOutOfDate); // Notify the parent PatSetup for the change in HWMS flag
        GetPatSetup()->DoNotify(EVP_PS_PatL_Changed);

        m_syncRefsTC++; // reevaluate pattern syncRefs
        TR_DEBUG3(PAT_SETUP, BIT_4, 0, "%s %s incrementing %s", GetPatSetup()->GetName(), __PRETTY_FUNCTION__, "m_syncRefsTC");
    }
}

/* *************************************************************************************************************** */

bool EV_PatternListRow::
GetHardwareMultisiteFlag() const
{
    if (IsInherited())
        return GetAncestorRow()->GetHardwareMultisiteFlag();
    else
        return ((GetStatus() & EV_PL_HardwareMultisite) ? true : false);
}

/* *************************************************************************************************************** */
/* *************************************************************************************************************** */

EV_PatternList* EV_PatternListRow::
GetParent()
{
    return (UTL_FaultIfNull((EV_PatternList *)Parent.dref(), __FILE__, __LINE__));
}

const EV_PatternList* EV_PatternListRow::
GetParent() const
{
    return ((UTL_FaultIfNull((const EV_PatternList *)Parent.dref(), __FILE__, __LINE__)));
}

/* *************************************************************************************************************** */

EVO_PatSetup* EV_PatternListRow::
GetPatSetup()
{
    return (GetParent()->GetParent()); // Note: both of these calls check for NULL
}

const EVO_PatSetup* EV_PatternListRow::
GetPatSetup() const
{
    return (GetParent()->GetParent()); // Note: both of these calls check for NULL
}

/* *************************************************************************************************************** */

void EV_PatternListRow::
Zap()
{
    RowIndex = -1;
    //
    if (!IsInherited())
    {
        //
        // remove the corresponding row from the pattern map
        if (!GetPatSetup()->PatternMap.IsNull())
        {
            EVO_PatternMap *patternMap = GetPatternMap();
            int pmrow = patternMap->FindPattern(GetObjectName());
            if (pmrow != -1)
            patternMap->DeleteRow(pmrow);
        }
        //
        // now destruct the pattern object
        const BaseSymbol* pattern = Get();
        //
        // for bound patterns
        if (pattern)
        {
            ev_type type = pattern->GetType();
            if (type == EV_TI_PATTERN)
        {
            Remove(FALSE); // remove pattern setup from ancestor list first, this prevents the SetAncChange from going off
                           // when we destruct the object
                const_cast<BaseSymbol*>(pattern)->Destruct(); // delete the object
            }
            else if (type == EV_NULL_SYMBOL)// for unbound patterns
        {
            Remove(FALSE); // just remove this pattern from the ancestor list. For unbound patterns this will
                           // also destruct the object
        }
    }
    }
    else // for inherited patterns
        Remove(FALSE);

    Objects.Zap();
    m_parentPattern.Zap();
    ObjStatus = EV_PL_Virgin;
}

/* *************************************************************************************************************** */
//
// remove pattern setup from ancestor list of the pattern object
void EV_PatternListRow::
Remove(boolean doSqueeze)
{
    try
    {
        BaseSymbol *patternObj = const_cast<BaseSymbol *>(Get());
        if (patternObj && patternObj->GetType() == EV_TI_PATTERN)
            patternObj->DelAncestor(GetPatSetup());
        else if (patternObj && patternObj->GetType() == EV_NULL_SYMBOL)
            patternObj->DelAncestor(GetPatSetup());
    }
    catch (std::exception &e)
    {
        // ignore exceptions caused by incorrectly defined inherited rows
    }
}

std::string EV_PatternListRow::
GetStatusMessage() const
{
    std::string rval;
    EV_PatListFlags status = GetStatus();
    if (status & EV_PL_ForceReload)
        rval += string(rval.empty() ? "" : ", ") + "reload requested";
    if (status & EV_PL_HardwareMultisite)
        rval += string(rval.empty() ? "" : ", ") + "hardware multisite";
    if (status & EV_PL_NeedsPatternBind)
        rval += string(rval.empty() ? "" : ", ") + "The pattern needs to be recompiled.";
    if (status & EV_PL_Inherited)
        rval += string(rval.empty() ? "" : ", ") + "pattern inherited";
    return rval;
}

//
// PAR UDIG TBD - This is terribly inefficient, but will do until the design is more hashed out
int EV_PatternListRow::
GetPatternMapRow() const
{
    const EVO_PatternMap *patternMap = GetPatternMap(); // this API checks for NULL
    const BaseSymbol *patternObj = Get();
    const char *patternName = patternObj ? patternObj->GetName() : "";
    int rval = patternMap->FindPattern(patternName);
//    if (rval == -1)
//        UTL_ReportError(UTL_ERR_INTERNAL, "EV_PatternListRow::GetPatternMapRow() error: Pattern not found in PatternMap", NULL, __FILE__, __LINE__);
    return (rval);
}

const char* EV_PatternListRow::
GetPatternFileName(int sub_row_index, ev_ExprDisplayMode mode) const
{
    const char *rval = NULL;
    int pmrow = GetPatternMapRow();
    Expr *expr = (pmrow >= 0) ? GetPatternMap()->GetRowEntry(pmrow, EVP_PMFileName, rval, sub_row_index) : NULL;
    if (expr != NULL)
        rval = expr->DisplayCell(mode);
    else if (mode == ev_ShowExprName) // if the expr is NULL and we ask for the expression name, return NULL
        rval = NULL;
    return (rval);
}

const Expr* EV_PatternListRow::
GetPatternFileNameExpr(const char*& stringValue) const
{
    return (GetPatternMap()->GetRowEntry(GetPatternMapRow(), EVP_PMFileName, stringValue));
}

void EV_PatternListRow::SetPatternFileName(int sub_row_index, const char *fileName)
{
    if (IsInherited())
    {
        UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, "EV_PatternListRow::SetPatternFileName() is illegal for inherited patterns", NULL, __FILE__, __LINE__);
        return;
    }
    GetPatternMap()->ChangeSubRowEntry(GetPatternMapRow(), EVP_PMFileName, fileName, sub_row_index);
}

void EV_PatternListRow::SetPatternSourcePath(int sub_row_index, const char *sourcePath)
{
    if (IsInherited())
    {
        UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, "EV_PatternListRow::SetPatternSourcePath() is illegal for inherited patterns", NULL, __FILE__, __LINE__);
        return;
    }
    GetPatternMap()->ChangeSubRowEntry(GetPatternMapRow(), EVP_PMEvoPath, sourcePath, sub_row_index);
}

void EV_PatternListRow::SetPatternBinaryPath(int sub_row_index, const char *binaryPath)
{
    if (IsInherited())
    {
        UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, "EV_PatternListRow::SetPatternBinaryPath() is illegal for inherited patterns", NULL, __FILE__, __LINE__);
        return;
    }
    GetPatternMap()->ChangeSubRowEntry(GetPatternMapRow(), EVP_PMEpfPath, binaryPath, sub_row_index);
}

void EV_PatternListRow::IncrementTransactionCount()
{
    m_transactionCount++;
}

const char* EV_PatternListRow::
GetPatternSourcePath(int sub_row_index, bool substituteDefault, ev_ExprDisplayMode mode) const
{
    const char *rval = NULL;
    if (IsInherited())
    {
        rval = GetAncestorRow()->GetPatternSourcePath(sub_row_index, substituteDefault, mode);
    }
    else
    {
        Expr *expr = GetPatternMap()->GetRowEntry(GetPatternMapRow(), EVP_PMEvoPath, rval, sub_row_index);
        if (expr)
            rval = expr->DisplayCell(mode);
        else if (mode == ev_ShowExprName) // if the expr is NULL and we ask for the expression name, return NULL
            rval = NULL;
        else if ((rval == NULL || !strlen(rval)) && substituteDefault)
            rval = GetParent()->GetDefaultSourcePath();
    }
    return (rval);
}


const Expr* EV_PatternListRow::
GetPatternSourcePathExpr(const char*& stringValue) const
{
    return (GetPatternMap()->GetRowEntry(GetPatternMapRow(), EVP_PMEvoPath, stringValue));
}

const char* EV_PatternListRow::
GetPatternBinaryPath(int sub_row_index, bool substituteDefault, ev_ExprDisplayMode mode) const
{
    const char *rval = NULL;
    if (IsInherited())
    {
        rval = GetAncestorRow()->GetPatternBinaryPath(sub_row_index, substituteDefault, mode);
    }
    else
    {
        Expr *expr = GetPatternMap()->GetRowEntry(GetPatternMapRow(), EVP_PMEpfPath, rval, sub_row_index);
        if (expr)
            rval = expr->DisplayCell(mode);
        else if (mode == ev_ShowExprName) // if the expr is NULL and we ask for the expression name, return NULL
            rval = NULL;
        else if ((rval == NULL || !strlen(rval)) && substituteDefault)
            rval = GetParent()->GetDefaultBinaryPath();
    }
    return (rval); 
}

const Expr* EV_PatternListRow::
GetPatternBinaryPathExpr(const char*& stringValue) const
{
    return (GetPatternMap()->GetRowEntry(GetPatternMapRow(), EVP_PMEpfPath, stringValue));
}

/* *************************************************************************************************************** */


void EV_PatternListRow::
UpdateRowStatus(EVO_TIPattern *tipat, bool syncRefs)
{
    if (tipat == GetTIPat())
    {
        IncrementTransactionCount();
        m_loaderDirty = true;
        if (syncRefs)
            m_syncRefsTC++;
    }
}

EVO_TIPattern* EV_PatternListRow::
GetTIPat() const
{
    const BaseSymbol *pat;
    pat = Get();
    if (pat && pat->GetType() == EV_TI_PATTERN)
    return ((EVO_TIPattern *)pat);
    return NULL;
}

boolean EV_PatternListRow::
LoadDspReferences()
{
    EVO_PatSetup *pat_setup = UTL_FaultIfNull(GetPatSetup(), __FILE__, __LINE__);
    int namespace_id = pat_setup->GetCpgid();
    EVO_TIPattern* tipat =  GetTIPat();
    if (tipat != NULL) {
	int num_domains = tipat->GetNumDomains();
	for (int domain_index = 0; domain_index < num_domains; domain_index++) {
	    PatternLV* srclv = UTL_FaultIfNull(tipat->GetGenericPatternLVI(domain_index), __FILE__, __LINE__); 
	    srclv->ResolveDspReferences(namespace_id);
	}
    }
    
    return true;
}

EVO_PatternMap* EV_PatternListRow::
GetPatternMap()
{
    return (GetPatSetup()->GetPatternMap()); // Note: both of these calls check for null
}

const EVO_PatternMap* EV_PatternListRow::
GetPatternMap() const
{
    return (GetPatSetup()->GetPatternMap()); // Note: both of these calls check for null
}

/* *************************************************************************************************************** */
/* *************************************************************************************************************** */
EV_PatternListRows::
EV_PatternListRows(const ev_ShmDebugInfo& debugInfo) :
   EV_PatternListRowArray(debugInfo, 16)
{
}


/* *************************************************************************************************************** */
EV_PatternListRows::
~EV_PatternListRows()
{
    Zap();
}


/* *************************************************************************************************************** */
void EV_PatternListRows::
Zap()
{
    int num = LargestDefined() + 1;
    for (int ii = 0; ii < num; ii++)
    {
        EV_PatternListRow *row = (*this)[ii].dref();
        if (row != NULL)
        {
            delete row;
            EV_PatternListRowArray::Zap(ii);
        }
    }
}


/* *************************************************************************************************************** */
EV_PatternList::
EV_PatternList(const EVO_PatSetup *parent) :
   BaseSharedObject(),
   Parent(*parent),
   Rows(BASE_SHARED_SHMINFO),
   RowNames(),
   RowNamesIndex(BASE_SHARED_SHMINFO, -1)
{
}


/* *************************************************************************************************************** */
EV_PatternList::
EV_PatternList(const EV_PatternList& other, const EVO_PatSetup *parent) :
   BaseSharedObject(),
   Parent(*parent),
   Rows(BASE_SHARED_SHMINFO),
   RowNames(),
   RowNamesIndex(BASE_SHARED_SHMINFO, -1)
{
    // deep copy the Rows container
    int size = other.Rows.LargestDefined() + 1;
    for (int ii = 0; ii < size; ii++)
    {
        const EV_PatternListRow *row = other.Rows[ii].dref();
        if (row != NULL)
        {
            Rows[ii] = *new(BASE_SHARED_SHMINFO) EV_PatternListRow(*row, this);
            RowNamesIndex[ii] = other.RowNamesIndex[ii];
        }
    }
}


/* *************************************************************************************************************** */
EV_PatternList::
~EV_PatternList()
{
    RowNames.Zap();
}

//
// Add patsetup to the ancestor list of inherited patterns so this object
// correctly gets change notifications.
void EV_PatternList::ConfigureInheritedPatterns()
{
    EVO_PatSetup *patsetup = (EVO_PatSetup *)GetParent();
    int num_rows = Rows.GetSize();
    for (int ii = 0; ii < num_rows; ii++)
    {
        const EV_PatternListRow* row = GetPatternListRow(ii);
        if (row && row->IsInherited())
        {
            try
            {
                BaseSymbol* obj = const_cast<BaseSymbol*>(row->Get());
                if (obj && (obj->GetType() == EV_TI_PATTERN || obj->GetType() == EV_NULL_SYMBOL))
                    obj->AddAncestor(patsetup);
            }
            catch (runtime_error& e)
            {
                ostringstream err;
                err << e.what();
                UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, err.str().c_str(), 0, __FILE__, __LINE__);
            }
        }
    }
}

//
// true if this patsetup inherits the given row
bool EV_PatternList::
InheritsPattern (const EV_PatternListRow* ancestorRow) const
{
    int num_rows = Rows.GetSize();
    for (int ii = 0; ii < num_rows; ii++)
    {
        const EV_PatternListRow* row = GetPatternListRow(ii);
        if (row && row->IsInherited() && row->GetAncestorRow() == ancestorRow)
            return true;
    }
    return false;
}

// 
// Remove rows which inherit from the given row
void EV_PatternList::
RemoveInheritedPattern (const EV_PatternListRow* ancestorRow)
{
    int num_rows = Rows.GetSize();
    for (int ii = 0; ii < num_rows; ii++)
    {
        const EV_PatternListRow* row = GetPatternListRow(ii);
        if (row && row->IsInherited() && row->GetAncestorRow() == ancestorRow)
            RemoveRow(ii);
    }
}

/* *************************************************************************************************************** */
const EV_PatternListRow* EV_PatternList::
GetPatternListRow(int index) const
{
    int num_rows = Rows.GetSize();
    if ((index >= 0) && (index <= num_rows))
    {
        return ((const EV_PatternListRow *)(Rows[index].dref()));
    }
    return (NULL);
}

const char* EV_PatternList::
GetDefaultSourcePath() const
{
    return m_defaultSourcePath.GetStringSafe();
}

void EV_PatternList::
SetDefaultSourcePath(const char *defaultSourcePath)
{
    if (defaultSourcePath == NULL)
        m_defaultSourcePath.free();
    else
        m_defaultSourcePath.strcpy(defaultSourcePath, BASE_SHMINFO);

    GetParent()->GetPatternMap()->SetFlags(EVP_PMMapDefSrcPathDirty); // Flag rebind as required
}

const char* EV_PatternList::
GetDefaultBinaryPath() const
{
    return m_defaultBinaryPath.GetStringSafe();
}

void EV_PatternList::
SetDefaultBinaryPath(const char *defaultBinaryPath)
{
    if (defaultBinaryPath == NULL)
        m_defaultBinaryPath.free();
    else
        m_defaultBinaryPath.strcpy(defaultBinaryPath, BASE_SHMINFO);

    GetParent()->GetPatternMap()->SetFlags(EVP_PMMapDefBinaryPathDirty); // Flag rebind as required
}

/* *************************************************************************************************************** */
EV_PatternListRow* EV_PatternList::
GetPatternListRow(int index, boolean create)
{
    EV_PatternListRow *row = NULL;
    if (index >= 0)
    {
        if (create == TRUE)
        {
            row = Rows[index].dref();
            if (row == NULL)
            {
                row = new(BASE_SHARED_SHMINFO) EV_PatternListRow(this, index);
                if (row != NULL)
                {
                    EVO_PatSetup *parent = (EVO_PatSetup *)GetParent();
                    if (parent != NULL)
                        parent->DoNotify(EVP_PS_PatL_Row_Added);
                }
                Rows[index] = *row;
            }
        } else
        {
            int num_rows = Rows.GetSize();
            if (index < num_rows)
                row = Rows[index].dref();
        }
    }
    return (row);
}


/* *************************************************************************************************************** */
int EV_PatternList::
GetNumRows() const
{
    return (Rows.LargestDefined() + 1);
}


/* *************************************************************************************************************** */
boolean EV_PatternList::
InsertRow(int row_index)
{
    boolean ret = FALSE;
    if (row_index >= 0)
    {
        // inserting a non-composite row
        Rows.Skootch(row_index);
        RowNamesIndex.Skootch(row_index);
        EV_PatternListRow *row = new(BASE_SHARED_SHMINFO) EV_PatternListRow(this, row_index);
        Rows[row_index] = *row;

        // updating the remaining rows index values
        int num_rows = Rows.LargestDefined() + 1;
        for (int ii = row_index + 1; ii < num_rows; ii++)
        {
            row = Rows[ii].dref();
            if (row != NULL)
                row->SetRowIndex(ii);
        }
        ret = TRUE;
    }
    return (ret);
}


bool EV_PatternList::
GetDependantPatSetups(int row_index, vector<string>& patSetups)
{
    patSetups.clear();
    EV_PatternListRow *row = GetPatternListRow(row_index, FALSE);
    if (!row->IsInherited())
    {
        vector<const EVO_PatSetup *> pat_setups = GetParent()->GetNamespacePatSetups(true);
        for(const EVO_PatSetup* ps : pat_setups)
        {
            if (ps->InheritsPattern(row))
                patSetups.push_back(ps->GetName());
        }
    }
    return (!patSetups.empty());
}

/* *************************************************************************************************************** */
boolean EV_PatternList::
RemoveRow(int row_index)
{
    boolean ret = FALSE;
    int num_rows = Rows.LargestDefined() + 1;
    const EVO_PatSetup* this_pat_setup = GetParent();
    const char *patternName = 0;
    if ((row_index >= 0) && (row_index < num_rows))
    {
        // remove a row from the PatternList
        EV_PatternListRow *row = GetPatternListRow(row_index, FALSE);
        if (!row->IsInherited())
        {
            patternName = GetRowObjectName(row_index);
            if (patternName && strlen(patternName))
            {
                //
                // Check for bursts which use this pattern
                vector<string> dependantBursts;
                std::vector<const EV_PatternBurst*> bursts = this_pat_setup->GetNamespacePatternBurstPtrs();
                for(const EV_PatternBurst* burst : bursts)
                {
                    if (burst->UsesPattern(patternName))
                        dependantBursts.push_back(EV_NS(burst->GetName()));
                }
                if (dependantBursts.size() > 0)
                {
                    ostringstream errMsg;
		    const char* patsetup_name = this_pat_setup->GetName();
                    errMsg << "You are attempting to delete a pattern row in PatternSetup ";
		    errMsg << patsetup_name;
                    errMsg << ", which is used in one or more pattern bursts. Please remove the pattern from the bursts before attempting to delete that pattern. This pattern is used in the following bursts: ";
                    bool first = true;
                    for(string burstName : dependantBursts)
                    {
                        if (!first)
                            errMsg << ", ";
                        else
                            first = false;
                        errMsg << burstName;
                    }
                    UTL_ReportError(UTL_ERR_GENERIC_WARNING, errMsg.str().c_str(), 0, __FILE__, __LINE__);
                    return (FALSE);
                }

                // Check for pat setups which inherit this row
                vector<EVO_PatSetup *> dependentPatSetups; // list of patsetups which inherit this row
                vector<const EVO_PatSetup *> pat_setups = this_pat_setup->GetNamespacePatSetups(true);
                for(const EVO_PatSetup* ps : pat_setups)
                {
                    if (ps->InheritsPattern(row))
                        dependentPatSetups.push_back(const_cast<EVO_PatSetup *>(ps));
                }
                // we have pat setups which inherit this row,
                // check with the user whether to continue with deleting
                if (dependentPatSetups.size() > 0)
                {
                    ostringstream errMsg;
		    const char* patsetup_name = this_pat_setup->GetName();
                    errMsg << "You are attempting to delete a pattern row in PatternSetup ";
		    errMsg << patsetup_name;
		    errMsg << ", which is inherited in other PatternSetup objects. If you continue, the inherited patterns will also be removed. The following PatternSetup objects inherit this row: ";
                    bool first = true;
                    for(EVO_PatSetup * dependentSetup : dependentPatSetups)
                    {
                        if (!first)
                            errMsg << ", ";
                        else
                            first = false;
                        errMsg << dependentSetup->GetName();
                    }
                    errMsg << ". This operation cannot be undone. Do you wish to continue?";
                    if (UTL_ReportError(UTL_ERR_GENERIC_YES_NO_DIALOG, errMsg.str().c_str(), 0, __FILE__, __LINE__) == UTL_ERR_DIALOG_ANSWER_NO)
                        return (false);

                    for(EVO_PatSetup * dependentSetup : dependentPatSetups)
                        dependentSetup->RemoveInheritedPattern(row);
                }
            }
        }
        if (row != NULL)
        {
            delete (row);
            Rows[row_index].SetNull();
        }
        Rows.Squeeze(row_index);
        RowNamesIndex.Squeeze(row_index);

        // updating the remaining rows index values
        num_rows = Rows.LargestDefined() + 1;
        for (int ii = row_index; ii < num_rows; ii++)
        {
            row = Rows[ii].dref();
            if (row != NULL)
                row->SetRowIndex(ii);
        }
        const_cast<EVO_PatSetup*>(this_pat_setup)->DoNotify(EVP_PS_PatL_Row_Deleted);
        ret = TRUE;
    }
    return (ret);
}


/* *************************************************************************************************************** */
boolean EV_PatternList::
SetRow(const BaseSymbol& object, int row_index, boolean add_ancestor, const char *filename, const char *srcPath, const char *binaryPath)
{
    boolean ret = FALSE;
    boolean isValid = ValidateObject(&object,  row_index);
    if (isValid)
    {
        EV_PatternListRow *row = GetPatternListRow(row_index, TRUE);
        if (row != NULL)
        {
            ret = row->Set(object, add_ancestor, filename, srcPath, binaryPath);
            if (ret)
            {
                row->SetRowIndex(row_index);
                const char *row_name = object.GetName();
                int pool_index = RowNames.FindName(row_name);
                if (pool_index < 0)
                    pool_index = RowNames.AddName(row_name, BASE_SHMINFO);
                RowNamesIndex[row_index] = pool_index;
            }
        }
    }
    return (ret);
}



void EV_PatternList::
ClearRow(int row_index)
{
    // clear pattern object for this row, this is used during EVO_SymbolTable::Destroy
    // when cleaning up the program currently for unit tests. Need to remove the pattern
    // pointer, the pattern object is destructing.

    boolean ret = FALSE;
    EV_PatternListRow *row = GetPatternListRow(row_index, TRUE);
    if (row != NULL)
	row->ClearRow();
}

//
// Setup row as inherited from another pattern setup
bool EV_PatternList::
SetRow(int row_index, const char *parent_pattern, bool check_dependency)
{
    boolean ret = false;

    boolean isDuplicated = CheckObjectDuplication(parent_pattern, row_index);
    if (isDuplicated != TRUE)
    {
        EV_PatternListRow *row = GetPatternListRow(row_index, TRUE);
        if (row != NULL)
        {
            ret = row->Set(parent_pattern, check_dependency);
            if (ret)
            {
                row->SetRowIndex(row_index);
                int pool_index = RowNames.FindName(parent_pattern);
                if (pool_index < 0)
                    pool_index = RowNames.AddName(parent_pattern, BASE_SHMINFO);
                RowNamesIndex[row_index] = pool_index;
            }
        }
    }
    return (ret);
}

/* *************************************************************************************************************** */
const BaseSymbol* EV_PatternList::
GetRowObject(int row_index) const
{
    const BaseSymbol *object = NULL;
    const EV_PatternListRow *row = GetPatternListRow(row_index);
    if (row != NULL)
        object = row->Get();
    return (object);
}


/* *************************************************************************************************************** */

const char* EV_PatternList::
GetRowObjectName(int row_index) const
{
    const char *name = NULL;
    const EV_PatternListRow *row = GetPatternListRow(row_index);
    if (row != NULL)
        name = row->GetObjectName();
    return (name);
}

/* *************************************************************************************************************** */
int EV_PatternList::FindRowObject(const BaseSymbol *obj) const
{
    // find row index for pool index
    int row_index;
    int num_rows = GetNumRows();
    for (row_index = 0; row_index < num_rows; row_index++)
    {
        EV_PatternListRow *row = Rows[row_index].dref();
        if (row && (row->Get() == obj))
            return (row_index);
    }
    return (-1);
}

/* *************************************************************************************************************** */

int EV_PatternList::
GetRowIndex(const char *pattern_row_name) const
{
    int ret_index = -1;
    if ((pattern_row_name != NULL) && (pattern_row_name[0] != '\0'))
    {
        // find pool index of name in namepool
        int pool_index = RowNames.FindName(pattern_row_name);
        if (pool_index < 0)
            return ret_index;

        // find row index for pool index
        int row_index;
        int num_rows = GetNumRows();
        int *row_names_index = RowNamesIndex.GetArray();
        for (row_index = 0; row_index < num_rows; row_index++)
        {
            if (row_names_index[row_index] == pool_index)
            {
                ret_index = row_index;
                break;
            }
        }
    }
    return (ret_index);
}

/* *************************************************************************************************************** */
const char* EV_PatternList::
GetRowTag(int main_row, int sub_row) const
{
    const EV_PatternListRow *row = GetPatternListRow(main_row);
    if (row != NULL)
        return (row->GetTag());
    return (NULL);
}

unsigned int EV_PatternList::
GetRowStatus (int main_row) const
{
    const EV_PatternListRow *row = GetPatternListRow(main_row);
    if (row != NULL)
        return (row->GetStatus());
    return ((unsigned int)EV_PL_Virgin);
}

std::string EV_PatternList::
GetRowStatusMessage (int main_row) const
{
    const EV_PatternListRow *row = GetPatternListRow(main_row);
    if (row != NULL)
        return (row->GetStatusMessage());
    return ("");
}


/* *************************************************************************************************************** */

EVO_PatSetup* EV_PatternList::
GetParent()
{
    return (UTL_FaultIfNull((EVO_PatSetup *)Parent.dref(), __FILE__, __LINE__));
}

const EVO_PatSetup* EV_PatternList::
GetParent() const
{
    return (UTL_FaultIfNull((const EVO_PatSetup *)Parent.dref(), __FILE__, __LINE__));
}

/* *************************************************************************************************************** */
// This function is called after CheckAndBindPatterns to update the NULL_SYMBOL forware references into their
// bound EV_TI_PATTERN objects.
void EV_PatternList::
UpdateObject(const BaseSymbol *new_sym)
{
    if (new_sym != NULL)
    {
        int num_rows = GetNumRows();
        for (int row_index = 0; row_index < num_rows; row_index++)
        {
            EV_PatternListRow *row = GetPatternListRow(row_index, FALSE);

            if (row != NULL && !row->IsInherited()) // do not update the object on inherited rows
            {
                const BaseSymbol *sym = row->Get();
                if (sym != NULL && sym->GetType() != EV_NOTHING && (new_sym->GetType() == EV_NULL_SYMBOL || new_sym->GetType() == EV_TI_PATTERN))
                {
                    const char *sym_name = sym->GetName();
                    const char *pat_name = new_sym->GetName();
                    if ((sym_name != NULL) && (pat_name != NULL) && (strcmp(sym_name, pat_name) == 0))
                        SetRow(*new_sym, row_index, FALSE);
                }
            }
        }
    }
}


/* *************************************************************************************************************** */
// This function is called during EVO_SymbolTable::Destroy when cleaning up the program currently for unit tests.
//  Need to remove the pattern pointer, the pattern object is destructing.
void EV_PatternList::
ClearRow(const BaseSymbol *new_sym)
{
    if (new_sym != NULL)
    {
        int num_rows = GetNumRows();
        for (int row_index = 0; row_index < num_rows; row_index++)
        {
            EV_PatternListRow *row = GetPatternListRow(row_index, FALSE);

            if (row != NULL && !row->IsInherited()) // do not update the object on inherited rows
            {
                const BaseSymbol *sym = row->Get();
                if (sym != NULL && (new_sym->GetType() == EV_NULL_SYMBOL || new_sym->GetType() == EV_TI_PATTERN))
                {
                    const char *sym_name = sym->GetName();
                    const char *pat_name = new_sym->GetName();
                    if ((sym_name != NULL) && (pat_name != NULL) && (strcmp(sym_name, pat_name) == 0))
                        ClearRow(row_index);
                }
            }
        }
    }
}



bool EV_PatternList::
RemoveRow(const BaseSymbol *target_sym)
{
    bool removed = false;
    if (target_sym != NULL)
    {
        int num_rows = GetNumRows();
        for (int row = 0; row < num_rows; row++)
        {
            const BaseSymbol *sym = GetRowObject(row);
            if (sym != NULL && (target_sym->GetType() == EV_NULL_SYMBOL || target_sym->GetType() == EV_TI_PATTERN))
            {
                const char *sym_name = sym->GetName();
                const char *pat_name = target_sym->GetName();
                if ((sym_name != NULL) && (pat_name != NULL) && (strcmp(sym_name, pat_name) == 0))
                {
                    removed = RemoveRow(row);
                }
            }
        }
    }
    return removed;
}

bool EV_PatternList::
IsLocallyDefined(const BaseSymbol *target_sym)
{
    bool locally_defined = false;
    if (target_sym != NULL)
    {
        int num_rows = GetNumRows();
        for (int row = 0; row < num_rows; row++)
	{
	    EV_PatternListRow *plrow = GetPatternListRow(row, FALSE);
	    if (plrow != NULL && plrow->IsInherited() == false) 
	    {
		const BaseSymbol *sym = GetRowObject(row);
		if (sym != NULL && (target_sym->GetType() == EV_NULL_SYMBOL || target_sym->GetType() == EV_TI_PATTERN))
		{
		    const char *sym_name = sym->GetName();
		    const char *pat_name = target_sym->GetName();
		    if ((sym_name != NULL) && (pat_name != NULL) && (strcmp(sym_name, pat_name) == 0))
			locally_defined = true;
		}
	    }
	}
    }
    return locally_defined;
}

/* *************************************************************************************************************** */

boolean EV_PatternList::
ValidateObjectType(const BaseSymbol *sym_obj) const
{
    boolean isValid = TRUE;    // return FALSE if it is not EV_TI_PATTERN or EV_NULL_SYMBOL
    if (sym_obj != NULL)
    {
        const char *new_name = sym_obj->GetName();
        if ((sym_obj->GetType() != EV_TI_PATTERN) && (sym_obj->GetType() != EV_NULL_SYMBOL))
        {
            const char *parent_name = NULL;
            const EVO_PatSetup *parent_ptr = GetParent();
            if (parent_ptr != NULL)
                parent_name = parent_ptr->GetName();
            EV_String buff;
            buff.sprintf("Unable to add object %s to Pattern Setup %s. Only pattern objects are allowed.\n",
                         EV_NS(new_name),
                         parent_name != NULL ? parent_name : "Unknown Pattern Setup Object");
            tr_error_handler(ERR_EVERROR, PAT_SETUP, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff.getString());
            isValid = FALSE;
        }
    }
    return (isValid);
}

/* *************************************************************************************************************** */

boolean EV_PatternList::
ValidateObject(const BaseSymbol *new_sym,  int row_index) const
{
    boolean isValid = TRUE;    // return FALSE if there is no duplication
    if (new_sym != NULL)
    {
        const char *new_name = new_sym->GetName();
        if ((ValidateObjectType(new_sym)) == TRUE)
        {
            if (CheckObjectDuplication(new_name, row_index))
            {
                isValid = FALSE;
            }
        } else
        {
            isValid = FALSE;
        }
    } else
    {
        const EVO_PatSetup *parent_ptr = GetParent();
        const char *parent_name = NULL;
        if (parent_ptr != NULL)
            parent_name = parent_ptr->GetName();
        EV_String buff;
        buff.sprintf("Unable to add NULL object to Pattern Setup %s at Pattern List row %d. Only pattern objects are allowed.\n",
                     parent_name != NULL ? parent_name : "Unknown Pattern Setup Object",
                     row_index);
        tr_error_handler(ERR_EVERROR, PAT_SETUP, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff.getString());
        isValid = FALSE;
    }
    return (isValid);
}


/* *************************************************************************************************************** */

boolean EV_PatternList::
CheckObjectDuplication(const char *name,  int row_index) const
{
    boolean isDuplicated = FALSE;    // return FALSE if there is no duplication
    const char *parent_name = NULL;
    const EVO_PatSetup *parent_ptr = GetParent();
    if (parent_ptr != NULL)
        parent_name = parent_ptr->GetName();

    // check all main rows
    int d_index = GetRowIndex(name);
    // check there is no duplication or if there is one. it is not itself
    if ((d_index != -1) && (d_index != row_index))
    {
        isDuplicated = TRUE;

        EV_String buff;
        buff.sprintf("Unable to add pattern %s to Pattern Setup %s at Pattern List row %d. \
 A pattern by the same name already exists at row %d. Duplicate pattern entries are not allowed.\n",
                     EV_NS(name),
                     parent_name != NULL ? parent_name : "Unknown Pattern Setup Object",
                     row_index,
                     d_index);
        tr_error_handler(ERR_EVERROR, PAT_SETUP, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff.getString());
    }

    return (isDuplicated);
}

/* *************************************************************************************************************** */

boolean EV_PatternList::
SetPatternListRowReloadFlag(int row_index)
{
    boolean retStatus = FALSE;
    EV_PatternListRow *row = GetPatternListRow(row_index, FALSE);
    if (row != NULL)
    {
        retStatus = row->SetReloadFlag();
    }
    return (retStatus);
}

/* *************************************************************************************************************** */

boolean EV_PatternList::
ResetPatternListRowReloadFlag(int row_index)
{
    boolean retStatus = FALSE;
    EV_PatternListRow *row = GetPatternListRow(row_index, FALSE);
    if (row != NULL)
    {
        retStatus = row->ResetReloadFlag();
    }
    return (retStatus);
}

/* *************************************************************************************************************** */

EVP_OverrideMode EV_PatternList::
GetPatternListRowReloadFlag(int row_index) const
{
    EVP_OverrideMode retFlag = EVP_NoState;
    boolean retStatus = FALSE;
    const EV_PatternListRow *row = GetPatternListRow(row_index);
    if (row != NULL)
    {
        retStatus = TRUE;
        retFlag = row->GetReloadFlag() ? EVP_OverrideDefined : EVP_OverrideNotDefined;
    }
    if (retStatus == FALSE)
        retFlag = EVP_AmbigousOverride;   // there is no such row, treate it as AmbigousOverride

    return (retFlag);
}

/* *************************************************************************************************************** */

void EV_PatternList::
SetHardwareMultisiteFlag(int row_index, bool hwms_flag)
{
    EV_PatternListRow *row = GetPatternListRow(row_index, FALSE);
    if (row != NULL)
    {
        row->SetHardwareMultisiteFlag(hwms_flag);
    } // if (row != NULL)
} // EV_PatternList::SetHardwareMultisiteFlag ()

/* *************************************************************************************************************** */

bool EV_PatternList::
GetHardwareMultisiteFlag(int row_index) const
{
    bool hwms_flag = false;
    const EV_PatternListRow *row = GetPatternListRow(row_index);
    if (row != NULL)
    {
        hwms_flag = row->GetHardwareMultisiteFlag();
    } // if (row != NULL)
    return (hwms_flag);
} // EV_PatternList::GetHardwareMultisiteFlag ()

/* *************************************************************************************************************** */

void EV_PatternList::
DebugDump(FILE *file, int indent) const
{
    fprintf(file, "%sDebugDump of EV_PatternList. Parent: %s\n", EV_NS(Indent(indent)),
            GetParent() ? EV_NS(GetParent()->GetName()) : "None");
    int num_rows = GetNumRows();
    for (int ii = 0; ii < num_rows; ii++)
    {
        const EV_PatternListRow *row = GetPatternListRow(ii);
        if (row != NULL)
        {
            fprintf(file, "%sRows[%d:%d]: ", EV_NS(Indent(indent + 1)), ii, num_rows);
            row->DebugDump(file, indent + 1);
        }
    }
}

/* *************************************************************************************************************** */

evLicenseState EV_PatternList::
ValidateLicense()
{
    evLicenseState licenseState = evLicensePass;
    int num_rows = GetNumRows();
    for (int row_index = 0; row_index < num_rows; row_index++)
    {
        EV_PatternListRow *row = GetPatternListRow(row_index, FALSE);
        if (row != NULL)
            licenseState = static_cast<evLicenseState>(licenseState | row->ValidateLicense());
    }
    return (licenseState);
}

void EV_PatternList::
ClearPatterns()
{
    int num_rows = GetNumRows();
    //
    // Translate all of the patterns first
    int fail = 0;
    for (int row_index = 0; row_index < num_rows; row_index++)
    {
        const BaseSymbol *sym = GetRowObject(row_index);
        if (sym && sym->GetType() == EV_TI_PATTERN)
            fail |= ((EVO_TIPattern *)sym)->Translate();
    }
    for (int row_index = 0; row_index < num_rows; row_index++)
    {
        EV_PatternListRow *row = GetPatternListRow(row_index, FALSE);
        if (row != NULL)
            row->ClearPatterns();
    }
}

void EV_PatternList::
ResyncPatterns()
{
    int num_rows = GetNumRows();
    for (int row_index = 0; row_index < num_rows; row_index++)
    {
        EV_PatternListRow *row = GetPatternListRow(row_index, FALSE);
        if (row != NULL)
            row->ResyncPatterns();
    }
}

void EV_PatternList::
LoadPatterns()
{
    LoadDspReferences();
    int num_rows = GetNumRows();
    for (int row_index = 0; row_index < num_rows; row_index++)
    {
        EV_PatternListRow *row = GetPatternListRow(row_index, FALSE);
        if (row != NULL)
            row->LoadPatterns();
    }
}

boolean EV_PatternList::
LoadDspReferences()
{
    int num_rows = GetNumRows();
    bool ret_status = true;
    for (int row_index = 0; row_index < num_rows; row_index++) {
        EV_PatternListRow *row = GetPatternListRow (row_index, FALSE);
	row -> LoadDspReferences();
    }
    return true;
}

void EV_PatternList::
EvaluatePatterns()
{
    int num_rows = GetNumRows();
    for (int row_index = 0; row_index < num_rows; row_index++)
    {
        EV_PatternListRow *row = GetPatternListRow(row_index, FALSE);
        if (row != NULL)
            row->EvaluatePatterns();
    }
}

void EV_PatternList::
AllocatePatterns()
{
    int num_rows = GetNumRows();
    for (int row_index = 0; row_index < num_rows; row_index++)
    {
        EV_PatternListRow *row = GetPatternListRow(row_index, FALSE);
        if (row != NULL)
            row->AllocatePatterns();
    }
}

void EV_PatternList::
UpdateRowStatus(EVO_TIPattern *tipat, bool syncRefs)
{
    int num_rows = GetNumRows();
    for (int row_index = 0; row_index < num_rows; row_index++)
    {
        EV_PatternListRow *row = GetPatternListRow(row_index, FALSE);
        if (row != NULL)
            row->UpdateRowStatus(tipat, syncRefs);
    }
}

//-------------------------------------------------------------------------------------------------------------------
//
// PAR UDIG -The PatternBurst object provides the user with the ability to specify an ordered execution of multiple
// Patterns. In the VLSI model the Pattern Burst functionality is provided by the Thread object which is the only
// option the user is given for executing patterns. To execute a single Pattern the user is forced to create a Thread
// object.
// In the proposed solution the user can execute a single Pattern directly removing a large percentage of the
// PatternBurst objects from the program. In VLSI the Thread object is global and can be included in multiple
// PatternSequence objects. In the proposed solution the PatternBurst will be a sub-object of the PatternSetup
// but can be shared in other PatternSetup objects using an inherit feature.
//
// How will PatternBurst inheritance be implemented. Is there an implied ongoing relationship? Yes

// Default Constructor
EV_PatternBurstRow::EV_PatternBurstRow(const EV_PatternBurst *parent, int row_index) :
    m_parent(parent),
    m_rowName(),
    m_rowIndex(row_index),
    m_executableRowIndex(row_index),
    m_pattern(),
    m_startLabel(),
    m_endLabel(),
    m_actionExpr(),
    m_action(UTL::ACTION_NOACTION),
    m_statusFlags(UTL_PB_ROW_VIRGIN),
    m_toolStatusFlags(EV_PBR_Virgin),
    m_toolStatusMessage()
{
    CreateNamedExprs();
}

EV_PatternBurstRow::EV_PatternBurstRow(const EV_PatternBurst *parent, int row_index, const char *name, const char *action, const BaseSymbol& pattern, const char *start_label, const char *end_label) :
    m_parent(parent),
    m_rowName(),
    m_rowIndex(row_index),
    m_executableRowIndex(row_index),
    m_pattern(),
    m_startLabel(),
    m_endLabel(),
    m_actionExpr(),
    m_action(UTL::ACTION_NOACTION),
    m_statusFlags(UTL_PB_ROW_VIRGIN),
    m_toolStatusFlags(EV_PBR_Virgin),
    m_toolStatusMessage()
{
    SetName(name);
    CreateNamedExprs();
    m_pattern = pattern;
    m_startLabel->Change(start_label);
    m_endLabel->Change(end_label);
    m_actionExpr->Change(action);
    // if action is reference, start/end label are illegal
    if ((action && !strcmp (action, "Burst:Ref")) && ((start_label && strlen(start_label)) || (end_label && strlen(end_label))))
    {
        ostringstream errMsg;
        errMsg << "PatternSetup:" << EV_NS(GetParent()->GetParent()->GetName())
           << " PatternBurst:" << EV_NS(GetParent()->GetName())
           << " it is illegal to specify Start or End Labels on a row with action set to Reference.";
        UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), NULL, __FILE__, __LINE__);
    }
}

EV_PatternBurstRow::EV_PatternBurstRow(const EV_PatternBurstRow& other, const EV_PatternBurst *parent) :
    m_parent(parent),
    m_rowName(),
    m_rowIndex(other.m_rowIndex),
    m_executableRowIndex(other.m_executableRowIndex),
    m_pattern(other.m_pattern),
    m_startLabel(),
    m_endLabel(),
    m_actionExpr(),
    m_action(UTL::ACTION_NOACTION),
    m_statusFlags(UTL_PB_ROW_VIRGIN),
    m_toolStatusFlags(EV_PBR_Virgin),
    m_toolStatusMessage()
{
    CreateNamedExprs();
    // Copy Start/End/Action expression from other
    const Expr* startLabelExpr = other.GetStartLabelExpr();
    if ((startLabelExpr != NULL) && (startLabelExpr->GetString() != NULL)) {
        SetStartLabel(startLabelExpr->GetString());
    }
    const Expr* endLabelExpr = other.GetEndLabelExpr();
    if ((endLabelExpr != NULL) && (endLabelExpr->GetString() != NULL)) {
        SetEndLabel(endLabelExpr->GetString());
    }
    // action must be last
    const Expr* actionExpr = other.GetActionExpr();
    if ((actionExpr != NULL) && (actionExpr->GetString() != NULL)) {
        SetAction(actionExpr->GetString());
    }
}

const EV_PatternBurst*      EV_PatternBurstRow::GetParent() const
{
    return (UTL_FaultIfNull(m_parent.dref(), __FILE__, __LINE__));
}

const EVO_PatSetup*        EV_PatternBurstRow::GetPatSetup() const
{
    return (GetParent()->GetParent()); // Note: both of these calls check for null
}

// Destructor
EV_PatternBurstRow::~EV_PatternBurstRow()
{
    m_toolStatusMessage.free();
    m_toolStatusFlags = EV_PBR_Virgin;
    m_statusFlags = UTL_PB_ROW_VIRGIN;
    m_action = UTL::ACTION_NOACTION;
    Expr* actionExpr = m_actionExpr.dref();
    if (actionExpr != NULL) {
        delete actionExpr; actionExpr = NULL; m_actionExpr.Zap();
    }
    Expr* endLabelExpr = m_endLabel.dref();
    if (endLabelExpr != NULL) {
        delete endLabelExpr; endLabelExpr = NULL; m_endLabel.Zap();
    }
    Expr* startLabelExpr = m_startLabel.dref();
    if (startLabelExpr != NULL) {
        delete startLabelExpr; startLabelExpr = NULL; m_startLabel.Zap();
    }
    m_pattern.Zap();
    m_executableRowIndex = 0;
    m_rowIndex = 0;
    m_rowName.free();
    m_parent.Zap();
}

bool EV_PatternBurstRow::CheckSingleValueAndSet(Expr *ee, const char *str, const char *ee_name)
{
    if ((ee != NULL) && (ee_name != NULL))
    {
        const char *orig_str = ee->GetString();
        std::string orig_str_buff = (orig_str != NULL) ? orig_str : "";
        ee->Change((str != NULL) ? str : "");
        if (ee->IsStatusFlagSet(MULTI_VALUED))
        {
            // It's possible that we may need to verify all values using LoadedSites so the user can recover from previous mistake.
            ee->Change(orig_str_buff.c_str());
            char buff[4096];
            sprintf(buff, "PatternSetup %s, PatternBurst %s: Attempt to set %s field with a Multisite value which is not supported.", GetParent()->GetParent()->GetName(), GetParent()->GetName(), ee_name);
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buff, NULL, __FILE__, __LINE__);
            return (false);
        }
    }
    return (true);
}

const BaseSymbol* EV_PatternBurstRow::GetPattern() const // PAR UDIG
{
    const BaseSymbol *rval = m_pattern.dref();
    return (rval);
}

const char* EV_PatternBurstRow::GetPatternName() const
{
    const BaseSymbol *symb = GetPattern();
    return (symb ? ((symb->GetType() != EV_NOTHING) ? symb->GetName() : NULL) : NULL);
}

void EV_PatternBurstRow::SetPattern(const BaseSymbol& pattern)
{
    //
    // make sure pattern is in the pattern list
    if (GetParent()->GetParent()->FindPatternListRowObject(&pattern) != -1)
    {
        m_pattern = pattern;
        GetParent()->SetDirty();
        const char *patternName = GetPatternName();
        const char *labelPatternName = NULL;
        //
        // if pattern does not match the pattern in the start label field, clear it
        Expr* ee = GetStartLabelExpr();
        EV_Plid start_plid;
        if (ee)
            start_plid = ee->GetPlid();
        if (start_plid.Valid())
        {
            labelPatternName = start_plid.PatObjName();
            if (patternName && labelPatternName && strcmp(labelPatternName, patternName))
                SetStartLabel (NULL);
        }
        //
        // if pattern does not match the pattern in the end label field, clear it
        ee = GetEndLabelExpr();
        EV_Plid end_plid;
        if (ee) 
            end_plid = ee->GetPlid();
        if (end_plid.Valid())
        {
            labelPatternName = end_plid.PatObjName();
            if (patternName && labelPatternName && strcmp(labelPatternName, patternName))
                SetEndLabel (NULL);
        }
    } else
    {
        ostringstream errMsg;
        errMsg << "EV_PatternBurstRow::SetPattern Pattern:" << EV_NS(pattern.GetName())
           << " is not in the pattern list of PatSetup: " << EV_NS(GetParent()->GetParent()->GetName());
        UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), NULL, __FILE__, __LINE__);
    }
}


void EV_PatternBurstRow::ClearRow()
{
    // clear pattern object for this row, this is used during EVO_SymbolTable::Destroy
    // when cleaning up the program currently for unit tests. Need to remove the pattern
    // pointer, the pattern object is destructing.
    m_pattern.Zap();
    SetStartLabel (NULL);
    SetEndLabel (NULL);
}


void EV_PatternBurstRow::SetPattern(const char *pattern_name)
{
    BaseSymbol *symb = TR_FindSymbol(pattern_name);
    if (symb != NULL)
        SetPattern(*symb);
    else
    {
        ostringstream errMsg;
        errMsg << "EV_PatternBurstRow::SetPattern Pattern:" << EV_NS(pattern_name) << " was not found.";
        UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), NULL, __FILE__, __LINE__);
    }
}

const Expr* EV_PatternBurstRow::GetStartLabelExpr() const
{
    return (m_startLabel.dref());
}

Expr* EV_PatternBurstRow::GetStartLabelExpr()
{
    return (m_startLabel.dref());
}

const char* EV_PatternBurstRow::GetStartLabel(ev_ExprDisplayMode mode) const
{
    UTL::BURST_ACTION action = GetAction();
    if (action != UTL::ACTION_REFERENCE)
    {
        const Expr* ee = GetStartLabelExpr();
        return (ee ? ee->DisplayCell(mode) : "");
    }
    return ""; // return empty string for reference patterns to hide any start/end label that might be there
}

bool EV_PatternBurstRow::SetStartLabel(const char *startLabel)
{
    bool rval = false;
    Expr *startLabelExpr = GetStartLabelExpr();
    if (CheckSingleValueAndSet(startLabelExpr, startLabel, "StartLabel"))
    {
        rval = true;
        GetParent()->SetDirty();
    }
    // Check pattern, set if needed
    EV_Plid plid = startLabelExpr->GetPlid();
    if (plid.Valid())
    {
        const char *labelPatternName = plid.PatObjName();
        const char *patternName = GetPatternName();
        if (labelPatternName)
        {
            if (!patternName || strcmp(patternName, labelPatternName))
                SetPattern(labelPatternName);
        }
    }
    return rval;
}

const Expr* EV_PatternBurstRow::GetEndLabelExpr() const
{
    return (m_endLabel.dref());
}

Expr* EV_PatternBurstRow::GetEndLabelExpr()
{
    return (m_endLabel.dref());
}

const char* EV_PatternBurstRow::GetEndLabel(ev_ExprDisplayMode mode) const
{
    UTL::BURST_ACTION action = GetAction();
    if (action != UTL::ACTION_REFERENCE)
    {
        const Expr* ee = GetEndLabelExpr();
        return (ee ? ee->DisplayCell(mode) : "");
    }
    return ""; // return empty string for reference patterns to hide any start/end label that might be there
}

bool EV_PatternBurstRow::SetEndLabel(const char *value)
{
    bool rval = false;
    Expr *endLabelExpr = GetEndLabelExpr();
    if (CheckSingleValueAndSet(endLabelExpr, value, "EndLabel"))
    {
        rval = true;
        GetParent()->SetDirty();
    }
    // Check pattern, set if needed
    EV_Plid plid = endLabelExpr->GetPlid();
    if (plid.Valid())
    {
        const char *labelPatternName = plid.PatObjName();
        const char *patternName = GetPatternName();
        if (labelPatternName)
        {
            if (!patternName || strcmp(patternName, labelPatternName))
                SetPattern(labelPatternName);
        }
    }
    return rval;
}

int EV_PatternBurstRow::GetRowNumber() const
{
    return (m_rowIndex);
}

void EV_PatternBurstRow::SetRowNumber(int rowIndex, int executableRowIndex)
{
    bool changedRowIndex = (m_rowIndex != rowIndex);
    m_rowIndex = rowIndex;
    m_executableRowIndex = executableRowIndex;
    //
    // If the row name was autogenerated from the number and this row is not named, then
    // the expression name will need to update
    if (changedRowIndex && (GetName() == NULL))
        CreateNamedExprs(); // update expression names
}

const char* EV_PatternBurstRow::GetName() const
{
    return (m_rowName.GetString());
}

void EV_PatternBurstRow::SetName(const char *rowName)
{
    if (rowName == NULL)
        m_rowName.free(); // free also nulls the pointer
    else
        m_rowName.strcpy(rowName, BASE_SHARED_SHMINFO);
    CreateNamedExprs();
}

const Expr* EV_PatternBurstRow::GetActionExpr() const 
{
    return (m_actionExpr.dref());
}
Expr* EV_PatternBurstRow::GetActionExpr()
{
    return (m_actionExpr.dref());
}

const char* EV_PatternBurstRow::GetAction(ev_ExprDisplayMode mode) const
{
    const Expr* ee = GetActionExpr();
    return (ee ? ee->DisplayCell(mode) : NULL);
}

UTL::BURST_ACTION EV_PatternBurstRow::GetAction() const
{
    return (m_action);
}

const char* EV_PatternBurstRow::GetTag() const
{
    EV_String buff;
    buff.sprintf("%d", m_rowIndex);
    return (EV_Buffer::Submit(buff.getString()));
}

const char* EV_PatternBurstRow::GetExecutableTag() const
{
    EV_String buff;
    if (m_executableRowIndex == -1)
        buff.sprintf("");
    else
        buff.sprintf("%d", m_executableRowIndex);
    return (EV_Buffer::Submit(buff.getString()));
}

unsigned int EV_PatternBurstRow::GetStatusFlags() const
{
    return (m_statusFlags);
}

unsigned int EV_PatternBurstRow::GetToolStatusFlags() const            // return flags showing tool status
{
    return (m_toolStatusFlags);
}

const char * EV_PatternBurstRow::GetToolStatusMessage () const         // return status row message
{
    return (m_toolStatusMessage.dref());
}

bool EV_PatternBurstRow::SetAction(const char *value)
{
    bool rval = false;
    if (CheckSingleValueAndSet(GetActionExpr(), value, "Action"))
    {
        rval = true;
        GetParent()->SetDirty();
    }
    return rval;
}

//
// Create the expressions if they do not exist, otherwise update the names
void EV_PatternBurstRow::CreateNamedExprs()
{
    string burstName, setupName;
    const EVO_PatSetup *patSetup = GetPatSetup();
    const char *setupNamePtr = patSetup->GetName();
    if (setupNamePtr)
        setupName = setupNamePtr;
    const char *burstNamePtr = GetParent()->GetName();
    if (burstNamePtr)
        burstName = burstNamePtr;
    else
    {
        ostringstream buf;
        buf << "Burst_" << patSetup->GetPatternBurstIdx(GetParent());
        burstName = buf.str();
    }
    string rowName;
    const char *rowNamePtr = GetName();
    if (rowNamePtr)
        rowName = rowNamePtr;
    else // if the row is unnamed, invent a name for the expression purpose
    {
        ostringstream buf;
        buf << "Row_" << GetRowNumber();
        rowName = buf.str();
    }
    const SharedString *burstNameSS = EV_CURTP->GetSharedStringTable().Submit(EV_PAT_SETUP, burstName.c_str());
    const SharedString *rowNameSS = EV_CURTP->GetSharedStringTable().Submit(EV_PAT_SETUP, rowName.c_str());
    const SharedString *actionSS = EV_CURTP->GetSharedStringTable().Submit(EV_PAT_SETUP, "Action");
    const SharedString *startLabelSS = EV_CURTP->GetSharedStringTable().Submit(EV_PAT_SETUP, "StartLabel");
    const SharedString *endLabelSS = EV_CURTP->GetSharedStringTable().Submit(EV_PAT_SETUP, "EndLabel");

    if (m_actionExpr.IsNull())
    {
        m_actionExpr = new(BASE_SHARED_SHMINFO) Expr(*patSetup, burstNameSS, rowNameSS, actionSS);
        if (m_actionExpr.IsNull())
            throw runtime_error("EV_PatternBurstRow::CreateNamedExprs() creation of m_action failed");
        m_actionExpr->FixType("Burst:");
    } else
    {
        const char *lastAlias = m_actionExpr->GetLastAliasName();
        string newAlias = setupName + "." + burstName + "." + rowName + "." "Action";
        if (!lastAlias || newAlias != lastAlias)
        {
            m_actionExpr->RemoveLastAlias();
            m_actionExpr->SetAlias(burstNameSS, rowNameSS, actionSS);
        }
    }
    if (m_startLabel.IsNull())
    {
        m_startLabel = new(BASE_SHMINFO) Expr(*patSetup, burstNameSS, rowNameSS, startLabelSS);
        if (m_startLabel.IsNull())
            throw runtime_error("EV_PatternBurstRow::CreateNamedExprs() creation of m_startLabel failed");
        m_startLabel->FixType(EXPR_PAT_LABEL);
    } else
    {
        const char *lastAlias = m_startLabel->GetLastAliasName();
        string newAlias = setupName + "." + burstName + "." + rowName + "." "StartLabel";
        if (!lastAlias || newAlias != lastAlias)
        {
            m_startLabel->RemoveLastAlias();
            m_startLabel->SetAlias(burstNameSS, rowNameSS, startLabelSS);
        }
    }
    if (m_endLabel.IsNull())
    {
        m_endLabel = new(BASE_SHMINFO) Expr(*patSetup, burstNameSS, rowNameSS, endLabelSS);
        if (m_endLabel.IsNull())
            throw runtime_error("EV_PatternBurstRow::CreateNamedExprs() creation of m_endLabel failed");
        m_endLabel->FixType(EXPR_PAT_LABEL);
    } else
    {
        const char *lastAlias = m_endLabel->GetLastAliasName();
        string newAlias = setupName + "." + burstName + "." + rowName + "." "EndLabel";
        if (!lastAlias || newAlias != lastAlias)
        {
            m_endLabel->RemoveLastAlias();
            m_endLabel->SetAlias(burstNameSS, rowNameSS, endLabelSS);
        }
    }
}

void EV_PatternBurstRow::DebugDump(FILE *fout, int indent) const
{
    fprintf(fout, "%sEV_PatternBurstRow - m_rowName: %s, m_rowIndex: %d, m_executableRowIndex: %d, m_pattern: %s, m_startLabel: %s, m_endLabel: %s, m_actionExpr: %s\n",
            EV_NS(Indent(indent)), EV_NS(GetName()), m_rowIndex, m_executableRowIndex, EV_NS(GetPatternName()),
            EV_NS(GetStartLabel(ev_ShowValue)), EV_NS(GetEndLabel(ev_ShowValue)), EV_NS(GetAction(ev_ShowValue)));
    fprintf(fout, "%sTag: %s, ExecutableTag: %s, m_action: %d, m_statusFlags: 0x%08X, m_toolStatusFlags: 0x%08X, m_toolStatusMessage: %s\n", 
            EV_NS(Indent(indent+1)), EV_NS(GetTag()), EV_NS(GetExecutableTag()), (int)m_action, m_statusFlags, m_toolStatusFlags, 
            m_toolStatusMessage.GetStringSafe());
}

//-------------------------------------------------------------------------------------------------------------------
// EV_PatternBurstRows array class
//-------------------------------------------------------------------------------------------------------------------
EV_PatternBurstRows::EV_PatternBurstRows(const ev_ShmDebugInfo& debugInfo) :
   EV_PatternBurstRowArray(debugInfo)
{
}


EV_PatternBurstRows::~EV_PatternBurstRows()
{
    Zap();
}


void EV_PatternBurstRows::Zap()
{
    int num = LargestDefined() + 1;
    for (int ii = 0; ii < num; ii++)
    {
        EV_PatternBurstRow *row = (*this)[ii].dref();
        if (row != NULL)
        {
            delete row;
            (*this)[ii].SetNull();
        }
    }
}

// Constructor
EV_PatternBurst::EV_PatternBurst(const char *name, EVO_PatSetup *parent) :
    m_name(),
    m_parentBurst(),
    m_parent(parent),
    m_rows(BASE_SHARED_SHMINFO),
    m_numberOfRows(),
    m_singleRowExecution(),
    m_stopCount(),
    m_ignoreCount(),
    m_statusFlags(UTL_PB_INVALID),
    m_transactionCount(0),
    m_isDirty(true),
    m_noErrors(true),
    m_ExecID(-1),
    m_executableRowMap(BASE_SHARED_SHMINFO, -1),
    m_loaderRowMap(BASE_SHARED_SHMINFO, -1),
    m_patternsTC(EVG_PWT_CHANGE),
    m_syncRefsTC(EVG_PWT_CHANGE),
    m_ldr(NULL),
    m_loaderDirty(true)
{
    if (name)
        SetName(name);
    if (parent)
        parent->GetPatternMap()->RegisterPatternBurst(this);
}

EV_PatternBurst::EV_PatternBurst(const char *name, EVO_PatSetup *parent, const char *PatternRow, const char *StopCount, const char *IgnoreCount) :
    m_name(),
    m_parentBurst(),
    m_parent(parent),
    m_rows(BASE_SHARED_SHMINFO),
    m_numberOfRows(),
    m_singleRowExecution(),
    m_stopCount(),
    m_ignoreCount(),
    m_statusFlags(UTL_PB_INVALID),
    m_transactionCount(0),
    m_isDirty(true),
    m_noErrors(true),
    m_ExecID(-1),
    m_executableRowMap(BASE_SHARED_SHMINFO, -1),
    m_loaderRowMap(BASE_SHARED_SHMINFO, -1),
    m_patternsTC(EVG_PWT_CHANGE),
    m_syncRefsTC(EVG_PWT_CHANGE),
    m_ldr(NULL),
    m_loaderDirty(true)
{
    SetName(name);
    if (!m_numberOfRows.IsNull())
        m_numberOfRows->Change("0");
    if (!m_singleRowExecution.IsNull() && PatternRow)
        m_singleRowExecution->Change(PatternRow);
    if (!m_stopCount.IsNull() && StopCount)
        m_stopCount->Change(StopCount);
    if (!m_ignoreCount.IsNull() && IgnoreCount)
        m_ignoreCount->Change(IgnoreCount);
    if (parent)
        parent->GetPatternMap()->RegisterPatternBurst(this);
}

// Copy constuctor
EV_PatternBurst::EV_PatternBurst(const EV_PatternBurst& other, EVO_PatSetup *parent) :
    m_name(other.m_name, BASE_SHARED_SHMINFO),
    m_parentBurst(other.m_parentBurst, BASE_SHARED_SHMINFO),
    m_parent(parent),
    m_rows(BASE_SHARED_SHMINFO),
    m_numberOfRows(),
    m_singleRowExecution(),
    m_stopCount(),
    m_ignoreCount(),
    m_statusFlags(other.m_statusFlags),
    m_transactionCount(0),
    m_isDirty(other.m_isDirty),
    m_noErrors(other.m_noErrors),
    m_ExecID(-1),
    m_executableRowMap(BASE_SHARED_SHMINFO, -1),
    m_loaderRowMap(BASE_SHARED_SHMINFO, -1),
    m_patternsTC(EVG_PWT_CHANGE),
    m_syncRefsTC(EVG_PWT_CHANGE),
    m_ldr(NULL),
    m_loaderDirty(true)
{
    int numRows = m_rows.LargestDefined() + 1;
    CreateNamedExprs();
    for (int ii = 0; ii < numRows; ii++)
        m_rows[ii] = other.m_rows[ii];
    if (parent)
        parent->GetPatternMap()->RegisterPatternBurst(this);
}

void EV_PatternBurst::
SetName(const char *name)
{
    if (IsInherited())
    {
        UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, "EV_PatternBurst::SetName() is illegal for inherited bursts", NULL, __FILE__, __LINE__);
        return;
    }
    if (name != NULL)
    {
        m_name.strcpy(name, BASE_SHARED_SHMINFO);
        if (m_ExecID >= 0) {
            // This is an existing burst that is being renamed
            if (m_parent.dref() != NULL) m_parent->ClearExecID(m_ExecID);
            m_ExecID = -1;  // new burst reset ExecID so a new UTL_PDExec object is created in UTL_GenBurstExec
        }
        // update expression names
        CreateNamedExprs();
        // also update row expression names
        int num_rows = GetNumRows();
        for (int row_idx = 0; row_idx < num_rows; row_idx++)
            GetRow(row_idx)->CreateNamedExprs();
    } else
        m_name.free();
}

const char* EV_PatternBurst::GetName() const
{
    if (IsInherited())
        return (m_parentBurst.GetStringSafe());
    else
        return (m_name.GetStringSafe());
}

// setup burst as an inherited burst
bool EV_PatternBurst::
SetBurst(const char *parent_burst, bool check_dependency)
{
    m_parentBurst.strcpy(parent_burst, BASE_SHARED_SHMINFO);
    CreateNamedExprs();
    if (check_dependency)
        ConfigureInherited(); // will add dependant patterns and do error checking
    m_syncRefsTC++; // reevaluate pattern syncRefs
    return (true);
}

bool EV_PatternBurst::
IsInherited() const
{
    return (!m_parentBurst.IsNull());
}

const char * EV_PatternBurst::
GetInheritedParent() const
{
    return (GetAncestorBurst()->GetParent()->GetName());
}

const EV_PatternBurst* EV_PatternBurst::
GetAncestorBurst() const
{
    const EV_PatternBurst *rval = NULL;
    if (IsInherited())
    {
        const EVO_PatternMap *patternMap = GetParent()->GetPatternMap(); // this checks for null
        rval = patternMap->GetPatternBurstByName (m_parentBurst.GetStringSafe());

        if (rval == NULL)
        {
            ostringstream errMsg;
            errMsg << " Could not find burst:" << EV_NS((const char *)m_parentBurst.dref()) << " in the namespace: " << EV_NS(GetParent()->GetNamespace());
            throw runtime_error(errMsg.str());
//            UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), 0, __FILE__, __LINE__);
        }
    }
    return (UTL_FaultIfNull(rval, __FILE__, __LINE__));
}

//
// Check to make sure that all patterns in an inherited burst are included in this
// PatSetup object
void EV_PatternBurst::
ConfigureInherited()
{
    try
    {
        //
        // Construct a list of patterns which are in the burst and are not
        // in the current pattern setup. These patterns need to be inherited
        // in this pattern setup for the burst to work.
        EVO_PatSetup *patSetup = const_cast<EVO_PatSetup *>(GetParent());
        // GetAncestorBurst triggers an exception if the parent patsetup has not yet been loaded
        if (IsInherited() && GetAncestorBurst())
        {
            set<string> patternList;
            int numRows = GetNumRows();
            for (int ii = 0; ii < numRows; ii++)
            {
                const char* patternName = GetRowPatternName(ii);
                // if the pattern is not already in this pattern setup, add it to the list
                if (patternName && strlen(patternName) && patSetup->GetPatternListRowIndex(patternName) == -1)
                    patternList.insert(patternName);
            }
            if (patternList.size() > 0)
            {
                bool addPatternObjects = true;
                //
                // query the user if this is not ObjectProcessor
                if (ev_i_am_utlrt)
                {
                    ostringstream errMsg;
                    errMsg << " Adding inherited pattern burst requires inheriting the included patterns. If you continue, the following patterns will be inherited in this PatSetup object: " << endl;
                    int count = 0;
                    for(string patternName : patternList)
                    {
                        errMsg << patternName << endl;
                        if (count++ > 10) // if the burst is huge, we don't want the error message to be too long
                        {
                            errMsg << "..." << endl;
                            break;
                        }
                    }
                    errMsg << "Do you wish to continue?";
                    addPatternObjects = (UTL_ReportError(UTL_ERR_GENERIC_YES_NO_DIALOG, errMsg.str().c_str(), 0, __FILE__, __LINE__) == UTL_ERR_DIALOG_ANSWER_YES);
                }
                if (addPatternObjects)
                {
                    int row = patSetup->GetNumPatternListRows(); // add patterns
                    for(string patternName : patternList)
                        patSetup->SetPatternListRow(row++, patternName.c_str(), false);
                }
                else
                {
                    m_parentBurst.free();
                }
            }
            EV_PatternBurst *oburst = (EV_PatternBurst *)GetAncestorBurst();	// HELP - I need a non const version of parent so I can setup expression inheritance
            if (oburst != NULL)
            {
                Expr *ee = m_singleRowExecution.dref();
                Expr *oee = oburst -> m_singleRowExecution.dref();
                if ((ee != NULL) && (oee != NULL))
                    ee -> Inherit(oee);
                ee = m_stopCount.dref();
                oee = oburst -> m_stopCount.dref();
                if ((ee != NULL) && (oee != NULL))
                    ee -> Inherit(oee);
                ee = m_ignoreCount.dref();
                oee = oburst -> m_ignoreCount.dref();
                if ((ee != NULL) && (oee != NULL))
                    ee -> Inherit(oee);
            }
            TR_DEBUG3 (PAT_SETUP, BIT_4, 0, "%s %s incrementing %s", GetName(), __PRETTY_FUNCTION__, "m_patternsTC");
            m_patternsTC++;
        }
    }
    catch (runtime_error& e)
    {
        ostringstream err;
        err << e.what();
        UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, err.str().c_str(), 0, __FILE__, __LINE__);
    }
}


bool EV_PatternBurst::
GetDependantPatSetups(vector<string>& patSetups)
{
    patSetups.clear();
    if (!IsInherited())
    {
        vector<const EVO_PatSetup *> pat_setups = GetParent()->GetNamespacePatSetups(true);
        for(const EVO_PatSetup* ps : pat_setups)
        {
            if (ps->InheritsBurst(GetName()))
                patSetups.push_back(ps->GetName());
        }
    }
    return (!patSetups.empty());
}

const EVO_PatSetup* EV_PatternBurst::
GetParent() const
{
    return (UTL_FaultIfNull((const EVO_PatSetup *)m_parent.dref(), __FILE__, __LINE__));
}

//
// Returns a const array element
const EV_PatternBurstRow* EV_PatternBurst::GetRow(int index) const
{
    if (index >= 0 && index < m_rows.LargestDefined() + 1 && !m_rows[index].IsNull())
    {
        const EV_PatternBurstRow *row = m_rows[index].dref();
        if (row != NULL)
            return (row);
    }
    throw runtime_error("EV_PatternBurst::GetRow does not exist");
    return (NULL);
}

// Returns an array element. Use 'create' to create new elements
EV_PatternBurstRow* EV_PatternBurst::GetRow(int index, bool create)
{
    if (create && m_rows[index].IsNull())
        m_rows[index] = new(BASE_SHARED_SHMINFO) EV_PatternBurstRow(this, index);
    if (!m_rows[index].IsNull())
        return (m_rows[index].dref());
    throw runtime_error("EV_PatternBurst::GetRow does not exist");
    return (NULL);
}

// This API is used by ObjectProcessor
void EV_PatternBurst::
SetRow(int index, const char *name, const char *action, const BaseSymbol& pattern, const char *start_label, const char *end_label)
{
    if (!m_rows[index].IsNull()) // should never happen
        UTL_ReportError(UTL_ERR_INTERNAL, "EV_PatternBurst::SetRow row already exists", NULL, __FILE__, __LINE__);
    m_rows[index] = new(BASE_SHARED_SHMINFO) EV_PatternBurstRow(this, index, name, action, pattern, start_label, end_label);
    SetDirty();
    TR_DEBUG3 (PAT_SETUP, BIT_4, 0, "%s %s incrementing %s", GetName(), __PRETTY_FUNCTION__, "m_patternsTC");
    m_patternsTC++;
    m_syncRefsTC++; // reevaluate pattern syncRefs
}

// insert a row at the given index
bool EV_PatternBurst::InsertRow(int row_index)
{
    if (IsInherited())
    {
        UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, "EV_PatternBurst::InsertRow() is illegal for inherited bursts", NULL, __FILE__, __LINE__);
        return (false);
    }
    m_rows.Skootch(row_index);
    m_rows[row_index] = new(BASE_SHARED_SHMINFO) EV_PatternBurstRow(this, row_index);
    int numRows = GetNumRows();
    SetDirty();
    CheckForErrors();
    TR_DEBUG3 (PAT_SETUP, BIT_4, 0, "%s %s incrementing %s", GetName(), __PRETTY_FUNCTION__, "m_patternsTC");
    m_patternsTC++;
    return (m_rows[row_index].IsNull() == false);
}

// remove a row at the given index
bool EV_PatternBurst::RemoveRow(int row_index, bool doSqueeze)
{
    bool rval = false;
    if (IsInherited())
    {
        UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, "EV_PatternBurst::RemoveRow() is illegal for inherited bursts", NULL, __FILE__, __LINE__);
        return (false);
    }
    if (m_rows[row_index].IsNull() == false)
    {
        delete m_rows[row_index].dref();
        m_rows[row_index].SetNull();
        if (doSqueeze)
            m_rows.Squeeze(row_index);
        int numRows = GetNumRows();
        rval = true;
    }
    SetDirty();
    CheckForErrors();
    TR_DEBUG3 (PAT_SETUP, BIT_4, 0, "%s %s incrementing %s", GetName(), __PRETTY_FUNCTION__, "m_patternsTC");
    m_patternsTC++;
    return (rval);
}

void EV_PatternBurst::
UpdateObject(const BaseSymbol *new_sym)
{
    if (IsInherited())
        return;
    if (new_sym != NULL && new_sym->GetName() != NULL)
    {
        bool object_updated = false;
        const char* newPatternName = new_sym->GetName();
        int num_rows = GetNumRows();
        for (int row = 0; row < num_rows; row++)
        {
            const char* rowPatternName = GetRowPatternName(row);
            if (newPatternName && rowPatternName && strcmp(newPatternName, rowPatternName) == 0)
            {
                SetRowPattern(row, *new_sym);
                object_updated = true;
            }
        }
        //
        // If we have a valid pattern where before there was none, the actions may have
        // changed from error to something valid. Also, we now have more executable rows.
        if (object_updated)
        {
            SetDirty();
            CheckForErrors();
        }
    }
}


void EV_PatternBurst::
ClearRow(const BaseSymbol *new_sym)
{

    // clear pattern object for this row, this is used during EVO_SymbolTable::Destroy
    // when cleaning up the program currently for unit tests. Need to remove the pattern
    // pointer, the pattern object is destructing.

    if (IsInherited())
        return;
    if (new_sym != NULL && new_sym->GetName() != NULL)
    {
        bool object_updated = false;
        const char* newPatternName = new_sym->GetName();
        int num_rows = GetNumRows();
        for (int row = 0; row < num_rows; row++)
        {
            const char* rowPatternName = GetRowPatternName(row);
            if (newPatternName && rowPatternName && strcmp(newPatternName, rowPatternName) == 0)
            {
		GetRow(row)->ClearRow();
            }
        }
    }
}

//
// BurstRow API wrappers
int EV_PatternBurst::GetNumRows() const
{
    int rval = -1;
    try
    {
        if (IsInherited())
            rval = (GetAncestorBurst()->GetNumRows());
        else
            rval = (m_rows.LargestDefined() + 1);
    }
    catch (runtime_error& e)
    {
        ostringstream err;
        err << __PRETTY_FUNCTION__ << ": " << e.what();
        UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, err.str().c_str(), 0, __FILE__, __LINE__);
    }
    return rval;
}

//
// BurstRow API wrappers
int EV_PatternBurst::GetNumExecutableRows() const
{
    int rval = -1;
    try
    {
        if (IsInherited())
            rval = (GetAncestorBurst()->GetNumExecutableRows());
        else
            return m_executableRowMap.LargestDefined()+1;
    }
    catch (runtime_error& e)
    {
        ostringstream err;
        err << __PRETTY_FUNCTION__ << ": " << e.what();
        UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, err.str().c_str(), 0, __FILE__, __LINE__);
    }
    return rval;
}

//
// BurstRow API wrappers
int EV_PatternBurst::GetNumLoaderRows() const
{
    int rval = -1;
    try
    {
        if (IsInherited())
            rval = (GetAncestorBurst()->GetNumLoaderRows());
        else
            return m_loaderRowMap.LargestDefined()+1;
    }
    catch (runtime_error& e)
    {
        ostringstream err;
        err << __PRETTY_FUNCTION__ << ": " << e.what();
        UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, err.str().c_str(), 0, __FILE__, __LINE__);
    }
    return rval;
}

//
// Map an index of loader rows (all rows minus the bypass rows), to the standard row index
int EV_PatternBurst::GetLoaderRowIndex(int loader_row_idx) const
{
    int rval = -1;
    try
    {
        if (IsInherited())
            rval = (GetAncestorBurst()->GetLoaderRowIndex(loader_row_idx));
        else if (loader_row_idx >= 0 && loader_row_idx <= m_loaderRowMap.LargestDefined())
            rval = m_loaderRowMap[loader_row_idx];
    }
    catch (runtime_error& e) {}
    return rval;
}

//
// Map an index of executable rows (all rows minus bypass and reference patterns) to the standard row index
int EV_PatternBurst::GetExecutableRowIndex(int executable_row_idx) const
{
    int rval = -1;
    try
    {
        if (IsInherited())
            rval = (GetAncestorBurst()->GetExecutableRowIndex(executable_row_idx));
        else if (executable_row_idx >= 0 && executable_row_idx <= m_executableRowMap.LargestDefined())
            rval = m_executableRowMap[executable_row_idx];
    }
    catch (runtime_error& e) {}
    return rval;
}


const BaseSymbol* EV_PatternBurst::GetRowPattern(int row_idx) const
{
    if (IsInherited())
        return (GetAncestorBurst()->GetRowPattern(row_idx));
    else
        return (GetRow(row_idx)->GetPattern());
}

const char* EV_PatternBurst::GetRowPatternName(int row_idx) const
{
    if (IsInherited())
        return (GetAncestorBurst()->GetRowPatternName(row_idx));
    else
        return (GetRow(row_idx)->GetPatternName());
}

void EV_PatternBurst::SetRowPattern(int row_idx, const BaseSymbol& pattern)
{
    if (IsInherited())
        UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, "EV_PatternBurst::SetRowPattern() is illegal for inherited bursts", NULL, __FILE__, __LINE__);
    else
        GetRow(row_idx)->SetPattern(pattern);
    m_syncRefsTC++; // reevaluate pattern syncRefs
}

void EV_PatternBurst::SetRowPattern(int row_idx, const char *pattern_name)
{
    if (IsInherited())
        UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, "EV_PatternBurst::SetRowPattern() is illegal for inherited bursts", NULL, __FILE__, __LINE__);
    else
    {
        GetRow(row_idx)->SetPattern(pattern_name);
        TR_DEBUG3 (PAT_SETUP, BIT_4, 0, "%s %s incrementing %s", GetName(), __PRETTY_FUNCTION__, "m_patternsTC");
        m_patternsTC++;
        m_syncRefsTC++; // reevaluate pattern syncRefs
    }
}
const char* EV_PatternBurst::GetRowStartLabel(int row_idx, ev_ExprDisplayMode mode) const
{
    if (IsInherited())
        return (GetAncestorBurst()->GetRowStartLabel(row_idx, mode));
    else
        return (GetRow(row_idx)->GetStartLabel(mode));
}
//These functions are added for using in Titanium project
const Expr* EV_PatternBurst::GetRowStartLabelExpr(int row_idx) const
{
    if (IsInherited())
        return (GetAncestorBurst()->GetRowStartLabelExpr(row_idx));
    else
        return (GetRow(row_idx)->GetStartLabelExpr());
}

const Expr* EV_PatternBurst::GetRowEndLabelExpr(int row_idx) const
{
    if (IsInherited())
        return (GetAncestorBurst()->GetRowEndLabelExpr(row_idx));
    else
        return (GetRow(row_idx)->GetEndLabelExpr());
}
//
bool EV_PatternBurst::SetRowStartLabel(int row_idx, const char *value)
{
    bool rval = false;
    if (IsInherited())
        UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, "EV_PatternBurst::SetRowStartLabel() is illegal for inherited bursts", NULL, __FILE__, __LINE__);
    else
    {
        rval = GetRow(row_idx)->SetStartLabel(value);
        TR_DEBUG3 (PAT_SETUP, BIT_4, 0, "%s %s incrementing %s", GetName(), __PRETTY_FUNCTION__, "m_patternsTC");
        m_patternsTC++;
    }    
    return rval;
}
const char* EV_PatternBurst::GetRowEndLabel(int row_idx, ev_ExprDisplayMode mode) const
{
    if (IsInherited())
        return (GetAncestorBurst()->GetRowEndLabel(row_idx, mode));
    else
        return (GetRow(row_idx)->GetEndLabel(mode));
}
bool EV_PatternBurst::SetRowEndLabel(int row_idx, const char *value)
{
    bool rval = false;
    if (IsInherited())
        UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, "EV_PatternBurst::SetRowEndLabel() is illegal for inherited bursts", NULL, __FILE__, __LINE__);
    else
    {
        rval = GetRow(row_idx)->SetEndLabel(value);
        TR_DEBUG3 (PAT_SETUP, BIT_4, 0, "%s %s incrementing %s", GetName(), __PRETTY_FUNCTION__, "m_patternsTC");
        m_patternsTC++;
    }
    return rval;
}
const char* EV_PatternBurst::GetRowName(int row_idx) const
{
    if (IsInherited())
        return (GetAncestorBurst()->GetRowName(row_idx));
    else
        return (GetRow(row_idx)->GetName());
}
void EV_PatternBurst::SetRowName(int row_idx, const char *rowName)
{
    if (IsInherited())
        UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, "EV_PatternBurst::SetRowName() is illegal for inherited bursts", NULL, __FILE__, __LINE__);
    else
        GetRow(row_idx)->SetName(rowName);
}
const char* EV_PatternBurst::GetRowAction(int row_idx, ev_ExprDisplayMode mode) const
{
    if (IsInherited())
        return (GetAncestorBurst()->GetRowAction(row_idx, mode));
    else
    {
        if (m_isDirty)
            CheckForErrors();
        return (GetRow(row_idx)->GetAction(mode));
    }
}

const Expr* EV_PatternBurst::GetRowActionExpr(int row_idx) const
{
    if (IsInherited())
        return (GetAncestorBurst()->GetRowActionExpr(row_idx));
    else
    {
        return (GetRow(row_idx)->GetActionExpr());
    }
}

bool EV_PatternBurst::SetRowAction(int row_idx, const char *value)
{
    bool rval = false;
    if (IsInherited())
        UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, "EV_PatternBurst::SetRowAction() is illegal for inherited bursts", NULL, __FILE__, __LINE__);
    else
    {
        rval = GetRow(row_idx)->SetAction(value);
        CheckForErrors();
        // action could be changing to/from bypass, which modifies the pattern list.
        TR_DEBUG3 (PAT_SETUP, BIT_4, 0, "%s %s incrementing %s", GetName(), __PRETTY_FUNCTION__, "m_patternsTC");
        m_patternsTC++;
        m_syncRefsTC++; // reevaluate pattern syncRefs
    }
    return rval;
}

UTL::BURST_ACTION EV_PatternBurst::GetRowAction(int row_idx) const
{
    if (IsInherited())
        return (GetAncestorBurst()->GetRowAction(row_idx));
    else
    {
        if (m_isDirty)
            CheckForErrors();
        return (GetRow(row_idx)->GetAction());
    }
}

const char* EV_PatternBurst::GetRowTag(int row_idx) const
{
    if (IsInherited())
        return (GetAncestorBurst()->GetRowTag(row_idx));
    else
        return (GetRow(row_idx)->GetTag());
}

const char* EV_PatternBurst::GetRowExecutableTag(int row_idx) const
{
    if (IsInherited())
        return (GetAncestorBurst()->GetRowExecutableTag(row_idx));
    else
        return (GetRow(row_idx)->GetExecutableTag());
}

unsigned int EV_PatternBurst::GetRowStatusFlags(int row_idx) const
{
    if (IsInherited())
	return (GetAncestorBurst()->GetRowStatusFlags(row_idx));
    if (m_isDirty)
        CheckForErrors();
    return (GetRow(row_idx)->GetStatusFlags());
}

unsigned int EV_PatternBurst::GetRowToolStatusFlags(int row_idx) const // return status flags for tools
{
    if (IsInherited())
        return (GetAncestorBurst()->GetRowToolStatusFlags(row_idx));
    if (m_isDirty)
        CheckForErrors();
    return (GetRow(row_idx)->GetToolStatusFlags());
}

const char *EV_PatternBurst::GetRowToolStatusMessage(int row_idx) const // return status message for display in the tools
{
    if (IsInherited())
        return (GetAncestorBurst()->GetRowToolStatusMessage(row_idx));
    if (m_isDirty)
        CheckForErrors();
    return (GetRow(row_idx)->GetToolStatusMessage());
}

unsigned int EV_PatternBurst::GetStatusFlags() const
{
    if (IsInherited())
	return (GetAncestorBurst()->GetStatusFlags());
    if (m_isDirty)
	CheckForErrors();
    return (m_statusFlags);
}

bool EV_PatternBurst::UsesPattern(std::string patternName) const
{
    try
    {
        if (IsInherited())
            return (GetAncestorBurst()->UsesPattern(patternName));
        else
        {
            int numRows = GetNumRows();
            for (int row_idx = 0; row_idx < numRows; row_idx++)
            {
                const char *rowPatternName = GetRowPatternName(row_idx);
                if (rowPatternName && patternName == rowPatternName)
                    return true;
            }
        }
    }
    catch (...)
    {
    }        
    return false;
}

//
// return true if the burst uses the pattern passed in
bool EV_PatternBurst::UsesPattern(const BaseSymbol& obj) const
{
    try
    {
        if (IsInherited())
            return (GetAncestorBurst()->UsesPattern(obj));
        else
        {
            int numRows = GetNumRows();
            for (int row_idx = 0; row_idx < numRows; row_idx++)
            {
                const BaseSymbol *symb = GetRow(row_idx)->GetPattern();

                if (symb && symb->GetName() && (strcmp(symb->GetName(), obj.GetName()) == 0))
                    return (true);
            }
        }
    }
    catch (...)
    {
    }
    return (false);
}

const Expr* EV_PatternBurst::GetNumberOfRowsExpr() const
{
    if (IsInherited())
        return (GetAncestorBurst()->GetNumberOfRowsExpr());
    else
        return (m_numberOfRows.dref());
}

Expr* EV_PatternBurst::GetNumberOfRowsExpr()
{
    Expr *rval = NULL;
    if (IsInherited())
        UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, "EV_PatternBurst::GetNumberOfRowsExpr() is illegal for inherited bursts", NULL, __FILE__, __LINE__);
    else
        rval = m_numberOfRows.dref();
    return (rval);
}

const char* EV_PatternBurst::GetNumberOfRows(ev_ExprDisplayMode mode) const
{
    if (IsInherited())
        return (GetAncestorBurst()->GetNumberOfRows(mode));
    else
    {
        const Expr* ee = GetNumberOfRowsExpr();
        return (ee ? ee->DisplayCell(mode) : "");
    }
}

void EV_PatternBurst::UpdateNumberOfRows()
{
    if (!IsInherited() && !m_numberOfRows.IsNull())
    {
        m_executableRowMap.Zap();
        m_loaderRowMap.Zap();
        int num_rows = GetNumRows();
        int executableRow = 0;
        int loaderRow = 0;
        for (int row_idx = 0; row_idx < num_rows; row_idx++)
        {
            UTL::BURST_ACTION action = GetRowAction(row_idx);
            // skip bypass and reference rows
            if (action != UTL::ACTION_REFERENCE && action != UTL::ACTION_NOACTION &&  action != UTL::ACTION_ERROR)
            {
                GetRow(row_idx)->SetRowNumber(row_idx, executableRow);
                m_executableRowMap[executableRow++] = row_idx;
            }
            else
                GetRow(row_idx)->SetRowNumber(row_idx, -1);

            // skip bypass rows
            if (action != UTL::ACTION_NOACTION)
                m_loaderRowMap[loaderRow++] = row_idx;
        }
        ostringstream buf; 
        buf << executableRow;
        Expr* ee = GetNumberOfRowsExpr();
        if (ee)
            ee->Change(buf.str().c_str());
    }
}

const Expr* EV_PatternBurst::GetSingleRowExecutionExpr() const
{
    return (m_singleRowExecution.dref());
}

Expr* EV_PatternBurst::GetSingleRowExecutionExpr()
{
    Expr *rval = NULL;
    rval = m_singleRowExecution.dref();
    return (rval);
}

const char* EV_PatternBurst::GetSingleRowExecution(ev_ExprDisplayMode mode) const
{
    const Expr* ee = GetSingleRowExecutionExpr();
    return (ee ? ee->DisplayCell(mode) : "");
}

void EV_PatternBurst::SetSingleRowExecution(const char *value)
{
    if (IsInherited())
        UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, "EV_PatternBurst::SetSingleRowExecution () is illegal for inherited bursts", NULL, __FILE__, __LINE__);
    else if (!m_singleRowExecution.IsNull() && value)
        m_singleRowExecution->Change(value);
}

const Expr* EV_PatternBurst::GetStopCountExpr() const
{
    return (m_stopCount.dref());
}

Expr* EV_PatternBurst::GetStopCountExpr()
{
    Expr *rval = NULL;
    rval = m_stopCount.dref();
    return (rval);
}

const char* EV_PatternBurst::GetStopCount(ev_ExprDisplayMode mode) const
{
    const Expr* ee = GetStopCountExpr();
    return (ee ? ee->DisplayCell(mode) : "");
}

void EV_PatternBurst::SetStopCount(const char *value)
{
    if (IsInherited())
        UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, "EV_PatternBurst::SetStopCount () is illegal for inherited bursts", NULL, __FILE__, __LINE__);
    else if (!m_stopCount.IsNull() && value)
        m_stopCount->Change(value);
}

const Expr* EV_PatternBurst::GetIgnoreCountExpr() const
{
    return (m_ignoreCount.dref());
}

Expr* EV_PatternBurst::GetIgnoreCountExpr()
{
    Expr *rval = NULL;
    rval = m_ignoreCount.dref();
    return (rval);
}

const char* EV_PatternBurst::GetIgnoreCount(ev_ExprDisplayMode mode) const
{
    const Expr* ee = GetIgnoreCountExpr();
    return (ee ? ee->DisplayCell(mode): "");
}

void EV_PatternBurst::SetIgnoreCount(const char *value)
{
    if (IsInherited())
        UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, "EV_PatternBurst::SetIgnoreCount () is illegal for inherited bursts", NULL, __FILE__, __LINE__);
    else if (!m_ignoreCount.IsNull() && value)
        m_ignoreCount->Change(value);
}

bool EV_PatternBurst::GetHardwareMultisiteFlag() const
{
    if (IsInherited())
        return GetAncestorBurst()->GetHardwareMultisiteFlag();
    else
        return ((m_statusFlags & UTL_PB_HAS_PER_SITE_EXECUTE) ? true : false);
}

void EV_PatternBurst::EvaluateHardwareMultisiteFlag()
{
    if (IsInherited())
        return;

    const EVO_PatSetup *patSetup = GetParent();
    if (!patSetup)
        return;

    m_statusFlags = m_statusFlags & ~(UTL_PB_HAS_PER_SITE_EXECUTE);

    // set if any row pattern's flag is set in pattern list
    int numRows = GetNumRows();
    for (int idx = 0; idx < numRows; ++idx) {
        const BaseSymbol *pat = GetRowPattern(idx);
        if (pat) {
            int row = patSetup->FindPatternListRowObject(pat);
            if (row >= 0 && patSetup->GetHardwareMultisiteFlag(row)) {
                m_statusFlags |= (UTL_PB_HAS_PER_SITE_EXECUTE);
                return;
            }
        }
    }
}

//
// Initialize the named expressions. If they are already created, just update the names
void EV_PatternBurst::CreateNamedExprs()
{
    const EVO_PatSetup *patSetup = GetParent();
    string burstName;
    const char *burstNamePtr = GetName();
    if (burstNamePtr)
        burstName = burstNamePtr;
    else
        return;

    const SharedString *burstNameSS = EV_CURTP->GetSharedStringTable().Submit(EV_PAT_SETUP, burstName.c_str());
    const SharedString *numRowSS = EV_CURTP->GetSharedStringTable().Submit(EV_PAT_SETUP, "ExecutableRows");
    const SharedString *rowSS = EV_CURTP->GetSharedStringTable().Submit(EV_PAT_SETUP, "SingleRowExecution");
    const SharedString *stopCountSS = EV_CURTP->GetSharedStringTable().Submit(EV_PAT_SETUP, "StopCount");
    const SharedString *ignoreCountSS = EV_CURTP->GetSharedStringTable().Submit(EV_PAT_SETUP, "IgnoreCount");

    if (IsInherited() == false)			// NumRows expression not needed on inherited Bursts.
    {
        if (m_numberOfRows.IsNull())
        {
            m_numberOfRows = new(BASE_SHARED_SHMINFO) Expr(*patSetup, burstNameSS, numRowSS);
            if (m_numberOfRows.IsNull())
                throw runtime_error("EV_PatternBurst::CreateNamedExprs() creation of m_numberOfRows failed");
        } else
        {
            m_numberOfRows->RemoveLastAlias();
            m_numberOfRows->SetAlias(burstNameSS, numRowSS);
        }
    }

    if (m_singleRowExecution.IsNull())
    {
        m_singleRowExecution = new(BASE_SHARED_SHMINFO) Expr(*patSetup, burstNameSS, rowSS);
        if (m_singleRowExecution.IsNull())
            throw runtime_error("EV_PatternBurst::CreateNamedExprs() creation of m_singleRowExecution failed");
    } else
    {
        m_singleRowExecution->RemoveLastAlias();
        m_singleRowExecution->SetAlias(burstNameSS, rowSS);
    }
    if (m_stopCount.IsNull())
    {
        m_stopCount = new(BASE_SHARED_SHMINFO) Expr(*patSetup, burstNameSS, stopCountSS);
        if (m_stopCount.IsNull())
            throw runtime_error("EV_PatternBurst::CreateNamedExprs() creation of m_stopCount failed");
    } else
    {
        m_stopCount->RemoveLastAlias();
        m_stopCount->SetAlias(burstNameSS, stopCountSS);
    }
    if (m_ignoreCount.IsNull())
    {
        m_ignoreCount = new(BASE_SHARED_SHMINFO) Expr(*patSetup, burstNameSS, ignoreCountSS);
        if (m_ignoreCount.IsNull())
            throw runtime_error("EV_PatternBurst::CreateNamedExprs() creation of m_ignoreCount failed");
    } else
    {
        m_ignoreCount->RemoveLastAlias();
        m_ignoreCount->SetAlias(burstNameSS, ignoreCountSS);
    }
}

void EV_PatternBurst::
UpdateRowStatus(EVO_TIPattern *tipat, bool syncRefs)
{
    if (tipat && UsesPattern(*tipat))
    {
        m_loaderDirty = true;
        IncrementTransactionCount();
        if (syncRefs)
            m_syncRefsTC++;
    }
}

// *****************************************************************************

unsigned int EV_PatternBurst::GetTransactionCount() const
{
    return (m_transactionCount);
}

void EV_PatternBurst::IncrementTransactionCount()
{
    m_transactionCount++;
}

// *****************************************************************************

void EV_PatternBurst::SetDirty() const
{
    if (m_isDirty == false)
    {
        ((EV_PatternBurst *)this)->m_isDirty = true;
        ((EV_PatternBurst *)this)->m_transactionCount++;
    }
}
// *****************************************************************************

bool EV_PatternBurst::CheckForErrors() const
{
    EV_PatternBurst *nc_ptr = (EV_PatternBurst *)this;          // need this to work with const methods
    if (IsInherited()) {
        const EV_PatternBurst *sburst = GetAncestorBurst();
	if (sburst != NULL) {
             nc_ptr->m_statusFlags = sburst -> GetStatusFlags();
             nc_ptr->m_noErrors = sburst->m_noErrors;
             return (m_noErrors ? false : true);
	}
    }
    int nrows = m_rows.GetSize();
    nc_ptr->m_noErrors = true;
    bool left = true;
    bool haveRef = false;
    int first_right = -1, last_left = -1;;
    for (int ii = 0; ii < nrows; ii++)
    {
        EV_PatternBurstRow *row_ptr = nc_ptr->m_rows[ii].dref();
        if (row_ptr != NULL)
        {
            ostringstream status_message;
            Expr *row_action = row_ptr->GetActionExpr();
            int action = (row_action != NULL) ? row_action->GetIntValue() : UTL::ACTION_NOACTION;
            unsigned int flags = UTL_PB_ROW_VIRGIN;
            unsigned int tool_flags = EV_PBR_Virgin;
            if (action != UTL::ACTION_NOACTION)
            {
                const BaseSymbol *row_pat = row_ptr->GetPattern();
                if (row_pat != NULL) {
		    if (row_pat -> GetType() != EV_TI_PATTERN)		// these can be EV_NULL_SYMBOL placeholders
			row_pat = NULL;
		    else
                    	flags |= UTL_PB_ROW_HAS_PATTERN;
		}
                switch (action)
                {
                case UTL::ACTION_ENTER_EXIT:
                    {
                        const Expr *row_start = row_ptr->GetStartLabelExpr();
                        if (row_start != NULL)
                        {
                            EV_Plid plid = row_start->GetPlid();
                            if (plid.Valid() && plid.IsGlobalLabel(0))
                            {
                                flags |= UTL_PB_ROW_HAS_ENTRY_LABEL;
                            }
                            else
                            {
                                // empty string or string of all spaces is not an error
                                const char *expr_str = row_start->GetString();
                                string exprS = (expr_str) ? expr_str : "";
                                if (exprS.find_first_not_of(' ') != string::npos)
                                {
                                    action = UTL::ACTION_ERROR;
                                    if (!plid.Valid())
                                        status_message << ((tool_flags != EV_PBR_Virgin) ? ", " : "") 
                                                       << "Invalid start label expression.";
                                    else
                                        status_message << ((tool_flags != EV_PBR_Virgin) ? ", " : "") 
                                                       << "Start label must be a global label.";
                                    tool_flags |= EV_PBR_StartLabelErr;
                                }
                            }
                        }
                        const Expr *row_end = row_ptr->GetEndLabelExpr();
                        EV_Plid plid = row_end->GetPlid();
                        if (plid.Valid() && plid.IsGlobalLabel(0))
                        {
                            flags |= UTL_PB_ROW_HAS_EXIT_LABEL;
                        }
                        else
                        {
                            // empty string or string of all spaces is not an error
                            const char *expr_str = row_end->GetString();
                            string exprS = (expr_str) ? expr_str : "";
                            if (exprS.find_first_not_of(' ') != string::npos)
                            {
                                action = UTL::ACTION_ERROR;
                                if (!plid.Valid())
                                    status_message << ((tool_flags != EV_PBR_Virgin) ? ", " : "") 
                                                   << "Invalid end label expression.";
                                else
                                    status_message << ((tool_flags != EV_PBR_Virgin) ? ", " : "") 
                                                   << "End label must be a global label.";
                                tool_flags |= EV_PBR_EndLabelErr;
                            }
                        }
                        if (haveRef)
                        {
                            action = UTL::ACTION_ERROR;
                            status_message << ((tool_flags != EV_PBR_Virgin) ? ", " : "") << "An Execute action cannot follow a reference action.";
                            tool_flags |= EV_PBR_ActionErr;
                        }
                        // EnterExit is valid when at left but if already right is considered an error
                        // Pattern must be valid.
                        if (row_pat == NULL)
                        {
                            action = UTL::ACTION_ERROR;
                            status_message << ((tool_flags != EV_PBR_Virgin) ? ", " : "") << "Action resolves to Execute but Pattern is not valid.";
                            tool_flags |= EV_PBR_PatErr;
                        }
                        // First execute is mapped to ENTER, the rest are continue. When we finish, the last
                        // one will be remapped to exit.
                        if (first_right < 0)
                        {
                            first_right = ii;
			    if(action != UTL::ACTION_ERROR) {
				action = UTL::ACTION_ENTER;
			    }
                        }
                        else {
			    if(action != UTL::ACTION_ERROR) {
				action = UTL::ACTION_CONTINUE;
			    }
			}
                        last_left = ii;
                    }
                    break;
                case UTL::ACTION_REFERENCE:
                    {
                        haveRef = true;
                        // Reference is valid only when at left (can't be placed in line with Pattern execution actions).
                        // Pattern must be valid and there should not be a Start or End label.
                        if (row_pat == NULL)
                        {
                            action = UTL::ACTION_ERROR;
                            status_message << ((tool_flags != EV_PBR_Virgin) ? ", " : "") << "Action resolves to Ref but Pattern is not valid.";
                            tool_flags |= EV_PBR_PatErr;
                        }
                        tool_flags |= EV_PBR_StartLabelReadOnly;
                        tool_flags |= EV_PBR_EndLabelReadOnly;
                    }
                    break;
                default:        // NoAction by user was processed above
                    action = UTL::ACTION_ERROR;
                    break;
                }
            }

            tool_flags |= EV_PBR_ExecuteRowReadOnly;

            switch(action) {
                case UTL::ACTION_ERROR:
                    {
                        nc_ptr->m_noErrors = false;
                        flags = UTL_PB_ROW_HAS_ERROR;
                    }
                    break;
                case UTL::ACTION_NOACTION:
                    flags = UTL_PB_ROW_BYPASSED;
                    break;
                case UTL::ACTION_ENTER:
                    flags |= UTL_PB_ROW_START_LAUNCH;
                    break;
                case UTL::ACTION_EXIT:
                    flags |= UTL_PB_ROW_END_LAUNCH;
                    break;
                case UTL::ACTION_ENTER_EXIT:
                    flags |= UTL_PB_ROW_START_LAUNCH;
                    flags |= UTL_PB_ROW_END_LAUNCH;
                    break;
                case UTL::ACTION_CONTINUE:
                    flags |= UTL_PB_ROW_CONTIG_ROW;
                    break;
                case UTL::ACTION_REFERENCE:
                    flags |= UTL_PB_ROW_HAS_REF_PATTERN;
                    break;
	        default:
                    break;
            }
            row_ptr->m_action = (UTL::BURST_ACTION)action;
            row_ptr->m_statusFlags = flags;
            row_ptr->m_toolStatusFlags = tool_flags;
            row_ptr->m_toolStatusMessage.strcpy(status_message.str().c_str(), BASE_SHARED_SHMINFO);
        }
    }
    // Change the last execute row from a continue to an exit
    if (last_left >= 0 && last_left <= nc_ptr->m_rows.LargestDefined())
    {
        EV_PatternBurstRow *row_ptr = nc_ptr->m_rows[last_left].dref();
        if (row_ptr != NULL)
        {
            // if there was only one execute row, make it enter_exit. if more than one, make the last one exit
            row_ptr->m_action = (last_left == first_right) ? UTL::ACTION_ENTER_EXIT : UTL::ACTION_EXIT;
            row_ptr->m_statusFlags |= UTL_PB_ROW_END_LAUNCH;
            // if we just changed the only contig row to an end row, clear the contig flag
            if ((last_left - first_right) == 1)
                row_ptr->m_statusFlags &= ~UTL_PB_ROW_CONTIG_ROW;
        }
    }
    // Reset the status flag, before updating (preserve flags like PER_SITE which are not updated here)
    nc_ptr->m_statusFlags &= ~(UTL_PB_HAS_NO_ERRORS | UTL_PB_HAS_RESOLVE_ERROR | UTL_PB_HAS_ENTRY_LABEL | UTL_PB_HAS_EXIT_LABEL);
    nc_ptr->m_isDirty = false;  // set the dirty flag false or else UpdateNumberOfRows will recurse into this function
    nc_ptr->UpdateNumberOfRows();
    if (m_noErrors)
    {
        nc_ptr->m_statusFlags |= UTL_PB_HAS_NO_ERRORS;
        if (first_right >= 0)
        {
            EV_PatternBurstRow *row_ptr = nc_ptr->m_rows[first_right].dref();
            if ((row_ptr != NULL) && (row_ptr->m_statusFlags & UTL_PB_ROW_HAS_ENTRY_LABEL))
                nc_ptr->m_statusFlags |= UTL_PB_HAS_ENTRY_LABEL;
        }
        if (last_left >= 0)
        {
            EV_PatternBurstRow *row_ptr = nc_ptr->m_rows[last_left].dref();
            if ((row_ptr != NULL) && (row_ptr->m_statusFlags & UTL_PB_ROW_HAS_EXIT_LABEL))
                nc_ptr->m_statusFlags |= UTL_PB_HAS_EXIT_LABEL;
        }
    } else {
        nc_ptr->m_statusFlags |= UTL_PB_HAS_RESOLVE_ERROR;
        nc_ptr->m_isDirty = true; // failed, set dirty to true
    }
    return (m_noErrors ? false : true);
}

