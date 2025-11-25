////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2012
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include <sstream>
#include "PatSetup.hxx"
#include "PatternGroup.hxx"
#include "UNO_WaveformTable.h"
#include "EVRegExpr.hxx"

using namespace std;

//------------------------------------------------------------------------------
namespace {
    const char *Events = "Events"; // event based format name
    const char *Entry  = "Entry";  // entry name

    inline bool eventBased(const char *name) { return (name && strcmp(name, Events) == 0); }

    const char *wsTypeName(UNO_WaveformRow::WS_Component component, bool full = true) {
        switch (component) {
          case UNO_WaveformRow::WSC_DRV: return (full ? "Drive"   : "D");
          case UNO_WaveformRow::WSC_CMP: return (full ? "Compare" : "C"); 
          default: return ("Invalid");
        }
    }

    inline void setCellBits(evPS_CellStatus &stat, evPS_CellStatus bits) {
        stat = (evPS_CellStatus) (stat | bits);
    }

    inline void resetCellBits(evPS_CellStatus &stat, evPS_CellStatus bits) {
        stat = ((bits == EV_PS_CELL_VIRGIN) ? bits // Clear bits if virign,
                : (evPS_CellStatus) (stat & ~bits)); // Otherwise mask out selected bits.
    }

    inline const char *safeStr(const char *val)  { return (val ? val : ""); }
    inline bool        emptyStr(const char *val) { return (!val || !*val); }

    bool renameNamedExpr(UNO_WaveformTable &wtbl, Expr &expr, const char *name1, const char *name2) {
        bool ret = true;
        if (name1 && name2) {
            // We have to do this in two steps, first ReName all expression name
            // second RenameParameter which will do all referenced expression changes
            char oldName[1024];
            snprintf(oldName, 1024, "%s", expr.GetName());
            const SharedString *name1SStr = EV_CURTP->GetSharedStringTable().Submit(EV_UWAVEFORM_TABLE, name1);
            const SharedString *name2SStr = EV_CURTP->GetSharedStringTable().Submit(EV_UWAVEFORM_TABLE, name2);
            ret = expr.ReName(wtbl, name1SStr, name2SStr, 0, 0, 0, true); // true to rename unamed expr
            const char *wName(wtbl.GetName());
            if (!wName) wName = "";
            int wLen(strlen(wName));
            char buff[1024];
            snprintf(buff, 1024, "%s.%s.%s", wName, name1, name2);
            /*int count =*/ expr.RenameParameter(oldName, buff);
            /*count =*/ expr.RenameParameter  ((oldName + wLen), (buff + wLen));
        }
        return ret;
    }

    inline bool sameType(UNO_WaveformRow::WS_Component wtype, evWaveformFormatType etype) {
        return (wtype == UNO_WaveformRow::WSC_DRV && etype == evwft_DriveFormat ||
                wtype == UNO_WaveformRow::WSC_CMP && etype == evwft_CompareFormat);
    }

    inline bool sameStr(const char *str, const char *str2) {
        return (emptyStr(str) && emptyStr(str2) || (str && str2 && strcmp(str, str2) == 0));
    }

    inline bool multiTimeDomain(const EVO_PatSetup *patSetup) {
        return (patSetup && patSetup->GetNumDigitalSlices() > 1);
    }
}


//------------------------------------------------------------------------------
// UNO_WaveformRow Class
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
UNO_WaveformRow::UNO_WaveformRow(const UNO_WaveformTable &par, int rIdx, int mIdx):
    _parent(par),
    _uid(-1),
    _rowIndex(rIdx),
    _mainIndex(mIdx),
    _nameStat(EV_PS_CELL_VIRGIN),
    _pins(),
    _pinsStat(EV_PS_CELL_VIRGIN),
    _aliasStat(EV_PS_CELL_VIRGIN),
    _iofmtRef(UNWF_IO_INVALID),
    _iofmtStat(EV_PS_CELL_VIRGIN),
    _multiFormatSet(false),
    _multiAliasMap(false),
    _inheritMgr(this)
{
    _uid = EV_CURTP->RegisterWaveformRowObject(this);
}

//------------------------------------------------------------------------------
UNO_WaveformRow::UNO_WaveformRow(const UNO_WaveformTable &par, const UNO_WaveformRow &rhs):
    _parent(par),
    _uid(-1),
    _rowIndex(rhs._rowIndex),
    _mainIndex(rhs._mainIndex),
    _rowName(rhs._rowName, BASE_SHARED_SHMINFO),
    _nameStat(rhs._nameStat),
    _pins(),
    _pinsStat(EV_PS_CELL_VIRGIN),
    _aliasChars(rhs._aliasChars, BASE_SHARED_SHMINFO),
    _aliasStat(rhs._aliasStat),
    _iofmtRef(rhs._iofmtRef),
    _iofmtStat(rhs._iofmtStat),
    _multiFormatSet(false),
    _multiAliasMap(false),
    _inheritMgr(this)
{
    _uid = EV_CURTP->RegisterWaveformRowObject(this);

    // update inherit manager
    UNO_WaveformRow *from = rhs.GetInheritsFrom();
    if (from) {
        _inheritMgr.Inherit(from);
        return;
    }

    const Expr *ee(rhs.GetPinsExpr());
    if (ee) SetPins(ee->GetString());         // SetPins need _uid

    // SetPins will change/set ObjStatus and PinStatus, therefore copy them
    _pinsStat = rhs._pinsStat;

    WSSection *rhsSec(0);
    if ((rhsSec = rhs._drvSection.dref()) != 0)
        _drvSection = *new(BASE_SHARED_SHMINFO) WSSection(*this, *rhsSec); 

    if ((rhsSec = rhs._cmpSection.dref()) != 0)
        _cmpSection = *new(BASE_SHARED_SHMINFO) WSSection(*this, *rhsSec); 
}

//------------------------------------------------------------------------------
void UNO_WaveformRow::Copy(const UNO_WaveformRow &rhs)
{
    // generate a new name if the name already exists
    std::string name = GetWaveformTable().generateRowName(rhs.GetRowName());
    _rowName.strcpy(name.c_str(), BASE_SHARED_SHMINFO);

    const char *alias = rhs.GetAliasChars();
    if (alias)
        _aliasChars.strcpy(alias, BASE_SHARED_SHMINFO);

    _nameStat  = rhs._nameStat;
    _aliasStat = rhs._aliasStat,
    _iofmtRef  = rhs._iofmtRef;
    _iofmtStat = rhs._iofmtStat;

    const Expr *ee(rhs.GetPinsExpr());
    if (ee) SetPins(ee->GetString());

    // SetPins will change/set ObjStatus and PinStatus, therefore copy them
    _pinsStat = rhs._pinsStat;

    WSSection *rhsSec(0);
    if ((rhsSec = rhs._drvSection.dref()) != 0)
        _drvSection = *new(BASE_SHARED_SHMINFO) WSSection(*this, *rhsSec); 

    if ((rhsSec = rhs._cmpSection.dref()) != 0)
        _cmpSection = *new(BASE_SHARED_SHMINFO) WSSection(*this, *rhsSec); 
}

//------------------------------------------------------------------------------
UNO_WaveformRow::~UNO_WaveformRow()
{
    EV_CURTP->UnRegisterWaveformRowObject(this);
    _uid = -1;
    Zap();
}

//------------------------------------------------------------------------------
void UNO_WaveformRow::Zap()
{
    _rowName.free();
    _rowName.SetNull();

    Expr *ee(_pins.dref());
    if (ee) delete ee;
    _pins.SetNull();

    _aliasChars.free();
    _aliasChars.SetNull();

    WSSection *sec(_drvSection.dref());
    if (sec != 0) delete sec;
    _drvSection.SetNull();
    sec = _cmpSection.dref();
    if (sec != 0) delete sec;
    _cmpSection.SetNull();
}

//------------------------------------------------------------------------------
void UNO_WaveformRow::DebugDump(FILE* file, int indent) const
{
    const Expr *pins = GetPinsExpr();
    fprintf(file, "%sRow: ID: %d, MainIndex: %d, RowIndex: %d, "
                  "Name: %s (0x%x), Pins: %s (0x%x), "
                  "Alias: %s (0x%x), IOFormat: %s (0x%x), "
                  "MultiFormatSet: %s, MultiAliasMap: %s\n",
                  EV_NS(Indent(indent)), _uid, _mainIndex, _rowIndex,
                  GetRowName(), _nameStat,
                  (pins ? EV_NS(pins->Id()) : "NULL"), _pinsStat,
                  GetAliasChars(), _aliasStat, 
                  UNO_WaveformFormat::GetVariationString(_iofmtRef), _iofmtStat,
                  (_multiFormatSet ? "true" : "false"), (_multiAliasMap ? "true" : "false"));

    const WSSection *drv = _drvSection.dref();
    if (drv)
        drv->DebugDump(file, indent);

    const WSSection *cmp = _cmpSection.dref();
    if (cmp)
        cmp->DebugDump(file, indent);

    _inheritMgr.DebugDump(file, indent);
}

//------------------------------------------------------------------------------
const UNO_WaveformRow *UNO_WaveformRow::GetMainRow() const
{
    if (!_mainIndex) return 0;
    return GetWaveformTable().GetRawRow(_mainIndex);
}

//------------------------------------------------------------------------------
int UNO_WaveformRow::GetRowNum() const
{
    if (!_mainIndex) return _parent.dref()->findRowByTableIndex(_rowIndex, true); // Return mainRow Id.
    return _parent.dref()->findRowByTableIndex(_rowIndex, false); // Return subRow .
}

//------------------------------------------------------------------------------
bool UNO_WaveformRow::ContainsLocalData(bool timOnly) const
{
    const WSSection *sec;
    if (((sec = GetSection(WSC_DRV))!=0) && sec->ContainsLocalData(timOnly)) return true;
    if (((sec = GetSection(WSC_CMP))!=0) && sec->ContainsLocalData(timOnly)) return true;
    if ((_aliasStat  & EV_PS_CELL_USER_DEFINED) == EV_PS_CELL_USER_DEFINED) return true;
    if ((_iofmtStat  & EV_PS_CELL_USER_DEFINED) == EV_PS_CELL_USER_DEFINED) return true;
    return false;
}

//------------------------------------------------------------------------------
void UNO_WaveformRow::SetCellStatus(UNO_WaveformRow::WS_DataFields field, evPS_CellStatus bits)
{
    switch (field) {
    case WS_ALIAS:    setCellBits(_aliasStat, bits); break;
    case WS_IOFORMAT: setCellBits(_iofmtStat, bits); break;
    case WS_PINS:     setCellBits(_pinsStat,  bits); break;
    case WS_ROW_NAME: setCellBits(_nameStat,  bits); break;

    case WS_FORMAT: {
        WSSection *drv = GetSection(WSC_DRV);
        if (drv)
            drv->SetCellStatus(field, bits);
        WSSection *cmp = GetSection(WSC_CMP);
        if (cmp)
            cmp->SetCellStatus(field, bits);
        break;
    }
    default: break;
    }
}

//------------------------------------------------------------------------------
void UNO_WaveformRow::ResetCellStatus(UNO_WaveformRow::WS_DataFields field, evPS_CellStatus bits)
{
    switch (field) {
    case WS_ALIAS:    resetCellBits(_aliasStat, bits); break;
    case WS_IOFORMAT: resetCellBits(_iofmtStat, bits); break;
    case WS_PINS:     resetCellBits(_pinsStat,  bits); break;
    case WS_ROW_NAME: resetCellBits(_nameStat,  bits); break;

    case WS_FORMAT: {
        WSSection *drv = GetSection(WSC_DRV);
        if (drv)
            drv->ResetCellStatus(field, bits);
        WSSection *cmp = GetSection(WSC_CMP);
        if (cmp)
            cmp->ResetCellStatus(field, bits);
        break;
    }
    default: break;
    }
}

//------------------------------------------------------------------------------
EV_Pgid UNO_WaveformRow::GetPgid() const
{
    const Expr *ee(_pins.dref());
    if (!ee)
        return (EV_Pgid::NIL);

    return EV_Pgid(ee->GetPgid());
}

//------------------------------------------------------------------------------
const Expr* UNO_WaveformRow::GetPinsExpr(evPS_CellStatus *stat) const
{
    const Expr *ee(_pins.dref());
    if (stat) *stat = (ee ? _pinsStat : EV_PS_CELL_VIRGIN);
    return ee;
}

//------------------------------------------------------------------------------
const char* UNO_WaveformRow::GetPinsName(evPS_CellStatus *stat) const
{
    const Expr *ee(GetPinsExpr(stat));
    if (ee) return ee->GetString();
    return 0;
}

//------------------------------------------------------------------------------
const char* UNO_WaveformRow::GetRowName(evPS_CellStatus *stat) const
{
    const char* value(_rowName.dref());
    if (stat) *stat = (value ? _nameStat : EV_PS_CELL_VIRGIN);
    return value;
}

//------------------------------------------------------------------------------
const char* UNO_WaveformRow::GetAliasChars(evPS_CellStatus *stat) const
{
    const char* value = 0;
    if (IsSubRow()) {
        const UNO_WaveformRow *row = GetMainRow();
        if (row)
            value = row->GetAliasChars();
    }
    else
        value = _aliasChars.dref();

    if (stat) *stat = (value ? _aliasStat : EV_PS_CELL_VIRGIN);
    return value;
}

