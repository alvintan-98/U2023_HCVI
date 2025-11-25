#ifndef PIN_GROUP_ID_HXX
#define PIN_GROUP_ID_HXX
/*******************************************************************************
      
	Copyright:	(C) Trillium a division of LTX 1991. All rights reserved
	Filename:	Pgid.hxx
	Purpose:	External interface to PinGroupData.hxx. Please use this
			class instead of EV_PinGroupData.
        10/25/99   JT   Add GetFullName() in EV_Pgid to return the full name of
                        pin (ie. with .ConnectioName if exists).  Modify
                        GetName() to return just the pin name.
        10/27/99   JT   Add GetDigitalConnection() and GetDigitalConnectionPgid
*******************************************************************************/
    
#if !TPA
#include <PinGroupData.hxx>

// DLS, LTXun07844: I moved this and the casting constructor into this
// ifdef because of compile time problems occuring in TMS_SIM files
// (TMS_SIM also defines TPA). The evc_Pgid class makse reference to the
// new ev_ShmDebugInfo class (see Shmptr.hxx) and that is not available in
// in the TPA/TMS phases.
#include <evc_Pgid.hxx>	// Needed for the casting constructor

#else
#define PGID_TO_INDEX(a) ((a) - EV_GROUP_START)
#define INDEX_TO_PGID(a) ((a) + EV_GROUP_START)
#define IS_PGID(a) (((a) >= EV_GROUP_START) && ((a) < EV_GROUP_END))
#define IS_PIN(a) (((a) >= 0) && ((a) < EV_MAX_POSSIBLE_PINS))
#endif

#include <stage_dependencies.h>
#include <tr_typedefs.h>
#include <Multisite.hxx>

#if !TPA
class EVO_Pin;
class EVO_PinType;
class EV_Pgid;

#define MAX_PIN_STRING_LEN 16384
#endif
class evPin;

#define DEPRECATED_PGID 1
			// If DEPRECATED_PGID not equal to zero, certain
			// parts of the interface below will be compiled out
			// because they break the Pgid encapsulation.

