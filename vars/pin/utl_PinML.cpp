// ****************************** Unison ***************************************
// utl_PinML.cpp
// Source for PinML helper functions/utl_PinML code
// ****************************** Unison ***************************************


#include "TestProg.hxx"
#include <string.h>
#include <Device.hxx>
#include <VarInternals.h>
#include <utl_PinML.h>
#include <UTL_ProgramConfigFlag.h>
#include <set>
#include "dev/UTLSystem.h"
#include "cosmlib/thread_support/ThreadTagger.h"

#include <boost/scope_exit.hpp>
#include <boost/make_shared.hpp>

using namespace UTL;
using namespace LTXC;

namespace { // locally instantiate the null / empty objects for global usage.
    
	Cosmos::Mutex &getPinAreaMutex() { // Make heap allocated so is available as DLL is unloaded.
        static Cosmos::Mutex *mu(new Cosmos::Mutex);
        return *mu;
    }

	const UTL_PIN2DRIVER_INFO _nullP2DInfo;
	const UTL_PIN2DRIVER_LIST _emptyP2DList;
}

const UTL_PIN2DRIVER_INFO &utl_PinDriverCache::getNullP2DInfo()  { return _nullP2DInfo;  }
const UTL_PIN2DRIVER_LIST &utl_PinDriverCache::getEmptyP2DList() { return _emptyP2DList; }

// ***************************************************************************** 

utl_PgidLookup utl_PinMLLookup;                         // All the named PinML and PinM objects
utl_PgidTable<utl_PinML>& utl_PinMLByPgid()               // All groups by pgid
{
	static utl_PgidTable<utl_PinML> *instance = new utl_PgidTable<utl_PinML>;// All groups by pgid
	return *instance;
}

int utl_PinML::AllocatedCount = 0;

// ***************************************************************************** 

void utl_PinML::SetEvPins(int npins, int * pins)
{
    if (npins)
        ev_PG_Merge_Pin_List(Pgid,npins,pins);
}

void utl_PinML::SetEvPin(int pgid)
{
  if (Pgid != -1 && pgid != -1) {
        ev_PG_Union_Equals(Pgid,pgid);
  }
}

void utl_PinML::UnsetEvPin(int pgid)
{
    if (Pgid != -1 && pgid != -1)
        ev_PG_Difference_Equals(Pgid,pgid);
}

void utl_PinML::IntersectEvPin(int pgid)
{
    if (Pgid != -1 && pgid != -1)
        ev_PG_Intersect_Equals(Pgid,pgid);
}


bool utl_PinML::AllocatePgid()
{
    if (Type == RW_PINGROUP && Pgid == -1 && EV_SharedMemory::IsMapped())
    {
        Pgid = ev_PG_Allocate(BASE_SHMINFO);
        if ((Pgid >= 0) && (utl_PinMLByPgid()[Pgid] != NULL) && (utl_PinMLByPgid()[Pgid] != this)) {
		// the generic layer can delete a pingroup out from under us and then the allocate can give us the same pgid
            utl_PinML *rec = utl_PinMLByPgid()[Pgid];
            if (rec -> Pgid >= 0)
                delete rec;
            utl_PinMLByPgid().Erase(Pgid);
        }
        GroupTransactionCount = EV_CURTP -> GetGroupTransactionCount()[Pgid - EV_GROUP_START];
        if (EV_Pgid(Pgid).IsGroup())
            EV_CURTP->SetCSIndex(Pgid, 0);
        ++AllocatedCount;
        utl_PinMLByPgid().Add(this, Pgid);
        return true;
    }
    return false;
}

bool utl_PinML::DeallocatePgid()
{
    if (Type == RW_PINGROUP && Pgid != -1 && EV_SharedMemory::IsMapped())
    {
        ev_PG_Deallocate(Pgid);
        utl_PinMLByPgid().Erase(Pgid);
        Pgid = -1;
        --AllocatedCount;
        return true;
    }
    return false;
}

bool utl_PgidLookup::Add(const char *name, int pgid)
{
    if (LU.find(name) == LU.end()) {
        int loc = Pins.size();
        Strs.push_back(name);
        Pins.push_back(pgid);
        LU[Strs.back()] = loc;
        return true;
    }
    return false;
}

int utl_PgidLookup::Find(const char *name, bool try_anyway)
{
    map_type::iterator it = LU.find(name);
    if (it != LU.end()) {
        int loc = (*it).second;
        return Pins[loc];
    }
    else if (try_anyway && EV_SharedMemory::IsMapped())
    {
        EVO_Pin *pin = (EVO_Pin *)TR_FindSymbol(name, EV_PIN);
        if (pin)
        {
            int pgid = pin->GetPinNumber();
            return pgid;
        }
    }
    return -1;
}

utl_PinML * utl_LookupPgid(int pgid, bool create = true)
{
    utl_PinML *rec = utl_PinMLByPgid()[pgid];
    // SPR142971 - GetPgid calls CheckReadOnlyGroup
    // This will ensure that rec is either up to date and has a pgid that matches the argument
    // or has been set read-write and given a new pgid that does not match the argument.
    if ( rec != NULL && rec->GetPgid() == pgid )
        return rec;
    else if ( rec )
    {
        utl_PinMLByPgid().Erase(pgid);
        rec->DecCopys();
        if ( rec->GetNumCopys() == 0 )
            rec->Reclaim();
    }

    EV_Pgid pg = pgid;
    if ( pg.Valid() )
    {
        if ( create && pg.IsGroup() )
        {
            int npins = 0;
            int *pins = pg.GetPinList(npins);
            if ( npins > 0 )
                return UTL_AddPinGroup(NULL, pgid, pins, npins);       // will create the original instance of group
        }
    }
    return NULL;
}

utl_PinML *utl_LookupGroup(const char *name)
{
    if (name != NULL) {
        int pgid = utl_PinMLLookup.Find(name);
        if (pgid >= 0) 
            return utl_LookupPgid(pgid,false);
    }
    return NULL;
}

// ***************************************************************************** 

utl_PinML * UTL_AddPinGroup(const char *name, int pgid, int *pins, int num_pins)
{
    if (pgid >= 0) {
        if ((name == NULL) || (strlen(name) < 1)) {
            utl_PinML *rec = utl_LookupPgid(pgid,false);
            if (rec == NULL) {
                EV_Pgid pg(pgid);
                if (pg.IsGroup())
                {
                    name = pg.GetName();
                    // Verify this is a group name and not an expr like P0+P1
                    // There may be a more efficient way to get this info, but
                    // as this code is only called once per PGID, this is OK.
                    EVO_PinGroup *group = static_cast<EVO_PinGroup *>(TR_FindSymbol(name, EV_PIN_GROUP));
                    if (!group)
                        name = NULL;
                }
                rec = new utl_PinML(name, pgid, pins, num_pins);
                utl_PinMLByPgid().Add(rec, pgid);
            }
            else {
                rec -> Erase();
                rec -> Stuff(NULL, pgid, pins, num_pins);
            }
            return rec;
        }
        int pgid2 = utl_PinMLLookup.Find(name);
        if (pgid2 < 0) {                        // group isn't already there
            utl_PinML *rec = utl_PinMLByPgid()[pgid];
            if (rec == NULL)
                rec = new utl_PinML(name, pgid, pins, num_pins);
            else {
               rec -> Erase(false, true);
               rec -> Stuff(name, pgid, pins, num_pins);
            }
            utl_PinMLByPgid().Add(rec, pgid);
            utl_PinMLLookup.Add(name, pgid);
            return rec;
        }
        else if (pgid2 == pgid) {
            utl_PinML *rec = utl_LookupPgid(pgid,false);
            if (rec == NULL)                    // this shouldn't happen
            {
                UTL_ReportError(UTL_ERR_INTERNAL,"Internal error");
                return NULL;
            }
            rec -> Erase();
            rec -> Stuff(name, pgid, pins, num_pins);
            return rec;
        }
        else {                                  // pin group incremental of some sort
            utl_PinML *rec = utl_LookupPgid(pgid,false);
            if (rec == NULL)                    // this shouldn't happen
            {
                UTL_ReportError(UTL_ERR_INTERNAL,"Internal error");
                return NULL;
            }
            utl_PinMLByPgid().Erase(pgid2);

            int pos = utl_PinMLLookup.Find(name);
            if (pos >= 0)       
                utl_PinMLLookup.Erase(pos);
            utl_PinMLByPgid().Add(rec, pgid);
            utl_PinMLLookup.Add(name, pgid);
            rec -> Erase();
            rec -> Stuff(name, pgid, pins, num_pins);
        }
    }
    UTL_ReportError(UTL_ERR_INTERNAL,"Internal error"); // bad data passed in, please fix it!
    return NULL;
}

void UTL_ResetPinGroups()
{
    int num = utl_PinMLLookup.GetSize();
    for (int ii = 0; ii < num; ii++) {
        int pgid = utl_PinMLLookup.GetPgid(ii);
        if (pgid >= 0) {
            utl_PinML *rec = utl_PinMLByPgid()[pgid];
            if (rec != NULL) {
                rec -> DecCopys();
                if (rec -> GetNumCopys() == 0)
                    rec -> Reclaim();
                utl_PinMLByPgid().Erase(pgid);
            }
        }
    }
}

void UTL_RemovePinGroup(int pgid)
{
    if (pgid >= 0) {
        utl_PinML *rec = utl_PinMLByPgid()[pgid];
        if (rec != NULL) {
            utl_PinMLByPgid().Erase(pgid);
            int pos = utl_PinMLLookup.FindLoc(rec -> GetName());
            if (pos >= 0)
                utl_PinMLLookup.Erase(pos);
            rec -> Erase();
            rec -> DecCopys();
            if (rec -> GetNumCopys() == 0)
                rec -> Reclaim();
			delete rec;
        }
    }
}

