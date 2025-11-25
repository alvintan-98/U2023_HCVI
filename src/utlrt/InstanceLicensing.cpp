#include "InstanceLicensing.h"

#include <string>
#include <array>
#include <vector>
#include <memory>
#include <filesystem>

#include "ShmemMutex.h"
#include "TestProg.hxx"
#include "object_load.hxx"
#include "stgcore/licensing/server/InstanceContext.h"
#include "stgcore/licensing/client/Licensing.h"
#include "stgcore/licensing/server/Server.h"

namespace fs = std::filesystem;

namespace stgcore {
    UtlrtInstanceLicense::UtlrtInstanceLicense(size_t instances, size_t uniqueSlots)
    {
        // Do some compile time obfuscation where we can of the feature name:
        auto        obfuscatedInstancingText = stgcore::Licensing::details::obfuscate("INSTANCING-X");
        std::string obfuscatedFeature {obfuscatedInstancingText.obfuscated.begin(), obfuscatedInstancingText.obfuscated.end()};

        // We support upgrading from one instance count to another if a license is not found,
        // ie. if we are instancing X2 but the system only has X8 licenses, we'll try X2, X4, and X8.
        // INSTANCING-X2       Allows test program to utilize Instancing x2
        // INSTANCING-X4       Allows test program to utilize Instancing x2 and x4
        // INSTANCING-X8       Allows test program to utilize Instancing x2, x4, and x8

        auto   instanceRanges   = std::to_array<size_t>({2, 4, 8});
        size_t instanceRangeIdx = std::numeric_limits<size_t>::max();
        for (size_t it = 0; it < instanceRanges.size(); ++it)
        {
            if (instanceRanges[it] >= instances)
            {
                instanceRangeIdx = it;
                break;
            }
        }
        if (instanceRangeIdx == std::numeric_limits<size_t>::max())
            throw std::runtime_error("Instancing X" + std::to_string(instances) + " is not supported");

        for (auto& index : instanceRanges)
        {
            // Specify INSTANCING-X2/X4/X8 as features that must be logged:
            std::stringstream unobfuscatedName;
            unobfuscatedName << "INSTANCING-X" << index;
            stgcore::Licensing::AddLoggedFeature(unobfuscatedName.str());
        }

        // Build up the obfuscated feature names vector:
        std::vector<std::string> featuresToTry;
        for (; instanceRangeIdx < instanceRanges.size(); ++instanceRangeIdx)
        {
            std::string name     = obfuscatedFeature;
            std::string countStr = std::to_string(instanceRanges[instanceRangeIdx]);
            size_t      idx      = obfuscatedInstancingText.obfuscated.size();
            for (char c : countStr)
                name.push_back(stgcore::Licensing::details::obfuscate_char(c, idx++));
            featuresToTry.push_back(name);
        }

        auto checkoutFlags           = stgcore::Licensing::CountedCheckout::Flags {};
        checkoutFlags.count          = uniqueSlots;
        checkoutFlags.hardware       = true;
        checkoutFlags.detailedErrors = true;

        // do the checkout, it'll throw with a detailed error if it fails
        stgcore::Licensing::InstanceContext ctx {stgcore::Licensing::InstanceContext::Mode::PerSession};
        checkout = std::make_unique<stgcore::Licensing::CountedCheckout>(featuresToTry, checkoutFlags);
    }

    UtlrtInstanceLicense::~UtlrtInstanceLicense()
    {
    }
}