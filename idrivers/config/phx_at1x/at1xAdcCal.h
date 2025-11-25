#pragma once

#include "support_lib/at1x_config_support/cal_data/AT1xDcvHwAccess.h"

////////////////////////////////////////////////////////////////////////////////
class AT1xAdcCal
{
public:
  void calibrate(LTXC::Core::HWContext & hwc);
  void setIsAdcTraining(bool flag) { isAdcTraining = flag; }
  bool getIsAdcTraining() { return isAdcTraining; }

  virtual ~AT1xAdcCal();
  static AT1xAdcCal *getInstance();

private:
  // Disallow copies, and allow only the getInstance member function to
  // create the singleton instance.
  AT1xAdcCal();
  AT1xAdcCal(const AT1xAdcCal&);
  AT1xAdcCal & operator=(const AT1xAdcCal&);

  ////////////////////////////////////////////////////////////
  // computeLinearRegression()
  //   Generic function for Simple linear regression.
  // Commonly used to compute gain and offset, where
  //   x_array = the input (expected) values
  //   y_array = the output (measured) values
  bool computeLinearRegression(
    const std::vector<double> &x_array,
    const std::vector<double> &y_array,
    double &gain,
    double &offset);

  LTXC::AT1x::AT1xDcvHwAccess * dcvHwAccess;
  bool isAdcTraining;
  std::map<int, LTXC::Core::Resource> perBoardFirstSegRsrcMap;
};
