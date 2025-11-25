#pragma once
#include <memory>

namespace stgcore::Licensing {
    struct CountedCheckout;
}

#pragma GCC visibility push(hidden)
namespace stgcore {
    struct UtlrtInstanceLicense
    {
        UtlrtInstanceLicense(size_t instances, size_t uniqueSlots);
        ~UtlrtInstanceLicense();

    private:
        std::unique_ptr<stgcore::Licensing::CountedCheckout> checkout;
    };
}
#pragma GCC visibility pop
