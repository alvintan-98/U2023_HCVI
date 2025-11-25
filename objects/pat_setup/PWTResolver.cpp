////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Peter Reiter (preiter)
// Module:  PWTResolver.cpp
// Created: Monday May 20, 2013
//
// A singleton class which maintains the list of entry objects for nodes in the 
// current flow. This is used as the list of nodes over which PWT updates will 
// be done to bring the PWT system up to date. This is only valid in utlrt.
////////////////////////////////////////////////////////////////////////////////
#include <PWTResolver.h>
#include <RunTimeData.hxx>
#include <Profiler/Region_Timer.hxx>
#include "etic/EVe_Sites.hxx"
#include "UTL_ModelInterface.h"

#undef TC

using namespace std;

//
// Debug output
ostream&  operator<< (ostream& out, const FlowNodeEntryObject &object)
{
    out << "PatSetup=" << (object.m_patSetup?EV_NS(object.m_patSetup->GetName()):"<None>");
    out << " FlowNode=" << (object.m_flowNode?EV_NS(object.m_flowNode->GetName()):"<None>");
    out << " SyncTable=" << (object.m_syncTable?EV_NS(object.m_flowNode->GetName()):"<None>");
    out << " Masks=";
    if (object.m_masks.empty())
    {
        out << "<None>";
    }
    else
    {
        for(EVO_Mask* mask : object.m_masks)
            out << (mask?EV_NS(mask->GetName()):"") << ", ";
    }

    return out;
}

//
// Debug output
ostream&  operator<< (ostream& out, const PWTResolver &object)
{
    out << "PWT Resolver setup entries:" << endl;
    for(const FlowNodeEntryObject &entry : object.m_list)
        out << entry << endl;
    return out;
}

// ---------------------------------------------------------------------------

FlowNodeEntryObject::FlowNodeEntryObject(EVO_PatSetup *patSetup, EVO_Mask *mask, EVO_FlowNode *flowNode, EVO_SyncReference *syncTable) :
    m_patSetup(patSetup), m_flowNode(flowNode), m_syncTable(syncTable), m_test(NULL)
{
    if (mask)
        m_masks.push_back(mask);
    if (flowNode)
    {
        BaseSymbol *symbol = flowNode->GetExecuteObj();
        if ((symbol != NULL) && (EVT_OBJ_IS_TEST(symbol)))
            m_test = (EVO_Test*)symbol;
    }
}

FlowNodeEntryObject::FlowNodeEntryObject(EVO_PatSetup *patSetup, std::vector<EVO_Mask *>& masks, EVO_FlowNode *flowNode, EVO_SyncReference *syncTable) :
    m_patSetup(patSetup), m_flowNode(flowNode), m_masks(masks), m_syncTable(syncTable), m_test(NULL)
{
    if (flowNode)
    {
        BaseSymbol *symbol = flowNode->GetExecuteObj();
        if ((symbol != NULL) && (EVT_OBJ_IS_TEST(symbol)))
            m_test = (EVO_Test*)symbol;
    }
}

class SaveRestoreActiveSites
{
    ev_SiteInfo savedActiveSites;
public:
    SaveRestoreActiveSites()
    {
	savedActiveSites = EV_CURTP -> GetActiveSites();
        set_active_sites(EV_CURTP -> GetLoadedSites());
    }
    ~SaveRestoreActiveSites()
    {
        set_active_sites(savedActiveSites);
    }
};

// ---------------------------------------------------------------------------

bool PWTResolver::PWTResolverStatus = true;
bool PWTResolver::PWTResolverVecLicenseError = false;

void PWTResolver::SetUnitTestContext()    // We're in context of UnitTestSetupObjects
{
inUnitTestContext = true;
}

void PWTResolver::ClearUnitTestContext()  // We're out of context of UnitTestSetupObjects
{
    inUnitTestContext = false;
}


//
// Reset the list
void PWTResolver::Clear()
{
    // in a unit test context, we aren't going to allow modifications to the list
    // so that further calls to the PWTResolver re-execute the same context
    if (!inUnitTestContext)
        m_list.clear();
}

