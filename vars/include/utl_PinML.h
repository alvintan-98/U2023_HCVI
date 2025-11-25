#pragma once
// ****************************** Unison ***************************************
// utl_PinML.h
// Internal pin variable data structures
// ****************************** Unison ***********************************
#include <UnisonGlobals.h>              // global definitions 
#include <dev/PinSupport.h>
#include <VarSupport.h>
#include <BaseObjSupport.h>
#include <list>
#include <map>
#include <set>
#include <vector>
#include <string>
#include <sstream>
#include <UTLResource.hxx>
#include "testerbus/resource/ResourceManager.h"


// Predeclare utl_PinML
class utl_PinML;

// ***************************************************************************** 
// The UTL_AddDUTPin function is used to add a DUT pin into the UTL pin classes and make 
// it available for use in the PinM and PinML classes.

extern void UTL_AddDUTPin(const char *name, int pgid, int *resources, int num_resources,
                                int *validation_hwtypes = NULL, int num_hwtypes = 0);

// ***************************************************************************** 
// The UTL_ResetDUTPins function will remove all the pgids previously reported by
// UTL_AddDUTPin. This is typically called as a reset before adding new pgids.

extern void UTL_ResetDUTPins();

// ***************************************************************************** 
// This UTL_AddPinGroup function is used to add a named PinGroup into the UTL pin
// classes and make it available to the PinML class.

extern utl_PinML * UTL_AddPinGroup(const char *name, int group_pgid, int *pin_pgids, int num_pins);

// ***************************************************************************** 
// This UTL_AddPinGroup function is used to add a Expr PinGroup into the UTL pin
// classes and make it available to the PinML class.

extern void UTL_AddPinGroup(int group_pgid, int *pin_pgids, int num_pins);

// ***************************************************************************** 
// The UTL_ResetPinGroups function will remove all the groups previously reported by
// UTL_AddPinGroup. 

extern void UTL_ResetPinGroups();

// ***************************************************************************** 
// The UTL_RemovePinGroup function will remove a specified pin group.

extern void UTL_RemovePinGroup(int group_pgid);

// ***************************************************************************** 
// The UTL_UnitTestAddBus function is used to dynamically create pins in unit
// test. This should never be called in the normal enVision code. The routine
// will algorithmically create a set of pins npins long appending a number
// starting at 1 to the name as the pin names. It will also generate a pin group
// by the name passed in that contains all the generated pins.

bool UTL_UnitTestAddBus(const char *name, int group_pgid, int npins, int first_pgid, int first_chan, int nsites);

// ***************************************************************************** 
// The UTL_UnitTestAddGroup function is used to dynamically create pin groups in unit
// test. This should never be called in the normal enVision code. The routine will
// algorithmically create a pin group containing the pgids between start_pin and end_pin.

bool UTL_UnitTestAddGroup(const char *group_name, int group_pgid, int start_pin, int end_pin);

// ***************************************************************************** 
// The UTL_CreateChannelBasedPins function is intended to be called at the end of
// Adapterboard resolve. It will walk through the UTLResourceManager and create an
// internal pin pgid for each installed resource. These internal pgids will be used
// in support of the drivers to create resource based PinML objects.

void UTL_CreateChannelBasedPins();

// *****************************************************************************
// UTL_CreateSignalResMap() creates diamond signal and resource map. It loads 
// to the VPM(virtual pin map) memory. The dirver code is under system dirver.
// This only create the pin map not including the pin groups.

void UTL_CreateSignalResMap();

// *****************************************************************************
// An instance of this class will set the current pin map alternative to the provided index
// Create this on the stack so the previous map (or default) is automatically restored
// 
// Ex:
//  UTL_SetAlternativeContext _context(pins,0);
// 
class UTL_SetAlternativeContext
{
public:
    UTL_SetAlternativeContext(const utl_IPinML & pins, int index);
    ~UTL_SetAlternativeContext();
private:
    int _backup;
    const utl_IPinML & _pins;
};

// ***************************************************************************** 

struct UTL_PinResDef {
    signed Res;                                         // resource identifier
    UTL::SITE Site;                                          // site if applicable
    signed PinIndex;                                    // pin index into group (used by utl_IPinML)

    void Init()
    {
        Res = -1;
        Site = UTL::NO_SITES;
        PinIndex = -1;
    }
    UTL_PinResDef &operator = (const utl_PinSRec &ot)
    {
        Res = ot.GetResource();
        Site = ot.GetSite();
        PinIndex = ot.GetPinIndex();
        return *this;
    }
};

// ***************************************************************************** 
// utl_PgidLookup class. Used to store Pgids by name and look them up.

class utl_PgidLookup { 
    typedef std::map<std::string, int> map_type;
    public:
        utl_PgidLookup() : LU(), Strs(), Pins()
        { 
        }
        utl_PgidLookup(const utl_PgidLookup &ot) : LU(ot.LU), Strs(ot.Strs), Pins(ot.Pins)
        {
        }
        ~utl_PgidLookup()
        {
        }
        utl_PgidLookup &operator = (const utl_PgidLookup &ot)
        {
            LU = ot.LU;
            Strs = ot.Strs;
            Pins = ot.Pins;
            return *this;
        }
        bool Add(const char *name, int pgid);
        int GetSize() const
        {
            return Pins.size();
        }
        const char *GetPinName(int index) const
        {
            if ((index >= 0) && (index < Strs.size()))
                return Strs[index].c_str();
            return "";
        }
        int GetPgid(int index) const
        {
            if ((index >= 0) && (index < Strs.size()))
                return Pins[index];
            return -1;
        }
        int FindLoc(const char *name)
        {
            if (LU.find(name) != LU.end())
                return LU[name];
            return -1;
        }
        // try_anyway implies searching with TR_FindSymbol if there is no pgid in the map
        int Find(const char *name, bool try_anyway = false);
        void Erase(int index)
        {
            if ((index >= 0) && (index < Strs.size())) {
                LU.erase(Strs[index]);
                Strs.erase(Strs.begin() + index);
                Pins.erase(Pins.begin() + index);
                for (auto it1 = LU.begin(); it1 != LU.end(); ++it1) {
                    if ((*it1).second > index) {
                        (*it1).second--;
                    }
                }
            }
        }
        void Erase()
        {
            LU.clear();
            Strs.clear();
            Pins.clear();
        }
    private:
        map_type LU;
        std::vector<string> Strs;
        std::vector<int> Pins;
};

extern utl_PgidLookup utl_PinMLLookup;

// ***************************************************************************** 
// utl_PgidTable class. Array storage of pointers to Pin classes that can be
// looked up by Pgid. Deals with the fact that Pgid numbers can vary from zero
// to 40,000 or greater.

template<class ST> class utl_PgidTable {
    public:
        utl_PgidTable() : LU(), Obj()
        {
        }
        utl_PgidTable(const utl_PgidTable &ot) : LU(ot.LU), Obj(ot.Obj)
        {
        }
        ~utl_PgidTable()
        {
        }

        utl_PgidTable &operator = (const utl_PgidTable &ot)             // copy operator
        {
            LU = ot.LU;
            Obj = ot.Obj;
            return *this;
        }

        ST *operator [] (int pgid)                                      // lookup by pgid
        {
            std::map<int, int>::iterator it1 = LU.find(pgid);
            if (it1 != LU.end())
                return Obj[(*it1).second];
            return NULL;
        }
        const ST *operator [] (int pgid) const                          // lookup by pgid
        {
            std::map<int, int>::iterator it1 = LU.find(pgid);
            if (it1 != LU.end())
                return Obj[(*it1).second];
            return NULL;
        }
        int GetNumObjects() const
        {
            return Obj.size();
        }
        ST *GetObject(int index)                                        // access object by index (not pgid)
        {
            if ((index >= 0) && (index < Obj.size()))
                return Obj[index];
            return NULL;
        }
        const ST *GetObject(int index) const                            // access object by index (not pgid)
        {
            if ((index >= 0) && (index < Obj.size()))
                return Obj[index];
            return NULL;
        }
        int Add(ST *obj, int pgid)                                      // add a new object to the std::list, return actual index
        {
            if (LU.find(pgid) == LU.end()) {                                    // create new location
                int loc = Obj.size();
                Obj.push_back(obj);
                LU[pgid] = loc;
                return loc;
            }
            else {                                                              // update object
                std::map<int, int>::iterator it1 = LU.find(pgid);
                Obj[(*it1).second] = obj;
                return (*it1).second;
            }
        }
        bool Erase(int pgid)                                            // remove object at specified pgid
        {
            std::map<int, int>::iterator it1 = LU.find(pgid);
            if (it1 != LU.end()) {
                int obj_loc = (*it1).second;
                Obj.erase(Obj.begin() + (*it1).second);
                LU.erase(it1);
                for (it1 = LU.begin(); it1 != LU.end(); ++it1) {
                    if ((*it1).second > obj_loc) {
                        (*it1).second--;
                    }
                }
                return true;
            }
            return false;
        }
        int GetLargestPgid() const
        {
            int ret = -1;
            for (std::map<int, int>::const_iterator it1 = LU.begin(); it1 != LU.end(); ++it1)
                if (it1 -> first > ret)
                    ret = it1 -> first;
            return ret;
        }
        void Erase()                                                    // clear the complete table
        {
            LU.clear();
            Obj.clear();
        }

    private:
        std::map<int, int> LU;
        std::vector<ST *> Obj;
};

