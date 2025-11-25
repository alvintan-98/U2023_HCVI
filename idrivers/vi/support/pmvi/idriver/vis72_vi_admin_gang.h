/* 
 * File:   VIS72_VI_ADMIN_GANG.h
 * Author: salland
 *
 * Created on December 1, 2014, 11:15 AM
 */
#pragma once

#ifndef VIS72_VI_ADMIN_GANG_H
#define	VIS72_VI_ADMIN_GANG_H

#include "UTLDriver.h"

class VIS72_VI_ADMIN_GANG {
public:
    VIS72_VI_ADMIN_GANG();
//    VIS72_VI_ADMIN_GANG(const VIS72_VI_ADMIN_GANG& orig);
    virtual ~VIS72_VI_ADMIN_GANG();
private:
    typedef std::map<int,LTXC::Core::Resource> SlaveResourceMap; //resource number as index, second: resources incl. gang
    typedef std::set<int> PgidSet; //Set for pingroup id's
    struct PINGROUP_STRUCT
    {
        bool                    group;          // if true this is a group
        unsigned int            multiplier;     // gang multiplier for this channel (if group is true)
        bool                    dps;            // used in dps mode (if group is true)
        SlaveResourceMap        resources;      //map <RsrcNum, slaveResources> (if group is true)
        std::vector<int>        subPgids;       // sub pgid's (if group is false)
    };

    struct RESOURCE_STRUCT
    {
        PgidSet                 pgIds;          // map of pin group Id's
        bool                    used;           // is channel used
        bool                    master;         // true is master, false is slave.
        int                     instance;       // instance necessary to calculate slave channels
    };

    // map<pgid, PINGROUP_STRUCT>
    typedef std::map<int, PINGROUP_STRUCT> PingroupMap;
    PingroupMap* pingroupMap;

    // map<rsrcNum, RESOURCE_STRUCT>
    typedef std::map<int, RESOURCE_STRUCT> ResourceMap;
    ResourceMap* resourceMap;
    
        // map<resourceNum, instance>
    typedef std::map<int, int> ResourceToInstanceMap;
    ResourceToInstanceMap* resourceToInstance;
    
    LTXC::Cosmos::Mutex Mtx; 

public:
    void ClearGangMap(
        void);
    bool RegisterResource(
        int                                         newRsrcNum,
        bool                                        master,
        int                                         pgid,
        int                                         newInstance,
        bool                                        markResourceAsUsed);
    void UnregisterResource(
        int                                         RsrcNum,
        int                                         pgid);
    void RegisterPingroup(
        int                                         pgid, 
        int                                         numGang, 
        bool                                        dpsGang);
    void UnregisterPingroup(
        int                                         RsrcNum,
        int                                         pgid);
    bool CheckGang(
        LTXC::Core::Resource                        masterResource,                                    
        const utl_IPinML&                           pins,
        int                                         numGang,
        bool                                        dpsGang);
    bool RegisterGang(
        LTXC::Core::Resource                        masterResource,                                    
        const utl_IPinML&                           pins,
        int                                         numGang,
        bool                                        dpsGang,
        bool                                        markResourceAsUsed=true);
    bool UnregisterGang(
        LTXC::Core::Resource                        masterResource,                                    
        const utl_IPinML&                           pins,
        int                                         numGang,
        bool                                        dpsGang);
    LTXC::Core::Resource GetResourceGang(
        LTXC::Core::Resource                        masterResource, 
        const utl_IPinML&                           pins);
    LTXC::Core::Resource GetResourceGang(
        const utl_IPinML&                           pins);
    std::vector<int> GetInstancesOfSlaves(
        const utl_PinSRec&                          pin);
    bool CheckSlaves(
        const utl_IPinML&                           pins);
    //int GetInstanceFromRsrcIter(
//        const LTXC::Core::RsrcItemIter              rsrciter);

    unsigned int GetPclGangMultiplier(
        unsigned int                                gangMultiplier);
    

};

#endif	/* VIS72_VI_ADMIN_GANG_H */

