//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CSCDIBUPerSignalInterface.h $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2005 Credence Systems Corporation
//
//Version: 1.0
// 
// Date: July 26, 2005
//
// Author: Regine Tai
//
//-------------------------------------------------------------------
#ifndef INCLUDE_RTOM_CSCDIBUPerSignalInterface_H_HEADER_INCLUDED_BF3EFA5C
#define INCLUDE_RTOM_CSCDIBUPerSignalInterface_H_HEADER_INCLUDED_BF3EFA5C

#include "CscDmdApi.h"
#include <vector>
/**
   This class defines the DIB (DUT Interface Board) Utility Instrument interfaces available to
   the users. It includes utility functions for the DIB, DIB presence detection,  
   utility power supply control, and Cal bus relay control.
   \n The DIBU instrument is installed in slot 9 of chassis 0. Additional DIBU
   instruments may be installed. Multiple DIBU utility supplies cannot be paralleled or load shared.
   \n
   \n Note:All input signals into the DIB are current limited and are diode clamped between 0 to 5V.
   \n
   \n There are a total of 256 channels in each DIBU, assigned as follows:
   \n Ch0..63 : Cbits
   \n Ch128 : P5V - the +5V utility power supply
   \n Ch129 : N5V - the -5V utility power supply
   \n Ch130 : R5V - the +5V relay utility power supply
   \n Ch131 : P12V - the +12V utility power supply
   \n Ch132 : F24V - the +24V floating utility power supply
   \n Ch133..159 : reserved for future expansion of utility power supply
   \n Ch160 : DIB presence sense - for software to determinate if DUT Interface Board is installed
   \n Ch176 : Calbus Relay
*/ 
class CSCDIBUPerSignalInterface
{
 public:
     virtual ~CSCDIBUPerSignalInterface() {}
   /**
      Returns DIB_PRESENT if the DIB sense line associated with the specified
      signal detects the presense of a DIBU, otherwise DIB_ABSENT is returned.
      \n If more than one DIBU is installed, a signal group may be used to check the
      status of multiple DIBU DIB_PRESENT lines. In this case, DIB_PRESENT will
      be returned if all the DIB sense lines associated with the specified signal
      group detect the presense of a DIBU, otherwise DIB_ABSENT is returned. If
      DIBU_ABSENT is returned at lease one of the DIB's associated with the
      specified signal group is not present.
      \n The channel associated with the specified signal must be assigned to the 
      DIB_PRESENT channel (Channel 160); otherwise, an error will be returned.
      \par Synopsis: CSCcscTester->DIBU()->Signal()->getDIBStatus()
      \return CSCDIBStatus - Enum:
      \arg DIB_PRESENT if the all the DIB sense lines associated with the specified channel are connected
      \arg DIB_ABSENT if ann of the DIB sense lines associated with the specified channel are not connected
      \par Example 
      \code
      CSCDIBStatus stat = cscTester->DIBU()->Signal("DIB_SENSE")->getDIBStatus();
      if (stat == DIB_PRESENT) {
           // Handle PRESENT this condition.... 
      } else { // DIB_ABSENT
           // Handle ABSENT this condition.... 
      }   
      \endcode
    */ 
   virtual CSC::DMD::CSCDIBStatus getDIBStatus() = 0;
   
   /**
      Applies the specified value to the CBIT's (Utility Control Bits) for the specified 
      signal or signal group on the first active site. 
      No mask can be applied, so subsequent calls to this API will override previous CBIT settings.
      This function can be used to control up to 64 CBIT signals at once.
      Each signal is pulled up with a 69K Ohm resistors to P12V and grounded with 18K Ohm resistors.
      Logic inversion occurs before the open collector driver, therefore, 
      setting the CBIT value to zero (0) corresponds to 'setting open collector output grounded.', 
      which creates zero volts on the output and setting the CBit value to one (1) corresponds
      to a 'Hi-Z state of open collector', which creates approximately 2.5V at the output.
      \par Synopsis: cscTester->DIBU()->Signal()->setCBits(const unsigned long long cBitValue)
      \param[in] cBitValue - the CBIT values. If an elemental signal is specified then the LSB of the value applies to 
      the signal. If a signal group is specified, then each of the bits in the value apply to an elemental value in 
      the group. To determine which bit applies to which signal, the signal group is expanded into it's elemental 
      signals from left to right and then the LSB is applied to the last signal,  and the LSB is applied to last 
      signal in the group, then the next to LSB is applied to the second to last signal in the group and so on until
      all the elemental signals are assigned a CBIT value.
      \return void
      \pre Exceptions:
      If this function is invoked for any signal that is not associated with CBIT channels, a run-time error will be displayed.
      \n If the signal group includes duplicated signal definitions then their associated CBIT values must all be the same
      otherwise a run-time error will be displayed.
      \par Example
      \code
      // Assume STIL - Signal { sig00, sig01, sig02, sig03 }
      // Assume STIL - SignalGroup { SigA = 'sig03+ sig02+ sig01';
                                   SigB = 'SigA + sig03 + sig00' // Duplicated sig03
      cscTester->DIBU()->Signal("SigB")->setCBits( 0x1B ); // ... This is Ok since bit4=bit1=1
      // SigB expands to 'sig03+ sig02+ sig01 + sig03 + sig00';
      // 0x1B expands to 11011 therefore sig03=1; sig02=1; sig01=0; sig03=1; + sig00=1; 
      cscTester->DIBU()->Signal("SigB")->setCBits(0xE); // ... Error. Bit4=0 but Bit1=1, which are both sig03. 

      // get the CBIT values
      unsigned long long returnValue;
      returnValue = cscTester->DIBU()->Signal("SigB")->getCBits();
      printf("\n0x%x\n, *itr & 0xF);
      \endcode
      Output: 0x1B
   */ 
   virtual void setCBits(const unsigned long long cBitValue) = 0;

