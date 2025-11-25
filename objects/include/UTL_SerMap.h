////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation   2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Denise Nguyen (dnguyen)
// Module:      UTL_SerMap.h
// Created:     Friday June 11, 2010
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              06/11/10       Initial implementation dnguyen_RF32_130315
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/objects/sermap/UTL_SerMap.cpp
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(UTL_SERMAP_H)
#define UTL_SERMAP_H

#include <array_typedefs.hxx>
#include <string>
#include <set>
#include <memory>
#include <expr.hxx>
#include <Pgid.hxx>
#include <UTL_SerMapBaseSymbol.h>
#include <UTL_OA_SerMap.h>
#ifndef PRIMITIVE_ARRAYS_HXX
#include <PrimitiveArrays.hxx>
#endif
#define EVT_SERMAP_EXPR "SerMap"
#define INVALID_LOOP_VALUE  -9999

class UTL_UserExpression : public BaseSharedObject {

public:                        
    UTL_UserExpression(const char *name);
    UTL_UserExpression(const char *name, const char *exprStr);
    UTL_UserExpression(const UTL_UserExpression &uexpr);
    ~UTL_UserExpression();

    void SetName(const char *name);
    void SetExpression(const char *eStr);

    const char *GetName() const { return exprName.dref(); }
    const Expr *GetExpression() const { return expr.dref(); }
    const char *GetExpressionStr(ev_ExprDisplayMode displayMode= ev_ShowExpr) const;
    void DebugDump(FILE* file, int indent) const;
    void Save(FILE *file, int indent) const;
private:
    sm_chrptr    exprName;
    ExprPtr      expr;
};

typedef BaseSharedShm1D<UTL_UserExpression>        UTL_UserExpressionArray;
typedef BaseSharedShmP <UTL_UserExpression>        UTL_UserExpressionPtr;

//////////////////////////////////////////////////////////////////////////////

class UTL_MapRowSite : public BaseSharedObject {
public:
    UTL_MapRowSite();
    UTL_MapRowSite(const UTL_MapRowSite &mrs);
    UTL_MapRowSite(const int *val, int size);
    ~UTL_MapRowSite();
    int GetValueAt(int idx) const;

    void SetValues(const int *val, int size);

    // The reason we want to make this return IntArray* instead of IntArray&
    // because we want to return something NULL incase invalid argument
    const IntArray *GetValues() const { return ((value[0] == INVALID_LOOP_VALUE) ? NULL : &value); }

    int NumOfInts() const;

    void DebugDump(FILE *file, int indent) const;
    void Save(FILE *file, int indent) const;
private:
    IntArray value;
};

typedef BaseSharedShm1D<UTL_MapRowSite>        UTL_MapRowSiteArray;
typedef BaseSharedShmP <UTL_MapRowSite>        UTL_MapRowSitePtr;

////////////////////////////////////////////////////////////////////////////////

class UTL_MapRow : public BaseSharedObject {
public:
    UTL_MapRow();
    UTL_MapRow(const UTL_MapRow &mr);
    ~UTL_MapRow();

    // Note that zbSite means zero-base site index to this API
    // From the ascii file it was one-based but changed to zero
    // base when call thses API
    bool AddMapRowSite(int zbSite, const int* data, int size) ;
    const UTL_MapRowSite *GetMapRowSite(int zbSite) const;
    const IntArray *GetMapRowSiteValues(int zbSite) const;

    int NumMapRowSites() const { return mapRowSites.LargestDefined() + 1; }
    bool ValidMapRowSiteIndex(int index) const 
    { return (index >= 0 && index <= NumMapRowSites()); }

    void Save(FILE* file, int indent) const;
    void DebugDump(FILE* file, int indent) const;

private:
    UTL_MapRowSiteArray mapRowSites;

};

typedef BaseSharedShm1D<UTL_MapRow>        UTL_MapRowArray;
typedef BaseSharedShmP <UTL_MapRow>        UTL_MapRowPtr;

//////////////////////////////////////////////////////////////////////////////

class UTL_PinMapRow : public BaseSharedObject{
public:
    UTL_PinMapRow(const char *name);
    UTL_PinMapRow(const UTL_PinMapRow &pmr);
    ~UTL_PinMapRow();

    const EV_Pgid &GetPin() const { return pin; }
    const char *GetPinName() const;

    const UTL_MapRow *GetMapRow() const { return mapRow.dref(); }

    // Note that zbSite means zero-base site index to this API
    // From the ascii file it was one-based but changed to zero
    // base when call thses API
    const UTL_MapRowSite *GetMapRowSite(int zbSite) const;
    const IntArray *GetMapRowSiteValues(int zbSite) const;

    bool AddMapRowSite(int zbSite, const int *data, int size);
    

    void DebugDump(FILE *file, int indent) const;
    void Save(FILE *file, int indent) const;
private:
    EV_Pgid  pin;
    UTL_MapRowPtr mapRow;
};

typedef BaseSharedShm1D<UTL_PinMapRow>        UTL_PinMapRowArray;
typedef BaseSharedShmP <UTL_PinMapRow>        UTL_PinMapRowPtr;

