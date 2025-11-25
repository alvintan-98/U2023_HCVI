#include "rt/SubflowSyncPublisherImpl.h"
#include "UTL_ModelInterface.h"
#include <contextStack.hxx>
#include <mutex>
#include <boost/interprocess/sync/named_mutex.hpp>
#include <Unison.h>
#include <sstream>
#include <vector>
#include <functional>
#include <UTL_SerMapIter.h>
#include <UTL_SerMap.h>
#include <UTL_SerMapStruct.h>
#include <TestProg.hxx>
#include <Device.hxx>
#include <Profiler/ProfilerTimer.hxx>
#include "Ghost.hxx"


using namespace std;
using namespace UTL;
using namespace boost;

namespace {
    string getQualifiedLabel(const StringS& label)
    {
        std::stringstream labelStack;
        {
            int i = -1;
            ContextStackIterator ctxIter;
            for (BaseSymbol* node = ctxIter.startLoop(); node; node = ctxIter.nextEntry())
                labelStack << (++i ? ":" : "") << node->GetDisplayName();
        }
        // Subflow Alignments won't have blocks or labels - just nodes like above, so use different 
        // delim in case needed in future
        labelStack << ";" << (const char*)RunTime.GetActiveTestBlockName() << ";" << (const char*)label;
        return labelStack.str();
    }
    // This is the user readable string that is used for error messages
    string getContextString(const StringS& label)
    {
        std::stringstream labelStack;
        {
            int i = -1;
            ContextStackIterator ctxIter;
            for (BaseSymbol* node = ctxIter.startLoop(); node; node = ctxIter.nextEntry())
                labelStack << (++i ? ":" : "") << node->GetDisplayName();
        }
        // Subflow Alignments won't have blocks or labels - just nodes like above, so use different 
        // delim in case needed in future
        if (RunTime.GetActiveTestBlockName().Length() > 0)
            labelStack << ":" << RunTime.GetActiveTestBlockName();
        if (label.Length() > 0)
            labelStack << ":" << label;
        return labelStack.str();
    }
}

namespace UTL { 
    UTL_INSTANCE INSTANCE;
}

namespace {
    void ResetWithinInstanceBlock() {
        UTL_SetWithinInstanceBlock("", false);
    }
}

UTL_INSTANCE::UTL_INSTANCE()
{
    stgcore::GhostCallbacks::instance().registerEndExecutionCallback(ResetWithinInstanceBlock);
    stgcore::GhostCallbacks::instance().registerOnResetCallback(ResetWithinInstanceBlock);
}

UTL_INSTANCE::~UTL_INSTANCE() 
{}

BoolS UTL_INSTANCE::BeginSingleExecution(const StringS& Label)
{
    ProfilerTimer pt("UTL_INSTANCE::BeginSingleExecution", __FILE__, __LINE__, (const char*)Label);
    if (Label.Length() == 0)
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Label is required for INSTANCE.BeginSingleExecution");

    // bail immediately if not in Instancing
    if (!tr_sp || !tr_sp->isInstanced() || !tr_sp->isInstancedExecution())
        return true;
    stgcore::SubflowSync::reachedSyncPoint(getQualifiedLabel(Label), stgcore::SubflowSync::PointType::BeginSingleExecution, getContextString(Label));
    // special handling because current use-model allows Done to be executed by one or all instances
    // so only one instance goes into OneInstance ExecMode and waits at Done
    bool iAmChosen = stgcore::SubflowSync::waitAtSyncPoint();
    if (iAmChosen)
        UTL_SetWithinInstanceBlock((const char*)Label, true);
    return iAmChosen;
}

void UTL_INSTANCE::EndSingleExecution(const StringS& Label)
{
    ProfilerTimer pt("UTL_INSTANCE::EndSingleExecution", __FILE__, __LINE__, (const char*)Label);
    if (Label.Length() == 0)
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Label is required for INSTANCE.EndSingleExecution");

    // bail immediately if not in Instancing
    if (!tr_sp || !tr_sp->isInstanced() || !tr_sp->isInstancedExecution())
        return;
    if (UTL_GetWithinInstanceBlock()) // this is the serial instance that should release the others and clean itself
    {
        // release all instances
        stgcore::SubflowSync::reachedSyncPoint(getQualifiedLabel(Label), stgcore::SubflowSync::PointType::EndSingleExecution, getContextString(Label));
        // this instance waits until the End is processed which should release all instances
        stgcore::SubflowSync::waitAtSyncPoint();
        UTL_SetWithinInstanceBlock((const char*)Label, false);
    }
}

