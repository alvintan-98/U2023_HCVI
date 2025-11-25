////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Peter Reiter (preiter)
// Module:  PWTResolver.h
// Created: Monday May 20, 2013
//
// A singleton class which maintains the list of entry objects for nodes in the 
// current flow. This is used as the list of nodes over which PWT updates will 
// be done to bring the PWT system up to date. This is only valid in utlrt.
////////////////////////////////////////////////////////////////////////////////
#include <vector>
#include <iostream>
#include <set>
#include "TransactionCounter.h"

class EVO_PatSetup;
class EVO_Mask;
class EVO_FlowNode;
class EVO_Test;
class EVO_SyncReference;

//
// A simple container for the patSetup, spec and mask for a node
class FlowNodeEntryObject
{
public:
    EVO_PatSetup *m_patSetup;        // used for all passes
    EVO_FlowNode* m_flowNode;        // used for executing the spec/category in the generateWaveforms pass
    EVO_Test* m_test;                // used for set/reset of context
    EVO_SyncReference *m_syncTable;  // used for evaluating sync references                                
    std::vector<EVO_Mask *> m_masks; // used for executing masks in the generateWaveforms pass

    FlowNodeEntryObject(EVO_PatSetup *patSetup, EVO_Mask *mask = NULL, EVO_FlowNode *flowNode = NULL, EVO_SyncReference *syncTable = NULL);
    FlowNodeEntryObject(EVO_PatSetup *patSetup, std::vector<EVO_Mask *>& masks, EVO_FlowNode *flowNode = NULL, EVO_SyncReference *syncTable = NULL);
};

//
// A singleton class which maintains the list of entry objects for nodes in the current flow.
// This is used as the list of nodes over which PWT updates will be done. This is only valid
// in utlrt.
class PWTResolver
{
private:
    PWTResolver() : inUnitTestContext(false) {} // since this is a singleton, the constructor is private
    std::vector<FlowNodeEntryObject> m_list;
    LTXC::TransactionCounter m_pwtResolverTC;
    static bool PWTResolverStatus;
    static bool PWTResolverVecLicenseError;
    bool inUnitTestContext;

public:
    void Clear();
    void Submit (const FlowNodeEntryObject &object);
    //
    // This API can be called by unit tests to add their objects to the PWT resolve
    void ExecuteSingle (const char *arg1, const char* arg2 = NULL, const char* arg3 = NULL, const char* arg4 = NULL, const char* arg5 = NULL, const char* arg6 = NULL);
    void Submit (const char *arg1, const char* arg2 = NULL, const char* arg3 = NULL, const char* arg4 = NULL, const char* arg5 = NULL, const char* arg6 = NULL);
    void Submit (EVO_PatSetup *patSetup, EVO_Mask *mask = NULL, EVO_FlowNode* flowNode = NULL, EVO_SyncReference *syncTable = NULL);
    //
    // This API will be call from the flow walk
    void Submit (EVO_PatSetup *patSetup, std::vector<EVO_Mask*>& masks, EVO_FlowNode* flowNode = NULL, EVO_SyncReference *syncTable = NULL);

    void Execute(); // Update PWT system for the entries in the list
    void ExecuteWFCompile(); // Only execute the waveform compile, do not load the patterns
    const LTXC::TransactionCounter *GetPWTResolverTC() const { return &m_pwtResolverTC; };

    static bool GetPWTResolverStatus()  { return PWTResolverStatus; }
    static bool GetVecLicenseError()  { return PWTResolverVecLicenseError; }


    void SetUnitTestContext();    // We're in context of UnitTestSetupObjects
    void ClearUnitTestContext();  // We're out of context of UnitTestSetupObjects
    //
    // Singleton get function
    static PWTResolver* Instance();
    friend std::ostream&  operator<< (std::ostream& out, const PWTResolver &object);
};