   /**
    Sets the CBIT (Utility Control Bits) value for the specified signal or signal group.
    It is similar to setCBits() in that respect, but 
    this function takes a vector of unsigned long long that is used to pass in a value 
    for more than 64 channels. The first element holds bit0 to bit63, the second element
    holds bit64 to bit127 and so on.
    \par Synopsis: void cscTester->DIBU()->Signal()->setCBits(const vector<unsigned long long>& cBitValue)
    \param[in] cBitValue - the vector of CBIT values. If an elemental signal is specified then the LSB of the 
    first element of the vector applies to the signal. If a signal group is specified, then each of the bits
    in the elements of the vector apply to an elemental value in the group. 
    To determine which bit applies to which signal, the signal group is expanded into it's elemental signals from
    left to right and then the LSB is applied to the last signal,  and the LSB is applied to last signal in the group,
    then the next to LSB is applied to the second to last signal in the group and so on until all the elemental signals
    are assigned a CBIT value. After each 64 elemental signals is applied, the process continues with the next element
    of the vector.
    \return void
    \pre Exceptions:
    \n If this function is invoked for any signal that is not associated with CBIT channels, a run-time error will be displayed.
    \n If the signal group includes duplicated signal definitions then their associated CBIT values must all be the same
    otherwise a run-time error will be displayed.
    \par Example 
    \code
    std::vector<unsigned long long> cBitValues;
    // assume that ALL_CBIT_SIGNALS signal group = CBIT_1 + CBIT_2 + ... + CBIT_128;
    // Turn off all odd CBITs in first 64 signals
    cBitValues.push_back(0xAAAAAAAAAAAAAAAA); // set odd bits in bit0 to bit63
    // Turn off all even CBITs in second 64 signals
    cBitValues.push_back(0x5555555555555555); // set even bits in bit64 to bit127
    cscTester->DIBU()->Signal("ALL_CBIT_SIGNALS")->setCBits(cBitValues);

    // get the CBIT values
    std::vector<unsigned long long>::iterator itr;
    unsigned long long returnValue;
    returnValue = cscTester->DIBU()->Signal("ALL_CBIT_SIGNALS")->getCBits(cBitValues);
    for (itr = cBitValues.begin(); itr != cBitValues.end(); ++itr) {
        printf("\n0x%x\n, *itr);
    }
    \endcode
    Output:
    \n 0xAAAAAAAAAAAAAAAA
    \n 0x5555555555555555
   */ 
   virtual void setCBits(std::vector<unsigned long long>& cBitValue) = 0;

   /**
    Reads back the CBIT (Utility Control Bits) values for the specified signal or signal group 
    on the first active site.
    \n
    \n Note: If invoked for a signal that is not associated with CBIT channels, an error exception will be thrown.
    \par Synopsis: unsigned long long cscTester->DIBU()->Signal()->getCBits()
    \return unsigned long long - the CBITS for up to 64 signals, unused bits should be ignored.
    \see Detailed example in setCBits(const unsigned long long) 
   */ 
   virtual unsigned long long getCBits() = 0;

   /**
      Reads back the CBIT (Utility Control Bits) values for the specified signal or signal group
      on the first active site.
      It is similar to getCBits() but this function returns a 
      vector of unsigned long long that is used to return the values of more than 64 signals.
      The first 64-bit element holds bits0 to bit63, the second element holds bit64 to bit127 and so on.
      \n
      \n Note: The CBIT values for the first 64 signals are also returned by the function.
      \par Synopsis: unsigned long long cscTester->DIBU()->Signal()->getCBits(std::vector<unsigned long long>& cBitValue)
      \param[out] cBitValue - the vector of CBIT values for all signals, each element is 64 bits. Unused bits should be ignored.
      \return unsigned long long - the first 64 bits, unused bits should be ignored.
      \see Detailed example in setCBits(std::vector<unsigned long long>&) 
   */ 
   virtual unsigned long long getCBits(std::vector<unsigned long long>& cBitValue) = 0;