class EV_Pgid		// This is a wrapper around various concepts of pins in
			// envision. Its value (the pin_group_index) represents
			// either a user pin, or a group of user pins.
			//
			// A user pin is an identifier given to the user by
			// envision to represent a pin. This identifier is used
			// to index into a tester channel map which resides on
			// the tpa.
			//
			// A tester channel represents a specific tester
			// resource to which the users device is attached.
			//
			// A pin group (group of user pins) is a set of user
			// pins.
{
  public:
    EV_Pgid ();
    EV_Pgid (int id);
    EV_Pgid (unsigned int);
    EV_Pgid (const EV_Pgid  &p_id);
    EV_Pgid (const evPin  &pin);
#if !TPA
    EV_Pgid (const evc_Pgid  &p_id);
			// Convert a customer pgid to an internal pgid
    EV_Pgid (EVO_PinGroupExpr *expr);
    void Allocate();
    void Deallocate();
#endif
    
    boolean IsPin() const;
    // Is this a single pin, either a user pin or a tester
    // channel.
    boolean IsTCh() const;
    // returns whether or not this represents a tester channel
    boolean IsGroup() const;
			// Is this a group of pins.
    boolean Valid() const;

#if DEPRECATED_PGID
#if !TPA
    void Zap();		// This operation zaps pin_group_index to NIL. Note that
			// this is the identical operation to Deallocate() now
			// that PinGroupData objects contain usage counts. It is
			// therefore deprecated.
#endif
			// Various Casting operators
			// These are deprecated because they should never be
			// necessary. Once the expression processor is modified
			// to use EV_Pgids instead of ints, floats, and doubles,
			// then these are redundant.
    
    operator double() const;
    operator float() const;
    operator int() const;
#endif
    
    int GetGroupIndex() const;

#if !TPA
			// The following are set operations
    boolean operator==(const EV_Pgid &pgid) const;
			// Set equality (order is important)
    boolean operator!=(const EV_Pgid &pgid) const;
			// Set inequality
    boolean operator>(const EV_Pgid &pgid) const;
    boolean operator<(const EV_Pgid &pgid) const;
			// subset proper
    boolean operator>=(const EV_Pgid &pgid) const;
    boolean operator<=(const EV_Pgid &pgid) const;
			// subset improper

    EV_Pgid operator+(const EV_Pgid& id) const;
			// Union of this and id returned
    EV_Pgid operator-(const EV_Pgid& id) const;
			// Difference of this and id returned
    EV_Pgid operator*(const EV_Pgid& id) const;
			// Intersection of this and id returned
    const EV_Pgid& operator+=(const EV_Pgid& id);
			// Union of this and id put back into this
    const EV_Pgid& operator-=(const EV_Pgid& id);
			// difference of this and id put back into this. 
    const EV_Pgid& operator*=(const EV_Pgid& id);
			// intersection of this and id put back into this.
    
   EV_PinGroupData *GetData() const;
#endif
    
    EV_Pgid &operator= (const EV_Pgid &id);
			// Does a shallow copy, copying only the
			// pin_group_index, and incrementing the PinGroupData
			// usage count

#if !TPA
    EV_Pgid Copy(const EV_Pgid &from_id) const;
			// Deep copy, copying the contents of the group
			// indicated by from_id to a PinGroupData referenced
			// here. 
    EV_Pgid Union(const EV_Pgid& id1, const EV_Pgid& id2) const;
    EV_Pgid Difference(const EV_Pgid& id1, const EV_Pgid& id2) const;
    EV_Pgid Intersection(const EV_Pgid& id1, const EV_Pgid& id2) const;
    EV_Pgid UnionEquals(const EV_Pgid& union_id) const;
    EV_Pgid MergePinList(int num_pins, int *pin_list) const;
    EV_Pgid IntersectEquals(const EV_Pgid& id) const;
    EV_Pgid DifferenceEquals(const EV_Pgid& id) const;
			// the above three functions work like the += operator,
			// i.e. ev_PG_UnionEquals(int result_id, union_id) is
			// equivalent to result_id = result_id union
			// union_id. The result will be this pgid, unless there
			// is an error, and then it will be the NIL pgid.

    boolean CompatibleOrder (const EV_Pgid &other) const;
			// Since our pin groups act like sets except that order
			// is important, this checks to see if the order between
			// two groups is compatible.

    boolean PinGroupsIdentical(const EV_Pgid& other) const;
                        // Returns TRUE if the contents of the PinGroups for each of 
                        // the pgids is identical (same pins, same order)

    boolean HasIntersection(const EV_Pgid& id) const;
                        // Returns TRUE if the there is any common pins between
                        // the pgids.

    int ElementOf(int element) const;
			// Shorter faster version of the subset operation, for
			// when element is known to be a pin.
    int NumPins() const;
    static int NumGroups();
    int GetPin(int which) const;
			// if `which` is out of range of the number of pins in the
			// particular pin group specified, a NIL is returned.
    EV_Pgid GetPgid(int which) const;
			// Identical to GetPin, except has a different return type.
    int Clear() const;
    const char *GetFullName() const; //return pin name with connection name
    const char *GetName() const;
    const char *GetAdjacentPinName(ev_SiteNumber site=1) const;
                        // returns the pin name of the adjacent tester channel

    const char* GetDigitalConnectionName() const;
                         // return pgid or full name of the pin that has only
                         // digital pin as its connection
    const char *GetTCStr(ev_SiteNumber site = 1) const;
			// for now these only works on Pins, not PinGroups. Note
			// that an ActiveLoadboard must be defined on EV_CURTP,
			// and the pins number must be a valid index onto that
			// loadboard, otherwise NIL is returned. Eventually, the
			// default argument here needs to be removed.
    static EV_Pgid NameToPin( const char *name);
			// this takes in a name for a pin in the Loadboard
			// structure.  The loadboard is then searched until a
			// strcmp succeeds between a pinname, and name. The
			// index in the loadboard is then returned.  The current
			// loadboard is used.
    static const char *PgidToName (const EV_Pgid &pgid);
			// this takes in a pgid and builds up name for it using
			// user defined PinGroup names. The current loadboard
			// is used.
    std::vector<int> GetPinVector() const;
                        // Returns a vector of the pin pgids in the pin group. If
                        // the pgid is a pin id, it will return a vector of a single
                        // pin.
#if DEPRECATED_PGID
    int *GetPinList(int &size) const;
			// Returns a pointer to a list of pins (a single
			// pin in the case of a pin id), and outputs the
			// size of the list (should always be greater than
			// zero).
			//
			// Note that this is a dangerous operation
			// because it breaks the encapsulation. Use the evPinIterator 
			// class (evIterator.hxx) for the 
			// explicit purpose of iterating over groups without
			// breaking the encapsulation. This interface is
			// deprecated and will eventually be removed.
    void TCToPgid(int tc, ev_SiteNumber site = 1);
			// This sets the internal pgid number to be one that
			// maps to the given tester channel.
			//
			// Note that this is not needed since the pin map has
			// been extended to include a section devoted to tester
			// channels. 
#endif
    EV_Pgid Largest() const;
			// returns the largest pin in the pin group, the pin
			// itself if IsPin() 

    EVO_Pin* GetEVO_Pin() const;
    EVO_PinType* GetEVO_PinType() const;
    ev_RTLS_pin_type GetPinType() const;
    const char *GetExprString() const;
    const char *GetExprString(int32 max_chars, boolean force_max_chars = FALSE) const;
    const char *GetCachedExprString(char* buf, int32 max_chars) const;
            // GetCachedExprString - Gets a pin name, pin group or pin expr
            // string. Either gets the cached pin name, cached pin-group name,
            // the original unparsed pin expression string or calls
            // FormatCachedExprString to build an pin expression string
            // Writes no more than max_chars characters (including terminating
            // NUL) to the external buffer buf. Returns buf; never returns NULL.
            // Returns empty string ("") or some data followed by elipsis (...)
            // if max_chars is too small. If no valid data, returns "< No Name >"
            // or the empty string ("") if max_chars is too small.
            // Safe for Dlog. Assertions: buf != NULL and max_chars > 0
            // Note: Unlike GetExprString this function is consistant in its use
            // of max_chars.
    const char *FormatExprString(int32 max_chars) const;
    const char *FormatCachedExprString(char* buf, int32 max_chars) const;
            // FormatCachedExprString - Gets a pin name, pin group or pin expr
            // string from cached storage. Builds pin group epressions from the
            // effective pgid list using cached names. Uses the cached pin name
            // data as used by EV_DlogProgInfo::GetCachedPinName(int).
            // Writes no more than max_chars characters (including terminating
            // NUL) to the external buffer buf. Returns buf; never returns NULL.
            // Returns empty string ("") or some data followed by elipsis (...)
            // if max_chars is too small. If no valid data, returns "< No Name >"
            // or the empty string ("") if max_chars is too small.
            // Safe for Dlog. Assertions: buf != NULL and max_chars > 0
            // Note: Unlike FormatExprString this function is consistant in its
            // use of max_chars.
    void DebugDump(FILE *file = stderr, int indent = 0) const;


#endif
    int GetTCResource (ev_SiteNumber site = 1) const;		//	returns a resource number (does what GetTCNum() formerly did)
    int GetTCInstance (ev_SiteNumber site = 1) const;		//	returns a instance useful for the cal file or channel number 
    int GetTCNum      (ev_SiteNumber site = 1) const;		//	returns a instance useful for the cal file or channel number (GetTCInstance alias)
			// This sets the internal pgid number to be one that
			// maps to the given TCResource

    static const EV_Pgid NIL;
			// Represents an empty Pgid.
  private:
    int pin_group_index;

#if !TPA
    friend class EV_PgidU;
			// see below
#endif
}; // class EV_Pgid

