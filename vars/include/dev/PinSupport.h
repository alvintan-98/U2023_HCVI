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

#include "dev/UTLResourceManager.h"
#include "UnisonGlobals.h"              // global definitions 
#include "PinVars.h"
#include "dev/VarSites.h"
#include <list>
#include <map>
#include <vector>
#include <string>
#include <sstream>
#include "dev/VarTypedefs.h"
#include "cosmlib/managed_object/ManagedObjectContainers.h"
#include "testerbus/resource/Resource.h"

#include <stdint.h>
#include <cstring>


class utl_IPinML;			// forward reference
/// @file
/// @brief Defines @ref PinSupport "Extended Pin" object APIs 
/// @defgroup PinSupport Extended Pin Support
/// @par Description
/// The Extended Pin Support API is a collection of functions and classes that provide
/// extended information and fast access to Pin based variables and Pin indexed variables.
/// The Unison Adapterboard resolve will report all pins to the Unison pin APIs which are
/// available as PinM variables. The user defines PinGroup objects and PinGroup expressions
/// which are reported to the Unison APIs as PinML variables.
/// @par
/// As part of the driver interface, the driver developer reports resource information 
/// upon startup using the UTL_RESOURCE_DESCRIPTION class. The resource information is 
/// assigned to a Pin at the Site index specified in the Adapterboard object. This 
/// information and other information such as the board slot and board channel and 
/// given back to the driver using an internal version of the PinML called utl_IPinML.
/// @par
/// The utl_IPinML is used by the driver Property Manager as an indicated of which
/// drivers need to be executed. When a PinML spans more than one driver, each driver
/// will be called to execute the statement. Many of the driver APIs are oriented to
/// return results using the "M1D" (multsite array) varibles so values for each
/// resource can be returned. In this situation the driver is responsible for locating
/// their information in the appropriate pin index and Site for their resource. The
/// Extended Pin Support functions assist in that effort. The utl_IPinMLIter class
/// is used to iterate through the utl_IPinML and only process the resources belonging
/// to the driver. The iterator returns a small class of useful information in the
/// form of a utl_PinSRec. A set of Data Iterators are also provided which take in
/// a utl_IPinMLIter instance and interface with the various configurations of variables
/// to make the organization of results much more simple. The support is also used
/// when programming per site, per pin values into the instrument.
/// @par
/// Another feature provided in the Extended Pin support is the Dynamic Pin feature.
/// This feature gives the driver writer a way to dynamically create a DUT pin that
/// is configured with other resources. A typical usage of this feature is for using
/// one driver as the front end to another driver. The front end driver can then
/// translate the user resources to the alternative resources and create a DUT pin
/// (PinM) with the correct resources. The driver writer is responsible for managing
/// the Dynamic Pins.
/// @{
/// @ingroup ModelSupport


// ***************************************************************************** 
// The UTL_AddValidationTypes function is used to replace the validation HW types
// that are assigned to the specified pin. This is supplied for unit_test support.
// This operation should be done before creating any utl_IPinML groups. The function
// will return true if it succeeds, false if there is an issue with the specified
// data or the pin was not found.

/// @cond DoNotProcess
bool UTL_AddValidationTypes(const char *pin_name, int *validation_types, int num_types);
/// @endcond

// ***************************************************************************** 
// The UTL_AllocateDynamicPin function will allocate a dynamic PinM and return
// the allocated PinM or an invalid PinM. The user must pass in a std::vector of int
// values which are the resource numbers wanted for the assignment indexed by site
// number (starting at SITE_1 which is a 1). The allocation expects that all the
// resources belong to the same generic driver type. The allocation will accept
// resource numbers of negative 1 (-1) indicating no resource and will accept the
// size of the std::vector less than the maximum loaded site to which it will infer -1
// for the remainder.
// At this time this service supports only 1024 total dynamic pins so the user
// of this routine must manage their dynamic pins and deallocate them when finished.
// If a request for allocation is made when there are no more dynamic pins the
// routine will an invalid PinM (will fail the ValidPin() method on the PinM) which
// can be considered a fault condition. If the caller wants to fault that is their option.

/// @par
/// The UTL_AllocateDynamicPin function will allocate a dynamic PinM and return
/// the allocated PinM or an invalid PinM. The user must pass in a std::vector of int
/// values which are the resource numbers wanted for the assignment indexed by site
/// number (starting at SITE_1 which is a 1). The allocation expects that all the
/// resources belong to the same generic driver type. The allocation will accept
/// resource numbers of negative 1 (-1) indicating no resource and will accept the
/// size of the std::vector less than the maximum loaded site to which it will infer -1
/// for the remainder.
/// At this time this service supports only 1024 total dynamic pins so the user
/// of this routine must manage their dynamic pins and deallocate them when finished.
/// If a request for allocation is made when there are no more dynamic pins the
/// routine will an invalid PinM (will fail the ValidPin() method on the PinM) which
/// can be considered a fault condition. If the caller wants to fault that is their option.

UTL::PinM UTL_AllocateDynamicPin(const std::string pin_name, const std::vector<int> &resources);

// ***************************************************************************** 
// The UTL_DeallocDynamicPin function will deallocate a previously allocated
// dynamic pin so it can be used for something else. The function will return
// true if the specified pin was a valid dynamic pin.

/// @par
/// The UTL_DeallocDynamicPin function will deallocate a previously allocated
/// dynamic pin so it can be used for something else. The function will return
/// true if the specified pin was a valid dynamic pin.

bool  UTL_DeallocDynamicPin(const UTL::PinM &pin);

// ***************************************************************************** 
// The UTL_IsDynamicPin function will return true if the specified pin is a
// dynamic pin.

/// @par
/// The UTL_IsDynamicPin function will return true if the specified pin is a
/// dynamic pin.

bool UTL_IsDynamicPin(const UTL::PinM &pin);

// ***************************************************************************** 
// The UTL_UpdateDynamicPin function will update the resource assignments of the
// specified PinM. It will act the same as the UTL_AllocateDynamicPin function
// related to the handling of the resources.

/// @par
/// The UTL_UpdateDynamicPin function will update the resource assignments of the
/// specified PinM. It will act the same as the UTL_AllocateDynamicPin function
/// related to the handling of the resources.

bool UTL_UpdateDynamicPin(const UTL::PinM &pin, const std::vector<int> &resources);

// ***************************************************************************** 
// UTL_UpdatePinMap() will substitute a specified board channel number with
// another specified board channel number througout the PinM / PinML data
// structures. It will also cause the signal map to be reloaded. This service
// is only available during the PinType object interpretation phase and is
// intended to support Supply Ganging. It will return true if called at the
// correct time with valid information.

/// @par
/// UTL_UpdatePinMap() will substitute a specified board channel number with
/// another specified board channel number througout the PinM / PinML data
/// structures. It will also cause the signal map to be reloaded. This service
/// is only available during the PinType object interpretation phase and is
/// intended to support Supply Ganging. It will return true if called at the
/// correct time with valid information.

bool UTL_UpdatePinMap(int slot, int from_chan, int to_chan);

// ***************************************************************************** 
// The UTL_CountBits function is a fast algorithm for counting the number of
// bits set in an integer variable.

/// @par
/// The UTL_CountBits function is a fast algorithm for counting the number of
/// bits set in an integer variable.

int UTL_CountBits(int word);

/// @par
/// The UTL_CountBits function is a fast algorithm for counting the number of
/// bits set in a 64 bit integer variable.
int UTL_CountBits(int64_t word);

// ***************************************************************************** 
/// @brief %Object returned by utl_IPinMLIter representing a resource.
/// @par
/// Everything the driver writer should need to know about an instance a Site of a PinM:
///
///- Resource number - Allocated via UTL_RESOURCE_DESCRIPTOR (unique arbitrary number)
///- Resource instance - Starts at zero or one depending on UTL_RESOURCE_DESCRIPTOR settings
///- Resource Name - Name of the resource.
///- Pin Name - Name of the parent PinM.
///- Index in PinML
///- Site number - SITE_1 to SITE_1024
///- Hardware type - Allocated by driver upon startup
///- Board slot number - Provided by GetSlotAndChannel callback
///- Board channel number - Provided by GetSlotAndChannel callback
///- Pin handle (AKA pgid) - Unique arbitray number representing parent PinM
///- PinType ID - Identifier used to create associated UTLPinType class.
class utl_PinSRec {
    public:
	// Construction / destruction / non-const methods moved to .cpp
	utl_PinSRec();
	utl_PinSRec(const utl_PinSRec &ot, bool enable = true);
	~utl_PinSRec();

	static const utl_PinSRec &NullPinSRec();

	utl_PinSRec &operator = (const utl_PinSRec &ot);

        bool operator == (const utl_PinSRec &ot) const
        {
                                        // HWType, Instance, Slot, and Channel are derived from Res
            return ((Res == ot.Res) && (Site == ot.Site) && (Index == ot.Index) && (Pgid == ot.Pgid)) ? true : false;
        }
        bool operator != (const utl_PinSRec &ot) const
        {
            return (*this == ot) ? false : true;
        }
/// @par
/// The Valid method will return true if the assigned resource is valid (a value greater than or equal
/// to zero). Use this method to determine if the utl_PinSRec is valid to use.
        bool Valid() const
        {
            return (Res >= 0) ? true : false;
        }
/// @par
/// The Reset method will reset the utl_PinSRec to it's initial state.
        void Reset();
/// @par
/// This version of the Set method is used to copy a resource and set it's pin index setting.
        void Set(const utl_PinSRec &ot, int index);
/// @par
/// This version of the Set method is used create a utl_PinSRec based on the user variables.
/// The method will interface with the system software and driver callbacks to determine the
/// other parameters.
        void Set(int res, int index, int pgid, UTL::SITE site);
        bool CheckForErrors(const char *name) const;
        void SetInvalid();
		void SetAsSkip();
/// @par
/// The SetPathResistance method is used to add the path resistance.
        void SetPathResistance(double resistance) { PathResistance += resistance; }
                                                // Access methods
/// @par
/// The GetResource method will returned the assigned resource number. The resource is assigned
/// upon initialization of the driver and it's value has no direct meaning except that it is
/// unique within all other resources.
        int GetResource() const         { return Res; }
/// @par
/// The GetInstance method will return the instance of the resource within it's set of possible
/// resource numbers. This number usually starts at one but can start at zero depending upon
/// the way the UTL_RESOURCE_DESCRIPTOR was configurure upon driver initialization.
        int GetInstance() const         { return Instance; }
/// @par
/// The GetHardwareType method will return the primary hardware type number assigned to the
/// resource.
        int GetHardwareType() const     { return HWType; }
/// @par
/// @par
/// The GetBoardSlot method will return the board slot number as defined by the driver
/// GetSlotAndChannel callback.
        int GetBoardSlot() const        { return Slot; }
/// @par
/// The GetBoardChannel method will return the board channel number as defined by the
/// driver GetSlotAndChannel callback.
        int GetBoardChannel() const     { return Channel; }
/// @par
/// The GetPgid method will return a unique identifier representing the parent PinM. 
/// The PinSupport software generates a unique number that is oriented towards zero
/// so the drivers can build fast lookups using the number as the index.
        int GetPgid() const             { return Pgid; }
/// @par
/// The GetPinIndex method return the pin index of the parent PinM within the PinML
/// or it will return zero if not iterating a utl_IPinML.
        int GetPinIndex() const         { return Index; }
/// @par
/// The GetPinTypeID method will return a number representing the PinType object. The
/// returned ID can be used to construct a UTLPinType object that will give access to
/// all the PinType information for the PinM.
		unsigned int GetPinTypeID() const { return PTID; }
/// @par
/// The GetSite method will return the site number representing the utl_PinSRec within
/// the parent PinM.
		UTL::SITE GetSite() const
        { 
            return (Site == UTL::ACTIVE_SITES) ? UTL_SiteInfo::GetFirstActiveSite() : Site;
        }
/// @par
/// The GetPinName method will return a string object containing the name of the parent
/// PinM.
		UTL::StringS GetPinName() const;
/// The GetResourceName method will return a string object containing the name of the
/// resource assigned to this utl_PinSRec.
		UTL::StringS GetResourceName() const;
/// @par
/// The GetPathResistance method will return the path resistance value.
        double GetPathResistance() const { return PathResistance; }

		const LTXC::Core::ResourceItem &GetTesterBusResourceItem() const { 
			return *_tbusRsrcItem; // Get Instrument provided Core::ResourceItem.
		}

/// @par
/// Lookup a PinSRec matching the TesterBus::ResourceItem.  
///  If there is no match, the NullPinSRec reference will be returned.
		static const utl_PinSRec &Lookup(const LTXC::Core::ResourceItem&);

/// @cond DoNotProcess
///   Private interface for adapterboard processing in /vobs/objects/models/UTLCreateSignalResMap
		static void defineRsrcItemLookup(const LTXC::Core::ResourceItem&, const utl_PinSRec&);
/// @endcond

/// Lookup a TesterBus::ResourceItem based on a UTL resource number
/// If there is no match, the Null ResourceItem will be returned
        static const LTXC::Core::ResourceItem &LookupRsrcItemByUtlRsrcNum(int utlResourceNum);

		static const int MaxHWType;
		static const unsigned int MaxPinTypeID;
    private:
	// 32 bit group 1
	signed Res :            20;                     // resource identifier : up to 1M
	unsigned int PTID :	12;			// cached PinType ID
	// 32 bit group 2
	UTL::SITE Site :        12;                     // site if applicable : up to SITE_1024 with room for more
	signed Pgid :           18;                     // enVision pgid of pin if applicable (or -1 if not)
	// 32 bit group 3
	signed Instance :       18;                     // instance of resource : up to 32K
	unsigned Index :        14;                     // pin index into group (used by utl_IPinML) : up to 16383
	// 32 bit group 4
	signed Slot :           10;                     // board slot if applicable (or -1 if not) : up to 511
	signed Channel :        12;                     // board channel if applicable (or -1 if not) : up to 2047
	signed HWType :         10;                     // hardware type of resource : up to 511
	const LTXC::Core::ResourceItem *_tbusRsrcItem;  // Reference to Instrument ResourceItem for HW access.
        double PathResistance;
	
	friend class utl_PinRec;
	bool Substitute(int slot, int from_chan, int to_chan);
};

