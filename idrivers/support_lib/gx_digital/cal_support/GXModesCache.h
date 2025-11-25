#pragma once
#include <map>
#include <vector>
#include "GX1CalApplicator.h"

namespace LTXC {
  class GXModesCache
  {
    class ChangeMasks
    {
      Cosmos::BitMask _oldPowerModeMSB;
      Cosmos::BitMask _oldPowerModeLSB;
      Cosmos::BitMask _newPowerModeMSB;
      Cosmos::BitMask _newPowerModeLSB;
      Cosmos::BitMask _PowerModeChange;
      Cosmos::BitMask _PowerLevelsMSB;
      Cosmos::BitMask _PowerLevelsLSB;
      Cosmos::BitMask _LevelsChange;
    public:
      ChangeMasks(void) {};
      Cosmos::BitMask &oldPowerModeLSB(void) { return _oldPowerModeLSB; }
      Cosmos::BitMask &oldPowerModeMSB(void) { return _oldPowerModeMSB; }
      Cosmos::BitMask &newPowerModeLSB(void) { return _newPowerModeLSB; }
      Cosmos::BitMask &newPowerModeMSB(void) { return _newPowerModeMSB; }
      Cosmos::BitMask &PowerModeChange(void) { return _PowerModeChange; }
      Cosmos::BitMask &PowerLevelsMSB(void) { return _PowerLevelsMSB; }
      Cosmos::BitMask &PowerLevelsLSB(void) { return _PowerLevelsLSB; }
      Cosmos::BitMask &LevelsChange(void) { return _LevelsChange; }
    private:
      ChangeMasks(ChangeMasks const &);
      ChangeMasks &operator=(ChangeMasks const &);
    };

    const Core::Resource _rsrc;

  public:
    typedef std::vector<const Core::ResourceItem *> ConstResourceItemList;
    typedef std::pair<Cosmos::BitMask, Cosmos::BitMask> BitMaskPair;
    static GXModesCache *instance(void);
    void setPowerMode(const Core::Resource&, const GX::GX_PowerModes&);
    void setLevelsModeChange(const Core::Resource&, const GX::GX_PowerModes&);
    bool checkLevelsModeChangeOK(const Core::Resource&, ConstResourceItemList&);
    bool checkModeSetToAll(const Core::Resource&, const GX::GX_PowerModes& val) const;
    bool levelsModeOK(ConstResourceItemList&);
    bool checkLevelsModeOK(const Core::Resource&, ConstResourceItemList&);
    void resolveChanges(Core::HWContext&);
    void getPowerModeMask(Cosmos::BitMask& rsrcsMask);
    void getLevelsModeMask(Cosmos::BitMask& rsrcsMask);
    void getSetMasks(BitMaskPair& PowerMask, BitMaskPair& LevelsMask, bool setMask = false);
    void setLevelValue(const Core::Resource&,  PHX_GX1::GX1CalApplicator::GX1_CAL_VAL_TYPE, double value, bool updateCalApplicator = false);
    void setFixtureCalValue(const Core::ResourceItem&, double value);
    void DCV_Update(Core::HWContext&, enum LTXC::PHX_GX1::GX1CalApplicator::GX1_CAL_DCV_MODES, bool loadDefaults = false);
    void GenCalibrateTiming(Core::HWContext&, int);
    void ExecCalibrateTiming(Core::HWContext&, int);
    
  private:
    typedef std::map<int, PHX_GX1::GX1CalApplicator*> GX1CalApplicatorMap; // Key is instrument slot number
    typedef std::map<int, ChangeMasks*> ChangeMasksMap; // Key is instrument slot number
    static GXModesCache *_instance;
    // Singleton constructor is private.
    GXModesCache(const Core::Resource&);
    void initialize(Core::HWContext&, const Core::Resource&);
    GX1CalApplicatorMap _calApplicatorMap;
    ChangeMasksMap _ChangeMasksMap;
    GXModesCache(GXModesCache const &);
    GXModesCache &operator=(GXModesCache const &);
  };
}