#if !TPA
struct EV_PgidU		// This class is provided so that Pgid's can be put
			// inside of unions. Note that only Set and Get
			// operations are available. For anything to be done
			// with one of these, it must first be converted to an
			// EV_Pgid. 
{
  public:
    void Init();
    void Set(const EV_Pgid& pgid);
    EV_Pgid Get() const;
			// implementation inline below
  private:
    int id;
};

class EV_PgidArray
  : public IntArray
{
  private:
    EV_PgidArray(const EV_PgidArray&);
  
  public:
    EV_PgidArray(const ev_ShmDebugInfo &debugInfo, int step_size = 1, int start_size = 0);
    EV_PgidArray(const EV_PgidArray&, const ev_ShmDebugInfo &debugInfo);
    ~EV_PgidArray();
    EV_Pgid &operator[](int i);
    EV_Pgid &operator[](int i) const;
    EV_Pgid *GetArray() const;
			// This breaks the encapsulation. Can it return a const
			// EV_Pgid* instead?
    
			// All of the above implemented as inlines below
};
#endif


#if DEPRECATED_PGID
extern EV_Pgid EV_NullPgid;
			// Same functionality as EV_Pgid::NIL (see
			// above). Provided for backward compatibility
#endif

// EV_Pgid inlines
inline EV_Pgid::
EV_Pgid ()
      : pin_group_index(NIL.pin_group_index)
{
}

