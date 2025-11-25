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
#include "hsi1x_driver.h"

#include <dev/UTL_LevelsSupport.h>
namespace LTXC {
    extern UTL_PROPERTY_MANAGER *propMgr;
    namespace PHX_HSI1X {
        enum HSI_JITTER_CONTROL {
            HSI_JIT_CTL_NONE,  // No Jitter (same as OFF)
            HSI_JIT_CTL_DJ,    // Deterministic Jitter ON
            HSI_JIT_CTL_RJ,    // Random Jitter ON
            HSI_JIT_CTL_DJRJ,  // Random and Deterministic Jitter ON
        
        };
        typedef EnumS<HSI_JITTER_CONTROL>   HSIJitterControlS;
        typedef EnumM<HSI_JITTER_CONTROL>   HSIJitterControlM;
        typedef EnumM1D<HSI_JITTER_CONTROL> HSIJitterControlM1D;
        
        
        class HSI1x_Connect : public UTL_PROPERTY_STRUCT_PINML {
        public:
            HSI1x_Connect();
            bool Validate(const utl_IPinML& iPins, const UTL_GENERIC_STRUCT& value) const;
            bool Validate(int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const;
            void Write(const utl_IPinML& iPins, const UTL_GENERIC_STRUCT& value);
            void Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value);
        };

        class HSI1x_ConnectPath : public UTL_PROPERTY_ENUM_PM1D<SERDES_CONNECT_PATH> {
        public:
            HSI1x_ConnectPath(const UTL_PROPERTY_PINBASE_INDEXER &idxr);
        };
        
        //--------------------------------------------------------
        class HSI1xDrvMode : public UTL_PROPERTY_ENUM_PM1D<SERDES_DRV_MODE>
        {
        public:
    
            HSI1xDrvMode(HELIOS_DRIVER * hsi1xDrv, const UTL_PROPERTY_PINBASE_INDEXER &idxr);    
            void Write(const utl_IPinML& ipins, const SerdesDrvModeM1D& values);
        private:
            HELIOS_DRIVER *heliosDriver;
        };
    
        //--------------------------------------------------------
        class HSI1xCmpMode : public UTL_PROPERTY_ENUM_PM1D<SERDES_CMP_MODE>
        {
        public:
    
            HSI1xCmpMode(HELIOS_DRIVER * hsi1xDrv, const UTL_PROPERTY_PINBASE_INDEXER &idxr);
            void Write(const utl_IPinML& ipins, const SerdesCmpModeM1D& values);
        private:
            HELIOS_DRIVER *heliosDriver;
        };
    
        //--------------------------------------------------------
        class HSI1xLoadMode : public UTL_PROPERTY_ENUM_PM1D<SERDES_LOAD_MODE>
        {
    
        public:
    
            HSI1xLoadMode(const UTL_PROPERTY_PINBASE_INDEXER &idxr);
        };
    
        //--------------------------------------------------------
        class HSI1xCommonMode: public UTL_PROPERTY_ENUM_PM1D<SERDES_COMMON_MODE> {
        public:
            HSI1xCommonMode(const UTL_PROPERTY_PINBASE_INDEXER &idxr);
            void Write(const utl_IPinML& iPins, const SerdesCommonModeM1D& value);
        };
        
        //--------------------------------------------------------
        class HSI1xJitterControlOnly : public UTL_PROPERTY_ENUM_PM1D<HSI_JITTER_CONTROL>
        {
        public:
    
            HSI1xJitterControlOnly(const UTL_PROPERTY_PINBASE_INDEXER &idxr);    
        };
    
        //--------------------------------------------------------
        class HSI1xJitterMode : public UTL_PROPERTY_ENUM_PM1D<SERDES_JITTER_MODE>
        {
        public:
    
            HSI1xJitterMode(HELIOS_DRIVER * hsi1xDrv, const UTL_PROPERTY_PINBASE_INDEXER &idxr, HSI1xJitterControlOnly *pCtrl);
            void Write (const utl_IPinML& ipins, const SerdesJitterModeM1D& values);
    
        private:
            bool ValidateGroupJitterModes (const utl_IPinML& iPins, const SerdesJitterModeM1D& values) const;
        
            HSI1xJitterControlOnly *pJitterControl;
            HELIOS_DRIVER *heliosDriver;  
        };
    
        
        //--------------------------------------------------------
        class HSI1xJitterWithControl : public UTL_PROPERTY_STRUCT_PINML
        {
        public:
        
