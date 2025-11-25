#include <vector>
#include <set>
#include <unordered_map>
#include <unordered_set>
#include "symtab.hxx"
#include "UNO_TestGroup.hxx"
#include "PatSetup.hxx"
#include "EVO_Spec.hxx"
#include "UTL_UTest.h"
#include "UTL_LimitTable.h"
#include "UNO_WaveformTable.h"
#include "PrivacyEnum.h"
#include "DerivedPrivacy.h"

using Privacy = stgcore::Privacy;

namespace {
    struct BlockData
    {
        BaseSymbol* testGroup;
        UUT_Block*  block;

        bool operator<(const BlockData &other) const
        { return testGroup < other.testGroup ||
                (testGroup == other.testGroup && block < other.block); }
    };

    struct PrivacyData
    {
        Privacy                               defaultPrivacy;
        std::unordered_map<BaseSymbol*, bool> updated;
        std::unordered_set<BaseSymbol*>       patSetupPrivates;
        bool                                  privateOnly;
        BaseSymbol*                           privateTestGroup;
        std::unordered_map<BaseSymbol*, std::set<BlockData>> blockData;
    };

    // public privacy only objects
    std::set<ev_type> publicOnly = { EV_BIN, EV_BIN_MAP, EV_NEW_FLOW };

    // top level objects which get the derived from the default.
    // EV_TEST_OPTIONS = OperatorVariable
    std::set<ev_type> topLevel = { EV_APPL_LIB, EV_LIMIT_TABLE, EV_MARGIN, EV_TEST_OPTIONS };

    // hierarchical objects which get the derived from parents.
    // if no parents, get it from the default.
    std::set<ev_type> hierarchical = { EV_AXIS,
                                       EV_FUNCTION_CALL,
                                       EV_LEVELS,
                                       EV_MASK,
                                       EV_PAT_SETUP,
                                       EV_SHARED_FLOWNODE,
                                       EV_SHARED_SUBFLOW,
                                       EV_SHMOO,
                                       EV_SPEC,
                                       EV_TESTGROUP,
                                       EV_CTESTGROUP,
                                       EV_TI_PATTERN,
                                       EV_UWAVEFORM_TABLE,
                                       EV_DEVICE_SETUP };

    std::set<ev_type> supported;

    void buildSupportedTypes()
    {
        if (supported.empty())
        {
            supported = hierarchical;
            supported.insert(topLevel.begin(), topLevel.end());
        }
    }

    inline bool validPrivateType(ev_type type)
    {
        return (hierarchical.count(type) > 0 || topLevel.count(type) > 0);
    }

    bool supportedAncType(ev_type type, ev_type objType)
    {
        // supported ancestor types
        switch (objType)
        {
            case EV_TESTGROUP:
            case EV_CTESTGROUP:
                return (type == EV_SHARED_SUBFLOW);
            case EV_SHARED_SUBFLOW:
                return (type == EV_SHARED_FLOWNODE);
            default:
                break;
        }
        return true;
    }

    void initSubs(UNO_TestGroup *testGrp, Privacy privacy)
    {
        UTL_UTest* utest = testGrp->GetTestGroupExecObj();
        if (!utest)
            return;

        // update test blocks
        int num = utest->GetNumBlocks();
        for (int idx = 0; idx < num; ++idx)
        {
            UUT_Block* block = utest->GetBlock(idx);
            if (!block)
                continue;

            auto userPriv = block->GetUserPrivacy();
            stgcore::Privacy derivedPrivacy = (userPriv == Privacy::Inherit ? privacy : userPriv);
            block->SetDerivedPrivacy(derivedPrivacy);

            if (!block->GetIsSureTest())
                continue;
            UNO_DeviceSetup* entrySetup = block->GetDeviceSetup();
            UNO_DeviceSetup* exitSetup = block->GetExit();
            if (entrySetup)
                entrySetup->SetDerivedPrivacy(derivedPrivacy);
            if (exitSetup)
                exitSetup->SetDerivedPrivacy(derivedPrivacy);
        }
    }

