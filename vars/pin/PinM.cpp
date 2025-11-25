// ****************************** Unison ***************************************
// PinM.cpp
// Source for PinM external structured variables.
//  Includes non-const implementation of utl_PinSRec.
// ****************************** Unison ***************************************


#include "Device.hxx"
#include "TestProg.hxx"

#include "utl_PinML.h"
#include "UTLTempPgidCache.h"
#include <stack>
#include <map>
#include <set>
#include "instrument_generic/generic/Instrument.h"

using namespace UTL;
using namespace LTXC;

// ***************************************************************************** 
// Globals we provide.

std::vector<int> NIL_ValidationHardwareType;		// static for utl_PinM class

std::vector<int> utl_PgidByResource;				// All the resource based pgids by resource

namespace {
	Cosmos::Mutex lcl_DataMutex(__FILE__);

	utl_PgidLookup lcl_PinMLookup;          // All the named PinM objects 

	const int lcl_IGNORE_RESOURCE = -5;
	bool lcl_PinMapUpdated = false;         // Indicates that the drivers updated the pinmap - done for Supply Ganging
	bool lcl_PinMapOpenForUpdate = false;   // Indicates that the drivers updated the pinmap - done for Supply Ganging

	std::multimap<int, int> lcl_SharedPinsByRes;  // Shared Pins Lookup by Res - <Res, Pgid> 
	std::multimap<int, int> lcl_SharedPinsByPgid; // Shared Pins Lookup by Pgid - <Pgid, Pgid> Pgids that share same Res
                                                          //                              could have duplicate entries 

	const int lcl_FirstResourcePgid = 16384;
	const int lcl_FirstSingleSitePgid = lcl_FirstResourcePgid + 1024;
	utl_PgidTable<utl_PinRec>& lcl_ActivePinRecs()
	{
		// All the pin records by pgid
		static utl_PgidTable<utl_PinRec> *instance = new utl_PgidTable<utl_PinRec>;
		return *instance;
	}
	utl_PgidTable<utl_PinRec>& lcl_ResourcePinRecs()
	{
		// All the pin records by pgid
		static utl_PgidTable<utl_PinRec> *instance = new utl_PgidTable<utl_PinRec>;
		return *instance;
	}

	typedef std::map<int, utl_PinSRec> PinSRecLookup;
	PinSRecLookup lcl_RItemToPinSRec;

	std::stack<int> lcl_DynamicPinStack;
	bool lcl_DynamicPinStackReady = false;
	utl_PgidTable<utl_PinRec>& lcl_DynamicPins()
	{
		// All the pin records by pgid
		static utl_PgidTable<utl_PinRec> *instance = new utl_PgidTable<utl_PinRec>;
		return *instance;
	}

    typedef std::map<int, const Core::ResourceItem *> UtlRsrcNumToTesterBusRsrcMap;
    UtlRsrcNumToTesterBusRsrcMap &lcl_UtlRsrcNumToTesterBusRsrcMap()
    {
        // All the testerbus resource items by UTL resource number
        static UtlRsrcNumToTesterBusRsrcMap *instance = new UtlRsrcNumToTesterBusRsrcMap;
        return *instance;
    }


	const UTL::StringS _emptyStrS = "";
	const Core::Resource::AttributeMap _nullAtMap;
}

// Static objects provided through our class objects.
const          int utl_PinSRec::MaxHWType    = utl_HWAttr::MaxType();
const unsigned int utl_PinSRec::MaxPinTypeID = utl_PinSRec().GetPinTypeID();

const utl_PinSRec &utl_PinSRec::NullPinSRec() { 
	static const utl_PinSRec *nullPinSRec(new utl_PinSRec);
    return *nullPinSRec; 
}

// ***************************************************************************** 

void UTL_AddDUTPin(const char *name, int pgid, int *channels, int num_channels,
			int *hwtypes, int num_hwtypes)
{
    if ((name != NULL) && (pgid >= 0) && (channels != NULL)) {
		int pgid2 = lcl_PinMLookup.Find(name);
	if (pgid2 < 0) { 			// pin isn't already there
	    utl_PinRec *rec = new utl_PinRec(name, pgid, channels, num_channels, hwtypes, num_hwtypes);
			lcl_ActivePinRecs().Add(rec, pgid);
			lcl_PinMLookup.Add(name, pgid);
	    int loc = utl_PinMLLookup.FindLoc(name);
	    if (loc < 0) {
		utl_PinML *rec2 = new utl_PinML(name, pgid);
		utl_PinMLByPgid().Add(rec2, pgid);
		utl_PinMLLookup.Add(name, pgid);
	    	return;
	    }
	    UTL_ReportError(UTL_ERR_INTERNAL,"Internal error");	// this shouldn't happen
            return;
	}
	else if (pgid2 == pgid) {		// reload of same pin
			utl_PinRec *rec = lcl_ActivePinRecs()[pgid];
			if (rec == NULL) {			// this shouldn't happen
		UTL_ReportError(UTL_ERR_INTERNAL,"Internal error");
                return;
            }
	    rec -> Stuff(name, pgid, channels, num_channels, hwtypes, num_hwtypes);
	    return;
	}
    }
    UTL_ReportError(UTL_ERR_INTERNAL,"Internal error"); // bad data passed in, please fix it!
}

void UTL_ResetDUTPins()
{
    int num = lcl_PinMLookup.GetSize();
    int ii;
    for (ii = 0; ii < num; ii++) {
	int pgid = lcl_PinMLookup.GetPgid(ii);
	if (pgid >= 0) {
	    utl_PinRec *rec = lcl_ActivePinRecs()[pgid];
	    if (rec != NULL) {
		int loc = utl_PinMLLookup.FindLoc(rec -> GetName());
		if (loc >= 0) {		// clear out the group representation
		    utl_PinMLLookup.Erase(loc);
		    utl_PinML *rec2 = utl_PinMLByPgid()[pgid];
		    if (rec2 != NULL) {
                        rec2 -> DecCopys();
                        if (rec2 -> GetNumCopys() == 0)
                            rec2 -> Reclaim();
                        else
                            rec2 -> MarkDriverCacheDirty();	// need to do this here because utl_PinMLByPgid is cleared
			utl_PinMLByPgid().Erase(pgid);
		    }
		}
		delete rec;
		lcl_ActivePinRecs().Erase(pgid);
	    }
	}
    }
    lcl_ActivePinRecs().Erase();
    lcl_PinMLookup.Erase();
    lcl_SharedPinsByRes.clear();
    lcl_SharedPinsByPgid.clear();
    UTLTempPgidCache::GetInstance()->Init();
    num = utl_PinMLByPgid().GetNumObjects();
    for (ii = 0; ii < num; ii++) {
        utl_PinML *ipinml = utl_PinMLByPgid().GetObject(ii);
        if (ipinml != NULL)
            ipinml -> MarkDriverCacheDirty();
    }
}

