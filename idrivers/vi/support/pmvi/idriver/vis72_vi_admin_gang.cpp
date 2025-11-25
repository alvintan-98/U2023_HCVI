/* 
 * File:   VIS72_VI_ADMIN_GANG.cpp
 * Author: salland
 * 
 * Created on December 1, 2014, 11:15 AM
 */

#include "UnisonDriver.h"
#include "vis72_vi_admin_gang.h"
#include "support_lib/include/vis72/vis72.h"
#include "vis72_vi_support.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "config/phx_vis72/VIS72Globals.h"

VIS72_VI_ADMIN_GANG::VIS72_VI_ADMIN_GANG() 
{
    pingroupMap = new PingroupMap();
    resourceMap = new ResourceMap();
}

VIS72_VI_ADMIN_GANG::~VIS72_VI_ADMIN_GANG() 
{
    if (NULL != pingroupMap)
    {
        for (PingroupMap::iterator pingroupIter= pingroupMap->begin(); pingroupIter!=pingroupMap->end(); ++pingroupIter )
        {
            pingroupIter->second.resources.clear();
            pingroupIter->second.subPgids.clear();
        }
        pingroupMap->clear();
        delete pingroupMap;
    }
    if (NULL != resourceMap)
    {
        for (ResourceMap::iterator resourceMapIter=  resourceMap->begin(); resourceMapIter!=resourceMap->end(); ++resourceMapIter )
        {
            resourceMapIter->second.pgIds.clear();
        }
        resourceMap->clear();
        delete resourceMap;
    }
}

void VIS72_VI_ADMIN_GANG::ClearGangMap(void)
{
    LTXC::Cosmos::Mutex::Lock lock(Mtx); 
}

bool VIS72_VI_ADMIN_GANG::RegisterResource(
        int                                         newRsrcNum,
        bool                                        master,
        int                                         pgid,
        int                                         newInstance,
        bool                                        markResourceAsUsed)
{
    LTXC::Cosmos::Mutex::Lock lock(Mtx); 
    bool result = true;
    
    //register the channels as used in the resourceMap
    ResourceMap::iterator resourceMapIter = (*resourceMap).find(newRsrcNum);
    if (resourceMapIter == (*resourceMap).end())
    {
        std::cout << "########## resource is new:(I dont expect this)" << std::endl;
        (*resourceMap)[newRsrcNum].used = false;
        resourceMapIter = (*resourceMap).find(newRsrcNum);
        resourceMapIter->second.master = false;
        resourceMapIter->second.pgIds.clear();
    }
    if (markResourceAsUsed)
    {
        resourceMapIter->second.used = true;
        resourceMapIter->second.master = master;
        resourceMapIter->second.pgIds.insert(pgid);
    }
    resourceMapIter->second.instance = newInstance;

    return result;
}

void VIS72_VI_ADMIN_GANG::UnregisterResource(
        int                                         RsrcNum,
        int                                         pgid)
{
    LTXC::Cosmos::Mutex::Lock lock(Mtx); 
    // remove resource from resource map
    ResourceMap::iterator resourceMapIter = (*resourceMap).find(RsrcNum);
    if (resourceMapIter != (*resourceMap).end())
    {
        //remove means: remove pgid from pgids set, if vector empty set used on false.
        (*resourceMapIter).second.pgIds.erase(pgid);
        if ((*resourceMapIter).second.pgIds.empty())
        {
            (*resourceMapIter).second.used = false;
        }
    }
}

void VIS72_VI_ADMIN_GANG::RegisterPingroup(
        int                                         pgid, 
        int                                         numGang, 
        bool                                        dpsGang)
{
    LTXC::Cosmos::Mutex::Lock lock(Mtx); 
    PingroupMap::iterator pingroupIter = (*pingroupMap).find(pgid);
    
    if (pingroupIter == (*pingroupMap).end())
    {
        (*pingroupMap)[pgid].multiplier = numGang;
        (*pingroupMap)[pgid].dps = dpsGang;
        pingroupIter = (*pingroupMap).find(pgid);
    }
}

