#ifndef INCLUDE_CSCDIGITIZERPERSIGNALINTERFACE_H_HEADER_INCLUDED_BD6C57DD
#define INCLUDE_CSCDIGITIZERPERSIGNALINTERFACE_H_HEADER_INCLUDED_BD6C57DD
#include "CSCDMSPerSignalBaseInterface.h"
#include "CSCDIGCaptureModeInterface.h"
#include "CSCDIGConverterCtrlInterface.h"
#include "CSCDIGDataPostProcessingInterface.h"
#include "CSCDIGTriggerCtrlInterface.h"
#include "CSCDIGInputCtrlInterface.h"
#include "CSCDIGSampleCtrlInterface.h"
#include "CSCDMSDVMCtrlInterface.h"

// CLASS - Interface
//     CSCDIGPerSignalInterface
// 
// ABSTRACT
// The CSCDIGPerSignalInterface class defines public access to the DMSDIG
// (digitizer) Control Objects.
// 
// DESCRIPTION
// DMSDIG (digitizer) Per Signal Interface object exposes all of the control
// objects used for setup and control of resources on a DMSDIG (digitizer)
// instrument for capturing analog waveforms.
// 
// The User will use the CSCDigPerSignalInterface abstract class to gain access
// to the top level API's for the DMSDIG. The control classes document the
// contract between the user and the system for DIG access.
// 
// The responsibilities are to provide access to the following Control
// Interface Classes:
// * CSCDMSArmCtrlInterface
// * CSCDMSDVMCtrlInterface
// * CSCDMSPMUCtrlInterface
// * CSCDMSUtilityPinCtrlInterface
// * CSCDIGCaptureModeInterface
// * CSCDIGConverterCtrlInterface
// * CSCDIGDataPostProcessingInterface
// * CSCDIGTriggerCtrlInterface
// * CSCDIGInputCtrlInterface
// * CSCDIGSampleCtrlInterface
//##ModelId=425C095F0076
class CSCDIGPerSignalInterface : public CSCDMSPerSignalBaseInterface
{
  public:
      virtual ~CSCDIGPerSignalInterface() {}

    // INTERFACE - APPLICATION
    // CaptureMode - public interface definition for the
    // CSCDigPerSignalInterface class
    // 
    // RETURN VALUES
    // The function returns the object pointer to Capture Mode control.
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // The User will use the Capture Mode pointer for access to a logical
    // grouping of the top level API's for the Analog Digitizer (DIG) modes and
    // controls. The returned interface class documents the contract between
    // the user and the system for Digitizer Capture Mode access.
    //##ModelId=425C0A40022B
    virtual CSCDIGCaptureModeInterface* CaptureMode() = 0;

    // INTERFACE - APPLICATION
    // InputCtrl - public interface definition for the CSCDigPerSignalInterface
    // class
    // 
    // RETURN VALUES
    // The function returns the object pointer to Digitizer Input control.
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // The User will use the Input Control pointer for access to a logical
    // grouping of the top level API's for the Analog Digitizer (DIG) modes and
    // controls. The returned interface class documents the contract between
    // the user and the system for ACP Input Control access.
    //##ModelId=425C0A40023B
    virtual CSCDIGInputCtrlInterface* InputCtrl() = 0;

    // INTERFACE - APPLICATION
    // ConverterCtrl - public interface definition for the
    // CSCDigPerSignalInterface class
    // 
    // RETURN VALUES
    // The function returns the object pointer to Digitizer Converter control.
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // The User will use the Converter Control pointer for access to a logical
    // grouping of the top level API's for the Analog Digitizer (DIG) modes and
    // controls. The returned interface class documents the contract between
    // the user and the system for Digitizer Converter Control access.
    //##ModelId=425C0A40023C
    virtual CSCDIGConverterCtrlInterface* ConverterCtrl() = 0;

    // INTERFACE - APPLICATION
    // DataPostProcessing - public interface definition for the
    // CSCDigPerSignalInterface class
    // 
    // RETURN VALUES
    // The function returns the object pointer to Digitizer Data Post
    // Processing control.
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // The User will use the Data Post Processing pointer for access to a
    // logical grouping of the top level API's for the Analog Digitizer (DIG)
    // modes and controls. The returned interface class documents the contract
    // between the user and the system for Digitizer Post Processing access.
    //##ModelId=425C0A40023D
    virtual CSCDIGDataPostProcessingInterface* DataPostProcessing() = 0;

    // INTERFACE - APPLICATION
    // DIGTriggerCtrl - public interface definition for the
    // CSCDigPerSignalInterface class
    // 
    // RETURN VALUES
    // The function returns the object pointer to Digitizer specialized Trigger
    // control.
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // The User will use the Trigger pointer for access to a logical grouping
    // of the top level API's for the Analog Digitizer (DIG) modes and
    // controls. The returned interface class documents the contract between
    // the user and the system for Digitizer Trigger Mode access.
    //##ModelId=425C0A40024A
    virtual CSCDIGTriggerCtrlInterface* DIGTriggerCtrl() = 0;

    // INTERFACE - APPLICATION
    // SampleCtrl - public interface definition for the
    // CSCDigPerSignalInterface class
    // 
    // RETURN VALUES
    // The function returns the object pointer to Digitizer Sampling control.
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // The User will use the Sample Control pointer for access to a logical
    // grouping of the top level API's for the Analog Digitizer (DIG) modes and
    // controls. The returned interface class documents the contract between
    // the user and the system for Digitizer Sample Control access.
    //##ModelId=425C0A40024B
    virtual CSCDIGSampleCtrlInterface* SampleCtrl() = 0;
    // INTERFACE - APPLICATION
    // DVMCtrl - public interface definition for the CSCDIGPerSignalImpl class
    // 
    // RETURN VALUES
    // The function returns the object pointer to DVM control.
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // The User will use the DVM Control pointer for access to a logical
    // grouping of the top level API's for the Analog Digitizer (DIG) modes and
    // controls. The returned interface class documents the contract between
    // the user and the system for ACP DVM Control access.
    //##ModelId=43EBAC940036
    virtual CSCDMSDVMCtrlInterface* DVMCtrl() = 0;


};
#endif /* INCLUDE_CSCDIGITIZERPERSIGNALINTERFACE_H_HEADER_INCLUDED_BD6C57DD */
