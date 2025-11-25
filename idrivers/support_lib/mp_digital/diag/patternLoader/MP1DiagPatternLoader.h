#pragma once
/*************************************************************************\
* (c) Copyright 2012-2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "support_lib/mp_digital/diag/patternParser/MP1DiagPatternParser.h"

namespace LTXC {
  namespace Core {
    class EventFolder;
    class HWContext;
  }

  class MP1DiagPatternLoader {
  public:
    static MP1DiagPatternLoader *instance();

    ~MP1DiagPatternLoader();

    // General description from the design document:
    // The MP1 diag pattern loader provides the following functions for loading
    // and running patterns. Error condition is handled by exception flow.
    //
    // In all cases, the Resource argument controls which MP1 boards will be
    // affected. Only one pin per board / slot need be specified. Additional
    // pins on the same board will be ignored.

    // Parse the diag pattern file and load its setup to hw for the specified
    // MP1 boards. Parsing is delegated to MP1DiagPatternParser.
    void load(char const *filename, Core::HWContext &hwc, bool clear, bool isParallel40 = false);
    void unload(Core::HWContext &hwc);

    void start(char const *seqName, Core::HWContext &hwc, double timeout = 0.0, bool isSendTrigger = true);
    void waitForPatternDone(Core::HWContext &hwc, double timeout);
    void abort(Core::HWContext &hwc);

    void setKAP(Core::HWContext &hwc, char const *patName);
    void clearKAP(Core::HWContext &hwc);

    void setFlag(Core::HWContext &hwc, int flag);
    void clearFlag(Core::HWContext &hwc, int flag);

    void setPeriod(Core::HWContext &hwc, double period, unsigned repDecRate = 0);
    void setTxOffset(Core::HWContext &hwc, double txOffset);
    void setRxOffset(Core::HWContext &hwc, double rxOffset);

  private:
    MP1DiagPatternParser parser;
    Core::EventFolder const *eventFolder;

    void registerEventFolder();
    void unregisterEventFolder();
    void trySetPeriod(Core::HWContext &hwc, double period, unsigned repDecRate);

    // Singleton constructor is private.
    MP1DiagPatternLoader();
    // Disallow copies of any kind.
    MP1DiagPatternLoader(MP1DiagPatternLoader const &);
    MP1DiagPatternLoader &operator=(MP1DiagPatternLoader const &);
  };
}