void UTL_AddPinGroup(int pgid, int *pins, int num_pins)
{
    if (pgid >= 0) {
        utl_PinML *rec = utl_PinMLByPgid()[pgid];
        if (rec == NULL) {
            rec = new utl_PinML(pgid, pins, num_pins);
            utl_PinMLByPgid().Add(rec, pgid);
            return;
        }
        else  {
            rec -> Erase((pins == NULL) ? false : true);
            rec -> Stuff(NULL, pgid, pins, num_pins);
            return;
        }
    }
    UTL_ReportError(UTL_ERR_INTERNAL,"Internal error"); // bad data passed in, please fix it!
}

bool UTL_UnitTestAddBus(const char *name, int pgid, int npins, int base_pgid, int base_chan, int nsites)
{
    if (name != NULL) {
	int len = (nsites < 0) ? ~nsites : nsites;
        char buff[128];
        int *chans = new int[len];
        int *pins = new int[npins];
        for (int ii = 0; ii < npins; ii++) {
            sprintf(buff, "%s%d", name, ii + 1);
            for (int st = 0; st < len; st++)
                chans[st] = base_chan + (len * ii) + st;
            UTL_AddDUTPin(buff, base_pgid + ii, chans, (nsites < 0) ? 0 : len);
            pins[ii] = base_pgid + ii;
        }
        UTL_AddPinGroup(name, pgid, pins, npins);
        delete[] chans;
        delete[] pins;
        return true;
    }
    return false;
}

bool UTL_UnitTestAddGroup(const char *name, int pgid, int start, int end)
{   
    if (name != NULL) { 
        int npins = end - start + 1;
        int *pins = new int[npins];
        for (int ii = 0; ii < npins; ii++)
            pins[ii] = start + ii;
        UTL_AddPinGroup(name, pgid, pins, npins);
        delete[] pins;
        return true;
    }
    return false;
}

// ***************************************************************************** 

const PinML UTL_GetPinMLFromResources(const int *res, int num_res)
{
    if ((res != NULL) && (num_res > 0)) {
        PinML temp;
		//	std::vector<std::string> rsrcList;
        utl_PinML *ptr = (utl_PinML *)utl_BackDoor(temp).GetPtr(SV_PIN, SV_LIST_M);
        if (ptr != NULL) {
			UTL_RESOURCE_MANAGER *utlRsrcMgr(UTL_RESOURCE_MANAGER::instance());
            for (int ii = 0; ii < num_res; ii++) {
                if ((res[ii] >= 0) && (res[ii] < utl_PgidByResource.size()) && (utl_PgidByResource[res[ii]] >= utl_GetFirstSingleSitePgid())) {
                    utl_PinMCast pc(utl_PgidByResource[res[ii]]);
                    if (pc.ValidPin()) {
                        (*ptr) += pc;
					}
                }
            }
            return temp;
        }
    }
    return UTL_VOID;
}

const utl_IPinML UTL_GetIPinMLFromResources(const int *res, int num_res)
{
    if ((res != NULL) && (num_res > 0)) {
        utl_PinDriverCache *cache = new utl_PinDriverCache(res, num_res, 1.0, 1.0);
        return cache -> GetInternalPinML();
    }
    return utl_IPinML();
}

const utl_IPinML UTL_GetIPinMLFromResources(const UTL_PinResDef *res, int num_res)
{

    if ((res != NULL) && (num_res > 0)) {
        utl_PinDriverCache *cache = new utl_PinDriverCache(res, num_res, 1.0, 1.0);
        return cache -> GetInternalPinML();
    }
    return utl_IPinML();
}

int UTL_CountBits(int word)
{
    utl_BitCountT BC(word);
    return BC.NumBitsSet();
}

int UTL_CountBits(int64_t word)
{
    utl_BitCountT BC(word);
    return BC.NumBitsSet();
}

// ***************************************************************************** 
// utl_PinML class

static const char *Tokens = " +-*\n\r";

utl_PinML *utl_PinML::
Parse(const char *name)
{
    if ((name != NULL) && strlen(name)) {
        utl_PinML *rec = utl_LookupGroup(name);         // first check for pin or pin group name
        if (rec != NULL)
            return rec;
                                                        // check if it's a pin_group
        if ((strstr(name, "+") == NULL) && (strstr(name, "-") == NULL)) {
            EVO_PinGroup *group = (EVO_PinGroup *)TR_FindSymbol(name, EV_PIN_GROUP);
            if (group != NULL) {
                EV_Pgid pg = group -> GetGroupID();
                if (pg.IsGroup()) {
                    int npins = 0;
                    int *pins = pg.GetPinList(npins);
                    utl_PinML * rec = UTL_AddPinGroup(name, (int)pg, pins, npins);
                    return rec;
                }
            }
            Expr *ee1 = BaseSymbol::ExprLookup(name);
            if ((ee1 != NULL) && (ee1 -> GetFundementalType() == EXPR_PIN)) {
                EV_Pgid pg = ee1 -> GetPgid();
                if (pg.IsGroup()) {
                    int npins = 0;
                    int *pins = pg.GetPinList(npins);
                    utl_PinML * rec = UTL_AddPinGroup(name, (int)pg, pins, npins);
                    return rec;
                }
                else if (pg.IsPin()) {
                    return NULL;
                }
            }
        }
                                                        // ask expression processor to parse it
        Expr ee;
        ee.FixType(EXPR_PIN);
        if (ee.Change(name)) {
            EV_Pgid pg = ee.GetPgid();
            int npins = 0;
            int *pins = pg.GetPinList(npins);
            if (npins > 0) {
                rec = utl_PinML::ObtainObj(pins, npins);
                rec -> DecCopys();			// ObtainObj set the NumCopys to 1, need to to be zero coming out of Parse
                return rec;
            }
        }
    }
    return NULL;
}

void utl_PinML::
NotifyRefsOfChange()
{
    if (GetNumRefs() > 0) {
        for (list<utl_BasicRef *>::iterator it1 = Refs.begin(); it1 != Refs.end(); it1++) {
            if ((*it1) != NULL)
                (*it1) -> ParentChange();
        }
    }
}

void utl_PinML::
NotifyRefsOfDelete()
{
    if (GetNumRefs() > 0) {
        for (list<utl_BasicRef *>::iterator it1 = Refs.begin(); it1 != Refs.end(); it1++) {
            if ((*it1) != NULL)
                (*it1) -> ParentDelete(); 
        }
    }
}

// verifies that group is in sync with enVision Pgids, returns true if group is an enVision group.
bool utl_PinML::CheckDirtyStatus(bool clear)
{
    if (IsReadOnlyGroup()) {                    // resolved at least once, see if it's dirty
        int &flag = EV_CURTP -> GetGroupFlags()[Pgid - EV_GROUP_START];
        const int count = EV_CURTP -> GetGroupTransactionCount()[Pgid - EV_GROUP_START];
        if (clear) 
            flag &= ~(EVP_UTL_Dirty | EVP_UTL_Allocated | EVP_UTL_Deallocated | EVP_UTL_Recreated);
        else if (flag & EVP_UTL_Dirty) {
            if (GroupTransactionCount != count) {
                UnsetReadOnly();
                flag &= ~EVP_UTL_Dirty;     // acknowledge update
            }
            /*
            if (flag & (EVP_UTL_Recreated | EVP_UTL_Deallocated)) {     // pin group got deallocated benieth us
                if (flag & EVP_UTL_Recreated)
                    Erase(false,true);
                else // If the group was deallocated, keep the PinML as is but make it a read-write PinML with a new Pgid
                    UnsetReadOnly();
                flag &= ~(EVP_UTL_Recreated | EVP_UTL_Deallocated | EVP_UTL_Dirty);     // acknowledge update
            }*/
            else {
                EV_Pgid pg(Pgid);
                if (pg.IsGroup()) {
                    int npins = 0;
                    int *pins = pg.GetPinList(npins);
                    Stuff(NULL, Pgid, pins, npins);
                    flag &= ~(EVP_UTL_Dirty | EVP_UTL_Allocated | EVP_UTL_Deallocated | EVP_UTL_Recreated);
                }
                else {
                    Erase(false,true);
                    flag &= ~(EVP_UTL_Recreated | EVP_UTL_Deallocated | EVP_UTL_Dirty);
                }
            }
            MarkDriverCacheDirty();
        }
        return IsReadOnlyGroup();
    }
    else if (Pgid < 0) {                        // check to see if it needs it's initial resolve
        const char *name = Name.c_str();
        if ((name != NULL) && (strlen(name) > 0)) {
            utl_PinML *rec = Parse(name);
            if (rec != NULL)
                (*this) = (*rec);

            return IsReadOnlyGroup();
        }
        else {
            if (Type == UNINITIALIZED_PINML || Type == RW_PINGROUP)
                UnsetReadOnly();
            return IsReadOnlyGroup();
        }
    }
    return false;
}

void utl_PinML::Stuff(const char *name, int pgid, int *pins, int npins)
{
    if (Pgid == -1 && name == NULL && Type == UNINITIALIZED_PINML)
        Type = RW_PINGROUP;

    PS.Erase();
    Pins.resize(npins);
    if ((npins > 0) && (pins != NULL)) {
        for (int ii = 0; ii < npins; ++ii) {
            Pins[ii] = utl_PinMCast(pins[ii],this);
            PS.Set(pins[ii]);
        }
    }
    if (pgid >= 0)
    {
        Pgid = pgid;
        if (Type == RO_PINGROUP)
            GroupTransactionCount = EV_CURTP -> GetGroupTransactionCount()[Pgid - EV_GROUP_START];
    }
    if (name != NULL)
        Name = name;
    MarkDriverCacheDirty();
    CheckDirtyStatus(true);

    // Fill out the EV_Pgid
    if (Type == RW_PINGROUP && Pgid != -1)
        SetEvPins(npins,pins);
}