//
// Internal convenience function
void PWTResolver::Submit(const FlowNodeEntryObject &object)
{
    // in a unit test context, we aren't going to allow modifications to the list
    // so that further calls to the PWTResolver re-execute the same context
    if (!inUnitTestContext)
        m_list.push_back(object);
}

//
// This submit is used by the unit tests to submit entry objects for PWT
// Resolve without the overhead of requiring Flow or Test objects
void PWTResolver::ExecuteSingle (const char *arg1, const char* arg2, const char* arg3, const char* arg4, const char* arg5, const char* arg6)
{
    Clear();
    Submit (arg1, arg2, arg3, arg4, arg5, arg6);
    Execute();
}

void PWTResolver::Submit (const char *arg1, const char* arg2, const char* arg3, const char* arg4, const char* arg5, const char* arg6)
{
    vector<const char*> args;
    if (arg1) args.push_back(arg1);
    if (arg2) args.push_back(arg2);
    if (arg3) args.push_back(arg3);
    if (arg4) args.push_back(arg4);
    if (arg5) args.push_back(arg5);
    if (arg6) args.push_back(arg6);

    EVO_PatSetup* setup = NULL;
    vector<EVO_Mask*> masks;
    EVO_SyncReference* syncTable = NULL;
    EVO_FlowNode* flowNode = NULL;

    for(const char* arg : args)
    {
        BaseSymbol *symb = TR_FindSymbol(arg);
        if (symb != NULL) {
            switch(symb -> GetType()) {
            case EV_PAT_SETUP: setup = static_cast<EVO_PatSetup*>(symb); break;
            case EV_MASK:      masks.push_back(static_cast<EVO_Mask*>(symb)); break;
            case EV_SYNC_REFERENCE:syncTable = static_cast<EVO_SyncReference*>(symb); break;
            case EV_FLOWNODE: flowNode = static_cast<EVO_FlowNode*>(symb); break;
            case EV_TESTGROUP: flowNode = (static_cast<EVO_SharedFlowNode *>(symb))->GetFirstFlowNode(); break;
            case EV_CTESTGROUP: flowNode = (static_cast<EVO_SharedFlowNode *>(symb))->GetFirstFlowNode(); break;
            default: break;
            }
        }
    }
    if (setup)
        Submit(setup, masks, flowNode, syncTable);
}

//
// This submit is used by the Test objects to add their entry objects for 
// PWT Resolve
void PWTResolver::Submit (EVO_PatSetup *patSetup, std::vector<EVO_Mask*>& masks, EVO_FlowNode *flowNode, EVO_SyncReference *syncTable)
{
    Submit (FlowNodeEntryObject (patSetup, masks, flowNode, syncTable));
}

