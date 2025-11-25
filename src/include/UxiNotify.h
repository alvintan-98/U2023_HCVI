#pragma once

#include <future>

enum EVX_PROGRAM_STATE : uint32_t;

#pragma GCC visibility push(default)
namespace stgcore::uxi_impl {
    enum class ProductionNotifyEvent
    {
        LotEnded,
        WaferEnded,
        SummaryEnded,
        LastFlag, // Keep this at the end
    };

    void SendProductionNotifyEvent(ProductionNotifyEvent evt);
    std::future<void> WaitForProductionNotifyEvent(ProductionNotifyEvent evt);

    void SendStateNotifyEvent(EVX_PROGRAM_STATE evt);
    std::future<void> WaitForStateNotifyEvent(EVX_PROGRAM_STATE evt);
}
#pragma GCC visibility pop
