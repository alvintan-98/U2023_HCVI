//
// Copyright (C) Trillium A Division of LTX 2006
//               ALL RIGHTS RESERVED
//
// Author: Gary Tellgren
// Module: TriggerRefId.hxx
// Created: May 10, 2006
// Description:
//
//   This class is a integer that is used to represent a TriggerRef
//   Name. The class uses a EVD_SymbolTable to provide a fast lookup
//   between the TriggerRef name and the Id. The TriggerRefId is used
//   by the Pattern Compile and Load software.

#ifndef TRIGGERREFID_HXX
#define TRIGGERREFID_HXX


#if defined(STAND_ALONE)

// The StandAlonePrimitives.hxx file defines classes that are used
// to replace the classes in the else pared of STAND_ALONE if.
// This will  make the object work in virtual memory.
#ifndef STANDALONEPRIMITIVES_HXX
#include <SAPatCompile/StandAlonePrimitives.hxx>
#endif

#if !defined(SAC_TESTPROG_HXX)
#include <SAPatCompile/SAC_TestProg.hxx>
#endif

#else

#if !defined(TESTPROG_TRIL_HXX)
#include <TestProg_TRIL.hxx>
#endif

#ifndef CPGID_HXX
#include <Cpgid.hxx>
#endif

#endif // defined(STAND_ALONE)

#if !defined(STATE_MACHINE_HXX)
#include <EVD_StateMachine.hxx>
#endif

#if !defined EVP_IDLOOKUP_HXX
#include <EVP_IdLookup.hxx>
#endif


#define TrigerRefId_INVALID -1



//=====================================================================
// TriggerRefId - This class is used to convert between a TriggerRef
// Name and an integer value which represents that name. From the 
// TriggerRefId object you can get the integer or ascci string that
// represents it. This object is used in the Pattern system to support
// Mixed Signal trigger use model.
//=====================================================================
class TriggerRefId {
 public:

  //--------------------------------------------------------------
  // Default Constructor.
  //--------------------------------------------------------------
  TriggerRefId();
  
  //--------------------------------------------------------------
  // Constructor - creates TriggerRefId from a TriggerRefName.
  //--------------------------------------------------------------
  TriggerRefId(const char* trigger_ref_name);

  //--------------------------------------------------------------
  // Constructor - Creates a TriggerRefId from and integer which
  // represents that Id.
  //--------------------------------------------------------------
  TriggerRefId(int trigger_ref_id);

  //--------------------------------------------------------------
  // Copy Constructor.
  //--------------------------------------------------------------
  TriggerRefId (const TriggerRefId& other);

  //--------------------------------------------------------------
  // Destructor
  //--------------------------------------------------------------
  ~TriggerRefId();

  //--------------------------------------------------------------
  // Converts a TriggerRefId into an integer.
  //--------------------------------------------------------------
  operator int() const;

  //--------------------------------------------------------------
  // copy operator.
  //--------------------------------------------------------------
  TriggerRefId& operator=(const TriggerRefId& obj);

  //--------------------------------------------------------------
  // Returns TRUE if the TriggerRefId object contains a valid id.
  //--------------------------------------------------------------
  boolean Valid() const;

  //--------------------------------------------------------------
  // Returns the name that corresponds to the TriggerRefId.
  //--------------------------------------------------------------
  const char* GetName() const;

  //--------------------------------------------------------------
  //--------------------------------------------------------------
  int GetIdValue() const;
  

 private:
  int id;

};

inline TriggerRefId::TriggerRefId(): id (TrigerRefId_INVALID) { }
inline TriggerRefId::TriggerRefId(int trigger_ref_id): id(trigger_ref_id) { }
inline TriggerRefId::TriggerRefId(const TriggerRefId& other): id(other.id) { }
inline TriggerRefId::~TriggerRefId() { }
inline TriggerRefId:: operator int() const { return id; }
inline TriggerRefId& TriggerRefId::operator=(const TriggerRefId& obj) { id = obj.id; return *this; }
inline boolean TriggerRefId::Valid() const { return id != TrigerRefId_INVALID; }
  
