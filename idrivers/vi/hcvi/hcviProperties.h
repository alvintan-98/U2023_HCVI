#pragma once
/*************************************************************************\
* (c) Copyright 2025-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.  All Rights Reserved.               *
\*************************************************************************/
#include "dev/UnisonDriver.h"
#include "dev/UTLLevelsDriverSupport.h"
#include "config/phx_hcvi/HCVIGlobals.h"
#include "templates/Traits.h"
#include "testerbus/resource/SitelessHwResource.h"
#include "vi/support/hcvi/idriver/hcviChannelSupport.h"

//#define DO_FULL_PROFILER   // uncomment this line to do profiling deeper than the top level of a property
#ifdef DO_FULL_PROFILER
#define DO_PROFILE(text)  text
#else
#define DO_PROFILE(text)
#endif

namespace LTXC {
  namespace PHX_HCVI {
    // declaration list in order of API doc
    using HCVI_PR_CONFIG_MODE  = UTL_PROPERTY_ENUM_MUX_PM1D<VI_CONFIG_MODE>;
    class HCVI_PR_CONNECT_SETUP;
    class HCVI_PR_REMOTE_SENSE_MODE;
    using HCVI_PR_HS_CONNECT_MODE = UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_MODE>;
    using HCVI_PR_LS_CONNECT_MODE = UTL_PROPERTY_ENUM_MUX_PM1D<VI_CONNECT_MODE>;
    using HCVI_PR_CONNECT_PATH    = UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_PATH>;
    using HCVI_PR_GATE_MODE       = UTL_PROPERTY_ENUM_MUX_PM1D<VI_GATE_MODE>;
    class HCVI_PR_GATE_STATE;
    class HCVI_PR_ABUS_CONNECT_SETUP;
    class HCVI_PR_TRIGGER_CONNECT;
    using HCVI_PR_FORCE_TYPE = UTL_PROPERTY_ENUM_MUX_PM1D<VI_FORCE_TYPE>;
    class HCVI_PR_FORCEV_SETUP;
    class HCVI_PR_FORCEI_SETUP;
    class HCVI_PR_PREPARE_MEASURE_VRANGE;
    class HCVI_PR_AMMETER_COMPENSATION;
    class HCVI_PR_BANDWIDTH_FREQUENCY;
    class HCVI_PR_DEFAULT_BANDWIDTH;
    class HCVI_PR_WAVEFORM_DELETE;
    class HCVI_PR_WAVEFORM_PREPARE;
    class HCVI_PR_WAVEFORM_RANGE;
    class HCVI_PR_RAILSV_SETUP;
    class HCVI_PR_CONFIG_SETUP;
    using HCVI_PR_CONFIG_MODE = UTL_PROPERTY_ENUM_MUX_PM1D<VI_CONFIG_MODE>;
    using HCVI_PR_RAILS_MODE = UTL_PROPERTY_ENUM_MUX_PM1D<VI_RAILS_MODE>;
    class HCVI_PR_MEASURE_SETUP;
    class HCVI_PR_TIMEOUT;
    using HCVI_PR_SWITCH_MODE = UTL_PROPERTY_ENUM_PM1D<VI_SWITCH_MODE>;
    // TODO: ConnectMS could be used for Hex sense
    // using HCVI_PR_MS_CONNECT_MODE = UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_MS_MODE>;
    // class HCVI_PR_MS_CONNECT;

    // cannot apply to Xxx_S because Xxx_S::TFund does not exist
    template<typename TBase>
    class HCVI_PR_NUM_PM1D : public TBase
    {
    protected:
      static constexpr UTL::SV_CONFIG TConfig = UTL::SV_ARRAY_M1D;
      typedef typename TBase::TFund TFund;
      typedef typename sv_traits::types<TBase::ITER_SVTYPE, TConfig>::external_type TValue;

    public:
      // ctor for _PM1D
      HCVI_PR_NUM_PM1D(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcPerBucket, TFund mini, TFund maxi, TFund init) :
        TBase(propertyId, usageFlags, maxRsrcPerBucket, init),
        _min(mini), _max(maxi),
        prConfigMin(nullptr),
        prConfigMax(nullptr) {
      }

      // ctor for _MUX_PM1D
      HCVI_PR_NUM_PM1D(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcPerBucket, unsigned maxMuxPath, TFund mini, TFund maxi, TFund init) :
        TBase(propertyId, usageFlags, maxRsrcPerBucket, init, maxMuxPath),
        _min(mini), _max(maxi),
        prConfigMin(nullptr),
        prConfigMax(nullptr) {
      }
      virtual ~HCVI_PR_NUM_PM1D() {}

      // cannot be called with prConfig!=0
      // NOTE: a hack for this NC constraints to get back the original constraints per channel
      void GetConstraints(TFund &mini, TFund &maxi) const override {
        mini = _min; maxi = _max;
      }

      void GetConstraintsByInstance(const int instance, TFund &mini, TFund &maxi) const{
        //This class only implmenets the code for FloatM1D type.
        if constexpr (std::is_same<TValue, FloatM1D>::value) {
          if (prConfigMax)
            maxi = prConfigMax->GetCache(instance);
          if (prConfigMin)
            mini = prConfigMin->GetCache(instance);
        }
        //Since no implementation for non-FloatM1D type, calling the base version for other types.
        else {
          GetConstraints(mini, maxi);
        }
      }

      void GetConstraints(utl_IPinML const &pins, TValue &mini, TValue &maxi) const override {
        //This class only implmenets the code for FloatM1D type.
        if constexpr (std::is_same<TValue, FloatM1D>::value) {
          if (prConfigMax)
            const_cast<UTL_PROPERTY_FLOAT_MUX_PM1D*>(prConfigMax)->Get(pins, maxi);
          if (prConfigMin)
            const_cast<UTL_PROPERTY_FLOAT_MUX_PM1D*>(prConfigMin)->Get(pins, mini);
        }
        //Since no implementation for non-FloatM1D type, calling the base version for other types.
        else {
          TBase::GetConstraints(pins, mini, maxi);
        }
      }

      // it’s needed for extended validation of pintype constraints (vrange, MIrange, cload)
      void GetConstraints(int hwType, TFund &mini, TFund &maxi) const override {
        mini = _min * NUM_CHANNELS_PER_BOARD_HCVI;
        maxi = _max * NUM_CHANNELS_PER_BOARD_HCVI;
      }

      // prConfig is valid only for FLOAT_MUX_PM1D with UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS
      void setProperties(UTL_PROPERTY_FLOAT_MUX_PM1D const *const lprConfigMin, UTL_PROPERTY_FLOAT_MUX_PM1D const *const lprConfigMax) {
        prConfigMax = lprConfigMax;
        prConfigMin = lprConfigMin;
      }

      void GetMinConstraints(TFund &mini) const {
        mini = _min;
      }

      void GetMaxConstraints(TFund &maxi) const {
        maxi = _max;
      }

    protected:
      TFund _min, _max;
    private:
      UTL_PROPERTY_FLOAT_MUX_PM1D const *prConfigMax;
      UTL_PROPERTY_FLOAT_MUX_PM1D const *prConfigMin;
    };

    typedef HCVI_PR_NUM_PM1D<UTL_PROPERTY_FLOAT_PM1D> HCVI_PR_FLOAT_PM1D;
    typedef HCVI_PR_NUM_PM1D<UTL_PROPERTY_FLOAT_MUX_PM1D> HCVI_PR_FLOAT_MUX_PM1D;
    typedef HCVI_PR_NUM_PM1D<UTL_PROPERTY_UNSIGNED_MUX_PM1D> HCVI_PR_UNSIGNED_MUX_PM1D;

    // only used for force/measure vrange/irange
    class HCVI_PR_RANGE_FLOAT_MUX_PM1D : public HCVI_PR_FLOAT_MUX_PM1D
    {
    public:
      // ctor for _MUX_PM1D
      HCVI_PR_RANGE_FLOAT_MUX_PM1D(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcPerBucket, unsigned maxMuxPath, double mini, double maxi, double init, bool isCurrent = false) :
        HCVI_PR_FLOAT_MUX_PM1D(propertyId, usageFlags, maxRsrcPerBucket, maxMuxPath, mini, maxi, init),
        _isCurrent(isCurrent) {}

      virtual ~HCVI_PR_RANGE_FLOAT_MUX_PM1D() {}

      void GetConstraints(utl_IPinML const &pins, FloatM1D &mini, FloatM1D &maxi) const override {
        if (_isCurrent && !ChannelGangMgr::getReference().isNotGangedAtAll()) {
          utl_IPinMLIter pinItr;
          utl_IRWFloatM1DIter minItr(mini, pinItr);
          utl_IRWFloatM1DIter maxItr(maxi, pinItr);
          for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
            const int gangFactor = ChannelGangMgr::getReference().getGangMultiplier(pinItr->GetTesterBusResourceItem());
            *minItr = _min * gangFactor;
            *maxItr = _max * gangFactor;
          }
        }
        else {
          mini = _min;
          maxi = _max;
        }
      }

      void GetConstraints(int hwType, double &mini, double &maxi) const override {
        if (_isCurrent) {
          mini = _min * NUM_CHANNELS_PER_BOARD_HCVI;
          maxi = _max * NUM_CHANNELS_PER_BOARD_HCVI;
        }
        else
          HCVI_PR_FLOAT_MUX_PM1D::GetConstraints(mini, maxi);
      }

    private:
      bool _isCurrent;
    };

