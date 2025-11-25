#pragma once
/*************************************************************************\
* (c) Copyright 2018-2018, Xcerra Corporation                             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Xcerra.  Unless otherwise agreed to in       *
*   writing by Xcerra, you have no license to use or exploit this         *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Xcerra.                 *
*   All Rights Reserved.                                                  *
\*************************************************************************/
// ************************************************************************
// pdAddonSupport.h
// Pixel Addon support classes/methods
// ************************************************************************
#include <vector>
#include "Unison.h"

#include "testerbus/resource/Resource.h"
#include "dev/UTLDriverManager.h"                               // for UTL_DRIVER_MANAGER 
#include "testerbus/resource/SitelessHwResource.h"
#include "dev/Plugin.h"

using namespace LTXC;
using namespace LTXC::RunTime;

//-------------------------------------------------------------------------------------------
//                    PDPatternAllocator Class based on UTL_PatternAllocator
//-------------------------------------------------------------------------------------------
namespace LTXC {
    // The event driver class is derived from Plugin, and is separate from the
    // PixelAddon class, so we do not have to expose the Plugin manager class to users
    // or 3pdi developers.
    class PixelPlugin : public LTXC::RunTime::Plugin {
    public:
        PixelPlugin() : LTXC::RunTime::Plugin("pdadd") {}
        virtual void ProcessEvent(LTXC::RunTime::PluginEvent event);
    }; 
}



namespace PixelAddon { 
    double const PD_VRANGE_10V = 10.0;
    double const PD_VRANGE_20V = 20.0;

    extern int PD2HWType;
    extern int PD1HWType;
 
    static const Core::SitelessHwResource &GetAllPixelResources()
    {
        static bool buildResource = true;
        static LTXC::Core::SitelessHwResource allPixelResource;
        if (buildResource == true) {
            buildResource = false;
            allPixelResource |= LTXC::Core::Resource("PD1");
            allPixelResource |= LTXC::Core::Resource("PD2");
        }
        return (allPixelResource);
    }    
    
    static utl_HWAttr &GetPixelHWAttrFilter()
    {
        static utl_HWAttr pixelFilter;
        if (pixelFilter.GetNumHWTypes() == 0) {
            UTL_DRIVER_MANAGER* DriverMan = UTL_DRIVER_MANAGER::GetDriverManager();
            PD1HWType = DriverMan->GetHardwareType("PD1");
            PD2HWType = DriverMan->GetHardwareType("PD2");
            //std::cout << "PD1HWType = " << PD1HWType << " PD2HWType = " << PD2HWType << std::endl;
            if (PD1HWType != -1)  
                pixelFilter.Add(PD1HWType);
            if (PD2HWType != -1)  
                pixelFilter.Add(PD2HWType); 
            pixelFilter.DisableInvalidPins();
        }
        //std::cout << "pixelFilter = " <<  pixelFilter << std::endl; 
        return pixelFilter;
    }
    class PdAddSupport
    {
    public:
        PdAddSupport();
        bool ValidateLevels(const utl_IPinML& pins, 
                            const FloatM& VolLevel, 
                            const FloatM& VohLevel, 
                            FloatM1D& vMeasureRange, 
                            const std::string& VolLevelStr, 
                            const std::string& VohLevelStr,
                            FloatM1D& Vol,
                            FloatM1D& Voh
                            ) const;


        FloatM1D ValidateLevel(const utl_IPinML& pins, const FloatM& Level, FloatM1D& vMeasureRange, const std::string& levelStr) const;
        void ReadVoh(const utl_IPinML& pins, FloatM1D& value, const FloatM1D& range);
        void WriteVoh(const utl_IPinML& pins, const FloatM1D& value);
        void ReadVol(const utl_IPinML& pins, FloatM1D& value, const FloatM1D& range);
        void WriteVol(const utl_IPinML& pins, const FloatM1D& value);
        void WriteVolVoh(const utl_IPinML& pins, const FloatM1D& VolValue, const FloatM1D& VohValue);

        bool AllocatePattern(const StringS& PatternName, const utl_IPinML& Pins, const IntS& Size);
        void DeallocatePattern(const StringS& PatternName);
        void LoadPattern(const StringS& PatternName, const utl_IPinML& Pins, const UnsignedS2D& PatternData);
        void EnablePattern(const StringS& PatternName, const utl_IPinML& Pins);
        TMResultM GetPatternResult();
        void ReadDatalogStates(const utl_IPinML& Pins, UnsignedM& Offset, UnsignedM1D &States);
        void ReadDatalogString(const utl_IPinML& Pins, UnsignedM& Offset, StringM& Datalog);
        void ReadFailCounter(const utl_IPinML& Pins, UnsignedM1D& value);
        UnsignedM ReadExecCount(const utl_IPinML& Pins);   
        
        void InitCache();
        void Cleanup();
        void DebugDump(FILE *fp, int indent, const StringS &patName); 
    private:
        static std::map<std::pair<int /* slot */, int /* channel */>, int /* volVal */> PixelVolCache;
        static std::map<std::pair<int /* slot */, int /* channel */>, int /* vohval */> PixelVohCache;
    };  
} // namespace  