            HSI1xJitterWithControl(HELIOS_DRIVER * hsi1xDrv, HSI1xJitterMode *pMode, HSI1xJitterControlOnly *pCtrl);
            bool Validate (const utl_IPinML &iPins, const UTL_GENERIC_STRUCT &value) const;
            bool Validate(int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const;
            void Write (const utl_IPinML &iPins, const UTL_GENERIC_STRUCT &value);
            void Read (const utl_IPinML& iPins, UTL_GENERIC_STRUCT& value);
        
        private:
            bool ValidateControl (const utl_IPinML &iPins, const UTL_GENERIC_STRUCT &value, HSI1xJitterMode* pJitterMode, HSI1xJitterControlOnly *pJitterControl);
            bool ValidateGroupJitterModeAndControl (const utl_IPinML& iPins, const SerdesJitterModeM1D& mvalues, HSIJitterControlM1D& cvalues);
        
            HSI1xJitterMode *pJitterMode;
            HSI1xJitterControlOnly *pJitterControl;
            HELIOS_DRIVER *heliosDriver;
        };
    
        // ******************************************************************************************
        // Class for SetVih() / SetVil() / SetVihVil() that are ignored by Helios
        // ******************************************************************************************
        class HSI1x_VIHVIL_SETUP: public UTL_PROPERTY_STRUCT_PINML
        {
        public:
            HSI1x_VIHVIL_SETUP();    
            // SetVihVil()
            void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) { /* Intentionally left blank */ };
        };
    
        // *****************************************************************************************
        // Base class for level properties that are ignored by Helios
        // *****************************************************************************************
        class HSI1x_LEVEL : public UTL_PROPERTY_FLOAT_PM1D
        {
        public:
    
            HSI1x_LEVEL(UTL_SERDES_PR propertyId, const UTL_PROPERTY_PINBASE_INDEXER &idxr, UTL_PROPERTY_DESCRIPTION propertyDesc=UTL_PROPERTY_NORMAL,  
                        double minVal=HELIOS_LEVEL_MIN, double maxVal=HELIOS_LEVEL_MAX, double initVal=HELIOS_LEVEL_DEFAULT);
                         
            void GetConstraints(double &min, double &max) const;
            virtual void Write(const utl_IPinML& pins, const FloatM1D& value) {  /* Intentionally left blank */  };
    
        protected:
            const double minLimit;
            const double maxLimit;
        };
    
        class HSI1x_VIH : public HSI1x_LEVEL
        {
        public:
            HSI1x_VIH (const UTL_PROPERTY_PINBASE_INDEXER &idxr);
        };
    
        class HSI1x_VIL : public HSI1x_LEVEL
        {
        public:
            HSI1x_VIL (const UTL_PROPERTY_PINBASE_INDEXER &idxr);
        };
    
        class HSI1x_VOB : public HSI1x_LEVEL
        {
        public:
            HSI1x_VOB (const UTL_PROPERTY_PINBASE_INDEXER &idxr);
        };

        class HSI1x_VCOM : public HSI1x_LEVEL
        {
        public:
            HSI1x_VCOM (const UTL_PROPERTY_PINBASE_INDEXER &idxr);
        };

        class HSI1x_VREF : public HSI1x_LEVEL
        {
        public:
            HSI1x_VREF (const UTL_PROPERTY_PINBASE_INDEXER &idxr);
        };

    
        // *****************************************************************************************
        // Level properties that are supported by Helios
        // *****************************************************************************************
    
        //--------------------------------------------------------
        class HSI1x_VSWING : public UTL_PROPERTY_FLOAT_PM1D {
        public:
            HSI1x_VSWING(const UTL_PROPERTY_PINBASE_INDEXER &idxr);
            void GetConstraints (double& min, double& max) const;            
            void Write (const utl_IPinML& pins, const FloatM1D& value);
        };
       
        //--------------------------------------------------------
        class HSI1x_EMPHASIS : public UTL_PROPERTY_FLOAT_PM1D {
            void GetConstraints (double& min, double& max) const;
        public:
            HSI1x_EMPHASIS(const UTL_PROPERTY_PINBASE_INDEXER &idxr);
            void Write (const utl_IPinML& pins, const FloatM1D& value);
        };

        //--------------------------------------------------------
        class HSI1x_EMPHASIS_POST_TAP1 : public UTL_PROPERTY_FLOAT_PM1D {
            void GetConstraints (double& min, double& max) const; 
        public:
            HSI1x_EMPHASIS_POST_TAP1(const UTL_PROPERTY_PINBASE_INDEXER &idxr);
        };
    
