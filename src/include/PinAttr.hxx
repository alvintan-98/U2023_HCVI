#ifndef PIN_ATTR_HXX
#define PIN_ATTR_HXX

#include <stdio.h>
#include <tr_typedefs.h>
#include <Multisite.hxx>
// #include <Pgid.hxx>

#if defined (TMS)

#include <VFlatArray.hxx>
#define FLAT_ARRAY VFlatArray
#include <dev/VirtArray.h>
#define POINTER_2D_ARRAY VirtVPtr2dArray
#include <SAPatCompile/BaseVirtObject.hxx>
#define BaseSharedObject BaseVirtObject

#else

#include <FlatArray.hxx>
#define FLAT_ARRAY FlatArray
#include <array_typedefs.hxx>
#include <shmptr_2d_array.hxx>
#define POINTER_2D_ARRAY EV_PinAttrSitesArray
#include <BaseSharedObject.hxx>

#endif

// Note: Compile with -DENABLE_USE_64_BIT if evTestChAttr class is to be compiled
//       for using 64-bit storage instead of 32-bit storage.
//       During the performance measurement, it was found that 32-bit storage operation
//       was faster as compared to 64-bit storage operation, hence 32-bit is used.
#if defined (ENABLE_USE_64_BIT)

#define STORAGE_TYPE			unsigned64
#define STORAGE_TYPE_HALF		unsigned32
#define STORAGE_TYPE_HALF_NIBBLES	(sizeof (STORAGE_TYPE_HALF) * 2)
#define STORAGE_TYPE_SHIFT_DIVISOR	6
#define STORAGE_TYPE_OFFSET_MASK	0x3F

#else /* of #if defined (ENABLE_USE_64_BIT) */

#define STORAGE_TYPE			unsigned32
#define STORAGE_TYPE_HALF		unsigned16
#define STORAGE_TYPE_HALF_NIBBLES	(sizeof (STORAGE_TYPE_HALF) * 2)
#define STORAGE_TYPE_SHIFT_DIVISOR	5
#define STORAGE_TYPE_OFFSET_MASK	0x1F

#endif /* of else part of #if defined (ENABLE_USE_64_BIT) */

// Note: enum evAttrFlags identifies the bit placement for the attribute
//       Each enum suppose to represent unique attribute for that TestCh
//       Keep the PEC board type consecutive, starting from evAttr_PECAttr_First to evAttr_PECAttr_Last
enum evAttrFlags {
    evAttr_PECFX       = 0,		// BIT_000
    evAttr_PECHV       = 1,		// BIT_001
    evAttr_PECHS       = 2,		// BIT_002
    evAttr_PECHD       = 3,		// BIT_003
    evAttr_MD32CH      = 4,		// BIT_004
    evAttr_SPARE1      = 5,		// BIT_005
    evAttr_LastFlag    = evAttr_SPARE1,
    evAttr_PECAttr_First = evAttr_PECFX,  // Should be the first PEC board type
    evAttr_PECAttr_Last  = evAttr_PECHD,  // Should be the last  PEC board type
    evAttr_InvalidFlag = evAttr_LastFlag + 1
};

// ---------------------------------------------------------------------------
// Class   : evTestChAttr
// Purpose : This class represents different attribute set for given Tester
//           Channel. There will one instance of this class per Tester Channel.
//           enum evAttrFlags defines the different BIT position for attributes.
// ---------------------------------------------------------------------------

class evTestChAttr {
public:
    evTestChAttr ();	// Default constructor with no evAttrFlags set
    evTestChAttr (evAttrFlags f1);
    evTestChAttr (evAttrFlags f1, evAttrFlags f2);
    evTestChAttr (evAttrFlags f1, evAttrFlags f2, evAttrFlags f3);
    evTestChAttr (evAttrFlags f1, evAttrFlags f2, evAttrFlags f3, evAttrFlags f4);
    evTestChAttr (const evTestChAttr &other);			// Copy constructor
    ~evTestChAttr ();						// Destructor
    evTestChAttr &operator= (const evTestChAttr &other);	// Assignment operator

    void AddTestChAttr (evAttrFlags f1);
    // void AddTestChAttr2 (evAttrFlags f1);
    void RemoveTestChAttr (evAttrFlags f1);
    // void RemoveTestChAttr2 (evAttrFlags f1);
    void Zap ();

    bool IsAttrFlagSet (evAttrFlags f1) const;
    // bool IsAttrFlagSet2 (evAttrFlags f1) const;
    bool IsAnyAttrFlagSet (const evTestChAttr &other) const;
    bool IsAllAttrFlagSet (const evTestChAttr &other) const;
    bool IsNoneAttrFlagSet (const evTestChAttr &other) const;
    bool HasMixedPECAttr () const;