#if !TPA
inline EV_PinGroupData *EV_Pgid::
GetData() const
{
    return ev_PG_Get_Group_Data(pin_group_index);
}
#endif

inline EV_Pgid::
EV_Pgid (int id)
  : pin_group_index(id)
{
}

inline EV_Pgid::
EV_Pgid (unsigned int id)
  : pin_group_index(id)
{
}

inline EV_Pgid::
EV_Pgid (const EV_Pgid  &p_id)
  : pin_group_index(p_id.pin_group_index)
{
}

#if !TPA
inline EV_Pgid::
EV_Pgid (const evc_Pgid  &p_id)
  : pin_group_index((int)p_id)
{
}

inline EV_Pgid::
EV_Pgid (EVO_PinGroupExpr *expr)
  : pin_group_index(ev_PG_Allocate(BASE_SHMINFO, expr))
{
			// Don't need to do the increment here because it's
			// handled in ev_PG_Allocate().
}

inline void EV_Pgid::
Allocate()
{
    pin_group_index = ev_PG_Allocate(BASE_SHMINFO);
}
#endif

inline boolean EV_Pgid::
IsPin() const
{
    return boolean(IS_PIN(pin_group_index));
}

inline boolean EV_Pgid::
IsTCh() const
{
    return boolean((pin_group_index >= EV_MAX_POSSIBLE_PINS)
                   && (pin_group_index < (EV_MAX_POSSIBLE_PINS
                                          + EV_MAX_POSSIBLE_TESTER_PINS)));
}

inline boolean EV_Pgid::
IsGroup() const
{
    return boolean(IS_PGID(pin_group_index));
}

inline boolean EV_Pgid::
Valid() const
{
    return boolean(IsPin() || IsGroup());
}


inline EV_Pgid::
operator double() const
{
    return double(pin_group_index);
}

inline EV_Pgid::
operator float() const
{
    return float(pin_group_index);
}

inline EV_Pgid::
operator int() const
{
    return pin_group_index;
}

inline int EV_Pgid::
GetGroupIndex() const
{
    return pin_group_index;
}

inline EV_Pgid &EV_Pgid::
operator= (const EV_Pgid &id)
{
    if ((this != &id)
	&& (pin_group_index != id.pin_group_index))
			// This and id refer to different groups, so need to do
			// the work.
    {
	pin_group_index	      = id;
    }
    return *this;
}

#if !TPA
inline void EV_Pgid::
Deallocate()
{
    *this = NIL;	// The operator= will perform the ev_PG_Deallocate if
			// necessary, and deal with the usage counts.
}

#if DEPRECATED_PGID
inline void EV_Pgid::
Zap()
{
    Deallocate();	// This works as a Deallocate() now because we keep
			// usage counts to know when a PinGroup data is no
			// longer referenced.
}
#endif

