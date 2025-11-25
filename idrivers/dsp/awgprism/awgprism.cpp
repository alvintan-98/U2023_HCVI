/*************************************************************************\
* (c) Copyright 2018-2019, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "awgprism.h"
#include "awgprism_gdt.h"
#include <algorithm>    // std::max, std::min
#include <forward_list>
#include <list>
#include <map>
#include <mutex>
#include "config/infrastructures/PhxInfrastruc/databus/CpiStatusPoolerSupport.h"
#include "config/phx_prism/PRISMGlobals.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "cosmos/cosmlib/numeric/EngValue.h" // for SecondsValue
#include "dev/UTL_LevelsSupport.h"
#include "Profiler/Region_Timer.hxx"
#include "support_lib/prism/config/prismChannelIter.h"
#include "support_lib/prism/config/prismConfigSupport.h"
#include "support_lib/prism/idriver/prismConnectStates.h"
#include "target_name.h" // for BUILD_ID
#include "XDB/Phoenix/derived/registers/PHX_PRISM.h"
#include <iomanip>      // std::setw

#define UTL_ERR_UNSUPPORTED_API UTL_ERR_INVALID_PARAMETER

using namespace LTXC;
using namespace LTXC::PHX_PRISM;
using namespace LTXC::PHX_PRISM::SEG1::PRISM; // For all PRISM registers

namespace {
    UTL_PROPERTY_MANAGER *propMgr(NULL);
    UTL_DELAY_MANAGER *delayMgr(NULL);
    UTL_WAVEFORM_MANAGER *waveformMgr(NULL);
    unsigned int awgDebugFlags = 0; // Flags for AWG PRISM debug (BIT_0 - Apply AC Cal, BIT_1 - Debug AC Cal, BIT_2 - Not used, BIT_3 - Not used, ...)
    double calCoefficientMap[MAX_CHANNELS_PER_BOARD_AWGPRISM][4][4] = {
        //                      0.1V range                                          0.5V range                                          1V range                         disconnect
        { {-4.6191e-03, 8.6930e-03, -1.9815e-05, 5.3790e-08}, {-4.2240e-03, 8.9444e-03, -2.5062e-05, 7.4441e-08}, {-1.5288e-02, 9.8643e-03, -4.6571e-05, 1.7810e-07}, {0.0, 0.0, 0.0, 0.0} }, // channel 1
        { {-4.2651e-03, 8.7681e-03, -2.1062e-05, 5.5391e-08}, {-5.0911e-03, 9.0046e-03, -2.6038e-05, 7.5873e-08}, {-1.3608e-02, 1.0128e-02, -5.0262e-05, 1.8759e-07}, {0.0, 0.0, 0.0, 0.0} }, // channel 2
        { {-4.1227e-03, 8.9203e-03, -2.2021e-05, 5.7822e-08}, {-5.6752e-03, 9.0476e-03, -2.6203e-05, 7.7057e-08}, {-1.5533e-02, 9.9635e-03, -4.9170e-05, 1.8833e-07}, {0.0, 0.0, 0.0, 0.0} }, // channel 3
        { {-3.5478e-03, 8.9236e-03, -1.9670e-05, 4.9215e-08}, {-5.4163e-03, 9.2228e-03, -2.5608e-05, 7.2798e-08}, {-1.3128e-02, 1.0232e-02, -4.9650e-05, 1.8855e-07}, {0.0, 0.0, 0.0, 0.0} }, // channel 4
        { {-3.1754e-03, 9.0360e-03, -2.0445e-05, 5.3109e-08}, {-5.2648e-03, 9.1833e-03, -2.5101e-05, 7.3076e-08}, {-1.3312e-02, 1.0399e-02, -5.2798e-05, 2.0305e-07}, {0.0, 0.0, 0.0, 0.0} }, // channel 5
        { {-3.0300e-03, 9.1290e-03, -2.0976e-05, 5.5564e-08}, {-5.2930e-03, 9.3351e-03, -2.5906e-05, 7.7377e-08}, {-1.3807e-02, 1.0346e-02, -5.1372e-05, 2.0222e-07}, {0.0, 0.0, 0.0, 0.0} }, // channel 6
        { {-1.8079e-03, 9.0586e-03, -1.9422e-05, 4.8915e-08}, {-4.0778e-03, 9.5356e-03, -2.6721e-05, 7.5890e-08}, {-1.4008e-02, 1.0297e-02, -5.0434e-05, 1.9859e-07}, {0.0, 0.0, 0.0, 0.0} }, // channel 7
        { {-9.3259e-04, 9.1265e-03, -1.5047e-05, 3.3790e-08}, {-1.6383e-03, 9.5076e-03, -2.2330e-05, 6.3632e-08}, {-1.1276e-02, 1.0279e-02, -4.6608e-05, 1.8828e-07}, {0.0, 0.0, 0.0, 0.0} }  // channel 8
    };
  
    std::string const statusConnectBusy("CONNECT_BUSY");    // dut/vcm relay connect busy
    std::string const statusVoffsetDacBusy("SRC_DAC_BUSY"); // vdc/vcm dacs busy
    std::string const statusSeqBusy("SRC_SEQ_BUSY");        // src sequencer busy
    std::string const statusSrcBusy("SRC_BUSY");            // src busy
    std::string const statusVoffsetDacBusyAndConnectBusy("SRC_DAC_BUSY,CONNECT_BUSY"); // vdc/vcm dacs busy and connect busy
    std::string const statusSeqBusyAndConnectBusy("SRC_SEQ_BUSY,CONNECT_BUSY");        // src sequencer busy and connect busy
    int const usTimeoutMaxBusy(100000);          // large timeout, never should occur unless FW is broken
    int /* const */ usTimeoutMaxSeqBusy(100000); // ~5.53us + usTimeoutMaxSeqBusyDis with 200% margin
    unsigned int /* const */ usTagDelay(0);      // Timeout value to use as GetTag(usTagDelay)
  
    // AWGPRISM is a plugin idriver. It is loaded by our instrument ConfigDriver.
    // This eliminates the "extern C get_<>_driver_instance() method.
    class AWGPRISMFactory : public UTL_DRIVER_MANAGER::PluginFactory<AWGPRISM_DRIVER> {
    public:
        AWGPRISMFactory() : UTL_DRIVER_MANAGER::UTL_DRIVER_MANAGER::PluginFactory<AWGPRISM_DRIVER>(UTL_DRIVER_NAME_AWGPRISM) {
            propMgr = getPropertyManager();
            waveformMgr = UTL_WAVEFORM_MANAGER::GetDSPInstance();
            delayMgr = UTL_DELAY_MANAGER::GetDelayManager();
        }
        ~AWGPRISMFactory() { /* Intentionally left blank */ }
    };
    AWGPRISMFactory myFac;  // Our load-time instantiator. Replaces the extern C get_driver interface.
  
    // properties
    // These are the properties to be used in the setup_structures.
    // If its a enumeration type then AddConstraint will be used instead of
    // getconstraints(UTL_PROPERTY_ENUM_MUX_PM1D).
  
    // If the property constraints are not a function of the setup (e.g. range)
    // the UTL_PROPERTY_CONSTANT_CONSTRAINTS bit should be used in the property
    // description and the new type of GetConstraints method should be
    // implemented. In this scenario the base class Validate functions for
    // HW types and pins will pick up the constraints and don't need to be
    // implemented in this class.
    // UTL_PROPERTY_CONSTANT_CONSTRAINTS is default now you specify when there are not constant constraints
  
    UTL_PROPERTY_PINBASE_INDEXER const *indexerDef(&UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer());
  
    // Sampling Clocks
    double const AWGPRISM_TONE_FREQUENCY_MIN(0.0);
    double const AWGPRISM_TONE_FREQUENCY_MAX(200e6);
  
    // Gain/Range
    unsigned const SRC_REL_RNG_SEL_1V(0x2u);
    unsigned const SRC_REL_RNG_SEL_0p5V(0x1u);
    unsigned const SRC_REL_RNG_SEL_0p1V(0x0u);
    double const AWGPRISM_RANGE_WF(-DBL_MAX); // waveform range
    double const AWGPRISM_RANGE_UNSET(DBL_MAX); // sequence range not set by user
  
    double const AWGPRISM_DUT_IMPEDANCE_MIN = 1.0;            // Arbitary number (anything > 0   Ohms should be valid)
    double const AWGPRISM_DUT_IMPEDANCE_MAX = 10.0e6;         // Arbitary number (anything > 10M Ohms will be treated as HiZ)
    double const AWGPRISM_OUTPUT_IMPEDANCE = 50.0;
  
    // Warning must register as UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS
    // template class for properties dependant on DUTImpedance
    // per pin Constraints are scaled with the DUTImpedance and trimmed to the user pin type constraints
    template<typename TBase, typename TValue>
    class AWGPRISM_PR_NUM_MUX_PM1D_WITH_IMPEDANCE : public TBase
    {
    protected:
        static UTL::SV_TYPE const ITER_SVTYPE = TValue::TYPE;
        typedef typename TBase::TFund TFund;
    public:
        AWGPRISM_PR_NUM_MUX_PM1D_WITH_IMPEDANCE(UTL_DSP_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcPerBucket, TFund mini, TFund maxi, TFund init, unsigned muxMax, UTL_PROPERTY_FLOAT_PM1D const *const prImpedance) :
            TBase(propertyId, usageFlags, maxRsrcPerBucket, init, muxMax),
            minhw(mini), maxhw(maxi),
            prImpedance(prImpedance) {
        }
        virtual ~AWGPRISM_PR_NUM_MUX_PM1D_WITH_IMPEDANCE() { /* Intentionally left blank */ }
  
        void GetConstraints(utl_IPinML const &pins, TValue &mini, TValue &maxi) const {
            PTConstraintHelper ptHelper;
            utl_IPinMLIter pinItr;
            utl_IRWDataM1DIter<ITER_SVTYPE> minItr(mini, pinItr);
            utl_IRWDataM1DIter<ITER_SVTYPE> maxItr(maxi, pinItr);
            for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
                getConstraints(*pinItr, ptHelper, *minItr, *maxItr);
            }
        }
  
        void getConstraints(utl_PinSRec const &pinSRec, PTConstraintHelper &ptHelper, TFund &mini, TFund &maxi) const {
            double const impedance(prImpedance->GetCache(pinSRec.GetInstance()));
            bool const isImpedanceHiZ(impedance <= 0.0 || impedance >= AWGPRISM_DUT_IMPEDANCE_MAX);
            if (isImpedanceHiZ) {
                mini = minhw;
                maxi = maxhw;
            }
            else {
                double const impedanceRatio(impedance / (AWGPRISM_OUTPUT_IMPEDANCE + impedance));
                mini = minhw * impedanceRatio;
                maxi = maxhw * impedanceRatio;
            }
  
            // trim to user pintype constraint
            FloatS csmin, csmax;
            ptHelper.getPTConstraints(pinSRec, csmin, csmax);
            if (csmin != UTL_VOID && mini < csmin)
                mini = csmin;
            if (csmax != UTL_VOID && maxi > csmax)
                maxi = csmax;
        }
      
        // trick to be able to define template<> void xxx::Validate(...)
        //bool Validate(utl_IPinML const &pins, TValue const &value) const {
        //  return TBase::Validate(pins, value);
        //}
  
        // trick to be able to define template<> void xxx::Write(...)
        //void Write(utl_IPinML const &pins, TValue const &value) {
        //  TBase::Write(pins, value);
        //}
  
    private:
        TFund minhw, maxhw;
        UTL_PROPERTY_FLOAT_PM1D const *const prImpedance;
    };
    typedef AWGPRISM_PR_NUM_MUX_PM1D_WITH_IMPEDANCE<UTL_PROPERTY_FLOAT_MUX_PM1D, FloatM1D> AWGPRISM_PR_FLOAT_MUX_PM1D_WITH_IMPEDANCE;
  
    // ---------------------------------------------------------------------------
  
    // DUT Impedance (cache only)
    class AWGPRISM_PR_DUT_IMPEDANCE : public UTL_PROPERTY_FLOAT_PM1D
    {
    public:
        AWGPRISM_PR_DUT_IMPEDANCE(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int instance_num);
        void GetConstraints(double &min, double &max) const;
        void SetChannelCache(const utl_IPinML &pins, const double impedance); // used in Initialize
    }; // class AWGPRISM_PR_DUT_IMPEDANCE
  
    // ---------------------------------------------------------------------------
    // Initialization
    class AWGPRISM_PR_INITIALIZE: public UTL_PROPERTY_INT_PINML
    {
    public:
        AWGPRISM_PR_INITIALIZE(UTL_DSP_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
            UTL_PROPERTY_INT_PINML(propertyId, usageFlags), sharedConnectControl(PrismConnectState::getInstance())
        { /* Intentionally left blank */ }
  
        bool Validate(utl_IPinML const &pins, int const &value) const;
        void Write(utl_IPinML const &pins, int const &value);
    private:
        PrismConnectState *sharedConnectControl;
    };
  
    // ---------------------------------------------------------------------------
  
    class AWGPRISM_PR_VCM_OFFSET_MODE : public UTL_PROPERTY_ENUM_MUX_PM1D<DSP_OFFSET_MODE>
    {
    public:
        AWGPRISM_PR_VCM_OFFSET_MODE(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int instance_num, unsigned mux_paths_num);
  
        bool Validate(const utl_IPinML& pins, const DSPOffsetModeM1D& value) const;
        void Write(const utl_IPinML& pins, const DSPOffsetModeM1D& value);
    }; // class AWGPRISM_PR_VCM_OFFSET_MODE
  
    // ---------------------------------------------------------------------------
  
    // Common-mode offset voltage (Vcm)
    double const AWGPRISM_COMMON_MODE_OFFSET_MIN = -1.2;
    double const AWGPRISM_COMMON_MODE_OFFSET_MAX = 3.3;
    double const rampVoltage = 50.0e-3;  // 50mv
    int const usRampWaitTime = 10; // 10us

    class AWGPRISM_PR_VCM_OFFSET : public UTL_PROPERTY_FLOAT_MUX_PM1D
    {
    public:
        AWGPRISM_PR_VCM_OFFSET(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int instance_num, unsigned mux_paths_num);
        void GetConstraints(double &min, double &max) const;
        void getConstraints(const utl_PinSRec& pinSRec, PTConstraintHelper &ptHelper, double &min, double &max) const;
        void GetConstraints(const utl_IPinML& pins, FloatM1D &min, FloatM1D &max) const;
        bool Validate(const utl_IPinML& pins, const FloatM1D& value) const;
        void Write(const utl_IPinML& pins, const FloatM1D& value);
        FloatS GetCacheWithMode(const int instance) const;
        static void RampToDesiredVoltage(Core::ResourceItem const &rItem, Core::Register &reg, const double& prevValue, const double& newValue);
    }; // class AWGPRISM_PR_VCM_OFFSET

    class AWGPRISM_PR_VCM_OFFSET_WITH_IMPEDANCE : public UTL_PROPERTY_FLOAT_MUX_PM1D
    {
    public:
        AWGPRISM_PR_VCM_OFFSET_WITH_IMPEDANCE(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int instance_num, unsigned mux_paths_num);
    };
  
    // ---------------------------------------------------------------------------
  
    // DC Offset, Vdc (Differential Offset)
    double const AWGPRISM_STATIC_DC_MIN = -0.650;  // DC Offset: +/-650mV (1.3V Diff)
    double const AWGPRISM_STATIC_DC_MAX = +0.650;  // DC Offset: +/-650mV (1.3V Diff)

    class AWGPRISM_PR_STATIC_DC : public UTL_PROPERTY_FLOAT_MUX_PM1D
    {
    public:
        AWGPRISM_PR_STATIC_DC(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int instance_num, unsigned mux_paths_num);
        void GetConstraints(double &min, double &max) const;
        void GetConstraints(const utl_IPinML& pins, FloatM1D &min, FloatM1D &max) const;
        void getConstraints(utl_PinSRec const &pinSRec, double &mini, double &maxi) const;
        void getPTConstraints(utl_PinSRec const &pinSRec, PTConstraintHelper &ptHelper, double &mini, double &maxi) const;
        bool Validate(const utl_IPinML& pins, const FloatM1D& value) const;
        void Write (const utl_IPinML& pins, const FloatM1D& value);
        static void RampToDesiredVoltage(Core::ResourceItem const &rItem, Core::Register &reg, const double& prevValue, const double& newValue);
    }; // class AWGPRISM_PR_STATIC_DC

    class AWGPRISM_PR_STATIC_DC_WITH_IMPEDANCE : public UTL_PROPERTY_FLOAT_MUX_PM1D
    {
    public:
        AWGPRISM_PR_STATIC_DC_WITH_IMPEDANCE(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int instance_num, unsigned mux_paths_num);
    };
  
    // ---------------------------------------------------------------------------
  
    class AWGPRISM_PR_WAVEFORM_SETUP_READ : public UTL_PROPERTY_STRUCT_PINML
    {
    public:
        AWGPRISM_PR_WAVEFORM_SETUP_READ(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) :
            UTL_PROPERTY_STRUCT_PINML(property_id, description)
        { /* Intentionally left blank */ }
        void Read(utl_IPinML const &pins, UTL_GENERIC_STRUCT &value);
    };
  
    // ---------------------------------------------------------------------------
  
    class AWGPRISM_PR_CONNECT : public UTL_PROPERTY_STRUCT_PINML
    {
    public:
        AWGPRISM_PR_CONNECT(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) :
            UTL_PROPERTY_STRUCT_PINML(property_id, description), sharedConnectControl(PrismConnectState::getInstance())
        { /* Intentionally left blank */ }
    
        bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
        void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
    private:
        PrismConnectState *sharedConnectControl;
    };
  
    class AWGPRISM_PR_CONNECT_STATE : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
    {
    public:
        AWGPRISM_PR_CONNECT_STATE(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources, CONNECT_STATE initValue, DSPConnectPathS path) :
            UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>(property_id, description, maxResources, initValue, *indexerDef),
            connectPath(path), sharedConnectControl(PrismConnectState::getInstance())
        { /* Intentionally left blank */ }
    
        void Read (const utl_IPinML& pins, ConnectStateM1D& value);
    
    private:
        DSPConnectPathS connectPath;
        PrismConnectState *sharedConnectControl;
    };
  
    class AWGPRISM_PR_CONNECT_MODE : public UTL_PROPERTY_ENUM_MUX_PM1D<DSP_CONNECT_MODE>
    {
    public:
        AWGPRISM_PR_CONNECT_MODE(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources, DSP_CONNECT_MODE initValue, int maxResourcesPerBucket, DSPConnectPathS path) :
            UTL_PROPERTY_ENUM_MUX_PM1D<DSP_CONNECT_MODE>(property_id, description, maxResources, initValue, maxResourcesPerBucket),
            connectPath(path), sharedConnectControl(PrismConnectState::getInstance())
        { /* Intentionally left blank */ }
    
        void Read (const utl_IPinML& pins, DSPConnectModeM1D& value);
    
    private:
        DSPConnectPathS connectPath;
        PrismConnectState *sharedConnectControl;
    };
  
  
    // ---------------------------------------------------------------------------
  
    class AWGPRISM_PR_SAMPLE_CLOCK : public UTL_PROPERTY_STRUCT_PINML
    {
    public:
        // constructor
        AWGPRISM_PR_SAMPLE_CLOCK(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) :
            UTL_PROPERTY_STRUCT_PINML(property_id, description)
        { /* Intentionally left blank */ }
    
        bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    };
  
    // ---------------------------------------------------------------------------
  
    class AWGPRISM_PR_TRIGGER_CONNECT : public UTL_PROPERTY_STRUCT_PINML
    {
    public:
        AWGPRISM_PR_TRIGGER_CONNECT(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) :
            UTL_PROPERTY_STRUCT_PINML(property_id, description)
        { /* Intentionally left blank */ }
    
        bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
        void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
    };
  
    // ---------------------------------------------------------------------------
  
    // Trigger Delay
    double const ITRG_CSR_DLY_LSB(20e-9);
    double const AWGPRISM_TRIG_DLY_MIN = 0.0;
    double const AWGPRISM_TRIG_DLY_MAX = ITRG_CSR_DLY * ITRG_CSR_DLY_LSB; // 20 bit value for delay
  
    class AWGPRISM_PR_TRIGGER_DELAY : public UTL_PROPERTY_FLOAT_MUX_PM1D
    {
    public:
        AWGPRISM_PR_TRIGGER_DELAY (UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources, int muxPaths) :
            UTL_PROPERTY_FLOAT_MUX_PM1D (property_id, description, maxResources, 0.0, muxPaths)
        { /* Intentionally left blank */ }
    
        bool Validate (const utl_IPinML& pins, const FloatM1D& value) const;
        void Write (const utl_IPinML& pins, const FloatM1D& delay);
        void Read (const utl_IPinML& pins, FloatM1D& delay);
    };
  
    // ---------------------------------------------------------------------------
  
    // AWG Sequencing
    int const AWGPRISM_WAVELET_MAX(512);
  
    // Execution
    /**
     * AWGPRISM_PR_PREPARE
     * ATOMIC PROPERTY
     *
     * Prepares hardware by writing out values in a Waveform or Sequence instance to the
     * underlying hardware. The following are written:
     *
     *   UTL_DSP_PR_RANGE
     *   UTL_DSP_PR_AMPLITUDE
     *   UTL_DSP_PR_FREQUENCY
     *   UTL_DSP_PR_PHASE
     *   UTL_DSP_PR_DC_OFFSET
     *   Notice that filters, points, loop and sample rate pr are not listed because they are not mutable
     *
     * These values are subsequently read by the user issuing "Get" statements to
     * the generic driver.
     * Another important function of the Prepare handling is to define instrument
     * based waveforms/sequences that will be synchronized with the waveforms/sequences created in
     * the generic driver via the UTL_WAVEFORM_MANAGER class.
     * The physical driver here will need to iterate over the selected waveforms/sequences
     * and create instrument based waveforms/sequences in the fpga
     * for every named selected waveform/sequence.
     */
    class AWGPRISM_PR_PREPARE : public UTL_PROPERTY_INT_PINML
    {
    public:
        AWGPRISM_PR_PREPARE(UTL_DSP_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags);
  
        // Warning: AWGPRISM_PR_PREPARE::Write depends on internals cached in Validate to improve test time performance
        // If the option of skipping validation is provided to user, then Validate and Write need to be reworked.
        bool Validate(utl_IPinML const &pins, int const &value) const;
        void Write(utl_IPinML const &pins, int const &value);
  
    private:
        PrismWaveformSupport *wfSupport;
        // validate one sine wave at a time
        bool validateSine(utl_PinSRec const &pinSRec, PTConstraintHelper &ptHelper, UTL_DSP_SINE_WAVEFORM const *const sine, ChannelSetting &setting) const;
        // promote range to 0.1, 0.5, or 1.0
        double promoteRange(double impedanceFactor, double range) const;
        // convert user range to register value
        unsigned convertRange(double range) const;
        // use 3rd order polynomial to get amplitude correction for AC cal
        const double getAmplitudeCorrection(const utl_PinSRec &pin, const double frequency, const unsigned range) const;
    };
  
    class AWGPRISM_PR_START : public UTL_PROPERTY_INT_PINML
    {
    public:
        AWGPRISM_PR_START(UTL_DSP_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
            UTL_PROPERTY_INT_PINML(propertyId, usageFlags)
        { /* Intentionally left blank */ }
  
        bool Validate(utl_IPinML const &pins, int const &value) const;
        void Write(utl_IPinML const &pins, int const &value);
    };
  
    class AWGPRISM_PR_STOP : public UTL_PROPERTY_STRUCT_PINML
    {
    public:
        AWGPRISM_PR_STOP(UTL_DSP_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
            UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
        { /* Intentionally left blank */ }
  
        void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);
    };
  
    class AWGPRISM_PR_WAIT : public UTL_PROPERTY_BOOL_MUX_PM1D
    {
    public:
        AWGPRISM_PR_WAIT(UTL_DSP_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResources) :
            UTL_PROPERTY_BOOL_MUX_PM1D(propertyId, usageFlags, maxResources, false, MAX_RESOURCES_PER_CHANNEL_AWGPRISM)
        { /* Intentionally left blank */ }
  
        void Read(utl_IPinML const &pins, BoolM1D &value);
    };
  
    //-------------------------------------------------------------------------------
    // AWGPRISM_PR_OVERRANGE_FLAG
    // Supporting APIs: DSP.ReadOverrangeFlag(const PinML& Pins);
    //                  DSP.ReadOverrangeFlag(const PinML& Pins, const DSPOverrangeS& Overrange);
    //-------------------------------------------------------------------------------
    class AWGPRISM_PR_OVERRANGE_FLAG : public UTL_PROPERTY_BOOL_MUX_PM1D
    {
    public:
        AWGPRISM_PR_OVERRANGE_FLAG(UTL_DSP_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResources, int muxPaths) :
            UTL_PROPERTY_BOOL_MUX_PM1D(propertyId, usageFlags, maxResources, false, muxPaths)
        { /* Intentionally left blank */ }
  
        void Read(utl_IPinML const &pins, BoolM1D &value);
    };
  
    // Waveforms
    double const AWGPRISM_AMPLITUDE_MIN(0.0);
    double const AWGPRISM_AMPLITUDE_MAX(AWGPRISM_RANGE_MAX);
    double const AWGPRISM_AMPLITUDE_HW_MAX(((1<<14) - 1) * SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_ASF]); // 14-bits(3FFF)
    UnsignedS const AWGPRISM_LOOP_COUNT_DEF(0);
  
    typedef utl_IRWDataM1DIter<SV_STRING> utl_IRWStringM1DIter;
  
    class AWGPRISM_PR_STATUS : public UTL_PROPERTY_STRING_MUX_PM1D
    {
    public:
        AWGPRISM_PR_STATUS(UTL_DSP_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResources) :
            UTL_PROPERTY_STRING_MUX_PM1D(propertyId, usageFlags, maxResources, "IDLE", MAX_RESOURCES_PER_CHANNEL_AWGPRISM)
        { /* Intentionally left blank */ }
  
        void Read(const utl_IPinML& pins, StringM1D& statusVal);
    };
  
    //-------------------------------------------------------------------------------
    // UNSUPPORTED PROPERTIES
    //-------------------------------------------------------------------------------

    class AWGPRISM_PR_CONNECT_DZ : public UTL_PROPERTY_ENUM_MUX_PM1D<DSP_CONNECT_DZ_MODE>
    {
    public:
        AWGPRISM_PR_CONNECT_DZ(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources):
            UTL_PROPERTY_ENUM_MUX_PM1D<DSP_CONNECT_DZ_MODE> (property_id, description, maxResources, (DSP_CONNECT_DZ_MODE)((int)UTL_VOID_VALUE), MAX_RESOURCES_PER_CHANNEL_AWGPRISM, {DSP_DZ_LOCAL, DSP_DZ_REMOTE})
        { /* Intentionally left blank */ }
    
        bool Validate (const utl_IPinML& pins, const DSPConnectDZModeM1D& value) const
        {
            std::ostringstream s;
            s << UTL_PHX_BOARD_NAME_PRISM << ": DSP.ConnectDZ() is not supported.";
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, s.str().c_str());
            return false;
        }
    };
    
    class AWGPRISM_PR_LOW_PRECISION_MODE : public UTL_PROPERTY_BOOL_MUX_PM1D
    {
    public:
        AWGPRISM_PR_LOW_PRECISION_MODE (UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
            UTL_PROPERTY_BOOL_MUX_PM1D (property_id, description, maxResources, (int)UTL_VOID_VALUE, MAX_RESOURCES_PER_CHANNEL_AWGPRISM)
        { /* Intentionally left blank */ }
    
        bool Validate (const utl_IPinML& pins, const BoolM1D& value) const
        {
            std::ostringstream s;
            if (value == true)
                s << UTL_PHX_BOARD_NAME_PRISM << ": DSP.EnableLowPrecisionMode() is not supported.";
            else
                s << UTL_PHX_BOARD_NAME_PRISM << ": DSP.DisableLowPrecisionMode() is not supported.";
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, s.str().c_str());
            return false;
        }
    };
    
    class AWGPRISM_PR_UPCONVERSION : public UTL_PROPERTY_STRUCT_PINML
    {
    public:
        AWGPRISM_PR_UPCONVERSION (UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) :
            UTL_PROPERTY_STRUCT_PINML (property_id, description)
        { /* Intentionally left blank */ }
    
        bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
        {
            // get reference to struct
            const UTL_DSP_UPCONVERSION_STRUCT& st =(const UTL_DSP_UPCONVERSION_STRUCT&) value;
    
            std::ostringstream s;
            if (st.Task == UTL_DSP_UPCONVERSION_ENABLE_TASK)
                s << UTL_PHX_BOARD_NAME_PRISM << ": DSP.EnableUpconversionMode() is not supported.";
            else if (st.Task == UTL_DSP_UPCONVERSION_DISABLE_TASK)
                s << UTL_PHX_BOARD_NAME_PRISM << ": DSP.DisableUpconversionMode() is not supported.";
            else
                s << UTL_PHX_BOARD_NAME_PRISM << ": Unsupported API (AWGPRISM_PR_UPCONVERSION task =" << IntS(st.Task) << ").";
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, s.str().c_str());
            return false;
        }
    };
    
    class AWGPRISM_PR_INTERPOLATION_MODE : public UTL_PROPERTY_BOOL_MUX_PM1D
    {
    public:
        AWGPRISM_PR_INTERPOLATION_MODE (UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
            UTL_PROPERTY_BOOL_MUX_PM1D (property_id, description, maxResources, (int)UTL_VOID_VALUE, MAX_RESOURCES_PER_CHANNEL_AWGPRISM)
        { /* Intentionally left blank */ }
    
        bool Validate (const utl_IPinML& pins, const BoolM1D& value) const
        {
            std::ostringstream s;
            if (value == true)
                s << UTL_PHX_BOARD_NAME_PRISM << ": DSP.EnableInterpolationMode() is not supported.";
            else
                s << UTL_PHX_BOARD_NAME_PRISM << ": DSP.DisableInterpolationMode() is not supported.";
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, s.str().c_str());
            return false;
        }
    };
    
    class AWGPRISM_PR_DOWNCONVERSION : public UTL_PROPERTY_STRUCT_PINML
    {
    public:
        AWGPRISM_PR_DOWNCONVERSION (UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) :
            UTL_PROPERTY_STRUCT_PINML (property_id, description)
        { /* Intentionally left blank */ }
    
        bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
        {
            // get reference to struct
            const UTL_DSP_DOWNCONVERSION_STRUCT& st =(const UTL_DSP_DOWNCONVERSION_STRUCT&) value;
    
            std::ostringstream s;
            if (st.Task == UTL_DSP_DOWNCONVERSION_ENABLE_TASK)
                s << UTL_PHX_BOARD_NAME_PRISM << ": DSP.EnableDownconversionMode() is not supported.";
            else if (st.Task == UTL_DSP_DOWNCONVERSION_DISABLE_TASK)
                s << UTL_PHX_BOARD_NAME_PRISM << ": DSP.DisableDownconversionMode() is not supported.";
            else
                s << UTL_PHX_BOARD_NAME_PRISM << ": Unsupported API (AWGPRISM_PR_DOWNCONVERSION task =" << IntS(st.Task) << ").";
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, s.str().c_str());
            return false;
        }
    };
    
    class AWGPRISM_PR_GENERATE_TRIGGERS : public UTL_PROPERTY_INT_PINML
    {
    public:
        AWGPRISM_PR_GENERATE_TRIGGERS (UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) :
            UTL_PROPERTY_INT_PINML (property_id, description)
        { /* Intentionally left blank */ }
    
        bool Validate (const utl_IPinML& pins, const int& value) const
        {
            std::ostringstream s;
            s << UTL_PHX_BOARD_NAME_PRISM << ": DSP.GenerateInternalTriggers() is not supported.";
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, s.str().c_str());
            return false;
        }
    };
    
    class AWGPRISM_PR_CONFIGURATION : public UTL_PROPERTY_ENUM_MUX_PM1D<DSP_CONFIG>
    {
    public:
        AWGPRISM_PR_CONFIGURATION(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources):
            UTL_PROPERTY_ENUM_MUX_PM1D<DSP_CONFIG> (property_id, description, maxResources, (DSP_CONFIG)((int)UTL_VOID_VALUE), MAX_RESOURCES_PER_CHANNEL_AWGPRISM, {DSP_CONFIG_DIRECT, DSP_CONFIG_NULL})
        { /* Intentionally left blank */ }
    
        bool Validate (const utl_IPinML& pins, const DSPConfigM1D& value) const
        {
            std::ostringstream s;
            s << UTL_PHX_BOARD_NAME_PRISM << ": DSP.SetConfiguration() is not supported.";
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, s.str().c_str());
            return false;
        }
    };
    
    class AWGPRISM_PR_FUNCTION : public UTL_PROPERTY_ENUM_MUX_PM1D<DSP_FUNCTION>
    {
    public:
        AWGPRISM_PR_FUNCTION(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources):
            UTL_PROPERTY_ENUM_MUX_PM1D<DSP_FUNCTION> (property_id, description, maxResources, (DSP_FUNCTION)((int)UTL_VOID_VALUE), MAX_RESOURCES_PER_CHANNEL_AWGPRISM, {DSP_FUNCTION_DC, DSP_FUNCTION_AC})
        { /* Intentionally left blank */ }
    
        bool Validate (const utl_IPinML& pins, const DSPFunctionM1D& value) const
        {
            std::ostringstream s;
            s << UTL_PHX_BOARD_NAME_PRISM << ": DSP.SetFunction() is not supported.";
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, s.str().c_str());
            return false;
        }
    };
    
    class AWGPRISM_PR_MARKER : public UTL_PROPERTY_STRUCT_PINML
    {
    public:
        AWGPRISM_PR_MARKER (UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) :
            UTL_PROPERTY_STRUCT_PINML (property_id, description)
        { /* Intentionally left blank */ }
    
        bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
        {
            // get reference to struct
            const UTL_DSP_MARKER_STRUCT& st =(const UTL_DSP_MARKER_STRUCT&) value;
    
            std::ostringstream s;
            if (st.Task == UTL_DSP_MARKER_ENABLE_TASK)
                s << UTL_PHX_BOARD_NAME_PRISM << ": DSP.EnableMarker() is not supported.";
            else if (st.Task == UTL_DSP_MARKER_DISABLE_TASK)
                s << UTL_PHX_BOARD_NAME_PRISM << ": DSP.DisableMarker() is not supported.";
            else if (st.Task == UTL_DSP_MARKER_LOAD_TASK)
                s << UTL_PHX_BOARD_NAME_PRISM << ": DSP.LoadMarkers() is not supported.";
            else if (st.Task == UTL_DSP_MARKER_CLEAR_TASK)
                s << UTL_PHX_BOARD_NAME_PRISM << ": DSP.ClearMarker() is not supported.";
            else if (st.Task == UTL_DSP_MARKER_READ_TASK)
                s << UTL_PHX_BOARD_NAME_PRISM << ": DSP.ReadMarkers() is not supported.";
            else if (st.Task == UTL_DSP_MARKER_GET_STATE_TASK)
                s << UTL_PHX_BOARD_NAME_PRISM << ": DSP.GetMarkerState() is not supported.";
            else {
                s << UTL_PHX_BOARD_NAME_PRISM << ": Unsupported API (AWGPRISM_PR_MARKER task =" << IntS(st.Task) << ").";
            }
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, s.str().c_str());
            return false;
        }
    };
    
    class AWGPRISM_PR_MARKER_DATA : public UTL_PROPERTY_UNSIGNED_PM2D
    {
    public:
        AWGPRISM_PR_MARKER_DATA (UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) :
            UTL_PROPERTY_UNSIGNED_PM2D (property_id, description)
        { /* Intentionally left blank */ }
    
        bool Validate (const utl_IPinML& pins, const UnsignedM2D& value) const
        {
            // DSP.ReadMarkers() calls UTL_DSP_PR_MARKER as well as UTL_DSP_PR_MARKER_DATA
            // Give error as a part of UTL_DSP_PR_MARKER validation but no extra error for UTL_DSP_PR_MARKER_DATA
            // Still need to define this property so we don't get generic "Property not found" error
            return false;
        }
    };
    
    class AWGPRISM_PR_SEQUENCER : public UTL_PROPERTY_STRUCT_PINML
    {
    public:
        AWGPRISM_PR_SEQUENCER (UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) :
            UTL_PROPERTY_STRUCT_PINML (property_id, description)
        { /* Intentionally left blank */ }
    
        bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
        {
            // get reference to struct
            const UTL_DSP_SEQUENCER_STRUCT& st =(const UTL_DSP_SEQUENCER_STRUCT&) value;
    
            std::ostringstream s;
            if (st.Task == UTL_DSP_SEQUENCER_SET_TASK)
              s << UTL_PHX_BOARD_NAME_PRISM << ": DSP.SetSequencerFlag() is not supported.";
            else if (st.Task == UTL_DSP_SEQUENCER_WAIT_TASK)
              s << UTL_PHX_BOARD_NAME_PRISM << ": DSP.WaitForSequencerFlag() is not supported.";
            else
              s << UTL_PHX_BOARD_NAME_PRISM << ": Unsupported API (AWGPRISM_PR_SEQUENCER task =" << IntS(st.Task) << ").";
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, s.str().c_str());
            return false;
        }
    };
    
    class AWGPRISM_PR_SEQUENCER_JUMP : public UTL_PROPERTY_STRING_MUX_PM1D
    {
    public:
        AWGPRISM_PR_SEQUENCER_JUMP (UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
            UTL_PROPERTY_STRING_MUX_PM1D (property_id, description, maxResources, "", MAX_RESOURCES_PER_CHANNEL_AWGPRISM)
        { /* Intentionally left blank */ }
    
        bool Validate (const utl_IPinML& pins, const StringM1D& value) const
        {
            std::ostringstream s;
            s << UTL_PHX_BOARD_NAME_PRISM << ": DSP.SetSequencerJump() is not supported.";
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, s.str().c_str());
            return false;
        }
    };
    
    class AWGPRISM_PR_WAVEFORM_DATA : public UTL_PROPERTY_FLOAT_PM2D
    {
    public:
        AWGPRISM_PR_WAVEFORM_DATA(UTL_DSP_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
            UTL_PROPERTY_FLOAT_PM2D(propertyId, usageFlags)
        { /* Intentionally left blank */ }
    
        void Read(utl_IPinML const &pins, FloatM2D &value)
        { /* Intentionally left blank */ }
    };
    
    class AWGPRISM_PR_TRIGGER_SKEW : public UTL_PROPERTY_UNSIGNED_MUX_PM1D
    {
    public:
        AWGPRISM_PR_TRIGGER_SKEW (UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
            UTL_PROPERTY_UNSIGNED_MUX_PM1D (property_id, description, maxResources, 0, MAX_RESOURCES_PER_CHANNEL_AWGPRISM)
        { /* Intentionally left blank */ }
    
        void Read (const utl_IPinML& pins, UnsignedM1D& value)
        {
            std::ostringstream s;
            s << UTL_PHX_BOARD_NAME_PRISM << ": DSP.ReadDigitizerTriggerSkew() is not supported.";
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, s.str().c_str());
        }
    };
    
    class AWGPRISM_PR_SEQUENCER_FLAG_VALUE : public UTL_PROPERTY_STRUCT_PINML
    {
    public:
        AWGPRISM_PR_SEQUENCER_FLAG_VALUE (UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) :
            UTL_PROPERTY_STRUCT_PINML (property_id, description)
        { /* Intentionally left blank */ }
    
        void Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value)
        {
            const UTL_DSP_READ_SEQ_FLAG_STRUCT& st =(const UTL_DSP_READ_SEQ_FLAG_STRUCT&) value;
    
            if (st.Task == UTL_DSP_READ_FLAG_TASK) {
                std::ostringstream s;
                s << UTL_PHX_BOARD_NAME_PRISM << ": DSP.ReadSequencerFlag() is not supported.";
                UTL_ReportError(UTL_ERR_UNSUPPORTED_API, s.str().c_str());
            }
        }
    };
    
    class AWGPRISM_PR_SEQUENCER_FLAGS_VALUE : public UTL_PROPERTY_UNSIGNED_MUX_PM1D
    {
    public:
        AWGPRISM_PR_SEQUENCER_FLAGS_VALUE (UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
            UTL_PROPERTY_UNSIGNED_MUX_PM1D (property_id, description, maxResources, 0, MAX_RESOURCES_PER_CHANNEL_AWGPRISM)
        { /* Intentionally left blank */ }
    
        void Read (const utl_IPinML& pins, UnsignedM1D& value)
        {
            std::ostringstream s;
            s << UTL_PHX_BOARD_NAME_PRISM << ": DSP.ReadAllSequencerFlags() is not supported.";
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, s.str().c_str());
        }
    };
    
    class AWGPRISM_PR_EXECUTE_DC_SRC_CAL : public UTL_PROPERTY_BOOL_MUX_PM1D
    {
    public:
        AWGPRISM_PR_EXECUTE_DC_SRC_CAL (UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
            UTL_PROPERTY_BOOL_MUX_PM1D (property_id, description, maxResources, false, MAX_RESOURCES_PER_CHANNEL_AWGPRISM)
        { /* Intentionally left blank */ }
    
        void Read (const utl_IPinML& pins, BoolM1D& value)
        {
            std::ostringstream s;
            s << UTL_PHX_BOARD_NAME_PRISM << ": DSP.ExecuteDCSrcCal() is not supported.";
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, s.str().c_str());
        }
    };
    
    //-------------------------------------------------------------------------------
    // End UNSUPPORTED PROPERTIES
    //-------------------------------------------------------------------------------

    typedef PRISM_PR_TRIGGER_STATE     AWGPRISM_PR_TRIGGER_STATE;
    typedef PRISM_PR_TRIGGER_SYNCREF   AWGPRISM_PR_TRIGGER_SYNCREF;
    typedef PRISM_PR_TRIGGER_SYNCLINE  AWGPRISM_PR_TRIGGER_SYNCLINE;
    typedef PRISM_PR_TIMEOUT           AWGPRISM_PR_TIMEOUT;

    //*************************************
    // Global pointers to property caches
    //*************************************
    AWGPRISM_PR_VCM_OFFSET_MODE               *prOffsetMode           = NULL;
    AWGPRISM_PR_VCM_OFFSET                    *prOffsetCm             = NULL;
    AWGPRISM_PR_VCM_OFFSET_WITH_IMPEDANCE     *prOffsetCmWithImp      = NULL;
    AWGPRISM_PR_STATIC_DC_WITH_IMPEDANCE      *prOffsetDcWithImp      = NULL;
    AWGPRISM_PR_DUT_IMPEDANCE                 *prImpedance            = NULL;
    AWGPRISM_PR_STATIC_DC                     *prOffsetDc             = NULL;
    AWGPRISM_PR_FLOAT_MUX_PM1D_WITH_IMPEDANCE *prRange                = NULL;
    AWGPRISM_PR_TRIGGER_STATE                 *prTriggerStatusStart   = NULL;
    AWGPRISM_PR_TRIGGER_STATE                 *prTriggerStatusNext    = NULL;
    AWGPRISM_PR_TRIGGER_SYNCREF               *prTriggerSyncRefStart  = NULL;
    AWGPRISM_PR_TRIGGER_SYNCREF               *prTriggerSyncRefNext   = NULL;
    AWGPRISM_PR_TRIGGER_SYNCLINE              *prTriggerSyncLineStart = NULL;
    AWGPRISM_PR_TRIGGER_SYNCLINE              *prTriggerSyncLineNext  = NULL;
    AWGPRISM_PR_TRIGGER_DELAY                 *prTriggerDelay         = NULL;
    AWGPRISM_PR_TRIGGER_CONNECT               *prTriggerConnect       = NULL;
    AWGPRISM_PR_TIMEOUT                       *prTimeout              = NULL;
    AWGPRISM_PR_STOP                          *prStop                 = NULL;

} // namespace


