#pragma once

#include "BasicEnumVars.h"


// ****************************** Unison ***************************************
// PinVars.h
// Structured variable definitions for Pin classes.
// ****************************** Unison ***************************************

/** @file
@brief Defines @ref Pin "Pin" structured variables */
/** @defgroup Pin Pin
@{
@ingroup StructuredVariables
*/

namespace UTL {

    /** @defgroup Pin_Enum Pin Support Enums
    @{
    @ingroup Pin
            
    Pin assignments to hardware resources are made in the 
    <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=section_PackageTool">Package Tool</a>.
    The assignments include setting the #PINTYPE_DIRECTION, the #PINTYPE_TYPE,
    and optionally setting up constraints to prevent the hardware from 
    exceeding values the DUT can tolerate. For the #PINTYPE_TYPE, the
    types are restricted to specific hardware that can be assigned to 
    each type (for example, Multiwave can be a DSPPin, DPIN96 cannot).
    */
    // ENUM DECLARATIONS ***********************************************************
    enum PINTYPE_COL_TYPE
    {
       PINTYPE_COL_MIN,          ///< Minimum constraint parameter
       PINTYPE_COL_MAX           ///< Maximum constraint parameterM
    };
    
    enum PINTYPE_DIRECTION
    {
       PINTYPE_INPUT,            ///< Tester drives into DUT
       PINTYPE_OUTPUT,           ///< DUT drives into tester
       PINTYPE_BIDIRECT,         ///< DUT pin is an I/O pin
       PINTYPE_NODIRECTION       ///< No direction
    };
    
    enum PINTYPE_TYPE
    {
       PINTYPE_DIGITAL_PIN,      ///< Digital DUT pin - DIGITAL and VI drivers
       PINTYPE_DSP_PIN,          ///< DSP (DIG/AWG) pin - DSP and VI drivers
       PINTYPE_RF_PIN,           ///< RF pin - RF and VI drivers
       PINTYPE_VI_PIN,           ///< VI (DC) pin - VI driver
       PINTYPE_NULL_PIN,         ///< Not a DUT pin (internal bond pins) or no connect
       PINTYPE_GROUND_PIN,       ///< Non active DUT ground pin
       PINTYPE_CBIT_PIN,         ///< Used to identify control bits - CBIT driver
       PINTYPE_RESOURCE_PIN,     ///< General resource, way to disable pin type features
       PINTYPE_TMU_PIN,          ///< TMU pin - TMU and VI drivers
       PINTYPE_SERDES_PIN,       ///< Serdes DUT pin - SERDES and VI drivers
       PINTYPE_MAX_TYPE,

       PINTYPE_ANALOG_PIN = PINTYPE_DSP_PIN,  ///< obsolete, use #PINTYPE_DSP_PIN
       PINTYPE_POWER_PIN = PINTYPE_VI_PIN,    ///< obsolete, use #PINTYPE_VI_PIN
       PINTYPE_DCREF_PIN = PINTYPE_VI_PIN     ///< obsolete, use #PINTYPE_VI_PIN
    };

    enum PINTYPE_CONSTRAINT_TYPE
    {
       PINTYPE_VOLTAGE,		///< Overall pin voltage
       PINTYPE_CURRENT,		///< Overall pin voltage
       PINTYPE_VIH,		///< Overall pin voltage shared with Serdes
       PINTYPE_VIL,		///< Digital Voltage Input High shared with Serdes
       PINTYPE_VOH,		///< Digital pin voltage
       PINTYPE_VOL,		///< Digital pin voltage
       PINTYPE_IOH,		///< Digital pin voltage
       PINTYPE_IOL,		///< Digital pin voltage
       PINTYPE_VREF,		///< Digital pin voltage shared with Serdes
       PINTYPE_CLAMP_HI,	///< Digital pin voltage
       PINTYPE_CLAMP_LO,	///< Digital pin voltage
       PINTYPE_DECOUPLING,      ///< VI Power Decoupling Capacitance
//       PINTYPE_ICCMAX,	///< VI Power Current
//       PINTYPE_VCC,		///< VI Power Voltage
//       PINTYPE_REF_VOLTAGE,	///< VI Reference Voltage
//       PINTYPE_REF_CURRENT	///< VI Reference Current
       PINTYPE_POWER_LEVEL,     ///< RF pin power level
       PINTYPE_VOB,		///< Serdes pin voltage
       PINTYPE_VOD,		///< Serdes pin voltage
       PINTYPE_VCOM,		///< Serdes pin voltage
       PINTYPE_VSWING 		///< Serdes pin voltage swing
    };
/** @} Pin_Enum */
    
    //--------------------------------------------------------------------------
}

namespace UTL { 
class GlobalPinM;		// forward reference
class GlobalPinML;		// forward reference


typedef EnumS<UTL::PINTYPE_COL_TYPE>   		PintypeColTypeS;
typedef EnumS<UTL::PINTYPE_DIRECTION>  		PintypeDirectionS;
typedef EnumS<UTL::PINTYPE_TYPE>       		PintypeTypeS;
typedef EnumS1D<UTL::PINTYPE_TYPE>     		PintypeTypeS1D;
typedef EnumS<UTL::PINTYPE_CONSTRAINT_TYPE> 	PintypeConstraintTypeS;
// ***************************************************************************** 
// PinM class - This class represents a DUT pin