    void initSubs(UTL_LimitTable *limitTbl, Privacy privacy)
    {
        // update limit structs
        int numGrps = limitTbl->GetNumGroups();
        for (int gIdx = 0; gIdx < numGrps; ++gIdx)
        {
            LimitTableGroup *grp = limitTbl->GetGroup(gIdx);
            if (!grp)
                continue;

            int num = grp->GetNumLimits();
            for (int idx = 0; idx < num; ++idx)
            {
                UTL_LimitStruct *limit = grp->GetLimit(idx);
                if (limit)
                {
                    auto userPriv = limit->GetUserPrivacy();
                    limit->SetDerivedPrivacy(userPriv == Privacy::Inherit ? privacy : userPriv);
                }
            }
        }
    }

    void initSubs(ev_type type, BaseSymbol* obj, Privacy privacy)
    {
        switch (type)
        {
            case EV_TESTGROUP:
                initSubs(static_cast<UNO_TestGroup*>(obj), privacy);
                break;

            case EV_LIMIT_TABLE:
                initSubs(static_cast<UTL_LimitTable*>(obj), privacy);
                break;

            default:
                break;
        }
    }

    // check if any user privacy of sub object is private
    bool hasPrivateSub(std::vector<BaseSymbol*>& objects)
    {
        for (auto obj: objects)
        {
            switch (obj->GetType())
            {
            case EV_TESTGROUP:
            {
                UTL_UTest* utest = static_cast<UNO_TestGroup*>(obj)->GetTestGroupExecObj();
                if (utest && utest->HasPrivateUserPrivacyBlock())
                    return true;
                break;
            }
            case EV_LIMIT_TABLE:
            {
                UTL_LimitTable* limitTbl = static_cast<UTL_LimitTable*>(obj);
                if (limitTbl && limitTbl->HasPrivateUserPrivacyBlock())
                    return true;
                break;
            }
            default:
                break;
            }
        }
        return false;
    }

    // put complicated logic here, not in BaseSymbol class
    void setSymbolPrivacyTrail(BaseSymbol* object, BaseSymbol* parent, UUT_Block* block = nullptr)
    {
        if (!object) return;

        std::vector<PrivacyTrailAppendInfo> appendVec;
        BaseSymbol* inheritFrom = NULL;
        if (block)
        {
            if (block->GetUserPrivacy() == stgcore::Privacy::Inherit)
            {
                inheritFrom = parent;
                appendVec.emplace_back(parent);
            }
            appendVec.emplace_back(block);
        }
        else if (parent)
        {
            inheritFrom = parent;
            // don't append the shared flownode parent of a shared  subflow (makes trail confusing for user)
            if (object->GetType() != EV_SHARED_SUBFLOW || parent->GetType() != EV_SHARED_FLOWNODE)
                appendVec.emplace_back(parent);
        }

        // now set the trail
        object->SetDerivedPrivacyTrail(inheritFrom, appendVec);
    }

    bool updateDerived(BaseSymbol* obj, Privacy privacy, PrivacyData& data,
                       BaseSymbol* parent = nullptr, UUT_Block* block = nullptr)
    {
        if (data.privateOnly && privacy != Privacy::Private)
            return false;

        // already updated
        auto itr = data.updated.find(obj);
        if (itr != data.updated.end())
            return itr->second;

        obj->SetDerivedPrivacy(privacy);
        initSubs(obj->GetType(), obj, privacy);

        bool isPrivate = (privacy == Privacy::Private);
        data.updated.emplace(obj, isPrivate);
        setSymbolPrivacyTrail(obj, parent, block); // copy parent's trail and append parent

        if (isPrivate)
        {
            switch (obj->GetType())
            {
                case EV_PAT_SETUP:
                    data.patSetupPrivates.insert(obj);
                    break;
                case EV_TESTGROUP:
                case EV_CTESTGROUP:
                    if (!data.privateTestGroup)
                        data.privateTestGroup = obj;
                    break;
                default:
                    break;
            }
        }

        return isPrivate;
    }

    bool isEntryExitObject(BaseStatusObj* anc, const BaseSymbol* obj)
    {
        auto test = static_cast<EVO_Test*>(anc);
        std::vector<evt_object_type> types = { EVT_ON_ENTRY, EVT_ON_EXIT };
        for (auto type: types)
        {
            int num = test->GetNumOfSetupObjects(type);
            for (int idx = 0; idx < num; ++idx)
            {
                if (test->GetSetupObject(type, idx) == obj)
                    return true;
            }
        }
        return false;
    }

