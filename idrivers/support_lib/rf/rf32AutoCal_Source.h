#pragma once
//---------------------------------------------------------------------------------
// rf32AutoCal_source.h:
//   Defines the RF32AutoCal LMS source generator.
//---------------------------------------------------------------------------------

#include "rf_lb_main.h"
#include <libusb-1.0/libusb.h>
#include "cosmos/cosmlib/thread_support/BasicThread.h"
#include "cosmos/cosmlib/bitmask/BitMask.h"

//---------------------------------------------------------------------------------------
namespace RFS
{
  /// Vaunix status codes
  enum LMS_STATUS
  {
    STATUS_OK         = 0,
    BAD_PARAMETER     = 0x80010000, // out of range input -- frequency outside min/max etc.
    BAD_HID_IO        = 0x80020000,
    DEVICE_NOT_READY  = 0x80030000, // device isn't open, no handle, etc.
    INVALID_DEVID     = 0x80000000, // MSB is set if the device ID is invalid
    DEV_CONNECTED     = 0x00000001, // LSB is set if a device is connected
    DEV_OPENED        = 0x00000002, // set if the device is opened
    SWP_ACTIVE        = 0x00000004, // set if the device is sweeping
    SWP_UP            = 0x00000008, // set if the device is sweeping up in frequency
    SWP_REPEAT        = 0x00000010, // set if the device is in continuous sweep mode
    SWP_BIDIRECTIONAL = 0x00000020  // set if the device is in bi-directional sweep mode
  };
  
  /// Vaunix data structure per the original implementation of the vendor
  /// Some of thes fields are used for data exchange between the main and service threads.
  struct LMS_PARAMS
  {
    int DevStatus;
    int Frequency;
    int MinFrequency;
    int MaxFrequency;
    int StartFrequency;
    int EndFrequency;
    int FrequencyStep;
    int SweepTime;
    int Power;
    int MaxPower;
    int MinPower;
    float PulseOnTime;
    float PulseOffTime;
    int Modebits;
    int SerialNumber;
    char ModelName[8];
    unsigned int idVendor;
    unsigned int idProduct;
    char Serialstr[16];
    char thread_command;
    char sndbuff[8];
    char rcvbuff[24];
//    char decodewatch;
      LTXC::Cosmos::BitMask decodeWatch;
    int MyDevID;
  };

  /// This object controls the LMS source for the rf32AutoCal loadboard.
  class LMS_LO_SOURCE : public LTXC::Cosmos::BasicThread
  {
    public:

      /// Constructor
      LMS_LO_SOURCE();
      
      /// Destructor
      virtual ~LMS_LO_SOURCE();
      
      /// Obtain the serial number after the Open call.
      virtual int SerialNumber();
      
      /// Detect and initializes the source. returns true upon success.
      /// Print a message if true is passed.
      virtual bool Open(bool msg = true);
      
      /// Close the devices. Prints a message if true is passed.
      virtual bool Close(bool msg = true);
      
      /// Set the source frequency
      virtual LMS_STATUS SetFrequency(double frequency);
      
      /// Set the source power level
      virtual LMS_STATUS SetPowerLevel(double powerlevel);
      
      /// Togle the generator enable
      virtual LMS_STATUS SetRFOn(bool on);

      LMS_LO_SOURCE(const LMS_LO_SOURCE&) = delete; // No copies
      LMS_LO_SOURCE &operator=(const LMS_LO_SOURCE&) = delete; // No assignment

    private:

      /// Check if the device has been opened
      bool CheckDeviceOpen();
      
      /// Check if the device is not locked. 
      /** The lock is used between the main and background threads to arbitrate access
          to the _params structure. */
      bool DevNotLocked();

      /// Obtain a parameter by ID from the source. The value is storred in the _params structure
      /// returns true on success.
      bool GetParameter(int GetParam);

      /// Lock the access to the _params structure
      void LockDev(bool lock);
      
      /// Send a command to the source. 
      /* The command parameters are in the buffer and the byte count is passed as well.
         This method places the data into the _params structure and gives the background
         thread a go to process it. It returns true on succcess. */
      bool SendReport(char command, char* pBuffer, int cbBuffer);
      
      /// Background thread function for processing the send/receive with the source
      void Exec();
//      static void* BackgroundJob(void* arg);

      /// Parse the source reply from the background thread and populate the _params structure.
      static void Report(LMS_PARAMS& params, unsigned char rcvdata[]);
      
      /// Parameters for status and data exchange between the main and background threads.
      LMS_PARAMS _params;
      
      /// USB device object
      struct libusb_device* _dev;
      
      /// USB device handle
      libusb_device_handle* _handle;
      
      /// Background thread handle
      pthread_t _thread;
      libusb_context *usbContext; // Use local context to avod issues with other code
  };

  //------------------------------------------------------------------------------
  // The RF32AutoCal loadboard Source Adapter object.
  class RF32AutoCal_Source : public LB_SOURCE {
      LMS_LO_SOURCE _lmsSource;
      void _forceCompileErrorIfNotDefined() {}
  public:
      RF32AutoCal_Source();
      ~RF32AutoCal_Source();

      // A simple pass-thru adapter to the lmsSource.
      int SerialNumber()             { return _lmsSource.SerialNumber(); }
      bool Open(bool genMsg)         { return _lmsSource.Open(genMsg); }
      bool Close(bool genMsg)        { return _lmsSource.Close(genMsg); }
      bool SetFrequency (double val) { return _lmsSource.SetFrequency(val)  == STATUS_OK; }
      bool SetPowerLevel(double val) { return _lmsSource.SetPowerLevel(val) == STATUS_OK; }
      bool SetRFOn(bool onFlg)       { return _lmsSource.SetRFOn(onFlg)     == STATUS_OK; }

      RF32AutoCal_Source(const RF32AutoCal_Source&) = delete;
      RF32AutoCal_Source &operator=(const RF32AutoCal_Source&) = delete;
  };
  
  // No OP Version for ALBs without a Vaunix
  class NoOpAutocal_Source : public LB_SOURCE {
      void _forceCompileErrorIfNotDefined() {};
  public:
      NoOpAutocal_Source();
      ~NoOpAutocal_Source();

      bool Close(bool msg = true) { return false; };

      NoOpAutocal_Source(const NoOpAutocal_Source&) = delete;
      NoOpAutocal_Source &operator=(const NoOpAutocal_Source&) = delete;
  };
}
