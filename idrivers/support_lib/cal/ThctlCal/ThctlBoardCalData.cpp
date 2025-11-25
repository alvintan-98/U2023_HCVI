//
// ThctlBoardCalData.cxx
// 
// The classes declared here provide access to the calibration data
// for one THCTL board through the Unison XML infrastructure
// 


#include "dev/UnisonDriver.h"
#include "dev/ThctlBoardCalData.h"
#include "core/corelib/caldata/CalFile.h"

#include "core/instrument_generic/generic/Instrument.h"       // LTXC::Core::Resource::Instrument
#include "core/testerbus/manager/TesterBusIf.h"                 // for TesterBusIf().isSimMode()
#include "VFile.hxx"                    // For calpath()


#define DEBUG_PRINT 1
#undef DEBUG_PRINT

using namespace LTXC;
using namespace UTL;
using namespace std;

const char *thctlName = "thctl";
const unsigned int NUM_THCTL_CHANNELS = 1;

// Nominal / ideal values for the THCTL reference resistors.  The values shown
// here won't match the schematic diagram, because there's a divider network
// between the resistors and the cal bus.
double UTL::THCTL_RESISTORS_NOMINAL[NUM_THCTL_I_RANGES] = {
   // TODO:  Find out what the correct resistor values are.
   80000, 10000, 1000, 100, 10
};

// This array contains the max (absolute value) current for each range.
double UTL::THCTL_I_RANGE_VALUES[NUM_THCTL_I_RANGES] = {
   10.0E-6, 100.0E-6, 1.0E-3, 10.0E-3, 100.0E-3
};

// Find a branch (sub-tree) in the XML for a given slot # (board).
// "branch" returns a R/O element reference, "wr_branch" returns a R/W
// element reference.  Think of these functions as "get_element" and
// "get_writable_element".
const ThctlBoardCalData::elem &ThctlBoardCalData::branch (int slot)
{
    // 'slot' is superfluous as an index:  there is a separate cal file for
    // each board / slot.
    int ix = 0;

    const ThctlBoardCalData::elem& e = root()[thctlName][ix]; 
    return e;
}

// Similar to branch(), but returns a read/write element.
ThctlBoardCalData::elem &ThctlBoardCalData::wr_branch (int slot)
{
    int ix = 0;

    ThctlBoardCalData::elem& e = writeAccess()[thctlName][ix]; 
    return e;
}

// open the XML file and parse it.
void ThctlBoardCalData::loadFile (int slot, bool isCalibration)
{
    std::string fname = FilePath(slot);
    FILE *fp = fopen(fname.c_str(), "r");
    struct stat st;
    stat(fname.c_str(), &st);
    if (fp && (st.st_size != 0))
    {
        // File exists; close it, so the CalData software can open it
        // exclusively.
        fclose (fp);
        setContainer(new LTXC::Core::CalFile(fname));
        load();
        GetXML(slot);
#if 0
      // Example code to dump statistics about XML data.
		unsigned int dmyi;
		std::cout<<" Load ran, root="<<root()<<", numtags="<<root().numTags(10,dmyi)<<std::endl;
#endif
    }
    else
    {
        if (! isCalibration) {
        // Do not display the warning if calibration is running:  it's okay
        // for there to be no previous cal file in that case.
        std::cout << "Warning:  Unable to read calibration file:" << std::endl 
            << "    " << fname << std::endl 
            << "for slot: " << slot
            << ".  Proceeding with nominal cal values." << std::endl;
        }
        loadDefault();
    }
#if 0
   // Example code to dump one cal value from the XML data.
	std::cout<<" thctl: "<<root()["thctl"][0]["Resistors.value"][0].getD()<<std::endl;	
#endif
}

// Write the cal data out to a new XML file.
void ThctlBoardCalData::saveFile (int slot)
{
    setContainer(new LTXC::Core::CalFile(FilePath(slot)));
    save();
}