//------------------------------------------------------------------------------
const char *UNO_WaveformRow::GetAliasChars(WS_Component section, evPS_CellStatus *stat) const
{
    const UNO_AliasMap *aliasMap = 0;
    const char         *chars    = 0;
    if (IsSubRow()) {
        const UNO_WaveformRow *row = GetMainRow();
        if (row) {
            chars = row->GetAliasChars(stat);
            if (section != WSC_LAST_FMT)
                aliasMap = row->GetAliasMap();
        }
    }
    else {
        chars = _aliasChars.dref();
        if (section != WSC_LAST_FMT)
            aliasMap = GetAliasMap();
    }

    if (stat) *stat = (chars ? _aliasStat : EV_PS_CELL_VIRGIN);

    if (!aliasMap || !chars || !*chars)
        return chars;

    // get by section type
    std::string buf;
    int len = strlen(chars);
    for (int idx = 0; idx < len; ++idx) {
        UNAM_DIR dir = aliasMap->GetAliasDirection(chars[idx]);
        if (section == WSC_DRV && (dir == UNAM_DIR_INPUT || dir == UNAM_DIR_BOTH))
            buf += chars[idx];
        else if (section == WSC_CMP &&
                 (dir == UNAM_DIR_OUTPUT || dir == UNAM_DIR_BOTH || dir == UNAM_DIR_MASK))
            buf += chars[idx];
    }

    if (buf.empty())
        return 0;
    return EV_Buffer::Submit(buf.c_str());
}

//------------------------------------------------------------------------------
const char* UNO_WaveformRow::GetIOFormat(evPS_CellStatus *stat, bool toDisplay) const
{
    if (stat)
        *stat = (_iofmtRef != UNWF_IO_INVALID ? _iofmtStat : EV_PS_CELL_VIRGIN);

    // check if both are event based
    const WSSection *drv = GetSection(WSC_DRV);
    const WSSection *cmp = GetSection(WSC_CMP);
    if ((drv || cmp) && (!drv || drv->EventBased()) && (!cmp || cmp->EventBased())) {
        if (stat)
            *stat = evPS_CellStatus(*stat | EV_PS_CELL_NONEDITABLE);
        return 0;
    }
   if (toDisplay) 
       return UNO_WaveformFormat::GetVariationStringToDisplay(GetIOVariation(false));
   else
     return UNO_WaveformFormat::GetVariationString(GetIOVariation(false));
}

//------------------------------------------------------------------------------
UNWF_IO_VARIATION UNO_WaveformRow::GetIOVariation(bool update) const
{
    if (_iofmtRef == UNWF_IO_INVALID) {
        if (IsSubRow()) { // get from main row
            const UNO_WaveformRow *main = GetMainRow();
            if (main)
                return main->GetIOVariation();
        }

        if (update) { // update if format-based sections are defined
            const WSSection *drv = GetSection(WSC_DRV);
            const WSSection *cmp = GetSection(WSC_CMP);
            if ((drv || cmp) && (!drv || drv->FormatBased()) && (!cmp || cmp->FormatBased()))
                const_cast<UNO_WaveformRow *>(this)->SetIOType(UNWF_IO_UNIDIRECT);
        }
    }
    return _iofmtRef;
}

//------------------------------------------------------------------------------
const UNO_WaveformRow::WSSection *UNO_WaveformRow::GetSection(UNO_WaveformRow::WS_Component sectionType) const
{
    const WSSection *sec = 0;
    if (sectionType == WSC_DRV)      sec = _drvSection.dref();
    else if (sectionType == WSC_CMP) sec = _cmpSection.dref();
    return (sec && sec->Used() ? sec : 0);
}

//------------------------------------------------------------------------------
UNO_WaveformRow::WSSection *UNO_WaveformRow::GetSection(UNO_WaveformRow::WS_Component sectionType)
{
    WSSection *sec = 0;
    if (sectionType == WSC_DRV)      sec = _drvSection.dref();
    else if (sectionType == WSC_CMP) sec = _cmpSection.dref();
    return (sec && sec->Used() ? sec : 0);
}

//------------------------------------------------------------------------------
void UNO_WaveformRow::Cut()
{
    if (IsMainRow()) {
        // In case the row is a main row, then delete the pin definition.
        // A cut operation on a sub row should not delete the pin, as the
        // pin definition is determined by the pin group (or pin
        // expression) from the main row
        Expr *ee = _pins.dref();
        if (ee != NULL) delete ee;
        _pins.SetNull();
    }

    WSSection *sec(_drvSection.dref());
    if (sec != 0) delete sec;
    _drvSection.SetNull();
    sec = _cmpSection.dref();
    if (sec != 0) delete sec;
    _cmpSection.SetNull();
}

//------------------------------------------------------------------------------
bool UNO_WaveformRow::SetPins(const char *value)
{
    Expr *ee(ObtainPinExpr());
    if (!ee) return false;

    const char* ee_string(ee->GetString());
    bool changed(false);
    if (emptyStr(value)) { // clear
        if (!IsMainRow()) return false;  // cut operation (only allowed on main rows)
        else {
            if ((ee_string != NULL) && (ee_string[0] != '\0')) {
                // Changeing Pins expression, we have to let SetExprChange__vtl know
                // that not to go through nested loop SetPins again
                int uidSaved(ee->GetParentLookupId()); // Get Uid
                ee->SetParentLookupId(INVALID_WSRID);
                ee->Change("");
                ee->SetParentLookupId(uidSaved); // we are done, set it back to it
                resetCellBits(_pinsStat, EV_PS_CELL_VIRGIN);  // reset all bits
                changed = true;
            }
        }

    } else { // set operation
        if (strcmp(value, safeStr(ee_string)) != 0) {
            // Changing Pins expression, we have to let SetExprChange__vtl know
            // that not to go through nested loop SetPins again
            int uidSaved(ee->GetParentLookupId());  // Get Uid
            ee->SetParentLookupId(INVALID_WSRID);
            ee->Change(value);   // Set new pins value.
            ee->SetParentLookupId(uidSaved);    // we are done, set it back to it
            int cellStatus(IsSubRow() ? (EV_PS_CELL_USER_DEFINED | EV_PS_CELL_NONEDITABLE) : EV_PS_CELL_USER_DEFINED);
            resetCellBits(_pinsStat, EV_PS_CELL_VIRGIN);  // reset all bits of Pins
            setCellBits  (_pinsStat, (evPS_CellStatus)cellStatus); // set cell status bit
            changed = true;
        }
    }

    if (changed)
        ChangeNotify(EVP_TimeSetEvent(EVP_TS_Pins_Changed | EVP_TS_Refresh_All));

    return true;
}

//------------------------------------------------------------------------------
bool UNO_WaveformRow::SetRowName(const char *value, bool checkDups)
{
    UNO_WaveformTable &wtbl(GetWaveformTable());
    bool ret = true;
    std::string rowName;

    // First, check if string is valid and if it is empty, assign default one
    if ((value != NULL) &&  (value[0] != '\0')) {
        rowName = value;
        EVRegExpr reg_expr ("[_a-zA-Z][_a-zA-Z0-9]*");
        ret = reg_expr.ExactMatch(value);
        if (!ret) {
            char buf[512];
            snprintf(buf, 512, "Invalid Row name '%s': Name rule is [_a-zA-Z][_a-zA-Z0-9]*", value);
            tr_error_handler(ERR_EVERROR, PAT_SETUP, ERR_TR, "ERROR_1_STR",
                             0, __FILE__, __LINE__, buf);
        }
    }
    else { // Empty string, use default name.
        // Need relative mainRow id, not our index Id's.
        int mainRow(wtbl.findRowByTableIndex(_rowIndex));
        rowName = wtbl.getDefaultRowName(mainRow, IsMainRow());
    }

    // only if it is different with current one
    if (ret && (strcmp(rowName.c_str(), _rowName.GetStringSafe()) != 0)) {
        _rowName.free();         // free the old one, any impact on referred expr
        _rowName.strcpy(rowName.c_str(), BASE_SHARED_SHMINFO);
        if (wtbl.alterDefaultRowTagId(rowName)) 
            resetCellBits(_nameStat, EV_PS_CELL_USER_DEFINED); // Default name, not user defined.
        else
            setCellBits  (_nameStat, EV_PS_CELL_USER_DEFINED); // User defined naming convention.

        // if we change RowName o.k., we need to change all refrenced expressions' expression
        // with new name and change Pins and RowName's expression name
        Expr *pinsExpr(_pins.dref());
        if (pinsExpr)
            ret = renameNamedExpr(wtbl, *pinsExpr, rowName.c_str(), "Pins") && ret;

        // Need to change timing edges' expression name

        // must do deep expression name changes, in all section( not the using section
        // type), then walk through every single expression cell
        WSSection *sec;
        if ((sec = _drvSection.dref())!=0) ret = sec->RenameTimingExpressions() && ret;
        if ((sec = _cmpSection.dref())!=0) ret = sec->RenameTimingExpressions() && ret;

        if (checkDups)
            wtbl.checkRowNameDuplication();
    }

    return ret;
}

//------------------------------------------------------------------------------
bool UNO_WaveformRow::SetAliasChars(const char *value, bool checkError)
{
    if (IsSubRow()) {
        tr_error_handler(ERR_EVERROR, PAT_SETUP, ERR_TR, "ERROR_1_STR", 0,
                         __FILE__, __LINE__, "Cannot change alias characters of SubRows");
        return false;
    }

    if (emptyStr(value)) { // clear
        if (_aliasChars.dref() != 0) {
            _aliasChars.free();    // Clearing value.
            resetCellBits(_aliasStat, EV_PS_CELL_VIRGIN);
        }
    }
    else {
        // remove comma, space, and duplicate
        std::string str;
        int len = strlen(value);
        for (int idx = 0; idx < len; ++idx) {
            char ch = value[idx];
            if (ch != ',' && ch != ' ' && str.find(ch) == std::string::npos)
                str += value[idx];
        }

        const char *alias = str.c_str();
        if (strcmp(alias, _aliasChars.GetStringSafe()) != 0) {
            if (checkError) {
                UNO_AliasMap *aliasMap = _parent->FindAliasMap(GetPgid());
                if (aliasMap && !ValidAliasChars(alias, *aliasMap))
                    return false;
            }

            _aliasChars.strcpy(alias, BASE_SHARED_SHMINFO);
            setCellBits(_aliasStat, EV_PS_CELL_USER_DEFINED);
        }
    }
    return true;
}

//------------------------------------------------------------------------------
bool UNO_WaveformRow::SetIOFormat(const char *value)
{
    if (emptyStr(value)) { // clear
        _iofmtRef = UNWF_IO_INVALID;
        resetCellBits(_iofmtStat, EV_PS_CELL_VIRGIN);
        return true;
    }
    
    UNWF_IO_VARIATION iovar = UNWF_IO_INVALID;
    if (strcmp(value, "IONone") == 0)
        iovar = UNWF_IO_UNIDIRECT;
    else if (strcmp(value, "IOInput") == 0)
      iovar = UNWF_IO_INVALID;  // ignore
    else if (strcmp(value, "IOOutput") == 0)
      iovar = UNWF_IO_INVALID;  // ignore
    else if (strcmp(value, UNO_WaveformFormat::GetVariationString(UNWF_IO_UNIDIRECT)) == 0 || 
      strcmp(value, UNO_WaveformFormat::GetVariationStringToDisplay(UNWF_IO_UNIDIRECT)) == 0 )
        iovar = UNWF_IO_UNIDIRECT;
    else if (strcmp(value, UNO_WaveformFormat::GetVariationString(UNWF_IO_BIDIRECT)) == 0 ||
        strcmp(value, UNO_WaveformFormat::GetVariationStringToDisplay(UNWF_IO_BIDIRECT)) == 0)
        iovar = UNWF_IO_BIDIRECT;
    else {
        char buf[512];
        snprintf(buf, 512, "Invalid IOType %s", value);
        tr_error_handler(ERR_EVERROR, PAT_SETUP, ERR_TR, "ERROR_1_STR",
                         0, __FILE__, __LINE__, buf);
        return false;
    }

    SetIOType(iovar);
    return true;
}
//------------------------------------------------------------------------------
void UNO_WaveformRow::SetIOType(UNWF_IO_VARIATION iovar)
{
    if (iovar != _iofmtRef) {
        _iofmtRef = iovar;
        setCellBits(_iofmtStat, (iovar == UNWF_IO_INVALID ? EV_PS_CELL_VIRGIN
                                                          : EV_PS_CELL_USER_DEFINED));
    }
}

//------------------------------------------------------------------------------
UNO_WaveformRow::WSSection *UNO_WaveformRow::ObtainSection(UNO_WaveformRow::WS_Component sectionType)
{
    WSSectionPtr *ptr(0);
    if      (sectionType == WSC_DRV) ptr = &_drvSection;
    else if (sectionType == WSC_CMP) ptr = &_cmpSection;
    else return 0;

    WSSection *sec(!ptr ? 0 : ptr->dref());
    if (!sec) {
        sec = new (BASE_SHARED_SHMINFO) WSSection(*this, sectionType);
        if (sec) *ptr = *sec;
    }
    return sec;
}

//------------------------------------------------------------------------------
Expr *UNO_WaveformRow::ObtainPinExpr()
{
    Expr *ee(_pins.dref());
    if (!ee) {
        char *rowName(_rowName.dref());
        if (rowName) {
            char buff[1024];
            snprintf(buff, 2014, "%s.Pins", rowName);
            const SharedString *ee_SS(EV_CURTP->GetSharedStringTable().Submit(EV_UWAVEFORM_TABLE, buff));
            ee = new(BASE_SHARED_SHMINFO) Expr(GetWaveformTable(), ee_SS);
            ee->FixType(EXPR_PIN);
            ee->SetParentLookupId(GetUid());
            _pins = *ee;
            setCellBits(_pinsStat, EV_PS_CELL_USER_DEFINED);
        }
    }
    return ee;
}

