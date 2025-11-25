#pragma once
/*************************************************************************\
* (c) Copyright 2017-2017 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// helios.h
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SYNOPSIS:
// The physical SERDES (HELIOS) instrument driver 
//
// IMPLEMENTATION:
// HELIOS_IDRIVER in managed by the UTL driver managers and used by the generic SERDES driver.
// Base class overides below, all implementation in helios_driver.cpp.
//
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------
#include "UnisonDriver.h"
#include "config/phx_hsi1x/HeliosGlobals.h"

// Constraints
const double HELIOS_LEVEL_MIN ( -static_cast<double>(UTL_VOID_VALUE) );
const double HELIOS_LEVEL_MAX ( static_cast<double>(UTL_VOID_VALUE) );
const double HELIOS_LEVEL_DEFAULT ( HELIOS_LEVEL_MAX );
const double HELIOS_LEVEL_RESOLUTION ( LTXC::Helios::UTL_HELIOS_LEVEL_RESOLUTION );
const double HELIOS_VCOM_MIN ( 0.0 );
const double HELIOS_VCOM_MAX ( 1.2 );
const double HELIOS_VCOM_DEFAULT ( 0.65 );
const double HELIOS_VSWING_MIN ( LTXC::Helios::UTL_HELIOS_VSWING_MIN );
const double HELIOS_VSWING_MAX ( LTXC::Helios::UTL_HELIOS_VSWING_MAX );
const double HELIOS_VSWING_DEFAULT ( HELIOS_VSWING_MIN );
const double HELIOS_EMPHASIS_MIN ( -1.0 );
const double HELIOS_EMPHASIS_MAX ( +1.0 );
const double HELIOS_EMPHASIS_DEFAULT ( 0.0 );
const double HELIOS_EMPHASIS_POST_TAP1_MIN ( -1.0 );
const double HELIOS_EMPHASIS_POST_TAP1_MAX (  0.0 );
const double HELIOS_EMPHASIS_POST_TAP1_DEFAULT ( 0.0 );
const double HELIOS_EMPHASIS_POST_TAP2_MIN ( -1.0 );
const double HELIOS_EMPHASIS_POST_TAP2_MAX ( +1.0 );
const double HELIOS_EMPHASIS_POST_TAP2_DEFAULT ( 0.0 );
const double HELIOS_EQUALIZATION_MIN ( 0.0 );
const double HELIOS_EQUALIZATION_MAX ( 1.0 );
const double HELIOS_EQUALIZATION_DEFAULT ( HELIOS_EQUALIZATION_MIN );
const double HELIOS_EQUALIZATION_STEPS ( 16 );
const double HELIOS_EQUALIZATION_DCGAIN_MIN ( 1.0 );
const double HELIOS_EQUALIZATION_DCGAIN_MAX ( 5.0 );
const double HELIOS_EQUALIZATION_DCGAIN_DEFAULT ( HELIOS_EQUALIZATION_DCGAIN_MIN );
const double HELIOS_EQUALIZATION_DCGAIN_STEPS ( 5 );
const double HELIOS_VOD_MIN ( -0.55 );
const double HELIOS_VOD_MAX ( +0.55 );
const double HELIOS_VOD_DEFAULT ( 0.0 );
const double HELIOS_JITTER_AMP_MIN ( 0.0 );
const double HELIOS_JITTER_AMP_MAX ( 1.0 );
const double HELIOS_JITTER_AMP_DEFAULT ( HELIOS_JITTER_AMP_MIN );
const double HELIOS_JITTER_FREQ_MIN ( 100.0 );
const double HELIOS_JITTER_FREQ_MAX ( 80.0e6 );
const double HELIOS_JITTER_FREQ_DEFAULT ( HELIOS_JITTER_FREQ_MIN );
const double HELIOS_RAND_JITTER_MIN ( 0.0 );
const double HELIOS_RAND_JITTER_MAX ( 1.0 );
const double HELIOS_RAND_JITTER_DEFAULT ( HELIOS_RAND_JITTER_MIN );
const double HELIOS_DRIVE_OFFSET_DEFAULT ( 0.0 );

const int HELIOS_COARSE_DELAY_MIN ( -768 );        // maximum HW delay for coarse control (provides the greatest user delay (reverse logic)
const int HELIOS_COARSE_DELAY_MAX ( +768 );        // minimum HW delay for coarse control (provides the least user delay (reverse logic)
const int HELIOS_COARSE_DELAY_USER_DEFAULT ( 0 );  // minimum (and default) USER delay; user delay of "zero" results in hardeare delay of +768 (user-delay + 768)

const int HELIOS_FINE_DELAY_MIN ( -300000 );       // minimum HW delay for fine control
const int HELIOS_FINE_DELAY_MAX ( +300000 );       // maximum HW delay for fine control
const int HELIOS_FINE_DELAY_USER_DEFAULT ( 0 );    // minimum (and default) USER delay, user delay of "zero" results in hardware delay of -300000 (user-delay - 300000)

const int HELIOS_EYE_MEASURE_NUM_TEST_POINTS_MAX ( 6 );
const double HELIOS_EYE_MEASURE_TIME_MIN ( 0.0 );   
const double HELIOS_EYE_MEASURE_TIME_MAX ( 1.0 ); 
const double HELIOS_EYE_MEASURE_TIME_RESOLUTION ( 1e-15 );

namespace LTXC {

    enum HeliosDriverType {
        Hsi1xDriver,
        Hsi2xDriver  
    };

    const double HELIOS_MIN_DATA_RATE (400.0e6);   // 400.0Mb min data rate
    const double HELIOS_MAX_DATA_RATE  (12.8e9);   //  12.8Gb max data rate

    // ------------------------------------------------------------------------------
    // Cache indexer for the Helios instrument.
    //  Lane indexer for 32 items.
    class HeliosLaneIndexer : public UTL_PROPERTY_PINBASE_INDEXER {
        const UTL_RESOURCE_DESCRIPTOR &_rsrcDescr;
    protected:
        virtual int _divider() const { return Helios::NUM_DUTCHANNELS_PER_LANE; }
    public:
        HeliosLaneIndexer(const UTL_RESOURCE_DESCRIPTOR &r): _rsrcDescr(r) {}
        ~HeliosLaneIndexer() {}

        int GetPinInstance(const utl_PinSRec &ps) const {
            return ps.GetInstance() / _divider();
        }

        int GetNumInstances(int) const {
            return _rsrcDescr.GetResourceNum() / _divider();
        }

    private: // Disallow copies of any kind;
        HeliosLaneIndexer(const HeliosLaneIndexer&);
        HeliosLaneIndexer &operator=(const HeliosLaneIndexer&);
    };

    // Connect indexer for Tx & Rx per Lane (64 items).
    class HeliosTxRxIndexer : public HeliosLaneIndexer {
        int _divider() const { return 2; }
    public:
        HeliosTxRxIndexer(const UTL_RESOURCE_DESCRIPTOR &r): HeliosLaneIndexer(r) {}
        ~HeliosTxRxIndexer() {}
    };

    // Connect indexer for P & N per Lane (64 items).
    class HeliosPNIndexer : public HeliosLaneIndexer {
        int _divider() const { return 2; }
    public:
        HeliosPNIndexer(const UTL_RESOURCE_DESCRIPTOR &r): HeliosLaneIndexer(r) {}
        ~HeliosPNIndexer() {}
    };

    // Instrument indexer for global (per-Instrument) items.
    class HeliosInstrIndexer : public HeliosLaneIndexer {
        int _divider() const { return Helios::MAX_DUTCHANNELS_PER_BOARD; }
    public:
        HeliosInstrIndexer(const UTL_RESOURCE_DESCRIPTOR &r): HeliosLaneIndexer(r) {}
        ~HeliosInstrIndexer() {}
    };

    // Instrument TX and RX indexer (2 items) for global (per-Instrument).
    class HeliosTxRxInstIndexer : public UTL_PROPERTY_PINBASE_INDEXER {
        const UTL_RESOURCE_DESCRIPTOR &_rsrcDescr;
    public:
        HeliosTxRxInstIndexer(const UTL_RESOURCE_DESCRIPTOR &r): _rsrcDescr(r) {}
        ~HeliosTxRxInstIndexer() {}

        int GetPinInstance(const utl_PinSRec &ps) const {
            int pinst (ps.GetInstance());
            int brd_val ((pinst % Helios::NUM_DUTCHANNELS_PER_LANE) / 2);  // TX = 0, RX = 1
            int brd_offset ((pinst) / (Helios::MAX_DUTCHANNELS_PER_BOARD));
            int val (brd_val + (brd_offset * 2)); // 2 indexes per board.
            // std::cout << "HeliosTxRxInstIndexer GetInstance: pin_inst: " << pinst << " index: " << val << std::endl;
            return val;
        }

        int GetNumInstances(int) const {
            int rsrc (_rsrcDescr.GetResourceNum());
            int val (rsrc /  (Helios::MAX_DUTCHANNELS_PER_BOARD / 2));  // 2 indexes per board
            // std::cout << "HeliosTxRxInstIndexer GetNumInstance: rsrc: " << rsrc << " index: " << val << std::endl;
            return val;
        }

    private: // Disallow copies of any kind;
        HeliosTxRxInstIndexer(const HeliosTxRxInstIndexer&);
        HeliosTxRxInstIndexer &operator=(const HeliosTxRxInstIndexer&);
    };

    class HELIOS_DRIVER : public UTL_DRIVER {
    protected:
        utl_HWAttr _hwAttr_All;
        utl_HWAttr _hwAttr_RX;
        utl_HWAttr _hwAttr_TX;

        int _txHWType;
        int _rxHWType;

        HeliosDriverType _heliosDriverType;

    public:
        HELIOS_DRIVER(
            const char *driverName, 
            const char *genericName,
            const char *driverVersion,
            UTL_DRIVER_TYPE driverType);
        ~HELIOS_DRIVER();

        // Initialize property cache
        void InitializeEntirePropertyCache();
        HeliosDriverType getHeliosDriverType() { return _heliosDriverType; }

        // Return a preconstructed HWAttr.
        const utl_HWAttr &getHWAttrAll() const { return _hwAttr_All; }
        const utl_HWAttr &getHWAttrRX()  const { return _hwAttr_RX; }
        const utl_HWAttr &getHWAttrTX()  const { return _hwAttr_TX; }

        // Return the HELIOS instument hardware type
        int GetTxHWType() const { return _txHWType; }
        int GetRxHWType() const { return _rxHWType; }

        // Cache indexers for individual properties to use.
        static const UTL_PROPERTY_PINBASE_INDEXER &GetLaneIndexer(); // per-Lane  (32per instrument)
        static const UTL_PROPERTY_PINBASE_INDEXER &GetTxRxIndexer(); // per-Tx/Rx (64per instrument)
        static const UTL_PROPERTY_PINBASE_INDEXER &GetTxRxInstIndexer(); // per-AllTx/AllRx (2per instrument)
        static const UTL_PROPERTY_PINBASE_INDEXER &GetPNIndexer(); // per-P/N (64per instrument)

        bool SetDataRate(const utl_IPinML &ipins, const FloatM1D &data_rate_values);
        bool GetDataRate(const utl_IPinML &ipins, FloatM1D &data_rate_values);

        void SetBertSyncErrThreshold(unsigned int value);
        unsigned int  GetBertSyncErrThreshold(); 

        double GetTimeout(); // Implemented in helios_misc.h

        bool CheckLicense(const std::string feature, const int numLicenses);

    protected:
        // register apps properties
        void InitializeTiming();
        void InitializeTrigger();
        void InitializeJitter();
        void InitializeEyeMeasure();
        void InitializeMisc();
        void InitializeDefineData();
        void InitializeCaptureAccess();  // Capture issues not-supported error.
        void InitializeRuntimeControl(); // Main execution engine is here.

        void CheckCalWarning(const PinML &pins);
        void CheckLaneLicense(const PinML &pins);
        static void ClearDriveOffsetUsage();

    private:
        // Disallow copies of any kind.
        HELIOS_DRIVER(const HELIOS_DRIVER&);
        HELIOS_DRIVER &operator=(const HELIOS_DRIVER&);
    };

    // The following typedefs and TxGroups class are for the eight groups of four TX Lanes.
    typedef std::pair<utl_PinSRec, double> SrecVal;
    typedef std::map<int, SrecVal> TxGroupVal;
    typedef std::pair<TxGroupVal::iterator, bool> TxGroupRet;

    class TxGroups
    {
    public:
        TxGroups() {}
        ~TxGroups() {}

        bool Submit(const utl_PinSRec& srec, const double val);
        void GetSRecVal(const utl_PinSRec& srec, utl_PinSRec& prevsrec, double &prevval);

    private:
        // The key for the maps below is defined as the following
        // bits 0-3  (4bits) is the group number.
        // bits 4-11 (8bits) is the slot number, up to 256.
        // other bits are not used so the slot number currently uses 28 bits.
        TxGroupVal txGroupVal;

    };

    class HeliosDriverMrg {
    public:
        virtual ~HeliosDriverMrg();
        static HeliosDriverMrg *getInstance();

        void setHeliosDriver(HeliosDriverType heliosDriverType, HELIOS_DRIVER *heliosDrv);
        HELIOS_DRIVER * getHeliosDriver(HeliosDriverType heliosDriverType);
        HELIOS_DRIVER * getHeliosDriver(const utl_IPinML & ipins);
        HELIOS_DRIVER * getHeliosDriver(const Core::Resource & rsrc);

    private:
        // Disallow copies, and allow only the getInstance member function to
        // create the singleton instance.
        HeliosDriverMrg();
        HeliosDriverMrg(const HeliosDriverMrg&);
        HeliosDriverMrg & operator=(const HeliosDriverMrg&);

        std::map<HeliosDriverType, HELIOS_DRIVER *> heliosDriverMap;
    };
}