    std::set<BaseSymbol*> filterValidTypes(std::set<BaseStatusObj*>& ancestors, BaseSymbol* obj)
    {
        // filter to valid object types
        ev_type objType = obj->GetType();
        std::set<BaseSymbol*> filtered;
        for (auto anc : ancestors)
        {
            ev_type type = anc->GetType();
            if (validPrivateType(type)) // type supports inherit
            {
                if (supportedAncType(type, objType)) // type 
                    filtered.insert(static_cast<BaseSymbol*>(anc));
                continue;
            }

            // get the parent for some internal objects
            BaseSymbol *parent = nullptr;
            switch (type)
            {
                case EV_UTEST: // Entry/Exit/Mask/... has EVO_Test ancestor
                    // don't add if deviceSetup is not in entry or exit objects
                    // it will be added from test blocks
                    if (objType == EV_DEVICE_SETUP && !isEntryExitObject(anc, obj))
                        continue;
                case EV_CTEST:
                    parent = static_cast<EVO_Test*>(anc)->GetTestGroupSharedFlowNodeParent();
                    break;
                case EV_SUBFLOW:
                    parent = static_cast<EVO_SubFlow*>(anc)->GetSharedSubFlow();
                    break;
                default:
                    break;
            }
            if (parent && parent != obj)
                filtered.insert(parent);
        }

        switch (objType)
        {
            case EV_TESTGROUP: // add inherit from objects
            {
                UNO_TestGroup* inherit = static_cast<UNO_TestGroup*>(obj)->GetInheritsFrom();
                if (inherit)
                    filtered.insert(inherit);
                break;
            }
            case EV_UWAVEFORM_TABLE: // add inherit from objects
            {
                std::set<BaseSymbol*> inherits = static_cast<UNO_WaveformTable*>(obj)->GetInheritsFrom();
                if (!inherits.empty())
                    filtered.insert(inherits.begin(), inherits.end());
                break;
            }
            case EV_MASK: // add specs
            {
                auto mask = static_cast<EVO_Mask*>(obj);
                int num = mask->NumberOfSpecs();
                for (int idx = 0; idx < num; ++idx)
                {
                    auto spec = const_cast<EVO_Spec*>(mask->GetSpec(idx));
                    if (spec)
                        filtered.insert(spec);
                }
                break;
            }
            default:
                break;
        }
        return filtered;
    }

    bool calculateDerived(BaseSymbol* obj, PrivacyData& data)
    {
        // get ancestors and filter to valid object types
        std::set<BaseStatusObj*> uniqueAncs = obj->GetUniqueAncestors();
        std::set<BaseSymbol*>    ancestors  = filterValidTypes(uniqueAncs, obj);

        // set to the default if no supported type ancestors
        if (ancestors.empty() && data.blockData.count(obj) == 0)
            return updateDerived(obj, data.defaultPrivacy, data);

        // check if any direct ancestor is private
        std::set<BaseSymbol*> inheritAncs;
        for (auto anc : ancestors)
        {
            // anc derived is already set
            auto itr = data.updated.find(anc);
            if (itr != data.updated.end())
            {
                if (itr->second) // derived is private
                    return updateDerived(obj, Privacy::Private, data, anc);
                continue;
            }

            if (anc->GetDerivedPrivacy() == Privacy::Private)
                return updateDerived(obj, Privacy::Private, data, anc);

            switch (anc->GetUserPrivacy())
            {
                case Privacy::Private:
                    return updateDerived(obj, Privacy::Private, data, anc);
                case Privacy::Inherit:
                    inheritAncs.insert(anc);
                    break;
                default:
                    break;
            }
        }

        // process inherit ancestors
        for (auto anc : inheritAncs)
        {
            // found private ancestor
            if (calculateDerived(anc, data))
                return updateDerived(obj, Privacy::Private, data, anc);
        }

        // check test block ancestors
        auto bItr = data.blockData.find(obj);
        if (bItr != data.blockData.end())
        {
            std::set<const BlockData*> inheritBlkAncs;
            for (auto& blk: bItr->second)
            {
                if (data.updated.count(blk.testGroup) > 0)
                {
                    if (blk.block->GetDerivedPrivacy() == Privacy::Private)
                        return updateDerived(obj, Privacy::Private, data, blk.testGroup, blk.block);
                    continue;
                }

                if (blk.block->GetDerivedPrivacy() == Privacy::Private)
                    return updateDerived(obj, Privacy::Private, data, blk.testGroup, blk.block);

                switch (blk.block->GetUserPrivacy())
                {
                    case Privacy::Private:
                        return updateDerived(obj, Privacy::Private, data, blk.testGroup, blk.block);
                    case Privacy::Inherit:
                        inheritBlkAncs.insert(&blk);
                        break;
                    default:
                        break;
                }
            }

            // process inherit ancestors
            for (auto bAnc : inheritBlkAncs)
            {
                calculateDerived(bAnc->testGroup, data);
                if (bAnc->block->GetDerivedPrivacy() == Privacy::Private)
                    return updateDerived(obj, Privacy::Private, data, bAnc->testGroup, bAnc->block);
            }
        }

        // no private ancestor found
        if (ancestors.empty())
        {
            auto& blk = *bItr->second.begin();
            return updateDerived(obj, Privacy::Public, data, blk.testGroup, blk.block);
        }
        return updateDerived(obj, Privacy::Public, data, *ancestors.begin());
    }