int utl_PinML::CheckDriverCache(int property_manager_id, const UTL_DRIVER_LOOKUP &LU, const char *driver_name)
{
	if (property_manager_id >= 0) {
		CheckReadOnlyGroup();
		if (!DriverCache.valid()) {
			Cosmos::Mutex::Lock lock(getPinAreaMutex());
			if (!DriverCache.valid()) // Assure only created once per utl_PinML
				DriverCache = new utl_PinDriverCache(*this, 1.0);
		}
		return DriverCache -> CheckDriverCache(property_manager_id, LU, driver_name);
	}
	utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "Call to CheckDriverCache with bad property manager id");
	return -1;
}

const utl_IPinML &utl_PinML::GetInternalPinML()
{
	CheckReadOnlyGroup();
	Cosmos::Mutex::Lock lock(getPinAreaMutex());
	if (!DriverCache.valid()) // Assure only created once per utl_PinML
		DriverCache = new utl_PinDriverCache(*this, 1.0);
	return DriverCache -> GetInternalPinML();
}

void utl_PinML::ClearDriverCache()
{
	Cosmos::Mutex::Lock lock(getPinAreaMutex());
	DriverCache = NULL; // Removing managedObject reference will delete it if nobody else is using it
	// Any local utl_IPinML(s) referencing the DriverCache will now own it. 
}

// ***************************************************************************** 
// utl_DynamicPinValidator class

// Returns singleton object
utl_DynamicPinValidator& utl_DynamicPinValidator::
getInstance()
{
    static utl_DynamicPinValidator *Instance = new utl_DynamicPinValidator;
    return *Instance;
}

// dtor
utl_DynamicPinValidator::
~utl_DynamicPinValidator()
{
    IsValidationContext = false;
//     CTestId = -1;
    CTestName = "";
    NumSections = 0;
    SectionNames.clear();
    TestGroupNames.clear();
    for (std::vector<Cosmos::BitMask*>::iterator iter = SectionBitSets.begin(); iter != SectionBitSets.end(); ++iter)
        delete (*iter);     
    SectionBitSets.clear(); 
    ActiveSectionIndex = -1;  
}

// Sets Validation context.  If false, rest of the arguments are ignored.
// If (true), cTestId, cTestName, sectionCount, sectionNames needed.  
//     Also size of sectionNames should match sectionCount
void utl_DynamicPinValidator::
SetValidationContext(const bool isValidationContext, const int cTestId, const char *cTestName, const int sectionCount, const std::vector<const char *> &sectionNames)
{
    if (!isValidationContext)
    {
        for (int i=0; i< NumSections; ++i)
            if (SectionBitSets[i] != NULL)
                delete SectionBitSets[i];
        NumSections = 0;
        SectionNames.clear();
        TestGroupNames.clear();
//         CTestId = -1;
        CTestName = "";
        ActiveSectionIndex = -1;
        IsValidationContext = isValidationContext;
    }
    else if ( isValidationContext /* && (cTestId >= 0) */ && (sectionCount>0) && (sectionNames.size()>=sectionCount) )
    {
        // pre size to larget of current size and new size
        SectionBitSets.resize(sectionCount>NumSections ? sectionCount : NumSections);  

        int minCount = (sectionCount<NumSections ? sectionCount : NumSections);
        
        // clear already existing BitSets (only the sections we need)
        if ( NumSections > 0 )
        {
            for (int i=0; i<minCount; ++i)
                SectionBitSets[i]->clear();
        }

        // create additional BitSets if needed
        for (int i=minCount; i<sectionCount; ++i)
        {
            SectionBitSets[i]= new Cosmos::BitMask();
        }

        SectionNames.resize(sectionCount);
        for (int i=0; i<sectionCount; ++i)
            SectionNames[i]=sectionNames[i];

        TestGroupNames.resize(sectionCount); 
//         CTestId = cTestId;
        CTestName = cTestName;
        NumSections = sectionCount;            
        ActiveSectionIndex = -1;
        IsValidationContext = isValidationContext;
    }
    else
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL,"Insuffcient data to set Validation Context!  Test Id, Name, Section Count and Section Names are needed.");      
}

// Sets Active Section.  Setting to -1 temporarily suspends Validation Context (e.g. during Levels setting)
void utl_DynamicPinValidator::
SetActiveSection(const int activeSectionIndex) 
{
    if ( IsValidationContext )
    {     
        if (activeSectionIndex >=-1 && activeSectionIndex < NumSections)
            ActiveSectionIndex = activeSectionIndex;
        else
            UTL_ReportError(UTL_ERR_GENERIC_CRITICAL,"Active Section is out of range.");
    }        
}

// Starts Test Group in active Section and submit Digital Setup pins (if any) to SectionBitSet
// Throws error if pins are in use by other sections
bool utl_DynamicPinValidator::
StartTestGroup(const char *testGroupName, UTL::PinML &pins)
{
    bool retValue = true;
    if ( IsValidationContext )
    {
        if (ActiveSectionIndex >=0 )
        {
            TestGroupNames[ActiveSectionIndex] = testGroupName;
            if (pins.ValidGroup())
                retValue = ValidatePins(pins, "StartTestGroup()", false);
        }
        else
        {
            retValue = false;
            UTL_ReportError(UTL_ERR_GENERIC_CRITICAL,"StartTestGroup() is called when Active Section is not set.");
        }
    }
    return (retValue);
}

// Clears SectionBitSet and releases pins used by Test Group
void utl_DynamicPinValidator::
EndTestGroup()
{
    if ( IsValidationContext )
    {     
        if ( ActiveSectionIndex >=0 )
        {
            SectionBitSets[ActiveSectionIndex]->clear();  // clear bits
            TestGroupNames[ActiveSectionIndex] = "";
        }
        else
            UTL_ReportError(UTL_ERR_GENERIC_CRITICAL,"EndTestGroup() is called when Active Section is not set."); 
    }                  
}

bool utl_DynamicPinValidator::
ValidatePins(const PinML &pins, const std::string debugInfo, const bool suppress_error)
{
    // CHECK_ME what happens if this API gets called before ActiveSection is set?
    bool retValue = true;
    if ( pins.ValidGroup() && IsValidationContext && (ActiveSectionIndex >=0) ) {
        const utl_IPinML ipins = UTL_GetInternalPinML(pins);
        const Cosmos::BitMask &pinsBitSet = ipins.GetCache()->GetPinsBitSet();
        std::string errorMessage("");
        int conflictSectionCount = 0;
        for (int i=0; i<NumSections; ++i) {           
            if ( (i != ActiveSectionIndex) && !(SectionBitSets[i]->isAndEmpty(pinsBitSet)) && (errorMessage.size()<4096) ) {
                static Cosmos::BitMask PinConflictBitSet;       
                PinConflictBitSet = *SectionBitSets[i] & pinsBitSet; 
                retValue = false;
                if (++conflictSectionCount == 1) {
                    errorMessage = errorMessage + "Under ConcurrentTest context each section\'s TestGroup pins usage needs to be mutually exclusive."
                                   + "\nOverlap of pins usage is detected in Concurrent Test \"" + CTestName + "\"."
                                   + "\nOverlap detected ";
                    if (!debugInfo.empty())
                        errorMessage = errorMessage + "in \"" + debugInfo + "\" ";
                    errorMessage = errorMessage + "for TestGroup \"" + TestGroupNames[ActiveSectionIndex] + "\" of section \"" 
                                   + SectionNames[ActiveSectionIndex] + "\" for the following pins:"; 
                 }

                string pinMessage("");                                
                int pinCount = 0;                
                for (Cosmos::BitMask::iterator iter(PinConflictBitSet.begin()); !iter.atEnd(); ++iter) {
                    const utl_PinRec *rec(utl_PinRec::FindByPgid(*iter));
                    if (rec != NULL) {
                        const char* pinName = rec->GetName();
                        if ((pinMessage.size() +  strlen(pinName)) < 80) {
                            if (pinCount++>0) 
                                pinMessage += "+"; 
                            pinMessage += pinName;
                        }
                        else {
							pinMessage += "+...";
							break;
                        }
                    }                                                           
                    
                } // for
                errorMessage = errorMessage + "\nPins \"" + pinMessage + "\" are already in use by TestGroup \"" + TestGroupNames[i] 
                               + "\" of section \"" + SectionNames[i] + "\".";
            }
        } // for NumSections

        // No conflicts found, add pins to current section bitset for future validation!
        if (retValue)
            *SectionBitSets[ActiveSectionIndex] |= pinsBitSet;
        else
            UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errorMessage.c_str());
    } //if
    return retValue;         
}

// checks if pins are valid for current active Section
bool utl_DynamicPinValidator::
IsPinInContext(const PinML &pins) const
{
    bool retValue = true;
    if ( pins.ValidGroup() && IsValidationContext && (ActiveSectionIndex >=0) )
    {
        const utl_IPinML ipins = UTL_GetInternalPinML(pins);
        const Cosmos::BitMask &pinsBitSet = ipins.GetCache()->GetPinsBitSet();
        retValue = SectionBitSets[ActiveSectionIndex]->fullyContains(pinsBitSet);    
    } 
    return retValue;         
}

