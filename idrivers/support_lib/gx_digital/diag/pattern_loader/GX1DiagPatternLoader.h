#pragma once
/*************************************************************************\
* (c) Copyright 2012-2013, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "support_lib/gx_digital/diag/pattern_parser/GX1DiagPatLoader.h"
#include "cosmos/cap/area/CapArea.h"

namespace LTXC {
  namespace Core {
    class HWContext;
    class Resource;
    class EventFolder;
  }

  class GX1DiagPatternLoader {
  public:
    static GX1DiagPatternLoader *instance(bool gDisableUnregisterEvent=false); 

    ~GX1DiagPatternLoader();

    enum PatFlags { PF_TCI = 0x4, PF_IFAIL = 0x8, PF_CPU = 0x10, PF_USER1 = 0x20, PF_USER2 = 0x40, PF_USER3 = 0x80 };
    // General description from the design document:
    // The GX1 diag pattern loader provides the following functions for loading
    // and running patterns. Error condition is handled by exception flow.
    //
    // In all cases, the Resource argument controls which GX1 boards will be
    // affected. Only one pin per board / slot need be specified. Additional
    // pins on the same board will be ignored.

    // Parse the diag pattern file and load its setup to hw for the specified
    // GX1 boards. Parsing is delegated to GX1DiagPatternParser.
    void load(const std::string &, const std::string &);
    void load(const std::string &, Core::HWContext &);

    void unloadPatterns(const std::string&);
    void unloadPatterns(Core::HWContext&);

    void start(const std::string &, const std::string &, double timeout = 0.0);
    void start(const std::string &, Core::HWContext &, double timeout = 0.0, bool isSendTrigger=true, bool disableUnregisterEvent=false);

    void resume(const std::string &);
    void resume(Core::HWContext &);

    void waitDone(const std::string &, double timeout = 0.0);
    void waitDone(Core::HWContext &, double timeout = 0.0, bool disableUnregisterEvent=false);

    void stop(const std::string &);
    void stop(Core::HWContext &);

    void setFlag(unsigned int, const std::string &);
    void setFlag(unsigned int, Core::HWContext &);

    void clearFlag(unsigned int, const std::string &);
    void clearFlag(unsigned int, Core::HWContext &);

  private:
    static GX1DiagPatternLoader *_instance;
    // The following Variable is a static bool to prevent from unregistering the events. This will be used when running in user programs (IE: UsrCal/FixtureCal)
    static bool _g_disableUnregisterEvent; 
    bool _kapPresent;
    bool _patLoaded;

    void registerEventFolder();
    void unregisterEventFolder();

    GX1DiagPatPsr::GX1DiagPatLoader &parser;
    //    Cosmos::CapArea::Pointer cap;
    // Singleton constructor is private.
    GX1DiagPatternLoader();
    // Disallow copies of any kind.
    GX1DiagPatternLoader(GX1DiagPatternLoader const &);
    GX1DiagPatternLoader &operator=(GX1DiagPatternLoader const &);
  };
}