   /**
    Reads back the CBIT (Utility Control Bits) values using the sense line of 
    the CBIT driver for the specified signal or signal group on the first active site. 
    This output comes from a comparator with a fixed threshold (around 1.65V).
    Therefore, the value returned may be different than that returned by getCBits().
    When this function is used to monitor the state of the CBIT as a relay driver, 
    the utility supply P12V must be enabled to supply a pull up voltage. If P12V is
    not enabled and there is no external circuitry that biases the line, the readback 
    will always return a 0.
    \par Synopsis: unsigned long long cscTester->DIBU()->Signal()->readCBits()
    \return unsigned long long - the CBITS for up to 64 signals, unused bits should be ignored.
    \pre Exceptions:
    \n If this function is invoked for any signal that is not associated with CBIT channels, a run-time error will be displayed.
    \see Detailed example in setCBits(const unsigned M64_LONG_LONG_WHEE) 
    \n Replace getCBits() with readCBits()
   */ 
   virtual unsigned long long readCBits() = 0;

   /**
      Reads back the CBIT (Utility Control Bits) values using the sense line of
      the CBIT driver for the specified signal or signal group on the first active site. 
      It is similar to readCBits() but this function returns a 
      vector of unsigned long long that is used to return the values of more than 64 signals.
      The first 64-bit element holds bits0 to bit63, the second element holds bit64 to bit127 and so on.
      \par Synopsis: unsigned long long cscTester->DIBU()->Signal()->readCBits(std::vector<unsigned long long>& cBitValue)
      \param[out] cBitValue - the vector of CBIT values for all signals, each element is 64 bits. Unused bits should be ignored.
      \return unsigned long long - the first 64 bits, unused bits should be ignored.
      \see Detailed example in getCBits(vector<unsigned long long>&)
      \n Replace getCBits() with readCBits()
   */ 
   virtual unsigned long long readCBits(std::vector<unsigned long long>& cBitValue) = 0;
   
   /**
    Turns on all of the CBIT channels associated with the given signal or signal group.
    Logic inversion occurs before the open collector driver. Therefore, 'Turn on', which 
    corresponds to 'setting open collector output grounded', is equivalent to setting '0' 
    as the CBIT value.
    \par Synopsis: void cscTester->DIBU()->Signal()->turnOnCBits()
    \return void
    \pre Exceptions:
    \n If this function is invoked for any signal that is not associated with CBIT channels, a run-time error will be displayed.
    \par Example 
    \code
    // turn on "CBIT_ODD" and turn off "CBIT_EVEN"
    cscTester->DIBU()->Signal("CBIT_ODD")->turnOnCBits();
    cscTester->DIBU()->Signal("CBIT_EVEN")->turnOffCBits();
    \endcode
   */ 
   virtual void turnOnCBits() = 0;

   /**
    Turns off all of the CBIT channels associated with the given signal or signal group.
    Logic inversion occurs before the open collector driver. Therefore, 'Turn off' action, 
    which corresponds to 'setting open collector output Hi-Z.', is equivalent of setting '1'
    as the CBIT bit value.
    \par Synopsis: void cscTester->DIBU()->Signal()->turnOffCBits()
    \return void
    \pre Exceptions:
    \n If this function is invoked for any signal that is not associated with CBIT channels, a run-time error will be displayed.
    \see Detailed example in turnOnCBits()
    */ 
   virtual void turnOffCBits() = 0;

   /**
    Connects the Calbus relays for the specified signal or signal group.
    \par Synopsis: void cscTester->DIBU()->Signal()->connect()
    \return void
    \pre Exceptions:
    \n If this function is invoked for any signal that is not associated with the Calbus, a run-time error will be displayed.
    \par Example 
    \code
    cscTester->DIBU()->Signal("CAL_BUS_RELAY")->connect();
    \endcode
    */ 
   virtual void connect() = 0;

   /**
    Disconnects the Calbus relays for the specified signal or signal group.
    \par Synopsis: void cscTester->DIBU()->Signal()->disconnect()
    \return void
    \pre Exceptions:
    \n If this function is invoked for any signal that is not associated with the Calbus, a run-time error will be displayed.
    \par Example 
    \code
    cscTester->DIBU()->Signal("CAL_BUS_RELAY")->disconnect();
    \endcode
   */ 
   virtual void disconnect() = 0;

   /**
    Reads back the status of the Calbus relay for the specified signal or signal group
    on the first active site. If a signal group is specified, the first signal element of the 
    first active site is used to get the status.
    \par Synopsis: CSCConnectStatus cscTester->DIBU()->Signal()->getConnectStatus()
    \return CSCConnectStatus
    \arg CONNECT
    \arg DISCONNECT
    \pre Exceptions:
    \n If this function is invoked for any signal that is not associated with the Calbus, a run-time error will be displayed.
    \par Example 
    \code 
    CSCConnectStatus status = cscTester->DIBU()->Signal("CAL_BUS_RELAY")->getConnectStatus();
    if ( status == CONNECT )
        cout << "CAL_BUS_RELAY is connected." << std::endl;
    else 
        cout << "CAL_BUS_RELAY is disconnected." << std::endl;
    \endcode
   */
   virtual CSC::DMD::CSCConnectStatus getConnectStatus() = 0;