//------------------------------------------------------------------------------
void UNO_WaveformRow::UpdateAllSections()
{
    // get direction from alias and pin defaults from PatSetup PinModes
    Direction direction = GetDirection();
    if (direction == DirNone)
        return;

    // update sections
    UpdateSections(direction);

    if (IsSubRow())
        return;

    // update all subrows
    UNO_WaveformTable &parent = GetWaveformTable();
    int main       = GetRowNum();
    int numSubRows = parent.GetNumInternalSubRows(main);
    for (int sub = 0; sub < numSubRows; ++sub) {
        const UNO_WaveformRow *row = parent.GetWaveformRow(main, sub);
        if (row)
            const_cast<UNO_WaveformRow *>(row)->UpdateSections(direction);
    }
}

//------------------------------------------------------------------------------
void UNO_WaveformRow::UpdateSections()
{
    // update sections using direction from alias
    UpdateSections(GetDirection());
}

//------------------------------------------------------------------------------
void UNO_WaveformRow::UpdateSections(Direction direction)
{
    for (int idx = WSC_FIRST_FMT; idx < WSC_LAST_FMT; ++idx) {
        WS_Component type   = (WS_Component)idx;
        bool         active = false;
        switch (type) {
            case WSC_DRV:
                if (direction == DirInput || direction == DirBoth)
                    active = true;
                break;

            case WSC_CMP:
                if (direction == DirOutput || direction == DirBoth)
                    active = true;
                break;

            default:
                break;
        }

        WSSection *sec = Section(type == WSC_DRV);
        if (active) {
            if (!sec)
                sec = ObtainSection(type); // create section
            if (sec) {
                sec->SetUsed(true);
                if (IsMainRow() && (sec->GetFormatStatus() & EV_PS_CELL_USER_DEFINED) == 0) {
                    // the timing format has no user define
                    WSSection *other = Section(type != WSC_DRV);
                    if (other && other->Used() && other->EventBased()) {
                        // set as event-based if the other section is event-based
                        sec->SetFormatName(Events, false);
                        sec->InitEventsEntry();
                    }
                }
            }
        }
        else if (sec)
            // This section is no longer required based on the current low speed requirements.
            // Keep the section in case it contains any local data
            sec->SetUsed(sec->ContainsLocalData(true));
    }
}

//------------------------------------------------------------------------------
UNO_WaveformRow::Direction UNO_WaveformRow::GetDirection() const
{
    // get main row
    const UNO_WaveformRow *main = 0;
    if (IsSubRow())
        main = GetMainRow();
    if (!main)
        main = this;

    // get alias direction
    Direction           direction = DirNone;
    const UNO_AliasMap *aliasMap  = main->GetAliasMap();
    const char         *chars     = main->GetAliasChars();
    if (aliasMap && !emptyStr(chars)) {
        int len = strlen(chars);
        for (int idx = 0; idx < len; ++idx) {
            switch (aliasMap->GetAliasDirection(chars[idx])) {
                case UNAM_DIR_BOTH:
                    return DirBoth;

                case UNAM_DIR_INPUT:
                    if (direction == DirOutput)
                        return DirBoth;
                    direction = DirInput;
                    break;

                case UNAM_DIR_OUTPUT:
                case UNAM_DIR_MASK:
                    if (direction == DirInput)
                        return DirBoth;
                    direction = DirOutput;
                    break;

                default: break;
            }
        }
    }

    // get direction by defined sections if no alias direction
    if (direction == DirNone) {
        const WSSection *drv = main->GetSection(WSC_DRV);
        const WSSection *cmp = main->GetSection(WSC_CMP);
        if (drv && cmp) return DirBoth;
        else if (drv)   return DirInput;
        else if (cmp)   return DirOutput;
    }

    return direction;
}

//------------------------------------------------------------------------------
void UNO_WaveformRow::MergeSections(const UNO_WaveformRow &rhs)
{
    _mainIndex = 0; // First init our mainIndex.
    bool doPinName(true);
    bool doRowName(false);

    if (doPinName) {
        const Expr *ee(rhs.GetPinsExpr());
        if (ee != NULL) {
            SetPins(ee->GetString());
            // adopt "rhs" bit of EV_PS_CELL_NONEDITABLE
            if ((rhs.GetPinsStatus() & EV_PS_CELL_NONEDITABLE) == EV_PS_CELL_NONEDITABLE)
                setCellBits  (_pinsStat, EV_PS_CELL_NONEDITABLE);
            else
                resetCellBits(_pinsStat, EV_PS_CELL_NONEDITABLE);
        }
    }

    if (doRowName) {
        const char *name(rhs.GetRowName());
        if ((name != NULL) && (name[0] != '\0'))
            SetRowName(name, true);
    }

    // get Pin's section data
    const WSSection *odrv(rhs._drvSection.dref());    
    if (odrv) {
        WSSection *drv(_drvSection.dref());
        if (!drv) _drvSection = new(BASE_SHARED_SHMINFO) WSSection(*this, *odrv);  // Make simple copy.
        else drv->Merge(*odrv);
    }
    const WSSection *ocmp(rhs._cmpSection.dref());    
    if (ocmp) {
        WSSection *cmp(_cmpSection.dref());
        if (!cmp) _cmpSection = new(BASE_SHARED_SHMINFO) WSSection(*this, *ocmp);  // Make simple copy.
        else cmp->Merge(*ocmp);
    }
}

//------------------------------------------------------------------------------
bool UNO_WaveformRow::ValidAliasChars(const UNO_AliasMap &aliasMap) const
{
    return ValidAliasChars(GetAliasChars(), aliasMap);
}

//------------------------------------------------------------------------------
bool UNO_WaveformRow::ValidAliasChars(const char *achars, const UNO_AliasMap &aliasMap) const
{
    if (emptyStr(achars)) {
        char buf[512];
        snprintf(buf, 512, "WaveformTable %s, Row %s: Alias is not defined",
                _parent->GetName(), GetRowName());
        tr_error_handler(ERR_ADVISORY, PAT_SETUP, ERR_TR, "ERROR_1_STR",
                         0, __FILE__, __LINE__, buf);
        return false;
    }

    bool valid = true;
    int  grpId(-1);
    int  len(strlen(achars));
    for (int i(0); i < len; ++i) { 
        char buf[512];
        int agrp = aliasMap.AliasToAliasGroupId(achars[i]);
        if (agrp < 0) {
            snprintf(buf, 512, "WaveformTable %s, Row %s: Alias %c not defined "
                     "in AliasMap %s", _parent->GetName(), GetRowName(),
                     achars[i], aliasMap.GetName());
            tr_error_handler(ERR_ADVISORY, PAT_SETUP, ERR_TR, "ERROR_1_STR",
                             0, __FILE__, __LINE__, buf);
            valid = false;
            continue;
        }

        if (grpId < 0)
            grpId = agrp;
        else if (agrp != grpId) {
            snprintf(buf, 512, "WaveformTable %s, Row %s: Alias %c not defined "
                     "in the same group of other aliases(%s) in AliasMap %s",
                     _parent->GetName(), GetRowName(),
                     achars[i], achars, aliasMap.GetName());
            tr_error_handler(ERR_ADVISORY, PAT_SETUP, ERR_TR, "ERROR_1_STR",
                             0, __FILE__, __LINE__, buf);
            valid = false;
        }
    }
        
    return valid;
}

//------------------------------------------------------------------------------
bool UNO_WaveformRow::ValidFormat(const UNO_FormatSet &formatSet) const
{
    bool  valid = true;
    const WSSection *section = GetSection(WSC_DRV);
    const char      *name    = (section ? section->GetFormatName(false) : 0);
    if (name && !eventBased(name) && !section->ValidFormat(name, formatSet))
        valid = false;

    section = GetSection(WSC_CMP);
    name    = (section ? section->GetFormatName(false) : 0);
    if (name && !eventBased(name) && !section->ValidFormat(name, formatSet))
        valid = false;

    return valid;
}

//------------------------------------------------------------------------------
bool UNO_WaveformRow::ValidNumData() const
{
    bool  valid = true;
    const WSSection *section = GetSection(WSC_DRV);
    if (section && !section->ValidNumData())
        valid = false;

    section = GetSection(WSC_CMP);
    if (section && !section->ValidNumData())
        valid = false;

    return valid;
}

//------------------------------------------------------------------------------
int UNO_WaveformRow::GetAliasNumData() const
{
    std::string msg;
    return GetAliasNumData(msg);
}

//------------------------------------------------------------------------------
int UNO_WaveformRow::GetAliasNumData(std::string &msg) const
{
    UNO_AliasMap *aliasMap = GetAliasMap();
    const char   *alias    = GetAliasChars();

    if (!aliasMap || emptyStr(alias))
        return -1;

    int numAlias = strlen(alias);
    int numGrps  = aliasMap->GetNumberOfGroups();
    for (int grp = 0; grp < numGrps; ++grp) {
        const char *grpAlias = aliasMap->GetGroupAliases(grp);

        // found all alias chars in the group
        if (!emptyStr(grpAlias) && strspn(alias, grpAlias) == numAlias) {
            msg = grpAlias;
            return aliasMap->GetGroupNumData(grp);
        }
    }

    return -1;
}

//------------------------------------------------------------------------------
bool UNO_WaveformRow::Compare(const UNO_WaveformRow &ot) const
{
	// to be compatible, they need to have the same effective content. It is common through inheritance
	// and generation of waveforms by ATPG process for the same content to be put into multiple WaveformRows.
	// The only way to determine if the Expressions are equal is to use the FlattenRPN method to compare
	// how the expressions were composed.
	// First, check all content that is easy to compare.
    if (GetIOVariation() != ot.GetIOVariation())	// IOFormat
        return false;

    if (!sameStr(GetAliasChars(), ot.GetAliasChars()))	// Alias characters (in theory could be subset but then how to insure the correct WF survives?
        return false;
							// Drive section
    const WSSection *dr = GetSection(WSC_DRV);
    const WSSection *otdr = ot.GetSection(WSC_DRV);
    if (((dr == NULL) && (otdr != NULL)) || ((dr != NULL) && (otdr == NULL)))
        return false;
    if ((dr != NULL) && (dr -> Compare(*otdr) == false))
	return false;
							// Compare section
    const WSSection *cp = GetSection(WSC_CMP);
    const WSSection *otcp = ot.GetSection(WSC_CMP);
    if (((cp == NULL) && (otcp != NULL)) || ((cp != NULL) && (otcp == NULL)))
        return false;
    if ((cp != NULL) && (cp -> Compare(*otcp) == false))
	return false;
    return true;
}

//------------------------------------------------------------------------------
UNO_FormatSet *UNO_WaveformRow::GetFormatSet(bool *multiple) const
{
    if (multiple) {
        if (_multiFormatSet) { // mulitple FormatSets defined
            *multiple = true;
            return 0;
        }

        *multiple = false;
    }

    return _parent->FindFormatSet(GetPgid());
}

//------------------------------------------------------------------------------
UNO_AliasMap *UNO_WaveformRow::GetAliasMap(bool *multiple) const
{
    if (multiple) {
        if (_multiAliasMap) { // mulitple AliasMaps defined
            *multiple = true;
            return 0;
        }

        *multiple = false;
    }

    return _parent->FindAliasMap(GetPgid());
}

//------------------------------------------------------------------------------
bool UNO_WaveformRow::HasSection(UNO_WaveformRow::WS_Component section) const
{
    return (GetSection(section) != 0);
}

//------------------------------------------------------------------------------
int UNO_WaveformRow::GetNumMarkerEvents(UNO_WaveformRow::WS_Component section) const
{
    int num = -1;
    const UNO_WaveformRow::WSSection *sec = GetSection(section);
    if (sec) {
        if (sec->Used())
            num = sec->GetNumMarkerEvents();

        // get from the main row
        if (num <= 0 && IsSubRow() && !sec->ContainsLocalData(true)) {
            const UNO_WaveformRow *main = GetMainRow();
            if (main)
                return main->GetNumMarkerEvents(section);
        }
    }

    return num;
}