// ***************************************************************************** 
// utl_HWAttr class. Identifies a set of hardware types (ala ResourceManager).

/// @brief %Object representing a set of hardware types.
/// @par
/// The utl_HWAttr class provides set operations and functionality for storing a set of hardware type
/// identifiers. Upon initialization each physical driver registers a hardware name with the
/// UTL_RESOURCE_MANAGER and is given a hardware type identifier in return. The driver layer uses the
/// hardware type's association to a resource to determine which drivers get called. A single physical
/// driver can support multiple hardware types which are defined as an independently inventoried instrument.
class utl_HWAttr {
/// @cond DoNotProcess
	friend std::ostream &operator<<(std::ostream&, const utl_HWAttr&);
	enum { NUM_HWATTR_TYPES = 128, // this will have to grow over time, made a constant for performance reasons.
		   NUM_HWATTR_WORDS = (NUM_HWATTR_TYPES / (sizeof(int64_t) * 8)) };
/// @endcond
    public:
	    utl_HWAttr(int hw_type = -1);
        utl_HWAttr(const std::vector<int> &hw_types);
        utl_HWAttr(const utl_HWAttr&);
        ~utl_HWAttr();

		static int MaxType();
		static const utl_HWAttr &NullHWAttr();

		// Unary operators ** These return a copy.
        utl_HWAttr operator + (int hw_type)       const; // union
        utl_HWAttr operator + (const utl_HWAttr&) const;
        utl_HWAttr operator - (int hw_type)       const; // exclusion
        utl_HWAttr operator - (const utl_HWAttr&) const;
        utl_HWAttr operator * (int hw_type)       const; // intersection
        utl_HWAttr operator * (const utl_HWAttr&) const;
		// Logic operator versions.
        utl_HWAttr operator & (int hw_type)       const;
        utl_HWAttr operator & (const utl_HWAttr&) const;
        utl_HWAttr operator | (int hw_type)       const;
        utl_HWAttr operator | (const utl_HWAttr&) const;

		// Comparison operators (numeric value)
        bool operator == (const utl_HWAttr&) const;
        bool operator != (const utl_HWAttr&) const;
        bool operator <  (const utl_HWAttr&) const;
        bool operator <= (const utl_HWAttr&) const;
        bool operator >  (const utl_HWAttr&) const;
        bool operator >= (const utl_HWAttr&) const;

		//  hw_type comparason (numeric value) all make a temp copy for comparison.
        bool operator == (int hw_type) const;
        bool operator != (int hw_type) const;
        bool operator <  (int hw_type) const;
        bool operator <= (int hw_type) const;
        bool operator >  (int hw_type) const;
        bool operator >= (int hw_type) const;

		// Assignment operators
        utl_HWAttr &operator = (int hw_type);
        utl_HWAttr &operator = (const utl_HWAttr&);
        utl_HWAttr &operator += (int hw_type);        // union
        utl_HWAttr &operator += (const utl_HWAttr&);
        utl_HWAttr &operator -= (int hw_type);        // exclusion
        utl_HWAttr &operator -= (const utl_HWAttr&);
        utl_HWAttr &operator *= (int hw_type);        // intersection
        utl_HWAttr &operator *= (const utl_HWAttr&);
		// Logic operator versions.
        utl_HWAttr &operator &= (int hw_type);        // intersection
        utl_HWAttr &operator &= (const utl_HWAttr&);
        utl_HWAttr &operator |= (int hw_type);        // union
        utl_HWAttr &operator |= (const utl_HWAttr&);

                                        // Services
/// @par
/// The Contains method will return true if the specified hardare type is contained in the set.
        bool Contains(int hw_type) const // returns true if hw_type is used
        {
            if ((hw_type >= 0) && (hw_type < NUM_HWATTR_TYPES))
                return (Arr[hw_type >> 6] & ((int64_t)1 << (hw_type & 0x3F))) ? true : false;
            return false;
        }

/// @par
/// The Contains method will return true if the specified utl_HWAttr has an intersection of hardware type with this utl_HWAttr.
        bool Contains(const utl_HWAttr&) const; // returns true if any intersection of types
/// @par
/// The Add method will add the specified hardware type to the set. This is the same as the += operator.
        void Add(int hw_type);
/// @par
/// The Add method will remove the specified hardware type from the set. This is the same as the -= operator.
		void Remove(int hw_type);
/// @par
/// The DisableInvalidPins method will remove the NULL PinType (no connect) type from the set.
		void DisableInvalidPins();
/// @par
/// The DisableInvalidPins method will add the NULL PinType (no connect) type to the set.
		void EnableInvalidPins();
/// @par
/// The Checks if InvalidPins are selected.
		bool ContainsInvalidPins() const;
/// @par
/// Double check of InvalidPins are selected.
		bool IsInvalidPinSelected(int hw_type) const;

/// @par
/// Checks for no content.
		bool empty() const;
        int GetNumHWTypes() const; // returns number of set bits
        int StuffHWTypes(std::vector<int> &hw_types) const; // stuffs the passed in std::vector with hw types
        void Clear();
        void SetAll();

		static void initTesterBusLookupTable();
		const LTXC::Core::Resource &getTesterBusResource() const; // Resource of all selected HWTypes.

    private:
        int64_t Arr[NUM_HWATTR_WORDS];
};

/// @cond DoNotProcess
class utl_HWAttrArray {
    public:
	    utl_HWAttrArray(int size = 0);
        utl_HWAttrArray(int size, const utl_HWAttr &init);
        utl_HWAttrArray(const utl_HWAttrArray&);
        ~utl_HWAttrArray();

		// Special operators
        utl_HWAttr &operator [] (int);

        const utl_HWAttr &operator [] (int) const;

		// Comparison operators (standard STL std::vector)
        bool operator == (const utl_HWAttrArray&) const;
        bool operator != (const utl_HWAttrArray&) const;
        bool operator <  (const utl_HWAttrArray&) const;
		bool operator <= (const utl_HWAttrArray&) const;
		bool operator >  (const utl_HWAttrArray&) const;
        bool operator >= (const utl_HWAttrArray&) const;

		// Assignment operators
        utl_HWAttrArray &operator =  (int hw_type);
        utl_HWAttrArray &operator =  (const utl_HWAttrArray&);
        utl_HWAttrArray &operator += (int hw_type); // union on each element
        utl_HWAttrArray &operator -= (int hw_type); // exclusion on each element
        utl_HWAttrArray &operator *= (int hw_type); // intersection on each element
        utl_HWAttrArray &operator &= (int hw_type); // intersection on each element
        utl_HWAttrArray &operator |= (int hw_type); // union on each element
        utl_HWAttrArray &operator += (const utl_HWAttrArray&); // union, must be equal size
        utl_HWAttrArray &operator -= (const utl_HWAttrArray&); // exclusion, must be equal size
        utl_HWAttrArray &operator *= (const utl_HWAttrArray&); // intersection, must be equal size
        utl_HWAttrArray &operator &= (const utl_HWAttrArray&); // intersection, must be equal size
        utl_HWAttrArray &operator |= (const utl_HWAttrArray&); // union, must be equal size

        int GetSize() const;
        void Clear();
        void Resize(int size);
        void Resize(int size, const utl_HWAttr &init);
        
    private:
        std::vector<utl_HWAttr> Arr;
};
/// @endcond

// ***************************************************************************** 
// utl_IPinML - Internal PinML used by drivers. Full iteration support.

class utl_PinDriverCache;                       // forward reference
class utl_IPinMLIter;                           // forward reference

/// @brief %Internal PinML class - Extended Pin functionality
/// @par
/// The utl_IPinML class provides extended functionality for the PinML class (Unison Pin Group).
/// This object is provided to the driver developer instead of the parent PinML to provide a
/// set of services needed for multiple drivers to co-exist in the same system. Assuming a generic
/// driver such as a VI which supports a common VI syntax. Most instruments include some sort of
/// VI instrument on a per pin basis (I.E. VI, DIGITAL PPMU, etc.). Each unique instrument has it's
/// own driver to support the VI functionality of the instrument. The user will want to execute them
/// in a single VI statement. 
/// @par
/// An example would be a PinML created of eight PinM instances, three are VI instruments and five are
/// DIGITAL instruments. Assuming the eight pins span only two physical drivers and the VI pins are names
/// V1 - V3 and the DIGITAL pins are named D1 - D5. Also assuming two sites: 1 and 2.
/// @par
/// PinML = D1 + V1 + D2 + D3 + V2 + D4 + V3 + D5
/// @par
/// The UTL_PROPERTY_MANAGER interfaces with the internal Pin classes to figure out which drivers need 
/// and then dispatches the registered properties for each driver, passing in a utl_IPinML instead of the
/// PinML to assist in the programming. Say the statement is to make a current measurement, the result
/// variable will be defined as a FloatM1D with the size set to eight. The variable should be ordered
/// exactly the same as the PinML (I.E. the VI driver should fill out the second, fifth, and seventh
/// indexes into the FloatM1D variable and the DIGITAL driver should fill out the rest).
/// @par
/// Each driver will receive a unique utl_IPinML with the Filter set to the appropriate hardware type
/// for the instrument. The driver developer can then iterate the utl_IPinML using the utl_IPinMLIter
/// class which will return utl_PinSRec instances for each index and site of the PinML that belongs to 
/// the driver. The driver developer can also use a utl_IRWDataM1DIter class along with the utl_IPinMLIter
/// to write the variable.
/// @par Example
/// @code
/// void my_property::Write(const utl_IPinML &pins, const FloatM1D &value)
/// {
///     utl_IPinMLIter iter;
///     utl_IRFloatM1DIter diter(value, iter);
///     for (iter = pins.Begin(); !iter.End(); ++iter) {
///         int resource_instance = (*iter).GetInstance();
///         double val = *diter;
///     }
/// }
/// @endcode
class utl_IPinML {
	friend std::ostream &operator<<(std::ostream&, const utl_IPinML&);
    public:
    
