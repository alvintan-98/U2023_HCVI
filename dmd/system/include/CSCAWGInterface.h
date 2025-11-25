#ifndef INCLUDE_CSCAWGINTERFACE_H_HEADER_INCLUDED_BCA132C6
#define INCLUDE_CSCAWGINTERFACE_H_HEADER_INCLUDED_BCA132C6
#include "CSCAWGPerSignalInterface.h"

/**
   <b>The DMSAWG (analog waveform generator) API's are documented in a separate document.</b>
   \see
   file:///usr/dmd/current/system/doc/Programming_Reference/AwtHtml/DmsiAwgAPI-jim.htm
*/                       
// CLASS - Interface
//     CSCAWGInterface
// 
// ABSTRACT
// The CSCAWGInterface class defines public access to the interface of the
// CSCAWGPerSignalInterface object for the DMSAWG (Analog Waveform Generator)
// instrumentation API's.
// 
// DESCRIPTION
// The main role of the DMSAWG (Analog Waveform Generator) Interface object
// type is to expose a customer interface for access to the AWG Per Signal
// object which gives access to the Control objects used for setup and control
// of resources on a DMSAWG instrument.
// 
// This class documents the contract between the user and the system for DMSI
// Analog Waveform Generator access.
//##ModelId=434173A9020A
class CSCAWGInterface
{
  public:
      virtual ~CSCAWGInterface() {}

    // INTERFACE - APPLICATION
    // Signal - public interface definition for the CSCAWGInterface class
    // 
    // RETURN VALUES
    // The function returns the object pointer to CSCAWGPerSignalInterface to
    // be used with a specified signal name.
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // You can use the returned pointer to access the Control objects that
    // expose the functions that are used for setting of the DMSAWG (Analog
    // Waveform Generator) modes and controls.
    // 
    // If the per given signal name object does not exist, the new object with
    // given signal name is created and return the pointer of that object to
    // caller. Otherwise, it retrieves that per signal object and returns
    // caller that pointer of the object.
    //##ModelId=4341748901EB
    virtual CSCAWGPerSignalInterface* Signal(
        // The signal name.
        const std::string &name) = 0;

  private:
};
#endif /* INCLUDE_CSCAWGINTERFACE_H_HEADER_INCLUDED_BCA132C6 */