    void processPatSetups(PrivacyData& data, std::unordered_set<BaseSymbol*> postObjects)
    {
        bool hasNewPrivate = false;
        std::unordered_set<const BaseSymbol*> processed;
        for (auto& obj : data.patSetupPrivates)
        {
            if (processed.count(obj) > 0) // already processed
                continue;

            // update all pattern setups in the same namespace
            auto psetup = static_cast<EVO_PatSetup*>(obj);
            std::vector<const EVO_PatSetup*> psetups = psetup->GetNamespacePatSetups(true);
            processed.insert(psetups.begin(), psetups.end());
            for (auto sym: psetups)
            {
                auto psobj = const_cast<EVO_PatSetup*>(sym);
                if (psobj->GetDerivedPrivacy() == Privacy::Private)
                    continue;

                hasNewPrivate = true;
                psobj->SetDerivedPrivacy(Privacy::Private);
                setSymbolPrivacyTrail(psobj, psetup);
            }
        }

        // process for patsetups changed to private
        if (hasNewPrivate)
        {
            data.updated.clear();
            data.privateOnly = true;
            for (auto obj: postObjects)
            {
                if (data.updated.find(obj) == data.updated.end())
                    calculateDerived(obj, data);
            }
        }
    }

    void addBlockData(BaseSymbol* deviceSetup, Expr* arg, BaseSymbol* obj, UUT_Block* block, 
                      std::set<BaseSymbol*> &inherits, PrivacyData& data)
    {
        if (!deviceSetup && !arg)
            return;

        BaseSymbol* refObj = (deviceSetup ?: arg->GetObjectRefValue().dref());
        if (!refObj || inherits.count(refObj) == 0)
            return;

        auto itr = data.blockData.find(refObj);
        if (itr == data.blockData.end())
        {
            std::set<BlockData> blocks;
            blocks.emplace(BlockData{obj, block});
            data.blockData.emplace(refObj, blocks);
        }
        else
            itr->second.emplace(BlockData{obj, block});
    }

    void buildBlockReferences(std::unordered_set<BaseSymbol*> &testGroups,
                              std::set<BaseSymbol*> &inherits, PrivacyData& data)
    {
        for (auto obj: testGroups)
        {
            UTL_UTest* test = static_cast<EVO_SharedFlowNode*>(obj)->GetTestGroupExecObj();
            if (!test)
                continue;

            int numBlocks = test->GetNumBlocks(false);
            for (int bIdx = 0; bIdx < numBlocks; ++bIdx)
            {
                UUT_Block* block = test->GetBlock(bIdx);
                if (!block)
                    continue;

                auto deviceSetup = block->GetDeviceSetup();
                if (deviceSetup && block->GetIsSureTest())
                    addBlockData(deviceSetup, nullptr, obj, block, inherits, data);
                auto exitSetup = block->GetExit();
                if (exitSetup && block->GetIsSureTest())
                    addBlockData(exitSetup, nullptr, obj, block, inherits, data);
                int numArgs = block->GetNumArgs();
                for (int aIdx = 0; aIdx < numArgs; ++aIdx)
                {
                    if (block->ArgIsExpr(aIdx))
                        addBlockData(nullptr, block->GetArg(aIdx), obj, block, inherits, data);
                    else if (block->ArgIsArray(aIdx))
                    {
                        int len = block->GetArgArrayLen(aIdx);
                        for (int lIdx = 0; lIdx < len; ++lIdx)
                            addBlockData(nullptr, block->GetArg(aIdx, lIdx), obj, block, inherits, data);
                    }
                }
            }
        }
    }
}


