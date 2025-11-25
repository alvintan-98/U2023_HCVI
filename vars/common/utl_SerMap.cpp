////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2011
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include "TestProg.hxx"
#include "BasicVarInterface.h"
#include "utl_SerMap.h"
#include <UTL_SerMap.h>
#include "utl_PinML.h"
using namespace UTL;

namespace {
    //------------------------------------------------------------------------------
    inline Loadboard *getLoadboard(const hdr_index_type &loadboardIdx)
    {
        return static_cast<Loadboard *>
            (utl_ObjectAccessor::instance().FindSymbol(loadboardIdx, OBJ_ADAPTERBOARD));
    }
}
////////////////////////////////////////////////////////////////////////////////
// Class utl_SerMap
////////////////////////////////////////////////////////////////////////////////

//------------------------------------------------------------------------------
utl_SerMap::utl_SerMap()
        : utl_BasicObj(OBJ_SERMAP),
          _loadboardIdx(0),
          _sermapIdx(-1),
          _name(),
          _active(true)
{
}

//------------------------------------------------------------------------------
utl_SerMap::utl_SerMap(const char *name)
        : utl_BasicObj(OBJ_SERMAP),
          _loadboardIdx(0),
          _sermapIdx(-1),
          _name(name),
          _active(true)
{
  UpdateActiveIndices();
}

//------------------------------------------------------------------------------
utl_SerMap::utl_SerMap(const utl_SerMap &sermap)
        : utl_BasicObj(OBJ_SERMAP),
          _loadboardIdx(0),
          _sermapIdx(-1),
          _name(),
          _active(true)
{
  *this = sermap;
}


//------------------------------------------------------------------------------
utl_SerMap::~utl_SerMap()
{
}

//------------------------------------------------------------------------------
utl_SerMap &utl_SerMap::operator=(const char *name)
{
    Clear(); // clear current values

    if (name)
        _name = name;
    else
        _name.clear();

    UpdateActiveIndices();
    return *this;
}

//------------------------------------------------------------------------------
utl_SerMap &utl_SerMap::operator=(const utl_SerMap &sermap)
{
    if (this == &sermap)
        return *this;

    _loadboardIdx   = sermap._loadboardIdx;
    _sermapIdx      = sermap._sermapIdx;
    _name           = sermap._name;
    _active         = sermap._active;

    return *this;
}

//------------------------------------------------------------------------------
bool utl_SerMap::operator==(const utl_SerMap &sermap) const
{
    return ( _loadboardIdx > 0 &&
             _loadboardIdx == sermap._loadboardIdx &&
             _sermapIdx    == sermap._sermapIdx    &&
             _name         == sermap._name  );
}

//------------------------------------------------------------------------------
void utl_SerMap::CopyContent(const utl_BasicObj &ot)
{
    if (ot.GetType() == OBJ_SERMAP)
        *this = static_cast<const utl_SerMap &>(ot);
}

//------------------------------------------------------------------------------
const char *utl_SerMap::GetVMName() const
{
    return _name.c_str();
}

//------------------------------------------------------------------------------
bool utl_SerMap::VMEqual(const utl_BasicObj &ot) const
{
    if ((this != NULL) && (utl_BasicObj::GetType() == OBJ_SERMAP) && (ot.GetType() == OBJ_SERMAP))		// utl_SerMap has a local defintion of GetType!
          return (*this) == ((const utl_SerMap &)ot);
    return false;
}

//------------------------------------------------------------------------------
BaseSymbol *utl_SerMap::GetBaseSymbol(bool activeOnly) const
{
    // see if table is currently active when created through SerMap
    if (!_active && activeOnly) {
        const Loadboard *lb = getLoadboard(_loadboardIdx);

        if (!lb || (lb != EV_CURTP->GetActiveLoadboard()))
            return 0;
    }
    std::string name;
    if (!_name.empty()) {
        name = _name;
        // find the symbol
        return utl_ObjectAccessor::instance().FindSymbol(name.c_str(), OBJ_SERMAP);
    }
  return 0;
}


