//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Scott Slocum
// Module: EVe_MultiCar.hxx
// Created: Jan 05, 1995
// Description:
// History:
//    04-08-97  RST  Added AutoProfiler.
//

#ifndef EVE_MULTICAR_HXX
#define EVE_MULTICAR_HXX

#include <etic/BaseEtic.hxx>

#include <Profiler/Region_Timer.hxx>

class EVe_MultiCar
  : public EVe_BaseEtic
{
  public:
    EVe_MultiCar(int32 resource, int32 instance, const ev_multi_float& values, int32 range,
		 const char *file, unsigned32 line, const ev_MinorId& minor_id);

    virtual void FormatBreakBefore(char *,int) const;
        
  private:
    int32 Resource;
    int32 Instance;
    ev_multi_float Values;
    int32 Range;
    ETIC_DECLARATIONS(EVe_MultiCar);
};


#endif
