#pragma once
/*************************************************************************\
* (c) Copyright 2022-2023, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.  All Rights Reserved.               *
\*************************************************************************/

#include <map>

typedef std::pair<double, double> FPVIFactors;
typedef std::map<double, FPVIFactors > FPVIFrequency;
typedef std::multimap<double, FPVIFrequency *> FPVIIRange;
typedef std::multimap<double, FPVIIRange *> FPVIVRange;

class FPVICompensationMap {
public:
  static FPVICompensationMap *getInstance();

  ~FPVICompensationMap();

  // Returns settling time value in seconds (s)
  double getFVSettlingTime(double V1, double V2, double freq, double vRange, double iRange, bool addRelay = true);
  void print();

private:
  FPVICompensationMap();
  FPVIVRange m_mapFVData;
};