   /**
    Turns on (enables) the utility power supply for the specified signal or signal group.
    If KEEP_ON mode is specified, the power supply will be left on at EOT. In this case turn
    the power supply off in the user_unload() function.
    \par Synopsis: void cscTester->DIBU()->Signal()->turnOnSupply(CSCSupplyMode supplyMode)
    \param[in] supplyMode supply mode - Enum.
    \arg AUTO_OFF - Turn the power supply off at EOT
    \arg KEEP_ON -  Leave the power supply on at EOT
    \return void
    \pre Exceptions:
    \n If this function is invoked for a signal that is not associated with utility supply channels, an error exception will be thrown.
    \par Example 
    \code
    cscTester->DIBU()->Signal("P5V")->turnOnSupply(KEEP_ON);
    \endcode
   */ 
   virtual void turnOnSupply(CSC::DMD::CSCSupplyMode supplyMode) = 0;

   /**
    Turns off (disables) the utility power supply for the specified signal or signal group.
    \par Synopsis: void cscTester->DIBU()->Signal()->turnOffSupply()
    \return void
    \pre Exceptions:
    \n If this function is invoked for a signal that is not associated with utility supply channels, an error exception will be thrown.
    \par Example 
    \code
    cscTester->DIBU()->Signal("P5V")->turnOffSupply();
    \endcode
   */ 
   virtual void turnOffSupply() = 0;

   /**
    Reads back the status of the utility power supply for the specified signal or signal group
    on the first active site. If a signal group is specified, the first signal element of the 
    first active site is used to get the status.
    \par Synopsis: CSCSupplyStatus cscTester->DIBU()->Signal()->getSupplyStatus()
    \return CSCSupplyStatus
    \arg SUPPLY_ON - enabled
    \arg SUPPLY_OFF - disabled
    \pre Exceptions:
    \n If this function is invoked for a signal that is not associated with utility supply channels, an error exception will be thrown.
    \par Example 
    \code
    CSCSypplyStatus status = cscTester->DIBU()->Signal("P5V")->getSupplyStatus();
    if ( status == SUPPLY_ON )
        cout << "P5V is enabled." << std::endl;
    else
        cout << "P5V is disabled." << std::endl;
    \endcode
   */ 
   virtual CSC::DMD::CSCSupplyStatus getSupplyStatus() = 0;

   /**
    Returns the DIBU channel type assigned to the specified signal or signal group
    on the first active site. If a signal group is specified, the first signal element of the 
    first active site is used to get the status.
    \par Synopsis: CSCDIBUChannelType cscTester->DIBU()->Signal()->getChannelType()
    \return CSCDIBUChannelType
    \arg DIBU_RES_UNKNOWN,      // internal use only
    \arg DIBU_HAS_NO_RESOURCE,  // internal use only
    \arg DIBU_MIXED_RESOURCE,   // internal user only
    \arg DIBU_CBIT,
    \arg DIBU_SUPPLY,
    \arg DIBU_DIBSENSE,
    \arg DIBU_CALBUS,
    \arg DIBU_GPIO,             // not available at this time
    \arg DIBU_IDPROM_I2C,       // not available at this time
    \arg DIBU_USER_I2C,         // not available at this time
    \arg DIBU_SPI               // not available at this time
    \par Example 
    \code
    std::vector<std::string> elemNames;
    std::vector<std::string>::iterator elemItr;
    cscTester->SignalMap()->Signal("DIBUSigs")->getMemberNames(elemNames);
    for (elemIter = elemNames.begin(); elemIter != elemNames.end(); ++elemIter)
    {
        CSCDIBUChannelType type = cscTester->DIBU()->Signal(*elemIter)->getDIBUChannelType();
	if ( type == DIBU_CBITS )
            cscTester->DIBU()->Signal(*elemIter)->turnOnCBits();
        else if (type == DIBU_SUPPLY)
            cscTester->DIBU()->Signal(*elemIter)->turnOnSupply();
	else if (type == DIBU_CALBUS)
            cscTester->DIBU()->Signal(*elemIter)->connect();
        else if (type == DIBSENSE) {
	   if (cscTester->DIBU()->Signal(*elemIter)->getDIBStatus() == DIB_ABSENT)
	       cout << "DIBU is Offline" << std::endl;
        }
    }
    \endcode
   */ 
   virtual CSC::DMD::CSCDIBUChannelType getChannelType() = 0;

