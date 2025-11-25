#if !defined(PGDATA_HXX)
#define PGDATA_HXX
    
//      
//	Copyright:	(C) Trillium a division of LTX 1989. All rights reserved
//      
//	Filename:	PinGroupData.hxx
//
//      History:
//        11-28-95  vas  Added SetTPAs() and SetTPAsPerSite()
//         7-31-97  MWS  Remove `#ifdef S_TPA #else' code.
//                       Remove unneeded S_TPA #defines.
//        10-25-99   JT  Add ev_PG_GetPinFullName() to return the full name of
//                       pin with .ConnectionName and modify ev_PG_GetPinName()
//                       to return just the name of the pin (with no connection
//                       name).

//        10-27-99   JT  Add ev_PG_GetDigitalConnection() and
//                       ev_PG_GetDigitalConnectionPgid()

//	  07-27-05  Alexei G. Expanded pin group bit array size to 16 bit to support 
//                            tester channels 

#include <BaseSharedObject.hxx>
#include <tr_typedefs.h>
#include <Multisite.hxx>
#include <Multi_Int32.hxx>

#define LUT_SIZE 256

#define PGID_TO_INDEX(a) ((a) - EV_GROUP_START)
#define INDEX_TO_PGID(a) ((a) + EV_GROUP_START)
#define IS_PGID(a) (((a) >= EV_GROUP_START) && ((a) < EV_GROUP_END))
#define IS_PIN(a) (((a) >= 0) && ((a) < (2*EV_MAX_POSSIBLE_PINS)))
#define EVP_PinBitsPerWord		32

#include "PrimitiveArrays.hxx"

#include <array_typedefs.hxx>
class EVO_PinGroupExpr; // needed for the ev_PG_Allocate prototype.

enum EVP_compare_states {
    EVP_NoCompareDone = 0,
    EVP_RefHasOthers  = 1,
    EVP_RefHasEquals  = 2,
    EVP_CmpSubSet     = (EVP_RefHasOthers | EVP_RefHasEquals),
    EVP_CmpHasOthers  = 4,
    EVP_NoIntersection        = (EVP_RefHasOthers | EVP_CmpHasOthers),
    EVP_RefSubSet     = (EVP_RefHasEquals | EVP_CmpHasOthers),
    EVP_Intersection  = (EVP_RefHasOthers | EVP_RefHasEquals | EVP_CmpHasOthers)
};

enum EVP_PinGroupFlags {
    EVP_PG_NoFlags =	0x0,
    EVP_PG_ExprDef =	0x1,		/* Expr has been defined for this pgid */
    EVP_PG_DutBoard =	0x2,		/* PinGroup is dependent upon action DUT board */
    EVP_PG_Config =	0x4,		/* PinGroup is dependent upon tester config */
    EVP_PG_Transient =	0x8,		/* PinGroup is transient (managed by TestProg) and hence not to be deleted */
    EVP_PG_PinAttrDirty = 0x10,		/* PinGroup's composite PinAttr needs computation */
    EVP_PG_SpareBit5 =	0x20,		/* Spare, only eight bits available */
    EVP_PG_SpareBit6 =	0x40,		/* Spare, only eight bits available */
    EVP_PG_SpareBit7 =	0x80		/* Spare, only eight bits available */
};

enum EVP_UTLStatusFlags {
    EVP_UTL_NoStatus = 0x0,
    EVP_UTL_ExprBased = 0x1,
    EVP_UTL_Dirty = 0x2,
    EVP_UTL_Allocated = 0x10,		/* pin group is presently allocated */
    EVP_UTL_Deallocated = 0x20,		/* pin group has been deallocated */
    EVP_UTL_AllocAck = 0x40,		/* UTL has seen the allocation */
    EVP_UTL_Recreated = 0x80,		/* pin group was recreated before UTL has seen previous dealloc */

    EVP_UTL_StateFlags = (EVP_UTL_ExprBased | EVP_UTL_Dirty),
    EVP_UTL_CheckState = (EVP_UTL_Deallocated | EVP_UTL_AllocAck)

};

