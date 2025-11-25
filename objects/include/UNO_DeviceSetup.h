#pragma once
#include <vector>
#include <string>
#include "BaseStatusObj.hxx"
#include "symtab.hxx"
#include "Chrptr1dArray.hxx"
#include "Pgid.hxx"
#include "UTLErrorHandler.hxx"
#include "UNO_DeviceSetupTasks.h"
#include "TransactionCounter.h"
#include "PinVars.h"
#include "BasicVarInterface.h"
#include "UTL_ModelInterface.h"
#include "Profiler/Region_Timer.hxx"
#include "Profiler/ProfilerTimer.hxx"

// Forward declaration for classes in UNO_DeviceSetupResolve.h.  This breaks
// circular header includes.
namespace DeviceSetupResolve {
    class DeviceSetupResolver;
    class PerFlowNodeCache;
    class PerFlowNodeBlock;
    class PerFlowNodeRow;
}
typedef std::vector<std::pair<DeviceSetupLookup::TaskCategory, std::vector<std::string>>> PropertyBlocks;

// struct for ancestor communications
struct DeviceSetupStatusData : public EVO_StatusData
{
    DeviceSetupStatusData() :
        EVO_StatusData(EVO_StatusData::DeviceSetupStatusData)
        , isStructureChange(false)
        , isCacheRebuilt(false)
        , isValueChange(false)
        , obj(nullptr)
    {
    }
    DeviceSetupStatusData(DeviceSetupStatusData const& other) :
        EVO_StatusData(EVO_StatusData::DeviceSetupStatusData)
        , isStructureChange(other.isStructureChange)
        , isCacheRebuilt(other.isCacheRebuilt)
        , isValueChange(other.isValueChange)
        , obj(other.obj)
        , rowTag(other.rowTag)
    {
    }
    bool isStructureChange;
    bool isCacheRebuilt;
    bool isValueChange;
    std::string rowTag;
    BaseStatusObj* obj;
};

// SetupID is a unique identifier taking into account
// - Flow Node
// - Setup Block
// SetupID is used by the drivers to manage their caches
typedef uint64_t SetupID;

enum class UNO_DeviceSetupRowField
{
    Tag = 0,
    Task,
    Pins,
    Value,
    Comment
};

class UNO_DeviceSetup;
typedef BaseSharedShm1D<UNO_DeviceSetup> UNO_DeviceSetupArray;

struct UNO_DeviceSetupRow : public BaseSharedObject
{
    UNO_DeviceSetupRow();
    UNO_DeviceSetupRow(const UNO_DeviceSetupRow& row, const UNO_DeviceSetup& parent);
    ~UNO_DeviceSetupRow();
    UNO_DeviceSetupRow(const UNO_DeviceSetupRow&) = delete;
    UNO_DeviceSetupRow& operator=(const UNO_DeviceSetupRow&) = delete;

    const char* getTag() const { return tag.GetStringSafe(); }
    const char* getTask() const { return task.GetStringSafe(); }
    const char* getComment() const { return comment.GetStringSafe(); }
    Expr*       getPins() const { return pins.dref(); }
    Expr*       getValue() const { return value.dref(); }

    Expr* createPinsExpr(const UNO_DeviceSetup& parent, Expr* src = nullptr);
    Expr* createValueExpr(const UNO_DeviceSetup& parent, Expr* src = nullptr);

    sm_chrptr tag;
    sm_chrptr task;
    ExprPtr   pins;
    ExprPtr   value;
    sm_chrptr comment;
};



typedef BaseSharedShm1D<LTXC::TransactionCounterShm> TransactionCounterArray;

struct SetupCacheBlock : public BaseSharedObject
{
    SetupCacheBlock(int blkId, DeviceSetupLookup::TaskCategory cat);
    ~SetupCacheBlock();
    SetupCacheBlock(const SetupCacheBlock&) = delete;
    SetupCacheBlock& operator=(const SetupCacheBlock&) = delete;

    std::string              GetLastRowTag() const;
    std::vector<std::string> getRowTags() const;

