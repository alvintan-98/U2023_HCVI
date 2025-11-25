////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2012
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include <sstream>
#include "PatSetup.hxx"
#include "UNO_WaveformTable.h"
#include "UnisonInclude.h"
#include "vector"
#include "UTLErrorHandlerSA.hxx"
#include "mtplib/ev_iostream.hxx"
#include "include/UTLErrorHandlerEnum.hxx"
#include "include/statement_id.h"
#include "UnisonErrors.h"

// DevelopmentTool (for SendChangedEvent)
#include "EventsAPI.h"

extern bool LtxSoftwareUnitTest;

//------------------------------------------------------------------------------
namespace {
    bool extractSubDigit(const char *name, const char *prefix, bool useSep, int &subDigit) {
        int prefixLen = (prefix ? strlen(prefix) : 0);
        if (name && *name && prefixLen > 0 && (strncmp(name, prefix, prefixLen) == 0)) {
            if (useSep) ++prefixLen; // Skip '_' seperator.
            if (strlen(name) > prefixLen && isdigit(name[prefixLen])) {
                subDigit = atoi(name + prefixLen);
                return true;
            }
        }

        return false;
    }

    inline EV_Pgid getPgid(const Expr *expr) {
        return (expr ? EV_Pgid(expr->GetPgid()) : EV_Pgid::NIL);
    }

    inline void addAncestor(BaseSymbol *obj, const UNO_WaveformTable *parent) {
        if (obj) {
            obj->AddAncestor(parent);
	}
    }

    inline bool sameType(UNO_WaveformRow::WS_Component wtype, evWaveformFormatType etype) {
        return (wtype == UNO_WaveformRow::WSC_DRV && etype == evwft_DriveFormat ||
                wtype == UNO_WaveformRow::WSC_CMP && etype == evwft_CompareFormat);
    }

    inline BaseSymbol *findObj(const char *str, ev_type type) {
        return (str ? TR_FindSymbol(str, type) : 0);
    }

    inline UNO_WaveformTable *findWaveformTableObj(const char *str) {
        return static_cast<UNO_WaveformTable *>(findObj(str, EV_UWAVEFORM_TABLE));
    }

    const char *getClockName(Clocking::Clock type) {
        switch (type) {
            case Clocking::T0: return "T0";
            case Clocking::C0: return "C0";
            case Clocking::C1: return "C1";
            case Clocking::C2: return "C2";
            case Clocking::C3: return "C3";
            default: break;
        }

        return "NoClock";
    }
}


//------------------------------------------------------------------------------
// WaveformData Class
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
WaveformData::WaveformData() : _drvExpr(BASE_SHARED_SHMINFO),
                               _cmpExpr(BASE_SHARED_SHMINFO),
                               _numDrv(0),
                               _numCmp(0),
                               _T0(0),
                               _Cn(0)
{
    memset(_drvEvent, (char)UTL_FIRST_STATE, sizeof(_drvEvent));
    memset(_cmpEvent, (char)UTL_FIRST_STATE, sizeof(_cmpEvent));
}

//------------------------------------------------------------------------------
WaveformData::~WaveformData()
{
    Zap();
}

//------------------------------------------------------------------------------
void WaveformData::Zap()
{
    _drvExpr.Zap();
    _cmpExpr.Zap();
    memset(_drvEvent, (char)UTL_FIRST_STATE, sizeof(_drvEvent));
    memset(_cmpEvent, (char)UTL_FIRST_STATE, sizeof(_cmpEvent));
    _numDrv = 0;
    _numCmp = 0;
    _T0     = 0;
    _Cn     = 0;
    SetT0(0);
}

//------------------------------------------------------------------------------
void WaveformData::SetDrive(int index, UTL_StateType state, const Expr *ee)
{
    if (index >= 0 && index < WF_MAX_EDGE_LIMIT) {
        _drvEvent[index] = state;
        _drvExpr[index]  = ee;
        if (_numDrv <= index) 
            _numDrv = index + 1;
    }
}

//------------------------------------------------------------------------------
void WaveformData::SetCompare(int index, UTL_StateType state, const Expr *ee)
{
    if (index >= 0 && index < WF_MAX_EDGE_LIMIT) {
        _cmpEvent[index] = state;
        _cmpExpr[index]  = ee;
        if (_numCmp <= index) 
            _numCmp = index + 1;
    }
}

//------------------------------------------------------------------------------
const char *WaveformData::GetDriveTiming(int index, ev_ExprDisplayMode mode) const
{
    if (index >= 0 && index < _numDrv) {
        Expr *expr = _drvExpr[index].dref();
        if (expr)
            return expr->DisplayCell(mode);
    }
    return 0;
}

//------------------------------------------------------------------------------
const char *WaveformData::GetCompareTiming(int index, ev_ExprDisplayMode mode) const
{
    if (index >= 0 && index < _numCmp) {
        Expr *expr = _cmpExpr[index].dref();
        if (expr)
            return expr->DisplayCell(mode);
    }
    return 0;
}

//------------------------------------------------------------------------------
UTL_StateType WaveformData::GetDriveEvent(int index) const
{
    return (index >= 0 && index < _numDrv ? _drvEvent[index] : UTL_FIRST_STATE);
}

//------------------------------------------------------------------------------
UTL_StateType WaveformData::GetCompareEvent(int index) const
{
    return (index >= 0 && index < _numCmp ? _cmpEvent[index] : UTL_FIRST_STATE);
}

//------------------------------------------------------------------------------
void WaveformData::SetT0(const Expr *expr)
{
    _T0 = expr;
}

//------------------------------------------------------------------------------
void WaveformData::SetCn(const Expr *expr)
{
    _Cn = expr;
}

//------------------------------------------------------------------------------
const char *WaveformData::GetT0(ev_ExprDisplayMode mode) const
{
    return (_T0 ? _T0->DisplayCell(mode) : 0);
}

//------------------------------------------------------------------------------
const char *WaveformData::GetCn(ev_ExprDisplayMode mode) const
{
    return (_Cn ? _Cn->DisplayCell(mode) : 0);
}

//------------------------------------------------------------------------------
double WaveformData::GetDriveValue(int index, ev_SiteNumber sn) const
{
    if (index >= 0 && index < _numDrv) {
        Expr *expr = _drvExpr[index].dref();
        if (expr)
            return expr->GetValue(sn);
    }
    return TR_NO_FLOAT;
}

//------------------------------------------------------------------------------
double WaveformData::GetCompareValue(int index, ev_SiteNumber sn) const
{
    if (index >= 0 && index < _numCmp) {
        Expr *expr = _cmpExpr[index].dref();
        if (expr)
            return expr->GetValue(sn);
    }
    return TR_NO_FLOAT;
}

//------------------------------------------------------------------------------
double WaveformData::GetT0Value(ev_SiteNumber sn) const
{
    return (_T0 ? _T0->GetValue(sn) : TR_NO_FLOAT);
}

//------------------------------------------------------------------------------
double WaveformData::GetCnValue(ev_SiteNumber sn) const
{
    return (_Cn ? _Cn->GetValue(sn) : TR_NO_FLOAT);
}

//------------------------------------------------------------------------------
void WaveformData::DebugDump(FILE *file) const
{
    fprintf (file, "\nNumDrv: %d, NumCmp: %d\n", _numDrv, _numCmp);

    for (int idx = 0; idx < _numDrv; ++idx) {
        UTL_StateType state = _drvEvent[idx];
        const Expr   *ee    = _drvExpr[idx].dref();
        fprintf(file, "Drv[%d]: State = %s, Edge = %s\n", idx,
                EV_NS(UTL_StateName(state)), (ee ? EV_NS(ee->Id()) : "Null"));
    }

    for (int idx = 0; idx < _numCmp; ++idx) {
        UTL_StateType state = _cmpEvent[idx];
        const Expr   *ee    = _cmpExpr[idx].dref();
        fprintf(file, "Cmp[%d]: State = %s, Edge = %s\n", idx,
                EV_NS(UTL_StateName(state)), (ee ? EV_NS(ee->Id()) : "Null"));
    }

    if (_T0)
        fprintf(file, "T0: %s\n", EV_NS(_T0->Id()));

    if (_Cn) 
        fprintf(file, "Cn: %s\n", EV_NS(_Cn->Id()));
}


//------------------------------------------------------------------------------
// UNO_WaveformTable Class
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
UNO_WaveformTable::UNO_WaveformTable()
    : BaseSymbol(EV_UWAVEFORM_TABLE),
      _uid(-1),
      _stat(NoFlag),
      _maxNumEvents(0),
      _rowNameTagId(0),
      _rowArray(BASE_SHARED_SHMINFO, 8),
      _rowLookup(BASE_SHARED_SHMINFO, 0, 16, 0, 8, 0), 
      _clockArray(BASE_SHARED_SHMINFO),
      _aliasMaps(BASE_SHARED_SHMINFO),
      _formatSets(BASE_SHARED_SHMINFO),
      _validateDfltFormatSet(true)
{
    _uid = EV_CURTP->AllocateWaveformTableId(*this);
    _t0Period = new(BASE_SHARED_SHMINFO) PeriodInfo(*this, Clocking::T0);
}

//------------------------------------------------------------------------------
UNO_WaveformTable::UNO_WaveformTable(const char* name)
    : BaseSymbol(name, EV_UWAVEFORM_TABLE),
      _uid(-1),
      _stat(NoFlag),
      _maxNumEvents(0),
      _rowNameTagId(0),
      _rowArray(BASE_SHARED_SHMINFO, 8),
      _rowLookup(BASE_SHARED_SHMINFO, 0, 16, 0, 8, 0), 
      _clockArray(BASE_SHARED_SHMINFO),
      _aliasMaps(BASE_SHARED_SHMINFO),
      _formatSets(BASE_SHARED_SHMINFO),
      _validateDfltFormatSet(true)
{
    _uid = EV_CURTP->AllocateWaveformTableId(*this);
    _t0Period = new(BASE_SHARED_SHMINFO) PeriodInfo(*this, Clocking::T0);
}

//------------------------------------------------------------------------------
UNO_WaveformTable::UNO_WaveformTable(const char* name, const EVO_PatSetup *patSetup)
    : BaseSymbol(name, EV_UWAVEFORM_TABLE),
      _uid(-1),
      _stat(NoFlag),
      _maxNumEvents(0),
      _rowNameTagId(0),
      _rowArray(BASE_SHARED_SHMINFO, 8),
      _rowLookup(BASE_SHARED_SHMINFO, 0, 16, 0, 8, 0), 
      _clockArray(BASE_SHARED_SHMINFO),
      _aliasMaps(BASE_SHARED_SHMINFO),
      _formatSets(BASE_SHARED_SHMINFO),
      _validateDfltFormatSet(true)
{
    _uid = EV_CURTP->AllocateWaveformTableId(*this);
    _t0Period = new(BASE_SHARED_SHMINFO) PeriodInfo(*this, Clocking::T0);

    // to copy FormatSet & AliasMap from PatSetup when created from tool

    EVO_PatSetup *psetup = const_cast<EVO_PatSetup *>(patSetup);
    if (!psetup)
        return;

    // get AliasMap from psetup
    const UNO_AliasMap *aliasMap = psetup->GetDefaultAliasMap();
    if (aliasMap)
        SetDefaultAliasMap(const_cast<UNO_AliasMap *>(aliasMap), false);
}

//------------------------------------------------------------------------------
UNO_WaveformTable::UNO_WaveformTable(const UNO_WaveformTable &rhs)
    : BaseSymbol(EV_UWAVEFORM_TABLE),
      _uid(-1),
      _stat(NoFlag),
      _maxNumEvents(rhs._maxNumEvents),
      _rowNameTagId(rhs._rowNameTagId),
      _rowArray(BASE_SHARED_SHMINFO, rhs.GetNumRows()),
      _rowLookup(rhs._rowLookup, BASE_SHARED_SHMINFO),
      _clockArray(BASE_SHARED_SHMINFO, rhs.GetNumClocks()),
      _defaultAliasMap(rhs._defaultAliasMap),
      _defaultFormatSet(rhs._defaultFormatSet),
      _aliasMaps(BASE_SHARED_SHMINFO, 1, rhs.GetNumAliasMaps()),
      _formatSets(BASE_SHARED_SHMINFO, 1, rhs.GetNumFormatSets()),
      _validateDfltFormatSet(rhs._validateDfltFormatSet)
{
    _uid = EV_CURTP->AllocateWaveformTableId(*this);
    _t0Period = new(BASE_SHARED_SHMINFO) PeriodInfo(*this, *rhs._t0Period.dref());

    int num = rhs.GetNumClocks();
    for (int idx = 0; idx < num; ++idx)
        _clockArray[idx] = new(BASE_SHARED_SHMINFO) PeriodInfo(*this, *rhs._clockArray[idx].dref());

    int numRows = rhs.GetNumRows();
    for (int idx = 0; idx < numRows; ++idx) {
        const UNO_WaveformRow *row = rhs.GetRawRow(idx);
        if (row)
            _rowArray[idx] = new(BASE_SHARED_SHMINFO) UNO_WaveformRow(*this, *row);
    }

    addAncestor(GetDefaultAliasMap(), this);
    addAncestor(GetDefaultFormatSet(), this);

    int numAliasMaps = rhs.GetNumAliasMaps();
    for (int idx = 0; idx < numAliasMaps; ++idx) {
        const WaveformObjAndPins *info = rhs._aliasMaps[idx].dref();
        if (info)
            _aliasMaps[idx] = new(BASE_SHARED_SHMINFO) WaveformObjAndPins(*this, *info);
    }

    int numFormatSets = rhs.GetNumFormatSets();
    for (int idx = 0; idx < numFormatSets; ++idx) {
        const WaveformObjAndPins *info = rhs._formatSets[idx].dref();
        if (info)
            _formatSets[idx] = new(BASE_SHARED_SHMINFO) WaveformObjAndPins(*this, *info);
    }

    // copy and recalculate if user privacy is inherit
    CopyPrivacyFields(&rhs, true);

}

//------------------------------------------------------------------------------
UNO_WaveformTable::~UNO_WaveformTable()
{
    EV_CURTP->DeallocateWaveformTableId(_uid);
    _uid = -1;

    zapRow(-1);

    delete _t0Period.dref();
    for (int i(0), size(_clockArray.LargestDefined() + 1); i < size; ++i)
        delete _clockArray[i].dref();
    _clockArray.Zap();

    if (!_defaultAliasMap.IsNull())
        _defaultAliasMap->DelAncestor(this);
    if (!_defaultFormatSet.IsNull())
        _defaultFormatSet->DelAncestor(this);

    int numAliasMaps = GetNumAliasMaps();
    for (int idx = 0; idx < numAliasMaps; ++idx)
        delete _aliasMaps[idx].dref();
    _aliasMaps.Zap();

    int numFormatSets = GetNumFormatSets();
    for (int idx = 0; idx < numFormatSets; ++idx)
        delete _formatSets[idx].dref();
    _formatSets.Zap();
}