class EVP_PinGroupBitArray
{
  public:
    EVP_PinGroupBitArray ();
    EVP_PinGroupBitArray (const EVP_PinGroupBitArray &);
			// Deep copy
    ~EVP_PinGroupBitArray ();

    EVP_PinGroupBitArray &operator = (const EVP_PinGroupBitArray &);
			// Deep copy
    int operator == (const EVP_PinGroupBitArray &) const;
    int operator != (const EVP_PinGroupBitArray &) const;
    unsigned32 *GetArray ();
    const unsigned32 *GetArray () const;
    int GetMaxPin () const;
    int GetSize () const;
    int GetNumPins () const;

    void AddPin (int pin);
    void RemovePin (int pin);
    void RemoveArray (const EVP_PinGroupBitArray &);

    EVP_compare_states CompareGroups (const EVP_PinGroupBitArray &Other, int &NumIntersectionPins, int &NumMorePinsInOther, int &NumLessPinsInOther) const;

    boolean PinUsed (int pin) const;

    void Zap ();

    void SetFlags (int bits);
    void ResetFlags (int bits);
    EVP_PinGroupFlags GetFlags () const;
    void DebugDump (FILE *fp = stdout, int indent = 0) const;

  private:
    Unsigned32Array Array;
    int16 MaxPin;
    unsigned16 Size;
    unsigned8 Flags;

    void Realloc (int NumWords);
    void CalcMaxPin ();
    static int NumBitsSet (unsigned32);
};

inline void EVP_PinGroupBitArray::
SetFlags (int bits)
{
    Flags |= static_cast<unsigned8>(bits);
}

inline void EVP_PinGroupBitArray::
ResetFlags (int bits)
{
    Flags &= static_cast<unsigned8>(~bits);
}

inline EVP_PinGroupFlags EVP_PinGroupBitArray::
GetFlags () const
{
    return EVP_PinGroupFlags (Flags);
}

inline int EVP_PinGroupBitArray::
GetMaxPin () const
{
    return MaxPin;
}

inline int EVP_PinGroupBitArray::
GetSize () const
{
    return Size;
}
class EV_PinGroupData
  : public BaseSharedObject
{
  public:
    EV_PinGroupData(int pgid, EVO_PinGroupExpr *expr = NULL);
			// note that this void * must really point to an expr. 

    ~EV_PinGroupData();

    int GetPGID() { return PGID; }
    void AddPin(int pin);
			// note that pin must be less than EV_MAX_PINS
			// note that this is a dumb operations and doesn't
			// worry about the internal consistency of the pin group
			// if a valid pin is not given, nothing is done.
			// the pin is added on to the end of the group, and
			// the NumberOfPins is bumped.

    void DelPin(int index);
		
    int GetPin(int index);

    int NumOfPins();

    int *GetPinArray() { return Pin.GetArray(); }
    const int *GetPinArray(int &size) const { size = NumberOfPins; return Pin.GetArray(); }
			// this should only be used for loading the pingroups
			// to the tpa.

    void PreSize (int MaxPin);

    void Clear();
			// This deletes all elements in the Pin array.
			// usually used to null out a PinGroup that
			// is to be the result of an operation.
    boolean GetStatus();
    void SetStatus(boolean status); 

    boolean GetStatus(unsigned int IFID);
    void SetStatus(boolean status, unsigned int IFID);

    void SetFlags (int bits);
    void ResetFlags (int bits);
    EVP_PinGroupFlags GetFlags () const;

    EVO_PinGroupExpr *GetExprPtr();
    const EVO_PinGroupExpr *GetExprPtr() const;
    void SetTPAs(ev_tpa_num tpas) { TPAsForPins = tpas; }
    void SetTPAsPerSite(ev_multi_int32 &tpas) { TPAsPerSite = tpas; }
    ev_tpa_num GetTPAs() { return TPAsForPins; }
    ev_multi_int32 &GetTPAsPerSite() { return TPAsPerSite; }
    const EVP_PinGroupBitArray &GetBitArray ();
    boolean PinUsed (int pin) const;
    int GetMaxPin () const;
    
    int IncUsageCount();
    int DecUsageCount();
    int GetUsageCount();
			// The above three work on the usage count, returning
			// the result of the operation. They are implemented as
			// inlines below
  private:
    EVO_PinGroupExprPtr PinExpr;
			
    int UsageCount;	// Indicates how many id's are pointing to this pin
			// group data. When the count is zero, the data can be
			// freed. 
    unsigned int SentToHardware	;
    unsigned32 TransCount	: 31;
    int PGID;
    int NumberOfPins;
    IntArray Pin;
    ev_tpa_num TPAsForPins;           // all TPAs involved for pin group
    int PinsPerTPA[MAX_POSSIBLE_TPA];
    EVP_PinGroupBitArray BitArray;
    ev_multi_int32 TPAsPerSite;         // all TPAs involved for pin group (by site)

};	/* PinGroupData */