void VIS72_VI_ADMIN_GANG::UnregisterPingroup(
        int                                         RsrcNum,
        int                                         pgid)
{
    LTXC::Cosmos::Mutex::Lock lock(Mtx); 
    PingroupMap::iterator pingroupIter = (*pingroupMap).find(pgid);
    if (pingroupIter != (*pingroupMap).end())
    {
        // remove resource from resource list in pingroup map
        SlaveResourceMap::iterator slaveResourceIter = pingroupIter->second.resources.find(RsrcNum);
        if (slaveResourceIter != pingroupIter->second.resources.end())
        {
            // remove slaves from resource map first
            for(LTXC::Core::RsrcItemIter rsrciter(slaveResourceIter->second); !rsrciter.atEnd(); ++rsrciter)
            {
                // Remove resource from the resource map
                int slaveRsrcNum = (*rsrciter).getFirstResourceItem().getRsrcNum();
                UnregisterResource(slaveRsrcNum, pgid);
            }
            // do not remove because we still need to address the masters only
            slaveResourceIter->second = LTXC::Core::ResourceManager::Reference().getResourceId(RsrcNum);
        }
    }
}

/* This function checks if the requested ganging is possible.
 * if dpsGang is true the channel will be ganged in dps mode, otherwise pcl.
 * returns false in case this ganging is not possible.
 */
