#pragma once

#include <UnisonDriver.h>

namespace REDDRAGON {

static const double EXTERNAL_RF_MULTIPLEXER_DELAY = 4e-3; // Pickering RF multiplexer settling time

class UTL_REDDRAGON_PR_AWG_EXTERNAL: public UTL_PROPERTY_BOOL_S
{
public:
    UTL_REDDRAGON_PR_AWG_EXTERNAL(UTL_RF_PR property_id,
            UTL_PROPERTY_DESCRIPTION description);
    virtual ~UTL_REDDRAGON_PR_AWG_EXTERNAL();

    void Write(const BoolS& value);
};
}
