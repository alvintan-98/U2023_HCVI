#ifndef INCLUDE_CSCDIGITIZERINTERFACE_H_HEADER_INCLUDED_BD6C6835
#define INCLUDE_CSCDIGITIZERINTERFACE_H_HEADER_INCLUDED_BD6C6835
#include "CSCDIGPerSignalInterface.h"

/**
   <b>The DMSDIG (digitizer) API's are documented in a separate document.</b>
   \see
   file:///usr/dmd/current/system/doc/Programming_Reference/DigHtml/DmsiDigitizerAPI-jim.htm
*/                       
// CLASS - Interface
//     CSCDIGInterface
// 
// ABSTRACT
// The CSCDIGInterface class defines public access to the interface of the
// CSCDIGPerSignalInterface object for the DMSDIG (digitizer) instrumentation
// API's.
// 
// DESCRIPTION
// The main role of the DMSDIG (digitizer) Interface object type is to expose a
// customer interface for access to the DIG Per Signal object which gives
// access to the Control objects used for setup and control of resources on a
// DMSDIG instrument.
// 
// This class documents the contract between the user and the system for DMSI
// Digitizer access
//##ModelId=425C08B2016A
class CSCDIGInterface
{
  public:
      virtual ~CSCDIGInterface() {}

    // INTERFACE - APPLICATION
    // Signal - public interface definition for the CSCDIGInterface class
    // 
    // RETURN VALUES
    // The function returns the object pointer to CSCDIGPerSignalInterface to
    // be used with a specified signal name.
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // You can use the returned pointer to access the Control objects that
    // expose the functions that are used for setting of the DMSDIG (digitizer)
    // modes and controls.
    // 
    // If the per given signal name object does not exist, the new object with
    // given signal name is created and return the pointer of that object to
    // caller. Otherwise, it retrieves that per signal object and returns
    // caller that pointer of the object.
    //##ModelId=425C08C50311
    virtual CSCDIGPerSignalInterface* Signal(
        // The signal name.
        const std::string &name) = 0;
};
#endif /* INCLUDE_CSCDIGITIZERINTERFACE_H_HEADER_INCLUDED_BD6C6835 */
