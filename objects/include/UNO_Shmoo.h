////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/objects/shmoo/UNO_Shmoo.cpp
//
////////////////////////////////////////////////////////////////////////////////
#pragma once

#include <string>
#include <vector>
#include "symtab.hxx"
#include "array_typedefs.hxx"
#include "Plot.hxx" //// Legacy PlotTools support
#include "ShmooPoint.h"

namespace UTL {
  class Shmoo;
  class ShmooData;
  class ShmooAlgorithm;
  class ShmooFormatter;
};

//-----------------------------------------------------------------------------
class UNO_Shmoo : public BaseSymbol
{
public:
  UNO_Shmoo();
  UNO_Shmoo(const char *name);
  UNO_Shmoo(const UNO_Shmoo &shmoo);
  UNO_Shmoo &operator=(const UNO_Shmoo &) = delete;

  const char         *GetTitle() const           { return _title.GetString(); }
  int                 GetNumAxes() const         { return _axes.LargestDefined() + 1; }
  bool                GetTestGroupEnable() const { return _testGrpEnable; }
  EVO_SharedFlowNode *GetTestGroup() const       { return _testGrp.dref(); }
  const char         *GetBlock() const           { return _block.GetString(); }
  bool                GetByPin() const           { return _bypin; }

  // if algorithm/formatter is not defined,
  // return the default if dflt is true, 0 otherwise
  const char *GetAlgorithm(bool dflt = false) const;
  const char *GetFormatter(bool dflt = false) const;

  EVO_Axis   *GetAxis(int index) const;
  bool        SetAxis(int index, EVO_Axis *axis);
  bool        InsertAxis(int index, EVO_Axis *axis, bool before = true);
  bool        DeleteAxis(int index);
  
  void        SetTitle(const char *title);
  void        SetTestGroupEnable(bool enable);
  void        SetTestGroup(EVO_SharedFlowNode *testGrp, const char *block = 0);
  void        SetByPin(bool bypin);
  void        SetAlgorithm(const char *algorithm);
  void        SetFormatter(const char *formatter);

  // name is TestGroup or TestGroup.Block
  std::string GetTestGroupName() const;
  bool        SetTestGroupName(const char *name);

  // GUI support
  bool        GetHalt() const    { return _halt; }
  void        SetHalt(bool halt) { _halt = halt; }
  UNO_Shmoo  *Clone(const std::string &name) const; // Forwards to CloneTemporary if object was created by ObjectAccess/Is a temporary
  UNO_Shmoo  *CloneTemporary(const std::string &name) const; // clone axes as well
  unsigned    GetAxisId(int index) const;

  // GUI support: move to before toIdx if before is true, move to after toIdx if false
  void        MoveAxis(int fromIdx, int toIdx, bool before);

  void        Cleanup();

  bool        IsScanAlgorithm() const;

#ifdef PHASE_EXEC_LIB
  static bool IsExecutingShmoo();

  // Thread safe global abort for Margin/Shmoo
  static bool AbortedExecution();
  struct AbortException : std::exception {};
  // Instances of this class increment/decrement
  // the execution counter
  // Once it reaches 0, we know there is no longer a margin/shmoo executing
  struct ExecutingContext
  {
      ExecutingContext();
      ~ExecutingContext();
    private:
      bool first;
  };

  bool            ExecuteCoord(unsigned x, unsigned y = 0, unsigned z = 0);
  bool            ExecuteCoord(const ShmooPoints &points);
  UTL::ShmooData &GetData();
  void            Restore();
  void            Restore(bool exec);

  void SetParamCheckFail(bool fail, const char *msg = 0);
  bool ExecuteTestGroup(const ShmooPoints &points);
  
  // If noThrow is false, a throw will happen instead of a report error
  bool Validate(bool validateAlgorithm, bool noThrow = true);

  static  void RestoreLastSinglePoint();
  static  bool SetupByPinContext();  // return true if global pin filter changed
  static  void RestoreByPinContext();

  // Tool plugin support

  bool ByCharTool() const      { return _byCharTool; }
  void SetByCharTool(bool set) { _byCharTool = set; }

  typedef void (*PluginCallback)(const UTL::Shmoo &shmoo, bool done);
  static  void RegisterCallback(PluginCallback callback);
  static  void UnregisterCallback(PluginCallback callback);

  // for unit test
  bool GetCharToolTest() const   { return _charToolTest; }
  void SetCharToolTest(bool set) { _charToolTest = set; }
  void DebugDumpData(FILE *file, unsigned int indent) const;
#endif

  static bool ValidBlockName(EVO_SharedFlowNode &testGrp, const char *block);

