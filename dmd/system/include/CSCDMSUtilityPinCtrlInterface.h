#ifndef INCLUDE_CSCUTILITYPINCTRLINTERFACE_H_HEADER_INCLUDED_BD6C2BC1
#define INCLUDE_CSCUTILITYPINCTRLINTERFACE_H_HEADER_INCLUDED_BD6C2BC1

// CLASS - Interface 
//     CSCDMSUtilityPinCtrlInterface
// 
// ABSTRACT
// The CSCDMSUtilityPinCtrlInterface class allows public access to the
// available utility pins on the MSI Instruments.
// 
// DESCRIPTION
// The main role of this object type is to expose a customer interface for the
// setups of the utility pins available from the PATE (PMU's and Pin
// Electronics ASIC) on the MSI Instruments. This is the Customer API
// (Application Interface).
// 
// The responsibilities include:
// * Setting the mode of the utility pin
// * Setting the utility pin trigger level
//##ModelId=425C03550373
class CSCDMSUtilityPinCtrlInterface
{
  public:
      virtual ~CSCDMSUtilityPinCtrlInterface() {}

    // INTERFACE - APPLICATION
    // setTriggerLevel - public interface definition for the
    // CSCDMSUtilityPinCtrlInterface class
    // 
    // RETURN VALUES
    // None
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This sets the trip level for the utility pin trigger comparator.
    //##ModelId=425C036D02CF
    virtual void setTriggerLevel(
        // This sets the trip level for the utility pin trigger comparator.
        // MIN_UPIN_TRIGLVL < upin_trip_level < MAX_UPIN_TRIGLVL
        // Where:
        // MIN_UPIN_TRIGLVL = ?
        // MAX_UPIN_TRIGLVL = ?
        double upin_trip_level) = 0;

    // INTERFACE - APPLICATION
    // getTriggerLevel - public interface definition for the
    // CSCDMSUtilityPinCtrlInterface class
    // 
    // RETURN VALUES
    // The actual trip level for the utility pin trigger comparator.
    // MIN_UPIN_TRIGLVL < getTriggerLevel() < MAX_UPIN_TRIGLVL
    // Where:
    // MIN_UPIN_TRIGLVL = ?
    // MAX_UPIN_TRIGLVL = ?
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This returns the current trip level for the utility pin trigger
    // comparator.
    //##ModelId=425C036D02D1
    virtual double getTriggerLevel() const = 0;

    // INTERFACE - APPLICATION
    // setAsInput - public interface definition for the
    // CSCDMSUtilityPinCtrlInterface class
    // 
    // RETURN VALUES
    // None
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This will set the utility pin as an input. The chart shows the signals
    // that are inputs below for the ACP and AWG target Instruments.
    // 
    // Using an Utility Pin as an input to the DMSI Instruments
    // ---------------------------------------------------------------------------------------
    // Input        Comparator        Trigger number to DMSClk
    // 
    // Upin0       CompA0            Trigger #?
    // Upin1       CompA1            Trigger #?
    // Upin2       CompA0            Trigger #?
    //                                           External Clock In - On ACP
    // this drives all digitizer modules
    // Upin3       CompA1            Trigger #?
    // Upin4       CompA0            Trigger #?
    // Upin5       CompA1            Trigger #?
    // Upin6       CompA0            Trigger #?
    //                                           External DM Data Enable for
    // external clock
    // Upin7       CompA1            Trigger #?
    //##ModelId=425C036D02D2
    virtual void setAsInput() = 0;

    // INTERFACE - APPLICATION
    // isInput - public interface definition for the
    // CSCDMSUtilityPinCtrlInterface class
    // 
    // RETURN VALUES
    // The current active selection in the hardware, i.e. true = INPUT or false
    // = OUTPUT
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This returns the current utility pin settings as either an input or
    // output.
    //##ModelId=425C036D02D4
    virtual bool isInput() const = 0;
    // INTERFACE - APPLICATION
    // setAsOutput - public method for the CSCDMSUtilityPinCtrlInterface class
    // 
    // RETURN VALUES
    // None
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This will set the utility pin as an output. The charts shows the signals
    // that are outputs below for the ACP and AWG target Instruments.
    // 
    // Using the Utility Pin as an output of the DMSI Instruments
    // ------------------------------------------------------------------------------------------
    // Output	Polarity	ACP Resource		AWG Resource
    // 
    // Upin0 	True	Enabled Sample Clock	Scope Sync
    // Upin1	False	Enabled Sample Clock	Scope Sync
    // Upin2	True	Sample Clock		Sample Clock A
    // Upin3	False	Sample Clock		Sample Clock A
    // Upin4	True	100 MHz Clock		100 MHz Clock
    // Upin5	False	100 MHz Clock		100 MHz Clock
    // Upin6	True	DM Data Enable		Pass Gate
    // Upin7	False	DM Data Enable		Pass Gate
    //##ModelId=439F00EC0196
    virtual void setAsOutput() = 0;

};
#endif /* INCLUDE_CSCUTILITYPINCTRLINTERFACE_H_HEADER_INCLUDED_BD6C2BC1 */
