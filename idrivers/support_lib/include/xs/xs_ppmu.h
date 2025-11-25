#ifndef _XS_PPMU_H_
#define _XS_PPMU_H_

#include <vector>
#include "../ppmu_lib.h"

// Contains information about the instrument the driver will instantiated with.
// All of the varieties of x-series specifications relevant to the ppmu are contained in this struct
// A filled out one of these is passed to the constructor of the XS_PPMU_DRIVER base class


// There are 2^3 (eight) possible fundamental states for the ppmu.  They are all combinations of:
//   - PPMU enabled,
//   - PPMU connected,
//   - DCL connected - on FX1, both PPMU and DCL can be connected to the pin at the same time.  On FX2, only one can.  If both are requested to be connected, the PPMU wins, thus the DCL will be opened.  This is controlled by the Firmware.
// note: as of 2/8/11, this driver ignores DCL connected, letting the digital driver control that relay.
enum XS_PPMU_STATE_BITS {
  PPMUOff       = 0x00000000,            //  ppmucr = EVr_PPMU_DISABLE                      , perly = EVr_PPMU_RELAY_OFF | EVr_MEAS_RELAY_OFF,  VI_DISCONNECTED VI_MODE_VM
  PPMUEnabled   = 0x00000001,            //  ppmucr = EVr_PPMU_ENABLE                       , perly = EVr_PPMU_RELAY_OFF | EVr_MEAS_RELAY_OFF,  unused
  PPMUConnected = 0x00000002,            //  ppmucr = EVr_PPMU_VMEAS_MODE | EVr_PPMU_DISABLE, perly = EVr_PPMU_RELAY_ON  | EVr_MEAS_RELAY_ON ,  VI_CONNECTED    VI_MODE_VM    Voltmeter mode
  // DCLConnected  = 0x00000004,  // not used yet by this driver.  May need to add later if we find it is necessary
  // PPMUConnected | PPMUEnabled  = 0x3, //  ppmucr = EVr_PPMU_ENABLE                       , perly = EVr_PPMU_RELAY_ON  | EVr_MEAS_RELAY_ON ,  VI_CONNECTED    VI_MODE_LOCAL
  MaxPPMUState  = 0x00000007
};


enum PPMU_FORCEI_TASK_VARIANTS {
  PPMU_FORCEI_TASK_DEFAULT          = 0,      // Default Behavior for UTL_VI_TASK
  PPMU_FORCEI_TASK_CLAMPS_DISABLED  = 1,      // Clamps Disabled Variant
  PPMU_FORCEI_TASK_VARIANT_NUM      = 2       // Number of Task Variants (Default + Variant 1 + ... + Variant N)
};

enum PPMU_FORCEI_TASK_CHANGE_VARIANTS {
  PPMU_FORCEI_TASK_MODE_RANGE_UNCHANGED = 0,       // Optimization when mode and range are not changed
  PPMU_FORCEI_TASK_MODE_RANGE_CHANGED   = 1,         // Mode or range has been changed
  PPMU_FORCEI_TASK_CHANGE_VARIANT_NUM   = 2    // Number of task change variants.
};

enum PPMU_INITALIZE_MEASURE_TASK_VARIANTS {
  PPMU_INITIALIZE_MEASURE_TASK_FORCEV = 0,
  PPMU_INITIALIZE_MEASURE_TASK_FORCEI = 1,
  PPMU_INITALIZE_MEASURE_TASK_VARIANT_NUM = 2
};

//There are only 8 registers this driver interacts with.
// PECAL, PEPPCH, PEPPCL, PEPPMUFI, PEPPMUFV, PERLY, PPMUCR, PEPMEM
// PECAL is FMT 16, all others are FMT 1