#define GlobalTriggerRefStartValue 0

#if !defined (STAND_ALONE)

#define EV_GTRID_TR_TRIGGER_NAME "TR"
#define EV_GTRID_SYNC_1_TRIGGER_NAME "ACTION/SYNC 1"
#define EV_GTRID_SYNC_2_TRIGGER_NAME "ACTION/SYNC 2"
#define EV_GTRID_SYNC_3_TRIGGER_NAME "ACTION/SYNC 3"
#define EV_GTRID_SYNC_4_TRIGGER_NAME "ACTION/SYNC 4"
#define EV_GTRID_SYNC_5_TRIGGER_NAME "ACTION/SYNC 5"
#define EV_GTRID_SYNC_6_TRIGGER_NAME "ACTION/SYNC 6"
#define EV_GTRID_SYNC_7_TRIGGER_NAME "ACTION/SYNC 7"
#define EV_GTRID_SYNC_8_TRIGGER_NAME "ACTION/SYNC 8"

//=====================================================================
// GlobalTriggerRefId: This class contains an integer which represents
// the TriggerRefId and Cpgid combination. The object creates a unique
// integer value (starting at GlobalTriggerRedStartValue) based on the
// two integer values passed to it. This class is used by the Pattern
// system to support the Mixed Signal Trigger use model.
//=====================================================================


class GlobalTriggerRefId {
 public:

  //--------------------------------------------------------------
  // Default Constructor
  //--------------------------------------------------------------
  GlobalTriggerRefId ();


  //--------------------------------------------------------------
  // Create a GlobalTriggerRefId from an integer that represents
  // the complete id (index, type, execmode). This integer is
  // returned by the operator int() method. Use the GetIdIndex()
  // method to get just the index part of the id.
  //--------------------------------------------------------------
  GlobalTriggerRefId(int idvalue);


  //--------------------------------------------------------------
  // Copy Constructor
  //--------------------------------------------------------------
  GlobalTriggerRefId (const GlobalTriggerRefId& other);

  //--------------------------------------------------------------
  //--------------------------------------------------------------
  GlobalTriggerRefId (const char* trigger_ref_name, int domain_id = -1);

  //--------------------------------------------------------------
  //--------------------------------------------------------------
  GlobalTriggerRefId (int trigger_refid, int domain_id);

  //--------------------------------------------------------------
  // Destructor
  //--------------------------------------------------------------
  ~GlobalTriggerRefId();

  //--------------------------------------------------------------
  //--------------------------------------------------------------
  operator int() const;


  //--------------------------------------------------------------
  // Returns true if the GlobalTriggerRefId is valid.
  //--------------------------------------------------------------
  bool Valid() { return (TrigRefId != TrigerRefId_INVALID); }

  //--------------------------------------------------------------
  // Returns the TriggerRefId represented in this object.
  //--------------------------------------------------------------
  TriggerRefId GetTriggerRefId() const;

  //--------------------------------------------------------------
  // Returns the DomainId represented in this object.
  //--------------------------------------------------------------
  int GetDomainId(int cpgid) const;

  //--------------------------------------------------------------
  // Returns the TriggerRef name that is represented by this 
  // GlobalTriggerRefId.
  //--------------------------------------------------------------
  const char* GetTriggerRefName() const;

  //-------------------------------------------------------------------
  // Returns a pointer to the lookup table for the GlobalTriggerRefId
  //-------------------------------------------------------------------
  static EVP_IDLookupTable* GetLookupTable();

private:
    int TrigRefId;
};

inline GlobalTriggerRefId::GlobalTriggerRefId (int idvalue): TrigRefId(idvalue) {}
inline GlobalTriggerRefId::GlobalTriggerRefId (): TrigRefId(TrigerRefId_INVALID) {}
inline GlobalTriggerRefId:: ~GlobalTriggerRefId() { }
inline GlobalTriggerRefId:: operator int() const { return TrigRefId; }


#endif // !defined (STAND_ALONE)

// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
#endif