//------------------------------------------------------------------------------
// PURPOSE: If obj is being removed/overlay, need to modify the member data
void UNO_WaveformTable::SetAncChange__vtl(BaseStatusObj    *obj,
                                          const EVO_Status &status,
                                          EVO_StatusData   *data)
{
    // if deleted or overlaid
    if (status.IsChangeBitSet(EVO_Status::DeletedSubObj) ||
        status.IsChangeBitSet(EVO_Status::ChangedSubObj)) {
        // When doing a destruct (not overlay), obj is the object being deleted.
        // However, for overlay, obj is a_NullSymbol replacing old object.
        const BaseSymbol *oldobj = (const BaseSymbol*)obj;
        const BaseSymbol *newobj = 0;
        if (data && data->GetType() == EVO_StatusData::SubObjChange) {
            EVO_SubObjChangeData *sData = (EVO_SubObjChangeData*)data;
            oldobj = sData->GetOldSymbol();
            newobj = sData->GetNewSymbol();
        }

        if (oldobj) {
            ev_type type = oldobj->GetType();
            if (type == EV_NULL_SYMBOL)
                type = ((EVO_NullSymbol *)oldobj)->GetOldType();

            switch (type) {
                case EV_ALIAS_MAP : updateAliasMapObj(oldobj, newobj);  break;
                case EV_FORMAT_SET: updateFormatSetObj(oldobj, newobj); break;
                default: break;
            }
        }
    }
}

//------------------------------------------------------------------------------
void UNO_WaveformTable::SetChange__vtl(const EVO_Status &status)
{
    EVO_Status temp(EVO_Status::ChangeEnum(EVO_Status::ChangedExpr | EVO_Status::ChangedExprEquation));
    if ((Expr::GetProcessType() == EXPR_PROC_UI) && (status.IsChangeBitSet(temp))) {
        TimeSetStatusData ts_status_data;
        int NumAncs = BaseStatusObj::NumAncestors();
        if (NumAncs > 4) {
            // get a list of the unique ancestors
            PointerKeeper<BaseStatusObj> keeper(PointerKeeper<BaseStatusObj>::NO_DELETE);
            int ii;
            for (ii = 0; ii < NumAncs; ii++) {
                BaseStatusObj *anc = BaseStatusObj::GetAncestor(ii);
                if ((anc != NULL) && (anc -> GetType() == EV_PAT_SETUP))
                    keeper.add_pointer_address(anc);
            }
            NumAncs = keeper.get_last() + 1;   // unique ancestors
            for (ii = 0; ii < NumAncs; ii++) {
                BaseStatusObj *anc = keeper.get_pointer_address(ii);
                anc -> SetAncChange(this, status, &ts_status_data);
            }
        }
        else {
            for (int ii = 0; ii < NumAncs; ii++) {
                BaseStatusObj *anc = BaseStatusObj::GetAncestor(ii);
                if ((anc != NULL) && (anc -> GetType() == EV_PAT_SETUP))
                    anc -> SetAncChange(this, status, &ts_status_data);
            }
        }
    }
    else
        BaseStatusObj::SetChange__vtl(status);
}

//------------------------------------------------------------------------------
void UNO_WaveformTable::updateAliasMapObj(const BaseSymbol *oldObj, const BaseSymbol *newObj)
{
    // remove alias chars belonged to the deleted AliasMap
    if (!newObj) {
        int numRows = GetNumMainRows();
        for (int main = 0; main < numRows; ++main) {
            UNO_WaveformRow *row = getWaveformRow(main);
            if (row && row->GetAliasMap() == oldObj)
                row->SetAliasChars(0); // clear
        }
    }

    bool found = false;
    bool dflt  = false;
    if (oldObj == GetDefaultAliasMap()) {
        found = true;
        if (newObj)
            _defaultAliasMap = static_cast<const UNO_AliasMap *>(newObj);
        else {
            dflt = true;
            SetDefaultAliasMap(0, false);
        }
    }

    for (int idx = GetNumAliasMaps() - 1; idx >= 0; --idx) {
        if (oldObj == GetAliasMap(idx)) {
            found = true;
            if (newObj)
                _aliasMaps[idx]->SetObject(newObj);
            else
                DeleteAliasMap(idx, false);
        }
    }

    if (found && !newObj) { // deleted
	if (!EV_CURTP->GetSymbolTable().IsInsideTableDestroy()) {
	    if (dflt)
		validateDfltAliasMap();
	    validateAliasMap();
	}
    }
}

//------------------------------------------------------------------------------
void UNO_WaveformTable::updateFormatSetObj(const BaseSymbol *oldObj, const BaseSymbol *newObj)
{
    bool found = false;
    bool dflt  = false;
    if (oldObj == GetDefaultFormatSet()) {
        found = true;
        if (newObj)
            _defaultFormatSet = static_cast<const UNO_FormatSet *>(newObj);
        else {
            dflt = true;
            SetDefaultFormatSet(0, false);
        }
    }

    for (int idx = GetNumFormatSets() - 1; idx >= 0; --idx) {
        if (oldObj == GetFormatSet(idx)) {
            found = true;
            if (newObj)
                _formatSets[idx]->SetObject(newObj);
            else
                DeleteFormatSet(idx, false);
        }
    }

    if (found && !newObj) { // deleted
        if (dflt)
            validateDfltFormatSet();
        validateFormatSet();
    }
}

//------------------------------------------------------------------------------
void UNO_WaveformTable::DebugDump__vtl(FILE* file, unsigned int indent, const char*) const
{
    BaseSymbol::DebugDump__vtl(file, indent + 1);

    fprintf(file, "%sDebugDump of %s, %s:\n",
            EV_NS(Indent(indent + 1)), EV_NS(ev_GetTypeStr(GetType())), EV_NS(GetName()));

    fprintf(file, "%sWaveformTableID = %d\n",   EV_NS(Indent(indent + 1)), _uid);
    fprintf(file, "%sStat            = 0x%x\n", EV_NS(Indent(indent + 1)), _stat);
    fprintf(file, "%sMaxNumEvents    = %d\n",   EV_NS(Indent(indent + 1)), _maxNumEvents);
    fprintf(file, "%sRowNameTagId    = %d\n",   EV_NS(Indent(indent + 1)), _rowNameTagId);

    fprintf(file, "%sPeriodInfo:\n", EV_NS(Indent(indent + 1)));
    GetT0Period().DebugDump(file, indent + 1); // T0

    // C0 - Cn
    int num = GetNumClocks();
    for (int idx = 0; idx < num; ++idx) {
        const PeriodInfo *per = GetPeriod(idx);
        if (per) per->DebugDump(file, indent + 1);
    }

    // rowLookup header
    int maxCol = _rowLookup.LongestRow() + 1;
    fprintf(file, "%s               ", EV_NS(Indent(indent + 1)));
    for (int col = 0; col < maxCol; ++col)
        fprintf(file, "%2d ", col);
    fprintf(file, "\n%s               ", EV_NS(Indent(indent + 1)));
    for (int col = 0; col < maxCol; ++col)
        fprintf(file, "---");
    fprintf(file, "\n");

    // rowLookup rows
    int numRows = GetNumMainRows();
    for (int main = 0; main < numRows; ++main) {
        if (main == 0)
            fprintf(file, "%sRowLookup[%2d]: ", EV_NS(Indent(indent + 1)), main);
        else 
            fprintf(file, "%s         [%2d]: ", EV_NS(Indent(indent + 1)), main);
        int numCols = GetNumInternalSubRows(main) + 1;
        for (int col = 0; col < numCols; ++col)
            fprintf(file, "%2d ", _rowLookup[main][col]);
        fprintf(file, "\n");
    }
    fprintf(file, "\n");

    // rows
    for (int main = 0; main < numRows; ++main) {
        bool  inherit;
        const UNO_WaveformRow *row = GetWaveformRow(inherit, main);
        if (!row)
            continue;

        if (inherit) { // inherited row
            fprintf(file, "%sMainRow: %d, ArrIndex: %d: %s\n", EV_NS(Indent(indent + 1)),
                    main, getArrayIndex(main), row->GetFullRowName());
            continue;
        }

        fprintf(file, "%sMainRow: %d, ArrIndex: %d:\n", EV_NS(Indent(indent + 1)),
                main, getArrayIndex(main));
        row->DebugDump(file, indent + 2);

        int numSubRows = GetNumInternalSubRows(main);
        for (int sub = 0; sub < numSubRows; ++sub) {
            const UNO_WaveformRow *subrow = GetWaveformRow(main, sub);
            if (subrow) {
                fprintf(file, "%sSubRow: %d, ArrIndex: %d:\n", EV_NS(Indent(indent + 2)),
                        sub, getArrayIndex(main, sub));
                subrow->DebugDump(file, indent + 3);
            }
        }
    }

    // default format set
    const UNO_FormatSet *formatSet = GetDefaultFormatSet();
    if (formatSet)
        fprintf(file, "%sDefault FormatSet = %s\n",
                EV_NS(Indent(indent + 1)), formatSet->GetName());

    // format sets
    int numFormatSets = GetNumFormatSets();
    for (int idx = 0; idx < numFormatSets; ++idx) {
        const Expr *pins = GetFormatSetPins(idx);
        fprintf(file, "%sFormatSet[%d] %s = %s\n", EV_NS(Indent(indent + 1)),
                idx, GetFormatSet(idx)->GetName(), (pins ? EV_NS(pins->Id()) : "NULL"));
    }

    // default alias map
    const UNO_AliasMap *aliasMap = GetDefaultAliasMap();
    if (aliasMap)
        fprintf(file, "%sDefault AliasMap = %s\n",
                EV_NS(Indent(indent + 1)), aliasMap->GetName());

    // alias maps
    int numAliasMaps = GetNumAliasMaps();
    for (int idx = 0; idx < numAliasMaps; ++idx) {
        const Expr *pins = GetAliasMapPins(idx);
        fprintf(file, "%sAliasMap[%d] %s = %s\n", EV_NS(Indent(indent + 1)),
                idx, GetAliasMap(idx)->GetName(), (pins ? EV_NS(pins->Id()) : "NULL"));
    }

    fprintf(file, "%sEnd of DebugDump of %s, %s\n",
            EV_NS(Indent(indent)), EV_NS(ev_GetTypeStr(GetType())), EV_NS(GetName()));
}

//------------------------------------------------------------------------------
boolean UNO_WaveformTable::ParseAndLoad__vtl()
{
   // Is here just in case, wrapper is not used.
   return FALSE;
}

//------------------------------------------------------------------------------
void UNO_WaveformTable::zapRow(int rowIndex)
{
    int size(_rowArray.LargestDefined() + 1);
    if (rowIndex == -1) {
        for (int i=0; i < size; ++i)
            delete _rowArray[i].dref();

        _rowArray.Zap();
        _rowLookup.Zap();
    }
    else if ((0 < rowIndex) && (rowIndex < size)) {
        UNO_WaveformRow *wRow(_rowArray[rowIndex].dref());
        if (wRow) {
            delete wRow;
            _rowArray[rowIndex].SetNull();
        }
    }
}

//------------------------------------------------------------------------------
int UNO_WaveformTable::getArrayIndex(int mainRow, int subRow) const
{
    if ((mainRow < 0) || (mainRow > _rowLookup.LargestDefined())) return 0;
    const IntArray &subTbl(_rowLookup[mainRow]);
    if (subRow >= subTbl.GetSize()) return 0;
    int subIdx((subRow < 0) ? 0 : subRow + 1); // Account for rawMain at loc 0.
    return subTbl[subIdx];
}

//------------------------------------------------------------------------------
void UNO_WaveformTable::setArrayIndex(int mainRow, int subRow, int arrIdx)
{
    if (mainRow < 0) return;
    int subIdx((subRow < 0) ? 0 : subRow + 1); // Account for rawMain at loc 0.
    _rowLookup[mainRow][subIdx] = arrIdx; // Let object auto grow as needed.
}

//---------------------------------------------------------------------------------------
bool UNO_WaveformTable::alterDefaultRowTagId(const std::string &name)
{
    int nameTag = -1;         
    if (extractSubDigit(name.c_str(), "WTR", false, nameTag)) {
        if (_rowNameTagId <= nameTag) 
            _rowNameTagId = nameTag + 1; // user altered MainRowTag, adopt it 

        return true; // Matches default name.
    }
    return false; // Unique user naming detected.
}

//------------------------------------------------------------------------------
std::string UNO_WaveformTable::getDefaultRowName(int mainRow, bool isMainRow) const
{
    std::stringstream name;

    if (isMainRow) name<<"WTR"<<_rowNameTagId; // Main row: name= WTRxx
    else {
        // sub row, default is TSRxx_sss or MainRowName_sss
        const UNO_WaveformRow *wRow(_rowArray[getArrayIndex(mainRow)].dref());
        if (wRow) {
            int subTagId(0);
            const char *mainName(wRow->GetRowName());
            int numSubRows = GetNumInternalSubRows(mainRow);
            for (int subRow(0); subRow < numSubRows; ++subRow) {
                const UNO_WaveformRow *sRow(_rowArray[getArrayIndex(mainRow, subRow)].dref());
                if (sRow) {
                    const char *subName(sRow->GetRowName());
                    int myRowTag(0);
                    if (extractSubDigit(subName, mainName, true, myRowTag))
                        if (myRowTag >= subTagId) subTagId = myRowTag + 1;
                }
            }
            name<<EV_NS(mainName)<<"_"<<subTagId;
        }
        else // should never get here
            name<<"INVALID_main_"<<mainRow<<"_subUnknown";
    }
    return name.str();
}

//------------------------------------------------------------------------------
bool UNO_WaveformTable::uniqueName(const char *rowName) const
{
    int numRows = GetNumRows();
    for (int idx = 0; idx < numRows; ++idx) {
        const UNO_WaveformRow *row = GetRawRow(idx);
        if (!row)
          continue;

        // generate a new name if the same name found
        const char *name = row->GetRowName();
        if (name && strcmp(name, rowName) == 0)
            return false;
    }

    return true;
}

//------------------------------------------------------------------------------
std::string UNO_WaveformTable::generateRowName(const char *rowName) const
{
    if (uniqueName(rowName))
        return rowName;

    // generate a new name using the given name
    for (int idx = 1; true; ++idx) {
        char name[512];
        snprintf(name, 512, "%s_%d", rowName, idx);
        if (uniqueName(name))
            return name;
    }
}

