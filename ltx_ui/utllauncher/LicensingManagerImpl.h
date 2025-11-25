#include "uxi/TesterHost.h"

struct LicensingManagerImpl : public LTXC::Uii::LicensingManagerServant
{
    std::string CheckoutFeature(std::string && name) override;
    void CheckinFeature(std::string && id) override;
    bool TestCheckout(std::string && id) override;
    uint32_t GetNumberKeysAvailable(std::string && feature) override;
};