extern int utl_GetFirstSingleSitePgid();
extern int utl_GetFirstResourcePgid();

class utl_PinRec {
    public:
        utl_PinRec(const char *name, int pgid, int *chans, int nchans, int *hwtypes = NULL, int num_hwtypes = 0) :
                                                Name(), Pgid(0), Res(NULL), Len(0), HWTypes(), ValidationHWTypes()
        {
            Stuff(name, pgid, chans, nchans, hwtypes, num_hwtypes);
        }
        utl_PinRec(const char *name, int pgid, int res);                // create a resource specific PinRec
        utl_PinRec(const utl_PinRec &ot) : Name(), Pgid(0), Res(NULL), Len(0), HWTypes(ot.HWTypes),
                                                ValidationHWTypes(ot.ValidationHWTypes)
        {
            Stuff(ot.Name.c_str(), ot.Pgid, ot.Res, ot.Len);
        }
        ~utl_PinRec()
        {
            delete [] Res;
        }
        utl_PinRec &operator = (const utl_PinRec &ot)
        {
            Stuff(ot.Name.c_str(), ot.Pgid, ot.Res, ot.Len);
            HWTypes = ot.HWTypes;
            ValidationHWTypes = ot.ValidationHWTypes;
            return *this;
        }

        static const utl_PinRec *FindByPgid(int pgid);

                                                // channel access base off site, 
        int operator [] (UTL::SITE site) const
        {
           return (site <= Len) ? Res[site - UTL::SITE_1].GetResource() : -1;
        }
                                                // is this pin valid on the Active Adapterboard?
        bool Valid() const
        {
            return PinUsed;
        }
        void Stuff(const char *name, int pgid, utl_PinSRec *chans, int nchans);
        void Stuff(const char *name, int pgid, int *chans, int nchans, int *hwtypes = NULL, int num_hwtypes = 0);
                                                // Support for utl_PinDriverCache
        int StuffPinInfo(utl_PinSRec *recs, int start, int index) const
        {
            for (int ii = 0; ii < Len; ++ii)
                recs[start + ii].Set(Res[ii], index);
            return Len;
        }
                                                // Get the name of the Pin
        const char *GetName() const
        {
            return Name.c_str();
        }
        const char *GetChannelName(UTL::SITE site) const;
        const UTL::IntM GetResourceInstance() const;
        const UTL::IntM GetSlotNumber() const;
        const UTL::IntM GetSlotChannel() const;
        int GetChannel(UTL::SITE site) const
        {
            if (IsResourcePin())
                return Res[0].GetResource();
            if ((site >= UTL::SITE_1) && (site <= Len))
                return Res[site - 1].GetResource();
            return -1;
        }
        const utl_PinSRec GetPinRec(UTL::SITE site) const
        {
            if ((site >= UTL::SITE_1) && (site <= Len))
                return Res[site - UTL::SITE_1];
            return utl_PinSRec();
        }
        const utl_HWAttr &GetHWTypes() const
        {
            return HWTypes;
        }
        void StuffValidationHardwareTypes(int *types, int ntypes)
        {
            ValidationHWTypes.Clear();
            if ((ntypes > 0) && (types != NULL)) {
                for (int ii = 0; ii < ntypes; ++ii)
                    ValidationHWTypes += types[ii];
            }
        }
        const utl_HWAttr &GetValidationHardwareTypes() const
        {
            return ValidationHWTypes;
        }
        bool IsResourcePin() const;
        bool IsDynamicPin() const;
        bool Substitute(int slot, int from_chan, int to_chan);

        int GetLen() const
        {
            return Len;
        }

        UTL::FloatM GetPathResistance() const;
        void SetPathResistance(UTL::SITE site, double resistance);

    private:
        utl_PinSRec *Res;                       // array of PinSRecs by site;
        int Len;                                // length of the Res array
        std::string Name;                            // pin name
        int Pgid;                               // pgid to use to get the other information
        bool PinUsed;                           // is the pin active in the Active Adapterboard?
        utl_HWAttr HWTypes;                     // contains superset of hardware types of resources
        utl_HWAttr ValidationHWTypes;           // contains all the validation hardware types.

//      const char *GenPinName(int pgid);
        utl_PinRec();                           // disable default constructor
};

extern utl_PgidTable<utl_PinML>& utl_PinMLByPgid();        // All groups by pgid

extern std::vector<int> utl_PgidByResource;                  // All the resource based pgids by resource

extern bool utl_WasPinMapUpdated();                             // Indicates that the drivers updated the pinmap - done for Supply Ganging
extern bool utl_IsPinMapOpenForUpdate();                        // Used to gate off updates that won't be serviced.

extern void utl_SetUpdateMode(bool mode);

// utl_DynamicPinValidator class  - keeps track of pins involved in Concurrent Test in Test Program.
// When Test program executes a Concurrent Test, this class keeps track of pins used
// by the active Test Group in each Section (in SectionBitSet) to avoid any pin conflicts between sections.
// The CTest after executing its entry object, registers itself with this class and sets 
// Dynamic Validation Context.  Everytime it enters a Section, calls SetActiveSectionIndex().
// When a TG within a Section starts, it submits the pins used by Digital Setup Object to SectionBitSet 
// for validation and register itself as Active Test Group.  Whenever an user API is called, 
// the relevant PinML is checked against all the sections (other than the active section) 
// for any conflicts.  If any conflict is found, this routine throws error.  
// If no conflict exits, the pins are added to SectionBitSet.  When TG exits, SectionBitSet is cleared 
// and pins are available for re-use by other Sections.  The CTest after finishing all Sections, 
// resets Dynamic Validation Context from which point no pin validation is performed.
// Within Dynamic Validation Context, checking can be temporarily suspended (useful during Levels setting) 
// by setting Active Section to -1

namespace LTXC { namespace Cosmos { class BitMask; } }
class utl_DynamicPinValidator {
    public:
        // Returns singleton object
        static utl_DynamicPinValidator &getInstance();
        
        // Sets Validation context.  If false, rest of the arguments are ignored.
         void SetValidationContext(const bool isValidationContext, const int CTestId=-1, const char *cTestName="", 
                                   const int sectionCount=0, const std::vector<const char *> &sectionNames=std::vector<const char*>());

        // Returns status of Validation Context
        bool GetValidationContext() const { return IsValidationContext; }

        // Sets Active Section.  Setting to -1 temporarily suspends Validation Context (e.g. during Levels setting)
        void SetActiveSection(const int activeSectionIndex);

        // Starts Test Group in active Section and submit Digital Setup pins (if any) to SectionBitSet
        bool StartTestGroup(const char *testGroupName, UTL::PinML &pins);

        // Clears SectionBitSet and releases pins used by Test Group
        void EndTestGroup ();

        // checks pins for conflict with other Section pins.  If no conflict found, submit pins to SectionBitSet of active section.
        bool ValidatePins(const UTL::PinML &pins, const std::string debugInfo, const bool suppress_error);

        // checks if pins are valid for current active Section
        bool IsPinInContext(const UTL::PinML &pins) const; 

    private:
        // ctor
        utl_DynamicPinValidator():IsValidationContext(false), CTestId(-1), CTestName(), NumSections(0), SectionNames(),
                                  TestGroupNames(), SectionBitSets(), ActiveSectionIndex(-1) {}
        // dtor
        ~utl_DynamicPinValidator();

        // singleton no implementation
        utl_DynamicPinValidator(const utl_DynamicPinValidator&);
        void operator=(const utl_DynamicPinValidator&);

        bool IsValidationContext;
        int CTestId;    // CHECK_ME Need this?
        std::string CTestName;
        int NumSections;
        std::vector<std::string> SectionNames;
        std::vector<std::string> TestGroupNames;
        std::vector<LTXC::Cosmos::BitMask *> SectionBitSets;
        // zero based.  Negative one (-1) represents no active section. 
        int ActiveSectionIndex;

        friend class UTL_BYPASS_DYNAMIC_PIN_VALIDATOR;
};

// ***************************************************************************** 
// UTL_BYPASS_DYNAMIC_PIN_VALIDATOR - class to bypass the dynamic pin validation
// ***************************************************************************** 
class UTL_BYPASS_DYNAMIC_PIN_VALIDATOR {
public:
    UTL_BYPASS_DYNAMIC_PIN_VALIDATOR (bool enable = true);
    ~UTL_BYPASS_DYNAMIC_PIN_VALIDATOR ();
private:
    int PrevActiveSectionIndex;