    //-------------------------------------------------------------------------------
    // Initialize
    class HCVI_PR_INITIALIZE : public UTL_PROPERTY_INT_PINML
    {
    public:
      HCVI_PR_INITIALIZE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description);
      void Write(const utl_IPinML& pins, const int& value) override;
      void setProperties(UTL_PROPERTY_FLOAT_MUX_PM1D *lprConfigVmax, UTL_PROPERTY_FLOAT_MUX_PM1D *lprConfigVmin, UTL_PROPERTY_FLOAT_MUX_PM1D *lprConfigImax, UTL_PROPERTY_FLOAT_MUX_PM1D *lprConfigImin, HCVI_PR_CONFIG_MODE *lprConfigMode, HCVI_PR_CONNECT_SETUP *lprConnectSetup, HCVI_PR_GATE_STATE *lprGateState, HCVI_PR_FORCEV_SETUP *lprForceVSetup, HCVI_PR_FORCEI_SETUP *lprForceISetup, HCVI_PR_RAILSV_SETUP *lprRailsVSetup, HCVI_PR_MEASURE_SETUP *lprMeasureSetup, HCVI_PR_AMMETER_COMPENSATION *lprAmmeterCompensation, HCVI_PR_BANDWIDTH_FREQUENCY *lprBandwidthFrequency, HCVI_PR_TRIGGER_CONNECT *lprTriggerConnect, HCVI_PR_WAVEFORM_DELETE *lprWfDelete, HCVI_PR_WAVEFORM_PREPARE *lprWfPrepare, HCVI_PR_REMOTE_SENSE_MODE *lprRemoteSenseMode, HCVI_PR_FLOAT_MUX_PM1D *lprConfigVChannelLimit, HCVI_PR_FLOAT_MUX_PM1D *lprConfigIChannelLimit);