// ***************************************************************************** 
// UTL_BYPASS_DYNAMIC_PIN_VALIDATOR class
// ***************************************************************************** 
UTL_BYPASS_DYNAMIC_PIN_VALIDATOR::
UTL_BYPASS_DYNAMIC_PIN_VALIDATOR (bool enable) :
    PrevActiveSectionIndex (-1)
{
    if (enable == true) {
        utl_DynamicPinValidator &DynPinValidator = utl_DynamicPinValidator::getInstance ();
        if (DynPinValidator.IsValidationContext) {
            PrevActiveSectionIndex = DynPinValidator.ActiveSectionIndex;
            DynPinValidator.ActiveSectionIndex = -1;
        }
    }
}

UTL_BYPASS_DYNAMIC_PIN_VALIDATOR::
~UTL_BYPASS_DYNAMIC_PIN_VALIDATOR ()
{
    if (PrevActiveSectionIndex != -1) {
        utl_DynamicPinValidator &DynPinValidator = utl_DynamicPinValidator::getInstance ();
        DynPinValidator.SetActiveSection (PrevActiveSectionIndex);
    }
}

//--------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------
// utl_PinDriverCache class
// ** All non-const methods moved to .cpp.  Only simple const accessor methods maintained in header.
//  Constructor / destruction.

utl_PinDriverCache::utl_PinDriverCache(const utl_PinML &parent, double) :
	Parent(&parent), Pgid(-1), NumSites(0), NumPins(0), NumRecs(0), 
	IsDirty(true), RedundantRes(false), Recs(NULL), 
	_tbusRsrcId(&Core::ResourceManager::Reference().getNullResourceGroup())
{	
	InternalPinML.SetInternal(*this, utl_HWAttr::NullHWAttr());
}

utl_PinDriverCache::utl_PinDriverCache(const utl_PinML &parent, const utl_PinDriverCache &ot, double) :
	Parent(&parent), Pgid(-1), NumSites(ot.NumSites), NumPins(0), NumRecs(0), 
	IsDirty(true), RedundantRes(false), Recs(NULL), 
	PinAttrs(ot.PinAttrs), SiteAttrs(ot.SiteAttrs), ValidateAttrs(ot.ValidateAttrs), 
	_tbusRsrcId(&Core::ResourceManager::Reference().getNullResourceGroup())
{
	InternalPinML.SetInternal(*this, utl_HWAttr::NullHWAttr());
}

utl_PinDriverCache::utl_PinDriverCache(const int *res, int num_res, double, double) : 
	Parent(0), Pgid(-1), NumSites(0), NumPins(0), NumRecs(0), 
	IsDirty(true), RedundantRes(false), Recs(NULL), 
	_tbusRsrcId(&Core::ResourceManager::Reference().getNullResourceGroup())
{
	InternalPinML.SetInternal(*this, utl_HWAttr::NullHWAttr());
#if 0
	printf( "\t ##### utl_PinDriverCache::utl_PinDriverCache : num_res %5d <resource pointer>\n", num_res );
#endif
    if (res != NULL && num_res > 0) {
        NumSites = 1;
        NumPins = num_res;
        NumRecs = NumSites * NumPins;
        Recs = new utl_PinSRec[NumRecs];
        SiteAttrs.Resize(NumSites);
        PinAttrs.Resize(NumPins);
        ValidateAttrs.Resize(NumPins);
        int start = 0;
        int ii = 0;
        for (ii = 0; ii < NumPins; ii++) {
            if ((res[ii] >= 0) && (res[ii] < utl_PgidByResource.size())) {
                int pgid = utl_PgidByResource[res[ii]];
#if 0
				printf( "\t #####  ii %4d : res[ii] %5d  pgid %5d\n", ii, res[ii], pgid );
#endif
                if (pgid >= utl_GetFirstSingleSitePgid()) {
                    const utl_PinRec *pinrec(utl_PinRec::FindByPgid(pgid));
                    if (pinrec != NULL) {
                        pinrec -> StuffPinInfo(&(Recs[0]), start, ii);
                        PinAttrs[ii] += pinrec -> GetHWTypes();
                        AllTypes += pinrec -> GetHWTypes();
                    }
                    else {
                        UTL_ReportError(UTL_ERR_INTERNAL,"Internal error"); // Some sort of programming error
                        return;
                    }
                }
                else {
                    UTL_ReportError(UTL_ERR_INTERNAL,"Internal error"); // Some sort of programming error
                    return;
                }
                start += NumSites;
            }
        }
                                                        // calculate SiteAttrs
        start = 0;
        for (ii = 0; ii < NumPins; ii++) {
            for (int si = 0; si < NumSites; si++)
                SiteAttrs[si] += Recs[start + si].GetHardwareType();
            start += NumSites;
        }
		rebuildInternals(0);
    }
}

utl_PinDriverCache::utl_PinDriverCache(const UTL_PinResDef *res, int num_res, double, double) : 
	Parent(0), Pgid(-1), NumSites(0), NumPins(0), NumRecs(0), 
	IsDirty(true), RedundantRes(false), Recs(NULL), 
	_tbusRsrcId(&Core::ResourceManager::Reference().getNullResourceGroup())
{
	InternalPinML.SetInternal(*this, utl_HWAttr::NullHWAttr());
#if 0
	printf( "\t ##### utl_PinDriverCache::utl_PinDriverCache : num_res %5d <UTL_PinResDef>\n", num_res );
#endif
    if ((res != NULL) && (num_res > 0)) {
        int num_sites = 0;
        (void) utl_Sites::GetLoadedSites(num_sites);
        NumSites = num_sites;
        int ii = 0;
        for (ii = 0; ii < num_res; ii++)
            if (res[ii].PinIndex >= NumPins)
                NumPins = res[ii].PinIndex + 1;
        NumRecs = NumSites * NumPins;
        Recs = new utl_PinSRec[NumRecs];
        SiteAttrs.Resize(NumSites);
        PinAttrs.Resize(NumPins);
        ValidateAttrs.Resize(NumPins);
        for (ii = 0; ii < NumPins; ii++)
            for (int si = 0; si < NumSites; si++)
                Recs[ii].Set(-1, ii, -1, SITE(SITE_1 + si));
        int start = 0;
        for (ii = 0; ii < num_res; ii++) {
            if ((res[ii].Res >= 0) && (res[ii].Res < utl_PgidByResource.size())) {
                int pgid = utl_PgidByResource[res[ii].Res];
#if 0
				printf( "\t #####  ii %4d : res[ii] %5d  pgid %5d\n", ii, res[ii], pgid );
#endif
                if (pgid >= utl_GetFirstSingleSitePgid()) {
                    const utl_PinRec *pinrec(utl_PinRec::FindByPgid(pgid));
                    if (pinrec != NULL) {
                        int loc = (res[ii].PinIndex * NumSites) + (res[ii].Site - SITE_1);
                        if ((loc >= 0) && (loc < NumRecs)) {
                            pinrec -> StuffPinInfo(&(Recs[loc]), 0, 0);
                            Recs[loc].Set(Recs[loc].GetResource(), res[ii].PinIndex, pgid, res[ii].Site);
                            PinAttrs[res[ii].PinIndex] += pinrec -> GetHWTypes();
                            AllTypes += pinrec -> GetHWTypes();
                        }
                    }
                    else {
                        UTL_ReportError(UTL_ERR_INTERNAL,"Internal error"); // Some sort of programming error
                        return;
                    }
                }
                else {
                    UTL_ReportError(UTL_ERR_INTERNAL,"Internal error"); // Some sort of programming error
                    return;
                }
                start += NumSites;
            }
        }
                                                        // calculate SiteAttrs
        start = 0;
        for (ii = 0; ii < NumPins; ii++) {
            for (int si = 0; si < NumSites; si++)
                if (Recs[start + si].GetResource() >= 0)
                   SiteAttrs[si] += Recs[start + si].GetHardwareType();
            start += NumSites;
        }
		rebuildInternals(1);
    }
}

utl_PinDriverCache::~utl_PinDriverCache()
{
    delete[] Recs;
}

bool utl_PinDriverCache::IsInternal(const utl_IPinML &ipin) const
{
	return &ipin == &InternalPinML;
}

const utl_HWAttr &utl_PinDriverCache::GetAllTypes() const
{
	return AllTypes; 
}

const Cosmos::BitMask &utl_PinDriverCache::GetPinsBitSet() const
{
	return PinsBitSet;
}

bool utl_PinDriverCache::HasRedundantRes() const 
{
	return RedundantRes; 
}

const std::set<int> &utl_PinDriverCache::PinTypeObjectIDSet() const
{
	return PinTypeObjectIDs;
}

const utl_PinSRec &utl_PinDriverCache::GetPinRec(UTL::SITE site, int index) const
{
	int rindex = (index * NumSites) + (site - UTL::SITE_1);
	if ((rindex >= 0) && (rindex < NumRecs))
		return Recs[rindex];

	utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "Access of pin group out of range");
	return utl_PinSRec::NullPinSRec();
}

const utl_HWAttr &utl_PinDriverCache::operator [] (int index) const
{
	return PinAttrs[index];
}

const utl_HWAttr &utl_PinDriverCache::operator [] (UTL::SITE site) const
{
	return SiteAttrs[site - UTL::SITE_1];
}

const utl_HWAttr &utl_PinDriverCache::GetValidationTypes(int pin_index) const
{
	if ((pin_index >= 0) && (pin_index < ValidateAttrs.GetSize()))
		return ValidateAttrs[pin_index];

	utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "Access of pin group out of range");
	return utl_HWAttr::NullHWAttr();
}