bool VIS72_VI_ADMIN_GANG::CheckGang(
        LTXC::Core::Resource                        masterResource,                                    
        const utl_IPinML&                           pins,
        int                                         numGang,
        bool                                        dpsGang)
{
    LTXC::Cosmos::Mutex::Lock lock(Mtx); 
    bool result = true;
    
    utl_IPinMLIter pinItr;
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) // update usage map
    {
        int resourceNum = (*pinItr).GetTesterBusResourceItem().getRsrcNum();
        LTXC::Core::Resource singleResource(LTXC::Core::ResourceManager::Reference().getResourceId(resourceNum));
        if(masterResource.isInclusive(singleResource))
        {
            int instanceMaster = pinItr->GetInstance();
            int pgid = pinItr->GetPgid();
            LTXC::Core::Resource rsrcItem = (*pinItr).GetTesterBusResourceItem();            
            int baseRsrcNum = rsrcItem.getInstrInfo().getBaseRsrc();
            int maxRsrcNum = baseRsrcNum + LTXC::PHX_VIS72::MAX_CHANNELS_PER_BOARD_PMVI;

            for (unsigned int ii = 0; ((ii < numGang) && (true == result)); ii++) // check for usage conflicts
            {
                unsigned int newRsrcNum(resourceNum + ii);
                bool requestSingleChannel((0 == ii) && (1 == numGang));
                if ((!dpsGang) && (ii >1))
                {
                    // Exception for ganging PCL, if gang 4 not next channels are used,
                    // but 2 channels of the next group.
                    newRsrcNum +=  6;
                }
                // Check if newRsrcNum is larger than the max resource number in this slot.
                if (newRsrcNum > maxRsrcNum)
                    break;

                // Check if resource already is in use
                ResourceMap::iterator resourceMapIter = (*resourceMap).find(newRsrcNum);
                if (resourceMapIter == (*resourceMap).end())
                {
                    // resource does not exist (can occur for ganging)
                    (*resourceMap)[newRsrcNum].used = false;
                    resourceMapIter = (*resourceMap).find(newRsrcNum);
                    resourceMapIter->second.master = true;
                    resourceMapIter->second.pgIds.clear();
                    resourceMapIter->second.instance = -1;
                }
                
                LTXC::Core::Resource slave_rsrc(LTXC::Core::ResourceManager::Reference().getResourceId( newRsrcNum ));
                int slave_site = slave_rsrc.getSiteId();
                if((0 < slave_site) && (slave_site != (int)pinItr->GetSite()))
                {
                    std::stringstream s;
                    utl_HWAttr hwAttr(pinItr->GetHardwareType());
                    s << VIS72_VI_SUPPORT::GetHardwareTypeName(hwAttr) << ": Channel usage error - One or more slave channels use a different site configuration";
                    UTL_ReportError(
                                UTL_ERR_INVALID_PARAMETER,
                                s.str().c_str(),
                                pinItr->GetPinName(),
                                pinItr->GetSite(), 
                                StringS(slave_rsrc.getName().c_str()),
                                __FILE__,
                                __LINE__);
                    result = false;
                }
                
                if (true == resourceMapIter->second.used)
                {
                    //Resource is already used
                    int numPgids = resourceMapIter->second.pgIds.size();
                    bool curPgidInList(resourceMapIter->second.pgIds.find(pgid) != resourceMapIter->second.pgIds.end());
                    if (requestSingleChannel && !resourceMapIter->second.master)
                    {
                        //resource is already by more than one pgid, so minimal one other
                        //or resource is used by an other pgid
                        PinML this_pin = UTL_GetPinMLFromPgid(pgid);
                        int pgidOtherPin = *resourceMapIter->second.pgIds.begin();
                        if ((numPgids>1) && (pgidOtherPin == pgid))
                        {
                            pgidOtherPin = *resourceMapIter->second.pgIds.end();
                        }
                        PinML other_pin = UTL_GetPinMLFromPgid(pgidOtherPin);

                        std::stringstream s;
                        utl_IPinML pin = UTL_GetInternalPinML(other_pin);
                        s << VIS72_VI_SUPPORT::GetHardwareTypeName(pin) << ": Channel usage error - channel already used by another pin or site as slave";
                        UTL_ReportError(
                            UTL_ERR_INVALID_PARAMETER,
                            s.str().c_str(),
                            this_pin,
                            pinItr->GetSite(), 
                            other_pin,
                            __FILE__,
                            __LINE__);
                        result = false;
                    }
                    if (((numPgids>1) || ((numPgids==1) && !curPgidInList)) && !requestSingleChannel)  
                    {
                        if ((ii>0) || (!resourceMapIter->second.master))
                        {
                            //resource is already by more than one pgid, so minimal one other
                            //or resource is used by an other pgid
                            PinML this_pin = UTL_GetPinMLFromPgid(pgid);
                            int pgidOtherPin = *resourceMapIter->second.pgIds.begin();
                            if ((numPgids>1) && (pgidOtherPin == pgid))
                            {
                                pgidOtherPin = *resourceMapIter->second.pgIds.end();
                            }
                            PinML other_pin = UTL_GetPinMLFromPgid(pgidOtherPin);

                            std::stringstream s;
                            utl_IPinML pin = UTL_GetInternalPinML(other_pin);
                            s << VIS72_VI_SUPPORT::GetHardwareTypeName(pin) << ": Channel usage error - channel already used by another pin or site";
                            UTL_ReportError(
                                UTL_ERR_INVALID_PARAMETER,
                                s.str().c_str(),
                                this_pin,
                                pinItr->GetSite(), 
                                other_pin,
                                __FILE__,
                                __LINE__);
                            result = false;
                        }
                    }
                }
            }
            if ((numGang > 0) && (true == result))// check for alignment errors
            {
                int res(instanceMaster);

                if (dpsGang)
                {
                    int mask = VIS72::VI::VIS72GangInfo[numGang - 1].Mask;
                    if (((res%24) & mask) != 0) // not the first channel of the group
                    {
                        PinML this_pin = UTL_GetPinMLFromPgid(pgid);

                        std::stringstream s;
                        utl_IPinML pin = UTL_GetInternalPinML(this_pin);
                        s << VIS72_VI_SUPPORT::GetHardwareTypeName(pin) << ": Channel usage error - (DPS)Channel not first channel of ganged group. (Gang" << numGang << ")";
                        UTL_ReportError(
                            UTL_ERR_INVALID_PARAMETER,
                            s.str().c_str(),
                            this_pin,
                            pinItr->GetSite(), 
                            IntS(res + 1),
                            __FILE__,
                            __LINE__);
                        result = false;
                    }
                } 
                else
                {
                    if (((numGang == 2) && ((res%2)!=0)) ||
                        ((numGang == 4) && (((res%2)!=0) || ((res%24)>6))))
                    {
                        PinML this_pin = UTL_GetPinMLFromPgid(pgid);

                        std::stringstream s;
                        utl_IPinML pin = UTL_GetInternalPinML(this_pin);
                        s << VIS72_VI_SUPPORT::GetHardwareTypeName(pin) << ": Channel usage error - (PCL)Channel not first channel of ganged group. (Gang" << numGang << ")";
                        UTL_ReportError(
                            UTL_ERR_INVALID_PARAMETER,
                            s.str().c_str(),
                            this_pin,
                            pinItr->GetSite(), //the site going wrong
                            IntS(res + 1),
                            __FILE__,
                            __LINE__);
                        result = false;
                    }
                }
            }
        }
    }
    return result;
}