// The base class for the X-Series Instrument drivers.
// Responsibilities:
//   - Create generic property drivers which can be used by any X-Series instrument
//   - Perform major state changes for the PPMU, PPMUEnabled, PPMUConnected, DCLConnected
//   - Provide BIT_CONFIG functions for the registers associated with the X-Series PPMU
//   - provide a generic function for writing a stage to hardware which any property driver can call
//   - 
class XS_PPMU_DRIVER : public UTL_DRIVER
{
  // work around for problem with const in classes - from Effective C++ #32 - Use enums for integral class constants.
  enum { numPPMUStates = 8 }; // total number of states the PPMU can be in.  Initially defined as 2^3, however, I expect this to grow as we learn more
  enum { MAX_BOARDS = 128 };
  enum { MAX_CHANNELS = XS_NUM_DIGITAL_CHANNELS };
  enum { pinsPerLogicalSlot = 16 };
 public:
  XS_PPMU_DRIVER( PPMU_CONSTANTS *ppmuConstants ); // pass in a set of constants for the type of instrument this object will serve as driver for
  ~XS_PPMU_DRIVER();
  PPMU_DRIVER_UTILITY *ppmuUtil;
  // functions which have pointers to them, thus they must be static
  // should be able to replace most of these with a generic_float_bit_config and a generic_int_bit_config
  // the PEMINH_BIT_CONFIG is more complex so needs to stay
  static void GENERIC_INT_BIT_CONFIG   (const utl_IPinML *pins, PPMU_USER_DATA *userData, PPMU_HW_WRITE_READ *writeRead);
  static void GENERIC_FLOAT_BIT_CONFIG (const utl_IPinML *pins, PPMU_USER_DATA *userData, PPMU_HW_WRITE_READ *writeRead);
  static void PEPPMUFV_BIT_CONFIG      (const utl_IPinML *pins, PPMU_USER_DATA *userData, PPMU_HW_WRITE_READ *writeRead);
  static void PERLY_BIT_CONFIG         (const utl_IPinML *pins, PPMU_USER_DATA *userData, PPMU_HW_WRITE_READ *writeRead);
  static void PECAL_BIT_CONFIG         (const utl_IPinML *pins, PPMU_USER_DATA *userData, PPMU_HW_WRITE_READ *writeRead);
  static void PEPPCH_BIT_CONFIG        (const utl_IPinML *pins, PPMU_USER_DATA *userData, PPMU_HW_WRITE_READ *writeRead);
  static void PEPPCL_BIT_CONFIG        (const utl_IPinML *pins, PPMU_USER_DATA *userData, PPMU_HW_WRITE_READ *writeRead);
  static void PEPPCH_BIT_CONFIG_INT    (const utl_IPinML *pins, PPMU_USER_DATA *userData, PPMU_HW_WRITE_READ *writeRead);
  static void PEPPCL_BIT_CONFIG_INT    (const utl_IPinML *pins, PPMU_USER_DATA *userData, PPMU_HW_WRITE_READ *writeRead);
  static void PEPPMUFI_BIT_CONFIG      (const utl_IPinML *pins, PPMU_USER_DATA *userData, PPMU_HW_WRITE_READ *writeRead);
  static void PPMUCR_BIT_CONFIG        (const utl_IPinML *pins, PPMU_USER_DATA *userData, PPMU_HW_WRITE_READ *writeRead);
  static void PPMUCR_BIT_CONFIG_IRANGE (const utl_IPinML *pins, PPMU_USER_DATA *userData, PPMU_HW_WRITE_READ *writeRead);
  static void PEPMEM_BIT_CONFIG        (const utl_IPinML *pins, PPMU_USER_DATA *userData, PPMU_HW_WRITE_READ *writeRead);
  static void PEMINH_BIT_CONFIG        (const utl_IPinML *pins, PPMU_USER_DATA *userData, PPMU_HW_WRITE_READ *writeRead);
  static void FMT0_INT_BIT_CONFIG      (const utl_IPinML *pins, PPMU_USER_DATA *userData, PPMU_HW_WRITE_READ *writeRead);
  static void PPAV_BIT_CONFIG          (const utl_IPinML *pins, PPMU_USER_DATA *userData, PPMU_HW_WRITE_READ *writeRead);
  static void XS_PPMU_WRITE_FLOAT    (PPMU_HW_WRITE_READ *writeRead);
  static void XS_PPMU_WRITE_INT      (PPMU_HW_WRITE_READ *writeRead);
  static void XS_PPMU_WRITE_INT_SINGLE_VAL(PPMU_HW_WRITE_READ *writeRead);
  static void XS_PPMU_WRITE_INT_FMT0 (PPMU_HW_WRITE_READ *writeRead);
  static void XS_PPMU_READ_FLOAT     (PPMU_HW_WRITE_READ *writeRead);
  static void XS_PPMU_WRITE_INT_CHANS(PPMU_HW_WRITE_READ *writeRead); // writes an array of channels, instead of a utl_IPinML.  Used when the driver needs to iterate throught the utl_IPinML in order to figure out what to do.   Since already iterated through once, save the time required to iterate again.  Instead, simply iterate through a simple array of ints
  //static void XS_PPMU_READ_INT     (PPMU_HW_WRITE_READ *writeRead);
  static utl_IPinML reducePinList(const utl_IPinML *inPins, int registerFormat);
  void createStateChangeHWInteractions(const utl_IPinML *pins, int newState, PPMU_USER_DATA *userData, PPMU_HW_WRITE_READ_LIST *hwInteractionsList);

  
  PPMU_CONSTANTS *constants;
  PPMU_PROPERTIES *properties;
  