const utl_HWAttr &utl_PinDriverCache::GetHWTypes(UTL::SITE site) const
{
	int sloc = site - UTL::SITE_1;
	if ((sloc >= 0) && (sloc < SiteAttrs.GetSize()))
		return SiteAttrs[sloc];

	utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "Access of pin group out of range");
	return utl_HWAttr::NullHWAttr();
}

const utl_HWAttr &utl_PinDriverCache::GetHWTypes(int pin_index) const
{
	if ((pin_index >= 0) && (pin_index < PinAttrs.GetSize()))
		return PinAttrs[pin_index];

	utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "Access of pin group out of range");
	return utl_HWAttr::NullHWAttr();
}

bool utl_PinDriverCache::Contains(UTL::SITE site, int hw_type) const     // does specified site contain it?
{
	int sloc = (site - UTL::SITE_1);
	if ((sloc >= 0) && (sloc < SiteAttrs.GetSize()))
		return SiteAttrs[sloc].Contains(hw_type);

	return false;
}

bool utl_PinDriverCache::Contains(UTL::SITE site, const utl_HWAttr &ot) const
{
	int sloc = (site - UTL::SITE_1);
	if ((sloc >= 0) && (sloc < SiteAttrs.GetSize()))
		return SiteAttrs[sloc].Contains(ot);

	return false;
}

bool utl_PinDriverCache::Contains(int index, int hw_type) const     // does specified pin index contain it?
{
	if ((index >= 0) && (index < PinAttrs.GetSize()))
		return PinAttrs[index].Contains(hw_type);
	return false;
}

bool utl_PinDriverCache::Contains(int index, const utl_HWAttr &ot) const
{
	if ((index >= 0) && (index < PinAttrs.GetSize()))
		return PinAttrs[index].Contains(ot);
	return false;
}

int utl_PinDriverCache::CheckDriverCache(int property_manager_id, const UTL_DRIVER_LOOKUP &LU, const char *driver_name)
{
	if (property_manager_id >= 0) {
		RebuildIfNeeded();
		if (property_manager_id >= DriverList.size())
			DriverList.resize(property_manager_id + 1);
		if (DriverList[property_manager_id].size() == 0)
			return GenDriverCache(property_manager_id, LU, driver_name);
		return DriverList[property_manager_id].size();
	}

	utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "Access of pin group out of range");
	return -1;
}

const UTL_PIN2DRIVER_LIST &utl_PinDriverCache::GetDriverList(int property_manager_id) const
{
	if ((property_manager_id >= 0) && (property_manager_id < DriverList.size()))
		return DriverList[property_manager_id];

	utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "Access of pin group out of range");
	return getEmptyP2DList();
}

void utl_PinDriverCache::MarkDirty()
{
	IsDirty = true;
}

const utl_IPinML &utl_PinDriverCache::GetInternalPinML()
{
	RebuildIfNeeded();

	return InternalPinML;
}

//--------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------
void utl_PinDriverCache::rebuildInternals(int whereFrom)
{
	IsDirty = false;

	// Rebuild the PinTypeCache
	// Rebuild the TesterBus::ResourceGroup object for all contained PinSRec->ResourceItems
    Cosmos::BitMask groupMask; 
    PinTypeObjectIDs.clear();
    for (size_t ii = 0; ii < NumRecs; ii++)
    {
        PinTypeObjectIDs.insert(Recs[ii].GetPinTypeID());
        const Core::ResourceItem &rItem(Recs[ii].GetTesterBusResourceItem());
		if (rItem.getMask().any())
			groupMask += rItem.getRsrcNum();
	}
    
    std::stringstream groupName;
    groupName  <<  "PinML"  << Pgid;
    _tbusRsrcId = &Core::ResourceManager::Reference().createResourceGroup(groupName.str(), groupMask);

	InternalPinML.SetInternal(*this, AllTypes); // All done, set internal filter type.

	Cosmos::ThreadTagger tagger;
	if (tagger) {
		tagger<<"utl_PinDriverCache:"<<this
			  <<" mode="<<whereFrom 
			  <<", Pgid="<<std::setw(4)<<Pgid
			  <<", NumSites="<<NumSites
			  <<", NumPins="<<NumPins
			  <<", Redund="<<RedundantRes
			  <<", HWAttr="<<AllTypes;
						
		EV_Pgid epgid(Pgid);
		if (epgid.GetName() != 0)
			tagger<<", Name="<<epgid.GetName();

		tagger<<", Rsrc="<<*_tbusRsrcId
			  <<std::endl;
	}
}

const Core::ResourceId &utl_PinDriverCache::GetTesterBusResourceId()
{
	RebuildIfNeeded();
	return *_tbusRsrcId;
}

static void utl_IdentifyBadPin(const utl_PinML &parent, int pindex, std::string &buff)
{
    StringS pname = parent.GetName();
    int npins = parent.GetNumPins();
    if (pname.Length() < 1) {
    	EV_Pgid groupid = parent.GetPgid();
	if (groupid.IsGroup()) {
	    const char *name = groupid.GetName();
	    if (name != NULL)
		pname = name;
	}
    }
    if (pname.Length() < 1) {
	char cbuff[128];
	cbuff[0] = '\0';
	int cnt = 0;
	int slen = 0;
	for (int ii = 0; ii < npins; ii++) {
	    EV_Pgid pgid = utl_PinMCast(parent[ii]).GetPgid();
	    if (pgid.IsPin()) {
		const char *name = pgid.GetName();
		if (name != NULL) {
		    int len = strlen(name);
		    if ((slen + len) < 80) {
			if (cnt > 0) {
		      	    strcat(cbuff, "+");
			    slen++;
			}
			strcat(cbuff, name);
			slen += len;
			cnt++;
		    }
		    else {
			strcat(cbuff, " ...");
			break;
		    }
		}
	    }
	}
	pname = cbuff;
    }
    char ibuff[32];
    sprintf(ibuff, "index %d", pindex);
    std::string bad_index = ibuff;
    std::string bad_pin = "Pin ";
    if (pindex < npins) {
	EV_Pgid pgid = utl_PinMCast(parent[pindex]).GetPgid();
	if (pgid.IsPin()) {
	    const char *name = pgid.GetName();
	    if (name != NULL)
		bad_pin += name;
	    else
		bad_pin += "Unknown";
	}
    }
    buff = "Invalid DUT ";
    buff += bad_pin;
    buff += " (";
    buff += bad_index;
    buff += ") found in PinGroup: ";
    buff += (const char *)pname;
}

bool utl_PinDriverCache::RebuildIfNeeded()
{
    if (!IsDirty || !Parent) return false;

	// Rebuild needed.   mark all driver caches dirty
	for (std::vector<UTL_PIN2DRIVER_LIST>::iterator it1 = DriverList.begin(); it1 != DriverList.end(); it1++)
		(*it1).clear();
                                        // rebuild cached arrays
	int num_sites = (LoadedSites.GetLargestSite() + 1) - SITE_1;
	int num_pins = Parent -> GetNumPins();
	if ((num_sites != NumSites) || (num_pins != NumPins)) {
		NumSites = num_sites;
		NumPins = num_pins;
		NumRecs = num_sites * num_pins;
		if (Recs != NULL) {
			delete[] Recs;
			Recs = NULL;
		}
		if (NumRecs > 0)
			Recs = new utl_PinSRec[NumRecs];

		SiteAttrs.Resize(NumSites);
		PinAttrs.Resize(NumPins);
		ValidateAttrs.Resize(NumPins);
	}
	if (NumRecs > 0) {
		SiteAttrs.Clear();
		PinAttrs.Clear();
		ValidateAttrs.Clear();
		AllTypes.Clear();
		PinsBitSet.clear();
		RedundantRes = false;
		int start = 0;
		int ii;
		for (ii = 0; ii < NumPins; ii++) {
			int pgid = Parent -> Pins[ii].GetPgid();
			bool pin_good = false;
			if (pgid != -1) {
				const utl_PinRec *pinrec(utl_PinRec::FindByPgid(pgid));
				if (pinrec != NULL) {
					if (pgid < utl_GetFirstSingleSitePgid()) {        // added for DynamicPinValidation
						PinsBitSet += pgid;
						set<int> SharedPins;
						set<int>::iterator iter; 
						utl_GetSharedPins(pgid, SharedPins);
						for (iter = SharedPins.begin(); iter!=SharedPins.end(); ++iter)
							PinsBitSet += *iter;
					}

					int len = pinrec -> StuffPinInfo(&(Recs[0]), start, ii);
					if ((len < NumSites) && (pgid >= utl_GetFirstSingleSitePgid())) {
						for (int zz = len; zz < NumSites; zz++)
							Recs[start + zz].SetAsSkip();
					}
					PinAttrs[ii] += pinrec -> GetHWTypes();
					AllTypes += pinrec -> GetHWTypes();
					ValidateAttrs[ii] = pinrec -> GetValidationHardwareTypes();
					pin_good = true;
				}
			}
			if (pin_good == false) {
				std::string buff;
				utl_IdentifyBadPin(*Parent, ii, buff);
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buff.c_str());
				return false;
			}
			start += NumSites;
		}
                                                        // calculate SiteAttrs
		start = 0;
		bool has_red(false);
		Cosmos::BitMask redMask;
		for (ii = 0; ii < NumPins; ii++) {
			for (int si = 0; si < NumSites; si++) {
				SiteAttrs[si] += Recs[start + si].GetHardwareType();
				if (!has_red) {
					int res(Recs[start + si].GetResource());
					if (res >= 0) {
						if (redMask[res]) has_red = true; // Redundancy found.
						else redMask += res; // Remember for next usage.
					}
				}
			}
			start += NumSites;
		}
		RedundantRes = has_red;
	}
	Pgid = Parent -> GetPgid();
	rebuildInternals(2);

	return true;
}