//------------------------------------------------------------------------------
void utl_SerMap::Setup(const char *name, const UTL::hdr_handle &lbHD, const Loadboard &lb)
{
    _active       = false;
    _name         = name;
    _loadboardIdx = utl_ObjHdr::GetHdr(lbHD).EO.PtrIndex;

    // update sermap index
    UpdateSerMapIdx(lb);

}

//------------------------------------------------------------------------------
void utl_SerMap::SetupByIndex(int index, const UTL::hdr_handle &lbHD, const Loadboard &lb)
{

    _active       = false;
    _loadboardIdx = utl_ObjHdr::GetHdr(lbHD).EO.PtrIndex;

    // update sermap index
    UpdateSerMapIdx(lb, true, index);
}

//------------------------------------------------------------------------------
void utl_SerMap::Setup(int sermapIdx, int lbIdx)
{

    _active       = false;
    _loadboardIdx = lbIdx;
    _sermapIdx    = sermapIdx;
}


//------------------------------------------------------------------------------
void utl_SerMap::Clear()
{
   _loadboardIdx = 0;
   _sermapIdx    = -1;
   _active       = true;
   _name.clear();
}


//------------------------------------------------------------------------------
SerMapTypeS utl_SerMap::GetType() const
{
    const UTL_SerMap *smObj = GetSerMap();
    if (smObj) {
        UTL_SerMap::SerMapType type = smObj->GetType();
        switch (type) {
           case UTL_SerMap::SITES_ONLY: 
               return SER_MAP_SITES_ONLY;
           case UTL_SerMap::PINS_AND_SITES:
               return SER_MAP_PINS_AND_SITES;
           case UTL_SerMap::REFERENCE:
               return SER_MAP_REFERENCE;
           default:
               return SER_MAP_UNDEFINED;
        }
    }
    return SER_MAP_UNDEFINED;
}

//------------------------------------------------------------------------------
ArrayOfPinML utl_SerMap::GetPinGroups() const // Get the pins or groups
{
    const UTL_SerMap *smObj = GetSerMap();
    if (smObj != NULL) {
        int numPinGrps = smObj->NumOfPinGroupMaps();
        ArrayOfPinML pinGrpArr(numPinGrps);
        int pinMLIdx = 0;
        for (int i = 0; i < numPinGrps; i++)
        {
            const Expr *pinGrp = smObj->GetPinGroupExpr(i);
            if (pinGrp != NULL)
            {
                int pinID = (int)(pinGrp->GetPgid());
                pinGrpArr[i] = UTL_GetPinMLFromPgid(pinID);
            }
        }
        return pinGrpArr;
    }
    return UTL_VOID;
}


//-------------------------------------------------------------------------------
StringSL utl_SerMap::GetExpressionNames() const // Get the expression Names
{
    const UTL_SerMap *smObj = GetSerMap();
    if (smObj != NULL) {
        StringSL exprNameList;
        int numExpr = smObj->NumOfUserExpressions();
        for (int i = 0; i < numExpr; i++)
        {
            const char *uName = smObj->GetUserExprName(i);
            if (uName)
            {
                StringS name = uName;
                exprNameList.PushBack(name);
            }
        }
        return exprNameList;
    }
    return UTL_VOID;

}


//-------------------------------------------------------------------------------
FloatM utl_SerMap::GetExpressionFloatMValue (const char *exprName, int currentLoop) // get expression
{
    FloatM ret;
    const UTL_SerMap *smObj = GetSerMap();
    if (smObj && exprName && exprName[0] != '\0') {
        Expr *expr = const_cast<Expr *>(smObj->GetUserExprExpression(exprName));
        if (expr) {
            expr->FixType(EXPR_REAL);
            expr->Jam(currentLoop);
            ExprToBasicVar(*expr, ret, NULL);
            return ret;
        }
    }
    return UTL_VOID;
}

//-------------------------------------------------------------------------------


