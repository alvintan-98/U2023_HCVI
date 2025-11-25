/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

// 
// The classes declared here provide access to the calibration data
// for one THCTL board through the Unison XML infrastructure
// 

#include <list>
#include "corelib/caldata/CalData.h"

namespace UTL {

typedef enum {
   // The enum constants are used as array indices.
   // Do not change their values.
   positive = 0,
   negative = 1,
   NUM_CAL_POLARITIES = 2
} CalPolarity;

typedef enum {
   THCTL_I_RANGE_10_uA = 0,
   THCTL_I_RANGE_100_uA = 1,
   THCTL_I_RANGE_1_mA = 2,
   THCTL_I_RANGE_10_mA = 3,
   THCTL_I_RANGE_100_mA = 4,
   NUM_THCTL_I_RANGES = 5,
   THCTL_I_RANGE_UNKNOWN = NUM_THCTL_I_RANGES
} THCTL_I_RANGES;

// This array contains Nominal / ideal values for the THCTL reference
// resistors.  The values themselves are defined in ThctlBoardCalData.cpp,
// because, as any self-respecting programmer knows, it is bad practice to
// allocate storage in a header file.
extern double THCTL_RESISTORS_NOMINAL[NUM_THCTL_I_RANGES];

// This array contains the max (absolute value) current for each range.
// See also comment for THCTL_RESISTORS_NOMINAL[].
extern double THCTL_I_RANGE_VALUES[NUM_THCTL_I_RANGES];

};

namespace UTL {
class ThctlBoardCalData : public LTXC::Core::CalData
{
public:

  // compose file name, based on chan #.  Slot # is more appropriate for
  // THCTL.
  virtual std::string FilePath (int slot);

  // temporary:
  bool check_thc_busy(int slot);

public:
  // Constructor and destructor
  ThctlBoardCalData()  {};
  virtual ~ThctlBoardCalData()  {};

  void loadFile (int slot, bool isCalibration);		// opens the XML file and parses it.
  void saveFile (int slot);		// writes the data out to new XML file.

  // get board serial number (used in cal file name).
  const std::string getSerialNumber (unsigned int slot);

  bool isSimulating(void);                    // is program running offline?
  bool isCalibrated(unsigned int slot);       // is this THCTL calibrated?

  // What does this do?
  // I think it creates the complete abstract XML document tree, by recursive
  // iteration, and loads default (nominal) cal values into every location in
  // the tree.
  void loadDefault ();


  // An element is either a cal value (int or float), an array of cal values,
  // or a tree in the XML doc containing other elements.  In addition to the
  // cal value itself, it also contains the timestamp, temp, and rev data.
  typedef LTXC::Core::CalData::Element elem;

  // Find a branch (sub-tree) in the XML for a given slot # (board).
  // "branch" returns a R/O element reference, "wr_branch" returns a R/W
  // element reference.  Think of these functions as "get_element" and
  // "get_writable_element".
  const elem & branch (int slot);
  elem & wr_branch (int slot); 

  // Characterizer is a container for software cal values.  It can contain
  // cal values for a single item, an entire channel, or anything in between.
  // It's a layer on top of the CalData elements.  It has additional
  // functionality for moving data to and from the instrument driver.
  class Characterizer
  {
    // Full name of cal value, in the form "FI.Range10uA.pos.gain"
    // This is redundant data, it could actually be obtained from m_name_vec
    // any time it's needed.
    std::string m_full_name;

    // Full name, separated into individual strings, e.g. "FI",
    // "Range10uA", "pos", "gain"
    std::vector<const char *> m_name_vec;
    // ElemType: IValue = integer, Dvalue = double, Branch = an element tree,
    // etc.
    elem::ElemType m_element_type;

    // Create a new element, and use recursive XML tree traversal to place it
    // at the bottom of the sub-tree specified by the vector of names.
    elem & grown_node (elem & root, std::vector < const char *>::iterator it);
  protected:
    // Callbacks that must be implemented in the derived class, descriptions
    // provided there.
    virtual void OnSetDefault (elem & root) = 0;
    virtual void OnGetXML (const elem & root) = 0;
    virtual void OnSetXML (elem & root) const = 0;

  public:
    Characterizer (const char *node, elem::ElemType etype);
    virtual ~Characterizer () {};
    // Write default cal values to the XML doc for a given sub-tree.
    void SetDefault (elem & root);

    // Load the Characterizer data structs from the XML doc.
    void GetXML (const elem & root);
    // Copy the Characterizer data structs to the XML doc.
    void SetXML (elem & root) const;

    // Return the full name of the cal data, including the XML tree path.
    const std::string& get_full_name(void) const { return m_full_name; };

    // Return the full cal data name, with each path component separated into
    // strings.
    //std::vector<const char *> get_name_vector(void) const;
  };

  // Adjuster is for hardware cal values.
  // For Phoenix / THCTL, consider combining adjuster and Characterizer into
  // a single class.
  class Adjuster: public Characterizer
  {
  protected:
     // The derived class must implement this.  It should write cal data to
     // hardware (or driver cache) for a given derived class.
    virtual void OnSetHardware (int slot) = 0;
  public:
    Adjuster (const char *node, elem::ElemType etype);
    virtual ~Adjuster () {};

  };