static int AccumulateDrivers(int num, int hwt, const std::vector<UTL_DRIVER *> &hwt_drivers,
                             std::vector<utl_HWAttr> &attrs, 
                             std::vector<UTL_DRIVER *> &drivers)
{
	std::vector<UTL_DRIVER*>::const_iterator diter;
    for (diter = hwt_drivers.begin(); diter != hwt_drivers.end(); diter++) {
        bool found = false;
        for (int ii = 0; ii < num; ii++) 
            if (drivers[ii] == *diter) {
                attrs[ii] += hwt;
                found = true;
            }
        if (!found) {    
            attrs.push_back(utl_HWAttr(hwt));
            drivers.push_back(*diter);
            num++;
        }    
    }
    return num;
}

static int utlIdentifyPins(const utl_PinDriverCache &cache, int hwt, StringS &str)
{
    int npins = cache.GetNumPins();
    if (npins > 0) {
		std::vector<bool> pindex(npins, false);
		int pi = 0;
		SITE f_site = NO_SITES;
    	for (SiteIter si = LoadedSites.Begin(); !si.End(); ++si) {
			if (f_site == NO_SITES)
				f_site = *si;
			for (pi = 0; pi < npins; pi++)
				if (cache.GetPinRec(*si, pi).GetHardwareType() == hwt)
					pindex[pi] = true;
		}
		int nfail = 0;
		for (pi = 0; pi < npins; pi++)			// count up the bad pins
			if (pindex[pi])
				nfail++;
		if (nfail > 5)
			nfail = 5;					// don't want so many pins we cant see the error message
		if (nfail > 0) {
			str += ((nfail > 1) ? ": pins " : ": pin ");
			int pdone = 0;
			for (pi = 0; pi < npins; pi++) {
				if (pindex[pi]) {
					if (pdone >= nfail) {
						str += " ...";
						return nfail;
					}
					EV_Pgid pgid = cache.GetPinRec(f_site, pi).GetPgid();
					if (pgid.Valid()) {
						if (pdone > 0)
							str += ", ";
						str += pgid.GetName();
						pdone++;
					}
				}
			}
			return pdone;
		}
    }
    return 0;
}

int utl_PinDriverCache::GenDriverCache(int property_id, const UTL_DRIVER_LOOKUP &LU, const char *driver_name)
{
    if (property_id < DriverList.size()) {
        int ret = 0;
		std::vector<utl_HWAttr> attrs;
		std::vector<UTL_DRIVER *> drivers;
		int lu_size = LU.size();
		std::vector<bool> hwt_done(lu_size, false);
        int ii = 0;
        for (ii = 0; ii < NumRecs; ii++) {
            int hwt = Recs[ii].GetHardwareType();
			if (((hwt < 0) || (hwt >= lu_size)) || (hwt_done[hwt] == false)) { 
				if ( hwt == -1 )
					continue;
				if ((hwt == -2) || (hwt == utl_PinSRec::MaxHWType))
					continue;								// NullPin pin type
				if (hwt > lu_size) {
					lu_size = hwt + 1;
					hwt_done.resize(lu_size, false);
				}
				if ((hwt >= 0) && (hwt < lu_size) && (LU[hwt].size() == 0)) {		// in range but missing
					hwt_done[hwt] = true;						// process error once per hardware type
                    UTL_RESOURCE_MANAGER* mgr = UTL_RESOURCE_MANAGER::instance();
                    StringS pgstr = (Parent != NULL) ? Parent -> GetText() : "";
                    StringS hwtstr = mgr -> GetHardwareTypeName(hwt);
					StringS genstr = ((driver_name != NULL) ? driver_name : "Unknown Generic Driver");
					StringS str = "No ";
					str += genstr;
                    str += " driver support for hardware type ";
					str += hwtstr;
					if (pgstr.Length() > 0) {
						str += " for pingroup ";
						str += pgstr;
					}
					StringS pinstr;
					if (utlIdentifyPins(*this, hwt, pinstr) > 0)
						str += pinstr;
					str += ".";
                    utl_SVReportError(UTL_ERR_INVALID_PARAMETER, (const char *)str);
				}
				else if ((hwt < 0) || (hwt > lu_size)) {
                    UTL_RESOURCE_MANAGER* mgr = UTL_RESOURCE_MANAGER::instance();
                    StringS str = "PinML ";
                    StringS pgstr = (Parent != NULL) ? Parent -> GetText() : "";
					if (pgstr.Length() > 0) {
						str += "(pin group ";
						str += pgstr;
						str += ") ";
					}
					str += "with invalid resources passed to ";
					StringS genstr = ((driver_name != NULL) ? driver_name : "Unknown Generic Driver");
					str += genstr;
					str += " driver";
					StringS pinstr;
					if (utlIdentifyPins(*this, hwt, pinstr) > 0)
						str += pinstr;
					str += ".";
                    utl_SVReportError(UTL_ERR_INVALID_PARAMETER, (const char *)str);
				}
				else
            	    ret = AccumulateDrivers(ret, hwt, LU[hwt], attrs, drivers);
            }
        }
        if (ret > 0) {
            DriverList[property_id].resize(ret);
            for (ii = 0; ii < ret; ii++) {
                DriverList[property_id][ii].Driver = drivers[ii];
                DriverList[property_id][ii].Pins.SetInternal(*this, attrs[ii]);
            }
        }
        return ret;
    }
    UTL_ReportError(UTL_ERR_INTERNAL,"Internal error"); // Some sort of programming error
    return 0;
}

// ***************************************************************************** 

inline void CheckInsideProgramConfig()
{
    if (ProgramConfigFlag::InsideProgramConfig())
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT,"Attempt to access Pin data inside a program config function.");
}

int UTL_CheckDriverPinCache(const PinML &pins, int property_id, const UTL_DRIVER_LOOKUP &LU, const char *driver_name)
{
    CheckInsideProgramConfig();
    utl_PinML *ipins = utl_PinML::GetInternal(pins);
    if (ipins != NULL)
        return ipins -> CheckDriverCache(property_id, LU, driver_name);
    return 0;
}

const UTL_PIN2DRIVER_LIST &UTL_GetDriverList(const PinML &pins, int property_id)
{
    utl_PinML *ipins = utl_PinML::GetInternal(pins);
    if (ipins != NULL && UTL_CTestDynamicPinValidatePins(pins, "UTL_GetDriverList()", false))
        return ipins -> GetDriverList(property_id);
    UTL_ReportError(UTL_ERR_INTERNAL,"Internal error"); // this is a fault
    static UTL_PIN2DRIVER_LIST retval;
    return retval;
}

const utl_IPinML UTL_GetInternalPinML(const PinML &pins)
{
    CheckInsideProgramConfig();
    utl_PinML *ipins = utl_PinML::GetInternal(pins);
    if (ipins != NULL)
        return ipins -> GetInternalPinML();
    static utl_IPinML retval;
    return retval;
}

int UTL_GetPinMLPgidOffset()
{
    return EV_GROUP_START;
}

const PinML UTL_GetPinMLFromPgid(int pgid)
{
    utl_PinML * rec = utl_LookupPgid(pgid);
    PinML ret(UTL_VOID);
    if (rec) {
		utl_StdHdr *hdr = utl_BackDoor::GetHeader(ret);
		hdr -> SetGuard();
		hdr -> RD.GetPtr() = rec;   // make temp equal to the original PinML
		rec -> IncCopys();          // service smart copy
	}
    else {
        EV_Pgid pg = pgid;
        // If these are true but rec is NULL
        // There was a group but it was empty
        // The previous behavior was to return an empty PinML, so do that:
        if (pg.IsGroup() && (pg.NumPins() == 0))
            ret = PinML();
    }
    return ret;
}

int UTL_GetPgidFromPinML(const PinML &pins)
{
    int npins = pins.GetNumPins();
    if (npins > 0) {
                                // first see if it already represents a valid pgid
        utl_BackDoor bd(pins);
        utl_PinML *ptr = (utl_PinML *)utl_BackDoor(pins).GetPtr(SV_PIN, SV_LIST_M);
        if (ptr != NULL) {
            EV_Pgid pg = ptr -> GetPgid();
            if (pg.Valid())
                return (int)pg;
                                // dynamically create a pgid using the pgid cache
            pg = EV_CURTP -> ev_GetCachedPgid();
            for (int ii = 0; ii < npins; ii++) {
                utl_PinMCast pc = (*ptr)[ii];
                if (pc.ValidPin())
                    pg += EV_Pgid(pc.GetPgid());
            }
            return (int)pg;
        }
    }
    return -1;
}

const UTL::PinM UTL_GetPinMFromPgid(int pgid)
{
    if ((pgid >= 0) && (pgid < EV_GROUP_START)) {
		const utl_PinRec *pinrec(utl_PinRec::FindByPgid(pgid));
		if (pinrec != NULL) {
			PinM ret;
			ret = utl_PinMCast(pgid);
			return ret;
		}
    }
    return UTL_VOID;
}

int UTL_GetPgidFromPinM(const UTL::PinM &pin)
{
    if (pin.Valid())
		return utl_PinMCast(pin).GetPgid();
    return -1;
}

utl_PinSRec UTL_GetPinRecFromPinM(const UTL::PinM &pin, SITE site)
{
    if (pin.Valid()) {
		int pgid = utl_PinMCast(pin).GetPgid();
		if ((pgid >= 0) && (pgid < EV_GROUP_START)) {
			const utl_PinRec *pinrec(utl_PinRec::FindByPgid(pgid));
			if (pinrec != NULL)
				return pinrec -> GetPinRec(site);
		}
    }
    return utl_PinSRec::NullPinSRec();
}