//
// Iterate over the flow node list and bring the PWT system up to date
void PWTResolver::ExecuteWFCompile()
{
    Region_Timer rt(__PRETTY_FUNCTION__, __FILE__, __LINE__, 0);
    // Debug output
    if (TR_DEBUG_PROD (PAT_SETUP, BIT_4, 0))
        cout << *this;
    //
    // bump the transaction counter and update each pattern setup to the
    // new value. This will flag dirty any pattern setup which is not part of
    // this PWT Resolve.
    m_pwtResolverTC++;  // increment the PWTResolver transaction counter
    //
    // This first entry point allows the pattern setup to do some bookkeeping related
    // to the current PWTResolve
    {
        for(FlowNodeEntryObject object : m_list)
        {
            if (object.m_patSetup)
                object.m_patSetup->InitializePWTResolve();
        }
    }
    //
    // clears the from-to contiguous links in the pattern objects, 
    // and translates the patterns
    {
        Region_Timer rt ("PWTResolver::Execute() ClearPatterns ()" , __FILE__, __LINE__, 0);
        std::set<EVO_PatSetup*> patSetups;
	for(FlowNodeEntryObject & object : m_list)
        {
            if (!object.m_patSetup || patSetups.count(object.m_patSetup))
                continue; // did this one already
            object.m_patSetup->ClearPatterns();
            patSetups.insert(object.m_patSetup);
        }
    }

    //
    // Resolve Waveform Timing Stage 1. This is the first pass
    // of the waveform compile.
    {
        Region_Timer rt ("PWTResolver::Execute() ResolveWFTiming_Stage1 ()" , __FILE__, __LINE__, 0);
        for(FlowNodeEntryObject & object : m_list)
        {
            if (!object.m_patSetup)
                continue;
            //
            // Execute the Category/Spec pair from the flownode
            if (object.m_flowNode)
                object.m_flowNode->ExecSpec();
            //
            // Execute the list of masks
            for(EVO_Mask* mask : object.m_masks)
            {
                mask->Execute();
            }
            //
            // Execute Waveform Compile Resolve
            object.m_patSetup->ResolveWFTiming_Stage1 ();
        }
    }
    //
    // Resolve Waveform Timing Stage 1b. This is the first pass
    // of the waveform compile.
    {
        Region_Timer rt ("PWTResolver::Execute() ResolveWFTiming_Stage1b ()" , __FILE__, __LINE__, 0);
        for(FlowNodeEntryObject & object : m_list)
        {
            if (!object.m_patSetup)
                continue;
            //
            // Execute the Category/Spec pair from the flownode
            if (object.m_flowNode)
                object.m_flowNode->ExecSpec();
            //
            // Execute the list of masks
            for(EVO_Mask* mask : object.m_masks)
            {
                mask->Execute();
            }
            //
            // Execute Waveform Compile Resolve
            object.m_patSetup->ResolveWFTiming_Stage1b ();
        }
    }
    //
    // Resolve Waveform Timing. This finalized the Waveform
    // Compiler. Execute the Spec and Masks first so that the
    // waveform compiler can make value-based decisions.            
    {
        Region_Timer rt ("PWTResolver::Execute() ResolveWFTiming_Stage2 ()" , __FILE__, __LINE__, 0);
        for(FlowNodeEntryObject & object : m_list)
        {
            if (!object.m_patSetup)
                continue;
            //
            // Execute the Category/Spec pair from the flownode
            if (object.m_flowNode)
                object.m_flowNode->ExecSpec();
            //
            // Execute the list of masks
            for(EVO_Mask* mask : object.m_masks)
            {
                mask->Execute();
            }
            //
            // Execute Waveform Compile
            object.m_patSetup->ResolveWFTiming_Stage2 ();
        }
    }
}