// This function returns instrument serial number as a string, for the
// specified slot.  'slot' must specify a single instrument instance.
// ThctlBoardCalData cannot call the system_phx driver (that would be a
// circular reference), so we must duplicate the serial number logic here.
const std::string ThctlBoardCalData::getSerialNumber(unsigned int slot)
{

   LTXC::Core::HWContext cxt;

   std::ostringstream slotName;
   // Compose slot # as a string, to identify the resource (board) we want to
   // talk to via the TesterBus library.
   slotName << "Slot" << slot;
   const LTXC::Core::Resource       rsrc(slotName.str());
   LTXC::Core::HWContext::ResourcePusher pusher(cxt, rsrc);
   LTXC::Core::Instrument *instr(&rsrc.getInstrument());
   if (! instr) {
      // Empty string means no instrument object found.
      return "";
   }
   const std::string serialNum(instr->getId().serialNum());

   return serialNum;
}

// This function informs the caller whether the THCTL board in the specified
// slot is calibrated (has valid cal data).  If there is a serial number for
// that slot, then the cal file exists, and therefore, it's valid (we do not
// save cal files with failing cal data).
bool ThctlBoardCalData::isCalibrated(unsigned int slot)
{
   bool calibrated = true;

   std::string serial = getSerialNumber(slot);
#if defined(DEBUG_PRINT)
   std::cout << "Serial number = " << serial << std::endl;
#endif
   if ((serial == "") || (serial == "0")) {
      calibrated = false;
   }

   // This logic is similar to that used for loading the Cal file.  If the cal
   // file does not exist, then the board is not calibrated.
   std::string fname = FilePath(slot);
   FILE *fp = fopen(fname.c_str(), "r");
   if (! fp) {
      calibrated = false;
   }
   else {
      fclose (fp);
   }

   return calibrated;
}


std::string ThctlBoardCalData::FilePath (int slot)
{
    char path[2048];
    std::ostringstream buff;
    calpath(path);
    if (LTXC::Core::TesterBusIf().isSimMode() ||
       (getSerialNumber(slot) == "") ||
       (getSerialNumber(slot) == "0")) {
       buff << path << "/Thctl_slot_" << slot << ".xml";
    }
    else {
       buff << path << "/Thctl_SN_" <<  getSerialNumber(slot) << ".xml" ;
    }
#if defined(DEBUG_PRINT)
    cout << "Using cal file:  " << buff.str() << endl;
#endif
    return buff.str();
}



// What does this do?
// I think it creates the complete abstract XML document tree, by recursive
// iteration, and loads default (nominal) cal values into every location in
// the tree.
void ThctlBoardCalData::loadDefault()
{
    using LTXC::Core::CalData;        // for Element
    std::list<Characterizer *>::iterator  it;

    // Obtain a handle to the XML document in memory, with R/W access.
    Element &root = writeAccess();

    for (it = flist.czr_list().begin(); it != flist.czr_list().end(); ++it)
    {
        int j;
        Characterizer *p_czr = *it;   // de-reference the iterator for debugging

        // This creates a new sub-tree that hangs off the existing tree (if
        // any) at thctlName.  The new sub-tree is of type "Table", whatever
        // that is, and we create one sub-tree per channel (just one for
        // THCTL).
        for (j = 0; j < NUM_THCTL_CHANNELS; ++j)  {
#if defined(DEBUG_PRINT)
            std::cout << "create node for " << p_czr->get_full_name()
               <<  " of type Table, and channel " << j << "." 
               << std::endl;
#endif
            p_czr->SetDefault(root.create(thctlName, Element::Table).create(j)); 
        }
    }
}


// Here are the first actual THCTL-specific classes for cal data.  Everything
// previous is framework, base classes, etc.
ThctlBoardCalData::ForceVoltage::ForceVoltage(void)
 : Adjuster("ForceVoltage", elem::Branch)
{
    // Initialize the cal values member data to nominal (default).
    // Iterate through enum CalPolarity using an int.
    for (unsigned int p=0; p<2; p++) {
        setGain(static_cast<CalPolarity>(p), 1.0);
        setOffset(static_cast<CalPolarity>(p), 0.0);
    }
}

