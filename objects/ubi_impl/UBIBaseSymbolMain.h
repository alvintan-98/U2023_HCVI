#pragma once
#include "uipc/UipcLocalServer.h"

namespace LTXC {

namespace UBI {
//
// This API is called by the core component and the signature can only be
// changed in a long term release.
    void Initialize();

    //
    // Utlrt uses this class to instantiate a local server to serve the
    // main API.
    class UBILocalServer : public LTXC::Uipc::LocalServer {
    public:
        static UBILocalServer &instance();

    private:
        UBILocalServer() : LTXC::Uipc::LocalServer(){};
    };
}
}