//////////////////////////////////////////////////////////////////////////////


class UTL_PinGroupMap : public BaseSharedObject {
public:
    // autoCreatePions: to decide whether or not it will automatically construct all
    // PinMapRow of all pins resides in the pg expression
    // Normally it will be set to false when call from una parser; and will be set
    // to true if it created from GUI package tool
    UTL_PinGroupMap(const Expr *pg, Loadboard &parentLoadbrd, bool autoCreatePins = false);
    UTL_PinGroupMap(const UTL_PinGroupMap &pgm, Loadboard &parentLoadbrd);
    ~UTL_PinGroupMap();

    Expr *GetPinGroupExpr() const;
    const char *GetPinGroupName() const;
    EV_Pgid GetPgid() const;


    bool InsertPinMapRow(int index, const char *pinName, bool validatePins = true);
    bool DeletePinMapRow(int index);
    UTL_PinMapRow *GetPinMapRow(int index);
    const UTL_PinMapRow *GetPinMapRow(const char *pinName) const;

    bool InsertPinMapRowSite(int pinIndex, int zbSite, const int *data, int size);

    const IntArray *GetPinMapRowSiteValues(int pinIndex, int zbSite) const;

    const Loadboard *GetParent() const { return parent.dref(); }

    int NumPinMapRows() const { return pinMapRows.LargestDefined() + 1; }

    bool ValidPinMapRowIndex(int index) const { return (index >= 0 && index <= NumPinMapRows()); }

    void DebugDump(FILE *file, int indent) const;
    void Save(FILE *file, int indent) const;
    // GUI Support
    const char *GetPinMapName(int index) const;
    IntArray *GetValuesForGroup(int zbSite) const;
    void ReLoadingPinGroup();

private:
    bool IsPinInLoadboard(EV_Pgid &pin) const;
    bool IsPinInGroup(EV_Pgid &pin) const;
    bool ValidPin(const char *pinName);
    ExprPtr     pinGrp;
    LoadboardPtr        parent;
    UTL_PinMapRowArray pinMapRows;
};

typedef BaseSharedShm1D<UTL_PinGroupMap>        UTL_PinGroupMapArray;
typedef BaseSharedShmP <UTL_PinGroupMap>        UTL_PinGroupMapPtr;

// ==============  Implementation Note ===================
// These data will be only used by utlrt and therefore it was
// not designed to be in shared memory
struct LoopDataStruct; // Forward declaration
typedef std::set<int> LoopSet;
typedef std::shared_ptr<LoopDataStruct> LoopDataPtr;
typedef std::vector<LoopDataPtr>LoopDataArray;


//forward declaration 
namespace UTL { 
    class UTL_INSTANCE;
}
/////////////////////////////////////////////////////////////////////////

class UTL_SerMap : public BaseSharedObject
{
public:
    enum SerMapType {
        SERMAP_UNDEFINED = -1,
        SITES_ONLY = 0,
        PINS_AND_SITES,
        REFERENCE
    };
    static const char *GetSerMapIterName() { return currentSMIterName; }
    static const int   GetSerMapIterCurrentLoopIndex() { return currentSMIterIndex; }
    static const int   GetSerMapIterMaxLoopIndex()    { return currentSMIterMaxIndex; }
    static UTL::SerMapIter *GetSerMapIterPtr() {return pCurrentSMIter; }
    
    UTL_SerMap(Loadboard &parentLoadbrd);
    // Since name of a sermap is unique within a loadboard, copy constructor must require new name
    UTL_SerMap(const UTL_SerMap& sm, const char *newName=NULL);
    UTL_SerMap(const UTL_SerMap& sm, Loadboard &parentLoadbrd, const char *newName=NULL);
    UTL_SerMap(const char *name, Loadboard &parentLoadbrd);
    ~UTL_SerMap();

    void SetName(const char *nameStr);
    const char *GetName() const { return serMapName.dref(); }

    const Loadboard *GetParent() const { return parent.dref(); }

    bool IsEmpty();

    void SetTypeStr(const char *typeStr);
    void SetType(SerMapType type);
    const char *GetTypeStr() const;
    SerMapType GetTypeForStr(const char *type) const;
    SerMapType GetType() const;

    // Reference
    void SetReferenceExpr(const char *refStr);
    const Expr *GetReferenceExpr() const { return referenceExpr.dref(); }
    const char *GetReferenceStr(ev_ExprDisplayMode displayMode= ev_ShowExpr) const;
    const char *GetReferenceValue() const;

    // UserExpression
    bool InsertUserExpression(int index, const char *exprName, const char *uexpr);
    bool AppendUserExpression(const char *exprName, const char *uexpr);
    bool DeleteUserExpression(int index);

    UTL_UserExpression *GetUserExpression(int idx);
    const UTL_UserExpression *GetUserExpression(int idx) const;
    const UTL_UserExpression *GetUserExpression(const char *exprName) const;
    const char* GetUserExprName(int which) const;
    const Expr *GetUserExprExpression(const char *exprName) const;
    void SetUserExprName(int which, const char *name);

