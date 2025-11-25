/////////////////////////////////////////////////////////////////// 
//Name:          UTL_ModDemodTrigger.h
//Purpose:       Rf Trigger Control Interface
//Author:        James Kondel
//Copyright:     (c) LTXC 2014
/////////////////////////////////////////////////////////////////// 
//Rev           Date           Comment
//1.0           Aug 6, 2014   Created
/////////////////////////////////////////////////////////////////// 
#pragma once

#ifndef _MOD_DEMOD_TRIGGER_H_
#define _MOD_DEMOD_TRIGGER_H_

#include "Unison.h"

namespace UTL {
    namespace APPS {

        enum RfTriggerSourceType{RF_TRIGGER_SOURCE_NONE, RF_TRIGGER_SOURCE_CPU, RF_TRIGGER_SOURCE_ENVELOPE, RF_TRIGGER_SOURCE_DIGITAL_PIN, RF_TRIGGER_SEQ};
        enum RfTriggerEdgeMode{RF_RISING_EDGE = 0, RF_FALLING_EDGE}; 
        /// @brief Triggering base class
        class RfTriggerSource
        {
            public:
                RfTriggerSource();
                ~RfTriggerSource(){};
            
             /// @brief Implement to indicate if the derived trigger object will connect the source to a trigger
             virtual BoolS ConnectsRfSourceTrigger(){return(false);}; 
             
             /// @brief Implement to indicate if the derived trigger object will connect the measure to a trigger
             virtual BoolS ConnectsRfMeasureTrigger(){return(false);}; 
             
             /// @brief Implement with code that should be executed before the RF.Prepare() for the measure hardware
                 virtual void ExecBeforeMeasurePrepare(const PinM &pin);
                 
             /// @brief Implement with code that should be executed before the RF.Prepare for the source hardware
                 virtual void ExecBeforeSourcePrepare(const PinM &pin);
                 
             /// @brief Implement with code that should be executed after the RF.Prepare for both the source and measure
                 virtual void ExecAfterPrepare();
                 
             /// @brief Implement with code that should be executed after the RF.Prepare() for the source
              virtual void ExecAfterSourcePrepare(const PinM &pin);
              
              /// @brief Implement with code that should be executed after the RF.Prepare() for the measure
              virtual void ExecAfterMeasurePrepare(const PinM &pin);
                 
              /// @brief Impement to indicate if the RF.StartAWG should be called immediately in the SourceWaveform (true), or if this will occur 
              /// through a call to the HW.StartSource (false)
              virtual BoolS AllowStartImmediate(){return(true);};
                
             /// @brief Retrieve the trigger type that was registered   
                 RfTriggerSourceType GetTriggerType();
                 
                 
             virtual void Disconnect(const PinM &rfPin);
               
            protected:
            /// @brief Call in derived to set trig type
                void SetTriggerType(const RfTriggerSourceType &type);
                
            private:
                RfTriggerSourceType m_type;
            
            
            
            
        };
        extern RfTriggerSource NO_RF_TRIGGER_SOURCE;
        
        /// @brief This object connects the specified sync reference to the RF Source start event only. 
        class ConnectSyncRefOnlyTriggerSource: public RfTriggerSource
        {
            public:
                ConnectSyncRefOnlyTriggerSource(StringS syncRefName){m_SyncRef = syncRefName;};
                ~ConnectSyncRefOnlyTriggerSource(){};
                BoolS ConnectsRfSourceTrigger(){return(true);}; 
                void ExecBeforeSourcePrepare(const PinM &pin)
                {
                    RF.ConnectTrigger(pin, DSP_TRIGGER_START, m_SyncRef, DSP_TRIGGER_ANY_EDGE, RF_TONE_1);
                }
        
            private:
                StringS m_SyncRef;
        
        
        };
        class ManualStartTriggerSource: public RfTriggerSource
        {
            public:
                ManualStartTriggerSource(){};
                ~ManualStartTriggerSource(){};
                BoolS AllowStartImmediate(){return(false);};
        };
        /// @brief This object is capable of connecting a "CPU" trigger (SYS.GenerateTrigger) to both the RF Source and RF Measure start events
        class CpuTriggerSource: public RfTriggerSource
        {
        
            public:
                CpuTriggerSource(const PinM &syncTriggerPin, const StringS &syncReference);
                ~CpuTriggerSource(){};
                
                BoolS ConnectsRfSourceTrigger(){return(true);}; 
                BoolS ConnectsRfMeasureTrigger(){return(true);}; 
                
                void ExecBeforeMeasurePrepare(const PinM &pin);
                void ExecBeforeSourcePrepare(const PinM &pin);
                void ExecAfterPrepare();     
                BoolS AllowStartImmediate(){return(false);};
                
                
                void SetSyncReference(const StringS &syncReference);
                void SetTriggerPin(const PinM &syncTriggerPin);
                