	enum RedMode {
	    Keep,	///< Keep redundant resources in the PinML
	    Remove	///< Remove redundant resources in the PinML
	};
	utl_IPinML();
        utl_IPinML(const utl_IPinML&);
        ~utl_IPinML();
                                        // Administration
/// @par
/// Provides a const empty IPinML for any needed usage.
	static const utl_IPinML &NullIPinML();

/// @cond DoNotProcess
		//utl_PinDriverCache construction method.
        void SetInternal(utl_PinDriverCache&, const utl_HWAttr&);
/// @endcond

/// @par
/// This method is used to change the current hardware type filter assigned to the utl_IPinML.
/// This removes the prior TesterBus filter which is only valid to subsection the current HWType(s).
        void SetFilter(const utl_HWAttr &filter);
/// @par
/// This method is used to remove any PinM assigned to a NULL PinType (no connect). The
/// NULL PinType pins are automatically removed when the utl_IPinML is passed to the
/// property but not when the utl_IPinML is fetched from UTL_GetInternalPinML.
/// This removes the prior TesterBus filter which is only valid to subsection the current HWType(s).
	void DisableInvalidPins();
/// @par
/// This method is used to enable any PinM assigned to a NULL PinType (no connect).
/// This removes the prior TesterBus filter which has no invalid pin support anyway.
	void EnableInvalidPins();
                                        // Comparison operators
        bool operator == (const utl_IPinML &ot) const;
        bool operator != (const utl_IPinML &ot) const;
	bool operator < (const utl_IPinML &ot) const;
	bool operator <= (const utl_IPinML &ot) const;
	bool operator > (const utl_IPinML &ot) const;
	bool operator >= (const utl_IPinML &ot) const;
/// @par
/// This will return true of this utl_IPinML contains any of the pins that are in the specified utl_IPinML.
        bool HasIntersection (const utl_IPinML &ot) const;
                                        // Assignment operators
        utl_IPinML &operator = (const utl_IPinML &ot);

/// @par
/// This will return true if the utl_IPinML was derived from a valid PinML (not UTL_VOID).
	bool Valid() const;
                                        // Services
/// @cond DoNotProcess
        const utl_PinDriverCache *GetCache() const;
/// @endcond

/// @par
/// The GetPgid method will return a number representing the PinML. The pgid numbers are
/// handles that are unique per PinML and have integer values starting at the value returned
/// from UTL_GetPinMLPgidOffset and ascending upward.
/// The pgid is supplied to support storing data by offset that represents the group.
	int GetPgid() const;					// return Pgid associated with this group
                                                                // will return unfiltered record at the specified
                                                                // site and index.
/// @par
/// The GetPinRec method is provided for iteration of the utl_IPinML using a site iterator and for loop. This
/// is provided so a driver can operate on Loaded Sites because the utl_IPinMLIter class iterates on Active
/// Sites only. The index must be greater than or equal to zero and less than the value returned from the
/// GetNumPins method. The site must be one of the sites in the LoadedSites object (see UTL_SiteInfo). The
/// utl_IPinMLIter class should be used for Active Sites for performance reasons.
        const utl_PinSRec GetPinRec(UTL::SITE site, int index) const;
                                                                // This matches the iterator version. The returned
                                                                // utl_PinSRec's Resource will be -1 if it does
                                                                // not match this utl_IPinML.
/// @par
/// The GetFilterPinRec method provides the same functionality as the GetPinRec except that the returned
/// utl_PinSRec for resources that are not part of the Filter hardware types will not be valid.
        const utl_PinSRec GetFilteredPinRec(UTL::SITE site, int index) const;
/// @par
/// The GetNumPins method will return the number pins in the parent PinML.
        int GetNumPins() const;                                 // Number of pins in the group
/// @par
/// The GetNumSites will return the number of sites in the test program (Loaded Sites).
	int GetNumSites() const;				// Number of sites in the data structure
/// @par
/// The GetNumSRecs will return the maximum number of SRecs to iterate.
	int GetNumSRecs() const;				// Maximum number of SRecs to iterate
/// @par
/// The GetHWTypes method returns the Filter hardware types.
        const utl_HWAttr GetHWTypes() const;                     // Get types of this IPinML (probably filtered)
/// @par
/// The GetAllTypes method returns the hardware types for the resources in all pins, all sites of the parent PinML.
        const utl_HWAttr GetAllTypes() const;                   // Superset of all HWTypes in group
                                                                // returns validation types of specified pin index
/// @cond DoNotProcess
        const utl_HWAttr GetValidationTypes(int pin_index) const;
/// @endcond
                                                                // Superset of all HWTypes on specified site
/// @par
/// This GetHWTypes returns all the hardware types for the specified site.
        const utl_HWAttr GetHWTypes(UTL::SITE site) const;
                                                                // Superset of all HWTypes on specified pin index
/// @par
/// This GetHWTypes returns all the hardware types for the specified pin index. This value must be greater than
/// or equal to zero and less than the value returned from the GetNumPins method.
        const utl_HWAttr GetHWTypes(int pin_index) const;
/// @par
/// The Begin method returns a utl_IPinMLIter represnting this utl_IPinML. This version is used to iterate
/// over all pins and the Active sites and return all resources that are contained in the Filter. 
/// @par
/// If the specified redundancy mode parameter is set to Remove, only one instance of a redundant resource will
/// be returned. Removing redundant resources is slower than keeping the resources overall so only use this
/// feature when you need it.
        utl_IPinMLIter Begin(RedMode mode = Keep) const;                     // Iterator over sites and pins
/// @par
/// The Begin method returns a utl_IPinMLIter represnting this utl_IPinML. This version is used to iterate
/// over specified site and return all resources that are contained in the Filter. If NO_SITES is entered
/// into the site field the iterator will return the first instance in each pin that is contained in the
/// filter hardware types.
/// @par
/// If the specified redundancy mode parameter is set to Remove, only one instance of a redundant resource will
/// be returned. Removing redundant resources is slower than keeping the resources overall so only use this
/// feature when you need it.
        utl_IPinMLIter Begin(UTL::SITE site, RedMode mode = Keep) const;     // Iterator over pins for specified site
/// @par
/// The Begin method returns a utl_IPinMLIter represnting this utl_IPinML. This version is used to iterate
/// over the specifed pin index and the Active sites and return all resources that are contained in the Filter. 
/// @par
/// If the specified redundancy mode parameter is set to Remove, only one instance of a redundant resource will
/// be returned. Removing redundant resources is slower than keeping the resources overall so only use this
/// feature when you need it.
        utl_IPinMLIter Begin(int pin_index, RedMode mode = Keep) const;      // Iterator over sites for specified pin index
/// @par
/// The RBegin method returns a utl_IPinMLIter represnting this utl_IPinML. This version is used to iterate
/// in reverse over all pins and the Active sites and return all resources that are contained in the Filter. 
/// @par
/// If the specified redundancy mode parameter is set to Remove, only one instance of a redundant resource will
/// be returned. Removing redundant resources is slower than keeping the resources overall so only use this
/// feature when you need it.
        utl_IPinMLIter RBegin(RedMode mode = Keep) const;                    // Reverse iterator over sites and pins
/// @par
/// The RBegin method returns a utl_IPinMLIter represnting this utl_IPinML. This version is used to iterate
/// in reverse over specified site and return all resources that are contained in the Filter. If NO_SITES is entered
/// into the site field the iterator will return the first instance in each pin that is contained in the
/// filter hardware types.
/// @par
/// If the specified redundancy mode parameter is set to Remove, only one instance of a redundant resource will
/// be returned. Removing redundant resources is slower than keeping the resources overall so only use this
/// feature when you need it.
        utl_IPinMLIter RBegin(UTL::SITE site, RedMode mode = Keep) const;    // Reverse iterator over pins for specified sites
/// @par
/// The RBegin method returns a utl_IPinMLIter represnting this utl_IPinML. This version is used to iterate
/// in reverse over the specifed pin index and the Active sites and return all resources that are contained in the Filter. 
/// @par
/// If the specified redundancy mode parameter is set to Remove, only one instance of a redundant resource will
/// be returned. Removing redundant resources is slower than keeping the resources overall so only use this
/// feature when you need it.
        utl_IPinMLIter RBegin(int pin_index, RedMode mode = Keep) const;     // Reverse iterator over sites for specified pin index
/// @par
/// Return the TesterBus ResourceId associated with this IPinML, which is the unfiltered list of PinSRec-TesterBusResourceItems.
/// This function is called in rare occasions only. Most of the time GetFilteredTesterBusResource() should be called instead.
	const LTXC::Core::ResourceId &GetInternalTesterBusResourceId() const;

/// @par
/// Return the current filtered Resource associated with this IPinML.
	const LTXC::Core::Resource &GetFilteredTesterBusResource() const;

/// @par
/// Set a localized rsrc filter for this IPinML, in addition to HWAttr filtering.
/// This disables InvalidPin support from the HWAttr Filter.
	void FilterToTesterBusRsrc(const LTXC::Core::Resource &filterRsrc);

/// @cond DoNotProcess
/// When static filtering changes, all IPinML's will be triggered to re-build 
///  removing any localized testerBus filter that has been applied.
	static void SetPinFilter(const utl_IPinML &pfilter);
	static void UnsetFilter(bool ClearAll = false);
	static void HasRsrcSharedPins(const LTXC::Core::ResourceId&);

/// Filtering order 
///   static: 1 = done above propertyDriver instrument layer. 
///   HWAttr: 2 = done above / in the propertyDriver layer, above the application of TesterBus Resource filter.
///   TesterBus Resource: 3 = done in the lower Driver level to subsection an instrument of a given type (HWAttr).
///    Levels 1/2/3 AND together to the selected subset for IPinML iteration and FilteredResource access.
///    Changes in level 1/2 (PinFilter/HWAttr) settings will wipe out the applied TesterBus Resource Filter.
/// @endcond

/// @par
/// Determine if the given PinSrec is active given the current filter conditions.
	bool IsActive(const utl_PinSRec&, bool applySite) const;

/// @par
/// Determine if there is a resource filter active.
	bool IsRsrcFiltered() const;

 private:
	utl_HWAttr Filter;
	utl_PinDriverCache *Cache;
	mutable LTXC::Core::Resource _activeRsrc;
	mutable unsigned int _bldCount; // Update value of the global (static) (SetPinFilter).
	mutable bool _tbRsrcFiltered;
	bool _isInternal;

	void _rebuildActiveResource(bool force) const;
};

// ***************************************************************************** 
// ***************************************************************************** 
// utl_IPinMLIter class - Iterator class for sequencing through all the
// active sites and pins of a utl_IPinML class. The order will be for each
// pin then each valid site (first site first pin, second site of first pin ...).
// Optionally this can be configured to sequence through a specified pin index or
// site number.

/// @brief %Iterator for the utl_IPinML class (Internal PinML)
/// @par
/// The utl_IPinMLIter class is used to sequencing through all the active sites and 
/// pins of a utl_IPinML class. The order will be for each pin then each valid site 
/// (first site first pin, second site of first pin ...).  Optionally this can be 
/// configured to sequence through a specified pin index or site number.
/// @par Example
/// @code
/// void my_property::Write(const utl_IPinML &pins, const FloatM1D &value)
/// {
///     utl_IPinMLIter iter;
///     utl_IRFloatM1DIter diter(value, iter);
///     for (iter = pins.Begin(); !iter.End(); ++iter) {
///         int resource_instance = (*iter).GetInstance();
///         double val = *diter;
///     }
/// }
/// @endcode

class utl_IPinMLIter {
    public:
        utl_IPinMLIter();
        utl_IPinMLIter(const utl_IPinMLIter &ot);
        ~utl_IPinMLIter();

        utl_IPinMLIter &operator = (const utl_IPinMLIter &ot);
        utl_IPinMLIter &operator ++ ();
        utl_IPinMLIter &operator -- ();

		//-------------------------------------------------------------
		// Post operations use pre-increment. TO BE ELIMINATED mis-use is rampant.
        utl_IPinMLIter &operator ++ (int) { ++(*this); return *this; }
        utl_IPinMLIter &operator -- (int) { --(*this); return *this; }

/// @par
/// The operator dref is used to access the current utl_PinSRec from the iterator. The precedence
/// of the operator can be lower than other operations so sometimes you may need to enclose the
/// the iterator and the asterisk in parenthesis to get your code to compile correctly.
        operator const utl_PinSRec *() const { return Ptr; }

/// @par
/// The operator dref is used to access the current utl_PinSRec from the iterator. The precedence
/// of the operator can be lower than other operations so sometimes you may need to enclose the
/// the iterator and the asterisk in parenthesis to get your code to compile correctly.
        const utl_PinSRec & operator *() const { return *Ptr; }
        const utl_PinSRec * operator->() const { return  Ptr; }

/// @par
/// The GetNumPins method returns the number of pins in the utl_IPinML that is being iterated.
        int GetNumPins() const;

/// @par
/// The End method returns true when the iterator hits one of the ends (beginning or end) of the resources
/// in the utl_IPinML.  It is not a std compatible operation as it is an "atEnd" query of the iterator state.
        bool End() const { return atEnd(); }
		bool atEnd() const;

    private:
        const utl_PinSRec *Ptr;
        const utl_PinSRec *Start;
        const utl_PinSRec *Last;

		enum iterMode { ITER_FULL    = 0,
						ITER_BYSITE  = 1,
						ITER_BYINDEX = 2,
						ITER_BYPIN   = 3 };

		const utl_IPinML *_parent;
		enum iterMode _iterType;
        int           _stepSize;
		LTXC::Cosmos::BitMask *_redundancyMask;

/// @par
/// If the specified redundancy mode parameter is set to Remove, only one instance of a redundant resource will
/// be returned. Removing redundant resources is slower than keeping the resources overall so only use this
/// feature when you need it.
		friend class utl_IPinML; // Friend to access construction method.
        utl_IPinMLIter(const utl_IPinML&, utl_IPinML::RedMode, enum iterMode, UTL::SITE, int, bool);
};

// ***************************************************************************** 
// utl_IRWDataSIter class - This class caches fast access pointers to the
// scalar values under the scalar SVs to give users of the utl_IPinML
// fast access to scalar variables that are arranged to match the pin and
// site indexing of the pin group. To facilitate usage of multiple data
// caches in a single pin iteration, this class is an external class that
// is then indexed with the utl_PinSRec class that is returned from the dref
// operator of the utl_IPinMLIter class. The main reason for this variation
// is to provide a compatible mechanism to the array versions

/// @brief %Read / Write data iterator for "S" variables
/// @par
/// The utl_IRWDataSIter template is used to iterate an "S" variable in conjunction
/// with a utl_IPinMLIter which iterates over a utl_IPinML (Internal PinML).
/// The defined configurations of the template are:
///- utl_IRWIntSIter used for IntS
///- utl_IRWEnumSIter used for EnumS
///- utl_IRWUnsignedSIter used for UnsignedS
///- utl_IRWFloatSIter used for FloatS
///- utl_IRWBoolSIter used for BoolS
/// @par
/// Iterating over an "S" variable is not very useful but was supplied for consitency.
template<UTL::SV_TYPE VT>
class utl_IRWDataSIter {
    private:
        // Config
        static const UTL::SV_CONFIG CFG = UTL::SV_SCALAR_S;
        // Typedefs
        typedef typename UTL::SVTraits::primitive<VT,CFG>::type ST;
        typedef typename UTL::SVTraits::sv<VT,CFG>::type        SV;
    public:
/// @cond DoNotProcess
        enum IterState {
            Empty,
            DataGood = 1,
            IterGood = 2,
            Ready = 3
        };
/// @endcond
        utl_IRWDataSIter() : State(Empty), Start(NULL), Stop(NULL), Iter(NULL)
        {
        }
        utl_IRWDataSIter(SV &data, const utl_IPinMLIter &iter) : State(Empty), Start(NULL), Stop(NULL), 
                                                                Iter(NULL)
        {
            Install(data);
            Install(iter);
        }
        utl_IRWDataSIter(const utl_IRWDataSIter &ot) : State(ot.State), Start(ot.Start), Stop(ot.Stop),
                                                                Iter(ot.Iter)
        {
        }
        ~utl_IRWDataSIter()
        {
            Iter = NULL;
        }

        utl_IRWDataSIter &operator = (const utl_IPinMLIter &iter)
        {
            Install(iter);
            return *this;
        }
        utl_IRWDataSIter &operator = (SV &data)
        {
            Install(data);
            return *this;
        }
        utl_IRWDataSIter &operator = (const utl_IRWDataSIter &ot)
        {
            Start = ot.Start;
            Stop = ot.Stop;
            State = ot.State;
            Iter = ot.Iter;
            return *this;
        }
        void Install(const utl_IPinMLIter &iter)
        {
            Iter = &iter;
            State |= IterGood;
        }
        bool Install(SV &data);
        const utl_IPinMLIter *GetIter() const
        {
            return Iter;
        }

/// @par
/// The operator dref is used to access the current data from the iterator. The precedence
/// of the operator can be lower than other operations so sometimes you may need to enclose the
/// the iterator and the asterisk in parenthesis to get your code to compile correctly.
        operator ST *()
        {
           if (State >= Ready)
                return Start;
           UTL_ReportCriticalError("Attempt to use iterator before proper initialization");
           static ST retVal = ST();
           retVal = ST();
           return &retVal;
        }
    private:
        int State;                              // is data installed and if so, is it const
        ST *Start;                              // virtual pointers to data start
        ST *Stop;                               // virtual pointers to data end
        const utl_IPinMLIter *Iter;             // pointer to active iterator
};

/// @cond DoNotProcess
typedef utl_IRWDataSIter<UTL::SV_INT> utl_IRWIntSIter;
typedef utl_IRWDataSIter<UTL::SV_ENUM> utl_IRWEnumSIter;
typedef utl_IRWDataSIter<UTL::SV_UINT> utl_IRWUnsignedSIter;
typedef utl_IRWDataSIter<UTL::SV_FLOAT> utl_IRWFloatSIter;
typedef utl_IRWDataSIter<UTL::SV_BOOL> utl_IRWBoolSIter;
/// @endcond

// ***************************************************************************** 