//-------------------------------------------------------------------------------
// AWGPRISM_PR_WAVEFORM_SETUP_READ
// Supporting APIs: DSP.GetBandRejectFilter(const StringS& Waveform, const PinML& Pins)
//                  DSP.GetFilter(const StringS& Waveform, const PinML& Pins)
//                  DSP.GetFilterFrequency(const StringS& Waveform, const PinML& Pins)
//                  DSP.GetRange(const StringS& Waveform, const PinML& Pins)
//                  DSP.GetSampleRate(const StringS& Waveform, const PinML& Pins)
// Filter/SampleRate properties return constant values since their Set() API's are No-Op
// Range value comes from the cache, which is set by Prepare()
//-------------------------------------------------------------------------------
void AWGPRISM_PR_WAVEFORM_SETUP_READ::Read(utl_IPinML const &pins, UTL_GENERIC_STRUCT &value)
{
    utl_IPinMLIter pinItr;
    UTL_DSP_WAVEFORM_SETUP_READ_STRUCT &st = static_cast<UTL_DSP_WAVEFORM_SETUP_READ_STRUCT&> (value);
  
    switch (st.Task) {
        case UTL_DSP_WAVEFORM_SETUP_READ_BAND_REJECT_TASK: {
            utl_IRWEnumM1DIter itr(st.BandRejectFilter, pinItr);
            for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
              *itr = DSP_FILTER_BYPASS;
            break;
        }
        case UTL_DSP_WAVEFORM_SETUP_READ_FILTER_TASK: {
            utl_IRWEnumM1DIter itr(st.Filter, pinItr);
            for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
              *itr = DSP_FILTER_BYPASS;
            break;
        }
        case UTL_DSP_WAVEFORM_SETUP_READ_FILTER_FREQUENCY_TASK: {
            utl_IRWFloatM1DIter itr(st.FilterFrequency, pinItr);
            for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
              *itr = 400e6;
            break;
        }
        case UTL_DSP_WAVEFORM_SETUP_READ_RANGE_TASK: {
            utl_IRWFloatM1DIter itr(st.Range, pinItr);
            for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
              *itr = prRange->GetCache((*pinItr).GetInstance()); // cache is set by Prepare()
            break;
        }
        case UTL_DSP_WAVEFORM_SETUP_READ_SAMPLE_RATE_TASK: {
            utl_IRWFloatM1DIter itr(st.SampleRate, pinItr);
            for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
              *itr = UTL_VOID_VALUE;
            break;
        }
        default:
            break;
    }
}

// ---------------------------------------------------------------------------

//-------------------------------------------------------------------------------
// AWGPRISM_PR_VCM_OFFSET_MODE
// Supporting API: DSP.SetOffsetMode(const PinML& Pins, const DSPOffsetModeS& Mode)
//-------------------------------------------------------------------------------
AWGPRISM_PR_VCM_OFFSET_MODE::AWGPRISM_PR_VCM_OFFSET_MODE(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int instance_num, unsigned mux_paths_num) :
    UTL_PROPERTY_ENUM_MUX_PM1D<DSP_OFFSET_MODE>(property_id, description, instance_num, DSP_OFFSET_GROUND, mux_paths_num)
{
  /* Intentionally left blank */
} // AWGPRISM_PR_VCM_OFFSET_MODE::AWGPRISM_PR_VCM_OFFSET_MODE()

// ---------------------------------------------------------------------------

bool AWGPRISM_PR_VCM_OFFSET_MODE::Validate(const utl_IPinML& pins, const DSPOffsetModeM1D& value) const
{
    // Check to ensure only scalar DSPOffsetMode value passed down by DSP.SetOffsetMode() API
    if (value.GetDataConfig() != SV_SCALAR_S) {
        std::ostringstream s;
        s << UTL_PHX_BOARD_NAME_PRISM << ": Failed to execute DSP.SetOffsetMode() API. Non scalar Mode parameter value detected. Only supports scalar Mode parameter value.";
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str(), UTL_VOID, NO_SITES, "Pins", *propMgr->GetCurrentPins(), "Mode", value, __FILE__, __LINE__);
        return false;
    }
  
    // Check for valid supported DSPOffsetMode value passed down by DSP.SetOffsetMode() API
    const DSP_OFFSET_MODE dspOffsetModeEnum(value.GetScalarValue());
    const DSPOffsetModeS dspOffsetMode(dspOffsetModeEnum);
    switch (dspOffsetModeEnum) {
        case DSP_OFFSET_GROUND:   break;  // valid DSPOffsetMode
        case DSP_OFFSET_DUT:      break;  // valid DSPOffsetMode
        case DSP_OFFSET_INTERNAL: break;  // valid DSPOffsetMode
        case DSP_OFFSET_DUT_REF:
        case DSP_OFFSET_NONE:
        default: {
            std::ostringstream s;
            s << UTL_PHX_BOARD_NAME_PRISM << ": Failed to execute DSP.SetOffsetMode() API. Unsupported parameter Mode = " << dspOffsetMode << " detected. Valid supported Mode values are: DSP_OFFSET_GROUND, DSP_OFFSET_DUT and DSP_OFFSET_INTERNAL.";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str(), UTL_VOID, NO_SITES, "Pins", *propMgr->GetCurrentPins(), "Mode", dspOffsetMode, __FILE__, __LINE__);
            return false;
        } // case DSP_OFFSET_DUT_REF, DSP_OFFSET_NONE, default
        break;
    } // switch (dspOffsetMode)
    return true;
} // AWGPRISM_PR_VCM_OFFSET_MODE::Validate()

// ---------------------------------------------------------------------------