bool UTL_AddValidationTypes(const char *pin_name, int *types, int ntypes)
{
    if ((pin_name != NULL) && (strlen(pin_name)) && (types != NULL) && (ntypes > 0)) {
    	int pgid = lcl_PinMLookup.Find(pin_name);
	if (pgid >= 0) {
			utl_PinRec *rec = lcl_ActivePinRecs()[pgid];
	    if (rec != NULL)
		rec -> StuffValidationHardwareTypes(types, ntypes);
	    return true;
	}
	else {
	    int pgid = utl_PinMLLookup.Find(pin_name);
	    if (pgid >= 0) {
	    	const utl_PinML *rec = utl_PinMLByPgid()[pgid];
		if (rec != NULL) {
		    int npins = rec -> GetNumPins();
		    bool ret = true;
		    for (int ii = 0; ii < npins; ii++) {
			StringS pn = (*rec)[ii].GetName();
			if (pn.Valid() && (UTL_AddValidationTypes((const char *)pn, types, ntypes) == false))
			    ret = false;
		    }
		    return ret;
		}
	    }
	}
    }
    return false;
}

UTL::PINTYPE_TYPE UTL_GetPintypeType(const ev_RTLS_pin_type type)
{
    switch( type ) {
    case NORMAL_PIN:
        return UTL::PINTYPE_DIGITAL_PIN;
    case ANALOG_PIN:
        return UTL::PINTYPE_DSP_PIN;
    case RESOURCE_PIN:
        return UTL::PINTYPE_RESOURCE_PIN;
    case POWER_PIN:
    case DCREF_PIN:
        return UTL::PINTYPE_VI_PIN;
    case CBIT_PIN:
        return UTL::PINTYPE_CBIT_PIN;
    case NULL_PIN:
        return UTL::PINTYPE_NULL_PIN;
    case GROUND_PIN:
        return UTL::PINTYPE_GROUND_PIN;
    case SERDES_PIN:
        return UTL::PINTYPE_SERDES_PIN;
    case RF_PORT_PIN:
        return UTL::PINTYPE_RF_PIN;
    case TMU_PIN:
        return UTL::PINTYPE_TMU_PIN;
    default:
        return UTL::PINTYPE_NULL_PIN;
    }
}

// ***************************************************************************** 

int utl_GetFirstResourcePgid()
{
    return lcl_FirstResourcePgid;
}

int utl_GetFirstSingleSitePgid()
{
    return lcl_FirstSingleSitePgid;
}

void utl_GetSharedPins(int Pgid, std::set<int> &SharedPins)
{
    size_t sz = lcl_SharedPinsByPgid.count(Pgid);
    if (sz > 0)
    {
		std::multimap<int, int>::iterator it;
		std::pair<multimap<int, int>::iterator, std::multimap<int, int>::iterator> ret;
        ret = lcl_SharedPinsByPgid.equal_range(Pgid);
        for (it=ret.first; it!=ret.second; ++it)
            SharedPins.insert((*it).second);
    }
}

// ***************************************************************************** 

PinM UTL_AllocateDynamicPin(const std::string pin_name, const std::vector<int> &resources)
{
    PinM ret;
    if (lcl_DynamicPinStackReady == false) {
	for (int ii = lcl_FirstResourcePgid; ii < lcl_FirstSingleSitePgid; ii++)
	    lcl_DynamicPinStack.push(ii);
	lcl_DynamicPinStackReady = true;
    }
    if (lcl_DynamicPinStack.empty() == false) {
    	UTL_RESOURCE_MANAGER* mgr = UTL_RESOURCE_MANAGER::instance();
    	int num_res = mgr -> GetMaxResource() + 1;
    	int pgid = lcl_DynamicPinStack.top();
	lcl_DynamicPinStack.pop();
	std::string rname = pin_name;
	if (rname.size() < 1) {
	    char buff[128];
	    sprintf(buff, "DynamicPin%d", pgid);
	    rname = buff;
	}
	else if (lcl_PinMLookup.FindLoc(rname.c_str()) >= 0) {
	    for (int ii = 0; ii < 1024; ii++) {
		std::string alt_name = rname;
		char buff[32];
		sprintf(buff, "_%d", ii);
		alt_name += buff;
		if (lcl_PinMLookup.FindLoc(alt_name.c_str()) < 0) {
		    rname = alt_name;
		    break;
		}
	    }
	}
	int nchans = LoadedSites.GetLargestSite();
	std::vector<int> chans(nchans, lcl_IGNORE_RESOURCE);
	for (int ii = SITE_1; ii < resources.size(); ii++)
	    if ((resources[ii] >= 0) && (resources[ii] < num_res))
		chans[ii - SITE_1] = resources[ii];
        utl_PinRec *rec = new utl_PinRec(rname.c_str(), pgid, &(chans.at(0)), nchans);
	lcl_DynamicPins().Add(rec, pgid);
	lcl_ResourcePinRecs().Add(rec, pgid);
	lcl_PinMLookup.Add(rname.c_str(), pgid);
	utl_PinMLLookup.Add(rname.c_str(), pgid);
	utl_PinMCast ret(pgid);
	return ret;
    }
    return PinM();
}

bool  UTL_DeallocDynamicPin(const PinM &pin)
{
    int pgid = utl_PinMCast(pin).GetPgid();
    if ((pgid >= lcl_FirstResourcePgid) && (pgid < lcl_FirstSingleSitePgid)) {
	utl_PinRec *rec = lcl_DynamicPins()[pgid];
	if (rec != NULL) {
	    std::string pname = (const char *)pin.GetName();
	    int loc = lcl_PinMLookup.FindLoc(pname.c_str());
	    if (loc >= 0)
		lcl_PinMLookup.Erase(loc);
	    loc = utl_PinMLLookup.FindLoc(pname.c_str());
	    if (loc >= 0)
		utl_PinMLLookup.Erase(loc);
	    lcl_DynamicPins().Erase(pgid);
	    lcl_ResourcePinRecs().Erase(pgid);
	    lcl_DynamicPinStack.push(pgid);
	    delete rec;
	    return true;
	}
    }
    return false;
}

bool UTL_IsDynamicPin(const PinM &pin)
{
    int pgid = utl_PinMCast(pin).GetPgid();
    if ((pgid >= lcl_FirstResourcePgid) && (pgid < lcl_FirstSingleSitePgid)) {
	utl_PinRec *rec = lcl_DynamicPins()[pgid];
	if (rec != NULL)
	    return true;
    }
    return false;
}