    private:
      UTL_PROPERTY_FLOAT_MUX_PM1D *prConfigVmax;
      UTL_PROPERTY_FLOAT_MUX_PM1D *prConfigVmin;
      UTL_PROPERTY_FLOAT_MUX_PM1D *prConfigImax;
      UTL_PROPERTY_FLOAT_MUX_PM1D *prConfigImin;
      HCVI_PR_CONFIG_MODE *prConfigMode;
      HCVI_PR_CONNECT_SETUP *prConnectSetup;
      HCVI_PR_GATE_STATE *prGateState;
      HCVI_PR_FORCEV_SETUP *prForceVSetup;
      HCVI_PR_FORCEI_SETUP *prForceISetup;
      HCVI_PR_RAILSV_SETUP *prRailsVSetup;
      HCVI_PR_MEASURE_SETUP *prMeasureSetup;
      HCVI_PR_AMMETER_COMPENSATION *prAmmeterCompensation;
      HCVI_PR_BANDWIDTH_FREQUENCY *prBandwidthFrequency;
      HCVI_PR_TRIGGER_CONNECT *prTriggerConnect;
      HCVI_PR_WAVEFORM_DELETE *prWfDelete;
      HCVI_PR_WAVEFORM_PREPARE *prWfPrepare;
      HCVI_PR_REMOTE_SENSE_MODE *prRemoteSenseMode;
      HCVI_PR_FLOAT_MUX_PM1D *prConfigVChannelLimit;
      HCVI_PR_FLOAT_MUX_PM1D *prConfigIChannelLimit;
    };

    //-------------------------------------------------------------------------------
    // Config

    //-------------------------------------------------------------------------------
    // Connect
    class HCVI_PR_CONNECT_SETUP : public UTL_PROPERTY_STRUCT_PINML
    {
    public:
      HCVI_PR_CONNECT_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description, int maxResources);
      bool Validate(utl_IPinML const &pins, const UTL_GENERIC_STRUCT& value) const override;
      void Write(utl_IPinML const &pins, const UTL_GENERIC_STRUCT& value) override;

      void setProperties(UTL_PROPERTY_MANAGER const *lprMgr, UTL_DELAY_MANAGER *ldelayMgr, HCVI_PR_HS_CONNECT_MODE *lprHSConnectMode, HCVI_PR_LS_CONNECT_MODE *lprLSConnectMode, HCVI_PR_CONNECT_PATH *lprConnectPath, HCVI_PR_GATE_STATE *lprGateState, HCVI_PR_RAILS_MODE *lprRailsMode, HCVI_PR_FORCE_TYPE *lprForceType, HCVI_PR_FLOAT_MUX_PM1D *lprForceI, HCVI_PR_REMOTE_SENSE_MODE *lprRemoteSenseMode, HCVI_PR_FLOAT_MUX_PM1D *lprForceIRange, HCVI_PR_FLOAT_MUX_PM1D *lprClampVMin, HCVI_PR_FLOAT_MUX_PM1D *lprClampVMax, HCVI_PR_FLOAT_MUX_PM1D *lprMeasureVRange);
      void updateConnectSettlingDelay(CONNECT_STATE state, VI_CONNECT_MODE mode, bool isGndRelayUpdate, double &settlingTime);
      // returns settling delay us for relay connect
      double connectRelays(bool openGnd, const Core::Resource &localRsrc, const Core::Resource vmRsrc[], const Core::Resource remoteRsrc[]);
      void init(Core::HWContext &hwc, std::vector<int> &updateInstances);
      void loadboardErrorHandle(int instance);
      bool isPortABConnected(int instance) const;
      bool isAllPortsDisconnected(int instance) const;

    private:
      UTL_PROPERTY_MANAGER const *prMgr;
      UTL_DELAY_MANAGER *delayMgr;
      HCVI_PR_HS_CONNECT_MODE *prHSConnectMode;
      HCVI_PR_LS_CONNECT_MODE *prLSConnectMode;
      HCVI_PR_CONNECT_PATH *prConnectPath;
      HCVI_PR_GATE_STATE *prGateState;
      HCVI_PR_RAILS_MODE *prRailsMode;
      HCVI_PR_FORCE_TYPE *prForceType;
      HCVI_PR_FLOAT_MUX_PM1D *prForceI;
      HCVI_PR_REMOTE_SENSE_MODE *prRemoteSenseMode;
      HCVI_PR_FLOAT_MUX_PM1D *prForceIRange;
      HCVI_PR_FLOAT_MUX_PM1D *prClampVMin;
      HCVI_PR_FLOAT_MUX_PM1D *prClampVMax;
      HCVI_PR_FLOAT_MUX_PM1D *prMeasureVRange;
      std::vector<unsigned int> regRLYCacheVals;
    };

    class HCVI_PR_REMOTE_SENSE_MODE : public UTL_PROPERTY_ENUM_PM1D<VI_REMOTE_SENSE_MODE>
    {
    public:
      HCVI_PR_REMOTE_SENSE_MODE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description, int numRsrcPerBucket, VI_REMOTE_SENSE_MODE initVal, const UTL_PROPERTY_PINBASE_INDEXER &idxer, const std::vector<VI_REMOTE_SENSE_MODE> &constraints);

      void InitializeCache(const int instance) override;
      void SetCache(int instance, const int value) override;
      void SetCache(const utl_IPinML& pins, const VIRemoteSenseModeM1D& value) override;
      VI_REMOTE_SENSE_MODE GetCache(int instance) const override;
      void Get(const utl_IPinML& pins, VIRemoteSenseModeM1D& value) override;
      void setProperties(UTL_PROPERTY_MANAGER const *lprMgr);
      void init(std::vector<int> &updateInstances);

    private:
      UTL_PROPERTY_MANAGER const *prMgr;
      const int maxInstances;
    };

    class HCVI_PR_GATE_STATE : public UTL_PROPERTY_ENUM_MUX_PM1D<VI_GATE_STATE>
    {
    public:
      HCVI_PR_GATE_STATE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description, int numRsrcPerBucket, VI_GATE_STATE initVal, int numRsrcPerChannel, const std::vector<VI_GATE_STATE> &constraints);
      bool Validate(utl_IPinML const &pins, VIGateStateM1D const &value) const override;
      void Write(utl_IPinML const &pins, VIGateStateM1D const &value) override;

      void SetCache(int instance, const int value) override;
      void setProperties(UTL_PROPERTY_MANAGER const *lprMgr,
                         UTL_DELAY_MANAGER *ldelayMgr,
                         HCVI_PR_HS_CONNECT_MODE *lprHSConnectMode,
                         UTL_PROPERTY_ENUM_MUX_PM1D<VI_GATE_STATE> *lprevGateOffState,
                         HCVI_PR_CONNECT_SETUP *lprConnectSetup,
                         HCVI_PR_RAILS_MODE *lprRailsMode,
                         HCVI_PR_FORCE_TYPE *lprForceType,
                         HCVI_PR_FLOAT_MUX_PM1D *lprForceI,
                         HCVI_PR_FLOAT_MUX_PM1D *lprForceV,
                         HCVI_PR_FLOAT_MUX_PM1D *lprClampVMin,
                         HCVI_PR_FLOAT_MUX_PM1D *lprClampVMax,
                         HCVI_PR_FLOAT_MUX_PM1D *lprClampIMin,
                         HCVI_PR_FLOAT_MUX_PM1D *lprClampIMax,
                         HCVI_PR_FLOAT_MUX_PM1D *lprMeasureIRange,
                         HCVI_PR_FLOAT_MUX_PM1D *lprMeasureVRange,
                         HCVI_PR_BANDWIDTH_FREQUENCY *lprBandwidthFrequency);
      void connectGateOff(const Core::Resource &offRsrc, const Core::Resource &hizRsrc);
      void connectGateOn(const Core::Resource &onRsrc);
      void init(Core::HWContext &hwc, std::vector<int> &updateInstances);

    private:
      void calculateSettlingTime(const int instance, const int gangMultiplier, double &settlingTime);
      UTL_PROPERTY_MANAGER const *prMgr;
      UTL_DELAY_MANAGER *delayMgr;
      HCVI_PR_HS_CONNECT_MODE *prHSConnectMode;
      UTL_PROPERTY_ENUM_MUX_PM1D<VI_GATE_STATE> *prevGateOffState; // keep last user gate off value
      HCVI_PR_CONNECT_SETUP *prConnectSetup;
      HCVI_PR_RAILS_MODE *prRailsMode;
      HCVI_PR_FORCE_TYPE *prForceType;
      HCVI_PR_FLOAT_MUX_PM1D *prForceI;
      HCVI_PR_FLOAT_MUX_PM1D *prForceV;
      HCVI_PR_FLOAT_MUX_PM1D *prClampVMin;
      HCVI_PR_FLOAT_MUX_PM1D *prClampVMax;
      HCVI_PR_FLOAT_MUX_PM1D *prClampIMin;
      HCVI_PR_FLOAT_MUX_PM1D *prClampIMax;
      HCVI_PR_FLOAT_MUX_PM1D *prMeasureIRange;
      HCVI_PR_FLOAT_MUX_PM1D *prMeasureVRange;
      HCVI_PR_BANDWIDTH_FREQUENCY *prBandwidthFrequency;
    };

    //-------------------------------------------------------------------------------
    // Calibration Bus and Analog Bus
    class HCVI_PR_ABUS_CONNECT_QUERY : public UTL_PROPERTY_STRUCT_PINML
    {
    public:
      HCVI_PR_ABUS_CONNECT_QUERY(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags);
      void Read(utl_IPinML const &pins, UTL_GENERIC_STRUCT &value) override;

      void setProperties(UTL_PROPERTY_MANAGER const *lprMgr, HCVI_PR_ABUS_CONNECT_SETUP *lprAbusConnectSetup);

    private:
      UTL_PROPERTY_MANAGER const *prMgr;
      HCVI_PR_ABUS_CONNECT_SETUP *prAbusConnectSetup;
    };

    class HCVI_PR_ABUS_CONNECT_SETUP: public UTL_PROPERTY_STRUCT_PINML
    {
    public:
      HCVI_PR_ABUS_CONNECT_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags);
      void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) override;

      void setProperties(UTL_PROPERTY_MANAGER const *lprMgr, UTL_DELAY_MANAGER *ldelayMgr);
      void updateConnectSettlingDelay(CONNECT_STATE state, double &settlingTime);
      int getConnectedSlot() const { return connectCache.slot; }

    private:
      UTL_PROPERTY_MANAGER const *prMgr;
      UTL_DELAY_MANAGER *delayMgr;

      struct connCacheEntry {
        int slot = -1;
        Core::SitelessHwResource rsrc;
        int calbusMask = 0;
        int rlyMask = 0; // for HFC/LFC
        int hslsMask = 0; // for HSC/LSC
      };
      connCacheEntry connectCache;
    };

    //-------------------------------------------------------------------------------
    // Trigger
    using HCVI_PR_TRIGGER_STATUS = UTL_PROPERTY_ENUM_MUX_PM1D<CONNECT_STATE>;

    class HCVI_PR_TRIGGER_CONNECT : public UTL_PROPERTY_STRUCT_PINML
    {
    public:
      HCVI_PR_TRIGGER_CONNECT(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description);

      bool Validate(utl_IPinML const &pins, const UTL_GENERIC_STRUCT &value) const override;
      void Write(utl_IPinML const &pins, const UTL_GENERIC_STRUCT &value) override;

      void setProperties(HCVI_PR_TRIGGER_STATUS       *lprMeasureTriggerStatusStart,
                         HCVI_PR_TRIGGER_STATUS       *lprMeasureTriggerStatusStep,
                         UTL_PROPERTY_STRING_MUX_PM1D *lprMeasureTriggerSyncrefStart,
                         UTL_PROPERTY_STRING_MUX_PM1D *lprMeasureTriggerSyncrefStep,
                         UTL_PROPERTY_INT_MUX_PM1D    *lprMeasureTrigSyncrefLineStart,
                         UTL_PROPERTY_INT_MUX_PM1D    *lprMeasureTrigSyncrefLineStep,
                         HCVI_PR_TRIGGER_STATUS       *lprSourceTriggerStatusStart,
                         HCVI_PR_TRIGGER_STATUS       *lprSourceTriggerStatusStep,
                         UTL_PROPERTY_STRING_MUX_PM1D *lprSourceTriggerSyncrefStart,
                         UTL_PROPERTY_STRING_MUX_PM1D *lprSourceTriggerSyncrefStep,
                         UTL_PROPERTY_INT_MUX_PM1D    *lprSourceTrigSyncrefLineStart,
                         UTL_PROPERTY_INT_MUX_PM1D    *lprSourceTrigSyncrefLineStep);

      void disconnectMeasureTrigger(int instance, const VI_TRIGGER_TYPE type);
      void disconnectSourceTrigger(int instance, const VI_TRIGGER_TYPE type);

    private:
      HCVI_PR_TRIGGER_STATUS       *prMeasureTriggerStatusStart;
      HCVI_PR_TRIGGER_STATUS       *prMeasureTriggerStatusStep;
      UTL_PROPERTY_STRING_MUX_PM1D *prMeasureTriggerSyncrefStart;
      UTL_PROPERTY_STRING_MUX_PM1D *prMeasureTriggerSyncrefStep;
      UTL_PROPERTY_INT_MUX_PM1D    *prMeasureTrigSyncrefLineStart;
      UTL_PROPERTY_INT_MUX_PM1D    *prMeasureTrigSyncrefLineStep;
      HCVI_PR_TRIGGER_STATUS       *prSourceTriggerStatusStart;
      HCVI_PR_TRIGGER_STATUS       *prSourceTriggerStatusStep;
      UTL_PROPERTY_STRING_MUX_PM1D *prSourceTriggerSyncrefStart;
      UTL_PROPERTY_STRING_MUX_PM1D *prSourceTriggerSyncrefStep;
      UTL_PROPERTY_INT_MUX_PM1D    *prSourceTrigSyncrefLineStart;
      UTL_PROPERTY_INT_MUX_PM1D    *prSourceTrigSyncrefLineStep;

      mutable bool m_bHasDifferent;
    };

    //-------------------------------------------------------------------------------
    // Force

    class HCVI_PR_FORCEV_SETUP : public UTL_PROPERTY_STRUCT_PINML
    {
    public:
      HCVI_PR_FORCEV_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description);

      bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const override;
      void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) override;
      void setProperties(UTL_PROPERTY_MANAGER const *lprMgr, UTL_DELAY_MANAGER *ldelayMgr, HCVI_PR_FLOAT_MUX_PM1D *lprForceV, HCVI_PR_FLOAT_MUX_PM1D *lprForceVRange, HCVI_PR_FORCE_TYPE *lprForceType, HCVI_PR_FLOAT_MUX_PM1D *lprMeasureVRange, HCVI_PR_FLOAT_MUX_PM1D *lprMeasureIRange, HCVI_PR_FLOAT_MUX_PM1D *lprClampIMin, HCVI_PR_FLOAT_MUX_PM1D *lprClampIMax, HCVI_PR_GATE_STATE *lprGateState, HCVI_PR_CONFIG_MODE *lprConfigMode, HCVI_PR_BANDWIDTH_FREQUENCY *lprBandwidthFrequency, UTL_PROPERTY_BOOL_MUX_PM1D *lprRailsAutoEnabled, HCVI_PR_FLOAT_MUX_PM1D *lprVrailMin, HCVI_PR_FLOAT_MUX_PM1D *lprVrailMax, HCVI_PR_RAILS_MODE *lprRailsMode, HCVI_PR_RAILSV_SETUP *lprRailsVSetup, HCVI_PR_AMMETER_COMPENSATION *lprAmmeterCompensation, UTL_PROPERTY_FLOAT_MUX_PM1D *lprChannelForceV, UTL_PROPERTY_FLOAT_MUX_PM1D *lprPerChannelClampIMin, UTL_PROPERTY_FLOAT_MUX_PM1D *lprPerChannelClampIMax, UTL_PROPERTY_FLOAT_MUX_PM1D *lprPerChannelIRange, HCVI_PR_CONNECT_SETUP *lprConnectSetup, HCVI_PR_HS_CONNECT_MODE *lprHSConnectMode, HCVI_PR_FLOAT_MUX_PM1D *lprContinuousCurrentLimit);
      void setForceVWithIClamps(const utl_PinSRec& pinSRec, const double vforce, const double vrange, const double clampMin, const double clampMax, double &settlingTime, Core::Register &reg);
      void updateFwClampIwithNewMeasureIRange(const double newPromotedRangeMI, Core::Register& reg, const int instance);
      void init(Core::HWContext &hwc);

    private:
      void forceVSetup(const utl_PinSRec &pinRsrc, Core::Resource &expandedRsrc, const double vforce, const double vrange, const int gangMultiplier, Core::Register& reg) const;
      void clampISetup(const double rangeMI, const double clampMin, const double clampMax, const bool isRangeMIChanged, const bool isClampMinChanged, const bool isClampMaxChanged, Core::Register &reg, const int instance);
      UTL_PROPERTY_MANAGER const *prMgr;
      UTL_DELAY_MANAGER *delayMgr;
      HCVI_PR_FLOAT_MUX_PM1D *prForceV;
      HCVI_PR_FLOAT_MUX_PM1D *prForceVRange;
      HCVI_PR_FORCE_TYPE *prForceType;
      HCVI_PR_FLOAT_MUX_PM1D *prMeasureVRange;
      HCVI_PR_FLOAT_MUX_PM1D *prMeasureIRange;
      HCVI_PR_FLOAT_MUX_PM1D *prClampIMin;
      HCVI_PR_FLOAT_MUX_PM1D *prClampIMax;
      HCVI_PR_GATE_STATE *prGateState;
      HCVI_PR_CONFIG_MODE *prConfigMode;
      HCVI_PR_BANDWIDTH_FREQUENCY *prBandwidthFrequency;
      UTL_PROPERTY_BOOL_MUX_PM1D *prRailsAutoEnabled;
      HCVI_PR_FLOAT_MUX_PM1D *prVrailMin;
      HCVI_PR_FLOAT_MUX_PM1D *prVrailMax;
      HCVI_PR_RAILS_MODE *prRailsMode;
      HCVI_PR_RAILSV_SETUP *prRailsVSetup;
      HCVI_PR_AMMETER_COMPENSATION *prAmmeterCompensation;
      UTL_PROPERTY_FLOAT_MUX_PM1D *prChannelForceV; // TODO: need review
      UTL_PROPERTY_FLOAT_MUX_PM1D *prPerChannelClampIMin; // TODO: need review
      UTL_PROPERTY_FLOAT_MUX_PM1D *prPerChannelClampIMax; // TODO: need review
      UTL_PROPERTY_FLOAT_MUX_PM1D *prPerChannelIRange; // TODO: need review
      HCVI_PR_CONNECT_SETUP *prConnectSetup;
      HCVI_PR_HS_CONNECT_MODE *prHSConnectMode;
      HCVI_PR_FLOAT_MUX_PM1D *prContinuousCurrentLimit;
      double prevRangeMI; //Stores previous rangeMI to optimize clamp min and max register writes by updating only on value changes
    };

    class HCVI_PR_FORCEI_SETUP : public UTL_PROPERTY_STRUCT_PINML
    {
    public:
      HCVI_PR_FORCEI_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description);

      bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const override;
      void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) override;
      void setProperties(UTL_PROPERTY_MANAGER const *lprMgr,
                         HCVI_PR_CONFIG_MODE *lprConfigMode,
                         HCVI_PR_GATE_STATE *lprGateState,
                         HCVI_PR_HS_CONNECT_MODE *lprHSConnectMode,
                         HCVI_PR_FLOAT_MUX_PM1D *lprClampVMin,
                         HCVI_PR_FLOAT_MUX_PM1D *lprClampVMax,
                         HCVI_PR_FORCE_TYPE *lprForceType,
                         HCVI_PR_FLOAT_MUX_PM1D *lprForceI,
                         HCVI_PR_FLOAT_MUX_PM1D *lprForceIRange,
                         HCVI_PR_FLOAT_MUX_PM1D *lprMeasureVRange,
                         HCVI_PR_FLOAT_MUX_PM1D *lprVrailMin,
                         HCVI_PR_FLOAT_MUX_PM1D *lprVrailMax,
                         HCVI_PR_PREPARE_MEASURE_VRANGE *lprPrepareMeasureVrange,
                         HCVI_PR_FLOAT_MUX_PM1D *lprMeasureIRange,
                         UTL_PROPERTY_BOOL_MUX_PM1D *lprRailsAutoEnabled,
                         HCVI_PR_AMMETER_COMPENSATION *lprAmmeterCompensation,
                         UTL_PROPERTY_ENUM_MUX_PM1D<VI_MEASURE_TYPE> *lprMeasureType,
                         HCVI_PR_RAILSV_SETUP *lprRailsVSetup,
                         HCVI_PR_CONNECT_SETUP *lprConnectSetup,
                         HCVI_PR_RAILS_MODE *lprRailsMode,
                         UTL_PROPERTY_FLOAT_MUX_PM1D *lprPerChannelClampVMin,
                         UTL_PROPERTY_FLOAT_MUX_PM1D *lprPerChannelClampVMax);
      void init(Core::HWContext &hwc, std::vector<int> &updateInstances);

    private:
      UTL_PROPERTY_MANAGER const *prMgr;
      HCVI_PR_CONFIG_MODE *prConfigMode;
      HCVI_PR_GATE_STATE *prGateState;
      HCVI_PR_HS_CONNECT_MODE *prHSConnectMode;
      HCVI_PR_FLOAT_MUX_PM1D *prClampVMin;
      HCVI_PR_FLOAT_MUX_PM1D *prClampVMax;
      HCVI_PR_FORCE_TYPE *prForceType;
      HCVI_PR_FLOAT_MUX_PM1D *prForceI;
      HCVI_PR_FLOAT_MUX_PM1D *prForceIRange;
      HCVI_PR_FLOAT_MUX_PM1D *prMeasureVRange;
      HCVI_PR_FLOAT_MUX_PM1D *prVrailMin;
      HCVI_PR_FLOAT_MUX_PM1D *prVrailMax;
      HCVI_PR_PREPARE_MEASURE_VRANGE *prPrepareMeasureVrange;
      HCVI_PR_FLOAT_MUX_PM1D *prMeasureIRange;
      UTL_PROPERTY_BOOL_MUX_PM1D *prRailsAutoEnabled;
      HCVI_PR_AMMETER_COMPENSATION *prAmmeterCompensation;
      UTL_PROPERTY_ENUM_MUX_PM1D<VI_MEASURE_TYPE> *prMeasureType;
      HCVI_PR_RAILSV_SETUP *prRailsVSetup;
      HCVI_PR_CONNECT_SETUP *prConnectSetup;
      HCVI_PR_RAILS_MODE *prRailsMode;
      UTL_PROPERTY_FLOAT_MUX_PM1D *prPerChannelClampVMin;
      UTL_PROPERTY_FLOAT_MUX_PM1D *prPerChannelClampVMax;
    };

    class HCVI_PR_FORCE_CONTROL : public UTL_PROPERTY_STRUCT_PINML
    {
    public:
      HCVI_PR_FORCE_CONTROL(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags);
      void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) override;
    };

    //-------------------------------------------------------------------------------
    // Measure
    class HCVI_PR_MEASURE_INITIALIZE : public UTL_PROPERTY_INT_PINML
    {
    public:
      HCVI_PR_MEASURE_INITIALIZE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description);

      bool Validate(const utl_IPinML& pins, int const &value) const override;
      void Write(const utl_IPinML& pins, const int& value) override;
      void setProperties(UTL_PROPERTY_MANAGER const *lprMgr,
                         HCVI_PR_FLOAT_MUX_PM1D *lprForceVRange,
                         HCVI_PR_FLOAT_MUX_PM1D *lprForceIRange,
                         HCVI_PR_FLOAT_MUX_PM1D *lprMeasureVRange,
                         HCVI_PR_FLOAT_MUX_PM1D *lprMeasureIRange,
                         UTL_PROPERTY_FLOAT_MUX_PM1D *lprInvalidMeasureValue,
                         HCVI_PR_UNSIGNED_MUX_PM1D *lprMeasureSamples,
                         HCVI_PR_UNSIGNED_MUX_PM1D *lprMeasureSamplesAverageCount,
                         HCVI_PR_FLOAT_MUX_PM1D *lprMeasureDelay,
                         UTL_PROPERTY_ENUM_MUX_PM1D<VI_MEASURE_MODE> *lprMeasureMode,
                         UTL_PROPERTY_ENUM_MUX_PM1D<VI_ACCURACY_MODE> *lprAccuracy,
                         UTL_PROPERTY_ENUM_MUX_PM1D<VI_MEASURE_TYPE> *lprMeasureType,
                         UTL_PROPERTY_FLOAT_MUX_PM1D *lprLastMeasureVValue,
                         UTL_PROPERTY_FLOAT_MUX_PM1D *lprLastMeasureIValue,
                         HCVI_PR_HS_CONNECT_MODE *lprHSConnectMode);

    private:
      UTL_PROPERTY_MANAGER const *prMgr;
      HCVI_PR_FLOAT_MUX_PM1D *prForceVRange;
      HCVI_PR_FLOAT_MUX_PM1D *prForceIRange;
      HCVI_PR_FLOAT_MUX_PM1D *prMeasureVRange;
      HCVI_PR_FLOAT_MUX_PM1D *prMeasureIRange;
      UTL_PROPERTY_FLOAT_MUX_PM1D *prInvalidMeasureValue;
      HCVI_PR_UNSIGNED_MUX_PM1D *prMeasureSamples;
      HCVI_PR_UNSIGNED_MUX_PM1D *prMeasureSamplesAverageCount;
      HCVI_PR_FLOAT_MUX_PM1D *prMeasureDelay;
      UTL_PROPERTY_ENUM_MUX_PM1D<VI_MEASURE_MODE> *prMeasureMode;
      UTL_PROPERTY_ENUM_MUX_PM1D<VI_ACCURACY_MODE> *prAccuracy;
      UTL_PROPERTY_ENUM_MUX_PM1D<VI_MEASURE_TYPE> *prMeasureType;
      UTL_PROPERTY_FLOAT_MUX_PM1D *prLastMeasureVValue;
      UTL_PROPERTY_FLOAT_MUX_PM1D *prLastMeasureIValue;
      HCVI_PR_HS_CONNECT_MODE *prHSConnectMode;
    };

    class HCVI_PR_MEASURE_CLEAR : public UTL_PROPERTY_INT_PINML
    {
    public:
      HCVI_PR_MEASURE_CLEAR(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description);

      bool Validate(const utl_IPinML& pins, int const &value) const override;
      void Write(utl_IPinML const &pins, int const &value) override;
    };

    class HCVI_PR_READ_MEASURE_COUNT : public UTL_PROPERTY_UNSIGNED_MUX_PM1D
    {
    public:
      HCVI_PR_READ_MEASURE_COUNT(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description, int numRsrcPerBucket, int initVal, int numRsrcPerChannel);

      void Read(const utl_IPinML& pins, UnsignedM1D& value) override;
      bool ValidatePins(const utl_IPinML& pins) const;
    };

    class HCVI_PR_MEASURE_SETUP : public UTL_PROPERTY_STRUCT_PINML
    {
    public:
      HCVI_PR_MEASURE_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description);

      bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const override;
      void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) override;
      void init(Core::HWContext &hwc);
      void abortCapture(const utl_IPinML& userPins);

      void setProperties(UTL_PROPERTY_MANAGER const                   *lprMgr                        ,
                         HCVI_PR_FLOAT_MUX_PM1D                       *lprMeasureIRange              ,
                         HCVI_PR_FLOAT_MUX_PM1D                       *lprMeasureVRange              ,
                         UTL_PROPERTY_ENUM_MUX_PM1D<VI_ACCURACY_MODE> *lprAccuracy                   ,
                         HCVI_PR_FORCE_TYPE const                     *lprForceType                  ,
                         HCVI_PR_FLOAT_MUX_PM1D const                 *lprClampIMin                  ,
                         HCVI_PR_FLOAT_MUX_PM1D const                 *lprClampIMax                  ,
                         HCVI_PR_FLOAT_MUX_PM1D const                 *lprClampVMin                  ,
                         HCVI_PR_FLOAT_MUX_PM1D const                 *lprClampVMax                  ,
                         HCVI_PR_FLOAT_MUX_PM1D                       *lprForceIRange                ,
                         HCVI_PR_FORCEV_SETUP                         *lprForceVSetup                ,
                         UTL_PROPERTY_FLOAT_MUX_PM1D                  *lprInvalidMeasureValue        ,
                         UTL_PROPERTY_FLOAT_MUX_PM1D                  *lprLastMeasureVValue          ,
                         UTL_PROPERTY_FLOAT_MUX_PM1D                  *lprLastMeasureIValue          ,
                         HCVI_PR_UNSIGNED_MUX_PM1D                    *lprMeasureSamples             ,
                         HCVI_PR_UNSIGNED_MUX_PM1D                    *lprMeasureSamplesAverageCount ,
                         HCVI_PR_FLOAT_MUX_PM1D                       *lprMeasureDelay               ,
                         UTL_PROPERTY_ENUM_MUX_PM1D<VI_MEASURE_TYPE>  *lprMeasureType                ,
                         UTL_PROPERTY_ENUM_MUX_PM1D<VI_MEASURE_MODE>  *lprMeasureMode                ,
                         HCVI_PR_TRIGGER_STATUS const                 *lprMeasureTriggerStatusStart  ,
                         HCVI_PR_TRIGGER_STATUS const                 *lprMeasureTriggerStatusStep   ,
                         UTL_PROPERTY_INT_MUX_PM1D const              *lprMeasureTrigSyncrefLineStart,
                         UTL_PROPERTY_INT_MUX_PM1D const              *lprMeasureTrigSyncrefLineStep ,
                         HCVI_PR_CONNECT_SETUP const                  *lprConnectSetup               ,
                         HCVI_PR_RAILS_MODE const                     *lprRailsMode                  ,
                         HCVI_PR_GATE_STATE const                     *lprGateState                  ,
                         HCVI_PR_HS_CONNECT_MODE const                *lprHsConnectMode              );

    private:
      bool determineMeasureFactors(const Core::ResourceItem& measPinRsrcItem, const VI_MEASURE_MODE measMode, unsigned& samples, unsigned& avgCnt, double &measDelay, bool tryAccumOptim = true);

      //pointers to other properties
      UTL_PROPERTY_MANAGER const                   *prMgr                        ;
      HCVI_PR_FLOAT_MUX_PM1D                       *prMeasureIRange              ;
      HCVI_PR_FLOAT_MUX_PM1D                       *prMeasureVRange              ;
      UTL_PROPERTY_ENUM_MUX_PM1D<VI_ACCURACY_MODE> *prAccuracy                   ;
      HCVI_PR_FORCE_TYPE const                     *prForceType                  ;
      HCVI_PR_FLOAT_MUX_PM1D const                 *prClampIMin                  ;
      HCVI_PR_FLOAT_MUX_PM1D const                 *prClampIMax                  ;
      HCVI_PR_FLOAT_MUX_PM1D const                 *prClampVMin                  ;
      HCVI_PR_FLOAT_MUX_PM1D const                 *prClampVMax                  ;
      HCVI_PR_FLOAT_MUX_PM1D                       *prForceIRange                ;
      HCVI_PR_FORCEV_SETUP                         *prForceVSetup                ;
      UTL_PROPERTY_FLOAT_MUX_PM1D                  *prInvalidMeasureValue        ;
      UTL_PROPERTY_FLOAT_MUX_PM1D                  *prLastMeasureVValue          ;
      UTL_PROPERTY_FLOAT_MUX_PM1D                  *prLastMeasureIValue          ;
      HCVI_PR_UNSIGNED_MUX_PM1D                    *prMeasureSamples             ;
      HCVI_PR_UNSIGNED_MUX_PM1D                    *prMeasureSamplesAverageCount ;
      HCVI_PR_FLOAT_MUX_PM1D                       *prMeasureDelay               ;
      UTL_PROPERTY_ENUM_MUX_PM1D<VI_MEASURE_TYPE>  *prMeasureType                ;
      UTL_PROPERTY_ENUM_MUX_PM1D<VI_MEASURE_MODE>  *prMeasureMode                ;
      HCVI_PR_TRIGGER_STATUS const                 *prMeasureTriggerStatusStart  ;
      HCVI_PR_TRIGGER_STATUS const                 *prMeasureTriggerStatusStep   ;
      UTL_PROPERTY_INT_MUX_PM1D const              *prMeasureTrigSyncrefLineStart;
      UTL_PROPERTY_INT_MUX_PM1D const              *prMeasureTrigSyncrefLineStep ;
      HCVI_PR_CONNECT_SETUP const                  *prConnectSetup               ;
      HCVI_PR_RAILS_MODE const                     *prRailsMode                  ;
      HCVI_PR_GATE_STATE const                     *prGateState                  ;
      HCVI_PR_HS_CONNECT_MODE const                *prHsConnectMode              ;
    };

    class HCVI_PR_READ_MEASURE_AVERAGE: public UTL_PROPERTY_FLOAT_PM1D
    {
    public:
      HCVI_PR_READ_MEASURE_AVERAGE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description, int numRsrcPerBucket, int initVal);

      void Read(const utl_IPinML& pins, FloatM1D& value) override;
      bool ValidatePins(const utl_IPinML& pins) const;
    };

    class HCVI_PR_READ_MEASURE_SAMPLES : public UTL_PROPERTY_FLOAT_PM2D
    {
    public:
      HCVI_PR_READ_MEASURE_SAMPLES(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description);

      void Read(const utl_IPinML& pins, FloatM2D& value) override;
      bool ValidatePins(const utl_IPinML& pins) const;
    };

    //Local cache for HCVI_PR_PREPARE_MEASURE_VRANGE
    class HCVI_PR_MEASURE_VRANGE_SE_LOCAL : public HCVI_PR_FLOAT_MUX_PM1D
    {
    public:
      HCVI_PR_MEASURE_VRANGE_SE_LOCAL(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description, int maxRsrcPerBucket, unsigned numMuxPaths, double mini, double maxi, double init);

      bool Validate(const utl_IPinML& pins, const FloatM1D& value) const override;
      void setProperties(UTL_PROPERTY_MANAGER const *lprMgr);

    private:
      UTL_PROPERTY_MANAGER const *prMgr;
    };

    class HCVI_PR_PREPARE_MEASURE_VRANGE : public UTL_PROPERTY_STRUCT_PINML
    {
    public:
      HCVI_PR_PREPARE_MEASURE_VRANGE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description);

      bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const override;
      void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) override;
      void initializeCache(const utl_IPinML& pins) const;
      void setProperties(HCVI_PR_MEASURE_VRANGE_SE_LOCAL *lprMeasureVrangeSeLocal);
      double getCache(const int instance) const;
      double getInitValue() const;
      bool isRedundant(const int instance, const double val) const;
      void setCache(const int instance, const double val) const;

    private:
      HCVI_PR_MEASURE_VRANGE_SE_LOCAL *prMeasureVrangeSeLocal;
    };

    //-------------------------------------------------------------------------------
    // Ammeter & Load Compensation
    class HCVI_PR_AMMETER_COMPENSATION : public UTL_PROPERTY_BOOL_MUX_PM1D
    {
    public:
      HCVI_PR_AMMETER_COMPENSATION(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description, int numRsrcPerBucket, bool initVal, int numRsrcPerChannel);

      void setHwState(int instance, bool value);
      void setHwState(const utl_IPinML& pins, const BoolM1D& value);
      bool getHwState(int instance) const;

    private:
      //hwState synchronizes HW while the property cache stores the user specified value
      Cosmos::BitMask hwState; // stores the state of ammeter compensation for each instance
    };

    //-------------------------------------------------------------------------------
    // Bandwidth Frequency
    class HCVI_PR_BANDWIDTH_FREQUENCY : public HCVI_PR_FLOAT_MUX_PM1D
    {
    public:
      HCVI_PR_BANDWIDTH_FREQUENCY(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description, int numRsrcPerBucket, int numRsrcPerChannel, double minVal, double maxValI, double maxValV, double initVal);

      bool Validate(const utl_IPinML& pins, const FloatM1D& value) const override;
      void Write(const utl_IPinML& pins, const FloatM1D& value) override;

      void setProperties(UTL_PROPERTY_MANAGER const *lprMgr,
                         HCVI_PR_FORCE_TYPE *lprForceType);

      //Get all constraints for bandwidth frequency
      void GetAllConstraints(double& minVal, double& maxValI, double& maxValV) const;
      void GetMaxConstraintsV(double& maxValV) const;

    private:
      double minBandwidth; //similar between I and V
      double maxBandwidthI, maxBandwidthV; //max bandwidth for I and V
      UTL_PROPERTY_MANAGER const *prMgr;
      HCVI_PR_FORCE_TYPE *prForceType;
    };

    class HCVI_PR_DEFAULT_BANDWIDTH : public UTL_PROPERTY_INT_PINML
    {
    public:
      HCVI_PR_DEFAULT_BANDWIDTH(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description);

      bool Validate(const utl_IPinML& pins, const int& value) const override;
      void Write(const utl_IPinML& pins, const int& value) override;
      void setProperties(UTL_PROPERTY_MANAGER const *lprMgr, HCVI_PR_BANDWIDTH_FREQUENCY *lprBandwidthFrequency);

    private:
      UTL_PROPERTY_MANAGER const *prMgr;
      HCVI_PR_BANDWIDTH_FREQUENCY *prBandwidthFrequency;
    };

    //-------------------------------------------------------------------------------
    // Waveform
    class HCVI_PR_WAVEFORM_DELETE : public UTL_PROPERTY_STRUCT_PINML
    {
    public:
      HCVI_PR_WAVEFORM_DELETE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description);

      bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const override;
      void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) override;
      void setProperties(UTL_PROPERTY_MANAGER const *lprMgr);
      void abortSourcing(Core::HWContext &hwc);

    private:
      UTL_PROPERTY_MANAGER const *prMgr;
    };

    class HCVI_PR_WAVEFORM_SETUP_READ : public UTL_PROPERTY_STRUCT_PINML
    {
    public:
      HCVI_PR_WAVEFORM_SETUP_READ(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags);

      bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const override;
      void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) override;
      void setProperties(UTL_PROPERTY_MANAGER const *lprMgr, HCVI_PR_FLOAT_MUX_PM1D *lprWfSrate, HCVI_PR_WAVEFORM_RANGE *lprWfRange);

    private:
      UTL_PROPERTY_MANAGER const *prMgr;
      HCVI_PR_FLOAT_MUX_PM1D *prWfSrate;
      HCVI_PR_WAVEFORM_RANGE *prWfRange;
    };

    class HCVI_PR_WAVEFORM_LOAD : public UTL_PROPERTY_STRUCT_PINML
    {
    public:
      HCVI_PR_WAVEFORM_LOAD(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description);

      bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const override;
      void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) override;

      void setProperties(UTL_PROPERTY_MANAGER const *lprMgr,
                         HCVI_PR_FLOAT_MUX_PM1D *lprForceI,
                         HCVI_PR_FLOAT_MUX_PM1D *lprForceV,
                         HCVI_PR_FLOAT_MUX_PM1D *lprForceVRange,
                         HCVI_PR_FLOAT_MUX_PM1D *lprForceIRange,
                         HCVI_PR_UNSIGNED_MUX_PM1D *lprWfLoop,
                         HCVI_PR_UNSIGNED_MUX_PM1D *lprWfSpoint,
                         HCVI_PR_FLOAT_MUX_PM1D *lprWfSrate,
                         HCVI_PR_WAVEFORM_RANGE *lprWfRange);
    private:
      UTL_PROPERTY_MANAGER const *prMgr;
      HCVI_PR_FLOAT_MUX_PM1D *prForceI;
      HCVI_PR_FLOAT_MUX_PM1D *prForceV;
      HCVI_PR_FLOAT_MUX_PM1D *prForceVRange;
      HCVI_PR_FLOAT_MUX_PM1D *prForceIRange;
      HCVI_PR_UNSIGNED_MUX_PM1D *prWfLoop;
      HCVI_PR_UNSIGNED_MUX_PM1D *prWfSpoint;
      HCVI_PR_FLOAT_MUX_PM1D *prWfSrate;
      HCVI_PR_WAVEFORM_RANGE *prWfRange;
    };

    class HCVI_PR_WAVEFORM_PREPARE : public UTL_PROPERTY_INT_PINML
    {
    public:
      HCVI_PR_WAVEFORM_PREPARE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description);

      bool Validate(utl_IPinML const &pins, int const &value) const override;
      void Write(utl_IPinML const &pins, int const &value) override;
      void init(Core::HWContext &hwc, std::vector<int> &updateInstances);
      void setProperties(UTL_PROPERTY_MANAGER const *lprMgr,
                         HCVI_PR_FLOAT_MUX_PM1D const *lprForceIRange,
                         HCVI_PR_FLOAT_MUX_PM1D const *lprForceVRange,
                         HCVI_PR_FLOAT_MUX_PM1D const *lprMeasureVRange,
                         HCVI_PR_FORCE_TYPE const *lprForceType,
                         HCVI_PR_UNSIGNED_MUX_PM1D *lprWfLoop,
                         HCVI_PR_UNSIGNED_MUX_PM1D *lprWfSpoint,
                         HCVI_PR_FLOAT_MUX_PM1D *lprWfSrate,
                         HCVI_PR_WAVEFORM_RANGE *lprWfRange,
                         HCVI_PR_TRIGGER_STATUS const *lprSourceTriggerStatusStart,
                         HCVI_PR_TRIGGER_STATUS const *lprSourceTriggerStatusStep,
                         UTL_PROPERTY_STRING_MUX_PM1D const *lprSourceTriggerSyncrefStart,
                         UTL_PROPERTY_STRING_MUX_PM1D const *lprSourceTriggerSyncrefStep,
                         UTL_PROPERTY_INT_MUX_PM1D const *lprSourceTrigSyncrefLineStart,
                         UTL_PROPERTY_INT_MUX_PM1D const *lprSourceTrigSyncrefLineStep,
                         UTL_PROPERTY_ENUM_MUX_PM1D<VI_TRIGGER_TYPE> *lprPreparedSourceTriggerType,
                         UTL_PROPERTY_INT_MUX_PM1D *lprPreparedSourceTriggerSyncLine,
                         HCVI_PR_CONNECT_SETUP const *lprConnectSetup,
                         HCVI_PR_RAILS_MODE const *lprRailsMode,
                         UTL_PROPERTY_BOOL_MUX_PM1D const *lprRailsAutoEnabled,
                         HCVI_PR_FLOAT_MUX_PM1D const *lprVrailMin,
                         HCVI_PR_FLOAT_MUX_PM1D const *lprVrailMax,
                         HCVI_PR_FLOAT_MUX_PM1D const *lprRailsVBal,
                         HCVI_PR_FLOAT_MUX_PM1D const *lprRailsVPos,
                         HCVI_PR_FLOAT_MUX_PM1D const *lprRailsVNeg,
                         HCVI_PR_RAILSV_SETUP *lprRailsVSetup,
                         HCVI_PR_FLOAT_MUX_PM1D *lprWaveformVrailMin,
                         HCVI_PR_FLOAT_MUX_PM1D *lprWaveformVrailMax);

    private:
      mutable std::map<int, UTL_DSP_WAVEFORM*> instWFMap;
      mutable VIForceTypeS scalarPrepareWfForceType;
      mutable double scalarPrepareWfSampleRate;
      mutable double scalarPrepareWfRange;
      mutable double scalarPrepareWfStartLevel;
      mutable double scalarPrepareWfEndLevel;
      mutable double scalarPrepareWfStepSize;
      mutable double scalarPrepareWfAmplitude;
      mutable unsigned scalarPrepareWfLoopCnt;
      mutable unsigned scalarPrepareWfPoints;
      mutable unsigned scalarPrepareWfHwWFTypeVal;
      mutable bool scalarPrepareWfIsRangeSetByUser;
      mutable bool scalarExpandedSineWaveform;
      mutable bool isPrepareWaveformScalar;

      UTL_PROPERTY_MANAGER const *prMgr;
      HCVI_PR_FLOAT_MUX_PM1D const *prForceIRange;
      HCVI_PR_FLOAT_MUX_PM1D const *prForceVRange;
      HCVI_PR_FLOAT_MUX_PM1D const *prMeasureVRange;
      HCVI_PR_FORCE_TYPE const *prForceType;
      HCVI_PR_UNSIGNED_MUX_PM1D *prWfLoop;
      HCVI_PR_UNSIGNED_MUX_PM1D *prWfSpoint;
      HCVI_PR_FLOAT_MUX_PM1D *prWfSrate;
      HCVI_PR_WAVEFORM_RANGE *prWfRange;
      HCVI_PR_TRIGGER_STATUS const *prSourceTriggerStatusStart;
      HCVI_PR_TRIGGER_STATUS const *prSourceTriggerStatusStep;
      UTL_PROPERTY_STRING_MUX_PM1D const *prSourceTriggerSyncrefStart;
      UTL_PROPERTY_STRING_MUX_PM1D const *prSourceTriggerSyncrefStep;
      UTL_PROPERTY_INT_MUX_PM1D const *prSourceTrigSyncrefLineStart;
      UTL_PROPERTY_INT_MUX_PM1D const *prSourceTrigSyncrefLineStep;
      UTL_PROPERTY_ENUM_MUX_PM1D<VI_TRIGGER_TYPE> *prPreparedSourceTriggerType;
      UTL_PROPERTY_INT_MUX_PM1D *prPreparedSourceTriggerSyncLine;
      HCVI_PR_CONNECT_SETUP const *prConnectSetup;
      HCVI_PR_RAILS_MODE const *prRailsMode;
      UTL_PROPERTY_BOOL_MUX_PM1D const *prRailsAutoEnabled;
      HCVI_PR_FLOAT_MUX_PM1D const *prVrailMin;
      HCVI_PR_FLOAT_MUX_PM1D const *prVrailMax;
      HCVI_PR_FLOAT_MUX_PM1D const *prRailsVBal;
      HCVI_PR_FLOAT_MUX_PM1D const *prRailsVPos;
      HCVI_PR_FLOAT_MUX_PM1D const *prRailsVNeg;
      HCVI_PR_RAILSV_SETUP *prRailsVSetup;

      //local properties
      HCVI_PR_FLOAT_MUX_PM1D *prWaveformVrailMin;
      HCVI_PR_FLOAT_MUX_PM1D *prWaveformVrailMax;
    };

    class HCVI_PR_WAVEFORM_START : public UTL_PROPERTY_INT_PINML
    {
    public:
      HCVI_PR_WAVEFORM_START(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description);

      bool Validate(utl_IPinML const &pins, int const &value) const override;
      void Write(utl_IPinML const &pins, int const &value) override;
      void setProperties(UTL_PROPERTY_MANAGER const *lprMgr,
                         HCVI_PR_FORCE_TYPE const* lprForceType,
                         HCVI_PR_WAVEFORM_RANGE const *lprWfRange,
                         HCVI_PR_FLOAT_MUX_PM1D const *lprForceVRange,
                         HCVI_PR_FLOAT_MUX_PM1D const *lprForceIRange,
                         UTL_PROPERTY_ENUM_MUX_PM1D<VI_TRIGGER_TYPE> const *lprPreparedSourceTriggerType,
                         UTL_PROPERTY_INT_MUX_PM1D const *lprPreparedSourceSyncLine,
                         HCVI_PR_TRIGGER_STATUS const *lprSourceTriggerStatusStart,
                         HCVI_PR_TRIGGER_STATUS const *lprSourceTriggerStatusStep,
                         UTL_PROPERTY_INT_MUX_PM1D const *lprSourceTriggerSyncrefLineStart,
                         UTL_PROPERTY_INT_MUX_PM1D const *lprSourceTriggerSyncrefLineStep,
                         HCVI_PR_GATE_STATE const *lprGateState,
                         HCVI_PR_HS_CONNECT_MODE const *lprHSConnectMode,
                         HCVI_PR_FLOAT_MUX_PM1D *lprForceI,
                         HCVI_PR_FLOAT_MUX_PM1D *lprForceV,
                         HCVI_PR_FLOAT_MUX_PM1D const *lprVrailMin,
                         HCVI_PR_FLOAT_MUX_PM1D const *lprVrailMax,
                         HCVI_PR_FLOAT_MUX_PM1D const *lprWaveformVrailMin,
                         HCVI_PR_FLOAT_MUX_PM1D const *lprWaveformVrailMax);

    private:
      UTL_PROPERTY_MANAGER const *prMgr;
      HCVI_PR_FORCE_TYPE const* prForceType;
      HCVI_PR_WAVEFORM_RANGE const *prWfRange;
      HCVI_PR_FLOAT_MUX_PM1D const *prForceVRange;
      HCVI_PR_FLOAT_MUX_PM1D const *prForceIRange;
      UTL_PROPERTY_ENUM_MUX_PM1D<VI_TRIGGER_TYPE> const *prPreparedSourceTriggerType;
      UTL_PROPERTY_INT_MUX_PM1D const *prPreparedSourceSyncLine;
      HCVI_PR_TRIGGER_STATUS const *prSourceTriggerStatusStart;
      HCVI_PR_TRIGGER_STATUS const *prSourceTriggerStatusStep;
      UTL_PROPERTY_INT_MUX_PM1D const *prSourceTriggerSyncrefLineStart;
      UTL_PROPERTY_INT_MUX_PM1D const *prSourceTriggerSyncrefLineStep;
      HCVI_PR_GATE_STATE const *prGateState;
      HCVI_PR_HS_CONNECT_MODE const *prHSConnectMode;
      HCVI_PR_FLOAT_MUX_PM1D *prForceI;
      HCVI_PR_FLOAT_MUX_PM1D *prForceV;
      HCVI_PR_FLOAT_MUX_PM1D const *prVrailMin;
      HCVI_PR_FLOAT_MUX_PM1D const *prVrailMax;

      //local properties
      HCVI_PR_FLOAT_MUX_PM1D const *prWaveformVrailMin;
      HCVI_PR_FLOAT_MUX_PM1D const *prWaveformVrailMax;
    };

    class HCVI_PR_WAVEFORM_STOP : public UTL_PROPERTY_INT_PINML
    {
    public:
      HCVI_PR_WAVEFORM_STOP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description);

      void Write(utl_IPinML const &pins, int const &value) override;
    };

    class HCVI_PR_WAVEFORM_RANGE : public UTL_PROPERTY_FLOAT_MUX_PM1D
    {
    public:
      HCVI_PR_WAVEFORM_RANGE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description, int numRsrcPerBucket, unsigned numRsrcPerChannel, TFund vmin, TFund vmax, TFund vdef, TFund imin, TFund imax, TFund idef);

      virtual ~HCVI_PR_WAVEFORM_RANGE() {}

      double getInitValue(const VI_FORCE_TYPE wfForceType) const; // hides base class version
      void getConstraints(const VI_FORCE_TYPE wfForceType, double& minVal, double& maxVal) const;

    private:
      double vmin, vmax, vdef; // voltage constraints
      double imin, imax, idef; // current constraints
    };

    //-------------------------------------------------------------------------------
    // Miscellaneous Instructions
    class HCVI_PR_DUTY_CYCLE_CREDIT : public HCVI_PR_FLOAT_PM1D
    {
    public:
      HCVI_PR_DUTY_CYCLE_CREDIT(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description, int numRsrcPerBucket, double minVal, double maxVal, double initVal);

      void Read(utl_IPinML const &pins, FloatM1D &value) override;
    };

    class HCVI_PR_RAILSV_SETUP : public UTL_PROPERTY_STRUCT_PINML
    {
    public:
      HCVI_PR_RAILSV_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description);

      bool Validate(utl_IPinML const &pins, const UTL_GENERIC_STRUCT& value) const override;
      void Write(utl_IPinML const &pins, const UTL_GENERIC_STRUCT& value) override;
      void writePulseMode(const Core::Resource& expandedRsrc, bool isPulseMode);
      void setPowerRails(const Core::ResourceItem& masterItem, const double minRail, const double maxRail);
      void setProperties(UTL_PROPERTY_MANAGER const *lprMgr,
                         HCVI_PR_FLOAT_MUX_PM1D *lprVrailMin,
                         HCVI_PR_FLOAT_MUX_PM1D *lprVrailMax,
                         HCVI_PR_RAILS_MODE *lprRailsMode,
                         HCVI_PR_FORCE_TYPE *lprForceType,
                         HCVI_PR_FLOAT_MUX_PM1D *lprForceIRange,
                         HCVI_PR_GATE_STATE *lprGateState,
                         UTL_PROPERTY_ENUM_MUX_PM1D<VI_MEASURE_TYPE> *lprMeasureType,
                         HCVI_PR_FLOAT_MUX_PM1D const *lprRailsVBal,
                         HCVI_PR_FLOAT_MUX_PM1D const *lprRailsVPos,
                         HCVI_PR_FLOAT_MUX_PM1D const *lprRailsVNeg,
                         HCVI_PR_FLOAT_MUX_PM1D const *lprRailsVHighCurrent,
                         UTL_PROPERTY_BOOL_MUX_PM1D *lprRailsAutoEnabled,
                         HCVI_PR_CONFIG_MODE *lprConfigMode,
                         HCVI_PR_FLOAT_MUX_PM1D *lprForceV,
                         HCVI_PR_FLOAT_MUX_PM1D *lprForceI,
                         HCVI_PR_FLOAT_MUX_PM1D *lprClampIMin,
                         HCVI_PR_FLOAT_MUX_PM1D *lprClampIMax,
                         HCVI_PR_TIMEOUT *lprTimeout);
      void init(Core::HWContext &hwc, std::vector<int> &updateInstances);

      class GateOnOffHandler
      {
      public:
        GateOnOffHandler(HCVI_PR_RAILSV_SETUP& prRailsVSetup, Core::Register& reg, const Core::Resource& masterRsrc, const Core::Resource& expandedRsrc, VI_GATE_STATE gateState, VI_MEASURE_TYPE measType);
        ~GateOnOffHandler();

        bool isSettleDown();

      private:
        HCVI_PR_RAILSV_SETUP& prRailsVSetup;
        Core::Resource rsrc;
        Core::Register& reg;
        bool isDoGateOff;
        bool isDoSetMeasureType;
      };

    private:
      void programPowerRails(const Core::ResourceItem& masterItem, const int instance, const double minRail, const double maxRail, const VI_RAILS_MODE railsMode);
      unsigned railsDouble2reg(double dval);
      UTL_PROPERTY_MANAGER const *prMgr;
      HCVI_PR_RAILS_MODE *prRailsMode;
      HCVI_PR_FLOAT_MUX_PM1D *prVrailMin;
      HCVI_PR_FLOAT_MUX_PM1D *prVrailMax;
      HCVI_PR_FORCE_TYPE *prForceType;
      HCVI_PR_FLOAT_MUX_PM1D *prForceIRange;
      HCVI_PR_GATE_STATE *prGateState;
      UTL_PROPERTY_ENUM_MUX_PM1D<VI_MEASURE_TYPE> *prMeasureType;
      HCVI_PR_FLOAT_MUX_PM1D const *prRailsVBal;
      HCVI_PR_FLOAT_MUX_PM1D const *prRailsVPos;
      HCVI_PR_FLOAT_MUX_PM1D const *prRailsVNeg;
      HCVI_PR_FLOAT_MUX_PM1D const *prRailsVHighCurrent;
      UTL_PROPERTY_BOOL_MUX_PM1D *prRailsAutoEnabled;
      HCVI_PR_CONFIG_MODE const *prConfigMode;
      HCVI_PR_FLOAT_MUX_PM1D *prForceV;
      HCVI_PR_FLOAT_MUX_PM1D *prForceI;
      HCVI_PR_FLOAT_MUX_PM1D *prClampIMin;
      HCVI_PR_FLOAT_MUX_PM1D *prClampIMax;
      HCVI_PR_TIMEOUT *prTimeout;

      double const voltageShift; // It's the headroom of rails, it's used to calculate the rails register value.
      struct EnergyState {
        Cosmos::CpuTickTime time;
        double energy;
        EnergyState(): energy(0.0) {}
      };
      using EnergyStateList = std::vector<EnergyState>; // [channel pairs]=EnergyStates, size=4
      std::unordered_map<int, EnergyStateList> lastEnergyStates; // [Slot][channel pairs]=EnergyStates
    };

    class HCVI_PR_CONFIG_SETUP : public UTL_PROPERTY_STRUCT_PINML
    {
    public:
      HCVI_PR_CONFIG_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description);

      bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const override;
      void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) override;
      void Init(const Core::SitelessHwResource& allRsrc, const utl_IPinML& pins);
      void SetPinsIndependent(utl_IPinML const &pins);
      void setProperties(UTL_PROPERTY_MANAGER const *lprMgr,
                         UTL_PROPERTY_FLOAT_MUX_PM1D *lprConfigVmax,
                         UTL_PROPERTY_FLOAT_MUX_PM1D *lprConfigVmin,
                         UTL_PROPERTY_FLOAT_MUX_PM1D *lprConfigImax,
                         UTL_PROPERTY_FLOAT_MUX_PM1D *lprConfigImin,
                         HCVI_PR_CONFIG_MODE *lprConfigMode,
                         HCVI_PR_FLOAT_MUX_PM1D *lprConfigVChannelLimit,
                         HCVI_PR_FLOAT_MUX_PM1D *lprConfigIChannelLimit,
                         HCVI_PR_GATE_STATE const *lprGateState,
                         HCVI_PR_CONNECT_PATH const *lprConnectPath,
                         HCVI_PR_FLOAT_MUX_PM1D const *lprForceV,
                         HCVI_PR_FLOAT_MUX_PM1D const *lprForceI,
                         HCVI_PR_FLOAT_MUX_PM1D const *lprContinuousCurrentLimit,
                         HCVI_PR_RAILSV_SETUP *lprRailsVSetup,
                         HCVI_PR_RAILS_MODE *lprRailsMode
                         );
    private:
      unsigned calculateGangFactor(double maxI, double minI, double chanLimitI, bool isPulseMode, int &ret) const;
      UTL_PROPERTY_MANAGER const *prMgr;
      UTL_PROPERTY_FLOAT_MUX_PM1D *prConfigVmax;
      UTL_PROPERTY_FLOAT_MUX_PM1D *prConfigVmin;
      UTL_PROPERTY_FLOAT_MUX_PM1D *prConfigImax;
      UTL_PROPERTY_FLOAT_MUX_PM1D *prConfigImin;
      HCVI_PR_CONFIG_MODE *prConfigMode;
      HCVI_PR_FLOAT_MUX_PM1D *prConfigVChannelLimit;
      HCVI_PR_FLOAT_MUX_PM1D *prConfigIChannelLimit;
      HCVI_PR_GATE_STATE const *prGateState;
      HCVI_PR_CONNECT_PATH const *prConnectPath;
      HCVI_PR_FLOAT_MUX_PM1D const *prForceV;
      HCVI_PR_FLOAT_MUX_PM1D const *prForceI;
      HCVI_PR_FLOAT_MUX_PM1D const *prContinuousCurrentLimit;
      HCVI_PR_RAILSV_SETUP *prRailsVSetup;
      HCVI_PR_RAILS_MODE *prRailsMode;
    };

    class HCVI_PR_TIMEOUT: public UTL_PROPERTY_FLOAT_S
    {
    public:
      HCVI_PR_TIMEOUT(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description, double mini, double maxi, double init);

      void GetConstraints(double& mini, double& maxi) const { mini = _min; maxi = _max; }

    private:
      double _min, _max;
    };

    class HCVI_PR_WAIT : public UTL_PROPERTY_BOOL_PM1D
    {
    public:
      HCVI_PR_WAIT(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description, int numRsrcPerBucket, bool initVal);

      void Read(utl_IPinML const &pins, BoolM1D& value) override;
      void setProperties(UTL_PROPERTY_MANAGER const *lprMgr, HCVI_PR_TIMEOUT *lprTimeout);

    private:
      UTL_PROPERTY_MANAGER const *prMgr;
      HCVI_PR_TIMEOUT *prTimeout;

    };

    class HCVI_PR_WAIT_FOR_CHARGE : public UTL_PROPERTY_BOOL_PM1D
    {
    public:
      HCVI_PR_WAIT_FOR_CHARGE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description, int numRsrcPerBucket, bool initVal);

      void Read(utl_IPinML const &pins, BoolM1D& value) override;
      void setProperties(HCVI_PR_GATE_STATE *lprGateState);

    private:
      HCVI_PR_GATE_STATE *prGateState;
    };

    class HCVI_PR_MANAGE_ALARM : public UTL_PROPERTY_STRUCT_PINML
    {
    public:
      HCVI_PR_MANAGE_ALARM(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description);
      bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const override;
      void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) override;
      void Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT& value) override;
    };

    class HCVI_PR_ALARM_STATUS : public UTL_PROPERTY_STRUCT_PINML
    {
    public:
      HCVI_PR_ALARM_STATUS(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description);
      void Read(utl_IPinML const &pins, UTL_GENERIC_STRUCT& value) override;
    };

    //-------------------------------------------------------------------------------
    // PinType
    class HCVI_PIN_TYPE_INTERPRETER : public VI_PIN_TYPE_INTERPRETER
    {
    public:
      HCVI_PIN_TYPE_INTERPRETER(UTL_DRIVER *driver, int hwType);
      void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) override;
      void setProperties(UTL_PROPERTY_MANAGER const *lprMgr,
                         UTL_PROPERTY_FLOAT_MUX_PM1D *lprConfigVmin,
                         UTL_PROPERTY_FLOAT_MUX_PM1D *lprConfigVmax,
                         UTL_PROPERTY_FLOAT_MUX_PM1D *lprConfigImin,
                         UTL_PROPERTY_FLOAT_MUX_PM1D *lprConfigImax,
                         HCVI_PR_FLOAT_MUX_PM1D      *lprForceV,
                         HCVI_PR_FLOAT_MUX_PM1D      *lprForceI,
                         HCVI_PR_FLOAT_MUX_PM1D      *lprForceVRange,
                         HCVI_PR_FLOAT_MUX_PM1D      *lprForceIRange,
                         HCVI_PR_FLOAT_MUX_PM1D      *lprMeasureVRange,
                         HCVI_PR_FLOAT_MUX_PM1D      *lprMeasureIRange,
                         HCVI_PR_FLOAT_MUX_PM1D      *lprClampVMin,
                         HCVI_PR_FLOAT_MUX_PM1D      *lprClampVMax,
                         UTL_PROPERTY_FLOAT_MUX_PM1D *lprPerChannelClampIMin,
                         UTL_PROPERTY_FLOAT_MUX_PM1D *lprPerChannelClampIMax,
                         HCVI_PR_FLOAT_MUX_PM1D      *lprClampIMin,
                         HCVI_PR_FLOAT_MUX_PM1D      *lprClampIMax);

    private:
      class PinSharingInfo {
      public:
        using PinTypeConstraintArr = std::array<double, 4>; // [vMin, vMax, iMin, iMax]
        PinSharingInfo() : hasConstruct(false) {}
        // call reset() on HCVI_PIN_TYPE_INTERPRETER::Write() with DoReset
        // DoReset will do number of pinType of times, only needs to be executed once.
        void reset();
        // call construct() only when manipulating on the first pinType
        void construct(const UTLPinType& pinType);
        // check rsrcs from a single user pin
        void checkAndRecordIllegalSharingRsrcs(const Cosmos::BitMask &rsrcsMask, const StringS &pinName);
        // check rsrc appear in different pinTypes or not, if so, record it
        void checkAndRecordIllegalPinTypeRsrc(const int &rsrcNum, const PinTypeConstraintArr &arr);
        bool hasErrors() const { return !rsrcsSharingErrorMap.empty() ||  acrossPinTypeRsrcsMask.any(); }
        void reportAndClearError(const UTLPinType& pinType); // report both cross sites/pins and cross pinType errors once for a single pinType
        void recordProcessedRsrcsAndPinType(const Cosmos::BitMask &rsrcsMask, const PinTypeConstraintArr &arr);
        bool anyRsrcNeedToValidate() const { return fullAndPartialRsrcsMask.any(); }
        void setPropertyManager(UTL_PROPERTY_MANAGER const *lprMgr) { prMgr = lprMgr; }
      private:
        // specific resources appear on all sites, need to be checked if each site of single user pin use the same resource
        Cosmos::BitMask fullAndPartialRsrcsMask;
        // all processed rsrcs thus far for all processed pintypes
        Cosmos::BitMask processedRsrcsMask;
        // <rsrcNum, pinNameList>, used to report error for a single pinType (no need to be fast)
        std::map<int, std::vector<StringS>> rsrcsSharingErrorMap;
        // used to report rsrcs cross pinType errors
        Cosmos::BitMask acrossPinTypeRsrcsMask;
        // key: pinTypeArr[vMin, vMax, iMin, iMax], value: rsrcMask within the pinType
        std::map<PinTypeConstraintArr, Cosmos::BitMask> pinTypeRsrcsMap;
        bool hasConstruct;
        UTL_PROPERTY_MANAGER const *prMgr;
      };

      bool doReset;
      PinSharingInfo m_pinSharingInfo;

      UTL_PROPERTY_MANAGER const  *prMgr;
      UTL_PROPERTY_FLOAT_MUX_PM1D *prConfigVmin;
      UTL_PROPERTY_FLOAT_MUX_PM1D *prConfigVmax;
      UTL_PROPERTY_FLOAT_MUX_PM1D *prConfigImin;
      UTL_PROPERTY_FLOAT_MUX_PM1D *prConfigImax;
      HCVI_PR_FLOAT_MUX_PM1D      *prForceV;
      HCVI_PR_FLOAT_MUX_PM1D      *prForceI;
      HCVI_PR_FLOAT_MUX_PM1D      *prForceVRange;
      HCVI_PR_FLOAT_MUX_PM1D      *prForceIRange;
      HCVI_PR_FLOAT_MUX_PM1D      *prMeasureVRange;
      HCVI_PR_FLOAT_MUX_PM1D      *prMeasureIRange;
      HCVI_PR_FLOAT_MUX_PM1D      *prClampVMin;
      HCVI_PR_FLOAT_MUX_PM1D      *prClampVMax;
      UTL_PROPERTY_FLOAT_MUX_PM1D *prPerChannelClampIMin;
      UTL_PROPERTY_FLOAT_MUX_PM1D *prPerChannelClampIMax;
      HCVI_PR_FLOAT_MUX_PM1D      *prClampIMin;
      HCVI_PR_FLOAT_MUX_PM1D      *prClampIMax;
    };

    //-------------------------------------------------------------------------------
    // MCL Executive
    // This property executes MCLs created by the VI_PR_LVL_INTR property.
    // This method is inherit from /vobs/idrivers/common/UTLLevelsDriverSupport.cpp
    // It has customizations specifically for HCVI as below
    //    -handle levels similarly to using the long form of the Force command.
    //    -Some places where the levels field is empty HCVI will use the pins cache values.
    class HCVI_PR_MCL_EXECUTIVE : public VI_MCL_EXECUTIVE
    {
    public:
      HCVI_PR_MCL_EXECUTIVE(UTL_DRIVER *ldriver, int lhwType);
      void Write (const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value) override; // Executes VI Levels columns events.
      void setProperties(UTL_PROPERTY_MANAGER *lprMgr,
                          HCVI_PR_FLOAT_MUX_PM1D *lprClampIMin,
                          HCVI_PR_FLOAT_MUX_PM1D *lprClampIMax,
                          HCVI_PR_FLOAT_MUX_PM1D *lprClampVMin,
                          HCVI_PR_FLOAT_MUX_PM1D *lprClampVMax,
                          HCVI_PR_FORCEV_SETUP *lprForceVSetup,
                          HCVI_PR_FORCEI_SETUP *lprForceISetup,
                          HCVI_PR_PREPARE_MEASURE_VRANGE *lprPrepareMeasureVrange);

    private:
      UTL_DRIVER *driver;
      UTL_PROPERTY_MANAGER *prMgr;
      HCVI_PR_FLOAT_MUX_PM1D *prClampIMin;
      HCVI_PR_FLOAT_MUX_PM1D *prClampIMax;
      HCVI_PR_FLOAT_MUX_PM1D *prClampVMin;
      HCVI_PR_FLOAT_MUX_PM1D *prClampVMax;
      HCVI_PR_FORCEV_SETUP *prForceVSetup;
      HCVI_PR_FORCEI_SETUP *prForceISetup;
      HCVI_PR_PREPARE_MEASURE_VRANGE *prPrepareMeasureVrange;
    };
  } // namespace PHX_HCVI
} // namespace LTXC