/// @brief %Read only (const) data iterator for "S" variables
/// @par
/// The utl_IRDataSIter template is used to iterate an "S" variable in conjunction
/// with a utl_IPinMLIter which iterates over a utl_IPinML (Internal PinML).
/// The defined configurations of the template are:
///- utl_IRIntSIter used for const IntS
///- utl_IREnumSIter used for const EnumS
///- utl_IRUnsignedSIter used for const UnsignedS
///- utl_IRFloatSIter used for const FloatS
///- utl_IRBoolSIter used for const BoolS
/// @par
/// Iterating over an "S" variable is not very useful but was supplied for consitency.
template<UTL::SV_TYPE VT>
class utl_IRDataSIter {
    private:
        // Config
        static const UTL::SV_CONFIG CFG = UTL::SV_SCALAR_S;
        // Typedefs
        typedef typename UTL::SVTraits::primitive<VT,CFG>::type ST;
        typedef typename UTL::SVTraits::sv<VT,CFG>::type        SV;
    public:
/// @cond DoNotProcess
        enum IterState {
            Empty,
            DataGood = 1,
            IterGood = 2,
            Armed = 3,
            Ready = 3
        };
/// @endcond
        utl_IRDataSIter() : State(Empty), Start(NULL), Stop(NULL), Iter(NULL)
        {
        }
        utl_IRDataSIter(SV &data, const utl_IPinMLIter &iter) : State(Empty), Start(NULL), Stop(NULL), 
                                                                Iter(NULL)
        {
            Install(data);
            Install(iter);
        }
        utl_IRDataSIter(const SV &data, const utl_IPinMLIter &iter) : State(Empty), Start(NULL), Stop(NULL), 
                                                                Iter(NULL)
        {
            Install(data);
            Install(iter);
        }
        utl_IRDataSIter(const utl_IRDataSIter &ot) : State(ot.State), Start(ot.Start), Stop(ot.Stop),
                                                                Iter(ot.Iter)
        {
        }
        ~utl_IRDataSIter()
        {
            Iter = NULL;
        }

        utl_IRDataSIter &operator = (const utl_IPinMLIter &iter)
        {
            Install(iter);
            return *this;
        }
        utl_IRDataSIter &operator = (const SV &data)
        {
            Install(data);
            return *this;
        }
        utl_IRDataSIter &operator = (SV &data)
        {
            Install(data);
            return *this;
        }
        utl_IRDataSIter &operator = (const utl_IRDataSIter &ot)
        {
            Start = ot.Start;
            Stop = ot.Stop;
            State = ot.State;
            Iter = ot.Iter;
            return *this;
        }
        void Install(const utl_IPinMLIter &iter)
        {
            Iter = &iter;
            State |= IterGood;
        }
        bool Install(const SV &data);
        const utl_IPinMLIter *GetIter() const
        {
            return Iter;
        }

/// @par
/// The operator dref is used to access the current data from the iterator. The precedence
/// of the operator can be lower than other operations so sometimes you may need to enclose the
/// the iterator and the asterisk in parenthesis to get your code to compile correctly.
        operator const ST *() const
        {
           if (State >= Ready)
                return Start;
           UTL_ReportCriticalError("Attempt to use iterator before proper initialization");
           static const ST retVal = ST();
           return &retVal;
        }
    private:
        int State;                              // is data installed and if so, is it const
        const ST *Start;                        // virtual pointers to data start
        const ST *Stop;                         // virtual pointers to data end
        const utl_IPinMLIter *Iter;      // pointer to active iterator
};

/// @cond DoNotProcess
typedef utl_IRDataSIter<UTL::SV_INT> utl_IRIntSIter;
typedef utl_IRDataSIter<UTL::SV_ENUM> utl_IREnumSIter;
typedef utl_IRDataSIter<UTL::SV_UINT> utl_IRUnsignedSIter;
typedef utl_IRDataSIter<UTL::SV_FLOAT> utl_IRFloatSIter;
typedef utl_IRDataSIter<UTL::SV_BOOL> utl_IRBoolSIter;
/// @endcond

// ***************************************************************************** 
// utl_IRWDataMIter class - This class caches fast access pointers to the
// scalar values under the scalar SVs to give users of the utl_IPinML
// fast access to scalar variables that are arranged to match the pin and
// site indexing of the pin group. To facilitate usage of multiple data
// caches in a single pin iteration, this class is an external class that
// is then indexed with the utl_PinSRec class that is returned from the dref
// operator of the utl_IPinMLIter class. The main reason for this variation
// is to provide a compatible mechanism to the array versions

/// @brief %Read / Write data iterator for "M" variables
/// @par
/// The utl_IRWDataMIter template is used to iterate an "M" variable in conjunction
/// with a utl_IPinMLIter which iterates over a utl_IPinML (Internal PinML).
/// The defined configurations of the template are:
///- utl_IRWIntMIter used for IntM
///- utl_IRWEnumMIter used for EnumM
///- utl_IRWUnsignedMIter used for UnsignedM
///- utl_IRWFloatMIter used for FloatM
///- utl_IRWBoolMIter used for BoolM
template<UTL::SV_TYPE VT>
class utl_IRWDataMIter {
    private:
        // Config
        static const UTL::SV_CONFIG CFG  = UTL::SV_SCALAR_M;
        static const UTL::SV_CONFIG SCFG = UTL::SV_SCALAR_S;
        // Typedefs
        typedef typename UTL::SVTraits::primitive<VT,CFG>::type ST;
        typedef typename UTL::SVTraits::sv<VT,CFG>::type        SV;
        typedef typename UTL::SVTraits::sv<VT,SCFG>::type       SITE_EXT;
    public:
/// @cond DoNotProcess
        enum IterState {
            Empty,
            DataGood = 1,
            IterGood = 2,
            Ready = 3
        };
/// @endcond
        utl_IRWDataMIter() : State(Empty), Len(0), Start(NULL), Iter(NULL)
        {
        }
        utl_IRWDataMIter(SV &data, const utl_IPinMLIter &iter) : State(Empty), Len(0), Start(NULL), Iter(NULL)
        {
            Install(data);
            Install(iter);
        }
        utl_IRWDataMIter(const utl_IRWDataMIter &ot) : State(ot.State), Len(ot.Len), Start(NULL), Iter(ot.Iter)
        {
            if (Len > 0) {
                Start = new ST *[Len];
                memcpy(Start, ot.Start, Len * sizeof(ST *));
            }
        }
        ~utl_IRWDataMIter()
        {
            if (Start != NULL)
                delete[] Start;
        }

        utl_IRWDataMIter &operator = (const utl_IPinMLIter &iter)
        {
            Install(iter);
            return *this;
        }
        utl_IRWDataMIter &operator = (SV &data)
        {
            Install(data);
            return *this;
        }
        utl_IRWDataMIter &operator = (const utl_IRWDataMIter &ot)
        {
            if (Len != ot.Len) {
                Zap();
                Len = ot.Len;
                if (ot.Len > 0)
                    Start = new ST *[Len];
            }
            if (Len > 0)
                memcpy(Start, ot.Start, Len * sizeof(ST *));
            State = ot.State;
            Iter = ot.Iter;
            return *this;
        }

        void Install(const utl_IPinMLIter &iter)
        {
            Iter = &iter;
            State |= IterGood;
        }
        bool Install(SV &data);
        const utl_IPinMLIter *GetIter() const
        {
            return Iter;
        }

/// @par
/// The Zap method will put the iterator back to it's initial settings.
        void Zap()
        {
            if (Start != NULL) {
                delete[] Start;
                Start = NULL;
            }
            Len = 0;
            State = Empty;
            Iter = NULL;
        }

/// @par
/// The operator dref is used to access the current data from the iterator. The precedence
/// of the operator can be lower than other operations so sometimes you may need to enclose the
/// the iterator and the asterisk in parenthesis to get your code to compile correctly.
        operator ST *()
        {
            if (State >= Ready)
                return Start[(**Iter).GetSite()];
            UTL_ReportCriticalError("Attempt to use iterator before proper initialization");
           static ST retVal = ST();
           retVal = ST();
           return &retVal;
        }
/// @par
/// The operator dref is used to access the current data from the iterator. The precedence
/// of the operator can be lower than other operations so sometimes you may need to enclose the
/// the iterator and the asterisk in parenthesis to get your code to compile correctly.
        operator const ST *() const
        {
            if (State >= Ready)
                return Start[(**Iter).GetSite()];
            UTL_ReportCriticalError("Attempt to use iterator before proper initialization");
           static const ST retVal = ST();
           return &retVal;
        }

    private:
        int State;                              // is data installed and if so, is it const
        int Len;                                // number of sites supported
        ST **Start;                             // virtual pointers to data start
        const utl_IPinMLIter *Iter;             // pointer to active iterator
};

/// @cond DoNotProcess
typedef utl_IRWDataMIter<UTL::SV_INT> utl_IRWIntMIter;
typedef utl_IRWDataMIter<UTL::SV_ENUM> utl_IRWEnumMIter;
typedef utl_IRWDataMIter<UTL::SV_UINT> utl_IRWUnsignedMIter;
typedef utl_IRWDataMIter<UTL::SV_FLOAT> utl_IRWFloatMIter;
typedef utl_IRWDataMIter<UTL::SV_BOOL> utl_IRWBoolMIter;
/// @endcond

// ***************************************************************************** 

/// @brief %Read only data iterator for "M" variables
/// @par
/// The utl_IRDataMIter template is used to iterate an "M" variable in conjunction
/// with a utl_IPinMLIter which iterates over a utl_IPinML (Internal PinML).
/// The defined configurations of the template are:
///- utl_IRIntMIter used for const IntM
///- utl_IREnumMIter used for const EnumM
///- utl_IRUnsignedMIter used for const UnsignedM
///- utl_IRFloatMIter used for const FloatM
///- utl_IRBoolMIter used for const BoolM
template<UTL::SV_TYPE VT>
class utl_IRDataMIter {
    private:
        // Config
        static const UTL::SV_CONFIG CFG  = UTL::SV_SCALAR_M;
        static const UTL::SV_CONFIG SCFG = UTL::SV_SCALAR_S;
        // Typedefs
        typedef typename UTL::SVTraits::primitive<VT,CFG>::type ST;
        typedef typename UTL::SVTraits::sv<VT,CFG>::type        SV;
        typedef typename UTL::SVTraits::sv<VT,SCFG>::type       SITE_EXT;
    public:
/// @cond DoNotProcess
        enum IterState {
            Empty,
            DataGood = 1,
            IterGood = 2,
            Ready = 3
        };
/// @endcond
        utl_IRDataMIter() : State(Empty), Len(0), Start(NULL), Iter(NULL)
        {
        }
        utl_IRDataMIter(const SV &data, const utl_IPinMLIter &iter) : State(Empty), Len(0), Start(NULL), Iter(NULL)
        {
            Install(data);
            Install(iter);
        }
        utl_IRDataMIter(const utl_IRDataMIter &ot) : State(ot.State), Len(ot.Len), Start(NULL), Iter(ot.Iter)
        {
            if (Len > 0) {
                Start = new const ST *[Len];
                memcpy(Start, ot.Start, Len * sizeof(ST *));
            }
        }
        ~utl_IRDataMIter()
        {
            if (Start != NULL)
                delete[] Start;
        }

        utl_IRDataMIter &operator = (const utl_IPinMLIter &iter)
        {
            Install(iter);
            return *this;
        }
        utl_IRDataMIter &operator = (const SV &data)
        {
            Install(data);
            return *this;
        }
        utl_IRDataMIter &operator = (SV &data)
        {
            Install(data);
            return *this;
        }
        utl_IRDataMIter &operator = (const utl_IRDataMIter &ot)
        {
            if (Len != ot.Len) {
                Zap();
                Len = ot.Len;
                if (ot.Len > 0)
                    Start = new ST *[Len];
            }
            if (Len > 0)
                memcpy(Start, ot.Start, Len * sizeof(ST *));
            State = ot.State;
            Iter = ot.Iter;
            return *this;
        }

        void Install(const utl_IPinMLIter &iter)
        {
            Iter = &iter;
            State |= IterGood;
        }
        bool Install(const SV &data);
        const utl_IPinMLIter *GetIter() const
        {
            return Iter;
        }

/// @par
/// The Zap method will put the iterator back to it's initial settings.
        void Zap()
        {
            if (Start != NULL) {
                delete[] Start;
                Start = NULL;
            }
            Len = 0;
            State = Empty;
            Iter = NULL;
        }

/// @par
/// The operator dref is used to access the current data from the iterator. The precedence
/// of the operator can be lower than other operations so sometimes you may need to enclose the
/// the iterator and the asterisk in parenthesis to get your code to compile correctly.
        operator const ST *() const
        {
            if (State >= Ready)
                return Start[(**Iter).GetSite()];
            UTL_ReportCriticalError("Attempt to use iterator before proper initialization");
           static const ST retVal = ST();
           return &retVal;
        }

    private:
        int State;                              // is data installed and if so, is it const
        int Len;                                // number of sites supported
        const ST **Start;                       // virtual pointers to data start
        const utl_IPinMLIter *Iter;             // pointer to active iterator
};

/// @cond DoNotProcess
typedef utl_IRDataMIter<UTL::SV_INT> utl_IRIntMIter;
typedef utl_IRDataMIter<UTL::SV_ENUM> utl_IREnumMIter;
typedef utl_IRDataMIter<UTL::SV_UINT> utl_IRUnsignedMIter;
typedef utl_IRDataMIter<UTL::SV_FLOAT> utl_IRFloatMIter;
typedef utl_IRDataMIter<UTL::SV_BOOL> utl_IRBoolMIter;
/// @endcond

// ***************************************************************************** 
// utl_IRWDataS1DIter class - This class caches fast access pointers to the
// arrays scalar values under the 1D arrays to give users of the utl_IPinML
// fast access to scalar variables that are arranged to match the pin and
// site indexing of the pin group. To facilitate usage of multiple data
// caches in a single pin iteration, this class is an external class that
// is then indexed with the utl_PinSRec class that is returned from the dref
// operator of the utl_IPinMLIter class.

