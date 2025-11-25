#pragma once
/****************************************************************************\
* (c) Copyright 2013-2013, LTX-Credence Corporation                          *
*   This computer program includes Confidential, Proprietary Information and *
*   is a trade secret of LTX-Credence. Unless otherwise agreed to in writing *
*   by LTX-Credence, you have no license to use or exploit this program, and *
*   all use, disclosure, and/or reproduction is prohibited unless authorized *
*   in writing by an officer of LTX-Credence. All Rights Reserved.           *
\****************************************************************************/
/*! @file
 *
 * Provide a port resource iterator and a singleton for accessing the port 
 * resource group map.
 *
 */

#include "testerbus/resource/GroupMapRsrcIter.h"

namespace LTXC {

  class PortRsrcIter : public Core::GroupMapRsrcIter
  {
  public:
    PortRsrcIter(Core::Resource const &rsrc);
    ~PortRsrcIter() {}

    int getInstrRelativeId() const;
  };

  class PortRsrcGroupManager {
  public:
    // Returns instance to access to RsrcGroupMap
    static PortRsrcGroupManager * instance();

    void addPortRsrcGroup(int pdx, Core::ResourceId const &portRsrcGroup);

  private:
    // Static instance of the PortRsrcGroup manager
    static PortRsrcGroupManager * _instance;

    PortRsrcGroupManager();
    ~PortRsrcGroupManager();
  };
}