namespace UTL
{
    void CalculateDerivedPrivacy()
    {
        // build types that are supported and need to update the derived privacy
        buildSupportedTypes();

        // get all objects including anonymous for inline objects
        std::vector<BaseSymbol*> objects = EV_GetObjectPtrVector(EV_NOTHING, nullptr, true);

        PrivacyData data;
        data.defaultPrivacy   = EV_CURTP->GetPrivacyDefault();
        data.privateOnly      = false;
        data.privateTestGroup = nullptr;
        bool hasPrivate       = false;

        std::unordered_set<BaseSymbol*> testGroups;

        // find inherit privacy objects and set the derived privacy of public and top level objects
        std::set<BaseSymbol*> inherits;
        for (auto obj: objects)
        {
            ev_type type = obj->GetType();
            if (supported.count(type) == 0) // type not supported
                continue;
            if (type == EV_TESTGROUP) // For blocks and block arg expr, not really for CTESTGROUP
                testGroups.insert(obj);

            switch (obj->GetUserPrivacy())
            {
                case Privacy::Inherit:
                    if (topLevel.count(type) > 0)  // use default
                    {
                        updateDerived(obj, data.defaultPrivacy, data);
                        if (!hasPrivate && data.defaultPrivacy == Privacy::Private)
                            hasPrivate = true;
                    }
                    else // hierarchical
                    {
                        inherits.insert(obj);
                        obj->SetDerivedPrivacy(Privacy::Public);
                        obj->ClearDerivedPrivacyTrail();
                        if (type == EV_TESTGROUP)
                            initSubs(type, obj, Privacy::Public);
                    }
                    break;

                case Privacy::Private:
                    hasPrivate = true;
                    obj->SetDerivedPrivacy(Privacy::Private);
                    obj->ClearDerivedPrivacyTrail();
                    initSubs(type, obj, Privacy::Private);
                    if (!data.privateTestGroup && (obj->GetType() == EV_TESTGROUP || obj->GetType() == EV_CTESTGROUP))
                        data.privateTestGroup = obj;
                    break;

                default: // Public
                    obj->SetDerivedPrivacy(Privacy::Public);
                    obj->ClearDerivedPrivacyTrail();
                    initSubs(type, obj, Privacy::Public);
                    break;
            }
        }

        // find objects referenced in test blocks
        buildBlockReferences(testGroups, inherits, data);

        // for post process
        std::unordered_set<BaseSymbol*> postPatSetups;
        std::unordered_set<BaseSymbol*> postSpecs;
        std::unordered_set<BaseSymbol*> postMasks;

        // set the derived privacy of hierarchical objects
        for (auto obj : inherits)
        {
            // if not updated yet
            if (data.updated.find(obj) == data.updated.end())
                calculateDerived(obj, data);

            if (obj->GetDerivedPrivacy() == Privacy::Private)
                continue;

            // add to post object list if not private
            switch (obj->GetType())
            {
                case EV_PAT_SETUP:
                case EV_UWAVEFORM_TABLE:
                case EV_TI_PATTERN:
                    postPatSetups.insert(obj);
                    break;
                case EV_SPEC:
                    postSpecs.insert(obj);
                    break;
                case EV_MASK:
                    postMasks.insert(obj);
                    break;
                default:
                    break;
            }
        }

        // process patsetup namespace
        if (!postPatSetups.empty())
            processPatSetups(data, postPatSetups);

        // set all inherit specs to private if any testgroup is private
        if (data.privateTestGroup && !postSpecs.empty())
        {
            data.updated.clear();
            data.privateOnly = true;
            for (auto obj: postSpecs)
                updateDerived(obj, Privacy::Private, data, data.privateTestGroup);

            // process masks for specs changed to private
            for (auto obj: postMasks)
                calculateDerived(obj, data);
        }

        // update global private flag
        EV_CURTP->SetHasPrivatePrivacy((hasPrivate || hasPrivateSub(objects)) ? 1 : 0);

        // notify tools
        EV_CURTP->GlobalUpdate();
    }

    const std::set<ev_type>& GetPublicTypes()       { return publicOnly; }
    const std::set<ev_type>& GetTopLevelTypes()     { return topLevel; }
    const std::set<ev_type>& GetHierarchicalTypes() { return hierarchical; }
}