   /**
    Generates a trigger.
    \par Synopsis: void cscTester->DIBU()->Signal()->trigger(CSCEventType trigType)
    \param[in] trigType trigger type - Enum.
    \arg EVTTYPE_SYS_TRIG_SRC0..EVTTYPE_SYS_TRIG_SRC9 - Event source to be triggered
    \return void
    \pre Exceptions:
    \n If this function is invoked with thrigget type parameter other than EVTTYPE_SYS_TRIG_SRC0..EVTTYPE_SYS_TRIG_SRC9, 
    \n it throws an exception.
    \n Note: EVTTYPE_SYS_TRIG_SRC8 and EVTTYPE_SYS_TRIG_SRC9 may not be available depending on the version of BPM in the system.
    \par Example 
    \code
    CSCEventRouteInterface* pRoute = cscTester->EventRouting()->createRoute("route0", REGISTERED, DISALLOW_LOCAL);
    pRoute->setSource("DIBU00", EVTTYPE_SYS_TRIG_SRC0);
    pRoute->addDestination("Vis00", EVTTYPE_VIS_TMU_START);
    pRoute->addDestination("DIBU00", EVTTYPE_SYS_TRIG_MON0);
    cscTester->EventRouting()->apply();
    cscTester->DIBU()->Signal("DIB00")->resetTriggerMonitor(EVTTYPE_SYS_TRIG_MON0);
    cscTester->DIBU()->Signal("DIB00")->trigger(EVTTYPE_SYS_TRIG_SRC0);
    if (cscTester->DIBU()->Signal("DIB00")->isTriggered(EVTTYPE_SYS_TRIG_MON0))
    {
        cout << "Trigger is fired" << endl;
    }
    else
    {
        cout << Error! "Trigger is not fired" << endl;
    }
    \endcode
   */ 
   virtual void trigger(CSC::DMD::CSCEventType trigType) = 0;

   /**
    Resets a trigger monitor.
    \par Synopsis: void cscTester->DIBU()->Signal()->resetTriggerMonitor(CSCEventType trigType)
    \param[in] trigType trigger type - Enum.
    \arg EVTTYPE_SYS_TRIG_MON0..EVTTYPE_SYS_TRIG_MON9 - Event monitor to be reset
    \return void
    \pre Exceptions:
    \n If this function is invoked with thrigget type parameter other than EVTTYPE_SYS_TRIG_MON0..EVTTYPE_SYS_TRIG_MON9, 
    \n it throws an exception.
    \par Example 
    \code
    CSCEventRouteInterface* pRoute = cscTester->EventRouting()->createRoute("route0", REGISTERED, DISALLOW_LOCAL);
    pRoute->setSource("DIBU00", EVTTYPE_SYS_TRIG_SRC0);
    pRoute->addDestination("Vis00", EVTTYPE_VIS_TMU_START);
    pRoute->addDestination("DIBU00", EVTTYPE_SYS_TRIG_MON0);
    cscTester->EventRouting()->apply();
    cscTester->DIBU()->Signal("DIB00")->resetTriggerMonitor(EVTTYPE_SYS_TRIG_MON0);
    cscTester->DIBU()->Signal("DIB00")->trigger(EVTTYPE_SYS_TRIG_SRC0);
    if (cscTester->DIBU()->Signal("DIB00")->isTriggered(EVTTYPE_SYS_TRIG_MON0))
    {
        cout << "Trigger is fired" << endl;
    }
    else
    {
        cout << Error! "Trigger is not fired" << endl;
    }
    \endcode
   */ 
   virtual void resetTriggerMonitor(CSC::DMD::CSCEventType trigType) = 0;


   /**
    Checks a trigger monitor.
    \par Synopsis: void cscTester->DIBU()->Signal()->isTriggered(CSCEventType trigType)
    \param[in] trigType trigger type - Enum.
    \arg EVTTYPE_SYS_TRIG_MON0..EVTTYPE_SYS_TRIG_MON9 - Event monitor to be reset
    \return bool
    \pre Exceptions:
    \n If this function is invoked with thrigget type parameter other than EVTTYPE_SYS_TRIG_MON0..EVTTYPE_SYS_TRIG_MON9, 
    \n it throws an exception.
    \par Example 
    \code
    CSCEventRouteInterface* pRoute = cscTester->EventRouting()->createRoute("route0", REGISTERED, DISALLOW_LOCAL);
    pRoute->setSource("DIBU00", EVTTYPE_SYS_TRIG_SRC0);
    pRoute->addDestination("Vis00", EVTTYPE_VIS_TMU_START);
    pRoute->addDestination("DIBU00", EVTTYPE_SYS_TRIG_MON0);
    cscTester->EventRouting()->apply();
    cscTester->DIBU()->Signal("DIB00")->resetTriggerMonitor(EVTTYPE_SYS_TRIG_MON0);
    cscTester->DIBU()->Signal("DIB00")->trigger(EVTTYPE_SYS_TRIG_SRC0);
    if (cscTester->DIBU()->Signal("DIB00")->isTriggered(EVTTYPE_SYS_TRIG_MON0))
    {
        cout << "Trigger is fired" << endl;
    }
    else
    {
        cout << Error! "Trigger is not fired" << endl;
    }
    \endcode
   */ 
   virtual bool isTriggered(CSC::DMD::CSCEventType trigType) = 0;

#ifndef DOXYGEN_SHOULD_SKIP_THIS
   /**
    Sets SPI transfer length in bits. Min value is 1, max value is 65536 (8192 bytes). Default value is 1 bit.
    \par Synopsis: cscTester->DIBU()->Signal()->setSPITransferLength(const unsigned int length)
    \param[in] length - the transfer length.
    \return void
    \pre Exceptions:
    If this function is invoked for any signal that is not associated with SPI channels, a run-time error will be displayed.
    \par Example
    \code
    // Assume STIL - Signal { sig00, sig01, sig02, sig03 }
    // set the transfer length value
    cscTester->DIBU()->Signal("sig00")->setSPITransferLength(64); // Transfer length is set to 64 bits
    // get the transfer length value
    unsigned int returnValue;
    returnValue = cscTester->DIBU()->Signal("sig00")->getSPITransferLength();
    printf("Transfer length = %d\n, returnValue);
    \endcode
    Output: Transfer length = 64
   */ 
   virtual void setSPITransferLength(const unsigned int length) = 0;