  PPMU_REG_INFO *xs_ppmu_PECAL, *xs_ppmu_PEPPCH, *xs_ppmu_PEPPCL, *xs_ppmu_PEPPCH_INT, *xs_ppmu_PEPPCL_INT, *xs_ppmu_PEPPMUFI, *xs_ppmu_PEPPMUFV, *xs_ppmu_PERLY, *xs_ppmu_PERLY_CHANS, *xs_ppmu_PPMUCR, *xs_ppmu_PPMUCR_ONE_VAL, *xs_ppmu_PPMUCR_CHANS, *xs_ppmu_PEPMEM, *xs_ppmu_PEPMEM_READ, *xs_ppmu_PEMINH, *xs_ppmu_PEMINH_ALL_PIN, *xs_ppmu_CBALL, *xs_ppmu_PPAV, *xs_ppmu_PPBUG; // contains information for all of the registers used by this class
  
 protected:
  void Initialize (UTL_DRIVER_MODE driver_mode ); // called by the derived class

  PPMU_HW_WRITE_READ_LIST *stateTable[numPPMUStates][numPPMUStates]; // derived classes can modify these entries for instrument specifics
  PPMU_HW_WRITE_READ_LIST *stateChange; // the list that contains the state changes prior to their being added to the stateTable in the constructor
  
  int HWType;  // Keeps a local copy of the hardware type setting.

 private:
  int resourceArray[numPPMUStates][numPPMUStates][MAX_CHANNELS]; // used by createStateChangeHWInteractions method
  static int getIrangeBits(double currentValue, PPMU_USER_DATA *userData); // gets the bits required to put into the Irange field of the PPMUCR register
  int cardCages;
  int physicalDigitalSlotsPerCardCage;
  int logicalDigitalSlotsPerCardCage;
  int logicalDigitalSlots;
};

// The property classes which actually are required to talk to HW.
// These are called by the global vi driver.  The ::Write method knows how to interact properly with that class
// The global vi driver is in /vobs/idrivers/vi/global_vi.  The class name is GLOBAL_VI_PR_HW_INTERACTION
class XS_PPMU_PR_INITIALIZE_HW: public UTL_PROPERTY_INT_PINML {
 public:   
  XS_PPMU_PR_INITIALIZE_HW (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, XS_PPMU_DRIVER *ppmuDriver);
  ~XS_PPMU_PR_INITIALIZE_HW();
  void	Write (const utl_IPinML& pins, const int& value);
  
  PPMU_USER_DATA *userData;
  PPMU_HW_WRITE_READ_LIST *taskTable[1]; // there is only one way to initialize so far
  PPMU_HW_WRITE_READ_LIST* hwInteractionsList;
  
 private:
  void createLocalHWInteractions(const utl_IPinML *pins, const int& value);
  PPMU_CONSTANTS* constants;
  PPMU_PROPERTIES* properties;
  XS_PPMU_DRIVER* xsPPMUDriver;
  PPMU_STAGES* hwInteractionStages;
  int currentStage; // lets the object keep track of which stage it is on
};

class XS_PPMU_PR_CONNECT_SETUP_HW : public UTL_PROPERTY_STRUCT_PINML {
public:
  XS_PPMU_PR_CONNECT_SETUP_HW (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, XS_PPMU_DRIVER *ppmuDriver);
  ~XS_PPMU_PR_CONNECT_SETUP_HW();
  
  bool	Validate( const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value ) const;
  bool 	Validate( int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value ) const;
  void	Write	( const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value );