/// @brief %Read / Write data iterator for "S1D" variables
/// @par
/// The utl_IRWDataS1DIter template is used to iterate an "S1D" variable in conjunction
/// with a utl_IPinMLIter which iterates over a utl_IPinML (Internal PinML).
/// The defined configurations of the template are:
///- utl_IRWIntS1DIter used for IntS1D
///- utl_IRWEnumS1DIter used for EnumS1D
///- utl_IRWUnsignedS1DIter used for UnsignedS1D
///- utl_IRWFloatS1DIter used for FloatS1D
///- utl_IRWBoolS1DIter used for BoolS1D
template<UTL::SV_TYPE VT>
class utl_IRWDataS1DIter {
    private:
        // Config
        static const UTL::SV_CONFIG CFG = UTL::SV_ARRAY_S1D;
        // Typedefs
        typedef typename UTL::SVTraits::primitive<VT,CFG>::type ST;
        typedef typename UTL::SVTraits::sv<VT,CFG>::type        SV;
    public:
/// @cond DoNotProcess
        enum IterState {
            Empty,
            DataGood = 1,
            IterGood = 2,
            Armed = 3,
            ReadyFlag = 4,
            DataReady = 5,
            IterReady = 6,
            Ready = 7
        };
/// @endcond
        utl_IRWDataS1DIter() : State(Empty), Start(NULL), Stop(NULL), NumPins(0), Iter(NULL)
        {
        }
        utl_IRWDataS1DIter(SV &data, const utl_IPinMLIter &iter) : State(Empty), Start(NULL), Stop(NULL), 
                                                        NumPins(0), Iter(NULL)
        {
            Install(data);
            Install(iter);
        }
        utl_IRWDataS1DIter(const utl_IRWDataS1DIter &ot) : State(ot.State), Start(ot.Start), Stop(ot.Stop), 
                                                        NumPins(ot.NumPins), Iter(ot.Iter)
        {
        }
        ~utl_IRWDataS1DIter()
        {
        }

        utl_IRWDataS1DIter &operator = (const utl_IPinMLIter &iter)
        {
            Install(iter);
            return *this;
        }
        utl_IRWDataS1DIter &operator = (SV &data)
        {
            Install(data);
            return *this;
        }
        utl_IRWDataS1DIter &operator = (const utl_IRWDataS1DIter &ot)
        {
            Start = ot.Start;
            Stop = ot.Stop;
            State = ot.State;
            NumPins = ot.NumPins;
            Iter = ot.Iter;
            return *this;
        }

        void Install(const utl_IPinMLIter &iter)
        {
            Iter = &iter;
            State = ((State | IterGood) & ~ReadyFlag);
        }
        bool Install(SV &data);
        const utl_IPinMLIter *GetIter() const
        {
            return Iter;
        }

/// @par
/// The operator dref is used to access the current data from the iterator. The precedence
/// of the operator can be lower than other operations so sometimes you may need to enclose the
/// the iterator and the asterisk in parenthesis to get your code to compile correctly.
        operator ST *()
        {
           if (State >= Ready) {
                int ind = (**Iter).GetPinIndex();
                if ((ind >= 0) && (ind < NumPins))
                    return &Start[ind];
           }
           if ((State & (IterGood | DataGood)) == (IterGood | DataGood)) {
                if (Iter -> GetNumPins() <= NumPins) {
                    State = Ready;
                    int ind = (**Iter).GetPinIndex();
                    if ((ind >= 0) && (ind < NumPins))
                        return &Start[ind];
                }
                else
                    UTL_ReportCriticalError("Stale data iterator used");
           }
           UTL_ReportCriticalError("Attempt to use iterator before proper initialization");
           static ST retVal = ST();
           retVal = ST();
           return &retVal;
        }
        operator const ST *() const
        {
           if (State >= Ready) {
                int ind = (**Iter).GetPinIndex();
                if ((ind >= 0) && (ind < NumPins))
                    return &Start[ind];
           }
           if ((State & (IterGood | DataGood)) == (IterGood | DataGood)) {
                if (Iter -> GetNumPins() <= NumPins) {
                    ((utl_IRWDataS1DIter *)this) -> State = Ready;
                    int ind = (**Iter).GetPinIndex();
                    if ((ind >= 0) && (ind < NumPins))
                        return &Start[ind];
                }
                else
                    UTL_ReportCriticalError("Stale data iterator used");
           }
           UTL_ReportCriticalError("Attempt to use iterator before proper initialization");
           static const ST retVal = ST();
           return &retVal;
        }
    private:
        int State;                              // is data installed and if so, is it const
        ST *Start;                              // virtual pointers to data start
        ST *Stop;                               // virtual pointers to data end
        int NumPins;                            // number of pins supported
        const utl_IPinMLIter *Iter;             // pointer to active iterator
};

/// @cond DoNotProcess
typedef utl_IRWDataS1DIter<UTL::SV_INT> utl_IRWIntS1DIter;
typedef utl_IRWDataS1DIter<UTL::SV_ENUM> utl_IRWEnumS1DIter;
typedef utl_IRWDataS1DIter<UTL::SV_UINT> utl_IRWUnsignedS1DIter;
typedef utl_IRWDataS1DIter<UTL::SV_FLOAT> utl_IRWFloatS1DIter;
typedef utl_IRWDataS1DIter<UTL::SV_BOOL> utl_IRWBoolS1DIter;
/// @endcond

// ***************************************************************************** 

/// @brief %Read only (const) data iterator for "S1D" variables
/// @par
/// The utl_IRDataS1DIter template is used to iterate an "S1D" variable in conjunction
/// with a utl_IPinMLIter which iterates over a utl_IPinML (Internal PinML).
/// The defined configurations of the template are:
///- utl_IRIntS1DIter used for const IntS1D
///- utl_IREnumS1DIter used for const EnumS1D
///- utl_IRUnsignedS1DIter used for const UnsignedS1D
///- utl_IRFloatS1DIter used for const FloatS1D
///- utl_IRBoolS1DIter used for const BoolS1D
template<UTL::SV_TYPE VT>
class utl_IRDataS1DIter {
    private:
        // Config
        static const UTL::SV_CONFIG CFG = UTL::SV_ARRAY_S1D;
        // Typedefs
        typedef typename UTL::SVTraits::primitive<VT,CFG>::type ST;
        typedef typename UTL::SVTraits::sv<VT,CFG>::type        SV;
    public:
/// @cond DoNotProcess
        enum IterState {
            Empty,
            DataGood = 1,
            IterGood = 2,
            Armed = 3,
            ReadyFlag = 4,
            DataReady = 5,
            IterReady = 6,
            Ready = 7
        };
/// @endcond
        utl_IRDataS1DIter() : State(Empty), Start(NULL), Stop(NULL), NumPins(0), Iter(NULL)
        {
        }
        utl_IRDataS1DIter(SV &data, const utl_IPinMLIter &iter) : State(Empty), Start(NULL), Stop(NULL), 
                                                        NumPins(0), Iter(NULL)
        {
            Install(data);
            Install(iter);
        }
        utl_IRDataS1DIter(const SV &data, const utl_IPinMLIter &iter) : State(Empty), Start(NULL), Stop(NULL), 
                                                        NumPins(0), Iter(NULL)
        {
            Install(data);
            Install(iter);
        }
        utl_IRDataS1DIter(const utl_IRDataS1DIter &ot) : State(ot.State), Start(ot.Start), Stop(ot.Stop), 
                                                        NumPins(ot.NumPins), Iter(ot.Iter)
        {
        }
        ~utl_IRDataS1DIter()
        {
        }

        utl_IRDataS1DIter &operator = (const utl_IPinMLIter &iter)
        {
            Install(iter);
            return *this;
        }
        utl_IRDataS1DIter &operator = (const SV &data)
        {
            Install(data);
            return *this;
        }
        utl_IRDataS1DIter &operator = (SV &data)
        {
            Install(data);
            return *this;
        }
        utl_IRDataS1DIter &operator = (const utl_IRDataS1DIter &ot)
        {
            Start = ot.Start;
            Stop = ot.Stop;
            State = ot.State;
            NumPins = ot.NumPins;
            Iter = ot.Iter;
            return *this;
        }

        void Install(const utl_IPinMLIter &iter)
        {
            Iter = &iter;
            State = ((State | IterGood) & ~ReadyFlag);
        }
        bool Install(const SV &data);
        const utl_IPinMLIter *GetIter() const
        {
            return Iter;
        }

        operator const ST *() const
        {
           if (State >= Ready) {
                int ind = (**Iter).GetPinIndex();
                if ((ind >= 0) && (ind < NumPins))
                    return &Start[ind];
           }
           if ((State & (IterGood | DataGood)) == (IterGood | DataGood)) {
                if (Iter -> GetNumPins() <= NumPins) {
                    ((utl_IRDataS1DIter *)this) -> State = Ready;
                    int ind = (**Iter).GetPinIndex();
                    if ((ind >= 0) && (ind < NumPins))
                        return &Start[ind];
                }
                else
                    UTL_ReportCriticalError("Stale data iterator used");
           }
           UTL_ReportCriticalError("Attempt to use iterator before proper initialization");
           static const ST retVal = ST();
           return &retVal;
        }
    private:
        int State;                              // is data installed and if so, is it const
        const ST *Start;                                // virtual pointers to data start
        const ST *Stop;                         // virtual pointers to data end
        int NumPins;                            // number of pins supported
        const utl_IPinMLIter *Iter;             // pointer to active iterator
};

/// @cond DoNotProcess
typedef utl_IRDataS1DIter<UTL::SV_INT> utl_IRIntS1DIter;
typedef utl_IRDataS1DIter<UTL::SV_ENUM> utl_IREnumS1DIter;
typedef utl_IRDataS1DIter<UTL::SV_UINT> utl_IRUnsignedS1DIter;
typedef utl_IRDataS1DIter<UTL::SV_FLOAT> utl_IRFloatS1DIter;
typedef utl_IRDataS1DIter<UTL::SV_BOOL> utl_IRBoolS1DIter;
/// @endcond

// ***************************************************************************** 
// utl_IRWDataM1DIter class - This class caches fast access pointers to the
// arrays scalar values under the 1D arrays to give users of the utl_IPinML
// fast access to scalar variables that are arranged to match the pin and
// site indexing of the pin group. To facilitate usage of multiple data
// caches in a single pin iteration, this class is an external class that
// is then indexed with the utl_PinSRec class that is returned from the dref
// operator of the utl_IPinMLIter class.

/// @brief %Read / Write data iterator for "M1D" variables
/// @par
/// The utl_IRWDataM1DIter template is used to iterate an "M1D" variable in conjunction
/// with a utl_IPinMLIter which iterates over a utl_IPinML (Internal PinML).
/// The defined configurations of the template are:
///- utl_IRWIntM1DIter used for IntM1D
///- utl_IRWEnumM1DIter used for EnumM1D
///- utl_IRWUnsignedM1DIter used for UnsignedM1D
///- utl_IRWFloatM1DIter used for FloatM1D
///- utl_IRWBoolM1DIter used for BoolM1D
template<UTL::SV_TYPE VT>
class utl_IRWDataM1DIter {
    private:
        // Config
        static const UTL::SV_CONFIG CFG  = UTL::SV_ARRAY_M1D;
        static const UTL::SV_CONFIG SCFG = UTL::SV_ARRAY_S1D;
        // Typedefs
        typedef typename UTL::SVTraits::primitive<VT,CFG>::type ST;
        typedef typename UTL::SVTraits::sv<VT,CFG>::type        SV;
        typedef typename UTL::SVTraits::sv<VT,SCFG>::type       SITE_EXT;
    public:
/// @cond DoNotProcess
        enum IterState {
            Empty,
            DataGood = 1,
            IterGood = 2,
            Armed = 3,
            ReadyFlag = 4,
            DataReady = 5,
            IterReady = 6,
            Ready = 7
        };
/// @endcond
        utl_IRWDataM1DIter() : State(Empty), Len(0), Start(NULL), Stop(NULL), NumPins(0), Iter(NULL)
        {
        }
        utl_IRWDataM1DIter(SV &data, const utl_IPinMLIter &iter) : State(Empty), Len(0), Start(NULL), Stop(NULL), 
                                                        NumPins(0), Iter(NULL)
        {
            Install(data);
            Install(iter);
        }
        utl_IRWDataM1DIter(const utl_IRWDataM1DIter &ot) : State(ot.State), Len(ot.Len), Start(NULL), Stop(NULL), 
                                                        NumPins(ot.NumPins), Iter(ot.Iter)
        {
            if (Len > 0) {
                Start = new ST *[Len];
                memcpy(Start, ot.Start, Len * sizeof(ST *));
                Stop = new ST *[Len];
                memcpy(Stop, ot.Stop, Len * sizeof(ST *));
            }
        }
        ~utl_IRWDataM1DIter()
        {
            if (Start != NULL)
                delete[] Start;
            if (Stop != NULL)
                delete[] Stop;
        }

        utl_IRWDataM1DIter &operator = (const utl_IPinMLIter &iter)
        {
            Install(iter);
            return *this;
        }
        utl_IRWDataM1DIter &operator = (SV &data)
        {
            Install(data);
            return *this;
        }
        utl_IRWDataM1DIter &operator = (const utl_IRWDataM1DIter &ot)
        {
            if (Len != ot.Len) {
                Zap();
                Len = ot.Len;
                if (ot.Len > 0) {
                    Start = new ST *[Len];
                    Stop = new ST *[Len];
                }
            }
            if (Len > 0) {
                memcpy(Start, ot.Start, Len * sizeof(ST *));
                memcpy(Stop, ot.Stop, Len * sizeof(ST *));
            }
            State = ot.State;
            NumPins = ot.NumPins;
            Iter = ot.Iter;
            return *this;
        }

