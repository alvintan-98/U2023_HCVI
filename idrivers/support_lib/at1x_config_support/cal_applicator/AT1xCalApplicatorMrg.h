#pragma once
#include <map>
#include <vector>
#include "AT1xCalApplicator.h"

namespace LTXC {
  class AT1xCalApplicatorMrg
  {
  private:
    const Core::Resource rsrc;

  public:
    static AT1xCalApplicatorMrg *getInstance(void);
    void dump(int calTypeBits); // 1 for timingCal, 2 for dcCal, 3 for both
    void dump(Core::HWContext& hwc, int calTypeBits); // 1 for timingCal, 2 for dcCal, 3 for both
    // slotId is a 0 based number
    void dump(int slotId, int calTypeBits); // 1 for timingCal, 2 for dcCal, 3 for both
    // slotId is a 0 based number and chanNum is a 1 based number
    void dump(int slotId, int chanNum, int calTypeBits); // 1 for timingCal, 2 for dcCal, 3 for both

    void setFixtureCalValue(const Core::ResourceItem & rsrcItem, double value);
    void update(Core::HWContext& hwc);

    double getT_DUTdrv(const LTXC::Core::ResourceItem & rsrcItem, bool isDifferential);
    double getT_DUTrcv(const LTXC::Core::ResourceItem & rsrcItem, bool isDifferential);
    double getT_DUT2digP(const LTXC::Core::ResourceItem & rsrcItem);
    double getT_tmu2DUT(const LTXC::Core::ResourceItem & rsrcItem);
    double getT_tmu2TreP(const LTXC::Core::ResourceItem & rsrcItem);
    double getDCPathResistance(const LTXC::Core::ResourceItem & rsrcItem);
    double getDigitalPathResistance(const LTXC::Core::ResourceItem & rsrcItem);
        
  private:
    // Key is instrument segment number
    typedef std::map<int, AT1x::AT1xCalApplicator*> CalApplicatorSegMap;
    CalApplicatorSegMap calApplicatorSegMap;

    // Key is instrument slot number
    typedef std::map<int, CalApplicatorSegMap> CalApplicatorSlotMap;
    CalApplicatorSlotMap calApplicatorSlotMap;

    static AT1xCalApplicatorMrg *instance;
    // Singleton constructor is private.
    AT1xCalApplicatorMrg(const Core::Resource & rsrc);
    void initialize(Core::HWContext & hwc, const Core::Resource & rsrc);


    AT1xCalApplicatorMrg(AT1xCalApplicatorMrg const &);
    AT1xCalApplicatorMrg &operator=(AT1xCalApplicatorMrg const &);
  };
}
