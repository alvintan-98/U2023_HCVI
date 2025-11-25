////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:  Adapterboard.h
// Created: Friday July 13, 2007
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2007/07/13       Initial implementation
//
////////////////////////////////////////////////////////////////////////////////

#pragma once

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include "UnisonVars.h"
#include "UTL_OA_PinType.h"

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************
namespace UTL
{
    /** @file
    @brief Defines @ref AdapterboardAPIs "Adapterboard" object APIs */
    /** @defgroup AdapterboardAPIs Adapterboard
    @{
    @ingroup ObjectAccess
    @par Description
            
    The Adapterboard object is a reference to an instance of the Unison 
    Adapterboard object as programmed by the 
    <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=section_PackageTool">Package Tool</a>.
    The Adapterboard
    object provides access to the parameters of the Adapterboard object for read
    and situational modification.
            
    @par Instantiation
            
    The Adapterboard object is a reference object. It is not possible to 
    create or delete Adapterboard objects. Please use the PackageTool
    or the %Object tab in the TestTool browser to perform these operations.
    */
    // STRUCT DECLARATIONS *****************************************************
    /** @brief Adapterboard pin information structure used by @ref Adapterboard::GetPinInfo() "GetPinInfo()" */
    struct AdapterPinInfo  
    {
        StringS PinName;       /**< Name of DUT pin */
        PinML   Pin;           /**< PinML of DUT pin */
        StringS PPId;          /**< Package Pin Identifier */
        PinType Type;          /**< PinType reference */
        IntM    Channels;      /**< Per site channel number */
        IntM    Slots;         /**< Per site slot number */
    };

    //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
    /** @brief %Object used for pin resource mapping, pin types*/
    class Adapterboard : public Object
    {
        public:
            /**
            Constructor
            @par Synopsis
            - Adapterboard myAdapterboard();
            
            @par Description
                    
            The constructor allows creation of an uninitialized Adapterboard object.
            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors
            No errors apply.
            @par Examples
            @code
            Adapterboard adapter;
            @endcode
            @par See also
            - Object::GetType() - Use of object type enumeration.
            - GetObject() function - Find object with faults enabled.
            */
            Adapterboard();
            /**
            @par Synopsis
            - Adapterboard myAdapterboard(Name);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ StringS Name }
                 @cell{ I }
                 @cell{ Structured variable of type StringS that the compiler will create from a string as needed. }
              @endrow
            @endtable
            @par Description
                      
            The string initialization constructor is a convenient way to lookup a Unison object by name.
            This services is functionally the same as the global GetObject function. If
            the Unison object is not found it will fault, forcing the developer to fix
            the situation.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Name }
                 @cell{ Name of Unison object to look up in the form of a StringS structured variable. }
              @endrow
            @endtable
            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors
            - ERR0013 - %Object not found.
            - ERR0014 - %Object does not match type.
            @par Examples
            @code
            Adapterboard adapter1 = "DualSiteBGA";
            @endcode
            @par See also
            - Object::GetType() - Use of object type enumeration.
            - GetObject() function - Find object with faults enabled.
            */
            Adapterboard(const StringS & name);
            /** See @ref Adapterboard(const StringS & name) */
            Adapterboard(const char * name);
            /** See @ref Adapterboard(const StringS & name) */
            Adapterboard(const Object &);      
            /** See @ref Adapterboard(const StringS & name) */
            Adapterboard(const Adapterboard &);
            /** See @ref Adapterboard(const StringS & name) */
            explicit Adapterboard(const MagicVar &);
            ~Adapterboard();
        
