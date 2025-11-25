#pragma once
#include <vector>
#include <string>
#include "UNO_DeviceSetup.h"
#include "UTLDeviceSetupSupport.h"

class UNO_DeviceSetup;
struct UNO_DeviceSetupRow;
class TestFlatten;
class TestIdentifyBlocks;
class TestTrimDuplicates;
class TestPropertyBlocks;
class TestSet;
class TestExecute;
class TestResolve;

namespace DeviceSetupResolve {
    typedef std::vector<std::pair<DeviceSetupLookup::TaskCategory, std::vector<std::string>>> PropertyBlocks;

    class PerFlowNodeBlock;

    class PerFlowNodeRow
    {
    public:
        PerFlowNodeRow(const PerFlowNodeBlock&      parent,
                       LTXC::TransactionCounterShm& transactionCount,
                       const std::string&           rowTag);
        bool                            rebuild();
        const std::string&              getTag() const;
        const std::string&              getTaskName() const;
        DeviceSetupLookup::TaskCategory    getCategory() const;
        const UTL::PinML&               getPins() const;
        const UTL::BasicVar&            getValue();
        Expr const*                     getValueExpr() { return valueExpression; }
        bool                            getIsRtv() const;
        const std::string&              getContext() const;
        uint64_t                        getTransactionCount() const;
        LTXC::TransactionCounterShm&    getTransactionCounter() { return transactionCounter; }
        const LTXC::TransactionTracker& getTransactionTracker() const { return transactionTracker; }

    private:
        const PerFlowNodeBlock&      parent;
        std::string                  rowTag;
        std::string                  taskName;
        DeviceSetupLookup::TaskCategory taskCategory;
        UTL::PinML                   pins;
        UTL::BasicVar                value;
        LTXC::TransactionTracker     transactionTracker; // Tracks the corresponding row counter.
        LTXC::TransactionCounterShm& transactionCounter;
        bool                         isRtv;
        std::string                  context;
        Expr*                        valueExpression;

        bool exprToBasicVar();
    };
    typedef std::shared_ptr<PerFlowNodeRow> PerFlowNodeRowPtr;

    class PerFlowNodeCache;
    typedef bool (*PerFlowNodeLoadFunction)(const UTL::PinML&, const UTL_DeviceSetupStruct&);

    class PerFlowNodeBlock
    {
    public:
        PerFlowNodeBlock(const PerFlowNodeCache&      parent,
                         LTXC::TransactionCounterShm& transactionCount,
                         int                          blockIndex);
        bool                                  rebuild();
        int                                   getProperty() const;
        const UTL::PinML&                     getPins() const;
        const std::vector<PerFlowNodeRowPtr>& getPerFlowNodeRows() const;
        int                                   getBlockIndex() const;
        int                                   getBlockId() const;
        const PerFlowNodeCache&               getParent() const;
        PerFlowNodeLoadFunction               getPerFlowNodeLoadFunction() const;
        uint64_t                              getUniqueId() const;
        uint64_t                              getTransactionCount() const;
        LTXC::TransactionCounterShm&          getTransactionCounter() { return transactionCounter; }
        const LTXC::TransactionTracker&       getTransactionTracker() const;
        bool                                  getHasRtv() const;
        int                                   getRowIndex() const;

    private:
        const int                      blockIndex;
        int                            blockId;
        int                            property;
        UTL::PinML                     pins;
        std::vector<PerFlowNodeRowPtr> perFlowNodeRows;
        LTXC::TransactionTracker       transactionTracker; // Tracks the corresponding block counter.
        LTXC::TransactionCounterShm&   transactionCounter;
        const PerFlowNodeCache&        parent;
        LTXC::TransactionCounterShm*   transactionCount;
        PerFlowNodeLoadFunction        perFlowNodeLoadFunction;
        uint64_t                       uniqueId;
        bool                           hasRtv;
        int                            rowIndex; // index into top level DeviceSetup of the last row of this block
    };
    typedef std::shared_ptr<PerFlowNodeBlock> PerFlowNodeBlockPtr;

    struct DeviceSetupStructCache
    {
        UTL_DeviceSetupStruct      deviceSetupStruct;
        bool                    hasRtv;
        PerFlowNodeLoadFunction loadFunction;
        std::string             taskCategoryLoadString;
        UTL::PinML              pins;
        int                     rowIndex; // index into top level DeviceSetup of the last row of this block
    };

    class PerFlowNodeCache
    {
    public:
        PerFlowNodeCache(const UNO_DeviceSetup&          parent,
                         LTXC::TransactionCounterShm& transactionCount);
        bool                              rebuild();
        int                               getNumPerFlowNodeBlocks() const;
        const PerFlowNodeBlock&           getPerFlowNodeBlock(size_t index) const;
        const UNO_DeviceSetup&               getParent() const;
        std::vector<DeviceSetupStructCache>& getDeviceSetupStructCache();
        void                              addDeviceSetupStruct(
                                         const UTL_DeviceSetupStruct& deviceSetupStruct);
        bool getHasRtv();
        const LTXC::TransactionTracker& getTransactionTracker() const { return transactionTracker; }

    private:
        LTXC::TransactionTracker         transactionTracker; // Tracks the global counter.
        std::vector<PerFlowNodeBlockPtr> perFlowNodeBlocks;
        const UNO_DeviceSetup&              parent;
        std::vector<DeviceSetupStructCache> deviceSetupStructCache;
        bool                             hasRtv;

        // For unit tests.
        friend class ::TestResolve;
    };
    typedef std::shared_ptr<PerFlowNodeCache> PerFlowNodeCachePtr;

    class DeviceSetupResolver
    {
    public:
        DeviceSetupResolver() = delete;
        DeviceSetupResolver(UNO_DeviceSetup& deviceSetup)
            : deviceSetup(deviceSetup)
            , hasRtv(false)
        {
        }

        // Send all the UTL_DeviceSetupTasks to the drivers during ExecPrep
        bool prepDrivers();

        // Tell the drivers to execute their caches
        bool execDrivers();

    private:
        // IN VIRTUAL MEMORY
        UNO_DeviceSetup&                      deviceSetup;
        std::map<int, PerFlowNodeCachePtr> perFlowNodeCache;
        bool                               hasRtv;

        // For unit tests.
        friend class ::TestFlatten;
        friend class ::TestIdentifyBlocks;
        friend class ::TestTrimDuplicates;
        friend class ::TestPropertyBlocks;
        friend class ::TestSet;
        friend class ::TestExecute;
        friend class ::TestResolve;
    };

    bool                                               setTaskCategoryFunction(DeviceSetupLookup::TaskCategory, PerFlowNodeLoadFunction);
    extern std::map<std::string, UTL_DeviceSetupTaskEnum> taskNameToTaskEnum;
} // namespace DeviceSetupResolve
