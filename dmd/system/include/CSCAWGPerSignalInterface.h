#ifndef INCLUDE_CSCAWGPERSIGNALINTERFACE_H_HEADER_INCLUDED_BCA138F1
#define INCLUDE_CSCAWGPERSIGNALINTERFACE_H_HEADER_INCLUDED_BCA138F1
#include "CSCDMSPerSignalBaseInterface.h"
#include "CSCAWGTriggerCtrlInterface.h"
#include "CSCAWGOutputCtrlInterface.h"
#include "CSCAWGWaveformCtrlInterface.h"

// CLASS - Interface
//     CSCAWGPerSignalInterface
// 
// ABSTRACT
// The CSCAWGPerSignalInterface class defines public access to the DMSAWG
// (Analog Waveform Generator) Control Objects.
// 
// DESCRIPTION
// DMSAWG (Analog Waveform Generator) Per Signal Interface object exposes all
// of the control objects used for setup and control of resources on a DMSAWG
// instrument for the generation of analog waveforms.
// 
// The User will use the CSCAWGPerSignalInterface abstract class to gain access
// to the top level API's for the DMSAWG. The control classes document the
// contract between the user and the system for AWG access.
// 
// The responsibilities are to provide access to the following Control
// Interface Classes:
// * CSCDMSArmCtrlInterface
// * CSCDMSDVMCtrlInterface
// * CSCDMSPMUCtrlInterface
// * CSCDMSUtilityPinCtrlInterface
// * CSCAWGTriggerCtrlInterface
// * CSCAWGOutputCtrlInterface
// * CSCAWGWaveformCtrlInterface
//##ModelId=4346A58F01FB
class CSCAWGPerSignalInterface : public CSCDMSPerSignalBaseInterface
{
  public:
      virtual ~CSCAWGPerSignalInterface() {}
    // INTERFACE - APPLICATION
    // OutputCtrl - public interface definition for the
    // CSCAWGPerSignalInterface class
    // 
    // RETURN VALUES
    // The function returns the object pointer to AWG Output control.
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // The User will use the Output Control pointer for access to a logical
    // grouping of the top level API's for the Analog Waveform Generator (AWG)
    // modes and controls. The returned interface class documents the contract
    // between the user and the system for AWG Output Control access.
    //##ModelId=4346A6D203CF
    virtual CSCAWGOutputCtrlInterface* OutputCtrl() = 0;

    // INTERFACE - APPLICATION
    // TriggerCtrl - public interface definition for the
    // CSCAWGPerSignalInterface class
    // 
    // RETURN VALUES
    // The function returns the object pointer to Analog Waveform Generator
    // specialized Trigger control.
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // The User will use the Trigger pointer for access to a logical grouping
    // of the top level API's for the Analog Waveform Generator (AWG) modes and
    // controls. The returned interface class documents the contract between
    // the user and the system for AWG Trigger Mode access.
    //##ModelId=4346A6D203D2
    virtual CSCAWGTriggerCtrlInterface* TriggerCtrl() = 0;

    // INTERFACE - APPLICATION
    // WaveformCtrl - public interface definition for the
    // CSCAWGPerSignalInterface class
    // 
    // RETURN VALUES
    // The function returns the object pointer to AWG control for waveform
    // generation.
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // The User will use the Waveform Control pointer for access to a logical
    // grouping of the top level API's for the Analog Waveform Generator (AWG)
    // modes and controls. The returned interface class documents the contract
    // between the user and the system for the AWG Waveform Control access.
    //##ModelId=4346A6D203D3
    virtual CSCAWGWaveformCtrlInterface* WaveformCtrl() = 0;


};
#endif /* INCLUDE_CSCAWGPERSIGNALINTERFACE_H_HEADER_INCLUDED_BCA138F1 */
