#include "/vobs/src/encryption/EncryptionInterface.h"
#include "stgcore/licensing/client/Licensing.h"
#include "stgcore/licensing/client/details/CompileTime.h"
#include <memory>

namespace stgcore { namespace MotifInternals {

    namespace {
        std::shared_ptr<Licensing::CountedCheckout> & checkout()
        {
            static std::shared_ptr<Licensing::CountedCheckout> instance;
            return instance;
        }
    }

    // Init the licensing UIPC server and Encryption key server:
    bool StartCL()
    {
        stgcore::Encryption::StartClient();



        Encryption::SetLicenseCheckoutCallback([&](bool development) {
            std::string feature;
            if (development)
                feature = Licensing::details::obfuscate("Encrypt-Dev").str();
            else
                feature = Licensing::details::obfuscate("Encrypt-Prod").str();

            checkout() = std::make_shared<Licensing::CountedCheckout>(feature);
            return true;
        });

        return true;
    }
    bool dummy = StartCL();
}}