void AWGPRISM_PR_VCM_OFFSET_MODE::Write(const utl_IPinML& pins, const DSPOffsetModeM1D& value)
{
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
  
    // Compute the VCM_CONNECT regValue
    // Note: Setting of any valid OffsetMode, disconnects the ALT_VCM connection and switch back to provided VCM mode
    // VCM_ALT: 0 - Disconnect DUT_VCM to ALT (use VCM_CON for new VCM selection)
    unsigned int regValue = (VCM_CONNECT_VCM_ALT_WE | ((0x0 << VCM_CONNECT_VCM_ALT_OFFSET) & VCM_CONNECT_VCM_ALT));
    const DSP_OFFSET_MODE dspOffsetMode(value.GetScalarValue());
    switch (dspOffsetMode) {
        case DSP_OFFSET_GROUND:   // VCM_CON: 00b - Connect GND to VCM
            regValue |= (VCM_CONNECT_VCM_CON_WE | ((0x0 << VCM_CONNECT_VCM_CON_OFFSET) & VCM_CONNECT_VCM_CON));
            break;
        case DSP_OFFSET_INTERNAL: // VCM_CON: 01b - Connect internal DAC to VCM
            regValue |= (VCM_CONNECT_VCM_CON_WE | ((0x1 << VCM_CONNECT_VCM_CON_OFFSET) & VCM_CONNECT_VCM_CON));
            break;
        case DSP_OFFSET_DUT:      // VCM_CON: 1Xb - Connect external DUT_VCM to VCM
            regValue |= (VCM_CONNECT_VCM_CON_WE | ((0x2 << VCM_CONNECT_VCM_CON_OFFSET) & VCM_CONNECT_VCM_CON));
            break;
        default: // Reset the WE, so results in no-action
            regValue = 0;
            break;
    } // switch (dspOffsetMode)
  
    // Write the VCM_CONNECT regValue
    Phoenix::CpiStatusPooler status(hwc, statusConnectBusy);
    for (utl_IPinMLIter ipin = pins.Begin(); !ipin.End(); ++ipin) {
        reg.setResource(ipin->GetTesterBusResourceItem());
        reg.write(VCM_CONNECT, regValue);
        status.append(reg, usTimeoutMaxBusy);
        int instance = (*ipin).GetInstance();
        SetCache(instance, dspOffsetMode);
    }

} // AWGPRISM_PR_VCM_OFFSET_MODE::Write()


//-------------------------------------------------------------------------------
// AWGPRISM_PR_VCM_OFFSET
// Supporting API: DSP.SetCommonModeOffset(const PinML& Pins, const FloatM& Offset)
//                 DSP.SetCommonModeOffset(const PinML& Pins, const FloatM1D& Offset)
//-------------------------------------------------------------------------------
AWGPRISM_PR_VCM_OFFSET::AWGPRISM_PR_VCM_OFFSET(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int instance_num, unsigned mux_paths_num) :
    UTL_PROPERTY_FLOAT_MUX_PM1D (property_id, description, instance_num, 0.0, mux_paths_num)
{
    /* Intentionally left blank */
} // AWGPRISM_PR_VCM_OFFSET::AWGPRISM_PR_VCM_OFFSET()

// ---------------------------------------------------------------------------

void AWGPRISM_PR_VCM_OFFSET::GetConstraints(double &min, double &max) const
{
    // Return min/max hardware constraint
    min = AWGPRISM_COMMON_MODE_OFFSET_MIN;
    max = AWGPRISM_COMMON_MODE_OFFSET_MAX;
} // AWGPRISM_PR_VCM_OFFSET::GetConstraints()

// ---------------------------------------------------------------------------

void AWGPRISM_PR_VCM_OFFSET::getConstraints(const utl_PinSRec& pinSRec, PTConstraintHelper &ptHelper, double &min, double &max) const
{
    // Step 1 : Get the hardware min/max constraint
    GetConstraints(min, max);

    // Step 2 : Update the min/max constraint based on DUT impedance
    int const inst(pinSRec.GetInstance());
    double instImpValue(prImpedance->GetCache(inst));
    if (instImpValue < AWGPRISM_DUT_IMPEDANCE_MAX) {
        double impRatio = (instImpValue / (AWGPRISM_OUTPUT_IMPEDANCE + instImpValue));
        min *= impRatio;
        max *= impRatio;
    }

    // Step 3 : Update with user defined PinType constraint
    FloatS ptMin, ptMax;
    ptHelper.getPTConstraints(pinSRec, ptMin, ptMax);
    if ((ptMin != UTL_VOID) && (min < ptMin)) min = ptMin;
    if ((ptMax != UTL_VOID) && (max > ptMax)) max = ptMax;
} // AWGPRISM_PR_VCM_OFFSET::getConstraints()

// ---------------------------------------------------------------------------

void AWGPRISM_PR_VCM_OFFSET::GetConstraints(const utl_IPinML& pins, FloatM1D &min, FloatM1D &max) const
{
    PTConstraintHelper ptHelper;
    utl_IPinMLIter      pIter;
    utl_IRWFloatM1DIter minIter (min, pIter);
    utl_IRWFloatM1DIter maxIter (max, pIter);
    for (pIter = pins.Begin(); !pIter.End(); ++pIter) {
        getConstraints(*pIter, ptHelper, *minIter, *maxIter);
    }
} // AWGPRISM_PR_VCM_OFFSET::GetConstraints()

// ---------------------------------------------------------------------------

bool AWGPRISM_PR_VCM_OFFSET::Validate(const utl_IPinML& pins, const FloatM1D& value) const
{
    FloatM1D minVcmConstr(pins.GetNumPins(), AWGPRISM_COMMON_MODE_OFFSET_MIN);
    FloatM1D maxVcmConstr(pins.GetNumPins(), AWGPRISM_COMMON_MODE_OFFSET_MAX);
    GetConstraints(pins, minVcmConstr, maxVcmConstr);
    
    utl_IPinMLIter pinItr;
    utl_IRFloatM1DIter offsetPM1DItr(value, pinItr);
    utl_IRFloatM1DIter minVcmConstrItr(minVcmConstr, pinItr);
    utl_IRFloatM1DIter maxVcmConstrItr(maxVcmConstr, pinItr);    
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        const utl_PinSRec &sRec = *pinItr;
        int const inst(sRec.GetInstance());
        // Do not validate if Offset Mode is Ground
        // If mode is changed later, DSP.Start() extended validation will give warning.
        if (prOffsetMode->GetCache(inst) == DSP_OFFSET_GROUND)
            continue;
        FloatS instImpValue(prImpedance->GetCache(inst));
        FloatS instVcmValue = *offsetPM1DItr;
        FloatS minVcmConstrLimit = *minVcmConstrItr;
        FloatS maxVcmConstrLimit = *maxVcmConstrItr;
        if ((instVcmValue < minVcmConstrLimit) || (instVcmValue > maxVcmConstrLimit)) {
            stringstream msg;
            msg << UTL_PHX_BOARD_NAME_PRISM << ": Failed to execute DSP.SetCommonModeOffset() API. Limit violation detected for common mode voltage offset value (Vcm) of " << instVcmValue << " V for Pin: " << sRec.GetPinName() << " with DUT Impedance: " << ((instImpValue < AWGPRISM_DUT_IMPEDANCE_MAX) ? instImpValue.GetText() : "HiZ") << " Ohm.";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), UTL_VOID, NO_SITES, "Pins", *propMgr->GetCurrentPins(), "Offset", value, "Min VCM limit with this DUT Impedance", minVcmConstrLimit, "Max VCM limit with this DUT Impedance", maxVcmConstrLimit, __FILE__, __LINE__);
            return false;
        }
    } // for (pinItr ...)
    return true;
} // AWGPRISM_PR_VCM_OFFSET::Validate()

// ---------------------------------------------------------------------------

void AWGPRISM_PR_VCM_OFFSET::Write(const utl_IPinML& pins, const FloatM1D& value)
{
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    utl_IPinMLIter pinItr;
    utl_IRFloatM1DIter offsetPM1DItr(value, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        const utl_PinSRec &sRec = *pinItr;
        int const inst(sRec.GetInstance());
        double const instImpValue(prImpedance->GetCache(inst));
        double const prevVcmValue = prOffsetCmWithImp->GetCache(inst);
        double instVcmValue = *offsetPM1DItr;
        // Compensate the Vcm value by user defined DUT impedance
        if (instImpValue < AWGPRISM_DUT_IMPEDANCE_MAX) {
            instVcmValue *= (1 + AWGPRISM_OUTPUT_IMPEDANCE / instImpValue);
        }
        AWGPRISM_PR_VCM_OFFSET::RampToDesiredVoltage(sRec.GetTesterBusResourceItem(), reg, prevVcmValue, instVcmValue); // Writes the VCM DAC register

        // Update the cache with user value (used by GDT and reprogramming Vcm when DUTImpedance is updated)
        SetCache(inst, *offsetPM1DItr);
        prOffsetCmWithImp->SetCache(inst, instVcmValue);
    }

    // Update the hwCxt with status poller busy for DAC update
    Phoenix::CpiStatusPooler(hwc, statusVoffsetDacBusy).append(pins.GetFilteredTesterBusResource(), usTimeoutMaxBusy);
} // AWGPRISM_PR_VCM_OFFSET::Write()

// ---------------------------------------------------------------------------

FloatS AWGPRISM_PR_VCM_OFFSET::GetCacheWithMode(const int instance) const
{
    if (prOffsetMode->GetCache(instance) == DSP_OFFSET_GROUND)
        return FloatS(0.0);
    else
        return GetCache(instance);
}

// ---------------------------------------------------------------------------

// This function is used to ramp the VCM DAC to the desired setting in small increments, to avoid causing a power fault on the PRISM board.
// The exact final DAC value specified will be written to the DAC after ramping is finished.
void AWGPRISM_PR_VCM_OFFSET::RampToDesiredVoltage(Core::ResourceItem const &rItem, Core::Register &reg, const double& prevValue, const double& newValue)
{
    double currentValue(prevValue);
    if (prevValue < newValue) { // ramp upwards
        currentValue += rampVoltage; // first step
        while (currentValue < newValue) {
            const unsigned int regValue = ((PrismSupport::encodeDAC(currentValue, SRC_VCM_DAC_REF1_VAL_LSB) << SRC_VCM_DAC_REF1_VAL_OFFSET) & SRC_VCM_DAC_REF1_VAL);
            reg.setResource(rItem); // waitForTag clears setResource within a data sequence
            reg.write(SRC_VCM_DAC_REF1, regValue);
            reg.waitForTag(reg.getTag(usRampWaitTime));
            currentValue += rampVoltage; // increase the voltage 100mV at a time
        }
    }
    else { // ramp downwards
        currentValue -= rampVoltage; // first step
        while (currentValue > newValue) {
            const unsigned int regValue = ((PrismSupport::encodeDAC(currentValue, SRC_VCM_DAC_REF1_VAL_LSB) << SRC_VCM_DAC_REF1_VAL_OFFSET) & SRC_VCM_DAC_REF1_VAL);
            reg.setResource(rItem); // waitForTag clears setResource within a data sequence
            reg.write(SRC_VCM_DAC_REF1, regValue);
            reg.waitForTag(reg.getTag(usRampWaitTime));
            currentValue -= rampVoltage; // decrease the voltage 100mV at a time
        }
    }
    // write the final actual vcm value
    reg.setResource(rItem); // waitForTag clears setResource within a data sequence
    const unsigned int regValue = ((PrismSupport::encodeDAC(newValue, SRC_VCM_DAC_REF1_VAL_LSB) << SRC_VCM_DAC_REF1_VAL_OFFSET) & SRC_VCM_DAC_REF1_VAL);
    reg.write(SRC_VCM_DAC_REF1, regValue);
}

//-------------------------------------------------------------------------------
// AWGPRISM_PR_VCM_OFFSET_WITH_IMPEDANCE
// Second property cache for VCM which stores VCM value with impedance factored in
//-------------------------------------------------------------------------------
AWGPRISM_PR_VCM_OFFSET_WITH_IMPEDANCE::AWGPRISM_PR_VCM_OFFSET_WITH_IMPEDANCE(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int instance_num, unsigned mux_paths_num) :
    UTL_PROPERTY_FLOAT_MUX_PM1D (property_id, description, instance_num, 0.0, mux_paths_num)
{
    /* Intentionally left blank */
} // AWGPRISM_PR_VCM_OFFSET_WITH_IMPEDANCE::AWGPRISM_PR_VCM_OFFSET_WITH_IMPEDANCE()


//-------------------------------------------------------------------------------
// AWGPRISM_PR_STATIC_DC
// Supporting API: DSP.SetStaticDCOutput(const PinML& Pins, const FloatM& Voltage)
//                 DSP.SetStaticDCOutput(const PinML& Pins, const FloatM1D& Voltage)
//-------------------------------------------------------------------------------
AWGPRISM_PR_STATIC_DC::AWGPRISM_PR_STATIC_DC(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int instance_num, unsigned mux_paths_num) :
    UTL_PROPERTY_FLOAT_MUX_PM1D (property_id, description, instance_num, 0.0, mux_paths_num)
{
    /* Intentionally left blank */
} // AWGPRISM_PR_STATIC_DC::AWGPRISM_PR_STATIC_DC()

// ---------------------------------------------------------------------------

// Constant HW constraints for DC Offset alone
void AWGPRISM_PR_STATIC_DC::GetConstraints(double &min, double &max) const
{
    min = AWGPRISM_STATIC_DC_MIN;
    max = AWGPRISM_STATIC_DC_MAX;
} // AWGPRISM_PR_STATIC_DC::GetConstraints()

// ---------------------------------------------------------------------------

// User constraints - either PT or HW, whichever is tighter. If PT, CM offset is considered to be 0
void AWGPRISM_PR_STATIC_DC::GetConstraints(utl_IPinML const &pins, FloatM1D &mini, FloatM1D &maxi) const
{
    PTConstraintHelper ptHelper;
    utl_IPinMLIter pinItr;
    utl_IRWFloatM1DIter minItr(mini, pinItr);
    utl_IRWFloatM1DIter maxItr(maxi, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        double ptmin(0.0), ptmax(0.0);
        getConstraints(*pinItr, *minItr, *maxItr);
        getPTConstraints(*pinItr, ptHelper, ptmin, ptmax);
        if (*minItr < ptmin) *minItr = ptmin;
        if (*maxItr > ptmax) *maxItr = ptmax;
    }
}

// ---------------------------------------------------------------------------

// HW constraints with the effect of DUT Impedance
void AWGPRISM_PR_STATIC_DC::getConstraints(utl_PinSRec const &pinSRec, double &mini, double &maxi) const
{
    // Step 1 : Get the hardware min/max constraint
    GetConstraints(mini, maxi);
  
    // Step 2 : Update the min/max constraint based on DUT impedance
    double const impedance(prImpedance->GetCache(pinSRec.GetInstance()));
    bool const isImpedanceHiZ(impedance <= 0.0 || impedance >= AWGPRISM_DUT_IMPEDANCE_MAX);
    if (!isImpedanceHiZ) {
        double const impedanceRatio(impedance / (AWGPRISM_OUTPUT_IMPEDANCE + impedance));
        mini *= impedanceRatio;
        maxi *= impedanceRatio;
    }
}

// ---------------------------------------------------------------------------

// PinType constraints with the effect of DUT Impedance
void AWGPRISM_PR_STATIC_DC::getPTConstraints(utl_PinSRec const &pinSRec, PTConstraintHelper &ptHelper, double &mini, double &maxi) const
{
    FloatS ptmin(0.0), ptmax(0.0);
    ptHelper.getPTConstraints(pinSRec, ptmin, ptmax);
    if (ptmin == UTL_VOID) mini = -DBL_MAX;
    else                   mini = ptmin;
    if (ptmax == UTL_VOID) maxi = DBL_MAX;
    else                   maxi = ptmax;
  
    // Step 2 : Update the min/max constraint based on DUT impedance
    double const impedance(prImpedance->GetCache(pinSRec.GetInstance()));
    bool const isImpedanceHiZ(impedance <= 0.0 || impedance >= AWGPRISM_DUT_IMPEDANCE_MAX);
    if (!isImpedanceHiZ) {
        double const impedanceRatio(impedance / (AWGPRISM_OUTPUT_IMPEDANCE + impedance));
        if (mini != -DBL_MAX) mini *= impedanceRatio;
        if (maxi != DBL_MAX)  maxi *= impedanceRatio;
    }
}

// ---------------------------------------------------------------------------

bool AWGPRISM_PR_STATIC_DC::Validate(const utl_IPinML& pins, const FloatM1D& value) const
{
    PTConstraintHelper ptHelper;
    double hwMin = 0.0;
    double hwMax = 0.0;
    double minVdcConstr = 0.0;
    double maxVdcConstr = 0.0;
  
    utl_IPinMLIter pinItr;
    utl_IRFloatM1DIter dcOffsetPM1DItr(value, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        const utl_PinSRec &sRec = *pinItr;
        int const inst(sRec.GetInstance());
        FloatS instImpValue(prImpedance->GetCache(inst));
        FloatS instVcmValue(prOffsetCm->GetCacheWithMode(inst));
        FloatS instVdcValue = *dcOffsetPM1DItr;
        // validate hw constraints (just Vdc)
        getConstraints(sRec, hwMin, hwMax);
        if ((instVdcValue < hwMin) || instVdcValue > hwMax) {
            stringstream msg;
            msg << UTL_PHX_BOARD_NAME_PRISM << ": Failed to execute DSP.SetStaticDCOutput() API. Limit violation detected for differential DC offset voltage value (Vdc) of " << instVdcValue << " V for Pin: " << sRec.GetPinName() << " with DUT Impedance: " << ((instImpValue < AWGPRISM_DUT_IMPEDANCE_MAX) ? instImpValue.GetText() : "HiZ") << " Ohm.";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), UTL_VOID, NO_SITES, "Pins", *propMgr->GetCurrentPins(), "Voltage", value, "Min VDC limit with this DUT Impedance", FloatS(hwMin), "Max VDC limit with this DUT Impedance", FloatS(hwMax), __FILE__, __LINE__);
            return false;
        }
  
        // validate PT constraints (vdc & vcm combination)
        double vdcvcm = (PrismSupport::isPpin(inst)) ? (instVcmValue + instVdcValue) : (instVcmValue - instVdcValue);
        getPTConstraints(sRec, ptHelper, minVdcConstr, maxVdcConstr);
        if ((vdcvcm < minVdcConstr) || (vdcvcm > maxVdcConstr)) {
            stringstream msg;
            msg << UTL_PHX_BOARD_NAME_PRISM << ": Failed to execute DSP.SetStaticDCOutput() API. Limit violation detected for differential DC offset voltage value (Vdc) of " << instVdcValue << " V for Pin: " << sRec.GetPinName() << " with Common Mode Offset: " << instVcmValue.GetText() << " and DUT Impedance: " << ((instImpValue < AWGPRISM_DUT_IMPEDANCE_MAX) ? instImpValue.GetText() : "HiZ") << " Ohm.";
            UTL_ErrorValueList errors;
            errors.push_back(UTL_ErrorValueInfo("Pins", *propMgr->GetCurrentPins()));
            errors.push_back(UTL_ErrorValueInfo("DC Offset", value));
            errors.push_back(UTL_ErrorValueInfo("Common Mode Offset", instVcmValue));
            errors.push_back(UTL_ErrorValueInfo("Min Pintype limit", FloatS(minVdcConstr)));
            errors.push_back(UTL_ErrorValueInfo("Max Pintype limit", FloatS(maxVdcConstr)));
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, msg.str().c_str(),
                            UTL_VOID, NO_SITES, errors, __FILE__, __LINE__);
            return false;
        }
    } // for (pinItr ...)
    return true;
} // AWGPRISM_PR_STATIC_DC::Validate()

// ---------------------------------------------------------------------------

void AWGPRISM_PR_STATIC_DC::Write(const utl_IPinML& pins, const FloatM1D& value)
{
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    prStop->Write(pins, UTL_GENERIC_STRUCT()); // ensure SRC DDS / AC waveform is turned off
    Core::Resource const &rsrc(pins.GetFilteredTesterBusResource());
    { // wait dds to stop
        Phoenix::CpiStatusPooler statusSeq(hwc, statusSeqBusy);
        Core::Resource const &segRsrcTimedOut(statusSeq.waitAndCheckTimeout(rsrc)); // segRsrcTimedOut has same lifetime as status
        if (segRsrcTimedOut.any()) {
            std::ostringstream msg;
            msg << "Timeout waiting for source to stop for resources " << segRsrcTimedOut;
            UTL_ReportError(UTL_ERR_INTERNAL, msg.str().c_str(), *propMgr->GetCurrentPins(), NO_SITES,
                            "Property", GetName(), __FILE__, __LINE__);
            return;
        }
    }
  
    utl_IPinMLIter pinItr;
    utl_IRFloatM1DIter dcOffsetPM1DItr(value, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        const utl_PinSRec &sRec = *pinItr;
        Core::ResourceItem const &rItem(sRec.GetTesterBusResourceItem());
        int const inst(sRec.GetInstance());
        double const instImpValue(prImpedance->GetCache(inst));
        double const prevVdcValue = prOffsetDcWithImp->GetCache(inst);
        double instVdcValue = *dcOffsetPM1DItr;
        double const prevVcmValue = prOffsetCmWithImp->GetCache(inst);
        double instVcmValue(prOffsetCm->GetCache(inst));
        // Compensate the Vdc & Vcm value by user defined DUT impedance
        if (instImpValue < AWGPRISM_DUT_IMPEDANCE_MAX) {
            instVdcValue *= (1 + AWGPRISM_OUTPUT_IMPEDANCE / instImpValue);
            instVcmValue *= (1 + AWGPRISM_OUTPUT_IMPEDANCE / instImpValue);
        }
        // Write both Vdc and Vcm values
        AWGPRISM_PR_STATIC_DC::RampToDesiredVoltage(rItem, reg, prevVdcValue, instVdcValue); // Writes the VOS DAC register
        AWGPRISM_PR_VCM_OFFSET::RampToDesiredVoltage(rItem, reg, prevVcmValue, instVcmValue); // Writes the VCM DAC register

        // Update the cache with user value (used by GDT and reprogramming Vdc when DUTImpedance is updated)
        SetCache(inst, *dcOffsetPM1DItr);
        prOffsetDcWithImp->SetCache(inst, instVdcValue);
        prOffsetCmWithImp->SetCache(inst, instVcmValue);
    } // for (pinItr ...)
    // Update the hwCxt with status poller busy for DAC update
    Phoenix::CpiStatusPooler(hwc, statusVoffsetDacBusy).append(rsrc, usTimeoutMaxBusy);
} // AWGPRISM_PR_STATIC_DC::Write()

// ---------------------------------------------------------------------------

// This function is used to ramp the VOS DAC to the desired setting in small increments, to avoid causing a power fault on the PRISM board.
// The exact final DAC value specified will be written to the DAC after ramping is finished.
void AWGPRISM_PR_STATIC_DC::RampToDesiredVoltage(Core::ResourceItem const &rItem, Core::Register &reg, const double& prevValue, const double& newValue)
{
    double currentValue(prevValue);
    if (prevValue < newValue) { // ramp upwards
        currentValue += rampVoltage; // first step
        while (currentValue < newValue) {
            const unsigned int regValue = ((PrismSupport::encodeDAC(currentValue, SRC_VOS_DAC_REF_VAL_LSB) << SRC_VOS_DAC_REF_VAL_OFFSET) & SRC_VOS_DAC_REF_VAL);
            reg.setResource(rItem); // waitForTag clears setResource within a data sequence
            reg.write(SRC_VOS_DAC_REF, regValue);
            reg.waitForTag(reg.getTag(usRampWaitTime));
            currentValue += rampVoltage; // increase the voltage 100mV at a time
        }
    }
    else { // ramp downwards
        currentValue -= rampVoltage; // first step
        while (currentValue > newValue) {
            const unsigned int regValue = ((PrismSupport::encodeDAC(currentValue, SRC_VOS_DAC_REF_VAL_LSB) << SRC_VOS_DAC_REF_VAL_OFFSET) & SRC_VOS_DAC_REF_VAL);
            reg.setResource(rItem); // waitForTag clears setResource within a data sequence
            reg.write(SRC_VOS_DAC_REF, regValue);
            reg.waitForTag(reg.getTag(usRampWaitTime));
            currentValue -= rampVoltage; // decrease the voltage 100mV at a time
        }
    }
    // write the final actual vos value
    reg.setResource(rItem); // waitForTag clears setResource within a data sequence
    const unsigned int regValue = ((PrismSupport::encodeDAC(newValue, SRC_VOS_DAC_REF_VAL_LSB) << SRC_VOS_DAC_REF_VAL_OFFSET) & SRC_VOS_DAC_REF_VAL);
    reg.write(SRC_VOS_DAC_REF, regValue);
}

