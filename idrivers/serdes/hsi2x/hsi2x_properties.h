#pragma once
#include "UnisonDriver.h"
#include "primitives.h"
#include "EV_String.hxx"
#include "support_lib/helios_sv3/helios.h"
#include "support_lib/helios_sv3/helperMethods.h"
//#include "dev/UTLDriverSupport.h"
//#include <utility>
// For registers.
#include "config/phx_hsi1x/SV3D_RegDefinition.h"
#include "hsi2x_driver.h"

#include <dev/UTL_LevelsSupport.h>
namespace LTXC {
    extern UTL_PROPERTY_MANAGER *propMgr;
    namespace PHX_HSI2X {
        const double UTL_HELIOS_VSWING_HALF_MAX(LTXC::Helios::UTL_HELIOS_VSWING_MAX/2.0);

        // Field Id for Instrument mode selection (used with AddInstrumentMode and GetInstrumentRow).
        constexpr const int XPinModeFieldId = 1;

        enum HSI_JITTER_CONTROL {
            HSI_JIT_CTL_NONE,  // No Jitter (same as OFF)
            HSI_JIT_CTL_DJ,    // Deterministic Jitter ON
            HSI_JIT_CTL_RJ,    // Random Jitter ON
            HSI_JIT_CTL_DJRJ,  // Random and Deterministic Jitter ON
        
        };
        typedef EnumS<HSI_JITTER_CONTROL>   HSIJitterControlS;
        typedef EnumM<HSI_JITTER_CONTROL>   HSIJitterControlM;
        typedef EnumM1D<HSI_JITTER_CONTROL> HSIJitterControlM1D;
        
        
        class HSI2x_Connect : public UTL_PROPERTY_STRUCT_PINML {
        public:
            HSI2x_Connect();
            bool Validate(const utl_IPinML& iPins, const UTL_GENERIC_STRUCT& value) const;
            bool Validate(int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const;
            void Write(const utl_IPinML& iPins, const UTL_GENERIC_STRUCT& value);
            void Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value);
        };

        class HSI2x_ConnectPath : public UTL_PROPERTY_ENUM_PM1D<SERDES_CONNECT_PATH> {
        public:
            HSI2x_ConnectPath(int maxChannels);
        };
        
        //--------------------------------------------------------
        class HSI2xDrvMode : public UTL_PROPERTY_ENUM_PM1D<SERDES_DRV_MODE>
        {
        public:
    
            HSI2xDrvMode(HELIOS_DRIVER * hsi2xDrv, const UTL_PROPERTY_PINBASE_INDEXER &idxr);    
            void Write(const utl_IPinML& ipins, const SerdesDrvModeM1D& values);
        private:
            HELIOS_DRIVER *heliosDriver;
        };
    
        //--------------------------------------------------------
        class HSI2xCmpMode : public UTL_PROPERTY_ENUM_PM1D<SERDES_CMP_MODE>
        {
        public:
    
            HSI2xCmpMode(HELIOS_DRIVER * hsi2xDrv, const UTL_PROPERTY_PINBASE_INDEXER &idxr);
            void Write(const utl_IPinML& ipins, const SerdesCmpModeM1D& values);
        private:
            HELIOS_DRIVER *heliosDriver;
        };
    
        //--------------------------------------------------------
        class HSI2xLoadMode : public UTL_PROPERTY_ENUM_PM1D<SERDES_LOAD_MODE>
        {
    
        public:
    
            HSI2xLoadMode(const UTL_PROPERTY_PINBASE_INDEXER &idxr);
        };
    
        //--------------------------------------------------------
        class HSI2xCommonMode: public UTL_PROPERTY_ENUM_PM1D<SERDES_COMMON_MODE> {
        public:
            HSI2xCommonMode(const UTL_PROPERTY_PINBASE_INDEXER &idxr);
            bool Validate(const utl_IPinML& iPins, const SerdesCommonModeM1D& value) const; 
            void Write(const utl_IPinML& iPins, const SerdesCommonModeM1D& value);
        };
        
        //--------------------------------------------------------
        class HSI2xJitterControlOnly : public UTL_PROPERTY_ENUM_PM1D<HSI_JITTER_CONTROL>
        {
        public:
    
            HSI2xJitterControlOnly(const UTL_PROPERTY_PINBASE_INDEXER &idxr);    
        };
    
        //--------------------------------------------------------
        class HSI2xJitterMode : public UTL_PROPERTY_ENUM_PM1D<SERDES_JITTER_MODE>
        {
        public:
    
            HSI2xJitterMode(HELIOS_DRIVER * hsi2xDrv, const UTL_PROPERTY_PINBASE_INDEXER &idxr, HSI2xJitterControlOnly *pCtrl);
            void Write (const utl_IPinML& ipins, const SerdesJitterModeM1D& values);
    
        private:
            bool ValidateGroupJitterModes (const utl_IPinML& iPins, const SerdesJitterModeM1D& values) const;
        