    UTL_BYPASS_DYNAMIC_PIN_VALIDATOR (const UTL_BYPASS_DYNAMIC_PIN_VALIDATOR &);
    UTL_BYPASS_DYNAMIC_PIN_VALIDATOR& operator= (const UTL_BYPASS_DYNAMIC_PIN_VALIDATOR &);
}; // class UTL_BYPASS_DYNAMIC_PIN_VALIDATOR

// ***************************************************************************** 
// utl_PinDriverCache - flattened class representing a PinML that contains all the
// attributes needed to filter out specific hardware types and to support fast
// driver iteration of the pins and internal variable types that support this service.
// This class represents a rectangle of utl_PinSRec, site by pin index which matches
// the pins in the represented PinML and the number of loaded Sites. Surrounding the
// rectangle on both Axis's is an array of utl_HWAttr classes with the sum of
// hardware attributes along that axis of the rectangle. The PinAttrs variable
// represents the combined pin attributes of each pin index. The SiteAttrs variable
// represents the combined site attributes of each site. The ValidateAttrs variable
// represents the validation hardware types of each pin index.
// This class also contains the storage for the PropertyManager driver std::list.

class utl_PinDriverCache {
	    ~utl_PinDriverCache(); // Managed object. Can only be deleted by destroy method.
    public:
        utl_PinDriverCache(const utl_PinML &parent, double);
        utl_PinDriverCache(const utl_PinML &parent, const utl_PinDriverCache &ot, double);
        utl_PinDriverCache(const int *res, int num_res, double, double);
        utl_PinDriverCache(const UTL_PinResDef *resources, int num_res, double, double);

        static const UTL_PIN2DRIVER_INFO &getNullP2DInfo();
        static const UTL_PIN2DRIVER_LIST &getEmptyP2DList();

		// Access, will fault if parameters are not valid
        const utl_HWAttr &operator [] (int index)      const;
        const utl_HWAttr &operator [] (UTL::SITE site) const;

		// Direct access interfaces.
        int                          GetNumSites()   const { return NumSites; }
        int                          GetNumPins()    const { return NumPins;  }
        int                          GetNumRecs()    const { return NumRecs;  }
        const utl_PinML             *GetParent()     const { return Parent; }
        int                          GetPgid()       const { return Pgid; }

		// Services
        const utl_PinSRec &GetPinRec(UTL::SITE site, int index) const;

        bool Contains(UTL::SITE site, int hw_type) const;     // does specified site contain it?
        bool Contains(UTL::SITE site, const utl_HWAttr &ot) const;
        bool Contains(int index, int hw_type) const;     // does specified pin index contain it?
        bool Contains(int index, const utl_HWAttr &ot) const;

        const utl_HWAttr &GetAllTypes() const;
        const utl_HWAttr &GetValidationTypes(int pin_index) const;
        const utl_HWAttr &GetHWTypes(UTL::SITE site) const;
        const utl_HWAttr &GetHWTypes(int pin_index) const;

        const std::set<int>    &PinTypeObjectIDSet() const;
        const LTXC::Cosmos::BitMask &GetPinsBitSet() const;
		bool                       HasRedundantRes() const;

        const UTL_PIN2DRIVER_LIST &GetDriverList(int property_manager_id) const;

        const utl_IPinML &GetInternalPinML(); // Triggers rebuild if dirty.
		const LTXC::Core::ResourceId &GetTesterBusResourceId();

        void MarkDirty();
        bool RebuildIfNeeded();                         // rebuilds this class based off new Pin object content
        int GenDriverCache(int property_manager_id, const UTL_DRIVER_LOOKUP &LU, const char *driver_name);
        int CheckDriverCache(int property_manager_id, const UTL_DRIVER_LOOKUP &LU, const char *driver_name);

		// Managed object interface. Inc on new reference, Deletes object when refCount = 0.
		void incRefCount() { _refCount.inc(); }
		void destroy()     { if (_refCount.dec()) delete this; }

		bool IsInternal(const utl_IPinML&) const;

    private:
		LTXC::Cosmos::AtomicCounter _refCount;  // thread-safe usage counter so utl_IPinML can exist on it's own

        const utl_PinML *Parent;                // parent utl_PinML class
        int Pgid;                               // pgid representing utl_PinML
        int NumSites;                           // cached number of sites
        int NumPins;                            // cached number of pin indexes
        int NumRecs;                            // number of elements in Recs array

        bool IsDirty;
		bool RedundantRes;

        utl_PinSRec *Recs;                      // Sites on inside, pin indexes on outside
        utl_HWAttr AllTypes;                    // all the types in group
        utl_HWAttrArray PinAttrs;               // union of each pin index's HW types
        utl_HWAttrArray SiteAttrs;              // union of each site's HW types
        utl_HWAttrArray ValidateAttrs;          // union of validation hardware types

        utl_IPinML InternalPinML;               // non filtered IPinML instance dirty flag
        std::vector<UTL_PIN2DRIVER_LIST> DriverList; // cached driver std::list

        // BitSet representing pgids of all pins (upto Dynamic Pins) in the std::list.
        // We do not track Resource based pins.
        LTXC::Cosmos::BitMask PinsBitSet;

        std::set<int> PinTypeObjectIDs;         // Stores unique IDs to EVO_PinType BaseSymbols

		const LTXC::Core::ResourceId *_tbusRsrcId;

		void rebuildInternals(int);

        utl_PinDriverCache();                          // not accessable
        utl_PinDriverCache(const utl_PinDriverCache&); // not accessable
        utl_PinDriverCache &operator=(const utl_PinDriverCache&); // not accessable
};


const UTL::hdr_handle utl_PinMDefault = utl_SVHdr(UTL::SV_PIN, UTL::SV_SCALAR_M, -1).HD;

class utl_PinM {
    public:
        utl_PinM(int pgid = -1) : HD(utl_PinMDefault)
        {
            HD.HD = utl_PinMDefault;
            HD.RD.SetPgid(pgid);
        }
        utl_PinM(const utl_PinM &ot) : HD(ot.HD)
        {
        }
        utl_PinM(const utl_SVHdr &hd) : HD(hd)
        {
        }
        ~utl_PinM()
        {
            HD.HD = UTL::UTL_HDVOID;
        }
        inline utl_PinM &operator = (const utl_PinM &ot);
        inline utl_PinM &operator = (int pgid);
        bool operator == (const utl_PinM &ot) const
        {
            return ((HD.RD.Type == ot.HD.RD.Type) && (HD.RD.Pgid == ot.HD.RD.Pgid)) ? true : false;
        }
        bool operator != (const utl_PinM &ot) const
        {
            return ((HD.RD.Type != ot.HD.RD.Type) || (HD.RD.Pgid != ot.HD.RD.Pgid)) ? true : false;
        }
        UTL::hdr_handle GetHandle() const
        {
            return HD.HD;
        }
        int GetPgid() const
        {
            return HD.RD.GetPgid();
        }
        void SetPgid(int pgid)
        {
            HD.RD.SetPgid(pgid);
        }
        const UTL::StringS GetText() const
        {
            std::stringstream strm;
            Print(strm);
            UTL::StringS temp = strm.str().c_str();
            return temp;
        }
        void Print(std::ostream & st = std::cout) const
        {
            if (HD.RD.GetPgid() < 0)
                st << "UTL_VOID";
            else
                st << GetName();
        }
        const UTL::StringS GetName() const;
        bool Valid() const
        {
            const utl_PinRec *rec((HD.RD.Type == UTL::SV_PIN) ? utl_PinRec::FindByPgid(HD.RD.GetPgid()) : NULL);
            if (rec != NULL)
                return rec -> Valid();
            return false;
        }
        const UTL::StringS GetChannelName(UTL::SITE site) const
        {
            const utl_PinRec *rec((HD.RD.Type == UTL::SV_PIN) ? utl_PinRec::FindByPgid(HD.RD.GetPgid()) : NULL);
            if (rec != NULL)
                return rec -> GetChannelName(site);
            return "";
        }
        const UTL::IntM GetResourceInstance() const
        {
            const utl_PinRec *rec((HD.RD.Type == UTL::SV_PIN) ? utl_PinRec::FindByPgid(HD.RD.GetPgid()) : NULL);
            if (rec != NULL)
                return rec -> GetResourceInstance();
            return -1;
        }
        const UTL::IntM GetSlotNumber() const
        {
            const utl_PinRec *rec((HD.RD.Type == UTL::SV_PIN) ? utl_PinRec::FindByPgid(HD.RD.GetPgid()) : NULL);
            if (rec != NULL)
                return rec -> GetSlotNumber();
            return -1;
        }
        const UTL::IntM GetSlotChannel() const
        {
            const utl_PinRec *rec((HD.RD.Type == UTL::SV_PIN) ? utl_PinRec::FindByPgid(HD.RD.GetPgid()) : NULL);
            if (rec != NULL)
                return rec -> GetSlotChannel();
            return -1;
        }
        int GetChannel(UTL::SITE site) const
        {
            const utl_PinRec *rec((HD.RD.Type == UTL::SV_PIN) ? utl_PinRec::FindByPgid(HD.RD.GetPgid()) : NULL);
            if (rec != NULL)
                return rec -> GetChannel(site);
            return -1;
        }
        //utl_PinRec *GetPinRec()
        //{
		//return ((HD.RD.Type == UTL::SV_PIN) ? utl_PinRec::FindByPgid(HD.RD.GetPgid()) : NULL);
		//}
        const utl_PinRec *GetPinRec() const
        {
            return ((HD.RD.Type == UTL::SV_PIN) ? utl_PinRec::FindByPgid(HD.RD.GetPgid()) : NULL);
        }
                                                // Driver support
        static utl_PinM GetInternal(UTL::PinM &ot)
        {
            return reinterpret_cast<utl_PinM&>(ot);
        }
        static const utl_PinM GetInternal(const UTL::PinM &ot)
        {
            return reinterpret_cast<const utl_PinM&>(ot);
        }
        const utl_HWAttr &GetValidationHardwareTypes() const
        {
            const utl_PinRec *rec((HD.RD.Type == UTL::SV_PIN) ? utl_PinRec::FindByPgid(HD.RD.GetPgid()) : NULL);
            if (rec != NULL)
                return rec -> GetValidationHardwareTypes();
            return NIL_ValidationHardwareType;
        }

