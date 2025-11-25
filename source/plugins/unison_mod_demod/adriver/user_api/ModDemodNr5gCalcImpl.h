#pragma once
#include <cmath>
#include <algorithm>

#include "UTL_ModDemodNr5gCalc.h"
#include "ModDemodBaseCalcImpl.h"

#include "UTL_ModDemodSpectrumCalc.h"
#include "BufferedData.h"

#include "Nr5gExec.h" //TO CHECK IF WE NEED THIS ->  similar to the WLAN way
#include "CalcManager.h" // TO CHECK IF NEEDED here
#include "NR5GDemodDsp.h"

namespace UTL {
    namespace APPS {
    
    
    struct Nr5gChannelSettings
    {
            FloatS utra_1_offset;
            FloatS utra_1_bandwidth;
            FloatS utra_2_offset;
            FloatS utra_2_bandwidth;
            FloatS eutraOffset;
            FloatS eutraBandwidth;
            FloatS centerBandwidth;
    };
    
    class Nr5gCalc::Nr5gCalcImpl : public BaseCalc::Impl
    {
        public:
        Nr5gCalcImpl(const StringS &CalcName, const PinM &MeasurePin);
        
        
        virtual ~Nr5gCalcImpl(){};
        
        void Prepare() override;
        
        
        virtual StringS1D GetCalcNames() override;
        
        void CheckAclrParameters();
        
        auto setup() -> Nr5gExec*
        {  return static_cast<Nr5gExec*>(BaseCalc::Impl::setup()); };
        
        auto setup() const -> Nr5gExec const*
        {  return static_cast<Nr5gExec const*>(BaseCalc::Impl::setup()); };
        
        // ========================================================================================
        //                 Spectrum related objects and calculations 
        // ========================================================================================
        
        bool SetAclr();
        
        Nr5gChannelSettings GetAclrSettings() const;
        
        // =========================================================================================
        //                          For precompute of the reference
        // =========================================================================================
        // Precomputes the fft of the reference and saves it in a buffer
        // this should be called only after Nr5G Exec has been created and initialized. We need the data from the Nr5gExec
        NR5G_PRECOMPUTE_STATUS PrecomputeDemodData(const NR5GWaveformData &waveform, const BoolS forceReload); 
        
        SpectrumCalc m_specCalc;
               
 
  
        
    }; 
    
} // APPS
} // UTL