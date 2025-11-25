#pragma once
/*************************************************************************\
* (c) Copyright 2018-2020, Coho Inc                                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Coho.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of LTX-Credence.  All Rights Reserved.       *
\*************************************************************************/
// RF Subsystem Cal loadboard baseclass interface.
//  This defines a common loadboard object that is registered by all RF Drivers.
//  The actual loadboard is determined by the RFS::LoadboardFactory.
//------------------------------------------------------------------------------
// derived from rf_lb_main.h: U1909_RF_UDCT.WW20201023
//------------------------------------------------------------------------------
#include "cosmlib/silo/SiloFactoryInterface.h"
#include "rf/apps/RF.h"
#include "rf_lb_sparam.h" // For SPFrequencies.

namespace RFS
{
    // Forward declarations: Base class definition are below.
    class LB_DIO;
    class LB_FACTORS;
    class LB_ENR;
    class LB_ENRSPARAMETERS;
    class LB_INFO;
    class LB_METER;
    class LB_SOURCE;
    class LB_SWITCHES;

    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // RF LB_MAIN pure virtual Base-class.
    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    class LB_MAIN {
    protected:
        LB_MAIN(); // Only creatable by our subclass constructors
        virtual ~LB_MAIN();
        virtual void _close() = 0; // Close is required for all types.
        virtual void _forceCompileErrorIfNotDefined() = 0; // Helper to find all places subclassing this object.
    public:
        static UTL::RF_AUTOCAL_STATUS Open();
        static UTL::RF_AUTOCAL_STATUS Close();
        static bool Valid(const bool log = true);
        static UTL::RF_AUTOCAL_TYPE Probe();
        
        static LB_MAIN& LB(); // Returns Noop loadboard if not opened.
        static const std::string &SerialNumber();

        // Interfaces return noop versions if not subclassed.
        virtual LB_DIO& DIO();
        virtual LB_FACTORS& Factors();
        virtual LB_ENR& Enrs();
        virtual LB_ENRSPARAMETERS& ENRSParams();
        virtual LB_INFO& Info();
        virtual LB_METER& Meter();
        virtual LB_SOURCE& Source();
        virtual LB_SWITCHES& Switches();

        bool hasDIO();          // has methods determined by checking self with noopVersion.
        bool hasFactors();
        bool hasEnrs();
        bool hasENRSParams();
        bool hasInfo();
        bool hasMeter();
        bool hasSource();
        bool hasSwitches();

        virtual UTL::RF_AUTOCAL_TYPE Type();
        virtual int MeterID(int port);

        LB_MAIN(const LB_MAIN&)            = delete;  // No copies
        LB_MAIN &operator=(const LB_MAIN&) = delete;  // No assignment
    };

    //--------------------------------------------------------------------------------
    //--------------------------------------------------------------------------------
    // Factory interface for the AutoCal loadboard
    // Each specific instantiation of the AutoCal should register through this interface,
    // connecting the class it is using with the part number of the LB
    class LoadboardFactoryItf : public LTXC::Cosmos::SiloFactoryInterface {
        const LTXC::Cosmos::PooledString _strName; 
        const LTXC::Cosmos::PooledString _strPartNumber; 
        const UTL::RF_AUTOCAL_TYPE _lbType;
    public:
        LoadboardFactoryItf(const LTXC::Cosmos::PooledString& lbName, const LTXC::Cosmos::PooledString& lbPartNum, UTL::RF_AUTOCAL_TYPE);
        virtual ~LoadboardFactoryItf();
        
        static LTXC::Cosmos::Silo &getSilo();
        // With Thor/mmWave/HMM, the prior concept of a common RFCal loadboard is not possible.
        //  This loadboard factory is registered by the associated system / loadboard object constructors.
        //  At the system level, the defaultFactory is used to construct the associated loadboard.
        //  This Factory Silo determines the top factory based on priority.  Highest number wins.
        //  Priority is based on stackup position.
        //    Normal   : Priority 0.  System LB interface, RF32 ring == Standard RF loadboards.
        //    HMM style: Priority 1.  System LB interface, Overlaid RF ring, HMM RF Ring. Standard RF loadboards destroyed if one tries to connect.
        //    Pamola style: Priority 2.  Pamola Lb Interface, Custom RF interconnect, DMDx Pamola custom RF loadboard/ interface.
        //   First type with highest priority is returned as topFactory for current system config.        
        static LoadboardFactoryItf *topFactory();
        virtual int priority() { return -1; } // Non-System generic Rf Loadboard does not control priority (-1). 
        virtual UTL::RF_AUTOCAL_TYPE probe(const std::string &partNum) { return _lbType; }
        virtual LB_MAIN *create(const std::string &partNum) { return create(); }
        virtual LB_MAIN *create() = 0;  // Create is called on factory to create the loadboard on the head.