    int                          property;         // Idriver property
    int                          blockId;          // probably just the index of this block
    EV_Pgid                      pgid;             // union of all pins the the rows of this block. This is the idriver pins parameter
    ShmStringArray               rowTags;          // row references (in the form tag.tag...)
    TransactionCounterArray      rowTagsTC;        // transaction count of the matching row of rowTags
    bool                         hasRTV;           // True if any expression in the rows is runtime variant
    LTXC::TransactionCounterShm  transactionCount; // Increment when any row expression changes
    DeviceSetupLookup::TaskCategory taskCategory;

    int getNumTags() const;

private:
    int getNumTagsTC() const;
};

typedef BaseSymbolShmP<UNO_DeviceSetup>     UNO_DeviceSetupPtr;
typedef BaseSharedShm1D<UNO_DeviceSetupRow> UNO_DeviceSetupRowArray;
typedef BaseSharedShm1D<SetupCacheBlock> SetupCacheBlockArray;

class UNO_DeviceSetup : public BaseSymbol
{
public:
    enum UIEvent
    {
        VALUE_CHANGED,
        STRUCTURE_CHANGED,
        CACHE_REBUILT      // resolve was done rebuilding the global cache
    };

    UNO_DeviceSetup();
    UNO_DeviceSetup(const char* name);
    UNO_DeviceSetup(const UNO_DeviceSetup& setup);
    UNO_DeviceSetup& operator=(const UNO_DeviceSetup&) = delete;

    int getNumRows() const;

    // All changes go through these functions which will update the dirty flags
    bool setCell(int row, UNO_DeviceSetupRowField field, std::string const& value, bool fromGui = false);
    bool insertRow(int row = -1, std::string const& taskValue = "", bool fromGui = false);                  // insert row at index, -1 for append to end
    bool deleteRow(int row, bool fromGui = false); // delete row at index

    std::string const getCell(int row, UNO_DeviceSetupRowField field, ev_ExprDisplayMode mode = ev_ShowExpr) const;
    const char* const getCellCstr(int row, UNO_DeviceSetupRowField field, ev_ExprDisplayMode mode = ev_ShowExpr) const;
    // Cell expression can be modified directly because we should get a SetExprChange notification
    Expr* getCellExpr(int row, UNO_DeviceSetupRowField field) const;

    Expr* createRowPinsExpr(int row, Expr* src = nullptr);
    Expr* createRowValueExpr(int row, Expr* src = nullptr);
    void  processRowObject(int row); // for ObjectProcessor

    // Block API - Blocks are the individual execution blocks of the setup
    int getNumBlocks() const;
    // Get the row tag for the first row of the block, this is where the breakpoint is displayed
    std::string GetLastBlockRow(int blockIndex) const;
    // Get all row tags for the block. This is how we know what tasks are in the block
    std::vector<std::string> allBlockRows(int blockIndex) const;
    // Get const row pointer to ensure data is not editable
    const UNO_DeviceSetupRow* getRowConst(int row) const;
    const UNO_DeviceSetupRow* findRowConst(const std::string& tag) const;
    const std::vector<std::string> flattenDeviceSetup(const std::string& currentTag = "", bool fromGui=false);
    void miniExecPrepForBreakpoints();

    // Parent/Grandparent accessor methods.
    UTL_UTest* GetUTest();
    UUT_Block* GetBlock();

    bool IsAnonymous();

protected:
    ~UNO_DeviceSetup();

    // Note: Need to update flow walk to call ExecProc / Execute as setup objects
    // Note: These two functions are only defined in PHASE_EXEC_LIB
#ifdef PHASE_EXEC_LIB
    virtual boolean ExecPrep__vtl();
    virtual boolean Execute__vtl();
#endif

