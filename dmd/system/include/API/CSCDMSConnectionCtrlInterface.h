#ifndef INCLUDE_CSCDMSCONNECTIONCTRLINTERFACE_H_HEADER_INCLUDED_BC0E8F8A
#define INCLUDE_CSCDMSCONNECTIONCTRLINTERFACE_H_HEADER_INCLUDED_BC0E8F8A
#include "CscDmdApi.h"

// CLASS - Interface
//     CSCDMSConnectionCtrlInterface
// 
// ABSTRACT
// The CSCDMSConnectionCtrlInterface class defines public access to make
// connections with the MSI Instruments.
// 
// DESCRIPTION
// The main role of this object type is to expose a customer interface for
// controlling the connections of the DMSI instrument.
//##ModelId=43ED22670224
class CSCDMSConnectionCtrlInterface
{
  public:
      virtual ~CSCDMSConnectionCtrlInterface() {}

    // INTERFACE - SYSTEM
    // connect - public method for the CSCAWGConnectionCtrlInterface class
    // 
    // RETURN VALUES
    // None
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This will connect the given channel or channels identified by the Signal
    // Identifier to a destination for a feature or functionality on the DMSI
    // Instrument.
    // 
    // NOTE: The user may specify more than one destination as an operation |
    // (OR).
    //##ModelId=43ED237201D5
    virtual void connect(
        // 1) TO_DMS_INSTRUMENT - connects the I/O  pin identified by the
        // Signal Id to the output of the Analog Waveform Generator.
        // 2) TO_DMS_PMU - connects the I/O or Utility pin specified by the
        // Signal Id to the PMU. 
        // 3) TO_DMS_DVM - connects/disconnects the I/O or Utility pin
        // specified by the Signal Id to the DVM. NOTE: Plus is the even pins
        // (0,2,4,6) and Minus is the odd pins (1,3,5,7).
        // 4) TO_DMS_ALL - This connects/disconnects the I/O or Utility pin
        // specified by the Signal Id to both the Instrument, DVM and the PMU.
        CSC::DMD::CSCDMSConnectionState destination) = 0;

    // INTERFACE - SYSTEM
    // disconnect - public method for the CSCAWGConnectionCtrlInterface class
    // 
    // RETURN VALUES
    // None
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This will disconnect the given channel or channels identified by the
    // Signal Identifier to a destination for a feature or functionality on the
    // Analog Waveform Generator Instrument.
    // 
    // NOTE: The user may specify more than one destination as an operation |
    // (OR).
    //##ModelId=43ED2375008D
    virtual void disconnect(
        // 1) TO_DMS_INSTRUMENT - connects the I/O  pin identified by the
        // Signal Id to the output of the Analog Waveform Generator.
        // 2) TO_DMS_PMU - connects the I/O or Utility pin specified by the
        // Signal Id to the PMU. 
        // 3) TO_DMS_DVM - connects/disconnects the I/O or Utility pin
        // specified by the Signal Id to the DVM. NOTE: Plus is the even pins
        // (0,2,4,6) and Minus is the odd pins (1,3,5,7).
        // 4) TO_DMS_ALL - This connects/disconnects the I/O or Utility pin
        // specified by the Signal Id to both the Instrument, DVM and the PMU.
        CSC::DMD::CSCDMSConnectionState destination) = 0;

    // INTERFACE - SYSTEM
    // isConnected - public method for the CSCWGConnectionCtrlInterface class
    // 
    // RETURN VALUES
    // True if connected to the destination indicated. 
    // False if disconnected.
    // 
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This returns the state of the given Signal or Signal Group destination.
    // 
    // NOTE: The user may specify more than one destination as an operation |
    // (OR). If more than one destination is named, then a true will be
    // returned only if all named destinations are connected. If any one of the
    // identified destinations are not connected, then false will be returned.
    //##ModelId=43ED2377036C
    virtual bool isConnected(
        // 1) TO_DMS_INSTRUMENT - connects the I/O  pin identified by the
        // Signal Id to the output of the Analog Waveform Generator.
        // 2) TO_DMS_PMU - connects the I/O or Utility pin specified by the
        // Signal Id to the PMU. 
        // 3) TO_DMS_DVM - connects/disconnects the I/O or Utility pin
        // specified by the Signal Id to the DVM. NOTE: Plus is the even pins
        // (0,2,4,6) and Minus is the odd pins (1,3,5,7).
        // 4) TO_DMS_ALL - This connects/disconnects the I/O or Utility pin
        // specified by the Signal Id to both the Instrument, DVM and the PMU.
        CSC::DMD::CSCDMSConnectionState destination) const = 0;

};



#endif /* INCLUDE_CSCDMSCONNECTIONCTRLINTERFACE_H_HEADER_INCLUDED_BC0E8F8A */