  //// Legacy PlotTools support
  ////  To be deleted once the new CharacterizationTool is available
  void                SetByPlotTool(bool set)    { _byPlotTool = set; }
  void                SetIncrementalExec(bool)   {}
  bool                Readable() const;
  bool                Halted() const;
  void                SetLastTestRtls(int, bool on);
  void                SetPatCntOnFail(int, bool on);
  EVP_PlotStatus      GetStatus() const;
  EVP_TestSpaceStatus GetTestSpaceStatus(int) const;
  void                SetSinglePointExec(bool on);
  void                SinglePointExec(const EVO_Coord &point);
  bool                SinglePointExec() const;
  void                SetTestGroup(BaseSymbol *testgrp, int);
  EVO_FlowNode       *GetTestGroup(int) const;
  double              GetValue(const EVO_Coord &coord);
  bool                GetCheckParam(const EVO_Coord &coord);
  EVO_DataSpace      &GetDataSpace();
  void                Register();
  void                UnRegister();

protected:
  ~UNO_Shmoo();

#ifdef PHASE_EXEC_LIB
  virtual boolean Execute__vtl();
  virtual void    BreakpointCleanup__vtl(boolean ghostCleanup);
#endif

  virtual void    SetAncChange__vtl(BaseStatusObj    *obj,
                                    const EVO_Status &status,
                                    EVO_StatusData   *data);
  virtual void    DebugDump__vtl(FILE *file, unsigned int indent, const char *select) const;

private:
  static bool EmptyStr(const char *str) { return (!str || !*str); }

  bool SetAxis(int index, EVO_Axis *axis, bool insert);
  void SetAxisAndId(int index, EVO_AxisPtr &axis, unsigned id);

#ifdef PHASE_EXEC_LIB
  const char *GetParamCheckMsg() const { return _paramCheckMsg.GetString(); }

  bool Exec(bool notify = true);
  bool ExecCoord(const ShmooPoints &points, bool notify = true);
  void InitExec();
  void CompleteExec(UTL::ShmooAlgorithm *algorithm, bool restored = true);
  bool IsReset() const;
  void SaveAxisState();
  void SetupAxes(bool setupInternal);
  void SetupMcl();
  void SetupCoordinates(UTL::ShmooData &data, const UTL::ShmooAlgorithm &algorithm);
  void SetupCoordinates(UTL::ShmooData &data, const ShmooPoint &point);

  EVO_Test *GetTest() const;
  EVO_Test *GetTestAndBlock(int &blockIdx, int &numBlocks) const;
  void      ExecuteBlocks(UTL_UTest *test, int start, int end);

  void ExecutePoint(UTL::ShmooData &data);
  void ExecTestGroup(UTL::ShmooData &data);
  void ExecCallbackFunction(bool updateData = true);
  void ExecForRestore();

  void ValidateByPin(char *err, int size) const;
  bool ParamCheckFailed(UTL::ShmooData &data);
  void ExecPluginCallbacks(bool done);

  UTL::ShmooAlgorithm *GetShmooAlgorithm() const;
  UTL::ShmooFormatter *GetShmooFormatter() const;

  //// Legacy PlotTools support
  ////  To be deleted once the new CharacterizationTool is available
  bool   ByPlotTool() const { return _byPlotTool; }
  double InitLegacyContainer(const UTL::ShmooData &data);
  void   UpdateLegacyContainer(const UTL::ShmooData &data,
                               double max, int &points, double &percent,
                               double &oldPercent, double &fivePercent, bool failCntEnabled);
#endif

  sm_chrptr             _title;
  EVO_AxisArray         _axes;
  IntArray              _axisIds;
  unsigned              _axisId;

  // test space
  bool                  _testGrpEnable; // true if TestGroup mode, false if CallbackFunction
  EVO_SharedFlowNodePtr _testGrp;       // TestGroup or CTestGroup
  sm_chrptr             _block;         // TestGroup block name
  bool                  _bypin;         // true if by pin mode
  sm_chrptr             _algorithm;
  sm_chrptr             _formatter;

  bool                  _halt;           // for GUI support
  bool                  _paramCheckFail; // for new error handler
  sm_chrptr             _paramCheckMsg;  // param check error msg when _paramCheckFail is true
  UTL::ShmooData       *_data;           // data only available in utlrt virtual memory
  EV_Mcl                _mcl;
  bool                  _byCharTool;     // CharTool should set it before calling Execute
  bool                  _charToolTest;   // for unit test

  //// Legacy PlotTools support
  ////  To be deleted once the new CharacterizationTool is available
  bool            _byPlotTool;
  bool            _readable;
  bool            _testFailCount;
  bool            _singlePointExec;
  EVO_Coord       _singlePoint;
  EVO_DataSpace   _dataSpace;
};