//---------------------------------------------------------------------------------------
bool UNO_WaveformTable::createWaveRow(int mainRow, int subRow)
{
    if (mainRow < 0) return false;

    int arrIndex = _rowArray.LargestDefined() + 1;
    if (arrIndex == 0)  // location 0 is reserved
        arrIndex = 1;

    int mainIdx = (subRow == -1) ? 0 : getArrayIndex(mainRow);
        
    UNO_WaveformRow *wRow = new (BASE_SHARED_SHMINFO) UNO_WaveformRow(*this, arrIndex, mainIdx);
    if (wRow == NULL) return false;

    bool ret(wRow->SetRowName(getDefaultRowName(mainRow, (subRow == -1)).c_str()));
    _rowArray[arrIndex] = *wRow;
    setArrayIndex(mainRow, subRow, arrIndex);
    
    if (subRow >= 0) {
        // subrow's pins are not changeable because per-pin subrows are
        // always created if the main row has pingrp
        wRow->SetCellStatus(UNO_WaveformRow::WS_PINS,  EV_PS_CELL_NONEDITABLE);

        // subrow's alias is same as main row and not changeable
        wRow->SetCellStatus(UNO_WaveformRow::WS_ALIAS, EV_PS_CELL_NONEDITABLE);
    }

    changeNotify (EVP_TimeSetEvent(EVP_TS_Row_Deleted | EVP_TS_Refresh_All));

    return ret;
}

//------------------------------------------------------------------------------
bool UNO_WaveformTable::processPinGrpChange(int mainRow, const char *newName, bool forced) 
{
    if (mainRow < 0) return false;

    UNO_WaveformRow *mRow(_rowArray[getArrayIndex(mainRow)].dref());
    if (!mRow)
        return false;

    // if not forced and string is not different with current setting
    bool ret = true;
    if (!forced && (strcmp(EV_NS(mRow->GetPinsName()), EV_NS(newName)) == 0))
        return ret; // nothing to do.

    // keep needed old Pins info and delete main row's WaveformRowArray
    int *old_RowLookup = _rowLookup[mainRow].GetArray();
    int sizeOldRowLkup = _rowLookup[mainRow].LargestDefined() + 1;
    int *rowLookupCopy = new int[sizeOldRowLkup];

    // retain the old pin's information
    memcpy(rowLookupCopy, old_RowLookup, sizeOldRowLkup * sizeof(int));

    // keep needed old Pins info and delete main row's TSRowArray
    int main_rowIndex = getArrayIndex(mainRow);
    _rowLookup[mainRow].Zap();    // reset this Row's index
    setArrayIndex(mainRow, -1, main_rowIndex);
        
    // Set main row's Pins with string
    mRow = ObtainWaveformRow(mainRow, -1, TRUE);
    if (!mRow)
    {
        delete[] rowLookupCopy;
        return ret;
    }

    // check if forced not set, not come from SetExprChange__vtl, avoid reset expr
    if (!forced)
        ret = mRow->SetPins(newName) && ret;

    if (!ret) { // Pins are invalid, give a chance to correct it
        for (int jj=1, ii = 0; jj<sizeOldRowLkup; jj++, ii++) 
            setArrayIndex(mainRow, ii, rowLookupCopy[jj]);

        if (forced)
            chkHomogeneousStatus(mainRow);

        delete[] rowLookupCopy;
        return false;
    }

    EV_Pgid new_pgid = mRow->GetPgid();
    int num_new_pins = 0;
    int *new_pins = new_pgid.GetPinList(num_new_pins);

    if (!(new_pgid.Valid())) {
        // Clean up untransfered pins, always reuse main row of _rowArray
        for (int jj=1; jj<sizeOldRowLkup; jj++) 
            zapRow(rowLookupCopy[jj]);
    }

    if (new_pgid.IsPin()) {
        EV_Pgid new_pin (new_pins[0]);
        if (new_pin.Valid()) { 
            for (int jj=1; jj<sizeOldRowLkup; jj++) {
                int rowIndex = rowLookupCopy[jj];
                UNO_WaveformRow *old_wRow = (rowIndex <= 0) ? NULL : _rowArray[rowIndex].dref();
                if (old_wRow) {
                    if (new_pin == old_wRow->GetPgid()) {
                        // hookup the existing object for this pin
                        setArrayIndex (mainRow, -1, rowIndex);
                        old_wRow->MergeSections(*mRow);
                        old_wRow->ResetCellStatus(UNO_WaveformRow::WS_PINS, EV_PS_CELL_NONEDITABLE); // Pins become editable 
                    }
                    else {
                        zapRow(rowIndex);
                    }
                }
            }
            if ((main_rowIndex != 0) && (main_rowIndex != getArrayIndex(mainRow))) 
                zapRow(main_rowIndex);
        } 
    }
    else if (new_pgid.IsGroup()) {
        int ii, jj;
        // first transfer the duplicated pins
        for (ii=0; ii<num_new_pins; ii++) {
            EV_Pgid new_pin (new_pins[ii]);
            if (new_pin.Valid()) {
                for (jj=1; jj<sizeOldRowLkup; jj++) {
                    int rowIndex = rowLookupCopy[jj];
                    UNO_WaveformRow *old_wRow = (rowIndex <= 0) ? NULL: _rowArray[rowIndex].dref();
                    if (old_wRow != NULL) {
                        if (new_pin == old_wRow->GetPgid()) {
                            setArrayIndex(mainRow, ii, rowIndex);
                            rowLookupCopy[jj] = 0; // mark saved 
                            break;    // stop search matched pin
                        }
                    }
                }
            }
        }

        // re-loop and do the new pins
        for (ii=0; ii<num_new_pins; ii++) {
            EV_Pgid new_pin (new_pins[ii]);
            if ((new_pin.Valid()) && (getArrayIndex(mainRow, ii) <= 0)) {
                // this pin is not in common, must create it
                ret = createWaveRow(mainRow, ii);
                if (ret) {
                    UNO_WaveformRow *new_wRow = _rowArray[getArrayIndex(mainRow,ii)].dref();
                    if (new_wRow)
                        ret = new_wRow->SetPins(new_pin.GetName());
                }
            }
        } // for (ii=0; ii<num_new_pins; ii++) 

        if ((main_rowIndex != 0) && (main_rowIndex != getArrayIndex(mainRow))) 
            zapRow(main_rowIndex);

        // Clean up untransfer pins, always reuse main row of TSRowArray
        for (jj=1; jj<sizeOldRowLkup; jj++) {
            if (rowLookupCopy[jj] != 0) 
                zapRow(rowLookupCopy[jj]);
        }
    }

    if (forced)
        chkHomogeneousStatus(mainRow);

    delete[] rowLookupCopy;
    return true;
}

//------------------------------------------------------------------------------
void UNO_WaveformTable::chkHomogeneousStatus(int mainRow)
{
    UNO_WaveformRow *row = getWaveformRow(mainRow);
    if (row && row->IsLocal())
        row->ChkHomogeneousStatus();
}

//------------------------------------------------------------------------------
bool UNO_WaveformTable::checkRowNameDuplication()
{
    // reset all row name error flags
    int numRows = GetNumRows();
    for (int idx = 0; idx < numRows; ++idx) {
	UNO_WaveformRow *row = getRawRow(idx);
	if (row)
	    row->ResetCellStatus(UNO_WaveformRow::WS_ROW_NAME, EV_PS_CELL_ERROR);
    }

    bool ret = true;

    // check for duplicates and set error flags
    for (int idx = 0; idx < numRows; ++idx) {
	UNO_WaveformRow *rawRow = getRawRow(idx);
        UNO_WaveformRow *row = (rawRow && !rawRow->IsLocal() ? rawRow->GetInheritsFrom()
                                                             : rawRow);
        const char *name = (row ? row->GetFullRowName() : 0);
        if (!name)
            continue;

        // search remaining rows for duplicate name
        UNO_WaveformRow *row2 = findRow(name, idx + 1, numRows);
        if (row2) {
            rawRow->SetCellStatus(UNO_WaveformRow::WS_ROW_NAME, EV_PS_CELL_ERROR);
            if (row2->IsLocal())
                row2->SetCellStatus(UNO_WaveformRow::WS_ROW_NAME, EV_PS_CELL_ERROR);
            else if (row2->IsMainRow()) {
                for (int idx2 = idx + 1; idx2 < numRows; ++idx2) {
                    UNO_WaveformRow *rawRow2 = getRawRow(idx2);
                    if (rawRow2 && rawRow2->GetInheritsFrom() == row2)
                        rawRow2->SetCellStatus(UNO_WaveformRow::WS_ROW_NAME, EV_PS_CELL_ERROR);
                }
            }

            char buf[512];
            snprintf(buf, 512, "Error in WaveformTable %s: Tag names should be unique in "
                     "a WaveformTable. Duplicate tag name %s detected.", GetName(), name);
            tr_error_handler(ERR_ADVISORY, PAT_SETUP, ERR_TR, "ERROR_1_STR",
                             0, __FILE__, __LINE__, buf);
            ret = false;
        }
    }

    if (ret)
        clearStatus(RowNameError);
    else
        setStatus(RowNameError);

    return ret;
}

//------------------------------------------------------------------------------
UNO_WaveformRow *UNO_WaveformTable::findRow(const char *fullname, int startIdx, int numRows)
{
    if (numRows < 0)
        numRows = GetNumRows();

    for (int idx = startIdx; idx < numRows; ++idx) {
        UNO_WaveformRow *row = getRawRow(idx);
        if (!row)
          continue;

        const char *name = row->GetFullRowName();
        if (name && strcmp(name, fullname) == 0)
            return row;
    }

    return 0;
}

//------------------------------------------------------------------------------
void UNO_WaveformTable::checkPinDefinitionDuplication()
{
    // reset all pin error flags
    int numRows = GetNumRows();
    for (int idx = 0; idx < numRows; ++idx) {
	UNO_WaveformRow *row = getRawRow(idx);
	if (row && row->IsMainRow())
	    row->ResetCellStatus(UNO_WaveformRow::WS_PINS, EV_PS_CELL_ERROR);
    }

    int numMainRows  = GetNumMainRows();
    int maxErrors    = 32;
    int numErrors    = 0;
    int numAliasErrs = 0;
    std::ostringstream strm, aliasStrm;

    // check for duplicates and set error flags
    for (int idx = 0; idx < numMainRows && numErrors < maxErrors; ++idx) {
        bool inherit;
	UNO_WaveformRow *row = getWaveformRow(inherit, idx);
	if (!row)
            continue;
        UNO_WaveformRow *rawRow = getWaveformRow(idx);

        const EV_Pgid &pinId = row->GetPgid();
        if (!pinId.Valid())
            continue;

        for (int idx2 = idx + 1; idx2 < numMainRows; ++idx2) {
            bool inherit2;
	    UNO_WaveformRow *row2 = getWaveformRow(inherit2, idx2);
            if (!row2)
                continue;

            const EV_Pgid &pinId2 = row2->GetPgid(); 
            if (!pinId2.Valid() || !pinId.HasIntersection(pinId2))
                continue;

            // same pins are allowed as long as they have different alias chars
            // & alias chars are in different alias groups
            const char *alias  = row->GetAliasChars();
            const char *alias2 = row2->GetAliasChars();
            if (!alias || !alias2 || !*alias || !*alias2)
                continue;
            int len  = strlen(alias);
            int aIdx = 0;
            for ( ; aIdx < len; ++aIdx) {
                if (strchr(alias2, alias[aIdx])) // found same alias char
                    break;
            }

            bool aliasErr = false;
            if (aIdx == len) { // no same alias char
                // check if same alias group
                const UNO_AliasMap *aliasMap = row->GetAliasMap();
                if (aliasMap && ((row->GetAliasStatus() & EV_PS_CELL_ERROR) == 0 &&
                                 (row2->GetAliasStatus() & EV_PS_CELL_ERROR) == 0) &&
                    aliasMap->AliasToAliasGroupId(alias[0]) ==
                    aliasMap->AliasToAliasGroupId(alias2[0]))
                    aliasErr = true;
                else
                    continue;
            }

            EV_Pgid intersectingPins = EV_CURTP->ev_GetCachedPgid();
            intersectingPins.Copy(pinId);
            intersectingPins *= pinId2;

            if (aliasErr) {
                if (numAliasErrs++ == 0)
                    aliasStrm << "Error in WaveformTable " << GetFullName()
                              << ": Duplicate pin definitions with aliases in "
                              << "the same alias group are not allowed." << std::endl;
            }
            else if (numErrors++ == 0)
                strm << "Error in WaveformTable " << GetFullName()
                     << ": Duplicate pin definitions are not allowed." << std::endl;

            rawRow->SetCellStatus(UNO_WaveformRow::WS_PINS, EV_PS_CELL_ERROR);
            getWaveformRow(idx2)->SetCellStatus(UNO_WaveformRow::WS_PINS, EV_PS_CELL_ERROR);

            std::string pins;
            for (int ii = 0; ii < intersectingPins.NumPins(); ++ii) {
                EV_Pgid pgid = intersectingPins.GetPgid(ii);
                if (pgid.Valid()) {
                    if (ii > 5) { // limit to 5 pins
                        pins += ", ...";
                        break;
                    }
                    if (ii > 0) pins += ", ";
                    pins += EV_NS(pgid.GetName());
                }
            }

            std::ostringstream &curStrm = (aliasErr ? aliasStrm : strm);
            if (intersectingPins.NumPins() > 1)
                curStrm << "Pins " << pins << " were found on row ";
            else
                curStrm << "Pin " << pins << " was found on row ";
            curStrm << (inherit ? row->GetFullRowName() : row->GetRowName())
                    << " and row "
                    << (inherit2 ? row2->GetFullRowName() : row2->GetRowName())
                    << "." << std::endl;

            if (numErrors > maxErrors || numAliasErrs > maxErrors) {
                curStrm << "..." << std::endl;
                break;
            }
        }
    }

    // set PinError status
    if (numErrors > 0 || numAliasErrs > 0) {
        strm << aliasStrm.str();
	tr_error_handler(ERR_ADVISORY, PAT_SETUP, ERR_TR, "ERROR_1_STR",
                         0, __FILE__, __LINE__, strm.str().c_str());
        setStatus(PinError);
    }
    else
        clearStatus(PinError);
}

//------------------------------------------------------------------------------
bool UNO_WaveformTable::duplicatePins(EV_Pgid &pgid, const char *alias, int skipRow) const
{
    if (!pgid.Valid())
        return false;

    int alen = (alias ? strlen(alias) : 0);
    int num  = GetNumMainRows();
    for (int main = 0; main < num; ++main) {
        if (main == skipRow) // skip the row
            continue;

        bool inherit;
        const UNO_WaveformRow *row = GetWaveformRow(inherit, main);
        if (!row)
            continue;

        const EV_Pgid &mainPgid = row->GetPgid(); 
        if (!mainPgid.Valid() || !pgid.HasIntersection(mainPgid))
            continue;

        // same pins are allowed as long as they have different alias chars

        const char *mainAlias = row->GetAliasChars();
        if (alen == 0 || !mainAlias || !*mainAlias)
            continue;

        for (int aIdx = 0; aIdx < alen; ++aIdx) {
            if (strchr(mainAlias, alias[aIdx])) // found same alias char
                return true;
        }
    }
    return false;
}