//------------------------------------------------------------------------------
void UNO_WaveformRow::GetWaveform(WS_Component        section,
                                  const EVO_PatSetup *patSetup,
                                  WaveformData       &waveform) const
{
    waveform.Zap();
    const UNO_WaveformRow::WSSection *sec = GetSection(section);
    if (!sec)
        return;

    if (sec->FormatBased()) { // format based
        const UNO_WaveformFormat *format = sec->GetFormat();
        if (format) {
            UNWF_IO_VARIATION ioVar      = GetIOVariation();
            UTL_StateType     entryState = format->GetEvent(0, ioVar);
            int               drvIdx     = 0;
            int               cmpIdx     = 0;

            if (section == WSC_DRV)
                waveform.SetDrive(drvIdx++, entryState, 0);
            else { // WSC_CMP
                if (UTL_HasDrive(entryState) || UTL_HasIO(entryState) || entryState == UTL_XCARE)
                    waveform.SetDrive(drvIdx++, entryState, 0);

                if (UTL_HasCompare(entryState) || UTL_HasDMSDCompare(entryState))
                    waveform.SetCompare(cmpIdx++, entryState, 0);
                else
                    waveform.SetCompare(cmpIdx++, UTL_NO_STATE, 0);
            }

            int numMarkers = GetNumMarkerEvents(section);
            for (int idx = 0; idx < numMarkers; ++idx) {
                int internalIdx = sec->GetFormatEdgeIndex(idx);
                UTL_StateType state = format->GetEvent(internalIdx, ioVar);
                if (UTL_HasDrive(state) || UTL_HasIO (state))
                    waveform.SetDrive(drvIdx++, state, sec->GetEdgeExpr(internalIdx));
                if (UTL_HasCompare(state) || UTL_HasDMSDCompare(state))
                    waveform.SetCompare(cmpIdx++, state, sec->GetEdgeExpr(internalIdx));
            }
        }
    }
    else  { // event based
        int numEvents = GetNumMarkerEvents(section);
        if (numEvents > 0) {
            UTL_StateType entryState = sec->GetEdgeEvent(0);
            int           drvIdx     = 0;
            int           cmpIdx     = 0;

            if (entryState == UTL_LAST_STATE)
                entryState = UTL_NO_STATE;

            if (section == WSC_DRV)
                waveform.SetDrive(drvIdx++, entryState, 0);
            else { // WSC_CMP
                if (UTL_HasDrive(entryState) || UTL_HasIO(entryState) ||
                    entryState == UTL_XCARE || entryState == UTL_NO_STATE)
                    waveform.SetDrive(drvIdx++, entryState, 0);

                if (UTL_HasCompare(entryState) || UTL_HasDMSDCompare(entryState))
                    waveform.SetCompare(cmpIdx++, entryState, 0);
                else
                    waveform.SetCompare(cmpIdx++, UTL_NO_STATE, 0);
            }

            for (int idx = 1; idx < numEvents; ++idx) {
                UTL_StateType state = sec->GetEdgeEvent(idx);
                if (UTL_HasDrive(state) || UTL_HasIO (state))
                    waveform.SetDrive(drvIdx++, state, sec->GetEdgeExpr(idx));
                if (UTL_HasCompare(state) || UTL_HasDMSDCompare(state))
                    waveform.SetCompare(cmpIdx++, state, sec->GetEdgeExpr(idx));
            }
        }
    }

    // set clock value if clocks are not mixed
    Clocking::Clock clock;
    int             domainId;
    int             dataRatio;
    if (GetClockInfo(patSetup, clock, domainId, dataRatio)) { // true if has T0 or Cn
        const Expr *expr = GetClockPeriodExpr(patSetup, clock, domainId, dataRatio);
        if (clock == Clocking::T0)
            waveform.SetT0(expr);
        else // has Cn
            waveform.SetCn(expr);
    }
}

//------------------------------------------------------------------------------
const Expr *UNO_WaveformRow::GetMaxPeriod(const EVO_PatSetup *patSetup) const
{
    Clocking::Clock clock;
    int             domainId;
    int             dataRatio;
    return (GetClockInfo(patSetup, clock, domainId, dataRatio) ?
            GetClockPeriodExpr(patSetup, clock, domainId, dataRatio) : 0);
}

//------------------------------------------------------------------------------
void UNO_WaveformRow::GetEventExprs(WS_Component section, EventExprArr &eventExprs) const
{
    eventExprs.clear();
    const WSSection *sec = GetSection(section);
    if (sec)
        sec->GetEventExprs(eventExprs);
}

//------------------------------------------------------------------------------
int UNO_WaveformRow::GetNumFormatData(WS_Component section, std::string &name) const
{
    name.clear();
    const WSSection *sec = GetSection(section);
    return (sec ? sec->GetNumFormatData(name) : -1);
}

//------------------------------------------------------------------------------
const char *UNO_WaveformRow::GetCell(WS_DataFields      field,
                                     WS_Component       section,
                                     int                edgeIndex,
                                     evPS_CellStatus   *status) const
{
    if (status)
        *status = EV_PS_CELL_VIRGIN;

    switch (field) {
        case WS_ROW_NAME:
            return GetRowName(status);

        case WS_PINS: {
            const Expr *expr = GetPinsExpr(status);
            return (expr ? expr->GetString() : 0);
        }

        case WS_IOFORMAT:
            return GetIOFormat(status,true);

        case WS_ALIAS: {
            const char *alias = GetAliasChars(section, status);
            int len = (alias ? strlen(alias) : 0);
            if (len <= 1)
                return alias;

            // build comma separated string
            std::string str;
            for (int idx = 0; idx < len; ++idx) {
                if (idx > 0) str += ", ";
                str += alias[idx];
            }
            return EV_Buffer::Submit(str.c_str());
        }

        default: { // section data
            const WSSection *sec = GetSection(section);
            if (!sec)
                return 0;

            // See the Note in UNO_WaveformTable.h: remove this if tool gets updated
            if (field == WS_TIMING_LABEL)
                field = (sec->EventBased() ? WS_TIMING_EVENT : WS_TIMING_NAME);

            switch (field) {
                case WS_FORMAT:
                    return sec->GetFormatName(true, status);

                case WS_TIMING_NAME:
                    return sec->GetTimingLabel(edgeIndex, true, status);

                case WS_TIMING_EVENT:
                    return sec->GetTimingEvent(edgeIndex, true, status);

                case WS_TIMING_EDGE: {
                    const Expr *expr = sec->GetEdgeExpr(sec->GetFormatEdgeIndex(edgeIndex), status);
                    return (expr ? expr->GetString() : 0);
                }

                case WS_AVAILABLE_TYPE:
                    return sec->GetAvailableTypes(status);

                default: break;
            }
            break;
        }
    }

    return 0;
}

//------------------------------------------------------------------------------
const Expr *UNO_WaveformRow::GetTimingExpr(WS_Component     section,
                                           int              edgeIndex,
                                           evPS_CellStatus *status) const
{
    if (status)
        *status = EV_PS_CELL_VIRGIN;

    const WSSection *sec = GetSection(section);
    return (sec ? sec->GetEdgeExpr(sec->GetFormatEdgeIndex(edgeIndex), status) : 0);
}

//------------------------------------------------------------------------------
bool UNO_WaveformRow::SetCell(WS_DataFields  field,
                              const char    *val, 
                              WS_Component   section,
                              int            edgeIndex)
{
    // inherited row is read only
    if (!IsLocal())
        return false;

    bool ret = false;
    switch (field) {
        case WS_PINS: 
            ret = SetPins(val);
            break;

        case WS_ROW_NAME: 
            ret = SetRowName(val, true); // true to check duplicates
            if (ret) ChangeNotify(EVP_TS_RowName_Changed);
            break;

        case WS_IOFORMAT: 
            if (!sameStr(val, GetIOFormat(0,true))) {
                ret = SetIOFormat(val);
                if (ret) ChangeNotify(EVP_TS_IOType_Changed);
            }
            break;

        case WS_ALIAS: 
            ret = SetAliasChars(val);
            if (ret) {
                UpdateAllSections();
                ChangeNotify(EVP_TimeSetEvent(EVP_TS_Alias_Changed | EVP_TS_Refresh_All));
            }
            break;

        default: { // section data
            WSSection *sec = GetSection(section);
            if (!sec)
                break;

            switch (field) {
                case WS_FORMAT:
                    if (!sameStr(val, sec->GetFormatName())) {
                        ret = sec->SetFormatName(val);
                        if (ret)
                            ChangeNotify(EVP_TimeSetEvent(EVP_TS_Format_Changed |
                                                          EVP_TS_Refresh_All));
                    }
                    break;

                case WS_TIMING_NAME:
                    if (!sameStr(val, sec->GetTimingLabel(edgeIndex)))
                        ret = sec->SetTimingLabel(edgeIndex, val);
                    break;

                case WS_TIMING_EVENT:
                    if (!sameStr(val, sec->GetTimingEvent(edgeIndex)))
                        ret = sec->SetTimingEvent(edgeIndex, val);
                    break;

                // See the Note in UNO_WaveformTable.h: remove this if tool gets updated
                case WS_TIMING_LABEL:
                    if (!sameStr(val, sec->GetTimingEvent(edgeIndex)))
                        ret = sec->SetTimingEvent(edgeIndex, val);
                    if (ret && emptyStr(val)) // remove event name as well
                        ret = sec->SetTimingLabel(edgeIndex, val);
                    break;

                case WS_TIMING_EDGE: {
                    const Expr *expr = sec->GetEdgeExpr(sec->GetFormatEdgeIndex(edgeIndex));
                    if (!sameStr(val, (expr ? expr->GetString() : 0)))
                        ret = sec->SetTimingEdge(edgeIndex, val);
                    break;
                }

                default: break;
            }
            break;
        }
    }

    return ret;
}

//------------------------------------------------------------------------------
bool UNO_WaveformRow::DeleteSection(WS_Component section)
{
    // inherited row or no section
    if (!IsLocal() || !GetSection(section))
        return false;

    // destruct the section
    DestructSection(section);

    if (IsMainRow()) {
        // remove this section's alias chars if the other section is defined
        WS_Component other = (section == WSC_DRV ? WSC_CMP : WSC_DRV);
        if (GetSection(other) && GetAliasChars(section))
            SetAliasChars(GetAliasChars(other), false);

        // update all subrows
        UNO_WaveformTable &parent     = GetWaveformTable();
        int                main       = GetRowNum();
        int                numSubRows = parent.GetNumInternalSubRows(main);
        for (int sub = 0; sub < numSubRows; ++sub) {
            const UNO_WaveformRow *row = parent.GetWaveformRow(main, sub);
            if (row)
                const_cast<UNO_WaveformRow *>(row)->DestructSection(section);
        }
    }

    ChangeNotify(EVP_TS_Refresh_All);
    return true;
}

//------------------------------------------------------------------------------
void UNO_WaveformRow::DestructSection(WS_Component section)
{
    switch (section) {
        case WSC_DRV:
            delete _drvSection.dref();
            _drvSection.SetNull();
            break;

        case WSC_CMP:
            delete _cmpSection.dref();
            _cmpSection.SetNull();
            break;

        default:
            break;
    }
}

//------------------------------------------------------------------------------
bool UNO_WaveformRow::Inherit(UNO_WaveformRow *row, bool clear)
{
    if (clear)
        _inheritMgr.Disinherit();

    return _inheritMgr.Inherit(row);
}

//------------------------------------------------------------------------------
void UNO_WaveformRow::Disinherit()
{
    if (_inheritMgr.Disinherit() && _uid >= 0 && IsMainRow())
        // delete myself from the WaveformTable if not called from my destructor
        // don't do anything after this line since destructed
        GetWaveformTable().DeleteRow(GetRowNum());
}

//------------------------------------------------------------------------------
bool UNO_WaveformRow::MakeLocal()
{
    UNO_WaveformRow *from = GetInheritsFrom();
    if (!from)
        return false;

    _inheritMgr.Disinherit();

    // copy main row
    Copy(*from);

    UNO_WaveformTable &parent  = GetWaveformTable();
    int                mainRow = GetRowNum();

    // create & copy subrows
    const UNO_WaveformTable &fromParent = from->GetWaveformTable();
    int                      fromRow    = from->GetRowNum();
    int                      numSubRows = fromParent.GetNumInternalSubRows(fromRow);
    for (int sub = 0; sub < numSubRows; ++sub) {
        const UNO_WaveformRow *subRow = fromParent.GetWaveformRow(fromRow, sub);
        if (subRow) {
            UNO_WaveformRow *row = parent.ObtainWaveformRow(mainRow, sub, true);
            if (row)
                row->Copy(*subRow);
        }
    }

    return true;
}

//------------------------------------------------------------------------------
void UNO_WaveformRow::AddInheritsFromMe(const UNO_WaveformRow *row)
{
    _inheritMgr.AddInheritsFromMe(row);
}

//------------------------------------------------------------------------------
void UNO_WaveformRow::RemoveInheritsFromMe(const UNO_WaveformRow *row)
{
    _inheritMgr.RemoveInheritsFromMe(row);
}

//------------------------------------------------------------------------------
const char *UNO_WaveformRow::GetFullRowName() const
{
    // return waveform_table.row
    char buf[512];
    const UNO_WaveformRow *from = GetInheritsFrom();
    if (from) // inherited
        snprintf(buf, 512, "%s.%s", from->GetWaveformTable().GetName(), from->GetRowName());
    else
        snprintf(buf, 512, "%s.%s", GetWaveformTable().GetName(), GetRowName());

    return EV_Buffer::Submit(buf);
}

