//
// Copyright (C) Trillium A Division of LTX 2000
//               ALL RIGHTS RESERVED
//
// Author: Gary Tellgren
// Module: SAC_Pgid.cxx
// Created: Jan 21, 2000
// Description:
//
//   This file contains the definition of the classes used to contain
//   pin information for the stand alone pattern compiler. The classes
//   include SAC_Pgid, SAC_Pin, SAC_PinGroup, and SAC_PinGroupData. These
//   classes are replacements for the EV_PGid, EVO_Pin, EVO_PinGroup and
//   EVO_PinGroupData classes to be used for the stand alone pattern compiler. 
//   These class only define the methods that are required to support the
//   stand alone pattern compiler.

#include <SAPatCompile/SAC_TestProg.hxx>

const SAC_Pgid SAC_Pgid::NIL = -1;

//==================================================================
// SAC_Pin - This class contains the pin name and the pgid that
// represents this pin. It only contains a single pin. It has 
// methods to support stand alone pattern compile.
//==================================================================

//----------------------------------------------------------
// Create a SAC_Pin with the specified pin name.
//----------------------------------------------------------
SAC_Pin::
SAC_Pin (const char* pin_name):
  SAC_BaseObject(pin_name, SAC_PIN),
  pgid(-1)
  
{
  // get the pgid for this pin
  VirtVPtrArray* pin_list = SAC_TestProg::GetPinList();
  pgid = pin_list->FindEmpty();
  (*pin_list)[pgid] = (void*)this;

}

//----------------------------------------------------------
// Destructs the pin
//----------------------------------------------------------
SAC_Pin::
~SAC_Pin()
  
{
  // remove this pin from the list of pins
  VirtVPtrArray* pin_list = SAC_TestProg::GetPinList();
  (*pin_list)[pgid] = NULL;
  pgid = -1;
}

//----------------------------------------------------------
// Returns the Pgid of the pin.
//----------------------------------------------------------
SAC_Pgid SAC_Pin::
GetPgid()
  
{
  return pgid;
}

//==================================================================
// SAC_PinGroup - This class contains the pin group name, and the
// pgid that represents this pin group. This class replaces the
// PinGroupData class, it contains only the methods that are required
// for the stand alone pattern compiler.
//==================================================================


//----------------------------------------------------------
// create a pin group with the specified name.
//----------------------------------------------------------
SAC_PinGroup::
SAC_PinGroup(const char* groupname):
  SAC_BaseObject(groupname, SAC_PIN_GROUP),
  pgid (-1)
  
{
  // allocate the pin group data for this pin group
  pgid.Allocate();
  int group_id = PGID_TO_INDEX(pgid);

  // put this pin group into the group list for its pgid.
  VirtVPtrArray* group_list = SAC_TestProg::GetPinGroupList();
  (*group_list)[group_id] = this;
   
}

//----------------------------------------------------------
// Destructor of the pin group 
//----------------------------------------------------------
SAC_PinGroup::
~SAC_PinGroup()
  
{

  int group_id = PGID_TO_INDEX(pgid);

  // remove this group from the group list
  VirtVPtrArray* group_list = SAC_TestProg::GetPinGroupList();
  (*group_list)[group_id] = NULL;

  // remove the pin group information for this group
  pgid.Deallocate();
  
}

//----------------------------------------------------------
// Returns the Pgid that represents this pin group
//----------------------------------------------------------
SAC_Pgid SAC_PinGroup::
GetPgid()
  
{
  return pgid;
}

  
  //----------------------------------------------------------
// Adds the pin/pins that are contained in the object that
// the sepecified pgid represents.
//----------------------------------------------------------
void SAC_PinGroup::
Add(int new_pgid)
  
{
  // only valid if this pgid is for a pin group and the new pin is a valid
  // pin or pin list.
  if ((pgid < EV_GROUP_START) || (IS_PIN(new_pgid) == FALSE && IS_PGID(new_pgid) == FALSE)) return;

  VirtVPtrArray* group_list = SAC_TestProg::GetPinGroupDataList();
  SAC_PinGroupData* group_data = (SAC_PinGroupData*)(*group_list)[pgid - EV_GROUP_START].dref();
  if (group_data)
    {
      
      if (IS_PIN(new_pgid) && (group_data->ElementOf(new_pgid) == FALSE))
	group_data->AddPin(new_pgid);
      else
	{
	  SAC_Pgid newpins(new_pgid);
	  int num_pins;
	  int* pin_list = newpins.GetPinList(num_pins);
	  for (int pin_index = 0; pin_index < num_pins; pin_index++)
	    if (group_data->ElementOf(pin_list[pin_index]) == FALSE)
	      group_data->AddPin(pin_list[pin_index]);
	}
    }
}

