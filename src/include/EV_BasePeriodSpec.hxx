//
// Copyright (C) Trillium A Division of LTX 2006
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: EV_BasePeriodSpec.hxx
// Created: Feb 21, 2006
// Description:
//    This internal spec object is used to facilitate the complexity that arose
//    around managing the BasePeriod in Concurrent Test objects (EVO_CTest).
//    There is only one of these EV_BasePeriodSpec objects and it is contained in the
//    TestProg. A new one is always created for each enVision session, i.e. this spec
//    object is never saved in the eva file.
//
//    The source file, EV_BasePeriodSpec.cxx, is in $ms/4gl/class/spec
//

#ifndef EV_BASEPERIODSPEC_HXX
#define EV_BASEPERIODSPEC_HXX


#include <pointer_typedefs.hxx>

class EV_BasePeriodSpec {
public:
  EV_BasePeriodSpec();
  ~EV_BasePeriodSpec();

  // EV_BasePeriodSpec is a singleton, i.e. there is only one EV_BasePeriodSpec in
  // any enVision session. These static functions retrieve that it and do the
  // respective operation in that singleton instance.
  static int AddParam(const char *paramName, const char *expr);
  static void RemoveParam(int paramIndex);
  
  static int AddCCTestCat(const char *cctestName);
  
  static void SetCCBasePeriod(int paramIndex, int catIndex, const char *expr);

  // clear the parameter in the given category - this will revert the parameter to
  // inherit from the default category for the spec
  static void ClearCCBasePeriod(int paramIndex, int catIndex);

  // clear all the parameters in the given category
  static void ClearCCBasePeriod(int catIndex);
  
  static void SelectCat(int catIndex);
  static void SelectDefaultCat();
  static int GetDefaultCatIndex();

  // called by the CTest when its name changes
  static void ChangeCatName(int catIndex, const char *cctestName);
  
  static void DebugDump(FILE *file = stderr, unsigned int indent = 0);
  
  static void Test();

private:
  EVO_SpecPtr specPtr;
  EVO_MaskPtr maskPtr;
  
  void Initialize();
  
  static EVO_Spec* GetSpec();

};


#endif