bool UTL_UpdateDynamicPin(const PinM &pin, const std::vector<int> &resources)
{
    int pgid = utl_PinMCast(pin).GetPgid();
    if ((pgid >= lcl_FirstResourcePgid) && (pgid < lcl_FirstSingleSitePgid)) {
	utl_PinRec *rec = lcl_DynamicPins()[pgid];
	if (rec != NULL) {
    	    UTL_RESOURCE_MANAGER* mgr = UTL_RESOURCE_MANAGER::instance();
    	    int num_res = mgr -> GetMaxResource() + 1;
	    int nchans = LoadedSites.GetLargestSite();
		std::vector<int> chans(nchans, lcl_IGNORE_RESOURCE);
	    for (int ii = SITE_1; ii < resources.size(); ii++)
	    	if ((resources[ii] >= 0) && (resources[ii] < num_res))
		    chans[ii - SITE_1] = resources[ii];
	    std::string rname = rec -> GetName();
	    rec -> Stuff(rname.c_str(), pgid, &(chans.at(0)), nchans);
	    return true;
	}
    }
    return false;
}

static void utl_TransferDynamicPins()
{
    int nchans = LoadedSites.GetLargestSite();
    for (int pgid = lcl_FirstResourcePgid; pgid < lcl_FirstSingleSitePgid; pgid++) {
	utl_PinRec *rec = lcl_DynamicPins()[pgid];
	if (rec != NULL) {
	    if (rec -> GetLen() != nchans) {				// compensate for change in LoadedSites
		std::vector<int> chans(nchans, lcl_IGNORE_RESOURCE);
		int rlen = (nchans < rec -> GetLen()) ? nchans : rec -> GetLen();
		for (int ii = 0; ii < rlen; ii++)
		    chans[ii] = rec -> GetChannel(SITE(SITE_1 + ii));
	    	std::string rname = rec -> GetName();
	    	rec -> Stuff(rname.c_str(), pgid, &(chans.at(0)), nchans);
	    }
	    lcl_ResourcePinRecs().Add(rec, pgid);				// add back into channel based pins
		if (lcl_PinMLookup.FindLoc(rec -> GetName()) < 0)
	    	lcl_PinMLookup.Add(rec -> GetName(), pgid);
		if (utl_PinMLLookup.FindLoc(rec -> GetName()) < 0)
	    	utl_PinMLLookup.Add(rec -> GetName(), pgid);
	}
    }
}

// ***************************************************************************** 

void UTL_CreateTesterBusResurcesForUserPins()
{
    // Create rester bus resource for user pins (Type: EV_PIN) 
    {
        BaseSymbol *pin_obj_list[32*1024];
        int num_user_pin_groups = TR_GetNumOfNames(EV_PIN);
        int NumPinObjects = EV_GetObjectPtrList(pin_obj_list, 32*1024, EV_PIN, NULL, TRUE);
        for (int ii = 0; ii < NumPinObjects; ii++) {
            EVO_Pin *pPtr = static_cast<EVO_Pin *>(pin_obj_list[ii]);
            int pgid = pPtr->GetPinNumber();
            const UTL::PinML pgPinML = UTL_GetPinMLFromPgid(pgid);
            const utl_IPinML iPins = UTL_GetInternalPinML(pgPinML);
            Cosmos::BitMask pinMask;
            int numPins = iPins.GetNumPins();
            for (SiteIter siteIter = LoadedSites.Begin(); !siteIter.End(); ++siteIter) {
                SITE site = siteIter.GetValue();
                for (int pinIndex = 0; pinIndex < numPins; ++pinIndex) {
                    const utl_PinSRec &pinSrec(iPins.GetPinRec(site, pinIndex));
                    const Core::ResourceItem &rItem(pinSrec.GetTesterBusResourceItem());
                    if (rItem.getMask().any()) {
                        pinMask += rItem.getRsrcNum();
                    }
                }
            }
            std::stringstream pinName;
            pinName <<"Pin_" << pPtr->GetName();
            Core::ResourceManager::Reference().createResourceGroup(pinName.str(), pinMask);
        } // for (int ii = 0; ...)
    }
    // Create rester bus resource for user pin group (Type: EV_PIN_GROUP) 
    {
        BaseSymbol *pg_obj_list[1024];
        int num_user_pin_groups = TR_GetNumOfNames(EV_PIN_GROUP);
        int NumPinGroupObjects = EV_GetObjectPtrList(pg_obj_list, 1024, EV_PIN_GROUP, NULL, TRUE);
        for (int ii = 0; ii < NumPinGroupObjects; ii++) {
            EVO_PinGroup *pgPtr = static_cast<EVO_PinGroup *>(pg_obj_list[ii]);
            if (pgPtr != NULL) {
                int pgid = pgPtr->GetGroupID();
                const UTL::PinML pgPinML = UTL_GetPinMLFromPgid(pgid);
                const utl_IPinML iPins = UTL_GetInternalPinML(pgPinML);
                Cosmos::BitMask groupMask;
                int numPins = iPins.GetNumPins();
                for (SiteIter siteIter = LoadedSites.Begin(); !siteIter.End(); ++siteIter) {
                    SITE site = siteIter.GetValue();
                    for (int pinIndex = 0; pinIndex < numPins; ++pinIndex) {
                        const utl_PinSRec &pinSrec(iPins.GetPinRec(site, pinIndex));
                        const Core::ResourceItem &rItem(pinSrec.GetTesterBusResourceItem());
                        if (rItem.getMask().any()) {
                            groupMask += rItem.getRsrcNum();
                        }
                    }
                }
                std::stringstream groupName;
                groupName <<"PinGrp_" << pgPtr->GetName();
                Core::ResourceManager::Reference().createResourceGroup(groupName.str(), groupMask);
            } // if (pgPtr != NULL)
        } // for (int ii = 0; ...)
    }
}

// ***************************************************************************** 