//----------------------------------------------------------
// Removes the pin/pins that are contained in the object that
// the sepecified pgid represents.
//----------------------------------------------------------
void SAC_PinGroup::
Remove(int rpgid)
  
{
  // only valid if this pgid is for a pin group and the new pin is a valid
  // pin or pin list.
  if ((pgid < EV_GROUP_START) || (IS_PIN(rpgid)== FALSE && IS_PGID(rpgid)== FALSE)) return;

  VirtVPtrArray* group_list = SAC_TestProg::GetPinGroupDataList();
  SAC_PinGroupData* group_data = (SAC_PinGroupData*)(*group_list)[pgid - EV_GROUP_START].dref();
  if (group_data)
    {
      if (IS_PIN(rpgid))
	group_data->DelPin(rpgid);
      else
	{
	  SAC_Pgid newpins(rpgid);
	  int num_pins;
	  int* pin_list = newpins.GetPinList(num_pins);
	  for (int pin_index = 0; pin_index < num_pins; pin_index++)
	      group_data->DelPin(pin_list[pin_index]);
	}
    }
}

  
  

//==================================================================
// SAC_PinGroupData - This class contains the the list of pins that are 
// in the group and the pgid that represents this pin group. 
//==================================================================


//----------------------------------------------------------
// Creates an empty pin group data object. Allocates a pgid
// for the group of pins, group of pins is intially emtpy.
//----------------------------------------------------------
SAC_PinGroupData::
SAC_PinGroupData():
  pgid(-1),
  number_of_pins(0),
  pin_list(BASE_SHMINFO, -1)
  
{
   VirtVPtrArray* pin_groups = SAC_TestProg::GetPinGroupDataList();
   int group_id = pin_groups->FindEmpty();
   (*pin_groups)[group_id] = (void*)this;
   pgid = INDEX_TO_PGID(group_id);
}

//----------------------------------------------------------
// Destructor
//----------------------------------------------------------
SAC_PinGroupData::
~SAC_PinGroupData()
  
{
  // reset the PinGroupList pointer for this pgid. The data is
  // no longer used.

   VirtVPtrArray* pin_groups = SAC_TestProg::GetPinGroupDataList();
   int group_id = PGID_TO_INDEX(pgid);
   (*pin_groups)[group_id] = NULL;
}

//----------------------------------------------------------
// Returns the Pgid that represents this group of pins.
//----------------------------------------------------------
SAC_Pgid SAC_PinGroupData::
GetPgid()
  
{
  return pgid;
}

//----------------------------------------------------------
// Returns the number of pins in this pin group.
//----------------------------------------------------------
int SAC_PinGroupData::
NumPins()
  
{
  return number_of_pins;
}

//----------------------------------------------------------
// Returns a list of the pins contained in this group. Also
// returns the number of pins.
//----------------------------------------------------------
int* SAC_PinGroupData::
GetPinList(int& num_pins)
  
{
  num_pins = number_of_pins;
  return pin_list.GetArray();
}
  
//----------------------------------------------------------
// Adds the pin/pins that are contained in the object that
// the sepecified pgid represents.
//----------------------------------------------------------
void SAC_PinGroupData::
AddPin(int apgid)
  
{
  if (IS_PIN(apgid))
    {
      pin_list[number_of_pins] = apgid;
      number_of_pins++;
    }
}

//----------------------------------------------------------
// Removes the pin/pins that are contained in the object that
// the sepecified pgid represents.
//----------------------------------------------------------
void SAC_PinGroupData::
DelPin(int id)
  
{
  int index = pin_list.FindValue(id);
  if (index  != -1)
    {
      pin_list.Squeeze (index);
      number_of_pins--;
    }
}

//----------------------------------------------------------
// Clears the contents of the pin group.
//----------------------------------------------------------
void SAC_PinGroupData::
Clear()
{
  pin_list.Zap();
  number_of_pins = 0;
}


//----------------------------------------------------------
// Returns true if the pgid specified is contained in the
// pin group. Note: the pgid must represent only a single pin.
// if it does not FALSE will be returned.
//----------------------------------------------------------
boolean SAC_PinGroupData::
ElementOf(int epgid)
  
