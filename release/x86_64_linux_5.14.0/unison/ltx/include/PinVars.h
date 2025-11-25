#pragma once

#include "BasicEnumVars.h"


// ****************************** Unison ***************************************
// PinVars.h
// Structured variable definitions for Pin classes.
// ****************************** Unison ***************************************




namespace UTL {


    // ENUM DECLARATIONS ***********************************************************
    enum PINTYPE_COL_TYPE
    {
       PINTYPE_COL_MIN,          // Minimum constraint parameter
       PINTYPE_COL_MAX           // Maximum constraint parameterM
    };
    
    enum PINTYPE_DIRECTION
    {
       PINTYPE_INPUT,            // Tester drives into DUT
       PINTYPE_OUTPUT,           // DUT drives into tester
       PINTYPE_BIDIRECT,         // DUT pin is an I/O pin
       PINTYPE_NODIRECTION       // No direction
    };
    
    enum PINTYPE_TYPE
    {
       PINTYPE_DIGITAL_PIN,      // Digital DUT pin - DIGITAL and VI drivers
       PINTYPE_DSP_PIN,          // DSP (DIG/AWG) pin - DSP and VI drivers
       PINTYPE_RF_PIN,           // RF pin - RF and VI drivers
       PINTYPE_VI_PIN,           // VI (DC) pin - VI driver
       PINTYPE_NULL_PIN,         // Not a DUT pin (internal bond pins) or no connect
       PINTYPE_GROUND_PIN,       // Non active DUT ground pin
       PINTYPE_CBIT_PIN,         // Used to identify control bits - CBIT driver
       PINTYPE_RESOURCE_PIN,     // General resource, way to disable pin type features
       PINTYPE_TMU_PIN,          // TMU pin - TMU and VI drivers
       PINTYPE_SERDES_PIN,       // Serdes DUT pin - SERDES and VI drivers
       PINTYPE_MAX_TYPE,

       PINTYPE_ANALOG_PIN = PINTYPE_DSP_PIN,  // obsolete, use #PINTYPE_DSP_PIN
       PINTYPE_POWER_PIN = PINTYPE_VI_PIN,    // obsolete, use #PINTYPE_VI_PIN
       PINTYPE_DCREF_PIN = PINTYPE_VI_PIN     // obsolete, use #PINTYPE_VI_PIN
    };

    enum PINTYPE_CONSTRAINT_TYPE
    {
       PINTYPE_VOLTAGE,		// Overall pin voltage
       PINTYPE_CURRENT,		// Overall pin voltage
       PINTYPE_VIH,		// Overall pin voltage shared with Serdes
       PINTYPE_VIL,		// Digital Voltage Input High shared with Serdes
       PINTYPE_VOH,		// Digital pin voltage
       PINTYPE_VOL,		// Digital pin voltage
       PINTYPE_IOH,		// Digital pin voltage
       PINTYPE_IOL,		// Digital pin voltage
       PINTYPE_VREF,		// Digital pin voltage shared with Serdes
       PINTYPE_CLAMP_HI,	// Digital pin voltage
       PINTYPE_CLAMP_LO,	// Digital pin voltage
       PINTYPE_DECOUPLING,      // VI Power Decoupling Capacitance
//       PINTYPE_ICCMAX,	// VI Power Current
//       PINTYPE_VCC,		// VI Power Voltage
//       PINTYPE_REF_VOLTAGE,	// VI Reference Voltage
//       PINTYPE_REF_CURRENT	// VI Reference Current
       PINTYPE_POWER_LEVEL,     // RF pin power level
       PINTYPE_VOB,		// Serdes pin voltage
       PINTYPE_VOD,		// Serdes pin voltage
       PINTYPE_VCOM,		// Serdes pin voltage
       PINTYPE_VSWING 		// Serdes pin voltage swing
    };
    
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


class PinM : public BasicVar {
    public:

        PinM();

        PinM(const char *);                             // lookup by pin name
        explicit PinM(const MagicVar &);                // initialize with UTL_VOID, etc.
        PinM(const StringS &);                          // lookup by pin name
        PinM(const PinM &);                             // copy constructor
        ~PinM();
                                                // Assignment operators

        PinM &operator = (const MagicVar &);            // assign to UTL_VOID, etc.
        PinM &operator = (const PinM &);                // equal
        PinM &operator = (const char *);                // equal name
        PinM &operator = (const StringS &);             // equal name
                                                // Comparison operators