void UTL_CreateChannelBasedPins()
{
	// first clear out the previous versions
    utl_PgidByResource.clear();
    utl_PgidTable<utl_PinRec> &pgid_table = lcl_ResourcePinRecs();
    int nrecs = pgid_table.GetNumObjects();
    for (int zz = 0; zz < nrecs; zz++) {
        utl_PinRec *rec = pgid_table.GetObject(zz);
        if ((rec != NULL) && (rec -> IsDynamicPin() == false))		// Do not delete dynamic pins, they will be trasferred below
            delete rec;
    }
    lcl_ResourcePinRecs().Erase();
								// now rebuild new structure
    UTL_RESOURCE_MANAGER* mgr = UTL_RESOURCE_MANAGER::instance();
    Core::ResourceManager &tbusRMgr(Core::ResourceManager::Reference());
    UtlRsrcNumToTesterBusRsrcMap &utlRsrcNumToTesterBusRsrcMap(lcl_UtlRsrcNumToTesterBusRsrcMap());
    int ndesc = mgr -> GetDescriptorNum();
    utl_PgidByResource.resize(mgr -> GetMaxResource() + 1 + (lcl_FirstSingleSitePgid - lcl_FirstResourcePgid), -1);
    utl_TransferDynamicPins();
	int NextResourcePgid = lcl_FirstSingleSitePgid;
    for (int di = 0; di < ndesc; di++) {
		UTL_RESOURCE_DESCRIPTOR *desc = mgr -> GetDescriptorByIndex(di);
		if ( (desc != NULL) && (desc->HasPinlessHardwareType() == false) ) {
			int numr = desc -> GetResourceNum();
			for (int ii = 0; ii < numr; ii++) {
				int res = desc -> GetResource(ii);
				if (res != UTL_NULL_RESOURCE) {
					const char *rname = desc -> GetResourceName(res);
					const int  rinst  = ii ;
                    int hwRsrcNum(tbusRMgr.getResourceId(rname).getMask().first());
                    if (hwRsrcNum >= 0) {
                        utlRsrcNumToTesterBusRsrcMap[res] = &(tbusRMgr.getResourceItem(hwRsrcNum));
                    }
					//
					//	must check hardware type below by resource and not instance because of the FX pin lookup table 
					//
					if ( desc->GetHardwareType( res ) >= 0 ) {
						if ((res >= 0) && (res < utl_PgidByResource.size()) && (utl_PgidByResource[res] == -1) && (rname != NULL)) {
							int pgid = lcl_FirstSingleSitePgid + res;
							utl_PinRec *rec = new utl_PinRec(rname, pgid, res);
							utl_PgidByResource[res] = pgid;
							lcl_ResourcePinRecs().Add(rec, pgid);
//	#define	DEBUGGING 
#ifdef	DEBUGGING 
							printf( "\t  #######   UTL_CreateChannelBasedPins : pgid %6d : firstResource %5d / rinst %5d : hwType %3d : rname %-20s :: instr %-16s : legacy res type %4d\n",
								pgid, desc->GetFirstResource(), rinst, desc->GetHardwareType( res ), rname, desc->GetResourceTypeName(), desc->GetLegacyResourceType( res ) );
#endif
						}
					}
				}
			}
		}
	}
// 	UTL_CreateTesterBusResurcesForUserPins();
}

// ***************************************************************************** 

bool UTL_UpdatePinMap(int slot, int from_chan, int to_chan)
{
    if (utl_IsPinMapOpenForUpdate() && (slot >= 0) && (from_chan >= 0) && (to_chan >= 0)) {
		int ii = 0;
							// update lcl_ActivePinRecs
		int num = lcl_ActivePinRecs().GetNumObjects();
		for (ii = 0; ii < num; ii++) {
			utl_PinRec *rec = lcl_ActivePinRecs().GetObject(ii);
			if ((rec != NULL) && (rec -> Substitute(slot, from_chan, to_chan)))
				lcl_PinMapUpdated = true;
		}
							// update lcl_ResourcePinRecs
		num = lcl_ResourcePinRecs().GetNumObjects();
		for (ii = 0; ii < num; ii++) {
			utl_PinRec *rec = lcl_ResourcePinRecs().GetObject(ii);
			if ((rec != NULL) && (rec -> Substitute(slot, from_chan, to_chan)))
				lcl_PinMapUpdated = true;
		}
							// update utl_PinMLByPgid
		if (lcl_PinMapUpdated) {
			num = utl_PinMLByPgid().GetNumObjects();
			for (ii = 0; ii < num; ii++) {
				utl_PinML *ipinml = utl_PinMLByPgid().GetObject(ii);
				if (ipinml != NULL)
					ipinml -> MarkDriverCacheDirty();
			}
		}
		return true;
    }
    return false;
}

bool utl_WasPinMapUpdated()
{
    return lcl_PinMapUpdated;
}

bool utl_IsPinMapOpenForUpdate()
{
    return lcl_PinMapOpenForUpdate;
}

void utl_SetUpdateMode(bool mode)
{
    lcl_PinMapOpenForUpdate = mode;
}

// ***************************************************************************** 
// utl_PinRec class
// Pgid numbers of zero or greater represent DUT pins which are programmed normally as part of
// Adapterboard resolve in a Unison test program. The pgid value for no pgid is -1 (negative 1).
// A pgid value greater than or equal to the lcl_FirstSingleSitePgid variable indicates a resource based 
// pgid of which one of these are created for each valid (configured) resource found in the UTL_RESOURCE_MANAGER.


const utl_PinRec *utl_PinRec::FindByPgid(int pgid)
{
	return (pgid >= lcl_FirstResourcePgid ? lcl_ResourcePinRecs()[pgid] : lcl_ActivePinRecs()[pgid]);
}

utl_PinRec::
utl_PinRec(const char *name, int pgid, int res) : Res(NULL), Len(0), Name(), Pgid(-1), PinUsed(false), HWTypes(),
							ValidationHWTypes()
{
    Stuff(name, pgid, &res, 1);
}

void utl_PinRec::
Stuff(const char *name, int pgid, utl_PinSRec *res, int nres)
{
    Name = name;
    if (Res != NULL) {
        if (nres > Len) {
            delete[] Res;
            Res = NULL;
            Len = 0;
        }
    }
    HWTypes.Clear();
    UTL_RESOURCE_MANAGER* mgr = UTL_RESOURCE_MANAGER::instance();
    if ((res != NULL) && (nres > 0)) {
        if (Res == NULL)
            Res = new utl_PinSRec[nres];
        for (int ii = 0; ii < nres; ii++)
            Res[ii] = res[ii];
        Len = nres;
        PinUsed = true;
	Pgid = pgid;
    }
}

