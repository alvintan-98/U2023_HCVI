/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

/** @file 
    @brief GDT support for drivers
    @ingroup Drivers */

#include "dev/GDTInstrument.h"
#include <sys/time.h> 
#include <vector>
#include <set>
#include <string>
#include <assert.h>
#include "dev/PinSupport.h"

/// GDT property base class
typedef EVD_GDTProperty   UTL_GDT_PROPERTY;

/// GDT operation base class
typedef EVD_GDTOperation  UTL_GDT_OPERATION;

/// GDT panel (aka tab) base class
typedef EVD_GDTLink       UTL_GDT_PANEL;

/// GDT instrument base class
class UTL_GDT_INSTRUMENT : public EVD_GDTInstrument 
//-------------------------------------------------------------------------------------
//  UTL_GDT_Instrument is a translator object.  It has NO public interfaces other than 
//   it's name and destructor so the parent <generic>instrument can delete it.
//   It is enterer through the EVD_GDTInstrument defined interfaces.
//   It provides translation to / from for the sub-classing UTL_GDT_Instrument objects.
//-------------------------------------------------------------------------------------
{
private :
	const std::string _myInstrumentName;

	const int _hw_type;

	//----------------------------------------------------------------------
	//----------------------------------------------------------------------
	// UTL_GDT_Instrument operates in a stack based environment, this helper 
	//  helps to assure this is maintained in a thread-safe manner.
	//-----
	//  EVO_GDT, calls the Apply/GetProp/PropCheck/DoOper routines with an EVD_GDTPinIdArray object.
	//   This is converted to a PinML value by this helper and saved in the UTL_GDT_Instrument.
	//   The Instrument implementation is then called and is expected to call back to the
	//    set/get property access methods.  These methods are only legally callable from the
	//    same thread within the parent call.
	//  This helper assure this is valid even through an exception.
	class ActiveHelper {
		UTL_GDT_INSTRUMENT &_par;
		void updatePinML(const EVD_GDTPinIdArray&);
		pthread_t captureThreadId();
	public:
		ActiveHelper(UTL_GDT_INSTRUMENT *inst, const EVD_GDTPinIdArray &idArr): _par(*inst) { 
			updatePinML(idArr);
			_par._threadId = captureThreadId();
		}
		~ActiveHelper() {
			_par._threadId = 0; // Done, normal or exception cleanup, clear thread lock.
		}
	private: // Disallow copies of any kind.
		ActiveHelper(const ActiveHelper&);
		ActiveHelper &operator=(const ActiveHelper&);
	};
        class SaveOperationPin {
        public:
            SaveOperationPin (int opPin) { _operationPinIdx = opPin; }
            ~SaveOperationPin() { _operationPinIdx = -1; }
            static int GetOperationPin() { return _operationPinIdx; }
            static bool InOperation() { return _operationPinIdx != -1; }
        private:
            static int _operationPinIdx;
        };
	//----------------------------------------------------------------------
	friend class ActiveHelper;
	//--Active context values, used to enforce context, only updated by ActiveHelper.
    pthread_t  _threadId;
	UTL::PinML _currentPins;
	UTL::SITE  _site;
    int   _physicalHwType; // the physical hw type currently being processed
    utl_HWAttr _physicalHwAttr;
    int GetPinIndex (const UTL::PinM pin) 
    {       
        int index =  IsPinlessType() ? 0 : _currentPins.Find(pin); 
        return index < 0 ? 0 : index;
        
     }
    bool IsPinlessType () { return (_currentPins.GetNumPins() == 0); }

    UTL_DRIVER *idriver;    // the driver that registered this GDT panel
	//------------------------------------------------------------------------------------
	//------------------------------------------------------------------------------------
	// Entry routines which create the PinML value and create the stack/thread context.
	//  It has NO public interfaces. 
	EVD_GDTProperty *stack_chkProp(int propId, const std::string&);
	EVD_GDTProperty *stack_chkProp(int propId, const UTL::PinML&, const std::string&);
	EVD_GDTProperty *stack_chkProp(int propId, const UTL::PinML&, const UTL::BasicVar&, const std::string&);
	EVD_GDTProperty *stack_chkProp(int propId, int pinIdx, const std::string&, int siteNum=-1);

	//-----------------------------------------
	// Prior required methods translated to new SV interfaces by base-class.
	//  Made private to assure only called by EVD_GDT thru the EVD_GDTInstrument baseclass.
	int ApplyProperties (const EVD_GDTPinIdArray&);
	int GetProperties   (const EVD_GDTPinIdArray&);
        int DoOperation     (int, const EVD_GDTPinIdArray&); // legacy compatability function, not used
        int DoOperation     (int, const EVD_GDTPinIdArray&, int);
	int PropertyCheck   (const EVD_GDTPinIdArray&);

	//-----------------------------------------
	// Deprecated method in UTL.  For EVD users, do appropriate action.
	int	IsPinIdValid( int resource );

    void ReportError (const char *function, EVD_GDTProperty *myProp);
protected:
	/// Constructor. It takes a hardware type ID and an instrument name for use in headings.
	UTL_GDT_INSTRUMENT(const std::string &name, int hw_type );

	//----------------------------------------------------
	// Force subclass drivers to implement these methods:

	// Register the GDT properties:
	//	virtual int Initialize () = 0; // Pass thru baseclass requirement.

	/// Updates GDT properties from hardware.
    /** Derived classes must implement this method in order to obtain settings 
        for the given pins from the instrument and pass them 
        to the GDT properties using the SetPropertyValue* methods. The pins and 
        sites are filtered such that only pins of the registered hardware type 
        are visible in this method. The PropertyExists method should be used 
        to find out if a GDT property is present in case the code is not tied to
        a specific panel.*/
	virtual void GetProperties (const UTL::PinML& pins) =0;

	/// Checks for interrelated GDT properties upon user interaction.
	/** Derived classes should implement this method if it's necessary to 
        handle interrelated GDT properties. This method is called when the user
        updates a GDT property that is indicated upon construction as being
        related with other properties. The PropertyHasNewValue method should be
        used to determine which property has been modified. The PropertyExists 
        method should be used to find out if a GDT property is present in case 
        the code is not tied to a specific panel. Then the SetpropertyValue* 
        methods should be used to update the related existing properties.
        The sites are serialized and only resources of the registered 
        hardware type are visible in this method. A call to ApplyProperties 
        will follow after that. */
	virtual void CheckProperties (const UTL::PinM&  pin) =0;

    /// Updates the hardware from the GDT properties.
	/** Derived classes must implement this method in order update the instrument
        to a new state of the GDT properties. The PropertyHasNewValue method 
        should be used to determine which properties have been modified. 
        The PropertyExists method should be used to find out if a GDT property 
        is present in case the code is not tied to a specific panel.
        The GetPropertyValue* methods should be used to obtain the GDT values
        and then user API or internal instrument property
        calls need to be made to update the instrument.
        The sites are serialized for convenience and only resources of the 
        registered hardware type are visible in this method. */
	virtual void ApplyProperties (const UTL::PinM&  pin) =0;

    /// Executes a GDT operation.
	/** Derived classes must implement this method in order execute an 
        operation on the instrument such as Measure, Start, etc. GDT
        property values can be obtained through the PropertyExists and 
        GetPropertyValue* methods. Then user API or internal instrument property
        calls need to be made to execute the action. The pins and sites
        are filtered such that only resources of the registered hardware type 
        are visible in this method. */
	virtual void DoOperation (const UTL::PinML& pins, int operationId) =0;

	//-------------------------------------------------------------
	//-------------------------------------------------------------
	// Call back methods to manage GDT data.
	//-------------------------------------------------------------

    /// Checks if a property exists in the GDT panel.
	bool PropertyExists  (int prop_id) const;



	/** Checks if a property has a new value for a given pin. Only the 
	    first active site is looked at, assuming the channels are
	    serialized. Used from CheckProperties. */
	bool PropertyHasNewValue (int prop_id, const UTL::PinM&);

    /// Sets a GDT property value.
	/** This method should be used to set the value of a GDT property for a 
        single pin or a group of pins. The pins are not necessarily a subset of
        the pins for the current GDT action (GetProperties or CheckProperties).
	    The bool version works with check boxes and the integer version works 
        with enums.*/
	void SetPropertyValueIntM      (int prop_id, const UTL::PinML&, const UTL::IntM&);


    /// @copydoc SetPropertyValueIntM
	void SetPropertyValueUnsignedM (int prop_id, const UTL::PinML&, const UTL::UnsignedM&);
    /// @copydoc SetPropertyValueIntM
	void SetPropertyValueFloatM    (int prop_id, const UTL::PinML&, const UTL::FloatM&);
    /// @copydoc SetPropertyValueIntM
	void SetPropertyValueStringM   (int prop_id, const UTL::PinML&, const UTL::StringM&);
    /// @copydoc SetPropertyValueIntM
	void SetPropertyValueBoolM     (int prop_id, const UTL::PinML&, const UTL::BoolM&);

    /// @copydoc SetPropertyValueIntM
	void SetPropertyValueIntM1D      (int prop_id, const UTL::PinML&, const UTL::IntM1D&);


    /// @copydoc SetPropertyValueIntM
	void SetPropertyValueUnsignedM1D (int prop_id, const UTL::PinML&, const UTL::UnsignedM1D&);
    /// @copydoc SetPropertyValueIntM
	void SetPropertyValueFloatM1D    (int prop_id, const UTL::PinML&, const UTL::FloatM1D&);
    /// @copydoc SetPropertyValueIntM
	void SetPropertyValueStringM1D   (int prop_id, const UTL::PinML&, const UTL::StringM1D&);
    /// @copydoc SetPropertyValueIntM
	void SetPropertyValueBoolM1D     (int prop_id, const UTL::PinML&, const UTL::BoolM1D&);

    /// Sets a GDT property value.
	/** This method should be used to set the value of a GDT property for a 
        given site and pin index. It's useful in a pin/data iterator
        in GetProperties or CheckProperties.
	    The bool version works with check boxes and the integer version works 
        with enums.*/
	void SetPropertyValueIntS      (int prop_id, int pinIdx, int siteNum, int);
    /// @copydoc SetPropertyValueIntS
	void SetPropertyValueIndexS    (int prop_id, int pinIdx, int siteNum, int);
    /// @copydoc SetPropertyValueIntS
	void SetPropertyValueUnsignedS (int prop_id, int pinIdx, int siteNum, unsigned);
    /// @copydoc SetPropertyValueIntS
	void SetPropertyValueFloatS    (int prop_id, int pinIdx, int siteNum, double);
    /// @copydoc SetPropertyValueIntS
	void SetPropertyValueStringS   (int prop_id, int pinIdx, int siteNum, const UTL::StringS&);
    /// @copydoc SetPropertyValueIntS
	void SetPropertyValueBoolS     (int prop_id, int pinIdx, int siteNum, bool);

    /// Loads an enumeration string into a GDT property.
    /** This method should be used to load a GDT control that represents an 
        enumeration, one value at a time.
        The enum_value is the index of the value (0, 1, ...) and it defines the
        order of the enumerated texts in the GUI widget. The enum_text value
        is the text that will appear in the GUI pull-down box. It should match 
        the text the user types when calling the API (e.g. "VI_MODE_REMOTE").
        The enum_code is the enumerated value as passed to user APIs (e.g.
        VI_MODE_REMOTE without quotation marks). */
	void LoadEnum( int prop_id, int enum_value, const char *enum_text, int enum_code );

    /// Loads enumeration strings into a GDT property.
    /** This method should be used to load a GDT control that represents an 
        enumeration with an arrays of strings. This is useful for lists of
        strings such as waveform names. */
	void LoadEnums( int prop_id, const UTL::StringS1D  &enum_text );


	/// This method is obsolete.
	void SetPropertyEditable (int prop_id, bool);

    /// Obtains the value of a GDT property.
	/** This method should be used to obtain the value of a GDT property for 
        a single pin, assuming the sites are serialized (ApplyProperties). 
        It will be looking at the first active site only. The integer type 
        should be used for enums. */
	int 		GetPropertyValueIntS 	  (int prop_id, const UTL::PinM&);
    /// @copydoc GetPropertyValueIntS
	int 		GetPropertyValueIndexS 	  (int prop_id, const UTL::PinM&); // for enums, get enum index of selected value
    /// @copydoc GetPropertyValueIntS
	unsigned	GetPropertyValueUnsignedS (int prop_id, const UTL::PinM&);
    /// @copydoc GetPropertyValueIntS
	double 		GetPropertyValueFloatS 	  (int prop_id, const UTL::PinM&);
    /// @copydoc GetPropertyValueIntS
	UTL::StringS 	GetPropertyValueStringS   (int prop_id, const UTL::PinM&);
    /// @copydoc GetPropertyValueIntS
	bool 		GetPropertyValueBoolS 	  (int prop_id, const UTL::PinM&);

    /// Obtains the value of a GDT property.
	/** This method should be used to obtain the value of a GDT property for 
        a pin group in DoOperation. The integer type should be used for enums. */
	UTL::IntM1D 		GetPropertyValueIntM1D 	    (int prop_id, const UTL::PinML&);
    /// @copydoc GetPropertyValueIntM1D
    UTL::IntM1D 		GetPropertyValueIndexM1D    (int prop_id, const UTL::PinML&); // for enums, get enum index of selected value
    /// @copydoc GetPropertyValueIntM1D
	UTL::UnsignedM1D	GetPropertyValueUnsignedM1D (int prop_id, const UTL::PinML&);
    /// @copydoc GetPropertyValueIntM1D
	UTL::FloatM1D 	GetPropertyValueFloatM1D    (int prop_id, const UTL::PinML&);

	/// @copydoc GetPropertyValueIntM1D
	UTL::StringM1D 	GetPropertyValueStringM1D   (int prop_id, const UTL::PinML&);

	/// @copydoc GetPropertyValueIntM1D
	UTL::BoolM1D 	GetPropertyValueBoolM1D 	(int prop_id, const UTL::PinML&);

    /// Returns a pointer to the driver for the hardware type the panel is registered for.
    UTL_DRIVER *GetIdriver() const { return idriver; }

    //---------------------------------------------------------------------
public :
	// Destructor must be public so parent <generic> instrument can delete us.
	virtual ~UTL_GDT_INSTRUMENT();

	/// Returns the instrument name for use in spreadsheet headings as passed to the constructor. 
	const std::string &GetName( void ) const { return _myInstrumentName; }

    /// Returns the hardware type for the GDT instrument as passed to the constructor.
	int	GetHardwareType( void ) { return _hw_type; }

	/// Registers a property instance for the specified ID.
	void RegisterProperty  (int prop_id,	UTL_GDT_PROPERTY*	prop);

	/// Registers an operation instance for the specified ID.
	void RegisterOperation (int op_id,		UTL_GDT_OPERATION*	op);

	/// Registers a panel instance for the specified ID.
	void RegisterPanel 	   (const char *driverName, int panel_id, UTL_GDT_PANEL* panel );

    void AddPins(UTL::PinML& pins)
    {
        _currentPins += pins;
    }
	void RemovePins(UTL::PinML& pins)
	{
        _currentPins -= pins;
	}
 
    //---------------------------------------------------------------------
private: // Disallow copies of any kind.
	UTL_GDT_INSTRUMENT(const UTL_GDT_INSTRUMENT&);
	UTL_GDT_INSTRUMENT &operator=(const UTL_GDT_INSTRUMENT&);
};