/* This function register the ganging .
 * if dpsGang is true the channel will be ganged in dps mode, otherwise pcl.
 * returns false in case this ganging was not possible.
 */
bool VIS72_VI_ADMIN_GANG::RegisterGang(
        LTXC::Core::Resource                        masterResource,                                    
        const utl_IPinML&                           pins,
        int                                         numGang,
        bool                                        dpsGang,
        bool                                        markResourceAsUsed)
{
    LTXC::Cosmos::Mutex::Lock lock(Mtx); 
    bool result = true;
    
    utl_IPinMLIter pinItr;
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) // update usage map
    {
        int resourceNum = (*pinItr).GetTesterBusResourceItem().getRsrcNum();
        LTXC::Core::Resource singleResource(LTXC::Core::ResourceManager::Reference().getResourceId(resourceNum));
        if(masterResource.isInclusive(singleResource))
        {
            // Add resource to the resource map
            int pgid = (*pinItr).GetPgid();
            RegisterPingroup(pgid, numGang, dpsGang);

            (*pingroupMap)[pgid].resources[resourceNum] = singleResource;

            for (unsigned int ii = 0; ii < numGang; ii++)
            {
                // Mark the used channels as used
                int newRsrcNum = resourceNum + ii;
                int newInstance = pinItr->GetInstance() + ii;
                if ((!dpsGang) && (ii >1) )
                {
                    // Exception for ganging PCL, if gang 4 not next channels are used,
                    // but 2 channels of the next group.
                    newRsrcNum += 6;
                    newInstance += 6;
                }
                if (ii > 0)
                {
                    // Only in case of slaves add slaveResources to pingroup info.
                    (*pingroupMap)[pgid].resources[resourceNum] |= LTXC::Core::Resource(LTXC::Core::ResourceManager::Reference().getResourceId( newRsrcNum ));
                }
                //register the channels as used in the resourceMap
                result = RegisterResource(newRsrcNum, (0==ii), pgid, newInstance, markResourceAsUsed); // 0==ii means master
            }
        }
    }
    return result;
}

bool VIS72_VI_ADMIN_GANG::UnregisterGang(
        LTXC::Core::Resource                        masterResource,                                    
        const utl_IPinML&                           pins,
        int                                         numGang,
        bool                                        dpsGang)
{
    LTXC::Cosmos::Mutex::Lock lock(Mtx); 
    bool result = true;
    
    utl_IPinMLIter pinItr;
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) // update usage map
    {
        int resourceNum = (*pinItr).GetTesterBusResourceItem().getRsrcNum();
        LTXC::Core::Resource singleResource(LTXC::Core::ResourceManager::Reference().getResourceId(resourceNum));
        if(masterResource.isInclusive(singleResource))
        {
            // Remove all masters and slaves from the resource map for this master
            UnregisterPingroup(resourceNum, pinItr->GetPgid());
        }
    }
    return result;
}

LTXC::Core::Resource VIS72_VI_ADMIN_GANG::GetResourceGang(LTXC::Core::Resource masterResource, const utl_IPinML& pins)
{
    LTXC::Cosmos::Mutex::Lock lock(Mtx); 
    utl_IPinMLIter pinItr;
    LTXC::Core::Resource resource;

    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) // update usage map
    {
        int pgid = (*pinItr).GetPgid();
        PingroupMap::iterator pingroupIter = pingroupMap->find(pgid);
        if (pingroupIter != pingroupMap->end())
        {
            for(SlaveResourceMap::iterator slaveResourceIter = pingroupIter->second.resources.begin(); slaveResourceIter != pingroupIter->second.resources.end(); ++slaveResourceIter)
            {
                // check if resources of the pingroup are active now
                LTXC::Core::Resource pingroupMasterResource(LTXC::Core::ResourceManager::Reference().getResourceId(slaveResourceIter->first));
                if(masterResource.isInclusive(pingroupMasterResource))
                {
                    resource |= slaveResourceIter->second;
                }                
            }
        }
        else
        {
            resource |= (*pinItr).GetTesterBusResourceItem();
        }
    }

    return resource;
}


