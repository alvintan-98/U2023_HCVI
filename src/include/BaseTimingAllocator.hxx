#ifndef BASETIMINGALLOCATOR_HXX
#define BASETIMINGALLOCATOR_HXX

/*
  Confidential and Proprietary.  Copyright 2007 by LTX, San Jose, California.
  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States.
  All Rights Reserved.

  LTX reserves all rights, title and interest with respect to copying,
  modification or the distribution of such software programs and associated
  documentation.

  Description:  This file is the header file for the EV_BaseTimingAllocator class
  Created:      05/08/07 Niraj Rangwala
  Source:       /vobs/src/4gl/class/TimingResolver/BaseTimingAllocator.hxx

*/

#ifndef BSO_HXX
#include <BaseSharedObject.hxx>
#endif

#ifndef BASETIMINGRESOLVER_HXX
#include <BaseTimingResolver.hxx>
#endif

// ---------------------------------------------------------------------------
// Class : TACompositeCell
// ---------------------------------------------------------------------------
class TACompositeCell
{
public:
    TACompositeCell (unsigned32 word);
    TACompositeCell (const EV_AliasWFRec &trccell);
    TACompositeCell (const TACompositeCell &other);  // Copy constructor
    ~TACompositeCell ();
    TACompositeCell &operator= (const TACompositeCell &other); // Assignment operator

    operator int () const;
    bool operator== (const TACompositeCell &other) const;
    bool operator!= (const TACompositeCell &other) const;

    int GetAliasId () const;
    int GetTimingId () const;
    int GetLowSpeedId () const;

    const char *Id () const;

    struct _bits_ {
        BITFIELD5 (
                   unsigned int SBit       : 1,   /* Leave this alone, it's the sign bit position. */
                   unsigned int SPARE      : 3,   /* Not used. Reserved for future. */
                   unsigned int AliasId    : 4,   /* AliasId of the Cell (Note: DMSD supports 14 unique alias Ids) */
                   unsigned int TimingId   : 12,  /* Unique ID representing the TimeSetRowId for resolving the Cell. */
                   unsigned int LowSpeedId : 12   /* Unique ID representing the PinModeRowId for resolving the Cell. */
                   )
            };
    /*  TACompositeCell bits:
     *
     * +--+--------+-----------+-----------------------------------+-----------------------------------+
     * |SB|  SPARE |  AliasId  |              TimingId             |            LowSpeedId             |
     * +-----------+-----------+-----------+-----------+-----------+-----------+-----------+-----------+
     *  31 30 29 28 27 26 25 24 23 22 21 20 19 18 17 16 15 14 13 12 11 10  9  8  7  6  5  4  3  2  1  0
     *
     */
private:
    union {
        unsigned32 Word;
        _bits_ Bits;
    };
};

/* These constants should match the bit field enums above. */
const unsigned int EV_TA_EmptyCellHolder = 0x0;

// ---------------------------------------------------------------------------
// class TA_MarkerHashTable
// ---------------------------------------------------------------------------
class TA_MarkerHashTable : public BaseSharedObject
{
private:
    int PinNum;         // Pin number of current hash table
    IntArray GCellIds;  // GCellIds submitted for pin. Arbit index, contents are GCellIds
    IntArray DataIds;   // TACompositeCell for each GCellId. Arbit index, contents are TACompositeCell
    bool     Dirty;     // Indicates, if any new cells have been submitted or unsubmitted

    // Copy constructor (not implemented)
    TA_MarkerHashTable (const TA_MarkerHashTable &other);
    // Assignment operator (not implemented)
    TA_MarkerHashTable &operator= (const TA_MarkerHashTable &other);

    int AllocateCellId (int gcellid);        // Returns index at which GCellId needs to be stored.

public:
    TA_MarkerHashTable (int ta_pin);
    ~TA_MarkerHashTable ();

    const IntArray &GetGCellIds () const;
    const IntArray &GetDataIds () const;

    int FindCellIndex (int gcellid) const;   // Returns index into GCellIds. -1 if not there.
    int GetGCellId (int index) const;        // Returns the index'th GCellId.