// Constructor for IForce cal data.
// See ForceVoltage::ForceVoltage for further comments.
ThctlBoardCalData::ForceCurrent::ForceCurrent(void)
 : Adjuster("ForceCurrent", elem::Branch)
{
    // Initialize the cal values member data to nominal (default).
    for (unsigned int r=0; r < NUM_THCTL_I_RANGES; r++) {
       for (unsigned int p=0; p < 2; p++) {
           setGain(static_cast<CalPolarity>(p),
                 static_cast<THCTL_I_RANGES>(r), 1.0);
           setOffset(static_cast<CalPolarity>(p),
                 static_cast<THCTL_I_RANGES>(r), 0.0);
       }
    }
}

// Constructor for Vmeas cal data.
// See ForceVoltage::ForceVoltage for further comments.
ThctlBoardCalData::MeasureVoltage::MeasureVoltage(void)
 : Adjuster("MeasureVoltage", elem::Branch)
{
    // Initialize the cal values member data to nominal (default).
    setGain(1.0);
    setOffset(0.0);
}

// Constructor for resistor cal data.
// See ForceVoltage::ForceVoltage for further comments.
ThctlBoardCalData::Resistors::Resistors(void)
 : Adjuster("Resistors", elem::Branch)
{
    // Initialize the cal values member data to nominal (default).
    // Iterate through enum CalPolarity using an int.
    for (unsigned int r=0; r < NUM_THCTL_I_RANGES; r++) {
        setValue(static_cast<THCTL_I_RANGES>(r), THCTL_RESISTORS_NOMINAL[r]);
    }
}

// Following are the set and get functions for class member data, for all the
// THCTL nested cal data classes.  Using member functions to access the
// private member data allows us to enforce array bounds checking.
//
// The functions are grouped with all "getGain" functions together, then all
// "getOffset" functions, etc.  This is done strictly for software
// maintainaibility; the compiler doesn't care.

// getGain

double ThctlBoardCalData::ForceVoltage::getGain(CalPolarity polarity) const
{
    if ((polarity < UTL::positive) || (polarity > UTL::negative)) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Array index out of bounds (FV polarity).", NO_SITES, UTL_VOID, __FILE__, __LINE__);
      return 1.0;
    }

    return m_gain[polarity];
}

double ThctlBoardCalData::ForceCurrent::getGain(CalPolarity polarity, THCTL_I_RANGES range) const
{
    if ((polarity < UTL::positive) || (polarity > UTL::negative)) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Array index out of bounds (FI polarity).", NO_SITES, UTL_VOID, __FILE__, __LINE__);
      return 1.0;
    }
    if ((range < UTL::THCTL_I_RANGE_10_uA) || (range > UTL::THCTL_I_RANGE_100_mA)) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Array index out of bounds (FI range).", NO_SITES, UTL_VOID, __FILE__, __LINE__);
      return 1.0;
    }

    return m_gain[range][polarity];
}

double ThctlBoardCalData::MeasureVoltage::getGain() const
{
    return m_gain;
}

double ThctlBoardCalData::Resistors::getValue(THCTL_I_RANGES range) const
{
    if ((range < UTL::THCTL_I_RANGE_10_uA) || (range > UTL::THCTL_I_RANGE_100_mA)) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Array index out of bounds (resistor value).", NO_SITES, UTL_VOID, __FILE__, __LINE__);
      return 0.0;
    }
    return m_res[range];
}

// getOffset

double ThctlBoardCalData::ForceVoltage::getOffset(CalPolarity polarity) const
{
    if ((polarity < UTL::positive) || (polarity > UTL::negative)) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Array index out of bounds (FV polarity).", NO_SITES, UTL_VOID, __FILE__, __LINE__);
      return 1.0;
    }

    return m_offset[polarity];
}