utl_PinSRec UTL_GetPinRecFromPgid(int pgid, UTL::SITE site)
{
    if ((pgid >= 0) && (pgid < EV_GROUP_START)) {
		const utl_PinRec *pinrec(utl_PinRec::FindByPgid(pgid));
		if (pinrec != NULL)
			return pinrec -> GetPinRec(site);
    }
    return utl_PinSRec::NullPinSRec();
}

const char *UTL_GetPinName(const UTL::PinM &pin)
{
    if (pin.Valid()) {
	int pgid = utl_PinMCast(pin).GetPgid();
	if ((pgid >= 0) && (pgid < EV_GROUP_START)) {
	    const utl_PinRec *pinrec(utl_PinRec::FindByPgid(pgid));
	    if (pinrec != NULL)
	    	return pinrec -> GetName();
	}
    }
    return "";
}

const char *UTL_GetPinName(int pgid)
{
    if ((pgid >= 0) && (pgid < EV_GROUP_START)) {
		const utl_PinRec *pinrec(utl_PinRec::FindByPgid(pgid));
		if (pinrec != NULL)
			return pinrec -> GetName();
    }
    return "";
}

const char *UTL_GetPinName(const utl_PinSRec &rec)
{
    return UTL_GetPinName(rec.GetPgid());
}

bool UTL_ComparePgid(const PinML &pins1, const PinML &pins2)
{
    if (pins1.GetNumPins() && pins2.GetNumPins()) 
    {
        utl_PinML *ptr1 = (utl_PinML *)utl_BackDoor(pins1).GetPtr(SV_PIN, SV_LIST_M);
        utl_PinML *ptr2 = (utl_PinML *)utl_BackDoor(pins2).GetPtr(SV_PIN, SV_LIST_M);
        if (ptr1 && ptr2) 
        {
	        int pg1 = ptr1->GetPgid();
	        int pg2 = ptr2->GetPgid();
        
            return (EV_Pgid(pg1).Valid() && EV_Pgid(pg2).Valid() &&
            		pg1 == pg2) ? true: false;
        }            
    }
    return false;
}

// ---------------------------------------------------------------------------

void UTL_CTestDynamicPinValidationContext(const bool isValidationContext,
                                          const int CTestId, const char *cTestName, 
                                          const int sectionCount, const std::vector<const char *> &sectionNames)
{
    utl_DynamicPinValidator &DynPinValidator = utl_DynamicPinValidator::getInstance ();
    DynPinValidator.SetValidationContext(isValidationContext, CTestId, cTestName, sectionCount, sectionNames);
}

bool UTL_CTestDynamicPinStartOfTestGroup(const char *testGroupName, int pgid)
{
    utl_DynamicPinValidator &DynPinValidator = utl_DynamicPinValidator::getInstance ();
    UTL::PinML pins = UTL_GetPinMLFromPgid (pgid);
    return (DynPinValidator.StartTestGroup (testGroupName, pins));
}

void UTL_CTestDynamicPinEndOfTestGroup()
{
    utl_DynamicPinValidator &DynPinValidator = utl_DynamicPinValidator::getInstance ();
    DynPinValidator.EndTestGroup ();
}

void UTL_CTestDynamicPinSetActiveSection(int activeSectionIndex)
{
    utl_DynamicPinValidator &DynPinValidator = utl_DynamicPinValidator::getInstance ();
    DynPinValidator.SetActiveSection (activeSectionIndex);
}

bool UTL_CTestDynamicPinValidatePins(int pgid, std::string debugInfo, bool suppress_error)
{
    PinML pins = UTL_GetPinMLFromPgid(pgid);
    utl_DynamicPinValidator &DynPinValidator = utl_DynamicPinValidator::getInstance ();
    return (DynPinValidator.ValidatePins (pins, debugInfo, suppress_error));
}

bool UTL_CTestDynamicPinValidatePins(PinML pins, std::string debugInfo, bool suppress_error)
{
    utl_DynamicPinValidator &DynPinValidator = utl_DynamicPinValidator::getInstance ();
    return (DynPinValidator.ValidatePins (pins, debugInfo, suppress_error));
}

bool UTL_CTestDynamicPinIsPinInContext(int pgid)
{
    PinML pins = UTL_GetPinMLFromPgid(pgid);
    utl_DynamicPinValidator &DynPinValidator = utl_DynamicPinValidator::getInstance ();
    return (DynPinValidator.IsPinInContext (pins));
}

// ---------------------------------------------------------------------------
// Iterator outlines:


template<UTL::SV_TYPE TYPE>
bool utl_IRWDataSIter<TYPE>::Install(typename utl_IRWDataSIter<TYPE>::SV &data)
{
    typedef Common<TYPE,CFG> COMMON;
    if (data.Valid() == false) {
        State = Empty;
        return false;
    }
    bool ret = true;
    BOOST_AUTO(ptr,COMMON::GetPtr(data));
    COMMON::SmartCopyCheck(&data,ptr);
    if (ptr && ptr -> GetPointers(Start, Stop) == false)
        ret = false;
    State = (ret) ? State | DataGood : State & ~DataGood;
    return ret;
}

template<UTL::SV_TYPE TYPE>
bool utl_IRDataSIter<TYPE>::Install(const typename utl_IRDataSIter<TYPE>::SV &data)
{
    typedef Common<TYPE,CFG> COMMON;
    if (data.Valid() == false) {
        State = Empty;
        return false;
    }
    bool ret = true;
    BOOST_AUTO(ptr,COMMON::GetPtr(data));
    if (ptr && ptr -> GetPointers(Start, Stop) == false)
        ret = false;
    State = (ret) ? State | DataGood : State & ~DataGood;
    return ret;
}

template<UTL::SV_TYPE TYPE>
bool utl_IRDataMIter<TYPE>::Install(const typename utl_IRDataMIter<TYPE>::SV &data)
{
    typedef Common<TYPE,CFG> COMMON;
    if (data.Valid() == false) {
        State = Empty;
        return false;
    }
    if (Len < 1) {
        int nsites = 0;
        const UTL::SITE *sites = utl_Sites::GetLoadedSites(nsites);
        Len = (nsites > 0) ? sites[nsites - 1] + 1 : 0;
        if (Len > 0) {
            Start = new const ST *[Len];
        }
    }
    bool ret = true;
    BOOST_AUTO(ptr,COMMON::GetPtr(data));
    int nsites = 0;
    const UTL::SITE *sites = utl_Sites::GetActiveSites(nsites);
    const ST *p2;
    for (int ii = 0; ii < nsites && ret; ++ii)
    {
        const SITE_EXT * bv = static_cast<const SITE_EXT*>(ptr->GetSlaveVar(sites[ii]));
        if (bv)
        {
            BOOST_AUTO(vptr,COMMON::GetPtr(bv));
            if (vptr -> GetPointers(Start[sites[ii]], p2) == false)
                ret = false;
        }
        else
            ret = false;
    }
    State = (ret) ? State | DataGood : State & ~DataGood;
    return ret;
}

template<UTL::SV_TYPE TYPE>
bool utl_IRWDataS1DIter<TYPE>::Install(typename utl_IRWDataS1DIter<TYPE>::SV &data)
{
    typedef Common<TYPE,CFG> COMMON;
    if (data.Valid() == false) {
        State = Empty;
        return false;
    }
    bool ret = true;
    BOOST_AUTO(ptr,COMMON::GetPtr(data));
    COMMON::SmartCopyCheck(&data,ptr);
    if (ptr && ptr -> GetPointers(Start, Stop) == false)
        ret = false;
    NumPins = Stop - Start;
    State = (ret) ? (State | DataGood) & ~ReadyFlag : State & ~DataReady;
    return ret;
}

template<UTL::SV_TYPE TYPE>
bool utl_IRDataS1DIter<TYPE>::Install(const typename utl_IRDataS1DIter<TYPE>::SV &data)
{
    typedef Common<TYPE,CFG> COMMON;
    if (data.Valid() == false) {
        State = Empty;
        return false;
    }
    bool ret = true;
    BOOST_AUTO(ptr,COMMON::GetPtr(data));
    if (ptr && ptr->GetPointers(Start, Stop) == false)
        ret = false;
    NumPins = Stop - Start;
    State = (ret) ? (State | DataGood) & ~ReadyFlag : State & ~DataReady;
    return ret;
}

template<UTL::SV_TYPE TYPE>
bool utl_IRWDataMIter<TYPE>::Install(typename utl_IRWDataMIter<TYPE>::SV &data)
{
    typedef Common<TYPE,CFG> COMMON;
    if (data.Valid() == false) {
        State = Empty;
        return false;
    }
    if (Len < 1) {
        int nsites = 0;
        const UTL::SITE *sites = utl_Sites::GetLoadedSites(nsites);
        Len = (nsites > 0) ? sites[nsites - 1] + 1 : 0;
        if (Len > 0) {
            Start = new ST *[Len];
        }
    }
    bool ret = true;
    BOOST_AUTO(ptr,COMMON::GetPtr(data));
    COMMON::SmartCopyCheck(&data,ptr);
    int nsites = 0;
    const UTL::SITE *sites = utl_Sites::GetActiveSites(nsites);
    ST *p2;
    for (int ii = 0; ii < nsites && ret; ++ii)
    {
        SITE_EXT & bv = (*ptr)[sites[ii]];
        BOOST_AUTO(vptr,COMMON::GetPtr(bv));
        COMMON::SmartCopyCheck(&bv,vptr);
        if (!vptr || vptr -> GetPointers(Start[sites[ii]], p2) == false)
            ret = false;
    }
    State = (ret) ? State | DataGood : State & ~DataGood;
    return ret;
}