                void Generate();
               
                virtual void Disconnect(const PinM &rfPin);
            
        
            private:
                PinM m_syncTriggerPin;
                StringS m_syncRefString;
        }; 
        
        /// @brief This trigger object is intended for Nighthawk only and specifies operation of the Envelope trigger feature of the RF Measure hardware
        class EnvelopeTriggerSource: public RfTriggerSource
        {
        
            public:
                EnvelopeTriggerSource(const FloatM &rfTriggerLevel, const FloatS &filterPeriod,  const FloatM &triggerDelay, const RfTriggerEdgeMode &triggerEdge = RF_RISING_EDGE);
                ~EnvelopeTriggerSource();
                 
                BoolS ConnectsRfMeasureTrigger(){return(true);}; 
                void ExecBeforeMeasurePrepare(const PinM &pin);
                
                void Disconnect();
         
            private:
                PinM m_pin;
                FloatM m_rfTriggerLevel;
                FloatS m_filterPeriod;
                FloatM m_triggerDelay;
                RfTriggerEdgeMode m_triggerEdge;
        }; 
        
        
        class DigitalPinTriggerSource: public RfTriggerSource
        {
            public:
                DigitalPinTriggerSource(const PinM &digitalTriggerPin, const StringS &syncReference);
                BoolS ConnectsRfSourceTrigger(){return(true);}; 
                BoolS ConnectsRfMeasureTrigger(){return(true);}; 
                void ExecBeforeMeasurePrepare(const PinM &pin);
                void ExecBeforeSourcePrepare(const PinM &rfPin);
                void ExecAfterPrepare();
                BoolS AllowStartImmediate(){return(false);};
                 
                void SetComparatorPath(const DigitalCmpPathS &path);
                void SetTriggerMode(const EdgeTypeS &edge, const DigitalTriggerModeS &triggerMode);
         
           private:
                DigitalCmpPathS m_comparatorPath;
                EdgeTypeS m_edge;
                DigitalTriggerModeS m_triggerMode;
                PinM m_digitalTriggerPin;
                StringS m_syncRefString;
                BoolS m_SyncRefConnected;
        };
         
         
        class DigitalPatternTriggerSource: public RfTriggerSource
        {
            
            public:
                DigitalPatternTriggerSource(const StringS &digitalPattern, const StringS &syncReference)
                {
                    m_digitalPattern = digitalPattern;
                    m_syncRefString = syncReference;
                
                };
                ~DigitalPatternTriggerSource(){};
                BoolS ConnectsRfSourceTrigger(){return(true);}; 
                BoolS ConnectsRfMeasureTrigger(){return(true);}; 
                void ExecBeforeMeasurePrepare(const PinM &pin)
                {
                    if (m_digitalPattern!="")
                        DIGITAL.ConnectSyncRefs(m_digitalPattern); 
                    if (m_syncRefString!="")
                        RF.ConnectTrigger(pin, DSP_TRIGGER_START, m_syncRefString);
        
                };
        
                void ExecAfterSourcePrepare(const PinM &rfPin)
                {
                    if (m_digitalPattern!="")
                        DIGITAL.ConnectSyncRefs(m_digitalPattern); 
                    if (m_syncRefString!="")
                        RF.ConnectTrigger(rfPin, DSP_TRIGGER_START, m_syncRefString, RF_MODULATION_I_Q, RF_TONE_1);
            
                }
         
                BoolS AllowStartImmediate(){return(false);};
        
           private:
                StringS m_digitalPattern;
                StringS m_syncRefString;
        };
        
        class SystemTriggerSource: public RfTriggerSource
        {
            public:
                SystemTriggerSource(const PinM &syncTriggerPin, const StringS &syncReference, const SyncRefSourceTypeS &syncRefSourceType =SYNC_REF_SOURCE_CPU );
                ~SystemTriggerSource(){};
                
                BoolS ConnectsRfSourceTrigger(){return(true);}; 
                BoolS ConnectsRfMeasureTrigger(){return(true);}; 
                
                void ExecBeforeMeasurePrepare(const PinM &pin);
                void ExecBeforeSourcePrepare(const PinM &pin);
                void ExecAfterPrepare();     
                BoolS AllowStartImmediate(){return(false);};
                
                
                void SetSyncReference(const StringS &syncReference);
                void SetTriggerPin(const PinM &syncTriggerPin);
                void SetSyncRefSourceType(const SyncRefSourceTypeS &syncRefSourceType);
                
                void Generate();
                
                void DisconnectMeasureTrigger(const PinM &pin);
                void DisconnectSourceTrigger(const PinM &pin);
               
            private:
                PinM m_syncTriggerPin;
                StringS m_syncRefString;
                SyncRefSourceTypeS m_syncRefSourceType;
        };
    }; // namespace APPS
};     // namespace UTL

#endif