  PPMU_USER_DATA *userData;
  PPMU_HW_WRITE_READ_LIST *taskTable[UTL_VI_CONNECT_NUM];
  PPMU_HW_WRITE_READ_LIST* hwInteractionsList;

 private:
  void createLocalHWInteractions(const utl_IPinML *pins, const UTL_GENERIC_STRUCT& value);
  PPMU_CONSTANTS* constants;
  PPMU_PROPERTIES* properties;
  XS_PPMU_DRIVER* xsPPMUDriver;
  PPMU_STAGES* hwInteractionStages;
  int currentStage; // lets the object keep track of which stage it is on
};

class XS_PPMU_PR_FORCEV_SETUP_HW: public UTL_PROPERTY_STRUCT_PINML {
 public:
  XS_PPMU_PR_FORCEV_SETUP_HW (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, XS_PPMU_DRIVER* ppmuDriver);  //add instrument type so can have correct FX1_PPMU_ICLAMP_DIFF_MIN values
  ~XS_PPMU_PR_FORCEV_SETUP_HW();

  PPMU_USER_DATA *userData;
  PPMU_HW_WRITE_READ_LIST* hwInteractionsList;
  PPMU_STAGES* hwInteractionStages;
  
  bool	Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
  bool	Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
  void	Write	 (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
  
 private:
  void createLocalHWInteractions(const utl_IPinML *pins, const UTL_GENERIC_STRUCT& value);
  bool ValidateVForce(const utl_IPinML& pins, const UTL_VI_FORCEV_SETUP_STRUCT& st) const;
  bool ValidateVForceAndRange(const utl_IPinML& pins, const UTL_VI_FORCEV_SETUP_STRUCT& st) const;
  bool ValidateVForceAndRange(int hw_type, int pin_index, const UTL_VI_FORCEV_SETUP_STRUCT& st) const;
  bool ValidateIClamps(const utl_IPinML& pins, const UTL_VI_FORCEV_SETUP_STRUCT& st) const;
  bool ValidateIClamps(int hw_type, int pin_index, const UTL_VI_FORCEV_SETUP_STRUCT& st) const;
  void WriteCache(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

  PPMU_CONSTANTS* constants;
  PPMU_PROPERTIES* properties;
  XS_PPMU_DRIVER* xsPPMUDriver;
  int currentStage; // lets the object keep track of which stage it is on
  // the array which holds the predefined hw interactions for this class. UTL_VI_FORCEV_NUM is in enum TUL_VI_FORCEV_SETUP_TASK in /vobs/idrivers/include/dev/dev/UTLViSupport.h
  PPMU_HW_WRITE_READ_LIST *taskTable[UTL_VI_FORCEV_NUM];
};

class XS_PPMU_PR_MEASURE_INITIALIZE_HW: public UTL_PROPERTY_INT_PINML {
 public:   
  XS_PPMU_PR_MEASURE_INITIALIZE_HW (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, XS_PPMU_DRIVER* ppmuDriver);
  ~XS_PPMU_PR_MEASURE_INITIALIZE_HW();

  PPMU_USER_DATA *userData;
  PPMU_HW_WRITE_READ_LIST* hwInteractionsList;
  PPMU_STAGES* hwInteractionStages;
  
  void	Write (const utl_IPinML& pins, const int& value);
  
 private:
  void createLocalHWInteractions(const utl_IPinML *pins, const int& value);
  PPMU_CONSTANTS* constants;
  PPMU_PROPERTIES* properties;
  XS_PPMU_DRIVER* xsPPMUDriver;
  int currentStage; // lets the object keep track of which stage it is on
  // the array which holds the predefined hw interactions for this class. UTL_VI_FORCEV_NUM is in enum TUL_VI_FORCEV_SETUP_TASK in /vobs/idrivers/include/dev/dev/UTLViSupport.h
  PPMU_HW_WRITE_READ_LIST *taskTable[1][PPMU_INITALIZE_MEASURE_TASK_VARIANT_NUM]; // there is only one task with 2 variants
};

class XS_PPMU_PR_MEASURE_SETUP_HW : public UTL_PROPERTY_STRUCT_PINML
{
 public:
  XS_PPMU_PR_MEASURE_SETUP_HW (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, XS_PPMU_DRIVER* ppmuDriver);
  ~XS_PPMU_PR_MEASURE_SETUP_HW();

  bool	Validate( const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value ) const;
  bool 	Validate( int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value ) const;
  void	Write	( const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value );

  PPMU_USER_DATA *userData;
  PPMU_HW_WRITE_READ_LIST* hwInteractionsList;
  PPMU_STAGES* hwInteractionStages;

 private:
  void createLocalHWInteractions(const utl_IPinML *pins, const UTL_GENERIC_STRUCT& value);
  PPMU_CONSTANTS* constants;
  PPMU_PROPERTIES* properties;
  XS_PPMU_DRIVER* xsPPMUDriver;
  int currentStage; // lets the object keep track of which stage it is on

  // the array which holds the predefined hw interactions for this class. UTL_VI_MEASURE_NUM is in enum UTL_VI_MEASURE_SETUP_TASK in /vobs/idrivers/include/dev/dev/UTLViSupport.h
  PPMU_HW_WRITE_READ_LIST *taskTable[UTL_VI_MEASURE_NUM]; 
};

class XS_PPMU_PR_READ_MEASURE_AVERAGE_HW: public UTL_PROPERTY_FLOAT_PM1D
{
public:
  XS_PPMU_PR_READ_MEASURE_AVERAGE_HW (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, XS_PPMU_DRIVER* ppmuDriver);
  ~XS_PPMU_PR_READ_MEASURE_AVERAGE_HW();

  void Read(const utl_IPinML& pins,   FloatM1D& retValue);
  PPMU_USER_DATA *userData;
  PPMU_HW_WRITE_READ_LIST* hwInteractionsList;
  PPMU_STAGES* hwInteractionStages;
  
 private:
  void createLocalHWInteractions(const utl_IPinML *pins, FloatM1D& retValue);
  PPMU_CONSTANTS* constants;
  PPMU_PROPERTIES* properties;
  XS_PPMU_DRIVER* xsPPMUDriver;
  int currentStage; // lets the object keep track of which stage it is on

  // the array which holds the predefined hw interactions for this class. in /vobs/idrivers/include/dev/dev/UTLViSupport.h
  PPMU_HW_WRITE_READ_LIST *taskTable[1]; // There are no tasks associated with READ_MEASURE_AVERAGE, so there is just one location in the array
};

class XS_PPMU_PR_FORCEI_SETUP_HW: public UTL_PROPERTY_STRUCT_PINML 		// This property implements the force voltage setup
{
 public:
  XS_PPMU_PR_FORCEI_SETUP_HW (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, XS_PPMU_DRIVER* ppmuDriver);
  ~XS_PPMU_PR_FORCEI_SETUP_HW();

  bool	Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
  bool	Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
  void	Write	 (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) ;
  
  PPMU_USER_DATA *userData;
  PPMU_HW_WRITE_READ_LIST* hwInteractionsList;
  PPMU_STAGES* hwInteractionStages;

 private:
  static float getIrangeDelay(double currentValue, PPMU_USER_DATA *userData); // gets the delay for the corrsponding range
  bool ValidateIForce(const utl_IPinML& pins, const UTL_VI_FORCEI_SETUP_STRUCT& st) const;
  bool ValidateIForceAndRange(const utl_IPinML& pins, const UTL_VI_FORCEI_SETUP_STRUCT& st) const;
  bool ValidateIForceAndRange(int hw_type, int pin_index, const UTL_VI_FORCEI_SETUP_STRUCT& st) const;
  bool ValidateVClamps(const utl_IPinML& pins, const UTL_VI_FORCEI_SETUP_STRUCT& st) const;
  bool ValidateVClamps(int hw_type, int pin_index, const UTL_VI_FORCEI_SETUP_STRUCT& st) const;
  void createLocalHWInteractions(const utl_IPinML *pins, const UTL_GENERIC_STRUCT& value);
  PPMU_CONSTANTS* constants;
  PPMU_PROPERTIES* properties;
  XS_PPMU_DRIVER* xsPPMUDriver;
  int currentStage; // lets the object keep track of which stage it is on

  // the array which holds the predefined hw interactions for this class. in /vobs/idrivers/include/dev/dev/UTLViSupport.h
  PPMU_HW_WRITE_READ_LIST *taskTable[UTL_VI_FORCEI_NUM][PPMU_FORCEI_TASK_VARIANT_NUM][PPMU_FORCEI_TASK_CHANGE_VARIANT_NUM]; //

};
#endif
