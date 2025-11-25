#pragma once
/*************************************************************************\
* (c) Copyright 2025-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#include "testerbus/resource/RsrcItemIter.h"

namespace LTXC {
  namespace PHX_HCVI {
    /*  output      input
        0           VI_1_A/VI_1_B/VI_1_AB
        1           VI_2_A/VI_2_B/VI_2_AB
        2           VI_3_A/VI_3_B/VI_3_AB
        3           VI_4_A/VI_4_B/VI_4_AB
    */
    inline int rsrcItem2RelativeChannel(const Core::ResourceItem &rsrcItem) {
      int relId(rsrcItem.getInstrRelativeId());
      //      (segId_0 or 1 << 1) + (if portAB then ... else ...)
      return ((relId & 0x8) >> 2) + ((relId & 0x4) ? (relId % 2) : ((relId & 0x7) >> 1)); // 0-based channel
    }
  }
}