        std::string GetInstrumentNames() const;

        void SetPathResistance(UTL::SITE site, double resistance)
        {
            utl_PinRec *rec = const_cast<utl_PinRec *>(GetPinRec());
            if (rec)
                rec->SetPathResistance(site, resistance);
        }

        UTL::FloatM GetPathResistance() const
        {
            const utl_PinRec *rec = GetPinRec();
            return (rec ? rec->GetPathResistance() : UTL::UTL_VOID);
        }

        friend class utl_PinMCast;
        friend class utl_PinML;
        friend class UTL::PinML;
        friend class UTL::PinM;
    private:
        utl_SVHdr HD;

        inline void SetParentPinML(utl_PinML * ptr);
        inline utl_PinML * GetParentPinML();

        static utl_HWAttr NIL_ValidationHardwareType;

        static utl_PinM &GetPinM(UTL::hdr_handle &hd)
        {
            return *reinterpret_cast<utl_PinM*>(&hd);
        }
        static const utl_PinM &GetPinM(const UTL::hdr_handle &hd)
        {
            return *reinterpret_cast<const utl_PinM*>(&hd);
        }
};

class utl_PinMCast : public UTL::PinM {
    public:
        utl_PinMCast() : UTL::PinM()
        {
        }
        utl_PinMCast(int pgid) : UTL::PinM()
        {
            utl_PinM::GetPinM(HD).SetPgid(pgid);
        }
        utl_PinMCast(const UTL::PinM &ot) : UTL::PinM(ot)
        {
        }
        utl_PinMCast(const utl_PinMCast &ot) : UTL::PinM()
        {
            HD = ot.HD;
        }
        utl_PinMCast(const utl_PinMCast &ot, utl_PinML * parent) : UTL::PinM(ot)
        {
            utl_PinM::GetPinM(HD).SetParentPinML(parent);
        }
        ~utl_PinMCast()
        {
        }
        utl_PinMCast &operator = (const utl_PinMCast &ot)
        {
            HD = ot.HD;
            return *this;
        }
        utl_PinMCast &operator = (const utl_PinM &ot)
        {
            HD = ((utl_PinMCast *)&ot) -> HD;
            return *this;
        }
        int GetPgid() const
        {
            return utl_PinM::GetPinM(HD).GetPgid();
        }
        bool operator == (const utl_PinMCast &ot) const
        {
            return (utl_PinM::GetPinM(HD) == utl_PinM::GetPinM(ot.HD));
        }
        bool operator == (const utl_PinM &ot) const
        {
            return (utl_PinM::GetPinM(HD) == ot);
        }
        bool operator != (const utl_PinMCast &ot) const
        {
            return utl_PinM::GetPinM(HD) == utl_PinM::GetPinM(ot.HD);
        }
        bool operator != (const utl_PinM &ot) const
        {
            return (utl_PinM::GetPinM(HD) != ot);
        }
        friend class utl_PinML;
    private:
        utl_PinM &GetPinM()
        {
            return *((utl_PinM *)&HD);
        }
        const utl_PinM &GetPinM() const
        {
            return *((const utl_PinM *)&HD);
        }
};

// ***************************************************************************** 
// utl_PinSet class - bitset class that has subset, superset comparison operators.

class utl_PinSet {
    public:
        utl_PinSet(int len = 0) : Arr(NULL), Len(0)
        {
            Resize(len);
        }
        utl_PinSet(const utl_PinSet &ot) : Arr(NULL), Len(0)
        {
            *this = ot;
        }
        ~utl_PinSet()
        {
            if (Arr != NULL) {
                delete[] Arr;
                Arr = NULL;
                Len = 0;
            }
        }
        utl_PinSet &operator = (const utl_PinSet &ot)
        {
            if (Len != ot.Len)
                Resize((ot.Len << 6) - 1, false);
            memcpy(Arr, ot.Arr, Len * sizeof(int64_t));
            return *this;
        }
        utl_PinSet &operator += (const utl_PinSet &ot)                  // union
        {
            if (Len < ot.Len)
                Resize((ot.Len << 6) - 1);
            for (int ii = 0; ii < ot.Len; ii++)
                Arr[ii] |= ot.Arr[ii];
            return *this;
        }
        utl_PinSet &operator -= (const utl_PinSet &ot)                  // exclusion
        {
            int min = (Len < ot.Len) ? Len : ot.Len;
            for (int ii = 0; ii < min; ++ii)
                Arr[ii] &= (~ot.Arr[ii]);
            return *this;
        }
        utl_PinSet &operator *= (const utl_PinSet &ot)                  // intersection
        {
            int min = (Len < ot.Len) ? Len : ot.Len;
            int ii = 0;
            for (ii = 0; ii < min; ++ii)
                Arr[ii] &= ot.Arr[ii];
            for (ii = min; ii < Len; ++ii)
                Arr[ii] = 0;
            return *this;
        }
        void Set(int pin)
        {
            if ((pin >= 0) && ((pin >> 6) < Len))
                Arr[pin >> 6] |= ((int64_t)1 << (pin & 0x3F));
            else if (pin >= 0) {
                Resize(pin);
                Arr[pin >> 6] |= ((int64_t)1 << (pin & 0x3F));
            }
        }
        void Reset(int pin)
        {
            if ((pin >= 0) && ((pin >> 6) < Len))
                Arr[pin >> 6] &= ~((int64_t)1 << (pin & 0x3F));
            else if (pin >= 0)
                Resize(pin);
        }
        bool IsSet(int pin) const
        {
            if ((pin >= 0) && ((pin >> 6) < Len))
                return (Arr[pin >> 6] & ((int64_t)1 << (pin & 0x3F))) ? true : false;
            return false;
        }
        int NumSet() const
        {
            int ret = 0;
            for (int ii = 0; ii < Len; ++ii)
                if (Arr[ii] != 0)
                    ret += utl_BitCountT(Arr[ii]).NumBitsSet();
            return ret;
        }
        bool HasAny(const utl_PinSet &ot) const
        {
            int min = (Len < ot.Len) ? Len : ot.Len;
            for (int ii = 0; ii < min; ++ii)
                if (Arr[ii] & ot.Arr[ii])
                    return true;
            return false;
        }
        bool operator == (const utl_PinSet &ot) const
        {
            int min = (Len < ot.Len) ? Len : ot.Len;
            for (int ii = 0; ii < min; ++ii)
                if (Arr[ii] != ot.Arr[ii])
                    return false;

            for(int ii = min; ii < Len; ++ii)
                if (Arr[ii] != 0)
                    return false;

            for(int ii = min; ii < ot.Len; ++ii)
                if (ot.Arr[ii] != 0)
                    return false;

            return true;
        }
        bool operator != (const utl_PinSet &ot) const
        {
            return !operator==(ot);
        }
        bool operator < (const utl_PinSet &ot) const
        {
            if (operator <= (ot))
                return operator != (ot);
            return false;
        }
        bool operator <= (const utl_PinSet &ot) const
        {
            int min = (Len < ot.Len) ? Len : ot.Len;
            int ii = 0;
            for (ii = 0; ii < min; ii++)
                if (Arr[ii] & (~ot.Arr[ii]))            // if any pins are in me that are not in ot then return false
                        return false;
            for (; ii < Len; ii++)                      // only happens when Len is greater than ot.Len
                if (Arr[ii] != 0)                       // says that there are pins in me that are not in ot
                        return false;
            return true;
        }
        bool operator > (const utl_PinSet &ot) const
        {
            if (operator >= (ot))
                return operator != (ot);
            return false;
        }
        bool operator >= (const utl_PinSet &ot) const
        {
            int min = (Len < ot.Len) ? Len : ot.Len;
            int ii = 0;
            for (ii = 0; ii < min; ++ii)
                if (ot.Arr[ii] & (~Arr[ii]))            // if any pins are in ot that are not in me then return false
                        return false;
            for (; ii < ot.Len; ii++)                   // only happens when ot.Len is greater than Len
                if (ot.Arr[ii] != 0)                    // says that there are pins in ot that are not in me
                        return false;
            return true;
        }
        void Erase()
        {
            if (Arr != NULL) {
                delete[] Arr;
                Arr = NULL;
                Len = 0;
            }
        }
        void Resize(int pin, bool copy = true)
        {
            int len = (pin >> 6) + 1;
            if (len != Len) {
                if (len < 1)
                    len = 1;
                int64_t *arr = new int64_t[len];
                if (Arr != NULL) {
                    if (copy) {
                        int min = (len > Len) ? Len : len;
                        memcpy(arr, Arr, min * sizeof(int64_t));
                        if (min < len)
                            memset(&(arr[min]), char(0), (len - min) * sizeof(int64_t));
                    }
                    else
                        memset(arr, char(0), len * sizeof(int64_t));
                    delete[] Arr;
                    Arr = arr;
                    Len = len;
                }
                else {
                    memset(arr, char(0), len * sizeof(int64_t));
                    Arr = arr;
                    Len = len;
                }
            }
        }
    private:
        int64_t *Arr;
        int Len;
};