void utl_PinRec::
Stuff(const char *name, int pgid, int *res, int nres, int *val_hwtypes, int num_hwtypes)
{
    Name = name;
    if (Res != NULL) {
        if (nres != Len) {
            delete[] Res;
            Res = NULL;
            Len = 0;
        }
    }
    HWTypes.Clear();
    ValidationHWTypes.Clear();
    UTL_RESOURCE_MANAGER* mgr = UTL_RESOURCE_MANAGER::instance();
    if ((res != NULL) && (nres > 0)) {
        if (Res == NULL)
            Res = new utl_PinSRec[nres];
        for (int ii = 0; ii < nres; ii++) {
            Res[ii].Set(res[ii], 0, pgid, (pgid >= lcl_FirstSingleSitePgid) ? ACTIVE_SITES : SITE(SITE_1 + ii));
	    if (Res[ii].CheckForErrors(name))
	    	HWTypes += Res[ii].GetHardwareType();
 	}
        Len = nres;
        PinUsed = true;
	Pgid = pgid;
    }
    else if ((res != NULL) && (nres < 1)) {		// indicates a NULL_PIN
	int nsites = 0;
	const SITE *sites = utl_Sites::GetLoadedSites(nsites);
	Len = (nsites > 0) ? (sites[nsites - 1] - SITE_1) + 1 : 1;
        if (Res == NULL)
            Res = new utl_PinSRec[Len];
	for (int ii = 0; ii < Len; ii++) {
	    Res[ii].Set(-1, 0, pgid, SITE(SITE_1 + ii));
	    HWTypes += Res[ii].GetHardwareType();
	}
        PinUsed = true;
	Pgid = pgid;
    }
    if ((val_hwtypes != NULL) && (num_hwtypes > 0))
	for (int ii = 0; ii < num_hwtypes; ii++)
	    ValidationHWTypes += val_hwtypes[ii];
}

bool utl_PinRec::IsResourcePin() const
{
	return (Pgid >= lcl_FirstSingleSitePgid);
}

bool utl_PinRec::IsDynamicPin() const
{
	return ((Pgid >= lcl_FirstResourcePgid) && (Pgid < lcl_FirstSingleSitePgid));
}

bool utl_PinRec::Substitute(int slot, int from_chan, int to_chan)
{
	bool ret = false;
	for (int ii = 0; ii < Len; ii++)
		if (Res[ii].Substitute(slot, from_chan, to_chan))
			ret = true;
	return ret;
}

const char *utl_PinRec::
GetChannelName(SITE site) const
{
    if (IsResourcePin())
	return GetName();
    if ((site >= SITE_1) && (site <= Len) && (Res[site - 1].GetResource() >= 0)) {
	UTL_RESOURCE_MANAGER* mgr = UTL_RESOURCE_MANAGER::instance();
	if (mgr != NULL)
	    return mgr -> GetResourceName(Res[site - 1].GetResource());
    }
    return "";
}

const IntM utl_PinRec::
GetResourceInstance() const
{
    IntM ret(-1);
    if ( Res != NULL )
    {
        int nsites = 0;
        UTL_RESOURCE_MANAGER* mgr = UTL_RESOURCE_MANAGER::instance();
        const UTL::SITE *sites = utl_Sites::GetLoadedSites(nsites);
        for ( int ii = 0; ii < nsites; ii++ )
        {
            SITE site = sites[ii];
            ret[site] = mgr->GetAdapterInstance(Res[(int)(site - 1)].GetResource());
        }
    }
    return ret;
}

const IntM utl_PinRec::GetSlotNumber() const
{
    IntM ret(-1);
    if ( Res != NULL ) {
        int nsites = 0;
        const UTL::SITE *sites = utl_Sites::GetLoadedSites(nsites);
        for ( int ii = 0; ii < nsites; ii++ ) {
            SITE site = sites[ii];
            ret[site] = Res[(int)(site - 1)].GetBoardSlot();
        }
    }
    return ret;
}

const IntM utl_PinRec::GetSlotChannel() const
{
    IntM ret(-1);
    if ( Res != NULL ) {
        UTL_RESOURCE_MANAGER* mgr = UTL_RESOURCE_MANAGER::instance();
        int nsites = 0;
        const UTL::SITE *sites = utl_Sites::GetLoadedSites(nsites);
        for ( int ii = 0; ii < nsites; ii++ ) {
            SITE site = sites[ii];
            int slot = -1, chan = -1;
            mgr->GetSlotAndAdapterChannel(Res[(int)(site - 1)].GetResource(), slot, chan);
            ret[site] = chan;
        }
    }
    return ret;
}

FloatM utl_PinRec::GetPathResistance() const
{
    FloatM ret(0.0);
    if (Res) {
        int nsites = 0;
        const UTL::SITE *sites = utl_Sites::GetLoadedSites(nsites);
        for (int idx = 0; idx < nsites; ++idx) {
            SITE site = sites[idx];
            ret[site] = Res[(int)(site - 1)].GetPathResistance();
        }
    }
    return ret;
}

void utl_PinRec::SetPathResistance(UTL::SITE site, double resistance)
{
    if ((site >= SITE_1) && (site <= Len) && (Res[site - 1].GetResource() >= 0))
        Res[site - 1].SetPathResistance(resistance);
}

// ***************************************************************************** 
// utl_PinM class

const UTL::StringS utl_PinM::GetName() const
{
    const utl_PinRec *rec((HD.RD.Type == UTL::SV_PIN) ? utl_PinRec::FindByPgid(HD.RD.GetPgid()) : NULL);
    if (rec != NULL) {
		const char *pname = rec -> GetName();
		if ((pname != NULL) && (strlen(pname) > 0))
			return pname;
        EV_Pgid pgid(GetPgid());
		if (pgid.IsPin())
			return pgid.GetName();
    }
    return "UTL_VOID";
}

std::string utl_PinM::GetInstrumentNames() const
{
    if (Valid()) {
        Loadboard *lbd = static_cast<Loadboard *>(EV_CURTP->GetActiveLoadboard());
        if (lbd) {
            const PackagePin *pin = lbd->GetPin(GetPgid(), true);
            if (pin) {
                const Connection *conn = pin->GetConnection();
                if (conn)
                    return conn->GetInstrumentNames();
            }
        }
    }
    return "";
}

// ***************************************************************************** 
// PinM class

PinM::
PinM() : BasicVar(SV_PIN, SV_SCALAR_M, 0)
{
    HD = utl_PinM().GetHandle();
}

PinM::
PinM(const char *str) : BasicVar(SV_PIN, SV_SCALAR_M, 0)
{
    utl_PinM temp;
    if (str != NULL) {
        int pgid = lcl_PinMLookup.Find(str,true);
        if ((pgid < 0) && (EV_CURTP -> IsUDSProgram() == false)) {	// see if it is a defined user pin and do warning if not
            stringstream strm;
            strm << "Invalid PinM variable, specified pin \"" << str << "\" is not defined.";
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, strm.str().c_str());
        }
	temp.SetPgid(pgid);
    }
    utl_PinM::GetPinM(HD) = temp;
}