void UTL_INSTANCE::BeginSerialization(const StringS& Label)
{
    ProfilerTimer pt("UTL_INSTANCE::BeginSerialization", __FILE__, __LINE__, (const char*)Label);
    if (Label.Length() == 0)
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Label is required for INSTANCE.BeginSerialization");

    // bail immediately if not in Instancing
    if (!tr_sp || !tr_sp->isInstanced() || !tr_sp->isInstancedExecution())
        return;
    stgcore::SubflowSync::reachedSyncPoint(getQualifiedLabel(Label), stgcore::SubflowSync::PointType::BeginSerialization, getContextString(Label));
    // Instance waits for all instances to be at Serialize of this label then one will be released
    stgcore::SubflowSync::waitAtSyncPoint();
    UTL_SetWithinInstanceBlock((const char*)Label, true);
}


namespace {
    void AddInstance(vector<uint32_t> &instanceOrder, const UTL::Sites& activeSites, const vector<int32_t> &sitesToInstances, set<int32_t> &alreadyUsedInstances, const string &mapName, const int loopnum, stringstream &duperr, stringstream &multierr)
    {
        if (activeSites.GetNumSites() <= 0)
            return;
        else 
        {
            stringstream possibledup;
            // using set because we only want one occurrence of instance for multiple sites
            // have to convert to vector later for API, but this avoids finds
            set<int32_t> newLoop;
            int i = 0;
            for (auto it = activeSites.Begin(); !it.End(); ++it, ++i)
            {
                int32_t site = (int32_t)(*it);
                if (site < (int32_t)sitesToInstances.size())
                {
                    newLoop.insert(sitesToInstances[site]);
                }
                else
                {
                    UTL_ReportError(UTL_ERR_INVALID_SITE, "SerialMap contains Site unsupported by InstanceMap");
                    return;
                }
                if (alreadyUsedInstances.find(sitesToInstances[site]) != alreadyUsedInstances.end())
                    possibledup << "    Duplicate Loop(" << setw(2) << loopnum << "); Site(" << setw(4) << site << "); Instance(" << sitesToInstances[site] << ")\n";
            }
            uint32_t instanceMask(0);
            for (auto instance : newLoop)
            {
                instanceMask |= 0x1 << instance;
                alreadyUsedInstances.insert(instance);
            }

            if (instanceOrder.size() > 0 && instanceMask == instanceOrder.back())
                return; // same as last Instance, let user handle in SerIterMap

            if (!possibledup.str().empty())
            {
                if (duperr.str().empty())
                    duperr << "SerialMap " << mapName << " using Instance in more than one loop (not consecutive). This is not allowed.\n";
                duperr << possibledup.str();
            }
            else
            {
                instanceOrder.push_back(instanceMask);
            }
        }
    }
    vector<int32_t> getSitesToInstances(Loadboard *lb)
    {
        auto instanceMapSiteLists = lb->GetInstanceMapAsSiteLists();
        vector<int32_t> sitesToInstances(lb->GetMaxSite()+1, 0); // 0-based site to instance vector
        bool outOfRangeReported = false;
        for (int32_t instance = 0; instance < (int32_t)instanceMapSiteLists.size(); ++instance)
        {
            for (auto &site: instanceMapSiteLists[instance])
            {
                if (site > -1 && site < (int)sitesToInstances.size())
                {
                    sitesToInstances[site] = instance;
                }
                else if (!outOfRangeReported)
                {
                    UTL_ReportError(UTL_ERR_INVALID_SITE, "InstanceMap sites out of range for number of Adapterboard sites.");
                    outOfRangeReported = true;
                }
            }
        }
        return sitesToInstances;
    }
}