//------------------------------------------------------------------------------
void UNO_WaveformTable::validateAliasMap(bool update)
{
    bool res = true;

    // reset all alias error flags
    int numRows = GetNumRows();
    for (int idx = 0; idx < numRows; ++idx) {
	UNO_WaveformRow *row = getRawRow(idx);
	if (row) {
	    row->ResetCellStatus(UNO_WaveformRow::WS_ALIAS, EV_PS_CELL_ERROR);
            row->SetMultiAliasMapErr(false);
        }
    }

    // for each main row
    int numMainRows = GetNumMainRows();
    for (int main = 0; main < numMainRows; ++main) {
        bool inherit;
	UNO_WaveformRow *row = getWaveformRow(inherit, main);
	if (!row)
            continue;

        EV_Pgid pgid = row->GetPgid();
	if (!pgid.Valid())
            continue;

        // check if all pins of a row have the same AliasMap
        int  numPins;
        int *pins = pgid.GetPinList(numPins);
        UNO_AliasMap *aliasMap = 0;
        int saveIdx = -1;
        int pinIdx  = 0;
        for ( ; pinIdx < numPins; ++pinIdx) {
            UNO_AliasMap *amap = FindAliasMap(EV_Pgid(pins[pinIdx]));
            if (!aliasMap) {
                aliasMap = amap;
                if (amap) saveIdx = pinIdx;
            }
            else if (aliasMap != amap) {
                if (!inherit) {
                    // set the error flag of the main row
                    row->SetCellStatus(UNO_WaveformRow::WS_ALIAS, EV_PS_CELL_ERROR);
                    row->SetMultiAliasMapErr(true);

                    // set the error flag of the sub rows
                    int numSubRows = GetNumInternalSubRows(main);
                    for (int sub = 0; sub < numSubRows; ++sub) {
                        UNO_WaveformRow *subrow = getWaveformRow(main, sub);
                        if (subrow) {
                            subrow->SetCellStatus(UNO_WaveformRow::WS_ALIAS, EV_PS_CELL_ERROR);
                            subrow->SetMultiAliasMapErr(true);
                        }
                    }
                }

                char buf[1024];
                snprintf(buf, 1024, "Error in WaveformTable %s, Row %s: "
                         "All pins in a row should have the same AliasMap and "
                         "pins %s do not have the same AliasMap. "
                         "Pin %s uses AliasMap %s, whereas pin %s uses AliasMap %s.",
                         GetName(), (inherit ? row->GetFullRowName() : row->GetRowName()),
                         row->GetPinsName(),
                         EV_Pgid(pins[saveIdx]).GetName(), aliasMap->GetName(),
                         EV_Pgid(pins[pinIdx]).GetName(), (amap ? amap->GetName() : "Null"));
                tr_error_handler(ERR_ADVISORY, PAT_SETUP, ERR_TR, "ERROR_1_STR",
                                 0, __FILE__, __LINE__, buf);
                res = false;
                break;
            }
        }

        if (pinIdx < numPins || !aliasMap)
            continue;

        // check if all alias chars of the row have the same aliasMap group
        // and format & event NumData is matching with AliasMap NumData
        if (!row->ValidAliasChars(*aliasMap) || !row->ValidNumData()) {
            row->SetCellStatus(UNO_WaveformRow::WS_ALIAS, EV_PS_CELL_ERROR);
            res = false;
        }

        // check subrow's NumData
        UNO_WaveformTable &parent     = row->GetWaveformTable();
        int                numSubRows = parent.GetNumInternalSubRows(main);
        for (int sub = 0; sub < numSubRows; ++sub) {
            UNO_WaveformRow *subrow = parent.getWaveformRow(main, sub);
            if (subrow && !subrow->ValidNumData()) {
                if (!inherit)
                    subrow->SetCellStatus(UNO_WaveformRow::WS_ALIAS, EV_PS_CELL_ERROR);
                res = false;
            }
        }
    }

    if (res) clearStatus(AliasMapError);
    else     setStatus(AliasMapError);

    if (update && res) { // update sections
        for (int main = 0; main < numMainRows; ++main) {
            UNO_WaveformRow *row = getWaveformRow(main);
            if (row && row->IsLocal()) // not inherited
                row->UpdateSections();
        }
    }

    changeNotify(EVP_TS_Refresh_All);

    // get unique descendants' waveform tables
    UNO_WaveformRow::WTableArr tables;
    for (int main = 0; main < numMainRows; ++main) {
	UNO_WaveformRow *row = getWaveformRow(main);
        if (row && row->GetPgid().Valid())
            row->GetTablesInheritingFromMe(tables);
    }

    // validate each waveform table
    for (UNO_WaveformRow::WTableArr::iterator itr = tables.begin(); itr != tables.end(); ++itr)
        (*itr)->validateAliasMap(update);
}

//------------------------------------------------------------------------------
void UNO_WaveformTable::validateFormatSet()
{
    bool res = true;

    // reset all format error flags
    int numRows = GetNumRows();
    for (int idx = 0; idx < numRows; ++idx) {
	UNO_WaveformRow *row = getRawRow(idx);
	if (row) {
	    row->ResetCellStatus(UNO_WaveformRow::WS_FORMAT, EV_PS_CELL_ERROR);
            row->SetMultiFormatSetErr(false);
        }
    }

    // check if all pins of each main row have the same FormatSet
    int  numMainRows = GetNumMainRows();
    for (int main = 0; main < numMainRows; ++main) {
        bool inherit;
	UNO_WaveformRow *row = getWaveformRow(inherit, main);
        if (!row)
            continue;

        EV_Pgid pgid = row->GetPgid();
        if (!pgid.Valid())
            continue;

        int  numPins;
        int *pins = pgid.GetPinList(numPins);
        UNO_FormatSet *formatSet = 0;
        int saveIdx = -1;
        int pinIdx  = 0;
        for ( ; pinIdx < numPins; ++pinIdx) {
            UNO_FormatSet *fset = FindFormatSet(EV_Pgid(pins[pinIdx]));
            if (!formatSet) {
                formatSet = fset;
                if (fset) saveIdx = pinIdx;
            }
            else if (formatSet != fset) {
                if (!inherit) {
                    // set the error flag of the main row
                    row->SetCellStatus(UNO_WaveformRow::WS_FORMAT, EV_PS_CELL_ERROR);
                    row->SetMultiFormatSetErr(true);

                    // set the error flag of the sub rows
                    int numSubRows = GetNumInternalSubRows(main);
                    for (int sub = 0; sub < numSubRows; ++sub) {
                        UNO_WaveformRow *subrow = getWaveformRow(main, sub);
                        if (subrow) {
                            subrow->SetCellStatus(UNO_WaveformRow::WS_FORMAT, EV_PS_CELL_ERROR);
                            subrow->SetMultiFormatSetErr(true);
                        }
                    }
                }

                char buf[1024];
                snprintf(buf, 1024, "Error in WaveformTable %s, Row %s: "
                         "All pins in a row should have the same FormatSet and "
                         "pins %s do not have the same FormatSet. "
                         "Pin %s uses FormatSet %s, whereas pin %s uses FormatSet %s.",
                         GetName(), (inherit ? row->GetFullRowName() : row->GetRowName()),
                         row->GetPinsName(),
                         EV_Pgid(pins[saveIdx]).GetName(), formatSet->GetName(),
                         EV_Pgid(pins[pinIdx]).GetName(), (fset ? fset->GetName() : "Null"));
                tr_error_handler(ERR_ADVISORY, PAT_SETUP, ERR_TR, "ERROR_1_STR",
                                 0, __FILE__, __LINE__, buf);
                res = false;
                break;
            }
        }

        if (pinIdx < numPins || !formatSet)
            continue;

        // check if format name exists in the formatSet
        if (!row->ValidFormat(*formatSet)) {
            row->SetCellStatus(UNO_WaveformRow::WS_FORMAT, EV_PS_CELL_ERROR);
            res = false;
        }

        // check if each subrow's format name exists in the formatSet
        UNO_WaveformTable &parent     = row->GetWaveformTable();
        int                numSubRows = parent.GetNumInternalSubRows(main);
        for (int sub = 0; sub < numSubRows; ++sub) {
            UNO_WaveformRow *subrow = parent.getWaveformRow(main, sub);
            if (subrow && !subrow->ValidFormat(*formatSet)) {
                if (!inherit)
                    subrow->SetCellStatus(UNO_WaveformRow::WS_FORMAT, EV_PS_CELL_ERROR);
                res = false;
            }
        }
    }

    if (res) clearStatus(FormatSetError);
    else     setStatus(FormatSetError);

    changeNotify(EVP_TS_Refresh_All);

    // get unique descendants' waveform tables
    UNO_WaveformRow::WTableArr tables;
    for (int main = 0; main < numMainRows; ++main) {
	UNO_WaveformRow *row = getWaveformRow(main);
        if (row && row->GetPgid().Valid())
            row->GetTablesInheritingFromMe(tables);
    }

    // validate each waveform table
    for (UNO_WaveformRow::WTableArr::iterator itr = tables.begin(); itr != tables.end(); ++itr)
        (*itr)->validateFormatSet();
}

//------------------------------------------------------------------------------
void UNO_WaveformTable::validateDfltAliasMap()
{
    if (GetDefaultAliasMap())
        clearStatus(DfltAliasMapError);
    else {
        setStatus(DfltAliasMapError);

        char buf[512];
        snprintf(buf, 512, "No default AliasMap is defined in WaveformTable %s", GetName());
        tr_error_handler(ERR_ADVISORY, PAT_SETUP, ERR_TR, "ERROR_1_STR",
                         0, __FILE__, __LINE__, buf);
    }
}

//------------------------------------------------------------------------------
void UNO_WaveformTable::validateDfltFormatSet()
{
    _validateDfltFormatSet = false; // clear

    if (GetDefaultFormatSet() || !usingFormat())
        clearStatus(DfltFormatSetError);
    else {
        setStatus(DfltFormatSetError);

        char buf[512];
        snprintf(buf, 512, "No default FormatSet is defined in WaveformTable %s", GetName());
        tr_error_handler(ERR_ADVISORY, PAT_SETUP, ERR_TR, "ERROR_1_STR",
                         0, __FILE__, __LINE__, buf);
    }
}

//------------------------------------------------------------------------------
bool UNO_WaveformTable::usingFormat() const
{
    // return true if format is used in any row
    int numMainRows = GetNumMainRows();
    for (int main = 0; main < numMainRows; ++main) {
        bool inherit;
	const UNO_WaveformRow *row = GetWaveformRow(inherit, main);
        if (!row)
            continue;

        if (row->UsingFormat())
            return true;

        const UNO_WaveformTable &parent     = (inherit ? row->GetWaveformTable() : *this);
        int                      numSubRows = parent.GetNumInternalSubRows(main);
        for (int sub = 0; sub < numSubRows; ++sub) {
            const UNO_WaveformRow *subrow = parent.GetWaveformRow(main, sub);
            if (subrow && subrow->UsingFormat())
                return true;
        }
    }

    return false;
}

//------------------------------------------------------------------------------
void UNO_WaveformTable::validateInheritedPins(UNO_WaveformRow *row)
{
    if (!row || !row->IsMainRow())
        return;

    // get unique descendants' waveform tables
    UNO_WaveformRow::WTableArr tables;
    row->GetTablesInheritingFromMe(tables);

    // validate each waveform table
    for (UNO_WaveformRow::WTableArr::iterator itr = tables.begin(); itr != tables.end(); ++itr) {
        (*itr)->checkPinDefinitionDuplication();
        (*itr)->changeNotify(EVP_TS_Pins_Changed);
    }
}

//------------------------------------------------------------------------------
void UNO_WaveformTable::validateInheritedRowNames(UNO_WaveformRow *row)
{
    if (row && row->IsSubRow())
        row = const_cast<UNO_WaveformRow *>(row->GetMainRow());

    if (!row)
        return;

    // get unique descendants' waveform tables
    UNO_WaveformRow::WTableArr tables;
    row->GetTablesInheritingFromMe(tables);

    // validate each waveform table
    for (UNO_WaveformRow::WTableArr::iterator itr = tables.begin(); itr != tables.end(); ++itr) {
        (*itr)->checkRowNameDuplication();
        (*itr)->changeNotify(EVP_TS_RowName_Changed);
    }
}

//------------------------------------------------------------------------------
int UNO_WaveformTable::GetNumRows() const
{
    return _rowArray.LargestDefined() + 1;
}

//------------------------------------------------------------------------------
const UNO_WaveformRow *UNO_WaveformTable::GetRawRow(int rawIndex) const
{
    if ((rawIndex <= 0) || (rawIndex >= _rowArray.GetSize())) return 0;
    return _rowArray[rawIndex].dref();
}

//------------------------------------------------------------------------------
UNO_WaveformRow *UNO_WaveformTable::getRawRow(int rawIndex)
{
    if ((rawIndex <= 0) || (rawIndex >= _rowArray.GetSize())) return 0;
    return _rowArray[rawIndex].dref();
}

//------------------------------------------------------------------------------
UNO_WaveformRow *UNO_WaveformTable::getWaveformRow(int mainRow, int subRow)
{
    return _rowArray[getArrayIndex(mainRow, subRow)].dref();
}

//------------------------------------------------------------------------------
UNO_WaveformRow *UNO_WaveformTable::getWaveformRow(bool &inherit, int mainRow)
{
    UNO_WaveformRow *row = _rowArray[getArrayIndex(mainRow)].dref();
    if (row && !row->IsLocal()) {
        inherit = true;
        row     = row->GetInheritsFrom();
    }
    else
        inherit = false;

    return row;
}

//------------------------------------------------------------------------------
// get the largest number of marker events from all rows in the table.
// the local_only flag causes this function to ignore inherited rows.
int UNO_WaveformTable::GetMaxMarkerEvents(bool local_only) const
{
    int max         = _maxNumEvents;
    if (!local_only)
    {
        int numMainRows = GetNumMainRows();
        for (int main = 0; main < numMainRows; ++main) {
            bool  inherit;
            const UNO_WaveformRow *row = GetWaveformRow(inherit, main);
            if (inherit && row) {
                // get number of marker events for inherited rows, set the
                // local_only flag to avoid potential infinite recursion
                int num = row->GetWaveformTable().GetMaxMarkerEvents(true);
                if (num > max)
                    max = num;
            }
        }
    }
    return max;
}

//------------------------------------------------------------------------------
int UNO_WaveformTable::GetNumMainRows() const
{
    return _rowLookup.LargestDefined() + 1;
}

//------------------------------------------------------------------------------
int UNO_WaveformTable::GetNumInternalSubRows(int mainRow) const
{
    // the inherited row returns 0
    if ((mainRow < 0) || (mainRow >= _rowLookup.GetSize())) return 0;
    return _rowLookup[mainRow].LargestDefined();
}

//------------------------------------------------------------------------------
int UNO_WaveformTable::GetNumSubRows(int mainRow) const
{
    bool  inherit;
    const UNO_WaveformRow *row = GetWaveformRow(inherit, mainRow);
    if (!row)
        return 0;

    // if inherited row, get from inheritsFrom
    return (inherit ? row->GetWaveformTable()._rowLookup[row->GetRowNum()].LargestDefined()
                    : _rowLookup[mainRow].LargestDefined());
}

