/*************************************************************************\
* (c) Copyright 2018 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "BusTypeController.h"

using namespace LTXC::ExtItf;
/** @cond */
namespace {
    const std::string EmptyReadReturn("");
    const InstanceNames EmptyTypeVector{};
    class NullBusTypeController : public BusTypeController {
    public:
        NullBusTypeController() : BusTypeController("") {}
        bool probe() { return false; }
        void findInstances(BusInstanceTable &busInstances) {};
        const std::string &read(const std::string &instance) { return EmptyReadReturn; }
        bool write( const std::string &instance
                  , const std::string &value) { return false; }
        bool writeConfig( const std::string &instance
                        , const configItem&) { return false; }
        int poll( const std::string &instanceName
                , const std::string &pollType
                , bool timeout) { return -1; }
        const InstanceNames getNames() const { return EmptyTypeVector; }
    };
    NullBusTypeController nullBusTypeController;
}
/** @endcond */
BusTypeController &BusTypeController::nullBusType() {
    return nullBusTypeController;
}

BusTypeController::~BusTypeController() {
}