//------------------------------------------------------------------------------
void UNO_WaveformRow::ChkHomogeneousStatus()
{
    // Reset all EV_PS_CELL_NONHOMOGENEOU first
    for (int idx = WSC_FIRST_FMT; idx < WSC_LAST_FMT; ++idx) {
        WSSection *mainSect = GetSection((WS_Component)idx);
        if (!mainSect)
            continue;

        if (mainSect->GetFormatStatus() & EV_PS_CELL_USER_DEFINED)
            mainSect->ResetCellStatus(WS_FORMAT, EV_PS_CELL_NONHOMOGENEOUS);

        for (int edge = 0; edge < WF_MAX_EDGE_LIMIT; ++edge) {
            if (mainSect->GetTimingEdgeStatus(edge) & EV_PS_CELL_USER_DEFINED)
                mainSect->ResetCellStatus(WS_TIMING_EDGE, EV_PS_CELL_NONHOMOGENEOUS, edge);
            if (mainSect->GetTimingLabelStatus(edge) & EV_PS_CELL_USER_DEFINED)
                mainSect->ResetCellStatus(WS_TIMING_NAME, EV_PS_CELL_NONHOMOGENEOUS, edge);
            if (mainSect->GetTimingEventStatus(edge) & EV_PS_CELL_USER_DEFINED)
                mainSect->ResetCellStatus(WS_TIMING_EVENT, EV_PS_CELL_NONHOMOGENEOUS, edge);
        }
    }

    const UNO_WaveformTable &parent = GetWaveformTable();
    int mainRow    = GetRowNum();
    int numSubRows = parent.GetNumInternalSubRows(mainRow);
    if (numSubRows <= 0)
        return; // there is no subrow, every cell should be homogeneous, do nothing

    // otherwise check every section's cells
    // Help, there is no Pins and Row Name checking
    for (int idx = WSC_FIRST_FMT; idx < WSC_LAST_FMT; ++idx) {
        WS_Component type = (WS_Component)idx;
        WSSection *mainSect = GetSection(type);
        if (!mainSect)
            continue;

        // Check for format's homogenity first, if nonhomogeneous, Edge set as nonhomogeneous
        int ii = 0;
        for ( ; ii < numSubRows; ++ii) {
            const UNO_WaveformRow *subRow  = parent.GetWaveformRow(mainRow, ii);
            const WSSection       *subSect = subRow ? subRow->GetSection(type) : 0;
            if (subSect && subSect->GetFormatStatus() & EV_PS_CELL_USER_DEFINED) {
                // format defined, set both FORMAT and TIMING cell status of
                // this section to nonhomogeneous
                mainSect->SetCellStatus(WS_FORMAT, EV_PS_CELL_NONHOMOGENEOUS);

                for (int edge = 0; edge < WF_MAX_EDGE_LIMIT; ++edge) {
                    if (mainSect->GetTimingEdgeStatus(edge) & EV_PS_CELL_USER_DEFINED)
                        mainSect->SetCellStatus(WS_TIMING_EDGE, EV_PS_CELL_NONHOMOGENEOUS, edge);
                    if (subSect->GetTimingLabelStatus(edge) & EV_PS_CELL_USER_DEFINED)
                        mainSect->SetCellStatus(WS_TIMING_NAME, EV_PS_CELL_NONHOMOGENEOUS, edge);
                    if (subSect->GetTimingEventStatus(edge) & EV_PS_CELL_USER_DEFINED)
                        mainSect->SetCellStatus(WS_TIMING_EVENT, EV_PS_CELL_NONHOMOGENEOUS, edge);
                }
                break; // skip the rest of subrow
            }
        }

        if (ii < numSubRows) // status is set
            continue;

        for (int edge = 0; edge < WF_MAX_EDGE_LIMIT; ++edge) {
            bool doneEdge  = false;
            bool doneLabel = false;
            bool doneEvent = false;
            for (ii = 0; ii < numSubRows && (!doneEdge || !doneLabel || !doneEvent); ++ii) {
                const UNO_WaveformRow *subRow  = parent.GetWaveformRow(mainRow, ii);
                const WSSection       *subSect = subRow ? subRow->GetSection(type) : 0;
                if (!subSect)
                    continue;

                if (!doneEdge &&
                    (subSect->GetTimingEdgeStatus(edge) & EV_PS_CELL_USER_DEFINED) &&
                    (mainSect->GetTimingEdgeStatus(edge) & EV_PS_CELL_USER_DEFINED)) {
                    mainSect->SetCellStatus(WS_TIMING_EDGE, EV_PS_CELL_NONHOMOGENEOUS, edge);
                    doneEdge = true;
                }
                if (!doneLabel &&
                    (subSect->GetTimingLabelStatus(edge) & EV_PS_CELL_USER_DEFINED) &&
                    (mainSect->GetTimingLabelStatus(edge) & EV_PS_CELL_USER_DEFINED)) {
                    mainSect->SetCellStatus(WS_TIMING_NAME, EV_PS_CELL_NONHOMOGENEOUS, edge);
                    doneLabel = true;
                }
                if (!doneEvent &&
                    (subSect->GetTimingEventStatus(edge) & EV_PS_CELL_USER_DEFINED) &&
                    (mainSect->GetTimingEventStatus(edge) & EV_PS_CELL_USER_DEFINED)) {
                    mainSect->SetCellStatus(WS_TIMING_EVENT, EV_PS_CELL_NONHOMOGENEOUS, edge);
                    doneEvent = true;
                }
            }
        }
    }
}

//------------------------------------------------------------------------------
void UNO_WaveformRow::ChangeNotify(EVP_TimeSetEvent tsEvent)
{
    UNO_WaveformRow *row = this;
    if (IsSubRow())
        row = const_cast<UNO_WaveformRow *>(row->GetMainRow());

    // notify descendants
    if (row) {
        // get unique descendants' waveform tables
        WTableArr tables;
        row->GetTablesInheritingFromMe(tables);

        // validate each waveform table
        for (WTableArr::iterator itr = tables.begin(); itr != tables.end(); ++itr)
            (*itr)->changeNotify(tsEvent);
    }

    GetWaveformTable().changeNotify(tsEvent);
}

//------------------------------------------------------------------------------
void UNO_WaveformRow::GetTablesInheritingFromMe(WTableArr &tables) const
{
    int num = NumInheritsFromMe();
    for (int idx = 0; idx < num; ++idx) {
        UNO_WaveformRow *desc = GetInheritsFromMe(idx);
        if (desc)
            tables.insert(&desc->GetWaveformTable());
    }
}

//------------------------------------------------------------------------------
const char *UNO_WaveformRow::EventBasedFormat()
{
    return Events;
}

//------------------------------------------------------------------------------
const char *UNO_WaveformRow::EntryEvent()
{
    return Entry;
}

//------------------------------------------------------------------------------
bool UNO_WaveformRow::GetClockInfo(const EVO_PatSetup *psetup,
                                   Clocking::Clock    &clock,
                                   int                &domainId,
                                   int                &dataRatio) const
{
    clock     = Clocking::T0;
    domainId  = -1;
    dataRatio = -1;

    EVO_PatSetup *patSetup = const_cast<EVO_PatSetup *>(psetup);
    if (!patSetup)
        return true;

    EV_Pgid pgid    = GetPgid();
    int     numPins = pgid.NumPins();

    // get domainId & dataRatio and check if same for all pins
    if (multiTimeDomain(patSetup)) {
        const EVP_PatternGroup *patGrp = psetup->GetCpgid().GetPatternGroup();
        if (patGrp) {
            for (int pin = 0; pin < numPins; ++pin) {
                // get domainId & dataRatio
                int  domain = -1;
                int  ratio  = -1;
                patGrp->GetPinContext(pgid.GetPgid(pin), domain, ratio);

                if (pin == 0) {
                    domainId  = domain;
                    dataRatio = ratio;
                }
                else if (domain != domainId || ratio != dataRatio) // different
                    return false;
            }
        }
    }

    const EVM_PinModes *pinModes = patSetup->GetPinModesControl();
    if (!pinModes)
        return true;

    // get clock
    clock = Clocking::NoClock;
    for (int pin = 0; pin < numPins; ++pin) {
        const EVM_PinModesRow *pinMode = pinModes->FindPinModesRow(pgid.GetPgid(pin));
        if (!pinMode)
            continue;

        Clocking::Clock clk = Clocking::NoClock;
        switch (pinMode->GetClockSource()) {
            case EVPM_T0_Clock:                       clk = Clocking::T0; break;
            case EVPM_C0_Slave: case EVPM_C0_FreeRun: clk = Clocking::C0; break;
            case EVPM_C1_Slave: case EVPM_C1_FreeRun: clk = Clocking::C1; break;
            case EVPM_C2_Slave: case EVPM_C2_FreeRun: clk = Clocking::C2; break;
            case EVPM_C3_Slave: case EVPM_C3_FreeRun: clk = Clocking::C3; break;
            default: break;
        }

        if (clock != clk) {
            if (clock != Clocking::NoClock) // different clocks
                return false;
            clock = clk;
        }
    }

    if (clock == Clocking::NoClock) // use T0 if not defined in pin modes
      clock = Clocking::T0;

    return true;
}

//------------------------------------------------------------------------------
const Expr *UNO_WaveformRow::GetClockPeriodExpr(const EVO_PatSetup *psetup,
                                                Clocking::Clock     clock,
                                                int                 domainId,
                                                int                 dataRatio) const
{
    // get perid from PatSetup if MutliTimeDomain
    const Expr *expr = 0;
    if (multiTimeDomain(psetup) && domainId >= 0 && dataRatio >= 0) {
        int wtIndex = GetWaveformTableIndex(psetup, clock);
        if (wtIndex >= 0) {
            EV_Pgid pgid = GetPgid();
            if (pgid.IsGroup())
                pgid = pgid.GetPgid(0);

            const EV_Clocking *clocking = psetup->GetClockingControl();
            if (clocking)
                expr =  clocking->GetClockActualPeriodExpr(clock, wtIndex, 
                                          psetup->GetSliceIndex(domainId, dataRatio));
        }
    }

    // use waveform table period if not MTD
    return (expr ? expr :
            GetWaveformTable().GetPeriodExpr(clock, UNO_WaveformTable::PeriodInfo::Period));
}

//------------------------------------------------------------------------------
int UNO_WaveformRow::GetWaveformTableIndex(const EVO_PatSetup *psetup,
                                           Clocking::Clock     clock) const
{
    const char *wtName = _parent->GetName();
    if (emptyStr(wtName))
        return -1;

    int num = psetup->GetNumWaveformRefs();
    for (int idx = 0; idx < num; ++idx) {
        const char *name = psetup->GetWaveformTableByClock(idx, clock);
        if (name && strcmp(name, wtName) == 0)
            return idx;
    }

    return -1;
}

//------------------------------------------------------------------------------
bool UNO_WaveformRow::UsingFormat() const
{
    const WSSection *drv = GetSection(WSC_DRV);
    if (drv) {
        const char *name = drv->GetFormatName(false);
        if (name && strcmp(name, Events) != 0)
            return true;
    }

    const WSSection *cmp = GetSection(WSC_CMP);
    if (cmp) {
        const char *name = cmp->GetFormatName(false);
        if (name && strcmp(name, Events) != 0)
            return true;
    }

    return false;
}


//------------------------------------------------------------------------------
// UNO_WaveformRow::WSSection Class
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
UNO_WaveformRow::WSSection::WSSection(const UNO_WaveformRow &par, UNO_WaveformRow::WS_Component ctype):
    _parent(par),
    _sectionType(ctype),
    _formatStat(EV_PS_CELL_VIRGIN),
    _numEdges(0),
    _timingEdges(BASE_SHARED_SHMINFO,2),
    _edgeLabels(BASE_SHARED_SHMINFO),
    _used(true)
{
    memset(_timingStat, (char)EV_PS_CELL_VIRGIN, sizeof(_timingStat));
    memset(_labelStat, (char)EV_PS_CELL_VIRGIN, sizeof(_labelStat));
    memset(_eventStat, (char)EV_PS_CELL_VIRGIN, sizeof(_eventStat));
    memset(_edgeEvents, 0, sizeof(_edgeEvents)); // UTL_FIRST_STATE
}

//------------------------------------------------------------------------------
UNO_WaveformRow::WSSection::WSSection(const UNO_WaveformRow &par, const UNO_WaveformRow::WSSection &rhs):
    _parent(par),
    _sectionType(rhs._sectionType),
    _formatRef(rhs._formatRef, BASE_SHARED_SHMINFO),
    _formatStat(rhs._formatStat),
    _numEdges(rhs._numEdges),
    _timingEdges(BASE_SHARED_SHMINFO),
    _edgeLabels(BASE_SHARED_SHMINFO),
    _used(rhs._used)
{
    for (int ii(0); ii<_numEdges; ++ii) {
        _labelStat[ii] = rhs._labelStat[ii];
        if (rhs.HasLabel(ii))
            _edgeLabels[ii].strcpy(rhs._edgeLabels[ii].dref(), BASE_SHARED_SHMINFO);

        const Expr *ee(rhs.GetTimingExpr(ii));
        if (ee) {
            char buff[1024];
            snprintf(buff, 1024, "%s.%s.%s", GetParent().GetRowName(),
			// SPR 151611
                     wsTypeName(_sectionType, true), GetTimingLabel(ii,false,0,false));
            const UNO_WaveformTable &wtbl(GetWaveformTable());
            Expr* timeEdgeExpr(new(BASE_SHARED_SHMINFO) Expr(*(rhs._timingEdges[ii].dref()), wtbl,
                               EV_CURTP->GetSharedStringTable().Submit(EV_UWAVEFORM_TABLE, buff))); 
            _timingEdges[ii] = *timeEdgeExpr;
        }
        _timingStat[ii] = rhs._timingStat[ii];
        _edgeEvents[ii] = rhs._edgeEvents[ii];
        _eventStat[ii]  = rhs._eventStat[ii];
    }
}

//------------------------------------------------------------------------------
UNO_WaveformRow::WSSection::~WSSection()
{
    _formatRef.free();

    ClearEdgeExprs(false);
    ClearLabelsAndEvents(false);
}

//------------------------------------------------------------------------------
void UNO_WaveformRow::WSSection::DebugDump(FILE* file, int indent) const
{
    fprintf(file, "%sType: %s, Used: %s, ",
            EV_NS(Indent(indent)), wsTypeName(_sectionType), _used ? "True" : "False");

    const char *format = _formatRef.dref();
    if (format)
        fprintf(file, "Format: %s (0x%x)\n", format, GetFormatStatus());
    else
        fprintf(file, "Format: null\n");

    int numLabels = GetNumLabels();
    if (numLabels > 0) {
        fprintf(file, "%sEventNames:",  EV_NS(Indent(indent + 1)));
        for (int idx = 0; idx < numLabels; ++idx) {
            const char *label = _edgeLabels[idx].dref();
            fprintf(file, "%s [%d]=%s (0x%x)", (idx > 0 ? "," : ""), idx,
                    (label ? label : "null"), GetTimingLabelStatus(idx));
        }
        fprintf(file, "\n");
    }

    for (int i(0); i < _numEdges; ++i) {
        UTL_StateType state = _edgeEvents[i];
        const Expr *ee(GetTimingExpr(i));
        if (state != UTL_FIRST_STATE)
            fprintf(file, "%sEdge[%d]: %s (0x%x) = %s (0x%x)\n",
                    EV_NS(Indent(indent + 1)), i, UTL_StateName(state),
                    GetTimingEventStatus(i), 
                    (ee ? EV_NS(ee->Id()) : "null"), GetTimingEdgeStatus(i));
        else
            fprintf(file, "%sEdge[%d]: %s (0x%x)\n", EV_NS(Indent(indent + 1)), 
                    i, (ee ? EV_NS(ee->Id()) : "null"), GetTimingEdgeStatus(i));
    }
}