//------------------------------------------------------------------------------
bool UNO_WaveformTable::ContainsPgid(const EV_Pgid fndPgid) const
{
    if (!fndPgid.Valid()) return false;

    for (int mIdx=0, nRows(GetNumMainRows()); mIdx < nRows; mIdx++) {
        bool  inherit;
        const UNO_WaveformRow *mRow(GetWaveformRow(inherit, mIdx));
        if (!mRow) continue;

        EV_Pgid mainPgid(mRow->GetPgid());
        if (!mainPgid.Valid()) continue;

        if (fndPgid == mainPgid) return true;  // Found exact match (group or pin).
        else if (!fndPgid.IsPin() ||
                 mainPgid.IsPin()) continue;   // Group must be exact match.

        if (mainPgid.ElementOf(fndPgid)) return true;
    }
    return false;
}

//------------------------------------------------------------------------------
const UNO_WaveformRow *UNO_WaveformTable::FindRow(const EV_Pgid fndPgid, char alias) const
{
    if (!fndPgid.Valid()) return 0; // No pin is no match.

    for (int mIdx=0, nRows(GetNumMainRows()); mIdx < nRows; mIdx++) {
        bool  inherit;
        const UNO_WaveformRow *mRow(GetWaveformRow(inherit, mIdx));
        if (!mRow) continue;

        EV_Pgid mainPgid(mRow->GetPgid());
        if (!mainPgid.Valid()) continue;

        const UNO_WaveformTable &parent  = mRow->GetWaveformTable();
        int                      mainRow = mRow->GetRowNum();

        bool subPin(fndPgid.IsPin() && !mainPgid.IsPin());
        if ((fndPgid == mainPgid) || (subPin && mainPgid.ElementOf(fndPgid))) {
            const UNO_WaveformRow *fRow(mRow); // MainRow is found row to this point.
            // Have pin / group match at MainRow level, look for subRow.
            for (int sIdx=0, sRows(subPin ? parent.GetNumInternalSubRows(mainRow) : 0);
                 sIdx < sRows; sIdx++) {
                const UNO_WaveformRow *sRow(parent.GetWaveformRow(mainRow,sIdx));
                if ((sRow != 0) && sRow->ContainsLocalData(false) &&
                    (sRow->GetPgid() == fndPgid)) {
                    fRow = sRow;
                    break;
                }
            }
            if (alias == -1) return fRow; // defaulted alias matches the pin only
            const char *rAlias(fRow->GetAliasChars());
            if (rAlias && (strchr (rAlias, alias) != NULL)) {
                return fRow; // Found match.
            }
        }
    }
    return 0; // No match found.
}

//------------------------------------------------------------------------------
bool UNO_WaveformTable::ValidateAgainstAliasMap(const EV_Pgid chkPgid, const UNO_AliasMap *aMap) const
{
    if (!chkPgid.Valid()) {
        tr_error_handler(ERR_ADVISORY, PAT_SETUP, ERR_TR, "ERROR_1_STR", 0, __FILE__,
                         __LINE__, "ValidateAgainstAliasMap: No pins to validate");
        return false;
    }
    if (!aMap) {
        tr_error_handler(ERR_ADVISORY, PAT_SETUP, ERR_TR, "ERROR_1_STR", 0, __FILE__,
                         __LINE__, "ValidateAgainstAliasMap: No AliasMap to validate");
        return false;
    }

    const UNO_AliasMap *aliasMap = FindAliasMap(chkPgid);
    if (aliasMap == aMap)
        return true;

    char buf[512];
    snprintf(buf, 512, "ValidateAgainstAliasMap: For Pin %s, AliasMap %s is different "
             "from AliasMap %s defined in WaveformTable %s",
             chkPgid.GetName(), aMap->GetName(),
             aliasMap ? aliasMap->GetName() : "Null", GetName());
    tr_error_handler(ERR_ADVISORY, PAT_SETUP, ERR_TR, "ERROR_1_STR",
                     0, __FILE__, __LINE__, buf);
    return false;
}

//------------------------------------------------------------------------------
const UNO_WaveformRow *UNO_WaveformTable::GetRow(int mainRow, int subRow) const 
{
    bool inherit;
    return GetWaveformRow(inherit, mainRow, subRow);
}

//------------------------------------------------------------------------------
const UNO_WaveformRow *UNO_WaveformTable::GetWaveformRow(int mainRow, int subRow) const 
{
    return _rowArray[getArrayIndex(mainRow, subRow)].dref();
}

//------------------------------------------------------------------------------
const UNO_WaveformRow *UNO_WaveformTable::GetWaveformRow(bool &inherit,
                                                         int mainRow, int subRow) const 
{
    inherit = false;
    const UNO_WaveformRow *row = _rowArray[getArrayIndex(mainRow)].dref();
    if (row) {
        if (!row->IsLocal()) { // inherited
            inherit = true;
            row     = row->GetInheritsFrom();
            if (subRow >= 0) // get from the inherted waveform table
                row = row->GetWaveformTable().GetWaveformRow(row->GetRowNum(), subRow);
        }
        else if (subRow >= 0)
            return _rowArray[getArrayIndex(mainRow, subRow)].dref();
    }

    return row;
}

//------------------------------------------------------------------------------
UNO_WaveformRow *UNO_WaveformTable::ObtainWaveformRow(int mainRow, int subRow, bool create)
{
    UNO_WaveformRow *wRow(_rowArray[getArrayIndex(mainRow, subRow)].dref());
    if (wRow || !create) return wRow;

    createWaveRow(mainRow, subRow);
    return _rowArray[getArrayIndex(mainRow, subRow)].dref();
}

//------------------------------------------------------------------------------
UNO_WaveformRow *UNO_WaveformTable::AppendMainRow()
{
    int mainRow(GetNumMainRows());
    return (createWaveRow(mainRow) ? _rowArray[getArrayIndex(mainRow)].dref() : 0);
}

//------------------------------------------------------------------------------
bool UNO_WaveformTable::CutRow(int mainRow, int subRow)
{
    if (mainRow < 0) return false;
    UNO_WaveformRow *main = _rowArray[getArrayIndex(mainRow)].dref();
    if (!main)
        return false;

    UNO_WaveformRow *wRow(_rowArray[getArrayIndex(mainRow, subRow)].dref());
    if (!wRow) return false;

    if (wRow->IsMainRow()) { // delete the sub rows associated with this main row
        int numSubs = GetNumInternalSubRows(mainRow);
        for (int subIdx(0); subIdx < numSubs; ++subIdx) {
            UNO_WaveformRow *sRow(_rowArray[getArrayIndex(mainRow, subIdx)].dref());
            if (sRow) {
                delete sRow;
                int arrIndex(getArrayIndex(mainRow, subIdx));
                if (arrIndex > 0) _rowArray[arrIndex].SetNull();
                setArrayIndex(mainRow, subIdx, 0);
            }
        }
    }
    wRow->Cut();

    checkRowNameDuplication();
    checkPinDefinitionDuplication();
    changeNotify (EVP_TimeSetEvent(EVP_TS_Row_Deleted | EVP_TS_Refresh_All));
    return true;
}

//------------------------------------------------------------------------------
bool UNO_WaveformTable::DeleteRow(int mainRow)
{
    UNO_WaveformRow *main(_rowArray[getArrayIndex(mainRow)].dref());
    if (!main)
        return false;

    int num = main->NumInheritsFromMe();
    if (num > 0) { // if there's any descendent
        char buf[1024];
        snprintf(buf, 1024, "Deleting WaveformRow %s will also delete rows inheriting "
                 "from it in other WaveformTables. Do you want to continue?\n",
                 main->GetFullRowName());
        for (int idx = 0; idx < num; ++idx) {
            const UNO_WaveformRow *row = main->GetInheritsFromMe(idx);
            if (row) {
                char name[256];
                snprintf(name, 256, "    %s\n", row->GetWaveformTable().GetName());
                strcat(buf, name);
            }
        }
        extern bool LtxSoftwareUnitTest;
        if (!LtxSoftwareUnitTest && // skip if unit test
            (UTL_ReportError(UTL_ERR_GENERIC_YES_NO_DIALOG, buf, 0, __FILE__, __LINE__) == UTL_ERR_DIALOG_ANSWER_NO))
            return (false);
    }

    bool stat(CutRow(mainRow));
    if (stat) {
        UNO_WaveformRow *wRow(_rowArray[getArrayIndex(mainRow)].dref());
        if (wRow != NULL) {
            delete wRow;
            int arrIndex(getArrayIndex(mainRow));
            if (arrIndex > 0) _rowArray[arrIndex].SetNull();
            setArrayIndex(mainRow, -1, 0);
        }

        _rowLookup.Squeeze(mainRow);
    }

    return stat;
}

//------------------------------------------------------------------------------
bool UNO_WaveformTable::InsertRow(int mainRow)
{
    if (mainRow >= 0) {
	_rowLookup.Skootch(mainRow);
        return createWaveRow(mainRow);
    }
    return false;
}

//------------------------------------------------------------------------------
void UNO_WaveformTable::updateMaxNumEvents(int numEvents)
{
    if (_maxNumEvents < numEvents)
        _maxNumEvents = numEvents;
}

//------------------------------------------------------------------------------
int UNO_WaveformTable::findRowByTableIndex(int tblIndex, bool findMain)
{
    int tblSize(_rowArray.LargestDefined() + 1);
    // tblIndex is in terms of the _rowArray index. 
    // First find the main_row index representing this.
    if ((0 < tblSize) && (tblIndex < tblSize))
        for (int     numRow(_rowLookup.LargestDefined() + 1),      row(0); row<numRow; ++row) 
            for (int numCol(_rowLookup[row].LargestDefined() + 1), col(0); col<numCol; ++col)
                if (_rowLookup[row][col] == tblIndex) {
                    if (findMain) return row; // Found mainRow, return it.
                    else return col -1;       // Found subRow, return it. col[0] == subRow=-1 == mainRow.
                }
    return -1;     // return -1 if not a valid RowIndex 
}

//------------------------------------------------------------------------------
void UNO_WaveformTable::changeNotify(EVP_TimeSetEvent ts_event, int generic_data1, int generic_data2)
{
    EVP_TimeSetEvent event = EVP_TimeSetEvent(ts_event & EVP_TS_TimingResolverEvents);
    if (event != EVP_TSSynced) {
        EVO_Status status(EVO_Status::ChangedSubObj);

        // set up data packet
        TimeSetStatusData statusData;
        statusData.SetTimeSetEvent(event);
        statusData.SetGenericData1(generic_data1);
        statusData.SetGenericData2(generic_data2);
    
        // notify PatSetup ancestors
        int num = NumAncestors();
        BaseStatusObj *patSetups[num];
        int numPatSetups = GetUniqueAncestorObjects(this, num, patSetups, EV_PAT_SETUP);
        for (int idx = 0; idx < numPatSetups; ++idx) {
            BaseStatusObj *ancestor = patSetups[idx];
            if (ancestor)
                ancestor->SetAncChange(this, status, &statusData);
        }
    }

    // notify tools
    event = EVP_TimeSetEvent(ts_event & EVP_TS_UIToolEvents);
    if (event != EVP_TSSynced)
        doNotify(event);
}

//------------------------------------------------------------------------------
const UNO_WaveformTable::PeriodInfo *UNO_WaveformTable::GetPeriod(int clkNum) const
{
    if (clkNum == -1)
        return _t0Period.dref();

    return (clkNum < GetNumClocks() ? _clockArray[clkNum].dref() : 0);
}

//------------------------------------------------------------------------------
UNO_WaveformTable::PeriodInfo *UNO_WaveformTable::getPeriod(Clocking::Clock type, int *index) const
{
    switch (type) {
        case Clocking::T0:
            if (index) *index = 0;
            return _t0Period.dref();

        case Clocking::C0:
        case Clocking::C1:
        case Clocking::C2:
        case Clocking::C3: {
             int num = GetNumClocks();
             for (int idx = 0; idx < num; ++idx) {
                 PeriodInfo *per = _clockArray[idx].dref();
                 if (per && per->GetClkType() == type) {
                     if (index) *index = idx + 1;
                     return per;
                 }
             }
             break;
        }

        default: break;
    }

    return 0;
}

//------------------------------------------------------------------------------
UNO_WaveformTable::PeriodInfo &UNO_WaveformTable::ObtainPeriod(Clocking::Clock type, int clkIdx)
{
    if (type == Clocking::T0)
        return ObtainT0Period();

    PeriodInfo *per = getPeriod(type);
    if (!per) { // add a new one
        int numClks = GetNumClocks();
        if (clkIdx >= 0 && clkIdx < numClks) // make a space
            _clockArray.Skootch(clkIdx);
        else // append
            clkIdx = numClks;

        per = new(BASE_SHARED_SHMINFO) PeriodInfo(*this, type);
        _clockArray[clkIdx] = per;
    }

    return *per;
}

//------------------------------------------------------------------------------
bool UNO_WaveformTable::HasPeriodValue(Clocking::Clock type) const
{
    const Expr *expr    = GetPeriodExpr(type, PeriodInfo::Base);
    const char *exprStr = (expr ? expr->GetString() : 0);
    return (exprStr && strlen(exprStr));
}

//------------------------------------------------------------------------------
const Expr *UNO_WaveformTable::GetPeriodExpr(Clocking::Clock       type,
                                             PeriodInfo::DataField field) const
{
    const PeriodInfo *per = getPeriod(type);
    return (per ? per->GetCellExpr(field, 0) : 0);
}

//------------------------------------------------------------------------------
const char *UNO_WaveformTable::GetPeriodExprString(Clocking::Clock       type,
                                                   PeriodInfo::DataField field) const
{
    const Expr *expr = GetPeriodExpr(type, field);
    return (expr ? expr->GetString() : 0);
}

//------------------------------------------------------------------------------
bool UNO_WaveformTable::SetPeriodValue(Clocking::Clock type, const char *value)
{
    bool hasVal = HasPeriodValue(type);
    bool ret    = ObtainPeriod(type).SetCell(PeriodInfo::Base, value);

    // added Cn: notify patSetup for ctest
    if (ret && type != Clocking::T0 && hasVal != HasPeriodValue(type))
        changeNotify(EVP_TS_C0_Changed);

    return ret;
}

//------------------------------------------------------------------------------
const char *UNO_WaveformTable::GetRowCell(UNO_WaveformRow::WS_DataFields field,
                                          int                            mainRow,
                                          int                            subRow,
                                          evPS_CellStatus               *status) const
{
    return GetRowCell(field, mainRow, subRow, UNO_WaveformRow::WSC_LAST_FMT, -1, status);
}

//------------------------------------------------------------------------------
const char *UNO_WaveformTable::GetRowCell(UNO_WaveformRow::WS_DataFields field,
                                          int                            mainRow,
                                          int                            subRow,
                                          UNO_WaveformRow::WS_Component  section,
                                          int                            edgeIndex,
                                          evPS_CellStatus               *status) const
{
    if (status)
        *status = EV_PS_CELL_VIRGIN;

    bool inherit;
    const UNO_WaveformRow *row = GetWaveformRow(inherit, mainRow, subRow);
    if (!row)
        return 0;

    evPS_CellStatus *stat = status;
    if (inherit) { // inherited row
        if (field == UNO_WaveformRow::WS_ROW_NAME)
            return row->GetFullRowName(); // waveform_table.row
        stat = 0; // don't get the inheritFrom's status
    }

    return row->GetCell(field, section, edgeIndex, stat);
}