UnsignedM utl_SerMap::GetExpressionUnsignedMValue (const char *exprName, int currentLoop)
{
    UnsignedM ret;
    const UTL_SerMap *smObj = GetSerMap();
    if (smObj && exprName && exprName[0] != '\0') {
        Expr *expr = const_cast<Expr *>(smObj->GetUserExprExpression(exprName));
        if (expr) {
            expr->FixType(EXPR_UNSIGNED);
            expr->Jam(currentLoop);
            ExprToBasicVar(*expr, ret, NULL);
            return ret;
        }
    }
    return UTL_VOID;

}

//-------------------------------------------------------------------------------


IntM utl_SerMap::GetExpressionIntMValue (const char *exprName, int currentLoop)
{
    IntM ret;
    const UTL_SerMap *smObj = GetSerMap();
    if (smObj && exprName && exprName[0] != '\0') {
        Expr *expr = const_cast<Expr *>(smObj->GetUserExprExpression(exprName));
        if (expr) {
            expr->FixType(EXPR_INTEGER);
            expr->Jam(currentLoop);
            ExprToBasicVar(*expr, ret, NULL);
            return ret;
        }
    }
    return UTL_VOID;
}

//------------------------------------------------------------------------------
UTL_SerMap *utl_SerMap::GetSerMap(bool reportErr) const
{
    UTL_SerMap      *serMap      = 0;
    Loadboard *lb = getLoadboard(_loadboardIdx);
    utl_SerMap      *myThis     = const_cast<utl_SerMap *>(this);

    // if sermap is not found nor currently active, update indices
    // with the current active table
    if (_active && (!lb || (lb != EV_CURTP->GetActiveLoadboard())))
        serMap = myThis->UpdateActiveIndices(false);
    else if (lb && (lb == EV_CURTP->GetActiveLoadboard())) {
        if (_sermapIdx >= 0) {
            serMap = lb->GetSerMap(_sermapIdx);

            // if sermap is deleted or name has changed
            // see if the same name exists
            if (!serMap || (!_name.empty() && strcmp(_name.c_str(), serMap->GetName()) != 0)) {
                serMap = myThis->UpdateSerMapIdx(*lb, false);
                if (!serMap)
                    myThis->_sermapIdx = -1;
            }
        }
    }

    if (!serMap && reportErr)
        UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", 0, __FILE__, __LINE__);

    return serMap;
}

//------------------------------------------------------------------------------
UTL_SerMap *utl_SerMap::UpdateActiveIndices(bool reportErr)
{
    // shared memory is not initialized
    if (!utl_ObjectAccessor::instance().InitDone())
        return 0;

    // get active Loadboard
    Loadboard *lb = 0;
    SharedMemory::lock shmLock;
    lb = static_cast<Loadboard *>(EV_CURTP->GetActiveLoadboard());
    if (!lb)
        return 0;

    // update loadboard index
    _loadboardIdx = utl_ObjectAccessor::instance().GetIndex(lb->GetFullName(), OBJ_ADAPTERBOARD);

    // update sermap index
    return UpdateSerMapIdx(*lb, reportErr);
}

//------------------------------------------------------------------------------
UTL_SerMap *utl_SerMap::UpdateSerMapIdx(const Loadboard &lb,
                                        bool       reportErr,
                                        int        index)
{
    // update _sermapIdx
    UTL_SerMap *sermap = 0;
    if (index >= 0) {
        sermap = lb.GetSerMap(index);
        _sermapIdx = (sermap ? index : -1);
    } else if (!_name.empty())
        sermap = lb.GetSerMapAndId(_name.c_str(), _sermapIdx);

    if (!sermap && reportErr) {
        char buf[256];
        if (index >= 0) 
            sprintf(buf, "Invalid parameter Index");
        else
            sprintf(buf, "Invalid parameter Name '%s'", _name.empty() ? "" : _name.c_str());
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, 0, __FILE__, __LINE__);
    }

    return sermap;
}