//-------------------------------------------------------------------------------
// AWGPRISM_PR_STATIC_DC_WITH_IMPEDANCE
// Second property cache for VCM which stores VCM value with impedance factored in
//-------------------------------------------------------------------------------
AWGPRISM_PR_STATIC_DC_WITH_IMPEDANCE::AWGPRISM_PR_STATIC_DC_WITH_IMPEDANCE(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int instance_num, unsigned mux_paths_num) :
    UTL_PROPERTY_FLOAT_MUX_PM1D (property_id, description, instance_num, 0.0, mux_paths_num)
{
    /* Intentionally left blank */
} // AWGPRISM_PR_STATIC_DC_WITH_IMPEDANCE::AWGPRISM_PR_STATIC_DC_WITH_IMPEDANCE()

// ---------------------------------------------------------------------------

//-------------------------------------------------------------------------------
// AWGPRISM_PR_DUT_IMPEDANCE
// Supporting API: DSP.SetDUTImpedance(const PinML& Pins, const FloatM& Impedance)
//                 DSP.SetDUTImpedance(const PinML& Pins, const FloatM1D& Impedance)
//-------------------------------------------------------------------------------
AWGPRISM_PR_DUT_IMPEDANCE::AWGPRISM_PR_DUT_IMPEDANCE(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int instance_num) :
    UTL_PROPERTY_FLOAT_PM1D (property_id, description, instance_num, DBL_MAX)
{
    /* Intentionally left blank */
} // AWGPRISM_PR_DUT_IMPEDANCE::AWGPRISM_PR_DUT_IMPEDANCE()

// ---------------------------------------------------------------------------

void AWGPRISM_PR_DUT_IMPEDANCE::GetConstraints(double &min, double &max) const
{
    min = AWGPRISM_DUT_IMPEDANCE_MIN;
    max = DBL_MAX;
} // AWGPRISM_PR_DUT_IMPEDANCE::GetConstraints()

// ---------------------------------------------------------------------------

void AWGPRISM_PR_DUT_IMPEDANCE::SetChannelCache(const utl_IPinML &pins, const double impedance)
{
    for (utl_IPinMLIter pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        const utl_PinSRec &sRec = *pinItr;
        int const instance(sRec.GetInstance());
        int const instAP = (PrismSupport::isAPpin(instance) ? (instance - 0) : 
                           (PrismSupport::isANpin(instance) ? (instance - 1) :
                           (PrismSupport::isBPpin(instance) ? (instance - 2) : 
                                                              (instance - 3))));

        for (int inst(instAP); inst < (instAP+4); ++inst)
            if (!IsRedundant(inst, impedance)) 
                SetCache(inst, impedance);
    }
}

// ---------------------------------------------------------------------------

//-------------------------------------------------------------------------------
// AWGPRISM_PR_WAVEFORM_LOAD
//-------------------------------------------------------------------------------
class AWGPRISM_PR_WAVEFORM_LOAD : public UTL_PROPERTY_STRUCT_PINML
{
public:
    AWGPRISM_PR_WAVEFORM_LOAD (UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) :
        UTL_PROPERTY_STRUCT_PINML (property_id, description)
    { /* Intentionally left blank */ }

    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
    {
        const UTL_DSP_WAVEFORM_LOAD_STRUCT& st = (const UTL_DSP_WAVEFORM_LOAD_STRUCT&) value;
        std::ostringstream s;
  
        if (st.Task == UTL_DSP_WAVEFORM_LOAD_NORMALIZED_TASK || st.Task == UTL_DSP_WAVEFORM_LOAD_PINS_NORMALIZED_TASK) {
            s << UTL_PHX_BOARD_NAME_PRISM << ": DSP.LoadNormalizedWaveform() is not supported.";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
            return false;
        }
        else if (st.Task == UTL_DSP_WAVEFORM_LOAD_WITH_DATA_TASK) {
            if (st.Scaling == true)
                s << UTL_PHX_BOARD_NAME_PRISM << ": DSP.LoadWaveform(Waveform, Data, Scaling) is not supported.";
            else
                s << UTL_PHX_BOARD_NAME_PRISM << ": DSP.LoadWaveform(Waveform, Data) is not supported.";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
            return false;
        }
        else if (st.Task == UTL_DSP_WAVEFORM_LOAD_PINS_WITH_DATA_TASK) {
            if (st.Scaling == true)
                s << UTL_PHX_BOARD_NAME_PRISM << ": DSP.LoadWaveform(Waveform, Pins, Data, Scaling) is not supported.";
            else
                s << UTL_PHX_BOARD_NAME_PRISM << ": DSP.LoadWaveform(Waveform, Pins, Data) is not supported.";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
            return false;
        }
        else if (st.Task == UTL_DSP_WAVEFORM_LOAD_TASK && st.Scaling == true) {
            s << UTL_PHX_BOARD_NAME_PRISM << ": DSP.LoadWaveform(Waveform, Scaling) is not supported.";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
            return false;
        }
        else if (st.Task != UTL_DSP_WAVEFORM_LOAD_TASK) {
            s << UTL_PHX_BOARD_NAME_PRISM << ": Invalid Task (" << IntS(st.Task) << ") in DSP.LoadWaveform().";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
            return false;
        }
        return true;
    }

    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
    { /* Intentionally left blank */ }
};


//-------------------------------------------------------------------------------
// AWGPRISM_PR_CONNECT
// Supporting APIs: DSP.Connect(const PinML& Pins, const DSPConnectPathS& Path, const DSPConnectModeS& Mode)
//                  DSP.Disconnect(const PinML& Pins, const DSPConnectPathS& Path, bool instrToMatrix)
//-------------------------------------------------------------------------------
bool AWGPRISM_PR_CONNECT::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    // Validate method is shared between AWG and DIG
    // Need to verify that AWG is not disconnected from Loopback mode leaving DIG connected
    return sharedConnectControl->ValidateConnection(*propMgr->GetCurrentPins(), value);
}

void AWGPRISM_PR_CONNECT::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    // get reference to struct
    const UTL_DSP_CONNECT_STRUCT& st = (const UTL_DSP_CONNECT_STRUCT&) value;
    const DSPConnectPathS connectPath(st.Path.GetScalarValue());

    // check task
    switch (st.Task)
    {
        case UTL_DSP_CONNECT_TASK: {
            if (connectPath == DSP_TO_DUT)
                sharedConnectControl->WriteConnectAwgDspToDut(pins, st.Mode);
            else if (connectPath == DSP_LOOPBACK)
                sharedConnectControl->WriteConnectAwgLoopback(pins, st.Mode);
            break;
        }
        case UTL_DSP_DISCONNECT_TASK: {
            sharedConnectControl->WriteDisconnectAwgDsp(pins, connectPath);
            break;
        }
        default: break;
    }
}


//-------------------------------------------------------------------------------
// AWGPRISM_PR_CONNECT_STATE
// Supporting API: DSP.GetConnectState(const PinML& Pins, const DSPConnectPathS& Path)
//-------------------------------------------------------------------------------
void AWGPRISM_PR_CONNECT_STATE::Read (const utl_IPinML& pins, ConnectStateM1D& value)
{
    utl_IPinMLIter ipin;
    utl_IRWEnumM1DIter connectStateItr(value, ipin);
    for (ipin = pins.Begin(); !ipin.End(); ++ipin) 
    {
        const utl_PinSRec &pin = *ipin;
        bool connectionStatus (false);

        sharedConnectControl->ReadConnectStateDsp(pin, connectPath, connectionStatus);
        *connectStateItr = (connectionStatus ? CONNECT_ON : CONNECT_OFF);
    }
}


//-------------------------------------------------------------------------------
// AWGPRISM_PR_CONNECT_MODE
// Supporting API: DSP.GetConnectMode(const PinML& Pins, const DSPConnectPathS& Path)
//-------------------------------------------------------------------------------
void AWGPRISM_PR_CONNECT_MODE::Read (const utl_IPinML& pins, DSPConnectModeM1D& value)
{
    utl_IPinMLIter ipin;
    utl_IRWEnumM1DIter connectModeItr(value, ipin);
    for (ipin = pins.Begin(); !ipin.End(); ++ipin) 
    {
        const utl_PinSRec &pin = *ipin;
        bool connectionModeIsDIFF (false);
  
        sharedConnectControl->ReadConnectModeDsp(pin, connectPath, connectionModeIsDIFF);
        *connectModeItr = (connectionModeIsDIFF ? DSP_MODE_DIFF : DSP_MODE_SE);
    }
}


//-------------------------------------------------------------------------------
// AWGPRISM_PR_SAMPLE_CLOCK
// Supporting APIs: DSP.SetClockSource(const PinML& Pins, const DSPClockSourceS& Source)
//                      -- We only support Source=DSP_CLOCK_INTERNAL
//                  DSP.SetClockReference(const PinML& Pins, const DSPClockRefS& Reference)
//                      -- We only support Reference=DSP_CLOCK_REF_AUTO
// This property is defined only for Validation.
//-------------------------------------------------------------------------------
bool AWGPRISM_PR_SAMPLE_CLOCK::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    // get reference to struct
    const UTL_DSP_SAMPLE_CLOCK_STRUCT& st =(const UTL_DSP_SAMPLE_CLOCK_STRUCT&) value;
  
    switch (st.Task) {
        case UTL_DSP_SAMPLE_CLOCK_SOURCE_TASK: {
            if (st.Source != DSP_CLOCK_INTERNAL) {
                std::ostringstream s;
                s << UTL_PHX_BOARD_NAME_PRISM << ": DSPClockSource = " << strstr(st.Source.GetText(), "") << " is not supported in DSP.SetClockSource() API.";
                UTL_ReportError(UTL_ERR_UNSUPPORTED_API, s.str().c_str());
                return false;
            }
            break;
        }
        case UTL_DSP_SAMPLE_CLOCK_REFERENCE_TASK: {
            if (st.Reference != DSP_CLOCK_REF_AUTO) {
                std::ostringstream s;
                s << UTL_PHX_BOARD_NAME_PRISM << ": DSPClockRef = " << strstr(st.Reference.GetText(), "") << " is not supported in DSP.SetClockReference() API.";
                UTL_ReportError(UTL_ERR_UNSUPPORTED_API, s.str().c_str());
                return false;
            }
            break;
        }
        case UTL_DSP_SAMPLE_CLOCK_SOURCE_SYNCREF_TASK: {
            std::ostringstream s;
            s << UTL_PHX_BOARD_NAME_PRISM << ": DSP.SetClockSourceSyncRef() is not supported.";
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, s.str().c_str());
            return false;
            break;
        }
        default: {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
            return false;
        }
    }
    return true;
}

//-------------------------------------------------------------------------------
// AWGPRISM_PR_TRIGGER_CONNECT
// Supporting APIs: DSP.ConnectTrigger(Pins, Type, SyncRef, Event)
//                      -- We only support Type=DSP_TRIGGER_START and Type=DSP_TRIGGER_NEXT
//                      -- We only support Event=DSP_TRIGGER_RISING
//                  DSP.DisconnectTrigger(Pins, Type)
//                  DSP.GetTriggerConnectState(Pins, Type)
//                  DSP.GetTriggerSyncRef(Pins, Type)
//-------------------------------------------------------------------------------
bool AWGPRISM_PR_TRIGGER_CONNECT::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    // get reference to struct
    const UTL_DSP_TRIGGER_CONNECT_STRUCT& st = (const UTL_DSP_TRIGGER_CONNECT_STRUCT&) value;
    std::ostringstream s;
  
    // validate task
    if (st.Task == UTL_DSP_TRIGGER_CONNECT_DUT_TASK) {
        s << UTL_PHX_BOARD_NAME_PRISM  << ": DSP.ConnectDUTTrigger() is not supported.";
        UTL_ReportError(UTL_ERR_UNSUPPORTED_API, s.str().c_str());
        return false;
    }
    else if (st.Task == UTL_DSP_TRIGGER_ENVELOPE_THRESHOLD_TASK) {
        s << UTL_PHX_BOARD_NAME_PRISM << ": DSP.SetEnvelopeTriggerLevel() is not supported.";
        UTL_ReportError(UTL_ERR_UNSUPPORTED_API, s.str().c_str());
        return false;
    }
    else if (st.Task == UTL_DSP_TRIGGER_CONNECT_INTERNAL_TASK) {
        s << UTL_PHX_BOARD_NAME_PRISM << ": DSP.ConnectTrigger(Pins, Type, Count, Period) is not supported.";
        UTL_ReportError(UTL_ERR_UNSUPPORTED_API, s.str().c_str());
        return false;
    }
    else if ((st.Task != UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK) && (st.Task != UTL_DSP_TRIGGER_DISCONNECT_TASK)) {
       UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
       return false;
    }
  
    // validate type
    if ((st.Type != DSP_TRIGGER_START) && (st.Type != DSP_TRIGGER_NEXT)) {
        std::ostringstream s;
        if (st.Task == UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK)
          s << UTL_PHX_BOARD_NAME_PRISM << ": DSPTriggerType = " << strstr(st.Type.GetText(), "") << " is not supported in DSP.ConnectTrigger() API.";
        else if (st.Task == UTL_DSP_TRIGGER_DISCONNECT_TASK)
          s << UTL_PHX_BOARD_NAME_PRISM << ": DSPTriggerType = " << strstr(st.Type.GetText(), "") << " is not supported in DSP.DisconnectTrigger() API.";
        UTL_ReportError(UTL_ERR_UNSUPPORTED_API, s.str().c_str());
        return false;
    }
  
    // validate event
    if (st.Task == UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK && st.Event != DSP_TRIGGER_RISING) {
        std::ostringstream s;
        s << UTL_PHX_BOARD_NAME_PRISM << ": DSPTriggerEvent = " << strstr(st.Event.GetText(), "") << " is not supported in DSP.ConnectTrigger() API.";
        UTL_ReportError(UTL_ERR_UNSUPPORTED_API, s.str().c_str());
        return false;
    }

    // make sure type and syncref are scalar
    if ((st.Type.GetDataConfig() != SV_SCALAR_S) && (st.Type != UTL_VOID)) {
        std::ostringstream s;
        s << UTL_PHX_BOARD_NAME_PRISM << ": Failed to execute DSP.ConnectTrigger() API. Non scalar Type parameter detected. Only supports scalar Type.";
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str(), UTL_VOID, NO_SITES, "Pins", *propMgr->GetCurrentPins(), "Type", st.Type, __FILE__, __LINE__);
        return false;
    }
    if ((st.SyncRef.GetDataConfig() != SV_SCALAR_S) && (st.SyncRef != UTL_VOID)) {
        std::ostringstream s;
        s << UTL_PHX_BOARD_NAME_PRISM << ": Failed to execute DSP.ConnectTrigger() API. Non scalar SyncRef parameter detected. Only supports scalar SyncRef.";
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str(), UTL_VOID, NO_SITES, "Pins", *propMgr->GetCurrentPins(), "SyncRef", st.SyncRef, __FILE__, __LINE__);
        return false;
    }
  
    if (st.Task == UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK) {
        if (st.Type == DSP_TRIGGER_START && !prTriggerSyncLineStart->Validate(pins, st.SyncLine))
            return false;
        else if (st.Type == DSP_TRIGGER_NEXT && !prTriggerSyncLineNext->Validate(pins, st.SyncLine))
            return false;
    }
    return true;
}

void AWGPRISM_PR_TRIGGER_CONNECT::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    // get reference to struct
    const UTL_DSP_TRIGGER_CONNECT_STRUCT& st = (const UTL_DSP_TRIGGER_CONNECT_STRUCT&) value;
    Core::Register& reg = Core::HWContext::getCurrentThreadHWContext().getRegister();
    int const syncLineStartInit(prTriggerSyncLineStart->GetInitValue());
    int const syncLineNextInit(prTriggerSyncLineNext->GetInitValue());
  
    if (st.Task == UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK) { // connect trigger
        utl_IPinMLIter ipin;
        utl_IRIntM1DIter isyncline(st.SyncLine, ipin);
        for (ipin = pins.Begin(); !ipin.End(); ++ipin) {
            int instance = (*ipin).GetInstance();
            const utl_PinSRec &sRec = *ipin;
            reg.setResource(ipin->GetTesterBusResourceItem());

            using namespace LTXC::PHX_PRISM::SEG1::CPIN; // For EVMAP register
            if (st.Type == DSP_TRIGGER_START) {
                int eventStart = ((sRec.GetBoardChannel() % 2) == 0) ? 0 : 2;
                reg.write(EVMAP, ((EVMAP_PTR_WE | ((0 << EVMAP_OUT_OFFSET) & EVMAP_OUT) |         // output event from segment
                                  (((eventStart << EVMAP_PTR_OFFSET) & EVMAP_PTR))) |             // event number (start)
                                  (EVMAP_EV_WE | ((*isyncline << EVMAP_EV_OFFSET) & EVMAP_EV)))); // evsw slot link event #
                reg.write(SRC_CSR, (SRC_CSR_BP_START_EN_WE | ((1 << SRC_CSR_BP_START_EN_OFFSET) & SRC_CSR_BP_START_EN))); // enable BP Start event
                // Update caches after a successful write to HW
                prTriggerStatusStart->SetCache(instance, CONNECT_ON);
                prTriggerSyncRefStart->SetCache(instance, st.SyncRef);
                prTriggerSyncLineStart->SetCache(instance, *isyncline);
            }
            else if (st.Type == DSP_TRIGGER_NEXT) {
                int eventNext  = ((sRec.GetBoardChannel() % 2) == 0) ? 1 : 3;
                reg.write(EVMAP, ((EVMAP_PTR_WE | ((0 << EVMAP_OUT_OFFSET) & EVMAP_OUT) |         // output event from segment 
                                  (((eventNext << EVMAP_PTR_OFFSET) & EVMAP_PTR))) |              // event number (next)
                                  (EVMAP_EV_WE | ((*isyncline << EVMAP_EV_OFFSET) & EVMAP_EV)))); // evsw slot link event #
                reg.write(SRC_CSR, (SRC_CSR_BP_NEXT_EN_WE | ((1 << SRC_CSR_BP_NEXT_EN_OFFSET) & SRC_CSR_BP_NEXT_EN))); // enable BP Next event
                // Update caches after a successful write to HW
                prTriggerStatusNext->SetCache(instance, CONNECT_ON);
                prTriggerSyncRefNext->SetCache(instance, st.SyncRef);
                prTriggerSyncLineNext->SetCache(instance, *isyncline);
            }
        }
    }
    else if (st.Task == UTL_DSP_TRIGGER_DISCONNECT_TASK) { // disconnect trigger
        utl_IPinMLIter ipin;
        for (ipin = pins.Begin(); !ipin.End(); ++ipin) {
            reg.setResource(ipin->GetTesterBusResourceItem());
            int instance = (*ipin).GetInstance();
            if (st.Type == DSP_TRIGGER_START) {
                reg.write(SRC_CSR, (SRC_CSR_BP_START_EN_WE | ((0 << SRC_CSR_BP_START_EN_OFFSET) & SRC_CSR_BP_START_EN))); // disable BP Start event
                prTriggerStatusStart->SetCache(instance, CONNECT_OFF);
                prTriggerSyncRefStart->SetCache(instance, "");
                prTriggerSyncLineStart->SetCache(instance, syncLineStartInit);
            }
            else if (st.Type == DSP_TRIGGER_NEXT) {
                reg.write(SRC_CSR, (SRC_CSR_BP_NEXT_EN_WE | ((0 << SRC_CSR_BP_NEXT_EN_OFFSET) & SRC_CSR_BP_NEXT_EN))); // disable BP Next event
                prTriggerStatusNext->SetCache(instance, CONNECT_OFF);
                prTriggerSyncRefNext->SetCache(instance, "");
                prTriggerSyncLineNext->SetCache(instance, syncLineNextInit);
            }
        }
    }
}


//-------------------------------------------------------------------------------
// AWGPRISM_PR_TRIGGER_DELAY
// Supporting APIs: DSP.SetTriggerDelay(Pins, Delay)
//                  DSP.GetTriggerDelay(Pins)
//-------------------------------------------------------------------------------
bool AWGPRISM_PR_TRIGGER_DELAY::Validate (const utl_IPinML& pins, const FloatM1D& value) const
{
    if (value.GetDataConfig() != SV_SCALAR_S) {
        std::ostringstream s;
        s << UTL_PHX_BOARD_NAME_PRISM << ": Failed to execute DSP.SetTriggerDelay() API. Non scalar Delay parameter value detected. Only supports scalar Delay parameter value.";
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str(), UTL_VOID, NO_SITES, "Pins", *propMgr->GetCurrentPins(), "Delay", value, __FILE__, __LINE__);
        return false;
    }

    const double delayScalar(value.GetScalarValue());
    if ((delayScalar < AWGPRISM_TRIG_DLY_MIN) || (delayScalar > AWGPRISM_TRIG_DLY_MAX)) {
        std::ostringstream s;
        s << UTL_PHX_BOARD_NAME_PRISM << ": Failed to execute DSP.SetTriggerDelay() API. Delay value of " << delayScalar << " is out of range.";
        UTL_ErrorValueList errors;
        errors.push_back(UTL_ErrorValueInfo("Pins", *propMgr->GetCurrentPins()));
        errors.push_back(UTL_ErrorValueInfo("Delay", value));
        errors.push_back(UTL_ErrorValueInfo("Min", FloatS(AWGPRISM_TRIG_DLY_MIN)));
        errors.push_back(UTL_ErrorValueInfo("Max", FloatS(AWGPRISM_TRIG_DLY_MAX)));
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, s.str().c_str(),
                        UTL_VOID, NO_SITES, errors, __FILE__, __LINE__);
        return false;
    }

    return true;
}

void AWGPRISM_PR_TRIGGER_DELAY::Write (const utl_IPinML& pins, const FloatM1D& delay)
{
    Core::Register& reg = Core::HWContext::getCurrentThreadHWContext().getRegister();

    // Segment  Channel        START      NEXT
    //    1        1     ->   event 0   event 1
    //    1        2     ->   event 2   event 3
    //
    //    2        3     ->   event 0   event 1
    //    2        4     ->   event 2   event 3
    //
    //    3        5     ->   event 0   event 1
    //    3        6     ->   event 2   event 3
    //
    //    4        7     ->   event 0   event 1
    //    4        8     ->   event 2   event 3

    const double delayScalar(delay.GetScalarValue());
    int dlay = PrismSupport::convertDouble2Int(delayScalar, ITRG_CSR_DLY_LSB);
    for (AwgChannelGroupIter chItr(pins.GetFilteredTesterBusResource()); !chItr.atEnd(); ++chItr) {
        Core::ResourceItem const &rItem(chItr.getFirstResourceItem());
        int chan = PrismConfigSupport::getDspRelChannelId(rItem);
        int eventNum = ((chan % 2) == 0) ? 0 : 2;
        reg.setResource(rItem);
        reg.write(ITRG_CSR_P, (ITRG_CSR_P_NUM_WE | ((eventNum << ITRG_CSR_P_NUM_OFFSET) & ITRG_CSR_P_NUM)));
        reg.write(ITRG_CSR, (ITRG_CSR_DLY_WE | ((dlay << ITRG_CSR_DLY_OFFSET) & ITRG_CSR_DLY))); // Write delay to START event
        reg.write(ITRG_CSR, (ITRG_CSR_DLY_WE | ((dlay << ITRG_CSR_DLY_OFFSET) & ITRG_CSR_DLY))); // Write delay to NEXT  event
    }
}

void AWGPRISM_PR_TRIGGER_DELAY::Read (const utl_IPinML& pins, FloatM1D& delay)
{
    if (UTL_DataSeqManager::getInstance().IsSeqRecording()) {
        std::ostringstream s;
        s << UTL_PHX_BOARD_NAME_PRISM << ": DSP.GetTriggerDelay() not supported in bus sequences.\n";
        UTL_ReportError(UTL_ERR_UNSUPPORTED_API, s.str().c_str());
    }
    else {
        Core::Register& reg = Core::HWContext::getCurrentThreadHWContext().getRegister();
        utl_IPinMLIter pinItr;
        utl_IRWFloatM1DIter delayPM1DItr(delay, pinItr);
        for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
            const utl_PinSRec &sRec = *pinItr;
            int eventNum = ((sRec.GetBoardChannel() % 2) == 0) ? 0 : 2;
            reg.setResource(sRec.GetTesterBusResourceItem());
            reg.write(ITRG_CSR_P, (ITRG_CSR_P_NUM_WE | ((eventNum << ITRG_CSR_P_NUM_OFFSET) & ITRG_CSR_P_NUM)));
            *delayPM1DItr = (((reg.read(ITRG_CSR) >> ITRG_CSR_DLY_OFFSET) & ITRG_CSR_DLY) * ITRG_CSR_DLY_LSB);
        }
    }
}


//-------------------------------------------------------------------------------
// AWGPRISM_DRIVER
//-------------------------------------------------------------------------------