void UTL_INSTANCE::BeginSerialization(const StringS& Label, const StringS& SerialMap)
{
    ProfilerTimer pt("UTL_INSTANCE::BeginSerialization", __FILE__, __LINE__, (const char*)Label);
    if (Label.Length() == 0)
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Label is required for INSTANCE.BeginSerialization");

    // // without this we get a generic invalid param name, non-reset error...not sure we want to continue, though
    // SerMap checkForBetterError = SerMap::Find(SerialMap);
    // if (!checkForBetterError.Valid())
    // {
    //     stringstream err;
    //     err << "INSTANCE.BeginSerialization passed SerialMap (" << (const char*)SerialMap << ") that does not exist in current Adapterboard";
    //     UTL_ReportError(UTL_ERR_OBJECT_NOT_FOUND, err.str().c_str(), 0, __FILE__, __LINE__);
    // }

    // copied/modified from UTL_SerMapIter.cpp (GetSerMapObject)
    utl_SerMap tmpSerMap(SerialMap);
    UTL_SerMap *serMap = tmpSerMap.GetSerMap(); 
    Loadboard *lb = static_cast<Loadboard *>(EV_CURTP->GetActiveLoadboard());
    if (serMap && (serMap->GetType() == UTL_SerMap::REFERENCE)) {
        const char *refName = serMap->GetReferenceStr(ev_ShowValue);
        if (!lb)
            UTL_ReportError(UTL_ERR_OBJECT_NOT_FOUND, "INSTANCE.BeginSerialization ActiveAdapterboard does not exist, cannot resolve SerialMap.", 0, __FILE__, __LINE__);

        if (refName && (refName[0] != '\0') && lb) {
            serMap = lb->GetSerMap(refName);
        }
    }
    if (!serMap)
    {
        // just a precaution as the above needs to resolve , but what happened?
        return;
    }

    // bail immediately if not in Instancing
    if (!tr_sp || !tr_sp->isInstanced() || !tr_sp->isInstancedExecution())
        return;

    if (!lb->HasInstances())
        UTL_ReportError(UTL_ERR_OBJECT_NOT_FOUND, "INSTANCE.BeginSerialization ActiveAdapterboard does not have an InstanceMap.");

    auto sitesToInstances = getSitesToInstances(lb);

    // DO NOT use the SerMapIter Begin & End methods to iterate. It alters active sites. Also, we can't skip over 
    // using a SerMapIter because if we just call BuildLoopInfo on the serialmap itself, it pre-empts the loopSet
    // used for the SerialMap/SerMapIter unless we jump through all the same hoops as a SerMapIter. It's all so 
    // entwined, just construct the SerMapIter, but manually iterate through the underlying LoopSet and iteratorData.
    utl_SerMapIter mapIter((const char*)SerialMap);
    vector<uint32_t> instanceOrder;
    set<int32_t> alreadyUsedInstances;
    stringstream duperr;
    stringstream multierr;
    for (auto lSIt = mapIter.serMapObj->loopSet.begin(); lSIt != mapIter.serMapObj->loopSet.end(); ++lSIt)
    {
        // loopSet begin() is 1-based, but iteratorData is a vector, so -1
        LoopDataPtr loopData = mapIter.serMapObj->iteratorData.at((*lSIt)-1);
        AddInstance(instanceOrder, loopData->ActiveSites, sitesToInstances, alreadyUsedInstances, mapIter.serMapObj->GetName(), *lSIt, duperr, multierr);
    }
    if (!duperr.str().empty() || !multierr.str().empty())
    {
        instanceOrder.clear();
        stringstream err;
        if (!multierr.str().empty())
        {
            multierr << "\n\n";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, multierr.str().c_str());
        }
        if (!duperr.str().empty())
        {
            duperr << "\n\n";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, duperr.str().c_str());
        }
    }

    stgcore::SubflowSync::beginSerializationWithOrderMasks(getQualifiedLabel(Label), instanceOrder, getContextString(Label));
    // Instance waits for all instances to be at Serialize of this label then one will be released
    stgcore::SubflowSync::waitAtSyncPoint();
    UTL_SetWithinInstanceBlock((const char*)Label, true);
}

void UTL_INSTANCE::EndSerialization(const StringS& Label)
{
    ProfilerTimer pt("UTL_INSTANCE::EndSerialization", __FILE__, __LINE__, (const char*)Label);
    if (Label.Length() == 0)
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Label is required for INSTANCE.EndSerialization");

    // bail immediately if not in Instancing
    if (!tr_sp || !tr_sp->isInstanced() || !tr_sp->isInstancedExecution())
        return;
    if (UTL_GetWithinInstanceBlock()) // protection in case they call End when they aren't serial
    {
        // release next instance
        stgcore::SubflowSync::reachedSyncPoint(getQualifiedLabel(Label), stgcore::SubflowSync::PointType::EndSerialization, getContextString(Label));
        // this instance now waits until all instances End
        stgcore::SubflowSync::waitAtSyncPoint();
        UTL_SetWithinInstanceBlock((const char*)Label, false);
    }
}