//-----------------------------------------------------------------------------------
const char *UNO_WaveformRow::WSSection::GetFormatName(bool dfltToMain, evPS_CellStatus *stat) const
{
    const char *fname(_formatRef.dref());
    if (!fname && dfltToMain) {
        const UNO_WaveformRow *mRow(GetParent().GetMainRow());
        const WSSection *mSec(!mRow?0:mRow->GetSection(_sectionType));
        if (mSec) 
            fname = mSec->GetFormatName();
    }
    if (stat) *stat = _formatStat;
    return fname;
}

//------------------------------------------------------------------------------
const char *UNO_WaveformRow::WSSection::GetTimingEdge(int edgeIdx, evPS_CellStatus *stat) const
{
    const Expr *ee(GetTimingExpr(edgeIdx, stat));
    if (ee) return ee->GetString();
    return 0;
}

//------------------------------------------------------------------------------
const Expr *UNO_WaveformRow::WSSection::GetTimingExpr(int edgeIdx, evPS_CellStatus *stat) const
{
    const Expr *ee(0);
    if (edgeIdx >= 0 && edgeIdx < GetNumEdgeExprs())
        ee = _timingEdges[edgeIdx].dref();

    if (stat) *stat = !ee ? EV_PS_CELL_VIRGIN : _timingStat[edgeIdx];
    return ee;
}

//------------------------------------------------------------------------------
const Expr *UNO_WaveformRow::WSSection::GetEdgeExpr(int edgeIdx, evPS_CellStatus *status) const
{
    evPS_CellStatus stat;
    const Expr *expr = GetTimingExpr(edgeIdx, &stat);
    if (!expr && edgeIdx >= 0 && GetParent().IsSubRow() &&
        !(stat & EV_PS_CELL_USER_DEFINED)) { // get from main row
        const WSSection *mainSec = GetParent().GetMainRow()->GetSection(_sectionType);
        if (mainSec)
            expr = mainSec->GetTimingExpr(edgeIdx);
    }

    if (status) {
        *status = stat;
        if (edgeIdx == 0) // entry state has no expr
            *status = evPS_CellStatus(*status | EV_PS_CELL_NONEDITABLE);
    }
    return expr;
}

//------------------------------------------------------------------------------
void UNO_WaveformRow::WSSection::GetEventExprs(EventExprArr &eventExprs,
                                               EventNameArr *names) const
{
    eventExprs.clear();
    if (FormatBased()) { // format based
        const UNO_WaveformFormat *format = GetFormat();
        if (!format)
            return;

        UNWF_IO_VARIATION ioVar = GetParent().GetIOVariation();
        int               max   = format->GetNumEvents();
        for (int edge = 0; edge < max; ++edge) {
            UTL_StateType type = format->GetEvent(edge, ioVar);
            if (type != UTL_FIRST_STATE) { // valid
                if (edge == 0) // entry
                    eventExprs.push_back(make_pair(type, (const Expr *)0));
                else
                    eventExprs.push_back(make_pair(type, GetEdgeExpr(edge)));

                if (names)
                    names->push_back(format->GetEventName(edge));
            }
        }
    }
    else { // event based
        int num = GetParent().GetNumMarkerEvents(_sectionType);
        for (int edge = 0; edge < num; ++edge) {
            UTL_StateType type = GetEdgeEvent(edge);
            if (type != UTL_LAST_STATE) { // valid
                if (edge == 0) // entry
                    eventExprs.push_back(make_pair(type, (const Expr *)0));
                else
                    eventExprs.push_back(make_pair(type, GetEdgeExpr(edge)));
            }
        }
    }
}

//------------------------------------------------------------------------------
int UNO_WaveformRow::WSSection::GetNumFormatData(std::string &name) const
{
    name.clear();
    if (FormatBased()) { // format based
        const UNO_WaveformFormat *format = GetFormat();
        if (format) {
            const char *formatName = format->GetFormatName();
            if (!emptyStr(formatName))
                name = formatName;

            return format->GetNumData();
        }
    }
    else { // event based
        const char *rowName = GetParent().GetFullRowName();
        if (!emptyStr(rowName))
            name = rowName;

        // find the largest DataNum
        int numData = -1;
        int num     = GetParent().GetNumMarkerEvents(_sectionType);
        for (int edge = 0; edge < num; ++edge) {
            int dnum = UTLEventState::DataNum(GetEdgeEvent(edge));
            if (dnum > numData)
                numData = dnum;
        }

        return numData;
    }

    return -1;
}

//------------------------------------------------------------------------------
const char *UNO_WaveformRow::WSSection::GetAvailableTypes(evPS_CellStatus *status) const
{
    if (status)
        *status = EV_PS_CELL_NONEDITABLE;

    char events[256];
    int  len = 0;

    // build event array
    if (FormatBased()) { // format based
        const UNO_WaveformFormat *format = GetFormat();
        if (!format)
            return 0;

        UNWF_IO_VARIATION ioVar = GetParent().GetIOVariation();
        int               max   = format->GetNumEvents();
        for (int edge = 0; edge < max; ++edge) {
            UTL_StateType type = format->GetEvent(edge, ioVar);
            if (type != UTL_FIRST_STATE) // valid
                events[len++] = type;
        }
    }
    else { // event based
        int num = GetParent().GetNumMarkerEvents(_sectionType);
        for (int edge = 0; edge < num; ++edge) {
            UTL_StateType type = GetEdgeEvent(edge);
            if (type != UTL_FIRST_STATE && type != UTL_LAST_STATE)
                events[len++] = type;
        }
    }

    if (len == 0)
        return 0;

    events[len] = 0;
    EV_WaveformValidate &validate = (_sectionType == WSC_DRV ? EV_CURTP->GetDriveWFValidate()
                                                             : EV_CURTP->GetCompareWFValidate());
    int wfIndex = validate.FindWaveform(events);
    if (wfIndex < 0)
        return 0;

    // find unique hw user names
    std::set<const char *> types;
    int num = validate.GetNumHardwareTypes();
    for (int hwIndex = 0; hwIndex < num; ++hwIndex) {
        if (validate.ValidWaveform(wfIndex, validate.GetHardwareType(hwIndex))) {
            const char *name = validate.GetUserName(hwIndex);
            if (name)
                types.insert(name);
        }
    }

    if (types.empty())
        return 0;

    // build comma separated type list
    std::string buf;
    for (std::set<const char *>::iterator itr = types.begin(); itr != types.end(); ++itr) {
        if (!buf.empty())
            buf += ", ";
        buf += *itr;
    }

    return EV_Buffer::Submit(buf.c_str());
}

//------------------------------------------------------------------------------
const char *UNO_WaveformRow::WSSection::GetTimingLabel(int edgeIdx, bool dfltToMain,
                                                       evPS_CellStatus *stat,
                                                       bool getFormatIdx) const
{
    if (edgeIdx < 0)
        return 0;

    const char *label(0);
    if (FormatBased()) {
        const UNO_WaveformFormat *format = GetFormat();
        if (format) {
            label = format->GetEventName(getFormatIdx ? GetFormatEdgeIndex(edgeIdx) : edgeIdx);
            if (label && stat) *stat = EV_PS_CELL_NONEDITABLE;
        }
    }
    else if (edgeIdx < GetNumLabels()) {
        label = _edgeLabels[edgeIdx].dref();
        if (label && stat) *stat = _labelStat[edgeIdx];
    }

    if (!label && dfltToMain) {
        const UNO_WaveformRow *mRow(GetParent().GetMainRow());
        const WSSection *mSec(!mRow?0:mRow->GetSection(_sectionType));
        if (mSec) 
            label = mSec->GetTimingLabel(edgeIdx, false, 0, getFormatIdx);
    }
    if (!label && stat) *stat = EV_PS_CELL_VIRGIN;
    return label; // Remapped as needed.
}

//------------------------------------------------------------------------------
const char *UNO_WaveformRow::WSSection::GetTimingEvent(int edgeIdx, bool dfltToMain,
                                                       evPS_CellStatus *stat) const
{
    // only event based has edge events
    if (edgeIdx < 0 || FormatBased())
        return 0;

    const char *event = 0;
    if (ValidEvent(edgeIdx)) {
        event = UTLEventState::StateName(_edgeEvents[edgeIdx], false);
        if (event && stat) *stat = _eventStat[edgeIdx];
    }

    if (!event && dfltToMain) {
        const UNO_WaveformRow *row  = GetParent().GetMainRow();
        const WSSection       *sect = (row ? row->GetSection(_sectionType) : 0);
        if (sect) 
            event = sect->GetTimingEvent(edgeIdx);
    }

    if (!event && stat) *stat = EV_PS_CELL_VIRGIN;
    return event;
}

//------------------------------------------------------------------------------
const UNO_WaveformFormat *UNO_WaveformRow::WSSection::GetFormat() const
{
    if (!FormatBased())
        return 0;

    const UNO_FormatSet *formatSet = GetParent().GetFormatSet();
    return (formatSet ? formatSet->GetFormat(GetFormatName()) : 0);
}

//------------------------------------------------------------------------------
bool UNO_WaveformRow::WSSection::Compare(const UNO_WaveformRow::WSSection &ot) const
{
    if (!sameStr(GetFormatName(), ot.GetFormatName()))
        return false;

    // get used expressions
    EventExprArr events, otEvents;
    GetEventExprs(events);
    ot.GetEventExprs(otEvents);

    if (events.size() != otEvents.size())
        return false;

    int size = events.size();
    for (int edge = 0; edge < size; ++edge) {
        const Expr *ee   = events[edge].second;
        const Expr *otee = otEvents[edge].second;
        if (((ee == NULL) && (otee != NULL)) || ((ee != NULL) && (otee == NULL)))
            return false;
        if (ee != NULL) {
            unsigned int csum, otcsum;
            char buff[8192], otbuff[8192];
            int len = ee -> FlattenRPN(buff, 8192, csum);
            int otlen = otee -> FlattenRPN(otbuff, 8192, otcsum);
            if (len != otlen)
                return false;
            if (csum != otcsum)
                return false;
            if (strcmp(buff, otbuff) != 0)
                return false;
        }
    }
    return true;
}

//------------------------------------------------------------------------------
void UNO_WaveformRow::WSSection::SetCellStatus(UNO_WaveformRow::WS_DataFields field, evPS_CellStatus bits, int edgeIdx)
{
    switch (field) {
    case WS_FORMAT: setCellBits(_formatStat, bits); break;

    case WS_TIMING_EDGE:  
        if (edgeIdx > 0 && edgeIdx < WF_MAX_EDGE_LIMIT)
            setCellBits(_timingStat[edgeIdx], bits);
        break;

    case WS_TIMING_NAME:
        if (edgeIdx > 0 && edgeIdx < WF_MAX_EDGE_LIMIT)
            setCellBits(_labelStat[edgeIdx], bits);
        break;

    case WS_TIMING_EVENT:
        if (edgeIdx > 0 && edgeIdx < WF_MAX_EDGE_LIMIT)
            setCellBits(_eventStat[edgeIdx], bits);
        break;

    default: break;
    }
}

//------------------------------------------------------------------------------
void UNO_WaveformRow::WSSection::ResetCellStatus(UNO_WaveformRow::WS_DataFields field, evPS_CellStatus bits, int edgeIdx)
{
    switch (field) {
    case WS_FORMAT: resetCellBits(_formatStat, bits); break;

    case WS_TIMING_EDGE:
        if (edgeIdx > 0 && edgeIdx < WF_MAX_EDGE_LIMIT)
            resetCellBits(_timingStat[edgeIdx], bits);
        break;

    case WS_TIMING_NAME:
        if (edgeIdx > 0 && edgeIdx < WF_MAX_EDGE_LIMIT)
            resetCellBits(_labelStat[edgeIdx],  bits);
        break;

    case WS_TIMING_EVENT:
        if (edgeIdx > 0 && edgeIdx < WF_MAX_EDGE_LIMIT)
            resetCellBits(_eventStat[edgeIdx],  bits);
        break;

    default: break;
    }
}