   /**
    Returns SPI transfer length. If specified signal corresponds to multiple channels, data is read for the first channel only.
    \par Synopsis: cscTester->DIBU()->Signal()->getSPITransferLength()
    \return unsigned int - the transfer length.
    \pre Exceptions:
    If this function is invoked for any signal that is not associated with SPI channels, a run-time error will be displayed.
    \par Example
    \code
    // Assume STIL - Signal { sig00, sig01, sig02, sig03 }
    // set the transfer length value
    cscTester->DIBU()->Signal("sig00")->setSPITransferLength(64); // Transfer length is set to 64 bits
    // get the transfer length value
    unsigned int returnValue;
    returnValue = cscTester->DIBU()->Signal("sig00")->getSPITransferLength();
    printf("Transfer length = %d\n, returnValue);
    \endcode
    Output: Transfer length = 64
   */ 
   virtual unsigned int getSPITransferLength() = 0;

   /**
    Sets SPI clock frequency in MHz. Min value is 0.781MHz, max value is 25MHz. Valid values can be calculated using 
    formula: 50 / (X + 1) * 2, where X is an integer value between 0 and 31. If parameter value does not 
    match the formula, it will be rounded to closest lower supported frequency, Default value is 25MHz.
    \par Synopsis: cscTester->DIBU()->Signal()->setSPIClockRate(const double frequency)
    \param[in] frequency - SPI clock frequency.
    \return void
    \pre Exceptions:
    If this function is invoked for any signal that is not associated with SPI channels, a run-time error will be displayed.
    \par Example
    \code
    // Assume STIL - Signal { sig00, sig01, sig02, sig03 }
    // set the clock rate value
    cscTester->DIBU()->Signal("sig00")->setSPIClockRate(0.8); // Try to setup clock frequency to 0.8MHz
    // get the clock rate
    double returnValue;
    returnValue = cscTester->DIBU()->Signal("sig00")->getSPIClockRate(); // Since 0.8MHz is not supported, it's rounded to the closest lower one (0.781MHz)
    printf("Clock frequency = %d\n, returnValue);
    \endcode
    Output: Clock frequency = 0.781
   */ 
   virtual void setSPIClockRate(const double frequency) = 0;

   /**
    Returns SPI clock frequency in MHz. If specified signal corresponds to multiple channels, data is read for the first channel only.
    \par Synopsis: cscTester->DIBU()->Signal()->getSPIClockRate()
    \return double - SPI clock frequency.
    \pre Exceptions:
    If this function is invoked for any signal that is not associated with SPI channels, a run-time error will be displayed.
    \par Example
    \code
    // Assume STIL - Signal { sig00, sig01, sig02, sig03 }
    // set the clock rate value
    cscTester->DIBU()->Signal("sig00")->setSPIClockRate(0.8); // Try to setup clock frequency to 0.8MHz
    // get the clock rate
    double returnValue;
    returnValue = cscTester->DIBU()->Signal("sig00")->getSPIClockRate(); // Since 0.8MHz is not supported, it's rounded to the closest lower one (0.781MHz)
    printf("Clock frequency = %d\n, returnValue);
    \endcode
    Output: Clock frequency = 0.781
   */ 
   virtual double getSPIClockRate() = 0;