int AWGPRISM_DRIVER::hwType(0);

// constructor creates single object
AWGPRISM_DRIVER::AWGPRISM_DRIVER() :
    UTL_DRIVER(UTL_DRIVER_NAME_AWGPRISM, "dsp", BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
{
    // Register all supported hardware types:
    hwType = RegisterHardwareType(UTL_PHX_HWTYPE_AWGPRISM);
}

void AWGPRISM_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
    OkayToUnload = true;
    // determine tester type
    // must be done only after board inventory in UTLDriverManager::bootTP()
    std::string testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
    if (testerType.empty() || testerType.compare("PHX"))
        return; // no tester type found (when no user_config) or unsupported tester type
    // BoardIDs is defined in the driver base class
    UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, UTL_PHX_BOARD_NAME_PRISM);
}

void AWGPRISM_DRIVER::Initialize(UTL_DRIVER_MODE mode)
{
    // Determine tester type.
    // This must be done only after board inventory in UTLDriverManager::bootTP()
    std::string const &testerType(Core::TesterBusIf().getSystemConfiguratorName());
    if (testerType.empty())
        return; // no tester type found (when no user_config)
  
    bool has8ChPrism = (PrismSupport::MaxPrismVariation() >= 1);
  
    if (UTL_DRIVER_MODE_RUNTIME == mode) {
        // Register the resource descriptors
        UTL_RESOURCE_DESCRIPTOR *rsrc(new UTL_RESOURCE_ANALOG_DESCRIPTOR(UTL_PHX_HWTYPE_AWGPRISM, MAX_CHANNELS_PER_BOARD_AWGPRISM / (has8ChPrism ? 1 : 4), MAX_RESOURCES_PER_CHANNEL_AWGPRISM, 1 /*channel offset*/, EVc_AnalogPin, PINTYPE_DSP_PIN));
  
        UTL_RESOURCE_BOARD_INFO boardInfo;
        boardInfo.HardwareType = hwType;
        boardInfo.Revision     = "";
        boardInfo.MinVariation = 0;
        boardInfo.MaxVariation = 255;
        boardInfo.BoardName    = UTL_PHX_BOARD_NAME_PRISM;
        boardInfo.PartNumber   = "979-1777";
        rsrc->AddHardwareType(hwType, boardInfo);
  
        std::vector<std::string> prefixes;
        prefixes.push_back("AWG");
        rsrc->SetPrefixes(prefixes);
  
        std::vector<std::string> suffixes;
        suffixes.push_back("AP");
        suffixes.push_back("AN");
        suffixes.push_back("BP");
        suffixes.push_back("BN");
        rsrc->SetSuffixes(suffixes);
  
        RegisterResource(rsrc);
    }
  
    Core::TesterBus::UserSystemTranslator const &translator(Core::TesterBusIf().getUserSystemTranslator());
    int const maxResourcesPerBucket(translator.getMaxPhysicalSlotsPerCage() * MAX_RESOURCES_PER_BOARD_AWGPRISM);
    unsigned const maxResourcesPerChannel (MAX_RESOURCES_PER_CHANNEL_AWGPRISM);
  
    // Register properties here.
    // Properties that perform a read need the attribute UTL_PROPERTY_WITHOUT_GLOBAL_SS until the method can be re-implemented to avoid
    // performing the read so that bus sequences will not be precluded from using the property with VI1 resources. Methods that depend
    // on Status Poller reads are allowed to be used in bus sequences.
  
    // criteria for a property to be UTL_PROPERTY_THREAD_SAFE:
    //  - default is not thread safe
    //  - thread safe only for properties that modify hardware with (potentially) at least 2 register accesses
    // Thus not thread safe for noop props, sw only props (cache only...), one reg access props
    // UTL_PROPERTY_THREAD_SAFE can not be used for properties that use indexer until SPR 155663 is fixed.
    // UTL_PROPERTY_THREAD_SAFE can not be used for properties that use UTL_SERIALIZER until the root cause of SPR 166884 is fixed.
  
    // local caches
  
    // Connect
    RegisterProperty (new PRISM_PR_RESOLUTION       (UTL_DSP_PR_RESOLUTION,                static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE), maxResourcesPerBucket, DSP_RESOLUTION_HS, *indexerDef, {DSP_RESOLUTION_HS}));
    RegisterProperty (new AWGPRISM_PR_CONNECT_STATE (UTL_DSP_PR_CONNECT_STATE_DUT,         static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS), maxResourcesPerBucket, CONNECT_OFF, DSP_TO_DUT));
    RegisterProperty (new AWGPRISM_PR_CONNECT_STATE (UTL_DSP_PR_CONNECT_STATE_LOOPBACK,    static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS), maxResourcesPerBucket, CONNECT_OFF, DSP_LOOPBACK));
    RegisterProperty (new AWGPRISM_PR_CONNECT_MODE  (UTL_DSP_PR_CONNECT_MODE_DUT,          static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS), maxResourcesPerBucket, DSP_MODE_SE, maxResourcesPerChannel, DSP_TO_DUT));
    RegisterProperty (new AWGPRISM_PR_CONNECT_MODE  (UTL_DSP_PR_CONNECT_MODE_LOOPBACK,     static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS), maxResourcesPerBucket, DSP_MODE_SE, maxResourcesPerChannel, DSP_LOOPBACK));
  
    // Sampling clocks
    RegisterProperty (new PRISM_PR_CLOCK_SOURCE (UTL_DSP_PR_SAMPLE_CLOCK_SOURCE,    static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_CACHE), 0, DSP_CLOCK_INTERNAL, *indexerDef, {DSP_CLOCK_INTERNAL}));
    RegisterProperty (new PRISM_PR_CLOCK_REF    (UTL_DSP_PR_SAMPLE_CLOCK_REFERENCE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_CACHE), 0, DSP_CLOCK_REF_AUTO, maxResourcesPerChannel, {DSP_CLOCK_REF_AUTO}));
  
    // Offset
    RegisterProperty (prOffsetMode = new AWGPRISM_PR_VCM_OFFSET_MODE (UTL_DSP_PR_OFFSET_MODE,   UTL_PROPERTY_NORMAL, maxResourcesPerBucket, maxResourcesPerChannel));
    RegisterProperty (prOffsetCm   = new AWGPRISM_PR_VCM_OFFSET      (UTL_DSP_PR_OFFSET,        static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxResourcesPerBucket, maxResourcesPerChannel));
    RegisterProperty (prImpedance  = new AWGPRISM_PR_DUT_IMPEDANCE   (UTL_DSP_PR_DUT_IMPEDANCE, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket));  
    RegisterProperty (prOffsetDc   = new AWGPRISM_PR_STATIC_DC       (UTL_DSP_PR_STATIC_DC,     static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS),  maxResourcesPerBucket, maxResourcesPerChannel));
    prOffsetCmWithImp = new AWGPRISM_PR_VCM_OFFSET_WITH_IMPEDANCE (UTL_DSP_PR_INVALID, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxResourcesPerBucket, maxResourcesPerChannel);
    prOffsetDcWithImp = new AWGPRISM_PR_STATIC_DC_WITH_IMPEDANCE  (UTL_DSP_PR_INVALID, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxResourcesPerBucket, maxResourcesPerChannel);
  
    // Gain/Range
    RegisterProperty(prRange = new AWGPRISM_PR_FLOAT_MUX_PM1D_WITH_IMPEDANCE(UTL_DSP_PR_RANGE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxResourcesPerBucket, AWGPRISM_RANGE_MIN, AWGPRISM_RANGE_MAX, AWGPRISM_RANGE_DEF, MAX_RESOURCES_PER_CHANNEL_AWGPRISM, prImpedance));
  
    // Trigger
    RegisterProperty (prTriggerDelay         = new AWGPRISM_PR_TRIGGER_DELAY (UTL_DSP_PR_TRIGGER_DELAY,          static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_CACHE), maxResourcesPerBucket, maxResourcesPerChannel));
    RegisterProperty (new PRISM_PR_TRIGGER_SOURCE   (UTL_DSP_PR_TRIGGER_SOURCE_START,   static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_CACHE), 0, DSP_TRIGGER_SYNCBUS, maxResourcesPerChannel, {DSP_TRIGGER_SYNCBUS}));
    RegisterProperty (new PRISM_PR_TRIGGER_SOURCE   (UTL_DSP_PR_TRIGGER_SOURCE_NEXT,    static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_CACHE), 0, DSP_TRIGGER_SYNCBUS, maxResourcesPerChannel, {DSP_TRIGGER_SYNCBUS}));
    RegisterProperty (new PRISM_PR_TRIGGER_EVENT    (UTL_DSP_PR_TRIGGER_EVENT_START,    static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_CACHE), 0, DSP_TRIGGER_RISING, maxResourcesPerChannel, {DSP_TRIGGER_RISING}));
    RegisterProperty (new PRISM_PR_TRIGGER_EVENT    (UTL_DSP_PR_TRIGGER_EVENT_NEXT,     static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_CACHE), 0, DSP_TRIGGER_RISING, maxResourcesPerChannel, {DSP_TRIGGER_RISING}));
    RegisterProperty (prTriggerStatusStart   = new AWGPRISM_PR_TRIGGER_STATE    (UTL_DSP_PR_TRIGGER_STATUS_START,   static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxResourcesPerBucket, CONNECT_OFF, maxResourcesPerChannel, {CONNECT_OFF, CONNECT_ON}));
    RegisterProperty (prTriggerStatusNext    = new AWGPRISM_PR_TRIGGER_STATE    (UTL_DSP_PR_TRIGGER_STATUS_NEXT,    static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxResourcesPerBucket, CONNECT_OFF, maxResourcesPerChannel, {CONNECT_OFF, CONNECT_ON}));
    RegisterProperty (prTriggerSyncRefStart  = new AWGPRISM_PR_TRIGGER_SYNCREF  (UTL_DSP_PR_TRIGGER_SYNCREF_START,  static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxResourcesPerBucket, maxResourcesPerChannel, ""));
    RegisterProperty (prTriggerSyncRefNext   = new AWGPRISM_PR_TRIGGER_SYNCREF  (UTL_DSP_PR_TRIGGER_SYNCREF_NEXT,   static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxResourcesPerBucket, maxResourcesPerChannel, ""));
    RegisterProperty (prTriggerSyncLineStart = new AWGPRISM_PR_TRIGGER_SYNCLINE (UTL_DSP_PR_TRIGGER_SYNCLINE_START, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket, -1, maxResourcesPerChannel));
    RegisterProperty (prTriggerSyncLineNext  = new AWGPRISM_PR_TRIGGER_SYNCLINE (UTL_DSP_PR_TRIGGER_SYNCLINE_NEXT,  UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket, -1, maxResourcesPerChannel));
  
    // Miscellaneous
    RegisterProperty (prTimeout = new AWGPRISM_PR_TIMEOUT(UTL_DSP_PR_TIMEOUT, UTL_PROPERTY_CACHE_ONLY, PRISM_TIMEOUT_MIN, PRISM_TIMEOUT_MAX, PRISM_TIMEOUT_DEF));
  
    // register struct pinml, int pinml or read only properties
    RegisterProperty (new UTL_PROPERTY_STRUCT             (UTL_DSP_PR_WAVEFORM,            static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_WRITE)));
    RegisterProperty (new UTL_PROPERTY_STRUCT             (UTL_DSP_PR_SEQUENCE,            static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_WRITE)));
    RegisterProperty (new AWGPRISM_PR_WAVEFORM_LOAD       (UTL_DSP_PR_WAVEFORM_LOAD,       UTL_PROPERTY_WRITE_ONLY));
    RegisterProperty (new AWGPRISM_PR_WAVEFORM_SETUP_READ (UTL_DSP_PR_WAVEFORM_SETUP_READ, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE)));
    RegisterProperty (new UTL_PROPERTY_BOOL_MUX_PM1D      (UTL_DSP_PR_LOW_SAMPLING_MODE,   static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE), 0, false, maxResourcesPerChannel));
    RegisterProperty (new AWGPRISM_PR_SAMPLE_CLOCK        (UTL_DSP_PR_SAMPLE_CLOCK,        static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE)));
    RegisterProperty (new AWGPRISM_PR_CONNECT             (UTL_DSP_PR_CONNECT,             static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ)));
    RegisterProperty (prTriggerConnect = new AWGPRISM_PR_TRIGGER_CONNECT(UTL_DSP_PR_TRIGGER_CONNECT, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ)));
  
    // Execution
    RegisterProperty(new AWGPRISM_PR_START(UTL_DSP_PR_START, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE)));
    RegisterProperty(prStop = new AWGPRISM_PR_STOP(UTL_DSP_PR_STOP, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE)));
    RegisterProperty(new AWGPRISM_PR_WAIT(UTL_DSP_PR_WAIT, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE), 0));
    RegisterProperty(new AWGPRISM_PR_PREPARE(UTL_DSP_PR_PREPARE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE)));
    RegisterProperty(new AWGPRISM_PR_OVERRANGE_FLAG(UTL_DSP_PR_OVERRANGE_FLAG, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS), maxResourcesPerBucket, maxResourcesPerChannel));
  
    // Initialization
    RegisterProperty(new AWGPRISM_PR_INITIALIZE(UTL_DSP_PR_INITIALIZE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE)));
  
    // Unsupported properties
    RegisterProperty (new AWGPRISM_PR_CONNECT_DZ            (UTL_DSP_PR_CONNECT_DZ,            static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY), maxResourcesPerBucket));
    RegisterProperty (new UTL_PROPERTY_UNSIGNED_MUX_PM1D    (UTL_DSP_PR_DECIMATION_RATIO,      static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE), 0, (int)UTL_VOID_VALUE, maxResourcesPerChannel));  
    RegisterProperty (new UNSUPPORTED_PR_STRUCT_PINML       (UTL_DSP_PR_GAIN,                  UTL_PHX_BOARD_NAME_PRISM, "DSP.SetGain()"));
    RegisterProperty (new AWGPRISM_PR_LOW_PRECISION_MODE    (UTL_DSP_PR_LOW_PRECISION_MODE,    UTL_PROPERTY_WRITE_ONLY, maxResourcesPerBucket));
    RegisterProperty (new AWGPRISM_PR_UPCONVERSION          (UTL_DSP_PR_UPCONVERSION,          UTL_PROPERTY_WRITE_ONLY));
    RegisterProperty (new AWGPRISM_PR_INTERPOLATION_MODE    (UTL_DSP_PR_INTERPOLATION_MODE,    UTL_PROPERTY_WRITE_ONLY, maxResourcesPerBucket));
    RegisterProperty (new UTL_PROPERTY_UNSIGNED_MUX_PM1D    (UTL_DSP_PR_INTERPOLATION_RATIO,   static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE), 0, (int)UTL_VOID_VALUE, maxResourcesPerChannel));  
    RegisterProperty (new UTL_PROPERTY_UNSIGNED_MUX_PM1D    (UTL_DSP_PR_DIVIDER_VALUE,         static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE), 0, (int)UTL_VOID_VALUE, maxResourcesPerChannel));  
    RegisterProperty (new AWGPRISM_PR_DOWNCONVERSION        (UTL_DSP_PR_DOWNCONVERSION,        UTL_PROPERTY_WRITE_ONLY));
    RegisterProperty (new AWGPRISM_PR_GENERATE_TRIGGERS     (UTL_DSP_PR_GENERATE_TRIGGERS,     UTL_PROPERTY_WRITE_ONLY));
    RegisterProperty (new UNSUPPORTED_PR_STRUCT_PINML       (UTL_DSP_PR_TRIGGER_TIME_OFFSET,   UTL_PHX_BOARD_NAME_PRISM, "DSP.SetTriggerDelay(Pins, Type, Delay)"));
    RegisterProperty (new AWGPRISM_PR_CONFIGURATION         (UTL_DSP_PR_CONFIGURATION,         UTL_PROPERTY_WRITE_ONLY, maxResourcesPerBucket));
    RegisterProperty (new AWGPRISM_PR_FUNCTION              (UTL_DSP_PR_FUNCTION,              UTL_PROPERTY_WRITE_ONLY, maxResourcesPerBucket));
    RegisterProperty (new AWGPRISM_PR_MARKER                (UTL_DSP_PR_MARKER,                UTL_PROPERTY_WRITE_ONLY));
    RegisterProperty (new AWGPRISM_PR_MARKER_DATA           (UTL_DSP_PR_MARKER_DATA,           UTL_PROPERTY_WRITE_ONLY));
    RegisterProperty (new UNSUPPORTED_PR_FLOAT_PM1D         (UTL_DSP_PR_STOP_LEVEL,            maxResourcesPerBucket, 0.0, UTL_PHX_BOARD_NAME_PRISM, "DSP.SetStaticDCOutputOnStop()"));
    RegisterProperty (new UNSUPPORTED_PR_FLOAT_PM1D         (UTL_DSP_PR_INVALID_MEASURE_VALUE, maxResourcesPerBucket, UTL_VOID_VALUE, UTL_PHX_BOARD_NAME_PRISM, "DSP.SetInvalidMeasureValue()"));
    RegisterProperty (new AWGPRISM_PR_SEQUENCER             (UTL_DSP_PR_SEQUENCER,             UTL_PROPERTY_WRITE_ONLY));
    RegisterProperty (new AWGPRISM_PR_SEQUENCER_JUMP        (UTL_DSP_PR_SEQUENCER_JUMP,        UTL_PROPERTY_WRITE_ONLY, maxResourcesPerBucket));
    RegisterProperty (new UNSUPPORTED_PR_STRUCT_PINML       (UTL_DSP_PR_WAVEFORM_READ,         UTL_PHX_BOARD_NAME_PRISM, "DSP.ReadWaveform()"));
    RegisterProperty (new AWGPRISM_PR_WAVEFORM_DATA         (UTL_DSP_PR_WAVEFORM_DATA,         UTL_PROPERTY_READ_ONLY));
    RegisterProperty (new AWGPRISM_PR_TRIGGER_SKEW          (UTL_DSP_PR_TRIGGER_SKEW,          static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), 0));
    RegisterProperty (new UNSUPPORTED_PR_FLOAT_PM1D         (UTL_DSP_PR_CLOCK_PHASE,           maxResourcesPerBucket, UTL_VOID_VALUE, UTL_PHX_BOARD_NAME_PRISM, "DSP.ReadWaveform()"));
    RegisterProperty (new AWGPRISM_PR_SEQUENCER_FLAG_VALUE  (UTL_DSP_PR_SEQUENCER_FLAG_VALUE,  static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE)));
    RegisterProperty (new AWGPRISM_PR_SEQUENCER_FLAGS_VALUE (UTL_DSP_PR_SEQUENCER_FLAGS_VALUE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), 0));
    RegisterProperty (new AWGPRISM_PR_EXECUTE_DC_SRC_CAL    (UTL_DSP_PR_EXECUTE_DC_SRC_CAL,    static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxResourcesPerBucket));
  
    // Register the GDT instrument for AWGPRISM
    RegisterGDTInstrument(new AWGPRISM_GDT_Instrument(hwType));
    RegisterProperty (new AWGPRISM_PR_STATUS (UTL_DSP_PR_STATUS, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxResourcesPerBucket));
}

void AWGPRISM_DRIVER::ProcessEvent(UTL_DRIVER_EVENT event)
{
    switch (event) {
    case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:
        break; // hw already inited with config fullreset
    case UTL_DRIVER_EVENT_PROGRAM_PINMAP:
        break;
    case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:
        // initialize all property cache to match the hardware
        for (int idx = GetPropertiesNum(); --idx >= 0;)
            if (GetProperty(idx))
                GetProperty(idx)->InitializeCache();
        break;

    case UTL_DRIVER_EVENT_PROGRAM_START: { // = SOT
        // initialize property cache to match the hardware
        break;
    }
    case UTL_DRIVER_EVENT_END_OF_TEST: { // = EOT
        // initialize property cache to match the hardware
        break;
    }
    case UTL_DRIVER_EVENT_POWER_CYCLED: // N/A
    case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
    case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
    default:
        break;
    }
}

// ---------------------------------------------------------------------------

void AwgCapDriver::DumpChannelSetup()
{
    PrismWaveformSupport::getAwgInstance()->dumpAllChannelSettings();
}

// ---------------------------------------------------------------------------

void AwgCapDriver::DumpProperty(const std::string propId)
{
    static UTL_DRIVER_MANAGER *drvMgr(UTL_DRIVER_MANAGER::GetDriverManager());
    if (drvMgr) {
        AWGPRISM_DRIVER *const awgPrismDriver((AWGPRISM_DRIVER *)drvMgr->GetDriver("awgprism"));
        if (awgPrismDriver) {
            awgPrismDriver->DumpProperty(std::atoi(propId.c_str()));
        }
        else {
            std::cout << "    awgPrismDriver == NULL" << std::endl;
        }
    }
    else {
        std::cout << "    drvMgr == NULL" << std::endl;
    }
}

// ---------------------------------------------------------------------------

void AwgCapDriver::SetupAwgDebugFlags(const std::string value)
{
    std::cout << "File: " << __FILE__ ", Line: " << __LINE__ << ", SetupAwgDebugFlags(value (in hex) = " << value << ") called" << std::endl;
    std::cout << "    Before: awgDebugFlags = 0x" << std::hex << std::setw(8) << std::setfill('0') << awgDebugFlags << std::dec << std::endl;
    if (value.size()) {
        std::stringstream str(value);
        str >> std::hex >> awgDebugFlags;
    }
    std::cout << "    After : awgDebugFlags = 0x" << std::hex << std::setw(8) << std::setfill('0') << awgDebugFlags << std::dec << std::endl;
}

// ---------------------------------------------------------------------------

void AwgCapDriver::SetupAwgCoefficients(const std::string value)
{
    std::cout << "File: " << __FILE__ ", Line: " << __LINE__ << ", SetupAwgCoefficients(value = " << value << ") called" << std::endl;
    if (value.size()) {
        std::string strValue(value);
        std::replace(strValue.begin(), strValue.end(), ',', ' ');
        std::stringstream str(strValue);
        int channel, range;
        double coeff0, coeff1, coeff2, coeff3;
        str >> channel >> range >> coeff0  >> coeff1 >> coeff2 >> coeff3;

        if ((channel < 1) || (channel > 8)) {
            std::cout << "Invalid channel (" << channel << ") specified. Please specify a channel between 1 and 8." << std::endl;
            return;
        }
        if ((range < 1) || (range > 4)) {
            std::cout << "Invalid range (" << range << ") specified. Please specify a range between 1 and 4." << std::endl;
            std::cout << "1 = 20dB range, 2 = 6dB, 3 = Bypass, 4 = Disconnect." << std::endl;
            return;
        }
        std::cout << "    Updating coefficients for Channel " << channel << ", Range = " << ((range == 1) ? "20dB" : ((range == 2) ? "6dB" : ((range == 3) ? "Bypass" : "Disconnect"))) << std::endl;
        --channel; --range; // channel and range are 0-indexed for the array

        std::cout << "    Before: C0 = " << std::setw(8) << std::setfill(' ') << calCoefficientMap[channel][range][0] << ", "
                             << " C1 = " << std::setw(8) << std::setfill(' ') << calCoefficientMap[channel][range][1] << ", "
                             << " C2 = " << std::setw(8) << std::setfill(' ') << calCoefficientMap[channel][range][2] << ", "
                             << " C3 = " << std::setw(8) << std::setfill(' ') << calCoefficientMap[channel][range][3] << std::endl;
        calCoefficientMap[channel][range][0] = coeff0;
        calCoefficientMap[channel][range][1] = coeff1;
        calCoefficientMap[channel][range][2] = coeff2;
        calCoefficientMap[channel][range][3] = coeff3;
        std::cout << "    After : C0 = " << std::setw(8) << std::setfill(' ') << calCoefficientMap[channel][range][0] << ", "
                             << " C1 = " << std::setw(8) << std::setfill(' ') << calCoefficientMap[channel][range][1] << ", "
                             << " C2 = " << std::setw(8) << std::setfill(' ') << calCoefficientMap[channel][range][2] << ", "
                             << " C3 = " << std::setw(8) << std::setfill(' ') << calCoefficientMap[channel][range][3] << std::endl;
    }
}

// ---------------------------------------------------------------------------

void AwgCapDriver::DumpAwgCoefficients()
{
    std::cout << "---- AWG 3rd order polynomial coefficients dump ----" << std::endl;
    std::cout << "Channel     Range          C0            C1            C2            C3" << std::endl;
    for (int channel(0); channel < MAX_CHANNELS_PER_BOARD_AWGPRISM; ++channel) {
        for (int range(0); range < 4; ++range) {
            std::cout << "   " << (channel + 1) << "   " << ((range == 0) ? "      20dB" : ((range == 1) ? "       6dB" : ((range == 2) ? "    Bypass" : "Disconnect"))) << " ";
            for (int coeff(0); coeff < 4; ++coeff) {
                std::cout << " " << std::setw(10) << std::setfill(' ') << std::right << calCoefficientMap[channel][range][coeff] << "   ";
            }
            std::cout << std::endl;
        }
    }
}

