#ifndef WFTDATA_HXX
#define WFTDATA_HXX
/*******************************************************************************
      
	Copyright:	(C) Trillium a division of LTX 1992. All rights reserved
      
	Filename:	WFTData.hxx
	Purpose:
*******************************************************************************/
    
#include <WFTid.hxx>
#include <WFTData.hxx>
#include <PatternGroupSupport.hxx>

/* ***************************************************************************** */

//===================================================================================
// This class stores a list of vector_ids and the number of times each of those
// vector ids is used. It has operators that allow two lists to be combined by
// adding the contents of the source list to the destination list, or removing
// the contents of the source list from the destination list. This class is
// used by WFTData, for X2 mode patterns.
//===================================================================================
class EVP_VectorIDArray : public BaseSharedObject {
public:
  // ------------------------------------------------------------
  // ------------------------------------------------------------
  EVP_VectorIDArray (int step = 1, int start = 0);
  EVP_VectorIDArray (const EVP_VectorIDArray &);

  // ------------------------------------------------------------
  // ------------------------------------------------------------
  ~EVP_VectorIDArray ();
  
  // ------------------------------------------------------------
  // Copies the contents of the specified vectorid array to this
  // one. (the old contents will be replaced if this object already
  // had data in it).
  // ------------------------------------------------------------
  EVP_VectorIDArray &operator = (const EVP_VectorIDArray &);
  
  // ------------------------------------------------------------
  // Merge the contents of this list with the specified list by adding
  // the contents of the specified list to this list. If
  // both have the same vector id[s], the usage counts will be 
  // updated for the matching vector ids.
  // ------------------------------------------------------------
  EVP_VectorIDArray &operator += (const EVP_VectorIDArray &);

  // ------------------------------------------------------------
  // Merge the contents of this list with the specfied list by
  // the vectorids from this list, that are contained in the
  // input list. (usage counts are updated, if usage is 0, the
  // vectorid is removed from the list.
  // ------------------------------------------------------------
  EVP_VectorIDArray &operator -= (const EVP_VectorIDArray &);

  // ------------------------------------------------------------
  // Return the vectorid at the specified index.
  // ------------------------------------------------------------
  EVP_VectorID &operator[] (int index);
  const EVP_VectorID &operator[] (int index) const;

  // ------------------------------------------------------------
  // Return a pointer to the list of vectorids contained in this
  // list (To get the number of vectorids in the list use
  // LargestDefined() +1.)
  // ------------------------------------------------------------
  EVP_VectorID *GetArray () const;

  // ------------------------------------------------------------
  // Returns the usage counts for all the vectorids contained in
  // the list.
  // ------------------------------------------------------------
  int *GetUsage () const;

  // ------------------------------------------------------------
  // Clears the contents of the vectorid and usage count arrays
  // and sets them to their default values.
  // ------------------------------------------------------------
  void Zap ();

  // ------------------------------------------------------------
  // Size the arrays to be big enough for an element at the 
  // specified index.
  // ------------------------------------------------------------
  void PreSize (int index);

  // ------------------------------------------------------------
  // Returns the index for the specified vectorid, if it contained
  // in the list, if it is not in the list -1 is returned.
  // ------------------------------------------------------------
  int FindId (const EVP_VectorID &id) const;
  
  // ------------------------------------------------------------
  // Dump the conents of the array (used by shmem wfitd)
  // ------------------------------------------------------------
  void DebugDump (FILE *fout = stdout, int indent = 0) const;
private:
  IntArray Ids;
  IntArray Usage;
  
  // ------------------------------------------------------------
  // Removes vectorids with 0 usage counts from the array. This
  // method is called by operator-= and RemoveId.
  // ------------------------------------------------------------
  void ResolveUsage ();
};



class DNT_WFTData;
class EVP_PatRefReqTable;

//===================================================================================
//  EV_WFTData: This class stores the pattern requirements for a wftref. This 
//  information includes a per pin list of the gcells that are used by the
//  pattern (thread, or sequence) that this object represents. It also contains
//  a list of the ancestors and dependents of this wftid, which are used to support
//  incremental changes to the pattern.  This oject is used by the waveform compiler
//  via the wftid list,  to determine which waveform cells need to be assigned timesets.
//  The information in the class can be for a pattern a thread, or the pattern sequence. 
//  There are methods in the class to merge the contents of other wftids. 
//===================================================================================

class EV_WFTData : public BaseSharedObject {

public:
  // ------------------------------------------------------------
  // ------------------------------------------------------------
  EV_WFTData ();
  EV_WFTData (const char*, const EV_Cpgid&, 
	      BaseStatusObj* parent = NULL, 
	      int data_ratio=1,
	      int share_patrefreq = FALSE);

  EV_WFTData (const EV_WFTNameId& nameid, 
	      BaseStatusObj* parent = NULL, 
	      int data_ratio=1,
	      int share_patrefreq = FALSE);