{
  boolean elementof = FALSE;
  int* pins = pin_list.GetArray();
  for (int index = 0; index < number_of_pins; index++) 
    if (pins[index] == epgid)
      {
	elementof = TRUE;
	break;
      }

  return elementof;
}
  



//==================================================================
// SAC_Pgid - This class contains an integer that is used to 
// represent an SAC_Pin or SAC_PinGroup and methods to access
// the data contained in these object. This class is a replacement
// for the EV_Pgid class. It contains the subset of the methods
// that are needed for the stand alone pattern compiler.
//==================================================================

//----------------------------------------------------------
// Create an empty pgid
//----------------------------------------------------------
SAC_Pgid::
SAC_Pgid ():
  pgid_index (-1)
  
{
}

//----------------------------------------------------------
// Creates a Pgid with the specified id.
//----------------------------------------------------------
SAC_Pgid::
SAC_Pgid (int id):
  pgid_index(id)
  
{
}
  
//----------------------------------------------------------
// Copy constructor, creates a pgid from and another pgid.
//----------------------------------------------------------
SAC_Pgid::
SAC_Pgid (const SAC_Pgid  &p_id):
  pgid_index(p_id.pgid_index)
  
{
}

//----------------------------------------------------------
// Allocates PinGroupData which will be used to contain a
// list of pins and sets the id for the object. This method 
// should be called when you need to create a pgid that contains 
// a list of pins.
//----------------------------------------------------------
void SAC_Pgid::
Allocate()
  
{
   VirtVPtrArray* pin_groups = SAC_TestProg::GetPinGroupDataList();
   SAC_PinGroupData* group_data = new SAC_PinGroupData();
   pgid_index = (int)group_data->GetPgid();
}

//----------------------------------------------------------
// Removes the PinGroup data and resets the id.
//----------------------------------------------------------
void SAC_Pgid::
Deallocate()
  
{
  if (Valid() == FALSE) return;

  VirtVPtrArray* pin_groups = SAC_TestProg::GetPinGroupDataList();
  int group_id = PGID_TO_INDEX(pgid_index);
  SAC_PinGroupData* group_data = (SAC_PinGroupData*)(*pin_groups)[group_id].dref();
  delete group_data;
  pgid_index = -1;
}

//----------------------------------------------------------
// Clears the contents of the pin group.
//----------------------------------------------------------
void SAC_Pgid::
Clear()
{
  SAC_PinGroupData* group_data = GetData();
  if (group_data)
    group_data->Clear();
}
    
//----------------------------------------------------------
// Returns TRUE if this pgid contains a single pin.
//----------------------------------------------------------
boolean SAC_Pgid::
IsPin() const
  
{
  return IS_PIN(pgid_index);
}

//----------------------------------------------------------
// Returns TRUE if this pgid contains a group of pins.
//----------------------------------------------------------
boolean SAC_Pgid::
IsGroup() const
  
{
  return IS_PGID(pgid_index);
}

//----------------------------------------------------------
// Returns TRUE if the data in the pgid is valid.
//----------------------------------------------------------
boolean SAC_Pgid::
Valid() const
  
{
  return (IS_PIN(pgid_index) || IS_PGID(pgid_index));
}
  
//----------------------------------------------------------
// Convert the pgid to an int.
//----------------------------------------------------------
SAC_Pgid::
operator int() const
  
{
  return pgid_index;
}

//----------------------------------------------------------
// Sets this pgid equal to the specified pgid.
//----------------------------------------------------------
SAC_Pgid& SAC_Pgid::
operator=(const SAC_Pgid &opgid)
{
  pgid_index = opgid.pgid_index;
  return *this;
}

//----------------------------------------------------------
// returns true if the contents of this pgid is the same as
// the specified pgid.
//----------------------------------------------------------
boolean SAC_Pgid::
operator==(const SAC_Pgid &opgid) const
  
{
  boolean rval = FALSE;
  if (IS_PGID(pgid_index) && IS_PGID(opgid))
    {
      
      // check to see if the pin groups are the same or not
      int num_pins, onum_pins;
      int* pinlist = GetPinList(num_pins);
      int* opinlist = opgid.GetPinList(onum_pins);
      if (num_pins == onum_pins)
	{
	  for (int pin_index = 0; pin_index < num_pins; pin_index++)
	    {
	      int opin_index = 0;
	      for ( opin_index = 0; opin_index < onum_pins && opinlist[opin_index] != pinlist[pin_index]; opin_index++);
	      if (opinlist[opin_index] != pinlist[pin_index])
		return FALSE;
	    }

	  // all the pins in this pgid are in the other pgid also.
	  rval = TRUE;
	}
    }
  else
    {
      if (IS_PIN(pgid_index) && IS_PIN(opgid))
	rval = boolean(pgid_index == (int)opgid);
      else if (pgid_index == -1 && (int)opgid == -1)
	rval = TRUE;
    }

  return rval;
}