        bool operator == (const MagicVar &) const;      // compare for UTL_VOID, etc.
        bool operator != (const MagicVar &) const;      // compare for UTL_VOID, etc.
        bool operator == (const PinM &) const;
        bool operator != (const PinM &) const;


	PinML operator + (const PinM &) const;

	PinML operator + (const GlobalPinM &) const;

	PinML operator + (const PinML &) const;

	PinML operator + (const GlobalPinML &) const;

                                                // Services
                                                        // returns true if the pin is currently active. Will
                                                        // also return false if variable is UTL_VOID.

        bool ValidPin() const;
                                                        // returns the DUT pin name.

        const StringS GetName() const;
                                                        // returns a string representing the instrument and
                                                        // instance that is assigned to the site. Will return
                                                        // a blank string is there is not an assignment.

        const StringS GetChannelName(SITE) const;
							// returns the resource instances assigned to this
							// pin. For unassigned pins this method will return
							// negative 1 (-1).

        const IntM GetResourceInstance() const;
							// returns slot number for the resource or negative
                                                        // 1 (-1) if not applicable.

	const IntM GetSlotNumber() const;
							// returns slot channel number for the resource 
                                                        // or negative 1 (-1) if not applicable.

	const IntM GetSlotChannel() const;


                                                        // returns the PinType object assigned to the pin.

        const StringS GetPinType() const;



        void Clear();


							// returns true if type is valid for pin

	bool GetConstraints(const PintypeConstraintTypeS &type, FloatM &Min, FloatM &Max) const;


        void SetPathResistance(const FloatM &resistance);


        FloatM GetPathResistance() const;

        friend class PinML;
        static const SV_TYPE  TYPE = SV_PIN;
        static const SV_CONFIG CFG = SV_SCALAR_M;
            private:
};


// ***************************************************************************** 
// PinMLIter class - iterator for the PinML class.

class ArrayOfPinML;
class PinML;                                    // forward reference

class PinMLIter {
    public:


        PinMLIter();                            // default constructor
        PinMLIter(const PinMLIter &);           // copy constructor
        ~PinMLIter();
                                                // Traversal operators
 

        PinMLIter &operator ++ ();
        PinMLIter &operator += (int inc);
        PinMLIter &operator -- ();
        PinMLIter &operator -= (int inc);
        const PinMLIter operator + (int inc) const;
        const PinMLIter operator - (int inc) const;
                                                // Comparison operators
        bool operator == (const PinMLIter &) const;
        bool operator != (const PinMLIter &) const;
                                                // Assignment operators
        PinMLIter &operator = (const PinMLIter &);      // copy another iterator
                                                // Dref operator
        const PinM operator * () const;                        // access for read only
                                                // Traversal
        void Begin();                                   // start at beginning
        void RBegin();                                  // start at end
        bool End() const;                               // have we reached the end?
        bool REnd() const;                              // have we reached the beginning?

        friend class PinML;
    protected:
        hdr_handle HD;
};

// ***************************************************************************** 
// PinML class - This class represents a list of PinM classes (pin group). This
// PinML works differently than the other List varible types in that is removes
// redundant pins in operations that add pins.

class PinML : public BasicVar {
    public:
        PinML();
                                                        // Specify pin name, pin group name, or pin             
                                                        // group expression in the syntax of expression
                                                        // processor.

        PinML(const char *);                            // needed for assignment at declaration
        PinML(const StringS &);                         // initialize with string
        PinML(const PinM &);                            // initialization with single pin
        PinML(const GlobalPinM &);             		    // initialization with single pin
        explicit PinML(const MagicVar &);               // initialize with UTL_VOID, etc.
        PinML(const PinML &);                           // copy constructor
        explicit PinML(const ArrayOfPinML &);           // copy constructor
        ~PinML();
                                                // Special operators
        PinM & operator [] (int);                       // read or write the pin at the specified index
        const PinM operator [] (int) const;             // read the pin at the specified index
                                                // Unary operators

        const PinML operator + (const PinM &) const;    // return union of this group and specified pin.

        const PinML operator + (const GlobalPinM &) const;    // return union of this group and specified pin.

        const PinML operator + (const PinML &) const;   // return union of this group and specified pin group.

        const PinML operator + (const GlobalPinML &) const;   // return union of this group and specified pin group.
        const PinML operator - (const PinM &) const;    // return exclusion of this group and specified pin.
        const PinML operator - (const GlobalPinM &) const;    // return exclusion of this group and specified pin.
        const PinML operator - (const PinML &) const;   // return exclusion of this group and specified pin group.
        const PinML operator - (const GlobalPinML &) const;   // return exclusion of this group and specified pin group.