// ***************************************************************************** 
// utl_PinML class. Internal version of the PinML class.

class utl_PinMLIter;
class utl_BasicRef;                     // forward reference

class utl_PinML : public utl_BasicVar {
    private:
        enum PINML_TYPE
        {
            UNINITIALIZED_PINML,
            SINGLE_PIN,
            RO_PINGROUP,
            RW_PINGROUP
        };
        typedef utl_PinML INT;
    public:
        typedef std::vector<utl_PinMCast> pin_vector_type;
        utl_PinML() : utl_BasicVar(UTL::SV_PIN, UTL::SV_LIST_M),
                                                        Pgid(-1), DisablePgidIsSet(false),Type(UNINITIALIZED_PINML),GroupTransactionCount(-1)
        {
        }
        utl_PinML(const utl_PinML &ot) : utl_BasicVar(UTL::SV_PIN, UTL::SV_LIST_M), Pins(ot.Pins), PS(ot.PS),
                                                        Pgid(ot.Type == RW_PINGROUP ? -1 : ot.Pgid), Name(ot.Name), 
                                                        DisablePgidIsSet(false),Type(ot.Type),GroupTransactionCount(-1)
        {
            pin_vector_type::iterator it = Pins.begin(), end = Pins.end();
            for(; it != end; ++it)
                (*it).GetPinM().SetParentPinML(this);
        }
        // PinGroup by name
        utl_PinML(const char *name, int pgid, int *pins, int npins) : utl_BasicVar(UTL::SV_PIN, UTL::SV_LIST_M),
                                                        Pgid(-1), DisablePgidIsSet(false),Type(name == NULL && pgid == -1 ? RW_PINGROUP : RO_PINGROUP),GroupTransactionCount(-1)
        {
            Stuff(name, pgid, pins, npins);
        }
        // PinGroup
        utl_PinML(int pgid, int *pins, int npins) : utl_BasicVar(UTL::SV_PIN, UTL::SV_LIST_M),
                                                        Pgid(-1), DisablePgidIsSet(false),Type(pgid == -1 ? RW_PINGROUP : RO_PINGROUP),GroupTransactionCount(-1)
        {
            Stuff(NULL, pgid, pins, npins);
        }
        // Pin
        utl_PinML(const char *name, int pgid) : utl_BasicVar(UTL::SV_PIN, UTL::SV_LIST_M),
                                                        Pgid(-1), DisablePgidIsSet(false),Type(SINGLE_PIN),GroupTransactionCount(-1)
        {
            Stuff(name, pgid, &pgid, 1);
        }
        // Pin std::list from Expr
        utl_PinML(int * pins, int npins) : utl_BasicVar(UTL::SV_PIN, UTL::SV_LIST_M),
                                                        Pgid(-1), DisablePgidIsSet(false),Type(RW_PINGROUP),GroupTransactionCount(-1)
        {
            Stuff(NULL, -1, pins, npins);
        }
        virtual ~utl_PinML()
        {
            // No need to check for read only or not when destroying ourselves
            // If we weren't supposed to be destroyed, it should have been
            // prevented before this point.
            if (utl_PinMLByPgid()[Pgid] == this)
                utl_PinMLByPgid()[Pgid] -> Erase();
            Erase(false, true);
        }
        virtual std::string GetExprText() const
        {
            CheckReadOnlyGroup();
            if (!Name.empty())
                return Name;
            else if (Pins.size())
            {
                std::stringstream st;
                st << Pins[0];
                for (int ii = 1; ii < Pins.size(); ++ii)
                    st << " + " << Pins[ii];
                return st.str();
            }
            return "";
        }
        virtual const UTL::StringS GetText() const
        {
            std::stringstream strm;
            Print(strm);
            UTL::StringS temp = strm.str().c_str();
            return temp;
        }
        virtual void Print(std::ostream & st = std::cout) const
        {
            CheckReadOnlyGroup();
            if (Name.empty() == false)
                st << Name.c_str() << ": ";
            if (Pins.size() < 1)
                st << "empty PinML";
            else if (Pins.size() > 8)
                st << "PinML[" << Pins.size() << "] = " << Pins[0] << ".." << Pins[Pins.size() - 1];
            else {
                st << "PinML[" << Pins.size() << "] = " << Pins[0];
                for (int ii = 1; ii < Pins.size(); ++ii)
                    st << "," << Pins[ii];
            }
        }
        virtual void CopyContent(const utl_BasicVar &ot)
        {
            if ((ot.GetType() == UTL::SV_PIN) && (ot.GetConfig() == UTL::SV_LIST_M))
                *this = *((const utl_PinML *)&ot);
        }
        virtual bool Compare(const utl_BasicVar &ot) const
        {
            if ((ot.GetType() == UTL::SV_PIN) && (ot.GetConfig() == UTL::SV_LIST_M))
                return (*this == *((const utl_PinML *)&ot));
            return false;
        }
        virtual bool AddRef(utl_BasicRef &ref) const
        {
            ((utl_PinML *) this) -> Refs.push_back(&ref);
            ((utl_PinML *) this) -> IncRefs();
            return true;
        }
        virtual bool DelRef(utl_BasicRef &ref) const
        {
            ((utl_PinML *) this) -> Refs.remove(&ref);
            ((utl_PinML *) this) -> DecRefs();
            return true;
        }
        virtual int GetDimension(int dim) const // dim 0 is number of dimensions, dim 1 - 3 are dimension sizes
        {
            return (dim == 0) ? 1 : (dim == 1) ? GetNumPins() : 0;
        }