    /** @defgroup PinM Pin Variables
    @{
    @ingroup Pin
    */
    /** @brief Class for Pin variables */
class PinM : public BasicVar {
    public:
    /** @defgroup Pin_INSTANTIATION Instantiation and Initialization
    @{
    @ingroup PinM
    */
        /** See @ref NNType_Constructors */
        PinM();
    /**
    @par Constructors by Pin Name
    
    @starttable
      @startrow
         @header{ Synopsis }
         @header{ Description }
      @endrow
      @startrow
         @cell{ PinM(const char * val); }
         @cell{ Instantiates the variable and initializes all loaded sites by pin name.  }
      @endrow
      @startrow
         @cell{ PinM(const 
              StringS & val); }
         @cell{ Instantiates the variable and initializes by pin name.  }
      @endrow
      @startrow
         @cell{ PinM &amp;operator = (const char *); }
         @cell{ Instantiates the variable and initializes by pin name.  }
      @endrow
      @startrow
         @cell{ PinM &amp;operator = (const StringS &amp;); }
         @cell{ Instantiates the variable and initializes by pin name.  }
      @endrow
    @endtable
    @par Example
              
    @code
        PinM PinVar1; // empty
        PinM PinVar2("myPin"); // initialized with pin named "myPin"
        PinM PinVar2 = "myPin"; // initialized with pin named "myPin"
    @endcode
    */
        PinM(const char *);                             // lookup by pin name
        /** See @ref NNType_Constructors */
        explicit PinM(const MagicVar &);                // initialize with UTL_VOID, etc.
        /** See @ref PinM(const char *) */
        PinM(const StringS &);                          // lookup by pin name
        /** See @ref NNType_Constructors */
        PinM(const PinM &);                             // copy constructor
        /** See @ref NNType_Constructors */
        ~PinM();
    /** @} */
                                                // Assignment operators
    /** @defgroup Pin_ASSIGN Assignment operators and BIFs
    @{
    @ingroup PinM
    */
    /** See @ref NNType_Constructors */
        PinM &operator = (const MagicVar &);            // assign to UTL_VOID, etc.
    /** See @ref NNType_Constructors */
        PinM &operator = (const PinM &);                // equal
        /** See @ref PinM(const char*); */
        PinM &operator = (const char *);                // equal name
        /** See @ref PinM(const char*); */
        PinM &operator = (const StringS &);             // equal name
    /** @} */
                                                // Comparison operators
    /** @defgroup Pin_COND Conditional operators
    @{
    @ingroup PinM
    */
    /** See @ref NNType_Cond */
        bool operator == (const MagicVar &) const;      // compare for UTL_VOID, etc.
    /** See @ref NNType_Cond */
        bool operator != (const MagicVar &) const;      // compare for UTL_VOID, etc.
    /** See @ref NNType_Cond */
        bool operator == (const PinM &) const;
    /** See @ref NNType_Cond */
        bool operator != (const PinM &) const;
    /** @} */
    /** @defgroup Pin_ListAdd Add to PinList + operators
    @{
    @ingroup PinM
    */
    /** See @ref Type_List_QOper
    @note Duplicate pins are not added to the list. */
	PinML operator + (const PinM &) const;
    /** See @ref Type_List_QOper
    @note Duplicate pins are not added to the list. */
	PinML operator + (const GlobalPinM &) const;
    /** See @ref Type_List_QOper
    @note Duplicate pins are not added to the list. */
	PinML operator + (const PinML &) const;
    /** See @ref Type_List_QOper
    @note Duplicate pins are not added to the list. */
	PinML operator + (const GlobalPinML &) const;
    /** @} */
    /** @defgroup Pin_INFO Pin Information Routines
    @{
    @ingroup PinM
    */
                                                // Services
                                                        // returns true if the pin is currently active. Will
                                                        // also return false if variable is UTL_VOID.
        /**
        @par Description

        Returns true if the pin is currently active. Will also return 
        false if variable is #UTL_VOID.
        
        @par Example
        @code
bool pinIsValid = myPin.ValidPin();
        @endcode
        
        */
        bool ValidPin() const;
                                                        // returns the DUT pin name.
        /**
        @par Description
        
        Returns the DUT pin name.
        
        @par Example
        @code
StringS myPinName = myPin.GetName();
        @endcode
        
        */
        const StringS GetName() const;
                                                        // returns a string representing the instrument and
                                                        // instance that is assigned to the site. Will return
                                                        // a blank string is there is not an assignment.
        /**
        @par Description
        
        Returns a string representing the instrument and
        instance that is assigned to the site. Will return
        a blank string if there is no assignment, or if the PinType
        is NullPin. The value returned is the same as seen as the
        Resource in the PackageTool, such as "OVI9".
        
        @par Example
        @code
StringS myPinChName	= myPin.GetChannelName(SITE_1);
        @endcode
        
        */
        const StringS GetChannelName(SITE) const;
							// returns the resource instances assigned to this
							// pin. For unassigned pins this method will return
							// negative 1 (-1).
        /**
        @par Description
        
        Returns the resource instances assigned to this pin.
        The resource instance is the instance into the resource
        type of the instrument. The total number of resource
        instances for a given type is determine by multiplying
        the total number slots that the instrument can be installed
        into by the number of channels per instrument. 
        
        For example, a pin which uses OVI9 will return 9.

        This method returns -1 if the PinType is NullPin.

        @par Example
        @code
IntM myPinResource = myPin.GetResourceInstance();
        @endcode
        
        */
        const IntM GetResourceInstance() const;
							// returns slot number for the resource or negative
                                                        // 1 (-1) if not applicable.
        /**
        @par Description
        
        Returns the instrument slot numbers for this pin if
        applicable. For example, a pin which uses OVI9 will return slot 3.
        
        This method returns -1 if the PinType is NullPin.
        @par Example
        @code
IntM myPinSlot = myPin.GetSlotNumber();
        @endcode
        
        */
	const IntM GetSlotNumber() const;
							// returns slot channel number for the resource 
                                                        // or negative 1 (-1) if not applicable.
        /**
        @par Description
        
        Returns the instrument slot channel numbers for this  pin if
        applicable. For example, a pin which uses OVI9 will return 1,
        as channel 9 is the first channel for that board.

        This method returns -1 if the PinType is NullPin.
        @par Example
        @code
IntM myPinChannel = myPin.GetSlotChannel();
        @endcode
        
        */
	const IntM GetSlotChannel() const;


                                                        // returns the PinType object assigned to the pin.
        /**
        @par Description
        
        Returns the name PinType object assigned to the pin. 
        See PinType object for access of the object using the 
        name.
        @par Example
        @code
StringS myPinType = myPin.GetPinType();
        @endcode
        
        */
        const StringS GetPinType() const;
    /** @} */

    /** @defgroup Pin_ASSIGN Assignment operators and BIFs
    @{
    @ingroup PinM
    */
        /**
        @par Description
        
        Clears the pin information.
        
        @par Example
        @code
        myPin.Clear();  // pin info is UTL_VOID
        @endcode
        */
        void Clear();
    /** @} */
    /** @defgroup Pin_INFO Pin Information Routines
    @{
    @ingroup PinM
    */

							// returns true if type is valid for pin
      /**
      @par Description

      Returns true if type is valid for pin.
      
        @par Example
        @code
FloatM myMin, myMax;
bool gotConstraints = myPin.GetConstraints(PINTYPE_VOLTAGE, myMin, myMax);
        @endcode
        
      */
	bool GetConstraints(const PintypeConstraintTypeS &type, FloatM &Min, FloatM &Max) const;

        /**
        @par Description

        Sets additional path resistance and each call accumulates the value.
        The data will be reset when the adaptorboard is changed.
        
        @par Example
        @code
myPin.SetPathResistance(resistance);
        @endcode
        */
        void SetPathResistance(const FloatM &resistance);

        /**
        @par Description

        Returns the path resistance value.
        
        @par Example
        @code
FloatM resistance = myPin.GetPathResistance();
        @endcode
        */
        FloatM GetPathResistance() const;
    /** @} Pin_INFO */

        friend class PinML;
        static const SV_TYPE  TYPE = SV_PIN;
        static const SV_CONFIG CFG = SV_SCALAR_M;
            private:
};
/** @} PinM */

/** @defgroup Pin_Arrays Pin Arrays and Lists
@{
@ingroup Pin
*/
// ***************************************************************************** 
// PinMLIter class - iterator for the PinML class.

class ArrayOfPinML;
class PinML;                                    // forward reference
/** @defgroup PinML Pin List
@{
@ingroup Pin_Arrays
*/
 /** @brief Iterator for PinM List */
class PinMLIter {
    public:

    /**
    @sa
    
    - @ref PinML_Iter_Traversal "Pin List Iterator Traversal"
    - @ref Type_Iter_Comp "Iterator Comparison Operators"     
    
    @par PinMLIter Iterator Constructors
            
    @starttable
      @startrow
         @header{ Synopsis }
         @header{ Description }
      @endrow
      @startrow
         @cell{ <dfn> PinMLIter::PinMLIter(); </dfn> }
         @cell{ Instantiates an iterator and leaves it non-initialized.
                The initialization must be performed by the assignment operator. }
      @endrow
      @startrow
         @cell{ <dfn> PinMLIter::PinMLIter(const PinMLIter&amp; iter); </dfn> }
         @cell{ Instantiates an iterator and initializes it from an iterator of the same type. }
      @endrow
      @startrow
         @cell{ <dfn> PinMLIter::%operator = (const PinMLIter&amp;); </dfn> }
         @cell{ Copy another iterator of the same type. }
      @endrow
      @startrow
         @cell{ <dfn> ~PinMLIter(
                      ) </dfn> }
         @cell{ Iterator destructor. }
      @endrow
    @endtable
    */
        PinMLIter();                            // default constructor
    /** See @ref PinMLIter() */
        PinMLIter(const PinMLIter &);           // copy constructor
    /** See @ref PinMLIter() */
        ~PinMLIter();
                                                // Traversal operators
 