//------------------------------------------------------------------------------
const Expr *UNO_WaveformTable::GetPinsExpr(int              mainRow,
                                           int              subRow,
                                           evPS_CellStatus *status) const
{
    if (status)
        *status = EV_PS_CELL_VIRGIN;

    bool inherit;
    const UNO_WaveformRow *row = GetWaveformRow(inherit, mainRow, subRow);

    // don't get the inheritFrom's status
    return (row ? row->GetPinsExpr(inherit ? 0 : status) : 0);
}

//------------------------------------------------------------------------------
const Expr *UNO_WaveformTable::GetTimingExpr(int                           mainRow,
                                             int                           subRow,
                                             UNO_WaveformRow::WS_Component section,
                                             int                           edgeIndex,
                                             evPS_CellStatus              *status) const
{
    if (status)
        *status = EV_PS_CELL_VIRGIN;

    bool inherit;
    const UNO_WaveformRow *row = GetWaveformRow(inherit, mainRow, subRow);

    // don't get the inheritFrom's status
    return (row ? row->GetTimingExpr(section, edgeIndex, (inherit ? 0 : status)) : 0);
}

//------------------------------------------------------------------------------
bool UNO_WaveformTable::SetRowCell(UNO_WaveformRow::WS_DataFields field,
                                   const char                    *val, 
                                   int                            mainRow,
                                   int                            subRow,
                                   UNO_WaveformRow::WS_Component  section,
                                   int                            edgeIndex)
{
    // inherited row is read-only
    UNO_WaveformRow *row = getWaveformRow(mainRow);
    if (!row || !row->IsLocal())
        return false;

    int  saveNumData = -1;
    bool ret = false;

    if (field == UNO_WaveformRow::WS_PINS) {
        if (subRow < 0) {
            ret = processPinGrpChange(mainRow, val, false);
            if (ret)
                row->UpdateAllSections();

            checkPinDefinitionDuplication();
            validateInheritedPins(row); // check descendants
        }
    }
    else {
        if (field == UNO_WaveformRow::WS_ALIAS) // save current NumData
            saveNumData = row->GetAliasNumData();

        if (subRow >= 0)
            row = getWaveformRow(mainRow, subRow);
        if (row)
            ret = row->SetCell(field, val, section, edgeIndex);
    }

    if (ret)
        switch (field) {
            case UNO_WaveformRow::WS_ROW_NAME:
                validateInheritedRowNames(row); // check descendants
                break;

            case UNO_WaveformRow::WS_ALIAS: {
                checkPinDefinitionDuplication();

                // revalidate if Alias NumData is smaller than before
                int numData = row->GetAliasNumData();
                if (numData >= 0 && numData < saveNumData)
                    validateAliasMap();

                // continue to next
            }

            default:
                chkHomogeneousStatus(mainRow);
                break;
        }

    return ret;
}

//------------------------------------------------------------------------------
bool UNO_WaveformTable::ContainsPinGroup(int mainRow) const
{
    bool  inherit;
    const UNO_WaveformRow *row = GetWaveformRow(inherit, mainRow);
    if (row) {
        EV_Pgid pgid = row->GetPgid();
        return (pgid.Valid() && pgid.IsGroup());
    }

    return false;
}

//------------------------------------------------------------------------------
bool UNO_WaveformTable::HasSection(int                           mainRow,
                                   int                           subRow,
                                   UNO_WaveformRow::WS_Component section) const
{
    bool  inherit;
    const UNO_WaveformRow *row = GetWaveformRow(inherit, mainRow, subRow);
    return (row ? row->HasSection(section) : false);
}

//------------------------------------------------------------------------------
int UNO_WaveformTable::GetNumMarkerEvents(int                           mainRow,
                                          int                           subRow,
                                          UNO_WaveformRow::WS_Component section) const
{
    bool  inherit;
    const UNO_WaveformRow *row = GetWaveformRow(inherit, mainRow, subRow);
    return (row ? row->GetNumMarkerEvents(section) : -1);
}

//------------------------------------------------------------------------------
UNO_WaveformTable::RowFormatSetStatus UNO_WaveformTable::GetFormatSelections(
                                            int                  mainRow,
                                            evWaveformFormatType type,
                                            EV_FormatFilter      filter,
                                            ConstCharPtrArray   &formatNames) const
{
    RowFormatSetStatus     status = Valid;
    bool                   inherit;
    const UNO_WaveformRow *row = GetWaveformRow(inherit, mainRow);
    if (row) {
        bool           multiple;
        UNO_FormatSet *formatSet = row->GetFormatSet(&multiple);
        if (formatSet)
            formatSet->GetFormatSelections(type, filter, formatNames);
        else // not found
            status = (multiple ? MultipleDefined : NotDefined);
    }
    else
        status = NotDefined;

    return status;
}

//------------------------------------------------------------------------------
evWaveformFormatType UNO_WaveformTable::GetSectionFormatType(UNO_WaveformRow::WS_Component section) const
{
    switch (section) {
        case UNO_WaveformRow::WSC_DRV: return evwft_DriveFormat;
        case UNO_WaveformRow::WSC_CMP: return evwft_CompareFormat;
    }
    return evwft_InvalidFormat;
}

//------------------------------------------------------------------------------
void UNO_WaveformTable::GetWaveform(int                           mainRow,
                                    int                           subRow,
                                    UNO_WaveformRow::WS_Component section,
                                    const EVO_PatSetup           *patSetup,
                                    WaveformData                 &waveform) const
{
    waveform.Zap();
    bool  inherit;
    const UNO_WaveformRow *row = GetWaveformRow(inherit, mainRow, subRow);
    if (row)
        row->GetWaveform(section, patSetup, waveform);
}

//------------------------------------------------------------------------------
double UNO_WaveformTable::GetMaxPeriod(const EVO_PatSetup *patSetup, ev_SiteNumber site) const
{
    // return T0 if no patSetup or not MTD
    if (!patSetup || patSetup->GetNumDigitalSlices() <= 1) {
        const Expr *t0 = GetPeriodExpr(Clocking::T0, PeriodInfo::Period);
        return (t0 ? t0->GetValue(site) : TR_NO_FLOAT);
    }

    // get period from patSetup if MTD
    bool   hasMax  = false;
    double max     = 0.0;
    int    numRows = GetNumMainRows();
    for (int main = 0; main < numRows; ++main) {
        int numSubRows = GetNumSubRows(main);
        for (int sub = 0; sub < numSubRows; ++sub) {
            bool  inherit;
            const UNO_WaveformRow *row = GetWaveformRow(inherit, main, sub);
            const Expr            *per = (row ? row->GetMaxPeriod(patSetup) : 0);
            if (per) {
               double val = per->GetValue(site);
               if (val > max)
                   max = val;
               hasMax = true;
            }
        }
    }

    return (hasMax ? max : TR_NO_FLOAT);
}

//------------------------------------------------------------------------------
bool UNO_WaveformTable::DeleteSection(int                           mainRow,
                                      int                           subRow,
                                      UNO_WaveformRow::WS_Component section)
{
    if (!IsLocal(mainRow)) // inherited row is read only
        return false;

    UNO_WaveformRow *row = getWaveformRow(mainRow, subRow);
    return (row ? row->DeleteSection(section) : false);
}

//------------------------------------------------------------------------------
UNO_AliasMap *UNO_WaveformTable::GetRowAliasMap(int mainRow, bool &multiple) const
{
    multiple = false;

    bool  inherit;
    const UNO_WaveformRow *row = GetWaveformRow(inherit, mainRow);
    return (row ? row->GetAliasMap(&multiple) : 0);
}

//------------------------------------------------------------------------------
bool UNO_WaveformTable::InsertInherit(int mainRow, const char *parentWFTable,
                                      const MainRows &rowList)
{
    if (mainRow < 0)
        return false;

    return insertInherit(mainRow, parentWFTable, rowList, false);
}

//------------------------------------------------------------------------------
bool UNO_WaveformTable::InsertInherit(int mainRow, const char *parentWFTable,
                                      const MainRowNames &parentRows)
{
    if (mainRow < 0)
        return false;

    return insertInherit(mainRow, parentWFTable, parentRows, false);
}

//------------------------------------------------------------------------------
bool UNO_WaveformTable::SetInherit(int mainRow, const char *parentWFTable, int parentMainRow)
{
    if (mainRow < 0 || !GetWaveformRow(mainRow))
        return false;

    MainRows rowList;
    rowList.push_back(parentMainRow);

    return insertInherit(mainRow, parentWFTable, rowList, true);
}

//------------------------------------------------------------------------------
bool UNO_WaveformTable::SetInherit(int mainRow, const char *parentWFTable,
                                   const std::string &parentMainRow)
{
    if (mainRow < 0 || !GetWaveformRow(mainRow))
        return false;

    MainRowNames rowNames;
    rowNames.push_back(parentMainRow);

    return insertInherit(mainRow, parentWFTable, rowNames, true);
}

//------------------------------------------------------------------------------
bool UNO_WaveformTable::InsertInherit(int mainRow, const char *waveformTable,
                                      const char *mainRowName)
{
    if (mainRow < 0 || !waveformTable || !mainRowName)
        return false;

    char err[512], buf[512];
    snprintf(err, 512, "%s cannot inherit %s.%s due to", 
             GetName(), waveformTable, mainRowName);

    // find the waveform table
    UNO_WaveformTable *table = findWaveformTableObj(waveformTable);
    if (!table || table == this) {
        snprintf(buf, 512, "%s invalid WaveformTable name.", err);
        tr_error_handler(ERR_EVERROR, PAT_SETUP, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buf);
        return false;
    }

    // find the main row of the name and inherit from it
    int numRows = table->GetNumMainRows();
    for (int idx = 0; idx < numRows; ++idx) {
        UNO_WaveformRow *row = table->getWaveformRow(idx);
        if (!row || !row->IsLocal())
            continue;

        const char *name = row->GetRowName();
        if (name && strcmp(name, mainRowName) == 0) // found
            return insertInherit(mainRow, row);
    }

    // row name not found
    snprintf(buf, 512, "%s invalid row tag name.", err);
    tr_error_handler(ERR_EVERROR, PAT_SETUP, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buf);
    return false;
}

//------------------------------------------------------------------------------
bool UNO_WaveformTable::insertInherit(int mainRow, const char *waveformTable,
                                      const MainRows &rowList, bool clear)
{
    UNO_WaveformTable *table = findWaveformTable(waveformTable, false);
    if (!table)
        return false;

    // inherit rows in rowList
    bool ret = true;
    for (MainRows::const_iterator itr = rowList.begin(); itr != rowList.end(); ++itr) {
        UNO_WaveformRow *row = table->ObtainWaveformRow(*itr);
        if (!row) {
            char buf[512];
            snprintf(buf, 512, "%s cannot inherit the undefined main row number %d "
                     "in WaveformTable %s.", GetName(), *itr, waveformTable);
            tr_error_handler(ERR_EVERROR, PAT_SETUP, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buf);
            continue;
        }

        if (!row->IsLocal()) { // inherited
            row = row->GetInheritsFrom();
            if (!row || &row->GetWaveformTable() == this)
                continue;
        }
        ret = insertInherit(mainRow++, row, clear) && ret;
    }

    return ret;
}

//------------------------------------------------------------------------------
bool UNO_WaveformTable::insertInherit(int mainRow, const char *waveformTable,
                                      const MainRowNames &rowNames, bool clear)
{
    UNO_WaveformTable *table = findWaveformTable(waveformTable, false);
    if (!table)
        return false;

    // inherit rows in rowNames
    bool ret = true;
    for (MainRowNames::const_iterator itr = rowNames.begin(); itr != rowNames.end(); ++itr) {
        std::string fullname = *itr;
        if (fullname.find('.') == std::string::npos) { // make full name
            std::ostringstream strm;
            strm << waveformTable << "." << fullname;
            fullname = strm.str();
        }

        UNO_WaveformRow *row = table->findRow(fullname.c_str());
        if (!row) {
            char buf[512];
            snprintf(buf, 512, "%s cannot inherit the undefined main row %s "
                     "in WaveformTable %s.", GetName(), (*itr).c_str(), waveformTable);
            tr_error_handler(ERR_EVERROR, PAT_SETUP, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buf);
            continue;
        }

        if (!row->IsLocal()) { // inherited
            row = row->GetInheritsFrom();
            if (!row || &row->GetWaveformTable() == this)
                continue;
        }
        ret = insertInherit(mainRow++, row, clear) && ret;
    }

    return ret;
}

//------------------------------------------------------------------------------
bool UNO_WaveformTable::insertInherit(int mainRow, UNO_WaveformRow *row, bool clear)
{
    const char *fullname = row->GetFullRowName(); // table.row
    char err[512], buf[512];
    snprintf(err, 512, "%s cannot inherit %s due to", GetName(), fullname);

    // check for duplicate name
    if (findRow(fullname)) {
        snprintf(buf, 512, "%s duplicate row tag name.", err);
        tr_error_handler(ERR_EVERROR, PAT_SETUP, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buf);
        return false;
    }

    EV_Pgid pgid = row->GetPgid();

    // check if has the same FormatSet
    if (row->GetFormatSet() != FindFormatSet(pgid)) {
        snprintf(buf, 512, "%s different FormatSets for the pins.", err);
        tr_error_handler(ERR_EVERROR, PAT_SETUP, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buf);
        return false;
    }

    // check if has the same AliasMap
    if (row->GetAliasMap() != FindAliasMap(pgid)) {
        snprintf(buf, 512, "%s different AliasMaps for the pins.", err);
        tr_error_handler(ERR_EVERROR, PAT_SETUP, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buf);
        return false;
    }

    // check for duplicate pins & alias
    if (duplicatePins(pgid, row->GetAliasChars(), (clear ? mainRow : -1))) {
        snprintf(buf, 512, "%s duplicate pins.", err);
        tr_error_handler(ERR_EVERROR, PAT_SETUP, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buf);
        return false;
    }

    if (clear) { // clear current data and inherit
        UNO_WaveformRow *main = ObtainWaveformRow(mainRow);
        if (main) {
            if (main->IsLocal()) {
                // delete current row & its subrows if not empty
                if (main->GetPinsExpr() || GetNumSubRows(mainRow) > 0) {
                    DeleteRow(mainRow);
                    InsertRow(mainRow);
                    main = ObtainWaveformRow(mainRow);
                }
                main->Inherit(row);
            }
            else // disinherit current row then inherit
                main->Inherit(row, true);
        }
    }
    else { // insert a new main row and inherit
        InsertRow(mainRow);
        UNO_WaveformRow *inserted = ObtainWaveformRow(mainRow);
        inserted->Inherit(row);
    }

    changeNotify(EVP_TS_Refresh_All);
    return true;
}
//------------------------------------------------------------------------------
UNO_WaveformTable *UNO_WaveformTable::findWaveformTable(const char *name,
                                                        bool        forInheritable) const
{
    UNO_WaveformTable *table = findWaveformTableObj(name);
    if (table && table != this)
        return table;

    char buf[512];
    if (forInheritable)
        snprintf(buf, 512, "Invalid WaveformTable name %s to get inheritable rows",
                 name ? name : "");
    else
        snprintf(buf, 512, "%s cannot inherit from %s WaveformTable %s",
                 GetName(), (!table ? "undefined" : ""), name ? name : "");

    tr_error_handler(ERR_EVERROR, PAT_SETUP, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buf);
    return 0;
}

