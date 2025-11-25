////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#pragma once
    
#include "UNO_Shmoo.h"

//// Legacy MarginTool support copied from EVO_Margin.hxx (to be deleted)
enum EVm_MarginMode {
  EVm_Normal,
  EVm_Scan,
  EVm_MMInvalid
};

enum EVm_MarginTest {
  EVm_UseEtic,
  EVm_UseTestMethod,
  EVm_UseTest,
  EVm_MTInvalid
};

enum EVm_MarginStatus {
  EVm_NoStatus       = 0x0,
  EVm_Dirty      = 0x1,
  EVm_HaltMargin     = 0x2,  // used for tool to halt margin while it's running
  EVm_IndividualPins = 0x10, // if TRUE, show both group and pin results, otherwise, just group
  EVm_Enabled      = 0x20  // if TRUE, row is enabled
};


class EVO_Axis;

class MarginRow;
typedef BaseSharedShm1D<MarginRow> MarginRowArray;

//-----------------------------------------------------------------------------
class UNO_Margin : public BaseSymbol
{
public:
  UNO_Margin();
  UNO_Margin(const char *name);
  UNO_Margin(const UNO_Margin &margin);

  int        GetNumRows() const { return _rows.LargestDefined() + 1; }
  void       DeleteRow(int row);

  UNO_Shmoo *GetShmoo(int row) const;
  void       SetShmoo(int row, UNO_Shmoo *shmoo);
  void       InsertShmoo(int row, UNO_Shmoo *shmoo, bool before = true);
  
  Expr      *GetEnable(int row) const;
  void       SetEnable(int row, const char *str);

  // object access legacy margin API support
  EVO_Axis  *GetAxis(int row) const;
  void       SetAxis(int row, EVO_Axis *axis);
  bool       GetRowEnable(int row) const;
  void       SetRowEnable(int row, bool enable);

  // GUI support
  bool       GetHalt() const;
  void       SetHalt(bool halt);
  unsigned   GetRowId(int row) const;

  // GUI support: move to before toIdx if before is true, move to after toIdx if false
  void        MoveShmoo(int fromIdx, int toIdx, bool before);

  // ObjectProcessor support
  MarginRow *AddRow(BaseSymbol *obj);

#ifdef PHASE_EXEC_LIB
  virtual boolean Execute__vtl();

  void SetByCharTool(bool set); // tool plugin support
#endif

  //// Legacy MarginTool support (to be deleted)
  int              NumRows() const               { return GetNumRows(); }
  BaseSymbol      *GetRow(int row) const         { return GetAxis(row); }
  void             SetRow(int row, BaseSymbol *obj);
  void             InsertRow(int row, BaseSymbol *obj);
  BaseSymbol      *GetIndependent() const        { return 0; }
  void             SetIndependent(BaseSymbol *)  {}
  BaseSymbol      *GetPerColumnMF() const        { return 0; }
  Expr            *GetResultExpr() const         { return 0; }
  void             ChangeResultStr(const char *) {}
  BaseSymbol      *GetTestGroup() const;
  void             SetTestGroup(BaseSymbol *obj);
  EVm_MarginMode   GetMarginMode() const;
  void             SetMarginMode(EVm_MarginMode mode);
  evS_search_types GetSearchType() const;
  void             SetSearchType(evS_search_types type);
  EVm_MarginTest   GetMarginTest() const;
  void             SetMarginTest(EVm_MarginTest test);
  EVm_MarginStatus GetStatus() const;
  EVm_MarginStatus GetStatus(int row) const;
  void             SetStatus(unsigned32 status);
  void             SetStatus(int row, unsigned32 status);
  void             ResetStatus(unsigned32 status);
  void             ResetStatus(int row, unsigned32 status);
  
protected:
  ~UNO_Margin();

  virtual void SetAncChange__vtl(BaseStatusObj    *obj,
                                 const EVO_Status &status,
                                 EVO_StatusData   *data);
  virtual void DebugDump__vtl(FILE *file, unsigned int indent, const char *select) const;
    
private:
  // disallow implicit methods
  UNO_Shmoo &operator=(const UNO_Shmoo &);

  bool       ValidRow(int row, bool set = false) const;
  MarginRow *GetMarginRow(int row) const;
  void       SetAxis(int row, EVO_Axis *axis, bool insert, bool byObjAccess = false);

#ifdef PHASE_EXEC_LIB
  bool       IsReset() const;
#endif

  //// Legacy MarginTool support (to be deleted)
  void UpdateStatus(int row, unsigned32 status, bool set);
  void NotifyChange();

  MarginRowArray _rows;
  unsigned       _rowId;          // for row Ids
  int            _enableCount;    // for row enable expr name
  int            _shmooNameCount; // for shmoo name creation
};

typedef BaseSymbolShmP<UNO_Margin> UNO_MarginPtr;
typedef BaseSymbolShmP<UNO_Shmoo>  UNO_ShmooPtr;

//-----------------------------------------------------------------------------
class MarginRow : public BaseSharedObject
{
public:
  MarginRow(UNO_Shmoo *shmoo, const UNO_Margin *parent, const char *exprName, unsigned id);
  MarginRow(const MarginRow &row, const UNO_Margin *parent);
  ~MarginRow();

  UNO_Margin *GetParent() const { return _parent.dref(); }
  UNO_Shmoo  *GetShmoo() const  { return _shmoo.dref(); }
  const Expr *GetEnable() const { return &_enable; }
  Expr       *GetEnable()       { return &_enable; }
  bool        Enabled() const;
  int         GetId() const     { return _id; }

  void        SetShmoo(UNO_Shmoo *shmoo);
  void        SetEnable(const char *str);
  void        SetEnable(bool enable);
  bool        UpdateObject(const BaseSymbol *oldobj, const BaseSymbol *newobj);

private:
  // disallow implicit methods
  MarginRow(const MarginRow &);
  MarginRow &operator=(const MarginRow &);

  const SharedString *GetSharedString(const char *name) const;

  UNO_MarginPtr _parent;
  UNO_ShmooPtr  _shmoo;
  Expr          _enable;
  unsigned      _id; // for GUI undo
};