    /**
    @anchor PinML_Iter_Traversal
    @par Pin List Iterator Traversal

    - Begin, RBegin
            
    @starttable
      @startrow
         @header{ Synopsis }
         @header{ Description }
      @endrow
      @startrow
         @cell{ <dfn> PinMLIter::%Begin (); </dfn> }
         @cell{ Sets the iterator ready to iterate through all pins in the list. }
      @endrow
      @startrow
         @cell{ <dfn> PinMLIter::%RBegin () const; </dfn> }
         @cell{ Sets the iterator ready to iterate through all pins of the list\,
                  in reverse order. }
      @endrow
    @endtable

    - End, REnd

    @starttable
      @startrow
         @header{ Synopsis }
         @header{ Description }
      @endrow
      @startrow
         @cell{ <dfn> bool PinMLIter::%End () const; </dfn> }
         @cell{ Returns <i>true</i> if the iterator has reached the end position. }
      @endrow
      @startrow
         @cell{ <dfn> bool PinMLIter::%REnd () const; </dfn> }
         @cell{ Returns <i>true</i> if the iterator has reached the beginning position. }
      @endrow
    @endtable
    
    - Unary Operators
              
    @starttable
      @startrow
         @header{ Operator }
         @header{ Synopsis }
         @header{ Description }
      @endrow
      @startrow
         @cell{ = }
         @cell{ <dfn> PinMLIter&amp; PinMLIter::%operator= (const PinM&amp; iter); </dfn> }
         @cell{ Initializes the iterator from another one of the same type. }
      @endrow
      @startrow
         @cell{ ++ }
         @cell{ <dfn> PinMLIter&amp; PinMLIter::%operator++ (); </dfn> }
         @cell{ Pre-increment. }
      @endrow
      @startrow
         @cell{ += }
         @cell{ <dfn> PinMLIter&amp; PinMLIter::%operator+= (int); </dfn> }
         @cell{ Post-increment\, step size int. }
      @endrow
      @startrow
         @cell{ -- }
         @cell{ <dfn> PinMLIter&amp; PinMLIter::%operator-- (); </dfn> }
         @cell{ Pre-decrement. }
      @endrow
      @startrow
         @cell{ -= }
         @cell{ <dfn> PinMLIter&amp; PinMLIter::%operator-= (int); </dfn> }
         @cell{ Post-decrement\, step size int. }
      @endrow
      @startrow
         @cell{ + }
         @cell{ <dfn> PinMLIter&amp; PinMLIter::%operator+ (int inc); </dfn> }
         @cell{ Increment iterator by inc pins. }
      @endrow
      @startrow
         @cell{ - }
         @cell{ <dfn> PinMLIter&amp; PinMLIter::%operator- (int dec); </dfn> }
         @cell{ Decrement iterator by dec pins. }
      @endrow
      @startrow
         @cell{ * }
         @cell{ <dfn> PinMLIter&amp; PinMLIter::%operator* (); </dfn> }
         @cell{ Returns a reference to the PinM pointed to by the iterator\, read-only access. }
      @endrow
    @endtable

    @par Examples
              
    @code
// set pins to force a value, one at a time
FloatS PerPinDelay = 10ms;
FloatS ForceValue = 3V;
FloatS SimValue = ForceValue;
FloatM MeasValue;
for( PinMLIter PinIter = AllPins.Begin(); !PinIter.End(); ++PinIter) {
    VI.ForceV(*PinIter, ForceValue);
    TIME.Wait(PerPinDelay);
}

// loop through pairs of pins
for( PinMLIter PinIter = AllPins.Begin(); !PinIter.End(); PinIter += 2) {
    VI.ForceV(*PinIter, ForceValue);
    VI.MeasureVdiffAverage(*(PinIter+1), *PinIter, MeasValue, SimValue);
    TIME.Wait(PerPinDelay);
    //cout << *PinIter << ", " << *(PinIter+1) << endl;
}

    @endcode
    */
        PinMLIter &operator ++ ();
    /** See @ref PinML_Iter_Traversal "Pin List Iterator Traversal" */
        PinMLIter &operator += (int inc);
    /** See @ref PinML_Iter_Traversal "Pin List Iterator Traversal" */
        PinMLIter &operator -- ();
    /** See @ref PinML_Iter_Traversal "Pin List Iterator Traversal" */
        PinMLIter &operator -= (int inc);
    /** See @ref PinML_Iter_Traversal "Pin List Iterator Traversal" */
        const PinMLIter operator + (int inc) const;
    /** See @ref PinML_Iter_Traversal "Pin List Iterator Traversal" */
        const PinMLIter operator - (int inc) const;
                                                // Comparison operators
    /** See @ref Type_Iter_Comp */
        bool operator == (const PinMLIter &) const;
    /** See @ref Type_Iter_Comp */
        bool operator != (const PinMLIter &) const;
                                                // Assignment operators
    /** See @ref PinMLIter() */
        PinMLIter &operator = (const PinMLIter &);      // copy another iterator
                                                // Dref operator
    /** See @ref PinML_Iter_Traversal "Pin List Iterator Traversal" */
        const PinM operator * () const;                        // access for read only
                                                // Traversal
    /** See @ref PinML_Iter_Traversal "Pin List Iterator Traversal" */
        void Begin();                                   // start at beginning
    /** See @ref PinML_Iter_Traversal "Pin List Iterator Traversal" */
        void RBegin();                                  // start at end
    /** See @ref PinML_Iter_Traversal "Pin List Iterator Traversal" */
        bool End() const;                               // have we reached the end?
    /** See @ref PinML_Iter_Traversal "Pin List Iterator Traversal" */
        bool REnd() const;                              // have we reached the beginning?

        friend class PinML;
    protected:
        hdr_handle HD;
};

// ***************************************************************************** 
// PinML class - This class represents a list of PinM classes (pin group). This
// PinML works differently than the other List varible types in that is removes
// redundant pins in operations that add pins.