double ThctlBoardCalData::ForceCurrent::getOffset(CalPolarity polarity, THCTL_I_RANGES range) const
{
    if ((polarity < UTL::positive) || (polarity > UTL::negative)) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Array index out of bounds (FI polarity).", NO_SITES, UTL_VOID, __FILE__, __LINE__);
      return 0.0;
    }
    if ((range < UTL::THCTL_I_RANGE_10_uA) || (range > UTL::THCTL_I_RANGE_100_mA)) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Array index out of bounds (FI range).", NO_SITES, UTL_VOID, __FILE__, __LINE__);
      return 0.0;
    }

    return m_offset[range][polarity];
}

double ThctlBoardCalData::MeasureVoltage::getOffset() const
{
    return m_offset;
}

// setGain

void ThctlBoardCalData::ForceVoltage::setGain(
   CalPolarity polarity, double gain)
{
    if ((polarity < UTL::positive) || (polarity > UTL::negative)) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Array index out of bounds (FV polarity).", NO_SITES, UTL_VOID, __FILE__, __LINE__);
      return;
    }
    
    m_gain[polarity] = gain;
}

void ThctlBoardCalData::ForceCurrent::setGain(
   CalPolarity polarity, THCTL_I_RANGES range, double gain)
{
    if ((polarity < UTL::positive) || (polarity > UTL::negative)) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Array index out of bounds (FI polarity).", NO_SITES, UTL_VOID, __FILE__, __LINE__);
      return;
    }
    if ((range < UTL::THCTL_I_RANGE_10_uA) || (range > UTL::THCTL_I_RANGE_100_mA)) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Array index out of bounds (FI range).", NO_SITES, UTL_VOID, __FILE__, __LINE__);
      return;
    }
    
    m_gain[range][polarity] = gain;
}

void ThctlBoardCalData::MeasureVoltage::setGain(double gain)
{
    m_gain = gain;
}

void ThctlBoardCalData::Resistors::setValue(
   THCTL_I_RANGES range, double value)
{
    if ((range < UTL::THCTL_I_RANGE_10_uA) || (range > UTL::THCTL_I_RANGE_100_mA)) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Array index out of bounds (FI range).", NO_SITES, UTL_VOID, __FILE__, __LINE__);
      return;
    }
    
    m_res[range] = value;
}

// setOffset

void ThctlBoardCalData::ForceVoltage::setOffset(
   CalPolarity polarity, double offset)
{
    if ((polarity < UTL::positive) || (polarity > UTL::negative)) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Array index out of bounds (FV polarity).", NO_SITES, UTL_VOID, __FILE__, __LINE__);
      return;
    }
    
    m_offset[polarity] = offset;
}

void ThctlBoardCalData::ForceCurrent::setOffset(
   CalPolarity polarity, THCTL_I_RANGES range, double offset)
{
    if ((polarity < UTL::positive) || (polarity > UTL::negative)) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Array index out of bounds (FI polarity).", NO_SITES, UTL_VOID, __FILE__, __LINE__);
      return;
    }
    if ((range < UTL::THCTL_I_RANGE_10_uA) || (range > UTL::THCTL_I_RANGE_100_mA)) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Array index out of bounds (FI range).", NO_SITES, UTL_VOID, __FILE__, __LINE__);
      return;
    }
    
    m_offset[range][polarity] = offset;
}

void ThctlBoardCalData::MeasureVoltage::setOffset(double offset)
{
    m_offset = offset;
}

// This function creates the bottom level of the abstract XML tree, and
// writes default values in that part of the tree.  The values come from
// class member data.
// Kurt says yes, we do need to store data in the derived class, as well as in
// the XML.
void ThctlBoardCalData::ForceVoltage::OnSetDefault(elem &root)
{
                                      // data[], sizeof(data), "take"
    LTXC::Cosmos::ConstArrayOfDouble  cad_gain  (m_gain,   2, false);
    LTXC::Cosmos::ConstArrayOfDouble  cad_offset(m_offset, 2, false);

#if defined(DEBUG_PRINT)
    std::cout << "create node for " << root.name() << ".gain" 
       <<  " of type DArray." << std::endl;
#endif
    root.create("gain",   elem::DArray).setDefault(cad_gain   );   // 1.0
    root.create("offset", elem::DArray).setDefault(cad_offset ); // 0.0
}