        const PinML operator * (const PinM &) const;    // return intersection of this group and specified pin.
        const PinML operator * (const PinML &) const;   // return intersection of this group and specified pin group.
                                                // Comparison operators
        bool operator == (const MagicVar &) const;      // compare for UTL_VOID, etc.
        bool operator != (const MagicVar &) const;      // compare for UTL_VOID, etc.
        bool operator == (const PinM &) const;          // test for equal
        bool operator == (const PinML &) const;         // test for equal
        bool operator != (const PinM &) const;          // test for not equal
        bool operator != (const PinML &) const;         // test for not equal
        bool operator < (const PinM &) const;           // test for subset
        bool operator < (const PinML &) const;          // test for subset
        bool operator <= (const PinM &) const;          // test for subset or equal
        bool operator <= (const PinML &) const;         // test for subset or equal
        bool operator > (const PinM &) const;           // test for superset
        bool operator > (const PinML &) const;          // test for superset
        bool operator >= (const PinM &) const;          // test for superset or equal

        bool operator >= (const PinML &) const;         // test for superset or equal

        bool HasIntersection (const PinML &) const;     // test for intersection
                                                // Assignment operators
        PinML &operator = (const MagicVar &);           // assign to UTL_VOID, etc.
        PinML &operator = (const PinM &);               // equal to specified pin.
        PinML &operator = (const PinML &);              // equal to specified pin group.
        PinML &operator = (const ArrayOfPinML &);       // equal to specified pin group - removes redundancies
        PinML &operator = (const char *);               // equal to specified pin expression
        PinML &operator = (const StringS &);            // equal to specified pin expression

        PinML &operator += (const PinM &);              // union of this group and specified pin.

        PinML &operator += (const PinML &);             // union of this group and specified pin group.

        PinML &operator += (const char *);              // union of this group and specified pin expression.

        PinML &operator += (const StringS &);           // union of this group and specified pin expression.
        PinML &operator -= (const PinM &);              // exclusion of this group and specified pin.
        PinML &operator -= (const PinML &);             // exclusion of this group and specified pin group.
        PinML &operator -= (const char *);              // exclusion of this group and specified pin expression.
        PinML &operator -= (const StringS &);           // exclusion of this group and specified pin expression.

        PinML &operator *= (const PinM &);              // intersection of this group and specified pin.
        PinML &operator *= (const PinML &);             // intersection of this group and specified pin group.
        PinML &operator *= (const char *);              // intersection of this group and specified pin expression.
        PinML &operator *= (const StringS &);           // intersection of this group and specified pin expression.
                                                // Services
                                                        // return the number of pins in group

        int GetNumPins() const;
                                                        // returns true if the group is currently active. Will
                                                        // also return false if variable is UTL_VOID.

        bool ValidGroup() const;
                                                        // returns the Pin Group name if it was created as
                                                        // a named pin group in the PackageTool.

        const StringS GetName() const;

        bool HasSameOrderAndPins(const PinML &other) const;

        PintypeTypeS1D GetBasicTypes() const;

        bool VerifyBasicTypes(const PintypeTypeS1D &types) const;
        bool VerifyBasicTypes(const PintypeTypeS &types) const;
							// returns true if type is valid for pins
	bool GetConstraints(const PintypeConstraintTypeS &type, FloatM &Min, FloatM &Max) const;

                                                        // Will return pin index of specified pin or -1 indicating
                                                        // pin was not found.

        int Find(const PinM &) const;
                                                        // Will remove Pin at specified pin index.

        void Erase(int index);


        FloatM1D GetPathResistance() const;
                                                        // Will clear the group to zero pins.
        void Erase();
                                                        // Get an instance of an iterator for this array
        const PinMLIter Begin() const;                  // read only version
                                                        // Get an instance of a reverse iterator for this array
        const PinMLIter RBegin() const;                 // read only version