 /** @brief Class for PinM List */
class PinML : public BasicVar {
    public:
        PinML();
                                                        // Specify pin name, pin group name, or pin             
                                                        // group expression in the syntax of expression
                                                        // processor.
    /** @par Synopsis
    
       - PinML(PinName);
       - PinML(PinGroupName);
       - PinML(PinExpression);
       
       Create a pin list from a pin name, pin group name, or pin             
       group expression in the syntax of the expression processor. 
       @note
       PinM/PinML variables can be created globally uninitialized, but the value must be set <b>after</b> the
       AdapterBoard is selected, either at the end of OnLoad or during a first run.       
       @note 
        It is also possible to hard-code pin names in the user code. 
	However, this creates code that cannot be detached from the pin 
	naming in the adapterboard.
	Pin names can be hard-coded into the declaration of a PinML or 
        entered in a driver API as a string expression. These string 
        expressions are processed by the expression processor, the same 
        as entering them into a Test Tool block spreadsheet cell. For 
        example,
        @code
DIGITAL.Disconnect("IRIN+GPIO_PM_4+GPIO_PM_5+GPIO_PM_6",
 DIGITAL_ALL_PATHS); // DO NOT DO THIS!
// or
PinML MyPins("IRIN+GPIO_PM_4+GPIO_PM_5+GPIO_PM_6"); // DO NOT DO THIS!
        @endcode
        This syntax will compile and work fine. However, it takes longer
        to execute. The software handles the expression by dynamically 
        creating a PinGroup on the stack before calling the driver. That
        PinGroup is deleted after the call to the driver, so for each
        execution the work has to be done again. @newline
        When using a GlobalPinML or a predefined PinGroup, for
		example,
        @code
PinML MyPins("MyPinGroup");
        @endcode
        Unison caches the setup and reuses it for each execution, saving
        execution time. 

               */
        PinML(const char *);                            // needed for assignment at declaration
    /** See @ref PinML(const char*) */
        PinML(const StringS &);                         // initialize with string
    /** See @ref Type_List_Constr */
        PinML(const PinM &);                            // initialization with single pin
    /** See @ref Type_List_Constr */
        PinML(const GlobalPinM &);             		    // initialization with single pin
    /** See @ref Type_List_Constr */
        explicit PinML(const MagicVar &);               // initialize with UTL_VOID, etc.
    /** See @ref Type_List_Constr */
        PinML(const PinML &);                           // copy constructor
    /** See @ref Type_List_Constr */
        explicit PinML(const ArrayOfPinML &);           // copy constructor
    /** See @ref Type_List_Constr */
        ~PinML();
                                                // Special operators
    /** See @ref Type_List_Index */
        PinM & operator [] (int);                       // read or write the pin at the specified index
    /** See @ref Type_List_Index */
        const PinM operator [] (int) const;             // read the pin at the specified index
                                                // Unary operators
    /** See @ref Type_List_QOper 
    @note Duplicate pins are not added to the list.
    */
        const PinML operator + (const PinM &) const;    // return union of this group and specified pin.
    /** See @ref Type_List_QOper 
    @note Duplicate pins are not added to the list.
    */
        const PinML operator + (const GlobalPinM &) const;    // return union of this group and specified pin.
    /** See @ref Type_List_QOper 
    @note Duplicate pins are not added to the list.
    */
        const PinML operator + (const PinML &) const;   // return union of this group and specified pin group.
    /** See @ref Type_List_QOper 
    @note Duplicate pins are not added to the list.
    */
        const PinML operator + (const GlobalPinML &) const;   // return union of this group and specified pin group.
    /** See @ref Type_List_QOper */
        const PinML operator - (const PinM &) const;    // return exclusion of this group and specified pin.
    /** See @ref Type_List_QOper */
        const PinML operator - (const GlobalPinM &) const;    // return exclusion of this group and specified pin.
    /** See @ref Type_List_QOper */
        const PinML operator - (const PinML &) const;   // return exclusion of this group and specified pin group.
    /** See @ref Type_List_QOper */
        const PinML operator - (const GlobalPinML &) const;   // return exclusion of this group and specified pin group.
    /** 
    @anchor PinMLOperAster
    @par Description
    
    Returns a pin list that is the intersection of this pin list and the specified pin or pin group.
    */
        const PinML operator * (const PinM &) const;    // return intersection of this group and specified pin.
    /** See @ref PinMLOperAster "PinML Intersection" */
        const PinML operator * (const PinML &) const;   // return intersection of this group and specified pin group.
                                                // Comparison operators
    	/** See @ref PinMLComparisonOper "Pin List Comparison Operators" */
        bool operator == (const MagicVar &) const;      // compare for UTL_VOID, etc.
    	/** See @ref PinMLComparisonOper "Pin List Comparison Operators" */
        bool operator != (const MagicVar &) const;      // compare for UTL_VOID, etc.
    	/** See @ref PinMLComparisonOper "Pin List Comparison Operators" */
        bool operator == (const PinM &) const;          // test for equal
    	/** See @ref PinMLComparisonOper "Pin List Comparison Operators" */
        bool operator == (const PinML &) const;         // test for equal
    	/** See @ref PinMLComparisonOper "Pin List Comparison Operators" */
        bool operator != (const PinM &) const;          // test for not equal
    	/** See @ref PinMLComparisonOper "Pin List Comparison Operators" */
        bool operator != (const PinML &) const;         // test for not equal
    	/** See @ref PinMLComparisonOper "Pin List Comparison Operators" */
        bool operator < (const PinM &) const;           // test for subset
    	/** See @ref PinMLComparisonOper "Pin List Comparison Operators" */
        bool operator < (const PinML &) const;          // test for subset
    	/** See @ref PinMLComparisonOper "Pin List Comparison Operators" */
        bool operator <= (const PinM &) const;          // test for subset or equal
    	/** See @ref PinMLComparisonOper "Pin List Comparison Operators" */
        bool operator <= (const PinML &) const;         // test for subset or equal
    	/** See @ref PinMLComparisonOper "Pin List Comparison Operators" */
        bool operator > (const PinM &) const;           // test for superset
    	/** See @ref PinMLComparisonOper "Pin List Comparison Operators" */
        bool operator > (const PinML &) const;          // test for superset
    	/** See @ref PinMLComparisonOper "Pin List Comparison Operators" */
        bool operator >= (const PinM &) const;          // test for superset or equal
        /** 
        @anchor PinMLComparisonOper
        @par Pin List Comparison Operators

         These operators all compare a PinML list to something and 
        return a Site-less boolean.

        @starttable
          @startrow
             @header{ Operator }
             @header{ Synopsis }
             @header{ Description }
          @endrow
          @startrow
             @cell{ == }
             @cell{ <dfn> bool &lt;PinML&gt;::%operator == (const MagicVar &) const;   </dfn> }
             @cell{ Compare for #UTL_VOID\, etc. }
          @endrow
          @startrow
             @cell{ != }
             @cell{ <dfn> bool &lt;PinML&gt;::%operator != (const MagicVar &) const;   </dfn> }
             @cell{ Compare not equal to #UTL_VOID\, etc. }
          @endrow
          @startrow
             @cell{ == }
             @cell{ <dfn> bool &lt;PinML&gt;::%operator == (const PinM &) const;   </dfn> }
             @cell{ The pin list equals just the PinM. }
          @endrow
          @startrow
             @cell{ == }
             @cell{ <dfn> bool &lt;PinML&gt;::%operator == (const PinML &) const;   </dfn> }
             @cell{ The pin lists contains the same pins independent of their respective order. @sa
                    -  HasSameOrderAndPins() - The pin lists are exactly the same }
          @endrow
          @startrow
             @cell{ != }
             @cell{ <dfn> bool &lt;PinML&gt;::%operator != (const PinM &) const;   </dfn> }
             @cell{ The pin list does not equal the PinM. }
          @endrow
          @startrow
             @cell{ != }
             @cell{ <dfn> bool &lt;PinML&gt;::%operator != (const &lt;PinML&gt;&amp; ) const;   </dfn> }
             @cell{ The pin lists are not equal. }
          @endrow
          @startrow
             @cell{ < }
             @cell{ <dfn> bool &lt;PinML&gt;::%operator < (const PinM &) const;  </dfn>  }
             @cell{ The PinML is a subset of the right-hand-side PinM. Always returns false\, operation included only for completeness.}
          @endrow
          @startrow
             @cell{ < }
             @cell{ <dfn> bool &lt;PinML&gt;::%operator < (const &lt;PinML&gt;&amp; ) const;  </dfn>  }
             @cell{ The PinML is a subset of the right-hand-side PinML. }
          @endrow
           @startrow
             @cell{ <= }
             @cell{ <dfn> bool &lt;PinML&gt;::%operator <= (const PinM &) const; </dfn>   }
             @cell{ The PinML is a subset of or equal to the right-hand-side PinM. }
          @endrow
          @startrow
             @cell{ <= }
             @cell{ <dfn> bool &lt;PinML&gt;::%operator <= (const &lt;PinML&gt;&amp; ) const; </dfn>   }
             @cell{ The PinML is a subset of or equal to the right-hand-side PinML. }
          @endrow
          @startrow
             @cell{ > }
             @cell{ <dfn> bool &lt;PinML&gt;::%operator > (const PinM &) const;  </dfn>  }
             @cell{ The PinML is a superset of the right-hand-side PinM\, 
                     meaning the pin is in the list. There must be other 
                     pins in the list as well for this to be true.}
          @endrow
          @startrow
             @cell{ > }
             @cell{ <dfn> bool &lt;PinML&gt;::%operator > (const &lt;PinML&gt;&amp; ) const;  </dfn>  }
             @cell{ The PinML is a superset of the right-hand-side PinML. }
          @endrow
           @startrow
             @cell{ >= }
             @cell{ <dfn> bool &lt;PinML&gt;::%operator >= (const PinM &) const;   </dfn> }
             @cell{ The PinML is a superset of or equal to the right-hand-side 
                     PinM\, meaning the pin is in the list. }
          @endrow
          @startrow
             @cell{ >= }
             @cell{ <dfn> bool &lt;PinML&gt;::%operator >= (const &lt;PinML&gt;&amp; ) const;  </dfn> }
             @cell{ The PinML is a superset of or equal to the right-hand-side PinML. }
          @endrow
        @endtable
        */
        bool operator >= (const PinML &) const;         // test for superset or equal
      /**
      @par Description
      
      Returns true if there are any pins which appear in both lists.
      
      @par Example
      @code
PinML list1("MyPinGroup");
PinML list2("MyOtherPinGroup");
bool listsOverlap = list1.HasIntersection(list2);
	  @endcode
              
       @sa
       -  HasSameOrderAndPins() - see if lists completely the same
        */
        bool HasIntersection (const PinML &) const;     // test for intersection
                                                // Assignment operators
    /** See @ref Type_List_Assign */
        PinML &operator = (const MagicVar &);           // assign to UTL_VOID, etc.
    /** See @ref Type_List_Assign */
        PinML &operator = (const PinM &);               // equal to specified pin.
    /** See @ref Type_List_Assign */
        PinML &operator = (const PinML &);              // equal to specified pin group.
    /** See @ref Type_List_Assign */
        PinML &operator = (const ArrayOfPinML &);       // equal to specified pin group - removes redundancies
    /** See @ref Type_List_Assign */
        PinML &operator = (const char *);               // equal to specified pin expression
    /** See @ref Type_List_Assign */
        PinML &operator = (const StringS &);            // equal to specified pin expression
    /** See @ref Type_List_Assign 
    @note Duplicate pins are not added to the list.
    */
        PinML &operator += (const PinM &);              // union of this group and specified pin.
    /** See @ref Type_List_Assign 
    @note Duplicate pins are not added to the list.
    */
        PinML &operator += (const PinML &);             // union of this group and specified pin group.
    /** See @ref Type_List_Assign 
    @note Duplicate pins are not added to the list.
    */
        PinML &operator += (const char *);              // union of this group and specified pin expression.
    /** See @ref Type_List_Assign 
    @note Duplicate pins are not added to the list.
    */
        PinML &operator += (const StringS &);           // union of this group and specified pin expression.
    /** See @ref Type_List_Assign */
        PinML &operator -= (const PinM &);              // exclusion of this group and specified pin.
    /** See @ref Type_List_Assign */
        PinML &operator -= (const PinML &);             // exclusion of this group and specified pin group.
    /** See @ref Type_List_Assign */
        PinML &operator -= (const char *);              // exclusion of this group and specified pin expression.
    /** See @ref Type_List_Assign */
        PinML &operator -= (const StringS &);           // exclusion of this group and specified pin expression.
    /** 
    @anchor PinMLOperAsterEq
    @par Description
    
    Returns a pin list that is the intersection of this pin list and the specified pin or pin group.
    */
        PinML &operator *= (const PinM &);              // intersection of this group and specified pin.
    /** See @ref PinMLOperAsterEq "PinML Intersection" */
        PinML &operator *= (const PinML &);             // intersection of this group and specified pin group.
    /** See @ref PinMLOperAsterEq "PinML Intersection" */
        PinML &operator *= (const char *);              // intersection of this group and specified pin expression.
    /** See @ref PinMLOperAsterEq "PinML Intersection" */
        PinML &operator *= (const StringS &);           // intersection of this group and specified pin expression.
                                                // Services
                                                        // return the number of pins in group
      /**
      @par Description
      
      Returns the number of pins in the list.
      
        @par Example
        @code
int	numPins = list2.GetNumPins();
FloatM2D captureData(list1.GetNumPins(), 1024); // size array to number of pins in list
        @endcode
        
      */
        int GetNumPins() const;
                                                        // returns true if the group is currently active. Will
                                                        // also return false if variable is UTL_VOID.
      /**
      @par Description
      
      Returns true if the group is currently active. Will
      return false if there are no pins in the list or if 
      the variable is #UTL_VOID.
        @par Example
        @code
bool myPinsValid =	list1.ValidGroup();
        @endcode
        
      */
        bool ValidGroup() const;
                                                        // returns the Pin Group name if it was created as
                                                        // a named pin group in the PackageTool.
      /**
      @par Description
      
      Returns the Pin Group name if it was created as a named pin group
      in the PackageTool. If the PinML is passed in as an argument from
      the Test block, or if the PinML is created from separate PinM
      elements, the PinML has no name and GetName() returns an empty
      string. If the PinML has no name but there is only one pin in the
      list, the name of the pin is returned.
      
      @par Example
      
      @code
PinML Pins3("RX_Pins"); // constructed from RX_Pins pin group
std::cout << Pins3.GetName() << std::endl; // prints "RX_Pins"
      @endcode
              
      @note GetText() can be used to get a string list of PinM elements
      for a PinML which has no pin group name.

      */
        const StringS GetName() const;
      /**
      @par Description
      
      Returns true if the specified group is equal to this group
      including the pin order. The PinML operators are set operations
      which ignore order. This method allows the user to verify that the
      order is the same as well as the pins. If both groups are equal to
      #UTL_VOID the method will return true, but if only one is #UTL_VOID
      the method will return false.
      
        @par Example
        @code
bool listsEqual = list1.HasSameOrderAndPins(list2);
        @endcode
                
        @sa
        - HasIntersection() - lists overlap
        
      */
        bool HasSameOrderAndPins(const PinML &other) const;
      /**
      @par Description
      
      Returns an array of the Pin Types that are found in the in
      pin list. The returned array contains values of UTL::PINTYPE_TYPE.

        @par Example
        @code
PintypeTypeS1D 	myPinTypes = list1.GetBasicTypes();
        @endcode
        
      @par See Also
            
      - VerifyBasicTypes() - check the types present against required
      */
        PintypeTypeS1D GetBasicTypes() const;
      /**
      @par Synopsis
      
      - bool VerifyBasicTypes(const PintypeTypeS1D &types)
      - bool VerifyBasicTypes(const PintypeTypeS &types)
      
      @par Description
      
      VerifyBasicTypes allows the user to pass in one or more pintypes
      and get back a boolean indicating whether the pintypes for all 
      pins in the pin list are represented in the pin types passed in.
              
      @par Example

      @code
PinML allpins("AllPins");
PinM vcc("VCC");

PintypeTypeS1D pin_types = allpins.GetBasicTypes();

if (allpins.VerifyBasicTypes(PINTYPE_DIGITAL_PIN)) { 
    // all pins in the group are digital pins
    // do something digital
}
      @endcode
              
      @par See Also
            
      - GetBasicTypes() - get a list of the types present

      */
        bool VerifyBasicTypes(const PintypeTypeS1D &types) const;
        /** See @ref VerifyBasicTypes() */
        bool VerifyBasicTypes(const PintypeTypeS &types) const;
							// returns true if type is valid for pins
        /** See @ref PinM::GetConstraints() */
	bool GetConstraints(const PintypeConstraintTypeS &type, FloatM &Min, FloatM &Max) const;