// See comments for ForceVoltage::OnSetDefault()
void ThctlBoardCalData::ForceCurrent::OnSetDefault(elem &root)
{
    for (unsigned int r=0; r<NUM_THCTL_I_RANGES; r++) {
                                               // data[], sizeof(data), "take"
       LTXC::Cosmos::ConstArrayOfDouble  cad_gain  (m_gain  [r], 2, false);
       LTXC::Cosmos::ConstArrayOfDouble  cad_offset(m_offset[r], 2, false);

#if defined(DEBUG_PRINT)
       std::cout << "create 2 nodes for " << root.name() << ".gain." << r
          << " of type DArray." << std::endl;
#endif
       root.create("gain"  , elem::Table).create(r, elem::DArray).setDefault(cad_gain  );
       root.create("offset", elem::Table).create(r, elem::DArray).setDefault(cad_offset);
    }
}

// See comments for ForceVoltage::OnSetDefault()
void ThctlBoardCalData::MeasureVoltage::OnSetDefault(elem &root)
{
#if defined(DEBUG_PRINT)
    std::cout << "create node for " << root.name() << ".gain" 
       << " of type DValue." << std::endl;
#endif
    root.create("gain",   elem::DValue).setDefault(m_gain  );
    root.create("offset", elem::DValue).setDefault(m_offset);
}

// See comments for ForceVoltage::OnSetDefault()
void ThctlBoardCalData::Resistors::OnSetDefault(elem &root)
{
    for (unsigned int r=0; r<NUM_THCTL_I_RANGES; r++) {

#if defined(DEBUG_PRINT)
       std::cout << "create node for " << root.name() << ".value." << r
          << " of type DValue." << std::endl;
#endif
       root.create("value", elem::Table).create(r, elem::DValue).setDefault(m_res[r]);
    }
}


// Load Force Voltage cal values from the XML doc into local member data.
void ThctlBoardCalData::ForceVoltage::OnGetXML(const elem &root)
{
    // Iterate through enum CalPolarity using an int.
    for (unsigned int p=0; p<2; p++) {
        // getD():  get a double value from the XML document.
        setGain  (static_cast<CalPolarity>(p), root["gain"  ].getD(p));
        setOffset(static_cast<CalPolarity>(p), root["offset"].getD(p));
    }
}

// Load Force Current cal values from the XML doc into local member data.
void ThctlBoardCalData::ForceCurrent::OnGetXML(const elem &root)
{
    // Iterate through enum CalPolarity using an int.
    for (unsigned int r=0; r<NUM_THCTL_I_RANGES; r++) {
       for (unsigned int p=0; p<2; p++) {
           // getD():  get a double value from the XML document.
           // The subscript, if omitted, defaults to 0.
           setGain  (static_cast<CalPolarity>(p),
                 static_cast<THCTL_I_RANGES>(r), root["gain"  ][r].getD(p));
           setOffset(static_cast<CalPolarity>(p),
                 static_cast<THCTL_I_RANGES>(r), root["offset"][r].getD(p));
       }
    }
}

// Load Measure Voltage cal values from the XML doc into local member data.
void ThctlBoardCalData::MeasureVoltage::OnGetXML(const elem &root)
{
     // getD():  get a double value from the XML document.
     setGain  (root["gain"  ].getD());
     setOffset(root["offset"].getD());
}

// Load Measure Voltage cal values from the XML doc into local member data.
void ThctlBoardCalData::Resistors::OnGetXML(const elem &root)
{
     // getD():  get a double value from the XML document.
    for (unsigned int r=0; r<NUM_THCTL_I_RANGES; r++) {
       setValue(static_cast<THCTL_I_RANGES>(r), root["value"][r].getD());
    }
}

