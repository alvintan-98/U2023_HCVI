#ifndef HSIO_TRIGGER_H
#define HSIO_TRIGGER_H

#include <UnisonDriver.h>


// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// *****************************************************************************
// Properties classes

//-------------------------------------------------------------------------------
// I.  Structure Properties
//
// HSIO_PR_TRIGGER_CONNECT()
class HSIO_PR_TRIGGER_CONNECT : public UTL_PROPERTY_STRUCT_PINML
{
public:
    HSIO_PR_TRIGGER_CONNECT (int /* maxResourcesPerModule */);
    ~HSIO_PR_TRIGGER_CONNECT();

    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
    void ResetTriggers();

private:
    bool connect_serdes_trigger (const utl_IPinML& pins, const StringS& triggerName, const IntM1D& syncLine);
    bool disconnect_serdes_trigger (const utl_IPinML& pins);

    // Access method for SD SyncLine cache
    int getSDSyncLine (int hsio_sd_index) const;
    void setSDSyncLine (int hsio_sd_index, int sync_line);

    // Consolidate the Triggers used per SD
    bool getTriggerSelects (int *trigger, int sd_sync_line0, int sd_sync_line1, bool displayError = true);

    // Sync Line connection cache per SD
    int *_SDSyncLine;
    int m_MaxSdPerSystem;

}; // class HSIO_PR_TRIGGER_CONNECT

//-------------------------------------------------------------------------------
// II. Individual Properties
//
// HSIO_PR_TRIGGER_STATUS()
class HSIO_PR_TRIGGER_STATUS: public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> {
public:
    HSIO_PR_TRIGGER_STATUS(int maxResourcesPerModule)
      : UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (UTL_SERDES_PR_TRIGGER_STATUS,
                                               (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY |
                                                                           UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                                           UTL_PROPERTY_WITHOUT_LOCAL_SS),
                                               maxResourcesPerModule,
                                               CONNECT_OFF)
    {
        AddConstraint(CONNECT_ON);
        AddConstraint(CONNECT_OFF);
    }
};

//-------------------------------------------------------------------------------
// HSIO_PR_TRIGGER_SYNCREF()
class HSIO_PR_TRIGGER_SYNCREF: public UTL_PROPERTY_STRING_PM1D {
public:
    HSIO_PR_TRIGGER_SYNCREF(int maxResourcesPerModule)
      : UTL_PROPERTY_STRING_PM1D (UTL_SERDES_PR_TRIGGER_SYNCREF,
                                  (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY |
                                                              UTL_PROPERTY_WITHOUT_VALIDATE |
                                                              UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                              UTL_PROPERTY_WITHOUT_LOCAL_SS),
                                  maxResourcesPerModule,
                                  "")
    {
        // Intentionally left blank
    }
};

//-------------------------------------------------------------------------------
// ---------------------------------------------------------------------------

#endif // #ifndef HSIO_TRIGGER_H