//------------------------------------------------------------------------------
bool UNO_WaveformTable::Disinherit(int mainRow)
{
    UNO_WaveformRow *row = ObtainWaveformRow(mainRow);
    if (row) {
        row->Disinherit();
        changeNotify(EVP_TS_Refresh_All);
        return true;
    }
    return false;
}

//------------------------------------------------------------------------------
bool UNO_WaveformTable::MakeLocal(int mainRow)
{
    UNO_WaveformRow *row = ObtainWaveformRow(mainRow);
    if (row && row->MakeLocal()) {
        checkRowNameDuplication();
        changeNotify(EVP_TS_Refresh_All);
        return true;
    }
    return false;
}

//------------------------------------------------------------------------------
bool UNO_WaveformTable::IsLocal(int mainRow) const
{
    const UNO_WaveformRow *row = GetWaveformRow(mainRow);
    return (row ? row->IsLocal() : true);
}

//------------------------------------------------------------------------------
bool UNO_WaveformTable::GetInheritedRowInfo(int          mainRow,
                                            std::string &parentWFTable,
                                            int         &parentMainRow) const
{
    bool inherit;
    const UNO_WaveformRow *row = GetWaveformRow(inherit, mainRow);
    if (!row || !inherit)
        return false;

    parentWFTable = row->GetWaveformTable().GetName();
    parentMainRow = row->GetRowNum();
    return true;
}

//------------------------------------------------------------------------------
bool UNO_WaveformTable::GetInheritedRowInfo(int          mainRow,
                                            std::string &parentWFTable,
                                            std::string &parentMainRow) const
{
    bool inherit;
    const UNO_WaveformRow *row = GetWaveformRow(inherit, mainRow);
    if (!row || !inherit)
        return false;

    parentWFTable = row->GetWaveformTable().GetName();
    parentMainRow = row->GetRowName();
    return true;
}

//------------------------------------------------------------------------------
bool UNO_WaveformTable::GetInheritableRows(const char *parentWFTable,
                                           MainRows   &parentRowList) const
{
    parentRowList.clear();

    // find the waveform table
    const UNO_WaveformTable *table = findWaveformTable(parentWFTable, true);
    if (!table)
        return false;

    // add parentWFTable rows not inherited by me
    UNO_WaveformTable *thisTable = const_cast<UNO_WaveformTable *>(this);
    int numMainRows = table->GetNumMainRows();
    for (int idx = 0; idx < numMainRows; ++idx) {
        const UNO_WaveformRow *row = table->GetWaveformRow(idx);
        if (row && !thisTable->findRow(row->GetFullRowName())) // not found
            parentRowList.push_back(idx);
    }

    return true;
}

//------------------------------------------------------------------------------
bool UNO_WaveformTable::GetInheritableRows(const char   *parentWFTable,
                                           MainRowNames &parentRows) const
{
    parentRows.clear();

    // find the waveform table
    const UNO_WaveformTable *table = findWaveformTable(parentWFTable, true);
    if (!table)
        return false;

    // add parentWFTable rows not inherited by me
    UNO_WaveformTable *thisTable = const_cast<UNO_WaveformTable *>(this);
    int numMainRows = table->GetNumMainRows();
    for (int idx = 0; idx < numMainRows; ++idx) {
        bool inherit;
        const UNO_WaveformRow *row      = table->GetWaveformRow(inherit, idx);
        const char            *fullname = (row ? row->GetFullRowName() : 0);
        if (fullname && !thisTable->findRow(fullname)) // not found
            parentRows.push_back(inherit ? fullname : row->GetRowName());
    }

    return true;
}

//------------------------------------------------------------------------------
UNO_AliasMap *UNO_WaveformTable::GetAliasMap(int index) const
{
    WaveformObjAndPins *entry = getAliasMapObjAndPins(index);
    return (entry ? static_cast<UNO_AliasMap *>(entry->GetObject()) : 0);
}

//------------------------------------------------------------------------------
const char *UNO_WaveformTable::GetDefaultAliasMapName() const
{
    UNO_AliasMap *aliasMap = GetDefaultAliasMap();
    return (aliasMap ? aliasMap->GetName() : 0);
}

//------------------------------------------------------------------------------
const char *UNO_WaveformTable::GetAliasMapName(int index) const
{
    UNO_AliasMap *aliasMap = GetAliasMap(index);
    return (aliasMap ? aliasMap->GetName() : 0);
}

//------------------------------------------------------------------------------
const Expr *UNO_WaveformTable::GetAliasMapPins(int index) const
{
    WaveformObjAndPins *entry = getAliasMapObjAndPins(index);
    return (entry ? entry->GetPins() : 0);
}

//------------------------------------------------------------------------------
Expr *UNO_WaveformTable::GetAliasMapPinsExpr(int index) const
{
    WaveformObjAndPins *entry = getAliasMapObjAndPins(index);
    return (entry ? entry->GetPins() : 0);
}

//------------------------------------------------------------------------------
bool UNO_WaveformTable::SetDefaultAliasMap(const char *name)
{
    BaseSymbol *obj = 0;
    if (name && *name) {
        obj = findObj(name, EV_ALIAS_MAP);
        if (!obj)
            return false;
    }
    LTXC::UBI::Events::SendChangedEvent(this);

    return SetDefaultAliasMap(static_cast<UNO_AliasMap *>(obj), true);
}

//------------------------------------------------------------------------------
bool UNO_WaveformTable::SetDefaultAliasMap(UNO_AliasMap *aliasMap, bool validate)
{
    UNO_AliasMap *current = GetDefaultAliasMap();
    if (current)
        current->DelAncestor(this);

    if (aliasMap) {
        addAncestor(aliasMap, this);
        _defaultAliasMap = *aliasMap;
    }
    else // clear
        _defaultAliasMap.SetNull();

    if (validate) {
        validateDfltAliasMap();
        validateAliasMap(true);
    }

    return true;
}

//------------------------------------------------------------------------------
bool UNO_WaveformTable::SetAliasMap(int index, const char *name)
{
    BaseSymbol *obj = findObj(name, EV_ALIAS_MAP);
    if (obj && index >= 0 && index < GetNumAliasMaps()) {
        UNO_AliasMap *current = GetAliasMap(index);
        if (current)
            current->DelAncestor(this);

        addAncestor(obj, this);
        LTXC::UBI::Events::SendChangedEvent(this);
        _aliasMaps[index]->SetObject(obj);
        validateAliasMap(true);
        return true;
    }
    return false;
}

//------------------------------------------------------------------------------
bool UNO_WaveformTable::SetAliasMapPins(int index, const char *pins)
{
    if (index < 0 || index >= GetNumAliasMaps())
        return false;

    if (InAliasMapPins(pins, index)) {
        char buf[512];
        snprintf(buf, 512, "%s: Cannot set pins %s for AliasMap due to duplicates",
                 GetName(), pins);
        tr_error_handler(ERR_EVERROR, PAT_SETUP, ERR_TR, "ERROR_1_STR",
                         0, __FILE__, __LINE__, buf);
        return false;
    }

    _aliasMaps[index]->SetPins(pins);
    validateAliasMap(true);
    return true;
}

//------------------------------------------------------------------------------
int UNO_WaveformTable::AddAliasMap(const char *name)
{
    const BaseSymbol *obj = findObj(name, EV_ALIAS_MAP);
    if (!obj)
        return -1;

    int num = GetNumAliasMaps();
    WaveformObjAndPins *entry = new(BASE_SHARED_SHMINFO) WaveformObjAndPins(*this, obj);
    LTXC::UBI::Events::SendChangedEvent(this);    
    _aliasMaps[num] = *entry;
    return num;
}

//------------------------------------------------------------------------------
void UNO_WaveformTable::InsertAliasMap(int index)
{
    int num = GetNumAliasMaps();
    if (index < 0)
        index = 0;
    else if (index > num)
        index = num;

    if (index < num) // make a space
        _aliasMaps.Skootch(index);

    _aliasMaps[index] = new(BASE_SHARED_SHMINFO) WaveformObjAndPins(*this);
    LTXC::UBI::Events::SendChangedEvent(this);
}

//------------------------------------------------------------------------------
Expr *UNO_WaveformTable::AppendAliasMap(UNO_AliasMap *aliasMap)
{
    int num = GetNumAliasMaps();
    WaveformObjAndPins *entry =
            new(BASE_SHARED_SHMINFO) WaveformObjAndPins(*this, aliasMap, true);
    _aliasMaps[num] = *entry;
    return entry->GetPins();
}

//------------------------------------------------------------------------------
bool UNO_WaveformTable::DeleteAliasMap(int index, bool validate)
{
    WaveformObjAndPins *entry = getAliasMapObjAndPins(index);
    if (entry) {
        _aliasMaps.Squeeze(index);
        delete entry;

        if (validate)
            validateAliasMap();
        LTXC::UBI::Events::SendChangedEvent(this);
        return true;
    }
    return false;
}

//------------------------------------------------------------------------------
UNO_FormatSet *UNO_WaveformTable::GetFormatSet(int index) const
{
    WaveformObjAndPins *entry = getFormatSetObjAndPins(index);
    return (entry ? static_cast<UNO_FormatSet *>(entry->GetObject()) : 0);
}

//------------------------------------------------------------------------------
const char *UNO_WaveformTable::GetDefaultFormatSetName() const
{
    UNO_FormatSet *formatSet = GetDefaultFormatSet();
    return (formatSet ? formatSet->GetName() : 0);
}

//------------------------------------------------------------------------------
const char *UNO_WaveformTable::GetFormatSetName(int index) const
{
    UNO_FormatSet *formatSet = GetFormatSet(index);
    return (formatSet ? formatSet->GetName() : 0);
}

//------------------------------------------------------------------------------
const Expr *UNO_WaveformTable::GetFormatSetPins(int index) const
{
    WaveformObjAndPins *entry = getFormatSetObjAndPins(index);
    return (entry ? entry->GetPins() : 0);
}

//------------------------------------------------------------------------------
Expr *UNO_WaveformTable::GetFormatSetPinsExpr(int index) const
{
    WaveformObjAndPins *entry = getFormatSetObjAndPins(index);
    return (entry ? entry->GetPins() : 0);
}

//------------------------------------------------------------------------------
bool UNO_WaveformTable::SetDefaultFormatSet(const char *name)
{
    BaseSymbol *obj = 0;
    if (name && *name) {
        obj = findObj(name, EV_FORMAT_SET);
        if (!obj)
            return false;
    }
    LTXC::UBI::Events::SendChangedEvent(this);

    return SetDefaultFormatSet(static_cast<UNO_FormatSet *>(obj), true);
}

//------------------------------------------------------------------------------
bool UNO_WaveformTable::SetDefaultFormatSet(UNO_FormatSet *formatSet, bool validate)
{
    UNO_FormatSet *current = GetDefaultFormatSet();
    if (current)
        current->DelAncestor(this);

    if (formatSet) {
        addAncestor(formatSet, this);
        _defaultFormatSet = *formatSet;
    }
    else // clear
        _defaultFormatSet.SetNull();

    if (validate) {
        validateDfltFormatSet();
        validateFormatSet();
    }

    return true;
}

//------------------------------------------------------------------------------
bool UNO_WaveformTable::SetFormatSet(int index, const char *name)
{
    BaseSymbol *obj = findObj(name, EV_FORMAT_SET);
    if (obj && index >= 0 && index < GetNumFormatSets()) {
        UNO_FormatSet *current = GetFormatSet(index);
        if (current)
            current->DelAncestor(this);

        addAncestor(obj, this);
        LTXC::UBI::Events::SendChangedEvent(this);
        _formatSets[index]->SetObject(obj);
        validateFormatSet();
        return true;
    }
    return false;
}

//------------------------------------------------------------------------------
bool UNO_WaveformTable::SetFormatSetPins(int index, const char *pins)
{
    if (index < 0 || index >= GetNumFormatSets())
        return false;

    if (InFormatSetPins(pins, index)) {
        char buf[512];
        snprintf(buf, 512, "%s: Cannot set pins %s for FormatSet due to duplicates",
                 GetName(), pins);
        tr_error_handler(ERR_EVERROR, PAT_SETUP, ERR_TR, "ERROR_1_STR",
                         0, __FILE__, __LINE__, buf);
        return false;
    }

    _formatSets[index]->SetPins(pins);
    validateFormatSet();
    return true;
}

//------------------------------------------------------------------------------
int UNO_WaveformTable::AddFormatSet(const char *name)
{
    const BaseSymbol *obj = findObj(name, EV_FORMAT_SET);
    if (!obj)
        return -1;

    int num = GetNumFormatSets();
    WaveformObjAndPins *entry = new(BASE_SHARED_SHMINFO) WaveformObjAndPins(*this, obj);
    LTXC::UBI::Events::SendChangedEvent(this);
    _formatSets[num] = *entry;
    return num;
}

//------------------------------------------------------------------------------
void UNO_WaveformTable::InsertFormatSet(int index)
{
    int num = GetNumFormatSets();
    if (index < 0)
        index = 0;
    else if (index > num)
        index = num;

    if (index < num)
        _formatSets.Skootch(index);

    _formatSets[index] = new(BASE_SHARED_SHMINFO) WaveformObjAndPins(*this);
    LTXC::UBI::Events::SendChangedEvent(this);
}

//------------------------------------------------------------------------------
Expr *UNO_WaveformTable::AppendFormatSet(UNO_FormatSet *formatSet)
{
    int num = GetNumFormatSets();
    WaveformObjAndPins *entry =
            new(BASE_SHARED_SHMINFO) WaveformObjAndPins(*this, formatSet, true);
    _formatSets[num] = *entry;
    return entry->GetPins();
}

//------------------------------------------------------------------------------
bool UNO_WaveformTable::DeleteFormatSet(int index, bool validate)
{
    WaveformObjAndPins *entry = getFormatSetObjAndPins(index);
    if (entry) {
        _formatSets.Squeeze(index);
        delete entry;

        if (validate)
            validateFormatSet();
        LTXC::UBI::Events::SendChangedEvent(this);
        return true;
    }
    return false;
}