//----------------------------------------------------------
// returns true if the contents of this pgid is a subset
// of the specified pgid.
//----------------------------------------------------------
boolean SAC_Pgid::
operator <=(const SAC_Pgid &pgid) const
  
{
  boolean rval = TRUE;
  // is this passed in pgid a pin group
  if (IS_PGID(pgid))
    {
      // is this pgid a pin
      if (IS_PIN(pgid_index))
	return pgid.ElementOf(pgid_index);
      else
	{
	  // this pgid is a pin group, check to make sure
	  // that all the pins in this pgid are also defined
	  // in the passed in pgid.
	  int num_pins;
	  int* pinlist = GetPinList(num_pins);

	  for (int ii = 0; ii < num_pins; ii++)
	    {
	      if (pgid.ElementOf(pinlist[ii]) == FALSE)
		{
		  rval = FALSE;
		  break;
		}
	    }
	}
    }
  else
    {
      return (pgid_index == static_cast<int>(pgid));
    }

  return rval;
}

//----------------------------------------------------------
// returns true if the contents of this pgid are not the same as
// the specified pgid.
//----------------------------------------------------------
boolean SAC_Pgid::
operator!=(const SAC_Pgid &pgid) const
  
{
  return !operator==(pgid);
}
    

//----------------------------------------------------------
// Copy the contents of the supplied pgid to this pgid.
//----------------------------------------------------------
SAC_Pgid SAC_Pgid::
Copy(const EV_Pgid& from_id)
{
  SAC_PinGroupData *group_data = GetData();
  if (IS_PGID(pgid_index))
    {
      Clear();

      if (IS_PIN(from_id))
	{
	  group_data->AddPin(from_id);
	}
    else
      {

	// this pgid is a pin group, check to make sure
	// that all the pins in this pgid are also defined
	// in the passed in pgid.
	int num_pins;
	int* pinlist = from_id.GetPinList(num_pins);

	for (int ii = 0; ii < num_pins; ii++)
	  group_data->AddPin (pinlist[ii]);
      }

    return *this;
    }
  else
    return SAC_Pgid();
    
}


//----------------------------------------------------------
// Removes the specified pgid from the list of pins and returns
// the pgid for the new group.
//----------------------------------------------------------
SAC_Pgid SAC_Pgid::
DifferenceEquals(const EV_Pgid& opgid) const
  
{
  if (IS_PGID(pgid_index))
    {
      SAC_PinGroupData *group_data = GetData();
      int numpins;
      int* pinlist = group_data->GetPinList(numpins);
      if (IS_PGID(opgid))
	{
	  SAC_PinGroupData *ogroup_data = opgid.GetData();
	  int onumpins;
	  int* opinlist = ogroup_data->GetPinList(onumpins);

	  // remove the pins in the other pgid from this pgid.
	  for (int oindex = 0; oindex < onumpins; oindex++)
	    {
	      for (int index = 0; index < numpins; index++)
		if (pinlist[index] == opinlist[oindex])
		  {
		    group_data->DelPin(pinlist[index]);
		    pinlist = group_data->GetPinList(numpins);
		    break;
		  }
	    }
	}
      else
	if (IS_PIN(opgid))
	  {
	    for (int index = 0; index < numpins; index++)
	      if (pinlist[index] == (int)opgid)
		{
		  group_data->DelPin(pinlist[index]);
		  break;
		}
	  }
    }
  else
    return SAC_Pgid();

  return pgid_index;
}


//----------------------------------------------------------
// Merges the pins in the list specified into this SAC_Pgid 
// and returns the merged pgid.
//----------------------------------------------------------
SAC_Pgid SAC_Pgid::
MergePinList(int num_pins, int *pin_list) const

{
  if ((IS_PGID(pgid_index)) && num_pins > 0)
    {
      SAC_PinGroupData* group_data = GetData();
      for (int ii = 0; ii < num_pins; ii++)
	{
	  if (IS_PIN (pin_list[ii]) && (group_data->ElementOf(pin_list[ii]) == FALSE))
	    group_data->AddPin (pin_list[ii]);
	}
      return pgid_index;
    }
  else
    return SAC_Pgid();
}