  // ------------------------------------------------------------
  // ------------------------------------------------------------
  ~EV_WFTData();

  
  // ------------------------------------------------------------
  // Returns the name of the WFTRef that this data represents
  // ------------------------------------------------------------
  const char* GetName () const;

  // ------------------------------------------------------------
  // Returns the PatternGroup id, that this data is collected on.
  // ------------------------------------------------------------
  const EV_Cpgid GetPatternId () const;


  // ------------------------------------------------------------
  // Returns the WFTNameId object that this data represents the
  // contents of.
  // ------------------------------------------------------------
  const EV_WFTNameId& GetWFTNameId () const;
  

  // ------------------------------------------------------------
  // Returns a pointer to the object that created this WFTid. This
  // object can be a PatternLV, Thread, or Sequence.
  // ------------------------------------------------------------
  BaseStatusObj* GetParent () const;

  // ------------------------------------------------------------
  // Returns the WFTid object that this data reprsents
  // ------------------------------------------------------------
  EV_WFTid GetId () const;

  // ------------------------------------------------------------
  // Sets the WFTid for this object. This should be a private
  // method. It is called by the WFTid object.
  // ------------------------------------------------------------
  void SetId (const EV_WFTid &, BaseStatusObj *obj = NULL);

  // ------------------------------------------------------------
  // Adds the specified cellid with the specified usage count to 
  // the PatRefReqTable object on the specified pin.
  // ------------------------------------------------------------
  void AddCellID (int pin, int cell_id, int usage = 1);
  
  // ------------------------------------------------------------
  // Removes one or more usages of the specified cellid on the
  // specified pin. If all the cellids have been removed from that
  // pin, removed_patrefid will be TRUE. The return value of the
  // method is the remaining usage counts for the specified cellid.
  // ------------------------------------------------------------
  int RemoveCellID (int pin, int cell_id, int& removed_patrefid, int usage = 1);

  // ------------------------------------------------------------
  // Returns the list of cells used by the specified pin, and 
  // the number of cells in the list.
  // ------------------------------------------------------------
  int* GetCellIDList (int pin, int &num_cellids) const;

  void AddWFTData (EV_WFTData &, VInt2dArray &storage);
  void GenWFTData (VInt2dArray &storage);


  // ------------------------------------------------------------
  // Returns the number of WFTids that are dependent on the this
  // data.
  // ------------------------------------------------------------
  const int NumDependants () const;

  // ------------------------------------------------------------
  // Returns the dependent WFTids array.
  // ------------------------------------------------------------
  const EV_WFTid* GetDependants() const;

  // ------------------------------------------------------------
  // Returns the number of WFTids that are ancestors of the this
  // data.
  // ------------------------------------------------------------
  const int NumAncestors() const;

  // ------------------------------------------------------------
  // Returns the ancestor WFTid array.
  // ------------------------------------------------------------
  const EV_WFTid* GetAncestors() const;

  // ------------------------------------------------------------
  // Adds a WFTid to dependents list (this WFTData object is
  // dependent on the contents of the specified wftid).
  // ------------------------------------------------------------
  void AddDependant (const EV_WFTid &id);

  // ------------------------------------------------------------
  // Removes the specified WFTid from the dependent list. This
  // method only removes the WFTid from the list, it does not
  // affect the other data in the WFTData object.
  // ------------------------------------------------------------
  void RemoveDependant (const EV_WFTid &id);

  // ------------------------------------------------------------
  // Removes my WFTid from my ancestors dependent list. my id
  // is going away and is no longer dependent on my ancestor (my
  // ancestor does not have any need to notify me of a change since
  // I have been removed).
  // ------------------------------------------------------------
  void RemoveAncestors ();

  // ------------------------------------------------------------
  // Returns TRUE is the specified bit(s) is(are) set in the 
  // status Flags data member.
  // ------------------------------------------------------------
  boolean IsDirty (EVv_stat_flags flag);

  // ------------------------------------------------------------
  // Set the DataRatio for this wftdata object.
  // ------------------------------------------------------------
  void SetDataRatio (int data_ratio);

  // ------------------------------------------------------------
  // Returns the DataRatio for this WFTData object.
  // ------------------------------------------------------------
  int GetDataRatio () const;

  // ------------------------------------------------------------
  // Dumps the contents of the object (used by shmem wftid)
  // ------------------------------------------------------------
  void DebugDump (FILE *fout = stderr, int indent = 0) const;
  
  
  // ------------------------------------------------------------
  // Removes the PatRefReqTable object, and the cleans the 
  // VectorId list.
  // ------------------------------------------------------------
  void ZapCellIds ();

  // ------------------------------------------------------------
  // Sets the PinDirty flag for the PatRefReqTable on the specified
  // pin (also sets the status Flag data member). value is the
  // state you want to set the flag to. TRUE->pin is dirty, FALSE
  // pin is not dirty.
  // ------------------------------------------------------------
  void SetDirtyFlag (int pin, boolean value);