    // Overloaded operators for adding/removing individual flags
    evTestChAttr &operator|= (evAttrFlags f1);		// AddTestChAttr (f1)
    evTestChAttr &operator&= (evAttrFlags f1);		// Clears all Attr except f1 (f1 left unchanged)
    evTestChAttr &operator+= (evAttrFlags f1);		// AddTestChAttr (f1)
    evTestChAttr &operator-= (evAttrFlags f1);		// RemoveTestChAttr (f1)

    // Overloaded operators for adding/removing flags based on 'other' evTestChAttr object
    evTestChAttr &operator|= (const evTestChAttr &other);	// Logical OR  of Attr in current object with other object
    evTestChAttr &operator&= (const evTestChAttr &other);	// Logical AND of Attr in current object with other object
    evTestChAttr &operator+= (const evTestChAttr &other);	// Logical OR  of Attr in current object with other object
    evTestChAttr &operator-= (const evTestChAttr &other);	// Clears all Attr of other object from current object

    // Comparison operator
    bool operator== (const evTestChAttr &other) const;
    bool operator!= (const evTestChAttr &other) const;


    void DebugDump (FILE *file = stderr, int indent = 0) const;

    static const evTestChAttr InvalidTestChAttr;

private:
    STORAGE_TYPE DataStorage [(evAttr_LastFlag / (sizeof (STORAGE_TYPE) * 8)) + 1];
};

const int NumEntriesInTestChAttr = (evAttr_LastFlag / (sizeof (STORAGE_TYPE) * 8)) + 1;
extern evTestChAttr *GetAttrForTesterCh (int channel);	// Defined in $ms/rtus/STSupport.cxx

// ---------------------------------------------------------------------------
// Class   : evTestChAttrArray
// Purpose : Defines the array of evTestChAttr. Its derived from flat array,
//           which is used to store evTestChAttr instances.
// ---------------------------------------------------------------------------

class evTestChAttrArray : public FLAT_ARRAY
{
public:
    evTestChAttrArray (int step = 128, int start = 128);
    ~evTestChAttrArray ();
    evTestChAttr *operator[] (int index);
    evTestChAttr *operator[] (int index) const;
    evTestChAttr *GetArray () const;
    void DebugDump (FILE *file = stderr, int indent = 0) const;
private:
};

// Note: enum evTestChAttrFilterMode identifies the filter matching criteria.

enum evTestChAttrFilterMode {
    evAttrFilterInvalid,	// always returns TR_NULL_PIN
    evAttrFilterMatchesAny,	// returns pins if it          matches any one of new filter attributes (     OR)
    evAttrFilterMatchesAll,	// returns pins if it          matches     all of new filter attributes (    AND)
    evAttrFilterMatchesNone	// retruns pins if it does not matches any one of new filter attributes (NOT AND)
};

#ifndef VIRTARRAY_HXX
#include <dev/VirtArray.h>
#endif
#ifndef VFLATARRAY_HXX
#include <VFlatArray.hxx>
#endif

// ---------------------------------------------------------------------------
// Class   : evTestChAttrFilter
// Purpose : Class to define the filter for pin iteration. Pin iterator would
//           return tester channel based on current filter setting.
// ---------------------------------------------------------------------------

class evTestChAttrFilter {
public:

    evTestChAttrFilter (evAttrFlags f1, evTestChAttrFilterMode TestChAttrFilterMode = evAttrFilterMatchesAll);
    evTestChAttrFilter (evAttrFlags f1, evTestChAttrFilterMode TestChAttrFilterMode1, evAttrFlags f2, evTestChAttrFilterMode TestChAttrFilterMode2 = evAttrFilterMatchesAll);
    evTestChAttrFilter (evAttrFlags f1, evAttrFlags f2, evTestChAttrFilterMode TestChAttrFilterMode = evAttrFilterMatchesAll);
    evTestChAttrFilter (evAttrFlags f1, evAttrFlags f2, evAttrFlags f3, evTestChAttrFilterMode TestChAttrFilterMode = evAttrFilterMatchesAll);
    evTestChAttrFilter (evAttrFlags f1, evAttrFlags f2, evAttrFlags f3, evAttrFlags f4, evTestChAttrFilterMode TestChAttrFilterMode = evAttrFilterMatchesAll);
    evTestChAttrFilter (evTestChAttr &TestChAttr, evTestChAttrFilterMode TestChAttrFilterMode = evAttrFilterMatchesAll);
    evTestChAttrFilter (evTestChAttr &TestChAttr1, evTestChAttrFilterMode TestChAttrFilterMode1, evTestChAttr &TestChAttr2, evTestChAttrFilterMode TestChAttrFilterMode2 = evAttrFilterMatchesAll);
    evTestChAttrFilter (evTestChAttr *TestChAttrPtr, evTestChAttrFilterMode TestChAttrFilterMode = evAttrFilterMatchesAll);
    ~evTestChAttrFilter ();

