//
// Copyright (C) Trillium A Division of LTX 2000
//               ALL RIGHTS RESERVED
//
// Author: Gary Tellgren
// Module: SAC_Pgid.hxx
// Created: Jan 21, 2000
// Description:
//
//   This file contains the definition of the class used to contain
//   pin information for the stand alone pattern compiler. The classes
//   include SAC_Pgid, SAC_Pin, SAC_PinGroup, and SAC_PinGroupData. These
//   classes are replacements for the EV_PGid, EVO_Pin, EVO_PinGroup and
//   EVO_PinGroupData classes to be used for the stand alone pattern compiler. 
//   These class only define the methods that are required to support the
//   stand alone pattern compiler.

// Use redundant guards since prama once not supported by all compilers
#pragma once
#ifndef SAC_PGID_HXX
#define SAC_PGID_HXX

// The StandAlonePrimitives.hxx file defines classes that are used
// to replace the classes in the else pared of STAND_ALONE if.
// This will  make the object work in virtual memory.
#ifndef STANDALONEPRIMITIVES_HXX
#include <SAPatCompile/StandAlonePrimitives.hxx>
#endif

#ifndef SAC_BASESYMBOL_HXX
#include <SAPatCompile/SAC_BaseSymbol.hxx>
#endif


#define PGID_TO_INDEX(a) ((a) - EV_GROUP_START)
#define INDEX_TO_PGID(a) ((a) + EV_GROUP_START)
#define IS_PGID(a) (((a) >= EV_GROUP_START) && ((a) < EV_GROUP_END))
#define IS_PIN(a) (((a) >= 0) && ((a) < EV_MAX_POSSIBLE_PINS))


class SAC_Pin;
class SAC_PinGroupData;
class SAC_PinGroup;

//==================================================================
// SAC_Pgid - This class contains an integer that is used to 
// represent an SAC_Pin or SAC_PinGroup and methods to access
// the data contained in these object. This class is a replacement
// for the EV_Pgid class. It contains the subset of the methods
// that are needed for the stand alone pattern compiler.
//==================================================================
class SAC_Pgid
{
public:

  //----------------------------------------------------------
  // Create an empty pgid
  //----------------------------------------------------------
  SAC_Pgid ();

  //----------------------------------------------------------
  // Creates a Pgid with the specified id.
  //----------------------------------------------------------
    SAC_Pgid (int id);
  
  //----------------------------------------------------------
  // Copy constructor, creates a pgid from and another pgid.
  //----------------------------------------------------------
  SAC_Pgid (const SAC_Pgid  &p_id);

  //----------------------------------------------------------
  // Allocates PinGroupData which will be used to contain a
  // list of pins and sets the id for the object. This method 
  // should be called when you need to create a pgid that contains 
  // a list of pins.
  //----------------------------------------------------------
  void Allocate();

  //----------------------------------------------------------
  // Removes the PinGroup data and resets the id.
  //----------------------------------------------------------
  void Deallocate();

  //----------------------------------------------------------
  // Clears the contents of the pin group.
  //----------------------------------------------------------
  void Clear();
    
  //----------------------------------------------------------
  // Returns TRUE if this pgid contains a single pin.
  //----------------------------------------------------------
  boolean IsPin() const;

  //----------------------------------------------------------
  // Returns TRUE if this pgid contains a group of pins.
  //----------------------------------------------------------
  boolean IsGroup() const;

  //----------------------------------------------------------
  // Returns TRUE if the data in the pgid is valid.
  //----------------------------------------------------------
  boolean Valid() const;

  //----------------------------------------------------------
  // Convert the pgid to an int.
  //----------------------------------------------------------
  operator int() const;

  //----------------------------------------------------------
  // Sets this pgid equal to the specified pgid.
  //----------------------------------------------------------
  SAC_Pgid& operator=(const SAC_Pgid &opgid);