    // Update dirty flags when expression value changes
    virtual void SetExprChange__vtl(const EVO_Status& status, const Expr* expr);
    virtual void SetAncChange__vtl(BaseStatusObj*    obj,
                                   const EVO_Status& status,
                                   EVO_StatusData*   data);
    virtual void DebugDump__vtl(FILE* file, unsigned int indent, const char* select) const;
    virtual void AddAncestor__vtl(const BaseStatusObj*);
    virtual void DelAncestor__vtl(const BaseStatusObj*);

private:
    // Accessor methods.
    DeviceSetupResolve::DeviceSetupResolver* resolver();
    UNO_DeviceSetupRow const*                getRowByTag(std::string const& rowTag) const;
    int                                      getRowIndexByTag(std::string const& rowTag) const;
    UNO_DeviceSetupRow* getRow(int row) const;
    SetupCacheBlock* getBlock(int blockIndex) const;
    UNO_DeviceSetupRow* findRow(const std::string& tag) const;
    UNO_DeviceSetup*                         getDeviceSetup(const UNO_DeviceSetupRow& row) const;
    void                                     getTopAncestors(std::set<BaseStatusObj*>& topAncs);
    void                                     getFullTagNames(std::set<std::string>& tags, const std::string& parentTag, const UNO_DeviceSetup* setup, const std::string& rowTag);
    const char*                              GetDisplayName__vtl() const override;
    std::vector<BaseStatusObj*>              getTestGroupAncs() const;

    // Mutators.
    bool             updateTag(UNO_DeviceSetupRow& row, const std::string& tag);
    bool             updateTask(UNO_DeviceSetupRow& row, const std::string& task);
    bool             updateValue(UNO_DeviceSetupRow& row, const std::string& value);
    void             deleteAnc(UNO_DeviceSetupRow& row);
    // void                                     incTCAndNotifyAncestors(UIEvent event = VALUE_CHANGED, const std::string& = "", bool fromGui = false, BaseStatusObj* obj = nullptr);
    void                                     notifyChange(UIEvent event, std::string const& rowTag = "");
    void                                     setDeviceSetupName();
    void                                     updatePins(UNO_DeviceSetupRow& row, const std::string& pinsValue);

    // Validators.
    bool                                     validateObject(UNO_DeviceSetupRow& row, BaseSymbol* newObj, const std::string& value, bool checkCurrent = true);
    bool             hasCircularDependency(const BaseSymbol* setup);
    bool                                     rowsAreNonNull() const;

    // Global cache support functions.
    bool                                     resolve(bool fromGui=false);
    std::vector<std::vector<std::string>>    identifySyncPointBlocks(const std::vector<std::string>& flatRows, bool fromGui=false);
    bool                                     taskIsSyncPoint(const std::string& tagName, bool fromGui=false);
    bool                                     trimDuplicates(std::vector<std::vector<std::string>>& syncPointBlocks, bool fromGui=false);
    PropertyBlocks                           identifyPropertyBlocks(std::vector<std::vector<std::string>>& syncPointBlocks, bool fromGui=false);
    bool                                     populateSetupCache(PropertyBlocks const& propertyBlocks, bool fromGui=false);
    bool                                     taskRequiresPins(const std::string& tagName, bool fromGui=false);


    // Internal data members.
    UNO_DeviceSetupRowArray                  rows; // array of DeviceSetupRow
    SetupCacheBlockArray                     setupCache;
    LTXC::TransactionCounterShm              structureTC;   // Global transaction count, increment when we need to rebuild the cache
    LTXC::TransactionCounterShm              valueTC;   // Global transaction count, increment when we need to rerun the driver prep
    LTXC::TransactionTrackerShm              needCacheRebuildTracker; // set to transactionCount when we build the cache
    LTXC::TransactionTrackerShm              needDriverPrepTracker;
    LTXC::TransactionTrackerShm              guiResolveTracker;
    int                                      nextBlockId;
    mutable sm_chrptr                        displayNameString;  // holder for the result of GetDisplayName so we can return it as char*
    bool                                     inDestruct;

    DeviceSetupResolve::DeviceSetupResolver* deviceSetupResolver;

    // For the resolver
    friend class DeviceSetupResolve::PerFlowNodeRow;
    friend class DeviceSetupResolve::PerFlowNodeBlock;
    friend class DeviceSetupResolve::PerFlowNodeCache;
    friend class DeviceSetupResolve::DeviceSetupResolver;

    // For unit tests.
    friend class TestFlatten;
    friend class TestIdentifyBlocks;
    friend class TestTrimDuplicates;
    friend class TestPropertyBlocks;
    friend class TestSet;
    friend class TestExecute;
    friend class TestIncremental;
    friend class TestResolve;
    friend class TestOverlap;
    friend class TestUpdateValue;
};
