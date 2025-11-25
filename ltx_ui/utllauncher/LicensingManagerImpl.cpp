#include "LicensingManagerImpl.h"
#include "stgcore/licensing/client/Licensing.h"

using namespace LTXC::Uii;
using namespace std;

string LicensingManagerImpl::CheckoutFeature(string && name) 
{
    return stgcore::Licensing::CheckoutSWLic(name).value;
}

void LicensingManagerImpl::CheckinFeature(string && id) 
{
    stgcore::Licensing::ReleaseCheckout(stgcore::Licensing::checkout_id_type{id});
}
  
bool LicensingManagerImpl::TestCheckout(string && id) 
{
    return stgcore::Licensing::GetCheckoutStatus(stgcore::Licensing::checkout_id_type{id});
}

uint32_t LicensingManagerImpl::GetNumberKeysAvailable(string && feature)
{
    return stgcore::Licensing::NumberOfKeysAvailable(feature);
}