// ---------------------------------------------------------------------------

void AwgCapDriver::SetupAwgStartTimeout(const std::string value)
{
    std::cout << "File: " << __FILE__ ", Line: " << __LINE__ << ", SetupAwgStartTimeout(value (in dec) = " << value << ") called" << std::endl;
    std::cout << "    Before: usTimeoutMaxSeqBusy = " << usTimeoutMaxSeqBusy << std::endl;
    if (value.size()) {
        std::stringstream str(value);
        str >> usTimeoutMaxSeqBusy;
    }
    std::cout << "    After : usTimeoutMaxSeqBusy = " << usTimeoutMaxSeqBusy << std::endl;
}

// ---------------------------------------------------------------------------

void AwgCapDriver::SetupAwgTagDelay(const std::string value)
{
    std::cout << "File: " << __FILE__ ", Line: " << __LINE__ << ", SetupAwgTagDelay(value (in unsigned int) = " << value << ") called" << std::endl;
    std::cout << "    Before: usTagDelay = " << usTagDelay << std::endl;
    if (value.size()) {
        std::stringstream str(value);
        str >> usTagDelay;
    }
    std::cout << "    After : usTagDelay = " << usTagDelay << std::endl;
}

// ---------------------------------------------------------------------------

void AWGPRISM_DRIVER::DumpProperty(int propId) const
{
    int numProp = GetPropertiesNum();
    if (propId == -1) {
        std::cout << "Number of properties (AWGPRISM): " << numProp << std::endl;
        for (int pid = 0; pid < numProp; ++pid) {
            UTL_PROPERTY *propPtr = GetProperty(pid);
            if (propPtr) {
                std::cout << "Property[" << std::setw(3) << pid << "]: "; PrismSupport::DumpBasicPropInfo(propPtr);
            }
        }
    }
    else if (propId == -2) {
        PrismConnectState *sharedConnectControl = PrismConnectState::getInstance();
        if (sharedConnectControl) {
            std::cout << "Property[" << std::setw(3) << propId << "]: "; PrismSupport::DumpBasicPropInfo(sharedConnectControl);
            sharedConnectControl->DumpCache();
        }
    }
    else if ((propId >= 0) && (propId < numProp)) {
        UTL_PROPERTY *propPtr = GetProperty(propId);
        if (propPtr) {
            std::cout << "Property[" << std::setw(3) << propId << "]: "; PrismSupport::DumpPropInfo(propPtr);
        }
    }
    else {
        std::cout << "AWGPRISM_DRIVER::DumpProperty(propId = " << propId << ") - Invalid property id detected." << std::endl;
        std::cout << "    Max number of properties (AWGPRISM): " << numProp << std::endl;
        std::cout << "    Exception: -1 for list of all properties brief description" << std::endl;
        std::cout << "               -2 for connect control property description with cache" << std::endl;
    }
}

// ---------------------------------------------------------------------------

// Initialization
bool AWGPRISM_PR_INITIALIZE::Validate(utl_IPinML const &pins, int const &) const
{
    return sharedConnectControl->ValidateAwgInitialize(*propMgr->GetCurrentPins(), pins);
}

void AWGPRISM_PR_INITIALIZE::Write(utl_IPinML const &pins, int const &)
{
    // Initialize the following values:
    // --------------------------------
    // supported?
    //   yes    Connect State         -->  CONNECT_OFF
    //   yes    Connect Mode          -->  DSP_MODE_SE
    //          Configuration         -->  DSP_CONFIG_DIRECT
    //          Resolution            -->  DSP_RESOLUTION_HS
    //          Function              -->  DSP_FUNCTION_AC
    //   yes    DUT Impedance         -->  50 ohm
    //   yes    Offset Mode           -->  DSP_OFFSET_GROUND
    //   yes    Offset                -->  0.0
    //          Gain                  -->  1.0
    //          Sample Clock Source   -->  DSP_CLOCK_INTERNAL
    //          Sample Clock Ref      -->  DSP_CLOCK_REF_AUTO
    //          Sample Clock Syncref  -->  Undefined
    //          Sample Clock Freq     -->  MAX
    //          Output Clock Mode     -->  DSP_CLOCK_MODE_OFF
    //          Output Clock Freq     -->  1 MHz
    //          Interpolation ratio   -->  1
    //          Interpolation Mode    -->  Disabled
    //          Upconversion Mode     -->  Disabled
    //          Q Inversion           -->  DSP_Q_NORMAL
    //          Downconversion Mode   -->  Disabled
    //          Carrier Frequency     -->  Undefined
    //          Intermodulation Freq  -->  Undefined
    //          LO Frequency          -->  Undefined
    //          Decimation Ratio      -->  1
    //          Low Precision Mode    -->  Disabled
    //          Low Sampling Mode     -->  Disabled
    //   yes    Trigger               -->  None
    //   yes    Trigger Sync Ref      -->  ""
    //   yes    Trigger Delay         -->  0.0 sec
    //   yes    Timeout               -->  No timeout
    //          Sequencer Flags       -->  Disabled
    //          Invalid Measure Value -->  UTL_FAIL_VALUE
    //   yes    Static DC Output      -->  Disabled
    //          Sample Rate           -->  MAX
    //          Low Pass Filter       -->  Disabled
    //          Band Reject Filter    -->  Disabled
    //   yes    Range                 -->  MAX (1.0)
    //          UTP Averaging         -->  Disabled
    //   yes    Common Mode Offset    -->  0.0 V
    //          Waveform Loop Count   -->  0
    //          Sequence Loop Count   -->  1
    //          Overrange Flag        -->  False
    //          Markers               -->  Disabled
    //   yes    Waveforms             -->  Unselected (done in generic)
  
    PrismWaveformSupport *wfSupport = PrismWaveformSupport::getAwgInstance();
  
    // clear internals
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    Phoenix::CpiStatusPooler status(hwc, statusSeqBusyAndConnectBusy);
  
    for (AwgChannelGroupIter ctr(pins.GetFilteredTesterBusResource()); !ctr.atEnd(); ++ctr) {
        Core::ResourceItem const &rItem(ctr.getFirstResourceItem());
        reg.setResource(rItem);
  
        reg.write(SRC_CSR, SRC_CSR_TONE_EN_WE | SRC_CSR_ARM_WE); // disable & disarm
  
        int const resId(PrismConfigSupport::getChannelFirstRsrcItem(rItem).getRsrcNum());
        wfSupport->updateChannelSettingsPrepared(resId, false);
  
        // Initialize Range
        reg.write(SRC_REL, SRC_REL_RNG_SEL_WE | ((0x2 << SRC_REL_RNG_SEL_OFFSET) & SRC_REL_RNG_SEL)); // bypass/no attenuation
        status.append(reg, usTimeoutMaxBusy); // poll for SRC_CSR and SRC_REL
  
        // Clear the overrange flags
        reg.write(CAL_CSR, CAL_CSR_SRC_VOS_DAC_COR_UNF_OVF | CAL_CSR_SRC_VCM_DAC_COR_UNF_OVF); 
        reg.write(SRC_CSR, SRC_CSR_DDS_FREQ_OVR | SRC_CSR_DDS_ASF_CAL_UNF_OVF);
    }
    // Initialize DUT Impedance and range caches
    prImpedance->SetChannelCache(pins, 50.0);
    prRange->SetCache(pins, FloatM1D(pins.GetNumPins(), 0.5));
  
    // Initialize Connect State/Connect Mode
    sharedConnectControl->InitializeAwgConnections(pins);  
  
    // Initialize Offset Mode
    DSPOffsetModeM1D mode(pins.GetNumPins(), DSPOffsetModeM(DSP_OFFSET_GROUND));
    prOffsetMode->Write(pins, mode);
  
    // Initialize Common Mode Offset
    prOffsetCm->Write(pins, FloatM1D(pins.GetNumPins(), 0.0));
  
    // Initialize Triggers
    prTriggerConnect->Write(pins, UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_DISCONNECT_TASK, DSP_TRIGGER_START, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID));
    prTriggerConnect->Write(pins, UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_DISCONNECT_TASK,  DSP_TRIGGER_NEXT, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID));
  
    // Initialize Trigger Delay
    prTriggerDelay->Write(pins, FloatM1D(pins.GetNumPins(), 0.0));
  
    // Initialize Timeout
    prTimeout->SetCache(FloatS(1.0));
}

AWGPRISM_PR_PREPARE::AWGPRISM_PR_PREPARE(UTL_DSP_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
    UTL_PROPERTY_INT_PINML(propertyId, usageFlags),
    wfSupport(PrismWaveformSupport::getAwgInstance())
{ /* Intentionally left blank */ }

// Warning: AWGPRISM_PR_PREPARE::Write depends on internals cached in Validate to improve test time performance
// If the option of skipping validation is provided to user, then this area needs to be reworked.
bool AWGPRISM_PR_PREPARE::Validate(utl_IPinML const &pins, int const &value) const
{
    Region_Timer rt("AWGPRISM_PR_PREPARE::Validate", __FILE__, __LINE__, 0);
    utl_IPinMLIter pinItr;
    if (awgDebugFlags & 0x2)
        std::cout << "Application of AC calibration is turned " << ((awgDebugFlags & 0x1) ? "OFF" : "ON") << std::endl;
  
    typedef std::pair<utl_PinSRec const *, UTL_DSP_WAVEFORM *> PinSRecWfPair;
    typedef std::pair<utl_PinSRec const *, UTL_DSP_SEQUENCE *> PinSRecSeqPair;
    typedef std::forward_list<PinSRecWfPair> PinSRecWfList;
    typedef std::forward_list<PinSRecSeqPair> PinSRecSeqList;
    struct PinSRecWfSeq {
        PinSRecWfList waveforms;
        PinSRecSeqList sequences;
    };
    typedef std::map<int, PinSRecWfSeq> PinSRecWfSeqMap; // <chan resID, {list of (pinSRec, waveform), list of (pinSRec, sequence)}>
    PinSRecWfSeqMap pinSRecWfSeqs;
  
    UTL_CONST_WAVEFORM_ITERATOR wItr;
    // validate against ipins from each selected waveforms. Passed in utl_IPinML contains full list of prepared ipins (waveform info is lost).
    // no need to check for nil mgr since already used in generic driver
    // Iterate through selected waveforms
    UTL_DSP_WAVEFORM *waveform = dynamic_cast<UTL_DSP_WAVEFORM *>(waveformMgr->GetFirstSelectedWaveform(wItr));
    while (waveform) {
        // validate only waveforms with AWGPRISM pins
        // get pins, filtered by hardware type AWGPRISM
        utl_IPinML wpins(UTL_GetInternalPinML(waveform->GetSelectedPins()));
        wpins.DisableInvalidPins();
        wpins.SetFilter(utl_HWAttr(AWGPRISM_DRIVER::GetHardwareType()));
  
        // need to iterate to know if there are any pin of our hwtype
        for (pinItr = wpins.Begin(); !pinItr.End(); ++pinItr) {
            // validate non-scalar params per pin/site later
            utl_PinSRec const &pinSRec(*pinItr);
            pinSRecWfSeqs[PrismConfigSupport::getChannelFirstRsrcItem(pinSRec.GetTesterBusResourceItem()).getRsrcNum()].waveforms.push_front(std::make_pair(&pinSRec, waveform));
        }
        // Next waveform
        waveform = dynamic_cast<UTL_DSP_WAVEFORM *>(waveformMgr->GetNextSelectedWaveform(wItr));
    }
  
    // validate against ipins from each selected sequences. Passed in utl_IPinML contains full list of prepared ipins (sequence info is lost).
    // no need to check for nil mgr since already used in generic driver
    // Iterate through selected sequences
    UTL_CONST_SEQUENCE_ITERATOR sItr;
    UTL_DSP_SEQUENCE *sequence(dynamic_cast<UTL_DSP_SEQUENCE *>(waveformMgr->GetFirstSelectedSequence(sItr)));
    while (sequence) {
        // validate only sequences with AWGPRISM pins
        // get pins, filtered by hardware type AWGPRISM
        utl_IPinML wpins(UTL_GetInternalPinML(sequence->GetSelectedPins()));
        wpins.DisableInvalidPins();
        wpins.SetFilter(utl_HWAttr(AWGPRISM_DRIVER::GetHardwareType()));
  
        // need to iterate to know if there are any pin of our hwtype
        for (pinItr = wpins.Begin(); !pinItr.End(); ++pinItr) {
            // validate non-scalar params per pin/site later
            // store to validate on last setup per channel
            utl_PinSRec const &pinSRec(*pinItr);
            pinSRecWfSeqs[PrismConfigSupport::getChannelFirstRsrcItem(pinSRec.GetTesterBusResourceItem()).getRsrcNum()].sequences.push_front(std::make_pair(&pinSRec, sequence));
        }
        // Next sequence
        sequence = dynamic_cast<UTL_DSP_SEQUENCE *>(waveformMgr->GetNextSelectedSequence(sItr));
    }
  
    PTConstraintHelper ptHelper;
    // validate non-scalar params per pin/site on last wf/seq setup per channel
    for (auto const &pinSRecWfSeq : pinSRecWfSeqs) {
        // extended validation for dual wf and seq setup per channel
        if (UTL_DRIVER_MANAGER::IsExtendedValidation()) {
            PinSRecWfList const &pwfs(pinSRecWfSeq.second.waveforms);
            PinSRecSeqList const &pseqs(pinSRecWfSeq.second.sequences);
            typedef std::list<UTL_DSP_WAVEFORM *> WfList;
            typedef std::forward_list<UTL_DSP_SEQUENCE *> SeqList;
            WfList wfs;
            SeqList seqs;
            for (auto const &wf : pwfs)
                wfs.push_front(wf.second);
            for (auto const &seq : pseqs)
                seqs.push_front(seq.second);
            wfs.unique();
            seqs.unique();
            int const wfsSize(std::distance(wfs.begin(), wfs.end()));
            int const seqsSize(std::distance(seqs.begin(), seqs.end()));
  
            std::ostringstream stm;
            stm << UTL_PHX_BOARD_NAME_PRISM << ": Warning in DSP.Prepare() API." << std::endl;
            if (wfsSize > 1 && !seqsSize) {
                PinSRecWfPair const &lastWf(pwfs.front());
                stm << "There are " << wfsSize << " selected Waveforms for AWG channel group (AWG_#_AP,AWG_#_AN,AWG_#_BP,AWG_#_BN). Only a single waveform/sequence can be prepared per AWG channel group. Last selected Waveform " << lastWf.second->GetName() << " for Pin " << lastWf.first->GetPinName() << ", Site " << lastWf.first->GetSite() << " is Prepared.";
                UTL_ReportExtValidationWarning(stm.str().c_str());
            }
            else if (seqsSize > 1) {
                PinSRecSeqPair const &lastSeq(pseqs.front());
                stm << "There are " << seqsSize << " selected Sequences for AWG channel group (AWG_#_AP,AWG_#_AN,AWG_#_BP,AWG_#_BN). Only a single waveform/sequence can be prepared per AWG channel group. Last selected Sequence " << lastSeq.second->GetName() << " for Pin " << lastSeq.first->GetPinName() << ", Site " << lastSeq.first->GetSite() << " is Prepared.\n";
                UTL_ReportExtValidationWarning(stm.str().c_str());
            }
            else if (seqsSize) {
                PinSRecSeqPair const &lastSeq(pseqs.front());
                const int numWavelets(lastSeq.second->GetWaveletCount());
                if (numWavelets == 0) {
                    stm << "Sequence " << lastSeq.second->GetName() << ", Pin " << lastSeq.first->GetPinName() << ", Site " << lastSeq.first->GetSite() << " does not contain any wavelets.\n";
                    UTL_ReportExtValidationWarning(stm.str().c_str());
                }
                // wfs = all selected waveforms + all wavelets in selected sequences (generic does this)
                // check each selected wf and see if it is contained in a sequence. if not, then both sequence and wf are selected.
                // this is not performance-oriented but it is only in extended validation
                for (auto const &wf : wfs) {
                    bool isWavelet(false);
                    for (auto const &seq : seqs) {
                        for (int ii(0); (ii < seq->GetWaveletCount() && !isWavelet); ++ii) {
                            isWavelet = ((seq->GetWavelet(ii)->GetWaveform()) == wf);
                        }
                    }
                    if (!isWavelet) {
                        stm << "Detected Sequence (" << lastSeq.second->GetName() << ", Pin " << lastSeq.first->GetPinName() << ", Site " << lastSeq.first->GetSite() << ") and at least one Waveform (" << wf->GetName() << ") selected for AWG channel group (AWG_#_AP,AWG_#_AN,AWG_#_BP,AWG_#_BN). Only a single waveform/sequence can be prepared per AWG channel group. The selected Sequence (" << lastSeq.second->GetName() << ") is Prepared.\n";
                        UTL_ReportExtValidationWarning(stm.str().c_str());
                        break; // out of for (auto const &wf : wfs) loop
                    }
                }
            }
        }
        //else prioritize seq over wf as done in swghsb
  
        // pinSRecWfSeq entry exists only if there is at list 1 entry in either lists, thus not need to check for both lists being empty
        // front is last setup pair per channel
        if (pinSRecWfSeq.second.sequences.empty()) {
            PinSRecWfPair const &lastWf(pinSRecWfSeq.second.waveforms.front());
            UTL_WAVEFORM const *const waveform(lastWf.second);
            UTL_DSP_NULL_WAVEFORM const *const nullWaveform(dynamic_cast<UTL_DSP_NULL_WAVEFORM  const *const>(waveform));
            // validate waveform type
            if ((UTL_WAVEFORM_TYPE_SINE != waveform->GetType()) || nullWaveform) {
                std::ostringstream stm;
                stm << UTL_PHX_BOARD_NAME_PRISM << ": Failed to execute DSP.Prepare() API. Only Sine Waveform is supported.";
                UTL_ReportError(UTL_ERR_INVALID_SETUP,
                                stm.str().c_str(),
                                *propMgr->GetCurrentPins(), NO_SITES,
                                "Waveform Name", StringS(waveform->GetName()),
                                "Waveform Type", PrismSupport::UTL2DSPWaveformType(waveform->GetType()),
                                __FILE__, __LINE__);
                return false; // hard failure: no point going further
            }
  
            ChannelSetting setting;
            UTL_DSP_SINE_WAVEFORM const *const sineWaveform(dynamic_cast<UTL_DSP_SINE_WAVEFORM  const *const>(waveform));
            if (!validateSine(*(lastWf.first), ptHelper, sineWaveform, setting))
              return false;
  
            // store params
            // store to write on last setup per channel
            setting.range = promoteRange(setting.impedanceFactor, setting.range); // cache promoted range at DUT
            setting.isSequence = false;
            setting.isAwg = true;
            setting.waveformOrSequenceName = sineWaveform->GetName();
            int const resId(pinSRecWfSeq.first);
            wfSupport->setChannelSettings(resId, setting);
        }
        else { // validate sequence
            PinSRecSeqPair const &lastSeq(pinSRecWfSeq.second.sequences.front());
            utl_PinSRec const &pinSRec(*(lastSeq.first));
            UTL_DSP_SEQUENCE const *const sequence(lastSeq.second);
            SITE const site(pinSRec.GetSite());
            double const rangeSeq((sequence->GetIsRangeSetByUser()) ? static_cast<double const>(sequence->GetRange()[site]) : AWGPRISM_RANGE_UNSET);
            double amplitudeMax((AWGPRISM_RANGE_UNSET != rangeSeq) ? rangeSeq : AWGPRISM_RANGE_WF);
            double uniqueOffsetDc(AWGPRISM_RANGE_WF);
            ChannelSetting setting(rangeSeq);
  
            // Notes:
            //  - AddWavelet does not add wavelet with non existant wf and deleteWf errors if deleting wf added in wavelet, so no need to check for wf and wavelet validity
  
            // validate WaveletCount
            int const waveletMax(sequence->GetWaveletCount());
            if (waveletMax > AWGPRISM_WAVELET_MAX) {
                std::ostringstream stm;
                stm << UTL_PHX_BOARD_NAME_PRISM << ": Failed to execute DSP.Prepare() API. Wavelet Count of " << waveletMax << " for Pin: " << pinSRec.GetPinName() << " is out of range.";
                UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                                stm.str().c_str(),
                                pinSRec,
                                "Sequence Name", StringS(sequence->GetName()),
                                "Wavelet Count", IntS(waveletMax),
                                "Max", IntS(AWGPRISM_WAVELET_MAX),
                                __FILE__, __LINE__);
                return false;
            }
  
            // validate all wavelets in sequences
            for (int wdx(0); wdx < waveletMax; ++wdx) {
                UTL_DSP_WAVELET const *const wavelet(dynamic_cast<UTL_DSP_WAVELET const *>(sequence->GetWavelet(wdx)));
                // validate wavelet setup params
                DSPSequenceSetupStruct const &setup(const_cast<UTL_DSP_WAVELET *const>(wavelet)->GetSettings()); // workaround missing const version for GetSettings()
                // validate NotInPhase
                if (setup.NotInPhase[site] != true) {
                    std::ostringstream stm;
                    stm << UTL_PHX_BOARD_NAME_PRISM << ": Failed to execute DSP.Prepare() API. Wavelet setup parameter NotInPhase of " << setup.NotInPhase[site] << " for Pin: " << pinSRec.GetPinName() << " must be True.";
                    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                                    stm.str().c_str(),
                                    pinSRec,
                                    "Sequence Name", StringS(sequence->GetName()),
                                    "Wavelet Name", StringS(setup.WaveletName[site]),
                                    "NotInPhase", setup.NotInPhase[site],
                                    "Valid Value", BoolS(true),
                                    __FILE__, __LINE__);
                    return false;
                }
  
                // validate RepeatCount
                if (setup.RepeatCount[site] != 0) {
                    std::ostringstream stm;
                    stm << UTL_PHX_BOARD_NAME_PRISM << ": Failed to execute DSP.Prepare() API. Wavelet setup parameter RepeatCount of " << setup.RepeatCount[site] << " for Pin: " << pinSRec.GetPinName() << " must be 0.";
                    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                                    stm.str().c_str(),
                                    pinSRec,
                                    "Sequence Name", StringS(sequence->GetName()),
                                    "Wavelet Name", StringS(setup.WaveletName[site]),
                                    "RepeatCount", setup.RepeatCount[site],
                                    "Valid Value", UnsignedS(0),
                                    __FILE__, __LINE__);
                    return false;
                }
  
                // validate ExtraSamples
                if (setup.ExtraSamples[site] != 0) {
                    std::ostringstream stm;
                    stm << UTL_PHX_BOARD_NAME_PRISM << ": Failed to execute DSP.Prepare() API. Wavelet setup parameter ExtraSamples of " << setup.ExtraSamples[site] << " for Pin: " << pinSRec.GetPinName() << " must be 0.";
                    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                                    stm.str().c_str(),
                                    pinSRec,
                                    "Sequence Name", StringS(sequence->GetName()),
                                    "Wavelet Name", StringS(setup.WaveletName[site]),
                                    "ExtraSamples", setup.ExtraSamples[site],
                                    "Valid Value", UnsignedS(0),
                                    __FILE__, __LINE__);
                    return false;
                }
  
                // validate LoopCount
                if (setup.LoopCount[site] != 0) {
                    std::ostringstream stm;
                    stm << UTL_PHX_BOARD_NAME_PRISM << ": Failed to execute DSP.Prepare() API. Wavelet setup parameter LoopCount of " << setup.LoopCount[site] << " for Pin: " << pinSRec.GetPinName() << " must be 0.";
                    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                                    stm.str().c_str(),
                                    pinSRec,
                                    "Sequence Name", StringS(sequence->GetName()),
                                    "Wavelet Name", StringS(setup.WaveletName[site]),
                                    "LoopCount", setup.LoopCount[site],
                                    "Valid Value", UnsignedS(0),
                                    __FILE__, __LINE__);
                    return false;
                }
  
                // validate LoopToWavelet
                if (setup.LoopToWavelet[site] != "") {
                    std::ostringstream stm;
                    stm << UTL_PHX_BOARD_NAME_PRISM << ": Failed to execute DSP.Prepare() API. Wavelet setup parameter LoopToWavelet of " << setup.LoopToWavelet[site] << " for Pin: " << pinSRec.GetPinName() << " must be \"\".";
                    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                                    stm.str().c_str(),
                                    pinSRec,
                                    "Sequence Name", StringS(sequence->GetName()),
                                    "Wavelet Name", StringS(setup.WaveletName[site]),
                                    "LoopCount", setup.LoopToWavelet[site],
                                    "Valid Value", StringS(""),
                                    __FILE__, __LINE__);
                    return false;
                }
  
                // validate Flag
                if (setup.Flag[site] != DSP_SEQUENCER_FLAG_NONE) {
                    std::ostringstream stm;
                    stm << UTL_PHX_BOARD_NAME_PRISM << ": Failed to execute DSP.Prepare() API. Wavelet setup parameter Flag of " << setup.Flag[site] << " for Pin: " << pinSRec.GetPinName() << " must be DSP_SEQUENCER_FLAG_NONE.";
                    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                                    stm.str().c_str(),
                                    pinSRec,
                                    "Sequence Name", StringS(sequence->GetName()),
                                    "Wavelet Name", StringS(setup.WaveletName[site]),
                                    "Flag", setup.Flag[site],
                                    "Valid Value", DSPJumpModeS(DSP_SEQUENCER_FLAG_NONE),
                                    __FILE__, __LINE__);
                    return false;
                }
  
                // validate FlagValue
                if (setup.FlagValue[site] != false) {
                    std::ostringstream stm;
                    stm << UTL_PHX_BOARD_NAME_PRISM << ": Failed to execute DSP.Prepare() API. Wavelet setup parameter FlagValue of " << setup.FlagValue[site] << " for Pin: " << pinSRec.GetPinName() << " must be False.";
                    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                                    stm.str().c_str(),
                                    pinSRec,
                                    "Sequence Name", StringS(sequence->GetName()),
                                    "Wavelet Name", StringS(setup.WaveletName[site]),
                                    "FlagValue", setup.FlagValue[site],
                                    "Valid Value", BoolS(false),
                                    __FILE__, __LINE__);
                    return false;
                }
  
                // validate AllFlagsValue
                if (setup.AllFlagsValue[site] != 0) {
                    std::ostringstream stm;
                    stm << UTL_PHX_BOARD_NAME_PRISM << ": Failed to execute DSP.Prepare() API. Wavelet setup parameter AllFlagsValue of " << setup.AllFlagsValue[site] << " for Pin: " << pinSRec.GetPinName() << " must be 0.";
                    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                                    stm.str().c_str(),
                                    pinSRec,
                                    "Sequence Name", StringS(sequence->GetName()),
                                    "Wavelet Name", StringS(setup.WaveletName[site]),
                                    "AllFlagsValue", setup.AllFlagsValue[site],
                                    "Valid Value", UnsignedS(0),
                                    __FILE__, __LINE__);
                    return false;
                }
  
                // validate EnableMarkers
                if (setup.EnableMarkers[site] != false) {
                    std::ostringstream stm;
                    stm << UTL_PHX_BOARD_NAME_PRISM << ": Failed to execute DSP.Prepare() API. Wavelet setup parameter EnableMarkers of " << setup.EnableMarkers[site] << " for Pin: " << pinSRec.GetPinName() << " must be False.";
                    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                                    stm.str().c_str(),
                                    pinSRec,
                                    "Sequence Name", StringS(sequence->GetName()),
                                    "Wavelet Name", StringS(setup.WaveletName[site]),
                                    "EnableMarkers", setup.EnableMarkers[site],
                                    "Valid Value", BoolS(false),
                                    __FILE__, __LINE__);
                    return false;
                }
  
                // validate SingleShotMarkers
                if (setup.SingleShotMarkers[site] != false) {
                    std::ostringstream stm;
                    stm << UTL_PHX_BOARD_NAME_PRISM << ": Failed to execute DSP.Prepare() API. Wavelet setup parameter SingleShotMarkers of " << setup.SingleShotMarkers[site] << " for Pin: " << pinSRec.GetPinName() << " must be False.";
                    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                                    stm.str().c_str(),
                                    pinSRec,
                                    "Sequence Name", StringS(sequence->GetName()),
                                    "Wavelet Name", StringS(setup.WaveletName[site]),
                                    "SingleShotMarkers", setup.SingleShotMarkers[site],
                                    "Valid Value", BoolS(false),
                                    __FILE__, __LINE__);
                    return false;
                }
  
                // validate EnableJump
                if (setup.EnableJump[site] != false) {
                    std::ostringstream stm;
                    stm << UTL_PHX_BOARD_NAME_PRISM << ": Failed to execute DSP.Prepare() API. Wavelet setup parameter EnableJump of " << setup.EnableJump[site] << " for Pin: " << pinSRec.GetPinName() << " must be False.";
                    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                                    stm.str().c_str(),
                                    pinSRec,
                                    "Sequence Name", StringS(sequence->GetName()),
                                    "Wavelet Name", StringS(setup.WaveletName[site]),
                                    "EnableJump", setup.EnableJump[site],
                                    "Valid Value", BoolS(false),
                                    __FILE__, __LINE__);
                    return false;
                }
  
                // validate JumpMode
                if (setup.JumpMode[site] != DSP_JUMP_IMMEDIATE) {
                    std::ostringstream stm;
                    stm << UTL_PHX_BOARD_NAME_PRISM << ": Failed to execute DSP.Prepare() API. Wavelet setup parameter JumpMode of " << setup.JumpMode[site] << " for Pin: " << pinSRec.GetPinName() << " must be DSP_JUMP_IMMEDIATE.";
                    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                                    stm.str().c_str(),
                                    pinSRec,
                                    "Sequence Name", StringS(sequence->GetName()),
                                    "Wavelet Name", StringS(setup.WaveletName[site]),
                                    "JumpMode", setup.JumpMode[site],
                                    "Valid Value", DSPJumpModeS(DSP_JUMP_IMMEDIATE),
                                    __FILE__, __LINE__);
                    return false;
                }
  
                // validate EndTriggerType
                if (setup.EndTriggerType[site] != DSP_TRIGGER_NONE) {
                    std::ostringstream stm;
                    stm << UTL_PHX_BOARD_NAME_PRISM << ": Failed to execute DSP.Prepare() API. Wavelet setup parameter EndTriggerType of " << setup.EndTriggerType[site] << " for Pin: " << pinSRec.GetPinName() << " must be DSP_TRIGGER_NONE.";
                    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                                    stm.str().c_str(),
                                    pinSRec,
                                    "Sequence Name", StringS(sequence->GetName()),
                                    "Wavelet Name", StringS(setup.WaveletName[site]),
                                    "EndTriggerType", setup.EndTriggerType[site],
                                    "Valid Value", DSPTriggerTypeS(DSP_TRIGGER_NONE),
                                    __FILE__, __LINE__);
                    return false;
                }
  
                UTL_DSP_NULL_WAVEFORM  const *const nullWaveform(dynamic_cast<UTL_DSP_NULL_WAVEFORM  const *const>(wavelet->GetWaveform()));
  
                // validate waveform type
                if ((UTL_WAVEFORM_TYPE_SINE != (wavelet->GetWaveform())->GetType()) || nullWaveform) {
                    std::ostringstream stm;
                    stm << UTL_PHX_BOARD_NAME_PRISM << ": Failed to execute DSP.Prepare() API. Only Sine Waveform is supported.";
                    UTL_ReportError(UTL_ERR_INVALID_SETUP,
                                    stm.str().c_str(),
                                    *propMgr->GetCurrentPins(), NO_SITES,
                                    "Sequence Name", StringS(sequence->GetName()),
                                    "Waveform Name", StringS(wavelet->GetWaveform()->GetName()),
                                    "Waveform Type", PrismSupport::UTL2DSPWaveformType((wavelet->GetWaveform())->GetType()),
                                    __FILE__, __LINE__);
                    return false;
                }
  
                // DSP.Select(Sequence, Pins) ensures that seq selected pins = wf selected pins in list of wavelets
                setting.range = rangeSeq;
                UTL_DSP_SINE_WAVEFORM  const *const sineWaveform(dynamic_cast<UTL_DSP_SINE_WAVEFORM  const *const>(wavelet->GetWaveform()));
                if (!validateSine(pinSRec, ptHelper, sineWaveform, setting))
                    return false;
  
                // validate unique offsetDc
                if (uniqueOffsetDc == AWGPRISM_RANGE_WF)
                    uniqueOffsetDc = setting.offsetDc;
                else if (uniqueOffsetDc != setting.offsetDc) {
                    UTL_DSP_WAVELET const *const firstWavelet(dynamic_cast<UTL_DSP_WAVELET const *>(sequence->GetWavelet(0)));
                    UTL_DSP_SINE_WAVEFORM  const *const firstSine(dynamic_cast<UTL_DSP_SINE_WAVEFORM  const *const>(firstWavelet->GetWaveform()));
                    UTL_ErrorValueList errors;
                    errors.push_back(UTL_ErrorValueInfo("Sequence Name", StringS(sequence->GetName())));
                    errors.push_back(UTL_ErrorValueInfo("Waveform Name (1)", StringS(firstSine->GetName())));
                    errors.push_back(UTL_ErrorValueInfo("Offset (1)", FloatS(uniqueOffsetDc)));
                    errors.push_back(UTL_ErrorValueInfo("Waveform Name (2)", StringS(sineWaveform->GetName())));
                    errors.push_back(UTL_ErrorValueInfo("Offset (2)", FloatS(setting.offsetDc)));
                    std::ostringstream stm;
                    stm << UTL_PHX_BOARD_NAME_PRISM << ": Failed to execute DSP.Prepare() API. Sequence is required to run at same differential DC offset voltage on all Wavelets.";
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    stm.str().c_str(),
                                    site,
                                    errors,
                                    __FILE__, __LINE__);
                    return false; // hard failure: no point going further
                }
  
                if (AWGPRISM_RANGE_UNSET == rangeSeq && setting.range > amplitudeMax)
                    amplitudeMax = setting.range;
            }
  
            // store params
            // store to write on last setup per channel
            // impedance, Vdc and Vcm are fixed for a given pinsrec thus range can be user seq range or max(wf amplitude)
            setting.range = promoteRange(setting.impedanceFactor, amplitudeMax); // cache promoted range at DUT
            setting.isSequence = true;
            setting.isAwg = true;
            setting.waveformOrSequenceName = sequence->GetName();
            int const resId(pinSRecWfSeq.first);
            wfSupport->setChannelSettings(resId, setting);
        }

        // apply source calibration for amplitude
        int const resId(pinSRecWfSeq.first);
        ChannelSetting const &setting(wfSupport->getChannelSetting(resId)); // should never return NULL since it is updated in the Validate()
        double const amplitudeFactor(1.0 / setting.range); // adjust amplitude with current range
        DdsSettingList const &ddsSettings(setting.ddsSettings);
        int ddsSettingIdx(0);
        for (auto const &ddsSetting : ddsSettings) {
            double amplitudeHw(ddsSetting.amplitude * amplitudeFactor);
            if (!(awgDebugFlags & 0x1)) {
                bool seqEmpty(pinSRecWfSeq.second.sequences.empty());
                if (seqEmpty) {
                    utl_PinSRec const &wfPin = *(pinSRecWfSeq.second.waveforms.front().first);
                    amplitudeHw *= getAmplitudeCorrection(wfPin, ddsSetting.tone, convertRange(setting.range * setting.impedanceFactor));
                }
                else {
                    utl_PinSRec const &seqPin = *(pinSRecWfSeq.second.sequences.front().first);
                    amplitudeHw *= getAmplitudeCorrection(seqPin, ddsSetting.tone, convertRange(setting.range * setting.impedanceFactor));
                }
                if (amplitudeHw > AWGPRISM_AMPLITUDE_HW_MAX) {
                    wfSupport->updateChannelSettingsAmplitude(resId, ddsSettingIdx, AWGPRISM_AMPLITUDE_HW_MAX);
                    std::ostringstream stm;
                    stm << UTL_PHX_BOARD_NAME_PRISM << ": Failed to execute DSP.Prepare() API. Post-calibration limit violation detected for amplitude of " << amplitudeHw << " in DSP.DefineSineWaveform().";
                    UTL_ErrorValueList errors;
                    if (seqEmpty) {
                        StringS const &wfName(pinSRecWfSeq.second.waveforms.front().second->GetName());
                        errors.push_back(UTL_ErrorValueInfo("Waveform Name", wfName));
                    }
                    else {
                        StringS const &seqName(pinSRecWfSeq.second.sequences.front().second->GetName());
                        StringS const &wlName(pinSRecWfSeq.second.sequences.front().second->GetWavelet(ddsSettingIdx)->GetWaveform()->GetName());
                        errors.push_back(UTL_ErrorValueInfo("Sequence Name", seqName));
                        errors.push_back(UTL_ErrorValueInfo("Wavelet Name", wlName));
                    }
                    errors.push_back(UTL_ErrorValueInfo("User amplitude", FloatS(ddsSetting.amplitude)));
                    errors.push_back(UTL_ErrorValueInfo("Calibrated amplitude", FloatS(amplitudeHw)));
                    errors.push_back(UTL_ErrorValueInfo("Max allowed", FloatS(AWGPRISM_AMPLITUDE_HW_MAX)));
                    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, stm.str().c_str(),
                                    UTL_VOID, NO_SITES, errors, __FILE__, __LINE__);
                    return false;
                }
                if (awgDebugFlags & 0x2) {
                    std::cout << "Tone  = " << ddsSetting.tone << std::endl
                              << "Range = " << (setting.range * setting.impedanceFactor) << std::endl
                              << "Amplitude value before AC cal = " << (ddsSetting.amplitude * amplitudeFactor) << std::endl
                              << "Amplitude value after  AC cal = " << amplitudeHw << std::endl
                              << "******************************************" << std::endl;
                }
            }
            wfSupport->updateChannelSettingsAmplitude(resId, ddsSettingIdx, amplitudeHw);
            ++ddsSettingIdx;
        }
    }
    return true;
}