  //----------------------------------------------------------
  // returns true if the contents of this pgid is the same as
  // the specified pgid.
  //----------------------------------------------------------
    boolean operator==(const SAC_Pgid &opgid) const;

  //----------------------------------------------------------
  // returns true if the contents of this pgid is a subset
  // of the specified pgid.
  //----------------------------------------------------------
    boolean operator<=(const SAC_Pgid &opgid) const;

  //----------------------------------------------------------
  // returns true if the contents of this pgid are not the same as
  // the specified pgid.
  //----------------------------------------------------------
    boolean operator!=(const SAC_Pgid &opgid) const;

  //----------------------------------------------------------
  // Copy the contents of the supplied pgid to this pgid.
  //----------------------------------------------------------
  SAC_Pgid Copy(const EV_Pgid& id);
  


  //----------------------------------------------------------
  // Removes the specified pgid from the list of pins and returns
  // the pgid for the new group.
  //----------------------------------------------------------
  SAC_Pgid DifferenceEquals(const EV_Pgid& id) const;

  //----------------------------------------------------------
  // Merges the pins in the list specified into this SAC_Pgid 
  // and returns the merged pgid.
  //----------------------------------------------------------
  SAC_Pgid MergePinList(int num_pins, int *pin_list) const;

  //----------------------------------------------------------
  // Determines whether the pin(s) of the the specified pgid
  // (which may represent a pin or pingroup) are both in
  // compatible order with and are a subset of the this pgid.
  // Returns true when in compatible order and false otherwise.
  //----------------------------------------------------------
  boolean CompatibleOrder (const EV_Pgid &other) const;

  //----------------------------------------------------------
  // Determines whether the pin(s) of the specified pgid intersect
  // with the pin(s) of this pgid. Returns true when there is
  // at least one intersecting pin between the 2 pgids or false
  // when an intersection is not found.
  //----------------------------------------------------------
  boolean HasIntersection(const EV_Pgid& id) const;

  //----------------------------------------------------------
  // Returns a pointer to the pin group data class which contains
  // the pin list. If the pgid contains only a single pin this
  // method will return NULL.
  //----------------------------------------------------------
  SAC_PinGroupData *GetData() const;
  
  //----------------------------------------------------------
  // Returns a pointer to the pin group class which contains
  // the name of the pin group and the pin group data. If the 
  // pgid contains only a single pin this method will return 
  // NULL.
  //----------------------------------------------------------
  SAC_PinGroup *GetPinGroup() const;

  //----------------------------------------------------------
  // Returns true if the pgid specified is contained in the
  // pin group. Note: the pgid must represent only a single pin.
  // if it does not FALSE will be returned.
  //----------------------------------------------------------
  int ElementOf(int element) const;

  //----------------------------------------------------------
  // Returns the number of pins in this pin group.
  //----------------------------------------------------------
  int NumPins() const;

  //----------------------------------------------------------
  // Returns the specified pin in the pin list. If this pgid
  // does not contain a group -1 will be returned.
  //----------------------------------------------------------
  int GetPin(int which) const;

  //----------------------------------------------------------
  // Returns the Name of the pin that is represented by this 
  // pgid. If the pgid contains a pin group NULL is returned.
  //----------------------------------------------------------
  const char *GetName() const;
  

  //----------------------------------------------------------
  // Returns the Pgid given the pin name.
  //----------------------------------------------------------
  static SAC_Pgid NameToPgid(const char *name);

  //----------------------------------------------------------
  // Returns the list of pins, and the size of the list
  //----------------------------------------------------------
    int *GetPinList(int &size) const;

  //----------------------------------------------------------
  // Returns the value of the largest Pgid in the list.
  //----------------------------------------------------------
  SAC_Pgid Largest() const;

  void DebugDump(FILE *file = stderr, int indent = 0) const;
  
  static const SAC_Pgid NIL;
private:
  int pgid_index;
  
}; // class SAC_Pgid


