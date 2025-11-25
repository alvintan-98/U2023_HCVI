#ifndef HSIO_MISC_H
#define HSIO_MISC_H

#include <UnisonDriver.h>

const double MIN_TIMEOUT(0.0);
const double MAX_TIMEOUT(120.0);
const double DEFAULT_TIMEOUT(1.0);

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// HSIO_PR_TIMEOUT()
// Sets the timeout value that is used when waiting on hardware.  This is cached
//   and doesn't reside in hardware.  Therefore, no read or write methods needed.
//
class HSIO_PR_TIMEOUT : public UTL_PROPERTY_FLOAT_S
{
   public:
      HSIO_PR_TIMEOUT (int /* maxResourcesPerModule */)
         : UTL_PROPERTY_FLOAT_S (UTL_SERDES_PR_TIMEOUT,
                                 (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY |
                                                             UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                             UTL_PROPERTY_WITHOUT_LOCAL_SS |
							     UTL_PROPERTY_WITH_CONCURRENT_CACHE),
                                 DEFAULT_TIMEOUT)
    {
        // Intentionally left blank
    }

    void GetConstraints (double& min, double& max) const
    {
        min = MIN_TIMEOUT;
        max = MAX_TIMEOUT;
    }

    void GetConstraints (int hwtype, double& min, double& max) const
    {
        min = MIN_TIMEOUT;
        max = MAX_TIMEOUT;
    }
};

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// HSIO_PR_RD_STATUS_CODE()
//
// Reads the error code status of the hardware.
class HSIO_PR_RD_STATUS_CODE : public UTL_PROPERTY_ENUM_PM1D<SERDES_STATUS_CODE>
{
public:
    HSIO_PR_RD_STATUS_CODE (int maxResourcesPerModule)
        : UTL_PROPERTY_ENUM_PM1D<SERDES_STATUS_CODE> (
                                   UTL_SERDES_PR_RD_STATUS_CODE,
                                   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_WRITE |
                                                               UTL_PROPERTY_WITHOUT_CACHE |
                                                               UTL_PROPERTY_WITHOUT_VALIDATE |
                                                               UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                               UTL_PROPERTY_WITHOUT_LOCAL_SS ),
                                   maxResourcesPerModule,
                                   SERDES_STATUS_NO_ERROR)

    {
        // Intentionally left blank
    }

     void Read (const utl_IPinML& pins, SerdesStatusM1D& value);

};

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// HSIO_PR_RD_ALARMS()
//
// Reads the current set of alarms for the given pins of the hardware.
class HSIO_PR_RD_ALARMS : public UTL_PROPERTY_ENUM_PM1D<SERDES_ALARMS>
{
public:
    HSIO_PR_RD_ALARMS (int maxResourcesPerModule)
        : UTL_PROPERTY_ENUM_PM1D<SERDES_ALARMS> (
                                   UTL_SERDES_PR_RD_ALARMS,
                                   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_WRITE |
                                                               UTL_PROPERTY_WITHOUT_VALIDATE |
                                                               UTL_PROPERTY_WITHOUT_CACHE |
                                                               UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                               UTL_PROPERTY_WITHOUT_LOCAL_SS ),
                                   maxResourcesPerModule,
                                   SERDES_ALARM_NONE)
    {
        // Intentionally left blank
    }

    void Read (const utl_IPinML& pins, SerdesAlarmsM1D& value);
}; // class HSIO_PR_RD_ALARMS

// ---------------------------------------------------------------------------!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
// ---------------------------------------------------------------------------
// HSIO_PR_RD_FAIL_COUNT()
//
// Reads the fail count for the given pins of the hardware.
class HSIO_PR_RD_FAIL_COUNTER : public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    HSIO_PR_RD_FAIL_COUNTER (int maxResourcesPerModule)
        : UTL_PROPERTY_UNSIGNED_PM1D (
                                   UTL_SERDES_PR_RD_FAIL_COUNTER,
                                   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_WRITE |
                                                               UTL_PROPERTY_WITHOUT_VALIDATE |
                                                               UTL_PROPERTY_WITHOUT_CACHE |
                                                               UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                               UTL_PROPERTY_WITHOUT_LOCAL_SS ),
                                   maxResourcesPerModule,
                                   0)
    {
        // Intentionally left blank
    }

    void Read (const utl_IPinML& pins, UnsignedM1D& value);
}; // class HSIO_PR_RD_FAIL_COUNT