            /**
            @anchor AdapterboardOperEqual "Operator ="
            @par Synopsis
            - Adapterboard myAdapterboard = Name;
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ StringS Name }
                 @cell{ I }
                 @cell{ Structured variable of type StringS that the compiler will create from a string as needed. }
              @endrow
            @endtable
            @par Description
                      
            The equal operator is a convenient way to lookup a Unison object by name.
            This services is functionally the same as the global GetObject function. If
            the Unison object is not found it will fault, forcing the developer to fix
            the situation.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Name }
                 @cell{ Name of Unison object to look up in the form of a StringS structured variable. }
              @endrow
            @endtable
            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors
            - ERR0013 - %Object not found.
            - ERR0014 - %Object does not match type.
            @par Examples
            @code
            adapter1 = "FourSiteBGA";
            @endcode
            @par See also
            - GetType() - Use of object type enumeration.
            - GetObject() function - Find object with faults enabled.
            */
            Adapterboard &operator = (const Object &);
            /** See @ref AdapterboardOperEqual */
            Adapterboard &operator = (const Adapterboard &);
            /** @cond OMIT */
            OA_INHERIT_ASSIGN(Object);
            /** @endcond */
        
            int GetNumberOfSerMaps() const;
	    SerMap GetSerMap( const int index ) const;
            SerMap GetSerMap( const StringS &name ) const;
            SerMap GetSerMap( const char *name) const;