  // ------------------------------------------------------------
  // Returns the number of Ancestor WFTids that were used to create
  // this wftids data.
  // ------------------------------------------------------------
  const int NumAncWftids ();

  // ------------------------------------------------------------
  // Gets the WFTid of the specified ancestor.
  // ------------------------------------------------------------
  const int GetAncWftid (int) const;

  // ------------------------------------------------------------
  // Create space for the specified number of vectorids
  // ------------------------------------------------------------
  void PreSizeVectorIds(int num_values) { VectorIds.PreSize(num_values); }

  // ------------------------------------------------------------
  // Return the list of vectorids usage counts.
  // ------------------------------------------------------------
  int* GetVectorIdUsageCounts () const { return VectorIds.GetUsage(); }

  // ------------------------------------------------------------
  // Returns reference to PatRefReqTable object
  // ------------------------------------------------------------
  EVP_PatRefReqTable& GetPatRefReqTable();

  // ------------------------------------------------------------
  // Sets the SegmentNumber data member. This member is set by wftids
  // created by PatternLV Objects. It is used when creating EV_WFTidReq
  // objects which contain the merged wftid contents from patterns/segments
  // or threads.
  // ------------------------------------------------------------
  void SetSegmentNumber (int segment_number);

  // ------------------------------------------------------------
  // Returns the SegmentNumber data member. This member is set by wftids
  // created by PatternLV Objects.
  // ------------------------------------------------------------
  int GetSegmentId ();

  // ------------------------------------------------------------
  // Removes one or more usages of the specified gwid.
  // Returns new usage count for gwid.
  // ------------------------------------------------------------
  int DecrementGwidUsage(int gwid, int usage = 1);

  
  friend class DNT_WftidsFileData;

  // ------------------------------------------------------------
  // Mark the PinDirty flag and the status Flag for the specified
  // pin group. This method also sets the flags in any dependents
  // of this wftid.
  // ------------------------------------------------------------
  void MarkDependentsDirty(EV_Pgid pgid);
  
private:
  EV_WFTNameId      WFTName;	// my wftnameid
  EVv_stat_flags    Flags;	// global dirty flags (any pin is dirty this flag is dirty)
  BaseStatusObjPtr  Parent;	// base pointer back to my parent BaseStatusObj
  EV_WFTid          MyIndex;	// WFTid index of myself 
  EV_WFTidArray     Dependants;	// Other WFTids that are dependant on me
  EV_WFTidArray     Ancestors;  // WFTids the I was created from
  int DataRatio;       // DataRatio for this object 
  
  EVP_PatRefReqTablePtr PatRefReq; // EVP_PatRefReqTable object
  
  // list of wftids that this wftid is created from. This list is used
  // to update the pin dirty inforation for each of the wftids that this
  // wftid was made from.
  EVP_VectorIDArray VectorIds;

  int               SegmentNumber;  // segment number of pins used the PatternLV which created
                                    // this wftid.
  
  // ------------------------------------------------------------
  // Add an ancestor to this object. (the specified wftid was
  // used to create this wftid).
  // ------------------------------------------------------------
  void AddAncWftid (const EV_WFTid &id);

  // ------------------------------------------------------------
  // disable opertor= 
  // ------------------------------------------------------------
  EV_WFTData& operator= (const EV_WFTData &WFT_data);

  // ------------------------------------------------------------
  // disable copy constructor
  // ------------------------------------------------------------
  EV_WFTData (EV_WFTData &WFT);		/* kill copy constructor and operator equals */

};

inline const EV_WFTNameId& EV_WFTData::GetWFTNameId () const	        { return WFTName; };
inline EV_WFTid            EV_WFTData::GetId ()	const			{ return MyIndex; };
inline const int           EV_WFTData::NumDependants ()	const		{ return Dependants.LargestDefined () + 1; };
inline const int           EV_WFTData::NumAncestors () const            { return Ancestors.LargestDefined() +1; }
inline const EV_WFTid*     EV_WFTData::GetDependants() const            { return Dependants.GetArray(); }
inline const EV_WFTid*     EV_WFTData::GetAncestors() const             { return Ancestors.GetArray(); }


inline boolean             EV_WFTData::IsDirty (EVv_stat_flags flag)	{ return boolean (Flags & flag) ; };
inline BaseStatusObj*      EV_WFTData::GetParent () const		{ return Parent.dref(); };
inline EVP_PatRefReqTable& EV_WFTData::GetPatRefReqTable()              { return *PatRefReq.dref(); }
inline int                 EV_WFTData::GetSegmentId()                   { return SegmentNumber;}
inline void                EV_WFTData::SetSegmentNumber(int segid)      { SegmentNumber = segid; }
#endif
