#ifndef HSIO_DRIVER_H
#define HSIO_DRIVER_H
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// hsio.h
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SYNOPSIS:
// The physical SERDES (HSIO) instrument driver wrappers the CX libraries HSIO instrumment driver.
//
// IMPLEMENTATION:
// HSIO_IDRIVER in managed by the UTL driver managers and used by the generic SERDES driver.
// Base class overides below, all other implementation in hsio.cpp.
//
// 2011-03-10 -jhanson
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------
#include <UnisonDriver.h>

class HSIO_DRIVER : public UTL_DRIVER
{
   static HSIO_DRIVER* Instance;
   static int HWTypeHSIOTx;
   static int HWTypeHSIORx;

   // Maximum resources handled by the driver
   int maxResources, maxResourcesPerModule;
   // First, Last resources handled by the driver
   int firstResource;
   int lastResource;

public:

   enum HSIO_DRIVER_TesterType {
       HSIO_DRIVER_TESTER_TYPE_XSERIES,
       HSIO_DRIVER_TESTER_TYPE_PHX
   };

   HSIO_DRIVER();
   ~HSIO_DRIVER();

   // Return the driver instance.
   static HSIO_DRIVER* GetInstance() {return Instance;} 	

   // create and register resource and properties
   void Initialize(UTL_DRIVER_MODE mode);

   // handle each event accordingly
   void ProcessEvent(UTL_DRIVER_EVENT event);

   // Initialize property cache
   void InitializeEntirePropertyCache();

   void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);

   // Return the HSIO instument hardware type
   static void GetHSIOHWType (int &HwTypeTx, int &HwTypeRx);

   // Return the HSIO instument hardware types as vector<int>
   static std::vector<int> GetHSIOHWTypes ();

private:

   // register apps properties
   void InitializeConnect();
   void InitializePinModes();
   void InitializeLevels();
   void InitializeSequencer();
   void InitializeWaveform();
   void InitializeTrigger();
   void InitializeJitter();
   void InitializeEyeMeasure();
   void InitializeMisc();
   void InitializeDataset();


   void HsioSystemReset(UTL_DRIVER_EVENT driverEvent);

   HSIO_DRIVER_TesterType _testerType;  // Type of tester

};

// HSIO_CONNECT()
class HSIO_CONNECT: public UTL_PROPERTY_STRUCT_PINML
{
public:
    HSIO_CONNECT() : UTL_PROPERTY_STRUCT_PINML(UTL_SERDES_PR_CONNECT_SETUP,
                (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                            UTL_PROPERTY_WITHOUT_LOCAL_SS)) {
    }

    bool Validate(const utl_IPinML& iPins, const UTL_GENERIC_STRUCT& value) const;
    bool Validate(int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const;
    void Write(const utl_IPinML& iPins, const UTL_GENERIC_STRUCT& value);
    void Read (const utl_IPinML& iPins, UTL_GENERIC_STRUCT& value);
};


#endif