            /**
            @par Synopsis
            - int myPinCount = myAdapterboard.GetNumberOfPins ();
            @par Description
                    
            The NumberOfPins method returns the number of DUT pin definitions in the referenced Adapterboard object.
                    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @startcell
                    Integer representing the number of DUT pin definitions in the referenced Adapterboard object. 
                    If the Adapterboard object is invalid, this method will return zero. 
                 @endcell
              @endrow
            @endtable
            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors
            - ERR0010 - Invalid object
            @par Examples
            @code
            int pin_count = adapter1.GetNumberOfPins();
            @endcode
            @par See also
            - GetPinInfo() - obtaining Adapterboard pin information.
            */
            int GetNumberOfPins() const;
            /**
            @par Synopsis
            
            - AdapterPinInfo myInfo = myAdapterboard.GetPinInfo (Index);
            - AdapterPinInfo myInfo = myAdapterboard.GetPinInfo (Pin);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int Index }
                 @cell{ I }
                 @cell{ An integer value greater than or equal to zero and less than the value returned from the NumberOfPins method. }
              @endrow
              @startrow
                 @cell{ PinML Pin }
                 @cell{ I }
                 @cell{ Valid PinML object. }
              @endrow
            @endtable
            @par Description
                      
            The GetPinInfo method returns a structure containing the
            information assigned to a DUT pin in the referenced Adapterboard object based
            off a specified pin index or specified PinML object.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Index }
                 @startcell
                    Index of pin in the referenced Adapterboard object. This variation of the method is typically used 
                    to sequence through all the pins in the Adapterboard. 
                 @endcell
              @endrow
              @startrow
                 @cell{ Pin }
                 @cell{ Specific PinML to be found within the Adapterboard object.  }
              @endrow
              @startrow
                 @cell{ Return }
                 @startcell
                   Pin information structure AdapterPinInfo:
                   - StringS PinName - Name of DUT pin as defined in the PackageTool. 
                   - PinML Pin - PinML of DUT pin as assigned by the system software.  
                   - StringS PPId - Package Pin Identifier as defined in the PackageTool.  
                   - PinType Type - PinType reference as assigned in the PackageTool.  
                   - IntM Channels - Per site slot channel number as assigned in the PackageTool.
                   - IntM Slots - Per site slot number as assigned in the PackageTool.
                @endcell
              @endrow
            @endtable
            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors
            - ERR0001 - Invalid pins
            - ERR0002 - Invalid parameter
            - ERR0010 - Invalid object
            @par Examples
            
            @code
            int num_pins = adapter1.GetNumberOfPins();
            cout << "Printing out pin names for " << adapter1.GetName() << "\n";
            for (int ii = 0; ii < num_pins; ii++) {
               AdapterPinInfo PinInfo = adapter1.GetPinInfo(ii);
               cout << "Index " << ii << ": " << PinInfo.PinName << "\n";
            }
            @endcode
            
            This routine checks that all pins have the expected hardware resources:
            @code
            BoolS CheckPinResources(PinML Pins, StringS ExpectedResource)
            { // returns true if all sites of all pins are assigned the expected resource
              Adapterboard thisAdapter = TestProg.GetActiveAdapterboard();
              BoolM1D SiteSlotsValid(Pins.GetNumPins(), false);
              for (PinMLIter pin = Pins.Begin(); ! pin.End(); ++pin) {
                  AdapterPinInfo PinInfo = thisAdapter.GetPinInfo(*pin);
                  IntM PinSlots = PinInfo.Slots;
                  IntM SlotChannels = PinInfo.Channels;
                  BoolS SlotValid = false;
                  for (SiteIter site = ActiveSites.Begin(); ! site.End() ; ++site) {
                      StringS1D InstrumentFound = SYS.GetHardwareType( PinSlots[*site], SlotValid);
                      if (SlotValid) {
                          for (RStringS1DIter instr = InstrumentFound.Begin(); ! instr.End(); ++instr) {
                              std::cout << "Pin: " << *pin << " Site" << *site << " Slot: " << PinSlots[*site] << " Channel " << SlotChannels[*site] << "  " << *instr << std::endl;
                              if (*instr == ExpectedResource) {
                                  SiteSlotsValid[*site] = true;
                                  }
                              }
                          } 
                      else {
                          std::cout << "Pin: " << *pin << "Slot: " << PinSlots[*site] << " is empty" << std::endl;
                          }
                      } 
                  }
	            return SiteSlotsValid.AllNotEqual(false);
            }
           @endcode
            @par See also
                   
            - @ref UTL_SYSTEM::GetHardwareType() "SYS.GetHardwareType()" - read the instrument name(s) for the board in the slot
            - PinType object - Various services.
                   
            */
            AdapterPinInfo GetPinInfo(const int) const;
            /** See @ref GetPinInfo() */
            AdapterPinInfo GetPinInfo(const PinML&) const;
            /**
            @par Synopsis
            - int mySiteCount = myAdapterboard.GetNumberOfSites ();
            
            @par Description
                    
            The GetNumberOfSites returns the number of sites that the
            Adapterboard object is programmed to support. Once set as the active
            Adapterboard without configuration errors, this number will be the number of
            Loaded Sites.
                    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @startcell
                    Integer representing the number of sites the Adapterboard is programmed to support.
                    If the Adapterboard object is not valid or the Adapterboard object is empty, this method will return zero.
                 @endcell
              @endrow
            @endtable
            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors
            - ERR0010 - Invalid object
            @par Examples
            @code
            int num_sites = adapter1.GetNumberOfSites();
            @endcode
            @par See also
            - Sites object - Various services.
            - LoadedSites object - Loaded sites information.
            */
            int GetNumberOfSites() const;
            /**
            @par Synopsis
            - PinML myPins = myAdapterboard.GetPinList ();
            
            @par Description
                    
            The GetPinList method returns a PinML object representing all the DUT pins assigned to the Adapterboard object.
                    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @startcell
                    PinML object representing the pinlist of the Adapterboard object. This pinlist will 
                    include all DUT pin assignments including NC pins. 
                 @endcell
              @endrow
            @endtable
            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors
            - ERR0010 - Invalid object
            @par Examples
            @code
            PinML all_pins = adapter1.GetPinList();
            @endcode
            @par See also
            - PinML object - Various services.
            */
            PinML GetPinList() const;
            /**
            @par Synopsis
            - FloatM myRTD = myAdapterboard.GetCalibrationRTD (Pin);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ PinML Pin }
                 @cell{ I }
                 @cell{ Valid PinML object and part of the Unison Adapterboard object. }
              @endrow
            @endtable
            @par Description
                      
            The GetCalibrationRTD method is used to access any timing calibration round 
            trip delay (RTD) assignment made for the Adapterboard object
            on the specified pin.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Pin }
                 @cell{ PinML object of the DUT pin to get the information from. }
              @endrow
              @startrow
                 @cell{ Return }
                 @startcell
                    FloatM variable representing the values assigned per site. If there were no values
                    assigned on a given site, the value returned for that site will be negative 100. 
                 @endcell
              @endrow
            @endtable
            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors
            - ERR0001 - Invalid pins
            - ERR0010 - Invalid object
            @par Examples
            @code
            FloatML rtd_values = adapter1.GetCalibrationRTD(pin);
            @endcode
            @par See also
            - PinML object - Various services. 
            */
            FloatML GetCalibrationRTD (const PinML&) const;
            /**
            @par Synopsis
            - myAdapterboard.SetCalibrationRTD (Pin, Value);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ PinML Pin }
                 @cell{ I }
                 @cell{ Valid PinML object and part of the Unison Adapterboard object. }
              @endrow
              @startrow
                 @cell{ FloatM Value }
                 @cell{ I }
                 @cell{ Calibration values\, one per site. }
              @endrow
            @endtable
            @par Description
                      
            The SetCalibrationRTD method is used to program the round trip
            delay (RTD) value for a specified DUT pin to a specified value per site. Any
            change to a value determined by the Adapterboard object will mark timing
            calibration as dirty and result in an attempt to recalibration the tester.
            Caution should be taken when using this method.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Pin }
                 @cell{ PinML object of the DUT pin to set the information to. }
              @endrow
              @startrow
                 @cell{ Value }
                 @startcell
                    FloatM variable representing the value per site. Any negative number will reset the 
                    RTD value for the site, telling the system software to measure the RTD for that digital channel.
                 @endcell
              @endrow
            @endtable
            @par Context
            This method can only be called during program configuration or
            before start of Flow execution. Any attempt to update the Adapterboard out of
            this context will be considered a fault.
            @par Restrictions
            No restrictions apply.
            @par Errors
            - ERR0001 - Invalid pins
            - ERR0010 - Invalid object
            - ERR0011 - Called out of context
            @par Examples
            @code
            Adapterboard this_adapter = TestProg.GetActiveAdapterboard();
            if ((this_adapter.GetNumberOfSites() > 2) && (DIBSN < 1000)) {
               // Fix the RTD for Site 3 
               PinML Pin = "Data01";
               FloatML Values = this_adapter.GetCalibrationRTD(Pin);
               Values[SITE_3] = 3.36nsec;
               this_adapter.SetCalibrationRTD(Pin, Values);
            }
            @endcode
            @par See also
            - PinML object - Various services.
            */
            void SetCalibrationRTD (const PinML&, const FloatML&);


