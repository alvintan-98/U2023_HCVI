#pragma once

#include "UTL_ModDemodLteCalc.h"
#include "ModDemodBaseCalcImpl.h"

#include "UTL_ModDemodSpectrumCalc.h"
#include "BufferedData.h"

#include "LteExec.h" //TO CHECK IF WE NEED THIS ->  similar to the WLAN way
#include "CalcManager.h" // TO CHECK IF NEEDED here
#include "LtemDemodDsp.h"

namespace UTL {
    namespace APPS {
    
    
    struct LteChannelSettings
    {
        FloatS utra_1_offset;
        FloatS utra_1_bandwidth;
        FloatS utra_2_offset;
        FloatS utra_2_bandwidth;
        FloatS eutraOffset;
        FloatS eutraBandwidth;
        FloatS centerBandwidth;          
    };
    
    class LteCalc::LteCalcImpl : public BaseCalc::Impl
    {
        public:
        LteCalcImpl(const StringS &CalcName, const PinM &MeasurePin);
        
        
        virtual ~LteCalcImpl(){};
        
        void Prepare() override; 
        
        
        virtual StringS1D GetCalcNames() override;
        
        void CheckAclrParameters();
        
        auto setup() -> LteExec*
        {  return static_cast<LteExec*>(BaseCalc::Impl::setup()); };
        
        auto setup() const -> LteExec const*
        {  return static_cast<LteExec const*>(BaseCalc::Impl::setup()); };
        
        // ========================================================================================
        //                 Spectrum related objects and calculations 
        // ========================================================================================
        
        bool SetAclr();
        
        LteChannelSettings GetAclrSettings() const;
        
        SpectrumCalc m_specCalc;
    }; 
    
} // APPS
} // UTL