inline const EVP_PinGroupBitArray &EV_PinGroupData::
GetBitArray ()
{
    return BitArray;
}

inline void EV_PinGroupData::
PreSize (int MaxPin)
{
    if (MaxPin >= 0)
	Pin.PreSize (MaxPin);
}

inline boolean EV_PinGroupData::
PinUsed (int pin) const
{
    return BitArray.PinUsed (pin);
}

inline int EV_PinGroupData::
GetMaxPin () const
{
    return BitArray.GetMaxPin ();
}

inline void EV_PinGroupData::
SetFlags (int bits)
{
    BitArray.SetFlags (bits);
}

inline void EV_PinGroupData::
ResetFlags (int bits)
{
    BitArray.ResetFlags (bits);
}

inline EVP_PinGroupFlags EV_PinGroupData::
GetFlags () const
{
    return BitArray.GetFlags ();
}

inline int EV_PinGroupData::
IncUsageCount()
{
    return ++UsageCount;
}

inline int EV_PinGroupData::
DecUsageCount()
{
    return --UsageCount;
}

inline int EV_PinGroupData::
GetUsageCount()
{
    return UsageCount;
}

 

class EV_PinGroupList : public EV_PinGroupDataArray
{
   public:
      EV_PinGroupList(const ev_ShmDebugInfo &debugInfo, int start_size, int step_size)
         : EV_PinGroupDataArray(debugInfo, start_size, step_size)
      {
      }
      EV_PinGroupList(const ev_ShmDebugInfo &debugInfo)
         : EV_PinGroupDataArray(debugInfo, 128,128)
         // Unless otherwise stated, construct these to start with 128 elements
         // and resize by 128 elements
      {
      }
      
      EV_PinGroupDataPtr &operator[](int ii); 
      const EV_PinGroupDataPtr &operator[](int ii) const;

   private:

      // don't ever use these:
      EV_PinGroupList(const EV_PinGroupList&);
      const EV_PinGroupList& operator=(const EV_PinGroupList&);
};


EV_PinGroupData *ev_PG_Get_Group_Data(int pgid);
const EV_PinGroupData *ev_PG_Get_Group_Data_Safe(int pgid);

int ev_PG_Allocate (const ev_ShmDebugInfo&, EVO_PinGroupExpr *expr = NULL);
void ev_PG_Deallocate (int old_id);
int ev_PG_Union (int result_id, int first_id, int second_id);
int ev_PG_Difference (int result_id, int first_id, int second_id);
int ev_PG_Intersection (int result_id, int first_id, int second_id);
boolean ev_PG_HasIntersection (int first_id, int second_id);
int ev_PG_Equality (int first_id, int second_id);
int ev_PG_Compatible_Order (int first_id, int second_id);
boolean ev_PG_PinGroupsIdentical(int first, int second);
int ev_PG_Subset_Proper (int first_id, int second_id);
int ev_PG_Subset_Improper (int first_id, int second_id);

int ev_PG_Union_Equals(int result_id, int union_id);
int ev_PG_Merge_Pin_List(int result_id, int num_pins, int *pin_list);
int ev_PG_Intersect_Equals(int result_id, int intersect_id);
int ev_PG_Difference_Equals(int result_id, int difference_id);
			// the above three functions work like the += operator,
			// i.e. ev_PG_UnionEquals(int result_id, union_id) is
			// equivalent to result_id = result_id union union_id.

