// Copyright 2022 Cohu

#pragma once

#include "BufferedData.h"
#include "CalcManager.h"
#include "DectExec.h"
#include "ModDemodBaseCalcImpl.h"

namespace UTL {
namespace APPS {

class DectCalc::DectCalcImpl : public BaseCalc::Impl {
 public:
  DectCalcImpl(const StringS& CalcName, const PinM& MeasurePin)
      : BaseCalc::Impl(CalcManager::GetCalc<DectExec>(CalcName, MeasurePin,
                                                      ExecType::Dect)) {}
  virtual ~DectCalcImpl() {}

  void Prepare() override { setup()->Prepare(); };

  StringS1D GetCalcNames() override {
    StringS1D DectNames(1);
    DectNames[0] = setup()->CalcName().c_str();

    return DectNames;
  };

  auto setup() -> DectExec* {
    return static_cast<DectExec*>(BaseCalc::Impl::setup());
  };

  auto setup() const -> DectExec const* {
    return static_cast<DectExec const*>(BaseCalc::Impl::setup());
  };
};

}  // namespace APPS
}  // namespace UTL