/// Syntax generation/execution macro.
/** This dual purpose macro is used to execute a user API statement
    or generate syntax for it. All arguments need to be structured variables
    the have a GetText method. */
#define		UTL_GDT_SYNTAX0( func ) 											func(  )
/// @copydoc UTL_GDT_SYNTAX0
#define		UTL_GDT_SYNTAX1( func, a ) 											func( a )
/// @copydoc UTL_GDT_SYNTAX0
#define		UTL_GDT_SYNTAX2( func, a, b ) 										func( a, b )
/// @copydoc UTL_GDT_SYNTAX0
#define		UTL_GDT_SYNTAX3( func, a, b, c ) 									func( a, b, c )
/// @copydoc UTL_GDT_SYNTAX0
#define		UTL_GDT_SYNTAX4( func, a, b, c, d ) 								func( a, b, c, d )
/// @copydoc UTL_GDT_SYNTAX0
#define		UTL_GDT_SYNTAX5( func, a, b, c, d, e ) 								func( a, b, c, d, e )
/// @copydoc UTL_GDT_SYNTAX0
#define		UTL_GDT_SYNTAX6( func, a, b, c, d, e, f ) 							func( a, b, c, d, e, f )
/// @copydoc UTL_GDT_SYNTAX0
#define		UTL_GDT_SYNTAX7( func, a, b, c, d, e, f, g ) 						func( a, b, c, d, e, f, g )
/// @copydoc UTL_GDT_SYNTAX0
#define		UTL_GDT_SYNTAX8( func, a, b, c, d, e, f, g, h ) 					func( a, b, c, d, e, f, g, h )
/// @copydoc UTL_GDT_SYNTAX0
#define		UTL_GDT_SYNTAX9( func, a, b, c, d, e, f, g, h, i ) 					func( a, b, c, d, e, f, g, h, i )
/// @copydoc UTL_GDT_SYNTAX0
#define		UTL_GDT_SYNTAX10( func, a, b, c, d, e, f, g, h, i, j ) 				func( a, b, c, d, e, f, g, h, i, j )
/// @copydoc UTL_GDT_SYNTAX0
#define		UTL_GDT_SYNTAX11( func, a, b, c, d, e, f, g, h, i, j, k ) 			func( a, b, c, d, e, f, g, h, i, j, k )
/// @copydoc UTL_GDT_SYNTAX0
#define		UTL_GDT_SYNTAX12( func, a, b, c, d, e, f, g, h, i, j, k, l ) 		func( a, b, c, d, e, f, g, h, i, j, k, l )
/// @copydoc UTL_GDT_SYNTAX0
#define		UTL_GDT_SYNTAX13( func, a, b, c, d, e, f, g, h, i, j, k, l, m ) 	func( a, b, c, d, e, f, g, h, i, j, k, l, m )
/// @copydoc UTL_GDT_SYNTAX0
#define		UTL_GDT_SYNTAX14( func, a, b, c, d, e, f, g, h, i, j, k, l, m, n ) 	func( a, b, c, d, e, f, g, h, i, j, k, l, m, n )