PinM::
PinM(const StringS &Str) : BasicVar(SV_PIN, SV_SCALAR_M, 0)
{
    utl_PinM temp;
    const char *str = (const char *)Str;
    if (str != NULL) {
        int pgid = lcl_PinMLookup.Find(str,true);
        if ((pgid < 0) && (EV_CURTP -> IsUDSProgram() == false)) {	// see if it is a defined user pin and do warning if not
            stringstream strm;
            strm << "Invalid PinM variable, specified pin \"" << str << "\" is not defined.";
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, strm.str().c_str());
        }
	temp.SetPgid(pgid);
    }
    utl_PinM::GetPinM(HD) = temp;
}

PinM::
PinM(const MagicVar &ot) : BasicVar(SV_PIN, SV_SCALAR_M, 0)
{
    HD = utl_PinM().GetHandle();
    utl_SVHdr &hd = utl_SVHdr::GetHdr(HD);
    const utl_SVHdr &ohd = utl_SVHdr::GetHdr(((const PinM *)&ot) -> HD);
    hd.RD.MType = ohd.RD.MType;
}

PinM::
PinM(const PinM &ot) : BasicVar(SV_PIN, SV_SCALAR_M, 0)
{
    const utl_SVHdr &ohd = utl_SVHdr::GetHdr(ot.HD);
    if (ohd.RD.Type == SV_PIN && ohd.RD.Cfg == SV_SCALAR_M)
        utl_PinM::GetPinM(HD) = utl_PinM::GetPinM(ot.HD);
    else {
        HD = utl_PinM().GetHandle();
        utl_SVHdr &hd = utl_SVHdr::GetHdr(HD);
        hd.RD.MType = ohd.RD.MType;
    }
}

PinM::
~PinM()
{
    HD = UTL_HDVOID;
}

PinM &PinM::
operator = (const MagicVar &ot) 
{   
    HD = utl_PinM().GetHandle();
    utl_SVHdr &hd = utl_SVHdr::GetHdr(HD);
    const utl_SVHdr &ohd = utl_SVHdr::GetHdr(((const PinM *)&ot) -> HD);
    hd.RD.MType = ohd.RD.MType;
    return *this;
}

PinM &PinM::
operator = (const PinM &ot)
{
    utl_PinM::GetPinM(HD) = utl_PinM::GetPinM(ot.HD);
    return *this;
}

PinM &PinM::
operator = (const char *str)
{
    utl_PinM temp;
    if (str != NULL) {
        int pgid = lcl_PinMLookup.Find(str,true);
        if ((pgid < 0) && (EV_CURTP -> IsUDSProgram() == false)) {	// see if it is a defined user pin and do warning if not
            stringstream strm;
            strm << "Invalid PinM variable, specified pin \"" << str << "\" is not defined.";
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, strm.str().c_str());
        }
	temp.SetPgid(pgid);
    }
    utl_PinM::GetPinM(HD) = temp;
    return *this;
}

PinM &PinM::
operator = (const StringS &Str)
{
    utl_PinM temp;
    const char *str = (const char *)Str;
    if (str != NULL) {
        int pgid = lcl_PinMLookup.Find(str,true);
        if ((pgid < 0) && (EV_CURTP -> IsUDSProgram() == false)) {	// see if it is a defined user pin and do warning if not
            stringstream strm;
            strm << "Invalid PinM variable, specified pin \"" << str << "\" is not defined.";
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, strm.str().c_str());
        }
	temp.SetPgid(pgid);
    }
    utl_PinM::GetPinM(HD) = temp;
    return *this;
}

bool PinM::
operator == (const MagicVar &ot) const
{
    const utl_SVHdr &hd = utl_SVHdr::GetHdr(HD);
    const utl_SVHdr &ohd = utl_SVHdr::GetHdr(((const PinM *)&ot) -> HD);
    return ((hd.RD.GetPgid() != -1) || (hd.RD.MType != ohd.RD.MType)) ? false : true;
}

bool PinM::
operator != (const MagicVar &ot) const
{
    const utl_SVHdr &hd = utl_SVHdr::GetHdr(HD);
    const utl_SVHdr &ohd = utl_SVHdr::GetHdr(((const PinM *)&ot) -> HD);
    return ((hd.RD.GetPgid() != -1) || (hd.RD.MType != ohd.RD.MType)) ? true : false;
}   

bool PinM::
operator == (const PinM &ot) const
{
    return (utl_PinM::GetPinM(HD) == utl_PinM::GetPinM(ot.HD));
}

bool PinM::
operator != (const PinM &ot) const
{
    return (utl_PinM::GetPinM(HD) != utl_PinM::GetPinM(ot.HD));
}

PinML PinM::
operator + (const PinM &ot) const
{
    PinML temp(*this);
    temp += ot;
    return temp;
}

PinML PinM::
operator + (const GlobalPinM &ot) const
{
    PinML temp(*this);
    temp += ot.Value();
    return temp;
}

PinML PinM::
operator + (const PinML &ot) const
{
    PinML temp(*this);
    temp += ot;
    return temp;
}

PinML PinM::
operator + (const GlobalPinML &ot) const
{
    PinML temp(*this);
    temp += ot.Value();
    return temp;
}

bool PinM::
ValidPin() const
{
    return utl_PinM::GetPinM(HD).Valid();
}

const StringS PinM::
GetName() const
{
    return utl_PinM::GetPinM(HD).GetName();
}

const StringS PinM::
GetChannelName(SITE site) const
{
    return utl_PinM::GetPinM(HD).GetChannelName(site);
}

const IntM PinM::
GetResourceInstance() const
{
    return utl_PinM::GetPinM(HD).GetResourceInstance();
}

const IntM PinM::
GetSlotNumber() const
{
    return utl_PinM::GetPinM(HD).GetSlotNumber();
}

const IntM PinM::
GetSlotChannel() const
{
    return utl_PinM::GetPinM(HD).GetSlotChannel();
}

const StringS PinM::
GetPinType() const
{
    if (utl_PinM::GetPinM(HD).Valid()) {
        int pgid = utl_PinM::GetPinM(HD).GetPgid();
        Loadboard *LB = (Loadboard *)EV_CURTP -> GetActiveLoadboard();
        if (LB != NULL) {
            PackagePin *PP = LB -> GetPin(pgid, TRUE);
            if (PP != NULL) {
                StringS ret = PP -> GetPinType();
                return ret;
            }
        }
    }
    return UTL_VOID;
}

void PinM::
Clear()
{
    if (utl_PinM::GetPinM(HD).GetParentPinML() != NULL)
        utl_SVReportError(UTL_ERR_CHANGE_NOT_ALLOWED, "Attempt to clear a pin that belongs to a PinML");
    else
        BasicVar::Clear();
}

