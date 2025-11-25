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
    @brief Defines %UTLProgramSection class shared between generic objects and physical drivers.
    @ingroup ModelSupport
    @par
    %This file contains a lightweight wrapper class to access Per Section Resource Usage for Concurrent Testing.
*/

#include <boost/dynamic_bitset.hpp>

/// A lightweight wrapper class to access Per Section Resource Usage for Concurrent Test.
/// The actual data is stored in UTLInternalProgramSection
class UTLProgramSection
{
    public:

        /// Type of the program section id
        enum ProgramSectionType {
            PST_Invalid,              ///< Undefined / Invalid
            PST_TestGroup,            ///< TestGroup
            PST_CTestGroup,           ///< Concurrent Test Group
            PST_DigitalSetup,         ///< Digital Setup (PatternSequence, PatternSetup)
            PST_CSection,             ///< Concurrent Test Group Section
            PST_MaxType               ///< Maximum section type
        };
        /// Return the name of section type for datalog / error message display
        static std::string GetTypeString(ProgramSectionType);

        /// By default, ID will be set to zero (which means no internal data object is created).
        /// If (ID > 0) is passed and no corresponding internal data object exists, ID will be reset to zero.
        /// if object exists, the Reference count will be incremented.
        UTLProgramSection(const unsigned int id = 0);

        /// If (ID > 0) Reference count for internal data object will be incremented.
        UTLProgramSection(const UTLProgramSection &ot);

        /// Reference count for internal object data will be decremented.  
        /// When Reference count drops to zero, the internal data object will be deleted automatically.
        ~UTLProgramSection();

        // **********************************
        //    Usage support
        // ********************************** 

        /// These methods should be called explicitely to maintain the life time of internal data object.
        /// if ID is controlled/stored in any other way (e.g. as a number in shared memory object).
        /// Otherwise internal data object will be deleted automatically when Reference count drops to zero.
        /// @note Use with caution! Increment/decrement the Reference count for internal data object.
        /// No need to call these methods during normal use (create, use, delete).  
        /// The constructor and destructor will increment/decrement Reference count internally.
        void AddAdditionalUsage();
        /** See @ref AddAdditionalUsage() */
        void RemoveAdditionalUsage();

        // **********************************
        //    Identifier support
        // ********************************** 

        /// Returns true, if (ID > 0), which means ID points to an existing internal data object
        bool Valid() const;      

        /// Returns ID
        unsigned int GetId() const; 

        /// Returns CacheID
        unsigned int GetCacheId() const; 

        /// If object is invalid (ID == 0), assigns new ID and creates internal data object.
        /// if not, simply returns ID
        unsigned int AllocId();

        /// If (CacheID==0), assigns new unique Cache handle for indexing into instrument specific caches.  
        /// if not, simply returns CacheID.
        unsigned int AllocCacheId();

        // **********************************
        //    Data support (local for each UTLProgramSection)
        // **********************************
        /// Set new program section type of current ProgramSection object
        void SetType(const ProgramSectionType type);
        /// Return the program section type of current ProgramSection object
        ProgramSectionType GetType() const;

        /// Adds the general purpose integer parameter to the ID for given sToken
        void SetIParam(const std::string &sToken, const int iParam);
        /// Returns the general purpose integer parameter from the ID for given sToken.<br>
        /// Returns -1, if sToken is invalid or not set
        const int GetIParam(const std::string &sToken) const;

        /// Adds the general purpose string parameter to the ID for given sToken
        void SetSParam(const std::string &sToken, const std::string &sParam);
        /// Returns the general purpose string parameter from the ID for given sToken.<br>
        /// Returns empty string, if sToken is invalid or not set
        const std::string GetSParam(const std::string &sToken) const;

        // **********************************
        //    Hierarchical support
        // ********************************** 

        /// Adds to SubSections list and marks parents (recursively) dirty.  Does nothing if already exists in list
        bool AddSubSection(const UTLProgramSection &sub);

        /// Removes from SubSections list and marks parents (recursively) dirty.  Does nothing if sub does not exist in the list.
        bool RemoveSubSection(const UTLProgramSection &sub);

        /// Removes all the SubSections in the list and marks parents (recursively) dirty.  Does nothing if sub section list is empty.
        bool RemoveAllSubSection();

        /// Returns Number of sub sections in the list
        int GetNumSubSections() const;

        /// Returns the ID of object stored in given location of the SubSections list
        unsigned int GetSubSectionId(const int which) const;   
        
        // **********************************
        //    Bitfield support
        // ********************************** 

        /// Returns BitSet associated with SetName.  Returns empty BitSet if no entry exists for given SetName.<br>
        /// Before calling this method, user should call IsDirty().  If object is dirty, UpdateFromSubSections()
        ///     should be called.
        const boost::dynamic_bitset<> &GetBitSet(const std::string &SetName) const;

        /// Sets BitSet for given SetName, marks object and its parents dirty (recursively)<br>
        /// Returns error if object has sub sections.<br>
        /// If sub sections are added later, and they have BitSet with same name, 
        ///     parent BitSet will be overridden by composite of BitSets (with the same name) from all sub sections 
        void SetBitSet(const std::string &SetName, const boost::dynamic_bitset<> &bs);

        // **********************************
        //    Dirty System support
        // ********************************** 

        /// Checks if the BitSet needs to be reconstructed from sub sections
        /// If object is dirty, user should call UpdateFromSubSection() before calling GetBitSet()
        bool IsDirty() const;

        /// Constructs composite BitSet from sub sections' BitSets
        void UpdateFromSubSections();       

        /// Assignment operator
        UTLProgramSection &operator = (const UTLProgramSection &ot);
        /// Assignment operator
        UTLProgramSection &operator = (const unsigned int id);
        /// int operator
        operator unsigned int() const; 

        /// Dump of object and its content (use for debug purpose)
        void Print() const;

    // @cond INTERNAL
    private:
        unsigned int ID;
    // @endcond
};

// ---------------------------------------------------------------------------