        friend class PinMLIter;
    	static const SV_TYPE  TYPE = SV_PIN;
    	static const SV_CONFIG CFG = SV_LIST_M;
            private:
};

// *****************************************************************************
// RWArrayOfPinMIter class - Read / Write data iterator class for ArrayOfPinM class.

class ArrayOfPinM;                                      // forward reference


class RWArrayOfPinMIter {
    public:
        RWArrayOfPinMIter();
        RWArrayOfPinMIter(const RWArrayOfPinMIter &);
        ~RWArrayOfPinMIter();
                                                       // Traversal operators
        RWArrayOfPinMIter &operator ++ ();
        RWArrayOfPinMIter &operator += (int);
        RWArrayOfPinMIter &operator -- ();
        RWArrayOfPinMIter &operator -= (int);
                                                // Comparison operators
        bool operator == (const RWArrayOfPinMIter &) const;
        bool operator != (const RWArrayOfPinMIter &) const;
                                                // Assignment operators
        RWArrayOfPinMIter &operator = (const RWArrayOfPinMIter &);      // copy another iterator
        RWArrayOfPinMIter &operator = (ArrayOfPinM &);                          // iterator for read / write
                                                // Dref operator
        PinM &operator * ();                            // access for read / write
        const PinM operator * () const;                 // access for read only
                                                // Traversal
        void Begin();                                   // start at beginning
        void RBegin();                                  // start at end
        bool End() const;                               // have we reached the end?
        bool REnd() const;                              // have we reached the beginning?

    protected:
        hdr_handle HD;
};

// *****************************************************************************
// RArrayOfPinMIter class - Read only data iterator class for ArrayOfPinM class.

class RArrayOfPinMIter {
    public:
        RArrayOfPinMIter();
        RArrayOfPinMIter(const RArrayOfPinMIter &);
        RArrayOfPinMIter(const RWArrayOfPinMIter &);
        ~RArrayOfPinMIter();
                                                // Traversal operators
        RArrayOfPinMIter &operator ++ ();
        RArrayOfPinMIter &operator += (int);
        RArrayOfPinMIter &operator -- ();
        RArrayOfPinMIter &operator -= (int);
                                                // Comparison operators
        bool operator == (const RArrayOfPinMIter &) const;
        bool operator != (const RArrayOfPinMIter &) const;
                                                // Assignment operators
        RArrayOfPinMIter &operator = (const RArrayOfPinMIter &);                // copy another iterator
        RArrayOfPinMIter &operator = (const RWArrayOfPinMIter &);       // copy RW iterator
        RArrayOfPinMIter &operator = (const ArrayOfPinM &);     // iterator for read / write
                                                // Dref operator
        const PinM operator * () const;                         // access for read only
                                                // Traversal
        void Begin();                                   // start at beginning
        void RBegin();                                  // start at end
        bool End() const;                               // have we reached the end?
        bool REnd() const;                              // have we reached the beginning?