inline boolean EV_Pgid::
operator==(const EV_Pgid &pgid)	const
{
    return boolean(ev_PG_Equality(pin_group_index, pgid) != 0);
}

inline boolean EV_Pgid::
operator!=(const EV_Pgid &pgid) const
{
    return boolean(ev_PG_Equality(pin_group_index, pgid) == 0);
}

inline boolean EV_Pgid::
operator>(const EV_Pgid &pgid) const
{
    return boolean(ev_PG_Subset_Proper(pin_group_index, pgid) != 0);
}

inline boolean EV_Pgid::
operator>=(const EV_Pgid &pgid) const
{
    return boolean(ev_PG_Subset_Improper(pin_group_index, pgid) != 0);
}

inline boolean EV_Pgid::
operator<(const EV_Pgid &pgid) const
{
    return boolean(ev_PG_Subset_Proper(pgid, pin_group_index) != 0);
}

inline boolean EV_Pgid::
operator<=(const EV_Pgid &pgid) const
{
    return boolean(ev_PG_Subset_Improper(pgid, pin_group_index) != 0);
}

inline EV_Pgid EV_Pgid::
operator+(const EV_Pgid& pgid) const
{
    EV_Pgid rval;
    (void)ev_PG_Union(rval.pin_group_index,
		      pin_group_index,
		      pgid.pin_group_index);
    return rval;
}

inline EV_Pgid EV_Pgid::
operator-(const EV_Pgid& pgid) const
{
    EV_Pgid rval;
    (void)ev_PG_Difference(rval.pin_group_index,
			   pin_group_index,
			   pgid.pin_group_index);
    return rval;
}

inline EV_Pgid EV_Pgid::
operator*(const EV_Pgid& pgid) const
{
    EV_Pgid rval;
    rval.Allocate();
    (void)ev_PG_Intersection(rval.pin_group_index,
			     pin_group_index,
			     pgid.pin_group_index);
    return rval;
}

inline const EV_Pgid& EV_Pgid::
operator+=(const EV_Pgid& id)
{
    (void)ev_PG_Union_Equals(pin_group_index, id.pin_group_index);
    return *this;
}

inline const EV_Pgid& EV_Pgid::
operator-=(const EV_Pgid& id)
{
    (void)ev_PG_Difference_Equals(pin_group_index, id.pin_group_index);
    return *this;
}

inline const EV_Pgid& EV_Pgid::
operator*=(const EV_Pgid& id)
{
    (void)ev_PG_Intersect_Equals(pin_group_index, id.pin_group_index);
    return *this;
}

inline EV_Pgid EV_Pgid::
Copy(const EV_Pgid& from_id) const
{
    return ev_PG_Copy(from_id, pin_group_index);
}

inline EV_Pgid EV_Pgid::
Union(const EV_Pgid& id1, const EV_Pgid& id2) const
{
    return ev_PG_Union(pin_group_index, id1, id2);
}

inline EV_Pgid EV_Pgid::
Difference(const EV_Pgid& id1, const EV_Pgid& id2) const
{
    return ev_PG_Difference(pin_group_index, id1, id2);
}

inline EV_Pgid EV_Pgid::
Intersection(const EV_Pgid& id1, const EV_Pgid& id2) const
{
    return ev_PG_Intersection(pin_group_index, id1, id2);
}

inline boolean EV_Pgid::
HasIntersection(const EV_Pgid& id) const
{
    return ev_PG_HasIntersection(pin_group_index, id);
}

inline EV_Pgid EV_Pgid::
UnionEquals(const EV_Pgid& union_id) const
{
    return ev_PG_Union_Equals(pin_group_index, union_id);
}

inline EV_Pgid EV_Pgid::
MergePinList(int num_pins, int *pin_list) const
{
    return ev_PG_Merge_Pin_List(pin_group_index, num_pins, pin_list);
}

inline EV_Pgid EV_Pgid::
IntersectEquals(const EV_Pgid& id) const
{
    return ev_PG_Intersect_Equals(pin_group_index, id);
}

