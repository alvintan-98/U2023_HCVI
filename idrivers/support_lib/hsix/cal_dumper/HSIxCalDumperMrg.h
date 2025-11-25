#pragma once
/*************************************************************************\
* (c) Copyright 2018-2019, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include <map>
#include <vector>
#include "testerbus/resource/Resource.h"
#include "HSIxCalDumper.h"

namespace LTXC {
  class HSIxCalDumperMrg
  {
  private:
    const Core::Resource rsrc;

  public:
    static HSIxCalDumperMrg *getInstance(void);
    void dump(); //dump for all channels
    void dump(Core::HWContext& hwc); // dump for the specified rsrc
    // slotId is a 0 based number
    void dump(int slotId); // dump for the specifed slot
    // slotId is a 0 based number and chanNum is a 1 based number
    void dump(int slotId, int chanNum); // dump for the specified slot and channel

  private:
    // Key is instrument adc index number
    typedef std::map<int, Helios::HSIxCalDumper *> CalDumperAdcMap;

    // Key is instrument slot number
    typedef std::map<int, CalDumperAdcMap> CalDumperSlotMap;
    CalDumperSlotMap calDumperSlotMap;

    static HSIxCalDumperMrg *instance;
    // Singleton constructor is private.
    HSIxCalDumperMrg(const Core::Resource & rsrc);
    void initialize();


    HSIxCalDumperMrg(HSIxCalDumperMrg const &);
    HSIxCalDumperMrg &operator=(HSIxCalDumperMrg const &);
    ~HSIxCalDumperMrg();
  };
}