        const LTXC::Cosmos::PooledString &name() const { return _strName; }
        const LTXC::Cosmos::PooledString &partNumber() const { return _strPartNumber; }

        // Disallowed copies of any type.
        LoadboardFactoryItf(LoadboardFactoryItf const &) = delete;
        LoadboardFactoryItf &operator=(LoadboardFactoryItf const &) = delete;
    };
    
    template <class T> class LoadboardFactory : public LoadboardFactoryItf {
    public:
        LoadboardFactory(const char *lbName, const char *lbPartNum, UTL::RF_AUTOCAL_TYPE lbType=UTL::RF_AUTOCAL_OTHER):
            LoadboardFactoryItf(LTXC::Cosmos::PooledString(lbName), LTXC::Cosmos::PooledString(lbPartNum), lbType) {}
        ~LoadboardFactory() {}

        T *create() { 
            return new T(); 
        }

        // Disallowed copies of any type.
        LoadboardFactory(const LoadboardFactory&) = delete;
        LoadboardFactory &operator=(const LoadboardFactory&) = delete;
    };

    //-----------------------------------------------------------------------------
    //-----------------------------------------------------------------------------
    // RF Loadboard baseclass elements, all implemented as Noop virtual classes.
    //-----------------------------------------------------------------------------
    class LB_DIO { // Not sure what this does.
    protected:
        virtual void _forceCompileErrorIfNotDefined() = 0; // Helper to find all places subclassing this object.
    public:
        LB_DIO() {}
        virtual ~LB_DIO() {}
        virtual bool Active(void) { return false; }
        virtual bool Open()       { return false; }
        virtual void Close() = 0; // Force subclass definition.
        virtual void Write(int port, int value) {}
        virtual bool ConnectDevice(const std::string&) { return false; }
        LB_DIO(const LB_DIO&) = delete; // No copies
        LB_DIO &operator=(const LB_DIO&) = delete; // No assignement
    };

    //-----------------------------------------------------------------------------
    class LB_FACTORS { // Loadboard cal factors.
    protected:
        virtual void _forceCompileErrorIfNotDefined() = 0; // Helper to find all places subclassing this object.
    public:
        LB_FACTORS() {} 
        virtual ~LB_FACTORS() {}
        virtual bool Init(const std::string&, const std::vector<UTL::RF_AUTOCAL_CONNECT_MODE>&, 
                          const std::vector< std::pair<int,int> >&, int firstPort, int numPorts) = 0; // Force subclass definiton.
        virtual SPFrequencies GetCharacterization(UTL::RF_AUTOCAL_CONNECT_MODE mode, int* numCharFactors, int port1, int port2 = -1) {
            return GetCharacterization(mode, numCharFactors, port1, port2, -1.0, -1.0);
        }
        virtual SPFrequencies GetCharacterization(UTL::RF_AUTOCAL_CONNECT_MODE, int* numCharFactors, int port1, int port2, double f1, double f2) {
            if (numCharFactors) *numCharFactors = 0;
            return SPFrequencies::nullList();
        }
        virtual int GetCharacterizationNumPoints(UTL::RF_AUTOCAL_CONNECT_MODE, int* num_factors, int port1, int port2, double f1, double f2) {
            return 0;
        }

        LB_FACTORS(const LB_FACTORS&) = delete; // No copies
        LB_FACTORS &operator=(const LB_FACTORS&) = delete; // No assignment
    };

    //-----------------------------------------------------------------------------
    class LB_ENR { // Loadboard Noise source
    protected:
        virtual void _forceCompileErrorIfNotDefined() = 0; // Helper to find all places subclassing this object.
    public:
        LB_ENR() {}
        virtual ~LB_ENR() {}
        virtual bool   Load(const std::string&) = 0; // Force subclass definition.
        virtual double GetENR(double) const     { return -1e230; }
        const std::string& GetSN() const; // Default returns empty string. 
    };