// Copy Force Voltage cal values from local member data to the XML doc.
void ThctlBoardCalData::ForceVoltage::OnSetXML (elem &root) const
{
    // Iterate through enum CalPolarity using an int.
    for (unsigned int p=0; p<2; p++) {
#if defined(DEBUG_PRINT)
        double g = getGain  (static_cast<CalPolarity>(p));
        double o = getOffset(static_cast<CalPolarity>(p));
        cout << "Setting Vforce gain   cal data for " << root.keyToken().str() << " polarity " << p << " to value " << g << endl;
        cout << "Setting Vforce offset cal data for " << root.keyToken().str() << " polarity " << p << " to value " << o << endl;
#endif
        // setD():  write a double value to the XML document.  The subscript
        // is the second argument, and if omitted, defaults to 0.
        root["gain"  ].setD( getGain  (static_cast<CalPolarity>(p)), p );
        root["offset"].setD( getOffset(static_cast<CalPolarity>(p)), p );
    }
}

// Copy Force Current cal values from local member data to the XML doc.
void ThctlBoardCalData::ForceCurrent::OnSetXML (elem &root) const
{
    for (unsigned int r=0; r<NUM_THCTL_I_RANGES; r++) {
       for (unsigned int p=0; p<2; p++) {
           double g = getGain  (static_cast<CalPolarity>(p),
                 static_cast<THCTL_I_RANGES>(r));
           double o = getOffset(static_cast<CalPolarity>(p),
                 static_cast<THCTL_I_RANGES>(r));
#if defined(DEBUG_PRINT)
           cout << "Setting Iforce gain   cal data for " << root.keyToken().str() << " range " << r << " polarity " << p << " to value " << g << endl;
           cout << "Setting Iforce offset cal data for " << root.keyToken().str() << " range " << r << " polarity " << p << " to value " << o << endl;
#endif
           // setD():  write a double value to the XML document.  The subscript
           // is the second argument, and if omitted, defaults to 0.
           root["gain"  ][r].setD( g, p );
           root["offset"][r].setD( o, p );
       }
    }
}

// Copy Measure Voltage cal values from local member data to the XML doc.
void ThctlBoardCalData::MeasureVoltage::OnSetXML (elem &root) const
{
    // Iterate through enum CalPolarity using an int.
     double g = getGain  ();
     double o = getOffset();
#if defined(DEBUG_PRINT)
     cout << "Setting Vmeas gain   cal data for " << root.keyToken().str() << " to value " << g << endl;
     cout << "Setting Vmeas offset cal data for " << root.keyToken().str() << " to value " << o << endl;
#endif
     // setD():  write a double value to the XML document.  The subscript
     // is the second argument, and if omitted, defaults to 0.
     root["gain"  ].setD(g);
     root["offset"].setD(o);
}

// Copy cal values from local member data to the XML doc.
void ThctlBoardCalData::Resistors::OnSetXML (elem &root) const
{
    for (unsigned int r=0; r<NUM_THCTL_I_RANGES; r++) {
        double v = getValue  (static_cast<THCTL_I_RANGES>(r));
#if defined(DEBUG_PRINT)
        cout << "Setting resistor cal value for " << root.keyToken().str() << " range " << r << " to value " << v << endl;
#endif
        // setD():  write a double value to the XML document.  The subscript
        // is the second argument, and if omitted, defaults to 0.
        root["value"][r].setD(v);
    }
}


// This function is called OnSetHardware, because that's the name that the
// base class declares.  Since THCTL does not have hardware cal values, this
// function writes the cal values to the Unison system driver.  The
// ForceVoltage class "knows" the names, quantity, and types of its cal data,
// so it knows how to write them out to the driver.
void ThctlBoardCalData::ForceVoltage::OnSetHardware(int slot)
{
    // For THCTL, the Unison physical driver will "reach in" to the cal object
    // (this class), and get the cal values it needs, using getGain() and
    // getOffset() calls.  This avoids redundant copies of the cal data, and
    // creating a whole bunch of additional Unison driver functions to update
    // the redundant data.
}

void ThctlBoardCalData::ForceCurrent::OnSetHardware(int slot)
{
    // See comments for ForceVoltage::OnSetHardware()
}