                                                        // Will return pin index of specified pin or -1 indicating
                                                        // pin was not found.
    /** See @ref Type_List_Find 
    
        @par Example
        @code
        int pinFound = list1.Find("RX3");
        list1.Erase(pinFound);
        @endcode
    
    */
        int Find(const PinM &) const;
                                                        // Will remove Pin at specified pin index.
      /**
      @par Synopsis
      
      - void Erase(int index);
      
      @par Description

      Remove from the list the PinM element at the specified index.        
      
      @note If the int index is -1 (as is returned from Find() when the
      item is not found),  nothing is removed from the list.

        @par Example
        @code
        int pinFound = list1.Find("RX3");
        list1.Erase(pinFound);
        @endcode
        
        */
        void Erase(int index);

      /**
      @par Description
      
      Returns path resistance values of pins in the group.
      @par Example
      @code
FloatM1D resistance = list1.GetPathResistance();
      @endcode
        
      */
        FloatM1D GetPathResistance() const;
                                                        // Will clear the group to zero pins.
    /** See @ref Type_List_Erase */
        void Erase();
                                                        // Get an instance of an iterator for this array
    /** See @ref Type_Iter_Traversal */
        const PinMLIter Begin() const;                  // read only version
                                                        // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
        const PinMLIter RBegin() const;                 // read only version