//------------------------------------------------------------------------------
bool UNO_WaveformRow::WSSection::SetFormatName(const char *value, bool checkChange)
{
    bool changed   = false;
    bool evntBased = false;
    EventExprArr events;
    EventNameArr eventNames;

    if (emptyStr(value)) {
        changed = (_formatRef.dref() != 0);
        _formatRef.free();    // Clearing value.
        resetCellBits(_formatStat, EV_PS_CELL_VIRGIN);

        if (changed && checkChange) { // clear timing
            ClearLabelsAndEvents();
            ClearEdgeExprs();
            GetWaveformTable().setDfltFormatSetFlag(true); // mark to revalidate
        }
        return true;
    }

    if (strcmp(value, _formatRef.GetStringSafe()) == 0)
        return true;

    //const UNO_WaveformFormat *oldFormat = 0;
    evntBased = eventBased(value);
    if (evntBased) { // change to event based
        if (checkChange && FormatBased()) // save current format events
            GetEventExprs(events, &eventNames);
        EV_CURTP->SetUsedEventBasedFormat();
    }
    else {          // change to format based
        const UNO_FormatSet *formatSet = GetParent().GetFormatSet();
        if (formatSet && !ValidFormat(value, *formatSet))
            return false;

        //oldFormat = GetFormat(); // save current format
    }

    _formatRef.strcpy(value, BASE_SHARED_SHMINFO);
    setCellBits(_formatStat, EV_PS_CELL_USER_DEFINED);
    GetWaveformTable().setDfltFormatSetFlag(true); // mark to revalidate

    if (checkChange) {
        // if changing from format to event based, copy from format-based
        if (events.size() > 0) {
            SetTimingLabel(0, Entry);            // entry state
            SetTimingEvent(0, events[0].first);

            int saveNum = _numEdges;
            int size    = events.size();
            for (int idx = 1; idx < size; ++idx) {
                SetTimingLabel(idx, eventNames[idx]);
                SetTimingEvent(idx, events[idx].first);
                const Expr *expr = events[idx].second;
                SetTimingEdge(idx, (expr ? expr->GetString() : 0));
            }
            // clear remaining edges
            for (int idx = saveNum - 1; idx >= size; --idx) {
                SetTimingEdge(idx, 0);
                SetTimingLabel(idx, 0);
                SetTimingEvent(idx, UTL_FIRST_STATE);
            }
        }
        else if (evntBased) // add the entry state if there was no previous format
            InitEventsEntry();
        else { // changing to format based
            ClearLabelsAndEvents();         // clear labels & events
            UpdateTimingEdges(GetFormat()); // update timing edges
        }
    }

    return true;
}

//------------------------------------------------------------------------------
void UNO_WaveformRow::WSSection::InitEventsEntry()
{
    _edgeEvents[0] = UTL_XCARE;
    _edgeLabels[0].strcpy(Entry, BASE_SHARED_SHMINFO);
    UpdateNumEdges(0);
}

//------------------------------------------------------------------------------
void UNO_WaveformRow::WSSection::UpdateTimingEdges(const UNO_WaveformFormat *format)
{
    if (!format || GetNumEdgeExprs() <= 0)
        return;

    int numEvents = format->GetNumEvents();
    if (numEvents <= 0) { // clear all timing exprs if format has no events
        ClearEdgeExprs();
        return;
    }

    std::vector<Expr *> newArr(numEvents, (Expr *)0);
    evPS_CellStatus     newStatus[WF_MAX_EDGE_LIMIT];
    memset(newStatus, (char)EV_PS_CELL_VIRGIN, sizeof(newStatus));

    // update timingEdges using the same event names to match the new format
    bool needUpdate = false;
    int  numEdges   = GetNumEdgeExprs();
    for (int idx = 1; idx < numEdges; ++idx) { // skip entry
        Expr *expr = _timingEdges[idx].dref();
        if (!expr)
            continue;

        // get the event name from the expr name
        const char *name      = expr->GetLastAliasName();
        const char *eventName = (name ? strrchr(name, '.') : 0);
        if (eventName && strlen(eventName) > 1)
            ++eventName;

        bool found = false;
        if (!emptyStr(eventName)) {
            // search if format has the same event name
            for (int cur = 1; cur < numEvents; ++cur)
                if (strcmp(format->GetEventName(cur), eventName) == 0) {
                    found          = true;
                    newArr[cur]    = expr;
                    newStatus[cur] = _timingStat[idx];

                    if (cur != idx) // different location
                        needUpdate = true;
                    break;
                }
        }

        // delete expr if no name or the name is not in the format
        if (!found) {
            delete expr;
            _timingEdges.Zap(idx);
            needUpdate = true;
        }
    }

    // update timingEdges using the new order
    if (needUpdate) {
        for (int cur = 1; cur < numEvents; ++cur) {
            if (newArr[cur])
                _timingEdges[cur] = *newArr[cur];
            else if (cur < numEdges)
                _timingEdges.Zap(cur);
        }
        for (int idx = numEdges - 1; idx >= numEvents; --idx)
            _timingEdges.Squeeze(idx);

        memcpy(_timingStat, newStatus, sizeof(newStatus));
        UpdateNumEdges();
    }
}

//------------------------------------------------------------------------------
bool UNO_WaveformRow::WSSection::SetTimingLabel(int edgeIndex, const char *label)
{
    // only event based can define edge name
    if (!EventBased() || edgeIndex < 0 || edgeIndex > WF_MAX_EDGE_LIMIT)
        return false;

    bool changed = false;
    if (emptyStr(label)) { // clear
        if (edgeIndex > 0 && HasLabel(edgeIndex)) { // don't clear the entry
            changed = true;
            _edgeLabels.Zap(edgeIndex);
            RenameTimingExpr(edgeIndex, 0); // remove expr name
            UpdateNumEdges();
            resetCellBits(_labelStat[edgeIndex], EV_PS_CELL_VIRGIN);
        }
    }
    else if (edgeIndex == 0 && strcmp(label, Entry) != 0) {
        char buf[512];
        snprintf(buf, 512, "Cannot set %s for the entry event name. Should be %s.",
                 label, Entry);
        tr_error_handler(ERR_EVERROR, PAT_SETUP, ERR_TR, "ERROR_1_STR", 0,
                         __FILE__, __LINE__, buf);
        return false;
    }
    else {
        int idx = FindLabel(label);
        if (idx == edgeIndex) // name is same as current name
            return true;

        if (idx >= 0) { // duplicate name
            char buf[512];
            snprintf(buf, 512, "WaveformTable %s, Row %s: Cannot set duplicate event name %s",
                     GetWaveformTable().GetName(), GetParent().GetRowName(), label);
            tr_error_handler(ERR_EVERROR, PAT_SETUP, ERR_TR, "ERROR_1_STR", 0,
                             __FILE__, __LINE__, buf);
            return false;
        }

        changed = true;
        _edgeLabels[edgeIndex].strcpy(label, BASE_SHARED_SHMINFO);
        RenameTimingExpr(edgeIndex, label); // rename edge expr
        UpdateNumEdges(edgeIndex);
        setCellBits(_labelStat[edgeIndex], EV_PS_CELL_USER_DEFINED);
    }

    if (changed)
        GetParent().ChangeNotify(EVP_TS_Timing_Label_Changed);

    return true;
}

//------------------------------------------------------------------------------
void UNO_WaveformRow::WSSection::SetNewTimingLabel(int edgeIndex)
{
    if (HasLabel(edgeIndex) || !EventBased())
        return;

    if (edgeIndex == 0) { // entry event
        SetTimingLabel(edgeIndex, Entry);
        return;
    }

    // set a new unique event name
    for (int idx = 1; true; ++idx) {
        char buf[128];
        snprintf(buf, 128, "%s%d", wsTypeName(_sectionType, false), idx);
        if (FindLabel(buf) < 0) { // not found
            SetTimingLabel(edgeIndex, buf);
            return;
        }
    }
}

//------------------------------------------------------------------------------
std::string UNO_WaveformRow::WSSection::GetLabelName(int edgeIdx)
{
    const char *eventName = GetTimingLabel(edgeIdx);

    // set a new name if not defined for event based
    if (emptyStr(eventName) && EventBased()) {
        SetNewTimingLabel(edgeIdx);
        eventName = GetTimingLabel(edgeIdx);
    }

    if (!emptyStr(eventName))
        return eventName;

    // format based: in case format has no event name
   
    if (edgeIdx == 0) // entry event
        return Entry;

    // generate a unique event name
    for (int idx = 1; true; ++idx) {
        char buf[128];
        snprintf(buf, 128, "%s%d", wsTypeName(_sectionType, false), idx);
        if (FindLabel(buf) < 0) // not found
            return buf;
    }

    return "NoEventName"; // should not come here
}

//------------------------------------------------------------------------------
bool UNO_WaveformRow::WSSection::SetTimingEvent(int edgeIndex, const char *event)
{
    if (emptyStr(event)) // clear
      return SetTimingEvent(edgeIndex, UTL_FIRST_STATE);

    UTL_TableWFType wftype = (_sectionType == WSC_DRV ? UTL_DriveWFType : UTL_CompareWFType);
    UTL_StateType state = UTLEventState::NameToState(event, wftype);
    if (state == UTL_LAST_STATE) {
        char buf[512];
        snprintf(buf, 512, "Invalid %s %s state type %s", wsTypeName(_sectionType),
                 (edgeIndex == 0 ? "entry" : "edge"), event);
        tr_error_handler(ERR_EVERROR, PAT_SETUP, ERR_TR, "ERROR_1_STR", 0,
                         __FILE__, __LINE__, buf);
        return false;
    }

    return SetTimingEvent(edgeIndex, state);
}

//------------------------------------------------------------------------------
bool UNO_WaveformRow::WSSection::SetTimingEvent(int edgeIndex, UTL_StateType state)
{
    // only event based can define edge label/state
    if (FormatBased() || (edgeIndex < 0) || (edgeIndex > WF_MAX_EDGE_LIMIT))
        return false;

    // check the state type
    if (state != UTL_FIRST_STATE) {
        if ((edgeIndex == 0 && !UTLEventState::ValidEntry(state)) ||
             (edgeIndex > 0 &&
              (_sectionType == WSC_DRV && !UTLEventState::ValidDrive(state) ||
               _sectionType == WSC_CMP && !UTLEventState::ValidCompare(state)))) {
            char buf[512];
            snprintf(buf, 512, "Invalid %s %s state type %s", wsTypeName(_sectionType),
                     (edgeIndex == 0 ? "entry" : "edge"), UTL_StateName(state));
            tr_error_handler(ERR_EVERROR, PAT_SETUP, ERR_TR, "ERROR_1_STR", 0,
                             __FILE__, __LINE__, buf);
            return false;
        }

        // check if state's data number is less than and equal to the AliasMap NumData
        if (!ValidNumData(state))
            return false;
    }

    bool changed(false);
    if (state == UTL_FIRST_STATE) { // clear
        if (_edgeEvents[edgeIndex] != state) {
            changed = true;
            _edgeEvents[edgeIndex] = state;
            UpdateNumEdges();
            resetCellBits(_eventStat[edgeIndex], EV_PS_CELL_VIRGIN);
        }
    }
    else if (state != _edgeEvents[edgeIndex]) {
        changed = true; // Label value is being changed or added.
        _edgeEvents[edgeIndex] = state;
        GetLabelName(edgeIndex); // set label name if not defined
        UpdateNumEdges(edgeIndex);
        setCellBits(_eventStat[edgeIndex], EV_PS_CELL_USER_DEFINED);
    }
    if (changed)
        GetParent().ChangeNotify(EVP_TimeSetEvent(EVP_TS_Timing_Event_Changed));
    return true;
}

//------------------------------------------------------------------------------
bool UNO_WaveformRow::WSSection::SetTimingEdge(int edgeIndex, const char *value)
{
    int internalIdx = GetFormatEdgeIndex(edgeIndex);
    if ((internalIdx < 0) || (internalIdx > WF_MAX_EDGE_LIMIT) ||
        internalIdx == 0) // entry state has no expr
        return false;

    bool changed(false);
    if (emptyStr(value)) { // cut operation
        Expr *ee(0);
        if (internalIdx < _numEdges) ee = _timingEdges[internalIdx].dref();
        if (ee) {
            changed = true;
            delete ee;
            _timingEdges[internalIdx].SetNull();

            UpdateNumEdges();
            resetCellBits(_timingStat[internalIdx], EV_PS_CELL_VIRGIN);  // reset all bits
        }
    }
    else {
        // get/create entry.
        Expr *ee(ObtainTimingExpr(edgeIndex));
        if (!ee) 
            return false;

        if (strcmp(value, safeStr(ee->GetString())) != 0) {
            changed = ee->Change(value);
            setCellBits(_timingStat[internalIdx], EV_PS_CELL_USER_DEFINED);
        }
    }
    if (changed)
        GetParent().ChangeNotify(EVP_TimeSetEvent(EVP_TS_Timing_Changed));
    return true;
}

//------------------------------------------------------------------------------
Expr *UNO_WaveformRow::WSSection::ObtainTimingExpr(int edgeIdx)
{
    int internalIdx = GetFormatEdgeIndex(edgeIdx);
    if (internalIdx <= 0 || internalIdx >= WF_MAX_EDGE_LIMIT)
        return 0;

    Expr *ee(_timingEdges[internalIdx].dref());
    if (ee) return ee;

    // get expr name
    char buff[1024];
    snprintf(buff, 1024, "%s.%s.%s", GetParent().GetRowName(),
             wsTypeName(_sectionType), GetLabelName(edgeIdx).c_str());

    // Create new expression.
    const SharedString *ss(EV_CURTP->GetSharedStringTable().Submit(EV_UWAVEFORM_TABLE, buff));
    ee = new(BASE_SHARED_SHMINFO) Expr(GetWaveformTable(), ss);
    ee->FixType(ExprType("S"));

    _timingEdges[internalIdx] = *ee; // Stuff new entry into table.
    UpdateNumEdges(internalIdx);
    setCellBits(_timingStat[internalIdx], EV_PS_CELL_USER_DEFINED);
    return ee;
}

//------------------------------------------------------------------------------
bool UNO_WaveformRow::WSSection::ContainsLocalData(bool timOnly) const
{
    for (int idx = 0; idx < _numEdges; ++idx)
        if (_timingStat[idx] & EV_PS_CELL_USER_DEFINED) return true;
    if (timOnly) return false;

    if (_formatStat & EV_PS_CELL_USER_DEFINED) return true;

    for (int idx = 0; idx < _numEdges; ++idx)
        if ((_labelStat[idx] & EV_PS_CELL_USER_DEFINED) ||
            (_eventStat[idx] & EV_PS_CELL_USER_DEFINED))
            return true;

    return false;
}