    protected:
        hdr_handle HD;
};

// *****************************************************************************
// ArrayOfPinM class

class ArrayOfPinM : public BasicVar {
    public:
                                                // Administration
        explicit ArrayOfPinM(int size = 0);                     // default and initialization constructor, size only
        explicit ArrayOfPinM(int size, const PinM &val);                // initialization constructor, size and default
        explicit ArrayOfPinM(const MagicVar &);                          // initialize with UTL_VOID, etc.
        explicit ArrayOfPinM(ArrayOfPinM &);                    // non const copy constructor
        ArrayOfPinM(const ArrayOfPinM &);                       // copy constructor
        ~ArrayOfPinM();                                         // destructor
                                                // Special operators
        PinM &operator [] (int);                                // read or write a location
        const PinM operator [] (int) const;                     // read a location
                                                // Conditional operators
        bool operator == (const MagicVar &) const;              // compare for UTL_VOID, etc.
        bool operator != (const MagicVar &) const;              // compare for UTL_VOID, etc.
        bool operator == (const PinM &) const;                  // logical equal
        bool operator == (const ArrayOfPinM &) const;       // logical equal
        bool operator != (const PinM &) const;                  // logical not equal
        bool operator != (const ArrayOfPinM &) const;       // logical not equal
                                                // Assignment operators
        ArrayOfPinM &operator = (const MagicVar &);             // assign to UTL_VOID, etc.
        ArrayOfPinM &operator = (const PinM &);                 // equal
        ArrayOfPinM &operator = (const ArrayOfPinM &);  // equal
                                                // Services
                                                        // fix the type supported by this array. By default the type is
                                                        // set to SV_TYPE_NONE indicating that any typecan be used on any
                                                        // location of the array.
        void SetFixedType(SV_TYPE type);
                                                        // returns any fixed type definition of stored variables
        SV_TYPE GetArrayType () const;
                                                        // fix the config supported by this array. By default the config
                                                        // is set to SV_CONFIG_NONE indicating that any config can be
                                                        // used on any location of the array.
        void SetFixedConfig(SV_CONFIG config);
                                                        // reteurn any fixed configuration of stored variables
        SV_CONFIG GetArrayConfig () const;
                                                        // get a slice of the major dimension
        const ArrayOfPinM Slice(int start, int end) const;  // readable version
        ArrayOfPinM Slice(int start, int end);                  // read - write version
                                                        // get the size of the array
        int GetSize() const;
                                                        // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
        void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // resize or realloc, initialize with val on resie or
                                                        // initialize new cells with val on realloc.
        void Resize(int size, const PinM &val, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // Get an instance of a data iterator for this array
        const RWArrayOfPinMIter Begin();                        // read / write version
        const RArrayOfPinMIter Begin() const;                   // read only version
                                                        // Get an instance of a reverse iterator for this array
        const RWArrayOfPinMIter RBegin();                       // read / write version
        const RArrayOfPinMIter RBegin() const;                  // read only version

                                                        // returns true if value is equal in any element.
        bool AnyEqual(const PinM &) const;
        bool AnyEqual(const ArrayOfPinM &) const;
                                                        // returns true if value is not equal in any element.
        bool AllNotEqual(const PinM &) const;
        bool AllNotEqual(const ArrayOfPinM &) const;
                                                        // returns array of bool representing the test
                                                        // for equal per index
        const BoolS1D Equal(const PinM &) const;
        const BoolS1D Equal(const ArrayOfPinM &) const;
                                                        // returns array of bool representing the test
                                                        // for not equal per index
        const BoolS1D NotEqual(const PinM &) const;
        const BoolS1D NotEqual(const ArrayOfPinM &) const;

        friend class RWArrayOfPinMIter;
        friend class RArrayOfPinMIter;
    protected:
        explicit ArrayOfPinM(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};


// *****************************************************************************
// RWArrayOfPinMLIter class - Read / Write data iterator class for ArrayOfPinML class.

class ArrayOfPinML;                                     // forward reference


class RWArrayOfPinMLIter {
    public:
        RWArrayOfPinMLIter();
        RWArrayOfPinMLIter(const RWArrayOfPinMLIter &);
        ~RWArrayOfPinMLIter();
                                                       // Traversal operators
        RWArrayOfPinMLIter &operator ++ ();
        RWArrayOfPinMLIter &operator += (int);
        RWArrayOfPinMLIter &operator -- ();
        RWArrayOfPinMLIter &operator -= (int);
                                                // Comparison operators
        bool operator == (const RWArrayOfPinMLIter &) const;
        bool operator != (const RWArrayOfPinMLIter &) const;
                                                // Assignment operators
        RWArrayOfPinMLIter &operator = (const RWArrayOfPinMLIter &);      // copy another iterator
        RWArrayOfPinMLIter &operator = (ArrayOfPinML &);                        // iterator for read / write
                                                // Dref operator
        PinML &operator * ();                           // access for read / write
        const PinML operator * () const;                // access for read only
                                                // Traversal
        void Begin();                                   // start at beginning
        void RBegin();                                  // start at end
        bool End() const;                               // have we reached the end?
        bool REnd() const;                              // have we reached the beginning?

    protected:
        hdr_handle HD;
};

// *****************************************************************************
// RArrayOfPinMLIter class - Read only data iterator class for ArrayOfPinML class.

class RArrayOfPinMLIter {
    public:
        RArrayOfPinMLIter();
        RArrayOfPinMLIter(const RArrayOfPinMLIter &);
        RArrayOfPinMLIter(const RWArrayOfPinMLIter &);
        ~RArrayOfPinMLIter();
                                                // Traversal operators
        RArrayOfPinMLIter &operator ++ ();
        RArrayOfPinMLIter &operator += (int);
        RArrayOfPinMLIter &operator -- ();
        RArrayOfPinMLIter &operator -= (int);
                                                // Comparison operators
        bool operator == (const RArrayOfPinMLIter &) const;
        bool operator != (const RArrayOfPinMLIter &) const;
                                                // Assignment operators
        RArrayOfPinMLIter &operator = (const RArrayOfPinMLIter &);              // copy another iterator
        RArrayOfPinMLIter &operator = (const RWArrayOfPinMLIter &);       // copy RW iterator
        RArrayOfPinMLIter &operator = (const ArrayOfPinML &);     // iterator for read / write
                                                // Dref operator
        const PinML operator * () const;                        // access for read only
                                                // Traversal
        void Begin();                                   // start at beginning
        void RBegin();                                  // start at end
        bool End() const;                               // have we reached the end?
        bool REnd() const;                              // have we reached the beginning?

    protected:
        hdr_handle HD;
};

// *****************************************************************************
// ArrayOfPinML class

class ArrayOfPinML : public BasicVar {
    public:
                                                // Administration
        explicit ArrayOfPinML(int size = 0);                    // default and initialization constructor, size only
        explicit ArrayOfPinML(int size, const PinML &val);      // initialization constructor, size and default
        explicit ArrayOfPinML(const MagicVar &);                // initialize with UTL_VOID, etc.
        explicit ArrayOfPinML(ArrayOfPinML &);                  // non const copy constructor
        ArrayOfPinML(const ArrayOfPinML &);                     // copy constructor
        explicit ArrayOfPinML(const PinML &);                   // copy constructor
        ~ArrayOfPinML();                                        // destructor
                                                // Special operators
        PinML &operator [] (int);                               // read or write a location
        const PinML operator [] (int) const;                    // read a location
                                                // Conditional operators
        bool operator == (const MagicVar &) const;              // compare for UTL_VOID, etc.
        bool operator != (const MagicVar &) const;              // compare for UTL_VOID, etc.
        bool operator == (const PinML &) const;                 // logical equal
        bool operator == (const ArrayOfPinML &) const;          // logical equal
        bool operator != (const PinML &) const;                 // logical not equal
        bool operator != (const ArrayOfPinML &) const;          // logical not equal
                                                // Assignment operators
        ArrayOfPinML &operator = (const MagicVar &);            // assign to UTL_VOID, etc.
        ArrayOfPinML &operator = (const PinML &);               // equal
        ArrayOfPinML &operator = (const ArrayOfPinML &);        // equal
                                                // Services
                                                        // fix the type supported by this array. By default the type is
                                                        // set to SV_TYPE_NONE indicating that any typecan be used on any
                                                        // location of the array.
        void SetFixedType(SV_TYPE type);
                                                        // returns any fixed type definition of stored variables
        SV_TYPE GetArrayType () const;
                                                        // fix the config supported by this array. By default the config
                                                        // is set to SV_CONFIG_NONE indicating that any config can be
                                                        // used on any location of the array.
        void SetFixedConfig(SV_CONFIG config);
                                                        // reteurn any fixed configuration of stored variables
        SV_CONFIG GetArrayConfig () const;
                                                        // get a slice of the major dimension
        const ArrayOfPinML Slice(int start, int end) const;  // readable version
        ArrayOfPinML Slice(int start, int end);              // read - write version
                                                        // get the size of the array
        int GetSize() const;
                                                        // resize (SV_CONTENT_LOSE) or realloc (SV_CONTENT_KEEP)
        void Resize(int size, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // resize or realloc, initialize with val on resie or
                                                        // initialize new cells with val on realloc.
        void Resize(int size, const PinML &val, SV_CONTENT content = SV_CONTENT_KEEP);
                                                        // Get an instance of a data iterator for this array
        const RWArrayOfPinMLIter Begin();                       // read / write version
        const RArrayOfPinMLIter Begin() const;                  // read only version
                                                        // Get an instance of a reverse iterator for this array
        const RWArrayOfPinMLIter RBegin();                      // read / write version
        const RArrayOfPinMLIter RBegin() const;                 // read only version

                                                        // returns true if value is equal in any element.
        bool AnyEqual(const PinML &) const;
        bool AnyEqual(const ArrayOfPinML &) const;
                                                        // returns true if value is not equal in any element.
        bool AllNotEqual(const PinML &) const;
        bool AllNotEqual(const ArrayOfPinML &) const;
                                                        // returns array of bool representing the test
                                                        // for equal per index
        const BoolS1D Equal(const PinML &) const;
        const BoolS1D Equal(const ArrayOfPinML &) const;
                                                        // returns array of bool representing the test
                                                        // for not equal per index
        const BoolS1D NotEqual(const PinML &) const;
        const BoolS1D NotEqual(const ArrayOfPinML &) const;

        friend class RWArrayOfPinMLIter;
        friend class RArrayOfPinMLIter;
    protected:
        explicit ArrayOfPinML(const UTL_NO_ARGS &) : BasicVar(UTL_NO_ARGS()) {}
};

} // namespace UTL 