//
// Iterate over the flow node list and bring the PWT system up to date
void PWTResolver::Execute()
{
    Region_Timer rt(__PRETTY_FUNCTION__, __FILE__, __LINE__, 0);

    SaveRestoreActiveSites sa;
    //
    // Since PWTResolve may encounter exceptions which would prevent us from setting
    // a fail status, just initialize the status to false and we will clear it if
    // PWTResolve completes successfully.
    PWTResolverStatus = false;
    PWTResolverVecLicenseError = false;

    ExecuteWFCompile(); // do the waveform compile

    //
    // Ensure TriggerRefs are resolved before Patterns are allocated/loaded
    {
        Region_Timer rt ("PWTResolver::Execute() ResolveThreadSyncRefs ()" , __FILE__, __LINE__, 0);
        for(FlowNodeEntryObject & object : m_list)
        {
            if (!object.m_patSetup)
                continue;
            //
            // Register the sync table to be used with the Pattern Setup
            // for trigger resolves
            EVO_SyncReference *old_sync_ref = ev_RunTime.GetSyncRef ();
            ev_RunTime.RegisterSyncRef (object.m_syncTable);
            //
            // Resolve the syncRefs in the patSetup's patterns
            object.m_patSetup->ResolveThreadSyncRefs();
            //
            // Reset the sync table registration
            ev_RunTime.RegisterSyncRef (old_sync_ref);
        }
    }
    //
    // Now that all of the burst sync references have been submitted,
    // do the global sync ref resolve.
    {
        Region_Timer rt ("PWTResolver::Execute() GlobalResolveSyncRefs ()" , __FILE__, __LINE__, 0);
        UTL_SyncReference_GlobalResolve ();
    }

    //
    // Setup the cthe from-to contiguous links in the pattern objects
    {
        Region_Timer rt ("PWTResolver::Execute() EvaluatePatterns ()" , __FILE__, __LINE__, 0);
        std::set<EVO_PatSetup*> patSetups;
        for(FlowNodeEntryObject & object : m_list)
        {
            if (patSetups.count(object.m_patSetup))
                continue; // did this one already
            if (object.m_patSetup)
                object.m_patSetup->EvaluatePatterns();
            patSetups.insert(object.m_patSetup);
        }
    }
    //
    // clear out patterns which are still loaded, but no longer show
    // up in the flow
    {
        Region_Timer rt ("PWTResolver::Execute() ClearOldPatterns ()" , __FILE__, __LINE__, 0);
        UTL_BurstLoader::ClearOldPatterns();
    }

    //
    // reallocate patterns
    {
        Region_Timer rt ("PWTResolver::Execute() AllocatePatterns ()" , __FILE__, __LINE__, 0);
        std::set<EVO_PatSetup*> patSetups;
        for(FlowNodeEntryObject & object : m_list)
        {
            if (patSetups.count(object.m_patSetup))
                continue; // did this one already
            //
            // Allocate the patterns
            if (object.m_patSetup)
                object.m_patSetup->AllocatePatterns();
            patSetups.insert(object.m_patSetup);
        }
    }

    // Set license error to true, because if it happens and exception will be thrown and we will
    // not return to this method.
    PWTResolverVecLicenseError = true;
    {
        Region_Timer rt ("PWTResolver::Execute() CheckVectorLicense()" , __FILE__, __LINE__, 0);
        if (UTL_PatternTask(UTL_CheckVecLicense, -1) == false) {
	    // license error, this will only happen in unit test, normal error throws an exception
            EV_CURTP->SetChangeFlags(EVG_PWT_CHANGE);
	}
	else
	    // not a license error, clear the vec license error status
	    PWTResolverVecLicenseError = false;
    }


    //
    // re evaluates and allocate PatternExec objects
    if (PWTResolverVecLicenseError == false)
    {
        Region_Timer rt ("PWTResolver::Execute() EvaluatePatternExecs ()" , __FILE__, __LINE__, 0);
        std::set<EVO_PatSetup*> patSetups;
        for(FlowNodeEntryObject & object : m_list)
        {
            if (patSetups.count(object.m_patSetup))
                continue; // did this one already
            //
            // Evaluate the pattern burst
            if (object.m_patSetup)
                object.m_patSetup->EvaluatePatternExecs();
            patSetups.insert(object.m_patSetup);
        }
    }

    if (PWTResolverVecLicenseError == false)
    {
        Region_Timer rt ("PWTResolver::Execute() LoadPatterns ()" , __FILE__, __LINE__, 0);
        std::set<EVO_PatSetup*> patSetups;
        for(FlowNodeEntryObject & object : m_list)
        {
            if (!object.m_patSetup || patSetups.count(object.m_patSetup))
                continue; // did this one already
            //
            // Set test context
            if (object.m_test)
                object.m_test->SetTestSegmentContext();
            //
            // Load the patterns
            if (object.m_patSetup)
                object.m_patSetup->LoadPatterns();
            //
            // Release test context
            if (object.m_test)
                object.m_test->ReleaseTestSegmentContext();
        
            patSetups.insert(object.m_patSetup);
        }
    }
    // Check the timing resolvers for errors. Typically an error in the timing resolver 
    // will thrown an exception and we will never get here. But just in case we do, 
    // make sure any errors cause a failed PWTResolve.
    bool timingResolverHasErrors = false;
    {
        std::set<EVO_PatSetup*> patSetups;
        for(FlowNodeEntryObject & object : m_list)
        {
            if (patSetups.count(object.m_patSetup))
                continue; // did this one already
	    if (object.m_patSetup && object.m_patSetup->TimingResolverHasErrors ())
            {
                timingResolverHasErrors = true;
                break;
            }
            patSetups.insert(object.m_patSetup);
        }
    }
    if (timingResolverHasErrors == false && PWTResolverVecLicenseError == false)
        PWTResolverStatus = true; 
}

//
// Singleton instantiate and get function
PWTResolver* PWTResolver::Instance()
{
    static PWTResolver* m_instance = new PWTResolver();
    return (m_instance);
}