LTXC::Core::Resource VIS72_VI_ADMIN_GANG::GetResourceGang(const utl_IPinML& pins)
{
    LTXC::Cosmos::Mutex::Lock lock(Mtx); 
    utl_IPinMLIter pinItr;
    LTXC::Core::Resource resource;

    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) // update usage map
    {
        int pgid = (*pinItr).GetPgid();
        PingroupMap::iterator pingroupIter = pingroupMap->find(pgid);
        if (pingroupIter != pingroupMap->end())
        {
            for(SlaveResourceMap::iterator slaveResourceIter = pingroupIter->second.resources.begin(); slaveResourceIter != pingroupIter->second.resources.end(); ++slaveResourceIter)
            {
                // only add the slave resource if it uses the same register bus as the master
                if(true == (*pinItr).GetTesterBusResourceItem().getRegisterBus().getRsrcId().getMask()[slaveResourceIter->first])
                {
                    resource |= slaveResourceIter->second;
                }
            }
        }
        else
        {
            resource |= (*pinItr).GetTesterBusResourceItem();
        }
    }

    return resource;
}

/* This function returns the instances of the slaves.
 * This function is used to update the properties of only the slave pins.
 */
std::vector<int> VIS72_VI_ADMIN_GANG::GetInstancesOfSlaves(const utl_PinSRec& pin)
{
    LTXC::Cosmos::Mutex::Lock lock(Mtx); 
    std::vector<int> instances;
    
    PingroupMap::iterator pingroupIter = pingroupMap->find(pin.GetPgid());
    if (pingroupIter != pingroupMap->end())
    {
        SlaveResourceMap::iterator slaveResourceIter = pingroupIter->second.resources.find(pin.GetTesterBusResourceItem().getRsrcNum());
        if (slaveResourceIter != pingroupIter->second.resources.end())
        {
            for(LTXC::Core::RsrcItemIter rsrciter(slaveResourceIter->second); !rsrciter.atEnd(); ++rsrciter)
            {
                int slaveRsrcNum = (*rsrciter).getFirstResourceItem().getRsrcNum();
                if (slaveRsrcNum != slaveResourceIter->first)
                {
                    //skip the master resource
                    ResourceMap::iterator resourceMapIter = resourceMap->find(slaveRsrcNum);
                    if (resourceMapIter != resourceMap->end())
                    {
                        instances.push_back(resourceMapIter->second.instance);
                    }
                }
            }
        }
    }
    return instances;
}

/* function CheckSlaves
 * This function checks if current (master) pins are in use as slave.
 * returns true->means ok, false-> means check failed
 */
bool VIS72_VI_ADMIN_GANG::CheckSlaves(const utl_IPinML& pins)
{
    LTXC::Cosmos::Mutex::Lock lock(Mtx); 
    bool result(true);
    
    utl_IPinMLIter pinItr;
    
    for (pinItr = pins.Begin(); !pinItr.End() && result; ++pinItr) // update usage map
    {
        int pgid = (*pinItr).GetPgid();
        int resourceNum = (*pinItr).GetTesterBusResourceItem().getRsrcNum();

        // Check if resource already is in use
        ResourceMap::iterator resourceMapIter = (*resourceMap).find(resourceNum);
        if (resourceMapIter != (*resourceMap).end())
        {
            if (true == resourceMapIter->second.used)
            {
                //Resource is already used
                int numPgids = resourceMapIter->second.pgIds.size();
                if (!resourceMapIter->second.master)
                {
                    //resource is already by more than one pgid, so minimal one other
                    //or resource is used by an other pgid
                    PinML this_pin = UTL_GetPinMLFromPgid(pgid);
                    int pgidOtherPin = *resourceMapIter->second.pgIds.begin();
                    if ((numPgids>1) && (pgidOtherPin == pgid))
                    {
                        pgidOtherPin = *resourceMapIter->second.pgIds.end();
                    }
                    PinML other_pin = UTL_GetPinMLFromPgid(pgidOtherPin);

                    std::stringstream s;
                    utl_IPinML pin = UTL_GetInternalPinML(other_pin);
                    s << VIS72_VI_SUPPORT::GetHardwareTypeName(pin) << ": Channel usage error - channel used by another pin or site as slave";
                    UTL_ReportError(
                        UTL_ERR_INVALID_PARAMETER,
                        s.str().c_str(),
                        this_pin,
                        pinItr->GetSite(), 
                        other_pin,
                        __FILE__,
                        __LINE__);
                    result = false;
                }
            }
        }
    }
    return result;
}