void ThctlBoardCalData::MeasureVoltage::OnSetHardware(int slot)
{
    // See comments for ForceVoltage::OnSetHardware()
}

void ThctlBoardCalData::Resistors::OnSetHardware(int slot)
{
    // See comments for ForceVoltage::OnSetHardware()
}




// The Characterizer is a base class that maintains data that is never applied
// to hardware.  The derived classes do the actual "apply to hardware," via
// their OnSetHardware() function, or in the case of THCTL, write to the
// driver.
ThctlBoardCalData::Characterizer::Characterizer 
    (const char *nodeName, elem::ElemType etype) : m_element_type(etype),
    m_full_name(nodeName)
{
    //m_element_type = etype;
    //m_full_name = nodeName;
    m_name_vec.push_back (nodeName);
}

// Print out type name for debugging purposes.
std::string ThctlBoardCalData::typeName(elem::ElemType etype)
{
   switch (etype) {
   case CalData::Element::IValue: return "IValue";
   case CalData::Element::IArray: return "IArray";
   case CalData::Element::DValue: return "DValue";
   case CalData::Element::DArray: return "DArray";
   case CalData::Element::Branch: return "Branch";
   case CalData::Element::Table:  return "Table";
   default: return "??";
   }
}

// Create a new element, and use recursive XML tree traversal to place it at
// the bottom of the sub-tree specified by the vector of names.
ThctlBoardCalData::elem &ThctlBoardCalData::Characterizer::grown_node 
    (elem &root, std::vector<const char *>::iterator it)
{
    const char *name = *it++;
    if (m_name_vec.end() == it) {
        // terminal case:  create a leaf node for data, with a specific
        // element type.
#if defined(DEBUG_PRINT)
        std::cout << "creating new terminal node, name = " << name
           << ", type = " << typeName(m_element_type) << std::endl;
#endif
        return root.create(name, m_element_type);
    }
    else {
        // Create a branch in the XML tree, and descend to the next level of
        // the tree.
#if defined(DEBUG_PRINT)
        std::cout << "creating new interior node, name = " << name
           << ", type = implicit." << std::endl;
#endif
        return grown_node(root.create(name), it);
    }
}


void ThctlBoardCalData::Characterizer::SetDefault (elem &root)
{
    OnSetDefault(grown_node(root,m_name_vec.begin()));
}

// Copy XML cal data to the member data for the specified Characterizer.  In
// other words, copy a subset of the board cal data from the XML to local
// member data.
void ThctlBoardCalData::Characterizer::GetXML (const elem &root)
{
    OnGetXML(root[m_full_name.c_str()]);
}

// Copy the member data from a Characterizer to the XML doc.  In other words,
// copy a subset of the local board cal data to the XML doc.
void ThctlBoardCalData::Characterizer::SetXML (elem &root) const
{
    OnSetXML(root[m_full_name.c_str()]);
}


// Copy cal data for ALL Characterizers (i.e. the whole board / slot) to the
// XML doc.  This would typically be done right before calling saveFile().
void ThctlBoardCalData::SetXML (int slot)
{
    using LTXC::Core::CalData;        // for Element
    std::list<Characterizer *>::iterator  it;

    for (it = flist.czr_list().begin(); it != flist.czr_list().end(); ++it)
    {
        Characterizer *p_czr = *it;   // de-reference the iterator for debugging
        // Call SetXML once for each Characterizer (for each subset of the cal
        // data).
        p_czr->SetXML(wr_branch(slot));
    }
}

// Copy cal data from the XML doc to all Characterizers (i.e. the whole
// board).
void ThctlBoardCalData::GetXML (int slot)
{
    //using LTXC::Core::CalData;        // for Element
    std::list<Characterizer *>::iterator  it;

    for (it = flist.czr_list().begin(); it != flist.czr_list().end(); ++it)
    {
        Characterizer *p_czr = *it;   // de-reference the iterator for debugging
        // Call GetXML once for each Characterizer (for each subset of the cal
        // data).
        p_czr->GetXML(branch(slot));
    }
}