// usage of range: see comments below where it's used
bool AWGPRISM_PR_PREPARE::validateSine(utl_PinSRec const &pinSRec, PTConstraintHelper &ptHelper, UTL_DSP_SINE_WAVEFORM const *const sine, ChannelSetting &setting) const
{
    SITE const site(pinSRec.GetSite());
    int const inst(pinSRec.GetInstance());
    double const impedance(prImpedance->GetCache(inst));
    bool const isImpedanceHiZ(impedance <= 0.0 || impedance >= AWGPRISM_DUT_IMPEDANCE_MAX);
    double const impedanceRatio((isImpedanceHiZ) ? 1.0 : (impedance / (AWGPRISM_OUTPUT_IMPEDANCE + impedance)));
  
    // atomic validation
    // no points validation as it's N/A (noop)
    // no phase validation as any value is valid
    // no mutable sample rate thus no validation
    // no mutable filters (bandReject, lpf) thus no validation
  
    // validate decimation ratio
    if ((sine->GetDecimationRatio()) != UTL_VOID) {
        std::ostringstream stm;
        stm << UTL_PHX_BOARD_NAME_PRISM << ": Failed to execute DSP.Prepare() API. DSP.SetDecimationRatio(Waveform, Ratio) is not supported.";
        UTL_ReportError(UTL_ERR_UNSUPPORTED_API, stm.str().c_str());
        return false;
    }
  
    // validate interpolation ratio
    if ((sine->GetInterpolationRatio()) != UTL_VOID) {
        std::ostringstream stm;
        stm << UTL_PHX_BOARD_NAME_PRISM << ": Failed to execute DSP.Prepare() API. DSP.SetInterpolationRatio(Waveform, Ratio) is not supported.";
        UTL_ReportError(UTL_ERR_UNSUPPORTED_API, stm.str().c_str());
        return false;
    }
  
    // validate samples per point
    if ((sine->GetSamplesPerPoint()) != 1) {
        std::ostringstream stm;
        stm << UTL_PHX_BOARD_NAME_PRISM << ": Failed to execute DSP.Prepare() API. DSP.SetSamplesPerPoint(Waveform, Samples, Mode) is not supported.";
        UTL_ReportError(UTL_ERR_UNSUPPORTED_API, stm.str().c_str());
        return false;
    }
  
    // validate UTP Averaging
    if ((sine->GetUTPAverages()) != 1) {
        std::ostringstream stm;
        stm << UTL_PHX_BOARD_NAME_PRISM << ": Failed to execute DSP.Prepare() API. DSP.SetUTPAveraging(Waveform, Averages) is not supported.";
        UTL_ReportError(UTL_ERR_UNSUPPORTED_API, stm.str().c_str());
        return false;
    }
  
    // validate amplitude
    FloatS const &amplitude(sine->GetAmplitude()[site]); // amplitude at DUT
    // with validation of range against limits (same limits for range and amplitude) and amplitude against range, no need to validate amplitude against limits if ampl < 0 is allowed
    if (amplitude < AWGPRISM_AMPLITUDE_MIN || amplitude > AWGPRISM_AMPLITUDE_MAX) {
        StringS const &propName(propMgr->GetPropertyName(UTL_DSP_PR_AMPLITUDE));
        std::ostringstream stm;
        stm << UTL_PHX_BOARD_NAME_PRISM << ": Failed to execute DSP.Prepare() API. Limit violation detected for " << propName << " in DSP.DefineSineWaveform() of " << amplitude << " for one or more pins. First failing pins identified below.";
        UTL_ErrorValueList errors;
        errors.push_back(UTL_ErrorValueInfo("Pins", StringS(pinSRec.GetPinName())));
        errors.push_back(UTL_ErrorValueInfo("Waveform Name", StringS(sine->GetName())));
        errors.push_back(UTL_ErrorValueInfo(propName, amplitude));
        errors.push_back(UTL_ErrorValueInfo("Min", FloatS(AWGPRISM_AMPLITUDE_MIN)));
        errors.push_back(UTL_ErrorValueInfo("Max", FloatS(AWGPRISM_AMPLITUDE_MAX)));
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, stm.str().c_str(),
                        UTL_VOID, NO_SITES, errors, __FILE__, __LINE__);
        return false;
    }
  
    // validate dc offset
    FloatS const &offsetDc(sine->GetOffset()[site]); // dc offset at DUT
    double offsetDcMin(0.0), offsetDcMax(0.0);
    prOffsetDc->getConstraints(pinSRec, offsetDcMin, offsetDcMax); // min & max are impedance scaled
    if (offsetDc < offsetDcMin || offsetDc > offsetDcMax) {
        std::ostringstream stm;
        stm << UTL_PHX_BOARD_NAME_PRISM << ": Failed to execute DSP.Prepare() API. Limit violation detected for differential DC offset voltage value (Vdc) in DSP.DefineSineWaveform() of " << offsetDc << " with DUT Impedance: ";
        if (isImpedanceHiZ)
            stm << "HiZ";
        else
            stm << impedance;
        stm << " for one or more pins. First failing pins identified below.";
        UTL_ErrorValueList errors;
        errors.push_back(UTL_ErrorValueInfo("Pins", StringS(pinSRec.GetPinName())));
        errors.push_back(UTL_ErrorValueInfo("Waveform Name", StringS(sine->GetName())));
        errors.push_back(UTL_ErrorValueInfo(propMgr->GetPropertyName(UTL_DSP_PR_STATIC_DC), offsetDc));
        errors.push_back(UTL_ErrorValueInfo(prImpedance->GetName(), FloatS(impedance)));
        errors.push_back(UTL_ErrorValueInfo("Min (Impedance scaled)", FloatS(offsetDcMin)));
        errors.push_back(UTL_ErrorValueInfo("Max (Impedance scaled)", FloatS(offsetDcMax)));
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, stm.str().c_str(), 
                        UTL_VOID, NO_SITES, errors, __FILE__, __LINE__);
        return false;
    }
  
    // validate tone frequency
    FloatS const &tone(sine->GetFrequency()[site]);
    if (tone < AWGPRISM_TONE_FREQUENCY_MIN || tone > AWGPRISM_TONE_FREQUENCY_MAX) {
        StringS const &propName(propMgr->GetPropertyName(UTL_DSP_PR_FREQUENCY));
        std::ostringstream stm;
        stm << UTL_PHX_BOARD_NAME_PRISM << ": Failed to execute DSP.Prepare() API. Limit violation detected for " << propName << " in DSP.DefineSineWaveform() of " << tone << " for one or more pins. First failing pins identified below.";
        UTL_ErrorValueList errors;
        errors.push_back(UTL_ErrorValueInfo("Pins", StringS(pinSRec.GetPinName())));
        errors.push_back(UTL_ErrorValueInfo("Waveform Name", StringS(sine->GetName())));
        errors.push_back(UTL_ErrorValueInfo(propName, tone));
        errors.push_back(UTL_ErrorValueInfo("Min", FloatS(AWGPRISM_TONE_FREQUENCY_MIN)));
        errors.push_back(UTL_ErrorValueInfo("Max", FloatS(AWGPRISM_TONE_FREQUENCY_MAX)));
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, stm.str().c_str(),
                        UTL_VOID, NO_SITES, errors, __FILE__, __LINE__);
        return false;
    }
  
    // validate Range
    // range value input     -> processing    -> output
    //  AWGPRISM_RANGE_WF    -> find best fit -> wf  validation: best fit range from user provided wf range or amplitude of sine
    //  AWGPRISM_RANGE_UNSET -> find best fit -> seq validation: best fit range from amplitude of sine
    //  user set seq range   -> use as is     -> seq validation: best fit range from user set seq range
    // Warning do not use sine->GetRange() because it's the dc range unless it's user specified
    // Warning for seq validation, do not care about user set wf range
    FloatS range(setting.range);
    if (AWGPRISM_RANGE_WF == range) // wf validation
        range = (sine->GetIsRangeSetByUser()) ? sine->GetRange()[site] : amplitude;
    else if (AWGPRISM_RANGE_UNSET == range) // seq validation: no user defined sequence range: use amplitude
        range = amplitude;
    // else seq validation: use user defined sequence range
    double rangeMin(0.0), rangeMax(0.0);
    prRange->getConstraints(pinSRec, ptHelper, rangeMin, rangeMax); // min & max are impedance scaled and ptconstraint trimmed
  
    if (range < rangeMin || range > rangeMax) {
        StringS const &propName(propMgr->GetPropertyName(UTL_DSP_PR_RANGE));
        std::ostringstream stm;
        stm << UTL_PHX_BOARD_NAME_PRISM << ": Failed to execute DSP.Prepare() API. Limit violation detected for " << propName << " of " << range << " with DUT Impedance: ";
        if (isImpedanceHiZ)
            stm << "HiZ";
        else
            stm << impedance;
        stm << " for one or more pins. First failing pins identified below.";
        UTL_ErrorValueList errors;
        errors.push_back(UTL_ErrorValueInfo("Pins", StringS(pinSRec.GetPinName())));
        errors.push_back(UTL_ErrorValueInfo("Waveform Name", StringS(sine->GetName())));
        errors.push_back(UTL_ErrorValueInfo(propName, range));
        errors.push_back(UTL_ErrorValueInfo(prImpedance->GetName(), FloatS(impedance)));
        errors.push_back(UTL_ErrorValueInfo("Min (Impedance scaled)", FloatS(rangeMin)));
        errors.push_back(UTL_ErrorValueInfo("Max (Impedance scaled)", FloatS(rangeMax)));
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, stm.str().c_str(),
                        UTL_VOID, NO_SITES, errors, __FILE__, __LINE__);
        return false;
    }
  
    // validate amplitude <= range
    double const ampl(std::fabs(amplitude));
    if (ampl > std::fabs(range)) {
        StringS const &propNameRange(propMgr->GetPropertyName(UTL_DSP_PR_RANGE));
        StringS const &propNameAmplitude(propMgr->GetPropertyName(UTL_DSP_PR_AMPLITUDE));
        std::ostringstream stm;
        stm << UTL_PHX_BOARD_NAME_PRISM << ": Failed to execute DSP.Prepare() API. Limit violation detected for " << propNameAmplitude << " in DSP.DefineSineWaveform() of " << amplitude << " V against " << propNameRange << " in DSP.SetRange() of " << range << " for one or more pins. First failing pins identified below.";
        UTL_ErrorValueList errors;
        errors.push_back(UTL_ErrorValueInfo("Pins", StringS(pinSRec.GetPinName())));
        errors.push_back(UTL_ErrorValueInfo("Waveform Name", StringS(sine->GetName())));
        errors.push_back(UTL_ErrorValueInfo(propNameAmplitude, amplitude));
        errors.push_back(UTL_ErrorValueInfo(propNameRange, range));
        UTL_ReportError(UTL_ERR_INVALID_SETUP, stm.str().c_str(),
                        UTL_VOID, NO_SITES, errors, __FILE__, __LINE__);
        return false;
    }
  
    // validate user pin type constraint
    double const vdc((PrismSupport::isNpin(inst)) ? -offsetDc : offsetDc);
    double const vcm(prOffsetCm->GetCacheWithMode(inst));
    double const vneg(vcm + vdc - ampl);
    double const vpos(vcm + vdc + ampl);
    bool const isRising(vneg <= vpos);
    FloatS const vmin((isRising) ? vneg : vpos);
    FloatS const vmax((isRising) ? vpos : vneg);
    FloatS csmin, csmax;
    ptHelper.getPTConstraints(pinSRec, csmin, csmax);
    if (csmin != UTL_VOID) csmin *= impedanceRatio;
    if (csmax != UTL_VOID) csmax *= impedanceRatio;
    bool isCsminFail(csmin != UTL_VOID && vmin < csmin);
    bool isCsmaxFail(csmax != UTL_VOID && vmax > csmax);
  
    if (isCsminFail || isCsmaxFail) {
        UTL_ErrorValueList errors;
        errors.push_back(UTL_ErrorValueInfo(propMgr->GetPropertyName(UTL_DSP_PR_AMPLITUDE), amplitude));
        errors.push_back(UTL_ErrorValueInfo(propMgr->GetPropertyName(UTL_DSP_PR_DC_OFFSET), offsetDc));
        errors.push_back(UTL_ErrorValueInfo(propMgr->GetPropertyName(UTL_DSP_PR_OFFSET), FloatS(vcm)));
        if (!isImpedanceHiZ)
            errors.push_back(UTL_ErrorValueInfo("DUT Impedance", FloatS(impedance)));
        if (isCsminFail)
            errors.push_back(UTL_ErrorValueInfo("Output Voltage Min", vmin));
        if (isCsmaxFail)
            errors.push_back(UTL_ErrorValueInfo("Output Voltage Max", vmax));
        if (isCsminFail)
            errors.push_back(UTL_ErrorValueInfo("Pin Type Constraint Min (with this DUT Impedance)", csmin));
        if (isCsmaxFail)
            errors.push_back(UTL_ErrorValueInfo("Pin Type Constraint Max (with this DUT Impedance)", csmax));
        std::ostringstream stm;
        stm << UTL_PHX_BOARD_NAME_PRISM << ": Failed to execute DSP.Prepare() API. Output Voltage of "
            << vmin << ", " << vmax << " is out of user Pin Type Constraint range of ";
        if (isCsminFail)
            stm << csmin;
        if (isCsminFail && isCsmaxFail)
            stm << ", ";
        if (isCsmaxFail)
            stm << csmax;
        stm << " for Pin: " << pinSRec.GetPinName() << ".";
        UTL_ReportError(UTL_ERR_INVALID_SETUP,
                        stm.str().c_str(),
                        pinSRec,
                        errors,
                        __FILE__, __LINE__);
        return false;
    }
  
    // validate LoopCount
    UnsignedS const &loopCount(sine->GetLoopCount()[site]);
    if (loopCount != AWGPRISM_LOOP_COUNT_DEF) {
        StringS const &propName(propMgr->GetPropertyName(UTL_DSP_PR_LOOP_COUNT));
        std::ostringstream stm;
        stm << UTL_PHX_BOARD_NAME_PRISM << ": Failed to execute DSP.Prepare() API. Invalid value detected for " << propName << " in DSP.SetLoopCount() of " << loopCount << " for one or more pins. First failing pins identified below.";
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                        stm.str().c_str(),
                        pinSRec,
                        "Waveform Name", StringS(sine->GetName()),
                        propName, loopCount,
                        "Valid Value", AWGPRISM_LOOP_COUNT_DEF,
                        __FILE__, __LINE__);
        return false;
    }
  
    // no validation for other wf params (points, utpAvg, sampleRate, filters, decim, ...
  
    setting.range = std::fabs(range);
    setting.offsetDc = offsetDc;
    setting.offsetCm = prOffsetCm->GetCache(inst);
    setting.offsetMode = prOffsetMode->GetCache(inst);
    setting.impedance = impedance;
    setting.impedanceFactor = 1.0 / impedanceRatio;
    setting.ddsSettings.push_back({tone, sine->GetPhase()[site], amplitude});
    return true;
}