        const UTL::StringS GetName() const
        {
            if (Name.empty() == false)
                return Name.c_str();
            return "";
        }
        bool Valid() const
        {
            CheckReadOnlyGroup();
            return (Pins.empty()) ? false : true;
        }
                                        // Special operators
        UTL::PinM &operator [] (int which)
        {
            CheckReadOnlyGroup();
            // If the group is read only, utl_PinM will error on any attempt to assign a value to the pin
            if ((which >= 0) && (which < Pins.size()))
                return Pins[which];
            utl_SVReportError(UTL_ERR_INVALID_PARAMETER, "Attempt to access pin out of pin group range");
            static UTL::PinM retval;
            retval = UTL::UTL_VOID;
            return retval;
        }
        const UTL::PinM operator [] (int which) const
        {
            CheckReadOnlyGroup();
            if ((which >= 0) && (which < Pins.size()))
                return Pins[which];
            return UTL::UTL_VOID;
        }
                                        // Comparison operators
        bool operator == (const utl_PinM &ot) const     // equal
        {
            CheckReadOnlyGroup();
            return ((Pins.size() == 1) && (Pins[0] == ot)) ? true : false;
        }
        bool operator == (const utl_PinML &ot) const    // equal
        {
            CheckReadOnlyGroup();
            return (PS == ot.PS);
        }
        bool operator != (const utl_PinM &ot) const     // not equal
        {
            CheckReadOnlyGroup();
            return ((Pins.size() != 1) || (Pins[0] != ot)) ? true : false;
        }
        bool operator != (const utl_PinML &ot) const    // not equal
        {
            CheckReadOnlyGroup();
            return (PS != ot.PS);
        }
        bool operator < (const utl_PinM &/*ot*/) const      // subset
        {
            CheckReadOnlyGroup();
            return  false;
        }
        bool operator < (const utl_PinML &ot) const     // subset
        {
            CheckReadOnlyGroup();
            return (PS < ot.PS);
        }
        bool operator <= (const utl_PinM &ot) const     // subset or equal
        {
            CheckReadOnlyGroup();
            return ((Pins.size() == 1) && (Pins[0] == ot)) ? true : false;
        }
        bool operator <= (const utl_PinML &ot) const    // subset or equal
        {
            CheckReadOnlyGroup();
            return (PS <= ot.PS);
        }
        bool operator > (const utl_PinM &ot) const      // superset
        {
            CheckReadOnlyGroup();
            return (PS.IsSet(ot.GetPgid()) && (Pins.size() > 1)) ? true : false;
        }
        bool operator > (const utl_PinML &ot) const     // superset
        {
            CheckReadOnlyGroup();
            return (PS > ot.PS);
        }
        bool operator >= (const utl_PinM &ot) const     // superset or equal
        {
            CheckReadOnlyGroup();
            return PS.IsSet(ot.GetPgid());
        }
        bool operator >= (const utl_PinML &ot) const    // superset or equal
        {
            CheckReadOnlyGroup();
            return (PS >= ot.PS);
        }
        bool HasIntersection (const utl_PinML &ot) const    // intersecting
        {
            CheckReadOnlyGroup();
            return (PS.HasAny(ot.PS));
        }
                                        // Assignment operators
        utl_PinML &operator = (const utl_PinMCast &ot)
        {
            Erase();
            if (!ot.Valid())
                    utl_SVReportError(UTL_ERR_INVALID_PIN, "Invalid pin");
            else
            {
                Pgid = ot.GetPgid();
                Pins.push_back(utl_PinMCast(ot,this));
                PS.Set(Pgid);
                Type = SINGLE_PIN;
            }
            MarkDriverCacheDirty();
            return *this;
        }
        utl_PinML &operator = (const utl_PinML &ot)
        {
            Erase();
            Pins = ot.Pins;
            std::vector<int> pgids;
            pgids.reserve(Pins.size());
            pin_vector_type::iterator it = Pins.begin(), end = Pins.end();
            for(; it != end; ++it)
            {
                pgids.push_back((*it).GetPgid());
                (*it).GetPinM().SetParentPinML(this);
            }
            PS = ot.PS;
            Type = ot.Type;
            Name = ot.Name;
            if ( ot.Type == RW_PINGROUP )
            {
                Pgid = -1;
                AllocatePgid();
                if(pgids.empty())
                    SetEvPins(0, NULL);
                else
                    SetEvPins(pgids.size(),&(pgids.front()));
            }
            else
                Pgid = ot.Pgid;
            MarkDriverCacheDirty();
            return *this;
        }
        utl_PinML &operator += (const utl_PinMCast &ot)         // union
        {
            int pgid = ot.GetPgid();
            if (CheckReadOnlyGroup())
                utl_SVReportError(UTL_ERR_CHANGE_NOT_ALLOWED, "Attempt to modify enVision created pin group");
            else if (!ot.Valid())
                return *this; // PinML + UTL_VOID = PinML
            else if (PS.IsSet(pgid) == false)
            {
                // First use of blank PinML, give it a valid Pgid and set it to a read/write group
                if (Type == UNINITIALIZED_PINML)
                    UnsetReadOnly();

                if (Type == SINGLE_PIN)
                    UnsetReadOnly();

                Pins.push_back(utl_PinMCast(ot,this));
                PS.Set(pgid);
                SetEvPin(pgid);
                MarkDriverCacheDirty();
            }
            return *this;
        }
        utl_PinML &operator += (const utl_PinML &ot)    // union
        {
            if (CheckReadOnlyGroup())
                utl_SVReportError(UTL_ERR_CHANGE_NOT_ALLOWED, "Attempt to modify enVision created pin group");
            else if (PS != ot.PS)
            {
                // First use of blank PinML, give it a valid Pgid and set it to a read/write group
                if (Type == UNINITIALIZED_PINML)
                    UnsetReadOnly();

                if (Type == SINGLE_PIN)
                {
                    int tmpPgid = Pgid;
                    UnsetReadOnly();
                    SetEvPin(tmpPgid);
                }
                else if (Type == RW_PINGROUP)
                {
                    SetEvPin(ot.Pgid);
                }
                for (pin_vector_type::const_iterator it1 = ot.Pins.begin(); it1 != ot.Pins.end(); ++it1)
                    if (PS.IsSet((*it1).GetPgid()) == false)
                        Pins.push_back(utl_PinMCast(*it1,this));
                PS += ot.PS;
                MarkDriverCacheDirty();
            }
            return *this;
        }
        utl_PinML &operator += (const char *name)
        {
            if (CheckReadOnlyGroup())
                utl_SVReportError(UTL_ERR_CHANGE_NOT_ALLOWED, "Attempt to modify enVision created pin group");
            else
            {
                utl_PinML *rec = Parse(name);
                if (rec != NULL)
                    (*this) += (*rec);
            }
            return *this;
        }
        utl_PinML &operator -= (const utl_PinMCast &ot)         // exclusion
        {
            int pgid = ot.GetPgid();
            if (CheckReadOnlyGroup())
                utl_SVReportError(UTL_ERR_CHANGE_NOT_ALLOWED, "Attempt to modify enVision created pin group");
            else if (!ot.Valid())
                return *this; // PinML - UTL_VOID = PinML
            else if (PS.IsSet(pgid))
            {
                // First use of blank PinML, give it a valid Pgid and set it to a read/write group
                if (Type == UNINITIALIZED_PINML)
                    UnsetReadOnly();

                if (Type == SINGLE_PIN)
                {
                    int tmpPgid = Pgid;
                    UnsetReadOnly();
                    SetEvPin(tmpPgid);
                }
                else if (Type == RW_PINGROUP)
                {
                    UnsetEvPin(pgid);
                }
                DisablePgidIsSet = true;
                for (pin_vector_type::iterator it1 = Pins.begin(); it1 != Pins.end(); ++it1) {
                    if ((*it1) == ot) {
                        Pins.erase(it1);
                        break;
                    }
                }
                DisablePgidIsSet = false;
                PS.Reset(pgid);
                MarkDriverCacheDirty();
            }
            return *this;
        }
        utl_PinML &operator -= (const utl_PinML &ot)    // exclusion
        {
            if (CheckReadOnlyGroup())
                utl_SVReportError(UTL_ERR_CHANGE_NOT_ALLOWED, "Attempt to modify enVision created pin group");
            else if (PS.HasAny(ot.PS))
            {
                // First use of blank PinML, give it a valid Pgid and set it to a read/write group
                if (Type == UNINITIALIZED_PINML)
                    UnsetReadOnly();

                if (Type == SINGLE_PIN)
                {
                    int tmpPgid = Pgid;
                    UnsetReadOnly();
                    SetEvPin(tmpPgid);
                }
                else if (Type == RW_PINGROUP)
                {
                    UnsetEvPin(ot.Pgid);
                }
                DisablePgidIsSet = true;
                for (pin_vector_type::iterator it1 = Pins.begin(); it1 != Pins.end(); ++it1)
                    if (ot.PS.IsSet((*it1).GetPgid()))
                        it1 = (Pins.erase(it1) - 1);
                DisablePgidIsSet = false;
                PS -= ot.PS;
                MarkDriverCacheDirty();
            }
            return *this;
        }
        utl_PinML &operator -= (const char *name)
        {
            if (CheckReadOnlyGroup())
                utl_SVReportError(UTL_ERR_CHANGE_NOT_ALLOWED, "Attempt to modify enVision created pin group");
            else
            {
                utl_PinML *rec = Parse(name);
                if (rec != NULL)
                    (*this) -= (*rec);
            }
            return *this;
        }
        utl_PinML &operator *= (const utl_PinMCast &ot)         // intersection
        {
            int pgid = ot.GetPgid();
            if (CheckReadOnlyGroup())
                utl_SVReportError(UTL_ERR_CHANGE_NOT_ALLOWED, "Attempt to modify enVision created pin group");
            else if (!ot.Valid())
                utl_SVReportError(UTL_ERR_INVALID_PIN, "Invalid pin");
            else
            {
                // First use of blank PinML, give it a valid Pgid and set it to a read/write group
                if (Type == UNINITIALIZED_PINML)
                    UnsetReadOnly();

                if (Type == SINGLE_PIN)
                {
                    int tmpPgid = Pgid;
                    UnsetReadOnly();
                    SetEvPin(tmpPgid);
                }
                else if (Type == RW_PINGROUP)
                {
                    IntersectEvPin(pgid);
                }
                bool keep = PS.IsSet(pgid);
                PS.Erase();
                Pins.clear();
                if (keep) {
                    Pins.push_back(utl_PinMCast(ot,this));
                    PS.Set(pgid);
                }
                MarkDriverCacheDirty();
            }
            return *this;
        }
        utl_PinML &operator *= (const utl_PinML &ot)    // intersection
        {
            if (CheckReadOnlyGroup())
                utl_SVReportError(UTL_ERR_CHANGE_NOT_ALLOWED, "Attempt to modify enVision created pin group");
            else if (PS.HasAny(ot.PS))
            {
                // First use of blank PinML, give it a valid Pgid and set it to a read/write group
                if (Type == UNINITIALIZED_PINML)
                    UnsetReadOnly();

                if (Type == SINGLE_PIN)
                {
                    int tmpPgid = Pgid;
                    UnsetReadOnly();
                    SetEvPin(tmpPgid);
                }
                else if (Type == RW_PINGROUP)
                {
                    IntersectEvPin(ot.Pgid);
                }
                DisablePgidIsSet = true;
                for (pin_vector_type::iterator it1 = Pins.begin(); it1 != Pins.end(); ++it1)
                    if (ot.PS.IsSet((*it1).GetPgid()) == false)
                        it1 = (Pins.erase(it1) - 1);
                DisablePgidIsSet = false;
                PS *= ot.PS;
                MarkDriverCacheDirty();
            }
            else
                Erase();
            return *this;
        }
        utl_PinML &operator *= (const char *name)
        {
            if (CheckReadOnlyGroup())
                utl_SVReportError(UTL_ERR_CHANGE_NOT_ALLOWED, "Attempt to modify enVision created pin group");
            else
            {
                utl_PinML *rec = Parse(name);
                if (rec != NULL)
                    (*this) *= (*rec);
            }
            return *this;
        }
                                        // Services

