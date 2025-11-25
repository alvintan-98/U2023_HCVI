#include <stdexcept>
#include <iostream>

#include "xt-c/include/FlcLicensing.h"
#include "xt-c/include/FlcLicenseManager.h"
#include "stgcore/licensing/server/fxe/details/IdentityClient.h"

namespace
{
    struct Error
    {
        Error() : ref()
        {
            FlcErrorCreate(&ref);
        }
        ~Error()
        {
            if (ref) FlcErrorDelete(&ref);
        }
        void process()
        {
            std::string msg = FlcErrorGetMessage(ref) ? : "";
            throw std::runtime_error(msg);
        }
        FlcErrorRef ref;
    };
    struct LicensingManager
    {
        LicensingManager() : error(), manager()
        {
            if (!FlcLicensingCreate(
                &manager, identity_data, sizeof(identity_data),
                NULL,
                NULL, error.ref))
                error.process();

            FlcSetVmDetectionEnabled(manager, false, error.ref);
        }

        ~LicensingManager()
        {
            if (manager) FlcLicensingDelete(&manager, error.ref);
        }
        Error error;
        FlcLicensingRef manager;
    };
    struct HostId
    {
        HostId(LicensingManager & manager) : manager(manager)
        {
            if (!FlcGetHostIds(manager.manager, &ref, manager.error.ref))
                manager.error.process();
        }
        std::string getHostId() const
        {
            std::string ret;
            FlcUInt32 idCount = 0;
            FlcHostIdsGetIdCount(ref, &idCount, NULL);

            for (FlcUInt32 index = 0; index < idCount; index++)
            {
                FlcInt32 idType = 0;
                const FlcChar * idValue = NULL;

                FlcHostIdsGetId(ref, index, &idType, &idValue, NULL);
                if (idType != FLC_HOSTID_TYPE_ETHERNET)
                    continue;
                ret = idValue;
                break;
            }
            return ret;
        }
        ~HostId()
        {
            if (ref) FlcHostIdsDelete(&ref, manager.error.ref);
        }
        LicensingManager & manager;
        FlcHostIdsRef ref;
    };

}

int main(void)
{
    try
    {
        LicensingManager manager;
        HostId hostId { manager };
        std::string id = hostId.getHostId();
        if (!id.empty())
            std::cout << "HOSTID=\"" << id << "\"\n";
        else
            throw std::runtime_error("Could not determine the hostid.");
    }
    catch(std::exception & ex)
    {
        std::cerr << "Error: " << ex.what() << "\n";
        return 1;
    }

    return 0;
}