const double AWGPRISM_PR_PREPARE::getAmplitudeCorrection(const utl_PinSRec &pin, const double frequency, const unsigned range) const
{
    int const channel(pin.GetBoardChannel());
    if ((channel < 0) || (channel >= MAX_CHANNELS_PER_BOARD_AWGPRISM) || (range < 0) || (range >= 4) || (frequency < 0))
        return 1.0;
    double const coeff0(calCoefficientMap[channel][range][0]);
    double const coeff1(calCoefficientMap[channel][range][1]);
    double const coeff2(calCoefficientMap[channel][range][2]);
    double const coeff3(calCoefficientMap[channel][range][3]);
    double const freqMHz(frequency / 1e6);
    double const dbmCor = (frequency <= 10e3) ? coeff0 : (coeff0 + (coeff1 * freqMHz) + (coeff2 * pow(freqMHz, 2)) + (coeff3 * pow(freqMHz, 3)));
    return pow(10, (dbmCor / 20.0)); // convert from dbm to percentage in volts
}

// Warning: AWGPRISM_PR_PREPARE::Write depends on internals cached in Validate to improve test time performance
// If the option of skipping validation is provided to user, then this area needs to be reworked.
void AWGPRISM_PR_PREPARE::Write(utl_IPinML const &pins, int const &)
{
    Region_Timer rt("AWGPRISM_PR_PREPARE::Write", __FILE__, __LINE__, 0);
  
    // stop awg sequencer if it's running
    prStop->Write(pins, UTL_GENERIC_STRUCT());
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Resource const &rsrc(pins.GetFilteredTesterBusResource());
    { // wait dds to stop before switching range
        Phoenix::CpiStatusPooler statusSeq(hwc, statusSeqBusy);
        Core::Resource const &segRsrcTimedOut(statusSeq.waitAndCheckTimeout(rsrc)); // segRsrcTimedOut has same lifetime as status
        if (segRsrcTimedOut.any()) {
            std::ostringstream msg;
            msg << "Timeout waiting for source to stop for resources " << segRsrcTimedOut;
            UTL_ReportError(UTL_ERR_INTERNAL, msg.str().c_str(), *propMgr->GetCurrentPins(), NO_SITES,
                            "Property", GetName(), __FILE__, __LINE__);
            return;
        }
    }
  
    utl_IPinMLIter pinItr;
    Core::Register &reg(hwc.getRegister());
    Phoenix::CpiStatusPooler status(hwc, statusVoffsetDacBusyAndConnectBusy);
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        utl_PinSRec const &pinSRec(*pinItr);
        int const inst(pinSRec.GetInstance());
        Core::ResourceItem const &rItem(pinSRec.GetTesterBusResourceItem());
        reg.setResource(rItem);
  
        int const resId(PrismConfigSupport::getChannelFirstRsrcItem(rItem).getRsrcNum());
        ChannelSetting const &setting(wfSupport->getChannelSetting(resId)); // should never return NULL since it is updated in the Validate()
        if (wfSupport->isChannelPrepared(resId))
            continue; // only prepare once per channel (updateChannelSettingsPrepared happens at the end of the loop)

        // * setting.impedanceFactor to convert from atDUT to atDAC
        // range
        reg.write(SRC_REL, SRC_REL_RNG_SEL_WE | ((convertRange(setting.range * setting.impedanceFactor) << SRC_REL_RNG_SEL_OFFSET) & SRC_REL_RNG_SEL));

        // offsetDc / offsetCm
        double const prevVdcValue = prOffsetDcWithImp->GetCache(inst);
        double const finalVdcValue(setting.offsetDc * setting.impedanceFactor);
        double const prevVcmValue = prOffsetCmWithImp->GetCache(inst);
        double const finalVcmValue(setting.offsetCm * setting.impedanceFactor);
        AWGPRISM_PR_STATIC_DC::RampToDesiredVoltage(rItem, reg, prevVdcValue, finalVdcValue); // writes to VOS DAC register
        AWGPRISM_PR_VCM_OFFSET::RampToDesiredVoltage(rItem, reg, prevVcmValue, finalVcmValue); // writes to VCM DAC register
        prOffsetDcWithImp->SetCache(inst, finalVdcValue);
        prOffsetCmWithImp->SetCache(inst, finalVcmValue);

        // append status poller for CM and DC offset and SRC_REL
        status.append(reg, usTimeoutMaxBusy);
  
        // apply dds settings
        // auto-increment
        reg.write(SRC_TONE_SEQ_P, SRC_TONE_SEQ_P_ADDR_RESET);
        DdsSettingList const &ddsSettings(setting.ddsSettings);
        int const ddsSettingsSize(ddsSettings.size());
        // dmaWrite() has smartness for reg wr vs dma wr optimization
        int const seqDataSize(2 * ddsSettingsSize);
        int seqDatal[seqDataSize];
        int *seqdatalPtr(seqDatal);
        int ddsSettingIdx(0);
        for (auto const &ddsSetting : ddsSettings) {
            *seqdatalPtr =   (PrismSupport::convertDouble2Int(ddsSetting.tone,  SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_FTW]) << SRC_TONE_SEQ_DATA_FTW_OFFSET) & SRC_TONE_SEQ_DATA_FTW_MASK;
            ++seqdatalPtr;
            *seqdatalPtr = (((PrismSupport::convertDouble2Int(ddsSetting.amplitudeHw, SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_ASF]) << SRC_TONE_SEQ_DATA_ASF_OFFSET) & SRC_TONE_SEQ_DATA_ASF_MASK) |
                            ((PrismSupport::convertDouble2Int(ddsSetting.phase, SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_POW]) << SRC_TONE_SEQ_DATA_POW_OFFSET) & SRC_TONE_SEQ_DATA_POW_MASK));
            ++seqdatalPtr;
            ++ddsSettingIdx;
        }
        Cosmos::ConstArrayOfInt seqdata(seqDatal, seqDataSize, false);
        reg.dmaWrite(SRC_TONE_SEQ, seqdata);
  
        reg.write(SRC_TONE_SEQ_CTRL, (SRC_TONE_SEQ_CTRL_NUM_STEPS_WE | ((ddsSettingsSize << SRC_TONE_SEQ_CTRL_NUM_STEPS_OFFSET) & SRC_TONE_SEQ_CTRL_NUM_STEPS) |
                                      SRC_TONE_SEQ_CTRL_STRT_ADDR_WE | ((SRC_TONE_SEQ_CTRL_STRT_ADDR_RESET << SRC_TONE_SEQ_CTRL_STRT_ADDR_OFFSET) & SRC_TONE_SEQ_CTRL_STRT_ADDR)));
  
        wfSupport->updateChannelSettingsPrepared(resId, true);
    }
  
    // update caches and status even on redundant pinSRec not used for final setup
    // Iterate through selected waveforms
    UTL_CONST_WAVEFORM_ITERATOR wItr;
    // no need to check for nil mgr since already used in generic driver
    UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM *>(waveformMgr->GetFirstSelectedWaveform(wItr)));
    while (waveform) {
        // update only waveforms with AWGPRISM pins
        // get pins, filtered by hardware type AWGPRISM
        utl_IPinML wpins(UTL_GetInternalPinML(waveform->GetSelectedPins()));
        wpins.DisableInvalidPins();
        wpins.SetFilter(utl_HWAttr(AWGPRISM_DRIVER::GetHardwareType()));
        for (pinItr = wpins.Begin(); !pinItr.End(); ++pinItr) {
            utl_PinSRec const &pinSRec(*pinItr);
            int const inst(pinSRec.GetInstance());
            int const resId(PrismConfigSupport::getChannelFirstRsrcItem(pinSRec.GetTesterBusResourceItem()).getRsrcNum());
            ChannelSetting const &setting(wfSupport->getChannelSetting(resId));
            double const range(setting.range);
            double const offsetDc(setting.offsetDc);
            prRange->SetCache(inst, range);
            prOffsetDc->SetCache(inst, offsetDc);
  
            // set waveform as prepared
            waveform->SetStatus(pinSRec.GetPgid(), pinSRec.GetSite(), UTL_WAVEFORM_STATUS_PREPARED);
        }
        // Next waveform
        waveform = dynamic_cast<UTL_DSP_WAVEFORM *>(waveformMgr->GetNextSelectedWaveform(wItr));
    }
  
    // Iterate through selected sequences
    UTL_CONST_SEQUENCE_ITERATOR sItr;
    UTL_DSP_SEQUENCE *sequence(dynamic_cast<UTL_DSP_SEQUENCE *>(waveformMgr->GetFirstSelectedSequence(sItr)));
    while (sequence) {
        // validate only sequences with AWGPRISM pins
        // get pins, filtered by hardware type AWGPRISM
        utl_IPinML wpins(UTL_GetInternalPinML(sequence->GetSelectedPins()));
        wpins.DisableInvalidPins();
        wpins.SetFilter(utl_HWAttr(AWGPRISM_DRIVER::GetHardwareType()));
        for (pinItr = wpins.Begin(); !pinItr.End(); ++pinItr) {
            utl_PinSRec const &pinSRec(*pinItr);
            int const inst(pinSRec.GetInstance());
            int const resId(PrismConfigSupport::getChannelFirstRsrcItem(pinSRec.GetTesterBusResourceItem()).getRsrcNum());
            ChannelSetting const &setting(wfSupport->getChannelSetting(resId));
            double const range(setting.range);
            double const offsetDc(setting.offsetDc);
            prRange->SetCache(inst, range);
            prOffsetDc->SetCache(inst, offsetDc);
  
            // set sequence as prepared
            sequence->SetStatus(pinSRec.GetPgid(), pinSRec.GetSite(), UTL_WAVEFORM_STATUS_PREPARED);
        }
        // Next sequence
        sequence = dynamic_cast<UTL_DSP_SEQUENCE *>(waveformMgr->GetNextSelectedSequence(sItr));
    }
}

double AWGPRISM_PR_PREPARE::promoteRange(double impedanceFactor, double range) const
{
    range *= impedanceFactor; // hw range at DAC
    range = ((range <= AWGPRISM_RANGE_0p1V) ? AWGPRISM_RANGE_0p1V :
             (range <= AWGPRISM_RANGE_0p5V) ? AWGPRISM_RANGE_0p5V : AWGPRISM_RANGE_1V); // promoted range at DAC
    return range / impedanceFactor; // promoted range at DUT
}

unsigned AWGPRISM_PR_PREPARE::convertRange(double range) const
{
    return ((range <= AWGPRISM_RANGE_0p1V) ? SRC_REL_RNG_SEL_0p1V :
            (range <= AWGPRISM_RANGE_0p5V) ? SRC_REL_RNG_SEL_0p5V : SRC_REL_RNG_SEL_1V);
}

bool AWGPRISM_PR_START::Validate(utl_IPinML const &pins, int const &value) const
{
    Region_Timer rt("AWGPRISM_PR_START::Validate", __FILE__, __LINE__, 0);
    if (UTL_DRIVER_MANAGER::IsExtendedValidation()) {
        utl_IPinMLIter pinItr;
        PrismWaveformSupport *wfSupport = PrismWaveformSupport::getAwgInstance();
  
        for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
            utl_PinSRec const &pinSRec(*pinItr);
            int const inst(pinSRec.GetInstance());
            int const resId(PrismConfigSupport::getChannelFirstRsrcItem(pinSRec.GetTesterBusResourceItem()).getRsrcNum());
  
            ChannelSetting const &setting(wfSupport->getChannelSetting(resId));
            if (!wfSupport->isChannelPrepared(resId)) {
                std::ostringstream stm;
                stm << UTL_PHX_BOARD_NAME_PRISM << ": Warning in DSP.Start() API. ";
                stm << "Pin " << pinSRec.GetPinName() << " has not been prepared.";
                UTL_ReportExtValidationWarning(stm.str().c_str());
                continue;
            }
            double const impedance(setting.impedance);
            double const offsetCm(setting.offsetCm);
            double const offsetDc(setting.offsetDc);
            DSPOffsetModeS const offsetMode(setting.offsetMode);
  
            if (impedance != prImpedance->GetCache(inst)) {
                std::ostringstream stm;
                stm << UTL_PHX_BOARD_NAME_PRISM << ": Warning in DSP.Start() API. ";
                stm << "DUT Impedance has changed since last DSP.Prepare().\nPrepared DUT Impedance value: "
                    << impedance << "\nNew DUT Impedance value (not taken into effect): " << prImpedance->GetCache(inst);
                UTL_ReportExtValidationWarning(stm.str().c_str());
            }
            if (offsetCm != prOffsetCm->GetCacheWithMode(inst)) {
                std::ostringstream stm;
                stm << UTL_PHX_BOARD_NAME_PRISM << ": Warning in DSP.Start() API. ";
                stm << "Common Mode Offset has changed since last DSP.Prepare().\nPrepared Common Mode Offset value: "
                    << offsetCm << "\nNew Common Mode Offset value (not taken into effect): " << prOffsetCm->GetCacheWithMode(inst);
                UTL_ReportExtValidationWarning(stm.str().c_str());
            }
            if (offsetDc != prOffsetDc->GetCache(inst)) {
                std::ostringstream stm;
                stm << UTL_PHX_BOARD_NAME_PRISM << ": Warning in DSP.Start() API. ";
                stm << "DC Offset has changed since last DSP.Prepare().\nPrepared DC Offset value: "
                    << offsetDc << "\nNew DC Offset value (not taken into effect): " << prOffsetDc->GetCache(inst);
                UTL_ReportExtValidationWarning(stm.str().c_str());
            }
            if (offsetMode != prOffsetMode->GetCache(inst)) {
                std::ostringstream stm;
                stm << UTL_PHX_BOARD_NAME_PRISM << ": Warning in DSP.Start() API. ";
                stm << "Offset Mode has changed since last DSP.Prepare().\nPrepared Offset Mode: "
                    << offsetMode.GetText() << "\nNew Offset Mode (not taken into effect): " << (DSPOffsetModeS)(prOffsetMode->GetCache(inst));
                UTL_ReportExtValidationWarning(stm.str().c_str());
            }
        }
    }
    return true;
}

void AWGPRISM_PR_START::Write(utl_IPinML const &pins, int const &)
{
    Region_Timer rt("AWGPRISM_PR_START::Write", __FILE__, __LINE__, 0);
  
    // no pin type constraint protection if switch vmc gnd/int with old high old vcm
    // no pin type constraint protection if ext vcm
  
    // WaitForSystem() called in generic layer already
    // no value thus always broadcast write
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    Phoenix::CpiStatusPooler status(hwc, statusSeqBusy, usTagDelay);
    Core::Resource const &rsrc(pins.GetFilteredTesterBusResource());
    for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
        reg.setResource(*sItr);
        // arm awg
        reg.write(SRC_CSR, SRC_CSR_TONE_EN_WE | SRC_CSR_TONE_EN | SRC_CSR_ARM_WE); // enable & disarm
        reg.write(SRC_CSR, SRC_CSR_ARM_WE | SRC_CSR_ARM); // arm
        status.append(reg, usTimeoutMaxSeqBusy);
    }

    // wait settling (status poller)
    Core::Resource const &segRsrcTimedOut(status.waitAndCheckTimeout(rsrc)); // segRsrcTimedOut has same lifetime as status
    if (segRsrcTimedOut.any()) {
        std::ostringstream msg;
        msg << "Timeout waiting for source sequencer control for resources " << segRsrcTimedOut;
        UTL_ReportError(UTL_ERR_INTERNAL, msg.str().c_str(), *propMgr->GetCurrentPins(), NO_SITES,
                        "Property", GetName(), __FILE__, __LINE__);
        return;
    }
    // enable clocks : none
    // arm triggers : none

    // start awg (if cpu, fpga immediately sends out start trigger)
    utl_IPinMLIter pinItr;
    // Only start once per channel since SRC_CSR is per-channel and start trigger clears ARM for the whole channel
    std::map<int, bool> startedChannels;
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        utl_PinSRec const &pinSRec(*pinItr);
        int const resId(PrismConfigSupport::getChannelFirstRsrcItem(pinSRec.GetTesterBusResourceItem()).getRsrcNum());
        std::map<int, bool>::iterator mapItr(startedChannels.find(resId));
        if (mapItr == startedChannels.end()) {
            if (prTriggerStatusStart->GetCache(pinSRec.GetInstance()) == CONNECT_OFF) { 
                reg.setResource(pinSRec.GetTesterBusResourceItem());
                // Start via CPU trigger. Note: no next trigger
                reg.write(SRC_CSR, SRC_CSR_SW_STRT_TRIG);
            }
            startedChannels.insert(std::pair<int, bool>(resId, true));
        }
    }
}

void AWGPRISM_PR_STOP::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
    Region_Timer rt("AWGPRISM_PR_STOP::Write", __FILE__, __LINE__, 0);
  
    // no value thus always broadcast write
  
    // stop awg
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    Phoenix::CpiStatusPooler status(hwc, statusSeqBusy);
    for (AwgChannelGroupIter ctr(pins.GetFilteredTesterBusResource()); !ctr.atEnd(); ++ctr) {
        Core::ResourceItem const &rItem(ctr.getFirstResourceItem());
        reg.setResource(rItem);
        reg.write(SRC_CSR, SRC_CSR_TONE_EN_WE | SRC_CSR_ARM_WE); // disable & disarm
        status.append(reg, usTimeoutMaxBusy);
    }
  
    // disable clocks : none
    // disable next triggers : none
    // if SetStaticDCOutputOnStop is supported, force DC
}

void AWGPRISM_PR_WAIT::Read(utl_IPinML const &pins, BoolM1D &value)
{
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    double timeout(prTimeout->GetCache());
    if (!timeout)
        timeout = PRISM_TIMEOUT_MAX; // protect against hang: timeout of 0 = maxtimeout
    int const usTimeout(static_cast<int>(timeout * 1.0e6 + 0.5));
  
    if (UTL_DataSeqManager::getInstance().IsSeqRecording()) {
        if (timeout > 0.5) { // maximum timeout allowed in data sequencer is 0.5sec
            std::ostringstream s;
            s << UTL_PHX_BOARD_NAME_PRISM << ": Invalid timeout value of " << Cosmos::SecondsValue(timeout) << " detected during the data sequencer recording." << std::endl
              << "Valid maximum timeout for DSP.SetTimeout() is 0.5 seconds for the data sequencer." << std::endl;
            UTL_ReportError (UTL_ERR_INVALID_SETUP, s.str().c_str(), UTL_VOID, NO_SITES, "Pin", *propMgr->GetCurrentPins(), __FILE__, __LINE__);
            return;
        }
    }
  
    Phoenix::CpiStatusPooler status(hwc, statusSrcBusy);
    Core::Resource const &segRsrcTimedOut(status.appendWaitAndCheckTimeout(pins.GetFilteredTesterBusResource(), usTimeout)); // lifetime of status
    bool const isTimedout(segRsrcTimedOut.any());
    Core::Register &reg(hwc.getRegister());
    utl_IPinMLIter pinItr;
    utl_IRWBoolM1DIter valItr(value, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        if (!isTimedout)
            *valItr = false;
        else {
            reg.setResource(pinItr->GetTesterBusResourceItem());
            *valItr = reg.read(SRC_CSR) & SRC_CSR_SEQ_BUSY;
        }
    }
}

void AWGPRISM_PR_OVERRANGE_FLAG::Read(utl_IPinML const &pins, BoolM1D &value)
{
    Core::Register& reg = Core::HWContext::getCurrentThreadHWContext().getRegister();
    utl_IPinMLIter pinItr;
    utl_IRWBoolM1DIter itr(value, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        reg.setResource(pinItr->GetTesterBusResourceItem());
        const unsigned int CALCSRreg = reg.read(CAL_CSR);
        const unsigned int SRCCSRreg = reg.read(SRC_CSR);
        const bool isVosOverrange = (CALCSRreg & CAL_CSR_SRC_VOS_DAC_COR_UNF_OVF);
        const bool isVcmOverrange = (CALCSRreg & CAL_CSR_SRC_VCM_DAC_COR_UNF_OVF);
        const bool isFreqOverrange = (SRCCSRreg & SRC_CSR_DDS_FREQ_OVR);
        const bool isAsfOverrange = (SRCCSRreg & SRC_CSR_DDS_ASF_CAL_UNF_OVF);
        *itr = (isVosOverrange || isVcmOverrange || isFreqOverrange || isAsfOverrange);
        // DO NOT clear the overrange bits here
    }
}

void AWGPRISM_PR_STATUS::Read(const utl_IPinML& pins, StringM1D& statusVal)
{
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    utl_IPinMLIter pinItr;
    utl_IRWStringM1DIter valItr(statusVal, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        reg.setResource(pinItr->GetTesterBusResourceItem());
        const unsigned int SRCCSRreg = reg.read(SRC_CSR);
        const unsigned int stepNum = (reg.read(SRC_TONE_SEQ_CTRL) & SRC_TONE_SEQ_CTRL_STEP_NUM_IN_SEQ) >> SRC_TONE_SEQ_CTRL_STEP_NUM_IN_SEQ_OFFSET;
        const unsigned int runState = (SRCCSRreg & SRC_CSR_RUN_ST) >> SRC_CSR_RUN_ST_OFFSET;
        *valItr =  ((runState == 0x8) && (stepNum == 0x0)) ? "ARMED" : ((SRCCSRreg & SRC_CSR_TONE_EN) ? "RUNNING" : "IDLE");
    }
}