    int Submit (int gcellid, int taccell);
    void Unsubmit (int gcellid, int taccell);

    // Returns whether the marker hash has changed since last time it got resolved
    bool IsDirty () const;
    // Clear the dirty flag of the marker hash
    void ResetDirty ();

    void DebugDump (FILE *fout, int indent) const;
};

#define EV_TA_PERIOD_DASH_MASK 0x80000000

// ---------------------------------------------------------------------------
// class TA_PeriodHashTable
// ---------------------------------------------------------------------------
class TA_PeriodHashTable : public BaseSharedObject
{
public:
    // Constructor of the period hash table
    TA_PeriodHashTable (const EV_TimingResolver *parent);
    // Destructor of the period hash table
    ~TA_PeriodHashTable ();

    // Searches the given WFTNameId and returns the index where its found. If not found, returns -1.
    int FindWFTNameIndex (int wftnameid) const;
    // Ensures that the given WFTNameId is added to the list (if not present). Returns the index where WFTNameId is stored.
    int AllocateWFTNameId (int wftnameid);
    // Given the index, return the WFTNameId stored at that index.
    int GetWFTNameId (int index) const;
    // Given the WFTNameId it returns the allocated Period TimeSet.
    int GetPeriodLtsa (int wftnameid) const;

    // Submit the WFTNameId and DataId for resolving the period.
    int Submit (int wftnameid, int dataid);
    // Unsubmit the WFTNameId and DataId from resolving the period.
    void Unsubmit (int wftnameid, int dataid);

    // Clear the period resolver to its initial state
    void Zap ();
    // Returns whether the period hash has changed since last time it got resolved
    bool IsDirty () const;
    // Clear the dirty flag of the period hash (done after the periods have been resolved).
    void ResetDirty ();

    // Debug dump of this object
    void DebugDump (FILE *fout, int indent) const;

private:
    // Parent TimingResolver pointer
    EV_TimingResolverPtr parentPtr;
    // WFTNameIds submitted. Arbit index, contents are WFTNameId.
    IntArray WFTNameIds;
    // TAPCompositeCell for each WFTNameId. Arbit index, contents are TAPCompositeCell
    IntArray DataIds;
    // Indicates, if any new cells have been submitted or unsubmitted
    bool Dirty;
    // Composite of timing resolvers which submitted their period for resolve.
    EV_TimingResolverType_BitField AllResolverTypesBits;
    // Array to store the virtual period index for the corresponding WFTNameIds.
    IntArray VirtualIndexes;

    // Copy constructor (not implemented)
    TA_PeriodHashTable (const TA_PeriodHashTable &other);
    // Assignment operator (not implemented)
    TA_PeriodHashTable &operator= (const TA_PeriodHashTable &other);

    // Get all the wftnameids submitted as array (could have holes/invalid entries)
    const IntArray &GetWFTNameIds () const;
    // Get all the dataids submitted as array (valid only for valid corresponding WFTNameId)
    const IntArray &GetDataIds () const;
    // Get the virtual index array
    IntArray &GetVirtualIndexes ();
    // Return the parent EV_TimingResolver pointer
    EV_TimingResolver *GetParentTimingResolver () const;

    // ---------------------------------------------------------------------------
    // Friend class declaration
    // ---------------------------------------------------------------------------
    friend class TA_PeriodMemMap;
};

// ---------------------------------------------------------------------------
// class TA_PeriodMemMap
// ---------------------------------------------------------------------------
class TA_PeriodMemMap : public BaseSharedObject
{
private:
    IntArray DataIds;
    IntArray CacheDataIds;
    TA_PeriodHashTablePtr PeriodHashTablePtr;

public:
    TA_PeriodMemMap ();
    ~TA_PeriodMemMap ();

    void SetPeriodHashTable (const TA_PeriodHashTable *hshPtr);
    bool MakeReady ();

    // Debug dump of this object
    void DebugDump (FILE *fout, int indent) const;
};

#endif