  // Copy cal data from the XML doc to all Characterizers (i.e. the whole
  // board).
  void GetXML (int slot);
  // Copy cal data for ALL Characterizers (i.e. the whole board / slot) to the
  // XML doc.
  void SetXML (int slot);

  class ForceVoltage: public Adjuster
  {
  protected:
    // Writes member data out to the driver cache (since these are software
    // cal values).  The ForceVoltage class "knows" the names, quantity, and
    // types of its cal data, so it knows how to write them out to the driver.
    virtual void OnSetHardware (int slot);

    // This function creates the bottom level of the abstract XML tree, and
    // writes default values in that part of the tree.  The values come from
    // class member data.
    virtual void OnSetDefault (elem & root);

    // Load Force Voltage cal values from the XML doc into local member data.
    virtual void OnGetXML (const elem & root);
    // Copy Force Voltage cal values from local member data to the XML doc.
    virtual void OnSetXML (elem & root) const;
  public:
    ForceVoltage (void);
    virtual ~ForceVoltage (void) { };

    // Accessors for cal values (aka setters and getters).
    double getGain(CalPolarity polarity) const;
    double getOffset(CalPolarity polarity) const;
    void setGain(CalPolarity polarity, double gain);
    void setOffset(CalPolarity polarity, double offset);

  private:
    // And, here are the actual cal values!
    // There are two of each cal value, because THCTL has different circuits
    // for positive and negative polarity.
    double m_gain  [NUM_CAL_POLARITIES];
    double m_offset[NUM_CAL_POLARITIES];
  };

  class ForceCurrent: public Adjuster
  {
     // For general comments, See class ForceVoltage.
  protected:
    virtual void OnSetHardware (int slot);
    virtual void OnSetDefault (elem & root);
    virtual void OnGetXML (const elem & root);
    virtual void OnSetXML (elem & root) const;
  public:
    ForceCurrent (void);
    virtual ~ForceCurrent (void) { };

    // Accessors for cal values (aka setters and getters).
    double getGain  (CalPolarity polarity, THCTL_I_RANGES range) const;
    double getOffset(CalPolarity polarity, THCTL_I_RANGES range) const;
    void setGain  (CalPolarity polarity, THCTL_I_RANGES range, double gain);
    void setOffset(CalPolarity polarity, THCTL_I_RANGES range, double offset);

  private:
    // There is a gain value for each range, and each polarity.  Likewise for
    // offset.
    double m_gain  [NUM_THCTL_I_RANGES][NUM_CAL_POLARITIES];
    double m_offset[NUM_THCTL_I_RANGES][NUM_CAL_POLARITIES];
  };

  class MeasureVoltage: public Adjuster
  {
     // For general comments, See class ForceVoltage.
  protected:
    virtual void OnSetHardware (int slot);
    virtual void OnSetDefault (elem & root);
    virtual void OnGetXML (const elem & root);
    virtual void OnSetXML (elem & root) const;
  public:
    MeasureVoltage (void);
    virtual ~MeasureVoltage (void) { };

    // Accessors for cal values (aka setters and getters).
    double getGain  (void) const;
    double getOffset(void) const;
    void setGain  (double gain);
    void setOffset(double offset);

  private:
    double m_gain  ;
    double m_offset;
  };

  class Resistors: public Adjuster
  {
     // For general comments, See class ForceVoltage.
  protected:
    virtual void OnSetHardware (int slot);
    virtual void OnSetDefault (elem & root);
    virtual void OnGetXML (const elem & root);
    virtual void OnSetXML (elem & root) const;
  public:
    Resistors (void);
    virtual ~Resistors (void) { };

    // Accessors for cal values (aka setters and getters).
    double getValue(THCTL_I_RANGES range) const;
    void   setValue(THCTL_I_RANGES range, double r);

  private:
    double m_res[NUM_THCTL_I_RANGES];
  };

  //
  // 
public:
  class full_list
  {
  public:
    // sub-class members are declared as public, so the cal program(s) can
    // refer to them by name.  Their member data is private, however, so data
    // integrity is maintained.
    ForceVoltage    m_forceV;
    ForceCurrent    m_forceI;
    MeasureVoltage  m_measureV;
    Resistors       m_resistors;
  private:
    std::list<Characterizer *>  m_czr_list;
    std::list<Adjuster *>       m_adjr_list;
  public:
    full_list (void);
    virtual ~ full_list (void);
    std::list<Characterizer *>  &czr_list  () ;
  } flist;

  // Returns a pointer to the cal class instance.  Used (for example) by the
  // Unison system driver, or the THCTL calibration program.
  static ThctlBoardCalData *GetCalObject(int slot, bool isCalibration);
  full_list         *GetFullList(void);

  // Print out type name for debugging purposes.
  static std::string typeName(elem::ElemType etype);

};  // end class ThctlBoardCalData 
};  // end namespace UTL