        //--------------------------------------------------------
        class HSI1x_EMPHASIS_POST_TAP2 : public UTL_PROPERTY_FLOAT_PM1D {
            void GetConstraints (double& min, double& max) const;
        public:
            HSI1x_EMPHASIS_POST_TAP2(const UTL_PROPERTY_PINBASE_INDEXER &idxr);
        };
    
        //--------------------------------------------------------
        class HSI1x_EMPHASIS_WITH_CONTROL : public UTL_PROPERTY_STRUCT_PINML {
            void GetConstraints (double& min, double& max) const;
        public:
            HSI1x_EMPHASIS_WITH_CONTROL();
            bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
            bool Validate(int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const;
            void Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value);
            void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
        };
        
        //--------------------------------------------------------
        class HSI1x_EQUALIZATION : public UTL_PROPERTY_FLOAT_PM1D {
            void GetConstraints (double& min, double& max) const;
        public:
            HSI1x_EQUALIZATION(const UTL_PROPERTY_PINBASE_INDEXER &idxr);    
            void Write (const utl_IPinML& pins, const FloatM1D& value);
        };

        //--------------------------------------------------------
        class HSI1x_EQUALIZATION_DCGAIN : public UTL_PROPERTY_FLOAT_PM1D {
            void GetConstraints (double& min, double& max) const;
        public:
            HSI1x_EQUALIZATION_DCGAIN(const UTL_PROPERTY_PINBASE_INDEXER &idxr);    
            void Write (const utl_IPinML& pins, const FloatM1D& value);
        };
    
        //--------------------------------------------------------
        class HSI1x_EQUALIZATION_SETUP : public UTL_PROPERTY_STRUCT_PINML {
        public:
            HSI1x_EQUALIZATION_SETUP();
            bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
            bool Validate(int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const;
            void Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value);
            void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
        };
    
        //--------------------------------------------------------
        class HSI1x_VOD : public UTL_PROPERTY_FLOAT_PM1D {
            void GetConstraints (double& min, double& max) const;
        public:
            HSI1x_VOD(const UTL_PROPERTY_PINBASE_INDEXER &idxr);    
            void Write (const utl_IPinML& pins, const FloatM1D& value);
            
        };

    
        //--------------------------------------------------------
        class HSI1x_LVL_INTR : public UTL_PROPERTY_STRUCT_PINML {
        public:
            HSI1x_LVL_INTR(); 
            virtual ~HSI1x_LVL_INTR();
            void Write(const utl_IPinML &pins,  const UTL_GENERIC_STRUCT &value);
            
        private:
            void AddSerdesHWCell(const utl_IPinML &pins, UTLSerdesColumn &colObj);
        };
        
        // ---------------------------------------------------------------------------
        // ---------------------------------------------------------------------------
        // Static pointers to manager instances
        // ---------------------------------------------------------------------------
        //**********************************
        // Caching Variable Declarations
        //**********************************
        extern HSI1x_Connect               *hsi1x_Connect;
        extern HSI1x_ConnectPath           *hsi1x_ConnectPath;
        extern HSI1xCommonMode             *hsi1x_VcomMode;
        extern HSI1x_VIH                   *hsi1x_vih;
        extern HSI1x_VIL                   *hsi1x_vil;
        extern HSI1x_VOB                   *hsi1x_vob;
        extern HSI1x_VCOM                  *hsi1x_vcom;
        extern HSI1x_VREF                  *hsi1x_vref;
        extern HSI1x_VSWING                *hsi1x_vswing;
        extern HSI1x_EMPHASIS              *hsi1x_emphasis;
        extern HSI1x_EMPHASIS_POST_TAP1    *hsi1x_emphasis_post_tap1;
        extern HSI1x_EMPHASIS_POST_TAP2    *hsi1x_emphasis_post_tap2;
        extern HSI1x_EMPHASIS_WITH_CONTROL *hsi1x_emphasis_with_control;
        extern HSI1x_EQUALIZATION          *hsi1x_equalization;
        extern HSI1x_EQUALIZATION_DCGAIN   *hsi1x_equalization_dcgain;
        extern HSI1x_EQUALIZATION_SETUP    *hsi1x_equalization_setup;
        extern HSI1x_VOD                   *hsi1x_vod;

    } // PHX_HSI1X namespace
} // LTXC namespace