//------------------------------------------------------------------------------
UNO_AliasMap *UNO_WaveformTable::FindAliasMap(const EV_Pgid pgid) const
{
    if (!pgid.Valid())
        return 0;

    UNO_AliasMap *aliasMap = 0;
    int numAliasMaps = GetNumAliasMaps();
    for (int idx = 0; idx < numAliasMaps; ++idx) {
        if (pgid.HasIntersection(getPgid(GetAliasMapPinsExpr(idx)))) {
            if (aliasMap) // found different aliasMap
                return 0;
            aliasMap = GetAliasMap(idx);
        }
    }

    // return default if not found in the list
    return (aliasMap ? aliasMap : GetDefaultAliasMap());
}

//------------------------------------------------------------------------------
UNO_FormatSet *UNO_WaveformTable::FindFormatSet(const EV_Pgid pgid) const
{
    if (!pgid.Valid())
        return 0;

    UNO_FormatSet *formatSet = 0;
    int numFormatSets = GetNumFormatSets();
    for (int idx = 0; idx < numFormatSets; ++idx) {
        if (pgid.HasIntersection(getPgid(GetFormatSetPinsExpr(idx)))) {
            if (formatSet) // found different formatSet
                return 0;
            formatSet = GetFormatSet(idx);
        }
    }

    // return default if not found in the list
    return (formatSet ? formatSet : GetDefaultFormatSet());
}

//------------------------------------------------------------------------------
bool UNO_WaveformTable::InAliasMapPins(const char *pins, int skipIdx) const
{
    if (!pins || !*pins)
        return false;

    Expr expr(pins);
    expr.FixType(EXPR_PIN);
    EV_Pgid pgid = getPgid(&expr);

    int num = GetNumAliasMaps();
    for (int idx = 0; idx < num; ++idx) {
        if (idx != skipIdx && pgid.HasIntersection(getPgid(GetAliasMapPinsExpr(idx))))
            return true;
    }

    return false;
}

//------------------------------------------------------------------------------
bool UNO_WaveformTable::InFormatSetPins(const char *pins, int skipIdx) const
{
    if (!pins || !*pins)
        return false;

    Expr expr(pins);
    expr.FixType(EXPR_PIN);
    EV_Pgid pgid = getPgid(&expr);

    int num = GetNumFormatSets();
    for (int idx = 0; idx < num; ++idx) {
        if (idx != skipIdx && pgid.HasIntersection(getPgid(GetFormatSetPinsExpr(idx))))
            return true;
    }

    return false;
}

//------------------------------------------------------------------------------
void UNO_WaveformTable::ResolveLoad()
{
    createSubRows();
    checkRowNameDuplication();
    validateDfltAliasMap();
    validateDfltFormatSet();
    validateAliasMap();
    validateFormatSet();
    checkPinDefinitionDuplication();
}

//------------------------------------------------------------------------------
UNO_WaveformRow *UNO_WaveformTable::AppendSubRow(UNO_WaveformRow &main, const char *pins)
{
    if (!main.IsMainRow() || !pins || !*pins)
        return 0;

    const EV_Pgid pgid = main.GetPgid();
    if (!pgid.Valid() || !pgid.IsGroup())
        return 0;

    // create subrow if found the pins in the main row
    int  numPins;
    int *pinlist = pgid.GetPinList(numPins);
    for (int idx = 0; idx < numPins; ++idx) {
        EV_Pgid pin = pinlist[idx];
        if (pin.Valid() && strcmp(pin.GetName(), pins) == 0) // found the pins
            return ObtainWaveformRow(main.GetRowNum(), idx, true);
    }

    return 0;
}

//------------------------------------------------------------------------------
std::set<BaseSymbol*> UNO_WaveformTable::GetInheritsFrom() const
{
    std::set<BaseSymbol*> inherits;
    int numMainRows = GetNumMainRows();
    for (int main = 0; main < numMainRows; ++main) {
        bool  inherit;
        const UNO_WaveformRow *row = GetWaveformRow(inherit, main);
        if (inherit && row)
            inherits.insert(&row->GetWaveformTable());
    }
    return inherits;
}

//------------------------------------------------------------------------------
void UNO_WaveformTable::createSubRows()
{
    int num = GetNumMainRows();
    for (int main = 0; main < num; ++main) {
        UNO_WaveformRow *row = getWaveformRow(main);
        if (!row || !row->IsLocal()) // inherited
            continue;

        row->UpdateSections(); // update main row sections

        const EV_Pgid pgid = row->GetPgid();
        if (!pgid.Valid() || !pgid.IsGroup())
            continue;

        // create per-pin sub rows if not exist
        int  mainIdx = row->GetRowNum();
        int  numPins;
        int *pins = pgid.GetPinList(numPins);
        for (int idx = 0; idx < numPins; ++idx) {
            EV_Pgid pin = pins[idx];
            if (!pin.Valid())
                continue;

            UNO_WaveformRow *sub = ObtainWaveformRow(mainIdx, idx);
            if (!sub) { // create if not exist
                sub = ObtainWaveformRow(mainIdx, idx, true);
                if (sub) sub->SetPins(pin.GetName());
            }
            if (sub)
                sub->UpdateSections();
        }
    }
}

//------------------------------------------------------------------------------
WaveformObjAndPins *UNO_WaveformTable::getAliasMapObjAndPins(int index) const
{
    return (index >= 0 && index < GetNumAliasMaps() ? _aliasMaps[index].dref() : 0);
}

//------------------------------------------------------------------------------
WaveformObjAndPins *UNO_WaveformTable::getFormatSetObjAndPins(int index) const
{
    return (index >= 0 && index < GetNumFormatSets() ? _formatSets[index].dref() : 0);
}

//------------------------------------------------------------------------------
void UNO_WaveformTable::doNotify(EVP_TimeSetEvent events)
{
    Notify(EV_INTERTOOL, (int16)(events & EVP_TS_UIToolEvents),
                         (events & EVP_TS_Refresh_All) != 0);
}

//------------------------------------------------------------------------------
bool UNO_WaveformTable::HasErrors() const
{
    if (_validateDfltFormatSet)
        const_cast<UNO_WaveformTable *>(this)->validateDfltFormatSet();

    return (_stat & ResolveErrors) != 0;
}

//------------------------------------------------------------------------------
void UNO_WaveformTable::setStatus(WS_Flags flag)
{
    _stat = static_cast<WS_Flags>(_stat | flag);
}

//------------------------------------------------------------------------------
void UNO_WaveformTable::clearStatus(WS_Flags flag)
{
    _stat = static_cast<WS_Flags>(_stat & ~flag);
}


//------------------------------------------------------------------------------
// UNO_WaveformTable::PeriodInfo Class
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
UNO_WaveformTable::PeriodInfo::PeriodInfo(const UNO_WaveformTable &par, Clocking::Clock type) :
    _parent(par),
    _type(type),
    _exprStatus(EV_PS_CELL_VIRGIN),
    _expr(),
    _perExpr(),
    _freqExpr()
{
    _genLocalExprs();
}

//------------------------------------------------------------------------------
UNO_WaveformTable::PeriodInfo::PeriodInfo(const UNO_WaveformTable &par, UNO_WaveformTable::PeriodInfo &rhs) :
    _parent(par),
    _type(rhs._type),
    _exprStatus(rhs._exprStatus),
    _expr(),
    _perExpr(),
    _freqExpr()
{
    Expr *rhs_ee = rhs._expr.dref();
    const SharedString *ee_SS = EV_CURTP->GetSharedStringTable().Submit(EV_UWAVEFORM_TABLE, GetName());
    Expr *ee = new(BASE_SHARED_SHMINFO) Expr(*rhs_ee, par, ee_SS);
    SetCellExpr(Base, *ee);

    _genLocalExprs();
}

//------------------------------------------------------------------------------
UNO_WaveformTable::PeriodInfo::~PeriodInfo()
{
    Zap();
}

//------------------------------------------------------------------------------
const char *UNO_WaveformTable::PeriodInfo::GetName() const
{
    return getClockName(_type);
}

//------------------------------------------------------------------------------
void UNO_WaveformTable::PeriodInfo::Zap()
{
    Expr *ee = _expr.dref();
    if (ee != NULL) {
        delete ee;
        _expr.SetNull();
    }
    ee = _perExpr.dref();
    if (ee != NULL) {
        delete ee;
        _perExpr.SetNull();
    }
    ee = _freqExpr.dref();
    if (ee != NULL) {
        delete ee;
        _freqExpr.SetNull();
    }
    _exprStatus = EV_PS_CELL_VIRGIN;
}

//------------------------------------------------------------------------------
void UNO_WaveformTable::PeriodInfo::DebugDump(FILE* file, int indent) const
{
    const char *name = GetName();
    const Expr *ee = _expr.dref();
    if (ee != NULL) fprintf(file, "%s  %s     = %s\n", EV_NS(Indent(indent)), name, EV_NS(ee->Id()));
    ee = _perExpr.dref(); 
    if (ee != NULL) fprintf(file, "%s  %sPer  = %s\n", EV_NS(Indent(indent)), name, EV_NS(ee->Id()));
    ee = _freqExpr.dref(); 
    if (ee != NULL) fprintf(file, "%s  %sFreq = %s\n", EV_NS(Indent(indent)), name, EV_NS(ee->Id()));
}

//------------------------------------------------------------------------------
void UNO_WaveformTable::PeriodInfo::SetCellStatus(evPS_CellStatus bits, bool force) 
{
    if (force) _exprStatus = bits;
    else       _exprStatus = ((evPS_CellStatus) (_exprStatus | bits));
}

//------------------------------------------------------------------------------
void UNO_WaveformTable::PeriodInfo::ResetCellStatus(evPS_CellStatus bits)
{
    _exprStatus = ((evPS_CellStatus) (_exprStatus & ~bits));
}

//------------------------------------------------------------------------------
bool UNO_WaveformTable::PeriodInfo::SetCell(UNO_WaveformTable::PeriodInfo::DataField field, const char *data)
{
    if (field != Base) return false;

    Expr *ee = _expr.dref();
    if (ee != NULL) {
        bool changed(false);
        if ((data == 0) || (data[0] == 0)) { //  cut operation
            ee->Change("");    // reset Expr
            SetCellStatus(EV_PS_CELL_VIRGIN, TRUE);
            changed = true;
        }
        else if ((ee->GetString() == NULL) || // set operation
                 (strcmp(ee->GetString(), data) != 0)) {
            ee->Change(data);
            SetCellStatus(EV_PS_CELL_USER_DEFINED);
            changed = true;
        }

        if (changed)
            GetWaveformTable().changeNotify(EVP_TS_T0_Changed);
    }
    return true;
}

//------------------------------------------------------------------------------
bool UNO_WaveformTable::PeriodInfo::SetCellExpr(UNO_WaveformTable::PeriodInfo::DataField field, const ExprPtr &exp)
{
    if (field != Base) return false;

    _expr = exp;
    if (exp.dref() != NULL) SetCellStatus(EV_PS_CELL_USER_DEFINED);
    else                  ResetCellStatus(EV_PS_CELL_USER_DEFINED);

    GetWaveformTable().changeNotify(EVP_TS_T0_Changed);
    return true;
}

//------------------------------------------------------------------------------
const Expr *UNO_WaveformTable::PeriodInfo::GetCellExpr(UNO_WaveformTable::PeriodInfo::DataField field, evPS_CellStatus *stat) const
{
    if (field == Base) {
        if (stat != NULL) *stat = _exprStatus;
        return _expr.dref();
    }
    if (stat != NULL) *stat = EV_PS_CELL_VIRGIN; 

    if (field == Freq)   return _freqExpr.dref(); 
    if (field == Period) return _perExpr.dref(); 
    return 0;
}

//------------------------------------------------------------------------------
void UNO_WaveformTable::PeriodInfo::_genLocalExprs()
{
    std::string name(GetName());
    EV_String buff;
    Expr *user = _expr.dref();
    if (user == NULL) {
        const SharedString *ee_SS = EV_CURTP->GetSharedStringTable().Submit(EV_UWAVEFORM_TABLE, name.c_str());
        user = new(BASE_SHARED_SHMINFO) Expr(GetWaveformTable(), ee_SS);
        user->FixType(EXPR_ANY_REAL);
        SetCellExpr(Base, *user);
    }
    Expr *ee = _freqExpr.dref();
    if (ee == NULL) {
        const SharedString *ee_SS = EV_CURTP->GetSharedStringTable().Submit(EV_UWAVEFORM_TABLE, (name+"Freq").c_str());
        ee = new(BASE_SHARED_SHMINFO) Expr(GetWaveformTable(), ee_SS);
        ee->FixType(ExprType("Hz"));
        buff.sprintf("evConvertToFrequency(%s)", user->GetName(0, TRUE));
        ee->Change(buff.getString());
        _freqExpr = *ee;
    }
    ee = _perExpr.dref();
    if (ee == NULL) {
        const SharedString *ee_SS = EV_CURTP->GetSharedStringTable().Submit(EV_UWAVEFORM_TABLE, (name+"Per").c_str());
        ee = new(BASE_SHARED_SHMINFO) Expr(GetWaveformTable(), ee_SS);
        ee->FixType(ExprType("S"));
        buff.sprintf("evConvertToPeriod(%s)", user->GetName(0, TRUE));
        ee->Change(buff.getString());
        _perExpr = *ee;
    }
}


//------------------------------------------------------------------------------
// WaveformObjAndPins Class
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
WaveformObjAndPins::WaveformObjAndPins(const UNO_WaveformTable &parent,
                                       const BaseSymbol *object, bool createPins)
        : BaseSharedObject(), _parent(parent), _obj(object)
{
    if (createPins)
        CreatePinsExpr();

    if (object)
        addAncestor(GetObject(), _parent.dref());
}

//------------------------------------------------------------------------------
WaveformObjAndPins::WaveformObjAndPins(const UNO_WaveformTable &parent,
                                       const WaveformObjAndPins &entry)
        : BaseSharedObject(), _parent(parent), _obj(entry._obj)
{
    CreatePinsExpr(entry.GetPins());
    addAncestor(GetObject(), _parent.dref());
}

//------------------------------------------------------------------------------
WaveformObjAndPins::~WaveformObjAndPins()
{
    delete _pins.dref();

    BaseSymbol *obj = GetObject();
    if (obj)
        obj->DelAncestor(_parent.dref());
}

//------------------------------------------------------------------------------
void WaveformObjAndPins::SetPins(const char *pins)
{
    Expr *expr = _pins.dref();
    if (!pins || *pins == 0) { // clear
        if (expr) {
            expr->Change("");
            expr->SetStatusFlag(SYSTEM_DEFAULTED_VALUE);
        }
    }
    else {
        if (!expr)
            expr = CreatePinsExpr(); 
        expr->Change(pins);
    }
}

//------------------------------------------------------------------------------
Expr *WaveformObjAndPins::CreatePinsExpr(Expr *other)
{
    Expr *expr;
    if (other)
        expr = new(BASE_SHARED_SHMINFO) Expr(*other, *_parent.dref());
    else {
        expr = new(BASE_SHARED_SHMINFO) Expr(*_parent.dref());
        expr->SetStatusFlag(SYSTEM_DEFAULTED_VALUE);
    }

    expr->FixType(EXPR_PIN);
    _pins = *expr;
    return expr;
}