   /**
    Sets SPI data bit transfer order. Default value is MSB transfered first.
    \par Synopsis: cscTester->DIBU()->Signal()->setSPITransferOrder(const CSC::DMD::CSCSPITransferOrder transferOrder)
    \param[in] transferOrder - SPI data bit transfer order.
    \arg XFERORDER_MSB_FIRST - MSB transfered first
    \arg XFERORDER_LSB_FIRST - LSB transfered first
    \return void
    \pre Exceptions:
    If this function is invoked for any signal that is not associated with SPI channels, a run-time error will be displayed.
    \par Example
    \code
    // Assume STIL - Signal { sig00, sig01, sig02, sig03 }
    // set the data bit transfer oreder
    cscTester->DIBU()->Signal("sig00")->setSPITransferOrder(XFERORDER_LSB_FIRST); // LSB transfered first
    // get the transfer length value
    CSC::DMD::CSCSPITransferOrder returnValue;
    returnValue = cscTester->DIBU()->Signal("sig00")->getSPITransferOrder();
    if (returnValue == XFERORDER_LSB_FIRST)
    {
        cout << "SPI data is transfered LSB first" << endl;
    }
    else
    {
        cout << "SPI data is transfered MSB first" << endl;
    }
    \endcode
    Output: SPI data is transfered LSB first
   */ 
   virtual void setSPITransferOrder(const CSC::DMD::CSCSPITransferOrder transferOrder) = 0;

   /**
    Returns SPI data bit transfer order. If specified signal corresponds to multiple channels, data is read for the first channel only.
    \par Synopsis: cscTester->DIBU()->Signal()->getSPITransferOrder()
    \return CSC::DMD::CSCSPITransferOrder - SPI data bit transfer order.
    \arg XFERORDER_MSB_FIRST - MSB transfered first
    \arg XFERORDER_LSB_FIRST - LSB transfered first
    \pre Exceptions:
    If this function is invoked for any signal that is not associated with SPI channels, a run-time error will be displayed.
    \par Example
    \code
    // Assume STIL - Signal { sig00, sig01, sig02, sig03 }
    // set the data bit transfer oreder
    cscTester->DIBU()->Signal("sig00")->setSPITransferOrder(XFERORDER_LSB_FIRST); // LSB transfered first
    // get the transfer length value
    CSC::DMD::CSCSPITransferOrder returnValue;
    returnValue = cscTester->DIBU()->Signal("sig00")->getSPITransferOrder();
    if (returnValue == XFERORDER_LSB_FIRST)
    {
        cout << "SPI data is transfered LSB first" << endl;
    }
    else
    {
        cout << "SPI data is transfered MSB first" << endl;
    }
    \endcode
    Output: SPI data is transfered LSB first
   */ 
   virtual CSC::DMD::CSCSPITransferOrder getSPITransferOrder() = 0;

   /**
    Write data using SPI interface. If transfer length is more than 32 bits, several consequitive writes 
    are needed to transfer the data. If transfer length is less than 32 bits, only first lower or higher bits 
    are get transported depending on the shift direction (LSB first or MSB first). This is blocking call. 
    If SPI bus time outs, then an exception will be thrown.
    \par Synopsis: cscTester->DIBU()->Signal()->writeSPI(const unsigned int data)
    \param[in] data - data to be transfered.
    \return void
    \pre Exceptions:
    If this function is invoked for any signal that is not associated with SPI channels, a run-time error will be displayed.
    If SPI bus time outs, a run-time error will be displayed.
    \par Example
    \code
    // Assume STIL - Signal { sig00, sig01, sig02, sig03 }
    cscTester->DIBU()->Signal("sig00")->setSPITransferLength(64); // Transfer length is set to 64 bits (2 writes)
    // write data to SPI
    cscTester->DIBU()->Signal("sig00")->writeSPI(0xFFFFFFFF); // Write first word
    cscTester->DIBU()->Signal("sig00")->writeSPI(0xFFFFFFFF); // Write second word
    // read data from SPI
    unsigned int word0, word1;
    word0 = cscTester->DIBU()->Signal("sig00")->readSPI(); // Read first word
    word1 = cscTester->DIBU()->Signal("sig00")->readSPI(); // Read second word
    \endcode
   */ 
   virtual void writeSPI(const unsigned int data) = 0;

   /**
    Reads data using SPI interface. This is blocking call. If SPI bus time outs, then an exception will be thrown.
    If specified signal corresponds to multiple channels, data is read for the first channel only.
    \par Synopsis: cscTester->DIBU()->Signal()->readSPI()
    \return unsigned int - data from SPI interface.
    \pre Exceptions:
    If this function is invoked for any signal that is not associated with SPI channels, a run-time error will be displayed.
    If SPI bus time outs, a run-time error will be displayed.
    \par Example
    \code
    // Assume STIL - Signal { sig00, sig01, sig02, sig03 }
    cscTester->DIBU()->Signal("sig00")->setSPITransferLength(64); // Transfer length is set to 64 bits (2 writes)
    // write data to SPI
    cscTester->DIBU()->Signal("sig00")->writeSPI(0xFFFFFFFF); // Write first word
    cscTester->DIBU()->Signal("sig00")->writeSPI(0xFFFFFFFF); // Write second word
    // read data from SPI
    unsigned int word0, word1;
    word0 = cscTester->DIBU()->Signal("sig00")->readSPI(); // Read first word
    word1 = cscTester->DIBU()->Signal("sig00")->readSPI(); // Read second word
    \endcode
   */ 
   virtual unsigned int readSPI() = 0;