        friend class PinMLIter;
    	static const SV_TYPE  TYPE = SV_PIN;
    	static const SV_CONFIG CFG = SV_LIST_M;
            private:
};
/** @} */

// *****************************************************************************
// RWArrayOfPinMIter class - Read / Write data iterator class for ArrayOfPinM class.

class ArrayOfPinM;                                      // forward reference

/** @defgroup PinMArrayOf ArrayOf PinM
@{
@ingroup Pin_Arrays
*/
/** @brief Read-write iterator for ArrayOf PinM */
class RWArrayOfPinMIter {
    public:
    /** See @ref Type_Iter_Const */
        RWArrayOfPinMIter();
    /** See @ref Type_Iter_Const */
        RWArrayOfPinMIter(const RWArrayOfPinMIter &);
    /** See @ref Type_Iter_Const */
        ~RWArrayOfPinMIter();
                                                       // Traversal operators
    /** See @ref Type_Iter_Traversal */
        RWArrayOfPinMIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
        RWArrayOfPinMIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
        RWArrayOfPinMIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
        RWArrayOfPinMIter &operator -= (int);
                                                // Comparison operators
    /** See @ref Type_Iter_Comp */
        bool operator == (const RWArrayOfPinMIter &) const;
    /** See @ref Type_Iter_Comp */
        bool operator != (const RWArrayOfPinMIter &) const;
                                                // Assignment operators
    /** See @ref Type_Iter_Const */
        RWArrayOfPinMIter &operator = (const RWArrayOfPinMIter &);      // copy another iterator
    /** See @ref Type_Iter_Const */
        RWArrayOfPinMIter &operator = (ArrayOfPinM &);                          // iterator for read / write
                                                // Dref operator
    /** See @ref Type_Iter_Traversal */
        PinM &operator * ();                            // access for read / write
    /** See @ref Type_Iter_Traversal */
        const PinM operator * () const;                 // access for read only
                                                // Traversal
    /** See @ref Type_Iter_Traversal */
        void Begin();                                   // start at beginning
    /** See @ref Type_Iter_Traversal */
        void RBegin();                                  // start at end
    /** See @ref Type_Iter_Traversal */
        bool End() const;                               // have we reached the end?
    /** See @ref Type_Iter_Traversal */
        bool REnd() const;                              // have we reached the beginning?

    protected:
        hdr_handle HD;
};

// *****************************************************************************
// RArrayOfPinMIter class - Read only data iterator class for ArrayOfPinM class.

/** @brief Read-only iterator for ArrayOf PinM */
class RArrayOfPinMIter {
    public:
    /** See @ref Type_Iter_Const */
        RArrayOfPinMIter();
    /** See @ref Type_Iter_Const */
        RArrayOfPinMIter(const RArrayOfPinMIter &);
    /** See @ref Type_Iter_Const */
        RArrayOfPinMIter(const RWArrayOfPinMIter &);
    /** See @ref Type_Iter_Const */
        ~RArrayOfPinMIter();
                                                // Traversal operators
    /** See @ref Type_Iter_Traversal */
        RArrayOfPinMIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
        RArrayOfPinMIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
        RArrayOfPinMIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
        RArrayOfPinMIter &operator -= (int);
                                                // Comparison operators
    /** See @ref Type_Iter_Comp */
        bool operator == (const RArrayOfPinMIter &) const;
    /** See @ref Type_Iter_Comp */
        bool operator != (const RArrayOfPinMIter &) const;
                                                // Assignment operators
    /** See @ref Type_Iter_Const */
        RArrayOfPinMIter &operator = (const RArrayOfPinMIter &);                // copy another iterator
    /** See @ref Type_Iter_Const */
        RArrayOfPinMIter &operator = (const RWArrayOfPinMIter &);       // copy RW iterator
    /** See @ref Type_Iter_Const */
        RArrayOfPinMIter &operator = (const ArrayOfPinM &);     // iterator for read / write
                                                // Dref operator
    /** See @ref Type_Iter_Traversal */
        const PinM operator * () const;                         // access for read only
                                                // Traversal
    /** See @ref Type_Iter_Traversal */
        void Begin();                                   // start at beginning
    /** See @ref Type_Iter_Traversal */
        void RBegin();                                  // start at end
    /** See @ref Type_Iter_Traversal */
        bool End() const;                               // have we reached the end?
    /** See @ref Type_Iter_Traversal */
        bool REnd() const;                              // have we reached the beginning?