int utl_PinGetInternalConstraintType(const PintypeConstraintTypeS &type)
{
    switch(type) {
       	case UTL::PINTYPE_VOLTAGE:	return EVP_PinVoltage;
       	case UTL::PINTYPE_CURRENT:	return EVP_PinCurrent;
       	case UTL::PINTYPE_VIH:		return EVP_Vih;
       	case UTL::PINTYPE_VIL:		return EVP_Vil;
       	case UTL::PINTYPE_VOH:		return EVP_Voh;
       	case UTL::PINTYPE_VOL:		return EVP_Vol;
       	case UTL::PINTYPE_IOH:		return EVP_Ioh;
       	case UTL::PINTYPE_IOL:		return EVP_Iol;
       	case UTL::PINTYPE_VREF:		return EVP_Vref;
       	case UTL::PINTYPE_CLAMP_HI:	return EVP_ClampHi;
       	case UTL::PINTYPE_CLAMP_LO:	return EVP_ClampLo;
       	case UTL::PINTYPE_DECOUPLING:	return EVP_LoadComp;
       	case UTL::PINTYPE_POWER_LEVEL:	return EVP_PowerLevel;
	case UTL::PINTYPE_VOB:		return EVP_Vob;
	case UTL::PINTYPE_VOD:		return EVP_Vod;
	case UTL::PINTYPE_VCOM:		return EVP_Vcom;
	case UTL::PINTYPE_VSWING:	return EVP_Vswing;
    	default:
	    break;
    }
    return -1;
}

bool PinM::
GetConstraints(const PintypeConstraintTypeS &type, FloatM &Min, FloatM &Max) const
{
    if (utl_PinM::GetPinM(HD).Valid()) {
        int pgid = utl_PinM::GetPinM(HD).GetPgid();
        // VerifyPinGroup will return false when inside an ART or SUT
        if (VerifyPinGroup(pgid) || EV_CURTP->GetCSIndex(pgid) != 0) {
            EVO_PTConstraint * ptcs = EV_CURTP->GetConstraint(pgid);
			int index = utl_PinGetInternalConstraintType(type);
            if ((ptcs != NULL) && (index >= 0)) {
				Min = ptcs -> GetMinValue(index);
				Max = ptcs -> GetMaxValue(index);
				return true;
			}
		}
    }
    return false;
}

void PinM::SetPathResistance(const FloatM &resistance)
{
    if (resistance == UTL::UTL_VOID)
        return;

    int nsites = 0;
    const UTL::SITE *sites = utl_Sites::GetActiveSites(nsites);
    for (int idx = 0; idx < nsites; ++idx) {
        SITE site = sites[idx];
        if (resistance[site] != UTL::UTL_VOID)
            utl_PinM::GetPinM(HD).SetPathResistance(site, resistance[site]);
    }
}

FloatM PinM::GetPathResistance() const
{
    return utl_PinM::GetPinM(HD).GetPathResistance();
}

//-------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------
// utl_PinSRec class
utl_PinSRec::utl_PinSRec()
{
	Reset();
}

utl_PinSRec::utl_PinSRec(const utl_PinSRec &rhs, bool enable)
{
	*this = rhs;
	if (enable == false)
		Res = -1;
}

utl_PinSRec::~utl_PinSRec()
{
}

utl_PinSRec &utl_PinSRec::operator=(const utl_PinSRec &rhs)
{
	if (&rhs != this) 
		memcpy(this, &rhs, sizeof(*this));

	return *this;
}

void utl_PinSRec::Reset()
{
	memset(this, char(-1), sizeof(*this));
	Site = UTL::NO_SITES;
	_tbusRsrcItem = &Core::ResourceManager::Reference().getNullResourceItem();
        PathResistance = 0.0;
}

void utl_PinSRec::Set(const utl_PinSRec &rhs, int index)
{
	memcpy(this, &rhs, sizeof(*this));
	Index = index;
}

void utl_PinSRec::Set(int res, int index, int pgid, SITE site)
{
    Res = res;
    Index = index;
    Pgid = pgid;
    Site = site;

    EV_Pgid Pgid(pgid);
    if (Pgid.IsPin()) {
	EVO_PinType *PT = Pgid.GetEVO_PinType();
	if (PT != NULL)
	    PTID = PT -> GetPinTypeID();
    }

    Core::ResourceManager &tbusRMgr(Core::ResourceManager::Reference());
    Core::ResourceItem &nullRItem(tbusRMgr.getNullResourceItem());
    _tbusRsrcItem = &nullRItem;

    UTL_RESOURCE_MANAGER* mgr = UTL_RESOURCE_MANAGER::instance();
    UtlRsrcNumToTesterBusRsrcMap &utlRsrcNumToTesterBusRsrcMap(lcl_UtlRsrcNumToTesterBusRsrcMap());
    auto itr(utlRsrcNumToTesterBusRsrcMap.find(res));
    if (itr != utlRsrcNumToTesterBusRsrcMap.end()) {
        _tbusRsrcItem = itr->second;
    }
    else {
        const char *rsrcName(mgr -> GetResourceName(Res));
        if (rsrcName != NULL) {
            int hwRsrcNum(tbusRMgr.getResourceId(rsrcName).getMask().first());
            if (hwRsrcNum >= 0) {
                _tbusRsrcItem = &tbusRMgr.getResourceItem(hwRsrcNum);
                utlRsrcNumToTesterBusRsrcMap[res] = _tbusRsrcItem;
            }
        }
    }

    if ((Res >= 0) && (mgr -> GetLegacyResourceType(Res) != EVc_GroundPin)) {		// Handle GND as a NullPin PinType would
        HWType = mgr -> GetHardwareType(Res);
        Instance = mgr -> GetInstance(Res); 
        int slot = -1, chan = -1;
        mgr->GetSlotAndChannel(Res, slot, chan);
        Slot = slot;
        Channel = chan;
        if (pgid < lcl_FirstResourcePgid) { // Dynamic Pin Validation   
			std::pair<std::multimap<int, int>::iterator, std::multimap<int, int>::iterator> find_range;
			std::multimap<int, int>::iterator iter;

            find_range = lcl_SharedPinsByRes.equal_range(res);
            bool pgid_exists = false;
            for (iter = find_range.first; iter !=find_range.second; ++iter) {
                int other_pgid = (*iter).second;
                if (other_pgid == pgid ) {
                    pgid_exists = true;
                }
                else {
                    lcl_SharedPinsByPgid.insert(std::pair<int, int>(other_pgid, pgid));
                    lcl_SharedPinsByPgid.insert(std::pair<int, int>(pgid, other_pgid));
                }
                }

            // to avoid same multiple entries of same pair (in case of shared pins)
            if (pgid_exists==false)
                lcl_SharedPinsByRes.insert(std::pair<int, int>(res, pgid));
		}
    }
    else if (res == lcl_IGNORE_RESOURCE)		// indicates a removed site
		HWType = utl_PinSRec::MaxHWType;
    else if (res == -2)
	SetAsSkip();
    else
		HWType = utl_PinSRec::MaxHWType;		// max hardware type for now

	if (_tbusRsrcItem != &nullRItem) {
		Cosmos::Mutex::Lock lock(lcl_DataMutex); // Maintain list of RsrcItem to PinSRec (first one).
		if (lcl_RItemToPinSRec.find(_tbusRsrcItem->getRsrcNum()) == lcl_RItemToPinSRec.end()) {
			lcl_RItemToPinSRec[_tbusRsrcItem->getRsrcNum()] = *this;
			/*
			Cosmos::ThreadTagger tagger;
			if (tagger) {
				std::string pname;
				if ((rsrcName !=0) && (rsrcName != _tbusRsrcItem->getName())) {
					pname = ", ResName=";
					pname += rsrcName;
				}

				tagger<<"RsrcToPinSRec: "<<this
					  <<", Pgid="<<std::setw(4)<<(int)Pgid
					  <<", Idx="<<std::setw(3)<<(int)Index
					  <<", Site="<<(int)Site
					  <<", Res="<<std::setw(5)<<(int)Res
					  <<", Slot="<<std::setw(2)<<(int)Slot
					  <<", Chan="<<std::setw(2)<<(int)Channel
					  <<", Instance="<<std::setw(3)<<(int)Instance
					  <<std::hex
					  <<", Ptid="<<(int)PTID
					  <<", HTyp="<<(int)HWType
					  <<std::dec
					  <<pname<<", Rsrc="<<*_tbusRsrcItem
					  <<std::endl;
			}
			*/
		}
	}
}