    //-----------------------------------------------------------------------------
    class LB_ENRSPARAMETERS { // Noise source control.
    protected:
        virtual void _forceCompileErrorIfNotDefined() = 0; // Helper to find all places subclassing this object.
    public:
        LB_ENRSPARAMETERS() {} 
        virtual ~LB_ENRSPARAMETERS() {}
        virtual bool Init(const std::string&) = 0; // Force subclass definition
        virtual SPFrequencies GetCharacterization() { return GetCharacterization(-1.0); }
        virtual SPFrequencies GetCharacterization(double freq) { return SPFrequencies::nullList(); }

        LB_ENRSPARAMETERS(const LB_ENRSPARAMETERS&) = delete; // No copies
        LB_ENRSPARAMETERS &operator=(const LB_ENRSPARAMETERS&) = delete; // No assignment
    };

    //-----------------------------------------------------------------------------
    class LB_INFO { // Contains Loadboard Info read from Flash
    protected:
        virtual void _forceCompileErrorIfNotDefined() = 0; // Helper to find all places subclassing this object.
    public:
        LB_INFO() {}
        virtual ~LB_INFO() {}
        virtual bool Close() = 0; // Force subclass definition.
        virtual bool Open(const std::string &fileName) { return false; }
        virtual bool Backup() { return false; }
        virtual void Dump() {}
        virtual const std::string& Get(const std::string &key); // Returns empty string.
        virtual bool Read() { return false; }
        virtual bool Set(const std::string &key, const std::string &val) { return false; }
        virtual bool Write() { return false; }
        LB_INFO(const LB_INFO&) = delete; // No copies
        LB_INFO &operator=(const LB_INFO&) = delete; // No assignment
    };

    //-----------------------------------------------------------------------------
    class LB_METER { // RF Power meter.
    protected:
        virtual void _forceCompileErrorIfNotDefined() = 0; // Helper to find all places subclassing this object.
    public:
        LB_METER() {}
        virtual ~LB_METER() {}
        virtual void Close() = 0; // Force subclass definition.
        virtual bool Open(const std::string& sNum1, const std::string &sNum2="") { return false; }
        virtual bool Read(double& result, int index=0) { result = -1e230; return false; }
        virtual bool Measure(double level, double frequency, int index = 0) { return false; }
        virtual bool Measure(double level, double frequency, int averages, double aperture, int index = 0) { return false; }
        virtual bool Zero() { return false; }
        virtual bool Initiated() { return false; }
        LB_METER(const LB_METER&) = delete; // No copies
        LB_METER &operator=(const LB_METER&) = delete; // No assignment
    };

    //-----------------------------------------------------------------------------
    class LB_SOURCE { // RF LO type Source Generator 
    protected:
        virtual void _forceCompileErrorIfNotDefined() = 0; // Helper to find all places subclassing this object.
    public:
        LB_SOURCE() {}
        virtual ~LB_SOURCE() {}
        virtual int SerialNumber() { return 0; }
        virtual bool Open(bool msg = true)  { return false; }
        virtual bool Close(bool msg = true) =0; // Force subclass definition.
        virtual bool SetFrequency(double frequency)   { return false; }
        virtual bool SetPowerLevel(double powerlevel) { return false; }
        virtual bool SetRFOn(bool on)  { return false; }
        LB_SOURCE(const LB_SOURCE&) = delete; // No copies
        LB_SOURCE &operator=(const LB_SOURCE&) = delete; // No copies
    };

    //-----------------------------------------------------------------------------
    class LB_SWITCHES {	 // RF Switch matrix control for loadboard.
    protected:
        virtual void _forceCompileErrorIfNotDefined() = 0; // Helper to find all places subclassing this object.
    public:
        LB_SWITCHES() {}
        virtual ~LB_SWITCHES() {}
        virtual void Connect(UTL::RF_AUTOCAL_CONNECT_MODE, int portA, int portB = 0) {}
        virtual void LoadContactCounts() {}
        virtual void StoreContactCounts() {}
        virtual void EndConnections() = 0; // Force subclass definition.
        virtual void Init(LB_DIO&, LB_INFO&) {}
        virtual bool IsValid(int portA, int portB) { return false; }
        virtual void SetNoisePower(bool noisePowerOn) {}
        virtual void StartConnections() {}
        virtual void PrepareToZeroMeters() {}
        virtual std::vector<int> Transitions() { std::vector<int> x; return x; }
        LB_SWITCHES(const LB_SWITCHES&) = delete; // No copies
        LB_SWITCHES &operator=(const LB_SWITCHES&) = delete; // No assignment
    };
    //-----------------------------------------------------------------------------
}