        void Install(const utl_IPinMLIter &iter)
        {
            Iter = &iter;
            State = ((State | IterGood) & ~ReadyFlag);
        }
        bool Install(SV &data);
        const utl_IPinMLIter *GetIter() const
        {
            return Iter;
        }

/// @par
/// The Zap method will put the iterator back to it's initial settings.
        void Zap()
        {
            if (Start != NULL) {
                delete[] Start;
                Start = NULL;
            }
            if (Stop != NULL) {
                delete[] Stop;
                Stop = NULL;
            }
            Len = 0;
            State = Empty;
        }
/// @par
/// The operator dref is used to access the current data from the iterator. The precedence
/// of the operator can be lower than other operations so sometimes you may need to enclose the
/// the iterator and the asterisk in parenthesis to get your code to compile correctly.
        operator ST *()
        {
           if (State >= Ready) {
                const utl_PinSRec &rec = **Iter;
                if ((rec.GetPinIndex() >= 0) && (rec.GetPinIndex() < NumPins))
                    return &Start[rec.GetSite()][rec.GetPinIndex()];
           }
           if ((State & (IterGood | DataGood)) == (IterGood | DataGood)) {
                if (Iter -> GetNumPins() <= NumPins) {
                    State = Ready;
                    const utl_PinSRec &rec = **Iter;
                    if ((rec.GetPinIndex() >= 0) && (rec.GetPinIndex() < NumPins))
                        return &Start[rec.GetSite()][rec.GetPinIndex()];
                }
                else
                    UTL_ReportCriticalError("Stale data iterator used");
           }
           UTL_ReportCriticalError("Attempt to use iterator before proper initialization");
           static ST retVal = ST();
           retVal = ST();
           return &retVal;
        }
        operator const ST *() const
        {
           if (State >= Ready) {
                const utl_PinSRec &rec = **Iter;
                if ((rec.GetPinIndex() >= 0) && (rec.GetPinIndex() < NumPins))
                    return &Start[rec.GetSite()][rec.GetPinIndex()];
           }
           if ((State & (IterGood | DataGood)) == (IterGood | DataGood)) {
                if (Iter -> GetNumPins() <= NumPins) {
                    ((utl_IRWDataM1DIter *)this) -> State = Ready;
                    const utl_PinSRec &rec = **Iter;
                    if ((rec.GetPinIndex() >= 0) && (rec.GetPinIndex() < NumPins))
                        return &Start[rec.GetSite()][rec.GetPinIndex()];
                }
                else
                    UTL_ReportCriticalError("Stale data iterator used");
           }
           UTL_ReportCriticalError("Attempt to use iterator before proper initialization");
           static const ST retVal = ST();
           return &retVal;
        }

    private:
        int State;                              // is data installed and if so, is it const
        int Len;                                // number of sites supported
        ST **Start;                             // virtual pointers to data start
        ST **Stop;                              // virtual pointers to data end
        int NumPins;                            // number of pins supported
        const utl_IPinMLIter *Iter;             // pointer to active iterator
};

/// @cond DoNotProcess
typedef utl_IRWDataM1DIter<UTL::SV_INT> utl_IRWIntM1DIter;
typedef utl_IRWDataM1DIter<UTL::SV_ENUM> utl_IRWEnumM1DIter;
typedef utl_IRWDataM1DIter<UTL::SV_UINT> utl_IRWUnsignedM1DIter;
typedef utl_IRWDataM1DIter<UTL::SV_FLOAT> utl_IRWFloatM1DIter;
typedef utl_IRWDataM1DIter<UTL::SV_BOOL> utl_IRWBoolM1DIter;
/// @endcond

// ***************************************************************************** 

/// @brief %Read only (const) data iterator for "M1D" variables
/// @par
/// The utl_IRDataM1DIter template is used to iterate an "M1D" variable in conjunction
/// with a utl_IPinMLIter which iterates over a utl_IPinML (Internal PinML).
/// The defined configurations of the template are:
///- utl_IRIntM1DIter used for const IntM1D
///- utl_IREnumM1DIter used for const EnumM1D
///- utl_IRUnsignedM1DIter used for const UnsignedM1D
///- utl_IRFloatM1DIter used for const FloatM1D
///- utl_IRBoolM1DIter used for const BoolM1D
template<UTL::SV_TYPE VT>
class utl_IRDataM1DIter {
        // Config
        static const UTL::SV_CONFIG CFG = UTL::SV_ARRAY_M1D;
        // Typedefs
        typedef typename UTL::SVTraits::primitive<VT,CFG>::type ST;
        typedef typename UTL::SVTraits::sv<VT,CFG>::type        SV;
    public:
/// @cond DoNotProcess
        enum IterState {
            Empty,
            DataGood = 1,
            IterGood = 2,
            Armed = 3,
            ReadyFlag = 4,
            DataReady = 5,
            IterReady = 6,
            Ready = 7
        };
/// @endcond
        utl_IRDataM1DIter() : State(Empty), Len(0), Start(NULL), Stop(NULL), NumPins(0), Iter(NULL)
        {
        }
        utl_IRDataM1DIter(SV &data, const utl_IPinMLIter &iter) : State(Empty), Len(0), Start(NULL), Stop(NULL), 
                                                        NumPins(0), Iter(NULL)
        {
            Install(data);
            Install(iter);
        }
        utl_IRDataM1DIter(const SV &data, const utl_IPinMLIter &iter) : State(Empty), Len(0), Start(NULL), Stop(NULL), 
                                                        NumPins(0), Iter(NULL)
        {
            Install(data);
            Install(iter);
        }
        utl_IRDataM1DIter(const utl_IRDataM1DIter &ot) : State(ot.State), Len(ot.Len), Start(NULL), Stop(NULL), 
                                                        NumPins(ot.NumPins), Iter(ot.Iter)
        {
            if (Len > 0) {
                Start = new const ST *[Len];
                memcpy(Start, ot.Start, Len * sizeof(ST *));
                Stop = new const ST *[Len];
                memcpy(Stop, ot.Stop, Len * sizeof(ST *));
            }
        }
        ~utl_IRDataM1DIter()
        {
            if (Start != NULL)
                delete[] Start;
            if (Stop != NULL)
                delete[] Stop;
        }

        utl_IRDataM1DIter &operator = (const utl_IPinMLIter &iter)
        {
            Install(iter);
            return *this;
        }
        utl_IRDataM1DIter &operator = (const SV &data)
        {
            Install(data);
            return *this;
        }
        utl_IRDataM1DIter &operator = (SV &data)
        {
            Install(data);
            return *this;
        }
        utl_IRDataM1DIter &operator = (const utl_IRDataM1DIter &ot)
        {
            if (Len != ot.Len) {
                Zap();
                Len = ot.Len;
                if (ot.Len > 0) {
                    Start = new ST *[Len];
                    Stop = new ST *[Len];
                }
            }
            if (Len > 0) {
                memcpy(Start, ot.Start, Len * sizeof(ST *));
                memcpy(Stop, ot.Stop, Len * sizeof(ST *));
            }
            State = ot.State;
            NumPins = ot.NumPins;
            Iter = ot.Iter;
            return *this;
        }

        void Install(const utl_IPinMLIter &iter)
        {
            Iter = &iter;
            State = ((State | IterGood) & ~ReadyFlag);
        }
        bool Install(const SV &data);
        const utl_IPinMLIter *GetIter() const
        {
            return Iter;
        }

/// @par
/// The Zap method will put the iterator back to it's initial settings.
        void Zap()
        {
            if (Start != NULL) {
                delete[] Start;
                Start = NULL;
            }
            if (Stop != NULL) {
                delete[] Stop;
                Stop = NULL;
            }
            Len = 0;
            State = Empty;
        }
        operator const ST *() const
        {
           if (State >= Ready) {
                const utl_PinSRec &rec = **Iter;
                if ((rec.GetPinIndex() >= 0) && (rec.GetPinIndex() < NumPins))
                    return &Start[rec.GetSite()][rec.GetPinIndex()];
           }
           if ((State & (IterGood | DataGood)) == (IterGood | DataGood)) {
                if (Iter -> GetNumPins() <= NumPins) {
                    ((utl_IRDataM1DIter *)this) -> State = Ready;
                    const utl_PinSRec &rec = **Iter;
                    if ((rec.GetPinIndex() >= 0) && (rec.GetPinIndex() < NumPins))
                        return &Start[rec.GetSite()][rec.GetPinIndex()];
                }
                else
                    UTL_ReportCriticalError("Stale data iterator used");
           }
           UTL_ReportCriticalError("Attempt to use iterator before proper initialization");
           static const ST retVal = ST();
           return &retVal;
        }

    private:
        int State;                              // is data installed and if so, is it const
        int Len;                                // number of sites supported
        const ST **Start;                       // virtual pointers to data start
        const ST **Stop;                        // virtual pointers to data end
        int NumPins;                            // number of pins supported
        const utl_IPinMLIter *Iter;             // pointer to active iterator
};

/// @cond DoNotProcess
typedef utl_IRDataM1DIter<UTL::SV_INT> utl_IRIntM1DIter;
typedef utl_IRDataM1DIter<UTL::SV_ENUM> utl_IREnumM1DIter;
typedef utl_IRDataM1DIter<UTL::SV_UINT> utl_IRUnsignedM1DIter;
typedef utl_IRDataM1DIter<UTL::SV_FLOAT> utl_IRFloatM1DIter;
typedef utl_IRDataM1DIter<UTL::SV_BOOL> utl_IRBoolM1DIter;
/// @endcond

// ***************************************************************************** 
// utl_IRWDataS2DIter class - This class caches fast access pointers to the
// arrays scalar values under the 2D arrays to give users of the utl_IPinML
// fast access to scalar variables that are arranged to match the pin and
// site indexing of the pin group. To facilitate usage of multiple data
// caches in a single pin iteration, this class is an external class that
// is then indexed with the utl_PinSRec class that is returned from the dref
// operator of the utl_IPinMLIter class.

/// @brief %Read / Write data iterator for "S2D" variables
/// @par
/// The utl_IRWDataS2DIter template is used to iterate an "S2D" variable in conjunction
/// with a utl_IPinMLIter which iterates over a utl_IPinML (Internal PinML).
/// The defined configurations of the template are:
///- utl_IRWIntS2DIter used for IntS2D
///- utl_IRWEnumS2DIter used for EnumS2D
///- utl_IRWUnsignedS2DIter used for UnsignedS2D
///- utl_IRWFloatS2DIter used for FloatS2D
///- utl_IRWBoolS2DIter used for BoolS2D
template<UTL::SV_TYPE VT>
class utl_IRWDataS2DIter {
    private:
        // Config
        static const UTL::SV_CONFIG CFG = UTL::SV_ARRAY_S2D;
        // Typedefs
        typedef typename UTL::SVTraits::primitive<VT,CFG>::type ST;
        typedef typename UTL::SVTraits::sv<VT,CFG>::type        SV;
    public:
/// @cond DoNotProcess
        enum IterState {
            Empty,
            DataGood = 1,
            IterGood = 2,
            Armed = 3,
            ReadyFlag = 4,
            DataReady = 5,
            IterReady = 6,
            Ready = 7
        };
/// @endcond
        utl_IRWDataS2DIter() : State(Empty), Start(NULL), Stop(NULL), NumPins(0), Iter(NULL)
        {
        }
        utl_IRWDataS2DIter(SV &data, const utl_IPinMLIter &iter) : State(Empty), Start(NULL), Stop(NULL), 
                                                        NumPins(0), Iter(NULL)
        {
            Install(data);
            Install(iter);
        }
        utl_IRWDataS2DIter(const utl_IRWDataS2DIter &ot) : State(ot.State), Start(ot.Start), Stop(ot.Stop), 
                                                        NumPins(ot.NumPins), Iter(ot.Iter)
        {
        }
        ~utl_IRWDataS2DIter()
        {
        }

        utl_IRWDataS2DIter &operator = (const utl_IPinMLIter &iter)
        {
            Install(iter);
            return *this;
        }
        utl_IRWDataS2DIter &operator = (SV &data)
        {
            Install(data);
            return *this;
        }
        utl_IRWDataS2DIter &operator = (const utl_IRWDataS2DIter &ot)
        {
            Start = ot.Start;
            Stop = ot.Stop;
            State = ot.State;
            NumPins = ot.NumPins;
            Iter = ot.Iter;
            return *this;
        }

        void Install(const utl_IPinMLIter &iter)
        {
            Iter = &iter;
            State = ((State | IterGood) & ~ReadyFlag);
        }
        bool Install(SV &data);
        const utl_IPinMLIter *GetIter() const
        {
            return Iter;
        }

/// @par
/// The operator dref is used to access the current data from the iterator. The precedence
/// of the operator can be lower than other operations so sometimes you may need to enclose the
/// the iterator and the asterisk in parenthesis to get your code to compile correctly.
        operator ST *()
        {
           if (State >= Ready) {
                int ind = (**Iter).GetPinIndex();
                if ((ind >= 0) && (ind < NumPins))
                    return &Start[ind];
           }
           if ((State & (IterGood | DataGood)) == (IterGood | DataGood)) {
                if (Iter -> GetNumPins() <= NumPins) {
                    State = Ready;
                    int ind = (**Iter).GetPinIndex();
                    if ((ind >= 0) && (ind < NumPins))
                        return &Start[ind];
                }
                else
                    UTL_ReportCriticalError("Stale data iterator used");
           }
           UTL_ReportCriticalError("Attempt to use iterator before proper initialization");
           static ST retVal = ST();
           retVal = ST();
           return &retVal;
        }
        operator const ST *() const
        {
           if (State >= Ready) {
                int ind = (**Iter).GetPinIndex();
                if ((ind >= 0) && (ind < NumPins))
                    return &Start[ind];
           }
           if ((State & (IterGood | DataGood)) == (IterGood | DataGood)) {
                if (Iter -> GetNumPins() <= NumPins) {
                    ((utl_IRWDataS2DIter *)this) -> State = Ready;
                    int ind = (**Iter).GetPinIndex();
                    if ((ind >= 0) && (ind < NumPins))
                        return &Start[ind];
                }
                else
                    UTL_ReportCriticalError("Stale data iterator used");
           }
           UTL_ReportCriticalError("Attempt to use iterator before proper initialization");
           static const ST retVal = ST();
           return &retVal;
        }
    private:
        int State;                              // is data installed and if so, is it const
        ST *Start;                              // virtual pointers to data start
        ST *Stop;                               // virtual pointers to data end
        int NumPins;                            // number of pins supported
        const utl_IPinMLIter *Iter;             // pointer to active iterator
};

/// @cond DoNotProcess
typedef utl_IRWDataS2DIter<UTL::SV_INT> utl_IRWIntS2DIter;
typedef utl_IRWDataS2DIter<UTL::SV_ENUM> utl_IRWEnumS2DIter;
typedef utl_IRWDataS2DIter<UTL::SV_UINT> utl_IRWUnsignedS2DIter;
typedef utl_IRWDataS2DIter<UTL::SV_FLOAT> utl_IRWFloatS2DIter;
typedef utl_IRWDataS2DIter<UTL::SV_BOOL> utl_IRWBoolS2DIter;
/// @endcond