// The adjuster extends the characterizer by providing the ability to apply
// its contents to the hardware, or in the case of software-only cals, to the
// driver, or another target.
ThctlBoardCalData::Adjuster::Adjuster 
    (const char *nodeName, elem::ElemType etype)
: Characterizer (nodeName, etype)
{
}



// Constructor for 'full_list' initializes the list of adjusters and
// characterizers, as well as the iterators for those lists.
// The characterizer list also includes all the adjusters, because adjusters
// are derived from czr's.  Apparently, it is up to the diag developer to
// avoid iterating through the same object twice.
ThctlBoardCalData::full_list::full_list(void)
{
    list<Characterizer *>::iterator  czr_itr;
    list<Adjuster *>::iterator       adjr_itr;

    czr_itr = m_czr_list.end();
    m_czr_list.insert(czr_itr, (&m_forceV));
    czr_itr = m_czr_list.end();
    m_czr_list.insert(czr_itr, (&m_forceI));
    czr_itr = m_czr_list.end();
    m_czr_list.insert(czr_itr, (&m_measureV));
    czr_itr = m_czr_list.end();
    m_czr_list.insert(czr_itr, (&m_resistors));

    adjr_itr = m_adjr_list.end();
    m_adjr_list.insert(adjr_itr, &m_forceV);
    adjr_itr = m_adjr_list.end();
    m_adjr_list.insert(adjr_itr, (&m_forceI));
    adjr_itr = m_adjr_list.end();
    m_adjr_list.insert(adjr_itr, (&m_measureV));
    adjr_itr = m_adjr_list.end();
    m_adjr_list.insert(adjr_itr, (&m_resistors));

    // for debugging:  iterate through the list
    for (czr_itr = m_czr_list.begin(); czr_itr != m_czr_list.end(); ++czr_itr)
    {
#if defined(DEBUG_PRINT)
       cout << "(*czr_itr)->full_name = " 
            << (*czr_itr)->get_full_name() << endl;
#endif
    }
    for (adjr_itr = m_adjr_list.begin(); adjr_itr != m_adjr_list.end(); ++adjr_itr)
    {
#if defined(DEBUG_PRINT)
       cout << "(*adjr_itr)->full_name = " 
            << (*adjr_itr)->get_full_name() << endl;
#endif
    }
}

ThctlBoardCalData::full_list::~full_list(void)
{
   m_czr_list.clear();
   m_adjr_list.clear();
}


// This member function returns the Characterizer list to the caller (as the
// function return value).
std::list<ThctlBoardCalData::Characterizer *> &
ThctlBoardCalData::full_list::czr_list() 
{
    return   m_czr_list;
}

// File-global pointer to an instance of this class, ThctlBoardCalData.
// The pointer is used by the GetCalObject() function, as part of the
// singleton pattern.
const unsigned int MAX_NUM_THCTL = 2;
static ThctlBoardCalData *instance[MAX_NUM_THCTL] = {0, 0};

// Returns a pointer to the cal class object.  Used (for example) by the
// Unison system driver.
// 'isCalibration' indicates if a calibration task (program) is running, as
// opposed to checker, verify, or a user program.  If cal is running, it is
// okay for there to be no previous existing cal file.
ThctlBoardCalData *ThctlBoardCalData::GetCalObject(int slot, bool isCalibration)
{
   // Convert THCTL slot # (30 or 62) to instance number (0 or 1), for use as
   // an array index.  Integer division rounds down (e.g. 30/32 == 0).
   unsigned int idx = slot / 32;

   if (idx > MAX_NUM_THCTL) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "THCTL slot number out of bounds.", NO_SITES, UTL_VOID, __FILE__, __LINE__);
      return(0);
   }

   if (instance[idx] == 0) {
      instance[idx] = new ThctlBoardCalData();
      // Load the cal data from file at this time.
      instance[idx]->loadFile(slot, isCalibration);
   }

   return(instance[idx]);
}

ThctlBoardCalData::full_list *
ThctlBoardCalData::GetFullList()
{
   return (&flist);
}
