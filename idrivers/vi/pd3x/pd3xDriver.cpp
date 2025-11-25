/*************************************************************************\
* (c) Copyright 2020-2020, Cohu Inc.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Cohu.  Unless otherwise agreed to in
*   writing by Cohu, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of Cohu.
*   All Rights Reserved.
\*************************************************************************/
///////////////////////////////////////////////////////
// VI driver for PD3x on Phoenix
///////////////////////////////////////////////////////

#ifndef FLT_MAX
#define FLT_MAX 1.7e+38             /* max value */
#endif

#ifndef MAXDOUBLE
#    define MAXDOUBLE FLT_MAX
#endif

//#define TIME_DEBUG
#ifdef TIME_DEBUG
#include "Profiler/Region_Timer.hxx"
#endif

// .h is intentionally a non self contained (see comment in .h)
// and requires prior necessary inclusions.
#include <UnisonDriver.h> // include this instead of UTLDriver.h for simplicity
#include "UTLConnectionManager.h"
#include "pd3xDriver.h"
#include <UTLDigitalSupport.h>
#include "dev/UTLLevelsDriverSupport.h"
#include "target_name.h"
#include "XDB/Phoenix/derived/registers/PHX_PD3x.h"
#include "testerbus/resource/InstrTypeRsrcIter.h"
#include "testerbus/manager/TesterBusIf.h"
#include "UTLDriverSupport.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiStatusPoolerSupport.h"
#include "support_lib/pd3x/cal_support/PD3xCalData.h" // PD3x Cal File Handler, aka Instrument CalData Facility
#include "testerbus/resource/SitelessHwResource.h"
#include "testerbus/resource/SiteHelper.h"
#include "testerbus/resource/InstrItemRsrcIter.h"
#include "support_lib/pd_digital/burst/PD_PatternExec.h"
#include "pd3xDeviceSetup.h"
#include "support_lib/pd_digital/pd_support/PDDigitalSupport.h"  // For class PD3x_PR_CONNECT_PATH, PD3x_PR_CONNECT_MODE

using namespace LTXC;
using namespace LTXC::PD3x;
using namespace LTXC::PHX_PD3x;
using namespace LTXC::PHX_PD3x::SEG1;
using namespace LTXC::PHX_PD3x::SEG1::PD3;
using LTXC::Cosmos::MicroSecDelay;

namespace {

    UTL_PROPERTY_MANAGER *propMgr(NULL);

    char const DRIVER_NAME[] = "pd3x";

    UTL_PROPERTY_PINBASE_INDEXER const &indexerDef(UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer());
    UTL_PROPERTY_PINBASE_INDEXER const *indexerSeg(&indexerDef);

    // PD3x is a plugin idriver. It is loaded by our instrument ConfigDriver.
    // This eliminates the "extern C get_<>_driver_instance() method.
    class PD3xFactory : public UTL_DRIVER_MANAGER::PluginFactory<PD3x_DRIVER> {
    public:
        PD3xFactory() : UTL_DRIVER_MANAGER::UTL_DRIVER_MANAGER::PluginFactory<PD3x_DRIVER>(DRIVER_NAME) {
        }
        ~PD3xFactory() {}
    };
    PD3xFactory myFac;  // Out load-time instantiator. Replaces the extern C get_driver interface.

    // ------------------------------------------------------------------------------
    // Pin/Cache indexer for the DiamondX PD3x instrument.
    // The default UTL_Resource has 320 instances per board but the measure engine caches
    // are per segment (or 4 instances per board)
    class PD3xPinIndexer : public UTL_PROPERTY_PINBASE_INDEXER {
        Core::InstrumentTypeInfo const &_typeInfo;
        Core::Resource _rsrcPd3x;
        int _numInstances; // Num Cache items are NumBoards * number of segments
    protected:
        virtual int _divider() const {
            return PHX_PD3x::MAX_RESOURCES_PER_SEGMENT;
        }
    public:
        PD3xPinIndexer(Core::InstrumentTypeInfo const &tInfo): _typeInfo(tInfo)
        {
            _rsrcPd3x = Core::Resource(UTL_PHX_HWTYPE_PD3x);
            _numInstances = 0;
            if (_rsrcPd3x.any())
                _numInstances += _rsrcPd3x.getInstrTypeInfo().getInstrumentList().size() * PHX_PD3x::NUM_SEGMENTS;
        }
        ~PD3xPinIndexer() {}

        int GetPinInstance(const utl_PinSRec &ps) const {
            return ps.GetInstance() / _divider();
        }

        int GetNumInstances(int) const {
            // Num Cache items are NumBoards * number of segments
            return _numInstances;
        }

    private: // Disallow copies of any kind;
        PD3xPinIndexer(const PD3xPinIndexer&);
        PD3xPinIndexer &operator=(const PD3xPinIndexer&);
    };

    // ********** Idriver Property helpers **********
    template<typename TBase, typename TValue>
    class PD3x_PR_NUM_PM1D : public TBase
    {
        typedef typename TBase::TFund TFund;
    public:
        PD3x_PR_NUM_PM1D(int propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels,
            TFund mini, TFund maxi, TFund init,
            UTL_PROPERTY_PINBASE_INDEXER const &idxer = UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer())
            : TBase(propertyId, usageFlags, maxChannels, init, idxer), _min(mini), _max(maxi) {}

        void GetConstraints(TFund &mini, TFund &maxi) const {
            mini = _min; maxi = _max;
        }
        virtual void Write(utl_IPinML const &pins, TValue const &value) {
            TBase::Write(pins, value);
        }

    private:
        TFund _min, _max;
    };

    typedef PD3x_PR_NUM_PM1D<UTL_PROPERTY_FLOAT_PM1D, FloatM1D> PD3x_PR_FLOAT_PM1D;
    typedef PD3x_PR_NUM_PM1D<UTL_PROPERTY_INT_PM1D, IntM1D> PD3x_PR_INT_PM1D;
    typedef PD3x_PR_NUM_PM1D<UTL_PROPERTY_UNSIGNED_PM1D, UnsignedM1D> PD3x_PR_UNSIGNED_PM1D;
    typedef UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> PD3x_PR_TRIGGER_STATE;

    class TerminateMeasure: public Phoenix::CpiStatusCleaner {
    public:
        TerminateMeasure() : Phoenix::CpiStatusCleaner() {}
        virtual ~TerminateMeasure() {}

        void clean(Core::Register &reg, std::string const &name) {
            if ("MEAS_BUSY" == name)
                reg.write(MEASURE_CSR, MEASURE_CSR_STOP);
        }

        private:
            TerminateMeasure(TerminateMeasure const &) = delete;
            TerminateMeasure &operator=(TerminateMeasure const &) = delete;
    };

    // setenv PD3x_DRIVER_THREAD_ENABLE <dec>
    typedef enum {
        CONNECT_SETUP        = 0x0001, // dec = 1
        FORCEV_SETUP         = 0x0002, // dec = 2
        FORCEI_SETUP         = 0x0004, // dec = 4
        MEASURE_INITIALIZE   = 0x0008, // dec = 8
        MEASURE_SETUP        = 0x0010, // dec = 16
        READ_MEASURE         = 0x0020, // dec = 32
        THREAD_ENA_ALL       = CONNECT_SETUP      | // dec = 63
                               FORCEV_SETUP       |
                               FORCEI_SETUP       |
                               MEASURE_INITIALIZE |
                               MEASURE_SETUP      |
                               READ_MEASURE
    } THREAD_ENA_FIELDS;

    int getThreadEnaBits() {
        static char * threadEnaStr(::getenv("PD3x_DRIVER_THREAD_ENABLE"));
        // multi-threads for read measure as default setting
        static int threadEna(threadEnaStr == NULL ? READ_MEASURE : atoi(threadEnaStr));
        return threadEna;
    }

    typedef utl_IRDataM1DIter<SV_STRING> utl_IRStringM1DIter;

    StringS const emptyStr("");

//#define DEBUG_PD3x_RW_REG
//#define PD3x_ERR_MSG

    inline bool waitForAdcMeasure(
        Core::HWContext & hwc,
        Core::Register & reg,
        const Core::Resource & rsrc,
        unsigned int usTimeout)
    {
        bool timeoutStatus(false);
        Core::HwStatus::ItemPtr adcBusy(reg.getStatusItem("MEAS_BUSY").get());
        Core::HwStatus::TagPtr adcTag(reg.getTag(0)); // Get tag and add MEAS Busy == 0, with 10ms timeout.
        if (!hwc.isSimMode())
            adcTag->append(Core::HwStatus::Event(adcBusy, Core::HwStatus::IsClear), usTimeout);

        reg.waitForTag(adcTag);
        if (UTL_STORED_STATES_MANAGER::GetStoredStatesManager()->IsSequenceRecording()) {
            // since waitForTag clears the resource when used in Data Sequencer, need to set resource again
            reg.setResource(rsrc);
        }
        if (adcBusy->isSet()) {
            if (!hwc.isSimMode()) {
                timeoutStatus = true;
                reg.write(MEASURE_CSR, MEASURE_CSR_STOP);
#ifdef DEBUG_PD3x_RW_REG
                unsigned int rdData(reg.read(STATUS));
                std::cout << "--- TimeOut  adcTag waitForAdcMeasure 0x" << hex << rdData << dec << std::endl;
#endif
            }
        }
        return timeoutStatus;
    }

    template<class T>
    T makeValueWithUnit(const T& value, StringS unitS)
    {    
        T retValue(value);
        retValue.SetUnitsIfUndefined(unitS);
        return retValue;
    }
  
    FloatS makeValueWithUnit(double value, StringS unitS)
    {
        FloatS valueS(value);
        valueS.SetUnitsIfUndefined(unitS);
        return valueS;
    }

    //**********************************
    // Property Class Declarations
    //**********************************

    //////////////////////////////
    // Config/Connect Section
    //////////////////////////////

    class PD3x_PR_CONFIG_V: public UTL_PROPERTY_FLOAT_PM1D
    {
    public:
        PD3x_PR_CONFIG_V (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
            : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags, maxChannels, MAX_VOLTAGE) {}
        void GetConstraints(const utl_IPinML& pins, FloatM1D &mini, FloatM1D &maxi) const
        {
            ComplianceModeM1D complianceModeM1D;
            RuntimeManager::Reference().getComplianceMode(pins, complianceModeM1D);
            if (complianceModeM1D.GetDataConfig() == SV_SCALAR_S) {
                const ComplianceModeS cpm(complianceModeM1D.GetScalarValue());
                if (cpm == COMPLIANCE_MODE_25V) {
                    mini = MIN_VOLTAGE_CPM_25V;
                    maxi = MAX_VOLTAGE_CPM_25V;
                } else {
                    mini = MIN_VOLTAGE_CPM_12p5V;
                    maxi = MAX_VOLTAGE_CPM_12p5V;
                }
            } else {
                utl_IPinMLIter pinItr;
                utl_IREnumM1DIter cpmItr(complianceModeM1D, pinItr);
                utl_IRWFloatM1DIter minItr(mini, pinItr);
                utl_IRWFloatM1DIter maxItr(maxi, pinItr);
                for (pinItr = pins.Begin(); !pinItr.End() ; pinItr++) {
                    if (*cpmItr == COMPLIANCE_MODE_25V) {
                        *minItr = MIN_VOLTAGE_CPM_25V;
                        *maxItr = MAX_VOLTAGE_CPM_25V;
                    } else {
                        *minItr = MIN_VOLTAGE_CPM_12p5V;
                        *maxItr = MAX_VOLTAGE_CPM_12p5V;
                    }
                }
            }
        }
    };

    class PD3x_PR_CONFIG_I: public UTL_PROPERTY_FLOAT_PM1D
    {
    public:
        PD3x_PR_CONFIG_I (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
            : UTL_PROPERTY_FLOAT_PM1D (propertyId, usageFlags, maxChannels, MAX_FI_RANGE) {}
        void GetConstraints (double& min, double& max) const
        {
            min = MIN_FI_RANGE;
            max = MAX_FI_RANGE;
        }
    };

    class PD3x_PR_CONFIG_MODE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONFIG_MODE>
    {
    public:
        PD3x_PR_CONFIG_MODE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
            : UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONFIG_MODE> (propertyId , usageFlags , maxChannels, VI_CONFIG_CONTINUOUS)
        {
            AddConstraint(VI_CONFIG_PULSED); // no-opp: not supported but not fault
            AddConstraint(VI_CONFIG_CONTINUOUS);
        }
    };

    class PD3x_PR_SAVED_CONNECT_PATH : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_PATH>
    {
    public:
        PD3x_PR_SAVED_CONNECT_PATH(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels):
            UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_PATH> (propertyId, usageFlags, maxChannels, VI_TO_DUT)
        {
        }
    };
    class PD3x_PR_SURETEST_SUPPORT : public UTL_PROPERTY_STRUCT_PINML
    {
    public:
        PD3x_PR_SURETEST_SUPPORT(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
            : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}
        bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
        void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
    };
    class PD3x_PR_CONFIG_SETUP : public UTL_PROPERTY_STRUCT_PINML
    {
    public:
        PD3x_PR_CONFIG_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
            : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}

        bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
        void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
    };

    class PD3x_PR_LS_CONNECT_MODE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_MODE>
    {
    public:
        PD3x_PR_LS_CONNECT_MODE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
            : UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_MODE> (propertyId, usageFlags, maxChannels, VI_MODE_LOCAL)
        {
            AddConstraint(VI_MODE_LOCAL);  // not supported but no fault
            AddConstraint(VI_MODE_REMOTE); // not supported but no fault
        }
    };

    class PD3x_PR_SWITCH_MODE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_SWITCH_MODE>
    {
    public:
        PD3x_PR_SWITCH_MODE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
            : UTL_PROPERTY_ENUM_PM1D<UTL::VI_SWITCH_MODE> (propertyId, usageFlags, maxChannels, VI_SWITCH_HOT)
        {
            AddConstraint(VI_SWITCH_AUTO); // no-op: not supported but no fault
            AddConstraint(VI_SWITCH_HOT);
        }
        // no-op
        void Write (const utl_IPinML& pins, const VISwitchModeM1D& value) {}
    };

    class PD3x_PR_GATE_STATE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_GATE_STATE>{
    public:
        PD3x_PR_GATE_STATE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
            : UTL_PROPERTY_ENUM_PM1D<UTL::VI_GATE_STATE> (propertyId , usageFlags , maxChannels, VI_GATE_ON)
        {
            AddConstraint(VI_GATE_ON);      // no-op: not support but no fault
            AddConstraint(VI_GATE_OFF_LOZ); // no-op: not support but no fault
        }
        // no-op
        void Write (const utl_IPinML& pins, const VIGateStateM1D& value) {}
    };

    //////////////////////////////
    // Sync/Trigger Section
    //////////////////////////////

    class PD3x_PR_TRIGGER_SYNCREF : public UTL_PROPERTY_STRING_PM1D
    {
    public:
        PD3x_PR_TRIGGER_SYNCREF(int property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels, StringS init,
            UTL_PROPERTY_PINBASE_INDEXER const &idxer = UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer())
            : UTL_PROPERTY_STRING_PM1D(property_id, description, maxChannels, init, idxer) {}
        bool Validate(utl_IPinML const &pins, StringM1D const &value) const
        {
            // No need to call UTL_GetSyncRefDestinationLine per pin here since the generic VI API alreay
            // calls this function and valiates its returned status before calling the VI_PR_TRIGGER_CONNECT 
            // driver property. If there is any error, the VI API will report error and return without
            // calling the driver propety. It is also a big test time overhead when calling
            // UTL_GetSyncRefDestinationLine per pin with many pins used.
            return true;
        }
    };

    class PD3x_PR_TRIGGER_CONNECT: public UTL_PROPERTY_STRUCT_PINML
    {
    public:
        PD3x_PR_TRIGGER_CONNECT(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
            : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}

        bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
        void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
    };

    class PD3x_PR_MEASURE_TRIGGER_DELAY : public PD3x_PR_FLOAT_PM1D
    {
    public:
        PD3x_PR_MEASURE_TRIGGER_DELAY(int propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels,
            double mini, double maxi, double init,
            UTL_PROPERTY_PINBASE_INDEXER const &idxer = UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer())
            : PD3x_PR_FLOAT_PM1D(propertyId, usageFlags, maxChannels, mini, maxi, init, idxer) {}

        void Write(utl_IPinML const &pins, FloatM1D const &value);
    };

    //////////////////////////////
    // Clamp/Force Section
    //////////////////////////////

    class PD3x_PR_ICLAMP_MIN : public UTL_PROPERTY_FLOAT_PM1D
    {
    public:
        PD3x_PR_ICLAMP_MIN(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
            : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, -DEF_ICLAMP) {}
        void GetConstraints (double& min, double& max) const
        {
            min = MIN_ICLAMP_LO; // -4.096 mA
            max = MIN_ICLAMP_HI; // 0 A
        }
    };

    class PD3x_PR_ICLAMP_MAX : public UTL_PROPERTY_FLOAT_PM1D
    {
    public:
        PD3x_PR_ICLAMP_MAX(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
            : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, DEF_ICLAMP) {}
        void GetConstraints (double& min, double& max) const
        {
            min = MAX_ICLAMP_LO; // 0 A
            max = MAX_ICLAMP_HI; // 4.096 mA
        }
    };

    class PD3x_PR_VCLAMP_MIN : public UTL_PROPERTY_FLOAT_PM1D
    {
    public:
        PD3x_PR_VCLAMP_MIN(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
            : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, DEF_VCLAMP_NEG) {}
        void GetConstraints(const utl_IPinML& pins, FloatM1D &mini, FloatM1D &maxi) const
        {
            ComplianceModeM1D complianceModeM1D;
            RuntimeManager::Reference().getComplianceMode(pins, complianceModeM1D);
            if (complianceModeM1D.GetDataConfig() == SV_SCALAR_S) {
                const ComplianceModeS cpm(complianceModeM1D.GetScalarValue());
                if (cpm == COMPLIANCE_MODE_25V) {
                    mini = MIN_VCLAMP_CPM_25V;
                    maxi = MAX_VCLAMP_CPM_25V;
                } else {
                    mini = MIN_VCLAMP_CPM_12p5V;
                    maxi = MAX_VCLAMP_CPM_12p5V;
                }
            } else {
                utl_IPinMLIter pinItr;
                utl_IREnumM1DIter cpmItr(complianceModeM1D, pinItr);
                utl_IRWFloatM1DIter minItr(mini, pinItr);
                utl_IRWFloatM1DIter maxItr(maxi, pinItr);
                for (pinItr = pins.Begin(); !pinItr.End() ; pinItr++) {
                    if (*cpmItr == COMPLIANCE_MODE_25V) {
                        *minItr = MIN_VCLAMP_CPM_25V;
                        *maxItr = MAX_VCLAMP_CPM_25V;
                    } else {
                        *minItr = MIN_VCLAMP_CPM_12p5V;
                        *maxItr = MAX_VCLAMP_CPM_12p5V;
                    }
                }
            }
        }
    };

    class PD3x_PR_VCLAMP_MAX : public UTL_PROPERTY_FLOAT_PM1D
    {
    public:
        PD3x_PR_VCLAMP_MAX(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
            : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, DEF_VCLAMP_POS) {}
        void GetConstraints(const utl_IPinML& pins, FloatM1D &mini, FloatM1D &maxi) const
        {
            ComplianceModeM1D complianceModeM1D;
            RuntimeManager::Reference().getComplianceMode(pins, complianceModeM1D);
            if (complianceModeM1D.GetDataConfig() == SV_SCALAR_S) {
                const ComplianceModeS cpm(complianceModeM1D.GetScalarValue());
                if (cpm == COMPLIANCE_MODE_25V) {
                    mini = MIN_VCLAMP_CPM_25V;
                    maxi = MAX_VCLAMP_CPM_25V;
                } else {
                    mini = MIN_VCLAMP_CPM_12p5V;
                    maxi = MAX_VCLAMP_CPM_12p5V;
                }
            } else {
                utl_IPinMLIter pinItr;
                utl_IREnumM1DIter cpmItr(complianceModeM1D, pinItr);
                utl_IRWFloatM1DIter minItr(mini, pinItr);
                utl_IRWFloatM1DIter maxItr(maxi, pinItr);
                for (pinItr = pins.Begin() ; !pinItr.End() ; pinItr++) {
                    if (*cpmItr == COMPLIANCE_MODE_25V) {
                        *minItr = MIN_VCLAMP_CPM_25V;
                        *maxItr = MAX_VCLAMP_CPM_25V;
                    } else {
                        *minItr = MIN_VCLAMP_CPM_12p5V;
                        *maxItr = MAX_VCLAMP_CPM_12p5V;
                    }
                }
            }
        }
    };

    class PD3x_PR_VFORCE : public UTL_PROPERTY_FLOAT_PM1D
    {
        public:
        PD3x_PR_VFORCE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
            : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, DEF_VOLTAGE) {}
        // Cannot check against the pin type constraints since DCV can switch compliance to 25V without changing pin type.
        // Need to validate force voltage using get compliance mode directly.
        void GetConstraints(const utl_IPinML& pins, FloatM1D &mini, FloatM1D &maxi) const
        {
            ComplianceModeM1D complianceModeM1D;
            RuntimeManager::Reference().getComplianceMode(pins, complianceModeM1D);
            if (complianceModeM1D.GetDataConfig() == SV_SCALAR_S) {
                const ComplianceModeS cpm(complianceModeM1D.GetScalarValue());
                if (cpm == COMPLIANCE_MODE_25V) {
                    mini = MIN_VFORCE_CPM_25V;
                    maxi = MAX_VFORCE_CPM_25V;
                } else {
                    mini = MIN_VFORCE_CPM_12p5V;
                    maxi = MAX_VFORCE_CPM_12p5V;
                }
            } else { 
                utl_IPinMLIter pinItr;
                utl_IREnumM1DIter cpmItr(complianceModeM1D, pinItr);
                utl_IRWFloatM1DIter minItr(mini, pinItr);
                utl_IRWFloatM1DIter maxItr(maxi, pinItr);
                for (pinItr = pins.Begin() ; !pinItr.End() ; pinItr++) {
                    if (*cpmItr == COMPLIANCE_MODE_25V) {
                        *minItr = MIN_VFORCE_CPM_25V;
                        *maxItr = MAX_VFORCE_CPM_25V;
                    } else {
                        *minItr = MIN_VFORCE_CPM_12p5V;
                        *maxItr = MAX_VFORCE_CPM_12p5V;
                    }
                }
            }
        }
    };

    class PD3x_PR_IFORCE : public UTL_PROPERTY_FLOAT_PM1D
    {
    public:
        PD3x_PR_IFORCE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
            : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, DEF_CURRENT) {}
        void GetConstraints (double& min, double& max) const
        {
            min = MIN_IFORCE;
            max = MAX_IFORCE;
        }
    };

    class PD3x_PR_VFORCE_RANGE : public UTL_PROPERTY_FLOAT_PM1D
    {
    public:
        PD3x_PR_VFORCE_RANGE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
            : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, DEF_FV_RANGE) {}
        // When loading test program from Optool, the Contraints() function in UTLPropertyManager.h
        // requires the vforce range property (VI_PR_VFORCE_RANGE) to implement the constant
        // GetConstraints or the Getconstraints with hw_type; otherwise, exception.
        // Since this property depends on compliance mode (12.5V or 25V), we need to implement
        // the non-constant GetContaints. To avoid the exception, we need to implement the
        // GetConstraints with the hw_type with thhe smallest min -12.5V and the largest max 25V.
        void GetConstraints(int hw_type, double &min, double &max) const {
            min = MIN_FV_RANGE_CPM_12p5V;
            max = MAX_FV_RANGE_CPM_25V;
        }
        void GetConstraints(const utl_IPinML& pins, FloatM1D &mini, FloatM1D &maxi) const
        {
            ComplianceModeM1D complianceModeM1D;
            RuntimeManager::Reference().getComplianceMode(pins, complianceModeM1D);
            if (complianceModeM1D.GetDataConfig() == SV_SCALAR_S) {
                const ComplianceModeS cpm(complianceModeM1D.GetScalarValue());
                if (cpm == COMPLIANCE_MODE_25V) {
                    mini = MIN_FV_RANGE_CPM_25V;
                    maxi = MAX_FV_RANGE_CPM_25V;
                } else {
                    mini = MIN_FV_RANGE_CPM_12p5V;
                    maxi = MAX_FV_RANGE_CPM_12p5V;
                }
            } else {
                utl_IPinMLIter pinItr;
                utl_IREnumM1DIter cpmItr(complianceModeM1D, pinItr);
                utl_IRWFloatM1DIter minItr(mini, pinItr);
                utl_IRWFloatM1DIter maxItr(maxi, pinItr);
                for (pinItr = pins.Begin() ; !pinItr.End() ; pinItr++) {
                    if (*cpmItr == COMPLIANCE_MODE_25V) {
                        *minItr = MIN_FV_RANGE_CPM_25V;
                        *maxItr = MAX_FV_RANGE_CPM_25V;
                    } else {
                        *minItr = MIN_FV_RANGE_CPM_12p5V;
                        *maxItr = MAX_FV_RANGE_CPM_12p5V;
                    }
                }
            }
        }
    };

    class PD3x_PR_IFORCE_RANGE : public UTL_PROPERTY_FLOAT_PM1D
    {
    public:
        PD3x_PR_IFORCE_RANGE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
            : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags , maxChannels,  DEF_FI_RANGE) {}
        void GetConstraints (double& min, double& max) const
        {
            min = MIN_FI_RANGE;
            max = MAX_FI_RANGE;
        }
    };

    class PD3x_PR_FORCE_TYPE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_FORCE_TYPE>
    {
    public:
        PD3x_PR_FORCE_TYPE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
            : UTL_PROPERTY_ENUM_PM1D <UTL::VI_FORCE_TYPE> (propertyId, usageFlags, maxChannels, VI_FORCE_V)
        {
            AddConstraint(VI_FORCE_V);
            AddConstraint(VI_FORCE_I);
        }
    };

    //////////////////////////////
    // Measure Section
    //////////////////////////////

    class PD3x_PR_MEASURE_CLEAR : public UTL_PROPERTY_INT_PINML
    {
    public:
        PD3x_PR_MEASURE_CLEAR(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
            : UTL_PROPERTY_INT_PINML(propertyId, usageFlags ) {}

        void Write (const utl_IPinML& pins, const int& value) {}
    };

    class PD3x_PR_INVALID_MEASURE_VALUE: public UTL_PROPERTY_FLOAT_PM1D
    {
    public:
        PD3x_PR_INVALID_MEASURE_VALUE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
            : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, DEF_MEASURE_INVALID) {}
        void GetConstraints (double& min, double& max) const
        {
            min = -DBL_MAX;
            max = DBL_MAX;
        }
    };

    class PD3x_PR_MEASURE_TYPE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_MEASURE_TYPE>
    {
    public:
        PD3x_PR_MEASURE_TYPE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
            : UTL_PROPERTY_ENUM_PM1D<UTL::VI_MEASURE_TYPE> (propertyId, usageFlags, maxChannels, VI_MEASURE_I)
        {
            AddConstraint(VI_MEASURE_I);
            AddConstraint(VI_MEASURE_V);
        }
    };

    class PD3x_PR_MEASURE_VRANGE : public UTL_PROPERTY_FLOAT_PM1D
    {
    public:
        PD3x_PR_MEASURE_VRANGE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
            : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, DEF_MV_RANGE) {}
        void GetConstraints(const utl_IPinML& pins, FloatM1D &mini, FloatM1D &maxi) const
        {
            ComplianceModeM1D complianceModeM1D;
            RuntimeManager::Reference().getComplianceMode(pins, complianceModeM1D);
            if (complianceModeM1D.GetDataConfig() == SV_SCALAR_S) {
                const ComplianceModeS cpm(complianceModeM1D.GetScalarValue());
                if (cpm == COMPLIANCE_MODE_25V) {
                    mini = MIN_MV_RANGE_n2V;
                    maxi = MAX_MV_RANGE_25V;
                } else {
                    mini = MIN_MV_RANGE_12p5V;
                    maxi = MAX_MV_RANGE_12p5V;
                }
            } else {
                utl_IPinMLIter pinItr;
                utl_IREnumM1DIter cpmItr(complianceModeM1D, pinItr);
                utl_IRWFloatM1DIter minItr(mini, pinItr);
                utl_IRWFloatM1DIter maxItr(maxi, pinItr);
                for (pinItr = pins.Begin() ; !pinItr.End() ; pinItr++) {
                    if (*cpmItr == COMPLIANCE_MODE_25V) {
                        *minItr = MIN_MV_RANGE_n2V;
                        *maxItr = MAX_MV_RANGE_25V;
                    } else {
                        *minItr = MIN_MV_RANGE_12p5V;
                        *maxItr = MAX_MV_RANGE_12p5V;
                    }
                }
            }
        }
    };

    class PD3x_PR_MEASURE_IRANGE : public UTL_PROPERTY_FLOAT_PM1D
    {
    public:
        PD3x_PR_MEASURE_IRANGE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
            : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, DEF_MI_RANGE) {}
        void GetConstraints(double& min, double& max) const
        {
            min = MIN_MI_RANGE;
            max = MAX_MI_RANGE;
        }
    };

    class PD3x_PR_MEASURE_MODE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_MEASURE_MODE>
    {
    public:
        PD3x_PR_MEASURE_MODE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
            : UTL_PROPERTY_ENUM_PM1D<UTL::VI_MEASURE_MODE> (propertyId, usageFlags, maxChannels, VI_MEASURE_AVERAGE)
        {
            AddConstraint(VI_MEASURE_AVERAGE);
            AddConstraint(VI_MEASURE_SAMPLES);
        }
    };

    class PD3x_PR_MEASURE_FILTER_TYPE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_FILTER_TYPE>
    {
    public:
        PD3x_PR_MEASURE_FILTER_TYPE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
            : UTL_PROPERTY_ENUM_PM1D<UTL::VI_FILTER_TYPE> (propertyId, usageFlags, maxChannels, VI_FILTER_BYPASS)
        {
            AddConstraint(VI_FILTER_BYPASS);
            AddConstraint(VI_FILTER_LOW_PASS); // not supported but no fault
        }
    };

    class PD3x_PR_MEASURE_FILTER_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
    {
    public:
        PD3x_PR_MEASURE_FILTER_FREQUENCY (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
            : UTL_PROPERTY_FLOAT_PM1D(propertyId , usageFlags , maxChannels, DEF_FILTER_FREQUENCY)  {}
    };

    class PD3x_PR_MEASURE_METHOD : public UTL_PROPERTY_ENUM_S<UTL::MEASURE_METHOD>
    {
    public:
        PD3x_PR_MEASURE_METHOD(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
            : UTL_PROPERTY_ENUM_S<UTL::MEASURE_METHOD> (propertyId, usageFlags, MEASURE_PARALLEL)
        {
            AddConstraint(MEASURE_PARALLEL);
            AddConstraint(MEASURE_SERIAL);
        }
    };

    class PD3x_PR_MEASURE_DELAY: public PD3x_PR_FLOAT_PM1D
    {
    public:
        PD3x_PR_MEASURE_DELAY(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, PD3x_PR_FLOAT_PM1D *PrMeasureMinDelay, int maxChannels,
            double mini, double maxi, double init, UTL_PROPERTY_PINBASE_INDEXER const &idxer)
            : PD3x_PR_FLOAT_PM1D(propertyId, usageFlags, maxChannels, mini, maxi, init, idxer),
              prMeasureMinDelay(PrMeasureMinDelay) {}
        void GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const
        {
            utl_IPinMLIter pinItr;
            utl_IRWFloatM1DIter minItr(min, pinItr);
            utl_IRWFloatM1DIter maxItr(max, pinItr);
            for (pinItr = pins.Begin() ; !pinItr.End() ; pinItr++)
            {
                int instSeg(GetIndexer().GetPinInstance(*pinItr));
                *maxItr =  MAX_MEASURE_SAMPLE_PERIOD;
                *minItr = (prMeasureMinDelay->GetCache(instSeg) == MAX_MEASURE_MIN_DELAY) ? MIN_MEASURE_SAMPLE_PERIOD_80_CHANNELS : MIN_MEASURE_SAMPLE_PERIOD;
            }
        }

    protected:
        PD3x_PR_FLOAT_PM1D *prMeasureMinDelay;
    };

    class PD3x_PR_READ_MEASURE_AVERAGE : public UTL_PROPERTY_FLOAT_PM1D
    {
    public:
        PD3x_PR_READ_MEASURE_AVERAGE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
            : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, 0.0)  {}

        void Read (const utl_IPinML& pins, FloatM1D& results);
    };

    class PD3x_PR_READ_MEASURE_SAMPLES : public UTL_PROPERTY_FLOAT_PM2D
    {
    public:
        PD3x_PR_READ_MEASURE_SAMPLES(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
            : UTL_PROPERTY_FLOAT_PM2D(propertyId, usageFlags) {}

        void Read(const utl_IPinML& pins, FloatM2D& value);
    };

    class PD3x_PR_READ_MEASURE_COUNT : public UTL_PROPERTY_UNSIGNED_PM1D
    {
    public:
        PD3x_PR_READ_MEASURE_COUNT(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
            : UTL_PROPERTY_UNSIGNED_PM1D(propertyId, usageFlags, maxChannels, 0)  {}

        void Read(const utl_IPinML& pins, UnsignedM1D& results);
    };

    class PD3x_PR_MEASURE_INITIALIZE : public UTL_PROPERTY_INT_PINML
    {
    public:
        PD3x_PR_MEASURE_INITIALIZE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags,
            UTL_PROPERTY *prMeasureType, UTL_PROPERTY *prMeasureIRange, UTL_PROPERTY *prMeasureSamples)
            :
            UTL_PROPERTY_INT_PINML(propertyId, usageFlags ) { }

        void Write(const utl_IPinML& pins, const int& value);
    };

    //////////////////////////////
    // Compensation Section
    //////////////////////////////

    class PD3x_PR_DEFAULT_BANDWIDTH : public UTL_PROPERTY_INT_PINML
    {
    public:
        PD3x_PR_DEFAULT_BANDWIDTH (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
            : UTL_PROPERTY_INT_PINML(propertyId, usageFlags) {}

        // no-op: not supported but no fault
        void Write(const utl_IPinML& pins, const int& value) {}
    };

    //////////////////////////////
    // Misc Section
    //////////////////////////////

    class PD3x_PR_TIMEOUT : public UTL_PROPERTY_FLOAT_S
    {
    public:
        PD3x_PR_TIMEOUT (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
            : UTL_PROPERTY_FLOAT_S (propertyId, usageFlags, DEF_TIMEOUT) {}
        void GetConstraints (double& min, double& max) const
        {
            min = MIN_TIMEOUT;
            max = MAX_TIMEOUT;
        }
    };

    class PD3x_PR_WAIT : public UTL_PROPERTY_BOOL_PM1D
    {
    public:
        PD3x_PR_WAIT (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
            : UTL_PROPERTY_BOOL_PM1D(propertyId, usageFlags, maxChannels, false) {}

        void Read (const utl_IPinML& pins, BoolM1D& value);
    };

    class PD3x_PR_WAIT_FOR_CHARGE : public UTL_PROPERTY_BOOL_PM1D
    {
    public:
        PD3x_PR_WAIT_FOR_CHARGE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
            : UTL_PROPERTY_BOOL_PM1D(propertyId, usageFlags, maxChannels, false) {}

        void Read (const utl_IPinML& pins, BoolM1D& value);
    };

    // ReadAlarms extended with an AlarmToClear mask and as a result
    // *_PR_ALARM_STATUS properties became the UTL_PROPERTY_STRUCT_PINML properties
    // SPR_150609 - Osprey: Transient Detection
    class PD3x_PR_ALARM_STATUS : public UTL_PROPERTY_STRUCT_PINML
    {
    public:
        PD3x_PR_ALARM_STATUS (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
            : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags ) {}

        void Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT& value);
    };

    class PD3x_PR_DUTY_CYCLE_CREDIT : public UTL_PROPERTY_FLOAT_PM1D
    {
    public:
        PD3x_PR_DUTY_CYCLE_CREDIT (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
            : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, DEF_DUTY_CYCLE_CREDIT) {}

        void Read(const utl_IPinML& pins, FloatM1D& value);
    };

    class PD3x_PR_VRAIL_MAX : public UTL_PROPERTY_FLOAT_PM1D {
    public:
        PD3x_PR_VRAIL_MAX (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
            : UTL_PROPERTY_FLOAT_PM1D (propertyId, usageFlags, maxChannels, MAX_FV_RANGE) {}
    };

    class PD3x_PR_VRAIL_MIN : public UTL_PROPERTY_FLOAT_PM1D {
    public:
        PD3x_PR_VRAIL_MIN (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
            : UTL_PROPERTY_FLOAT_PM1D (propertyId, usageFlags, maxChannels, MIN_FV_RANGE) {}
    };

    class PD3x_PR_RAILSV_SETUP: public UTL_PROPERTY_STRUCT_PINML
    {
    public:
        PD3x_PR_RAILSV_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
            : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}
        bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
        void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) {}
    };

    bool notInSet(std::set<int> lhs, std::set<int> rhs)
    {
        bool notInRhs(false);
        if (lhs != rhs) {
            for (std::set<int>::iterator setIter(lhs.begin()); setIter != lhs.end() && notInRhs == false; setIter++)
                if (rhs.find(*setIter) == rhs.end())
                    notInRhs = true;
        }

        return notInRhs;
    }

    class PD3x_PR_ACCURACY : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_ACCURACY_MODE>
    {
    public:
        PD3x_PR_ACCURACY(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
            : UTL_PROPERTY_ENUM_PM1D<UTL::VI_ACCURACY_MODE> (propertyId, usageFlags, maxChannels, VI_ACCURACY_LOW)
        {
            AddConstraint(VI_ACCURACY_LOW);
            AddConstraint(VI_ACCURACY_HIGH);
        }
        void Write (const utl_IPinML& pins, const VIAccuracyM1D& value);
    };

    class PD3x_PR_INITIALIZE: public UTL_PROPERTY_INT_PINML
    {
    public:
        PD3x_PR_INITIALIZE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
            : UTL_PROPERTY_INT_PINML(propertyId, usageFlags) {}

        void Write (const utl_IPinML& pins, const int& value);

    private:
        void setInit(const utl_IPinML& pins);
    };


    //-------------------------------------------------------------------------------
    // PD3x_PR_CONNECT_STATE_ABUS
    //-------------------------------------------------------------------------------
    class PD3x_PR_CONNECT_STATE_ABUS : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
    {
    public:

        // constructor
        PD3x_PR_CONNECT_STATE_ABUS(VI_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources)
            : UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (property_id, description, maxResources, CONNECT_OFF)
        {
            // add valid connection paths: ABUS,
            AddConstraint(CONNECT_ON);
            AddConstraint(CONNECT_OFF);
        }
    };

    //////////////////////////////
    // PinType section
    //////////////////////////////

    /*
    - Need to implement the PD3x_PIN_TYPE_INTERPRETER (subclass of VI_PIN_TYPE_INTERPRETER) in the VI pd3x idriver.
    - Need to register the PD3x_PIN_TYPE_INTERPRETER object once in the PD3x_DRIVER::Initialize()
    - The Write() method of this class will be called twice for each PinType (specified in *.una or *.uno) by the generic driver.
      The first call is to do a reset on the internal data members and the second call is to process the min/max
      values in each PinType object. The reset instruction comes from the generic driver and it is passed into the Write mether via UTLPinTypeStruct.
    - If multiple PinType objects are defined, the calls for reset will happen for all PinType objects before the
      calls to process the min/max values.
    - Since the call to process the min/max values is per PinType object, we cannot know min/max values of other
      PinType objects.
    - In order to determine the smallest min value and the largest max value for each slot, we need to cache the
      smallest min and the largest max of each slot in the per-slot map in PD3x_PIN_TYPE_INTERPRETER object.
    - When the Write() method is called for each PinType object, we get the min/max values from the PinType object,
      compare, and update the smallest min and the largest max values in the per-slot map.
    - In the post load event, determine the compliance mode from the smallest min and the largest max per slot.
      Program the compliance mode to hardware for all slots and wait 2 second total. 
    - SMC+ only calls PD3x_DRIVER::ProcessEvent() for the PRE_LOAD and PINMAP events but not the POST_LOAD.
      The PINMAP event is called from Loadboard::ResolveAndLoad().
      The PD3x_PIN_TYPE_INTERPRETER::Write() is called by SMC+ on a PinType per each HWType after executing
      the PRE_LOAD and PINMAP events. Since the POST_LOAD event is not executed in the SMC+ loading, the 
      determineComplianceMode() is not called. Therefore, we need call the PRE_LOAD event explicitly from 
      the DCV mandatory task: dvrMgr->GetDriver("pd3x")->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_POST_LOAD).
    - In EUT generic driver does not call PD3x_DRIVER::ProcessEvent() for the POST_LOAD event. Need to explicitly
      call dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_POST_LOAD) to program the compliance mode after processing
      all Pintypes.
    */

    class PD3x_PIN_TYPE_INTERPRETER : public VI_PIN_TYPE_INTERPRETER
    {
    public:
        PD3x_PIN_TYPE_INTERPRETER(UTL_DRIVER* parent_driver, int hw_type, int maxResourcesPerBucket);
        virtual ~PD3x_PIN_TYPE_INTERPRETER();

        virtual void Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value);

        bool determineComplianceMode();

    private:
        struct Constraints {
            FloatS _smallestMin;
            FloatS _largestMax;

            Constraints(FloatS min, FloatS max) : _smallestMin(min), _largestMax(max) {}
        };
        // map<slot, Constraints>
        typedef std::map<int, Constraints> ConstraintsMap; 
        ConstraintsMap _constraintsMap;
        int pinTypeCount;
    };

    //-------------------------------------------------------------------------------
    // PD3x_PR_DCL_STATE
    //-------------------------------------------------------------------------------
    class PD3x_PR_DCL_STATE: public UTL_PROPERTY_ENUM_PM1D<UTL_VI_DCL_PPMU_STATE>
    {
    public:
        PD3x_PR_DCL_STATE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, int hw_type)
            : UTL_PROPERTY_ENUM_PM1D<UTL_VI_DCL_PPMU_STATE>(propertyId, usageFlags, maxChannels, UTL_PASSIVE)  
        {
            hwType = hw_type;
        }

        void Read (const utl_IPinML& pins, EnumM1D<UTL_VI_DCL_PPMU_STATE>& dclState);

    private:
            int hwType;
    };

    //-------------------------------------------------------------------------------
    // PD3x_PR_PPMU_STATE
    //-------------------------------------------------------------------------------
    class PD3x_PR_PPMU_STATE: public UTL_PROPERTY_ENUM_PM1D<UTL_VI_DCL_PPMU_STATE>
    {
    public:
        PD3x_PR_PPMU_STATE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
            : UTL_PROPERTY_ENUM_PM1D<UTL_VI_DCL_PPMU_STATE>(propertyId, usageFlags, maxChannels, UTL_PASSIVE)  
        {
            /* Intentionally left blank */
        }
        void Read (const utl_IPinML& pins, EnumM1D<UTL_VI_DCL_PPMU_STATE>& ppmuState);
    };

    //**********************************
    // Caching Variable Declarations
    //**********************************

    // Config/Connect
    static PD3x_PR_CONFIG_V*              PrConfigV                   = NULL;
    static PD3x_PR_CONFIG_I*              PrConfigI                   = NULL;
    static PD3x_PR_CONFIG_MODE*           PrConfigMode                = NULL;
    static PD::PD3x_PR_CONNECT_PATH*      PrConnectPath               = NULL;
    static PD3x_PR_SAVED_CONNECT_PATH*    PrSavedConnectPath          = NULL;
    static PD::PD3x_PR_HS_CONNECT_MODE*   PrHsConnectMode             = NULL;
    static PD3x_PR_LS_CONNECT_MODE*       PrLsConnectMode             = NULL;
    static PD3x_PR_SWITCH_MODE*           PrSwitchMode                = NULL;
    static PD3x_PR_GATE_STATE*            PrGateState                 = NULL;

    // Sync/Trigger
    static PD3x_PR_TRIGGER_STATE*                PrMeasTrigStateStart    = NULL;
    static PD3x_PR_TRIGGER_STATE*                PrMeasTrigStateStep     = NULL;
    static PD3x_PR_TRIGGER_SYNCREF*              PrMeasTrigSyncRefStart  = NULL;
    static PD3x_PR_TRIGGER_SYNCREF*              PrMeasTrigSyncRefStep   = NULL;
    static PD3x_PR_INT_PM1D*                     PrMeasTrigSyncLineStart = NULL;
    static PD3x_PR_INT_PM1D*                     PrMeasTrigSyncLineStep  = NULL;
    static PD3x_PR_TRIGGER_CONNECT*              PrTriggerConnect        = NULL;
    static PD3x_PR_MEASURE_TRIGGER_DELAY*        PrMeasTrigDelay         = NULL;

    // Clamp/Force
    static PD3x_PR_ICLAMP_MIN*            PrIClampMin                 = NULL;
    static PD3x_PR_ICLAMP_MAX*            PrIClampMax                 = NULL;
    static PD3x_PR_VCLAMP_MIN*            PrVClampMin                 = NULL;
    static PD3x_PR_VCLAMP_MAX*            PrVClampMax                 = NULL;
    static PD3x_PR_VFORCE*                PrVForce                    = NULL;
    static PD3x_PR_VFORCE_RANGE*          PrVForceRange               = NULL;
    static PD3x_PR_IFORCE*                PrIForce                    = NULL;
    static PD3x_PR_IFORCE_RANGE*          PrIForceRange               = NULL;
    static PD3x_PR_FORCE_TYPE*            PrForceType                 = NULL;
    // Measure
    static PD3x_PR_INVALID_MEASURE_VALUE* PrMeasureInvalid            = NULL;
    static PD3x_PR_MEASURE_TYPE*          PrMeasureType               = NULL;
    static PD3x_PR_MEASURE_VRANGE*        PrMeasureVRange             = NULL;
    static PD3x_PR_MEASURE_IRANGE*        PrMeasureIRange             = NULL;
    static PD3x_PR_MEASURE_MODE*          PrMeasureMode               = NULL;
    static PD3x_PR_UNSIGNED_PM1D*         PrMeasureSamples            = NULL;
    static PD3x_PR_UNSIGNED_PM1D*         PrMeasureAvgCount           = NULL;
    static PD3x_PR_FLOAT_PM1D*            PrMeasureMinDelay           = NULL;
    static PD3x_PR_MEASURE_DELAY*         PrMeasureSamplePeriod       = NULL;
    static PD3x_PR_MEASURE_METHOD*        PrMeasureMethod             = NULL;
    static PD3x_PR_MEASURE_FILTER_TYPE*   PrMeasureFilterType         = NULL;
    static PD3x_PR_MEASURE_FILTER_FREQUENCY* PrMeasureFilterFreq      = NULL;
    static PD3x_PR_MEASURE_INITIALIZE*    PrMeasureInit               = NULL;

    // Misc
    static PD3x_PR_INITIALIZE*            PrInitialize                = NULL;
    static PD3x_PR_TIMEOUT*               PrTimeout                   = NULL;
    static PD3x_PR_VRAIL_MAX*             PrRailMax                   = NULL;
    static PD3x_PR_VRAIL_MIN*             PrRailMin                   = NULL;
    static PD3x_PR_ACCURACY*              PrAccuracy                  = NULL;

    static PD3x_PR_CONNECT_STATE_ABUS* PrConnectStateABUS = NULL;
    static PD3x_PIN_TYPE_INTERPRETER* PrPinTypeInterpreter = NULL;

    static PD3x_PR_DCL_STATE* PrDclState = NULL;
    static PD3x_PR_PPMU_STATE* PrPmuState = NULL;

    // return true the busy bit is clear (no timeout); otherwise, false
    inline bool waitForBusyStatus(
        Core::Register &reg,
        const Core::Resource &rsrc,
        const std::string &statItem,
        Core::HwStatus::Condition status,
        int timeout,
        int delay = 0) // additional delay if needed, default to 0us
    {
        Core::HwStatus::ItemPtr reset(reg.getStatusItem(statItem).get());
        Core::HwStatus::TagPtr resetTag(reg.getTag(delay));
        if (!Core::TesterBusIf().isSimMode())
            resetTag->append(Core::HwStatus::Event(reset, status), timeout);
        reg.waitForTag(resetTag);
        const bool isBusyBitClear(reset->isClear());

        if (UTL_STORED_STATES_MANAGER::GetStoredStatesManager()->IsSequenceRecording()) {
            // since waitForTag clears the resource when used in Data Sequencer, need to set resource again
            reg.setResource(rsrc);
        }
        return isBusyBitClear;
    }

    inline void appendBusyStatus(
        Core::Register &reg,
        const std::string &statItem,
        Core::HwStatus::Condition status,
        int timeout,
        int delay = 0) // additional delay if needed, default to 0us
    {
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::HwStatus::TagPtr settlingTag(reg.getTag(delay));
        if (!Core::TesterBusIf().isSimMode())
            settlingTag->append(Core::HwStatus::Event(reg.getStatusItem(statItem), status), timeout);
        hwc.usDelay() |= settlingTag.get(); // add the PE_BUSY bit to the HwContext::usDelay but don't wait here
    }

    inline void setIClamp(Core::Register &reg, double iClamp)
    {
#ifdef TIME_DEBUG
         Region_Timer rt ("setIClamp", __FILE__, __LINE__, "M1D");
#endif
        // convert iClamp to hex value
        unsigned int clamp(convertDouble2Int(fabs(iClamp), PE_ICLAMP_REF_VAL_LSB));
        reg.write(PE_ICLAMP_REF, clamp);
#if 0
        int const iClampHw(reg.read(PE_ICLAMP_REF));
        std::cout << "setIClamp: iClamp=" << iClamp
            << ", iClampHw=0x" << std::hex << clamp 
            << ", readHw=0x" << (iClampHw & PE_ICLAMP_REF_VAL) << std::dec
            << ", PE_ICLAMP_REF_VAL_LSB=" << PE_ICLAMP_REF_VAL_LSB
            << ", readIClamp=" << convertInt2Double(iClampHw, PE_ICLAMP_REF_VAL_LSB)
            << std::endl;
#endif
    }

    inline void setVClamp(Core::Register &reg, double vClampMax, double vClampMin)
    {
#ifdef TIME_DEBUG
         Region_Timer rt ("setVClamp", __FILE__, __LINE__, "M1D");
#endif
        // convert vClampMax to hex value
        unsigned int clampMax(convertDouble2Int(vClampMax, PE_VCH_REF_VAL_LSB, PE_VCH_REF_VAL));
        reg.write(PE_VCH_REF, clampMax);

        // convert vClampMin to hex value
        unsigned int clampMin(convertDouble2Int(vClampMin, PE_VCL_REF_VAL_LSB, PE_VCL_REF_VAL));
        reg.write(PE_VCL_REF, clampMin);
#if 0
        std::cout << "vClampMax=" << vClampMax
            << ", vClampMin=" << vClampMin
            << ", clampMaxHw=0x" << std::hex << clampMax
            << ", clampMinHw=0x" << clampMin << std::dec
            << std::endl;
#endif
    }

    // PE_DUT_CONNECT is a per channel resource register
    inline void setFIFVMode(Core::Register &reg, VI_FORCE_TYPE forceType)
    {
#ifdef TIME_DEBUG
         Region_Timer rt ("setFIFVMode", __FILE__, __LINE__, "M1D");
#endif
        if (forceType == VI_FORCE_V) {
            // FV = 1
            reg.write(PE_DUT_CONNECT,
                PE_DUT_CONNECT_PMU_EN_WE | ((1 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
        }
        else {
            // FI = 2
            reg.write(PE_DUT_CONNECT,
                PE_DUT_CONNECT_PMU_EN_WE | ((2 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
        }
    }

    // PE_DUT_CONNECT is a per channel resource register
    inline void setMIMVMode(Core::Register &reg, VI_MEASURE_TYPE measType)
    {
#ifdef TIME_DEBUG
        Region_Timer rt ("setMIMVMode", __FILE__, __LINE__, "M1D");
#endif
        if (measType == VI_MEASURE_I) {
            // MI = 0
            reg.write(PE_DUT_CONNECT,
                PE_DUT_CONNECT_MEASURE_WE | ((0 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
        }
        else { //measure Voltage
            // MV = 1
            reg.write(PE_DUT_CONNECT,
                PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
        }
    }

    // set bits for measure current range
    inline void setMIRange(Core::Register &reg, const double & actualMeasRange)
    {
#ifdef TIME_DEBUG
        Region_Timer rt ("setMIRange", __FILE__, __LINE__, "M1D");
#endif
        // Change the measure currrent range
        reg.write(PE_RNG, PE_RNG_MI_WE | ((getMIRangeSelBit(actualMeasRange) << PE_RNG_MI_OFFSET) & PE_RNG_MI));

#if 0
        std::cout << "setMIRange: miRange=" << actualMeasRange
            << ", rangehw=0x" << std::hex << ((getMIRangeSelBit(actualMeasRange) << PE_RNG_MI_OFFSET) & PE_RNG_MI)
            << ", readhw=0x" << (reg.read(PE_RNG) & PE_RNG_MI) 
            << std::endl;
#endif
    }

    // set bits for measure voltage range
    inline void setMVRange(Core::Register &reg, const Core::Resource &rsrc, const double & actualMeasRange)
    {
#ifdef TIME_DEBUG
        Region_Timer rt ("setMVRange", __FILE__, __LINE__, "M1D");
#endif
        //Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        // Change the measure voltage range
        if (actualMeasRange == MV_RANGE_n2V) {
            //hwc.usDelay().wait();
            reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | 0); // 0 for the -2V to +25V range
        } else if (actualMeasRange == MV_RANGE_25V) {
            //hwc.usDelay().wait();
            reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | PE_CSR_MV_HV_RNG); // 1 for the 0V to +25V range
        } else if (actualMeasRange == MV_RANGE_12p5V) {
            reg.write(PE_RNG, PE_RNG_MV_LV_RNG_WE | 0); // 0 for the -12.5V to +12.5V range
        } else {
            reg.write(PE_RNG, PE_RNG_MV_LV_RNG_WE | PE_RNG_MV_LV_RNG); // 1 for the 0V to +6.25V range
        }
    }

    inline void forceVoltage( Core::Register& reg, const double & vForce)
    {
#ifdef TIME_DEBUG
         Region_Timer rt ("forceVoltage", __FILE__, __LINE__, "M1D");
#endif
        // convert vForce to hex value
        unsigned int force(convertDouble2Int(vForce, PE_FV_REF_VAL_LSB, PE_FV_REF_VAL));
        reg.write(PE_FV_REF, force);
#if 0
        std::cout << "forceVoltage: vForce=" << vForce
            << "V, vForceHw=0x" << std::hex << force
            << ", readHw(PE_FV_REF)=0x" << (reg.read(PE_FV_REF) & PE_FV_REF_VAL)
            << std::dec
            << std::endl;
#endif
    }

    inline void forceCurrent(Core::Register& reg, const double & iForce)
    {
#ifdef TIME_DEBUG
         Region_Timer rt ("forceCurrent", __FILE__, __LINE__, "M1D");
#endif
        // convert vForce to hex value
        unsigned int force(convertDouble2Int(iForce,  PE_FI_REF_VAL_LSB, PE_FI_REF_VAL));
        reg.write(PE_FI_REF, force);
#if 0
        std::cout << "forceCurrent: iForce=" << iForce
            << ", iForceHw=0x" << std::hex << force 
            << ", readHw=0x" << (reg.read(PE_FI_REF) & PE_FI_REF_VAL)
            << ", PE_FI_REF_VAL=0x" << PE_FI_REF_VAL << std::dec
            << ", lsb=" << PE_FI_REF_VAL_LSB
            << std::endl;
#endif
    }

    inline void pmuConnect(
        Core::Register & reg,
        VI_CONNECT_PATH path,
        VI_CONNECT_MODE hsMode)
    {
#ifdef TIME_DEBUG
        Region_Timer rt ("pmuConnect", __FILE__, __LINE__, "M1D");
#endif
        // 0 for disconnect, 1 for connect LOCAL, and 2 for connect VM (FNMV)
        unsigned int connVal(0); // initialize to disconnect
        if (path == VI_TO_DUT) {
            connVal = (hsMode == VI_MODE_VM) ? 2 : 1;
        }
        reg.write(PE_DUT_CONNECT,
            PE_DUT_CONNECT_PMU_CONNECT_WE | ((connVal << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
    }

    // fill in invalid value for the measure average function
    inline void fillInvalidValueForMeasAverage(
        utl_IPinML const & pins,
        utl_IPinMLIter & pinItr,
        Core::Resource const & segRsrc,
        utl_IRWFloatM1DIter & valItr)
    {
        utl_IPinML segPins(pins);
        segPins.FilterToTesterBusRsrc(segRsrc);
        for (pinItr = segPins.Begin(); !pinItr.End(); ++pinItr)
            *valItr = PrMeasureInvalid->GetCache(pinItr->GetInstance());
    }

    // fill in invalid value for the measure samples function
    inline void fillInvalidValueForMeasSamples(
        utl_IPinML const & pins,
        utl_IPinMLIter & pinItr,
        Core::Resource const & segRsrc,
        FloatM2D & value)
    {
        unsigned const numSamples(value.GetSize(1));
        utl_IPinML segPins(pins);
        segPins.FilterToTesterBusRsrc(segRsrc);
        pinItr = segPins.Begin();
        int const instSeg(indexerSeg->GetPinInstance(*pinItr));
        unsigned const samples(PrMeasureSamples->GetCache(instSeg)); // per seg
        for (; !pinItr.End(); ++pinItr) {
            double const measInvalid(PrMeasureInvalid->GetCache(pinItr->GetInstance()));
            double *valPtr, *valEnd;
            FloatS2DRef tmpRef(value[pinItr->GetSite()]);
            tmpRef.GetPointers(valPtr, valEnd);
            unsigned const jdxOffset(pinItr->GetPinIndex() * numSamples);
            for (unsigned int jdx(jdxOffset); jdx < (jdxOffset + samples); ++jdx)
                valPtr[jdx] = measInvalid;
        }
    }

    // Get the LSB for meausre voltage or current depending on a measure type
    // This function is called by measure average and measure samples

    const double MV_RANGE_6p25V_LSB(ADC_CAL_CALDAT_LSB_arr[1]);
    const double MV_RANGE_LSB(ADC_CAL_CALDAT_LSB_arr[0]); // LSB for 12.5V and 25V ranges
    const double MI_RANGE_LSB(ADC_CAL_CALDAT_LSB_arr[2]);

    inline double getMeasLsb(int inst)
    {
        VI_MEASURE_TYPE const measType(PrMeasureType->GetCache(inst));
        double lsb(0.0);
        if (measType == VI_MEASURE_V) {
            double const mvRange(PrMeasureVRange->GetCache(inst));
            lsb = mvRange == MV_RANGE_6p25V ? MV_RANGE_6p25V_LSB : mvRange == MV_RANGE_n2V ? MV_RANGE_n2V_LSB : MV_RANGE_LSB;
        } else {
            double const miRange(PrMeasureIRange->GetCache(inst));
            lsb = getILsbWeight(MI_RANGE_LSB, miRange);
        }
        return lsb;
    }



    const std::string pinTypeNames[] =
        {
            "DigitalPin",
            "DSPPin",
            "RFPin",
            "VIPin",
            "NullPin",
            "GroundPin",
            "CBitPin",
            "ResourcePin",
            "TMUPin",
            "SerdesPin",
        };
    
    inline StringS getPinTypeName(PINTYPE_TYPE pt)
    {
        StringS pinTypeName(pinTypeNames[pt].c_str());
        return pinTypeName;
    }
    

}; // end of namespace

UTL_DRIVER *get_pd3x_driver_instance();
int PD3x_DRIVER::hwTypePD3x(UTL_INVALID_HARDWARE_TYPE);

std::map<LTXC::Core::Resource, PD3x_DRIVER::pd3xSegmentsUsed> PD3x_DRIVER::RsrcToSegmentsUsed;
PD3x_DRIVER::pd3xSegmentsUsed PD3x_DRIVER::HighAccuracySegLicensed;
PD3x_DRIVER::pd3xSegmentsUsed PD3x_DRIVER::HighSpeedSegLicensed;

//
//
//  Classes with Criteria
//
//

/*******************************************************
*****            Config/Connect Section             ****
*******************************************************/


class PD3x_PR_CONNECT_SETUP : public UTL_PROPERTY_STRUCT_PINML
{
public:
    PD3x_PR_CONNECT_SETUP(
        VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags,
        UTL_PROPERTY *prConnectPath,
        UTL_PROPERTY *prHsConnectMode);

    bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

private:
    enum CRITERIA_ID
    {
        CRITERIA_ID_CONNECT_PATH,
        CRITERIA_ID_CONNECT_MODE,
    };
    UTL_SERIALIZE_CRITERIA m_Criteria;
};

bool PD3x_PR_CONFIG_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_VI_CONFIG_SETUP_STRUCT& st =(const UTL_VI_CONFIG_SETUP_STRUCT&) value;
    switch(st.Task) {
    case UTL_VI_SET_CONFIG_INDEPENDENT_TASK:
        break;
    case UTL_VI_SET_CONFIG_NO_MODE_TASK: {
        FloatM1D maxV(pins.GetNumPins(), st.MaxV);
        FloatM1D maxI(pins.GetNumPins(), st.MaxI);

        if (!propMgr->ValidateProperty(VI_PR_CONFIG_V, pins, maxV) ||
            !propMgr->ValidateProperty(VI_PR_CONFIG_I, pins, maxI))
            return false;
        break;
    }
    case UTL_VI_SET_CONFIG_WITH_MODE_TASK: {
        FloatM1D maxV(pins.GetNumPins(), st.MaxV);
        FloatM1D maxI(pins.GetNumPins(), st.MaxI);
        VIConfigModeM1D config(pins.GetNumPins(), st.Config);

        if (!propMgr->ValidateProperty(VI_PR_CONFIG_MODE, pins, config) ||
            !propMgr->ValidateProperty(VI_PR_CONFIG_V, pins, maxV)      ||
            !propMgr->ValidateProperty(VI_PR_CONFIG_I, pins, maxI))
            return false;
        break;
    }
    default:
        return false;
    }
    return true;
}

void PD3x_PR_CONFIG_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    const UTL_VI_CONFIG_SETUP_STRUCT& st =(const UTL_VI_CONFIG_SETUP_STRUCT&) value;

    switch (st.Task) {
    case UTL_VI_SET_CONFIG_INDEPENDENT_TASK:
    case UTL_VI_SET_CONFIG_NO_MODE_TASK:
    case UTL_VI_SET_CONFIG_WITH_MODE_TASK:
        // no-op: not supported but no fault - change ganging on the fly is not supported.
        break;
    default:
        break;
    }
}//write

static PD3x_PR_CONNECT_SETUP*         PrConnectSetup              = NULL;

bool PD3x_PR_SURETEST_SUPPORT::Validate(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value) const
{
    const UTL_VI_SURETEST_SUPPORT_TASK_ONLY_STRUCT &st((const UTL_VI_SURETEST_SUPPORT_TASK_ONLY_STRUCT&) value);
    switch (st.Task)
    {
        case UTL_VI_SURETEST_CHANGE_DISCONNECTED_STATE_TO_VOLTMETER_MODE_TASK:
            //case UTL_VI_CONNECT_VM_IF_DISCONNECTED_N_SAVE_STATE_TASK :
        break;
        case UTL_VI_SURETEST_RESTORE_DISCONNECTED_STATE_TASK:
            //     case UTL_VI_RESTORE_SAVED_STATE_TASK :

        break;
        default:
        {
            std::ostringstream s;
            s << "PD3x" << ": Property '" << this->GetName() << "', Task '" << IntS(st.Task) << "' is not supported.";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
        }
        return false;
    }
    return true;
}

void PD3x_PR_SURETEST_SUPPORT::Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value)
{
    const UTL_VI_SURETEST_SUPPORT_TASK_ONLY_STRUCT &st((const UTL_VI_SURETEST_SUPPORT_TASK_ONLY_STRUCT&) value);
    switch (st.Task)
    {
        case UTL_VI_SURETEST_CHANGE_DISCONNECTED_STATE_TO_VOLTMETER_MODE_TASK:
        //case UTL_VI_CONNECT_VM_IF_DISCONNECTED_N_SAVE_STATE_TASK:
        { 
            const UTL_VI_SURETEST_SUPPORT_VCLAMPS_STRUCT &st((const UTL_VI_SURETEST_SUPPORT_VCLAMPS_STRUCT&) value);
            
            Core::Resource disconnectedRsrcs;
            for (utl_IPinMLIter pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
            {
                int instance = pinIter->GetInstance();
                if (PrConnectPath->GetCache(instance) == VI_DISCONNECTED)
                {
                    PrSavedConnectPath->SetCache(instance, VI_DISCONNECTED);
                    disconnectedRsrcs += pinIter->GetTesterBusResourceItem();
                }
                else
                    PrSavedConnectPath->SetCache(instance, VI_TO_DUT);
            }
            if (disconnectedRsrcs.any())
            {
                utl_IPinML disconnectedPins = pins;
                disconnectedPins.FilterToTesterBusRsrc(disconnectedRsrcs);
                int numPins = disconnectedPins.GetNumPins();
                PrConnectSetup->Write(disconnectedPins, UTL_VI_CONNECT_STRUCT(UTL_VI_CONNECT_TASK, EnumM1D<VI_CONNECT_PATH>(numPins, VI_TO_DUT), EnumM1D<VI_CONNECT_MODE>(numPins, VI_MODE_VM), UTL_VOID));
            }
        }
        break;
        case UTL_VI_SURETEST_RESTORE_DISCONNECTED_STATE_TASK:
 //       case UTL_VI_RESTORE_SAVED_STATE_TASK:
        {
            Core::Resource disconnectedRsrcs;
            for (utl_IPinMLIter pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
            {
                if (PrSavedConnectPath->GetCache(pinIter->GetInstance()) == VI_DISCONNECTED)
                    disconnectedRsrcs += pinIter->GetTesterBusResourceItem();
            }
            if (disconnectedRsrcs.any())
            {
                utl_IPinML disconnectedPins = pins;
                disconnectedPins.FilterToTesterBusRsrc(disconnectedRsrcs);
                int numPins = disconnectedPins.GetNumPins();
                PrConnectSetup->Write(disconnectedPins, UTL_VI_CONNECT_STRUCT(UTL_VI_DISCONNECT_TASK, EnumM1D<VI_CONNECT_PATH>(numPins, VI_DISCONNECTED), EnumM1D<VI_CONNECT_MODE>(numPins, VI_MODE_LOCAL), UTL_VOID, false));
            }
        }
        break;
        default: break;    
    }
}


PD3x_PR_CONNECT_SETUP::PD3x_PR_CONNECT_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags,
    UTL_PROPERTY *prConnectPath,
    UTL_PROPERTY *prHsConnectMode)
    :
    UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
{
    m_Criteria.AddInt   (CRITERIA_ID_CONNECT_PATH,      UTL_CRITERION_SCALAR, prConnectPath);
    m_Criteria.AddInt   (CRITERIA_ID_CONNECT_MODE,      UTL_CRITERION_SCALAR, prHsConnectMode);
}

bool PD3x_PR_CONNECT_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_VI_CONNECT_STRUCT& st((const UTL_VI_CONNECT_STRUCT&)value);

    switch (st.Task) {
    case UTL_VI_DISCONNECT_TASK:
        // nothing is passed in so there is nothing to validate?
        break;
    case UTL_VI_CONNECT_TASK:
        if (!propMgr->ValidateProperty(VI_PR_CONNECT_PATH, pins, (st.Path)) ||
            !propMgr->ValidateProperty(VI_PR_HS_CONNECT_MODE, pins, st.HSMode))
            return false;
        break;
    case UTL_VI_CONNECT_DZ_TASK:
        if (!propMgr->ValidateProperty(VI_PR_LS_CONNECT_MODE, pins, st.LSMode))
            return false;
        break;
    default:
        return false;
    }
    return true;
}

void PD3x_PR_CONNECT_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
#ifdef TIME_DEBUG
    Region_Timer rt ("CONNECT_SETUP::Write", __FILE__, __LINE__, "M1D");
#endif

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    UTL_VI_CONNECT_STRUCT const &val(static_cast<UTL_VI_CONNECT_STRUCT const &>(value));
    utl_IPinMLIter pinItr;
    switch (val.Task) {
    
    case UTL_VI_DISCONNECT_TASK:
    {
#ifdef TIME_DEBUG
        Region_Timer rt ("CONNECT_SETUP::Write_disconnect", __FILE__, __LINE__, "M1D");
#endif
        EnumM1D<VI_CONNECT_PATH> pathM1D (pins.GetNumPins(), VI_DISCONNECTED);
        EnumM1D<VI_CONNECT_MODE> modeM1D (pins.GetNumPins(), VI_MODE_LOCAL);

        const Core::Resource rsrc(pins.GetFilteredTesterBusResource());
        Core::Register &reg(hwc.getRegister());
        for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
            Core::RegisterBus &regBus(sItr.getRegisterBus());
            reg.setResource(*sItr);

            reg.write(PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_WE);
            appendBusyStatus(reg, "PE_BUSY", Core::HwStatus::IsClear, 10000);
        }
        PrConnectPath->SetCache(pins, pathM1D);
        PrHsConnectMode->SetCache(pins, modeM1D);
        break;
    }
    case UTL_VI_CONNECT_TASK:
    {
        // Step_1 evaluate isHsModeScalar
        // Case_a: (isHsModeScalar && actHsModeM1D==VI_MODE_VM)    no need to check ForceType

        // Case_b: (isHsModeScalar && HsModeScalarValue == (VI_MODE_LOCAL || VI_MODE_REMOTE))
        //         VI_MODE_REMOTE is converted into VI_MODE_LOCAL
        // Case_c: (isHsModeScalar==false)

        EnumM1D<VI_CONNECT_PATH> pathM1D (pins.GetNumPins(), VI_TO_DUT);
        EnumM1D<VI_CONNECT_MODE> actHsModeM1D(pins.GetNumPins());
        
        // Step_1 evaluate isHsModeScalar
        bool isHsModeScalar((val.HSMode.GetDataConfig() == SV_SCALAR_S) ? true : false);
        VI_CONNECT_MODE HsModeScalarValue(VI_MODE_THROUGH); // Initialize to invalid Value;

        if (isHsModeScalar) {
            HsModeScalarValue =  val.HSMode.GetScalarValue();
            actHsModeM1D = HsModeScalarValue;
        }
        // VI_MODE_REMOTE is not actually supportd by pd3x hw, but is used by test methods.  
        // The user selection VI_MODE_REMOTE is automatically converted into VI_MODE_LOCAL.
        // No error is thrown to user. The Get() will return actual value (VI_MODE_LOCAL).
        // to VI_MODE_LOCAL
        if (isHsModeScalar && HsModeScalarValue == VI_MODE_REMOTE){
            actHsModeM1D = VI_MODE_LOCAL;
        }  

        if (isHsModeScalar && HsModeScalarValue == VI_MODE_VM) 
        { // startof_Case_a:
#ifdef TIME_DEBUG
            Region_Timer rt ("CONNECT_SETUP::Write_connect_ScalarVM", __FILE__, __LINE__, "M1D");
#endif
            const unsigned int connVal(2); // 2 for connect with VI_MODE_VM (FNMV)
            const Core::Resource rsrc(pins.GetFilteredTesterBusResource());
            Core::Register &reg(hwc.getRegister());
            for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
                Core::RegisterBus &regBus(sItr.getRegisterBus());
                reg.setResource(*sItr);
                // set mode to VI_MODE_VM and connect
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((connVal << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                appendBusyStatus(reg, "PE_BUSY", Core::HwStatus::IsClear, 10000);
            }
            PrConnectPath->SetCache(pins, pathM1D);
            PrHsConnectMode->SetCache(pins, actHsModeM1D);
            break;
        } // endof_Case_a:

        if (isHsModeScalar && (HsModeScalarValue == VI_MODE_LOCAL || HsModeScalarValue == VI_MODE_REMOTE))
        { // Case_b:
#ifdef TIME_DEBUG
            Region_Timer rt ("CONNECT_SETUP::Write_connect_ScalarLocal", __FILE__, __LINE__, "M1D");
#endif
            const unsigned int connVal(1); // 1 for connect with VI_MODE_LOCAL

            const Core::Resource rsrc(pins.GetFilteredTesterBusResource());
            Core::Register &reg(hwc.getRegister());
            for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
                Core::RegisterBus &regBus(sItr.getRegisterBus());
                reg.setResource(*sItr);

                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((connVal << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
                appendBusyStatus(reg, "PE_BUSY", Core::HwStatus::IsClear, 10000);
            }
            PrConnectPath->SetCache(pins, pathM1D);
            PrHsConnectMode->SetCache(pins, actHsModeM1D);
            break;
        } // (endof_Case_b)

        if (isHsModeScalar == false) 
        { // startof_Case_c:
#ifdef TIME_DEBUG
            Region_Timer rt ("CONNECT_SETUP::Write_connect_NoneScalar", __FILE__, __LINE__, "M1D");
#endif
            // here we look through each value to determine if HsMode is same for all pins
            VI_CONNECT_MODE firstHsMode(VI_MODE_THROUGH); // initialize to an invalid mode
            bool Local_isHsModeScalar(true);
            EnumM1D<VI_CONNECT_MODE> local_actHsModeM1D(pins.GetNumPins());
            utl_IRWEnumM1DIter  actHsModeItr(local_actHsModeM1D, pinItr);
            utl_IREnumM1DIter hsModeItr(val.HSMode, pinItr);
            for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
                VI_CONNECT_MODE actHsMode((static_cast<VI_CONNECT_MODE>(*hsModeItr)));
                if (actHsMode == VI_MODE_REMOTE)
                    actHsMode = VI_MODE_LOCAL;

                (*actHsModeItr) = actHsMode;
                if (firstHsMode == VI_MODE_THROUGH)
                    firstHsMode = actHsMode;
                else if (firstHsMode != actHsMode)
                    Local_isHsModeScalar = false;
            }
            if (Local_isHsModeScalar) {
                local_actHsModeM1D = firstHsMode;
        }

        UTL_SERIALIZER serializer (pins, m_Criteria);
        serializer.SetInt (CRITERIA_ID_CONNECT_PATH, val.Path);
        serializer.SetInt (CRITERIA_ID_CONNECT_MODE, local_actHsModeM1D);

        UTL_SERIALIZER_PHX_ITER iter(serializer, true);
        for (iter.Begin(); !iter.End(); ++iter) {
            VI_CONNECT_PATH path(static_cast<VI_CONNECT_PATH> (iter.GetNewIntValue(CRITERIA_ID_CONNECT_PATH)));
            VI_CONNECT_MODE hsMode(static_cast<VI_CONNECT_MODE> (iter.GetNewIntValue(CRITERIA_ID_CONNECT_MODE)));

            // Push resource into the context for access.
            Core::Register& reg(iter.GetRegister());
            pmuConnect(reg, path, hsMode);
            appendBusyStatus(reg, "PE_BUSY", Core::HwStatus::IsClear, 10000);
        }
        break;
        } // endof_Case_c     
    } // UTL_VI_CONNECT_TASK
    case UTL_VI_CONNECT_DZ_TASK:
        // not supported but no fault. default to local
    default:
        break; // should never reach here thanks to Validate
    }
}

bool PD3x_PR_TRIGGER_CONNECT::Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const
{
    UTL_VI_TRIGGER_CONNECT_STRUCT const &val(static_cast<UTL_VI_TRIGGER_CONNECT_STRUCT const &>(value));
    VITriggerTypeS const &type(val.Type);
    switch (val.Task) {
    case UTL_VI_MEASURE_TRIGGER_CONNECT_TASK: {
        StringM1D syncRef(pins.GetNumPins(), StringM(val.SyncRef));
        // call all validates even if one fails
        bool isPass(true);
        if (type == VI_TRIGGER_START) {
            isPass &= propMgr->ValidateProperty(VI_PR_MEASURE_TRIGGER_SYNCREF_START,      pins, syncRef);
            isPass &= propMgr->ValidateProperty(VI_PR_MEASURE_TRIGGER_SYNCREF_LINE_START, pins, val.SyncRefLine);
        }
        else if (type == VI_TRIGGER_STEP) {
            isPass &= propMgr->ValidateProperty(VI_PR_MEASURE_TRIGGER_SYNCREF_STEP,       pins, syncRef);
            isPass &= propMgr->ValidateProperty(VI_PR_MEASURE_TRIGGER_SYNCREF_LINE_STEP,  pins, val.SyncRefLine);
        }
        if (!isPass)
            return false;
        // warning: no break here to continue validation in case DISCONNECT
    }
    case UTL_VI_MEASURE_TRIGGER_DISCONNECT_TASK:
        // atomic validation
        if (type != VI_TRIGGER_START && type != VI_TRIGGER_STEP) {
            // ErrMsg1:
#ifdef PD3x_ERR_MSG
            std::cout << "ErrMsg1" << std::endl;
#endif
            UTL_ReportError(
                UTL_ERR_INVALID_PARAMETER, "Out of Range",
                *propMgr->GetCurrentPins(), NO_SITES,
                "Property", this->GetName(),
                "Task", IntS(val.Task),
                "Type", type,
                 __FILE__, __LINE__);
            return false;
        }
        // inter-dependent validation
        // No Validation of per segment syncRef type and SyncRefLine since they are passed in as XxxS
        break;
    case UTL_VI_SOURCE_TRIGGER_DISCONNECT_TASK:
        break;
    default:
        // ErrMsg2:
#ifdef PD3x_ERR_MSG
        std::cout << "ErrMsg2" << std::endl;
#endif
        UTL_ReportError(
            UTL_ERR_INVALID_PARAMETER, "Unsupported API (PD3x/TRIGGER_CONNECT)",
            *propMgr->GetCurrentPins(), NO_SITES,
            "Property", this->GetName(),
            "Task", IntS(val.Task),
            __FILE__, __LINE__);
    }
    return true;
}

void PD3x_PR_TRIGGER_CONNECT::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
#ifdef TIME_DEBUG
    Region_Timer rt ("TRIGGER_CONNECT::Write", __FILE__, __LINE__, "M1D");
#endif
    using namespace PHX_PD3x::SEG1::CPIN;
    UTL_VI_TRIGGER_CONNECT_STRUCT const &val(static_cast<UTL_VI_TRIGGER_CONNECT_STRUCT const &>(value));
    bool const isTypeStart(val.Type == VI_TRIGGER_START);
    StringS const &syncRef(val.SyncRef);
    utl_IPinMLIter pinItr;
    utl_IRIntM1DIter syncLineItr(val.SyncRefLine, pinItr);
    switch (val.Task) {
    case UTL_VI_MEASURE_TRIGGER_CONNECT_TASK:
        // If here syncRef is always set
        // syncRef and SyncRefLine are guaranteed to be valid by caller
        if (isTypeStart) {
            // loop per pin is ok here, hw still is written once per segment, thanks to cache updated with indexerSeg
            for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
                int const instSeg(indexerSeg->GetPinInstance(*pinItr));
                int const syncLine(*syncLineItr);
                // detect is any value is modified
                if (PrMeasTrigStateStart->IsRedundant(instSeg, CONNECT_ON) &&
                    PrMeasTrigStateStep->IsRedundant(instSeg, CONNECT_OFF) &&
                    PrMeasTrigSyncRefStart->IsRedundant(instSeg, syncRef) &&
                    PrMeasTrigSyncRefStep->IsRedundant(instSeg, ""))
                    continue; // nothing has changed, nothing to do for this pin

                unsigned int evmapCmd =
                    (EVMAP_PTR_WE | (((0 << EVMAP_OUT_OFFSET) & EVMAP_OUT) |   // 0 for input event to the segment
                     ((0 << EVMAP_PTR_OFFSET) & EVMAP_PTR)));  // 0 for event number
                // Backplane trigger line or No trigger usage (7)
                evmapCmd |= (EVMAP_EV_WE | ((((syncLine != -1) ? syncLine : 7) << EVMAP_EV_OFFSET) & EVMAP_EV));

                Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());
                reg.setResource(pinItr->GetTesterBusResourceItem());
                reg.write(MEASURE_CSR, MEASURE_CSR_HWTRIG_EN_WE | MEASURE_CSR_HWTRIG_EN);
                // Enable Event Aligment Mode: 1 - events pass through user delay logic.
                reg.write(PHX_PD3x::SEG1::PD3::ITRG_CSR_P,
                    PHX_PD3x::SEG1::PD3::ITRG_CSR_P_ENEVA_WE | (0x1 << PHX_PD3x::SEG1::PD3::ITRG_CSR_P_ENEVA_OFFSET));
                reg.write(EVMAP, evmapCmd);

                // Need to update the cache AFTER a successful write to the hw
                PrMeasTrigStateStart->SetCache(instSeg, CONNECT_ON);
                PrMeasTrigStateStep->SetCache(instSeg, CONNECT_OFF);
                PrMeasTrigSyncRefStart->SetCache(instSeg, syncRef);
                PrMeasTrigSyncRefStep->SetCache(instSeg, "");
                PrMeasTrigSyncLineStart->SetCache(instSeg, syncLine);
                PrMeasTrigSyncLineStep->SetCache(instSeg, SYNCLINE_INVALID);
            }
        }
        else { // VI_TRIGGER_STEP
            // loop per pin is ok here, hw still is written once per segment, thanks to cache updated with indexerSeg
            for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
                int const instSeg(indexerSeg->GetPinInstance(*pinItr));
                int const syncLine(*syncLineItr);
                // detect is any value is modified
                if (PrMeasTrigStateStart->IsRedundant(instSeg, CONNECT_OFF) &&
                    PrMeasTrigStateStep->IsRedundant(instSeg, CONNECT_ON) &&
                    PrMeasTrigSyncRefStart->IsRedundant(instSeg, "") &&
                    PrMeasTrigSyncRefStep->IsRedundant(instSeg, syncRef))
                    continue; // nothing has changed, nothing to do for this pin

                unsigned int evmapCmd =
                    (EVMAP_PTR_WE | (((0 << EVMAP_OUT_OFFSET) & EVMAP_OUT) |   // 0 for input event to the segment
                     ((0 << EVMAP_PTR_OFFSET) & EVMAP_PTR)));  // 0 for event number
                // Backplane trigger line or No trigger usage (7)
                evmapCmd |= (EVMAP_EV_WE | ((((syncLine != -1) ? syncLine : 7) << EVMAP_EV_OFFSET) & EVMAP_EV));

                Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());
                reg.setResource(pinItr->GetTesterBusResourceItem());
                reg.write(MEASURE_CSR, MEASURE_CSR_HWTRIG_EN_WE | MEASURE_CSR_HWTRIG_EN);
                reg.write(PHX_PD3x::SEG1::PD3::ITRG_CSR_P,
                    PHX_PD3x::SEG1::PD3::ITRG_CSR_P_ENEVA_WE | (0x1 << PHX_PD3x::SEG1::PD3::ITRG_CSR_P_ENEVA_OFFSET));
                reg.write(PHX_PD3x::SEG1::CPIN::EVMAP, evmapCmd);

                // Need to update the cache AFTER a successful write to the hw
                PrMeasTrigStateStart->SetCache(instSeg, CONNECT_OFF);
                PrMeasTrigStateStep->SetCache(instSeg, CONNECT_ON);
                PrMeasTrigSyncRefStart->SetCache(instSeg, "");
                PrMeasTrigSyncRefStep->SetCache(instSeg, syncRef);
                PrMeasTrigSyncLineStart->SetCache(instSeg, SYNCLINE_INVALID);
                PrMeasTrigSyncLineStep->SetCache(instSeg, syncLine);
            }
        }
        break;
    case UTL_VI_MEASURE_TRIGGER_DISCONNECT_TASK:
        // loop per pin is ok here, hw still is written once per segment, thanks to cache updated with indexerSeg
        for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
            int const instSeg(indexerSeg->GetPinInstance(*pinItr));
            // detect is any value is modified
            if (PrMeasTrigStateStart->IsRedundant(instSeg, CONNECT_OFF) &&
                PrMeasTrigStateStep->IsRedundant(instSeg, CONNECT_OFF) &&
                PrMeasTrigSyncRefStart->IsRedundant(instSeg, "") &&
                PrMeasTrigSyncRefStep->IsRedundant(instSeg, ""))
                continue; // nothing has changed, nothing to do for this pin

            Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());
            reg.setResource(pinItr->GetTesterBusResourceItem());
            reg.write(PHX_PD3x::SEG1::PD3::ITRG_CSR_P, PHX_PD3x::SEG1::PD3::ITRG_CSR_P_ENEVA_WE);
            reg.write(MEASURE_CSR, MEASURE_CSR_HWTRIG_EN_WE);

            // Need to update the cache AFTER a successful write to the hw
            PrMeasTrigStateStart->SetCache(instSeg, CONNECT_OFF);
            PrMeasTrigStateStep->SetCache(instSeg, CONNECT_OFF);
            PrMeasTrigSyncRefStart->SetCache(instSeg, "");
            PrMeasTrigSyncRefStep->SetCache(instSeg, "");
            PrMeasTrigSyncLineStart->SetCache(instSeg, SYNCLINE_INVALID);
            PrMeasTrigSyncLineStep->SetCache(instSeg, SYNCLINE_INVALID);
        }
        break;
    default: // validate guarantees never here
        break;
    }
}

void PD3x_PR_MEASURE_TRIGGER_DELAY::Write(utl_IPinML const &pins, FloatM1D const &value)
{
#ifdef TIME_DEBUG
    Region_Timer rt ("MEASURE_TRIGGER_DELAY::Write", __FILE__, __LINE__, "M1D");
#endif
    using namespace PHX_PD3x::SEG1::CPIN;
    Core::Resource rsrcDelay;
    double delayStore(DBL_MAX);
    // warning: measure trigger delay values are per segment; last SetMeasureTriggerDelay() wins
    utl_IPinMLIter pinItr;
    utl_IRFloatM1DIter delayItr(value, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        double delay(*delayItr);
        int const instSeg(GetIndexer().GetPinInstance(*pinItr));
        // detect is any value is modified
        if (IsRedundant(instSeg, delay))
            continue; // nothing has changed, nothing to do for this pin
        Core::Resource const &rsrc(pinItr->GetTesterBusResourceItem());
        // Validation of per segment measure trigger delay
        // to ensure that all pins of a segment have the same measure trigger delay value per segment
        Core::ResourceId const &segRsrcId(rsrc.getFirstResourceItem().getRegisterBus().getRsrcId()); // unique id for segment
        if (rsrcDelay.hasIntersect(segRsrcId) && delayStore != DBL_MAX && delayStore != delay) {
            std::ostringstream msg;
            msg << "Measure Trigger Delay value must be mutually exclusive per instrument segment."
                << " Measure Trigger delay " << delay
                << "s for resource " << rsrc.getName()
                << " does not match measure trigger delay " << delayStore
                << "s in segment " << rsrcDelay.getFirstResourceItem().getRegisterBus().getName();
            // ErrMsg3:
#ifdef PD3x_ERR_MSG
            std::cout << "ErrMsg3" << std::endl;
#endif
            UTL_ReportError(
                UTL_ERR_INVALID_SETUP, msg.str().c_str(),
                *pinItr,
                this->GetName(), makeValueWithUnit(delay, "S"),
                __FILE__, __LINE__);
            return;
        } else if (rsrcDelay.hasIntersect(segRsrcId)) {
            continue;
        } else {
            rsrcDelay += segRsrcId;
            delayStore = delay;
        }

        Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());
        reg.setResource(rsrc);
        unsigned regValue(convertDouble2Int(delay, MEASURE_TRIGGER_DELAY_LSB));
        if (regValue) { // delay
            regValue = (regValue << TRIG_DLY_VAL_OFFSET) & TRIG_DLY_VAL;
            regValue |= TRIG_DLY_EN | TRIG_DLY_VAL_WE;
        }
        // else no delay
        reg.write(TRIG_DLY, TRIG_DLY_EN_WE | regValue);

        SetCache(instSeg, delay);
    }
}

// This property implements the force voltage setup
class PD3x_PR_FORCEV_SETUP : public UTL_PROPERTY_STRUCT_PINML
{
public:
    PD3x_PR_FORCEV_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags,
        UTL_PROPERTY *prForceType,
        UTL_PROPERTY *prVForce,
        UTL_PROPERTY *prIClampMin,
        UTL_PROPERTY *prIClampMax);

    // Validation against pins. The structure-based properties
    // need to have this, because the system does not know to which
    // properties the structure members correspond.
    virtual bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;

    // This is the Do-It! method. This function may end up very long so please implement the separate
    // tasks (if too many or too long) in separate functions.
    virtual void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
private:
    virtual bool validateVForceAndRange(const utl_IPinML& pins, const UTL_VI_FORCEV_SETUP_STRUCT& st) const;
    virtual bool validateVForceAndConnect(const utl_IPinML& pins, const UTL_VI_FORCEV_SETUP_STRUCT& st) const;
    virtual bool validateIClamps(const utl_IPinML& pins, const UTL_VI_FORCEV_SETUP_STRUCT& st) const; 

    virtual void setForceVWithRange(const utl_IPinML& pins, const UTL_VI_FORCEV_SETUP_STRUCT& st);
    virtual void setForceVWithIClamps(const utl_IPinML& pins, const UTL_VI_FORCEV_SETUP_STRUCT& st);
    virtual void setIClamps(const utl_IPinML& pins, const UTL_VI_FORCEV_SETUP_STRUCT& st);

    // Criteria IDs
    enum CRITERIA_ID
    {
        CRITERIA_ID_FORCE_TYPE,   // V or I
        CRITERIA_ID_FORCE_VALUE,
        CRITERIA_ID_ICLAMP_MIN,
        CRITERIA_ID_ICLAMP_MAX,
        CRITERIA_ID_ICLAMP_MAX_CACHE,
    };
    UTL_SERIALIZE_CRITERIA m_Criteria;
};//class PD3x_PR_FORCEV_SETUP;

class PD3x_PR_FORCEV_SETUP_DIAG : public PD3x_PR_FORCEV_SETUP
{
public:
    PD3x_PR_FORCEV_SETUP_DIAG(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags,
        UTL_PROPERTY *prForceType,
        UTL_PROPERTY *prVForce,
        UTL_PROPERTY *prIClampMin,
        UTL_PROPERTY *prIClampMax);

private:
    virtual bool validateIClamps(const utl_IPinML& pins, const UTL_VI_FORCEV_SETUP_STRUCT& st) const;
};

/////////////////////////////////////////
// class PD3x_PR_FORCEV_SETUP
/////////////////////////////////////////

PD3x_PR_FORCEV_SETUP::PD3x_PR_FORCEV_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags,
    UTL_PROPERTY *prForceType,
    UTL_PROPERTY *prVForce,
    UTL_PROPERTY *prIClampMin,
    UTL_PROPERTY *prIClampMax)
    :
    UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
{
    // criteria for forceV with Range
    m_Criteria.AddInt   (CRITERIA_ID_FORCE_TYPE,        UTL_CRITERION_CONSTANT, prForceType, VI_FORCE_V);
    m_Criteria.AddDouble(CRITERIA_ID_FORCE_VALUE,       UTL_CRITERION_SCALAR,   prVForce);
    m_Criteria.AddDouble(CRITERIA_ID_ICLAMP_MIN,        UTL_CRITERION_SCALAR,   prIClampMin);
    m_Criteria.AddDouble(CRITERIA_ID_ICLAMP_MAX,        UTL_CRITERION_SCALAR,   prIClampMax);
    m_Criteria.AddDouble(CRITERIA_ID_ICLAMP_MAX_CACHE,  UTL_CRITERION_SCALAR,   prIClampMax);
}

PD3x_PR_FORCEV_SETUP_DIAG::PD3x_PR_FORCEV_SETUP_DIAG(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags,
    UTL_PROPERTY *prForceType,
    UTL_PROPERTY *prVForce,
    UTL_PROPERTY *prIClampMin,
    UTL_PROPERTY *prIClampMax)
    :
    PD3x_PR_FORCEV_SETUP(propertyId, usageFlags, prForceType, prVForce, prIClampMin, prIClampMax)
{
}

// Validation against pins. The structure-based properties
// need to have this, because the system does not know to which
// properties the structure members correspond.
bool PD3x_PR_FORCEV_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_VI_FORCEV_SETUP_STRUCT& st((const UTL_VI_FORCEV_SETUP_STRUCT&) value);
    switch (st.Task)
    {
    case UTL_VI_FORCEV_TASK:
        // validate force voltage against compliance mode directly and then VM connect mode.
        if (!validateVForceAndConnect(pins, st))
            return false;
        break;
    case UTL_VI_FORCEV_WITH_RANGE_TASK: {
        // validate force voltage, force voltage against VM connect mode, force voltage range,
        // and force voltage against force voltage range
        if (!validateVForceAndRange(pins, st))
            return false;
        break;
    }
    case UTL_VI_FORCEV_WITH_CLAMPS_TASK: {
        // validate force voltage, force voltage against VM connect mode, force voltage range,
        // and force voltage against force voltage range
        bool isPass(validateVForceAndRange(pins, st));
        // validate current clamps
        isPass &= validateIClamps(pins, st);
        if (!isPass)
            return false;
        break;
    }
    case UTL_VI_SET_ICLAMPS_TASK: {
        // validate current clamps
        if (!validateIClamps(pins, st))
            return false;
        break;
    }
    default:
        // ErrMsg4:
        // This error message is not reachable currently since all tasks are valid for the force voltage API.
        // Keep this error message in case new task(s) may be added in the future.
#ifdef PD3x_ERR_MSG
        std::cout << "ErrMsg4" << std::endl;
#endif
        UTL_ReportError(
            UTL_ERR_INVALID_PARAMETER, "Unsupported API (PD3x/FORCEV_SETUP)",
            *propMgr->GetCurrentPins(), NO_SITES,
            "Task", IntS(st.Task),
            __FILE__, __LINE__);
        return false;
    }//switch (st.Task)

    return true;
}//bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const

// This is the Do-It! method.
void PD3x_PR_FORCEV_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
#ifdef TIME_DEBUG
    Region_Timer rt ("FORCEV_SETUP::Write", __FILE__, __LINE__, "M1D");
#endif
    const UTL_VI_FORCEV_SETUP_STRUCT& st((const UTL_VI_FORCEV_SETUP_STRUCT&)value);

    switch (st.Task) {          
    case UTL_VI_FORCEV_TASK:
    case UTL_VI_FORCEV_WITH_RANGE_TASK:
        setForceVWithRange(pins, st);
        break;
    case UTL_VI_FORCEV_WITH_CLAMPS_TASK:
        setForceVWithIClamps(pins, st);
        break;
    case UTL_VI_SET_ICLAMPS_TASK:
        setIClamps(pins, st);
        break;
    default:
        break; // should never reach here thanks to Validate
    }//switch;
}

void PD3x_PR_FORCEV_SETUP::setForceVWithRange(
    const utl_IPinML& pins,
    const UTL_VI_FORCEV_SETUP_STRUCT& st)
{
#ifdef TIME_DEBUG
    Region_Timer rt ("FORCEV_SETUP::setForceVWithRange", __FILE__, __LINE__, "M1D");
#endif
    // Convert the user range to an actual one, because that's what's in the cache:
    // Since there is only 12.5V force voltage range for compliance mode 12.5V or
    // 25V force voltage range for compliance mode 25V, use range 12.5V or 25V dependes
    // compliance mode. We don't need to set force voltage range here since firmware
    // will use the correct range.

    // Create the serializer object by giving it a reference to the criteria
    // and hand it the user M1D values:
    UTL_SERIALIZER serializer (pins, m_Criteria);
    serializer.SetDouble(CRITERIA_ID_FORCE_VALUE, st.Vforce);

    UTL_SERIALIZER_PHX_ITER iter(serializer, true);
    for (iter.Begin(); !iter.End(); ++iter)
    {
        // Get values from the serializer iterator. The New values are the input
        // parameters and the Old values are the previouis settings from the
        // property cache.
        double const vForce(iter.GetNewDoubleValue(CRITERIA_ID_FORCE_VALUE));

        Core::Register& reg(iter.GetRegister());
        forceVoltage(reg, vForce);
        setFIFVMode(reg, VI_FORCE_V);
        appendBusyStatus(reg, "PE_BUSY", Core::HwStatus::IsClear, 10000);
    }
} // setForceVWithRange()

void PD3x_PR_FORCEV_SETUP::setForceVWithIClamps(
    const utl_IPinML& pins,
    const UTL_VI_FORCEV_SETUP_STRUCT& st)
{
#ifdef TIME_DEBUG
    Region_Timer rt ("FORCEV_SETUP::setForceVWithIClamps", __FILE__, __LINE__, "M1D");
#endif
    // Convert the user range to an actual one, because that's what's in the cache:
    // Since there is only 12.5V force voltage range for compliance mode 12.5V or
    // 25V force voltage range for compliance mode 25V, use range 12.5V or 25V dependes
    // compliance mode. We don't need to set force voltage range here since firmware
    // will use the correct range.
    FloatM1D instrIClampMin(pins.GetNumPins());
    FloatM1D instrIClampMax(pins.GetNumPins());
    {
#ifdef TIME_DEBUG
    Region_Timer rt ("FORCEV_SETUP::setForceVWithIClamps_DetermineVClamps", __FILE__, __LINE__, "M1D");
#endif

    if (st.Iclampmin.GetDataConfig() == SV_SCALAR_S && st.Iclampmax.GetDataConfig() == SV_SCALAR_S) {
        double const iClampMinAbs(fabs(st.Iclampmin.GetScalarValue()));
        double const iClampMaxAbs(fabs(st.Iclampmax.GetScalarValue()));
        // if iClampMax and iClampMin are not the same, use absolute value of the bigger
        double const iClamp(iClampMinAbs <= iClampMaxAbs ? iClampMaxAbs : iClampMinAbs);
        // make sure the maximum value of iClampMin is not bigger than -10uA
        instrIClampMin = promoteIValue(-iClamp);
        // make sure the minimum value of iClampMax is not less than +10uA
        instrIClampMax = promoteIValue(iClamp);
    } else {
        utl_IPinMLIter pinIter;
        utl_IRFloatM1DIter userIClampMinIter(st.Iclampmin, pinIter);
        utl_IRWFloatM1DIter instrIClampMinIter(instrIClampMin, pinIter);
        double firstIClampMin(MAXDOUBLE);
        bool isIClampMinScalar(true);
        utl_IRFloatM1DIter userIClampMaxIter(st.Iclampmax, pinIter);
        utl_IRWFloatM1DIter instrIClampMaxIter(instrIClampMax, pinIter);
        double firstIClampMax(MAXDOUBLE);
        bool isIClampMaxScalar(true);

        for (pinIter = pins.Begin(); !pinIter.End(); pinIter++) {
            double const iClampMinAbs(fabs(*userIClampMinIter));
            double const iClampMaxAbs(fabs(*userIClampMaxIter));
            // if iClampMax and iClampMin are not the same, use absolute value of the bigger
            double const iClamp(iClampMinAbs <= iClampMaxAbs ? iClampMaxAbs : iClampMinAbs);
            // make sure the maximum value of iClampMin is not bigger than -10uA
            *instrIClampMinIter = promoteIValue(-iClamp);
            // make sure the minimum value of iClampMax is not less than +10uA
            *instrIClampMaxIter = promoteIValue(iClamp);

            // Save the first IClampMin value or check for scalar;
            if (firstIClampMin == MAXDOUBLE)
                firstIClampMin = *instrIClampMinIter;
            else if (firstIClampMin != *instrIClampMinIter)
                isIClampMinScalar = false;

            // Save the first IClampMax value or check for scalar;
            if (firstIClampMax == MAXDOUBLE)
                firstIClampMax = *instrIClampMaxIter;
            else if (firstIClampMax != *instrIClampMaxIter)
                isIClampMaxScalar = false;
        }
        if (isIClampMinScalar)
            instrIClampMin = firstIClampMin;
        if (isIClampMaxScalar)
            instrIClampMax = firstIClampMax;
    }
    }

    {
#ifdef TIME_DEBUG
    Region_Timer rt ("FORCEV_SETUP::setForceVWithIClamps_Serializer", __FILE__, __LINE__, "M1D");
#endif
    // Create the serializer object by giving it a reference to the criteria
    // and hand it the user M1D values:
    UTL_SERIALIZER serializer (pins, m_Criteria);
    serializer.SetDouble(CRITERIA_ID_FORCE_VALUE, st.Vforce);
    serializer.SetDouble(CRITERIA_ID_ICLAMP_MIN, instrIClampMin);
    serializer.SetDouble(CRITERIA_ID_ICLAMP_MAX, instrIClampMax);

    UTL_SERIALIZER_PHX_ITER iter(serializer, true);
    for (iter.Begin(); !iter.End(); ++iter) {
        // Get values from the serializer iterator. The New values are the input
        // parameters and the Old values are the previouis settings from the
        // property cache.
        double const vForce(iter.GetNewDoubleValue(CRITERIA_ID_FORCE_VALUE));
        double const iClamp(iter.GetNewDoubleValue(CRITERIA_ID_ICLAMP_MAX)); // use max since abs min and abs max are the same
        double const iClampPrev(iter.GetOldDoubleValue(CRITERIA_ID_ICLAMP_MAX_CACHE));

        Core::Register& reg(iter.GetRegister());
        if (iClamp != iClampPrev) {
            setIClamp(reg, iClamp);
        }
        forceVoltage(reg, vForce);
        setFIFVMode(reg, VI_FORCE_V);
        appendBusyStatus(reg, "PE_BUSY", Core::HwStatus::IsClear, 10000);
    }
    }
} // setForceVWithIClamps()

void PD3x_PR_FORCEV_SETUP::setIClamps(
    const utl_IPinML& pins,
    const UTL_VI_FORCEV_SETUP_STRUCT& st)
{
#ifdef TIME_DEBUG
    Region_Timer rt ("FORCEV_SETUP::setIClamps", __FILE__, __LINE__, "M1D");
#endif
    // Need to ensure the result is a scalar SV when the values are the same.
    FloatM1D instrIClampMin(pins.GetNumPins());
    FloatM1D instrIClampMax(pins.GetNumPins());
    {
#ifdef TIME_DEBUG
    Region_Timer rt ("FORCEV_SETUP::setIClamps_DetermineVClamps", __FILE__, __LINE__, "M1D");
#endif

    if (st.Iclampmin.GetDataConfig() == SV_SCALAR_S && st.Iclampmax.GetDataConfig() == SV_SCALAR_S) {
        double const iClampMinAbs(fabs(st.Iclampmin.GetScalarValue()));
        double const iClampMaxAbs(fabs(st.Iclampmax.GetScalarValue()));
        // if iClampMax and iClampMin are not the same, use absolute value of the bigger
        double const iClamp(iClampMinAbs <= iClampMaxAbs ? iClampMaxAbs : iClampMinAbs);
        // make sure the maximum value of iClampMin is not bigger than -10uA
        instrIClampMin = promoteIValue(-iClamp);
        // make sure the minimum value of iClampMax is not less than +10uA
        instrIClampMax = promoteIValue(iClamp);
    } else {
        utl_IPinMLIter pinItr;
        utl_IRFloatM1DIter userIClampMinIter(st.Iclampmin, pinItr);
        utl_IRWFloatM1DIter instrIClampMinIter(instrIClampMin, pinItr);
        double firstIClampMin(MAXDOUBLE);
        bool isIClampMinScalar(true);
        utl_IRFloatM1DIter userIClampMaxIter(st.Iclampmax, pinItr);
        utl_IRWFloatM1DIter instrIClampMaxIter(instrIClampMax, pinItr);
        double firstIClampMax(MAXDOUBLE);
        bool isIClampMaxScalar(true);

        for (pinItr = pins.Begin(); !pinItr.End(); pinItr++) {
            double const iClampMinAbs(fabs(*userIClampMinIter));
            double const iClampMaxAbs(fabs(*userIClampMaxIter));
            // if iClampMax and iClampMin are not the same, use absolute value of the bigger
            double const iClamp(iClampMinAbs <= iClampMaxAbs ? iClampMaxAbs : iClampMinAbs);
            // make sure the maximum value of iClampMin is not bigger than -10uA
            *instrIClampMinIter = promoteIValue(-iClamp);
            // make sure the minimum value of iClampMax is not less than +10uA
            *instrIClampMaxIter = promoteIValue(iClamp);

            // Save the first IClampMin value or check for scalar;
            if (firstIClampMin == MAXDOUBLE)
                firstIClampMin = *instrIClampMinIter;
            else if (firstIClampMin != *instrIClampMinIter)
                isIClampMinScalar = false;

            // Save the first IClampMax value or check for scalar;
            if (firstIClampMax == MAXDOUBLE)
                firstIClampMax = *instrIClampMaxIter;
            else if (firstIClampMax != *instrIClampMaxIter)
                isIClampMaxScalar = false;
        }
        if (isIClampMinScalar)
            instrIClampMin = firstIClampMin;
        if (isIClampMaxScalar)
            instrIClampMax = firstIClampMax;
    }
    }

    {
#ifdef TIME_DEBUG
    Region_Timer rt ("FORCEV_SETUP::setIClamps_Serializer", __FILE__, __LINE__, "M1D");
#endif
    UTL_SERIALIZER serializer (pins, m_Criteria);
    serializer.SetDouble(CRITERIA_ID_ICLAMP_MIN, instrIClampMin);
    serializer.SetDouble(CRITERIA_ID_ICLAMP_MAX, instrIClampMax);

    UTL_SERIALIZER_PHX_ITER iter(serializer, true);
    for (iter.Begin(); !iter.End(); ++iter) {
        // Get values from the serializer iterator. The New values are the input
        // parameters and the Old values are the previouis settings from the
        // property cache.
        double const iClamp(iter.GetNewDoubleValue(CRITERIA_ID_ICLAMP_MAX)); // use max since abs min and abs max are the same

        Core::Register& reg(iter.GetRegister());
        setIClamp(reg, iClamp);
        appendBusyStatus(reg, "PE_BUSY", Core::HwStatus::IsClear, 10000);
    }
    }
} // setIClamps()

bool PD3x_PR_FORCEV_SETUP::validateVForceAndRange(
    const utl_IPinML& pins,
    const UTL_VI_FORCEV_SETUP_STRUCT& st) const
{
    ComplianceModeM1D complianceModeM1D;
    RuntimeManager::Reference().getComplianceMode(pins, complianceModeM1D);

    // It is slower by 10us in ForceV when making PrHsConnectMode property as part of scalar checking
    //VIConnectModeM1D connectModes;
    //const bool isSameConnectMode(PrHsConnectMode->GetScalar(pins, connectModes));

    if (complianceModeM1D.GetDataConfig() == SV_SCALAR_S &&
        st.Vforce.GetDataConfig()         == SV_SCALAR_S &&
        st.Vrange.GetDataConfig()         == SV_SCALAR_S)
    {
        ComplianceModeS const cpm(complianceModeM1D.GetScalarValue());
        double const force(st.Vforce.GetScalarValue());
        double const range(st.Vrange.GetScalarValue());

        double const minVforce(cpm == COMPLIANCE_MODE_12p5V ? MIN_VFORCE_CPM_12p5V : MIN_VFORCE_CPM_25V);
        double const maxVforce(cpm == COMPLIANCE_MODE_12p5V ? MAX_VFORCE_CPM_12p5V : MAX_VFORCE_CPM_25V);

        // validate vforce against max/min vforce constraints
        if (force < minVforce || force > maxVforce) {
            // ErrMsg5:
#ifdef PD3x_ERR_MSG
            std::cout << "ErrMsg5" << std::endl;
#endif
            UTL_ReportError(
                UTL_ERR_PARAMETER_OUT_OF_RANGE, "Force voltage out of compliance force limits",
                *propMgr->GetCurrentPins(), NO_SITES,
                propMgr->GetPropertyName(VI_PR_VFORCE), makeValueWithUnit(force, "V"),
                "Min constraint", makeValueWithUnit(minVforce, "V"),
                "Max constraint", makeValueWithUnit(maxVforce, "V"),
                __FILE__, __LINE__);
            return false;
        }

        utl_IPinMLIter pinItr;
        for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
            VI_CONNECT_MODE const connectMode(PrHsConnectMode->GetCache((*pinItr).GetInstance()));

            // cannot force when the connect mode is VM
            if((connectMode == VI_MODE_VM) && (force != 0.0))
            {
                // ErrMsg6:
#ifdef PD3x_ERR_MSG
                std::cout << "ErrMsg6" << std::endl;
#endif
                UTL_ReportError(
                    UTL_ERR_INVALID_CONTEXT, "Cannot force non-zero voltage if connect mode is in Voltmeter mode",
                    *pinItr,
                    propMgr->GetPropertyName(VI_PR_VFORCE), makeValueWithUnit(force, "V"),
                    propMgr->GetPropertyName(VI_PR_HS_CONNECT_MODE), VIConnectModeS(connectMode),
                    __FILE__, __LINE__);
                return false;
            }
        }

        // validate vrange against max/min vrange constraints
        double actualForceRange(range);
        promoteFVRange(static_cast<ComplianceMode>(cpm), range, actualForceRange);
        double const minVforceRange(actualForceRange == FV_RANGE_12p5V ? MIN_FV_RANGE_CPM_12p5V : MIN_FV_RANGE_CPM_25V);
        double const maxVforceRange(actualForceRange == FV_RANGE_12p5V ? MAX_FV_RANGE_CPM_12p5V : MAX_FV_RANGE_CPM_25V);
        if (range < minVforceRange || range > maxVforceRange) {
            // ErrMsg7:
#ifdef PD3x_ERR_MSG
            std::cout << "ErrMsg7" << std::endl;
#endif
            UTL_ReportError(
                UTL_ERR_PARAMETER_OUT_OF_RANGE, "Force voltage range out of compliance range limits",
                *propMgr->GetCurrentPins(), NO_SITES,
                propMgr->GetPropertyName(VI_PR_VFORCE_RANGE), makeValueWithUnit(range, "V"),
                "Min constraint", makeValueWithUnit(minVforceRange, "V"),
                "Max constraint", makeValueWithUnit(maxVforceRange, "V"),
                __FILE__, __LINE__);
            return false;
        }

        // validate force against user constrained range
        double const absRange(fabs(range));
        if ((fabs(force) - absRange) > PE_FV_REF_VAL_LSB) {
            // ErrMsg20:
#ifdef PD3x_ERR_MSG
            std::cout << "ErrMsg20" << std::endl;
#endif
            UTL_ReportError(
                UTL_ERR_PARAMETER_OUT_OF_RANGE, "Force voltage value out of constrained range",
                *propMgr->GetCurrentPins(), NO_SITES,
                propMgr->GetPropertyName(VI_PR_VFORCE), makeValueWithUnit(force, "V"),
                propMgr->GetPropertyName(VI_PR_VFORCE_RANGE), makeValueWithUnit(range, "V"),
                "Min constraint", makeValueWithUnit(-absRange, "V"),
                "Max constraint", makeValueWithUnit(absRange, "V"),
                __FILE__, __LINE__);
            return false;
        }

    } else {
        utl_IPinMLIter pinItr;
        utl_IREnumM1DIter  cpmItr(complianceModeM1D, pinItr);
        utl_IRFloatM1DIter forceItr(st.Vforce, pinItr);
        utl_IRFloatM1DIter rangeItr(st.Vrange, pinItr);

        for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
            double const force(*forceItr);
            double const minVforce(*cpmItr == COMPLIANCE_MODE_12p5V ? MIN_VFORCE_CPM_12p5V : MIN_VFORCE_CPM_25V);
            double const maxVforce(*cpmItr == COMPLIANCE_MODE_12p5V ? MAX_VFORCE_CPM_12p5V : MAX_VFORCE_CPM_25V);
            VI_CONNECT_MODE const connectMode(PrHsConnectMode->GetCache((*pinItr).GetInstance()));

            // validate vforce against max/min vforce constraints
            if (force < minVforce || force > maxVforce) {
                // ErrMsg5:
#ifdef PD3x_ERR_MSG
                std::cout << "ErrMsg5" << std::endl;
#endif
                UTL_ReportError(
                    UTL_ERR_PARAMETER_OUT_OF_RANGE, "Force voltage out of compliance force limits",
                    *pinItr,
                    propMgr->GetPropertyName(VI_PR_VFORCE), makeValueWithUnit(force, "V"),
                    "Min constraint", makeValueWithUnit(minVforce, "V"),
                    "Max constraint", makeValueWithUnit(maxVforce, "V"),
                    __FILE__, __LINE__);
                return false;
            }

            // cannot force when the connect mode is VM
            if((connectMode == VI_MODE_VM) && (force != 0.0))
            {
                // ErrMsg6:
#ifdef PD3x_ERR_MSG
                std::cout << "ErrMsg6" << std::endl;
#endif
                UTL_ReportError(
                    UTL_ERR_INVALID_CONTEXT, "Cannot force non-zero voltage if connect mode is in Voltmeter mode",
                    *pinItr,
                    propMgr->GetPropertyName(VI_PR_VFORCE), makeValueWithUnit(force, "V"),
                    propMgr->GetPropertyName(VI_PR_HS_CONNECT_MODE), VIConnectModeS(connectMode),
                    __FILE__, __LINE__);
                return false;
            }

            // validate vrange against max/min vrange constraints
            double const range(*rangeItr);
            double actualForceRange(range);
            promoteFVRange(static_cast<ComplianceMode> (*cpmItr), range, actualForceRange);
            double const minVforceRange(actualForceRange == FV_RANGE_12p5V ? MIN_FV_RANGE_CPM_12p5V : MIN_FV_RANGE_CPM_25V);
            double const maxVforceRange(actualForceRange == FV_RANGE_12p5V ? MAX_FV_RANGE_CPM_12p5V : MAX_FV_RANGE_CPM_25V);
            if (range < minVforceRange || range > maxVforceRange) {
                // ErrMsg7:
#ifdef PD3x_ERR_MSG
                std::cout << "ErrMsg7" << std::endl;
#endif
                UTL_ReportError(
                    UTL_ERR_PARAMETER_OUT_OF_RANGE, "Force voltage range out of compliance range limits",
                    *pinItr,
                    propMgr->GetPropertyName(VI_PR_VFORCE_RANGE), makeValueWithUnit(range, "V"),
                    "Min constraint", makeValueWithUnit(minVforceRange, "V"),
                    "Max constraint", makeValueWithUnit(maxVforceRange, "V"),
                    __FILE__, __LINE__);
                return false;
            }

            // validate force against user constrained range
            double const absRange(fabs(range));
            if ((fabs(force) - absRange) > PE_FV_REF_VAL_LSB) {
                // ErrMsg21:
#ifdef PD3x_ERR_MSG
                std::cout << "ErrMsg21" << std::endl;
#endif
                UTL_ReportError(
                    UTL_ERR_PARAMETER_OUT_OF_RANGE, "Force voltage value out of constrained range",
                    *pinItr,
                    propMgr->GetPropertyName(VI_PR_VFORCE), makeValueWithUnit(force, "V"),
                    propMgr->GetPropertyName(VI_PR_VFORCE_RANGE), makeValueWithUnit(range, "V"),
                    "Min constraint", makeValueWithUnit(-absRange, "V"),
                    "Max constraint", makeValueWithUnit(absRange, "V"),
                    __FILE__, __LINE__);
                return false;
            }
        }
    }

    return true;
}

bool PD3x_PR_FORCEV_SETUP::validateVForceAndConnect(
    const utl_IPinML& pins,
    const UTL_VI_FORCEV_SETUP_STRUCT& st) const
{
    ComplianceModeM1D complianceModeM1D;
    RuntimeManager::Reference().getComplianceMode(pins, complianceModeM1D);

    // It is slower by 10us in ForceV when making PrHsConnectMode property as part of scalar checking
    //VIConnectModeM1D connectModes;
    //const bool isSameConnectMode(PrHsConnectMode->GetScalar(pins, connectModes));

    if (complianceModeM1D.GetDataConfig() == SV_SCALAR_S &&
        st.Vforce.GetDataConfig()         == SV_SCALAR_S)
    {
        ComplianceModeS const cpm(complianceModeM1D.GetScalarValue());
        double const force(st.Vforce.GetScalarValue());

        double const minVforce(cpm == COMPLIANCE_MODE_12p5V ? MIN_VFORCE_CPM_12p5V : MIN_VFORCE_CPM_25V);
        double const maxVforce(cpm == COMPLIANCE_MODE_12p5V ? MAX_VFORCE_CPM_12p5V : MAX_VFORCE_CPM_25V);

        // validate vforce against max/min vforce constraints
        if (force < minVforce || force > maxVforce) {
            // ErrMsg5:
#ifdef PD3x_ERR_MSG
            std::cout << "ErrMsg5" << std::endl;
#endif
            UTL_ReportError(
                UTL_ERR_PARAMETER_OUT_OF_RANGE, "Force voltage out of compliance force limits",
                *propMgr->GetCurrentPins(), NO_SITES,
                propMgr->GetPropertyName(VI_PR_VFORCE), makeValueWithUnit(force, "V"),
                "Min constraint", makeValueWithUnit(minVforce, "V"),
                "Max constraint", makeValueWithUnit(maxVforce, "V"),
                __FILE__, __LINE__);
            return false;
        }

        utl_IPinMLIter pinItr;
        for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
            VI_CONNECT_MODE const connectMode(PrHsConnectMode->GetCache((*pinItr).GetInstance()));

            // cannot force when the connect mode is VM
            if((connectMode == VI_MODE_VM) && (force != 0.0))
            {
                // ErrMsg6:
#ifdef PD3x_ERR_MSG
                std::cout << "ErrMsg6" << std::endl;
#endif
                UTL_ReportError(
                    UTL_ERR_INVALID_CONTEXT, "Cannot force non-zero voltage if connect mode is in Voltmeter mode",
                    *pinItr,
                    propMgr->GetPropertyName(VI_PR_VFORCE), makeValueWithUnit(force, "V"),
                    propMgr->GetPropertyName(VI_PR_HS_CONNECT_MODE), VIConnectModeS(connectMode),
                    __FILE__, __LINE__);
                return false;
            }
        }
    } else {
        utl_IPinMLIter pinItr;
        utl_IREnumM1DIter  cpmItr(complianceModeM1D, pinItr);
        utl_IRFloatM1DIter forceItr(st.Vforce, pinItr);
        for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
            double const force(*forceItr);
            double const minVforce(*cpmItr == COMPLIANCE_MODE_12p5V ? MIN_VFORCE_CPM_12p5V : MIN_VFORCE_CPM_25V);
            double const maxVforce(*cpmItr == COMPLIANCE_MODE_12p5V ? MAX_VFORCE_CPM_12p5V : MAX_VFORCE_CPM_25V);
            VI_CONNECT_MODE const connectMode(PrHsConnectMode->GetCache((*pinItr).GetInstance()));

            // validate vforce against max/min vforce constraints
            if (force < minVforce || force > maxVforce) {
                // ErrMsg5:
#ifdef PD3x_ERR_MSG
                std::cout << "ErrMsg5" << std::endl;
#endif
                UTL_ReportError(
                    UTL_ERR_PARAMETER_OUT_OF_RANGE, "Force voltage out of compliance force limits",
                    *pinItr,
                    propMgr->GetPropertyName(VI_PR_VFORCE), makeValueWithUnit(force, "V"),
                    "Min constraint", makeValueWithUnit(minVforce, "V"),
                    "Max constraint", makeValueWithUnit(maxVforce, "V"),
                    __FILE__, __LINE__);
                return false;
            }

            // cannot force when the connect mode is VM
            if((connectMode == VI_MODE_VM) && (force != 0.0))
            {
                // ErrMsg6:
#ifdef PD3x_ERR_MSG
                std::cout << "ErrMsg6" << std::endl;
#endif
                UTL_ReportError(
                    UTL_ERR_INVALID_CONTEXT, "Cannot force non-zero voltage if connect mode is in Voltmeter mode",
                    *pinItr,
                    propMgr->GetPropertyName(VI_PR_VFORCE), makeValueWithUnit(force, "V"),
                    propMgr->GetPropertyName(VI_PR_HS_CONNECT_MODE), VIConnectModeS(connectMode),
                    __FILE__, __LINE__);
                return false;
            }
        }
    }
    return true;
} // validateVForceAndConnect(const utl_IPinML& pins, ...

bool PD3x_PR_FORCEV_SETUP::validateIClamps(
    const utl_IPinML& pins,
    const UTL_VI_FORCEV_SETUP_STRUCT& st) const
{
    if (st.Iclampmin.GetDataConfig() == SV_SCALAR_S &&
        st.Iclampmax.GetDataConfig() == SV_SCALAR_S)
    {
        double const iClampMax(st.Iclampmax.GetScalarValue());
        double const iClampMin(st.Iclampmin.GetScalarValue());
        if (fabs(iClampMax) != fabs(iClampMin))
        {
            // ErrMsg8:
#ifdef PD3x_ERR_MSG
            std::cout << "ErrMsg8" << std::endl;
#endif
            UTL_ReportError(
                UTL_ERR_PARAMETER_OUT_OF_RANGE, "VI_ICLAMP_MAX and VI_ICLAMP_MIN must have the same absolute value", 
                *propMgr->GetCurrentPins(), NO_SITES,
                propMgr->GetPropertyName(VI_PR_ICLAMP_MIN), makeValueWithUnit(iClampMin, "A"),
                propMgr->GetPropertyName(VI_PR_ICLAMP_MAX), makeValueWithUnit(iClampMax, "A"),
                __FILE__,
               __LINE__);
            return false;                   
        }
        if ((iClampMax - iClampMin) < MIN_INIT)
        {
            // ErrMsg9:
#ifdef PD3x_ERR_MSG
            std::cout << "ErrMsg9" << std::endl;
#endif
            UTL_ReportError(
                UTL_ERR_PARAMETER_OUT_OF_RANGE, "VI_VCLAMP_MAX - VI_VCLAMP_MIN difference out of range.", 
                *propMgr->GetCurrentPins(), NO_SITES,
                propMgr->GetPropertyName(VI_PR_ICLAMP_MIN), makeValueWithUnit(iClampMin, "A"),
                propMgr->GetPropertyName(VI_PR_ICLAMP_MAX), makeValueWithUnit(iClampMax, "A"),
                "Min constraint", makeValueWithUnit(MIN_INIT, "A"),
                __FILE__, __LINE__);
            return false;                   
        }
        // check the iClamp max only since iClamp max and min are the same
        if (fabs(iClampMax) < MIN_ICLAMP || fabs(iClampMax) > MAX_ICLAMP) {
            // ErrMsg10:
#ifdef PD3x_ERR_MSG
            std::cout << "ErrMsg10" << std::endl;
#endif
            UTL_ReportError(
                UTL_ERR_PARAMETER_OUT_OF_RANGE, "Current clamp value out of limits", 
                *propMgr->GetCurrentPins(), NO_SITES,
                "Value", makeValueWithUnit(iClampMax, "A"),
                "Min constraint", makeValueWithUnit(MIN_ICLAMP, "A"),
                "Max constraint", makeValueWithUnit(MAX_ICLAMP, "A"),
                __FILE__, __LINE__);
            return false;
        }
    } else {
        utl_IPinMLIter pinItr;
        utl_IRFloatM1DIter maxItr(st.Iclampmax, pinItr), minItr (st.Iclampmin, pinItr);
        for (pinItr = pins.Begin(); !pinItr.End(); pinItr++)
        {
            if (fabs(*maxItr) != fabs(*minItr))
            {
                // ErrMsg11:
#ifdef PD3x_ERR_MSG
                std::cout << "ErrMsg11" << std::endl;
#endif
                UTL_ReportError(
                    UTL_ERR_PARAMETER_OUT_OF_RANGE, "VI_ICLAMP_MAX and VI_ICLAMP_MIN must have the same absolute value",
                    *pinItr, // pin/site info
                    propMgr->GetPropertyName(VI_PR_ICLAMP_MIN), makeValueWithUnit(*minItr, "A"),
                    propMgr->GetPropertyName(VI_PR_ICLAMP_MAX), makeValueWithUnit(*maxItr, "A"),
                    __FILE__, __LINE__);
                return false;                   
            }
            if ((*maxItr - *minItr) < MIN_INIT)
            {
                // ErrMsg12:
#ifdef PD3x_ERR_MSG
                std::cout << "ErrMsg12" << std::endl;
#endif
                UTL_ReportError(
                    UTL_ERR_PARAMETER_OUT_OF_RANGE, "VI_ICLAMP_MAX - VI_ICLAMP_MIN difference out of range",
                    *pinItr, // pin/site info
                    propMgr->GetPropertyName(VI_PR_ICLAMP_MIN), makeValueWithUnit(*minItr, "A"),
                    propMgr->GetPropertyName(VI_PR_ICLAMP_MAX), makeValueWithUnit(*maxItr, "A"),
                    "Min constraint", makeValueWithUnit(MIN_INIT, "A"),
                    __FILE__, __LINE__);
                return false;
            }//if (*maxItr - *minItr < MIN_INIT
            // check the iClamp max only since iClamp max and min are the same
            if (fabs(*maxItr) < MIN_ICLAMP || fabs(*maxItr) > MAX_ICLAMP) {
                // ErrMsg13:
#ifdef PD3x_ERR_MSG
                std::cout << "ErrMsg13" << std::endl;
#endif
                UTL_ReportError(
                    UTL_ERR_PARAMETER_OUT_OF_RANGE, "Current clamp value out of limits", 
                    *pinItr,
                    "Value", makeValueWithUnit(*maxItr, "A"),
                    "Min constraint", makeValueWithUnit(MIN_ICLAMP, "A"),
                    "Max constraint", makeValueWithUnit(MAX_ICLAMP, "A"),
                    __FILE__, __LINE__);
                return false;
            }
        }//for (pinItr
    }
    return true;
}//validateIClamps(const utl_IPinML& pins, ...

bool PD3x_PR_FORCEV_SETUP_DIAG::validateIClamps(
    const utl_IPinML& pins,
    const UTL_VI_FORCEV_SETUP_STRUCT& st) const
{
    if (st.Iclampmin.GetDataConfig() == SV_SCALAR_S &&
        st.Iclampmax.GetDataConfig() == SV_SCALAR_S)
    {
        double const iClampMax(st.Iclampmax.GetScalarValue());
        double const iClampMin(st.Iclampmin.GetScalarValue());
        if (fabs(iClampMax) != fabs(iClampMin))
        {
            // ErrMsg14:
#ifdef PD3x_ERR_MSG
            std::cout << "ErrMsg14" << std::endl;
#endif
            UTL_ReportError(
                UTL_ERR_PARAMETER_OUT_OF_RANGE, "VI_ICLAMP_MAX and VI_ICLAMP_MIN must have the same absolute value", 
                *propMgr->GetCurrentPins(), NO_SITES,
                propMgr->GetPropertyName(VI_PR_ICLAMP_MIN), makeValueWithUnit(iClampMin, "A"),
                propMgr->GetPropertyName(VI_PR_ICLAMP_MAX), makeValueWithUnit(iClampMax, "A"),
                __FILE__, __LINE__);
            return false;                   
        }
        if ((iClampMax - iClampMin) < MIN_INIT)
        {
            // ErrMsg15:
#ifdef PD3x_ERR_MSG
            std::cout << "ErrMsg15" << std::endl;
#endif
            UTL_ReportError(
                UTL_ERR_PARAMETER_OUT_OF_RANGE, "VI_ICLAMP_MAX - VI_ICLAMP_MIN difference out of range", 
                *propMgr->GetCurrentPins(), NO_SITES,
                propMgr->GetPropertyName(VI_PR_ICLAMP_MIN), makeValueWithUnit(iClampMin, "A"),
                propMgr->GetPropertyName(VI_PR_ICLAMP_MAX), makeValueWithUnit(iClampMax, "A"),
                "Min constraint", makeValueWithUnit(MIN_INIT, "A"),
                __FILE__, __LINE__);
            return false;                   
        }
        // check the iClamp max only since iClamp max and min are the same
        if (fabs(iClampMax) < MIN_ICLAMP_DIAG || fabs(iClampMax) > MAX_ICLAMP_DIAG) {
            // ErrMsg16:
#ifdef PD3x_ERR_MSG
            std::cout << "ErrMsg16" << std::endl;
#endif
            UTL_ReportError(
                UTL_ERR_PARAMETER_OUT_OF_RANGE, "Current clamp value out of limits", 
                *propMgr->GetCurrentPins(), NO_SITES,
                "Value", makeValueWithUnit(iClampMax, "A"),
                "Min constraint", makeValueWithUnit(MIN_ICLAMP_DIAG, "A"),
                "Max constraint", makeValueWithUnit(MAX_ICLAMP_DIAG, "A"),
                __FILE__, __LINE__);
            return false;
        }
    } else {
        utl_IPinMLIter pinItr;
        utl_IRFloatM1DIter maxItr(st.Iclampmax, pinItr), minItr (st.Iclampmin, pinItr);
        for (pinItr = pins.Begin(); !pinItr.End(); pinItr++)
        {
            if (fabs(*maxItr) != fabs(*minItr))
            {
                // ErrMsg17:
#ifdef PD3x_ERR_MSG
                std::cout << "ErrMsg17" << std::endl;
#endif
                UTL_ReportError(
                    UTL_ERR_PARAMETER_OUT_OF_RANGE, "VI_ICLAMP_MAX and VI_ICLAMP_MIN must have the same absolute value", 
                    *pinItr,
                    propMgr->GetPropertyName(VI_PR_ICLAMP_MIN), makeValueWithUnit(*minItr, "A"),
                    propMgr->GetPropertyName(VI_PR_ICLAMP_MAX), makeValueWithUnit(*maxItr, "A"),
                    __FILE__, __LINE__);
                return false;                   
            }
            if ((*maxItr - *minItr) < MIN_INIT)
            {
                // ErrMsg18:
#ifdef PD3x_ERR_MSG
                std::cout << "ErrMsg18" << std::endl;
#endif
                UTL_ReportError(
                    UTL_ERR_PARAMETER_OUT_OF_RANGE, "VI_ICLAMP_MAX - VI_ICLAMP_MIN difference out of range",
                    *pinItr, // pin/site info
                    propMgr->GetPropertyName(VI_PR_ICLAMP_MIN), makeValueWithUnit(*minItr, "A"),
                    propMgr->GetPropertyName(VI_PR_ICLAMP_MAX), makeValueWithUnit(*maxItr, "A"),
                    "Min constraint", makeValueWithUnit(MIN_INIT, "A"),
                    __FILE__, __LINE__);
                return false;
            }//if (*maxItr - *minItr < MIN_INIT
            // check the iClamp max only since iClamp max and min are the same
            if (fabs(*maxItr) < MIN_ICLAMP_DIAG || fabs(*maxItr) > MAX_ICLAMP_DIAG) {
                // ErrMsg19:
#ifdef PD3x_ERR_MSG
                std::cout << "ErrMsg19" << std::endl;
#endif
                UTL_ReportError(
                    UTL_ERR_PARAMETER_OUT_OF_RANGE, "Current clamp value out of limits", 
                    *pinItr,
                    "Value", makeValueWithUnit(*maxItr, "A"),
                    "Min constraint", makeValueWithUnit(MIN_ICLAMP_DIAG, "A"),
                    "Max constraint", makeValueWithUnit(MAX_ICLAMP_DIAG, "A"),
                    __FILE__, __LINE__);
                return false;
            }
        }//for (pinItr
    }
    return true;
}//validateIClamps(const utl_IPinML& pins, ...

/////////////////////////////////////////
// class PD3x_PR_FORCEI_SETUP
/////////////////////////////////////////

class PD3x_PR_FORCEI_SETUP : public UTL_PROPERTY_STRUCT_PINML
{
public:
    PD3x_PR_FORCEI_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags,
        UTL_PROPERTY *prForceType,
        UTL_PROPERTY *prIForce,
        UTL_PROPERTY *prMeasureIRange,
        UTL_PROPERTY *prVClampMin,
        UTL_PROPERTY *prVClampMax);

    virtual bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    virtual void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

protected:
    virtual bool validateVClamps(const utl_IPinML& pins, const UTL_VI_FORCEI_SETUP_STRUCT& st) const;
    virtual bool validateIForceAndConnect(const utl_IPinML& pins, const UTL_VI_FORCEI_SETUP_STRUCT& st) const;
    virtual bool validateIForceAndRange(const utl_IPinML& pins, const UTL_VI_FORCEI_SETUP_STRUCT& st) const;

    virtual void setForceIWithRange(const utl_IPinML& pins, const UTL_VI_FORCEI_SETUP_STRUCT& st);
    virtual void setForceIWithClamps(const utl_IPinML& pins, const UTL_VI_FORCEI_SETUP_STRUCT& st);
    virtual void setVClamps(const utl_IPinML& pins, const UTL_VI_FORCEI_SETUP_STRUCT& st); 
    virtual void getActualIForce(const utl_IPinML& pins, const UTL_VI_FORCEI_SETUP_STRUCT& st, FloatM1D  &actIForceM1D);

    // Criteria IDs
    enum CRITERIA_ID
    {
        CRITERIA_ID_FORCE_TYPE,   // V or I
        CRITERIA_ID_FORCE_VALUE,
        CRITERIA_ID_MEASURE_IRANGE,
        CRITERIA_ID_VCLAMP_MIN,
        CRITERIA_ID_VCLAMP_MIN_CACHE,
        CRITERIA_ID_VCLAMP_MAX,
        CRITERIA_ID_VCLAMP_MAX_CACHE,
    };
    UTL_SERIALIZE_CRITERIA m_Criteria;
};//class PD3x_PR_FORCEI_SETUP;

class PD3x_PR_FORCEI_SETUP_DIAG : public PD3x_PR_FORCEI_SETUP
{
public:
    PD3x_PR_FORCEI_SETUP_DIAG(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags,
        UTL_PROPERTY *prForceType,
        UTL_PROPERTY *prIForce,
        UTL_PROPERTY *prMeasureIRange,
        UTL_PROPERTY *prVClampMin,
        UTL_PROPERTY *prVClampMax);

protected:
    virtual void setForceIWithRange(const utl_IPinML& pins, const UTL_VI_FORCEI_SETUP_STRUCT& st);
    virtual void setForceIWithClamps(const utl_IPinML& pins, const UTL_VI_FORCEI_SETUP_STRUCT& st);
};

PD3x_PR_FORCEI_SETUP::PD3x_PR_FORCEI_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags,
    UTL_PROPERTY *prForceType,
    UTL_PROPERTY *prIForce,
    UTL_PROPERTY *prMeasureIRange,
    UTL_PROPERTY *prVClampMin,
    UTL_PROPERTY *prVClampMax)
    :
    UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
{
    // criteria for forceI with Range
    m_Criteria.AddInt   (CRITERIA_ID_FORCE_TYPE,        UTL_CRITERION_CONSTANT, prForceType, VI_FORCE_I);
    m_Criteria.AddDouble(CRITERIA_ID_FORCE_VALUE,       UTL_CRITERION_SCALAR,   prIForce);
    m_Criteria.AddDouble(CRITERIA_ID_MEASURE_IRANGE,    UTL_CRITERION_SCALAR,   prMeasureIRange);
    m_Criteria.AddDouble(CRITERIA_ID_VCLAMP_MIN,        UTL_CRITERION_SCALAR,   prVClampMin);
    m_Criteria.AddDouble(CRITERIA_ID_VCLAMP_MIN_CACHE,  UTL_CRITERION_SCALAR,   prVClampMin);
    m_Criteria.AddDouble(CRITERIA_ID_VCLAMP_MAX,        UTL_CRITERION_SCALAR,   prVClampMax);
    m_Criteria.AddDouble(CRITERIA_ID_VCLAMP_MAX_CACHE,  UTL_CRITERION_SCALAR,   prVClampMax);
}

PD3x_PR_FORCEI_SETUP_DIAG::PD3x_PR_FORCEI_SETUP_DIAG(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags,
    UTL_PROPERTY *prForceType,
    UTL_PROPERTY *prIForce,
    UTL_PROPERTY *prMeasureIRange,
    UTL_PROPERTY *prVClampMin,
    UTL_PROPERTY *prVClampMax)
    :
    PD3x_PR_FORCEI_SETUP(propertyId, usageFlags, prForceType, prIForce, prMeasureIRange, prVClampMin, prVClampMax)
{
}

bool PD3x_PR_FORCEI_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_VI_FORCEI_SETUP_STRUCT& st((const UTL_VI_FORCEI_SETUP_STRUCT&) value);

    switch (st.Task)
    {
    case UTL_VI_FORCEI_TASK: {
        // validate force current and force current against VM connect mode
        if (!validateIForceAndConnect(pins, st))
            return false;
        break;
    }
    case UTL_VI_FORCEI_WITH_RANGE_TASK: {
        // validate force current, force current against VM connect mode, force current range,
        // and force current against force current range
        if (!validateIForceAndRange(pins, st))
            return false;
        break;
    }
    case UTL_VI_FORCEI_WITH_CLAMPS_TASK: {
        // validate force current, force current against VM connect mode, force current range,
        // and force current against force current range
        bool isPass(validateIForceAndRange(pins, st));
        // validate voltage clamps
        isPass &= validateVClamps(pins, st);
        if (!isPass)
            return false;
        break;
    }
    case UTL_VI_SET_VCLAMPS_TASK: {
        // validate voltage clamps
        if (!validateVClamps(pins, st))
            return false;
        break;
    }
    default:
        // ErrMsg22:
        // This error message is not reachable currently since all tasks are valid for the force current API.
        // Keep this error message in case new task(s) may be added in the future.
#ifdef PD3x_ERR_MSG
        std::cout << "ErrMsg22" << std::endl;
#endif
        UTL_ReportError(
            UTL_ERR_INVALID_PARAMETER, "Unsupported API (PD3x/FORCEI_SETUP)",
            *propMgr->GetCurrentPins(), NO_SITES,
            UTL_VOID,
            __FILE__, __LINE__);
        return false;
    }//switch (st.Task)

    return true;
}//bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const

void PD3x_PR_FORCEI_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
#ifdef TIME_DEBUG
    Region_Timer rt ("FORCEI_SETUP::Write", __FILE__, __LINE__, "M1D");
#endif
    const UTL_VI_FORCEI_SETUP_STRUCT& st((const UTL_VI_FORCEI_SETUP_STRUCT&)value);

    switch (st.Task) {          
    case UTL_VI_FORCEI_TASK:
    case UTL_VI_FORCEI_WITH_RANGE_TASK:
        setForceIWithRange(pins, st);
        break;
    case UTL_VI_FORCEI_WITH_CLAMPS_TASK:
        setForceIWithClamps(pins, st);
        break;
    case UTL_VI_SET_VCLAMPS_TASK:
        setVClamps(pins, st);
        break;
    default:
        break; // should never reach here thanks to Validate
    }
}

void PD3x_PR_FORCEI_SETUP::setForceIWithRange(
    const utl_IPinML& pins,
    const UTL_VI_FORCEI_SETUP_STRUCT& st)
{
#ifdef TIME_DEBUG
    Region_Timer rt ("FORCEI_SETUP::setForceIWithRange", __FILE__, __LINE__, "M1D");
#endif
    // Convert the user range to an actual one, because that's what's in the cache.
    // Since there is only 4mA force current range, the default mi range (4mA) will be used.
    FloatM1D actualIRange(pins.GetNumPins(), DEF_MI_RANGE);
    // make sure the minimum of the absolute value of iForce is bigger or equal to 10uA
    FloatM1D actIForceM1D(pins.GetNumPins());
    getActualIForce(pins, st, actIForceM1D);

    // Create the serializer object by giving it a reference to the criteria
    // and hand it the user M1D values:
    UTL_SERIALIZER serializer (pins, m_Criteria);
    serializer.SetDouble(CRITERIA_ID_FORCE_VALUE, actIForceM1D);
    serializer.SetDouble(CRITERIA_ID_MEASURE_IRANGE, actualIRange); // FI mode, MI range follows FI range (4mA)

    UTL_SERIALIZER_PHX_ITER iter(serializer, true);
    for (iter.Begin(); !iter.End(); ++iter) {
        // Get values from the serializer iterator. The New values are the input
        // parameters and the Old values are the previouis settings from the
        // property cache.
        double const iForce(iter.GetNewDoubleValue(CRITERIA_ID_FORCE_VALUE));
        double const miRange(iter.GetNewDoubleValue(CRITERIA_ID_MEASURE_IRANGE));
        double const vClampMin(iter.GetOldDoubleValue(CRITERIA_ID_VCLAMP_MIN));
        double const vClampMax(iter.GetOldDoubleValue(CRITERIA_ID_VCLAMP_MAX));

        Core::Register& reg(iter.GetRegister());
        setMIRange(reg, miRange);
        forceCurrent(reg, iForce);
        setFIFVMode(reg, VI_FORCE_I);
        appendBusyStatus(reg, "PE_BUSY", Core::HwStatus::IsClear, 10000);
    }
} // setForceIWithRange()

void PD3x_PR_FORCEI_SETUP_DIAG::setForceIWithRange(
    const utl_IPinML& pins,
    const UTL_VI_FORCEI_SETUP_STRUCT& st)
{
    // Convert the user range to an actual one, because that's what's in the cache.
    // Since there is only 4mA force current range, the default range (4mA) will be used.

    // Create the serializer object by giving it a reference to the criteria
    // and hand it the user M1D values:
    UTL_SERIALIZER serializer (pins, m_Criteria);
    serializer.SetDouble(CRITERIA_ID_FORCE_VALUE, st.Iforce);

    UTL_SERIALIZER_PHX_ITER iter(serializer, true);
    for (iter.Begin(); !iter.End(); ++iter) {
        // Get values from the serializer iterator. The New values are the input
        // parameters and the Old values are the previouis settings from the
        // property cache.
        double const iForce(iter.GetNewDoubleValue(CRITERIA_ID_FORCE_VALUE));
        double const vClampMin(iter.GetOldDoubleValue(CRITERIA_ID_VCLAMP_MIN));
        double const vClampMax(iter.GetOldDoubleValue(CRITERIA_ID_VCLAMP_MAX));

        Core::Register& reg(iter.GetRegister());
        forceCurrent(reg, iForce);
        setFIFVMode(reg, VI_FORCE_I);
        appendBusyStatus(reg, "PE_BUSY", Core::HwStatus::IsClear, 10000);
    }
} // setForceIWithRange()

void PD3x_PR_FORCEI_SETUP::setForceIWithClamps(
    const utl_IPinML& pins,
    const UTL_VI_FORCEI_SETUP_STRUCT& st)
{
#ifdef TIME_DEBUG
    Region_Timer rt ("FORCEI_SETUP::setForceIWithClamps", __FILE__, __LINE__, "M1D");
#endif
    // Convert the user range to an actual one, because that's what's in the cache.
    // Since there is only 4mA force current range, the default mi range (4mA) will be used.
    FloatM1D actualIRange(pins.GetNumPins(), DEF_MI_RANGE);
    // make sure the minimum of the absolute value of iForce is bigger or equal to 10uA
    FloatM1D actIForceM1D(pins.GetNumPins());
    getActualIForce(pins, st, actIForceM1D);
 
    bool const isValidVclampmin(st.Vclampmin != UTL_VOID);
    bool const isValidVclampmax(st.Vclampmax != UTL_VOID);

    // Create the serializer object by giving it a reference to the criteria
    // and hand it the user M1D values:
    UTL_SERIALIZER serializer (pins, m_Criteria);
    serializer.SetDouble(CRITERIA_ID_FORCE_VALUE, actIForceM1D);
    if (isValidVclampmin)
        serializer.SetDouble (CRITERIA_ID_VCLAMP_MIN, st.Vclampmin);
    if (isValidVclampmax)
        serializer.SetDouble (CRITERIA_ID_VCLAMP_MAX, st.Vclampmax);
    serializer.SetDouble(CRITERIA_ID_MEASURE_IRANGE, actualIRange); // FI mode, MI range follows FI range (4mA)

    UTL_SERIALIZER_PHX_ITER iter(serializer, true);
    for (iter.Begin(); !iter.End(); ++iter) {
        // Get values from the serializer iterator. The New values are the input
        // parameters and the Old values are the previouis settings from the
        // property cache.
        double const iForce(iter.GetNewDoubleValue(CRITERIA_ID_FORCE_VALUE));
        double const miRange(iter.GetNewDoubleValue(CRITERIA_ID_MEASURE_IRANGE));
        double vClampMin(iter.GetOldDoubleValue(CRITERIA_ID_VCLAMP_MIN_CACHE));
        double const vClampMinPrev(vClampMin);
        if (isValidVclampmin)
            vClampMin = iter.GetNewDoubleValue(CRITERIA_ID_VCLAMP_MIN);
        double vClampMax(iter.GetOldDoubleValue(CRITERIA_ID_VCLAMP_MAX_CACHE));
        double const vClampMaxPrev(vClampMax);
        if (isValidVclampmax)
            vClampMax = iter.GetNewDoubleValue(CRITERIA_ID_VCLAMP_MAX);
 
        Core::Register& reg(iter.GetRegister());
        setMIRange(reg, miRange);
        if (vClampMax != vClampMaxPrev || vClampMin != vClampMinPrev)
            setVClamp(reg, vClampMax, vClampMin);
        forceCurrent(reg, iForce);
        setFIFVMode(reg, VI_FORCE_I);
        appendBusyStatus(reg, "PE_BUSY", Core::HwStatus::IsClear, 10000);
    }
} // setForceIWithClamps()

void PD3x_PR_FORCEI_SETUP_DIAG::setForceIWithClamps(
    const utl_IPinML& pins,
    const UTL_VI_FORCEI_SETUP_STRUCT& st)
{
    // Convert the user range to an actual one, because that's what's in the cache.
    // Since there is only 4mA force current range, the default range (4mA) will be used.
 
    bool const isValidVclampmin(st.Vclampmin != UTL_VOID);
    bool const isValidVclampmax(st.Vclampmax != UTL_VOID);

    // Create the serializer object by giving it a reference to the criteria
    // and hand it the user M1D values:
    UTL_SERIALIZER serializer (pins, m_Criteria);
    serializer.SetDouble(CRITERIA_ID_FORCE_VALUE, st.Iforce);
    if (isValidVclampmin)
        serializer.SetDouble (CRITERIA_ID_VCLAMP_MIN, st.Vclampmin);
    if (isValidVclampmax)
        serializer.SetDouble (CRITERIA_ID_VCLAMP_MAX, st.Vclampmax);

    UTL_SERIALIZER_PHX_ITER iter(serializer, true);
    for (iter.Begin(); !iter.End(); ++iter) {
        // Get values from the serializer iterator. The New values are the input
        // parameters and the Old values are the previouis settings from the
        // property cache.
        double const iForce(iter.GetNewDoubleValue(CRITERIA_ID_FORCE_VALUE));
        double vClampMin(iter.GetOldDoubleValue(CRITERIA_ID_VCLAMP_MIN_CACHE));
        double const vClampMinPrev(vClampMin);
        if (isValidVclampmin)
            vClampMin = iter.GetNewDoubleValue(CRITERIA_ID_VCLAMP_MIN);
        double vClampMax(iter.GetOldDoubleValue(CRITERIA_ID_VCLAMP_MAX_CACHE));
        double const vClampMaxPrev(vClampMax);
        if (isValidVclampmax)
            vClampMax = iter.GetNewDoubleValue(CRITERIA_ID_VCLAMP_MAX);
 
        Core::Register& reg(iter.GetRegister());
        if (vClampMax != vClampMaxPrev || vClampMin != vClampMinPrev)
            setVClamp(reg, vClampMax, vClampMin);
        forceCurrent(reg, iForce);
        setFIFVMode(reg, VI_FORCE_I);
        appendBusyStatus(reg, "PE_BUSY", Core::HwStatus::IsClear, 10000);
    }
} // setForceIWithClamps()

void PD3x_PR_FORCEI_SETUP::setVClamps(
    const utl_IPinML& pins,
    const UTL_VI_FORCEI_SETUP_STRUCT& st)
{
#ifdef TIME_DEBUG
    Region_Timer rt ("FORCEI_SETUP::setVClamps", __FILE__, __LINE__, "M1D");
#endif
    bool const isValidVclampmin(st.Vclampmin != UTL_VOID);
    bool const isValidVclampmax(st.Vclampmax != UTL_VOID);

    UTL_SERIALIZER serializer (pins, m_Criteria);
    if (isValidVclampmin)
        serializer.SetDouble (CRITERIA_ID_VCLAMP_MIN, st.Vclampmin);
    if (isValidVclampmax)
        serializer.SetDouble (CRITERIA_ID_VCLAMP_MAX, st.Vclampmax);

    UTL_SERIALIZER_PHX_ITER iter(serializer, true);
    for (iter.Begin(); !iter.End(); ++iter) {
        // Get values from the serializer iterator. The New values are the input
        // parameters and the Old values are the previouis settings from the
        // property cache.
        double vClampMin(iter.GetOldDoubleValue(CRITERIA_ID_VCLAMP_MIN_CACHE));
        if (isValidVclampmin)
            vClampMin = iter.GetNewDoubleValue(CRITERIA_ID_VCLAMP_MIN);
        double vClampMax(iter.GetOldDoubleValue(CRITERIA_ID_VCLAMP_MAX_CACHE));
        if (isValidVclampmax)
            vClampMax = iter.GetNewDoubleValue(CRITERIA_ID_VCLAMP_MAX);

        Core::Register& reg(iter.GetRegister());
        setVClamp(reg, vClampMax, vClampMin);
        appendBusyStatus(reg, "PE_BUSY", Core::HwStatus::IsClear, 10000);
    }
} // setVClamps()

// used with setForceIWithRange() or setForceIWithClamps()
void PD3x_PR_FORCEI_SETUP::getActualIForce(
    utl_IPinML const &pins,
    UTL_VI_FORCEI_SETUP_STRUCT const &st,
    FloatM1D &actIForceM1D)
{
    if (st.Iforce.GetDataConfig() == SV_SCALAR_S) {
        actIForceM1D = promoteIValue(st.Iforce.GetScalarValue());
    } else {
        utl_IPinMLIter      pinItr;
        // Need to ensure the scalar nature is reflected in the SV.
        double              firstActIForce(MAXDOUBLE);
        bool                isActIForceScalar(true);
        utl_IRWFloatM1DIter actIForceItr(actIForceM1D, pinItr);
        utl_IRFloatM1DIter  iForceItr(st.Iforce, pinItr);
        for (pinItr = pins.Begin(); !pinItr.End(); pinItr++)
        {
            // make sure the minimum of the absolute value of iForce is bigger or equal to 10uA
            *actIForceItr = promoteIValue(*iForceItr);
            if (firstActIForce == MAXDOUBLE) {
                firstActIForce = *actIForceItr;
            } else if (firstActIForce != (*actIForceItr)) {
                isActIForceScalar = false;
            }
        }
        if (isActIForceScalar) {
            actIForceM1D = firstActIForce;
        }
    }
}

bool PD3x_PR_FORCEI_SETUP::validateVClamps(
    const utl_IPinML& pins,
    const UTL_VI_FORCEI_SETUP_STRUCT& st) const
{
    ComplianceModeM1D complianceModeM1D;
    RuntimeManager::Reference().getComplianceMode(pins, complianceModeM1D);
    utl_IPinMLIter pinItr;

    // both Vclampmin and Vclampmax are available
    if (st.Vclampmin != UTL_VOID && st.Vclampmax != UTL_VOID) {
        if (complianceModeM1D.GetDataConfig() == SV_SCALAR_S &&
            st.Vclampmin.GetDataConfig()      == SV_SCALAR_S &&
            st.Vclampmax.GetDataConfig()      == SV_SCALAR_S)
        {
            const ComplianceModeS cpm(complianceModeM1D.GetScalarValue());
            double const vClampMin(st.Vclampmin.GetScalarValue());
            double const vClampMax(st.Vclampmax.GetScalarValue());
            double const minClamp(cpm == COMPLIANCE_MODE_12p5V ? MIN_VCLAMP_CPM_12p5V : MIN_VCLAMP_CPM_25V);
            double const maxClamp(cpm == COMPLIANCE_MODE_12p5V ? MAX_VCLAMP_CPM_12p5V : MAX_VCLAMP_CPM_25V);

            // validate Vclampmin section
            if (vClampMin < minClamp || vClampMin > maxClamp) {
                // ErrMsg24:
#ifdef PD3x_ERR_MSG
                std::cout << "ErrMsg24" << std::endl;
#endif
                UTL_ReportError(
                    UTL_ERR_PARAMETER_OUT_OF_RANGE, "Voltage clamp min out of compliance clamp limits",
                    *propMgr->GetCurrentPins(), NO_SITES,
                    propMgr->GetPropertyName(VI_PR_VCLAMP_MIN), makeValueWithUnit(vClampMin, "V"),
                    "Min constraint", makeValueWithUnit(minClamp, "V"),
                    "Max constraint", makeValueWithUnit(maxClamp, "V"),
                    __FILE__, __LINE__);
                return false;
            }

            // validate Vclampmax section
            if (vClampMax < minClamp || vClampMax > maxClamp) {
                // ErrMsg25:
#ifdef PD3x_ERR_MSG
                std::cout << "ErrMsg25" << std::endl;
#endif
                UTL_ReportError(
                    UTL_ERR_PARAMETER_OUT_OF_RANGE, "Voltage clamp max out of compliance clamp limits",
                    *propMgr->GetCurrentPins(), NO_SITES,
                    propMgr->GetPropertyName(VI_PR_VCLAMP_MAX), makeValueWithUnit(vClampMax, "V"),
                    "Min constraint", makeValueWithUnit(minClamp, "V"),
                    "Max constraint", makeValueWithUnit(maxClamp, "V"),
                    __FILE__, __LINE__);
                return false;
            }

            // The reason why the code below has been commented are current stack issues, which don't allow creation
            // of new variables, it simply corrupts them(happens only in release version). This has been found working on SPR 152306.
            // Entering sequentially in GDT tool for VmaxClamp and VminClamp the following values: (2;2), (3;3), (4;4), (3) we saw,
            // that GDT allows the last values for VmaxClamp and VminClamp (3;4), which is obviously mistake and happens in this part
            // of code as a result of memory corruption. Replacing the commented code with: if(vClampMax < vClampMin) we managed to
            // have robustness in a current part, but sure the issue (global?) still isn't gone.

            //if ((vClampMax - vClampMin) < MIN_INIT)
            if(vClampMax < vClampMin)
            {
                // ErrMsg26:
#ifdef PD3x_ERR_MSG
                std::cout << "ErrMsg26" << std::endl;
#endif
                UTL_ReportError(
                    UTL_ERR_PARAMETER_OUT_OF_RANGE, "VI_VCLAMP_MAX - VI_VCLAMP_MIN difference out of range",
                    *propMgr->GetCurrentPins(), NO_SITES,
                    propMgr->GetPropertyName(VI_PR_VCLAMP_MIN), makeValueWithUnit(vClampMin, "V"),
                    propMgr->GetPropertyName(VI_PR_VCLAMP_MAX), makeValueWithUnit(vClampMax, "V"),
                    "Min constraint", makeValueWithUnit(MIN_INIT, "V"),
                    __FILE__, __LINE__);
                return false;
            }
        } else {
            utl_IREnumM1DIter  cpmItr(complianceModeM1D, pinItr);
            utl_IRFloatM1DIter vClampMinItr(st.Vclampmin, pinItr);
            utl_IRFloatM1DIter vClampMaxItr(st.Vclampmax, pinItr);
            for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
                double const vClampMin(*vClampMinItr);
                double const vClampMax(*vClampMaxItr);
                double const minClamp(*cpmItr == COMPLIANCE_MODE_12p5V ? MIN_VCLAMP_CPM_12p5V : MIN_VCLAMP_CPM_25V);
                double const maxClamp(*cpmItr == COMPLIANCE_MODE_12p5V ? MAX_VCLAMP_CPM_12p5V : MAX_VCLAMP_CPM_25V);

                // validate Vclampmin section
                if (vClampMin < minClamp || vClampMin > maxClamp) {
                    // ErrMsg24:
#ifdef PD3x_ERR_MSG
                    std::cout << "ErrMsg24" << std::endl;
#endif
                    UTL_ReportError(
                        UTL_ERR_PARAMETER_OUT_OF_RANGE, "Voltage clamp min out of compliance clamp limits",
                        *pinItr,
                        propMgr->GetPropertyName(VI_PR_VCLAMP_MIN), makeValueWithUnit(vClampMin, "V"),
                        "Min constraint", makeValueWithUnit(minClamp, "V"),
                        "Max constraint", makeValueWithUnit(maxClamp, "V"),
                        __FILE__, __LINE__);
                    return false;
                }

                // validate Vclampmax section
                if (vClampMax < minClamp || vClampMax > maxClamp) {
                    // ErrMsg25:
#ifdef PD3x_ERR_MSG
                    std::cout << "ErrMsg25" << std::endl;
#endif
                    UTL_ReportError(
                        UTL_ERR_PARAMETER_OUT_OF_RANGE, "Voltage clamp max out of compliance clamp limits",
                        *pinItr,
                        propMgr->GetPropertyName(VI_PR_VCLAMP_MAX), makeValueWithUnit(vClampMax, "V"),
                        "Min constraint", makeValueWithUnit(minClamp, "V"),
                        "Max constraint", makeValueWithUnit(maxClamp, "V"),
                        __FILE__, __LINE__);
                    return false;
                }

                if ((vClampMax - vClampMin) < MIN_INIT)
                {
                    // ErrMsg27:
#ifdef PD3x_ERR_MSG
                    std::cout << "ErrMsg27" << std::endl;
#endif
                    UTL_ReportError(
                        UTL_ERR_PARAMETER_OUT_OF_RANGE, "VI_VCLAMP_MAX - VI_VCLAMP_MIN difference out of range",
                        *pinItr,                      // pin/site info
                        propMgr->GetPropertyName(VI_PR_VCLAMP_MIN), makeValueWithUnit(vClampMin, "V"),
                        propMgr->GetPropertyName(VI_PR_VCLAMP_MAX), makeValueWithUnit(vClampMax, "V"),
                        "Min constraint", makeValueWithUnit(MIN_INIT, "V"),
                        __FILE__, __LINE__);
                    return false;
                }
            }
        }
    } else if (st.Vclampmin != UTL_VOID) { // only Vclampmin is available
        if (complianceModeM1D.GetDataConfig() == SV_SCALAR_S &&
            st.Vclampmin.GetDataConfig()      == SV_SCALAR_S)
        {
            const ComplianceModeS cpm(complianceModeM1D.GetScalarValue());

            // validate Vclampmin section
            double const vClamp(st.Vclampmin.GetScalarValue());
            double const minClamp(cpm == COMPLIANCE_MODE_12p5V ? MIN_VCLAMP_CPM_12p5V : MIN_VCLAMP_CPM_25V);
            double const maxClamp(cpm == COMPLIANCE_MODE_12p5V ? MAX_VCLAMP_CPM_12p5V : MAX_VCLAMP_CPM_25V);
            if (vClamp < minClamp || vClamp > maxClamp) {
                // ErrMsg24:
#ifdef PD3x_ERR_MSG
                std::cout << "ErrMsg24" << std::endl;
#endif
                UTL_ReportError(
                    UTL_ERR_PARAMETER_OUT_OF_RANGE, "Voltage clamp min out of compliance clamp limits",
                    *propMgr->GetCurrentPins(), NO_SITES,
                    propMgr->GetPropertyName(VI_PR_VCLAMP_MIN), makeValueWithUnit(vClamp, "V"),
                    "Min constraint", makeValueWithUnit(minClamp, "V"),
                    "Max constraint", makeValueWithUnit(maxClamp, "V"),
                    __FILE__, __LINE__);
                return false;
            }
        } else {
            utl_IREnumM1DIter  cpmItr(complianceModeM1D, pinItr);
            utl_IRFloatM1DIter vClampItr(st.Vclampmin, pinItr);
            for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
                double const vClamp(*vClampItr);
                double const minClamp(*cpmItr == COMPLIANCE_MODE_12p5V ? MIN_VCLAMP_CPM_12p5V : MIN_VCLAMP_CPM_25V);
                double const maxClamp(*cpmItr == COMPLIANCE_MODE_12p5V ? MAX_VCLAMP_CPM_12p5V : MAX_VCLAMP_CPM_25V);
                if (vClamp < minClamp || vClamp > maxClamp) {
                    // ErrMsg24:
#ifdef PD3x_ERR_MSG
                    std::cout << "ErrMsg24" << std::endl;
#endif
                    UTL_ReportError(
                        UTL_ERR_PARAMETER_OUT_OF_RANGE, "Voltage clamp min out of compliance clamp limits",
                        *pinItr,
                        propMgr->GetPropertyName(VI_PR_VCLAMP_MIN), makeValueWithUnit(vClamp, "V"),
                        "Min constraint", makeValueWithUnit(minClamp, "V"),
                        "Max constraint", makeValueWithUnit(maxClamp, "V"),
                        __FILE__, __LINE__);
                    return false;
                }
            }
        }
    } else if (st.Vclampmax != UTL_VOID) { // only Vclampmax is avaialble
        if (complianceModeM1D.GetDataConfig() == SV_SCALAR_S &&
            st.Vclampmax.GetDataConfig()      == SV_SCALAR_S)
        {
            const ComplianceModeS cpm(complianceModeM1D.GetScalarValue());
            double const vClamp(st.Vclampmax.GetScalarValue());
            double const minClamp(cpm == COMPLIANCE_MODE_12p5V ? MIN_VCLAMP_CPM_12p5V : MIN_VCLAMP_CPM_25V);
            double const maxClamp(cpm == COMPLIANCE_MODE_12p5V ? MAX_VCLAMP_CPM_12p5V : MAX_VCLAMP_CPM_25V);
            if (vClamp < minClamp || vClamp > maxClamp) {
                // ErrMsg25:
#ifdef PD3x_ERR_MSG
                std::cout << "ErrMsg25" << std::endl;
#endif
                UTL_ReportError(
                    UTL_ERR_PARAMETER_OUT_OF_RANGE, "Voltage clamp max out of compliance clamp limits",
                    *propMgr->GetCurrentPins(), NO_SITES,
                    propMgr->GetPropertyName(VI_PR_VCLAMP_MAX), makeValueWithUnit(vClamp, "V"),
                    "Min constraint", makeValueWithUnit(minClamp, "V"),
                    "Max constraint", makeValueWithUnit(maxClamp, "V"),
                    __FILE__, __LINE__);
                return false;
            }
        } else {
            utl_IREnumM1DIter  cpmItr(complianceModeM1D, pinItr);
            utl_IRFloatM1DIter vClampItr(st.Vclampmax, pinItr);
            for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
                double const vClamp(*vClampItr);
                double const minClamp(*cpmItr == COMPLIANCE_MODE_12p5V ? MIN_VCLAMP_CPM_12p5V : MIN_VCLAMP_CPM_25V);
                double const maxClamp(*cpmItr == COMPLIANCE_MODE_12p5V ? MAX_VCLAMP_CPM_12p5V : MAX_VCLAMP_CPM_25V);
                if (vClamp < minClamp || vClamp > maxClamp) {
                    // ErrMsg25:
#ifdef PD3x_ERR_MSG
                    std::cout << "ErrMsg25" << std::endl;
#endif
                    UTL_ReportError(
                        UTL_ERR_PARAMETER_OUT_OF_RANGE, "Voltage clamp max out of compliance clamp limits",
                        *pinItr,
                        propMgr->GetPropertyName(VI_PR_VCLAMP_MAX), makeValueWithUnit(vClamp, "V"),
                        "Min constraint", makeValueWithUnit(minClamp, "V"),
                        "Max constraint", makeValueWithUnit(maxClamp, "V"),
                        __FILE__, __LINE__);
                    return false;
                }
            }
        }
    }
    return true;
} // validateVClamps(const utl_IPinML& pins, ...

bool PD3x_PR_FORCEI_SETUP::validateIForceAndConnect(
    const utl_IPinML& pins,
    const UTL_VI_FORCEI_SETUP_STRUCT& st) const
{
    bool isDiag(UTL_DRIVER_MANAGER::IsUDSProgram());
    double const minRange(isDiag ? MIN_FI_RANGE_DIAG : MIN_FI_RANGE);
    double const maxRange(isDiag ? MAX_FI_RANGE_DIAG : MAX_FI_RANGE);
    if (st.Iforce.GetDataConfig() == SV_SCALAR_S)
    {
        double const force(st.Iforce.GetScalarValue());

        // TODO: remove this code when FW supports power consumption
        if (!isDiag && (fabs(force) - MAX_IFORCE) > PE_FI_REF_VAL_LSB) {
            cout << "dbg1: force=" << force << ", min=" << MIN_IFORCE << ", max=" << MAX_IFORCE << endl;
            UTL_ReportError(
                UTL_ERR_PARAMETER_OUT_OF_RANGE, "Force current value out of min/max force limits",
                *propMgr->GetCurrentPins(), NO_SITES,
                propMgr->GetPropertyName(VI_PR_IFORCE), makeValueWithUnit(force, "A"),
                "Min constraint", makeValueWithUnit(MIN_IFORCE, "A"),
                "Max constraint", makeValueWithUnit(MAX_IFORCE, "A"),
                __FILE__, __LINE__);
            return false;
        }

        if (force < minRange || force > maxRange) {
            UTL_ReportError(
                UTL_ERR_PARAMETER_OUT_OF_RANGE, "Force current value out of range",
                *propMgr->GetCurrentPins(), NO_SITES,
                propMgr->GetPropertyName(VI_PR_IFORCE), makeValueWithUnit(force, "A"),
                "Min constraint", makeValueWithUnit(minRange, "A"),
                "Max constraint", makeValueWithUnit(maxRange, "A"),
                __FILE__, __LINE__);
            return false;
        }

        utl_IPinMLIter pinItr;
        for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
            VI_CONNECT_MODE const connectMode(PrHsConnectMode->GetCache((*pinItr).GetInstance()));
            if((connectMode == VI_MODE_VM) && (force != 0.0))
            {
                // ErrMsg28:
#ifdef PD3x_ERR_MSG
                std::cout << "ErrMsg28" << std::endl;
#endif
                UTL_ReportError(
                    UTL_ERR_INVALID_CONTEXT, "Cannot force non-zero current if connect mode is in Voltmeter mode",
                    *propMgr->GetCurrentPins(), NO_SITES,
                    propMgr->GetPropertyName(VI_PR_IFORCE), makeValueWithUnit(force, "A"),
                    propMgr->GetPropertyName(VI_PR_HS_CONNECT_MODE), VIConnectModeS(connectMode),
                    __FILE__, __LINE__);
                return false;
            }
        }
    } else {
        utl_IPinMLIter pinItr;
        utl_IRFloatM1DIter forceItr(st.Iforce, pinItr);
        for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
            double const force(*forceItr);
            VI_CONNECT_MODE const connectMode(PrHsConnectMode->GetCache((*pinItr).GetInstance()));

            // TODO: remove this code when FW supports power consumption
            if (!isDiag && (fabs(force) - MAX_IFORCE) > PE_FI_REF_VAL_LSB) {
                cout << "dbg2: force=" << force << ", min=" << MIN_IFORCE << ", max=" << MAX_IFORCE << endl;
                UTL_ReportError(
                    UTL_ERR_PARAMETER_OUT_OF_RANGE, "Force current value out of min/max force limits",
                    *propMgr->GetCurrentPins(), NO_SITES,
                    propMgr->GetPropertyName(VI_PR_IFORCE), makeValueWithUnit(force, "A"),
                    "Min constraint", makeValueWithUnit(MIN_IFORCE, "A"),
                    "Max constraint", makeValueWithUnit(MAX_IFORCE, "A"),
                    __FILE__, __LINE__);
                return false;
            }

            if (force < minRange || force > maxRange) {
                UTL_ReportError(
                    UTL_ERR_PARAMETER_OUT_OF_RANGE, "Force current value out of range",
                    *propMgr->GetCurrentPins(), NO_SITES,
                    propMgr->GetPropertyName(VI_PR_IFORCE), makeValueWithUnit(force, "A"),
                    "Min constraint", makeValueWithUnit(minRange, "A"),
                    "Max constraint", makeValueWithUnit(maxRange, "A"),
                    __FILE__, __LINE__);
                return false;
            }

            if((connectMode == VI_MODE_VM) && (force != 0.0))
            {
                // ErrMsg28:
#ifdef PD3x_ERR_MSG
                std::cout << "ErrMsg28" << std::endl;
#endif
                UTL_ReportError(
                    UTL_ERR_INVALID_CONTEXT, "Cannot force non-zero current if connect mode is in Voltmeter mode",
                    *pinItr,
                    propMgr->GetPropertyName(VI_PR_IFORCE), makeValueWithUnit(force, "A"),
                    propMgr->GetPropertyName(VI_PR_HS_CONNECT_MODE), VIConnectModeS(connectMode),
                    __FILE__, __LINE__);
                return false;
            }
        }
    }
    return true;
}

// validate force current, force current against VM connect mode, force current range,
// and force force current against force current range
bool PD3x_PR_FORCEI_SETUP::validateIForceAndRange(
    const utl_IPinML& pins,
    const UTL_VI_FORCEI_SETUP_STRUCT& st) const
{
    bool isDiag(UTL_DRIVER_MANAGER::IsUDSProgram());
    double const minRange(isDiag ? MIN_FI_RANGE_DIAG : MIN_FI_RANGE);
    double const maxRange(isDiag ? MAX_FI_RANGE_DIAG : MAX_FI_RANGE);
    if (st.Iforce.GetDataConfig() == SV_SCALAR_S && st.Irange.GetDataConfig() == SV_SCALAR_S) {
        double const force(st.Iforce.GetScalarValue());
        double const range(st.Irange.GetScalarValue());
        double const absRange(fabs(range));

        // TODO: remove this code when FW supports power consumption
        if (!isDiag && (fabs(force) - MAX_IFORCE) > PE_FI_REF_VAL_LSB) {
            cout << "dbg3: force=" << force << ", min=" << MIN_IFORCE << ", max=" << MAX_IFORCE << endl;
            UTL_ReportError(
                UTL_ERR_PARAMETER_OUT_OF_RANGE, "Force current value out of min/max force limits",
                *propMgr->GetCurrentPins(), NO_SITES,
                propMgr->GetPropertyName(VI_PR_IFORCE), makeValueWithUnit(force, "A"),
                "Min constraint", makeValueWithUnit(MIN_IFORCE, "A"),
                "Max constraint", makeValueWithUnit(MAX_IFORCE, "A"),
                __FILE__, __LINE__);
            return false;
        }

        if (force < minRange || force > maxRange) {
            UTL_ReportError(
                UTL_ERR_PARAMETER_OUT_OF_RANGE, "Force current value out of range",
                *propMgr->GetCurrentPins(), NO_SITES,
                propMgr->GetPropertyName(VI_PR_IFORCE), makeValueWithUnit(force, "A"),
                "Min constraint", makeValueWithUnit(minRange, "A"),
                "Max constraint", makeValueWithUnit(maxRange, "A"),
                __FILE__, __LINE__);
            return false;
        }

        utl_IPinMLIter pinItr;
        for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
            VI_CONNECT_MODE const connectMode(PrHsConnectMode->GetCache((*pinItr).GetInstance()));
            if((connectMode == VI_MODE_VM) && (force != 0.0))
            {
                // ErrMsg28:
#ifdef PD3x_ERR_MSG
                std::cout << "ErrMsg28" << std::endl;
#endif
                UTL_ReportError(
                    UTL_ERR_INVALID_CONTEXT, "Cannot force non-zero current if connect mode is in Voltmeter mode",
                    *propMgr->GetCurrentPins(), NO_SITES,
                    propMgr->GetPropertyName(VI_PR_IFORCE), makeValueWithUnit(force, "A"),
                    propMgr->GetPropertyName(VI_PR_HS_CONNECT_MODE), VIConnectModeS(connectMode),
                    __FILE__, __LINE__);
                return false;
            }
        }

        if (range < minRange || range > maxRange) {
            UTL_ReportError(
                UTL_ERR_PARAMETER_OUT_OF_RANGE, "Force current range out of limits",
                *propMgr->GetCurrentPins(), NO_SITES,
                propMgr->GetPropertyName(VI_PR_IFORCE_RANGE), makeValueWithUnit(range, "A"),
                "Min constraint", makeValueWithUnit(minRange, "A"),
                "Max constraint", makeValueWithUnit(maxRange, "A"),
                __FILE__, __LINE__);
            return false;
        }

        // validate force against user range
        if ((fabs(force) - absRange) > PE_FI_REF_VAL_LSB) {
            // ErrMsg29:
#ifdef PD3x_ERR_MSG
            std::cout << "ErrMsg29" << std::endl;
#endif
            UTL_ReportError(
                UTL_ERR_PARAMETER_OUT_OF_RANGE, "Force current value out of range",
                *propMgr->GetCurrentPins(), NO_SITES,
                propMgr->GetPropertyName(VI_PR_IFORCE), makeValueWithUnit(force, "A"),
                propMgr->GetPropertyName(VI_PR_IFORCE_RANGE), makeValueWithUnit(range, "A"),
                "Min constraint", makeValueWithUnit(-absRange, "A"),
                "Max constraint", makeValueWithUnit(absRange, "A"),
                __FILE__, __LINE__);
            return false;
        }
    }
    else {
        utl_IPinMLIter pinItr;
        utl_IRFloatM1DIter forceItr(st.Iforce, pinItr);
        utl_IRFloatM1DIter rangeItr(st.Irange, pinItr);
        for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
            double const force(*forceItr);
            double const range(*rangeItr);
            double const absRange(fabs(range));
            VI_CONNECT_MODE const connectMode(PrHsConnectMode->GetCache((*pinItr).GetInstance()));

            // TODO: remove this code when FW supports power consumption
            if (!isDiag && (fabs(force) - MAX_IFORCE) > PE_FI_REF_VAL_LSB) {
                cout << "dbg4: force=" << force << ", min=" << MIN_IFORCE << ", max=" << MAX_IFORCE << endl;
                UTL_ReportError(
                    UTL_ERR_PARAMETER_OUT_OF_RANGE, "Force current value out of min/max force limits",
                    *propMgr->GetCurrentPins(), NO_SITES,
                    propMgr->GetPropertyName(VI_PR_IFORCE), makeValueWithUnit(force, "A"),
                    "Min constraint", makeValueWithUnit(MIN_IFORCE, "A"),
                    "Max constraint", makeValueWithUnit(MAX_IFORCE, "A"),
                    __FILE__, __LINE__);
                return false;
            }

            if (force < minRange || force > maxRange) {
                UTL_ReportError(
                    UTL_ERR_PARAMETER_OUT_OF_RANGE, "Force current value out of range",
                    *propMgr->GetCurrentPins(), NO_SITES,
                    propMgr->GetPropertyName(VI_PR_IFORCE), makeValueWithUnit(force, "A"),
                    "Min constraint", makeValueWithUnit(minRange, "A"),
                    "Max constraint", makeValueWithUnit(maxRange, "A"),
                    __FILE__, __LINE__);
                return false;
            }

            if((connectMode == VI_MODE_VM) && (force != 0.0))
            {
                // ErrMsg28:
#ifdef PD3x_ERR_MSG
                std::cout << "ErrMsg28" << std::endl;
#endif
                UTL_ReportError(
                    UTL_ERR_INVALID_CONTEXT, "Cannot force non-zero current if connect mode is in Voltmeter mode",
                    *pinItr,
                    propMgr->GetPropertyName(VI_PR_IFORCE), makeValueWithUnit(force, "A"),
                    propMgr->GetPropertyName(VI_PR_HS_CONNECT_MODE), VIConnectModeS(connectMode),
                    __FILE__, __LINE__);
                return false;
            }

            if (range < minRange || range > maxRange) {
                UTL_ReportError(
                    UTL_ERR_PARAMETER_OUT_OF_RANGE, "Force current range out of limits",
                    *propMgr->GetCurrentPins(), NO_SITES,
                    propMgr->GetPropertyName(VI_PR_IFORCE_RANGE), makeValueWithUnit(range, "A"),
                    "Min constraint", makeValueWithUnit(minRange, "A"),
                    "Max constraint", makeValueWithUnit(maxRange, "A"),
                    __FILE__, __LINE__);
                return false;
            }

            // validate force against user constrained range
            if ((fabs(force) - absRange) > PE_FI_REF_VAL_LSB) {
                // ErrMsg30:
#ifdef PD3x_ERR_MSG
                std::cout << "ErrMsg30" << std::endl;
#endif
                UTL_ReportError(
                    UTL_ERR_PARAMETER_OUT_OF_RANGE, "Force current value out of range",
                    *pinItr,
                    propMgr->GetPropertyName(VI_PR_IFORCE), makeValueWithUnit(force, "A"),
                    propMgr->GetPropertyName(VI_PR_IFORCE_RANGE), makeValueWithUnit(range, "A"),
                    "Min constraint", makeValueWithUnit(-absRange, "A"),
                    "Max constraint", makeValueWithUnit(absRange, "A"),
                    __FILE__, __LINE__);
                return false;
            }
        }
    }
    return true;
} // validateIForceAndIRange(const utl_IPinML& pins, ...

/*******************************************************
*****               Measure Section                 ****
*******************************************************/

void PD3x_PR_MEASURE_INITIALIZE::Write(const utl_IPinML& pins, const int& value)
{
#ifdef TIME_DEBUG
    Region_Timer rt ("MEASURE_INITIALIZE::Write", __FILE__, __LINE__, "M1D");
#endif
    RuntimeManager &runtimeManager(RuntimeManager::Reference());
    VI_MEASURE_TYPE const type(PrMeasureType->GetInitValue());
    VI_MEASURE_MODE const mode(PrMeasureMode->GetInitValue());
    VI_FILTER_TYPE const filterType(PrMeasureFilterType->GetInitValue());
    double const imRange(PrMeasureIRange->GetInitValue());
    unsigned const samples(PrMeasureSamples->GetInitValue());
    double const period(PrMeasureSamplePeriod->GetInitValue());
    unsigned const avg(PrMeasureAvgCount->GetInitValue());
    double const measTrigDelay(PrMeasTrigDelay->GetInitValue());
    double const minDelay(PrMeasureMinDelay->GetInitValue());
    double const measInvalid(PrMeasureInvalid->GetInitValue());

    utl_IPinMLIter pinItr;
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    for (Core::SegmentRsrcIter segItr(pins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr) {
        utl_IPinML segPins(pins);
        segPins.FilterToTesterBusRsrc(*segItr);
        Core::HWContext::ResourcePusher pushit(hwc, *segItr);
        reg.setResource(*segItr);
        int const slot((*segItr).getSlotId());
        ComplianceModeS cMode;
        runtimeManager.getComplianceMode(slot, cMode);

        // initialize measure voltage range
        setMVRange(reg, *segItr, (cMode == COMPLIANCE_MODE_25V ? MAX_FV_RANGE_CPM_25V : MAX_MV_RANGE_12p5V));
        setMIRange(reg, imRange);
        // initialize current measure mode and default measure current range
        setMIMVMode(reg, type);

        appendBusyStatus(reg, "PE_BUSY", Core::HwStatus::IsClear, 10000);

        // set default measure sample period
        reg.write(SAMPLE_INT, SAMPLE_INT_VAL_WE | ((DEF_SAMPLE_INT_VAL << SAMPLE_INT_VAL_OFFSET) & SAMPLE_INT_VAL)); // 8.19 us

        // set default measure samples and measure average count
        reg.write(TRIG_SIZE, (samples << TRIG_SIZE_VAL_OFFSET) & TRIG_SIZE_VAL);
        reg.write(MEASURE_SIZE, (samples << MEASURE_SIZE_VAL_OFFSET) & MEASURE_SIZE_VAL);
        reg.write(AVG_SIZE, (avg << AVG_SIZE_VAL_OFFSET) & AVG_SIZE_VAL);

        // set default measure trigger delay
        reg.write(TRIG_DLY, TRIG_DLY_EN_WE | TRIG_DLY_VAL_WE);
    }

    ComplianceModeM1D complianceModeM1D;
    runtimeManager.getComplianceMode(pins, complianceModeM1D);
    utl_IREnumM1DIter cpmItr(complianceModeM1D, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
    {
        int const instSeg(indexerSeg->GetPinInstance(*pinItr)); // all params are per seg
        int const inst((*pinItr).GetInstance());
        //int const slot((*pinItr).GetTesterBusResourceItem().getSlotId());
        //std::cout << "slot=" << slot << ", inst=" << inst << ", instSeg=" << instSeg << std::endl;

        if (*cpmItr == COMPLIANCE_MODE_25V) {
            PrMeasureVRange->SetCache (inst, MAX_MV_RANGE_25V);     // 25 V
        } else {
            PrMeasureVRange->SetCache (inst, MAX_MV_RANGE_12p5V);   // 12.5 V
        }
        if (!PrMeasureType->IsRedundant(inst, type))
            PrMeasureType->SetCache(inst, type);
        if (!PrMeasureMode->IsRedundant(inst, mode))
            PrMeasureMode->SetCache(inst, mode);
        if (!PrMeasureFilterType->IsRedundant(inst, filterType))
            PrMeasureFilterType->SetCache(inst, filterType);
        if (!PrMeasureIRange->IsRedundant(inst, imRange))
            PrMeasureIRange->SetCache(inst, imRange);
        if (!PrMeasureInvalid->IsRedundant(inst, measInvalid))
            PrMeasureInvalid->SetCache(inst, measInvalid);
        // per segment
        if (!PrMeasureSamples->IsRedundant(instSeg, samples)) 
            PrMeasureSamples->SetCache(instSeg, samples);
        if (!PrMeasureSamplePeriod->IsRedundant(instSeg, period))
            PrMeasureSamplePeriod->SetCache(instSeg, period);
        if (!PrMeasureAvgCount->IsRedundant(instSeg, avg))
            PrMeasureAvgCount->SetCache(instSeg, avg);
        if (!PrMeasTrigDelay->IsRedundant(instSeg, measTrigDelay))
            PrMeasTrigDelay->SetCache(instSeg, measTrigDelay);
        if (!PrMeasureMinDelay->IsRedundant(instSeg, minDelay))
           PrMeasureMinDelay->SetCache(instSeg, minDelay);
    }
}

/////////////////////////////////////////
// class PD3x_PR_READ_MEASURE_AVERAGE
/////////////////////////////////////////

void PD3x_PR_READ_MEASURE_AVERAGE::Read (const utl_IPinML& pins, FloatM1D& value)
{
#ifdef TIME_DEBUG
    Region_Timer rt ("READ_MEASURE_AVERAGE::Read", __FILE__, __LINE__, "M1D");
#endif
    if (UTL_STORED_STATES_MANAGER::GetStoredStatesManager()->IsSequenceRecording()) {
        UTL_ReportError(
            UTL_ERR_GENERIC_CRITICAL,
            "Read Measure Average not supported in bus sequences.",
            *propMgr->GetCurrentPins(), NO_SITES,
            "Property", this->GetName(),
            __FILE__,
            __LINE__);
        return;
    }
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Resource const &rsrc(pins.GetFilteredTesterBusResource());
    Phoenix::CpiStatusPooler status(hwc, "MEAS_BUSY", TerminateMeasure());
    Core::Resource const &segRsrcTimedOut(status.appendWaitAndCheckTimeout(rsrc, PrTimeout->GetCache() * 1e6)); // segRsrcTimedOut has same lifetime as status
    utl_IPinMLIter pinItr;
    utl_IRWFloatM1DIter valItr(value, pinItr);
    int index(0);

    bool const isSim(Core::TesterBusIf().isSimMode());
    Cosmos::ArrayOfInt dataArr;
    Core::Register &reg(hwc.getRegister());

    for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
        if (segRsrcTimedOut.hasIntersect(segItr.getRsrcId())) { // timedout: set to measure invalid
            // fill in invalid value if timeout on this segment 
            fillInvalidValueForMeasAverage(pins, pinItr, *segItr, valItr);
            continue; // go to next segment or done
        }
        // no timeout, read captured data
        int const numRsrc((*segItr).getNumResourceItems());          
        utl_IPinML segPins(pins);
        segPins.FilterToTesterBusRsrc(*segItr);
        pinItr = segPins.Begin();
        int const instSeg(indexerSeg->GetPinInstance(*pinItr)); // all params are per seg
        int const inst((*pinItr).GetInstance());

        double const measureMinDelay(PrMeasureMinDelay->GetCache(instSeg));
        bool const isMinDelayUsed(measureMinDelay < MAX_MEASURE_MIN_DELAY);
        reg.setResource(segItr.getFirstResourceItem());

        unsigned hwsize(reg.read(MEASURE_CNT));
        if (isSim)
            hwsize = reg.read(TRIG_SIZE) * reg.read(MEASURE_SIZE);
        if (hwsize <= 0) {
            // fill in invalid value if no data is captured on this segment
            fillInvalidValueForMeasAverage(pins, pinItr, *segItr, valItr);
            continue; // go to next segment or done
        }
        unsigned const maxChannelsRead((isMinDelayUsed ? HALF_VI_CHANNELS_PER_BOARD_PD3x : MAX_CHANNELS_PER_BOARD) / NUM_SEGMENTS);

#ifdef DEBUG_PD3x_RW_REG
        {
            std::cout << "********************  PD3x_PR_MEASURE_AVERAGE::Read() **********************" << std::endl;
            std::cout<<"maxChannelsRead = " << maxChannelsRead
                << " hwsize = "<< hwsize
                << " TRIG_SIZE="<<reg.read(TRIG_SIZE)
                << " AVG_SIZE="<<reg.read(AVG_SIZE)
                << " MEAS_SIZE="<<reg.read(MEASURE_SIZE)
                << "\tTRIG_CNT="<<reg.read(TRIG_CNT)
                << " AVG_CNT="<<reg.read(AVG_CNT)
                << " MEAS_CNT="<<reg.read(MEASURE_CNT)<<std::endl;
            std::cout << "********************  End PD3x_PR_MEASURE_AVERAGE::Read() **********************" << std::endl;
        }
#endif
       
        int const hwRawSize(hwsize * maxChannelsRead);
        // retrieve capture
        if (hwRawSize > dataArr.size())
            dataArr.resize(hwRawSize);
        Cosmos::ArrayOfInt rawData(dataArr.getBuffer(), hwRawSize, false);
        reg.write(RDSIZE_ALT,
            RDSIZE_ALT_ENABLE_WE | RDSIZE_ALT_ENABLE |
            RDSIZE_ALT_VAL_WE | ((hwsize << RDSIZE_ALT_VAL_OFFSET) & RDSIZE_ALT_VAL));          
 
        if ((hwsize == 1) && (numRsrc < 16)) {
            for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) // go through all resources of this segment
            {
                // since DDRDAT is per segment, need to reset back to 0 at the begin of each segment
                int const channel(rItr.getInstrRelativeId() % MAX_RESOURCES_PER_SEGMENT);             
                int const chanIndex(isMinDelayUsed ? (channel % 4) + ((channel/8) * 4) : channel);
                Cosmos::ArrayOfInt chanData(&rawData[chanIndex*hwsize], hwsize, false);

                // loop to recover from dma interrupt
                long long TryLimit(3);
                for (int tryCount(TryLimit); tryCount > 0; ) {
                    try {
                        reg.setResource(segItr.getFirstResourceItem());
                        reg.write(DDRDAT_P, chanIndex * MAX_MEASURE_SAMPLES);
                        reg.dmaRead(DDRDAT, chanData); 
                        tryCount = 0; // Good dma, terminate try loop.
                    }
                    catch (LTXC::Cosmos::DmaInterrupt& err) {
                        if (--tryCount <= 0) {
                            err.prependDetail("DmaInterupt retried "+std::to_string(TryLimit)+" times", true);
                            throw err;
                        }
                    }
                    Cosmos::BaseException::clearException();
                }
            } 
        }
        else if (((hwsize <= 10)  && (numRsrc >= 16)) ||
                 ((hwsize <= 100) && (numRsrc >= 180)) ||
                 ((hwsize >= 128) && (numRsrc >= 192)) ||
                 (isMinDelayUsed  && (hwsize >= 128) && (numRsrc > 100))) {
          
            // loop to recover from dma interrupt
            long long TryLimit(3);
            for (int tryCount(TryLimit); tryCount > 0; ) {
                try {
                    reg.setResource(segItr.getFirstResourceItem());
                    reg.write(DDRDAT_P, 0);
                    reg.dmaRead(DDRDAT, rawData); 
                    tryCount = 0; // Good dma, terminate try loop.
                }
                catch (LTXC::Cosmos::DmaInterrupt& err) {
                    if (--tryCount <= 0) {
                        err.prependDetail("DmaInterupt retried "+std::to_string(TryLimit)+" times", true);
                        throw err;
                    }
                }
                Cosmos::BaseException::clearException();
            }
        } else {      
            Core::DmaAccessBuffer dmabuff(reg, numRsrc); // segItr.numItems());
            for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) // go through all resources of this segment
            {
                // since DDRDAT is per segment, need to reset back to 0 at the begin of each segment
                int const channel(rItr.getInstrRelativeId() % MAX_RESOURCES_PER_SEGMENT);
                int const chanIndex(isMinDelayUsed ? ((channel % 4) + ((channel/8) * 4)) : channel);
                dmabuff.write(DDRDAT_P, chanIndex * MAX_MEASURE_SAMPLES);
                Cosmos::ArrayOfInt chanData(&rawData[chanIndex*hwsize], hwsize, false);
                dmabuff.postDmaRead(DDRDAT, chanData);               
            }
            dmabuff.doDma();
            dmabuff.clear();
        }
 
        // fill in value 
        unsigned const avg((PrMeasTrigStateStep->GetCache(instSeg) == CONNECT_ON) ?  PrMeasureAvgCount->GetCache(instSeg) : PrMeasureAvgCount->GetInitValue());
        unsigned const numSamples(PrMeasureSamples->GetCache(instSeg) * avg); // per seg
#ifdef DEBUG_PD3x_RW_REG
        {
            std::cout<<"hwsize= " << hwsize << " numSamples =" << numSamples << " avg = " << avg << std::endl;      
            std::cout<<std::endl;
        }
#endif
        Core::Resource pdPinMode40Rsrcs("PD3x_PIN_MODE_40");
        for (; !pinItr.End(); ++pinItr, ++index) {
            int pinIdx((*pinItr).GetPinIndex());
            // since DDRDAT is per segment, need to reset back to 0 at the begin of each segment
            int const rsrcRelId(pinItr->GetTesterBusResourceItem().getInstrRelativeId() % MAX_RESOURCES_PER_SEGMENT);
            Core::Resource const pinRsrc((*pinItr).GetTesterBusResourceItem());            
            int const inst((*pinItr).GetInstance());
            double const lsb(getMeasLsb(inst));

            int const bound8(rsrcRelId/8);
            unsigned int const idx(isMinDelayUsed ? (((rsrcRelId % 4) + (bound8 * 4)) * hwsize) : (rsrcRelId * hwsize));
            unsigned long datai;

            if (isMinDelayUsed && !pdPinMode40Rsrcs.hasIntersect(pinRsrc)) {
                // ErrMsg37:
                // Not reachable since ErrMsg47 preventing the seting of the measure min delay in the 80-channel mode.
                // Keep this error in case the measure min delay can set in the 80-channel mode.
#ifdef PD3x_ERR_MSG
                std::cout << "ErrMsg37" << std::endl;
#endif
                UTL_ReportError (
                    UTL_ERR_INVALID_PIN, "Invalid pin setup for measure min delay",
                    *pinItr,
                    "Value", makeValueWithUnit(measureMinDelay, "S"),
                    __FILE__, __LINE__);    
                return;
            } else {
                datai = rawData[idx];
#ifdef DEBUG_PD3x_RW_REG
                {
                    std::cout << "datai=0x" << std::hex << datai << std::dec
                        << ", rawData[" << idx << "]=0x" << std::hex << rawData[idx] << std::dec
                        << ", data=" << convertInt2Double(datai, lsb)
                        << ", Data[" << idx << "]=" << convertInt2Double(rawData[idx], lsb)
                        << std::endl;
                }
#endif
                for (unsigned int jdx(idx + hwsize - 1); jdx > idx; --jdx) {
                    datai += static_cast<int>(rawData[jdx]);
#ifdef DEBUG_PD3x_RW_REG
                    {
                        std::cout << "datai=0x" << std::hex << datai << std::dec
                            << ", rawData[" << jdx << "]=0x" << std::hex << rawData[jdx] << std::dec
                            << ", data=" << convertInt2Double(datai, lsb)
                            << ", Data[" << jdx << "]=" << convertInt2Double(rawData[jdx], lsb)
                            << std::endl;
                    }
#endif
                }
                *valItr = convertInt2Double(datai, lsb) / numSamples;

#ifdef DEBUG_PD3x_RW_REG
                {
                    Core::Resource const &rsrc(pinItr->GetTesterBusResourceItem());
                    int const slot(rsrc.getSlotId());
                    std::cout << "slot=" << slot
                        << ", chan=" << (rsrc.getInstrRelativeId() + 1)
                        << ", rawData=0x" << std::hex << datai << dec
                        << ", meas[" << index <<"] = " << *valItr
                        << ", rsrc=" << rsrc
                        << std::endl;
                }
#endif
            }
#ifdef DEBUG_PD3x_RW_REG
            {
                std::ostringstream stm; 
                stm<<" S"<<pinItr->GetBoardSlot()<<" PinIdx="<<pinIdx<<" rsrcRelId="<<rsrcRelId<< " idx="<<idx<<": hw=0x"<<std::hex<<rawData[idx]<<" accum=0x"<<datai<<std::dec<<" / "<<numSamples<<" = "<<(convertInt2Double(datai, lsb) / numSamples)<<" -> "<<(*valItr)<<" hwsize="<<hwsize<<" samples="<<PrMeasureSamples->GetCache(inst)<<" avg="<<PrMeasureAvgCount->GetCache(inst)<<std::endl;
                segItr.getRegisterBus().tracerMark(stm.str());
                std::cout<<stm.str();
            }
#endif
        }
    }
}//read

/////////////////////////////////////////
// class PD3x_PR_READ_MEASURE_SAMPLES
/////////////////////////////////////////

void PD3x_PR_READ_MEASURE_SAMPLES::Read(utl_IPinML const &pins, FloatM2D &value)
{
#ifdef TIME_DEBUG
    Region_Timer rt ("READ_MEASURE_SAMPLES::Read", __FILE__, __LINE__, "M1D");
#endif
    if (UTL_STORED_STATES_MANAGER::GetStoredStatesManager()->IsSequenceRecording()) {
        UTL_ReportError(
            UTL_ERR_GENERIC_CRITICAL,
            "Read Measure Samples not supported in bus sequences.",
            *propMgr->GetCurrentPins(), NO_SITES,
            "Property", this->GetName(),
            __FILE__,
            __LINE__);
        return;
    }
    Core::Resource const &rsrc(pins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Phoenix::CpiStatusPooler status(hwc, "MEAS_BUSY", TerminateMeasure());
    Core::Resource const &segRsrcTimedOut(status.appendWaitAndCheckTimeout(rsrc, PrTimeout->GetCache() * 1e6)); // segRsrcTimedOut has same lifetime as status

    utl_IPinMLIter pinItr;
    bool const isSim(Core::TesterBusIf().isSimMode());
    Cosmos::ArrayOfInt dataArr;
    Core::Register &reg(hwc.getRegister());

    for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
        unsigned const numSamples(value.GetSize(1));                            
        if (segRsrcTimedOut.hasIntersect(segItr.getRsrcId())) { // timed out: set to measure invalid
            // fill in invalid value if timeout on this segment 
            fillInvalidValueForMeasSamples(pins, pinItr, *segItr, value);
            continue; // go to next segment or done
        }
        // no timeout, read capture data 
        int const numRsrc((*segItr).getNumResourceItems());
        utl_IPinML segPins(pins);
        segPins.FilterToTesterBusRsrc(*segItr);
        pinItr = segPins.Begin();
        int const instSeg(indexerSeg->GetPinInstance(*pinItr)); // all params are per seg

        double const measureMinDelay(PrMeasureMinDelay->GetCache(instSeg));
        bool const isMinDelayUsed(measureMinDelay < MAX_MEASURE_MIN_DELAY);
        reg.setResource(segItr.getFirstResourceItem());

        unsigned hwsize(reg.read(MEASURE_CNT));
        if (isSim)
            hwsize = reg.read(TRIG_SIZE) * reg.read(MEASURE_SIZE);
        if (hwsize <= 0) {
            // fill in invalid value if no data is captured on this segment
            fillInvalidValueForMeasSamples(pins, pinItr, *segItr, value);
            continue; // go to next segment or done
        }
        unsigned const arrLimit(numSamples);
        if (hwsize > arrLimit) // limit to user requested num samples
            hwsize = arrLimit;
        unsigned const maxChannelsRead((isMinDelayUsed ? HALF_VI_CHANNELS_PER_BOARD_PD3x : MAX_CHANNELS_PER_BOARD) / NUM_SEGMENTS);
#ifdef DEBUG_PD3x_RW_REG
        {
            std::cout << "********************  PD3x_PR_MEASURE_SAMPLES::Read() **********************" << std::endl;
            std::cout<<"maxChannelsRead = " << maxChannelsRead
                << " hwsize = "<< hwsize
                << " TRIG_SIZE="<<reg.read(TRIG_SIZE)
                << " AVG_SIZE="<<reg.read(AVG_SIZE)
                << " MEAS_SIZE="<<reg.read(MEASURE_SIZE)
                << "\tTRIG_CNT="<<reg.read(TRIG_CNT)
                << " AVG_CNT="<<reg.read(AVG_CNT)
                << " MEAS_CNT="<<reg.read(MEASURE_CNT)<<std::endl;
            std::cout << "********************  End PD3x_PR_MEASURE_SAMPLES::Read() **********************" << std::endl;
        }
#endif 
        int const hwRawSize(hwsize * maxChannelsRead);
        // retrieve capture
        if (hwRawSize > dataArr.size())
            dataArr.resize(hwRawSize);
        Cosmos::ArrayOfInt rawData(dataArr.getBuffer(), hwRawSize, false);      
        reg.write(RDSIZE_ALT,
            RDSIZE_ALT_ENABLE_WE | RDSIZE_ALT_ENABLE |
            RDSIZE_ALT_VAL_WE | ((hwsize << RDSIZE_ALT_VAL_OFFSET) & RDSIZE_ALT_VAL));          

        if ((hwsize == 1) && (numRsrc < 16)) {
            for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) // go through all resources of this segment
            {
                // since DDRDAT is per segment, need to reset back to 0 at the begin of each segment
                int const channel(rItr.getInstrRelativeId() % MAX_RESOURCES_PER_SEGMENT);
                int const chanIndex(isMinDelayUsed ? (channel % 4) + ((channel/8) * 4) : channel);
                Cosmos::ArrayOfInt chanData(&rawData[chanIndex*hwsize], hwsize, false);
              
                // loop to recover from dma interrupt
                long long TryLimit(3);
                for (int tryCount(TryLimit); tryCount > 0; ) {
                    try {
                        reg.setResource(segItr.getFirstResourceItem());

                        reg.write(DDRDAT_P, chanIndex * MAX_MEASURE_SAMPLES);
                        reg.dmaRead(DDRDAT, chanData); 
                        tryCount = 0; // Good dma, terminate try loop.
                    }
                    catch (LTXC::Cosmos::DmaInterrupt& err) {
                        if (--tryCount <= 0) {
                            err.prependDetail("DmaInterupt retried "+std::to_string(TryLimit)+" times", true);
                            throw err;
                        }
                    }
                    Cosmos::BaseException::clearException();
                }
            }
        }
        else if (((hwsize <= 10)  && (numRsrc >= 16)) ||
                 ((hwsize <= 100) && (numRsrc >= 180)) ||
                 ((hwsize >= 128) && (numRsrc >= 192)) ||
                 (isMinDelayUsed  && (hwsize >= 128) && (numRsrc > 100))) { 

            // loop to recover from dma interrupt
            long long TryLimit(3);
            for (int tryCount(TryLimit); tryCount > 0; ) {
                try {
                    reg.setResource(segItr.getFirstResourceItem());
                    reg.write(DDRDAT_P, 0);
                    reg.dmaRead(DDRDAT, rawData);          
                    tryCount = 0; // Good dma, terminate try loop.
                }
                catch (LTXC::Cosmos::DmaInterrupt& err) {
                    if (--tryCount <= 0) {
                        err.prependDetail("DmaInterupt retried "+std::to_string(TryLimit)+" times", true);
                        throw err;
                    }
                }
                Cosmos::BaseException::clearException();
            }
        } else {
            Core::DmaAccessBuffer dmabuff(reg, numRsrc); // segItr.numItems());
            for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) // go through all resources of this segment
            {
                // since DDRDAT is per segment, need to reset back to 0 at the begin of each segment
                const int channel(rItr.getInstrRelativeId() % MAX_RESOURCES_PER_SEGMENT);
                const int chanIndex(isMinDelayUsed ? ((channel % 4) + ((channel/8) * 4)) : channel);
                dmabuff.write(DDRDAT_P, chanIndex * MAX_MEASURE_SAMPLES);
                Cosmos::ArrayOfInt chanData(&rawData[chanIndex*hwsize], hwsize, false);
                dmabuff.postDmaRead(DDRDAT, chanData);               
            }
            dmabuff.doDma();
            dmabuff.clear();
        }
 
        // fill in value
        SITE site(MAX_SUPPORTED_SITES);
        double *valPtr, *valEnd;
#ifdef DEBUG_PD3x_RW_REG
        {
            std::cout<<std::endl;
        }
#endif
        Core::Resource pdPinMode40Rsrcs("PD3x_PIN_MODE_40");
        int index(0);

        unsigned const avgCnt((PrMeasTrigStateStep->GetCache(instSeg) == CONNECT_ON) ?  PrMeasureAvgCount->GetCache(instSeg) : PrMeasureAvgCount->GetInitValue());
        for (; !pinItr.End(); ++pinItr, ++index) {
            Core::Resource pinRsrc((*pinItr).GetTesterBusResourceItem());            
            // since DDRDAT is per segment, need to reset back to 0 at the begin of each segment
            int const rsrcRelId(pinItr->GetTesterBusResourceItem().getInstrRelativeId() % MAX_RESOURCES_PER_SEGMENT);
            int const bound8(rsrcRelId/8);
            unsigned int idx(isMinDelayUsed ? (((rsrcRelId % 4) + (bound8 * 4)) * hwsize) : (rsrcRelId * hwsize));
            SITE sitel(pinItr->GetSite());
            unsigned const jdxOffset(pinItr->GetPinIndex() * numSamples);
            if (sitel != site) {
                FloatS2DRef tmpRef(value[sitel]);
                tmpRef.GetPointers(valPtr, valEnd);
                site = sitel;
#ifdef DEBUG_PD3x_RW_REG
                {
                    std::cout<<std::endl<<" site="<<sitel
                        <<" tmpRef("<<tmpRef.GetSize() <<","<<tmpRef.GetSize(1)<<","
                        <<tmpRef.GetSize(2)<<") valPtr="<<valPtr<<" valEnd="<<valEnd
                        << "size = " << valEnd-valPtr<<std::endl;
                    for (int l = 0; l < valEnd-valPtr; l++) {
                        if (l%8== 0)
                            std::cout << std::endl;
                        std::cout << "valPtr[" << l <<"] = " << valPtr[l];
                    }
                }
#endif
            }
            unsigned int jdx(jdxOffset);
            if (isMinDelayUsed && !pdPinMode40Rsrcs.hasIntersect(pinRsrc)) {
                // ErrMsg38:
                // Not reachable since ErrMsg47 preventing the seting of the measure min delay in the 80-channel mode.
                // Keep this error in case the measure min delay can set in the 80-channel mode.
#ifdef PD3x_ERR_MSG
                std::cout << "ErrMsg38" << std::endl;
#endif
                UTL_ReportError (
                    UTL_ERR_INVALID_PIN, "Invalid pin setup for measure min delay ",
                    *pinItr,
                    "Value", makeValueWithUnit(measureMinDelay, "S"),
                    __FILE__, __LINE__);    
                return;
            } else {
#ifdef DEBUG_PD3x_RW_REG
                {
                    Core::Resource const &rsrc(pinItr->GetTesterBusResourceItem());
                    int const slot(rsrc.getSlotId());
                    std::cout << "slot=" << slot
                        << ", chan=" << (rsrc.getInstrRelativeId() + 1)
                        << ", rsrc=" << rsrc
                        << std::endl;
                }
#endif
                int const inst((*pinItr).GetInstance());
                double const lsb(getMeasLsb(inst));

                for (; jdx < (jdxOffset + hwsize); ++jdx, ++idx) {
                    valPtr[jdx] = convertInt2Double(rawData[idx], lsb) / avgCnt;

#ifdef DEBUG_PD3x_RW_REG
                    {
                        std::cout << "    rawData[" << idx << "]=0x" << std::hex << rawData[idx] << dec
                            << ", avgCnt = " << avgCnt
                            << ", meas[" << jdx <<"] = " << valPtr[jdx]
                            << std::endl;
                    }
#endif
                }
            }
            //if (hwsize < arrLimit)
            //    std::cout<<" pad";
            if (jdx < (jdxOffset + numSamples)) {
                double const measInvalid(PrMeasureInvalid->GetCache((*pinItr).GetInstance()));
                for (; jdx < (jdxOffset + numSamples); ++jdx) {
                    valPtr[jdx] = measInvalid;
                    //std::cout<<" "<<jdx<<","<<valPtr[jdx];
                }
            }
            //std::cout<<std::endl;
        }
    }
}

/////////////////////////////////////////
// class PD3x_PR_READ_MEASURE_COUNT
/////////////////////////////////////////

void PD3x_PR_READ_MEASURE_COUNT::Read(const utl_IPinML& pins, UnsignedM1D& value)
{
#ifdef DEBUG_PD3x_RW_REG
    std::cout << "READ_MEASURE_COUNT::Read: begin" << std::endl;
#endif
#ifdef TIME_DEBUG
    Region_Timer rt ("READ_MEASURE_COUNT::Read", __FILE__, __LINE__, "M1D");
#endif
    if (UTL_STORED_STATES_MANAGER::GetStoredStatesManager()->IsSequenceRecording()) {
        UTL_ReportError(
            UTL_ERR_GENERIC_CRITICAL,
            "Read Measure Count not supported in bus sequences.",
            *propMgr->GetCurrentPins(), NO_SITES,
            "Property", this->GetName(),
            __FILE__,
            __LINE__);
        return;
    }
    double const timeout(PrTimeout->GetCache());
 
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());

    utl_IPinMLIter pinItr;
    utl_IRWUnsignedM1DIter cntItr(value, pinItr);
 
    Core::DmaAccessBuffer dmabuff(Core::HWContext::getCurrentThreadHWContext().getRegister(), pins.GetNumSRecs());
    for (Core::SegmentRsrcIter segItr(pins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr) {
        utl_IPinML segPins(pins);
        segPins.FilterToTesterBusRsrc(*segItr);
        pinItr = segPins.Begin();
        int const instSeg(indexerSeg->GetPinInstance(*pinItr)); // all params are per seg

        // Push resource into the context for access.
        Core::HWContext::ResourcePusher pushit(hwc, *segItr);
        reg.setResource(*segItr);

        // make sure the ADC measurement is completed before reading the measure count
        unsigned int const usTimeout(static_cast<unsigned int>(static_cast<int>(timeout * 1e6)));
        bool timeoutStatus(waitForAdcMeasure(hwc, reg, *segItr, usTimeout));
        if (timeoutStatus) {
            // ErrMsg39:
            // Not reachable in EUT environment.
#ifdef PD3x_ERR_MSG
            std::cout << "ErrMsg39" << std::endl;
#endif
            UTL_ReportError(
                UTL_ERR_PARAMETER_OUT_OF_RANGE, "ADC measure timeout",
                *propMgr->GetCurrentPins(), NO_SITES,
                UTL_VOID,
                __FILE__, __LINE__);
            return;
        }

#ifdef DEBUG_PD3x_RW_REG
        std::cout<< std::endl
            << "TRIG_SIZE="<<reg.read(TRIG_SIZE)
            << " AVG_SIZE="<<reg.read(AVG_SIZE)
            << " MEAS_SIZE="<<reg.read(MEASURE_SIZE)
            << "\tTRIG_CNT="<<reg.read(TRIG_CNT)
            << " AVG_CNT="<<reg.read(AVG_CNT)
            << " MEAS_CNT="<<reg.read(MEASURE_CNT)<<std::endl;
#endif

        unsigned int samples, avgCnt, trigCnt;
        dmabuff.setResource(segItr.getFirstResourceItem());
        dmabuff.postRead(MEASURE_CNT, samples);
        dmabuff.postRead(AVG_CNT, avgCnt) ;
        dmabuff.postRead(TRIG_CNT, trigCnt);
        dmabuff.doDma();
        dmabuff.clear();
    
        bool const isStepTrig(PrMeasTrigStateStep->GetCache(instSeg) == CONNECT_ON);
        unsigned int const sampleCache(PrMeasureSamples->GetCache(instSeg));
        unsigned int const avgCache(PrMeasureAvgCount->GetCache(instSeg));

        unsigned int const cnt((samples & MEASURE_CNT_VAL) >> MEASURE_CNT_VAL_OFFSET);
        unsigned int const avg((avgCnt & AVG_CNT_VAL) >> AVG_CNT_VAL_OFFSET);
        unsigned int const trig((trigCnt & TRIG_CNT_VAL) >> TRIG_CNT_VAL_OFFSET);

        for ( ; !pinItr.End(); ++pinItr) {
            int const inst((*pinItr).GetInstance());
            VI_MEASURE_MODE const measMode(PrMeasureMode->GetCache(inst));
            bool const isAvgMode(measMode == VI_MEASURE_AVERAGE ? true : false);
            unsigned int const maxAvgCount(MAX_MEASURE_SAMPLES_AVGCOUNT);

            if (hwc.isSimMode()) {
                *cntItr = isAvgMode ? DEF_MEASURE_SAMPLES : sampleCache;

#ifdef DEBUG_PD3x_RW_REG
                std::cout << "READ_MEASURE_COUNT::Read:"
                    << " *cntItr=" << (*cntItr)
                    << std::endl; 
#endif

            } else {
                if (trig >= 1) { // received trigger(s)
                    if (isStepTrig) { // step triggers

#ifdef DEBUG_PD3x_RW_REG
                        std::cout << "Step Trigger:"
                            << " instSeg = " << instSeg
                            << ", inst = " << inst
                            << ", boardChan = " << ((*pinItr).GetBoardChannel())
                            << ", sampleCache x avgCache = " << (sampleCache * avgCache)
                            << ", trig * avg = " << (trig * avg)
                            << ", sampleCach = " << sampleCache
                            << ", avgCache = " << avgCache
                            << ", trig = " << trig
                            << ", avg = " << avg
                            << ", cnt = " << cnt
                            << ", measMode = " << (isAvgMode ? "AVG" : "SAMPLE")
                            << std::endl;
#endif

                        if ((sampleCache * avgCache) != (trig * avg)) {
                            // ErrMsg40:
                            // Not easy to test in the EUT environmnet
#ifdef PD3x_ERR_MSG
                            std::cout << "ErrMsg40" << std::endl;
#endif
                            UTL_ReportError(
                            UTL_ERR_PARAMETER_OUT_OF_RANGE, "ADC measure incorrect step trigger count",
                            *pinItr,
                            UTL_VOID,
                            __FILE__, __LINE__);
                            return;
                        } 
                        *cntItr = isAvgMode ? DEF_MEASURE_SAMPLES : cnt;
                    } else { // start trigger or cpu trigger

#ifdef DEBUG_PD3x_RW_REG
                        std::cout << "Start or CPU Trigger:"
                            << " instSeg = " << instSeg
                            << ", inst = " << inst
                            << ", boardChan = " << ((*pinItr).GetBoardChannel())
                            << ", sampleCache = " << sampleCache
                            << ", avgCache = " << avgCache
                            << ", cnt = " << cnt
                            << ", avg = " << avg
                            << ", trig = " << trig
                            << ", measMode = " << (isAvgMode ? "AVG" : "SAMPLE")
                            << std::endl;
#endif

                        if ((isAvgMode && sampleCache <= maxAvgCount && sampleCache != avg) ||
                            (((isAvgMode && sampleCache > maxAvgCount) || !isAvgMode) && sampleCache != cnt)) {

                            // ErrMsg41:
                            // Not easy to test in the EUT environment
#ifdef PD3x_ERR_MSG
                            std::cout << "ErrMsg41" << std::endl;
#endif
                            UTL_ReportError(
                                UTL_ERR_PARAMETER_OUT_OF_RANGE, "ADC measure incorrect start or CPU trigger count",
                                *pinItr,
                                UTL_VOID,
                                __FILE__, __LINE__);
                            return;
                        }
                        *cntItr = isAvgMode ? DEF_MEASURE_SAMPLES : cnt;
                    }
                } else { // no trigger received
                    *cntItr = 0;
                }
            }
        }
    }
#ifdef DEBUG_PD3x_RW_REG
    std::cout << "READ_MEASURE_COUNT::Read: end" << std::endl;
#endif
}

/////////////////////////////////////////
// class PD3x_PR_MEASURE_SETUP
/////////////////////////////////////////

class PD3x_PR_MEASURE_SETUP : public UTL_PROPERTY_STRUCT_PINML
{
public:

    enum MeasureSetupCriteria
    {
        CRITERIA_ID_MEAS_TYPE,                  // new value for measeType value
        CRITERIA_ID_MEAS_MODE,                  // new value for measMode  value
        CRITERIA_ID_MEAS_RANGE,                 // new value for actV/IRange value
    };

    enum MeasureRangeCriteria
    {
        CRITERIA_ID_RMEAS_RANGE,       // new value for actVRange value
        CRITERIA_ID_RFORCETYPE,        // new value for forceType value
    };

    UTL_SERIALIZE_CRITERIA StartMeasureVCriteria;
    UTL_SERIALIZE_CRITERIA StartMeasureICriteria;
    UTL_SERIALIZE_CRITERIA MeasureVAverageCriteria;
    UTL_SERIALIZE_CRITERIA MeasureVSamplesCriteria;
    UTL_SERIALIZE_CRITERIA MeasureIAverageCriteria;
    UTL_SERIALIZE_CRITERIA MeasureISamplesCriteria;
    UTL_SERIALIZE_CRITERIA SetVRangeCriteria;
    UTL_SERIALIZE_CRITERIA SetIRangeCriteria;

    PD3x_PR_MEASURE_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags,
        UTL_PROPERTY *prMeasureType,
        UTL_PROPERTY *prMeasureMode,
        UTL_PROPERTY *prMeasureVRange,
        UTL_PROPERTY *prMeasureIRange,
        UTL_PROPERTY *prForceType)
        :
        UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags),
        StartMeasureVCriteria(false),
        StartMeasureICriteria(false),
        MeasureVAverageCriteria(false),
        MeasureVSamplesCriteria (false),
        MeasureIAverageCriteria(false),
        MeasureISamplesCriteria (false)
    {
        // Configure the serialization criteria for StartMeasureV
        StartMeasureVCriteria.AddInt      (CRITERIA_ID_MEAS_TYPE,          UTL_CRITERION_CONSTANT, prMeasureType, VI_MEASURE_V);
        StartMeasureVCriteria.AddInt      (CRITERIA_ID_MEAS_MODE,          UTL_CRITERION_SCALAR,   prMeasureMode);
        StartMeasureVCriteria.AddDouble   (CRITERIA_ID_MEAS_RANGE,         UTL_CRITERION_SCALAR,   prMeasureVRange);

        // Configure the serialization criteria for StartMeasureI
        StartMeasureICriteria.AddInt      (CRITERIA_ID_MEAS_TYPE,          UTL_CRITERION_CONSTANT, prMeasureType, VI_MEASURE_I);
        StartMeasureICriteria.AddInt      (CRITERIA_ID_MEAS_MODE,          UTL_CRITERION_SCALAR,   prMeasureMode);
        StartMeasureICriteria.AddDouble   (CRITERIA_ID_MEAS_RANGE,         UTL_CRITERION_SCALAR,   prMeasureIRange);

        // Configure the serialization criteria for MeasureVAverage
        MeasureVAverageCriteria.AddInt      (CRITERIA_ID_MEAS_TYPE,          UTL_CRITERION_CONSTANT,   prMeasureType, VI_MEASURE_V);
        MeasureVAverageCriteria.AddInt      (CRITERIA_ID_MEAS_MODE,          UTL_CRITERION_CONSTANT,   prMeasureMode, VI_MEASURE_AVERAGE);
        MeasureVAverageCriteria.AddDouble   (CRITERIA_ID_MEAS_RANGE,         UTL_CRITERION_SCALAR,     prMeasureVRange);

        // Configure the serialization criteria for MeasureVSamples
        MeasureVSamplesCriteria.AddInt      (CRITERIA_ID_MEAS_TYPE,          UTL_CRITERION_CONSTANT,   prMeasureType, VI_MEASURE_V);
        MeasureVSamplesCriteria.AddInt      (CRITERIA_ID_MEAS_MODE,          UTL_CRITERION_CONSTANT,   prMeasureMode, VI_MEASURE_SAMPLES);
        MeasureVSamplesCriteria.AddDouble   (CRITERIA_ID_MEAS_RANGE,         UTL_CRITERION_SCALAR,     prMeasureVRange);

        // Configure the serialization criteria for MeasureIAverage
        MeasureIAverageCriteria.AddInt      (CRITERIA_ID_MEAS_TYPE,          UTL_CRITERION_CONSTANT,   prMeasureType, VI_MEASURE_I);
        MeasureIAverageCriteria.AddInt      (CRITERIA_ID_MEAS_MODE,          UTL_CRITERION_CONSTANT,   prMeasureMode, VI_MEASURE_AVERAGE);
        MeasureIAverageCriteria.AddDouble   (CRITERIA_ID_MEAS_RANGE,         UTL_CRITERION_SCALAR,     prMeasureIRange);

        // Configure the serialization criteria for MeasureISamples
        MeasureISamplesCriteria.AddInt      (CRITERIA_ID_MEAS_TYPE,          UTL_CRITERION_CONSTANT,   prMeasureType, VI_MEASURE_I);
        MeasureISamplesCriteria.AddInt      (CRITERIA_ID_MEAS_MODE,          UTL_CRITERION_CONSTANT,   prMeasureMode, VI_MEASURE_SAMPLES);
        MeasureISamplesCriteria.AddDouble   (CRITERIA_ID_MEAS_RANGE,         UTL_CRITERION_SCALAR,     prMeasureIRange);

        // Configure the serialization criteria for SetMeasureVRange
        SetVRangeCriteria.AddDouble (CRITERIA_ID_RMEAS_RANGE, UTL_CRITERION_SCALAR,   prMeasureVRange);

        // Configure the serialization criteria for SetMeasureIRange
        SetIRangeCriteria.AddDouble (CRITERIA_ID_RMEAS_RANGE, UTL_CRITERION_SCALAR,   prMeasureIRange);
        SetIRangeCriteria.AddInt    (CRITERIA_ID_RFORCETYPE,  UTL_CRITERION_SCALAR,   prForceType);
    }

    virtual bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    virtual void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

protected:
    virtual void startMeasure(
        const utl_IPinML& pins,
        const UTL_VI_MEASURE_SETUP_STRUCT& st);
    virtual void startAtomicMeasure(
        const utl_IPinML& pins,
        const UTL_VI_MEASURE_SETUP_STRUCT& st);
    virtual void setMeasureVRange(
        const utl_IPinML& pins,
        const UTL_VI_MEASURE_SETUP_STRUCT& st);
    virtual void setMeasureIRange(
        const utl_IPinML& pins,
        const UTL_VI_MEASURE_SETUP_STRUCT& st);
    virtual void setMeasureSamples(
        const utl_IPinML& pins,
        const UnsignedM1D &value);
    virtual void setMeasureAvgCount(
        const utl_IPinML& pins,
        const UnsignedM1D &value);
    virtual void measureAvgSamples(
        const utl_IPinML& pins,
        const UTL_VI_MEASURE_SETUP_STRUCT& st);
    virtual void performMeasure(
        const utl_IPinML& pins,
        const VIMeasureModeM1D& measMode);
    virtual void performMeasure(
        const utl_IPinML& pins,
        const VI_MEASURE_MODE& mode);
    virtual void setMeasurePeriod(utl_IPinML const &pins,
        FloatM1D const &delay,
        FloatM1D const &minDelay);
    virtual void setMeasure(
        Core::HWContext &hwc,
        UTL_SERIALIZER_PHX_ITER & iter,
        VI_MEASURE_TYPE measType,
        VI_MEASURE_MODE measMode,
        double const & actualMeasRange);
    virtual void setMeasure(
        Core::HWContext &hwc,
        const utl_PinSRec & pin,
        VI_MEASURE_TYPE measType,
        VI_MEASURE_MODE measMode,
        double const & actualMeasRange);
    virtual void getActMeasRange( // use with startMeasure()
        const utl_IPinML& pins,
        const UTL_VI_MEASURE_SETUP_STRUCT & st,
        VI_MEASURE_TYPE measType,
        FloatM1D & actMeasRangeM1D);
    virtual void getActMeasIRange( // use with setMeasureIRange()
        const utl_IPinML& pins,
        const UTL_VI_MEASURE_SETUP_STRUCT & st,
        FloatM1D & actMeasRangeM1D);

    virtual bool validateMeasureDelay(const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT & st) const;
    virtual bool validateMeasureVRange(const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT & st) const;
};

class PD3x_PR_MEASURE_SETUP_DIAG : public PD3x_PR_MEASURE_SETUP
{
public:
    PD3x_PR_MEASURE_SETUP_DIAG(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags,
        UTL_PROPERTY *prMeasureType,
        UTL_PROPERTY *prMeasureMode,
        UTL_PROPERTY *prMeasureVRange,
        UTL_PROPERTY *prMeasureIRange,
        UTL_PROPERTY *prForceType)
        :
        PD3x_PR_MEASURE_SETUP(propertyId, usageFlags, prMeasureType, prMeasureMode, prMeasureVRange, prMeasureIRange, prForceType)
        {
        }
protected:
    virtual void startMeasure(
        const utl_IPinML& pins,
        const UTL_VI_MEASURE_SETUP_STRUCT& st);
    virtual void getActMeasRange( // use with diag startMeasure()
        const utl_IPinML& pins,
        const UTL_VI_MEASURE_SETUP_STRUCT & st,
        VI_MEASURE_TYPE measType,
        UTL_VI_TRIGGER_CONNECT_TASK & connectTask,
        CONNECT_STATE & connectState,
        FloatM1D & actMeasRangeM1D);
};

bool PD3x_PR_MEASURE_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_VI_MEASURE_SETUP_STRUCT& st((const UTL_VI_MEASURE_SETUP_STRUCT&)value);
    switch (st.Task) {
    case UTL_VI_MEASURE_START_TASK: {
        // here we need to check the pin and make sure they are from the same board.
        VIMeasureTypeM1D measType( pins.GetNumPins(), VIMeasureTypeM(st.MeasType));
        // call all validates even if one fails
        bool isPass(true);
        isPass &= propMgr->ValidateProperty(VI_PR_MEASURE_TYPE, pins, measType);
        isPass &= propMgr->ValidateProperty(VI_PR_MEASURE_MODE, pins, st.MeasMode);
        if (st.MeasType == VI_MEASURE_I) {
            isPass &= propMgr->ValidateProperty(VI_PR_MEASURE_IRANGE, pins, st.Range);
        } else {
            isPass &= validateMeasureVRange(pins, st);
        }
        isPass &= propMgr->ValidateProperty(VI_PR_MEASURE_SAMPLES, pins, st.Samples);
        // The the property manager validation fails if 5us passed in from TestTool since it is little less then 5us.
        // Need a special/local validation to fix this issue
        isPass &= validateMeasureDelay(pins, st);
        if (st.SamplesAverageCount != UTL_VOID) {
            isPass &= propMgr->ValidateProperty(VI_PR_MEASURE_SAMPLES_AVERAGE_COUNT, pins, st.SamplesAverageCount);
        }
        if (!isPass)
            return false;
        break;
    }
    case UTL_VI_ATOMIC_MEASURE_START_TASK: {
        VIMeasureTypeM1D measType(pins.GetNumPins(), VIMeasureTypeM(st.MeasType));
        // call all validates even if one fails
        bool isPass(true);
        isPass &= propMgr->ValidateProperty(VI_PR_MEASURE_TYPE, pins, measType);
        isPass &= propMgr->ValidateProperty(VI_PR_MEASURE_MODE, pins, st.MeasMode);
        if (!isPass)
            return false;
        break;
    }
    case UTL_VI_MEASURE_VRANGE_TASK:
        if (!validateMeasureVRange(pins, st))
            return false;
        break;
    case UTL_VI_MEASURE_IRANGE_TASK:
        if (!propMgr->ValidateProperty(VI_PR_MEASURE_IRANGE, pins, st.Range))
            return false;
        break;
    case UTL_VI_MEASURE_SAMPLES_TASK:
        if (!propMgr->ValidateProperty(VI_PR_MEASURE_SAMPLES, pins, st.Samples))
            return false;
        break;
    case UTL_VI_MEASURE_DELAY_TASK:
        // The the property manager validation fails if 5us passed in from TestTool since it is little less then 5us.
        // Need a special/local validation to fix this issue
        if (!validateMeasureDelay(pins, st))
            return false;
        break;
    case UTL_VI_MEASURE_SAMPLES_AVERAGE_COUNT_TASK:
        if (!propMgr->ValidateProperty(VI_PR_MEASURE_SAMPLES_AVERAGE_COUNT, pins, st.SamplesAverageCount))
            return false;
        break;
    case UTL_VI_MEASURE_VAVERAGE_TASK:
    case UTL_VI_MEASURE_VSAMPLES_TASK:
    case UTL_VI_MEASURE_IAVERAGE_TASK:
    case UTL_VI_MEASURE_ISAMPLES_TASK:
    case UTL_VI_MEASURE_FILTER_TASK:
    case UTL_VI_MEASURE_START_DIFF_TASK:
        break; // no supported but no fault
    default:
        // ErrMsg42:
#ifdef PD3x_ERR_MSG
        std::cout << "ErrMsg42" << std::endl;
#endif
        UTL_ReportError(
            UTL_ERR_INVALID_PARAMETER, "Unsupported API (PD3x_PR_MEASURE_SETUP)",
            *propMgr->GetCurrentPins(), NO_SITES,
            "Task", IntS(st.Task),
            __FILE__, __LINE__);
        return false;
    }
    return true;
}

void PD3x_PR_MEASURE_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
#ifdef TIME_DEBUG
    Region_Timer rt ("MEASURE_SETUP::Write", __FILE__, __LINE__, "M1D");
#endif
    const UTL_VI_MEASURE_SETUP_STRUCT& st((const UTL_VI_MEASURE_SETUP_STRUCT&)value);
    utl_IPinMLIter pinItr;

    switch (st.Task) {
    case UTL_VI_MEASURE_START_TASK:
        if (st.Delay != UTL_VOID) {
            // no need to care about min delay in VI.StartMeasure() since it doesn't have minDelay parameter
            // if (st.MinDelay != UTL_VOID)
            //    setMeasurePeriod(pins, st.Delay, st.MinDelay);
            // else {
                FloatM1D minDelayM1D (pins.GetNumPins(), DEF_MEASURE_MIN_DELAY);  // Default to 320 channel mode if not set
                setMeasurePeriod(pins, st.Delay, minDelayM1D);
            // }
        }
        if (st.SamplesAverageCount != UTL_VOID)
            setMeasureAvgCount(pins, st.SamplesAverageCount); // cache only
        setMeasureSamples(pins, st.Samples); // cache only
        startMeasure(pins, st);
        break;
    case UTL_VI_ATOMIC_MEASURE_START_TASK:
        startAtomicMeasure(pins, st);
        break;
    case UTL_VI_MEASURE_VRANGE_TASK:
        setMeasureVRange(pins, st);
        break;
    case UTL_VI_MEASURE_IRANGE_TASK:
        setMeasureIRange(pins, st);
        break;
    case UTL_VI_MEASURE_SAMPLES_TASK:
        setMeasureSamples(pins, st.Samples);
        break;
    case UTL_VI_MEASURE_DELAY_TASK:
    {
        if (st.Delay != UTL_VOID) {
            if (st.MinDelay != UTL_VOID)
                setMeasurePeriod(pins, st.Delay, st.MinDelay);
            else {
                FloatM1D minDelayM1D (pins.GetNumPins(), DEF_MEASURE_MIN_DELAY);  // Default to 320 channel mode if not set
                setMeasurePeriod(pins, st.Delay, minDelayM1D);
            }
        }
        break;
    }
    case UTL_VI_MEASURE_VAVERAGE_TASK:
    case UTL_VI_MEASURE_VSAMPLES_TASK:
    case UTL_VI_MEASURE_IAVERAGE_TASK:
    case UTL_VI_MEASURE_ISAMPLES_TASK:
        measureAvgSamples(pins, st);
        break;
    case UTL_VI_MEASURE_SAMPLES_AVERAGE_COUNT_TASK:
        if (st.SamplesAverageCount != UTL_VOID)
            setMeasureAvgCount(pins, st.SamplesAverageCount); // cache only
        break;
    case UTL_VI_MEASURE_FILTER_TASK:
    case UTL_VI_MEASURE_START_DIFF_TASK:
    case UTL_VI_ATOMIC_MEASURE_START_DIFF_TASK:
    case UTL_VI_MEASURE_VDIFF_AVERAGE_TASK:
    case UTL_VI_MEASURE_VDIFF_SAMPLES_TASK:
    default:
        break; // no supported but no fault
    }//switch
}//write

// used with startMeasure()
void PD3x_PR_MEASURE_SETUP::getActMeasRange(
    const utl_IPinML& pins,
    const UTL_VI_MEASURE_SETUP_STRUCT & st,
    VI_MEASURE_TYPE measType,
    FloatM1D & actMeasRangeM1D)
{
    utl_IPinMLIter pinItr;
    double actMeasRange(0.0);
    if (measType == VI_MEASURE_V) { // measure voltage range
        ComplianceModeM1D complianceModeM1D;
        RuntimeManager::Reference().getComplianceMode(pins, complianceModeM1D);
        if (complianceModeM1D.GetDataConfig() == SV_SCALAR_S && st.Range.GetDataConfig() == SV_SCALAR_S) {
            ComplianceModeS const cpm(complianceModeM1D.GetScalarValue());
            double const measRange(st.Range.GetScalarValue());
            promoteMVRange(static_cast<ComplianceMode> (cpm), measRange, actMeasRange);
            actMeasRangeM1D = actMeasRange;
        } else {
            double              firstRange(MAXDOUBLE);
            bool                isRangeScalar(true);
            utl_IREnumM1DIter   cpmItr(complianceModeM1D, pinItr);
            utl_IRWFloatM1DIter actMeasRangeItr(actMeasRangeM1D, pinItr);
            utl_IRFloatM1DIter  measRangeItr(st.Range, pinItr);
            for (pinItr = pins.Begin(); !pinItr.End(); pinItr++)
            {
                promoteMVRange(static_cast<ComplianceMode> (*cpmItr), *measRangeItr, actMeasRange);
                (*actMeasRangeItr)  = actMeasRange;
                if (firstRange == MAXDOUBLE)
                    firstRange = actMeasRange;
                else if (firstRange != actMeasRange)
                    isRangeScalar = false;
            }
            if (isRangeScalar)
                actMeasRangeM1D = firstRange;
        }
    } else { // measure current range
        double               firstRange(MAXDOUBLE);
        bool                 isRangeScalar(true);
        utl_IRWFloatM1DIter  actMeasRangeItr(actMeasRangeM1D, pinItr);
        utl_IRFloatM1DIter   measRangeItr(st.Range, pinItr);
        for (pinItr = pins.Begin(); !pinItr.End(); pinItr++)
        {
            int const inst((*pinItr).GetInstance());
            VI_FORCE_TYPE const forceType(PrForceType->GetCache(inst));
            if (forceType == VI_FORCE_V) {
                // In FV mode, MI range is promoted to the next available MI range
                promoteMIRange(*measRangeItr, actMeasRange);
            } else {
                // In FI mode, MI range must be the same as the FI range to match with
                // hardware IRx value. Firmware programs IRx to IR3 (4mA) to have more
                // accurate VClamps. Set measure range to the default mi range (4mA).
                actMeasRange = DEF_MI_RANGE;
            }
            (*actMeasRangeItr)  = actMeasRange;
            if (firstRange == MAXDOUBLE)
                firstRange = actMeasRange;
            else if (firstRange != actMeasRange)
                isRangeScalar = false;
        }
        if (isRangeScalar)
            actMeasRangeM1D = firstRange;
    }
}

void PD3x_PR_MEASURE_SETUP::startMeasure(
    const utl_IPinML& pins,
    const UTL_VI_MEASURE_SETUP_STRUCT& st)
{
#ifdef TIME_DEBUG
    Region_Timer rt ("MEASURE_SETUP::startMeasure", __FILE__, __LINE__, "M1D");
#endif
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    FloatM1D        actMeasRangeM1D(pins.GetNumPins());
    utl_IPinMLIter  pinItr;
    MEASURE_METHOD  measMethod(PrMeasureMethod->GetCache());
    VI_MEASURE_TYPE measType(st.MeasType);

    {
#ifdef TIME_DEBUG
    Region_Timer rt ("MEASURE_SETUP::startMeasure_measBusy", __FILE__, __LINE__, "M1D");
#endif
    Core::Resource const &rsrc(pins.GetFilteredTesterBusResource());
    Phoenix::CpiStatusPooler status(hwc, "MEAS_BUSY", TerminateMeasure());
    Core::Resource const &rsrcTimedOut(status.appendWaitAndCheckTimeout(rsrc, PrTimeout->GetCache() * 1e6)); // rsrcTimedOut has same lifetime as status
    if (rsrcTimedOut.any()) {
        // ErrMsg51:
        // cannot test the timeout error message in EUT environment
#ifdef PD3x_ERR_MSG
        std::cout << "ErrMsg51" << std::endl;
#endif
        UTL_ReportError(
            UTL_ERR_PARAMETER_OUT_OF_RANGE, "ADC measure timeout: PD3x_PR_MEASURE_SETUP::startMeasure.",
            *propMgr->GetCurrentPins(), NO_SITES,
            UTL_VOID,
            __FILE__, __LINE__);
        return;
    }
    }

    getActMeasRange(pins, st, measType, actMeasRangeM1D);

    // Setup the serializer:
    UTL_SERIALIZER serializer(pins, (measType == VI_MEASURE_V) ? StartMeasureVCriteria: StartMeasureICriteria);
    serializer.SetInt       (CRITERIA_ID_MEAS_MODE, st.MeasMode);
    serializer.SetDouble    (CRITERIA_ID_MEAS_RANGE, actMeasRangeM1D);

    UTL_SERIALIZER_PHX_ITER iter(serializer, true);
    for (iter.Begin(); !iter.End(); ++iter)
    {
        const double actMeasRange(iter.GetNewDoubleValue(CRITERIA_ID_MEAS_RANGE));
        const VI_MEASURE_MODE measMode((VI_MEASURE_MODE)(iter.GetNewIntValue(CRITERIA_ID_MEAS_MODE)));

        if (iter.GetCurrentMode() == UTL_SERIALIZER_ITER::PARALLEL_GROUPS)
        {
            if (measMethod == MEASURE_PARALLEL){
                setMeasure(
                    hwc,
                    iter,
                    measType,
                    measMode,
                    actMeasRange);
            }
            else if (measMethod == MEASURE_SERIAL) {
                utl_IPinML ipins(iter.GetIPinML());
                for (pinItr = ipins.Begin(); !pinItr.End(); ++pinItr) {
                    setMeasure(
                        hwc,
                        *pinItr,
                        measType,
                        measMode,
                        actMeasRange);
                }
            }
        }
        else // i.e. when the serializer iterator is iterating pins and sites:
        {
            setMeasure(
                hwc,
                iter.GetPinSRec(),
                measType,
                measMode,
                actMeasRange);
        }
    }
    performMeasure(pins, st.MeasMode);
}

// used with diag startMeasure()
void PD3x_PR_MEASURE_SETUP_DIAG::getActMeasRange(
    const utl_IPinML& pins,
    const UTL_VI_MEASURE_SETUP_STRUCT & st,
    VI_MEASURE_TYPE measType,
    UTL_VI_TRIGGER_CONNECT_TASK & connectTask,
    CONNECT_STATE & connectState,
    FloatM1D & actMeasRangeM1D)
{
    ComplianceModeM1D complianceModeM1D;
    utl_IPinMLIter    pinItr;
    if (measType == VI_MEASURE_V)
        RuntimeManager::Reference().getComplianceMode(pins, complianceModeM1D);

    // Convert the measure range. Need to ensure the scalar nature is reflected in the SV.
    double              firstRange(MAXDOUBLE);
    bool                isRangeScalar(true);
    double              actMeasRange(0.0);
    utl_IREnumM1DIter   cpmItr(complianceModeM1D, pinItr);
    utl_IRWFloatM1DIter actMeasRangeItr(actMeasRangeM1D, pinItr);
    utl_IRFloatM1DIter  measRangeItr(st.Range, pinItr);
    utl_IREnumM1DIter   trigConnectStateItr(st.TrigConnectState, pinItr);

    bool firstLoop(true);
    for (pinItr = pins.Begin(); !pinItr.End(); pinItr++)
    {
        if (st.TrigConnectState != UTL_VOID) {
            if (firstLoop) {
                if (*trigConnectStateItr == CONNECT_ON) {
                    connectTask = UTL_VI_MEASURE_TRIGGER_CONNECT_TASK;
                    connectState = CONNECT_ON;
                } else {
                    connectTask = UTL_VI_MEASURE_TRIGGER_DISCONNECT_TASK;
                    connectState = CONNECT_OFF;
                }
                firstLoop = false;
            } else {
                if (*trigConnectStateItr != connectState) {
                    // ErrMsg43:
#ifdef PD3x_ERR_MSG
                    std::cout << "ErrMsg43" << std::endl;
#endif
                    UTL_ReportError(
                        UTL_ERR_INVALID_PARAMETER, "Diag Trigger Connect State must be the same for all pins",
                        *pinItr,
                        UTL_VOID,
                        __FILE__, __LINE__);
                }
            }
        }
        if (measType == VI_MEASURE_V) {
            promoteMVRange(static_cast<ComplianceMode> (*cpmItr), *measRangeItr, actMeasRange);
        } else {
            promoteMIRange(*measRangeItr, actMeasRange);
        }
        (*actMeasRangeItr) = actMeasRange;
        if (firstRange == MAXDOUBLE) {
            firstRange = actMeasRange;
        } else if (firstRange != actMeasRange)
            isRangeScalar = false;
    }
    if (isRangeScalar) {
        actMeasRangeM1D = firstRange;
    }
}

void PD3x_PR_MEASURE_SETUP_DIAG::startMeasure(
    const utl_IPinML& pins,
    const UTL_VI_MEASURE_SETUP_STRUCT& st)
{
#ifdef TIME_DEBUG
    Region_Timer rt ("MEASURE_SETUP_DIAG::startMeasure", __FILE__, __LINE__, "M1D");
#endif
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    utl_IPinMLIter  pinItr;
    MEASURE_METHOD  measMethod(PrMeasureMethod->GetCache());
    VI_MEASURE_TYPE measType(st.MeasType);
    UTL_VI_TRIGGER_CONNECT_TASK connectTask(UTL_VI_MEASURE_TRIGGER_DISCONNECT_TASK);
    CONNECT_STATE   connectState(CONNECT_OFF);
    FloatM1D        actMeasRangeM1D(pins.GetNumPins());

    getActMeasRange(pins, st, measType, connectTask, connectState, actMeasRangeM1D); 

    // the sync trigger is connected or sync trigger is not used
    if (connectState == CONNECT_ON || st.TrigConnectState == UTL_VOID) {
        // Setup the serializer:
        UTL_SERIALIZER serializer(pins, (measType == VI_MEASURE_V) ? StartMeasureVCriteria: StartMeasureICriteria);
        serializer.SetInt       (CRITERIA_ID_MEAS_MODE, st.MeasMode);
        serializer.SetDouble    (CRITERIA_ID_MEAS_RANGE, actMeasRangeM1D);

        UTL_SERIALIZER_PHX_ITER iter(serializer, true);
        for (iter.Begin(); !iter.End(); ++iter)
        {
            const double actMeasRange(iter.GetNewDoubleValue(CRITERIA_ID_MEAS_RANGE));
            const VI_MEASURE_MODE measMode((VI_MEASURE_MODE)(iter.GetNewIntValue(CRITERIA_ID_MEAS_MODE)));

            if (iter.GetCurrentMode() == UTL_SERIALIZER_ITER::PARALLEL_GROUPS)
            {
                if (measMethod == MEASURE_PARALLEL){
                    setMeasure(
                        hwc,
                        iter,
                        measType,
                        measMode,
                        actMeasRange);
                }
                else if (measMethod == MEASURE_SERIAL) {
                    utl_IPinML ipins(iter.GetIPinML());
                    for (pinItr = ipins.Begin(); !pinItr.End(); ++pinItr) {
                        setMeasure(
                            hwc,
                            *pinItr,
                            measType,
                            measMode,
                            actMeasRange);
                    }
                }
            }
            else // i.e. when the serializer iterator is iterating pins and sites:
            {
                setMeasure(
                    hwc,
                    iter.GetPinSRec(),
                    measType,
                    measMode,
                    actMeasRange);
            }
        }
    }
    if (st.TrigConnectState != UTL_VOID) {
        // connect or disconnect the sync trigger
        PrTriggerConnect->Write(
            pins,
            UTL_VI_TRIGGER_CONNECT_STRUCT(
                connectTask,
                st.TrigType,
                "diagSyncRef",
                st.SyncLines));
    }
    // only perform the measurements if the sync trigger is connected or sync trigger is not used
    if (connectState == CONNECT_ON || st.TrigConnectState == UTL_VOID)
        performMeasure(pins, st.MeasMode);
}

void PD3x_PR_MEASURE_SETUP::startAtomicMeasure(
    const utl_IPinML& pins,
    const UTL_VI_MEASURE_SETUP_STRUCT& st)
{
#ifdef TIME_DEBUG
    Region_Timer rt ("MEASURE_SETUP::startAtomicMeasure", __FILE__, __LINE__, "M1D");
#endif
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    utl_IPinMLIter       pinItr;
    MEASURE_METHOD       measMethod(PrMeasureMethod->GetCache());
    VI_MEASURE_TYPE      measType(st.MeasType);

    {
#ifdef TIME_DEBUG
    Region_Timer rt ("MEASURE_SETUP::startAtomicMeasure_measBusy", __FILE__, __LINE__, "M1D");
#endif
    Core::Resource const &rsrc(pins.GetFilteredTesterBusResource());
    Phoenix::CpiStatusPooler status(hwc, "MEAS_BUSY", TerminateMeasure());
    Core::Resource const &rsrcTimedOut(status.appendWaitAndCheckTimeout(rsrc, PrTimeout->GetCache() * 1e6)); // segRsrcTimedOut has same lifetime as status
    if (rsrcTimedOut.any()) {
        // ErrMsg51:
        // cannot test the timeout error message in EUT environment
#ifdef PD3x_ERR_MSG
        std::cout << "ErrMsg51" << std::endl;
#endif
        UTL_ReportError(
            UTL_ERR_PARAMETER_OUT_OF_RANGE, "ADC measure timeout: PD3x_PR_MEASURE_SETUP::startAtomicMeasure.",
            *propMgr->GetCurrentPins(), NO_SITES,
            UTL_VOID,
            __FILE__, __LINE__);
        return;
    }
    }

    // Setup the serializer:
    UTL_SERIALIZER serializer(pins, (measType == VI_MEASURE_V) ? StartMeasureVCriteria: StartMeasureICriteria);
    serializer.SetInt(CRITERIA_ID_MEAS_MODE, st.MeasMode);
    UTL_SERIALIZER_PHX_ITER iter(serializer, true);
    for (iter.Begin(); !iter.End(); ++iter)
    {
        VI_MEASURE_MODE measMode((VI_MEASURE_MODE)(iter.GetNewIntValue(CRITERIA_ID_MEAS_MODE)));
        double actMeasRange(iter.GetOldDoubleValue(CRITERIA_ID_MEAS_RANGE));

        if (iter.GetCurrentMode() == UTL_SERIALIZER_ITER::PARALLEL_GROUPS)
        {
            setMeasure(
                hwc,
                iter,
                measType,
                measMode,
                actMeasRange);
        }
        else // i.e. when the serializer iterator is iterating pins and sites:
        {
            setMeasure(
                hwc,
                iter.GetPinSRec(),
                measType,
                measMode,
                actMeasRange);
        }
    }
    performMeasure(pins, st.MeasMode);
}

void PD3x_PR_MEASURE_SETUP::setMeasureVRange(utl_IPinML const &pins, UTL_VI_MEASURE_SETUP_STRUCT const &st)
{
#ifdef TIME_DEBUG
    Region_Timer rt ("MEASURE_SETUP::setMeasureVRange", __FILE__, __LINE__, "M1D");
#endif

    double actMeasRange(0.0);
    FloatM1D actMeasRangeM1D(pins.GetNumPins());
    ComplianceModeM1D complianceModeM1D;
    RuntimeManager::Reference().getComplianceMode(pins, complianceModeM1D);
    if (complianceModeM1D.GetDataConfig() == SV_SCALAR_S && st.Range.GetDataConfig() == SV_SCALAR_S) {
        ComplianceModeS const cpm(complianceModeM1D.GetScalarValue());
        double const measRange(st.Range.GetScalarValue());
        promoteMVRange(static_cast<ComplianceMode>(cpm), measRange, actMeasRange);
        actMeasRangeM1D = actMeasRange;
    } else {
        utl_IPinMLIter      pinItr;
        double              firstRange(MAXDOUBLE);
        bool                isRangeScalar(true);
        utl_IREnumM1DIter   cpmItr(complianceModeM1D, pinItr);
        utl_IRWFloatM1DIter actMeasRangeItr(actMeasRangeM1D, pinItr);
        utl_IRFloatM1DIter  measRangeItr(st.Range, pinItr);
        for (pinItr = pins.Begin(); !pinItr.End(); pinItr++)
        {
            promoteMVRange(static_cast<ComplianceMode> (*cpmItr), *measRangeItr, actMeasRange);
            (*actMeasRangeItr)  = actMeasRange;
            if (firstRange == MAXDOUBLE)
                firstRange = actMeasRange;
            else if (firstRange != actMeasRange)
                isRangeScalar = false;
        }
        if (isRangeScalar)
            actMeasRangeM1D = firstRange;
    }

    // Setup the serializer:
    UTL_SERIALIZER serializer (pins, SetVRangeCriteria);
    serializer.SetDouble (CRITERIA_ID_RMEAS_RANGE, actMeasRangeM1D);

    UTL_SERIALIZER_PHX_ITER iter(serializer, true);
    for (iter.Begin(); !iter.End(); ++iter)
    {
        actMeasRange = iter.GetNewDoubleValue(CRITERIA_ID_RMEAS_RANGE);

        Core::Register& reg = iter.GetRegister();
        setMVRange(reg, iter.GetResource(), actMeasRange);
        appendBusyStatus(reg, "PE_BUSY", Core::HwStatus::IsClear, 10000);
    }
}

// used with setMeasureIRange()
void PD3x_PR_MEASURE_SETUP::getActMeasIRange(
    utl_IPinML const &pins,
    UTL_VI_MEASURE_SETUP_STRUCT const &st,
    FloatM1D  &actMeasRangeM1D)
{
    utl_IPinMLIter      pinItr;
    // Convert the measure range. Need to ensure the scalar nature is reflected in the SV.
    double              firstRange(MAXDOUBLE);
    bool                isRangeScalar(true);
    double              actMeasRange(0.0);
    utl_IRWFloatM1DIter actMeasRangeItr(actMeasRangeM1D, pinItr);
    utl_IRFloatM1DIter  measRangeItr(st.Range, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); pinItr++)
    {
        int const inst((*pinItr).GetInstance());
        VI_FORCE_TYPE const forceType(PrForceType->GetCache(inst));
        if (forceType == VI_FORCE_V) {
            // In FV mode, MI range is promoted to the next available MI range
            promoteMIRange(*measRangeItr, actMeasRange);
        } else {
            // In FI mode, MI range must be the same as the FI range to match with
            // hardware IRx value. Firmware programs IRx to IR3 (4mA) to have more
            // accurate VClamps. Set measure range to the default mi range (4mA).
            actMeasRange = DEF_MI_RANGE;
        }
        (*actMeasRangeItr)  = actMeasRange;
        if (firstRange == MAXDOUBLE) {
            firstRange = actMeasRange;
        } else if (firstRange != actMeasRange) {
            isRangeScalar = false;
        }
    }
    if (isRangeScalar) {
        actMeasRangeM1D = firstRange;
    }
}

void PD3x_PR_MEASURE_SETUP::setMeasureIRange(utl_IPinML const &pins, UTL_VI_MEASURE_SETUP_STRUCT const &st)
{
#ifdef TIME_DEBUG
    Region_Timer rt ("MEASURE_SETUP::setMeasureIRange", __FILE__, __LINE__, "M1D");
#endif
    FloatM1D actMeasRangeM1D(pins.GetNumPins());
    getActMeasIRange(pins, st, actMeasRangeM1D);

    // Setup the serializer:
    UTL_SERIALIZER serializer (pins, SetIRangeCriteria);
    serializer.SetDouble (CRITERIA_ID_RMEAS_RANGE, actMeasRangeM1D);

    UTL_SERIALIZER_PHX_ITER iter(serializer, true);
    for (iter.Begin(); !iter.End(); ++iter)
    {
        double const actMeasRange(iter.GetNewDoubleValue(CRITERIA_ID_RMEAS_RANGE));

        Core::Register& reg(iter.GetRegister());
        setMIRange(reg, actMeasRange);
        appendBusyStatus(reg, "PE_BUSY", Core::HwStatus::IsClear, 10000);
    }
}

void PD3x_PR_MEASURE_SETUP::setMeasureSamples(const utl_IPinML& pins, const UnsignedM1D &value)
{
#ifdef TIME_DEBUG
    Region_Timer rt ("MEASURE_SETUP::setMeasureSamples", __FILE__, __LINE__, "M1D");
#endif
    Core::Resource rsrcStore;
    unsigned valStore(MAX_MEASURE_SAMPLES);
    // warning: values are per segment; last SetMeasureXxx() wins
    utl_IPinMLIter pinItr;
    utl_IRUnsignedM1DIter valItr(value, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        unsigned const val(*valItr);
        int const instSeg(indexerSeg->GetPinInstance(*pinItr));
        // detect is any value is modified
        if (PrMeasureSamples->IsRedundant(instSeg, val))
            continue; // nothing has changed, nothing to do for this pin
        Core::Resource const &rsrc(pinItr->GetTesterBusResourceItem());
        // Validation of per segment val
        // to ensure that all pins of a segment have the same value per segment
        Core::ResourceId const &segRsrcId(rsrc.getFirstResourceItem().getRegisterBus().getRsrcId()); // unique id for segment
        if (rsrcStore.hasIntersect(segRsrcId) && valStore != MAX_MEASURE_SAMPLES && valStore != val) {
            std::ostringstream msg;
            msg << "Measure Samples value must be mutually exclusive per instrument segment."
                << " Measure Samples " << val
                << " for resource " << rsrc.getName()
                << " does not match measure samples " << valStore
                << " in segment " << rsrcStore.getFirstResourceItem().getRegisterBus().getName();
            // ErrMsg44:
#ifdef PD3x_ERR_MSG
            std::cout << "ErrMsg44" << std::endl;
#endif
            UTL_ReportError(
                UTL_ERR_INVALID_SETUP, msg.str().c_str(),
                *pinItr,
                this->GetName(), value,
                __FILE__, __LINE__);
            return;
        }
        else if (rsrcStore.hasIntersect(segRsrcId)) {
            continue;
        } else {
            rsrcStore +=segRsrcId;
            valStore = val;
        }
        PrMeasureSamples->SetCache(instSeg, val);
    }
}

void PD3x_PR_MEASURE_SETUP::setMeasureAvgCount(const utl_IPinML& pins, const UnsignedM1D &value)
{
#ifdef TIME_DEBUG
    Region_Timer rt ("MEASURE_SETUP::setMeasureAvgCount", __FILE__, __LINE__, "M1D");
#endif
    Core::Resource rsrcStore;
    unsigned valStore(MAX_MEASURE_SAMPLES_AVGCOUNT);
    // warning: values are per segment; last SetMeasureXxx() wins
    utl_IPinMLIter pinItr;
    utl_IRUnsignedM1DIter valItr(value, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        unsigned const val(*valItr);
        int const instSeg(indexerSeg->GetPinInstance(*pinItr));
        // detect is any value is modified
        if (PrMeasureAvgCount->IsRedundant(instSeg, val))
            continue; // nothing has changed, nothing to do for this pin
        Core::Resource const &rsrc(pinItr->GetTesterBusResourceItem());
        // Validation of per segment val
        // to ensure that all pins of a segment have the same value per segment
        Core::ResourceId const &segRsrcId(rsrc.getFirstResourceItem().getRegisterBus().getRsrcId()); // unique id for segment
        if (rsrcStore.hasIntersect(segRsrcId) && valStore != MAX_MEASURE_SAMPLES_AVGCOUNT && valStore != val) {
            std::ostringstream msg;
            msg << "Measure Samples Average Count value must be mutually exclusive per instrument segment."
                << " Measure Samples Average Count " << val
                << " for resource " << rsrc.getName()
                << " does not match measure samples average count " << valStore
                << " in segment " << rsrcStore.getFirstResourceItem().getRegisterBus().getName();
            // ErrMsg45:
#ifdef PD3x_ERR_MSG
            std::cout << "ErrMsg45" << std::endl;
#endif
            UTL_ReportError(
                UTL_ERR_INVALID_SETUP, msg.str().c_str(),
                *pinItr,
                this->GetName(), value,
                __FILE__, __LINE__);
            return;
        }
        else if (rsrcStore.hasIntersect(segRsrcId)) {
            continue;
        } else {
            rsrcStore +=segRsrcId;
            valStore = val;
        }
        // hw register set at measure/startMeasure

        PrMeasureAvgCount->SetCache(instSeg, val);
    }
}

void PD3x_PR_MEASURE_SETUP::measureAvgSamples(
    const utl_IPinML& pins,
    const UTL_VI_MEASURE_SETUP_STRUCT& st)
{
#ifdef TIME_DEBUG
    Region_Timer rt ("MEASURE_SETUP::measureAvgSamples", __FILE__, __LINE__, "M1D");
#endif
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    utl_IPinMLIter       pinItr;
    MEASURE_METHOD const measMethod(PrMeasureMethod->GetCache());

    {
#ifdef TIME_DEBUG
    Region_Timer rt ("MEASURE_SETUP::measureAvgSamples_measBusy", __FILE__, __LINE__, "M1D");
#endif
    Core::Resource const &rsrc(pins.GetFilteredTesterBusResource());
    Phoenix::CpiStatusPooler status(hwc, "MEAS_BUSY", TerminateMeasure());
    Core::Resource const &rsrcTimedOut(status.appendWaitAndCheckTimeout(rsrc, PrTimeout->GetCache() * 1e6)); // rsrcTimedOut has same lifetime as status
    if (rsrcTimedOut.any()) {
        // ErrMsg51:
        // cannot test the timeout error message in EUT environment
#ifdef PD3x_ERR_MSG
        std::cout << "ErrMsg51" << std::endl;
#endif
        UTL_ReportError(
            UTL_ERR_PARAMETER_OUT_OF_RANGE, "ADC measure timeout: PD3x_PR_MEASURE_SETUP::measureAvgSamples.",
            *propMgr->GetCurrentPins(), NO_SITES,
            UTL_VOID,
            __FILE__, __LINE__);
        return;
    }
    }

    VI_MEASURE_TYPE      measType =
        (st.Task == UTL_VI_MEASURE_IAVERAGE_TASK ||
         st.Task == UTL_VI_MEASURE_ISAMPLES_TASK) ? VI_MEASURE_I: VI_MEASURE_V;
    VI_MEASURE_MODE     measMode =
        (st.Task == UTL_VI_MEASURE_VAVERAGE_TASK ||
         st.Task == UTL_VI_MEASURE_IAVERAGE_TASK) ? VI_MEASURE_AVERAGE: VI_MEASURE_SAMPLES;

    // Setup the serializer:
    UTL_SERIALIZER serializer (pins,
        (measType == VI_MEASURE_V) ?
        ((measMode == VI_MEASURE_AVERAGE) ?  MeasureVAverageCriteria : MeasureVSamplesCriteria) :
        ((measMode == VI_MEASURE_AVERAGE) ?  MeasureIAverageCriteria : MeasureISamplesCriteria));
    UTL_SERIALIZER_PHX_ITER iter(serializer, true);
    for (iter.Begin(); !iter.End(); ++iter)
    {
        double const actMeasRange(iter.GetOldDoubleValue(CRITERIA_ID_MEAS_RANGE));

        if (iter.GetCurrentMode() == UTL_SERIALIZER_ITER::PARALLEL_GROUPS)
        {
            setMeasure(
                hwc,
                iter,
                measType,
                measMode,
                actMeasRange);
        }
        else // i.e. when the serializer iterator is iterating pins:
        {
            setMeasure(
                hwc,
                iter.GetPinSRec(),
                measType,
                measMode,
                actMeasRange);
        }
    }
    performMeasure(pins, measMode);
}

void PD3x_PR_MEASURE_SETUP::performMeasure(
    const utl_IPinML& pins,
    const VIMeasureModeM1D& measMode)
{
#ifdef TIME_DEBUG
    Region_Timer rt ("MEASURE_SETUP::performMeasure", __FILE__, __LINE__, "M1D");
#endif
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Resource const &rsrc(pins.GetFilteredTesterBusResource());
    Core::Register &reg(hwc.getRegister());

    // wait for any previous PE_BUSY or other busy bits posted by the setup function calls
    hwc.usDelay().wait();

    // Recording segment resource per trigger type when looping through the segments to set up measure engine parameters.
    TrigVec trigVec;

    utl_IPinMLIter pinItr;
    for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
        Core::HWContext::ResourcePusher pushit(hwc, *segItr);
        utl_IPinML segPins(pins);
        segPins.FilterToTesterBusRsrc(*segItr);
        Core::Resource const &segRsrcId(segItr.getRsrcId()); // all rsrcs of segment (not filtered with user rsrcs)
        pinItr = segPins.Begin();
        int const instSeg(indexerSeg->GetPinInstance(*pinItr)); // all params are per seg
        reg.setResource(*segItr);

        // will use measureMinDelay to set correct ADC_MODE
        double const measureMinDelay(PrMeasureMinDelay->GetCache(instSeg));

        reg.write(RDSIZE_ALT, (RDSIZE_ALT_ENABLE_WE | RDSIZE_ALT_ENABLE));
        if (measureMinDelay < MAX_MEASURE_MIN_DELAY) {
            reg.write(MEASURE_CSR, MEASURE_CSR_ADC_CH_MODE_WE | ((1 << MEASURE_CSR_ADC_CH_MODE_OFFSET) & MEASURE_CSR_ADC_CH_MODE));
        } else {
            reg.write(MEASURE_CSR, MEASURE_CSR_ADC_CH_MODE_WE | ((0 << MEASURE_CSR_ADC_CH_MODE_OFFSET) & MEASURE_CSR_ADC_CH_MODE));
        }
        appendBusyStatus(reg, "ADC_MODE_BUSY", Core::HwStatus::IsClear, 10000);
    }
    // wait for ADC_MODE_BUSY status
    hwc.usDelay().wait();

    for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
        Core::HWContext::ResourcePusher pushit(hwc, *segItr);
        utl_IPinML segPins(pins);
        segPins.FilterToTesterBusRsrc(*segItr);
        Core::Resource const &segRsrcId(segItr.getRsrcId()); // all rsrcs of segment (not filtered with user rsrcs)
        utl_IREnumM1DIter modeItr(measMode, pinItr);
        pinItr = segPins.Begin();
        int const instSeg(indexerSeg->GetPinInstance(*pinItr)); // all params are per seg
        reg.setResource(*segItr);

        VI_MEASURE_MODE mode(static_cast<VI_MEASURE_MODE>(*modeItr));
        unsigned const samples(PrMeasureSamples->GetCache(instSeg)); // per seg

        reg.write(MEASURE_SIZE, (samples << MEASURE_SIZE_VAL_OFFSET) & MEASURE_SIZE_VAL);
        if (PrMeasTrigStateStep->GetCache(instSeg) == CONNECT_ON) { // step trigger
            reg.write(TRIG_SIZE, (samples << TRIG_SIZE_VAL_OFFSET) & TRIG_SIZE_VAL);
            reg.write(MEASURE_SIZE, (DEF_MEASURE_SAMPLES << MEASURE_SIZE_VAL_OFFSET) & MEASURE_SIZE_VAL);
            unsigned const avgCnt(PrMeasureAvgCount->GetCache(instSeg));
            reg.write(AVG_SIZE, (avgCnt << AVG_SIZE_VAL_OFFSET) & AVG_SIZE_VAL);
            trigVec.push_back(TrigRsrc(patTrig, *segItr));
        }
        else { // start trigger or no trigger
            reg.write(TRIG_SIZE, (DEF_MEASURE_SAMPLES << TRIG_SIZE_VAL_OFFSET) & TRIG_SIZE_VAL);
            if (mode == VI_MEASURE_AVERAGE && samples <= MAX_MEASURE_SAMPLES_AVGCOUNT) {
                // average mode and sample <= 128, use firmware average
                reg.write(MEASURE_SIZE, (DEF_MEASURE_SAMPLES << MEASURE_SIZE_VAL_OFFSET) & MEASURE_SIZE_VAL);
                reg.write(AVG_SIZE, (samples << AVG_SIZE_VAL_OFFSET) & AVG_SIZE_VAL);
            }
            else {
                // samples mode or average mode with samples > 128, use software average
                reg.write(MEASURE_SIZE, (samples << MEASURE_SIZE_VAL_OFFSET) & MEASURE_SIZE_VAL);
                reg.write(AVG_SIZE, (DEF_MEASURE_SAMPLES_AVGCOUNT << AVG_SIZE_VAL_OFFSET) & AVG_SIZE_VAL);
            }

            if (PrMeasTrigStateStart->GetCache(instSeg) == CONNECT_ON) { // start trigger
                trigVec.push_back(TrigRsrc(patTrig, *segItr));
            }
            else { // soft trigger
                trigVec.push_back(TrigRsrc(cpuTrig, *segItr));
            }
        }
    }
    for (TrigVec::iterator trigItr(trigVec.begin()); trigItr != trigVec.end(); ++trigItr) {
        TrigType trigType(trigItr->trigType); 
        Core::Resource const &rsrc(trigItr->segRsrc); 
        reg.setResource(rsrc);
        if (trigType == patTrig) {
            // clear trig err and arm for step or start trigger
            reg.write(MEASURE_CSR, MEASURE_CSR_TRIG_ERR | MEASURE_CSR_ARM_WE | MEASURE_CSR_ARM);
        } else {
            // clear trig err, arm and send soft trigger for CPU trigger
            reg.write(MEASURE_CSR, MEASURE_CSR_TRIG_ERR | MEASURE_CSR_TRIGGER | MEASURE_CSR_ARM_WE | MEASURE_CSR_ARM);
        }
    }
}

void PD3x_PR_MEASURE_SETUP::performMeasure(
    const utl_IPinML& pins,
    const VI_MEASURE_MODE& mode)
{
#ifdef TIME_DEBUG
    Region_Timer rt ("MEASURE_SETUP::performMeasure", __FILE__, __LINE__, "M1D");
#endif
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Resource const &rsrc(pins.GetFilteredTesterBusResource());
    Core::Register &reg(hwc.getRegister());

    // wait for any previous PE_BUSY or other busy bits posted by the setup function calls
    hwc.usDelay().wait();

    // Recording segment resource per trigger type when looping through the segments to set up measure engine parameters.
    TrigVec trigVec;

    utl_IPinMLIter pinItr;
    for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
        Core::HWContext::ResourcePusher pushit(hwc, *segItr);
        utl_IPinML segPins(pins);
        segPins.FilterToTesterBusRsrc(*segItr);
        pinItr = segPins.Begin();
        int const instSeg(indexerSeg->GetPinInstance(*pinItr)); // per seg
        reg.setResource(*segItr);

        // will use measureMinDelay to set correct ADC_MODE
        double const measureMinDelay(PrMeasureMinDelay->GetCache(instSeg));

        reg.write(RDSIZE_ALT, (RDSIZE_ALT_ENABLE_WE | RDSIZE_ALT_ENABLE));
        if (measureMinDelay < MAX_MEASURE_MIN_DELAY) {
            reg.write(MEASURE_CSR, MEASURE_CSR_ADC_CH_MODE_WE | ((1 << MEASURE_CSR_ADC_CH_MODE_OFFSET) & MEASURE_CSR_ADC_CH_MODE));
        } else {
            reg.write(MEASURE_CSR, MEASURE_CSR_ADC_CH_MODE_WE | ((0 << MEASURE_CSR_ADC_CH_MODE_OFFSET) & MEASURE_CSR_ADC_CH_MODE));
        }
        appendBusyStatus(reg, "ADC_MODE_BUSY", Core::HwStatus::IsClear, 10000);
    }
    // wait for ADC_MODE_BUSY status
    hwc.usDelay().wait();

    for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
        Core::HWContext::ResourcePusher pushit(hwc, *segItr);
        utl_IPinML segPins(pins);
        segPins.FilterToTesterBusRsrc(*segItr);
        pinItr = segPins.Begin();
        int const instSeg(indexerSeg->GetPinInstance(*pinItr)); // per seg
        reg.setResource(*segItr);
 
        unsigned const samples(PrMeasureSamples->GetCache(instSeg)); // per seg
        if (mode == VI_MEASURE_AVERAGE) {
            // average mode
            if (samples <= MAX_MEASURE_SAMPLES_AVGCOUNT) {
                // sample <= 128, use firmware average
                reg.write(TRIG_SIZE, (DEF_MEASURE_SAMPLES << TRIG_SIZE_VAL_OFFSET) & TRIG_SIZE_VAL);
                reg.write(MEASURE_SIZE, (DEF_MEASURE_SAMPLES << MEASURE_SIZE_VAL_OFFSET) & MEASURE_SIZE_VAL);
                reg.write(AVG_SIZE, (samples << AVG_SIZE_VAL_OFFSET) & AVG_SIZE_VAL);
            } else {
                // sample > 128, use software average
                reg.write(TRIG_SIZE, (DEF_MEASURE_SAMPLES << TRIG_SIZE_VAL_OFFSET) & TRIG_SIZE_VAL);
                reg.write(MEASURE_SIZE, (samples << MEASURE_SIZE_VAL_OFFSET) & MEASURE_SIZE_VAL);
                reg.write(AVG_SIZE, (DEF_MEASURE_SAMPLES_AVGCOUNT << AVG_SIZE_VAL_OFFSET) & AVG_SIZE_VAL);
            }
        } else {
            // sample mode
            reg.write(TRIG_SIZE, (DEF_MEASURE_SAMPLES << TRIG_SIZE_VAL_OFFSET) & TRIG_SIZE_VAL);
            reg.write(MEASURE_SIZE, (samples << MEASURE_SIZE_VAL_OFFSET) & MEASURE_SIZE_VAL);
            reg.write(AVG_SIZE, (DEF_MEASURE_SAMPLES_AVGCOUNT << AVG_SIZE_VAL_OFFSET) & AVG_SIZE_VAL);
        }
        trigVec.push_back(TrigRsrc(cpuTrig, *segItr));
    }
    // Do trigger after all segments are done with setting parameters to get the per segment trigger closer together.
    for (TrigVec::iterator trigItr(trigVec.begin()); trigItr != trigVec.end(); ++trigItr) {
        Core::Resource const &rsrc(trigItr->segRsrc); 
        reg.setResource(rsrc);
        // clear trig err, arm and send soft trigger for CPU trigger
        reg.write(MEASURE_CSR, MEASURE_CSR_TRIG_ERR | MEASURE_CSR_TRIGGER | MEASURE_CSR_ARM_WE | MEASURE_CSR_ARM);
    }
#ifdef DEBUG_PD3x_RW_REG
    {
        for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
            Core::Resource const &rsrc(pinItr->GetTesterBusResourceItem());
            reg.setResource(rsrc);
            bool const isHighSampleRate(reg.read(MEASURE_CSR) & MEASURE_CSR_ADC_CH_MODE);
            int const slot(rsrc.getSlotId());
            std::cout << "slot=" << slot
                << ", chan=" << (rsrc.getInstrRelativeId() + 1)
                << ", sampleRate=" << (isHighSampleRate ? "High" : "Low")
                << ", rsrc=" << rsrc
                << std::endl;
        }
    }
#endif
}

void PD3x_PR_MEASURE_SETUP::setMeasurePeriod(utl_IPinML const &pins, FloatM1D const &value, FloatM1D const &minDelay)
{
#ifdef TIME_DEBUG
    Region_Timer rt ("MEASURE_SETUP::setMeasurePeriod", __FILE__, __LINE__, "M1D");
#endif
    Core::Resource rsrcStore;
    double measureDelayStore(DBL_MAX);

    typedef std::map<int, double> ValByRsrcMap; // <resID, value>
    ValByRsrcMap rangeRsrcStore;
    Core::Resource minDelayRsrcStore;
    bool isMeasureMinDelayScalar((minDelay.GetDataConfig() == SV_SCALAR_S) ? true : false);
    Core::Resource pdPinMode40Rsrcs("PD3x_PIN_MODE_40");
    // warning: values are per segment; last SetMeasureXxx() wins
    utl_IPinMLIter pinItr;
    utl_IRFloatM1DIter valItr(value, pinItr);
    utl_IRFloatM1DIter minDelayItr(minDelay, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        bool delayUpdateNeeded(false);
        bool minDelayUpdateNeeded(false);
        double measureDelay(*valItr);
        double measureMinDelay(*minDelayItr);
        int const instSeg(indexerSeg->GetPinInstance(*pinItr));
        Core::Resource const &rsrc(pinItr->GetTesterBusResourceItem());
        //std::cout << "pinName = " << rsrc.getName() << " instSeg = " << instSeg << std::endl;
        Core::ResourceId const &segRsrcId(rsrc.getFirstResourceItem().getRegisterBus().getRsrcId()); // unique id for segment
        // detect if any minDelay value is changed
        if (!PrMeasureMinDelay->IsRedundant(instSeg, measureMinDelay)) {
            if (!isMeasureMinDelayScalar)   {
                int const segId(segRsrcId.getMask().first());
                if (minDelayRsrcStore.hasIntersect(segRsrcId) &&
                    rangeRsrcStore.count(segId) &&
                    rangeRsrcStore.at(segId) != measureMinDelay)
                {
                    std::ostringstream msg;
                    msg << "Measure Min Delay value must be mutually exclusive per instrument segment."
                        << " Measure Min Delay " << measureMinDelay
                        << " for resource " << rsrc.getName()
                        << " does not match Measure Min Delay " << rangeRsrcStore.at(segId)
                        << " in segment " << minDelayRsrcStore.getFirstResourceItem().getRegisterBus().getName();
                    // ErrMsg46:
#ifdef PD3x_ERR_MSG
                    std::cout << "ErrMsg46" << std::endl;
#endif
                    UTL_ReportError(
                        UTL_ERR_INVALID_SETUP, msg.str().c_str(),
                        *pinItr,
                        "Value", makeValueWithUnit(measureMinDelay, "S"),
                        __FILE__, __LINE__);
                    return;
                } else if (minDelayRsrcStore.hasIntersect(segRsrcId)) {
                    continue;
                } else {
                    minDelayRsrcStore +=segRsrcId;
                    rangeRsrcStore.insert(ValByRsrcMap::value_type(segId, measureMinDelay));
                }
            }

            if ((measureMinDelay >= MIN_MEASURE_MIN_DELAY) && (measureMinDelay < MAX_MEASURE_MIN_DELAY)) {
                // validate 40-channel mode (between 2.86us to less than 5us)
                if (pdPinMode40Rsrcs.isExclusive(rsrc)) {
                    // ErrMsg47:
#ifdef PD3x_ERR_MSG
                    std::cout << "ErrMsg47" << std::endl;
#endif
                    UTL_ReportError (
                        UTL_ERR_INVALID_PIN, "Invalid pin setup for measure min delay that is not in the 40-channel mode",
                        *pinItr,
                        "Value", makeValueWithUnit(measureMinDelay, "S"),
                        __FILE__, __LINE__);
                    return;
                }
            }
            minDelayUpdateNeeded = true;
        }
        // detect if measure delay value is modified
        if (!PrMeasureSamplePeriod->IsRedundant(instSeg, measureDelay)) {
            //Core::Resource const &rsrc(pinItr->GetTesterBusResourceItem());
            // Validation of per segment val
            // to ensure that all pins of a segment have the same value per segment
            if (rsrcStore.hasIntersect(segRsrcId) && measureDelayStore != DBL_MAX && measureDelayStore != measureDelay) {
                std::ostringstream msg;
                msg << "Measure Delay value must be mutually exclusive per instrument segment."
                    << " Measure Delay " << (measureDelay*1e-6)
                    << "uS for resource " << rsrc.getName()
                    << " does not match measure delay " << (measureDelayStore*1e-6)
                    << "uS in segment " << rsrcStore.getFirstResourceItem().getRegisterBus().getName();
                // ErrMsg50:
#ifdef PD3x_ERR_MSG
                std::cout << "ErrMsg50" << std::endl;
#endif
                UTL_ReportError(
                    UTL_ERR_INVALID_SETUP, msg.str().c_str(),
                    *pinItr,
                    "Value", makeValueWithUnit(measureDelay, "S"),
                    __FILE__, __LINE__);
                return;
            } else if (rsrcStore.hasIntersect(segRsrcId)) {
                continue;
            } else {
                rsrcStore +=segRsrcId;
                measureDelayStore = measureDelay;
            }
            delayUpdateNeeded = true;
        }
        if (minDelayUpdateNeeded || delayUpdateNeeded) {
            // val priorily validated against limit
            Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());
            double const interval(minDelayUpdateNeeded && measureMinDelay < MAX_MEASURE_MIN_DELAY ? measureMinDelay : measureDelay);
            unsigned int regValue(convertDouble2Int(interval, MEASURE_SAMPLE_PERIOD_LSB));
            reg.setResource(rsrc);

            reg.write(SAMPLE_INT, SAMPLE_INT_VAL_WE | ((regValue << SAMPLE_INT_VAL_OFFSET) & SAMPLE_INT_VAL));
        }
        // everything ok, now update cache
        if (minDelayUpdateNeeded) 
            PrMeasureMinDelay->SetCache(instSeg, measureMinDelay);
        if (delayUpdateNeeded) 
            PrMeasureSamplePeriod->SetCache(instSeg, measureDelay);
    }
}

void PD3x_PR_MEASURE_SETUP::setMeasure(
    Core::HWContext & hwc,
    UTL_SERIALIZER_PHX_ITER & iter,
    VI_MEASURE_TYPE measType,
    VI_MEASURE_MODE measMode,
    double const & actualMeasRange)
{
#ifdef TIME_DEBUG
    Region_Timer rt ("MEASURE_SETUP::setMeasure", __FILE__, __LINE__, "M1D");
#endif
    const Core::Resource rsrc(iter.GetResource());

    for(Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
        // Push resource into the context for access.
        Core::HWContext::ResourcePusher pushit(hwc, *segItr);
        Core::Register &reg(hwc.getRegister());
        reg.setResource(*segItr); // Select all active pins/adcs and set mode / sample size.

        // set measure range
        // select current range if a current measurement; otherwise, only one voltage measure range
        if (measType == VI_MEASURE_I)
            setMIRange(reg, actualMeasRange);
        else
            setMVRange(reg, *segItr, actualMeasRange);
        // set measure mode
        setMIMVMode(reg, measType);
        appendBusyStatus(reg, "PE_BUSY", Core::HwStatus::IsClear, 10000);
    }
}

void PD3x_PR_MEASURE_SETUP::setMeasure(
    Core::HWContext & hwc,
    const utl_PinSRec& pin,
    VI_MEASURE_TYPE    measType,
    VI_MEASURE_MODE    measMode,
    double const &     actualMeasRange)
{
#ifdef TIME_DEBUG
    Region_Timer rt ("MEASURE_SETUP::setMeasure", __FILE__, __LINE__, "M1D");
#endif
    const Core::Resource rsrc(pin.GetTesterBusResourceItem());
    Core::HWContext::ResourcePusher pushit(hwc, rsrc);

    Core::Register &reg(hwc.getRegister());
    reg.setResource(hwc.getResource()); // Assure HWC references our instrument.

    // set measure range
    // select current range if a current measurement; otherwise, only one voltage measure range
    if (measType == VI_MEASURE_I)
        setMIRange(reg, actualMeasRange);
    else
        setMVRange(reg, hwc.getResource(), actualMeasRange);
    // set measure mode
    setMIMVMode(reg, measType);
    appendBusyStatus(reg, "PE_BUSY", Core::HwStatus::IsClear, 10000);
}

// The the property manager validation fails if 5us passed in from TestTool since it is little less then 5us.
// This special validation function allows the delay to be less than the minimum measure delay by the measure delay lsb.
// It also allows the delay to be bigger than the maximum measure delay by the measure delay lsb.
bool PD3x_PR_MEASURE_SETUP::validateMeasureDelay(const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT& st) const
{
    bool needLicense(false);
    // validate measure min delay against min/max limits
    // no need to check min delay in VI.StartMeasure() since it doesn't have minDelay parameter
    if (st.Task != UTL_VI_MEASURE_START_TASK && st.MinDelay != UTL_VOID) {
        if (st.MinDelay.GetDataConfig() == SV_SCALAR_S) {
            const double minDelay(st.MinDelay.GetScalarValue());
            // check measure min delay range from 2.86us to 5us
            if (((MIN_MEASURE_MIN_DELAY - minDelay) > MEASURE_SAMPLE_PERIOD_LSB) || ((minDelay - MAX_MEASURE_MIN_DELAY) > MEASURE_SAMPLE_PERIOD_LSB)) {
                // ErrMsg48:
#ifdef PD3x_ERR_MSG
                std::cout << "ErrMsg48" << std::endl;
#endif
                UTL_ReportError(
                    UTL_ERR_PARAMETER_OUT_OF_RANGE, "Measure min delay out of range",
                    *propMgr->GetCurrentPins(), NO_SITES,
                    propMgr->GetPropertyName(VI_PR_MEASURE_MIN_DELAY), makeValueWithUnit(minDelay, "sec"),
                    "Min constraint", makeValueWithUnit(MIN_MEASURE_MIN_DELAY, "sec"),
                    "Max constraint", makeValueWithUnit(MAX_MEASURE_MIN_DELAY, "sec"),
                    __FILE__, __LINE__);
                return false;
            }
            if ((minDelay >= MIN_MEASURE_DELAY_LICENSE_40_CHANNELS) && (minDelay < MAX_MEASURE_DELAY_LICENSE_40_CHANNELS)) {
                // we are in 40 channel mode (high sample rate), need a license if 2.86us <= delay < 4.12us
                needLicense = true;
            }
        } else {
            utl_IPinMLIter pinItr;
            utl_IRFloatM1DIter minDelayItr(st.MinDelay, pinItr);
            for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
                double const minDelay(*minDelayItr);
                // check measure min delay range from 2.86us to 5us
                if (((MIN_MEASURE_MIN_DELAY - minDelay) > MEASURE_SAMPLE_PERIOD_LSB) || ((minDelay - MAX_MEASURE_MIN_DELAY) > MEASURE_SAMPLE_PERIOD_LSB)) {
                    // ErrMsg48:
#ifdef PD3x_ERR_MSG
                    std::cout << "ErrMsg48" << std::endl;
#endif
                    UTL_ReportError(
                        UTL_ERR_PARAMETER_OUT_OF_RANGE, "Measure min delay out of range",
                        *pinItr,
                        propMgr->GetPropertyName(VI_PR_MEASURE_MIN_DELAY), makeValueWithUnit(minDelay, "sec"),
                        "Min constraint", makeValueWithUnit(MIN_MEASURE_MIN_DELAY, "sec"),
                        "Max constraint", makeValueWithUnit(MAX_MEASURE_MIN_DELAY, "sec"),
                        __FILE__, __LINE__);
                    return false;
                }
                if ((minDelay >= MIN_MEASURE_DELAY_LICENSE_40_CHANNELS) && (minDelay < MAX_MEASURE_DELAY_LICENSE_40_CHANNELS)) {
                    // we are in 40 channel mode (high sample rate), need a license if 2.86us <= delay < 4.12us
                    needLicense = true;
                }
            }
        }
    }

    // validate measure delay against min/max limits
    if (st.Delay != UTL_VOID) {
        if (st.Delay.GetDataConfig() == SV_SCALAR_S) {
            const double measDelay(st.Delay.GetScalarValue());
            // check measure delay range from 5us to 128us
            if (((MIN_MEASURE_DELAY - measDelay) > MEASURE_SAMPLE_PERIOD_LSB) || ((measDelay - MAX_MEASURE_DELAY) > MEASURE_SAMPLE_PERIOD_LSB)) {
                // ErrMsg49:
#ifdef PD3x_ERR_MSG
                std::cout << "ErrMsg49" << std::endl;
#endif
                UTL_ReportError(
                    UTL_ERR_PARAMETER_OUT_OF_RANGE, "Measure delay out of range",
                    *propMgr->GetCurrentPins(), NO_SITES,
                    propMgr->GetPropertyName(VI_PR_MEASURE_DELAY), makeValueWithUnit(measDelay, "sec"),
                    "Min constraint", makeValueWithUnit(MIN_MEASURE_DELAY, "sec"),
                    "Max constraint", makeValueWithUnit(MAX_MEASURE_DELAY, "sec"),
                    __FILE__, __LINE__);
                return false;
            }
            if ((measDelay >= MIN_MEASURE_DELAY_LICENSE_80_CHANNELS) && (measDelay < MAX_MEASURE_DELAY_LICENSE_80_CHANNELS)) {
                // in 80 channel mode (low sampling rate), need a license if 5.0us <= delay  < 8.19us,
                needLicense = true;
            }
        } else {
            utl_IPinMLIter pinItr;
            utl_IRFloatM1DIter measDelayItr(st.Delay, pinItr);
            for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
                double const measDelay(*measDelayItr);
                // check measure delay range from 5us to 128us
                if (((MIN_MEASURE_DELAY - measDelay) > MEASURE_SAMPLE_PERIOD_LSB) || ((measDelay - MAX_MEASURE_DELAY) > MEASURE_SAMPLE_PERIOD_LSB)) {
                    // ErrMsg49:
#ifdef PD3x_ERR_MSG
                std::cout << "ErrMsg49" << std::endl;
#endif
                    UTL_ReportError(
                        UTL_ERR_PARAMETER_OUT_OF_RANGE, "Measure delay out of range",
                        *pinItr,
                        propMgr->GetPropertyName(VI_PR_MEASURE_DELAY), makeValueWithUnit(measDelay, "sec"),
                        "Min constraint", makeValueWithUnit(MIN_MEASURE_DELAY, "sec"),
                        "Max constraint", makeValueWithUnit(MAX_MEASURE_DELAY, "sec"),
                        __FILE__, __LINE__);
                    return false;
                }
                if ((measDelay >= MIN_MEASURE_DELAY_LICENSE_80_CHANNELS) && (measDelay < MAX_MEASURE_DELAY_LICENSE_80_CHANNELS)) {
                    // in 80 channel mode (low sampling rate), need a license if 5.0us <= delay  < 8.19us,
                    needLicense = true;
                }
            }
        }
    }

    // acquire license
    if (needLicense) {
        PD3x_DRIVER::pd3xSegmentsUsed segUsed(PD3x_DRIVER::getSegmentsUsed(pins));
        PD3x_DRIVER::pd3xSegmentsUsed segsToLicense(PD3x_DRIVER::getHighSpeedLicensedSegs());
        segsToLicense.insert(segUsed.begin(), segUsed.end());
        const int numSegsToLicense(segsToLicense.size());
            
        if (notInSet(segsToLicense, PD3x_DRIVER::getHighSpeedLicensedSegs())) {
            // need to checkout licenses
            const bool licenseAvailable(PD3x_DRIVER::CheckLicense("PD3X-HIGHSAMPLE", numSegsToLicense));
            if (licenseAvailable)
                PD3x_DRIVER::updateHighSpeedSegmentsLicensed(segsToLicense);
        }

        // valiate the measure delay or measure min delay against the licesne limits
        if (notInSet(segsToLicense, PD3x_DRIVER::getHighSpeedLicensedSegs())) {
            if (st.MinDelay != UTL_VOID) {
                // validate the measure min delay license
                if (st.MinDelay.GetDataConfig() == SV_SCALAR_S) {
                    const double minDelay(st.MinDelay.GetScalarValue());
                    if ((minDelay >= MIN_MEASURE_DELAY_LICENSE_40_CHANNELS) && (minDelay < MAX_MEASURE_DELAY_LICENSE_40_CHANNELS)) {
                        UTL_ReportError(
                            UTL_ERR_PARAMETER_OUT_OF_RANGE, "Cannot obtain license for the measure min delay in the high sampling rate mode",
                            *propMgr->GetCurrentPins(), NO_SITES,
                            propMgr->GetPropertyName(VI_PR_MEASURE_MIN_DELAY), makeValueWithUnit(minDelay, "sec"),
                            "Min constraint", makeValueWithUnit(MAX_MEASURE_DELAY_LICENSE_40_CHANNELS, "sec"), // 4.12us
                            "Max constraint", makeValueWithUnit(MAX_MEASURE_MIN_DELAY, "sec"), // 5us
                            __FILE__, __LINE__);
                        return false;
                    }
                } else {
                    utl_IPinMLIter pinItr;
                    utl_IRFloatM1DIter minDelayItr(st.MinDelay, pinItr);
                    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
                        double const minDelay(*minDelayItr);
                        if ((minDelay >= MIN_MEASURE_DELAY_LICENSE_40_CHANNELS) && (minDelay < MAX_MEASURE_DELAY_LICENSE_40_CHANNELS)) {
                            UTL_ReportError(
                                UTL_ERR_PARAMETER_OUT_OF_RANGE, "Cannot obtain license for the measure min delay in the high sampling rate mode",
                                *pinItr,
                                propMgr->GetPropertyName(VI_PR_MEASURE_MIN_DELAY), makeValueWithUnit(minDelay, "sec"),
                                "Min constraint", makeValueWithUnit(MAX_MEASURE_DELAY_LICENSE_40_CHANNELS, "sec"), // 4.12us
                                "Max constraint", makeValueWithUnit(MAX_MEASURE_MIN_DELAY, "sec"), // 5us
                                __FILE__, __LINE__);
                            return false;
                        }
                    }
                }
            }
            if (st.Delay != UTL_VOID) {
                // validate measure delay license
                if (st.Delay.GetDataConfig() == SV_SCALAR_S) {
                    const double measDelay(st.Delay.GetScalarValue());
                    if ((measDelay >= MIN_MEASURE_DELAY_LICENSE_80_CHANNELS) && (measDelay < MAX_MEASURE_DELAY_LICENSE_80_CHANNELS)) {
                        UTL_ReportError(
                            UTL_ERR_PARAMETER_OUT_OF_RANGE, "Cannot obtain license for the measure delay in the low sampling rate mode",
                            *propMgr->GetCurrentPins(), NO_SITES,
                            propMgr->GetPropertyName(VI_PR_MEASURE_DELAY), makeValueWithUnit(measDelay, "sec"),
                            "Min constraint", makeValueWithUnit(MAX_MEASURE_DELAY_LICENSE_80_CHANNELS, "sec"), // 8.19us
                            "Max constraint", makeValueWithUnit(MAX_MEASURE_DELAY, "sec"), // 128us
                            __FILE__, __LINE__);
                        return false;
                    }
                } else {
                    utl_IPinMLIter pinItr;
                    utl_IRFloatM1DIter measDelayItr(st.Delay, pinItr);
                    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
                        double const measDelay(*measDelayItr);
                        if ((measDelay >= MIN_MEASURE_DELAY_LICENSE_80_CHANNELS) && (measDelay < MAX_MEASURE_DELAY_LICENSE_80_CHANNELS)) {
                            UTL_ReportError(
                                UTL_ERR_PARAMETER_OUT_OF_RANGE, "Cannot obtain license for the measure delay in the low sampling rate mode",
                                *pinItr,
                                propMgr->GetPropertyName(VI_PR_MEASURE_DELAY), makeValueWithUnit(measDelay, "sec"),
                                "Min constraint", makeValueWithUnit(MAX_MEASURE_DELAY_LICENSE_80_CHANNELS, "sec"), // 8.19us
                                "Max constraint", makeValueWithUnit(MAX_MEASURE_DELAY, "sec"), // 128us
                                __FILE__, __LINE__);
                            return false;
                        }
                    }
                }
            }
        }
    }

    return true;
}

bool PD3x_PR_MEASURE_SETUP::validateMeasureVRange(const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT& st) const
{
    double actMeasRange(0.0);
    ComplianceModeM1D complianceModeM1D;
    PD3x_DRIVER::pd3xSegmentsUsed segmentsUsing6p25V;
    utl_IPinMLIter pinItr;
    RuntimeManager::Reference().getComplianceMode(pins, complianceModeM1D);
    if (complianceModeM1D.GetDataConfig() == SV_SCALAR_S && st.Range.GetDataConfig() == SV_SCALAR_S) {
        ComplianceModeS const cpm(complianceModeM1D.GetScalarValue());
        double const measRange(st.Range.GetScalarValue());
        double const minMeasVRange(cpm == COMPLIANCE_MODE_12p5V ? MIN_MV_RANGE_12p5V : MIN_MV_RANGE_n2V);
        double const maxMeasVRange(cpm == COMPLIANCE_MODE_12p5V ? MAX_MV_RANGE_12p5V : MAX_MV_RANGE_25V);
        if (measRange < minMeasVRange || measRange > maxMeasVRange) {
            UTL_ReportError(
                UTL_ERR_PARAMETER_OUT_OF_RANGE, "Measure voltage range out of compliance range limits",
                *propMgr->GetCurrentPins(), NO_SITES,
                propMgr->GetPropertyName(VI_PR_MEASURE_VRANGE), makeValueWithUnit(measRange, "V"),
                "Min constraint", makeValueWithUnit(minMeasVRange, "V"),
                "Max constraint", makeValueWithUnit(maxMeasVRange, "V"),
                __FILE__, __LINE__);
            return false;
        }

        promoteMVRange(cpm, measRange, actMeasRange);
        if (cpm == COMPLIANCE_MODE_12p5V && actMeasRange == MV_RANGE_6p25V ) {
            for (pinItr = pins.Begin(); !pinItr.End(); pinItr++)
            {
                int const slot((*pinItr).GetBoardSlot());
                int const chan((*pinItr).GetBoardChannel());
                int const seg(slot*NUM_SEGMENTS + chan/MAX_RESOURCES_PER_SEGMENT);
                segmentsUsing6p25V.insert(seg);

                if (notInSet(segmentsUsing6p25V, PD3x_DRIVER::getHighAccuracyLicensedSegs())) {
                    UTL_ReportError(
                        UTL_ERR_PARAMETER_OUT_OF_RANGE, "Cannot obtain license for the measure voltage range in the high accuracy mode",
                        *pinItr,
                        "User measure V range requested", makeValueWithUnit(measRange, "V"),
                        "Measure V range available", makeValueWithUnit(MV_RANGE_12p5V, "V"),
                        __FILE__, __LINE__);
                    return false;
                }
            }
        }
    } else {
        utl_IREnumM1DIter cpmItr(complianceModeM1D, pinItr);
        utl_IRFloatM1DIter measRangeItr(st.Range, pinItr);
        for (pinItr = pins.Begin(); !pinItr.End(); pinItr++)
        {
            double const measRange(*measRangeItr);
            double const minMeasVRange(*cpmItr == COMPLIANCE_MODE_12p5V ? MIN_MV_RANGE_12p5V : MIN_MV_RANGE_n2V);
            double const maxMeasVRange(*cpmItr == COMPLIANCE_MODE_12p5V ? MAX_MV_RANGE_12p5V : MAX_MV_RANGE_25V);
            if (measRange < minMeasVRange || measRange > maxMeasVRange) {
                UTL_ReportError(
                    UTL_ERR_PARAMETER_OUT_OF_RANGE, "Measure voltage range out of compliance range limits",
                    *pinItr,
                    propMgr->GetPropertyName(VI_PR_MEASURE_VRANGE), makeValueWithUnit(measRange, "V"),
                    "Min constraint", makeValueWithUnit(minMeasVRange, "V"),
                    "Max constraint", makeValueWithUnit(maxMeasVRange, "V"),
                    __FILE__, __LINE__);
                return false;
            }

            promoteMVRange(static_cast<ComplianceMode> (*cpmItr), *measRangeItr, actMeasRange);
            if (*cpmItr == COMPLIANCE_MODE_12p5V && actMeasRange == MV_RANGE_6p25V ) {
                int const slot((*pinItr).GetBoardSlot());
                int const chan((*pinItr).GetBoardChannel());
                int const seg(slot*NUM_SEGMENTS + chan/MAX_RESOURCES_PER_SEGMENT);
                segmentsUsing6p25V.insert(seg);

                if (notInSet(segmentsUsing6p25V, PD3x_DRIVER::getHighAccuracyLicensedSegs())) {
                    UTL_ReportError(
                        UTL_ERR_PARAMETER_OUT_OF_RANGE, "Cannot obtain license for the measure voltage range in the high accuracy mode",
                        *pinItr,
                        "User measure V range requested", makeValueWithUnit(measRange, "V"),
                        "Measure V range available", makeValueWithUnit(MV_RANGE_12p5V, "V"),
                        __FILE__, __LINE__);
                    return false;
                }
            }
        }
    }

    return true;
}

/*******************************************************
*****               Compensation Section                    ****
*******************************************************/
class PD3x_PR_BANDWIDTHV_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    PD3x_PR_BANDWIDTHV_SETUP(VI_PR propertyID, UTL_PROPERTY_DESCRIPTION usageFlags)
        :
        UTL_PROPERTY_STRUCT_PINML( propertyID, usageFlags)
    {
    }

    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const { return true; }
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) {}
private:
};

/*******************************************************
*****               Misc Section                    ****
*******************************************************/

void PD3x_PR_WAIT::Read (const utl_IPinML& pins, BoolM1D& value)
{
#ifdef TIME_DEBUG
    Region_Timer rt ("WAIT::Read", __FILE__, __LINE__, "M1D");
#endif
    Core::Resource const &rsrc(pins.GetFilteredTesterBusResource());
    Phoenix::CpiStatusPooler status(Core::HWContext::getCurrentThreadHWContext(), "MEAS_BUSY", TerminateMeasure());
    Core::Resource const &segRsrcTimedOut(status.appendWaitAndCheckTimeout(rsrc, PrTimeout->GetCache() * 1e6)); // segRsrcTimedOut has same lifetime as status

    // value assumed to be cleared
    utl_IPinMLIter pinItr;
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::DmaAccessBuffer dmabuff(Core::HWContext::getCurrentThreadHWContext().getRegister(), pins.GetNumSRecs());
    for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
        if (segRsrcTimedOut.hasIntersect(segItr.getRsrcId())) { // timed out
            utl_IRWBoolM1DIter valItr(value, pinItr);
            utl_IPinML segPins(pins);
            segPins.FilterToTesterBusRsrc(*segItr);
            for (pinItr = segPins.Begin(); !pinItr.End(); ++pinItr)
                *valItr = true;
        } else {
            unsigned int samples, avgCnt, trigCnt;
            dmabuff.setResource(segItr.getFirstResourceItem());
            dmabuff.postRead(MEASURE_CNT, samples);
            dmabuff.postRead(AVG_CNT, avgCnt) ;
            dmabuff.postRead(TRIG_CNT, trigCnt);
            dmabuff.doDma();
            dmabuff.clear();

            utl_IRWBoolM1DIter valItr(value, pinItr);
            utl_IPinML segPins(pins);
            segPins.FilterToTesterBusRsrc(*segItr);
            unsigned int const cnt((samples & MEASURE_CNT_VAL) >> MEASURE_CNT_VAL_OFFSET);
            unsigned int const avg((avgCnt & AVG_CNT_VAL) >> AVG_CNT_VAL_OFFSET);
            unsigned int const trig((trigCnt & TRIG_CNT_VAL) >> TRIG_CNT_VAL_OFFSET);
            for (pinItr = segPins.Begin(); !pinItr.End(); ++pinItr) {
                int const inst((*pinItr).GetInstance());
                int const instSeg(indexerSeg->GetPinInstance(*pinItr));
                unsigned int const sampleCache(PrMeasureSamples->GetCache(instSeg));
                unsigned int const avgCache(PrMeasureAvgCount->GetCache(instSeg));
                VI_MEASURE_MODE const measMode(PrMeasureMode->GetCache(inst));
                unsigned int const maxAvgCount(MAX_MEASURE_SAMPLES_AVGCOUNT);
                bool const isAvgMode(measMode == VI_MEASURE_AVERAGE ? true : false);
                if (hwc.isSimMode()) {
                    *valItr = false;
                } else {
                    if (trig >= 1) { // received trigger(s)
                        if (PrMeasTrigStateStep->GetCache(instSeg) == CONNECT_ON) { // step triggers
                            if ((sampleCache * avgCache) != (trig * avg))
                                *valItr = true; 
                            else
                                *valItr = false;
                        } else { // start trigger or cpu trigger
                            if ((isAvgMode && sampleCache <= maxAvgCount && sampleCache != avg) ||
                                (((isAvgMode && sampleCache > maxAvgCount) || !isAvgMode) && sampleCache != cnt)) {
                                *valItr = true;
                            } else {
                                *valItr = false;
                            }
                        }
                    } else { // no trigger received
                        *valItr = true;
                    }
                }
            }
        }
    }
}


void PD3x_PR_WAIT_FOR_CHARGE::Read (const utl_IPinML& pins, BoolM1D& value)
{
    utl_IPinMLIter pinItr;
    utl_IRWBoolM1DIter valueItr (value, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); pinItr++)
        (*valueItr) = false;
}

void PD3x_PR_ALARM_STATUS::Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT& value)
{
    UTL_VI_READALARM_STRUCT& st((UTL_VI_READALARM_STRUCT&) value);
    utl_IPinMLIter pinItr;
    utl_IRWIntM1DIter alarmItr (st.Alarms, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); pinItr++)
        (*alarmItr) = VI_ALARM_NONE;
}

void PD3x_PR_DUTY_CYCLE_CREDIT::Read(const utl_IPinML& pins, FloatM1D& value)
{
    utl_IPinMLIter pinItr;
    utl_IRWFloatM1DIter creditItr (value, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); pinItr++)
        (*creditItr) = DEF_DUTY_CYCLE_CREDIT;
}

void PD3x_PR_ACCURACY::Write(const utl_IPinML& pins, const VIAccuracyM1D& value) 
{
    if (value == VI_ACCURACY_HIGH) { // SetAccuracy only takes the scalar value
        ComplianceModeM1D complianceModeM1D;
        RuntimeManager::Reference().getComplianceMode(pins, complianceModeM1D);
        PD3x_DRIVER::pd3xSegmentsUsed segmentsUsed;

        // get the segments that have pins that are in COMPLIANCE_MODE_12p5V
        utl_IPinMLIter pinItr;
        utl_IREnumM1DIter  cpmItr(complianceModeM1D, pinItr);
        for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
            if (*cpmItr == COMPLIANCE_MODE_12p5V) {
                int const slot((*pinItr).GetBoardSlot());
                int const chan((*pinItr).GetBoardChannel());
                int const seg(slot*NUM_SEGMENTS + chan/MAX_RESOURCES_PER_SEGMENT);
                segmentsUsed.insert(seg);
            }
        }            

        PD3x_DRIVER::pd3xSegmentsUsed segsToLicense(PD3x_DRIVER::getHighAccuracyLicensedSegs());
        segsToLicense.insert(segmentsUsed.begin(), segmentsUsed.end());
        const int numSegsToLicense(segsToLicense.size());
            
        if (notInSet(segsToLicense,PD3x_DRIVER::getHighAccuracyLicensedSegs())) {
            // need to checkout licenses
            const bool licenseAvailable(PD3x_DRIVER::CheckLicense("PD3X-HIGHACC", numSegsToLicense));
            if (licenseAvailable) {
                // license checked out, update segmentsLicensed set
                PD3x_DRIVER::updateHighAccuracySegmentsLicensed(segsToLicense);
                PrAccuracy->SetCache(pins, value); // set to VI_ACCURACY_HIGH only if license is available
            }
        }
    }
}

void PD3x_PR_INITIALIZE::Write (const utl_IPinML& pins, const int& value)
{
#ifdef TIME_DEBUG
    Region_Timer rt ("INITIALIZE::Write", __FILE__, __LINE__, "M1D");
#endif
    int val(value);
    utl_IPinMLIter pinItr;

    setInit(pins);

    ComplianceModeM1D complianceModeM1D;
    RuntimeManager::Reference().getComplianceMode(pins, complianceModeM1D);
    utl_IREnumM1DIter cpmItr(complianceModeM1D, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        int const inst((*pinItr).GetInstance());
        int const instSeg(indexerSeg->GetPinInstance(*pinItr)); // per seg
#ifdef DEBUG_PD3x_RW_REG
            std::cout << "INITIALIZE::Write:"
                << " slot="      << (*pinItr).GetBoardSlot()
                << " instSeg="   << instSeg
                << " inst="      << inst
                << " hwType="    << (*pinItr).GetHardwareType()
                << " boardChan=" << (*pinItr).GetBoardChannel()
                << " rsrcItem="  << (*pinItr).GetTesterBusResourceItem()
                << " rsrc="      << (*pinItr).GetResource()
                << " numInstances=" << indexerSeg->GetNumInstances(0)
                << std::endl; 
#endif

        // config/Clamp/Force/rail, per channels caches
        // These properties have different defaults per compliance mode
        if (*cpmItr == COMPLIANCE_MODE_25V) {
            PrConfigV->SetCache (inst, MAX_VOLTAGE_CPM_25V);        // 25 V
            PrVClampMin->SetCache (inst, MIN_VCLAMP_CPM_25V);       // -2 V
            PrVClampMax->SetCache (inst, MAX_VCLAMP_CPM_25V);       // 25 V
            PrVForceRange->SetCache (inst, MAX_FV_RANGE_CPM_25V);   // 25 V
            PrMeasureVRange->SetCache (inst, MAX_MV_RANGE_25V);     // 25 V
            PrRailMax->SetCache (inst, MAX_FV_RANGE_CPM_25V);       // 25 V
            PrRailMin->SetCache (inst, MIN_FV_RANGE_CPM_25V);       // -2 V
        } else {
            PrConfigV->SetCache (inst, MAX_VOLTAGE_CPM_12p5V);      // 12.5 V
            PrVClampMin->SetCache (inst, MIN_VCLAMP_CPM_12p5V);     // -12.5 V
            PrVClampMax->SetCache (inst, MAX_VCLAMP_CPM_12p5V);     //  12.5 V
            PrVForceRange->SetCache (inst, MAX_FV_RANGE_CPM_12p5V); // 12.5 V
            PrMeasureVRange->SetCache (inst, MAX_MV_RANGE_12p5V);   // 12.5 V
            PrRailMax->SetCache (inst, MAX_FV_RANGE_CPM_12p5V);     // 12.5 V
            PrRailMin->SetCache (inst, MIN_FV_RANGE_CPM_12p5V);     // -12.5 V
        }
        // Config/Connect, per channels caches
        PrConfigI->SetCache (inst, PrConfigI->GetInitValue());
        PrConfigMode->SetCache (inst, PrConfigMode->GetInitValue());
        PrConnectPath->SetCache (inst, PrConnectPath->GetInitValue());
        PrHsConnectMode->SetCache(inst, PrHsConnectMode->GetInitValue());
        PrLsConnectMode->SetCache(inst, PrLsConnectMode->GetInitValue());
        PrSwitchMode->SetCache (inst, PrSwitchMode->GetInitValue());

        // /clamp/force/range, per channel caches
        PrIClampMin->SetCache (inst, PrIClampMin->GetInitValue());
        PrIClampMax->SetCache (inst, PrIClampMax->GetInitValue());
        PrForceType->SetCache (inst, PrForceType->GetInitValue());
        PrVForce->SetCache (inst, PrVForce->GetInitValue());
        PrIForce->SetCache (inst, PrIForce->GetInitValue());
        PrIForceRange->SetCache (inst, PrIForceRange->GetInitValue());

        // measure, per channel caches
        PrMeasureInvalid->SetCache(inst, PrMeasureInvalid->GetInitValue());
        PrMeasureType->SetCache(inst, PrMeasureType->GetInitValue());
        PrMeasureMode->SetCache(inst, PrMeasureMode->GetInitValue());
        PrMeasureFilterType->SetCache(inst, PrMeasureFilterType->GetInitValue());
        PrMeasureIRange->SetCache(inst, PrMeasureIRange->GetInitValue());

        // measure engine, per segment caches
        PrMeasureSamples->SetCache(instSeg, PrMeasureSamples->GetInitValue());
        PrMeasureAvgCount->SetCache(instSeg, PrMeasureAvgCount->GetInitValue());
        PrMeasureSamplePeriod->SetCache(instSeg, PrMeasureSamplePeriod->GetInitValue());
        PrMeasureMinDelay->SetCache(instSeg, PrMeasureMinDelay->GetInitValue());

        // sync/trigger, per segment caches
        PrMeasTrigStateStart->SetCache(instSeg, PrMeasTrigStateStart->GetInitValue());
        PrMeasTrigStateStep->SetCache(instSeg, PrMeasTrigStateStep->GetInitValue());
        PrMeasTrigSyncRefStart->SetCache(instSeg, PrMeasTrigSyncRefStart->GetInitValue());
        PrMeasTrigSyncRefStep->SetCache(instSeg, PrMeasTrigSyncRefStep->GetInitValue());
        PrMeasTrigSyncLineStart->SetCache(instSeg, PrMeasTrigSyncLineStart->GetInitValue());
        PrMeasTrigSyncLineStep->SetCache(instSeg, PrMeasTrigSyncLineStep->GetInitValue());
        PrMeasTrigDelay->SetCache(instSeg, PrMeasTrigDelay->GetInitValue());

        // compensation/misc, per channel caches
        // accuracy cannot be initialized since it is used for the high accuracy license.
        // Once the high accuracy license is optained, it cannot be released until test program is unloaded.
        //PrAccuracy->SetCache (inst, PrAccuracy->GetInitValue());
    }
}

void PD3x_PR_INITIALIZE::setInit(const utl_IPinML& pins)
{
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    const Core::Resource rsrc(pins.GetFilteredTesterBusResource());

    RuntimeManager &runtimeManager(RuntimeManager::Reference());
    for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
        int const slot((*segItr).getSlotId());
        ComplianceModeS cMode;
        runtimeManager.getComplianceMode(slot, cMode);

        Core::Register &reg(hwc.getRegister());
        reg.setResource(*segItr);

        // Config/Connect Section, disconnect
        // Howard suggests to disconnect first
        pmuConnect(reg, VI_DISCONNECTED, VI_MODE_LOCAL);

        // open up max voltage clamps per compliance mode
        if (cMode == COMPLIANCE_MODE_25V) {
            setVClamp(reg, MAX_VCLAMP_CPM_25V, MIN_VCLAMP_CPM_25V);
        } else {
            setVClamp(reg, MAX_VCLAMP_CPM_12p5V, MIN_VCLAMP_CPM_12p5V);
        }

        // According to Howard, don't need to set force mode to current before forcing a default current
        // set default current (0A)
        forceCurrent(reg, DEF_CURRENT);

        setIClamp(reg, MAX_ICLAMP);
        // set default voltage (0V)
        forceVoltage(reg, DEF_VOLTAGE);
        // set force mode to voltage as a default mode (FV)
        setFIFVMode(reg, VI_FORCE_V);

        // According to Howare,don't need to set measure mode to voltage before setting a voltage measure range
        setMVRange(reg, *segItr, (cMode == COMPLIANCE_MODE_25V ? MAX_FV_RANGE_CPM_25V : MAX_MV_RANGE_12p5V));
        // set a current measure range
        setMIRange(reg, DEF_MI_RANGE);
        // set a measure mode to current as a default mode (MI)
        setMIMVMode(reg, VI_MEASURE_I);
        appendBusyStatus(reg, "PE_BUSY", Core::HwStatus::IsClear, 10000);

        // set measure sample period
        reg.write(SAMPLE_INT, SAMPLE_INT_VAL_WE | ((DEF_SAMPLE_INT_VAL << SAMPLE_INT_VAL_OFFSET) & SAMPLE_INT_VAL)); // 8.19 us

        // set measure samples and measure average count
        reg.write(TRIG_SIZE, (DEF_MEASURE_SAMPLES << TRIG_SIZE_VAL_OFFSET) & TRIG_SIZE_VAL);
        reg.write(MEASURE_SIZE, (DEF_MEASURE_SAMPLES << MEASURE_SIZE_VAL_OFFSET) & MEASURE_SIZE_VAL);
        reg.write(AVG_SIZE, (DEF_MEASURE_SAMPLES_AVGCOUNT << AVG_SIZE_VAL_OFFSET) & AVG_SIZE_VAL);

        // sync/trigger
        reg.write(PHX_PD3x::SEG1::PD3::ITRG_CSR_P, PHX_PD3x::SEG1::PD3::ITRG_CSR_P_ENEVA_WE);
        reg.write(MEASURE_CSR, MEASURE_CSR_HWTRIG_EN_WE);

        // set measure trigger delay
        reg.write(TRIG_DLY, TRIG_DLY_EN_WE | TRIG_DLY_VAL_WE);
    }
}

bool PD3x_PR_RAILSV_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    //* - Not supported, but no fault will be set.
    return true;
}

/*******************************************************
*****              PinType Section                  ****
*******************************************************/
PD3x_PIN_TYPE_INTERPRETER::PD3x_PIN_TYPE_INTERPRETER(UTL_DRIVER* parent_driver, int hw_type, int maxResourcesPerBucket) :
    VI_PIN_TYPE_INTERPRETER(parent_driver, hw_type), pinTypeCount(0)
{
}

PD3x_PIN_TYPE_INTERPRETER::~PD3x_PIN_TYPE_INTERPRETER()
{
    _constraintsMap.clear();
}

// This function is called twice for each PinType. The first call is to allow
// this object do reset on internal caches. The second call is to allow this object
// to process the given PinType.
// If multiple PinTypes are used, the reset will be called for all PinTypes before
// calling to process PinTypes.
void PD3x_PIN_TYPE_INTERPRETER::Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value)
{
    // The base class needs to be called first in order to initialize the
    // constraints tracking infrasructure.
    VI_PIN_TYPE_INTERPRETER::Write (pins, value);

    const UTLPinTypeStruct &pt_struct((const UTLPinTypeStruct &)value);
    // The first call is to allow this object to reset its internal caches
    if (pt_struct.DoReset) {
        _constraintsMap.clear();
        // Counting number of pintypes here since all pintypes are called to reset first
        ++pinTypeCount;
        return;
    }

    // The second call is to allow this object to process the given PinType
    UTLPinType pinType(pt_struct.PinTypeObjID);
    if (pinType.Valid()) {
        FloatS vMin(UTL_VOID);
        FloatS vMax(UTL_VOID);
        if (pinType.GetBasicType() == PINTYPE_VI_PIN) {
            const UTLVIPinType viPinType(pinType.GetVIPinType());
            if (viPinType.Valid()) {
                // Obtain the min voltage from VIPinType
                const UTL::Expression vMinExpr(viPinType.GetFieldExpression(UTLVIPinType::PowerSupplyMin));
                if ( vMinExpr.Valid() ) {
                    vMin = vMinExpr.GetFloatValue().GetScalarValue();
                    // keep these two lines for debug perpose
                    //const double tmpMin = vMin;
                    //std::cout << "vMin = " << tmpMin << "V" << std::endl;
                    if (vMin != UTL_VOID) {
                        // The review stopped here.
                        //
                        // This should not be an error condition but set vMin to the max hardware constraint (25V)
                        if (vMin > MAX_COMPLIANCE_MODE_25V)
                            vMin = MAX_COMPLIANCE_MODE_25V;
                        // This should not be an error condition but set vMin to the min hardware constraint (-12.5V)
                        if (vMin < MIN_COMPLIANCE_MODE_12p5V)
                            vMin = MIN_COMPLIANCE_MODE_12p5V;
                    }
                }

                // Obtain the max voltage from VIPinType
                const UTL::Expression vMaxExpr(viPinType.GetFieldExpression(UTLVIPinType::PowerSupplyMax));
                if ( vMaxExpr.Valid() ) {
                    vMax = vMaxExpr.GetFloatValue().GetScalarValue();
                    // keep these two lines for debug purpose
                    //const double tmpMax = vMax;
                    //std::cout << "vMax = " << tmpMax << "V" << std::endl;
                    if (vMax != UTL_VOID) {
                        // This should not be an error condition but set vMax to the max hardware constraint (25V)
                        if (vMax > MAX_COMPLIANCE_MODE_25V)
                            vMax = MAX_COMPLIANCE_MODE_25V;
                        // This should not be an error condition but set vMax to the min hardware constraint (-12.5V) 
                        if (vMax < MIN_COMPLIANCE_MODE_12p5V)
                            vMax = MIN_COMPLIANCE_MODE_12p5V;
                    }
                }
            }
        } else {
            // When a non-VI PinType (e.g. Digital) is used for the PD3x VI pins, this Write method
            // is not called and no error condition here.
        }

        for (Core::SlotRsrcIter sItr(pins.GetFilteredTesterBusResource()); !sItr.atEnd(); ++sItr) {
            const int slot(sItr.getSlotId());
            ConstraintsMap::iterator csItr(_constraintsMap.find(slot));
            if (csItr == _constraintsMap.end()) {
                // if the new slot is not in the map, just save the new min and max
                std::pair<ConstraintsMap::iterator, bool> pr;
                pr = _constraintsMap.insert(ConstraintsMap::value_type(slot, Constraints(vMin, vMax)));
                csItr = pr.first;
            } else {
                // if this slot is in the map, need to figure the new min and max
                Constraints &constraints(csItr->second);

                if (vMin != UTL_VOID && constraints._smallestMin != UTL_VOID) {
                    // both values are not UTL_VOID
                    if (vMin < constraints._smallestMin)
                        constraints._smallestMin = vMin; // have a new min
                } else {
                    // one value or both values are UTL_VOID
                    if (constraints._smallestMin == UTL_VOID)
                        constraints._smallestMin = vMin; // if a previous min is UTL_VOID, just save the new min
                    // if previous min is not UTL_VOID and new min is UTL_VOID, do not save (no change)
                }

                if (vMax != UTL_VOID && constraints._largestMax != UTL_VOID) {
                    // both values are not UTL_VOID
                    if (vMax > constraints._largestMax)
                        constraints._largestMax = vMax; // have a new max
                } else {
                    // one value or both values are UTL_VOID
                    if (constraints._largestMax == UTL_VOID)
                        constraints._largestMax = vMax; // if a previous max is UTL_VOID, just save the new max
                    // if previous max is not UTL_VOID and new max is UTL_VOID, do not save (no change)
                }
            }
        }

        // TODO: Need to comfirm if the contraint min/max is for this pin type or for all pin types.
        // Currently, the contraint mix/max is for this pin type.
        FloatS csMin(vMin);
        FloatS csMax(vMax);
        if (csMin == UTL_VOID) {
            if (csMax == UTL_VOID) {
                csMin = MIN_COMPLIANCE_MODE_12p5V;
            } else {
                if (csMax < MAX_COMPLIANCE_MODE_12p5V)
                    csMin = MIN_COMPLIANCE_MODE_12p5V;
                else
                    csMin = MIN_COMPLIANCE_MODE_25V;
            }
        }
        if (csMax == UTL_VOID) {
            if (csMin == UTL_VOID) {
                csMax = MAX_COMPLIANCE_MODE_12p5V;
            } else {
                if (csMin > MAX_COMPLIANCE_MODE_25V)
                    csMax = MAX_COMPLIANCE_MODE_25V;
                else
                    csMax = MAX_COMPLIANCE_MODE_12p5V;
            }
        }
        // update constraint values per PinType and HWType
        if (PD3x_DRIVER::GetHWTypePD3x() != UTL_INVALID_HARDWARE_TYPE)
            pinType.UpdateHWConstraint(PD3x_DRIVER::GetHWTypePD3x(), PINTYPE_VOLTAGE, csMin, csMax);
    }
    // decrement the pintype count for each pintype
    --pinTypeCount;
    // if pintype count is 0, this is the last pintype and we can determine the compliance mode
    if (pinTypeCount == 0) {
        // set compliance mode per pin type
        if (determineComplianceMode()) {
            // need to call INITIALIZE property to make sure to initialize the properties that are per compliance code
            const UTL::Adapterboard ab(UTL::TestProg.GetActiveAdapterboard());
            const UTL::PinML &allPins(ab.GetPinList());
            if (allPins.Valid()) {
                SitesContext site_cxt(LOADED_SITES_TYPE); // will cause LoadedSites to be enforced for the duration of this scope
                utl_IPinML iPins(UTL_GetInternalPinML(allPins));
                iPins.SetFilter(PD3x_DRIVER::GetPD3xHWAttrFilter());
                if (iPins.GetFilteredTesterBusResource().any()) { 
                    // Wait 2 second for the mode switching after all slots are done if there is a mode changes
                    // Reset the ADC and reload MasterDac Cal
                    RuntimeManager::Reference().waitForComplianceModeSwitching(iPins);
                    // initialize the PD3x instrument(s)
                    PrInitialize->Write(iPins, 1);
                }
            }
        }
    }
}

bool PD3x_PIN_TYPE_INTERPRETER::determineComplianceMode()
{
    RuntimeManager &runtimeManager(RuntimeManager::Reference());
    bool isComplianceModeChanged(false);
    for(ConstraintsMap::const_iterator csItr(_constraintsMap.begin()); csItr != _constraintsMap.end(); ++csItr) {
        const int slot(csItr->first);
        const Constraints &constraints(csItr->second);
        const FloatS &vMin(constraints._smallestMin);
        const FloatS &vMax(constraints._largestMax);

        ComplianceModeS complianceMode(COMPLIANCE_MODE_12p5V);
        if (vMin == UTL_VOID && vMax == UTL_VOID) {
            // if neither min nor max contraint is requested, already initialize to defuault mode (12.5V)
        } else {
            // either min or max or both contraints requested
            if (vMin == UTL_VOID) { // only max constraint reqested
                if (vMax <= MAX_COMPLIANCE_MODE_12p5V)
                    complianceMode = COMPLIANCE_MODE_12p5V;
                else
                    complianceMode = COMPLIANCE_MODE_25V;
            } else if (vMax == UTL_VOID) { // only min constraint requested
                if (vMin >= MIN_COMPLIANCE_MODE_25V)
                    complianceMode = COMPLIANCE_MODE_25V;
                else
                    complianceMode = COMPLIANCE_MODE_12p5V;
            } else { // both max and min contraints requested
                ComplianceModeS complianceModeMin(COMPLIANCE_MODE_12p5V);
                ComplianceModeS complianceModeMax(COMPLIANCE_MODE_12p5V);

                // determine compliance mode for the min independing from max
                if (vMin >= MIN_COMPLIANCE_MODE_25V)
                    complianceModeMin = COMPLIANCE_MODE_25V;
                else
                    complianceModeMin = COMPLIANCE_MODE_12p5V;

                // determine compliance mode for the max independing from min
                if (vMax <= MAX_COMPLIANCE_MODE_12p5V)
                    complianceModeMax = COMPLIANCE_MODE_12p5V;
                else
                    complianceModeMax = COMPLIANCE_MODE_25V;

                // check the compliance modes determined from min and max have a conflct
                if (complianceModeMin == complianceModeMax)
                    complianceMode = complianceModeMax; // both min and max contraints fall into the same compliance mode
                else
                    complianceMode = COMPLIANCE_MODE_12p5V; // ambiguous setup, set to default mode (12.5V)
            }
        }

        // Set the compliance mode on hardware and cache per instrument.
        // Do not wait for the mode switching per slot but wait after all slots are done.
        if (runtimeManager.setComplianceMode(slot, complianceMode))
            isComplianceModeChanged = true;
    }

    return isComplianceModeChanged;
}

//-----------------------------------------------------------------
//-----------------------           Read output resistance
//-----------------------------------------------------------------
class PD3x_PR_READ_OUTPUT_RESISTANCE: public UTL_PROPERTY_FLOAT_PM1D {
public:
    PD3x_PR_READ_OUTPUT_RESISTANCE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
        : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags, maxChannels, 0.0 )  {}

    void Read(utl_IPinML const &pins, FloatM1D &value);
};

void PD3x_PR_READ_OUTPUT_RESISTANCE::Read(utl_IPinML const &pins, FloatM1D &value)
{
    utl_IPinMLIter pinItr;
    for (Core::SlotRsrcIter slotItr(pins.GetFilteredTesterBusResource()); !slotItr.atEnd(); ++slotItr) {
        utl_IPinML slotPins(pins);
        slotPins.FilterToTesterBusRsrc(*slotItr);
        PHX_PD3x::PD3xCalData &calData(PHX_PD3x::PD3xCalData::reference(slotItr.getInstrInfo()));

        utl_IRWFloatM1DIter itr(value, pinItr);
        for (pinItr = slotPins.Begin(); !pinItr.End(); ++pinItr) {
            Core::ResourceItem const &rsrcItem(pinItr->GetTesterBusResourceItem());
            // only support default for pathRes
            *itr = calData.pathRes.getDefault(rsrcItem.getInstrRelativeId());
        }
    }
}

//-----------------------------------------------------------------
//-----------------------           PD3x_PR_DCL_STATE
//-----------------------------------------------------------------
void PD3x_PR_DCL_STATE::Read (const utl_IPinML& pins, EnumM1D<UTL_VI_DCL_PPMU_STATE>& value)
{
#ifdef TIME_DEBUG
    Region_Timer rt ("DCL_STATE::Read", __FILE__, __LINE__, "M1D");
#endif
    if (propMgr->GetSimulation())
    { // Sim
        const int nPins(pins.GetNumPins());

        VIConnectPathM1D ppmuPath(nPins);
        PrConnectPath->Get(pins, ppmuPath);

        VIConnectModeM1D ppmuMode(nPins);
        PrHsConnectMode->Get(pins, ppmuMode);   

        UTL_PROPERTY_MANAGER *digPropMan(UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(DIGITAL_NAME));

        DigitalConnectPathM1D digitalPath(nPins);
        // needed to set the correct set of registered properties to look through.  Without this, will only look at VI properties
        UTL_PROPERTY_MANAGER::StuffContext stuffer(digPropMan, DIGITAL_PR_DCL_PATH, hwType); 
        digPropMan->GetProperty(DIGITAL_PR_DCL_PATH, pins, digitalPath); // get the data from the digital driver.

        DigitalLoadModeM1D digitalLoadMode(nPins);
        // needed to set the correct set of registered properties to look through.  Without this, will only look at VI properties
        UTL_PROPERTY_MANAGER::StuffContext stuffer2(digPropMan, DIGITAL_PR_LOADMODE, hwType);
        digPropMan->GetProperty(DIGITAL_PR_LOADMODE, pins, digitalLoadMode); // get the data from the digital driver.

        utl_IPinMLIter pinItr;
        utl_IRWEnumM1DIter valueItr(value, pinItr);
        utl_IREnumM1DIter ppmuPathItr(ppmuPath, pinItr);
        utl_IREnumM1DIter ppmuModeItr(ppmuMode, pinItr);
        utl_IREnumM1DIter digitalPathItr(digitalPath, pinItr);
        utl_IREnumM1DIter digitalLoadModeItr(digitalLoadMode, pinItr);        

        for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
            if (((*digitalPathItr)     == CONNECT_ON) && 
                ((*digitalLoadModeItr) == DIGITAL_LD_MODE_ACTIVE_LOAD || (*digitalLoadModeItr) == DIGITAL_LD_MODE_RLOAD) &&
                ((*ppmuPathItr)        == VI_DISCONNECTED))

                    (*valueItr) = UTL_ACTIVE;

            else if (((*digitalPathItr)     == CONNECT_ON) && 
                     ((*digitalLoadModeItr) == DIGITAL_LD_MODE_ACTIVE_LOAD || (*digitalLoadModeItr) == DIGITAL_LD_MODE_RLOAD) &&
                     ((*ppmuPathItr)        == VI_TO_DUT)  && 
                     ((*ppmuModeItr)        == VI_MODE_VM))

                    (*valueItr) = UTL_ACTIVE;

            else
                    (*valueItr) = UTL_PASSIVE;
        }
    } // Sim
    else 
    { // !Sim
        utl_IPinMLIter pinItr;
        utl_IRWEnumM1DIter valueItr(value, pinItr);

        Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Register& reg(hwc.getRegister());

        for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
            reg.setResource((*pinItr).GetTesterBusResourceItem());
            unsigned int regData((reg.read(PE_DEBUG1) & (PE_DEBUG1_FOREGROUND) ) >> PE_DEBUG1_FOREGROUND_OFFSET);
            if (regData == 0x1 || regData == 0x2) // RLOAD or ACTIVE_LOAD
                *valueItr = UTL_ACTIVE;    
            else
                *valueItr = UTL_PASSIVE;
        }        
    } // !Sim
}

//-----------------------------------------------------------------
//-----------------------           PD3x_PR_PPMU_STATE
//-----------------------------------------------------------------
void PD3x_PR_PPMU_STATE::Read (const utl_IPinML& pins, EnumM1D<UTL_VI_DCL_PPMU_STATE>& value)
{
#ifdef TIME_DEBUG
    Region_Timer rt ("PPMU_STATE::Read", __FILE__, __LINE__, "M1D");
#endif
    if (propMgr->GetSimulation())
    { // Sim
        const int nPins(pins.GetNumPins());
        VIConnectPathM1D ppmuPath(nPins);
        PrConnectPath->Get(pins, ppmuPath);

        VIConnectModeM1D ppmuMode(nPins);
        PrHsConnectMode->Get(pins, ppmuMode);   

        utl_IPinMLIter pinItr;
        utl_IRWEnumM1DIter valueItr(value, pinItr);
        utl_IREnumM1DIter ppmuPathItr(ppmuPath, pinItr);
        utl_IREnumM1DIter ppmuModeItr(ppmuMode, pinItr);                
        for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
             if ( ((*ppmuPathItr) == VI_TO_DUT) && ((*ppmuModeItr) != VI_MODE_VM) )
                (*valueItr) = UTL_ACTIVE;
            else 
                (*valueItr) = UTL_PASSIVE;
        }
    } // Sim
    else 
    { // !Sim
        utl_IPinMLIter pinItr;
        utl_IRWEnumM1DIter valueItr(value, pinItr);

        Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Register& reg(hwc.getRegister());

        for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
            reg.setResource((*pinItr).GetTesterBusResourceItem());
            const unsigned int regData((reg.read(PE_DEBUG1) & (PE_DEBUG1_FOREGROUND) ) >> PE_DEBUG1_FOREGROUND_OFFSET);
            if (regData == 0x3) // PMU
                (*valueItr) = UTL_ACTIVE;    
            else
                (*valueItr) = UTL_PASSIVE;
        }        
    } // !Sim
}       

// PD3x_DRIVER class
PD3x_DRIVER::PD3x_DRIVER() :
    UTL_DRIVER(DRIVER_NAME, "vi", BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
{
    // Register all supported hardware types:

    Core::Resource pd3xRsrc(UTL_PHX_HWTYPE_PD3x);
    if (pd3xRsrc.any()) { // complete board
        hwTypePD3x = RegisterHardwareType(UTL_PHX_HWTYPE_PD3x, UTL_PHX_DIGITAL_TYPE_PD);
    }

    propMgr = GetPropertyManager();
}

PD3x_DRIVER::~PD3x_DRIVER()
{
    if (&indexerDef != indexerSeg) {
        delete indexerSeg;
        indexerSeg = &indexerDef;
    }
}

utl_HWAttr& PD3x_DRIVER::GetPD3xHWAttrFilter()
{
    static utl_HWAttr hwAttrFilter;

    if (hwAttrFilter.GetNumHWTypes() == 0) {
        if (hwTypePD3x != UTL_INVALID_HARDWARE_TYPE) 
            hwAttrFilter.Add(hwTypePD3x);
        hwAttrFilter.DisableInvalidPins(); // Filter out NULL PinType
    }

    return hwAttrFilter;
}

bool PD3x_DRIVER::CheckLicense(const std::string feature, const int numLicenses)
{
    bool status(true);
    if (numLicenses > 0) {
        status = UTLRuntimeSupport::TestAndCheckoutLicense(feature, numLicenses);
    }
    if (status == false) {
        ostringstream msg;
        if (feature.compare("PD3X-HIGHSAMPLE")==0) {
            msg << "PD3x: SW license violation for High Sample Rate usage. Unable to checkout " 
                << numLicenses << " \"" << feature << "\"" << " license keys. \n";
            UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, msg.str().c_str());
        }
    }
    return status;

}


PD3x_DRIVER::pd3xSegmentsUsed PD3x_DRIVER::getSegmentsUsed(const utl_IPinML& pins)
{
    // get the number of segments used by pins
    LTXC::Core::Resource pinRes(pins.GetFilteredTesterBusResource());
    std::map<LTXC::Core::Resource,PD3x_DRIVER::pd3xSegmentsUsed>::iterator segUsedIter(RsrcToSegmentsUsed.find(pinRes));
    PD3x_DRIVER::pd3xSegmentsUsed segmentsUsed;
    if (segUsedIter == RsrcToSegmentsUsed.end()) {
        // need to add an entry for this ipinml

        for (Core::SegmentRsrcIter segItr(pins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr) {
            utl_IPinML segPins(pins);
            segPins.FilterToTesterBusRsrc(*segItr);
            const utl_IPinMLIter pinItr(segPins.Begin());
            int const slot((*pinItr).GetBoardSlot());
            int const chan((*pinItr).GetBoardChannel());
            int const seg(slot*NUM_SEGMENTS + chan/MAX_RESOURCES_PER_SEGMENT);
            segmentsUsed.insert(seg);
        }
        RsrcToSegmentsUsed[pinRes] = segmentsUsed;
    }
    segmentsUsed = RsrcToSegmentsUsed[pinRes];
    return segmentsUsed;
}


////////////////////////////////////////////////////////////////////////
//
//      GDT Class
//
// Define the GDT class here to be used up by this physical driver
//

class PD3x_GDT_Instrument : public UTL_VI_GDT_Instrument
{

public:

    PD3x_GDT_Instrument(int hw_type) : UTL_VI_GDT_Instrument(hw_type) { }

    ~PD3x_GDT_Instrument() { }

    virtual void InitializeSpecific(void);

};

void PD3x_GDT_Instrument::InitializeSpecific( void )
{
    const char *xmlFile = "PD3x_PPMU.xml" ;

    //  register the GDT panel for the hardware types
    //
    int hwType(GetHardwareType());
    if(hwType == PD3x_DRIVER::GetHWTypePD3x())
        RegisterPanel(DRIVER_NAME, VI_GDT_PANEL_MAIN,
            new UTL_GDT_PANEL( "GDT_PD3x_PPMU_Link", xmlFile, UTL_PHX_HWTYPE_PD3x, hwType ) );

    //
    //    register the all possible enum values for this physical GDT instrument
    //

    //    force types
    //
    StringS1D forceTypes(2) ;
    forceTypes[ 0 ] = "VI_FORCE_V";
    forceTypes[ 1 ] = "VI_FORCE_I";
    LoadEnums(VI_GDT_PR_FORCE_TYPE, forceTypes);

    //    connect paths enums
    //
    LoadEnum(VI_GDT_PR_CONNECT_PATH,  0, "VI_TO_DUT",       VI_TO_DUT);       // DUT
    LoadEnum(VI_GDT_PR_CONNECT_PATH,  1, "VI_DISCONNECTED", VI_DISCONNECTED); // DISCONNECTED

    //    connect HS mode enums
    //
    LoadEnum(VI_GDT_PR_CONNECT_MODE_HS, 0, "VI_MODE_LOCAL",   VI_MODE_LOCAL);  // LOCAL
    LoadEnum(VI_GDT_PR_CONNECT_MODE_HS, 1, "VI_MODE_VM",      VI_MODE_VM);     // VM

    //    measure method enums
    //
    LoadEnum(VI_GDT_PR_MEASURE_METHOD, 0, "MEASURE_PARALLEL", MEASURE_PARALLEL); //   PARALLEL
    LoadEnum(VI_GDT_PR_MEASURE_METHOD, 1, "MEASURE_SERIAL",   MEASURE_SERIAL);   //   SERIAL

    //    measure types
    //
    LoadEnum(VI_GDT_PR_MEASURE_TYPE,  0, "VI_MEASURE_I", VI_MEASURE_I); // MEASURE I
    LoadEnum(VI_GDT_PR_MEASURE_TYPE,  1, "VI_MEASURE_V", VI_MEASURE_V); // MEASURE V

    LoadEnum( VI_GDT_PR_DCL_STATE, 0, "PASSIVE", UTL_PASSIVE);
    LoadEnum( VI_GDT_PR_DCL_STATE, 1, "ACTIVE", UTL_ACTIVE);

    LoadEnum( VI_GDT_PR_PPMU_STATE, 0, "PASSIVE", UTL_PASSIVE);
    LoadEnum( VI_GDT_PR_PPMU_STATE, 1, "ACTIVE", UTL_ACTIVE);
}

void PD3x_DRIVER::Initialize(UTL_DRIVER_MODE mode)
{
    // determine tester type
    // must be done only after board inventory in UTLDriverManager::bootTP()
    const std::string &testerType(Core::TesterBusIf().getSystemConfiguratorName());
    if (testerType.empty())
        return; // no tester type found (when no user_config)

    if (UTL_DRIVER_MODE_RUNTIME == mode) {
        // Register the resource descriptor:

        // Complete PD3x board
        if (hwTypePD3x != UTL_INVALID_HARDWARE_TYPE) {
            UTL_RESOURCE_ANALOG_DESCRIPTOR *rsrc(new UTL_RESOURCE_ANALOG_DESCRIPTOR(
                UTL_PHX_HWTYPE_PD3x,
                MAX_RESOURCES_PER_BOARD,
                1,
                RESOURCE_CHANNEL_OFFSET,
                EVc_AnalogPin,
                PINTYPE_VI_PIN));

            UTL_RESOURCE_BOARD_INFO boardInfo;
    
            boardInfo.HardwareType = hwTypePD3x;
            boardInfo.BoardName    = UTL_PHX_BOARD_NAME_PD3x;
            boardInfo.PartNumber   = PD3x_PART_NUMBER; // "979-1816"
            boardInfo.Revision     = "";
            boardInfo.MinVariation = 0;
            boardInfo.MaxVariation = 255;
            rsrc->AddHardwareType(hwTypePD3x, boardInfo);
            rsrc->SetPrefix(UTL_PHX_PD3x_NAME_PREFIX);
            RegisterResource(rsrc);
        }
    }

    LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
    int maxChannels(translator.getMaxPhysicalSlotsPerCage() * MAX_RESOURCES_PER_BOARD);
    if (hwTypePD3x != UTL_INVALID_HARDWARE_TYPE) {
        Core::Resource rsrcs(UTL_PHX_BOARD_NAME_PD3x);
        indexerSeg = new PD3xPinIndexer(rsrcs.getInstrTypeInfo());
    }

    // Register properties here.

    //--------Config/Connect

    // individual properties
    RegisterProperty (PrConfigV = new PD3x_PR_CONFIG_V(
        VI_PR_CONFIG_V, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxChannels));
    RegisterProperty (PrConfigI = new PD3x_PR_CONFIG_I(
        VI_PR_CONFIG_I, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), maxChannels));
    RegisterProperty (PrConfigMode = new PD3x_PR_CONFIG_MODE(
        VI_PR_CONFIG_MODE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), maxChannels));

    // structure properties
    RegisterProperty (new PD3x_PR_CONFIG_SETUP(
        VI_PR_CONFIG_SETUP, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY)));

    RegisterProperty(PrForceType = new PD3x_PR_FORCE_TYPE(
        VI_PR_FORCE_TYPE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), maxChannels));

    RegisterProperty (new PD3x_PR_SURETEST_SUPPORT(VI_PR_SURETEST_SUPPORT, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_GLOBAL_SS| (getThreadEnaBits() & CONNECT_SETUP ? UTL_PROPERTY_THREAD_SAFE : UTL_PROPERTY_NORMAL))));
    // individual properties
    RegisterProperty(PrConnectPath = new PD::PD3x_PR_CONNECT_PATH(
        VI_PR_CONNECT_PATH, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), maxChannels));
    PrSavedConnectPath = new PD3x_PR_SAVED_CONNECT_PATH((VI_PR) 0, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), maxChannels);
    RegisterProperty(PrHsConnectMode = new PD::PD3x_PR_HS_CONNECT_MODE(
        VI_PR_HS_CONNECT_MODE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), maxChannels));
    RegisterProperty(PrLsConnectMode = new PD3x_PR_LS_CONNECT_MODE(
        VI_PR_LS_CONNECT_MODE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), maxChannels));
    RegisterProperty(PrSwitchMode = new PD3x_PR_SWITCH_MODE(
        VI_PR_SWITCH_MODE,static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY), maxChannels));
    RegisterProperty(PrGateState = new PD3x_PR_GATE_STATE(
        VI_PR_GATE_STATE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY), maxChannels));

    //--------Sync/Trigger

    // individual properties
    RegisterProperty(PrMeasTrigStateStart = new PD3x_PR_TRIGGER_STATE(
        VI_PR_MEASURE_TRIGGER_STATUS_START, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxChannels, CONNECT_OFF, *indexerSeg, {CONNECT_OFF, CONNECT_ON}));
    RegisterProperty(PrMeasTrigStateStep  = new PD3x_PR_TRIGGER_STATE(
        VI_PR_MEASURE_TRIGGER_STATUS_STEP,  static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxChannels, CONNECT_OFF, *indexerSeg, {CONNECT_OFF, CONNECT_ON}));
    RegisterProperty(PrMeasTrigSyncRefStart = new PD3x_PR_TRIGGER_SYNCREF(
        VI_PR_MEASURE_TRIGGER_SYNCREF_START, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY /*| UTL_PROPERTY_WITHOUT_VALIDATE*/), maxChannels, "", *indexerSeg));
    RegisterProperty(PrMeasTrigSyncRefStep  = new PD3x_PR_TRIGGER_SYNCREF(
        VI_PR_MEASURE_TRIGGER_SYNCREF_STEP,  static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY /*| UTL_PROPERTY_WITHOUT_VALIDATE*/), maxChannels, "", *indexerSeg));
    RegisterProperty(PrMeasTrigSyncLineStart = new PD3x_PR_INT_PM1D(
        VI_PR_MEASURE_TRIGGER_SYNCREF_LINE_START, UTL_PROPERTY_CACHE_ONLY, maxChannels, MIN_SYNCLINE, MAX_SYNCLINE, DEF_SYNCLINE, *indexerSeg));
    RegisterProperty(PrMeasTrigSyncLineStep = new PD3x_PR_INT_PM1D(
        VI_PR_MEASURE_TRIGGER_SYNCREF_LINE_STEP, UTL_PROPERTY_CACHE_ONLY, maxChannels, MIN_SYNCLINE, MAX_SYNCLINE, DEF_SYNCLINE, *indexerSeg));

    // structure property
    RegisterProperty(PrTriggerConnect = new PD3x_PR_TRIGGER_CONNECT(
        VI_PR_TRIGGER_CONNECT, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY)));
    RegisterProperty(PrMeasTrigDelay = new PD3x_PR_MEASURE_TRIGGER_DELAY(
        VI_PR_MEASURE_TRIGGER_DELAY, UTL_PROPERTY_WITHOUT_READ, maxChannels, MIN_MEASURE_TRIGGER_DELAY, MAX_MEASURE_TRIGGER_DELAY, DEF_MEASURE_TRIGGER_DELAY, *indexerSeg));

    //--------Clamp/Force

    // individual properties for Clamp
    RegisterProperty(PrIClampMin = new PD3x_PR_ICLAMP_MIN(
        VI_PR_ICLAMP_MIN, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), maxChannels));
    RegisterProperty(PrIClampMax = new PD3x_PR_ICLAMP_MAX(
        VI_PR_ICLAMP_MAX, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), maxChannels));
    RegisterProperty(PrVClampMin = new PD3x_PR_VCLAMP_MIN(
        VI_PR_VCLAMP_MIN, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxChannels));
    RegisterProperty(PrVClampMax = new PD3x_PR_VCLAMP_MAX(
        VI_PR_VCLAMP_MAX, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxChannels));

    // individual properties for Force
    RegisterProperty(PrVForce = new PD3x_PR_VFORCE(
        VI_PR_VFORCE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxChannels));
    RegisterProperty(PrIForce = new PD3x_PR_IFORCE(
        VI_PR_IFORCE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), maxChannels));
    RegisterProperty(PrVForceRange = new PD3x_PR_VFORCE_RANGE(
        VI_PR_VFORCE_RANGE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxChannels));
    RegisterProperty(PrIForceRange = new PD3x_PR_IFORCE_RANGE(
        VI_PR_IFORCE_RANGE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), maxChannels));

    //--------Measure

    RegisterProperty( new PD3x_PR_MEASURE_CLEAR(
        VI_PR_MEASURE_CLEAR,
        static_cast<UTL_PROPERTY_DESCRIPTION>(
            UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE |  UTL_PROPERTY_WITHOUT_VALIDATE)));

    // individual properties
    RegisterProperty(PrMeasureInvalid = new PD3x_PR_INVALID_MEASURE_VALUE(
        VI_PR_INVALID_MEASURE_VALUE,
        static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxChannels));
    RegisterProperty(PrMeasureType = new PD3x_PR_MEASURE_TYPE(
        VI_PR_MEASURE_TYPE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), maxChannels));
    RegisterProperty(PrMeasureVRange = new PD3x_PR_MEASURE_VRANGE(
        VI_PR_MEASURE_VRANGE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxChannels));
    RegisterProperty(PrMeasureIRange = new PD3x_PR_MEASURE_IRANGE(
        VI_PR_MEASURE_IRANGE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), maxChannels));
    RegisterProperty(PrMeasureMode = new PD3x_PR_MEASURE_MODE(
        VI_PR_MEASURE_MODE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), maxChannels));
    RegisterProperty(PrMeasureMethod = new PD3x_PR_MEASURE_METHOD(
        VI_PR_MEASURE_METHOD, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY)));
    RegisterProperty(PrMeasureFilterType = new PD3x_PR_MEASURE_FILTER_TYPE(
        VI_PR_MEASURE_FILTER_TYPE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), maxChannels));
    RegisterProperty(PrMeasureFilterFreq = new PD3x_PR_MEASURE_FILTER_FREQUENCY(
        VI_PR_MEASURE_FILTER_FREQUENCY, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), maxChannels));
    RegisterProperty(PrMeasureSamples = new PD3x_PR_UNSIGNED_PM1D(
        VI_PR_MEASURE_SAMPLES, UTL_PROPERTY_CACHE_ONLY, maxChannels, MIN_MEASURE_SAMPLES, MAX_MEASURE_SAMPLES, DEF_MEASURE_SAMPLES, *indexerSeg)); 
    RegisterProperty(PrMeasureAvgCount = new PD3x_PR_UNSIGNED_PM1D(
        VI_PR_MEASURE_SAMPLES_AVERAGE_COUNT, UTL_PROPERTY_CACHE_ONLY, maxChannels, MIN_MEASURE_SAMPLES_AVGCOUNT, MAX_MEASURE_SAMPLES_AVGCOUNT, DEF_MEASURE_SAMPLES_AVGCOUNT, *indexerSeg));
    RegisterProperty(PrMeasureMinDelay = new PD3x_PR_FLOAT_PM1D(
        VI_PR_MEASURE_MIN_DELAY, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), maxChannels, MIN_MEASURE_MIN_DELAY, MAX_MEASURE_MIN_DELAY, DEF_MEASURE_MIN_DELAY, *indexerSeg));
    RegisterProperty(PrMeasureSamplePeriod = new PD3x_PR_MEASURE_DELAY(
        VI_PR_MEASURE_DELAY, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), PrMeasureMinDelay, maxChannels, MIN_MEASURE_SAMPLE_PERIOD_80_CHANNELS, MAX_MEASURE_SAMPLE_PERIOD, DEF_MEASURE_SAMPLE_PERIOD, *indexerSeg));

    // structured properties
    // VI_PR_MEASURE_SETUP registered after all other dependent properties that it uses (since it contains criteria requiring valid properties)
    RegisterProperty(new PD3x_PR_MEASURE_SETUP(
        VI_PR_MEASURE_SETUP, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY | ((getThreadEnaBits() & MEASURE_SETUP) ? UTL_PROPERTY_THREAD_SAFE : UTL_PROPERTY_NORMAL)),
        PrMeasureType, PrMeasureMode, PrMeasureVRange, PrMeasureIRange, PrForceType));
    RegisterProperty(new PD3x_PR_READ_MEASURE_AVERAGE(
        VI_PR_READ_MEASURE_AVERAGE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_READ_ONLY | ((getThreadEnaBits() & READ_MEASURE) ? UTL_PROPERTY_THREAD_SAFE : UTL_PROPERTY_NORMAL)), maxChannels));
    RegisterProperty(new PD3x_PR_READ_MEASURE_SAMPLES(
        VI_PR_READ_MEASURE_SAMPLES, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | ((getThreadEnaBits() & READ_MEASURE) ? UTL_PROPERTY_THREAD_SAFE : UTL_PROPERTY_NORMAL))));

    RegisterProperty(new PD3x_PR_READ_MEASURE_COUNT(
        VI_PR_READ_MEASURE_COUNT, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_READ_ONLY), maxChannels));

    // initialize/clear/invalid
    // VI_PR_MEASURE_INITIALIZE registered after all other dependent properties that it uses (since it contains criteria requiring valid properties)
    RegisterProperty(PrMeasureInit = new PD3x_PR_MEASURE_INITIALIZE(
        VI_PR_MEASURE_INITIALIZE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE |  UTL_PROPERTY_WITHOUT_VALIDATE | ((getThreadEnaBits() & MEASURE_INITIALIZE) ? UTL_PROPERTY_THREAD_SAFE : UTL_PROPERTY_NORMAL)),
        PrMeasureType, PrMeasureIRange, PrMeasureSamples));

    // VI_PR_CONNECT_SETUP registered after all other dependent properties that it uses (since it contains criteria requiring valid properties)
    RegisterProperty(PrConnectSetup = new PD3x_PR_CONNECT_SETUP(
        VI_PR_CONNECT_SETUP, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY | ((getThreadEnaBits() & CONNECT_SETUP) ? UTL_PROPERTY_THREAD_SAFE : UTL_PROPERTY_NORMAL)),
        PrConnectPath, PrHsConnectMode));
    // VI_PR_FORCEV_SETUP registered after all other dependent properties that it uses (since it contains criteria requiring valid properties)
    RegisterProperty(new PD3x_PR_FORCEV_SETUP(
        VI_PR_FORCEV_SETUP, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY | ((getThreadEnaBits() & FORCEV_SETUP) ? UTL_PROPERTY_THREAD_SAFE : UTL_PROPERTY_NORMAL)),
        PrForceType, PrVForce, PrIClampMin, PrIClampMax));
    // VI_PR_FORCEI_SETUP registered after all other dependent properties that it uses (since it contains criteria requiring valid properties)
    RegisterProperty(new PD3x_PR_FORCEI_SETUP(
        VI_PR_FORCEI_SETUP, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY | ((getThreadEnaBits() & FORCEI_SETUP) ? UTL_PROPERTY_THREAD_SAFE : UTL_PROPERTY_NORMAL)),
        PrForceType, PrIForce, PrMeasureIRange, PrVClampMin, PrVClampMax));

    //--------Compensation
    RegisterProperty(new PD3x_PR_DEFAULT_BANDWIDTH(
        VI_PR_DEFAULT_BANDWIDTH, static_cast<UTL_PROPERTY_DESCRIPTION>(
            UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE |  UTL_PROPERTY_WITHOUT_VALIDATE)));

    // VI_PR_BANDWIDTHV_SETUP registered after all other dependent properties that it uses (since it contains criteria requiring valid properties)
    RegisterProperty(new PD3x_PR_BANDWIDTHV_SETUP(
        VI_PR_BANDWIDTHV_SETUP, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY)));

    //--------Misc

    RegisterProperty(PrTimeout = new PD3x_PR_TIMEOUT(
        VI_PR_TIMEOUT, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY)));
    RegisterProperty (new PD3x_PR_WAIT(
        VI_PR_WAIT, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxChannels));
    RegisterProperty (new PD3x_PR_WAIT_FOR_CHARGE(
        VI_PR_WAIT_FOR_CHARGE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxChannels));
    RegisterProperty(new PD3x_PR_ALARM_STATUS(
        VI_PR_ALARM_STATUS, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE)));
    RegisterProperty(new PD3x_PR_DUTY_CYCLE_CREDIT(
        VI_PR_DUTY_CYCLE_CREDIT, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxChannels));
    RegisterProperty(PrRailMax = new PD3x_PR_VRAIL_MAX(
        VI_PR_VRAIL_MAX, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), maxChannels));
    RegisterProperty(PrRailMin = new PD3x_PR_VRAIL_MIN(
        VI_PR_VRAIL_MIN, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), maxChannels));
    RegisterProperty ( new PD3x_PR_READ_OUTPUT_RESISTANCE (
        VI_PR_READ_OUTPUT_RESISTANCE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_LOCAL_SS), maxChannels));
    RegisterProperty(PrAccuracy = new PD3x_PR_ACCURACY(
        VI_PR_ACCURACY, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY), maxChannels));

    RegisterProperty(new PD3x_PR_RAILSV_SETUP(
        VI_PR_RAILSV_SETUP, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY)));
    RegisterProperty (PrInitialize = new PD3x_PR_INITIALIZE(
        VI_PR_INITIALIZE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE /*| UTL_PROPERTY_THREAD_SAFE*/)));

    RegisterProperty (PrConnectStateABUS = new PD3x_PR_CONNECT_STATE_ABUS(
        VI_PR_CONNECT_STATE_ABUS, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), maxChannels));

    // Levels object and pin type support.
    // The property manager does not officially support two instances of the same property.
    static VI_LEVELS_INTERPRETER *pLevels=0;
    if (hwTypePD3x != UTL_INVALID_HARDWARE_TYPE)
        RegisterProperty (pLevels = new VI_LEVELS_INTERPRETER   (this, hwTypePD3x));

    // Just need to register one hardware type each
    if (hwTypePD3x != UTL_INVALID_HARDWARE_TYPE)
        RegisterProperty (PrPinTypeInterpreter = new PD3x_PIN_TYPE_INTERPRETER (this, hwTypePD3x, maxChannels));

    // The property manager does not officially support two instances of the same property.
    static VI_MCL_EXECUTIVE *pMcl=0;
    if (hwTypePD3x != UTL_INVALID_HARDWARE_TYPE)
        RegisterProperty (pMcl = new VI_MCL_EXECUTIVE        (this, hwTypePD3x));

    // DCV properties. Register at the end since it may depend on apps properties
    if (UTL_DRIVER_MANAGER::IsUDSProgram()) {
        RegisterProperty(new PD3x_PR_FORCEV_SETUP_DIAG(
            VI_PR_FORCEV_SETUP_DIAG, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY | ((getThreadEnaBits() & FORCEV_SETUP) ? UTL_PROPERTY_THREAD_SAFE : UTL_PROPERTY_NORMAL)),
            PrForceType, PrVForce, PrIClampMin, PrIClampMax));
        RegisterProperty(new PD3x_PR_FORCEI_SETUP_DIAG(
            VI_PR_FORCEI_SETUP_DIAG, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY | ((getThreadEnaBits() & FORCEI_SETUP) ? UTL_PROPERTY_THREAD_SAFE : UTL_PROPERTY_NORMAL)),
            PrForceType, PrIForce, PrMeasureIRange, PrVClampMin, PrVClampMax));
        RegisterProperty(new PD3x_PR_MEASURE_SETUP_DIAG(
            VI_PR_MEASURE_SETUP_DIAG, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY | ((getThreadEnaBits() & MEASURE_SETUP) ? UTL_PROPERTY_THREAD_SAFE : UTL_PROPERTY_NORMAL)),
            PrMeasureType, PrMeasureMode, PrMeasureVRange, PrMeasureIRange, PrForceType));
    }
    if (hwTypePD3x != UTL_INVALID_HARDWARE_TYPE)
        RegisterProperty( PrDclState = new PD3x_PR_DCL_STATE (
            VI_PR_DCL_STATE, static_cast<UTL_PROPERTY_DESCRIPTION> (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS), 
            maxChannels, hwTypePD3x));
    
    RegisterProperty( PrPmuState = new PD3x_PR_PPMU_STATE ( 
        VI_PR_PPMU_STATE, static_cast<UTL_PROPERTY_DESCRIPTION> (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS), 
        maxChannels)); 

    // register the GDT instrument for the hardware type
    // The property manager does not officially support two instances of the same property
    static PD3x_GDT_Instrument *gdt=0;
    if (hwTypePD3x != UTL_INVALID_HARDWARE_TYPE)
        RegisterGDTInstrument(gdt = new PD3x_GDT_Instrument(hwTypePD3x));


    RegisterProperty(new VI_DEVICE_SETUP(this, MAX_RESOURCES_PER_BOARD));

}

void PD3x_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
    OkayToUnload = true;
    if (hwTypePD3x != UTL_INVALID_HARDWARE_TYPE)
    UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, UTL_PHX_BOARD_NAME_PD3x);
}

void PD3x_DRIVER::setDefaultCaches(const utl_IPinML & iPins)
{
    utl_IPinMLIter pinItr;
    ComplianceModeM1D complianceModeM1D;
    RuntimeManager::Reference().getComplianceMode(iPins, complianceModeM1D);
    utl_IREnumM1DIter cpmItr(complianceModeM1D, pinItr);
    for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr)
    {
        int const instSeg(indexerSeg->GetPinInstance(*pinItr)); // all params are per seg
        int const inst((*pinItr).GetInstance());

        // config/Clamp/Force/rail, per channels caches
        // These properties have different defaults per compliance mode
        if (*cpmItr == COMPLIANCE_MODE_25V) {
            PrConfigV->SetCache (inst, MAX_VOLTAGE_CPM_25V);        // 25 V
            PrVClampMin->SetCache (inst, MIN_VCLAMP_CPM_25V);       // -2 V
            PrVClampMax->SetCache (inst, MAX_VCLAMP_CPM_25V);       // 25 V
            PrVForceRange->SetCache (inst, MAX_FV_RANGE_CPM_25V);   // 25 V
            PrMeasureVRange->SetCache (inst, MAX_MV_RANGE_25V);     // 25 V
            PrRailMax->SetCache (inst, MAX_FV_RANGE_CPM_25V);       // 25 V
            PrRailMin->SetCache (inst, MIN_FV_RANGE_CPM_25V);       // -2 V
        } else {
            PrConfigV->SetCache (inst, MAX_VOLTAGE_CPM_12p5V);      // 12.5 V
            PrVClampMin->SetCache (inst, MIN_VCLAMP_CPM_12p5V);     // -12.5 V
            PrVClampMax->SetCache (inst, MAX_VCLAMP_CPM_12p5V);     //  12.5 V
            PrVForceRange->SetCache (inst, MAX_FV_RANGE_CPM_12p5V); // 12.5 V
            PrMeasureVRange->SetCache (inst, MAX_MV_RANGE_12p5V);   // 12.5 V
            PrRailMax->SetCache (inst, MAX_FV_RANGE_CPM_12p5V);     // 12.5 V
            PrRailMin->SetCache (inst, MIN_FV_RANGE_CPM_12p5V);     // -12.5 V
        }

        // Config/Connect, per channels caches
        PrConfigI->SetCache (inst, PrConfigI->GetInitValue());
        PrConfigMode->SetCache (inst, PrConfigMode->GetInitValue());
        PrConnectPath->SetCache (inst, PrConnectPath->GetInitValue());
        PrHsConnectMode->SetCache(inst, PrHsConnectMode->GetInitValue());
        PrLsConnectMode->SetCache(inst, PrLsConnectMode->GetInitValue());
        PrSwitchMode->SetCache (inst, PrSwitchMode->GetInitValue());

        // clamp/force/range, per channel caches
        PrIClampMin->SetCache (inst, PrIClampMin->GetInitValue());
        PrIClampMax->SetCache (inst, PrIClampMax->GetInitValue());
        PrForceType->SetCache (inst, PrForceType->GetInitValue());
        PrVForce->SetCache (inst, PrVForce->GetInitValue());
        PrIForce->SetCache (inst, PrIForce->GetInitValue());
        PrIForceRange->SetCache (inst, PrIForceRange->GetInitValue());

        // measure, per channel caches
        PrMeasureInvalid->SetCache(inst, PrMeasureInvalid->GetInitValue());
        PrMeasureType->SetCache(inst, PrMeasureType->GetInitValue());
        PrMeasureMode->SetCache(inst, PrMeasureMode->GetInitValue());
        PrMeasureFilterType->SetCache(inst, PrMeasureFilterType->GetInitValue());
        PrMeasureIRange->SetCache(inst, PrMeasureIRange->GetInitValue());

        // measure engine, per segment caches
        PrMeasureSamples->SetCache(instSeg, PrMeasureSamples->GetInitValue());
        PrMeasureAvgCount->SetCache(instSeg, PrMeasureAvgCount->GetInitValue());
        PrMeasureSamplePeriod->SetCache(instSeg, PrMeasureSamplePeriod->GetInitValue());
        PrMeasureMinDelay->SetCache(instSeg, PrMeasureMinDelay->GetInitValue());

        // sync/trigger, per segment caches
        PrMeasTrigStateStart->SetCache(instSeg, PrMeasTrigStateStart->GetInitValue());
        PrMeasTrigStateStep->SetCache(instSeg, PrMeasTrigStateStep->GetInitValue());
        PrMeasTrigSyncRefStart->SetCache(instSeg, PrMeasTrigSyncRefStart->GetInitValue());
        PrMeasTrigSyncRefStep->SetCache(instSeg, PrMeasTrigSyncRefStep->GetInitValue());
        PrMeasTrigSyncLineStart->SetCache(instSeg, PrMeasTrigSyncLineStart->GetInitValue());
        PrMeasTrigSyncLineStep->SetCache(instSeg, PrMeasTrigSyncLineStep->GetInitValue());
        PrMeasTrigDelay->SetCache(instSeg, PrMeasTrigDelay->GetInitValue());

        // compensation/misc, per channel caches
        PrAccuracy->SetCache (inst, PrAccuracy->GetInitValue());
    }
}

// Call config checkAndclearStatus, enable source event delay feature, enable event alignment mode, and 
// build the error message for reporting ErrorStatus.
void PD3x_DRIVER::handlePostLoad(int displayCheckAndClearStatus)
{
    const UTL::Adapterboard ab(UTL::TestProg.GetActiveAdapterboard());
    const UTL::PinML &allPins(ab.GetPinList());
    if (allPins.Valid()) {
        Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
        SitesContext site_cxt(LOADED_SITES_TYPE); // will cause LoadedSites to be enforced for the duration of this scope
        utl_IPinML iPins(UTL_GetInternalPinML(allPins));
        iPins.SetFilter(GetPD3xHWAttrFilter());

        const LTXC::Core::Resource &allRsrcs(iPins.GetFilteredTesterBusResource());
        LTXC::Core::TesterBus::ErrorStatus estat;
        LTXC::Core::Register &reg(hwc.getRegister());
        for (LTXC::Core::InstrItemRsrcIter itemItr(allRsrcs); !itemItr.atEnd(); ++itemItr) { // Iterate across all instruments
            LTXC::Core::Instrument &instr(itemItr.getInstrument()); // Get the instrument object
            LTXC::Core::HWContext::ResourcePusher push(hwc, *itemItr); // Push the resource on the context
            instr.fastReset(hwc); // Invoke its fastReset
            instr.checkAndClearStatus(estat); // Check and clear the error status bits before next run
            for (LTXC::Core::SegmentRsrcIter sItr(*itemItr); !sItr.atEnd(); ++sItr) {
                reg.setResource(*sItr);
                using namespace LTXC::PHX_PD3x::SEG1;
                reg.write(CPIN::EVTRG_DLY, (CPIN::EVTRG_DLY_ENEVA_WE | ( 1 << CPIN::EVTRG_DLY_ENEVA_OFFSET))); // enable source event delay feature
                reg.write(PD3::ITRG_CSR_P, (PD3::ITRG_CSR_P_ENEVA_WE | ( 1 << PD3::ITRG_CSR_P_ENEVA_OFFSET))); // enable event alignment mode
            }
        }
        // Build the error message for reporting ErrorStatus
        if (displayCheckAndClearStatus) {
            bool hasError(false);
            std::ostringstream ostr;
            ostr << "PD driver detected following error during PROGRAM_POST_LOAD event:" << std::endl;
            for (LTXC::Core::TesterBus::ErrorStatus::MsgMap::const_iterator sitr(estat.msgMap().begin()), seitr(estat.msgMap().end()); sitr != seitr; ++sitr) {
                for (LTXC::Core::TesterBus::ErrorStatus::ErrList::const_iterator mitr(sitr->second.begin()), meItr(sitr->second.end()); mitr != meItr; ++mitr) {
                    hasError = true;
                    if (sitr->first < 0) ostr <<" System: 0x";
                    else ostr <<" Slot[" << sitr->first << "]: 0x";
                    ostr << std::hex << mitr->first << std::dec << " " << mitr->second << std::endl;
                }
            }
            if (hasError) {
                std::cout << ostr.str().c_str() << std::endl;
            }
        }
    }
}

// Call config checkAndclearStatus, build the error message for reporting ErrorStatus, and stop sequence.
void PD3x_DRIVER::handleEndOfTest(int displayCheckAndClearStatus)
{
    const UTL::Adapterboard ab(UTL::TestProg.GetActiveAdapterboard());
    const UTL::PinML &allPins(ab.GetPinList());
    if (allPins.Valid()) {
        Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
        SitesContext site_cxt(LOADED_SITES_TYPE); // will cause LoadedSites to be enforced for the duration of this scope
        utl_IPinML iPins(UTL_GetInternalPinML(allPins));
        iPins.SetFilter(GetPD3xHWAttrFilter());

        const LTXC::Core::Resource &allRsrcs(iPins.GetFilteredTesterBusResource());
        LTXC::Core::TesterBus::ErrorStatus estat;
        for (LTXC::Core::InstrItemRsrcIter itemItr(allRsrcs); !itemItr.atEnd(); ++itemItr) { // Iterate across all instruments
            LTXC::Core::Instrument &instr(itemItr.getInstrument()); // Get the instrument object
            LTXC::Core::HWContext::ResourcePusher push(hwc, *itemItr); // Push the resource on the context
            instr.fastReset(hwc); // Invoke its fastReset
            instr.checkAndClearStatus(estat); // Check and clear the error status bits before next run
        }
        // Build the error message for reporting ErrorStatus
        if (displayCheckAndClearStatus) {
            bool hasError(false);
            std::ostringstream ostr;
            ostr << "PD driver detected following error during END_OF_TEST event:" << std::endl;
            for (LTXC::Core::TesterBus::ErrorStatus::MsgMap::const_iterator sitr(estat.msgMap().begin()), seitr(estat.msgMap().end()); sitr != seitr; ++sitr) {
                for (LTXC::Core::TesterBus::ErrorStatus::ErrList::const_iterator mitr(sitr->second.begin()), meItr(sitr->second.end()); mitr != meItr; ++mitr) {
                    hasError = true;
                    if (sitr->first < 0) ostr <<" System: 0x";
                    else ostr <<" Slot[" << sitr->first << "]: 0x";
                    ostr << std::hex << mitr->first << std::dec << " " << mitr->second << std::endl;
                }
            }
            if (hasError) {
                std::cout << ostr.str().c_str() << std::endl;
            }
        }

        // stop sequencer
        LTXC::Core::Register &reg(hwc.getRegister());
        LTXC::Core::SiteHelper siteHelper;
        siteHelper.changeSites(LTXC::Core::ResourceManager::Reference().getLoadedSites());
        for (LTXC::Core::SegmentRsrcIter segItr(allRsrcs); !segItr.atEnd(); ++segItr) {
            reg.setResource(*segItr);
            reg.write(LTXC::PHX_PD3x::SEG1::PD3::VGEN_CSR, LTXC::PHX_PD3x::SEG1::PD3::VGEN_CSR_CPU_HALT); // initiate sequencer stop
        }
    }
}

// Set compliance mode to Mode 1 (12.5V) before calling config fullReset since fullReset programs hardware values for the default Mode 1.
// Set the caches to default values for Mode 1.
void PD3x_DRIVER::handlePostUnload()
{
    const UTL::Adapterboard ab(UTL::TestProg.GetActiveAdapterboard());
    const UTL::PinML &allPins(ab.GetPinList());
    if (allPins.Valid()) {
        Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
        SitesContext site_cxt(LOADED_SITES_TYPE); // will cause LoadedSites to be enforced for the duration of this scope
        utl_IPinML iPins(UTL_GetInternalPinML(allPins));
        iPins.SetFilter(GetPD3xHWAttrFilter());

        if (iPins.GetFilteredTesterBusResource().any()) { 
            // Go to the 12.5V compliance mode serially with 4mS delay between one board and next board
            // to avoid the shutdown issue when multiple boards are reset in the fullReset.
            RuntimeManager::Reference().setComplianceMode(iPins, COMPLIANCE_MODE_12p5V);
        }

        const LTXC::Core::Resource& allRsrcs(iPins.GetFilteredTesterBusResource());
        for(LTXC::Core::InstrTypeRsrcIter typeItr(allRsrcs); !typeItr.atEnd(); ++typeItr) {
            Core::HWContext::ResourcePusher push(hwc, *typeItr);
            typeItr->getInstrument().fullReset(hwc); // call config driver to do full reset
        }

        setDefaultCaches(iPins);
    }
}

// Do the fast reset by programing hardware and cache values to the default values base on compliance mode (12.5V or 25V).
// This function does not change the compliance mode to 12.5V.
void PD3x_DRIVER::handleResetTest()
{
    const UTL::Adapterboard ab(UTL::TestProg.GetActiveAdapterboard());
    const UTL::PinML &allPins(ab.GetPinList());
    if (allPins.Valid()) {
        Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
        SitesContext site_cxt(LOADED_SITES_TYPE); // will cause LoadedSites to be enforced for the duration of this scope
        utl_IPinML iPins(UTL_GetInternalPinML(allPins));
        iPins.SetFilter(GetPD3xHWAttrFilter());

        const LTXC::Core::Resource &allRsrcs(iPins.GetFilteredTesterBusResource());
        LTXC::Core::Register &reg(hwc.getRegister());
        RuntimeManager &runtimeManager(RuntimeManager::Reference());
        for (LTXC::Core::InstrItemRsrcIter itemItr(allRsrcs); !itemItr.atEnd(); ++itemItr) { // Iterate across all PD3x instruments
            const int slot(itemItr.getSlotId());
            ComplianceModeS cMode;
            runtimeManager.getComplianceMode(slot, cMode);

            for (LTXC::Core::SegmentRsrcIter sItr(*itemItr); !sItr.atEnd(); ++sItr) {
                const Core::Resource & rsrc(*sItr);
                reg.setResource(rsrc);

                // reset PE/PMU related registers

                // initialize connection 
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_EN_WE |
                    PE_DUT_CONNECT_DCL_LOAD_WE |
                    PE_DUT_CONNECT_PMU_CONNECT_WE |
                    PE_DUT_CONNECT_DCL_CONNECT_WE);
                reg.write(PE_CSR, PE_CSR_SCK_DIS_WE); // disable the SPI clock to the pmu device.
                // FW requires to poll for PE_BUSY after writing PE_CSR since it is a global register
                waitForBusyStatus(reg, rsrc, "PE_BUSY", Core::HwStatus::IsClear, 10000);

                // set MI mode
                reg.write(PE_DUT_CONNECT, PE_DUT_CONNECT_MEASURE_WE | ((0 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
                if (cMode == COMPLIANCE_MODE_12p5V) {
                    // set vrange to 12.5V
                    reg.write(PE_RNG, PE_RNG_MV_LV_RNG_WE | ((0 << PE_RNG_MV_LV_RNG_OFFSET) & PE_RNG_MV_LV_RNG));
                } else {
                    // set vrange to 25V
                    reg.write(PE_CSR, PE_CSR_MV_HV_RNG_WE | PE_CSR_MV_HV_RNG); // 1 for the 0V to +25V range
                }
                // set Irange to 4mA
                reg.write(PE_RNG, PE_RNG_MI_WE | ((3 << PE_RNG_MI_OFFSET) & PE_RNG_MI));
                // set rload to 0 or 252K Ohms
                reg.write(PE_RLOAD, 0x0);

                // set RLOADI_REF to 2mA
                reg.write(PE_RLOADI_REF, convertDouble2Int(2e-3, PE_RLOADI_REF_VAL_LSB));

                // set IClamp to 2mA
                setIClamp(reg, 2e-3);

                // set isink to 0A
                reg.write(PE_ISINK_REF, 0x0);
                // set isource to 0A
                reg.write(PE_ISOURCE_REF, 0x0);
                // set vref to 0V
                reg.write(PE_VREF_REF, 0x0);
                if (cMode == COMPLIANCE_MODE_12p5V) {
                    // set vclampHi to 12.5V and vclampLo to -12.5V
                    setVClamp(reg, 12.5, -12.5);
                } else {
                    // set vclampHi to 25V and vclampLo to -2V
                    setVClamp(reg, 25.0, -2.0);
                }
                // set iforce to 0A
                reg.write(PE_FI_REF, 0x0);
                // set vforce to 0V
                reg.write(PE_FV_REF, 0x0);
                // disconnect PMU and set FV mode
                reg.write(PE_DUT_CONNECT,
                    PE_DUT_CONNECT_PMU_CONNECT_WE | ((0 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT) |
                    PE_DUT_CONNECT_PMU_EN_WE | ((1 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
                if (cMode == COMPLIANCE_MODE_12p5V) {
                    // set the PE_CMP_VOH to -12.5V
                    reg.write(PE_CMP_VOH_REF, convertDouble2Int(-12.5, PE_CMP_VOH_REF_VAL_LSB, PE_CMP_VOH_REF_VAL));
                    // set the PE_CMP_VOL to -12.5V
                    reg.write(PE_CMP_VOL_REF, convertDouble2Int(-12.5, PE_CMP_VOL_REF_VAL_LSB, PE_CMP_VOL_REF_VAL));
                } else {
                    // set the PE_CMP_VOH to -2V
                    reg.write(PE_CMP_VOH_REF, convertDouble2Int(-2.0, PE_CMP_VOH_REF_VAL_LSB, PE_CMP_VOH_REF_VAL));
                    // set the PE_CMP_VOL to -2V
                    reg.write(PE_CMP_VOL_REF, convertDouble2Int(-2.0, PE_CMP_VOL_REF_VAL_LSB, PE_CMP_VOL_REF_VAL));
                }

                // reset ADC and DAC
                reg.write(TRIG_DLY, TRIG_DLY_EN_WE);
                reg.write(TRIG_SIZE, (TRIG_SIZE_VAL_RESET << TRIG_SIZE_VAL_OFFSET) & TRIG_SIZE_VAL);
                reg.write(MEASURE_SIZE, (MEASURE_SIZE_VAL_RESET << MEASURE_SIZE_VAL_OFFSET) & MEASURE_SIZE_VAL);
                reg.write(AVG_SIZE, (AVG_SIZE_VAL_RESET << AVG_SIZE_VAL_OFFSET) & AVG_SIZE_VAL);
                reg.write(SAMPLE_INT, SAMPLE_INT_VAL_WE | ((DEF_SAMPLE_INT_VAL << SAMPLE_INT_VAL_OFFSET) & SAMPLE_INT_VAL)); // default low sample rate (8.19 usec)
                reg.write(ADC_CAL_MODE, ADC_CAL_MODE_ADC_CAL_INH_WE | ADC_CAL_MODE_ADC_CAL_CM_INH_WE);

                // reset switches related registers
                reg.write(CPSW_ST0,
                    CPSW_ST0_GND_SENSE4_WE     | CPSW_ST0_GND_SENSE3_WE | CPSW_ST0_GND_SENSE2_WE | CPSW_ST0_GND_SENSE1_WE |
                    CPSW_ST0_CAL_SENSE4_WE     | CPSW_ST0_CAL_SENSE3_WE | CPSW_ST0_CAL_SENSE2_WE | CPSW_ST0_CAL_SENSE1_WE |
                    CPSW_ST0_BD_CAL_MON_REF_WE | CPSW_ST0_BD_CAL_MON_WE | CPSW_ST0_CAL_HS_TIE_WE | CPSW_ST0_CDAC_TIE_WE   |
                    CPSW_ST0_GS4_TIE_WE        | CPSW_ST0_GS3_TIE_WE    | CPSW_ST0_GS2_TIE_WE    | CPSW_ST0_GS1_TIE_WE);
                reg.write(CPSW_ST1,
                    CPSW_ST1_953KS_WE | CPSW_ST1_200KS_WE | CPSW_ST1_47K5S_WE | CPSW_ST1_10K2S_WE |
                    CPSW_ST1_2K37S_WE | CPSW_ST1_499RS_WE | CPSW_ST1_100RS_WE | CPSW_ST1_24R9S_WE |
                    CPSW_ST1_953KF_WE | CPSW_ST1_200KF_WE | CPSW_ST1_47K5F_WE | CPSW_ST1_10K2F_WE |
                    CPSW_ST1_2K37F_WE | CPSW_ST1_499RF_WE | CPSW_ST1_100RF_WE | CPSW_ST1_24R9F_WE);
                reg.write(CPSW_ST2,
                    CPSW_ST2_CDAC4_CF4_WE | CPSW_ST2_CDAC3_CF3_WE | CPSW_ST2_CDAC2_CF2_WE | CPSW_ST2_CDAC1_CF1_WE |
                    CPSW_ST2_CDAC4_HS_WE  | CPSW_ST2_CDAC3_HS_WE  | CPSW_ST2_CDAC2_HS_WE  | CPSW_ST2_CDAC1_HS_WE  |
                    CPSW_ST2_CX_39_WE     | CPSW_ST2_CX_38_WE     | CPSW_ST2_K_F3_WE      | CPSW_ST2_K_F2_WE      |
                    CPSW_ST2_K_F1_WE      | CPSW_ST2_K_F0_WE      | CPSW_ST2_R_2P5V_WE    | CPSW_ST2_R_0V_WE);
                reg.write(CPSW_ST3,
                    CPSW_ST3_GND_LS_WE | CPSW_ST3_R_COM_LS_WE | CPSW_ST3_CDAC_HS_WE | CPSW_ST3_CDAC_HR_WE |
                    CPSW_ST3_CX_51_WE  | CPSW_ST3_CX_50_WE    | CPSW_ST3_CX_49_WE   | CPSW_ST3_CX_48_WE);
                reg.write(CHSW_STATE, CHSW_STATE_K_ADC_WE | CHSW_STATE_K_PMU_WE);

                // wait 10 ms for ADC to stabilize
                reg.waitForTag(reg.getTag(10000));
            }
        }
        setDefaultCaches(iPins);
    }
}


        
void PD3x_DRIVER::verifyAdapterBoard()
{
    const UTL::Adapterboard ab(UTL::TestProg.GetActiveAdapterboard());
    const int numPins(ab.GetNumberOfPins());
    bool errorFound(false);
    for (int pinIndex(0); pinIndex < numPins; pinIndex++) {
        AdapterPinInfo pinInfo(ab.GetPinInfo(pinIndex));
        PinML pin(pinInfo.Pin);
        utl_IPinML iPin(UTL_GetInternalPinML(pin));
        iPin.SetFilter(GetPD3xHWAttrFilter());
        const Core::Resource rsrc(iPin.GetFilteredTesterBusResource());
        if (rsrc.empty() == false) {

            PINTYPE_TYPE pinType(pinInfo.Type.GetBasicType());
            if (pinType != PINTYPE_VI_PIN) {
                errorFound = true;
                
                ostringstream errMsg;
                errMsg << "Invalid PinType '" << getPinTypeName(pinType) << "' for pin " << pinInfo.PinName
                       << ". The PD3x instrument only supports PinType VIPin."; 
                UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str());
                
            }
        }
    }
    if (errorFound) {
        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, "Invalid PinTpes for PD3x,check the Advisory messages for more details");
        
    }
}


void PD3x_DRIVER::ProcessEvent(UTL_DRIVER_EVENT driver_event)
{
    static int displayCheckAndClearStatus(-1);
    if (displayCheckAndClearStatus < 0) {
        const char *displayCheckAndClearStatusStr(getenv("PD_DISPLAY_CHECK_AND_CLEAR_STATUS"));
        displayCheckAndClearStatus = (displayCheckAndClearStatusStr != NULL) ? 1 : 0;
    }
    switch (driver_event) {
    case UTL_DRIVER_EVENT_POST_INITIALIZE: 
        // Do nothing here since bootTP already calls the Config PD3xModuleSection::configFinalize() and PD3xModuleSection::selfReset()
        // to do the hardware initialization as the following sequence:
        // bootTP()
        //   PD3xBase::hwConfig()
        //     Instrument::hwConfig()
        //       Instrument::finalizeConfig()
        //         Instrument::doConfigFinal()
        //           InstrumentConfig::configFinalize()
        //             PD3xModuleSection::configFinalize()
        //               PD3xModuleSection::isAlive()
        //           PD3xBase::configFinalize() - reset to Mode 1 (12.5V compliance mode) once per board
        //   lcap->setS("Config.Reset", "SystemInitialize")
        //     PD3xBase::initialize()
        //       Instrument::initSerial()
        //         PD3xBase::selfInit() - 1 time per board
        //           calData->writeDataToHw() - 1 time per board
        //         PD3xModuleSection::selfInit() - 4 times for 4 sections per board
        //           PD3xModuleSection::selfReset() (full hw initialize) - 4 times for 4 sections per board 
        break;
    case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:
        // Do nothing here since bootTP already calls the Config PD3xModuleSection::configFinalize() and PD3xModuleSection::selfReset().
        // See the comment in the POST_INITIALIZE above.
        break;
    case UTL_DRIVER_EVENT_PROGRAM_PINMAP:
        // Initialize all property cache to match the hardware
        for (int idx(GetPropertiesNum()); --idx >= 0;) {
            UTL_PROPERTY* p( GetProperty(idx) );
            if ( p )
                p->InitializeCache();
        }
        verifyAdapterBoard();

        // mark the PatternExec objects dirty so they will run ExecPrep again.
        PD_PatternExecMgr::getInstance()->MarkExecsDirty();

        // After this event, the PD3x_PIN_TYPE_INTERPRETER::Write is called.
        // Then it calls Initialize property after all pintyes are processed and compliance mode is set per slot.
        // Here is the sequence:
        // utl_SendPinTypeProperty()
        //   PM->WriteProperty()
        //     ...
        //       PD3x_PIN_TYPE_INTERPRETER::Wrtie()
        //         PD3x_PIN_TYPE_INTERPRETER::determineComplianceMode()
        //           RuntimeManager::PerInstrumentInfo::reEnforceCompliance()
        break;
    case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:
        // Call config checkAndclearStatus, enable source event delay feature, enable event alignment mode, and 
        // build the error message for reporting ErrorStatus
        handlePostLoad(displayCheckAndClearStatus);
        break;
    case UTL_DRIVER_EVENT_PROGRAM_START: // = SOT
        // Nothing to do here
        break;
    case UTL_DRIVER_EVENT_START_LOT:
        // Nothing to do here
        break;
    case UTL_DRIVER_EVENT_END_OF_TEST: // = EOT
        // Call config checkAndclearStatus, build the error message for reporting ErrorStatus, and stop sequence.
        handleEndOfTest(displayCheckAndClearStatus);
        break;
    case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
        // Nothing to do here
        break;
    case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
        // Call the RuntimeManager::setComplianceMode to set Mode 1 (12.5V) and Config PD3xBase::fullReset
        // to power down before completing the test program unload as the following sequence:
        //  PD3xBase::fullReset()
        //   Instrument::resetSerial()
        //     PD3xBase::selfReset()
        //       PD3xModuleSection::selfReset() - (full hw initialize)
        handlePostUnload();
        break;
    case UTL_DRIVER_EVENT_POWER_CYCLED:
        // Not supported for DMDx tester currently
        break;
    case UTL_DRIVER_EVENT_VT_SUSPEND:
        // Nothing to do here
        break;
    case UTL_DRIVER_EVENT_VT_RESUME:
        // Nothing to do here
        break;
    case UTL_DRIVER_EVENT_RESET_TEST: {
        // Do the fast reset by programing hardware and cache values to the default values base on compliance mode (12.5V or 25V).
        // This function does not change the compliance mode to 12.5V.
        // TODO: wait for the design on what we are supposed to do to handle the reset test event
        //handleResetTest();
        break;
    }
    default:
        break;
    }
}