//-------------------------------------------------------------------------------
// HSIO_PR_SEQUENCE_EXECUTED()
class HSIO_PR_SEQUENCE_EXECUTED: public UTL_PROPERTY_STRING_PM1D {
public:
    HSIO_PR_SEQUENCE_EXECUTED(int maxResourcesPerModule)
      : UTL_PROPERTY_STRING_PM1D (UTL_SERDES_PR_SEQUENCE_EXECUTED,
                                  (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY |
                                                              UTL_PROPERTY_WITHOUT_VALIDATE |
                                                              UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                              UTL_PROPERTY_WITHOUT_LOCAL_SS),
                                  maxResourcesPerModule,
                                  "")
    {
        // Intentionally left blank
    }
    void SetExecutedSequenceCache (const utl_IPinML& pins, const char * name);
};

// ---------------------------------------------------------------------------

enum HsioBoardMode {
    HSIO_BOARD_MODE_NONE,              // When no channels of the board is used
    HSIO_BOARD_MODE_PHY,               // When both TX and RX resource are used on any SD
    HSIO_BOARD_MODE_RCV,               // When only RX resources are used on any SD
    HSIO_BOARD_MODE_TRANS,             // When only TX resources are used on any SD
    HSIO_BOARD_MODE_RCV_DUPLEX,        // When RX resource are used on first SD and TX resources are used on second SD
    HSIO_BOARD_MODE_TRANS_DUPLEX       // When TX resource are used on first SD and RX resources are used on second SD
}; // enum HsioBoardMode

enum HsioSdMode {
    HSIO_SD_MODE_NONE,                  // When no channels of the SD is used
    HSIO_SD_MODE_PHY,                   // When both TX and RX resource are used on  SD
    HSIO_SD_MODE_RCV,                   // When only RX resources are used on SD
    HSIO_SD_MODE_TRANS,                 // When only TX resources are used on SD
}; // enum HsioSdMode

class HsioModeSelect {
public:
    static HsioModeSelect *getInstance ();
    static const char *getHsioModeName (const HsioBoardMode mode);

    void init ();
    void addPins (const utl_IPinML &iPins, const UTL::PintypeDirectionS &direction);
    void resolveBoardModes ();

    HsioSdMode getHsioSdMode (int sdIndex) const;
    void setHsioSdMode (int sdIndex, HsioSdMode sdMode);
    void computeSdMode();
    void HsioUpdateSdMode();
    bool isSdModeModified(int sdIndex) const;
    bool getResourceUsage (const int resInstance) const;

    void print () const;

private:
    static HsioModeSelect *instancePtr;

    int m_MaxPhysicalInstrumentsPerSystem;
    int m_MaxLapisPerSystem;
    int m_MaxResourcePerSystem;

    std::vector<const utl_PinSRec *>                      ResourcePinRecs;
    LTXC::Cosmos::BitMask                                 InstUsed;
    LTXC::Cosmos::BitMask                                 ResourceUsageList;   // saved copy of HsioResourceList to be used by driver to query for resource usage
    std::vector<UTL::PINTYPE_DIRECTION>                   ResourceDirection;
    std::vector<HsioBoardMode>                            BrdMode;
    std::vector<HsioSdMode>                               SdMode;
    std::vector<HsioSdMode>                               computedSdMode;

    HsioModeSelect ();
    HsioModeSelect (const HsioModeSelect &other);             // Copy constructor (not implemented)
    HsioModeSelect &operator= (const HsioModeSelect &other);  // Assignment operator (not implemented)
}; // class HsioModeSelect

// ---------------------------------------------------------------------------

#endif // #ifndef HSIO_MISC_H