    // MapRow support
    const UTL_MapRow *GetMapRow() const { return serMapRow.dref(); }
    UTL_MapRow *AddMapRow();
    bool AddMapRowSite(int zbSite, const int *data, int size);
    const UTL_MapRowSite *GetMapRowSite(int zbSite) const;
    const IntArray *GetMapRowSiteValues(int zbSite) const;

    // PinGroupMap
    bool InsertPinGroupMap(int index, const Expr *pgExpr, bool autoCreatePins = true);
    bool DeletePinGroupMap(int index);

    UTL_PinGroupMap *GetPinGroupMap(int idx);
    const UTL_PinGroupMap *GetPinGroupMap(int idx) const;
    const UTL_PinGroupMap *GetPinGroupMapForGroupID(EV_Pgid &pgid) const;
    Expr *GetPinGroupExpr(int idx) const;
    EV_Pgid GetPinGroupPgid(int idx) const;
    const char *GetPinGroupName(int idx) const;
    
    // PinMapRow
    bool InsertPinMapRow(int grpIndex, int pinIndex, const char *pinName, bool validatePins=true);

    const UTL_PinMapRow *GetPinMapRow(int grpIndex, int pinIndex) const;

    bool InsertPinMapRowSite(int grpIndex, int pinIndex, int zbSite, const int *data, int size);

    const IntArray *GetPinMapRowSiteValues(int grpIndex, int pinIndex, int zbSite) const;

    // Returns true if the given index is within the range of defined userExpr
    bool ValidUserExpressionIndex(int index) const;                                                                             
    bool ValidPinGroupMapIndex(int index) const;
    int NumOfUserExpressions() const;
    int NumOfPinGroupMaps() const;    
    int NumMapRowSites() const;
    void Save(FILE* file, int indent) const;
    void DebugDump(FILE* file, int indent) const;                                                                                                                            
    void BuildLoopInfo(LoopSet &loopSet);
    // Flag to decide whether or nor BuildLoopInfo should be executed
    bool IsDirty() { return dirty; }
    void SetDirty(bool dirtyFlag) { dirty = dirtyFlag; }
    bool ValidateSerMap();

    // GUI Support
    int NumOfPinMapRowsForGroup(int grpIndex) const;
    IntArray *GetMapRowSiteValuesForGroup(int grpIdx, int zbSite) const;
    // if pinIndex = -1, return group name; else return pinName in the 
    // pinGroup at grpIndex
    const char *GetPinGroupName(int grpIndex, int pinIndex) const;
    void ReLoadingSerMap();
    enum UIEvent         { STRUCTURE_CHANGED, VALUE_CHANGED };
    void NotifyChange(UIEvent event=VALUE_CHANGED);
    EV_String CreateUniqueName(const char *defaultName, const char *fromName=0, bool displayError = true);
private:
    // disallow implicit methods
    UTL_SerMap();
    UTL_SerMap(const UTL_SerMap& sm); 
    UTL_SerMap &operator=(const UTL_SerMap &);
    void AddToActiveList(const char *name) const;
    void RemoveFromActiveList(const char *name, UTL_SerMapBaseSymbol *obj = 0) const;
    void UpdateActiveList(const char *oldName, const char *newName);
    void SetSerMapIterName(const char *name);
    void SetSerMapIterMaxLoopIndex(int max);
    void SetSerMapIterCurrentLoopIndex(int index);
    void SetSerMapIter(UTL::SerMapIter *iter);
    sm_chrptr               serMapName;
    SerMapType              serMapType;
    ExprPtr                 referenceExpr;
    LoadboardPtr            parent;
    UTL_MapRowPtr           serMapRow;
    UTL_UserExpressionArray userExpr;
    UTL_PinGroupMapArray    pinGrpMap;
    bool                    dirty;
    int                     numSites;
    friend class            utl_SerMapIter;
    friend class            UTL::UTL_INSTANCE;
    // ===================  Implementation Note ======================
    // These data will be used only by utlrt and so it was intented to
    // not be part of sharememory section
    LoopSet                 loopSet;
    LoopDataArray           iteratorData;
    static char             *currentSMIterName;
    static int               currentSMIterIndex;
    static int               currentSMIterMaxIndex;
    static UTL::SerMapIter *pCurrentSMIter;
    // ========================= Note end ============================
};

typedef BaseSharedShmP <UTL_SerMap> UTL_SerMapPtr;
typedef BaseSharedShm1D<UTL_SerMap> UTL_SerMapArray;

///////////////////////////////////////////////////////////////////////////////
//
//      class UTL_SerMapClipboard
//
//
class UTL_SerMapClipboard : public BaseSharedObject {
public:
    UTL_SerMapClipboard();
    ~UTL_SerMapClipboard();

    static void Copy(const UTL_SerMap *srcSerMap);
    static void Paste(Loadboard *lb, int index);
    static void Clear();
    static bool IsEmpty(bool ignoreReferenceType=true);
private:
    LoadboardPtr lbPtr;
    static Loadboard *GetLoadboard();
    void Initialize();
    friend class Loadboard;
};

#endif
    