//----------------------------------------------------------
// Determines whether the pin(s) of the the specified pgid
// (which may represent a pin or pingroup) are both in
// compatible order with and are a subset of the this pgid.
// Returns true when in compatible order and false otherwise.
//----------------------------------------------------------
boolean SAC_Pgid::
CompatibleOrder (const EV_Pgid &other) const
{
    boolean rval = TRUE;

    if (IS_PGID (*this))
    {
        int num_pins = 0;
        int* pins = GetPinList(num_pins);

        if (IS_PGID (other))
        {
            int num_other_pins = 0;
            int* other_pins = other.GetPinList(num_other_pins);

            int pin_idx = 0;
            int other_pin_idx = 0;

            for (; pin_idx < num_pins; pin_idx++)
            {
                if (other_pins[other_pin_idx] == pins[pin_idx])
                    break;  // Aligned of potential matching sections of first_pins and second_pins has been achieved
            }

            for (; (pin_idx < num_pins) && (other_pin_idx < num_other_pins); pin_idx++, other_pin_idx++)
            {
                if (other_pins[other_pin_idx] != pins[pin_idx])
                    break;  // The aligned sections do not match (second pins not in compatible order with first_pins)
            }

            if (other_pin_idx != num_other_pins)
                rval = FALSE;  // Aligned sections of first_pins and second_pins to not match, or second_pins is not a subset of first_pins
        }
        else if (IS_PIN(other))
            rval = ElementOf(other);
    }
    else if (IS_PIN (*this) && (other != *this))
        rval = FALSE;

    return rval;
}

//----------------------------------------------------------
// Determines whether the pin(s) of the specified pgid intersect
// with the pin(s) of this pgid. Returns true when there is
// at least one intersecting pin between the 2 pgids or false
// when an intersection is not found.
//----------------------------------------------------------
boolean SAC_Pgid::
HasIntersection(const EV_Pgid& id) const
{
    if (IS_PGID (id))
    {
        if (IS_PGID (*this))
        {

            int num_pins = 0;
            int* pins = GetPinList(num_pins);

            for (int pin_idx = 0; pin_idx < num_pins; pin_idx++)
            {
                if (id.ElementOf(pins[pin_idx]))
                    return TRUE;
            }
        }
        else if (id.ElementOf(*this))
            return TRUE;
    }
    else if (IS_PIN (id))
    {
        if (IS_PGID (*this))
        {
            if (ElementOf (id))
                return TRUE;
        }
        else if (id == *this)
            return TRUE;
    }

    return FALSE;
}



//----------------------------------------------------------
// Returns a pointer to the pin group data class which contains
// the pin list. If the pgid contains only a single pin this
// method will return NULL
//----------------------------------------------------------
SAC_PinGroupData* SAC_Pgid::
GetData() const
  
{
  if (IS_PGID(pgid_index))
    {
      VirtVPtrArray* pin_groups = SAC_TestProg::GetPinGroupDataList();
      int group_id = PGID_TO_INDEX(pgid_index);
      SAC_PinGroupData* group_data = (SAC_PinGroupData*)(*pin_groups)[group_id].dref();
      return group_data;
    }
  return NULL;
}
  
//----------------------------------------------------------
// Returns a pointer to the pin group class which contains
// the pin list. If the pgid contains only a single pin this
// method will return NULL
//----------------------------------------------------------
SAC_PinGroup* SAC_Pgid::
GetPinGroup() const
  
{
  if (IS_PGID(pgid_index))
    {
      VirtVPtrArray* pin_groups = SAC_TestProg::GetPinGroupList();
      int group_id = PGID_TO_INDEX(pgid_index);
      SAC_PinGroup* group = (SAC_PinGroup*)(*pin_groups)[group_id].dref();
      return group;
    }
  return NULL;
}


//----------------------------------------------------------
// Returns true if the pgid specified is contained in the
// pin group. Note: the pgid must represent only a single pin.
// if it does not FALSE will be returned.
//----------------------------------------------------------
int SAC_Pgid::
ElementOf(int element) const
  
{
  int rval = FALSE;
  if (IS_PGID (pgid_index) && IS_PIN (element))
    {
      EV_PinGroupData *group = GetData();
      rval =  group->ElementOf(element);
    }
  return rval;
}