   /**
    Turns on (enables) the SPI power. By default SPI power is turned off.
    \par Synopsis: cscTester->DIBU()->Signal()->enableSPI()
    \return void
    \pre Exceptions:
    \n If this function is invoked for a signal that is not associated with utility supply channels, an error exception will be thrown.
    \par Example
    \code
    // Assume STIL - Signal { sig00, sig01, sig02, sig03 }
    cscTester->DIBU()->Signal("sig00")->enableSPI();
    if (cscTester->DIBU()->Signal("sig00")->isSPIEnabled())
    {
        cout << "SPI power is enabled!" << endl;
    }
    else
    {
        cout << "SPI power is disabled!" << endl;
    }
    \endcode
    Output: SPI power is enabled!
   */ 
   virtual void enableSPI() = 0;

   /**
    Turns off (disables) the SPI power. By default SPI power is turned off.
    \par Synopsis: cscTester->DIBU()->Signal()->disableSPI()
    \return void
    \pre Exceptions:
    \n If this function is invoked for a signal that is not associated with utility supply channels, an error exception will be thrown.
    \par Example
    \code
    // Assume STIL - Signal { sig00, sig01, sig02, sig03 }
    cscTester->DIBU()->Signal("sig00")->disableSPI();
    if (cscTester->DIBU()->Signal("sig00")->isSPIEnabled())
    {
        cout << "SPI power is enabled!" << endl;
    }
    else
    {
        cout << "SPI power is disabled!" << endl;
    }
    \endcode
    Output: SPI power is disabled!
   */ 
   virtual void disableSPI() = 0;

   /**
    Returns whether SPI power is turned on (enabled). If specified signal corresponds to multiple channels, data is read for the first channel only.
    \par Synopsis: cscTester->DIBU()->Signal()->isSPIEnabled()
    \return bool - flag indicating if SPI power is enabled.
    \pre Exceptions:
    \n If this function is invoked for a signal that is not associated with utility supply channels, an error exception will be thrown.
    \par Example
    \code
    // Assume STIL - Signal { sig00, sig01, sig02, sig03 }
    cscTester->DIBU()->Signal("sig00")->enableSPI();
    if (cscTester->DIBU()->Signal("sig00")->isSPIEnabled())
    {
        cout << "SPI power is enabled!" << endl;
    }
    else
    {
        cout << "SPI power is disabled!" << endl;
    }
    \endcode
    Output: SPI power is enabled!
   */ 
   virtual bool isSPIEnabled() = 0;

   /**
    Sets timeout for SPI read/write operations in seconds. Default timeout is calculated based on 
    (transfer length * (1 / clockRate) * 2).
    \par Synopsis: cscTester->DIBU()->Signal()->setSPITimeout(const double timeout)
    \param[in] timeout - timeout for SPI read/write operations.
    \return void
    \pre Exceptions:
    If this function is invoked for any signal that is not associated with SPI channels, a run-time error will be displayed.
    \par Example
    \code
    // Assume STIL - Signal { sig00, sig01, sig02, sig03 }
    // set timeout value
    cscTester->DIBU()->Signal("sig00")->setSPITimeout(1.0); // Set timeout value to 1 second
    // get timeout value
    double returnValue;
    returnValue = cscTester->DIBU()->Signal("sig00")->getSPITimeout();
    printf("SPI Timeout = %f sec.\n, returnValue);
    \endcode
    Output: SPI Timeout = 1.0 sec.
   */ 
   virtual void setSPITimeout(const double timeout) = 0;

   /**
    Returns timeout for SPI read/write operations in seconds. If specified signal corresponds to multiple channels, 
    data is read for the first channel only.
    \par Synopsis: cscTester->DIBU()->Signal()->getSPITimeout()
    \return double - timeout for SPI read/write operations.
    \pre Exceptions:
    If this function is invoked for any signal that is not associated with SPI channels, a run-time error will be displayed.
    \par Example
    \code
    // Assume STIL - Signal { sig00, sig01, sig02, sig03 }
    // set timeout value
    cscTester->DIBU()->Signal("sig00")->setSPITimeout(1.0); // Set timeout value to 1 second
    // get timeout value
    double returnValue;
    returnValue = cscTester->DIBU()->Signal("sig00")->getSPITimeout();
    printf("SPI Timeout = %f sec.\n, returnValue);
    \endcode
    Output: SPI Timeout = 1.0 sec.
   */ 
   virtual double getSPITimeout() = 0;
#endif /* DOXYGEN_SHOULD_SKIP_THIS */

};



#endif /* INCLUDE_RTOM_CSCDIBUInterface_H_HEADER_INCLUDED_BF3EFA5C */