void UTL_INSTANCE::Align(const StringS& Label)
{
    ProfilerTimer pt("UTL_INSTANCE::Align", __FILE__, __LINE__, (const char*)Label);
    if (Label.Length() == 0)
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Label is required for INSTANCE.Align");

    // bail immediately if not in Instancing
    if (!tr_sp || !tr_sp->isInstanced() || !tr_sp->isInstancedExecution())
        return;
    stgcore::SubflowSync::reachedSyncPoint(getQualifiedLabel(Label), stgcore::SubflowSync::PointType::Align, getContextString(Label));
    stgcore::SubflowSync::waitAtSyncPoint();
}

void UTL_INSTANCE::SetTimeout(const FloatS& Timeout)
{
    if (Timeout < 0.0)
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Positive Timeout is required for INSTANCE.SetTimeout");
        
    if (!tr_sp || !tr_sp->isInstanced() || !tr_sp->isInstancedExecution())
        return;
    stgcore::SubflowSync::setTimeout((int)(Timeout*1000.0));
}

FloatS UTL_INSTANCE::GetTimeout()
{      
    if (!tr_sp || !tr_sp->isInstanced() || !tr_sp->isInstancedExecution())
        return FloatS(0.0);
    return stgcore::SubflowSync::getTimeout()/1000.0;
}

namespace UTL
{

//
// This is a helper class that provides an RAII
// interface for locking and unlocking the resources
class OwnershipContextLockHolder
{
public:
    OwnershipContextLockHolder(std::set<OwnershipResource> const& resources)
    : resourcesSet(resources)
    {
        for (auto resource : resources)
            resourcesVector.push_back(static_cast<int32_t>(resource));

        if (tr_sp && tr_sp->isInstanced() && tr_sp->isInstancedExecution())
        {
            stgcore::SubflowSync::GetOwnershipContext(resourcesVector, getContextString(""));
            stgcore::SubflowSync::WaitForOwnershipContext();
        }
    }
    ~OwnershipContextLockHolder() 
    {
        if (tr_sp && tr_sp->isInstanced() && tr_sp->isInstancedExecution())
        {
            stgcore::SubflowSync::ReleaseOwnershipContext(resourcesVector);
        }
    }

    std::set<OwnershipResource> const& getResources() const 
    { 
        return resourcesSet; 
    }

private:
    std::set<OwnershipResource> resourcesSet;
    std::vector<int32_t> resourcesVector;
};
}

//
//
UTL::OwnershipContext::OwnershipContext(UTL::OwnershipResourceType type)
: m_type(type)
{
    ProfilerTimer pt("OwnershipContext wait", __FILE__, __LINE__, 0);
    std::set<OwnershipResource> resources;

    if (type & OwnershipResourceGPIB)
        resources.insert(OwnershipResource::GPIB);
    if (type & OwnershipResourceSDUPower)
        resources.insert(OwnershipResource::SDUPower);
    if (type & OwnershipResourceDUTBus)
        resources.insert(OwnershipResource::DUTBus);
    if (type & OwnershipResourceDMM)
        resources.insert(OwnershipResource::DMM);
    if (type & OwnershipResourceEEPROM)
        resources.insert(OwnershipResource::EEPROM);
    if (type & OwnershipResourceAnalogCalBus)
        resources.insert(OwnershipResource::AnalogCalBus);

    // lock the mutexes
    lock = std::unique_ptr<OwnershipContextLockHolder>(new OwnershipContextLockHolder(resources));

    // Set the flag that lets the drivers know we have this ownership
    UTL_SetOwnershipContext(resources);
}

UTL::OwnershipContext::~OwnershipContext()
{
    ProfilerTimer pt("OwnershipContext release", __FILE__, __LINE__, 0);
    // Clear the flag that lets the drivers know we have this ownership
    UTL_ResetOwnershipContext(lock->getResources());
}