//----------------------------------------------------------
// Returns the number of pins in this pin group.
//----------------------------------------------------------
int SAC_Pgid::
NumPins() const
  
{
  if (IS_PGID(pgid_index))
    {
      EV_PinGroupData *group = GetData();
      return group->NumPins();
    }
  return 0;
}


//----------------------------------------------------------
// Returns the Name of the pin that is represented by this 
// pgid. 
//----------------------------------------------------------
const char* SAC_Pgid::
GetName() const
  
{
  if (IS_PGID(pgid_index))
    {
      int group_id = PGID_TO_INDEX(pgid_index);
      VirtVPtrArray* pin_groups = SAC_TestProg::GetPinGroupList();
      SAC_PinGroup* group_data = (SAC_PinGroup*)(*pin_groups)[group_id].dref();
      if (group_data)
	return group_data->GetName();
    }
  else
    {
      VirtVPtrArray* pinlist = SAC_TestProg::GetPinList();
      SAC_Pin* pin = (SAC_Pin*)(*pinlist)[pgid_index].dref();
      if (pin != NULL)
	return pin->GetName();
    }  
  
  return NULL;
}
  

//----------------------------------------------------------
// Returns the Pgid given the pin name.
//NameToPin(char *name)
//----------------------------------------------------------
SAC_Pgid SAC_Pgid::
NameToPgid(const char* name)
  
{
  SAC_BaseObject* sym = SAC_Find(name);
  if (sym != NULL)
    {
      sac_type sym_type = sym->GetType();
      switch (sym_type) {
      case SAC_PIN_GROUP:
	{
	  // type cast to a pin_group object and get the pgid.
	  SAC_PinGroup* pin_group = (SAC_PinGroup*)sym;
	  return pin_group->GetPgid();
	}
      case SAC_PIN:
	{
	  // type cast to a pin_group object and get the pgid.
	  SAC_Pin* pin = (SAC_Pin*)sym;
	  return pin->GetPgid();
	}
      }
    }

  return SAC_Pgid();
}

static int evp_single_pin;
			// this is a kludge so that if the pgid passed in is
			// actually a single pin, the address of evp_single_pin
			// is returned, and size is set to 1 

//----------------------------------------------------------
// Returns the list of pins, and the size of the list
//----------------------------------------------------------
int* SAC_Pgid::
GetPinList(int &size) const
  
{
  size = 0;
  if (IS_PIN (pgid_index))
    {
	evp_single_pin = pgid_index;
	size = 1;
	return (&evp_single_pin);
    }
  else if (IS_PGID(pgid_index))
    {
      EV_PinGroupData *group = GetData();
      int* pinlist = group->GetPinList(size);
      return pinlist;
    }

  return NULL;
}

//----------------------------------------------------------
// Returns the value of the largest Pgid in the list.
//----------------------------------------------------------
SAC_Pgid SAC_Pgid::
Largest() const
  
{

  if (IS_PGID(pgid_index))
    {
      EV_PinGroupData *group = GetData();
      int size;
      int* pinlist = group->GetPinList(size);
      int largest = -1;
      for (int index = 0; index < size; index++)
	{
	  if (pinlist[index] > largest)
	    largest = pinlist[index];
	}

      return SAC_Pgid(largest);
    }


  return SAC_Pgid();
}

//----------------------------------------------------------
// Returns the specified pin in the pin list. If this pgid
// does not contain a group -1 will be returned.
//----------------------------------------------------------
int SAC_Pgid::
GetPin(int which) const
{
    int  numpins = 0;
    int* pinlist = GetPinList(numpins);
    int  pin = -1;

    if ((which >= 0) && (which < numpins))
        pin = pinlist[which];

    return pin;
}

//----------------------------------------------------------
// DebugDump(FILE *file, int indent) const
//----------------------------------------------------------
void SAC_Pgid::
DebugDump(FILE * file, int indent) const
  
{
  fprintf (file, "%sSAC_Pgid %s (%d)\n", EV_NS(BaseVirtObject::Indent(indent)), EV_NS(GetName()), pgid_index);

  if (IS_PGID(pgid_index))
    {
      int numpins;
      SAC_PinGroupData *group_data = GetData();
      int* pinlist = group_data->GetPinList(numpins);
      for (int index = 0; index < numpins; index++)
	{
	  SAC_Pgid pin = pinlist[index];
	  pin.DebugDump(file, indent+1);
	}
    }
}
  



// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