    static int CheckFilterAttr (int channel);
    static bool IsFilterAttrSet ();
    static bool ForceSetTestChAttrFilter (evTestChAttr &TestChAttr, evTestChAttrFilterMode TestChAttrFilterMode = evAttrFilterMatchesAll);
    static bool ForceSetTestChAttrFilter (evTestChAttr &TestChAttr1, evTestChAttrFilterMode TestChAttrFilterMode1, evTestChAttr &TestChAttr2, evTestChAttrFilterMode TestChAttrFilterMode2);
    static bool ForceResetTestChAttrFilter (evTestChAttr &TestChAttr, evTestChAttrFilterMode TestChAttrFilterMode = evAttrFilterMatchesAll);
    static bool ForceResetTestChAttrFilter (evTestChAttr &TestChAttr1, evTestChAttrFilterMode TestChAttrFilterMode1, evTestChAttr &TestChAttr2, evTestChAttrFilterMode TestChAttrFilterMode2);

private:

    static int        StackIndex;
    static VFlatArray TestChAttrFilterStack;
    static VIntArray  TestChAttrModeStack;
};

// ---------------------------------------------------------------------------
// Class   : EV_PinAttrSites
// Purpose : This class defines the unique pin attributes for given site(s).
//           There would be multiple instance of this class, if attributes
//           are different across site(s).
// ---------------------------------------------------------------------------

class EV_PinAttrSites : public BaseSharedObject {
public:
    EV_PinAttrSites ();			// Default constructor
    EV_PinAttrSites (const evTestChAttr &attr, ev_SiteNumber site);
    ~EV_PinAttrSites ();		// Destructor

    void AddSites (ev_SiteNumber site);

    const evTestChAttr &GetPinAttribute () const;
    const ev_SiteInfo &GetSites () const;
    void DebugDump (FILE *file = stderr, int indent = 0) const;

private:
    evTestChAttr PinAttribute;		// Common evAttrFlags across Sites
    ev_SiteInfo Sites;			// Sites for which PinAttribute is same

    EV_PinAttrSites (const EV_PinAttrSites &other);		// Copy constructor (not implemented)
    EV_PinAttrSites &operator= (const EV_PinAttrSites &other);	// Assignement operator (not implemented)
};

// ---------------------------------------------------------------------------
// Class   : EV_PinAttr2dArray
// Purpose : Class to manage the evTestChAttr per site for given Pin/PinGroup.
//           It would create instances of EV_PinAttrSites for each unique evTestChAttr.
// ---------------------------------------------------------------------------

class EV_PinAttr2dArray {
private:
    POINTER_2D_ARRAY TestChAttr_2d_array;

    EV_PinAttr2dArray (const EV_PinAttr2dArray &other);			// Copy constructor (not implemented)
    EV_PinAttr2dArray &operator= (const EV_PinAttr2dArray &other);	// Assignment operator (not implemented)

public:
    EV_PinAttr2dArray (int step = 128, int start = 0);
    ~EV_PinAttr2dArray ();

    // returns composite evTestChAttr of given PgidIndex for sites defined in site_info
    evTestChAttr GetPinAttr (int PgidIndex, const ev_SiteInfo &site_info);
    // returns evTestChAttr of given PgidIndex for given site (valid for 1 <= site <= ev_MaxSite)
    evTestChAttr GetPinAttr (int PgidIndex, ev_SiteNumber site);
    // returns true, if given PgidIndex has mixed PEC attributes for given site_info
    bool HasMixedPECAttr (int PgidIndex, const ev_SiteInfo &site_info);
    // returns true, if given PgidIndex has mixed PEC attributes for given site  (valid for 1 <= site <= ev_MaxSite)
    bool HasMixedPECAttr (int PgidIndex, ev_SiteNumber site);
    // returns true, if given PgidIndex has flag attributes for given site_info
    bool HasPinAttr (int PgidIndex, evAttrFlags flag, const ev_SiteInfo &site_info);
    // returns true, if given PgidIndex has flag attributes for given site (valid for 1 <= site <= ev_MaxSite)
    bool HasPinAttr (int PgidIndex, evAttrFlags flag, ev_SiteNumber site);

    // Add the evTestChAttr of given PgidIndex, Site
    void AddPinAttr (int PgidIndex, const evTestChAttr &pin_attr, ev_SiteNumber site);
    // Reset all the evTestChAttr of given PgidIndex
    void Zap (int PgidIndex);
    // Reset all evTestChAttr for all PgidIndex(s)
    void Zap ();

    void DebugDump (FILE *file = stderr, int indent = 0, int PgidOffset = 0) const;
};

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

#endif
