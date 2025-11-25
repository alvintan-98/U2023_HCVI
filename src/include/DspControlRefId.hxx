// Copyright (C) Trillium A Division of LTX 2006
//               ALL RIGHTS RESERVED
//
// Author: Gary Tellgren
// Module: DspControlRefId.hxx
// Created: May 30, 2007
// Description:
//
//   This class is a integer that is used to represent a DspControlRef
//   Name. The class uses a EVD_SymbolTable to provide a fast lookup
//   between the DspControl name and the Id. The DspControlRefId is used
//   by the Pattern Compile and Load software.

#ifndef DSPCONTROLREFID_HXX
#define DSPCONTROLREFID_HXX

class PinReferenceId;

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


#endif // defined(STAND_ALONE)

#if !defined(STATE_MACHINE_HXX)
#include <EVD_StateMachine.hxx>
#endif

#ifndef UTL_COMMON_PAT_TYPES_h
#include <dev/UTLCommonPatTypes.h>
#endif

#define PinReferenceId_INVALID -1

//enum PinReferenceType  -> Moved to dev/UTLCommonPatTypes.h


//=====================================================================
// PinReferenceId - This class is used to convert between a PinReference
// Name and an integer value which represents that name. From the 
// PinReferenceId object you can get the integer or ascci string that
// represents it. This object is used in the Pattern system to support
// Mixed Signal trigger use model.
//=====================================================================
class PinReferenceId {
 public:

  //--------------------------------------------------------------
  // Default Constructor.
  //--------------------------------------------------------------
  PinReferenceId();
  
  //--------------------------------------------------------------
  // Constructor - creates PinReferenceId from a PinReferenceName.
  //--------------------------------------------------------------
  PinReferenceId(const char* pin_ref_name);

  //--------------------------------------------------------------
  // Constructor - Creates a PinReferenceId from and integer which
  // represents that Id.
  //--------------------------------------------------------------
  PinReferenceId(int trigger_ref_id);

  //--------------------------------------------------------------
  // Copy Constructor.
  //--------------------------------------------------------------
  PinReferenceId (const PinReferenceId& other);

  //--------------------------------------------------------------
  // Destructor
  //--------------------------------------------------------------
  ~PinReferenceId();

  //--------------------------------------------------------------
  // Converts a PinReferenceId into an integer.
  //--------------------------------------------------------------
  operator int() const;

  //--------------------------------------------------------------
  // copy operator.
  //--------------------------------------------------------------
  PinReferenceId& operator=(const PinReferenceId& obj);

  //--------------------------------------------------------------
  // Returns TRUE if the PinReferenceId object contains a valid id.
  //--------------------------------------------------------------
  boolean Valid() const;

  //--------------------------------------------------------------
  // Returns the name that corresponds to the PinReferenceId.
  //--------------------------------------------------------------
  const char* GetName() const;

  //--------------------------------------------------------------
  // Returns the PinReferenceId if it exists. If it does not an
  // invalid id is returned.
  //--------------------------------------------------------------
  static int GetId(const char* name);

 private:
  int id;

};

inline PinReferenceId::PinReferenceId(): id (PinReferenceId_INVALID) { }
inline PinReferenceId::PinReferenceId(int pin_ref_id): id(pin_ref_id) { }
inline PinReferenceId::PinReferenceId(const PinReferenceId& other): id(other.id) { }
inline PinReferenceId::~PinReferenceId() { }
inline PinReferenceId:: operator int() const { return id; }
inline PinReferenceId& PinReferenceId::operator=(const PinReferenceId& obj) { id = obj.id; return *this; }
inline boolean PinReferenceId::Valid() const { return id != PinReferenceId_INVALID; }
  


// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
#endif