//==================================================================
// SAC_Pin - This class contains the pin name and the pgid that
// represents this pin. It only contains a single pin. It has 
// methods to support stand alone pattern compile.
//==================================================================
class SAC_Pin: public SAC_BaseObject 
{
public:

  //----------------------------------------------------------
  // Create a SAC_Pin with the specified pin name.
  //----------------------------------------------------------
  SAC_Pin (const char* pin_name);

  //----------------------------------------------------------
  // Destructs the pin
  //----------------------------------------------------------
  ~SAC_Pin();

  //----------------------------------------------------------
  // Returns the Pgid of the pin.
  //----------------------------------------------------------
  SAC_Pgid GetPgid();

private:
  SAC_Pgid pgid;
};




//==================================================================
// SAC_PinGroup - This class contains the pin group name, and the
// pgid that represents this pin group. This class replaces the
// PinGroupData class, it contains only the methods that are required
// for the stand alone pattern compiler.
//==================================================================
class SAC_PinGroup: public SAC_BaseObject
{
public:
  //----------------------------------------------------------
  // create a pin group with the specified name.
  //----------------------------------------------------------
  SAC_PinGroup(const char* groupname);

  //----------------------------------------------------------
  // Destructor of the pin group 
  //----------------------------------------------------------
  ~SAC_PinGroup();

  //----------------------------------------------------------
  // Returns the Pgid that represents this pin group
  //----------------------------------------------------------
  SAC_Pgid GetPgid();

  //----------------------------------------------------------
  // Return a pointer to the PinGroupData object which contains
  // the list of pins.
  //----------------------------------------------------------
  SAC_PinGroupData* GetData();
  
  //----------------------------------------------------------
  // Adds the pin/pins that are contained in the object that
  // the sepecified pgid represents.
  //----------------------------------------------------------
  void Add(int pgid);

  //----------------------------------------------------------
  // Removes the pin/pins that are contained in the object that
  // the sepecified pgid represents.
  //----------------------------------------------------------
  void Remove(int pgid);

  
private:
  SAC_Pgid pgid;
  
};

//==================================================================
// SAC_PinGroupData - This class contains the the list of pins that are 
// in the group and the pgid that represents this pin group. 
//==================================================================
class SAC_PinGroupData
{
public:
  //----------------------------------------------------------
  // Creates an empty pin group data object. Allocates a pgid
  // for the group of pins, group of pins is intially emtpy.
  //----------------------------------------------------------
  SAC_PinGroupData();

  //----------------------------------------------------------
  // Destructor
  //----------------------------------------------------------
  ~SAC_PinGroupData();

  //----------------------------------------------------------
  // Returns the Pgid that represents this group of pins.
  //----------------------------------------------------------
  SAC_Pgid GetPgid();

  //----------------------------------------------------------
  // Returns the number of pins in this pin group.
  //----------------------------------------------------------
  int NumPins();

  //----------------------------------------------------------
  // Returns a list of the pins contained in this group. Also
  // returns the number of pins.
  //----------------------------------------------------------
  int* GetPinList(int& num_pins);
  
  //----------------------------------------------------------
  // Adds the pin that is contained in the object that
  // the specified pgid represents.
  //----------------------------------------------------------
  void AddPin(int pgid);

  //----------------------------------------------------------
  // Removes the pin that is contained in the object that
  // the sepecified pgid represents.
  //----------------------------------------------------------
  void DelPin(int index);

  //----------------------------------------------------------
  // Clears the contents of the pin group.
  //----------------------------------------------------------
  void Clear();

  //----------------------------------------------------------
  // Returns true if the pgid specified is contained in the
  // pin group. Note: the pgid must represent only a single pin.
  // if it does not FALSE will be returned.
  //----------------------------------------------------------
  boolean ElementOf(int pgid);
  
private:
  SAC_Pgid  pgid;
  int       number_of_pins;
  VIntArray pin_list;
};



//==================================================================


// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
#endif // SAC_PGID_HXX

