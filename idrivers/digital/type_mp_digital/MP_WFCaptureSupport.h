#pragma once
/*************************************************************************\
* (c) Copyright 2014-2014, Xcerra Corporation                             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Xcerra.  Unless otherwise agreed to in       *
*   writing by Xcerra, you have no license to use or exploit this         *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Xcerra.                 *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include <map>
#include <string>
#include <vector>
#include "testerbus/resource/Resource.h"

class UTLWFCapture;
class UTLDigitalSlice;

typedef void (*SimDataSetupCallback)(int slice, int iteration); 

namespace LTXC {
  namespace Core {
    class HWContext;
  }
  namespace MP {
    struct ParamPerSlice {
      friend std::ostream &operator<<(std::ostream &out, ParamPerSlice const &self);

      int cycleStart; // start cycles of current slice
      int startAddr; // start label cycles of current slice
      unsigned int cycleLength; // start cycle length to capture of current slice
      double period; // period per slice
      double resolution; // hw resolution bounded by period thus per slice
      unsigned int nIterations; // number of iterations per slice
      double duration; // capture duration
      double offset; // time offset of stream

      ParamPerSlice() :
        cycleStart(-1), startAddr(-1), cycleLength(0),
        period(0.0), resolution(0.0), nIterations(0), duration(0.0), offset(0.0) {
      }

      double getResolution(double resolution) const;
    };
    typedef std::map<int, ParamPerSlice> ParamPerSliceMap; // <sliceID, params>

    class MP_WFCPContext {
    public:
      ParamPerSliceMap paramPerSliceMap;

      MP_WFCPContext() {}
      ~MP_WFCPContext();

      void save(Core::HWContext &hwc);
      void restore();
      unsigned int getRXT0CMvalue(int resId) const;

      double getDuration(int slice) const { return paramPerSliceMap.at(slice).duration; }
      double getPeriod(int slice) const { return paramPerSliceMap.at(slice).period; }
      double getResolution(int slice) const { return paramPerSliceMap.at(slice).resolution; }

    private:
      typedef std::map<int, unsigned int> RXByResIdMap;
      RXByResIdMap storeRxCm; // <resID, RX_T0_CM Value>

      struct RegValByRsrc {
        Core::ResourceId const &resId;
        unsigned int regAdr;
        unsigned int regVal;
        RegValByRsrc(Core::ResourceId const &resId, unsigned int regAdr, unsigned int regVal) :
          resId(resId), regAdr(regAdr), regVal(regVal), refCount(0) {
        }

        void incRefCount() { ++refCount; }
        void destroy()     { if (--refCount <= 0) delete this; }

      private:
        int refCount;
        ~RegValByRsrc() {}
      };
      typedef Cosmos::ManagedObjectVector<RegValByRsrc> RegValByRsrcList;
      RegValByRsrcList store;
    };

    class MP_WFCPManager {
    public:
      friend std::ostream &operator<<(std::ostream &out, MP_WFCPManager const &self);

      static MP_WFCPManager *getInstance();
      ~MP_WFCPManager();

      MP_WFCPContext *getContext();
      void removeContext();
      void setupCompareLevels(Core::HWContext &hwc, double voh);
      void setupCompareLevelsByRatio(Core::HWContext &hwc, double ratio);
      void setupCapture(int slice, Core::HWContext &hwc, int startAddr, int startCycle, int cycleLength, double offset);
      void setupNextIteration(int slice, Core::HWContext &hwc, int iteration);
      void correctUISlip();

      typedef std::vector<std::pair<double, char> > TimeStateList; // <time offset, state>
      typedef std::map<int, TimeStateList> PgidTimeStatesMap;
      void getWaveSchemeData_Actual(int slice, Core::HWContext &hwc, int iteration, PgidTimeStatesMap &pgidTimeStates);

      unsigned int getNumIterations(UTLDigitalSlice const &slice, double resolution);
      void setSimDataCallbackFunction(SimDataSetupCallback callbackFunc);

    private:
      MP_WFCPContext *wfContext;
      SimDataSetupCallback simDataSetupCallback;

      MP_WFCPManager();
    };
  } // MP namespace
} // LTXC namespace