inline EV_Pgid EV_Pgid::
DifferenceEquals(const EV_Pgid& id) const
{
    return ev_PG_Difference_Equals(pin_group_index, id);
}

inline boolean EV_Pgid::
CompatibleOrder (const EV_Pgid& other) const
{
    return ev_PG_Compatible_Order(pin_group_index, other.pin_group_index);
}

inline boolean  EV_Pgid::
PinGroupsIdentical(const EV_Pgid& other) const
{
  return (boolean) ev_PG_PinGroupsIdentical(pin_group_index, 
					    other.pin_group_index);
}

inline int EV_Pgid::
ElementOf(int element) const
{
    return ev_PG_Element_Of(pin_group_index, element);
}

inline int EV_Pgid::
NumPins() const
{
    return ev_PG_Number_Of_Pins(pin_group_index);
}

inline int EV_Pgid::
NumGroups()
{
    return ev_PG_Number_Of_Groups();
}

inline int EV_Pgid::
GetPin(int which) const
{
    return ev_PG_Get_Pin(pin_group_index, which);
}

inline EV_Pgid EV_Pgid::
GetPgid(int which) const
{
    return ev_PG_Get_Pin(pin_group_index, which);
}

inline int EV_Pgid::
Clear() const
{
    return ev_PG_Clear(pin_group_index);
}

inline const char *EV_Pgid::
GetName() const
{
    if (IsPin())
	return ev_PG_GetPinName(pin_group_index);
    else if (IsGroup())
	return ev_PG_GetPinGroupName(pin_group_index);
    else
        return NULL;
}

inline const char *EV_Pgid::
GetFullName() const
{
    if (IsPin())
	return ev_PG_GetPinFullName(pin_group_index);
    else
	return NULL;
}

inline const char *EV_Pgid::
GetTCStr(ev_SiteNumber sitNumber) const
{
    if ((IsPin()) || (IsTCh()))
	return ev_PG_GetTCStr(pin_group_index, sitNumber );  /* gave eye "Site" to the blind 3-31-95 VG */
    else
	return NULL;
}

inline EV_Pgid EV_Pgid::
NameToPin( const char *name)
{
    return ev_PG_PinName_To_Pin(name);
}

inline const char *EV_Pgid::
PgidToName (const EV_Pgid &pgid)
{
    return (ev_PG_BuildMatchingGroupName ((int) pgid));
}

inline int *EV_Pgid::
GetPinList(int &size) const
{
    return ev_PG_Get_Pin_List(pin_group_index,size);
}

inline EV_Pgid EV_Pgid::
Largest() const
{
    return ev_PG_GetLargestPin(pin_group_index);
}

// EV_PgidArray inlines

inline EV_PgidArray::
EV_PgidArray(const EV_PgidArray& array, const ev_ShmDebugInfo &debugInfo)
  : IntArray(array, debugInfo)
{
}

inline EV_PgidArray::
~EV_PgidArray()
{
}

inline EV_Pgid& EV_PgidArray::
operator[](int i)const
{
    return *(EV_Pgid*)&IntArray::operator[](i);
}

inline EV_Pgid& EV_PgidArray::
operator[](int i)
{
    return *(EV_Pgid*)&IntArray::operator[](i);
}

inline EV_Pgid* EV_PgidArray::
GetArray() const
{
    return (EV_Pgid*)IntArray::GetArray();
}

// EV_PgidU inlines
inline void EV_PgidU::
Init()
{
    id = EV_Pgid::NIL.pin_group_index;
}

inline void EV_PgidU::
Set(const EV_Pgid& pgid)
{
    id = pgid.pin_group_index;
}

#endif

inline EV_Pgid
TCH(unsigned int tc)
{
    return tc + EV_MAX_POSSIBLE_PINS;
}

#if TPA
#include <evPin.hxx>
inline EV_Pgid::
EV_Pgid (const evPin &pin)
  : pin_group_index(pin.Get())
{
}
#endif

#endif



 