    protected:
        hdr_handle HD;
};

// *****************************************************************************
// ArrayOfPinM class

/** @brief Class for ArrayOf PinM */
class ArrayOfPinM : public BasicVar {
    public:
                                                // Administration
    /** See @ref Type_Array_Const */
        explicit ArrayOfPinM(int size = 0);                     // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
        explicit ArrayOfPinM(int size, const PinM &val);                // initialization constructor, size and default
    /** See @ref Type_Array_Const */
        explicit ArrayOfPinM(const MagicVar &);                          // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
        explicit ArrayOfPinM(ArrayOfPinM &);                    // non const copy constructor
    /** See @ref Type_Array_Const */
        ArrayOfPinM(const ArrayOfPinM &);                       // copy constructor
    /** See @ref Type_Array_Const */
        ~ArrayOfPinM();                                         // destructor
                                                // Special operators
    /** See @ref Type_Array_Oper */
        PinM &operator [] (int);                                // read or write a location
    /** See @ref Type_Array_Oper */
        const PinM operator [] (int) const;                     // read a location
                                                // Conditional operators
    /** See @ref Type_Array_Cond */
        bool operator == (const MagicVar &) const;              // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
        bool operator != (const MagicVar &) const;              // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
        bool operator == (const PinM &) const;                  // logical equal
    /** See @ref Type_Array_Cond */
        bool operator == (const ArrayOfPinM &) const;       // logical equal
    /** See @ref Type_Array_Cond */
        bool operator != (const PinM &) const;                  // logical not equal
    /** See @ref Type_Array_Cond */
        bool operator != (const ArrayOfPinM &) const;       // logical not equal
                                                // Assignment operators
    /** See @ref Type_Array_Assign */
        ArrayOfPinM &operator = (const MagicVar &);             // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Assign */
        ArrayOfPinM &operator = (const PinM &);                 // equal
    /** See @ref Type_Array_Assign */
        ArrayOfPinM &operator = (const ArrayOfPinM &);  // equal
                                                // Services
                                                        // fix the type supported by this array. By default the type is
                                                        // set to SV_TYPE_NONE indicating that any typecan be used on any
                                                        // location of the array.
    /** See @ref ArrayOfBasicVar::SetFixedType */
        void SetFixedType(SV_TYPE type);
                                                        // returns any fixed type definition of stored variables
    /** See @ref ArrayOfBasicVar::GetArrayType */
        SV_TYPE GetArrayType () const;
                                                        // fix the config supported by this array. By default the config
                                                        // is set to SV_CONFIG_NONE indicating that any config can be
                                                        // used on any location of the array.
    /** See @ref ArrayOfBasicVar::SetFixedConfig */
        void SetFixedConfig(SV_CONFIG config);
                                                        // reteurn any fixed configuration of stored variables
    /** See @ref ArrayOfBasicVar::GetArrayConfig */
        SV_CONFIG GetArrayConfig () const;
                                                        // get a slice of the major dimension
    /** See @ref Type_Array_Slice */
        const ArrayOfPinM Slice(int start, int end) const;  // readable version
    /** See @ref Type_Array_Slice */
        ArrayOfPinM Slice(int start, int end);                  // read - write version
                                                        // get the size of the array
    /** See @ref Type_Array_GetSize */
        int GetSize() const;
                                                        // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
        void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // resize or realloc, initialize with val on resie or
                                                        // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
        void Resize(int size, const PinM &val, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
        const RWArrayOfPinMIter Begin();                        // read / write version
    /** See @ref Type_Iter_Traversal */
        const RArrayOfPinMIter Begin() const;                   // read only version
                                                        // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
        const RWArrayOfPinMIter RBegin();                       // read / write version
    /** See @ref Type_Iter_Traversal */
        const RArrayOfPinMIter RBegin() const;                  // read only version

                                                        // returns true if value is equal in any element.
    /** See @ref NNType_Cond_AllSite */
        bool AnyEqual(const PinM &) const;
    /** See @ref NNType_Cond_AllSite */
        bool AnyEqual(const ArrayOfPinM &) const;
                                                        // returns true if value is not equal in any element.
    /** See @ref NNType_Cond_AllSite */
        bool AllNotEqual(const PinM &) const;
    /** See @ref NNType_Cond_AllSite */
        bool AllNotEqual(const ArrayOfPinM &) const;
                                                        // returns array of bool representing the test
                                                        // for equal per index
    /** See @ref ArrayOfBasicVar::Equal */
        const BoolS1D Equal(const PinM &) const;
    /** See @ref ArrayOfBasicVar::Equal */
        const BoolS1D Equal(const ArrayOfPinM &) const;
                                                        // returns array of bool representing the test
                                                        // for not equal per index
    /** See @ref ArrayOfBasicVar::Equal */
        const BoolS1D NotEqual(const PinM &) const;
    /** See @ref ArrayOfBasicVar::Equal */
        const BoolS1D NotEqual(const ArrayOfPinM &) const;

        friend class RWArrayOfPinMIter;
        friend class RArrayOfPinMIter;
    protected:
        explicit ArrayOfPinM(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} */


// *****************************************************************************
// RWArrayOfPinMLIter class - Read / Write data iterator class for ArrayOfPinML class.

/** @brief Class for ArrayOf PinM List */
class ArrayOfPinML;                                     // forward reference

/** @defgroup PinArrayOfML ArrayOf PinM List
@{
@ingroup Pin_Arrays
*/
/** @brief Read-write iterator for ArrayOf PinM List */
class RWArrayOfPinMLIter {
    public:
    /** See @ref Type_Iter_Const */
        RWArrayOfPinMLIter();
    /** See @ref Type_Iter_Const */
        RWArrayOfPinMLIter(const RWArrayOfPinMLIter &);
    /** See @ref Type_Iter_Const */
        ~RWArrayOfPinMLIter();
                                                       // Traversal operators
    /** See @ref Type_Iter_Traversal */
        RWArrayOfPinMLIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
        RWArrayOfPinMLIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
        RWArrayOfPinMLIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
        RWArrayOfPinMLIter &operator -= (int);
                                                // Comparison operators
    /** See @ref Type_Iter_Comp */
        bool operator == (const RWArrayOfPinMLIter &) const;
    /** See @ref Type_Iter_Comp */
        bool operator != (const RWArrayOfPinMLIter &) const;
                                                // Assignment operators
    /** See @ref Type_Iter_Const */
        RWArrayOfPinMLIter &operator = (const RWArrayOfPinMLIter &);      // copy another iterator
    /** See @ref Type_Iter_Const */
        RWArrayOfPinMLIter &operator = (ArrayOfPinML &);                        // iterator for read / write
                                                // Dref operator
    /** See @ref Type_Iter_Traversal */
        PinML &operator * ();                           // access for read / write
    /** See @ref Type_Iter_Traversal */
        const PinML operator * () const;                // access for read only
                                                // Traversal
    /** See @ref Type_Iter_Traversal */
        void Begin();                                   // start at beginning
    /** See @ref Type_Iter_Traversal */
        void RBegin();                                  // start at end
    /** See @ref Type_Iter_Traversal */
        bool End() const;                               // have we reached the end?
    /** See @ref Type_Iter_Traversal */
        bool REnd() const;                              // have we reached the beginning?

    protected:
        hdr_handle HD;
};

// *****************************************************************************
// RArrayOfPinMLIter class - Read only data iterator class for ArrayOfPinML class.

/** @brief Read-only iterator for ArrayOf PinM */
class RArrayOfPinMLIter {
    public:
    /** See @ref Type_Iter_Const */
        RArrayOfPinMLIter();
    /** See @ref Type_Iter_Const */
        RArrayOfPinMLIter(const RArrayOfPinMLIter &);
    /** See @ref Type_Iter_Const */
        RArrayOfPinMLIter(const RWArrayOfPinMLIter &);
    /** See @ref Type_Iter_Const */
        ~RArrayOfPinMLIter();
                                                // Traversal operators
    /** See @ref Type_Iter_Traversal */
        RArrayOfPinMLIter &operator ++ ();
    /** See @ref Type_Iter_Traversal */
        RArrayOfPinMLIter &operator += (int);
    /** See @ref Type_Iter_Traversal */
        RArrayOfPinMLIter &operator -- ();
    /** See @ref Type_Iter_Traversal */
        RArrayOfPinMLIter &operator -= (int);
                                                // Comparison operators
    /** See @ref Type_Iter_Comp */
        bool operator == (const RArrayOfPinMLIter &) const;
    /** See @ref Type_Iter_Comp */
        bool operator != (const RArrayOfPinMLIter &) const;
                                                // Assignment operators
    /** See @ref Type_Iter_Const */
        RArrayOfPinMLIter &operator = (const RArrayOfPinMLIter &);              // copy another iterator
    /** See @ref Type_Iter_Const */
        RArrayOfPinMLIter &operator = (const RWArrayOfPinMLIter &);       // copy RW iterator
    /** See @ref Type_Iter_Const */
        RArrayOfPinMLIter &operator = (const ArrayOfPinML &);     // iterator for read / write
                                                // Dref operator
    /** See @ref Type_Iter_Traversal */
        const PinML operator * () const;                        // access for read only
                                                // Traversal
    /** See @ref Type_Iter_Traversal */
        void Begin();                                   // start at beginning
    /** See @ref Type_Iter_Traversal */
        void RBegin();                                  // start at end
    /** See @ref Type_Iter_Traversal */
        bool End() const;                               // have we reached the end?
    /** See @ref Type_Iter_Traversal */
        bool REnd() const;                              // have we reached the beginning?

    protected:
        hdr_handle HD;
};

// *****************************************************************************
// ArrayOfPinML class

/** @brief Class for ArrayOf PinM List */
class ArrayOfPinML : public BasicVar {
    public:
                                                // Administration
    /** See @ref Type_Array_Const */
        explicit ArrayOfPinML(int size = 0);                    // default and initialization constructor, size only
    /** See @ref Type_Array_Const */
        explicit ArrayOfPinML(int size, const PinML &val);      // initialization constructor, size and default
    /** See @ref Type_Array_Const */
        explicit ArrayOfPinML(const MagicVar &);                // initialize with UTL_VOID, etc.
    /** See @ref Type_Array_Const */
        explicit ArrayOfPinML(ArrayOfPinML &);                  // non const copy constructor
    /** See @ref Type_Array_Const */
        ArrayOfPinML(const ArrayOfPinML &);                     // copy constructor
    /** See @ref Type_Array_Const */
        explicit ArrayOfPinML(const PinML &);                   // copy constructor
    /** See @ref Type_Array_Const */
        ~ArrayOfPinML();                                        // destructor
                                                // Special operators
    /** See @ref Type_Array_Oper */
        PinML &operator [] (int);                               // read or write a location
    /** See @ref Type_Array_Oper */
        const PinML operator [] (int) const;                    // read a location
                                                // Conditional operators
    /** See @ref Type_Array_Cond */
        bool operator == (const MagicVar &) const;              // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
        bool operator != (const MagicVar &) const;              // compare for UTL_VOID, etc.
    /** See @ref Type_Array_Cond */
        bool operator == (const PinML &) const;                 // logical equal
    /** See @ref Type_Array_Cond */
        bool operator == (const ArrayOfPinML &) const;          // logical equal
    /** See @ref Type_Array_Cond */
        bool operator != (const PinML &) const;                 // logical not equal
    /** See @ref Type_Array_Cond */
        bool operator != (const ArrayOfPinML &) const;          // logical not equal
                                                // Assignment operators
    /** See @ref Type_Array_Const */
        ArrayOfPinML &operator = (const MagicVar &);            // assign to UTL_VOID, etc.
    /** See @ref Type_Array_Const */
        ArrayOfPinML &operator = (const PinML &);               // equal
    /** See @ref Type_Array_Const */
        ArrayOfPinML &operator = (const ArrayOfPinML &);        // equal
                                                // Services
                                                        // fix the type supported by this array. By default the type is
                                                        // set to SV_TYPE_NONE indicating that any typecan be used on any
                                                        // location of the array.
    /** See @ref ArrayOfBasicVar::SetFixedType */
        void SetFixedType(SV_TYPE type);
                                                        // returns any fixed type definition of stored variables
    /** See @ref ArrayOfBasicVar::GetArrayType */
        SV_TYPE GetArrayType () const;
                                                        // fix the config supported by this array. By default the config
                                                        // is set to SV_CONFIG_NONE indicating that any config can be
                                                        // used on any location of the array.
    /** See @ref ArrayOfBasicVar::SetFixedConfig */
        void SetFixedConfig(SV_CONFIG config);
                                                        // reteurn any fixed configuration of stored variables
    /** See @ref ArrayOfBasicVar::GetArrayConfig */
        SV_CONFIG GetArrayConfig () const;
                                                        // get a slice of the major dimension
    /** See @ref Type_Array_Slice */
        const ArrayOfPinML Slice(int start, int end) const;  // readable version
    /** See @ref Type_Array_Slice */
        ArrayOfPinML Slice(int start, int end);              // read - write version
                                                        // get the size of the array
    /** See @ref Type_Array_GetSize */
        int GetSize() const;
                                                        // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
    /** See @ref Type_Array_Resize */
        void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // resize or realloc, initialize with val on resie or
                                                        // initialize new cells with val on realloc.
    /** See @ref Type_Array_Resize */
        void Resize(int size, const PinML &val, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // Get an instance of a data iterator for this array
    /** See @ref Type_Iter_Traversal */
        const RWArrayOfPinMLIter Begin();                       // read / write version
    /** See @ref Type_Iter_Traversal */
        const RArrayOfPinMLIter Begin() const;                  // read only version
                                                        // Get an instance of a reverse iterator for this array
    /** See @ref Type_Iter_Traversal */
        const RWArrayOfPinMLIter RBegin();                      // read / write version
    /** See @ref Type_Iter_Traversal */
        const RArrayOfPinMLIter RBegin() const;                 // read only version

                                                        // returns true if value is equal in any element.
    /** See @ref NNType_Cond_AllSite */
        bool AnyEqual(const PinML &) const;
    /** See @ref NNType_Cond_AllSite */
        bool AnyEqual(const ArrayOfPinML &) const;
                                                        // returns true if value is not equal in any element.
    /** See @ref NNType_Cond_AllSite */
        bool AllNotEqual(const PinML &) const;
    /** See @ref NNType_Cond_AllSite */
        bool AllNotEqual(const ArrayOfPinML &) const;
                                                        // returns array of bool representing the test
                                                        // for equal per index
    /** See @ref ArrayOfBasicVar::Equal */
        const BoolS1D Equal(const PinML &) const;
    /** See @ref ArrayOfBasicVar::Equal */
        const BoolS1D Equal(const ArrayOfPinML &) const;
                                                        // returns array of bool representing the test
                                                        // for not equal per index
    /** See @ref ArrayOfBasicVar::Equal */
        const BoolS1D NotEqual(const PinML &) const;
    /** See @ref ArrayOfBasicVar::Equal */
        const BoolS1D NotEqual(const ArrayOfPinML &) const;

        friend class RWArrayOfPinMLIter;
        friend class RArrayOfPinMLIter;
    protected:
        explicit ArrayOfPinML(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};
/** @} PinArrayOfML */
/** @} Pin_Arrays */
/** @} Pin */

} // namespace UTL 