            HSI2xJitterControlOnly *pJitterControl;
            HELIOS_DRIVER *heliosDriver;  
        };
    
        
        //--------------------------------------------------------
        class HSI2xJitterWithControl : public UTL_PROPERTY_STRUCT_PINML
        {
        public:
        
            HSI2xJitterWithControl(HELIOS_DRIVER * hsi2xDrv, HSI2xJitterMode *pMode, HSI2xJitterControlOnly *pCtrl);
            bool Validate (const utl_IPinML &iPins, const UTL_GENERIC_STRUCT &value) const;
            bool Validate(int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const;
            void Write (const utl_IPinML &iPins, const UTL_GENERIC_STRUCT &value);
            void Read (const utl_IPinML& iPins, UTL_GENERIC_STRUCT& value);
        
        private:
            bool ValidateControl (const utl_IPinML &iPins, const UTL_GENERIC_STRUCT &value, HSI2xJitterMode* pJitterMode, HSI2xJitterControlOnly *pJitterControl);
            bool ValidateGroupJitterModeAndControl (const utl_IPinML& iPins, const SerdesJitterModeM1D& mvalues, HSIJitterControlM1D& cvalues);
        
            HSI2xJitterMode *pJitterMode;
            HSI2xJitterControlOnly *pJitterControl;
            HELIOS_DRIVER *heliosDriver;
        };
    
        // ******************************************************************************************
        // Class for SetVih() / SetVil() / SetVihVil() that are ignored by Helios
        // ******************************************************************************************
        class HSI2x_VIHVIL_SETUP: public UTL_PROPERTY_STRUCT_PINML
        {
        public:
            HSI2x_VIHVIL_SETUP();    
            // SetVihVil()
            void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) { /* Intentionally left blank */ };
        };
    
        // *****************************************************************************************
        // Base class for level properties that are ignored by Helios
        // *****************************************************************************************
        class HSI2x_LEVEL : public UTL_PROPERTY_FLOAT_PM1D
        {
        public:
    
            HSI2x_LEVEL(UTL_SERDES_PR propertyId, const UTL_PROPERTY_PINBASE_INDEXER &idxr, UTL_PROPERTY_DESCRIPTION propertyDesc=UTL_PROPERTY_NORMAL,  
                        double minVal=HELIOS_LEVEL_MIN, double maxVal=HELIOS_LEVEL_MAX, double initVal=HELIOS_LEVEL_DEFAULT);
                         
            void GetConstraints(double &min, double &max) const;
            virtual void Write(const utl_IPinML& pins, const FloatM1D& value) {  /* Intentionally left blank */  };
    
        protected:
            const double minLimit;
            const double maxLimit;
        };
    
        class HSI2x_VIH : public HSI2x_LEVEL
        {
        public:
            HSI2x_VIH (const UTL_PROPERTY_PINBASE_INDEXER &idxr);
        };
    
        class HSI2x_VIL : public HSI2x_LEVEL
        {
        public:
            HSI2x_VIL (const UTL_PROPERTY_PINBASE_INDEXER &idxr);
        };
    
        class HSI2x_VOB : public HSI2x_LEVEL
        {
        public:
            HSI2x_VOB (const UTL_PROPERTY_PINBASE_INDEXER &idxr);
        };
    
        class HSI2x_VCOM : public UTL_PROPERTY_FLOAT_PM1D
        {
        public:
            HSI2x_VCOM (const UTL_PROPERTY_PINBASE_INDEXER &idxr);
            void GetConstraints (double& min, double& max) const;        
            bool Validate(const utl_IPinML& iPins, const FloatM1D& value) const;             
            void Write (const utl_IPinML& iPins, const FloatM1D& value);
                 
        };

        
        class HSI2x_VREF : public HSI2x_LEVEL
        {
        public:
            HSI2x_VREF (const UTL_PROPERTY_PINBASE_INDEXER &idxr);
        };

    
        // *****************************************************************************************
        // Level properties that are supported by Helios
        // *****************************************************************************************
    
        //--------------------------------------------------------
        class HSI2x_VSWING : public UTL_PROPERTY_FLOAT_PM1D {
        public:
            HSI2x_VSWING(const UTL_PROPERTY_PINBASE_INDEXER &idxr);
            void GetConstraints (double& min, double& max) const;            
            bool Validate(const utl_IPinML& pins, const FloatM1D& value) const;
            void Write (const utl_IPinML& pins, const FloatM1D& value);
        };
        
        //--------------------------------------------------------
        class HSI2x_EMPHASIS : public UTL_PROPERTY_FLOAT_PM1D {
            void GetConstraints (double& min, double& max) const;
        public:
            HSI2x_EMPHASIS(const UTL_PROPERTY_PINBASE_INDEXER &idxr);
            void Write (const utl_IPinML& pins, const FloatM1D& value);
        };

        //--------------------------------------------------------
        class HSI2x_EMPHASIS_POST_TAP1 : public UTL_PROPERTY_FLOAT_PM1D {
            void GetConstraints (double& min, double& max) const; 
        public:
            HSI2x_EMPHASIS_POST_TAP1(const UTL_PROPERTY_PINBASE_INDEXER &idxr);
        };
    