            void UpdateResourceCache();
        
            /**
            @par Synopsis
            - Adapterboard myAdapterboard = Adapterboard::Find(Name);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ StringS Name }
                 @cell{ I }
                 @cell{ Structured variable of type StringS that the compiler will create from a string as needed. }
              @endrow
            @endtable
            @par Description
                      
            The Find static method is used to look up a Unison Adapterboard based on a specified name.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Name }
                 @cell{ Name of Unison Adapterboard to look up in the form of a StringS structured variable. }
              @endrow
              @startrow
                 @cell{ Return }
                 @startcell
                    Variable of type Adapterboard which will be either invalid or a valid reference to the requested Adapterboard.
                    If the Name parameter matches a Unison object of a different type than Adapterboard, an invalid object
                    reference will be returned.
                 @endcell
              @endrow
            @endtable
            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors
            No errors apply.
            @par Examples
            @code
            Adapterboard adapter1 = Adapterboard::Find("DualSiteBGA");
            if (adapter1.Valid()) {
            }
            @endcode
            @par See Also
            - TestProgram::GetActiveAdapterboard() - obtaining active Adapterboard.
            - FindObject() function - Look up of an existing object by name.
            */
            static Adapterboard Find(const StringS &);  // finds an object by name
            /**  See @ref Find(const StringS &) */
            static Adapterboard Find(const char *);     // finds an object by name
            
        private:
    };
    /** @} */
}
//------------------------------------------------------------------------------