//------------------------------------------------------------------------------
bool UNO_WaveformRow::WSSection::ContainsLocalLabel() const
{
    for (int idx = 0; idx < _numEdges; ++idx) {
        if (_labelStat[idx] & EV_PS_CELL_USER_DEFINED)
            return true;
    }
    return false;
}

//------------------------------------------------------------------------------
bool UNO_WaveformRow::WSSection::RenameTimingExpressions()
{
    bool ret = true;
    UNO_WaveformTable &wtbl(GetWaveformTable());
    const char        *rowName(GetParent().GetRowName());
    const char        *secName(wsTypeName(_sectionType));

    int num = GetNumEdgeExprs();
    for (int i(1); i < num; ++i) { // skip entry event
        Expr *ee(_timingEdges[i].dref());
        if (!ee)
            continue;

        char buf[512] = "";
        // last false since i is internal index
        const char *eventName = GetTimingLabel(i, false, 0, false);
        if (!eventName) { // get the event name from the expr name
            const char *name = ee->GetLastAliasName();
            const char *ptr  = (name ? strrchr(name, '.') : 0);
            if (ptr && strlen(ptr) > 1)
                eventName = ptr + 1;
        }

        if (eventName) {
            snprintf(buf, 512, "%s.%s", secName, eventName);
            ret = renameNamedExpr(wtbl, *ee, rowName, buf) && ret;
        }
    }
    return ret;
}

//------------------------------------------------------------------------------
void UNO_WaveformRow::WSSection::RenameTimingExpr(int edgeIdx, const char *label)
{
    if (edgeIdx < 1 || edgeIdx >= GetNumEdgeExprs())
        return;

    Expr *expr = _timingEdges[edgeIdx].dref();
    if (!expr)
        return;

    if (emptyStr(label)) // remove expr name
        expr->RemoveLastAlias();
    else {
        char buf[512];
        snprintf(buf, 512, "%s.%s", wsTypeName(_sectionType), label);
        renameNamedExpr(GetWaveformTable(), *expr, GetParent().GetRowName(), buf);
    }
}

//------------------------------------------------------------------------------
void UNO_WaveformRow::WSSection::Merge(const UNO_WaveformRow::WSSection &rhs) 
{
    if (!GetFormatName(false)) {
        const char *rhsFName(rhs.GetFormatName(false));
        if (rhsFName != 0) SetFormatName(rhsFName, false);  // preserve edge data
    }

    // only merge edges with formats are compatible
    const UNO_WaveformFormat *format  = GetFormat();
    const UNO_WaveformFormat *rformat = rhs.GetFormat();
    if (format && rformat && format == rformat) {
        // need to do deep copy, all not user defined edges should be transferred
        for (int i(0); i < rhs.GetNumTimingEvents(); ++i) {
            evPS_CellStatus cellStatus(EV_PS_CELL_VIRGIN);
            const Expr *ee(GetTimingExpr(i, &cellStatus));
            // only transfer if timing edge itself is not defined
            if ((!ee) || ((cellStatus & EV_PS_CELL_USER_DEFINED)!=EV_PS_CELL_USER_DEFINED)) {
                cellStatus = EV_PS_CELL_VIRGIN;
                const char *estr(rhs.GetTimingEdge(i, &cellStatus));
                if ((cellStatus & EV_PS_CELL_USER_DEFINED) == EV_PS_CELL_USER_DEFINED)
                    SetTimingEdge(i, estr);
            }
        }
    }
}

//------------------------------------------------------------------------------
bool UNO_WaveformRow::WSSection::ValidFormat(const char *name, const UNO_FormatSet &formatSet) const
{
    char buf[512];

    // check if the format name exists in formatSet
    const UNO_WaveformFormat *format = formatSet.GetFormat(name);
    if (!format) {
        snprintf(buf, 512, "Error in WaveformTable %s, Row %s: "
                 "Format %s not defined in FormatSet %s",
                 GetWaveformTable().GetName(), GetParent().GetRowName(),
                 name, formatSet.GetName());
        tr_error_handler(ERR_ADVISORY, PAT_SETUP, ERR_TR, "ERROR_1_STR",
                         0, __FILE__, __LINE__, buf);
        return false;
    } 

    // check if the format types are same
    if (!sameType(GetSectionType(), format->GetWaveformFormatType())) {
        snprintf(buf, 512, "Error in WaveformTable %s, Row %s, Section %s: "
                 "Type of format %s in FormatSet %s is different from the section type",
                 GetWaveformTable().GetName(), GetParent().GetRowName(),
                 wsTypeName(_sectionType), name, formatSet.GetName());
        tr_error_handler(ERR_ADVISORY, PAT_SETUP, ERR_TR, "ERROR_1_STR",
                         0, __FILE__, __LINE__, buf);
        return false;
    }

    // check if format's NumData is 0 or same as AliasMap
    if (!ValidNumData(format))
        return false;

    const_cast<UNO_WaveformFormat *>(format)->SetFormatUsed();
    GetWaveformTable().updateMaxNumEvents(format->GetNumEvents());
    return true;
}

//------------------------------------------------------------------------------
int UNO_WaveformRow::WSSection::GetNumMarkerEvents() const
{
    // get from format if exists
    const UNO_WaveformFormat *format = GetFormat();
    if (format) {
        // count valid events of ioVar
        UNWF_IO_VARIATION ioVar = GetParent().GetIOVariation();
        int max = format->GetNumEvents();
        int cnt = 0;
        for (int edgeIdx = 1; edgeIdx < max; ++edgeIdx) { // skip entry event
          if (format->GetEvent(edgeIdx, ioVar) != UTL_FIRST_STATE) // valid
            ++cnt;
        }

        return cnt;
    }
    else if (FormatBased())              // name without valid format
        return GetNumTimingEvents() - 1; // exclude the entry event

    return GetNumTimingEvents();
}

//------------------------------------------------------------------------------
int UNO_WaveformRow::WSSection::GetFormatEdgeIndex(int index) const
{
    if (index < 0)
        return -1;

    if (FormatBased()) {
        const UNO_WaveformFormat *format = GetFormat();
        if (format) {
            // count valid events of ioVar
            UNWF_IO_VARIATION ioVar = GetParent().GetIOVariation();
            int max = format->GetNumEvents();
            int cnt = 0;
            for (int edgeIdx = 1; edgeIdx < max; ++edgeIdx) { // skip entry event
              if (format->GetEvent(edgeIdx, ioVar) != UTL_FIRST_STATE && cnt++ == index)
                  return edgeIdx;
            }
            return -1;
        }
        else // name without valid format
            return (index + 1); // skip entry event
    }

    return index; // return what's given if event based
}

//------------------------------------------------------------------------------
bool UNO_WaveformRow::WSSection::ValidNumData() const
{
    if (FormatBased())
        return ValidNumData(GetFormat());

    bool ret = true;
    if (EventBased()) {
        int num = GetNumTimingEvents();
        for (int idx = 0; idx < num; ++idx) {
            if (!ValidNumData(_edgeEvents[idx]))
                ret = false;
        }
    }

    return ret;
}

//------------------------------------------------------------------------------
bool UNO_WaveformRow::WSSection::ValidNumData(UTL_StateType state) const
{
    std::string grpAlias;
    int aliasNumData = GetParent().GetAliasNumData(grpAlias);
    if (aliasNumData < 0 || !EventBased())
        return true;

    // check event's data number is less than equal to AliasMap NumData
    if (UTLEventState::DataNum(state) > aliasNumData) {
        char buf[1024];
        snprintf(buf, 1024, "Error in WaveformTable %s, Row %s, Section %s: "
                 "%s is invalid because the data number %d is larger "
                 "than the number of data edges %d of alias group %s in AliasMap %s.",
                 GetWaveformTable().GetName(), GetParent().GetRowName(),
                 wsTypeName(_sectionType), UTL_StateName(state),
                 UTLEventState::DataNum(state), aliasNumData,
                 grpAlias.c_str(), GetParent().GetAliasMap()->GetName());
        tr_error_handler(ERR_ADVISORY, PAT_SETUP, ERR_TR, "ERROR_1_STR", 0,
                         __FILE__, __LINE__, buf);
        return false;
    }

    return true;
}

//------------------------------------------------------------------------------
bool UNO_WaveformRow::WSSection::ValidNumData(const UNO_WaveformFormat *format) const
{
    std::string grpAlias;
    int aliasNumData = GetParent().GetAliasNumData(grpAlias);
    if (aliasNumData < 0 || !format)
        return true;

    // check NumData is 0 or same as AliasMap
    int numData = format->GetNumData();
    if (numData > 0 && numData != aliasNumData) {
        const UNO_WaveformRow &row = GetParent();
        std::ostringstream strm;
        strm << "Error in WaveformTable " << GetWaveformTable().GetName()
             << ", Row " << row.GetRowName() << ": Format "
             << format->GetFormatName() << " for pins " << row.GetPinsName()
             << " has mismatching number of data edges. Format "
             << format->GetFormatName() << " is defined to have " << numData
             << " data edges in FormatSet " << row.GetFormatSet()->GetName()
             << ", whereas alias group " << grpAlias << " is defined to have "
             << aliasNumData << " in AliasMap " << row.GetAliasMap()->GetName()
             << " data edges. For format with data edges, number of "
             << "data edges must be same in both format and alias group.";
        tr_error_handler(ERR_ADVISORY, PAT_SETUP, ERR_TR, "ERROR_1_STR",
                         0, __FILE__, __LINE__, strm.str().c_str());
        return false;
    }

    return true;
}

//------------------------------------------------------------------------------
void UNO_WaveformRow::WSSection::ClearLabelsAndEvents(bool clearStatus)
{
    int num = GetNumLabels();
    for (int idx = 0; idx < num; ++idx)
        _edgeLabels[idx].free();
    _edgeLabels.Zap();

    memset(_edgeEvents, 0, sizeof(_edgeEvents)); // UTL_FIRST_STATE

    if (clearStatus) {
        for (int idx = 0; idx < WF_MAX_EDGE_LIMIT; ++idx) {
            resetCellBits(_labelStat[idx], EV_PS_CELL_VIRGIN);
            resetCellBits(_eventStat[idx], EV_PS_CELL_VIRGIN);
        }
    }
}

//------------------------------------------------------------------------------
void UNO_WaveformRow::WSSection::ClearEdgeExprs(bool clearStatus)
{
    int numEdges = GetNumEdgeExprs();
    for (int idx = 0; idx < numEdges; ++idx)
        delete _timingEdges[idx].dref();
    _timingEdges.Zap();
    _numEdges = 0;

    if (clearStatus) {
        for (int idx = 0; idx < WF_MAX_EDGE_LIMIT; ++idx)
            resetCellBits(_timingStat[idx], EV_PS_CELL_VIRGIN);
    }
}

//------------------------------------------------------------------------------
void UNO_WaveformRow::WSSection::UpdateNumEdges(int edgeIdx)
{
    if (_numEdges <= edgeIdx) {
        _numEdges = edgeIdx + 1;
        GetWaveformTable().updateMaxNumEvents(_numEdges);
    }
}

//------------------------------------------------------------------------------
void UNO_WaveformRow::WSSection::UpdateNumEdges()
{
    int numExprs = GetNumEdgeExprs();
    int last(-1);
    for (int idx(_numEdges); --idx >= 0 && last < 0; ) {
        if (idx < numExprs && !_timingEdges[idx].IsNull() || ValidEvent(idx) || HasLabel(idx))
            last = idx;
    }

    _numEdges = last + 1; // shrink to new size.
}

//------------------------------------------------------------------------------
bool UNO_WaveformRow::WSSection::ValidEvent(int edgeIdx) const
{
    return (edgeIdx >= 0 && edgeIdx < _numEdges && _edgeEvents[edgeIdx] != UTL_FIRST_STATE);
}

//------------------------------------------------------------------------------
bool UNO_WaveformRow::WSSection::HasLabel(int edgeIdx) const
{
    return (edgeIdx >= 0 && edgeIdx < GetNumLabels() && !_edgeLabels[edgeIdx].IsNull());
}

//------------------------------------------------------------------------------
int UNO_WaveformRow::WSSection::FindLabel(const char *label) const
{
    for (int idx = 0; idx < WF_MAX_EDGE_LIMIT; ++idx) {
        const char *eventName = GetTimingLabel(idx);
        if (eventName && strcmp(label, eventName) == 0)
            return idx;
    }

    return -1;
}

//------------------------------------------------------------------------------
bool UNO_WaveformRow::WSSection::FormatBased() const
{
    const char *name = GetFormatName();
    return (name && strcmp(name, Events) != 0);
}

//------------------------------------------------------------------------------
bool UNO_WaveformRow::WSSection::EventBased() const
{
    const char *name = GetFormatName();
    return (name && strcmp(name, Events) == 0);
}

//------------------------------------------------------------------------------
UTL_StateType UNO_WaveformRow::WSSection::GetEdgeEvent(int edgeIdx) const
{
    UTL_StateType state = UTL_LAST_STATE;
    if (!EventBased())
        return state;

    if (ValidEvent(edgeIdx))
        state = _edgeEvents[edgeIdx];
    else {
        const UNO_WaveformRow *main = GetParent().GetMainRow();
        const WSSection       *sec  = (main ? main->GetSection(_sectionType) : 0);
        if (sec) 
            state = sec->GetEdgeEvent(edgeIdx);
    }
    return state;
}