template<UTL::SV_TYPE TYPE>
bool utl_IRWDataM1DIter<TYPE>::Install(typename utl_IRWDataM1DIter<TYPE>::SV &data)
{
    typedef Common<TYPE,CFG> COMMON;
    if (data.Valid() == false) {
        State = Empty;
        return false;
    }
    if (Len < 1) {
        int nsites = 0;
        const UTL::SITE *sites = utl_Sites::GetLoadedSites(nsites);
        Len = (nsites > 0) ? sites[nsites - 1] + 1 : 0;
        if (Len > 0) {
            Start = new ST *[Len];
            Stop = new ST *[Len];
        }
    }
    bool ret = true;
    BOOST_AUTO(ptr,COMMON::GetPtr(data));
    COMMON::SmartCopyCheck(&data,ptr);
    int nsites = 0;
    const UTL::SITE *sites = utl_Sites::GetActiveSites(nsites);
    for (int ii = 0; ii < nsites && ret; ++ii)
    {
        SITE_EXT & bv = (*ptr)[sites[ii]];
        BOOST_AUTO(vptr,COMMON::GetPtr(bv));
        COMMON::SmartCopyCheck(&bv,vptr);
        if (!vptr || vptr -> GetPointers(Start[sites[ii]], Stop[sites[ii]]) == false)
            ret = false;
    }
    NumPins = (nsites > 0) ? Stop[sites[0]] - Start[sites[0]] : 0;
    State = (ret) ? (State | DataGood) & ~ReadyFlag : State & ~DataReady;
    return ret;
}

template<UTL::SV_TYPE TYPE>
bool utl_IRWDataS2DIter<TYPE>::Install(typename utl_IRWDataS2DIter<TYPE>::SV &data)
{
    typedef Common<TYPE,CFG> COMMON;
    if (data.Valid() == false) {
        State = Empty;
        return false;
    }
    bool ret = true;
    BOOST_AUTO(ptr,COMMON::GetPtr(data));
    COMMON::SmartCopyCheck(&data,ptr);
    if (ptr && ptr -> GetPointers(Start, Stop) == false)
        ret = false;
    NumPins = Stop - Start;
    State = (ret) ? (State | DataGood) & ~ReadyFlag : State & ~DataReady;
    return ret;
}

template<UTL::SV_TYPE TYPE>
bool utl_IRWDataM2DIter<TYPE>::Install(typename utl_IRWDataM2DIter<TYPE>::SV &data)
{
    typedef Common<TYPE,CFG> COMMON;
    typedef Common<TYPE,UTL::SV_ARRAY_S2D> COMMONS;
    if (data.Valid() == false) {
        State = Empty;
        return false;
    }
    if (Len < 1) {
        int nsites = 0;
        const UTL::SITE *sites = utl_Sites::GetLoadedSites(nsites);
        Len = (nsites > 0) ? sites[nsites - 1] + 1 : 0;
        if (Len > 0) {
            Start = new ST *[Len];
            Stop = new ST *[Len];
        }
    }
    bool ret = true;
    BOOST_AUTO(ptr,COMMON::GetPtr(data));
    COMMON::SmartCopyCheck(&data,ptr);
    int nsites = 0;
    const UTL::SITE *sites = utl_Sites::GetActiveSites(nsites);
    for (int ii = 0; ii < nsites && ret; ++ii)
    {
        UTL::BasicVar * bv = ptr->GetSlaveVar(sites[ii]);
        if (bv)
        {
            typedef typename COMMONS::EXT SEXT;
            SEXT * var = static_cast<SEXT*>(bv);
            BOOST_AUTO(vptr,COMMONS::GetPtr(var));
            COMMON::SmartCopyCheck(var,vptr);
            if (vptr -> GetPointers(Start[sites[ii]], Stop[sites[ii]]) == false)
                ret = false;
        }
        else
            ret = false;
    }
    NumPins = (nsites > 0) ? Stop[sites[0]] - Start[sites[0]] : 0;
    State = (ret) ? (State | DataGood) & ~ReadyFlag : State & ~DataReady;
    return ret;
}

template<UTL::SV_TYPE TYPE>
bool utl_IRDataM1DIter<TYPE>::Install(const typename utl_IRDataM1DIter<TYPE>::SV &data)
{
    typedef Common<TYPE,CFG> COMMON;
    typedef Common<TYPE,UTL::SV_ARRAY_S1D> COMMONS;
    if (data.Valid() == false) {
        State = Empty;
        return false;
    }
    if (Len < 1) {
        int nsites = 0;
        const UTL::SITE *sites = utl_Sites::GetLoadedSites(nsites);
        Len = (nsites > 0) ? sites[nsites - 1] + 1 : 0;
        if (Len > 0) {
            Start = new const ST *[Len];
            Stop = new const ST *[Len];
        }
    }
    bool ret = true;
    BOOST_AUTO(ptr,COMMON::GetPtr(data));
    int nsites = 0;
    const UTL::SITE *sites = utl_Sites::GetActiveSites(nsites);
    for (int ii = 0; ii < nsites && ret; ++ii)
    {
        const UTL::BasicVar * bv = ptr->GetSlaveVar(sites[ii]);
        if (bv)
        {
            typedef typename COMMONS::EXT SEXT;
            const SEXT * var = static_cast<const SEXT*>(bv);
            BOOST_AUTO(vptr,COMMONS::GetPtr(var));
            if (vptr -> GetPointers(Start[sites[ii]], Stop[sites[ii]]) == false)
                ret = false;
        }
        else
            ret = false;
    }
    NumPins = (nsites > 0) ? Stop[sites[0]] - Start[sites[0]] : 0;
    State = (ret) ? (State | DataGood) & ~ReadyFlag : State & ~DataReady;
    return ret;
}

template<UTL::SV_TYPE TYPE>
bool utl_IRDataM2DIter<TYPE>::Install(const typename utl_IRDataM2DIter<TYPE>::SV &data)
{
    typedef Common<TYPE,CFG> COMMON;
    if (data.Valid() == false) {
        State = Empty;
        return false;
    }
    if (Len < 1) {
        int nsites = 0;
        const UTL::SITE *sites = utl_Sites::GetLoadedSites(nsites);
        Len = (nsites > 0) ? sites[nsites - 1] + 1 : 0;
        if (Len > 0) {
            Start = new const ST *[Len];
            Stop = new const ST *[Len];
        }
    }
    bool ret = true;
    BOOST_AUTO(ptr,COMMON::GetPtr(data));
    int nsites = 0;
    const UTL::SITE *sites = utl_Sites::GetActiveSites(nsites);
    for (int ii = 0; ii < nsites && ret; ++ii)
    {
        const UTL::BasicVar * bv = ptr->GetSlaveVar(sites[ii]);
        if (bv)
        {
            BOOST_AUTO(vptr,COMMON::GetPtr(bv));
            if (vptr && vptr -> GetPointers(Start[sites[ii]], Stop[sites[ii]]) == false)
                ret = false;
        }
        else
            ret = false;
    }
    NumPins = (nsites > 0) ? Stop[sites[0]] - Start[sites[0]] : 0;
    State = (ret) ? (State | DataGood) & ~ReadyFlag : State & ~DataReady;
    return ret;
}

template<UTL::SV_TYPE TYPE>
bool utl_IRDataS2DIter<TYPE>::Install( const typename utl_IRDataS2DIter<TYPE>::SV &data )
{
    typedef Common<TYPE,CFG> COMMON;
    if (data.Valid() == false) {
        State = Empty;
        return false;
    }
    bool ret = true;
    BOOST_AUTO(ptr,COMMON::GetPtr(data));
    if (ptr && ptr->GetPointers(Start, Stop) == false)
        ret = false;
    NumPins = Stop - Start;
    State = (ret) ? (State | DataGood) & ~ReadyFlag : State & ~DataReady;
    return ret;
}

#define DEFINE_ITERS(TYPE,SV) \
    template bool utl_IRWDataSIter<TYPE>::Install( SV ## S & );           \
    template bool utl_IRDataSIter<TYPE>::Install( const SV ## S & );      \
    template bool utl_IRWDataMIter<TYPE>::Install( SV ## M & );           \
    template bool utl_IRDataMIter<TYPE>::Install( const SV ## M & );      \
    template bool utl_IRWDataS1DIter<TYPE>::Install( SV ## S1D & );       \
    template bool utl_IRDataS1DIter<TYPE>::Install( const SV ## S1D & );  \
    template bool utl_IRWDataM1DIter<TYPE>::Install( SV ## M1D & );       \
    template bool utl_IRDataM1DIter<TYPE>::Install( const SV ## M1D & );  \
    template bool utl_IRWDataS2DIter<TYPE>::Install( SV ## S2D & );       \
    template bool utl_IRDataS2DIter<TYPE>::Install( const SV ## S2D & );  \
    template bool utl_IRWDataM2DIter<TYPE>::Install( SV ## M2D & );       \
    template bool utl_IRDataM2DIter<TYPE>::Install( const SV ## M2D & );

DEFINE_ITERS(UTL::SV_INT,UTL::Int);
DEFINE_ITERS(UTL::SV_UINT,UTL::Unsigned);
DEFINE_ITERS(UTL::SV_BOOL,UTL::Bool);
DEFINE_ITERS(UTL::SV_FLOAT,UTL::Float);
DEFINE_ITERS(UTL::SV_ENUM,UTL::BasicEnum);
DEFINE_ITERS(UTL::SV_STRING,UTL::String);
DEFINE_ITERS(UTL::SV_OBJECT,UTL::Object);