// ***************************************************************************** 

/// @brief %Read only (const) data iterator for "S2D" variables
/// @par
/// The utl_IRDataS2DIter template is used to iterate an "S2D" variable in conjunction
/// with a utl_IPinMLIter which iterates over a utl_IPinML (Internal PinML).
/// The defined configurations of the template are:
///- utl_IRIntS2DIter used for const IntS2D
///- utl_IREnumS2DIter used for const EnumS2D
///- utl_IRUnsignedS2DIter used for const UnsignedS2D
///- utl_IRFloatS2DIter used for const FloatS2D
///- utl_IRBoolS2DIter used for const BoolS2D
template<UTL::SV_TYPE VT>
class utl_IRDataS2DIter {
    private:
        // Config
        static const UTL::SV_CONFIG CFG = UTL::SV_ARRAY_S2D;
        // Typedefs
        typedef typename UTL::SVTraits::primitive<VT,CFG>::type ST;
        typedef typename UTL::SVTraits::sv<VT,CFG>::type        SV;
    public:
/// @cond DoNotProcess
        enum IterState {
            Empty,
            DataGood = 1,
            IterGood = 2,
            Armed = 3,
            ReadyFlag = 4,
            DataReady = 5,
            IterReady = 6,
            Ready = 7
        };
/// @endcond
        utl_IRDataS2DIter() : State(Empty), Start(NULL), Stop(NULL), NumPins(0), Iter(NULL)
        {
        }
        utl_IRDataS2DIter(SV &data, const utl_IPinMLIter &iter) : State(Empty), Start(NULL), Stop(NULL), 
                                                        NumPins(0), Iter(NULL)
        {
            Install(data);
            Install(iter);
        }
        utl_IRDataS2DIter(const SV &data, const utl_IPinMLIter &iter) : State(Empty), Start(NULL), Stop(NULL), 
                                                        NumPins(0), Iter(NULL)
        {
            Install(data);
            Install(iter);
        }
        utl_IRDataS2DIter(const utl_IRDataS2DIter &ot) : State(ot.State), Start(ot.Start), Stop(ot.Stop), 
                                                        NumPins(ot.NumPins), Iter(ot.Iter)
        {
        }
        ~utl_IRDataS2DIter()
        {
        }

        utl_IRDataS2DIter &operator = (const utl_IPinMLIter &iter)
        {
            Install(iter);
            return *this;
        }
        utl_IRDataS2DIter &operator = (const SV &data)
        {
            Install(data);
            return *this;
        }
        utl_IRDataS2DIter &operator = (SV &data)
        {
            Install(data);
            return *this;
        }
        utl_IRDataS2DIter &operator = (const utl_IRDataS2DIter &ot)
        {
            Start = ot.Start;
            Stop = ot.Stop;
            State = ot.State;
            NumPins = ot.NumPins;
            Iter = ot.Iter;
            return *this;
        }

        void Install(const utl_IPinMLIter &iter)
        {
            Iter = &iter;
            State = ((State | IterGood) & ~ReadyFlag);
        }
        bool Install(const SV &data);
        const utl_IPinMLIter *GetIter() const
        {
            return Iter;
        }

        operator const ST *() const
        {
           if (State >= Ready) {
                int ind = (**Iter).GetPinIndex();
                if ((ind >= 0) && (ind < NumPins))
                    return &Start[ind];
           }
           if ((State & (IterGood | DataGood)) == (IterGood | DataGood)) {
                if (Iter -> GetNumPins() <= NumPins) {
                    ((utl_IRDataS2DIter *)this) -> State = Ready;
                    int ind = (**Iter).GetPinIndex();
                    if ((ind >= 0) && (ind < NumPins))
                        return &Start[ind];
                }
                else
                    UTL_ReportCriticalError("Stale data iterator used");
           }
           UTL_ReportCriticalError("Attempt to use iterator before proper initialization");
           static const ST retVal = ST();
           return &retVal;
        }
    private:
        int State;                              // is data installed and if so, is it const
        const ST *Start;                                // virtual pointers to data start
        const ST *Stop;                         // virtual pointers to data end
        int NumPins;                            // number of pins supported
        const utl_IPinMLIter *Iter;             // pointer to active iterator
};

/// @cond DoNotProcess
typedef utl_IRDataS2DIter<UTL::SV_INT> utl_IRIntS2DIter;
typedef utl_IRDataS2DIter<UTL::SV_ENUM> utl_IREnumS2DIter;
typedef utl_IRDataS2DIter<UTL::SV_UINT> utl_IRUnsignedS2DIter;
typedef utl_IRDataS2DIter<UTL::SV_FLOAT> utl_IRFloatS2DIter;
typedef utl_IRDataS2DIter<UTL::SV_BOOL> utl_IRBoolS2DIter;
/// @endcond

// ***************************************************************************** 
// utl_IRWDataM2DIter class - This class caches fast access pointers to the
// arrays scalar values under the 2D arrays to give users of the utl_IPinML
// fast access to scalar variables that are arranged to match the pin and
// site indexing of the pin group. To facilitate usage of multiple data
// caches in a single pin iteration, this class is an external class that
// is then indexed with the utl_PinSRec class that is returned from the dref
// operator of the utl_IPinMLIter class.

/// @brief %Read / Write data iterator for "M2D" variables
/// @par
/// The utl_IRWDataM2DIter template is used to iterate an "M2D" variable in conjunction
/// with a utl_IPinMLIter which iterates over a utl_IPinML (Internal PinML).
/// The defined configurations of the template are:
///- utl_IRWIntM2DIter used for IntM2D
///- utl_IRWEnumM2DIter used for EnumM2D
///- utl_IRWUnsignedM2DIter used for UnsignedM2D
///- utl_IRWFloatM2DIter used for FloatM2D
///- utl_IRWBoolM2DIter used for BoolM2D
template<UTL::SV_TYPE VT>
class utl_IRWDataM2DIter {
    private:
        // Config
        static const UTL::SV_CONFIG CFG = UTL::SV_ARRAY_M2D;
        // Typedefs
        typedef typename UTL::SVTraits::primitive<VT,CFG>::type ST;
        typedef typename UTL::SVTraits::sv<VT,CFG>::type        SV;
    public:
/// @cond DoNotProcess
        enum IterState {
            Empty,
            DataGood = 1,
            IterGood = 2,
            Armed = 3,
            ReadyFlag = 4,
            DataReady = 5,
            IterReady = 6,
            Ready = 7
        };
/// @endcond
        utl_IRWDataM2DIter() : State(Empty), Len(0), Start(NULL), Stop(NULL), NumPins(0), Iter(NULL)
        {
        }
        utl_IRWDataM2DIter(SV &data, const utl_IPinMLIter &iter) : State(Empty), Len(0), Start(NULL), Stop(NULL), 
                                                        NumPins(0), Iter(NULL)
        {
            Install(data);
            Install(iter);
        }
        utl_IRWDataM2DIter(const utl_IRWDataM2DIter &ot) : State(ot.State), Len(ot.Len), Start(NULL), Stop(NULL), 
                                                        NumPins(ot.NumPins), Iter(ot.Iter)
        {
            if (Len > 0) {
                Start = new ST *[Len];
                memcpy(Start, ot.Start, Len * sizeof(ST *));
                Stop = new ST *[Len];
                memcpy(Stop, ot.Stop, Len * sizeof(ST *));
            }
        }
        ~utl_IRWDataM2DIter()
        {
            if (Start != NULL)
                delete[] Start;
            if (Stop != NULL)
                delete[] Stop;
        }

        utl_IRWDataM2DIter &operator = (const utl_IPinMLIter &iter)
        {
            Install(iter);
            return *this;
        }
        utl_IRWDataM2DIter &operator = (SV &data)
        {
            Install(data);
            return *this;
        }
        utl_IRWDataM2DIter &operator = (const utl_IRWDataM2DIter &ot)
        {
            if (Len != ot.Len) {
                Zap();
                Len = ot.Len;
                if (ot.Len > 0) {
                    Start = new ST *[Len];
                    Stop = new ST *[Len];
                }
            }
            if (Len > 0) {
                memcpy(Start, ot.Start, Len * sizeof(ST *));
                memcpy(Stop, ot.Stop, Len * sizeof(ST *));
            }
            State = ot.State;
            NumPins = ot.NumPins;
            Iter = ot.Iter;
            return *this;
        }

        void Install(const utl_IPinMLIter &iter)
        {
            Iter = &iter;
            State = ((State | IterGood) & ~ReadyFlag);
        }
        bool Install(SV &data);
        const utl_IPinMLIter *GetIter() const
        {
            return Iter;
        }

/// @par
/// The Zap method will put the iterator back to it's initial settings.
        void Zap()
        {
            if (Start != NULL) {
                delete[] Start;
                Start = NULL;
            }
            if (Stop != NULL) {
                delete[] Stop;
                Stop = NULL;
            }
            Len = 0;
            State = Empty;
        }
/// @par
/// The operator dref is used to access the current data from the iterator. The precedence
/// of the operator can be lower than other operations so sometimes you may need to enclose the
/// the iterator and the asterisk in parenthesis to get your code to compile correctly.
        operator ST *()
        {
           if (State >= Ready) {
                const utl_PinSRec &rec = **Iter;
                if ((rec.GetPinIndex() >= 0) && (rec.GetPinIndex() < NumPins))
                    return &Start[rec.GetSite()][rec.GetPinIndex()];
           }
           if ((State & (IterGood | DataGood)) == (IterGood | DataGood)) {
                if (Iter -> GetNumPins() <= NumPins) {
                    State = Ready;
                    const utl_PinSRec &rec = **Iter;
                    if ((rec.GetPinIndex() >= 0) && (rec.GetPinIndex() < NumPins))
                        return &Start[rec.GetSite()][rec.GetPinIndex()];
                }
                else
                    UTL_ReportCriticalError("Stale data iterator used");
           }
           UTL_ReportCriticalError("Attempt to use iterator before proper initialization");
           static ST retVal = ST();
           retVal = ST();
           return &retVal;
        }
        operator const ST *() const
        {
           if (State >= Ready) {
                const utl_PinSRec &rec = **Iter;
                if ((rec.GetPinIndex() >= 0) && (rec.GetPinIndex() < NumPins))
                    return &Start[rec.GetSite()][rec.GetPinIndex()];
           }
           if ((State & (IterGood | DataGood)) == (IterGood | DataGood)) {
                if (Iter -> GetNumPins() <= NumPins) {
                    ((utl_IRWDataM2DIter *)this) -> State = Ready;
                    const utl_PinSRec &rec = **Iter;
                    if ((rec.GetPinIndex() >= 0) && (rec.GetPinIndex() < NumPins))
                        return &Start[rec.GetSite()][rec.GetPinIndex()];
                }
                else
                    UTL_ReportCriticalError("Stale data iterator used");
           }
           UTL_ReportCriticalError("Attempt to use iterator before proper initialization");
           static const ST retVal = ST();
           return &retVal;
        }

    private:
        int State;                              // is data installed and if so, is it const
        int Len;                                // number of sites supported
        ST **Start;                             // virtual pointers to data start
        ST **Stop;                              // virtual pointers to data end
        int NumPins;                            // number of pins supported
        const utl_IPinMLIter *Iter;             // pointer to active iterator
};

/// @cond DoNotProcess
typedef utl_IRWDataM2DIter<UTL::SV_INT> utl_IRWIntM2DIter;
typedef utl_IRWDataM2DIter<UTL::SV_ENUM> utl_IRWEnumM2DIter;
typedef utl_IRWDataM2DIter<UTL::SV_UINT> utl_IRWUnsignedM2DIter;
typedef utl_IRWDataM2DIter<UTL::SV_FLOAT> utl_IRWFloatM2DIter;
typedef utl_IRWDataM2DIter<UTL::SV_BOOL> utl_IRWBoolM2DIter;
/// @endcond

// ***************************************************************************** 

/// @brief %Read only (const) data iterator for "M2D" variables
/// @par
/// The utl_IRDataM2DIter template is used to iterate an "M2D" variable in conjunction
/// with a utl_IPinMLIter which iterates over a utl_IPinML (Internal PinML).
/// The defined configurations of the template are:
///- utl_IRIntM2DIter used for const IntM2D
///- utl_IREnumM2DIter used for const EnumM2D
///- utl_IRUnsignedM2DIter used for const UnsignedM2D
///- utl_IRFloatM2DIter used for const FloatM2D
///- utl_IRBoolM2DIter used for const BoolM2D
template<UTL::SV_TYPE VT>
class utl_IRDataM2DIter {
    private:
        // Config
        static const UTL::SV_CONFIG CFG = UTL::SV_ARRAY_M2D;
        // Typedefs
        typedef typename UTL::SVTraits::primitive<VT,CFG>::type ST;
        typedef typename UTL::SVTraits::sv<VT,CFG>::type        SV;
    public:
/// @cond DoNotProcess
        enum IterState {
            Empty,
            DataGood = 1,
            IterGood = 2,
            Armed = 3,
            ReadyFlag = 4,
            DataReady = 5,
            IterReady = 6,
            Ready = 7
        };
/// @endcond
        utl_IRDataM2DIter() : State(Empty), Len(0), Start(NULL), Stop(NULL), NumPins(0), Iter(NULL)
        {
        }
        utl_IRDataM2DIter(SV &data, const utl_IPinMLIter &iter) : State(Empty), Len(0), Start(NULL), Stop(NULL), 
                                                        NumPins(0), Iter(NULL)
        {
            Install(data);
            Install(iter);
        }
        utl_IRDataM2DIter(const SV &data, const utl_IPinMLIter &iter) : State(Empty), Len(0), Start(NULL), Stop(NULL), 
                                                        NumPins(0), Iter(NULL)
        {
            Install(data);
            Install(iter);
        }
        utl_IRDataM2DIter(const utl_IRDataM2DIter &ot) : State(ot.State), Len(ot.Len), Start(NULL), Stop(NULL), 
                                                        NumPins(ot.NumPins), Iter(ot.Iter)
        {
            if (Len > 0) {
                Start = new const ST *[Len];
                memcpy(Start, ot.Start, Len * sizeof(ST *));
                Stop = new const ST *[Len];
                memcpy(Stop, ot.Stop, Len * sizeof(ST *));
            }
        }
        ~utl_IRDataM2DIter()
        {
            if (Start != NULL)
                delete[] Start;
            if (Stop != NULL)
                delete[] Stop;
        }