        //--------------------------------------------------------
        class HSI2x_EMPHASIS_POST_TAP2 : public UTL_PROPERTY_FLOAT_PM1D {
            void GetConstraints (double& min, double& max) const;
        public:
            HSI2x_EMPHASIS_POST_TAP2(const UTL_PROPERTY_PINBASE_INDEXER &idxr);
        };
    
        //--------------------------------------------------------
        class HSI2x_EMPHASIS_WITH_CONTROL : public UTL_PROPERTY_STRUCT_PINML {
            void GetConstraints (double& min, double& max) const;
        public:
            HSI2x_EMPHASIS_WITH_CONTROL();
            bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
            bool Validate(int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const;
            void Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value);
            void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
        };
        
        //--------------------------------------------------------
        class HSI2x_EQUALIZATION : public UTL_PROPERTY_FLOAT_PM1D {
            void GetConstraints (double& min, double& max) const;
        public:
            HSI2x_EQUALIZATION(const UTL_PROPERTY_PINBASE_INDEXER &idxr);    
            void Write (const utl_IPinML& pins, const FloatM1D& value);
        };

        //--------------------------------------------------------
        class HSI2x_EQUALIZATION_DCGAIN : public UTL_PROPERTY_FLOAT_PM1D {
            void GetConstraints (double& min, double& max) const;
        public:
            HSI2x_EQUALIZATION_DCGAIN(const UTL_PROPERTY_PINBASE_INDEXER &idxr);    
            void Write (const utl_IPinML& pins, const FloatM1D& value);
        };
    
        //--------------------------------------------------------
        class HSI2x_EQUALIZATION_SETUP : public UTL_PROPERTY_STRUCT_PINML {
        public:
            HSI2x_EQUALIZATION_SETUP();
            bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
            bool Validate(int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const;
            void Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value);
            void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
        };
    
        //--------------------------------------------------------
        class HSI2x_VOD : public UTL_PROPERTY_FLOAT_PM1D {
            void GetConstraints (double& min, double& max) const;
        public:
            HSI2x_VOD(const UTL_PROPERTY_PINBASE_INDEXER &idxr);    
            void Write (const utl_IPinML& pins, const FloatM1D& value);
            
        };

    
        //--------------------------------------------------------
        class HSI2x_LVL_INTR : public UTL_PROPERTY_STRUCT_PINML {
        public:
            HSI2x_LVL_INTR(); 
            virtual ~HSI2x_LVL_INTR();
            void Write(const utl_IPinML &pins,  const UTL_GENERIC_STRUCT &value);
            
        private:
            void AddSerdesHWCell(const utl_IPinML &pins, UTLSerdesColumn &colObj);
        };
        
        //--------------------------------------------------------
        class HSI2xInstrMode : public UTL_PROPERTY_STRUCT_PINML 
        {
        public:    
            HSI2xInstrMode(int maxChannels, const UTL_PROPERTY_PINBASE_INDEXER &idxr); 
            void Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT & value);
            void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT & value);
        private:
            bool parseAndValidate(const std::string &str, const Core::Resource &res);
            std::map<std::string, Core::Resource> user_info;
            static vector<std::string> xpinModeVal;
            static int xpinModeFieldId;

        };

        // ---------------------------------------------------------------------------
        // ---------------------------------------------------------------------------
        // Static pointers to manager instances
        // ---------------------------------------------------------------------------

        //**********************************
        // Caching Variable Declarations
        //**********************************
        extern HSI2x_Connect               *hsi2x_Connect;
        extern HSI2x_ConnectPath           *hsi2x_ConnectPath;
        extern HSI2xCommonMode             *hsi2x_VcomMode;
        extern HSI2x_VIH                   *hsi2x_vih;
        extern HSI2x_VIL                   *hsi2x_vil;
        extern HSI2x_VOB                   *hsi2x_vob;
        extern HSI2x_VCOM                  *hsi2x_vcom;
        extern HSI2x_VREF                  *hsi2x_vref;
        extern HSI2x_VSWING                *hsi2x_vswing;
        extern HSI2x_EMPHASIS              *hsi2x_emphasis;
        extern HSI2x_EMPHASIS_POST_TAP1    *hsi2x_emphasis_post_tap1;
        extern HSI2x_EMPHASIS_POST_TAP2    *hsi2x_emphasis_post_tap2;
        extern HSI2x_EMPHASIS_WITH_CONTROL *hsi2x_emphasis_with_control;
        extern HSI2x_EQUALIZATION          *hsi2x_equalization;
        extern HSI2x_EQUALIZATION_DCGAIN   *hsi2x_equalization_dcgain;
        extern HSI2x_EQUALIZATION_SETUP    *hsi2x_equalization_setup;
        extern HSI2x_VOD                   *hsi2x_vod;

    } // PHX_HSI2X namespace
} // LTXC namespace
