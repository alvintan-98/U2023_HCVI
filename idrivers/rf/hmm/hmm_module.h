#pragma once
/*************************************************************************\
* (c) Copyright 2019-2020, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/


#include "../diag/RFDiag.h"
#include "support_lib/rf_core/hwarea_brick/RFCommonBrick.h"
#include "dev/UTLRFCommon.h"
#include "rf/diag/UTLRFCalObject.h"

namespace UTL
{
  class UTL_CAL_DATA;
}

namespace LTXC
{
  namespace Xseries
  {
    class RF_BrickModule;
  }
}

namespace mmWave_HMM
{

    class UTL_HMM_CAL_OBJECT;
    class HMM_BRICK;

    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // class HMM_MODULE
    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    class HMM_MODULE : public LTXC::RFSystem::MsbModule
    {
      public:

        // constructor
        HMM_MODULE(LTXC::Xseries::RF_BrickModule &);


        // ---------- MODULE SETUP ------------------------------------------------------------------------------------------------------------------------------------------------------------------------

        // initialize the entire module
        void Reset(const bool full = true);
        void reset(LTXC::Core::HWContext&, bool full=true) { Reset(full); }

        // terminates one or all ports
        void ResetPort(const UTL::RF_PORT port = UTL::RF_PORT_ALL);

        // --------- Harmonic Measure -----------------------------------
        // setup the harmonic measure path
        void EnableHarmonicMeasure(const double IFdsa, const UTL::RF_HMM_IF_FILTER IFfilt, const UTL::RF_PORT port = UTL::RF_PORT_ALL);

        // Disable harmonic measure path
        void DisableHarmonicMeasure(const UTL::RF_PORT port = UTL::RF_PORT_ALL);

        // --------- IF DSA -----------------------------------
        // sets the IF dsa of one or all ports to a single code
        void SetIFDSA(const double IFdsa, const UTL::RF_PORT port = UTL::RF_PORT_ALL);

        // --------- IF Filter -----------------------------------
        // sets the IF Filter of one or all ports to a single code based on IF Filter
        void SetIFFilter(const UTL::RF_HMM_IF_FILTER IFfilt, const UTL::RF_PORT port = UTL::RF_PORT_ALL);

        // gets the IF Filter setting of one port
        UTL::RF_HMM_IF_FILTER GetIFFilter(const UTL::RF_PORT port);
        
        // ---------- HARDWARE SETUP ----------------------------------------------------------------------------------------------------------------------------------------------------------------------

        // terminates one or more ports
        void ResetPort(const bool port[]);
		void InitializeDigiPots(const bool port[]);
        void SetDigitalPotentiometer(const unsigned potentiometer, const unsigned short channel, const unsigned char value);


        // ---------- CAL SUPPORT -------------------------------------------------------------------------------------------------------------------------------------------------------------------------

        // reads HMM cal factors from disk file into HMM CalObject
        bool ReadCalFactors();

        void CalibrateHmmLO(const UTL::RF_PORT port = UTL::RF_PORT_ALL);

        // ---------- DCV SUPPORT -------------------------------------------------------------------------------------------------------------------------------------------------------------------------

        // returns the reading (in volts, amps or degrees celsius) of one the monitors
        const LTXC::Cosmos::TokenCodeSet &getMonitorIds() const;
        double ReadMonitor(const UTL::RF_HMM_MONITOR monitor, const double wait = 50e-3);

        bool EraseFlash(const unsigned short address = 0x000);
        bool ReadFlash(unsigned short address, unsigned short values, unsigned short data[], unsigned short sim_value = 0);
        bool WriteFlash(unsigned short address, unsigned short values, unsigned short data[]);

        const std::string ReadVersion() const;

        int   readRevision(LTXC::Core::HWContext&);

        // dump
        void Dump();
        void dump(LTXC::Core::HWContext&, std::ostream&, const std::string &offs="");

        const unsigned short GetRevision() const;

        // return dsa
        double GetDSA(const unsigned short index);

      private:
        void WriteReg16(const unsigned short address, const unsigned short value);

        bool FlashReady();

        unsigned short ReadReg16(const unsigned short address, const unsigned short sim_value);

        // return ADC reading
        double ReadADC(const unsigned short input);
        void SetDSA(const unsigned short bits, const double dsa);

        const std::string moduleName(UTL::RF_PORT port) const;
        const std::string moduleName() const;

        // local cache
        double            DSACalFactor[2][1600];
        UTL::RF_HMM_IF_FILTER   Filter [2];
        unsigned short    DigiPot [2][2];
		bool			  Terminated[2];
        // DSA cache
        double DSA[8];
        
        UTL_HMM_CAL_OBJECT *pHmmCalObject;
    };

    //-------------------------------------------
    //   UTL_HMM_CAL_DATA class definition
    // 
    // ------------------------------------------
    class UTL_HMM_CAL_DATA : public UTL::UTL_CAL_DATA 
    {

        public:
        // constructor
        UTL_HMM_CAL_DATA(int numCalFactors, UTL::UTL_CAL_OBJECT* calObject):
        UTL::UTL_CAL_DATA(numCalFactors, calObject)
        {};

        // destructor
        ~UTL_HMM_CAL_DATA(){};
    };

    
    //-------------------------------------------
    //   UTL_HMM_CAL_OBJECT class definition
    // 
    // ------------------------------------------
    class UTL_HMM_CAL_OBJECT : public UTL::UTL_CAL_OBJECT 
    {

        public:
        // constructor
      UTL_HMM_CAL_OBJECT(const unsigned short num_ports, const std::string& name);

      ~UTL_HMM_CAL_OBJECT();

        // These methods are inherited from the UTL_CAL_OBJECT base class
        UTL::RFCalPortFreqList*  GetPortList(UTL::RFSetupModeS Mode, UTL::RFAutoCalConnectModeS CalLoadboardMode = UTL::RF_AUTOCAL_DISCONNECTED, UTL::RFPortListRestrictionS  FreqRestriction = UTL::RF_FREQUENCY_LIST_PER_PORT_GROUP,  UTL::fffMap (*myFuncPtr) (UTL::fffMap myFFFMaps) = NULL ); 
        UTL::BoolS SetupCalObject(UTL::RFCalibrationScopeS calScope, UTL::PinML portList = UTL::UTL_VOID, UTL::BoolS useServiceFFF=false, UTL::BoolS useDefaultFFF=false);
        void createFFFMaps( UTL::BoolS useServiceFFF, UTL::BoolS useDefaultFFF );
        
        UTL::RFCalPortFreqList* GetSweptPortList(
          UTL::RFSetupModeS Mode,
          UTL::fffSweptMap(*mySweptFuncPtr)(UTL::fffSweptMap myFFFSweptMaps),
          UTL::RFAutoCalConnectModeS CalLoadboardMode = UTL::RF_AUTOCAL_DISCONNECTED,
          UTL::RFPortListRestrictionS FreqRestriction = UTL::RF_FREQUENCY_LIST_PER_PORT_GROUP, 
          UTL::fffMap(*myFuncPtr)(UTL::fffMap myFFFMaps) = NULL);          

		// Function to convert RF32 port number into the Generic Adapter Board pin that is auto-generated for the RF32 diags.
		UTL::PinM GetGabPin(UTL::IntS port);

        private:
        //These methods are internal to the UTL_HMM_CAL_OBJECT class
        void DefaultFFFileExists();
        void ServiceFFFileExists();
        bool AddToMap ( int Port, double Freq, int mode, int Port2 = 0);

        private:

        unsigned short myNumPorts;

    };
}