        utl_IRDataM2DIter &operator = (const utl_IPinMLIter &iter)
        {
            Install(iter);
            return *this;
        }
        utl_IRDataM2DIter &operator = (const SV &data)
        {
            Install(data);
            return *this;
        }
        utl_IRDataM2DIter &operator = (SV &data)
        {
            Install(data);
            return *this;
        }
        utl_IRDataM2DIter &operator = (const utl_IRDataM2DIter &ot)
        {
            if (Len != ot.Len) {
                Zap();
                Len = ot.Len;
                if (ot.Len > 0) {
                    Start = new ST *[Len];
                    Stop = new ST *[Len];
                }
            }
            if (Len > 0) {
                memcpy(Start, ot.Start, Len * sizeof(ST *));
                memcpy(Stop, ot.Stop, Len * sizeof(ST *));
            }
            State = ot.State;
            NumPins = ot.NumPins;
            Iter = ot.Iter;
            return *this;
        }

        void Install(const utl_IPinMLIter &iter)
        {
            Iter = &iter;
            State = ((State | IterGood) & ~ReadyFlag);
        }
        bool Install(const SV &data);
        const utl_IPinMLIter *GetIter() const
        {
            return Iter;
        }

/// @par
/// The Zap method will put the iterator back to it's initial settings.
        void Zap()
        {
            if (Start != NULL) {
                delete[] Start;
                Start = NULL;
            }
            if (Stop != NULL) {
                delete[] Stop;
                Stop = NULL;
            }
            Len = 0;
            State = Empty;
        }
        operator const ST *() const
        {
           if (State >= Ready) {
                const utl_PinSRec &rec = **Iter;
                if ((rec.GetPinIndex() >= 0) && (rec.GetPinIndex() < NumPins))
                    return &Start[rec.GetSite()][rec.GetPinIndex()];
           }
           if ((State & (IterGood | DataGood)) == (IterGood | DataGood)) {
                if (Iter -> GetNumPins() <= NumPins) {
                    ((utl_IRDataM2DIter *)this) -> State = Ready;
                    const utl_PinSRec &rec = **Iter;
                    if ((rec.GetPinIndex() >= 0) && (rec.GetPinIndex() < NumPins))
                        return &Start[rec.GetSite()][rec.GetPinIndex()];
                }
                else
                    UTL_ReportCriticalError("Stale data iterator used");
           }
           UTL_ReportCriticalError("Attempt to use iterator before proper initialization");
           static const ST retVal = ST();
           return &retVal;
        }

    private:
        int State;                              // is data installed and if so, is it const
        int Len;                                // number of sites supported
        const ST **Start;                       // virtual pointers to data start
        const ST **Stop;                        // virtual pointers to data end
        int NumPins;                            // number of pins supported
        const utl_IPinMLIter *Iter;             // pointer to active iterator
};

/// @cond DoNotProcess
typedef utl_IRDataM2DIter<UTL::SV_INT> utl_IRIntM2DIter;
typedef utl_IRDataM2DIter<UTL::SV_ENUM> utl_IREnumM2DIter;
typedef utl_IRDataM2DIter<UTL::SV_UINT> utl_IRUnsignedM2DIter;
typedef utl_IRDataM2DIter<UTL::SV_FLOAT> utl_IRFloatM2DIter;
typedef utl_IRDataM2DIter<UTL::SV_BOOL> utl_IRBoolM2DIter;
/// @endcond

// ***************************************************************************** 
// The UTL_GetInternalPinML function will return an internal PinML representing the
// specified PinML. This utl_IPinML will not be filtered by hardware type and should
// contain all the information of the original PinML. 

/// @par
/// The UTL_GetInteralPinML function is used to get a utl_IPinML from a specified PinML
/// variable. The returned utl_IPinML will have it's filter set for all instruments used
/// in the group and will iterate all resources in the group including the NULL PinType
/// (no connect) pins. It is up to the caller to properly set Filter of the utl_IPinML
/// unless you want to iterate all resources.
/// @par
/// @code
/// void my_function(const PinML &pins)
/// {
///    utl_IPinML ipins = UTL_GetInternalPinML(pins);
///    ipins.SetFilter(utl_HWAttr(my_hardware_type));
/// }
/// @endcode
const utl_IPinML UTL_GetInternalPinML(const UTL::PinML &pins);

// ***************************************************************************** 
// The UTL_GetPinMLPgidOffset method is used to identify the starting offset
// of PinML based Pgid numbers. The Pgid interface is supported to get the driver
// developer a unique integer representing the group to use in lookup tables.
// The system software may change the offset value in the future because the
// PinM Pgid numbers are presented starting at zero. If there is a future need
// to expand the PinM Pgid range, this value will be moved. The system software
// attempts to keep all the Pgid numbers closely grouped so they can be used
// for direct lookups versus using a map to look them up.

/// @par
/// The UTL_GetPinMLPgidOffset method is used to identify the starting offset
/// of PinML based Pgid numbers. The Pgid interface is supported to get the driver
/// developer a unique integer representing the group to use in lookup tables.
/// The system software may change the offset value in the future because the
/// PinM Pgid numbers are presented starting at zero. If there is a future need
/// to expand the PinM Pgid range, this value will be moved. The system software
/// attempts to keep all the Pgid numbers closely grouped so they can be used
/// for direct lookups versus using a map to look them up.

int UTL_GetPinMLPgidOffset();

// ***************************************************************************** 
// The UTL_GetPinMLFromPgid function will create a PinML based on a specified
// Pgid in the form of an integer. This will return UTL::UTL_VOID if the
// pgid is invalid or empty. The Pgid interface is supported to give the
// developer a unique integer representing the group for use in lookup tables.

/// @par
/// The UTL_GetPinMLFromPgid function will create a PinML based on a specified
/// Pgid in the form of an integer. This will return UTL::UTL_VOID if the
/// pgid is invalid or empty. The Pgid interface is supported to give the
/// developer a unique integer representing the group for use in lookup tables.

const UTL::PinML UTL_GetPinMLFromPgid(int pgid);

// ***************************************************************************** 
// The UTL_GetPgidFromPinML function will return a Pgid representing the
// pins of the specified PinML.  This will return -1 if the PinML is invalid or 
// empty. If valid, the Pgid number will be equal to or greater than the value
// returned from UTL_GetPinMLPgidOffset.

/// @par
/// The UTL_GetPgidFromPinML function will return a Pgid representing the
/// pins of the specified PinML.  This will return -1 if the PinML is invalid or 
/// empty. If valid, the Pgid number will be equal to or greater than the value
/// returned from UTL_GetPinMLPgidOffset.
int UTL_GetPgidFromPinML(const UTL::PinML &pins);

// ***************************************************************************** 
// The UTL_GetPinMFromPgid function will create a PinM based on a specified
// Pgid in the form of an integer. This will return UTL::UTL_VOID if the
// pgid is invalid.

/// @par
/// The UTL_GetPinMFromPgid function will create a PinM based on a specified
/// Pgid in the form of an integer. This will return UTL::UTL_VOID if the
/// pgid is invalid.

const UTL::PinM UTL_GetPinMFromPgid(int pgid);

// ***************************************************************************** 
// The UTL_GetPgidFromPinM function will return a Pgid number representing
// the specified PinM. The Adapterboard resolve assignes a Pgid number to
// every PinM value. A Pgid number is also assigned to all DynamicPins that
// are created.  This will return -1 if the PinM is invalid.

/// @par
/// The UTL_GetPgidFromPinM function will return a Pgid number representing
/// the specified PinM. The Adapterboard resolve assignes a Pgid number to
/// every PinM value. A Pgid number is also assigned to all DynamicPins that
/// are created.  This will return -1 if the PinM is invalid.

int UTL_GetPgidFromPinM(const UTL::PinM &pin);

// ***************************************************************************** 
// The UTL_GetPinRecFromPinM function will return a utl_PinSRec representing the
// specified PinM and site. If the PinM or site is invalid the GetResource method
// on the returned value will return a negative one (-1).

/// @par
/// The UTL_GetPinRecFromPinM function will return a utl_PinSRec representing the
/// specified PinM and site. If the PinM or site is invalid the GetResource method
/// on the returned value will return a negative one (-1).

utl_PinSRec UTL_GetPinRecFromPinM(const UTL::PinM &pin, UTL::SITE site);

// ***************************************************************************** 
// The UTL_GetPinRecFromPinM function will return a utl_PinSRec representing the
// specified pgid and site. If the pgid or site is invalid the GetResource method
// on the returned value will return a negative one (-1).

/// @par
/// The UTL_GetPinRecFromPinM function will return a utl_PinSRec representing the
/// specified pgid and site. If the pgid or site is invalid the GetResource method
/// on the returned value will return a negative one (-1).

utl_PinSRec UTL_GetPinRecFromPgid(int pgid, UTL::SITE site);

// ***************************************************************************** 
// The UTL_GetPinName functions are supplied as easy access for getting a Pin
// name based on various Pin variables. If the specified object is invalid the
// function will return an empty string so the returned value is always safe.
// These are supplied to simplify usage.

/// @par
/// The UTL_GetPinName functions are supplied as easy access for getting a Pin
/// name based on various Pin variables. If the specified object is invalid the
/// function will return an empty string so the returned value is always safe.
/// These are supplied to simplify usage.
const char *UTL_GetPinName(const UTL::PinM &pin);
/// @par
/// The UTL_GetPinName functions are supplied as easy access for getting a Pin
/// name based on various Pin variables. If the specified object is invalid the
/// function will return an empty string so the returned value is always safe.
/// These are supplied to simplify usage.
const char *UTL_GetPinName(int pgid);
/// @par
/// The UTL_GetPinName functions are supplied as easy access for getting a Pin
/// name based on various Pin variables. If the specified object is invalid the
/// function will return an empty string so the returned value is always safe.
/// These are supplied to simplify usage.
const char *UTL_GetPinName(const utl_PinSRec &rec);

// ***************************************************************************** 
// The UTL_GetPinMLFromResources function will create a PinML variable based on
// a std::list of resources. The resulting PinML will not have a concept of sites but
// will be capable of creating a fully functional utl_IPinML in spite of the site
// configuration (which means no resources will be filtered by site). The hardware
// type filtering will work properly so multiple hardware types can be stored in
// a single PinML. The utl_PinSRec for these pins will show everything proper with
// the exception of the site number which will always return 1. It is expected that
// this groups will interface to "S" and "S1D" variables but the site is fixed to
// UTL::SITE_1 so it can interface to an "M" or "M1D" variable.

/// @cond DoNotProcess
const UTL::PinML UTL_GetPinMLFromResources(const int *res, int num_res);
const utl_IPinML UTL_GetIPinMLFromResources(const int *res, int num_res);
/// @endcond


/// @}

// ***************************************************************************** 
// ***************************************************************************** 

class UTL_DRIVER;                               // forward reference

struct UTL_PIN2DRIVER_INFO {
    utl_IPinML Pins;
    UTL_DRIVER *Driver;

    UTL_PIN2DRIVER_INFO() : Pins(), Driver(NULL)
    {
    }
    UTL_PIN2DRIVER_INFO(const UTL_PIN2DRIVER_INFO &ot) : Pins(ot.Pins), Driver(ot.Driver)
    {
    }
};

typedef std::vector<UTL_PIN2DRIVER_INFO> UTL_PIN2DRIVER_LIST;
typedef std::vector< std::vector<UTL_DRIVER *> > UTL_DRIVER_LOOKUP;

// Extern the Installs


#define DEFINE_ITERS(TYPE,SV) \
    extern template bool utl_IRWDataSIter<TYPE>::Install( SV ## S & );           \
    extern template bool utl_IRDataSIter<TYPE>::Install( const SV ## S & );      \
    extern template bool utl_IRWDataMIter<TYPE>::Install( SV ## M & );           \
    extern template bool utl_IRDataMIter<TYPE>::Install( const SV ## M & );      \
    extern template bool utl_IRWDataS1DIter<TYPE>::Install( SV ## S1D & );       \
    extern template bool utl_IRDataS1DIter<TYPE>::Install( const SV ## S1D & );  \
    extern template bool utl_IRWDataM1DIter<TYPE>::Install( SV ## M1D & );       \
    extern template bool utl_IRDataM1DIter<TYPE>::Install( const SV ## M1D & );  \
    extern template bool utl_IRWDataS2DIter<TYPE>::Install( SV ## S2D & );       \
    extern template bool utl_IRDataS2DIter<TYPE>::Install( const SV ## S2D & );  \
    extern template bool utl_IRWDataM2DIter<TYPE>::Install( SV ## M2D & );       \
    extern template bool utl_IRDataM2DIter<TYPE>::Install( const SV ## M2D & );

DEFINE_ITERS(UTL::SV_INT,UTL::Int);
DEFINE_ITERS(UTL::SV_UINT,UTL::Unsigned);
DEFINE_ITERS(UTL::SV_BOOL,UTL::Bool);
DEFINE_ITERS(UTL::SV_FLOAT,UTL::Float);
DEFINE_ITERS(UTL::SV_ENUM,UTL::BasicEnum);
DEFINE_ITERS(UTL::SV_STRING,UTL::String);
DEFINE_ITERS(UTL::SV_OBJECT,UTL::Object);

#undef DEFINE_ITERS

// ***************************************************************************** 
/// @cond DoNotProcess
bool UTL_UseArrayFrom(UTL::IntM2D &to, UTL::IntM1D &from);
bool UTL_ArrayIsSameMemory(const UTL::IntM2D &two, const UTL::IntM1D &one);
bool UTL_UseArrayFrom(UTL::UnsignedM2D &to, UTL::UnsignedM1D &from);
bool UTL_ArrayIsSameMemory(const UTL::UnsignedM2D &two, const UTL::UnsignedM1D &one);
bool UTL_UseArrayFrom(UTL::FloatM2D &to, UTL::FloatM1D &from);
bool UTL_ArrayIsSameMemory(const UTL::FloatM2D &two, const UTL::FloatM1D &one);
/// @endcond