        int GetNumPins() const // Const version has no implication on usage.
        {
            return Pins.size();
        }
        pin_vector_type & GetPins()
        {
            CheckReadOnlyGroup();
            return Pins;
        }
        bool HasSameOrderAndPins(const utl_PinML &ot) const
        {
            CheckReadOnlyGroup();
            if (this == &ot)
                return true;
            if (PS == ot.PS)
                return Pins == ot.Pins;
            return false;
        }
        int Find(const utl_PinMCast &ot) const
        {
            CheckReadOnlyGroup();
            if (PS.IsSet(ot.GetPgid())) {
                int loc = 0;
                for (pin_vector_type::const_iterator it1 = Pins.begin(); it1 != Pins.end(); ++it1) {
                    if ((*it1) == ot)
                        return loc;
                    loc++;
                }
            }
            return -1;
        }
        void Erase(int index)
        {
            if (CheckReadOnlyGroup())
                utl_SVReportError(UTL_ERR_CHANGE_NOT_ALLOWED, "Attempt to modify enVision created pin group");
            else
            {
                if ((index >= 0) && (index < Pins.size())) {
                    int pgid = Pins[index].GetPgid();
                    if (pgid >= 0) {
                        if (Type == RW_PINGROUP)
                        {
                            UnsetEvPin(pgid);
                        }
                        DisablePgidIsSet = true;
                        Pins.erase(Pins.begin() + index);
                        DisablePgidIsSet = false;
                        PS.Reset(pgid);
                    }
                    MarkDriverCacheDirty();
                }
            }
        }
        void Erase(bool pins_only = false, bool IgnoreReadOnly = false)
        {
            if (!IgnoreReadOnly && CheckReadOnlyGroup())
                utl_SVReportError(UTL_ERR_CHANGE_NOT_ALLOWED, "Attempt to modify enVision created pin group");
            else
            {
                DeallocatePgid();
                if (pins_only == false) {
                    Name.clear();
                    Pgid = -1;
                    Type = UNINITIALIZED_PINML;
                }
                PS.Erase();
                Pins.clear();
                MarkDriverCacheDirty();
            }
        }
        void Stuff(const char *name, int pgid, int *pins, int npins);

        static utl_PinML *ObtainObj()
        {
            INT * ret = new utl_PinML();
            return ret;
        }

        static utl_PinML *ObtainObj(int * pins, int npins)
        {
            INT * ret = new utl_PinML(pins,npins);
            return ret;
        }
        static utl_PinML *ObtainObj(const utl_PinML &ot)
        {
            INT * ret = new utl_PinML(ot);
            return ret;
        }
        virtual void Reclaim()
        {
            ClearDriverCache();
            DeallocatePgid();
            Type = UNINITIALIZED_PINML;
            PS.Erase();
            pin_vector_type temp;
            Pins.swap(temp);
            Name.clear();
            Pgid = -1;
            delete this;
        }
        UTL::hdr_handle SmartCopy(utl_PinML *&ptr) {
            ptr = ObtainObj(*this);
            DecCopys();
            return ptr -> GetHandle(UTL::SV_PIN,UTL::SV_LIST_M);
        }
        virtual UTL::BasicVar *GetSlaveVar(UTL::SITE)
        {
            return NULL;
        }
        virtual const UTL::BasicVar *GetSlaveVar(UTL::SITE) const
        {
            return NULL;
        }
        virtual UTL::hdr_handle ForceCopy(utl_BasicVar *&ptr) {
            return SmartCopy((utl_PinML *&)ptr);
        }
        void NotifyRefsOfChange();
        void NotifyRefsOfDelete();
        static utl_PinML *Parse(const char *name);

        static utl_PinML *GetInternal(const UTL::PinML &ot)
        {
            utl_StdHdr & hd = reinterpret_cast<utl_StdHdr &>(const_cast<UTL::PinML&>(ot));
            if (hd.IsValid() && hd.RD.Type == UTL::SV_PIN && hd.RD.Cfg == UTL::SV_LIST_M)
                return static_cast<utl_PinML*>(hd.RD.GetPtr());
            return NULL;
        }
                                                // Driver support
        int CheckDriverCache(int property_manager_id, const UTL_DRIVER_LOOKUP &LU, const char *driver_name);

        const UTL_PIN2DRIVER_LIST &GetDriverList(int property_manager_id) const
        {
            if (DriverCache.valid())
                return DriverCache -> GetDriverList(property_manager_id);
            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "Access of pin group driver cache before check of cache");
			return utl_PinDriverCache::getEmptyP2DList();
        }
        const utl_IPinML &GetInternalPinML();

        void ClearDriverCache();

        void MarkDriverCacheDirty() const
        {
            if (DriverCache.valid())
                DriverCache -> MarkDirty();
            // SPR151929 - Invalidates iterators
            const_cast<utl_PinML*>(this)->NotifyRefsOfChange();
        }
        void UnsetReadOnly()
        {
            // This is used for some operators that use operator= as a shortcut for += in PinML.cpp
            if (Type != RW_PINGROUP || Pgid == -1)
            {
                Name.clear();
                Pgid = -1;
                Type = RW_PINGROUP;

                std::vector<int> pgids;
                pgids.reserve(Pins.size());
                pin_vector_type::iterator it = Pins.begin(), end = Pins.end();
                for(; it != end; ++it)
                {
                    pgids.push_back((*it).GetPgid());
                }
                AllocatePgid();
                SetEvPins(pgids.size(),pgids.data());
            }
        }
        bool IsReadOnlyGroup() const
        {
            return (this->Type == RO_PINGROUP);
        }
        bool IsSinglePin() const
        {
            return (this->Type == SINGLE_PIN);
        }
        int GetPgid() const
        {
            CheckReadOnlyGroup();
            return Pgid;
        }

        UTL::FloatM1D GetPathResistance() const
        {
            UTL::FloatM1D ret(Pins.size());
            pin_vector_type::const_iterator it = Pins.begin(), end = Pins.end();
            for(int idx = 0; it != end; ++it, ++idx)
                ret.SetValue(idx, (*it).GetPinM().GetPathResistance());
            return ret;
        }

        // Debug method - at the end of execution when all PinML's have gone away, this should return 0:
        static int GetAllocatedCount()
        {
            return AllocatedCount;
        }

        friend class utl_PinM;
        friend class utl_PinDriverCache;

    private:
        pin_vector_type Pins;              // std::list of pins
        utl_PinSet PS;                          // bitset representing Pgids
        int Pgid;                               // enVision pin group number
        std::string Name;                            // for named pin groups or pin group expressions
        std::list<utl_BasicRef *> Refs;
		LTXC::Cosmos::ManagedObjectPointer<utl_PinDriverCache> DriverCache;

        PINML_TYPE Type;

        bool DisablePgidIsSet;

        int GroupTransactionCount;

        static int AllocatedCount;

        // PRECONDITIONS:
        // Type == RW_PINGROUP && Pgid is valid
        void SetEvPins(int npins, int * pins);
        void SetEvPin(int pgid);
        void UnsetEvPin(int pgid);
        void IntersectEvPin(int pgid);

        // WARNING! This should only be used by utl_PinM operator=
        // It is designed to be a fast way to have PinM complain if the PinM it's being assigned
        // from is already in the PinML. This needs to be disabled during things like Erase,
        // operator-=, operator+=, etc.
        bool PgidIsSet(int pgid) const { return DisablePgidIsSet ? false : PS.IsSet(pgid); }
        void SetPgid(int pgid)
        {
            if (Type == RW_PINGROUP)
                SetEvPin(pgid);
            PS.Set(pgid);
        }
        void ResetPgid(int pgid)
        {
            if (Type == RW_PINGROUP)
                UnsetEvPin(pgid);
            PS.Reset(pgid);
        }

        bool AllocatePgid();

        bool DeallocatePgid();

        bool CheckReadOnlyGroup() const
        {
            if (Pgid < 0 || IsReadOnlyGroup())
                return ((utl_PinML *) this) -> CheckDirtyStatus(false); // lazy model resolve
            return false;
        }
        bool CheckDirtyStatus(bool clear = false);
};

