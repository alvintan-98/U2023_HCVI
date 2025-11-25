////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2011
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#ifndef utl_SERMAP_H
#define utl_SERMAP_H

#include <string>
#include "Device.hxx"
#include "BaseObjSupport.h"

class UTL_SerMap;
class Expr;
class BaseSymbol;

//------------------------------------------------------------------------------
class utl_SerMap : public utl_BasicObj
{
public:
    utl_SerMap();
    utl_SerMap(const char *name);
    utl_SerMap(const utl_SerMap &sermap);  // copy constructor
    ~utl_SerMap();

    utl_SerMap &operator=(const char *name);
    utl_SerMap &operator=(const utl_SerMap &serMap);

    bool operator==(const utl_SerMap &serMap) const;
    const UTL::StringS GetText() const { return utl_BasicObj::GetText(); }
    void               Print() const   { return utl_BasicObj::Print(); }
    void               Reclaim()       { delete this; }
    void               CopyContent(const utl_BasicObj &ot);
    bool               Valid() const   { return (GetSerMap(false)); }
    const char *       GetVMName() const;
    bool               VMEqual(const utl_BasicObj &) const;

    bool               BaseSymbolDefined() const { return true; }
    BaseSymbol        *GetBaseSymbol(bool activeOnly) const;

    UTL::SerMapTypeS  GetType() const;
    UTL::ArrayOfPinML GetPinGroups() const; // Get the pins or groups
    UTL::StringSL GetExpressionNames() const; // Get the expression Names
    UTL::FloatM GetExpressionFloatMValue (const char *exprName, int currentLoop); // get expression
    UTL::UnsignedM GetExpressionUnsignedMValue (const char *exprName, int currentLoop);
    UTL::IntM GetExpressionIntMValue (const char *exprName, int currentLoop);

    static utl_SerMap *ObtainObj()                 { return new utl_SerMap(); }
    static utl_SerMap *ObtainObj(const char *name) { return new utl_SerMap(name); }

    using utl_BasicObj::GetHandle; // to overload not hide
    static UTL::hdr_handle GetHandle(const char *name)
                       { return ObtainObj(name)->GetHandle(UTL::OBJ_SERMAP); }

    UTL_SerMap *GetSerMap(bool reportErr = true) const;

    // to setup sermap from inactive Loadboard
    // assumes always called by a new utl_SerMap
    void Setup(const char *name,
                const UTL::hdr_handle &lbHD, const Loadboard &lb);
    void SetupByIndex(int index,
                const UTL::hdr_handle &lbHD, const Loadboard &lb);
    void Setup(int sermapIdx, int loadbrdIdx);


private:
    void Clear();
    UTL_SerMap *UpdateActiveIndices(bool reportErr = true);
    UTL_SerMap *UpdateSerMapIdx(const Loadboard &lb,
                                bool reportErr = true,
                                int index = -1);


    hdr_index_type _loadboardIdx;  // index to BaseSymbol global lookup
    int            _sermapIdx;     // index to the UTL_SerMap array in LoadBoard
    std::string    _name;          // sermap name used to create
    bool           _active;        // true if created from an active Loadboard

};


#endif