int ev_PG_Element_Of(int group_id, int element);

int ev_PG_Copy(int from_id, int to_id);

int ev_PG_Number_Of_Pins(int pgid);
int ev_PG_Number_Of_Groups();
int ev_PG_Get_Pin(int pgid, int which);
			// if `which` is out of range of the number of pins in
			// the particular pin group specified, a -1 is returned.
int ev_PG_Clear(int pgid);
int ev_PG_PinName_To_Pin( const char *name);
			// this takes in a name for a pin in the Loadboard
			// structure.  The loadboard is then searched until a
			// strcmp succeeds between a pinname, and name. The
			// index in the loadboard is then returned.  The current
			// loadboard is used.
const char *ev_PG_BuildMatchingGroupName (int pgid);
			// this takes in a pgid and builds up name for it using
			// user defined PinGroup names. The current loadboard
			// is used.
int *ev_PG_Get_Pin_List(int pgid, int &size);
			// this takes a pgid as an argument. The pgid can be
			// either a pin or pin group id. When it finds this it
			// returns a pointer to a list of pins (a single pin in
			// the case of a pin id), and outputs the size of the
			// list (should always be greater than zero).

const int * ev_PG_Get_Pin_List_Safe (int pgid, int &size);
			// returns only group lists, not pins. Will not check for sem

const char *ev_PG_GetPinName(int pgid);
			// returns the name of the pin index in the active
                        // loadboard by pgid if (IS_PIN(pgid))
const char *ev_PG_GetPinGroupName(int pgid);
                        //return the pin group name this pgid represents if it's pin group
const char *ev_PG_GetPinFullName(int pgid);
			// returns the name of the pin with connection name
                        // index in the active loadboard by pgid if(IS_PIN(pgid)) 
int ev_PG_GetDigitalConnectionPgid( int pgid );
                        // return pgid of the pin that contains only connection
                        // to the digital pins for loaded site only
const char* ev_PG_GetDigitalConnection( int pgid );
                        // return full name of the pin that contains only
                        // connection to the digital pins for loaded site only
int ev_PG_GetDigitalPin( const char *name );
			// Same as doing a ev_PG_PinName_To_Pin followed by a
			// ev_PG_GetDigitalConnectionPgid but the result will
			// be cached into the EVO_Pin if in ObjectProcessor so
			// to speed up the loading of pattern file information.

const char *ev_PG_GetTCStr(int pgid, ev_SiteNumber = 1);
			// returns the name of the tester channel pin in the
			// active loadboard by pgid if (IS_PIN(pgid)) 
int ev_PG_GetTCNum(int pgid, ev_SiteNumber = 1);
			// returns the tester channel number of the pin index in
			// the active loadboard by pgid if (IS_PIN(pgid)) 
int ev_PG_GetLargestPin(int pgid);
			// finds the largest pin in the group referenced by
			// pgid, and returns its value 
ev_tpa_num ev_PG_GetTPAs(int pgid);
			// get the TPAs for the pin or pin group
ev_multi_int32& ev_PG_GetTPAsPerSite(int pgid);
			// get the TPAs for the pin or pin group for all sites

int ev_PG_GetTPANum(int pgid, int index);
                       // returns the TPA number for the pin indexed in the pgid or the pin

void ev_PG_SetFlag (int pgid, int bits);
			// marks the flag bits for a specified PGID

void ev_PG_ResetFlag (int pgid, int bits);
			// un-marks the flag bits for a specified PGID

void ev_PG_MarkAllExpr (int bits,  boolean ParseBit = TRUE);
			// used for the DUTboard dirty and config dirty systems to find all expressions
			// that are dependent upon their change and mark them for update.
void ev_PG_UpdatePinAttr (int pgid);
			// used for checking/updating PinAttr for the PinGroup object

inline ev_tpa_num ev_TpaNumber(int) { return TPA_0; };

			// will return a read only version of the internal expression if applicable
const Expr *ev_PG_GetGroupExprSafe(int pgid);

#endif