// Outlined methods for utl_PinM that rely on utl_PinML
inline void utl_PinM::SetParentPinML(utl_PinML * ptr) { HD.RD.GetPtr() = dynamic_cast<utl_BasicVar*>(ptr); }
inline utl_PinML * utl_PinM::GetParentPinML() { return dynamic_cast<utl_PinML*>(HD.RD.GetPtr()); }

inline utl_PinM &utl_PinM::operator = (const utl_PinM &ot)
{
    int pgid = ot.HD.RD.GetPgid();
    utl_PinML * parent = GetParentPinML();
    if (parent && parent->CheckReadOnlyGroup())
        utl_SVReportError(UTL_ERR_CHANGE_NOT_ALLOWED, "Attempt to modify enVision created pin group");
    else if (parent && parent->PgidIsSet(pgid))
        utl_SVReportError(UTL_ERR_CHANGE_NOT_ALLOWED,"Attempt to assign to a PinM a pin already inside of the PinML");
    else
    {
        if (parent && pgid != HD.RD.GetPgid())
        {
            parent->CheckReadOnlyGroup();
            if (parent->IsReadOnlyGroup())
            {
                utl_SVReportError(UTL_ERR_CHANGE_NOT_ALLOWED, "Attempt to modify enVision created pin group");
                return *this;
            }
            parent->ResetPgid(HD.RD.GetPgid());
            parent->SetPgid(pgid);
            parent->MarkDriverCacheDirty();
        }
        HD.HD = ot.HD.HD;
        HD.RD.GetPtr() = parent;
    }
    return *this;
}
inline utl_PinM &utl_PinM::operator = (int pgid)
{
    utl_PinML * parent = GetParentPinML();
    if (parent && parent->CheckReadOnlyGroup())
        utl_SVReportError(UTL_ERR_CHANGE_NOT_ALLOWED, "Attempt to modify enVision created pin group");
    else if (parent && parent->PgidIsSet(pgid))
        utl_SVReportError(UTL_ERR_CHANGE_NOT_ALLOWED,"Attempt to assign to a PinM a pin already inside of the PinML");
    else
    {
        if (parent && pgid != HD.RD.GetPgid())
        {
            parent->CheckReadOnlyGroup();
            if (parent->IsReadOnlyGroup())
            {
                utl_SVReportError(UTL_ERR_CHANGE_NOT_ALLOWED, "Attempt to modify enVision created pin group");
                return *this;
            }
            parent->ResetPgid(HD.RD.GetPgid());
            parent->SetPgid(pgid);
            parent->MarkDriverCacheDirty();
        }
        HD.HD = utl_PinMDefault;
        HD.RD.SetPgid(pgid);
        HD.RD.GetPtr() = parent;
    }
    return *this;
}

// ***************************************************************************** 
// The UTL_CheckDriverPinCache function as needed will build the driver pin cached 
// for a specified pin group and specified PropertyManager ID using the driver lookup
// table passed in. The driver lookup table should be sorted by HWType (as per
// UTL_RESOURCE_MANAGER class) containing a physical driver pointer at it's HWType
// index for each physical driver supported by the PropertyManager. The reason this
// is needed is because the cache is built upon demand and the will need to be rebuilt
// upon incremental edits to the group. We don't want to eagarly rebuild the cache upon
// pin group change for performance reasons. The function will return the number of
// UTL_PIN2DRIVER_INFO structures created. If this returns zero then there was no data
// structure created at which a call to UTL_GetDriverList will fault.

int UTL_CheckDriverPinCache(const UTL::PinML &pins, int property_manager_id, const UTL_DRIVER_LOOKUP &LU, const char *driver_name);

// ***************************************************************************** 
// The UTL_GetDriverList function will return the cached std::list of driver / utl_IPinML
// pairs for the specified PropertyManager ID for the specified pin group. This function
// should always be preceeded by a call to UTL_CheckDriverPinCache and should only be
// called if that function returns a number greater than zero (which will represent
// the number of elements in the return std::list from this function).

const UTL_PIN2DRIVER_LIST &UTL_GetDriverList(const UTL::PinML &pins, int property_manager_id);

// ***************************************************************************** 
// The UTL_ComparePgid function will return true if the Pgids of the passed
// pins are valid and equal, false otherwise.

bool UTL_ComparePgid(const UTL::PinML &pins1, const UTL::PinML &pins2);

// ***************************************************************************** 
// This variation of the UTL_GetPinMLFromResources function will create a utl_IPinML
// variable based on a std::list of UTL_PinResDef structs which contain a specified
// resource along with the coordinates (site and pin index) that describe the 
// position of any accompanying user data. This service is intended to provide
// a mechanism where an internal software can map specified resource numbers
// onto a user specified SV data such as an M1D variable.

const utl_IPinML UTL_GetIPinMLFromResources(const UTL_PinResDef *resources, int num_res);

// ***************************************************************************** 
// Utility function used by ObjectAccess PinType type and PinML GetBasicTypes
// Takes enVision pin type from EVO_PinType->GetType() and returns the UTL
// equivalent enumerated PINTYPE_TYPE
UTL::PINTYPE_TYPE UTL_GetPintypeType(const ev_RTLS_pin_type type);

extern void utl_GetSharedPins(int Pgid, std::set<int> &SharedPins);

// ***************************************************************************** 
// The UTL_CTestDynamicPinValidationContext function enables / disables the dynamic pin
// validation for the Concurrent Test context.
// Call with isValidationContext == false, disables the dynamic validation.
void UTL_CTestDynamicPinValidationContext(const bool isValidationContext,
                                          const int CTestId=-1, const char *cTestName="", 
                                          const int sectionCount=0, const std::vector<const char *> &sectionNames=std::vector<const char*>());

// ***************************************************************************** 
// The UTL_CTestDynamicPinStartOfTestGroup function sets the TestGroup active in current
// section under the Concurrent Test context. The pins supplied are the initial
// setup pins, which are used by TestGroup and are validated against other sections.
// When not under Concurrent Test context, this function does no-action and returns true.
bool UTL_CTestDynamicPinStartOfTestGroup(const char *testGroupName, int pgid);

// ***************************************************************************** 
// The UTL_CTestDynamicPinEndOfTestGroup function marks the end of current TestGroup in current
// section under the Concurrent Test context.
// When not under Concurrent Test context, this function does no-action.
void UTL_CTestDynamicPinEndOfTestGroup();

// ***************************************************************************** 
// The UTL_CTestDynamicPinSetActiveSection function sets the active section under the
// Concurrent Test context.
// When not under Concurrent Test context, this function does no-action.
void UTL_CTestDynamicPinSetActiveSection(int activeSectionIndex);

// ***************************************************************************** 
// The UTL_CTestDynamicPinValidatePins function validates that pins passed are not
// used by other section of the Concurrent Test.  If no conflict found, adds to the
// std::list of pins for active section of Concurrent Test.
// If not under Concurrent Test context, it returns true.
bool UTL_CTestDynamicPinValidatePins(int pgid, std::string debugInfo, bool suppress_error);
bool UTL_CTestDynamicPinValidatePins(UTL::PinML pins, std::string debugInfo, bool suppress_error);

// ***************************************************************************** 
// The UTL_CTestDynamicPinIsPinInContext function validates that pins passed are 
// valid for active section of the Concurrent Test.
// If not under Concurrent Test context, it returns true.
bool UTL_CTestDynamicPinIsPinInContext(int pgid);

// ***************************************************************************** 
