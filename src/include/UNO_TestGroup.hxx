////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2012
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#pragma once

#include <NewFlow.hxx>
namespace stgcore {
    enum class Privacy;
}
//------------------------------------------------------------------------------
class UNO_TestGroup : public EVO_SharedFlowNode
{
public:
  enum UIEvent { INHERIT_STARTED = 2000, INHERIT_COMPLETED };

  UNO_TestGroup(EVO_FlowNode *first, const char *name);
  UNO_TestGroup(const UNO_TestGroup &grp, EVO_FlowNode *first,
		bool doNotify = true, const FlowNodeMap *nodeMap = 0);
  UNO_TestGroup(EVO_SharedFlowNode &shared);

  // for GUI support
  void IsBeingLoadedByTestTool();

  // for GUI inheritance support
  bool           IsInherited() const;
  UNO_TestGroup *GetInheritsFrom() const;
  void           Inherit(UNO_TestGroup *testGrp);
  void           MakeLocal();
  bool           IsLocal(evt_object_type type) const;
  bool           IsPortDefinitionLocal() const;
  bool           IsGlobalResultLocal() const;
  bool           IsAllBlocksLocal() const;
  void           MakeSetupObjectLocal(evt_object_type type);
  void           MakePortDefinitionLocal();
  void           MakeGlobalResultLocal();
  void           MakeAllBlocksLocal();
  int            NumInheritsFromMe() const;
  UNO_TestGroup *GetInheritsFromMe(int index) const;
  int            GetInheritableNameList(char **names, int listLen, int strLen) const;

private:
  ~UNO_TestGroup();

  // disallow implicit methods
  UNO_TestGroup(const UNO_TestGroup &);
  UNO_TestGroup &operator=(const UNO_TestGroup &);

  void  DoInherit(UNO_TestGroup *testGrp);
  const UTL_UTest *GetExecObj() const;
};

//------------------------------------------------------------------------------
class UNO_CTestGroup : public EVO_SharedFlowNode
{
public:
  UNO_CTestGroup(EVO_FlowNode *first, const char *name);
  UNO_CTestGroup(const UNO_CTestGroup &grp, EVO_FlowNode *first,
		 bool doNotify = true, const FlowNodeMap *nodeMap = 0);

  // for GUI support
  void IsBeingLoadedByTestTool();

private:
  ~UNO_CTestGroup();

  // disallow implicit methods
  UNO_CTestGroup(const UNO_CTestGroup &);
  UNO_CTestGroup &operator=(const UNO_CTestGroup &);
};