void utl_PinSRec::defineRsrcItemLookup(const LTXC::Core::ResourceItem &ritem, const utl_PinSRec &srec)
{
	Cosmos::Mutex::Lock lock(lcl_DataMutex); // AdapterBoard redefine replaces any prior reference.
	lcl_RItemToPinSRec[ritem.getRsrcNum()] = srec;
}

const utl_PinSRec &utl_PinSRec::Lookup(const LTXC::Core::ResourceItem &ritem)
{
	Cosmos::Mutex::Lock lock(lcl_DataMutex);
	PinSRecLookup::const_iterator itr(lcl_RItemToPinSRec.find(ritem.getRsrcNum()));
	if (itr != lcl_RItemToPinSRec.end()) 
		return itr->second;
	return NullPinSRec();
}

const Core::ResourceItem &utl_PinSRec::LookupRsrcItemByUtlRsrcNum(int utlResourceNum)
{
    const UtlRsrcNumToTesterBusRsrcMap &utlRsrcNumToTesterBusRsrcMap(lcl_UtlRsrcNumToTesterBusRsrcMap());
    UtlRsrcNumToTesterBusRsrcMap::const_iterator itr(utlRsrcNumToTesterBusRsrcMap.find(utlResourceNum));
    if (itr != utlRsrcNumToTesterBusRsrcMap.cend())
        return *(itr->second);
    return Core::ResourceManager::Reference().getNullResourceItem();
}

bool utl_PinSRec::CheckForErrors(const char *name) const
{
    extern int tr_sw_test_program;
    extern bool LtxUnitTestProgram;
    if (((Res < 0) || (Res >= 32767)) && (Res != lcl_IGNORE_RESOURCE) && (Res != -2)) {
        if (LtxUnitTestProgram == true) {
			std::stringstream strm;
            strm << "Adapterboard resolve, Pin " << name << ", Site " << Site << ": Invalid resource (" << Res << ").";
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, strm.str().c_str());
        }
	return false;
    }
    if ((HWType < 0) && (Res != THGND)) {
        if (LtxUnitTestProgram == true && HWType != -2) {
			std::stringstream strm;
            strm << "Adapterboard resolve, Pin " << name << ", Site " << Site << ": Invalid hardware type.";
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, strm.str().c_str());
        }
	return false;
    }
    return true;
}

void utl_PinSRec::SetInvalid()
{
	Res = -1;
}

void utl_PinSRec::SetAsSkip()
{
	HWType = -2;
}

// FIXME Should return const ref
UTL::StringS utl_PinSRec::GetPinName() const
{
    EV_Pgid pgid(GetPgid());
    if (pgid.IsPin())
		return pgid.GetName();

    return _emptyStrS;
}

// FIXME Should return const ref
StringS utl_PinSRec::GetResourceName() const
{
    int res = GetResource();
    if (res >= 0) {
        static UTL_RESOURCE_MANAGER* mgr = UTL_RESOURCE_MANAGER::instance();
        if (mgr != NULL)
            return mgr -> GetResourceName(res);
    }
    return _emptyStrS;
}

bool utl_PinSRec::Substitute(int slot, int from_chanId, int to_chanId)
{
	if ((Res >= 0) && (Slot == slot) && (Channel == from_chanId)) {
		Channel = to_chanId;
		/* FIXME ** Why does this break test-cases.
		const Core::ResourceItem &nullRItem(Core::ResourceManager::Reference().getNullResourceItem());
		Core::Instrument *instr((_tbusRsrcItem == &nullRItem) 
								? Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(Slot)
								: &_tbusRsrcItem->getInstrument());
		if (instr) {
			// Try to estabilish TesterBus resource reference to support HW access.
			const Core::ResourceItemList &rItems(instr->getResourceItemList());
			_tbusRsrcItem = ((to_chanId < rItems.size()) ? rItems[to_chanId] : &nullRItem);

			Cosmos::ThreadTagger tagger;
			if (tagger) {
				tagger<<"PinSRec:"<<this<<" SUB"
					  <<", Pgid="<<std::setw(4)<<(int)Pgid
					  <<", Idx="<<std::setw(3)<<(int)Index
					  <<", Site="<<(int)Site
					  <<", Res="<<std::setw(5)<<(int)Res
					  <<", Slot="<<std::setw(2)<<(int)Slot
					  <<", Chan="<<std::setw(2)<<(int)Channel
					  <<", From="<<std::setw(2)<<(int)from_chanId
					  <<", Instance="<<std::setw(3)<<(int)Instance
					  <<std::hex
					  <<", Ptid="<<(int)PTID
					  <<", HTyp="<<(int)HWType
					  <<std::dec
					  <<", Rsrc="<<*_tbusRsrcItem
					  <<std::endl;
			}
		}
		*/
		return true;
	}
	return false;
}

//-------------------------------------------------------------------------------------
