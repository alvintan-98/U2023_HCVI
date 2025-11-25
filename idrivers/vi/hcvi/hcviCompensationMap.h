#pragma once
/*************************************************************************\
* (c) Copyright 2025-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.  All Rights Reserved.               *
\*************************************************************************/

#include <map>

class HCVICompensationMap {
public:
  static const HCVICompensationMap& getInstance();
  double getFVSettlingTime(const double v1, const double v2, const double freq, const double vRange, const double iRange, const bool addRelay = true) const; // Returns settling time value in seconds (s)

private:
  // Private type aliases - not accessible to external code
  using HCVIFactors   = std::pair<double, double>;
  using HCVIFrequency = std::map<double, HCVIFactors>;
  using HCVIIRange    = std::map<double, HCVIFrequency*>;
  using HCVIVRange    = std::map<double, HCVIIRange*>;

  HCVICompensationMap();
  ~HCVICompensationMap();
  HCVIVRange mapFVData;

  // Delete copy/move to enforce single instance
  HCVICompensationMap(const HCVICompensationMap&) = delete;
  HCVICompensationMap& operator=(const HCVICompensationMap&) = delete;
  HCVICompensationMap(HCVICompensationMap&&) = delete;
  HCVICompensationMap& operator=(HCVICompensationMap&&) = delete;
};