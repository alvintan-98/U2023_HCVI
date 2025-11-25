#pragma once

////////////////////////////////////////////////////////////////////////////////
//  TMU physical driver for AT1x on Diamondx.
////////////////////////////////////////////////////////////////////////////////

#include <map>
#include "UnisonDriver.h"

namespace AT1x_MTX
{
#define UTL_ERR_UNSUPPORTED_API UTL_ERR_INVALID_PARAMETER

#define instrument "AT1x"
extern UTL_DELAY_MANAGER *delayMgr;
extern UTL_PROPERTY_MANAGER *propMgr;
extern UTL_DRIVER *driverInstance;
char const DRIVER_NAME[] = "at1x_mtx";

typedef std::map<int, std::pair<UTL::StringS, UTL::StringS> > PinPairs;
extern PinPairs pinPairs;

////////////////////////////////////////////////////////////////////////////////
//
class MTX_DRIVER: public UTL_DRIVER
{
public:
    MTX_DRIVER();

    void SetBoardIDs(std::vector<UTL_BOARD_ENTRY>& crate_board_info, bool &OkayToUnload);
    void Initialize(UTL_DRIVER_MODE driver_mode);
    void InitializeUnsup(UTL_DRIVER_MODE driver_mode);
    void ProcessEvent(UTL_DRIVER_EVENT driver_event);
    void init();

    static int mHwType;
    static int mDigitalHwType;
    static int mDcHwType;
};

///////////////////////////////////////////////////////////////////////////////
//  AT1x_MTX a plugin idriver.  It is loaded by our instrument ConfigDriver.
class Factory: public UTL_DRIVER_MANAGER::PluginFactory<MTX_DRIVER>
{
public:
    Factory();
    ~Factory();
};

///////////////////////////////////////////////////////////////////////////////
//
class MTX_PR_PATH_CONNECT: public UTL_PROPERTY_STRUCT_PINML
{
public:
    MTX_PR_PATH_CONNECT();
    bool Validate(const utl_IPinML& pins, UTL_GENERIC_STRUCT const &value) const;
    void Write(const utl_IPinML& pins1, UTL_GENERIC_STRUCT const &value);
    void Read(const utl_IPinML& pins1, UTL_GENERIC_STRUCT &value);
};

///////////////////////////////////////////////////////////////////////////////
//
class MTX_PR_LEAF_OPEN_CLOSE: public UTL_PROPERTY_STRUCT_PINML
{
public:
    MTX_PR_LEAF_OPEN_CLOSE();
    bool Validate(const utl_IPinML& pins, UTL_GENERIC_STRUCT const &value) const;
    void Write(const utl_IPinML& pins, UTL_GENERIC_STRUCT const &value);
    void Read(const utl_IPinML& pins1, UTL_GENERIC_STRUCT &value);
};

///////////////////////////////////////////////////////////////////////////////
//
class MTX_PR_INITIALIZE: public UTL_PROPERTY_INT_PINML
{
public:

    MTX_PR_INITIALIZE();
    void Write(const utl_IPinML& pins, const int& value);
};

}
